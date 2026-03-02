// ============================================================================
// @(h) WordLamp.cpp
/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート
*/

/* XXX */

#include "IPSSCommonInclude.h"
#include "_WordLamp.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


void cpy_PANEL_LAMP_WORD_END( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_LAMP_WORD_END pOS9 = (PPANEL_LAMP_WORD_END)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->cColor[0], (void *)&pOrg[2], 10 );
	cpy_ADDRESS_NUM( &pOS9->addressDisp, (void *)&pOrg[12] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlDisp, (void *)&pOrg[24] );
	memcpy( (void *)&pOS9->pCaption, (void *)&pOrg[36], 4 );
	memcpy( (void *)&pOS9->szLibName[0], (void *)&pOrg[40], 52 );
	memcpy( (void *)&pOS9->dwUserDataSize, (void *)&pOrg[92], 4 );
	memcpy( (void *)&pOS9->pvUserData, (void *)&pOrg[96], 4 );
	for( short i=0 ; i<10 ; i++ ){
		cpy_ADDRESS_NUM( &pOS9->addressColor[i], (void *)&pOrg[100+(i*12)] );
	}
	cpy_ADDRESS_NUM( &pOS9->addressFlicker, (void *)&pOrg[220] );
	cpy_ADDRESS_NUM( &pOS9->addressLabelCol, (void *)&pOrg[232] );
	memcpy( (void *)&pOS9->szComment[0], (void *)&pOrg[244], 66 );
	memcpy( (void *)&pOS9->wFlickerIndex, (void *)&pOrg[310], 2 );
	memcpy( (void *)&pOS9->bEdgeColor, (void *)&pOrg[312], 1 );
	memcpy( (void *)&pOS9->bOutlineCol[0], (void *)&pOrg[313], 2 );
	memcpy( (void *)&pOS9->bDmy1, (void *)&pOrg[315], 1 );
	memcpy( (void *)&pOS9->nBitFld2, (void *)&pOrg[316], 2 );
	memcpy( (void *)&pOS9->nBitFld3, (void *)&pOrg[318], 2 );
	memcpy( (void *)&pOS9->nBitFld4, (void *)&pOrg[320], 2 );
	for(short i=0;i<1;i++){
		for(short j=0;j<2;j++ ){
			cpy_IPSS_MACRO( &pOS9->dMacro[i][j], (void *)&pOrg[322+(i*16)+(j*8)] );
		}
	}
	memcpy( (void *)&pOS9->wFileCount, (void *)&pOrg[338], 2 );
} /* PANEL_LAMP_WORD_END ( Size = 344 ) */

/**
 * ワードランプ部品拡張情報構造体のコピー処理 
 * @param	void*	pTo \n
 *				O : コピー先 \n
 * @param	void*	pFrom \n
 *				I : コピー元 \n
 * @return	NONE \n
 * @todo1.	2007.01.16 [NSV700] 新規作成 \n
 */
void cpy_PANEL_LAMP_WORD_OPTION_END( void *pTo, void *pFrom )
{
	PPANEL_LAMP_WORD_OPTION_END pOS9 = (PPANEL_LAMP_WORD_OPTION_END)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->wStructSize, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->nBitFld, (void *)&pOrg[2], 2 );
	memcpy( (void *)&pOS9->wTxtIndex, (void *)&pOrg[4], 2 );
	cpy_ADDRESS_NUM( &pOS9->addrTxtChange, (void *)&pOrg[6] );
}

/*********************************************************************/
/* ＯＳ－９用構造体に合わせて取出し */
short get_PANEL_LAMP_WORD( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_LAMP_WORD);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_LAMP_WORD,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_LAMP_WORD_END( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

/**
 * ワードランプ部品拡張情報構造体の読出処理 
 * @param	void*	pTo \n
 *				O : 読み込み先 \n
 * @param	FILE*	fp \n
 *				I : ファイルポインタ \n
 * @return	short \n
 *				1 : 正常終了 \n
 *				-1: メモリ不足 \n
 *				-2: 読出失敗 \n
 * @todo1.	2007.01.16 [NSV700] 新規作成 \n
 */
short get_PANEL_LAMP_WORD_OPTION( void* pTo, FILE* fp )
{
	char *pOrg = NULL;
	WORD wBuf = 0;
	WORD wStructSize = 0;

	if( IPSSfread( &wBuf, sizeof( WORD ), 1, fp ) != 1 ){
		return -2;
	}	
	wStructSize = wBuf;
	IPSSChgEndian16( ( short* )&wStructSize );

	pOrg = ( char* )calloc( 1, wStructSize );
	if( pOrg == NULL ){
		return -1;
	}

	memcpy( pOrg, &wBuf, sizeof( WORD ) );
	if( IPSSfread( &pOrg[sizeof( WORD )], wStructSize - sizeof( WORD ), 1, fp ) != 1 ){
		free( pOrg );
		return -2;
	}

	cpy_PANEL_LAMP_WORD_OPTION_END( ( void* )pTo, ( void* )pOrg );

	free( pOrg );
	pOrg = NULL;

	return 1;

}

/*********************************************************************/
/* エンディアン変換 */
void chg_PANEL_LAMP_WORD( void *pBuf )
{
	ASSERT(pBuf != NULL);

	short	i;
	short	j;
	PANEL_LAMP_WORD_END		BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_LAMP_WORD) );
	IPSSChgEndian16( &BufWk.nBitFld1 );
	IPSSChgEndianAdr( &BufWk.addressDisp );
	IPSSChgEndianAdr( &BufWk.addressCtrlDisp );
	IPSSChgEndian32( (long *)&BufWk.dwUserDataSize );
	for( i=0 ; i<LAMP_COLORS ; i++ ){
		IPSSChgEndianAdr( &BufWk.addressColor[i] );
	}
	IPSSChgEndianAdr( &BufWk.addressFlicker );
	IPSSChgEndianAdr( &BufWk.addressLabelCol );
	IPSSChgEndian16( (short *)&BufWk.wFlickerIndex );
	IPSSChgEndian16( &BufWk.nBitFld2 );
	IPSSChgEndian16( &BufWk.nBitFld3 );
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
	memcpy( pBuf, &BufWk, sizeof(PANEL_LAMP_WORD) );
}

/**
 * ワードランプ部品拡張情報構造体のエンディアン変換処理 
 * @param	void*	pBuf \n
 *				I/O : 変換対象 \n
 * @return	NONE \n
 * @todo1.	2007.01.16 [NSV700] 新規作成 \n
 */
void chg_PANEL_LAMP_WORD_OPTION( void *pBuf )
{
	PANEL_LAMP_WORD_OPTION_END	BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_LAMP_WORD_OPTION_END) );
	IPSSChgEndian16( ( short* )&BufWk.wStructSize );
	IPSSChgEndian16( &BufWk.nBitFld );
	IPSSChgEndian16( ( short* )&BufWk.wTxtIndex );	
	IPSSChgEndianAdr( &BufWk.addrTxtChange );	
	memcpy( pBuf, &BufWk, sizeof(PANEL_LAMP_WORD_OPTION_END) );
}
