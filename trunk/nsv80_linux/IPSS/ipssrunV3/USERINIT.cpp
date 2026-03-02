// ============================================================================
// @(h) USERINIT.cpp

//	
//	ユーザ部品初期化通知・終了通知
//	

#include "IPSSCommonInclude.h"
#include "RCDLLH.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

// MODULE   : PNLUserPartsInit()
// ABSTRACT : ユーザ部品Initの実行
// FUNCTION : none
// NOTE     : ユーザDLL名::pnlContents.ppnlUserRun->szLibNameは下記に変更
//			  0- 3:ユーザDLL部品情報へのポインタ
//			  4- 7:DLL管理番号
//			  8-11:DLL内部品管理番号
// RETURN   : ユーザ関数の戻り値
//			  1:DLLがない
//			  2:部品がない
//			  3:設定が無い
// CREATE   : 98-10-05    普家浩文
// UPDATE   : none
short WINAPI PNLUserPartsInit(PPANEL_RUN_WINDOW pprwGlobal, PPANEL_DATA ppdOrg,
			_TCHAR *pszDll, rect *prectFrame, PPANEL_DATA ppdTable,
			WORD wCellX, WORD wCellY,int nMessageType,void *lParam)
{
	ASSERT(pprwGlobal != NULL);
	ASSERT(ppdOrg != NULL);
	ASSERT(pszDll != NULL);
	
	char *p;
	_TCHAR *ptc = NULL;
	size_t i, j, sizeLen;
	_TCHAR szBuf[STRING_MAX+1];
	PPANEL_DLL_INFO ppdiDll;
	PPANEL_DLL_ACTINFO ppdaAction;				//	部品情報への構造体
	PPANEL_RUN_GLOBAL pprgGlobal;
	PANEL_USER_DLL pudData;// = {0};/* MMM *//* delete */
	SYSTEMTIME stNow;
	SYSTEMTIME stOld;
	ULONG ulSequence;						//	ユーザ関数呼び出しID
#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
	ULONG ulI,ulJ;
#endif
	PPANEL_USER ppnlUser;

	short sRet;
	
	if( !ppdOrg->nInitDll ){
		ppdOrg->nInitDll = 1;
		//	xxxxxxxx.xxx::yyyyyyyyを分解
		p = (char *)pszDll;							//	pはcharで正しい
		lstrcpy(szBuf, pszDll);
		sizeLen = lstrlen(pszDll);
///@
		TRACE1(("PNLUserPartsInit : sizeLen=%d\n", sizeLen));
		if ( sizeLen == 0 )
		{
			//	指定がないときはクリアしておく
#ifdef _LINUX
			pszDll = NULL;
#else
			memset(pszDll, 0, sizeof(void *));
#endif
			return(3);
		}

		for ( i = 0 ; i < sizeLen ; i++ )
		{
			if ( szBuf[i] == ':' )
			{
				ptc = &szBuf[i+2];
				szBuf[i] = '\0';
				break;
			}
		}
		
///@
		TRACE1(("PNLUserPartsInit : ptc=%p, i=%d\n", ptc, i));
		//	設定が無い？
		if ( ptc == NULL )
		{
			//	指定がないときはクリアしておく
			memset(pszDll, 0, sizeof(void *));
			return(3);
		}
		
		//	一致するDLLがあるか？
		pprgGlobal = pprwGlobal->getrunglobal();
		ppdiDll = pprgGlobal->getdllinfo();
///@
		TRACE1(("PNLUserPartsInit : pprgGlobal->ulDllNum=%d, ppdiDll=%p\n",
				pprgGlobal->getdllamount(), ppdiDll));

		if ( pprgGlobal->getdllamount() == 0 || ppdiDll == NULL )
		{
			//	DLLなし
			PNLFrameContinIDTchar(pprgGlobal, IDS_USERDLL_NON, szBuf);
			memset(pszDll, 0, sizeof(void *));
			return(1);
		}
	
///@
		TRACE1(("PNLUserPartsInit : SetUserData I/F\n"));
		//	ユーザDLLインタフェース
		pudData.setwnd(pprgGlobal->getframewindow());	//	ウィンドウハンドル
		pudData.setpdData(ppdOrg);						//	部品データ
		pudData.setpFrame(prectFrame);					//	部品の原点オフセット
		pudData.setpdTable(ppdTable);					//	親テーブルデータ
		pudData.setcellX(wCellX);						//	表内X
		pudData.setcellY(wCellY);						//	表内Y
		pudData.setphVlinks(pprgGlobal->getvlinksaddr(0));			//	VLINKSアクセスハンドル
		pudData.setpppdPage(pprwGlobal->getpdpage());		//	画面データ
		pudData.setpnlBlink(pprwGlobal->getpfgpage()->pnlBlink);	//  フリッカ設定データ
		pudData.setpnnrBlink(pprwGlobal->getblink());		//	フリッカ現在値データ
		pudData.setpnlUnitData(pprgGlobal->getprojectdata()->unitData);	//  単位設定データ

	//	Ver.1.00A	[言語番号を通知]
		pudData.setlang(pprgGlobal->getlanguage());			//  言語番号
		pudData.setprwGlobal(pprwGlobal);
		pudData.setprgGlobal(pprgGlobal);
		
#ifdef _LINUX
		CHAR szMC[STRING_MAX_CHAR+1];
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, ppdOrg->szPartsName,
							-1, (LPSTR)szMC, STRING_MAX_CHAR, NULL, NULL);
///@
		TRACE1(("PNLUserPartsInit : szPartsName=%s\n", szMC));
		if( strcmp(szMC,ILC_PARTS_NAME_USER) == 0){
#else /* _LINUX */
		if( _tcscmp(ppdOrg->szPartsName,ILC_PARTS_NAME_USER) == 0){
#endif /* _LINUX */
///@
			TRACE1(("PNLUserPartsInit : ppdOrg=%p\n", ppdOrg));
			pudData.getprwGlobal()->setuserdata(ppdOrg->pnlContents.ppnlUserRun->pvUserData,
												ppdOrg->pnlContents.ppnlUserRun->dwUserDataSize);	//  ユーザデータ
		}

		for ( i = 0 ; i < pprgGlobal->getdllamount(); i++ )
		{
			if ( lstrcmpi(szBuf, ppdiDll[i].szFile) == 0 )
			{
				TRACE1(("PNLUserPartsInit : szBuf == szFile \n"));
				//	名前が一致するDLLを発見
				//	一致する部品があるか？
				ppdaAction = ppdiDll[i].ppdaAction;	//	部品情報への構造体
				
				//	ユーザDLLインタフェース
													//	DLLのインスタンスハンドル
				pudData.setinst(ppdiDll[i].hInstanceDll);

///@
				TRACE1(("PNLUserPartsInit : ulActNum=%ld\n",
						ppdiDll[i].ulActNum));
				for ( j = 0 ; j < ppdiDll[i].ulActNum ; j++, ppdaAction++ )
				{
					if ( lstrcmp(ptc, ppdaAction->szActName) == 0 )
					{
						//	名前が一致する部品を発見
#ifdef _WIN32_WCE
						memmove(&p[0],&ppdaAction,sizeof(ULONG));
						ulI = (ULONG)i;
						ulJ = (ULONG)j;
						memmove(&p[4],&ulI,sizeof(ULONG));
						memmove(&p[8],&ulJ,sizeof(ULONG));
#else
						*(ULONG *)p = (ULONG)ppdaAction;
						*(ULONG *)(p + 4) = (ULONG)i;
						*(ULONG *)(p + 8) = (ULONG)j;
#endif
#ifdef _LINUX
						WCHAR szWide[STRING_MAX_CHAR + 2];
						MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)ILC_PARTS_NAME_USER, 
									9, szWide, sizeof(szWide) );
						szWide[wcslen(szWide) - 1] = L'\0';
						if( _tcscmp( ppdOrg->szPartsName,szWide) == 0 ){
#else /* _LINUX */
						if( _tcscmp( ppdOrg->szPartsName,ILC_PARTS_NAME_USER) == 0 ){
#endif /* _LINUX */
							ppnlUser = ppdOrg->pnlContents.ppnlUser; 
							if( ppdaAction->dwDataSize != ppnlUser->dwUserDataSize ){
								ppnlUser = ppdOrg->pnlContents.ppnlUser; 
								ppnlUser->pvUserData = (void*)realloc(ppnlUser->pvUserData,ppdaAction->dwDataSize );
								ppnlUser->dwUserDataSize = ppdaAction->dwDataSize;
							}
						}
						
						//	同じ部品が複数ある場合でも１回しか呼ばない
						//	複数ある場合は複数回呼び出しに変更
						{
							if ( ppdaAction->procInit == 0 )
							{
								//	Initがサポートされていない
								ppdaAction->nProcInit = 1;
								return(0);				//	エラーなし
							}
/* XXX */
							if ( pprgGlobal->getdebugmode() == 1 
								 && pprgGlobal->getdebuginit() == 1 )
							{
								ulSequence = pprgGlobal->getsequence();
								GetLocalTime(&stOld);
#ifdef _LINUX
								WCHAR szWide[STRING_MAX_CHAR + 2];
								MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)INITNAME, 
											5, szWide, sizeof(szWide) );
								szWide[wcslen(szWide) - 1] = L'\0';
								PNLDebugWindowTextID(pprgGlobal, 0, 0, 
										szWide, p, &stOld, NULL, ulSequence);
#else /* _LINUX */
								PNLDebugWindowTextID(pprgGlobal, 0, 0, 
										INITNAME, p, &stOld, NULL, ulSequence);
#endif /* _LINUX */
								GetLocalTime(&stOld);	//	表示時間を無効にする為
							}
							pprgGlobal->incrementsequence();
							sRet = ppdaAction->procInit(&pudData);
/* XXX */
							if ( pprgGlobal->getdebugmode() == 1 
								 && pprgGlobal->getdebuginit() == 1 )
							{
								GetLocalTime(&stNow);
#ifdef _LINUX
								WCHAR szWide[STRING_MAX_CHAR + 2];
								MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)INITNAME, 
											5, szWide, sizeof(szWide) );
								szWide[wcslen(szWide) - 1] = L'\0';
								PNLDebugWindowTextID(pprgGlobal, 1, sRet, 
										szWide, p, &stNow, &stOld, ulSequence);
#else /* _LINUX */
								PNLDebugWindowTextID(pprgGlobal, 1, sRet, 
										INITNAME, p, &stNow, &stOld, ulSequence);
#endif /* _LINUX */
							}
							if ( sRet == 0 )
							{
								ppdaAction->nProcInit = 1;
								ppdaAction->nProcQuit = 0;
								return(0);				//	エラーなし
							}
							else
							{
								//	エラー
								ppdaAction->nProcInit = 1;
#ifdef _LINUX
								WCHAR szWide[STRING_MAX_CHAR + 2];
								MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)INITNAME, 
											5, szWide, sizeof(szWide) );
								szWide[wcslen(szWide) - 1] = L'\0';
								PNLUserDllActErr(pprgGlobal, IDS_USERDLL_ERR, 
										ppdiDll, p, szWide, sRet);
#else /* _LINUX */
								PNLUserDllActErr(pprgGlobal, IDS_USERDLL_ERR, 
										ppdiDll, p, INITNAME, sRet);
#endif /* _LINUX */
								return(sRet);
							}
						}
					}
				}
				//	部品なし
				PNLFrameContinIDTchar2(pprgGlobal, IDS_USERACT_NON, szBuf, ptc);
				break;
			}
		}
		
		//	DLLなし
		memset(pszDll, 0, sizeof(void *));
		PNLFrameContinIDTchar(pprgGlobal, IDS_USERDLL_NON, szBuf);
		return(1);
	}else{
		char *pcLib;

		pcLib = (char*)pszDll;
		pprgGlobal = pprwGlobal->getrunglobal();
		memmove(&ppdaAction, pcLib, sizeof(void*));
		if ( ppdaAction == NULL )
			return(1);					//	DLLなし
		
		ppdiDll = pprgGlobal->getdllinfo();

		//	ユーザDLLインタフェース
#ifdef _WIN32_WCE
		ULONG ulI;
		memcpy( &ulI, &pcLib[4], sizeof(ULONG));
		i = (int)ulI;
#else
		i = (int)(*(int *)(pcLib+4));
#endif
		//	ユーザDLLインタフェース
		pudData.setwnd(pprgGlobal->getframewindow());			//	ウィンドウハンドル
		pudData.setpdData(ppdOrg);						//	部品データ
		pudData.setpFrame(prectFrame);					//	部品の原点オフセット
		pudData.setpdTable(ppdTable);					//	親テーブルデータ
		pudData.setcellX(wCellX);						//	表内X
		pudData.setcellY(wCellY);						//	表内Y
		pudData.setphVlinks(pprgGlobal->getvlinksaddr(0));			//	VLINKSアクセスハンドル
		pudData.setpppdPage(pprwGlobal->getpdpage());		//	画面データ
		pudData.setpnlBlink(pprwGlobal->getpfgpage()->pnlBlink);	//  フリッカ設定データ
		pudData.setpnnrBlink(pprwGlobal->getblink());		//	フリッカ現在値データ
		pudData.setpnlUnitData(pprgGlobal->getprojectdata()->unitData);	//  単位設定データ

	//	Ver.1.00A	[言語番号を通知]
		pudData.setlang(pprgGlobal->getlanguage());			//  言語番号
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
												ppdOrg->pnlContents.ppnlUserRun->dwUserDataSize);	//  ユーザデータサイズ
		}

		{
			if ( ppdaAction->procInit == 0 )
			{
				//	Initがサポートされていない
				ppdaAction->nProcInit = 1;
				return(0);				//	エラーなし
			}
					
			/* XXX */
			if ( pprgGlobal->getdebugmode() == 1 
				 && pprgGlobal->getdebuginit() == 1 )
			{
				ulSequence = pprgGlobal->getsequence();
				GetLocalTime(&stOld);
#ifdef _LINUX
				WCHAR szWide[STRING_MAX_CHAR + 2];
				MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)INITNAME, 
							5, szWide, sizeof(szWide) );
				szWide[wcslen(szWide) - 1] = L'\0';
				PNLDebugWindowTextID(pprgGlobal, 0, 0, 
						szWide, pcLib, &stOld, NULL, ulSequence);
#else /* _LINUX */
				PNLDebugWindowTextID(pprgGlobal, 0, 0, 
						INITNAME, pcLib, &stOld, NULL, ulSequence);
#endif /* _LINUX */
				GetLocalTime(&stOld);	//	表示時間を無効にする為
			}
			pprgGlobal->incrementsequence();
			sRet = ppdaAction->procInit(&pudData);

			/* XXX */
			if ( pprgGlobal->getdebugmode() == 1 
				 && pprgGlobal->getdebuginit() == 1 )
			{
				GetLocalTime(&stNow);
#ifdef _LINUX
				WCHAR szWide[STRING_MAX_CHAR + 2];
				MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)INITNAME, 
							5, szWide, sizeof(szWide) );
				szWide[wcslen(szWide) - 1] = L'\0';
				PNLDebugWindowTextID(pprgGlobal, 1, sRet, 
						szWide, pcLib, &stNow, &stOld, ulSequence);
#else /* _LINUX */
				PNLDebugWindowTextID(pprgGlobal, 1, sRet, 
						INITNAME, pcLib, &stNow, &stOld, ulSequence);
#endif /* _LINUX */
			}
			if ( sRet == 0 )
			{
				ppdaAction->nProcInit = 1;
				ppdaAction->nProcQuit = 0;
				return(0);				//	エラーなし
			}
			else
			{
				//	エラー
				ppdaAction->nProcInit = 1;
#ifdef _LINUX
				WCHAR szWide[STRING_MAX_CHAR + 2];
				MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)INITNAME, 
							5, szWide, sizeof(szWide) );
				szWide[wcslen(szWide) - 1] = L'\0';
				PNLUserDllActErr(pprgGlobal, IDS_USERDLL_ERR, 
									ppdiDll, pcLib, szWide, sRet);
#else /* _LINUX */
				PNLUserDllActErr(pprgGlobal, IDS_USERDLL_ERR, 
									ppdiDll, pcLib, INITNAME, sRet);
#endif /* _LINUX */
				return(sRet);
			}
		}
		return(0);
	}
	return(1);
}



// MODULE   : PNLUserPartsQuit()
// ABSTRACT : ユーザ部品Quitの実行
// FUNCTION : none
// NOTE     : 
// RETURN   : ユーザ関数の戻り値
// CREATE   : 98-10-02    普家浩文
// UPDATE   : none
short WINAPI PNLUserPartsQuit(PPANEL_RUN_WINDOW pprwGlobal, PPANEL_DATA ppdOrg,
			char *pcLib, rect *prectFrame, PPANEL_DATA ppdTable, 
		WORD wCellX, WORD wCellY,int nMessageType,void *lParam)
{
	ASSERT(pprwGlobal != NULL);
	ASSERT(ppdOrg != NULL);
	ASSERT(pcLib != NULL);

	PPANEL_RUN_GLOBAL pprgGlobal;
	PPANEL_DLL_ACTINFO ppdaAction;				//	部品情報への構造体
	short sRet;
	int i;
	PANEL_USER_DLL pudData;// = {0};/* MMM *//* delete */
	SYSTEMTIME stNow;
	SYSTEMTIME stOld;
	ULONG ulSequence;						//	ユーザ関数呼び出しID
	
	pprgGlobal = pprwGlobal->getrunglobal();
	memmove(&ppdaAction, pcLib, sizeof(void*));
	if ( ppdaAction == NULL )
		return(1);					//	DLLなし
	
	//	ユーザDLLインタフェース
#ifdef _WIN32_WCE
	ULONG ulI;
	memcpy( &ulI, &pcLib[4], sizeof(ULONG));
	i = (int)ulI;
#else
	i = (int)(*(int *)(pcLib+4));
#endif
	pudData.setwnd(pprwGlobal->getrunglobal()->getframewindow());	//	ウィンドウハンドル
												//	DLLのインスタンスハンドル
	pudData.setinst(pprwGlobal->getrunglobal()->getdllinfo(i)->hInstanceDll);
	pudData.setpdData(ppdOrg);						//	部品データ
	pudData.setpFrame(prectFrame);					//	部品の原点オフセット
	pudData.setpdTable(ppdTable);					//	親テーブルデータ
	pudData.setcellX(wCellX);						//	表内X
	pudData.setcellY(wCellY);						//	表内Y
	pudData.setphVlinks(pprgGlobal->getvlinksaddr(0));		//	VLINKSアクセスハンドル
	pudData.setpppdPage(pprwGlobal->getpdpage());		//	画面データ
	pudData.setpnlBlink(pprwGlobal->getpfgpage()->pnlBlink);	//  フリッカ設定データ
	pudData.setpnnrBlink(pprwGlobal->getblink());		//	フリッカ現在値データ
	pudData.setpnlUnitData(pprgGlobal->getprojectdata()->unitData);	//  単位設定データ

//	Ver.1.00A	[言語番号を通知]
	pudData.setlang(pprgGlobal->getlanguage());			//  言語番号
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

	{
		if ( ppdaAction->procQuit != 0 )
		{
			
			//	ユーザDLLインタフェース
			ppdaAction->nProcQuit = 1;	//	終了処理中にはタイマを呼ばない
			if ( pprgGlobal->getdebugmode() == 1 && pprgGlobal->getdebugquit() == 1 )
			{
				ulSequence = pprgGlobal->getsequence();
				GetLocalTime(&stOld);
/* XXX */
#ifdef _LINUX
				WCHAR szWide[STRING_MAX_CHAR + 2];
				MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)QUITNAME, 
							5, szWide, sizeof(szWide) );
				szWide[wcslen(szWide) - 1] = L'\0';
				PNLDebugWindowTextID(pprgGlobal, 0, 0, 
								szWide, pcLib, &stOld, NULL, ulSequence);
#else /* _LINUX */
				PNLDebugWindowTextID(pprgGlobal, 0, 0, 
								QUITNAME, pcLib, &stOld, NULL, ulSequence);
#endif /* _LINUX */
				GetLocalTime(&stOld);	//	表示時間を無効にする為
			}
			pprgGlobal->incrementsequence();
			sRet = ppdaAction->procQuit(&pudData);
			if ( pprgGlobal->getdebugmode() == 1 && pprgGlobal->getdebugquit() == 1 )
			{
				GetLocalTime(&stNow);
/* XXX */
#ifdef _LINUX
				WCHAR szWide[STRING_MAX_CHAR + 2];
				MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)QUITNAME, 
							5, szWide, sizeof(szWide) );
				szWide[wcslen(szWide) - 1] = L'\0';
				PNLDebugWindowTextID(pprgGlobal, 1, sRet, 
								szWide, pcLib, &stNow, &stOld, ulSequence);
#else /* _LINUX */
				PNLDebugWindowTextID(pprgGlobal, 1, sRet, 
								QUITNAME, pcLib, &stNow, &stOld, ulSequence);
#endif /* _LINUX */
			}
			if ( sRet == 0 )
			{
				return(0);				//	エラーなし
			}
			else
			{
				//	エラー
/* XXX */
#ifdef _LINUX
				WCHAR szWide[STRING_MAX_CHAR + 2];
				MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)QUITNAME, 
							5, szWide, sizeof(szWide) );
				szWide[wcslen(szWide) - 1] = L'\0';
				PNLUserDllActErr(pprgGlobal, IDS_USERDLL_ERR, 
						pprgGlobal->getdllinfo(), pcLib, szWide, sRet);
#else /* _LINUX */
				PNLUserDllActErr(pprgGlobal, IDS_USERDLL_ERR, 
						pprgGlobal->getdllinfo(), pcLib, QUITNAME, sRet);
#endif /* _LINUX */
				return(sRet);
			}
		}
	}
	return(0);
}



// MODULE   : PNLUserPartsTimer()
// ABSTRACT : ユーザ部品Timerの実行
// FUNCTION : none
// NOTE     : 
// RETURN   : ユーザ関数の戻り値
// CREATE   : 98-10-02    普家浩文
// UPDATE   : none
short WINAPI PNLUserPartsTimer(PPANEL_RUN_WINDOW pprwGlobal, PPANEL_DATA ppdOrg,
			char *pcLib, rect *prectFrame, PPANEL_DATA ppdTable, 
			WORD wCellX, WORD wCellY, __TIMESTMP__ *ptsNow)
{
	ASSERT(pprwGlobal != NULL);
	ASSERT(ppdOrg != NULL);
	ASSERT(pcLib != NULL);

	PPANEL_RUN_GLOBAL pprgGlobal;
	PPANEL_DLL_ACTINFO ppdaAction;				//	部品情報への構造体
    PPANEL_USER_RUN ppnlAct;      	    		//  ユーザ動画データ 
    PANEL_CONTENTS pnlContents;    				//  動画のデータポインタ 
	short sRet;
	int i;
/* XXX */
#ifdef	_LINUX
	unsigned long ulCalc;
#else //_LINUX
	unsigned __int64 ulCalc;
#endif//_LINUX
	PANEL_USER_DLL pudData;// = {0};/* MMM *//* delete */
	SYSTEMTIME stNow;
	SYSTEMTIME stOld;
	ULONG ulSequence;						//	ユーザ関数呼び出しID
	
	pprgGlobal = pprwGlobal->getrunglobal();
	memmove(&ppdaAction, pcLib, sizeof(void*));
	if ( ppdaAction == NULL )
		return(1);					//	DLLなし
	
	//	実行時刻か？
    pnlContents = ppdOrg->pnlContents;
	ppnlAct = pnlContents.ppnlUserRun;
	if ( ppnlAct->wCycle == 0 )
		return(1);					//	タイマなし 
	ulCalc = PNLTimeMinus(ptsNow ,&ppnlAct->tsLast) / 100;
	TRACE1(("PNLUserPartsTimer : ulCalc=%ld, wCycle=%ld\n",
			ulCalc, ppnlAct->wCycle));
	if ( ulCalc < ppnlAct->wCycle )
		return(1);
	ppnlAct->tsLast = *ptsNow;
	
	//	ユーザDLLインタフェース
#ifdef _WIN32_WCE
	ULONG ulI;
	memcpy( &ulI, &pcLib[4], sizeof(ULONG));
	i = (int)ulI;
#else
	i = (int)(*(int *)(pcLib+4));
#endif
	pudData.setwnd(pprwGlobal->getwnd());				//	ウィンドウハンドル
	pudData.setpdData(ppdOrg);						//	部品データ
	pudData.setpFrame(prectFrame);					//	部品の原点オフセット
	pudData.setpdTable(ppdTable);					//	親テーブルデータ
	pudData.setcellX(wCellX);						//	表内X
	pudData.setcellY(wCellY);						//	表内Y
												//	DLLのインスタンスハンドル
	pudData.setinst(pprwGlobal->getrunglobal()->getdllinfo(i)->hInstanceDll);
	pudData.setphVlinks(pprgGlobal->getvlinksaddr(0));			//	VLINKSアクセスハンドル
	pudData.setpppdPage(pprwGlobal->getpdpage());		//	画面データ
	pudData.setpszPrjPath(pprgGlobal->getprojectdatapath());	//	プロジェクトパス名
													//	背景ビットマップ名
	pudData.setpszBackBitMap(pprwGlobal->getpfgpage()->szDwgName);
													//	背景色
	pudData.setbackcol(pprwGlobal->getpfgpage()->wBackCol);
	pudData.setpnlBlink(pprwGlobal->getpfgpage()->pnlBlink);	//  フリッカ設定データ
	pudData.setpnnrBlink(pprwGlobal->getblink());		//	フリッカ現在値データ
	pudData.setpnlUnitData(pprgGlobal->getprojectdata()->unitData);	//  単位設定データ
												//	スクロール時のXオフセット
	pudData.setscrollOrgX(pprwGlobal->getviewHscrollpos());
												//	スクロール時のYオフセット
	pudData.setscrollOrgY(pprwGlobal->getviewVscrollpos());

//	Ver.1.00A	[言語番号を通知]
	pudData.setlang(pprgGlobal->getlanguage());			//  言語番号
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
											ppdOrg->pnlContents.ppnlUserRun->dwUserDataSize);	//  ユーザデータサイズ
	}

	{
		if ( ppdaAction->procTimer != 0 )
		{
			
			//	ユーザDLLインタフェース
			if ( pprgGlobal->getdebugmode() == 1 && pprgGlobal->getdebugtimer() == 1 )
			{
				ulSequence = pprgGlobal->getsequence();
				GetLocalTime(&stOld);
/* XXX */
#ifdef _LINUX
				WCHAR szWide[STRING_MAX_CHAR + 2];
				MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)TIMERNAME, 
							6, szWide, sizeof(szWide) );
				szWide[wcslen(szWide) - 1] = L'\0';
				PNLDebugWindowTextID(pprgGlobal, 0, 0, 
								szWide, pcLib, &stOld, NULL, ulSequence);
#else /* _LINUX */
				PNLDebugWindowTextID(pprgGlobal, 0, 0, 
								TIMERNAME, pcLib, &stOld, NULL, ulSequence);
#endif /* _LINUX */
				GetLocalTime(&stOld);	//	表示時間を無効にする為
			}
			pprgGlobal->incrementsequence();
			sRet = ppdaAction->procTimer(&pudData);
			if ( pprgGlobal->getdebugmode() == 1 && pprgGlobal->getdebugtimer() == 1 )
			{
				GetLocalTime(&stNow);
/* XXX */
#ifdef _LINUX
				WCHAR szWide[STRING_MAX_CHAR + 2];
				MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)TIMERNAME, 
							6, szWide, sizeof(szWide) );
				szWide[wcslen(szWide) - 1] = L'\0';
				PNLDebugWindowTextID(pprgGlobal, 1, sRet, 
								szWide, pcLib, &stNow, &stOld, ulSequence);
#else /* _LINUX */
				PNLDebugWindowTextID(pprgGlobal, 1, sRet, 
								TIMERNAME, pcLib, &stNow, &stOld, ulSequence);
#endif /* _LINUX */
			}
			if ( sRet == 0 )
			{
				return(0);				//	エラーなし
			}
			else
			{
				//	エラー
#ifdef _LINUX
				WCHAR szWide[STRING_MAX_CHAR + 2];
				MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)TIMERNAME, 
							6, szWide, sizeof(szWide) );
				szWide[wcslen(szWide) - 1] = L'\0';
				PNLUserDllActErr(pprgGlobal, IDS_USERDLL_ERR, 
					pprgGlobal->getdllinfo(), pcLib, szWide, sRet);
#else /* _LINUX */
				PNLUserDllActErr(pprgGlobal, IDS_USERDLL_ERR, 
					pprgGlobal->getdllinfo(), pcLib, TIMERNAME, sRet);
#endif /* _LINUX */
				return(sRet);
			}
		}
	}
	return(0);
}



// MODULE   : PNLUserPartsFlickerOnOff()
// ABSTRACT : ユーザ部品フリッカON
// FUNCTION : none
// NOTE     : 
// RETURN   : ユーザ関数の戻り値
// CREATE   : 98-10-19    普家浩文
// UPDATE   : none
short WINAPI PNLUserPartsFlickerOnOff(PPANEL_RUN_WINDOW pprwGlobal, 
			PPANEL_DATA ppdOrg,
			char *pcLib, rect *prectFrame, PPANEL_DATA ppdTable, 
			WORD wCellX, WORD wCellY, WORD wMode, void *pvGenifa,int nMessageType,void *lParam)
{
	ASSERT(pprwGlobal != NULL);
	ASSERT(ppdOrg != NULL);
	ASSERT(pcLib != NULL);
	ASSERT(pvGenifa != NULL);

	PPANEL_RUN_GLOBAL pprgGlobal;
	PPANEL_DLL_ACTINFO ppdaAction;				//	部品情報への構造体
	short sRet;
	int i;
	PANEL_USER_DLL pudData;// = {0};/* MMM *//* delete */
	SYSTEMTIME stNow;
	SYSTEMTIME stOld;
	ULONG ulSequence;						//	ユーザ関数呼び出しID
	AGSWINDOW_SYS *agsGS;
	
	pprgGlobal = pprwGlobal->getrunglobal();
	memmove(&ppdaAction, pcLib, sizeof(void*));
	if ( ppdaAction == NULL )
		return(1);					//	DLLなし
	
	//	ユーザDLLインタフェース
#ifdef _WIN32_WCE
	ULONG ulI;
	memcpy( &ulI, &pcLib[4], sizeof(ULONG));
	i = (int)ulI;
#else
	i = (int)(*(int *)(pcLib+4));
#endif
	pudData.setwnd(pprwGlobal->getwnd());			//	ウィンドウハンドル
	pudData.setpdData(ppdOrg);						//	部品データ
	pudData.setpFrame(prectFrame);					//	部品の原点オフセット
	pudData.setpdTable(ppdTable);					//	親テーブルデータ
	pudData.setcellX(wCellX);						//	表内X
	pudData.setcellY(wCellY);						//	表内Y
												//	DLLのインスタンスハンドル
	pudData.setinst(pprwGlobal->getrunglobal()->getdllinfo(i)->hInstanceDll);
	pudData.setphVlinks(pprgGlobal->getvlinksaddr(0));			//	VLINKSアクセスハンドル
	pudData.setpppdPage(pprwGlobal->getpdpage());		//	画面データ
	pudData.setpnlBlink(pprwGlobal->getpfgpage()->pnlBlink);	//  フリッカ設定データ
	pudData.setpnnrBlink(pprwGlobal->getblink());		//	フリッカ現在値データ
	pudData.setpnlUnitData(pprgGlobal->getprojectdata()->unitData);	//  単位設定データ
	pudData.setpvGenifa(pvGenifa);					//	GENIFA描画ハンドル
  	agsGS = (AGSWINDOW_SYS *)pvGenifa;
	pudData.setrectClip(agsGS->agsUser.rectClip);	//	クリップ矩形
												//	スクロール時のXオフセット
	pudData.setscrollOrgX(pprwGlobal->getviewHscrollpos());
												//	スクロール時のYオフセット
	pudData.setscrollOrgY(pprwGlobal->getviewVscrollpos());

//	Ver.1.00A	[言語番号を通知]
	pudData.setlang(pprgGlobal->getlanguage());			//  言語番号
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

	{
		if ( ( wMode == 0 && ppdaAction->procFlickerOff != 0 ) ||
				( wMode == 1 && ppdaAction->procFlickerOn != 0 ) )
		{
			
			//	ユーザDLLインタフェース
			if ( wMode == 0 )
			{
				if ( pprgGlobal->getdebugmode() == 1 
					 && pprgGlobal->getdebugflickeroff() == 1 )
				{
					ulSequence = pprgGlobal->getsequence();
					GetLocalTime(&stOld);
/* XXX */
#ifdef _LINUX
					WCHAR szWide[STRING_MAX_CHAR + 2];
					MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)FLICKEROFFNAME, 
								11, szWide, sizeof(szWide) );
					szWide[wcslen(szWide) - 1] = L'\0';
					PNLDebugWindowTextID(pprgGlobal, 0, 0, 
							szWide, pcLib, &stOld, NULL, ulSequence);
#else /* _LINUX */
					PNLDebugWindowTextID(pprgGlobal, 0, 0, 
							FLICKEROFFNAME, pcLib, &stOld, NULL, ulSequence);
#endif /* _LINUX */
					GetLocalTime(&stOld);	//	表示時間を無効にする為
				}
				pprgGlobal->incrementsequence();
				sRet = ppdaAction->procFlickerOff(&pudData);
				if ( pprgGlobal->getdebugmode() == 1 
					 && pprgGlobal->getdebugflickeroff() == 1 )
				{
					GetLocalTime(&stNow);
/* XXX */
#ifdef _LINUX
					WCHAR szWide[STRING_MAX_CHAR + 2];
					MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)FLICKEROFFNAME, 
								11, szWide, sizeof(szWide) );
					szWide[wcslen(szWide) - 1] = L'\0';
					PNLDebugWindowTextID(pprgGlobal, 1, sRet, 
							szWide, pcLib, &stNow, &stOld, ulSequence);
#else /* _LINUX */
					PNLDebugWindowTextID(pprgGlobal, 1, sRet, 
							FLICKEROFFNAME, pcLib, &stNow, &stOld, ulSequence);
#endif /* _LINUX */
				}
			}
			else
			{
				if ( pprgGlobal->getdebugmode() == 1 
					 && pprgGlobal->getdebugflickeron() == 1 )
				{
					ulSequence = pprgGlobal->getsequence();
					GetLocalTime(&stOld);
/* XXX */
#ifdef _LINUX
					WCHAR szWide[STRING_MAX_CHAR + 2];
					MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)FLICKERONNAME, 
								10, szWide, sizeof(szWide) );
					szWide[wcslen(szWide) - 1] = L'\0';
					PNLDebugWindowTextID(pprgGlobal, 0, 0, 
							szWide, pcLib, &stOld, NULL, ulSequence);
#else /* _LINUX */
					PNLDebugWindowTextID(pprgGlobal, 0, 0, 
							FLICKERONNAME, pcLib, &stOld, NULL, ulSequence);
#endif /* _LINUX */
					GetLocalTime(&stOld);	//	表示時間を無効にする為
				}
				pprgGlobal->incrementsequence();
				sRet = ppdaAction->procFlickerOn(&pudData);
				if ( pprgGlobal->getdebugmode() == 1 
					 && pprgGlobal->getdebugflickeron() == 1 )
				{
					GetLocalTime(&stNow);
/* XXX */
#ifdef _LINUX
					WCHAR szWide[STRING_MAX_CHAR + 2];
					MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)FLICKEROFFNAME, 
								11, szWide, sizeof(szWide) );
					szWide[wcslen(szWide) - 1] = L'\0';
					PNLDebugWindowTextID(pprgGlobal, 1, sRet, 
							szWide, pcLib, &stNow, &stOld, ulSequence);
#else /* _LINUX */
					PNLDebugWindowTextID(pprgGlobal, 1, sRet, 
							FLICKERONNAME, pcLib, &stNow, &stOld, ulSequence);
#endif /* _LINUX */
				}
			}
			if ( sRet == 0 || sRet == 1 )
			{
				return(sRet);					//	エラーなし
			}
			else
			{
				//	エラー
				if ( wMode == 0 )
/* XXX */
#ifdef _LINUX
{
					WCHAR szWide[STRING_MAX_CHAR + 2];
					MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)FLICKEROFFNAME, 
								11, szWide, sizeof(szWide) );
					szWide[wcslen(szWide) - 1] = L'\0';
					PNLUserDllActErr(pprwGlobal->getrunglobal(), IDS_USERDLL_ERR, 
						pprwGlobal->getrunglobal()->getdllinfo(), pcLib, 
						szWide, sRet);
}
#else /* _LINUX */
					PNLUserDllActErr(pprwGlobal->getrunglobal(), IDS_USERDLL_ERR, 
						pprwGlobal->getrunglobal()->getdllinfo(), pcLib, 
						FLICKEROFFNAME, sRet);
#endif /* _LINUX */
				else
/* XXX */
#ifdef _LINUX
{
					WCHAR szWide[STRING_MAX_CHAR + 2];
					MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)FLICKERONNAME, 
								10, szWide, sizeof(szWide) );
					szWide[wcslen(szWide) - 1] = L'\0';
					PNLUserDllActErr(pprwGlobal->getrunglobal(), IDS_USERDLL_ERR, 
						pprwGlobal->getrunglobal()->getdllinfo(), pcLib, 
						szWide, sRet);
}
#else /* _LINUX */
					PNLUserDllActErr(pprwGlobal->getrunglobal(), IDS_USERDLL_ERR, 
						pprwGlobal->getrunglobal()->getdllinfo(), pcLib, 
						FLICKERONNAME, sRet);
#endif /* _LINUX */
				return(sRet);
			}
		}
	}
	return(0);
}


// MODULE   : PNLUserDllParts
// ABSTRACT : ユーザ部品Init/Quitの実施
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-10-02    普家浩文
// UPDATE   : none
void WINAPI PNLUserDllParts(PPANEL_RUN_WINDOW pprwGlobal, PPANEL_DATA ppdOrg,
		WORD wType, rect *prectFrame, PPANEL_DATA ppdTable, 
		WORD wCellX, WORD wCellY, __TIMESTMP__ *ptsNow)
{
	ASSERT(ppdOrg != NULL);

    PPANEL_TABLE_USER_RUN ppnlAct1;        		//  USER表動画データ 
    PPANEL_FRAME_USER_RUN ppnlAct2;        		//  USERフレーム動画データ 
    PPANEL_FRAME_RUN ppnlAct3;	        		//  フレーム動画データ 
	PANEL_CONTENTS pnlContents;                 //  動画のデータポインタ 
	PPANEL_DATA *pppdTemp;
	rect rectR;
	int iPage;
	int iMax;
	int i;

	switch (ppdOrg->wType) 
	{
		case ACT_FRAME:					//  フレーム動画 
		    pnlContents = ppdOrg->pnlContents;
			ppnlAct3 = pnlContents.ppnlFrameRun;
			
			//	フレームの中身
			PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
			if ( ppnlAct3->ppppnldataCell == NULL )
				return;
			for ( iPage = 0 ; iPage < (int)ppnlAct3->wPageMax ; iPage++ )
			{
				iMax = (int)ppnlAct3->pwActNumInPage[iPage];
				pppdTemp = ppnlAct3->ppppnldataCell[iPage];
				if ( pppdTemp == NULL )
					continue;
				
				//	再帰呼出をする
				for ( i = 0 ; i < iMax ; i++ )
				{
					if ( pppdTemp[i] == NULL )
						break;
					PNLUserDllParts(pprwGlobal, pppdTemp[i], wType, 
							&rectR, ppdTable, wCellX, wCellY, ptsNow);
				}
			}
			
			break;
			
		case ACT_USER:				//  ユーザ定義動画 
			switch( wType )
			{
				case USER_FUNC_INIT:
					PNLUserPartsInit(pprwGlobal, ppdOrg, 
						ppdOrg->pnlContents.ppnlUserRun->szLibName,
						prectFrame, ppdTable, wCellX, wCellY,0,NULL);
					break;
				case USER_FUNC_QUIT:
					PNLUserPartsQuit(pprwGlobal, ppdOrg, 
						(char *)ppdOrg->pnlContents.ppnlUserRun->szLibName,
						prectFrame, ppdTable, wCellX, wCellY,0,NULL);
					break;
				case USER_FUNC_TIMER:
					PNLUserPartsTimer(pprwGlobal, ppdOrg, 
						(char *)ppdOrg->pnlContents.ppnlUserRun->szLibName,
						prectFrame, ppdTable, wCellX, wCellY, ptsNow);
					break;
			}
			break;
		case ACT_TABLE_USER:		//  表USER動画 
			pnlContents = ppdOrg->pnlContents;
			ppnlAct1 = pnlContents.ppnlTableUserRun;
			switch( wType )
			{
				case USER_FUNC_INIT:
					PNLUserPartsInit(pprwGlobal, ppdOrg, ppnlAct1->szLibName,
						prectFrame, ppdTable, wCellX, wCellY,0,NULL);
					break;
				case USER_FUNC_QUIT:
					PNLUserPartsQuit(pprwGlobal, ppdOrg, 
						(char*)ppnlAct1->szLibName,	
						prectFrame, ppdTable, wCellX, wCellY,0,NULL);
					break;
			}
			//	表の中身も
			iMax = (int)ppnlAct1->nXCell * (int)ppnlAct1->nYCell;
			pppdTemp = ppnlAct1->pppnldataCell;
			if ( pppdTemp == NULL )
				return;
			
			//	再帰呼出をする
			PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
			for ( i = 0 ; i < iMax ; i++ )
			{
				wCellX = i % ppnlAct1->nXCell;
				wCellY = i / ppnlAct1->nXCell;
				if ( pppdTemp[i] == NULL )
					break;
				PNLUserDllParts(pprwGlobal, pppdTemp[i], wType,
					&rectR, ppdOrg, wCellX, wCellY, ptsNow);
			}
			break;
			
		case ACT_FRAME_USER:		//  フレームUSER動画 
		    pnlContents = ppdOrg->pnlContents;
			ppnlAct2 = pnlContents.ppnlFrameUserRun;
			switch( wType )
			{
				case USER_FUNC_INIT:
					PNLUserPartsInit(pprwGlobal, ppdOrg, 
						ppnlAct2->szLibName,
						prectFrame, ppdTable, wCellX, wCellY,0,NULL);
					break;
				case USER_FUNC_QUIT:
					PNLUserPartsQuit(pprwGlobal, ppdOrg, 
						(char *)ppnlAct2->szLibName,
						prectFrame, ppdTable, wCellX, wCellY,0,NULL);
					break;
			}
			//	フレームの中身
			PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
			if ( ppnlAct2->ppppnldataCell == NULL )
				return;
			for ( iPage = 0 ; iPage < (int)ppnlAct2->wPageMax ; iPage++ )
			{
				iMax = (int)ppnlAct2->pwActNumInPage[iPage];
				pppdTemp = ppnlAct2->ppppnldataCell[iPage];
				if ( pppdTemp == NULL )
					continue;
				
				//	再帰呼出をする
				for ( i = 0 ; i < iMax ; i++ )
				{
					if ( pppdTemp[i] == NULL )
						break;
					PNLUserDllParts(pprwGlobal, pppdTemp[i], wType, 
							&rectR, ppdTable, wCellX, wCellY, ptsNow);
				}
			}
			
			break;
		default:
			return;
	}
}



// MODULE   : PNLUserDllPartsInit
// ABSTRACT : ユーザ部品Initの実施
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-10-02    普家浩文
// UPDATE   : none
void WINAPI PNLUserDllPartsInit(PPANEL_RUN_WINDOW pprwGlobal)
{
	PPANEL_DATA *pppdTemp;
	PPANEL_RUN_GLOBAL pprgGlobal;
	int i;
	
	if ( pprwGlobal == NULL )
		return;
	pprgGlobal = pprwGlobal->getrunglobal();
	pppdTemp = pprwGlobal->getpdpage();
	if ( pppdTemp == NULL )
		return;
	
	for ( i = 0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ )
	{
		if ( pppdTemp[i] == NULL )
			break;
		PNLUserDllParts(pprwGlobal, pppdTemp[i], USER_FUNC_INIT,
												NULL, NULL, 0, 0, NULL);
	}
}



// MODULE   : PNLUserDllPartsQuit
// ABSTRACT : ユーザ部品Quitの実施
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-10-02    普家浩文
// UPDATE   : none
void WINAPI PNLUserDllPartsQuit(PPANEL_RUN_WINDOW pprwGlobal)
{
	PPANEL_DATA *pppdTemp;
	PPANEL_RUN_GLOBAL pprgGlobal;
	int i;
	
	if ( pprwGlobal == NULL )
		return;
	pprgGlobal = pprwGlobal->getrunglobal();
	pppdTemp = pprwGlobal->getpdpage();
	if ( pppdTemp == NULL )
		return;
	
	for ( i = 0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ )
	{
		if ( pppdTemp[i] == NULL )
			break;
		PNLUserDllParts(pprwGlobal, pppdTemp[i], USER_FUNC_QUIT,
												NULL, NULL, 0, 0, NULL);
	}
}




// MODULE   : PNLUserDllPartsTimer
// ABSTRACT : ユーザ部品定周期関数チェック
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-10-16    普家浩文
// UPDATE   : none
void WINAPI PNLUserDllPartsQuitTimer(PPANEL_RUN_WINDOW pprwGlobal, __TIMESTMP__ *ptsNow)
{
	PPANEL_DATA *pppdTemp;
	PPANEL_RUN_GLOBAL pprgGlobal;
	int i;
	
	if ( pprwGlobal == NULL )
		return;
	pprgGlobal = pprwGlobal->getrunglobal();
	pppdTemp = pprwGlobal->getpdpage();
	if ( pppdTemp == NULL )
		return;
	
	for ( i = 0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ )
	{
		if ( pppdTemp[i] == NULL )
			break;
		PNLUserDllParts(pprwGlobal, pppdTemp[i], USER_FUNC_TIMER,
											NULL, NULL, 0, 0, ptsNow);
	}
}
