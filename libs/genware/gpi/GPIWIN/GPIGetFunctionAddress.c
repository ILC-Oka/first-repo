/*
 * $(s)
 * ファイル名
 *			gpigetfunctionaddress.c
 *
 * 機能
 *			GPI関数エントリーアドレス取得
 *
 * 主関数
 *			GPIGetFunctionAddress()		- GPI関数エントリーアドレス取得
 *
 * 著作権
 *			Copyright(c) 2004-2005 International Laboratory Corp. 
 *
 * 履歴
 *          version   ( 作成/修正日 作成/修正者 )
 *          ---------------------------------------
 * @(h)     ver 1.60  ( '05.06.05   原          )
 *				- 各機能単位でブロックわけして整理
 *				- case文の中で安易にreturn文を使用しないように変更
 *
 */
#include <genifa.h>

/*
 *	summary:		GPI関数アドレス取得処理
 *
 *	parameter:		(i)int nType;		: 関数のアドレスを取得する関数種類
 *
 *	return:			NULL:指定の関数をサポートしない
 *					NULL以外:関数のアドレス
 */
void *GPIGetFunctionAddress( int nType )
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
			vpFunc = (void *)&GPISetWorkArea;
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
		/* カスタマイズ描画関連	*/
		case GPI_FUNC_LOADIMAGE:
			vpFunc = (void *)NULL;	/* 未対応	*/
			break;
		case GPI_FUNC_RELEASEIMAGE:
			vpFunc = (void *)NULL;	/* 未対応	*/
			break;
		/* アニメーション関連	*/
		case GPI_FUNC_BITBLTTRANSFORM:
			vpFunc = (void *)&GPIBitBltTransform;
			break;
		case GPI_FUNC_GETTRANSFORMRECT:
			vpFunc = (void *)&GPIGetTransformRect;
			break;
		/* キャレット関連 */
		case GPI_FUNC_SHOWCARET:
			vpFunc = (void *)&GPIShowCaret;
			break;
		/* GUIデータベース対応 >> */
		/* GUIデータベース関連 */
		case GPI_FUNC_INITDBSEMAPHORE:
			vpFunc = (void *)&GPIInitDBSemaphore;
			break;
		case GPI_FUNC_QUITDBSEMAPHORE:
			vpFunc = (void *)&GPIQuitDBSemaphore;
			break;
		case GPI_FUNC_GETDBSEMAPHORE:
			vpFunc = (void *)&GPIGetDBSemaphore;
			break;
		case GPI_FUNC_RELEASEDBSEMAPHORE:
			vpFunc = (void *)&GPIReleaseDBSemaphore;
			break;
		/* GUIデータベース対応 << */
		case GPI_FUNC_CONVROMATOKANA:
			vpFunc = (void *)&GPIConvRomaToKana;
			break;

		//case GPI_FUNC_BEGINDRAW:
		//	vpFunc = (void *)&GPIBeginDraw;
		//	break;

		//case GPI_FUNC_ENDDRAW:
		//	vpFunc = (void *)&GPIEndDraw;
		//	break;
//#ifdef _UNICODE
//		case GPI_FUNC_PREPROCESSSTRING:
//			vpFunc = (void *)&GPIPreProcessString;
//			break;
//#endif
		default:
			/* No operate */
			break;
	}

	return vpFunc;
}
