/*	@(h) ExecProg0.cpp

    @(s) 
		Operand 実行 ﾌﾟﾛｸﾞﾗﾑ(==,!= etc)
*/
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/*
	==,!=.>,>=,<,<=
*/
int ExecCompare(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK s0,s1,answer;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&s1,pParam->pHandle);
	get_stkval(&stk[--(*stkp)],&s0,pParam->pHandle);
#ifndef _UNICODE
	char szBuffer0[MAX_STRING_CHAR+1],szBuffer1[MAX_STRING_CHAR+1];
#endif
	answer.nFlag = ANS_INT_F;
	if(s0.nFlag == ANS_INT_F){
		if(s1.nFlag == ANS_DOUBLE_F){
			s1.data.lv = (long)s1.data.dv;
		}else if(s1.nFlag != ANS_INT_F){
			return -1;			/* Error */
		}
		switch(nCode){
		case 1:		/* == */
			answer.data.lv = (s0.data.lv == s1.data.lv)? 1:0;
			break;
		case 2:		/* != */
			answer.data.lv = (s0.data.lv != s1.data.lv)? 1:0;
			break;
		case 3:		/* > */
			answer.data.lv = (s0.data.lv > s1.data.lv)? 1:0;
			break;
		case 4:		/* >= */
			answer.data.lv = (s0.data.lv >= s1.data.lv)? 1:0;
			break;
		case 5:		/* < */
			answer.data.lv = (s0.data.lv < s1.data.lv)? 1:0;
			break;
		case 6:		/* <= */
			answer.data.lv = (s0.data.lv <= s1.data.lv)? 1:0;
			break;
		}
	} else if(s0.nFlag == ANS_DOUBLE_F){
		if(s1.nFlag == ANS_INT_F){
			s1.data.dv = (double)s1.data.lv;
		}else if(s1.nFlag != ANS_DOUBLE_F){
			return -1;			/* Error */
		}
		switch(nCode){
		case 1:		/* == */
			answer.data.lv = (s0.data.dv == s1.data.dv)? 1:0;
			break;
		case 2:		/* != */
			answer.data.lv = (s0.data.dv != s1.data.dv)? 1:0;
			break;
		case 3:		/* > */
			answer.data.lv = (s0.data.dv > s1.data.dv)? 1:0;
			break;
		case 4:		/* >= */
			answer.data.lv = (s0.data.dv >= s1.data.dv)? 1:0;
			break;
		case 5:		/* < */
			answer.data.lv = (s0.data.dv < s1.data.dv)? 1:0;
			break;
		case 6:		/* <= */
			answer.data.lv = (s0.data.dv <= s1.data.dv)? 1:0;
			break;
		}
	} else if(s0.nFlag == ANS_STR_F){
		if(s1.nFlag != ANS_STR_F){
			return -1;
		}
#ifndef _UNICODE
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, s0.data.wcp,MAX_STRING_CHAR,szBuffer0, MAX_STRING_CHAR, NULL, NULL);
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, s1.data.wcp,MAX_STRING_CHAR,szBuffer1, MAX_STRING_CHAR, NULL, NULL);
#endif
		switch(nCode){
		case 1:		/* == */
#ifdef _UNICODE
			answer.data.lv = (_tcscmp(s0.data.wcp,s1.data.wcp)==0)? 1:0;
#else
			answer.data.lv = (_tcscmp(szBuffer0,szBuffer1)==0)? 1:0;
#endif
			break;
		case 2:		/* != */
#ifdef _UNICODE
			answer.data.lv = (_tcscmp(s0.data.wcp,s1.data.wcp)!=0)? 1:0;
#else
			answer.data.lv = (_tcscmp(szBuffer0,szBuffer1)!=0)? 1:0;
#endif
			break;
		case 3:		/* > */
#ifdef _UNICODE
			answer.data.lv = (_tcscmp(s0.data.wcp,s1.data.wcp)>0)? 1:0;
#else
			answer.data.lv = (_tcscmp(szBuffer0,szBuffer1)>0)? 1:0;
#endif
			break;
		case 4:		/* >= */
#ifdef _UNICODE
			answer.data.lv = (_tcscmp(s0.data.wcp,s1.data.wcp)>=0)? 1:0;
#else
			answer.data.lv = (_tcscmp(szBuffer0,szBuffer1)>=0)? 1:0;
#endif
			break;
		case 5:		/* < */
#ifdef _UNICODE
			answer.data.lv = (_tcscmp(s0.data.wcp,s1.data.wcp)<0)? 1:0;
#else
			answer.data.lv = (_tcscmp(szBuffer0,szBuffer1)<0)? 1:0;
#endif
			break;
		case 6:		/* <= */
#ifdef _UNICODE
			answer.data.lv = (_tcscmp(s0.data.wcp,s1.data.wcp)<=0)? 1:0;
#else
			answer.data.lv = (_tcscmp(szBuffer0,szBuffer1)<=0)? 1:0;
#endif
			break;
		}
	} else {
		return -1;
	}
	memmove(&stk[(*stkp)++],&answer,sizeof(MACRO_STACK));
	return 0;
}
/*
	|| OR
*/
int ExecLOR(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK s0,s1,answer;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&s1,pParam->pHandle);
	get_stkval(&stk[--(*stkp)],&s0,pParam->pHandle);
	answer.nFlag = ANS_INT_F;
	if(s0.nFlag != ANS_INT_F || s1.nFlag != ANS_INT_F){
		return -1;
	}
	answer.data.lv = (s0.data.lv || s1.data.lv)? 1:0;
	memmove(&stk[(*stkp)++],&answer,sizeof(MACRO_STACK));
	return 0;
}
/*
	&& AND
*/
int ExecLAND(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{

	MACRO_STACK s0,s1,answer;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&s1,pParam->pHandle);
	get_stkval(&stk[--(*stkp)],&s0,pParam->pHandle);
	answer.nFlag = ANS_INT_F;
	if(s0.nFlag != ANS_INT_F || s1.nFlag != ANS_INT_F){
		return -1;
	}
	answer.data.lv = (s0.data.lv && s1.data.lv)? 1:0;
	memmove(&stk[(*stkp)++],&answer,sizeof(MACRO_STACK));
	return 0;
}
/*
	if,elseif,else,endif
	何もしない(RunMacroにて処理)
*/
int ExecIfDummy(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	return 0;
}
/*
	=
*/
int ExecEqual(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	return set_stkval(&sv,&stk[--(*stkp)],pParam->pHandle);
}
/*
	+
*/
int ExecAdd(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	get_stkval(&stk[--(*stkp)],&dv,pParam->pHandle);
	//todo . 2010/06/29 浮動小数点演算の場合、最後に整数で値をセットする（過去との互換）
	if(dv.nFlag == ANS_DOUBLE_F || dv.nFlag == ANS_DOUBLE_L){
		if(sv.nFlag == ANS_DOUBLE_F || sv.nFlag == ANS_DOUBLE_L){
			dv.data.dv += sv.data.dv;
		} else if(sv.nFlag == ANS_INT_F){
			dv.data.dv += (double)sv.data.lv;
		} else {
			return -1;	/* error */
		}
		//todo . 2010/06/29 浮動小数点演算の場合、最後に整数で値をセットする（過去との互換）
		dv.nFlag = ANS_DOUBLE_L;
	} else if(dv.nFlag == ANS_INT_F){
		if(sv.nFlag == ANS_INT_F){
			dv.data.lv += sv.data.lv;
		//todo . 2010/06/29 浮動小数点演算の場合、最後に整数で値をセットする（過去との互換）
		} else if(sv.nFlag == ANS_DOUBLE_F || sv.nFlag == ANS_DOUBLE_L){
			dv.data.dv = ((double)dv.data.lv + sv.data.dv);
			//todo . 2010/06/29 浮動小数点演算の場合、最後に整数で値をセットする（過去との互換）
			dv.nFlag = ANS_DOUBLE_L;
//			dv.nFlag = ANS_DOUBLE_F;
		} else {
			return -1;	/* error */
		}
	} else {
		return -1;	/* error */
	}
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
/*
	-
*/
int ExecSubtract(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);
	
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	get_stkval(&stk[--(*stkp)],&dv,pParam->pHandle);
	//todo . 2010/06/29 浮動小数点演算の場合、最後に整数で値をセットする（過去との互換）
	if(dv.nFlag == ANS_DOUBLE_F || dv.nFlag == ANS_DOUBLE_L){
		if(sv.nFlag == ANS_DOUBLE_F || sv.nFlag == ANS_DOUBLE_L){
			dv.data.dv -= sv.data.dv;
		} else if(sv.nFlag == ANS_INT_F){
			dv.data.dv -= (double)sv.data.lv;
		} else {
			return -1;	/* error */
		}
		//todo . 2010/06/29 浮動小数点演算の場合、最後に整数で値をセットする（過去との互換）
		dv.nFlag = ANS_DOUBLE_L;
	} else if(dv.nFlag == ANS_INT_F){
		if(sv.nFlag == ANS_INT_F){
			dv.data.lv -= sv.data.lv;
		//todo . 2010/06/29 浮動小数点演算の場合、最後に整数で値をセットする（過去との互換）
		} else if(sv.nFlag == ANS_DOUBLE_F || sv.nFlag == ANS_DOUBLE_L){
			dv.data.dv = ((double)dv.data.lv - sv.data.dv);
			//todo . 2010/06/29 浮動小数点演算の場合、最後に整数で値をセットする（過去との互換）
			dv.nFlag = ANS_DOUBLE_L;
//			dv.nFlag = ANS_DOUBLE_F;
		} else {
			return -1;	/* error */
		}
	} else {
		return -1;	/* error */
	}
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
/*
	*
*/
int ExecMul(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	get_stkval(&stk[--(*stkp)],&dv,pParam->pHandle);
	//todo . 2010/06/29 浮動小数点演算の場合、最後に整数で値をセットする（過去との互換）
	if(dv.nFlag == ANS_DOUBLE_F || dv.nFlag == ANS_DOUBLE_L){
		if(sv.nFlag == ANS_DOUBLE_F || sv.nFlag == ANS_DOUBLE_L){
			dv.data.dv *= sv.data.dv;
		} else if(sv.nFlag == ANS_INT_F){
			dv.data.dv *= (double)sv.data.lv;
		} else {
			return -1;	/* error */
		}
		//todo . 2010/06/29 浮動小数点演算の場合、最後に整数で値をセットする（過去との互換）
		dv.nFlag = ANS_DOUBLE_L;
	} else if(dv.nFlag == ANS_INT_F){
		if(sv.nFlag == ANS_INT_F){
			dv.data.lv *= sv.data.lv;
		//todo . 2010/06/29 浮動小数点演算の場合、最後に整数で値をセットする（過去との互換）
		} else if(sv.nFlag == ANS_DOUBLE_F || sv.nFlag == ANS_DOUBLE_L){
			dv.data.dv = ((double)dv.data.lv * sv.data.dv);
			//todo . 2010/06/29 浮動小数点演算の場合、最後に整数で値をセットする（過去との互換）
			dv.nFlag = ANS_DOUBLE_L;
//			dv.nFlag = ANS_DOUBLE_F;
		} else {
			return -1;	/* error */
		}
	} else {
		return -1;	/* error */
	}
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
/*
	/
*/
int ExecDiv(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	get_stkval(&stk[--(*stkp)],&dv,pParam->pHandle);
	//todo . 2010/06/29 浮動小数点演算の場合、最後に整数で値をセットする（過去との互換）
	if(dv.nFlag == ANS_DOUBLE_F || dv.nFlag == ANS_DOUBLE_L){
		if(sv.nFlag == ANS_DOUBLE_F || sv.nFlag == ANS_DOUBLE_L){
			if(sv.data.dv == 0.0){
				IPSSMacroError(pParam->pHandle,MACRO_RUN_ERR_ZERODIV,pParam->nEventNo);
				return -2;
			}
			dv.data.dv /= sv.data.dv;
		} else if(sv.nFlag == ANS_INT_F){
			if(sv.data.lv == 0){
				IPSSMacroError(pParam->pHandle,MACRO_RUN_ERR_ZERODIV,pParam->nEventNo);
				return -2;
			}
			dv.data.dv /= (double)sv.data.lv;
		} else {
			return -1;	/* error */
		}
		//todo . 2010/06/29 浮動小数点演算の場合、最後に整数で値をセットする（過去との互換）
		dv.nFlag = ANS_DOUBLE_L;
	} else if(dv.nFlag == ANS_INT_F){
		if(sv.nFlag == ANS_INT_F){
			if(sv.data.lv == 0){
				IPSSMacroError(pParam->pHandle,MACRO_RUN_ERR_ZERODIV,pParam->nEventNo);
				return -2;
			}
			dv.data.lv /= sv.data.lv;
		//todo . 2010/06/29 浮動小数点演算の場合、最後に整数で値をセットする（過去との互換）
		} else if(sv.nFlag == ANS_DOUBLE_F || sv.nFlag == ANS_DOUBLE_L){
			if(sv.data.dv == 0.0){
				IPSSMacroError(pParam->pHandle,MACRO_RUN_ERR_ZERODIV,pParam->nEventNo);
				return -2;
			}
			dv.data.dv = ((double)dv.data.lv / sv.data.dv);
			//todo . 2010/06/29 浮動小数点演算の場合、最後に整数で値をセットする（過去との互換）
			dv.nFlag = ANS_DOUBLE_L;
//			dv.nFlag = ANS_DOUBLE_F;
		} else {
			return -1;	/* error */
		}
	} else {
		return -1;	/* error */
	}
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
/*
	%
*/
int ExecMod(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	get_stkval(&stk[--(*stkp)],&dv,pParam->pHandle);
	if(dv.nFlag == ANS_DOUBLE_F){
		if(sv.nFlag == ANS_DOUBLE_F){
			if(sv.data.dv == 0.0){
				IPSSMacroError(pParam->pHandle,MACRO_RUN_ERR_ZERODIV,pParam->nEventNo);
				return -2;
			}
			dv.data.lv = (long)dv.data.dv % (long)sv.data.dv;
		} else if(sv.nFlag == ANS_INT_F){
			if(sv.data.lv == 0){
				IPSSMacroError(pParam->pHandle,MACRO_RUN_ERR_ZERODIV,pParam->nEventNo);
				return -2;
			}
			dv.data.lv = (long)dv.data.dv % sv.data.lv;
		} else {
			return -1;	/* error */
		}
		dv.nFlag = ANS_INT_F;
	} else if(dv.nFlag == ANS_INT_F){
		if(sv.nFlag == ANS_INT_F){
			if(sv.data.lv == 0){
				IPSSMacroError(pParam->pHandle,MACRO_RUN_ERR_ZERODIV,pParam->nEventNo);
				return -2;
			}
			dv.data.lv %= sv.data.lv;
		} else if(sv.nFlag == ANS_DOUBLE_F){
			//todo . 2010/07/12  longにキャストして値を確認する。
			if((long)sv.data.dv == 0){
				IPSSMacroError(pParam->pHandle,MACRO_RUN_ERR_ZERODIV,pParam->nEventNo);
				return -2;
			}
			dv.data.lv %= (long)sv.data.dv;
		} else {
			return -1;	/* error */
		}
	} else {
		return -1;	/* error */
	}
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
/*
	>>,<<
*/
int ExecShift(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	get_stkval(&stk[--(*stkp)],&dv,pParam->pHandle);
	if(dv.nFlag == ANS_INT_F){
		if(sv.nFlag == ANS_INT_F){
			if(nCode == 22)
				dv.data.lv >>= sv.data.lv;
			else
				dv.data.lv <<= sv.data.lv;
		} else if(sv.nFlag == ANS_DOUBLE_F){
			if(nCode == 22)
				dv.data.lv >>= (long)sv.data.dv;
			else
				dv.data.lv <<= (long)sv.data.dv;
		} else {
			return -1;	/* error */
		}
	} else {
		return -1;	/* error */
	}
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
/*
	|
*/
int ExecOr(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv,tempS,tempD;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	get_stkval(&stk[--(*stkp)],&dv,pParam->pHandle);

	if(dv.nFlag == ANS_INT_F){
		if(sv.nFlag == ANS_INT_F){
			dv.data.lv |= sv.data.lv;
		} else if(sv.nFlag == ANS_DOUBLE_F){
			dv.data.lv |= (long)sv.data.dv;
		} else {
			return -1;	/* error */
		}
	} else {
		return -1;	/* error */
	}
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
/*
	&
*/
int ExecAnd(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv,tempS,tempD;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	get_stkval(&stk[--(*stkp)],&dv,pParam->pHandle);

	if(dv.nFlag == ANS_INT_F){
		if(sv.nFlag == ANS_INT_F){
			dv.data.lv &= sv.data.lv;
		} else if(sv.nFlag == ANS_DOUBLE_F){
			dv.data.lv &= (long)sv.data.dv;
		} else {
			return -1;	/* error */
		}
	} else {
		return -1;	/* error */
	}
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
/*
	!
*/
int ExecLnot(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,tempS;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);

	if(sv.nFlag == ANS_INT_F){
		sv.data.lv = !sv.data.lv;
	} else {
		return -1;	/* error */
	}
	memmove(&stk[(*stkp)++],&sv,sizeof(MACRO_STACK));
	return 0;
}
/*
	~
*/
int ExecBnot(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag == ANS_INT_F){
		sv.data.lv = ~sv.data.lv;
	} else {
		return -1;	/* error */
	}
	memmove(&stk[(*stkp)++],&sv,sizeof(MACRO_STACK));
	return 0;
}
/*
	^
*/
int ExecXor(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	get_stkval(&stk[--(*stkp)],&dv,pParam->pHandle);
	if(dv.nFlag == ANS_INT_F){
		if(sv.nFlag == ANS_INT_F){
			dv.data.lv ^= sv.data.lv;
		} else if(sv.nFlag == ANS_DOUBLE_F){
			dv.data.lv ^= (long)sv.data.dv;
		} else {
			return -1;	/* error */
		}
	} else {
		return -1;	/* error */
	}
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
/*
	-(正負反転)
*/
int ExecNeg(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag == ANS_DOUBLE_F){
		sv.data.dv = -sv.data.dv;
	} else if(sv.nFlag == ANS_INT_F){
		sv.data.lv = -sv.data.lv;
	} else {
		return -1;	/* error */
	}
	memmove(&stk[(*stkp)++],&sv,sizeof(MACRO_STACK));
	return 0;
}
