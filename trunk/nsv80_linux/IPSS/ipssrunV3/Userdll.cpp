// ============================================================================
// @(h) USERDLL.cpp

//	
//	ユーザDLLロード
//	

#include "IPSSCommonInclude.h"
#include "ProtUserFuncRun.h"
#include "ProtUserFuncKey.h"
#include "ProtUserDefRun.h"
//#include <resource.h>
#include "RCDLLH.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#ifdef	_LINUX
/*
	OS-9用としてスタティックリンクで対応する設定（OMRON APT システムメニュー用）
	ユーザー関数として使用するのに必要な機能に制限して作成
*/
typedef struct _PANEL_DLL_ACTINFO2{
	GETDLLINFOPROC procGetDllInfoproc;			//	DLL情報取得関数
	GETPARTSINFOPROC procGetPartsInfo;			//	DLL内部品名取得関数
}PANEL_DLL_ACTINFO2, *PPANEL_DLL_ACTINFO2;

typedef struct _PANEL_DLL_ACTINFO3{
	XXXINITPROC procInit;					//	初期化関数ポインタ
	XXXQUITPROC procQuit;					//	終了関数ポインタ
	XXXREFLESHPROC procReflesh;				//	描画関数ポインタ
	XXXONEVENTPROC procOnEvent;				//	onイベント関数ポインタ
	XXXOFFEVENTPROC procOffEvent;			//	offイベント関数ポインタ
	XXXTIMERPROC procTimer;					//	タイマ択関数ポインタ
}PANEL_DLL_ACTINFO3, *PPANEL_DLL_ACTINFO3;

#define	CNT_USERDLLAPT		3	/* ユーザー作成ＤＬＬ数 */
#define	CNT_FNCAPT			5	/* 拡張機能ＤＬＬ数 [NSV670] 中国語ｷｰﾎﾞｰﾄﾞ追加*/
#define	CNT_DEFAPT			2	/* ユーザー定義部品ＤＬＬ数 */

/* ＬＩＢ名称（Windows版との互換用） */
static char cLibName[CNT_USERDLLAPT][12+1] = 
{ "USERFUNC.DLL", "OMKEY.DLL", "USERDEF.DLL" };

/* ＬＩＢ情報取得関数名 */
static PANEL_DLL_ACTINFO2 ActInfDll[CNT_USERDLLAPT] = {
{ FNC_GetDllInfo, FNC_GetPartsInfo },
{ FNC_VK_GetDllInfo, FNC_VK_GetPartsInfo },
{ DEF_GetDllInfo, DEF_GetPartsInfo },
};
/* 作成関数名（リンクする関数ポインタリスト） */
static PANEL_DLL_ACTINFO3 ActInfAPT[CNT_FNCAPT + CNT_DEFAPT] = {
{ SYSTMENUInit, SYSTMENUQuit, SYSTMENURefresh, SYSTMENUOnEvent, SYSTMENUOffEvent, 0 },
{ DMONFUNCInit, DMONFUNCQuit, 0, DMONFUNCOnEvent, DMONFUNCOffEvent, 0 },
{ PRCNFUNCInit, 0, 0, PRCNFUNCOnEvent, PRCNFUNCOffEvent, 0 },
{ OmKeyInit,    0, OmKeyRefresh, OmKeyOnEvent, 0, 0 },
{ 0, 0, 0, OmListExOnEvent, 0, 0 },  //[NSV670] 中国語ｷｰﾎﾞｰﾄﾞ追加
{ 0, 0, 0, DMONCOMMOnEvent, 0, DMONCOMMTimer },
{ 0, 0, 0, PRCNCOMMOnEvent, 0, PRCNCOMMTimer },
};
#endif//_LINUX

// MODULE   : PNLLoadUserDll
// ABSTRACT : ユーザDLLのロード
// FUNCTION : none
// NOTE     : 
// RETURN   : 1:成功
//	          0:失敗
// CREATE   : 98-10-03    普家浩文
// UPDATE   : none
int WINAPI PNLLoadUserDll(PPANEL_RUN_GLOBAL pprgGlobal)
{

	ASSERT(pprgGlobal != NULL);
	PROJECT_FILE *pprjfileData;					//	プロジェクトデータ
	ULONG uli, ulj, uln, ulm, ulk;
	PPANEL_DLL_INFO ppdiDll;					//	DLL情報
	PPANEL_DLL_ACTINFO ppdaAction;				//	部品情報への構造体
	GETDLLINFOPROC procGetDllInfoproc;			//	DLL情報取得関数
	GETPARTSINFOPROC procGetPartsInfo;			//	DLL内部品名取得関数
	int nErr;
	short sDllVer;
	short sType;
	short sPartsNum;
	short sPartsNum_dummy;  // [NSV3 Porting]: Dummy created its getting overwritten in procGetPartsInfo
	TCHAR szActName[DLLPARTS_NAME_MAX+1];
	TCHAR szComment[(USER_PARTS_COMMENT_MAX+1)*2];
	TCHAR *ptc;
	short sRet;
	DWORD dwSize;
	TCHAR	szWk[64];
	TCHAR	szLibNameWk[12+1];
	ULONG	ulLibNo=0;

	pprjfileData = pprgGlobal->getprojectdata();
	
	//	ユーザ部品数とDLL数
	pprgGlobal->setmaxdll(pprjfileData->ulMaxDll);			//	DLL最大数
	pprgGlobal->setmaxdllaction(pprjfileData->ulMaxActInDll);//	DLL内最大部品数
	
	//	スタティックリンクなので固定
	ppdiDll = (PPANEL_DLL_INFO)malloc(sizeof(PANEL_DLL_INFO)*CNT_FNCAPT);
	if ( ppdiDll == NULL )	return(0);
	memset(ppdiDll, 0, (sizeof(PANEL_DLL_INFO)*CNT_FNCAPT) );

	uln = CNT_USERDLLAPT;
	for ( uli = 0 ,ulm = 0 ; ulm < uln ; uli++){
		nErr = 0;
		int j=sizeof(cLibName);//TBD
		MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, cLibName[ulm],
							 -1, szLibNameWk, j+1 );
		ptc = szLibNameWk;
		/* ライブラリ情報取得 */
		procGetDllInfoproc = (GETDLLINFOPROC)ActInfDll[uli].procGetDllInfoproc;
		procGetPartsInfo   = (GETPARTSINFOPROC)ActInfDll[uli].procGetPartsInfo;
		TRACE1(("PNLLoadUserDll : "
				"(uli=%ld, ulm=%ld, uln=%ld) "
				"procGetDllInfoproc=%p, procGetPartsInfo=%p\n",
				uli, ulm, uln, procGetDllInfoproc, procGetPartsInfo));

		sRet = procGetDllInfoproc(pprgGlobal->getmessagewindow(), 0,
										&sDllVer, &sType, &sPartsNum);
		TRACE1(("PNLLoadUserDll : procGetDllInfoproc sRet=%d (sPartsNum=%d)\n",
				sRet, sPartsNum));
		if ( sRet != 0 ){
			MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, GETDLLINFONAME,
								 -1, szWk, 64 );
			PNLUserDllErr(pprgGlobal, IDS_USERDLL_ERR, ptc, szWk, sRet);
			continue;
		}

		/* ライブラリ用領域確保 */
		ppdaAction = (PPANEL_DLL_ACTINFO)malloc(sizeof(PANEL_DLL_ACTINFO) * 
													(ULONG)sPartsNum);
		if ( ppdaAction == NULL ){
			//	メモリなし
			PNLFrameContinIDUlong(pprgGlobal, 
							IDS_OUTOF_MEMORY, PLACE_USRACT_BUF);
			return(0);
		}
		memset(ppdaAction, 0, sizeof(PANEL_DLL_ACTINFO) * (ULONG)sPartsNum);
		ppdiDll[ulm].ppdaAction = ppdaAction;
		_tcscpy(ppdiDll[ulm].szFile, ptc);

		for ( ulj = 0 ; ulj < (ULONG)sPartsNum ; ulj++ )
		{
			pprgGlobal->incrementsequence();
			sRet = procGetPartsInfo(pprgGlobal->getmessagewindow(), 0,
								(short)ulj, szActName, szComment, &dwSize);
			TRACE1(("PNLLoadUserDll : procGetPartsInfo sRet=%d\n", sRet));
			if ( sRet != 0 ){
				//	エラー表示
				MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, GETPARTSINFONAME,
									 -1, szWk, 64 );
				PNLUserDllErr(pprgGlobal, IDS_USERDLL_ERR, ptc, szWk, sRet);
				PNLFrameContinIDTchar(pprgGlobal, IDS_USERDLL_ERR2, ptc);
				nErr = 1;
				break;
			}
			szActName[DLLPARTS_NAME_MAX] = '\0';
			szComment[USER_PARTS_COMMENT_MAX] = '\0';
			lstrcpy(ppdaAction[ulj].szActName, szActName);
			
			//	各関数ポインタを取得
			if ( ulLibNo < CNT_FNCAPT + CNT_DEFAPT ){
				ppdaAction[ulj].procInit       = (XXXINITPROC)ActInfAPT[ulLibNo].procInit;
				ppdaAction[ulj].procQuit       = (XXXQUITPROC)ActInfAPT[ulLibNo].procQuit;
				ppdaAction[ulj].procReflesh    = (XXXREFLESHPROC)ActInfAPT[ulLibNo].procReflesh;
				ppdaAction[ulj].procOnEvent    = (XXXONEVENTPROC)ActInfAPT[ulLibNo].procOnEvent;
				ppdaAction[ulj].procOffEvent   = (XXXOFFEVENTPROC)ActInfAPT[ulLibNo].procOffEvent;
				ppdaAction[ulj].procTimer      = (XXXTIMERPROC)ActInfAPT[ulLibNo].procTimer;
			}
			else{
				ppdaAction[ulj].procInit       = (XXXINITPROC)0;
				ppdaAction[ulj].procQuit       = (XXXQUITPROC)0;
				ppdaAction[ulj].procReflesh    = (XXXREFLESHPROC)0;
				ppdaAction[ulj].procOnEvent    = (XXXONEVENTPROC)0;
				ppdaAction[ulj].procOffEvent   = (XXXOFFEVENTPROC)0;
				ppdaAction[ulj].procTimer      = (XXXTIMERPROC)0;
			}
			ppdaAction[ulj].procFlickerOn   = (XXXFLICKERONPROC)0;
			ppdaAction[ulj].procFlickerOff  = (XXXFLICKEROFFPROC)0;
			ppdaAction[ulj].procConfirm     = (XXXCONFIRMPROC)0;
			ppdaAction[ulj].procListBar     = (XXXLISTBARPROC)0;
			ppdaAction[ulj].procNextCell    = (XXXNEXTCELLPROC)0;
			ppdaAction[ulj].procEntry       = (XXXENTRYPROC)0;
			ppdaAction[ulj].procDefault     = (XXXDEFAULTPROC)0;
			ppdaAction[ulj].procSetData     = (XXXSETDATAPROC)0;
			ppdaAction[ulj].procRefleshBack = (XXXREFLESHBACKPROC)0;
			ppdaAction[ulj].dwDataSize = dwSize;
			ulLibNo++;
		}
		
		//	エラーが発生していれば次へ
		if ( nErr == 1 )
			continue;
		
		//	部品数
		ppdiDll[ulm].ulActNum = (ULONG)sPartsNum;
		
		//	このDLLは使用可能 -> OS-9ではスタティックリンクなので確実に来る
		//  ここを通らない場合はソースコードに問題あり
		ulm++;
	}
	
	//	DLLすべてがユーザDLLであった
	pprgGlobal->setdllinfo(ppdiDll);
	
	//	DLLを検索し各DLL内の部品の関数ポインタを取得する
	pprgGlobal->setdllamount(ulm);							//	DLLの個数
//#endif //_LINUX
	return(1);

}


// MODULE   : PNLReleaseUserDll
// ABSTRACT : ユーザDLLの開放
// FUNCTION : none
// NOTE     : 
// RETURN   : 1:成功
//	          0:失敗
// CREATE   : 98-10-03    普家浩文
// UPDATE   : none
void WINAPI PNLReleaseUserDll(ULONG *pulDllNum, PPANEL_DLL_INFO *pppdiDll)
{
	ASSERT(pulDllNum != NULL);
	ASSERT(pppdiDll != NULL);

	ULONG uli;
	PPANEL_DLL_INFO ppdiDll;
	
	if ( *pulDllNum == 0 || *pppdiDll == NULL )
		return;								//	DLLロードなし
	
	ppdiDll = *pppdiDll;
	
	//	ロードしたDLLの開放／メモリの開放
	for ( uli = 0 ; uli < *pulDllNum ; uli++, ppdiDll++ )
	{
		if ( ppdiDll->hInstanceDll != 0){	//	インスタンスハンドル
			FreeLibrary(ppdiDll->hInstanceDll);
		}
		ppdiDll->hInstanceDll = 0;
		if ( ppdiDll->ppdaAction != NULL ){
			free(ppdiDll->ppdaAction);
		}
	}
	free(*pppdiDll);
	*pppdiDll = NULL;
	*pulDllNum = 0;
}



//
// MODULE   : PNLUserDllActErr()
// ABSTRACT : ユーザDLLの関数実行時エラー
// FUNCTION : none
// NOTE     : ここでは、部品データライブラリ名を渡すが、中身は次のとおり
//			  0- 3:ユーザDLL部品情報へのポインタ
//			  4- 7:DLL管理番号
//			  8-11:DLL内部品管理番号
// RETURN   : 
// CREATE   : 98-10-03    普家浩文
// UPDATE   : none
void WINAPI PNLUserDllActErr(PPANEL_RUN_GLOBAL pprgGlobal, DWORD dwID, 
			PPANEL_DLL_INFO ppdiDll, char *pcLib, _TCHAR *pszFunc, short sErr)
{
	ASSERT(ppdiDll != NULL);
	ASSERT(pcLib != NULL);

	_TCHAR szFnc[STRING_MAX+1];
	_TCHAR szBuf[STRING_MAX+1];
	_TCHAR szMes[STRING_MAX+1];
	PPANEL_DLL_ACTINFO ppdaAction;				//	部品情報への構造体
	int i;
	
	memmove(&ppdaAction, pcLib, sizeof(void*));
	if ( ppdaAction == NULL )
		return;						//	DLLなし
	i = (int)(*(int *)(pcLib+4));
	PNLLoadStringGlobal(pprgGlobal, dwID, szBuf);
/* XXX */
#ifdef _LINUX 
	CHAR szMC1[STRING_MAX+1],szMC2[STRING_MAX+1];
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, ppdaAction->szActName,
						-1, (LPSTR)szMC1, STRING_MAX_CHAR + 1, NULL, NULL);
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, pszFunc,
						-1, (LPSTR)szMC2, STRING_MAX_CHAR + 1, NULL, NULL);
	_stprintf(szFnc, ("%s%s"), szMC1, szMC2);
#else /* _LINUX */
	_stprintf(szFnc, TEXT("%s%s"), ppdaAction->szActName, pszFunc);
#endif /* _LINUX */

/* XXX *///TBD
#ifdef _LINUX
	CHAR szMulti[STRING_MAX+1];
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf,
						-1, (LPSTR)szMulti, STRING_MAX_CHAR + 1, NULL, NULL);
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, ppdiDll[i].szFile,
						-1, (LPSTR)szMC1, STRING_MAX_CHAR + 1, NULL, NULL);
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szFnc,
						-1, (LPSTR)szMC2, STRING_MAX_CHAR + 1, NULL, NULL);
	_stprintf(szMes, szMulti, szMC1, szMC2, sErr);
#else
	_stprintf(szMes, (const char*)szBuf, ppdiDll[i].szFile, szFnc, sErr);
#endif
	PNLFrameContinStr(pprgGlobal, szMes);
}



//
// MODULE   : PNLUserDllErr()
// ABSTRACT : ユーザDLLのエラー
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-10-03    普家浩文
// UPDATE   : none
void WINAPI PNLUserDllErr(PPANEL_RUN_GLOBAL pprgGlobal, DWORD dwID, 
						_TCHAR *ptcName, _TCHAR *pszFunc, short sErr)
{
	_TCHAR szBuf[STRING_MAX+1];
	_TCHAR szMes[STRING_MAX+1];
	
	PNLLoadStringGlobal(pprgGlobal, dwID, szBuf);
/* XXX */
#ifdef _LINUX
	CHAR szMulti[STRING_MAX+1],szMC1[STRING_MAX+1],szMC2[STRING_MAX+1];
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf,
						-1, (LPSTR)szMulti, STRING_MAX_CHAR + 1, NULL, NULL);
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, ptcName,
						-1, (LPSTR)szMC1, STRING_MAX_CHAR + 1, NULL, NULL);
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, pszFunc,
						-1, (LPSTR)szMC2, STRING_MAX_CHAR + 1, NULL, NULL);
	_stprintf(szMes, szMulti, szMC1, szMC2, sErr);
#else
	_stprintf(szMes, (const char*)szBuf, ptcName, pszFunc, sErr);
#endif
	PNLFrameContinStr(pprgGlobal, szMes);
}



//
// MODULE   : PNLSetUserFuncProc()
// ABSTRACT : 各関数ポインタを取得
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-10-03    普家浩文
// UPDATE   : none
void *PNLSetUserFuncProc(HINSTANCE hInstanceDll, _TCHAR *pszActName, 
														_TCHAR *pszAct)
{
	_TCHAR szBuf[STRING_MAX+1] = {0};
/* XXX */
#ifdef _LINUX
	char szMC1[STRING_MAX+1],szMC2[STRING_MAX+1];
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, pszActName, 
							-1, szMC1, STRING_MAX, NULL, NULL);
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, pszAct, 
							-1, szMC2, STRING_MAX, NULL, NULL);
	_stprintf(szBuf, ("%s%s"), szMC1, szMC2);
#else /*_LINUX*/
	_stprintf(szBuf, TEXT("%s%s"), pszActName, pszAct);
#endif /*_LINUX*/
#ifdef _WIN32_WCE
	return( (void*)GetProcAddress(hInstanceDll, szBuf));
#else
	char szcFunc[STRING_MAX+1];
#ifdef _UNICODE
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf, 
							-1, szcFunc, STRING_MAX, NULL, NULL);
#else
	strcpy( szcFunc, szBuf );
#endif
	return( (void*)GetProcAddress(hInstanceDll, szcFunc));
#endif
}




// MODULE   : PNLDispUserReflesh()
// ABSTRACT : ユーザDLLによる描画実行
// FUNCTION : none
// NOTE     : 
// RETURN   : ユーザDLLの戻り値
// CREATE   : 98-10-06    普家浩文
// UPDATE   : none
int WINAPI PNLDispUserReflesh(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_DLL_INFO ppdiDll,
			char *pcInfo, PPANEL_DATA ppdOrg, rect *prectFrame,
			PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,
			void *pvGenifa, WORD wDrawType,int nMessageType,void *lParam)
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(ppdiDll != NULL);
	ASSERT(pcInfo != NULL);
	ASSERT(ppdOrg != NULL);
	ASSERT(pvGenifa != NULL);

	PPANEL_RUN_WINDOW pprwGlobal;
	PPANEL_DLL_ACTINFO ppdaAction;				//	部品情報への構造体
	int iRet;
	int i;
	SYSTEMTIME stNow;
	SYSTEMTIME stOld;
	ULONG ulSequence;						//	ユーザ関数呼び出しID
	PANEL_USER_DLL pudData;// = {0};/* MMM *//* delete */
	AGSWINDOW_SYS *agsGS;
	
#ifdef _WIN32_WCE
	ULONG ulI;
	memcpy( &ulI, &pcInfo[4], sizeof(ULONG));
	i = (int)ulI;
#else
	i = (int)(*(int *)(pcInfo+4));
#endif
	pprwGlobal = pprgGlobal->getrunwindow();
#ifdef _LINUX /* pprwGlobalがNULLのことがある　とりあえずベースに設定 */
	if ( pprwGlobal == NULL ){
		pprwGlobal = pprgGlobal->getchildrunwindow(0);
	}
#endif
	memmove(&ppdaAction, pcInfo, sizeof(void*));
	if ( ppdaAction == NULL )
	{
		//	部品がない
		iRet = 1;
	}
	else if ( ppdaAction->procReflesh == 0 )
	{
		//	関数がない
		iRet = 1;
	}
	else
	{
		//	ユーザ部品描画実行
		
		//	ユーザDLLインタフェース
		pudData.setwnd(pprwGlobal->getwnd());	//	ウィンドウハンドル
											//	DLLのインスタンスハンドル
		pudData.setinst(ppdiDll[i].hInstanceDll);
		pudData.setpdData(ppdOrg);			//	部品データ
		pudData.setpFrame(prectFrame);		//	部品の原点オフセット
		pudData.setpdTable(ppdTable);		//	親テーブルデータ
		pudData.setcellX(wCellX);			//	表内X
		pudData.setcellY(wCellY);			//	表内Y
		pudData.setphVlinks(pprgGlobal->getvlinksaddr(0));	//	VLINKSアクセスハンドル
		pudData.setpppdPage(pprwGlobal->getpdpage());		//	画面データ
		pudData.setpszPrjPath(pprgGlobal->getprojectdatapath());//	プロジェクトパス名
												//	背景ビットマップ名
		pudData.setpszBackBitMap(pprwGlobal->getpfgpage()->szDwgName);
												//	背景色
		pudData.setbackcol(pprwGlobal->getpfgpage()->wBackCol);
												//  フリッカ設定データ
		pudData.setpnlBlink(pprwGlobal->getpfgpage()->pnlBlink);
												//	フリッカ現在値データ
		pudData.setpnnrBlink(pprwGlobal->getblink());
												//  単位設定データ
		pudData.setpnlUnitData(pprgGlobal->getprojectdata()->unitData);
		pudData.setpvGenifa(pvGenifa);			//	GENIFA描画ハンドル
		agsGS = (AGSWINDOW_SYS *)pvGenifa;
		pudData.setrectClip(agsGS->agsUser.rectClip);//	クリップ矩形
												//	スクロール時のXオフセット
		pudData.setscrollOrgX(pprwGlobal->getviewHscrollpos());
												//	スクロール時のYオフセット
		pudData.setscrollOrgY(pprwGlobal->getviewVscrollpos());

//	Ver.1.00A	[言語番号を通知]
		pudData.setlang(pprgGlobal->getlanguage());		//  言語番号
		pudData.setmessageType(nMessageType);
		pudData.setlParam(lParam);

		pudData.setprwGlobal(pprwGlobal);
		pudData.setprgGlobal(pprgGlobal);
		
#ifdef _LINUX
		CHAR szMC[STRING_MAX_CHAR+1];
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, ppdOrg->szPartsName,
							-1, (LPSTR)szMC, STRING_MAX_CHAR, NULL, NULL);
		if( strcmp(szMC,ILC_PARTS_NAME_USER) == 0){
#else /* _LINUX */
		if( _tcscmp(ppdOrg->szPartsName,ILC_PARTS_NAME_USER) == 0){
#endif /* _LINUX */
			pudData.getprwGlobal()->setuserdata(ppdOrg->pnlContents.ppnlUserRun->pvUserData,
												ppdOrg->pnlContents.ppnlUserRun->dwUserDataSize);	//  ユーザデータ
		}

		//	重なりの描画は、再描画扱いとする。
		if ( wDrawType == DRAW_FORCE )
			wDrawType = DRAW_ALL;
		else if( wDrawType == DRAW_OTHERS )
			wDrawType = 2;
		
		pudData.setdrawType(wDrawType);			//	0:値変化 1:再描画
#ifndef _LINUX /* とりあえずデバックモードなし */
		if ( pprgGlobal->getdebugmode() == 1 && pprgGlobal->getdebugrefresh() == 1 )
		{
			ulSequence = pprgGlobal->getsequence();
			GetLocalTime(&stOld);
			PNLDebugWindowTextID(pprgGlobal, 0, 0, REFLESHNAME,
					pcInfo, &stOld, NULL, ulSequence);
			GetLocalTime(&stOld);	//	表示時間を無効にする為
		}
#endif /* _LINUX */
		pprgGlobal->incrementsequence();
		iRet = ppdaAction->procReflesh(&pudData);
#ifndef _LINUX
		if ( pprgGlobal->getdebugmode() == 1 && pprgGlobal->getdebugrefresh() == 1 )
		{
			GetLocalTime(&stNow);
			PNLDebugWindowTextID(pprgGlobal, 1, iRet, REFLESHNAME,
					pcInfo, &stNow, &stOld, ulSequence);
		}
#endif /* _LINUX */
	}
	
	//	エラーチェック
	if ( iRet < 0 )
	{
		//	エラー
#ifdef _LINUX
		WCHAR szWide[STRING_MAX_CHAR + 2];
		MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)REFLESHNAME, 
					-1, szWide, sizeof(szWide) );
		PNLUserDllActErr(pprgGlobal, IDS_USERDLL_ERR, ppdiDll, 
									pcInfo, szWide, (short)iRet);
#else /* _LINUX */
		PNLUserDllActErr(pprgGlobal, IDS_USERDLL_ERR, ppdiDll, 
									pcInfo, REFLESHNAME, (short)iRet);
#endif /* _LINUX */
	}
	
	return(iRet);
}


// MODULE   : PNLDispUserReflesh()
// ABSTRACT : ユーザDLLによる描画実行
// FUNCTION : none
// NOTE     : 
// RETURN   : ユーザDLLの戻り値
// CREATE   : 98-10-06    普家浩文
// UPDATE   : none
int WINAPI PNLDispUserRefleshBack(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_DLL_INFO ppdiDll,
			char *pcInfo, PPANEL_DATA ppdOrg, rect *prectFrame,
			PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,
			void *pvGenifa, WORD wDrawType,int nMessageType,void *lParam)
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(ppdiDll != NULL);
	ASSERT(pcInfo != NULL);
	ASSERT(ppdOrg != NULL);
	ASSERT(pvGenifa != NULL);	

	PPANEL_RUN_WINDOW pprwGlobal;
	PPANEL_DLL_ACTINFO ppdaAction;				//	部品情報への構造体
	int iRet;
	int i;
	SYSTEMTIME stNow;
	SYSTEMTIME stOld;
	ULONG ulSequence;						//	ユーザ関数呼び出しID
	PANEL_USER_DLL pudData;// = {0};/* MMM *//* delete */
	AGSWINDOW_SYS *agsGS;
	
#ifdef _WIN32_WCE
	ULONG ulI;
	memcpy( &ulI, &pcInfo[4], sizeof(ULONG));
	i = (int)ulI;
#else
	i = (int)(*(int *)(pcInfo+4));
#endif
	pprwGlobal = pprgGlobal->getrunwindow();
	memmove(&ppdaAction, pcInfo, sizeof(void*));
	if ( ppdaAction == NULL )
	{
		//	部品がない
		iRet = 1;
	}
	else if ( ppdaAction->procRefleshBack == 0 )
	{
		//	関数がない
		iRet = 1;
	}
	else
	{
		//	ユーザ部品描画実行
		
		//	ユーザDLLインタフェース
		pudData.setwnd(pprwGlobal->getwnd());	//	ウィンドウハンドル
											//	DLLのインスタンスハンドル
		pudData.setinst(ppdiDll[i].hInstanceDll);
		pudData.setpdData(ppdOrg);			//	部品データ
		pudData.setpFrame(prectFrame);		//	部品の原点オフセット
		pudData.setpdTable(ppdTable);		//	親テーブルデータ
		pudData.setcellX(wCellX);			//	表内X
		pudData.setcellY(wCellY);			//	表内Y
		pudData.setphVlinks(pprgGlobal->getvlinksaddr(0));	//	VLINKSアクセスハンドル
		pudData.setpppdPage(pprwGlobal->getpdpage());//	画面データ
		pudData.setpszPrjPath(pprgGlobal->getprojectdatapath());//	プロジェクトパス名
												//	背景ビットマップ名
		pudData.setpszBackBitMap(pprwGlobal->getpfgpage()->szDwgName);
												//	背景色
		pudData.setbackcol(pprwGlobal->getpfgpage()->wBackCol);
												//  フリッカ設定データ
		pudData.setpnlBlink(pprwGlobal->getpfgpage()->pnlBlink);
												//	フリッカ現在値データ
		pudData.setpnnrBlink(pprwGlobal->getblink());
												//  単位設定データ
		pudData.setpnlUnitData(pprgGlobal->getprojectdata()->unitData);
		pudData.setpvGenifa(pvGenifa);			//	GENIFA描画ハンドル
		agsGS = (AGSWINDOW_SYS *)pvGenifa;
		pudData.setrectClip(agsGS->agsUser.rectClip);//	クリップ矩形
												//	スクロール時のXオフセット
		pudData.setscrollOrgX(pprwGlobal->getviewHscrollpos());
												//	スクロール時のYオフセット
		pudData.setscrollOrgY(pprwGlobal->getviewVscrollpos());

//	Ver.1.00A	[言語番号を通知]
		pudData.setlang(pprgGlobal->getlanguage());		//  言語番号
		pudData.setmessageType(nMessageType);
		pudData.setlParam(lParam);

		pudData.setprwGlobal(pprwGlobal);
		pudData.setprgGlobal(pprgGlobal);
		
#ifdef _LINUX
		CHAR szMC[STRING_MAX_CHAR+1];
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, ppdOrg->szPartsName,
							-1, (LPSTR)szMC, STRING_MAX_CHAR, NULL, NULL);
		if( strcmp(szMC,ILC_PARTS_NAME_USER) == 0){
#else /* _LINUX */
		if( _tcscmp(ppdOrg->szPartsName,ILC_PARTS_NAME_USER) == 0){
#endif /*LINUX*/
			pudData.getprwGlobal()->setuserdata(ppdOrg->pnlContents.ppnlUserRun->pvUserData,
												ppdOrg->pnlContents.ppnlUserRun->dwUserDataSize);	//  ユーザデータ
		}
		//	重なりの描画は、再描画扱いとする。
		if ( wDrawType == DRAW_FORCE )
			wDrawType = DRAW_ALL;
		else if( wDrawType == DRAW_OTHERS )
			wDrawType = 2;
		
		pudData.setdrawType(wDrawType);			//	0:値変化 1:再描画
#ifndef _LINUX
		if ( pprgGlobal->getdebugmode() == 1 && pprgGlobal->getdebugrefresh() == 1 )
		{
			ulSequence = pprgGlobal->getsequence();
			GetLocalTime(&stOld);
			PNLDebugWindowTextID(pprgGlobal, 0, 0, REFLESHBACKNAME,
					pcInfo, &stOld, NULL, ulSequence);
			GetLocalTime(&stOld);	//	表示時間を無効にする為
		}
#endif /*!LINUX*/
		pprgGlobal->incrementsequence();
		iRet = ppdaAction->procRefleshBack(&pudData);
#ifndef _LINUX
		if ( pprgGlobal->getdebugmode() == 1 && pprgGlobal->getdebugrefresh() == 1 )
		{
			GetLocalTime(&stNow);
			PNLDebugWindowTextID(pprgGlobal, 1, iRet, REFLESHBACKNAME,
					pcInfo, &stNow, &stOld, ulSequence);
		}
#endif /*!LINUX*/
	}
	
	//	エラーチェック
	if ( iRet < 0 )
	{
		//	エラー
#ifdef _LINUX
		WCHAR szWide[STRING_MAX_CHAR + 2];
		MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)REFLESHNAME, 
					-1, szWide, sizeof(szWide) );
		PNLUserDllActErr(pprgGlobal, IDS_USERDLL_ERR, ppdiDll, 
									pcInfo, szWide, (short)iRet);
#else /*LINUX*/
		PNLUserDllActErr(pprgGlobal, IDS_USERDLL_ERR, ppdiDll, 
									pcInfo, REFLESHNAME, (short)iRet);
#endif /*LINUX*/
	}
	
	return(iRet);
}

// MODULE   : PNLDispUserOnEvent()
// ABSTRACT : ユーザDLLによるOnEvent実行
// FUNCTION : none
// NOTE     : 
// RETURN   : ユーザDLLの戻り値
// CREATE   : 98-10-06    普家浩文
// UPDATE   : none
int WINAPI PNLDispUserOnEvent(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_DLL_INFO ppdiDll,
			char *pcInfo, PPANEL_DATA ppdOrg, int nType, point *ptMouse, 
			WORD wKey, rect *prectFrame,
			PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,int nMessageType,void *lParam)
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(ppdiDll != NULL);
	ASSERT(pcInfo != NULL);
	ASSERT(ppdOrg != NULL);

	PPANEL_RUN_WINDOW pprwGlobal;
	PPANEL_DLL_ACTINFO ppdaAction;				//	部品情報への構造体
	PANEL_USER_DLL pudData;// = {0};/* MMM *//* delete */
	int i;
	int iRet;
	short nEventType;
	WORD x = 0, y = 0;
	SYSTEMTIME stNow;
	SYSTEMTIME stOld;
	ULONG ulSequence;						//	ユーザ関数呼び出しID
	
#ifdef _WIN32_WCE
	ULONG ulI;
	memcpy( &ulI, &pcInfo[4], sizeof(ULONG));
	i = (int)ulI;
#else
	i = (int)(*(int *)(pcInfo+4));
#endif
	pprwGlobal = pprgGlobal->getrunwindow();
#ifdef _LINUX /* pprwGlobalがNULLのことがある　とりあえずベースに設定 */
	if ( pprwGlobal == NULL ){
		pprwGlobal = pprgGlobal->getchildrunwindow(0);
	}
#endif
	memmove(&ppdaAction, pcInfo, sizeof(void*));

	if ( ptMouse != NULL )
	{
		x = (WORD)ptMouse->X;
		y = (WORD)ptMouse->Y;
	}
	
	if ( ppdaAction == NULL )
	{
		//	部品がない
		iRet = 1;
	}
	else if ( ppdaAction->procOnEvent == 0 )
	{
		//	関数がない
		iRet = 1;
	}
	else
	{
		//	ユーザ部品Onイベント実行
		nEventType = PNLChangeEventCode(nType);
		
		//	ユーザDLLインタフェース
		pudData.setwnd(pprwGlobal->getwnd());	//	ウィンドウハンドル
											//	DLLのインスタンスハンドル
		pudData.setinst(ppdiDll[i].hInstanceDll);	//	DLLのインスタンスハンドル
		pudData.setpdData(ppdOrg);					//	部品データ
		pudData.setpFrame(prectFrame);				//	部品の原点オフセット
		pudData.setpdTable(ppdTable);				//	親テーブルデータ
		pudData.setcellX(wCellX);					//	表内X
		pudData.setcellY(wCellY);					//	表内Y
		pudData.settype(nEventType);				//	イベント種類
		pudData.setx(x);							//	マウスX
		pudData.sety(y);							//	マウスY
		pudData.setphVlinks(pprgGlobal->getvlinksaddr(0));	//	VLINKSアクセスハンドル
		pudData.setpppdPage(pprwGlobal->getpdpage());//	画面データ
												//  フリッカ設定データ
		pudData.setpnlBlink(pprwGlobal->getpfgpage()->pnlBlink);
												//	フリッカ現在値データ
		pudData.setpnnrBlink(pprwGlobal->getblink());
												//  単位設定データ
		pudData.setpnlUnitData(pprgGlobal->getprojectdata()->unitData);
												//	スクロール時のXオフセット
		pudData.setscrollOrgX(pprwGlobal->getviewHscrollpos());
												//	スクロール時のYオフセット
		pudData.setscrollOrgY(pprwGlobal->getviewVscrollpos());

//	Ver.1.00A	[言語番号を通知]
		pudData.setlang(pprgGlobal->getlanguage());		//  言語番号
		pudData.setmessageType(nMessageType);
		pudData.setlParam(lParam);
		pudData.setprwGlobal(pprwGlobal);
		pudData.setprgGlobal(pprgGlobal);
		
#ifdef _LINUX
		CHAR szMC[STRING_MAX_CHAR+1];
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, ppdOrg->szPartsName,
							-1, (LPSTR)szMC, STRING_MAX_CHAR, NULL, NULL);
		if( strcmp(szMC,ILC_PARTS_NAME_USER) == 0){
#else /* _LINUX */
		if( _tcscmp(ppdOrg->szPartsName,ILC_PARTS_NAME_USER) == 0){
#endif /* _LINUX */
			pudData.getprwGlobal()->setuserdata(ppdOrg->pnlContents.ppnlUserRun->pvUserData,
												ppdOrg->pnlContents.ppnlUserRun->dwUserDataSize);	//  ユーザデータ
		}
		
#ifndef _LINUX
		if ( pprgGlobal->getdebugmode() == 1 && pprgGlobal->getdebugonevent() == 1 )
		{
			ulSequence = pprgGlobal->getsequence();
			GetLocalTime(&stOld);
			PNLDebugWindowTextID(pprgGlobal, 0, 0, ONEVENTNAME,
					pcInfo, &stOld, NULL, ulSequence);
			GetLocalTime(&stOld);	//	表示時間を無効にする為
		}
#endif /* _LINUX */
		pprgGlobal->incrementsequence();
		iRet = ppdaAction->procOnEvent(&pudData);
#ifndef _LINUX
		if ( pprgGlobal->getdebugmode() == 1 && pprgGlobal->getdebugonevent() == 1 )
		{
			GetLocalTime(&stNow);
			PNLDebugWindowTextID(pprgGlobal, 1, iRet, ONEVENTNAME,
					pcInfo, &stNow, &stOld, ulSequence);
		}
#endif /* _LINUX */
		if ( iRet < 0 )
		{
			//	エラー
#ifdef _LINUX
			WCHAR szWide[STRING_MAX_CHAR + 2];
			MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)ONEVENTNAME, 
						7, szWide, sizeof(szWide) );
			szWide[wcslen(szWide) - 1] = L'\0';
			PNLUserDllActErr(pprgGlobal, IDS_USERDLL_ERR, ppdiDll, 
										pcInfo, szWide, (short)iRet);
#else /* _LINUX */
			PNLUserDllActErr(pprgGlobal, IDS_USERDLL_ERR, 
				ppdiDll, (char *)pcInfo, ONEVENTNAME, (short)iRet);
#endif /* _LINUX */
		}
	}
	return(iRet);
}



// MODULE   : PNLDispUserOffEvent()
// ABSTRACT : ユーザDLLによるOffEvent実行
// FUNCTION : none
// NOTE     : 
// RETURN   : ユーザDLLの戻り値
// CREATE   : 98-10-06    普家浩文
// UPDATE   : none
int WINAPI PNLDispUserOffEvent(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_DLL_INFO ppdiDll,
			char *pcInfo, PPANEL_DATA ppdOrg, int nType, point *ptMouse, 
			WORD wKey, rect *prectFrame,
			PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,int nMessageType,void *lParam)
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(ppdiDll != NULL);
	ASSERT(pcInfo != NULL);
	ASSERT(ppdOrg != NULL);

	PPANEL_RUN_WINDOW pprwGlobal;
	PPANEL_DLL_ACTINFO ppdaAction;				//	部品情報への構造体
	PANEL_USER_DLL pudData;// = {0};/* MMM *//* delete */
	int i;
	int iRet;
	short nEventType;
	WORD x = 0, y = 0;
	SYSTEMTIME stNow;
	SYSTEMTIME stOld;
	ULONG ulSequence;						//	ユーザ関数呼び出しID
#ifdef _WIN32_WCE
	ULONG ulI;
	memcpy( &ulI, &pcInfo[4], sizeof(ULONG));
	i = (int)ulI;
#else
	i = (int)(*(int *)(pcInfo+4));
#endif
	pprwGlobal = pprgGlobal->getrunwindow();
#ifdef _LINUX /* pprwGlobalがNULLのことがある　とりあえずベースに設定 */
	if ( pprwGlobal == NULL ){
		pprwGlobal = pprgGlobal->getchildrunwindow(0);
	}
#endif
	memmove(&ppdaAction, pcInfo, sizeof(void*));
	
	if ( ptMouse != NULL )
	{
		x = (WORD)ptMouse->X;
		y = (WORD)ptMouse->Y;
	}
	
	if ( ppdaAction == NULL )
	{
		//	部品がない
		iRet = 1;
	}
	else if ( ppdaAction->procOffEvent == 0 )
	{
		//	関数がない
		iRet = 1;
	}
	else
	{
		//	ユーザ部品Offイベント実行
		nEventType = PNLChangeEventCode(nType);
		
		//	ユーザDLLインタフェース
		pudData.setwnd(pprwGlobal->getwnd());	//	ウィンドウハンドル
		pudData.setinst(ppdiDll[i].hInstanceDll);	//	DLLのインスタンスハンドル
		pudData.setpdData(ppdOrg);					//	部品データ
		pudData.setpFrame(prectFrame);			//	部品の原点オフセット
		pudData.setpdTable(ppdTable);				//	親テーブルデータ
		pudData.setcellX(wCellX);					//	表内X
		pudData.setcellY(wCellY);					//	表内Y
		pudData.settype(nEventType);				//	イベント種類
		pudData.setx(x);							//	マウスX
		pudData.sety(y);							//	マウスY
		pudData.setphVlinks(pprgGlobal->getvlinksaddr(0));	//	VLINKSアクセスハンドル
		pudData.setpppdPage(pprwGlobal->getpdpage());//	画面データ
												//  フリッカ設定データ
		pudData.setpnlBlink(pprwGlobal->getpfgpage()->pnlBlink);
												//	フリッカ現在値データ
		pudData.setpnnrBlink(pprwGlobal->getblink());
												//  単位設定データ
		pudData.setpnlUnitData(pprgGlobal->getprojectdata()->unitData);
												//	スクロール時のXオフセット
		pudData.setscrollOrgX(pprwGlobal->getviewHscrollpos());
												//	スクロール時のYオフセット
		pudData.setscrollOrgY(pprwGlobal->getviewVscrollpos());

//	Ver.1.00A	[言語番号を通知]
		pudData.setlang(pprgGlobal->getlanguage());						//  言語番号
		pudData.setmessageType(nMessageType);
		pudData.setlParam(lParam);
		pudData.setprwGlobal(pprwGlobal);
		pudData.setprgGlobal(pprgGlobal);

#ifdef _LINUX
		CHAR szMC[STRING_MAX_CHAR+1];
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, ppdOrg->szPartsName,
							-1, (LPSTR)szMC, STRING_MAX_CHAR, NULL, NULL);
		if( strcmp(szMC,ILC_PARTS_NAME_USER) == 0){
#else /* _LINUX */
		if( _tcscmp(ppdOrg->szPartsName,ILC_PARTS_NAME_USER) == 0){
#endif /* _LINUX */
			pudData.getprwGlobal()->setuserdata(ppdOrg->pnlContents.ppnlUserRun->pvUserData,
												ppdOrg->pnlContents.ppnlUserRun->dwUserDataSize);	//  ユーザデータ
		}

#ifndef _LINUX
		if ( pprgGlobal->getdebugmode() == 1 && pprgGlobal->getdebugoffevent() == 1 )
		{
			ulSequence = pprgGlobal->getsequence();
			GetLocalTime(&stOld);
			PNLDebugWindowTextID(pprgGlobal, 0, 0, OFFEVENTNAME,
					pcInfo, &stOld, NULL, ulSequence);
			GetLocalTime(&stOld);	//	表示時間を無効にする為
		}
#endif /* _LINUX */
		pprgGlobal->incrementsequence();
		iRet = ppdaAction->procOffEvent(&pudData);
#ifndef _LINUX
		if ( pprgGlobal->getdebugmode() == 1 && pprgGlobal->getdebugoffevent() == 1 )
		{
			GetLocalTime(&stNow);
			PNLDebugWindowTextID(pprgGlobal, 1, iRet, OFFEVENTNAME,
					pcInfo, &stNow, &stOld, ulSequence);
		}
#endif /* _LINUX */
		if ( iRet < 0 )
		{
			//	エラー
#ifdef _LINUX
			WCHAR szWide[STRING_MAX_CHAR + 2];
			MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)OFFEVENTNAME, 
						8, szWide, sizeof(szWide) );
			szWide[wcslen(szWide) - 1] = L'\0';
			PNLUserDllActErr(pprgGlobal, IDS_USERDLL_ERR, 
				ppdiDll, (char *)pcInfo, szWide, (short)iRet);
#else /* _LINUX */
			PNLUserDllActErr(pprgGlobal, IDS_USERDLL_ERR, 
				ppdiDll, (char *)pcInfo, OFFEVENTNAME, (short)iRet);
#endif /* _LINUX */
		}
	}
	return(iRet);
}



// MODULE   : PNLDispUserConfirm()
// ABSTRACT : ユーザDLLによるConfirm実行
// FUNCTION : none
// NOTE     : 
// RETURN   : ユーザDLLの戻り値
// CREATE   : 98-10-06    普家浩文
// UPDATE   : none
int WINAPI PNLDispUserConfirm(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_DLL_INFO ppdiDll,
			char *pcInfo, PPANEL_DATA ppdOrg, rect *prectFrame,
			PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,int nMessageType,void *lParam)
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(ppdiDll != NULL);
	ASSERT(pcInfo != NULL);
	ASSERT(ppdOrg != NULL);

	PPANEL_RUN_WINDOW pprwGlobal;
	PPANEL_DLL_ACTINFO ppdaAction;				//	部品情報への構造体
	PANEL_USER_DLL pudData;// = {0};/* MMM *//* delete */
	int iRet;
	int i;
	SYSTEMTIME stNow;
	SYSTEMTIME stOld;
	ULONG ulSequence;						//	ユーザ関数呼び出しID
	
#ifdef _WIN32_WCE
	ULONG ulI;
	memcpy( &ulI, &pcInfo[4], sizeof(ULONG));
	i = (int)ulI;
#else
	i = (int)(*(int *)(pcInfo+4));
#endif
	pprwGlobal = pprgGlobal->getrunwindow();
	memmove(&ppdaAction, pcInfo, sizeof(void*));
	
	if ( ppdaAction == NULL )
	{
		//	部品がない
		iRet = 1;
	}
	else if ( ppdaAction->procConfirm == 0 )
	{
		//	関数がない
		iRet = 1;
	}
	else
	{
		//	ユーザDLLインタフェース
		pudData.setwnd(pprwGlobal->getwnd());	//	ウィンドウハンドル
											//	DLLのインスタンスハンドル
		pudData.setinst(ppdiDll[i].hInstanceDll);
		pudData.setpdData(ppdOrg);			//	部品データ
		pudData.setpFrame(prectFrame);		//	部品の原点オフセット
		pudData.setpdTable(ppdTable);		//	親テーブルデータ
		pudData.setcellX(wCellX);			//	表内X
		pudData.setcellY(wCellY);			//	表内Y
		pudData.setphVlinks(pprgGlobal->getvlinksaddr(0));	//	VLINKSアクセスハンドル
		pudData.setpppdPage(pprwGlobal->getpdpage());//	画面データ
												//  フリッカ設定データ
		pudData.setpnlBlink(pprwGlobal->getpfgpage()->pnlBlink);
												//	フリッカ現在値データ
		pudData.setpnnrBlink(pprwGlobal->getblink());
												//  単位設定データ
		pudData.setpnlUnitData(pprgGlobal->getprojectdata()->unitData);
												//	スクロール時のXオフセット
		pudData.setscrollOrgX(pprwGlobal->getviewHscrollpos());
												//	スクロール時のYオフセット
		pudData.setscrollOrgY(pprwGlobal->getviewVscrollpos());

//	Ver.1.00A	[言語番号を通知]
		pudData.setlang(pprgGlobal->getlanguage());		//  言語番号
		pudData.setmessageType(nMessageType);
		pudData.setlParam(lParam);
		pudData.setprwGlobal(pprwGlobal);
		pudData.setprgGlobal(pprgGlobal);
		
#ifdef _LINUX
		CHAR szMC[STRING_MAX_CHAR+1];
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, ppdOrg->szPartsName,
							-1, (LPSTR)szMC, STRING_MAX_CHAR, NULL, NULL);
		if( strcmp(szMC,ILC_PARTS_NAME_USER) == 0){
#else /* _LINUX */
		if( _tcscmp(ppdOrg->szPartsName,ILC_PARTS_NAME_USER) == 0){
#endif /* _LINUX */
			pudData.getprwGlobal()->setuserdata(ppdOrg->pnlContents.ppnlUserRun->pvUserData,
												ppdOrg->pnlContents.ppnlUserRun->dwUserDataSize);	//  ユーザデータ
		}
#ifndef _LINUX
		if ( pprgGlobal->getdebugmode() == 1 && pprgGlobal->getdebugconfirm() == 1 )
		{
			ulSequence = pprgGlobal->getsequence();
			GetLocalTime(&stOld);
			PNLDebugWindowTextID(pprgGlobal, 0, 0, CONFIRMNAME,
					pcInfo, &stOld, NULL, ulSequence);
			GetLocalTime(&stOld);	//	表示時間を無効にする為
		}
#endif /* _LINUX */
		pprgGlobal->incrementsequence();
		iRet = ppdaAction->procConfirm(&pudData);
#ifndef _LINUX
		if ( pprgGlobal->getdebugmode() == 1 && pprgGlobal->getdebugconfirm() == 1 )
		{
			GetLocalTime(&stNow);
			PNLDebugWindowTextID(pprgGlobal, 1, iRet, CONFIRMNAME,
					pcInfo, &stNow, &stOld, ulSequence);
		}
#endif /* _LINUX */
		if ( iRet < 0 )
		{
			//	エラー
#ifdef _LINUX
			WCHAR szWide[STRING_MAX_CHAR + 2];
			MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)CONFIRMNAME, 
						8, szWide, sizeof(szWide) );
			szWide[wcslen(szWide) - 1] = L'\0';
			PNLUserDllActErr(pprgGlobal, IDS_USERDLL_ERR, 
				ppdiDll, (char *)pcInfo, szWide, (short)iRet);
#else /* _LINUX */
			PNLUserDllActErr(pprgGlobal, IDS_USERDLL_ERR, 
				ppdiDll, (char *)pcInfo, CONFIRMNAME, (short)iRet);
#endif /* _LINUX */
		}
	}
	return(iRet);
}



// MODULE   : PNLUserNextCell()
// ABSTRACT : ユーザDLLによる表の次選択
// FUNCTION : none
// NOTE     : 
// RETURN   : ユーザDLLの戻り値
// CREATE   : 98-10-26    普家浩文
// UPDATE   : none
int WINAPI PNLUserNextCell(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_DLL_INFO ppdiDll,
			char *pcInfo, PPANEL_DATA ppdOrg, rect *prectFrame,
			PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,
			WORD *pwNewCellX, WORD *pwNewCellY,int nMessageType,void *lParam)
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(ppdiDll != NULL);
	ASSERT(pcInfo != NULL);
	ASSERT(ppdOrg != NULL);

	PPANEL_RUN_WINDOW pprwGlobal;
	PPANEL_DLL_ACTINFO ppdaAction;				//	部品情報への構造体
	int iRet;
	int i;
	PANEL_USER_DLL pudData;// = {0};/* MMM *//* delete */
	SYSTEMTIME stNow;
	SYSTEMTIME stOld;
	ULONG ulSequence;						//	ユーザ関数呼び出しID
	
#ifdef _WIN32_WCE
	ULONG ulI;
	memcpy( &ulI, &pcInfo[4], sizeof(ULONG));
	i = (int)ulI;
#else
	i = (int)(*(int *)(pcInfo+4));
#endif
	pprwGlobal = pprgGlobal->getrunwindow();
	memmove(&ppdaAction, pcInfo, sizeof(void*));
	if ( ppdaAction == NULL )
	{
		//	部品がない
		iRet = 1;
	}
	else if ( ppdaAction->procNextCell == 0 )
	{
		//	関数がない
		iRet = 1;
	}
	else
	{
		//	ユーザ部品描画実行
		
		//	ユーザDLLインタフェース
		pudData.setwnd(pprwGlobal->getwnd());	//	ウィンドウハンドル
											//	DLLのインスタンスハンドル
		pudData.setinst(ppdiDll[i].hInstanceDll);
		pudData.setpdData(ppdOrg);			//	部品データ
		pudData.setpFrame(prectFrame);		//	部品の原点オフセット
		pudData.setpdTable(ppdTable);		//	親テーブルデータ
		pudData.setcellX(wCellX);			//	表内X
		pudData.setcellY(wCellY);			//	表内Y
		pudData.setphVlinks(pprgGlobal->getvlinksaddr(0));	//	VLINKSアクセスハンドル
		pudData.setpppdPage(pprwGlobal->getpdpage());//	画面データ
												//  フリッカ設定データ
		pudData.setpnlBlink(pprwGlobal->getpfgpage()->pnlBlink);
												//	フリッカ現在値データ
		pudData.setpnnrBlink(pprwGlobal->getblink());
												//  単位設定データ
		pudData.setpnlUnitData(pprgGlobal->getprojectdata()->unitData);
												//	スクロール時のXオフセット
		pudData.setscrollOrgX(pprwGlobal->getviewHscrollpos());
												//	スクロール時のYオフセット
		pudData.setscrollOrgY(pprwGlobal->getviewVscrollpos());

//	Ver.1.00A	[言語番号を通知]
		pudData.setlang(pprgGlobal->getlanguage());		//  言語番号
		pudData.setmessageType(nMessageType);
		pudData.setlParam(lParam);
		pudData.setprwGlobal(pprwGlobal);
		pudData.setprgGlobal(pprgGlobal);

#ifdef _LINUX
		CHAR szMC[STRING_MAX_CHAR+1];
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, ppdOrg->szPartsName,
							-1, (LPSTR)szMC, STRING_MAX_CHAR, NULL, NULL);
		if( strcmp(szMC,ILC_PARTS_NAME_USER) == 0){
#else /* _LINUX */
		if( _tcscmp(ppdOrg->szPartsName,ILC_PARTS_NAME_USER) == 0){
#endif /* _LINUX */
			pudData.getprwGlobal()->setuserdata(ppdOrg->pnlContents.ppnlUserRun->pvUserData,
												ppdOrg->pnlContents.ppnlUserRun->dwUserDataSize);	//  ユーザデータ
		}

#ifndef _LINUX
		if ( pprgGlobal->getdebugmode() == 1 && pprgGlobal->getdebugnextcell() == 1 )
		{
			ulSequence = pprgGlobal->getsequence();
			GetLocalTime(&stOld);
			PNLDebugWindowTextID(pprgGlobal, 0, 0, NEXTCELLNAME,
					pcInfo, &stOld, NULL, ulSequence);
			GetLocalTime(&stOld);	//	表示時間を無効にする為
		}
#endif /*_LINUX*/
		pprgGlobal->incrementsequence();
		iRet = ppdaAction->procNextCell(&pudData);
#ifndef _LINUX
		if ( pprgGlobal->getdebugmode() == 1 && pprgGlobal->getdebugnextcell() == 1 )
		{
			GetLocalTime(&stNow);
			PNLDebugWindowTextID(pprgGlobal, 1, iRet, NEXTCELLNAME,
					pcInfo, &stNow, &stOld, ulSequence);
		}
#endif /*_LINUX*/
		
		if ( iRet == 0 )
		{
			ASSERT(pwNewCellX != NULL);
			ASSERT(pwNewCellY != NULL);
			//	ユーザ指定のセル
			*pwNewCellX = pudData.getcellX();
			*pwNewCellY = pudData.getcellY();
		}
	}
	
	//	エラーチェック
	if ( iRet < 0 )
	{
		//	エラー
#ifdef _LINUX
			WCHAR szWide[STRING_MAX_CHAR + 2];
			MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)NEXTCELLNAME, 
						8, szWide, sizeof(szWide) );
			szWide[wcslen(szWide) - 1] = L'\0';
			PNLUserDllActErr(pprgGlobal, IDS_USERDLL_ERR, 
				ppdiDll, (char *)pcInfo, szWide, (short)iRet);
#else /* _LINUX */
		PNLUserDllActErr(pprgGlobal, IDS_USERDLL_ERR, ppdiDll, 
									pcInfo, NEXTCELLNAME, (short)iRet);
#endif /* _LINUX */
	}
	
	return(iRet);
}


// MODULE   : PNLDispUserListBar()
// ABSTRACT : ユーザDLLによるリストバーの表示
// FUNCTION : none
// NOTE     : 
// RETURN   : ユーザDLLの戻り値
// CREATE   : 98-10-28    普家浩文
// UPDATE   : none
int WINAPI PNLDispUserListBar(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_DLL_INFO ppdiDll,
			char *pcInfo, PPANEL_DATA ppdOrg, rect *prectFrame,
			PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,
			short nRow, short nOldRow, 
			void *pvGenifa, WORD wDrawType,int nMessageType,void *lParam)
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(ppdiDll != NULL);
	ASSERT(pcInfo != NULL);
	ASSERT(ppdOrg != NULL);
	ASSERT(pvGenifa != NULL);

	PPANEL_RUN_WINDOW pprwGlobal;
	PPANEL_DLL_ACTINFO ppdaAction;				//	部品情報への構造体
	int iRet;
	int i;
	PANEL_USER_DLL pudData;// = {0};/* MMM *//* delete */
	SYSTEMTIME stNow;
	SYSTEMTIME stOld;
	ULONG ulSequence;						//	ユーザ関数呼び出しID
	AGSWINDOW_SYS *agsGS;
		
#ifdef _WIN32_WCE
	ULONG ulI;
	memcpy( &ulI, &pcInfo[4], sizeof(ULONG));
	i = (int)ulI;
#else
	i = (int)(*(int *)(pcInfo+4));
#endif
	pprwGlobal = pprgGlobal->getrunwindow();
	memmove(&ppdaAction, pcInfo, sizeof(void*));
	if ( ppdaAction == NULL )
	{
		//	部品がない
		iRet = 1;
	}
	else if ( ppdaAction->procListBar == 0 )
	{
		//	関数がない
		iRet = 1;
	}
	else
	{
		//	ユーザ部品描画実行
		
		//	ユーザDLLインタフェース
		pudData.setwnd(pprwGlobal->getwnd());	//	ウィンドウハンドル
											//	DLLのインスタンスハンドル
		pudData.setinst(ppdiDll[i].hInstanceDll);
		pudData.setpdData(ppdOrg);			//	部品データ
		pudData.setpFrame(prectFrame);		//	部品の原点オフセット
		pudData.setpdTable(ppdTable);		//	親テーブルデータ
		pudData.setcellX(wCellX);			//	表内X
		pudData.setcellY(wCellY);			//	表内Y
		pudData.setphVlinks(pprgGlobal->getvlinksaddr(0));	//	VLINKSアクセスハンドル
		pudData.setpppdPage(pprwGlobal->getpdpage());//	画面データ
		pudData.setpszPrjPath(pprgGlobal->getprojectdatapath());//	プロジェクトパス名
												//	背景ビットマップ名
		pudData.setpszBackBitMap(pprwGlobal->getpfgpage()->szDwgName);
												//	背景色
		pudData.setbackcol(pprwGlobal->getpfgpage()->wBackCol);
		pudData.setrow(nRow);					//	リストの選行
		pudData.setoldrow(nOldRow);				//	リストの元の選択表示位置
												//  フリッカ設定データ
		pudData.setpnlBlink(pprwGlobal->getpfgpage()->pnlBlink);
												//	フリッカ現在値データ
		pudData.setpnnrBlink(pprwGlobal->getblink());
												//  単位設定データ
		pudData.setpnlUnitData(pprgGlobal->getprojectdata()->unitData);
		pudData.setpvGenifa(pvGenifa);			//	GENIFA描画ハンドル
		pudData.setdrawType(wDrawType);			//	0:値変化 1:再描画
  		agsGS = (AGSWINDOW_SYS *)pvGenifa;
		pudData.setrectClip(agsGS->agsUser.rectClip);//	クリップ矩形
												//	スクロール時のXオフセット
		pudData.setscrollOrgX(pprwGlobal->getviewHscrollpos());
												//	スクロール時のYオフセット
		pudData.setscrollOrgY(pprwGlobal->getviewVscrollpos());

//	Ver.1.00A	[言語番号を通知]
		pudData.setlang(pprgGlobal->getlanguage());		//  言語番号
		pudData.setmessageType(nMessageType);
		pudData.setlParam(lParam);
		pudData.setprwGlobal(pprwGlobal);
		pudData.setprgGlobal(pprgGlobal);
		
#ifdef _LINUX
		CHAR szMC[STRING_MAX_CHAR+1];
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, ppdOrg->szPartsName,
							-1, (LPSTR)szMC, STRING_MAX_CHAR, NULL, NULL);
		if( strcmp(szMC,ILC_PARTS_NAME_USER) == 0){
#else /* _LINUX */
		if( _tcscmp(ppdOrg->szPartsName,ILC_PARTS_NAME_USER) == 0){
#endif /* _LINUX */
			pudData.getprwGlobal()->setuserdata(ppdOrg->pnlContents.ppnlUserRun->pvUserData,
												ppdOrg->pnlContents.ppnlUserRun->dwUserDataSize);	//  ユーザデータ
		}

#ifndef _LINUX
		if ( pprgGlobal->getdebugmode() == 1 && pprgGlobal->getdebuglistbar() == 1 )
		{
			ulSequence = pprgGlobal->getsequence();
			GetLocalTime(&stOld);
			PNLDebugWindowTextID(pprgGlobal, 0, 0, LISTBARNAME,
					pcInfo, &stOld, NULL, ulSequence);
			GetLocalTime(&stOld);	//	表示時間を無効にする為
		}
#endif /*_LINUX*/
		pprgGlobal->incrementsequence();
		iRet = ppdaAction->procListBar(&pudData);
#ifndef _LINUX
		if ( pprgGlobal->getdebugmode() == 1 && pprgGlobal->getdebuglistbar() == 1 )
		{
			GetLocalTime(&stNow);
			PNLDebugWindowTextID(pprgGlobal, 1, iRet, LISTBARNAME,
					pcInfo, &stNow, &stOld, ulSequence);
		}
#endif /*_LINUX*/
	}
	
	//	エラーチェック
	if ( iRet < 0 )
	{
		//	エラー
#ifdef _LINUX
			WCHAR szWide[STRING_MAX_CHAR + 2];
			MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)NEXTCELLNAME, 
						8, szWide, sizeof(szWide) );
			szWide[wcslen(szWide) - 1] = L'\0';
			PNLUserDllActErr(pprgGlobal, IDS_USERDLL_ERR, 
				ppdiDll, (char *)pcInfo, szWide, (short)iRet);
#else /* _LINUX */
		PNLUserDllActErr(pprgGlobal, IDS_USERDLL_ERR, ppdiDll, 
									pcInfo, NEXTCELLNAME, (short)iRet);
#endif /* _LINUX */
	}
	
	return(iRet);
}

int PNLDispUserEventPreCheck(PPANEL_RUN_GLOBAL pprgGlobal, char *pcInfo, PPANEL_DATA ppdOrg )
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(pcInfo != NULL);

	PPANEL_RUN_WINDOW pprwGlobal;
	PPANEL_DLL_ACTINFO ppdaAction;				//	部品情報への構造体
	int i;
	int iRet = 1;
	
#ifdef _WIN32_WCE
	ULONG ulI;
	memcpy( &ulI, &pcInfo[4], sizeof(ULONG));
	i = (int)ulI;
#else
	i = (int)(*(int *)(pcInfo+4));
#endif
	pprwGlobal = pprgGlobal->getrunwindow();
	memmove(&ppdaAction, pcInfo, sizeof(void*));
	
	if ( ppdaAction == NULL )
	{
		//	部品がない
		iRet = 0;
	}
	else if ( ppdaAction->procOnEvent == 0 )
	{
		//	関数がない
		iRet = 0;
	}

	return(iRet);
}

// MODULE   : PNLEventUser
// ABSTRACT : ユーザのイベント実行
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-10-07    普家浩文
// UPDATE   : none
int WINAPI PNLEventUser(HWND hWnd, PPANEL_DATA ppdOrg, 
			PPANEL_RUN_WINDOW pprwGlobal, int nType, point *ptMouse, 
			WORD wKey, rect *prectFrame,
			PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY)
{
	ASSERT(pprwGlobal != NULL);
	ASSERT(ppdOrg != NULL);

	PPANEL_RUN_GLOBAL pprgGlobal;
    PPANEL_USER_RUN ppnlAct;      	    		//  ユーザ動画データ 
    PANEL_CONTENTS pnlContents;    				//  動画のデータポインタ 
	PROJECT_FILE *pprjfileData;					//	プロジェクトデータ
	ULONG ulTemp = 0;
	WORD nPassword;
	
	pprgGlobal = pprwGlobal->getrunglobal();
    pnlContents = ppdOrg->pnlContents;
	ppnlAct = pnlContents.ppnlUserRun;
	
	//	入力許可を確認
	if ( ppdOrg->nDisped == 0 )
		return 0;									//	非表示中
	if ( PNLIsNumDisp(&ppnlAct->numrCtrlInput) == 0 )
		return 0;									//	入力禁止中
	if(nType == PRECHECK_EVENT)
		return PNLDispUserEventPreCheck( pprgGlobal, (char *)ppnlAct->szLibName, ppdOrg );
	//	パスワード確認
	if ( nType == MOUSE_ON_EVENT || nType == KEY_ON_EVENT )
	{
		nPassword = ppdOrg->nPassword;
		if ( nPassword > 0 && nPassword <= PASSWORD_MAX )
		{
			//	パスワード番号が指定してある
			nPassword--;
			pprjfileData = pprgGlobal->getprojectdata();
			if ( pprjfileData->szPassword[nPassword][0] != '\0' )
			{
				//	パスワードも登録がある
				if ( PNLInputPassword(hWnd, pprgGlobal, nPassword, &ppdOrg->rBounds, prectFrame) != 1 ){
					return 1;						//	パスワード間違え
				}
			}
		}
	}
	
	//	ユーザイベント実施
	if ( nType == MOUSE_ON_EVENT || nType == KEY_ON_EVENT )
	{
		//	ユーザONイベント実施
		PNLDispUserOnEvent(pprgGlobal, pprgGlobal->getdllinfo(),
			(char *)ppnlAct->szLibName, ppdOrg, nType, ptMouse, wKey,
			prectFrame, ppdTable, wCellX, wCellY,0,NULL);
	}
	else if ( nType == MOUSE_OFF_EVENT )
	{
		//	ユーザOFFイベント実施
		PNLDispUserOffEvent(pprgGlobal, pprgGlobal->getdllinfo(),
			(char *)ppnlAct->szLibName, ppdOrg, nType, ptMouse, wKey,
			prectFrame, ppdTable, wCellX, wCellY,0,NULL);
	}
	return 1;
}

// MODULE   : PNLDispUserReflesh()
// ABSTRACT : ユーザDLLによる描画実行
// FUNCTION : none
// NOTE     : 
// RETURN   : ユーザDLLの戻り値
// CREATE   : 98-10-06    普家浩文
// UPDATE   : none
int WINAPI PNLDispUserEntry(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_DLL_INFO ppdiDll,
			char *pcInfo, PPANEL_DATA ppdOrg, rect *prectFrame,
			PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY, PANEL_USER_DLL *pudData)
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(ppdiDll != NULL);
	ASSERT(pcInfo != NULL);
	ASSERT(ppdOrg != NULL);

	PPANEL_DLL_ACTINFO ppdaAction;				//	部品情報への構造体
	int iRet;
	int i;
	
#ifdef _WIN32_WCE
	ULONG ulI;
	memcpy( &ulI, &pcInfo[4], sizeof(ULONG));
	i = (int)ulI;
#else
	i = (int)(*(int *)(pcInfo+4));
#endif
	memmove(&ppdaAction, pcInfo, sizeof(void*));
	if ( ppdaAction == NULL )
	{
		//	部品がない
		iRet = 1;
	}
	else if ( ppdaAction->procEntry == 0 )
	{
		//	関数がない
		iRet = 1;
	}
	else
	{
		ASSERT(pudData != NULL);
		//	ユーザDLLインタフェース
		pudData->setinst(ppdiDll[i].hInstanceDll);
		pudData->setpdData(ppdOrg);			//	部品データ
		pudData->setpFrame(prectFrame);		//	部品の原点オフセット
		pudData->setpdTable(ppdTable);		//	親テーブルデータ
		pudData->setcellX(wCellX);			//	表内X
		pudData->setcellY(wCellY);			//	表内Y

//	Ver.1.00A	[言語番号を通知]
		pudData->setlang(pprgGlobal->getlanguage());	//  言語番号
#ifdef _LINUX
		CHAR szMC[STRING_MAX_CHAR+1];
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, ppdOrg->szPartsName,
							-1, (LPSTR)szMC, STRING_MAX_CHAR, NULL, NULL);
		if( strcmp(szMC,ILC_PARTS_NAME_USER) == 0){
#else /* _LINUX */
		if( _tcscmp(ppdOrg->szPartsName,ILC_PARTS_NAME_USER) == 0){
#endif /* _LINUX */
			pudData->getprwGlobal()->setuserdata(ppdOrg->pnlContents.ppnlUserRun->pvUserData,
												ppdOrg->pnlContents.ppnlUserRun->dwUserDataSize);	//  ユーザデータ
		}

		if ( pprgGlobal->getdebugmode() == 1 )
		{
		}
		pprgGlobal->incrementsequence();
		iRet = ppdaAction->procEntry(pudData);
		if ( pprgGlobal->getdebugmode() == 1 )
		{
		}
	}
	
	//	エラーチェック
	if ( iRet < 0 )
	{
		//	エラー
#ifdef _LINUX
		WCHAR szWide[STRING_MAX_CHAR + 2];
		MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)REFLESHNAME, 
					7, szWide, sizeof(szWide) );
		szWide[wcslen(szWide) - 1] = L'\0';
		PNLUserDllActErr(pprgGlobal, IDS_USERDLL_ERR, 
			ppdiDll, (char *)pcInfo, szWide, (short)iRet);
#else /* _LINUX */
		PNLUserDllActErr(pprgGlobal, IDS_USERDLL_ERR, ppdiDll, 
									pcInfo, REFLESHNAME, (short)iRet);
#endif /* _LINUX */
	}
	
	return(iRet);
}


// MODULE   : PNLDispUserReflesh()
// ABSTRACT : ユーザDLLによる描画実行
// FUNCTION : none
// NOTE     : 
// RETURN   : ユーザDLLの戻り値
// CREATE   : 98-10-06    普家浩文
// UPDATE   : none
int WINAPI PNLDispUserDefault(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_DLL_INFO ppdiDll,
			char *pcInfo, PPANEL_DATA ppdOrg, rect *prectFrame,
			PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY, PANEL_USER_DLL *pudData)
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(ppdiDll != NULL);
	ASSERT(pcInfo != NULL);
	ASSERT(ppdOrg != NULL);

	PPANEL_DLL_ACTINFO ppdaAction;				//	部品情報への構造体
	int iRet;
	int i;
//	PANEL_USER_DLL pudData = {0};
	
#ifdef _WIN32_WCE
	ULONG ulI;
	memcpy( &ulI, &pcInfo[4], sizeof(ULONG));
	i = (int)ulI;
#else
	i = (int)(*(int *)(pcInfo+4));
#endif
	memmove(&ppdaAction, pcInfo, sizeof(void*));
	if ( ppdaAction == NULL )
	{
		//	部品がない
		iRet = 1;
	}
	else if ( ppdaAction->procDefault == 0 )
	{
		//	関数がない
		iRet = 1;
	}
	else
	{
		ASSERT(pudData != NULL);
		//	ユーザDLLインタフェース
											//	DLLのインスタンスハンドル
		pudData->setinst(ppdiDll[i].hInstanceDll);
		pudData->setpdData(ppdOrg);			//	部品データ
		pudData->setpFrame(prectFrame);		//	部品の原点オフセット
		pudData->setpdTable(ppdTable);		//	親テーブルデータ
		pudData->setcellX(wCellX);			//	表内X
		pudData->setcellY(wCellY);			//	表内Y
		pudData->setphVlinks(pprgGlobal->getvlinksaddr(0));	//	VLINKSアクセスハンドル
//	Ver.1.00A	[言語番号を通知]
		pudData->setlang(pprgGlobal->getlanguage());		//  言語番号

#ifdef _LINUX
		CHAR szMC[STRING_MAX_CHAR+1];
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, ppdOrg->szPartsName,
							-1, (LPSTR)szMC, STRING_MAX_CHAR, NULL, NULL);
		if( strcmp(szMC,ILC_PARTS_NAME_USER) == 0){
#else /* _LINUX */
		if( _tcscmp(ppdOrg->szPartsName,ILC_PARTS_NAME_USER) == 0){
#endif /* _LINUX */
			pudData->getprwGlobal()->setuserdata(ppdOrg->pnlContents.ppnlUserRun->pvUserData,\
												ppdOrg->pnlContents.ppnlUserRun->dwUserDataSize);	//  ユーザデータサイズ
		}
	
		if ( pprgGlobal->getdebugmode() == 1 )
		{
		}
		pprgGlobal->incrementsequence();
		iRet = ppdaAction->procDefault(pudData);
		if ( pprgGlobal->getdebugmode() == 1 )
		{
		}
	}
	
	//	エラーチェック
	if ( iRet < 0 )
	{
		//	エラー
#ifdef _LINUX
		WCHAR szWide[STRING_MAX_CHAR + 2];
		MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)REFLESHNAME, 
					7, szWide, sizeof(szWide) );
		szWide[wcslen(szWide) - 1] = L'\0';
		PNLUserDllActErr(pprgGlobal, IDS_USERDLL_ERR, 
			ppdiDll, (char *)pcInfo, szWide, (short)iRet);
#else /* _LINUX */
		PNLUserDllActErr(pprgGlobal, IDS_USERDLL_ERR, ppdiDll, 
									pcInfo, REFLESHNAME, (short)iRet);
#endif /* _LINUX */
	}
	
	return(iRet);
}


// MODULE   : PNLDispUserReflesh()
// ABSTRACT : ユーザDLLによる描画実行
// FUNCTION : none
// NOTE     : 
// RETURN   : ユーザDLLの戻り値
// CREATE   : 98-10-06    普家浩文
// UPDATE   : none
int WINAPI PNLDispUserSetData(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_DLL_INFO ppdiDll,
			char *pcInfo, PPANEL_DATA ppdOrg, rect *prectFrame,
			PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,int nMessageType,void *lParam )
{
	ASSERT(pprgGlobal != NULL);
	ASSERT(ppdiDll != NULL);
	ASSERT(pcInfo != NULL);
	ASSERT(ppdOrg != NULL);

	PPANEL_DLL_ACTINFO ppdaAction;				//	部品情報への構造体
	int iRet;
	int i;
	PANEL_USER_DLL pudData;// = {0};/* MMM *//* delete */
	
#ifdef _WIN32_WCE
	ULONG ulI;
	memcpy( &ulI, &pcInfo[4], sizeof(ULONG));
	i = (int)ulI;
#else
	i = (int)(*(int *)(pcInfo+4));
#endif
	memmove(&ppdaAction, pcInfo, sizeof(void*));
	if ( ppdaAction == NULL )
	{
		//	部品がない
		iRet = 0;
	}
	else if ( ppdaAction->procSetData == 0 )
	{
		//	関数がない
		iRet = 0;
	}
	else
	{
		//	ユーザDLLインタフェース
											//	DLLのインスタンスハンドル
		pudData.setinst(ppdiDll[i].hInstanceDll);
		pudData.setpdData(ppdOrg);			//	部品データ
		pudData.setpFrame(prectFrame);		//	部品の原点オフセット
		pudData.setpdTable(ppdTable);		//	親テーブルデータ
		pudData.setcellX(wCellX);			//	表内X
		pudData.setcellY(wCellY);			//	表内Y
		pudData.setphVlinks(pprgGlobal->getvlinksaddr(0));	//	VLINKSアクセスハンドル
//	Ver.1.00A	[言語番号を通知]
		pudData.setlang(pprgGlobal->getlanguage());		//  言語番号
		pudData.setmessageType(nMessageType);
		pudData.setlParam(lParam);
		pudData.setprwGlobal(pprgGlobal->getrunwindow());
		pudData.setprgGlobal(pprgGlobal);

#ifdef _LINUX
		CHAR szMC[STRING_MAX_CHAR+1];
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, ppdOrg->szPartsName,
							-1, (LPSTR)szMC, STRING_MAX_CHAR, NULL, NULL);
		if( strcmp(szMC,ILC_PARTS_NAME_USER) == 0){
#else /* _LINUX */
		if( _tcscmp(ppdOrg->szPartsName,ILC_PARTS_NAME_USER) == 0){
#endif /* _LINUX */
			pudData.getprwGlobal()->setuserdata(ppdOrg->pnlContents.ppnlUserRun->pvUserData,
												ppdOrg->pnlContents.ppnlUserRun->dwUserDataSize);	//  ユーザデータ
		}
		pprgGlobal->incrementsequence();
		iRet = ppdaAction->procSetData(&pudData);
	}
	
	//	エラーチェック
	if ( iRet < 0 )
	{
		//	エラー
#ifdef _LINUX
		WCHAR szWide[STRING_MAX_CHAR + 2];
		MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)REFLESHNAME, 
					7, szWide, sizeof(szWide) );
		szWide[wcslen(szWide) - 1] = L'\0';
		PNLUserDllActErr(pprgGlobal, IDS_USERDLL_ERR, 
			ppdiDll, (char *)pcInfo, szWide, (short)iRet);
#else /* _LINUX */
		PNLUserDllActErr(pprgGlobal, IDS_USERDLL_ERR, ppdiDll, 
									pcInfo, REFLESHNAME, (short)iRet);
#endif /* _LINUX */
	}
	
	return(iRet);
}

void WINAPI PNLLoadOemDll( PPANEL_RUN_GLOBAL pprgGlobal )
{
	ASSERT(pprgGlobal != NULL);

	HINSTANCE hInstance;
	OEMHALPADONEVENTPROC procPadOnEvent;
	OEMHALGETRESUMESTATEPROC procGetResumeState;
	OEMHALRESETRESUMESTATEPROC procResetResumeState;
#ifndef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
	char szcFunc[STRING_MAX+1];
#endif
#ifndef _LINUX
#ifdef _WIN32_WCE
	TCHAR szPath[_MAX_PATH+1];
	_stprintf( szPath,TEXT("%s\\%s"),pprgGlobal->getsystemdirectory(),OEMHALDLL);
	hInstance = LoadLibrary(szPath);
#else
	hInstance = LoadLibrary(OEMHALDLL);
#endif
	if ( hInstance != 0 )
	{
#ifdef _WIN32_WCE
		procPadOnEvent = (OEMHALPADONEVENTPROC)GetProcAddress(hInstance, 
														OEMHALPADONEVENT);
#else
#ifdef _UNICODE
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, OEMHALPADONEVENT, 
								-1, szcFunc, STRING_MAX, NULL, NULL);
#else
		strcpy( szcFunc, OEMHALPADONEVENT );
#endif
		procPadOnEvent = (OEMHALPADONEVENTPROC)GetProcAddress(hInstance, szcFunc);
#endif
#ifdef _WIN32_WCE
		procGetResumeState = (OEMHALGETRESUMESTATEPROC)GetProcAddress(hInstance, 
														OEMHALGETRESUMESTATE);
#else
#ifdef _UNICODE
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, OEMHALGETRESUMESTATE, 
								-1, szcFunc, STRING_MAX, NULL, NULL);
#else
		strcpy( szcFunc, OEMHALGETRESUMESTATE );
#endif
		procGetResumeState = (OEMHALGETRESUMESTATEPROC)GetProcAddress(hInstance, szcFunc);
#endif
#ifdef _WIN32_WCE
		procResetResumeState = (OEMHALRESETRESUMESTATEPROC)GetProcAddress(hInstance, 
														OEMHALRESETRESUMESTATE);
#else
#ifdef _UNICODE
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, OEMHALRESETRESUMESTATE, 
								-1, szcFunc, STRING_MAX, NULL, NULL);
#else
		strcpy( szcFunc, OEMHALRESETRESUMESTATE );
#endif
		procResetResumeState = (OEMHALRESETRESUMESTATEPROC)GetProcAddress(hInstance, szcFunc);
#endif
		pprgGlobal->setoemhandler(hInstance);
		pprgGlobal->setpadonevent(procPadOnEvent);
		pprgGlobal->setgetresumestate(procGetResumeState);
		pprgGlobal->setresetresumestate(procResetResumeState);
	}
	pprgGlobal->getrastafont()->hInstanceDll = LoadLibrary(RSTFONT);
	if( pprgGlobal->getrastafont()->hInstanceDll != 0 ){
#ifndef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
		pprgGlobal->getrastafont()->IOEM_GetRasterFontName = 
			(BOOL (_stdcall *)(int i, LPSTR *pszFontName))
			GetProcAddress( pprgGlobal->getrastafont()->hInstanceDll, "IOEM_GetRasterFontName" );
		pprgGlobal->getrastafont()->IOEM_GetRasterFontSize = 
			(BOOL (_stdcall *)(int i, LPSTR *pszFontName, int& XSize, int& YSize))
			GetProcAddress( pprgGlobal->getrastafont()->hInstanceDll, "IOEM_GetRasterFontSize" );
		pprgGlobal->getrastafont()->IOEM_GetRasterFontPatternSize = 
			(BOOL (_stdcall *)(LPSTR *pszFontName, int XSize, int YSize, long * plBufSize))
			GetProcAddress( pprgGlobal->getrastafont()->hInstanceDll, "IOEM_GetRasterFontPatternSize" );
		pprgGlobal->getrastafont()->IOEM_GetRasterFontPattern = 
			(BOOL (_stdcall *)(LPSTR *pszFontName, int XSize, int YSize, WORD c, BOOL bSmooth,	void *p, int& nXPoint, int& nYPoint))
			GetProcAddress( pprgGlobal->getrastafont()->hInstanceDll, "IOEM_GetRasterFontPattern" );
		pprgGlobal->getrastafont()->IOEM_GetRasterFontWidthHeight = 
			(BOOL (_stdcall *)(LPSTR pszFontName, int XSize, int YSize, WORD c, BOOL bSmooth, int& nXPoint, int& nYPoint))
			GetProcAddress( pprgGlobal->getrastafont()->hInstanceDll, "IOEM_GetRasterFontWidthHeight" );
		pprgGlobal->getrastafont()->IOEM_InitRasterFont = 
			(BOOL (_stdcall *)(void))
			GetProcAddress( pprgGlobal->getrastafont()->hInstanceDll, "IOEM_InitRasterFont" );
		pprgGlobal->getrastafont()->IOEM_EndRasterFont = 
			(BOOL (_stdcall *)(void))
			GetProcAddress( pprgGlobal->getrastafont()->hInstanceDll, "IOEM_EndRasterFont" );
		if( pprgGlobal->getrastafont()->IOEM_InitRasterFont != 0 ){
			int rc;
			rc = pprgGlobal->getrastafont()->IOEM_InitRasterFont();
		}
#else
		pprgGlobal->getrastafont()->IOEM_GetRasterFontName = 
			(BOOL (_stdcall *)(int i, LPSTR *pszFontName))
			GetProcAddress( pprgGlobal->getrastafont()->hInstanceDll, TEXT("IOEM_GetRasterFontName" ));
		pprgGlobal->getrastafont()->IOEM_GetRasterFontSize = 
			(BOOL (_stdcall *)(int i, LPSTR *pszFontName, int& XSize, int& YSize))
			GetProcAddress( pprgGlobal->getrastafont()->hInstanceDll, TEXT("IOEM_GetRasterFontSize" ));
		pprgGlobal->getrastafont()->IOEM_GetRasterFontPatternSize = 
			(BOOL (_stdcall *)(LPSTR *pszFontName, int XSize, int YSize, long * plBufSize))
			GetProcAddress( pprgGlobal->getrastafont()->hInstanceDll, TEXT("IOEM_GetRasterFontPatternSize" ));
		pprgGlobal->getrastafont()->IOEM_GetRasterFontPattern = 
			(BOOL (_stdcall *)(LPSTR *pszFontName, int XSize, int YSize, WORD c, BOOL bSmooth,	void *p, int& nXPoint, int& nYPoint))
			GetProcAddress( pprgGlobal->getrastafont()->hInstanceDll, TEXT("IOEM_GetRasterFontPattern" ));
#endif
	}
#endif /*!LINUX*/
	return;
}
void WINAPI PNLReleaseOemDll(PPANEL_RUN_GLOBAL pprgGlobal )
{
	ASSERT(pprgGlobal != NULL);
	pprgGlobal->setpadonevent(NULL);
	pprgGlobal->setgetresumestate(NULL);
	pprgGlobal->setresetresumestate(NULL);
	if ( pprgGlobal->getoemhandler() != 0 )
		FreeLibrary(pprgGlobal->getoemhandler());
	pprgGlobal->setoemhandler(0);
	pprgGlobal->getrastafont()->IOEM_GetRasterFontName = NULL;
	pprgGlobal->getrastafont()->IOEM_GetRasterFontSize = NULL;
	pprgGlobal->getrastafont()->IOEM_GetRasterFontPatternSize = NULL;
	pprgGlobal->getrastafont()->IOEM_GetRasterFontPattern =  NULL;
#ifndef _LINUX
	if( pprgGlobal->getrastafont()->hInstanceDll != NULL ){
		if( ( pprgGlobal->getrastafont()->IOEM_InitRasterFont != 0 ) &&
			( pprgGlobal->getrastafont()->IOEM_EndRasterFont != 0 ) ){
			pprgGlobal->getrastafont()->IOEM_EndRasterFont();
		}
		FreeLibrary(pprgGlobal->getrastafont()->hInstanceDll);
	}
#endif /*!LINUX*/
	pprgGlobal->getrastafont()->hInstanceDll = NULL;
}
