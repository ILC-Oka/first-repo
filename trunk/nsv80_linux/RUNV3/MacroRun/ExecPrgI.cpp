/*	@(h) ExecProgI.cpp

    @(s) 
		Operand 実行 ﾌﾟﾛｸﾞﾗﾑ(I??)
*/
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


/*
	ITOA,ITOAW
*/
int ExecITOA(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;
	char str[MAX_STRING_CHAR+1];

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	memmove(&dv,&stk[--(*stkp)],sizeof(MACRO_STACK));
	if(sv.nFlag != ANS_INT_F)
		return -1;
	sprintf(str,"%d",(short)sv.data.lv);
	if(nCode == 160){	/* ITOA */
		if(set_stkstr(&dv,str,STRING_TYPE_M,pParam->pHandle) < 0)
			return -1;
	} else {			/* ITOAW */
		if(set_stkstr(&dv,str,STRING_TYPE_M2U,pParam->pHandle) < 0)
			return -1;
	}
	return 0;
}
/*
	ITOH,ITOHW
*/
int ExecITOH(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;
	char str[MAX_STRING_CHAR+1];
	WORD wVal;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	memmove(&dv,&stk[--(*stkp)],sizeof(MACRO_STACK));
	if(sv.nFlag != ANS_INT_F)
		return -1;
	wVal = (WORD)sv.data.lv;
	sprintf(str,"%X",wVal);
	if(nCode == 161){	/* ITOH */
		if(set_stkstr(&dv,str,STRING_TYPE_M,pParam->pHandle) < 0)
			return -1;
	} else {			/* ITOHW */
		if(set_stkstr(&dv,str,STRING_TYPE_M2U,pParam->pHandle) < 0)
			return -1;
	}
	return 0;
}
