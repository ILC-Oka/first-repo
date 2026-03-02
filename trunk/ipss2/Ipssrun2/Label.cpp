// ============================================================================
// @(h) Label.cpp
/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート
*/

/* XXX */

#include "IPSSCommonInclude.h"
#include "StructContents.h"
#include "LblStruct.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

void cpy_PANEL_LABEL2_END( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_LABEL2_END pOS9 = (PPANEL_LABEL2_END)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->nBitFld2, (void *)&pOrg[2], 2 );
	memcpy( (void *)&pOS9->pCaption, (void *)&pOrg[4], 4 );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlDisp, (void *)&pOrg[8] );
	memcpy( (void *)&pOS9->szLibName[0], (void *)&pOrg[20], 52 );
	memcpy( (void *)&pOS9->dwUserDataSize, (void *)&pOrg[72], 4 );
	memcpy( (void *)&pOS9->pvUserData, (void *)&pOrg[76], 4 );
	memcpy( (void *)&pOS9->szComment[0], (void *)&pOrg[80], 66 );
	cpy_ADDRESS_NUM( &pOS9->addressBkColor, (void *)&pOrg[146] );
	cpy_ADDRESS_NUM( &pOS9->addressFlicker, (void *)&pOrg[158] );
	cpy_ADDRESS_NUM( &pOS9->addressFrame, (void *)&pOrg[170] );
	cpy_ADDRESS_NUM( &pOS9->addressStrColor, (void *)&pOrg[182] );
	cpy_ADDRESS_NUM( &pOS9->addressLine, (void *)&pOrg[194] );
	memcpy( (void *)&pOS9->nBitFld3, (void *)&pOrg[206], 2 );
	memcpy( (void *)&pOS9->bUpperLeftColor, (void *)&pOrg[208], 1 );
	memcpy( (void *)&pOS9->bLowerRightColor, (void *)&pOrg[209], 1 );
	memcpy( (void *)&pOS9->bEdgeColor, (void *)&pOrg[210], 1 );
	memcpy( (void *)&pOS9->bDmy, (void *)&pOrg[211], 1 );
	memcpy( (void *)&pOS9->wFlickerIndex, (void *)&pOrg[212], 2 );
} /* PANEL_LABEL2_END ( Size = 214 ) */

/**
 * ラベル部品拡張情報構造体のコピー処理 
 * @param	void*	pTo \n
 *				O : コピー先 \n
 * @param	void*	pFrom \n
 *				I : コピー元 \n
 * @return	NONE \n
 * @todo1.	2007.01.16 [NSV700] 新規作成 \n
 */
void cpy_PANEL_LABEL2_OPTION_END( void* pTo, void* pFrom )
{
	PPANEL_LABEL2_OPTION_END	pOS9 = ( PPANEL_LABEL2_OPTION_END )pTo;
	char* pOrg = ( char* )pFrom;

	memcpy( (void *)&pOS9->wStructSize, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->nBitFld, (void *)&pOrg[2], 2 );
	memcpy( (void *)&pOS9->wTxtIndex, (void *)&pOrg[4], 2 );
	memcpy( (void *)&pOS9->wTxtState, (void *)&pOrg[6], 2 );
	memcpy( (void *)&pOS9->wRelationNum, (void *)&pOrg[8], 2 );
	memcpy( (void *)&pOS9->wBackColorNum, (void *)&pOrg[10], 2 );
	memcpy( (void *)&pOS9->wFontNum, (void *)&pOrg[12], 2 );
	memcpy( (void *)&pOS9->wPage, (void *)&pOrg[14], 2 );
	cpy_ADDRESS_NUM( &pOS9->addrTxtChange, (void *)&pOrg[16] );	
	cpy_ADDRESS_NUM( &pOS9->addrTxtState, (void *)&pOrg[28] );	
	// 以下はポインタです
}

/*********************************************************************/
/* ＳＨ－４用構造体に合わせて取出し */
short get_PANEL_LABEL2( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_LABEL2);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_LABEL2,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_LABEL2_END( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

/**
 * ラベル部品拡張情報構造体の読出処理 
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
short get_PANEL_LABEL2_OPTION( void* pTo, FILE* fp )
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

	cpy_PANEL_LABEL2_OPTION_END( ( void* )pTo, ( void* )pOrg );

	free( pOrg );
	pOrg = NULL;

	return 1;

}

/*********************************************************************/
/* エンディアン変換 */
void chg_PANEL_LABEL2( void *pBuf )
{
	ASSERT(pBuf != NULL);

	short	i;
	PANEL_LABEL2_END	BufWk;
	memcpy( &BufWk, pBuf, sizeof(BLDPARTSSTRUCT) );
	IPSSChgEndian16( &BufWk.nBitFld1 );
	IPSSChgEndian16( &BufWk.nBitFld2 );
	IPSSChgEndianAdr( &BufWk.addressCtrlDisp );
	IPSSChgEndian32( (long *)&BufWk.dwUserDataSize );
	IPSSChgEndianAdr( &BufWk.addressBkColor );
	IPSSChgEndianAdr( &BufWk.addressFlicker );
	IPSSChgEndianAdr( &BufWk.addressFrame );
	IPSSChgEndianAdr( &BufWk.addressStrColor );
	IPSSChgEndianAdr( &BufWk.addressLine );
	IPSSChgEndian16( &BufWk.nBitFld3 );
	IPSSChgEndian16( (short *)&BufWk.wFlickerIndex );
	for( i=0 ; i<BUTTON_LIBNAME_LENGTH ; i++ ){
		if( BufWk.szLibName[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szLibName[i] );
	}
	for( i=0 ; i<MAX_COMMENT ; i++ ){
		if( BufWk.szComment[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szComment[i] );
	}
	memcpy( pBuf, &BufWk, sizeof(BLDPARTSSTRUCT) );
}

/**
 * ラベル部品拡張情報構造体のエンディアン変換処理 
 * @param	void*	pBuf \n
 *				I/O : 変換対象 \n
 * @return	NONE \n
 * @todo1.	2007.01.16 [NSV700] 新規作成 \n
 */
void chg_PANEL_LABEL2_OPTION( void *pBuf )
{
	PANEL_LABEL2_OPTION_END	BufWk;
	memcpy( &BufWk, pBuf, sizeof( PANEL_LABEL2_OPTION_END ) );
	IPSSChgEndian16( ( short* )&BufWk.wStructSize );
	IPSSChgEndian16( ( short* )&BufWk.nBitFld );
	IPSSChgEndian16( ( short* )&BufWk.wTxtIndex );	
	IPSSChgEndian16( ( short* )&BufWk.wTxtState );	
	IPSSChgEndian16( ( short* )&BufWk.wRelationNum );	
	IPSSChgEndian16( ( short* )&BufWk.wBackColorNum );	
	IPSSChgEndian16( ( short* )&BufWk.wFontNum );	
	IPSSChgEndian16( ( short* )&BufWk.wPage );	
	IPSSChgEndianAdr( &BufWk.addrTxtChange );
	IPSSChgEndianAdr( &BufWk.addrTxtState );
	memcpy( pBuf, &BufWk, sizeof( PANEL_LABEL2_OPTION_END ) );
}

