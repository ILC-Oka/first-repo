/******************************************************************************/
/*! 
 *	@mainpage
 *		GPI for Armadillo-840 <BR>
 */
/******************************************************************************/
/*! 
 * @file		gpigetfunctionaddress.c
 * @brief		関数ポインタテーブル設定関数
 * @author		ILC
 * @date		2014/04/22
 * @copyright	(c) 2014 International Laboratory Corporation.
*******************************************************************************
 *	@par		History
 *				- 2014/04/22
 *					-# 新規作成
*******************************************************************************
 *	@par		主関数
 *				- GPIGetFunctionAddress()	GPI関数アドレス取得処理
 */
/*****************************************************************************/
#include "genifa.h"

typedef unsigned long GUInt32;
typedef unsigned short GUInt16;
typedef unsigned char GUInt8;

typedef int GInt32;
typedef signed short GInt16;
typedef signed char GInt8;
	
#define G_TRUE 1
#define G_FALSE 0

/*-----------------------------------------------------------------------------
     GPIGetFunctionAddress
-----------------------------------------------------------------------------*/
/*!
 *	@brief			GPI関数アドレス取得処理
 *	@param[in]		nType		関数のアドレスを取得する関数種類
 *	@return			NULL		: 指定の関数をサポートしない
 *	@return			NULL以外	: 指定関数のアドレス
 *	@par			description
 */
void* GPIGetFunctionAddress(GInt32 nType)
{
	void *	vpFunc = NULL;		/* 戻り値(ファンクションアドレス)格納場所	*/

	switch(nType){
		/* フォント関連			*/
		case GPI_FUNC_INITFONT:
			vpFunc = (void *)&GPIInitFont;
			break;
		case GPI_FUNC_LOADFONT:
			vpFunc = (void *)&GPILoadFont;
			break;
		case GPI_FUNC_SETSIZE:
			vpFunc = (void *)&GPISetSize;
			break;
		case GPI_FUNC_GETSIZE:
			vpFunc = (void *)&GPIGetSize;
			break;
		case GPI_FUNC_SETFONTATTRIBUTE:
			vpFunc = (void *)&GPISetFontAttribute;
			break;
		case GPI_FUNC_GETFONTATTRIBUTE:
			vpFunc = (void *)&GPIGetFontAttribute;
			break;
		case GPI_FUNC_SETFONTUSERATTRIBUTE:
			vpFunc = (void *)&GPISetFontUserAttribute;
			break;
		case GPI_FUNC_GETFONTUSERATTRIBUTE:
			vpFunc = (void *)&GPIGetFontUserAttribute;
			break;
		case GPI_FUNC_GETFONTPATTERN:
			vpFunc = (void *)&GPIGetFontPattern;
			break;
		case GPI_FUNC_GETFONTSIZEINFO:
			vpFunc = (void *)&GPIGetFontSizeInfo;
			break;
		case GPI_FUNC_RELEASEFONT:
			vpFunc = (void *)&GPIReleaseFont;
			break;
		case GPI_FUNC_QUITFONT:
			vpFunc = (void *)&GPIQuitFont;
			break;
		case GPI_FUNC_SETWORKAREA:
			vpFunc = (void *)NULL;
			break;
		case GPI_FUNC_GETFONTCOUNT:
			vpFunc = (void *)&GPIGetFontCount;
			break;
		case GPI_FUNC_GETFONTINFORMATION:
			vpFunc = (void *)&GPIGetFontInformation;
			break;
		case GPI_FUNC_GETSTRINGLENGTH:
			vpFunc = (void *)&GPIGetStringLength;
			break;
		case GPI_FUNC_GETPREVCHAR:
			vpFunc = (void *)&GPIGetPrevChar;
			break;
		case GPI_FUNC_GETNEXTCHAR:
			vpFunc = (void *)&GPIGetNextChar;
			break;
#if 0		
		case GPI_FUNC_BEGINDRAW:
			vpFunc = (void *)&GPIBeginDraw;
			break;

		case GPI_FUNC_ENDDRAW:
			vpFunc = (void *)&GPIEndDraw;
			break;
#endif
#if 0
		/* カスタマイズ描画関連	*/
		case GPI_FUNC_LOADIMAGE:
			vpFunc = (void *)NULL;	/* 未対応	*/
			break;
		case GPI_FUNC_RELEASEIMAGE:
			vpFunc = (void *)NULL;	/* 未対応	*/
			break;
		/* アニメーション関連	*/
		case GPI_FUNC_BITBLTTRANSFORM:
			vpFunc = (void *)NULL;
			break;
		case GPI_FUNC_GETTRANSFORMRECT:
			vpFunc = (void *)NULL;
			break;
		/* キャレット関連 */
		case GPI_FUNC_SHOWCARET:
			vpFunc = (void *)NULL;
			break;
		/* GUIデータベース対応 >> */
		/* GUIデータベース関連 */
		case GPI_FUNC_INITDBSEMAPHORE:
			vpFunc = (void *)NULL;
			break;
		case GPI_FUNC_QUITDBSEMAPHORE:
			vpFunc = (void *)NULL;
			break;
		case GPI_FUNC_GETDBSEMAPHORE:
			vpFunc = (void *)NULL;
			break;
		case GPI_FUNC_RELEASEDBSEMAPHORE:
			vpFunc = (void *)NULL;
			break;
		/* GUIデータベース対応 << */
		case GPI_FUNC_CONVROMATOKANA:
			vpFunc = (void *)NULL;
			break;

#ifdef _UNICODE
		case GPI_FUNC_PREPROCESSSTRING:
			vpFunc = (void *)NULL;
			break;
#endif
		case GPI_FUNC_GETSTANDARDCHARHEIGHT:
			vpFunc = (void *)&GPIGetStandardCharHeight;
			break;
			
		case GPI_FUNC_GETSTANDARDCHARWIDTH:
			vpFunc = (void *)&GPIGetStandardCharWidth;
			break;
#endif /*#if 0*/
		default:
			/* No operate */
			break;
	}

	return vpFunc;
}
