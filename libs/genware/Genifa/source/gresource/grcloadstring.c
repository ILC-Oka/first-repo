#include <genifa.h>

extern GTCHAR **pStringsList[];

/*
*
*   <histroy>:  1.00         関数作成	
*
*	<summary>:	指定IDの文字列リソース取得
*
*	<parameter>:	(i) unsigned short	usResourceID	:	ID
*
*	<return>:	指定リソースのポインタを返す
*
*	<description>:	指定IDを持つ文字列リソースへのポインタ
*
*	<in/out>:		in:
*						usResourceID:指定ID
*						pStrings[]:文字列リソース構造体へのポインタ
*					out:
*						戻り値:指定IDの文字列リソース構造体へのポインタ
*						
*/
GTCHAR *GRCLoadString( unsigned short usResourceID )
{
	GTCHAR **pLocaleStrings;
	unsigned char ucLocale;

	ucLocale = GRCGetLocale();
	pLocaleStrings = pStringsList[ucLocale];

	return pLocaleStrings[usResourceID];
}
