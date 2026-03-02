#ifndef _GPROGRESSBAR_H_
#define _GPROGRESSBAR_H_
#include <genifa.h>
#include <gwin.h>
#include <gcontrol.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GProgressBar GProgressBar;

typedef struct GProgressBar_VMT{
	/* GControl	>> */
	/* GBaseWindow	>> */
	long (*MessageProcedure)( void*  pSelf, unsigned short usMessage, long lLParam, long lUParam );
	long (*CallBackMessageProcedure)( void*  pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
	/* GBaseWindowのメソッド */
	unsigned short (*GetType)( void*  pSelf );
	unsigned short (*GetID)( void*  pSelf );
	short (*GetXPosition)( void*  pSelf );
	short (*GetYPosition)( void*  pSelf );
	void (*GetPosition)( void*  pSelf, GPoint *pPosition );
	short (*GetWidth)( void*  pSelf );
	short (*GetHeight)( void*  pSelf );
	void (*GetSize)( void*  pSelf, GPoint *pSize );
	void (*SetBounds)( void*  pSelf, GRect *pBounds );
	void (*GetBounds)( void*  pSelf, GRect *pBounds );
	void (*CalcClientRect)(  void*  pSelf, GRect *pClient );
	void (*GetClientRect)( void* pSelf, GRect *pClient );
	void (*ClientToScreen)( void* pSelf, GRect *pRect );
	unsigned long (*GetStyle)(  void* pSelf );
	void (*SetVisibleStatus)( void* pSelf, short fStatus );
	short (*GetVisibleStatus)( void* pSelf );
	void (*SetEnableStatus)( void* pSelf, short fStatus );
	short (*GetEnableStatus)( void* pSelf );
	void (*SetConsumableStatus)( void* pSelf, short fStatus );
	short (*GetConsumableStatus)( void* pSelf );
	void (*SetCaptionStatus)( void* pSelf, short fStatus );
	short (*GetCaptionStatus)( void* pSelf );
	void (*SetFocusStatus)( void* pSelf, short fStatus );
	short (*GetFocusStatus)( void* pSelf );
	void (*SetStyleStatus)( void*  pSelf, unsigned long ulStyle, short fStatus );
	short (*GetStyleStatus)( void*  pSelf, unsigned long ulStyle );
	void (*SetParent)( void*  pSelf, GBaseWindow *pParent);
	GBaseWindow* (*GetParent)( void*  pSelf );
	void (*SetFocusInformation)( void * pSelf, GFocusInformation *pFocusInfo );
	GFocusInformation *(*GetFocusInformation)( void * pSelf );
	short (*Create)( void* pSelf, GBaseWindow *pParent );
	void (*Delete)( void* pSelf );
	short (*ImportProperty)( void* pSelf, const GBaseWindowProperty *pProperty );
	void (*ExportProperty)( void* pSelf, GBaseWindowProperty *pProperty );
	void (*Paint)(  void* pSelf, GWDC *pDC );
	void (*OnDraw)(  void* pSelf, GWDC *pDC );
	void (*OnNcDraw)(  void* pSelf, GWDC *pDC );
	void (*AddRefreshRect)( void* pSelf, GRect *pRefresh, short nErase );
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

	long (*CallBackMessage)( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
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

	/* GProgressBarのメソッド */
	void (*SetRange)( void* pSelf, short nMin, short nMax );
	void (*GetRange)( void* pSelf, short *pMin, short *pMax );
	void (*SetBackGroundDesign)( void* pSelf, GDesign *pDesign );
	GDesign* (*GetBackGroundDesign)( void* pSelf );
	void (*SetBarDesign)( void* pSelf, GDesign *pDesign );
	GDesign* (*GetBarDesign)( void* pSelf );
	void (*SetDirection)( void* pSelf, unsigned char ucDirection );
	unsigned char (*GetDirection)( void* pSelf );
	void (*SetValue)( void* pSelf, short nValue );
	short (*GetValue)( void* pSelf );
	short (*CheckBGEraseStatus)( void *pSelf );
}GProgressBar_VMT;

GDefClass( GProgressBar, GControl )
	long lMin;
	long lMax;
	
	GDesign gdBackGroundDesign;
	GDesign gdBarDesign;
	unsigned char ucDirection;

	long lValue;
GDefEnd

GProgressBar *GWNewGProgressBar( void );	/*  ILC 引数がない場合の宣言修正; */
const GProgressBar_VMT *GWGetGProgressBarVMT( void );	/*  ILC 引数がない場合の宣言修正; */
short GWInitGProgressBar( GProgressBar* pSelf );

long GProgressBar_MessageProcedure( void*  pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GProgressBar_CallBackMessageProcedure( void*  pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
short GProgressBar_ImportProperty( void* pSelf, const GBaseWindowProperty *pImport );
void GProgressBar_ExportProperty( void* pSelf, GBaseWindowProperty *pExport );
void GProgressBar_SetRange( void* pSelf, short nMin, short nMax );
void GProgressBar_GetRange( void* pSelf, short *pMin, short *pMax );
void GProgressBar_SetBackGroundDesign( void* pSelf, GDesign *pDesign );
GDesign* GProgressBar_GetBackGroundDesign( void* pSelf );
void GProgressBar_SetBarDesign( void* pSelf, GDesign *pDesign );
GDesign* GProgressBar_GetBarDesign( void* pSelf );
void GProgressBar_SetDirection( void* pSelf, unsigned char ucDirection );
unsigned char GProgressBar_GetDirection( void* pSelf );
void GProgressBar_SetValue( void* pSelf, short nValue );
short GProgressBar_GetValue( void* pSelf );
short GProgressBar_CheckBGEraseStatus( void *pSelf );
void GProgressBar_DrawControl(  void * pSelf, GWDC *pDC );

/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GProgressBar_GetType						GControl_GetType
#define GProgressBar_GetID							GControl_GetID
#define GProgressBar_GetXPosition					GControl_GetXPosition
#define GProgressBar_GetYPosition					GControl_GetYPosition
#define GProgressBar_GetPosition					GControl_GetPosition
#define GProgressBar_GetWidth						GControl_GetWidth
#define GProgressBar_GetHeight						GControl_GetHeight
#define GProgressBar_GetSize						GControl_GetSize
#define GProgressBar_SetBounds						GControl_SetBounds
#define GProgressBar_GetBounds						GControl_GetBounds
#define GProgressBar_CalcClientRect					GControl_CalcClientRect
#define GProgressBar_GetClientRect					GControl_GetClientRect
#define GProgressBar_ClientToScreen					GControl_ClientToScreen
#define GProgressBar_GetStyle						GControl_GetStyle
#define GProgressBar_SetVisibleStatus				GControl_SetVisibleStatus
#define GProgressBar_GetVisibleStatus				GControl_GetVisibleStatus
#define GProgressBar_SetEnableStatus				GControl_SetEnableStatus
#define GProgressBar_GetEnableStatus				GControl_GetEnableStatus
#define GProgressBar_SetConsumableStatus			GControl_SetConsumableStatus
#define GProgressBar_GetConsumableStatus			GControl_GetConsumableStatus
#define GProgressBar_SetCaptionStatus				GControl_SetCaptionStatus
#define GProgressBar_GetCaptionStatus				GControl_GetCaptionStatus
#define GProgressBar_SetFocusStatus					GControl_SetFocusStatus
#define GProgressBar_GetFocusStatus					GControl_GetFocusStatus
#define GProgressBar_SetStyleStatus					GControl_SetStyleStatus
#define GProgressBar_GetStyleStatus					GControl_GetStyleStatus
#define GProgressBar_SetParent						GControl_SetParent
#define GProgressBar_GetParent						GControl_GetParent
#define GProgressBar_SetFocusInformation			GControl_SetFocusInformation
#define GProgressBar_GetFocusInformation			GControl_GetFocusInformation
#define GProgressBar_Create							GControl_Create
#define GProgressBar_Delete							GControl_Delete
#define GProgressBar_Paint							GControl_Paint
#define GProgressBar_OnDraw							GControl_OnDraw
#define GProgressBar_OnNcDraw						GControl_OnNcDraw
#define GProgressBar_AddRefreshRect					GControl_AddRefreshRect
#define GProgressBar_MouseMove						GControl_MouseMove
#define GProgressBar_OnMouseMove					GControl_OnMouseMove
#define GProgressBar_OnNcMouseMove					GControl_OnNcMouseMove
#define GProgressBar_LButtonPress					GControl_LButtonPress
#define GProgressBar_OnLButtonPress					GControl_OnLButtonPress
#define GProgressBar_OnNcLButtonPress				GControl_OnNcLButtonPress
#define GProgressBar_LButtonRelease					GControl_LButtonRelease
#define GProgressBar_OnLButtonRelease				GControl_OnLButtonRelease
#define GProgressBar_OnNcLButtonRelease				GControl_OnNcLButtonRelease
#define GProgressBar_RButtonPress				GControl_RButtonPress
#define GProgressBar_OnRButtonPress				GControl_OnRButtonPress
#define GProgressBar_OnNcRButtonPress			GControl_OnNcRButtonPress
#define GProgressBar_RButtonRelease				GControl_RButtonRelease
#define GProgressBar_OnRButtonRelease			GControl_OnRButtonRelease
#define GProgressBar_OnNcRButtonRelease			GControl_OnNcRButtonRelease
#define GProgressBar_KeyPress						GControl_KeyPress
#define GProgressBar_KeyRelease						GControl_KeyRelease
#define GProgressBar_SetFocus						GControl_SetFocus
#define GProgressBar_KillFocus						GControl_KillFocus
#define GProgressBar_Timer							GControl_Timer
#define GProgressBar_User							GControl_User
#define GProgressBar_Char							GControl_Char
#define GProgressBar_Close							GControl_Close
#define GProgressBar_DeleteChild					GControl_DeleteChild
#define GProgressBar_ClientToScreen					GControl_ClientToScreen
#define GProgressBar_SetMemorySpace					GControl_SetMemorySpace
#define GProgressBar_GetMemorySpace					GControl_GetMemorySpace
#define GProgressBar_CallBackMessage				GControl_CallBackMessage
#define GProgressBar_SetDrawForceStatus				GControl_SetDrawForceStatus
#define GProgressBar_GetDrawForceStatus				GControl_GetDrawForceStatus
#define GProgressBar_SetRedrawStatus				GControl_SetRedrawStatus
#define GProgressBar_GetRedrawStatus				GControl_GetRedrawStatus
#define GProgressBar_ClearDrawStatus				GControl_ClearDrawStatus
#define GProgressBar_AddDirtyRect					GControl_AddDirtyRect
#define GProgressBar_SetPrevTimerObject				GControl_SetPrevTimerObject
#define GProgressBar_GetPrevTimerObject				GControl_GetPrevTimerObject
#define GProgressBar_SetNextTimerObject				GControl_SetNextTimerObject
#define GProgressBar_GetNextTimerObject				GControl_GetNextTimerObject
#define GProgressBar_SetPrevBlinkControl			GControl_SetPrevBlinkControl
#define GProgressBar_GetPrevBlinkControl			GControl_GetPrevBlinkControl
#define GProgressBar_SetNextBlinkControl			GControl_SetNextBlinkControl
#define GProgressBar_GetNextBlinkControl			GControl_GetNextBlinkControl
#define GProgressBar_SetBlinkStatus					GControl_SetBlinkStatus
#define GProgressBar_GetBlinkStatus					GControl_GetBlinkStatus
#define GProgressBar_SetBlinkEnableStatus			GControl_SetBlinkEnableStatus
#define GProgressBar_GetBlinkEnableStatus			GControl_GetBlinkEnableStatus
#define GProgressBar_StartCaptionBlink				GControl_StartCaptionBlink
#define GProgressBar_StopCaptionBlink				GControl_StopCaptionBlink
#define GProgressBar_SetBlinkType					GControl_SetBlinkType
#define GProgressBar_GetBlinkType					GControl_GetBlinkType
#define GProgressBar_SetPrevScrollControl			GControl_SetPrevScrollControl
#define GProgressBar_GetPrevScrollControl			GControl_GetPrevScrollControl
#define GProgressBar_SetNextScrollControl			GControl_SetNextScrollControl
#define GProgressBar_GetNextScrollControl			GControl_GetNextScrollControl
#define GProgressBar_StartCaptionScroll				GControl_StartCaptionScroll
#define GProgressBar_StopCaptionScroll				GControl_StopCaptionScroll
#define GProgressBar_PauseCaptionScroll				GControl_PauseCaptionScroll
#define GProgressBar_RestartCaptionScroll			GControl_RestartCaptionScroll
#define GProgressBar_SetCaptionScrollStatus			GControl_SetCaptionScrollStatus
#define GProgressBar_GetCaptionScrollStatus			GControl_GetCaptionScrollStatus
#define GProgressBar_IsCaptionOutOfBounds			GControl_IsCaptionOutOfBounds
#define GProgressBar_SetCaptionScrollDelayTime		GControl_SetCaptionScrollDelayTime
#define GProgressBar_GetCaptionScrollDelayTime		GControl_GetCaptionScrollDelayTime
#define GProgressBar_SetCaptionScrollRefreshTime	GControl_SetCaptionScrollRefreshTime
#define GProgressBar_GetCaptionScrollRefreshTime	GControl_GetCaptionScrollRefreshTime
#define GProgressBar_SetCaptionScrollMovementValue	GControl_SetCaptionScrollMovementValue
#define GProgressBar_GetCaptionScrollMovementValue	GControl_GetCaptionScrollMovementValue
#define GProgressBar_SetCaptionScrollStartPosition	GControl_SetCaptionScrollStartPosition
#define GProgressBar_GetCaptionScrollStartPosition	GControl_GetCaptionScrollStartPosition
#define GProgressBar_SetCaptionScrollPosition		GControl_SetCaptionScrollPosition
#define GProgressBar_GetCaptionScrollPosition		GControl_GetCaptionScrollPosition
#define GProgressBar_UpdateScroll					GControl_UpdateScroll
#define GProgressBar_IsCaptionScrollFinish			GControl_IsCaptionScrollFinish
#define GProgressBar_SetCaptionScrollEnable			GControl_SetCaptionScrollEnable
#define GProgressBar_GetCaptionScrollEnable			GControl_GetCaptionScrollEnable
#define GProgressBar_AddDirtyRectLayer				GControl_AddDirtyRectLayer			
#define GProgressBar_SetDrawForceStatusLayer		GControl_SetDrawForceStatusLayer
#define GProgressBar_GetDrawForceStatusLayer		GControl_GetDrawForceStatusLayer
#define GProgressBar_SetRedrawStatusLayer			GControl_SetRedrawStatusLayer
#define GProgressBar_GetRedrawStatusLayer			GControl_GetRedrawStatusLayer
#define GProgressBar_SetLayerID						GControl_SetLayerID
#define GProgressBar_GetLayerID						GControl_GetLayerID
#define GProgressBar_HoldImageData					GControl_HoldImageData
#define GProgressBar_GetImageData					GControl_GetImageData
#define GProgressBar_CleanImageData					GControl_CleanImageData
#define GProgressBar_Active							GControl_Active
#define GProgressBar_OnActive						GControl_OnActive
#define GProgressBar_SetActiveStatus				GControl_SetActiveStatus
#define GProgressBar_GetActiveStatus				GControl_GetActiveStatus

#define GProgressBar_OnCreate						GControl_OnCreate
#define GProgressBar_PreDelete						GControl_PreDelete
#define GProgressBar_PreKeyPress					GControl_PreKeyPress
#define GProgressBar_PreKeyRelease					GControl_PreKeyRelease
#define GProgressBar_OnUser							GControl_OnUser
#define GProgressBar_PrePress						GControl_PrePress
#define GProgressBar_PreRelease						GControl_PreRelease
#define GProgressBar_PrePaint						GControl_PrePaint
#define GProgressBar_OnTimer						GControl_OnTimer

#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GProgressBar_SetActiveCoordinate			GControl_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

/* GUIデータベース対応 >> */
#define	GProgressBar_OnUpdateDB						GControl_OnUpdateDB
/* GUIデータベース対応 << */

#define GProgressBar_IsMousePointInBounds			GControl_IsMousePointInBounds

#if		(_USE_OUTPUT_SELECT_ != 0)
#define	GProgressBar_SetOutputSelect				GControl_SetOutputSelect
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

#ifdef __cplusplus
};
#endif

#endif /* _GPROGRESSBAR_H_ */
