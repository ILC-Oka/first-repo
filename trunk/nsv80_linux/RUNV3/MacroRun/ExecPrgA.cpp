/*	@(h) ExecProgA.cpp

    @(s) 
		Operand 実行 ﾌﾟﾛｸﾞﾗﾑ(A??)
*/
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/*
	ABS
*/
int ExecABS(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if(sv.nFlag == ANS_INT_F){
		dv.data.lv = (sv.data.lv < 0)? (-sv.data.lv):sv.data.lv;
	} else if(sv.nFlag == ANS_DOUBLE_F){
		dv.data.dv = (sv.data.dv < 0.0)? (-sv.data.dv):sv.data.dv;
	} else {
		return -1;	/* error */
	}
	dv.nFlag = sv.nFlag;
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
/*
	ASC
*/
int ExecASC(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
#ifdef INTAPANEL
	MACRO_STACK sv,sv1,dv;
	WCHAR cw[2];
	char cc[3];
	unsigned char ch;
	WORD *wp;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv1,pParam->pHandle);
	memmove(&sv,&stk[*stkp],sizeof(MACRO_STACK));
	if(sv.pObj->nFlag == WORD_F){
		if(sv1.nFlag == ANS_INT_F){
			memcpy(&ch,&sv1.data.lv,1);
			if(ch>=0x80 && ch <0xa0 || ch >= 0xe0){
				dv.data.lv = sv1.data.lv & 0xffff;
			} else {
				dv.data.lv = ch;
			}
		} else
			return -1;
	} else if(sv.pObj->nFlag == CONSTSTR_F){
		cw[0] = sv1.data.wcp[0];
		cw[1] = 0;
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, cw,-1, cc, sizeof(cc),NULL, NULL);
		ch = (unsigned char)cc[0];
		if(ch>=0x80 && ch <0xa0 || ch >= 0xe0){
			wp = (WORD*)cc;
			dv.data.lv = *wp;
		} else {
			dv.data.lv = ch;
		}
	} else {
		return -1;
	}
	dv.nFlag = ANS_INT_F;
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
#else /* INTAPANEL */

	MACRO_STACK sv,dv;
	BYTE *pData;
	ADDRESS_NUM *pSrc;
	ADDRESS_NUM *pDest;
#ifdef SH_4
	ADDRESS_NUM aNumSrcWk;
	ADDRESS_NUM aNumDestWk;
#endif /*SH_4*/
	int nSize;
	WORD* pSrcData = NULL;
	WORD* pDestData = NULL;
	BYTE bData[4];
	BYTE bHiByte,bLowByte;
	WORD wHiWord,wLowWord;
	DWORD* pdw = NULL;

	int nRet = 0;
	int i,j;

	///    フォーマット：ASC( Dest, Src, Size );
	///  ●マクロ命令のデータ構成項目
	///   構成項目		説明
	///	s1:MACRO_OBJ	Size		（数値定数／ＮＳ内部メモリ指定）
	///	   マクロデータ
	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	if( sv.nFlag != ANS_INT_F ){ return -1; }
	nSize = sv.data.lv;
	if( nSize <= 0 || nSize > MAX_RWCMEM_SIZE / 2 ){		// 256点数
		nRet = -1;
		goto EXIT;
	}
	///	s2:MACRO_OBJ	Src		（数値定数／ＮＳ内部メモリ指定）
	///	   マクロデータ
	memmove(&sv,&stk[--(*stkp)],sizeof(MACRO_STACK));
	if( sv.nFlag == BIT_F ){
		nRet = -1;
		goto EXIT;
	}
	pData = ( BYTE* )sv.pObj;
	pData += sizeof( MACRO_OBJ );		// data head
#ifdef SH_4
	cpy_ADDRESS_NUM( &aNumSrcWk, (void *)pData );
	pSrc = (ADDRESS_NUM*)&aNumSrcWk;
#else /*SH_4*/
	pSrc = (ADDRESS_NUM*)pData;
#endif /*SH_4*/

#ifdef CPU_BIGEND
	IPSSChgEndianAdr( pSrc );
#endif /* CPU_BIGEND */

	///	s3:MACRO_OBJ	Dest		（数値定数／ＮＳ内部メモリ指定）
	///	   マクロデータ
	memmove(&dv,&stk[--(*stkp)],sizeof(MACRO_STACK));
	if( dv.nFlag == BIT_F ){
		nRet = -1;
		goto EXIT;
	}
	pData = ( BYTE* )dv.pObj;
	pData += sizeof( MACRO_OBJ );		// data head
#ifdef SH_4
	cpy_ADDRESS_NUM( &aNumDestWk, (void *)pData );
	pDest = (ADDRESS_NUM*)&aNumDestWk;
#else /*SH_4*/
	pDest = (ADDRESS_NUM*)pData;
#endif /*SH_4*/

#ifdef CPU_BIGEND
	IPSSChgEndianAdr( pDest );
#endif /* CPU_BIGEND */

	///変換元ﾃﾞｰﾀ格納領域確保
	pSrcData = ( WORD* )calloc( nSize, sizeof( WORD ) );
	///変換後ﾃﾞｰﾀ格納領域確保
	pDestData = ( WORD* )calloc( nSize * 2, sizeof( WORD ) );
	if( !pSrcData || !pDestData ){
		nRet = -1;
		goto EXIT;
	}
	
	///変換元ﾃﾞｰﾀ取得
	if( IPSSGetMemData( pParam->pHandle, pSrc, ( void* )pSrcData, nSize, 0, INVALID_CHECK_PTMEM, false ) < 0 ){
		nRet = -1;
		goto EXIT;
	}

	///'0'～'9','A'～'F'のｱｽｷｰｺｰﾄﾞに変換
	pdw = ( DWORD* )pDestData;
	for( i = 0; i < nSize; i++ ){
		bHiByte = HIBYTE( pSrcData[i] );
		bLowByte = LOBYTE( pSrcData[i] );
		
		bData[0] = ( bHiByte & 0xF0 ) >> 4;
		bData[1] = bHiByte & 0x0F;
		bData[2] = ( bLowByte & 0xF0 ) >> 4;
		bData[3] = bLowByte & 0x0F;
		
		for( j = 0; j < 4; j++ ){
			if( bData[j] < 0x0A ){
				bData[j] = '0' + bData[j];
			}else{
				bData[j] = 'A' + ( bData[j] - 0x0A );
			}			
		}

		wHiWord = MAKEWORD( bData[1], bData[0] );
		wLowWord = MAKEWORD( bData[3], bData[2] );
#ifdef CPU_BIGEND
		pdw[i] = MAKELONG( wLowWord, wHiWord );
#else /* CPU_BIGEND */
		pdw[i] = MAKELONG( wHiWord, wLowWord );
#endif /* CPU_BIGEND */
	}

	///変換後ﾃﾞｰﾀ設定
	if( IPSSSetMemData( pParam->pHandle, pDest, ( void* )pDestData, nSize * 2, 0, INVALID_CHECK_PTMEM, false ) < 0 ){
		nRet = -1;
		goto EXIT;
	}

EXIT:
	if( pSrcData ){
		free( pSrcData );
		pSrcData = NULL;
	}
	if( pDestData ){
		free( pDestData );
		pDestData = NULL;
	}

	return nRet;

#endif /* INTAPANEL */

}
/*
	ASCW
*/
int ExecASCW(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,sv1,dv;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv1,pParam->pHandle);
	memmove(&sv,&stk[*stkp],sizeof(MACRO_STACK));
	if(sv.pObj->nFlag == WORD_F){
		if(sv1.nFlag == ANS_INT_F)
			dv.data.lv = sv1.data.lv;
		else
			return -1;
	} else if(sv.pObj->nFlag == CONSTSTR_F){
		dv.data.lv = sv1.data.wcp[0];
	} else {
		return -1;
	}
	dv.nFlag = ANS_INT_F;
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
/*
	ATOI,ATOIW
*/
int ExecATOI(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK dv;
	char str[MAX_STRING_CHAR+1];

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	if(nCode == 35){	/* ATOI */
		if(get_stkstr(&stk[--(*stkp)],str,MAX_STRING_CHAR,STRING_TYPE_M,pParam->pHandle) < 0)
			return -1;
	} else {			/* ATOIW */
		if(get_stkstr(&stk[--(*stkp)],str,MAX_STRING_CHAR,STRING_TYPE_U2M,pParam->pHandle) < 0)
			return -1;
	}
	dv.nFlag = ANS_INT_F;
	dv.data.lv = atoi(str) & 0xffff;
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
/*
	ATOL,ATOLW
*/
int ExecATOL(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK dv;
	char str[MAX_STRING_CHAR+1];

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	if(nCode == 36){	/* ATOL */
		if(get_stkstr(&stk[--(*stkp)],str,MAX_STRING_CHAR,STRING_TYPE_M,pParam->pHandle) < 0)
			return -1;
	} else {			/* ATOLW */
		if(get_stkstr(&stk[--(*stkp)],str,MAX_STRING_CHAR,STRING_TYPE_U2M,pParam->pHandle) < 0)
			return -1;
	}
	dv.nFlag = ANS_INT_F;
	dv.data.lv = atol(str);
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
/*
	AVERAGE
*/
int ExecAVERAGE(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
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
#ifdef _LINUX
	IPSSChgEndianAdr( aNum );
#endif /* _LINUX */
	if(dv.nFlag == WORD_F){
		short nVal;
		long sum = 0;
		for(i=0;i<size;i++){
			if(IPSSGetMemData(pParam->pHandle,aNum,&nVal,1,i, INVALID_CHECK_PTMEM, false) < 0)
				return -1;
			sum += (long)nVal;
		}
		dv.data.dv = (double)sum/(double)size;
	} else if(dv.nFlag == LONG_F){
		long lVal;
		long sum = 0;
		for(i=0;i<size;i++){
			if(IPSSGetMemData(pParam->pHandle,aNum,&lVal,1,i*2, INVALID_CHECK_PTMEM, false) < 0)
				return -1;
			sum += lVal;
		}
		dv.data.dv = (double)sum/(double)size;
	} else if(dv.nFlag == FLOAT_F){
		double dVal;
		double sum = 0;
		for(i=0;i<size;i++){
			if(IPSSGetMemData(pParam->pHandle,aNum,&dVal,1,i*4, INVALID_CHECK_PTMEM, false) < 0)
				return -1;
			sum += dVal;
		}
		dv.data.dv = sum/(double)size;
	} else {
		return -1;
	}
	dv.nFlag = ANS_DOUBLE_F;
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
/*
	ATOF,ATOFW
*/
int ExecATOF(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK dv;
	char str[MAX_STRING_CHAR+1];

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	if(nCode == 44){	/* ATOF */
		if(get_stkstr(&stk[--(*stkp)],str,MAX_STRING_CHAR,STRING_TYPE_M,pParam->pHandle) < 0)
			return -1;
	} else {			/* ATOFW */
		if(get_stkstr(&stk[--(*stkp)],str,MAX_STRING_CHAR,STRING_TYPE_U2M,pParam->pHandle) < 0)
			return -1;
	}
	dv.nFlag = ANS_DOUBLE_F;
	dv.data.dv = atof(str);
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
