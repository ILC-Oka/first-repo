/*	@(h) ExecProgH.cpp

    @(s) 
		Operand 実行 ﾌﾟﾛｸﾞﾗﾑ(H??)
*/
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


/*
	HTOI,HTOIW
*/
int ExecHTOI(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK dv;
	char str[MAX_STRING_CHAR+1];
	short sum;
	int i;
	char c;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	if(nCode == 144){	/* HTOI */
		if(get_stkstr(&stk[--(*stkp)],str,MAX_STRING_CHAR,STRING_TYPE_M,pParam->pHandle) < 0)
			return -1;
	} else {			/* HTOIW */
		if(get_stkstr(&stk[--(*stkp)],str,MAX_STRING_CHAR,STRING_TYPE_U2M,pParam->pHandle) < 0)
			return -1;
	}
	dv.nFlag = ANS_INT_F;
	sum = 0;
	for(i=0;i<(int)strlen(str);i++){
		c = str[i];
		if(c>='0' && c<='9')
			sum = sum*0x10+(short)(c-'0');
		else if(c>='A' && c<='F')
			sum = sum*0x10+(short)(c-'A'+0xa);
		else if(c>='a' && c<='f')
			sum = sum*0x10+(short)(c-'a'+0xa);
		else
			break;
	}
	dv.data.lv = sum;
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
/*
	HTOL,HTOLW
*/
int ExecHTOL(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK dv;
	char str[MAX_STRING_CHAR+1];
	long sum;
	int i;
	char c;

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	if(nCode == 145){	/* HTOL */
		if(get_stkstr(&stk[--(*stkp)],str,MAX_STRING_CHAR,STRING_TYPE_M,pParam->pHandle) < 0)
			return -1;
	} else {			/* HTOLW */
		if(get_stkstr(&stk[--(*stkp)],str,MAX_STRING_CHAR,STRING_TYPE_U2M,pParam->pHandle) < 0)
			return -1;
	}
	dv.nFlag = ANS_INT_F;
	sum = 0;
	for(i=0;i<(int)strlen(str);i++){
		c = str[i];
		if(c>='0' && c<='9')
			sum = sum*0x10+(long)(c-'0');
		else if(c>='A' && c<='F')
			sum = sum*0x10+(long)(c-'A'+0xa);
		else if(c>='a' && c<='f')
			sum = sum*0x10+(long)(c-'a'+0xa);
		else
			break;
	}
	dv.data.lv = sum;
	memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	return 0;
}
int ExecHARDCOPY(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	_TCHAR str[MAX_STRING_CHAR+1];

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

#ifdef _UNICODE
	if(get_stkstr(&stk[--(*stkp)],str,MAX_STRING_CHAR,STRING_TYPE_U,pParam->pHandle) < 0)
		return -1;
#else
	if(get_stkstr(&stk[--(*stkp)],str,MAX_STRING_CHAR,STRING_TYPE_U2M,pParam->pHandle) < 0)
		return -1;
#endif
#ifndef _LINUX
	IPSSHardCopy(pParam->pHandle,str,NULL);
#endif /* _LINUX */
	return 0;
}

/**
 * HEXマクロの処理です。 \n
 * 16進数を'0'～'9','A'～'F'のアスキーコードを変換してPTメモリに格納
 * @param int nCode \n
 *      	I:マクロの機能No(ID) \n
 * @param PMACRO_STACK stk \n
 * 			I/O:マクロスタック \n
 * @param int *stkp \n
 * 			I/O:スタックポインタ \n
 * @param PMACRO_PARAM \n
 * 			I:オブジェクトデータ \n
 *
 * @return int 0:正常 \n
 *              
 * @see ExecMain() \n
 * @note NSV6.02より実装
 */
int ExecHEX(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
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
	nSize = ( nSize % 2 ) ? nSize + 1 : nSize;
	if( nSize <= 0 || nSize > MAX_RWCMEM_SIZE ){		// 256点数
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
	pDestData = ( WORD* )calloc( nSize / 2, sizeof( WORD ) );
	if( !pSrcData || !pDestData ){
		nRet = -1;
		goto EXIT;
	}
	
	///変換元ﾃﾞｰﾀ取得
	if( IPSSGetMemData( pParam->pHandle, pSrc, ( void* )pSrcData, nSize, 0, INVALID_CHECK_PTMEM, false ) < 0 ){
		nRet = -1;
		goto EXIT;
	}

	///'0'～'9','A'～'F'のｱｽｷｰｺｰﾄﾞを16進数に変換
	pdw = ( DWORD* )pSrcData;
	for( i = 0; i < nSize / 2; i++ ){
		wHiWord = HIWORD( pdw[i] );
		wLowWord = LOWORD( pdw[i] );

		bData[0] = HIBYTE( wHiWord );
		bData[1] = LOBYTE( wHiWord );
		bData[2] = HIBYTE( wLowWord );
		bData[3] = LOBYTE( wLowWord );

		for( j = 0;j < 4; j++ ){
			if( 0x30 <= bData[j] && bData[j] <= 0x39 ){
				bData[j] -= 0x30;			
			}else if( 0x41 <= bData[j] && bData[j] <= 0x46 ){
				bData[j] -= 0x41;
				bData[j] += 0x0A;
			}else{
				nRet = -1;
				goto EXIT;
			}
		}
#ifdef CPU_BIGEND
		pDestData[i] = MAKEWORD( ( bData[2] << 4 | bData[3] ), ( bData[0] << 4 | bData[1] ) );
#else /* CPU_BIGEND */
		pDestData[i] = MAKEWORD( ( bData[0] << 4 | bData[1] ), ( bData[2] << 4 | bData[3] ) );
#endif /* CPU_BIGEND */
	}

	///変換後ﾃﾞｰﾀ設定
	if( IPSSSetMemData( pParam->pHandle, pDest, ( void* )pDestData, nSize / 2, 0, INVALID_CHECK_PTMEM, false ) < 0 ){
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

}
