#include "gccachetext.hpp"
#include "gcpanel.hpp"
#include "gcscreen.hpp"
#include "gprivate.h"


extern "C" unsigned long ulMaxStringResource;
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
GCCacheText::GCCacheText()
{
	m_usType = GCACHETEXT;
	m_usCacheType = GCACHETEXT_MODE_NONE;
	m_ulLimitLength	= 0;
	m_gcColor = 0;
	m_usStringID = 0;
	m_usFontID = 0;
	m_pString = NULL;
	m_usCacheStatus = TRUE;
	memset( &m_gcCacheMng, 0, sizeof(GCacheTextManager) );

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
GCCacheText::~GCCacheText()
{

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
GCClassMP( GCCacheText )
GCInheritMP( GCControl )

/*
 *	<histroy>		:  1.00          関数作成		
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
GCClassCBMP( GCCacheText )
GCEndClassCBMP();

/*
 *	<histroy>		:  1.00    Y.Kumano      関数作成		
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GCacheTextProperty*をキャストして
 *											 渡すこと。
 *						
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGCacheTextオブジェクトの設定として
 *						取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGCacheTextProperty*にキャストしている。
 *						引数にはGCacheTextProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCCacheText::ImportProperty( const GBaseWindowProperty *pImport )
{
	GCPanel *pPanel;
	GCacheTextProperty *pProperty;
	unsigned char ucType,ucPlane;

#ifdef CHECK_PARAMETER
	if (pImport == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	/* 親クラスのImportPropertyを呼び出し、親クラスのメンバを設定 */
	if( GCControl::ImportProperty( pImport ) == FALSE ){
		return FALSE;
	}

	pProperty = (GCacheTextProperty*)pImport;
	
	m_usCacheType = (unsigned short)pProperty->ulCacheType;
	m_ulLimitLength = pProperty->ulLimitLength;
	m_gcColor = pProperty->gcColor;
	m_usStringID = pProperty->usStringID;
	m_usFontID = pProperty->usFontID;

	/* 最大文字数に応じた作業用領域を確保する */
	GCWGetScreen()->GetMemorySpace(&ucType, &ucPlane );
	
	//GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	m_pString = (GTCHAR*)GMMemoryAlloc( ucType, ucPlane, sizeof(GTCHAR) * (pProperty->ulLimitLength + 1) );
	if( m_pString == NULL){
		return FALSE;
	}

	/*表示用文字列を初期化*/
	if( m_usStringID!=0 ){
		SetStringAndID( GRCLoadString( m_usStringID ), m_usStringID);
	}else{
		m_pString[0] = '\0';
	}

	/* フラグ情報の初期化 */
	m_usIsScrollFinished = FALSE;
	m_usIsRefreshCache = FALSE;

	/* キャッシュモード判定 */
	if( m_usCacheType == GCACHETEXT_MODE_NONE ) {
		/* キャッシュ無し */
		m_usCacheStatus = FALSE;
	} else {
		/* キャッシュ有り */
		m_usCacheStatus = TRUE;
	}

	/* フォントハンドラの取得 */
//	pgsFont = GRCLoadFont(((GCacheText*)pSelf)->usFontID );
	CreateFontCacheManager( );

//#ifndef __GDELETE_PROP_SCROLL__
	m_gcsScroll.gcspProperty = pProperty->gcspProperty;
//#endif//__GDELETE_PROP_SCROLL__

#ifndef __GCONTROL_OPTIMIZE__
	GCBSetCaptionBlinkProperty( &m_gcbBlink,  &pProperty->gcbpProperty );

	if( GetBlinkEnableStatus() == TRUE ){
		pPanel = (GCPanel*)GetParent();//GWGetVmt( GControl_VMT, pSelf )->
		if( pPanel != NULL ){
			pPanel->AddBlinkControl( this );
		}
	}
#endif//__GCONTROL_OPTIMIZE__

	return TRUE;
}

/*
 *	<histroy>		:  1.00    Y.Kumano      関数作成		
 *
 *	<summary>		:	プロパティ設定の排出(使用禁止)
 *
 *	<parameter>		:	(0)GBaseWindowProperty *pExport;
 *											:プロパティ構造体へのポインタ
 *											 GCacheTextProperty*をキャストして
 *											 渡すこと。
 *						
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCacheTextオブジェクトの設定をプロパティ構造体に排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGCacheTextProperty*にキャストしている。
 *						引数にはGCacheTextProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCCacheText::ExportProperty( GBaseWindowProperty *pExport )
{
	GCacheTextProperty *pProperty;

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
	
	/* GListPropertyにキャスト */
	pProperty = (GCacheTextProperty*)pExport;
	
	pProperty->ulCacheType = m_usCacheType;
	pProperty->ulLimitLength = m_ulLimitLength;
	pProperty->gcColor = m_gcColor;
	pProperty->usStringID = m_usStringID;
	pProperty->usFontID = m_usFontID;
}

/*
 *	<histroy>		:  1.00    Y.Kumano      関数作成	
 *
 *	<summary>		:	クライアント領域描画処理
 *
 *	<parameter>		:	(i)GWDC *pDC:	;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCacheTextオブジェクトのクライアント領域の描画処理を行う。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCCacheText::DrawControl( GCWDC *pDC )
{
	GRect grClient;
	HGFONT hFont;
	HGDRAW hDraw;
	GRect grClip;			/* クリッピング領域矩形 */
	GRect grClipClient;		/*クリッピング領域とクライアント領域のAND*/
	GCaption gcCaption;
	short nControlWidth;
	short nCreateStatus = TRUE;

#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	/* 描画ハンドル取得 */
	hDraw = pDC->GetHGDRAW();

	/* クライアント領域取得 */
	grClient = GetClientRect();

	/* クリッピング領域取得 */
	GDGetClipRect(hDraw, &grClip);

	/*クライアント領域とクリッピング領域のAND*/
	if( GRInceptRect(&grClient, &grClip, &grClipClient) == FALSE ){
		/*クライアント領域とクリッピング領域が重なっていない場合、無処理*/
		return;
	}

	gcCaption.gcColor = m_gcColor;
	gcCaption.nBottomMargin = 0;
	gcCaption.nLeftMargin = 0;
	gcCaption.nRightMargin = 0;
	gcCaption.nTopMargin = 0;
	gcCaption.ucHPosition = 0;
	gcCaption.ucVPosition = 0;

	/*=== 文字列描画処理 ===*/
	/* キャプション文字列表示 */
#ifndef __GCACHETEXT_DELETE_PROP_BLINK__
	if( !( GetBlinkEnableStatus() == TRUE &&
		GetBlinkType() == GCBLINK_CHANGE_VISIBLE_STRING &&
		GetBlinkStatus() == GCBLINK_BLINK_ON ) ){
#endif//__GCACHETEXT_DELETE_PROP_BLINK__
		if( m_pString != NULL ){
			if( (_gtslen(m_pString))>0 ){
				hFont = GDSetSimpleFontResource( hDraw, m_usFontID );
				GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
#ifndef __GCACHETEXT_DELETE_PROP_SCROLL__

				nControlWidth = GetWidth();

				if( ( m_usCacheType != GCACHETEXT_MODE_NONE ) && (( m_gcCacheMng.pCache == NULL ) || ( m_usIsRefreshCache == TRUE )) ){
					/* 文字列のキャッシュ領域への書き込み */
					nCreateStatus = GDCreateCacheString( hDraw, m_pString , nControlWidth, &m_gcCacheMng, TRUE );
					m_usIsRefreshCache = FALSE;
					
					if( m_usCacheStatus == TRUE ) {
						if( nCreateStatus == FALSE ) {
							CallBackMessage( GM_CB_ONABORTCACHE, 0, 0 );
							m_usCacheStatus = FALSE;
						} else {
							m_usCacheStatus = TRUE;
						}
					}
				}

				if( m_usIsScrollFinished == TRUE ) {
					GDCreateCacheString( hDraw, m_pString, nControlWidth, &m_gcCacheMng, FALSE );
					m_usIsScrollFinished = FALSE;
				}
	
				if( GetCaptionScrollStatus() != GCSCROLL_STATUS_STOP && ( m_gcsScroll.ucAction == GCSCROLL_ACTION_SCROLL || m_gcsScroll.ucAction == GCSCROLL_ACTION_END)){
					if( m_usCacheStatus==TRUE ){ 
						GDDrawCacheCaptionScrollString( hDraw, &grClient, &gcCaption, m_pString, m_gcsScroll.gcspProperty.ucStartPosition, m_gcsScroll.lScrollPosition ,&m_gcCacheMng); /* 描画 */
					}
					else{
						GDDrawCaptionScrollString( hDraw, &grClient, &gcCaption, m_pString, m_gcsScroll.gcspProperty.ucStartPosition, m_gcsScroll.lScrollPosition ); /* 描画 */
					}
				}else{
#endif//__GCACHETEXT_DELETE_PROP_SCROLL__
//					GDDrawCaptionString( hDraw, &grClient, &gcCaption, ((GCacheText*)pSelf)->pString );
					if(m_usCacheStatus==TRUE ){ 
						GDDrawCacheCaptionScrollString( hDraw, &grClient, &gcCaption, m_pString, m_gcsScroll.gcspProperty.ucStartPosition, 0, &m_gcCacheMng); /* 描画 */
					}
					else{
						GDDrawCaptionScrollString( hDraw, &grClient, &gcCaption, m_pString, m_gcsScroll.gcspProperty.ucStartPosition, 0 ); /* 描画 */
					}
#ifndef __GCACHETEXT_DELETE_PROP_SCROLL__
				}
#endif//__GCACHETEXT_DELETE_PROP_SCROLL__
				GFReleaseFont( hFont );
			}
		}
#ifndef __GCACHETEXT_DELETE_PROP_BLINK__
	}
#endif//__GCACHETEXT_DELETE_PROP_BLINK__

#ifndef __GCACHETEXT_DELETE_PROP_BLINK__
	if( GetBlinkEnableStatus() == TRUE && GetBlinkStatus() == GCBLINK_BLINK_ON ){
		if( GetBlinkType() == GCBLINK_CHANGE_STRING_COLOR ){
			if( m_pString != NULL ){
				if( (_gtslen( m_pString ) )>0 ){
					hFont = GDSetSimpleFontResource( hDraw, m_usFontID ); /* 登録 */
					GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
//					gcCaption = ((GCacheText*)pSelf)->gcCaption;
					gcCaption.gcColor = GCBGetCaptionBlinkColor( &m_gcbBlink );
					GDSetDrawingMode( hDraw, GRASTER_OPERATION_XOR );
#ifndef __GCACHETEXT_DELETE_PROP_SCROLL__
					if( GetCaptionScrollStatus() != GCSCROLL_STATUS_STOP && ( m_gcsScroll.ucAction == GCSCROLL_ACTION_SCROLL || m_gcsScroll.ucAction == GCSCROLL_ACTION_END ) ){ 
						if( m_usCacheStatus==TRUE ){ 
							GDDrawCacheCaptionScrollString( hDraw, &grClient, &gcCaption, m_pString, m_gcsScroll.gcspProperty.ucStartPosition, m_gcsScroll.lScrollPosition ,&m_gcCacheMng); /* 描画 */
						}
						else{
							GDDrawCaptionScrollString( hDraw, &grClient, &gcCaption, m_pString, m_gcsScroll.gcspProperty.ucStartPosition, m_gcsScroll.lScrollPosition ); /* 描画 */
						}
					}else{
#endif//__GCACHETEXT_DELETE_PROP_SCROLL__
//						GDDrawCaptionStringResource( hDraw, &grClient, &gcCaption, ((GCacheText*)pSelf)->usStringID ); /* 描画 */
						if( m_usCacheStatus==TRUE ){ 
							GDDrawCacheCaptionScrollString( hDraw, &grClient, &gcCaption, m_pString, m_gcsScroll.gcspProperty.ucStartPosition, 0, &m_gcCacheMng ); /* 描画 */
						}
						else{
							GDDrawCaptionScrollString( hDraw, &grClient, &gcCaption, m_pString, m_gcsScroll.gcspProperty.ucStartPosition, 0 ); /* 描画 */
						}
#ifndef __GCACHETEXT_DELETE_PROP_SCROLL__
					}
#endif//__GCACHETEXT_DELETE_PROP_SCROLL__
					GDSetDrawingMode( hDraw, GRASTER_OPERATION_REPLACE );
					GFReleaseFont( hFont );								  /* 開放 */
				}
			}
		}else if( GetBlinkType() == GCBLINK_CHANGE_WHOLE_COLOR ){
			GDSetDrawingMode( hDraw, GRASTER_OPERATION_XOR );
			GDSetPenColor( hDraw, -1 );				/* 外周線なし 		*/
			GDSetFillAttribute( hDraw, FILL_BACK_COLOR, -1, GCBGetCaptionBlinkColor( &m_gcbBlink ));	/* 塗潰しブラシ設定	*/
			GDDrawRect( hDraw, &grClient );
			GDSetDrawingMode( hDraw, GRASTER_OPERATION_REPLACE );
		}
	}
#endif//__GCACHETEXT_DELETE_PROP_BLINK__
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		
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
short GCCacheText::SetString( GTCHAR *pString )
{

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

	SetStringAndID( pString, 0 );

	/* キャッシュ再構築処理 */
	RefreshCache();

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, TRUE );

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
 */
short GCCacheText::GetString( GTCHAR *pString, long lMaxCount )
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
	if( lMaxCount<=0 ) return FALSE;
	if( m_pString == NULL ) return FALSE;

	lCount = _gtslen( m_pString );
	if( lCount + 1 > lMaxCount )
		memcpy( pString, m_pString, lMaxCount*sizeof(GTCHAR) );
	else
		memcpy( pString, m_pString, (lCount + 1)*sizeof(GTCHAR) );

	return TRUE;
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
 *						
 *						
 */
short GCCacheText::SetStringID( unsigned short usID )
{

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_usStringID == usID ){
		return FALSE;
	}
#endif

	if( usID<1 || usID>ulMaxStringResource ){
		return FALSE;
	}
	SetStringAndID( GRCLoadString( usID ), usID);

	/* キャッシュ再構築処理 */
	RefreshCache( );

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, TRUE );
	
	return TRUE;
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
 *
 *	<exception>		:	キャプション文字列リソースID取得
 *						
 *						
 */
unsigned short GCCacheText::GetStringID()
{
	return m_usStringID;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	文字色設定
 *
 *	<parameter>		:	(i)GColor gcColor;	:文字色
 *
 *	<return>		:	なし
 *
 *	<description>	:	文字色を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	文字色設定
 */
short GCCacheText::SetCaptionColor( GColor gcColor )
{

	/* 文字色の設定 */
	m_gcColor = gcColor;
	
	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, TRUE );
	
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	文字色取得
 *
 *	<parameter>		:	なし
 *	<return>		:	文字色
 *	
 *	<description>	:	文字色を取得する。
 *
 *	<exception>		:	文字色取得
 *						
 *						
 */
GColor GCCacheText::GetCaptionColor()
{
	return m_gcColor;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャッシュ方式設定
 *
 *	<parameter>		:	(i)unsigned short usMode;	:キャッシュ方式
 *
 *	<return>		:	なし
 *
 *	<description>	:	キャッシュ方式を設定する。
 *
 *						
 *						
 */
short GCCacheText::SetCacheMode( unsigned short usMode )
{

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_usCacheType == usMode ){
		return TRUE;
	}
#endif

	if( usMode<GCACHETEXT_MODE_NONE || GCACHETEXT_MODE_ALL<usMode ){
		return FALSE;
	}

	/* キャッシュ方式設定 */
	m_usCacheType = usMode;
	m_gcCacheMng.usCacheType = m_usCacheType;

	/* キャッシュモード判定 */
	if( usMode == GCACHETEXT_MODE_NONE ) {
		/* キャッシュ無し */
		m_usCacheStatus = FALSE;
	} else {
		/* キャッシュ再構築処理 */
		RefreshCache();
	}

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, TRUE );

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャッシュ方式取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	キャッシュ方式
 *
 *	<description>	:	キャッシュ方式を取得する。
 *						
 *						
 */
unsigned short GCCacheText::GetCacheMode()
{
	return m_usCacheType;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャッシュ確保状態取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	キャッシュ確保状態
 *
 *	<description>	:	キャッシュ確保状態を取得する。
 *						
 *						
 */
unsigned short GCCacheText::GetCacheStatus()
{
	return m_usCacheStatus;
}

/*
 *	<histroy>		:  1.00          関数GCacheText_RefreshCache作成		
 *
 *	<summary>		:	キャッシュ再構築
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	キャッシュ方式
 *
 *	<description>	:	キャッシュ再構築
 *						
 *						
 */
short GCCacheText::RefreshCache()
{
	/* キャッシュありの場合は、再構築を行う */
	if( m_usCacheType != GCACHETEXT_MODE_NONE ) {
		m_usIsRefreshCache = TRUE;
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャッシュ領域生成
 *
 *	<parameter>		:	(i)HGFONT hFont;	:フォントハンドラ
 *
 *	<return>		:	任意
 *
 *	<description>	:	オブジェクトに対するユーザ処理を行う。
 *						GBasicControlのユーザ処理では、親クラスの
 *						処理としてGM_CB_ONUSERのコールバック処理を実施。
 *						
 */
long GCCacheText::CreateFontCacheManager()
{

	/* 初期化 */
	m_gcCacheMng.pCache = NULL;
	m_gcCacheMng.pFontCacheList = NULL;
	m_gcCacheMng.nHeight = GetHeight();
	m_gcCacheMng.usCacheType = m_usCacheType;

	m_gcCacheMng.nCacheCharNum = 0;
	m_gcCacheMng.nOffsetWidth = 0;
	m_gcCacheMng.nStartList = 0;

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャッシュ領域生成
 *
 *	<parameter>		:	(i)long lLParam;	;付随情報(下位)
 *						(i)long lUParam;	;付随情報(上位)
 *
 *	<return>		:	任意
 *
 *	<description>	:	オブジェクトに対するユーザ処理を行う。
 *						GBasicControlのユーザ処理では、親クラスの
 *						処理としてGM_CB_ONUSERのコールバック処理を実施。
 *						
 *						
 */
long GCCacheText::CreateFontCache( GSimpleFont *pgsFont, char** pCache , short nWidth)
{
	unsigned short usCacheWidth;
	unsigned short usCacheSize;
	short nBpp = 2;

	usCacheWidth = (unsigned short )( nWidth + 2*( pgsFont->gptXScale) );
	usCacheSize = (unsigned short)( (( (usCacheWidth * nBpp) + 7 )/8) * pgsFont->gptYScale);
	*pCache = (char*)GMMemoryAlloc( m_ucMemorySpaceType, m_ucMemorySpacePlane, usCacheSize * sizeof(char) );
	memset( *pCache ,0 , usCacheSize * sizeof(char));
	return TRUE;
}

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
short GCCacheText::IsCaptionOutOfBounds()
{
	short nRet = FALSE;
#ifndef __GCACHETEXT_DELETE_PROP_SCROLL__
	HGFONT hFont;		/* フォントハンドル			*/
	GCWDC *pDC;
	HGDRAW hDraw;
	GRect grClient;
	GPoint gptSize;

	pDC = GCWGetScreen()->GetWDC();
	
	hDraw = pDC->GetHGDRAW();

	hFont = GDSetSimpleFontResource( hDraw, m_usFontID ); /* 登録 */

	grClient = GetClientRect();
	gptSize = GDGetStringSize( hDraw, m_pString );
	if( grClient.nXmax - grClient.nXmin + 1 < gptSize.nX ){
		nRet = TRUE;
	}
	if( grClient.nYmax - grClient.nYmin + 1 < gptSize.nY ){
		nRet = TRUE;
	}

	GFReleaseFont( hFont );								  /* 開放 */

#endif//__GCACHETEXT_DELETE_PROP_SCROLL__
	return nRet;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプションスクロールの終了状態確認
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	スクロール終了状態
 *							FALSE:スクロール中
 *							TRUE:スクロール終了
 *
 *	<description>	:	コントロールに設定されているキャプション文字列が
 *						スクロール途中かの確認関数。
 */
short GCCacheText::IsCaptionScrollFinish()
{
	short nRet = FALSE;
#ifndef __GCACHETEXT_DELETE_PROP_SCROLL__
	HGFONT hFont;		/* フォントハンドル			*/
	GCWDC *pDC;
	HGDRAW hDraw;
	GRect grClient;
	short nStringWidth,nAreaWidth;

	pDC = GCWGetScreen()->GetWDC();
	hDraw = pDC->GetHGDRAW();
	hFont = GDSetSimpleFontResource( hDraw, m_usFontID ); /* 登録 */
	
	/* クライアント領域取得 */
	grClient = GetClientRect();
	
	nStringWidth = GDGetStringWidth( hDraw, m_pString );
	nAreaWidth = (short)(grClient.nXmax - grClient.nXmin + 1);

	if( m_gcsScroll.gcspProperty.ucStartPosition == GCSCROLL_START_RIGHT ){
		if( m_gcsScroll.lScrollPosition > nAreaWidth + nStringWidth ){
			nRet = TRUE;
			m_usIsScrollFinished = TRUE;
			m_gcsScroll.lScrollPosition = 0;
		}
	} else {
		if( m_gcsScroll.lScrollPosition > nStringWidth ){
			nRet = TRUE;
			m_usIsScrollFinished = TRUE;
			m_gcsScroll.lScrollPosition = 0;
		}
	}

	GFReleaseFont( hFont );								  /* 開放 */

#endif//__GCACHETEXT_DELETE_PROP_SCROLL__
	return nRet;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	コールバックメッセージ実行処理
 *
 *	<parameter>		:	(i)unsigned short usMessage;	:コールバックイベント種類
 *						(i)long lLParam;	;付随情報(下位)
 *						(i)long lUParam;	;付随情報(上位)
 *
 *	<return>		:	任意
 *
 *	<description>	:	オブジェクトを管理する親クラスに対し、オブジェクトID
 *						に対して準備してあるコールバック処理を実施する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
long GCCacheText::CallBackMessage( unsigned short usMessage, long lLParam, long lUParam )
{
	return GCControl:: CallBackMessage( usMessage, lLParam, lUParam );
}


/*
 *	<histroy>		:  1.00    Y.Konishi      関数作成		（2005/08/09)
 *
 *	<summary>		:	文字列・文字列リソースID設定
 *
 *	<parameter>		:	(i)GTCHAR *pString;	:設定文字列
 *						(i)unsigned short usID;	:設定文字列リソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	文字列と文字列リソースIDを設定する
 *
 *	<exception>		:	pStringがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
unsigned short GCCacheText::SetStringAndID( GTCHAR *pString, unsigned short usID )
{
	unsigned short usCount;

#ifdef CHECK_PARAMETER
	if (pString == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	usCount = (unsigned short)min( _gtslen( pString ), m_ulLimitLength );
	memset( m_pString, 0, (usCount + 1)*sizeof(GTCHAR) );
	memcpy( m_pString, pString, usCount*sizeof(GTCHAR) );
	
	m_usStringID=usID;

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール双方向リストの直前のオブジェクトの設定
 *
 *	<parameter>		:	(i)GCControl *pbwPrev;	:設定するオブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの内部に保持するスクロール双方向リスト
 *						に直前のリストのオブジェクトを設定する。
 */
void GCCacheText::SetPrevScrollControl( GCControl *pvPrev )
{
	m_gcsScroll.pvPrev = (void*)pvPrev;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ブリンク双方向リストの直前のオブジェクトの取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	ブリンク双方向リストの直前のオブジェクト
 *						NULL:設定なし
 *						NULL以外:直前のオブジェクトへのポインタ
 *
 *	<description>	:	オブジェクトの内部に保持するブリンク双方向リスト
 *						に直前のリストのオブジェクトを取得する。
 */
GCControl* GCCacheText::GetPrevScrollControl()
{
	return ( GCControl* )m_gcsScroll.pvPrev;//( GCControl* ) added by me
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール双方向リストの直後のオブジェクトの設定
 *
 *	<parameter>		:	(i)GCControl *pvNext;	:設定するオブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの内部に保持するスクロール双方向リスト
 *						に直後のリストのオブジェクトを設定する。
 */
void GCCacheText::SetNextScrollControl( GCControl *pvNext )
{
	m_gcsScroll.pvNext = (void*)pvNext;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール双方向リストの直後のオブジェクトの取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	スクロール双方向リストの直後のオブジェクト
 *						NULL:設定なし
 *						NULL以外:直後のオブジェクトへのポインタ
 *
 *	<description>	:	オブジェクトの内部に保持するスクロール双方向リスト
 *						に直後のリストのオブジェクトを取得する。
 */
GCControl* GCCacheText::GetNextScrollControl()
{
	return ( GCControl* )m_gcsScroll.pvNext;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール動作の開始
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスクロール動作を開始する。
 *						なお、あらかじめスクロール動作を
 *						GCSCROLL_SCROLL_ENABLEかGCSCROLL_SCROLL_OUTOFBOUNDS
 *						に設定しておく必要がある。
 */
void GCCacheText::StartCaptionScroll()
{
	GCPanel *pPanel;
	if( m_gcsScroll.gcspProperty.ucScroll == GCSCROLL_SCROLL_DISABLE ){
		return;
	}
	SetCaptionScrollStatus( GCSCROLL_STATUS_PLAY );
	pPanel = (GCPanel*)GetParent();

	//GWGetVmt( GPanel_VMT, pPanel )->AddScrollControl( pPanel, pSelf );
	((GCPanel*)GetParent())->AddScrollControl( this );

	SetCaptionScrollPosition( 0 );
	GEGetSystemTime( &m_gcsScroll.stPrev );
	
	//GWGetVmt( GControl_VMT, pSelf )->AddRefreshRect( pSelf, NULL, TRUE );
	AddRefreshRect( NULL, TRUE );
	
	
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール動作の停止
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスクロール動作を停止する。
 */

void GCCacheText::StopCaptionScroll()
{
	GCPanel *pPanel;
	if( m_gcsScroll.gcspProperty.ucScroll == GCSCROLL_SCROLL_DISABLE ){
		return;
	}
	SetCaptionScrollStatus( GCSCROLL_STATUS_STOP );
	pPanel = (GCPanel*)GetParent();
	m_gcsScroll.ucAction = GCSCROLL_ACTION_STOP;
	SetCaptionScrollPosition( 0 );
	pPanel->RemoveScrollControl( this );
	AddRefreshRect( NULL, TRUE );
}
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール動作の一時停止
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスクロール動作を一時停止する。
 */
void GCCacheText::PauseCaptionScroll()
{
	GCPanel *pPanel;
	if( m_gcsScroll.gcspProperty.ucScroll == GCSCROLL_SCROLL_DISABLE ){
		return;
	}
	SetCaptionScrollStatus(GCSCROLL_STATUS_PAUSE );

	//pPanel = (GPanel*)GWGetVmt( GControl_VMT, pSelf )->GetParent( pSelf );
	pPanel = (GCPanel*)GetParent();

	//GWGetVmt( GPanel_VMT, pPanel )->RemoveScrollControl( pPanel, pSelf );
	pPanel->RemoveScrollControl( this );
}
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール動作の一時停止の解除
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスクロール動作を一時停止を解除する。
 */
void GCCacheText::RestartCaptionScroll()
{
	GCPanel *pPanel;
	if( m_gcsScroll.gcspProperty.ucScroll == GCSCROLL_SCROLL_DISABLE ){
		return;
	}
	SetCaptionScrollStatus( GCSCROLL_STATUS_PLAY );

	//pPanel = (GPanel*)GWGetVmt( GControl_VMT, pSelf )->GetParent( pSelf );
	pPanel = (GCPanel*)GetParent();

	pPanel->AddScrollControl( this );
	GEGetSystemTime( &m_gcsScroll.stPrev );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール動作状態の設定
 *
 *	<parameter>		:	(i)unsigned char ucStatus;	:スクロール動作状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスクロール動作状態を設定する。
 */
void GCCacheText::SetCaptionScrollStatus( unsigned char ucStatus )
{
	m_gcsScroll.ucStatus = ucStatus;
}
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール動作状態の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	スクロール動作状態
 *
 *	<description>	:	オブジェクトのスクロール動作状態を取得する。
 */
unsigned char GCCacheText::GetCaptionScrollStatus()
{
	return m_gcsScroll.ucStatus;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール遅延時間の設定
 *
 *	<parameter>		:	(i)unsigned long ulTime;	:遅延時間の設定
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスクロール開始時の遅延時間を設定する。
 */
void GCCacheText::SetCaptionScrollDelayTime( unsigned long ulTime )
{
	m_gcsScroll.gcspProperty.ulDelayTime = ulTime;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール遅延時間の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	遅延時間
 *
 *	<description>	:	オブジェクトのスクロール開始時の遅延時間を取得する。
 */
unsigned long GCCacheText::GetCaptionScrollDelayTime()
{
	return m_gcsScroll.gcspProperty.ulDelayTime;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール間隔時間の設定
 *
 *	<parameter>		:	(i)unsigned long ulTime;	:間隔時間の設定
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスクロール間隔時間を設定する。
 */
void GCCacheText::SetCaptionScrollRefreshTime( unsigned long ulTime )
{
	m_gcsScroll.gcspProperty.ulInterval = ulTime;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール間隔時間の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	間隔時間
 *
 *	<description>	:	オブジェクトのスクロール間隔時間を取得する。
 */
unsigned long GCCacheText::GetCaptionScrollRefreshTime()
{
	return m_gcsScroll.gcspProperty.ulInterval;
}
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール移動量の設定
 *
 *	<parameter>		:	unsigned short usMovementValue;	:移動量の設定
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスクロール移動量を設定する。
 */
void GCCacheText::SetCaptionScrollMovementValue( unsigned short usMovementValue )
{
	m_gcsScroll.gcspProperty.usMovementValue = usMovementValue;
}
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール移動量の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	移動量
 *
 *	<description>	:	オブジェクトのスクロール移動量を取得する。
 */
unsigned short  GCCacheText::GetCaptionScrollMovementValue()
{
	return m_gcsScroll.gcspProperty.usMovementValue;
}
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール開始位置の設定
 *
 *	<parameter>		:	(i)unsigned char ucStartPosition;	:開始位置の設定
 *						GCSCROLL_START_NOW:現在のキャプション設定に従う。
 *						GCSCROLL_START_RIGHT:右端から。
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスクロール開始位置を設定する。
 *						GCSCROLL_START_NOW:現在のキャプション設定に従う。
 *						GCSCROLL_START_RIGHT:右端から。
 */
void GCCacheText::SetCaptionScrollStartPosition( unsigned char ucStartPosition )
{
	m_gcsScroll.gcspProperty.ucStartPosition = ucStartPosition;
}
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール開始位置の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	開始位置
 *						GCSCROLL_START_NOW:現在のキャプション設定に従う。
 *						GCSCROLL_START_RIGHT:右端から。
 *
 *	<description>	:	オブジェクトのスクロール開始位置を取得する。
 */
unsigned char GCCacheText::GetCaptionScrollStartPosition()
{
	return m_gcsScroll.gcspProperty.ucStartPosition;
}
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール全体移動量の設定
 *
 *	<parameter>		:	(i)unsigned short usMovementValue;	:全体移動量の設定
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの開始位置からのスクロール全体移動量を設定する。
 */
void GCCacheText::SetCaptionScrollPosition( long lPosition )
{
	m_gcsScroll.lScrollPosition = lPosition;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール全体移動量の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	全体移動量
 *
 *	<description>	:	オブジェクトの開始位置からのスクロール全体移動量を取得する。
 */
long GCCacheText::GetCaptionScrollPosition()
{
	return m_gcsScroll.lScrollPosition;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール更新処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスクロール更新処理を行う。
 */
void GCCacheText::UpdateScroll( )
{
	GSystemTime stNow;
	GEGetSystemTime( &stNow );

	if( GCSCROLL_STATUS_PLAY != GetCaptionScrollStatus() ){
		return;
	}

	switch( m_gcsScroll.ucAction ){
		case GCSCROLL_ACTION_STOP:
			if( m_gcsScroll.gcspProperty.ulDelayTime != 0 )
			{
				m_gcsScroll.ucAction = GCSCROLL_ACTION_WAIT;
			}
			else
			{
				if( m_gcsScroll.gcspProperty.ucScroll == GCSCROLL_SCROLL_OUTOFBOUNDS ){
					if( IsCaptionOutOfBounds() == FALSE ){
						CallBackMessage( GM_CB_ONSCROLLFINISH, 0, 0 );
						if( m_gcsScroll.gcspProperty.ucScrollTimes == GCSCROLL_ONE_SCROLL ){
							StopCaptionScroll();
						}else{
							m_gcsScroll.ucAction = GCSCROLL_ACTION_BEFORE;
						}
						break;
					}
				}
				m_gcsScroll.ucAction = GCSCROLL_ACTION_SCROLL;
			}
			break;
		case GCSCROLL_ACTION_WAIT:
			if( m_gcsScroll.gcspProperty.ulDelayTime <= (unsigned)GECompareSystemTime( &m_gcsScroll.stPrev, &stNow ) )
			{
				if( m_gcsScroll.gcspProperty.ucScroll == GCSCROLL_SCROLL_OUTOFBOUNDS ){
					if( IsCaptionOutOfBounds() == FALSE ){
						CallBackMessage( GM_CB_ONSCROLLFINISH, 0, 0 );
						if( m_gcsScroll.gcspProperty.ucScrollTimes == GCSCROLL_ONE_SCROLL ){
							StopCaptionScroll();
						}else{
							m_gcsScroll.ucAction = GCSCROLL_ACTION_BEFORE;
						}
						break;
					}
				}
				m_gcsScroll.ucAction = GCSCROLL_ACTION_SCROLL;
				m_gcsScroll.stPrev = stNow;
			}
			break;
		case GCSCROLL_ACTION_BEFORE:
			if( m_gcsScroll.gcspProperty.ucScroll == GCSCROLL_SCROLL_OUTOFBOUNDS ){
				if( IsCaptionOutOfBounds() == FALSE ){
					//GWGetVmt( GControl_VMT, pSelf)->CallBackMessage( pSelf, GM_CB_ONSCROLLFINISH, 0, 0 );
					CallBackMessage( GM_CB_ONSCROLLFINISH, 0, 0 );
					if( m_gcsScroll.gcspProperty.ucScrollTimes == GCSCROLL_ONE_SCROLL ){
						StopCaptionScroll();
					}
					break;
				}
				m_gcsScroll.ucAction = GCSCROLL_ACTION_SCROLL;
				m_gcsScroll.stPrev = stNow;
			}
			break;
		case GCSCROLL_ACTION_SCROLL:
			if( m_gcsScroll.gcspProperty.ucScroll == GCSCROLL_SCROLL_OUTOFBOUNDS ){
				if( IsCaptionOutOfBounds() == FALSE ){
					m_gcsScroll.ucAction = GCSCROLL_ACTION_END;
					break;
				}
			}
			if( m_gcsScroll.gcspProperty.ulInterval != 0 && m_gcsScroll.gcspProperty.ulInterval <= (unsigned)GECompareSystemTime( &m_gcsScroll.stPrev, &stNow ) )
			{
				m_gcsScroll.lScrollPosition += m_gcsScroll.gcspProperty.usMovementValue;
				m_gcsScroll.stPrev = stNow;
				AddRefreshRect( NULL, TRUE );
				if( IsCaptionScrollFinish() ==TRUE ){
					m_gcsScroll.ucAction = GCSCROLL_ACTION_END;
				}
			}
			break;
		case GCSCROLL_ACTION_END:
			CallBackMessage( GM_CB_ONSCROLLFINISH, 0, 0 );
			if( m_gcsScroll.gcspProperty.ucScrollTimes == GCSCROLL_ONE_SCROLL ){
				StopCaptionScroll();
			}else{
				if( m_gcsScroll.gcspProperty.ucScroll == GCSCROLL_SCROLL_OUTOFBOUNDS ){
					if( IsCaptionOutOfBounds() == FALSE ){
						m_gcsScroll.ucAction = GCSCROLL_ACTION_BEFORE;
						break;
					}
				}
				SetCaptionScrollPosition( 0 );
				m_gcsScroll.ucAction = GCSCROLL_ACTION_SCROLL;
			}
			m_gcsScroll.stPrev = stNow;
			AddRefreshRect( NULL, TRUE );
			break;
	}	
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール動作の設定
 *
 *	<parameter>		:	(i)unsigned char ucEnable;	:スクロール動作の設定
 *										GCSCROLL_SCROLL_DISABLE:動作しない
 *										GCSCROLL_SCROLL_ENABLE:動作する
 *										GCSCROLL_SCROLL_OUTOFBOUNDS:はみ出している場合する
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスクロール動作を設定する。
 */
void GCCacheText::SetCaptionScrollEnable( unsigned char ucEnable )
{
	m_gcsScroll.gcspProperty.ucScroll = ucEnable;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール動作の設定
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	スクロール動作
 *						GCSCROLL_SCROLL_DISABLE:動作しない
 *						GCSCROLL_SCROLL_ENABLE:動作する
 *						GCSCROLL_SCROLL_OUTOFBOUNDS:はみ出している場合する
 *
 *	<description>	:	オブジェクトのスクロール動作を取得する。
 */
unsigned char GCCacheText::GetCaptionScrollEnable()
{
	return  m_gcsScroll.gcspProperty.ucScroll;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	タイマ処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usTimerID;	:タイマID
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するタイマ処理を行う。
 *						GControlのタイマ処理では、親クラスの
 *						処理を実施後GM_CB_ONTIMERのコールバック処理を実施。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCCacheText::Timer( unsigned short usTimerID )
{
	switch( usTimerID ){
		case GSCREEN_BASE_TIMER_ID:
			UpdateScroll();
			break;
	}

	CallBackMessage( GM_CB_ONTIMER, usTimerID, 0);
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	生成処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GBaseWindow *pParent;	:親オブジェクトへのポインタ
 *
 *	<return>		:	FALSE	:生成失敗
 *						TRUE	:生成成功
 *
 *	<description>	:	オブジェクトの生成処理を行う。
 *						GControlのオブジェクト生成処理では、親クラスの処理を
 *						実施後GM_CB_ONCREATEのコールバックを実施。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pParentがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCCacheText::Create( GCBaseWindow *pParent )
{
	if( GCBaseWindow::Create( pParent ) == FALSE ){
		return FALSE;
	}

	if( m_gcsScroll.gcspProperty.ucScroll != GCSCROLL_SCROLL_DISABLE ){
		StartCaptionScroll();
	}

	/* [FB-058]Blinkの登録を行うようにした */
	if( GetBlinkEnableStatus() == TRUE ){
		((GCPanel*)GetParent())->AddBlinkControl( this );
	}

	return (short)GCControl::CallBackMessage( GM_CB_ONCREATE, 0, 0);
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	削除処理
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの削除処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCCacheText::Delete()
{
	/* キャッシュ管理情報のメモリ解放 */
	GDReleaseCacheString( &m_gcCacheMng );

	/* 文字列バッファのメモリ解放 */
	if( m_pString != NULL ){
		GMMemoryFree( m_ucMemorySpaceType, m_ucMemorySpacePlane, m_pString );
		m_pString = NULL;
	}

	/* 標準の解放処理実行 */
	GCControl::Delete();
}