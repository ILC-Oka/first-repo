// ============================================================================
// @(h) PnlTrend.cpp
/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート
*/

/* XXX */

#include "IPSSCommonInclude.h"
#include "pnltrend.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/***************************************************************************/
void cpy_PANEL_DLOG_SET( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_DLOG_SET pOS9 = (PPANEL_DLOG_SET)pTo;
	char *pOrg = (char *)pFrom;

	memcpy( (void *)pOS9, (void *)&pOrg[0], 2 );	/* BitField */
	cpy_ADDRESS_NUM( &pOS9->addressLog, (void *)&pOrg[2] );
	cpy_ADDRESS_NUM( &pOS9->addressMax, (void *)&pOrg[14] );
	cpy_ADDRESS_NUM( &pOS9->addressMin, (void *)&pOrg[26] );
} /* PANEL_DLOG_SET ( Size = 38 ) */


void cpy_PANEL_DLOG_ITEM_V5( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_DLOG_ITEM pOS9 = (PPANEL_DLOG_ITEM)pTo;
	char *pOrg = (char *)pFrom;

	memcpy( (void *)pOS9, (void *)&pOrg[0], 2 );	/* BitField */
	memcpy( (void *)&pOS9->lInterval, (void *)&pOrg[2], 4 );
	memcpy( (void *)&pOS9->lDispCnt, (void *)&pOrg[6], 4 );
	cpy_ADDRESS_NUM( &pOS9->addressTrigger, (void *)&pOrg[10] );
	memcpy( (void *)&pOS9->szTitle[0], (void *)&pOrg[22], 66 );
	for( short i=0 ; i<16 ; i++ ){
		cpy_PANEL_DLOG_SET( &pOS9->data[i], (void *)&pOrg[88+(i*38)] );
	}
} /* PANEL_DLOG_ITEM_V5 ( Size = 696 ) */

void cpy_PANEL_DLOG_ITEM( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_DLOG_ITEM pOS9 = (PPANEL_DLOG_ITEM)pTo;
	char *pOrg = (char *)pFrom;

	memcpy( (void *)pOS9, (void *)&pOrg[0], 2 );	/* BitField */
	memcpy( (void *)&pOS9->lInterval, (void *)&pOrg[2], 4 );
	memcpy( (void *)&pOS9->lDispCnt, (void *)&pOrg[6], 4 );
	cpy_ADDRESS_NUM( &pOS9->addressTrigger, (void *)&pOrg[10] );
	memcpy( (void *)&pOS9->szTitle[0], (void *)&pOrg[22], 66 );
	for( short i=0 ; i<16 ; i++ ){
		cpy_PANEL_DLOG_SET( &pOS9->data[i], (void *)&pOrg[88+(i*38)] );
	}
	cpy_ADDRESS_NUM( &pOS9->addressTiming, (void *)&pOrg[696] );
	memcpy( (void *)&pOS9->lMonCnt, (void *)&pOrg[708], 4 );
	memcpy( (void *)&pOS9->nFileNameSize, (void *)&pOrg[712], 2 );
} /* PANEL_DLOG_ITEM ( Size = 718 ) */


void cpy_PANEL_DLOG( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_DLOG pOS9 = (PPANEL_DLOG)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->wVersion, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->lItemNum, (void *)&pOrg[2], 4 );
} /* PANEL_DLOG ( Size = 6 ) */


void cpy_PANEL_DLOG_SUB_HEAD( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_DLOG_SUB_HEAD pOS9 = (PPANEL_DLOG_SUB_HEAD)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->lSize, (void *)&pOrg[0], 4 );
	memcpy( (void *)&pOS9->nGroup, (void *)&pOrg[4], 2 );
	memcpy( (void *)&pOS9->nAddressCnt, (void *)&pOrg[6], 2 );
	memcpy( (void *)&pOS9->lLogCnt, (void *)&pOrg[8], 4 );
} /* PANEL_DLOG_SUB_HEAD ( Size = 12 ) */

/*********************************************************************/
/* ＳＨ－４用構造体に合わせて取出し */
short get_PANEL_DLOG( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_DLOG);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_DLOG,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_DLOG( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

short get_PANEL_DLOG_ITEM_V5( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_DLOG_ITEM_V5);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_DLOG_ITEM_V5,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_DLOG_ITEM_V5( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

short get_PANEL_DLOG_ITEM( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_DLOG_ITEM);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_DLOG_ITEM,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_DLOG_ITEM( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

/*********************************************************************/
/* エンディアン変換 */
void chg_PANEL_DLOG( void *pBuf )
{
	ASSERT(pBuf != NULL);

	PANEL_DLOG	BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_DLOG) );
	IPSSChgEndian16( (short *)&BufWk.wVersion );
	IPSSChgEndian32( (long *)&BufWk.lItemNum );
	memcpy( pBuf, &BufWk, sizeof(PANEL_DLOG) );
}

void chg_PANEL_DLOG_ITEM_V5( void *pBuf )
{
	ASSERT(pBuf != NULL);

	short	i;
	PANEL_DLOG_ITEM_V5	BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_DLOG_ITEM_V5) );

	IPSSChgEndian16( (short *)&BufWk );
	IPSSChgEndian32( (long *)&BufWk.lInterval );
	IPSSChgEndian32( (long *)&BufWk.lDispCnt );
	IPSSChgEndianAdr( &BufWk.addressTrigger );
	for( i=0 ; i<DLOG_GROUP_NAME_LEN ; i++ ){
		if( BufWk.szTitle[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szTitle[i] );
	}
	for( i=0 ; i<DLOG_ADDRESS_MAX ; i++ ){
		IPSSChgEndian16( (short *)&BufWk.data[i] );
		IPSSChgEndianAdr( &BufWk.data[i].addressLog );
		IPSSChgEndianAdr( &BufWk.data[i].addressMax );
		IPSSChgEndianAdr( &BufWk.data[i].addressMin );
	}
	memcpy( pBuf, &BufWk, sizeof(PANEL_DLOG_ITEM_V5) );
}

void chg_PANEL_DLOG_ITEM( void *pBuf )
{
	if( pBuf == NULL ){ return; }

	short	i;
	PANEL_DLOG_ITEM	BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_DLOG_ITEM) );

	chg_PANEL_DLOG_ITEM_V5( (void *)&BufWk );
	IPSSChgEndianAdr( &BufWk.addressTiming );
	IPSSChgEndian32( (long *)&BufWk.lMonCnt );
	IPSSChgEndian16( (short *)&BufWk.nFileNameSize );

	memcpy( pBuf, &BufWk, sizeof(PANEL_DLOG_ITEM) );
}
