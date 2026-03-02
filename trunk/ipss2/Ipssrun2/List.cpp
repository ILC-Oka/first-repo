// ============================================================================
// @(h) List.cpp
/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート
*/

/* XXX */

#include "IPSSCommonInclude.h"
#include "ListStruct.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

void cpy_PANEL_LIST3_END( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_LIST3_END pOS9 = (PPANEL_LIST3_END)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->wMaxLines, (void *)&pOrg[2], 2 );
	memcpy( (void *)&pOS9->wMaxLen, (void *)&pOrg[4], 2 );
	memcpy( (void *)&pOS9->wMaxPage, (void *)&pOrg[6], 2 );
	memcpy( (void *)&pOS9->yyy, (void *)&pOrg[8], 2 );
	memcpy( (void *)&pOS9->bColor, (void *)&pOrg[10], 1 );
	memcpy( (void *)&pOS9->zzz, (void *)&pOrg[11], 1 );
	cpy_ADDRESS_NUM( &pOS9->addressPage, (void *)&pOrg[12] );
	cpy_ADDRESS_NUM( &pOS9->addressTop, (void *)&pOrg[24] );
	cpy_ADDRESS_NUM( &pOS9->addressSel, (void *)&pOrg[36] );
	cpy_ADDRESS_NUM( &pOS9->addressSelString, (void *)&pOrg[48] );
	cpy_ADDRESS_NUM( &pOS9->addressReDisp, (void *)&pOrg[60] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlInput, (void *)&pOrg[72] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlDisp, (void *)&pOrg[84] );
	memcpy( (void *)&pOS9->pCaption, (void *)&pOrg[96], 4 );
	memcpy( (void *)&pOS9->szLibName[0], (void *)&pOrg[100], 52 );
	memcpy( (void *)&pOS9->dwUserDataSize, (void *)&pOrg[152], 4 );
	memcpy( (void *)&pOS9->pvUserData, (void *)&pOrg[156], 4 );
	memcpy( (void *)&pOS9->szComment[0], (void *)&pOrg[160], 66 );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlParts, (void *)&pOrg[226] );
	cpy_ADDRESS_NUM( &pOS9->addressBkColor, (void *)&pOrg[238] );
	cpy_ADDRESS_NUM( &pOS9->addressFlicker, (void *)&pOrg[250] );
	cpy_ADDRESS_NUM( &pOS9->addressFrame, (void *)&pOrg[262] );
	memcpy( (void *)&pOS9->nBitFld2, (void *)&pOrg[274], 2 );
	memcpy( (void *)&pOS9->nBitFld3, (void *)&pOrg[276], 2 );
	memcpy( (void *)&pOS9->nBitFld4, (void *)&pOrg[278], 2 );
	memcpy( (void *)&pOS9->wFlickerIndex, (void *)&pOrg[280], 2 );
	memcpy( (void *)&pOS9->wScrollSize, (void *)&pOrg[282], 2 );
	memcpy( (void *)&pOS9->wKey, (void *)&pOrg[284], 2 );
	memcpy( (void *)&pOS9->bBkColor, (void *)&pOrg[286], 1 );
	memcpy( (void *)&pOS9->bUpperLeftColor, (void *)&pOrg[287], 1 );
	memcpy( (void *)&pOS9->bLowerRightColor, (void *)&pOrg[288], 1 );
	memcpy( (void *)&pOS9->bEdgeColor, (void *)&pOrg[289], 1 );
	for(short i=0;i<1;i++){
		for(short j=0;j<2;j++ ){
			cpy_IPSS_MACRO( &pOS9->dMacro[i][j], (void *)&pOrg[290+(i*16)+(j*8)] );
		}
	}
	memcpy( (void *)&pOS9->nBitFld5, (void *)&pOrg[306], 2 );
	cpy_ADDRESS_NUM( &pOS9->addressIndirectFile, (void *)&pOrg[308] );
} /* PANEL_LIST3_END ( Size = 320 ) */

/*********************************************************************/
/* ＳＨ－４用構造体に合わせて取出し */
short get_PANEL_LIST3( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_LIST3);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_LIST3,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_LIST3_END( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

/*********************************************************************/
/* エンディアン変換 */
void chg_PANEL_LIST3( void *pBuf )
{
	ASSERT(pBuf != NULL);

	short	i;
	short	j;
	PANEL_LIST3_END		BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_LIST3) );
	IPSSChgEndian16( &BufWk.nBitFld1 );
	IPSSChgEndian16( (short *)&BufWk.wMaxLines );
	IPSSChgEndian16( (short *)&BufWk.wMaxLen );
	IPSSChgEndian16( (short *)&BufWk.wMaxPage );
	IPSSChgEndian16( (short *)&BufWk.yyy );
	IPSSChgEndianAdr( &BufWk.addressPage );
	IPSSChgEndianAdr( &BufWk.addressTop );
	IPSSChgEndianAdr( &BufWk.addressSel );
	IPSSChgEndianAdr( &BufWk.addressSelString );
	IPSSChgEndianAdr( &BufWk.addressReDisp );
	IPSSChgEndianAdr( &BufWk.addressCtrlInput );
	IPSSChgEndianAdr( &BufWk.addressCtrlDisp );
	IPSSChgEndian32( (long *)&BufWk.dwUserDataSize );
	IPSSChgEndianAdr( &BufWk.addressCtrlParts );
	IPSSChgEndianAdr( &BufWk.addressBkColor );
	IPSSChgEndianAdr( &BufWk.addressFlicker );
	IPSSChgEndianAdr( &BufWk.addressFrame );
	IPSSChgEndian16( &BufWk.nBitFld2 );
	IPSSChgEndian16( &BufWk.nBitFld3 );
	IPSSChgEndian16( &BufWk.nBitFld4 );
	IPSSChgEndian16( (short *)&BufWk.wFlickerIndex );
	IPSSChgEndian16( (short *)&BufWk.wScrollSize );
	IPSSChgEndian16( (short *)&BufWk.wKey );
	IPSSChgEndian16( &BufWk.nBitFld5 );
	IPSSChgEndianAdr( &BufWk.addressIndirectFile );

	for( i=0 ; i<BUTTON_LIBNAME_LENGTH ; i++ ){
		if ( BufWk.szLibName[i] == 0x0000 ) break;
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
	memcpy( pBuf, &BufWk, sizeof(PANEL_LIST3) );
}
