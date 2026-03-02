#include "gclabel.hpp"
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
 *						オブジェクトの種類の設定およびラベルコントロールの
 *						各メンバ変数の初期化を行う。
 */
GCLabel::GCLabel()
{
	m_usType = GLABEL;

	m_usFontID		= 0;
	m_usStringID	= 0;

	GDMZeroClear( &m_gcCaption, sizeof(GCaption));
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
GCLabel::~GCLabel()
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
 *						GCLabelでは無処理となる。
 *						
 *						汎用イベントの振分処理は、
 *						GCDefMsg( message, method )
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassMP( GCLabel )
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
 *						GCLabelでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GCDefCBMsg( message, id, method )
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassCBMP( GCLabel )
GCEndClassCBMP();

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォントリソースID設定
 *
 *	<parameter>		:	(i)unsigned short usID;	:フォントリソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	フォントのリソースIDを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCLabel::SetFontID( unsigned short usID )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_usFontID == usID ){
		return;
	}
#endif
	m_usFontID = usID;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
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
unsigned short GCLabel::GetFontID()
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
void GCLabel::SetStringID( unsigned short usID )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_usStringID == usID ){
		return;
	}
#endif
	m_usStringID = usID;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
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
unsigned short GCLabel::GetStringID()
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
void GCLabel::SetCaption( GCaption *pCaption  )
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
GCaption *GCLabel::GetCaption()
{
	return &m_gcCaption;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GLabelProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGCLabelオブジェクトの設定とし
 *						て取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGLabelProperty*にキャストしている。
 *						引数にはGLabelProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCLabel::ImportProperty( const GBaseWindowProperty *pImport )
{
	GLabelProperty *pProperty;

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

	/* GLabelPropertyにキャスト */
	pProperty = (GLabelProperty*)pImport;

	m_usFontID = pProperty->usFontID;		/* 文字列リソース 		*/
	m_usStringID = pProperty->usStringID;	/* フォントリソース 	*/
	memcpy( &m_gcCaption, &pProperty->gcCaption, sizeof(GCaption) );
											/* キャプション情報 	*/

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
 *											 GLabelProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCLabelオブジェクトの設定をプロパティ構造体に
 *						排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGLabelProperty*にキャストしている。
 *						引数にはGLabelProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCLabel::ExportProperty( GBaseWindowProperty *pExport )
{	
	GLabelProperty *pProperty;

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

	/* GLabelPropertyにキャスト */
	pProperty = (GLabelProperty*)pExport;

	pProperty->usFontID = m_usFontID;		/* 文字列リソース 		*/
	pProperty->usStringID = m_usStringID;	/* フォントリソース 	*/
	memcpy( &pProperty->gcCaption, &m_gcCaption, sizeof(GCaption) );
											/* キャプション情報 	*/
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
 *	<description>	:	GCLabelオブジェクトのクライアント領域の描画処理を行う。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCLabel::DrawControl( GCWDC *pDC )
{
	GCaption gcCaption;
	GRect grClient;		/* クライアント矩形 		*/
	HGFONT hFont;		/* フォントハンドル			*/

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

	/* キャプション文字列表示 */
#ifndef __GDELETE_PROP_BLINK__
	if( !( GetBlinkEnableStatus() == TRUE && GetBlinkType() == GCBLINK_CHANGE_VISIBLE_STRING && GetBlinkStatus() == GCBLINK_BLINK_ON ) ){
#endif//__GDELETE_PROP_BLINK__
		if( GetCaptionStatus() == TRUE 			/* キャプションが表示 		*/
					&& m_usStringID != 0  ){	/* 文字列リソースIDが0以外 	*/
			hFont = GDSetSimpleFontResource( hDraw, m_usFontID );	/* 登録 */	
			GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
#ifndef __GDELETE_PROP_SCROLL__
			if( GetCaptionScrollStatus() != GCSCROLL_STATUS_STOP && ( m_gcsScroll.ucAction == GCSCROLL_ACTION_SCROLL || m_gcsScroll.ucAction == GCSCROLL_ACTION_END) ){ 
				GDDrawCaptionScrollString( hDraw, &grClient, 
									&m_gcCaption,GRCLoadString( m_usStringID ), m_gcsScroll.gcspProperty.ucStartPosition, m_gcsScroll.lScrollPosition ); /* 描画 */
			}else{
#endif//__GDELETE_PROP_SCROLL__
				GDDrawCaptionStringResource( hDraw, &grClient, 
										&m_gcCaption, m_usStringID );	/* 描画 */
#ifndef __GDELETE_PROP_SCROLL__
			}
#endif//__GDELETE_PROP_SCROLL__
			GFReleaseFont( hFont );									/* 開放 */
		}
#ifndef __GDELETE_PROP_BLINK__
	}
#endif//__GDELETE_PROP_BLINK__

#ifndef __GDELETE_PROP_BLINK__
	if( GetBlinkEnableStatus() == TRUE && GetBlinkStatus() == GCBLINK_BLINK_ON ){
		if( GetBlinkType() == GCBLINK_CHANGE_STRING_COLOR ){
			hFont = GDSetSimpleFontResource( hDraw, m_usFontID ); /* 登録 */
			GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
			gcCaption = m_gcCaption;
			gcCaption.gcColor = GCBGetCaptionBlinkColor( &m_gcbBlink );
#ifndef __GDELETE_PROP_SCROLL__
			if( GetCaptionScrollStatus() != GCSCROLL_STATUS_STOP && ( m_gcsScroll.ucAction == GCSCROLL_ACTION_SCROLL || m_gcsScroll.ucAction == GCSCROLL_ACTION_END) ){ 
				GDDrawCaptionScrollString( hDraw, &grClient, 
									&gcCaption,GRCLoadString( m_usStringID ), m_gcsScroll.gcspProperty.ucStartPosition, m_gcsScroll.lScrollPosition ); /* 描画 */
			}else{
#endif//__GDELETE_PROP_SCROLL__
				GDDrawCaptionStringResource( hDraw, &grClient, 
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
			GDDrawRect( hDraw, &grClient );
			GDSetDrawingMode( hDraw, GRASTER_OPERATION_REPLACE );
		}
	}
#endif//__GDELETE_PROP_BLINK__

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
short GCLabel::IsCaptionOutOfBounds()
{
	short nRet = FALSE;
	HGFONT hFont;		/* フォントハンドル			*/
	GCWDC *pDC;
	HGDRAW hDraw;
	GRect grClient;
	GPoint gptSize;

	pDC = GCWGetScreen()->GetWDC();

	hDraw = pDC->GetHGDRAW();
	hFont = GDSetSimpleFontResource( hDraw, m_usFontID ); /* 登録 */

	GetClientRect(&grClient);
	gptSize = GDGetStringSize( hDraw, GRCLoadString( m_usStringID )  );
	if( grClient.nXmax - grClient.nXmin + 1 - (m_gcCaption.nLeftMargin + m_gcCaption.nRightMargin)  < gptSize.nX ){
		nRet = TRUE;
	}
	if( grClient.nYmax - grClient.nYmin + 1 - (m_gcCaption.nTopMargin + m_gcCaption.nBottomMargin) < gptSize.nY ){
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
short GCLabel::IsCaptionScrollFinish()
{
	short nRet = FALSE;
	HGFONT hFont;		/* フォントハンドル			*/
	GCWDC *pDC;
	HGDRAW hDraw;
	GRect grClient;
	short nStringWidth,nAreaWidth;

	if( m_gcsScroll.ucAction == GCSCROLL_ACTION_STOP ){
		return TRUE;
	}

	pDC = GCWGetScreen()->GetWDC();

	hDraw = pDC->GetHGDRAW();
	hFont = GDSetSimpleFontResource( hDraw, m_usFontID ); /* 登録 */

	GetClientRect(&grClient);
	nStringWidth = GDGetStringWidth( hDraw, GRCLoadString( m_usStringID )  );
	nAreaWidth = (short)((grClient.nXmax - grClient.nXmin + 1) - ( m_gcCaption.nLeftMargin + m_gcCaption.nRightMargin ));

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
