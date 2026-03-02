/*
 * $(s)
 * ファイル名
 *			gpiimage.c
 *
 * 機能
 *			イメージデコード用のGPI関数群(拡張)
 *
 * 主関数
 *			GPILoadImage()		- イメージデータのロード(デコード)
 *			GPIReleaseImage()	- ロードしたイメージの解放
 *
 * 著作権
 *			Copyright(c) 2004-2005 International Laboratory Corp. 
 *
 * 履歴
 *          version   ( 作成/修正日 作成/修正者 )
 *          ---------------------------------------
 * @(h)     ver 1.60  ( '05.06.05   原          )
 *				- スタータキット正規版としては未対応
 *				- 各プラットフォーム毎に対応
 *
 */
#include <genifa.h>

short GPILoadImage( GRFHeader *pGHeaderSrc, GRFHeader **pGHeaderDst, unsigned short usResourceID )
{
	return FALSE;
}

short GPIReleaseImage( GRFHeader *pGHeader, unsigned short usResourceID )
{
	return TRUE;	/* 正常終了 */
}
