// ============================================================================
// @(h) Contents.cpp
/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート
*/

/* XXX */

#include "IPSSCommonInclude.h"
#include "StructContents.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#ifdef _LINUX
/**
 * マルチコンテンツ部品情報構造体のコピー処理 
 * @param	void*	pTo \n
 *				O : コピー先 \n
 * @param	void*	pFrom \n
 *				I : コピー元 \n
 * @return	NONE \n
 * @todo1.	2007.02.08 [NSV700] 新規作成 \n
 */
void cpy_PANEL_MULTICONTENTS_PARTS( void *pTo, void *pFrom )
{
	char *pOrg = NULL;
	PPANEL_MULTICONTENTS_PARTS_END pOS9 = NULL;

	pOS9 = (PPANEL_MULTICONTENTS_PARTS_END)pTo;
	pOrg = (char *)pFrom;
	
	memcpy( (void *)&pOS9->wStructSize, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->szComment[0], (void *)&pOrg[2], 66 );
	memcpy( (void *)&pOS9->szLibName[0], (void *)&pOrg[68], 52 );
	memcpy( (void *)&pOS9->dwUserDataSize, (void *)&pOrg[120], 4 );
	memcpy( (void *)&pOS9->pvUserData, (void *)&pOrg[124], 4 );
	memcpy( (void *)&pOS9->wRelationNum, (void *)&pOrg[128], 2 );
	memcpy( (void *)&pOS9->wBackColorNum, (void *)&pOrg[130], 2 );
	memcpy( (void *)&pOS9->wFontNum, (void *)&pOrg[132], 2 );
	memcpy( (void *)&pOS9->wContentsNum, (void *)&pOrg[134], 2 );
	memcpy( (void *)&pOS9->wDispType, (void *)&pOrg[136], 2 );
	memcpy( (void *)&pOS9->wPage, (void *)&pOrg[138], 2 );
	memcpy( (void *)&pOS9->wVScrollValue, (void *)&pOrg[140], 2 );
	memcpy( (void *)&pOS9->wHScrollValue, (void *)&pOrg[142], 2 );
	memcpy( (void *)&pOS9->wVScrollHeight, (void *)&pOrg[144], 2 );
	memcpy( (void *)&pOS9->wVScrollWidth, (void *)&pOrg[146], 2 );
	memcpy( (void *)&pOS9->wHScrollHeight, (void *)&pOrg[148], 2 );
	memcpy( (void *)&pOS9->wHScrollWidth, (void *)&pOrg[150], 2 );
	memcpy( (void *)&pOS9->wOutlineCol[0], (void *)&pOrg[152], 6 );
	memcpy( (void *)&pOS9->wFlickerIndex, (void *)&pOrg[158], 2 );
	
	cpy_ADDRESS_NUM( &pOS9->addrFrame, (void *)&pOrg[160] );
	cpy_ADDRESS_NUM( &pOS9->addrFlicker, (void *)&pOrg[172] );
	cpy_ADDRESS_NUM( &pOS9->addrCtrlDisp, (void *)&pOrg[184] );

	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[196], 2 );
	memcpy( (void *)&pOS9->nBitFld2, (void *)&pOrg[198], 2 );

	memcpy( (void *)&pOS9->ppnlRelation, (void *)&pOrg[200], 4 );
	memcpy( (void *)&pOS9->ppnlBackColor, (void *)&pOrg[204], 4 );
	memcpy( (void *)&pOS9->ppnlCaption, (void *)&pOrg[208], 4 );
}

/**
 * マルチコンテンツ部品情報構造体の読出処理
 * @param	void*	pTo \n
 *				O : 読み込み先 \n
 * @param	FILE*	fp \n
 *				I : ファイルポインタ \n
 * @return	short \n
 *				1 : 正常終了 \n
 *				-1: メモリ不足 \n
 *				-2: 読出失敗 \n
 * @todo1.	2007.02.08 [NSV700] 新規作成 \n
 */
short get_PANEL_MULTICONTENTS_PARTS( void *pTo, FILE *fp )
{
	char *pOrg = NULL;

	pOrg = (char *)calloc(1,SZ_PANEL_MULTICONTENTS_PARTS);
	if(NULL == pOrg)
	{
		return -1;
	}

	if ( IPSSfread_sh(pOrg, SZ_PANEL_MULTICONTENTS_PARTS, 1, fp) != 1 )
	{
		free(pOrg);
		return -2;
	}

	cpy_PANEL_MULTICONTENTS_PARTS( (void *)pTo, (void *)pOrg );

	free( pOrg );
	pOrg = NULL;

	return 1;
}

/**
 * マルチコンテンツ部品情報構造体のエンディアン変換処理 
 * @param	void*	pBuf \n
 *				I/O : 変換対象 \n
 * @return	NONE \n
 * @todo1.	2007.02.08 [NSV700] 新規作成 \n
 */
void chg_PANEL_MULTICONTENTS_PARTS( void *pBuf )
{
	ASSERT(NULL != pBuf);

	PANEL_MULTICONTENTS_PARTS_END	bufWork;
	short i =0;
	
	memcpy( &bufWork, pBuf, sizeof(PANEL_MULTICONTENTS_PARTS) );

	IPSSChgEndian16( (short *)&bufWork.wStructSize );
	
	for( i=0 ; i<MAX_COMMENT ; i++ )
	{
		IPSSChgEndian16( (short *)&bufWork.szComment[i] );
	}
	
	for( i=0 ; i<BUTTON_LIBNAME_LENGTH ; i++ )
	{
		IPSSChgEndian16( (short *)&bufWork.szLibName[i] );
	}
	
	IPSSChgEndian32( (long *)&bufWork.dwUserDataSize );
	
	IPSSChgEndian16( (short *)&bufWork.wRelationNum );
	IPSSChgEndian16( (short *)&bufWork.wBackColorNum );
	IPSSChgEndian16( (short *)&bufWork.wFontNum );
	IPSSChgEndian16( (short *)&bufWork.wContentsNum );
	IPSSChgEndian16( (short *)&bufWork.wDispType );
	IPSSChgEndian16( (short *)&bufWork.wPage );
	IPSSChgEndian16( (short *)&bufWork.wVScrollValue );
	IPSSChgEndian16( (short *)&bufWork.wHScrollValue );
	IPSSChgEndian16( (short *)&bufWork.wVScrollHeight );
	IPSSChgEndian16( (short *)&bufWork.wVScrollWidth );
	IPSSChgEndian16( (short *)&bufWork.wHScrollHeight );
	IPSSChgEndian16( (short *)&bufWork.wHScrollWidth );
	IPSSChgEndian16( (short *)&bufWork.wFlickerIndex );

	for( i=0 ; i<3 ; i++ )
	{
		IPSSChgEndian16( (short *)&bufWork.wOutlineCol[i] );
	}
	
	IPSSChgEndianAdr( &bufWork.addrFrame );
	IPSSChgEndianAdr( &bufWork.addrFlicker );
	IPSSChgEndianAdr( &bufWork.addrCtrlDisp );

	IPSSChgEndian16( (short *)&bufWork.nBitFld1 );
	IPSSChgEndian16( (short *)&bufWork.nBitFld2 );

	memcpy( pBuf, &bufWork, sizeof(PANEL_MULTICONTENTS_PARTS) );
}

/**
 * コンテンツ関連情報構造体のコピー処理 
 * @param	void*	pTo \n
 *				O : コピー先 \n
 * @param	void*	pFrom \n
 *				I : コピー元 \n
 * @return	NONE \n
 * @todo1.	2007.02.08 [NSV700] 新規作成 \n
 */
void cpy_PANEL_CONTENTS_RELATION( void *pTo, void *pFrom )
{
	char *pOrg = NULL;
	PPANEL_CONTENTS_RELATION pOS9 = NULL;

	pOS9 = (PPANEL_CONTENTS_RELATION)pTo;
	pOrg = (char *)pFrom;

	memcpy( (void *)&pOS9->wContents, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->wIndex, (void *)&pOrg[2], 2 );
}

/**
 * コンテンツ関連情報構造体の読出処理
 * @param	void*	pTo \n
 *				O : 読み込み先 \n
 * @param	FILE*	fp \n
 *				I : ファイルポインタ \n
 * @return	short \n
 *				1 : 正常終了 \n
 *				-1: メモリ不足 \n
 *				-2: 読出失敗 \n
 * @todo1.	2007.02.08 [NSV700] 新規作成 \n
 */
short get_PANEL_CONTENTS_RELATION( void *pTo, FILE *fp )
{
	char *pOrg = NULL;

	pOrg = (char *)calloc(1,SZ_PANEL_CONTENTS_RELATION);
	if(NULL == pOrg)
	{
		return -1;
	}

	if ( IPSSfread_sh(pOrg, SZ_PANEL_CONTENTS_RELATION, 1, fp) != 1 )
	{
		free(pOrg);
		return -2;
	}

	cpy_PANEL_CONTENTS_RELATION( (void *)pTo, (void *)pOrg );

	free( pOrg );
	pOrg = NULL;

	return 1;
}

/**
 * コンテンツ関連情報構造体のエンディアン変換処理 
 * @param	void*	pBuf \n
 *				I/O : 変換対象 \n
 * @return	NONE \n
 * @todo1.	2007.02.08 [NSV700] 新規作成 \n
 */
void chg_PANEL_CONTENTS_RELATION( void *pBuf )
{
	ASSERT(NULL != pBuf);

	PANEL_CONTENTS_RELATION_END	bufWork;

	memcpy( &bufWork, pBuf, sizeof(PANEL_CONTENTS_RELATION) );

	IPSSChgEndian16( (short *)&bufWork.wContents );
	IPSSChgEndian16( (short *)&bufWork.wIndex );

	memcpy( pBuf, &bufWork, sizeof(PANEL_CONTENTS_RELATION) );
}

/**
 * 色情報構造体のコピー処理 
 * @param	void*	pTo \n
 *				O : コピー先 \n
 * @param	void*	pFrom \n
 *				I : コピー元 \n
 * @return	NONE \n
 * @todo1.	2007.02.08 [NSV700] 新規作成 \n
 * @todo1.  2007.04.29 [NSV700] コンテンツ機能不具合No.27
 *								マルチコンテンツの背景が透過する
 */
void cpy_PANEL_CONTENTS_COLOR( void *pTo, void *pFrom )
{
	char *pOrg = NULL;
	PPANEL_CONTENTS_COLOR_END pOS9 = NULL;

	pOS9 = (PPANEL_CONTENTS_COLOR_END)pTo;
	pOrg = (char *)pFrom;

	memcpy( (void *)&pOS9->wContents, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->wBackColor, (void *)&pOrg[2], 2 );
	//@todo1.  2007.04.29 [NSV700] コンテンツ機能不具合No.27↓
	memcpy( (void *)&pOS9->nFld1, (void *)&pOrg[4], 2);
	//@todo1.  2007.04.29 [NSV700] コンテンツ機能不具合No.27↑
}

/**
 * 色情報構造体の読出処理
 * @param	void*	pTo \n
 *				O : 読み込み先 \n
 * @param	FILE*	fp \n
 *				I : ファイルポインタ \n
 * @return	short \n
 *				1 : 正常終了 \n
 *				-1: メモリ不足 \n
 *				-2: 読出失敗 \n
 * @todo1.	2007.02.08 [NSV700] 新規作成 \n
 */
short get_PANEL_CONTENTS_COLOR( void *pTo, FILE *fp )
{
	char *pOrg = NULL;

	pOrg = (char *)calloc(1,SZ_PANEL_CONTENTS_COLOR);
	if(NULL == pOrg)
	{
		return -1;
	}

	if ( IPSSfread_sh(pOrg, SZ_PANEL_CONTENTS_COLOR, 1, fp) != 1 )
	{
		free(pOrg);
		return -2;
	}

	cpy_PANEL_CONTENTS_COLOR( (void *)pTo, (void *)pOrg );

	free( pOrg );
	pOrg = NULL;

	return 1;
}

/**
 * 色情報構造体のエンディアン変換処理 
 * @param	void*	pBuf \n
 *				I/O : 変換対象 \n
 * @return	NONE \n
 * @todo1.	2007.02.08 [NSV700] 新規作成 \n
 */
void chg_PANEL_CONTENTS_COLOR( void *pBuf )
{
	ASSERT(NULL != pBuf);

	PANEL_CONTENTS_COLOR_END	bufWork;

	memcpy( &bufWork, pBuf, sizeof(PANEL_CONTENTS_COLOR) );

	IPSSChgEndian16( (short *)&bufWork.wContents );
	IPSSChgEndian16( (short *)&bufWork.wBackColor );
	IPSSChgEndian16( (short *)&bufWork.nFld1 );

	memcpy( pBuf, &bufWork, sizeof(PANEL_CONTENTS_COLOR) );
}

/**
 * 銘板情報構造体のコピー処理 
 * @param	void*	pTo \n
 *				O : コピー先 \n
 * @param	void*	pFrom \n
 *				I : コピー元 \n
 * @return	NONE \n
 * @todo1.	2007.02.08 [NSV700] 新規作成 \n
 */
void cpy_PANEL_CONTENTS_CAPTION( void *pTo, void *pFrom )
{
	char *pOrg = NULL;
	PPANEL_CONTENTS_CAPTION_END pOS9 = NULL;

	pOS9 = (PPANEL_CONTENTS_CAPTION_END)pTo;
	pOrg = (char *)pFrom;

	memcpy( (void *)&pOS9->wContents, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->wLang, (void *)&pOrg[2], 2 );
	memcpy( (void *)&pOS9->nBitFld1, (void *)&pOrg[4], 2 );
	memcpy( (void *)&pOS9->nBitFld2, (void *)&pOrg[6], 2 );
	memcpy( (void *)&pOS9->font, (void *)&pOrg[8], SZ_PANEL_FONT_INDEX );
}

/**
 * 銘板情報構造体の読出処理
 * @param	void*	pTo \n
 *				O : 読み込み先 \n
 * @param	FILE*	fp \n
 *				I : ファイルポインタ \n
 * @return	short \n
 *				1 : 正常終了 \n
 *				-1: メモリ不足 \n
 *				-2: 読出失敗 \n
 * @todo1.	2007.02.08 [NSV700] 新規作成 \n
 */
short get_PANEL_CONTENTS_CAPTION( void *pTo, FILE *fp )
{
	char *pOrg = NULL;

	pOrg = (char *)calloc(1,SZ_PANEL_CONTENTS_CAPTION);
	if(NULL == pOrg)
	{
		return -1;
	}

	if ( IPSSfread_sh(pOrg, SZ_PANEL_CONTENTS_CAPTION, 1, fp) != 1 )
	{
		free(pOrg);
		return -2;
	}

	cpy_PANEL_CONTENTS_CAPTION( (void *)pTo, (void *)pOrg );

	free( pOrg );
	pOrg = NULL;

	return 1;
}

/**
 * 銘板情報構造体のエンディアン変換処理 
 * @param	void*	pBuf \n
 *				I/O : 変換対象 \n
 * @return	NONE \n
 * @todo1.	2007.02.08 [NSV700] 新規作成 \n
 */
void chg_PANEL_CONTENTS_CAPTION( void *pBuf )
{
	ASSERT(NULL != pBuf);

	PANEL_CONTENTS_CAPTION_END	bufWork;

	memcpy( &bufWork, pBuf, sizeof(PANEL_CONTENTS_CAPTION_END) );

	IPSSChgEndian16( (short *)&bufWork.wContents );
	IPSSChgEndian16( (short *)&bufWork.wLang );
	IPSSChgEndian16( (short *)&bufWork.nBitFld1 );
	IPSSChgEndian16( (short *)&bufWork.nBitFld2 );
	IPSSChgEndian16( (short *)&bufWork.font.wIndex);
	IPSSChgEndian16( (short *)&bufWork.font.nFontPoint);
	IPSSChgEndian16( (short *)&bufWork.font.wFontStyle);
	
	memcpy( pBuf, &bufWork, sizeof(PANEL_CONTENTS_CAPTION_END) );
}
#endif