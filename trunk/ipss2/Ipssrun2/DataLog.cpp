// ============================================================================
// @(h) DataLog.cpp
/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート
*/

#include "IPSSCommonInclude.h"
#include "pnltrend.h"
#include "StructDataLog.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/* XXX */

void cpy_PARTS_LGGRAD_END( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PARTS_LGGRAD_END *pOS9 = (PARTS_LGGRAD_END *)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->wDivision, (void *)&pOrg[2], 2 );
	memcpy( (void *)&pOS9->wWidth, (void *)&pOrg[4], 2 );
	memcpy( (void *)&pOS9->wAuxDivision, (void *)&pOrg[6], 2 );
} /* PARTS_LGGRAD_END ( Size = 8 ) */


void cpy_LINE_ATTR_END( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	LINE_ATTR_END *pOS9 = (LINE_ATTR_END *)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->nOffset, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[2], 2 );
	memcpy( (void *)&pOS9->nBitFld2, (void *)&pOrg[4], 2 );
} /* LINE_ATTR_END ( Size = 6 ) */


void cpy_DLOG_OPTION_END( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	DLOG_OPTION_END *pOS9 = (DLOG_OPTION_END *)pTo;
	char *pOrg = (char *)pFrom;
	cpy_ADDRESS_NUM( &pOS9->addressTranTime, (void *)&pOrg[0] );
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[12], 2 );
	cpy_ADDRESS_NUM( &pOS9->addressNumAxisDispMax, (void *)&pOrg[14] );
	cpy_ADDRESS_NUM( &pOS9->addressNumAxisDispMin, (void *)&pOrg[26] );
	cpy_ADDRESS_NUM( &pOS9->addressNumAxisDispHH, (void *)&pOrg[38] );
	cpy_ADDRESS_NUM( &pOS9->addressNumAxisDispLL, (void *)&pOrg[50] );
	for( short i=0 ; i<16 ; i++ ){
		cpy_LINE_ATTR_END( &pOS9->StandLineProp[i], (void *)&pOrg[62+(i*6)] );
	}
	cpy_LINE_ATTR_END( &pOS9->LevelLineProp, (void *)&pOrg[158] );
	memcpy( (void *)&pOS9->nBitFld2, (void *)&pOrg[168], 2 );
	cpy_ADDRESS_NUM( &pOS9->addressNumAxisScroll, (void *)&pOrg[170] );
} /* DLOG_OPTION_END ( Size = 182 ) */


void cpy_PANEL_DATALOG_END( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_DATALOG_END pOS9 = (PPANEL_DATALOG_END)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->szComment[0], (void *)&pOrg[0], 66 );
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[66], 2 );
	for( short i=0 ; i<2 ; i++ ){
		cpy_PARTS_LGGRAD_END( &pOS9->lggrad[i], (void *)&pOrg[68+(i*8)] );
	}
	cpy_ADDRESS_NUM( &pOS9->addressRefresh, (void *)&pOrg[84] );
	cpy_ADDRESS_NUM( &pOS9->addressDispPos, (void *)&pOrg[96] );
	memcpy( (void *)&pOS9->nBitFld2, (void *)&pOrg[108], 2 );
	memcpy( (void *)&pOS9->nLangNo, (void *)&pOrg[110], 2 );
	memcpy( (void *)&pOS9->pDateFormat, (void *)&pOrg[112], 4 );
	memcpy( (void *)&pOS9->pTimeFormat, (void *)&pOrg[116], 4 );
	memcpy( (void *)&pOS9->bCursorCol, (void *)&pOrg[120], 1 );
	memcpy( (void *)&pOS9->bGroupNo, (void *)&pOrg[121], 1 );
	memcpy( (void *)&pOS9->pCaption, (void *)&pOrg[122], 4 );
	cpy_ADDRESS_NUM( &pOS9->addressTranDev, (void *)&pOrg[126] );
	cpy_ADDRESS_NUM( &pOS9->addressBitDev, (void *)&pOrg[138] );
	cpy_ADDRESS_NUM( &pOS9->addressDispTime, (void *)&pOrg[150] );
	for( short i=0 ; i<16 ; i++ ){
		cpy_LINE_ATTR_END( &pOS9->LineProp[i], (void *)&pOrg[162+(i*6)] );
	}
	memcpy( (void *)&pOS9->nBitFld3, (void *)&pOrg[258], 2 );
	memcpy( (void *)&pOS9->nIconSizeW, (void *)&pOrg[260], 2 );
	memcpy( (void *)&pOS9->nIconSizeH, (void *)&pOrg[262], 2 );
	memcpy( (void *)&pOS9->nScrollValue, (void *)&pOrg[264], 2 );
	memcpy( (void *)&pOS9->nScrollRange, (void *)&pOrg[266], 2 );
	memcpy( (void *)&pOS9->nWidthSize, (void *)&pOrg[268], 2 );
	memcpy( (void *)&pOS9->nHeightSize, (void *)&pOrg[270], 2 );
	memcpy( (void *)&pOS9->wReserve, (void *)&pOrg[272], 2 );
	memcpy( (void *)&pOS9->nBitFld4, (void *)&pOrg[274], 2 );
	memcpy( (void *)&pOS9->nBackCol, (void *)&pOrg[276], 1 );
	cpy_ADDRESS_NUM( &pOS9->addressBackCol, (void *)&pOrg[277] );
	memcpy( (void *)&pOS9->bOutlineCol[0], (void *)&pOrg[289], 3 );
	memcpy( (void *)&pOS9->wFlickerIndex, (void *)&pOrg[292], 2 );
	cpy_ADDRESS_NUM( &pOS9->addressFlicker, (void *)&pOrg[294] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlInput, (void *)&pOrg[306] );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlDisp, (void *)&pOrg[318] );
	memcpy( (void *)&pOS9->szLibName[0], (void *)&pOrg[330], 52 );
	memcpy( (void *)&pOS9->dwUserDataSize, (void *)&pOrg[382], 4 );
	memcpy( (void *)&pOS9->pvUserData, (void *)&pOrg[386], 4 );
	cpy_ADDRESS_NUM( &pOS9->addressCtrlValid, (void *)&pOrg[390] );
} /* PANEL_DATALOG_END ( Size = 402 ) */

/*********************************************************************/
/* ＳＨ－４用構造体に合わせて取出し */
short get_PANEL_DATALOG( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_DATALOG);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_DATALOG,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_DATALOG_END( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

/* オプション情報取り出し */
short get_DLOG_OPTION( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_DLOG_OPTION);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_DLOG_OPTION,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_DLOG_OPTION_END( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

/*********************************************************************/
/* エンディアン変換 */
void chg_PANEL_DATALOG( void *pBuf )
{
	ASSERT(pBuf != NULL);

	short	i;
	PANEL_DATALOG_END		BufWk;
	memcpy( &BufWk, pBuf, sizeof(PARTS_STRUCT) );
	IPSSChgEndian16( &BufWk.nBitFld1 );
	for( i=0 ; i<2 ; i++ ){
		IPSSChgEndian16( (short *)&BufWk.lggrad[i].nBitFld1 );
		IPSSChgEndian16( (short *)&BufWk.lggrad[i].wDivision );
		IPSSChgEndian16( (short *)&BufWk.lggrad[i].wWidth );
		IPSSChgEndian16( (short *)&BufWk.lggrad[i].wAuxDivision );
	}
	IPSSChgEndianAdr( &BufWk.addressRefresh );
	IPSSChgEndianAdr( &BufWk.addressDispPos );
	IPSSChgEndian16( &BufWk.nBitFld2 );
	IPSSChgEndian16( (short *)&BufWk.nLangNo );
	IPSSChgEndianAdr( &BufWk.addressTranDev );
	IPSSChgEndianAdr( &BufWk.addressBitDev );
	IPSSChgEndianAdr( &BufWk.addressDispTime );
	for( i=0 ; i<DLOG_ADDRESS_MAX ; i++ ){
		IPSSChgEndian16( (short *)&BufWk.LineProp[i].nOffset );
		IPSSChgEndian16( (short *)&BufWk.LineProp[i].nBitFld1 );
		IPSSChgEndian16( (short *)&BufWk.LineProp[i].nBitFld2 );
	}
	IPSSChgEndian16( &BufWk.nBitFld3 );
	IPSSChgEndian16( (short *)&BufWk.nIconSizeW );
	IPSSChgEndian16( (short *)&BufWk.nIconSizeH );
	IPSSChgEndian16( &BufWk.nScrollValue );
	IPSSChgEndian16( &BufWk.nScrollRange );
	IPSSChgEndian16( &BufWk.nWidthSize );
	IPSSChgEndian16( &BufWk.nHeightSize );
	IPSSChgEndian16( (short *)&BufWk.wReserve );
	IPSSChgEndian16( &BufWk.nBitFld4 );
	IPSSChgEndianAdr( &BufWk.addressBackCol );
	IPSSChgEndian16( (short *)&BufWk.wFlickerIndex );
	IPSSChgEndianAdr( &BufWk.addressFlicker );
	IPSSChgEndianAdr( &BufWk.addressCtrlInput );
	IPSSChgEndianAdr( &BufWk.addressCtrlDisp );
	IPSSChgEndian32( (long *)&BufWk.dwUserDataSize );
	for( i=0 ; i<BUTTON_LIBNAME_LENGTH ; i++ ){
		if( BufWk.szLibName[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szLibName[i] );
	}
	for( i=0 ; i<MAX_COMMENT ; i++ ){
		if ( BufWk.szComment[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szComment[i] );
	}
	IPSSChgEndianAdr( &BufWk.addressCtrlValid );
	memcpy( pBuf, &BufWk, sizeof(PARTS_STRUCT) );
}

/* オプション情報エンディアン変換 */
void chg_DLOG_OPTION( void *pBuf )
{
	ASSERT(pBuf != NULL);

	short	i;
	DLOG_OPTION_END		BufWk;
	memcpy( &BufWk, pBuf, sizeof(DLOG_OPTION_END) );
	IPSSChgEndianAdr( &BufWk.addressTranTime );
	IPSSChgEndian16( &BufWk.nBitFld1 );
	IPSSChgEndianAdr( &BufWk.addressNumAxisDispMax );
	IPSSChgEndianAdr( &BufWk.addressNumAxisDispMin );
	IPSSChgEndianAdr( &BufWk.addressNumAxisDispHH );
	IPSSChgEndianAdr( &BufWk.addressNumAxisDispLL );
	for( i=0 ; i<DLOG_ADDRESS_MAX ; i++ ){
		IPSSChgEndian16( (short *)&BufWk.StandLineProp[i].nOffset );
		IPSSChgEndian16( (short *)&BufWk.StandLineProp[i].nBitFld1 );
		IPSSChgEndian16( (short *)&BufWk.StandLineProp[i].nBitFld2 );
	}
	IPSSChgEndian16( (short *)&BufWk.LevelLineProp.nOffset );
	IPSSChgEndian16( (short *)&BufWk.LevelLineProp.nBitFld1 );
	IPSSChgEndian16( (short *)&BufWk.LevelLineProp.nBitFld2 );
	IPSSChgEndian16( &BufWk.nBitFld2 );
	IPSSChgEndianAdr( &BufWk.addressNumAxisScroll );
	memcpy( pBuf, &BufWk, sizeof(DLOG_OPTION_END) );
}
