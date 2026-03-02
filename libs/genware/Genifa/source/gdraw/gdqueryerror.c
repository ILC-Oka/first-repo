#include <genifa.h>


/*
*
*   <histroy>:  0.00          インタフェース作成	
*
*	<summary>:	最終エラーコード取得
*
*	<parameter>:	(i) HGDRAW hDraw			: 描画ハンドル
*					
*	<return>:	エラー番号
*
*	<description>:	GENIFA内部で最後に発生したエラーコードを取得する。
*
*	<exception>:	hDrawがNULLの場合:
*						GDQueryGlobalErrorを呼び出す。
*						戻り値:GDQueryGlobalErrorの戻り値
*/
unsigned short GDQueryError( HGDRAW hDraw )
{
	if (hDraw == NULL) {
		return GDQueryGlobalError();
	}
	else {
		return ((GDraw*)hDraw)->usErrorCode;
	}
}
