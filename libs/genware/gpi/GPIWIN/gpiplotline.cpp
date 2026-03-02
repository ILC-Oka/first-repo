/*
 * $(s)
 * ファイル名
 *			gpiplotline.cpp
 *
 * 機能
 *			描画に関連するGPI関数群(拡張部)
 *
 * 主関数
 *			GPIPlotLine()			- 直線描画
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

//-----------------------------------------------
// 内部関数定義
static void	GPIPlotLineHorizontal(HGVRAM hVram,							//
						short nX1, short nY1, short nX2, short nY2, GColor gcColor, short nDrawingMode);
static void	GPIPlotLineVertical(HGVRAM hVram,							//
						short nX1, short nY1, short nX2, short nY2, GColor gcColor, short nDrawingMode);
static void	GPIPlotLineGentilSlant(HGVRAM hVram,						//
						short nX1, short nY1, short nX2, short nY2, GColor gcColor, short nDrawingMode);
static void	GPIPlotLineSteepSlant(HGVRAM hVram,							//
						short nX1, short nY1, short nX2, short nY2, GColor gcColor, short nDrawingMode);

/*
 *	<summary>		:	指定座標への直線描画
 *
 *	<parameter>		:	HGDRAW hDraw;		: GENIFA2描画ハンドル
 *						HGVRAM hVram;		: 描画するVRAMハンドル
 *						short nX1;			: 横開始位置
 *						short nY1;			: 縦開始位置
 *						short nX2;			: 横終了位置
 *						short nY2;			: 縦終了位置
 *						GColor gcColor;		: 描画色
 *						short nDrawingMode;	: 描画方式
 *
 *	<return>		:	GPI_E_SUCCESS		: ユーザ描画処理を実行
 *					GPI_E_NO_SUPPORT	: GENIFA の標準処理を実施
 *
 *	<description>	:	本関数は、hVramで指定されるVRAMに対してnX1,nY1位置から
 *						nX2,nY2位置にgcColorで点を描画する時に呼ばれる関数である。
 *		
 */
short GPIPlotLine(HGDRAW hDraw, HGVRAM hVram, short nX1, short nY1, short nX2, short nY2, GColor gcColor, short nDrawingMode )
{
	int		x2size;
	int		y2size;

	/*最大値最小値セット*/
	x2size = abs(nX1 - nX2) * 2;
	y2size = abs(nY1 - nY2) * 2;

	if(x2size == 0 && y2size == 0) {
		return GPI_E_NO_SUPPORT;
	}
	
	if(y2size == 0) {
		/* 水平線	*/
		GPIPlotLineHorizontal(hVram, nX1, nY1, nX2, nY2, gcColor, nDrawingMode);
	} else if(x2size == 0) {
		/* 垂直線	*/
		GPIPlotLineVertical(hVram, nX1, nY1, nX2, nY2, gcColor, nDrawingMode);
	} else if(y2size > x2size) {
		/* 傾き大	*/
		GPIPlotLineSteepSlant(hVram, nX1, nY1, nX2, nY2, gcColor, nDrawingMode);
	} else {
		/* 傾き小	*/
		GPIPlotLineGentilSlant(hVram, nX1, nY1, nX2, nY2, gcColor, nDrawingMode);
	}

	s_bSecondaryDraw = true;

	return GPI_E_SUCCESS;
}


/*
 *	<summary>		:	
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 *	<description>	:	
 *
 */
static void	GPIPlotLineHorizontal(HGVRAM hVram, short nX1, short nY1, short nX2, short nY2, GColor gcColor, short nDrawingMode)
{
	GPIUserData *	pUserData = (GPIUserData *)hVram->pvData;	//
	unsigned char *	pcBuff;										//
	int		nBitsPerPixel = hVram->nBitsPerPixel;		//
	int		nBytesPerPixel = (nBitsPerPixel + 7) / 8;	//
	int		x;											//
	int		nWidth;										//

	/*	*/
	if(nX1 > nX2) {
		SWAP(nX1, nX2);
	}

	/* 座標からVRAMアドレス計算 */
	pcBuff = GET_FB_POINTER(hVram->pcFrameBuffer, nX1, nY1, nBytesPerPixel, hVram->nBytesPerLine);

	/*	*/
	nWidth = (nX2 - nX1 + 1);

	/*	*/
	switch(nDrawingMode) {
		case GRASTER_OPERATION_REPLACE:
			for(x = 0; x < nWidth; x++) {
				SET_COLOR_TO_FB(pcBuff, nBitsPerPixel, gcColor);
				pcBuff += nBytesPerPixel;
			}
			break;
		case GRASTER_OPERATION_AND:
			for(x = 0; x < nWidth; x++) {
				COMP_FB_AND_COLOR(pcBuff, nBitsPerPixel, gcColor);
				pcBuff += nBytesPerPixel;
			}
			break;
		case GRASTER_OPERATION_OR:
			for(x = 0; x < nWidth; x++) {
				COMP_FB_OR_COLOR(pcBuff, nBitsPerPixel, gcColor);
				pcBuff += nBytesPerPixel;
			}
			break;
		case GRASTER_OPERATION_XOR:
			for(x = 0; x < nWidth; x++) {
				COMP_FB_XOR_COLOR(pcBuff, nBitsPerPixel, gcColor);
				pcBuff += nBytesPerPixel;
			}
			break;
		default:
			// no operate.
			break;
	}

	return;
}


/*
 *	<summary>		:	
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 *	<description>	:	
 *
 */
static void	GPIPlotLineVertical(HGVRAM hVram, short nX1, short nY1, short nX2, short nY2, GColor gcColor, short nDrawingMode)
{
	GPIUserData *	pUserData = (GPIUserData *)hVram->pvData;	//
	unsigned char *	pcBuff;										//
	int		nBitsPerPixel = hVram->nBitsPerPixel;		//
	int		nBytesPerPixel = (nBitsPerPixel + 7) / 8;	//
	int		y;											//

	if(nY1 > nY2) {
		SWAP(nY1, nY2);
	}

	/* 座標からVRAMアドレス計算 */
	pcBuff = GET_FB_POINTER(hVram->pcFrameBuffer, nX1, nY1, nBytesPerPixel, hVram->nBytesPerLine);

	switch(nDrawingMode) {
		case GRASTER_OPERATION_REPLACE:
			for(y = nY1; y <= nY2; y++) {
				SET_COLOR_TO_FB(pcBuff, nBitsPerPixel, gcColor);
				pcBuff += hVram->nBytesPerLine;
			}
			break;
		case GRASTER_OPERATION_AND:
			for(y = nY1; y <= nY2; y++) {
				COMP_FB_AND_COLOR(pcBuff, nBitsPerPixel, gcColor);
				pcBuff += hVram->nBytesPerLine;
			}
			break;
		case GRASTER_OPERATION_OR:
			for(y = nY1; y <= nY2; y++) {
				COMP_FB_OR_COLOR(pcBuff, nBitsPerPixel, gcColor);
				pcBuff += hVram->nBytesPerLine;
			}
			break;
		case GRASTER_OPERATION_XOR:
			for(y = nY1; y <= nY2; y++) {
				COMP_FB_XOR_COLOR(pcBuff, nBitsPerPixel, gcColor);
				pcBuff += hVram->nBytesPerLine;
			}
			break;
		default:
			// no operate.
			break;
	}

	return;
}


/*
 *	<summary>		:	
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 *	<description>	:	
 *
 */
static void	GPIPlotLineSteepSlant(HGVRAM hVram, short nX1, short nY1, short nX2, short nY2, GColor gcColor, short nDrawingMode)
{
	GPIUserData *	pUserData = (GPIUserData *)hVram->pvData;	//
	unsigned char *	pcBuff;										//
	int		nBitsPerPixel = hVram->nBitsPerPixel;		//
	int		nBytesPerPixel = (nBitsPerPixel + 7) / 8;	//
	int		nBytesPerLine = hVram->nBytesPerLine;		//
	int		x, y;										//

	int		x2size;
	int		y2size;
	int		E;
	int		cood;
	int		add_cood;

	if(nY1 > nY2) {
		SWAP(nX1, nX2);
		SWAP(nY1, nY2);
	}

	/*最大値最小値セット*/
	x2size = abs(nX1 - nX2) * 2;
	y2size = abs(nY1 - nY2) * 2;

	cood = nX1;
	E = -(nY2 - nY1);
	if(nX2 > nX1) {
		add_cood =  1;
	} else {
		add_cood = -1;
	}

	x = nX1;
	switch(nDrawingMode) {
		case GRASTER_OPERATION_REPLACE:
			for(y = nY1; y <= nY2; y++) {
				pcBuff = GET_FB_POINTER(hVram->pcFrameBuffer, x, y, nBytesPerPixel, nBytesPerLine);
				SET_COLOR_TO_FB(pcBuff, nBitsPerPixel, gcColor);
				E += x2size;
				if(E >= 0) {
					x += add_cood;
					E -= y2size;
				}
			}
			break;
		case GRASTER_OPERATION_AND:
			for(y = nY1; y <= nY2; y++) {
				pcBuff = GET_FB_POINTER(hVram->pcFrameBuffer, x, y, nBytesPerPixel, nBytesPerLine);
				COMP_FB_AND_COLOR(pcBuff, nBitsPerPixel, gcColor);
				E += x2size;
				if(E >= 0) {
					x += add_cood;
					E -= y2size;
				}
			}
			break;
		case GRASTER_OPERATION_OR:
			for(y = nY1; y <= nY2; y++) {
				pcBuff = GET_FB_POINTER(hVram->pcFrameBuffer, x, y, nBytesPerPixel, nBytesPerLine);
				COMP_FB_OR_COLOR(pcBuff, nBitsPerPixel, gcColor);
				E += x2size;
				if(E >= 0) {
					x += add_cood;
					E -= y2size;
				}
			}
			break;
		case GRASTER_OPERATION_XOR:
			for(y = nY1; y <= nY2; y++) {
				pcBuff = GET_FB_POINTER(hVram->pcFrameBuffer, x, y, nBytesPerPixel, nBytesPerLine);
				COMP_FB_XOR_COLOR(pcBuff, nBitsPerPixel, gcColor);
				E += x2size;
				if(E >= 0) {
					x += add_cood;
					E -= y2size;
				}
			}
			break;
		default:
			// no operate.
			break;
	}

	return;
}


/*
 *	<summary>		:	
 *
 *	<parameter>		:	
 *
 *	<return>		:	
 *
 *	<description>	:	
 *
 */
static void	GPIPlotLineGentilSlant(HGVRAM hVram, short nX1, short nY1, short nX2, short nY2, GColor gcColor, short nDrawingMode)
{
	GPIUserData *	pUserData = (GPIUserData *)hVram->pvData;	//
	unsigned char *	pcBuff;										//
	int		nBitsPerPixel = hVram->nBitsPerPixel;		//
	int		nBytesPerPixel = (nBitsPerPixel + 7) / 8;	//
	int		nBytesPerLine = hVram->nBytesPerLine;		//
	int		x, y;										//

	int		x2size;
	int		y2size;
	int		E;
	int		cood;
	int		add_cood;

	if(nX1 > nX2) {
		SWAP(nX1, nX2);
		SWAP(nY1, nY2);
	}

	/*最大値最小値セット*/
	x2size = abs(nX1 - nX2) * 2;
	y2size = abs(nY1 - nY2) * 2;

	cood = nY1;
	E = -(nX2 - nX1);
	if(nY2 > nY1) {
		add_cood =  1;
	} else {
		add_cood = -1;
	}

	y = nY1;
	switch(nDrawingMode) {
		case GRASTER_OPERATION_REPLACE:
			for(x = nX1; x <= nX2; x++) {
				pcBuff = GET_FB_POINTER(hVram->pcFrameBuffer, x, y, nBytesPerPixel, nBytesPerLine);
				SET_COLOR_TO_FB(pcBuff, nBitsPerPixel, gcColor);
				E += y2size;
				if(E >= 0) {
					y += add_cood;
					E -= x2size;
				}
			}
			break;
		case GRASTER_OPERATION_AND:
			for(x = nX1; x <= nX2; x++) {
				pcBuff = GET_FB_POINTER(hVram->pcFrameBuffer, x, y, nBytesPerPixel, nBytesPerLine);
				COMP_FB_AND_COLOR(pcBuff, nBitsPerPixel, gcColor);
				E += y2size;
				if(E >= 0) {
					y += add_cood;
					E -= x2size;
				}
			}
			break;
		case GRASTER_OPERATION_OR:
			for(x = nX1; x <= nX2; x++) {
				pcBuff = GET_FB_POINTER(hVram->pcFrameBuffer, x, y, nBytesPerPixel, nBytesPerLine);
				COMP_FB_AND_COLOR(pcBuff, nBitsPerPixel, gcColor);
				E += y2size;
				if(E >= 0) {
					y += add_cood;
					E -= x2size;
				}
			}
			break;
		case GRASTER_OPERATION_XOR:
			for(x = nX1; x <= nX2; x++) {
				pcBuff = GET_FB_POINTER(hVram->pcFrameBuffer, x, y, nBytesPerPixel, nBytesPerLine);
				COMP_FB_AND_COLOR(pcBuff, nBitsPerPixel, gcColor);
				E += y2size;
				if(E >= 0) {
					y += add_cood;
					E -= x2size;
				}
			}
			break;
		default:
			// no operate.
			break;
	}

	return;
}


#ifdef	__cplusplus
};
#endif//__cplusplus
