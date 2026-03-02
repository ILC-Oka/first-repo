#ifndef _GBUTTON_H_
#define _GBUTTON_H_
#include <genifa.h>
#include <gwin.h>
#include <gcontrol.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GButton GButton;

typedef struct GButton_VMT{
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

	/* GButtonのメソッド */
	void (*SetAction)( void *pSelf, unsigned char ucAction );
	unsigned char (*GetAction)( void *pSelf );
	void (*SetDisplay)( void *pSelf, unsigned char ucDisplay );
	unsigned char (*GetDisplay)( void *pSelf );
#ifndef __GDELETE_PROP_BORDER__
	void (*SetBorderID)( void *pSelf, unsigned short usID );
	unsigned short (*GetBorderID)( void *pSelf );
#endif/* __GDELETE_PROP_BORDER__ */
	void (*SetOnDesign)( void *pSelf, GDesign* pDesigne );
	GDesign* (*GetOnDesign)( void *pSelf );
	void (*SetOffDesign)( void *pSelf, GDesign* pDesigne );
	GDesign* (*GetOffDesign)( void *pSelf );
#ifndef __GDELETE_PROP_FOCUS__
	void (*SetFocusDesign)( void *pSelf, GDesign* pDesigne );
	GDesign* (*GetFocusDesign)( void *pSelf );
#endif/* __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_ENABLE__
	void (*SetDisableDesign)( void *pSelf, GDesign* pDesigne );
	GDesign* (*GetDisableDesign)( void *pSelf );
#endif/* __GDELETE_PROP_ENABLE__ */
#ifndef __GDELETE_PROP_CAPTION__
	void (*SetFontID)( void *pSelf, unsigned short usID );
	unsigned short (*GetFontID)( void *pSelf );
	void (*SetStringID)( void *pSelf, unsigned short usID );
	unsigned short (*GetStringID)( void *pSelf );
	void (*SetCaption)( void *pSelf, GCaption *pCaption  );
	GCaption *(*GetCaption)( void *pSelf );
#endif/* __GDELETE_PROP_CAPTION__ */
	void (*SetStatus)( void *pSelf, unsigned char ucStatus );
	unsigned char (*GetStatus)( void *pSelf );
	short (*CheckBorder)( void *pSelf );
	GDesign* (*CheckStyle)( void *pSelf );
#ifndef __GDELETE_PROP_FOCUS__
	void (*SetFocusEffect)( void *pSelf, unsigned char ucFocusEffect );
	unsigned char (*GetFocusEffect)( void *pSelf );
#endif/* __GDELETE_PROP_FOCUS__ */
	short (*CheckBGEraseStatus)( void *pSelf, unsigned short usBeforeID, GDesign *pBefore, unsigned short usAfterID, GDesign *pAfter );
	void (*SetOmitMode)( void *pSelf, unsigned char ucMode );
	short (*ConfirmBackDrawing)( void *pSelf );
	GImage *(*SetPictureData)( void *pSelf, unsigned char ucType, GImage *pPicture );
	GImage *(*CheckStylePicture)( void *pSelf );
	void (*SetPressIntervalEnable)( void *pSelf , unsigned char ucEnable , unsigned long ulTime );
	void (*GetPressIntervalEnable)( void *pSelf , unsigned char* ucEnable , unsigned long* ulTime );
	void (*SetPressIntervalTime)( void *pSelf , unsigned long ulTime );
	void (*GetPressIntervalTime)( void *pSelf , unsigned long* ulTime );
	void (*SetNoResponseArea)( void* pSelf, unsigned short usArea, long lLength );
	void (*GetNoResponseArea)( void* pSelf, unsigned short usArea, long *lLength );
}GButton_VMT;

GDefClass( GButton, GControl )
#ifndef __GDELETE_PROP_CAPTION__
	unsigned short usStringID;						/* 文字列			*/
	unsigned short usFontID;						/* フォント			*/
	GCaption gcCaption;								/* キャプション		*/
#endif/* __GDELETE_PROP_CAPTION__ */
	GDesign gdOnDesign;								/* 表示デザイン		*/
	GDesign gdOffDesign;							/* 表示デザイン		*/
#ifndef __GDELETE_PROP_FOCUS__
	GDesign gdFocusDesign;							/* 表示デザイン		*/
#endif/* __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_ENABLE__
	GDesign gdDisableDesign;						/* 表示デザイン		*/
#endif/* __GDELETE_PROP_ENABLE__ */
	unsigned char ucAction;							/* 動作				*/
	unsigned char ucDisplay;						/* 表示				*/
	unsigned char ucStatus;							/* ボタン状態		*/
	unsigned char ucOmitMode;				/* ボタン意匠切換省略モード */
	unsigned short usNoResponseUp;					/* 不感領域:上 */
	unsigned short usNoResponseDown;				/* 不感領域:下 */
	unsigned short usNoResponseLeft;				/* 不感領域:左 */
	unsigned short usNoResponseRight;				/* 不感領域:右 */
	GImage *pPictureData[GBTN_MAX_PICTUREDATA];		/* ピクチャデータ	*/
#ifndef __GDELETE_PROP_BORDER__
	unsigned short usBorderID;						/* 立体枠			*/
#endif/* __GDELETE_PROP_BORDER__ */
#ifndef __GDELETE_PROP_FOCUS__
	unsigned char ucFocusEffect;					/* フォーカス効果	*/
#endif/* __GDELETE_PROP_FOCUS__ */
	unsigned char ucPressIntervalEnable;	/* 長押し周期タイマの有効状態(true有効/fale無効) */
	unsigned long ulPressIntervalTime;	/* 長押し周期タイマの周期(msec) */
GDefEnd

GButton *GWNewGButton( void );	/*  ILC 引数がない場合の宣言修正; */
const GButton_VMT *GWGetGButtonVMT( void );	/*  ILC 引数がない場合の宣言修正; */
short GWInitGButton( GButton* pSelf );
long GButton_MessageProcedure( void *  pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GButton_CallBackMessageProcedure( void *  pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
short GButton_ImportProperty( void * pSelf, const GBaseWindowProperty *pImport );
void GButton_ExportProperty( void * pSelf, GBaseWindowProperty *pExport );
long GButton_OnLButtonPress(  void * pSelf, unsigned long ulStatus, GPoint gptPoint );
void GButton_OnLButtonRelease(  void * pSelf, unsigned long ulStatus, GPoint gptPoint );

void GButton_SetAction( void * pSelf, unsigned char ucAction );
unsigned char GButton_GetAction( void * pSelf );
void GButton_SetDisplay( void * pSelf, unsigned char ucDisplay );
unsigned char GButton_GetDisplay( void * pSelf );
void GButton_SetBorderID( void * pSelf, unsigned short usID );
unsigned short GButton_GetBorderID( void * pSelf );
void GButton_SetOnDesign( void * pSelf, GDesign* pDesigne );
GDesign* GButton_GetOnDesign( void * pSelf );
void GButton_SetOffDesign( void * pSelf, GDesign* pDesigne );
GDesign* GButton_GetOffDesign( void * pSelf );
void GButton_SetFocusDesign( void * pSelf, GDesign* pDesigne );
GDesign* GButton_GetFocusDesign( void * pSelf );
void GButton_SetDisableDesign( void * pSelf, GDesign* pDesigne );
GDesign* GButton_GetDisableDesign( void * pSelf );
void GButton_SetFontID(  void * pSelf,unsigned short usID );
unsigned short GButton_GetFontID( void * pSelf );
void GButton_SetStringID(  void * pSelf,unsigned short usID );
unsigned short GButton_GetStringID( void * pSelf );
void GButton_SetCaption(  void * pSelf,GCaption *pCaption  );
GCaption *GButton_GetCaption( void * pSelf );
void GButton_SetFocusEffect( void *pSelf, unsigned char ucFocusEffect );
unsigned char GButton_GetFocusEffect( void *pSelf );
void GButton_SetStatus( void * pSelf, unsigned char ucStatus );
unsigned char GButton_GetStatus( void * pSelf );
short GButton_CheckBorder( void * pSelf );
GDesign* GButton_CheckStyle( void * pSelf );
void GButton_SetFocusStatus( void *pSelf, short fStatus );
short GButton_CheckBGEraseStatus( void *pSelf, unsigned short usBeforeID, GDesign *pBefore, unsigned short usAfterID, GDesign *pAfter );
short GButton_IsCaptionOutOfBounds( void *pSelf );
short GButton_IsCaptionScrollFinish( void *pSelf );
void GButton_SetOmitMode( void *pSelf, unsigned char ucMode );
short GButton_ConfirmBackDrawing( void *pSelf );
GImage *GButton_SetPictureData( void *pSelf, unsigned char ucType, GImage *pPicture );
GImage *GButton_CheckStylePicture( void *pSelf );
void GButton_DrawControl(  void * pSelf, GWDC *pDC );
void GButton_SetPressIntervalEnable( void *pSelf , unsigned char ucEnable , unsigned long ulTime );
void GButton_GetPressIntervalEnable( void *pSelf , unsigned char* ucEnable , unsigned long* ulTime );
void GButton_SetPressIntervalTime( void *pSelf , unsigned long ulTime );
void GButton_GetPressIntervalTime( void *pSelf , unsigned long* ulTime );
void GButton_SetPressIntervalStatus( void *pSelf , unsigned char ucStatus );
unsigned long GButton_GetPressIntervalStatus( void *pSelf );
void GButton_SetPressStatus( void *pSelf ,  unsigned char ucStatus );
unsigned long GButton_GetPressStatus( void *pSelf );
void GButton_Timer( void *pSelf , unsigned short usTimerID );
void GButton_SetNoResponseArea( void* pSelf, unsigned short usArea, long lLength );
void GButton_GetNoResponseArea( void* pSelf, unsigned short usArea, long *lLength );
short GButton_Create( void* pSelf, GBaseWindow *pParent );
short GButton_PrePress( void *pSelf, unsigned long ulStatus, GPoint gptPoint, long *pReturnValue);
short GButton_IsMousePointInBounds( void* pSelf, GPoint gptPoint );

/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GButton_GetType							GControl_GetType
#define GButton_GetID							GControl_GetID
#define GButton_GetXPosition					GControl_GetXPosition
#define GButton_GetYPosition					GControl_GetYPosition
#define GButton_GetPosition						GControl_GetPosition
#define GButton_GetWidth						GControl_GetWidth
#define GButton_GetHeight						GControl_GetHeight
#define GButton_GetSize							GControl_GetSize
#define GButton_SetBounds						GControl_SetBounds
#define GButton_GetBounds						GControl_GetBounds
#define GButton_CalcClientRect					GControl_CalcClientRect
#define GButton_GetClientRect					GControl_GetClientRect
#define GButton_ClientToScreen					GControl_ClientToScreen
#define GButton_GetStyle						GControl_GetStyle
#define GButton_SetVisibleStatus				GControl_SetVisibleStatus
#define GButton_GetVisibleStatus				GControl_GetVisibleStatus
#define GButton_SetEnableStatus					GControl_SetEnableStatus
#define GButton_GetEnableStatus					GControl_GetEnableStatus
#define GButton_SetConsumableStatus				GControl_SetConsumableStatus
#define GButton_GetConsumableStatus				GControl_GetConsumableStatus
#define GButton_SetCaptionStatus				GControl_SetCaptionStatus
#define GButton_GetCaptionStatus				GControl_GetCaptionStatus
/* #define GButton_SetFocusStatus				GControl_SetFocusStatus */
#define GButton_GetFocusStatus					GControl_GetFocusStatus
#define GButton_SetStyleStatus					GControl_SetStyleStatus
#define GButton_GetStyleStatus					GControl_GetStyleStatus
#define GButton_SetParent						GControl_SetParent
#define GButton_GetParent						GControl_GetParent
#define GButton_SetFocusInformation				GControl_SetFocusInformation
#define GButton_GetFocusInformation				GControl_GetFocusInformation
/*#define GButton_Create							GControl_Create*/
#define GButton_Delete							GControl_Delete
#define GButton_Paint							GControl_Paint
#define GButton_OnDraw							GControl_OnDraw
#define GButton_OnNcDraw						GControl_OnNcDraw
#define GButton_AddRefreshRect					GControl_AddRefreshRect
#define GButton_MouseMove						GControl_MouseMove
#define GButton_OnMouseMove						GControl_OnMouseMove
#define GButton_OnNcMouseMove					GControl_OnNcMouseMove
#define GButton_LButtonPress					GControl_LButtonPress
#define GButton_OnNcLButtonPress				GControl_OnNcLButtonPress
#define GButton_LButtonRelease					GControl_LButtonRelease
#define GButton_OnNcLButtonRelease				GControl_OnNcLButtonRelease
#define GButton_RButtonPress				GControl_RButtonPress
#define GButton_OnRButtonPress				GControl_OnRButtonPress
#define GButton_OnNcRButtonPress			GControl_OnNcRButtonPress
#define GButton_RButtonRelease				GControl_RButtonRelease
#define GButton_OnRButtonRelease			GControl_OnRButtonRelease
#define GButton_OnNcRButtonRelease			GControl_OnNcRButtonRelease
#define GButton_KeyPress						GControl_KeyPress
#define GButton_KeyRelease						GControl_KeyRelease
#define GButton_SetFocus						GControl_SetFocus
#define GButton_KillFocus						GControl_KillFocus
/* #define GButton_Timer							GControl_Timer */
#define GButton_User							GControl_User
#define GButton_Char							GControl_Char
#define GButton_Close							GControl_Close
#define GButton_DeleteChild						GControl_DeleteChild
#define GButton_ClientToScreen					GControl_ClientToScreen
#define GButton_SetMemorySpace					GControl_SetMemorySpace
#define GButton_GetMemorySpace					GControl_GetMemorySpace
#define GButton_CallBackMessage					GControl_CallBackMessage
#define GButton_SetDrawForceStatus				GControl_SetDrawForceStatus
#define GButton_GetDrawForceStatus				GControl_GetDrawForceStatus
#define GButton_SetRedrawStatus					GControl_SetRedrawStatus
#define GButton_GetRedrawStatus					GControl_GetRedrawStatus
#define GButton_ClearDrawStatus					GControl_ClearDrawStatus
#define GButton_AddDirtyRect					GControl_AddDirtyRect
#define GButton_SetPrevTimerObject				GControl_SetPrevTimerObject
#define GButton_GetPrevTimerObject				GControl_GetPrevTimerObject
#define GButton_SetNextTimerObject				GControl_SetNextTimerObject
#define GButton_GetNextTimerObject				GControl_GetNextTimerObject
#define GButton_SetPrevBlinkControl				GControl_SetPrevBlinkControl
#define GButton_GetPrevBlinkControl				GControl_GetPrevBlinkControl
#define GButton_SetNextBlinkControl				GControl_SetNextBlinkControl
#define GButton_GetNextBlinkControl				GControl_GetNextBlinkControl
#define GButton_SetBlinkStatus					GControl_SetBlinkStatus
#define GButton_GetBlinkStatus					GControl_GetBlinkStatus
#define GButton_SetBlinkEnableStatus			GControl_SetBlinkEnableStatus
#define GButton_GetBlinkEnableStatus			GControl_GetBlinkEnableStatus
#define GButton_StartCaptionBlink				GControl_StartCaptionBlink
#define GButton_StopCaptionBlink				GControl_StopCaptionBlink
#define GButton_SetBlinkType					GControl_SetBlinkType
#define GButton_GetBlinkType					GControl_GetBlinkType
#define GButton_SetPrevScrollControl			GControl_SetPrevScrollControl
#define GButton_GetPrevScrollControl			GControl_GetPrevScrollControl
#define GButton_SetNextScrollControl			GControl_SetNextScrollControl
#define GButton_GetNextScrollControl			GControl_GetNextScrollControl
#define GButton_StartCaptionScroll				GControl_StartCaptionScroll
#define GButton_StopCaptionScroll				GControl_StopCaptionScroll
#define GButton_PauseCaptionScroll				GControl_PauseCaptionScroll
#define GButton_RestartCaptionScroll			GControl_RestartCaptionScroll
#define GButton_SetCaptionScrollStatus			GControl_SetCaptionScrollStatus
#define GButton_GetCaptionScrollStatus			GControl_GetCaptionScrollStatus
/* #define GButton_IsCaptionOutOfBounds			GControl_IsCaptionOutOfBounds */
#define GButton_SetCaptionScrollDelayTime		GControl_SetCaptionScrollDelayTime
#define GButton_GetCaptionScrollDelayTime		GControl_GetCaptionScrollDelayTime
#define GButton_SetCaptionScrollRefreshTime		GControl_SetCaptionScrollRefreshTime
#define GButton_GetCaptionScrollRefreshTime		GControl_GetCaptionScrollRefreshTime
#define GButton_SetCaptionScrollMovementValue	GControl_SetCaptionScrollMovementValue
#define GButton_GetCaptionScrollMovementValue	GControl_GetCaptionScrollMovementValue
#define GButton_SetCaptionScrollStartPosition	GControl_SetCaptionScrollStartPosition
#define GButton_GetCaptionScrollStartPosition	GControl_GetCaptionScrollStartPosition
#define GButton_SetCaptionScrollPosition		GControl_SetCaptionScrollPosition
#define GButton_GetCaptionScrollPosition		GControl_GetCaptionScrollPosition
#define GButton_UpdateScroll					GControl_UpdateScroll
/* #define GButton_IsCaptionScrollFinish			GControl_IsCaptionScrollFinish */
#define GButton_SetCaptionScrollEnable			GControl_SetCaptionScrollEnable
#define GButton_GetCaptionScrollEnable			GControl_GetCaptionScrollEnable
#define GButton_AddDirtyRectLayer				GControl_AddDirtyRectLayer			
#define GButton_SetDrawForceStatusLayer			GControl_SetDrawForceStatusLayer
#define GButton_GetDrawForceStatusLayer			GControl_GetDrawForceStatusLayer
#define GButton_SetRedrawStatusLayer			GControl_SetRedrawStatusLayer
#define GButton_GetRedrawStatusLayer			GControl_GetRedrawStatusLayer
#define GButton_SetLayerID						GControl_SetLayerID
#define GButton_GetLayerID						GControl_GetLayerID
#define GButton_HoldImageData					GControl_HoldImageData
#define GButton_GetImageData					GControl_GetImageData
#define GButton_CleanImageData					GControl_CleanImageData
#define GButton_Active							GControl_Active
#define GButton_OnActive						GControl_OnActive
#define GButton_SetActiveStatus					GControl_SetActiveStatus
#define GButton_GetActiveStatus					GControl_GetActiveStatus

#define GButton_OnCreate						GControl_OnCreate
#define GButton_PreDelete						GControl_PreDelete
#define GButton_PreKeyPress						GControl_PreKeyPress
#define GButton_PreKeyRelease					GControl_PreKeyRelease
#define GButton_OnUser							GControl_OnUser
/*#define GButton_PrePress						GControl_PrePress*/
#define GButton_PreRelease						GControl_PreRelease
#define GButton_PrePaint						GControl_PrePaint
#define GButton_OnTimer							GControl_OnTimer

#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GButton_SetActiveCoordinate				GControl_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
/* GUIデータベース対応 >> */
#define	GButton_OnUpdateDB						GControl_OnUpdateDB
/* GUIデータベース対応 << */

#if		(_USE_OUTPUT_SELECT_ != 0)
#define	GButton_SetOutputSelect					GControl_SetOutputSelect
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
#ifdef __cplusplus
};
#endif

#endif /* _GBUTTON_H_ */
