// ============================================================================
// @(h) LineDraw.cpp
/*
	INTACORE
		構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート
*/

#include "IPSSCommonInclude.h"
#include "StructLineDraw.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


//////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_LINE_DRAW（連続線描画部品のデータコピー）\n
*
* @param	void	*pTo		O : コピー先
* @param	void	*pFrom		I : コピー元
* @param	WORD	wStructSize	I : コピーデータサイズ
*
* @return	無し
*
* @note NSV62で新規作成
*/
static void cpy_PANEL_LINE_DRAW( void *pTo, void *pFrom, WORD wStructSize )
{
	if( (pTo==NULL) || (pFrom==NULL) ){ return; }

	PPANEL_LINE_DRAW pOS9 = (PPANEL_LINE_DRAW)pTo;
	char *pOrg = (char *)pFrom;
	pOS9->wStructSize = wStructSize;
#if 1
	memcpy( (void *)&pOS9->szComment[0], (void *)&pOrg[2], 78 );
#else
	memcpy( (void *)&pOS9->szComment[0], (void *)&pOrg[2], 66 );
	memcpy( (void *)&pOS9->ucShapeType, (void *)&pOrg[68], 1 );
	memcpy( (void *)&pOS9->ucLineWidthr, (void *)&pOrg[69], 1 );
	memcpy( (void *)&pOS9->ucLineType, (void *)&pOrg[70], 1 );
	memcpy( (void *)&pOS9->ucValidUse, (void *)&pOrg[71], 1 );
	memcpy( (void *)&pOS9->nCnt, (void *)&pOrg[72], 2 );
	memcpy( (void *)&pOS9->ucPosMagniType, (void *)&pOrg[74], 1 );
	memcpy( (void *)&pOS9->ucLenMagniType, (void *)&pOrg[75], 1 );
	memcpy( (void *)&pOS9->wPosMagnification, (void *)&pOrg[76], 2 );
	memcpy( (void *)&pOS9->wLenMagnification, (void *)&pOrg[78], 2 );
#endif
	cpy_ADDRESS_NUM( &pOS9->addrLineColor,  (void *)&pOrg[80] );
	cpy_ADDRESS_NUM( &pOS9->addrPointValid, (void *)&pOrg[92] );
	cpy_ADDRESS_NUM( &pOS9->addrFirstPoint, (void *)&pOrg[104] );
	return;
} /* PANEL_LINE_DRAW ( Size = 116 ) */

//////////////////////////////////////////////////////////////////////////////
/**
* get_PANEL_LINE_DRAW（読み込み先構造体に合わせてファイルから読出す）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note NSV62で新規作成
*/
short get_PANEL_LINE_DRAW( void *pTo, FILE *fp )
{
	char *pOrg;
	WORD wStructSize;

	if ( IPSSfread_sh(&wStructSize,sizeof(WORD),1,fp) != 1 ){
		return( -2 );
	}
#ifdef CPU_BIGEND
	IPSSChgEndian16( (short *)&wStructSize );
#endif

	pOrg = (char *)calloc(1,wStructSize);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(&pOrg[2],wStructSize-sizeof(WORD),1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_LINE_DRAW( (void *)pTo, (void *)pOrg, wStructSize );

	free( pOrg );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* chg_PANEL_LINE_DRAW（エンディアン変換処理）\n
*
* @param	void	*pBuf		I/O : 変更する構造体のバッファ
*
* @return	無し
*
* @note NSV62で新規作成
*/
void chg_PANEL_LINE_DRAW( void *pBuf )
{
	PANEL_LINE_DRAW		BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_LINE_DRAW) );
	IPSSChgEndian16( &BufWk.nCnt );
	IPSSChgEndian16( (short *)&BufWk.wPosMagnification );
	IPSSChgEndian16( (short *)&BufWk.wLenMagnification );
	IPSSChgEndianAdr( &BufWk.addrLineColor );
	IPSSChgEndianAdr( &BufWk.addrPointValid );
	IPSSChgEndianAdr( &BufWk.addrFirstPoint );
	memcpy( pBuf, &BufWk, sizeof(PANEL_LINE_DRAW) );
	return;
}
