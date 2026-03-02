#ifndef _GCONTROL_H_
#define _GCONTROL_H_
#include <genifa.h>
#include <gwin.h>
#include <gcblink.h>
#include <gbasewindow.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GControl GControl;

typedef struct GControl_VMT{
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
	void (*CalcClientRect)(  void *pSelf, GRect *pClient );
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
	void (*SetStyleStatus)( void *pSelf, unsigned long ulStyle, short fStatus );
	short (*GetStyleStatus)( void *pSelf, unsigned long ulStyle );
	void (*SetParent)( void *pSelf, GBaseWindow *pParent);
	GBaseWindow* (*GetParent)( void *pSelf );
	void (*SetFocusInformation)( void * pSelf, GFocusInformation *pFocusInfo );
	GFocusInformation *(*GetFocusInformation)( void * pSelf );
	short (*Create)( void *pSelf, GBaseWindow *pParent );
	void (*Delete)( void *pSelf );
	short (*ImportProperty)( void *pSelf, const GBaseWindowProperty *pProperty );
	void (*ExportProperty)( void *pSelf, GBaseWindowProperty *pProperty );
	void (*Paint)(  void *pSelf, GWDC *pDC );
	void (*OnDraw)(  void *pSelf, GWDC *pDC );
	void (*OnNcDraw)(  void *pSelf, GWDC *pDC );
	void (*AddRefreshRect)( void *pSelf, GRect *pRefresh, short nErase );
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	long (*MouseMove)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnMouseMove)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcMouseMove)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */	
	long (*LButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnLButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcLButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*LButtonRelease)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnLButtonRelease)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnNcLButtonRelease)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
#ifdef _ENABLE_RBUTTON_
	long (*RButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnRButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcRButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*RButtonRelease)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnRButtonRelease)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnNcRButtonRelease)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	long (*KeyPress)(  void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
	void (*KeyRelease)(  void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
	void (*SetFocus)(  void *pSelf );
	void (*KillFocus)(  void *pSelf );
	void (*Timer)(  void *pSelf, unsigned short usTimerID );
	long (*User)(  void *pSelf, long lLParam, long lUParam );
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
	GBaseWindow *(*GetPrevTimerObject)( void *pSelf );
	void (*SetNextTimerObject)( void *pSelf, GBaseWindow *pbwNext  );
	GBaseWindow *(*GetNextTimerObject)( void *pSelf );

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

	long (*CallBackMessage)( void *pSelf, unsigned short usMessage, long lLParam, long lUParam );
	void (*SetPrevBlinkControl)( void *pSelf, GControl *pvPrev );
	GControl *(*GetPrevBlinkControl)( void *pSelf );
	void (*SetNextBlinkControl)( void *pSelf, GControl *pvNext );
	GControl *(*GetNextBlinkControl)( void *pSelf );
	void (*SetBlinkStatus)( void *pSelf, unsigned char ucBlinkStatus );
	unsigned char (*GetBlinkStatus)( void *pSelf );
	void (*SetBlinkEnableStatus)( void *pSelf, unsigned char ucEnable );
	unsigned char (*GetBlinkEnableStatus)( void *pSelf ); 
	void (*StartCaptionBlink)( void *pSelf );
	void (*StopCaptionBlink)( void *pSelf );
	void (*SetBlinkType)( void *pSelf, unsigned char ucBlinkType );
	unsigned char (*GetBlinkType)( void *pSelf );
	void (*SetPrevScrollControl)( void *pSelf, GControl *pvPrev );
	GControl *(*GetPrevScrollControl)( void *pSelf );
	void (*SetNextScrollControl)( void *pSelf, GControl *pvNext );
	GControl *(*GetNextScrollControl)( void *pSelf );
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
}GControl_VMT;

GDefClass( GControl, GBaseWindow )
#if		(_USE_OUTPUT_SELECT_ != 0)
	unsigned short usOutputSelect;			/* 出力先選択		*/
											/*	0x0001:出力①	*/
											/*	0x0002:出力②	*/
											/*	0x0004:出力③	*/
											/*	:				*/
#endif/*((_USE_OUTPUT_SELECT_ != 0)*/
	GCaptionBlink	gcbBlink;
	GCaptionScroll	gcsScroll;
GDefEnd

GControl *GWNewGControl( void );	/*  ILC 引数がない場合の宣言修正; */
const GControl_VMT *GWGetGControlVMT( void );	/*  ILC 引数がない場合の宣言修正; */
short GWInitGControl( GControl *pSelf );
long GControl_MessageProcedure( void *  pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GControl_CallBackMessageProcedure( void *  pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
short GControl_Create( void * pSelf, GBaseWindow *pParent );
void GControl_Delete( void * pSelf );
short GControl_ImportProperty(void *pSelf, const GBaseWindowProperty *pProperty);
void GControl_ExportProperty(void *pSelf, GBaseWindowProperty *pProperty);
void GControl_OnDraw(  void * pSelf, GWDC *pDC );
void GControl_AddRefreshRect( void *pSelf, GRect *pRefresh, short nErase );
long GControl_OnMouseMove(  void * pSelf, unsigned long ulStatus, GPoint gptPoint );
long GControl_OnLButtonPress(  void * pSelf, unsigned long ulStatus, GPoint gptPoint );
void GControl_OnLButtonRelease(  void * pSelf, unsigned long ulStatus, GPoint gptPoint );
#ifdef _ENABLE_RBUTTON_
long GControl_OnRButtonPress(  void * pSelf, unsigned long ulStatus, GPoint gptPoint );
void GControl_OnRButtonRelease(  void * pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_RBUTTON_ */
long GControl_KeyPress(  void * pSelf, unsigned short usKeyCode, unsigned long ulStatus );
void GControl_KeyRelease(  void * pSelf, unsigned short usKeyCode, unsigned long ulStatus );
void GControl_SetFocus(  void * pSelf );
void GControl_KillFocus(  void * pSelf );
void GControl_Timer(  void * pSelf, unsigned short usTimerID );
long GControl_User(  void * pSelf, long lLParam, long lUParam );
long GControl_CallBackMessage( void * pSelf, unsigned short usMessage, long lLParam, long lUParam );

void GControl_SetPrevBlinkControl( void *pSelf, GControl *pvPrev );
GControl *GControl_GetPrevBlinkControl( void *pSelf );
void GControl_SetNextBlinkControl( void *pSelf, GControl *pvNext );
GControl *GControl_GetNextBlinkControl( void *pSelf );
void GControl_SetBlinkStatus( void *pSelf, unsigned char ucBlinkStatus );
unsigned char GControl_GetBlinkStatus( void *pSelf );
void GControl_SetBlinkEnableStatus( void *pSelf, unsigned char ucEnable ) ;
unsigned char GControl_GetBlinkEnableStatus( void *pSelf );
void GControl_StartCaptionBlink( void *pSelf );
void GControl_StopCaptionBlink( void *pSelf );
void GControl_SetBlinkType( void *pSelf, unsigned char ucBlinkType );
unsigned char GControl_GetBlinkType( void *pSelf );
void GControl_SetPrevScrollControl( void *pSelf, GControl *pvPrev );
GControl *GControl_GetPrevScrollControl( void *pSelf );
void GControl_SetNextScrollControl( void *pSelf, GControl *pvNext );
GControl *GControl_GetNextScrollControl( void *pSelf );
void GControl_StartCaptionScroll( void *pSelf );
void GControl_StopCaptionScroll( void *pSelf );
void GControl_PauseCaptionScroll( void *pSelf );
void GControl_RestartCaptionScroll( void *pSelf );
void GControl_SetCaptionScrollStatus( void *pSelf, unsigned char ucStatus );
unsigned char GControl_GetCaptionScrollStatus( void *pSelf );
short GControl_IsCaptionOutOfBounds( void *pSelf );
void GControl_SetCaptionScrollDelayTime( void *pSelf, unsigned long ulTime );
unsigned long GControl_GetCaptionScrollDelayTime( void *pSelf );
void GControl_SetCaptionScrollRefreshTime( void *pSelf, unsigned long ulTime );
unsigned long GControl_GetCaptionScrollRefreshTime( void *pSelf );
void GControl_SetCaptionScrollMovementValue( void *pSelf, unsigned short usMovementValue );
unsigned short  GControl_GetCaptionScrollMovementValue( void *pSelf );
void GControl_SetCaptionScrollStartPosition( void *pSelf, unsigned char ucStartPosition );
unsigned char GControl_GetCaptionScrollStartPosition( void *pSelf );
void GControl_SetCaptionScrollPosition( void *pSelf, long lPosition );
long GControl_GetCaptionScrollPosition( void *pSelf );
void GControl_UpdateScroll( void *pSelf );
short GControl_IsCaptionScrollFinish( void *pSelf );
void GControl_SetCaptionScrollEnable( void *pSelf, unsigned char ucEnable );
unsigned char GControl_GetCaptionScrollEnable( void *pSelf );
void GControl_DrawControl( void *pSelf, GWDC *pDC );
#if		(_USE_OUTPUT_SELECT_ != 0)
short GControl_SetOutputSelect(void *pSelf, short nOutput, short nEnable);
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GControl_GetType					GBaseWindow_GetType
#define GControl_GetID						GBaseWindow_GetID
#define GControl_GetXPosition				GBaseWindow_GetXPosition
#define GControl_GetYPosition				GBaseWindow_GetYPosition
#define GControl_GetPosition				GBaseWindow_GetPosition
#define GControl_GetWidth					GBaseWindow_GetWidth
#define GControl_GetHeight					GBaseWindow_GetHeight
#define GControl_GetSize					GBaseWindow_GetSize
#define GControl_SetBounds					GBaseWindow_SetBounds
#define GControl_GetBounds					GBaseWindow_GetBounds
#define GControl_CalcClientRect				GBaseWindow_CalcClientRect
#define GControl_GetClientRect				GBaseWindow_GetClientRect
#define GControl_ClientToScreen				GBaseWindow_ClientToScreen
#define GControl_GetStyle					GBaseWindow_GetStyle
#define GControl_SetVisibleStatus			GBaseWindow_SetVisibleStatus
#define GControl_GetVisibleStatus			GBaseWindow_GetVisibleStatus
#define GControl_SetEnableStatus			GBaseWindow_SetEnableStatus
#define GControl_GetEnableStatus			GBaseWindow_GetEnableStatus
#define GControl_SetConsumableStatus		GBaseWindow_SetConsumableStatus
#define GControl_GetConsumableStatus		GBaseWindow_GetConsumableStatus
#define GControl_SetCaptionStatus			GBaseWindow_SetCaptionStatus
#define GControl_GetCaptionStatus			GBaseWindow_GetCaptionStatus
#define GControl_SetFocusStatus				GBaseWindow_SetFocusStatus
#define GControl_GetFocusStatus				GBaseWindow_GetFocusStatus
#define GControl_SetStyleStatus				GBaseWindow_SetStyleStatus
#define GControl_GetStyleStatus				GBaseWindow_GetStyleStatus
#define GControl_SetFocusInformation		GBaseWindow_SetFocusInformation
#define GControl_GetFocusInformation		GBaseWindow_GetFocusInformation
#define GControl_SetParent					GBaseWindow_SetParent
#define GControl_GetParent					GBaseWindow_GetParent
/* #define GControl_ImportProperty				GBaseWindow_ImportProperty */
/* #define GControl_ExportProperty				GBaseWindow_ExportProperty */
#define GControl_Paint						GBaseWindow_Paint
/* #define GControl_OnDraw						GBaseWindow_OnDraw */
#define GControl_OnNcDraw					GBaseWindow_OnNcDraw
/* #define GControl_AddRefreshRect			GBaseWindow_AddRefreshRect */
#define GControl_MouseMove					GBaseWindow_MouseMove
#define GControl_OnNcMouseMove				GBaseWindow_OnNcMouseMove
#define GControl_LButtonPress				GBaseWindow_LButtonPress
#define GControl_OnNcLButtonPress			GBaseWindow_OnNcLButtonPress
#define GControl_LButtonRelease				GBaseWindow_LButtonRelease
#define GControl_OnNcLButtonRelease			GBaseWindow_OnNcLButtonRelease
#define GControl_RButtonPress				GBaseWindow_RButtonPress
#define GControl_OnNcRButtonPress			GBaseWindow_OnNcRButtonPress
#define GControl_RButtonRelease				GBaseWindow_RButtonRelease
#define GControl_OnNcRButtonRelease			GBaseWindow_OnNcRButtonRelease
#define GControl_Char						GBaseWindow_Char
#define GControl_Close						GBaseWindow_Close
#define GControl_DeleteChild				GBaseWindow_DeleteChild
#define GControl_ClientToScreen				GBaseWindow_ClientToScreen
#define GControl_SetMemorySpace				GBaseWindow_SetMemorySpace
#define GControl_GetMemorySpace				GBaseWindow_GetMemorySpace
#define GControl_SetDrawForceStatus			GBaseWindow_SetDrawForceStatus
#define GControl_GetDrawForceStatus			GBaseWindow_GetDrawForceStatus
#define GControl_SetRedrawStatus			GBaseWindow_SetRedrawStatus
#define GControl_GetRedrawStatus			GBaseWindow_GetRedrawStatus
#define GControl_ClearDrawStatus			GBaseWindow_ClearDrawStatus
#define GControl_AddDirtyRect				GBaseWindow_AddDirtyRect
#define GControl_SetPrevTimerObject			GBaseWindow_SetPrevTimerObject
#define GControl_GetPrevTimerObject			GBaseWindow_GetPrevTimerObject
#define GControl_SetNextTimerObject			GBaseWindow_SetNextTimerObject
#define GControl_GetNextTimerObject			GBaseWindow_GetNextTimerObject

#define GControl_AddDirtyRectLayer			GBaseWindow_AddDirtyRectLayer			
#define GControl_SetDrawForceStatusLayer	GBaseWindow_SetDrawForceStatusLayer
#define GControl_GetDrawForceStatusLayer	GBaseWindow_GetDrawForceStatusLayer
#define GControl_SetRedrawStatusLayer		GBaseWindow_SetRedrawStatusLayer
#define GControl_GetRedrawStatusLayer		GBaseWindow_GetRedrawStatusLayer
#define GControl_SetLayerID					GBaseWindow_SetLayerID
#define GControl_GetLayerID					GBaseWindow_GetLayerID
#define GControl_HoldImageData				GBaseWindow_HoldImageData
#define GControl_GetImageData				GBaseWindow_GetImageData
#define GControl_CleanImageData				GBaseWindow_CleanImageData
#define GControl_Active						GBaseWindow_Active
#define GControl_OnActive					GBaseWindow_OnActive
#define GControl_SetActiveStatus			GBaseWindow_SetActiveStatus
#define GControl_GetActiveStatus			GBaseWindow_GetActiveStatus

#define GControl_OnCreate					GBaseWindow_OnCreate
#define GControl_PreDelete					GBaseWindow_PreDelete
#define GControl_PreKeyPress				GBaseWindow_PreKeyPress
#define GControl_PreKeyRelease				GBaseWindow_PreKeyRelease
#define GControl_OnUser						GBaseWindow_OnUser
#define GControl_PrePress					GBaseWindow_PrePress
#define GControl_PreRelease					GBaseWindow_PreRelease
#define GControl_PrePaint					GBaseWindow_PrePaint
#define GControl_OnTimer					GBaseWindow_OnTimer

#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GControl_SetActiveCoordinate		GBaseWindow_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
/* GUIデータベース対応 >> */
#define	GControl_OnUpdateDB					GBaseWindow_OnUpdateDB
/* GUIデータベース対応 << */

#define GControl_IsMousePointInBounds		GBaseWindow_IsMousePointInBounds

#ifdef __cplusplus
};
#endif

#endif /* _GCONTROL_H_ */
