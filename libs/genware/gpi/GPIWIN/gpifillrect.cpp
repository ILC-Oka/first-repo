/*
 * $(s)
 * ファイル名
 *			gpifillrect.cpp
 *
 * 機能
 *			描画に関連するGPI関数群(拡張部)
 *
 * 主関数
 *			GPIFillRect()			- 塗り潰し矩形描画
 *
 * 著作権
 *			Copyright(c) 2004-2005 International Laboratory Corp. 
 *
 * 履歴
 *          version   ( 作成/修正日 作成/修正者 )
 *          ---------------------------------------
 * @(h)     ver 1.60  ( '05.06.05   原          )
 *				- 新規作成
 *
 */
#include <windows.h>

#ifdef	__cplusplus
extern "C" {
#endif//__cplusplus

#include "genifa.h"
#include "gpidefine.h"

//-----------------------------------------------
// 外部変数
extern BOOL		s_bSecondaryDraw;

/*
 *	<summary>		:	指定座標への塗りつぶし矩形描画
 *
 *	<parameter>		:	HGDRAW hDraw;		: GENIFA2描画ハンドル
 *						HGVRAM hVram;		: 描画するVRAMハンドル
 *						short nX;			: 横位置
 *						short nY;			: 縦位置
 *						GColor gcColor;		: 描画色
 *						short nDrawingMode;	: 描画方式（インデックスカラーにより未対応）
 *						short nWidth;		: 横幅
 *						short nHeight;		: 高さ
 *
 *	<return>		:	GPI_E_SUCCESS		: ユーザ描画処理を実行
 *					GPI_E_NO_SUPPORT	: GENIFA の標準処理を実施(未使用)
 *
 *	<description>	:	本関数は、hVramで指定されるVRAMに対してnX,nY位置に
 *						gcColorでnWidth×nHeightの矩形を描画する時に呼ばれる関数である。
 *		
 */
short GPIFillRect(HGDRAW hDraw, HGVRAM hVram, short nX, short nY, short nWidth, short nHeight, GColor gcColor, short nDrawingMode )
{
	GPIUserData *	pUserData = (GPIUserData *)hVram->pvData;
														//
	unsigned char *	pcBuff;								//
	int		nBitsPerPixel = hVram->nBitsPerPixel;		//
	int		nBytesPerPixel = (nBitsPerPixel + 7) / 8;	//
	int		nBytesPerLine = hVram->nBytesPerLine;		//
	int		x, y;										//

	switch(nDrawingMode) {
		case GRASTER_OPERATION_REPLACE:
			for(y = 0; y < nHeight; y++) {
				pcBuff = GET_FB_POINTER(hVram->pcFrameBuffer, nX, (nY + y), nBytesPerPixel, nBytesPerLine);
				for(x = 0; x < nWidth; x++) {
					SET_COLOR_TO_FB(pcBuff, nBitsPerPixel, gcColor);
					pcBuff += nBytesPerPixel;
				}
			}
			break;
		case GRASTER_OPERATION_AND:
			for(y = 0; y < nHeight; y++) {
				pcBuff = GET_FB_POINTER(hVram->pcFrameBuffer, nX, (nY + y), nBytesPerPixel, nBytesPerLine);
				for(x = 0; x < nWidth; x++) {
					COMP_FB_AND_COLOR(pcBuff, nBitsPerPixel, gcColor);
					pcBuff += nBytesPerPixel;
				}
			}
			break;
		case GRASTER_OPERATION_OR:
			for(y = 0; y < nHeight; y++) {
				pcBuff = GET_FB_POINTER(hVram->pcFrameBuffer, nX, (nY + y), nBytesPerPixel, nBytesPerLine);
				for(x = 0; x < nWidth; x++) {
					COMP_FB_OR_COLOR(pcBuff, nBitsPerPixel, gcColor);
					pcBuff += nBytesPerPixel;
				}
			}
			break;
		case GRASTER_OPERATION_XOR:
			for(y = 0; y < nHeight; y++) {
				pcBuff = GET_FB_POINTER(hVram->pcFrameBuffer, nX, (nY + y), nBytesPerPixel, nBytesPerLine);
				for(x = 0; x < nWidth; x++) {
					COMP_FB_XOR_COLOR(pcBuff, nBitsPerPixel, gcColor);
					pcBuff += nBytesPerPixel;
				}
			}
			break;
		default:
			y = 0;
			x = 0;
			break;
	}

	// ユーザデータ領域に次のピクセルのアドレスを保持
	pUserData->pBuf = GET_FB_POINTER(hVram->pcFrameBuffer, (nX + x), (nY + y), nBytesPerPixel, nBytesPerLine);

	// ユーザデータ領域に描画色・描画モードを保持(GPIPlotNextPixel用)
	pUserData->nDrawingMode	= nDrawingMode;
	pUserData->color = gcColor;

	s_bSecondaryDraw = true;

	return GPI_E_SUCCESS;
}

#ifdef	__cplusplus
};
#endif//__cplusplus
