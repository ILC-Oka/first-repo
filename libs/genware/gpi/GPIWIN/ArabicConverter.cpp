/*
 * $(s)
 * ファイル名
 *				ArabicConverter.cpp
 *
 * 機能
 *				アラビア語表示の際は、前変の処理を行う。
 *
 * 主関数
 *				PreprocessString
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

#ifdef	__cplusplus
extern "C" {
#endif//__cplusplus

#include "ArabicConverter.h"

typedef struct _tagPREPROCESSSTRINGINFO{
	long lSrcCount;
	long lSrcPos;
	long lDestCount;
	long lDestPos;
	long lWorkCount;
	long lWorkPos;
	long lPreStartPos;
	long lStartPos;
	const unsigned short* pszSrc;
	unsigned short* pszDest;
	unsigned short* pszWork;
	unsigned short usPreString;
	unsigned short usChar[2];
	int nLineFeedCount;
}PREPROCESSSTRINGINFO;

typedef struct tagARABICCHARINFO{
	CombCharRep ccrCharRep;
	unsigned short usTransparent[MAX_TRANSPARENT_SIZE];
	long lTransparentCount;
}ARABICCHARINFO;


static void LineEndProcess( PREPROCESSSTRINGINFO* pppsInfo  );
static void LineFeedProcess( PREPROCESSSTRINGINFO* pppsInfo  );
static void RTOLProcess( PREPROCESSSTRINGINFO* pppsInfo  );
static void SpaceProcess( PREPROCESSSTRINGINFO* pppsInfo  );
static void SymbolProcess( PREPROCESSSTRINGINFO* pppsInfo  );
static void LTORProcess( PREPROCESSSTRINGINFO* pppsInfo  );


static long CopyArabicString(  const unsigned short* pszSrc, long lSrcCount, long lStartPos, long lEndPos, unsigned short* pszDest, long lDestCount, long lNowPos, int fReverseCopy );
static unsigned short ConvertBracket( unsigned short usChar );
static unsigned short ArabicTranslateInitialProcess( const unsigned short* pszSrc, long lSrcCount, long lEndPos, long* plSrcPos, unsigned short *pszDest, long lDestCount, long* plDestPos );
static unsigned short ArabicTranslateMedialProcess( const unsigned short* pszSrc, long lSrcCount, long lEndPos, long* plSrcPos, unsigned short *pszDest, long lDestCount, long* plDestPos );

static void CopyTransparentChar(  unsigned short *pszDest, long lDestCount, long* plDestPos, ARABICCHARINFO* crepChar );
static int CheckLineFeed( unsigned short usChar1, unsigned short usChar2 );
static int IsArabicChar( unsigned short usChar );
static int IsBracketsChar( unsigned short usUnicodeChar );
static int IsSpaceChar( unsigned short usUnicodeChar );
static int IsSymbolChar( unsigned short usUnicodeChar );
static long  GetCharRep( const unsigned short* pszUnicodeString, long lLength, long lNowPosition, CombCharRep *pCharRep  );
static long  GetArabicCharRep( const unsigned short* pszUnicodeString, long lLength, long lNowPosition, ARABICCHARINFO *pArabicCharInfo );

/*!
 @brief GENIFA表示文字列前処理関数

 表示する文字列に対し前処理を行う関数

 @param unsigned short* pszSrc:前処理を行う文字列
 @param long lSrcCount; 前処理を行う文字数
 @param unsigned short* pszDest:前処理の結果を格納するバッファ
 @param long lDestCount; 結果を格納するバッファのサイズ(文字数)
 @return 変換後の文字数

 @author T.Sota
 @date 2008.12.29 T.Sota : 新規作成
*/
long PreprocessString( const unsigned short* pszSrc, long lSrcCount, unsigned short* pszDest, long lDestCount )
{
	PREPROCESSSTRINGINFO ppsInfo;
	unsigned short usWorkBuffer[WORK_BUFFER_SIZE+1];

	/*[ILCD] [Gen3V220 アラビア語対応] fanzy 2009/01/19>>*/
	if (!pszSrc || !pszDest) {
		return 0;
	}
	/*[ILCD] [Gen3V220 アラビア語対応] fanzy 2009/01/19<<*/

	ppsInfo.lSrcPos = 0;
	ppsInfo.lStartPos = 0;
	ppsInfo.lPreStartPos = 0;
	ppsInfo.lDestPos = 0;
	ppsInfo.lWorkPos = 0;
	ppsInfo.pszSrc = pszSrc;
	ppsInfo.pszDest = pszDest;
	ppsInfo.pszWork = usWorkBuffer;
	ppsInfo.lSrcCount = lSrcCount;
	ppsInfo.lDestCount = lDestCount;
	ppsInfo.lWorkCount = WORK_BUFFER_SIZE;
	ppsInfo.usPreString = GPI_TEXT_TYPE_NOTHING;
	ppsInfo.usChar[0] = 0;
	ppsInfo.usChar[1] = 0;
	ppsInfo.nLineFeedCount = 0;

	for( ppsInfo.lSrcPos = 0; ppsInfo.lSrcPos < ppsInfo.lSrcCount; ppsInfo.lSrcPos++ ){
		ppsInfo.usChar[0] = ppsInfo.pszSrc[ppsInfo.lSrcPos];
		if( ppsInfo.lSrcPos < ppsInfo.lSrcCount - 1){
			ppsInfo.usChar[1] = ppsInfo.pszSrc[ppsInfo.lSrcPos+1];
		}else{
			ppsInfo.usChar[1] = 0;
		}

		if( ppsInfo.usChar[0] == (unsigned short)'\0' ){
			break;
		}

		/* 改行の確認 */
		ppsInfo.nLineFeedCount = CheckLineFeed( ppsInfo.usChar[0], ppsInfo.usChar[1] );
		if( ppsInfo.nLineFeedCount != 0 ){
			/* 改行あり */

			/* 1行の終了処理 */
			LineEndProcess( &ppsInfo  );
			/* 改行処理 */
			LineFeedProcess( &ppsInfo  );
		}
		else if( IsArabicChar( ppsInfo.usChar[0] ) || IsBracketsChar( ppsInfo.usChar[0] ) ){
			/* アラビア文字か括弧 */
			RTOLProcess( &ppsInfo  );
		}
		else if( IsSpaceChar( ppsInfo.usChar[0] ) ){
			/* 空白 */
			SpaceProcess( &ppsInfo  );
		}
		else if( IsSymbolChar( ppsInfo.usChar[0] ) ){
			/* 記号 */
			SymbolProcess( &ppsInfo  );
		}
		else{
			/* 上記以外 */
			LTORProcess( &ppsInfo  );
		}
	}

	/* 1行の終了処理 */
	LineEndProcess( &ppsInfo  );

	return ppsInfo.lDestPos;
}

/*!
 @brief 1行の終了処理

 １行の最後の文字区切りを変換してから、変換後の文字列は結果の格納するバッファーにコピー。工作バッファーの初期化。

 @param PREPROCESSSTRINGINFO* pppsInfo ：　前変換処理を行う文字列情報
 @return なし

 @author T.Sota
 @date 2008.12.29 T.Sota : 新規作成
*/
static void LineEndProcess( PREPROCESSSTRINGINFO* pppsInfo  ) 
{
	long lCopyIndex = 0;

	/*[ILCD] [Gen3V220 アラビア語対応] fanzy 2009/01/19>>*/
	if (!pppsInfo || !pppsInfo->pszSrc || !pppsInfo->pszWork || !pppsInfo->pszDest) {
		return ;
	}
	/*[ILCD] [Gen3V220 アラビア語対応] fanzy 2009/01/19<<*/

	/* 改行コード */
	switch( pppsInfo->usPreString ){
		case GPI_TEXT_TYPE_RTOL:			/* 右から左の場合 */
			/* 直前の文字までをコピー */
			pppsInfo->lWorkPos = CopyArabicString( pppsInfo->pszSrc, pppsInfo->lSrcCount, pppsInfo->lStartPos, pppsInfo->lSrcPos - 1, pppsInfo->pszWork, pppsInfo->lWorkCount, pppsInfo->lWorkPos, 0 );
			break;
		case GPI_TEXT_TYPE_LTOR:			/* 左から右の場合 */
			/* 直前の文字までを反転コピー */
			/*[ILCD] [Gen3V220 アラビア語対応] fanzy 2009/01/16>>*/
			if (pppsInfo->pszSrc[pppsInfo->lSrcPos - 1] == (unsigned short)'.'&& pppsInfo->lSrcPos - 2 >= pppsInfo->lStartPos) {
				pppsInfo->lWorkPos = CopyArabicString( pppsInfo->pszSrc, pppsInfo->lSrcCount, pppsInfo->lStartPos, pppsInfo->lSrcPos - 2, pppsInfo->pszWork, pppsInfo->lWorkCount, pppsInfo->lWorkPos, 1 );
				pppsInfo->pszWork[pppsInfo->lWorkPos++] = pppsInfo->pszSrc[pppsInfo->lSrcPos - 1];
			}else{
			pppsInfo->lWorkPos = CopyArabicString( pppsInfo->pszSrc, pppsInfo->lSrcCount, pppsInfo->lStartPos, pppsInfo->lSrcPos - 1, pppsInfo->pszWork, pppsInfo->lWorkCount, pppsInfo->lWorkPos, 1 );
			}
			//pppsInfo->lWorkPos = CopyArabicString( pppsInfo->pszSrc, pppsInfo->lSrcCount, pppsInfo->lStartPos, pppsInfo->lSrcPos - 1, pppsInfo->pszWork, pppsInfo->lWorkCount, pppsInfo->lWorkPos, 1 );
			/*[ILCD] [Gen3V220 アラビア語対応] fanzy 2009/01/16<<*/
			break;
		case GPI_TEXT_TYPE_LTORTOSPACE:		/* 空白の場合　*/
			if( pppsInfo->lPreStartPos != pppsInfo->lStartPos ){
				/* lPreStartPosからlStartPos-1の文字までを反転コピー */
				pppsInfo->lWorkPos = CopyArabicString( pppsInfo->pszSrc, pppsInfo->lSrcCount, pppsInfo->lPreStartPos, pppsInfo->lStartPos - 1, pppsInfo->pszWork, pppsInfo->lWorkCount, pppsInfo->lWorkPos, 1 );
			}
			/* lStartPos以降の文字をコピー */
			pppsInfo->lWorkPos = CopyArabicString( pppsInfo->pszSrc, pppsInfo->lSrcCount, pppsInfo->lStartPos, pppsInfo->lSrcPos - 1, pppsInfo->pszWork, pppsInfo->lWorkCount, pppsInfo->lWorkPos, 0 );
			break;
		case GPI_TEXT_TYPE_LTORTOSYMBOL:	/* 左から右の文字列→記号の場合　*/
			if( pppsInfo->lPreStartPos != pppsInfo->lStartPos ){
				/* lPreStartPosからlStartPos-1の文字までを反転コピー */
				pppsInfo->lWorkPos = CopyArabicString( pppsInfo->pszSrc, pppsInfo->lSrcCount, pppsInfo->lPreStartPos, pppsInfo->lStartPos - 1, pppsInfo->pszWork, pppsInfo->lWorkCount, pppsInfo->lWorkPos, 1 );
			}
			/* lStartPos以降の文字をコピー */
			pppsInfo->lWorkPos = CopyArabicString( pppsInfo->pszSrc, pppsInfo->lSrcCount, pppsInfo->lStartPos, pppsInfo->lSrcPos - 1, pppsInfo->pszWork, pppsInfo->lWorkCount, pppsInfo->lWorkPos, 0 );
			break;
		case GPI_TEXT_TYPE_SYMBOL:			/* 行の先頭から記号のみ場合　*/
			/* 直前の文字までを反転コピー */
			pppsInfo->lWorkPos = CopyArabicString( pppsInfo->pszSrc, pppsInfo->lSrcCount, pppsInfo->lStartPos, pppsInfo->lSrcPos - 1, pppsInfo->pszWork, pppsInfo->lWorkCount, pppsInfo->lWorkPos, 1 );
			break;
		case GPI_TEXT_TYPE_NOTHING:			/* 行の先頭文字 */
			break;
		default:			/* その他 */
			break;
	}

	pppsInfo->usPreString = GPI_TEXT_TYPE_NOTHING;
	for( lCopyIndex = 0; pppsInfo->lDestPos < pppsInfo->lDestCount && lCopyIndex < pppsInfo->lWorkPos; lCopyIndex++, pppsInfo->lDestPos++ ){
		pppsInfo->pszDest[pppsInfo->lDestPos] = pppsInfo->pszWork[lCopyIndex];
	}
	if( pppsInfo->lDestPos < pppsInfo->lDestCount ){
		pppsInfo->pszDest[pppsInfo->lDestPos] = (unsigned short)'\0';
	}
	pppsInfo->lWorkPos = 0;
}

/*!
 @brief 改行処理する。

 改行コードをコピーする。

 @param PREPROCESSSTRINGINFO* pppsInfo ：　前変換処理を行う文字列情報
 @return なし

 @author T.Sota
 @date 2008.12.29 T.Sota : 新規作成
*/
static void LineFeedProcess( PREPROCESSSTRINGINFO* pppsInfo  ) 
{
	/*[ILCD] [Gen3V220 アラビア語対応] fanzy 2009/01/19>>*/
	if (!pppsInfo || !pppsInfo->pszDest || !pppsInfo->pszSrc) {
		return ;
	}
	/*[ILCD] [Gen3V220 アラビア語対応] fanzy 2009/01/19<<*/

	/* 改行コードのコピー */
	switch( pppsInfo->nLineFeedCount ){
		case 1:
			if( pppsInfo->lDestPos < pppsInfo->lDestCount ){
				pppsInfo->pszDest[pppsInfo->lDestPos++] = pppsInfo->pszSrc[pppsInfo->lSrcPos];
			}
			break;
		case 2:
			if( pppsInfo->lDestPos < pppsInfo->lDestCount ){
				pppsInfo->pszDest[pppsInfo->lDestPos++] = pppsInfo->pszSrc[pppsInfo->lSrcPos];
			}
			pppsInfo->lSrcPos++;
			if( pppsInfo->lDestPos < pppsInfo->lDestCount ){
				pppsInfo->pszDest[pppsInfo->lDestPos++] = pppsInfo->pszSrc[pppsInfo->lSrcPos];
			}
			break;
		default:
			break;
	}
}

/*!
 @brief 右書き出し文字の場合は、前変換処理として以下の処理を行う。
 文字区切りを取得して、文字を変換してから、コピーする

 @param PREPROCESSSTRINGINFO* pppsInfo ：　前変換処理を行う文字列情報
 @return なし

 @author T.Sota
 @date 2008.12.29 T.Sota : 新規作成
*/
static void RTOLProcess( PREPROCESSSTRINGINFO* pppsInfo  )
{
	/*[ILCD] [Gen3V220 アラビア語対応] fanzy 2009/01/19>>*/
	if (!pppsInfo || !pppsInfo->pszWork || !pppsInfo->pszSrc) {
		return ;
	}
	/*[ILCD] [Gen3V220 アラビア語対応] fanzy 2009/01/19<<*/

	/* 右から左 */
	switch( pppsInfo->usPreString ){
		case GPI_TEXT_TYPE_RTOL:			/* 右から左の場合 */
			/* 無処理 */
			break;
		case GPI_TEXT_TYPE_LTOR:			/* 左から右の場合 */
			/* 直前の文字までを反転コピー */
			pppsInfo->lWorkPos = CopyArabicString( pppsInfo->pszSrc, pppsInfo->lSrcCount, pppsInfo->lStartPos, pppsInfo->lSrcPos - 1, pppsInfo->pszWork, pppsInfo->lWorkCount, pppsInfo->lWorkPos, 1 );
			pppsInfo->lStartPos = pppsInfo->lSrcPos;
			pppsInfo->lPreStartPos = pppsInfo->lStartPos;
			pppsInfo->usPreString = GPI_TEXT_TYPE_RTOL;
			break;
		case GPI_TEXT_TYPE_LTORTOSPACE:		/* 左から右の文字列→空白の場合　*/
		case GPI_TEXT_TYPE_LTORTOSYMBOL:	/* 左から右の文字列→記号の場合　*/
			if( pppsInfo->lPreStartPos != pppsInfo->lStartPos ){
				/* lPreStartPosからlStartPos-1の文字までを反転コピー */
				pppsInfo->lWorkPos = CopyArabicString( pppsInfo->pszSrc, pppsInfo->lSrcCount, pppsInfo->lPreStartPos, pppsInfo->lStartPos - 1, pppsInfo->pszWork, pppsInfo->lWorkCount, pppsInfo->lWorkPos, 1 );
				pppsInfo->lPreStartPos = pppsInfo->lStartPos;
			}
			/* 直前文字は右から左として処理 */
			pppsInfo->usPreString = GPI_TEXT_TYPE_RTOL;
			break;
		case GPI_TEXT_TYPE_SYMBOL:			/* 行の先頭から記号のみ場合　*/
			/* 直前文字は右から左として処理 */
			pppsInfo->usPreString = GPI_TEXT_TYPE_RTOL;
			break;
		case GPI_TEXT_TYPE_NOTHING:			/* 行の先頭文字 */
			pppsInfo->lStartPos = pppsInfo->lSrcPos;
			pppsInfo->lPreStartPos = pppsInfo->lStartPos;
			pppsInfo->usPreString = GPI_TEXT_TYPE_RTOL;
			break;
		default:			/* その他 */
			break;
	}
}

/*!
 @brief 空白の場合は、前変換処理として以下の処理を行う。
 文字区切りを取得して、文字を変換してから、コピーする

 @param PREPROCESSSTRINGINFO* pppsInfo ：　前変換処理を行う文字列情報
 @return なし

 @author T.Sota
 @date 2008.12.29 T.Sota : 新規作成
*/
static void SpaceProcess( PREPROCESSSTRINGINFO* pppsInfo  )
{
	/*[ILCD] [Gen3V220 アラビア語対応] fanzy 2009/01/19>>*/
	if (!pppsInfo || !pppsInfo->pszWork || !pppsInfo->pszSrc) {
		return ;
	}
	/*[ILCD] [Gen3V220 アラビア語対応] fanzy 2009/01/19<<*/

	/* 空白 */
	switch( pppsInfo->usPreString ){
		case GPI_TEXT_TYPE_RTOL:			/* 右から左の場合 */
			/* 無処理 */
			break;
		case GPI_TEXT_TYPE_LTOR:			/* 左から右の場合 */
			pppsInfo->lPreStartPos = pppsInfo->lStartPos;
			pppsInfo->lStartPos = pppsInfo->lSrcPos;
			/* 空白に設定 */
			pppsInfo->usPreString = GPI_TEXT_TYPE_LTORTOSPACE;
			break;
		case GPI_TEXT_TYPE_LTORTOSPACE:		/* 左から右の文字列→空白の場合　*/
		case GPI_TEXT_TYPE_LTORTOSYMBOL:	/* 左から右の文字列→記号の場合　*/
			if( pppsInfo->lPreStartPos != pppsInfo->lStartPos ){
				/* lPreStartPosからlStartPos-1の文字までを反転コピー */
				pppsInfo->lWorkPos = CopyArabicString( pppsInfo->pszSrc, pppsInfo->lSrcCount, pppsInfo->lPreStartPos, pppsInfo->lStartPos - 1, pppsInfo->pszWork, pppsInfo->lWorkCount, pppsInfo->lWorkPos, 1 );
				pppsInfo->lPreStartPos = pppsInfo->lStartPos;
			}
			/* 直前文字は右から左として処理 */
			pppsInfo->usPreString = GPI_TEXT_TYPE_RTOL;
			break;
		case GPI_TEXT_TYPE_SYMBOL:			/* 行の先頭から記号のみ場合　*/
			/* 直前文字は右から左として処理 */
			pppsInfo->usPreString = GPI_TEXT_TYPE_RTOL;
			break;
		case GPI_TEXT_TYPE_NOTHING:			/* 行の先頭文字 */
			pppsInfo->lStartPos = pppsInfo->lSrcPos;
			pppsInfo->lPreStartPos = pppsInfo->lStartPos;
			pppsInfo->usPreString = GPI_TEXT_TYPE_RTOL;
			break;
		default:		/* その他 */
			break;
	}
}

/*!
 @brief 記号の場合は、前変換処理として以下の処理を行う。
 文字区切りを取得して、文字を変換してから、コピーする

 @param PREPROCESSSTRINGINFO* pppsInfo ：　前変換処理を行う文字列情報
 @return なし

 @author T.Sota
 @date 2008.12.29 T.Sota : 新規作成
*/
static void SymbolProcess( PREPROCESSSTRINGINFO* pppsInfo  )
{
	/*[ILCD] [Gen3V220 アラビア語対応] fanzy 2009/01/19>>*/
	if (!pppsInfo || !pppsInfo->pszWork || !pppsInfo->pszSrc) {
		return ;
	}
	/*[ILCD] [Gen3V220 アラビア語対応] fanzy 2009/01/19<<*/


	/* 記号 */
	switch( pppsInfo->usPreString ){
		case GPI_TEXT_TYPE_RTOL:			/* 右から左の場合 */
			/* 無処理 */
			break;
		case GPI_TEXT_TYPE_LTOR:			/* 左から右の場合 */
			pppsInfo->lPreStartPos = pppsInfo->lStartPos;
			pppsInfo->lStartPos = pppsInfo->lSrcPos;
			/* 中立に設定 */
			pppsInfo->usPreString = GPI_TEXT_TYPE_LTORTOSYMBOL;
			break;
		case GPI_TEXT_TYPE_LTORTOSPACE:		/* 左から右の文字列→空白の場合　*/
			if( pppsInfo->lPreStartPos != pppsInfo->lStartPos ){
				/* lPreStartPosからlStartPos-1の文字までを反転コピー */
				pppsInfo->lWorkPos = CopyArabicString( pppsInfo->pszSrc, pppsInfo->lSrcCount, pppsInfo->lPreStartPos, pppsInfo->lStartPos - 1, pppsInfo->pszWork, pppsInfo->lWorkCount, pppsInfo->lWorkPos, 1 );
				pppsInfo->lPreStartPos = pppsInfo->lStartPos;
			}
			pppsInfo->usPreString = GPI_TEXT_TYPE_RTOL;
			break;
		case GPI_TEXT_TYPE_LTORTOSYMBOL:	/* 左から右の文字列→記号の場合　*/
			break;
		case GPI_TEXT_TYPE_SYMBOL:			/* 行の先頭から記号のみ場合　*/
			/* 無処理 */
			break;
		case GPI_TEXT_TYPE_NOTHING:			/* 行の先頭文字 */
			pppsInfo->lStartPos = pppsInfo->lSrcPos;
			pppsInfo->lPreStartPos = pppsInfo->lStartPos;
			pppsInfo->usPreString = GPI_TEXT_TYPE_SYMBOL;
			break;
		default:		/* その他 */
			break;
	}
}

/*!
 @brief 左書き出し文字の場合は、前変換処理として以下の処理を行う。
 文字区切りを取得して、文字を変換してから、コピーする

 @param PREPROCESSSTRINGINFO* pppsInfo ：　前変換処理を行う文字列情報
 @return なし

 @author T.Sota
 @date 2008.12.29 T.Sota : 新規作成
*/
static void LTORProcess( PREPROCESSSTRINGINFO* pppsInfo  )
{
	/*[ILCD] [Gen3V220 アラビア語対応] fanzy 2009/01/19>>*/
	if (!pppsInfo || !pppsInfo->pszWork || !pppsInfo->pszSrc) {
		return ;
	}
	/*[ILCD] [Gen3V220 アラビア語対応] fanzy 2009/01/19<<*/

	/* 左から右 */
	switch( pppsInfo->usPreString ){
		case GPI_TEXT_TYPE_RTOL:			/* 右から左の場合 */
			/* 直前の文字までをコピー */
			pppsInfo->lWorkPos = CopyArabicString( pppsInfo->pszSrc, pppsInfo->lSrcCount, pppsInfo->lStartPos, pppsInfo->lSrcPos - 1, pppsInfo->pszWork, pppsInfo->lWorkCount, pppsInfo->lWorkPos, 0 );
			pppsInfo->lStartPos = pppsInfo->lSrcPos;
			pppsInfo->lPreStartPos = pppsInfo->lStartPos;
			pppsInfo->usPreString = GPI_TEXT_TYPE_LTOR;
			break;
		case GPI_TEXT_TYPE_LTOR:			/* 左から右の場合 */
			/* 無処理 */
			break;
		case GPI_TEXT_TYPE_LTORTOSPACE:		/* 左から右の文字列→空白の場合　*/
		case GPI_TEXT_TYPE_LTORTOSYMBOL:	/* 左から右の文字列→記号の場合　*/
			/* 直前文字は左から右として処理 */
			pppsInfo->lStartPos = pppsInfo->lPreStartPos;
			pppsInfo->usPreString = GPI_TEXT_TYPE_LTOR;
			break;
		case GPI_TEXT_TYPE_SYMBOL:			/* 行の先頭から記号のみ場合　*/
			/* 直前の文字までをコピー */
			pppsInfo->lWorkPos = CopyArabicString( pppsInfo->pszSrc, pppsInfo->lSrcCount, pppsInfo->lStartPos, pppsInfo->lSrcPos - 1, pppsInfo->pszWork, pppsInfo->lWorkCount, pppsInfo->lWorkPos, 0 );
			pppsInfo->lStartPos = pppsInfo->lSrcPos;
			pppsInfo->lPreStartPos = pppsInfo->lStartPos;
			pppsInfo->usPreString = GPI_TEXT_TYPE_LTOR;
			break;
		case GPI_TEXT_TYPE_NOTHING:			/* 行の先頭文字 */
			pppsInfo->lStartPos = pppsInfo->lSrcPos;
			pppsInfo->lPreStartPos = pppsInfo->lStartPos;
			pppsInfo->usPreString = GPI_TEXT_TYPE_LTOR;
			break;
		default:		/* その他 */
			break;
	}
}

/*!
 @brief 文字の区切りの処理として以下の処理を行う。
 
 @param unsigned short* pszSrc:前処理を行う文字列
 @param lSrcCount： 前処理を行う文字数
 @param long lStartPos：文字区切りの頭
 @param long lEndPos：文字区切りの尾
 @param unsigned short* pszDest:前処理の結果を格納するバッファ
 @param long lDestCount： 結果を格納するバッファのサイズ(文字数)
 @param long lNowPos: 結果を格納するバッファの文字数
 @param int fReverseCopy：反転コピーかどうかの判断
 @return 結果を格納するバッファの文字数

 @author T.Sota
 @date 2008.12.29 T.Sota : 新規作成
*/
static long CopyArabicString( const unsigned short* pszSrc, long lSrcCount, long lStartPos, long lEndPos, unsigned short* pszDest, long lDestCount, long lNowPos, int fReverseCopy )
{
	/*[ILCD] [Gen3V220 アラビア語対応] fanzy 2009/01/19>>*/
	if (!pszSrc || !pszDest) {
		return lNowPos;
	}
	/*[ILCD] [Gen3V220 アラビア語対応] fanzy 2009/01/19<<*/

	long  lIndex = 0;
	unsigned short usState = 0;
	
	if( fReverseCopy ){
		/* 反転コピー */
		/*[ILCD] [Gen3V220 アラビア語対応] fanzy 2009/01/16>>*/
		if (pszSrc[lStartPos] == (unsigned short)'.') {
			pszDest[lNowPos++] = pszSrc[lStartPos++];
			while (pszSrc[lStartPos] == (unsigned short)' ') {
				pszDest[lNowPos++] = pszSrc[lStartPos++];
			}
		}
		/*[ILCD] [Gen3V220 アラビア語対応] fanzy 2009/01/16<<*/
		for( lIndex = lEndPos; lIndex >= lStartPos; lIndex-- ){
			/* 反転コピーの場合は、左から右に読む文字列のためそのままコピー */
			pszDest[lNowPos++] = pszSrc[lIndex];
		}
	}else{
		/* コピー */
		usState = COPY_PROCESS_STATE_INITIAL;
		for( lIndex = lStartPos; lIndex <= lEndPos; lIndex++ ){
			/* コピーの場合は、右から左に読む文字列のため変換コピー */

			if( usState == COPY_PROCESS_STATE_INITIAL ){
				/* 文字の区切りの先頭 */
				usState = ArabicTranslateInitialProcess( pszSrc, lSrcCount, lEndPos, &lIndex, pszDest, lDestCount, &lNowPos );
			}
			else if( usState == COPY_PROCESS_STATE_MEDIAL ){
				/* 文字の区切りの途中 */
				usState = ArabicTranslateMedialProcess( pszSrc, lSrcCount, lEndPos, &lIndex, pszDest, lDestCount, &lNowPos );
			}
		}
	}
	
	return lNowPos;
}

/*!
 @brief アラビア語表示の際は、括弧変換処理する
	括弧文字コードを表示用括弧文字コードに変換

 @unsigned short usChar:前処理を行う文字
 @return 変換後の文字

 @author T.Sota
 @date 2008.12.29 T.Sota : 新規作成
*/
static unsigned short ConvertBracket( unsigned short usChar )
{
	switch( usChar ){
		case (unsigned short)'(':
			return (unsigned short)')';
		case (unsigned short)')':
			return (unsigned short)'(';
		case (unsigned short)'{':
			return (unsigned short)'}';
		case (unsigned short)'}':
			return (unsigned short)'{';
		case (unsigned short)'[':
			return (unsigned short)']';
		case (unsigned short)']':
			return (unsigned short)'[';
		case (unsigned short)'<':
			return (unsigned short)'>';
		case (unsigned short)'>':
			return (unsigned short)'<';
		default:
			break;
	}
	return usChar;
}

/*!
 @brief 文字の区切りの先頭文字の処理として以下の処理を行う。
	この変換処理のフラグと文字情報にによれば、アラビア文字コードを表示用文字コードに変換

 @param unsigned short* pszSrc:前処理を行う文字列
 @param lSrcCount： 前処理を行う文字数
 @param long lEndPos：文字区切りの尾
 @param long* plSrcPos:前処理を行う文字の位置
 @param unsigned short* pszDest:前処理の結果を格納するバッファ
 @param long lDestCount： 結果を格納するバッファのサイズ(文字数)
 @param long* plDestPos: 結果を格納するバッファの文字数
 @return 次の変換処理のフラグ

 @author T.Sota
 @date 2008.12.29 T.Sota : 新規作成
*/
static unsigned short ArabicTranslateInitialProcess( const unsigned short* pszSrc, long lSrcCount, long lEndPos, long* plSrcPos, unsigned short *pszDest, long lDestCount, long* plDestPos )
{
	long lTransparentIndex = 0;
	long lCharCombSize = 0;
	long lNextCharCombSize = 0;
	unsigned short usChar = 0;
	unsigned short usNextChar = 0;
	ARABICCHARINFO crepChar;
	ARABICCHARINFO crepNextChar;

	/*[ILCD] [Gen3V220 アラビア語対応] fanzy 2009/01/19>>*/
	if (!pszDest || !pszSrc ||!plSrcPos || !plDestPos) {
		return COPY_PROCESS_STATE_INITIAL;
	}
	/*[ILCD] [Gen3V220 アラビア語対応] fanzy 2009/01/19>>*/
	
	usChar = pszSrc[*plSrcPos];
	/* 1文字目がアラビア文字か */
	if( !IsArabicChar(usChar) ){
		pszDest[(*plDestPos)++] = ConvertBracket(usChar);
		return COPY_PROCESS_STATE_INITIAL;
	}

	lCharCombSize = GetArabicCharRep( pszSrc, lSrcCount, *plSrcPos, &crepChar  );
	if( lCharCombSize ){
		*plSrcPos += lCharCombSize-1;
	}

	/* 1文字目が先を持つか */
	if( crepChar.ccrCharRep.usInitial == NIL ){
		/* 1文字目が左接形を持たないため、単独系 */
		pszDest[(*plDestPos)++] = crepChar.ccrCharRep.usIsolated;
		CopyTransparentChar( pszDest, lDestCount, plDestPos, &crepChar );
		return COPY_PROCESS_STATE_INITIAL;
	}

	if( *plSrcPos < lEndPos ){
		usNextChar = pszSrc[(*plSrcPos)+1];
		lNextCharCombSize = GetArabicCharRep( pszSrc, lSrcCount, (*plSrcPos)+1, &crepNextChar  );
	}else{
		usNextChar = 0;
		lNextCharCombSize = 0;
	}
				
	/* 2文字目がアラビア文字か */
	if( !IsArabicChar(usNextChar) ){
		/* 2文字目がアラビア文字でないため、単独系 */
		pszDest[(*plDestPos)++] = crepChar.ccrCharRep.usIsolated;
		CopyTransparentChar( pszDest, lDestCount, plDestPos, &crepChar );
		return COPY_PROCESS_STATE_INITIAL;
	}

	/* 2文字目が尾を持つか */
	if( crepNextChar.ccrCharRep.usFinal == NIL ){
		/* 2文字目が右接形を持たないため、単独系 */
		pszDest[(*plDestPos)++] = crepChar.ccrCharRep.usIsolated;
		CopyTransparentChar( pszDest, lDestCount, plDestPos, &crepChar );
		return COPY_PROCESS_STATE_INITIAL;
	}
	else{
		/* 2文字目が右接形を持つため、1文字目は左接形 */
		pszDest[(*plDestPos)++] = crepChar.ccrCharRep.usInitial;
		CopyTransparentChar( pszDest, lDestCount, plDestPos, &crepChar );
		return COPY_PROCESS_STATE_MEDIAL;
	}

	return COPY_PROCESS_STATE_INITIAL;
}

/*!
 @brief 文字の区切りの途中文字の処理として以下の処理を行う。
	この変換処理のフラグと文字情報にによれば、アラビア文字コードを表示用文字コードに変換
	
 @param unsigned short* pszSrc:前処理を行う文字列
 @param lSrcCount： 前処理を行う文字数
 @param long lEndPos：文字区切りの尾
 @param long* plSrcPos:前処理を行う文字の位置
 @param unsigned short* pszDest:前処理の結果を格納するバッファ
 @param long lDestCount： 結果を格納するバッファのサイズ(文字数)
 @param long* plDestPos: 結果を格納するバッファの文字数
 @return 次の変換処理のフラグ

 @author T.Sota
 @date 2008.12.29 T.Sota : 新規作成
*/
static unsigned short ArabicTranslateMedialProcess( const unsigned short* pszSrc, long lSrcCount, long lEndPos, long* plSrcPos, unsigned short *pszDest, long lDestCount, long* plDestPos )
{
	long lCharCombSize = 0;
	long lNextCharCombSize = 0;
	unsigned short usChar = 0;
	unsigned short usNextChar = 0;
	ARABICCHARINFO crepChar;
	ARABICCHARINFO crepNextChar;

	/*[ILCD] [Gen3V220 アラビア語対応] fanzy 2009/01/19>>*/
	if (!pszDest || !pszSrc ||!plSrcPos || !plDestPos) {
		return COPY_PROCESS_STATE_INITIAL;
	}
	/*[ILCD] [Gen3V220 アラビア語対応] fanzy 2009/01/19>>*/

	usChar = pszSrc[*plSrcPos];

	/* 1文字目の変化情報取得 */
	lCharCombSize = GetArabicCharRep( pszSrc, lSrcCount, (*plSrcPos), &crepChar  );
	if( lCharCombSize ){
		(*plSrcPos) += lCharCombSize-1;
	}

	/* 1文字目が中を持つか */
	if( crepChar.ccrCharRep.usMedial == NIL ){
		/* 1文字目が中接形を持たないため、1文字目は右接形 */
		pszDest[(*plDestPos)++] = crepChar.ccrCharRep.usFinal;
		CopyTransparentChar( pszDest, lDestCount, plDestPos, &crepChar );
		return COPY_PROCESS_STATE_INITIAL;
	}
				
	/* 2文字目の変化情報取得 */
	if( *plSrcPos < lEndPos ){
		usNextChar = pszSrc[(*plSrcPos)+1];
		lNextCharCombSize = GetArabicCharRep( pszSrc, lSrcCount, (*plSrcPos)+1, &crepNextChar  );
	}else{
		usNextChar = 0;
		lNextCharCombSize = 0;
	}
				
	/* 2文字目がアラビア文字か */
	if( !IsArabicChar(usNextChar) ){
		/* 3文字目がアラビア文字でないため、1文字目は右接形 */
		pszDest[(*plDestPos)++] = crepChar.ccrCharRep.usFinal;
		CopyTransparentChar( pszDest, lDestCount, plDestPos, &crepChar );
		return COPY_PROCESS_STATE_INITIAL;
	}
				
	/* 2文字目が尾を持つか */
	if( crepNextChar.ccrCharRep.usFinal == NIL ){
		/* 2文字目が右接形を持たないため、1文字目は右接形 */
		pszDest[(*plDestPos)++] = crepChar.ccrCharRep.usFinal;
		CopyTransparentChar( pszDest, lDestCount, plDestPos, &crepChar );
		return COPY_PROCESS_STATE_INITIAL;
	}
	else{
		/* 2文字目が右接形を持つため、1文字目は中接形 */
		pszDest[(*plDestPos)++] = crepChar.ccrCharRep.usMedial;
		CopyTransparentChar( pszDest, lDestCount, plDestPos, &crepChar );
		return COPY_PROCESS_STATE_MEDIAL;
	}
}

/*!
 @brief 透明文字をコピーする

 結果を格納するバッファに透明文字をコピーする

 @param unsigned short* pszDest:　前処理の結果を格納するバッファ
 @param long lDestCount：		　結果を格納するバッファのサイズ(文字数)
 @param long* plDestPos：		　結果を格納するバッファの文字数
 @param  ARABICCHARINFO* crepChar：アラビア文字の情報
 @return なし

 @author T.Sota
 @date 2008.12.29 T.Sota : 新規作成
*/
static void CopyTransparentChar(  unsigned short *pszDest, long lDestCount, long* plDestPos, ARABICCHARINFO* crepChar )
{
	long lIndex = 0;

	/*[ILCD] [Gen3V220 アラビア語対応] fanzy 2009/01/19>>*/
	if (!pszDest || !plDestPos ||!crepChar ) {
		return ;
	}
	/*[ILCD] [Gen3V220 アラビア語対応] fanzy 2009/01/19>>*/

	for( lIndex = 0; lIndex < crepChar->lTransparentCount  && *plDestPos < lDestCount; lIndex++, (*plDestPos)++ ){
		pszDest[*plDestPos] = crepChar->usTransparent[lIndex];
	}
}

/*!
 @brief 改行する文字判断関数

 渡された文字が改行する文字かどうか判断
 
 @param unsigned short usChar1: 判断を行う文字コード(ユニコード)
 @param unsigned short usChar2: 判断を行う文字コード(ユニコード)
 @return アラビア文字かどうかの判断結果
			0:非改行する文字
			1:'\n'
			2:'\n\r'か'\r\n'

 @author T.Sota
 @date 2008.12.29 T.Sota : 新規作成
*/
static int CheckLineFeed( unsigned short usChar1, unsigned short usChar2 )
{
	if( usChar1 == (unsigned short)'\r' && usChar2 == (unsigned short)'\n' ){
		return 2;
	}
	else if( usChar1 == (unsigned short)'\n' && usChar2 == (unsigned short)'\r' ){
		return 2;
	}
	else if( usChar1 == (unsigned short)'\n' && usChar2 != (unsigned short)'\r' ){
		return 1;
	}
	return 0;
}

/*!
 @brief アラビア文字判断関数

 渡された文字がアラビア文字かどうか判断

 @param unsigned short usUnicodeChar: 判断を行う文字コード(ユニコード)
 @return アラビア文字かどうかの判断結果
			0:非アラビア文字
			1:アラビア文字

 @author T.Sota
 @date 2008.12.29 T.Sota : 新規作成
*/
static int IsArabicChar( unsigned short usUnicodeChar )
{
	/* 渡された文字が特定の範囲内かどうかで判断 */
	if( 0x0600 <= usUnicodeChar && 0x06FF >= usUnicodeChar ){
		return 1;
	}
	return 0;
}

/*!
 @brief 括弧判断関数

 渡された文字が括弧かどうか判断

 @param unsigned short usUnicodeChar: 判断を行う文字コード(ユニコード)
 @return 括弧かどうかの判断結果
			0:非括弧文字
			1:括弧文字

 @author T.Sota
 @date 2008.12.29 T.Sota : 新規作成
*/
static int IsBracketsChar( unsigned short usUnicodeChar )
{
	switch( usUnicodeChar ){
		case (unsigned short)'(':
		case (unsigned short)')':
		case (unsigned short)'<':
		case (unsigned short)'>':
		case (unsigned short)'{':
		case (unsigned short)'}':
		case (unsigned short)'[':
		case (unsigned short)']':
			return 1;
		default:
			break;
	}
	return 0;
}

/*!
 @brief 括弧判断関数

 渡された文字が空白かどうか判断

 @param unsigned short usUnicodeChar: 判断を行う文字コード(ユニコード)
 @return 空白かどうかの判断結果
			0:非空白文字
			1:空白文字

 @author T.Sota
 @date 2008.12.29 T.Sota : 新規作成
*/
static int IsSpaceChar( unsigned short usUnicodeChar )
{
	if( (unsigned short)' ' == usUnicodeChar ){
		return 1;
	}
	return 0;
}

/*!
 @brief 記号判断関数

 渡された文字が記号かどうか判断

 @param unsigned short usUnicodeChar: 判断を行う文字コード(ユニコード)
 @return 記号かどうかの判断結果
			0:非記号文字
			1:記号文字

 @author T.Sota
 @date 2008.12.29 T.Sota : 新規作成
*/
static int IsSymbolChar( unsigned short usUnicodeChar )
{
	return 0;
}

/*!
 @brief アラビア表示コード取得関数

 渡されたユニコード文字の表示コードの取得

 @param unsigned short usUnicodeChar: 取得のキーとなる文字コード(ユニコード)
 @return 渡された文字コードに対応するアラビア文字の表示系情報
 @author T.Sota
 @date 2008.12.29 T.Sota : 新規作成
*/
static long  GetCharRep( const unsigned short* pszUnicodeString, long lLength, long lNowPosition, CombCharRep *pCharRep )
{
	int nIndex = 0;
	CombCharRep crNil={0,{NIL,NIL,NIL,NIL},NIL,NIL,NIL,NIL};

	/*[ILCD] [Gen3V220 アラビア語対応] fanzy 2009/01/19>>*/
	if (!pszUnicodeString || !pCharRep) {
		*pCharRep = crNil;
		return pCharRep->lCombSize;
	}
	/*[ILCD] [Gen3V220 アラビア語対応] fanzy 2009/01/19<<*/

	if( !IsArabicChar( pszUnicodeString[lNowPosition] ) ){
		*pCharRep = crNil;
		return pCharRep->lCombSize;
	}

	for( nIndex = 0; charsMap[nIndex].usUnicode[0] != NIL; nIndex++ ){
		switch( charsMap[nIndex].lCombSize ){
			case 1:
				if( charsMap[nIndex].usUnicode[0] == pszUnicodeString[lNowPosition] ){
					*pCharRep = charsMap[nIndex];
					return pCharRep->lCombSize;
				}
				break;
			case 2:
				if( lNowPosition + 1 < lLength ){
					if( charsMap[nIndex].usUnicode[0] == pszUnicodeString[lNowPosition] &&
						charsMap[nIndex].usUnicode[1] == pszUnicodeString[lNowPosition+1] ){
						*pCharRep = charsMap[nIndex];
						return pCharRep->lCombSize;
					}
				}
				break;
			case 3:
				if( lNowPosition + 2 < lLength ){
					if( charsMap[nIndex].usUnicode[0] == pszUnicodeString[lNowPosition] &&
						charsMap[nIndex].usUnicode[1] == pszUnicodeString[lNowPosition+1] &&
						charsMap[nIndex].usUnicode[2] == pszUnicodeString[lNowPosition+2] ){
						*pCharRep = charsMap[nIndex];
						return pCharRep->lCombSize;
					}
				}
				break;
			case 4:
				if( lNowPosition + 3 < lLength ){
					if( charsMap[nIndex].usUnicode[0] == pszUnicodeString[lNowPosition] &&
						charsMap[nIndex].usUnicode[1] == pszUnicodeString[lNowPosition+1] &&
						charsMap[nIndex].usUnicode[2] == pszUnicodeString[lNowPosition+2] &&
						charsMap[nIndex].usUnicode[3] == pszUnicodeString[lNowPosition+3] ){
						*pCharRep = charsMap[nIndex];
						return pCharRep->lCombSize;
					}
				}
				break;
		}
	}
	*pCharRep = crNil;
	return pCharRep->lCombSize;
}

/*!
 @brief アラビア表示コード取得関数

 渡されたユニコード文字の表示コードの取得

 @param unsigned short usUnicodeChar: 取得のキーとなる文字コード(ユニコード)
 @return 渡された文字コードに対応するアラビア文字の表示系情報
 @author T.Sota
 @date 2008.12.29 T.Sota : 新規作成
*/
static long  GetArabicCharRep( const unsigned short* pszUnicodeString, long lLength, long lNowPosition, ARABICCHARINFO *pArabicCharInfo )
{
	long lCount = 0;

	/*[ILCD] [Gen3V220 アラビア語対応] fanzy 2009/01/19>>*/
	if (!pszUnicodeString || !pArabicCharInfo ) {
		return lCount;
	}
	/*[ILCD] [Gen3V220 アラビア語対応] fanzy 2009/01/19<<*/

	pArabicCharInfo->lTransparentCount = 0;
	lCount = GetCharRep( pszUnicodeString, lLength, lNowPosition, &pArabicCharInfo->ccrCharRep );
	if( lCount != 0 ){
		for( lNowPosition += lCount; lNowPosition < lLength; lNowPosition++, lCount++ ){
			if( !IsArabicChar( pszUnicodeString[lNowPosition] ) ){
				/* アラビア文字ではない */
				break;
			}
			if( !IsTransparentChar( pszUnicodeString[lNowPosition] ) ){
				/* 透明文字ではない */
				break;
			}
			pArabicCharInfo->usTransparent[pArabicCharInfo->lTransparentCount++] = pszUnicodeString[lNowPosition];
		}
	}

	return lCount;
}

/*!
 @brief アラビア透明文字コード確認関数

 渡されたユニコード文字がアラビア語の透明文字コードか確認する

 @param unsigned short usUnicodeChar: 判断を行う文字コード(ユニコード)
 @return 透明文字かどうかの判断結果
			0:非透明文字
			1:透明文字
 @author T.Sota
 @date 2008.12.30 T.Sota : 新規作成
*/
int IsTransparentChar( unsigned short usUnicodeChar )
{
	if( ((0x0610 <= usUnicodeChar) && (usUnicodeChar <= 0x061A)) ||
		((0x064B <= usUnicodeChar) && (usUnicodeChar <= 0x065E)) ||
		(0x0670 == usUnicodeChar)  ||
		((0x06D6 <= usUnicodeChar) && (usUnicodeChar <= 0x06DC)) ||
		((0x06DF <= usUnicodeChar) && (usUnicodeChar <= 0x06ED) && usUnicodeChar != 0x06E9 )){
		return 1;
	}
	return 0;
}

#ifdef	__cplusplus
}
#endif//__cplusplus
