/*
 * $(s)
 * ファイル名
 *				gpipreprocessstring.cpp
 *
 * 機能
 *				アラビア語表示の際は、前変換の処理を行う。
 *
 * 主関数
 *				GPIPreProcessString
 *
 * 著作権
 *
 * 履歴
 *				version (作成/修正日　作成/修正者)
 *				---------------------------------------------
 * @(h)			ver 1.00 ('09.01.14   fanzy)
 *					-新規開発
 *
 */



#include "genifa.h"
#include "arabicconverter.h"

#ifdef	__cplusplus
extern "C" {
#endif//__cplusplus

/*
 * 機能
 *			アラビア語表示の際は、前変換の処理を行う。
 *
 * 形式
 *			void GPIPreProcessString( HGDRAW hDraw ,GTCHAR *pString, long lSize, 
 *									　GTCHAR *pConvString, long lConvSize )
 *
 * 引数
 *　　　　　HGDRAW hDraw：描画ハンドル
 *			GTCHAR *pString:前処理を行う文字列(i)
 *			long lSize： 前処理を行う文字数(i)
 *			GTCHAR *pConvString:前処理の結果を格納するバッファ(o)
 *          long lConvSize; 結果を格納するバッファのサイズ(文字数)(i)
 *
 * 戻り値
 *			なし
 *
 * 機能説明
 *
 * 履歴
 *          作成/改定日 担当者 改定内容
 *          ---------------------------------------------------------
 *          '09.01.14   fanzy   新規作成
 */
void GPIPreProcessString( HGDRAW hDraw ,GTCHAR *pString, long lSize, GTCHAR *pConvString, long lConvSize )
{
#ifdef _UNICODE
#ifdef _WINDLL
	PreprocessString( (const unsigned short*)pString, _gtslen(pString), (unsigned short*)pConvString, lConvSize );
#else
	/*[ILCD] [Gen3V220 アラビア語対応] fanzy 2009/01/19>>*/
	if (!hDraw || !pString || !pConvString) {
		return;
	}
	/*[ILCD] [Gen3V220 アラビア語対応] fanzy 2009/01/19<<*/

	HGFONT hFont = hDraw->hFont;
	GFontHandle *pFont = (GFontHandle *)hFont;
	if( !pFont ){
		return;
	}

	if( pFont->pgfaAttribute->ucDirection == GFONTATTR_RDIRECTION_R_TO_L ){
		PreprocessString( (const unsigned short*)pString, _gtslen(pString), (unsigned short*)pConvString, lConvSize );
	}
	else{
		_gtscpy( pConvString, pString );
	}
#endif
#endif
}
#ifdef	__cplusplus
}
#endif//__cplusplus
