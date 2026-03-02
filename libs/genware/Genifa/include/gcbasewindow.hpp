#ifndef _GCBASEWINDOW_HPP_
#define _GCBASEWINDOW_HPP_
#include "genifa.h"
#include "gwin.h"
#include "gcwdc.hpp"
#include "string.h"


#define GCDefMP()\
public:\
	virtual long MessageProcedure( unsigned short usMessage, long lLParam, long lUParam );\

#define GCDefCBMP()\
public:\
	virtual long CallBackMessageProcedure(  unsigned short usMessage, unsigned short nID, long lLParam, long lUParam );\

#define GCClassMP( GClassName )\
long GClassName::MessageProcedure( unsigned short usMessage, long lLParam, long lUParam )\
{\
	switch( usMessage ){\
		case GM_DUMMY:\
		{\
			usMessage = usMessage;\
			lLParam = lLParam;\
			lUParam = lUParam;\
		}\
		break;\

#define GCInheritMP( GCSuperClass )\
		default:\
			return GCSuperClass::MessageProcedure( usMessage, lLParam, lUParam );\
	}\
	return -1;\
}\

#define GCEndClassMP()\
		default:\
			break;\
	}\
	return -1;\
}\

#define GCDefMsg( message, method )\
		case message:\
			return method( usMessage, lLParam, lUParam );\

#define GCClassCBMP( GClassName )\
long GClassName::CallBackMessageProcedure( unsigned short usMessage, unsigned short usID, long lLParam, long lUParam )\
{\
	if( usMessage == GM_CB_DUMMY && usID == 0 && lLParam == -1 && lUParam == -1 ){\
		lLParam = lLParam;\
		lUParam = lUParam;\
	}\

#define GCEndClassCBMP()\
	return -1;\
}\

#define GCDefCBMsg( message, id, method )\
	if( usMessage == message && usID == id ){\
		return method( usMessage, lLParam, lUParam );\
	}\

#define GCDef_GM_PAINT()\
		case GM_PAINT:\
			{\
				if( PrePaint( (GCWDC*)lLParam ) == TRUE ){\
					Paint( (GCWDC*)lLParam );\
				}\
				return TRUE;\
			}\

#define GCDef_GM_LBUTTONPRESS()\
		case GM_LBUTTONPRESS:\
			{\
				long lReturnValue = TRUE;\
				if( PrePress( lLParam, *((GPoint*)&lUParam), &lReturnValue ) == TRUE ){\
					LButtonPress( lLParam, *((GPoint*)&lUParam) );\
				}\
				return TRUE;\
			}\

#define GCDef_GM_LBUTTONRELEASE()\
		case GM_LBUTTONRELEASE:\
			{\
				if( PreRelease( lLParam, *((GPoint*)&lUParam) ) == TRUE ){\
					LButtonRelease( lLParam, *((GPoint*)&lUParam) );\
				}\
				return TRUE;\
			}\

#define GCDef_GM_MOUSEMOVE()\
		case GM_MOUSEMOVE:\
			{\
				MouseMove( lLParam, *((GPoint*)&lUParam) );\
				return TRUE;\
			}\

#define GCDef_GM_TIMER()\
		case GM_TIMER:\
			{\
				Timer( (unsigned short)lLParam );\
				OnTimer( (unsigned short)lLParam );\
				return TRUE;\
			}\

#define GCDef_GM_USER()\
		case GM_USER:\
			{\
				return User( lLParam, lUParam );\
			}\

#define GCDef_GM_SHOWPANEL()\
		case GM_SHOWPANEL:\
			{\
				return ShowPanel( lLParam );\
			}\

#define GCDef_GM_SETSTATUS()\
		case GM_SETSTATUS:\
			{\
				SetStatus( (unsigned char)lLParam );\
				return TRUE;\
			}\


#define GCDef_GM_KEYPRESS()\
		case GM_KEYPRESS:\
			{\
				long lReturnValue = TRUE;\
				if( PreKeyPress( (unsigned short)lLParam, lUParam, &lReturnValue ) == TRUE ){\
					lReturnValue = KeyPress( (unsigned short)lLParam, lUParam );\
				}\
				return lReturnValue;\
			}\

#define GCDef_GM_KEYRELEASE()\
		case GM_KEYRELEASE:\
			{\
				if( PreKeyRelease( (unsigned short)lLParam, lUParam ) == TRUE ){\
					KeyRelease( (unsigned short)lLParam, lUParam );\
				}\
				return TRUE;\
			}\

#define GCDef_GM_CHAR()\
		case GM_CHAR:\
			{\
				Char( (unsigned short)lLParam, lUParam );\
				return TRUE;\
			}\

#define GCDef_GM_DELETECHILD()\
		case GM_DELETECHILD:\
			{\
				DeleteChild( (GCBaseWindow*)lLParam );\
				return TRUE;\
			}\

/* フレームアニメーション用	*/
#define GCDef_GM_SETTRANSFORMBOUNDS()\
		case GM_SETTRANSFORMBOUNDS:\
			{\
				return SetTransformBounds( (GRect *)lLParam );\
			}\

#define GCDef_GM_GETTRANSFORMBOUNDS()\
		case GM_GETTRANSFORMBOUNDS:\
			{\
				return GetTransformBounds( (GRect *)lLParam );\
			}\

#define GCDef_GM_GETTRANSFORMCLIENTRECT()\
		case GM_GETTRANSFORMCLIENTRECT:\
			{\
				return GetTransformClientRect( (GRect *)lLParam );\
			}\

// GUIデータベース対応 >>
/* GUIデータベース 更新通知用	*/
#define GCDef_GM_DB_NOTIFY_UPDATE()\
		case GM_DB_NOTIFY_UPDATE:\
			{\
				OnUpdateDB( (void*)lLParam );\
				return TRUE;\
			}\
// GUIデータベース対応 <<

/* すべてのウィンドウ・コントロールのスーパークラス */
class GCBaseWindow
{
public:
	/* 生成・消滅 */
	GCBaseWindow();				/* コンストラクタ 	*/
	virtual ~GCBaseWindow();	/* デストラクタ		*/

	/* 属性設定取得 */

	/* オブジェクトの種類 */
	virtual unsigned short GetType();					/* 取得	*/
	
	/* オブジェクトのID */
	virtual unsigned short GetID();						/* 取得	*/

	/* オブジェクトの位置、サイズ関係*/
	virtual short GetXPosition();					/* 横位置取得	*/
	virtual short GetYPosition();					/* 縦位置取得	*/
	virtual GPoint GetPosition();					/* 縦横位置取得	*/
	virtual void GetPosition( GPoint *pPosition );	/* 縦横位置取得	*/
	virtual short GetWidth();						/* 幅取得		*/
	virtual short GetHeight();						/* 高さ取得		*/
	virtual GPoint GetSize();						/* 幅・高さ取得	*/
	virtual void GetSize( GPoint *pSize );			/* 幅・高さ取得	*/
	
	/* オブジェクトの境界矩形 */
	virtual void SetBounds( GRect *pBounds );		/* 設定			*/
	virtual GRect GetBounds();						/* 取得			*/
	virtual void GetBounds( GRect *pBounds );		/* 取得			*/

	/* クライアント領域 */
	virtual void CalcClientRect( GRect *pClient );	/* 算出			*/
	virtual GRect GetClientRect();					/* 取得 		*/
	virtual void GetClientRect( GRect *pClient );	/* 取得 		*/
	virtual void ClientToScreen( GRect *pRect );	
						/* クラインアント座標のスクリーン座標への変換*/

	/* オブジェクト形状関係*/
	virtual unsigned long GetStyle();				/* 全スタイル取得 		*/

	/* オブジェクトの表示/非表示 */
	virtual void SetVisibleStatus( short nStatus );			/* 設定	*/
	virtual short GetVisibleStatus();						/* 取得	*/

	/* オブジェクトの制御可/制御不可	*/
	virtual void SetEnableStatus( short nStatus );			/* 設定	*/
	virtual short GetEnableStatus();						/* 取得	*/

	/* オブジェクトのイベント消費する/しない	*/
	virtual void SetConsumableStatus( short nStatus );		/* 設定	*/
	virtual short GetConsumableStatus();					/* 取得	*/

	/* オブジェクトのキャプション有無	*/
	virtual void SetCaptionStatus( short nStatus );			/* 設定	*/
	virtual short GetCaptionStatus();						/* 取得	*/

	/* オブジェクトのフォーカス有無	*/
	virtual void SetFocusStatus( short nStatus );			/* 設定	*/
	virtual short GetFocusStatus();							/* 取得	*/

	/* 汎用形状状態設定/取得	*/
	virtual void SetStyleStatus( unsigned long ulStyle, short nStatus );
															/* 設定	*/
	virtual short GetStyleStatus( unsigned long ulStyle );
															/* 取得	*/

	/* 親オブジェクト設定/取得 */
	virtual void SetParent( GCBaseWindow *pParent);			/* 設定	*/
	virtual GCBaseWindow* GetParent();						/* 取得	*/

	/* フォーカス設定情報 */
	virtual void SetFocusInformation( GFocusInformation *pFocusInfo );
															/* 設定	*/
	virtual GFocusInformation *GetFocusInformation();		/* 取得	*/

	/* オブジェクト属性取込/排出 */
	virtual short ImportProperty( const GBaseWindowProperty *pImport );
															/* 設定	*/
	virtual void ExportProperty( GBaseWindowProperty *pExport );
															/* 取得	*/

	/* 初期化/終了処理	*/
	virtual short Create( GCBaseWindow *pParent );		/* 初期化	*/
	virtual void Delete();								/* 終了		*/
	
	/* 描画処理	*/
	virtual void Paint( GCWDC *pDC );	/* 描画								*/
	virtual void OnDraw( GCWDC *pDC );	/* クライアント領域描画 			*/
	virtual void OnNcDraw( GCWDC *pDC );/* 非クライアント領域描画 未使用	*/
	virtual void AddRefreshRect( GRect *pRefresh, short nErase );
										/* 再描画領域登録					*/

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
	virtual long OnNcLButtonPress( unsigned long ulStatus, 
											GPoint gptPoint );
										/* 非クライアント領域プレス		*/

	/* 左マウスボタンリリース処理 */
	virtual void LButtonRelease( unsigned long ulStatus, 
											GPoint gptPoint );
										/* リリース処理 					*/
	virtual void OnLButtonRelease( unsigned long ulStatus, 
											GPoint gptPoint );
										/* クライアント領域リリース		*/
	virtual void OnNcLButtonRelease( unsigned long ulStatus, 
											GPoint gptPoint );
										/* 非クライアント領域リリース		*/
#ifdef _ENABLE_RBUTTON_
	/* 右マウスボタンプレス処理	*/
	virtual long RButtonPress(  unsigned long ulStatus, 
											GPoint gptPoint );
										/* プレス処理					*/
	virtual long OnRButtonPress(  unsigned long ulStatus, 
											GPoint gptPoint );
										/* クライアント領域プレス			*/
	virtual long OnNcRButtonPress( unsigned long ulStatus, 
											GPoint gptPoint );
										/* 非クライアント領域プレス		*/

	/* 右マウスボタンリリース処理 */
	virtual void RButtonRelease( unsigned long ulStatus, 
											GPoint gptPoint );
										/* リリース処理 					*/
	virtual void OnRButtonRelease( unsigned long ulStatus, 
											GPoint gptPoint );
										/* クライアント領域リリース		*/
	virtual void OnNcRButtonRelease( unsigned long ulStatus, 
											GPoint gptPoint );
										/* 非クライアント領域リリース		*/
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

	/* キーボタンプレス/リリース処理 */
	virtual long KeyPress( unsigned short usKeyCode, 
									unsigned long ulStatus );
														/* キープレス処理 	*/
	virtual void KeyRelease( unsigned short usKeyCode,
									unsigned long ulStatus );
														/* キーリリース処理 */
	/* 文字コード処理 */
	virtual void Char( unsigned short usCharCode, unsigned long ulStatus );

	/* フォーカス管理	*/
	virtual void SetFocus();					/* 設定	*/
	virtual void KillFocus();					/* 消滅	*/

	/* タイマ処理 */
	virtual void Timer( unsigned short nTimerID );
	
	/* ユーザ処理 */
	virtual long User( long lLParam, long lUParam );

	/* 終了要求 */
	virtual void Close();

	/* 子オブジェクト削除処理 */
	virtual void DeleteChild( GCBaseWindow *pChild );

	/* メモリ管理情報処理 */
	virtual void SetMemorySpace( unsigned char ucType, unsigned char ucPlane );
	virtual void GetMemorySpace( unsigned char *ucType, unsigned char *ucPlane );

#if		(_USE_MULTI_COORDINATE_ != 0)
	/* 複数座標系			*/
	virtual short SetActiveCoordinate( short nActive );
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

	/* new/delete */
#ifdef ENABLE_EXCEPTION
	void* operator new( size_t stAllocateBlock  ) throw();
#else
	void* operator new( size_t stAllocateBlock  );
#endif
	void operator delete( void *pvMem ); 

	/* 強制描画状態 */
	virtual void SetDrawForceStatus( short nStatus );		/* 設定	*/
	virtual short GetDrawForceStatus();						/* 取得	*/

	/* 再描画状態 */
	virtual void SetRedrawStatus( short nStatus );			/* 設定	*/
	virtual short GetRedrawStatus();						/* 取得	*/

	/* 描画状態クリア */
	virtual void ClearDrawStatus();

	virtual void AddDirtyRect(	GRect *pRefreshRect, short fErase );

	virtual void SetPrevTimerObject( GCBaseWindow *pbwPrev );
	virtual GCBaseWindow* GetPrevTimerObject();

	virtual void SetNextTimerObject( GCBaseWindow *pbwNext  );
	virtual GCBaseWindow* GetNextTimerObject();

#ifndef	_DISABLE_GLAYER_
	virtual void AddDirtyRectLayer(	unsigned short usLayerID, GRect *pRefreshRect, short fErase );

	/* 強制描画状態 */
	virtual void SetDrawForceStatusLayer( unsigned short usLayerID, short nStatus );		/* 設定	*/
	virtual short GetDrawForceStatusLayer( unsigned short usLayerID );						/* 取得	*/

	/* 再描画状態 */
	virtual void SetRedrawStatusLayer( unsigned short usLayerID, short nStatus );			/* 設定	*/
	virtual short GetRedrawStatusLayer( unsigned short usLayerID );						/* 取得	*/

	virtual void SetLayerID( unsigned short usLayerID );
	virtual unsigned short GetLayerID();
#endif	/* _DISABLE_GLAYER_ */

	/* フレームアニメーション用	*/
	virtual short SetTransformBounds( GRect *pRect );
	virtual short GetTransformBounds( GRect *pRect );
	virtual short GetTransformClientRect( GRect *pRect );

	virtual void *HoldImageData(HGVRAM hGVram, GBitBltSrc tBitBltSrc);
	virtual void *GetImageData(HGVRAM hGVram, GBitBltSrc tBitBltSrc);
	virtual void CleanImageData(void);

	virtual void Active();
	virtual void OnActive();
	virtual void SetActiveStatus( short nActive );
	virtual short GetActiveStatus();

	virtual void OnCreate( GCBaseWindow *pParent, short *pReturnValue );
	virtual void PreDelete();
	virtual short PreKeyPress ( unsigned short usKeyCode, unsigned long ulStatus, long *pReturnValue);
	virtual short PreKeyRelease( unsigned short usKeyCode, unsigned long ulStatus );
	virtual void OnUser( long lLParam, long lUParam, long *pReturnValue );
	virtual short PrePress( unsigned long ulStatus, GPoint gptPoint, long *pReturnValue);
	virtual short PreRelease( unsigned long ulStatus, GPoint gptPoint);
	virtual short PrePaint( GCWDC *pDC );
	virtual void OnTimer( unsigned short usTimerID );

// GUIデータベース対応 >>
	/* GUIデータベース 更新通知用	*/
	virtual void OnUpdateDB( void* pParam );
// GUIデータベース対応 <<

	virtual short IsMousePointInBounds( GPoint gptPoint );

protected:
	unsigned short m_usType;				/* 種類						*/
	unsigned short m_usID;					/* ID						*/
	short m_nX;								/* 横方向の位置				*/
	short m_nY;								/* 縦方向の位置				*/
	short m_nWidth;							/* 幅						*/
	short m_nHeight;						/* 高さ						*/
	unsigned long m_ulStyle;				/* 形状						*/
	GCBaseWindow *m_pParent;				/* 親オブジェクト			*/
	GFocusInformation *m_pFocusInfo;		/* フォーカス情報			*/

	unsigned char m_ucMemorySpaceType;		/* 使用メモリ領域種類		*/
	unsigned char m_ucMemorySpacePlane;		/* 使用メモリ領域プレーン	*/

#ifndef	_DISABLE_GLAYER_
	unsigned short m_usLayerID;				/* レイヤリソースID			*/
#endif	/* _DISABLE_GLAYER_ */

	GCBaseWindow *m_gcbwPrevTimerObject;
	GCBaseWindow *m_gcbwNextTimerObject;

#ifndef	_DISABLE_GLAYER_
	unsigned long m_ulLayerDrawFlag;
#endif	/* _DISABLE_GLAYER_ */

	/* フレームアニメーション用	*/
	short m_nActive;						/* アクティブ状態			*/
	short m_fTransformBounds;				/*							*/
	GRect m_grTransformBounds;				/*							*/
	void *m_pvImageData;					/* イメージデータポインタ	*/
	void *m_pvAlphaData;					/* α値用データポインタ		*/

#if		(_USE_MULTI_COORDINATE_ != 0)
	GBound *m_pgbCoords;				/* 複数座標値配列へのポインタ*/
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

	GCDefMP()					/* メッセージプロシージャ					*/
	GCDefCBMP()					/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCBASEWINDOW_HPP_ */
