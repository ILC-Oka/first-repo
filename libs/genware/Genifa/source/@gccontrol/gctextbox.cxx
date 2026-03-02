// 浮動小数禁止対応 >>
//#include "math.h"
// 浮動小数禁止対応 >>
#include "stdlib.h"
#include "stdio.h"
#include "gctextbox.hpp"
#include "gcscreen.hpp"
#include "gcpanel.hpp"
#include <gprivate.h>

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	コンストラクタ
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	コンストラクタ
 *						オブジェクトの種類の設定およびテキストボックス
 *						コントロールの各メンバ変数の初期化を行う。
 */
GCTextBox::GCTextBox()
{
	m_usType = GTEXTBOX;
	
	m_ucTextType 	= GTEXT_TYPE_STRING;
	m_usFormatID 	= 0;
#ifndef __GDELETE_PROP_BORDER__
	m_usBorderID	= 0;
#endif//__GDELETE_PROP_BORDER__
	m_usFontID		= 0;
	m_gcNormalColor = 0;
#ifndef __GDELETE_PROP_FOCUS__
	m_gcFocusColor 	= 0;
#endif//__GDELETE_PROP_FOCUS__
#ifndef __GDELETE_PROP_ENABLE__
	m_gcDisableColor = 0;
#endif//__GDELETE_PROP_ENABLE__
	m_pString = NULL;
	m_pSubString = NULL;
	m_ulLimitLength = 32;
	m_ulCaretPos = 0;
	
	GDMZeroClear( &m_gcCaption, sizeof(GCaption));

	GCWGetScreen()->GetMemorySpace( &m_ucMemorySpaceType, &m_ucMemorySpacePlane );
//	m_pString = (char*)malloc( sizeof(char) * (m_ulLimitLength + 1) );
	//m_pString = (char*)GMMemoryAlloc( m_ucMemorySpaceType, m_ucMemorySpacePlane, sizeof(char) * (m_ulLimitLength + 1) );
	m_pString = (GTCHAR*)GMMemoryAlloc( m_ucMemorySpaceType, m_ucMemorySpacePlane, sizeof(GTCHAR) * (m_ulLimitLength + 1) );
#ifdef CHECK_MEM
	if (m_pString == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
		return;
	}
#endif
	//memset( m_pString, 0, sizeof(char) * m_ulLimitLength + 1 );
	GDMZeroClear( m_pString, sizeof(GTCHAR) * m_ulLimitLength + 1 );
//	m_pSubString = (char*)malloc( sizeof(char) * (m_ulLimitLength*1.5 + 1) );
	//m_pSubString = (char*)GMMemoryAlloc( m_ucMemorySpaceType, m_ucMemorySpacePlane, sizeof(char) * ( (unsigned long)ceil(m_ulLimitLength*1.5) + 1 ) );
	// 浮動小数禁止対応 >>
	//m_pSubString = (GTCHAR*)GMMemoryAlloc( m_ucMemorySpaceType, m_ucMemorySpacePlane, sizeof(GTCHAR) * ( (unsigned long)ceil(m_ulLimitLength*1.5) + 1 ) );
	m_pSubString = (GTCHAR*)GMMemoryAlloc( m_ucMemorySpaceType, m_ucMemorySpacePlane, sizeof(GTCHAR) * ( m_ulLimitLength + ((m_ulLimitLength + 1)/2) + 1 ) );
	// 浮動小数禁止対応 <<
#ifdef CHECK_MEM
	if (m_pSubString == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
		return;
	}
#endif
	//memset( m_pSubString, 0, sizeof(char) * m_ulLimitLength + 1 );
	GDMZeroClear( m_pSubString, sizeof(GTCHAR) * m_ulLimitLength + 1 );
	
#ifndef __GDELETE_PROP_RANGE__
	GDMZeroClear( &m_gvMaxValue, sizeof(GValue) );
	GDMZeroClear( &m_gvMinValue, sizeof(GValue) );
#endif//__GDELETE_PROP_RANGE__
	
	m_fUserBuffer = FALSE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	デストラクタ
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	デストラクタ
 */
GCTextBox::~GCTextBox()
{
	/* 文字列バッファのメモリ解放 */
	/* ユーザバッファ未使用の場合、NULLでないければメインバッファ解放 */
	if( m_fUserBuffer == FALSE && m_pString != NULL ){
//		free( m_pString );
		GMMemoryFree( m_ucMemorySpaceType, m_ucMemorySpacePlane, m_pString );
	}
	/* サブバッファはNULLでなければ解放 */
	if( m_pSubString != NULL ){
//		free( m_pSubString );
		GMMemoryFree( m_ucMemorySpaceType, m_ucMemorySpacePlane, m_pSubString );
	}
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	イベントメッセージプロシージャ
 *
 *	<parameter>		:	(i)unsigned short usMessage;	イベントメッセージ
 *						(i)long lLParam;		付加情報下位
 *						(i)long lUParam;		付加情報上位
 *
 *	<return>		:	-1:		対応するイベントが存在しない。
 *						0以上:	イベントに依存
 *
 *	<description>	:	外部からのイベントメッセージの振り分けを行い、
 *						対応関数の呼び出しを行っている。
 *						GCTextBoxでは無処理である。
 *						
 *						汎用イベントの振分処理は、
 *						GCDefMsg( message, method )
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassMP( GCTextBox )
GCInheritMP( GCControl )

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	コールバックイベントメッセージプロシージャ
 *
 *	<parameter>		:	(i)unsigned short usMessage;	イベントメッセージ
 *						(i)unsigned short usID;	子オブジェクトのID
 *						(i)long lLParam;		付加情報下位
 *						(i)long lUParam;		付加情報上位
 *
 *	<return>		:	-1:		対応するイベントが存在しない。
 *						0以上:	イベントに依存
 *
 *	<description>	:	外部からのコールバックメッセージの振り分けを行
 *						い、対応関数の呼び出しを行っている。
 *						GCTextBoxでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GCDefCBMsg( message, id, method )
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassCBMP( GCTextBox )
GCEndClassCBMP();

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	文字列種類設定
 *
 *	<parameter>		:	(i)unsigned char ucType;	:文字列種類
 *
 *	<return>		:	なし
 *
 *	<description>	:	表示文字列の種類を設定する。
 *						ucTypeは以下の値のいずれかを設定する。
 *							GTEXT_TYPE_STRING:	文字列
 *							GTEXT_TYPE_SHORT:	short値
 *							GTEXT_TYPE_USHORT:	unsigned short値
 *							GTEXT_TYPE_LONG:	long値
 *							GTEXT_TYPE_ULONG:	unsigned long値
 *							GTEXT_TYPE_FLOAT:	float値
 *						設定後、コントロールの領域を再描画領域として登録する。
 */	
void GCTextBox::SetTextType( unsigned char ucType )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_ucTextType == ucType ){
		return;
	}
#endif
	m_ucTextType = ucType;
	
	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, CheckBGEraseStatus( CheckStyle(), CheckStyle() ));
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	文字列種類取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	GTEXT_TYPE_STRING:	文字列
 *						GTEXT_TYPE_SHORT:	short値
 *						GTEXT_TYPE_USHORT:	unsigned short値
 *						GTEXT_TYPE_LONG:	long値
 *						GTEXT_TYPE_ULONG:	unsigned long値
 *						GTEXT_TYPE_FLOAT:	float値
 *						上記以外:不正な設定
 *
 *	<description>	:	表示文字列の種類を取得する。
 */	
unsigned char GCTextBox::GetTextType()
{
	return m_ucTextType;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	文字列表示フォーマットリソースID設定
 *
 *	<parameter>		:	(i)unsigned short usID;	:表示フォーマットとして
 *												 の文字列リソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	テキストボックスへ表示する時のフォーマットとして
 *						使用する文字列リソースIDを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCTextBox::SetFormatID( unsigned short usID )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_usFormatID == usID ){
		return;
	}
#endif
	m_usFormatID = usID;
	
	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, CheckBGEraseStatus( CheckStyle(), CheckStyle() ));
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	文字列表示フォーマットリソースID取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	文字列リソースID
 *
 *	<description>	:	表示フォーマットとして使用する文字列リソース
 *						ID設定を取得する。
 */
unsigned short GCTextBox::GetFormatID()
{
	return m_usFormatID;
}

#ifndef __GDELETE_PROP_BORDER__
/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	立体枠リソースID設定
 *
 *	<parameter>		:	(i)unsigned short usID;	:立体枠リソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	立体枠のリソースIDを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCTextBox::SetBorderID( unsigned short usID )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_usBorderID == usID ){
		return;
	}
#endif
	m_usBorderID = usID;
	
	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, CheckBGEraseStatus( CheckStyle(), CheckStyle() ));
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	立体枠リソースID取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	立体枠リソースID
 *
 *	<description>	:	立体枠のリソースID設定を取得する。
 */
unsigned short GCTextBox::GetBorderID()
{
	return m_usBorderID;
}
#endif//__GDELETE_PROP_BORDER__


/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	フォントリソースID設定
 *
 *	<parameter>		:	(i)unsigned short usID;	:フォントリソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	フォントのリソースIDを設定する
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCTextBox::SetFontID( unsigned short usID )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_usFontID == usID ){
		return;
	}
#endif
	m_usFontID = usID;
	
	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, CheckBGEraseStatus( CheckStyle(), CheckStyle() ));
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	フォントリソースID取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	フォントリソースID
 *
 *	<description>	:	フォントのリソースIDを取得する。
 */
unsigned short GCTextBox::GetFontID()
{
	return m_usFontID;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	キャプション情報設定
 *
 *	<parameter>		:	(i)GCaption *pCaption;	:キャプション情報へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	キャプション情報にpCaptionを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pCaptionがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCTextBox::SetCaption( GCaption *pCaption  )
{
#ifdef CHECK_PARAMETER
	if (pCaption == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	// 2004.08.04 mod by ILC GEN2ALL-37 >>
	// 引数のアドレスが内部変数のアドレスと一致するか確認
	if( &m_gcCaption != pCaption ){
	// 2004.08.04 mod by ILC GEN2ALL-37 <<
	if( (m_gcCaption.gcColor == pCaption->gcColor) &&
		(m_gcCaption.ucHPosition == pCaption->ucHPosition) &&
		(m_gcCaption.ucVPosition == pCaption->ucVPosition) &&
		(m_gcCaption.nLeftMargin == pCaption->nLeftMargin) &&
		(m_gcCaption.nTopMargin == pCaption->nTopMargin) &&
		(m_gcCaption.nRightMargin == pCaption->nRightMargin) &&
		(m_gcCaption.nBottomMargin == pCaption->nBottomMargin)){
		return;
	}
	// 2004.08.04 mod by ILC GEN2ALL-37 >>
	}
	// 2004.08.04 mod by ILC GEN2ALL-37 <<
#endif

	m_gcCaption = *pCaption;
	
	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, CheckBGEraseStatus( CheckStyle(), CheckStyle() ));
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	キャプション情報取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	キャプション情報へのポインタ
 *
 *	<description>	:	キャプション情報の設定を取得する。
 */
GCaption *GCTextBox::GetCaption()
{
	return &m_gcCaption;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	通常時背景色設定
 *
 *	<parameter>		:	(i)GColor gcColor;	:通常時背景色の色コード
 *
 *	<return>		:	なし
 *
 *	<description>	:	通常時の背景色を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCTextBox::SetNormalColor( GColor gcColor )
{
	GColor gcBefore,gcAfter;

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_gcNormalColor == gcColor ){
		return;
	}
#endif
	gcBefore = CheckStyle();
	m_gcNormalColor = gcColor;
	gcAfter = CheckStyle();
	
	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, CheckBGEraseStatus( gcBefore, gcAfter ));
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	通常時背景色取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	通常時背景色の色コード
 *
 *	<description>	:	通常時背景色を取得する。
 */
GColor GCTextBox::GetNormalColor()
{
	return m_gcNormalColor;
}

#ifndef __GDELETE_PROP_FOCUS__
/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	フォーカス時背景色設定
 *
 *	<parameter>		:	(i)GColor gcColor;	:フォーカス時背景色の色コード
 *
 *	<return>		:	なし
 *
 *	<description>	:	フォーカス時の背景色を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCTextBox::SetFocusColor( GColor gcColor )
{
	GColor gcBefore,gcAfter;

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_gcFocusColor == gcColor ){
		return;
	}
#endif
	gcBefore = CheckStyle();
	m_gcFocusColor = gcColor;
	gcAfter = CheckStyle();
	
	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, CheckBGEraseStatus( gcBefore, gcAfter ));
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	フォーカス時背景色取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	フォーカス時背景色の色コード
 *
 *	<description>	:	フォーカス時の背景色を取得する。
 */
GColor GCTextBox::GetFocusColor()
{
	return m_gcFocusColor;
}
#endif//__GDELETE_PROP_FOCUS__

#ifndef __GDELETE_PROP_ENABLE__
/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	無効時背景色設定
 *
 *	<parameter>		:	(i)GColor gcColor;	:無効時背景色設定の色コード
 *
 *	<return>		:	なし
 *
 *	<description>	:	無効時背景色設定を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCTextBox::SetDisableColor( GColor gcColor )
{
	GColor gcBefore,gcAfter;

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_gcDisableColor == gcColor ){
		return;
	}
#endif
	gcBefore = CheckStyle();
	m_gcDisableColor = gcColor;
	gcAfter = CheckStyle();
	
	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, CheckBGEraseStatus( gcBefore, gcAfter ));
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	無効時背景色取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	無効時背景色の色コード
 *
 *	<description>	:	無効時背景色を取得する。
 */
GColor GCTextBox::GetDisableColor()
{
	return m_gcDisableColor;
}
#endif//__GDELETE_PROP_ENABLE__

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	パスワード表示状態設定
 *
 *	<parameter>		:	(i)short fStatus;	:パスワード表示状態
 *												FALSE:	通常表示状態
 *												TRUE:	パスワード表示状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	テキストボックスに対し、パスワード表示を
 *						するかしないかの設定をする。
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCTextBox::SetPasswordStatus( short fStatus )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( GetStyleStatus( GTEXT_STYLE_PASSWORD ) == fStatus ){
		return;
	}
#endif

	SetStyleStatus( GTEXT_STYLE_PASSWORD, fStatus );
	
	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, CheckBGEraseStatus( CheckStyle(), CheckStyle() ));
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	パスワード表示状態取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE:	通常表示状態
 *						TRUE:	パスワード表示状態
 *
 *	<description>	:	テキストボックスの表示状態が通常表示状態か
 *						パスワード表示かを取得する。
 */
short GCTextBox::GetPasswordStatus()
{
	return GetStyleStatus( GTEXT_STYLE_PASSWORD );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	コンマ付き表示状態設定
 *
 *	<parameter>		:	(i)short fStatus;	:コンマ付き表示状態
 *												FALSE:	通常表示状態
 *												TRUE:	コンマ付き表示状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	テキストボックスに対し、コンマ付き表示を
 *						するかしないかの設定をする。
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCTextBox::SetCommaStatus( short fStatus )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( GetStyleStatus( GTEXT_STYLE_COMMA ) == fStatus ){
		return;
	}
#endif
	SetStyleStatus( GTEXT_STYLE_COMMA, fStatus );

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, CheckBGEraseStatus( CheckStyle(), CheckStyle() ));
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	コンマ付き表示状態取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE:	通常表示状態
 *						TRUE:	コンマ付き表示状態
 *
 *	<description>	:	テキストボックスの表示状態が通常表示状態か
 *						コンマ付き表示状態かを取得する。
 */
short GCTextBox::GetCommaStatus()
{
	return GetStyleStatus( GTEXT_STYLE_COMMA );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	数値入力不可状態設定
 *
 *	<parameter>		:	(i)short fStatus;	:数値入力状態
 *												FALSE:	入力可
 *												TRUE:	入力不可
 *
 *	<return>		:	なし
 *
 *	<description>	:	テキストボックスに対し、数値入力を
 *						拒否するかしないかの設定をする。
 */
void GCTextBox::SetRefuseInputNumberStatus( short fStatus )
{
	SetStyleStatus( GTEXT_STYLE_REFUSE_NUM, fStatus );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	数値入力不可状態取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE:	入力可
 *						TRUE:	入力不可
 *
 *	<description>	:	テキストボックスに対し、数値入力を
 *						拒否するかしないかの設定を取得する。
 */
short GCTextBox::GetRefuseInputNumberStatus()
{
	return GetStyleStatus( GTEXT_STYLE_REFUSE_NUM );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	半角小文字入力不可状態設定
 *
 *	<parameter>		:	(i)short fStatus;	:半角小文字入力状態
 *												FALSE:	入力可
 *												TRUE:	入力不可
 *
 *	<return>		:	なし
 *
 *	<description>	:	テキストボックスに対し、半角小文字入力を
 *						拒否するかしないかの設定をする。
 */
void GCTextBox::SetRefuseInputSmallLetterStatus( short fStatus )
{
	SetStyleStatus( GTEXT_STYLE_REFUSE_SML, fStatus );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	半角小文字入力不可状態取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE:	入力可
 *						TRUE:	入力不可
 *
 *	<description>	:	テキストボックスに対し、半角小文字入力を
 *						拒否するかしないかの設定を取得する。
 */
short GCTextBox::GetRefuseInputSmallLetterStatus()
{
	return GetStyleStatus( GTEXT_STYLE_REFUSE_SML );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	半角大文字入力不可状態設定
 *
 *	<parameter>		:	(i)short fStatus;	:半角大文字入力状態
 *												FALSE:	入力可
 *												TRUE:	入力不可
 *
 *	<return>		:	なし
 *
 *	<description>	:	テキストボックスに対し、半角大文字入力を
 *						拒否するかしないかの設定をする。
 */
void GCTextBox::SetRefuseInputCapitalLetterStatus( short fStatus )
{
	SetStyleStatus( GTEXT_STYLE_REFUSE_CPT, fStatus );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	半角大文字入力不可状態取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE:	入力可
 *						TRUE:	入力不可
 *
 *	<description>	:	テキストボックスに対し、半角大文字入力を
 *						拒否するかしないかの設定を取得する。
 */
short GCTextBox::GetRefuseInputCapitalLetterStatus()
{
	return GetStyleStatus( GTEXT_STYLE_REFUSE_CPT );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	半角記号入力不可状態設定
 *
 *	<parameter>		:	(i)short fStatus;	:半角記号入力状態
 *												FALSE:	入力可
 *												TRUE:	入力不可
 *
 *	<return>		:	なし
 *
 *	<description>	:	テキストボックスに対し、半角記号入力を
 *						拒否するかしないかの設定をする。
 */
void GCTextBox::SetRefuseInputSymbolLetterStatus( short fStatus )
{
	SetStyleStatus( GTEXT_STYLE_REFUSE_SYM, fStatus );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	半角記号入力不可状態取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE:	入力可
 *						TRUE:	入力不可
 *
 *	<description>	:	テキストボックスに対し、半角記号入力を
 *						拒否するかしないかの設定を取得する。
 */
short GCTextBox::GetRefuseInputSymbolLetterStatus()
{
	return GetStyleStatus( GTEXT_STYLE_REFUSE_SYM );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	全角文字入力不可状態設定
 *
 *	<parameter>		:	(i)short fStatus;	:全角文字入力状態
 *												FALSE:	入力可
 *												TRUE:	入力不可
 *
 *	<return>		:	なし
 *
 *	<description>	:	テキストボックスに対し、全角文字入力を
 *						拒否するかしないかの設定をする。
 */
void GCTextBox::SetRefuseInputFullLetterStatus( short fStatus )
{
	SetStyleStatus( GTEXT_STYLE_REFUSE_FULL, fStatus );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	全角文字入力不可状態取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE:	入力可
 *						TRUE:	入力不可
 *
 *	<description>	:	テキストボックスに対し、全角文字入力を
 *						拒否するかしないかの設定を取得する。
 */
short GCTextBox::GetRefuseInputFullLetterStatus()
{
	return GetStyleStatus( GTEXT_STYLE_REFUSE_FULL );
}

#ifndef __GDELETE_PROP_RANGE__
/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	最大値チェック状態設定
 *
 *	<parameter>		:	(i)short fStatus;	:最大値チェック状態設定
 *												FALSE:	なし
 *												TRUE:	あり
 *
 *	<return>		:	なし
 *
 *	<description>	:	テキストボックスに対し、SetValue,GetValue時に
 * 						最大値チェックを実施するしないを設定する。
 */
void GCTextBox::SetCheckMaxStatus( short fStatus )
{
	SetStyleStatus( GTEXT_STYLE_CHK_MAX, fStatus );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	最大値チェック状態取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE:	なし
 *						TRUE:	あり
 *
 *	<description>	:	テキストボックスからSetValue,GetValue時に最大値チェック
 *						を実施するしないの設定を取得する。 
 */
short GCTextBox::GetCheckMaxStatus()
{
	return 	GetStyleStatus( GTEXT_STYLE_CHK_MAX );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	最小値チェック状態設定
 *
 *	<parameter>		:	(i)short fStatus;	:最小値チェック状態設定
 *												FALSE:	なし
 *												TRUE:	あり
 *
 *	<return>		:	なし
 *
 *	<description>	:	テキストボックスに対し、SetValue,GetValue時に
 * 						最小値チェックを実施するしないを設定する。
 */
void GCTextBox::SetCheckMinStatus( short fStatus )
{
	SetStyleStatus( GTEXT_STYLE_CHK_MIN, fStatus );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	最小値チェック状態取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE:	なし
 *						TRUE:	あり
 *
 *	<description>	:	テキストボックスからSetValue,GetValue時に最小値チェック
 *						を実施するしないの設定を取得する。 
 */
short GCTextBox::GetCheckMinStatus()
{
	return 	GetStyleStatus( GTEXT_STYLE_CHK_MIN );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	最大値設定
 *
 *	<parameter>		:	(i)GValue gvValue;	:最大値
 *
 *	<return>		:	なし
 *
 *	<description>	:	テキストボックスに対し、SetValue,GetValue時に最大値を
 *						チェックする時の最大値を設定する。
 */
void GCTextBox::SetMaxValue( GValue gvValue )
{
	m_gvMaxValue = gvValue;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	最大値取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	最大値(GValue)
 *
 *	<description>	:	テキストボックスからSetValue,GetValue時に最大値を
 *						チェックする時の最大値を取得する。
 */
GValue GCTextBox::GetMaxValue()
{
	return m_gvMaxValue;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	最小値設定
 *
 *	<parameter>		:	(i)GValue gvValue;	:最小値
 *
 *	<return>		:	なし
 *
 *	<description>	:	テキストボックスに対し、SetValue,GetValue時に最小値を
 *						チェックする時の最小値を設定する。
 */
void GCTextBox::SetMinValue( GValue gvValue )
{
	m_gvMinValue = gvValue;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	最小値取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	最小値(GValue)
 *
 *	<description>	:	テキストボックスからSetValue,GetValue時に最小値を
 *						チェックする時の最小値を取得する。
 */
GValue GCTextBox::GetMinValue()
{
	return m_gvMinValue;
}
#endif//__GDELETE_PROP_RANGE__

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *
 *	<return>		:	FALSE:	取り込み失敗
 *						TRUE:	取り込み成功
 *
 *	<description>	:	プロパティ設定をオブジェクトの設定として取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGTextBoxProperty*にキャストしている。
 *
 *	<exception>		:	pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCTextBox::ImportProperty( const GBaseWindowProperty *pImport )
{
	GTextBoxProperty *pTextBoxPropery;

#ifdef CHECK_PARAMETER
	if (pImport == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	if( GCControl::ImportProperty( pImport ) == FALSE )
		return FALSE;

	pTextBoxPropery = (GTextBoxProperty*)pImport;
	
	m_usInputStringID = pTextBoxPropery->usInputStringID;

	m_usFormatID = pTextBoxPropery->usFormatID;
	m_gcCaption  = pTextBoxPropery->gcCaption;
	m_usFontID = pTextBoxPropery->usFontID;
#ifndef __GDELETE_PROP_BORDER__
	m_usBorderID = pTextBoxPropery->usBorderID;
#endif//__GDELETE_PROP_BORDER__
	m_gcNormalColor = pTextBoxPropery->gcNormalColor;
#ifndef __GDELETE_PROP_FOCUS__
	m_gcFocusColor = pTextBoxPropery->gcFocusColor;
#endif//__GDELETE_PROP_FOCUS__
#ifndef __GDELETE_PROP_ENABLE__
	m_gcDisableColor = pTextBoxPropery->gcDisableColor;
#endif//__GDELETE_PROP_ENABLE__
	m_ucTextType = pTextBoxPropery->ucType;
//	m_ulLimitLength = pTextBoxPropery->ulLimitLength;
	SetStringBuffer( pTextBoxPropery->ulLimitLength, NULL );

#ifndef __GDELETE_PROP_RANGE__
// 2005.02.03 Import時の不具合対応 >>
	m_gvMaxValue.ulValue = pTextBoxPropery->ulMaxValue;
	m_gvMinValue.ulValue = pTextBoxPropery->ulMinValue;
// 2005.02.03 Import時の不具合対応 <<
#endif//__GDELETE_PROP_RANGE__

	m_nBackGroundPattern = pTextBoxPropery->nBackGroundPattern;
#ifndef __GDELETE_PROP_FOCUS__
	m_ucFocusEffect = pTextBoxPropery->ucFocusEffect;
#endif//__GDELETE_PROP_FOCUS__

#ifndef __GDELETE_PROP_SCROLL__
	m_gcsScroll.gcspProperty = pTextBoxPropery->gcspProperty;
#endif//__GDELETE_PROP_SCROLL__

#ifndef __GDELETE_PROP_BLINK__
	GCBSetCaptionBlinkProperty( &m_gcbBlink,  &pTextBoxPropery->gcbpProperty );
	if( GetBlinkEnableStatus() == TRUE ){
		if( GetParent() != NULL ){
			((GCPanel*)GetParent())->AddBlinkControl( this );
		}
	}
#endif//__GDELETE_PROP_BLINK__

	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	プロパティ設定の排出
 *
 *	<parameter>		:	(o)GBaseWindowProperty *pExport;
 *											:プロパティ構造体へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの設定をプロパティ構造体に排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGTextBoxProperty*にキャストしている。
 *
 *	<exception>		:	pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCTextBox::ExportProperty( GBaseWindowProperty *pExport )
{	
	GTextBoxProperty *pTextBoxPropery;

#ifdef CHECK_PARAMETER
	if (pExport == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	GCControl::ExportProperty( pExport );

	pTextBoxPropery = (GTextBoxProperty*)pExport;

	pTextBoxPropery->usFormatID = m_usFormatID;
	pTextBoxPropery->gcCaption = m_gcCaption;
	pTextBoxPropery->usFontID = m_usFontID;
#ifndef __GDELETE_PROP_BORDER__
	pTextBoxPropery->usBorderID = m_usBorderID;
#endif//__GDELETE_PROP_BORDER__
	pTextBoxPropery->gcNormalColor = m_gcNormalColor;
#ifndef __GDELETE_PROP_FOCUS__
	pTextBoxPropery->gcFocusColor = m_gcFocusColor;
#endif//__GDELETE_PROP_FOCUS__
#ifndef __GDELETE_PROP_ENABLE__
	pTextBoxPropery->gcDisableColor = m_gcDisableColor;
#endif//__GDELETE_PROP_ENABLE__
	pTextBoxPropery->ucType = m_ucTextType;	
	pTextBoxPropery->ulLimitLength = m_ulLimitLength;
#ifndef __GDELETE_PROP_RANGE__
// 2005.02.03 Import時の不具合対応 >>
	pTextBoxPropery->ulMaxValue = m_gvMaxValue.ulValue;
	pTextBoxPropery->ulMinValue = m_gvMinValue.ulValue;
// 2005.02.03 Import時の不具合対応 <<
#endif//__GDELETE_PROP_RANGE__
	pTextBoxPropery->nBackGroundPattern = m_nBackGroundPattern;
#ifndef __GDELETE_PROP_FOCUS__
	pTextBoxPropery->ucFocusEffect = m_ucFocusEffect;
#endif//__GDELETE_PROP_FOCUS__
#ifndef __GDELETE_PROP_BLINK__
	GCBGetCaptionBlinkProperty( &m_gcbBlink, &pTextBoxPropery->gcbpProperty );
#endif//__GDELETE_PROP_BLINK__
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	クライアント領域描画処理
 *
 *	<parameter>		:	(i)GCWDC *pDC:	;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCTextBoxオブジェクトのクライアント領域の描画処理
 *						を行う。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCTextBox::DrawControl( GCWDC *pDC )
{
	GCaption gcCaption;
	GRect grClient;
	GRect grInside;
	short fBorder;
	GColor gcStyle;
	HGFONT hFont;
	//char *pszString;
	GTCHAR *pszString=NULL;
	long i,lLength;
	unsigned long ulCursorPos;
	GCursor gcCursor={0,0x000000};
	
#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	HGDRAW hDraw = pDC->GetHGDRAW();

	/* クライアント領域取得 */
	grClient = GetClientRect();

	fBorder = CheckBorder();
	gcStyle = CheckStyle();

#ifndef __GDELETE_PROP_BORDER__
	/* 枠表示 */
/* 色空間 */
#ifndef	_DISABLE_GLAYER_
	GDDrawRectBorderResource( hDraw, &grClient, &grInside, 
									GCWGetScreen()->GetID(), GCBaseWindow::m_usLayerID, m_usBorderID, fBorder );
#else
	GDDrawRectBorderResource( hDraw, &grClient, &grInside, 
									1, 1, m_usBorderID, fBorder );
#endif
/* 色空間 */
#else//__GDELETE_PROP_BORDER__
	grInside = grClient;
#endif//__GDELETE_PROP_BORDER__

	/* 中身表示 */
	GDSetPenColor( hDraw, NO_DRAW_COLOR );
	GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, gcStyle );
	GDDrawRect( hDraw, &grInside );
		
	/* 文字列表示 */
	if( GetCaptionStatus() == TRUE && m_pString != NULL ){
		hFont = GDSetSimpleFontResource( hDraw, m_usFontID );
		//if( strlen( m_pString ) > m_ulCaretPos ){ 
		if( _gtslen( m_pString ) > m_ulCaretPos ){ 
			//strncpy( m_pSubString, m_pString, m_ulCaretPos );
			_gtsncpy( m_pSubString, m_pString, m_ulCaretPos );
			m_pSubString[m_ulCaretPos]='\0';
		}else{
			//strcpy( m_pSubString, m_pString );
			_gtscpy( m_pSubString, m_pString );
		}
		ulCursorPos = GDGetStringLength( hDraw, m_pSubString );
		
		/* パスワード表示確認 */
		if( GetPasswordStatus() == TRUE ){
			/* パスワード表示 */
			lLength = GDGetStringLength( hDraw, m_pString );
			//strcpy( m_pSubString, m_pString );
			_gtscpy( m_pSubString, m_pString );
			for( i = 0; i < lLength; i++ ){
				m_pSubString[i] = '*';
			}
			m_pSubString[lLength] = 0;
			pszString = m_pSubString;
		}else if( GetCommaStatus() == TRUE && GetFocusStatus() == FALSE ){
			CreateCommaString();
			pszString = m_pSubString;
		}else{
			/* 通常表示 */
			pszString = m_pString;
		}
		/* Caret表示確認 */
#ifndef __GDELETE_PROP_BLINK__
		if( !( GetFocusStatus() == FALSE && GetBlinkEnableStatus() == TRUE && GetBlinkType() == GCBLINK_CHANGE_VISIBLE_STRING && GetBlinkStatus() == GCBLINK_BLINK_ON ) ){
#endif//__GDELETE_PROP_BLINK__
#ifndef __GDELETE_PROP_FOCUS__
			if( GetFocusStatus() == TRUE && GetFocusEffect() == GFOCUS_EFFECT_CURSOR ){
				/* Caret表示 */
				GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
				GDDrawCaptionCursorString( hDraw, &grInside, 
						&m_gcCaption, &gcCursor, ulCursorPos, pszString );
			}else{
#endif//__GDELETE_PROP_FOCUS__
				/* 通常表示 */
				GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
#ifndef __GDELETE_PROP_SCROLL__
				if(  GetFocusStatus() == FALSE && GetCaptionScrollStatus() != GCSCROLL_STATUS_STOP && ( m_gcsScroll.ucAction == GCSCROLL_ACTION_SCROLL || m_gcsScroll.ucAction == GCSCROLL_ACTION_END) ){ 
					GDDrawCaptionScrollString( hDraw, &grInside, 
											&m_gcCaption,pszString, m_gcsScroll.gcspProperty.ucStartPosition, m_gcsScroll.lScrollPosition ); /* 描画 */
				}else{
#endif//__GDELETE_PROP_SCROLL__
					GDDrawCaptionString( hDraw, &grInside, &m_gcCaption, pszString );
#ifndef __GDELETE_PROP_SCROLL__
				}
#endif//__GDELETE_PROP_SCROLL__
#ifndef __GDELETE_PROP_FOCUS__
			}
#endif//__GDELETE_PROP_FOCUS__
#ifndef __GDELETE_PROP_BLINK__
		}
#endif//__GDELETE_PROP_BLINK__
		GFReleaseFont( hFont );
	}

#ifndef __GDELETE_PROP_BLINK__
	if( GetBlinkEnableStatus() == TRUE && GetBlinkStatus() == GCBLINK_BLINK_ON ){
		if( !(GetFocusStatus() == TRUE)  ){
			if( GetBlinkType() == GCBLINK_CHANGE_STRING_COLOR ){
				hFont = GDSetSimpleFontResource( hDraw, m_usFontID ); /* 登録 */
				GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
				gcCaption = m_gcCaption;
				gcCaption.gcColor = GCBGetCaptionBlinkColor( &m_gcbBlink );
#ifndef __GDELETE_PROP_SCROLL__
				if( GetFocusStatus() == FALSE && GetCaptionScrollStatus() != GCSCROLL_STATUS_STOP && ( m_gcsScroll.ucAction == GCSCROLL_ACTION_SCROLL || m_gcsScroll.ucAction == GCSCROLL_ACTION_END) ){ 
					GDDrawCaptionScrollString( hDraw, &grInside, 
											&gcCaption, pszString, m_gcsScroll.gcspProperty.ucStartPosition, m_gcsScroll.lScrollPosition ); /* 描画 */
				}else{
#endif//__GDELETE_PROP_SCROLL__
					/* 通常表示 */
					GDDrawCaptionString( hDraw, &grInside, &gcCaption, pszString );
#ifndef __GDELETE_PROP_SCROLL__
				}
#endif//__GDELETE_PROP_SCROLL__
				GDSetDrawingMode( hDraw, GRASTER_OPERATION_REPLACE );
				GFReleaseFont( hFont );								  /* 開放 */
			}else if( GetBlinkType() == GCBLINK_CHANGE_WHOLE_COLOR ){
				GDSetDrawingMode( hDraw, GRASTER_OPERATION_XOR );
				GDSetPenColor( hDraw, NO_DRAW_COLOR );				/* 外周線なし 		*/
				GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, GCBGetCaptionBlinkColor( &m_gcbBlink ) );	/* 塗潰しブラシ設定	*/
				GDDrawRect( hDraw, &grInside );
				GDSetDrawingMode( hDraw, GRASTER_OPERATION_REPLACE );
			}
		}
	}
#endif//__GDELETE_PROP_BLINK__

}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	オブジェクトの枠状態確認
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	オブジェクトの表示状態
 *							FALSE	:OFF状態
 *							TRUE	:ON状態
 *
 *	<description>	:	GCTextBoxオブジェクトの枠状態を確認する。
 *						現時点では常時FALSE。
 */
short GCTextBox::CheckBorder()
{
	short fBorder = FALSE;
	return fBorder;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	オブジェクトの状態色確認
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	オブジェクトの状態色
 *
 *	<description>	:	GCTextBoxオブジェクトの状態色を確認する。
 */
GColor GCTextBox::CheckStyle()
{
	if( GetBackGroundPattern() == NO_DRAW ) return NO_DRAW_COLOR;
#ifndef __GDELETE_PROP_ENABLE__
	if( GetEnableStatus() == FALSE ) return m_gcDisableColor;
#endif//__GDELETE_PROP_ENABLE__
#ifndef __GDELETE_PROP_FOCUS__
	if( GetFocusStatus() == TRUE ) return m_gcFocusColor;
#endif//__GDELETE_PROP_FOCUS__
	return m_gcNormalColor;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	表示文字列設定
 *
 *	<parameter>		:	(i)const char *pString;	:表示文字列
 *
 *	<return>		:	FALSE:	設定失敗
 *						TRUE:	設定成功
 *
 *	<description>	:	表示文字列を設定する。
 *
 *	<exception>		:	pStringがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
//short GCTextBox::SetString( const char *pString )
short GCTextBox::SetString( const GTCHAR *pString )
{
	long lCount;

#ifdef CHECK_PARAMETER
	if (pString == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	if( pString == NULL ) return FALSE;

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( _gtscmp( pString, m_pString ) == 0 ){
		return TRUE;
	}
#endif

	//lCount = min( strlen( pString ), m_ulLimitLength );
	lCount = min( _gtslen( (GTCHAR*)pString ), m_ulLimitLength );
	//memset( m_pString, 0, lCount + 1 );
	GDMZeroClear( m_pString, (lCount + 1)*sizeof(GTCHAR) );
	//memcpy( m_pString, pString, lCount );
	memcpy( m_pString, pString, lCount*sizeof(GTCHAR) );
	//m_ulCaretPos = strlen(m_pString);
	m_ulCaretPos = _gtslen(m_pString);

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, CheckBGEraseStatus( CheckStyle(), CheckStyle() ));
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();

	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	表示文字列取得
 *
 *	<parameter>		:	(o)char *pString;	:表示文字列格納バッファ
 *						(i)long lMaxCount;	:バッファサイズ
 *
 *	<return>		:	FALSE:	取得失敗
 *						TRUE:	取得成功
 *
 *	<description>	:	表示文字列をpStringに格納する。
 *
 *	<exception>		:	pStringがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
//short GCTextBox::GetString( char *pString, long lMaxCount )
short GCTextBox::GetString( GTCHAR *pString, long lMaxCount )
{
	long lCount;

#ifdef CHECK_PARAMETER
	if (pString == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	if( pString == NULL ) return FALSE;
	if( m_pString == NULL ) return FALSE;

	//lCount = strlen( m_pString );
	lCount = _gtslen( m_pString );
	if( lCount + 1 > lMaxCount )
		//memcpy( pString, m_pString, lMaxCount );
		memcpy( pString, m_pString, lMaxCount*sizeof(GTCHAR) );
	else
		//memcpy( pString, m_pString, lCount + 1 );
		memcpy( pString, m_pString, (lCount + 1)*sizeof(GTCHAR) );
	return TRUE;
}

/*
 *	<summary>		:	キャプション文字列中の改行をチェック
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE	:改行あり
 *						TRUE	:改行なし
 *
 *	<description>	:	テキストボックスに設定されている
 *						キャプション文字列中に改行文字コード(CRとLF)が
 *						あるか否かを確認する
 *
 *	<histroy>		:  1.64('07.06.21)	K.Hara		新規作成
 *
 */
short	GCTextBox::CheckLineFeed(void)
{
	GTCHAR *	pString = m_pString;
	short		fFind = FALSE;

	while(*pString != (GTCHAR)'\0') {
		if(*pString == (GTCHAR)'\r' || *pString == (GTCHAR)'\n') {
			fFind = TRUE;
			break;
		}
		pString++;
	}

	return fFind;
}

/*
 *	<summary>		:	文字列最後尾の文字の表示位置を取得
 *
 *	<parameter>		:	(i)GTCHAR *	pString;	:文字列
 *						(o)GRect *	pClipRect;	:表示位置矩形座標
 *
 *	<return>		:	0	:コントロール範囲外
 *						1	:交差
 *						2	:コントロール範囲内
 *
 *	<description>	:	引数pStringで指定された文字列をコントロールに描画する
 *						際に、文字列の最後尾の文字が表示される位置を算出し、
 *						pClipRectに矩形座標値として格納して返す。
 *
 *						その際、pClipRectとコントロールのクライアント領域の位置
 *						の関係を戻り値として返す。
 *
 *	<histroy>		:  1.64('07.06.21)	K.Hara		新規作成
 *
 *						G3 1.10.000('07.09.15)	K. Hara
 *							- 位置計算に左マージン,上マージンを２重に反映していた
 *							  不具合を修正
 *							- 位置計算に立体枠サイズが反映されていなかった不具合
 *							  を修正
 *
 */
short	GCTextBox::GetDrawPos(GTCHAR *pString, GRect *pClipRect)
{
	GCWDC *		pDC;
	HGDRAW		hDraw;

	GRect		grLogical;
	GRect		grPhysical;
	GRect		grCharRect;
	GRect		grInside;
	GPoint		gpRight;
	GCaption *	pCaption;
	HGFONT		hFont;				/* フォントハンドル			*/
	GFontPattern	sizeInfo;

	short		nXScale = 1;
	short		nYScale = 1;
	short		nWidth;
	short		nHeight;
	short		nOffsetY;

	/**/
	pCaption = &m_gcCaption;

	/* クライアント領域取得				*/
	GetClientRect(&grLogical);

	/* クライアント領域に立体枠を反映	*/
#ifndef	__GDELETE_PROP_BORDER__
#ifndef	_DISABLE_GLAYER_
	GDDrawRectBorderResource(NULL, &grLogical, &grInside, GCWGetScreen()->GetID(), GCBaseWindow::m_usLayerID, m_usBorderID, 0);
#else  /*_DISABLE_GLAYER_*/
	GDDrawRectBorderResource(NULL, &grLogical, &grInside, 1, 1, m_usBorderID, 0);
#endif /*_DISABLE_GLAYER_*/
	grLogical = grInside;
#else  /*__GDELETE_PROP_BORDER__*/
#endif /*__GDELETE_PROP_BORDER__*/

	/* ハンドル取得				*/
	pDC = GCWGetScreen()->GetWDC();
	hDraw = pDC->GetHGDRAW();

	/* フォントハンドラ確認		*/
	if(hDraw->hFont == NULL) {
		return FALSE;
	}

	hFont = GDSetSimpleFontResource(hDraw, m_usFontID);

	/* フォントスケール取得		*/
	if(((GFontHandle *)hDraw->hFont)->nAttributeType == ATTR_TYPE_GFONTSTRUCT) {
		if(((GFontHandle *)hDraw->hFont)->pgfaAttribute->ucXScale > 0) {
			nXScale = ((GFontHandle *)hDraw->hFont)->pgfaAttribute->ucXScale;
		}
		if(((GFontHandle *)hDraw->hFont)->pgfaAttribute->ucYScale > 0) {
			nYScale = ((GFontHandle *)hDraw->hFont)->pgfaAttribute->ucYScale;
		}
	}

	/* マージン調整				*/
	GRDuplicateRect(&grLogical, &grPhysical);
	grPhysical.nXmin = (short)(grPhysical.nXmin + pCaption->nLeftMargin  );
	grPhysical.nXmax = (short)(grPhysical.nXmax - pCaption->nRightMargin );
	grPhysical.nYmin = (short)(grPhysical.nYmin + pCaption->nTopMargin	 );
	grPhysical.nYmax = (short)(grPhysical.nYmax - pCaption->nBottomMargin);
	if(grPhysical.nXmin > grPhysical.nXmax) {
		GFReleaseFont(hFont);
		return FALSE;
	}
	if(grPhysical.nYmin > grPhysical.nYmax) {
		GFReleaseFont(hFont);
		return FALSE;
	}

	/* １文字の高さを取得する	*/
	nHeight = (short)(GDGetCharHeight(hDraw, (short)'A') * nYScale);

	switch(pCaption->ucVPosition) {
		default:
		case GCAPTION_POS_TOP:
			nOffsetY = 0;
			break;
		case GCAPTION_POS_CENTER:
			nOffsetY = (short)(((grPhysical.nYmax - grPhysical.nYmin + 1) - nHeight) / 2);
			break;
		case GCAPTION_POS_BOTTOM:
			nOffsetY = (short)((grPhysical.nYmax - grPhysical.nYmin + 1) - nHeight);
			break;
	}

	/* ペン位置(hDraw->gptPenPosition.nX)を移動	*/
	GDMoveTo(hDraw, (short)grPhysical.nXmin, (short)(grPhysical.nYmin + nOffsetY));

	/* 文字数分、ペン位置を移動					*/
	sizeInfo.pcChar = pString;
	for(;;) {
		if(gftFunctionTable.fpGPIGetFontSizeInfo(hDraw->hFont, &sizeInfo)) {
			if(*sizeInfo.pcNextChar == (GTCHAR)'\0') {
				break;
			}

			/* 文字列ポインタを次に進める */
			sizeInfo.pcChar = sizeInfo.pcNextChar;

			/* ペン位置を文字幅だけ進める */
			nWidth = sizeInfo.nWidth - (sizeInfo.nLeftMargin + sizeInfo.nRightMargin);
			hDraw->gptPenPosition.nX = hDraw->gptPenPosition.nX + (nWidth * nXScale);
		}
		else {
			sizeInfo.pcChar++;
		}
	}
	GFReleaseFont(hFont);

	/* 末尾文字の表示位置を算出					*/
	nWidth = sizeInfo.nWidth - (sizeInfo.nLeftMargin + sizeInfo.nRightMargin);
	grCharRect.nXmin = hDraw->gptPenPosition.nX;
	grCharRect.nYmin = hDraw->gptPenPosition.nY;
	grCharRect.nXmax = grCharRect.nXmin + (nWidth * nXScale) - 1
							+ (nWidth * nXScale);		/* 横方向は最後にカレット分としてもう１文字分の	*/
	grCharRect.nYmax = grCharRect.nYmin + nHeight - 1;	/* 幅を追加する。拡張テキストボックスはGPI側で	*/
														/* カレット表示をするようにしたのでカレット幅が	*/
														/* ここでは分からない為。文字幅を超えるカレット	*/
														/* は使用できない旨、GPIShowCarretの仕様制限と	*/
														/* する											*/
	gpRight.nX = grCharRect.nXmax;
	gpRight.nY = grCharRect.nYmax;

	if(!GRInceptRect(&grPhysical, &grCharRect, pClipRect)) {	/* 範囲外	*/
		return 0;
	}
	else if(!GRPointInRect(&gpRight, &grPhysical)) {			/* 交差		*/
		return 1;
	}
	else {														/* 範囲内	*/
		return 2;
	}
}

/*
 *	<summary>		:	文字入力処理
 *
 *	<parameter>		:	unsigned short usCharCode;	:文字コード
 *						unsigned long ulStatus;		:状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対する文字入力処理を行う。
 *						文字コードとして1バイト分の文字がusCharCode
 *						に設定されている場合には、半角文字として処理し
 *						2バイト分の文字が設定されている場合には全角文字
 *						として処理する。
 *
 *	<histroy>		: 
 *						1.64('07.06.21)	K.Hara
 *							- キャプション文字列の最後尾に入力する場合に、
 *							  以下の条件がそろえば、入力文字のみ描画する
 *							  よう、最適化を実施
 *							  <条件>
 *								・左寄せ
 *								・改行なし
 *
 *						G3 1.10.000('07.09.15)	K. Hara
 *							- AddRefreshRectをコールする際、自コントロール以下の
 *							  再描画を無い固定としていたため、条件(背景塗りつぶしなし)
 *							  によって文字が消されない不具合を修正
 */
void GCTextBox::Char( unsigned short usCharCode, unsigned long ulStatus )
{
	//char buf[3];
	GTCHAR buf[3];
	int		fTail = FALSE;
	GRect	grBounds;

	unsigned char ucDirection	= 0;	/*	文字の読み方向 */
	unsigned char ucHCaptionPos	= 0;	/*	Caption 横位置 */
	
	/* 現在の文字数を確認 */
	//if( strlen( m_pString ) > m_ulLimitLength - 1 ){
	if( _gtslen( m_pString ) > m_ulLimitLength - 1 ){
		return;
	}

#ifndef _UNICODE 
	//if(((usCharCode & 0xFF00) == 0) && strlen( m_pString ) > m_ulLimitLength - 1 ){
	if(((usCharCode & 0xFF00) == 0) && _gtslen( m_pString ) > m_ulLimitLength - 1 ){
		return;
	//}else if( ((usCharCode & 0xFF00) != 0) && strlen( m_pString ) > m_ulLimitLength - 2 ){
	}else if( ((usCharCode & 0xFF00) != 0) && _gtslen( m_pString ) > m_ulLimitLength - 2 ){
		return;
	}
#endif

	/* 入力文字を確認 */
	if( ConfirmCharacter( usCharCode ) == FALSE ){
		return;
	}

	//if( m_ulCaretPos == strlen( m_pString ) ){
	if( m_ulCaretPos == _gtslen( m_pString ) ){
		fTail = TRUE;
		// 2004.09.09 ビッグエンディアン時半角設定できない不具合対応>>
		//memcpy( buf,&usCharCode, 2 );
		if((usCharCode & 0xFF00) == 0){
			buf[0] = (GTCHAR)usCharCode;
			buf[1] = '\0';
		}else if((usCharCode & 0xFF00) != 0){
		memcpy( buf,&usCharCode, 2 );
			buf[2] = '\0';
		}
		// 2004.09.09 ビッグエンディアン時半角設定できない不具合対応<<
#ifdef _UNICODE
		memcpy( buf,&usCharCode, 2 );	// 2004.09.09 ビッグエンディアン時半角設定できない不具合対応
		buf[1] = '\0';
		_gtscat( m_pString,buf );
		m_ulCaretPos++;
#else
		//buf[2] = '\0';				// 2004.09.09 ビッグエンディアン時半角設定できない不具合対応

		//strcat( m_pString,buf );
		_gtscat( m_pString,buf );
		if( (usCharCode & 0xFF00) == 0){
			m_ulCaretPos++;
		}else if( (usCharCode & 0xFF00) != 0){
			m_ulCaretPos+=2;
		}
#endif
	}else{
		/* 挿入処理 */
		//strcpy( m_pSubString,&m_pString[m_ulCaretPos] );
		_gtscpy( m_pSubString,&m_pString[m_ulCaretPos] );
#ifdef _UNICODE
		m_pString[m_ulCaretPos] = (GTCHAR)usCharCode;
		_gtscpy( &m_pString[m_ulCaretPos+1],m_pSubString );
		m_ulCaretPos++;
#else
		if( (usCharCode & 0xFF00) == 0 ){
			m_pString[m_ulCaretPos] = (char)usCharCode;
			//strcpy( &m_pString[m_ulCaretPos+1],m_pSubString );
			_gtscpy( &m_pString[m_ulCaretPos+1],m_pSubString );
			m_ulCaretPos++;
		}else if( (usCharCode & 0xFF00) != 0 ){
			memcpy( &m_pString[m_ulCaretPos],&usCharCode,2);
			//strcpy( &m_pString[m_ulCaretPos+2],m_pSubString );
			_gtscpy( &m_pString[m_ulCaretPos+2],m_pSubString );
			m_ulCaretPos+=2;
		}
#endif
	}

	/* 以下の条件に合致する場合のみ、入力された文字の範囲のみ再描画	*/
	/* を行い描画高速化を図る。										*/

	/* 文字の読み3方向 */
	ucDirection = (unsigned char)GRCLoadFont( m_usFontID )->ucDirection;
	ucHCaptionPos = m_gcCaption.ucHPosition;
	if( ucDirection == GFONTATTR_RDIRECTION_R_TO_L){
		switch( ucHCaptionPos ){
		case GCAPTION_POS_LEFT:
			ucHCaptionPos = GCAPTION_POS_RIGHT;
			break;
		case GCAPTION_POS_RIGHT:
			ucHCaptionPos = GCAPTION_POS_LEFT;
			break;
		default:
			ucHCaptionPos = GCAPTION_POS_CENTER;
		}
	}

	if( ucHCaptionPos == GCAPTION_POS_LEFT &&	/* 左寄せで、			*/
	   !CheckLineFeed() &&						/* 改行なしで、			*/
	   fTail) {									/* 末尾に追加ならば		*/
		short	nStatus;

		/* 末尾に追加した文字の表示位置を計算			*/
		if( GetPasswordStatus() == TRUE )
		{
			/* パスワード入力ならば文字をアスタリスクに置き換えて算出	*/
			GCWDC *	pDC;		/**/
			HGDRAW	hDraw;		/**/
			int		nIndex;		/**/
			int		nLength;	/**/

			pDC = GCWGetScreen()->GetWDC();					/*					*/
			hDraw = pDC->GetHGDRAW();						/* 描画ハンドル取得	*/
			nLength = GDGetStringLength(hDraw, m_pString);	/* 文字数取得		*/
			for( nIndex = 0; nIndex < nLength; nIndex++ )
			{
				m_pSubString[nIndex] = '*';
			}
			m_pSubString[nIndex] = '\0';
		}else{
			/* パスワード入力でなければそのままで算出					*/
			_gtscpy(m_pSubString, m_pString);
		}

		nStatus = GetDrawPos(m_pSubString, &grBounds);
		if(nStatus == 0) {
			if(GetFocusEffect() == GFOCUS_EFFECT_CURSOR) {
				/* カーソル表示ありならば、入力文字がコントロール範囲外	*/
				/* になる場合は、文字列の表示位置をずらし、入力文字が	*/
				/* 範囲の右端になるようにするために、従来どおり全文字	*/
				/* 再描画する											*/
				/* （従来処理実行）										*/
			}
			else {
				/* カーソル表示なしならば、入力文字がコントロール範囲外	*/
				/* になる場合は、表示しない								*/
				return;
			}
		}
		else if(nStatus == 2 || GetFocusEffect() != GFOCUS_EFFECT_CURSOR) {
			AddRefreshRect(&grBounds, CheckBGEraseStatus(CheckStyle(), CheckStyle()));
			return;
		}
	}

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, CheckBGEraseStatus( CheckStyle(), CheckStyle() ));
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
}

/*
 *	<summary>		:	キープレス処理
 *
 *	<parameter>		:	(i)unsigned short usKeyCode;	:仮想キーコード
 *						(i)unsigned long ulStatus;		:キー状態
 *
 *	<return>		:	FALSE:	キーイベント消費しない
 *						TRUE:	キーイベント消費する
 *
 *	<description>	:	オブジェクトに対するキープレス処理を行う。
 *						キーイベントを消費しない場合にはFALSEを、
 *						消費する場合にはTRUEを返す。
 *						対応しているキーコードは以下の通りである。
 *							GK_BACKSPACE:	1文字戻る(消去あり)
 *							GK_LEFT:		1文字戻る(消去無し)
 *							GK_RIGHT		1文字進む(消去無し)
 *							GK_DELETE		1文字消去
 *
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *						2007.02.26	K. Hara
 *						- 継承元(GControl_KeyPress)の戻り値を判定していなかった
 *						  ため、フォーカス移動等が正常動作していなかった。
 *						  戻り値を判定するように変更。
 *
 *						1.64('07.06.16)	K. Hara
 *						- 本関数内で未処理なコードが来ても再描画を行っていた
 *						  必要なときのみ再描画処理をおこなうように修正
 *
 *						1.64('07.06.21)	K.Hara
 *							- キャプション文字列の最後尾を削除する場合に、
 *							  以下の条件がそろえば、削除文字のみ描画する
 *							  よう、最適化を実施
 *							  <条件>
 *								・左寄せ
 *								・改行なし
 *
 *						G3 1.10.000('07.09.15)	K. Hara
 *							- AddRefreshRectをコールする際、自コントロール以下の
 *							  再描画を無い固定としていたため、条件(背景塗りつぶしなし)
 *							  によって文字が消されない不具合を修正
 */
long GCTextBox::KeyPress( unsigned short usKeyCode, unsigned long ulStatus )
{
	GTCHAR *pChar;
	HGFONT hFont;
	GCWDC *pDC = GCWGetScreen()->GetWDC();
	HGDRAW hDraw = pDC->GetHGDRAW();
	hFont = GDSetSimpleFontResource( hDraw, m_usFontID );
	short	fRedraw = TRUE;
	short	fTail = FALSE;
	GRect	grBounds;
	unsigned char ucDirection	= 0;	/*	文字の読み方向 */
	unsigned char ucHCaptionPos	= 0;	/*	Caption 横位置 */

	switch(usKeyCode){
		case GK_BACKSPACE:	/* １文字戻る */
			//memset( m_pSubString, 0, m_ulLimitLength + 1 );
			GDMZeroClear( m_pSubString, (m_ulLimitLength + 1)*sizeof(GTCHAR) );
			/* 先頭以外の場合は1文字戻る */
			if( m_ulCaretPos > 0 ){
				/* 消去処理 */
				//if( strlen( m_pString ) <= m_ulCaretPos ){
				if( _gtslen( m_pString ) <= m_ulCaretPos ){
					fTail = TRUE;
					/* 削除前の文字列をpSubStringに保持	*/
					_gtscpy(m_pSubString, m_pString);

					//一つ前が改行なら２つ消す
					if( (m_ulCaretPos >= 2)&&(m_pString[m_ulCaretPos-2] == '\r')&&(m_pString[m_ulCaretPos-1] == '\n') ){
						pChar = GDGetPrevChar( hDraw, m_pString, 
										//&m_pString[strlen( m_pString )] );
										&m_pString[_gtslen( m_pString )] );
						*pChar = '\0';
						//m_ulCaretPos = strlen( m_pString );
						m_ulCaretPos = _gtslen( m_pString );
					}
					pChar = GDGetPrevChar( hDraw, m_pString, 
									//&m_pString[strlen( m_pString )] );
									&m_pString[_gtslen( m_pString )] );
					*pChar = '\0';
					//m_ulCaretPos = strlen( m_pString );
					m_ulCaretPos = _gtslen( m_pString );
				}else{
					//strcpy( m_pSubString,&m_pString[m_ulCaretPos] );
					_gtscpy( m_pSubString,&m_pString[m_ulCaretPos] );
					//一つ前が改行なら２つ消す
					if( (m_ulCaretPos >= 2)&&(m_pString[m_ulCaretPos-2] == '\r')&&(m_pString[m_ulCaretPos-1] == '\n') ){
						pChar = GDGetPrevChar( hDraw, m_pString, 
										&m_pString[m_ulCaretPos] );
	#ifdef _UNICODE
						m_ulCaretPos--;
	#else
						m_ulCaretPos-= (&m_pString[m_ulCaretPos] - pChar);
	#endif
						//strcpy( &m_pString[m_ulCaretPos],m_pSubString );
						_gtscpy( &m_pString[m_ulCaretPos],m_pSubString );
					}
					pChar = GDGetPrevChar( hDraw, m_pString, 
									&m_pString[m_ulCaretPos] );
#ifdef _UNICODE
					m_ulCaretPos--;
#else
					m_ulCaretPos-= (&m_pString[m_ulCaretPos] - pChar);
#endif
					//strcpy( &m_pString[m_ulCaretPos],m_pSubString );
					_gtscpy( &m_pString[m_ulCaretPos],m_pSubString );
				}
			}
			break;
		case GK_LEFT:	/* 1文字戻る(消去無し)*/
			/* 先頭以外の場合は1文字戻る */
			if( m_ulCaretPos > 0 ){
				//一つ前が改行なら２つ戻る
				if( (m_ulCaretPos >= 2)&&(m_pString[m_ulCaretPos-2] == '\r')&&(m_pString[m_ulCaretPos-1] == '\n') ){
					pChar = GDGetPrevChar( hDraw, m_pString, 
									&m_pString[m_ulCaretPos] );
	#ifdef _UNICODE
					m_ulCaretPos --; 
	#else
					m_ulCaretPos -= &m_pString[m_ulCaretPos] - pChar; 
	#endif
				}
				pChar = GDGetPrevChar( hDraw, m_pString, 
								&m_pString[m_ulCaretPos] );
#ifdef _UNICODE
				m_ulCaretPos --; 
#else
				m_ulCaretPos -= &m_pString[m_ulCaretPos] - pChar; 
#endif
			}
			break;
		case GK_RIGHT:	/* 1文字進む */
			/* 最後以外の場合は1文字進む */
			//if( m_ulCaretPos < strlen( m_pString ) ){
			if( m_ulCaretPos < _gtslen( m_pString ) ){
				//今が改行なら２つ進む
				if( (m_ulCaretPos+1 < _gtslen( m_pString ))&&(m_pString[m_ulCaretPos] == '\r')&&(m_pString[m_ulCaretPos+1] == '\n') ){
					pChar = GDGetNextChar( hDraw, m_pString, 
									&m_pString[m_ulCaretPos] );
	#ifdef _UNICODE
					m_ulCaretPos++; 
	#else
					m_ulCaretPos+= pChar - &m_pString[m_ulCaretPos]; 
	#endif
				}

				pChar = GDGetNextChar( hDraw, m_pString, 
								&m_pString[m_ulCaretPos] );
#ifdef _UNICODE
				m_ulCaretPos++; 
#else
				m_ulCaretPos+= pChar - &m_pString[m_ulCaretPos]; 
#endif
			}
			break;
		case GK_DELETE:	/* 1文字消去 */
			//memset( m_pSubString, 0, m_ulLimitLength + 1 );
			GDMZeroClear( m_pSubString, (m_ulLimitLength + 1)*sizeof(GTCHAR) );
			/* カーソル位置の文字を削除する */
			//if( m_ulCaretPos < strlen( m_pString ) ){
			if( m_ulCaretPos < _gtslen( m_pString ) ){
				//今が改行なら２つ消す
				if( (m_ulCaretPos+1 < _gtslen( m_pString ))&&(m_pString[m_ulCaretPos] == '\r')&&(m_pString[m_ulCaretPos+1] == '\n') ){
					pChar = GDGetNextChar( hDraw, m_pString, 
										&m_pString[m_ulCaretPos] );
					//strcpy( m_pSubString,pChar );
					_gtscpy( m_pSubString,pChar );
					//strcpy( &m_pString[m_ulCaretPos],m_pSubString );
					_gtscpy( &m_pString[m_ulCaretPos],m_pSubString );
				}
				pChar = GDGetNextChar( hDraw, m_pString, 
									&m_pString[m_ulCaretPos] );
				//strcpy( m_pSubString,pChar );
				_gtscpy( m_pSubString,pChar );
				//strcpy( &m_pString[m_ulCaretPos],m_pSubString );
				_gtscpy( &m_pString[m_ulCaretPos],m_pSubString );
			}
			break;
		default:
			fRedraw = FALSE;
			break;
	}
	GFReleaseFont( hFont );

	if(fRedraw) {
		/* 以下の条件に合致する場合のみ、削除された文字の範囲のみ再描画	*/
		/* を行い描画高速化を図る。										*/

		/* 文字の読み3方向 */
		ucDirection = (unsigned char)GRCLoadFont( m_usFontID )->ucDirection;
		ucHCaptionPos = m_gcCaption.ucHPosition;
		if( ucDirection == GFONTATTR_RDIRECTION_R_TO_L){
			switch( ucHCaptionPos ){
			case GCAPTION_POS_LEFT:
				ucHCaptionPos = GCAPTION_POS_RIGHT;
				break;
			case GCAPTION_POS_RIGHT:
				ucHCaptionPos = GCAPTION_POS_LEFT;
				break;
			default:
				ucHCaptionPos = GCAPTION_POS_CENTER;
			}
		}
			
		if( ucHCaptionPos == GCAPTION_POS_LEFT &&		/* 左寄せで、			*/
		   !CheckLineFeed() &&							/* 改行なしで、			*/
		   fTail) {										/* 末尾を削除ならば		*/
			short	nStatus;

			/* 末尾に追加した文字の表示位置を計算			*/
			if( GetPasswordStatus() == TRUE )
			{
				/* パスワード入力ならば文字をアスタリスクに置き換え	*/
				int		nIndex;		/**/
				int		nLength;	/**/

				nLength = GDGetStringLength(hDraw, m_pSubString);	/* 文字数取得	*/
				for( nIndex = 0; nIndex < nLength; nIndex++ )
				{
					m_pSubString[nIndex] = '*';
				}
				m_pSubString[nIndex] = '\0';
			}

			nStatus = GetDrawPos(m_pSubString, &grBounds);
			if(nStatus == 0) {
				if(GetFocusEffect() == GFOCUS_EFFECT_CURSOR) {
					/* カーソル表示ありならば、入力文字がコントロール範囲外	*/
					/* になる場合は、文字列の表示位置をずらし、入力文字が	*/
					/* 範囲の右端になるようにするために、従来どおり全文字	*/
					/* 再描画する											*/
					/* （従来処理実行）										*/
				}
				else {
					/* カーソル表示なしならば、入力文字がコントロール範囲外	*/
					/* になる場合は、表示しない								*/
					fRedraw = FALSE;	/* 以降の処理をキャンセル	*/
				}
			}
			else if(nStatus == 2 || GetFocusEffect() != GFOCUS_EFFECT_CURSOR) {
				AddRefreshRect(&grBounds, CheckBGEraseStatus(CheckStyle(), CheckStyle()));
				fRedraw = FALSE;		/* 以降の処理をキャンセル	*/
			}
		}
	}

	if(fRedraw) {
		/* 再描画領域登録(背景再描画あり) */
		AddRefreshRect( NULL, CheckBGEraseStatus( CheckStyle(), CheckStyle() ));

		/* アニメーション用キャッシュバッファクリア	*/
		CleanImageData();
	}

	return GCControl::KeyPress( usKeyCode, ulStatus );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	表示数値設定
 *
 *	<parameter>		:	(i)GValue gvValue;	:設定値
 *
 *	<return>		:	0:	正常値
 *						GTEXT_ERROR_UNDER_MIN_LIMIT:最小値以下
 *						GTEXT_ERROR_OVER_MAX_LIMIT:最大値以上
 *
 *	<description>	:	テキストボックスに表示する値を設定する。
 *						表示フォーマットにしたがって数値を文字列に変換する。
 *						このとき、最大値と最小値の値をチェックし範囲外の時に
 *						は戻り値にエラーを返す。
 *						なお、エラーチェックを行うのは、
 *							GTEXT_TYPE_SHORT
 *							GTEXT_TYPE_USHORT
 *							GTEXT_TYPE_LONG
 *							GTEXT_TYPE_ULONG
 *						の時に実施する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
short  GCTextBox::SetValue( GValue gvValue )
{
	short nRet = 0;
	//char *pFormat;
	GTCHAR *pFormat;

	pFormat = GRCLoadString( m_usFormatID );

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	_gtscpy( m_pSubString, m_pString );
#endif
	switch( m_ucTextType ){
		case GTEXT_TYPE_STRING:
			/* 無処理 */
			break;
		case GTEXT_TYPE_SHORT:
#ifndef __GDELETE_PROP_RANGE__
			/* 最小値チェック */
			if( GetCheckMinStatus() == TRUE && 
					gvValue.nValue < m_gvMinValue.nValue ){
				nRet = GTEXT_ERROR_UNDER_MIN_LIMIT;
			}
			/* 最大値チェック */
			if( GetCheckMaxStatus() == TRUE && 
					gvValue.nValue > m_gvMaxValue.nValue ){
				nRet = GTEXT_ERROR_OVER_MAX_LIMIT;
			}
#endif//__GDELETE_PROP_RANGE__
			//sprintf( m_pString, pFormat, gvValue.nValue );
			_sgtprintf( m_pString, pFormat, gvValue.nValue );

			break;
		case GTEXT_TYPE_USHORT:
#ifndef __GDELETE_PROP_RANGE__
			/* 最小値チェック */
			if( GetCheckMinStatus() == TRUE && 
					gvValue.usValue < m_gvMinValue.usValue ){
				nRet = GTEXT_ERROR_UNDER_MIN_LIMIT;
			}
			/* 最大値チェック */
			if( GetCheckMaxStatus() == TRUE && 
					gvValue.usValue > m_gvMaxValue.usValue ){
				nRet = GTEXT_ERROR_OVER_MAX_LIMIT;
			}
#endif//__GDELETE_PROP_RANGE__
			//sprintf( m_pString, pFormat, gvValue.usValue );
			_sgtprintf( m_pString, pFormat, gvValue.usValue );
			break;
		case GTEXT_TYPE_LONG:
#ifndef __GDELETE_PROP_RANGE__
			/* 最小値チェック */
			if( GetCheckMinStatus() == TRUE &&
						gvValue.lValue < m_gvMinValue.lValue ){
				nRet = GTEXT_ERROR_UNDER_MIN_LIMIT;
			}
			/* 最大値チェック */
			if( GetCheckMaxStatus() == TRUE &&
						gvValue.lValue > m_gvMaxValue.lValue ){
				nRet = GTEXT_ERROR_OVER_MAX_LIMIT;
			}
#endif//__GDELETE_PROP_RANGE__
			//sprintf( m_pString, pFormat, gvValue.lValue );
			_sgtprintf( m_pString, pFormat, gvValue.lValue );
			break;
		case GTEXT_TYPE_ULONG:
#ifndef __GDELETE_PROP_RANGE__
			/* 最小値チェック */
			if( GetCheckMinStatus() == TRUE &&
						gvValue.ulValue < m_gvMinValue.ulValue ){
				nRet = GTEXT_ERROR_UNDER_MIN_LIMIT;
			}
			/* 最大値チェック */
			if( GetCheckMaxStatus() == TRUE && 
						gvValue.ulValue > m_gvMaxValue.ulValue ){
				nRet = GTEXT_ERROR_OVER_MAX_LIMIT;
			}
#endif//__GDELETE_PROP_RANGE__
			//sprintf( m_pString, pFormat, gvValue.ulValue );
			_sgtprintf( m_pString, pFormat, gvValue.ulValue );
			break;
		case GTEXT_TYPE_FLOAT:
#ifndef PROHIBIT_FLOATING_DECIMAL
			/* 範囲チェックは実施しない */
			//sprintf( m_pString, pFormat, gvValue.fValue );
			_sgtprintf( m_pString, pFormat, gvValue.fValue );
#endif
			break;
	}

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( _gtscmp( m_pString,m_pSubString ) == 0 ){
		return nRet;
	}
#endif
	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, CheckBGEraseStatus( CheckStyle(), CheckStyle() ));
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();

	return nRet;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	表示数値取得
 *
 *	<parameter>		:	(i)GValue *gvValue;	:値を格納するGValue変数へのポインタ
 *
 *	<return>		:	0:	正常値
 *						GTEXT_ERROR_UNDER_MIN_LIMIT:最小値以下
 *						GTEXT_ERROR_OVER_MAX_LIMIT:最大値以上
 *
 *	<description>	:	テキストボックスに表示している値を取得する。
 *						表示フォーマットにしたがって文字列を数値に変換する。
 *						このとき、最大値と最小値の値をチェックし範囲外の時に
 *						は戻り値にエラーを返す。
 *						なお、エラーチェックを行うのは、
 *							GTEXT_TYPE_SHORT
 *							GTEXT_TYPE_USHORT
 *							GTEXT_TYPE_LONG
 *							GTEXT_TYPE_ULONG
 *						の時に実施する。
 *
 *	<exception>		:	gvValueがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCTextBox::GetValue( GValue *gvValue )
{
	short nRet = 0;
	//char *pFormat;
	GTCHAR *pFormat;
	// 2004.08.03 mod by ILC GEN2ALL-35 >>
	signed int nWork;
	unsigned int usWork;
	// 2004.08.03 mod by ILC GEN2ALL-35 <<

#ifdef CHECK_PARAMETER
	if (gvValue == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	pFormat = GRCLoadString( m_usFormatID );

	switch( m_ucTextType ){
		case GTEXT_TYPE_STRING:
			break;
		case GTEXT_TYPE_SHORT:
			//sscanf( m_pString, pFormat, &gvValue->nValue );
			// 2004.08.03 mod by ILC GEN2ALL-35 >>
			//_sgtscanf( m_pString, pFormat, &gvValue->nValue );
			_sgtscanf( m_pString, pFormat, &nWork );
			gvValue->nValue = (short)nWork;
			// 2004.08.03 mod by ILC GEN2ALL-35 <<

			//if( strlen( m_pString ) == 0 ){
			if( _gtslen( m_pString ) == 0 ){
				nRet = GTEXT_ERROR_INVALID_VALUE;
				break;
			}
#ifndef __GDELETE_PROP_RANGE__
			/* 最小値チェック */
			if( GetCheckMinStatus() == TRUE 
					&& gvValue->nValue < m_gvMinValue.nValue ){
				nRet = GTEXT_ERROR_UNDER_MIN_LIMIT;
				break;
			}
			/* 最大値チェック */
			if( GetCheckMaxStatus() == TRUE 
					&& gvValue->nValue > m_gvMaxValue.nValue ){
				nRet = GTEXT_ERROR_OVER_MAX_LIMIT;
				break;
			}
#endif//__GDELETE_PROP_RANGE__
			break;
		case GTEXT_TYPE_USHORT:
			//sscanf( m_pString, pFormat, &gvValue->usValue );
			// 2004.08.03 mod by ILC GEN2ALL-35 >>
			//_sgtscanf( m_pString, pFormat, &gvValue->usValue );
			_sgtscanf( m_pString, pFormat, &usWork );
			gvValue->usValue = (unsigned short)usWork;
			// 2004.08.03 mod by ILC GEN2ALL-35 <<
			//if( strlen( m_pString ) == 0 ){
			if( _gtslen( m_pString ) == 0 ){
				nRet = GTEXT_ERROR_INVALID_VALUE;
				break;
			}
#ifndef __GDELETE_PROP_RANGE__
			/* 最小値チェック */
			if( GetCheckMinStatus() == TRUE 
				&& gvValue->usValue < m_gvMinValue.usValue ){
				nRet = GTEXT_ERROR_UNDER_MIN_LIMIT;
				break;
			}
			/* 最大値チェック */
			if( GetCheckMaxStatus() == TRUE 
				&& gvValue->usValue > m_gvMaxValue.usValue ){
				nRet = GTEXT_ERROR_OVER_MAX_LIMIT;
				break;
			}
#endif//__GDELETE_PROP_RANGE__
			break;
		case GTEXT_TYPE_LONG:
			//sscanf( m_pString, pFormat, &gvValue->lValue );
			_sgtscanf( m_pString, pFormat, &gvValue->lValue );
			//if( strlen( m_pString ) == 0 ){
			if( _gtslen( m_pString ) == 0 ){
				nRet = GTEXT_ERROR_INVALID_VALUE;
				break;
			}
#ifndef __GDELETE_PROP_RANGE__
			/* 最小値チェック */
			if( GetCheckMinStatus() == TRUE 
				&& gvValue->lValue < m_gvMinValue.lValue ){
				nRet = GTEXT_ERROR_UNDER_MIN_LIMIT;
				break;
			}
			/* 最大値チェック */
			if( GetCheckMaxStatus() == TRUE 
				&& gvValue->lValue > m_gvMaxValue.lValue ){
				nRet = GTEXT_ERROR_OVER_MAX_LIMIT;
				break;
			}
#endif//__GDELETE_PROP_RANGE__
			break;
		case GTEXT_TYPE_ULONG:
			//sscanf( m_pString, pFormat, &gvValue->ulValue );
			_sgtscanf( m_pString, pFormat, &gvValue->ulValue );
			//if( strlen( m_pString ) == 0 ){
			if( _gtslen( m_pString ) == 0 ){
				nRet = GTEXT_ERROR_INVALID_VALUE;
				break;
			}
#ifndef __GDELETE_PROP_RANGE__
			/* 最小値チェック */
			if( GetCheckMinStatus() == TRUE 
				&& gvValue->ulValue < m_gvMinValue.ulValue ){
				nRet = GTEXT_ERROR_UNDER_MIN_LIMIT;
				break;
			}
			/* 最大値チェック */
			if( GetCheckMaxStatus() == TRUE 
				&& gvValue->ulValue > m_gvMaxValue.ulValue ){
				nRet = GTEXT_ERROR_OVER_MAX_LIMIT;
				break;
			}
#endif//__GDELETE_PROP_RANGE__
			break;
		case GTEXT_TYPE_FLOAT:
#ifndef PROHIBIT_FLOATING_DECIMAL
			//sscanf( m_pString, pFormat, &gvValue->fValue );
			_sgtscanf( m_pString, pFormat, &gvValue->fValue );
#endif
			break;
	}
	return nRet;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	表示バッファ設定
 *
 *	<parameter>		:	(i)unsigned long ulBufferSize;	:バッファサイズ
 *						(i)char *pStringBuffer; :文字列バッファ
 *
 *	<return>		:	FALSE:	設定失敗
 *						TRUE:	設定成功
 *
 *	<description>	:	表示バッファを設定する。
 *						pStringBufferがNULLの場合は、内部的にメモリを
 *						確保する。文字列バッファが指定してある場合は、
 *						そのバッファを設定する。
 *
 *	<exception>		:	pStringBufferがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *
 *						メモリ確保の戻り値がNULLの場合:
 *						メモリ確保異常(エラーコードGERROR_NO_MEM)
 *						戻り値:-1
 */
short GCTextBox::SetStringBuffer( unsigned long ulBufferSize, 
//									char *pStringBuffer )
									GTCHAR *pStringBuffer )
{
	//char *pBuffer;
	GTCHAR *pBuffer;

//#ifdef CHECK_PARAMETER
//	if (pStringBuffer == NULL) {
//		int nCondition = 1;
//		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
//		GDSetGlobalError (GERROR_BAD_PARAMETER);
//		return FALSE;
//	}
//#endif

	/* バッファが指定してあるか */
	if( pStringBuffer == NULL ){
		/* 指定無し */
		/* メモリ確保 */
//		pBuffer = (char*)malloc( sizeof(char) * (ulBufferSize+1) );
		//pBuffer = (char*)GMMemoryAlloc( m_ucMemorySpaceType, m_ucMemorySpacePlane, sizeof(char) * (ulBufferSize+1) );
		pBuffer = (GTCHAR*)GMMemoryAlloc( m_ucMemorySpaceType, m_ucMemorySpacePlane, sizeof(GTCHAR) * (ulBufferSize+1) );
#ifdef CHECK_MEM
		if (pBuffer == NULL) {
		int nCondition = 1;
			GABORTERROR (nCondition, GERROR_NO_MEM);
			GDSetGlobalError (GERROR_NO_MEM);
			return FALSE;
		}
#endif
		if( pBuffer == NULL ){
			return FALSE;
		}
		//memset( pBuffer, 0, sizeof(char) * ulBufferSize+1 );
		GDMZeroClear( pBuffer, sizeof(GTCHAR) * (ulBufferSize+1) );
	}else{
		/* 指定あり */
		pBuffer = pStringBuffer;
	}
	/* 文字列コピー */
	//memcpy( pBuffer, m_pString, min( m_ulLimitLength, ulBufferSize ) );
	memcpy( pBuffer, m_pString, min( m_ulLimitLength, ulBufferSize )*sizeof(GTCHAR) );

	/* ユーザ指定バッファを使用中? */
	if( m_fUserBuffer == FALSE ){
		/* 未使用のためメモリ解放 */
		if( m_pString != NULL ){
//			free( m_pString );
			GMMemoryFree( m_ucMemorySpaceType, m_ucMemorySpacePlane, m_pString );
		}
	}

	/* 新たにユーザ指定バッファを使用するか */
	if( pStringBuffer != NULL ){
		/* する */
		m_fUserBuffer = TRUE;
	}else{
		/* しない */
		m_fUserBuffer = FALSE;
	}

	/* バッファ設定 */
	m_pString = pBuffer;

	/* サブバッファの処理 */
	/* メモリ解放 */
	if( m_pSubString != NULL ){
//		free( m_pSubString );
		GMMemoryFree( m_ucMemorySpaceType, m_ucMemorySpacePlane, m_pSubString );
	}
	/* 新たにメモリ確保 */
//	m_pSubString = (char*)malloc( sizeof(char) * (ulBufferSize*1.5+1) );
	//m_pSubString = (char*)GMMemoryAlloc( m_ucMemorySpaceType, m_ucMemorySpacePlane, sizeof(char) * ((unsigned long)ceil(ulBufferSize*1.5)+1) );
	// 浮動小数禁止対応 >>
	//m_pSubString = (GTCHAR*)GMMemoryAlloc( m_ucMemorySpaceType, m_ucMemorySpacePlane, sizeof(GTCHAR) * ((unsigned long)ceil(ulBufferSize*1.5)+1) );
	m_pSubString = (GTCHAR*)GMMemoryAlloc( m_ucMemorySpaceType, m_ucMemorySpacePlane, sizeof(GTCHAR) * (ulBufferSize + ((ulBufferSize + 1 )/2)+1) );
	// 浮動小数禁止対応 <<
#ifdef CHECK_MEM
	if (m_pSubString == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
		return FALSE;
	}
#endif
	if( m_pSubString == NULL ){
		if( m_fUserBuffer == FALSE && m_pString != NULL ){
//			free( m_pString );
			GMMemoryFree( m_ucMemorySpaceType, m_ucMemorySpacePlane, m_pString );
		}
		return FALSE;
	}
	//memset( m_pSubString, 0, sizeof(char) * ((unsigned long)ceil(ulBufferSize*1.5)+1) );
	// 浮動小数禁止対応 >>
	//memset( m_pSubString, 0, sizeof(GTCHAR) * ((unsigned long)ceil(ulBufferSize*1.5)+1) );
	GDMZeroClear( m_pSubString, sizeof(GTCHAR) * (ulBufferSize + ((ulBufferSize + 1 )/2)+1) );
	// 浮動小数禁止対応 <<

	/* 最大文字列設定 */
	m_ulLimitLength = ulBufferSize;
	
	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	表示バッファ取得
 *
 *	<parameter>		:	(i)unsigned long *ulBufferSize;	:バッファサイズを
 *														 格納する変数への
 *														 ポインタ
 *
 *	<return>		:	表示バッファのアドレス
 *
 *	<description>	:	表示バッファを取得する。
 *
 *	<exception>		:	ulBufferSizeがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
//char* GCTextBox::GetStringBuffer( unsigned long *ulBufferSize  )
GTCHAR* GCTextBox::GetStringBuffer( unsigned long *ulBufferSize  )
{
#ifdef CHECK_PARAMETER
	if (ulBufferSize == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return NULL;
	}
#endif

	*ulBufferSize = m_ulLimitLength;
	return m_pString;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	文字コード確認
 *
 *	<parameter>		:	(i)unsigned short usCharCode;	:確認する文字コード
 *
 *	<return>		:	FALSE:	入力不可
 *						TRUE:	入力可
 *
 *	<description>	:	指定文字コードが入力可能文字か確認する。
 */
short GCTextBox::ConfirmCharacter( unsigned short usCharCode )
{
#ifdef _UNICODE
	GTCHAR szNumber[]={0x0030,0x0031,0x0032,0x0033,0x0034,0x0035,0x0036,0x0037,0x0038,0x0039,0x0000};
	GTCHAR szSmallLetter[]={0x0061,0x0062,0x0063,0x0064,0x0065,0x0066,0x0067,0x0068,0x0069,0x006A,0x006B,0x006C,0x006D,0x006E,0x006F,0x0070,0x0071,0x0072,0x0073,0x0074,0x0075,0x0076,0x0077,0x0078,0x0079,0x007A,0x0000};
	GTCHAR szLargeLetter[]={0x0041,0x0042,0x0043,0x0044,0x0045,0x0046,0x0047,0x0048,0x0049,0x004A,0x004B,0x004C,0x004D,0x004E,0x004F,0x0050,0x0051,0x0052,0x0053,0x0054,0x0055,0x0056,0x0057,0x0058,0x0059,0x005A,0x0000};
	GTCHAR szSymbolLetter[]={0x0020,0x0021,0x0022,0x0023,0x0024,0x0025,0x0026,0x0027,0x0028,0x0029,0x002A,0x002B,0x002C,0x002D,0x002E,0x002F,0x003A,0x003B,0x003C,0x003D,0x003E,0x003F,0x0040,0x005B,0x005C,0x005D,0x005E,0x005F,0x0060,0x007B,0x007C,0x007D,0x007E,0x0000};
	GTCHAR szUnsignedLetter[]={0x0030,0x0031,0x0032,0x0033,0x0034,0x0035,0x0036,0x0037,0x0038,0x0039,0x0000};
	GTCHAR szSignedLetter[]={0x0030,0x0031,0x0032,0x0033,0x0034,0x0035,0x0036,0x0037,0x0038,0x0039,0x002D,0x0000};
	GTCHAR szFloatLetter[]={0x0030,0x0031,0x0032,0x0033,0x0034,0x0035,0x0036,0x0037,0x0038,0x0039,0x002D,0x002E,0x0000};
#else
	char szNumber[]="0123456789";
	char szSmallLetter[]="abcdefghijklmnopqrstuvwxyz";
	char szLargeLetter[]="ABCDEFGHIJKLMNOPQRSTUVWXYZ";
	char szSymbolLetter[]=" !\"#$%&'()-=^~|@`[{;+:*]},<.>/?\\_";
	char szUnsignedLetter[]="0123456789";
	char szSignedLetter[]="0123456789-";
	char szFloatLetter[]="0123456789-.";
#endif

	if( IsSameness( ( GTCHAR )usCharCode ) == TRUE ){
		return TRUE;
	}

	switch( GetTextType() ){
		case GTEXT_TYPE_STRING:	/* 文字列 */
			/* 数値入力確認 */
			if( GetRefuseInputNumberStatus() == TRUE ){
				//if( FindCharacter( (char)usCharCode, "0123456789") == TRUE ){
				if( ((usCharCode & 0xFF00) == 0 ) && FindCharacter( (GTCHAR)usCharCode, szNumber) == TRUE ){
					return FALSE;
				}
			}
			/* 半角小文字入力確認 */
			if( GetRefuseInputSmallLetterStatus() == TRUE ){
				if( ((usCharCode & 0xFF00) == 0 ) && FindCharacter( (GTCHAR)usCharCode, 
								//"abcdefghijklmnopqrstuvwxyz") == TRUE ){
								szSmallLetter) == TRUE ){
					return FALSE;
				}
			}
			/* 半角大文字入力確認 */
			if( GetRefuseInputCapitalLetterStatus() == TRUE ){
				if( ((usCharCode & 0xFF00) == 0 ) && FindCharacter( (GTCHAR)usCharCode, 
								//"ABCDEFGHIJKLMNOPQRSTUVWXYZ") == TRUE ){
								szLargeLetter) == TRUE ){
					return FALSE;
				}
			}
			/* 記号入力確認 */
			if( GetRefuseInputSymbolLetterStatus() == TRUE ){
				if( ((usCharCode & 0xFF00) == 0 ) && FindCharacter( (GTCHAR)usCharCode, 
									//" !\"#$%&'()-=^~|@`[{;+:*]},<.>/?\\_") == TRUE ){
									szSymbolLetter) == TRUE ){
					return FALSE;
				}
			}
			/* 全角入力確認 */
			if( GetRefuseInputFullLetterStatus() == TRUE ){
				if( (usCharCode & 0xFF00) != 0 ){
					return FALSE;
				}
			}
			break;
		case GTEXT_TYPE_SHORT:	/* short	*/
		case GTEXT_TYPE_LONG:	/* long		*/
			if( ((usCharCode & 0xFF00) != 0 ) || FindCharacter( (GTCHAR)usCharCode, 
							//"0123456789-") == FALSE ){
							szSignedLetter) == FALSE ){
				return FALSE;
			}
			break;
		case GTEXT_TYPE_USHORT:	/* unsigned short */
		case GTEXT_TYPE_ULONG:	/* unsigned long */
			if( ((usCharCode & 0xFF00) != 0 ) || FindCharacter( (GTCHAR)usCharCode, 
							//"0123456789") == FALSE ){
							szUnsignedLetter) == FALSE ){
				return FALSE;
			}
			break;
		case GTEXT_TYPE_FLOAT:	/* float */
			if( ((usCharCode & 0xFF00) != 0 ) || FindCharacter( (GTCHAR)usCharCode, 
							//"0123456789-.") == FALSE ){
							szFloatLetter) == FALSE ){
				return FALSE;
			}
			break;
	}
	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	文字コードの検索
 *
 *	<parameter>		:	(i)char c;		:確認する文字コード
 *						(i)char* search;:検索文字
 *
 *	<return>		:	FALSE:	指定文字は検索文字には存在しない
 *						TRUE:	指定文字は検索文字には存在する
 *
 *	<description>	:	指定文字コードが検索文字に存在するか確認する。
 *
 *	<exception>		:	searchがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
//short GCTextBox::FindCharacter( char c, char* search )
short GCTextBox::FindCharacter( GTCHAR c, GTCHAR* search )
{
	long l;
	long lLen;

#ifdef CHECK_PARAMETER
	if (search == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	//lLen = strlen(search);
	lLen = _gtslen(search);

	/* １文字ずつ確認し該当文字があるか確認する */
	for( l = 0; l < lLen; l++ ){
		if( search[l] == c ){
			return TRUE;
		}
	}
	return FALSE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	コンマ付き表示用文字列の作成
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	表示中の文字列をコンマつきに変換する。
 */
void GCTextBox::CreateCommaString()
{
	//char cTemp;
	GTCHAR cTemp;
	short nStart,nEnd;
	long l,lLen,lPos,nCount;
#ifdef _UNICODE
	GTCHAR szUnsignedLetter[]={0x0030,0x0031,0x0032,0x0033,0x0034,0x0035,0x0036,0x0037,0x0038,0x0039,0x0000};
#else
	char szUnsignedLetter[]="0123456789";
#endif
	
	/* 文字列およびfloatの場合は、実施しない。 */
	if( GetTextType() == GTEXT_TYPE_STRING 
			|| GetTextType() == GTEXT_TYPE_FLOAT ){
		return;
	}
	
	/*
	 * <方針>
	 * 文字列を解析して正しい位置にカンマをつけるのは難しいため、下から
	 * 3文字(3バイト)ずつを区切りとしてカンマをつける。
	 * ただし、数値が見つかった位置から開始し、数値以外の文字が見つかった
	 * 時点で終了とする。
	 */
	 nCount = 0;
	 lPos = 0;
	 nStart = nEnd = FALSE;
	 //lLen = strlen( m_pString );
	 lLen = _gtslen( m_pString );
	 for( l = lLen - 1; l >= 0; l-- ){
		//if( FindCharacter( (char)m_pString[l], "0123456789") == TRUE 
		if( FindCharacter( (char)m_pString[l], szUnsignedLetter) == TRUE 
													&& nEnd == FALSE ){
			if( nStart == FALSE ){
				nStart = TRUE;
			}

			/* カンマをつける桁か確認 */
			if( nCount == 3 ){
				m_pSubString[lPos++]=',';
				nCount = 0;
			}
			/* 文字コピー */
			m_pSubString[lPos++]=m_pString[l];
			nCount++;
		}else{
			/* 既に数値文字が開始している場合は、終了する */
			if( nStart == TRUE ){
				nEnd = TRUE;
			}
			/* 文字コピー */
			m_pSubString[lPos++] = m_pString[l];
		}
	}

	 // 入替
	 for( l = 0, lPos -=1; l < lPos; l++, lPos-- ){
		cTemp = m_pSubString[l];
		m_pSubString[l] = m_pSubString[lPos];
		m_pSubString[lPos] = cTemp;
	 }

}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス状態設定
 *
 *	<parameter>		:	(i)short fStatus;	:フォーカスあり/なしの状態
 *												FALSE:	フォーカスなし
 *												TRUE:	フォーカスあり
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのフォーカス状態を設定する。
 */
void GCTextBox::SetFocusStatus( short fStatus )
{
	GColor gcBefore, gcAfter;

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( GetFocusStatus() == fStatus ){
		return;
	}
#endif

	gcBefore = CheckStyle();
	SetStyleStatus( GW_STYLE_FOCUS, fStatus );
	gcAfter = CheckStyle();

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, CheckBGEraseStatus( gcBefore, gcAfter ) );
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	背景描画判定処理
 *
 *	<parameter>		:	(i)GColor ucBeforeColor;	:変更前の背景色
 *						(i)GColor ucAfterColor;		:変更後の背景色
 *
 *	<return>		:	再描画の状態:
 *							GW_REFRESH_BGNOERASE:背景の描画の必要なし
 *							GW_REFRESH_BGERASE:背景の描画の必要あり
 *
 *	<description>	:	背景色の変化から背景の再描画状態を取得する。
 */
short GCTextBox::CheckBGEraseStatus( GColor ucBeforeColor, GColor ucAfterColor )
{
	if( ucAfterColor == -1 ){
		return GW_REFRESH_BGERASE;
	}
	return GW_REFRESH_BGNOERASE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	背景塗り潰し状態設定
 *
 *	<parameter>		:	(i)short nBackGroundPattern;	:背景の塗り潰し状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	背景色の塗り潰し状態を設定する。
 *						対応する塗り潰し状態はNO_DRAWとFILL_BACK_COLOR
 */
void GCTextBox::SetBackGroundPattern( short nBackGroundPattern )
{
	GColor gcBefore, gcAfter;

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_nBackGroundPattern == nBackGroundPattern ){
		return;
	}
#endif
	gcBefore = CheckStyle();
	m_nBackGroundPattern = nBackGroundPattern;
	gcAfter = CheckStyle();

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, CheckBGEraseStatus( gcBefore, gcAfter ) );
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	背景塗り潰し状態取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	背景の塗り潰し状態
 *							NO_DRAW:塗り潰しなし
 *							FILL_BACK_COLOR:背景塗り潰し
 *
 *	<description>	:	背景色の塗り潰し状態を設定する。
 *						対応する塗り潰し状態はNO_DRAWよFILL_BACK_COLOR
 */
short GCTextBox::GetBackGroundPattern()
{
	return m_nBackGroundPattern;
}

#ifndef __GDELETE_PROP_FOCUS__
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス時効果設定
 *
 *	<parameter>		:	(i)unsigned char ucFocusEffect;	
 *													:フォーカス時効果
 *
 *	<return>		:	なし
 *
 *	<description>	:	フォーカス時効果を設定する。
 *						ucFocusEffectは以下の値のいずれかを設定する。
 *							GFOCUS_EFFECT_CHG_COLOR:	デザイン変更
 *							GFOCUS_EFFECT_NON:			効果なし
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCTextBox::SetFocusEffect( unsigned char ucFocusEffect )
{
	GColor gcBefore, gcAfter;

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_ucFocusEffect == ucFocusEffect ){
		return;
	}
#endif
	gcBefore = CheckStyle();
	m_ucFocusEffect = ucFocusEffect;
	gcAfter = CheckStyle();

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, CheckBGEraseStatus( gcBefore, gcAfter ) );
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス時効果取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	GFOCUS_EFFECT_CHG_COLOR:	デザイン変更
 *						GFOCUS_EFFECT_NON:			効果なし
 *						上記以外: 不正な表示設定
 *
 *	<description>	:	フォーカス時効果の設定を取得する
 */
unsigned char GCTextBox::GetFocusEffect()
{
	return m_ucFocusEffect;
}
#endif//__GDELETE_PROP_FOCUS__

#ifndef __GDELETE_PROP_SCROLL__
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプション文字列のはみ出し確認
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	はみ出し状態
 *							FALSE:はみ出してない
 *							TRUE:はみ出している
 *
 *	<description>	:	コントロールに設定されているキャプション文字列が
 *						コントロールのキャプション表示領域からはみ出して
 *						いるかどうかの確認関数
 */
short GCTextBox::IsCaptionOutOfBounds()
{
	short nRet = FALSE;
	HGFONT hFont;		/* フォントハンドル			*/
	GCWDC *pDC;
	HGDRAW hDraw;
	GRect grClient,grInside;
	GPoint gptSize;

	pDC = GCWGetScreen()->GetWDC();

	hDraw = pDC->GetHGDRAW();
	hFont = GDSetSimpleFontResource( hDraw, m_usFontID ); /* 登録 */

	GetClientRect(&grClient);
#ifndef __GDELETE_PROP_BORDER__
/* 色空間 */
#ifndef	_DISABLE_GLAYER_
	GDDrawRectBorderResource( NULL, &grClient, &grInside, GCWGetScreen()->GetID(), GCBaseWindow::m_usLayerID, m_usBorderID, 0 );
#else
	GDDrawRectBorderResource( NULL, &grClient, &grInside, 1, 1, m_usBorderID, 0 );
#endif
/* 色空間 */
#else//__GDELETE_PROP_BORDER__
	grInside = grClient;
#endif//__GDELETE_PROP_BORDER__
	gptSize = GDGetStringSize( hDraw, m_pString  );
	if( grInside.nXmax - grInside.nXmin + 1 - (m_gcCaption.nLeftMargin + m_gcCaption.nRightMargin)  < gptSize.nX ){
		nRet = TRUE;
	}
	if( grInside.nYmax - grInside.nYmin + 1 - (m_gcCaption.nTopMargin + m_gcCaption.nBottomMargin) < gptSize.nY ){
		nRet = TRUE;
	}

	GFReleaseFont( hFont );								  /* 開放 */

	return nRet;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプションスクロールの終了状態確認
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	スクロール終了状態
 *							FALSE:スクロール中
 *							TRUE:スクロール終了
 *
 *	<description>	:	コントロールに設定されているキャプション文字列が
 *						スクロール途中かの確認関数。
 */
short GCTextBox::IsCaptionScrollFinish()
{
	short nRet = FALSE;
	HGFONT hFont;		/* フォントハンドル			*/
	GCWDC *pDC;
	HGDRAW hDraw;
	GRect grClient,grInside;
	short nStringWidth,nAreaWidth;

	if( m_gcsScroll.ucAction == GCSCROLL_ACTION_STOP ){
		return TRUE;
	}

	pDC = GCWGetScreen()->GetWDC();

	hDraw = pDC->GetHGDRAW();
	hFont = GDSetSimpleFontResource( hDraw, m_usFontID ); /* 登録 */

	GetClientRect(&grClient);
#ifndef __GDELETE_PROP_BORDER__
/* 色空間 */
#ifndef	_DISABLE_GLAYER_
	GDDrawRectBorderResource( NULL, &grClient, &grInside, GCWGetScreen()->GetID(), GCBaseWindow::m_usLayerID, m_usBorderID, 0 );
#else
	GDDrawRectBorderResource( NULL, &grClient, &grInside, 1, 1,m_usBorderID, 0 );
#endif
/* 色空間 */
#else//__GDELETE_PROP_BORDER__
	grInside = grClient;
#endif//__GDELETE_PROP_BORDER__
	nStringWidth = GDGetStringWidth( hDraw, m_pString  );
	nAreaWidth = (short)((grInside.nXmax - grInside.nXmin + 1) - ( m_gcCaption.nLeftMargin + m_gcCaption.nRightMargin ));

	if( m_gcsScroll.gcspProperty.ucStartPosition == GCSCROLL_START_RIGHT ){
		if( m_gcsScroll.lScrollPosition > nAreaWidth + nStringWidth ){
			nRet = TRUE;
		}
	}else{
		switch( m_gcCaption.ucHPosition ){
			case GCAPTION_POS_LEFT:
				if( m_gcsScroll.lScrollPosition > nStringWidth ){
					nRet = TRUE;
				}
				break;
			case GCAPTION_POS_CENTER:
				if( m_gcsScroll.lScrollPosition > nStringWidth / 2 + nAreaWidth / 2  ){
					nRet = TRUE;
				}
				break;
			case GCAPTION_POS_RIGHT:
				if( m_gcsScroll.lScrollPosition > nAreaWidth ){
					nRet = TRUE;
				}
				break;
		}

	}

	GFReleaseFont( hFont );								  /* 開放 */

	return nRet;
}
#endif//__GDELETE_PROP_SCROLL__

/*
 *	<histroy>		:  2.00 [ILCD] shengst 関数作成	(2007/10/22)	
 *
 *	<summary>		:	チェック入力可能文字の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	チェック文字列
 
 *
 *	<description>	:   チェック入力可能文字の取得
 */
GTCHAR *GCTextBox::GetCheckLetter( void )
{
	GTCHAR *pLetter = GRCLoadString( m_usInputStringID );
	return pLetter;
}

/*
 *	<histroy>		:  2.00 [ILCD] shengst 関数作成	(2007/10/22)	
 *
 *	<summary>		:	チェック入力可能文字と入力文字同じですか
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	false: 同じではない
 *                      true : 同じです
 *
 *	<description>	:   チェック入力可能文字と入力文字同じですか
 */
bool GCTextBox::IsSameness( GTCHAR usInputLetter )
{
	GTCHAR *pCheckLetter = GetCheckLetter( );
	if( pCheckLetter != NULL )
	{
		int nIndex = 0;
		int iLength = _gtslen( pCheckLetter );
		for( nIndex = 0; nIndex < iLength; nIndex++ )
		{
			if( usInputLetter == pCheckLetter[nIndex] )
			{
				return TRUE;
			}
		}
		if( nIndex == iLength )
		{
			return FALSE;
		}
	}
	return FALSE;
}


/*
 *	<histroy>		:  2.00  関数作成	(2007/10/31)	
 *
 *	<summary>		:	カーソルを位置設定する
 *
 *	<parameter>		:	(i)unsigned short usPos: カーソル位置
 *
 *	<return>		:	なし
 *                      
 *
 *	<description>	:   カーソルを位置設定する
 */
void GCTextBox::SetCursorPosition (unsigned short usPos )
{
	GCWDC *pDC = GCWGetScreen()->GetWDC();
	GTCHAR *pChar;
	unsigned short i;
	unsigned short usCaretPosNow = 0;
	HGDRAW hDraw = pDC->GetHGDRAW();
	long lStrLength;
	long j = 0;

	lStrLength = GDGetStringLength( hDraw, m_pString );

	
	if (  lStrLength > usPos ) {

		for( i = 0; i < usPos; i++){
			pChar = GDGetNextChar( hDraw, m_pString, 
				&m_pString[usCaretPosNow] );
			usCaretPosNow = pChar -	&m_pString[0];
			
		}
		m_ulCaretPos = usCaretPosNow;
		
	}
	else {
		for( j=0; j < lStrLength; j++ ){
			pChar = GDGetNextChar( hDraw, m_pString, 
				&m_pString[usCaretPosNow] );
			usCaretPosNow = pChar -	&m_pString[0];
		}
		
		m_ulCaretPos = usCaretPosNow;//&m_pString[lStrLength] - &m_pString[0] ;

	}
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
	
	
}

/*
 *	<histroy>		:  2.00  関数作成	(2007/10/31)	
 *
 *	<summary>		:	カーソルを位置取得する
 *
 *	<parameter>		:	(i)unsigned short *usPos: カーソル位置
 *
 *	<return>		:	なし
 *                      
 *
 *	<description>	:   カーソルを位置取得する
 */
void GCTextBox::GetCursorPosition (unsigned short *ucPos )
{
	unsigned short usCaretPosSum = 0;
	GTCHAR *pChar;
	unsigned short usCaretPosNow = (unsigned short)m_ulCaretPos;

	if ( usCaretPosNow == 0 ) {
		*ucPos = 0;
		return ;
	}

	GCWDC *pDC = GCWGetScreen()->GetWDC();
	HGDRAW hDraw = pDC->GetHGDRAW();

	do{

		pChar = GDGetPrevChar( hDraw, m_pString, 
							   &m_pString[usCaretPosNow] );
		usCaretPosNow -= &m_pString[usCaretPosNow] - pChar;
		usCaretPosSum++;

	}while( m_pString != pChar );

	*ucPos = usCaretPosSum;

}

