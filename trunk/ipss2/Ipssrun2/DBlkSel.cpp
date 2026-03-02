// ============================================================================
// @(h) DBlkSel.cpp
/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート
*/

/* XXX */

#include "IPSSCommonInclude.h"
#include "StructDBlockS.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

void cpy_PANEL_DBLOCKS_END( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_DBLOCKS_END pOS9 = (PPANEL_DBLOCKS_END)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->szComment[0], (void *)&pOrg[0], 66 );
	memcpy( (void *)&pOS9->nBlockNo, (void *)&pOrg[66], 2 );
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[68], 2 );
	memcpy( (void *)&pOS9->nBitFldDmy, (void *)&pOrg[70], 2 );
	memcpy( (void *)&pOS9->nSelBarCol, (void *)&pOrg[72], 1 );
	cpy_ADDRESS_NUM( &pOS9->addressWrRecNo, (void *)&pOrg[73] );
	cpy_ADDRESS_NUM( &pOS9->addressWrRecStr, (void *)&pOrg[85] );
	memcpy( (void *)&pOS9->nBitFld2, (void *)&pOrg[97], 2 );
	memcpy( (void *)&pOS9->nBitFld3, (void *)&pOrg[99], 2 );
	memcpy( (void *)&pOS9->wScrollSize, (void *)&pOrg[101], 2 );
	memcpy( (void *)&pOS9->nBitFld4, (void *)&pOrg[103], 2 );
	memcpy( (void *)&pOS9->nBackCol1, (void *)&pOrg[105], 1 );
	cpy_ADDRESS_NUM( &pOS9->addressBackCol, (void *)&pOrg[106] );
	memcpy( (void *)&pOS9->nBitFld5, (void *)&pOrg[118], 2 );
	memcpy( (void *)&pOS9->pCaption, (void *)&pOrg[120], 4 );
	cpy_ADDRESS_NUM( &pOS9->addressCol, (void *)&pOrg[124] );
	memcpy( (void *)&pOS9->wFlickerIndex, (void *)&pOrg[136], 2 );
	cpy_ADDRESS_NUM( &pOS9->addressFlicker, (void *)&pOrg[138] );
	memcpy( (void *)&pOS9->nBitFld6, (void *)&pOrg[150], 2 );
	memcpy( (void *)&pOS9->nBitFld7, (void *)&pOrg[152], 2 );
	memcpy( (void *)&pOS9->bOutlineCol[0], (void *)&pOrg[154], 3 );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlInput, (void *)&pOrg[157] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlDisp, (void *)&pOrg[169] );
	for(short i=0;i<1;i++){
		for(short j=0;j<2;j++ ){
			cpy_IPSS_MACRO( &pOS9->dMacro[i][j], (void *)&pOrg[181+(i*16)+(j*8)] );
		}
	}
	memcpy( (void *)&pOS9->sUseFlag, (void *)&pOrg[197], 2 );
	memcpy( (void *)&pOS9->szLibName[0], (void *)&pOrg[199], 52 );
	memcpy( (void *)&pOS9->dwUserDataSize, (void *)&pOrg[251], 4 );
	memcpy( (void *)&pOS9->pvUserData, (void *)&pOrg[255], 4 );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlValid, (void *)&pOrg[259] );
} /* PANEL_DBLOCKS_END ( Size = 271 ) */

/*********************************************************************/
/* ＳＨ－４用構造体に合わせて取出し */
short get_PANEL_DBLOCKS( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_DBSEL);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_DBSEL,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_DBLOCKS_END( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

/*********************************************************************/
/* エンディアン変換 */
void chg_PANEL_DBLOCKS( void *pBuf )
{
	ASSERT(pBuf != NULL);

	short	i;
	short	j;
	PANEL_DBLOCKS_END		BufWk;
	memcpy( &BufWk, pBuf, sizeof(PARTS_STRUCT) );

	IPSSChgEndian16( &BufWk.nBlockNo );
	IPSSChgEndian16( &BufWk.nBitFld1 );
	IPSSChgEndianAdr( &BufWk.addressWrRecNo );
	IPSSChgEndianAdr( &BufWk.addressWrRecStr );
	IPSSChgEndian16( &BufWk.nBitFld2 );
	IPSSChgEndian16( &BufWk.nBitFld3 );
	IPSSChgEndian16( (short *)&BufWk.wScrollSize );
	IPSSChgEndian16( &BufWk.nBitFld4 );
	IPSSChgEndianAdr( &BufWk.addressBackCol );
	IPSSChgEndian16( &BufWk.nBitFld5 );
	IPSSChgEndianAdr( &BufWk.addressCol );
	IPSSChgEndian16( (short *)&BufWk.wFlickerIndex );
	IPSSChgEndianAdr( &BufWk.addressFlicker );
	IPSSChgEndian16( &BufWk.nBitFld6 );
	IPSSChgEndian16( &BufWk.nBitFld7 );
	IPSSChgEndianAdr( &BufWk.addressCtrlInput );
	IPSSChgEndianAdr( &BufWk.addressCtrlDisp );
	for(i=0;i<MAC_NUM;i++){
		IPSSChgEndian16( &BufWk.sUseFlag[i] );
	}
	IPSSChgEndian32( (long *)&BufWk.dwUserDataSize );
	for( i=0 ; i<BUTTON_LIBNAME_LENGTH ; i++ ){
		if( BufWk.szLibName[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szLibName[i] );
	}
	for( i=0 ; i<MAX_COMMENT ; i++ ){
		if ( BufWk.szComment[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szComment[i] );
	}
	for(i=0;i<MAC_NUM;i++){
		for(j=0;j<2;j++){
			IPSSChgEndian32((long *)&BufWk.dMacro[i][j].ulByteSize);
		}
	}
	IPSSChgEndianAdr( &BufWk.addressCtrlValid );

	memcpy( pBuf, &BufWk, sizeof(PARTS_STRUCT) );
}
