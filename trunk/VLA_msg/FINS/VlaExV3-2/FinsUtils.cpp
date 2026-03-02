/*
 *@file FinsUtils.cpp
 *FisnGateway対応通信用共通関数群を集めたもの
 *2002.06.26 RUN Ver 2.10  S.Nakata
*/
// ============================================================================
// @(h) FinsUtils.cpp		   ver 1.00 ( RUN ﾘﾘｰｽﾊﾞｰｼﾞｮﾝ 2.10 20002.06.26 S.Nakata )

// @(s) FisnGateway対応通信用共通関数群を集めたもの
//
// Date: 2018-08-22 ver 2.01 [NSV3 Porting]: Agiliad
#define	_OPT_PROTOS
/****************************************************************************/
/* 	FinsGatewayインクルード													*/
/****************************************************************************/
#include "VlaCommonInclude.h"
#include "APTApi.h"							/// MMI作成APT専用APT定義

/****************************************************************************/
/* 	UltraCインクルード														*/
/****************************************************************************/

/****************************************************************************/
/* 	RUNインクルード															*/
/****************************************************************************/
#include "VLC_WIN.h"
#include "VLCM.h"
#include "C200com.h"

#include "AptComDef.h"			/// APT通信用共通定義  2002.06.27 S.Nakata

// 2008.02.18 [NSV800] 播戸:CIP-FINSカプセル化対応
#include "UserCmdMemory.h"
#include "cproccipfinscapsule.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif
// もしこのファイル全体のデバッグPRINTをまとめて有効にする場合はFINSUTIL_DEBUGを!0に変更
#define	FINSUTIL_DEBUG	0
#if FINSUTIL_DEBUG
	#undef		TRACE15
	#define		TRACE15(x)		printf	x

	#undef		TRACE_LOOP15
	#define		TRACE_LOOP15(i,s,e,x)	__TRACE_LOOP(i, s, e, x)
#endif

	#define SWAPWORD(a)		((a>>8)&0xff)|((a<<8)&0xff00)
/****************************************************************************/
/*  外部変数定義															*/
/****************************************************************************/
extern CM_GLOBALS 		*pcmg;				/// CM用ｸﾞﾛｰﾊﾞﾙ構造体定義
extern C200HCM_GLOBALS 	*pC200Hg;			/// 通信用Global構造体
extern COMMON_DATA 		*wincmn;			/// Winｶﾊﾞｰ関数用共通ｸﾞﾛｰﾊﾞﾙ構造体定義

/****************************************************************************/
/*  ローカル変数定義														*/
/****************************************************************************/

/****************************************************************************/
/*  関数定義																*/
/****************************************************************************/
extern error_code	Event_Wait();
extern void	Event_End();
extern int getMaxMsgNum();
extern int getTotalMsg();


/**
 * FINSレスポンスタイムアウトを監視するための現在の時刻(TimeとTick)を求める関数です
 */
void getNowTimeAndTick(time_t* ttk)
{
	u_int32 dtTick;

	_os_getime( ttk,&dtTick);
	dtTick &= 0x0000FFFF;
	*ttk *= 1000;
	*ttk += dtTick;
	*ttk &= 0x7FFFFFFF;
}


/**
 * FINSレスポンスタイムアウトを監視する関数です。\n
 * ※開始時刻が現在時刻より後になった場合、開始時刻を再セットする
 * @param time_t *dtStartTime \n
 *      	I: 開始時刻
 * @param long lTimeOut \n
 * 			I: タイムアウト（秒）
 *
 * @return short １：指定時間経過／０：まだ／－１：開始時刻再設定
 *
 * @see ReadFinsCmmmand()
 *
 */
static short TimeOutCheck(time_t *dtStartTime, long lTimeOut)
{
	time_t dtNowTime;

	getNowTimeAndTick( &dtNowTime );

	if ( dtNowTime < *dtStartTime ){
		*dtStartTime = dtNowTime;
		return -1;						// 開始時刻が逆転してしまった
	}

	if ( lTimeOut <= (dtNowTime-*dtStartTime) ){
		return 1;						// 時間が来た
	}
	return 0;							// まだ
}


/**
 * FINSコマンド送信文字列をBinaryデータに変換する関数です。
 *
 * @param char *cCmd \n
 * 			I: FINSコマンド送信文字列バッファのポインタ \n
 * @param BYTE *cFinsCmd \n
 * 			O: バイナリー変換されたFINSコマンド送信データバッファのポインタ \n
 *
 * @return long コマンドサイズ(サイズ4,MAX512ｻｲｽﾞを越えている)
 *
 * @see FinsStrToStruct()
 * @note APT03-026不具合対応 IN(ASCIIｺｰﾄﾞ):最大512ﾊﾞｲﾄ／OUT（BINｺｰﾄﾞ)最大256ﾊﾞｲﾄ
 *
 */
static long GetFinsCommand( char *pString , BYTE *pFinsCmd ){

	short	i;
	short	nlen = 0;
	long	lDat = 0l;
	char	cwk[3] = "";
	char 	cstr[((MAX_MSG_BUF*2)+1)]="";	/// 2003.06.30 APT03-026 MAX256→512

	TRACE15(("GetFinsCommand pString=[%s]\n", pString));
	/// パラメータ検査
	if( pString == NULL ) 	{ return 0; }
	if( pFinsCmd == NULL ) 	{ return 0; }

	/// 初期化処理
	memset( cwk, 0x00, 3);

	/// 文字列からコマンドを作成
	/// 最大4～512ﾊﾞｲﾄまで処理可能とする
	nlen = (short)strlen( pString );
	if( nlen < 4 || nlen > (MAX_MSG_BUF*2) ) { return 0; }
	strcpy( cstr, pString );

	/// 文字数が奇数の場合は[0]を付け加えて偶数に補正する
	if ( nlen % 2 ){
		TRACE15(("GetFinsCommand ODD nlen=%d\n", nlen));
		cstr[nlen] = 0x30;
		nlen++;
		cstr[nlen] = 0x00;
	}

	nlen /= 2;
	cwk[2] = '\0';
	for( i=0 ; i<nlen ; i++ ){
		memcpy( cwk, &cstr[i*2], 2 );
		if ( cwk[0] == NULL ) break;
		lDat = strtol( cwk, NULL, 16 );
		pFinsCmd[i] = (BYTE)lDat;
	}
	pFinsCmd[i] = '\0';

	TRACE15(("GetFinsCommand return nlen=%d\n", nlen));
	/// コマンドサイズを返す
	return( nlen );

}



/**
 * FINSコマンド送信文字列をFINSコマンド構造体に変換しセットする関数です。
 *
 * @param char *lpString \n
 * 			I: FINSコマンド送信文字列バッファのポインタ \n
 * @param PFINS_STRUCT pStruct \n
 *      	I: FINSコマンド構造体のポインタ \n
 *
 * @return long 0:正常終了 / -1:変換エラー（ﾌｫｰﾏｯﾄ異常時：値が取り出せない場合）
 *
 * @see SendFinsCommand(),ReadFinsCmmmand()
 *
 */
long FinsStrToStruct( char *pString, PFINS_STRUCT pStruct )
{
	char 		*para=NULL;
	int	 		len=0;
	char 		cFinsCmdBuf[(MAX_FGW_DATASIZE+1)]="";	/// 1025サイズ分

	/// エラー条件
	/// 1)パラメータが足りない場合
	/// 2)PNLLDStructFromLDStrings関数でFALSEが返された場合（アドレス不正）

	///  FINSコマンドフォーマット文字列を構造体にセットする
	///  pString="1,1,2,28011E0E0095000164,0,1,10,2,$W32768,0"からFINS_STRUCT構造体に
	///  セットする

	/// パラメータ検査
	if( pString == NULL ) { return -1; }
	if( pStruct == NULL ) { return -1; }

	/// 初期化処理
	memset( pStruct, 0x00, sizeof(FINS_STRUCT) );
	/// pStringをそのまま使用すると、','がNULLになるのでワークにとってもので処理する
	len = (int)strlen(pString);	//[NSV3 Porting]
	if ( len <= 0 || len > MAX_FGW_DATASIZE ) {
		return -1;
	}
	memset( cFinsCmdBuf, 0x00, MAX_FGW_DATASIZE );
	strcpy( cFinsCmdBuf, pString );

	TRACE15(("FinsStrToStruct cFinsCmdBuf[%s],pString[%s]\n",
			cFinsCmdBuf, pString));

	/// 文字列から","区切りのトークンで切り出す
	/// 1番目の送信先ネットワークアドレス(定数：0～127)を取り出す
	para = strtok( cFinsCmdBuf, "," );
	if( para == NULL ) { return -1; }
	pStruct->sN = atoi(para);

	/// 送信先ノードアドレス	定数：0～255
	para = strtok( NULL, "," );
	if( para == NULL ) { return -1; }
	pStruct->sn = atoi(para);

	/// 送信先号機アドレス	定数：0～254
	para = strtok( NULL, "," );
	if( para == NULL ) { return -1; }
	pStruct->su = atoi(para);

	/// 送信するＦＩＮＳコマンド
	para = strtok( NULL, "," );
	if( para == NULL ) { return -1; }
	pStruct->sS_leng = (short)GetFinsCommand( para , (BYTE *)pStruct->cS );	//[NSV3 Porting]
	if( pStruct->sS_leng <= 0 ) {
		return -1;
	}

	/// 送信するＦＩＮＳコマンド長
	para = strtok( NULL, "," );
	if( para == NULL ) { return -1; }
	/// pStruct->sS_Lengには入れない。GetFinsCommand関数からの戻り値を使用する。

	/// コマンド送信を行うＮＳの通信ポート（送信元）(1,2,3)
	para = strtok( NULL, "," );
	if( para == NULL ) { return -1; }
	pStruct->sSource = atoi(para);

	/// レスポンス格納開始位置オフセット
	para = strtok( NULL, "," );
	if( para == NULL ) { return -1; }
	pStruct->sRes_offset = atoi(para);

	/// レスポンス格納バイト数（CHで書き込むため、奇数なら＋１しておく)
	para = strtok( NULL, "," );
	if( para == NULL ) { return -1; }
	pStruct->sRes_Leng = atoi(para);
	if ( (pStruct->sRes_Leng%2) ) { pStruct->sRes_Leng+=1; }

	/// レスポンス格納先頭アドレス	内部メモリ：$W0～$W65535
	para = strtok( NULL, "," );
	if( para == NULL ) { return -1; }
	strcpy( pStruct->cRes_adr, para );

	/// レスポンス要／不要ビット	定数：[0：要/１：不要]
	para = strtok( NULL, "," );
	if( para == NULL ) { return -1; }
	pStruct->bICF = atoi(para);

	TRACE15(("FinsStrToStruct OK!!!\n"));
	return 0;
}

extern bool VLA_isEipHost( int hostNo );
extern void checkNSJ_CPU_host( short& );

/// [NSV800] 20080324 FINSもCPROC経由通信
/**
** 指定ホストに対してFINSメッセージを送信する関数
**
** CPROCのUSERCMDを用いてFINSメッセージ送信を行います。
*/
int HostFins_sendData( int hostNo, HNET hnet, LPFINSHEAD pFinsHead, LPVOID pFinsCmdBuf, DWORD sSize ){
	int		ret;

	// CPROC経由での FINS | EIP-FINS 受信処理
	// FINSホストはFINS、EIPホストはEIP-FINSカプセル化
	extern int sendMsgToCproc_FINS_USERCMD( CHAR* buf, int len );
	int		bufLen;
	// CIPカプセル化のヘッダ＋FINSメッセージの最大長1024を格納可能な領域を確保
	// CIPカプセル化のヘッダは1024未満なので、2048バイト確保しておけば格納可能
	// CIP_MSG最大長はCPROC側で判断させる
	// todo. CJ2_backplane最大メッセージ長の定数定義されれば、それを使用すべき
	CHAR	buf[MAX_FGW_DATASIZE*2];

	// CPROCに対するCIP-FINSカプセル化コマンドに変換する
	CprocCipFinsCapsule	capsule( buf );
	capsule.setHostNo( hostNo );
	capsule.setMsgLen( sSize );
	capsule.setFinsPci( (FINSPCI_L*)&pFinsHead->finsPci );
//====================================================================================	
// [NSV3 Porting] Swap required for some SAP Request buffer : SAP
// [NSV3 Porting] command buffers to swap are 0x0702, 0x2102 and 0x0202 : SAP
// [NSV3 Porting] command buffer to swap are 0x0201 for Planio #279 : SAP
//====================================================================================	
#ifdef _LINUX
	WCHAR *pFinsCmdBuf_dmy = (WCHAR*)pFinsCmdBuf;	//dummy pointer to swap buffer
	if(pFinsCmdBuf_dmy[0] == 0x2102 || pFinsCmdBuf_dmy[0] == 0x0702 || pFinsCmdBuf_dmy[0] == 0x0202 || (pFinsCmdBuf_dmy[0] == 0x0201 && pFinsCmdBuf_dmy[1] == 0x0000)){
		for(int i=0;i<sSize;i++){
			pFinsCmdBuf_dmy[i] = SWAPWORD(pFinsCmdBuf_dmy[i]);
		}
	}
#endif
	capsule.setMsg( (char*)pFinsCmdBuf, sSize );
	bufLen = capsule.getSize();

	// 受信フラグをクリア
	UserCmdMemory	userMem;
	userMem.setUpdateLength(0);

	// CPROCにメッセージを送信する
	ret = sendMsgToCproc_FINS_USERCMD( buf, bufLen );
	if ( ret != 0 ){
		TRACE15(("HostFins_sendData#Error=%d\n",ret));
		ret = -1;
	}else{
		ret = bufLen;
		TRACE15(("HostFins_sendData#Success: return=%d\n",ret));
	}
	return ret;
}


/// [NSV800] 20080324 CPROC経由通信
/*
** ホストからのFINSメッセージを受信する関数
** CPROCからの応答待ちを行います。
*/
int HostFins_ReceivedData( int hostNo, HNET hnet, LPFINSHEAD pFinsHead, LPVOID pFinsRecvBuf, DWORD bufMaxSize )
{
	BYTE*	pRcvBuf = (BYTE*)pFinsRecvBuf;

	// CPROC経由での FINS | EIP-FINS 受信処理
	// FINSホストはFINS、EIPホストはEIP-FINSカプセル化
	UserCmdMemory	userMem;
	int debug_count_10sec = 0;
	TRACE15(("HostFins_ReceivedData#waiting CPROC response...\n" ));
	while ( userMem.hasResult() == false ){
		TRACE15(("."));
		_SLEEP(3);
//====================================================
// [NSV3 Porting] <Added for correct time out delay in device monitor>
//====================================================
#ifndef _LINUX
		if ( ++debug_count_10sec > 3340 ) break;	
#else
		if ( ++debug_count_10sec > 2000 ) break;
#endif
	}
	TRACE15(("HostFins_ReceivedData#break waiting CPROC response\n" ));

	///CPROCからの応答内容を取り出す
	/// CIP関連のエラーでも、CPROCのUSERCMDサービスにて、FINSエラー$110Bを
	/// カプセル化して返すため、通常のFINSエラーと同じ扱いとする
	int		userCmdRspLen;
	userCmdRspLen = userMem.getUpdateLength();
	if ( userCmdRspLen <= 0 ){
		/// CPROCから応答が来なかった場合
		return	-1;
	}

	userMem.getMessage( pRcvBuf, userCmdRspLen );

	TRACE15(("HostFins_ReceivedData# respInfLen=%d[\n", userCmdRspLen ));
	for( int iii=0; iii < userCmdRspLen; iii++){ TRACE15(("%02X.", pRcvBuf[iii]&0xFF)); }
	TRACE15(("]\n"));

	///FINSヘッダを取り出す
	CprocCipFinsCapsule	capsuleResp( (char*)pRcvBuf );
	capsuleResp.getFinsPci( (FINSPCI_L*)&(pFinsHead->finsPci) );

	///FINSレスポンスメッセージを取り出す
	int finsRspLen = capsuleResp.getMsgLen();
	memcpy( pRcvBuf, capsuleResp.getMsg(), finsRspLen );	// 前方オフセットコピーになっているので注意

	userMem.setUpdateLength(0);

	TRACE15(("HostFins_ReceivedData# FinsRespLen=%d: MRES/SRES=%02X%02X:SID=%d\n"
		,finsRspLen, pRcvBuf[2], pRcvBuf[3], pFinsHead->finsPci.SID ));
	return	finsRspLen;
}



/// ＦＩＮＳレスポンスの指定オフセットから指定サイズ分をＰＴメモリに書き込む
static ULONG setFinsMacroRespToPTM( void* pHandle, FINS_STRUCT& FinsS, PBYTE resp_buf ){
	extern BOOL PNLLDChangeDeviceAddress ( void *pHandle,char *pzString, WORD *pwHostID,short *psDev,long *plAddr);
	WORD 		wHostID = 0;	// ホスト番号
	SHORT 		nDev=0;			// デバイス種別
	ULONG 		ladd = 0L;		// デバイス番号
	ULONG		ulType;			//デバイスのイベントメモリ種別

	/// ホストテキストをバイナリ変換
	/// $Wxxx⇒stn=nn dev,dev2,add,DevType,AddType,cbit=xxxxxxに変換
	/// todo 2. [NSV7]文字列からデバイス構造体に変換する関数使用するように変更

	PNLLDChangeDeviceAddress(pHandle, FinsS.cRes_adr, &wHostID, &nDev, (long *)&ladd);
	// wHostID はここではチェックしていないが、0のはず(0=PTメモリ宛て)

	/// 2002.11.06 add by S.Nakata sSize-FinsS.sRes_offsetで格納
	/// 数が奇数となる場合は、偶数に補正し値を切り捨てないようにする。
	if ( (FinsS.sRes_Leng % 2) ){
		TRACE15(("setFinsMacroRespToPTM# 文字数が奇数sRes_Leng=%d\n", FinsS.sRes_Leng));
		FinsS.sRes_Leng++;
	}

	/// デバイスタイプを検査する。
	switch(nDev){
	case DEV_W: 	ulType = SMEM_OM_W;		break;	// $W
	case DEV_HW:	ulType = SMEM_OM_HW;	break;	// $HW
	case DEV_TR:	ulType = SMEM_OM_TR;	break;	// $TR
	case DEV_GW:	ulType = SMEM_OM_GW;	break;	// $GW
	default:
		/// 上記以外のデバイスタイプはすべて無効とする。
		TRACE15(("setFinsMacroRespToPTM# NOT DEVICE TYPE:%02X[%s]\n", nDev, FinsS.cRes_adr));
		return CM_HOST_UNKNOWN;
	}

	/// PTメモリへ受信データを書き出す
	TRACE15(("setFinsMacroRespToPTM# VLA_EvntWrite dev=%X,ladd=%d,sRes_offset=%d,sRes_Leng=%d\n", nDev, ladd, FinsS.sRes_offset, FinsS.sRes_Leng));
	TRACE_LOOP15(i, 0, FinsS.sRes_Leng, ("%02X ", resp_buf[FinsS.sRes_offset+i]));
	TRACE15(("\n"));
	//=================================================================================================
	// [NSV3 Porting] Applying Swap for SAP buffers for odd number of response length: SAP *planio 525
	//=================================================================================================
	#ifdef _LINUX
	/*
		if ( (FinsS.sS_leng % 2) ){
			BYTE *temp_buf=(BYTE *)resp_buf;
			WCHAR *temp = (WCHAR*)&temp_buf[8+FinsS.sS_leng ];
			temp[0] = SWAPWORD(temp[0]);
		}
		///*/
	PSHORT temp = (PSHORT)&resp_buf[FinsS.sRes_offset];
	for(int cnt=0; cnt<(FinsS.sRes_Leng/2); cnt++)
	{
		short val = temp[cnt];
		//temp[cnt] = SWAPWORD(val);
		if(FinsS.sRes_Leng > 2){
			temp[cnt] = SWAPWORD(val);
		}
		else{
			//if(val != 0xFF00){
			if((resp_buf[FinsS.sRes_offset] != 0xFF) || (resp_buf[FinsS.sRes_offset+1] != 0x00)){
				temp[cnt] = SWAPWORD(val);
			}
			else
			{
				temp[cnt] = 0xFF00;
			}
		}
	}

	#endif
	if ( VLA_EvntWrite(ulType, ladd, (FinsS.sRes_Leng/2), (PSHORT)&resp_buf[FinsS.sRes_offset]) <= 0 ) {
		FinsRetryConfirm( PORT_EVT_NUM, FinsS.cS[0], FinsS.cS[1],
					wincmn->getnNowError1(),wincmn->getnNowError2(),		/* ﾚｽﾎﾟﾝｽ(VLA関数で既にｾｯﾄ) */
					FinsS.cRes_adr, MACRO_RETRY_CONFIRM);
		return CM_GENERAL_ERROR;
	}

	TRACE15(("setFinsMacroRespToPTM# VLA_EvntWrite mres=0x%04X,sres=0x%04X\n", wincmn->getnNowError1(), wincmn->getnNowError2()));
	return CM_FUNCTION_DONE;
}



/**
 * FINSコメンドを生成しFinsApiを使用して送信を行う関数です。\n
 *
 * @param ULONG ulRNum \n
 *      	I: バッファサイズ \n
 * @param char *szBuf \n
 * 			I: 送信文字列バッファのポインタ \n
 *
 * @return long 0:正常終了 / 0x00002001L:コマンド長が長すぎる / 0x0000FFFFL:その他(FINSﾚｽﾎﾟﾝｽｴﾗｰ) \n
 *              0xFFFFFFFFL:知らないファンクション \n
 *
 * @see VLA_ExSendMsg()
 * @todo 1. 2004.05.26 [NSV6]No6079不具合修正。ﾘﾄﾗｲｶｳﾝﾀを初期化する
 * @todo 2. 2005.12.22 [NSV654] SID検査漏れがあり検査処理追加
 *
 */
ULONG SendFinsCommand( ULONG ulRNum, char *szBuf, int *sBatchRetry)
{
	FINS_STRUCT FinsS;
	FINSHEAD	FinsHead;
	BYTE 		cFinsCmdBuf[(MAX_FGW_DATASIZE+1)]="";		/// 1025ｻｲｽﾞ分
	short		sSize = 0;
	int			nWcnt = 0;

	/// エラー条件
	/// 1)FinsStrToStruct関数からエラーが返された場合（パラメータ不正）
	/// 2)FINSコマンドが1024ﾊﾞｲﾄを越えている
	/// 2)APT_3225Command_compose関数からエラーが返された場合（コマンド作成失敗）
	/// 3)Fins_sendData関数からエラーが返された場合（FGW異常）

	TRACE15(("SendFinsCommand ulRNum=%d, szBuf=[%s]\n", ulRNum, szBuf));
	/// パラメータ検査
	if( ulRNum == 0 ) 	{ return CM_GENERAL_ERROR; }
	if( szBuf == NULL ) { return CM_GENERAL_ERROR; }

	/// 初期化処理
	memset(&FinsS,0x00,sizeof(FINS_STRUCT));
	memset(&FinsHead,0x00,sizeof(FINSHEAD));
	memset(cFinsCmdBuf,0x00,MAX_FGW_DATASIZE);

	/// バッファを解析し、FINSコマンドを作成後コマンド送信を行う
	/// １）以下のデータを","区切りで値を取り出しＦＩＮＳコマンドを生成する。
	///     szBuf="1,1,2,28011E0E0095000164,0,1,10,2,$W32768,0"
	szBuf[ulRNum] = NULL;
	if ( FinsStrToStruct( szBuf, &FinsS ) < 0 ) {
		return CM_UNKNOWN_COMMAND;
	}
	TRACE15(("SendFinsCommand addr:(%d.%d.%d),sS_leng=%d,Source=%d\n",
			FinsS.sN, FinsS.sn, FinsS.su,
			FinsS.sS_leng, FinsS.sSource));
	if ( FinsS.sS_leng > COMM_BUF_SIZ ) {
		return CM_HOST_OVERLEN;
	}

	/// [NSV800] FB/95
	/// NSJのホスト番号補正処理
	checkNSJ_CPU_host( FinsS.sSource );
	TRACE15(("SendFinsCommand HostNum adjustment for NSJ:%\n",FinsS.sSource));

	/// ２）APT_3225Command_compose()
	///    FINSヘッダ＋FINSコマンドを生成する。
	///    もしホスト番号が1,2(シリアル接続)なら、FINSコマンドを3225コマンドにカプセル化する。
	sSize = APT_3225Command_compose(FinsS.sN, FinsS.sn, FinsS.su, FinsS.cS, FinsS.sS_leng, FinsS.sSource, FinsS.bICF
				, (LPFINSHEAD)&FinsHead, (LPVOID)cFinsCmdBuf);
	if ( sSize <= 0 || COMM_BUF_SIZ < sSize ) {
		return CM_GENERAL_ERROR;
	}

	TRACE15(("SendFinsCommand APT_3225Command_compose size=%d SN=(%d.%d.%d),\n",
			sSize, FinsHead.finsPci.SNA, FinsHead.finsPci.SA1, FinsHead.finsPci.SA2));


	/// ３）ＦＩＮＳコマンドを送信する
	ULONG ret = CM_FUNCTION_DONE;
	do{
		nWcnt = HostFins_sendData( FinsS.sSource, (HNET)pC200Hg->hfCom,(LPFINSHEAD)&FinsHead, (LPVOID)cFinsCmdBuf, (DWORD)sSize );
		TRACE15(("SendFinsCommand Fins_sendData ret=%d\n", nWcnt));

		if ( nWcnt <= 0 ) {
			/// 2002.12.07 add by S.Nakata
			/// 【仕様変更対応】マクロのリトライ仕様に変更したため
			if( (*sBatchRetry) < pC200Hg->sRetry ){
				/// 最大リトライ回数を超えていなければ、送信リトライ */
				(*sBatchRetry)++;
				continue;
			}
			
			if( wincmn->getnSysMenuFlag() == 0 ) {
				/// ﾘﾄﾗｲｵｰﾊﾞｰ時の異常処理
				wincmn->setnNowError1(FINS_SEND_ERR1);		/* 書込み系の異常			*/
				wincmn->setnNowError2(UNKNOWN_HOST_ERR);	/* ホストなし異常			*/
				FinsRetryConfirm( FinsS.sSource,			/* 局番=0					*/
					cFinsCmdBuf[0],cFinsCmdBuf[1],			/* FINSｺﾏﾝﾄﾞ				*/
					wincmn->getnNowError1(),	wincmn->getnNowError2(),	/* ｴﾗｰﾚｽﾎﾟﾝｽ				*/
					NULL,	MACRO_RETRY_CONFIRM);			/* ﾀﾞｲｱﾛｸﾞ表示ﾓｰﾄﾞ			*/
			} else {
				/// [NSV627]ｼｽﾃﾑﾒﾆｭｰ画面上にｴﾗｰを出さない。
				wincmn->setnNowError1(FINS_SEND_ERR1);		/* 書込み系の異常			*/
				wincmn->setnNowError2(UNKNOWN_HOST_ERR);	/* ホストなし異常			*/
				return CM_FUNCTION_DONE;
			}
			ret = CM_GENERAL_ERROR;
		}
	}while( false );

	return ret;
}


/**
 * イベント待ちを行いFinsApiを使用して受信を行う関数です。\n
 *
 * @param ULONG ulRNum \n
 *      	I: バッファサイズ \n
 * @param char *szBuf \n
 * 			I: 送信文字列バッファのポインタ \n
 *
 * @return long 0:正常終了 \n
 * 				0x0000FFFFL:その他(FINSﾚｽﾎﾟﾝｽｴﾗｰ) \n
 *				0xFFFFFFFFL:知らないファンクション \n
 *				0x00002000L	知らないホストがある(扱えない) \n
 *				0x00004000L : リトライ可能な通信エラー発生\n
 *				0x00004001L : リトライ不可能な通信エラー発生\n
 *
 * @see VLA_ExSendMsg()
 * @todo 1. 2004.05.27 [NSV6] Ver6以降HWを対応したので条件追加
 * @todo 2. 2005.03.04 [NSV7] ﾏﾙﾁﾍﾞﾝﾀﾞ対応
 * @todo 3. 2005.03.22 [NSV7] 処理対象に$TRを追加
 * @todo 4. 2005.10.08 [NSV626] $HWを対応したので条件追加
 * @todo 5. 2005.12.22 [NSV654] SID検査漏れがあり検査処理追加
 * @todo 6. 2006.10.30 [NSV661] APT06-045不具合修正：ETN/CLK接続先にFINSｺﾏﾝﾄﾞ発行時、通信ｴﾗｰ(ﾀｲﾑｱｳﾄ以外)\n
 *								が発生したらｴﾗｰにせずにPTﾒﾓﾘにﾚｽﾎﾟﾝｽ内容書き出すように変更。
 *
 */
ULONG ReadFinsCmmmand(void *pHandle, ULONG ulRNum, char *szBuf, int *sBatchRetry)
{
	extern short IPSSIsSystemMenu( void* pHandle, int nPage );

	FINS_STRUCT FinsS;
	FINSHEAD	FinsHead;
	PBYTE 		pFinsRecvBuf=NULL;
	PBYTE 		pFinsRecvMsg=NULL;
	short		sSize		= 0;
	BYTE		MRES = MRES_OK;
	BYTE		SRES = SRES_OK;

	/// エラー条件
	/// 1)FinsStrToStruct関数からエラーが返された場合（パラメータ不正）
	/// 2)Fins_getAndRemoveReceivedDataWithNoWaitからの戻りサイズが０（FGWがおかしい）
	/// 3)FINSレスポンスのMRESに0以外が入っていた場合。（タイムアウトは、通信タイムアウトメッセージを表示する）
	///   イーサネット・ＣＬＫへの受信は、タイムアウト監視をランで行う
	/// 4)APT_3225Command_removal関数からエラーが返された場合（変換異常）
	/// 5)受信ｺﾏﾝﾄﾞ長さがレスポンス格納開始位置オフセットを越えていたらエラー
	/// 6)受信ｺﾏﾝﾄﾞ長さがサイズ-レスポンス格納開始位置オフセットを越えていたらエラー
	/// 7)ホストテキストをバイナリ変換でエラーが発生した場合（DecodeHostId関数からのエラーが返された場合：種別異常など）
	/// 8)VLA_EvntWrite関数で書込み異常が発生した場合（$W65535以降に書込みを実施した場合）
	/// 9)$W以外の種別が指定されていた場合

	TRACE15(("ReadFinsCmmmand#Go!!!(ulRNum=%d,szBuf=%X)\n", ulRNum, szBuf));

	/// パラメータ検査
	if( ulRNum == 0 ) 	{ return CM_GENERAL_ERROR; }
	if( szBuf == NULL ) { return CM_GENERAL_ERROR; }

	/// 初期化処理
	memset(&FinsS,0x00,sizeof(FINS_STRUCT));
	memset(&FinsHead,0x00,sizeof(FINSHEAD));
	pFinsRecvBuf=(PBYTE)calloc(1,MAX_FGW_DATASIZE);
	if( !pFinsRecvBuf ) 	{
		return CM_GENERAL_ERROR;
	}
	pFinsRecvMsg=(PBYTE)calloc(1,MAX_FGW_DATASIZE);
	if( !pFinsRecvMsg ) 	{
		free(pFinsRecvMsg);
		return CM_GENERAL_ERROR;
	}

	/// イベント待ちを行い、FINS受信処理を行う
	/// １）以下のデータを","区切りで値を取り出しＦＩＮＳコマンドを生成する。
	///     szBuf="1,1,2,28011E0E0095000164,0,1,10,2,$W32768,0"
	///     注意）送信先ﾉｰﾄﾞ番号=255もしくはbICFが１の場合は、以下の処理を行わない
	szBuf[ulRNum] = NULL;
	if ( FinsStrToStruct( szBuf, &FinsS ) < 0 ) {
		free(pFinsRecvBuf);
		free(pFinsRecvMsg);
		return CM_UNKNOWN_COMMAND;					/// パラメータ異常
	}

	TRACE15(("ReadFinsCmmmand#FinsStrToStruct (sn=%d,ICF=%d)\n", FinsS.sn, FinsS.bICF));

	if( FinsS.sn == NO_RESPONSE_NODE ) {
		free(pFinsRecvBuf);
		free(pFinsRecvMsg);
		return CM_FUNCTION_DONE;					/// 受信処理なしのため正常リターン
	}
	if( FinsS.bICF == 1 ) {
		free(pFinsRecvBuf);
		free(pFinsRecvMsg);
		return CM_FUNCTION_DONE;					/// 受信処理なしのため正常リターン
	}

	/// [NSV6243A]ｼｽﾃﾑﾒﾆｭｰ画面上にｴﾗｰを出さない。
	if( wincmn->getnNowError1() == FINS_SEND_ERR1 ) {
		wincmn->setnNowError1(0);
		wincmn->setnNowError2(0);
		pFinsRecvBuf[0] = 0x01;		/// FINSｺﾏﾝﾄﾞ1(ダミー)
		pFinsRecvBuf[1] = 0x01;		/// FINSｺﾏﾝﾄﾞ2(ダミー)
		pFinsRecvBuf[2] =MRES_UNIT_ERR;
		pFinsRecvBuf[3] =SRES_NON_UNIT;
		sSize=4;

	}else{
		/// [NSV800] FB/95
		/// NSJのホスト番号補正処理
		checkNSJ_CPU_host( FinsS.sSource );
		TRACE15(("ReadFinsCmmmand#HostNo adjust for NSJ:%d\n",FinsS.sSource));

		/// ＦＩＮＳ受信を行う
		sSize = HostFins_ReceivedData( FinsS.sSource, (HNET)pC200Hg->hfCom,(LPFINSHEAD)&FinsHead, (LPVOID)pFinsRecvBuf, (DWORD)MAX_FGW_DATASIZE );
		TRACE15(("ReadFinsCmmmand#HostFins_ReceivedData#ret=%d, MRES=0x%02X,SRES=0x%02X\n",
						sSize, (pFinsRecvBuf[2] & 0x7f), (pFinsRecvBuf[3] & 0x3f)));

		/// 受信サイズ検査
		if( sSize <=0 ) {
			/// レスポンスメッセージがない（FinsGateway/CipCoreがおかしい。通常ありえない）
			TRACE15(("ReadFinsCmmmand#NG#HostFins_ReceivedData:sSize=%d\n", sSize));
			free(pFinsRecvBuf);
			free(pFinsRecvMsg);
			return CM_GENERAL_ERROR;
		}

		/// SIDチェックは、HostFins_ReceivedData()で行わせる
		/// メインレスポンスおよびサブレスポンスをワークに保持しイベント待機を抜ける
		MRES = (pFinsRecvBuf[2] & 0x7f);				/* MRES_BIT_RELAYERROR(0x80)	*/
		SRES = (pFinsRecvBuf[3] & 0x3f);				/* SRES_BIT_CONTINUANCE(0x40)	*/

		/// ３）FINSレスポンスデータのMRES／SRESを確認し、0205ならタイムアウトのMSGBOXを表示する。
		/// [NSJ]ｼｽﾃﾑﾒﾆｭｰ以外の場合はｴﾗｰならすぐﾘﾀｰﾝし、ｼｽﾃﾑﾒﾆｭｰの場合は継続する */
		if( (IPSSIsSystemMenu(pHandle,-1) == 0) && (MRES != MRES_OK) ){
			if(MRES == MRES_OTHER_ERR && SRES == SRES_RES_TOUT) {
				/// 2002.12.05 add by S.Nakata
				/// 【仕様変更対応】マクロのリトライ仕様に変更したため
				/// リトライ可能な異常レスポンスなのでリトライ処理を行う
				if(pC200Hg->sRetry > (*sBatchRetry)){
					/// リトライ回数以下なのでリトライ実施
					(*sBatchRetry)++;
					free(pFinsRecvBuf);
					free(pFinsRecvMsg);
					return CM_FINS_RETRY_ERROR;
				}
				/// タイムアウトすると正常リターン（イーサのポート番号を返す）
				FinsRetryConfirm( FinsS.sSource,		/* ホスト番号			*/
								pFinsRecvBuf[0],		/* FINSｺﾏﾝﾄﾞ1			*/
								pFinsRecvBuf[1],		/* FINSｺﾏﾝﾄﾞ2			*/
								MRES,SRES,				/* MRES/SRES(ﾀｲﾑｱｳﾄ)	*/
								NULL,					/* ｴﾗｰｱﾄﾞﾚｽ(ｱﾄﾞﾚｽ表記無)*/
								MACRO_RETRY_CONFIRM);	/* ﾀﾞｲｱﾛｸﾞ表示ﾓｰﾄﾞ		*/
			} else if( (FinsS.sSource == NS_PORT_A_NUM) || (FinsS.sSource == NS_PORT_B_NUM) ) {
				/// タイムアウト以外のエラーは、通信異常メッセージを表示せずにエラーリターンする
				/// todo 6. [APT06t-045] 送信先がNSJもしくは、ETN/CLKの場合は、エラーにしない
				free(pFinsRecvBuf);
				free(pFinsRecvMsg);
				return CM_FINS_RETRYOVER_ERROR;
			}
		}
	}

	/// ４）APT_3225Command_removal()：受信したFINSヘッダを確認し、3225コマンドをはずしたデータを返す。
	///     ｲｰｻﾈｯﾄ／CLKの場合は、そのまま返される。（タイムアウトの場合は、この関数をCallしない）
	sSize= APT_3225Command_removal( FinsS.sSource, sSize, pFinsRecvBuf, pFinsRecvMsg);
	if( sSize <=0 ) {
		TRACE15(("ReadFinsCmmmand#NG#APT_3225Command_removal:sSize=%d\n", sSize));
		free(pFinsRecvBuf);
		free(pFinsRecvMsg);
		return CM_GENERAL_ERROR;
	}

	/// 受信ｺﾏﾝﾄﾞ長さがレスポンス格納開始位置オフセットを越えていたらエラー
	if ( FinsS.sRes_offset >= sSize ) {
		TRACE15(("ReadFinsCmmmand#NG#FinsS.sRes_offset(%d) >= sSize(%d)\n", FinsS.sRes_offset, sSize));
		free(pFinsRecvBuf);
		free(pFinsRecvMsg);
		return CM_GENERAL_ERROR;
	}
	/// 受信ｺﾏﾝﾄﾞｻｲｽﾞ-ﾚｽﾎﾟﾝｽ格納開始位置ｵﾌｾｯﾄを越えていたら
	/// PTメモリの書込み長さ＝受信ｺﾏﾝﾄﾞｻｲｽﾞ-ﾚｽﾎﾟﾝｽ格納開始位置ｵﾌｾｯﾄとする
	TRACE15(("ReadFinsCmmmand#sRes_Leng=%d,size=%d,offset=%d\n", FinsS.sRes_Leng,sSize, FinsS.sRes_offset));
	/// 2005.12.27 [NSJ654]Settimeﾏｸﾛ時にFinsﾏｸﾛ関数を使用するが、戻り必要ないためｻｲｽﾞ0を認める。
	if ( !FinsS.sRes_Leng ) {
		free(pFinsRecvBuf);
		free(pFinsRecvMsg);
		return CM_FUNCTION_DONE;					/// 書き込みサイズ０のため正常リターン
	}

	if ( FinsS.sRes_Leng > (sSize-FinsS.sRes_offset) ) {
		FinsS.sRes_Leng = (sSize-FinsS.sRes_offset);
	}

	/// ５）ＦＩＮＳレスポンスから指定オフセットからサイズ分をＰＴメモリに書き込む
	ULONG	ulRet;
	ulRet = setFinsMacroRespToPTM( pHandle, FinsS, pFinsRecvMsg );

	free(pFinsRecvBuf);
	free(pFinsRecvMsg);
	return ulRet;
}


/**
 * 書き込みリトライ状態を取得する関数です。\n
 *
 * @param void  *pHandle \n
 *         I: 部品ﾊﾝﾄﾞﾙのﾎﾟｲﾝﾀｰ
 * @param int *pmax \n
 *         O: 書き込みﾘﾄﾗｲ最大登録可能数
 * @param int *pNow\n
 *         O: 0:ﾘﾄﾗｲ待ちなし/>1:ﾘﾄﾗｲ数（最大51個
 *
 * @return int 0:正常終了 \n
 *
 * @see IPSSGetDeviceWriteWaiting()
 * @note 2003.04.03 add ON/OFF連打時の書き込みﾊﾞｯﾌｧあふれ対策
 */
int	PNLLDGetWaitingForWriteInDemand( void *pHandle, int *pMax, int *pNow )
{
	/// 構造改善でﾘﾄﾗｲを保持する領域をﾃﾞｰﾀﾓｼﾞｭｰﾙに入れて本体からｱｸｾｽするように修正する必要あり！！
	/// ※_CM_GLOBALSにいれるようにする
	/// CPROCの対応待ち。。。
///	*pMax = pcmg->lMaxRetryNum/*FINS_RETRY_MAX_TBL*/;
///	*pNow = 0;/*pFinsRetryTbl->sWriteTotal;*/
	*pMax = pcmg->lMaxRetryNum;
	*pNow = getTotalMsg();
//	printf("*pMax=%d,*pNow=%d\n",*pMax,*pNow);
	return 0;
}


/**
 * CPROC初期化処理を行う関数です。\n
 *
 * @param BYTE		byUnitAddr \n
 *         I: UNIT番号
 * @param LPCSTR		lpszUnitName \n
 *         I: ユニット番号
 *
 * @return int :ｲﾍﾞﾝﾄID \n
 *
 * @see InitCom()
 * @note 2004.06.17 CPROCからのｲﾍﾞﾝﾄを受けるため新規作成
 */
HANDLE	Cproc_new(	BYTE	byUnitAddr,
					LPCSTR	lpszUnitName	)
{
	PEMU_HANDLE	pEvent;					//
//	error_code	ec;
	pEvent = CreateNamedHandle( (char *)lpszUnitName, WEM_HT_EVENT );
	if( pEvent == (PEMU_HANDLE)NULL ) {
		return( (HANDLE)NULL );
	}
	pEvent->loc.event = _ev_link(lpszUnitName) ;
	if( pEvent->loc.event == -1 ) {
		free( (void *)pEvent );
		pEvent=NULL;
	}
	return( (HANDLE)pEvent );

}

/**
 * CPROC終了処理を行う関数です。\n
 *
 * @param HANDLE		hNet \n
 *         I: Cproc_newで返したハンドル
 *
 * @return None \n
 *
 * @see TermCom()
 * @note 2004.06.17 CPROCからｲﾍﾞﾝﾄを受けるため新規作成
 */
void Cproc_delete(HANDLE hNet )
{
	PEMU_HANDLE	pLom;
	if ( hNet == NULL ) return;
	pLom = (PEMU_HANDLE)hNet;
	_ev_unlink( pLom->loc.event );
	free( (void *)pLom );
}

/**
 * CPROC用イベントＩＤを取得する関数です。\n
 *
 * @param HANDLE		hNet \n
 *         I: Cproc_newで返したハンドル
 *
 * @return event_id イベントＩＤ\n
 *
 * @see TermCom()
 * @note 2004.06.17 CPROCからのｲﾍﾞﾝﾄを受けるため新規作成
 */
event_id Cproc_getEventHandle(HANDLE hNet )
{
	PEMU_HANDLE	pLom;
	if ( hNet == NULL ) return( (event_id)-1 );
	pLom = (PEMU_HANDLE)hNet;
	return( pLom->loc.event );
}
