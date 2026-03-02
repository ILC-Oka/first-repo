#include "gcradiobutton.hpp"
#include "gcpanel.hpp"
#include "gcscreen.hpp"
#include <gprivate.h>

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	コンストラクタ
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	コンストラクタ
 *						オブジェクトの種類の設定およびラジオボタンコントロール
 *						の各メンバ変数の初期化を行う。
 */
GCRadioButton::GCRadioButton()
{
	m_usType = GRADIOBUTTON;

	m_usRadioGroup = 0;

	m_usBorderID	= 0;
#ifndef __GDELETE_PROP_CAPTION__
	m_usFontID		= 0;
	m_usStringID	= 0;
#endif//__GDELETE_PROP_CAPTION__

#ifndef __GDELETE_PROP_FOCUS__
	m_ucFocusEffect = GFOCUS_EFFECT_CHG_COLOR;
#endif//__GDELETE_PROP_FOCUS__
	m_usBoxSize = 16;
#ifndef __GDELETE_PROP_FOCUS__
	m_gcFocusColor	= 0;
#endif//__GDELETE_PROP_FOCUS__
	m_gcBoxColor = 0;
#ifndef __GDELETE_PROP_ENABLE__
	m_gcDisableBoxColor = 0;
	m_gcDisableCaptionColor = 0;
#endif//__GDELETE_PROP_ENABLE__

#ifndef __GDELETE_PROP_CAPTION__
	GDMZeroClear( &m_gcCaption, sizeof(GCaption));
#endif//__GDELETE_PROP_CAPTION__

	m_ucStatus		= GRADIO_STATE_OFF;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	デストラクタ
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	デストラクタ
 */
GCRadioButton::~GCRadioButton()
{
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
 *						GRadioButtonでは、
 *							GM_SETSTATUS
 *						に対応している。
 *						
 *						汎用イベントの振分処理は、
 *						GCDefMsg( message, method )
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassMP( GCRadioButton )
	GCDef_GM_SETSTATUS()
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
 *						GCRadioButtonでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GCDefCBMsg( message, id, method )
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassCBMP( GCRadioButton )
GCEndClassCBMP();

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボックスサイズ設定
 *
 *	<parameter>		:	(i)unsigned short usID;	:チェックボックスサイズ
 *
 *	<return>		:	なし
 *
 *	<description>	:	ボックスのサイズを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCRadioButton::SetBoxSize( unsigned short usBoxSize )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_usBoxSize == usBoxSize ){
		return;
	}
#endif
	m_usBoxSize = usBoxSize;
	
	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボックスサイズ取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	ボックスサイズ
 *
 *	<description>	:	ボックスの設定サイズを取得する。
 */
unsigned short GCRadioButton::GetBoxSize()
{
	return m_usBoxSize;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ラジオグループ番号設定
 *
 *	<parameter>		:	unsigned short usRadioGroup; :ラジオグループ番号
 *
 *	<return>		:	なし
 *
 *	<description>	:	ラジオボタンのグループ番号を設定する。
 *						画面内にある同じグループ番号を持つラジオボタン
 *						コントロールは、排他動作を行う。
 */
void GCRadioButton::SetRadioGroup( unsigned short usRadioGroup )
{
	m_usRadioGroup = usRadioGroup;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ラジオグループ番号取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	ラジオグループ番号
 *
 *	<description>	:	ラジオボタンのグループ番号を取得する。
 */
unsigned short GCRadioButton::GetRadioGroup()
{
	return m_usRadioGroup;
}

/*
 *	<histroy>		:  1.00          関数作成		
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
void GCRadioButton::SetBorderID( unsigned short usID )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_usBorderID == usID ){
		return;
	}
#endif
	m_usBorderID = usID;
	
	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	立体枠リソースID取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	立体枠リソースID
 *
 *	<description>	:	立体枠のリソースID設定を取得する。
 */
unsigned short GCRadioButton::GetBorderID()
{
	return m_usBorderID;
}

#ifndef __GDELETE_PROP_CAPTION__
/*
 *	<histroy>		:  1.00          関数作成		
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
void GCRadioButton::SetFontID( unsigned short usID )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_usFontID == usID ){
		return;
	}
#endif
	m_usFontID = usID;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォントリソースID取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	フォントリソースID
 *
 *	<description>	:	フォントのリソースIDを取得する
 */
unsigned short GCRadioButton::GetFontID()
{
	return m_usFontID;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプション文字列リソースID設定
 *
 *	<parameter>		:	(i)unsigned short usID;	:キャプション文字列リソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	キャプション文字列のリソースIDを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCRadioButton::SetStringID( unsigned short usID )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_usStringID == usID ){
		return;
	}
#endif
	m_usStringID = usID;
	
	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプション文字列リソースID取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	キャプション文字列リソースID
 *
 *	<description>	:	キャプション文字列のリソースIDを取得する。
 */
unsigned short GCRadioButton::GetStringID()
{
	return m_usStringID;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプション情報設定
 *
 *	<parameter>		:	(i)GCaption *pCaption;	:キャプション情報へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	キャプション情報にpCaptionを設定する。
 *						なお、文字色以外はすべて無効となる。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pCaptionがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCRadioButton::SetCaption( GCaption *pCaption  )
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
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプション情報取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	キャプション情報へのポインタ
 *
 *	<description>	:	キャプション情報の設定を取得する。
 *						なお、文字色以外はすべて無効な設定である。
 */
GCaption *GCRadioButton::GetCaption()
{
	return &m_gcCaption;
}
#endif//__GDELETE_PROP_CAPTION__

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボックス色設定
 *
 *	<parameter>		:	(i)GColor gcColor;	:ボックス色
 *
 *	<return>		:	なし
 *
 *	<description>	:	ボックス色を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCRadioButton::SetBoxColor( GColor gcColor )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_gcBoxColor == gcColor ){
		return;
	}
#endif
	m_gcBoxColor = gcColor;
	
	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボックス色取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	ボックス色
 *
 *	<description>	:	ボックス色を取得する。
 */
GColor GCRadioButton::GetBoxColor()
{
	return m_gcBoxColor;
}

#ifndef __GDELETE_PROP_FOCUS__
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス時背景色設定
 *
 *	<parameter>		:	(i)GColor gcColor;	:フォーカス時背景色
 *
 *	<return>		:	なし
 *
 *	<description>	:	フォーカス時効果がGFOCUS_EFFECT_CHG_COLORの時の
 *						背景色を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCRadioButton::SetFocusColor( GColor gcColor )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_gcFocusColor == gcColor ){
		return;
	}
#endif
	m_gcFocusColor = gcColor;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス時背景色取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	フォーカス時背景色
 *
 *	<description>	:	フォーカス時効果がGFOCUS_EFFECT_CHG_COLOR
 *						の時の背景色を取得する。
 */
GColor GCRadioButton::GetFocusColor()
{
	return m_gcFocusColor;
}
#endif//__GDELETE_PROP_FOCUS__

#ifndef __GDELETE_PROP_ENABLE__
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	無効時文字色設定
 *
 *	<parameter>		:	(i)GColor gcColor;	:無効時文字色
 *
 *	<return>		:	なし
 *
 *	<description>	:	コントロール無効時の文字色を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCRadioButton::SetDisableCaptionColor( GColor gcColor )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_gcDisableCaptionColor == gcColor ){
		return;
	}
#endif
	m_gcDisableCaptionColor = gcColor;
	
	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	無効時文字色取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	無効時文字色
 *
 *	<description>	:	コントロール無効時の文字色を取得する。
 */
GColor GCRadioButton::GetDisableCaptionColor()
{
	return m_gcDisableCaptionColor;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	無効時のボックス色設定
 *
 *	<parameter>		:	(i)GColor gcColor;	:ボックス色
 *
 *	<return>		:	なし
 *
 *	<description>	:	コントロール無効時のボックス色を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCRadioButton::SetDisableBoxColor( GColor gcColor )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_gcDisableBoxColor == gcColor ){
		return;
	}
#endif
	m_gcDisableBoxColor = gcColor;
	
	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	無効時ボックス色取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	無効時ボックス色
 *
 *	<description>	:	コントロール無効時のボックス色を取得する。
 */
GColor GCRadioButton::GetDisableBoxColor()
{
	return m_gcDisableBoxColor;
}
#endif//__GDELETE_PROP_ENABLE__

#ifndef __GDELETE_PROP_FOCUS__
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス時効果設定
 *
 *	<parameter>		:	(i)unsigned char ucFocusEffect;	:フォーカス時効果
 *
 *	<return>		:	なし
 *
 *	<description>	:	フォーカス時効果を設定する。
 *						ucFocusEffectは以下の値のいずれかを設定する。
 *							GFOCUS_EFFECT_CHG_COLOR:	デザイン変更
 *							GFOCUS_EFFECT_NON:			効果なし
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCRadioButton::SetFocusEffect( unsigned char ucFocusEffect )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_ucFocusEffect == ucFocusEffect ){
		return;
	}
#endif
	m_ucFocusEffect = ucFocusEffect;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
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
 *	<description>	:	フォーカス時効果の設定を取得する。
 */
unsigned char GCRadioButton::GetFocusEffect()
{
	return m_ucFocusEffect;
}
#endif//__GDELETE_PROP_FOCUS__

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GRadioButtonProperty*をキャス
 *											 トして渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGCRadioButtonオブジェクトの設定とし
 *						て取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGRadioButtonProperty*にキャストしている。
 *						引数にはGRadioButtonProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCRadioButton::ImportProperty( const GBaseWindowProperty *pImport )
{
	GRadioButtonProperty *pProperty;

#ifdef CHECK_PARAMETER
	if (pImport == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	/* 親クラスのImportPropertyを呼び出し、親クラスのメンバを設定 */
	if( GCControl::ImportProperty( pImport ) == FALSE )
		return FALSE;

	/* GRadioButtonPropertyにキャスト */
	pProperty = (GRadioButtonProperty*)pImport;

#ifndef __GDELETE_PROP_CAPTION__
	m_usStringID = pProperty->usStringID;	/* 文字列リソース 		*/
	m_usFontID = pProperty->usFontID;		/* フォントリソース 	*/
#endif//__GDELETE_PROP_CAPTION__
	m_usBorderID = pProperty->usBorderID;	/* 立体枠リソース		*/
	
#ifndef __GDELETE_PROP_CAPTION__
	memcpy( &m_gcCaption, &pProperty->gcCaption, sizeof(GCaption) );
											/* キャプション情報 	*/
#endif//__GDELETE_PROP_CAPTION__

	m_usBoxSize = pProperty->usBoxSize;		/* ボックスサイズ		*/
	m_usRadioGroup = pProperty->usRadioGroup;	
											/* ラジオグループ番号 	*/
	m_gcBoxColor = pProperty->gcBoxColor;	/* ボックス色			*/
#ifndef __GDELETE_PROP_FOCUS__
	m_gcFocusColor = pProperty->gcFocusColor;	
											/* フォーカス時背景色 	*/
#endif//__GDELETE_PROP_FOCUS__
#ifndef __GDELETE_PROP_ENABLE__
	m_gcDisableBoxColor = pProperty->gcDisableBoxColor;
											/* 無効時ボックス色		*/
	m_gcDisableCaptionColor = pProperty->gcDisableCaptionColor;
											/* 無効時文字色			*/
#endif//__GDELETE_PROP_ENABLE__
#ifndef __GDELETE_PROP_FOCUS__
	m_ucFocusEffect = pProperty->ucFocusEffect;
											/* フォーカス時効果		*/
#endif//__GDELETE_PROP_FOCUS__
#ifndef __GDELETE_PROP_SCROLL__
	m_gcsScroll.gcspProperty = pProperty->gcspProperty;
#endif//__GDELETE_PROP_SCROLL__

#ifndef __GDELETE_PROP_BLINK__
	GCBSetCaptionBlinkProperty( &m_gcbBlink,  &pProperty->gcbpProperty );
	if( GetBlinkEnableStatus() == TRUE ){
		if( GetParent() != NULL ){
			((GCPanel*)GetParent())->AddBlinkControl( this );
		}
	}
#endif//__GDELETE_PROP_BLINK__

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の排出(使用禁止)
 *
 *	<parameter>		:	(o)GBaseWindowProperty *pExport;
 *											:プロパティ構造体へのポインタ
 *											 GRadioButtonProperty*をキャスト
 *											 して渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCRadioButtonオブジェクトの設定をプロパティ構造体に
 *						排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGRadioButtonProperty*にキャストしている。
 *						引数にはGRadioButtonProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCRadioButton::ExportProperty( GBaseWindowProperty *pExport )
{	
	GRadioButtonProperty *pProperty;

#ifdef CHECK_PARAMETER
	if (pExport == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	/* 親クラスのExportPropertyを呼び出し、親クラスのメンバを取得 */
	GCControl::ExportProperty( pExport );

	/* GRadioButtonPropertyにキャスト */
	pProperty = (GRadioButtonProperty*)pExport;

#ifndef __GDELETE_PROP_CAPTION__
	pProperty->usStringID = m_usStringID;	/* 文字列リソース 		*/
	pProperty->usFontID = m_usFontID;		/* フォントリソース 	*/
#endif//__GDELETE_PROP_CAPTION__
	pProperty->usBorderID = m_usBorderID;	/* 立体枠リソース		*/
#ifndef __GDELETE_PROP_CAPTION__
	memcpy( &pProperty->gcCaption, &m_gcCaption, sizeof(GCaption) );
											/* キャプション情報 	*/
#endif//__GDELETE_PROP_CAPTION__
	pProperty->usBoxSize = m_usBoxSize;		/* ボックスサイズ		*/
	pProperty->usRadioGroup = m_usRadioGroup;
											/* ラジオグループ番号 	*/
	pProperty->gcBoxColor = m_gcBoxColor;	/* ボックス色			*/
#ifndef __GDELETE_PROP_FOCUS__
	pProperty->gcFocusColor = m_gcFocusColor;
											/* フォーカス時背景色 	*/
#endif//__GDELETE_PROP_FOCUS__
#ifndef __GDELETE_PROP_ENABLE__
	pProperty->gcDisableBoxColor = m_gcDisableBoxColor;
											/* 無効時ボックス色		*/
	pProperty->gcDisableCaptionColor = m_gcDisableCaptionColor;
											/* 無効時文字色			*/
#endif//__GDELETE_PROP_ENABLE__
#ifndef __GDELETE_PROP_FOCUS__
	pProperty->ucFocusEffect = m_ucFocusEffect;
											/* フォーカス時効果		*/
#endif//__GDELETE_PROP_FOCUS__
#ifndef __GDELETE_PROP_BLINK__
	GCBGetCaptionBlinkProperty( &m_gcbBlink, &pProperty->gcbpProperty );
#endif//__GDELETE_PROP_BLINK__
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域描画処理
 *
 *	<parameter>		:	(i)GCWDC *pDC:	;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCRadioButtonオブジェクトのクライアント領域の
 *						描画処理を行う。
 *						動作設定および状態が不正な設定の場合は、OFF状態
 *						の表示になる。
 *						なお、キャプション情報の位置およびマージンは
 *						固定値となる。(左寄せ、中央、マージンすべて0) 
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCRadioButton::DrawControl( GCWDC *pDC )
{
	GRect grClient;			/* クライアント矩形 		*/
	GRect grInside;			/* 立体枠を除いた矩形		*/
	GRect grBoxRect;		/* ボックス矩形				*/
	GRect grCaptionRect;	/* キャプション矩形			*/
	GBorder gbBoxBorder;	/* 立体枠					*/
	GCaption gcCaption;		/* キャプション情報			*/
	HGFONT hFont;			/* フォントハンドル			*/

#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	/* 描画ハンドル取出 */
	HGDRAW hDraw = pDC->GetHGDRAW();

	/* クライアント領域取得 */
	grClient = GetClientRect();

	/* フォント設定 */
#ifndef __GDELETE_PROP_CAPTION__
	hFont = GDSetSimpleFontResource( hDraw, m_usFontID );
#endif//__GDELETE_PROP_CAPTION__

#ifndef __GDELETE_PROP_FOCUS__
	if( GetFocusStatus() == TRUE 
				&& GetFocusEffect() == GFOCUS_EFFECT_CHG_COLOR ){
		GDSetPenColor( hDraw, NO_DRAW_COLOR );
		GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, m_gcFocusColor );
		GDDrawRect( hDraw, &grClient );
	}
#endif//__GDELETE_PROP_FOCUS__

	/* ボックスおよびキャプションの領域取得 */
	GetBoxRect( pDC, &grBoxRect, &grCaptionRect );

	/* 枠描画 */
/* 色空間 */
#ifndef	_DISABLE_GLAYER_
	gbBoxBorder = *GRCLoadBorder( GCWGetScreen()->GetID(), GCBaseWindow::m_usLayerID, m_usBorderID );
#else
	gbBoxBorder = *GRCLoadBorder( 1, 1, m_usBorderID );
#endif/*_DISABLE_GLAYER_*/
/* 色空間 */
	GDDrawOvalBorder( hDraw, &grBoxRect, &grInside, &gbBoxBorder, FALSE );

	/* 中身表示 */
	GDSetPenColor( hDraw, NO_DRAW_COLOR );
#ifndef __GDELETE_PROP_ENABLE__
	if( GetEnableStatus() == FALSE )
		GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, m_gcDisableBoxColor );
	else
#endif//__GDELETE_PROP_ENABLE__
		GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, m_gcBoxColor );
	GDDrawOval( hDraw, &grInside );


	/* GRADIO_STATE_ON状態か確認 */
	if( GetStatus() == GRADIO_STATE_ON || GetStatus() == GRADIO_STATE_ONSELECT ){ 
		DrawPoint( pDC, &grInside );	/* 中点描画 */
	}

#ifndef __GDELETE_PROP_CAPTION__
	/* キャプション文字列表示 */
#ifndef __GDELETE_PROP_BLINK__
	if( !( GetBlinkEnableStatus() == TRUE && GetBlinkType() == GCBLINK_CHANGE_VISIBLE_STRING && GetBlinkStatus() == GCBLINK_BLINK_ON ) ){
#endif//__GDELETE_PROP_BLINK__
		if( GetCaptionStatus() == TRUE && m_usStringID != 0 ){
			/* キャプション情報取得 */
			gcCaption = m_gcCaption;

			/* 横左寄せ・縦中央固定 */
	//		gcCaption.ucHPosition = GCAPTION_POS_LEFT;
	//		gcCaption.ucVPosition = GCAPTION_POS_CENTER;

			/* マージン0固定 */
	//		gcCaption.nLeftMargin = 0;
	//		gcCaption.nRightMargin = 0;
	//		gcCaption.nTopMargin = 0;
	//		gcCaption.nBottomMargin = 0;

#ifndef __GDELETE_PROP_ENABLE__
			/* 無効表示か確認 */
			if( GetEnableStatus() == FALSE )
				gcCaption.gcColor = m_gcDisableCaptionColor;
#endif//__GDELETE_PROP_ENABLE__

			/* キャプション文字列描画 */
			GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
#ifndef __GDELETE_PROP_SCROLL__
			if( GetCaptionScrollStatus() != GCSCROLL_STATUS_STOP && ( m_gcsScroll.ucAction == GCSCROLL_ACTION_SCROLL || m_gcsScroll.ucAction == GCSCROLL_ACTION_END) ){ 
				GDDrawCaptionScrollString( hDraw, &grCaptionRect, 
										&gcCaption,GRCLoadString( m_usStringID ), m_gcsScroll.gcspProperty.ucStartPosition, m_gcsScroll.lScrollPosition ); /* 描画 */
			}else{
#endif//__GDELETE_PROP_SCROLL__
				GDDrawCaptionStringResource( hDraw, &grCaptionRect, 
											&gcCaption, m_usStringID );
#ifndef __GDELETE_PROP_SCROLL__
			}
#endif//__GDELETE_PROP_SCROLL__
		}
#ifndef __GDELETE_PROP_BLINK__
	}
#endif//__GDELETE_PROP_BLINK__
	GFReleaseFont( hFont );	/* 解放 */
#endif//__GDELETE_PROP_CAPTION__

#ifndef __GDELETE_PROP_BLINK__
	if( GetBlinkEnableStatus() == TRUE && GetBlinkStatus() == GCBLINK_BLINK_ON ){
		if( GetBlinkType() == GCBLINK_CHANGE_STRING_COLOR ){
#ifndef __GDELETE_PROP_CAPTION__
			hFont = GDSetSimpleFontResource( hDraw, m_usFontID ); /* 登録 */
			GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
			gcCaption = m_gcCaption;
			gcCaption.gcColor = GCBGetCaptionBlinkColor( &m_gcbBlink );
#ifndef __GDELETE_PROP_SCROLL__
			if( GetCaptionScrollStatus() != GCSCROLL_STATUS_STOP && ( m_gcsScroll.ucAction == GCSCROLL_ACTION_SCROLL || m_gcsScroll.ucAction == GCSCROLL_ACTION_END) ){ 
				GDDrawCaptionScrollString( hDraw, &grCaptionRect, 
										&gcCaption,GRCLoadString( m_usStringID ), m_gcsScroll.gcspProperty.ucStartPosition, m_gcsScroll.lScrollPosition ); /* 描画 */
			}else{
#endif//__GDELETE_PROP_SCROLL__
				GDDrawCaptionStringResource( hDraw, &grCaptionRect, &gcCaption, m_usStringID );
#ifndef __GDELETE_PROP_SCROLL__
			}
#endif//__GDELETE_PROP_SCROLL__
			GDSetDrawingMode( hDraw, GRASTER_OPERATION_REPLACE );
			GFReleaseFont( hFont );								  /* 開放 */
#endif//__GDELETE_PROP_CAPTION__
		}else if( GetBlinkType() == GCBLINK_CHANGE_WHOLE_COLOR ){
			GDSetDrawingMode( hDraw, GRASTER_OPERATION_XOR );
			GDSetPenColor( hDraw, NO_DRAW_COLOR );				/* 外周線なし 		*/
			GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, GCBGetCaptionBlinkColor( &m_gcbBlink ) );	/* 塗潰しブラシ設定	*/
			GDDrawRect( hDraw, &grCaptionRect );
			GDSetDrawingMode( hDraw, GRASTER_OPERATION_REPLACE );
		}
	}
#endif//__GDELETE_PROP_BLINK__

}

#ifndef _DISABLE_POINTING_DEVICE_
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	CCRadioButtonオブジェクトのクライアント領域に対する
 *						左マウスボタンプレス処理を行う。
 *						直前状態がOFFの場合、GRADIO_STATE_OFFSELECT状態となる。
 *						既にGRADIO_STATE_ON状態なら変化しない。
 */
long GCRadioButton::OnLButtonPress(	unsigned long ulStatus, 
								GPoint gptPoint )
{
	if( GetStatus() == GRADIO_STATE_OFF )
		SetStatus( GRADIO_STATE_OFFSELECT );

	/* 標準の処理呼出 */
	GCControl::OnLButtonPress( ulStatus, gptPoint );
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域左マウスボタンリリース処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCRadioButtonオブジェクトのクライアント領域に対する
 *						左マウスボタンリリース処理を行う。
 *						直前の状態がGRADIO_STATE_OFFSELECTの場合、
 *						カーソル座標がクライアント範囲内なら
 *						GRADIO_STATE_ON状態となる。
 *						カーソル座標がクライアント範囲外なら
 *						GRADIO_STATE_OFF状態となる。
 *						既に、GRADIO_STATE_ON状態なら変化しない。
 */
void GCRadioButton::OnLButtonRelease(	unsigned long ulStatus, 
									GPoint gptPoint )
{
	GRect grClient;

	/* クライアント領域取得 */
	if( MessageProcedure( GM_GETTRANSFORMCLIENTRECT, (long)&grClient, 0 ) == FALSE ){
		grClient = GetClientRect();
	}

	if( GRPointInRect( &gptPoint, &grClient ) == FALSE ){
		/* リリース位置がクライアント領域外 */
		if( GetStatus() == GRADIO_STATE_OFFSELECT )
			SetStatus( GRADIO_STATE_OFF );
	}else{		
		/* リリース位置がクライアント領域内 */
		if( GetStatus() == GRADIO_STATE_OFFSELECT )
			SetStatus( GRADIO_STATE_ON );
	}

	/* 標準の処理呼出 */
	GCControl::OnLButtonRelease( ulStatus, gptPoint );
}
#endif /*_DISABLE_POINTING_DEVICE_*/

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	オブジェクトの状態設定
 *
 *	<parameter>		:	(i)unsigned char ucStatus;	:オブジェクトの状態設定
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCRadioButtonオブジェクトの状態を設定する。
 *						ucStatusは以下の値のいずれかを設定する。
 *						GRADIO_STATE_OFF:		OFF状態
 *						GRADIO_STATE_ON:		ON状態
 *						GRADIO_STATE_OFFSELECT:	OFF選択状態
 *						GRADIO_STATE_ONを設定した場合は、同じ画面内の他の
 *						ラジオボタンコントロールで同じグループ番号を設定し
 *						てあるコントロールをOFFにする。
 *						設定後、コントロールの領域を再描画領域として登
 *						録する。
 *						範囲外の設定が行われた場合、強制変更は行わない。
 */
void GCRadioButton::SetStatus( unsigned char ucStatus )
{
	GCPanel *pParent;
	GCBaseWindowList *pChildList;
	GCBaseWindow *pChild;
	GCRadioButton *pRadio;

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_ucStatus == ucStatus ){
		return;
	}
#endif
	m_ucStatus = ucStatus;
	if( m_ucStatus == GRADIO_STATE_ON ){
		/*
		 * GRADIO_STATE_ONに設定した場合は同じラジオグループのほかの	
		 * ラジオボタンをGRADIO_STATE_OFF状態にする。					
		 */
		pParent = (GCPanel*)GetParent();
		if( pParent == NULL ){
			return;
		}
		pChildList = pParent->GetChildList();

		/* リストの検索位置を初期化 */
		if( pChildList->FindFirstItem() == TRUE ){
			/* リストの検索処理 */
			while( pChildList->FindNextItem( &pChild ) == TRUE ){
				/* ラジオボタンか確認 */
				if( pChild->GetType() != GRADIOBUTTON ) continue;
				
				/* 自分自身か確認 */
				if( GetID() == pChild->GetID() ) continue;
				
				/* ラジオグループが同じか確認 */
				pRadio = (GCRadioButton*)pChild;
				if( GetRadioGroup() != pRadio->GetRadioGroup() ) continue;
				
				/* GRADIO_STATE_OFFに設定 */
				pRadio->SetStatus( GRADIO_STATE_OFF );
			}
		}
	}
	
	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	オブジェクトの状態取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	GRADIO_STATE_OFF:	OFF状態
 *						GRADIO_STATE_ON:	ON状態
 *						GRADIO_STATE_OFFSELECT:	OFF選択状態
 *						上記以外:	不定状態
 *
 *	<description>	:	GCRadioButtonオブジェクトの状態を取得する。
 */
unsigned char GCRadioButton::GetStatus()
{
	return m_ucStatus;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボックス領域およびキャプション領域の矩形取得
 *
 *	<parameter>		:	(i)GCWDC *pDC;			:描画コンテキスト
 *						(o)GRect *pBoxRect;	:ボックス矩形格納変数へのポインタ
 *						(o)GRect *pCaptionRect;:キャプション矩形格納変数
 *															へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	ラジオボタンコントロール内のボックス矩形および
 *						キャプション矩形を取得する。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pBoxRectがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pCaptionRectがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCRadioButton::GetBoxRect( GCWDC *pDC, GRect *pBoxRect, 
												GRect *pCaptionRect )
{
	unsigned short usBoxSize;	/* ボックスのサイズ	*/
	short nWidth;				/* 幅 				*/
	short nHeight;				/* 高さ				*/
	GRect grClient;				/* クライアント領域	*/
	GRect grBoxRect;			/* ボックス矩形		*/

	unsigned char ucDirection;/*	文字の読み方向 左 to 右*/
	HGDRAW hDraw;
	hDraw = pDC->GetHGDRAW();

#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pBoxRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pCaptionRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
	/* クライアント領域取得 */
	GetClientRect( &grClient );

	/* 各種設定取得 */
	nWidth = GetWidth();	
	nHeight = GetHeight();
	usBoxSize = GetBoxSize();

	usBoxSize = min( nWidth, usBoxSize );
	usBoxSize = min( nHeight, usBoxSize );

	/* ボックスの矩形取得 */
	grBoxRect.nYmin = (short)(grClient.nYmin + (nHeight - usBoxSize) / 2);
	grBoxRect.nYmax = (short)(grBoxRect.nYmin + usBoxSize - 1);

	ucDirection = hDraw->hFont->pgfaAttribute->ucDirection;
	
	if(	ucDirection == GFONTATTR_RDIRECTION_L_TO_R ){	
		grBoxRect.nXmin = (short)(grClient.nXmin + usBoxSize / 10);
		grBoxRect.nXmax = (short)(grBoxRect.nXmin + usBoxSize - 1);
	}else{
		grBoxRect.nXmax = (short)(grClient.nXmax - usBoxSize / 10);
		grBoxRect.nXmin = (short)(grBoxRect.nXmax - usBoxSize + 1);
	}

	/* ボックスの矩形を引数変数へコピー */
	if( pBoxRect ){
		*pBoxRect = grBoxRect;
	}

	/* キャプションの矩形を引数変数へコピー */
	if( pCaptionRect ){
		*pCaptionRect = grClient;
		if( ucDirection == GFONTATTR_RDIRECTION_L_TO_R ){
			pCaptionRect->nXmin = (short)(grBoxRect.nXmax + 
								( grBoxRect.nXmax - grBoxRect.nXmin ) / 10);
		}else{
			pCaptionRect->nXmax = (short)(grBoxRect.nXmin - 
								( grBoxRect.nXmax - grBoxRect.nXmin ) / 10);
		}
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボックス内の中点描画
 *
 *	<parameter>		:	(i)GCWDC *pDC;			:描画コンテキスト
 *						(i)GRect *pPointRect;	:中点矩形へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	ラジオボタンのボックス内に中点を描画する。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pPointRectがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCRadioButton::DrawPoint(GCWDC *pDC, GRect *pPointRect )
{
	HGDRAW hDraw;
	GRect grOval;
	long lOutSideWid = pPointRect->nXmax - pPointRect->nXmin;
	long lOutSideHei = pPointRect->nYmax - pPointRect->nYmin;

#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pPointRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	/* 描画ハンドル取得 */
	hDraw = pDC->GetHGDRAW();

	/* 中点の外接矩形算出 */
	grOval.nXmin = (short)( pPointRect->nXmin + lOutSideWid / 4 );
	grOval.nXmax = (short)( pPointRect->nXmax - lOutSideWid / 4 );
	grOval.nYmin = (short)( pPointRect->nYmin + lOutSideHei / 4 );
	grOval.nYmax = (short)( pPointRect->nYmax - lOutSideHei / 4 );

	/* 中点描画 */
#ifndef __GDELETE_PROP_CAPTION__
	GDSetPenColor( hDraw, GetCaption()->gcColor );
	GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, GetCaption()->gcColor );
#else//__GDELETE_PROP_CAPTION__
	GDSetPenColor( hDraw, 0 );
	GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, 0 );
#endif//__GDELETE_PROP_CAPTION__
	GDDrawOval( hDraw, &grOval );
}

#ifndef __GDELETE_PROP_FOCUS__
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
void GCRadioButton::SetFocusStatus( short fStatus )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( GetFocusStatus() == fStatus ){
		return;
	}
#endif
	SetStyleStatus( GW_STYLE_FOCUS, fStatus );

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );

}
#endif//__GDELETE_PROP_FOCUS__

#ifndef __GDELETE_PROP_CAPTION__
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
short GCRadioButton::IsCaptionOutOfBounds()
{
	short nRet = FALSE;
	HGFONT hFont;		/* フォントハンドル			*/
	GCWDC *pDC;
	HGDRAW hDraw;
	GPoint gptSize;
	GRect grCheckBoxRect;	/* ボックス矩形				*/
	GRect grCaptionRect;	/* キャプション矩形			*/

	pDC = GCWGetScreen()->GetWDC();

	hDraw = pDC->GetHGDRAW();
	hFont = GDSetSimpleFontResource( hDraw, m_usFontID ); /* 登録 */

	/* ボックスおよびキャプションの領域取得 */
	GetBoxRect( pDC, &grCheckBoxRect, &grCaptionRect );

	gptSize = GDGetStringSize( hDraw, GRCLoadString( m_usStringID )  );
	if( grCaptionRect.nXmax - grCaptionRect.nXmin + 1 - (m_gcCaption.nLeftMargin + m_gcCaption.nRightMargin)  < gptSize.nX ){
		nRet = TRUE;
	}
	if( grCaptionRect.nYmax - grCaptionRect.nYmin + 1 - (m_gcCaption.nTopMargin + m_gcCaption.nBottomMargin) < gptSize.nY ){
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
short GCRadioButton::IsCaptionScrollFinish()
{
	short nRet = FALSE;
	HGFONT hFont;		/* フォントハンドル			*/
	GCWDC *pDC;
	HGDRAW hDraw;
	short nStringWidth,nAreaWidth;
	GRect grCheckBoxRect;	/* ボックス矩形				*/
	GRect grCaptionRect;	/* キャプション矩形			*/

	if( m_gcsScroll.ucAction == GCSCROLL_ACTION_STOP ){
		return TRUE;
	}

	pDC = GCWGetScreen()->GetWDC();

	hDraw = pDC->GetHGDRAW();
	hFont = GDSetSimpleFontResource( hDraw, m_usFontID ); /* 登録 */

	/* ボックスおよびキャプションの領域取得 */
	GetBoxRect( pDC, &grCheckBoxRect, &grCaptionRect );

	nStringWidth = GDGetStringWidth( hDraw, GRCLoadString( m_usStringID )  );
	nAreaWidth = (short)((grCaptionRect.nXmax - grCaptionRect.nXmin + 1) - ( m_gcCaption.nLeftMargin + m_gcCaption.nRightMargin ));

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
#endif//__GDELETE_PROP_CAPTION__
