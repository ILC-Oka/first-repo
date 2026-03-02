// ============================================================================
// @(h) Level.cpp
/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート
*/

/* XXX */

#include "IPSSCommonInclude.h"
#include "StructLev.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

void cpy_PANEL_LEVEL_END( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_LEVEL_END pOS9 = (PPANEL_LEVEL_END)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->szComment[0], (void *)&pOrg[0], 66 );
	memcpy( (void *)&pOS9->nDir, (void *)&pOrg[66], 2 );
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[68], 2 );
	memcpy( (void *)&pOS9->nBitFld2, (void *)&pOrg[70], 2 );
	cpy_ADDRESS_NUM( &pOS9->addrRngMax, (void *)&pOrg[72] );
	cpy_ADDRESS_NUM( &pOS9->addrRngBrd1, (void *)&pOrg[84] );
	cpy_ADDRESS_NUM( &pOS9->addrRngBrd2, (void *)&pOrg[96] );
	cpy_ADDRESS_NUM( &pOS9->addrRngMin, (void *)&pOrg[108] );
	cpy_ADDRESS_NUM( &pOS9->addrRngCol1, (void *)&pOrg[120] );
	cpy_ADDRESS_NUM( &pOS9->addrRngCol2, (void *)&pOrg[132] );
	cpy_ADDRESS_NUM( &pOS9->addrRngCol3, (void *)&pOrg[144] );
	cpy_ADDRESS_NUM( &pOS9->addrBackCol, (void *)&pOrg[156] );
	memcpy( (void *)&pOS9->nBlink, (void *)&pOrg[168], 2 );
	cpy_ADDRESS_NUM( &pOS9->addrBlink, (void *)&pOrg[170] );
	memcpy( (void *)&pOS9->nBitFld3, (void *)&pOrg[182], 2 );
	memcpy( (void *)&pOS9->nBitFld4, (void *)&pOrg[184], 2 );
	memcpy( (void *)&pOS9->nBitFld5, (void *)&pOrg[186], 2 );
	cpy_ADDRESS_NUM( &pOS9->addrOnOff, (void *)&pOrg[188] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlDisp, (void *)&pOrg[200] );
	memcpy( (void *)&pOS9->szLibName[0], (void *)&pOrg[212], 52 );
	memcpy( (void *)&pOS9->dwUserDataSize, (void *)&pOrg[264], 4 );
	memcpy( (void *)&pOS9->pvUserData, (void *)&pOrg[268], 4 );
	cpy_ADDRESS_NUM( &pOS9->addrMonita, (void *)&pOrg[272] );
	memcpy( (void *)&pOS9->nBackCol, (void *)&pOrg[284], 2 );
	memcpy( (void *)&pOS9->nRngCol1, (void *)&pOrg[286], 2 );
	memcpy( (void *)&pOS9->nRngCol2, (void *)&pOrg[288], 2 );
	memcpy( (void *)&pOS9->nRngCol3, (void *)&pOrg[290], 2 );
	memcpy( (void *)&pOS9->nBitFld6, (void *)&pOrg[292], 2 );
	cpy_ADDRESS_NUM( &pOS9->addrBackCol1, (void *)&pOrg[294] );
	cpy_ADDRESS_NUM( &pOS9->addrBackCol2, (void *)&pOrg[306] );
	cpy_ADDRESS_NUM( &pOS9->addrBackCol3, (void *)&pOrg[318] );
	memcpy( (void *)&pOS9->nBackCol1, (void *)&pOrg[330], 2 );
	memcpy( (void *)&pOS9->nBackCol2, (void *)&pOrg[332], 2 );
	memcpy( (void *)&pOS9->nBackCol3, (void *)&pOrg[334], 2 );
} /* PANEL_LEVEL_END ( Size = 336 ) */

/*********************************************************************/
/* ＳＨ－４用構造体に合わせて取出し */
short get_PANEL_LEVEL( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_LEVEL);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_LEVEL,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_LEVEL_END( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

/*********************************************************************/
/* エンディアン変換 */
void chg_PANEL_LEVEL( void *pBuf )
{
	ASSERT(pBuf != NULL);

	PANEL_LEVEL_END		BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_LEVEL) );
	IPSSChgEndian16( &BufWk.nDir );
	IPSSChgEndian16( &BufWk.nBitFld1 );
	IPSSChgEndian16( &BufWk.nBitFld2 );
	IPSSChgEndianAdr( &BufWk.addrRngMax );
	IPSSChgEndianAdr( &BufWk.addrRngBrd1 );
	IPSSChgEndianAdr( &BufWk.addrRngBrd2 );
	IPSSChgEndianAdr( &BufWk.addrRngMin );
	IPSSChgEndianAdr( &BufWk.addrRngCol1 );
	IPSSChgEndianAdr( &BufWk.addrRngCol2 );
	IPSSChgEndianAdr( &BufWk.addrRngCol3 );
	IPSSChgEndianAdr( &BufWk.addrBackCol );
	IPSSChgEndian16( &BufWk.nBlink );
	IPSSChgEndianAdr( &BufWk.addrBlink );
	IPSSChgEndian16( &BufWk.nBitFld3 );
	IPSSChgEndian16( &BufWk.nBitFld4 );
	IPSSChgEndian16( &BufWk.nBitFld5 );
	IPSSChgEndianAdr( &BufWk.addrOnOff );
	IPSSChgEndianAdr( &BufWk.addressCtrlDisp );
	IPSSChgEndian32( (long *)&BufWk.dwUserDataSize );
	IPSSChgEndianAdr( &BufWk.addrMonita );
	IPSSChgEndian16( &BufWk.nBackCol );
	IPSSChgEndian16( &BufWk.nRngCol1 );
	IPSSChgEndian16( &BufWk.nRngCol2 );
	IPSSChgEndian16( &BufWk.nRngCol3 );
	IPSSChgEndian16( &BufWk.nBitFld6 );
	IPSSChgEndianAdr( &BufWk.addrBackCol1 );
	IPSSChgEndianAdr( &BufWk.addrBackCol2 );
	IPSSChgEndianAdr( &BufWk.addrBackCol3 );
	IPSSChgEndian16( &BufWk.nBackCol1 );
	IPSSChgEndian16( &BufWk.nBackCol2 );
	IPSSChgEndian16( &BufWk.nBackCol3 );
	for( short i=0 ; i<BUTTON_LIBNAME_LENGTH ; i++ ){
		if( BufWk.szLibName[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szLibName[i] );
	}
	for( short i=0 ; i<MAX_COMMENT ; i++ ){
		if ( BufWk.szComment[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szComment[i] );
	}
	memcpy( pBuf, &BufWk, sizeof(PANEL_LEVEL) );
}
