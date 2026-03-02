// ============================================================================
// @(h) BitLamp.cpp
/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート
*/
#include "IPSSCommonInclude.h"
#include "_BitLamp.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

void cpy_PANEL_LAMP_BIT_END( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_LAMP_BIT_END pOS9 = (PPANEL_LAMP_BIT_END)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->cColor[0], (void *)&pOrg[2], 2 );
	cpy_ADDRESS_NUM( &pOS9->addressDisp, (void *)&pOrg[4] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlDisp, (void *)&pOrg[16] );
	memcpy( (void *)&pOS9->pCaption, (void *)&pOrg[28], 4 );
	memcpy( (void *)&pOS9->szLibName[0], (void *)&pOrg[32], 52 );
	memcpy( (void *)&pOS9->dwUserDataSize, (void *)&pOrg[84], 4 );
	memcpy( (void *)&pOS9->pvUserData, (void *)&pOrg[88], 4 );
	cpy_ADDRESS_NUM( &pOS9->addressColorOn, (void *)&pOrg[92] );
	cpy_ADDRESS_NUM( &pOS9->addressColorOff, (void *)&pOrg[104] );
	cpy_ADDRESS_NUM( &pOS9->addressFlicker, (void *)&pOrg[116] );
	cpy_ADDRESS_NUM( &pOS9->addressLabelCol, (void *)&pOrg[128] );
	memcpy( (void *)&pOS9->szComment[0], (void *)&pOrg[140], 66 );
	memcpy( (void *)&pOS9->wFlickerIndex, (void *)&pOrg[206], 2 );
	memcpy( (void *)&pOS9->bEdgeColor, (void *)&pOrg[208], 1 );
	memcpy( (void *)&pOS9->bOutlineCol[0], (void *)&pOrg[209], 2 );
	memcpy( (void *)&pOS9->bDmy1, (void *)&pOrg[211], 1 );
	memcpy( (void *)&pOS9->nBitFld2, (void *)&pOrg[212], 2 );
	for(short i=0;i<1;i++){
		for(short j=0;j<2;j++ ){
			cpy_IPSS_MACRO( &pOS9->dMacro[i][j], (void *)&pOrg[214+(i*16)+(j*8)] );
		}
	}
	memcpy( (void *)&pOS9->wFileCount, (void *)&pOrg[230], 2 );
//	memcpy( (void *)&pOS9->pImageFile, (void *)&pOrg[232], 4 );
} /* PANEL_LAMP_BIT_END ( Size = 236 ) */

/**
 * ビットランプ部品拡張情報構造体のコピー処理 
 * @param	void*	pTo \n
 *				O : コピー先 \n
 * @param	void*	pFrom \n
 *				I : コピー元 \n
 * @return	NONE \n
 * @todo1.	2007.01.16 [NSV700] 新規作成 \n
 */
void cpy_PANEL_LAMP_BIT_OPTION_END( void *pTo, void *pFrom )
{
	PPANEL_LAMP_BIT_OPTION_END pOS9 = (PPANEL_LAMP_BIT_OPTION_END)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->wStructSize, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[2], 2 );
	pOS9->pCaptionOn = NULL;
	memcpy( (void *)&pOS9->wTxtIndexOn, (void *)&pOrg[8], 2 );
	memcpy( (void *)&pOS9->wTxtIndexOff, (void *)&pOrg[10], 2 );
	cpy_ADDRESS_NUM( &pOS9->addrTxtChangeOff, (void *)&pOrg[12] );
	cpy_ADDRESS_NUM( &pOS9->addrTxtChangeOn, (void *)&pOrg[24] );
} /* PANEL_LAMP_BIT_OPTION_END ( Size = 36 ) */

/*********************************************************************/
/* ＳＨ－４用構造体に合わせて取出し */
short get_PANEL_LAMP_BIT( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_LAMP_BIT);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_LAMP_BIT,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_LAMP_BIT_END( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

/* [NSV6.1]拡張情報をＳＨ－４用構造体に合わせて取出し */
short get_PANEL_LAMP_BIT_OPTION( void *pTo, FILE *fp )
{
	short nSize;
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_LAMP_BIT_OPTION);
	if(pOrg == NULL) return( -1 );

	/* まず、拡張構造体のサイズを読み出す */
	if ( IPSSfread_sh(&nSize,2,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}
#ifdef CPU_BIGEND
	IPSSChgEndian16( &nSize );
#endif
	nSize -= 2;
	if ( IPSSfread_sh(&pOrg[2],nSize,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_LAMP_BIT_OPTION_END( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

/*********************************************************************/
/* エンディアン変換 */
void chg_PANEL_LAMP_BIT( void *pBuf )
{
	ASSERT(pBuf != NULL);

	short	i;
	short	j;
	PANEL_LAMP_BIT_END	BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_LAMP_BIT) );
	IPSSChgEndian16( &BufWk.nBitFld1 );
	IPSSChgEndianAdr( &BufWk.addressDisp );
	IPSSChgEndianAdr( &BufWk.addressCtrlDisp );
	IPSSChgEndian32( (long *)&BufWk.dwUserDataSize );
	IPSSChgEndianAdr( &BufWk.addressColorOn );
	IPSSChgEndianAdr( &BufWk.addressColorOff );
	IPSSChgEndianAdr( &BufWk.addressFlicker );
	IPSSChgEndianAdr( &BufWk.addressLabelCol );
	IPSSChgEndian16( (short *)&BufWk.wFlickerIndex );
	IPSSChgEndian16( &BufWk.nBitFld2 );
	for( i=0 ; i<BUTTON_LIBNAME_LENGTH ; i++ ){
		if( BufWk.szLibName[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szLibName[i] );
	}
	for( i=0 ; i<MAX_COMMENT ; i++ ){
		if ( BufWk.szComment[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szComment[i] );
	}
	for(i=0;i<1;i++){
		for(j=0;j<2;j++){
			IPSSChgEndian32((long *)&BufWk.dMacro[i][j].ulByteSize);
		}
	}
	IPSSChgEndian16( (short *)&BufWk.wFileCount );
	memcpy( pBuf, &BufWk, sizeof(PANEL_LAMP_BIT) );
}

/**
 * ビットランプ部品拡張情報構造体のエンディアン変換処理 
 * @param	void*	pBuf \n
 *				I/O : 変換対象 \n
 * @return	NONE \n
 * @todo1.	2007.01.16 [NSV700] 新規作成 \n
 */
void chg_PANEL_LAMP_BIT_OPTION( void *pBuf )
{
	PANEL_LAMP_BIT_OPTION_END	BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_LAMP_BIT_OPTION_END) );
	/* wStructSize : ｻｲｽﾞはｴﾝﾃﾞｨｱﾝ変換済み */
	IPSSChgEndian16( &BufWk.nBitFld1 );
	/* pCaptionOn  : ﾎﾟｲﾝﾀはｴﾝﾃﾞｨｱﾝ変換不要 */
	IPSSChgEndian16( ( short* )&BufWk.wTxtIndexOn );
	IPSSChgEndian16( ( short* )&BufWk.wTxtIndexOff );
	IPSSChgEndianAdr( &BufWk.addrTxtChangeOff );
	IPSSChgEndianAdr( &BufWk.addrTxtChangeOn );
	memcpy( pBuf, &BufWk, sizeof(PANEL_LAMP_BIT_OPTION_END) );
}

/*********************************************************************/
