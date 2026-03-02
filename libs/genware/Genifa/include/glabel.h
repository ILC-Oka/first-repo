#ifndef _GLABEL_H_
#define _GLABEL_H_
#include <genifa.h>
#include <gwin.h>
#include <gcontrol.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GLabel GLabel;

typedef struct GLabel_VMT{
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
	/* GBaseWindow	<< */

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

	/* GLabelのメソッド */
	void (*SetFontID)( void* pSelf, unsigned short usID );
	unsigned short (*GetFontID)( void* pSelf );
	void (*SetStringID)( void* pSelf, unsigned short usID );
	unsigned short (*GetStringID)( void* pSelf );
	void (*SetCaption)( void* pSelf, GCaption *pCaption  );
	GCaption *(*GetCaption)( void* pSelf );
}GLabel_VMT;

GDefClass( GLabel, GControl )
	GCaption gcCaption;						/* キャプション				*/
	unsigned short usStringID;				/* 文字列					*/
	unsigned short usFontID;				/* フォント					*/
GDefEnd

GLabel *GWNewGLabel( void );	/*  ILC 引数がない場合の宣言修正; */
const GLabel_VMT *GWGetGLabelVMT( void );	/*  ILC 引数がない場合の宣言修正; */
short GWInitGLabel( GLabel* pSelf );

long GLabel_MessageProcedure( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GLabel_CallBackMessageProcedure( void* pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
short GLabel_ImportProperty( void* pSelf, const GBaseWindowProperty *pImport );
void GLabel_ExportProperty( void* pSelf, GBaseWindowProperty *pExport );

void GLabel_SetDisplay( void* pSelf, unsigned char ucDisplay );
unsigned char GLabel_GetDisplay( void* pSelf );
void GLabel_SetBorderID( void* pSelf, unsigned short usID );
unsigned short GLabel_GetBorderID( void* pSelf );
void GLabel_SetStatusDesign( void* pSelf, GDesign* pDesigne );
GDesign* GLabel_GetStatusDesign( void* pSelf );
void GLabel_SetFontID(  void* pSelf,unsigned short usID );
unsigned short GLabel_GetFontID( void* pSelf );
void GLabel_SetStringID(  void* pSelf,unsigned short usID );
unsigned short GLabel_GetStringID( void* pSelf );
void GLabel_SetCaption(  void* pSelf,GCaption *pCaption  );
GCaption *GLabel_GetCaption( void* pSelf );
void GLabel_SetStatus( void* pSelf, unsigned char ucStatus );
unsigned char GLabel_GetStatus( void* pSelf );
short GLabel_IsCaptionOutOfBounds( void *pSelf );
short GLabel_IsCaptionScrollFinish( void *pSelf );
void GLabel_DrawControl(  void * pSelf, GWDC *pDC );


/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GLabel_GetType							GControl_GetType
#define GLabel_GetID							GControl_GetID
#define GLabel_GetXPosition						GControl_GetXPosition
#define GLabel_GetYPosition						GControl_GetYPosition
#define GLabel_GetPosition						GControl_GetPosition
#define GLabel_GetWidth							GControl_GetWidth
#define GLabel_GetHeight						GControl_GetHeight
#define GLabel_GetSize							GControl_GetSize
#define GLabel_SetBounds						GControl_SetBounds
#define GLabel_GetBounds						GControl_GetBounds
#define GLabel_CalcClientRect					GControl_CalcClientRect
#define GLabel_GetClientRect					GControl_GetClientRect
#define GLabel_ClientToScreen					GControl_ClientToScreen
#define GLabel_GetStyle							GControl_GetStyle
#define GLabel_SetVisibleStatus					GControl_SetVisibleStatus
#define GLabel_GetVisibleStatus					GControl_GetVisibleStatus
#define GLabel_SetEnableStatus					GControl_SetEnableStatus
#define GLabel_GetEnableStatus					GControl_GetEnableStatus
#define GLabel_SetConsumableStatus				GControl_SetConsumableStatus
#define GLabel_GetConsumableStatus				GControl_GetConsumableStatus
#define GLabel_SetCaptionStatus					GControl_SetCaptionStatus
#define GLabel_GetCaptionStatus					GControl_GetCaptionStatus
#define GLabel_SetFocusStatus					GControl_SetFocusStatus
#define GLabel_GetFocusStatus					GControl_GetFocusStatus
#define GLabel_SetStyleStatus					GControl_SetStyleStatus
#define GLabel_GetStyleStatus					GControl_GetStyleStatus
#define GLabel_SetParent						GControl_SetParent
#define GLabel_GetParent						GControl_GetParent
#define GLabel_SetFocusInformation				GControl_SetFocusInformation
#define GLabel_GetFocusInformation				GControl_GetFocusInformation
#define GLabel_Create							GControl_Create
#define GLabel_Delete							GControl_Delete
#define GLabel_Paint							GControl_Paint
#define GLabel_OnDraw							GControl_OnDraw
#define GLabel_OnNcDraw							GControl_OnNcDraw
#define GLabel_AddRefreshRect					GControl_AddRefreshRect
#define GLabel_MouseMove						GControl_MouseMove
#define GLabel_OnMouseMove						GControl_OnMouseMove
#define GLabel_OnNcMouseMove					GControl_OnNcMouseMove
#define GLabel_LButtonPress						GControl_LButtonPress
#define GLabel_OnLButtonPress					GControl_OnLButtonPress
#define GLabel_OnNcLButtonPress					GControl_OnNcLButtonPress
#define GLabel_LButtonRelease					GControl_LButtonRelease
#define GLabel_OnLButtonRelease					GControl_OnLButtonRelease
#define GLabel_OnNcLButtonRelease				GControl_OnNcLButtonRelease
#define GLabel_RButtonPress				GControl_RButtonPress
#define GLabel_OnRButtonPress			GControl_OnRButtonPress
#define GLabel_OnNcRButtonPress			GControl_OnNcRButtonPress
#define GLabel_RButtonRelease			GControl_RButtonRelease
#define GLabel_OnRButtonRelease			GControl_OnRButtonRelease
#define GLabel_OnNcRButtonRelease		GControl_OnNcRButtonRelease
#define GLabel_KeyPress							GControl_KeyPress
#define GLabel_KeyRelease						GControl_KeyRelease
#define GLabel_SetFocus							GControl_SetFocus
#define GLabel_KillFocus						GControl_KillFocus
#define GLabel_Timer							GControl_Timer
#define GLabel_User								GControl_User
#define GLabel_Char								GControl_Char
#define GLabel_Close							GControl_Close
#define GLabel_DeleteChild						GControl_DeleteChild
#define GLabel_ClientToScreen					GControl_ClientToScreen
#define GLabel_SetMemorySpace					GControl_SetMemorySpace
#define GLabel_GetMemorySpace					GControl_GetMemorySpace
#define GLabel_CallBackMessage					GControl_CallBackMessage
#define GLabel_SetDrawForceStatus				GControl_SetDrawForceStatus
#define GLabel_GetDrawForceStatus				GControl_GetDrawForceStatus
#define GLabel_SetRedrawStatus					GControl_SetRedrawStatus
#define GLabel_GetRedrawStatus					GControl_GetRedrawStatus
#define GLabel_ClearDrawStatus					GControl_ClearDrawStatus
#define GLabel_AddDirtyRect						GControl_AddDirtyRect
#define GLabel_SetPrevTimerObject				GControl_SetPrevTimerObject
#define GLabel_GetPrevTimerObject				GControl_GetPrevTimerObject
#define GLabel_SetNextTimerObject				GControl_SetNextTimerObject
#define GLabel_GetNextTimerObject				GControl_GetNextTimerObject
#define GLabel_SetPrevBlinkControl				GControl_SetPrevBlinkControl
#define GLabel_GetPrevBlinkControl				GControl_GetPrevBlinkControl
#define GLabel_SetNextBlinkControl				GControl_SetNextBlinkControl
#define GLabel_GetNextBlinkControl				GControl_GetNextBlinkControl
#define GLabel_SetBlinkStatus					GControl_SetBlinkStatus
#define GLabel_GetBlinkStatus					GControl_GetBlinkStatus
#define GLabel_SetBlinkEnableStatus				GControl_SetBlinkEnableStatus
#define GLabel_GetBlinkEnableStatus				GControl_GetBlinkEnableStatus
#define GLabel_StartCaptionBlink				GControl_StartCaptionBlink
#define GLabel_StopCaptionBlink					GControl_StopCaptionBlink
#define GLabel_SetBlinkType						GControl_SetBlinkType
#define GLabel_GetBlinkType						GControl_GetBlinkType
#define GLabel_SetPrevScrollControl				GControl_SetPrevScrollControl
#define GLabel_GetPrevScrollControl				GControl_GetPrevScrollControl
#define GLabel_SetNextScrollControl				GControl_SetNextScrollControl
#define GLabel_GetNextScrollControl				GControl_GetNextScrollControl
#define GLabel_StartCaptionScroll				GControl_StartCaptionScroll
#define GLabel_StopCaptionScroll				GControl_StopCaptionScroll
#define GLabel_PauseCaptionScroll				GControl_PauseCaptionScroll
#define GLabel_RestartCaptionScroll				GControl_RestartCaptionScroll
#define GLabel_SetCaptionScrollStatus			GControl_SetCaptionScrollStatus
#define GLabel_GetCaptionScrollStatus			GControl_GetCaptionScrollStatus
#define GLabel_SetCaptionScrollDelayTime		GControl_SetCaptionScrollDelayTime
#define GLabel_GetCaptionScrollDelayTime		GControl_GetCaptionScrollDelayTime
#define GLabel_SetCaptionScrollRefreshTime		GControl_SetCaptionScrollRefreshTime
#define GLabel_GetCaptionScrollRefreshTime		GControl_GetCaptionScrollRefreshTime
#define GLabel_SetCaptionScrollMovementValue	GControl_SetCaptionScrollMovementValue
#define GLabel_GetCaptionScrollMovementValue	GControl_GetCaptionScrollMovementValue
#define GLabel_SetCaptionScrollStartPosition	GControl_SetCaptionScrollStartPosition
#define GLabel_GetCaptionScrollStartPosition	GControl_GetCaptionScrollStartPosition
#define GLabel_SetCaptionScrollPosition			GControl_SetCaptionScrollPosition
#define GLabel_GetCaptionScrollPosition			GControl_GetCaptionScrollPosition
#define GLabel_UpdateScroll						GControl_UpdateScroll
#define GLabel_SetCaptionScrollEnable			GControl_SetCaptionScrollEnable
#define GLabel_GetCaptionScrollEnable			GControl_GetCaptionScrollEnable
#define GLabel_AddDirtyRectLayer				GControl_AddDirtyRectLayer			
#define GLabel_SetDrawForceStatusLayer			GControl_SetDrawForceStatusLayer
#define GLabel_GetDrawForceStatusLayer			GControl_GetDrawForceStatusLayer
#define GLabel_SetRedrawStatusLayer				GControl_SetRedrawStatusLayer
#define GLabel_GetRedrawStatusLayer				GControl_GetRedrawStatusLayer
#define GLabel_SetLayerID						GControl_SetLayerID
#define GLabel_GetLayerID						GControl_GetLayerID
#define GLabel_HoldImageData					GControl_HoldImageData
#define GLabel_GetImageData						GControl_GetImageData
#define GLabel_CleanImageData					GControl_CleanImageData
#define GLabel_Active							GControl_Active
#define GLabel_OnActive							GControl_OnActive
#define GLabel_SetActiveStatus					GControl_SetActiveStatus
#define GLabel_GetActiveStatus					GControl_GetActiveStatus

#define GLabel_OnCreate							GControl_OnCreate
#define GLabel_PreDelete						GControl_PreDelete
#define GLabel_PreKeyPress						GControl_PreKeyPress
#define GLabel_PreKeyRelease					GControl_PreKeyRelease
#define GLabel_OnUser							GControl_OnUser
#define GLabel_PrePress							GControl_PrePress
#define GLabel_PreRelease						GControl_PreRelease
#define GLabel_PrePaint							GControl_PrePaint
#define GLabel_OnTimer							GControl_OnTimer

#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GLabel_SetActiveCoordinate				GControl_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
/* GUIデータベース対応 >> */
#define	GLabel_OnUpdateDB					GControl_OnUpdateDB
/* GUIデータベース対応 << */

#define GLabel_IsMousePointInBounds				GControl_IsMousePointInBounds

#if		(_USE_OUTPUT_SELECT_ != 0)
#define	GLabel_SetOutputSelect					GControl_SetOutputSelect
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

#ifdef __cplusplus
};
#endif

#endif /* _GLABEL_H_ */
