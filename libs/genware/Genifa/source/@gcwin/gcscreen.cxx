#include "gcscreen.hpp"
#include <gprivate.h>

/* クリッピング分割用	*/
#define _MULTI_DIRTY_RECT_

#ifdef	__cplusplus
extern "C" {
#endif//__cplusplus
extern short GRCGetLocaleChangeStatus(void);
#ifdef	__cplusplus
};
#endif//__cplusplus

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
 *						オブジェクトの種類の設定および各メンバ変数の
 * 						初期化を行う。
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/17	 孫諾	Ver.1.64.000 - 右マウスプレスオブジェクト初期化処理を追加する
 */
GCScreen::GCScreen()
{
	m_usType = GSCREEN;
	m_pPanel = NULL;
	m_pOnLBPPanel = NULL;
	m_pOnRBPPanel = NULL;
	m_fRefresh = FALSE;
	m_hDraw = NULL;
	m_pDC = NULL;
	m_pFocus = NULL;
	m_pModal = NULL;

	/* スクリーンを登録	*/
	GCWSetScreen((GCScreen *)this);

#if		(_USE_OUTPUT_SELECT_ != 0)
	/* 複数画面用属性 */
	m_nBaseOutput		= 0;				/* 独自出力しない場合に基本とする出力先*/
	m_usUniqueOutput	= 0x0001;			/* 出力先毎の独自表示有無				*/
	m_nNumCoordinate	= 0;				/* 座標値数							*/
	m_nActiveCoordinate = 0;				/* 現在アクティブな座標値(0～255)		*/
#endif/*((_USE_OUTPUT_SELECT_ != 0)*/

	m_usSystemFontID        = 0;
/* 色環境 2007/06/14 >> */
	GDMZeroClear( m_usSystemBorderID, sizeof(unsigned short)*(MAX_LAYER_NUM+1) );
	GDMZeroClear( m_gcSystemForeColor, sizeof(GColor)*(MAX_LAYER_NUM+1) );
	GDMZeroClear( m_gcSystemBackColor, sizeof(GColor)*(MAX_LAYER_NUM+1) );
	GDMZeroClear( m_gcSystemActiveColor, sizeof(GColor)*(MAX_LAYER_NUM+1) );
	GDMZeroClear( m_gcSystemInactiveColor, sizeof(GColor)*(MAX_LAYER_NUM+1) );
/* 色環境 2007/06/14 << */
	GDMZeroClear( &m_gdBackGroundDesign, sizeof(GDesign) );

	GDMZeroClear( m_aucPanelPlane, sizeof(unsigned char)*GMEM_SPACE_GWIN_PANEL_PLANE_NUM );
	GDMZeroClear( m_aucWindowPlane, sizeof(unsigned char)*GMEM_SPACE_GWIN_WINDOW_PLANE_NUM );

	m_ulSystemStatus = 0;

	// Ver.1.40追加
	m_usPaletteColors = 0;
	m_usSystemPaletteID = 0;

	m_pTimerObject = NULL;

	SetEventSearchStatus( GSCREEN_EVENT_SEARCH_ACTIVE );

#ifndef	_DISABLE_GLAYER_
	GDMZeroClear( m_fRefreshLayer, sizeof(char)*16);
#endif /* _DISABLE_GLAYER_ */

#ifdef	_MULTI_DIRTY_RECT_
	GDRClearDirtyRect( &m_gdrRefresh );
#ifndef	_DISABLE_GLAYER_
	for( int i = 0;i < MAX_LAYER_NUM; i++ ){
		GDRClearDirtyRect( &m_gdrRefreshLayer[i] );
	}
#endif /* _DISABLE_GLAYER_ */
#endif//_MULTI_DIRTY_RECT_

	m_pKeyPress = NULL;
	m_nBaseTimerControl = 0;
	m_nBaseTimerStatus = FALSE;

	/* GScreenで使用するヒープメモリスペースを設定する	*/
	SetMemorySpace(GMEM_SPACE_GWIN, 0);

	/* フレームの初期化 */
	static const GFrameProperty gfFrame=
{
	{
		{
			GFRAME,
			1,
#if		(_USE_MULTI_COORDINATE_ == 0)
			0,
			0,
			0,
			0,
#else /*(_USE_MULTI_COORDINATE_ == 0)*/
			NULL,
#endif/*(_USE_MULTI_COORDINATE_ == 0)*/
			7,
			NULL,
#ifndef _DISABLE_GLAYER_
			0
#endif/*_DISABLE_GLAYER_*/
		},
		{
			{
				NO_DRAW,
				NO_DRAW_COLOR,
				NO_DRAW_COLOR
			},
			0
		}
	}
};
	m_Frame.ImportProperty( (GBaseWindowProperty*)&gfFrame );
	m_Frame.Create( this );

	// GUIデータベース対応 >>
	m_pDBChgMgr = NULL;
	// GUIデータベース対応 <<
	m_ulBaseTimerInterval = 0;

	m_ucReleaseType = GSCREEN_RELEASE_TYPE_NORMAL;
	m_pLBPChild = NULL;
	m_pPrevLBPChild = NULL;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	メモリ取得
 *
 *	<parameter>		:	size_t stAllocateBlock;	:取得メモリサイズ
 *
 *	<return>		:	NULL:取得失敗
 *						NULL以外:取得したメモリへのポインタ
 *
 *	<description>	:	オブジェクトで使用するメモリを確保する。
 *
 */
#ifdef ENABLE_EXCEPTION
void *GCScreen::operator new( size_t stAllocateBlock ) throw()
#else
void *GCScreen::operator new( size_t stAllocateBlock )
#endif
{
	return GMMemoryAlloc( GMEM_SPACE_GWIN, 0, stAllocateBlock );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	メモリ解放
 *
 *	<parameter>		:	void *pvMem;	:解放するメモリ
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトで使用したメモリを解放する。
 *
 */
void GCScreen::operator delete( void *pvMem )
{
	GMMemoryFree( GMEM_SPACE_GWIN, 0, pvMem );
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
GCScreen::~GCScreen()
{
}

/*
 *	<histroy>		:  1.00          関数作成		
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
 *						スクリーンではGM_SHOWPANELに対応している。
 */
GCClassMP( GCScreen )
	GCDef_GM_SHOWPANEL()
	
//GUIデータベース対応 
	GCDefMsg( GM_DB_REQUEST_UPDATE, OnRequestUpdataDB )
	
//イベントサーチ機能対応 ILC  >>
//GCInheritMP( GCBaseWindow )
		default:
			{
				int nRet;
				GCBaseWindow *pChild;
				GCFrame *pFrame;
				GCPanel *pPanel;
				GCBaseWindowList *pWindowList;

				// 親オブジェクトの処理を実施
				nRet = GCBaseWindow::MessageProcedure( usMessage, lLParam, lUParam );
				if( nRet != -1 ){
					// 戻り値が-1でない場合は処理を実行済みのためリターン
					return nRet;
				}


				// オブジェクトの取得
				pFrame = GetFrame();
				pPanel = GetPanel();
				pWindowList = pFrame->GetChildList();

				/* ウィンドウリストの検索位置を初期化 */
				if( pWindowList->FindLastItem() == FALSE ){
					break;
				}

				/* ウィンドウリストの検索処理(再前面->再背面)*/
				while( pWindowList->FindPrevItem( &pChild ) == TRUE ){
					/* アクティブなオブジェクトにだけイベントを送信するか確認 */
					if( (GetEventSearchStatus() == GSCREEN_EVENT_SEARCH_ALL) ||
						((GetEventSearchStatus() == GSCREEN_EVENT_SEARCH_ACTIVE) && 
											( pChild->GetFocusStatus() == TRUE )) ){
						/* ウィンドウのイベントサーチ */
						nRet = pChild->MessageProcedure( usMessage, lLParam, lUParam );
						if( nRet != -1 ){
							// 戻り値が-1でない場合は処理を実行済みのためリターン
							return nRet;
						}
					}
				}

				/* パネルのイベントサーチ */
				if( pPanel ){
					/* アクティブなオブジェクトにだけイベントを送信するか確認 */
					if( (GetEventSearchStatus() == GSCREEN_EVENT_SEARCH_ALL) ||
						((GetEventSearchStatus() == GSCREEN_EVENT_SEARCH_ACTIVE) && 
											( pPanel->GetFocusStatus() == TRUE )) ){
						nRet = pPanel->MessageProcedure( usMessage, lLParam, lUParam ); 
						if( nRet != -1 ){
							// 戻り値が-1でない場合は処理を実行済みのためリターン
							return nRet;
						}
					}
				}
			}
			break;
	}
	return -1;
}
//イベントサーチ機能 ILC  <<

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
 *						スクリーンでは無処理である。
 */
GCClassCBMP( GCScreen )
GCEndClassCBMP();

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	インスタンス生成処理
 *
 *	<parameter>		:	(i)unsigned short usType;				:オブジェクトの種類
 *						(i)const GBaseWindowProperty *pImport;	:オブジェクトのプロパティ
 *						(i)GCBaseWindow *pParent;				:親オブジェクト
 *
 *	<return>		:	NULL:生成失敗
 *						NULL以外:生成したオブジェクト
 *
 *	<description>	:	プロジェクト内で登録されているオブジェクトのインス
 *						タンス生成を行う。
 */
GCClassCreateInstance( GCScreen )
GCEndClassCreateInstance()

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	パネル入れ替え処理
 *
 *	<parameter>		:	(i)long lPage;	:表示する画面番号
 *
 *	<return>		:	FALSE:表示失敗
 *						TRUE:表示成功
 *
 *	<description>	:	スクリーン上に表示するパネルを切り替える。
 */
GCClassShowPanel( GCScreen )
GCEndClassShowPanel()

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ウィンドウ生成処理
 *
 *	<parameter>		:	(i)long lPage;	:表示するウィンドウ番号
 *
 *	<return>		:	FALSE:生成失敗
 *						TRUE:生成成功
 *
 *	<description>	:	スクリーン上に表示するウィンドウを生成する
 */
GCClassCreateGWindow( GCScreen )
GCEndClassCreateGWindow()

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	モーダルウィンドウ生成処理
 *
 *	<parameter>		:	(i)long lPage;	:表示するモーダルウィンドウ番号
 *
 *	<return>		:	FALSE:生成失敗
 *						TRUE:生成成功
 *
 *	<description>	:	スクリーン上に表示するウィンドウを生成する
 */
GCClassModalGWindow( GCScreen )
GCEndClassModalGWindow()

GCClassLoadGWindow( GCScreen )
GCEndClassLoadGWindow()


/*
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GScreenProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGCScreenオブジェクトの設定として
 *						取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGScreenProperty*にキャストしている。
 *						引数にはGScreenProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/17	 孫諾	Ver.1.64.000 - 関数改造
 */
short GCScreen::ImportProperty( const GBaseWindowProperty *pImport )
{
	GRect grFrame;
	GScreenProperty *pProperty = NULL;

#ifdef CHECK_PARAMETER
	if (pImport == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	/* GScreenPropertyにキャスト */
	pProperty = (GScreenProperty*)pImport;

#if		(_USE_MULTI_COORDINATE_ != 0)

	/* 座標値数はGBaseWindow_ImportProperty内で必要なので事前に設定する	*/
	/* 座標値数							*/
	m_nNumCoordinate	= pProperty->nNumCoordinate;
					
	/* 現在アクティブな座標値(0～255)	*/									
	m_nActiveCoordinate = 0;
										
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

	/* 親クラスのImportPropertyを呼び出し、親クラスのメンバを設定 */
	if( GCBaseWindow::ImportProperty( pImport ) == FALSE ){
		return FALSE;
	}

	m_gdBackGroundDesign = pProperty->gdBackGroundDesign;
	m_usSystemFontID = pProperty->usSystemFontID;
/* 色環境 2007/06/14 >> */
	m_usSystemBorderID[0] = pProperty->usSystemBorderID;
	m_gcSystemForeColor[0] = pProperty->gcSystemForeColor;
	m_gcSystemBackColor[0] = pProperty->gcSystemBackColor;
	m_gcSystemActiveColor[0] = pProperty->gcSystemActiveColor;
	m_gcSystemInactiveColor[0] = pProperty->gcSystemInactiveColor;
/* 色環境 2007/06/14 << */

	m_usSystemPaletteID = pProperty->usSystemPaletteID;
	m_usPaletteColors = pProperty->usPaletteColors;
#ifndef	_DISABLE_GLAYER_
	m_usMaxLayer = pProperty->usMaxLayer;
/* 色環境 2007/06/14 >> */
	for( int i = 1; i <= m_usMaxLayer; i++ ){
		GLayer *pLayer = GRCLoadLayer( GetID(), i );
		m_usSystemBorderID[i] = pLayer->usSystemBorderID;
		m_gcSystemForeColor[i] = pLayer->gcSystemForeColor;
		m_gcSystemBackColor[i] = pLayer->gcSystemBackColor;
		m_gcSystemActiveColor[i] = pLayer->gcSystemActiveColor;
		m_gcSystemInactiveColor[i] = pLayer->gcSystemInactiveColor;
	}
/* 色環境 2007/06/14 << */
#endif /* _DISABLE_GLAYER_ */

	/* Frameの大きさ設定 */
	GRSetRect( &grFrame, 0, 0, (short)(m_nWidth - 1), (short)(m_nHeight - 1) );
	m_Frame.SetBounds( &grFrame );

	m_ulBaseTimerInterval = pProperty->ulBaseTimerInterval;

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の排出(使用禁止)
 *
 *	<parameter>		:	(o)GBaseWindowProperty *pExport;
 *											:プロパティ構造体へのポインタ
 *											 GScreenProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCScreenオブジェクトの設定をプロパティ構造体に
 *						排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGScreenProperty*にキャストしている。
 *						引数にはGScreenProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCScreen::ExportProperty( GBaseWindowProperty *pExport )
{	
	GScreenProperty *pProperty;

#ifdef CHECK_PARAMETER
	if (pExport == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	/* 親クラスのExportPropertyを呼び出し、親クラスのメンバを取得 */
	GCBaseWindow::ExportProperty( pExport );

	pProperty = (GScreenProperty*)pExport;

	pProperty->gdBackGroundDesign = m_gdBackGroundDesign;
	pProperty->usSystemFontID = m_usSystemFontID;
/* 色環境 2007/06/14 >> */
//	pProperty->usSystemBorderID = m_usSystemBorderID;
//	pProperty->gcSystemForeColor = m_gcSystemForeColor;
//	pProperty->gcSystemBackColor = m_gcSystemBackColor;
//	pProperty->gcSystemActiveColor = m_gcSystemActiveColor;
//	pProperty->gcSystemInactiveColor = m_gcSystemInactiveColor;
/* 色環境 2007/06/14 << */

	pProperty->usSystemPaletteID = m_usSystemPaletteID;
	pProperty->usPaletteColors = m_usPaletteColors;
#ifndef	_DISABLE_GLAYER_
	pProperty->usMaxLayer = m_usMaxLayer;
#endif /* _DISABLE_GLAYER_ */

	pProperty->ulBaseTimerInterval = m_ulBaseTimerInterval;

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
 *						GCScreenオブジェクトの生成処理では、描画ハンドルと
 *						描画コンテキストを生成する。
 *
 *	<exception>		:	pParentがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCScreen::Create( GCBaseWindow *pParent )
{
//#ifdef CHECK_PARAMETER
//	if (pParent == NULL) {
//		int nCondition = 1;
//		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
//		GDSetGlobalError (GERROR_BAD_PARAMETER);
//		return FALSE;
//	}
//#endif

	/* 親クラスのCreateを呼び出し、親クラスの処理を実施 */
	if( GCBaseWindow::Create( pParent ) == FALSE ){
		return FALSE;
	}

	/* 描画ハンドル生成 */
	m_hDraw = GDOpenDrawHandle( GCWGetScreen()->GetID(), 0, NULL );
	if( m_hDraw == NULL ){
		return FALSE;
	}

	/* 描画コンテキスト取得 */
	m_pDC = new GCWDC( m_hDraw );

	/* パレット設定 */
	SetSystemPalette();

	/* 色環境の設定 */
	if( GetPaletteStatus() == TRUE ){
		GDSetColorMode( m_hDraw, GCOLOR_INDEX_COLOR_MODE);
	}else{
		GDSetColorMode( m_hDraw, GCOLOR_DIRECT_COLOR_MODE);
	}

	// レイヤ環境の設定
#ifndef	_DISABLE_GLAYER_
	if( GetLayerStatus() == TRUE ){
		m_pDC->SetMaxLayer( m_usMaxLayer );	
		m_pDC->InitLayer();
	}
#endif /* _DISABLE_GLAYER_ */

	// GUIデータベース対応 >>
	m_pDBChgMgr = new GCDBChgMgr();

	/* GUIデータベースChgMgrに登録 */
#ifdef GMULTITASK
	m_pDBChgMgr->SetObserver( this, GTGetCurrentTaskID() );
#else	/* GMULTITASK */
	m_pDBChgMgr->SetObserver( this );
#endif	/* GMULTITASK */
	// GUIデータベース対応 <<

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	GCPanelの関連付け
 *
 *	<parameter>		:	(i)GCPanel *pPanel;	:関連付けするGCPanelクラスへのポインタ
 *
 *	<return>		:	関連付けされていたGCPanelオブジェクトへのポインタ。
 *
 *	<description>	:	スクリーンに表示するGCPanelオブジェクトをスクリーン
 *						に関連付けする。
 *
 *	<exception>		:	pNewPanelがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GCPanel *GCScreen::AttachPanel( GCPanel *pNewPanel )
{
	GCPanel *pOldPanel;

#ifdef CHECK_PARAMETER
	if (pNewPanel == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return NULL;
	}
#endif

	/* パネル関連付け変更 */
	pOldPanel = m_pPanel;
	m_pPanel = pNewPanel;

	/* 直前まで関連付けされていたパネルが左マウスプレスオブジェクトか確認する */
	if( m_pOnLBPPanel == pOldPanel ){
		m_pOnLBPPanel = NULL;
	}

	/* 直前まで関連付けされていたパネルを返す */
	return pOldPanel;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	関連付けされたGCPanelオブジェクトの取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関連付けされたパネルへのポインタ
 *
 *	<description>	:	スクリーンに関連付けされたGCPanelオブジェクトの
 *						取得を行う。
 */
GCPanel *GCScreen::GetPanel()
{
	return m_pPanel;
}

#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
/*		
 *
 *	<summary>		:	ポインティングデバイス移動処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するポインティングデバイス移動
 *						処理を行う。クライアント領域に対するポインティング
 *						デバイス移動処理が呼ばれる。
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成	
 */
long GCScreen::MouseMove( long ulStatus, GPoint gptPoint )
{
	GCPanel *pParent = NULL;
	unsigned char ucType = 0;
	GRect grBounds;
	GRect grScreenBounds;
	GPoint gptChild;
	GPoint gptParent;

	/* マウス移動によるコントロールのOnOff処理 */
	if( m_pLBPChild ){
		// 対象コントロールの所属するパネルを取得
		pParent = (GCPanel*)m_pLBPChild->GetParent();

		// パネルの動作方式を取得
		pParent->GetReleaseType( &ucType);
		if( ucType == GSCREEN_RELEASE_TYPE_OUTOFROUND ){

			// マウスの座標をコントロールの左上を原点として変換
			m_pLBPChild->GetBounds( &grBounds );
			memcpy( &grScreenBounds, &grBounds, sizeof(GRect) );
			m_pLBPChild->ClientToScreen( &grScreenBounds );
			gptChild.nX = gptPoint.nX - (grScreenBounds.nXmin - grBounds.nXmin);
			gptChild.nY = gptPoint.nY - (grScreenBounds.nYmin - grBounds.nYmin);
			
			// マウスの座標をパネルの左上を原点として変換
			pParent->GetBounds( &grBounds );
			memcpy( &grScreenBounds, &grBounds, sizeof(GRect) );
			pParent->ClientToScreen( &grScreenBounds );
			gptParent.nX = gptPoint.nX - (grScreenBounds.nXmin - grBounds.nXmin);
			gptParent.nY = gptPoint.nY - (grScreenBounds.nYmin - grBounds.nYmin);
			
			// パネルの範囲外またはコントロールの範囲外にマウスが存在するかどうか
			if( pParent->IsMousePointInBounds( gptParent ) == FALSE
				|| m_pLBPChild->IsMousePointInBounds( gptChild ) == FALSE ){

				// パネルに対してリリース処理を発行
				pParent->OnLButtonRelease( ulStatus, gptParent );
				m_pPrevLBPChild = m_pLBPChild;
				m_pLBPChild = NULL;
			}
		}
	}else if( m_pPrevLBPChild ){
		// 対象コントロールの所属するパネルを取得
		pParent = (GCPanel*)m_pPrevLBPChild->GetParent();

		// パネルの動作方式を取得
		pParent->GetReleaseType( &ucType);
		if( ucType == GSCREEN_RELEASE_TYPE_OUTOFROUND ){

			// マウスの座標をコントロールの左上を原点として変換
			m_pPrevLBPChild->GetBounds( &grBounds );
			memcpy( &grScreenBounds, &grBounds, sizeof(GRect) );
			m_pPrevLBPChild->ClientToScreen( &grScreenBounds );
			gptChild.nX = gptPoint.nX - (grScreenBounds.nXmin - grBounds.nXmin);
			gptChild.nY = gptPoint.nY - (grScreenBounds.nYmin - grBounds.nYmin);
			
			// マウスの座標をパネルの左上を原点として変換
			pParent->GetBounds( &grBounds );
			memcpy( &grScreenBounds, &grBounds, sizeof(GRect) );
			pParent->ClientToScreen( &grScreenBounds );
			gptParent.nX = gptPoint.nX - (grScreenBounds.nXmin - grBounds.nXmin);
			gptParent.nY = gptPoint.nY - (grScreenBounds.nYmin - grBounds.nYmin);
			
			// パネルの範囲内かつコントロールの範囲内にマウスが存在するかどうか
			if( pParent->IsMousePointInBounds( gptParent ) == TRUE 
				&& m_pPrevLBPChild->IsMousePointInBounds( gptChild ) == TRUE ){

				// パネルに対してプレス処理を発行
				pParent->OnLButtonPress( ulStatus, gptParent );
				m_pLBPChild = m_pPrevLBPChild;
				m_pPrevLBPChild = NULL;
			}
		}
	}

	/* スクリーンのコールバック呼び出し */
	if( OnMouseMove( ulStatus, gptPoint ) == FALSE ) {
		return TRUE;
	}

	/* フレームに対する処理 */
	if( MouseMoveFrame( ulStatus, gptPoint ) == TRUE ) {
		return TRUE;
	}

	/* パネルに対する処理 */
	if( MouseMovePanel( ulStatus, gptPoint ) == TRUE ) {
		return TRUE;
	}
	return TRUE;
}

/*	
 *
 *	<summary>		:	ポインティングデバイスクライアント領域移動処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント領域に対するポインティング
 *						デバイス移動処理を行う。
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成	
 */
long GCScreen::OnMouseMove( long ulStatus, GPoint gptPoint )
{
	return TRUE;
}

/*	
 *
 *	<summary>		:	ポインティングデバイス非クライアント領域移動処理
 *
 *	<parameter>		:	(i)long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの非クライアント領域に対するポインティング
 *						デバイス移動処理を行う。
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成	
 */
long GCScreen::OnNcMouseMove( long ulStatus, GPoint gptPoint )
{
	return TRUE;
}

/*
 *
 *	<summary>		:	関連付けされたGFrameオブジェクト左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *						
 *
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。
 *						関連付けされたGFrameオブジェクトに対する処理を
 *						呼び出している。
 *
 *	<exception>		:	
 *						
 *	
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成	
 */
long GCScreen::MouseMoveFrame( unsigned long ulStatus, GPoint gptPoint )
{
	GCFrame *pFrame	= NULL;
	GPoint gptChild;
	GRect grFrame;
	GRect grModal;

	if( m_pModal != NULL ){
		grModal = m_pModal->GetBounds();
		if( GRPointInRect( &gptPoint, &grModal ) ) {
			if( m_pModal->GetEnableStatus() ) {
				/* オブジェクトの左上を原点とする */
				gptChild = gptPoint;
				GPTOffsetPoint( &gptChild, 
								(short)( -m_pModal->GetXPosition() ), 
								(short)( -m_pModal->GetYPosition() ) );

				return m_pModal->MouseMove( ulStatus, gptChild );
			}
		}
		return TRUE;
	}

	pFrame = GetFrame();
	if( pFrame != NULL ){
		grFrame = pFrame->GetBounds();
		if( GRPointInRect( &gptPoint, &grFrame ) ){
			if( pFrame->GetEnableStatus() ){
				/* オブジェクトの左上を原点とする */
				gptChild = gptPoint;
				GPTOffsetPoint( &gptChild, 
								(short)(-pFrame->GetXPosition() ), 
								(short)(-pFrame->GetYPosition() ) );

				return pFrame->MouseMove( ulStatus, gptChild );
			}
		}
		if( pFrame->GetConsumableStatus() ){
			return TRUE;
		}
	}
	return FALSE;
}

/*
 *
 *	<summary>		:	関連付けパネル左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *						
 *
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。
 *						関連付けされたGCPanelオブジェクトに対する処理を
 *						呼び出している。
 *
 *	<exception>		:	
 *						
 *					
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成	
 */
long GCScreen::MouseMovePanel( unsigned long ulStatus, GPoint gptPoint )
{
	GPoint gptChild;
	GRect grPanel;
	long lReturnValue = TRUE;

	if( m_pPanel != NULL ){
		m_pPanel->GetBounds( &grPanel );
		if( GRPointInRect( &gptPoint, &grPanel ) ) {
			if( m_pPanel->GetEnableStatus() ) {
				/* オブジェクトの左上を原点とする */
				gptChild = gptPoint;
				GPTOffsetPoint( &gptChild, 
								(short)( -m_pPanel->GetXPosition() ), 
								(short)( -m_pPanel->GetYPosition() ) );

				return m_pPanel->MouseMove( ulStatus, gptChild );
			}
		}
		if( m_pPanel->GetConsumableStatus() ) {
			return TRUE;
		}
	}
	return FALSE;
}
#endif /* _ENABLE_MOUSEMOVE_ */

/*		
 *
 *	<summary>		:	左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	マウスイベント消費しない
 *						TRUE:	マウスイベント消費する
 *
 *	<description>	:	オブジェクトに対する左マウスボタンプレス処理を
 *						行う。クライアント領域に対する左マウスボタンプレス処
 *						理が呼ばれる。
 *						マウスイベントを消費しない場合にはFALSEを、
 *						マウスイベントを消費する場合にはTRUEを返す。
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成	
 */
long GCScreen::LButtonPress( unsigned long ulStatus, GPoint gptPoint )
{
	return OnLButtonPress( ulStatus, gptPoint );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。GCScreenオブジェクトでは
 *						関連付けされたGCPanelオブジェクトに対する処理
 *						関連付けされたGCFrameオブジェクトに対する処理
 *						を呼び出している。
 */
long GCScreen::OnLButtonPress( unsigned long ulStatus, GPoint gptPoint )
{
	/* フレームに対する処理 */
	if( LButtonPressFrame( ulStatus, gptPoint ) == TRUE ){
		return TRUE;
	}

	/* パネルに対する処理 */
	if( LButtonPressPanel( ulStatus, gptPoint ) == TRUE ){
		return TRUE;
	}

	return FALSE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	関連付けされたGCFrameオブジェクト左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。
 *						関連付けされたGCFrameオブジェクトに対する処理
 *						を呼び出している。
 */
long GCScreen::LButtonPressFrame( unsigned long ulStatus, GPoint gptPoint )
{
	long lRet;
	GCFrame *pFrame;
	GCBaseWindow *pModal;
	GPoint gptChild;
	GRect grFrame;
	GRect grModal;

	if( m_pModal != NULL ){
		pModal = m_pModal;
		pModal->GetBounds( &grModal );
		if( GRPointInRect( &gptPoint, &grModal ) ){
			if( pModal->GetEnableStatus() == TRUE ){
				/* オブジェクトの左上を原点とする */
				gptChild = gptPoint;
				GPTOffsetPoint( &gptChild, (short)-pModal->GetXPosition(), (short)-pModal->GetYPosition() );

				lRet = pModal->LButtonPress( ulStatus, gptChild );
				if( lRet == TRUE ){
					m_pOnLBPPanel = pModal;
					if( pModal->GetFocusStatus() == FALSE ){
						ChangeFocus( pModal );
					}
				}
			}
		}
		return TRUE;
	}

	pFrame = GetFrame();
	if( pFrame != NULL ){
		grFrame = pFrame->GetBounds();
		if( GRPointInRect( &gptPoint, &grFrame ) ){
			if( pFrame->GetEnableStatus() == TRUE ){
				/* オブジェクトの左上を原点とする */
				gptChild = gptPoint;
				GPTOffsetPoint( &gptChild, (short)(-pFrame->GetXPosition()), (short)(-pFrame->GetYPosition()) );

				lRet = pFrame->LButtonPress( ulStatus, gptChild );

				if( lRet == TRUE )
					m_pOnLBPPanel = pFrame;

				return lRet;
			}
		}
		if( pFrame->GetConsumableStatus() == TRUE ){
			return TRUE;
		}
	}
	return FALSE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	関連付けパネル左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。
 *						関連付けされたGCPanelオブジェクトに対する処理
 *						を呼び出している。
 */
long GCScreen::LButtonPressPanel( unsigned long ulStatus, GPoint gptPoint )
{
	GCPanel *pPanel;
	GPoint gptChild;
	GRect grPanel;
	long lReturnValue = TRUE;

	pPanel = GetPanel();
	if( pPanel != NULL ){
		grPanel = pPanel->GetBounds();
		if( pPanel->GetFocusStatus() == 0 ){
			GCWGetScreen()->ChangeFocus( pPanel );
		}
		if( GRPointInRect( &gptPoint, &grPanel ) ){
			if( pPanel->GetEnableStatus() == TRUE ){
				/* オブジェクトの左上を原点とする */
				gptChild = gptPoint;
				GPTOffsetPoint( &gptChild, (short)(-pPanel->GetXPosition()), (short)(-pPanel->GetYPosition()) );

				if( pPanel->PrePress( ulStatus, gptChild, &lReturnValue ) == TRUE ){
					pPanel->LButtonPress( ulStatus, gptChild );
				}

				m_pOnLBPPanel = pPanel;
			}
			return TRUE;
		}
		if( pPanel->GetConsumableStatus() == TRUE ){
			return TRUE;
		}
	}
	return FALSE;
}

/*	
 *
 *	<summary>		:	左マウスボタンリリース処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対する左マウスボタンリリース処理を行う。
 *						クライアント領域に対する左マウスボタンリリース処理が
 *						呼ばれる。
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成	
 */
void GCScreen::LButtonRelease( unsigned long ulStatus, GPoint gptPoint )
{
	OnLButtonRelease( ulStatus, gptPoint );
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
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンリリース処理を行う。GCScreenオブジェクト
 *						では関連付けされたGCPanelおよびGCFrameオブジェクト
 *						に対する処理を呼び出している。
 */
void GCScreen::OnLButtonRelease( unsigned long ulStatus, GPoint gptPoint )
{
	/* オブジェクトの左上を原点とする */
	if( m_pOnLBPPanel != NULL ){
		/* オブジェクトの左上を原点とする */
		GPTOffsetPoint( &gptPoint, (short)(-m_pOnLBPPanel->GetXPosition()), (short)(-m_pOnLBPPanel->GetYPosition()) );

		if( m_pOnLBPPanel->PreRelease( ulStatus, gptPoint ) == TRUE ){
			m_pOnLBPPanel->LButtonRelease( ulStatus, gptPoint );
		}

		m_pOnLBPPanel = NULL;
	}

	m_pLBPChild = NULL;
	m_pPrevLBPChild = NULL;
}

#ifdef _ENABLE_RBUTTON_
/*
 *
 *	<summary>		:	右マウスボタンプレス処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;			:ポインティングデバイスの座標位置
 *						
 *
 *	<return>		:	FALSE:	マウスイベント消費しない
 *						TRUE:	マウスイベント消費する
 *
 *	<description>	:	オブジェクトに対する右マウスボタンプレス処理を行う。
 *						クライアント領域に対する右マウスボタンプレス処理が
 *						呼ばれる。
 *						マウスイベントを消費しない場合にはFALSEを、
 *						マウスイベントを消費する場合にはTRUEを返す。
 *
 *	<exception>		:	
 *						
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成						
 */
long GCScreen::RButtonPress( unsigned long ulStatus, GPoint gptPoint )
{
	return OnRButtonPress( ulStatus, gptPoint );
}


/*
 *
 *	<summary>		:	クライアント領域右マウスボタンプレス処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *						
 *
 *	<return>		:	FALSE:	マウスイベント消費しない
 *						TRUE:	マウスイベント消費する
 *
 *	<description>	:	オブジェクトのクライアント領域に対する右マウス
 *						ボタンプレス処理を行う。
 *						マウスイベントを消費しない場合にはFALSEを、
 *						マウスイベントを消費する場合にはTRUEを返す。
 *
 *	<exception>		:	
 *						
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成	
 */
long GCScreen::OnRButtonPress( unsigned long ulStatus, GPoint gptPoint )
{
	/* フレームに対する処理 */
	if( RButtonPressFrame( ulStatus, gptPoint ) ) {
		return TRUE;
	}

	/* パネルに対する処理 */
	if( RButtonPressPanel( ulStatus, gptPoint ) ) {
		return TRUE;
	}
	return FALSE;
}


/*
 *
 *	<summary>		:	関連付けされたGFrameオブジェクト左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *						
 *
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。
 *						関連付けされたGFrameオブジェクトに対する処理を
 *						呼び出している。
 *
 *	<exception>		:	
 *						
 *						
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成	
 */
long GCScreen::RButtonPressFrame( unsigned long ulStatus, GPoint gptPoint )
{
	long lRet;
	GFrame *pFrame	= NULL;
	GPoint gptChild;
	GRect grFrame;
	GRect grModal;

	if( m_pModal != NULL ) {
		grModal = m_pModal->GetBounds();
		if( GRPointInRect( &gptPoint, &grModal ) ){
			if( m_pModal->GetEnableStatus() ) {
				/* オブジェクトの左上を原点とする */
				gptChild = gptPoint;
				GPTOffsetPoint( &gptChild, 
								(short)( -m_pModal->GetXPosition() ), 
								(short)( -m_pModal->GetYPosition() ) );

				lRet = m_pModal->RButtonPress( ulStatus, gptChild );
				if( lRet ) {
					m_pOnRBPPanel = m_pModal;
				}
			}
		}
		return TRUE;
	}

	pFrame = GetFrame();
	if( pFrame != NULL ){
		grFrame = pFrame->GetBounds();
		if( GRPointInRect( &gptPoint, &grFrame ) ) {
			if( pFrame->GetEnableStatus() ) {
				/* オブジェクトの左上を原点とする */
				gptChild = gptPoint;
				GPTOffsetPoint( &gptChild, 
								(short)(-pFrame->GetXPosition() ), 
								(short)(-pFrame->GetYPosition() ) );

				lRet = pFrame->RButtonPress( ulStatus, gptChild );

				if( lRet )
					m_pOnRBPPanel = (GPanel*)pFrame;

				return lRet;
			}
		}
		if( pFrame->GetConsumableStatus() ) {
			return TRUE;
		}
	}
	return FALSE;
}

/*
 *
 *	<summary>		:	関連付けパネル左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *						
 *
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。
 *						関連付けされたGCPanelオブジェクトに対する処理を
 *						呼び出している。
 *
 *	<exception>		:	
 *
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成	
 */
long GCScreen::RButtonPressPanel( unsigned long ulStatus, GPoint gptPoint )
{
	GPoint gptChild;
	GRect grPanel;
	long lReturnValue = TRUE;

	if( m_pPanel != NULL ){
		grPanel = m_pPanel->GetBounds();
		if( GRPointInRect( &gptPoint, &grPanel ) ) {
			if( m_pPanel->GetEnableStatus() ) {
				/* オブジェクトの左上を原点とする */
				gptChild = gptPoint;
				GPTOffsetPoint( &gptChild, 
								(short)(-m_pPanel->GetXPosition() ), 
								(short)(-m_pPanel->GetYPosition() ) );

				if( m_pPanel->PrePress( ulStatus, gptChild, &lReturnValue ) ) {
					m_pPanel->RButtonPress( ulStatus, gptChild );
				}

				m_pOnRBPPanel = m_pPanel;
				return TRUE;
			}
		}
		if( m_pPanel->GetConsumableStatus() ) {
			return TRUE;
		}
	}
	return FALSE;
}

 /*
 *
 *	<summary>		:	右マウスボタンリリース処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *						
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対する右マウスボタンリリース処理を行う。
 *						クライアント領域に対する右マウスボタンリリース処理が
 *						呼ばれる。
 *
 *	<exception>		:	
 *						
 *						
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成	
 */
void GCScreen::RButtonRelease( unsigned long ulStatus, GPoint gptPoint )
{
	OnRButtonRelease( ulStatus, gptPoint );
}


 /*
 *
 *	<summary>		:	クライアント領域右マウスボタンリリース処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *						
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント領域に対する右マウス
 *						ボタンリリース処理を行う。
 *
 *	<exception>		:	
 *						
 *						
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成	
 */
void GCScreen::OnRButtonRelease( unsigned long ulStatus, GPoint gptPoint )
{
	if( m_pOnRBPPanel != NULL ){
		/* オブジェクトの左上を原点とする */
		GPTOffsetPoint( &gptPoint, 
						(short)( -m_pOnRBPPanel->GetXPosition() ), 
						(short)( -m_pOnRBPPanel->GetYPosition() ) );

		if( m_pOnRBPPanel->PreRelease( ulStatus, gptPoint ) ) {
			m_pOnRBPPanel->RButtonRelease( ulStatus, gptPoint );
		}

		m_pOnRBPPanel = NULL;
	}
}
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	描画処理
 *
 *	<parameter>		:	(i)GCWDC *pDC:	;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのGM_PAINTメッセージに対する描画処理
 *						を行う。GCScreenクラスでは、リフレッシュ領域が
 *						登録されている場合にのみ再描画を行う。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCScreen::Paint( GCWDC *pDC )
{
//#ifdef CHECK_PARAMETER
//	if (pDC == NULL) {
//		int nCondition = 1;
//		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
//		GDSetGlobalError (GERROR_BAD_PARAMETER);
//		return;
//	}
//#endif
	if (pDC == NULL) {
		pDC = m_pDC;
	}

	/* 再描画領域があるか確認 */
	if( m_fRefresh == FALSE ){
		return;
	}

#ifdef	_MULTI_DIRTY_RECT_
#ifndef	_DISABLE_GLAYER_
	if( GetLayerStatus() == TRUE ){
		for( int i = 1; i <= m_usMaxLayer; i++ ){
			GDRRefreshDirtyRect( &m_gdrRefreshLayer[i-1] );
		}
	}else{
#endif /* _DISABLE_GLAYER_ */
		GDRRefreshDirtyRect( &m_gdrRefresh );
#ifndef	_DISABLE_GLAYER_
	}
#endif /* _DISABLE_GLAYER_ */
#endif//_MULTI_DIRTY_RECT_

	/* 描画開始 */
#ifndef	_DISABLE_GLAYER_
	if( GetLayerStatus() == TRUE ){
#ifdef	_MULTI_DIRTY_RECT_
		pDC->BeginDrawDirtyRectLayer( m_fRefreshLayer, m_grRefreshLayer, m_gdrRefreshLayer );
#else //_MULTI_DIRTY_RECT_
		pDC->BeginDrawLayer( m_fRefreshLayer, m_grRefreshLayer );
#endif//_MULTI_DIRTY_RECT_
	}else{
#endif /* _DISABLE_GLAYER_ */
#ifdef _MULTI_DIRTY_RECT_
		pDC->BeginDrawDirtyRect( &m_grRefresh, &m_gdrRefresh );
#else //_MULTI_DIRTY_RECT_
		pDC->BeginDraw( &m_grRefresh );
#endif//_MULTI_DIRTY_RECT_
#ifndef	_DISABLE_GLAYER_
	}
#endif /* _DISABLE_GLAYER_ */

	/* 再描画フラグを落とす */
	m_fRefresh = FALSE;

#ifndef	_DISABLE_GLAYER_
	if( GetLayerStatus() == TRUE ){
		for( int i = 1; i <= m_usMaxLayer; i++ ){
			m_fRefreshLayer[i-1] = FALSE;
		}
	}
#endif /* _DISABLE_GLAYER_ */



	OnNcDraw( pDC );
	OnDraw( pDC );

	/* 描画終了 */
#ifndef	_DISABLE_GLAYER_
	if( GetLayerStatus() == TRUE ){
#ifdef	_MULTI_DIRTY_RECT_
		pDC->EndDrawDirtyRectLayer();
#else //_MULTI_DIRTY_RECT_
		pDC->EndDrawLayer();
#endif//_MULTI_DIRTY_RECT_
	}else{
#endif /* _DISABLE_GLAYER_ */
#ifdef	_MULTI_DIRTY_RECT_
		pDC->EndDrawDirtyRect();
#else //_MULTI_DIRTY_RECT_
		pDC->EndDraw();
#endif//_MULTI_DIRTY_RECT_
#ifndef	_DISABLE_GLAYER_
	}
#endif /* _DISABLE_GLAYER_ */
	if( m_fRefresh == FALSE ){
		ClearDrawStatus();
#ifdef	_MULTI_DIRTY_RECT_
#ifndef	_DISABLE_GLAYER_
		if( GetLayerStatus() == TRUE ){
			for( int i = 1; i <= m_usMaxLayer; i++ ){
				GDRClearDirtyRect( &m_gdrRefreshLayer[i-1] );
			}
		}
		else{
#endif /* _DISABLE_GLAYER_ */
			GDRClearDirtyRect( &m_gdrRefresh );
#ifndef	_DISABLE_GLAYER_
		}
#endif /* _DISABLE_GLAYER_ */
#endif//_MULTI_DIRTY_RECT_
	}

	if( m_nActive == 0 ){
		m_nActive = 1;
	}

	Active();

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
 *	<description>	:	オブジェクトのクライアント領域の描画処理を行う。
 *						GCScreenオブジェクトでは、関連付けされている
 *						GCPanelオブジェクトの描画処理を呼び出している。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCScreen::OnDraw( GCWDC *pDC )
{
#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

#if 0
	DrawBackGround( pDC );	/* 背景		*/
	DrawPanel( pDC );		/* パネル	*/
	DrawFrame( pDC );		/* フレーム	*/
#else
	long l;
	long lChild;
	GCBaseWindow *pChild;
	GCBaseWindow **pWinArray;
	GCBaseWindowList *pWindowList;
	GCFrame *pFrame;
	GCPanel *pPanel;
	long lPos;
	GRect grClip;
#ifdef	_MULTI_DIRTY_RECT_
	int j;
	short fDrawForce[GMEM_SPACE_GWIN_WINDOW_PLANE_NUM + 1][2];
#endif//_MULTI_DIRTY_RECT_
	// 2004.08.31 mod by ILC 透過ウィンドウ >>
	int fNoDrawWindow = FALSE;
	GRect grNoDrawWindowBounds;
	GRect grInceptRect;
	// 2004.08.31 mod by ILC 透過ウィンドウ <<
	GRect grWindowBounds;
	GRect grWindowUnion;
	short	fChangeLocale;

#ifdef	_MULTI_DIRTY_RECT_	
	memset( fDrawForce, 0, sizeof(short)*(GMEM_SPACE_GWIN_WINDOW_PLANE_NUM + 1)*2 );	
#endif//_MULTI_DIRTY_RECT_

	// ウィンドウ個数取得
	pFrame = GetFrame();
	pPanel = GetPanel();
	pWindowList = pFrame->GetChildList();
	lChild = pWindowList->Count();
	if( pPanel != NULL ){
		lChild++;
	}

	// ウィンドウ配列作成
	pWinArray = (GCBaseWindow**)GMMemoryAlloc( GMEM_SPACE_GWIN, 0, sizeof(GCBaseWindow*)*lChild );
	if( pWinArray == NULL ){
		return;
	}

	lPos = 0;

	/* リストの検索位置を初期化 */
	if( pWindowList->FindLastItem() == FALSE ){
		return;
	}

	/* GResorceからロケール変更の有り無しを取得する	*/
	fChangeLocale = GRCGetLocaleChangeStatus();

	/* リストの検索処理 */
	while( pWindowList->FindPrevItem( &pChild ) == TRUE ){
		/* 子オブジェクトの削除 */
		pWinArray[lPos] = pChild;
		if(fChangeLocale) {
			// GWindowオブジェクトにロケール変更を通知する
			// (アニメーション用キャッシュを破棄するために
			//  GFrameAnimationPanel内で使用する)
			((GCWindow *)pWinArray[lPos])->SetLocaleChangeStatus();
		}
		lPos++;

		if( CheckTransparentWindow( (GCWindow*)pChild ) == TRUE ){
			pChild->GetBounds( &grWindowBounds );
			if( fNoDrawWindow != TRUE ){
				/* 最初の透過ウィンドウのためそのままコピー */
				grNoDrawWindowBounds = grWindowBounds;
			}else{
				/* 2つめ以降の透過ウィンドウのため結合 */
				GRUnionRect( &grNoDrawWindowBounds, &grWindowBounds, &grWindowUnion );
				grNoDrawWindowBounds = grWindowUnion;
			}
			/* 透過ウィンドウあり */
			fNoDrawWindow = TRUE;
		}
	}
	
	/* パネルをリストに追加 */
	if( pPanel != NULL ){
		pWinArray[lPos] = pPanel;
		if(fChangeLocale) {
			// GPanelオブジェクトにロケール変更を通知する
			// (アニメーション用キャッシュを破棄するために
			//  GFrameAnimationPanel内で使用する)
			((GCPanel *)pWinArray[lPos])->SetLocaleChangeStatus();
		}
	}

#ifndef	_MULTI_DIRTY_RECT_
#ifndef	_DISABLE_GLAYER_
	if( GetLayerStatus() == TRUE ){
		for( int i = 1; i <= m_usMaxLayer; i++ ){
			if( GetDrawForceStatusLayer( (short)i ) == TRUE ){
				for( l = 0; l < lChild; l++ ){
					pWinArray[l]->SetRedrawStatusLayer( (short)i, TRUE );
					pWinArray[l]->SetDrawForceStatusLayer( (short)i, TRUE );
				}
			}
		}
	}else{
#endif /* _DISABLE_GLAYER_ */
		if( GetDrawForceStatus() == TRUE ){
			for( l = 0; l < lChild; l++ ){
				pWinArray[l]->SetRedrawStatus( TRUE );
				pWinArray[l]->SetDrawForceStatus( TRUE );
			}
		}
#ifndef	_DISABLE_GLAYER_
	}
#endif /* _DISABLE_GLAYER_ */
#endif//_MULTI_DIRTY_RECT_

	pDC->GetClipRect( &grClip );
#ifndef	_DISABLE_GLAYER_
	if( GetLayerStatus() == TRUE ){
		for( int i = 0; i < m_usMaxLayer; i++ ){
			pDC->SetLayer( (short)(i + 1) );
#ifdef	_MULTI_DIRTY_RECT_
#if 0
			for( j = 0; j < GDRGetDirtyRectNum( &m_gdrRefreshLayer[i] ); j++ ){
				if( GDRGetDrawForce(  &m_gdrRefreshLayer[i] )[j] != GW_REFRESH_BGNOERASE ){
					for( l = 0; l < lChild; l++ ){
						fDrawForce[l][0] = pWinArray[l]->GetRedrawStatusLayer( (unsigned short)(i+1) );
						fDrawForce[l][1] = pWinArray[l]->GetDrawForceStatusLayer( (unsigned short)(i+1) );
						pWinArray[l]->SetRedrawStatusLayer( (unsigned short)(i+1), TRUE );
						pWinArray[l]->SetDrawForceStatusLayer( (unsigned short)(i+1), TRUE );
					}
				}
				m_pDC->SetClipRect( &GDRGetDirtyRect( &m_gdrRefreshLayer[i] )[j] );
				OnDrawWindow( pDC, 0, lChild, 0, pWinArray, &GDRGetDirtyRect( &m_gdrRefreshLayer[i] )[j] );
				if( GDRGetDrawForce(  &m_gdrRefreshLayer[i] )[j] != GW_REFRESH_BGNOERASE ){
					for( l = 0; l < lChild; l++ ){
						pWinArray[l]->SetRedrawStatusLayer( (unsigned short)(i+1), fDrawForce[l][0] );
						pWinArray[l]->SetDrawForceStatusLayer( (unsigned short)(i+1), fDrawForce[l][1] );
					}
				}
			}
#else
		for( j = 0; j < GDRGetDirtyRectNum( &m_gdrRefreshLayer[i] ); j++ ){
			// 2004.08.31 mod by ILC 透過ウィンドウ >>
			if( fNoDrawWindow == TRUE 
				&& GRInceptRect( &GDRGetDirtyRect( &m_gdrRefreshLayer[i] )[j], &grNoDrawWindowBounds, &grInceptRect ) == TRUE ){
				for( l = 0; l < lChild; l++ ){
					fDrawForce[l][0] = pWinArray[l]->GetRedrawStatusLayer( (unsigned short)(i+1) );
					fDrawForce[l][1] = pWinArray[l]->GetDrawForceStatusLayer( (unsigned short)(i+1) );
					pWinArray[l]->SetRedrawStatusLayer( (unsigned short)(i+1), TRUE );
					pWinArray[l]->SetDrawForceStatusLayer( (unsigned short)(i+1), TRUE );
				}
				m_pDC->SetClipRect( &GDRGetDirtyRect( &m_gdrRefreshLayer[i] )[j] );
				DrawPanel( pDC );			/* パネル	*/
				DrawFrame( pDC );			/* フレーム	*/
				for( l = 0; l < lChild; l++ ){
					pWinArray[l]->SetRedrawStatusLayer( (unsigned short)(i+1), fDrawForce[l][0] );
					pWinArray[l]->SetDrawForceStatusLayer( (unsigned short)(i+1), fDrawForce[l][1] );
				}
			}else{
			// 2004.08.31 mod by ILC 透過ウィンドウ <<
				if( GDRGetDrawForce(  &m_gdrRefreshLayer[i] )[j] != GW_REFRESH_BGNOERASE ){
					for( l = 0; l < lChild; l++ ){
						fDrawForce[l][0] = pWinArray[l]->GetRedrawStatusLayer( (unsigned short)(i+1) );
						fDrawForce[l][1] = pWinArray[l]->GetDrawForceStatusLayer( (unsigned short)(i+1) );
						pWinArray[l]->SetRedrawStatusLayer( (unsigned short)(i+1), TRUE );
						pWinArray[l]->SetDrawForceStatusLayer( (unsigned short)(i+1), TRUE );
					}
				}
				m_pDC->SetClipRect( &GDRGetDirtyRect( &m_gdrRefreshLayer[i] )[j] );
				OnDrawWindow( pDC, 0, lChild, 0, pWinArray, &GDRGetDirtyRect( &m_gdrRefreshLayer[i] )[j] );
				if( GDRGetDrawForce(  &m_gdrRefreshLayer[i] )[j] != GW_REFRESH_BGNOERASE ){
					for( l = 0; l < lChild; l++ ){
						pWinArray[l]->SetRedrawStatusLayer( (unsigned short)(i+1), fDrawForce[l][0] );
						pWinArray[l]->SetDrawForceStatusLayer( (unsigned short)(i+1), fDrawForce[l][1] );
					}
				}
			// 2004.08.31 mod by ILC 透過ウィンドウ >>
			}
			// 2004.08.31 mod by ILC 透過ウィンドウ <<
		}
#endif
#else //_MULTI_DIRTY_RECT_
			pDC->SetClipRect( &m_grRefreshLayer[i] );
			OnDrawWindow( pDC, 0, lChild, 0, pWinArray, &m_grRefreshLayer[i] );
#endif//_MULTI_DIRTY_RECT_
		}
	}else{
#endif /* _DISABLE_GLAYER_ */
#ifdef	_MULTI_DIRTY_RECT_
		for( j = 0; j < GDRGetDirtyRectNum( &m_gdrRefresh ); j++ ){
			m_pDC->SetClipRect( &GDRGetDirtyRect( &m_gdrRefresh )[j] );
			// 2004.08.31 mod by ILC 透過ウィンドウ >>
			if( fNoDrawWindow == TRUE 
				&& GRInceptRect( &GDRGetDirtyRect( &m_gdrRefresh )[j], &grNoDrawWindowBounds, &grInceptRect ) == TRUE ){
				for( l = 0; l < lChild; l++ ){
					fDrawForce[l][0] = pWinArray[l]->GetRedrawStatus();
					fDrawForce[l][1] = pWinArray[l]->GetDrawForceStatus();
					pWinArray[l]->SetRedrawStatus( TRUE );
					pWinArray[l]->SetDrawForceStatus( TRUE );
				}
				DrawPanel( pDC );			/* パネル	*/
				DrawFrame( pDC );			/* フレーム	*/
				for( l = 0; l < lChild; l++ ){
					pWinArray[l]->SetRedrawStatus( fDrawForce[l][0] );
					pWinArray[l]->SetDrawForceStatus( fDrawForce[l][1] );
				}
			}else{
			// 2004.08.31 mod by ILC 透過ウィンドウ <<
				if( GDRGetDrawForce(  &m_gdrRefresh )[j] != GW_REFRESH_BGNOERASE ){
					for( l = 0; l < lChild; l++ ){
						fDrawForce[l][0] = pWinArray[l]->GetRedrawStatus();
						fDrawForce[l][1] = pWinArray[l]->GetDrawForceStatus();
						pWinArray[l]->SetRedrawStatus( TRUE );
						pWinArray[l]->SetDrawForceStatus( TRUE );
					}
				}
				OnDrawWindow( pDC, 0, lChild, 0, pWinArray, &GDRGetDirtyRect( &m_gdrRefresh )[j] );
				if( GDRGetDrawForce(  &m_gdrRefresh )[j] != GW_REFRESH_BGNOERASE ){
					for( l = 0; l < lChild; l++ ){
						pWinArray[l]->SetRedrawStatus( fDrawForce[l][0] );
						pWinArray[l]->SetDrawForceStatus( fDrawForce[l][1] );
					}
				}
			// 2004.08.31 mod by ILC 透過ウィンドウ >>
			}
			// 2004.08.31 mod by ILC 透過ウィンドウ <<
		}
#else //_MULTI_DIRTY_RECT_
		if( fNoDrawWindow == TRUE 
			&& GRInceptRect( &grClip, &grNoDrawWindowBounds, &grInceptRect ) == TRUE ){
			DrawPanel( pDC );			/* パネル	*/
			DrawFrame( pDC );			/* フレーム	*/
		}else{
			OnDrawWindow( pDC, 0, lChild, 0, pWinArray, &grClip );
		}
#endif//_MULTI_DIRTY_RECT_
#ifndef	_DISABLE_GLAYER_
	}
#endif /* _DISABLE_GLAYER_ */

	for( l = 0; l < lChild; l++ ){
		/*  判定条件追加 >> */
		if( m_fRefresh ==FALSE ){
			pWinArray[l]->ClearDrawStatus();
		}
		/*  判定条件追加 << */
	}

	// メモリ解放
	if( pWinArray ){
		GMMemoryFree( GMEM_SPACE_GWIN, 0, pWinArray );
	}
#endif
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ウィンドウ描画処理
 *
 *	<parameter>		:	(i)GCWDC *pDC;	:描画コンテキスト
 *						(i)long lStart;	:開始ウィンドウ深度
 *						(i)long lEnd;	:終了ウィンドウ深度
 *						(i)long lNow;	:現在ウィンドウ深度
 *						(i)GCBaseWindow **pWinArray;	:描画ウィンドウ配列
 *						(i)GRect *pClip;:描画領域
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント領域の描画処理を行う。
 *						GCScreenオブジェクトでは、関連付けされている
 *						GCPanelオブジェクトの描画処理を呼び出している。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCScreen::OnDrawWindow( GCWDC *pDC, long lStart, long lEnd, long lNow, GCBaseWindow **pWinArray, GRect *pClip )
{
	short nRNum;
	GRect grBounds;
	GRect grOldClip,grWk,grDest[4];

#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pWinArray == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pClip == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	if( lNow >= lEnd ){
		if( pDC->InceptClipRect( pClip, &grOldClip ) == FALSE ){
			return;
		}
		DrawBackGround( pDC );
		pDC->SetClipRect( &grOldClip );
		return;
	}

	pWinArray[lNow]->GetBounds( &grBounds );
#ifndef	_DISABLE_GLAYER_
	if(	 ( GetLayerStatus() == FALSE || (  GetLayerStatus() == TRUE && pWinArray[lNow]->GetLayerID() <= pDC->GetLayer() ) ) &&
		( pWinArray[lNow]->GetVisibleStatus() == TRUE && 
			GRInceptRect( &grBounds, pClip, &grWk ) == TRUE ) ) {
#else	/* _DISABLE_GLAYER_ */
	if(	 ( pWinArray[lNow]->GetVisibleStatus() == TRUE && 
			GRInceptRect( &grBounds, pClip, &grWk ) == TRUE ) ) {
#endif /* _DISABLE_GLAYER_ */
		//if( pWinArray[lNow]->GetStyleStatus( GW_STYLE_REDRAW ) == TRUE && lNow >= lStart ){
		if( lNow >= lStart ){
			/* オブジェクトの左上を原点とする */
			// 2004.08.17 mod by ILC GEN2ALL-43 >>
			if( pDC->InceptClipRect( &grWk, &grOldClip ) == TRUE ){
				pDC->OffsetOrigin( (short)(-pWinArray[lNow]->GetXPosition()), (short)(-pWinArray[lNow]->GetYPosition()) );
				if( pWinArray[lNow]->PrePaint( pDC ) == TRUE ){
					pWinArray[lNow]->Paint( pDC );
				}
				/* オブジェクトの左上を原点とする */
				pDC->OffsetOrigin( pWinArray[lNow]->GetXPosition(), pWinArray[lNow]->GetYPosition() );
				pDC->SetClipRect( &grOldClip );
			}
			// 2004.08.17 mod by ILC GEN2ALL-43 <<
		}
		/***  残り ***/
		nRNum = GRRestRect(pClip, &grWk ,grDest );
		if(nRNum == 0){
			return;
		}
		if(nRNum >= 1)	OnDrawWindow(pDC, lStart, lEnd, lNow + 1, pWinArray, &grDest[0]);
		if(nRNum >= 2)	OnDrawWindow(pDC, lStart, lEnd, lNow + 1, pWinArray, &grDest[1]);
		if(nRNum >= 3)	OnDrawWindow(pDC, lStart, lEnd, lNow + 1, pWinArray, &grDest[2]);
		if(nRNum >= 4)	OnDrawWindow(pDC, lStart, lEnd, lNow + 1, pWinArray, &grDest[3]);

	}else{
		OnDrawWindow( pDC, lStart, lEnd, lNow + 1, pWinArray, pClip );
	}
}


/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	関連付けパネル描画処理
 *
 *	<parameter>		:	(i)GCWDC *pDC:	;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCScreenオブジェクトに関連付けしているGCPanel
 *						オブジェクトの描画処理を行う。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCScreen::DrawFrame( GCWDC *pDC )
{
	GCFrame *pFrame;
//	GRect grBounds;

#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	pFrame = GetFrame();
	if( pFrame != NULL &&  pFrame->GetVisibleStatus() == TRUE ){
//		grBounds = pFrame->GetBounds();
		/* オブジェクトの左上を原点とする */
		pDC->OffsetOrigin( (short)(-pFrame->GetXPosition()), (short)(-pFrame->GetYPosition()) );
		pFrame->Paint( pDC );
		/* オブジェクトの左上を原点とする */
		pDC->OffsetOrigin( pFrame->GetXPosition(), pFrame->GetYPosition() );
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	関連付けしているGCPanelオブジェクト描画処理
 *
 *	<parameter>		:	(i)GCWDC *pDC:	;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCScreenオブジェクトに関連付けしているGCPanel
 *						オブジェクトの描画処理を行う。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCScreen::DrawPanel( GCWDC *pDC )
{
	GCPanel *pPanel;
//	GRect grBounds;

#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	pPanel = GetPanel();
	if( pPanel != NULL &&  pPanel->GetVisibleStatus() == TRUE ){
//		grBounds = pPanel->GetBounds();
		/* オブジェクトの左上を原点とする */
		pDC->OffsetOrigin( (short)(-pPanel->GetXPosition()), (short)(-pPanel->GetYPosition()) );
		if( pPanel->PrePaint( pDC ) == TRUE ){
			pPanel->Paint( pDC );
		}
		/* オブジェクトの左上を原点とする */
		pDC->OffsetOrigin( pPanel->GetXPosition(), pPanel->GetYPosition() );
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	背景描画処理
 *
 *	<parameter>		:	(i)GCWDC *pDC:	;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCScreenオブジェクトの背景の描画を行う。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCScreen::DrawBackGround(  GCWDC *pDC )
{
	GRect grClient;

#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

#ifndef	_DISABLE_GLAYER_
	/* レイヤが異なる場合の処理 */
	if( GetLayerStatus() == TRUE ){
		GLayer glParam;

		if( GetDrawForceStatus() == FALSE ){
			return;
		}

		HGDRAW hDraw = pDC->GetHGDRAW();

		GDGetLayerParam( hDraw, &glParam );

		/* クライアント領域取得 */
		grClient = GetClientRect();

		/* 背景描画	*/
		GDSetPenColor( hDraw, NO_DRAW_COLOR );
		GDSetFillAttribute( hDraw,FILL_BACK_COLOR, glParam.gcTransparentColor, glParam.gcTransparentColor );
		GDDrawRect( hDraw, &grClient );

		return;
	}
#endif /* _DISABLE_GLAYER_ */

	if( GetDrawForceStatus() == FALSE ){
		return;
	}

	HGDRAW hDraw = pDC->GetHGDRAW();

	grClient = GetClientRect();

	/* 背景描画	*/
	GDSetPenColor( hDraw, NO_DRAW_COLOR );
	GDSetBrush( hDraw, &m_gdBackGroundDesign.gbBrush );
	GDDrawRect( hDraw, &grClient );

	/* 背景イメージ表示 */
	if( m_gdBackGroundDesign.usImageID > 0 )
		GDDrawImageResource( hDraw, m_gdBackGroundDesign.usImageID, 0, 0, GetWidth(), GetHeight() );

}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	イベント配送処理
 *
 *	<parameter>		:	(i)GEventMessage *gemMsgt;	:イベントメッセージ
 *
 *	<return>		:	対応するイベントの戻り値
 *
 *	<description>	:	イベントに応じて各オブジェクトのメッセージ
 *						プロシージャを呼び出す。
 *
 *	<exception>		:	gemMsgがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GCScreen::DispatchMessage( GEventMessage *gemMsg )
{
#ifdef CHECK_PARAMETER
	if (gemMsg == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	if( gemMsg->pvTarget != NULL ){
		/* 配布先あり */
		return ((GCBaseWindow*)gemMsg->pvTarget)->MessageProcedure( 
								(unsigned short)gemMsg->ulMessage, gemMsg->lLParam, gemMsg->lUParam );
	}else{
		/* 配布先なし */
		return GCWGetScreen()->MessageProcedure( (unsigned short)gemMsg->ulMessage, 
									gemMsg->lLParam, gemMsg->lUParam );
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域再描画領域登録
 *
 *	<parameter>		:	(i)GRect *pRefreshRect;	:再描画を行う領域
 *													(クライアント座標)
 *						(i)short fErase;		:背景描画有無(将来拡張用)
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント座標での再描画領域を
 *						登録する。nEraseにより背景の再描画の有無を選択
 *						する。
 *
 *	<exception>		:	pRefreshRectがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCScreen::AddRefreshRect( GRect *pRefreshRect, short fErase )
{
#if 0
	GRect grRefresh;

//#ifdef CHECK_PARAMETER
//	if (pRefreshRect == NULL) {
//		int nCondition = 1;
//		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
//		GDSetGlobalError (GERROR_BAD_PARAMETER);
//		return;
//	}
//#endif

	if( pRefreshRect == NULL ){
		m_fRefresh = TRUE;
		grRefresh = GetBounds();
	}else{
		if( m_fRefresh == FALSE ){
			m_fRefresh = TRUE;
			grRefresh = *pRefreshRect;
		}else{
			GRUnionRect( &m_grRefresh, pRefreshRect, &grRefresh );
		}
	}
	m_grRefresh = grRefresh;

	GESetEvent( GECreateEventMessage( GM_PAINT, this, (long)m_pDC, 0 ), TRUE );
#else
#ifndef	_DISABLE_GLAYER_
	if( GetLayerStatus() == TRUE ){
		AddDirtyRectLayer( 0, pRefreshRect, fErase );
	}else{
#endif /* _DISABLE_GLAYER_ */
		AddDirtyRect( pRefreshRect, fErase );
#ifndef	_DISABLE_GLAYER_
	}
#endif /* _DISABLE_GLAYER_ */
#endif
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	背景デザイン設定
 *
 *	<parameter>		:	(i)GDesign* pDesign;	:背景デザインへのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	背景デザインとしてpDesignを設定する。
 *
 *	<exception>		:	pDesignがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCScreen::SetBackGroundDesign( GDesign* pDesign )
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
	if( &m_gdBackGroundDesign != pDesign ){
	// 2004.08.04 mod by ILC GEN2ALL-37 <<
	if( ( m_gdBackGroundDesign.gbBrush.nFillPattern == pDesign->gbBrush.nFillPattern) &&
		( m_gdBackGroundDesign.gbBrush.gcForeColor == pDesign->gbBrush.gcForeColor) &&
		( m_gdBackGroundDesign.gbBrush.gcBackColor == pDesign->gbBrush.gcBackColor) &&
		( m_gdBackGroundDesign.usImageID == pDesign->usImageID) ){
		return;
	}
	// 2004.08.04 mod by ILC GEN2ALL-37 >>
	}
	// 2004.08.04 mod by ILC GEN2ALL-37 <<
#endif

	m_gdBackGroundDesign = *pDesign;
	
	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	背景デザイン取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	背景デザインへのポインタ
 *
 *	<description>	:	背景デザインへのポインタを取得する。
 */
GDesign* GCScreen::GetBackGroundDesign()
{
	return &m_gdBackGroundDesign;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	システムフォントリソースID設定
 *
 *	<parameter>		:	(i)unsigned short usID;	:フォントリソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	システムフォントのリソースIDを設定する。
 *						設定後、全画面を再描画領域として登録する。
 */
void GCScreen::SetSystemFontID( unsigned short usID )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_usSystemFontID == usID ){
		return;
	}
#endif
	m_usSystemFontID = usID;
	
	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	システムフォントリソースID取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	フォントリソースID
 *
 *	<description>	:	システムフォントのリソースIDを取得する
 */
unsigned short GCScreen::GetSystemFontID()
{
	return m_usSystemFontID;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	システム立体枠リソースID設定
 *
 *	<parameter>		:	(i)unsigned short usID;	:立体枠リソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	システム立体枠のリソースIDを設定する。
 *						設定後、全画面を再描画領域として登録する。
 */
/* 色環境 2007/06/14 >> */
void GCScreen::SetSystemBorderID( unsigned short usLayerID, unsigned short usID )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_usSystemBorderID[usLayerID] == usID ){
		return;
	}
#endif
	m_usSystemBorderID[usLayerID] = usID;
	
	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}
/* 色環境 2007/06/14 << */

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	システム立体枠リソースID取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	立体枠リソースID
 *
 *	<description>	:	システム立体枠のリソースID設定を取得する。
 */
/* 色環境 2007/06/14 >> */
unsigned short GCScreen::GetSystemBorderID( unsigned short usLayerID )
{
	return m_usSystemBorderID[usLayerID];
}
/* 色環境 2007/06/14 << */

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	システム前景色設定
 *
 *	<parameter>		:	(i)GColor gcColor;	:前景色
 *
 *	<return>		:	なし
 *
 *	<description>	:	システム前景色を設定する。
 *						設定後、全画面を再描画領域として登録する。
 */
/* 色環境 2007/06/14 >> */
void GCScreen::SetSystemForeColor( unsigned short usLayerID, GColor gcColor )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_gcSystemForeColor[usLayerID] == gcColor ){
		return;
	}
#endif
	m_gcSystemForeColor[usLayerID] = gcColor;
	
	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}
/* 色環境 2007/06/14 << */

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	システム前景色取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	システム前景色
 *
 *	<description>	:	システム前景色を取得する。
 */
/* 色環境 2007/06/14 >> */
GColor GCScreen::GetSystemForeColor( unsigned short usLayerID )
{
	return m_gcSystemForeColor[usLayerID];
}
/* 色環境 2007/06/14 << */

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	システム背景色設定
 *
 *	<parameter>		:	(i)GColor gcColor;	:背景色
 *
 *	<return>		:	なし
 *
 *	<description>	:	システム背景色を設定する。
 *						設定後、全画面を再描画領域として登録する。
 */
/* 色環境 2007/06/14 >> */
void GCScreen::SetSystemBackColor( unsigned short usLayerID ,  GColor gcColor )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_gcSystemBackColor[usLayerID] == gcColor ){
		return;
	}
#endif
	m_gcSystemBackColor[usLayerID] = gcColor;
	
	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}
/* 色環境 2007/06/14 << */

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	システム背景色取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	システム背景色
 *
 *	<description>	:	システム背景色を取得する。
 */
/* 色環境 2007/06/14 >> */
GColor GCScreen::GetSystemBackColor( unsigned short usLayerID )
{
	return m_gcSystemBackColor[usLayerID];
}
/* 色環境 2007/06/14 << */

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	システムアクティブ色設定
 *
 *	<parameter>		:	(i)GColor gcColor;	:アクティブ色
 *
 *	<return>		:	なし
 *
 *	<description>	:	システムアクティブ色を設定する。
 *						設定後、全画面を再描画領域として登録する。
 */
/* 色環境 2007/06/14 >> */
void GCScreen::SetSystemActiveColor( unsigned short usLayerID, GColor gcColor )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_gcSystemActiveColor[usLayerID] == gcColor ){
		return;
	}
#endif
	m_gcSystemActiveColor[usLayerID] = gcColor;
	
	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}
/* 色環境 2007/06/14 << */

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	システムアクティブ色取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	システムアクティブ色
 *
 *	<description>	:	システムアクティブ色を取得する。
 */
/* 色環境 2007/06/14 >> */
GColor GCScreen::GetSystemActiveColor( unsigned short usLayerID )
{
	return m_gcSystemActiveColor[usLayerID];
}
/* 色環境 2007/06/14 << */

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	システム非アクティブ色設定
 *
 *	<parameter>		:	(i)GColor gcColor;	:非アクティブ色
 *
 *	<return>		:	なし
 *
 *	<description>	:	システム非アクティブ色を設定する。
 *						設定後、全画面を再描画領域として登録する。
 */
/* 色環境 2007/06/14 >> */
void GCScreen::SetSystemInactiveColor( unsigned short usLayerID, GColor gcColor )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_gcSystemInactiveColor[usLayerID] == gcColor ){
		return;
	}
#endif
	m_gcSystemInactiveColor[usLayerID] = gcColor;
	
	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}
/* 色環境 2007/06/14 << */

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	システム非アクティブ色取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	システム非アクティブ色
 *
 *	<description>	:	システム非アクティブ色を取得する。
 */
/* 色環境 2007/06/14 >> */
GColor GCScreen::GetSystemInactiveColor( unsigned short usLayerID )
{
	return m_gcSystemInactiveColor[usLayerID];
}
/* 色環境 2007/06/14 << */

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス変更
 *
 *	<parameter>		:	GCBaseWindow *pNewObject;	:フォーカスを取得するオブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	フォーカスを指定のオブジェクトに当てる。
 *
 *	<exception>		:	pNewObjectがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCScreen::ChangeFocus( GCBaseWindow *pNewObject )
{
//#ifdef CHECK_PARAMETER
//	if (pNewObject == NULL) {
//		int nCondition = 1;
//		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
//		GDSetGlobalError (GERROR_BAD_PARAMETER);
//		return;
//	}
//#endif

	/* すでにフォーカスがあたっているか? */
	if( m_pFocus == pNewObject ){ 
		/* あたっているため無処理 */
		return;
	}
	/* 無効状態のオブジェクトにはフォーカス当てない */
	if( pNewObject != NULL && pNewObject->GetEnableStatus() == FALSE ){
		/* フォーカスを受け取らないオブジェクトのため無処理 */
		return;
	}

	/* フォーカス消滅 */
	if( m_pFocus != NULL ){
		m_pFocus->KillFocus();
	}
	m_pFocus = pNewObject;
	/* フォーカス設定 */
	if( pNewObject != NULL ){
		pNewObject->SetFocus();
	}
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
 *						管理するフォーカスオブジェクトがキーイベントを消費
 *						しない場合にはFALSEを、消費する場合にはTRUEを返す。
 *
 *	<histroy>		:	1.00          関数作成		
 *
 *						1.60('06.10.11)	K. Hara
 *							- PrekeyPressの実装が仕様通りに行われていなかったので
 *							  ロジックの見直しを実施
 *
 */
long GCScreen::KeyPress( unsigned short usKeyCode, unsigned long ulStatus )
{
	long lReturnValue = TRUE;
	GCBaseWindow *	pObject;
	GCBaseWindow *	pEnableObject;

	GCBaseWindowList	ChildList;

	/*							*/
	m_pKeyPress = NULL;

	/*							*/
	pObject = m_pFocus;

	/* 入力不可のオブジェクトが確認する */
	pEnableObject = pObject;
	while(pObject != NULL && pObject != this) {
		if(pObject->GetEnableStatus() == FALSE) {
			/* オブジェクトがキー処理を拒否したため管理する親オブジェクトに対象変更 */
			pObject = pObject->GetParent();
			pEnableObject = pObject;
			continue;
		}
		pObject = pObject->GetParent();
	}
	pObject = pEnableObject;

	/* 現在のオブジェクトから親を辿って以下のオブジェクトのリストを作成	*/
	/*	1.GUSERWINDOW(GPanel/GWindow/GSVFrane)							*/
	/*	2.GCONTROL(GButton/GLabel/etc.)									*/
	while(pObject != NULL) {
		/* 自オブジェクト(GScreen)ならばループを抜ける	*/
		if(pObject == this) {
			break;
		}

		/* GUSERWINDOWカテゴリおよびGCONTROLカテゴリのオブジェクトのみ	*/
		/* オブジェクトリストに追加する									*/
		if( ((pObject->GetType() & 0xF000) == GUSERWINDOW_BASE) ||
			((pObject->GetType() & 0xF000) == GCONTROL_BASE   )) {
			ChildList.Add(pObject);
		}

		/* 親オブジェクトを取得	*/
		pObject = pObject->GetParent();
	}

	/* オブジェクトリストを末尾(親に近いもの)から検索	*/
	if(!ChildList.FindLastItem()) {
		return FALSE;
	}
	while(ChildList.FindPrevItem(&pObject)) {
		if( NULL == pObject ){
			continue;
		}
		/* PreKeyPressハンドラをコール	*/
		lReturnValue = TRUE;
		if(!pObject->PreKeyPress(usKeyCode, ulStatus, &lReturnValue)) {
			/* PreKeyPressの戻り値がFALSEならば以降の処理を中断する	*/
			return lReturnValue;
		}
	}

	/* オブジェクトリストを先頭(コントロールに近いもの)から検索	*/
	if(!ChildList.FindFirstItem()) {
		return FALSE;
	}
	lReturnValue = FALSE;
	while(ChildList.FindNextItem(&pObject)) {
		/* KeyPressハンドラをコール		*/
		lReturnValue = pObject->KeyPress(usKeyCode, ulStatus);
		if(lReturnValue) {
			/* KeyPressがキーイベントを消費したのでループを抜ける	*/
			m_pKeyPress = pObject;		/* KeyReleaseで使用するためにキーイベント	*/
			break;						/* を消費したオブジェクトを記憶する			*/
		}
		/* KeyPressがキーイベントを処理を拒否したので管理する親オブジェクトに対象変更	*/
		pObject = pObject->GetParent();
	}

	return lReturnValue;
}

/*
 *	<summary>		:	キーリリース処理
 *
 *	<parameter>		:	(i)unsigned short usKeyCode;	:仮想キーコード
 *						(i)unsigned long ulStatus;		:キー状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するキーリリース処理を行う。
 *
 *	<histroy>		:	1.00          関数作成		
 *
 *						1.60('06.10.11)	K. Hara
 *							- PrekeyReleaseの実装が仕様通りに行われていなかったので
 *							  ロジックの見直しを実施
 *
 */
void GCScreen::KeyRelease( unsigned short usKeyCode, unsigned long ulStatus )
{
	GCBaseWindow *	pObject;
	GCBaseWindow *	pEnableObject;

	GCBaseWindowList	ChildList;

	/*							*/
	pObject = m_pFocus;

	/* 入力不可のオブジェクトが確認する */
	pEnableObject = pObject;
	while(pObject != NULL && pObject != this) {
		if(GetEnableStatus() == FALSE) {
			/* オブジェクトがキー処理を拒否したため管理する親オブジェクトに対象変更 */
			pObject = pObject->GetParent();
			pEnableObject = pObject;
			continue;
		}
		pObject = pObject->GetParent();
	}
	pObject = pEnableObject;

	/* 現在のオブジェクトから親を辿って以下のオブジェクトのリストを作成	*/
	/*	1.GUSERWINDOW(GPanel/GWindow/GSVFrane)							*/
	/*	2.GCONTROL(GButton/GLabel/etc.)									*/
	while(pObject != NULL) {
		/* 自オブジェクト(GScreen)ならばループを抜ける	*/
		if(pObject == this) {
			break;
		}

		/* GUSERWINDOWカテゴリおよびGCONTROLカテゴリのオブジェクトのみ	*/
		/* オブジェクトリストに追加する									*/
		if( ((pObject->GetType() & 0xF000) == GUSERWINDOW_BASE) ||
			((pObject->GetType() & 0xF000) == GCONTROL_BASE   )) {
			ChildList.Add(pObject);
		}

		/* 親オブジェクトを取得	*/
		pObject = pObject->GetParent();
	}

	/* オブジェクトリストを末尾(親に近いもの)から検索	*/
	if(!ChildList.FindLastItem()) {
		return;
	}
	while(ChildList.FindPrevItem(&pObject)) {
		if( NULL == pObject ){
			continue;
		}
		/* PreKeyReleaseハンドラをコール	*/
		if(!pObject->PreKeyRelease(usKeyCode, ulStatus)) {
			/* PreKeyReleaseの戻り値がFALSEならば以降の処理を中断する	*/
			return;
		}
	}

	/* KeyPressでイベントを消費したオブジェクトを対象として	*/
	/* KeyReleaeをコールする								*/
	if(m_pKeyPress != NULL) {
		/* KeyReleaseハンドラをコール		*/
		m_pKeyPress->KeyRelease(usKeyCode, ulStatus);
		m_pKeyPress = NULL;
	}

	return;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	NULL:		フォーカスなし
 *						NULL以外:	フォーカスを持っているオブジェクト
 *
 *	<description>	:	フォーカスのあたっているオブジェクトへのポインタを取得する。
 */
GCBaseWindow *GCScreen::GetFocus()
{
	return m_pFocus;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	文字入力処理
 *
 *	<parameter>		:	(i)unsigned short usCharCode;	:文字コード
 *						(i)unsigned long ulStatus;		:状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対する文字入力処理を行う。
 *						フォーカスを持っているオブジェクトの文字入力処理
 *						を呼び出す。
 */
void GCScreen::Char( unsigned short usCharCode, unsigned long ulStatus )
{
	GCBaseWindow *pObject;

	pObject = m_pFocus;
	if( pObject != NULL && pObject != this){
		if( pObject->GetEnableStatus() == TRUE ){
			pObject->Char( usCharCode, ulStatus );
		}
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ウィンドウ追加
 *
 *	<parameter>		:	GCWindow *pWindow;	:追加するウィンドウオブジェクト
 *
 *	<return>		:	FALSE:追加失敗
 *						TRUE:追加成功
 *
 *	<description>	:	スクリーン上のフレームにウィンドウを追加する。
 *
 *	<exception>		:	pWindowがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCScreen::AddWindow( GCWindow *pWindow )
{
#ifdef CHECK_PARAMETER
	if (pWindow == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

#ifndef	_DISABLE_GLAYER_
	if( GetLayerStatus() == TRUE ){
		long lIndex = 0;
		GCBaseWindow *pChild = NULL;
		GCFrame *pFrame = GetFrame();
		GCBaseWindowList *pWindowList = pFrame->GetChildList();

		/* リストの検索位置を初期化 */
		if( pWindowList->FindFirstItem() == FALSE ){
			return FALSE;
		}

		/* リストの検索処理 */
		for( lIndex = 0; pWindowList->FindNextItem( &pChild ) != FALSE; lIndex++ ){
			if( pChild->GetLayerID() > pWindow->GetLayerID() ){
				break;
			}
		}

		pWindowList->Insert( lIndex, pWindow );
	}
	else{
#endif/*_DISABLE_GLAYER_*/
		m_Frame.AddChild( pWindow );
#ifndef	_DISABLE_GLAYER_
	}
#endif/*_DISABLE_GLAYER_*/

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フレーム取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	スクリーンが管理するフレームへのポインタ
 *
 *	<description>	:	スクリーンが管理しているフレームのポインタ
 *						を取得する
 */
GCFrame *GCScreen::GetFrame()
{
	return &m_Frame;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	描画コンテキスト取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	描画コンテキストへのポインタ
 *
 *	<description>	:	スクリーンが管理している描画コンテキスト
 *						を取得する
 */
GCWDC *GCScreen::GetWDC()
{
	return m_pDC;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	メモリ領域パネルプレーン管理情報の設定
 *
 *	<parameter>		:	(i)unsigned char ucIndex;	:パネルプレーン番号
 *						(i)unsigned char ucFlag;	:使用状態(0:未使用 1:使用)
 *
 *	<return>		:	なし
 *
 *	<description>	:	メモリ領域の中でパネルプレーンの使用状態を設定する。
 */
void GCScreen::SetPanelPlane( unsigned char ucIndex, unsigned char ucFlag )
{
	if( ucIndex >= GMEM_SPACE_GWIN_PANEL_PLANE_NUM ){
		return;
	}
	m_aucPanelPlane[ucIndex] = ucFlag;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	メモリ領域パネルプレーン管理情報の取得
 *
 *	<parameter>		:	(i)unsigned char ucIndex;	:パネルプレーン番号
 *
 *	<return>		:	使用状態
 *						　0:未使用
 *						　1:使用
 *
 *	<description>	:	メモリ領域の中でパネルプレーンの使用状態を取得する。
 */
unsigned char GCScreen::GetPanelPlane( unsigned char ucIndex )
{
	if( ucIndex >= GMEM_SPACE_GWIN_PANEL_PLANE_NUM ){
		return 0;
	}
	return m_aucPanelPlane[ucIndex];
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	メモリ領域ウィンドウプレーン管理情報の設定
 *
 *	<parameter>		:	(i)unsigned char ucIndex;	:ウィンドウプレーン番号
 *						(i)unsigned char ucFlag;	:使用状態(0:未使用 1:使用)
 *
 *	<return>		:	なし
 *
 *	<description>	:	メモリ領域の中でパネルプレーンの使用状態を設定する。
 */
void GCScreen::SetWindowPlane( unsigned char ucIndex, unsigned char ucFlag )
{
	if( ucIndex >= GMEM_SPACE_GWIN_WINDOW_PLANE_NUM ){
		return;
	}
	m_aucWindowPlane[ucIndex] = ucFlag;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	メモリ領域ウィンドウプレーン管理情報の取得
 *
 *	<parameter>		:	(i)unsigned char ucIndex;	:パネルプレーン番号
 *
 *	<return>		:	使用状態
 *						　0:未使用
 *						　1:使用
 *
 *	<description>	:	メモリ領域の中でウィンドウプレーンの使用状態を取得する。
 */
unsigned char GCScreen::GetWindowPlane( unsigned char ucIndex )
{
	if( ucIndex >= GMEM_SPACE_GWIN_WINDOW_PLANE_NUM ){
		return 0;
	}
	return m_aucWindowPlane[ucIndex];
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	終了情報の設定
 *
 *	<parameter>		:	short fStatus;	:終了情報(TRUE:終了)
 *
 *	<return>		:	なし
 *
 *	<description>	:	GENIFA2を使用したアプリケーションの終了情報
 *						を設定する。
 */
void GCScreen::SetExitStatus( short fStatus )
{
	SetSystemStatus( GSCREEN_SYSTEM_EXIT, fStatus );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	終了情報の設定
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	終了情報
 *							FALSE:動作中
 *							TRUE:終了
 *
 *	<description>	:	GENIFA2を使用したアプリケーションの終了情報
 *						を取得する。
 */
short GCScreen::GetExitStatus()
{
	return GetSystemStatus( GSCREEN_SYSTEM_EXIT );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	システム情報の設定
 *
 *	<parameter>		:	(i)unsigned long ulSystem;	:システムフラグ
 *						(i)short fStatus;	:状態(0:FALSE,1:TRUE)
 *
 *	<return>		:	なし
 *
 *	<description>	:	ulSystemで指定するシステムの状態を設定する。
 */
void GCScreen::SetSystemStatus( unsigned long ulSystem, short fStatus )
{
	if( fStatus == FALSE )
		m_ulSystemStatus &= ~ulSystem;
	else
		m_ulSystemStatus |= ulSystem;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	システム情報の取得
 *
 *	<parameter>		:	(i)unsigned long ulSystem;	:システムフラグ
 *
 *	<return>		:	状態
 *						0:FALSE
 *						1:TRUE
 *
 *	<description>	:	ulSystemで指定するシステムの状態を設定する。
 */
short GCScreen::GetSystemStatus( unsigned long ulSystem )
{
	if( ( m_ulSystemStatus & ulSystem ) == 0 )
		return FALSE;
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ウィンドウのモーダル表示
 *
 *	<parameter>		:	(i)GCWindow *pWindow;	:ウィンドウオブジェクト
 *						(i)long lLParam;		:付加情報
 *						(i)long lUParam;		:付加情報
 *
 *	<return>		:	モーダルウィンドウの戻り値
 *
 *	<description>	:	pWindowで指定するウィンドウオブジェクトを
 *						モーダルウィンドウとして表示する。
 */
short GCScreen::DoModal( GCWindow *pWindow, long lLParam, long lUParam )
{
	short nRetValue=-1;
	GEventMessage msg;
	GCBaseWindow *pOldModal=NULL;
	GCBaseWindow *pOldFocus=NULL;
	GCPanel *pPanel=NULL;

	pPanel = pWindow->GetPanel();

	pPanel->SetVisibleStatus( TRUE );
	pWindow->SetVisibleStatus( TRUE );

	pOldModal = m_pModal;
	m_pModal = pWindow;

	pOldFocus = GetFocus();
	ChangeFocus( pWindow );

	m_pOnLBPPanel = NULL;
	pWindow->SetModalStatus( TRUE );
	while(GetExitStatus() == FALSE && pWindow->GetModalStatus()){
		if( GEGetEvent( &msg,-1 ) == FALSE ){
			continue;
		}
		if( msg.ulMessage == GM_QUIT ){
			SetExitStatus( TRUE );
			break;
		}
		DispatchMessage( &msg );
	}

	nRetValue = pWindow->GetRetValue();
	ChangeFocus( pOldFocus );
	pPanel->SetVisibleStatus( FALSE );
	pWindow->SetVisibleStatus( FALSE );
	if( PrePaint( m_pDC ) == TRUE ){
		Paint( m_pDC );
	}
//	while(GetExitStatus() == FALSE && GEGetEvent( &msg,0 ) == TRUE){
//		if( msg.usMessage == GM_QUIT ){
//			SetExitStatus( TRUE );
//			break;
//		}
//		DispatchMessage( &msg );
//	}
	m_pModal = pOldModal;
	return nRetValue;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	削除処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの削除処理を行う。
 */
void GCScreen::Delete()
{
	GCPanel *pPanel;
	// 2004.08.05 mod by ILC GEN2ALL-39 >>
	unsigned char ucType,ucPlane;
	// 2004.08.05 mod by ILC GEN2ALL-39 <<

	// フレーム削除
	GetFrame()->Delete();

	// パネル削除
	pPanel = GetPanel();
	if( pPanel != NULL ){
		pPanel->Delete();
		// 2004.08.05 mod by ILC GEN2ALL-39 >>
		pPanel->GetMemorySpace( &ucType, &ucPlane );
		GCWGetScreen()->SetMemorySpace( ucType, ucPlane );
		// 2004.08.05 mod by ILC GEN2ALL-39 <<
		delete pPanel;
	}

	// 2004.08.05 mod by ILC GEN2ALL-39 >>
	if( m_pDC != NULL ){
		delete m_pDC;
		m_pDC = NULL;
	}

	if( m_hDraw != NULL ){
		GDCloseDrawHandle( m_hDraw );
		m_hDraw = NULL;
	}
	// 2004.08.05 mod by ILC GEN2ALL-39 <<

	GCBaseWindow::Delete();

	// GUIデータベース対応 >>
	if( m_pDBChgMgr != NULL ){
		delete m_pDBChgMgr;
		m_pDBChgMgr = NULL;
	}
	// GUIデータベース対応 <<

}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	システムパレット使用状態の設定
 *
 *	<parameter>		:	short nStatus;	:パレットの使用状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	パレットの使用状態を設定する。
 *						FALSEを設定した場合は未使用状態。
 *						TRUEを設定した場合は使用状態となる。
 */
void GCScreen::SetPaletteStatus( short nStatus )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( GetStyleStatus( GSCREEN_USE_PALETTE ) == nStatus ){
		return;
	}
#endif
	SetStyleStatus( GSCREEN_USE_PALETTE, nStatus );
	SetSystemPalette();

	// 再描画要求発行
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	システムパレット使用状態の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	システムパレットの使用状態
 *						FALSE:未使用
 *						TRUE:使用
 *
 *	<description>	:	パレットの使用状態を取得する。
 */
short GCScreen::GetPaletteStatus()
{
	return GetStyleStatus( GSCREEN_USE_PALETTE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	システムパレットリソースIDの設定
 *
 *	<parameter>		:	unsigned short usID;	:パレットリソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	システムパレットで使用するパレットリソースID
 *						を設定する。
 */
void GCScreen::SetSystemPaletteID( unsigned short usID )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_usSystemPaletteID == usID ){
		return;
	}
#endif
	m_usSystemPaletteID = usID;
	SetSystemPalette();
}

/*
 *	<summary>		:	システムパレットリソースIDの取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	システムパレットリソースID
 *
 *	<description>	:	システムパレットでリソースパレットのIDを取得する。
 */
unsigned short GCScreen::GetSystemPaletteID()
{
	return m_usSystemPaletteID;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	システムパレット色数の設定
 *
 *	<parameter>		:	unsigned short usPaletteColors;	:システムパレットで使用する色数
 *
 *	<return>		:	なし
 *
 *	<description>	:	システムパレットで使用する色数を設定する。
 */
void GCScreen::SetPaletteColors( unsigned short usPaletteColors )
{
	m_usPaletteColors = usPaletteColors;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	システムパレット色数の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	システムパレットで使用する色数
 *
 *	<description>	:	システムパレットで使用する色数を取得する。
 */
unsigned short GCScreen::GetPaletteColors()
{
	return m_usPaletteColors;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	システムパレットの設定
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	システムパレットの設定にしたがってシステムに
 *						パレットの設定を行う。パレットを使用しない場
 *						合はパレットの設定を行わずに終了する。色数が
 *						パレットリソースとシステムパレットの設定と異
 *						なる場合には、少ないほうの色数で設定する。
 */
void GCScreen::SetSystemPalette()
{
	unsigned short usColors;
	GPaletteHeader *pPalette;

	// パレットを使用するか確認
	if( GetPaletteStatus() == FALSE )
	{
		// 使用しないため終了
		return;
	}

	// パレットの取得とデータの確認
	pPalette = GRCLoadPalette( GetSystemPaletteID() );
	if( pPalette == NULL ){
		return;
	}
	if( pPalette->pData == NULL ){
		return;
	}

	// システム色数とパレットの色数で小さいほうを選択
	usColors = min( pPalette->usCnt, GetPaletteColors() );

	// パレット登録
	GDSetPalette( m_pDC->GetHGDRAW(), 0, usColors, pPalette->pData );

	// 再描画要求発行
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域再描画領域登録(内部処理関数)
 *
 *	<parameter>		:	(i)GRect *pRefreshRect;	:再描画を行う領域
 *													(クライアント座標)
 *						(i)short fErase;		:背景描画有無
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント座標での再描画領域を
 *						登録する。fEraseにより背景の再描画の有無を選択
 *						する。
 *
 *	<exception>		:	pRefreshRectがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCScreen::AddDirtyRect(	GRect *pRefreshRect, 
								short fErase )
{
	GRect grRefresh;

	SetStyleStatus( GW_STYLE_REDRAW, TRUE );
#ifdef	_MULTI_DIRTY_RECT_
	if( pRefreshRect == NULL ){
		m_fRefresh = TRUE;
		GetBounds( &grRefresh );
		GDRAddDirtyRect( &m_gdrRefresh, &grRefresh, fErase );
    }else{
		if( m_fRefresh == FALSE ){
			m_fRefresh = TRUE;
			grRefresh = *pRefreshRect;
		}else{
			GRUnionRect( &m_grRefresh, pRefreshRect, &grRefresh );
		}
		GDRAddDirtyRect( &m_gdrRefresh, pRefreshRect, fErase );
    }
#else //_MULTI_DIRTY_RECT_
	if( fErase != GW_REFRESH_BGNOERASE ){
		SetStyleStatus( GW_STYLE_DRAWFORCE, TRUE );
	}

	if( pRefreshRect == NULL ){
		m_fRefresh = TRUE;
		grRefresh = GetBounds();
	}else{
		if( m_fRefresh == FALSE ){
			m_fRefresh = TRUE;
			grRefresh = *pRefreshRect;
		}else{
			GRUnionRect( &m_grRefresh, pRefreshRect, &grRefresh );
		}
	}
	m_grRefresh = grRefresh;
#endif//_MULTI_DIRTY_RECT_

	GESetEvent( GECreateEventMessage( GM_PAINT, this, (long)m_pDC, 0 ), TRUE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	システムタイマリストへのオブジェクト追加
 *
 *	<parameter>		:	(i)GCBaseWindow *pObject;	:追加するオブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	システムタイマリストへpObjectで指定するオブジェクト
 *						を追加する。このリストに追加されたオブジェクトは
 *						定期的にIDがGSCREEN_BASE_TIMER_IDのタイマイベントが
 *						呼び出される。
 */
void GCScreen::AddTimerObject( GCBaseWindow *pObject )
{
	GCBaseWindow *pTimerObject;
	GCBaseWindow *pNext;

	pTimerObject = m_pTimerObject;
	if( pTimerObject == NULL ){
		m_pTimerObject = pObject;
		pObject->SetPrevTimerObject( NULL );
		pObject->SetNextTimerObject( NULL );
		return;
	}

	while( pTimerObject != NULL ){
		if( pTimerObject == pObject ){
			return;
		}
		pNext = pTimerObject->GetNextTimerObject();
		if( pNext == NULL ){
			pTimerObject->SetNextTimerObject( pObject );
			pObject->SetPrevTimerObject( pTimerObject );
			pObject->SetNextTimerObject( NULL );
			return;
		}
		pTimerObject = pNext;
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	システムタイマリストへのオブジェクト削除
 *
 *	<parameter>		:	(i)GCBaseWindow *pObject;	:削除するオブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	システムタイマリストからpObjectで指定するオブジェクト
 *						を削除する。
 */
void GCScreen::RemoveTimerObject( GCBaseWindow *pObject )
{
	GCBaseWindow *pTimerObject;
	GCBaseWindow *pPrev,*pNext;

	pTimerObject = m_pTimerObject;
	if( pTimerObject == NULL ){
		return;
	}

	if( pTimerObject == pObject ){
		pNext = pTimerObject->GetNextTimerObject();
		if( pNext ){
			pNext->SetPrevTimerObject( NULL );
		}
		m_pTimerObject = pNext;
		return;
	}

	while( pTimerObject != NULL ){
		pNext = pTimerObject->GetNextTimerObject();
		if( pNext == NULL ){
			return;
		}
		if( pNext == pObject ){
			pPrev = pObject->GetPrevTimerObject();
			pNext = pObject->GetNextTimerObject();
			if( pNext )
			{
				pNext->SetPrevTimerObject( pPrev );
			}
			if( pPrev ){
				pPrev->SetNextTimerObject( pNext );
			}
			return;
		}
		pTimerObject = pNext;
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	タイマ処理
 *
 *	<parameter>		:	(i)unsigned short usTimerID;	:タイマイベントID
 *
 *	<return>		:	なし
 *
 *	<description>	:	スクリーンオブジェクトのタイマ処理。
 *						usTimerIDがGSCREEN_BASE_TIMER_IDの場合、パネルや
 *						ウィンドウオブジェクトのタイマ処理を呼び出している。
 *						派生スクリーンクラスでオーバーライドした場合は親クラスの
 *						Timer関数をコールする必要がある。
 */
void GCScreen::Timer(unsigned short nTimerID )
{
	GCBaseWindow *pObject;

	switch( nTimerID ){
		case GSCREEN_BASE_TIMER_ID:
			pObject = m_pTimerObject;
			while( pObject != NULL ){
				pObject->Timer( nTimerID );
				pObject->OnTimer( nTimerID );
				pObject = pObject->GetNextTimerObject();
			}
			break;
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	イベント検索処理方法設定
 *
 *	<parameter>		:	(i) unsigned char ucEventSearch;	:イベント検索方法
 *
 *	<return>		:	なし
 *
 *	<description>	:	スクリーンオブジェクトがイベントサーチ処理を実施するときに
 *						参照する検索条件を設定する。
 *						検索条件には以下のものを指定できる。
 *						GSCREEN_EVENT_SEARCH_ACTIVE:アクティブなオブジェクトを検索
 *						GSCREEN_EVENT_SEARCH_ALL:全てのオブジェクトを検索
 */
void GCScreen::SetEventSearchStatus( unsigned char ucEventSearch )
{
	m_ucEventSearch = ucEventSearch;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	イベント検索処理方法取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	イベント検索方法
 *						GSCREEN_EVENT_SEARCH_ACTIVE:アクティブなオブジェクトを検索
 *						GSCREEN_EVENT_SEARCH_ALL:全てのオブジェクトを検索
 *
 *	<description>	:	スクリーンオブジェクトがイベントサーチ処理を実施するときに
 *						参照する検索条件を取得する。
 */
unsigned char GCScreen::GetEventSearchStatus( )
{
	return m_ucEventSearch;
}

#ifndef	_DISABLE_GLAYER_
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	レイヤ使用状態の設定
 *
 *	<parameter>		:	(i)short nStatus;	:レイヤの使用状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	レイヤの使用状態を設定する。
 *						FALSEを設定した場合は未使用状態。
 *						TRUEを設定した場合は使用状態となる。
 */
void GCScreen::SetLayerStatus( short nStatus )
{
	SetStyleStatus( GSCREEN_USE_LAYER, nStatus );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	レイヤ使用状態の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	レイヤの使用状態
 *						FALSE:未使用
 *						TRUE:使用
 *
 *	<description>	:	レイヤの使用状態を取得する。
 */
short GCScreen::GetLayerStatus()
{
	return GetStyleStatus( GSCREEN_USE_LAYER );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域再描画領域登録(内部処理関数)
 *
 *	<parameter>		:	(i)GRect *pRefreshRect;	:再描画を行う領域
 *													(クライアント座標)
 *						(i)short fErase;		:背景描画有無
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント座標での再描画領域を
 *						登録する。fEraseにより背景の再描画の有無を選択
 *						する。
 *
 *	<exception>		:	pRefreshRectがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCScreen::AddDirtyRectLayer(	unsigned short usLayerID, 
										GRect *pRefreshRect, 
										short fErase )
{
	GRect grRefresh;

#ifdef	_MULTI_DIRTY_RECT_
	if( usLayerID > 0 ){
		SetRedrawStatusLayer( usLayerID, TRUE );
		if( fErase != GW_REFRESH_BGNOERASE ){
			SetDrawForceStatusLayer( usLayerID, TRUE );
		}

		if( pRefreshRect == NULL ){
			m_fRefreshLayer[usLayerID-1] = TRUE;
			m_fRefresh = TRUE;
			GetBounds( &grRefresh );
			GDRAddDirtyRect( &m_gdrRefreshLayer[usLayerID-1], &grRefresh, fErase );
		}else{
			if( m_fRefreshLayer[usLayerID-1] == FALSE ){
				m_fRefreshLayer[usLayerID-1] = TRUE;
				m_fRefresh = TRUE;
				grRefresh = *pRefreshRect;
			}else{
				GRUnionRect( &m_grRefreshLayer[usLayerID-1], pRefreshRect, &grRefresh );
			}
			GDRAddDirtyRect( &m_gdrRefreshLayer[usLayerID-1], pRefreshRect, fErase );
		}
		m_grRefreshLayer[usLayerID-1] = grRefresh;
	}else{
		for( usLayerID = 1; usLayerID <= m_usMaxLayer; usLayerID++ ){
			SetRedrawStatusLayer( usLayerID, TRUE );
			if( fErase != GW_REFRESH_BGNOERASE ){
				SetDrawForceStatusLayer( usLayerID, TRUE );
			}

			if( pRefreshRect == NULL ){
				m_fRefreshLayer[usLayerID-1] = TRUE;
				m_fRefresh = TRUE;
				GetBounds( &grRefresh );
				GDRAddDirtyRect( &m_gdrRefreshLayer[usLayerID-1], &grRefresh, fErase );
			}else{
				if( m_fRefreshLayer[usLayerID-1] == FALSE ){
					m_fRefreshLayer[usLayerID-1] = TRUE;
					m_fRefresh = TRUE;
					grRefresh = *pRefreshRect;
				}else{
					GRUnionRect( &m_grRefreshLayer[usLayerID-1], pRefreshRect, &grRefresh );
				}
				GDRAddDirtyRect( &m_gdrRefreshLayer[usLayerID-1], pRefreshRect, fErase );
			}
			m_grRefreshLayer[usLayerID-1] = grRefresh;
		}
	}
#else //_MULTI_DIRTY_RECT_
	if( usLayerID > 0 ){
		SetRedrawStatusLayer( usLayerID, TRUE );
		if( fErase != GW_REFRESH_BGNOERASE ){
			SetDrawForceStatusLayer( usLayerID, TRUE );
		}

		if( pRefreshRect == NULL ){
			m_fRefreshLayer[usLayerID-1] = TRUE;
			m_fRefresh = TRUE;
			grRefresh = GetBounds();
		}else{
			if( m_fRefreshLayer[usLayerID-1] == FALSE ){
				m_fRefreshLayer[usLayerID-1] = TRUE;
				m_fRefresh = TRUE;
				grRefresh = *pRefreshRect;
			}else{
				GRUnionRect( &m_grRefreshLayer[usLayerID-1], pRefreshRect, &grRefresh );
			}
		}
		m_grRefreshLayer[usLayerID-1] = grRefresh;
	}else{
		for( usLayerID = 1; usLayerID <= m_usMaxLayer; usLayerID++ ){
			SetRedrawStatusLayer( usLayerID, TRUE );
			if( fErase != GW_REFRESH_BGNOERASE ){
				SetDrawForceStatusLayer( usLayerID, TRUE );
			}

			if( pRefreshRect == NULL ){
				m_fRefreshLayer[usLayerID-1] = TRUE;
				m_fRefresh = TRUE;
				grRefresh = GetBounds();
			}else{
				if( m_fRefreshLayer[usLayerID-1] == FALSE ){
					m_fRefreshLayer[usLayerID-1] = TRUE;
					m_fRefresh = TRUE;
					grRefresh = *pRefreshRect;
				}else{
					GRUnionRect( &m_grRefreshLayer[usLayerID-1], pRefreshRect, &grRefresh );
				}
			}
			m_grRefreshLayer[usLayerID-1] = grRefresh;
		}
	}
#endif//_MULTI_DIRTY_RECT_

	GESetEvent( GECreateEventMessage( GM_PAINT, this, (long)m_pDC, 0 ), TRUE );
}
#endif /* _DISABLE_GLAYER_ */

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
void GCScreen::SetFocusStatus( short fStatus )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( GetFocusStatus() == fStatus ){
		return;
	}
#endif
	SetStyleStatus( GW_STYLE_FOCUS, fStatus );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	透過ウィンドウの確認
 *
 *	<parameter>		:	(i)GCWindow* pWindow;	:ウィンドウへのポインタ
 *
 *	<return>		:	FALSE:非透過ウィンドウ
 *						TRUE:透過ウィンドウ
 *
 *	<description>	:	ウィンドウの背景が透過状態か確認する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
short GCScreen::CheckTransparentWindow( GCWindow *pWindow )
{
	GCPanel *pWindowPanel;				/* ウィンドウ内パネル		*/
	GRect grPanelBounds;				/* パネルのサイズ			*/
	GImage *pResImage = NULL;			/* リソース実体へのポインタ */
	GDesign *pDesign;
	short nTransparentWindow = FALSE;	/* 判定結果					*/
	
	pWindowPanel = pWindow->GetPanel();
	if( pWindowPanel ){
		pDesign = pWindowPanel->GetBackGroundDesign();

		if ( pDesign ) {
			/* 透過ウィンドウが確認する	*/
			if( pDesign->gbBrush.nFillPattern == NO_DRAW ){

				if( pDesign->usImageID > 0 ){

// 20050613暫定>>
// GPanelにGetPictureData()を追加する。
					/* 背景イメージ実体を取得 */
					pResImage = pWindowPanel->GetPictureData();
					if( pResImage == NULL ){
						pResImage = GRCLoadImage( pDesign->usImageID );
					}
// 20050613暫定<<

					if( pResImage ){
						/* イメージサイズとパネルサイズを確認 */
						short nWidth;
						short nHeight;
	
						/* ウィンドウ内のパネルサイズを取得 */
						pWindowPanel->GetBounds( &grPanelBounds );
						nWidth = grPanelBounds.nXmax - grPanelBounds.nXmin + 1;
						nHeight = grPanelBounds.nYmax - grPanelBounds.nYmin + 1;
	
						/* ウィンドウ背景イメージがパネルサイズより小さいか確認 */
						if( (pResImage->pImage->nWidth < nWidth) ||
							(pResImage->pImage->nHeight < nHeight) ){
							nTransparentWindow = TRUE;
						}
					}
				}
			}
		
			/* 透過ウィンドウを初めて表示する際は上書きにする */
			if( pDesign->gbBrush.nFillPattern == REPLACE_AFTER_NO_DRAW ){
				pDesign->gbBrush.nFillPattern = NO_DRAW;
			}
		}

	}
	if( pWindow->GetStyleStatus( GW_STYLE_ADVANCEDANIMATION ) == TRUE ){
		nTransparentWindow = TRUE;
	}

	return nTransparentWindow;
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクト表示後処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの表示処理後に呼び出される関数。
 *						初回表示後の呼び出しか確認し、初回表示時には
 *						OnActiveを呼出す。
 */
void GCScreen::Active()
{
	GCFrame *			pFrame		= NULL;
	GCBaseWindow::Active();

	/* ウィンドウ管理しているフレームのActive呼び出し */
	pFrame = GetFrame();
	if( pFrame ){
		pFrame->Active();
	}

	/* パネルのActive呼び出し */
	if( m_pPanel ){
		m_pPanel->Active();
	}
}

void GCScreen::AddBaseTimerControl()
{
	m_nBaseTimerControl++;
	if( m_nBaseTimerStatus == FALSE ){
		GESetTimer( this, GSCREEN_BASE_TIMER_ID, GetBaseTimerInterval() );
		m_nBaseTimerStatus = TRUE;
	}
}

void GCScreen::RemoveBaseTimerControl()
{
	m_nBaseTimerControl--;
	if( m_nBaseTimerControl == 0
		&& m_nBaseTimerStatus == TRUE ){
		GEKillTimer( this, GSCREEN_BASE_TIMER_ID );
		m_nBaseTimerStatus = FALSE;
	}
}

// GUIデータベース対応 >>
/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	GUIデータベース更新要求時に呼び出されるコールバック関数。
 *
 *	<parameter>		:	
 *
 *	<return>		:	0固定
 *
 *	<description>	:	GUIデータベース更新要求時に呼び出される関数。
 *						GUIデータベース管理オブジェクトの更新処理の呼び出しと
 *						すべてのWindow、Panelへの更新通知処理を行う。
 *						
 */ 
long GCScreen::OnRequestUpdataDB( unsigned short usMessage, long lLParam, long lUParam )
{
	GCBaseWindow *pChild;
	GCFrame *pFrame;
	GCPanel *pPanel;
	GCBaseWindowList *pWindowList;

	// オブジェクトの取得
	pFrame = GetFrame();
	pPanel = GetPanel();
	pWindowList = pFrame->GetChildList();

	/* データベースの更新フラグの更新処理 */
	m_pDBChgMgr->UpdateProc();
	
	/* スクリーンへのディスパッチ */
	MessageProcedure( GM_DB_NOTIFY_UPDATE, (long)m_pDBChgMgr, lUParam );
	
	/* ウィンドウリストの検索位置を初期化 */
	if( pWindowList->FindLastItem() == FALSE ){
		return -1;
	}

	/* ウィンドウリストの検索処理(再前面->再背面)*/
	while( pWindowList->FindPrevItem( &pChild ) == TRUE ){
		/* ウィンドウへのディスパッチ */
		pChild->MessageProcedure( GM_DB_NOTIFY_UPDATE, (long)m_pDBChgMgr, lUParam );
	}

	/* パネルへのディスパッチ */
	if( pPanel ){
		pPanel->MessageProcedure( GM_DB_NOTIFY_UPDATE, (long)m_pDBChgMgr, lUParam ); 
	}
	
	return 0;
}
// GUIデータベース対応 <<

#if		(_USE_MULTI_COORDINATE_ != 0)
/*
 *	<summary>		:	表示に使用する座標値の変更
 *
 *	<parameter>		:	(i)void *pSelf;			:スクリーンオブジェクトへのポインタ
 *						(i)short nActive;		:使用する座標値番号(0～255)
 *
 *	<return>		:	TRUE :正常終了
 *						FALSE:異常終了(引数不正)
 *
 *	<description>	:	
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/17	 孫諾	Ver.1.64.000 - 新規作成
 *
 */
short GCScreen::SetActiveCoordinate( short nActive )
{
	GCFrame *			pFrame		= NULL;
	GCPanel *			pPanel		= NULL;
	GCBaseWindowList *	pWindowList = NULL;
	GCBaseWindow *		pWindow		= NULL;

#ifdef	CHECK_PARAMETER
	if( nActive < 0 || nActive >= m_nNumCoordinate ) {

		int	nCondition = 1;
		GABORTERROR( nCondition, GERROR_BAD_PARAMETER );
		GDSetGlobalError( GERROR_BAD_PARAMETER );
		/* 異常終了		*/
		return FALSE;
	}
#endif/*CHECK_PARAMETER*/

	/* 座標値番号を保持					*/
	m_nActiveCoordinate = nActive;

	/* パネルオブジェクトを取得			*/
	pPanel = GetPanel();
	/* パネルに対して座標値変更を通知	*/
	pPanel->SetActiveCoordinate( nActive );

	/* ウィンドウリストを取得			*/
	pFrame = GetFrame();
	pWindowList = pFrame->GetChildList();
	/* ウィンドウリスト検索				*/
	if( pWindowList->FindLastItem() ) {	/* ウィンドウリストの検索位置を初期化	*/
		while( pWindowList->FindPrevItem( &pWindow ) ) {
			/* ウィンドウに対して座標値変更を通知	*/
			( ( GCWindow * )pWindow )->SetActiveCoordinate( nActive );
		}
	}

	/* 正常終了		*/
	return TRUE;
}

/*
 *	<summary>		:	表示に使用されている座標値の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	現在選択されている座標値の番号
 *						(0～NUM_MULTI_COORDINATE-1)が返る。
 *
 *	<description>	:	現在選択されている座標値の番号をスクリーン
 *						内のm_nActiveCoordinateより取得し、戻り値
 *						として返す。
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/17	 孫諾	Ver.1.64.000 - 新規作成
 *
 */
short GCScreen::GetActiveCoordinate( void )
{
	/* 座標値番号を取得		*/
	return m_nActiveCoordinate;
}


/*
 *	<summary>		:	座標値の数を取得
 *
 *	<parameter>		:	(i)void *pSelf;			:スクリーンオブジェクトへのポインタ
 *
 *	<return>		:	座標値の数が返る
 *						(0～NUM_MULTI_COORDINATE-1)が返る。
 *
 *	<description>	:	当スクリーンで使用できる座標値の数を戻り値として返す。
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/17	 孫諾	Ver.1.64.000 - 新規作成
 *
 */
short GCScreen::GetNumCoordinate( void )
{
	/* 座標値数を取得		*/
	return m_nNumCoordinate;
}

#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

#if		(_USE_OUTPUT_SELECT_ != 0)
/*
 *	<summary>		:	複数画面出力の際の基本出力を指定する
 *
 *	<parameter>		:	(i)short nBaseOutput;	基本出力先指定(0～15)
 *
 *	<return>		:	TRUE(=0以外)	:成功
 *						FALSE(=0)		:失敗(引数不正)
 *
 *	<description>	:	スクリーンオブジェクトに対して基本となる出力先を指定する。
 *						指定された出力先はオブジェクト内のメンバ変数m_nBaseOutput
 *						に保持される。
 *
 *						又、GDSetOutputSelect関数を呼出すことで、GDrawおよびGPI
 *						に対して設定値を通知する。
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/17	 孫諾	Ver.1.64.000 - 新規作成
 *
 */
short GCScreen::SetBaseOutput(short nBaseOutput)
{
	HGDRAW		hDraw;				/* 描画ハンドル	*/
	short		nResult = TRUE;		/* 戻り値		*/

#ifdef	CHECK_PARAMETER
	if( nBaseOutput < 0 || nBaseOutput >= 16 ) {	//@@@@@ 最大値16はどこかにdefineすべき!! @@@@@
		int	nCondition = 1;
		GABORTERROR( nCondition, GERROR_BAD_PARAMETER );
		GDSetGlobalError( GERROR_BAD_PARAMETER );
		return FALSE;	/* 引数不正		*/
	}
#endif/*CHECK_PARAMETER*/

	if( m_nBaseOutput != nBaseOutput ) {

		/* パラメータで渡された出力先をユニークにする	*/
		SetUniqueOutput( nBaseOutput, TRUE );

		/* オブジェクトに設定値を保持		*/
		m_nBaseOutput = nBaseOutput;

		/* 変更を反映					*/
		hDraw = m_pDC->GetHGDRAW();
		nResult = GDSetOutputSelect( hDraw, m_nBaseOutput, m_usUniqueOutput );

		/* 再描画要求発行				*/
		AddRefreshRect(NULL, GW_REFRESH_BGERASE);
	}

	return nResult;
}

/*
 *	<summary>		:	独自出力指定を変更する
 *
 *	<parameter>		:	(i)unsigned short usOutput;		:出力先指定
 *						(i)short nEnable;				:独自出力選択
 *															TRUE :独自出力する
 *															FALSE:独自出力しない
 *
 *	<return>		:	TRUE(=0以外)	:成功
 *						FALSE(=0)		:失敗(引数不正)
 *
 *	<description>	:	スクリーンオブジェクトに対して指定した出力先が独自出力
 *						するか否かを設定する。
 *						指定された出力先はオブジェクト内のメンバ変数
 *						m_usOutputSelectに保持される。
 *
 *						又、GDSetOutputSelect関数を呼出すことで、GDrawおよびGPI
 *						に対して設定値を通知する。
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/17	 孫諾	Ver.1.64.000 - 新規作成
 *
 */
short GCScreen::SetUniqueOutput(short nOutput, short nEnable)
{
	HGDRAW			hDraw;					/* 描画ハンドル	*/
	short			nResult		= TRUE;		/* 戻り値		*/
	unsigned short	usLastValue	= 0;		/* 前回値		*/

#ifdef	CHECK_PARAMETER
	if( nOutput < 0 || nOutput >= 16 ) {	//@@@@@ 最大値16はどこかにdefineすべき!! @@@@@
		int	nCondition = 1;
		GABORTERROR( nCondition, GERROR_BAD_PARAMETER );
		GDSetGlobalError( GERROR_BAD_PARAMETER );
		return FALSE;	/* 引数不正		*/
	}
#endif/*CHECK_PARAMETER*/

	/* 設定前の値を保持			*/
	usLastValue = m_usUniqueOutput;

	if( nEnable ) {
		/* イネーブルの場合		*/
		m_usUniqueOutput |= ( 0x0001 << nOutput );				/* 該当ビットをONする	*/
	}
	else {
		/* ディゼーブルの場合	*/
		m_usUniqueOutput &= ( 0xFFFF^( 0x0001 << nOutput ) );	/* 該当ビットをOFFする	*/
	}

	/* 設定が変更になっていれば設定反映＆再描画	*/
	if( usLastValue != m_usUniqueOutput ) {
		/* 変更を反映						*/
		hDraw = m_pDC->GetHGDRAW();
		nResult = GDSetOutputSelect( hDraw, m_nBaseOutput, m_usUniqueOutput );
		/* 再描画要求発行					*/
		AddRefreshRect( NULL, GW_REFRESH_BGERASE );
	}

	return nResult;
}
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

unsigned long GCScreen::GetBaseTimerInterval()
{
	return m_ulBaseTimerInterval;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	リリース動作種別設定処理
 *
 *	<parameter>		:	(i)unsigned char ucType;	:リリース動作種別
 *							GSCREEN_RELEASE_TYPE_NORMAL		通常動作
 *							GSCREEN_RELEASE_TYPE_OUTOFROUND	コントロール範囲外の時、特別処理	
 *
 *	<return>		:	なし
 *
 *	<description>	:	パネルのマウスリリース動作種別のデフォルト設定を行う。
 *						GSCREEN_RELEASE_TYPE_NORMALの場合、マウスを離したタイミングで
 *						リリース動作を行う。
 *						GSCREEN_RELEASE_TYPE_OUTOFROUNDの場合、マウスが移動してコント
 *						ロールの範囲外に移動した時、リリース動作を行う。
 */
void GCScreen::SetReleaseType (unsigned char ucType)
{
	m_ucReleaseType = ucType;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	リリース動作種別取得処理
 *
 *	<parameter>		:	(o)unsigned char* ucType;	:リリース動作種別
 *
 *	<return>		:	なし
 *
 *	<description>	:	パネルのマウスリリース動作種別のデフォルトで設定の取得を行う。
 *						GSCREEN_RELEASE_TYPE_NORMALの場合、マウスを離したタイミングで
 *						リリース動作を行う。
 *						GSCREEN_RELEASE_TYPE_OUTOFROUNDの場合、マウスが移動してコント
 *						ロールの範囲外に移動した時、リリース動作を行う。
 */
void GCScreen::GetReleaseType (unsigned char *ucType )
{
	*ucType = m_ucReleaseType;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	左マウスボタン押下受付コントロール設定
 *
 *	<parameter>		:	(i)GCBaseWindow *pChild;	:コントロールオブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	左マウスボタン押下処理を受け取ったコントロールを設定する。
 */
void GCScreen::SetLButtonPressObject( GCBaseWindow *pChild )
{
	m_pLBPChild = pChild;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	左マウスボタン押下受付コントロール取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	GCBaseWindow *pChild;	:コントロールオブジェクト
 *
 *	<description>	:	左マウスボタン押下処理を受け取ったコントロールを取得する。
 */
GCBaseWindow* GCScreen::GetLButtonPressObject( void )
{
	return m_pLBPChild;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	前回左マウスボタン押下受付コントロール設定
 *
 *	<parameter>		:	(i)GCBaseWindow *pChild;	:コントロールオブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	左マウスボタン押下処理を受け取ったコントロールを設定する。
 */
void GCScreen::SetPrevLButtonPressObject( GCBaseWindow *pChild )
{
	m_pPrevLBPChild = pChild;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	前回左マウスボタン押下受付コントロール取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	GCBaseWindow *pChild;	:コントロールオブジェクト
 *
 *	<description>	:	左マウスボタン押下処理を受け取ったコントロールを取得する。
 */
GCBaseWindow* GCScreen::GetPrevLButtonPressObject( void )
{
	return m_pPrevLBPChild;
}



/*
 *	<histroy>		:  1.00    M.Oebesu	   関数作成		（2007/12/05)
 *
 *	<summary>		:	KeyPress状態オブジェクト変更
 *
 *	<parameter>		:	(i)GCBaseWindow *pObject;
 *										:KeyPress状態とするオブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	KeyPressとなっているオブジェクを変更する
 *
 */
void GCScreen::ChangeKeyPressObject( GCBaseWindow *pObject )
{
	/* すでに設定されているか? */
	if( m_pKeyPress == pObject ){
		/* 設定されているので無処理 */
		return;
	}
	m_pKeyPress = pObject;
}

/*
 *	<histroy>		:  1.00    M.Oebesu	   関数作成		（2007/12/05)
 *
 *	<summary>		:	KeyPress状態オブジェクト取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	NULL:		KeyPressオブジェクトなしなし
 *						NULL以外:	KeyPress状態のオブジェクト
 *
 *	<description>	:	KeyPress状態となっているオブジェクトへのポインタを取得する。
 *
 */
GCBaseWindow *GCScreen::GetKeyPressObject()
{
	return m_pKeyPress;
}
/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	DBChgMngオブジェクト取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	NULL:		GCDBChgMngオブジェクトなし
 *						NULL以外:	GCDBChgMngのオブジェクト
 *
 *	<description>	:	GCDBChgMngオブジェクトへのポインタを取得する。
 *
 */
GCDBChgMgr* GCScreen::GetDBChgMng(void)
{
	return m_pDBChgMgr;
}
