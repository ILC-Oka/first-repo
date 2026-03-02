#include "gcpicture.hpp"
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
 *						オブジェクトの種類の設定およびピクチャコントロールの
 *						各メンバ変数の初期化を行う。
 */
GCPicture::GCPicture()
{
	int i;

	m_usType = GPICTURE;
	m_ucDisplay = GPCTR_DISP_RECT;
#ifndef __GDELETE_PROP_BORDER__
	m_usBorderID = 0;
#endif//__GDELETE_PROP_BORDER__
	m_ucMaxStatus = 0;
	m_pStatusDesign = NULL;
#ifndef __GDELETE_PROP_CAPTION__
	m_usFontID = 0;
	m_usStringID = 0;

	GDMZeroClear( &m_gcCaption, sizeof(GCaption) );
#endif//__GDELETE_PROP_CAPTION__

	m_ucStatus = 0;

	for( i = 0; i < GPCTR_MAX_PICTUREDATA; i++ ){
		m_pPictureData[i] = NULL;
	}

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
GCPicture::~GCPicture()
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
 *						GCPictureでは、
 *							GM_SETSTATUS,
 *						に対応している。
 *						
 *						汎用イベントの振分処理は、
 *						GCDefMsg( message, method )
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassMP( GCPicture )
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
 *						GCPictureでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GCDefCBMsg( message, id, method )
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassCBMP( GCPicture )
GCEndClassCBMP();

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ピクチャ表示設定
 *
 *	<parameter>		:	(i)unsigned char ucDisplay;	:ピクチャ表示
 *
 *	<return>		:	なし
 *
 *	<description>	:	ピクチャ表示を設定する。
 *						ucDisplayは以下の値のいずれかを設定する。
 *							GPCTR_DISP_RECT:	矩形表示
 *							GPCTR_DISP_OVAL:	(楕)円表示
 *							GPCTR_DISP_IMAGE:	画像表示
 *						範囲外の値を設定した場合は、設定値の強制変更はしない。
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCPicture::SetDisplay( unsigned char ucDisplay )
{
	short nBackDrawing = GW_REFRESH_BGERASE;

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_ucDisplay == ucDisplay ){
		return;
	}
#endif
	m_ucDisplay = ucDisplay;
	
	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GetVisibleStatus() == FALSE ){
		return;
	}
	
	if( ucDisplay == GPCTR_DISP_OVAL ){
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
 *	<summary>		:	ピクチャ表示取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	GPCTR_DISP_RECT:	矩形表示
 *						GPCTR_DISP_OVAL:	(楕)円表示
 *						GPCTR_DISP_IMAGE:	画像表示
 *						上記以外: 不正な表示設定
 *
 *	<description>	:	ピクチャの表示設定を取得する。
 *						範囲外の設定が行われていた場合は、その設定値を返す。
 */
unsigned char GCPicture::GetDisplay()
{
	return m_ucDisplay;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ピクチャ最大状態設定
 *
 *	<parameter>		:	(i)unsigned char ucMaxStatus;	:最大状態数
 *
 *	<return>		:	なし
 *
 *	<description>	:	ピクチャの最大状態数を設定する。
 *						ピクチャの状態デザインはこの設定数分実体が存在
 *						することを表す。
 */
void GCPicture::SetMaxStatus( unsigned char ucMaxStatus )
{
	m_ucMaxStatus = ucMaxStatus;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ピクチャ最大状態取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	最大状態数
 *
 *	<description>	:	ピクチャの最大状態数を取得する。
 */
unsigned char GCPicture::GetMaxStatus()
{
	return m_ucMaxStatus;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ピクチャ状態デザインへのポインタ設定
 *
 *	<parameter>		:	(i)GDesign *pDesign;	:状態デザイン配列へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	ピクチャの状態デザイン配列へのポインタを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pDesignがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCPicture::SetStatusDesign( GDesign *pDesign )
{
#ifdef CHECK_PARAMETER
	if (pDesign == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	m_pStatusDesign = pDesign;

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GetVisibleStatus() == FALSE ){
		return;
	}

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, ConfirmBackDrawing() );
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
}


/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ピクチャ状態デザインへのポインタ取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	NULL:設定無し
 *						NULL以外:状態デザイン配列へのポインタ
 *
 *	<description>	:	ピクチャの状態デザイン配列へのポインタを取得する。
 */
GDesign* GCPicture::GetStatusDesign()
{
	return m_pStatusDesign;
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
void GCPicture::SetBorderID( unsigned short usID )
{
#ifndef __GDELETE_PROP_BORDER__
#if 0
	unsigned short usBeforeID;
#endif

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_usBorderID == usID ){
		return;
	}
#endif

#if 0
	usBeforeID = m_usBorderID;
	m_usBorderID = usID;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, CheckBGEraseStatus( usBeforeID, &m_pStatusDesign[m_ucStatus], m_usBorderID, &m_pStatusDesign[m_ucStatus] ) );
#else
	m_usBorderID = usID;

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GetVisibleStatus() == FALSE ){
		return;
	}

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, ConfirmBackDrawing() );
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
#endif

#endif//__GDELETE_PROP_BORDER__
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	立体枠ID取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	立体枠リソースID
 *
 *	<description>	:	立体枠のリソースIDを取得する。
 */
unsigned short GCPicture::GetBorderID()
{
	return m_usBorderID;
}
#endif//__GDELETE_PROP_BORDER__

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
void GCPicture::SetFontID( unsigned short usID )
{
#if 0
	unsigned short usBeforeID;
#endif

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_usFontID == usID ){
		return;
	}
#endif

#if 0
	usBeforeID = m_usFontID;
	m_usFontID = usID;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, CheckBGEraseStatus( usBeforeID, &m_pStatusDesign[m_ucStatus], m_usFontID, &m_pStatusDesign[m_ucStatus] ) );
#else
	m_usFontID = usID;

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GetVisibleStatus() == FALSE ){
		return;
	}

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, ConfirmBackDrawing() );
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
#endif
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
 *	<description>	:	フォントのリソースIDを取得する。
 */
unsigned short GCPicture::GetFontID()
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
void GCPicture::SetStringID( unsigned short usID )
{
#if 0
	unsigned short usBeforeID;
#endif

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_usStringID == usID ){
		return;
	}
#endif

#if 0
	usBeforeID = m_usStringID;
	m_usStringID = usID;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, CheckBGEraseStatus( usBeforeID, &m_pStatusDesign[m_ucStatus], m_usStringID, &m_pStatusDesign[m_ucStatus] ) );
#else
	m_usStringID = usID;

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GetVisibleStatus() == FALSE ){
		return;
	}

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, ConfirmBackDrawing() );
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
#endif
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
unsigned short GCPicture::GetStringID()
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
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pCaptionがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCPicture::SetCaption( GCaption *pCaption  )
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

#if 0
	m_gcCaption = *pCaption;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, CheckBGEraseStatus( 0, &m_pStatusDesign[m_ucStatus], 1, &m_pStatusDesign[m_ucStatus] ) );
#else
	m_gcCaption = *pCaption;

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GetVisibleStatus() == FALSE ){
		return;
	}

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, ConfirmBackDrawing() );
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
#endif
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
GCaption *GCPicture::GetCaption()
{
	return &m_gcCaption;
}
#endif//__GDELETE_PROP_CAPTION__

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GPictureProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGCPictureオブジェクトの設定とし
 *						て取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGPictureProperty*にキャストしている。
 *						引数にはGPictureProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCPicture::ImportProperty( const GBaseWindowProperty *pImport )
{
	GPictureProperty *pProperty;

	/* 親クラスのImportPropertyを呼び出し、親クラスのメンバを設定 */
	if( GCControl::ImportProperty( pImport ) == FALSE )
		return FALSE;

	/* GPicturePropertyにキャスト */
	pProperty = (GPictureProperty*)pImport;

#ifndef __GDELETE_PROP_CAPTION__
	m_usStringID = pProperty->usStringID;		/* 文字列リソース 	*/
	m_usFontID = pProperty->usFontID;			/* フォントリソース */
#endif//__GDELETE_PROP_CAPTION__
#ifndef __GDELETE_PROP_BORDER__
	m_usBorderID = pProperty->usBorderID;		/* 立体枠リソース	*/
#endif//__GDELETE_PROP_BORDER__

	m_ucMaxStatus = pProperty->ucMaxStatus;		/* 最大状態数		*/
	m_pStatusDesign = pProperty->pStatusDesign;	/* 状態デザイン		*/
#ifndef __GDELETE_PROP_CAPTION__
	memcpy( &m_gcCaption, &pProperty->gcCaption,sizeof(GCaption));
												/* キャプション情報	*/
#endif//__GDELETE_PROP_CAPTION__
	m_ucDisplay = pProperty->ucDisplay;			/* 表示				*/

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
 *											 GPictureProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCPictureオブジェクトの設定をプロパティ構造体に
 *						排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGPictureProperty*にキャストしている。
 *						引数にはGPictureProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCPicture::ExportProperty( GBaseWindowProperty *pExport )
{	
	GPictureProperty *pProperty;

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

	/* pPictureProperyにキャスト */
	pProperty = (GPictureProperty*)pExport;

#ifndef __GDELETE_PROP_CAPTION__
	pProperty->usStringID = m_usStringID;		/* 文字列リソース 	*/
	pProperty->usFontID = m_usFontID;			/* フォントリソース */
#endif//__GDELETE_PROP_CAPTION__
#ifndef __GDELETE_PROP_BORDER__
	pProperty->usBorderID = m_usBorderID;		/* 立体枠リソース	*/
#endif//__GDELETE_PROP_BORDER__

	pProperty->ucMaxStatus = m_ucMaxStatus;		/* 最状態数			*/
	pProperty->pStatusDesign = m_pStatusDesign;	/* 状態デザイン		*/
#ifndef __GDELETE_PROP_CAPTION__
	memcpy( &pProperty->gcCaption, &m_gcCaption, sizeof(GCaption));
												/* キャプション情報	*/
#endif//__GDELETE_PROP_CAPTION__
	pProperty->ucDisplay = m_ucDisplay;			/* 表示				*/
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
 *	<description>	:	GCPictureオブジェクトのクライアント領域の描画処理を行う。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCPicture::DrawControl( GCWDC *pDC )
{
	GCaption gcCaption;
	GRect grClient;
	GRect grInside;
	HGFONT hFont;
/* イメージの場合でイメージのサイズがコントロール以上の場合は描画しない 2004/8/31 >> */
	short fDrawBG;
	GImage *pResImage = NULL;
/* イメージの場合でイメージのサイズがコントロール以上の場合は描画しない 2004/8/31 << */
#if		GD_USE_IMAGE_FITTING
	short	fOldFit;
	GRect	grOldFitRect;
	GRect	grPhyInside;
#endif/*GD_USE_IMAGE_FITTING*/
	GRect grImage={0,0,0,0};
	GRect grOldClip={0,0,0,0};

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

	if( (m_pStatusDesign != NULL && m_ucMaxStatus > m_ucStatus) 
									&& m_ucDisplay <= GPCTR_DISP_IMAGE  ){
#ifndef __GDELETE_PROP_BORDER__
		if( m_ucDisplay == GPCTR_DISP_OVAL )
/* 色空間 */
#ifndef	_DISABLE_GLAYER_
			GDDrawOvalBorderResource( hDraw, &grClient, 
								&grInside, GCWGetScreen()->GetID(), GCBaseWindow::m_usLayerID, m_usBorderID, FALSE );
#else
			GDDrawOvalBorderResource( hDraw, &grClient, 
								&grInside, 1, 1, m_usBorderID, FALSE );
#endif
/* 色空間 */
		else
/* 色空間 */
#ifndef	_DISABLE_GLAYER_
			GDDrawRectBorderResource( hDraw, &grClient, 
								&grInside, GCWGetScreen()->GetID(), GCBaseWindow::m_usLayerID, m_usBorderID, FALSE );
#else
			GDDrawRectBorderResource( hDraw, &grClient, 
								&grInside, 1, 1, m_usBorderID, FALSE );
#endif
/* 色空間 */
#else//__GDELETE_PROP_BORDER__
		grInside = grClient;
#endif//__GDELETE_PROP_BORDER__
		if( m_ucDisplay == GPCTR_DISP_IMAGE ){

			/* 外部から動的にピクチャデータが設定されているか否か確認する */
			/* 設定されていなければリソースからピクチャデータをロードする */
			/* 設定されていればそのデータを使用する						  */
			pResImage = m_pPictureData[m_ucStatus];
			if( pResImage == NULL ){
				pResImage = GRCLoadImage(m_pStatusDesign[m_ucStatus].usImageID);
				if( NULL == pResImage ){
					return;
				}
			}
		}

		/* 背景デザインがNO_DRAWならば背景描画しない	*/
		if( m_pStatusDesign[m_ucStatus].gbBrush.nFillPattern != NO_DRAW ){
			fDrawBG = 1;

			if( m_ucDisplay == GPCTR_DISP_IMAGE ){
				if( pResImage ){

#if		(GD_USE_IMAGE_TRANS == 0)
					/* ピクチャデータのイメージサイズとコントロールサイズを	*/
					/* 比較し、イメージサイズの方が大きい場合には、イメージ	*/
					/* でコントロール背景が隠れてしまうので、背景色での描画	*/
					/* は必要なしと判断する									*/
					int	nWidth  = grInside.nXmax - grInside.nXmin + 1;
					int	nHeight = grInside.nYmax - grInside.nYmin + 1;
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
				GDSetBrush( hDraw, &m_pStatusDesign[m_ucStatus].gbBrush );
														/* 塗潰しブラシ設定	*/
				if( m_ucDisplay == GPCTR_DISP_OVAL ){	/* 丸形の場合 */
					GDDrawOval( hDraw, &grInside );
				}else{									/* 丸形以外の場合 */
					GDDrawRect( hDraw, &grInside );
				}
			}
		}


		/* 画像表示 */
		if( m_ucDisplay == GPCTR_DISP_IMAGE ){
			unsigned long ulHType  = 0;
			unsigned long ulVType  = 0;
			int iControlWidth = grInside.nXmax - grInside.nXmin + 1; 
			int iControlHeight = grInside.nYmax - grInside.nYmin + 1;
			short nImageWidth = pResImage->pImage->nWidth;
			short nImageHeight = pResImage->pImage->nHeight;

#if		GD_USE_IMAGE_FITTING
			/* フィッティング属性を設定する		*/
			fOldFit = GDSetFitImage(hDraw, (short)((GetStyle() & GW_STYLE_FIT_IMAGE)? TRUE: FALSE));
			grPhyInside = grInside;
			GRMapToScreenRect(hDraw, &grPhyInside);
			grOldFitRect = GDSetFitRect(hDraw, &grPhyInside);
#endif/*GD_USE_IMAGE_FITTING*/
			/* 外部から動的にピクチャデータが設定されているか否か確認する	*/
			/* 設定されていなければリソースデータを、設定されていればその	*/
			/* データを使用する												*/

			memcpy( &grImage, &grInside, sizeof(GRect) );
			GetImagePos( &ulHType, &ulVType );
			if( ulHType == GW_STYLE_GPIC_IMAGE_POS_LEFT )              //イメージ横位置は左寄せ
			{
				;
			}else if( ulHType == GW_STYLE_GPIC_IMAGE_POS_CENTER_H )    //イメージ横位置は中央
			{
				grImage.nXmin += ( iControlWidth - nImageWidth )/2;
			}else if( ulHType == GW_STYLE_GPIC_IMAGE_POS_RIGHT )       //イメージ横位置は右寄せ
			{
				grImage.nXmin += ( iControlWidth - nImageWidth );
			}

			if( ulVType == GW_STYLE_GPIC_IMAGE_POS_TOP )		   //イメージ縦位置は上寄せ
			{
				;
			}else if( ulVType == GW_STYLE_GPIC_IMAGE_POS_CENTER_V )//イメージ縦位置は中央
			{
				grImage.nYmin += ( iControlHeight - nImageHeight )/2; 
			}else if( ulVType == GW_STYLE_GPIC_IMAGE_POS_BOTTOM )  //イメージ縦位置は下寄せ
			{
				grImage.nYmin += ( iControlHeight - nImageHeight );
			}

			if( pDC->InceptClipRect( &grInside, &grOldClip ) == TRUE ){
				/* 
				 * 現在のクリッピング領域に対し、内部領域で
				 * 交わる矩形領域でクリッピングを実施する。
				 */
				if( m_pPictureData[m_ucStatus] == NULL ){
					/* 外部からの設定無しの場合 */
					GDDrawImageResource(
						hDraw, 
						m_pStatusDesign[m_ucStatus].usImageID, 
						grImage.nXmin, grImage.nYmin, 
						(short)(grImage.nXmax - grImage.nXmin + 1), 
						(short)(grImage.nYmax - grImage.nYmin + 1) );
				}else{
					/* 外部からの設定有りの場合	*/
					GDDrawImage(
						hDraw, 
						m_pPictureData[m_ucStatus], 
						grImage.nXmin, grImage.nYmin, 
						(short)(grImage.nXmax - grImage.nXmin + 1), 
						(short)(grImage.nYmax - grImage.nYmin + 1),
						0);
				}
				/* クリッピングを元に戻す */
				pDC->SetClipRect( &grOldClip );
			}
#if		GD_USE_IMAGE_FITTING
			/* フィッティング属性を旧値に復帰する	*/
			(void)GDSetFitImage(hDraw, fOldFit);
			(void)GDSetFitRect(hDraw, &grOldFitRect);
#endif/*GD_USE_IMAGE_FITTING*/
		}

#ifndef __GDELETE_PROP_CAPTION__
		/* キャプション文字列表示 */
#ifndef __GDELETE_PROP_BLINK__
		if( !( GetBlinkEnableStatus() == TRUE && GetBlinkType() == GCBLINK_CHANGE_VISIBLE_STRING && GetBlinkStatus() == GCBLINK_BLINK_ON ) ){
#endif//__GDELETE_PROP_BLINK__
			if( GetCaptionStatus() == TRUE 		/* キャプションが表示 		*/
						&& m_usStringID != 0 ){	/* 文字列リソースIDが0以外 	*/
				hFont = GDSetSimpleFontResource( hDraw, m_usFontID );/* 登録 */	
				GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
#ifndef __GDELETE_PROP_SCROLL__
				if( GetCaptionScrollStatus() != GCSCROLL_STATUS_STOP && ( m_gcsScroll.ucAction == GCSCROLL_ACTION_SCROLL || m_gcsScroll.ucAction == GCSCROLL_ACTION_END) ){ 
					GDDrawCaptionScrollString( hDraw, &grInside, 
											&m_gcCaption,GRCLoadString( m_usStringID ), m_gcsScroll.gcspProperty.ucStartPosition, m_gcsScroll.lScrollPosition ); /* 描画 */
				}else{
#endif//__GDELETE_PROP_SCROLL__
					GDDrawCaptionStringResource( hDraw, &grInside, 
											&m_gcCaption, m_usStringID );/* 描画 */
#ifndef __GDELETE_PROP_SCROLL__
				}
#endif//__GDELETE_PROP_SCROLL__
				GFReleaseFont( hFont );								 /* 開放 */
			}
#ifndef __GDELETE_PROP_BLINK__
		}
#endif//__GDELETE_PROP_BLINK__
#endif//__GDELETE_PROP_CAPTION__
	}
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
				GDDrawCaptionScrollString( hDraw, &grInside, 
										&gcCaption,GRCLoadString( m_usStringID ), m_gcsScroll.gcspProperty.ucStartPosition, m_gcsScroll.lScrollPosition ); /* 描画 */
			}else{
#endif//__GDELETE_PROP_SCROLL__
				GDDrawCaptionStringResource( hDraw, &grInside, 
										&gcCaption, m_usStringID ); /* 描画 */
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
			switch( m_ucDisplay ){
				case GPCTR_DISP_OVAL:	/* 丸形の場合 */
					GDDrawOval( hDraw, &grInside );
					break;
				case GPCTR_DISP_RECT:	/* 矩形の場合 */
				case GPCTR_DISP_IMAGE:	/* イメージの場合 */
					GDDrawRect( hDraw, &grInside );
					break;
				default:
					break;
			}
			GDSetDrawingMode( hDraw, GRASTER_OPERATION_REPLACE );
		}
	}
#endif//__GDELETE_PROP_BLINK__

}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	オブジェクトの状態設定
 *
 *	<parameter>		:	(i)unsigned char ucStatus;	:オブジェクトの状態設定
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCPictureオブジェクトの状態を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCPicture::SetStatus( unsigned char ucStatus )
{
#if 0
	unsigned char ucBeforeID;
#endif

#ifdef CHECK_PARAMETER
	if( ucStatus >= m_ucMaxStatus ){
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_ucStatus == ucStatus ){
		return;
	}
#endif
	
	/* 状態最大数より、設定値が大きい場合は無処理とする。*/
	if( ucStatus >= m_ucMaxStatus ){
		return;
	}

#if 0
	ucBeforeID = m_ucStatus;
	m_ucStatus = ucStatus;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, CheckBGEraseStatus( 0, &m_pStatusDesign[ucBeforeID], 0, &m_pStatusDesign[m_ucStatus] ) );
#else
	m_ucStatus = ucStatus;

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( GetVisibleStatus() == FALSE ){
		return;
	}

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, ConfirmBackDrawing() );
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
#endif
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
 *	<description>	:	GCPictureオブジェクトの状態を取得する。
 */
unsigned char GCPicture::GetStatus()
{
	return m_ucStatus;
}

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
short GCPicture::CheckBGEraseStatus( unsigned short usBeforeID, GDesign *pBefore, unsigned short usAfterID, GDesign *pAfter )
{
	// 2004.08.06 mod by ILC GEN2ALL-42 >>
	//if( GetDisplay() == GPCTR_DISP_IMAGE ){
	//	//if( pBefore->usImageID != 0 || pAfter->usImageID == 0 ){
	//	if( pBefore->usImageID != 0 && pAfter->usImageID == 0 ){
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
short GCPicture::IsCaptionOutOfBounds()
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
	gptSize = GDGetStringSize( hDraw, GRCLoadString( m_usStringID )  );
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
short GCPicture::IsCaptionScrollFinish()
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

	return nRet;
}
#endif//__GDELETE_PROP_SCROLL__
#endif//__GDELETE_PROP_CAPTION__

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ピクチャデータの設定
 *
 *	<parameter>		:	(i)unsigned char ucType;	
 *									:ピクチャデータを設定する状態
 *						(i)GImage *pPicutreData;	
 *									:ピクチャデータへのポインタ
 *
 *	<return>		:	前回使用していたピクチャデータへのポインタ
 *
 *	<description>	:	動的にピクチャデータを設定する。
 */
GImage *GCPicture::SetPictureData( 
							unsigned char ucStatus, 
							GImage *pPictureData )
{
	GImage *pPrevPictureData;	/* 直前のピクチャデータ		*/
	int fRefresh = 1;

#ifdef CHECK_PARAMETER
	if( ucStatus >= GPCTR_MAX_PICTUREDATA ){
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return NULL;
	}
#endif

	/* 直前のピクチャデータを保持 */
	pPrevPictureData = m_pPictureData[ucStatus];

	/* ピクチャデータを設定 */
	m_pPictureData[ucStatus] = pPictureData;

	/* 再描画要求を発行する/しないの確認処理 */

	/* 表示状態がイメージでないとき再描画要求を発行しない */
	if( fRefresh ){ 
		if( GetDisplay() != GPCTR_DISP_IMAGE ){
			fRefresh = 0;
		}
	}

	/* 設定したものが表示中でないのとき再描画要求を発行しない */
	if( fRefresh ){ 
		if( ucStatus != m_ucStatus ){
			fRefresh = 0;
		}
	}

	/* 設定する前と後の両方ともがNULLのとき再描画要求を発行しない */
	if( fRefresh ){
		if( pPrevPictureData == NULL && m_pPictureData[ucStatus] == NULL ){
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
 *	<summary>		:	背景描画の必要性確認
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	背景描画の状態
 *							GW_REFRESH_BGERASE:背景描画必要
 *							GW_REFRESH_BGNOERASE:背景描画不要
 *
 *	<description>	:	現在の状態における背景描画の必要有無を返す
 *						1.61('05.11.10)	H.Matsuo
 *							- コントロールのタイプがイメージで且つ
 *							　イメージに透過色設定がされている場合は
 *							　コントロールの背景から描画しなおすようにした
 *							- 表示状態がイメージか否かの判定に用いる定義が
 *							　間違えていたため修正
 */
short GCPicture::ConfirmBackDrawing()
{
	GDesign *pStyle;	/* 表示予定のデザイン		*/
	GImage	*pResImage;	/* 表示予定のピクチャデータ */
	GRect grClient;
	GRect grInside;
#if		(GD_USE_IMAGE_TRANS != 0)
	short nType;		/* イメージのタイプ */
#endif/*(GD_USE_IMAGE_TRANS != 0)*/

	pStyle = &m_pStatusDesign[m_ucStatus];

#if		(GD_USE_IMAGE_TRANS != 0)
	/* 表示状態がイメージか? */
	if( GetDisplay() == GPCTR_DISP_IMAGE ){
		/* イメージがないか？ */
		if( pStyle->usImageID == 0){
			/* 塗潰しパターンがNO_DRAW以外の場合は背景描画不要 */
			if(  pStyle->gbBrush.nFillPattern != NO_DRAW ){
				return GW_REFRESH_BGNOERASE;
			}else{
				return GW_REFRESH_BGERASE;
			}
		}

		/* 現在の表示デザインを取得 */
		pResImage = m_pPictureData[m_ucStatus];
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
	if(  pStyle->gbBrush.nFillPattern != NO_DRAW ){
		return GW_REFRESH_BGNOERASE;
	}

	/* 表示状態がイメージでない場合は背景描画必要 */
	if( GetDisplay() != GPCTR_DISP_IMAGE ){
		return GW_REFRESH_BGERASE;
	}

	/* 現在の表示デザインを取得 */
	pResImage = m_pPictureData[m_ucStatus];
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
 *	<histroy>		:  2.00 [ILCD] shengst 関数作成		
 *
 *	<summary>		:	イメージ横位置/縦位置を設定
 *
 *	<parameter>		:	(i)*ulHPos;	
 *									:イメージ横位置を設定
 *						(i)*ulVPos;	
 *									:イメージ縦位置を設定
 *
 *	<return>		:	イメージ横位置/縦位置を設定
 *
 *	<description>	:	イメージ横位置/縦位置を設定。
 */
void GCPicture::SetImagePos( unsigned long ulHPos, unsigned long ulVPos )
{
	unsigned long ulStyle = m_ulStyle;
	switch (ulHPos)
	{
	case GW_STYLE_GPIC_IMAGE_POS_CENTER_H:
		ulStyle = ( ~GW_HPOS_OFFSET & ulStyle ) | GW_STYLE_GPIC_IMAGE_POS_CENTER_H;
		break;
	case GW_STYLE_GPIC_IMAGE_POS_RIGHT:
		ulStyle = ( ~GW_HPOS_OFFSET & ulStyle ) | GW_STYLE_GPIC_IMAGE_POS_RIGHT;
		break;
	case GW_STYLE_GPIC_IMAGE_POS_LEFT:
	default:
		ulStyle = ( ~GW_HPOS_OFFSET & ulStyle ) | GW_STYLE_GPIC_IMAGE_POS_LEFT;
		break;
	}
	switch (ulVPos)
	{
	case GW_STYLE_GPIC_IMAGE_POS_CENTER_V:
		ulStyle = ( ~GW_VPOS_OFFSET & ulStyle ) | GW_STYLE_GPIC_IMAGE_POS_CENTER_V;
		break;
	case GW_STYLE_GPIC_IMAGE_POS_BOTTOM:
		ulStyle = ( ~GW_VPOS_OFFSET & ulStyle ) | GW_STYLE_GPIC_IMAGE_POS_BOTTOM;
		break;
	case GW_STYLE_GPIC_IMAGE_POS_TOP:
	default:
		ulStyle = ( ~GW_VPOS_OFFSET & ulStyle ) | GW_STYLE_GPIC_IMAGE_POS_TOP;
		break;

	}
	m_ulStyle = ulStyle;

	AddRefreshRect( NULL, ConfirmBackDrawing() );
}

/*
 *	<histroy>		:  2.00 [ILCD] shengst 関数作成			
 *
 *	<summary>		:	イメージ横位置/縦位置を取得
 *
 *	<parameter>		:	(i)*ulHPos;	
 *									:イメージ横位置を取得
 *						(i)*ulVPos;	
 *									:イメージ縦位置を取得
 *
 *	<return>		:	イメージ横位置の値　イメージ縦位置
 *
 *	<description>	:	イメージ横位置/縦位置を設定。
 */
void GCPicture::GetImagePos( unsigned long *ulHPos, unsigned long *ulVPos )
{
	unsigned long ulHPosType = m_ulStyle;
	unsigned long ulVPosType = m_ulStyle;
	ulHPosType &= GW_HPOS_OFFSET;
	ulVPosType &= GW_VPOS_OFFSET;
	*ulHPos = ulHPosType;
	*ulVPos = ulVPosType;
}