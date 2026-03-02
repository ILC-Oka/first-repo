#include "gcstatictext.hpp"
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
GCStaticText::GCStaticText()
{
	m_usType = GSTATICTEXT;

	m_usFontID		= 0;
	m_usStringID	= 0;

	GDMZeroClear( &m_gcCaption, sizeof(GCaption));

#ifndef __GDELETE_PROP_BORDER__
	m_usBorderID	= 0;							/* 立体枠 */
#endif//__GDELETE_PROP_BORDER__
	m_nBackGroundPattern = 0;						/* 背景色パターン */
	m_gcBackColor = 0;								/* 背景色 */

	m_pString = NULL;								/* 表示文字列バッファ */
	m_ulLimitLength = 0;							/* 文字列長 */
	m_ucLineDisplayMode = LINE_DISPLAY_MODE_NOUSE;	/* 折り返し情報 */
	m_usLeading = 0;								/* 行間ピッチ初期値設定 */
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
GCStaticText::~GCStaticText()
{
	/* 文字列バッファのメモリ解放 */
	if( m_pString != NULL ){
		GMMemoryFree( m_ucMemorySpaceType, m_ucMemorySpacePlane, m_pString );
	}
}


/*
 *	<histroy>		:  1.00    関数作成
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
 *						GCStaticTextでは無処理となる。
 *						
 *						汎用イベントの振分処理は、
 *						GCDefMsg( message, method )
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassMP( GCStaticText )
GCInheritMP( GCControl )

/*
 *	<histroy>		:  1.00          関数作成		（2002/07/27)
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
 *						GCStaticTextでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GCDefCBMsg( message, id, method )
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassCBMP( GCStaticText )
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
void GCStaticText::SetFontID( unsigned short usID )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_usFontID == usID ){
		return;
	}
#endif
	m_usFontID = usID;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, CheckBGEraseStatus( CheckStyle() ));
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
unsigned short GCStaticText::GetFontID()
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
void GCStaticText::SetStringID( unsigned short usID )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	/* 指定文字列リソースIDが現在のIDと同一で、表示文字列バッファもNULLの場合は再描画しない */
	if( (m_usStringID == usID) && (m_pString == NULL)){
		return;
	}
#endif

	/* 文字列リソースID登録 */
	m_usStringID = usID;
	/* 文字列描画時にpStringに文字列がある場合はそちらを優先するため、pStringにNULLを代入 */
	m_pString = NULL;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, CheckBGEraseStatus( CheckStyle() ));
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
unsigned short GCStaticText::GetStringID()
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
void GCStaticText::SetCaption( GCaption *pCaption  )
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
	AddRefreshRect( NULL, CheckBGEraseStatus( CheckStyle() ));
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
GCaption *GCStaticText::GetCaption()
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
 *											 GStaticProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGCStaticTextオブジェクトの設定とし
 *						て取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGStaticProperty*にキャストしている。
 *						引数にはGStaticProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCStaticText::ImportProperty( const GBaseWindowProperty *pImport )
{
	GStaticTextProperty *pProperty;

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

	/* GStaticPropertyにキャスト */
	pProperty = (GStaticTextProperty*)pImport;

	m_usFontID = pProperty->usFontID;		/* フォントリソース */
	m_usStringID = pProperty->usStringID;	/* 文字列リソース 	*/
	memcpy( &m_gcCaption, &pProperty->gcCaption, sizeof(GCaption) );
											/* キャプション情報 	*/
	m_ucLineDisplayMode = pProperty->ucLineDisplayMode;		/* 折返しフラグ */
	m_usLeading = pProperty->usLeading;						/* 行間ピッチ */
	m_nBackGroundPattern = pProperty->nBackGroundPattern;	/* 背景色パターン */
	m_gcBackColor = pProperty->gcBackColor;					/* 背景色 */

#ifndef __GDELETE_PROP_BORDER__
	m_usBorderID = pProperty->usBorderID;					/* 立体枠 */
#endif//__GDELETE_PROP_BORDER__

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
 *											 GStaticProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCStaticTextオブジェクトの設定をプロパティ構造体に
 *						排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGStaticProperty*にキャストしている。
 *						引数にはGStaticProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCStaticText::ExportProperty( GBaseWindowProperty *pExport )
{	
	GStaticTextProperty *pProperty;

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

	/* GStaticTextPropertyにキャスト */
	pProperty = (GStaticTextProperty*)pExport;

	pProperty->usFontID = m_usFontID;		/* 文字列リソース 		*/
	pProperty->usStringID = m_usStringID;	/* フォントリソース 	*/
	memcpy( &pProperty->gcCaption, &m_gcCaption, sizeof(GCaption) );
											/* キャプション情報 	*/

	pProperty->ucLineDisplayMode = m_ucLineDisplayMode;	/* 折返しフラグ */
	pProperty->usLeading = m_usLeading;					/* 行間ピッチ */
	pProperty->nBackGroundPattern = m_nBackGroundPattern;	/* 背景色パターン */
	pProperty->gcBackColor = m_gcBackColor; 			/* 背景色 */

#ifndef __GDELETE_PROP_BORDER__
	pProperty->usBorderID = m_usBorderID;				/* 立体枠 */
#endif//__GDELETE_PROP_BORDER__

#ifndef __GDELETE_PROP_SCROLL__
	pProperty->gcspProperty = m_gcsScroll.gcspProperty;
#endif//__GDELETE_PROP_SCROLL__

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
 *	<description>	:	GCStaticTextオブジェクトのクライアント領域の描画処理を行う。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCStaticText::DrawControl( GCWDC *pDC )
{
	GCaption gcCaption;
	GRect grClient;		/* クライアント矩形 		*/
	GRect grInside;
	short fBorder;
	GColor gcStyle;
	HGFONT hFont;		/* フォントハンドル			*/
	unsigned short usOrgLeading;
	GTCHAR *pString;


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

	/* 行間ピッチ保存 */
	usOrgLeading = GDGetTextLeading( hDraw );

	/* 行間ピッチ設定 */
	GDSetTextLeading( hDraw, m_usLeading );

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


	/* キャプション文字列表示 */

	/* 文字列の設定 */
	if( m_pString == NULL ) {
		pString = GRCLoadString( m_usStringID );
	}else{
		pString = m_pString;
	}

#ifndef __GDELETE_PROP_BLINK__
	if( !( GetBlinkEnableStatus() == TRUE && GetBlinkType() == GCBLINK_CHANGE_VISIBLE_STRING && GetBlinkStatus() == GCBLINK_BLINK_ON ) ){
#endif//__GDELETE_PROP_BLINK__
		if( GetCaptionStatus() == TRUE 			/* キャプションが表示 		*/
					/* && m_usStringID != 0  ){	 */ /* 文字列リソースIDが0以外 	*/
					&& pString != NULL  ){	/* 文字列リソースIDが0以外 	*/
			hFont = GDSetSimpleFontResource( hDraw, m_usFontID );	/* 登録 */	
			GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
#ifndef __GDELETE_PROP_SCROLL__
			if( GetCaptionScrollStatus() != GCSCROLL_STATUS_STOP && ( m_gcsScroll.ucAction == GCSCROLL_ACTION_SCROLL || m_gcsScroll.ucAction == GCSCROLL_ACTION_END) ){ 
				/* GDDrawCaptionScrollString( hDraw, &grClient, 
									&m_gcCaption,GRCLoadString( m_usStringID ), m_gcsScroll.gcspProperty.ucStartPosition, m_gcsScroll.lScrollPosition );*/ /* 描画 */
				/* 内接矩形 */
				GDDrawCaptionScrollString( hDraw, &grInside, 
									&m_gcCaption, pString, m_gcsScroll.gcspProperty.ucStartPosition, m_gcsScroll.lScrollPosition ); /* 描画 */
			}else{
#endif//__GDELETE_PROP_SCROLL__
				/* GDDrawCaptionStringResource( hDraw, &grClient, 
										&m_gcCaption, m_usStringID ); */	/* 描画 */
				/* 内接矩形 */
				if( m_ucLineDisplayMode == LINE_DISPLAY_MODE_NOUSE ){
					/* 折り返しなし */
					GDDrawCaptionString( hDraw, &grInside, &m_gcCaption, pString );	/* 描画 */
				}else{
					/* 折り返しあり */
					GDDrawCaptionStringLineDispMode( hDraw, &grInside, &m_gcCaption, pString );	/* 描画 */
				}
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
				/* GDDrawCaptionScrollString( hDraw, &grClient, 
									&gcCaption,GRCLoadString( m_usStringID ), m_gcsScroll.gcspProperty.ucStartPosition, m_gcsScroll.lScrollPosition ); */ /* 描画 */
				/* 内接矩形 */
				GDDrawCaptionScrollString( hDraw, &grInside, 
									&gcCaption, pString, m_gcsScroll.gcspProperty.ucStartPosition, m_gcsScroll.lScrollPosition ); /* 描画 */
			}else{
#endif//__GDELETE_PROP_SCROLL__
				/* GDDrawCaptionStringResource( hDraw, &grClient, 
										&gcCaption, m_usStringID ); */ /* 描画 */
				/* 内接矩形 */
				if( m_ucLineDisplayMode == LINE_DISPLAY_MODE_NOUSE ){
					/* 折り返しなし */
					GDDrawCaptionString( hDraw, &grInside, &gcCaption, pString ); /* 描画 */
				}else{
					/* 折り返しあり */
					GDDrawCaptionStringLineDispMode( hDraw, &grInside, &gcCaption, pString ); /* 描画 */
				}

#ifndef __GDELETE_PROP_SCROLL__
			}
#endif//__GDELETE_PROP_SCROLL__
			GDSetDrawingMode( hDraw, GRASTER_OPERATION_REPLACE );
			GFReleaseFont( hFont );								  /* 開放 */
		}else if( GetBlinkType() == GCBLINK_CHANGE_WHOLE_COLOR ){
			GDSetDrawingMode( hDraw, GRASTER_OPERATION_XOR );
			GDSetPenColor( hDraw, NO_DRAW_COLOR );				/* 外周線なし 		*/
			GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, GCBGetCaptionBlinkColor( &m_gcbBlink ) );	/* 塗潰しブラシ設定	*/
			/* GDDrawRect( hDraw, &grClient ); */
			/* 内接矩形 */
			GDDrawRect( hDraw, &grInside );
			GDSetDrawingMode( hDraw, GRASTER_OPERATION_REPLACE );
		}
	}
#endif//__GDELETE_PROP_BLINK__

	/* 行間ピッチ復元 */
	GDSetTextLeading( hDraw, usOrgLeading );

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
short GCStaticText::IsCaptionOutOfBounds()
{
	short nRet = FALSE;
	HGFONT hFont;		/* フォントハンドル			*/
	GCWDC *pDC;
	HGDRAW hDraw;
	GRect grClient;
	GPoint gptSize;
	GTCHAR *pString;

	pDC = GCWGetScreen()->GetWDC();

	hDraw = pDC->GetHGDRAW();
	hFont = GDSetSimpleFontResource( hDraw, m_usFontID ); /* 登録 */

	/* 文字列の設定 */
	if( m_pString == NULL ) {
		pString = GRCLoadString( m_usStringID );
	}else{
		pString = m_pString;
	}

	GetClientRect(&grClient);
	//gptSize = GDGetStringSize( hDraw, GRCLoadString( m_usStringID )  );
	gptSize = GDGetStringSize( hDraw, pString );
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
short GCStaticText::IsCaptionScrollFinish()
{
	short nRet = FALSE;
	HGFONT hFont;		/* フォントハンドル			*/
	GCWDC *pDC;
	HGDRAW hDraw;
	GRect grClient;
	short nStringWidth,nAreaWidth;
	GTCHAR *pString;

	if( m_gcsScroll.ucAction == GCSCROLL_ACTION_STOP ){
		return TRUE;
	}

	pDC = GCWGetScreen()->GetWDC();

	hDraw = pDC->GetHGDRAW();
	hFont = GDSetSimpleFontResource( hDraw, m_usFontID ); /* 登録 */

	/* 文字列の設定 */
	if( m_pString == NULL ) {
		pString = GRCLoadString( m_usStringID );
	}else{
		pString = m_pString;
	}

	GetClientRect(&grClient);
	//nStringWidth = GDGetStringWidth( hDraw, GRCLoadString( m_usStringID )  );
	nStringWidth = GDGetStringWidth( hDraw, pString );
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


#ifndef __GDELETE_PROP_BORDER__
/*
 *	<histroy>		:  1.00          関数作成		（2002/07/27)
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
void GCStaticText::SetBorderID( unsigned short usID )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_usBorderID == usID ){
		return;
	}
#endif
	m_usBorderID = usID;
	
	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, CheckBGEraseStatus( CheckStyle() ));
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
}

/*
 *	<histroy>		:  1.00          関数作成		（2002/07/27)
 *
 *	<summary>		:	立体枠リソースID取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	立体枠リソースID
 *
 *	<description>	:	立体枠のリソースID設定を取得する。
 */
unsigned short GCStaticText::GetBorderID()
{
	return m_usBorderID;
}
#endif//__GDELETE_PROP_BORDER__


/*
 *	<histroy>		:  1.00          関数作成		（2002/07/27)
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
void GCStaticText::SetBackColor( GColor gcColor )
{
	GColor gcAfter;

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_gcBackColor == gcColor ){
		return;
	}
#endif
	m_gcBackColor = gcColor;
	gcAfter = CheckStyle();
	
	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, CheckBGEraseStatus( gcAfter ));
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
}


/*
 *	<histroy>		:  1.00          関数作成		（2002/07/27)
 *
 *	<summary>		:	通常時背景色取得
 *
 *	<parameter>		:	な
 *
 *	<return>		:	通常時背景色の色コード
 *
 *	<description>	:	通常時背景色を取得する。
 */
GColor GCStaticText::GetBackColor()
{
	return m_gcBackColor;
}


/*
 *	<histroy>		:  1.00          関数作成		（2002/07/27)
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
short GCStaticText::SetString( const GTCHAR *pString )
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
	if( m_pString != NULL) {
		if( _gtscmp( pString, m_pString ) == 0 ){
			return TRUE;
		}
	}
#endif

	/* 文字列バッファのメモリ解放 */
	if( m_pString != NULL ) {
		GMMemoryFree( m_ucMemorySpaceType, m_ucMemorySpacePlane, m_pString );
	}

	/* 表示文字列長の取得 */
	lCount = _gtslen( pString );

	/* 表示文字列領域を確保する */
	m_pString = (GTCHAR*)GMMemoryAlloc( m_ucMemorySpaceType, m_ucMemorySpacePlane, sizeof(GTCHAR) * ( lCount + 1) );
	GDMZeroClear( m_pString, (lCount + 1)*sizeof(GTCHAR) );

	/* 文字列をコピーする */
	memcpy( m_pString, pString, lCount*sizeof(GTCHAR) );

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, CheckBGEraseStatus( CheckStyle() ));
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();

	return TRUE;
}


/*
 *	<histroy>		:  1.00          関数作成		（2002/07/27)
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
short GCStaticText::GetString( GTCHAR *pString, long lMaxCount )
{
	long lCount;
	GTCHAR *pWork;

#ifdef CHECK_PARAMETER
	if (pString == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	if( pString == NULL ) return FALSE;

	/* コピー元文字列を決定する */
	if( m_pString == NULL ) {
		/* リソース文字列を表示中 */
		pWork = GRCLoadString( m_usStringID );
	} else {
		/* pStringの文字列を表示中 */
		pWork = m_pString;
	}

	lCount = _gtslen( pWork );
	if( lCount + 1 > lMaxCount ){
		memcpy( pString, pWork, lMaxCount*sizeof(GTCHAR) );
	} else {
		memcpy( pString, pWork, (lCount + 1)*sizeof(GTCHAR) );
	}

	return TRUE;
}


/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	文字バッファを設定する
 *
 *	<parameter>		:	(i)unsigned long ulBufferSize : バッファサイズ
 *                  :	(i)GTCHAR *pStringBuffer: 文字列バッファ 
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
short GCStaticText::SetStringBuffer( unsigned long ulBufferSize, GTCHAR *pStringBuffer )
{
	GTCHAR *pBuffer;

	/* バッファが指定してあるか */
	if( pStringBuffer == NULL ){
		/* 指定無し */
		/* メモリ確保 */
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
		GDMZeroClear( pBuffer, sizeof(GTCHAR) * (ulBufferSize+1) );
	}else{
		/* 指定あり */
		pBuffer = pStringBuffer;
	}

	/* 既存のメモリ領域を解放 */
	if( m_pString != NULL ){
		GMMemoryFree( m_ucMemorySpaceType, m_ucMemorySpacePlane, m_pString );
	}

	/* バッファ設定 */
	m_pString = pBuffer;

	/* 最大文字列設定 */
	m_ulLimitLength = ulBufferSize;
	
	return TRUE;
}


/*
 *	<histroy>		:  1.00          関数作成		（2002/07/27)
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
GTCHAR* GCStaticText::GetStringBuffer( unsigned long *ulBufferSize )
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
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	文字色設定
 *
 *	<parameter>		:	(i)GColor : 文字色
 *
 *	<return>		:	なし
 *
 *	<description>	:	文字色を設定する
 */
void GCStaticText::SetTextColor( GColor gcTextColor )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_gcCaption.gcColor == gcTextColor ){
		return;
	}
#endif

	m_gcCaption.gcColor = gcTextColor;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, CheckBGEraseStatus( CheckStyle() ));
	/* アニメーション用キャッシュバッファクリア	*/
	CleanImageData();
}


/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	文字色取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	文字色
 *
 *	<description>	:	文字色を取得する。
 */
GColor GCStaticText::GetTextColor()
{
	return m_gcCaption.gcColor;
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
 *	<description>	:	背景色の塗り潰し状態を取得する。
 *						対応する塗り潰し状態はNO_DRAW,FILL_BACK_COLOR
 */
short GCStaticText::GetBackGroundPattern()
{
	return m_nBackGroundPattern;
}

/*
 *	<histroy>		:  1.00          関数作成
 *
 *	<summary>		:	オブジェクトの状態色確認
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	オブジェクトの状態色
 *
 *	<description>	:	GCStaticTextオブジェクトの状態色を確認する。
 */
GColor GCStaticText::CheckStyle()
{
	if( GetBackGroundPattern() == NO_DRAW ){
		/* 背景色なし */
		return NO_DRAW_COLOR;
	}

	return m_gcBackColor;
}


/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	背景描画判定処理
 *
 *	<parameter>		:	(i)GColor ucAfterColor;		:変更後の背景色
 *
 *	<return>		:	再描画の状態:
 *							GW_REFRESH_BGNOERASE:背景の描画の必要なし
 *							GW_REFRESH_BGERASE:背景の描画の必要あり
 *
 *	<description>	:	背景色の変化から背景の再描画状態を取得する。
 */
short GCStaticText::CheckBGEraseStatus( GColor ucAfterColor )
{
	if( ucAfterColor == -1 ){
		return GW_REFRESH_BGERASE;
	}
	return GW_REFRESH_BGNOERASE;
}


/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	オブジェクトの枠状態確認
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	オブジェクトの表示状態
 *							FALSE	:OFF状態
 *							TRUE	:ON状態
 *
 *	<description>	:	GCStaticTextオブジェクトの枠状態を確認する。
 *						現時点では常時FALSE。
 */
short GCStaticText::CheckBorder()
{
	short fBorder = FALSE;
	return fBorder;
}


/*
 *	<histroy>		:  1.60('05.06.06)		- 関数作成
 *
 *	<summary>		:	行間ピッチ設定
 *
 *	<parameter>		:	(i) unsigned short Leading;	: 行間ピッチ(0～32)[ピクセル]
 *
 *	<return>		:	なし
 *
 *	<description>	:	行間ピッチを設定する
 *						設定された行間ピッチはオブジェクト内のメンバ変数usLeadingに保持され、
 *						描画(DrawControl)時に、GDSetTextLeadingを使用してGDrawに設定される
 *
 */
void GCStaticText::SetLeading( unsigned short usLeading )
{
	// 引数チェック
	if(usLeading >= 33) {
		return;
	}

	m_usLeading = usLeading;
}


/*
 *	<histroy>		:  1.60('05.06.06)		- 関数作成
 *
 *	<summary>		:	行間ピッチ取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	行間ピッチ(0～)[ピクセル]
 *
 *	<description>	:	設定されている行間ピッチを返す
 *
 */
unsigned short GCStaticText::GetLeading( void )
{
	return m_usLeading;
}


