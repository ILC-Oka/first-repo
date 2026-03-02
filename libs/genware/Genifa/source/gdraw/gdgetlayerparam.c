#include <genifa.h>

/*
 *<histroy>		:  1.50    	新規作成
 *
 *<summary>		:	レイヤ設定取得
 *
 *<parameter>	:	(i) HGDRAW hDraw;	: 描画ハンドル
 *					(o) GLayer *pLayer;	:レイヤ設定を格納する変数
 *
 *<return>		:	FLASE:取得失敗
 *					TRUE:取得成功
 *
 *<description>	:	現在のレイヤ設定を取得する。
 *					本関数はレイヤ機能を使用する場合のみサポートする。
 */
short GDGetLayerParam( HGDRAW hDraw, GLayer *pLayer )
{
	/* VRAMハンドルからレイヤー情報を取得	*/
	*pLayer = hDraw->hDrawVram->glLayer;

	return TRUE;
}
