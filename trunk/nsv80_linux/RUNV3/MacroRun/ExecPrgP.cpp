/*	@(h) ExecProgP.cpp

    @(s) 
		Operand 実行 ﾌﾟﾛｸﾞﾗﾑ(P??)
*/

/* XXX */

#include "runv3commoninclude.h"
#include <math.h>

#ifdef DMALLOC
#include "dmalloc.h"
#endif


int ExecPOW(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK stk_f1={0}, stk_f2={0} , left={0}, right={0}, result={0};
	/// 強制的にセットし2ﾜｰﾄﾞﾃﾞｰﾀを取得する
	memmove(&stk_f1,&stk[--(*stkp)],sizeof(MACRO_STACK));
	memmove(&stk_f2,&stk[--(*stkp)],sizeof(MACRO_STACK));
	if (CloneMacroObj(&stk_f1) != -1 && CloneMacroObj(&stk_f2) != -1) {
		if( stk_f1.nFlag == WORD_F ) {		// 第1ﾊﾟﾗﾒｰﾀがPTﾒﾓﾘ指定か？
			stk_f1.nFlag = FLOAT_F;
			if( stk_f1.pObj ) {stk_f1.pObj->nFlag=FLOAT_F;}
		} else {							// 第1ﾊﾟﾗﾒｰﾀが直接指定
			stk_f1.nFlag = FLOAT_F;
			if( stk_f1.pObj ) {stk_f1.pObj->nFlag=CONSTD_F;}
		}
		if( stk_f2.nFlag == WORD_F ) {		// 第2ﾊﾟﾗﾒｰﾀがPTﾒﾓﾘ指定か？
			stk_f2.nFlag = FLOAT_F;
			if( stk_f2.pObj ) {stk_f2.pObj->nFlag=FLOAT_F;}
		} else {							// 第2ﾊﾟﾗﾒｰﾀが直接指定
			stk_f2.nFlag = FLOAT_F;
			if( stk_f2.pObj ) {stk_f2.pObj->nFlag=CONSTD_F;}
		}
		if (get_stkval(&stk_f2,&left,pParam->pHandle) < 0
					|| get_stkval(&stk_f1,&right,pParam->pHandle) < 0){
			FreeMacroObj(&stk_f1);
			FreeMacroObj(&stk_f2);
			return -1;
		}
	}
	result.nFlag = ANS_DOUBLE_F;
	result.data.dv = pow(left.data.dv,right.data.dv);
	memmove(&stk[(*stkp)++],&result,sizeof(MACRO_STACK));
	FreeMacroObj(&stk_f1);
	FreeMacroObj(&stk_f2);

	return 0;
}
int ExecPREVPAGE(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	IPSSPnlCommandButton(pParam->pHandle,3,0);
	return 0;
}
int ExecPOLYPOINTS(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,pv,dv;
	int size,i;
	short *sp,*sp1,nID;
	long *lp1;
	ADDRESS_NUM *aNum;
	BYTE *pData;

	memmove(&pv,&stk[--(*stkp)],sizeof(MACRO_STACK));
	if(pv.nFlag != WORD_F && pv.nFlag != LONG_F)
		return -1;
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F)
		return -1;
	size = sv.data.lv;
	if(size <= 0){
		IPSSMacroError(pParam->pHandle,MACRO_RUN_ERR_ARG,pParam->nEventNo);
		return -2;
	}
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F)
		return -1;
	nID = (short)sv.data.lv;
	pData = (BYTE*)pv.pObj;
	pData += sizeof(MACRO_OBJ);		// data head
	aNum = (ADDRESS_NUM*)pData;
#ifdef _LINUX
	IPSSChgEndianAdr( aNum );
#endif /* _LINUX */
	sp = (short *)malloc(size*sizeof(short)*2);
	if(sp==NULL) return -1;
	if(pv.nFlag == WORD_F){
		sp1 = (short *)malloc(size*sizeof(short)*2);
	} else {
		sp1 = (short *)malloc(size*sizeof(long)*2);
	}
	if(sp1==NULL){
		free(sp);
		return -1;
	}
	if(IPSSGetMemData(pParam->pHandle,aNum,sp1,size*2,0, INVALID_CHECK_PTMEM, false) < 0){
		free(sp);
		free(sp1);
		return -1;
	}
	lp1 = (long*)sp1;
	for(i=0;i<size*2;i++){
		if(pv.nFlag == WORD_F){
			sp[i] = sp1[i];
		} else {
			sp[i] = (short)lp1[i];
		}
	}
	free(sp1);
	dv.data.lv = IPSSSetPolyPointsByID(pParam->pHandle,nID,size,sp);
	free(sp);
	dv.nFlag = ANS_INT_F;
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
