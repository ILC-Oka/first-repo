#ifndef _GCHECKBOX_H_
#define _GCHECKBOX_H_
#include <genifa.h>
#include <gwin.h>
#include <gcontrol.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GCheckBox GCheckBox;

typedef struct GCheckBox_VMT{
	/* GControl	>> */
	/* GBaseWindow	>> */
	long (*MessageProcedure)( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
	long (*CallBackMessageProcedure)( void* pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
	/* GBaseWindowのメソッド */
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

	/* GCheckBoxのメソッド */
	void (*SetBorderID)( void *pSelf, unsigned short usID );
	unsigned short (*GetBorderID)( void *pSelf );
#ifndef __GDELETE_PROP_CAPTION__
	void (*SetFontID)( void *pSelf, unsigned short usID );
	unsigned short (*GetFontID)( void *pSelf );
	void (*SetStringID)( void *pSelf, unsigned short usID );
	unsigned short (*GetStringID)( void *pSelf );
	void (*SetCaption)( void *pSelf, GCaption *pCaption  );
	GCaption *(*GetCaption)( void *pSelf );
#endif/* __GDELETE_PROP_CAPTION__ */
#ifndef __GDELETE_PROP_FOCUS__
	void (*SetFocusColor)( void *pSelf, GColor gcColor );
	GColor (*GetFocusColor)( void *pSelf );
#endif/* __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_ENABLE__
	void (*SetDisableBoxColor)( void *pSelf, GColor gcColor );
	GColor (*GetDisableCaptionColor)( void *pSelf );
	void (*SetDisableCaptionColor)( void *pSelf, GColor gcColor );
	GColor (*GetDisableBoxColor)( void *pSelf );
#endif/* __GDELETE_PROP_ENABLE__ */
	void (*SetBoxColor)( void *pSelf, GColor gcColor );
	GColor (*GetBoxColor)( void *pSelf );
	void (*SetBoxSize)( void *pSelf, unsigned short usBoxSize );
	unsigned short (*GetBoxSize)( void *pSelf );
#ifndef __GDELETE_PROP_FOCUS__
	void (*SetFocusEffect)( void *pSelf, unsigned char ucFocusEffect );
	unsigned char (*GetFocusEffect)( void *pSelf );
#endif/* __GDELETE_PROP_FOCUS__ */
	void (*SetStatus)( void *pSelf, unsigned char ucStatus );
	unsigned char (*GetStatus)( void *pSelf );
	void (*GetBoxRect)( void *pSelf, GWDC *pDC, GRect *pCheckBoxRect, GRect *pCaptionRect );
	void (*DrawCheck)( void *pSelf, GWDC *pDC, GRect *grCheckRect );
}GCheckBox_VMT;

GDefClass( GCheckBox, GControl )
#ifndef __GDELETE_PROP_CAPTION__
	GCaption gcCaption;						/* キャプション				*/
	unsigned short usStringID;				/* 文字列					*/
	unsigned short usFontID;				/* フォント					*/
#endif/* __GDELETE_PROP_CAPTION__ */
#ifndef __GDELETE_PROP_ENABLE__
	GColor gcDisableBoxColor;				/* 塗潰し色					*/
	GColor gcDisableCaptionColor;			/* 塗潰し色					*/
#endif/* __GDELETE_PROP_ENABLE__ */
	unsigned short usBoxSize;				/* チェックボックスの大きさ	*/
	unsigned short usBorderID;				/* 立体枠					*/
	GColor gcBoxColor;						/* 塗潰し色					*/
#ifndef __GDELETE_PROP_FOCUS__
	GColor gcFocusColor;					/* 塗潰し色					*/
	unsigned char ucFocusEffect;			/* フォーカス効果			*/
#endif/* __GDELETE_PROP_FOCUS__ */
	unsigned char ucStatus;				
GDefEnd

GCheckBox *GWNewGCheckBox( void );	/*  ILC 引数がない場合の宣言修正; */
const GCheckBox_VMT *GWGetGCheckBoxVMT( void );	/*  ILC 引数がない場合の宣言修正; */
short GWInitGCheckBox( GCheckBox* pSelf );
long GCheckBox_MessageProcedure( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GCheckBox_CallBackMessageProcedure( void* pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
short GCheckBox_ImportProperty( void*pSelf, const GBaseWindowProperty *pImport );
void GCheckBox_ExportProperty( void*pSelf, GBaseWindowProperty *pExport );
long GCheckBox_OnLButtonPress(  void* pSelf, unsigned long ulStatus, GPoint gptPoint );
void GCheckBox_OnLButtonRelease(  void* pSelf, unsigned long ulStatus, GPoint gptPoint );

void GCheckBox_SetBorderID( void* pSelf, unsigned short usID );
unsigned short GCheckBox_GetBorderID( void* pSelf );
void GCheckBox_SetFontID(  void* pSelf,unsigned short usID );
unsigned short GCheckBox_GetFontID( void* pSelf );
void GCheckBox_SetStringID(  void* pSelf,unsigned short usID );
unsigned short GCheckBox_GetStringID( void* pSelf );
void GCheckBox_SetCaption(  void* pSelf,GCaption *pCaption  );
GCaption *GCheckBox_GetCaption( void* pSelf );
void GCheckBox_SetFocusColor( void* pSelf, GColor gcColor );
GColor GCheckBox_GetFocusColor( void* pSelf );
void GCheckBox_SetDisableBoxColor( void* pSelf, GColor gcColor );
GColor GCheckBox_GetDisableBoxColor( void* pSelf );
void GCheckBox_SetDisableCaptionColor( void* pSelf, GColor gcColor );
GColor GCheckBox_GetDisableCaptionColor( void* pSelf );
void GCheckBox_SetBoxColor( void* pSelf, GColor gcColor );
GColor GCheckBox_GetBoxColor( void* pSelf );
void GCheckBox_SetBoxSize( void* pSelf, unsigned short usBoxSize );
unsigned short GCheckBox_GetBoxSize( void* pSelf );
void GCheckBox_SetFocusEffect( void* pSelf, unsigned char ucFocusEffect );
unsigned char GCheckBox_GetFocusEffect( void* pSelf );
void GCheckBox_SetStatus( void* pSelf, unsigned char ucStatus );
unsigned char GCheckBox_GetStatus( void* pSelf );
void GCheckBox_GetBoxRect( void* pSelf, GWDC *pDC, GRect *pCheckBoxRect, GRect *pCaptionRect );
void GCheckBox_DrawCheck( void* pSelf, GWDC *pDC, GRect *grCheckRect );
short GCheckBox_IsCaptionOutOfBounds( void *pSelf );
short GCheckBox_IsCaptionScrollFinish( void *pSelf );
void GCheckBox_SetFocusStatus( void *pSelf, short fStatus );
void GCheckBox_DrawControl(  void * pSelf, GWDC *pDC );


/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GCheckBox_GetType						GControl_GetType
#define GCheckBox_GetID							GControl_GetID
#define GCheckBox_GetXPosition					GControl_GetXPosition
#define GCheckBox_GetYPosition					GControl_GetYPosition
#define GCheckBox_GetPosition					GControl_GetPosition
#define GCheckBox_GetWidth						GControl_GetWidth
#define GCheckBox_GetHeight						GControl_GetHeight
#define GCheckBox_GetSize						GControl_GetSize
#define GCheckBox_SetBounds						GControl_SetBounds
#define GCheckBox_GetBounds						GControl_GetBounds
#define GCheckBox_CalcClientRect				GControl_CalcClientRect
#define GCheckBox_GetClientRect					GControl_GetClientRect
#define GCheckBox_ClientToScreen				GControl_ClientToScreen
#define GCheckBox_GetStyle						GControl_GetStyle
#define GCheckBox_SetVisibleStatus				GControl_SetVisibleStatus
#define GCheckBox_GetVisibleStatus				GControl_GetVisibleStatus
#define GCheckBox_SetEnableStatus				GControl_SetEnableStatus
#define GCheckBox_GetEnableStatus				GControl_GetEnableStatus
#define GCheckBox_SetConsumableStatus			GControl_SetConsumableStatus
#define GCheckBox_GetConsumableStatus			GControl_GetConsumableStatus
#define GCheckBox_SetCaptionStatus				GControl_SetCaptionStatus
#define GCheckBox_GetCaptionStatus				GControl_GetCaptionStatus
/* #define GCheckBox_SetFocusStatus				GControl_SetFocusStatus */
#define GCheckBox_GetFocusStatus				GControl_GetFocusStatus
#define GCheckBox_SetStyleStatus				GControl_SetStyleStatus
#define GCheckBox_GetStyleStatus				GControl_GetStyleStatus
#define GCheckBox_SetParent						GControl_SetParent
#define GCheckBox_GetParent						GControl_GetParent
#define GCheckBox_SetFocusInformation			GControl_SetFocusInformation
#define GCheckBox_GetFocusInformation			GControl_GetFocusInformation
#define GCheckBox_Create						GControl_Create
#define GCheckBox_Delete						GControl_Delete
#define GCheckBox_Paint							GControl_Paint
#define GCheckBox_OnDraw						GControl_OnDraw
#define GCheckBox_OnNcDraw						GControl_OnNcDraw
#define GCheckBox_AddRefreshRect				GControl_AddRefreshRect
#define GCheckBox_MouseMove						GControl_MouseMove
#define GCheckBox_OnMouseMove					GControl_OnMouseMove
#define GCheckBox_OnNcMouseMove					GControl_OnNcMouseMove
#define GCheckBox_LButtonPress					GControl_LButtonPress
#define GCheckBox_OnNcLButtonPress				GControl_OnNcLButtonPress
#define GCheckBox_LButtonRelease				GControl_LButtonRelease
#define GCheckBox_OnNcLButtonRelease			GControl_OnNcLButtonRelease
#define GCheckBox_RButtonPress					GControl_RButtonPress
#define GCheckBox_OnRButtonPress				GControl_OnRButtonPress
#define GCheckBox_OnNcRButtonPress				GControl_OnNcRButtonPress
#define GCheckBox_RButtonRelease				GControl_RButtonRelease
#define GCheckBox_OnRButtonRelease				GControl_OnRButtonRelease
#define GCheckBox_OnNcRButtonRelease			GControl_OnNcRButtonRelease
#define GCheckBox_KeyPress						GControl_KeyPress
#define GCheckBox_KeyRelease					GControl_KeyRelease
#define GCheckBox_SetFocus						GControl_SetFocus
#define GCheckBox_KillFocus						GControl_KillFocus
#define GCheckBox_Timer							GControl_Timer
#define GCheckBox_User							GControl_User
#define GCheckBox_Char							GControl_Char
#define GCheckBox_Close							GControl_Close
#define GCheckBox_DeleteChild					GControl_DeleteChild
#define GCheckBox_ClientToScreen				GControl_ClientToScreen
#define GCheckBox_SetMemorySpace				GControl_SetMemorySpace
#define GCheckBox_GetMemorySpace				GControl_GetMemorySpace
#define GCheckBox_CallBackMessage				GControl_CallBackMessage
#define GCheckBox_SetDrawForceStatus			GControl_SetDrawForceStatus
#define GCheckBox_GetDrawForceStatus			GControl_GetDrawForceStatus
#define GCheckBox_SetRedrawStatus				GControl_SetRedrawStatus
#define GCheckBox_GetRedrawStatus				GControl_GetRedrawStatus
#define GCheckBox_ClearDrawStatus				GControl_ClearDrawStatus
#define GCheckBox_AddDirtyRect					GControl_AddDirtyRect
#define GCheckBox_SetPrevTimerObject			GControl_SetPrevTimerObject
#define GCheckBox_GetPrevTimerObject			GControl_GetPrevTimerObject
#define GCheckBox_SetNextTimerObject			GControl_SetNextTimerObject
#define GCheckBox_GetNextTimerObject			GControl_GetNextTimerObject
#define GCheckBox_SetPrevBlinkControl			GControl_SetPrevBlinkControl
#define GCheckBox_GetPrevBlinkControl			GControl_GetPrevBlinkControl
#define GCheckBox_SetNextBlinkControl			GControl_SetNextBlinkControl
#define GCheckBox_GetNextBlinkControl			GControl_GetNextBlinkControl
#define GCheckBox_SetBlinkStatus				GControl_SetBlinkStatus
#define GCheckBox_GetBlinkStatus				GControl_GetBlinkStatus
#define GCheckBox_SetBlinkEnableStatus			GControl_SetBlinkEnableStatus
#define GCheckBox_GetBlinkEnableStatus			GControl_GetBlinkEnableStatus
#define GCheckBox_StartCaptionBlink				GControl_StartCaptionBlink
#define GCheckBox_StopCaptionBlink				GControl_StopCaptionBlink
#define GCheckBox_SetBlinkType					GControl_SetBlinkType
#define GCheckBox_GetBlinkType					GControl_GetBlinkType
#define GCheckBox_SetPrevScrollControl			GControl_SetPrevScrollControl
#define GCheckBox_GetPrevScrollControl			GControl_GetPrevScrollControl
#define GCheckBox_SetNextScrollControl			GControl_SetNextScrollControl
#define GCheckBox_GetNextScrollControl			GControl_GetNextScrollControl
#define GCheckBox_StartCaptionScroll			GControl_StartCaptionScroll
#define GCheckBox_StopCaptionScroll				GControl_StopCaptionScroll
#define GCheckBox_PauseCaptionScroll			GControl_PauseCaptionScroll
#define GCheckBox_RestartCaptionScroll			GControl_RestartCaptionScroll
#define GCheckBox_SetCaptionScrollStatus		GControl_SetCaptionScrollStatus
#define GCheckBox_GetCaptionScrollStatus		GControl_GetCaptionScrollStatus
/* #define GCheckBox_IsCaptionOutOfBounds		GControl_IsCaptionOutOfBounds */
#define GCheckBox_SetCaptionScrollDelayTime		GControl_SetCaptionScrollDelayTime
#define GCheckBox_GetCaptionScrollDelayTime		GControl_GetCaptionScrollDelayTime
#define GCheckBox_SetCaptionScrollRefreshTime	GControl_SetCaptionScrollRefreshTime
#define GCheckBox_GetCaptionScrollRefreshTime	GControl_GetCaptionScrollRefreshTime
#define GCheckBox_SetCaptionScrollMovementValue	GControl_SetCaptionScrollMovementValue
#define GCheckBox_GetCaptionScrollMovementValue	GControl_GetCaptionScrollMovementValue
#define GCheckBox_SetCaptionScrollStartPosition	GControl_SetCaptionScrollStartPosition
#define GCheckBox_GetCaptionScrollStartPosition	GControl_GetCaptionScrollStartPosition
#define GCheckBox_SetCaptionScrollPosition		GControl_SetCaptionScrollPosition
#define GCheckBox_GetCaptionScrollPosition		GControl_GetCaptionScrollPosition
#define GCheckBox_UpdateScroll					GControl_UpdateScroll
/* #define GCheckBox_IsCaptionScrollFinish		GControl_IsCaptionScrollFinish */
#define GCheckBox_SetCaptionScrollEnable		GControl_SetCaptionScrollEnable
#define GCheckBox_GetCaptionScrollEnable		GControl_GetCaptionScrollEnable
#define GCheckBox_AddDirtyRectLayer				GControl_AddDirtyRectLayer			
#define GCheckBox_SetDrawForceStatusLayer		GControl_SetDrawForceStatusLayer
#define GCheckBox_GetDrawForceStatusLayer		GControl_GetDrawForceStatusLayer
#define GCheckBox_SetRedrawStatusLayer			GControl_SetRedrawStatusLayer
#define GCheckBox_GetRedrawStatusLayer			GControl_GetRedrawStatusLayer
#define GCheckBox_SetLayerID					GControl_SetLayerID
#define GCheckBox_GetLayerID					GControl_GetLayerID
#define GCheckBox_HoldImageData					GControl_HoldImageData
#define GCheckBox_GetImageData					GControl_GetImageData
#define GCheckBox_CleanImageData				GControl_CleanImageData
#define GCheckBox_Active						GControl_Active
#define GCheckBox_OnActive						GControl_OnActive
#define GCheckBox_SetActiveStatus				GControl_SetActiveStatus
#define GCheckBox_GetActiveStatus				GControl_GetActiveStatus

#define GCheckBox_OnCreate						GControl_OnCreate
#define GCheckBox_PreDelete						GControl_PreDelete
#define GCheckBox_PreKeyPress					GControl_PreKeyPress
#define GCheckBox_PreKeyRelease					GControl_PreKeyRelease
#define GCheckBox_OnUser						GControl_OnUser
#define GCheckBox_PrePress						GControl_PrePress
#define GCheckBox_PreRelease					GControl_PreRelease
#define GCheckBox_PrePaint						GControl_PrePaint
#define GCheckBox_OnTimer						GControl_OnTimer

#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GCheckBox_SetActiveCoordinate			GControl_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
/* GUIデータベース対応 >> */
#define	GCheckBox_OnUpdateDB					GControl_OnUpdateDB
/* GUIデータベース対応 << */

#define GCheckBox_IsMousePointInBounds				GControl_IsMousePointInBounds

#if		(_USE_OUTPUT_SELECT_ != 0)
#define	GCheckBox_SetOutputSelect				GControl_SetOutputSelect
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

#ifdef __cplusplus
};
#endif

#endif /* _GCHECKBOX_H_ */
