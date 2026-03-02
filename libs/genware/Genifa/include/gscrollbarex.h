#ifndef _GSCROLLBAREX_H_
#define _GSCROLLBAREX_H_
#include <genifa.h>
#include <gwin.h>
#include <gscrollbar.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GScrollBarEx GScrollBarEx;

typedef struct GScrollBarEx_VMT{
	/* GScrollBar	>> */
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
	/* GBaseWindow	<< */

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
	/* GScrollBar	<< */

	/* GScrollBarExのメソッド */
	void (*SetDirection)( void  *pSelf, unsigned char ucDirection );
	unsigned char (*GetDirection)( void *pSelf );
#ifndef __GDELETE_PROP_DESIGN__
	void (*SetDisplay)( void  *pSelf, unsigned char ucDisplay );
	unsigned char (*GetDisplay)( void *pSelf );
#endif/* __GDELETE_PROP_DESIGN__ */
	void (*SetPageSize)( void  *pSelf, unsigned long ulPageSize );
	unsigned long (*GetPageSize)( void *pSelf );
	void (*SetBackGroundColor)( void  *pSelf, GColor gcColor );
	GColor (*GetBackGroundColor)( void *pSelf );
	void (*SetScrollArrowColor)( void  *pSelf, GColor gcColor );
	GColor (*GetScrollArrowColor)( void *pSelf );
#ifndef __GDELETE_PROP_DESIGN__
	void (*SetPrevBtnOnImgID)( void  *pSelf, unsigned short usID );
	void (*SetPrevBtnOffImgID)( void  *pSelf, unsigned short usID );
	unsigned short (*GetPrevBtnOnImgID)( void *pSelf );
	unsigned short (*GetPrevBtnOffImgID)( void *pSelf );
	void (*SetNextBtnOnImgID)( void  *pSelf, unsigned short usID );
	void (*SetNextBtnOffImgID)( void  *pSelf, unsigned short usID );
	unsigned short (*GetNextBtnOnImgID)( void *pSelf );
	unsigned short (*GetNextBtnOffImgID)( void *pSelf );
#endif/* __GDELETE_PROP_DESIGN__ */
	void (*DragMoveScrollBar)( void  *pSelf, short sDrop );
}GScrollBarEx_VMT;

GDefClass( GScrollBarEx, GScrollBar )
	unsigned char ucDirection;
#ifndef __GDELETE_PROP_DESIGN__
	unsigned char ucDisplay;
	unsigned short usPrevBtnOnImgID;
	unsigned short usPrevBtnOffImgID;
	unsigned short usNextBtnOnImgID;
	unsigned short usNextBtnOffImgID;
#endif/* __GDELETE_PROP_DESIGN__ */
	GColor gcBackGroundColor;
	GColor gcScrollArrowColor;
	GColor gcOutLineColor;
	unsigned long ulPageSize;
GDefEnd

GScrollBarEx *GWNewGScrollBarEx( void );	/*  ILC 引数がない場合の宣言修正 */
const GScrollBarEx_VMT *GWGetGScrollBarExVMT( void );	/*  ILC 引数がない場合の宣言修正 */
short GWInitGScrollBarEx( GScrollBarEx* pSelf );

long GScrollBarEx_MessageProcedure( void*  pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GScrollBarEx_CallBackMessageProcedure( void*  pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
short GScrollBarEx_ImportProperty( void* pSelf, const GBaseWindowProperty *pImport );
void GScrollBarEx_ExportProperty( void* pSelf, GBaseWindowProperty *pExport );
void GScrollBarEx_SetScrollPosition( void* pSelf, long lPosition );
void GScrollBarEx_DrawArrowMark( void* pSelf, GWDC *pDC, unsigned char usMarkType, GRect *pRect );
void GScrollBarEx_GetScrollPartsRect( void* pSelf, GRect *pInside, GRect *pPrevButton, GRect *pNextButton, GRect *pBar );
unsigned char GScrollBarEx_GetPart( void* pSelf, GPoint *pPoint );
long GScrollBarEx_OnLButtonPress(	void* pSelf, unsigned long ulStatus, GPoint gptPoint );
void GScrollBarEx_OnLButtonRelease(	void* pSelf, unsigned long ulStatus, GPoint gptPoint );
void GScrollBarEx_SetDirection( void* pSelf, unsigned char ucDirection );
unsigned char GScrollBarEx_GetDirection( void* pSelf );
void GScrollBarEx_SetDisplay( void* pSelf, unsigned char ucDisplay );
unsigned char GScrollBarEx_GetDisplay( void* pSelf );
void GScrollBarEx_SetPageSize( void* pSelf, unsigned long ulPageSize );
unsigned long GScrollBarEx_GetPageSize( void* pSelf );
void GScrollBarEx_SetBackGroundColor( void* pSelf, GColor gcColor );
GColor GScrollBarEx_GetBackGroundColor( void* pSelf );
void GScrollBarEx_SetScrollArrowColor( void* pSelf, GColor gcColor );
GColor GScrollBarEx_GetScrollArrowColor( void* pSelf );
void GScrollBarEx_SetPrevBtnOnImgID( void* pSelf, unsigned short usID );
void GScrollBarEx_SetPrevBtnOffImgID( void* pSelf, unsigned short usID );
unsigned short GScrollBarEx_GetPrevBtnOnImgID( void* pSelf );
unsigned short GScrollBarEx_GetPrevBtnOffImgID( void* pSelf );
void GScrollBarEx_SetNextBtnOnImgID( void* pSelf, unsigned short usID );
void GScrollBarEx_SetNextBtnOffImgID( void* pSelf, unsigned short usID );
unsigned short GScrollBarEx_GetNextBtnOnImgID( void* pSelf );
unsigned short GScrollBarEx_GetNextBtnOffImgID( void* pSelf );
void GScrollBarEx_DragMoveScrollBar( void* pSelf, short sDrop );
long GScrollBarEx_CallBackMessage( void * pSelf, unsigned short usMessage, long lLParam, long lUParam );
void GScrollBarEx_DrawControl(  void * pSelf, GWDC *pDC );

/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GScrollBarEx_GetType						GScrollBar_GetType
#define GScrollBarEx_GetID							GScrollBar_GetID
#define GScrollBarEx_GetXPosition					GScrollBar_GetXPosition
#define GScrollBarEx_GetYPosition					GScrollBar_GetYPosition
#define GScrollBarEx_GetPosition					GScrollBar_GetPosition
#define GScrollBarEx_GetWidth						GScrollBar_GetWidth
#define GScrollBarEx_GetHeight						GScrollBar_GetHeight
#define GScrollBarEx_GetSize						GScrollBar_GetSize
#define GScrollBarEx_SetBounds						GScrollBar_SetBounds
#define GScrollBarEx_GetBounds						GScrollBar_GetBounds
#define GScrollBarEx_CalcClientRect					GScrollBar_CalcClientRect
#define GScrollBarEx_GetClientRect					GScrollBar_GetClientRect
#define GScrollBarEx_ClientToScreen					GScrollBar_ClientToScreen
#define GScrollBarEx_GetStyle						GScrollBar_GetStyle
#define GScrollBarEx_SetVisibleStatus				GScrollBar_SetVisibleStatus
#define GScrollBarEx_GetVisibleStatus				GScrollBar_GetVisibleStatus
#define GScrollBarEx_SetEnableStatus				GScrollBar_SetEnableStatus
#define GScrollBarEx_GetEnableStatus				GScrollBar_GetEnableStatus
#define GScrollBarEx_SetConsumableStatus			GScrollBar_SetConsumableStatus
#define GScrollBarEx_GetConsumableStatus			GScrollBar_GetConsumableStatus
#define GScrollBarEx_SetCaptionStatus				GScrollBar_SetCaptionStatus
#define GScrollBarEx_GetCaptionStatus				GScrollBar_GetCaptionStatus
#define GScrollBarEx_SetFocusStatus					GScrollBar_SetFocusStatus
#define GScrollBarEx_GetFocusStatus					GScrollBar_GetFocusStatus
#define GScrollBarEx_SetStyleStatus					GScrollBar_SetStyleStatus
#define GScrollBarEx_GetStyleStatus					GScrollBar_GetStyleStatus
#define GScrollBarEx_SetParent						GScrollBar_SetParent
#define GScrollBarEx_GetParent						GScrollBar_GetParent
#define GScrollBarEx_SetFocusInformation			GScrollBar_SetFocusInformation
#define GScrollBarEx_GetFocusInformation			GScrollBar_GetFocusInformation
#define GScrollBarEx_Create							GScrollBar_Create
#define GScrollBarEx_Delete							GScrollBar_Delete
#define GScrollBarEx_Paint							GScrollBar_Paint
#define GScrollBarEx_OnDraw							GControl_OnDraw
#define GScrollBarEx_OnNcDraw						GScrollBar_OnNcDraw
#define GScrollBarEx_AddRefreshRect					GScrollBar_AddRefreshRect
#define GScrollBarEx_MouseMove						GScrollBar_MouseMove
#define GScrollBarEx_OnMouseMove					GScrollBar_OnMouseMove
#define GScrollBarEx_OnNcMouseMove					GScrollBar_OnNcMouseMove
#define GScrollBarEx_LButtonPress					GScrollBar_LButtonPress
#define GScrollBarEx_OnNcLButtonPress				GScrollBar_OnNcLButtonPress
#define GScrollBarEx_LButtonRelease					GScrollBar_LButtonRelease
#define GScrollBarEx_OnNcLButtonRelease				GScrollBar_OnNcLButtonRelease
#define GScrollBarEx_RButtonPress				GScrollBar_RButtonPress
#define GScrollBarEx_OnRButtonPress				GScrollBar_OnRButtonPress
#define GScrollBarEx_OnNcRButtonPress			GScrollBar_OnNcRButtonPress
#define GScrollBarEx_RButtonRelease				GScrollBar_RButtonRelease
#define GScrollBarEx_OnRButtonRelease			GScrollBar_OnRButtonRelease
#define GScrollBarEx_OnNcRButtonRelease			GScrollBar_OnNcRButtonRelease
#define GScrollBarEx_KeyPress						GScrollBar_KeyPress
#define GScrollBarEx_KeyRelease						GScrollBar_KeyRelease
#define GScrollBarEx_SetFocus						GScrollBar_SetFocus
#define GScrollBarEx_KillFocus						GScrollBar_KillFocus
#define GScrollBarEx_Timer							GScrollBar_Timer
#define GScrollBarEx_User							GScrollBar_User
#define GScrollBarEx_Char							GScrollBar_Char
#define GScrollBarEx_Close							GScrollBar_Close
#define GScrollBarEx_DeleteChild					GScrollBar_DeleteChild
#define GScrollBarEx_SetMemorySpace					GScrollBar_SetMemorySpace
#define GScrollBarEx_GetMemorySpace					GScrollBar_GetMemorySpace
#define GScrollBarEx_ClientToScreen					GScrollBar_ClientToScreen
#define GScrollBarEx_SetDrawForceStatus				GScrollBar_SetDrawForceStatus
#define GScrollBarEx_GetDrawForceStatus				GScrollBar_GetDrawForceStatus
#define GScrollBarEx_SetRedrawStatus				GScrollBar_SetRedrawStatus
#define GScrollBarEx_GetRedrawStatus				GScrollBar_GetRedrawStatus
#define GScrollBarEx_ClearDrawStatus				GScrollBar_ClearDrawStatus
#define GScrollBarEx_AddDirtyRect					GScrollBar_AddDirtyRect
#define GScrollBarEx_SetPrevTimerObject				GScrollBar_SetPrevTimerObject
#define GScrollBarEx_GetPrevTimerObject				GScrollBar_GetPrevTimerObject
#define GScrollBarEx_SetNextTimerObject				GScrollBar_SetNextTimerObject
#define GScrollBarEx_GetNextTimerObject				GScrollBar_GetNextTimerObject
#define GScrollBarEx_SetPrevBlinkControl			GScrollBar_SetPrevBlinkControl
#define GScrollBarEx_GetPrevBlinkControl			GScrollBar_GetPrevBlinkControl
#define GScrollBarEx_SetNextBlinkControl			GScrollBar_SetNextBlinkControl
#define GScrollBarEx_GetNextBlinkControl			GScrollBar_GetNextBlinkControl
#define GScrollBarEx_SetBlinkStatus					GScrollBar_SetBlinkStatus
#define GScrollBarEx_GetBlinkStatus					GScrollBar_GetBlinkStatus
#define GScrollBarEx_SetBlinkEnableStatus			GScrollBar_SetBlinkEnableStatus
#define GScrollBarEx_GetBlinkEnableStatus			GScrollBar_GetBlinkEnableStatus
#define GScrollBarEx_StartCaptionBlink				GScrollBar_StartCaptionBlink
#define GScrollBarEx_StopCaptionBlink				GScrollBar_StopCaptionBlink
#define GScrollBarEx_SetBlinkType					GScrollBar_SetBlinkType
#define GScrollBarEx_GetBlinkType					GScrollBar_GetBlinkType
#define GScrollBarEx_SetPrevScrollControl			GScrollBar_SetPrevScrollControl
#define GScrollBarEx_GetPrevScrollControl			GScrollBar_GetPrevScrollControl
#define GScrollBarEx_SetNextScrollControl			GScrollBar_SetNextScrollControl
#define GScrollBarEx_GetNextScrollControl			GScrollBar_GetNextScrollControl
#define GScrollBarEx_StartCaptionScroll				GScrollBar_StartCaptionScroll
#define GScrollBarEx_StopCaptionScroll				GScrollBar_StopCaptionScroll
#define GScrollBarEx_PauseCaptionScroll				GScrollBar_PauseCaptionScroll
#define GScrollBarEx_RestartCaptionScroll			GScrollBar_RestartCaptionScroll
#define GScrollBarEx_SetCaptionScrollStatus			GScrollBar_SetCaptionScrollStatus
#define GScrollBarEx_GetCaptionScrollStatus			GScrollBar_GetCaptionScrollStatus
#define GScrollBarEx_IsCaptionOutOfBounds			GScrollBar_IsCaptionOutOfBounds
#define GScrollBarEx_SetCaptionScrollDelayTime		GScrollBar_SetCaptionScrollDelayTime
#define GScrollBarEx_GetCaptionScrollDelayTime		GScrollBar_GetCaptionScrollDelayTime
#define GScrollBarEx_SetCaptionScrollRefreshTime	GScrollBar_SetCaptionScrollRefreshTime
#define GScrollBarEx_GetCaptionScrollRefreshTime	GScrollBar_GetCaptionScrollRefreshTime
#define GScrollBarEx_SetCaptionScrollMovementValue	GScrollBar_SetCaptionScrollMovementValue
#define GScrollBarEx_GetCaptionScrollMovementValue	GScrollBar_GetCaptionScrollMovementValue
#define GScrollBarEx_SetCaptionScrollStartPosition	GScrollBar_SetCaptionScrollStartPosition
#define GScrollBarEx_GetCaptionScrollStartPosition	GScrollBar_GetCaptionScrollStartPosition
#define GScrollBarEx_SetCaptionScrollPosition		GScrollBar_SetCaptionScrollPosition
#define GScrollBarEx_GetCaptionScrollPosition		GScrollBar_GetCaptionScrollPosition
#define GScrollBarEx_UpdateScroll					GScrollBar_UpdateScroll
#define GScrollBarEx_IsCaptionScrollFinish			GScrollBar_IsCaptionScrollFinish
#define GScrollBarEx_SetCaptionScrollEnable			GScrollBar_SetCaptionScrollEnable
#define GScrollBarEx_GetCaptionScrollEnable			GScrollBar_GetCaptionScrollEnable
#define GScrollBarEx_GetScrollPosition				GScrollBar_GetScrollPosition
#define GScrollBarEx_SetRange						GScrollBar_SetRange
#define GScrollBarEx_GetRange						GScrollBar_GetRange
#define GScrollBarEx_SetBorderID					GScrollBar_SetBorderID
#define GScrollBarEx_GetBorderID					GScrollBar_GetBorderID
#define GScrollBarEx_SetScrollButtonColor			GScrollBar_SetScrollButtonColor
#define GScrollBarEx_GetScrollButtonColor			GScrollBar_GetScrollButtonColor
#define GScrollBarEx_SetScrollBarColor				GScrollBar_SetScrollBarColor
#define GScrollBarEx_GetScrollBarColor				GScrollBar_GetScrollBarColor
#define GScrollBarEx_AddDirtyRectLayer				GControl_AddDirtyRectLayer			
#define GScrollBarEx_SetDrawForceStatusLayer		GControl_SetDrawForceStatusLayer
#define GScrollBarEx_GetDrawForceStatusLayer		GControl_GetDrawForceStatusLayer
#define GScrollBarEx_SetRedrawStatusLayer			GControl_SetRedrawStatusLayer
#define GScrollBarEx_GetRedrawStatusLayer			GControl_GetRedrawStatusLayer
#define GScrollBarEx_SetLayerID						GControl_SetLayerID
#define GScrollBarEx_GetLayerID						GControl_GetLayerID
#define GScrollBarEx_HoldImageData					GControl_HoldImageData
#define GScrollBarEx_GetImageData					GControl_GetImageData
#define GScrollBarEx_CleanImageData					GControl_CleanImageData
#define GScrollBarEx_Active							GScrollBar_Active
#define GScrollBarEx_OnActive						GScrollBar_OnActive
#define GScrollBarEx_SetActiveStatus				GScrollBar_SetActiveStatus
#define GScrollBarEx_GetActiveStatus				GScrollBar_GetActiveStatus

#define GScrollBarEx_OnCreate						GControl_OnCreate
#define GScrollBarEx_PreDelete						GControl_PreDelete
#define GScrollBarEx_PreKeyPress					GControl_PreKeyPress
#define GScrollBarEx_PreKeyRelease					GControl_PreKeyRelease
#define GScrollBarEx_OnUser							GControl_OnUser
#define GScrollBarEx_PrePress						GControl_PrePress
#define GScrollBarEx_PreRelease						GControl_PreRelease
#define GScrollBarEx_PrePaint						GControl_PrePaint
#define GScrollBarEx_OnTimer						GControl_OnTimer

#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GScrollBarEx_SetActiveCoordinate		GControl_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

/* GUIデータベース対応 >> */
#define	GScrollBarEx_OnUpdateDB					GControl_OnUpdateDB
/* GUIデータベース対応 << */

#define GScrollBarEx_IsMousePointInBounds		GControl_IsMousePointInBounds

#if		(_USE_OUTPUT_SELECT_ != 0)
#define	GScrollBarEx_SetOutputSelect				GControl_SetOutputSelect
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

#ifdef __cplusplus
};
#endif

#endif /* _GSCROLLBAREX_H_ */
