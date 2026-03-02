// ============================================================================
// @(h) VideoOM.cpp
/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート
*/

#include "IPSSCommonInclude.h"
#include "StructVideo.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


void cpy_PANEL_VIDEO_OM_END( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	PPANEL_VIDEO_OM pOS9 = (PPANEL_VIDEO_OM)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->szComment[0], (void *)&pOrg[0], 102 );
} /* PANEL_VIDEO_OM_END ( Size = 102 ) */

/*********************************************************************/
/* ＳＨ－４用構造体に合わせて取出し */
short get_PANEL_VIDEO_OM( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_VIDEO_OM);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_VIDEO_OM,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_VIDEO_OM_END( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

/*********************************************************************/
/* エンディアン変換 */
void chg_PANEL_VIDEO_OM( void *pBuf )
{
	ASSERT(pBuf != NULL);

	short	i;
	PANEL_VIDEO_OM_END		BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_VIDEO_OM) );
	for( i=0 ; i<MAX_COMMENT ; i++ ){
		if ( BufWk.szComment[i] == 0x0000 ) break;
		IPSSChgEndian16( (short *)&BufWk.szComment[i] );
	}
	IPSSChgEndian16( &BufWk.nBitFld1 );
	IPSSChgEndian16( &BufWk.nPos1ch );
	IPSSChgEndian16( &BufWk.nPos2ch );
	IPSSChgEndian16( &BufWk.nPos3ch );
	IPSSChgEndian16( &BufWk.nPos4ch );
	IPSSChgEndian16( &BufWk.nLineOutCol );
	IPSSChgEndian16( &BufWk.nXpos1ch );
	IPSSChgEndian16( &BufWk.nYpos1ch );
	IPSSChgEndian16( &BufWk.nXpos2ch );
	IPSSChgEndian16( &BufWk.nYpos2ch );
	IPSSChgEndian16( &BufWk.nXpos3ch );
	IPSSChgEndian16( &BufWk.nYpos3ch );
	IPSSChgEndian16( &BufWk.nXpos4ch );
	IPSSChgEndian16( &BufWk.nYpos4ch );
	for( i=0 ; i<4 ; i++ ){
		IPSSChgEndian16( (short *)&BufWk.nSpaceLine[i] );
	}
	memcpy( pBuf, &BufWk, sizeof(PANEL_VIDEO_OM) );
}
