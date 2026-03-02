/*	@(h) ExecProgE.cpp

    @(s) 
		Operand 実行 ﾌﾟﾛｸﾞﾗﾑ(E??)
*/
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


/*
	EXP -> ExecMath
*/
/*
	EXP -> ExecMath
*/
int ExecExec(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
#ifndef _LINUX
	MACRO_STACK sv,dv;
	_TCHAR szExe[MAX_STRING_CHAR+1],szTitle[MAX_STRING_CHAR+1];
//	STARTUPINFO si;				// [NSV3 Porting]: TBD
//	PROCESS_INFORMATION pi;		// [NSV3 Porting]: TBD
	BOOL fRet;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F) return -1;
#ifdef _UNICODE
	if(get_stkstr(&stk[--(*stkp)],szTitle,MAX_STRING_CHAR,STRING_TYPE_U,pParam->pHandle) < 0)
		return -1;
	if(get_stkstr(&stk[--(*stkp)],szExe,MAX_STRING_CHAR,STRING_TYPE_U,pParam->pHandle) < 0)
		return -1;
#else
	if(get_stkstr(&stk[--(*stkp)],szTitle,MAX_STRING_CHAR,STRING_TYPE_M,pParam->pHandle) < 0)
		return -1;
	if(get_stkstr(&stk[--(*stkp)],szExe,MAX_STRING_CHAR,STRING_TYPE_M,pParam->pHandle) < 0)
		return -1;
#endif
//	memset(&si,0,sizeof(STARTUPINFO));			// [NSV3 Porting]: TBD
//	memset(&pi,0,sizeof(PROCESS_INFORMATION));	// [NSV3 Porting]: TBD
//	si.cb = sizeof(si);							// [NSV3 Porting]: TBD
#ifdef _WINDOWS
	si.dwFlags = STARTF_USESHOWWINDOW;
	si.wShowWindow = SW_SHOWNORMAL;
	if(sv.data.lv == 1)
		si.wShowWindow = SW_MINIMIZE;
	if(sv.data.lv == 2)
		si.wShowWindow = SW_MAXIMIZE;
	if(sv.data.lv == 3)
		si.wShowWindow = SW_HIDE;
	if(szTitle[0])
		si.lpTitle = szTitle;
	fRet = CreateProcess(NULL,szExe,NULL,NULL,FALSE,
						CREATE_NEW_CONSOLE,(void *)NULL,(LPCTSTR)NULL,&si,&pi);
#else
//	si.dwFlags = 1;						// [NSV3 Porting]: TBD
//	si.wShowWindow = SW_SHOWNORMAL;		// [NSV3 Porting]: TBD
	if(sv.data.lv == 3)
//		si.wShowWindow = SW_HIDE;		// [NSV3 Porting]: TBD
		;
	if(szTitle[0])
//		si.lpTitle = szTitle;			// [NSV3 Porting]: TBD
		;
#ifdef _WIN32_WCE

	fRet = CreateProcess(szExe,NULL,NULL,NULL,FALSE,
						0,(void *)NULL,NULL,NULL,&pi);
#else
//	fRet = CreateProcess(NULL,szExe,NULL,NULL,FALSE,				// [NSV3 Porting]: TBD
//						0,(void *)NULL,(LPCTSTR)NULL,&si,&pi);		// [NSV3 Porting]: TBD
#endif
#endif
	dv.nFlag = ANS_INT_F;
	if(fRet){		/* OK */
		dv.data.lv = 0;
//		CloseHandle(pi.hProcess);			// [NSV3 Porting]: TBD
	} else {
		dv.data.lv = -1;
	}
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
#endif// _LINUX
	return 0;
}
