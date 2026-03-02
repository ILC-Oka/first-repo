// ============================================================================
// @(h) DBlkTbl.cpp
/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート
*/

/* XXX */

#include "IPSSCommonInclude.h"
#include "StructDBlock.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


void cpy_PANEL_CAPTION_FIELD( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_CAPTION_FIELD pOS9 = (PPANEL_CAPTION_FIELD)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->nStrlen, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->pszCaption[0], (void *)&pOrg[2], 66 );
	memcpy( (void *)&pOS9->nCaptionAlign, (void *)&pOrg[68], 2 );
	memcpy( (void *)&pOS9->nCaptionWidth, (void *)&pOrg[70], 2 );
	memcpy( (void *)&pOS9->nCaptionOffset, (void *)&pOrg[72], 2 );
	cpy_PANEL_FONT( &pOS9->font, (void *)&pOrg[74] );
} /* PANEL_CAPTION_FIELD ( Size = 146 ) */

void cpy_DBLOCK_FIELD_LANG( void *pTo, void *pFrom )
{
	PDBLOCK_FIELD_LANG pOS9 = (PDBLOCK_FIELD_LANG)pTo;
	char *pOrg = (char *)pFrom;
	for( short i=0 ; i<40 ; i++ ){
		cpy_PANEL_CAPTION_FIELD( &pOS9->type3d[i], (void *)&pOrg[4+(i*146)] );
	}
} /* DBLOCK_FIELD_LANG ( Size =  ) */


void cpy_PANEL_DBLOCKT_END( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_DBLOCKT_END pOS9 = (PPANEL_DBLOCKT_END)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->szComment[0], (void *)&pOrg[0], 66 );
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[66], 34 );
	cpy_ADDRESS_NUM( &pOS9->addressCol, (void *)&pOrg[100] );
	memcpy( (void *)&pOS9->wFlickerIndex, (void *)&pOrg[112], 2 );
	cpy_ADDRESS_NUM( &pOS9->addressFlicker, (void *)&pOrg[114] );
	memcpy( (void *)&pOS9->nBitFld9, (void *)&pOrg[126], 2 );
	memcpy( (void *)&pOS9->wMsgID, (void *)&pOrg[128], 2 );
	cpy_ADDRESS_NUM( &pOS9->addressNotice, (void *)&pOrg[130] );
	memcpy( (void *)&pOS9->nBitFld10, (void *)&pOrg[142], 2 );
	memcpy( (void *)&pOS9->nBitFld11, (void *)&pOrg[144], 2 );
	memcpy( (void *)&pOS9->bOutlineCol[0], (void *)&pOrg[146], 3 );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlInput, (void *)&pOrg[149] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlDisp, (void *)&pOrg[161] );
	for(short i=0;i<4;i++){
		for(short j=0;j<2;j++ ){
			cpy_IPSS_MACRO( &pOS9->dMacro[i][j], (void *)&pOrg[173+(i*16)+(j*8)] );
		}
	}
	memcpy( (void *)&pOS9->sUseFlag[0], (void *)&pOrg[237], 8 );
	memcpy( (void *)&pOS9->ppFieldAttributes, (void *)&pOrg[245], 4 );
	memcpy( (void *)&pOS9->ppFieldAttributes3d, (void *)&pOrg[249], 4 );
	memcpy( (void *)&pOS9->szLibName[0], (void *)&pOrg[253], 52 );
	memcpy( (void *)&pOS9->dwUserDataSize, (void *)&pOrg[305], 4 );
	memcpy( (void *)&pOS9->pvUserData, (void *)&pOrg[309], 4 );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlValid, (void *)&pOrg[313] );
} /* PANEL_DBLOCKT_END ( Size = 325 ) */
//[NSV3 Porting]: Endianess handled for Big Endian copy
static void cpy_PANEL_DBLOCKT_END_dmy( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);
	char *pOrg = (char *)pFrom;
	char *pOS9 = (char *)pTo;
	memcpy((void *)&pOS9[0], (void *)&pOrg[0], 66);
	memcpy((void *)&pOS9[66], (void *)&pOrg[66], 11);
	memcpy((void *)&pOS9[77], (void *)&pOrg[78], 2);		//[NSV3 Porting]: handling for vertical scroll of specific lines
	memcpy((void *)&pOS9[79], (void *)&pOrg[80], 3);
	memcpy((void *)&pOS9[82], (void *)&pOrg[84], 2);		//[NSV3 Porting]: handling for horizontal scroll of specific lines
	memcpy((void *)&pOS9[84], (void *)&pOrg[86], 241);
} /* PANEL_DBLOCKT_END ( Size = 325 ) */
/*********************************************************************/
/* ＳＨ－４用構造体に合わせて取出し */
short get_PANEL_CAPTION_FIELD( void *pTo, short nCnt, FILE *fp )
{
	short i;
	char *pOrg;
	PPANEL_CAPTION_FIELD pToWk = (PPANEL_CAPTION_FIELD)pTo;
	pOrg = (char *)calloc(1,(SZ_PANEL_CAPTION_FIELD * nCnt));
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_CAPTION_FIELD * nCnt,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	for( i=0 ; i<nCnt ; i++ ){
		cpy_PANEL_CAPTION_FIELD( (void *)&pToWk[i], (void *)&pOrg[SZ_PANEL_CAPTION_FIELD*i] );
	}

	free( pOrg );
	return( 1 );
}

short get_PANEL_DBLOCKT( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_DBTBL);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_DBTBL,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	//cpy_PANEL_DBLOCKT_END( (void *)pTo, (void *)pOrg );
	cpy_PANEL_DBLOCKT_END_dmy( (void *)pTo, (void *)pOrg ); //[NSV3 Porting]: Endianess handled for Big Endian copy

	free( pOrg );
	return( 1 );
}

/*********************************************************************/
/* エンディアン変換 */
void chg_PANEL_CAPTION_FIELD( void *pBuf )
{
	ASSERT(pBuf != NULL);

	short	i;
	short	j;
	PANEL_CAPTION_FIELD		BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_CAPTION_FIELD) );
	IPSSChgEndian16( (short *)&BufWk.nStrlen );
	for( i=0 ; i<DBLOCK_FIELD_NAME_LEN ; i++ ){
		if( BufWk.pszCaption[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.pszCaption[i] );
	}
	IPSSChgEndian16( (short *)&BufWk.nCaptionAlign );
	IPSSChgEndian16( (short *)&BufWk.nCaptionWidth );
	IPSSChgEndian16( (short *)&BufWk.nCaptionOffset );
	chg_PANEL_FONT( &BufWk.font );
	memcpy( pBuf, &BufWk, sizeof(PANEL_CAPTION_FIELD) );
}

void chg_PANEL_DBLOCKT( void *pBuf )
{
	ASSERT(pBuf != NULL);

	short	i;
	short	j;
	PANEL_DBLOCKT_END		BufWk;
	memcpy( &BufWk, pBuf, sizeof(PARTS_STRUCT) );

	IPSSChgEndian16( &BufWk.nBitFld1 );
	IPSSChgEndian16( &BufWk.nBitFld2 );
	IPSSChgEndian16( (short *)&BufWk.nField );
	IPSSChgEndian16( (short *)&BufWk.nFieldLf );
	IPSSChgEndian16( &BufWk.nBitFld3 );
	IPSSChgEndian16( &BufWk.nBitFld4 );
	IPSSChgEndian16( (short *)&BufWk.wScrollSize );
	IPSSChgEndian16( &BufWk.nBitFld5 );
	IPSSChgEndian16( &BufWk.nBitFld6 );
	IPSSChgEndian16( (short *)&BufWk.wScrollSize2 );
	IPSSChgEndian16( &BufWk.nBitFld7 );
	IPSSChgEndian16( &BufWk.nBitFld8 );
	IPSSChgEndianAdr( &BufWk.addressCol );
	IPSSChgEndian16( (short *)&BufWk.wFlickerIndex );
	IPSSChgEndianAdr( &BufWk.addressFlicker );
	IPSSChgEndian16( &BufWk.nBitFld9 );
	IPSSChgEndian16( (short *)&BufWk.wMsgID );
	IPSSChgEndianAdr( &BufWk.addressNotice );
	IPSSChgEndian16( &BufWk.nBitFld10 );
	IPSSChgEndian16( &BufWk.nBitFld11 );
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
