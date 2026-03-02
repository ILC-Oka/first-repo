#ifndef _GBASICCONTROL_H_
#define _GBASICCONTROL_H_
#include <genifa.h>
#include <gwin.h>
#include <gcontrol.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GBasicControl GBasicControl;

typedef struct GBasicControl_VMT{
	/* GControl	>> */
	/* GBaseWindow	>> */
	long (*MessageProcedure)( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
	long (*CallBackMessageProcedure)( void* pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
	unsigned short (*GetType)( void* pSelf );
	unsigned short (*GetID)( void* pSelf );
	short (*GetXPosition)( void* pSelf );
	short (*GetYPosition)( void* pSelf );
	void (*GetPosition)( void* pSelf, GPoint *pPosition );
	short (*GetWidth)( void* pSelf );
	short (*GetHeight)( void* pSelf );
	void (*GetSize)( void* pSelf, GPoint *pSize );
	void (*SetBounds)( void* pSelf, GRect *pBounds );
	void (*GetBounds)( void* pSelf, GRect *pBounds );
	void (*CalcClientRect)(  void* pSelf, GRect *pClient );
	void (*GetClientRect)( void *pSelf, GRect *pClient );
	void (*ClientToScreen)( void *pSelf, GRect *pRect );
	unsigned long (*GetStyle)(  void *pSelf );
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
	void (*SetStyleStatus)( void* pSelf, unsigned long ulStyle, short fStatus );
	short (*GetStyleStatus)( void* pSelf, unsigned long ulStyle );
	void (*SetParent)( void* pSelf, GBaseWindow *pParent);
	GBaseWindow* (*GetParent)( void* pSelf );
	void (*SetFocusInformation)( void * pSelf, GFocusInformation *pFocusInfo );
	GFocusInformation *(*GetFocusInformation)( void * pSelf );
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
	long (*MouseMove)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnMouseMove)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcMouseMove)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */
	long (*LButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnLButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcLButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*LButtonRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnLButtonRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnNcLButtonRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
#ifdef _ENABLE_RBUTTON_
	long (*RButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnRButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcRButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*RButtonRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnRButtonRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnNcRButtonRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	long (*KeyPress)( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
	void (*KeyRelease)( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
	void (*SetFocus)( void *pSelf );
	void (*KillFocus)( void *pSelf );
	void (*Timer)( void *pSelf, unsigned short usTimerID );
	long (*User)( void *pSelf, long lLParam, long lUParam );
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

	long (*CallBackMessage)( void *pSelf, unsigned short usMessage, long lLParam, long lUParam );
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
}GBasicControl_VMT;

GDefClass( GBasicControl, GControl )
GDefEnd

GBasicControl *GWNewGBasicControl( void );	/*  ILC 引数がない場合の宣言修正; */
const GBasicControl_VMT *GWGetGBasicControlVMT( void );	/*  ILC 引数がない場合の宣言修正; */
short GWInitGBasicControl( GBasicControl* pSelf );
short GBasicControl_Create( void *pSelf, GBaseWindow *pParent );
void GBasicControl_Delete( void *pSelf );
void GBasicControl_OnDraw( void *pSelf, GWDC *pDC );
long GBasicControl_OnLButtonPress( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
void GBasicControl_OnLButtonRelease( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
long GBasicControl_OnMouseMove( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
long GBasicControl_KeyPress( void *pSelf, unsigned short usKeyCode,	unsigned long ulStatus );
void GBasicControl_KeyRelease( void* pSelf, unsigned short usKeyCode, unsigned long ulStatus );
void GBasicControl_SetFocus( void *pSelf );
void GBasicControl_KillFocus( void *pSelf );
void GBasicControl_Timer( void *pSelf, unsigned short usTimerID );
long GBasicControl_User( void *pSelf, long lLParam, long lUParam );

/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GBasicControl_MessageProcedure				GControl_MessageProcedure
#define GBasicControl_CallBackMessageProcedure		GControl_CallBackMessageProcedure
#define GBasicControl_GetType						GControl_GetType
#define GBasicControl_GetID							GControl_GetID
#define GBasicControl_GetXPosition					GControl_GetXPosition
#define GBasicControl_GetYPosition					GControl_GetYPosition
#define GBasicControl_GetPosition					GControl_GetPosition
#define GBasicControl_GetWidth						GControl_GetWidth
#define GBasicControl_GetHeight						GControl_GetHeight
#define GBasicControl_GetSize						GControl_GetSize
#define GBasicControl_SetBounds						GControl_SetBounds
#define GBasicControl_GetBounds						GControl_GetBounds
#define GBasicControl_CalcClientRect				GControl_CalcClientRect
#define GBasicControl_GetClientRect					GControl_GetClientRect
#define GBasicControl_ClientToScreen				GControl_ClientToScreen
#define GBasicControl_GetStyle						GControl_GetStyle
#define GBasicControl_SetVisibleStatus				GControl_SetVisibleStatus
#define GBasicControl_GetVisibleStatus				GControl_GetVisibleStatus
#define GBasicControl_SetEnableStatus				GControl_SetEnableStatus
#define GBasicControl_GetEnableStatus				GControl_GetEnableStatus
#define GBasicControl_SetConsumableStatus			GControl_SetConsumableStatus
#define GBasicControl_GetConsumableStatus			GControl_GetConsumableStatus
#define GBasicControl_SetCaptionStatus				GControl_SetCaptionStatus
#define GBasicControl_GetCaptionStatus				GControl_GetCaptionStatus
#define GBasicControl_SetFocusStatus				GControl_SetFocusStatus
#define GBasicControl_GetFocusStatus				GControl_GetFocusStatus
#define GBasicControl_SetStyleStatus				GControl_SetStyleStatus
#define GBasicControl_GetStyleStatus				GControl_GetStyleStatus
#define GBasicControl_SetParent						GControl_SetParent
#define GBasicControl_GetParent						GControl_GetParent
#define GBasicControl_SetFocusInformation			GControl_SetFocusInformation
#define GBasicControl_GetFocusInformation			GControl_GetFocusInformation
#define GBasicControl_ImportProperty				GControl_ImportProperty
#define GBasicControl_ExportProperty				GControl_ExportProperty
/* #define GBasicControl_Create						GControl_Create */
/* #define GBasicControl_Delete						GControl_Delete */
#define GBasicControl_Paint							GControl_Paint
/* #define GBasicControl_OnDraw						GControl_OnDraw */
#define GBasicControl_OnNcDraw						GControl_OnNcDraw
#define GBasicControl_AddRefreshRect				GControl_AddRefreshRect
#define GBasicControl_MouseMove						GControl_MouseMove
/* #define GBasicControl_OnMouseMove					GControl_OnMouseMove */
#define GBasicControl_OnNcMouseMove					GControl_OnNcMouseMove
#define GBasicControl_LButtonPress					GControl_LButtonPress
/* #define GBasicControl_OnLButtonPress				GControl_OnLButtonPress */
#define GBasicControl_OnNcLButtonPress				GControl_OnNcLButtonPress
#define GBasicControl_LButtonRelease				GControl_LButtonRelease
/* #define GBasicControl_OnLButtonRelease			GControl_OnLButtonRelease */
#define GBasicControl_OnNcLButtonRelease			GControl_OnNcLButtonRelease
#define GBasicControl_RButtonPress					GControl_RButtonPress
#define GBasicControl_OnRButtonPress				GControl_OnRButtonPress
#define GBasicControl_OnNcRButtonPress				GControl_OnNcRButtonPress
#define GBasicControl_RButtonRelease				GControl_RButtonRelease
#define GBasicControl_OnRButtonRelease				GControl_OnRButtonRelease
#define GBasicControl_OnNcRButtonRelease			GControl_OnNcRButtonRelease
#define GBasicControl_ClientToScreen				GControl_ClientToScreen
#define GBasicControl_Char							GControl_Char
#define GBasicControl_Close							GControl_Close
#define GBasicControl_DeleteChild					GControl_DeleteChild
#define GBasicControl_SetMemorySpace				GControl_SetMemorySpace
#define GBasicControl_GetMemorySpace				GControl_GetMemorySpace
#define GBasicControl_CallBackMessage				GControl_CallBackMessage
#define GBasicControl_SetDrawForceStatus			GControl_SetDrawForceStatus
#define GBasicControl_GetDrawForceStatus			GControl_GetDrawForceStatus
#define GBasicControl_SetRedrawStatus				GControl_SetRedrawStatus
#define GBasicControl_GetRedrawStatus				GControl_GetRedrawStatus
#define GBasicControl_ClearDrawStatus				GControl_ClearDrawStatus
#define GBasicControl_AddDirtyRect					GControl_AddDirtyRect
#define GBasicControl_SetPrevTimerObject			GControl_SetPrevTimerObject
#define GBasicControl_GetPrevTimerObject			GControl_GetPrevTimerObject
#define GBasicControl_SetNextTimerObject			GControl_SetNextTimerObject
#define GBasicControl_GetNextTimerObject			GControl_GetNextTimerObject
#define GBasicControl_SetPrevBlinkControl			GControl_SetPrevBlinkControl
#define GBasicControl_GetPrevBlinkControl			GControl_GetPrevBlinkControl
#define GBasicControl_SetNextBlinkControl			GControl_SetNextBlinkControl
#define GBasicControl_GetNextBlinkControl			GControl_GetNextBlinkControl
#define GBasicControl_SetBlinkStatus				GControl_SetBlinkStatus
#define GBasicControl_GetBlinkStatus				GControl_GetBlinkStatus
#define GBasicControl_SetBlinkEnableStatus			GControl_SetBlinkEnableStatus
#define GBasicControl_GetBlinkEnableStatus			GControl_GetBlinkEnableStatus
#define GBasicControl_StartCaptionBlink				GControl_StartCaptionBlink
#define GBasicControl_StopCaptionBlink				GControl_StopCaptionBlink
#define GBasicControl_SetBlinkType					GControl_SetBlinkType
#define GBasicControl_GetBlinkType					GControl_GetBlinkType
#define GBasicControl_SetPrevScrollControl			GControl_SetPrevScrollControl
#define GBasicControl_GetPrevScrollControl			GControl_GetPrevScrollControl
#define GBasicControl_SetNextScrollControl			GControl_SetNextScrollControl
#define GBasicControl_GetNextScrollControl			GControl_GetNextScrollControl
#define GBasicControl_StartCaptionScroll			GControl_StartCaptionScroll
#define GBasicControl_StopCaptionScroll				GControl_StopCaptionScroll
#define GBasicControl_PauseCaptionScroll			GControl_PauseCaptionScroll
#define GBasicControl_RestartCaptionScroll			GControl_RestartCaptionScroll
#define GBasicControl_SetCaptionScrollStatus		GControl_SetCaptionScrollStatus
#define GBasicControl_GetCaptionScrollStatus		GControl_GetCaptionScrollStatus
#define GBasicControl_IsCaptionOutOfBounds			GControl_IsCaptionOutOfBounds
#define GBasicControl_SetCaptionScrollDelayTime		GControl_SetCaptionScrollDelayTime
#define GBasicControl_GetCaptionScrollDelayTime		GControl_GetCaptionScrollDelayTime
#define GBasicControl_SetCaptionScrollRefreshTime	GControl_SetCaptionScrollRefreshTime
#define GBasicControl_GetCaptionScrollRefreshTime	GControl_GetCaptionScrollRefreshTime
#define GBasicControl_SetCaptionScrollMovementValue	GControl_SetCaptionScrollMovementValue
#define GBasicControl_GetCaptionScrollMovementValue	GControl_GetCaptionScrollMovementValue
#define GBasicControl_SetCaptionScrollStartPosition	GControl_SetCaptionScrollStartPosition
#define GBasicControl_GetCaptionScrollStartPosition	GControl_GetCaptionScrollStartPosition
#define GBasicControl_SetCaptionScrollPosition		GControl_SetCaptionScrollPosition
#define GBasicControl_GetCaptionScrollPosition		GControl_GetCaptionScrollPosition
#define GBasicControl_UpdateScroll					GControl_UpdateScroll
#define GBasicControl_IsCaptionScrollFinish			GControl_IsCaptionScrollFinish
#define GBasicControl_SetCaptionScrollEnable		GControl_SetCaptionScrollEnable
#define GBasicControl_GetCaptionScrollEnable		GControl_GetCaptionScrollEnable
#define GBasicControl_AddDirtyRectLayer				GControl_AddDirtyRectLayer			
#define GBasicControl_SetDrawForceStatusLayer		GControl_SetDrawForceStatusLayer
#define GBasicControl_GetDrawForceStatusLayer		GControl_GetDrawForceStatusLayer
#define GBasicControl_SetRedrawStatusLayer			GControl_SetRedrawStatusLayer
#define GBasicControl_GetRedrawStatusLayer			GControl_GetRedrawStatusLayer
#define GBasicControl_SetLayerID					GControl_SetLayerID
#define GBasicControl_GetLayerID					GControl_GetLayerID
#define GBasicControl_HoldImageData					GControl_HoldImageData
#define GBasicControl_GetImageData					GControl_GetImageData
#define GBasicControl_CleanImageData				GControl_CleanImageData
#define GBasicControl_Active						GControl_Active
#define GBasicControl_OnActive						GControl_OnActive
#define GBasicControl_SetActiveStatus				GControl_SetActiveStatus
#define GBasicControl_GetActiveStatus				GControl_GetActiveStatus
#define  GBasicControl_DrawControl					GControl_DrawControl

#define GBasicControl_OnCreate						GControl_OnCreate
#define GBasicControl_PreDelete						GControl_PreDelete
#define GBasicControl_PreKeyPress					GControl_PreKeyPress
#define GBasicControl_PreKeyRelease					GControl_PreKeyRelease
#define GBasicControl_OnUser						GControl_OnUser
#define GBasicControl_PrePress						GControl_PrePress
#define GBasicControl_PreRelease					GControl_PreRelease
#define GBasicControl_PrePaint						GControl_PrePaint
#define GBasicControl_OnTimer						GControl_OnTimer

#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GBasicControl_SetActiveCoordinate			GControl_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

/* GUIデータベース対応 >> */
#define	GBasicControl_OnUpdateDB					GControl_OnUpdateDB
/* GUIデータベース対応 << */

#define GBasicControl_IsMousePointInBounds			GControl_IsMousePointInBounds

#if		(_USE_OUTPUT_SELECT_ != 0)
#define	GBasicControl_SetOutputSelect				GControl_SetOutputSelect
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

#ifdef __cplusplus
};
#endif

#endif /* _GBASICCONTROL_H_ */
