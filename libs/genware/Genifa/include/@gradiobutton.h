#ifndef _GRADIOBUTTON_H_
#define _GRADIOBUTTON_H_
#include <genifa.h>
#include <gwin.h>
#include <gcontrol.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GRadioButton GRadioButton;

typedef struct GRadioButton_VMT{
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

	/* GRadioButtonのメソッド */
	void (*SetBorderID)( void* pSelf, unsigned short usID );
	unsigned short (*GetBorderID)( void* pSelf );
#ifndef __GDELETE_PROP_CAPTION__
	void (*SetFontID)( void* pSelf, unsigned short usID );
	unsigned short (*GetFontID)( void* pSelf );
	void (*SetStringID)( void* pSelf, unsigned short usID );
	unsigned short (*GetStringID)( void* pSelf );
	void (*SetCaption)( void* pSelf, GCaption *pCaption  );
	GCaption *(*GetCaption)( void* pSelf );
#endif/* __GDELETE_PROP_CAPTION__ */
#ifndef __GDELETE_PROP_FOCUS__
	void (*SetFocusColor)( void* pSelf, GColor gcColor );
	GColor (*GetFocusColor)( void* pSelf );
#endif/* __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_ENABLE__
	void (*SetDisableBoxColor)( void* pSelf, GColor gcColor );
	GColor (*GetDisableBoxColor)( void* pSelf );
	void (*SetDisableCaptionColor)( void* pSelf, GColor gcColor );
	GColor (*GetDisableCaptionColor)( void* pSelf );
#endif/* __GDELETE_PROP_ENABLE__ */
	void (*SetBoxColor)( void* pSelf, GColor gcColor );
	GColor (*GetBoxColor)( void* pSelf );
	void (*SetBoxSize)( void* pSelf, unsigned short usBoxSize );
	unsigned short (*GetBoxSize)( void* pSelf );
#ifndef __GDELETE_PROP_FOCUS__
	void (*SetFocusEffect)( void* pSelf, unsigned char ucFocusEffect );
	unsigned char (*GetFocusEffect)( void* pSelf );
#endif/* __GDELETE_PROP_FOCUS__ */
	void (*SetRadioGroup)( void* pSelf, unsigned short usRadioGroup );
	unsigned short (*GetRadioGroup)( void* pSelf );
	void (*SetStatus)( void* pSelf, unsigned char ucStatus );
	unsigned char (*GetStatus)( void* pSelf );
	void (*GetBoxRect)( void* pSelf, GWDC *pDC, GRect *pCheckBoxRect, GRect *pCaptionRect );
	void (*DrawPoint)( void* pSelf, GWDC *pDC, GRect *grCheckRect );
}GRadioButton_VMT;

GDefClass( GRadioButton, GControl )
#ifndef __GDELETE_PROP_CAPTION__
	GCaption gcCaption;						/* キャプション				*/
	unsigned short usStringID;				/* 文字列					*/
	unsigned short usFontID;				/* フォント					*/
#endif/* __GDELETE_PROP_CAPTION__ */
#ifndef __GDELETE_PROP_ENABLE__
	GColor gcDisableBoxColor;					/* 塗潰し色					*/
	GColor gcDisableCaptionColor;					/* 塗潰し色					*/
#endif/* __GDELETE_PROP_ENABLE__ */
	unsigned short usRadioGroup;			/* ラジオグループ番号		*/	
	unsigned short usBoxSize;				/* チェックボックスの大きさ	*/
	unsigned short usBorderID;				/* 立体枠					*/
	unsigned char ucStatus;				
#ifndef __GDELETE_PROP_FOCUS__
	unsigned char ucFocusEffect;			/* フォーカス効果			*/
	GColor gcFocusColor;					/* 塗潰し色					*/
#endif/* __GDELETE_PROP_FOCUS__ */
	GColor gcBoxColor;						/* 塗潰し色					*/
GDefEnd

GRadioButton *GWNewGRadioButton( void );	/*  ILC 引数がない場合の宣言修正; */
const GRadioButton_VMT *GWGetGRadioButtonVMT( void );	/*  ILC 引数がない場合の宣言修正; */
short GWInitGRadioButton( GRadioButton* pSelf );
long GRadioButton_MessageProcedure( void*  pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GRadioButton_CallBackMessageProcedure( void*  pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
short GRadioButton_ImportProperty( void* pSelf, const GBaseWindowProperty *pImport );
void GRadioButton_ExportProperty( void* pSelf, GBaseWindowProperty *pExport );
long GRadioButton_OnLButtonPress(  void* pSelf, unsigned long ulStatus, GPoint gptPoint );
void GRadioButton_OnLButtonRelease(  void* pSelf, unsigned long ulStatus, GPoint gptPoint );

void GRadioButton_SetBorderID( void* pSelf, unsigned short usID );
unsigned short GRadioButton_GetBorderID( void* pSelf );
void GRadioButton_SetFontID(  void* pSelf,unsigned short usID );
unsigned short GRadioButton_GetFontID( void* pSelf );
void GRadioButton_SetStringID(  void* pSelf,unsigned short usID );
unsigned short GRadioButton_GetStringID( void* pSelf );
void GRadioButton_SetCaption(  void* pSelf,GCaption *pCaption  );
GCaption *GRadioButton_GetCaption( void* pSelf );
void GRadioButton_SetFocusColor( void* pSelf, GColor gcColor );
GColor GRadioButton_GetFocusColor( void* pSelf );
void GRadioButton_SetDisableBoxColor( void* pSelf, GColor gcColor );
GColor GRadioButton_GetDisableBoxColor( void* pSelf );
void GRadioButton_SetDisableCaptionColor( void* pSelf, GColor gcColor );
GColor GRadioButton_GetDisableCaptionColor( void* pSelf );
void GRadioButton_SetBoxColor( void* pSelf, GColor gcColor );
GColor GRadioButton_GetBoxColor( void* pSelf );
void GRadioButton_SetBoxSize( void* pSelf, unsigned short usBoxSize );
unsigned short GRadioButton_GetBoxSize( void* pSelf );
void GRadioButton_SetFocusEffect( void* pSelf, unsigned char ucFocusEffect );
unsigned char GRadioButton_GetFocusEffect( void* pSelf );
void GRadioButton_SetRadioGroup( void* pSelf, unsigned short usRadioGroup );
unsigned short GRadioButton_GetRadioGroup( void* pSelf );
void GRadioButton_SetStatus( void* pSelf, unsigned char ucStatus );
unsigned char GRadioButton_GetStatus( void* pSelf );
void GRadioButton_GetBoxRect( void* pSelf, GWDC *pDC, GRect *pCheckBoxRect, GRect *pCaptionRect );
void GRadioButton_DrawPoint( void* pSelf, GWDC *pDC, GRect *grCheckRect );
short GRadioButton_IsCaptionOutOfBounds( void *pSelf );
short GRadioButton_IsCaptionScrollFinish( void *pSelf );
void GRadioButton_SetFocusStatus( void *pSelf, short fStatus );
void GRadioButton_DrawControl(  void * pSelf, GWDC *pDC );


/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GRadioButton_GetType						GControl_GetType
#define GRadioButton_GetID							GControl_GetID
#define GRadioButton_GetXPosition					GControl_GetXPosition
#define GRadioButton_GetYPosition					GControl_GetYPosition
#define GRadioButton_GetPosition					GControl_GetPosition
#define GRadioButton_GetWidth						GControl_GetWidth
#define GRadioButton_GetHeight						GControl_GetHeight
#define GRadioButton_GetSize						GControl_GetSize
#define GRadioButton_SetBounds						GControl_SetBounds
#define GRadioButton_GetBounds						GControl_GetBounds
#define GRadioButton_CalcClientRect					GControl_CalcClientRect
#define GRadioButton_GetClientRect					GControl_GetClientRect
#define GRadioButton_ClientToScreen					GControl_ClientToScreen
#define GRadioButton_GetStyle						GControl_GetStyle
#define GRadioButton_SetVisibleStatus				GControl_SetVisibleStatus
#define GRadioButton_GetVisibleStatus				GControl_GetVisibleStatus
#define GRadioButton_SetEnableStatus				GControl_SetEnableStatus
#define GRadioButton_GetEnableStatus				GControl_GetEnableStatus
#define GRadioButton_SetConsumableStatus			GControl_SetConsumableStatus
#define GRadioButton_GetConsumableStatus			GControl_GetConsumableStatus
#define GRadioButton_SetCaptionStatus				GControl_SetCaptionStatus
#define GRadioButton_GetCaptionStatus				GControl_GetCaptionStatus
#define GRadioButton_GetFocusStatus					GControl_GetFocusStatus
#define GRadioButton_SetStyleStatus					GControl_SetStyleStatus
#define GRadioButton_GetStyleStatus					GControl_GetStyleStatus
#define GRadioButton_SetParent						GControl_SetParent
#define GRadioButton_GetParent						GControl_GetParent
#define GRadioButton_SetFocusInformation			GControl_SetFocusInformation
#define GRadioButton_GetFocusInformation			GControl_GetFocusInformation
#define GRadioButton_Create							GControl_Create
#define GRadioButton_Delete							GControl_Delete
#define GRadioButton_Paint							GControl_Paint
#define GRadioButton_OnDraw							GControl_OnDraw
#define GRadioButton_OnNcDraw						GControl_OnNcDraw
#define GRadioButton_AddRefreshRect					GControl_AddRefreshRect
#define GRadioButton_MouseMove						GControl_MouseMove
#define GRadioButton_OnMouseMove					GControl_OnMouseMove
#define GRadioButton_OnNcMouseMove					GControl_OnNcMouseMove
#define GRadioButton_LButtonPress					GControl_LButtonPress
#define GRadioButton_OnNcLButtonPress				GControl_OnNcLButtonPress
#define GRadioButton_LButtonRelease					GControl_LButtonRelease
#define GRadioButton_OnNcLButtonRelease				GControl_OnNcLButtonRelease
#define GRadioButton_RButtonPress				GControl_RButtonPress
#define GRadioButton_OnRButtonPress				GControl_OnRButtonPress
#define GRadioButton_OnNcRButtonPress			GControl_OnNcRButtonPress
#define GRadioButton_RButtonRelease				GControl_RButtonRelease
#define GRadioButton_OnRButtonRelease			GControl_OnRButtonRelease
#define GRadioButton_OnNcRButtonRelease			GControl_OnNcRButtonRelease
#define GRadioButton_KeyPress						GControl_KeyPress
#define GRadioButton_KeyRelease						GControl_KeyRelease
#define GRadioButton_SetFocus						GControl_SetFocus
#define GRadioButton_KillFocus						GControl_KillFocus
#define GRadioButton_Timer							GControl_Timer
#define GRadioButton_User							GControl_User
#define GRadioButton_Char							GControl_Char
#define GRadioButton_Close							GControl_Close
#define GRadioButton_DeleteChild					GControl_DeleteChild
#define GRadioButton_ClientToScreen					GControl_ClientToScreen
#define GRadioButton_SetMemorySpace					GControl_SetMemorySpace
#define GRadioButton_GetMemorySpace					GControl_GetMemorySpace
#define GRadioButton_CallBackMessage				GControl_CallBackMessage
#define GRadioButton_SetDrawForceStatus				GControl_SetDrawForceStatus
#define GRadioButton_GetDrawForceStatus				GControl_GetDrawForceStatus
#define GRadioButton_SetRedrawStatus				GControl_SetRedrawStatus
#define GRadioButton_GetRedrawStatus				GControl_GetRedrawStatus
#define GRadioButton_ClearDrawStatus				GControl_ClearDrawStatus
#define GRadioButton_AddDirtyRect					GControl_AddDirtyRect
#define GRadioButton_SetPrevTimerObject				GControl_SetPrevTimerObject
#define GRadioButton_GetPrevTimerObject				GControl_GetPrevTimerObject
#define GRadioButton_SetNextTimerObject				GControl_SetNextTimerObject
#define GRadioButton_GetNextTimerObject				GControl_GetNextTimerObject
#define GRadioButton_SetPrevBlinkControl			GControl_SetPrevBlinkControl
#define GRadioButton_GetPrevBlinkControl			GControl_GetPrevBlinkControl
#define GRadioButton_SetNextBlinkControl			GControl_SetNextBlinkControl
#define GRadioButton_GetNextBlinkControl			GControl_GetNextBlinkControl
#define GRadioButton_SetBlinkStatus					GControl_SetBlinkStatus
#define GRadioButton_GetBlinkStatus					GControl_GetBlinkStatus
#define GRadioButton_SetBlinkEnableStatus			GControl_SetBlinkEnableStatus
#define GRadioButton_GetBlinkEnableStatus			GControl_GetBlinkEnableStatus
#define GRadioButton_StartCaptionBlink				GControl_StartCaptionBlink
#define GRadioButton_StopCaptionBlink				GControl_StopCaptionBlink
#define GRadioButton_SetBlinkType					GControl_SetBlinkType
#define GRadioButton_GetBlinkType					GControl_GetBlinkType
#define GRadioButton_SetPrevScrollControl			GControl_SetPrevScrollControl
#define GRadioButton_GetPrevScrollControl			GControl_GetPrevScrollControl
#define GRadioButton_SetNextScrollControl			GControl_SetNextScrollControl
#define GRadioButton_GetNextScrollControl			GControl_GetNextScrollControl
#define GRadioButton_StartCaptionScroll				GControl_StartCaptionScroll
#define GRadioButton_StopCaptionScroll				GControl_StopCaptionScroll
#define GRadioButton_PauseCaptionScroll				GControl_PauseCaptionScroll
#define GRadioButton_RestartCaptionScroll			GControl_RestartCaptionScroll
#define GRadioButton_SetCaptionScrollStatus			GControl_SetCaptionScrollStatus
#define GRadioButton_GetCaptionScrollStatus			GControl_GetCaptionScrollStatus
#define GRadioButton_SetCaptionScrollDelayTime		GControl_SetCaptionScrollDelayTime
#define GRadioButton_GetCaptionScrollDelayTime		GControl_GetCaptionScrollDelayTime
#define GRadioButton_SetCaptionScrollRefreshTime	GControl_SetCaptionScrollRefreshTime
#define GRadioButton_GetCaptionScrollRefreshTime	GControl_GetCaptionScrollRefreshTime
#define GRadioButton_SetCaptionScrollMovementValue	GControl_SetCaptionScrollMovementValue
#define GRadioButton_GetCaptionScrollMovementValue	GControl_GetCaptionScrollMovementValue
#define GRadioButton_SetCaptionScrollStartPosition	GControl_SetCaptionScrollStartPosition
#define GRadioButton_GetCaptionScrollStartPosition	GControl_GetCaptionScrollStartPosition
#define GRadioButton_SetCaptionScrollPosition		GControl_SetCaptionScrollPosition
#define GRadioButton_GetCaptionScrollPosition		GControl_GetCaptionScrollPosition
#define GRadioButton_UpdateScroll					GControl_UpdateScroll
#define GRadioButton_SetCaptionScrollEnable			GControl_SetCaptionScrollEnable
#define GRadioButton_GetCaptionScrollEnable			GControl_GetCaptionScrollEnable
#define GRadioButton_AddDirtyRectLayer				GControl_AddDirtyRectLayer			
#define GRadioButton_SetDrawForceStatusLayer		GControl_SetDrawForceStatusLayer
#define GRadioButton_GetDrawForceStatusLayer		GControl_GetDrawForceStatusLayer
#define GRadioButton_SetRedrawStatusLayer			GControl_SetRedrawStatusLayer
#define GRadioButton_GetRedrawStatusLayer			GControl_GetRedrawStatusLayer
#define GRadioButton_SetLayerID						GControl_SetLayerID
#define GRadioButton_GetLayerID						GControl_GetLayerID
#define GRadioButton_HoldImageData					GControl_HoldImageData
#define GRadioButton_GetImageData					GControl_GetImageData
#define GRadioButton_CleanImageData					GControl_CleanImageData
#define GRadioButton_Active							GControl_Active
#define GRadioButton_OnActive						GControl_OnActive
#define GRadioButton_SetActiveStatus				GControl_SetActiveStatus
#define GRadioButton_GetActiveStatus				GControl_GetActiveStatus

#define GRadioButton_OnCreate						GControl_OnCreate
#define GRadioButton_PreDelete						GControl_PreDelete
#define GRadioButton_PreKeyPress					GControl_PreKeyPress
#define GRadioButton_PreKeyRelease					GControl_PreKeyRelease
#define GRadioButton_OnUser							GControl_OnUser
#define GRadioButton_PrePress						GControl_PrePress
#define GRadioButton_PreRelease						GControl_PreRelease
#define GRadioButton_PrePaint						GControl_PrePaint
#define GRadioButton_OnTimer						GControl_OnTimer

#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GRadioButton_SetActiveCoordinate			GControl_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

/* GUIデータベース対応 >> */
#define	GRadioButton_OnUpdateDB					GControl_OnUpdateDB
/* GUIデータベース対応 << */

#define GRadioButton_IsMousePointInBounds				GControl_IsMousePointInBounds

#if		(_USE_OUTPUT_SELECT_ != 0)
#define	GRadioButton_SetOutputSelect				GControl_SetOutputSelect
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

#ifdef __cplusplus
};
#endif

#endif /* _GRADIOBUTTON_H_ */
