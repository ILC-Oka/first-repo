/*	@(h) ExecProgG.cpp	[SAKAUE_2000_09_30  関数ExecGETPARTSのnValの16ビット上位下位を入れ換える]
	@(h) ExecProgG.cpp

    @(s) 
		Operand 実行 ﾌﾟﾛｸﾞﾗﾑ(G??)
*/
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


int ExecGETMAX(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;
	int i,size;
	ADDRESS_NUM *aNum;
	BYTE *pData;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F)
		return -1;
	size = sv.data.lv;
	if(size <= 0)
		return -1;
	memmove(&dv,&stk[--(*stkp)],sizeof(MACRO_STACK));
	pData = (BYTE*)dv.pObj;
	pData += sizeof(MACRO_OBJ);		// data head
	aNum = (ADDRESS_NUM*)pData;
#ifdef _OS9000
	IPSSChgEndianAdr( aNum );
#endif /* _OS9000 */
	if(dv.nFlag == WORD_F){
		short nVal;
		short max;
		for(i=0;i<size;i++){
			if(IPSSGetMemData(pParam->pHandle,aNum,&nVal,1,i, INVALID_CHECK_PTMEM, false) < 0)
				return -1;
			if(nVal > max || i==0) max = nVal;
		}
		dv.nFlag = ANS_INT_F;
		dv.data.lv = max;
	} else if(dv.nFlag == LONG_F){
		long lVal;
		long max;
		for(i=0;i<size;i++){
			if(IPSSGetMemData(pParam->pHandle,aNum,&lVal,1,i*2, INVALID_CHECK_PTMEM, false) < 0)
				return -1;
			if(lVal > max || i==0) max = lVal;
		}
		dv.nFlag = ANS_INT_F;
		dv.data.lv = max;
	} else if(dv.nFlag == FLOAT_F){
		double dVal;
		double max;
		for(i=0;i<size;i++){
			if(IPSSGetMemData(pParam->pHandle,aNum,&dVal,1,i*4, INVALID_CHECK_PTMEM, false) < 0)
				return -1;
			if(dVal > max || i==0) max = dVal;
		}
		dv.nFlag = ANS_DOUBLE_F;
		dv.data.dv = max;
	} else {
		return -1;
	}
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
int ExecGETMIN(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;
	int i,size;
	ADDRESS_NUM *aNum;
	BYTE *pData;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F)
		return -1;
	size = sv.data.lv;
	if(size <= 0)
		return -1;
	memmove(&dv,&stk[--(*stkp)],sizeof(MACRO_STACK));
	pData = (BYTE*)dv.pObj;
	pData += sizeof(MACRO_OBJ);		// data head
	aNum = (ADDRESS_NUM*)pData;
#ifdef _OS9000
	IPSSChgEndianAdr( aNum );
#endif /* _OS9000 */
	if(dv.nFlag == WORD_F){
		short nVal;
		short min;
		for(i=0;i<size;i++){
			if(IPSSGetMemData(pParam->pHandle,aNum,&nVal,1,i, INVALID_CHECK_PTMEM, false) < 0)
				return -1;
			if(nVal < min || i==0) min = nVal;
		}
		dv.nFlag = ANS_INT_F;
		dv.data.lv = min;
	} else if(dv.nFlag == LONG_F){
		long lVal;
		long min;
		for(i=0;i<size;i++){
			if(IPSSGetMemData(pParam->pHandle,aNum,&lVal,1,i*2, INVALID_CHECK_PTMEM, false) < 0)
				return -1;
			if(lVal < min || i==0) min = lVal;
		}
		dv.nFlag = ANS_INT_F;
		dv.data.lv = min;
	} else if(dv.nFlag == FLOAT_F){
		double dVal;
		double min;
		for(i=0;i<size;i++){
			if(IPSSGetMemData(pParam->pHandle,aNum,&dVal,1,i*4, INVALID_CHECK_PTMEM, false) < 0)
				return -1;
			if(dVal < min || i==0) min = dVal;
		}
		dv.nFlag = ANS_DOUBLE_F;
		dv.data.dv = min;
	} else {
		return -1;
	}
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
int ExecGETPARTS(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv,vR[4];
	short nID,rPos[4];
	long i;
	rect r;
	ADDRESS_NUM *aNum;
	BYTE *pData;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	for(i=3;i>=0;i--)
		memmove(&vR[i],&stk[--(*stkp)],sizeof(MACRO_STACK));
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F)
		return -1;
	nID = (short)sv.data.lv;
	if(IPSSGetPartsRectByID(pParam->pHandle,nID,&r) < 0){
		dv.data.lv = -1;
	} else {
		rPos[0] = r.Xmin;
		rPos[1] = r.Ymin;
		rPos[2] = r.Xmax;
		rPos[3] = r.Ymax;
		for(i=0;i<4;i++){
			pData = (BYTE*)vR[i].pObj;
			pData += sizeof(MACRO_OBJ);		// data head

#ifdef _OS9000
			ADDRESS_NUM addressOS9;
  			cpy_ADDRESS_NUM( (void*)&addressOS9, (void *)pData );
	
	   		IPSSChgEndianAdr( &addressOS9 );
		 	aNum = (ADDRESS_NUM*)&addressOS9;
#else /* _OS9000 */
			aNum = (ADDRESS_NUM*)pData;
#endif

			if(vR[i].nFlag == WORD_F){
				short nVal = (short)rPos[i];
				if(IPSSSetMemData(pParam->pHandle,aNum,&nVal,1,0, INVALID_CHECK_PTMEM, false) < 0){
					return -1;
				}
			} else if(vR[i].nFlag == LONG_F){
				long nVal = rPos[i];
#ifdef	_OS9000
				// [SAKAUE_2000_09_30]
				// [nValの16ビット上位下位を入れ換える]
				// [Start]
				nVal = (((DWORD)(nVal >> 16) & 0xffffL) | ((DWORD)(nVal & 0xffffL) << 16));
				// [End]
#endif
				if(IPSSSetMemData(pParam->pHandle,aNum,&nVal,1,0, INVALID_CHECK_PTMEM, false) < 0){
					return -1;
				}
			} else {
				return -1;
			}
		}
		dv.data.lv = 0;
	}
	dv.nFlag = ANS_INT_F;
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
int ExecGETNUMVAL(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK dv;

	ASSERT(pParam != NULL);

	NUM_NUM *pNum = (NUM_NUM*)pParam->inpData;

	if(pParam->inpData == NULL)
		return -1;
	switch(pNum->nType){
		case TYPE_CHAR :            //  char型 
			dv.nFlag = ANS_INT_F;
			dv.data.lv = (long)pNum->data.cData;
			break;
		case TYPE_BYTE :            //  byte(unsigned char)型 
			dv.nFlag = ANS_INT_F;
			dv.data.lv = (long)pNum->data.bData;
			break;
		case TYPE_SHORT :           //  short型
			dv.nFlag = ANS_INT_F;
			dv.data.lv = (long)pNum->data.sData;
			break;
		case TYPE_WORD :            //  WORD(unsigned short)型
			dv.nFlag = ANS_INT_F;
			dv.data.lv = (long)pNum->data.wData;
			break;
		case TYPE_LONG :            //  long型
			dv.nFlag = ANS_INT_F;
			dv.data.lv = (long)pNum->data.lData;
			break;
		case TYPE_ULONG :           //  unsigned long型
			dv.nFlag = ANS_INT_F;
			dv.data.lv = pNum->data.ulData;
			break;
		case TYPE_FLOAT :           //  float型
			dv.nFlag = ANS_FLOAT_F;
			dv.data.fv = pNum->data.fData;
			break;
		case TYPE_DOUBLE :          //  double型
			dv.nFlag = ANS_DOUBLE_F;
			dv.data.dv = pNum->data.dData;
			break;
		default:
			return -1;
	}

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);

	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
