/*	@(h) ExecProgL.cpp

    @(s) 
		Operand 実行 ﾌﾟﾛｸﾞﾗﾑ(L??)
*/

/* XXX */
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//[2010.01.20 adachi LOCALTIME追加] START
static unsigned int mkBCD(unsigned int val0);
static void setReturnMacro(PMACRO_STACK stk, int returnVal);
//[2010.01.20 adachi LOCALTIME追加] END



int ExecLOADDB(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F)
		return -1;
	if(sv.data.lv > 0)		// 2000.2.10 Bugfix Dblock no.=1,2,3...
		dv.data.lv = IPSSAccessDBlock(pParam->pHandle,1,(short)sv.data.lv-1);
	else
		dv.data.lv = -1;
	dv.nFlag = ANS_INT_F;
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
/* LOCALTIMEマクロの処理
 * @param int nCode \n
 *      	I:マクロの機能No(ID) \n
 * @param PMACRO_STACK stk \n
 * 			I/O:マクロスタック \n
 * @param int *stkp \n
 * 			I/O:スタックポインタ \n
 * @param PMACRO_PARAM \n
 * 			I:オブジェクトデータ \n
 * @return int 0:エラー無し !0:エラー有り \n
 * @see ExecMain() \n
*/
int ExecLOCALTIME(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	ADDRESS_NUM *pSrcNum  = NULL;				/* S:コピー元の$Wの番号 */
	ADDRESS_NUM *pDestNum = NULL;				/* D:コピー先の$Wの番号 */

	MACRO_STACK srcVal,dstVal,retVal;			/* srcVal:引数Sについて dstVal:引数Dについて retVal:LOCALTIMEリターン用 */
	WORD sp[8];									/* データ格納用バッファ */
	time_t currentTime;							/* 取得した現在時間 */
	struct tm *pCnvTime;						/* 変換した現在時間 */

	/* WORK用の変数 */
	BYTE *pData = NULL;
	POMRON_DEVICE pOmronDev = NULL;
	ADDRESS_NUM aNumWk;
#ifdef SH_4
	ADDRESS_NUM aSrcNumWk_SH4;
	ADDRESS_NUM aDestNumWk_SH4;
#endif

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	/* 分割処理用の変数 */
	short *pMemData;
	int nSize;

	/* コピー先の$Wの番号を取得 */
	dstVal.pObj = NULL;				/* 不定値が入っているため、初期化 */
	get_stkval(&stk[--(*stkp)],&dstVal,pParam->pHandle);
	pData = (BYTE*)dstVal.pObj;
	if(NULL == pData){
		return -1;
	}
	pData += sizeof(MACRO_OBJ);
#ifdef SH_4
	cpy_ADDRESS_NUM( &aDestNumWk_SH4, (void *)pData );
	pDestNum = (ADDRESS_NUM*)&aDestNumWk_SH4;
#else /*SH_4*/
	pDestNum = (ADDRESS_NUM*)pData;
#endif /*SH_4*/

#ifdef CPU_BIGEND
	IPSSChgEndianAdr( pDestNum );
#endif /* CPU_BIGEND */

	/* コピー元の$Wの番号を取得 */
	srcVal.pObj = NULL;				/* 不定値が入っているため、初期化 */
	get_stkval(&stk[--(*stkp)],&srcVal,pParam->pHandle);
	pData = (BYTE*)srcVal.pObj;
	if(NULL == pData){
		return -1;
	}
	pData += sizeof(MACRO_OBJ);

#ifdef SH_4
	cpy_ADDRESS_NUM( &aSrcNumWk_SH4, (void *)pData );
	pSrcNum = (ADDRESS_NUM*)&aSrcNumWk_SH4;
#else /*SH_4*/
	pSrcNum = (ADDRESS_NUM*)pData;
#endif /*SH_4*/

#ifdef CPU_BIGEND
	IPSSChgEndianAdr( pSrcNum );
#endif /* CPU_BIGEND */

	/* 引数Sの範囲チェック */
	nSize = 4;
	pOmronDev = (POMRON_DEVICE)&(pSrcNum->data.localdevDev);
#ifdef _LINUX
	switch(pOmronDev->nDev){
	case DEV_SW:
		/// 先頭が37を越えている場合は、エラーにする($SWの最大値：40)
		if (pOmronDev->lAddress > 37) {
			setReturnMacro(&stk[(*stkp)++], -1);
			return 0;
		}
		break;
	case DEV_W:
		/// 先頭が65535を越えているか,32764を越えている場合は、エラーにする

		if ((pOmronDev->lAddress > 65535) || (pOmronDev->lAddress > 32764) ) {
			setReturnMacro(&stk[(*stkp)++], -1);
			return 0;
		}
		break;
	case DEV_HW:
		/// 先頭が8188を越えている場合は、エラーにする

		if (pOmronDev->lAddress > 8188){
			setReturnMacro(&stk[(*stkp)++], -1);
			return 0;
		}
		break;
	default:
		setReturnMacro(&stk[(*stkp)++], -1);
		return 0;
	}
#else
	switch(pOmronDev->nDev){
	case $SW:
		/// 先頭が37を越えている場合は、エラーにする($SWの最大値：40)
		if ( (pOmronDev->lAddress > 37) ) {
			setReturnMacro(&stk[(*stkp)++], -1);
			return 0;
		}
		break;
	case $W:
		/// 先頭が65535を越えているか,32764を越えている場合は、エラーにする

		if ((pOmronDev->lAddress > 65535) || (pOmronDev->lAddress > 32764) ) {
			setReturnMacro(&stk[(*stkp)++], -1);
			return 0;
		}
		break;
	case $HW:
		/// 先頭が8188を越えている場合は、エラーにする

		if (pOmronDev->lAddress > 8188){
			setReturnMacro(&stk[(*stkp)++], -1);
			return 0;
		}
		break;
	default:
		setReturnMacro(&stk[(*stkp)++], -1);
		return 0;
	}
#endif

	/* 引数Dの範囲チェック */
	nSize = 3;

	pOmronDev = (POMRON_DEVICE)&(pDestNum->data.localdevDev);
#ifdef _LINUX
	switch(pOmronDev->nDev){
	case DEV_SW:
		/// 先頭が38を越えている場合は、エラーにする($SWの最大値：40)
		if ( (pOmronDev->lAddress > 38) ) {
			setReturnMacro(&stk[(*stkp)++], -1);
			return 0;
		}
		break;
	case DEV_W:
		/// 先頭が65535を越えているか,32765の境界をまたぐ場合は、エラーにする

		if ( (pOmronDev->lAddress > 65535) || (pOmronDev->lAddress > 32765) ) {
			setReturnMacro(&stk[(*stkp)++], -1);
			return 0;
		}
		break;
	case DEV_HW:
		/// 先頭が8189を越えている場合は、エラーにする

		if (pOmronDev->lAddress > 8189){
			setReturnMacro(&stk[(*stkp)++], -1);
			return 0;
		}
		break;
	default:
		setReturnMacro(&stk[(*stkp)++], -1);
		return 0;
	}
#else
	switch(pOmronDev->nDev){
	case $SW:
		/// 先頭が38を越えている場合は、エラーにする($SWの最大値：40)
		if ( (pOmronDev->lAddress > 38) ) {
			setReturnMacro(&stk[(*stkp)++], -1);
			return 0;
		}
		break;
	case $W:
		/// 先頭が65535を越えているか,32765の境界をまたぐ場合は、エラーにする

		if ( (pOmronDev->lAddress > 65535) || (pOmronDev->lAddress > 32765) ) {
			setReturnMacro(&stk[(*stkp)++], -1);
			return 0;
		}
		break;
	case $HW:
		/// 先頭が8189を越えている場合は、エラーにする

		if (pOmronDev->lAddress > 8189){
			setReturnMacro(&stk[(*stkp)++], -1);
			return 0;
		}
		break;
	default:
		setReturnMacro(&stk[(*stkp)++], -1);
		return 0;
	}
#endif

	/* ロングワードアドレス指定の場合、ワードアドレス指定に変換する */
	if(pSrcNum->nType == 13){	/* TYPE_LOCALL */
		pSrcNum->nType = 12;	/* TYPE_LOCAL */
	}
	if(pDestNum->nType == 13){	/* TYPE_LOCALL */
		pDestNum->nType = 12;	/* TYPE_LOCAL */
	}

	/* アクセスエラーのチェック（テストランのみ） */

#ifndef _LINUX
	long lMax=0;								/* $W・$SWの上限（$W－デバイスライブラリ以外：32767 デバイスライブラリ:65535）*/
	pOmronDev = (POMRON_DEVICE)&(pSrcNum->data.localdevDev);
	lMax = (pOmronDev->lAddress <= 32762) ? 32768:65536;
	if((pOmronDev->lAddress + nSize) > lMax){
		setReturnMacro(&stk[(*stkp)++], -1);
		return -1;
	}
	pOmronDev = (POMRON_DEVICE)&(pDestNum->data.localdevDev);
	lMax = (pOmronDev->lAddress <= 32763) ? 32768:65536;
	if((pOmronDev->lAddress + nSize) > lMax){
		setReturnMacro(&stk[(*stkp)++], -1);
		return -1;
	}
#endif
	/* 引数チェック終了 */

	/* コピー元の$Wの番号から、コピーする4ワード分データを取得 */
	pMemData = (short*)sp;
	memcpy(&aNumWk,pSrcNum,sizeof(ADDRESS_NUM));

	/* データ取得 */
	if(IPSSGetMemData(pParam->pHandle,&aNumWk,&pMemData[0],4,0, INVALID_CHECK_PTMEM, false) < 0){
		setReturnMacro(&stk[(*stkp)++], -3);
			return 0;
	}

	unsigned short C0 = pMemData[0];
	unsigned short C1 = pMemData[1];
	unsigned short C2 = pMemData[2];
	unsigned short C3 = pMemData[3];
	// 取得したデータを経過時間[nsec]に変換
	double GetSecTime =( C0 + (C1*pow(2.0,(double)16)) + (C2*pow(2.0,(double)32)) + (C3*pow(2.0,(double)48)) ) / (pow(10.0,(double)9));
	unsigned int nVal[6];
	unsigned short secBCD, minBCD, hourBCD, dayBCD, monthBCD, yearBCD;
	unsigned short SetSec, SetMin, SetHour, SetDay, SetMon, SetYear;

	/* 取得した値が上限(2038/01/19 03:14:07)を超えた場合、エラーにする */
	if(GetSecTime > 0x7FFFFFFF)
	{
		/* マクロ処理エラーのダイアログを表示させないため、LOCALTIMEには"0"を返す */
		setReturnMacro(&stk[(*stkp)++], -2);
		return 0;
	}
	/* ローカルタイムの取得 */
	currentTime = (time_t)GetSecTime;
	pCnvTime = localtime(&currentTime);
	if(pCnvTime == NULL)
	{
		setReturnMacro(&stk[(*stkp)++], -4);
		return 0;
	}

	nVal[0] = (unsigned int)pCnvTime->tm_sec;
	nVal[1] = (unsigned int)pCnvTime->tm_min;
	nVal[2] = (unsigned int)pCnvTime->tm_hour;
	nVal[3] = (unsigned int)pCnvTime->tm_mday;
	nVal[4] = (unsigned int)pCnvTime->tm_mon+1;
	nVal[5] = (unsigned int)pCnvTime->tm_year+1900;

	/* BCD変換 */
	secBCD   = (unsigned short)mkBCD(nVal[0]);
	minBCD   = (unsigned short)mkBCD(nVal[1]);
	hourBCD  = (unsigned short)mkBCD(nVal[2]);
	dayBCD   = (unsigned short)mkBCD(nVal[3]);
	monthBCD = (unsigned short)mkBCD(nVal[4]);
	yearBCD  = (unsigned short)mkBCD(nVal[5]-1900);


	SetSec = secBCD & 0x00FF;
	SetMin = ((minBCD & 0x00FF)<<8);
	pMemData[0] = (short)(SetSec | SetMin);

	SetHour = hourBCD & 0x00FF;
	SetDay = ((dayBCD & 0x00FF)<<8);
	pMemData[1] = (short)(SetHour | SetDay);

	SetMon = monthBCD & 0x00FF;
	SetYear = ((yearBCD & 0x00FF)<<8);
	pMemData[2] = (short)(SetMon | SetYear);


	/* コピー元から取得したデータを、コピー先の$Wの番号から コピーする3ワード分セットする */
	memcpy(&aNumWk,pDestNum,sizeof(ADDRESS_NUM));
	if(IPSSSetMemData(pParam->pHandle,&aNumWk,&pMemData[0],3,0, INVALID_CHECK_PTMEM, false) < 0){
		setReturnMacro(&stk[(*stkp)++], -3);
		return 0;
	}
	setReturnMacro(&stk[(*stkp)++], 0);
	return 0;
}
/*
	LOG,LOG10 -> ExecMath
*/
/*
	LTOA,LTOAW
*/
int ExecLTOA(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;
	char str[MAX_STRING_CHAR+1];

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	memmove(&dv,&stk[--(*stkp)],sizeof(MACRO_STACK));
	if(sv.nFlag != ANS_INT_F)
		return -1;
	sprintf(str,"%d",sv.data.lv);
	if(nCode == 212){	/* LTOA */
		if(set_stkstr(&dv,str,STRING_TYPE_M,pParam->pHandle) < 0)
			return -1;
	} else {			/* LTOAW */
		if(set_stkstr(&dv,str,STRING_TYPE_M2U,pParam->pHandle) < 0)
			return -1;
	}
	return 0;
}
/*
	LTOH,LTOHW
*/
int ExecLTOH(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;
	char str[MAX_STRING_CHAR+1];

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	memmove(&dv,&stk[--(*stkp)],sizeof(MACRO_STACK));
	if(sv.nFlag != ANS_INT_F)
		return -1;
	sprintf(str,"%X",sv.data.lv);
	if(nCode == 213){	/* LTOH */
		if(set_stkstr(&dv,str,STRING_TYPE_M,pParam->pHandle) < 0)
			return -1;
	} else {			/* LTOHW */
		if(set_stkstr(&dv,str,STRING_TYPE_M2U,pParam->pHandle) < 0)
			return -1;
	}
	return 0;
}
int ExecLogFunc(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;
	dv.nFlag = ANS_INT_F;
	switch(nCode){
	case 480:		/* Stop data log */
		get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
		if(sv.nFlag != ANS_INT_F)
			return -1;
		if(sv.data.lv > 0)
			dv.data.lv = IPSSAccessTrendData(pParam->pHandle,2,(short)sv.data.lv-1);
		else
			dv.data.lv = -1;
		break;
	case 481:		/* Start data log */
		get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
		if(sv.nFlag != ANS_INT_F)
			return -1;
		if(sv.data.lv > 0)
			dv.data.lv = IPSSAccessTrendData(pParam->pHandle,3,(short)sv.data.lv-1);
		else
			dv.data.lv = -1;
		break;
	case 482:		/* Save data log */
		get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
		if(sv.nFlag != ANS_INT_F)
			return -1;
		if(sv.data.lv > 0)
			dv.data.lv = IPSSAccessTrendData(pParam->pHandle,4,(short)sv.data.lv-1);
		else
			dv.data.lv = -1;
		break;
	case 483:		/* Save alarm log */
		get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
		if(sv.nFlag != ANS_INT_F)
			return -1;
		if(sv.data.lv != 0 && sv.data.lv != 1)
			dv.data.lv = -1;
		else
			dv.data.lv = IPSSSaveDataLog(pParam->pHandle,(sv.data.lv==0)? 0:2);
		break;
	case 484:		/* Save error log */
		dv.data.lv = IPSSSaveDataLog(pParam->pHandle,5);
		break;
	case 485:		/* Save operation log */
		dv.data.lv = IPSSSaveDataLog(pParam->pHandle,4);
		break;
	default:
		return -1;
		break;
	}
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
/* [LOCALTIME対応] BCDに変換 */
static unsigned int mkBCD(unsigned int val0)
{
	unsigned int n[8], val1;
	int i;

	for(i=0;i<8;i++){
		n[i]=val0%10;
		val0/=10;
	}
	val1 = 0;
	for(i=0;i<8;i++){
		val1 *= 0x10;
		val1 += n[7-i];
	}
	return val1;
}
/* [LOCALTIME対応] マクロ関数にリターン値を返す */
static void setReturnMacro(PMACRO_STACK stk, int returnVal)
{
	MACRO_STACK retVal;

	retVal.nFlag = ANS_INT_F;
	retVal.data.lv = returnVal;
	memmove(stk,&retVal,sizeof(MACRO_STACK));
}
