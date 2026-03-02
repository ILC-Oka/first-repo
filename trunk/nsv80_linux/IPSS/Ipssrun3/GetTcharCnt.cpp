/**
* @file GetTcharCnt.c
* 指定した文字列の先頭文字が全角か半角かを判定する \n
* (WinBase.h)
*/

// ============================================================================

#define	_OPT_PROTOS
#include "IPSSCommonInclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

// ==========================================================================
//	関数宣言
// ==========================================================================

// ==========================================================================
//	変数宣言
// ==========================================================================
#ifdef _LINUX
extern COMMON_DATA		*wincmn;			// OS-9専用共通データモジュール
#endif

/////////////////////////////////////////////////////////////////////////////
/**
* GetTcharCntWの説明 (GetTcharCntのUNICODEパラメータ専用版) \n
* 文字列の先頭文字が半角か全角か判断して半角換算したの場合の文字数を返す \n
* 
* @param	WCHAR			*pStr		I:文字列のポインタ \n
*
* @return	short\n
* @return		0 : パラメータ異常
* @return		1 : 半角
* @return		2 : 全角
*
*/
short GetTcharCntW( WCHAR *pStr )
{
	WCHAR	wChkChar;
	short	nLen;

	/* パラメータチェック */
	if( pStr == NULL ){ return 0; }

	wChkChar = *pStr;	/* 先頭文字を取り出す */

	/* 半角／全角のコード判定はUNICODEの場合はシステム言語無関係 */
	if ( wChkChar <= 0x00FF ||								/* 通常の半角ｺｰﾄﾞ */
		 wChkChar == 0xF8F0 ||
		(wChkChar >= 0xFF61 && wChkChar <= 0xFF9F) ){		/* ｶﾀｶﾅ */
		nLen = 1;	/* 半角 */
#ifndef _LINUX /* Windowsでは全角のコード */
		if ( (wChkChar == 0x00B4) || (wChkChar == 0x00A8)  ||	/* [´],[¨] */
			 (wChkChar == 0x00B1) || (wChkChar == 0x00D7)  ||	/* [±],[×] */
			 (wChkChar == 0x00F7) || (wChkChar == 0x00B0)  ||	/* [÷],[°] */
			 (wChkChar == 0x00A7) ){							/* [§] */
			nLen = 2;	/* 全角 */
		}
#endif
	} else {
		nLen = 2;	/* 全角 */
	}

	/* 半角換算時の文字数を返す */
	return nLen;
}

/////////////////////////////////////////////////////////////////////////////
/**
* GetTcharCntの説明 \n
* 文字列の先頭文字が半角か全角か判断して半角の場合の文字数を返す \n
* 
* @param	TCHAR			*pStr		I:文字列のポインタ \n
*
* @return	short\n
* @return		0 : パラメータ異常
* @return		1 : 半角
* @return		2 : 全角
*
*/
short GetTcharCnt( TCHAR *pStr )
{
	short	nLen;

	/* パラメータチェック */
	if( pStr == NULL ){ return 0; }

#ifdef UNICODE
	nLen = GetTcharCntW( (WCHAR *)pStr );
#else
	unsigned char ucChkChar;
	ucChkChar = (unsigned char)*pStr;
	/* 半角／全角のコード判定をシステム言語ごとに分ける */
#ifdef _LINUX
	if ( wincmn->getnSysLangType() == LANG_JPN || wincmn->getnSysLangType() == LANG_CHN){
#else
	if ( 1 ){
#endif
		/// システム言語が日本語：SJISコードで確認
		if ( ((ucChkChar >= 0x81) && (ucChkChar < 0xA0)) ||
			 (ucChkChar >= 0xE0) ){
			nLen = 2;	/* 全角 */
		} else {
			nLen = 1;	/* 半角 */
		}
	} else {
		/// システム言語が英語：Multybyte時のLatin1は全て半角扱い
		nLen = 1;	/* 半角 */
	}
#endif

	/* 半角換算時の文字数を返す */
	return nLen;
}
