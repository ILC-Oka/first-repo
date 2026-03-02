/*
 *@file FinsIO.cpp
 *FisnGatewayとのＩ／Ｏ用共通関数群を集めたもの
 *2002.xx.xx RUN Ver 3.00  S.Nakata
*/
// ============================================================================
// @(h) FinsIO.cpp		   ver 1.00 ( RUN ﾘﾘｰｽﾊﾞｰｼﾞｮﾝ 3.00 20002.xx.xx S.Nakata )

// @(s) FisnGatewayとのＩ／Ｏ用共通関数群を集めたもの
//  


#define _OPT_PROTOS
#ifdef _LINUX
#include "IPSSCommonInclude.h"

#include "AptComDef.h"			/// APT通信用共通定義  add by 2003.04.02
#include "ComuConf.h"
#include "TagUtl.h"
// 2008.02.18 [NSV800] 播戸:UserCmdMemory上のメッセージデータ構造をCprocCommTestMsgクラス化
#include"CprocCommTestMsg.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


//===================================================================
//[NSV3 Porting] structure copied from nsv80_linux for Memory names
//===================================================================
#ifdef _LINUX
#include "EvtMem.h"
typedef struct _MEMORYNAME{
	HANDLE		hMem;
	CHAR		szMemName[4];
	BOOL		fok;
}MEMORYNAME;

static MEMORYNAME MemName[10] = {
	{ NULL,"$B" ,FALSE }, /* 0 */
	{ NULL,"$W" ,FALSE }, /* 1 */
	{ NULL,"$SB",FALSE }, /* 2 */
	{ NULL,"$SW",FALSE }, /* 3 */
	{ NULL,"$L" ,FALSE }, /* 4 */
	{ NULL,"$TR",FALSE }, /* 5 */
	{ NULL,"$HB",FALSE }, /* 6 */		// NSV6:$HB追加
	{ NULL,"$HW",FALSE }, /* 7 */		// NSV6:$HW追加
	{ NULL,"$GB",FALSE }, /* 8 */		// NSV627:$GB追加
	{ NULL,"$GW",FALSE }, /* 9 */		// NSV627:$GW追加
};
#endif /* _LINUX */
using namespace configdata;

extern COMMON_DATA *wincmn;

/**
 * 通信状態フラグ検査を行う関数です。
 * 各種通信状態フラグを確認し、通信処理が実行可能か検査する。
 *
 * @param void   *pHandle \n
 *         I: 部品ハンドル  \n
 * @param int   nPC \n
 *         I: PC番号（PCは0固定）  \n
 * @param int   nCM \n
 *         I: CM番号（CMは0固定）  \n
 *
 * @return short 0:正常終了（画面データ確認のため通信処理実行しない）\n
 *               1:正常終了（通信処理実行可能）\n
 *              -1:通信処理実行不可 \n
 *
 * @see ExecFINS()
 *
 */
short IPSSCommunicationStateFlagInspection(	void *pHandle,
											int nPC,
											int nCM )
{
	ASSERT(pHandle != NULL);
	ASSERT(nPC >= 0);
	ASSERT(nCM >= 0);

	PPANEL_RUN_GLOBAL 	pprgGlobal 	= NULL;
	PPANEL_RUN_WINDOW 	pprwGlobal 	= NULL;
	PPANEL_VLK_MSG		ppvmMsg     = NULL;

	/// 初期化処理
	pprgGlobal 	= ((PANEL_USER_DLL*)pHandle)->getprgGlobal();

	/// 各種通信フラグの確認
	if ( pprgGlobal == NULL ) {
		return(-1);							/// Global変数が設定されていない
	}

	pprwGlobal 	= pprgGlobal->getchildrunwindow(0);
	if ( pprwGlobal == NULL ) {
		return(-1);							/// Global変数が設定されていない
	}
	ppvmMsg 	= pprwGlobal->getpvmmsg();

	if ( ppvmMsg == NULL ) {
		return(-1);							/// ppvmMsg変数が設定されていない
	}
	if ( pprwGlobal->getonerrormes() == 1 ) {	///	メッセージエラー中はだめ
		return(-1);
	}
	if ( pprgGlobal->getonerror() == 1 ) {		///	共有メモリエラー中はだめ
		return(-1);
	}

	/// テストモード（画面データ確認）の確認
	if(!pprgGlobal->gettestmode()){
		/// 通常画面処理
		if ( ppvmMsg->bConnectCM[nPC][nCM] == 2 ) {
			return(-1);						///	接続しない
		}
		if ( ppvmMsg->bConnectCM[nPC][nCM] == 0 ) {
			return(-1);						///	接続していない
		}
	} else {
		/// 画面データ確認で呼ばれた場合は、処理せずに抜ける
		return 0;
	}

	return 1;

}

/**
 * 指定されたコマンドをFinsGatewayに対して送信し、受信したデータをPTメモリに書き込む関数です \n
 * コマンド送信する前にFINSレスポンスの空どり処理を実行したのち、FINSコマンドを送信する。
 * @param void *pHandle \n
 *         I: 部品ハンドル
 * @param char *lpString \n
 * 			I: FINSコマンド送信文字列バッファのポインタ \n
 *
 * @return short 0:正常終了／-1:ｴﾗｰ発生(PNLVLA_SendMsgNの戻りが0以外：呼び出し元でﾏｸﾛｴﾗｰとなる）
 *
 * @see ExecFINS() 
 *
 */
short WINAPI IPSSSendReciveCommand(void *pHandle,void *pString)
{
	int 				nPC = 0;					//	PCは0固定
	int 				nCM = 0;					//	CMは0固定
	PPANEL_RUN_GLOBAL 	pprgGlobal 	= NULL;
	PPANEL_RUN_WINDOW 	pprwGlobal 	= NULL;
	PPANEL_VLK_MSG		ppvmMsg     = NULL;
	PANEL_USER_DLL 		pudData		;//= {NULL};/* MMM *//* delete */
	int 				nPoint		= 0;
	int 				iRet		= 0;
	short				nRet		= 0;
	ULONG 				ulNum		= 0;
	ULONG 				ulRet		= 0;
	ULONG 				ulMesIdRec	= 0;

	/// エラー条件
	/// 1)	pprwGlobal変数が設定されていない場合
	/// 2)メッセージエラー中,共有メモリエラー中の場合
	/// 3)通信に接続されていない場合
	/// 4)PNLReadReceiveOnly関数から-1が返された場合
	///   ※通信エラー発生:現状通信ではエラーが発生しないためありえないが、将来拡張のためエラー処理を入れておく
	/// 5)PNLVLA_SendMsgN関数から1以外が返された場合（通信エラー発生）
	///
	/// PNLReadReceiveOnly()関数を使用してＦＩＮＳレスポンスの空どり処理を行う。
	/// 空取り処理が完了したのち以下の処理を実行する。
	/// 
	/// １）PNLReadReceiveOnlt()関数でモニタor書き込みレスポンス受信を実施
	/// ２）PNLVLA_SendMsgN()関数 CMD=0x0400,FUNC=0x0050で送信

	/// パラメータ検査
	if( pHandle == NULL ) 	{ return -1; }
	if( pString == NULL ) 	{ return -1; }

	pprgGlobal 	= ((PANEL_USER_DLL*)pHandle)->getprgGlobal();

	/// 通信処理実行可能か確認
	nRet = IPSSCommunicationStateFlagInspection( pHandle, nPC, nCM );
	TRACE4(("IPSSSendReciveCommand IPSSCommunicationStateFlagInspection " "ret=%d\n", nRet));
	if(nRet < 0 ){
		return(-1);						///	通信処理実行不可能
	} else if ( nRet == 0 ){
		/// 画面データ確認で呼ばれた場合は、処理せずに抜ける
		return 0;
	}

	/// 各種初期化処理
	pprwGlobal 	= pprgGlobal->getchildrunwindow(0);
	ppvmMsg 	= pprwGlobal->getpvmmsg();
	memset( &pudData,0x00, sizeof(PANEL_USER_DLL));
	memset(	ppvmMsg->acRxTxCM, 	0x00, MAX_MESSAGE_COM);

	pprwGlobal->setoncommok(0);				///	メッセージ通信停止

#ifdef NSV100_500
	/// 空取り処理を実行する
	/// モニタもしくは、書込みの応答があれば、すべてのポートからの受信を待つ
	for ( ; pprwGlobal->getcommmode() == 1 || pprwGlobal->getcommmode() == 3 ; )
	{
		//	受信待ちなら受信する
		ppvmMsg = pprwGlobal->getpvmmsg();
		switch(pprwGlobal->getcommmode())
		{
		case 1:				//	読み出し受信
			iRet = PNLReadReceiveOnly(pprwGlobal->getwnd(), pprwGlobal, pprgGlobal, nPC, ppvmMsg);
			if ( iRet == -1 ){
				pprwGlobal->setcommmode(0);
				break;
			}
			break;
		case 3:				//	書き込み受信
			iRet = PNLWriteReceive(pprwGlobal->getwnd(), pprwGlobal, pprgGlobal, nPC, ppvmMsg);
			if ( iRet == -1 )
				pprwGlobal->setcommmode(0);
			break;
		}
		if ( iRet == 0 )
			Sleep(20);			//	CMに処理時間を与える
	}
	if ( iRet == -1 ) {						/// 空取り処理中エラーが発生した場合は、エラーとする
		pprwGlobal->setoncommok(1);			//	メッセージ通信再開
		return(-1);
	}
#else
	if ( pprwGlobal->getcommmode() == 1 || pprwGlobal->getcommmode() == 3 ) {
		pprwGlobal->setcommmode(0);
	}
#endif

	///	通信バッファ使用のため排他セマフォの取得を行う
	WaitForSingleObject(ppvmMsg->hRxTxCM, INFINITE);

	/// 通信へコマンド送信するためのパラメータを作成
	pudData.setprwGlobal(pprwGlobal);
	pudData.setprgGlobal(pprgGlobal);
	nPoint = (int)strlen(( char *)pString);			/// FINSコマンドデータ数を求める
	TRACE4(("IPSSSendReciveCommand nPoint=%d,pString[%s]\n", nPoint, (char *)pString));

	/// FINSパラメータがMAX_MESSAGE_COM( 61440 )メッセージ通信バッファ領域を越えているか確認
	if( nPoint <= 0 || nPoint > MAX_MESSAGE_COM ) {
		pprwGlobal->setoncommok(1);				//	メッセージ通信再開
		///	通信バッファ使用セマフォの開放
		ReleaseMutex(ppvmMsg->hRxTxCM);
		return(-1);
	}

	/// FINSコマンド文字列をメッセージ送信用ワークにコピーする
	strcpy(ppvmMsg->acRxTxCM, (char *)pString);			///	FINSコマンドデータをバッファにコピーする
	ppvmMsg->ulSequence[nPC][nCM] = ppvmMsg->ulSequence[nPC][nCM] +	CM_MAX * MAX_NETPC;
													/// ｼｰｹﾝｽ番号をｾｯﾄ
	TRACE4(("IPSSSendReciveCommand nPoint=%d,acRxTxCM[%s]\n", nPoint, ppvmMsg->acRxTxCM));

	///	FINSコマンドの書き込み送信を実行する
	iRet = PNLVLA_SendMsgN(pprwGlobal, nCM, CMD_SENDRECV, FUNC_FINSREQ,
			ppvmMsg->ulSequence[nPC][nCM], nPoint, ppvmMsg->acRxTxCM, 0,
			pprgGlobal->getvlinks(nPC), PLACE_WRITE_SEND, nPC, 0);

	TRACE4(("IPSSSendReciveCommand PNLVLA_SendMsgN ret=%d\n", iRet));
	///	通信バッファ使用セマフォの開放
	ReleaseMutex(ppvmMsg->hRxTxCM);

	/// 異常リターンの確認
	if(iRet != 1 ) {
		pprwGlobal->setoncommok(1);				//	メッセージ通信再開
		return -1;
	}

	///	FINSコマンドの書き込み結果を得る
	/// F032_5072 2002.11.29 mod by S.nakata : 呼び出し場所をFINSﾏｸﾛからの呼び出しに変更
	iRet = PNLVLA_RecvMsgN(pprwGlobal, nCM, 
						&ulRet, 				/// ﾚｽﾎﾟﾝｽ結果(iRetの値と同じ)
						&ulMesIdRec, 			/// Sendした時のｼｰｹﾝｽ番号
						&ulNum, 				/// 受信ｻｲｽﾞ=0
						ppvmMsg->acRxTxCM,		// 2008.02.18 [NSV800] 播戸:CIP-FINSカプセル化対応でCIP受信領域として流用
						pprgGlobal->getmessagetranstime(),
						pprgGlobal->getvlinks(nPC),
						PLACE_FINS_RECV, nPC);

	/// 異常リターンの確認
	if(iRet != 1 ) {
		pprwGlobal->setoncommok(1);				//	メッセージ通信再開
		return -1;
	}

	/// 終了処理
	pprwGlobal->setoncommok(1);				//	メッセージ通信再開

	return 0;			/// 正常終了

}

/**
 * マクロ情報からFINSコマンド送信文字列に変換する関数です。
 * パラメータ毎に","区切りの文字列として作成する。PTメモリ指定時は、
 *
 * @param void   *pHandle \n
 *         I: 部品ハンドル  \n
 * @param short   sNet \n
 *         I: ネットワークアドレス  \n
 * @param short   sNode \n
 *         I: ノードアドレス  \n
 * @param short   sUnit \n
 *         I: 号機アドレス \n
 * @param void   *pVal \n
 *         I: コマンド送信データ領域のポインタ（コマンド送信用データが文字列が入っている）  \n
 * @param short   sS_leng \n
 *         I: 送信するＦＩＮＳコマンド長  \n
 * @param short   sSource \n
 *         I: コマンド送信を行うＮＳの通信ポート（送信元）(1,2,3)  \n
 * @param short   sRes_offset \n
 *         I: レスポンス格納開始位置オフセット(paddressVで指定されたPTメモリアドレスからのオフセット)  \n
 * @param short   sRes_Leng \n
 *         I: レスポンス格納バイト数(受信データをPTメモリアドレス＋オフセットから指定バイト数分書き込む) \n
 * @param PADDRESS_NUM   paddressV \n
 *         I: レスポンス格納先頭アドレス(レスポンスデータを保存するPTメモリアドレス)  \n
 * @param BOOL   Icf \n
 *         I: レスポンス要／不要ビット（レスポンス不要の場合は、送信のみ）  \n
 * @param char *lpString \n
 * 			O: FINSコマンド送信文字列バッファのポインタ \n
 *
 * @return short 0:正常終了 / -1:変換エラー（レスポンス格納先頭アドレス変換異常時：呼び出し元でﾏｸﾛｴﾗｰとなる）
 *
 * @see ExecFINS()
 *
 */
short IPSSFinsMacroStructToStr(	void *pHandle, 
								short sNet,  
								short sNode,  
								short sUnit,  
								void * pVal,  
								short sS_leng,
								short sSource,
								short sRes_offset,  
								short sRes_Leng,  
								PADDRESS_NUM paddressV,  
								BOOL bIcf, 
								void *pString )
{
	PPANEL_RUN_GLOBAL 	pprgGlobal = NULL;
	PPANEL_RUN_WINDOW 	pprwGlobal = NULL;
	PNLLDSTRUCT2STRING 	procStruct2String = NULL;
	_TCHAR 				sPT_U[(STRING_MAX+1)] = {NULL};
	char 				sPT_M[(STRING_MAX+1)] = {NULL};
	PANEL_USER_DLL 		pudData ;//= {NULL};/* MMM *//* delete */
	int 				nCM = 0;					//	CMは0固定

	/// エラー条件
	/// 1)パラメータが足りない場合
	/// 2)procStruct2String関数が定義されていない場合もしくは戻りが０以外の場合は、エラーとする

	///  FINSマクロ情報を以下の文字列に変換する
	///  pString="1,1,2,28011E0E0095000164,0,1,10,2,$W32768,0"

	/// パラメータ検査
	if( pHandle == NULL ) 	{ return -1; }
	if( sNet < 0 )   		{ return -1; }
	if( sNode < 0 )   		{ return -1; }
	if( sUnit < 0)  		{ return -1; }
	if( pVal == NULL ) 		{ return -1; }
	if( sS_leng < 0	)		{ return -1; }
	if(	sSource < 0 ) 		{ return -1; }
	if(	sRes_offset < 0 )  	{ return -1; }
	if( sRes_Leng < 0 )   	{ return -1; }
	if( paddressV == NULL ) { return -1; }
	if(bIcf != 0 && bIcf != 1){return -1;}
	if( pString == NULL ) 	{ return -1; }

	pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	pprwGlobal = ((PANEL_USER_DLL*)pHandle)->getprwGlobal();

	/// 各種初期化処理
	memset(	sPT_U, 	0x00, (STRING_MAX*2));
	memset(	sPT_M, 	0x00, (STRING_MAX+1));
	memset( &pudData,0x00, sizeof(PANEL_USER_DLL));
	pudData.setprwGlobal(pprwGlobal);
	pudData.setprgGlobal(pprgGlobal);
	
	//	レスポンス格納先頭アドレス(PTメモリ)を文字列に変換する
	procStruct2String = pprgGlobal->getstruct2string(nCM);
	if(procStruct2String == NULL){
		/// PNLLDStringFromLDStruct関数定義がされていない
		return -1;
	}
	if ( procStruct2String(&pudData, &paddressV->data.localdevDev, sPT_U, 0) == 0 ) {
		/// 与えたアドレス情報がサポートしているデバイス種別以外であった場合エラー
		return -1;
	}
	/// 取得したUNICODE文字列データをマルチバイトデータに変換する
#ifdef _UNICODE
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, sPT_U, 
		-1, sPT_M, STRING_MAX, NULL, NULL);
#else
	strcpy( sPT_M, sPT_U );
#endif

	/// todo . 2010/04/09 NSの通信ポート（送信元）を検査する。
	/// イーサネットの場合のみ検査を行い、指定されたホスト番号がホスト登録されていなければ登録されて
	/// いる先頭のホスト番号にする
	extern BOOL PNLCheckHostID( void* pHandle, WORD wHostID );
//printf("IPSSFinsMacroStructToStr sSource[%d]\n",sSource);
	if( sSource>=NS_PORT_ETN_NUM ) {
		int i;
		WORD wTotalHost = (WORD)PNLLDGetHostTotalNum();
		WORD wHostID	= (WORD)sSource;
		for ( i=0; i<wTotalHost ; wHostID++ ){
			if( PNLCheckHostID( pHandle, wHostID ) ) {
				break;
			}
		}
//printf("IPSSFinsMacroStructToStr wHostID[%d],wTotalHost[%d]\n",wHostID,wTotalHost);
		if( i < wTotalHost ) {
			sSource = wHostID;
		}
	}

	///  FINSマクロ情報を以下の文字列に変換する
	///  pString="1,1,2,28011E0E0095000164,0,1,10,2,$W32768,0"
	sprintf((char *)pString,"%d,%d,%d,%s,%d,%d,%d,%d,%s,%d",
			sNet,sNode,sUnit,pVal,sS_leng,sSource,sRes_offset,sRes_Leng,sPT_M,bIcf);
	
	TRACE4(("IPSSFinsMacroStructToStr pString[%s]\n", pString));

	/// 終了処理
	return 0;
}

/**
 * 通信処理から書き込みリトライ状態を取得する関数です。\n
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
 * @see EventParts()
 * @note 2003.04.03 add ON/OFF連打時の書き込みﾊﾞｯﾌｧあふれ対策
 */
int IPSSGetDeviceWriteWaiting( void *pHandle, int *pMax, int *pNow )
{
	/// 構造改善では、ﾃﾞｰﾀﾓｼﾞｭｰﾙから値を取得するように変更する必要あり！！
	/// ※_CM_GLOBALSから取得
	return ( PNLLDGetWaitingForWriteInDemand( pHandle,pMax,pNow ) );
}
/**
 * 指定されたコマンドを通信タスクに対して送信する関数です \n
 * ただし、送信先は、SerialA／SerialBﾎﾟｰﾄのみとし送信結果を受信しないこととする。
 * @param void *pHandle \n
 *		I: 部品ハンドル
 * @param short sHostID \n
 * 		I: Host番号(1:SerialA,2:SerialB) \n
 * @param schar *cNTLK \n
 * 		I: 送信ｺﾏﾝﾄﾞ \n
 * @param short nPoint \n
 * 		I: 送信ｺﾏﾝﾄﾞｻｲｽﾞ \n
 *
 * @return short 1:正常終了／-1:ｴﾗｰ発生(PNLVLA_SendMsgN失敗）
 *
 * @see ForOmronSystemCheck()
 * @todo 1. 2005.06.13 APT04-166 不具合修正派生(V5と同様にRUN側でServiceの設定も確認する)
 */
/// [NSV800] 20080324 FINSのCPROC経由通信
short IPSSFsPlcEntrySend(  void *pHandle, short sHostID, char *cNTLK, short dataSize)
{
	int 				nPC = 0;					//	PCは0固定
	int 				nCM = 0;					//	CMは0固定
	PPANEL_RUN_GLOBAL 	pprgGlobal 	= NULL;
	PPANEL_RUN_WINDOW 	pprwGlobal 	= NULL;
	PPANEL_VLK_MSG		ppvmMsg     = NULL;
	PANEL_USER_DLL 		pudData		;//= {NULL};/* MMM *//* delete */
	int 				nPoint		= 0;
	int 				iRet		= 0;
	short				nRet		= 0;


	/// パラメータ検査
	if( pHandle == NULL ) 	{ return -1; }
	if( cNTLK == NULL ) 	{ return -1; }

	pprgGlobal 	= ((PANEL_USER_DLL*)pHandle)->getprgGlobal();

	/// todo 1. [APT04-166]
	/// SBの基本動作にチェックがついていない場合、処理しない
	extern int getNSBBasic();
	if (getNSBBasic() == 0) {return -1;}
	///  FGWAPT.INIの"Service"にNTLK0|NTLK1が設定されているか確認
	char 	szBuf[256];
	GetIniData( CmuIni[16], szBuf );
	if( sHostID == 1 ) {
		if ( GetSerialA( szBuf ) != PRT_NTLK1 ) {return -1;}
	} else {
		if ( GetSerialB( szBuf ) != PRT_NTLK1 ) {return -1;}
	}

	/// 通信処理実行可能か確認
	nRet = IPSSCommunicationStateFlagInspection( pHandle, nPC, nCM );
	if(nRet < 0 ){
		return(-1);						///	通信処理実行不可能
	} else if ( nRet == 0 ){
		/// 画面データ確認で呼ばれた場合は、処理せずに抜ける
		return 0;
	}

	/// 各種初期化処理
	pprwGlobal 	= pprgGlobal->getchildrunwindow(0);
	ppvmMsg 	= pprwGlobal->getpvmmsg();
	memset( &pudData,0x00, sizeof(PANEL_USER_DLL));
	memset(	ppvmMsg->acRxTxCM, 	0x00, MAX_MESSAGE_COM);

	pprwGlobal->setoncommok(0);				///	メッセージ通信停止

	/// 通信へコマンド送信するためのパラメータを作成
	/// int HostNo
	/// short len
	/// char cmd[256]
	pudData.setprwGlobal(pprwGlobal);
	pudData.setprgGlobal(pprgGlobal);

	/// コマンド文字列をメッセージ送信用ワークにコピーする
	nPoint = dataSize+4;
	/// FINSパラメータがMAX_MESSAGE_COM( 61440 )メッセージ通信バッファ領域を越えているか確認
	if( nPoint <= 0 || nPoint > MAX_MESSAGE_COM ) {
		pprwGlobal->setoncommok(1);				//	メッセージ通信再開
		return -1 ;
	}


	short HostSendReceiveData( short sNetAdd, short sNodeAdd, short  sUnitAdd,
					   PBYTE pbSendBuf, short sSize,
					   PBYTE pbHeadBuf, PBYTE pbGetBuf, DWORD timeout, short hostNo );

	short	sNet = (sHostID == 1) ? 111 : 112;
	BYTE	sHead[256];
	
	TRACE4(("*************IPSSFsPlcEntrySend*************\n"));
	HostSendReceiveData( sNet, 1, 0, (PBYTE)cNTLK, dataSize, sHead, NULL, 1000, sHostID );



	/// 終了処理
	pprwGlobal->setoncommok(1);				//	メッセージ通信再開

	return 1;			/// 正常終了

}

/**
 * 通信上エラーが発生しているかどうか確認する関数です \n
 * ただし、CPROCからイベントがあがった場合に呼び出される。
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *		I: RUNグローバル構造体のポインタ
 * @return short 1:正常終了／-1:パラメータ異常
 *
 * @see GetMessageW:CprocEventProc()
 * @todo 1. 2004.12.13 [NSV620]:通信性能改善Ⅱ(ｲﾝﾁﾝｸﾞ性能向上対策)
 *
 */
short PNLComErrorCheck(  PPANEL_RUN_GLOBAL pprgGlobal )
{
	PANEL_USER_DLL pudData;
	PPANEL_RUN_WINDOW pprwGlobal;
	if( !pprgGlobal ) return (-1);
	pudData.setprwGlobal(pprgGlobal->getchildrunwindow(0));
	pudData.setprgGlobal(pprgGlobal);
	/// todo 1. [NSV620]通信性能改善Ⅱ(CPROCからのｲﾍﾞﾝﾄがあれば通信状態をﾓﾆﾀに変更)
	pprwGlobal = pprgGlobal->getchildrunwindow(0);
//printf("PNLComErrorCheck nCommMode[%d]\n",pprwGlobal->getcommmode());
	if(pprwGlobal && pprwGlobal->getcommmode()==3) {	// 書込み応答待ちの時
		pprwGlobal->setcommmode(0);		// 次回は読み出し送信
	}

	VLA_ExErrorChk(&pudData) ;
	return(1);
}
#endif

/**
 * ＰＬＣに対して０１０１コマンドを発行し、ＰＬＣデータを取得する関数です \n
 * 指定パラメータをアドレスＮＵＭに変換し通信処理に対して読出し要求を発行する。
 * @param void *pHandle 	I: 部品ハンドル
 * @param short h  			I: Host番号(0:内部ﾒﾓﾘ,1:SerialA,2:SerialB,3以降:ETN,CLK)
 * @param short ch   		I: ﾎｽﾄｱﾄﾞﾚｽ種別
 * @param long addr   		I: ｱﾄﾞﾚｽ(0-32767)
 * @param short r	 		I: ﾘﾚｰ番号(0-15)
 * @param short nFlag 		I: ﾏｸﾛObjﾌﾗｸﾞ(1=Bit OM,2=Word OM,3=Long OM)
 * @param ADDRESS_NUM pAddrNum	O: 変換結果
 *
 * @return int 1:正常終了／-1:変換失敗
 *
 * @see ExecReadHostB､ExecReadHostW
 * @note NSV6.1 YKK対応で追加
 *
 */
#define BIT_F		1		/* Bit OM */
#define WORD_F		2		/* Word OM */
#define LONG_F		3		/* Long OM */
int IPSSGetPlcData(void *pHandle, short h, short ch, long addr, short r, short n, short nFlag, void *pVal, int *mres, int *sres)
{
	ADDRESS_NUM addressV;
	int nCM=0;
		
	/// パラメータ検査
	if( pHandle == NULL ) 	{ return -1; }
	if( pVal == NULL ) { return -1; }
	PPANEL_USER_DLL ppudData=NULL;
	PPANEL_RUN_GLOBAL pprgGlobal=NULL;
	ppudData = (PPANEL_USER_DLL)pHandle;

	*mres=0;
	*sres=0;
#ifdef _LINUX
	pprgGlobal = ppudData->getprgGlobal();
	if( !pprgGlobal ) {	return -1;}
	pprgGlobal->getpara2struct(nCM)(  pHandle, h, ch, addr, r, nFlag, &addressV );	

#else
	pprgGlobal = ppudData->pprgGlobal;
	if( !pprgGlobal ) {	return -1;}
	if( !pprgGlobal->procPara2Struct[nCM] ) {	return -1;}
	pprgGlobal->procPara2Struct[nCM](  pHandle, h, ch, addr, r, nFlag, &addressV );
#endif
	IPSSGetMemData(pHandle,&addressV,pVal,n,0, INVALID_CHECK, false );
	if( wincmn->getnNowError1() ){
#ifdef _LINUX
		*mres=(pprgGlobal->getnFinsResponse()>>8&0xFF);
		*sres=(pprgGlobal->getnFinsResponse()&0xFF);
#endif
		return -1;
	}
	return 1;							// PTメモリ読み出し正常終了
}

/**
 * ＰＬＣに対して０１０２コマンドを発行し、ＰＬＣにデータを書き込む関数です \n
 * 指定パラメータをアドレスＮＵＭに変換し通信処理に対して書込み要求を発行する。
 * @param void *pHandle 	I: 部品ハンドル
 * @param short h  			I: Host番号(0:内部ﾒﾓﾘ,1:SerialA,2:SerialB,3以降:ETN,CLK)
 * @param short ch   		I: ﾎｽﾄｱﾄﾞﾚｽ種別
 * @param long addr   		I: ｱﾄﾞﾚｽ(0-32767)
 * @param short r	 		I: ﾘﾚｰ番号(0-15)
 * @param short nFlag 		I: ﾏｸﾛObjﾌﾗｸﾞ(1=Bit OM,2=Word OM,3=Long OM)
 * @param ADDRESS_NUM pAddrNum	O: 変換結果
 *
 * @return int 1:正常終了／-1:変換失敗
 *
 * @see ExecWriteHostB、ExecWriteHostW
 * @note NSV6.1 YKK対応で追加
 *
 */
int IPSSSetPlcData(void *pHandle, short h, short ch, long addr, short r, short n, short nFlag, void *pVal, int *mres, int *sres)
{
	ADDRESS_NUM addressV;
	int nCM=0;
		
	/// パラメータ検査
	if( pHandle == NULL ) 	{ return -1; }
	if( pVal == NULL ) { return -1; }
	PPANEL_USER_DLL ppudData=NULL;
	PPANEL_RUN_GLOBAL pprgGlobal=NULL;
	ppudData = (PPANEL_USER_DLL)pHandle;
	*mres=0;
	*sres=0;
#ifdef _LINUX
	pprgGlobal = ppudData->getprgGlobal();
	if( !pprgGlobal ) {	return -1;}
	pprgGlobal->getpara2struct(nCM)(  pHandle, h, ch, addr, r, nFlag, &addressV );
#else
	pprgGlobal = ppudData->pprgGlobal;
	if( !pprgGlobal ) {	return -1;}
	if( !pprgGlobal->procPara2Struct[nCM] ) {	return -1;}
	pprgGlobal->procPara2Struct[nCM](  pHandle, h, ch, addr, r, nFlag, &addressV );
#endif
	IPSSSetMemData(pHandle,&addressV,pVal,n,0, INVALID_CHECK, false );
	if( wincmn->getnNowError1() ){
#ifdef _LINUX
		*mres=(pprgGlobal->getnFinsResponse()>>8&0xFF);
		*sres=(pprgGlobal->getnFinsResponse()&0xFF);
#endif
		return -1;
	}
	return 1;							// PTメモリ読み出し正常終了
}

/**
 * 通信上エラーが発生しているかどうか確認する関数です \n
 * ただし、CPROCからイベントがあがった場合に呼び出される。
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *		I: RUNグローバル構造体のポインタ
 * @param int nType \n
 *		I: 初期化種類(0-5=予約,6=$HB,7=$HW)
 * @return short 0:正常終了/-1:パラメータ異常/-2:メモリ不足/-3:書込み異常
 *
 * @see ForOmronSystemCheck()
 *
 * @note 2004.10.18 [NSV6.03]$HB/$HW初期化機能対応により追加
 */
short PNLPTMemClear(  PPANEL_RUN_GLOBAL pprgGlobal, int nType )
{
	PANEL_USER_DLL pudData;
	if( !pprgGlobal ) { return (-1); }
	pudData.setprwGlobal(pprgGlobal->getchildrunwindow(0));
	pudData.setprgGlobal(pprgGlobal);

	u_int16	*addr;
	error_code	ec;
	u_int16		prior,age,group,user;
	int32		sched;
	process_id	pid;

	if((ec = _os_id(&pid, &prior, &age, &sched, &group, &user)) != 0){
		return(-3);
	}
	addr = (u_int16 *)START_SRAM_ADD;
	if((ec = _os_permit((void *)addr, SRAM_AREA_SIZE, 
				(u_int32) (MP_OWNER_READ|MP_OWNER_WRITE), pid)) != 0){
		return(-3);
	}

//==============================================================
//  [NSV3 Porting] : Contiguous memory allocation
//==============================================================
#ifdef _LINUX
	short clear[1024] = {0};	//[NSv3 Porting] Contiguous memory with 0 initialization
#endif
	bool 		bret;			//to check function return status
	HANDLE		hMem;			//Handler for memory location
	EM_ADDRESS	adr;			//structure variable
	SHORT 		sSend = 0;		//value to set
	DWORD 		size = 0;		//To receive size of byte buffer
	u_int16		cnt = 0;		//To count bits

	switch(nType){
	case SMEM_OM_HB:
		/// $HB0-8191(SRAM:$A8073800-$A8073BFF)
//[NSV3 Porting] initializing $HB memory
#ifndef _LINUX
		memset((char *)AREA_HBUSR_START,0,(AREA_HBUSR_END-AREA_HBUSR_START+1));	/* $HB ﾕｰｻﾞ領域初期化 */
#else /* _LINUX */
		VLA_EvntWrite(SMEM_OM_HB,0,512,clear);
#endif /* _LINUX */
		break;
	case SMEM_OM_HW:
		/// $HW0-8191(SRAM:$A8074000-$A8077FFF)
		//===============================================================
		//[NSV3 Porting]:: Initializing $HW memory
		//===============================================================
//[NSV3 Porting] initializing $HW memory
#ifndef _LINUX
		memset((char *)AREA_HWUSR_START,0,(AREA_HWUSR_END-AREA_HWUSR_START+1));	/* $HW ﾕｰｻﾞ領域初期化 */
#else /* _LINUX */
		for(int i=0;i<8;i++){
			VLA_EvntWrite(SMEM_OM_HW,i*1024,1024,clear);
		}
#endif /* _LINUX */
		break;
	default:
		return (-1);
	}
	return(0);
}

/**
 * アドレスデコード情報のポインタをRUNグローバル領域に格納する関数です \n
 * @param void *pHandle \n
 *         I: 部品ハンドルのポインタ
 * @param void *pAreaData \n
 *		   I: ﾃﾞﾊﾞｲｽﾃﾞｺｰﾄﾞ情報のﾎﾟｲﾝﾀ
 * @return TRUE:OK/FALSE:NG
 *
 * @see PNLLDGetAreaList()
 *
 * @note 2005.03.03 [NSV7]ﾏﾙﾁﾍﾞﾝﾀﾞ対応
 */
int IPSSSetPlcAreaList(void *pHandle, void *pAreaData)
{
	if( pHandle == NULL ) 	{ return (FALSE); }
	PPANEL_USER_DLL ppudData=NULL;
	PPANEL_RUN_GLOBAL pprgGlobal=NULL;

	ppudData = (PPANEL_USER_DLL)pHandle;
	pprgGlobal = ppudData->getprgGlobal();
	if( !pprgGlobal ) {	return (FALSE);}
	pprgGlobal->setpPlcAreaList(pAreaData);
	return (TRUE);
}

/**
 * RUNグローバル領域に格納されているアドレスデコード情報のポインタを返す関数です \n
 * @param void *pHandle \n
 *         I: 部品ハンドルのポインタ
 * @param WORD *pTotal \n
 *		   O: 登録個数を返すポインタ
 * @return void* PAREALIST_FILE_DATA ≠NULL(正常)/=NULL(異常)
 *
 * @see PNLLDStringFromLDStruct()
 *
 * @note 2005.03.03 [NSV7]ﾏﾙﾁﾍﾞﾝﾀﾞ対応
 */
void* IPSSGetPlcAreaList(void *pHandle, WORD *pTotal)
{
	if( pHandle == NULL ) 	{ return (NULL); }
	PPANEL_USER_DLL ppudData=NULL;
	PPANEL_RUN_GLOBAL pprgGlobal=NULL;
	PPLC_AREALIST_DATA pAreaData=NULL;

	ppudData = (PPANEL_USER_DLL)pHandle;
	pprgGlobal = ppudData->getprgGlobal();
	if( !pprgGlobal ) {	return (NULL);}
	pAreaData=(PPLC_AREALIST_DATA)pprgGlobal->getpPlcAreaList();
	if( !pAreaData ) {	return (NULL);}

	*pTotal=pAreaData->wTotalHost;
	return((void*)pAreaData->pAreaList);
}

// ==========================================================================
/**
 * PNLAllocAreaList() \
 * アドレス文字列変換用デコードファイルからデータ取得しRUNグローバルに取り込む関数です。\n
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *         I: RUNグローバルのポインタ
 * @return BOOL TRUE:OK/FALSE:NG
 * @see 
 * @note 2003.03.03 [NSV7]ﾏﾙﾁﾍﾞﾝﾀﾞ対応
*/
BOOL PNLAllocPlcAreaList (PPANEL_RUN_GLOBAL pprgGlobal)
{
	FILE 					*fp;
	AREA_LIST_FILE_HEADER 	hfHeader={0};
	PPLC_AREALIST_DATA		pPlcAreaList=NULL;
	int	ret;
#ifdef	NB_V1
	AREA_LIST_FILE_DATA	 	stData_dmy={0};
#endif

	if( pprgGlobal == NULL ){
		return(FALSE);
	}
	PANEL_USER_DLL 		pudData		;
	memset(&pudData,0,sizeof(pudData));
#ifdef _LINUX
	CHAR 					szSubProjectPath[STRING_MAX_CHAR]="";
	pudData.setprgGlobal(pprgGlobal);
	/// /fr0/run/Area_List.defファイルのOPEN
#ifndef _LINUX
	sprintf( szSubProjectPath,MAKE_PROJ_PATH_APTR1"/Area_List.def",0);
#else //_LINUX
	sprintf( szSubProjectPath,"/fr0/run/%s",AREA_LIST_FILE_FNAME);
#endif //_LINUX
	fp = fopen( szSubProjectPath, "rb" );
	if( fp == NULL ){
		return(FALSE);
	}
#else
	TCHAR					szSubProjectPath[_MAX_PATH + 1];
	pudData.pprgGlobal = pprgGlobal;
	_stprintf (szSubProjectPath, _T("%s"),AREA_LIST_FILE_FNAME);
//	_stprintf (szSubProjectPath, _T("%s\\%s"), IPSSGetProjectPath (&pudData),AREA_LIST_FILE_FNAME);
	// ホストデータのパスを保存する(プロジェクト変更を検知するため)
	fp = _tfopen(szSubProjectPath, TEXT("rb"));
	if( fp == NULL ){
		return(FALSE);
	}
#endif
	/// ヘッダ情報読出し
	memset(&hfHeader,0,sizeof(AREA_LIST_FILE_HEADER));
	ret = (int)fread( &hfHeader,(int)sizeof(AREA_LIST_FILE_HEADER),1,fp );
	if (ret != 1) {	
		goto ERROR_PROC;
	}
#ifdef CPU_BIGEND
	IPSSChgEndian16( (short *)&hfHeader.wFileVersion );
#endif /* CPU_BIGEND */
	if( hfHeader.wFileVersion != AREA_FILE_VERSION ){
		goto ERROR_PROC;
	}
#ifdef CPU_BIGEND
	IPSSChgEndian16( (short *)&hfHeader.wTotalHost );
#endif /* CPU_BIGEND */
	if(hfHeader.wTotalHost==0) {
		goto ERROR_PROC;
	}

	/// 登録数分の格納領域を確保
	pPlcAreaList = (PPLC_AREALIST_DATA)malloc(sizeof(PLC_AREALIST_DATA));
	if (pPlcAreaList == NULL) {
		goto ERROR_PROC;
	}
	pPlcAreaList->wTotalHost=hfHeader.wTotalHost;
	pPlcAreaList->pAreaList = (PAREA_LIST_FILE_DATA)malloc(sizeof(AREA_LIST_FILE_DATA)*hfHeader.wTotalHost);
	if (pPlcAreaList->pAreaList == NULL) {
		goto ERROR_PROC;
	}
	memset(pPlcAreaList->pAreaList,0,(sizeof(AREA_LIST_FILE_DATA)*hfHeader.wTotalHost));

	/// 全デコードデータ部読出し
#ifdef SH_4
#ifdef	NB_V1
	stData_dmy={0};
#else
	AREA_LIST_FILE_DATA	 	stData_dmy={0};
#endif
	for( int i = 0; i < hfHeader.wTotalHost; i++ ){
		ret = fread( &stData_dmy, SZ_AREA_LIST_FILE_DATA,1,fp );
		if (ret != 1) {
			goto ERROR_PROC;
		}
		cpy_AREA_LIST_TABLE( (void *)&pPlcAreaList->pAreaList[i] , (void *)&stData_dmy);
#ifdef CPU_BIGEND
		chg_AREA_LIST_TABLE( (void *)&pPlcAreaList->pAreaList[i]  );
#endif /* CPU_BIGEND */
	}
#else /* SH_4 */
	ret = (int)fread( pPlcAreaList->pAreaList, (int)sizeof(AREA_LIST_FILE_DATA),hfHeader.wTotalHost,fp );
	if (ret != hfHeader.wTotalHost) {
		goto ERROR_PROC;
	}
#endif /* SH_4 */

	/// RUNのGlobal領域へポインタをセットする
	IPSSSetPlcAreaList(&pudData,(void*)pPlcAreaList);

	/// 正常終了処理
	fclose(fp);
	return TRUE;

	/// 異常終了処理
ERROR_PROC:
	if(pPlcAreaList) {
		if(pPlcAreaList->pAreaList) {
			free(pPlcAreaList->pAreaList);
		}
		free(pPlcAreaList);
	}
	fclose(fp);
	return FALSE;
}

// ==========================================================================
/**
 * PNLFreePlcAreaList()
 * RUNグローバル領域に格納されているアドレスデコード情報の領域を開放する関数です \n
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *         I: RUNグローバルのポインタ
 * @return NONE
 *
 * @see PNLReleaseVlinksBuf()
 *
 * @note 2005.03.03 [NSV7]ﾏﾙﾁﾍﾞﾝﾀﾞ対応
 */
void PNLFreePlcAreaList(PPANEL_RUN_GLOBAL pprgGlobal)
{

	if( !pprgGlobal ) {	return ;}

	PPLC_AREALIST_DATA pAreaData=NULL;
#ifdef _LINUX
	pAreaData=(PPLC_AREALIST_DATA)pprgGlobal->getpPlcAreaList();
#else
	pAreaData=(PPLC_AREALIST_DATA)pprgGlobal->pPlcAreaList;
#endif
	if( !pAreaData ) {	return ;}

	free(pAreaData->pAreaList);
	free(pAreaData);
#ifdef _LINUX
	pprgGlobal->setpPlcAreaList(NULL);
#else
	pprgGlobal->pPlcAreaList=NULL;
#endif
}

// ==========================================================================
/**
 * PNLGetBackGroundMonitor()
 * 指定した画面番号の裏でモニタするものがあるかどうかを返す関数です
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *         I: RUNグローバルのポインタ
 * @param WORD wPage \n
 *         I: 画面番号(ﾕｰｻﾞ画面:0～3999、ｼｰﾄ画面:4086～4095、既存ｼｽﾃﾑ画面:4000～4085、\n
 *                     拡張ｼｰﾄ画面:4096～4200、新ｼｽﾃﾑ画面:4201～4499)
 * @return int nInfo \n
 *				nInfo = １１１１１
 *				        ↑↑↑↑↑
 *				        ｜｜｜｜└ 0:無し 1:アラーム監視モニタ
 *				        ｜｜｜└-- 0:無し 1:データログ監視モニタ
 *				        ｜｜└---- 0:無し 1:データブロック監視モニタ
 *				        ｜└------ 0:無し 1:プロジェクトトリガ監視モニタ
 *				        └－------ 0:無し 1:$SB/$SWモニタ監視モニタ
 *
 * @see 
 * @todo 1. 2006.09.05 [NSV660A]ｲﾋﾞﾃﾞﾝ対応（V6268からの変化点)
 * @note 2005.03.16 [NSV7]NSJ対応用に追加
 */
// 2006.06.06	[NSV6266A]イビデン対応
extern SHORT 	WINAPI VLA_TR1001( VOID );
int PNLGetBackGroundMonitor(PPANEL_RUN_GLOBAL pprgGlobal, WORD wPage)
{
	int nInfo=0;

	if( !pprgGlobal ) {	return ;}
	/// 画面番号を調べて、裏でモニタするものを返す。
	if( (PAGE_USER_MIN<=wPage && wPage<=PAGE_USER_MAX) ||				// ﾕｰｻﾞ画面範囲
	    (PAGE_SHEET_MIN<=wPage && wPage<=PAGE_SHEET_MAX) ||				// ｼｰﾄ画面
	    (PAGE_EXTSHEET_MIN<=wPage && wPage<=PAGE_EXTSHEET_MAX) ) {		// 拡張ｼｰﾄ画面
		nInfo=(ALARM_MONITOR_FALG|DLOG_MONITOR_FALG|DBLK_MONITOR_FALG|PTRG_MONITOR_FALG|SBSW_MONITOR_FALG);
	} else if( (PAGE_SYSMENU_MIN<=wPage && wPage<=PAGE_SYSMENU_MAX) ){	// 既存ｼｽﾃﾑ画面
		/// ﾕｰｻﾞ画面上にﾃﾝｷｰ等表示された場合は、常時ﾛｸﾞ等止めない
		if(	(PNLIsSystemMenu(pprgGlobal,-1)==0) && 
			(PNLIsPopupPage(pprgGlobal->getprojectdata(),wPage)>0) ) {
			nInfo=(ALARM_MONITOR_FALG|DLOG_MONITOR_FALG|DBLK_MONITOR_FALG|PTRG_MONITOR_FALG|SBSW_MONITOR_FALG);
		} else {
			/// todo 1. [NSV660A] Connecting画面のときは、SB/SW監視する
			if( ( pprgGlobal->getsbswinit() == 1 && VLA_TR1001() == NO_ERROR && wPage == IDOL_PANEL_NO )
			|| ( pprgGlobal->getNexTSPLCCheck() == 1 && VLA_TR1001() == NO_ERROR && wPage == IDOL_PANEL_NO ) ) {
				nInfo=(SBSW_MONITOR_FALG);
			} else {
				nInfo=0;
			}
		}
	} else if( (PAGE_EXTSYSMENU_MIN<=wPage && wPage<=PAGE_EXTSYSMENU_MAX) ) {// 新ｼｽﾃﾑ画面
		nInfo=0;
	} else {
		nInfo=0;
	}
	return nInfo;
	
}


/**
**	@brief	通信テスト機能からCIPホスト宛てに任意コマンドを送信するためのAPI
**	@brief	処理内容は、IPSSFsPlcEntrySend()およびIPSSSendReciveCommand()から流用
**
**	IPSSFsPlcEntrySend()は、レスポンスなし
**	IPSSSendReciveCommand()は、レスポンスあり
**
**	@param	[in]	void*	pvPnlHndl	部品ハンドラへのポインタ
**	@param	[in]	BYTE*	NetPath		送信先CIPホストのネットワークパス(NIL終端文字列形式)
**	@param	[in]	BYTE*	CipCmd		送信CIPコマンドメッセージ(バイト長指定方式)
**	@param	[in]	short	CmdLen		送信CIPコマンドメッセージのバイト長
**	@param	[in]	BYTE*	CipRsp		受信CIPレスポンスの格納バッファポインタ
**	@param	[i/o]	short*	RspLen		[in]受信CIPレスポンスの格納バッファの最大長/[out]受信有効バイト長
**	@param	[in]	long	nSid		送信メッセージのSID
**	@param	[in]	long	nTimeOut	受信待ちタイムアウト時間(単位:ms)
**	@return			bool	true/false	送受信成功 / 何かのエラー
**
*/

extern PPANEL_RUN_GLOBAL	pprgGlobalData;

bool IPSSCipMsgSend( void* pvPnlHndl, BYTE* NetPath, BYTE* CipCmd, short CmdLen, BYTE* CipRsp, short &RspLen, long &nSid, long nTimeOut )
{
	int 				nPC = 0;					//	PCは0固定
	int 				nCM = 0;					//	CMは0固定
	PPANEL_RUN_GLOBAL 	pprgGlobal = ((PANEL_USER_DLL*)pvPnlHndl)->getprgGlobal();
	PPANEL_RUN_WINDOW 	pprwGlobal = ((PANEL_USER_DLL*)pvPnlHndl)->getprwGlobal();
	PPANEL_VLK_MSG		ppvmMsg = NULL;
	PANEL_USER_DLL 		pudData;
	int 				iRet;
	short				nRet;
	ULONG				RspLenTmp;

	TRACE4(("IPSSCipMsgSend(NetPath=%X,CipCmd=%X,CmdLen=%d,CipRsp=%X,RspLen=%d,nSid=%d,nTimeOut=%d)\n", NetPath, CipCmd, CmdLen, CipRsp, RspLen, nSid, nTimeOut ));

	/// パラメータ検査
	if( NetPath == NULL )	{ return false; }
	if( CipCmd  == NULL )	{ return false; }
	if( CipRsp  == NULL )	{ return false; }
	if( CmdLen   <= 0 )		{ return false; }
	if( nTimeOut <  0 )		{ return false; }
	// 2008.02.18 [NSV800] 播戸:UserCmdMemory上のメッセージデータ構造をCprocCommTestMsgクラス化

	RspLenTmp = RspLen;
	RspLen = 0;

	/// 各種初期化処理
	pprwGlobal	= pprgGlobal->getchildrunwindow(0);
	ppvmMsg		= pprwGlobal->getpvmmsg();

	///	メッセージ通信停止
	pprwGlobal->setoncommok(0);
	if ( (pprwGlobal->getcommmode() == 1) || (pprwGlobal->getcommmode() == 3) ) {
		pprwGlobal->setcommmode(0);
	}

	///	通信バッファ使用のため排他セマフォの取得を行う
	WaitForSingleObject(ppvmMsg->hRxTxCM, INFINITE);

	// 2008.02.18 [NSV800] 播戸:UserCmdMemory上のメッセージデータ構造をCprocCommTestMsgクラス化
	// CIP通信テスト用パラメータ構造体を作成し、Run→Cproc間メッセージのバッファ先頭にコピー
	CprocCommTestCmd	cmds( ppvmMsg->acRxTxCM );
	cmds.setTimeOut( nTimeOut );
	cmds.setSID( nSid );

	///	ルートパスをセット
	cmds.setRoutePath( (char*)NetPath );

	///	コマンドデータをセット
	cmds.setCmndLen( CmdLen );
	cmds.setCommand( (char*)CipCmd, CmdLen );
	CmdLen = cmds.getSize();

	TRACE4(("IPSSCipMsgSend# CmdLen=%d\n", CmdLen ));

	/// Cprocへのコマンドが最大メッセージ長を越えていないか確認
	if( CmdLen > MAX_MESSAGE_COM ) {
		pprwGlobal->setoncommok(1);				//	メッセージ通信再開
		///	通信バッファ使用セマフォの開放
		ReleaseMutex(ppvmMsg->hRxTxCM);
		return false;
	}

	ppvmMsg->ulSequence[nPC][nCM] += (CM_MAX * MAX_NETPC);

	///	Cipコマンド送信を実行する
	iRet = PNLVLA_SendMsgN(pprwGlobal, nCM, CMD_USERCMD, FUNC_CIPSREQ
			, ppvmMsg->ulSequence[nPC][nCM], CmdLen, ppvmMsg->acRxTxCM
			, 0, pprgGlobal->getvlinks(nPC), PLACE_WRITE_SEND, nPC, nTimeOut);
	TRACE4(("IPSSCipMsgSend@PNLVLA_SendMsgN:iRet=%d\n", iRet));

	///	通信バッファ使用セマフォの開放
	ReleaseMutex(ppvmMsg->hRxTxCM);

	if(iRet == 1 ) {
		/// CIPコマンドの送信に成功した場合
		///	CIPコマンドに対するCIPレスポンスを得る
		ULONG 	ulRet = 0;
		ULONG 	ulMesIdRec;
		// 2008.02.18 [NSV800] 播戸:CIP通信テスト対応
		extern void		Ts_TestLamp_recv(short val);
		CprocCommTestRsp	resp( ppvmMsg->acRxTxCM );

		/// CIP通信テスト画面の送受信中ランプの表示状態を「受信待ち」状態にする($TR899=2)
		Ts_TestLamp_recv(2);

		iRet = PNLVLA_RecvMsgN(pprwGlobal, nCM, &ulRet, &ulMesIdRec, &RspLenTmp, ppvmMsg->acRxTxCM
				, pprgGlobal->getmessagetranstime(), pprgGlobal->getvlinks(nPC), 0, nPC);
		TRACE4(("IPSSCipMsgSend@PNLVLA_RecvMsgN:iRet=%d, RspLen=%d\n",iRet,RspLenTmp));

		// 2008.02.18 [NSV800] 播戸:UserCmdMemory上のメッセージデータ構造をCprocCommTestMsgクラス化
		if ( (resp.infMinSize <= RspLenTmp) && (RspLenTmp <= RspLen) ){
			// 返ってきたレスポンスの長さがおかしい
			iRet == 0;
		}

		if ( iRet == 1 ){
			// 受信に成功
			int	len = resp.getRespLen();

			RspLen = 0;
			if ( len <= RspLenTmp ){
				// 呼出側の受信データ格納領域に収まる範囲なら
				memcpy( CipRsp, resp.getResponse(), len );
				RspLen = len;
				nSid = resp.getSID();
			}
		}
	}

	/// 終了処理
	pprwGlobal->setoncommok(1);				//	メッセージ通信再開

	/// 異常リターンの確認
	if( iRet != 1 ) {
		return false;
	}

	return true;			/// 正常終了
}
