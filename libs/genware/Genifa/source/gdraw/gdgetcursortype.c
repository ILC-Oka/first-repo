/*[ILCD] [カーソル方向選択プロパティ追加中で、曽田さん指摘対応-9] yangyong 2008/04/10 >>*/
#include <genifa.h>


/*
*
*   <histroy>:            
*
*	<summary>:	
*
*	<parameter>:	(i) HGDRAW hDraw			: 描画ハンドル
*					(i) ucCursorType			: 取得カーソル方向用変数
*
*	<return>:	なし
*
*	<description>:	
*
*
*
*	<exception>:	hDrawがNULLの場合:
*						
*						戻り値なし
*					
*/


void GDGetCursorType( HGDRAW hDraw, unsigned char* ucCursorType )
{
	if (hDraw==NULL) {
		return;
	}
	*ucCursorType = hDraw->ucCursorType;
}
/*
*
*   <histroy>:            
*
*	<summary>:	
*
*	<parameter>:	(i) HGDRAW hDraw			: 描画ハンドル
*					(i) ucCursorType			: 設定カーソル方向用変数
*
*	<return>:	なし
*
*	<description>:	
*
*
*
*	<exception>:	hDrawがNULLの場合:
*						
*						戻り値なし
*					
*/
  
void GDSetCursorType( HGDRAW hDraw, unsigned char ucCursorType )
{
	if (hDraw==NULL) {
		return;
	}
	hDraw->ucCursorType = ucCursorType;
	
}
/*[ILCD] [カーソル方向選択プロパティ追加中で、曽田さん指摘対応-9] yangyong 2008/04/10 <<*/
