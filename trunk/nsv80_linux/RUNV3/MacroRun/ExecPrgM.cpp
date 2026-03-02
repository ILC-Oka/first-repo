/*	@(h) ExecProgM.cpp

    @(s) 
		Operand 実行 ﾌﾟﾛｸﾞﾗﾑ(M??)
*/
#include "runv3commoninclude.h"
#include <math.h>

#ifdef DMALLOC
#include "dmalloc.h"
#endif

int ExecMAX(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK s1,s2,dv;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&s1,pParam->pHandle);
	get_stkval(&stk[--(*stkp)],&s2,pParam->pHandle);
	if(s1.nFlag == ANS_DOUBLE_F){
		if(s2.nFlag != ANS_DOUBLE_F)
			return -1;
		dv.data.dv = (s1.data.dv > s2.data.dv)? s1.data.dv:s2.data.dv;
		dv.nFlag = ANS_DOUBLE_F;
	} else if(s1.nFlag == ANS_INT_F){
		if(s2.nFlag != ANS_INT_F)
			return -1;
		dv.data.lv = (s1.data.lv > s2.data.lv)? s1.data.lv:s2.data.lv;
		dv.nFlag = ANS_INT_F;
	} else {
		return -1;
	}
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
int ExecMIN(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK s1,s2,dv;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&s1,pParam->pHandle);
	get_stkval(&stk[--(*stkp)],&s2,pParam->pHandle);
	if(s1.nFlag == ANS_DOUBLE_F){
		if(s2.nFlag != ANS_DOUBLE_F)
			return -1;
		dv.data.dv = (s1.data.dv < s2.data.dv)? s1.data.dv:s2.data.dv;
		dv.nFlag = ANS_DOUBLE_F;
	} else if(s1.nFlag == ANS_INT_F){
		if(s2.nFlag != ANS_INT_F)
			return -1;
		dv.data.lv = (s1.data.lv < s2.data.lv)? s1.data.lv:s2.data.lv;
		dv.nFlag = ANS_INT_F;
	} else {
		return -1;
	}
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
int ExecMEMCPY(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,s1,d;
	int size;
	short *sp;
	ADDRESS_NUM *aNum;
	BYTE *pData;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F)
		return -1;
	size = sv.data.lv;
	if(size < 0){
		IPSSMacroError(pParam->pHandle,MACRO_RUN_ERR_ARG,pParam->nEventNo);
		return -2;
	}
	if(size == 0) return 0;
	memmove(&s1,&stk[--(*stkp)],sizeof(MACRO_STACK));
	if(s1.nFlag != WORD_F && s1.nFlag != LONG_F)
		return -1;
	memmove(&d,&stk[--(*stkp)],sizeof(MACRO_STACK));
	if(d.nFlag != WORD_F && d.nFlag != LONG_F)
		return -1;
	sp = (short *)malloc(size*sizeof(short));
	if(sp==NULL) return -1;
	pData = (BYTE*)s1.pObj;
	pData += sizeof(MACRO_OBJ);		// data head
	aNum = (ADDRESS_NUM*)pData;
#ifdef _LINUX
	IPSSChgEndianAdr( aNum );
#endif /* _LINUX */
	if(IPSSGetMemData(pParam->pHandle,aNum,sp,(s1.nFlag==LONG_F)? size/2:size,0, INVALID_CHECK_PTMEM, false) < 0){
		free(sp);
		return -1;
	}
	pData = (BYTE*)d.pObj;
	pData += sizeof(MACRO_OBJ);		// data head
	aNum = (ADDRESS_NUM*)pData;
#ifdef _LINUX
	IPSSChgEndianAdr( aNum );
#endif /* _LINUX */
	if(IPSSSetMemData(pParam->pHandle,aNum,sp,(d.nFlag==LONG_F)? size/2:size,0, INVALID_CHECK_PTMEM, false) < 0){
		free(sp);
		return -1;
	}
	free(sp);
	return 0;
}
/**
 * MemSetマクロ命令処理関数です。\n
 * PT-WORDメモリ($W/$HW)の領域に指定値を指定ｻｲｽﾞ分ｾｯﾄします。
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
 * @note 2004.11.29 [NSV620]NSで再実装する \n
 *
 */
int ExecMEMSET(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,s1,d;
	int i,nSize;
	char *cp;
	short *sp;
	ADDRESS_NUM *pDstNum = NULL;			// D:書込み先$Bのｱﾄﾞﾚｽ
	BYTE *pData;
	ADDRESS_NUM aNumWk;
	int nRet=0;

	/* 分割処理用の変数 */
	int SET_SIZE;
	short nLoop;
	int nWk1;
	short nSetSize;

#ifdef _LINUX
	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);
#endif
	/// ＭｅｍＳｅｔ(D,c,n);
	/// n:ｾｯﾄするﾜｰﾄﾞ数取得
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F) { return -1; }
	nSize = sv.data.lv;
	if(nSize < 0){
		IPSSMacroError(pParam->pHandle,MACRO_RUN_ERR_ARG,pParam->nEventNo);
		return -2;
	}
	if(nSize == 0) { return 0; }

	/// c:ｾｯﾄする値取得
	get_stkval(&stk[--(*stkp)],&s1,pParam->pHandle);
	if(s1.nFlag != ANS_INT_F) {	return -1;}

	/// D:ｾｯﾄするｱﾄﾞﾚｽ取得
	memmove(&d,&stk[--(*stkp)],sizeof(MACRO_STACK));
	if(d.nFlag != WORD_F && d.nFlag != LONG_F) {return -1;}
	pData = (BYTE*)d.pObj;
	pData += sizeof(MACRO_OBJ);		// data head
#ifdef SH_4
	cpy_ADDRESS_NUM( &aNumWk, (void *)pData );
	pDstNum = (ADDRESS_NUM*)&aNumWk;
#else /*SH_4*/
	pDstNum = (ADDRESS_NUM*)pData;
#endif /*SH_4*/

#ifdef CPU_BIGEND
	IPSSChgEndianAdr( pDstNum );
#endif /* CPU_BIGEND */

	/// ｾｯﾄするｱﾄﾞﾚｽ取得に$SBが設定されていないか確認
	POMRON_DEVICE pOmronDev = NULL;
	pOmronDev = (POMRON_DEVICE)&(pDstNum->data.localdevDev);
#ifdef _LINUX
	switch(pOmronDev->nDev){
	case DEV_SW:
		/// 先頭が38を越えているか,39の境界をまたぐ場合は、エラーにする
		if ( (pOmronDev->lAddress > 38) || 
			((pOmronDev->lAddress < 39) && (pOmronDev->lAddress + nSize > 39)) ) {
			nRet=-2;
		}
		break;
	case DEV_W:
		/// 先頭が65535を越えているか,32768の境界をまたぐ場合は、エラーにする
// 2006.02.28	[NSV660]APT05-057対応
		if ( (pOmronDev->lAddress > 65535) || 
			((pOmronDev->lAddress < 32768) && (pOmronDev->lAddress + nSize > 32768)) ) {
			nRet=-2;
		}
		break;
	case DEV_HW:
		/// 先頭が8191を越えているか,8182の境界をまたぐ場合は、エラーにする
		if ( (pOmronDev->lAddress > 8191) || 
			((pOmronDev->lAddress < 8192) && (pOmronDev->lAddress + nSize > 8192)) ) {
			nRet=-2;
		}
		break;
	case DEV_TR:	/* NSJ対応($TRの範囲チェックは行わない) */
		break;
	case DEV_GW:
		/// 先頭が65535を越えているか,65535の境界をまたぐ場合は、エラーにする
		if ( (pOmronDev->lAddress > 65535) || 
			((pOmronDev->lAddress < 65536) && (pOmronDev->lAddress + nSize > 65536)) ) {
			nRet=-2;
		}
		break;
	default:
		nRet=-2;
		break;
	}
#else
	switch(pOmronDev->nDev){
	case $SW:
		/// 先頭が38を越えているか,39の境界をまたぐ場合は、エラーにする
		if ( (pOmronDev->lAddress > 38) || 
			((pOmronDev->lAddress < 39) && (pOmronDev->lAddress + nSize > 39)) ) {
			nRet=-2;
		}
		break;
	case $W:
		/// 先頭が65535を越えているか,32768の境界をまたぐ場合は、エラーにする
// 2006.02.28	[NSV660]APT05-057対応
		if ( (pOmronDev->lAddress > 65535) || 
			((pOmronDev->lAddress < 32768) && (pOmronDev->lAddress + nSize > 32768)) ) {
			nRet=-2;
		}
		break;
	case $HW:
		/// 先頭が8191を越えているか,8182の境界をまたぐ場合は、エラーにする
		if ( (pOmronDev->lAddress > 8191) || 
			((pOmronDev->lAddress < 8192) && (pOmronDev->lAddress + nSize > 8192)) ) {
			nRet=-2;
		}
		break;
	case $TR:	/* NSJ対応($TRの範囲チェックは行わない) */
		break;
	case $GW:
		/// 先頭が65535を越えているか,65536の境界をまたぐ場合は、エラーにする
		if ( (pOmronDev->lAddress > 65535) || 
			((pOmronDev->lAddress < 65536) && (pOmronDev->lAddress + nSize > 65536)) ) {
			nRet=-2;
		}
		break;
	default:
		nRet=-2;
		break;
	}
#endif
	if( nRet ) {
		IPSSMacroError(pParam->pHandle,MACRO_RUN_ERR_ARG,pParam->nEventNo);
		return -2;
	}
	if(pDstNum->nType == 13){	/* TYPE_LOCALL */
		pDstNum->nType = 12;	/* TYPE_LOCAL */
	}
	
	/// 書込み用ﾜｰｸ領域作成SET値ｾｯﾄ
	cp = (char *)malloc(nSize*sizeof(short));
	if(cp==NULL) {return -1;}
	sp = (short *)cp;
	for(i=0;i<nSize;i++){
		sp[i] = (short)s1.data.lv;
	}

	/// local device の時はword単位になるのでword分確保
	/// PTﾒﾓﾘに値書込み
	memcpy(&aNumWk,pDstNum,sizeof(ADDRESS_NUM));
#ifndef _LINUX
	SET_SIZE = ((pOmronDev->lAddress)%256 == 0) ? 255 : 256;
#else
	SET_SIZE = ((pOmronDev->lAddress)%2000 == 0) ? 1999 : 2000;
#endif
	nLoop = nSize/SET_SIZE+1;
	nWk1 = nSize;

	for(i=0;(i<nLoop) && (nWk1>0);i++){
		nSetSize = (nWk1 < SET_SIZE) ? nWk1 : SET_SIZE;
		if(IPSSSetMemData(pParam->pHandle,&aNumWk,sp,nSetSize,0, INVALID_CHECK_PTMEM, false) < 0){
			free(cp);
			cp = NULL;
			return -1;
		}

//		aNumWk.data.localdevDev.lAddress += SET_SIZE;		// [NSV3 Porting]: TBD
		nWk1 -= SET_SIZE;
		sp += SET_SIZE;
	}
	free(cp);
	cp = NULL;
	return 0;
}
int ExecMKTIME(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;
	struct tm tmb;
	ADDRESS_NUM *aNum;
	BYTE *pData;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	memmove(&sv,&stk[--(*stkp)],sizeof(MACRO_STACK));
	pData = (BYTE*)sv.pObj;
	pData += sizeof(MACRO_OBJ);		// data head
	aNum = (ADDRESS_NUM*)pData;
#ifdef _LINUX
	IPSSChgEndianAdr( aNum );
#endif /* _LINUX */
	if(sv.nFlag == WORD_F){
		short nVal[6];
		if(IPSSGetMemData(pParam->pHandle,aNum,nVal,6,0, INVALID_CHECK_PTMEM, false) < 0){
			return -1;
		}
		tmb.tm_sec = (int)nVal[0];
		tmb.tm_min = (int)nVal[1];
		tmb.tm_hour = (int)nVal[2];
		tmb.tm_mday = (int)nVal[3];
		tmb.tm_mon = (int)(nVal[4]-1);
		tmb.tm_year = (int)(nVal[5]-1900);
	} else if(sv.nFlag == LONG_F){
		long lVal[6];
		if(IPSSGetMemData(pParam->pHandle,aNum,lVal,6,0, INVALID_CHECK_PTMEM, false) < 0){
			return -1;
		}
		tmb.tm_sec = (int)lVal[0];
		tmb.tm_min = (int)lVal[1];
		tmb.tm_hour = (int)lVal[2];
		tmb.tm_mday = (int)lVal[3];
		tmb.tm_mon = (int)(lVal[4]-1);
		tmb.tm_year = (int)(lVal[5]-1900);
	} else {
		return -1;
	}
	dv.nFlag = ANS_INT_F;
	dv.data.lv = mktime(&tmb);
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
/**
 * MOVEPARTSマクロの処理です。 \n
 * @param int nCode \n
 *      	I:マクロの機能No(ID) \n
 * @param PMACRO_STACK stk \n
 * 			I/O:マクロスタック \n
 * @param int *stkp \n
 * 			I/O:スタックポインタ \n
 * @param PMACRO_PARAM \n
 * 			I:オブジェクトデータ \n
 *
 * @return int 0:エラー無し -1:パラメータ異常 \n
 *              
 * @see ExecMain() \n
 *
 */
int ExecMOVEPARTS(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv,xv,yv;
	short nID,nOff;
	rect r;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&yv,pParam->pHandle);
	if(yv.nFlag != ANS_INT_F)
		return -1;
	get_stkval(&stk[--(*stkp)],&xv,pParam->pHandle);
	if(xv.nFlag != ANS_INT_F)
		return -1;
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F)
		return -1;
	nID = (short)sv.data.lv;
	if(IPSSGetPartsRectByID(pParam->pHandle,nID,&r) < 0){
		dv.data.lv = -1;
	} else {
		nOff = (short)xv.data.lv - r.Xmin;
		r.Xmin = (short)xv.data.lv;
		r.Xmax += nOff;
		nOff = (short)yv.data.lv - r.Ymin;
		r.Ymin = (short)yv.data.lv;
		r.Ymax += nOff;
		if(IPSSSetPartsRectByID(pParam->pHandle,nID,&r) < 0){
			dv.data.lv = -1;
		} else {
			dv.data.lv = 0;
		}
	}
	dv.nFlag = ANS_INT_F;
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));

	// MOVEPARTSを行うと、重なり情報と実際の重なり位置が一致しなくなるので
	// 従来の重なり描画を行わせる。
	IPSSSetOverDrawType( pParam->pHandle, 1 );

	return 0;
}
int ExecMovePopw(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,sv1,sv2,dv;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F)
		return -1;
	get_stkval(&stk[--(*stkp)],&sv1,pParam->pHandle);
	if(sv1.nFlag != ANS_INT_F)
		return -1;
	dv.data.lv = -1;
	switch(nCode){
	case 230:		// x,y
		get_stkval(&stk[--(*stkp)],&sv2,pParam->pHandle);
		if(sv2.nFlag != ANS_INT_F)
			return -1;
		dv.data.lv = IPSSPnlCommandButtonNew(pParam->pHandle,4,sv2.data.lv,sv1.data.lv,sv.data.lv);
		break;
	case 232:		// down
		dv.data.lv = IPSSPnlCommandButtonNew(pParam->pHandle,1,sv1.data.lv,sv.data.lv,0);
		break;
	case 233:		// left
		dv.data.lv = IPSSPnlCommandButtonNew(pParam->pHandle,2,sv1.data.lv,sv.data.lv,0);
		break;
	case 234:		// right
		dv.data.lv = IPSSPnlCommandButtonNew(pParam->pHandle,3,sv1.data.lv,sv.data.lv,0);
		break;
	case 235:		// up
		dv.data.lv = IPSSPnlCommandButtonNew(pParam->pHandle,0,sv1.data.lv,sv.data.lv,0);
		break;
	}
	dv.nFlag = ANS_INT_F;
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
int ExecMSGBOX(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	int flag,ret;
	MACRO_STACK sv,dv;
	_TCHAR title[MAX_STRING_CHAR+1],msg[MAX_STRING_CHAR+1];

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F)
		return -1;
#ifdef _UNICODE
	if(get_stkstr(&stk[--(*stkp)],title,MAX_STRING_CHAR,STRING_TYPE_U,pParam->pHandle) < 0)
		return -1;
	if(get_stkstr(&stk[--(*stkp)],msg,MAX_STRING_CHAR,STRING_TYPE_U,pParam->pHandle) < 0)
		return -1;
#else
	if(get_stkstr(&stk[--(*stkp)],title,MAX_STRING_CHAR,STRING_TYPE_U2M,pParam->pHandle) < 0)
		return -1;
	if(get_stkstr(&stk[--(*stkp)],msg,MAX_STRING_CHAR,STRING_TYPE_U2M,pParam->pHandle) < 0)
		return -1;
#endif
	flag = 0;
	switch(sv.data.lv & 0xf){
	case 0:
		flag = MB_ICONSTOP;
		break;
	case 1:
		flag = MB_ICONQUESTION;
		break;
	case 2:
		flag = MB_ICONEXCLAMATION;
		break;
	case 3:
		flag = MB_ICONINFORMATION;
		break;
	}
	switch(sv.data.lv & 0xf0){
	case 0x0:
		flag |= MB_OK;
		break;
	case 0x10:
		flag |= MB_OKCANCEL;
		break;
	case 0x20:
		flag |= MB_RETRYCANCEL;
		break;
	case 0x30:
		flag |= MB_YESNO;
		break;
	case 0x40:
		flag |= MB_YESNOCANCEL;
		break;
	case 0x50:
		flag |= MB_ABORTRETRYIGNORE;
		break;
	}
WCHAR tmpMsg[256],tmpTitle[256];
#ifdef _LINUX
int i;
char tmpChange[2],temp;
			for(i=0;i<MAX_STRING_CHAR;i++){
				if(msg[i] == 0) break;
#ifdef _DEBUG_ON
				printf("tmpMsg[i](Befor)=%d",msg[i]);
#endif

				tmpMsg[i] = msg[i];
				IPSSChgEndian16( (short *)&tmpMsg[i] );
#ifdef _DEBUG_ON
				printf("tmpMsg[i](After)=%d",tmpMsg[i]);
#endif
			}
			tmpMsg[i] = 0;

			for(i=0;i<MAX_STRING_CHAR;i++){
				if(title[i] == 0) break;
				tmpTitle[i] = title[i];
				IPSSChgEndian16( (short *)&tmpTitle[i] );
			}
			tmpTitle[i] = 0;
#else
          _tcscpy(tmpMsg,msg);
		  _tcscpy(tmpTitle,title);
#endif

	ret = IPSSMessageBox(pParam->pHandle,tmpMsg,tmpTitle,flag);
	dv.nFlag = ANS_INT_F;
	switch(ret){
	case IDOK:
		dv.data.lv = 0;
		break;
	case IDCANCEL:
		dv.data.lv = 1;
		break;
	case IDYES:
		dv.data.lv = 2;
		break;
	case IDNO:
		dv.data.lv = 3;
		break;
	case IDIGNORE:
		dv.data.lv = 4;
		break;
	case IDRETRY:
		dv.data.lv = 5;
		break;
	case IDABORT:
		dv.data.lv = 6;
		break;
	}
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
/*
	sin,cos,tan,acos,asin,atan,atan2,deg2rad,rad2deg
	log,log10,floor,ceil
*/
int ExecMath(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,s1,dv,stk_f1;
	double x,x1,y;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);
	/// todo 1. 強制的にセットし2ﾜｰﾄﾞﾃﾞｰﾀを取得する
	sv.nFlag = ANS_DOUBLE_F;
	memmove(&stk_f1,&stk[--(*stkp)],sizeof(MACRO_STACK));

	if (CloneMacroObj(&stk_f1) == -1) {
		return -1;
	}

	if( stk_f1.nFlag == WORD_F ) {		// 第1ﾊﾟﾗﾒｰﾀがPTﾒﾓﾘ指定か？
		stk_f1.nFlag = FLOAT_F;
		if( stk_f1.pObj ) {stk_f1.pObj->nFlag=FLOAT_F;}
	} else {							// 第1ﾊﾟﾗﾒｰﾀが直接指定
		stk_f1.nFlag = FLOAT_F;
		if( stk_f1.pObj ) {stk_f1.pObj->nFlag=CONSTD_F;}
	}

	get_stkval(&stk_f1,&sv,pParam->pHandle);
///	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag == ANS_DOUBLE_F)
		x = sv.data.dv;
	else if(sv.nFlag == ANS_INT_F)
		x = (double)sv.data.lv;
	else {
		FreeMacroObj(&stk_f1);
		return -1;
	}
	switch(nCode){
	case 40:		/* ACOS */
		y = acos(x);
		break;
	case 41:		/* ASIN */
		y = asin(x);
		break;
	case 42:		/* ATAN */
		y = atan(x);
		break;
	case 43:		/* ATAN2 */
		{
			MACRO_STACK stk_f2;
			memmove(&stk_f2,&stk[--(*stkp)],sizeof(MACRO_STACK));

			if (CloneMacroObj(&stk_f2) == -1) {
				FreeMacroObj(&stk_f1);
				return -1;
			}

			if( stk_f2.nFlag == WORD_F ) {		// 第2ﾊﾟﾗﾒｰﾀがPTﾒﾓﾘ指定か？
				stk_f2.nFlag = FLOAT_F;
				if( stk_f2.pObj ) {stk_f2.pObj->nFlag=FLOAT_F;}
			} else {							// 第2ﾊﾟﾗﾒｰﾀが直接指定
				stk_f2.nFlag = FLOAT_F;
				if( stk_f2.pObj ) {stk_f2.pObj->nFlag=CONSTD_F;}
			}

			get_stkval(&stk_f2,&s1,pParam->pHandle);
			if(s1.nFlag == ANS_DOUBLE_F)
				x1 = s1.data.dv;
			else if(s1.nFlag == ANS_INT_F)
				x1 = (double)s1.data.lv;
			else {
				FreeMacroObj(&stk_f1);
				FreeMacroObj(&stk_f2);
				return -1;
			}
			y = atan2(x1,x);
			FreeMacroObj(&stk_f2);
		}

		break;
	case 64:		/* CEIL */
		y = ceil(x);
		break;
	case 65:		/* COS */
		y = cos(x);
		break;
	case 82:		/* DEG2RAD */
		y = x*(double) 3.14159265359/(double)180.0;
		break;
	case 96:		/* EXP */
		y = exp(x);
		break;
	case 112:		/* FLOOR */
		y = floor(x);
		break;
	case 210:		/* LOG */		// 2000.2.16 211->210
		if(x == 0.0) {
			FreeMacroObj(&stk_f1);
			return -1;
		}
		y = log(x);
		break;
	case 211:		/* LOG10 */		// 2000.2.16 212->211
		if(x == 0.0) {
			FreeMacroObj(&stk_f1);
			return -1;
		}

		y = log10(x);
		break;
	case 306:		/* RAD2DEG */
		y = x*(double)180.0/(double) 3.14159265359;
		break;
	case 329:		/* SQRT */
		if(x < 0.0) {
			FreeMacroObj(&stk_f1);
			return -1;
		}
		y = sqrt(x);
		break;
	case 348:		/* SIN */
		y = sin(x);
		break;
	case 369:		/* TAN */
		y = tan(x);
		break;
	}
	dv.nFlag = ANS_DOUBLE_F;
	dv.data.dv = y;
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	FreeMacroObj(&stk_f1);
	return 0;
}

/**
 * MEMCOPYマクロの処理です。 \n
 * @param int nCode \n
 *      	I:マクロの機能No(ID) \n
 * @param PMACRO_STACK stk \n
 * 			I/O:マクロスタック \n
 * @param int *stkp \n
 * 			I/O:スタックポインタ \n
 * @param PMACRO_PARAM \n
 * 			I:オブジェクトデータ \n
 *
 * @return int 0:エラー無し !0:エラー有り \n
 *              
 * @see ExecMain() \n
 *
 */
int ExecMEMCOPY(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	ADDRESS_NUM *pSrcNum  = NULL;				/* S:コピー元の$Wの番号 */
	ADDRESS_NUM *pDestNum = NULL;				/* D:コピー先の$Wの番号 */
	int nSize = 0;								/* L:コピーするワード数 */

	MACRO_STACK sv,dv,s1;						/* sv:引数Sについて dv:引数Dについて s1:引数Lについて */
	void *sp = NULL;							/* データ格納 */
	long lMax=0;								/* $W・$SWの上限（$W－デバイスライブラリ以外：32767 デバイスライブラリ:65535）*/
	
	/* WORK用の変数 */
	int i;
	BYTE *pData = NULL;
	POMRON_DEVICE pOmronDev = NULL;
	ADDRESS_NUM *pNumWk = NULL;
	ADDRESS_NUM aNumWk;
#ifdef SH_4
	ADDRESS_NUM aSrcNumWk_SH4;
	ADDRESS_NUM aDestNumWk_SH4;
#endif

	/* 分割処理用の変数 */
	int GET_SIZE,SET_SIZE;
	short *pMemData;
	short nLoop;
	int nWk1;
#ifdef _LINUX
	int nWk2;
#endif
	short nGetSize,nSetSize;
	int nOffset;

	/* コピーするワード数を取得 */
	get_stkval(&stk[--(*stkp)],&s1,pParam->pHandle);
	if(s1.nFlag != ANS_INT_F){
		return -1;
	}
	nSize = s1.data.lv;
	
	/* コピー先の$Wの番号を取得 */
	get_stkval(&stk[--(*stkp)],&dv,pParam->pHandle);
	pData = (BYTE*)dv.pObj;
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
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	pData = (BYTE*)sv.pObj;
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

	/* 引数チェック開始 */
	
	/* 引数nが0以下であるかチェック*/
	if(nSize <= 0){
		return -1;
	}
	/* 引数nが$SW指定されていないかチェック */
	if(s1.pObj->nFlag == WORD_F){
		pData = (BYTE*)s1.pObj;
		pData += sizeof(MACRO_OBJ);
#ifdef SH_4
		cpy_ADDRESS_NUM( &aNumWk, (void *)pData );
		pNumWk = (ADDRESS_NUM*)&aNumWk;
#else /*SH_4*/
		pNumWk = (ADDRESS_NUM*)pData;
#endif /*SH_4*/

#ifdef CPU_BIGEND
		IPSSChgEndianAdr( pNumWk );
#endif /* CPU_BIGEND */

		pOmronDev = (POMRON_DEVICE)&(pNumWk->data.localdevDev);
#ifdef _LINUX
		if(pOmronDev->nDev == DEV_SW){
#else
		if(pOmronDev->nDev == $SW){
#endif
			return -1;
		}
	}	
	/* 引数Sに$SWが指定されていないか */
	pOmronDev = (POMRON_DEVICE)&(pSrcNum->data.localdevDev);
#ifdef _LINUX
	if(pOmronDev->nDev == DEV_SW){
#else
	if(pOmronDev->nDev == $SW){
#endif
		return -1;
	}
	/* 引数Dに$SWが指定されていないか */
	pOmronDev = (POMRON_DEVICE)&(pDestNum->data.localdevDev);
#ifdef _LINUX
	if(pOmronDev->nDev == DEV_SW){
#else
	if(pOmronDev->nDev == $SW){
#endif
		return -1;
	}

	/* ロングワードアドレス指定の場合、ワードアドレス指定に変換する */
	if(pSrcNum->nType == 13){	/* TYPE_LOCALL */
		pSrcNum->nType = 12;	/* TYPE_LOCAL */
	}
	if(pDestNum->nType == 13){	/* TYPE_LOCALL */
		pDestNum->nType = 12;	/* TYPE_LOCAL */
	}

	/* アクセスエラーのチェック（テストランのみ） */
#ifndef _LINUX
	pOmronDev = (POMRON_DEVICE)&(pSrcNum->data.localdevDev);
	lMax = (pOmronDev->lAddress <= 32767) ? 32768:65536;
	if((pOmronDev->lAddress + nSize) > lMax){
		return -1;
	}
	pOmronDev = (POMRON_DEVICE)&(pDestNum->data.localdevDev);
	lMax = (pOmronDev->lAddress <= 32767) ? 32768:65536;
	if((pOmronDev->lAddress + nSize) > lMax){
		return -1;
	}
#endif

	/* 引数チェック終了 */

	sp = (void *)malloc(nSize*sizeof(WORD));
	if(sp==NULL){
		return -1;
	}

	/* コピー元の$Wの番号から コピーするワード数分データを取得										*/
	/* IPSSGetMemData()では一度に256チャネル分しか取得できないので、256チャネルずつ分割して取得する */
	pMemData = (short*)sp;
	memcpy(&aNumWk,pSrcNum,sizeof(ADDRESS_NUM));
	pOmronDev = (POMRON_DEVICE)&(aNumWk.data.localdevDev);
#ifdef _LINUX
	GET_SIZE = ((pOmronDev->lAddress)%256 == 0) ? 255 : 256;
#else
	GET_SIZE = ((pOmronDev->lAddress)%2000 == 0) ? 1999 : 2000;
#endif
	nLoop = nSize/GET_SIZE+1;
	nWk1 = nSize;
	nOffset = 0;
	
	for(i=0;(i<nLoop) && (nWk1>0);i++){
		nGetSize = (nWk1 < GET_SIZE) ? nWk1 : GET_SIZE;
#ifdef _LINUX
		/* MAX(32767あるいは65535)付近の対応 */
		if((pOmronDev->nDev == DEV_W) && ((pOmronDev->lAddress < 32768) && (pOmronDev->lAddress + nGetSize > 32768)) || ((pOmronDev->lAddress >= 32768) && (pOmronDev->lAddress + nGetSize > 65536))){
 			nWk2 = (pOmronDev->lAddress < 32768) ? (32768 - pOmronDev->lAddress) : (65536 - pOmronDev->lAddress);
 			if(IPSSGetMemData(pParam->pHandle,&aNumWk,&pMemData[nOffset],nWk2,0, INVALID_CHECK_PTMEM, false) < 0){
	 			free(sp);
 				sp=NULL;
 				return -1;
			}
 		}
#endif
		if(IPSSGetMemData(pParam->pHandle,&aNumWk,&pMemData[nOffset],nGetSize,0, INVALID_CHECK_PTMEM, false) < 0){
			free(sp);
			sp =NULL;
			return -1;
		}
//		aNumWk.data.localdevDev.lAddress += GET_SIZE;		// [NSV3 Porting]: TBD
		nOffset += GET_SIZE;
		nWk1 -= GET_SIZE;
	}
 
	/* コピー元から取得したデータを、コピー先の$Wの番号から コピーするワード数分セットする */
	/* IPSSsetMemData()では一度に256チャネル分しかセットできないので、256チャネルずつ分割してセットする */
	pMemData = (short*)sp;
	memcpy(&aNumWk,pDestNum,sizeof(ADDRESS_NUM));
	pOmronDev = (POMRON_DEVICE)&(aNumWk.data.localdevDev);
#ifdef _LINUX
	SET_SIZE = ((pOmronDev->lAddress)%256 == 0) ? 255 : 256;
#else
	SET_SIZE = ((pOmronDev->lAddress)%2000 == 0) ? 1999 : 2000;
#endif
	nLoop = nSize/SET_SIZE+1;
	nWk1 = nSize;
	nOffset = 0;

	for(i=0;(i<nLoop) && (nWk1>0);i++){
		nSetSize = (nWk1 < SET_SIZE) ? nWk1 : SET_SIZE;
#ifdef _LINUX
		/* MAX(32767あるいは65535)付近の対応 */
		if((pOmronDev->nDev == DEV_W) && ((pOmronDev->lAddress < 32768) && (pOmronDev->lAddress + nSetSize > 32768)) || ((pOmronDev->lAddress >= 32768) && (pOmronDev->lAddress + nSetSize > 65536))){
 			nWk2 = (pOmronDev->lAddress < 32768) ? (32768 - pOmronDev->lAddress) : (65536 - pOmronDev->lAddress);
 			if(IPSSSetMemData(pParam->pHandle,&aNumWk,&pMemData[nOffset],nWk2,0, INVALID_CHECK_PTMEM, false) < 0){
	 			free(sp);
 				sp = NULL;
 				return -1;
			}
 		}
#endif
		if(IPSSSetMemData(pParam->pHandle,&aNumWk,&pMemData[nOffset],nSetSize,0, INVALID_CHECK_PTMEM, false) < 0){
			free(sp);
			sp = NULL;
			return -1;
		}

//		aNumWk.data.localdevDev.lAddress += SET_SIZE;		// [NSV3 Porting]: TBD
		nOffset += SET_SIZE;
		nWk1 -= SET_SIZE;
	}

	free(sp);
	sp = NULL;

	return 0;
}
