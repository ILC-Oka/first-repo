/*	@(h) ExecProgB.cpp

    @(s) 
		Operand 実行 ﾌﾟﾛｸﾞﾗﾑ(B??)
*/
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


int ExecBCD(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;
	long val0,val1,n[8];
	int i;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F)
		return -1;
	val0 = sv.data.lv;
	if(val0>=0 && val0<100000000L){
		for(i=0;i<8;i++){
			n[i]=val0%10;
			val0/=10;
		}
		val1 = 0;
		for(i=0;i<8;i++){
			val1 *= 0x10;
			val1 += n[7-i];
		}
		dv.nFlag = ANS_INT_F;
		dv.data.lv = val1;
		memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	} else {
		IPSSMacroError(pParam->pHandle,MACRO_RUN_ERR_BCD,pParam->nEventNo);
		return -2;
	}
	return 0;
}
int ExecBIN(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;
	unsigned long val0,val1,n[8];
	int i;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F)
		return -1;
	val0 = (unsigned long)sv.data.lv;
	if((val0&0xffff0000L)==0xffff0000L)
		val0 &= 0xffff;
	for(i=0;i<8;i++){
		n[i]=val0%16;
		if(n[i]>=10){
			IPSSMacroError(pParam->pHandle,MACRO_RUN_ERR_BCD,pParam->nEventNo);
			return -2;
		}
		val0/=16;
	}
	val1 = 0;
	for(i=0;i<8;i++){
		val1 *= 10;
		val1 += n[7-i];
	}
	dv.nFlag = ANS_INT_F;
	dv.data.lv = val1;
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
int ExecBITCPY(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,s1,d;
	int size;
	char *cp;
	ADDRESS_NUM *aNum;
	BYTE *pData;

#ifdef SH_4
	ADDRESS_NUM aNumWk_SH4;
#endif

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
	if(s1.nFlag != BIT_F){
		return -1;
	}
	memmove(&d,&stk[--(*stkp)],sizeof(MACRO_STACK));
	if(d.nFlag != BIT_F){
		return -1;
	}
	cp = (char *)malloc(size*2);	// local device の時はword単位になるのでword分確保
	if(cp==NULL) return -1;
	pData = (BYTE*)s1.pObj;
	pData += sizeof(MACRO_OBJ);		// data head	

#ifdef SH_4
	cpy_ADDRESS_NUM( &aNumWk_SH4, ( void* )pData );
	aNum = ( ADDRESS_NUM* )&aNumWk_SH4;
#else /*SH_4*/
	aNum = ( ADDRESS_NUM* )pData;
#endif /*SH_4*/

#ifdef _LINUX
	IPSSChgEndianAdr( aNum );
#endif /* _LINUX */
	if(IPSSGetMemData(pParam->pHandle,aNum,cp,size,0, INVALID_CHECK_PTMEM, false) < 0){
		free(cp);
		return -1;
	}
	pData = (BYTE*)d.pObj;
	pData += sizeof(MACRO_OBJ);		// data head
	aNum = (ADDRESS_NUM*)pData;
#ifdef SH_4
	cpy_ADDRESS_NUM( &aNumWk_SH4, ( void* )pData );
	aNum = ( ADDRESS_NUM* )&aNumWk_SH4;
#else /*SH_4*/
	aNum = ( ADDRESS_NUM* )pData;
#endif /*SH_4*/

#ifdef _LINUX
	IPSSChgEndianAdr( aNum );
#endif /* _LINUX */
	if(IPSSSetMemData(pParam->pHandle,aNum,cp,size,0, INVALID_CHECK_PTMEM, false) < 0){
		free(cp);
		return -1;
	}
	free(cp);
	return 0;
}
/**
 * BitSetマクロ命令処理関数です。\n
 * PT-BITメモリ($B/$HB)の領域に0/1を指定ｻｲｽﾞ分ｾｯﾄします。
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
int ExecBITSET(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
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
	/// ＢｉｔＳｅｔ(D,c,n);
	/// n:ｾｯﾄするﾜｰﾄﾞ数取得
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag != ANS_INT_F){ return -1; }
	nSize = sv.data.lv;
	if(nSize < 0){
		IPSSMacroError(pParam->pHandle,MACRO_RUN_ERR_ARG,pParam->nEventNo);
		return -2;
	}
	if(nSize == 0) { return 0; }

	/// c:ｾｯﾄする値取得
	get_stkval(&stk[--(*stkp)],&s1,pParam->pHandle);
	if(s1.nFlag != ANS_INT_F) { return -1; }

	/// D:ｾｯﾄするｱﾄﾞﾚｽ取得
	memmove(&d,&stk[--(*stkp)],sizeof(MACRO_STACK));
	if(d.nFlag != BIT_F) {return -1;}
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
	case DEV_SB:
		/// 先頭が63を越えているか,64の境界をまたぐ場合は、エラーにする
		if ( (pOmronDev->lAddress > 63) ||
			((pOmronDev->lAddress < 64) && (pOmronDev->lAddress + nSize > 64)) ) {
			nRet=-2;
		}
		break;
	case DEV_B:
		/// 先頭が65535を越えているか,32768の境界をまたぐ場合は、エラーにする
// 2006.02.28	[NSV660]APT05-057対応
		if ( (pOmronDev->lAddress > 65535) || 
			((pOmronDev->lAddress < 32768) && (pOmronDev->lAddress + nSize > 32768)) ) {
			nRet=-2;
		}
		break;
	case DEV_HB:
		/// 先頭が8191を越えているか,8182の境界をまたぐ場合は、エラーにする
		if ( (pOmronDev->lAddress > 8191) || 
			((pOmronDev->lAddress < 8192) && (pOmronDev->lAddress + nSize > 8192)) ) {
			nRet=-2;
		}
		break;
	case DEV_GB:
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
#else
	switch(pOmronDev->nDev){
	case $SB:
		/// 先頭が63を越えているか,64の境界をまたぐ場合は、エラーにする
		if ( (pOmronDev->lAddress > 63) ||
			((pOmronDev->lAddress < 64) && (pOmronDev->lAddress + nSize > 64)) ) {
			nRet=-2;
		}
		break;
	case $B:
		/// 先頭が32767を越えているか,32768の境界をまたぐ場合は、エラーにする
// 2006.02.28	[NSV660]APT05-057対応
		if ( (pOmronDev->lAddress > 65535) || 
			((pOmronDev->lAddress < 32768) && (pOmronDev->lAddress + nSize > 32768)) ) {
			nRet=-2;
		}
		break;
	case $HB:
		/// 先頭が8191を越えているか,8182の境界をまたぐ場合は、エラーにする
		if ( (pOmronDev->lAddress > 8191) || 
			((pOmronDev->lAddress < 8192) && (pOmronDev->lAddress + nSize > 8192)) ) {
			nRet=-2;
		}
		break;
	case $GB:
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
	/// 書込み用ﾜｰｸ領域作成しSET値ｾｯﾄ
	cp = (char *)malloc(nSize*sizeof(short));
	if(cp==NULL) {return -1;}
	sp = (short *)cp;
	for(i=0;i<nSize;i++) {
		*sp++ = (s1.data.lv)? 1:0;
	}

	/// local device の時はword単位になるのでword分確保
	/// PTﾒﾓﾘに値書込み
	memcpy(&aNumWk,pDstNum,sizeof(ADDRESS_NUM));
#ifdef _LINUX
	SET_SIZE = ((pOmronDev->lAddress)%256 == 0) ? 255 : 256;
#else
	SET_SIZE = ((pOmronDev->lAddress)%2000 == 0) ? 1999 : 2000;
#endif
	nLoop = nSize/SET_SIZE+1;
	nWk1 = nSize;
	sp = (short *)cp;
	for(i=0;(i<nLoop) && (nWk1>0);i++){
		nSetSize = (nWk1 < SET_SIZE) ? nWk1 : SET_SIZE;
		if(IPSSSetMemData(pParam->pHandle,&aNumWk,sp,nSetSize,0, INVALID_CHECK_PTMEM, false) < 0){
			free(cp);
			cp = NULL;
			return -1;
		}
//		aNumWk.data.localdevDev.lAddress += SET_SIZE;	// [NSV3 Porting]:
		nWk1 -= SET_SIZE;
		sp += SET_SIZE;
	}
	free(cp);
	cp = NULL;
	return 0;
}

/**
 * BYTESHIFTマクロの処理です。 \n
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
int ExecBYTESHIFT(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	ADDRESS_NUM *pNum  = NULL;					/* S:シフト元先頭の$Wの番号			*/
	int nSize = 0;								/* L:シフト対象とするワード数		*/
	short nShift;								/* D:シフトする方向(0:Left,1:Right)	*/

	MACRO_STACK s1,s2,s3;						/* s1:引数Sについて、s2:引数Lについて、s3:引数Dについて	*/
	void *sp = NULL;							/* データ格納 */
	long lMax=0;								/* $W・$SWの上限（$W－デバイスライブラリ以外：32767 デバイスライブラリ:65535）*/
	
	/* WORK用の変数 */
	int i;
	BYTE *pData = NULL;
	BYTE *pbsp;
	WORD *pwsp,wWk;
	POMRON_DEVICE pOmronDev = NULL;
	ADDRESS_NUM *pNumWk = NULL;
	ADDRESS_NUM aNumWk;
#ifdef SH_4
	ADDRESS_NUM aNumWk_SH4;
#endif

	/* 分割処理用の変数 */
	int GET_SIZE,SET_SIZE;
	short *pMemData;
	short nLoop;
	int nWk1;
#ifdef _LINUX
	int	nWk2;
#endif
	short nGetSize,nSetSize;
	int nOffset;

	/* シフトする方向を取得 */
	get_stkval(&stk[--(*stkp)],&s3,pParam->pHandle);
	if(s3.nFlag != ANS_INT_F){
		return -1;
	}
	nShift = (short)s3.data.lv;
	
	/* シフト対象とするワード数を取得 */
	get_stkval(&stk[--(*stkp)],&s2,pParam->pHandle);
	if(s2.nFlag != ANS_INT_F){
		return -1;
	}
	nSize = s2.data.lv;

	/* シフト元先頭の$Wの番号を取得 */
	get_stkval(&stk[--(*stkp)],&s1,pParam->pHandle);
	pData = (BYTE*)s1.pObj;
	pData += sizeof(MACRO_OBJ);

#ifdef SH_4
	cpy_ADDRESS_NUM( &aNumWk_SH4, (void *)pData );
	pNum = (ADDRESS_NUM*)&aNumWk_SH4;
#else /*SH_4*/
	pNum = (ADDRESS_NUM*)pData;
#endif /*SH_4*/

#ifdef CPU_BIGEND
	IPSSChgEndianAdr( pNum );
#endif /* CPU_BIGEND */

	/* 引数チェック開始 */
	
	/* 引数Dに0,1以外が指定されていないかチェック */
	if((nShift!=0)&&(nShift!=1)){
		return -1;
	}
	/* 引数Lが0以下であるかチェック*/
	if(nSize <= 0){
		return -1;
	}
	/* 引数Sに$SWが指定されていないか */
	pOmronDev = (POMRON_DEVICE)&(pNum->data.localdevDev);
#ifdef _LINUX
	switch(pOmronDev->nDev){
	case DEV_W:
		/// 32767の境界をまたぐ場合は、エラーにする
		if ((pOmronDev->lAddress < 32768) && (pOmronDev->lAddress + nSize > 32768)) {
			return -1;
		}
		break;
	case DEV_HW:
		/// 8182の境界をまたぐ場合は、エラーにする
		if ((pOmronDev->lAddress < 8192) && (pOmronDev->lAddress + nSize > 8192)) {
			return -1;
		}
		break;
	case DEV_TR:	/* NSJ対応($TRの範囲チェックは行わない) */
		break;
	case DEV_GW:
		/// 65535の境界をまたぐ場合は、エラーにする
		if ((pOmronDev->lAddress < 65536) && (pOmronDev->lAddress + nSize > 65536)) {
			return -1;
		}
		break;
	default:
		return -1;
	}
#else
	switch(pOmronDev->nDev){
	case $W:
		if ((pOmronDev->lAddress < 32768) && (pOmronDev->lAddress + nSize > 32768)) {
			return -1;
		}
		break;
	case $HW:
		/// 8182の境界をまたぐ場合は、エラーにする
		if ((pOmronDev->lAddress < 8192) && (pOmronDev->lAddress + nSize > 8192)) {
			return -1;
		}
		break;
	case $TR:	/* NSJ対応($TRの範囲チェックは行わない) */
		break;
	case $GW:
		if ((pOmronDev->lAddress < 65536) && (pOmronDev->lAddress + nSize > 65536)) {
			return -1;
		}
		break;
	default:
		return -1;
	}
#endif

	/* ロングワードアドレス指定の場合、ワードアドレス指定に変換する */
	if(pNum->nType == 13){	/* TYPE_LOCALL */
		pNum->nType = 12;	/* TYPE_LOCAL */
	}

	/* アクセスエラーのチェック（テストランのみ） */
#ifndef _LINUX
	pOmronDev = (POMRON_DEVICE)&(pNum->data.localdevDev);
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

	/* シフト元先頭の$sWの番号から シフト対象をするワード数分データを取得							*/
	/* IPSSGetMemData()では一度に256チャネル分しか取得できないので、256チャネルずつ分割して取得する */
	pMemData = (short*)sp;
	memcpy(&aNumWk,pNum,sizeof(ADDRESS_NUM));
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
//		aNumWk.data.localdevDev.lAddress += GET_SIZE;		//[NSV3 Porting]
		nOffset += GET_SIZE;
		nWk1 -= GET_SIZE;
	}

#ifndef CPU_BIGEND
	/* スワップ処理 */
	pwsp = (WORD*)sp;
	for(i=0;i<nSize;i++){
		wWk = *pwsp;
		wWk = ((wWk&0x00FF)<<8)|((wWk&0xFF00)>>8);
		*pwsp++ = wWk;
	}
#endif
 
	/* シフト処理 */
	pbsp = (BYTE*)sp;
	if(nShift==0){	/* 左シフト */
		for(i=0;i<nSize*sizeof(WORD)-1;i++){
			pbsp[i] = pbsp[i+1];
		}
		pbsp[i]=0;
	}else{		/* 右シフト */
		for(i=nSize*sizeof(WORD)-1;i>0;i--){
			pbsp[i] = pbsp[i-1];
		}
		pbsp[i]=0;
	}

#ifndef CPU_BIGEND
	/* スワップ処理 */
	pwsp = (WORD*)sp;
	for(i=0;i<nSize;i++){
		wWk = *pwsp;
		wWk = ((wWk&0x00FF)<<8)|((wWk&0xFF00)>>8);
		*pwsp++ = wWk;
	}
#endif

	/* シフトしたデータを、シフト元先頭の$Wの番号から シフト対象とするワード数分セットする				*/
	/* IPSSsetMemData()では一度に256チャネル分しかセットできないので、256チャネルずつ分割してセットする */
	pMemData = (short*)sp;
	memcpy(&aNumWk,pNum,sizeof(ADDRESS_NUM));
	pOmronDev = (POMRON_DEVICE)&(aNumWk.data.localdevDev);
	SET_SIZE = ((pOmronDev->lAddress)%256 == 0) ? 255 : 256;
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

//		aNumWk.data.localdevDev.lAddress += SET_SIZE;		// [NSV3 Porting]
		nOffset += SET_SIZE;
		nWk1 -= SET_SIZE;
	}

	free(sp);
	sp = NULL;

	return 0;
}
