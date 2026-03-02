// ============================================================================
// @(h) PNLLD.cpp		   ver 1.03 ( '00.10.10 S.Nakata )
// @(h) PNLLD.cpp		   ver 1.02 ( '00.09.29 S.Nakata )
// @(h) PNLLD.cpp		   ver 1.01 ( '00.09.05 S.Nakata )
// @(h) PNLLD.cpp

// @(s) Communication Manager メイン処理

// 修正履歴: 00/09/05 画面切替／マクロ処理開始等で受信データを捨てる処理修正
// 修正履歴: 00/09/29 ビット関数マクロ処理不具合対応
// 修正履歴: 00/10/10 インデックスビット処理不具合修正
// 修正履歴: 00/12/22 空どり処理の条件修正(プロジェクトロード時マクロのReadCMem不具合修正)
// 修正履歴: 02/12/19 三菱対応追加	*A*
// Date: 2018-08-22 ver 2.01 [NSV3 Porting]: Agiliad

// FinsGatewayインクルード
#include "VlaCommonInclude.h"
#include "PNLLD.h"
#include "Mlkcom.h"
#include "AptComDef.h"

#include "RunResponseBuf.h"

#define FOR_NON_CM_VERSION				/* CM未使用バージョン				*/

#define NSBS_STEP2_PROTOTYPE

/****************************************************************************/
/*	ローカル変数定義														*/
/****************************************************************************/

/****************************************************************************/
/*	外部参照定義変数														*/
/****************************************************************************/

extern WORD  g_wTotalHostNum;
extern HOST *pHostDataGlobal;

extern PPANEL_RUN_GLOBAL pprgGlobalData;

/****************************************************************************/
/*	関数定義																*/
/****************************************************************************/
extern void unexpected( char *str, long l );


#ifdef FOR_NON_CM_VERSION
//#include <stdlib.h>
//#include <stdio.h>
//#include <ctype.h>
//#include <string.h>
//#include <memory.h>
//#include <time.h>
#include "OS2.h"
#include "VLC_WIN.h"
#include "VLCM.h"
#include "C200com.h"

/* 2000/01/06 ﾎﾟｲﾝﾀｰに変更 */
CM_GLOBALS *pcmg;
short nLanguage = 0;			/* 言語 96_01_09 T.Iwai */
static short sVerRep = 0;		/*	詳細バージョン表示フラグ				*/
short nRetry=0;					/* 無限リトライ	97-08-21*/

/* 通信用外部変数 */
/* 2000/01/06 ﾎﾟｲﾝﾀｰに変更 */
C200HCM_GLOBALS *pC200Hg;
/*C200HCM_GLOBALS C200Hg;*/
FILE *fp;

/* C200data内関数宣言 */
short SetDefaultCom(void);
short GetComMemory(void);
void ReleaseComMemory(void);

/*KIMURA 2001/12/18 通信１サイクル待つ start */
/*
//
//  機能     : 通信１サイクルフラグ初期化
//  
//  機能説明 : 描画１回目完了フラグと１サイクル完了フラグをOFFする。
//			ただし、マップの登録数が０の場合は１サイクル完了フラグをONする（通信が無い場合）
//  返り値   : なし
//
*/
void Init1CycleFlags(void)
{
}

/*
//
//  機能     : 通信１サイクル完了フラグ監視
//  
//  機能説明 : 全マップの通信１サイクル完了フラグを監視する
//
//  返り値   : 0以外:通信１サイクル完了フラグが全てONした
//
*/

int Chk1CycleFlags(void)
{
	extern int _Chk1CycleFlags(PPANEL_RUN_GLOBAL);
	return _Chk1CycleFlags(pprgGlobalData);
}

/*
//
//  機能     : タグ照合中フラグのリセット（falseセット）
//  
//  機能説明 : CProcにタグ照合が終了したことを知らせます。
//
//
*/
void ChkResetTagCheckFlags()
{
	extern void _ChkResetTagCheckFlags();
	_ChkResetTagCheckFlags();
}

/*KIMURA 2001/12/18 通信１サイクル待つ end */


/********************************************************************
*																	*
*	メモリの取得		       										*
*																	*
********************************************************************/
short GetCMMemory(void)
{
	return(0);
}
/****************************************************************************
*	                        												*
*	メモリ解放							             						*
*	                        												*
****************************************************************************/
void ReleaseCMMemory(void)
{
}

/********************************************************************
*																	*
*	外部変数のデフォルト値設定										*
*																	*
*	return       0:正常      										*
*			その他:エラー											*
*																	*
********************************************************************/
static short SetDefault(void)
{
	short ret;
	ret = 0;
	
	/*****	デフォルト	*****/
	strcpy(pcmg->vopP.szName, "C24CM");	/* CM NAME 文字列(max 8 char)		*/
	pcmg->vopP.lCmId = 1;					/* CM ID NO. (1-16) 				*/
	pcmg->vopP.lRxMsgBsize = 64L*1024L;	/* ﾄﾗﾝｼﾞｪﾝﾄ通信(APP->CM)ﾊﾞｯﾌｧｻｲｽﾞ 	*/
	pcmg->vopP.lCbHead  = 0;				/* 通信用CB 先頭番号(16の倍数) 		*/
	pcmg->vopP.lCbWsize = 0;				/* 通信用CB ワ－ドサイズ 			*/
	pcmg->vopP.lCwHead  = 0;				/* 通信用CW 先頭番号(16の倍数) 		*/
	pcmg->vopP.lCwWsize = 0;				/* 通信用CW ワ－ドサイズ 			*/
	pcmg->sSMemRetry = 3;					/* SMEMリトライ回数					*/
	pcmg->sTimeOver = 5;					/* キー入力タイムオーバー			*/
	pcmg->sMapRep = 0;					/*	MAP非表示						*/
	pcmg->sDebug = 0;						/*	デバッグモードでない			*/
	pcmg->sTimeRep = 5;					/*	時間表示間隔					*/
	pcmg->lSemTime = 5000;
	pcmg->sStopMain = 0;
	
	pcmg->sErrSetDev.ulSBNo=99999;		/*	エラー時、ＯＮするビット		*/
	pcmg->sErrSetDev.ulSWNo=99999;		/*	エラー時、エラー番号格納ワード	*/
	pcmg->ulQuitSBNo=99999;				/*	全体終了指示デバイス			*/

	pcmg->sWait = 80;						/*	受信待ち時間の設定 				*/
										/*	受信予定時間のxx%DosSleepする	*/

	return(ret);
}


/******************************************************************************/
/******************************************************************************/
/******************************************************************************/
/******************************************************************************/
/******************************************************************************/

/* INTACOREでは不要 */
/* extern short ReadConfigCom(void); */

//----------------------------------------------------------------------
APIRET	DosSleep(ULONG ulTimeInterval)
{
//return 0;
	Sleep(ulTimeInterval);
	return 0;
}
//----------------------------------------------------------------------
APIRET	DosGetDateTime(PDATETIME ppPDateTime)
{
	ASSERT(ppPDateTime!=NULL);
//	SYSTEMTIME t;
//	GetSystemTime(&t);

	time_t t = time(NULL);
	memset(ppPDateTime,0,sizeof(DATETIME));
	ppPDateTime->minutes = (UCHAR)( t / 256);	//[NSV3 Porting]
	ppPDateTime->seconds = (UCHAR)( t % 256);	//[NSV3 Porting]
	return 0;
}
//----------------------------------------------------------------------
void APPLog(short s1, short type, void *p)
{
}
//----------------------------------------------------------------------
short Decode(short n, char *mes)
{
	return 0;
}
//----------------------------------------------------------------------
short ErrDPrintf(short n, ...)
{
	return 0;
}
//----------------------------------------------------------------------
short DPrintf(short n, ...)
{
	return 0;
}
//----------------------------------------------------------------------
short EndCheck(void)
{
	return 1;
}
//----------------------------------------------------------------------
short StopOrRetry(short mode)
{
	return 0;
}
//----------------------------------------------------------------------

/**
 * ExtSetHostName \n
 * ホスト登録情報更新（メモリーに対して更新）
 * @out		HOST	*pHostDataGlobal 	ホスト情報 \n
 * @return	BOOL 	TRUE	: 正常終了 \n
 *					FALSE	: 異常発生 \n
 * @see		 \n
 * @todo 1. 2007.04.16 [NSV672] ホスト設定更新対応で追加
 */

BOOL ExtSetHostName(  HOST *hData )			/* ホスト情報構造体のﾎﾟｲﾝﾀ		*/
{
	int i;
	if ( !hData ) {
		return FALSE;
	}

	if( g_wTotalHostNum == 0 ) {
		return FALSE;
	}
	for( i = 0; i < g_wTotalHostNum; i++ ){
		if( pHostDataGlobal[i].wHostID==hData->wHostID ){
			memcpy( &pHostDataGlobal[i],hData,(sizeof(HOST)-sizeof(PHOST)) );
			return TRUE;
		}
	}
	return FALSE;
}


/*--------------------------------------------------------------------------
//
//  機能     : ホスト登録情報検索１（メモリーから検索）
//  
//  機能説明 : 指定されたホストＩＤでホスト登録情報を検索する
//  
//  返り値   : TRUE：見つかった／FALSE：見つからなかった
//
//  備考     : GetHostAllData()関数によりメモリー上に展開された情報から検索
//
----------------------------------------------------------------------------*/
BOOL ExtGetHostName( WORD wHostID,			/* ホストID						*/
					 HOST *hData )			/* ホスト情報構造体のﾎﾟｲﾝﾀ		*/
{
	int i;
	int nCM=0;

	if ( !hData ) {
		return FALSE;
	}

	/* メモリリンク対応 ↓ */
	/* メモリリンク対応のため、ﾎｽﾄID=0時は割り付けホスト名称をセットする */
	if(wHostID == 0 ) {
		memset( hData, 0x00, sizeof(HOST) );
		/// 割り付けﾎｽﾄ名称を取得する
		i = GetMemLinkConnection();
		if( i == 0 ) {
			/* ｼﾘｱﾙAに接続されている */
			// 2007.07.12 リソースデータモジュール化 0を渡してデフォルトのインスタンスを取得
			LoadString( 0, STR_SERIALA_NO, hData->szHostName, MAX_HOST_NAME+2);
		} else if ( i==1 ) {
			/* ｼﾘｱﾙBに接続されている */
			// 2007.07.12 リソースデータモジュール化 0を渡してデフォルトのインスタンスを取得
			LoadString( 0, STR_SERIALB_NO, hData->szHostName, MAX_HOST_NAME + 2 );
		}
		/* 見つからないとしておく(PTメモリとして返すため) */
		return FALSE;

	}
	/* メモリリンク対応 ↑ */

	/* 00/11/06 ホスト情報クリアー */
	memset( hData, 0x00, sizeof(HOST) );
	hData->wHostID 	= ERR_STN;
	hData->wNetwork = ERR_NET_ADDR;
	hData->wNode    = ERR_NODE_ADDR;
	hData->wTarget  = ERR_UNIT_ADDR;

	if( g_wTotalHostNum == 0 ) {
		return FALSE;
	}
	for( i = 0; i < g_wTotalHostNum; i++ ){
			if( pHostDataGlobal[i].wHostID==wHostID ){
				memcpy( hData,&pHostDataGlobal[i],sizeof(HOST) );
				break;
			}
	}
	if( i == g_wTotalHostNum ) {
		return FALSE;
	}
	return TRUE;
}
#endif /* FOR_NON_CM_VERSION */


#ifndef BLD 
int _istdigitX(TCHAR tc)
{
	if(tc >= '0' && tc <= '9')
		return(1);
	else
		return(0);
}
#endif


/*--------------------------------------------------------------------------
//
//  機能     : ホスト登録情報検索２（メモリーから検索）
//  
//  機能説明 : 指定されたホスト登録番号(配列番号)のホスト登録情報を返す
//  
//  返り値   : TRUE：見つかった／FALSE：見つからなかった
//
//  備考     : GetHostAllData()関数によりメモリー上に展開された情報を返す
//
----------------------------------------------------------------------------*/
BOOL ExtGetHostData( WORD wHostNo,			/* ホスト登録番号				*/
 					 HOST *hData )			/* ホスト情報構造体のﾎﾟｲﾝﾀｰ		*/
{
	ASSERT(hData!=NULL);

	if ( wHostNo >= g_wTotalHostNum ) {
		/* 00/11/06 ホスト情報クリアー */
		memset( hData, 0x00, sizeof(HOST) );
		hData->wHostID 	= ERR_STN;
		hData->wNetwork = ERR_NET_ADDR;
		hData->wNode    = ERR_NODE_ADDR;
		hData->wTarget  = ERR_UNIT_ADDR;
		return FALSE;
	}
	memcpy( hData,&pHostDataGlobal[wHostNo],sizeof(HOST) );
	return TRUE;
}

/*--------------------------------------------------------------------------
//
//  機能     : ホスト登録数を返す（メモリー上）
//  
//  機能説明 : ホスト登録数を返す
//  
//  返り値   : 登録数
//
//  備考     : GetHostAllData()関数によりメモリー上に展開された時の登録数
//
----------------------------------------------------------------------------*/
WORD ExtGetTotalHost(VOID)
{
	return ( g_wTotalHostNum );
}

//
// 実装		:	ラン ●(不要) / ビルダ ×(不要)
//
// 機能		:	エラーチェック    （未使用）
//
// 返り値	:
//
// 機能説明	:
//
// 作成日	:	'99.05.01
//
// 作成者	:	有吉 健一
//
/*
 * return int 0:異常なし/-1:通信異常/1:マクロ通信エラー
 * todo 1. 2004.02.11 NSV6:本関数を復活させ通信異常処理を行う
 * todo 2. 2006.05.24 [PAT05-048] cprocからエラーが返されたら、モニタ完了フラグをONする
**/
extern COMMON_DATA 		*wincmn;	/* Winｶﾊﾞｰ関数用共通ｸﾞﾛｰﾊﾞﾙ構造体定義	*/
int PNLLDErrorFunc(
	void *pHandle,
	ULONG rc,
	ULONG ulCmd,
	ULONG ulFunc,
	ULONG ulRet,
	ULONG ulProc)
{
	BOOL	bErr=TRUE;
	PPANEL_USER_DLL ppudData=NULL;
	PPANEL_RUN_GLOBAL pprgGlobal=NULL;
	PPANEL_RUN_WINDOW pprwGlobal=NULL;

	ppudData = (PPANEL_USER_DLL)pHandle;
	if(ppudData){
		pprwGlobal = ppudData->getprwGlobal();
		if(pprwGlobal){
			pprgGlobal = pprwGlobal->getrunglobal();
			/* DB6369:getrunwindowではNULLの場合があるのでgetchildrunwindow(0)に変更 */
			if( pprgGlobal && pprgGlobal->getchildrunwindow(0)->getcrntpage() >= SYS_MENU_PAGE) {
			    if( pprgGlobal->getchildrunwindow(0)->getcrntpage() < SYS_MENU_POPUP_PAGE_TOP ||
			        pprgGlobal->getchildrunwindow(0)->getcrntpage() >= SYS_MENU_POPUP_PAGE_TOP+SYS_MENU_POP_CNT ) {
					bErr=FALSE;
				}
			}
		}
	}
	
	short FinsRetryConfirm( SHORT 	sStn,			/* 局番						*/
							BYTE	ucCmd1,			/* FINSｺﾏﾝﾄﾞ1				*/
							BYTE	ucCmd2,			/* FINSｺﾏﾝﾄﾞ1				*/
							SHORT	nErr1,			/* ﾒｲﾝﾚｽﾎﾟﾝｽ				*/
							SHORT	nErr2,			/* ｻﾌﾞﾚｽﾎﾟﾝｽ				*/
							PCHAR	pcAddr,			/* ｴﾗｰｱﾄﾞﾚｽ					*/
							SHORT	nMode);			/* ﾀﾞｲｱﾛｸﾞ表示ﾓｰﾄﾞ			*/
	extern bool getCprocError(int _mode, respCode* _data, int proc);
	extern void endErrorProc(int _mode);

	//	RunResponseBuf mem;
	respCode res;
	int ret = 0;
	int modeExe = 0;
	BYTE *addr;
	if(ulFunc == MACRO_CMD){
		modeExe = 1;
	}
	wincmn->setnNowError1( 0 );
	wincmn->setnNowError2( 0 );
	while(true == getCprocError(modeExe, &res, ulProc))
	{
		if(ulFunc == MACRO_CMD)
		{
			ret = 1;
		}
		SHORT mode;
		switch (res.cmdType)
		{
		case CPROC_SYSTEM_ERROR:
			mode = 1;
			break;
		case MONITOR_CMD:
			mode = READ_RETRY_CONFIRM;
			break;
		case WRITE_CMD:
			mode = WRITE_RETRY_CONFIRM;
			break;
		case MACRO_CMD:
			mode = MACRO_RETRY_CONFIRM;
			break;
		case SB_SW_WRITE:
			mode = SYSMEM_RETRY_CONFIRM;
			break;
		case CHECKTAG_CMD:
			mode = TAGNAME_RETRY_CONFIRM;
			// タグ照合エラーの場合は画面がシステムメニュー画面扱いでもエラー表示させるため、エラーフラグを立てます。
			bErr=TRUE;
			break;
		case TAGTYPE_ERROR_CONFIRM:
			mode = TAGTYPE_ERROR_CONFIRM;
			// TrendProcで型違いエラーが出た場合、送信コマンドに関係なくエラーが出る場合があるため、エラー処理を行います。
			bErr=TRUE;
			break;
		case TAGLISTCFG_ERROR_CONFIRM:
			mode = TAGLISTCFG_ERROR_CONFIRM;
			break;
		default:
			mode = HOST_FILE_ERROR_CONFIRM;
			break;
		}
		addr = (0 == res.finsAddr[0]) ? NULL : res.finsAddr;

		// IPSS(VSMEMMSG.CPP)で異常処理を行うべき
		if (bErr)
		{
			///todo 2
			if( pprgGlobal )
			{
				pprgGlobal->setMonitorDone( TRUE );
			}

			/// FINSかEIPか確認します。
			//  [NSV800]なお、他のFinsRetryConfirmを呼んでいる場所については、全て内部メモリなので、EIPの判断をする必要はありません。
			if(0 == IPSSCheckHostType( res.hostId ) )
			{	// FINSの場合
				FinsRetryConfirm(res.hostId,
								 res.endCode[0],
								 res.endCode[1],
								 res.endCode[2],
								 res.endCode[3],
								 PCHAR(addr),
								 mode);
			}
			else
			{	// EIPの場合
				// finsAddr(4byte)が0で無い場合はタグIDがあるということなので、addrをセットする。
				if( (0 != res.finsAddr[0])
				  | (0 != res.finsAddr[1])
				  | (0 != res.finsAddr[2])
				  | (0 != res.finsAddr[3]) )
				{
					addr=res.finsAddr;
				}
				EipRetryConfirm(res.hostId,
								 &(res.endCode[0]),
								 PCHAR(addr),
								 mode);
			}
			endErrorProc(modeExe);
		}
	}
	return ret;

}

//
// 実装		:	ラン ×(不要) / ビルダ ○(必須)
//
// 機能		:	デバイス範囲等の説明文字列を返す
//
// 返り値	:	true  :文字列あり
//				false :文字列なし
//
// 機能説明	:	通信選択ダイアログでCM選択時に表示する
//				説明文の文字列を１行単位で返す。
//
// 作成日	:	'99.05.01
//
// 作成者	:	有吉 健一
//
#ifndef _LINUX
int PNLLDInfo(
	void *pHandle,		// (i)部品ハンドル
	short nDeviceNum,	// (i)文字列の取得行
	void *nPlcType,		// (i)任意引数
	_TCHAR *pszString)	// (o)結果文字列格納ポインタ
{
	return(TRUE);
}
#endif
/****************************************************************************/
/*モジュール名称: PNLLDDeviceInfo											*/
/*モジュール説明: ﾃﾞﾊﾞｲｽ文字列の情報を取得									*/
/*呼 出 し 形 式: PNLLDDeviceInfo (pHandle, bPTMemory, wDev, &wInfo)		*/
/*--------------------------------------------------------------------------*/
/*引		  数: 															*/
/*リ タ ー ン 値: BOOL = true (成功) / false (変換不可・ｴﾗｰあり)			*/
/*機		  能: ﾃﾞﾊﾞｲｽ文字列の情報を取得する								*/
/*--------------------------------------------------------------------------*/
/*処  理  概  要: 															*/
/*				: 															*/
/*				: 															*/
/*				:ﾃﾞﾊﾞｲｽ文字列を情報を取得する								*/
/*				:wInfo = ３３３３２２２２１１１１ｘ１１１     ｘは予約		*/
/*				:        ↑      ↑      ~~~~~~~~  ↑↑↑					*/
/*				:        ｜      ｜      入力形式  ｜｜0:BITﾃﾞﾊﾞｲｽ  1:不可	*/
/*				:        ｜      デバイス型        ｜└0:WORDﾃﾞﾊﾞｲｽ 1:不可	*/
/*				:        ベンダ                    └－0:RW 1:ReadOnly		*/
/*				: 		0000:OMRON-PLC										*/
/*				: 		0001:MITSUBISHI-PLC									*/
/*				: 		0010:MEMLINK_A 										*/
/*				: 		0011:MEMLINK_B 										*/
/****************************************************************************/
BOOL PNLLDDeviceInfo (
		void	*pHandle,		// [in] 部品ハンドル
		BOOL	bPTMemory,		// [in] 内部メモリかどうか
		WORD	wDev,			// [in] デバイス
		WORD	*wInfo)			// [out] 結果
{
	int i;

	*wInfo = 0;

	if (bPTMemory)
	{
		i = GetMemLinkConnection();
		if( i == 0 ) {
			/* ｼﾘｱﾙAに接続されている */
			*wInfo	= MAKEDEVICETYPE (VENDOR_MEMLINK_A, 0, TYPE_IN_DEC);
		} else if ( i==1 ) {
			/* ｼﾘｱﾙBに接続されている */
			*wInfo	= MAKEDEVICETYPE (VENDOR_MEMLINK_B, 0, TYPE_IN_DEC);
		}
		if (wDev == DEV_B || wDev == DEV_SB)
			*wInfo |= 1;
		if (wDev == DEV_W || wDev == DEV_SW)
			*wInfo |= (1 << 1);
		//2000/04/08 $TRはどちらでも選択可能にする Add by Y.Tsuji.
		if (wDev == DEV_TR)
			*wInfo |= 3;
	}
	else {
		/* チャンネルをリストから検索する */
		WORD	wTotal;
		PAREA_LIST_FILE_DATA	pAreaList=NULL;
	
		wTotal=0;
		pAreaList=(PAREA_LIST_FILE_DATA)IPSSGetPlcAreaList(pHandle,&wTotal);
		if( !pAreaList ) {
			return (FALSE);
		}
		/// 該当するデバイスタイプからアドレス文字列を作成する
		for (i = 0; i < wTotal; i++,pAreaList++)	{
			if (wDev== pAreaList->wAreaTypeID) {
				*wInfo |= (WORD) pAreaList->wDeviceType & 0xfff0; // *A*
				break;
			}
		}

		if (wDev == DEV_TU || wDev == DEV_CU)
			*wInfo |= (1 << 2);
	}	

	return TRUE;
}

/**
 * 文字列→通信アドレス構造体変換を行う関数です。\n
 * @param void* pHandle \n
 *      	I: 部品ハンドル
 * @param char* pzString \n
 * 			I: 通信アドレス文字列
 * @param WORD *pwHostID \n
 * 			O: ホスト番号
 * @param short *psDev \n
 * 			O: デバイス種別
 * @param long *plAddr\n
 * 			O: アドレス
 * @return int 1:正常終了/0:異常終了
 * @see ReadFinsCmmmand()
 * @todo 1. 2005.03.04[NSV7]ﾏﾙﾁﾍﾞﾝﾀﾞ対応。処理見直し。
 */
BOOL PNLLDChangeDeviceAddress (	void *pHandle,char *pzString,
									WORD *pwHostID,short *psDev,long *plAddr)
{
	ADDRESS_NUM 	addr_num;
	OMRON_DEVICE 	stOmDev;
	WCHAR szBuf[STRING_MAX_CHAR];
	MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)pzString, -1, szBuf, sizeof(szBuf) );
	
	IPSSChangeDeviceAddress(pHandle , szBuf ,0, &addr_num );
	memcpy(&stOmDev,&addr_num.data.localdevDev,sizeof(OMRON_DEVICE));
	*pwHostID 	= stOmDev.wHostID;
	*psDev 		= stOmDev.nDev;
	*plAddr 	= stOmDev.lAddress;
	return TRUE;
}

/**
 * 通信アドレス構造体→文字列変換を行う関数です。\n
 * @param void* pHandle \n
 *      	I: 部品ハンドル
 * @param ADDRESS_NUM *pAddr_num\n
 * 			I: 文字列変換対象となる通信アドレス構造体のポインタ
 * @param char* pszHost_String \n
 * 			O: [割付ﾎｽﾄ：XXXXX]リソース文字列を返す（システム言語に従いリソース文字列を返す）[最大16文字]
 * @param char* pszAddr_String \n
 * 			O: [割付ｱﾄﾞﾚｽ：XXXXX]文字列変換された通信アドレス文字列を返す[ｱﾄﾞﾚｽ部(最大32文字)]
 * @return int 1:正常終了/0:異常終了
 * @see GetPTConfig()
 * @note [NSV7000A]
 */
int PNLLDAddressDataIsConvertString( void *pHandle, ADDRESS_NUM* pAddr_num,char *pszHost_String, char *pszAddr_String)
{

	char	cAddr[STRING_MAX_CHAR]	 = {0};		/* オフセット文字列		*/
	TCHAR	szBuff[STRING_MAX_CHAR]	 = {0};		/* 文字列バッファ		*/
	char 	*pHostEnd	 = NULL;

	/// パラメータ検査
	if( !pHandle || !pAddr_num || !pszHost_String || !pszAddr_String ) {
		return 0;
	}

	/// ホスト情報取得
	HOST 			hostData	= {0};
	POMRON_DEVICE 	pOmDev 		= (POMRON_DEVICE)&pAddr_num->data.localdevDev;
	PPANEL_RUN_GLOBAL pprgGlobal= ((PPANEL_USER_DLL)pHandle)->getprgGlobal();;
	if( !pOmDev || !pprgGlobal ) {
		return 0;
	}


	/// ホスト文字列作成　[割付ﾎｽﾄ：HOST名]
	/// [割付ﾎｽﾄ：]リソース取得
	LoadString( 0, IDS_SETHOST, szBuff, SIZE_OF_MAX_HOSTNAME );
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuff,
						-1, pszHost_String, SIZE_OF_MAX_HOSTNAME, NULL, NULL);
	strcat( pszHost_String, " " );			// 後ろにスペースを付加

	if ( pOmDev->wHostID == 0 ){
		/// 内部メモリの場合のデバイス文字列
		LoadString( 0, IDS_PTMEMORY, szBuff , SIZE_OF_MAX_HOSTNAME);
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuff,
							-1, cAddr, SIZE_OF_MAX_HOSTNAME, NULL, NULL);
		strcat( pszHost_String, cAddr );
	} else {
		/// PLCホストの場合のホスト文字列取得
		if( ExtGetHostName( pOmDev->wHostID, &hostData ) ) {
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, hostData.szHostName,
								-1, cAddr, SIZE_OF_MAX_HOSTNAME, NULL, NULL);
			strcat( pszHost_String, cAddr );
		}
	}

	/// アドレス文字列作成[割付ｱﾄﾞﾚｽ:ﾃﾞﾊﾞｲｽ名称]
	/// [割付ｱﾄﾞﾚｽ：]リソース取得
	LoadString( 0, IDS_SETADDR, szBuff, SIZE_OF_MAX_ADDRESSNAME );
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuff,
						-1, pszAddr_String, SIZE_OF_MAX_ADDRESSNAME, NULL, NULL);
	strcat( pszAddr_String, " " );			// 後ろにスペースを付加

	/// デバイス構造体からデバイス文字列に変換
	PNLLDSTRUCT2STRING procStruct2String = pprgGlobal->getstruct2string(0);
	if ( procStruct2String == NULL ){
		return 0;							//	変換関数なし
	}

	procStruct2String( pHandle, &pAddr_num->data.localdevDev, szBuff, 1);
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuff,
						-1, cAddr, SIZE_OF_MAX_ADDRESSNAME, NULL, NULL);

//printf("PNLLDAddressDataIsConvertString cAddr[%s]\n",cAddr);
	pHostEnd = strchr( cAddr, ':' );
	/* :があったらホスト番号からホスト名称を取得する */
	if ( pOmDev->wHostID && pHostEnd != NULL ){
		/// PLCホストの場合
		if( *(pHostEnd+1) >= '0' &&  *(pHostEnd+1) <= '9' && hostData.wTarget <= 3) {
			// OMRON-PLCは、CIO付きデバイスアドレスのみにする
			sprintf( pszAddr_String,"%sCIO%s",pszAddr_String,pHostEnd+1 );
		} else {
			// デバイスアドレスのみにする
			strcat( pszAddr_String,pHostEnd+1 );
		}
	} else {
		/// ＰＴメモリの場合
		strcat( pszAddr_String,cAddr );						// 後ろにデバイス文字列追加(PTﾒﾓﾘ)
	}

	return( 1 );
}
