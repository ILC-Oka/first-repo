/*	@(h) ExecProgD.cpp

    @(s) 
		Operand 実行 ﾌﾟﾛｸﾞﾗﾑ(D??)
*/
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


#if defined(__cplusplus)
extern "C" {
#endif /* __cplusplus */
static int wCompareDown(const void *arg1,const void *arg2)
{
	ASSERT(arg1 != NULL);
	ASSERT(arg2 != NULL);
	return( *(short *)arg2 - *(short *)arg1);
}
static int lCompareDown(const void *arg1,const void *arg2)
{
	ASSERT(arg1 != NULL);
	ASSERT(arg2 != NULL);
	return( *(long *)arg2 - *(long *)arg1);
}
static int dCompareDown(const void *arg1,const void *arg2)
{
	double a;
	ASSERT(arg1 != NULL);
	ASSERT(arg2 != NULL);
	a =  *(double *)arg2 - *(double *)arg1;
	if(a>0.0) return(1);
	if(a<0.0) return(-1);
	return(0);
}
#if defined(__cplusplus)
}
#endif /* __cplusplus */
int ExecDSORT(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;
	int size;
	void *p;
	ADDRESS_NUM *aNums,*aNumd;
	BYTE *pData;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F) return -1;
	size = sv.data.lv;
	if(size <= 0){
		IPSSMacroError(pParam->pHandle,MACRO_RUN_ERR_ARG,pParam->nEventNo);
		return -2;
	}
	memmove(&sv,&stk[--(*stkp)],sizeof(MACRO_STACK));
	if(sv.nFlag != WORD_F && sv.nFlag != LONG_F && sv.nFlag != DOUBLE_F && sv.nFlag != STRINGS_F)
		return -1;
	memmove(&dv,&stk[--(*stkp)],sizeof(MACRO_STACK));
	if(sv.nFlag != dv.nFlag) return -1;
	pData = (BYTE*)sv.pObj;
	pData += sizeof(MACRO_OBJ);		// data head
	aNums = (ADDRESS_NUM*)pData;
#ifdef _LINUX
	IPSSChgEndianAdr( aNums );
#endif /* _LINUX */
	pData = (BYTE*)dv.pObj;
	pData += sizeof(MACRO_OBJ);		// data head
	aNumd = (ADDRESS_NUM*)pData;
#ifdef _LINUX
	IPSSChgEndianAdr( aNumd );
#endif /* _LINUX */
	p = NULL;
/* XXX */
	switch(dv.nFlag){
	case WORD_F:
		p = (short*)malloc(size*sizeof(short));
		if(p == NULL) return -1;
		if(IPSSGetMemData(pParam->pHandle,aNums,p,size,0, INVALID_CHECK_PTMEM, false) < 0){
			free(p);
			return -1;
		}
		qsort(p,size,sizeof(short),wCompareDown);
		if(IPSSSetMemData(pParam->pHandle,aNumd,p,size,0, INVALID_CHECK_PTMEM, false) < 0){
			free(p);
			return -1;
		}
		break;
	case LONG_F:
		p = (short*)malloc(size*sizeof(long));
		if(p == NULL) return -1;
		if(IPSSGetMemData(pParam->pHandle,aNums,p,size,0, INVALID_CHECK_PTMEM, false) < 0){
			free(p);
			return -1;
		}
		qsort(p,size,sizeof(long),lCompareDown);
		if(IPSSSetMemData(pParam->pHandle,aNumd,p,size,0, INVALID_CHECK_PTMEM, false) < 0){
			free(p);
			return -1;
		}
		break;
	case DOUBLE_F:
		p = (short*)malloc(size*sizeof(double));
		if(p == NULL) return -1;
		if(IPSSGetMemData(pParam->pHandle,aNums,p,size,0, INVALID_CHECK_PTMEM, false) < 0){
			free(p);
			return -1;
		}
		qsort(p,size,sizeof(double),dCompareDown);
		if(IPSSSetMemData(pParam->pHandle,aNumd,p,size,0, INVALID_CHECK_PTMEM, false) < 0){
			free(p);
			return -1;
		}
		break;
	case STRINGS_F:
		break;
	}
/* XXX */
	if(p) free(p);
	return 0;
}
int ExecDFC(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK dv;
	char* szFunc[MAX_STRING_CHAR+1];
	_TCHAR szDll[MAX_STRING_CHAR+1],szArg[MAX_STRING_CHAR+1];
	HINSTANCE hInst;
	DFCFUNCPROC pFunc;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

#ifdef _UNICODE
	if(get_stkstr(&stk[--(*stkp)],szArg,MAX_STRING_CHAR,STRING_TYPE_U,pParam->pHandle) < 0)
		return -1;
	if(get_stkstr(&stk[--(*stkp)],szFunc,MAX_STRING_CHAR,STRING_TYPE_U2M,pParam->pHandle) < 0)
		return -1;
	if(get_stkstr(&stk[--(*stkp)],szDll,MAX_STRING_CHAR,STRING_TYPE_U,pParam->pHandle) < 0)
		return -1;
#else
	if(get_stkstr(&stk[--(*stkp)],szArg,MAX_STRING_CHAR,STRING_TYPE_M,pParam->pHandle) < 0)
		return -1;
	if(get_stkstr(&stk[--(*stkp)],szFunc,MAX_STRING_CHAR,STRING_TYPE_M,pParam->pHandle) < 0)
		return -1;
	if(get_stkstr(&stk[--(*stkp)],szDll,MAX_STRING_CHAR,STRING_TYPE_M,pParam->pHandle) < 0)
		return -1;
#endif
	dv.nFlag = ANS_INT_F;
	dv.data.lv = -1;
	hInst = LoadLibrary(szDll);
	if(hInst){
#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
		WCHAR szFunc2[MAX_STRING_CHAR+1];
		mbstowcs( szFunc2,(LPCSTR)szFunc,MAX_STRING_CHAR );
		pFunc = (DFCFUNCPROC)GetProcAddress(hInst, szFunc2);
#else
		pFunc = (DFCFUNCPROC)GetProcAddress(hInst, (LPCSTR)szFunc);
#endif
		if(pFunc)
			dv.data.lv = (*pFunc)(pParam->pHandle,szArg);
		FreeLibrary(hInst);
	}
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));

	return 0;
}
