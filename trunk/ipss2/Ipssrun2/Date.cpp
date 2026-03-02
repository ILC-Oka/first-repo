// ============================================================================
// @(h) Date.cpp
/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート
*/

/* XXX */

#include "IPSSCommonInclude.h"
#include "StructDate.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

void cpy_PANEL_DATE_USER_END( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_DATE_USER_END pOS9 = (PPANEL_DATE_USER_END)pTo;
	char *pOrg = (char *)pFrom;
	cpy_ADDRESS_NUM( &pOS9->addressCtrlInput, (void *)&pOrg[0] );
	cpy_ADDRESS_NUM( &pOS9->addrCtrlAll, (void *)&pOrg[12] );
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[24], 2 );
	memcpy( (void *)&pOS9->nBitFld2, (void *)&pOrg[26], 2 );
	memcpy( (void *)&pOS9->pCaption, (void *)&pOrg[28], 4 );
	memcpy( (void *)&pOS9->szLibName[0], (void *)&pOrg[32], 50 );
	memcpy( (void *)&pOS9->nBitFld5, (void *)&pOrg[82], 2 );
	memcpy( (void *)&pOS9->dwUserDataSize, (void *)&pOrg[84], 4 );
	memcpy( (void *)&pOS9->pvUserData, (void *)&pOrg[88], 4 );
	memcpy( (void *)&pOS9->wConfID, (void *)&pOrg[92], 2 );
	memcpy( (void *)&pOS9->szComment[0], (void *)&pOrg[94], 66 );
	memcpy( (void *)&pOS9->nLangNo, (void *)&pOrg[160], 2 );
	cpy_ADDRESS_NUM( &pOS9->addrColor, (void *)&pOrg[162] );
	memcpy( (void *)&pOS9->nBlink, (void *)&pOrg[174], 2 );
	cpy_ADDRESS_NUM( &pOS9->addrBlink, (void *)&pOrg[176] );
	memcpy( (void *)&pOS9->nPassWord, (void *)&pOrg[188], 2 );
	memcpy( (void *)&pOS9->nBitFld3, (void *)&pOrg[190], 2 );
	memcpy( (void *)&pOS9->nBitFld4, (void *)&pOrg[192], 2 );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlDisp, (void *)&pOrg[194] );
	cpy_ADDRESS_NUM( &pOS9->addrOnOff, (void *)&pOrg[206] );
} /* PANEL_DATE_USER_END ( Size = 218 ) */

/*********************************************************************/
/* ＳＨ－４用構造体に合わせて取出し */
short get_PANEL_DATE( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_DATE);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_DATE,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_DATE_USER_END( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

/*********************************************************************/
/* エンディアン変換 */
void chg_PANEL_DATE( void *pBuf )
{
	ASSERT(pBuf != NULL);

	short	i;
	PANEL_DATE_USER_END		BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_DATE_USER) );
	IPSSChgEndianAdr( &BufWk.addressCtrlInput );
	IPSSChgEndianAdr( &BufWk.addrCtrlAll );
	IPSSChgEndian16( &BufWk.nBitFld1 );
	IPSSChgEndian16( &BufWk.nBitFld2 );
	IPSSChgEndian16( &BufWk.nBitFld5 );
	IPSSChgEndian32( (long *)&BufWk.dwUserDataSize );
	IPSSChgEndian16( (short *)&BufWk.wConfID );
	IPSSChgEndian16( &BufWk.nLangNo );
	IPSSChgEndianAdr( &BufWk.addrColor );
	IPSSChgEndian16( &BufWk.nBlink );
	IPSSChgEndianAdr( &BufWk.addrBlink );
	IPSSChgEndian16( &BufWk.nPassWord );
	IPSSChgEndian16( &BufWk.nBitFld3 );
	IPSSChgEndian16( &BufWk.nBitFld4 );
	IPSSChgEndianAdr( &BufWk.addressCtrlDisp );
	IPSSChgEndianAdr( &BufWk.addrOnOff );
	for( i=0 ; i<BUTTON_LIBNAME_LENGTH ; i++ ){
		if ( BufWk.szLibName[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szLibName[i] );
	}
	for( i=0 ; i<MAX_COMMENT ; i++ ){
		if ( BufWk.szComment[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szComment[i] );
	}
	memcpy( pBuf, &BufWk, sizeof(PANEL_DATE_USER) );
}
