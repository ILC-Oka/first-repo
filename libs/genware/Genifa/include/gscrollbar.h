#ifndef _GSCROLLBAR_H_
#define _GSCROLLBAR_H_
#include <genifa.h>
#include <gwin.h>
#include <gcontrol.h>

#ifdef __cplusplus
extern "C" {
#endif

#define ARROW_COLOR	0

typedef struct GScrollBar GScrollBar;

typedef struct GScrollBar_VMT{
	/* GControl	>> */
	/* GBaseWindow	>> */
	long (*MessageProcedure)(void * pSelf, unsigned short usMessage, long lLParam, long lUParam );
	long (*CallBackMessageProcedure)(void * pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
	/* GBaseWindowのメソッド */
	unsigned short (*GetType)(void * pSelf );
	unsigned short (*GetID)(void * pSelf );
	short (*GetXPosition)(void * pSelf );
	short (*GetYPosition)(void * pSelf );
	void (*GetPosition)(void * pSelf, GPoint *pPosition );
	short (*GetWidth)(void * pSelf );
	short (*GetHeight)(void * pSelf );
	void (*GetSize)(void * pSelf, GPoint *pSize );
	void (*SetBounds)(void * pSelf, GRect *pBounds );
	void (*GetBounds)(void * pSelf, GRect *pBounds );
	void (*CalcClinetRect)(  void*  pSelf, GRect *pClient );
	void (*GetClientRect)(void  *pSelf, GRect *pClient );
	void (*ClientToScreen)(void  *pSelf, GRect *pRect );
	unsigned long (*GetStyle)(  void* pSelf );
	void (*SetVisibleStatus)(void  *pSelf, short fStatus );
	short (*GetVisibleStatus)(void  *pSelf );
	void (*SetEnableStatus)(void  *pSelf, short fStatus );
	short (*GetEnableStatus)(void  *pSelf );
	void (*SetConsumableStatus)(void  *pSelf, short fStatus );
	short (*GetConsumableStatus)(void  *pSelf );
	void (*SetCaptionStatus)(void  *pSelf, short fStatus );
	short (*GetCaptionStatus)(void  *pSelf );
	void (*SetFocusStatus)(void  *pSelf, short fStatus );
	short (*GetFocusStatus)(void  *pSelf );
	void (*SetStyleStatus)(void * pSelf, unsigned long ulStyle, short fStatus );
	short (*GetStyleStatus)(void * pSelf, unsigned long ulStyle );
	void (*SetParent)(void * pSelf, GBaseWindow *pParent);
	GBaseWindow* (*GetParent)(void * pSelf );
	void (*SetFocusInformation)( void * pSelf, GFocusInformation *pFocusInfo );
	GFocusInformation *(*GetFocusInformation)( void * pSelf );
	short (*Create)(void  *pSelf, GBaseWindow *pParent );
	void (*Delete)(void  *pSelf );
	short (*ImportProperty)(void  *pSelf, const GBaseWindowProperty *pProperty );
	void (*ExportProperty)(void  *pSelf, GBaseWindowProperty *pProperty );
	void (*Paint)(  void* pSelf, GWDC *pDC );
	void (*OnDraw)(  void* pSelf, GWDC *pDC );
	void (*OnNcDraw)(  void* pSelf, GWDC *pDC );
	void (*AddRefreshRect)(void  *pSelf, GRect *pRefresh, short nErase );
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	long (*MouseMove)(  void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnMouseMove)(  void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcMouseMove)(  void* pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */
	long (*LButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnLButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcLButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*LButtonRelease)(  void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnLButtonRelease)(  void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnNcLButtonRelease)(  void* pSelf, unsigned long ulStatus, GPoint gptPoint );
#ifdef _ENABLE_RBUTTON_
	long (*RButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnRButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcRButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*RButtonRelease)(  void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnRButtonRelease)(  void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnNcRButtonRelease)(  void* pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	long (*KeyPress)(  void* pSelf, unsigned short usKeyCode, unsigned long ulStatus );
	void (*KeyRelease)(  void* pSelf, unsigned short usKeyCode, unsigned long ulStatus );
	void (*SetFocus)(  void* pSelf );
	void (*KillFocus)(  void* pSelf );
	void (*Timer)(  void* pSelf, unsigned short usTimerID );
	long (*User)(  void* pSelf, long lLParam, long lUParam );
	void (*Char)( void * pSelf, unsigned short usCharCode, unsigned long ulStatus );
	void (*Close)( void * pSelf );
	void (*DeleteChild)( void * pSelf, GBaseWindow *pChild );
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
#endif /* _DISABLE_GLAYER_ */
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
	/* GBaseWindow	>> */

	long (*CallBackMessage)(void  *pSelf, unsigned short usMessage, long lLParam, long lUParam );
	void (*SetPrevBlinkControl)( void *pSelf, GControl *pvPrev );
	GControl* (*GetPrevBlinkControl)( void *pSelf );
	void (*SetNextBlinkControl)( void *pSelf, GControl *pvNext );
	GControl* (*GetNextBlinkControl)( void *pSelf );
	void (*SetBlinkStatus)( void *pSelf, unsigned char ucBlinkStatus );
	unsigned char (*GetBlinkStatus)( void *pSelf );
	void (*SetBlinkEnableStatus)( void *pSelf, unsigned char ucEnable );
	unsigned char (*GetBlinkEnableStatus)( void *pSelf ); 
	void (*StartCaptionBlink)( void *pSelf );
	void (*StopCaptionBlink)( void *pSelf );
	void (*SetBlinkType)( void *pSelf, unsigned char ucBlinkType );
	unsigned char (*GetBlinkType)( void *pSelf );
	void (*SetPrevScrollControl)( void *pSelf, GControl *pvPrev );
	GControl* (*GetPrevScrollControl)( void *pSelf );
	void (*SetNextScrollControl)( void *pSelf, GControl *pvNext );
	GControl* (*GetNextScrollControl)( void *pSelf );
	void (*StartCaptionScroll)( void *pSelf );
	void (*StopCaptionScroll)( void *pSelf );
	void (*PauseCaptionScroll)( void *pSelf );
	void (*RestartCaptionScroll)( void *pSelf );
	void (*SetCaptionScrollStatus)( void *pSelf, unsigned char ucStatus );
	unsigned char (*GetCaptionScrollStatus)( void *pSelf );
	short (*IsCaptionOutOfBounds)( void *pSelf );
	void (*SetCaptionScrollDelayTime)( void *pSelf, unsigned long ulTime );
	unsigned long (*GetCaptionScrollDelayTime)( void *pSelf );
	void (*SetCaptionScrollRefreshTime)( void *pSelf, unsigned long ulTime );
	unsigned long (*GetCaptionScrollRefreshTime)( void *pSelf );
	void (*SetCaptionScrollMovementValue)( void *pSelf, unsigned short usMovementValue );
	unsigned short  (*GetCaptionScrollMovementValue)( void *pSelf );
	void (*SetCaptionScrollStartPosition)( void *pSelf, unsigned char ucStartPosition );
	unsigned char (*GetCaptionScrollStartPosition)( void *pSelf );
	void (*SetCaptionScrollPosition)( void *pSelf, long lPosition );
	long (*GetCaptionScrollPosition)( void *pSelf );
	short (*IsCaptionScrollFinish)( void *pSelf );
	void (*SetCaptionScrollEnable)( void *pSelf, unsigned char ucEnable );
	unsigned char (*GetCaptionScrollEnable)( void *pSelf );
	void (*UpdateScroll)( void *pSelf );
	void (*DrawControl)( void *pSelf, GWDC *pDC );
#if		(_USE_OUTPUT_SELECT_ != 0)
	short (*SetOutputSelect)(void *pSelf, short nOutput, short nEnable);
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
	/* GControl	<< */

	/* GScrollBarのメソッド */
	void (*SetScrollPosition)(void  *pSelf, long lPosition );
	long (*GetScrollPosition)(void  *pSelf );
	void (*SetRange)(void  *pSelf, long lMin, long lMax );
	void (*GetRange)(void  *pSelf, long *pMin, long *pMax );
	void (*DrawArrowMark)(void  *pSelf, GWDC *pDC, unsigned char usMarkType, GRect *pRect );
	void (*GetScrollPartsRect)(void  *pSelf, GRect *pInside, GRect *pPrevButton, GRect *pNextButton, GRect *pBar );
	unsigned char (*GetPart)(void  *pSelf, GPoint *pPoint );
#ifndef __GDELETE_PROP_BORDER__
	void (*SetBorderID)( void *pSelf, unsigned short usID );
	unsigned short (*GetBorderID)( void *pSelf );
#endif/* __GDELETE_PROP_BORDER__ */
	void (*SetScrollButtonColor)( void *pSelf, GColor gcColor );
	GColor (*GetScrollButtonColor)( void *pSelf );
	void (*SetScrollBarColor)( void *pSelf, GColor gcColor );
	GColor (*GetScrollBarColor)( void *pSelf );
}GScrollBar_VMT;

GDefClass( GScrollBar, GControl )
	GColor gcScrollButtonColor;
	GColor gcScrollBarColor;
	long lMin;
	long lMax;
	long lPos;
	short ucPressParts;
#ifndef __GDELETE_PROP_BORDER__
	unsigned short usBorderID;
#endif/* __GDELETE_PROP_BORDER__ */
GDefEnd

GScrollBar *GWNewGScrollBar( void );	/*  ILC 引数がない場合の宣言修正; */
const GScrollBar_VMT *GWGetGScrollBarVMT( void );	/*  ILC 引数がない場合の宣言修正; */
short GWInitGScrollBar( GScrollBar* pSelf );

long GScrollBar_MessageProcedure( void*  pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GScrollBar_CallBackMessageProcedure( void*  pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
short GScrollBar_ImportProperty( void* pSelf, const GBaseWindowProperty *pImport );
void GScrollBar_ExportProperty( void* pSelf, GBaseWindowProperty *pExport );
void GScrollBar_DrawControl(  void * pSelf, GWDC *pDC );
void GScrollBar_SetScrollPosition( void* pSelf, long lPosition );
long GScrollBar_GetScrollPosition( void* pSelf );
void GScrollBar_SetRange( void* pSelf, long lMin, long lMax );
void GScrollBar_GetRange( void* pSelf, long *pMin, long *pMax );
void GScrollBar_DrawArrowMark( void* pSelf, GWDC *pDC, unsigned char usMarkType, GRect *pRect );
void GScrollBar_GetScrollPartsRect( void* pSelf, GRect *pInside, GRect *pPrevButton, GRect *pNextButton, GRect *pBar );
unsigned char GScrollBar_GetPart( void* pSelf, GPoint *pPoint );
long GScrollBar_OnLButtonPress(	void* pSelf, unsigned long ulStatus, GPoint gptPoint );
void GScrollBar_OnLButtonRelease(	void* pSelf, unsigned long ulStatus, GPoint gptPoint );
void GScrollBar_SetBorderID( void *pSelf, unsigned short usID );
unsigned short GScrollBar_GetBorderID( void *pSelf );
void GScrollBar_SetScrollButtonColor( void *pSelf, GColor gcColor );
GColor GScrollBar_GetScrollButtonColor( void *pSelf );
void GScrollBar_SetScrollBarColor( void *pSelf, GColor gcColor );
GColor GScrollBar_GetScrollBarColor( void *pSelf );

/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GScrollBar_GetType							GControl_GetType
#define GScrollBar_GetID							GControl_GetID
#define GScrollBar_GetXPosition						GControl_GetXPosition
#define GScrollBar_GetYPosition						GControl_GetYPosition
#define GScrollBar_GetPosition						GControl_GetPosition
#define GScrollBar_GetWidth							GControl_GetWidth
#define GScrollBar_GetHeight						GControl_GetHeight
#define GScrollBar_GetSize							GControl_GetSize
#define GScrollBar_SetBounds						GControl_SetBounds
#define GScrollBar_GetBounds						GControl_GetBounds
#define GScrollBar_CalcClientRect					GControl_CalcClientRect
#define GScrollBar_GetClientRect					GControl_GetClientRect
#define GScrollBar_ClientToScreen					GControl_ClientToScreen
#define GScrollBar_GetStyle							GControl_GetStyle
#define GScrollBar_SetVisibleStatus					GControl_SetVisibleStatus
#define GScrollBar_GetVisibleStatus					GControl_GetVisibleStatus
#define GScrollBar_SetEnableStatus					GControl_SetEnableStatus
#define GScrollBar_GetEnableStatus					GControl_GetEnableStatus
#define GScrollBar_SetConsumableStatus				GControl_SetConsumableStatus
#define GScrollBar_GetConsumableStatus				GControl_GetConsumableStatus
#define GScrollBar_SetCaptionStatus					GControl_SetCaptionStatus
#define GScrollBar_GetCaptionStatus					GControl_GetCaptionStatus
#define GScrollBar_SetFocusStatus					GControl_SetFocusStatus
#define GScrollBar_GetFocusStatus					GControl_GetFocusStatus
#define GScrollBar_SetStyleStatus					GControl_SetStyleStatus
#define GScrollBar_GetStyleStatus					GControl_GetStyleStatus
#define GScrollBar_SetParent						GControl_SetParent
#define GScrollBar_GetParent						GControl_GetParent
#define GScrollBar_SetFocusInformation				GControl_SetFocusInformation
#define GScrollBar_GetFocusInformation				GControl_GetFocusInformation
#define GScrollBar_Create							GControl_Create
#define GScrollBar_Delete							GControl_Delete
#define GScrollBar_Paint							GControl_Paint
#define GScrollBar_OnDraw							GControl_OnDraw
#define GScrollBar_OnNcDraw							GControl_OnNcDraw
#define GScrollBar_AddRefreshRect					GControl_AddRefreshRect
#define GScrollBar_MouseMove						GControl_MouseMove
#define GScrollBar_OnMouseMove						GControl_OnMouseMove
#define GScrollBar_OnNcMouseMove					GControl_OnNcMouseMove
#define GScrollBar_LButtonPress						GControl_LButtonPress
#define GScrollBar_OnNcLButtonPress					GControl_OnNcLButtonPress
#define GScrollBar_LButtonRelease					GControl_LButtonRelease
#define GScrollBar_OnNcLButtonRelease				GControl_OnNcLButtonRelease
#define GScrollBar_RButtonPress						GControl_RButtonPress
#define GScrollBar_OnRButtonPress					GControl_OnRButtonPress
#define GScrollBar_OnNcRButtonPress					GControl_OnNcRButtonPress
#define GScrollBar_RButtonRelease					GControl_RButtonRelease
#define GScrollBar_OnRButtonRelease					GControl_OnRButtonRelease
#define GScrollBar_OnNcRButtonRelease				GControl_OnNcRButtonRelease
#define GScrollBar_KeyPress							GControl_KeyPress
#define GScrollBar_KeyRelease						GControl_KeyRelease
#define GScrollBar_SetFocus							GControl_SetFocus
#define GScrollBar_KillFocus						GControl_KillFocus
#define GScrollBar_Timer							GControl_Timer
#define GScrollBar_User								GControl_User
#define GScrollBar_Char								GControl_Char
#define GScrollBar_Close							GControl_Close
#define GScrollBar_DeleteChild						GControl_DeleteChild
#define GScrollBar_SetMemorySpace					GControl_SetMemorySpace
#define GScrollBar_GetMemorySpace					GControl_GetMemorySpace
#define GScrollBar_ClientToScreen					GControl_ClientToScreen
#define GScrollBar_CallBackMessage					GControl_CallBackMessage
#define GScrollBar_SetDrawForceStatus				GControl_SetDrawForceStatus
#define GScrollBar_GetDrawForceStatus				GControl_GetDrawForceStatus
#define GScrollBar_SetRedrawStatus					GControl_SetRedrawStatus
#define GScrollBar_GetRedrawStatus					GControl_GetRedrawStatus
#define GScrollBar_ClearDrawStatus					GControl_ClearDrawStatus
#define GScrollBar_AddDirtyRect						GControl_AddDirtyRect
#define GScrollBar_SetPrevTimerObject				GControl_SetPrevTimerObject
#define GScrollBar_GetPrevTimerObject				GControl_GetPrevTimerObject
#define GScrollBar_SetNextTimerObject				GControl_SetNextTimerObject
#define GScrollBar_GetNextTimerObject				GControl_GetNextTimerObject
#define GScrollBar_SetPrevBlinkControl				GControl_SetPrevBlinkControl
#define GScrollBar_GetPrevBlinkControl				GControl_GetPrevBlinkControl
#define GScrollBar_SetNextBlinkControl				GControl_SetNextBlinkControl
#define GScrollBar_GetNextBlinkControl				GControl_GetNextBlinkControl
#define GScrollBar_SetBlinkStatus					GControl_SetBlinkStatus
#define GScrollBar_GetBlinkStatus					GControl_GetBlinkStatus
#define GScrollBar_SetBlinkEnableStatus				GControl_SetBlinkEnableStatus
#define GScrollBar_GetBlinkEnableStatus				GControl_GetBlinkEnableStatus
#define GScrollBar_StartCaptionBlink				GControl_StartCaptionBlink
#define GScrollBar_StopCaptionBlink					GControl_StopCaptionBlink
#define GScrollBar_SetBlinkType						GControl_SetBlinkType
#define GScrollBar_GetBlinkType						GControl_GetBlinkType
#define GScrollBar_SetPrevScrollControl				GControl_SetPrevScrollControl
#define GScrollBar_GetPrevScrollControl				GControl_GetPrevScrollControl
#define GScrollBar_SetNextScrollControl				GControl_SetNextScrollControl
#define GScrollBar_GetNextScrollControl				GControl_GetNextScrollControl
#define GScrollBar_StartCaptionScroll				GControl_StartCaptionScroll
#define GScrollBar_StopCaptionScroll				GControl_StopCaptionScroll
#define GScrollBar_PauseCaptionScroll				GControl_PauseCaptionScroll
#define GScrollBar_RestartCaptionScroll				GControl_RestartCaptionScroll
#define GScrollBar_SetCaptionScrollStatus			GControl_SetCaptionScrollStatus
#define GScrollBar_GetCaptionScrollStatus			GControl_GetCaptionScrollStatus
#define GScrollBar_IsCaptionOutOfBounds				GControl_IsCaptionOutOfBounds
#define GScrollBar_SetCaptionScrollDelayTime		GControl_SetCaptionScrollDelayTime
#define GScrollBar_GetCaptionScrollDelayTime		GControl_GetCaptionScrollDelayTime
#define GScrollBar_SetCaptionScrollRefreshTime		GControl_SetCaptionScrollRefreshTime
#define GScrollBar_GetCaptionScrollRefreshTime		GControl_GetCaptionScrollRefreshTime
#define GScrollBar_SetCaptionScrollMovementValue	GControl_SetCaptionScrollMovementValue
#define GScrollBar_GetCaptionScrollMovementValue	GControl_GetCaptionScrollMovementValue
#define GScrollBar_SetCaptionScrollStartPosition	GControl_SetCaptionScrollStartPosition
#define GScrollBar_GetCaptionScrollStartPosition	GControl_GetCaptionScrollStartPosition
#define GScrollBar_SetCaptionScrollPosition			GControl_SetCaptionScrollPosition
#define GScrollBar_GetCaptionScrollPosition			GControl_GetCaptionScrollPosition
#define GScrollBar_UpdateScroll						GControl_UpdateScroll
#define GScrollBar_IsCaptionScrollFinish			GControl_IsCaptionScrollFinish
#define GScrollBar_SetCaptionScrollEnable			GControl_SetCaptionScrollEnable
#define GScrollBar_GetCaptionScrollEnable			GControl_GetCaptionScrollEnable
#define GScrollBar_AddDirtyRectLayer				GControl_AddDirtyRectLayer			
#define GScrollBar_SetDrawForceStatusLayer			GControl_SetDrawForceStatusLayer
#define GScrollBar_GetDrawForceStatusLayer			GControl_GetDrawForceStatusLayer
#define GScrollBar_SetRedrawStatusLayer				GControl_SetRedrawStatusLayer
#define GScrollBar_GetRedrawStatusLayer				GControl_GetRedrawStatusLayer
#define GScrollBar_SetLayerID						GControl_SetLayerID
#define GScrollBar_GetLayerID						GControl_GetLayerID
#define GScrollBar_HoldImageData					GControl_HoldImageData
#define GScrollBar_GetImageData						GControl_GetImageData
#define GScrollBar_CleanImageData					GControl_CleanImageData
#define GScrollBar_Active							GControl_Active
#define GScrollBar_OnActive							GControl_OnActive
#define GScrollBar_SetActiveStatus					GControl_SetActiveStatus
#define GScrollBar_GetActiveStatus					GControl_GetActiveStatus

#define GScrollBar_OnCreate							GControl_OnCreate
#define GScrollBar_PreDelete						GControl_PreDelete
#define GScrollBar_PreKeyPress						GControl_PreKeyPress
#define GScrollBar_PreKeyRelease					GControl_PreKeyRelease
#define GScrollBar_OnUser							GControl_OnUser
#define GScrollBar_PrePress							GControl_PrePress
#define GScrollBar_PreRelease						GControl_PreRelease
#define GScrollBar_PrePaint							GControl_PrePaint
#define GScrollBar_OnTimer							GControl_OnTimer


#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GScrollBar_SetActiveCoordinate		GControl_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
/* GUIデータベース対応 >> */
#define	GScrollBar_OnUpdateDB					GControl_OnUpdateDB
/* GUIデータベース対応 << */
#define GScrollBar_IsMousePointInBounds			GControl_IsMousePointInBounds
	
#if		(_USE_OUTPUT_SELECT_ != 0)
#define	GScrollBar_SetOutputSelect					GControl_SetOutputSelect
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

#ifdef __cplusplus
};
#endif

#endif /* _GSCROLLBAR_H_ */
