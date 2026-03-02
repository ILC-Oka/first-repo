#ifndef _GCWINDOW_HPP_
#define _GCWINDOW_HPP_
#include "genifa.h"
#include "gwin.h"
#include "gcbasewindow.hpp"
#include "gcpanel.hpp"


/* ウィンドウオブジェクト */
class GCWindow : public GCBaseWindow
{
public:
	GCWindow();				/* コンストラクタ 	*/
	virtual ~GCWindow();	/* デストラクタ		*/

	/* ウィンドウタイトルバー状態 */
	virtual void SetTitleBarStatus( short fStatus );	/* 設定 */
	virtual short GetTitleBarStatus();					/* 取得 */
	
	/* 終了ボタン状態 */
	virtual void SetCloseButtonStatus( short fStatus );	/* 設定 */
	virtual short GetCloseButtonStatus();				/* 取得 */
	
	/* ウィンドウ枠状態 */
	virtual void SetEdgeStatus( short fStatus );		/* 設定 */
	virtual short GetEdgeStatus();						/* 取得 */

	/* モーダル状態 */
	virtual void SetModalStatus( short fStatus );		/* 設定 */
	virtual short GetModalStatus();					/* 取得 */
	
	/* ウィンドウの各パートの矩形領域取得 */
	virtual void GetPartRect( GRect *pEdge, GRect *pTitleBar, 
										GRect *pCloseButton, GRect *pPanel );

	/* オブジェクト属性関係 */
	virtual short ImportProperty( const GBaseWindowProperty *pImport );
														/* 設定 */
	virtual void ExportProperty( GBaseWindowProperty *pExport );
														/* 取得 */
	virtual void Delete();								/* 終了		*/
	
	/* 描画処理 */
	virtual void Paint( GCWDC *pDC );
	virtual void OnDraw( GCWDC *pDC );
	virtual void DrawPanel( GCWDC *pDC );
	virtual void DrawWindowFrame( GCWDC *pDC );

	/* パネルt登録 */
	virtual GCPanel *AttachPanel( GCPanel *pNewPanel );
	/* パネル取得 */
	virtual GCPanel *GetPanel();

#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	/* マウス/タッチ移動イベント */
	virtual long MouseMove(long ulStatus, GPoint gptPoint );
	virtual long OnMouseMove(long ulStatus, GPoint gptPoint );
	virtual long OnNcMouseMove(long ulStatus, GPoint gptPoint );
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
	virtual long LButtonPressPanel( unsigned long ulStatus, 
											GPoint gptPoint );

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
	virtual long RButtonPressPanel( unsigned long ulStatus, 
											GPoint gptPoint );
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

	/* フォーカス */
	virtual void SetFocus();							/* 設定 */
	virtual void SetFocusStatus( short fStatus );/* フォーカス状態設定	*/

	virtual void DeleteChild( GCBaseWindow *pChild );
												/* 子オブジェクト削除	*/
	/* モーダル */
	virtual void BeginModal();						/* モーダル開始 */
	virtual void EndModal( short nRetValue );		/* モーダル終了	*/
	virtual short GetRetValue();					/* 戻り値取得	*/

	virtual void ClearDrawStatus();

	virtual void Active();

	virtual void PreDelete();
	virtual short PreKeyPress ( unsigned short usKeyCode, unsigned long ulStatus, long *pReturnValue);
	virtual short PreKeyRelease( unsigned short usKeyCode, unsigned long ulStatus );
	virtual short PrePress( unsigned long ulStatus, GPoint gptPoint, long *pReturnValue);
	virtual short PreRelease( unsigned long ulStatus, GPoint gptPoint);
	virtual short PrePaint( GCWDC *pDC );

	virtual short GetLocaleChangeStatus( void );
	virtual void  SetLocaleChangeStatus( void );

#if		(_USE_MULTI_COORDINATE_ != 0)
	/* 複数座標系			*/
	virtual short SetActiveCoordinate( short nActive );
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

	// GUIデータベース対応 >>
	/* GUIデータベース 更新通知用	*/
	virtual void OnUpdateDB( void* pParam );
	// GUIデータベース対応 <<

protected:
	unsigned short m_usStringID;	/* ウィンドウタイトル文字列リソースID 	*/
	GCPanel *m_pPanel;				/* 管理するパネルオブジェクト			*/
	GCBaseWindow *m_pOnLBPPanel;	/* 左マウスプレスオブジェクト			*/
	GCBaseWindow *m_pOnRBPPanel;	/* 右マウスプレスオブジェクト			*/
	short m_nRetValue;

	short	m_fChangeLocale;	/* ロケールが変更されたか否か		*/
								/*	TRUE:変更あり, FALSE:変更なし	*/

	GCDefMP()					/* メッセージプロシージャ					*/
	GCDefCBMP()					/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCWINDOW_HPP_ */
