#include "gcbutton.hpp"
#include "gcpanel.hpp"
#include "gcscreen.hpp"
#include "gprivate.h"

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
 *						オブジェクトの種類の設定およびボタンコントロー
 *						ルの各メンバ変数の初期化を行う。
 */
GCButton::GCButton()
{
	int i;

	m_usType 		= GBUTTON;
	m_ucAction		= GBTN_ACT_NOACTION;
	m_ucDisplay		= GBTN_DISP_RECT;
#ifndef __GDELETE_PROP_BORDER__
	m_usBorderID	= 0;
#endif//__GDELETE_PROP_BORDER__
#ifndef __GDELETE_PROP_CAPTION__
	m_usFontID		= 0;
	m_usStringID	= 0;
#endif//__GDELETE_PROP_CAPTION__
#ifndef __GDELETE_PROP_FOCUS__
	m_ucFocusEffect	= GFOCUS_EFFECT_CHG_COLOR;
#endif//__GDELETE_PROP_FOCUS__

#ifndef __GDELETE_PROP_CAPTION__
	GDMZeroClear( &m_gcCaption, sizeof(GCaption));
#endif//__GDELETE_PROP_CAPTION__

	GDMZeroClear( &m_gdOffDesign, sizeof(GDesign) );
	GDMZeroClear( &m_gdOnDesign, sizeof(GDesign) );
#ifndef __GDELETE_PROP_FOCUS__
	GDMZeroClear( &m_gdFocusDesign, sizeof(GDesign) );
#endif//__GDELETE_PROP_FOCUS__
#ifndef __GDELETE_PROP_ENABLE__
	GDMZeroClear( &m_gdDisableDesign, sizeof(GDesign) );
#endif//__GDELETE_PROP_ENABLE__

	m_ucStatus		= GBTN_STATE_OFF;

	m_ucOmitMode	= GBTN_MODE_NOMAL;

	m_ucPressIntervalEnable = FALSE;
	m_ulPressIntervalTime = 0;
	for( i = 0; i < GBTN_MAX_PICTUREDATA; i++ ){
		m_pPictureData[i] = NULL;
	}

	m_usNoResponseUp = 0;
	m_usNoResponseDown = 0;
	m_usNoResponseLeft = 0;
	m_usNoResponseRight = 0;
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
GCButton::~GCButton()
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
 *						ボタンコントロールではGM_SETSTATEに対応する。
 *						
 *						汎用イベントの振分処理は、
 *						GCDefMsg( message, method )
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassMP( GCButton )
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
 *						GCButtonでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GCDefCBMsg( message, id, method )
 *							GClassName:クラス名	
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassCBMP( GCButton )
GCEndClassCBMP();

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボタン動作設定
 *
 *	<parameter>		:	(i)unsigned char ucAction;	:ボタン動作
 *
 *	<return>		:	なし
 *
 *	<description>	:	ボタンの動作を設定する。
 *						ucActionは以下の値のいずれかを設定する。
 *							GBTN_ACT_NOACTION:	動作なし
 *							GBTN_ACT_MOMENTARY:	モーメンタリ動作
 *							GBTN_ACT_ALTERNATE:	オルタネート動作
 *						範囲外の値を設定した場合は、設定値の強制変更は
 *						しない。
 */
void GCButton::SetAction( unsigned char ucAction )
{
	m_ucAction = ucAction;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボタン動作取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	GBTN_ACT_NOACTION:	動作なし
 *						GBTN_ACT_MOMENTARY:	モーメンタリ動作
 *						GBTN_ACT_ALTERNATE:	オルタネート動作
 *						上記以外: 不正な動作設定
 *
 *	<description>	:	ボタンの動作設定を取得する。
 *						範囲外の設定が行われていた場合は、その設定値を
 *						返す。
 */
unsigned char GCButton::GetAction()
{
	return m_ucAction;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボタン表示設定
 *
 *	<parameter>		:	(i)unsigned char ucDisplay;	:ボタン表示
 *
 *	<return>		:	なし
 *
 *	<description>	:	ボタンの表示を設定する。
 *						ucDisplayは以下の値のいずれかを設定する。
 *							GBTN_DISP_RECT:		矩形表示
 *							GBTN_DISP_OVAL:		丸形表示
 *							GBTN_DISP_IMAGE:	画像表示
 *						範囲外の値を設定した場合は、設定値の強制変更はしない。
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCButton::SetDisplay( unsigned char ucDisplay )
{
	short nBackDrawing = GW_REFRESH_BGERASE;

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_ucDisplay == ucDisplay ){
		return;
	}
#endif

	/* 表示設定 */
	m_ucDisplay = ucDisplay;

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GetVisibleStatus() == FALSE ){
		return;
	}
	
	if( ucDisplay == GBTN_DISP_OVAL ){
		/* 表示状態が円形に変化した場合は背面描画を必ず行う */
		nBackDrawing = GW_REFRESH_BGERASE;
	}else{
		/* 表示状態が円形以外に変化した場合は背面描画を確認する */
		nBackDrawing 
			= ConfirmBackDrawing();
	}
	
	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, nBackDrawing );
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボタン表示取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	GBTN_DISP_RECT:		矩形表示
 *						GBTN_DISP_OVAL:		丸形表示
 *						GBTN_DISP_IMAGE:	画像表示
 *						上記以外: 不正な表示設定
 *
 *	<description>	:	ボタンの表示設定を取得する。
 *						範囲外の設定が行われていた場合は、その設定値を返す。
 */
unsigned char GCButton::GetDisplay()
{
	return m_ucDisplay;
}

#ifndef __GDELETE_PROP_BORDER__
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
void GCButton::SetBorderID( unsigned short usID )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_usBorderID == usID ){
		return;
	}
#endif

	m_usBorderID = usID;

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GetVisibleStatus() == FALSE ){
		return;
	}
	
	AddRefreshRect( NULL, ConfirmBackDrawing() );
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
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
unsigned short GCButton::GetBorderID()
{
	return m_usBorderID;
}
#endif//__GDELETE_PROP_BORDER__

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ON状態デザイン設定
 *
 *	<parameter>		:	(i)GDesign* pDesign;	:デザインへのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	ON状態時のデザインを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pDesignがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCButton::SetOnDesign( GDesign* pDesign )
{
#ifdef CHECK_PARAMETER
	if (pDesign == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	// 2004.08.04 mod by ILC GEN2ALL-37 >>
	// 引数のアドレスが内部変数のアドレスと一致するか確認
	if( &m_gdOnDesign != pDesign ){
	// 2004.08.04 mod by ILC GEN2ALL-37 <<
	if( ( m_gdOnDesign.gbBrush.nFillPattern == pDesign->gbBrush.nFillPattern) &&
		( m_gdOnDesign.gbBrush.gcForeColor == pDesign->gbBrush.gcForeColor) &&
		( m_gdOnDesign.gbBrush.gcBackColor == pDesign->gbBrush.gcBackColor) &&
		( m_gdOnDesign.usImageID == pDesign->usImageID) ){
		return;
	}
	// 2004.08.04 mod by ILC GEN2ALL-37 >>
	}
	// 2004.08.04 mod by ILC GEN2ALL-37 <<
#endif

	m_gdOnDesign = *pDesign;

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GetVisibleStatus() == FALSE ){
		return;
	}
	
	/* 現在の表示状態がON状態でない場合、再描画要求を出さずに終了 */
	if( &m_gdOnDesign != CheckStyle() ){
		return;
	}

	AddRefreshRect( NULL, ConfirmBackDrawing() );
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ON状態デザイン取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	デザインへのポインタ
 *
 *	<description>	:	ON状態時のデザインを取得する。
 */
GDesign* GCButton::GetOnDesign()
{
	return &m_gdOnDesign;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	OFF状態デザイン設定
 *
 *	<parameter>		:	(i)GDesign* pDesign;	:デザインへのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	OFF状態時のデザインを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pDesignがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCButton::SetOffDesign( GDesign* pDesign )
{
#ifdef CHECK_PARAMETER
	if (pDesign == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	// 2004.08.04 mod by ILC GEN2ALL-37 >>
	// 引数のアドレスが内部変数のアドレスと一致するか確認
	if( &m_gdOffDesign != pDesign ){
	// 2004.08.04 mod by ILC GEN2ALL-37 <<
	if( ( m_gdOffDesign.gbBrush.nFillPattern == pDesign->gbBrush.nFillPattern) &&
		( m_gdOffDesign.gbBrush.gcForeColor == pDesign->gbBrush.gcForeColor) &&
		( m_gdOffDesign.gbBrush.gcBackColor == pDesign->gbBrush.gcBackColor) &&
		( m_gdOffDesign.usImageID == pDesign->usImageID) ){
		return;
	}
	// 2004.08.04 mod by ILC GEN2ALL-37 >>
	}
	// 2004.08.04 mod by ILC GEN2ALL-37 <<
#endif

	m_gdOffDesign = *pDesign;

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GetVisibleStatus() == FALSE ){
		return;
	}
	
	/* 現在の表示状態がON状態でない場合、再描画要求を出さずに終了 */
	if( &m_gdOffDesign != CheckStyle() ){
		return;
	}

	AddRefreshRect( NULL, ConfirmBackDrawing() );
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	OFF状態デザイン取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	デザインへのポインタ
 *
 *	<description>	:	OFF状態時のデザインを取得する。
 */
GDesign* GCButton::GetOffDesign()
{
	return &m_gdOffDesign;
}

#ifndef __GDELETE_PROP_FOCUS__
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	FOCUS状態デザイン設定
 *
 *	<parameter>		:	(i)GDesign* pDesign;	:デザインへのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	FOCUS状態時のデザインを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pDesigneがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCButton::SetFocusDesign( GDesign* pDesign )
{
#ifndef __GDELETE_PROP_FOCUS__
#ifdef CHECK_PARAMETER
	if (pDesign == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	// 2004.08.04 mod by ILC GEN2ALL-37 >>
	// 引数のアドレスが内部変数のアドレスと一致するか確認
	if( &m_gdFocusDesign != pDesign ){
	// 2004.08.04 mod by ILC GEN2ALL-37 <<
	if( ( m_gdFocusDesign.gbBrush.nFillPattern == pDesign->gbBrush.nFillPattern) &&
		( m_gdFocusDesign.gbBrush.gcForeColor == pDesign->gbBrush.gcForeColor) &&
		( m_gdFocusDesign.gbBrush.gcBackColor == pDesign->gbBrush.gcBackColor) &&
		( m_gdFocusDesign.usImageID == pDesign->usImageID) ){
		return;
	}
	// 2004.08.04 mod by ILC GEN2ALL-37 >>
	}
	// 2004.08.04 mod by ILC GEN2ALL-37 <<
#endif

	m_gdFocusDesign = *pDesign;

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GetVisibleStatus() == FALSE ){
		return;
	}
	
	/* 現在の表示状態がON状態でない場合、再描画要求を出さずに終了 */
	if( &m_gdFocusDesign != CheckStyle() ){
		return;
	}

	AddRefreshRect( NULL, ConfirmBackDrawing() );
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
#endif//__GDELETE_PROP_FOCUS__
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	FOCUS状態デザイン取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	デザインへのポインタ
 *
 *	<description>	:	FOCUS状態時のデザインを取得する。
 */
GDesign* GCButton::GetFocusDesign()
{
	return &m_gdFocusDesign;
}
#endif//__GDELETE_PROP_FOCUS__

#ifndef __GDELETE_PROP_ENABLE__
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	Disable状態デザイン設定
 *
 *	<parameter>		:	(i)GDesign* pDesign;	:デザインへのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	Disable状態時のデザインを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pDesigneがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCButton::SetDisableDesign( GDesign* pDesign )
{
#ifdef CHECK_PARAMETER
	if (pDesign == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	// 2004.08.04 mod by ILC GEN2ALL-37 >>
	// 引数のアドレスが内部変数のアドレスと一致するか確認
	if( &m_gdDisableDesign != pDesign ){
	// 2004.08.04 mod by ILC GEN2ALL-37 <<
	if( ( m_gdDisableDesign.gbBrush.nFillPattern == pDesign->gbBrush.nFillPattern) &&
		( m_gdDisableDesign.gbBrush.gcForeColor == pDesign->gbBrush.gcForeColor) &&
		( m_gdDisableDesign.gbBrush.gcBackColor == pDesign->gbBrush.gcBackColor) &&
		( m_gdDisableDesign.usImageID == pDesign->usImageID) ){
		return;
	}
	// 2004.08.04 mod by ILC GEN2ALL-37 >>
	}
	// 2004.08.04 mod by ILC GEN2ALL-37 <<
#endif

	m_gdDisableDesign = *pDesign;

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GetVisibleStatus() == FALSE ){
		return;
	}
	
	/* 現在の表示状態がON状態でない場合、再描画要求を出さずに終了 */
	if( &m_gdDisableDesign != CheckStyle() ){
		return;
	}

	AddRefreshRect( NULL, ConfirmBackDrawing() );
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	Disable状態デザイン取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	デザインへのポインタ
 *
 *	<description>	:	Disable状態時のデザインを取得する。
 */
GDesign* GCButton::GetDisableDesign()
{
	return &m_gdDisableDesign;
}
#endif//__GDELETE_PROP_ENABLE__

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
void GCButton::SetFontID( unsigned short usID )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_usFontID == usID ){
		return;
	}
#endif

	m_usFontID = usID;

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GetVisibleStatus() == FALSE ){
		return;
	}
	
	AddRefreshRect( NULL, ConfirmBackDrawing() );
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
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
unsigned short GCButton::GetFontID()
{
	return m_usFontID;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプション文字列リソースID設定
 *
 *	<parameter>		:	(i)unsigned short usID;	
 *										:キャプション文字列リソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	キャプション文字列のリソースIDを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCButton::SetStringID( unsigned short usID )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_usStringID == usID ){
		return;
	}
#endif

	m_usStringID = usID;

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GetVisibleStatus() == FALSE ){
		return;
	}
	
	AddRefreshRect( NULL, ConfirmBackDrawing() );
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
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
 *	<description>	:	キャプション文字列のリソースIDを取得する
 */
unsigned short GCButton::GetStringID()
{
	return m_usStringID;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプション情報設定
 *
 *	<parameter>		:	(i)GCaption *pCaption;	
 *										:キャプション情報へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	キャプション情報にpCaptionを設定する
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pCaptionがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCButton::SetCaption( GCaption *pCaption  )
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

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GetVisibleStatus() == FALSE ){
		return;
	}
	
	AddRefreshRect( NULL, ConfirmBackDrawing() );
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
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
 */
GCaption *GCButton::GetCaption()
{
	return &m_gcCaption;
}
#endif//__GDELETE_PROP_CAPTION__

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
void GCButton::SetFocusEffect( unsigned char ucFocusEffect )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_ucFocusEffect == ucFocusEffect ){
		return;
	}
#endif

	m_ucFocusEffect = ucFocusEffect;

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GetVisibleStatus() == FALSE ){
		return;
	}
	
	AddRefreshRect( NULL, ConfirmBackDrawing() );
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
unsigned char GCButton::GetFocusEffect()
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
 *											 GButtonProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGCButtonオブジェクトの設定とし
 *						て取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGButtonProperty*にキャストしている。
 *						引数にはGButtonProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCButton::ImportProperty( const GBaseWindowProperty *pImport )
{
	GButtonProperty *pProperty;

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

	/* GButtonPropertyにキャスト */
	pProperty = (GButtonProperty*)pImport;

#ifndef __GDELETE_PROP_CAPTION__
	m_usStringID = pProperty->usStringID;	/* 文字列リソース 		*/
	m_usFontID = pProperty->usFontID;		/* フォントリソース 	*/
#endif//__GDELETE_PROP_CAPTION__
#ifndef __GDELETE_PROP_BORDER__
	m_usBorderID = pProperty->usBorderID;	/* 立体枠リソース		*/
#endif//__GDELETE_PROP_BORDER__

	/* 各種デザイン */
	memcpy( &m_gdOnDesign, &pProperty->gdOnDesign, sizeof(GDesign));
	memcpy( &m_gdOffDesign, &pProperty->gdOffDesign, sizeof(GDesign));
#ifndef __GDELETE_PROP_FOCUS__
	memcpy( &m_gdFocusDesign, &pProperty->gdFocusDesign, 
													sizeof(GDesign));
#endif//__GDELETE_PROP_FOCUS__
#ifndef __GDELETE_PROP_ENABLE__
	memcpy( &m_gdDisableDesign, &pProperty->gdDisableDesign,
													sizeof(GDesign));
#endif//__GDELETE_PROP_ENABLE__

	m_ucAction = pProperty->ucAction;		/* 動作					*/
	m_ucDisplay = pProperty->ucDisplay;		/* 表示					*/
#ifndef __GDELETE_PROP_CAPTION__
	memcpy( &m_gcCaption, &pProperty->gcCaption, sizeof(GCaption) );
											/* キャプション情報 	*/
#endif//__GDELETE_PROP_CAPTION__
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
 *											 GButtonProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCButtonオブジェクトの設定をプロパティ構造体に
 *						排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGButtonProperty*にキャストしている。
 *						引数にはGButtonProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCButton::ExportProperty( GBaseWindowProperty *pExport )
{	
	GButtonProperty *pProperty;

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

	/* GButtonPropertyにキャスト */
	pProperty = (GButtonProperty*)pExport;

#ifndef __GDELETE_PROP_CAPTION__
	pProperty->usStringID = m_usStringID;	/* 文字列リソース 		*/
	pProperty->usFontID = m_usFontID;		/* フォントリソース 	*/
#endif//__GDELETE_PROP_CAPTION__
#ifndef __GDELETE_PROP_BORDER__
	pProperty->usBorderID = m_usBorderID;	/* 立体枠リソース		*/
#endif//__GDELETE_PROP_BORDER__

	/* 各種デザイン */
	memcpy( &pProperty->gdOnDesign, &m_gdOnDesign, sizeof(GDesign) );
	memcpy( &pProperty->gdOffDesign, &m_gdOffDesign, sizeof(GDesign) );
#ifndef __GDELETE_PROP_FOCUS__
	memcpy( &pProperty->gdFocusDesign, &m_gdFocusDesign, 
													sizeof(GDesign) );
#endif//__GDELETE_PROP_FOCUS__
#ifndef __GDELETE_PROP_ENABLE__
	memcpy( &pProperty->gdDisableDesign, &m_gdDisableDesign, 
													sizeof(GDesign) );
#endif//__GDELETE_PROP_ENABLE__
	pProperty->ucAction = m_ucAction;		/* 動作					*/
	pProperty->ucDisplay = m_ucDisplay;		/* 表示					*/
#ifndef __GDELETE_PROP_CAPTION__
	memcpy( &pProperty->gcCaption, &m_gcCaption, sizeof(GCaption) );
											/* キャプション情報 	*/
#endif//__GDELETE_PROP_CAPTION__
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
 *	<description>	:	GCButtonオブジェクトのクライアント領域の描画処理を
 *						行う。
 *						動作設定および状態が不正な設定の場合は非表示となる。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCButton::DrawControl( GCWDC *pDC )
{
	GCaption gcCaption;
	GRect grClient;		/* クライアント矩形 		*/
	GRect grInside;		/* 立体枠を除いた矩形		*/
	short fBorder;		/* 立体枠の状態				*/
	GDesign *pStyle;	/* 表示デザインへのポインタ	*/
	HGFONT hFont;		/* フォントハンドル			*/
/* イメージの場合でイメージのサイズがコントロール以上の場合は描画しない 2004/8/31 >> */
	short fDrawBG;
	GImage *pResImage;
/* イメージの場合でイメージのサイズがコントロール以上の場合は描画しない 2004/8/31 << */
	GImage *pPictureData;
#if		GD_USE_IMAGE_FITTING
	short	fOldFit;
	GRect	grOldFitRect;
	GRect	grPhyInside;
#endif/*GD_USE_IMAGE_FITTING*/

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

	/* 表示状態確認 */
	fBorder = CheckBorder();	/* 立体枠 	*/
	pStyle = CheckStyle();		/* 表示		*/
	pPictureData = CheckStylePicture();

#ifndef __GDELETE_PROP_BORDER__
	/* 立体枠の描画 */
	switch( m_ucDisplay ){
		case GBTN_DISP_OVAL:	/* 丸形の場合 */
/* 色空間 */
#ifndef	_DISABLE_GLAYER_
			GDDrawOvalBorderResource( hDraw, &grClient, 
								&grInside, GCWGetScreen()->GetID(), GCBaseWindow::m_usLayerID, m_usBorderID, fBorder );
#else
			GDDrawOvalBorderResource( hDraw, &grClient, 
								&grInside,  1, 1, m_usBorderID, fBorder );
#endif
/* 色空間 */
			break;
		case GBTN_DISP_RECT:	/* 矩形の場合 */
		case GBTN_DISP_IMAGE:	/* イメージの場合 */
/* 色空間 */
#ifndef	_DISABLE_GLAYER_
			GDDrawRectBorderResource( hDraw, &grClient, 
									&grInside, GCWGetScreen()->GetID(), GCBaseWindow::m_usLayerID, m_usBorderID, fBorder );
#else
			GDDrawRectBorderResource( hDraw, &grClient, 
									&grInside, 1, 1, m_usBorderID, fBorder );
#endif
/* 色空間 */
			break;
		default:
			grInside = grClient;
			break;
	}
#else//__GDELETE_PROP_BORDER__
	grInside = grClient;
#endif//__GDELETE_PROP_BORDER__

	/* 背景デザインがNO_DRAWならば背景描画しない	*/
	if( pStyle->gbBrush.nFillPattern != NO_DRAW ){

		fDrawBG = 1;
		if( m_ucDisplay == GBTN_DISP_IMAGE ){

			pResImage = pPictureData;
			if( pResImage == NULL ){
				pResImage = GRCLoadImage(pStyle->usImageID);
			}

			if( pResImage ){

#if		(GD_USE_IMAGE_TRANS == 0)
				/* ピクチャデータのイメージサイズとコントロールサイズを	*/
				/* 比較し、イメージサイズの方が大きい場合には、イメージ	*/
				/* でコントロール背景が隠れてしまうので、背景色での描画	*/
				/* は必要なしと判断する									*/
				short nWidth;
				short nHeight;
				nWidth = (short)(grInside.nXmax - grInside.nXmin + 1);
				nHeight = (short)(grInside.nYmax - grInside.nYmin + 1);

				if( (pResImage->pImage->nWidth >= nWidth) &&
					(pResImage->pImage->nHeight >= nHeight) ){
					/* イメージサイズが大きいため背景描画なし */
					fDrawBG = 0;
				}
#endif/*(GD_USE_IMAGE_TRANS == 0)*/
			}
		}
		if( fDrawBG ){
			/* 中身描画 */
			GDSetPenColor( hDraw, NO_DRAW_COLOR );				/* 外周線なし 		*/
			GDSetBrush( hDraw, &pStyle->gbBrush );	/* 塗潰しブラシ設定	*/
			switch( m_ucDisplay ){
				case GBTN_DISP_OVAL:	/* 丸形の場合 */
					GDDrawOval( hDraw, &grInside );
					break;
				case GBTN_DISP_RECT:	/* 矩形の場合 */
				case GBTN_DISP_IMAGE:	/* イメージの場合 */
					GDDrawRect( hDraw, &grInside );
					break;
				default:
					break;
			}
		}
	}

	/* 画像表示 */
	if( m_ucDisplay == GBTN_DISP_IMAGE ){
#if		GD_USE_IMAGE_FITTING
		/* フィッティング属性を設定する		*/
		fOldFit = GDSetFitImage(hDraw, (short)((GetStyle() & GW_STYLE_FIT_IMAGE)? TRUE: FALSE));
		grPhyInside = grInside;
		GRMapToScreenRect(hDraw, &grPhyInside);
		grOldFitRect = GDSetFitRect(hDraw, &grPhyInside);
#endif/*GD_USE_IMAGE_FITTING*/
		/* イメージ描画実行					*/
		if( pPictureData != NULL ){
			GDDrawImage( hDraw, pPictureData, 
						grInside.nXmin, grInside.nYmin, 
						(short)(grInside.nXmax - grInside.nXmin + 1), 
						(short)(grInside.nYmax - grInside.nYmin + 1),
						0);
		}else{
			GDDrawImageResource( hDraw, pStyle->usImageID, 
									grInside.nXmin, grInside.nYmin, 
									(short)(grInside.nXmax - grInside.nXmin + 1), 
									(short)(grInside.nYmax - grInside.nYmin + 1));
		}
#if		GD_USE_IMAGE_FITTING
		/* フィッティング属性を旧値に復帰する	*/
		(void)GDSetFitImage(hDraw, fOldFit);
		(void)GDSetFitRect(hDraw, &grOldFitRect);
#endif/*GD_USE_IMAGE_FITTING*/
	}

#ifndef __GDELETE_PROP_CAPTION__
	/* キャプション文字列表示 */
	if( m_ucDisplay == GBTN_DISP_OVAL 	|| m_ucDisplay == GBTN_DISP_RECT 
										|| m_ucDisplay == GBTN_DISP_IMAGE ){
#ifndef __GDELETE_PROP_BLINK__
		if( !( GetBlinkEnableStatus() == TRUE && GetBlinkType() == GCBLINK_CHANGE_VISIBLE_STRING && GetBlinkStatus() == GCBLINK_BLINK_ON ) ){
#endif//__GDELETE_PROP_BLINK__
			if( GetCaptionStatus() == TRUE 		/* キャプションが表示 		*/
						&& m_usStringID != 0 ){	/* 文字列リソースIDが0以外 	*/
				hFont = GDSetSimpleFontResource( hDraw, m_usFontID ); /* 登録 */
				GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
#ifndef __GDELETE_PROP_SCROLL__
				if( GetCaptionScrollStatus() != GCSCROLL_STATUS_STOP && ( m_gcsScroll.ucAction == GCSCROLL_ACTION_SCROLL || m_gcsScroll.ucAction == GCSCROLL_ACTION_END) ){ 
					GDDrawCaptionScrollString( hDraw, &grInside, 
											&m_gcCaption,GRCLoadString( m_usStringID ), m_gcsScroll.gcspProperty.ucStartPosition, m_gcsScroll.lScrollPosition ); /* 描画 */
				}else{
#endif//__GDELETE_PROP_SCROLL__
					GDDrawCaptionStringResource( hDraw, &grInside, 
											&m_gcCaption, m_usStringID ); /* 描画 */
#ifndef __GDELETE_PROP_SCROLL__
				}
#endif//__GDELETE_PROP_SCROLL__
				GFReleaseFont( hFont );								  /* 開放 */
			}
#ifndef __GDELETE_PROP_BLINK__
		}
#endif//__GDELETE_PROP_BLINK__
	}
#ifndef __GDELETE_PROP_BLINK__
	if( GetBlinkEnableStatus() == TRUE && GetBlinkStatus() == GCBLINK_BLINK_ON ){
		if( GetBlinkType() == GCBLINK_CHANGE_STRING_COLOR ){
			hFont = GDSetSimpleFontResource( hDraw, m_usFontID ); /* 登録 */
			GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
			gcCaption = m_gcCaption;
			gcCaption.gcColor = GCBGetCaptionBlinkColor( &m_gcbBlink );
#ifndef __GDELETE_PROP_SCROLL__
			if( GetCaptionScrollStatus() != GCSCROLL_STATUS_STOP && ( m_gcsScroll.ucAction == GCSCROLL_ACTION_SCROLL || m_gcsScroll.ucAction == GCSCROLL_ACTION_END) ){ 
					GDDrawCaptionScrollString( hDraw, &grInside, 
										&gcCaption, GRCLoadString( m_usStringID ), m_gcsScroll.gcspProperty.ucStartPosition, m_gcsScroll.lScrollPosition ); /* 描画 */
			}else{
#endif//__GDELETE_PROP_SCROLL__
				GDDrawCaptionStringResource( hDraw, &grInside, 
										&gcCaption, m_usStringID ); /* 描画 */
#ifndef __GDELETE_PROP_SCROLL__
			}
#endif//__GDELETE_PROP_SCROLL__
			GDSetDrawingMode( hDraw, GRASTER_OPERATION_REPLACE );
			GFReleaseFont( hFont );								  /* 開放 */
		}else if( GetBlinkType() == GCBLINK_CHANGE_WHOLE_COLOR ){
			GDSetDrawingMode( hDraw, GRASTER_OPERATION_XOR );
			GDSetPenColor( hDraw, NO_DRAW_COLOR );				/* 外周線なし 		*/
			GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, GCBGetCaptionBlinkColor( &m_gcbBlink ) );	/* 塗潰しブラシ設定	*/
			switch( m_ucDisplay ){
				case GBTN_DISP_OVAL:	/* 丸形の場合 */
					GDDrawOval( hDraw, &grInside );
					break;
				case GBTN_DISP_RECT:	/* 矩形の場合 */
				case GBTN_DISP_IMAGE:	/* イメージの場合 */
					GDDrawRect( hDraw, &grInside );
					break;
				default:
					break;
			}
			GDSetDrawingMode( hDraw, GRASTER_OPERATION_REPLACE );
		}
	}
#endif//__GDELETE_PROP_BLINK__
#endif//__GDELETE_PROP_CAPTION__

}

#ifndef _DISABLE_POINTING_DEVICE_
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	
 *									:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	CCButtonオブジェクトのクライアント領域に対する
 *						左マウスボタンプレス処理を行う。
 *						GBTN_ACT_MOMENTARYはGBTN_STATE_ON状態にする。
 *						GBTN_ACT_ALTERNATEは
 *							GBTN_STATE_OFF->GBTN_STATE_OFFSELECT
 *						または、
 *							GBTN_STATE_ON->GBTN_STATE_ONSELECT
 *						となる。
 *						GBTN_ACT_NOACTIONまたは範囲外の設定は無処理となる。
 *
 *						以下の条件がそろった場合は、ボタン意匠を変更しない
 *						(SetStatus関数を呼び出さないようにする)
 *						・ボタンタイプ(ucAction)がモーメンタリ
 *						・ボタン意匠切換モード(m_ucOmitMode)が省略モード(GBTN_MODE_OMIT)
 *						・イベントキューにGM_LBUTTONRELESEイベントが素手に存在する。
 *						  (GECheckEventEntryを使用して確認する) 
 */
long GCButton::OnLButtonPress(	unsigned long ulStatus, 
								GPoint gptPoint )
{
	switch(m_ucAction){
		case GBTN_ACT_MOMENTARY:	/* モーメンタリ */
			{
				int isChangeStatus = TRUE;	/* 状態変更判定フラグ */
				if( m_ucOmitMode == GBTN_MODE_OMIT ){
					if( GECheckEventEntry( GM_LBUTTONRELEASE ) ){
						/* 既にGM_LBUTTONRELEASEがキューに入っている場合は状態変更を行わない */
						isChangeStatus = FALSE;
					}
				}
				if( isChangeStatus == TRUE ) {
					SetStatus( GBTN_STATE_ON );
				}
			}
			break;
		case GBTN_ACT_ALTERNATE:	/* オルタネート */
			if( GetStatus() == GBTN_STATE_OFF ){		/* OFF状態 	*/
				SetStatus( GBTN_STATE_OFFSELECT );
			}else if( GetStatus() == GBTN_STATE_ON ){	/* ON状態 	*/
				SetStatus( GBTN_STATE_ONSELECT );
			}
			break;
		case GBTN_ACT_NOACTION:		/* 処理なし */
		default:					/* 範囲外   */
			break;					/* 無処理 	*/
	}

	/* 周期コールバックイベント処理 */
	if( m_ucPressIntervalEnable == TRUE ){
		GESetTimer( this, GBTN_PRESS_INTERVAL_TIMER_ID, m_ulPressIntervalTime );
		SetPressIntervalStatus( TRUE );
	}

	/* カーソル移動時のリリース処理に対応できるようスクリーンに登録 */
	GCWGetScreen()->SetLButtonPressObject( this );

	/* Press状態をSetする */
	SetPressStatus( TRUE );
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
 *						(i)GPoint gptPoint;	
 *									:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	CCButtonオブジェクトのクライアント領域に対する
 *						左マウスボタンリリース処理を行う。
 *						カーソル座標がクライアント範囲内の場合
 *						モーメンタリ	->GBTN_STATE_OFF
 *						オルタネート
 *							GBTN_STATE_OFFSELECT->GBTN_STATE_ON
 *							GBTN_STATE_ONSELECT->GBTN_STATE_OFF
 *						となる。
 *						カーソル座標がクライアント範囲外の場合
 *						モーメンタリ	->GBTN_STATE_OFF
 *						オルタネート
 *							GBTN_STATE_OFFSELECT->GBTN_STATE_OFF
 *							GBTN_STATE_ONSELECT->GBTN_STATE_ON
 *						となる。
 */
void GCButton::OnLButtonRelease(	unsigned long ulStatus, 
									GPoint gptPoint )
{
	GRect grClient;

	if( MessageProcedure( GM_GETTRANSFORMCLIENTRECT, (long)&grClient, 0 ) == FALSE ){
		grClient = GetClientRect();
	}

	//if( GRPointInRect( &gptPoint, &grClient ) == FALSE ){
	if( IsMousePointInBounds( gptPoint ) == FALSE ){
		/* リリース位置がクライアント領域外 */
		switch(m_ucAction){
			/* リリース位置がクライアント領域外 */
			case GBTN_ACT_MOMENTARY:	/* モーメンタリ */
				SetStatus( GBTN_STATE_OFF );
				break;
			case GBTN_ACT_ALTERNATE:	/* オルタネート */
				if( GetStatus() == GBTN_STATE_OFFSELECT )
					SetStatus( GBTN_STATE_OFF );
				else if( GetStatus() == GBTN_STATE_ONSELECT )
					SetStatus( GBTN_STATE_ON );
				break;
			case GBTN_ACT_NOACTION:		/* 処理なし */
			default:					/* 範囲外   */
				break;					/* 無処理 	*/
		}
	}else{
		/* リリース位置がクライアント領域内 */
		switch(m_ucAction){
			case GBTN_ACT_MOMENTARY:	/* モーメンタリ */
				SetStatus( GBTN_STATE_OFF );
				break;
			case GBTN_ACT_ALTERNATE:	/* オルタネート */
				if( GetStatus() == GBTN_STATE_OFFSELECT )
					SetStatus( GBTN_STATE_ON );
				else if( GetStatus() == GBTN_STATE_ONSELECT )
					SetStatus( GBTN_STATE_OFF );
				break;
			case GBTN_ACT_NOACTION:		/* 処理なし */
			default:					/* 範囲外   */
				break;					/* 無処理 	*/
		}
	}

	/* 周期コールバックイベント処理 */
	if( GetPressIntervalStatus() ){
		/* 動いているときReleaseが来たら止める*/
		GEKillTimer( this, GBTN_PRESS_INTERVAL_TIMER_ID);
		SetPressIntervalStatus( FALSE );
	}

	/* Press状態を終了する */
	SetPressStatus( FALSE );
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
 *	<description>	:	GCButtonオブジェクトの状態を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCButton::SetStatus( unsigned char ucStatus )
{
	/* ステータス設定前のボタン意匠	*/
	GDesign	gdBeforeDesign;	/* デザイン	*/
	GImage *pBeforeImage;	/* イメージ	*/
	short	sBeforeBorder;	/* 立体枠	*/
	/* ステータス設定後のボタン意匠	*/
	GDesign	gdAfterDesign;	/* デザイン	*/
	GImage *pAfterImage;	/* イメージ	*/
	short	sAfterBorder;	/* 立体枠	*/

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_ucStatus == ucStatus ){
		return;
	}
#endif

	/* ステータス変更前の意匠情報を保存	*/
	sBeforeBorder  =  CheckBorder();
	gdBeforeDesign = *CheckStyle();
	pBeforeImage   =  CheckStylePicture();

	/* スタータス変更	*/
	m_ucStatus = ucStatus;

	/* ステータス変更後の意匠情報を保存	*/
	sAfterBorder   =  CheckBorder();
	gdAfterDesign  = *CheckStyle();
	pAfterImage    =  CheckStylePicture();

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GetVisibleStatus() == FALSE ){
		return;
	}
	
	/* ステータス変更前と後の意匠状態をチェック	*/
	if( pBeforeImage == NULL && pAfterImage == NULL ) {
		if((sBeforeBorder == sAfterBorder) &&			/* 立体枠	*/
			GDESIGNCMP(gdBeforeDesign, gdAfterDesign)) {/* デザイン	*/
			/* 描画内容が全て等しい場合は再描画せずに終了 */
			return;
		}
	}

	/* 再描画要求	*/
	AddRefreshRect( NULL, ConfirmBackDrawing() );
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	オブジェクトの状態取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	オブジェクトの状態
 *
 *	<description>	:	GCButtonオブジェクトの状態を取得する。
 */
unsigned char GCButton::GetStatus()
{
	return m_ucStatus;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	オブジェクトの枠状態確認
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	オブジェクトの表示状態
 *							FALSE	:OFF状態
 *							TRUE	:ON状態
 *
 *	<description>	:	GCButtonオブジェクトの枠状態を確認する。
 */
short GCButton::CheckBorder()
{
	short fBorder = FALSE;

	/* 立体枠無しならばボタンの状態に関わらず凸で返す */
	if(m_usBorderID == 0) {
		return FALSE;
	}

	switch( m_ucStatus ){
		case GBTN_STATE_OFF:		/* OFF状態 		*/
			fBorder = FALSE;		/* 凸状態  		*/
			break;
		case GBTN_STATE_ON:			/* ON状態		*/
		case GBTN_STATE_OFFSELECT:	/* OFF選択状態	*/
		case GBTN_STATE_ONSELECT:	/* ON選択状態	*/
			fBorder = TRUE;			/* 凹状態		*/
			break;
		default:					/* 該当なし		*/
			fBorder = FALSE;		/* 凸状態  		*/
	}

	return fBorder;
}

/*
 *	<summary>		:	オブジェクトの状態デザイン確認
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	オブジェクトの状態デザインへのポインタ
 *
 *	<description>	:	GCButtonオブジェクトの状態デザインを確認する。
 *
 *	<histroy>		:	1.00			関数作成
 *						1.60('05.06.06)	K. Hara
 *							- 状態の優先度を変更
 *								修正前：Disable状態 > Focus状態 > ON状態 > OFF状態
 *								修正後：Disable状態 > ON状態 > Focus状態 > OFF状態
 *
 */
GDesign* GCButton::CheckStyle()
{
#ifndef __GDELETE_PROP_ENABLE__
	/* 無効状態か確認 */
	if( GetEnableStatus() == FALSE ){
		return &m_gdDisableDesign;
	}
#endif//__GDELETE_PROP_ENABLE__
	
	/* ON状態か確認 */
	if( m_ucStatus == GBTN_STATE_ON 
				|| m_ucStatus == GBTN_STATE_ONSELECT ){
		return &m_gdOnDesign;
	}

#ifndef __GDELETE_PROP_FOCUS__
	/* フォーカス状態でフォーカス時効果でデザイン変更か確認 */
	if( GetFocusStatus() == TRUE 
				&& GetFocusEffect() == GFOCUS_EFFECT_CHG_COLOR ){
		return &m_gdFocusDesign;
	}
#endif//__GDELETE_PROP_FOCUS__

	/* OFF状態(または不定) */
	return &m_gdOffDesign;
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
void GCButton::SetFocusStatus( short fStatus )
{
	GDesign gdBeforeDesign,gdAfterDesign;
	GImage *pBeforeImage,*pAfterImage;

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( GetFocusStatus() == fStatus ){
		return;
	}
#endif

	gdBeforeDesign = *CheckStyle();
	pBeforeImage = CheckStylePicture();
	SetStyleStatus( GW_STYLE_FOCUS, fStatus );
	gdAfterDesign = *CheckStyle();
	pAfterImage = CheckStylePicture();


	// 2004.08.04 mod by ILC GEN2ALL-38 >>
	// フォーカス時効果の確認 >>
	if( GetFocusEffect() == GFOCUS_EFFECT_NON ){
		// なしの場合、再描画をせずに終了
		return;
	}
	// 2004.08.04 mod by ILC GEN2ALL-38 <<

	if( pBeforeImage == NULL && pAfterImage == NULL ){
		/* 描画内容のチェック */
		if( gdBeforeDesign.gbBrush.nFillPattern == gdAfterDesign.gbBrush.nFillPattern 
		 && gdBeforeDesign.gbBrush.gcForeColor == gdAfterDesign.gbBrush.gcForeColor
		 && gdBeforeDesign.gbBrush.gcBackColor == gdAfterDesign.gbBrush.gcBackColor
		 && gdBeforeDesign.usImageID == gdAfterDesign.usImageID ){
			/* 描画内容は全て等しい場合は再描画せずに終了 */
			return;
		}
	}

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, ConfirmBackDrawing() );
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
}
#endif//__GDELETE_PROP_FOCUS__

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	背景描画判定処理
 *
 *	<parameter>		:	(i)unsigned short usBeforeID;	:変更前のリソースID
 *						(i)GDesign *pBefore;	:変更前のデザイン
 *						(i)unsigned short usAfterID;	:変更後のリソースID
 *						(i)GDesign *pAfter;		:変更後のデザイン
 *
 *	<return>		:	再描画の状態:
 *							GW_REFRESH_BGNOERASE:背景の描画の必要なし
 *							GW_REFRESH_BGERASE:背景の描画の必要あり
 *
 *	<description>	:	デザイン状態とIDの変化から背景の再描画状態を取得する。
 */
short GCButton::CheckBGEraseStatus( unsigned short usBeforeID, GDesign *pBefore, unsigned short usAfterID, GDesign *pAfter )
{
	// 2004.08.06 mod by ILC GEN2ALL-42 >>
	//if( GetDisplay() == GBTN_DISP_IMAGE ){
	//	if( pBefore->usImageID != 0 || pAfter->usImageID == 0 ){
	//		return GW_REFRESH_BGERASE;
	//	}
	//	if( pAfter->usImageID == 0 && ( usBeforeID != usAfterID ) ){
	//		return GW_REFRESH_BGERASE;
	//	}
	//	return GW_REFRESH_BGNOERASE;
	//}
	// 2004.08.06 mod by ILC GEN2ALL-42 <<

	if( pBefore->gbBrush.nFillPattern != NO_DRAW 
			&& pAfter->gbBrush.nFillPattern == NO_DRAW ){
		return GW_REFRESH_BGERASE;
	}
	if( pAfter->gbBrush.nFillPattern == NO_DRAW && ( usBeforeID != usAfterID ) ){
		return GW_REFRESH_BGERASE;
	}
	return GW_REFRESH_BGNOERASE;
}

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
short GCButton::IsCaptionOutOfBounds()
{
	short nRet = FALSE;
#ifndef __GDELETE_PROP_CAPTION__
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
	gptSize = GDGetStringSize( hDraw, GRCLoadString( m_usStringID )  );
	if( grInside.nXmax - grInside.nXmin + 1 - (m_gcCaption.nLeftMargin + m_gcCaption.nRightMargin) < gptSize.nX ){
		nRet = TRUE;
	}
	if( grInside.nYmax - grInside.nYmin + 1 - (m_gcCaption.nTopMargin + m_gcCaption.nBottomMargin) < gptSize.nY ){
		nRet = TRUE;
	}

	GFReleaseFont( hFont );								  /* 開放 */

#endif//__GDELETE_PROP_CAPTION__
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
short GCButton::IsCaptionScrollFinish()
{
	short nRet = FALSE;
#ifndef __GDELETE_PROP_CAPTION__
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
	GDDrawRectBorderResource( NULL, &grClient, &grInside, 1, 1, m_usBorderID, 0 );
#endif
/* 色空間 */
#else//__GDELETE_PROP_BORDER__
	grInside = grClient;
#endif//__GDELETE_PROP_BORDER__
	nStringWidth = GDGetStringWidth( hDraw, GRCLoadString( m_usStringID )  );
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

#endif//__GDELETE_PROP_CAPTION__
	return nRet;
}
#endif//__GDELETE_PROP_SCROLL__

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	
 *
 *	<parameter>		:	(i)unsigned char usMode;	:ボタン意匠切換モード
 *
 *	<return>		:	なし
 *
 *	<description>	:	ボタン意匠切換モードを設定する。
 *						モードはオブジェクトのメンバ変数m_ucOmitModeに保存される。
 *							GBTN_MODE_NORMAL:	通常モード
 *							GBTN_MODE_OMIT:		ボタン意匠切換省略モード
 *						範囲外の値を設定した場合は、設定値の強制変更はしない。
 *
 *	<exception>		:	
 *						
 */
void GCButton::SetOmitMode( unsigned char ucMode )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_ucOmitMode == ucMode ){
		return;
	}
#endif

	m_ucOmitMode = ucMode;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ピクチャデータの設定
 *
 *	<parameter>		:	(i)void *pSelf;				
 *									:オブジェクト
 *						(i)unsigned char ucType;	
 *									:ピクチャデータを設定する状態
 *						(i)GImage *pPicutreData;	
 *									:ピクチャデータへのポインタ
 *
 *	<return>		:	前回使用していたピクチャデータへのポインタ
 *
 *	<description>	:	動的にピクチャデータを設定する。
 */
GImage *GCButton::SetPictureData( 
							unsigned char ucType, 
							GImage *pPictureData )
{
	GImage *pPrevPictureData;	/* 直前のピクチャデータ		*/
	GImage *pStylePictureData;	/* 表示予定のピクチャデータ */
	int fRefresh = 1;

#ifdef CHECK_PARAMETER
	if( ucType >= GBTN_MAX_PICTUREDATA ){
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return NULL;
	}
#endif


	/* 直前のピクチャデータを保持 */
	pPrevPictureData = m_pPictureData[ucType];

	/* ピクチャデータを設定 */
	m_pPictureData[ucType] = pPictureData;

	/* 再描画要求を発行する/しないの確認処理 */

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( fRefresh ){ 
		if( GetVisibleStatus() == FALSE ){
			fRefresh = 0;
		}
	}

	/* 表示状態がイメージでないとき再描画要求を発行しない */
	if( fRefresh ){ 
		if( GetDisplay() != GBTN_DISP_IMAGE ){
			fRefresh = 0;
		}
	}

	/* 設定したものが表示中でないのとき再描画要求を発行しない */
	if( fRefresh ){ 
		pStylePictureData = CheckStylePicture();
		if( pPictureData != pStylePictureData ){
			fRefresh = 0;
		}
	}

	/* 設定する前と後の両方ともがNULLのとき再描画要求を発行しない */
	if( fRefresh ){
		if( pPrevPictureData == NULL && pPictureData == NULL ){
			fRefresh = 0;
		}
	}

	/* 再描画要求を発行しない場合直前のピクチャデータを返し終了 */
	if( fRefresh ){
		/* 再描画要求の発行 */
		AddRefreshRect( NULL, ConfirmBackDrawing() );
		/* アニメーション用キャッシュバッファクリア	*/
		CleanImageData();
	}


	/* 直前のピクチャデータを返す */
	return pPrevPictureData;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	状態に合わせたピクチャデータの取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	現在の状態におけるピクチャデータへのポインタ
 *
 *	<description>	:	現在の状態におけるピクチャデータの取得する。
 */
GImage *GCButton::CheckStylePicture()
{
#ifndef __GDELETE_PROP_ENABLE__
	/* 無効状態か確認 */
	if( GetEnableStatus() == FALSE ){
		return m_pPictureData[GBTN_PICTUREDATA_DISABLE];
	}
#endif//__GDELETE_PROP_ENABLE__

#ifndef __GDELETE_PROP_FOCUS__
	/* フォーカス状態でフォーカス時効果でデザイン変更か確認 */
	if( GetFocusStatus() == TRUE
			&& GetFocusEffect() == GFOCUS_EFFECT_CHG_COLOR ){
		return m_pPictureData[GBTN_PICTUREDATA_FOCUS];
	}
#endif//__GDELETE_PROP_FOCUS__
	
	/* ON状態か確認 */
	if( m_ucStatus == GBTN_STATE_ON 
		|| m_ucStatus == GBTN_STATE_ONSELECT ){
		return m_pPictureData[GBTN_PICTUREDATA_ON];
	}

	/* OFF状態(または不定) */
	return m_pPictureData[GBTN_PICTUREDATA_OFF];
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	背景描画の必要性確認
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	背景描画の状態
 *							GW_REFRESH_BGERASE:背景描画必要
 *							GW_REFRESH_BGNOERASE:背景描画不要
 *
 *	<description>	:	現在の状態における背景描画の必要有無を返す
 *
 *	<histroy>		:	1.00			関数作成
 *						1.61('05.11.10)	H.Matsuo
 *							- コントロールのタイプがイメージで且つ
 *							　イメージに透過色設定がされている場合は
 *							　コントロールの背景から描画しなおすようにした
 */
short GCButton::ConfirmBackDrawing()
{
	GDesign *pStyle;	/* 表示予定のデザイン		*/
	GImage	*pResImage;	/* 表示予定のピクチャデータ */
	GRect grClient;
	GRect grInside;
#if		(GD_USE_IMAGE_TRANS != 0)
	short nType;		/* イメージのタイプ */
#endif/*(GD_USE_IMAGE_TRANS != 0)*/

	/* 現在のデザインを取得 */
	pStyle = CheckStyle();

#if		(GD_USE_IMAGE_TRANS != 0)
	/* 表示状態がイメージか? */
	if( GetDisplay() == GBTN_DISP_IMAGE ){
		/* イメージがないか？ */
		if( pStyle->usImageID == 0){
			/* 塗潰しパターンがNO_DRAW以外の場合は背景描画不要 */
			if(  pStyle->gbBrush.nFillPattern != NO_DRAW ){
				return GW_REFRESH_BGNOERASE;
			}else{
				return GW_REFRESH_BGERASE;
			}
		}

		pResImage = CheckStylePicture();
		if( pResImage == NULL ){
			pResImage = GRCLoadImage( pStyle->usImageID ); 	
		}
		/* イメージが透過設定を持つか? */
		if( pResImage ){
			nType = pResImage->pImage->nType;
			if(	( nType == GRF_TYPE_DDBRLE_TRANS) ||
				( nType == GRF_TYPE_DIBRLE_TRANS) ||
				( nType == GRF_TYPE_DDB_TRANS) ||
				( nType == GRF_TYPE_DIB_TRANS)){
				/* 表示がイメージで、かつイメージが透過設定を持つ場合は背景描画必要*/
				return GW_REFRESH_BGERASE;
			}
		}
	}
#endif/*(GD_USE_IMAGE_TRANS != 0)*/

	/* 塗潰しパターンがNO_DRAW以外の場合は背景描画不要 */
	if( pStyle->gbBrush.nFillPattern != NO_DRAW ){
		return GW_REFRESH_BGNOERASE;
	}

	/* 表示状態がイメージでない場合は背景描画必要 */
	if( GetDisplay() != GBTN_DISP_IMAGE ){
		return GW_REFRESH_BGERASE;
	}

	/* 現在の表示デザインを取得 */
	pResImage = CheckStylePicture();
	if( pResImage == NULL ){
		pResImage = GRCLoadImage( pStyle->usImageID ); 	
	}

	if( pResImage ){
		/* イメージサイズとコントロールサイズを確認 */
		short nWidth;
		short nHeight;

		/* クライアント領域取得 */
		GetClientRect( &grClient );

#ifndef __GDELETE_PROP_BORDER__
/* 色空間 */
#ifndef	_DISABLE_GLAYER_
		GDDrawRectBorderResource( NULL, &grClient, 
						&grInside, GCWGetScreen()->GetID(), GCBaseWindow::m_usLayerID, m_usBorderID, FALSE );
#else
		GDDrawRectBorderResource( NULL, &grClient, 
						&grInside, 1, 1, m_usBorderID, FALSE );
#endif
/* 色空間 */
#else	//__GDELETE_PROP_BORDER__
		grInside = grClient;
#endif	//__GDELETE_PROP_BORDER__

		nWidth = (short)(grInside.nXmax - grInside.nXmin + 1);
		nHeight = (short)(grInside.nYmax - grInside.nYmin + 1);

		/* イメージサイズが大きい場合は背景描画不要 */
		if( (pResImage->pImage->nWidth >= nWidth) &&
			(pResImage->pImage->nHeight >= nHeight) ){
			return GW_REFRESH_BGNOERASE;
		}
	}

	/* 背景描画必要 */
	return GW_REFRESH_BGERASE;
}
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	長押し周期タイマの設定
 *
 *	<parameter>		:	(i)unsigned char ucEnable;	：有効無効設定(TRUE：有効/FALSE:無効)
 *						(i)unsigned long ulTime		：インターバル時間(msec)
 *
 *	<return>		:	なし
 *
 *	<description>	:	長押し周期タイマの設定をする
 *                      有効設定時には、内部的にSetPressIntervalTimeをコールする
 *
 *	<histroy>		:	1.00			関数作成
 */
void GCButton::SetPressIntervalEnable(unsigned char ucEnable , unsigned long ulTime )
{
	m_ucPressIntervalEnable = ucEnable;
	SetPressIntervalTime( ulTime );

	if( m_ucPressIntervalEnable == FALSE){
		if( GetPressIntervalStatus() ){
			/* 動いているときFALSEが来たら止める*/
			GEKillTimer( this, GBTN_PRESS_INTERVAL_TIMER_ID);
			SetPressIntervalStatus( FALSE );
		}
	}else if(m_ucPressIntervalEnable == TRUE ){
		if( GetPressStatus() ){
			/* Press中なので周期タイマ開始  */
			GEKillTimer( this, GBTN_PRESS_INTERVAL_TIMER_ID);
			GESetTimer( this, GBTN_PRESS_INTERVAL_TIMER_ID, m_ulPressIntervalTime );
			SetPressIntervalStatus( TRUE );
		}
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	長押し周期タイマの取得
 *
 *	<parameter>		:	(o)unsigned char ucEnable;	：有効無効設定(TRUE：有効/FALSE:無効)
 *						(o)unsigned long ulTime		：インターバル時間(msec)
 *
 *	<return>		:	なし
 *
 *	<description>	:	長押し周期タイマの設定を取得する。
 *                      ulTimeがNullのときには、ucEnableのみ返す
 *
 *	<histroy>		:	1.00			関数作成
 */
void GCButton::GetPressIntervalEnable(unsigned char* ucEnable , unsigned long* ulTime )
{
#ifdef CHECK_PARAMETER
	if (ucEnable == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	*ucEnable = m_ucPressIntervalEnable;
	if (ulTime != NULL) {
		*ulTime = m_ulPressIntervalTime;
	}

}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	長押し周期タイマの時間設定
 *
 *	<parameter>		:	(i)unsigned long ulTime		：インターバル時間(msec)
 *
 *	<return>		:	なし
 *
 *	<description>	:	長押し周期タイマの時間を設定する。
 *
 *	<histroy>		:	1.00			関数作成
 */
void GCButton::SetPressIntervalTime(unsigned long ulTime )
{
	m_ulPressIntervalTime = ulTime;

	/* 実行中のときは、タイマを再起動する*/
	if(GetPressIntervalStatus() ){
		GEKillTimer( this, GBTN_PRESS_INTERVAL_TIMER_ID);
		GESetTimer( this, GBTN_PRESS_INTERVAL_TIMER_ID, m_ulPressIntervalTime );
	}

}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	長押し周期タイマの時間取得
 *
 *	<parameter>		:	(o)unsigned long ulTime		：インターバル時間(msec)
 *
 *	<return>		:	なし
 *
 *	<description>	:	長押し周期タイマの時間を取得する。
 *
 *	<histroy>		:	1.00			関数作成
 */
void GCButton::GetPressIntervalTime( unsigned long* ulTime )
{
#ifdef CHECK_PARAMETER
	if (ulTime == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	*ulTime = m_ulPressIntervalTime;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	長押し周期タイマ発行状態の設定
 *
 *	<parameter>		:	(o)unsigned long ulTime		：インターバル時間(msec)
 *
 *	<return>		:	なし
 *
 *	<description>	:	長押し周期タイマの時間を取得する。
 *
 *	<histroy>		:	1.00			関数作成
 */
void GCButton::SetPressIntervalStatus( unsigned char ucStatus )
{
	SetStyleStatus( GW_STYLE_GBTN_PRESSINTERVAL, ucStatus );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	長押し周期タイマ発行状態の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	スタイル設定
 *
 *	<description>	:	長押し周期タイマの時間を取得する。
 *
 *	<histroy>		:	1.00			関数作成
 */
unsigned long GCButton::GetPressIntervalStatus(void)
{
	return GetStyleStatus( GW_STYLE_GBTN_PRESSINTERVAL );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	長押し状態の設定
 *
 *	<parameter>		:	(o)unsigned long ulTime		：インターバル時間(msec)
 *
 *	<return>		:	なし
 *
 *	<description>	:	長押し周期タイマの時間を取得する。
 *
 *	<histroy>		:	1.00			関数作成
 */
void GCButton::SetPressStatus( unsigned char ucStatus )
{
	SetStyleStatus( GW_STYLE_GBTN_PRESS, ucStatus );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	長押し状態の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	スタイル設定
 *
 *	<description>	:	長押し周期タイマの時間を取得する。
 *
 *	<histroy>		:	1.00			関数作成
 */
unsigned long GCButton::GetPressStatus(void)
{
	return GetStyleStatus( GW_STYLE_GBTN_PRESS );
}


/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	Timer処理
 *
 *	<parameter>		:	TimerID
 *
 *	<return>		:	なし
 *
 *	<description>	:	
 *
 *	<histroy>		:	1.00			関数作成
 */
void GCButton::Timer(unsigned short usTimerID )
{
	if( usTimerID == GBTN_PRESS_INTERVAL_TIMER_ID ){
		/* コールバックの呼び出し */
		CallBackMessage( GM_CB_ONPRESSINTERVAL, 0, 0 );
	}
	/* 標準の処理呼出 */
	GCControl::Timer( usTimerID );
}
/*
 *
 *	<summary>		:	不感領域を設定
 *
 *	<parameter>		:	(i)unsigned short usArea;	:不感領域の指定
 *						(i)unsigned long ulLength;	:不感領域の幅指定
 *
 *	<return>		:	なし
 *
 *	<description>	:	不感領域を設定する。
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/09/15	 ILC	新規作成
 */
void GCButton::SetNoResponseArea(unsigned short usArea, long lLength )
{
	lLength = max( 0, lLength );
	lLength = min( 65535, lLength );

	switch( usArea ){
		case GBTN_NORESAREA_ROUND:
			m_usNoResponseUp = (unsigned short)lLength;
			m_usNoResponseDown = (unsigned short)(unsigned short)lLength;
			m_usNoResponseLeft = (unsigned short)lLength;
			m_usNoResponseRight = (unsigned short)lLength;
			break;
		case GBTN_NORESAREA_UP:
			m_usNoResponseUp = (unsigned short)lLength;
			break;
		case GBTN_NORESAREA_DOWN:
			m_usNoResponseDown = (unsigned short)lLength;
			break;
		case GBTN_NORESAREA_LEFT:
			m_usNoResponseLeft = (unsigned short)lLength;
			break;
		case GBTN_NORESAREA_RIGHT:
			m_usNoResponseRight = (unsigned short)lLength;
			break;
		default:
			break;
	}
}

/*
 *
 *	<summary>		:	不感領域を取得
 *
 *	<parameter>		:	(i)unsigned short usArea;	:不感領域の指定
 *						(o)unsigned long *ulLength;	:不感領域の幅指定
 *
 *	<return>		:	なし
 *
 *	<description>	:	不感領域を取得する。
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/09/15	 ILC	新規作成
 */
void GCButton::GetNoResponseArea(unsigned short usArea, long *lLength )
{
	switch( usArea ){
		case GBTN_NORESAREA_ROUND:
			if( m_usNoResponseUp == m_usNoResponseDown 
				&& m_usNoResponseUp == m_usNoResponseLeft
				&& m_usNoResponseUp == m_usNoResponseRight ){
				/* すべて同じ */
				*lLength = m_usNoResponseUp;
			}else{
				/* どこか違う */
				*lLength = -1;
			}
			break;
		case GBTN_NORESAREA_UP:
			*lLength = m_usNoResponseUp;
			break;
		case GBTN_NORESAREA_DOWN:
			*lLength = m_usNoResponseDown;
			break;
		case GBTN_NORESAREA_LEFT:
			*lLength = m_usNoResponseLeft;
			break;
		case GBTN_NORESAREA_RIGHT:
			*lLength = m_usNoResponseRight;
			break;
		default:
			break;
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	生成処理
 *
 *	<parameter>		:	(i)GCBaseWindow *pParent;	:親オブジェクトへのポインタ
 *
 *	<return>		:	FALSE	:生成失敗
 *						TRUE	:生成成功
 *
 *	<description>	:	オブジェクトの生成処理を行う。
 *						GCControlのオブジェクト生成処理では、親クラス
 *						の処理を実施後GM_CB_ONCREATEのコールバックを実施。
 *
 *	<exception>		:	pParentがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCButton::Create( GCBaseWindow *pParent )
{
	long lLength = 0;

	GCPanel *pPanel = (GCPanel*)pParent;

	/* 不感領域の取得 */
	pPanel->GetNoResponseBaseArea( GBTN_NORESAREA_UP, &lLength );
	m_usNoResponseUp = (unsigned short)lLength;
	pPanel->GetNoResponseBaseArea( GBTN_NORESAREA_DOWN, &lLength );
	m_usNoResponseDown = (unsigned short)lLength;
	pPanel->GetNoResponseBaseArea( GBTN_NORESAREA_LEFT, &lLength );
	m_usNoResponseLeft = (unsigned short)lLength;
	pPanel->GetNoResponseBaseArea( GBTN_NORESAREA_RIGHT, &lLength );
	m_usNoResponseRight = (unsigned short)lLength;

	return GCControl::Create( pParent );
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクトのLButtonPress処理の最初に呼び出されるコールバック関数。
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:状態
 *						(i)GPoint gptPoint;			:座標
 *						(o)long * pReturnValue;		:LButtonPressの戻り値を格納する変数のポインタ
 *
 *	<return>		:	FALSE:	通常処理停止
 *						TRUE:	通常処理継続
 *
 *	<description>	:	オブジェクトのLButtonPress処理の最初に呼び出されるコールバック処理。
 *						無処理としTRUEを返して終了。
 */
short GCButton::PrePress( unsigned long ulStatus, GPoint gptPoint, long *pReturnValue)
{
	if( IsMousePointInBounds( gptPoint ) == FALSE ){
		*pReturnValue = PREPRESS_NORESPONSE;
		return FALSE;
	}
	return TRUE;
}

short GCButton::IsMousePointInBounds( GPoint gptPoint )
{
	GRect grClient;

	/* クライアント領域の矩形座標値を取得 */
	if( MessageProcedure( GM_GETTRANSFORMBOUNDS, (long)&grClient, 0 )){
		/* GCFrameAnimationPanel::OnLButtonRelease内でgptPointがクライアント*/
		/* 矩形の左上座標を原点にするようにオフセットされているのでここでは	*/
		/* クライアント領域をオフセットさせて調整する						*/
		grClient.nXmin -= grClient.nXmin;
		grClient.nXmax -= grClient.nXmin;
		grClient.nYmin -= grClient.nYmin;
		grClient.nYmax -= grClient.nYmin;
	}
	else {
		grClient = GetClientRect();
	}

	/* 不感領域の計算 */
	grClient.nXmin += min( m_usNoResponseLeft, GetWidth() );
	grClient.nYmin += min( m_usNoResponseUp, GetHeight() );
	grClient.nXmax -= min( m_usNoResponseRight, GetWidth() );
	grClient.nYmax -= min( m_usNoResponseDown, GetHeight() );

	/* 不感領域の確認 */
	if( grClient.nXmin > grClient.nXmax 
		|| grClient.nYmin > grClient.nYmax
		|| GRPointInRect( &gptPoint, &grClient ) == FALSE ){
		return FALSE;
	}

	return TRUE;
}




