// ============================================================================
// @(h) StrIo.cpp
/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート
*/

/* XXX */

#include "IPSSCommonInclude.h"
#include "StrStruct.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

void cpy_PANEL_STRING3_END( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_STRING3_END pOS9 = (PPANEL_STRING3_END)pTo;
	char *pOrg = (char *)pFrom;
	cpy_ADDRESS_NUM( &pOS9->addressCtrlInput, (void *)&pOrg[0] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlDisp, (void *)&pOrg[12] );
	memcpy( (void *)&pOS9->nLen, (void *)&pOrg[24], 2 );
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[26], 2 );
	memcpy( (void *)&pOS9->nBitFld2, (void *)&pOrg[28], 2 );
	memcpy( (void *)&pOS9->pCaption, (void *)&pOrg[30], 4 );
	memcpy( (void *)&pOS9->szLibName[0], (void *)&pOrg[34], 52 );
	memcpy( (void *)&pOS9->dwUserDataSize, (void *)&pOrg[86], 4 );
	memcpy( (void *)&pOS9->pvUserData, (void *)&pOrg[90], 4 );
	memcpy( (void *)&pOS9->szComment[0], (void *)&pOrg[94], 66 );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlParts, (void *)&pOrg[160] );
	cpy_ADDRESS_NUM( &pOS9->addressBkColor, (void *)&pOrg[172] );
	cpy_ADDRESS_NUM( &pOS9->addressFrame, (void *)&pOrg[184] );
	cpy_ADDRESS_NUM( &pOS9->addressFlicker, (void *)&pOrg[196] );
	cpy_ADDRESS_NUM( &pOS9->addressWrite, (void *)&pOrg[208] );
	memcpy( (void *)&pOS9->paddressStrColor, (void *)&pOrg[220], 4 );
	memcpy( (void *)&pOS9->wMessageNo, (void *)&pOrg[224], 2 );
	memcpy( (void *)&pOS9->wFlickerIndex, (void *)&pOrg[226], 2 );
	memcpy( (void *)&pOS9->wInputNo, (void *)&pOrg[228], 2 );
	memcpy( (void *)&pOS9->wPopupWidth, (void *)&pOrg[230], 2 );
	memcpy( (void *)&pOS9->wPopupMenuNum, (void *)&pOrg[232], 2 );
	memcpy( (void *)&pOS9->pppmMenu, (void *)&pOrg[234], 4 );
	memcpy( (void *)&pOS9->wKeyPosX, (void *)&pOrg[238], 2 );
	memcpy( (void *)&pOS9->wKeyPosY, (void *)&pOrg[240], 2 );
	memcpy( (void *)&pOS9->nBitFld3, (void *)&pOrg[242], 2 );
	memcpy( (void *)&pOS9->nBitFld4, (void *)&pOrg[244], 2 );
	memcpy( (void *)&pOS9->nBitFld5, (void *)&pOrg[246], 2 );
	memcpy( (void *)&pOS9->bUpperLeftColor, (void *)&pOrg[248], 1 );
	memcpy( (void *)&pOS9->bLowerRightColor, (void *)&pOrg[249], 1 );
	memcpy( (void *)&pOS9->bEdgeColor, (void *)&pOrg[250], 1 );
	memcpy( (void *)&pOS9->bDmy1, (void *)&pOrg[251], 1 );
	for(short i=0;i<4;i++){
		for(short j=0;j<2;j++ ){
			cpy_IPSS_MACRO( &pOS9->dMacro[i][j], (void *)&pOrg[252+(i*16)+(j*8)] );
		}
	}
	memcpy( (void *)&pOS9->wPage, (void *)&pOrg[316], 2 );
	cpy_ADDRESS_NUM( &pOS9->addressRefresh, (void *)&pOrg[318] );
	memcpy( (void *)&pOS9->nBitFld6, (void *)&pOrg[330], 2 );
	cpy_ADDRESS_NUM( &pOS9->addressStrColor, (void *)&pOrg[332] );
} /* PANEL_STRING3_END ( Size = 344 ) */

/*********************************************************************/
/* ＳＨ－４用構造体に合わせて取出し */
short get_PANEL_STRING3( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_STRING3);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_STRING3,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_STRING3_END( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

/*********************************************************************/
/* エンディアン変換 */
void chg_PANEL_STRING3( void *pBuf )
{
	ASSERT(pBuf != NULL);

	short	i;
	short	j;
	PANEL_STRING3_END		BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_STRING31) );
	IPSSChgEndianAdr( &BufWk.addressCtrlInput );
	IPSSChgEndianAdr( &BufWk.addressCtrlDisp );
	IPSSChgEndian16( (short *)&BufWk.nLen );
	IPSSChgEndian16( &BufWk.nBitFld1 );
	IPSSChgEndian16( &BufWk.nBitFld2 );
	IPSSChgEndian32( (long *)&BufWk.dwUserDataSize );
	IPSSChgEndianAdr( &BufWk.addressCtrlParts );
	IPSSChgEndianAdr( &BufWk.addressBkColor );
	IPSSChgEndianAdr( &BufWk.addressFrame );
	IPSSChgEndianAdr( &BufWk.addressFlicker );
	IPSSChgEndianAdr( &BufWk.addressWrite );
	IPSSChgEndian16( (short *)&BufWk.wMessageNo );
	IPSSChgEndian16( (short *)&BufWk.wFlickerIndex );
	IPSSChgEndian16( (short *)&BufWk.wInputNo );
	IPSSChgEndian16( (short *)&BufWk.wPopupWidth );
	IPSSChgEndian16( (short *)&BufWk.wPopupMenuNum );
	IPSSChgEndian16( (short *)&BufWk.wKeyPosX );
	IPSSChgEndian16( (short *)&BufWk.wKeyPosY );
	IPSSChgEndian16( &BufWk.nBitFld3 );
	IPSSChgEndian16( &BufWk.nBitFld4 );
	IPSSChgEndian16( &BufWk.nBitFld5 );
	for( i=0 ; i<BUTTON_LIBNAME_LENGTH ; i++ ){
		if( BufWk.szLibName[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szLibName[i] );
	}
	for( i=0 ; i<MAX_COMMENT ; i++ ){
		if( BufWk.szComment[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szComment[i] );
	}
	for(i=0;i<4;i++){
		for(j=0;j<2;j++){
			IPSSChgEndian32((long *)&BufWk.dMacro[i][j].ulByteSize);
		}
	}
	IPSSChgEndian16( (short *)&BufWk.wPage );
	IPSSChgEndianAdr( &BufWk.addressRefresh );
	IPSSChgEndian16( &BufWk.nBitFld6 );
	IPSSChgEndianAdr( &BufWk.addressStrColor );
	memcpy( pBuf, &BufWk, sizeof(PANEL_STRING31) );
}
