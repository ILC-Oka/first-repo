// ============================================================================
// @(h) AMeter.cpp
/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート
*/

/* XXX */

#include "IPSSCommonInclude.h"
#include "AnalogMeter.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


void cpy_PANEL_AMETER_END( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_AMETER_END pOS9 = (PPANEL_AMETER_END)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->szComment[0], (void *)&pOrg[0], 66 );
	memcpy( (void *)&pOS9->nShape, (void *)&pOrg[66], 2 );
	memcpy( (void *)&pOS9->nDir, (void *)&pOrg[68], 2 );
	memcpy( (void *)&pOS9->nRoundDir, (void *)&pOrg[70], 2 );
	memcpy( (void *)&pOS9->nMeterWidth, (void *)&pOrg[72], 2 );
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[74], 2 );
	memcpy( (void *)&pOS9->nBitFld2, (void *)&pOrg[76], 2 );
	memcpy( (void *)&pOS9->nDataFormate, (void *)&pOrg[78], 2 );
	memcpy( (void *)&pOS9->nDispType, (void *)&pOrg[80], 2 );
	memcpy( (void *)&pOS9->nDivPos, (void *)&pOrg[82], 2 );
	cpy_ADDRESS_NUM( &pOS9->addrMonita, (void *)&pOrg[84] );
	cpy_ADDRESS_NUM( &pOS9->addrRngMax, (void *)&pOrg[96] );
	cpy_ADDRESS_NUM( &pOS9->addrRngBrd1, (void *)&pOrg[108] );
	cpy_ADDRESS_NUM( &pOS9->addrRngBrd2, (void *)&pOrg[120] );
	cpy_ADDRESS_NUM( &pOS9->addrRngMin, (void *)&pOrg[132] );
	cpy_ADDRESS_NUM( &pOS9->addrRngCol1, (void *)&pOrg[144] );
	cpy_ADDRESS_NUM( &pOS9->addrRngCol2, (void *)&pOrg[156] );
	cpy_ADDRESS_NUM( &pOS9->addrRngCol3, (void *)&pOrg[168] );
	cpy_ADDRESS_NUM( &pOS9->addrBackCol, (void *)&pOrg[180] );
	memcpy( (void *)&pOS9->nBlink, (void *)&pOrg[192], 2 );
	cpy_ADDRESS_NUM( &pOS9->addrBlink, (void *)&pOrg[194] );
	memcpy( (void *)&pOS9->nBitFld3, (void *)&pOrg[206], 2 );
	memcpy( (void *)&pOS9->nBitFld4, (void *)&pOrg[208], 2 );
	memcpy( (void *)&pOS9->nBitFld5, (void *)&pOrg[210], 2 );
	cpy_ADDRESS_NUM( &pOS9->addrOnOff, (void *)&pOrg[212] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlDisp, (void *)&pOrg[224] );
	memcpy( (void *)&pOS9->nWidth, (void *)&pOrg[236], 2 );
	memcpy( (void *)&pOS9->nHeight, (void *)&pOrg[238], 2 );
	memcpy( (void *)&pOS9->nOffsetX, (void *)&pOrg[240], 2 );
	memcpy( (void *)&pOS9->nOffsetY, (void *)&pOrg[242], 2 );
	memcpy( (void *)&pOS9->nReserver[0], (void *)&pOrg[244], 20 );
	memcpy( (void *)&pOS9->szLibName[0], (void *)&pOrg[264], 52 );
	memcpy( (void *)&pOS9->dwUserDataSize, (void *)&pOrg[316], 4 );
	memcpy( (void *)&pOS9->pvUserData, (void *)&pOrg[320], 4 );
	memcpy( (void *)&pOS9->nBackCol, (void *)&pOrg[324], 2 );
	memcpy( (void *)&pOS9->nRngCol1, (void *)&pOrg[326], 2 );
	memcpy( (void *)&pOS9->nRngCol2, (void *)&pOrg[328], 2 );
	memcpy( (void *)&pOS9->nRngCol3, (void *)&pOrg[330], 2 );
	memcpy( (void *)&pOS9->nMeterOuterCol, (void *)&pOrg[332], 2 );
	memcpy( (void *)&pOS9->nMeterInnerCol, (void *)&pOrg[334], 2 );
	memcpy( (void *)&pOS9->nPointerCol, (void *)&pOrg[336], 2 );
	memcpy( (void *)&pOS9->nPointerType, (void *)&pOrg[338], 2 );
	memcpy( (void *)&pOS9->nNeedleLength, (void *)&pOrg[340], 2 );
	memcpy( (void *)&pOS9->nBitFld6, (void *)&pOrg[342], 2 );
	cpy_ADDRESS_NUM( &pOS9->addrBackCol1, (void *)&pOrg[360] );
	cpy_ADDRESS_NUM( &pOS9->addrBackCol2, (void *)&pOrg[372] );
	cpy_ADDRESS_NUM( &pOS9->addrBackCol3, (void *)&pOrg[384] );
	memcpy( (void *)&pOS9->nBackCol1, (void *)&pOrg[396], 2 );
	memcpy( (void *)&pOS9->nBackCol2, (void *)&pOrg[398], 2 );
	memcpy( (void *)&pOS9->nBackCol3, (void *)&pOrg[400], 2 );
	memcpy( (void *)&pOS9->bStartPos, (void *)&pOrg[402], 2 );
	memcpy( (void *)&pOS9->bTest, (void *)&pOrg[404], 4 );
} /* PANEL_AMETER_END ( Size = 428 ) */

/*********************************************************************/
/* ‚r‚g|‚S—p\‘¢‘Ì‚É‡‚í‚¹‚ÄŽæo‚µ */
short get_PANEL_AMETER( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_AMETER);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_AMETER,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_AMETER_END( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

/*********************************************************************/
/* ƒGƒ“ƒfƒBƒAƒ“•ÏŠ· */
void chg_PANEL_AMETER( void *pBuf )
{
	ASSERT(pBuf != NULL);

	PANEL_AMETER_END		BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_AMETER) );
	IPSSChgEndian16( &BufWk.nShape );
	IPSSChgEndian16( &BufWk.nDir );
	IPSSChgEndian16( &BufWk.nRoundDir );
	IPSSChgEndian16( &BufWk.nMeterWidth );
	IPSSChgEndian16( &BufWk.nBitFld1 );
	IPSSChgEndian16( &BufWk.nBitFld2 );
	IPSSChgEndian16( &BufWk.nDataFormate );
	IPSSChgEndian16( &BufWk.nDispType );
	IPSSChgEndian16( &BufWk.nDivPos );
	IPSSChgEndianAdr( &BufWk.addrMonita );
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
	IPSSChgEndian16( (short *)&BufWk.nWidth );
	IPSSChgEndian16( (short *)&BufWk.nHeight );
	IPSSChgEndian16( (short *)&BufWk.nOffsetX );
	IPSSChgEndian16( (short *)&BufWk.nOffsetY );
	IPSSChgEndian32( (long *)&BufWk.dwUserDataSize );
	IPSSChgEndian16( &BufWk.nBackCol );
	IPSSChgEndian16( &BufWk.nRngCol1 );
	IPSSChgEndian16( &BufWk.nRngCol2 );
	IPSSChgEndian16( &BufWk.nRngCol3 );
	IPSSChgEndian16( (short *)&BufWk.nMeterOuterCol );
	IPSSChgEndian16( (short *)&BufWk.nMeterInnerCol );
	IPSSChgEndian16( (short *)&BufWk.nPointerCol );
	IPSSChgEndian16( (short *)&BufWk.nPointerType );
	IPSSChgEndian16( (short *)&BufWk.nNeedleLength );
	IPSSChgEndian16( &BufWk.nBitFld6 );
	IPSSChgEndianAdr( &BufWk.addrBackCol1 );
	IPSSChgEndianAdr( &BufWk.addrBackCol2 );
	IPSSChgEndianAdr( &BufWk.addrBackCol3 );
	IPSSChgEndian16( &BufWk.nBackCol1 );
	IPSSChgEndian16( &BufWk.nBackCol2 );
	IPSSChgEndian16( &BufWk.nBackCol3 );
	IPSSChgEndian16( (short *)&BufWk.bStartPos );
	IPSSChgEndian32( (long *)&BufWk.bTest );
	for( short i=0 ; i<BUTTON_LIBNAME_LENGTH ; i++ ){
		if( BufWk.szLibName[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szLibName[i] );
	}
	for( short i=0 ; i<MAX_COMMENT ; i++ ){
		if ( BufWk.szComment[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szComment[i] );
	}
	memcpy( pBuf, &BufWk, sizeof(PANEL_AMETER) );
}
