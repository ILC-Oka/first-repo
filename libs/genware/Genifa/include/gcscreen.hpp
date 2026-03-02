#ifndef _GCSCREEN_HPP_
#define _GCSCREEN_HPP_
#include "genifa.h"
#include "gwin.h"
#include "gcbasewindow.hpp"
#include "gcpanel.hpp"
#include "gcframe.hpp"
#include "gcwindow.hpp"
#include "gevent.h"
#include "gdirtyrect.h"

// GUIデータベース対応
#include "gcdbchgmgr.hpp"

#define GCDefCreateInstance()\
public:\
	virtual GCBaseWindow *CreateInstance(	unsigned short usType,\
											const GBaseWindowProperty *pImport,\
											GCBaseWindow *pParent );\

#define GCDefCreateInstanceClass( type, classname )\
	case type:\
		{\
			classname *pInstance = new classname();\
			if( pInstance == NULL ) return NULL;\
			pInstance->SetMemorySpace( ucType, ucPlane );\
			pInstance->ImportProperty( pImport );\
			return pInstance;\
		}\

#define GCClassCreateInstance( classname )\
GCBaseWindow *classname::CreateInstance(	unsigned short usType,\
											const GBaseWindowProperty *pImport,\
											GCBaseWindow *pParent )\
{\
	unsigned char ucType,ucPlane;\
	pParent->GetMemorySpace( &ucType,&ucPlane );\
	GCWGetScreen()->SetMemorySpace( ucType,ucPlane );\
	switch(usType){\
		GCDefCreateInstanceClass( GBASEWINDOW, GCBaseWindow )\
			
#define GCEndClassCreateInstance()\
		default:\
			break;\
	}\
	return NULL;\
}\

#define GCDefShowPanel()\
public:\
	virtual short ShowPanel( long lPage );\

#define GCDefCreateGWindow()\
public:\
	virtual short CreateGWindow( long lPage );\

#define GCDefModalGWindow()\
public:\
	virtual short ModalGWindow( long lPage );\

#define GCDefLoadGWindow()\
public:\
	virtual GCWindow* LoadGWindow( long lPage );\

#define GCDefPagePanel( page, type, property )\
	case page:\
		{\
			pPanel = (GCPanel*)CreateInstance( type, (GBaseWindowProperty*)&property, GCWGetScreen() );\
		}\
		break;\

#define GCDefPageWindow( page, wintype, winproperty, paneltype, panelproperty )\
	case page:\
		{\
			if( nModal == FALSE ){\
				GCFrame *pFrame = GetFrame();\
				if( (pWindow = (GCWindow*)pFrame->GetChild( ((const GBaseWindowProperty*)&winproperty)->usID )) != NULL ){\
					nFind = TRUE;\
					break;\
				}\
			}\
			pWindow = (GCWindow*)CreateInstance( wintype, (GBaseWindowProperty*)&winproperty, GCWGetScreen() );\
			pPanel = (GCPanel*)CreateInstance( paneltype, (GBaseWindowProperty*)&panelproperty, GCWGetScreen() );\
		}\
		break;\

#define GCClassShowPanel( classname )\
short classname::ShowPanel(	long lPage )\
{\
	int i;\
	GCPanel *pPanel=NULL,*pOldPanel=NULL;\
	short nReturnValue = TRUE;\
	for( i = 0; i < GMEM_SPACE_GWIN_PANEL_PLANE_NUM; i++ ){\
		if( m_aucPanelPlane[i] == 0 ){\
			SetMemorySpace( GMEM_SPACE_GWIN_PANEL, (unsigned char)i );\
			m_aucPanelPlane[i]=1;\
			break;\
		}\
	}\
	if( i == GMEM_SPACE_GWIN_PANEL_PLANE_NUM ){\
		return FALSE;\
	}\
	switch(lPage){\
		case -1:\
		{\
			break;\
		}\
			
#define GCEndClassShowPanel()\
		default:\
			break;\
	}\
	if( pPanel == NULL ){\
		m_aucPanelPlane[i]=0;\
		return FALSE;\
	}\
	pPanel->SetMemorySpace( GMEM_SPACE_GWIN_PANEL, (unsigned char)i );\
	pOldPanel = AttachPanel( pPanel );\
	pPanel->Create(this);\
	pPanel->OnCreate(this, &nReturnValue);\
	if( pOldPanel != NULL ){\
		unsigned char ucType,ucPlane;\
		GRect grBounds;\
		grBounds = pOldPanel->GetBounds();\
		pOldPanel->GetMemorySpace( &ucType, &ucPlane );\
		GCWGetScreen()->SetMemorySpace( ucType,ucPlane );\
		pOldPanel->PreDelete();\
		pOldPanel->Delete();\
		delete pOldPanel;\
		m_aucPanelPlane[ucPlane]=0;\
		AddRefreshRect( &grBounds, TRUE );\
	}\
	if( GetFocus() == NULL ){\
		ChangeFocus( pPanel );\
	}\
	pPanel->SetVisibleStatus( TRUE );\
	return TRUE;\
}\

#define GCClassCreateGWindow( classname )\
short classname::CreateGWindow(	long lPage )\
{\
	int i;\
	short nModal = FALSE;\
	short nFind = FALSE;\
	GCWindow *pWindow=NULL;\
	GCPanel *pPanel=NULL;\
	short nReturnValue = TRUE;\
	for( i = 0; i < GMEM_SPACE_GWIN_WINDOW_PLANE_NUM; i++ ){\
		if( m_aucWindowPlane[i] == 0 ){\
			SetMemorySpace( GMEM_SPACE_GWIN_WINDOW, (unsigned char)i );\
			m_aucWindowPlane[i]=1;\
			break;\
		}\
	}\
	if( i == GMEM_SPACE_GWIN_WINDOW_PLANE_NUM ){\
		return FALSE;\
	}\
	switch(lPage){\
		case -1:\
			if( nModal == FALSE ){\
				break;\
			}\
			break;\
			
#ifdef _GCFRAMEANIMATIONSCREEN_HPP_
#define GCEndClassCreateGWindow()\
		default:\
			break;\
	}\
	if( nFind == TRUE ){\
		m_aucWindowPlane[i]=0;\
		 return TRUE;\
	}\
	if( pWindow == NULL ){\
		m_aucWindowPlane[i]=0;\
		return FALSE;\
	}\
	if( pPanel == NULL ){\
		pWindow->Create( &m_gfafFrame );\
		pWindow->Delete();\
		delete pWindow;\
		m_aucWindowPlane[i]=0;\
		return FALSE;\
	}\
	pWindow->SetMemorySpace( GMEM_SPACE_GWIN_WINDOW, (unsigned char)i );\
	pPanel->SetMemorySpace( GMEM_SPACE_GWIN_WINDOW, (unsigned char)i );\
	pWindow->Create( &m_gfafFrame );\
	pWindow->AttachPanel( pPanel );\
	pPanel->Create( pWindow );\
	AddWindow( pWindow );\
	pPanel->OnCreate( pWindow, &nReturnValue );\
	pPanel->SetVisibleStatus( TRUE );\
	pWindow->SetVisibleStatus( TRUE );\
	return TRUE;\
}\

#else /* _GCFRAMEANIMATIONSCREEN_HPP_ */
#define GCEndClassCreateGWindow()\
		default:\
			break;\
	}\
	if( nFind == TRUE ){\
		m_aucWindowPlane[i]=0;\
		 return TRUE;\
	}\
	if( pWindow == NULL ){\
		m_aucWindowPlane[i]=0;\
		return FALSE;\
	}\
	if( pPanel == NULL ){\
		pWindow->Create( &m_Frame );\
		pWindow->Delete();\
		delete pWindow;\
		m_aucWindowPlane[i]=0;\
		return FALSE;\
	}\
	pWindow->SetMemorySpace( GMEM_SPACE_GWIN_WINDOW, (unsigned char)i );\
	pPanel->SetMemorySpace( GMEM_SPACE_GWIN_WINDOW, (unsigned char)i );\
	pWindow->Create( &m_Frame );\
	pWindow->AttachPanel( pPanel );\
	pPanel->Create( pWindow );\
	AddWindow( pWindow );\
	pPanel->OnCreate( pWindow, &nReturnValue );\
	pPanel->SetVisibleStatus( TRUE );\
	pWindow->SetVisibleStatus( TRUE );\
	return TRUE;\
}\

#endif /* _GCFRAMEANIMATIONSCREEN_HPP_ */

#define GCClassModalGWindow( classname )\
short classname::ModalGWindow( long lPage )\
{\
	int i;\
	short nModal=TRUE;\
	short nFind=FALSE;\
	short nRetValue=-1;\
	GEventMessage msg;\
	GCBaseWindow *pOldModal=NULL;\
	GCBaseWindow *pOldFocus=NULL;\
	GCWindow *pWindow=NULL;\
	GCPanel *pPanel=NULL;\
	short nReturnValue = TRUE;\
	for( i = 0; i < GMEM_SPACE_GWIN_WINDOW_PLANE_NUM; i++ ){\
		if( m_aucWindowPlane[i] == 0 ){\
			SetMemorySpace( GMEM_SPACE_GWIN_WINDOW, (unsigned char)i );\
			m_aucWindowPlane[i]=1;\
			break;\
		}\
	}\
	if( i == GMEM_SPACE_GWIN_WINDOW_PLANE_NUM ){\
		return FALSE;\
	}\
	switch(lPage){\
		case -1:\
			if( nModal == FALSE ){\
				break;\
			}\
			break;\

#ifdef _GCFRAMEANIMATIONSCREEN_HPP_
#define GCEndClassModalGWindow()\
		default:\
			break;\
	}\
	if( nFind == TRUE ){\
		m_aucWindowPlane[i]=0;\
		 return -1;\
	}\
	if( pWindow == NULL ){\
		m_aucWindowPlane[i]=0;\
		return -1;\
	}\
	if( pPanel == NULL ){\
		pWindow->Create( &m_gfafFrame );\
		pWindow->Delete();\
		delete pWindow;\
		m_aucWindowPlane[i]=0;\
		return -1;\
	}\
	pWindow->SetMemorySpace( GMEM_SPACE_GWIN_WINDOW, (unsigned char)i );\
	pPanel->SetMemorySpace( GMEM_SPACE_GWIN_WINDOW, (unsigned char)i );\
	pWindow->Create( &m_gfafFrame );\
	pWindow->AttachPanel( pPanel );\
	pPanel->Create( pWindow );\
	AddWindow( pWindow );\
	pPanel->OnCreate( pWindow, &nReturnValue );\
	pPanel->SetVisibleStatus( TRUE );\
	pWindow->SetVisibleStatus( TRUE );\
\
	pOldModal = m_pModal;\
	m_pModal = pWindow;\
\
	pOldFocus = GetFocus();\
	ChangeFocus( pWindow );\
\
	m_pOnLBPPanel = NULL;\
	m_pOnRBPPanel = NULL;\
	pWindow->SetModalStatus( TRUE );\
	while(GetExitStatus() == FALSE && pWindow->GetModalStatus()){\
		if( GEGetEvent( &msg,-1 ) == FALSE ){\
			continue;\
		}\
		if( msg.ulMessage == GM_QUIT ){\
			SetExitStatus( TRUE );\
			break;\
		}\
		DispatchMessage( &msg );\
	}\
\
	nRetValue = pWindow->GetRetValue();\
	ChangeFocus( pOldFocus );\
	m_gfafFrame.DeleteChild( pWindow );\
	Paint( m_pDC );\
	m_pModal = pOldModal;\
	return nRetValue;\
}\

#else /* _GCFRAMEANIMATIONSCREEN_HPP_ */
#define GCEndClassModalGWindow()\
		default:\
			break;\
	}\
	if( nFind == TRUE ){\
		m_aucWindowPlane[i]=0;\
		 return -1;\
	}\
	if( pWindow == NULL ){\
		m_aucWindowPlane[i]=0;\
		return -1;\
	}\
	if( pPanel == NULL ){\
		pWindow->Create( &m_Frame );\
		pWindow->Delete();\
		delete pWindow;\
		m_aucWindowPlane[i]=0;\
		return -1;\
	}\
	pWindow->SetMemorySpace( GMEM_SPACE_GWIN_WINDOW, (unsigned char)i );\
	pPanel->SetMemorySpace( GMEM_SPACE_GWIN_WINDOW, (unsigned char)i );\
	pWindow->Create( &m_Frame );\
	pWindow->AttachPanel( pPanel );\
	pPanel->Create( pWindow );\
	AddWindow( pWindow );\
	pPanel->OnCreate( pWindow, &nReturnValue );\
	pPanel->SetVisibleStatus( TRUE );\
	pWindow->SetVisibleStatus( TRUE );\
\
	pOldModal = m_pModal;\
	m_pModal = pWindow;\
\
	pOldFocus = GetFocus();\
	ChangeFocus( pWindow );\
\
	m_pOnLBPPanel = NULL;\
	m_pOnRBPPanel = NULL;\
	pWindow->SetModalStatus( TRUE );\
	while(GetExitStatus() == FALSE && pWindow->GetModalStatus()){\
		if( GEGetEvent( &msg,-1 ) == FALSE ){\
			continue;\
		}\
		if( msg.ulMessage == GM_QUIT ){\
			SetExitStatus( TRUE );\
			break;\
		}\
		DispatchMessage( &msg );\
	}\
\
	nRetValue = pWindow->GetRetValue();\
	ChangeFocus( pOldFocus );\
	m_Frame.DeleteChild( pWindow );\
	Paint( m_pDC );\
	m_pModal = pOldModal;\
	return nRetValue;\
}\

#endif /* _GCFRAMEANIMATIONSCREEN_HPP_ */

#define GCClassLoadGWindow( classname )\
GCWindow* classname::LoadGWindow( long lPage )\
{\
	int i;\
	short nModal=TRUE;\
	short nFind=FALSE;\
	GCWindow *pWindow=NULL;\
	GCPanel *pPanel=NULL;\
	short nReturnValue = TRUE;\
	for( i = 0; i < GMEM_SPACE_GWIN_WINDOW_PLANE_NUM; i++ ){\
		if( m_aucWindowPlane[i] == 0 ){\
			SetMemorySpace( GMEM_SPACE_GWIN_WINDOW, (unsigned char)i );\
			m_aucWindowPlane[i]=1;\
			break;\
		}\
	}\
	if( i == GMEM_SPACE_GWIN_WINDOW_PLANE_NUM ){\
		return FALSE;\
	}\
	switch(lPage){\
		case -1:\
			if( nModal == FALSE ){\
				break;\
			}\
			break;\

#ifdef _GCFRAMEANIMATIONSCREEN_HPP_
#define GCEndClassLoadGWindow()\
		default:\
			break;\
	}\
	if( nFind == TRUE ){\
		m_aucWindowPlane[i]=0;\
		 return NULL;\
	}\
	if( pWindow == NULL ){\
		m_aucWindowPlane[i]=0;\
		return NULL;\
	}\
	if( pPanel == NULL ){\
		pWindow->Create( &m_gfafFrame );\
		pWindow->Delete();\
		delete pWindow;\
		m_aucWindowPlane[i]=0;\
		return NULL;\
	}\
	pWindow->SetMemorySpace( GMEM_SPACE_GWIN_WINDOW, (unsigned char)i );\
	pPanel->SetMemorySpace( GMEM_SPACE_GWIN_WINDOW, (unsigned char)i );\
	pWindow->Create( &m_gfafFrame );\
	pWindow->AttachPanel( pPanel );\
	pPanel->Create( pWindow );\
	AddWindow( pWindow );\
	pPanel->OnCreate( pWindow, &nReturnValue );\
	return pWindow;\
}\

#else /* _GCFRAMEANIMATIONSCREEN_HPP_ */
#define GCEndClassLoadGWindow()\
		default:\
			break;\
	}\
	if( nFind == TRUE ){\
		m_aucWindowPlane[i]=0;\
		 return NULL;\
	}\
	if( pWindow == NULL ){\
		m_aucWindowPlane[i]=0;\
		return NULL;\
	}\
	if( pPanel == NULL ){\
		pWindow->Create( &m_Frame );\
		pWindow->Delete();\
		delete pWindow;\
		m_aucWindowPlane[i]=0;\
		return NULL;\
	}\
	pWindow->SetMemorySpace( GMEM_SPACE_GWIN_WINDOW, (unsigned char)i );\
	pPanel->SetMemorySpace( GMEM_SPACE_GWIN_WINDOW, (unsigned char)i );\
	pWindow->Create( &m_Frame );\
	pWindow->AttachPanel( pPanel );\
	pPanel->Create( pWindow );\
	AddWindow( pWindow );\
	pPanel->OnCreate( pWindow, &nReturnValue );\
	return pWindow;\
}\

#endif /* _GCFRAMEANIMATIONSCREEN_HPP_ */

#define _DUMMY_SCENARIO (-1)

#define GClassGUIScriptMP( GClassName )\
long GClassName::GUIScriptDispatcher( unsigned short usMessage, long lLParam, long lUParam )\
{\
	if( this == NULL ){\
		return -1;\
	}\
	if( usMessage != GM_SCENARIO_EXEC ){\
		return -1;\
	}\
	switch( lUParam ){\
		case _DUMMY_SCENARIO:\
		break;\

#define GEndClassGUIScriptMP()\
		default:\
			break;\
	}\
	return -1;\
}\

#define GDefGUIScript( scenarioID, method )\
		case scenarioID:\
			method( (void*)lLParam );\
			return 0;\

/* スクリーンオブジェクト */
class GCScreen : public GCBaseWindow
{
public:
	GCScreen();				/* コンストラクタ	*/
	virtual ~GCScreen();	/* デストラクタ		*/

	/* new/delete */
#ifdef ENABLE_EXCEPTION
	void* operator new( size_t stAllocateBlock  ) throw();
#else
	void* operator new( size_t stAllocateBlock  );
#endif
	void operator delete( void *pvMem ); 

	/* 背景 */
	virtual void SetBackGroundDesign( GDesign *pDesign );	/* 設定 */
	virtual GDesign* GetBackGroundDesign();					/* 取得 */

	/* システムフォントリソース */
	virtual void SetSystemFontID( unsigned short usID );	/* 設定 */
	virtual unsigned short GetSystemFontID();				/* 取得 */

/* 色環境 2007/06/14 >> */
	/* システム立体枠リソース */
	virtual void SetSystemBorderID( unsigned short usLayerID, unsigned short usID );	/* 設定 */
	virtual unsigned short GetSystemBorderID( unsigned short usLayerID );				/* 取得 */

	/* システム前景色 */
	virtual void SetSystemForeColor( unsigned short usLayerID, GColor gcColor );		/* 設定 */
	virtual GColor GetSystemForeColor( unsigned short usLayerID );					/* 取得 */

	/* システム背景色 */
	virtual void SetSystemBackColor( unsigned short usLayerID, GColor gcColor );		/* 設定 */
	virtual GColor GetSystemBackColor( unsigned short usLayerID );					/* 取得 */

	/* システムアクティブ色 */
	virtual void SetSystemActiveColor( unsigned short usLayerID, GColor gcColor );	/* 設定 */
	virtual GColor GetSystemActiveColor( unsigned short usLayerID );					/* 取得 */

	/* システム費アクティブ色 */
	virtual void SetSystemInactiveColor( unsigned short usLayerID, GColor gcColor );	/* 設定 */
	virtual GColor GetSystemInactiveColor(unsigned short usLayerID );				/* 取得 */
/* 色環境 2007/06/14 << */

	/* パネル操作 */
	virtual GCPanel *AttachPanel( GCPanel *pNewPanel );	/* 関連付け */
	virtual GCPanel *GetPanel();							/* 取得	*/

	/* フレーム操作 */
	virtual GCFrame *GetFrame();							/* 取得 */

	/* ウィンドウ操作 */
	virtual short AddWindow( GCWindow *pWindow );			/* 追加 */

	/* オブジェクト属性関係 */
	virtual short ImportProperty( const GBaseWindowProperty *pImport );
															/* 設定 */
	virtual void ExportProperty( GBaseWindowProperty *pExport );
															/* 取得 */
	/* 初期化 */
	virtual short Create( GCBaseWindow *pParent );
	virtual void Delete();

	/* 描画処理	*/
	virtual void Paint( GCWDC *pDC );				/* 描画			*/
	virtual void OnDraw( GCWDC *pDC );				/* 描画			*/
	virtual void DrawFrame( GCWDC *pDC );			/* フレーム描画 */
	virtual void DrawPanel( GCWDC *pDC );			/* パネル描画	*/
	virtual void DrawBackGround( GCWDC *pDC );		/* 背景描画		*/
	virtual void AddRefreshRect( GRect *pRefresh, short nErase );
												/* 再描画領域登録	*/	
	virtual void OnDrawWindow( GCWDC *pDC, long lStart, long lEnd, long lNow, GCBaseWindow **pWinArray, GRect *pClip );

#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	/* マウス/タッチ移動イベント */
	virtual long MouseMove(long ulStatus, GPoint gptPoint );
	virtual long OnMouseMove(long ulStatus, GPoint gptPoint );
	virtual long OnNcMouseMove(long ulStatus, GPoint gptPoint );
	virtual long MouseMoveFrame( unsigned long ulStatus, GPoint gptPoint );
	virtual long MouseMovePanel( unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */
	/* 左マウスボタンプレス処理	*/
	virtual long LButtonPress( unsigned long ulStatus, 
											GPoint gptPoint );	
										/* プレス処理 					*/
	virtual long OnLButtonPress( unsigned long ulStatus, 
											GPoint gptPoint );
										/* クライアント領域プレス			*/
	/* 左マウスボタンリリース処理 */
	virtual void LButtonRelease( unsigned long ulStatus, 
											GPoint gptPoint );
										/* リリース処理 					*/
	virtual void OnLButtonRelease( unsigned long ulStatus, 
											GPoint gptPoint );
										/* クライアント領域リリース		*/
	virtual long LButtonPressFrame( unsigned long ulStatus, GPoint gptPoint );
										/* 関連付けされたGFrameオブジェクト左マウスボタンプレス処理 */
	virtual long LButtonPressPanel( unsigned long ulStatus, GPoint gptPoint );
										/* 関連付けパネル左マウスボタンプレス処理 */
#ifdef _ENABLE_RBUTTON_
	/* 右マウスボタンプレス処理	*/
	virtual long RButtonPress(  unsigned long ulStatus, 
											GPoint gptPoint );
										/* プレス処理					*/
	virtual long OnRButtonPress(  unsigned long ulStatus, 
											GPoint gptPoint );
										/* クライアント領域プレス			*/
	/* 右マウスボタンリリース処理 */
	virtual void RButtonRelease( unsigned long ulStatus, 
											GPoint gptPoint );
										/* リリース処理 					*/
	virtual void OnRButtonRelease( unsigned long ulStatus, 
											GPoint gptPoint );
										/* クライアント領域リリース		*/
	virtual long RButtonPressFrame( unsigned long ulStatus, GPoint gptPoint );
										/* 関連付けされたGFrameオブジェクト右マウスボタンプレス処理 */
	virtual long RButtonPressPanel( unsigned long ulStatus, GPoint gptPoint );
										/* 関連付けパネル右マウスボタンプレス処理 */
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

	/* キープレス/リリース */
	virtual long KeyPress( unsigned short usKeyCode, 
									unsigned long ulStatus );
														/* プレス　*/
	virtual void KeyRelease( unsigned short usKeyCode,
									unsigned long ulStatus );
														/* リリース	*/
	/* 文字入力 */
	virtual void Char( unsigned short usCharCode, 
									unsigned long ulStatus );

	/* フォーカス設定 */
	virtual void ChangeFocus( GCBaseWindow *pNewObject );	/* 切替 */
	virtual GCBaseWindow *GetFocus();						/* 取得 */
	virtual void SetFocusStatus( short fStatus );		/* フォーカス状態設定	*/

	/* イベント振分 */
	virtual long DispatchMessage( GEventMessage *gemMsg );

	/* 描画コンテキスト */
	virtual GCWDC *GetWDC();								/* 取得 */

	virtual void SetPanelPlane( unsigned char ucIndex, unsigned char ucFlag );
	virtual unsigned char GetPanelPlane( unsigned char ucIndex );

	virtual void SetWindowPlane( unsigned char ucIndex, unsigned char ucFlag ); 
	virtual unsigned char GetWindowPlane( unsigned char ucIndex );

	/* オブジェクトのフォーカス有無	*/
	virtual void SetExitStatus( short fStatus );			/* 設定	*/
	virtual short GetExitStatus();							/* 取得	*/

	/* 汎用形状状態設定/取得	*/
	virtual void SetSystemStatus( unsigned long ulSystem, short fStatus );
															/* 設定	*/
	virtual short GetSystemStatus( unsigned long ulSystem );
															/* 取得	*/
	virtual short DoModal( GCWindow *pWindow, long lLParam, long lUParam );

	/* パレットの使用/不使用	*/
	virtual void SetPaletteStatus( short nStatus );			/* 設定	*/
	virtual short GetPaletteStatus();						/* 取得	*/

	/* システムパレット */
	virtual void SetSystemPaletteID( unsigned short usID );
	virtual unsigned short GetSystemPaletteID();

	/* パレット色数 */
	virtual void SetPaletteColors( unsigned short usPaletteColors );
	virtual unsigned short GetPaletteColors();

	virtual void SetSystemPalette();

	virtual void AddDirtyRect(	GRect *pRefreshRect, short fErase );

	virtual void AddTimerObject( GCBaseWindow *pObject );
	virtual void RemoveTimerObject( GCBaseWindow *pObject );

	virtual void Timer(unsigned short nTimerID );

	virtual void SetEventSearchStatus( unsigned char ucEventSearchStatus );
	virtual unsigned char GetEventSearchStatus();

#ifndef	_DISABLE_GLAYER_
	/* レイヤの使用/不使用	*/
	virtual void SetLayerStatus( short nStatus );		/* 設定	*/
	virtual short GetLayerStatus();						/* 取得	*/

	virtual void AddDirtyRectLayer(	unsigned short usLayerID, GRect *pRefreshRect, short fErase );
#endif /* _DISABLE_GLAYER_ */

	virtual void Active();

	virtual void AddBaseTimerControl();
	virtual void RemoveBaseTimerControl();

#if		(_USE_MULTI_COORDINATE_ != 0)
	/* 複数座標系			*/
	virtual short SetActiveCoordinate( short nActive );
	virtual short GetActiveCoordinate( void );
	virtual	short GetNumCoordinate( void );
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

#if		(_USE_OUTPUT_SELECT_ != 0)
	virtual short SetBaseOutput( short nBaseOutput );
	virtual short SetUniqueOutput( short nOutput, short nEnable );
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

	virtual unsigned long GetBaseTimerInterval();

	virtual void SetCursorType(unsigned char ucCursorType);				
	virtual void GetCursorType(unsigned char *ucCursorType);	

	virtual void SetReleaseType (unsigned char ucType);
	virtual void GetReleaseType (unsigned char *ucType );

	virtual void SetLButtonPressObject( GCBaseWindow *pChild );
	virtual GCBaseWindow* GetLButtonPressObject( void );
	virtual void SetPrevLButtonPressObject( GCBaseWindow *pChild );
	virtual GCBaseWindow* GetPrevLButtonPressObject( void );

	/* KeyPressオブジェクト */
	virtual GCBaseWindow* GetKeyPressObject(void);			/* 取得 */
	virtual void ChangeKeyPressObject(GCBaseWindow* pObject);/* 切換 */

	GCBaseWindow* GetTimerObject(void){ return m_pTimerObject; }

	virtual GCDBChgMgr* GetDBChgMng(void);
	GCWDC *m_pDC;						/* 描画デバイスコンテキスト			*/
protected:
#if		(_USE_MULTI_COORDINATE_ != 0)
	short m_nNumCoordinate;				/* 座標値数							*/
	short m_nActiveCoordinate;			/* 現在アクティブな座標値(0～255)	*/
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
#if		(_USE_OUTPUT_SELECT_ != 0)
	short m_nBaseOutput;				/* 独自出力しない場合に基本とする	*/
										/* 出力先							*/
										/*  0:出力①						*/
										/*  1:出力②						*/
										/*  :								*/
	unsigned short m_usUniqueOutput;	/* 出力先毎の独自表示有無			*/
										/*  0x0001:出力①が独自出力			*/
										/*  0x0002:出力②が独自出力			*/
										/*  0x0004:出力③が独自出力			*/
										/*  :								*/
#endif/*((_USE_OUTPUT_SELECT_ != 0)*/

	GDesign	m_gdBackGroundDesign;			/* 背景デザイン					*/
	unsigned short m_usSystemFontID;		/* システムフォントリソースID	*/
// 色環境 2007/06/14 >>
	unsigned short m_usSystemBorderID[MAX_LAYER_NUM+1];		/* システム立体枠リソースID		*/
	GColor m_gcSystemForeColor[MAX_LAYER_NUM+1];				/* システム前景色				*/
	GColor m_gcSystemBackColor[MAX_LAYER_NUM+1];				/* システム背景色				*/
	GColor m_gcSystemActiveColor[MAX_LAYER_NUM+1];			/* アクティブ色					*/
	GColor m_gcSystemInactiveColor[MAX_LAYER_NUM+1];			/* 非アクティブ色				*/
// 色環境 2007/06/14 <<

	GCPanel *m_pPanel;					/* 関連付けされたパネルオブジェクト	*/
	GCFrame m_Frame;					/* フレームオブジェクト				*/
	GCBaseWindow *m_pOnLBPPanel;		/* 左マウスプレスオブジェクト			*/
	GCBaseWindow *m_pFocus;				/* フォーカスオブジェクト				*/

	HGDRAW m_hDraw;						/* 描画ハンドル						*/

	GRect m_grRefresh;					/* 再描画領域						*/
	GCPanel *m_pOnRBPPanel;				/* 右マウスプレスオブジェクト			*/
#ifndef	_DISABLE_GLAYER_
	char m_fRefreshLayer[16];				/* 再描画フラグ						*/
	GRect m_grRefreshLayer[16];			/* 再描画領域						*/
#endif /* _DISABLE_GLAYER_ */

	GCBaseWindow *m_pModal;				/* モーダルウィンドウ				*/

	GCBaseWindow *m_pTimerObject;		/* ベースタイマのリスト				*/

	unsigned long m_ulSystemStatus;		/* システム状態						*/

	unsigned short  m_usPaletteColors;		/* パレット色数 */
	unsigned short m_usSystemPaletteID;	/* パレットID	*/
	short m_fRefresh;					/* 再描画フラグ						*/
#ifndef	_DISABLE_GLAYER_
	unsigned short m_usMaxLayer;	/* 最大レイヤ数 */
#endif /* _DISABLE_GLAYER_ */

	unsigned char m_ucReleaseType;		/* リリース種別		*/
	unsigned char	m_ucEventSearch;	/* イベントサーチ状態 */
	unsigned char m_aucPanelPlane[GMEM_SPACE_GWIN_PANEL_PLANE_NUM];
	unsigned char m_aucWindowPlane[GMEM_SPACE_GWIN_WINDOW_PLANE_NUM];

	/* クリッピング分割用	*/
	GDirtyRect m_gdrRefresh;
#ifndef	_DISABLE_GLAYER_
	GDirtyRect m_gdrRefreshLayer[MAX_LAYER_NUM];
#endif /* _DISABLE_GLAYER_ */

	virtual short CheckTransparentWindow( GCWindow *pWindow );


	GCBaseWindow *m_pKeyPress;
	short m_nBaseTimerStatus;			/* ベースタイマ動作状態				*/
	short m_nBaseTimerControl;			/* ベースタイマ使用コントロール数	*/

	// GUIデータベース対応 >>
	GCDBChgMgr *m_pDBChgMgr;			/* GUIデータベースChgMgr			*/

	/* GUIデータベース更新要求 */
	virtual long OnRequestUpdataDB( unsigned short usMessage, long lLParam, long lUParam );
	// GUIデータベース対応 <<

	unsigned long m_ulBaseTimerInterval; /* ベースタイマ発行間隔 */
	
	unsigned char m_ucCursorType;			/*カーソル方向*/	
	
	GCBaseWindow *m_pLBPChild;			/* LButtonPressを受け取ったコントロール		*/
	GCBaseWindow *m_pPrevLBPChild;		/* 前回LButtonPressを受け取ったコントロール */

	GCDefMP()					/* メッセージプロシージャ					*/
	GCDefCBMP()					/* コールバックメッセージプロシージャ		*/
	GCDefCreateInstance()		/* オブジェクト生成							*/
	GCDefShowPanel()			/* ベースパネル切り替え						*/
	GCDefCreateGWindow()		/* ウィンドウ生成							*/
	GCDefModalGWindow()			/* ウィンドウ生成							*/
	GCDefLoadGWindow()			/* ウィンドウ生成							*/
};

/* スクリーン取得関数 */
GCScreen *GCWGetScreen();
void GCWSetScreen(GCScreen *pScreen);
short GWSetActiveCoordinate( short nActive );

#endif /* _GCSCREEN_HPP_ */
