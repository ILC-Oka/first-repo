#ifndef _GWINDOW_H_
#define _GWINDOW_H_
#include <genifa.h>
#include <gwin.h>
#include <gbasewindow.h>
#include <gbasewindowlist.h>
#include <gevent.h>
#include <gpanel.h>
#include <gframe.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GWindow_VMT{
	/* GBaseWindow	>> */
	long (*MessageProcedure)( void *pSelf, unsigned short usMessage, long lLParam, long lUParam );
	long (*CallBackMessageProcedure)( void *pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
	unsigned short (*GetType)( void *pSelf );
	unsigned short (*GetID)( void *pSelf );
	short (*GetXPosition)( void *pSelf );
	short (*GetYPosition)( void *pSelf );
	void (*GetPosition)( void *pSelf, GPoint *pPosition );
	short (*GetWidth)( void *pSelf );
	short (*GetHeight)( void *pSelf );
	void (*GetSize)( void *pSelf, GPoint *pSize );
	void (*SetBounds)( void *pSelf, GRect *pBounds );
	void (*GetBounds)( void *pSelf, GRect *pBounds );
	void (*CalcClientRect)( void *pSelf, GRect *pClient );
	void (*GetClientRect)( void *pSelf, GRect *pClient );
	void (*ClientToScreen)( void *pSelf, GRect *pRect );
	unsigned long (*GetStyle)( void *pSelf );
	void (*SetVisibleStatus)( void *pSelf, short fStatus );
	short (*GetVisibleStatus)( void *pSelf );
	void (*SetEnableStatus)( void *pSelf, short fStatus );
	short (*GetEnableStatus)( void *pSelf );
	void (*SetConsumableStatus)( void *pSelf, short fStatus );
	short (*GetConsumableStatus)( void *pSelf );
	void (*SetCaptionStatus)( void *pSelf, short fStatus );
	short (*GetCaptionStatus)( void *pSelf );
	void (*SetFocusStatus)( void *pSelf, short fStatus );
	short (*GetFocusStatus)( void *pSelf );
	void (*SetStyleStatus)( void *pSelf, unsigned long ulStyle, short fStatus );
	short (*GetStyleStatus)( void *pSelf, unsigned long ulStyle );
	void (*SetParent)( void *pSelf, GBaseWindow *pParent);
	GBaseWindow* (*GetParent)( void *pSelf );
	void (*SetFocusInformation)( void *pSelf, GFocusInformation *pFocusInfo );
	GFocusInformation *(*GetFocusInformation)( void *pSelf );
	short (*Create)( void *pSelf, GBaseWindow *pParent );
	void (*Delete)( void *pSelf );
	short (*ImportProperty)( void *pSelf, const GBaseWindowProperty *pProperty );
	void (*ExportProperty)( void *pSelf, GBaseWindowProperty *pProperty );
	void (*Paint)( void *pSelf, GWDC *pDC );
	void (*OnDraw)( void *pSelf, GWDC *pDC );
	void (*OnNcDraw)( void *pSelf, GWDC *pDC );
	void (*AddRefreshRect)( void *pSelf, GRect *pRefresh, short nErase );
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	long (*MouseMove)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnMouseMove)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcMouseMove)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */
	long (*LButtonPress)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnLButtonPress)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcLButtonPress)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*LButtonRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnLButtonRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnNcLButtonRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
#ifdef _ENABLE_RBUTTON_
	long (*RButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnRButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcRButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*RButtonRelease)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnRButtonRelease)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnNcRButtonRelease)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	long (*KeyPress)( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
	void (*KeyRelease)( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
	void (*SetFocus)( void *pSelf );
	void (*KillFocus)( void *pSelf );
	void (*Timer)( void *pSelf, unsigned short usTimerID );
	long (*User)( void *pSelf, long lLParam, long lUParam );
	void (*Char)( void *pSelf, unsigned short usCharCode, unsigned long ulStatus );
	void (*Close)( void *pSelf );
	void (*DeleteChild)( void *pSelf, GBaseWindow *pChild );
	void (*SetMemorySpace)( void *pSelf, unsigned char ucType, unsigned char ucPlane );
	void (*GetMemorySpace)( void *pSelf, unsigned char* ucType, unsigned char* ucPlane );
	void (*SetDrawForceStatus)( void *pSelf, short nStatus );
	short (*GetDrawForceStatus)( void *pSelf );	
	void (*SetRedrawStatus)( void *pSelf, short nStatus );
	short (*GetRedrawStatus)( void *pSelf );
	void (*ClearDrawStatus)( void *pSelf );
	void (*AddDirtyRect)(	 void *pSelf, GRect *pRefreshRect, short fErase );
	void (*SetPrevTimerObject)( void *pSelf, GBaseWindow *pbwPrev );
	GBaseWindow* (*GetPrevTimerObject)( void *pSelf );
	void (*SetNextTimerObject)( void *pSelf, GBaseWindow *pbwNext  );
	GBaseWindow* (*GetNextTimerObject)( void *pSelf );
#ifndef	_DISABLE_GLAYER_
	void (*AddDirtyRectLayer)( void *pSelf, unsigned short usLayerID, GRect *pRefreshRect, short fErase );
	void (*SetDrawForceStatusLayer)( void *pSelf,  unsigned short usLayerID, short nStatus );		/* 設定	*/
	short (*GetDrawForceStatusLayer)( void *pSelf,  unsigned short usLayerID );						/* 取得	*/
	void (*SetRedrawStatusLayer)( void *pSelf,  unsigned short usLayerID, short nStatus );			/* 設定	*/
	short (*GetRedrawStatusLayer)( void *pSelf,  unsigned short usLayerID );						/* 取得	*/
	void (*SetLayerID)( void *pSelf, unsigned short usLayerID );
	unsigned short (*GetLayerID)( void *pSelf );
#endif/*_DISABLE_GLAYER_*/
	void *(*HoldImageData)(void *pSelf, HGVRAM hGVram, GBitBltSrc tBitBltSrc);
	void *(*GetImageData)(void *pSelf, HGVRAM hGVram, GBitBltSrc tBitBltSrc);
	void (*CleanImageData)(void *pSelf);
	void (*Active)( void *pSelf );
	void (*OnActive)( void *pSelf );
	void (*SetActiveStatus)( void *pSelf, short nActive );
	short (*GetActiveStatus)( void *pSelf );
	
	void (*OnCreate)( void *pSelf, GBaseWindow *pParent, short *pReturnValue );
	void (*PreDelete)( void *pSelf );
	short (*PreKeyPress)( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus, long *pReturnValue);
	short (*PreKeyRelease)( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
	void (*OnUser)( void *pSelf, long lLParam, long lUParam, long *pReturnValue );
	short (*PrePress)( void *pSelf, unsigned long ulStatus, GPoint gptPoint, long *pReturnValue);
	short (*PreRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint);
	short (*PrePaint)( void *pSelf, GWDC *pDC );
	void (*OnTimer)( void *pSelf, unsigned short usTimerID );
#if		(_USE_MULTI_COORDINATE_ != 0)
	short (*SetActiveCoordinate)( void *pSelf, short nActive );
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
/* GUIデータベース対応 >> */
	void (*OnUpdateDB)( void *pSelf, void* pParam );
/* GUIデータベース対応 << */
	short (*IsMousePointInBounds)( void* pSelf, GPoint gptPoint );
	/* GBaseWindow	<< */

	GPanel *(*AttachPanel)( void *pSelf, GPanel *pPanel );
	GPanel *(*GetPanel)( void *pSelf );
#ifndef _DISABLE_POINTING_DEVICE_
	long (*LButtonPressPanel)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
#ifdef _ENABLE_RBUTTON_	
	long (*RButtonPressPanel)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	void (*DrawPanel)( void *pSelf, GWDC *pDC );
	void (*SetTitleBarStatus)( void *pSelf, short fStatus );	/*  タイトルバー有無設定 */
	short (*GetTitleBarStatus)( void *pSelf );					/*  タイトルバー有無取得 */
	void (*SetCloseButtonStatus)( void *pSelf, short fStatus );	/*  終了ボタン有無設定 */
	short (*GetCloseButtonStatus)( void *pSelf );				/*  終了ボタン有無取得 */
	void (*SetEdgeStatus)( void *pSelf, short fStatus );		/*  ウィンドウ枠有無設定 */
	short (*GetEdgeStatus)( void *pSelf );						/*  ウィンドウ枠有無取得 */
	void (*GetPartRect)( void *pSelf, GRect *pEdge, GRect *pTitleBar, GRect *pCloseButton, GRect *pPanel );
	void (*SetModalStatus)( void *pSelf, short fStatus );		/*  ウィンドウ枠有無設定 */
	short (*GetModalStatus)( void *pSelf );						/*  ウィンドウ枠有無取得 */
	void (*BeginModal)( void *pSelf );
	void (*EndModal)( void *pSelf, short nRetValue );
	short (*GetRetValue)( void *pSelf );
}GWindow_VMT;

GDefClass(GWindow,GBaseWindow)
	unsigned short usStringID;
	GPanel *pPanel;
#ifndef _DISABLE_POINTING_DEVICE_
	GPanel *pOnLBPPanel;
#ifdef _ENABLE_RBUTTON_
	GPanel *pOnRBPPanel;
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	short nRetValue;
	short fChangeLocale;		/* ロケールが変更されたか否か		*/
								/*	TRUE:変更あり, FALSE:変更なし	*/
GDefEnd

typedef struct GWindow GWindow;

GWindow *GWNewGWindow( void );
const GWindow_VMT *GWGetGWindowVMT( void );
short GWInitGWindow( GWindow *pSelf );

long GWindow_MessageProcedure( void *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GWindow_CallBackMessageProcedure( void *pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
short GWindow_ImportProperty( void *pSelf, const GBaseWindowProperty *pImport );
void GWindow_ExportProperty( void *pSelf, GBaseWindowProperty *pExport );
void GWindow_Paint( void *pSelf, GWDC *pDC );
void GWindow_OnDraw( void *pSelf, GWDC *pDC );
void GWindow_DrawWindowFrame( void *pSelf, GWDC *pDC );
void GWindow_SetFocus( void *pSelf );
void GWindow_Delete( void *pSelf );
void GWindow_DeleteChild( void *pSelf, GBaseWindow *pDeleteChild );

#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
long GWindow_MouseMove( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */
long GWindow_OnLButtonPress(  void* pSelf, unsigned long ulStatus, GPoint gptPoint );
void GWindow_OnLButtonRelease(  void* pSelf, unsigned long ulStatus, GPoint gptPoint );
long GWindow_LButtonPressPanel( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
#ifdef _ENABLE_RBUTTON_
long GWindow_OnRButtonPress(  void* pSelf, unsigned long ulStatus, GPoint gptPoint );
void GWindow_OnRButtonRelease(  void* pSelf, unsigned long ulStatus, GPoint gptPoint );
long GWindow_RButtonPressPanel( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

GPanel* GWindow_AttachPanel( void *pSelf, GPanel *pNewPanel );
void GWindow_DrawPanel( void *pSelf, GWDC *pDC );
GPanel* GWindow_GetPanel( void *pSelf );
void GWindow_SetTitleBarStatus( void *pSelf, short fStatus );	/*  タイトルバー有無設定 */
short GWindow_GetTitleBarStatus( void *pSelf );					/*  タイトルバー有無取得 */
void GWindow_SetCloseButtonStatus( void *pSelf, short fStatus );	/*  終了ボタン有無設定 */
short GWindow_GetCloseButtonStatus( void *pSelf );				/*  終了ボタン有無取得 */
void GWindow_SetEdgeStatus( void *pSelf, short fStatus );		/*  ウィンドウ枠有無設定 */
short GWindow_GetEdgeStatus( void *pSelf );						/*  ウィンドウ枠有無取得 */
void GWindow_GetPartRect( void *pSelf, GRect *pEdge, GRect *pTitleBar, GRect *pCloseButton, GRect *pPanel );
void GWindow_SetModalStatus( void *pSelf, short fStatus );
short GWindow_GetModalStatus( void *pSelf );
void GWindow_BeginModal( void *pSelf );
void GWindow_EndModal( void *pSelf, short nRetValue );
short GWindow_GetRetValue( void *pSelf );
void GWindow_ClearDrawStatus( void *pSelf );
void GWindow_SetFocusStatus( void *pSelf, short fStatus );
void GWindow_Active( void *pSelf );

void GWindow_PreDelete( void *pSelf );
short GWindow_PreKeyPress( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus, long *pReturnValue );
short GWindow_PreKeyRelease( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
short GWindow_PrePress( void *pSelf, unsigned long ulStatus, GPoint gptPoint, long *pReturnValue );
short GWindow_PreRelease( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
short GWindow_PrePaint( void *pSelf, GWDC *pDC );
#if		(_USE_MULTI_COORDINATE_ != 0)
short GWindow_SetActiveCoordinate( void *pSelf, short nActive );
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
// GUIデータベース対応 >>
void GWindow_OnUpdateDB( void *pSelf, void* pParam );	/* GUIデータベース 更新通知用	*/

/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GWindow_GetType							GBaseWindow_GetType
#define GWindow_GetID							GBaseWindow_GetID
#define GWindow_GetXPosition					GBaseWindow_GetXPosition
#define GWindow_GetYPosition					GBaseWindow_GetYPosition
#define GWindow_GetPosition						GBaseWindow_GetPosition
#define GWindow_GetWidth						GBaseWindow_GetWidth
#define GWindow_GetHeight						GBaseWindow_GetHeight
#define GWindow_GetSize							GBaseWindow_GetSize
#define GWindow_SetBounds						GBaseWindow_SetBounds
#define GWindow_GetBounds						GBaseWindow_GetBounds
#define GWindow_CalcClientRect					GBaseWindow_CalcClientRect
#define GWindow_GetClientRect					GBaseWindow_GetClientRect
#define GWindow_ClientToScreen					GBaseWindow_ClientToScreen
#define GWindow_GetStyle						GBaseWindow_GetStyle
#define GWindow_SetVisibleStatus				GBaseWindow_SetVisibleStatus
#define GWindow_GetVisibleStatus				GBaseWindow_GetVisibleStatus
#define GWindow_SetEnableStatus					GBaseWindow_SetEnableStatus
#define GWindow_GetEnableStatus					GBaseWindow_GetEnableStatus
#define GWindow_SetConsumableStatus				GBaseWindow_SetConsumableStatus
#define GWindow_GetConsumableStatus				GBaseWindow_GetConsumableStatus
#define GWindow_SetCaptionStatus				GBaseWindow_SetCaptionStatus
#define GWindow_GetCaptionStatus				GBaseWindow_GetCaptionStatus
#define GWindow_GetFocusStatus					GBaseWindow_GetFocusStatus
#define GWindow_SetStyleStatus					GBaseWindow_SetStyleStatus
#define GWindow_GetStyleStatus					GBaseWindow_GetStyleStatus
#define GWindow_SetFocusInformation				GBaseWindow_SetFocusInformation
#define GWindow_GetFocusInformation				GBaseWindow_GetFocusInformation
#define GWindow_AddRefreshRect					GBaseWindow_AddRefreshRect
#define GWindow_SetParent						GBaseWindow_SetParent
#define GWindow_GetParent						GBaseWindow_GetParent
#define GWindow_Create							GBaseWindow_Create
#define GWindow_OnNcDraw						GBaseWindow_OnNcDraw					
#define GWindow_OnMouseMove						GBaseWindow_OnMouseMove
#define GWindow_OnNcMouseMove					GBaseWindow_OnNcMouseMove
#define GWindow_LButtonPress					GBaseWindow_LButtonPress
#define GWindow_OnNcLButtonPress				GBaseWindow_OnNcLButtonPress
#define GWindow_LButtonRelease					GBaseWindow_LButtonRelease
#define GWindow_OnNcLButtonRelease				GBaseWindow_OnNcLButtonRelease
#define GWindow_RButtonPress					GBaseWindow_RButtonPress
#define GWindow_OnNcRButtonPress				GBaseWindow_OnNcRButtonPress
#define GWindow_RButtonRelease					GBaseWindow_RButtonRelease
#define GWindow_OnNcRButtonRelease				GBaseWindow_OnNcRButtonRelease
#define GWindow_KeyPress						GBaseWindow_KeyPress
#define GWindow_KeyRelease						GBaseWindow_KeyRelease
#define GWindow_KillFocus						GBaseWindow_KillFocus
#define GWindow_Timer							GBaseWindow_Timer
#define GWindow_User							GBaseWindow_User
#define GWindow_Char							GBaseWindow_Char
#define GWindow_Close							GBaseWindow_Close
#define GWindow_ClientToScreen					GBaseWindow_ClientToScreen
#define GWindow_SetMemorySpace					GBaseWindow_SetMemorySpace
#define GWindow_GetMemorySpace					GBaseWindow_GetMemorySpace
#define GWindow_SetDrawForceStatus				GBaseWindow_SetDrawForceStatus
#define GWindow_GetDrawForceStatus				GBaseWindow_GetDrawForceStatus
#define GWindow_SetRedrawStatus					GBaseWindow_SetRedrawStatus
#define GWindow_GetRedrawStatus					GBaseWindow_GetRedrawStatus
#define GWindow_AddDirtyRect					GBaseWindow_AddDirtyRect
#define GWindow_SetPrevTimerObject				GBaseWindow_SetPrevTimerObject
#define GWindow_GetPrevTimerObject				GBaseWindow_GetPrevTimerObject
#define GWindow_SetNextTimerObject				GBaseWindow_SetNextTimerObject
#define GWindow_GetNextTimerObject				GBaseWindow_GetNextTimerObject

#define GWindow_AddDirtyRectLayer				GBaseWindow_AddDirtyRectLayer			
#define GWindow_SetDrawForceStatusLayer			GBaseWindow_SetDrawForceStatusLayer
#define GWindow_GetDrawForceStatusLayer			GBaseWindow_GetDrawForceStatusLayer
#define GWindow_SetRedrawStatusLayer			GBaseWindow_SetRedrawStatusLayer
#define GWindow_GetRedrawStatusLayer			GBaseWindow_GetRedrawStatusLayer
#define GWindow_SetLayerID						GBaseWindow_SetLayerID
#define GWindow_GetLayerID						GBaseWindow_GetLayerID
#define GWindow_HoldImageData					GBaseWindow_HoldImageData
#define GWindow_GetImageData					GBaseWindow_GetImageData
#define GWindow_CleanImageData					GBaseWindow_CleanImageData
#define GWindow_OnActive						GBaseWindow_OnActive
#define GWindow_SetActiveStatus					GBaseWindow_SetActiveStatus
#define GWindow_GetActiveStatus					GBaseWindow_GetActiveStatus

#define GWindow_OnCreate						GBaseWindow_OnCreate
#define GWindow_OnUser							GBaseWindow_OnUser
#define GWindow_OnTimer							GBaseWindow_OnTimer

#if		(_USE_MULTI_COORDINATE_ != 0)
/* #define	GWindow_SetActiveCoordinate			GBaseWindow_SetActiveCoordinate */
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

#define GWindow_IsMousePointInBounds			GBaseWindow_IsMousePointInBounds

#ifdef __cplusplus
};
#endif

#endif /* _GWINDOW_H_ */
