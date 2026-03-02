// ============================================================================
// @(h) SumRotSW.cpp
/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート
*/

/* XXX */

#include "IPSSCommonInclude.h"
#include "StructSumRot.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

void cpy_PANEL_SUMROT_END( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_SUMROT_END pOS9 = (PPANEL_SUMROT_END)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->szComment[0], (void *)&pOrg[0], 66 );
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[66], 2 );
	memcpy( (void *)&pOS9->nBitFld2, (void *)&pOrg[68], 2 );
	memcpy( (void *)&pOS9->wUnitNo, (void *)&pOrg[70], 2 );
	cpy_ADDRESS_NUM( &pOS9->addressData, (void *)&pOrg[72] );
	cpy_ADDRESS_NUM( &pOS9->addressUnit, (void *)&pOrg[84] );
	memcpy( (void *)&pOS9->nBitFld3, (void *)&pOrg[96], 2 );
	memcpy( (void *)&pOS9->nBackCol, (void *)&pOrg[98], 1 );
	memcpy( (void *)&pOS9->bDmy1, (void *)&pOrg[99], 1 );
	cpy_ADDRESS_NUM( &pOS9->addressBackCol, (void *)&pOrg[100] );
	memcpy( (void *)&pOS9->nBitFld4, (void *)&pOrg[112], 2 );
	memcpy( (void *)&pOS9->pCaption, (void *)&pOrg[114], 4 );
	cpy_ADDRESS_NUM( &pOS9->addressCol, (void *)&pOrg[118] );
	memcpy( (void *)&pOS9->nBitFld5, (void *)&pOrg[130], 2 );
	cpy_ADDRESS_NUM( &pOS9->addressUVal, (void *)&pOrg[132] );
	cpy_ADDRESS_NUM( &pOS9->addressLVal, (void *)&pOrg[144] );
	memcpy( (void *)&pOS9->wFlickerIndex, (void *)&pOrg[156], 2 );
	cpy_ADDRESS_NUM( &pOS9->addressFlicker, (void *)&pOrg[158] );
	memcpy( (void *)&pOS9->nBitFld6, (void *)&pOrg[170], 2 );
	memcpy( (void *)&pOS9->wMsgID, (void *)&pOrg[172], 2 );
	memcpy( (void *)&pOS9->nBitFld7, (void *)&pOrg[174], 2 );
	memcpy( (void *)&pOS9->nBitFld8, (void *)&pOrg[176], 2 );
	memcpy( (void *)&pOS9->bOutlineCol[0], (void *)&pOrg[178], 3 );
	memcpy( (void *)&pOS9->bDmy2, (void *)&pOrg[181], 1 );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlInput, (void *)&pOrg[182] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlDisp, (void *)&pOrg[194] );
	memcpy( (void *)&pOS9->szLibName[0], (void *)&pOrg[206], 52 );
	memcpy( (void *)&pOS9->dwUserDataSize, (void *)&pOrg[258], 4 );
	memcpy( (void *)&pOS9->pvUserData, (void *)&pOrg[262], 4 );
	cpy_ADDRESS_NUM( &pOS9->addressNotice, (void *)&pOrg[266] );
	memcpy( (void *)&pOS9->nBitFld9, (void *)&pOrg[278], 2 );
	for(short i=0;i<3;i++){
		for(short j=0;j<2;j++ ){
			cpy_IPSS_MACRO( &pOS9->dMacro[i][j], (void *)&pOrg[280+(i*16)+(j*8)] );
		}
	}
	cpy_ADDRESS_NUM( &pOS9->addressCtrlValid, (void *)&pOrg[328] );
} /* PANEL_SUMROT_END ( Size = 340 ) */

/*********************************************************************/
/* ＳＨ－４用構造体に合わせて取出し */
short get_PANEL_SUMROT( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_SUMROT);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_SUMROT,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_SUMROT_END( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

/*********************************************************************/
/* エンディアン変換 */
void chg_PANEL_SUMROT( void *pBuf )
{
	ASSERT(pBuf != NULL);

	short	i;
	short	j;
	PANEL_SUMROT_END		BufWk;
	memcpy( &BufWk, pBuf, sizeof(PARTS_STRUCT) );
	IPSSChgEndian16( &BufWk.nBitFld1 );
	IPSSChgEndian16( &BufWk.nBitFld2 );
	IPSSChgEndian16( (short *)&BufWk.wUnitNo );
	IPSSChgEndianAdr( &BufWk.addressData );
	IPSSChgEndianAdr( &BufWk.addressUnit );
	IPSSChgEndian16( &BufWk.nBitFld3 );
	IPSSChgEndianAdr( &BufWk.addressBackCol );
	IPSSChgEndian16( &BufWk.nBitFld4 );
	IPSSChgEndianAdr( &BufWk.addressCol );
	IPSSChgEndian16( &BufWk.nBitFld5 );
	IPSSChgEndianAdr( &BufWk.addressUVal );
	IPSSChgEndianAdr( &BufWk.addressLVal );
	IPSSChgEndian16( (short *)&BufWk.wFlickerIndex );
	IPSSChgEndianAdr( &BufWk.addressFlicker );
	IPSSChgEndian16( &BufWk.nBitFld6 );
	IPSSChgEndian16( (short *)&BufWk.wMsgID );
	IPSSChgEndian16( &BufWk.nBitFld7 );
	IPSSChgEndian16( &BufWk.nBitFld8 );
	IPSSChgEndianAdr( &BufWk.addressCtrlInput );
	IPSSChgEndianAdr( &BufWk.addressCtrlDisp );
	IPSSChgEndian32( (long *)&BufWk.dwUserDataSize );
	IPSSChgEndianAdr( &BufWk.addressNotice );
	IPSSChgEndian16( &BufWk.nBitFld9 );
	for( i=0 ; i<BUTTON_LIBNAME_LENGTH ; i++ ){
		if( BufWk.szLibName[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szLibName[i] );
	}
	for( i=0 ; i<MAX_COMMENT ; i++ ){
		if ( BufWk.szComment[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szComment[i] );
	}
	for(i=0;i<3;i++){
		for(j=0;j<2;j++){
			IPSSChgEndian32((long *)&BufWk.dMacro[i][j].ulByteSize);
		}
	}
	IPSSChgEndianAdr( &BufWk.addressCtrlValid );
	memcpy( pBuf, &BufWk, sizeof(PARTS_STRUCT) );
}
