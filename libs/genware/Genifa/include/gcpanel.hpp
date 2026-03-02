#ifndef _GCPANEL_HPP_
#define _GCPANEL_HPP_
#include "genifa.h"
#include "gwin.h"
#include "gcbasewindow.hpp"
#include "gccontrol.hpp"
#include "gcbasewindowlist.hpp"
// 2004.08.17 mod by ILC GEN2ALL-43 >>
#include <gdirtyrect.h>
// 2004.08.17 mod by ILC GEN2ALL-43 <<

/* パネルオブジェクト */
class GCPanel : public GCBaseWindow
{
public:
	GCPanel();				/* コンストラクタ	*/
	virtual ~GCPanel();		/* デストラクタ		*/

	/* 背景デザイン */
	virtual void SetBackGroundDesign( GDesign *pDesign );	/* 設定	*/
	virtual  GDesign *GetBackGroundDesign();				/* 取得	*/

	/* 子オブジェクト操作 */
	virtual short CreateChildren();		/* 子オブジェクト生成登録 		*/
	virtual short AddChild( GCBaseWindow *pChild );
										/* 子オブジェクト追加			*/
	virtual void DeleteAllChildren();	/* 子オブジェクト全削除			*/
	virtual GCBaseWindow *GetChild( unsigned short usID );
										/* 子オブジェクト取得(ID指定) 	*/
	virtual GCBaseWindowList* GetChildList();		
										/* 子オブジェクトのリスト取得	*/

	/* オブジェクト属性関係 */
	virtual short ImportProperty( const GBaseWindowProperty *pImport );
																/* 設定	*/
	virtual void ExportProperty( GBaseWindowProperty *pExport );
																/* 取得	*/

	/* 初期化/終了処理	*/
	virtual short Create( GCBaseWindow *pParent );		/* 初期化		*/
	virtual void Delete();								/* 終了			*/

	/* 描画処理	*/
	virtual void Paint( GCWDC *pDC  );			/* 描画					*/
	virtual void OnDraw( GCWDC *pDC );			/* クライアント描画		*/
	virtual void DrawChildren( GCWDC *pDC  );	/* 子オブジェクト描画		*/
	virtual void DrawBackGround( GCWDC *pDC  );	/* 背景描画				*/
	virtual GCBaseWindow* GetPositionChild( GPoint gptPoint );
	
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	/* マウス/タッチ移動イベント */
	virtual long MouseMove(long ulStatus, GPoint gptPoint );
	virtual long OnMouseMove(long ulStatus, GPoint gptPoint );
	virtual long OnNcMouseMove(long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */
	/* 左マウスボタンプレス処理	*/
	virtual long OnLButtonPress( unsigned long ulStatus, 
											GPoint gptPoint );
										/* クライアント領域プレス			*/
	/* 左マウスボタンリリース処理 */
	virtual void OnLButtonRelease( unsigned long ulStatus, 
											GPoint gptPoint );
										/* クライアント領域リリース		*/
#ifdef _ENABLE_RBUTTON_
	/* 右マウスボタンプレス処理	*/
	virtual long OnRButtonPress(  unsigned long ulStatus, 
											GPoint gptPoint );
										/* クライアント領域プレス			*/
	/* 右マウスボタンリリース処理 */
	virtual void OnRButtonRelease( unsigned long ulStatus, 
											GPoint gptPoint );
										/* クライアント領域リリース		*/
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

	/* キープレス */
	virtual long KeyPress( unsigned short usKeyCode, 
											unsigned long ulStatus );
												/* キープレス			*/
	virtual void SetFocus();					/* フォーカス設定処理	*/
	virtual void KillFocus();					/* フォーカス消滅処理	*/
	virtual void SetFocusStatus( short fStatus );
												/* フォーカス状態設定	*/
	virtual void DeleteChild( GCBaseWindow *pChild );
												/* 子オブジェクト削除	*/
												
	/* フォーカスオブジェクト */
	virtual short SetActiveChild( short nSearch, 
							GCBaseWindow *pActiveChild );	/* 設定 	*/
	virtual GCBaseWindow* GetActiveChild();					/* 取得		*/

	/* モーダル */
	virtual void EndModal( short nRetValue );		/* モーダル終了	*/

	virtual void ClearDrawStatus();

	virtual void AddBlinkControl( GCControl *pControl );
	virtual void RemoveBlinkControl( GCControl *pControl );
	virtual void AddScrollControl( GCControl *pControl );
	virtual void RemoveScrollControl( GCControl *pControl );

	virtual void Timer(unsigned short nTimerID );

	/* クリッピング分割用	*/
	virtual void AddDirtyRect( GRect *pRefreshRect, short fErase );

	virtual short GetLocaleChangeStatus( void );
	virtual void  SetLocaleChangeStatus( void );

#ifndef	_DISABLE_GLAYER_
	virtual void AddDirtyRectLayer( unsigned short usLayerID,
										GRect *pRefreshRect, short fErase );
#endif /* _DISABLE_GLAYER_ */

	virtual GImage *SetPictureData( GImage *pPictureData );
	virtual GImage *GetPictureData();

	virtual void Active();

#if		(_USE_MULTI_COORDINATE_ != 0)
	/* 複数座標系			*/
	virtual short SetActiveCoordinate( short nActive );
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

	virtual void SetNoResponseBaseArea(unsigned short usArea, long ulLength );
	virtual void GetNoResponseBaseArea(unsigned short usArea, long *ulLength );
	virtual void SetReleaseType (unsigned char ucType);
	virtual void GetReleaseType (unsigned char *ucType );

	virtual GCBaseWindow* GetChildAt( unsigned short usIdx );

protected:
	GDesign	m_gdBackGroundDesign;	/* 背景デザイン					*/
	long m_lBlinkOffInterval;
	long m_lBlinkOnInterval;

	GCBaseWindowList m_pChildList;	/* 子オブジェクトのリスト		*/
	GCBaseWindow* m_pOnLBPChild;	/* 左マウスプレスオブジェクト	*/
	GCBaseWindow* m_pOnRBPChild;	/* 右マウスプレスオブジェクト	*/
	GCBaseWindow* m_pActiveChild;	/* アクティブコントロール		*/

	GCControl *m_pBlinkControl;			/* ブリンクコントロールリスト		*/
	GCControl *m_pScrollControl;		/* スクロールコントロールリスト		*/

	GSystemTime m_stPrevBlinkTime;		/* 前回ブリンク時間	*/

	/* クリッピング分割用	*/
	GDirtyRect m_gdrRefresh;
#ifndef	_DISABLE_GLAYER_
	GDirtyRect m_gdrRefreshLayer[MAX_LAYER_NUM];
#endif /* _DISABLE_GLAYER_ */

	GImage* m_pPictureData;				/* ピクチャデータ	*/

	short	m_fChangeLocale;	/* ロケールが変更されたか否か		*/
								/*	TRUE:変更あり, FALSE:変更なし	*/
	unsigned char m_ucBlinkStatus;		/* ブリンク状態		*/
	unsigned char m_ucReleaseType;		/* リリース種別		*/

	unsigned short m_usNoResponseBaseUp;	/* 不感領域:上 */
	unsigned short m_usNoResponseBaseDown;	/* 不感領域:下 */
	unsigned short m_usNoResponseBaseLeft;	/* 不感領域:左 */
	unsigned short m_usNoResponseBaseRight;	/* 不感領域:右 */

	GCDefMP()			/* メッセージプロシージャ					*/
	GCDefCBMP()			/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCPANEL_HPP_ */
