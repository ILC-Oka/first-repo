#include <genifa.h>

extern GSimpleFont *pFontsList[];

/*
*
*   <histroy>:  1.00          関数作成	
*
*	<summary>:	指定IDのフォントリソース取得
*
*	<parameter>:	(i) unsigned short usResourceID		:	ID
*
*	<return>:	指定リソースのポインタを返す
*
*	<description>:	指定IDを持つ簡易フォントリソースの構造体へのポインタ

*	<in/out>:		in:
*						usResourceID:指定ID
*						pFonts[]:簡易フォントリソース構造体へのポインタ
*					out:
*						戻り値:指定IDの簡易フォントリソース構造体へのポインタ
*						
*/
GSimpleFont *GRCLoadFont( unsigned short usResourceID )
{
	unsigned char ucLocale;
	GSimpleFont *pResourceFonts;

	ucLocale = GRCGetLocale();
	pResourceFonts = pFontsList[ucLocale];

	return &pResourceFonts[usResourceID];
}
