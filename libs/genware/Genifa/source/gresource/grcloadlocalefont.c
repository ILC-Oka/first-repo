#include <genifa.h>

extern GSimpleFont *pFontsList[];

/*
*
*   <histroy>:  1.00          関数作成	
*
*	<summary>:	指定ロケールの指定IDのフォントリソース取得
*
*	<parameter>:	(i) unsigned char ucLocale			:	ロケール番号
*					(i) unsigned short usResourceID		:	ID
*
*	<return>:	指定ロケールの指定リソースのポインタを返す
*
*	<description>:	指定ロケールの指定IDを持つ簡易フォントリソースの構造体へのポインタ

*	<in/out>:		in:
*						usResourceID:指定ID
*						pFonts[]:簡易フォントリソース構造体へのポインタ
*					out:
*						戻り値:指定IDの簡易フォントリソース構造体へのポインタ
*						
*/
GSimpleFont *GRCLoadLocaleFont( unsigned char ucLocale, unsigned short usResourceID )
{
	GSimpleFont *pResourceFonts;

	pResourceFonts = pFontsList[ucLocale];

	return &pResourceFonts[usResourceID];
}
