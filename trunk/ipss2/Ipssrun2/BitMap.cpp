// ============================================================================
// @(h) BitMap.cpp
/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート
*/

/* XXX */

#include "IPSSCommonInclude.h"
#include "StructBmp.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

void cpy_PANEL_BMP_END( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);
	
	PPANEL_BMP_END pOS9 = (PPANEL_BMP_END)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->szBmpName[0], (void *)&pOrg[0], 52 );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlDisp, (void *)&pOrg[52] );
	memcpy( (void *)&pOS9->szLibName[0], (void *)&pOrg[64], 52 );
	memcpy( (void *)&pOS9->dwUserDataSize, (void *)&pOrg[116], 4 );
	memcpy( (void *)&pOS9->pvUserData, (void *)&pOrg[120], 4 );
	memcpy( (void *)&pOS9->szComment[0], (void *)&pOrg[124], 66 );
	memcpy( (void *)&pOS9->nBlink, (void *)&pOrg[190], 2 );
	cpy_ADDRESS_NUM( &pOS9->addrBlink, (void *)&pOrg[192] );
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[204], 2 );
	memcpy( (void *)&pOS9->nBitFld2, (void *)&pOrg[206], 2 );
	memcpy( (void *)&pOS9->nBitFld3, (void *)&pOrg[208], 2 );
	cpy_ADDRESS_NUM( &pOS9->addrOnOff, (void *)&pOrg[210] );
	memcpy( (void *)&pOS9->szFileName[0], (void *)&pOrg[222], 26 );
	cpy_ADDRESS_NUM( &pOS9->addressFile, (void *)&pOrg[248] );
	memcpy( (void *)&pOS9->nBitFld4, (void *)&pOrg[260], 2 );
} /* PANEL_BMP_END ( Size = 262 ) */

/*********************************************************************/
/* ＳＨ－４用構造体に合わせて取出し */
short get_PANEL_BMP( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_BMP);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_BMP,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_BMP_END( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

/*********************************************************************/
/* エンディアン変換 */
void chg_PANEL_BMP( void *pBuf )
{
	ASSERT(pBuf != NULL);

	short	i;
	PANEL_BMP_END		BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_BMP) );
	IPSSChgEndianAdr( &BufWk.addressCtrlDisp );
	IPSSChgEndian32( (long *)&BufWk.dwUserDataSize );
	IPSSChgEndian16( &BufWk.nBlink );
	IPSSChgEndianAdr( &BufWk.addrBlink );
	IPSSChgEndian16( &BufWk.nBitFld1 );
	IPSSChgEndian16( &BufWk.nBitFld2 );
	IPSSChgEndian16( &BufWk.nBitFld3 );
	IPSSChgEndianAdr( &BufWk.addrOnOff );
	for( i=0 ; i<BUTTON_LIBNAME_LENGTH ; i++ ){
		if ( BufWk.szBmpName[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szBmpName[i] );
	}
	for( i=0 ; i<BUTTON_LIBNAME_LENGTH ; i++ ){
		if ( BufWk.szLibName[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szLibName[i] );
	}
	for( i=0 ; i<MAX_COMMENT ; i++ ){
		if ( BufWk.szComment[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szComment[i] );
	}
	for( i=0 ; i<13 ; i++ ){
		if ( BufWk.szFileName[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szFileName[i] );
	}
	IPSSChgEndianAdr( &BufWk.addressFile );
	IPSSChgEndian16( &BufWk.nBitFld4 );
	memcpy( pBuf, &BufWk, sizeof(PANEL_BMP) );
}
