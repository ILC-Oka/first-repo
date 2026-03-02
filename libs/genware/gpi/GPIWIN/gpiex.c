/*
 * $(s)
 * ファイル名
 *
 * 機能
 *			拡張GPI関数群
 *
 * 主関数
 *			GPIShowCaret()			-
 *
 * 著作権
 *			Copyright(c) 2006-2007 International Laboratory Corp.
 *
 * 履歴
 *          version   ( 作成/修正日 作成/修正者 )
 *          ---------------------------------------
 * @(h)     ver 1.64  ( '07.01.19   原          )
 *				- 新規作成
 *
 */
#include <windows.h>

#include "gpiex.h"
#include "gpidefine.h"

//-----------------------------------------------
// 動的外部変数
GPICaretInfo	tGPICaretInfo[MAX_SCREEN_NUM] = {
	{GPI_CARET_HIDE, 0, 0, 0, 0, 0},
};

void GPIPlotPixel(HGDRAW hDraw, HGVRAM hVram, short nX, short nY, GColor gcColor, short nDrawingMode);

/*
 *	<summary>	:	カレット(カーソル）を表示する
 *
 *	<parameter>	:	HGDRAW hDraw;		:スクリーンNo.
 *					short nStatus;		:
 *					GColor gcColor;		:カーソル色
 *					short nX;			:
 *					short nY;			:
 *					short nWidth;		:
 *					short nHeight;		:
 *
 *	<return>	:	TRUE :処理成功
 *					FALSE:処理失敗
 *
 *	<description>
 *				:
 *
 *	<hostory>	:	作成/改定日	担当者	改定内容
 *					-------------------------------------------------------
 *					’06.05.10	原		新規作成
 */
short GPIShowCaret(HGDRAW hDraw, short nStatus, GColor gcColor, short nX, short nY, short nWidth, short nHeight)
{
#if 0
	short	nScreenID = hDraw->nScreenID;	//
	int		nIndex = (nScreenID - 1);		//

	// カレット消去
	if(nStatus & GPI_CARET_HIDE) {
		tGPICaretInfo[nIndex].sStatus = GPI_CARET_HIDE;
		// 画面に反映
		return TRUE;
	}

	tGPICaretInfo[nIndex].sStatus = nStatus;
	
	// 上書きモード時
	if(nStatus & GPI_CARET_OVERWRITE_MODE) {
		// CapsLock On時
		if(nStatus & GPI_CARET_CAPSLOCK_ENABLE) {
			// 幅・高さを1/2に
			tGPICaretInfo[nIndex].sPX = (unsigned short)nX;
			tGPICaretInfo[nIndex].sPY = (unsigned short)(nY + (nHeight / 2));
			tGPICaretInfo[nIndex].sDX = (unsigned short)(nWidth / 2);
			tGPICaretInfo[nIndex].sDY = (unsigned short)(nHeight / 2);
		}
		// CapsLock Off時
		else {
			// 幅を1/2に
			tGPICaretInfo[nIndex].sPX = (unsigned short)nX;
			tGPICaretInfo[nIndex].sPY = (unsigned short)nY;
			tGPICaretInfo[nIndex].sDX = (unsigned short)(nWidth / 2);
			tGPICaretInfo[nIndex].sDY = (unsigned short)nHeight;
		}
	}
	// 挿入モード時
	else {
		// CapsLock On時
		if(nStatus & GPI_CARET_CAPSLOCK_ENABLE) {
			// 幅を1/4に、高さを1/2に
			tGPICaretInfo[nIndex].sPX = (unsigned short)nX;
			tGPICaretInfo[nIndex].sPY = (unsigned short)(nY + (nHeight / 2));
			tGPICaretInfo[nIndex].sDX = (unsigned short)(nWidth / 4);
			tGPICaretInfo[nIndex].sDY = (unsigned short)(nHeight / 2);
		}
		// CapsLock Off時
		else {
			// 幅を1/4に
			tGPICaretInfo[nIndex].sPX = (unsigned short)nX;
			tGPICaretInfo[nIndex].sPY = (unsigned short)nY;
			tGPICaretInfo[nIndex].sDX = (unsigned short)(nWidth / 4);
			tGPICaretInfo[nIndex].sDY = (unsigned short)nHeight;
		}
	}

	tGPICaretInfo[nIndex].gcColor = 0xffffffff;

	return TRUE;
#else
	short			nXmin, nXmax;
	short			nYmin, nYmax;
	short			x, y;
	GColor			gcForeColor = 0xffffffff;

	nXmin = nX;
	nYmin = nY;
	nXmax = (nX + nWidth - 1);
	nYmax = (nY + nHeight  - 1);
	if(nStatus & GPI_CARET_OVERWRITE_MODE) {
		// 矩形描画
		for(y = nYmin; y <= nYmax; y++) {
			for(x = nXmin; x <= nXmax; x++) {
				// クリップ領域内なら描画
				if( (x >= hDraw->grClipRect.nXmin) && (x <= hDraw->grClipRect.nXmax) &&
					(y >= hDraw->grClipRect.nYmin) && (y <= hDraw->grClipRect.nYmax) ){
					GPIPlotPixel( hDraw, hDraw->hDrawVram, x, y, gcForeColor, GRASTER_OPERATION_REPLACE );
				}
			}
		}
	}
	else {
		// | 描画  横２ドット幅の縦線
		// 矩形描画
		switch( hDraw->ucCursorType ){
			case GSCREEN_CURSOR_TYPE_H1:
				nXmin = nX;
				nYmin = (nY + nHeight - 1);
				nXmax = (nX + nWidth - 1);
				nYmax = (nY + nHeight - 1);
				break;
			case GSCREEN_CURSOR_TYPE_H2:
				nXmin = nX;
				nYmin = (nY + nHeight - 1 - 1);
				nXmax = (nX + nWidth - 1);
				nYmax = (nY + nHeight - 1);
				break;
			case GSCREEN_CURSOR_TYPE_V1:
				nXmin = nX;
				nYmin = nY;
				nXmax = nX;
				nYmax = (nY + nHeight  - 1);
				break;
			case GSCREEN_CURSOR_TYPE_V2:
			default:
				nXmin = nX;
				nYmin = nY;
				nXmax = (nX + 1);
				nYmax = (nY + nHeight  - 1);
				break;
		}
		for(y = nYmin; y <= nYmax; y++) {
			for(x = nXmin; x <= nXmax; x++) {
				// クリップ領域内なら描画
				if( (x >= hDraw->grClipRect.nXmin) && (x <= hDraw->grClipRect.nXmax) &&
					(y >= hDraw->grClipRect.nYmin) && (y <= hDraw->grClipRect.nYmax) ){
					GPIPlotPixel( hDraw, hDraw->hDrawVram, x, y, gcForeColor, GRASTER_OPERATION_REPLACE );
				}
			}
		}
	}
	return TRUE;
#endif
}

/*
 *	アルファベット->カナ変換テーブル
 */
#include "a2k.h"

/*
 *	アルファベット小文字(a-z)を大文字に変換する(A-Z)
 */
static GTCHAR	TOUPPER(GTCHAR chAlpha)
{
	if((chAlpha >= (GTCHAR)'a') && (chAlpha <= (GTCHAR)'z')) {
		chAlpha -= (GTCHAR)('a' - 'A');
	}

	return chAlpha;
}


/*
 *	<summary>	:	ローマ字変換を行う
 *
 *	<parameter>	:	(i)GTCHAR *pAlphaChar;	:変換前の文字列
 *					(o)GTCHAR **pKanaChar;	:変換後のカナ文字列(ヌルターミネート有り)
 *
 *	<return>	:	GPI_R2K_NONE(=0)	:マッチせず
 *					GPI_R2K_FIRST(=1)	:1文字マッチ
 *					GPI_R2K_SECOND(=2)	:2文字マッチ
 *					GPI_R2K_MATCH(=3)	:マッチ!!
 *
 *	<description>
 *				:
 *
 */
short GPIConvRomaToKana(GTCHAR *pAlphaChar, GTCHAR **pKanaChar)
{
	int			i;						/* 汎用ループカウンタ */
	short		nRetVal = GPI_R2K_NONE;	/* 戻り値 */

	/* 変換テーブル検索 */
	for(i = 0; tConvTbl[i].a[0] != 0x0000; i++) {
		/* 1文字目確認 */
		if(tConvTbl[i].a[0] == TOUPPER(pAlphaChar[0])) {
			if(tConvTbl[i].a[1] == 0x0000) {
				*pKanaChar = &tConvTbl[i].k[0];
				nRetVal = GPI_R2K_MATCH;
				break;
			}
			else if(pAlphaChar[1] == 0x0000) {
				nRetVal = GPI_R2K_FIRST;
				break;
			}
			/* 2文字目確認 */
			else if(tConvTbl[i].a[1] == TOUPPER(pAlphaChar[1])) {
				if(tConvTbl[i].a[2] == 0x0000) {
					*pKanaChar = &tConvTbl[i].k[0];
					nRetVal = GPI_R2K_MATCH;
					break;
				}
				else if(pAlphaChar[2] == 0x0000) {
					nRetVal = GPI_R2K_SECOND;
					break;
				}
				/* 3文字目確認 */
				else if(tConvTbl[i].a[2] == TOUPPER(pAlphaChar[2])) {
					*pKanaChar = &tConvTbl[i].k[0];
					nRetVal = GPI_R2K_MATCH;
					break;
				}
			}
		}
	}

	return nRetVal;
}
