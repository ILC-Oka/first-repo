#include <genifa.h>
#include <gtchar.h>

extern GTCHAR **pStringsList[];

/*
*
*   <histroy>:  1.00         関数作成	
*
*	<summary>:	指定ロケールの指定IDの文字列リソース取得
*
*	<parameter>:	(i) unsigned char ucLocale			:	ロケール番号
*					(i) unsigned short	usResourceID	:	ID
*
*	<return>:	指定ロケールの指定リソースのポインタを返す
*
*	<description>:	指定ロケールの指定IDを持つ文字列リソースへのポインタ
*
*	<in/out>:		in:
*						usResourceID:指定ID
*						pStrings[]:文字列リソース構造体へのポインタ
*					out:
*						戻り値:指定IDの文字列リソース構造体へのポインタ
*						
*/
GTCHAR *GRCLoadLocaleString( unsigned char ucLocale, unsigned short usResourceID )
{
	GTCHAR **pLocaleStrings;

	pLocaleStrings = pStringsList[ucLocale];

	return pLocaleStrings[usResourceID];
}
