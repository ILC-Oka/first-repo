#include <genifa.h>
#include <gprivate.h>
#include <gwin.h>

/*
 *	<summary>	:	指定座標位置にα値を設定する
 *
 *	<parameter>	:	(i) HGDRAW hDraw;				: 描画ハンドル
 *					(i) HGVRAM hVram;				: VRAMハンドル
 *					(i) short nX;					: αプレーン上の座標値
 *					(i) short nY;					: 〃
 *					(i) unsigned char ucAlpha;		: α値
 *
 *	<return>	:	なし
 *
 *	<description>
 *				:	<フレームアニメーション用関数>
 *					αプレーン用フレームバッファ上の引数(nX, nY)で指定された座標
 *					位置にucAlphaで指定されたα値を置く
 *					α値を置く際に最上位ビットを立てる（後に文字に対するエフェクト
 *					用のフラグとして使用される)
 *
 *	<histroy>	:	
 *
 */
void GDEffectSetAlpha( HGDRAW hDraw, HGVRAM hVram, short nX, short nY, unsigned char ucAlpha )
{
	unsigned char *pPlotPositionAlpha;

	pPlotPositionAlpha = (unsigned char *)(hVram->pcAlphaFrameBuffer + (nY * hVram->nAlphaBytesPerLine + nX ));
	*pPlotPositionAlpha = (unsigned char)(ucAlpha | 0x80);
}

/*
 *	<summary>	:	指定座標位置のα値を取得する
 *
 *	<parameter>	:	(i) HGDRAW hDraw;				: 描画ハンドル
 *					(i) HGVRAM hVram;				: VRAMハンドル
 *					(i) short nX;					: αプレーン上の座標値
 *					(i) short nY;					: 〃
 *
 *	<return>	:	取得したα値(0～100)
 *
 *	<description>
 *				:	αプレーン用フレームバッファ上の引数(nX, nY)で指定された座標
 *					位置のα値を取得し戻り値として返す
 *
 *	<histroy>	:	
 *
 */
unsigned char GDEffectGetAlpha( HGDRAW hDraw, HGVRAM hVram, short nX, short nY )
{
	return *((unsigned char *)(hVram->pcAlphaFrameBuffer + (nY * hVram->nAlphaBytesPerLine + nX )));
}

/*
 *	<summary>	:	指定座標位置に階調文字の階調を設定する
 *
 *	<parameter>	:	(i) HGDRAW hDraw;				: 描画ハンドル
 *					(i) HGVRAM hVram;				: VRAMハンドル
 *					(i) short nX;					: αプレーン上の座標値
 *					(i) short nY;					: 〃
 *					(i) unsigned char ucAlpha;		: 階調
 *
 *	<return>	:	なし
 *
 *	<description>
 *				:	<フレームアニメーション用関数>
 *					αプレーン用フレームバッファ上の引数(nX, nY)で指定された座標
 *					位置にucAlphaで指定された階調値を反映する
 *
 *	<histroy>	:	
 *
 */
void GDEffectSetBlendAlpha( HGDRAW hDraw, HGVRAM hVram, short nX, short nY, unsigned char ucAlpha )
{
	unsigned char *pPlotPositionAlpha;

	pPlotPositionAlpha = (unsigned char *)(hVram->pcAlphaFrameBuffer + (nY * hVram->nAlphaBytesPerLine + nX ));

	switch(ucAlpha)
	{
		case 0:
			*pPlotPositionAlpha = 0;
			break;
		case 1:
			*pPlotPositionAlpha = (unsigned char)((*pPlotPositionAlpha & 0x7f) / 3) | 0x80;
			break;
		case 2:
			*pPlotPositionAlpha = (unsigned char)(((*pPlotPositionAlpha & 0x7f) / 3) << 1) | 0x80;
			break;
		default:
			break;
	}
}

