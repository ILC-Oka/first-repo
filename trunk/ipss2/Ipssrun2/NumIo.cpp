// ============================================================================
// @(h) NumIo.cpp
/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート
*/

/* XXX */

#include "IPSSCommonInclude.h"
#include "_NumIo.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


void cpy_PANEL_NUM_END( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_NUM_END pOS9 = (PPANEL_NUM_END)pTo;
	char *pOrg = (char *)pFrom;
	cpy_ADDRESS_NUM( &pOS9->addressData, (void *)&pOrg[0] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlInput, (void *)&pOrg[12] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlDisp, (void *)&pOrg[24] );
	cpy_ADDRESS_NUM( &pOS9->addressUnit, (void *)&pOrg[36] );
	cpy_ADDRESS_NUM( &pOS9->addressUpper, (void *)&pOrg[48] );
	cpy_ADDRESS_NUM( &pOS9->addressUnder, (void *)&pOrg[60] );
	cpy_ADDRESS_NUM( &pOS9->addressInpUpper, (void *)&pOrg[72] );
	cpy_ADDRESS_NUM( &pOS9->addressInpUnder, (void *)&pOrg[84] );
	cpy_NUM_NUM( &pOS9->numProp, (void *)&pOrg[96] );
	cpy_NUM_NUM( &pOS9->numOfst, (void *)&pOrg[106] );
	memcpy( (void *)&pOS9->bOverFoColor, (void *)&pOrg[116], 1 );
	memcpy( (void *)&pOS9->bUnderFoColor, (void *)&pOrg[117], 1 );
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[118], 2 );
	memcpy( (void *)&pOS9->nBitFld2, (void *)&pOrg[120], 2 );
	memcpy( (void *)&pOS9->nBitFld3, (void *)&pOrg[122], 2 );
	memcpy( (void *)&pOS9->pCaption, (void *)&pOrg[124], 4 );
	memcpy( (void *)&pOS9->szLibName[0], (void *)&pOrg[128], 52 );
	memcpy( (void *)&pOS9->dwUserDataSize, (void *)&pOrg[180], 4 );
	memcpy( (void *)&pOS9->pvUserData, (void *)&pOrg[184], 4 );
	cpy_ADDRESS_NUM( &pOS9->addressFlicker, (void *)&pOrg[188] );
	cpy_ADDRESS_NUM( &pOS9->addressBkColor, (void *)&pOrg[200] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlValid, (void *)&pOrg[212] );
	cpy_ADDRESS_NUM( &pOS9->addressOutline, (void *)&pOrg[224] );
	cpy_ADDRESS_NUM( &pOS9->addressNotice, (void *)&pOrg[236] );
	cpy_ADDRESS_NUM( &pOS9->addressNumCol, (void *)&pOrg[248] );
	memcpy( (void *)&pOS9->wXpos, (void *)&pOrg[260], 90 );
	for(short i=0;i<4;i++){
		for(short j=0;j<2;j++ ){
			cpy_IPSS_MACRO( &pOS9->dMacro[i][j], (void *)&pOrg[350+(i*16)+(j*8)] );
		}
	}
	memcpy( (void *)&pOS9->nPopupPage, (void *)&pOrg[414], 2 );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlDispNum, (void *)&pOrg[416] );
} /* PANEL_NUM_END ( Size = 428 ) */

/* [NSV6.1]拡張情報をＳＨ－４用構造体に合わせてコピー */
void cpy_PANEL_NUM_OPTION_END( void *pTo, void *pFrom )
{
	int i,j;
	PPANEL_NUM_OPTION_END pOS9 = (PPANEL_NUM_OPTION_END)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->wStructSize, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[2], 2 );
	cpy_ADDRESS_NUM( &pOS9->addressValue, (void *)&pOrg[4] );
	for(short i=0;i<3;i++){
		for(short j=0;j<2;j++ ){
			cpy_IPSS_MACRO( &pOS9->dOptMacro[i][j], (void *)&pOrg[16+(i*16)+(j*8)] );
		}
	}
} /* PANEL_LAMP_BIT_OPTION_END ( Size = 64 ) */

/*********************************************************************/
/* ＳＨ－４用構造体に合わせて取出し */
short get_PANEL_NUM( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_NUM);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_NUM,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_NUM_END( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

/* [NSV6.1]拡張情報をＳＨ－４用構造体に合わせて取出し */
short get_PANEL_NUM_OPTION( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_NUM_OPTION);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_NUM_OPTION,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_NUM_OPTION_END( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

/*********************************************************************/
/* エンディアン変換 */
void chg_PANEL_NUM( void *pBuf )
{
	ASSERT(pBuf != NULL);

	short	i;
	short	j;
	PANEL_NUM_END	BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_NUM) );
	IPSSChgEndianAdr( &BufWk.addressData );
	IPSSChgEndianAdr( &BufWk.addressCtrlInput );
	IPSSChgEndianAdr( &BufWk.addressCtrlDisp );
	IPSSChgEndianAdr( &BufWk.addressUnit );
	IPSSChgEndianAdr( &BufWk.addressUpper );
	IPSSChgEndianAdr( &BufWk.addressUnder );
	IPSSChgEndianAdr( &BufWk.addressInpUpper );
	IPSSChgEndianAdr( &BufWk.addressInpUnder );
	IPSSChgEndianAdr( (ADDRESS_NUM *)&BufWk.numProp );
	IPSSChgEndianAdr( (ADDRESS_NUM *)&BufWk.numOfst );
	IPSSChgEndian16( &BufWk.nBitFld1 );
	IPSSChgEndian16( &BufWk.nBitFld2 );
	IPSSChgEndian16( &BufWk.nBitFld3 );
	IPSSChgEndian32( (long *)&BufWk.dwUserDataSize );
	IPSSChgEndianAdr( &BufWk.addressFlicker );
	IPSSChgEndianAdr( &BufWk.addressBkColor );
	IPSSChgEndianAdr( &BufWk.addressCtrlValid );
	IPSSChgEndianAdr( &BufWk.addressOutline );
	IPSSChgEndianAdr( &BufWk.addressNotice );
	IPSSChgEndianAdr( &BufWk.addressNumCol );
	IPSSChgEndian16( (short *)&BufWk.wXpos );
	IPSSChgEndian16( (short *)&BufWk.wYpos );
	IPSSChgEndian16( (short *)&BufWk.wUnitNo );
	IPSSChgEndian16( (short *)&BufWk.wFlickerIndex );
	IPSSChgEndian16( (short *)&BufWk.wInputNo );
	IPSSChgEndian16( (short *)&BufWk.wMessageNo );
	IPSSChgEndian16( &BufWk.nBitFld4 );
	IPSSChgEndian16( &BufWk.nBitFld5 );
	IPSSChgEndian16( &BufWk.nBitFld6 );
	for( i=0 ; i<BUTTON_LIBNAME_LENGTH ; i++ ){
		if( BufWk.szLibName[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szLibName[i] );
	}
	for( i=0 ; i<MAX_COMMENT ; i++ ){
		if ( BufWk.szComment[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szComment[i] );
	}
	for(i=0;i<4;i++){
		for(j=0;j<2;j++){
			IPSSChgEndian32((long *)&BufWk.dMacro[i][j].ulByteSize);
		}
	}
	IPSSChgEndian16( &BufWk.nPopupPage );
	IPSSChgEndianAdr( &BufWk.addressCtrlDispNum );
	memcpy( pBuf, &BufWk, sizeof(PANEL_NUM) );
}

/* [NSV6.1]拡張情報をエンディアン変換 */
void chg_PANEL_NUM_OPTION( void *pBuf )
{
	int i,j;
	PANEL_NUM_OPTION_END	BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_NUM_OPTION) );
	IPSSChgEndian16( (short *)&BufWk.wStructSize );
	IPSSChgEndian16( &BufWk.nBitFld1 );
	IPSSChgEndianAdr( &BufWk.addressValue );
	for(i=0;i<3;i++){
		for(j=0;j<2;j++){
			IPSSChgEndian32((long *)&BufWk.dOptMacro[i][j].ulByteSize);
		}
	}
	memcpy( pBuf, &BufWk, sizeof(PANEL_NUM_OPTION) );
}
