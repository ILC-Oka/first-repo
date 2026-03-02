// ============================================================================
// @(h) TempIn.cpp
/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート
*/

#include "IPSSCommonInclude.h"
#include "StructTempIn.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


//////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_TEMPIN_OM_END（テンポラリ入力部品のデータコピー）\n
*
* @param	void	*pTo		O : コピー先
* @param	void	*pFrom		I : コピー元
*
* @return	無し
*
* @note NSV60で新規作成
*/
void cpy_PANEL_TEMPIN_OM( void *pTo, void *pFrom )
{
	if( (pTo==NULL) || (pFrom==NULL) ){ return; }

	PPANEL_TEMPIN_OM pOS9 = (PPANEL_TEMPIN_OM)pTo;
	char *pOrg = (char *)pFrom;
#if 1
	memcpy( (void *)&pOS9->szComment[0], (void *)&pOrg[0], 90 );
#else
	memcpy( (void *)&pOS9->szComment[0], (void *)&pOrg[0], 66 );
	memcpy( (void *)&pOS9->nDispType, (void *)&pOrg[66], 2 );
	memcpy( (void *)&pOS9->wOption, (void *)&pOrg[68], 2 );
	memcpy( (void *)&pOS9->nLangCnt, (void *)&pOrg[70], 2 );
	memcpy( (void *)&pOS9->nFrameSize, (void *)&pOrg[80], 2 );
#endif
	return;
} /* PANEL_TEMPIN_OM_END ( Size = 90 ) */

//////////////////////////////////////////////////////////////////////////////
/**
* cpy_PANEL_TEMPIN_OM_END（ＳＨ－４用構造体に合わせてファイルから読出す）\n
*
* @param	void	*pTo		O : コピー先
* @param	FILE	*fp			I : ファイルポインタ
*
* @return	short	-1 : メモリアロケート異常\n
*					-2 : ファイル読み出し異常\n
*					1  : 正常終了\n
*
* @note NSV60で新規作成
*/
short get_PANEL_TEMPIN_OM( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,SZ_PANEL_TEMPIN_OM);
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,SZ_PANEL_TEMPIN_OM,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_PANEL_TEMPIN_OM( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* chg_PANEL_TEMPIN_OM_END（エンディアン変換処理）\n
*
* @param	void	*pBuf		I/O : 変更する構造体のバッファ
*
* @return	無し
*
* @note NSV60で新規作成
*/
void chg_PANEL_TEMPIN_OM( void *pBuf )
{
	short	i;
	PANEL_TEMPIN_OM		BufWk;
	memcpy( &BufWk, pBuf, sizeof(PANEL_TEMPIN_OM) );
	IPSSChgEndian16( &BufWk.nDispType );
	IPSSChgEndian16( (short *)&BufWk.wOption );
	IPSSChgEndian16( &BufWk.nLangCnt );
	IPSSChgEndian16( &BufWk.nFrameSize );
	memcpy( pBuf, &BufWk, sizeof(PANEL_TEMPIN_OM) );
	return;
}
