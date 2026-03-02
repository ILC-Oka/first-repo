/*	@(h) ExecProgT.cpp

    @(s) 
		Operand 実行 ﾌﾟﾛｸﾞﾗﾑ(T??)
*/
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

int ExecTIME(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv;
	time_t tm;
	ADDRESS_NUM *aNum;
	BYTE *pData;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	memmove(&sv,&stk[--(*stkp)],sizeof(MACRO_STACK));
	time(&tm);
	pData = (BYTE*)sv.pObj;
	pData += sizeof(MACRO_OBJ);		// data head
	aNum = (ADDRESS_NUM*)pData;
#ifdef _LINUX
	IPSSChgEndianAdr( aNum );
#endif /* _LINUX */
	if(sv.nFlag == WORD_F){
		short nVal = (short)tm;
		if(IPSSSetMemData(pParam->pHandle,aNum,&nVal,1,0, INVALID_CHECK_PTMEM, false) < 0){
			return -1;
		}
	} else if(sv.nFlag == LONG_F){
		long nVal = tm;
		if(IPSSSetMemData(pParam->pHandle,aNum,&nVal,1,0, INVALID_CHECK_PTMEM, false) < 0){
			return -1;
		}
	} else {
		return -1;
	}
	return 0;
}
