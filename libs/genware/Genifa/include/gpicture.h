#ifndef _GPICTURE_H_
#define _GPICTURE_H_
#include <genifa.h>
#include <gwin.h>
#include <gcontrol.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GPicture GPicture;

typedef struct GPicture_VMT{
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

	/* GPictureのメソッド */
	void (*SetDisplay)( void* pSelf, unsigned char ucDisplay );
	unsigned char (*GetDisplay)( void* pSelf );
#ifndef __GDELETE_PROP_BORDER__
	void (*SetBorderID)( void* pSelf, unsigned short usID );
	unsigned short (*GetBorderID)( void* pSelf );
#endif/* __GDELETE_PROP_BORDER__ */
	void (*SetStatusDesign)( void* pSelf, GDesign* pDesigne );
	GDesign* (*GetStatusDesign)( void* pSelf );
#ifndef __GDELETE_PROP_CAPTION__
	void (*SetFontID)( void* pSelf, unsigned short usID );
	unsigned short (*GetFontID)( void* pSelf );
	void (*SetStringID)( void* pSelf, unsigned short usID );
	unsigned short (*GetStringID)( void* pSelf );
	void (*SetCaption)( void* pSelf, GCaption *pCaption  );
	GCaption *(*GetCaption)( void* pSelf );
#endif/* __GDELETE_PROP_CAPTION__ */
	void (*SetStatus)( void* pSelf, unsigned char ucStatus );
	unsigned char (*GetStatus)( void* pSelf );
	void (*SetMaxStatus)( void *pSelf, unsigned char ucMaxStatus );
	unsigned char (*GetMaxStatus)( void *pSelf );
	short (*CheckBGEraseStatus)( void *pSelf, unsigned short usBeforeID, GDesign *pBefore, unsigned short usAfterID, GDesign *pAfter );
	short (*ConfirmBackDrawing)( void *pSelf );
	GImage *(*SetPictureData)( void *pSelf, unsigned char ucType, GImage *pPictureData );
	void ( *SetImagePos )( void* pSelf, unsigned long ulHPos, unsigned long ulVPos);
	void ( *GetImagePos )( void* pSelf, unsigned long *ulHPos, unsigned long *ulVPos);
}GPicture_VMT;

GDefClass( GPicture, GControl )
#ifndef __GDELETE_PROP_CAPTION__
	GCaption gcCaption;						/* キャプション状態					*/
	unsigned short usStringID;				/* 文字列ID					*/
	unsigned short usFontID;				/* フォント					*/
#endif/* __GDELETE_PROP_CAPTION__ */
#ifndef __GDELETE_PROP_BORDER__
	unsigned short usBorderID;				/* 立体枠					*/
#endif/* __GDELETE_PROP_BORDER__ */
	unsigned char ucDisplay;				/* 表示						*/
	unsigned char ucMaxStatus;				/* 最大状態数				*/
	unsigned char ucStatus;
	GDesign *pStatusDesign;					/* 表示デザイン				*/
	GImage* pPictureData[GPCTR_MAX_PICTUREDATA];	/* 最大ピクチャ数			*/
GDefEnd

GPicture *GWNewGPicture( void );	/*  ILC 引数がない場合の宣言修正; */
const GPicture_VMT *GWGetGPictureVMT( void );	/*  ILC 引数がない場合の宣言修正; */
short GWInitGPicture( GPicture* pSelf );

long GPicture_MessageProcedure( void*  pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPicture_CallBackMessageProcedure( void*  pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
short GPicture_ImportProperty( void* pSelf, const GBaseWindowProperty *pImport );
void GPicture_ExportProperty( void* pSelf, GBaseWindowProperty *pExport );

void GPicture_SetDisplay( void* pSelf, unsigned char ucDisplay );
unsigned char GPicture_GetDisplay( void* pSelf );
void GPicture_SetBorderID( void* pSelf, unsigned short usID );
unsigned short GPicture_GetBorderID( void* pSelf );
void GPicture_SetStatusDesign( void* pSelf, GDesign* pDesigne );
GDesign* GPicture_GetStatusDesign( void* pSelf );
void GPicture_SetFontID(  void* pSelf,unsigned short usID );
unsigned short GPicture_GetFontID( void* pSelf );
void GPicture_SetStringID(  void* pSelf,unsigned short usID );
unsigned short GPicture_GetStringID( void* pSelf );
void GPicture_SetCaption(  void* pSelf,GCaption *pCaption  );
GCaption *GPicture_GetCaption( void* pSelf );
void GPicture_SetStatus( void* pSelf, unsigned char ucStatus );
unsigned char GPicture_GetStatus( void* pSelf );
void GPicture_SetMaxStatus( void *pSelf, unsigned char ucMaxStatus );
unsigned char GPicture_GetMaxStatus( void *pSelf );
short GPicture_CheckBGEraseStatus( void *pSelf, unsigned short usBeforeID, GDesign *pBefore, unsigned short usAfterID, GDesign *pAfter );
short GPicture_IsCaptionOutOfBounds( void *pSelf );
short GPicture_IsCaptionScrollFinish( void *pSelf );
short GPicture_ConfirmBackDrawing( void *pSelf );
GImage *GPicture_SetPictureData( void *pSelf, unsigned char ucType, GImage *pPictureData );
void GPicture_DrawControl(  void * pSelf, GWDC *pDC );
void GPicture_SetImagePos ( void * pSelf, unsigned long ulHPos, unsigned long ulVPos);
void GPicture_GetImagePos ( void * pSelf, unsigned long *ulHPos, unsigned long *ulVPos);

/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GPicture_GetType						GControl_GetType
#define GPicture_GetID							GControl_GetID
#define GPicture_GetXPosition					GControl_GetXPosition
#define GPicture_GetYPosition					GControl_GetYPosition
#define GPicture_GetPosition					GControl_GetPosition
#define GPicture_GetWidth						GControl_GetWidth
#define GPicture_GetHeight						GControl_GetHeight
#define GPicture_GetSize						GControl_GetSize
#define GPicture_SetBounds						GControl_SetBounds
#define GPicture_GetBounds						GControl_GetBounds
#define GPicture_CalcClientRect					GControl_CalcClientRect
#define GPicture_GetClientRect					GControl_GetClientRect
#define GPicture_ClientToScreen					GControl_ClientToScreen
#define GPicture_GetStyle						GControl_GetStyle
#define GPicture_SetVisibleStatus				GControl_SetVisibleStatus
#define GPicture_GetVisibleStatus				GControl_GetVisibleStatus
#define GPicture_SetEnableStatus				GControl_SetEnableStatus
#define GPicture_GetEnableStatus				GControl_GetEnableStatus
#define GPicture_SetConsumableStatus			GControl_SetConsumableStatus
#define GPicture_GetConsumableStatus			GControl_GetConsumableStatus
#define GPicture_SetCaptionStatus				GControl_SetCaptionStatus
#define GPicture_GetCaptionStatus				GControl_GetCaptionStatus
#define GPicture_SetFocusStatus					GControl_SetFocusStatus
#define GPicture_GetFocusStatus					GControl_GetFocusStatus
#define GPicture_SetStyleStatus					GControl_SetStyleStatus
#define GPicture_GetStyleStatus					GControl_GetStyleStatus
#define GPicture_SetParent						GControl_SetParent
#define GPicture_GetParent						GControl_GetParent
#define GPicture_SetFocusInformation			GControl_SetFocusInformation
#define GPicture_GetFocusInformation			GControl_GetFocusInformation
#define GPicture_Create							GControl_Create
#define GPicture_Delete							GControl_Delete
#define GPicture_Paint							GControl_Paint
#define GPicture_OnDraw							GControl_OnDraw
#define GPicture_OnNcDraw						GControl_OnNcDraw
#define GPicture_AddRefreshRect					GControl_AddRefreshRect
#define GPicture_MouseMove						GControl_MouseMove
#define GPicture_OnMouseMove					GControl_OnMouseMove
#define GPicture_OnNcMouseMove					GControl_OnNcMouseMove
#define GPicture_LButtonPress					GControl_LButtonPress
#define GPicture_OnLButtonPress					GControl_OnLButtonPress
#define GPicture_OnNcLButtonPress				GControl_OnNcLButtonPress
#define GPicture_LButtonRelease					GControl_LButtonRelease
#define GPicture_OnLButtonRelease				GControl_OnLButtonRelease
#define GPicture_OnNcLButtonRelease				GControl_OnNcLButtonRelease
#define GPicture_RButtonPress				GControl_RButtonPress
#define GPicture_OnRButtonPress				GControl_OnRButtonPress
#define GPicture_OnNcRButtonPress			GControl_OnNcRButtonPress
#define GPicture_RButtonRelease				GControl_RButtonRelease
#define GPicture_OnRButtonRelease			GControl_OnRButtonRelease
#define GPicture_OnNcRButtonRelease			GControl_OnNcRButtonRelease
#define GPicture_KeyPress						GControl_KeyPress
#define GPicture_KeyRelease						GControl_KeyRelease
#define GPicture_SetFocus						GControl_SetFocus
#define GPicture_KillFocus						GControl_KillFocus
#define GPicture_Timer							GControl_Timer
#define GPicture_User							GControl_User
#define GPicture_Char							GControl_Char
#define GPicture_Close							GControl_Close
#define GPicture_DeleteChild					GControl_DeleteChild
#define GPicture_ClientToScreen					GControl_ClientToScreen
#define GPicture_SetMemorySpace					GControl_SetMemorySpace
#define GPicture_GetMemorySpace					GControl_GetMemorySpace
#define GPicture_CallBackMessage				GControl_CallBackMessage
#define GPicture_SetDrawForceStatus				GControl_SetDrawForceStatus
#define GPicture_GetDrawForceStatus				GControl_GetDrawForceStatus
#define GPicture_SetRedrawStatus				GControl_SetRedrawStatus
#define GPicture_GetRedrawStatus				GControl_GetRedrawStatus
#define GPicture_ClearDrawStatus				GControl_ClearDrawStatus
#define GPicture_AddDirtyRect					GControl_AddDirtyRect
#define GPicture_SetPrevTimerObject				GControl_SetPrevTimerObject
#define GPicture_GetPrevTimerObject				GControl_GetPrevTimerObject
#define GPicture_SetNextTimerObject				GControl_SetNextTimerObject
#define GPicture_GetNextTimerObject				GControl_GetNextTimerObject
#define GPicture_SetPrevBlinkControl			GControl_SetPrevBlinkControl
#define GPicture_GetPrevBlinkControl			GControl_GetPrevBlinkControl
#define GPicture_SetNextBlinkControl			GControl_SetNextBlinkControl
#define GPicture_GetNextBlinkControl			GControl_GetNextBlinkControl
#define GPicture_SetBlinkStatus					GControl_SetBlinkStatus
#define GPicture_GetBlinkStatus					GControl_GetBlinkStatus
#define GPicture_SetBlinkEnableStatus			GControl_SetBlinkEnableStatus
#define GPicture_GetBlinkEnableStatus			GControl_GetBlinkEnableStatus
#define GPicture_StartCaptionBlink				GControl_StartCaptionBlink
#define GPicture_StopCaptionBlink				GControl_StopCaptionBlink
#define GPicture_SetBlinkType					GControl_SetBlinkType
#define GPicture_GetBlinkType					GControl_GetBlinkType
#define GPicture_SetPrevScrollControl			GControl_SetPrevScrollControl
#define GPicture_GetPrevScrollControl			GControl_GetPrevScrollControl
#define GPicture_SetNextScrollControl			GControl_SetNextScrollControl
#define GPicture_GetNextScrollControl			GControl_GetNextScrollControl
#define GPicture_StartCaptionScroll				GControl_StartCaptionScroll
#define GPicture_StopCaptionScroll				GControl_StopCaptionScroll
#define GPicture_PauseCaptionScroll				GControl_PauseCaptionScroll
#define GPicture_RestartCaptionScroll			GControl_RestartCaptionScroll
#define GPicture_SetCaptionScrollStatus			GControl_SetCaptionScrollStatus
#define GPicture_GetCaptionScrollStatus			GControl_GetCaptionScrollStatus
#define GPicture_SetCaptionScrollDelayTime		GControl_SetCaptionScrollDelayTime
#define GPicture_GetCaptionScrollDelayTime		GControl_GetCaptionScrollDelayTime
#define GPicture_SetCaptionScrollRefreshTime	GControl_SetCaptionScrollRefreshTime
#define GPicture_GetCaptionScrollRefreshTime	GControl_GetCaptionScrollRefreshTime
#define GPicture_SetCaptionScrollMovementValue	GControl_SetCaptionScrollMovementValue
#define GPicture_GetCaptionScrollMovementValue	GControl_GetCaptionScrollMovementValue
#define GPicture_SetCaptionScrollStartPosition	GControl_SetCaptionScrollStartPosition
#define GPicture_GetCaptionScrollStartPosition	GControl_GetCaptionScrollStartPosition
#define GPicture_SetCaptionScrollPosition		GControl_SetCaptionScrollPosition
#define GPicture_GetCaptionScrollPosition		GControl_GetCaptionScrollPosition
#define GPicture_UpdateScroll					GControl_UpdateScroll
#define GPicture_SetCaptionScrollEnable			GControl_SetCaptionScrollEnable
#define GPicture_GetCaptionScrollEnable			GControl_GetCaptionScrollEnable
#define GPicture_AddDirtyRectLayer				GControl_AddDirtyRectLayer			
#define GPicture_SetDrawForceStatusLayer		GControl_SetDrawForceStatusLayer
#define GPicture_GetDrawForceStatusLayer		GControl_GetDrawForceStatusLayer
#define GPicture_SetRedrawStatusLayer			GControl_SetRedrawStatusLayer
#define GPicture_GetRedrawStatusLayer			GControl_GetRedrawStatusLayer
#define GPicture_SetLayerID						GControl_SetLayerID
#define GPicture_GetLayerID						GControl_GetLayerID
#define GPicture_HoldImageData					GControl_HoldImageData
#define GPicture_GetImageData					GControl_GetImageData
#define GPicture_CleanImageData					GControl_CleanImageData
#define GPicture_Active							GControl_Active
#define GPicture_OnActive						GControl_OnActive
#define GPicture_SetActiveStatus				GControl_SetActiveStatus
#define GPicture_GetActiveStatus				GControl_GetActiveStatus

#define GPicture_OnCreate						GControl_OnCreate
#define GPicture_PreDelete						GControl_PreDelete
#define GPicture_PreKeyPress					GControl_PreKeyPress
#define GPicture_PreKeyRelease					GControl_PreKeyRelease
#define GPicture_OnUser							GControl_OnUser
#define GPicture_PrePress						GControl_PrePress
#define GPicture_PreRelease						GControl_PreRelease
#define GPicture_PrePaint						GControl_PrePaint
#define GPicture_OnTimer						GControl_OnTimer

#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GPicture_SetActiveCoordinate			GControl_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

/* GUIデータベース対応 >> */
#define	GPicture_OnUpdateDB						GControl_OnUpdateDB
/* GUIデータベース対応 << */

#define GPicture_IsMousePointInBounds			GControl_IsMousePointInBounds

#if		(_USE_OUTPUT_SELECT_ != 0)
#define	GPicture_SetOutputSelect				GControl_SetOutputSelect
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

#ifdef __cplusplus
};
#endif

#endif /* _GPICTURE_H_ */
