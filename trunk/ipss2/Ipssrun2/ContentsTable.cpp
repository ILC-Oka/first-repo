// ============================================================================
// @(h) ContentsTable.cpp
/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート
*/

/* XXX */

#include "IPSSCommonInclude.h"
#include "pnltable.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#ifdef _LINUX
/**
 * コンテンツテーブルヘッダ情報構造体のコピー処理 
 * @param	void*	pTo \n
 *				O : コピー先 \n
 * @param	void*	pFrom \n
 *				I : コピー元 \n
 * @return	NONE \n
 * @todo1.	2007.02.08 [NSV700] 新規作成 \n
 */
void cpy_PANEL_CONTENTS_HEAD( void *pTo, void *pFrom )
{
	ASSERT(NULL != pTo);
	ASSERT(NULL != pFrom);
	
	char *pOrg = NULL;
	PPANEL_CONTENTS_HEAD pOS9 = NULL;

	pOS9 = (PPANEL_CONTENTS_HEAD)pTo;
	pOrg = (char *)pFrom;

	memcpy( (void *)&pOS9->wVersion, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->dwNum, (void *)&pOrg[2], 4 );
}

/**
 * コンテンツテーブルヘッダ情報構造体の読出処理 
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
short get_PANEL_CONTENTS_HEAD( void *pTo, FILE *fp )
{
	ASSERT(NULL != pTo);
	ASSERT(NULL != fp);
	
	char *pOrg = NULL;

	pOrg = (char *)calloc(1,SZ_PANEL_CONTENTS_HEAD);
	if(NULL == pOrg)
	{
		return -1;
	}

	if ( IPSSfread_sh(pOrg, SZ_PANEL_CONTENTS_HEAD, 1, fp) != 1 ){
		free(pOrg);
		return -2;
	}

	cpy_PANEL_CONTENTS_HEAD( (void *)pTo, (void *)pOrg );
	free( pOrg );

	return 1;
}

/**
 * コンテンツテーブルヘッダ情報構造体のエンディアン変換処理 
 * @param	void*	pBuf \n
 *				I/O : 変換対象 \n
 * @return	NONE \n
 * @todo1.	2007.02.08 [NSV700] 新規作成 \n
 */
void chg_PANEL_CONTENTS_HEAD( void *pBuf )
{
	ASSERT(NULL != pBuf);

	PANEL_CONTENTS_HEAD_END	bufWork;

	memcpy( &bufWork, pBuf, sizeof(PANEL_CONTENTS_HEAD) );

	IPSSChgEndian16( (short *)&bufWork.wVersion );
	IPSSChgEndian32( (long *)&bufWork.dwNum );

	memcpy( pBuf, &bufWork, sizeof(PANEL_CONTENTS_HEAD) );
}

/**
 * コンテンツオフセット情報構造体のコピー処理 
 * @param	void*	pTo \n
 *				O : コピー先 \n
 * @param	void*	pFrom \n
 *				I : コピー元 \n
 * @return	NONE \n
 * @todo1.	2007.02.08 [NSV700] 新規作成 \n
 */
void cpy_PANEL_CONTENTS_OFFSET( void *pTo, void *pFrom )
{
	ASSERT(NULL != pTo);
	ASSERT(NULL != pFrom);
	
	char *pOrg = NULL;
	PPANEL_CONTENTS_OFFSET pOS9 = NULL;

	pOS9 = (PPANEL_CONTENTS_OFFSET)pTo;
	pOrg = (char *)pFrom;

	memcpy( (void *)&pOS9->wNo, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->wLangNo, (void *)&pOrg[2], 2 );
	memcpy( (void *)&pOS9->dwOffset, (void *)&pOrg[4], 4 );
}

/**
 * コンテンツオフセット情報構造体の読出処理 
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
short get_PANEL_CONTENTS_OFFSET( void *pTo, FILE *fp )
{
	ASSERT(NULL != pTo);
	ASSERT(NULL != fp);
	
	char *pOrg = NULL;

	pOrg = (char *)calloc(1,SZ_PANEL_CONTENTS_OFFSET);
	if( NULL == pOrg )
	{
		return -1;
	}

	if ( IPSSfread_sh(pOrg, SZ_PANEL_CONTENTS_OFFSET, 1, fp) != 1 ){
		free(pOrg);
		return -2;
	}

	cpy_PANEL_CONTENTS_OFFSET( (void *)pTo, (void *)pOrg );
	free( pOrg );

	return 1;
}

/**
 * コンテンツオフセット情報構造体のエンディアン変換処理 
 * @param	void*	pBuf \n
 *				I/O : 変換対象 \n
 * @return	NONE \n
 * @todo1.	2007.02.08 [NSV700] 新規作成 \n
 */
void chg_PANEL_CONTENTS_OFFSET( void *pBuf )
{
	ASSERT(NULL != pBuf);

	PANEL_CONTENTS_OFFSET_END bufWork;

	memcpy( &bufWork, pBuf, sizeof(PANEL_CONTENTS_OFFSET) );

	IPSSChgEndian16( (short *)&bufWork.wNo );
	IPSSChgEndian16( (short *)&bufWork.wLangNo );
	IPSSChgEndian32( (long *)&bufWork.dwOffset );

	memcpy( pBuf, &bufWork, sizeof(PANEL_CONTENTS_OFFSET) );
}

/**
 * コンテンツ情報構造体のコピー処理 
 * @param	void*	pTo \n
 *				O : コピー先 \n
 * @param	void*	pFrom \n
 *				I : コピー元 \n
 * @return	NONE \n
 * @todo1.	2007.02.08 [NSV700] 新規作成 \n
 */
void cpy_PANEL_CONTENTS_INFO( void *pTo, void *pFrom )
{
	ASSERT(NULL != pTo);
	ASSERT(NULL != pFrom);
	
	char *pOrg = NULL;
	PPANEL_CONTENTS_INFO pOS9 = NULL;

	pOS9 = (PPANEL_CONTENTS_INFO)pTo;
	pOrg = (char *)pFrom;

	memcpy( (void *)&pOS9->wType, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->wStrLen, (void *)&pOrg[2], 2 );
}

/**
 * コンテンツ情報構造体の読出処理 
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
short get_PANEL_CONTENTS_INFO( void *pTo, FILE *fp )
{
	ASSERT(NULL != pTo);
	ASSERT(NULL != fp);
	
	char *pOrg = NULL;

	pOrg = (char *)calloc(1,SZ_PANEL_CONTENTS_INFO);
	if( NULL == pOrg )
	{
		return -1;
	}

	if ( IPSSfread_sh(pOrg, SZ_PANEL_CONTENTS_INFO, 1, fp) != 1 ){
		free(pOrg);
		return -2;
	}

	cpy_PANEL_CONTENTS_INFO( (void *)pTo, (void *)pOrg );
	free( pOrg );

	return 1;
}

/**
 * コンテンツ情報構造体のエンディアン変換処理 
 * @param	void*	pBuf \n
 *				I/O : 変換対象 \n
 * @return	NONE \n
 * @todo1.	2007.02.08 [NSV700] 新規作成 \n
 */
void chg_PANEL_CONTENTS_INFO( void *pBuf )
{
	ASSERT(NULL != pBuf);

	PANEL_CONTENTS_INFO_END bufWork;

	memcpy( &bufWork, pBuf, sizeof(PANEL_CONTENTS_INFO) );

	IPSSChgEndian16( (short *)&bufWork.wType );
	IPSSChgEndian16( (short *)&bufWork.wStrLen );

	memcpy( pBuf, &bufWork, sizeof(PANEL_CONTENTS_INFO) );
}
#endif