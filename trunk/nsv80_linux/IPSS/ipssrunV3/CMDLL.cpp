// ============================================================================
// @(h) CMDLL.cpp

//	
//	CM DLLのロード
//	

/* XXX */

#include "IPSSCommonInclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#ifdef	 _LINUX
extern int	PNLLDStringFromLDStruct(void *pHandle,	PLOCAL_DEVICE pLocDev, 	_TCHAR *pszString,	WORD nType );
extern int	PNLLDStringFromLDStructIndex(void *pHandle,	PLOCAL_DEVICE pLocDev, _TCHAR *pszString, long sIndex,	WORD nType);
extern int	PNLLDStructFromLDStrings(void *pHandle, _TCHAR *pszString, PLOCAL_DEVICE pLocDev, void *nPlcType);
extern int PNLLDErrorFunc(void *pHandle,ULONG rc,ULONG ulCmd,ULONG ulFunc,ULONG ulRet,ULONG ulProc);
extern BOOL PNLLDDeviceInfo (void	*pHandle,BOOL	bPTMemory,WORD	wDev,WORD	*wInfo);
extern int PNLLDStartCM(void *pHandle,short sCmNo,short Func);
extern int PNLLDStructFromLDPara(  void *pHandle, short h, short ch, long addr, short r, short nFlag,ADDRESS_NUM *pAddrNum);
#endif /*_OS9000*/

// MODULE   : PNLLoadCMDll
// ABSTRACT : CM DLLをロードする
// FUNCTION : none
// NOTE     : 
// RETURN   : 1:成功  0:失敗
// CREATE   : 98-10-26    普家浩文
// UPDATE   : none
/* 
 * todo 1. 2004.02.11 NSV6:通信異常とDEVICE情報取得関数定義追加
**/
int WINAPI PNLLoadCMDll(PPANEL_RUN_GLOBAL pprgGlobal, int nCM)
{
#ifdef	_LINUX
	HINSTANCE				hInstance				= NULL;
#ifdef FINS_COMM
	PNLLDSTRUCT2STRING		procStruct2String		= PNLLDStringFromLDStruct;
	PNLLDSTRUCT2STRINGINDEX	procStruct2StringIndex	= PNLLDStringFromLDStructIndex;
	PNLLDSTRING2STRUCT		procString2Struct		= PNLLDStructFromLDStrings;
#else //FINS_COMM
	PNLLDSTRUCT2STRING		procStruct2String		= NULL;
	PNLLDSTRUCT2STRINGINDEX	procStruct2StringIndex	= NULL;
	PNLLDSTRING2STRUCT		procString2Struct		= NULL;
#endif //FINS_COMM
	PNLLDOPEN				procOpen				= NULL;
	PNLLDCLOSE				procClose				= NULL;
	PNLLDSENDMSG			procSendMsg				= NULL;
	PNLLDRECVMSG			procRecvMsg				= NULL;
	PNLLDSTARTCM			procStartCm				= PNLLDStartCM;			// todo 1.
	PNLLDERRORFUNC			procErrorFunc			= PNLLDErrorFunc;		// todo 1.
	PNLLDDEVICEINFO 		procDeviceInfo			= PNLLDDeviceInfo;		// todo 1.
	PNLLDPARA2STRUCT 		procPara2Struct			= PNLLDStructFromLDPara;// [NSV6.1]

	ASSERT(pprgGlobal != NULL);
	ASSERT((nCM >= 0) && (nCM <= MAX_CMID));

	pprgGlobal->setcmdllinstance(nCM, hInstance);
	pprgGlobal->setstruct2string(nCM, procStruct2String);
	pprgGlobal->setstruct2stringindex(nCM, procStruct2StringIndex);
	pprgGlobal->setstring2struct(nCM, procString2Struct);
	pprgGlobal->setopen(nCM, procOpen);
	pprgGlobal->setclose(nCM, procClose);
	pprgGlobal->setsendmessage(nCM, procSendMsg);
	pprgGlobal->setreceivemessage(nCM, procRecvMsg);
	pprgGlobal->setstartcommand(nCM, procStartCm);
	pprgGlobal->seterrorfunction(nCM, procErrorFunc);
	pprgGlobal->setdeviceinfo(nCM, procDeviceInfo);							// todo 1.
	pprgGlobal->setpara2struct(nCM, procPara2Struct);						// [NSV6.1]

	PANEL_USER_DLL pudData;
	pudData.setprwGlobal(NULL);
	pudData.setprgGlobal(pprgGlobal);

	return( 1 );
#else //_OS9000
#ifdef _WIN32_WCE
	TCHAR szPath[_MAX_PATH+1];
#endif
	HINSTANCE hInstance;
	PNLLDSTRUCT2STRING procStruct2String;
	PNLLDSTRUCT2STRINGINDEX procStruct2StringIndex;
	PNLLDSTRING2STRUCT procString2Struct;
	PNLLDOPEN procOpen;
	PNLLDCLOSE procClose;
	PNLLDSENDMSG procSendMsg;
	PNLLDRECVMSG procRecvMsg;
	PNLLDSTARTCM procStartCm;
	PNLLDERRORFUNC procErrorFunc;
	PNLLDPARA2STRUCT procPara2Struct;		// [NSV6.1]

#ifndef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
	char szcFunc[STRING_MAX+1];
#endif

	
	if ( pprgGlobal->getprojectdata()->localDevice[nCM].szCMDLL[0] == '\0' )
		return(1);							//	CM指定なし

#ifdef _WIN32_WCE
	_stprintf( szPath,TEXT("%s\\%s"),pprgGlobal->getsystemdirectory(),pprgGlobal->getprojectdata()->localDevice[nCM].szCMDLL);
	//	CM DLLをロードする
	hInstance = LoadLibrary(szPath);
#else
	//	CM DLLをロードする
	hInstance = LoadLibrary(
						pprgGlobal->getprojectdata()->localDevice[nCM].szCMDLL);
#endif
	
	if ( hInstance == 0 )
	{
		//	DLLのロードに失敗
		PNLFrameContinIDTchar(pprgGlobal, IDS_NO_CMDLL, 
						pprgGlobal->getprojectdata()->localDevice[nCM].szCMDLL);
		return(0);
	}
	
	//	Local device変換関数エントリポイントを取得する
#ifdef _WIN32_WCE
	procStruct2String = (PNLLDSTRUCT2STRING)GetProcAddress(hInstance, 
													LDSTRUCT2STRING);
#else

#ifdef _UNICODE
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, LDSTRUCT2STRING, 
							-1, szcFunc, STRING_MAX, NULL, NULL);
#else
	strcpy( szcFunc, LDSTRUCT2STRING );
#endif

	procStruct2String = (PNLLDSTRUCT2STRING)GetProcAddress(hInstance, 
													szcFunc);
#endif
	
	if ( procStruct2String == NULL )
	{
		//	関数エントリポイントが無い
		FreeLibrary(hInstance);
		PNLFrameContinIDTchar(pprgGlobal, IDS_NO_CMDLL2, 
					pprgGlobal->getprojectdata()->localDevice[nCM].szCMDLL);
		return(0);
	}
	
	//	Local device変換関数(with index)エントリポイントを取得する
#ifdef _WIN32_WCE
	procStruct2StringIndex = (PNLLDSTRUCT2STRINGINDEX)GetProcAddress(hInstance, 
														LDSTRUCT2STRINGINDEX);
#else

#ifdef _UNICODE
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, LDSTRUCT2STRINGINDEX, 
							-1, szcFunc, STRING_MAX, NULL, NULL);
#else
	strcpy( szcFunc, LDSTRUCT2STRINGINDEX );
#endif
	procStruct2StringIndex = (PNLLDSTRUCT2STRINGINDEX)GetProcAddress(hInstance, 
														szcFunc);
#endif

#ifdef _WIN32_WCE
	procString2Struct = (PNLLDSTRING2STRUCT)GetProcAddress(hInstance, 
														LDSTRING2STRUCT);
#else
#ifdef _UNICODE
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, LDSTRING2STRUCT, 
							-1, szcFunc, STRING_MAX, NULL, NULL);
#else
	strcpy( szcFunc, LDSTRING2STRUCT );
#endif
	procString2Struct = (PNLLDSTRING2STRUCT)GetProcAddress(hInstance, 
															szcFunc);
#endif



#ifdef _WIN32_WCE
	procOpen = (PNLLDOPEN)GetProcAddress(hInstance, LDOPEN);
#else
#ifdef _UNICODE
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, LDOPEN,
							-1, szcFunc, STRING_MAX, NULL, NULL);
#else
	strcpy( szcFunc, LDOPEN );
#endif

	procOpen = (PNLLDOPEN)GetProcAddress(hInstance, szcFunc);
#endif
	
#ifdef _WIN32_WCE
	procClose = (PNLLDCLOSE)GetProcAddress(hInstance, LDCLOSE);
#else
#ifdef _UNICODE
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, LDCLOSE,
							-1, szcFunc, STRING_MAX, NULL, NULL);
#else
	strcpy( szcFunc, LDCLOSE );
#endif
	procClose = (PNLLDCLOSE)GetProcAddress(hInstance,szcFunc);
#endif

#ifdef _WIN32_WCE
	procSendMsg = (PNLLDSENDMSG)GetProcAddress(hInstance, LDSENDMSG);
#else
#ifdef _UNICODE
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, LDSENDMSG,
							-1, szcFunc, STRING_MAX, NULL, NULL);
#else
	strcpy( szcFunc, LDSENDMSG );
#endif
	procSendMsg = (PNLLDSENDMSG)GetProcAddress(hInstance, 
														szcFunc);
#endif

#ifdef _WIN32_WCE
	procRecvMsg = (PNLLDRECVMSG)GetProcAddress(hInstance, LDRECVMSG);
#else
#ifdef _UNICODE
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, LDRECVMSG,
							-1, szcFunc, STRING_MAX, NULL, NULL);
#else
	strcpy( szcFunc, LDRECVMSG );
#endif
	procRecvMsg = (PNLLDRECVMSG)GetProcAddress(hInstance, szcFunc);
#endif

#ifdef _WIN32_WCE
	procStartCm = (PNLLDSTARTCM)GetProcAddress(hInstance, LDSTARTCM);
#else
#ifdef _UNICODE
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, LDSTARTCM,
							-1, szcFunc, STRING_MAX, NULL, NULL);
#else
	strcpy( szcFunc, LDSTARTCM );
#endif
	procStartCm = (PNLLDSTARTCM)GetProcAddress(hInstance, szcFunc);
#endif

#ifdef _WIN32_WCE
	procErrorFunc = (PNLLDERRORFUNC)GetProcAddress(hInstance, LDERRORFUNC);
#else
#ifdef _UNICODE
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, LDERRORFUNC,
							-1, szcFunc, STRING_MAX, NULL, NULL);
#else
	strcpy( szcFunc, LDERRORFUNC );
#endif
	procErrorFunc = (PNLLDERRORFUNC)GetProcAddress(hInstance, szcFunc);
#endif
	/// [NSV6.1]ﾊﾟﾗﾒｰﾀからｱﾄﾞﾚｽ構造体変換関数ﾛｰﾄﾞ
#ifdef _UNICODE
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, LDPARA2STRUCT, 
							-1, szcFunc, STRING_MAX, NULL, NULL);
#else
	strcpy( szcFunc, LDPARA2STRUCT );
#endif

	procPara2Struct = (PNLLDPARA2STRUCT)GetProcAddress(hInstance, szcFunc);

	pprgGlobal->setcmdllinstance(nCM, hInstance);
	pprgGlobal->setstruct2string(nCM, procStruct2String);
	pprgGlobal->setstruct2stringindex(nCM, procStruct2StringIndex);
	pprgGlobal->setstring2struct(nCM, procString2Struct);
	pprgGlobal->setopen(nCM, procOpen);
	pprgGlobal->setclose(nCM, procClose);
	pprgGlobal->setsendmessage(nCM, procSendMsg);
	pprgGlobal->setreceivemessage(nCM, procRecvMsg);
	pprgGlobal->setstartcommand(nCM, procStartCm);
	pprgGlobal->seterrorfunction(nCM, procErrorFunc);

	PANEL_USER_DLL pudData;
	pudData.setprwGlobal(NULL);
	pudData.setprgGlobal(pprgGlobal);

	return(1);
#endif//_OS9000
}

// MODULE   : PNLCloseCMDll
// ABSTRACT : CM DLLを開放する
// FUNCTION : none
// NOTE     : 
// RETURN   : 1:成功  0:失敗
// CREATE   : 98-10-26    普家浩文
// UPDATE   : none
void WINAPI PNLCloseCMDll(PPANEL_RUN_GLOBAL pprgGlobal, int nCM)
{
	ASSERT(pprgGlobal != NULL);
	ASSERT((nCM < 0) && (nCM <= MAX_CMID));

	pprgGlobal->setstruct2string(nCM, NULL);
	pprgGlobal->setstruct2stringindex(nCM, NULL);
	pprgGlobal->setstring2struct(nCM, NULL);
	pprgGlobal->setopen(nCM, NULL);
	pprgGlobal->setclose(nCM, NULL);
	pprgGlobal->setsendmessage(nCM, NULL);
	pprgGlobal->setreceivemessage(nCM, NULL);
	pprgGlobal->setstartcommand(nCM, NULL);
	pprgGlobal->seterrorfunction(nCM, NULL);
	if ( pprgGlobal->getcmdllinstance(nCM) != 0 )
		FreeLibrary(pprgGlobal->getcmdllinstance(nCM));
	pprgGlobal->setcmdllinstance(nCM, 0);
}
