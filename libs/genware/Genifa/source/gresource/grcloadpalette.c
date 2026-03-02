#include <genifa.h>

extern GPaletteHeader *pPalette[];

/*
*
*   <histroy>:  1.00          関数作成	（2002/07/03)
*
*	<summary>:	指定IDのパレットリソース取得
*
*	<parameter>:	(i) unsigned short usResourceID		:	リソースID
*
*	<return>:	指定リソースのポインタ
*
*	<description>:	指定IDを持つパレットリソースの構造体へのポインタ
*
*	<in/out>:		in:
*						usResourceID:指定ID
*						pPalette[]:パレットヘッダ構造体へのポインタ
*					out:
*						戻り値:指定IDの立体枠パレットヘッダ構造体へのポインタ
*						
*/
GPaletteHeader *GRCLoadPalette( unsigned short usResourceID )
{
	return pPalette[usResourceID];
}
