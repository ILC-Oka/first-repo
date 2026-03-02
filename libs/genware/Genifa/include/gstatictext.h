#ifndef _GSTATICTEXT_H_
#define _GSTATICTEXT_H_
#include <genifa.h>
#include <gwin.h>
#include <gcontrol.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GStaticText GStaticText;

typedef struct GStaticText_VMT{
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

	/* GStaticTextのメソッド */
#ifndef __GDELETE_PROP_BORDER__
	void (*SetBorderID)( void* pSelf, unsigned short usID );
	unsigned short (*GetBorderID)( void* pSelf );
#endif/* __GDELETE_PROP_BORDER__ */
	void (*SetFontID)( void* pSelf, unsigned short usID );
	unsigned short (*GetFontID)( void* pSelf );
	void (*SetStringID)( void* pSelf, unsigned short usID );
	unsigned short (*GetStringID)( void* pSelf );
	void (*SetCaption)( void* pSelf, GCaption *pCaption );
	GCaption *(*GetCaption)( void* pSelf );
	void (*SetBackColor)( void* pSelf, GColor gcColor );
	GColor (*GetBackColor)( void* pSelf );
	short (*SetString)( void* pSelf, GTCHAR *pString );
	short (*GetString)( void* pSelf, GTCHAR *pString, long lMaxCount );
	short (*SetStringBuffer)( void *pSelf, unsigned long ulBufferSize, GTCHAR *pStringBuffer );
	GTCHAR* (*GetStringBuffer)( void *pSelf , unsigned long *ulBufferSize );
	void (*SetTextColor)( void *pSelf, GColor gcTextColor );
	GColor (*GetTextColor)( void *pSelf );
	void (*SetBackGroundPattern)( void *pSelf, short nBackGroundPattern );
	short (*GetBackGroundPattern)( void *pSelf );
	short (*CheckBorder)( void* pSelf );
	GColor (*CheckStyle)( void * pSelf );
	short (*CheckBGEraseStatus)( void *pSelf, GColor ucAfterColor );
	void (*SetLeading)( void *pSelf, unsigned short usLeading );
	unsigned short (*GetLeading)( void *pSelf );
}GStaticText_VMT;

GDefClass( GStaticText, GControl )
	unsigned short usFontID;					/* フォント					*/
	unsigned short usStringID;					/* 文字列					*/
	GCaption gcCaption;							/* キャプション				*/
	short nBackGroundPattern;					/* 背景色パターン			*/
	unsigned short usLeading;					/* 行間ピッチ				*/
	GColor gcBackColor;							/* 背景色					*/
	GTCHAR* pString;							/* 文字列バッファ			*/
	unsigned long ulLimitLength;				/* 最大文字数				*/
#ifndef __GDELETE_PROP_BORDER__
	unsigned short usBorderID;					/* 立体枠					*/
#endif/* __GDELETE_PROP_BORDER__ */
	unsigned char ucLineDisplayMode;			/* 折り返し					*/
GDefEnd

GStaticText *GWNewGStaticText( void );	/*  ILC 引数がない場合の宣言修正; */
const GStaticText_VMT *GWGetGStaticTextVMT( void );	/*  ILC 引数がない場合の宣言修正; */
short GWInitGStaticText( GStaticText* pSelf );

long GStaticText_MessageProcedure( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GStaticText_CallBackMessageProcedure( void* pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
short GStaticText_ImportProperty( void* pSelf, const GBaseWindowProperty *pImport );
void GStaticText_ExportProperty( void* pSelf, GBaseWindowProperty *pExport );

void GStaticText_SetDisplay( void* pSelf, unsigned char ucDisplay );
unsigned char GStaticText_GetDisplay( void* pSelf );
void GStaticText_SetBorderID( void* pSelf, unsigned short usID );
unsigned short GStaticText_GetBorderID( void* pSelf );
void GStaticText_SetStatusDesign( void* pSelf, GDesign* pDesigne );
GDesign* GStaticText_GetStatusDesign( void* pSelf );
void GStaticText_SetFontID(  void* pSelf,unsigned short usID );
unsigned short GStaticText_GetFontID( void* pSelf );
void GStaticText_SetStringID(  void* pSelf,unsigned short usID );
unsigned short GStaticText_GetStringID( void* pSelf );
void GStaticText_SetCaption( void* pSelf, GCaption *pCaption );
GCaption *GStaticText_GetCaption( void* pSelf );
void GStaticText_SetStatus( void* pSelf, unsigned char ucStatus );
unsigned char GStaticText_GetStatus( void* pSelf );
short GStaticText_IsCaptionOutOfBounds( void *pSelf );
short GStaticText_IsCaptionScrollFinish( void *pSelf );

void GStaticText_SetBackColor( void* pSelf, GColor gcColor );
GColor GStaticText_GetBackColor( void* pSelf );
short GStaticText_SetString( void* pSelf, GTCHAR *pString );
short GStaticText_GetString( void* pSelf, GTCHAR *pString, long lMaxCount );
short GStaticText_SetStringBuffer( void *pSelf, unsigned long ulBufferSize, GTCHAR *pStringBuffer );
GTCHAR* GStaticText_GetStringBuffer( void *pSelf , unsigned long *ulBufferSize );
void GStaticText_SetTextColor( void *pSelf, GColor gcTextColor );
GColor GStaticText_GetTextColor( void *pSelf );
void GStaticText_SetBackGroundPattern( void *pSelf, short nBackGroundPattern );
short GStaticText_GetBackGroundPattern( void *pSelf );
short GStaticText_CheckBorder( void* pSelf );
GColor GStaticText_CheckStyle( void * pSelf );
short GStaticText_CheckBGEraseStatus( void *pSelf, GColor ucAfterColor );
void GStaticText_SetLeading( void *pSelf, unsigned short usLeading );
unsigned short GStaticText_GetLeading( void *pSelf );
void GStaticText_Delete( void *pSelf );
void GStaticText_DrawControl(  void* pSelf, GWDC *pDC );



/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GStaticText_GetType							GControl_GetType
#define GStaticText_GetID							GControl_GetID
#define GStaticText_GetXPosition					GControl_GetXPosition
#define GStaticText_GetYPosition					GControl_GetYPosition
#define GStaticText_GetPosition						GControl_GetPosition
#define GStaticText_GetWidth						GControl_GetWidth
#define GStaticText_GetHeight						GControl_GetHeight
#define GStaticText_GetSize							GControl_GetSize
#define GStaticText_SetBounds						GControl_SetBounds
#define GStaticText_GetBounds						GControl_GetBounds
#define GStaticText_CalcClientRect					GControl_CalcClientRect
#define GStaticText_GetClientRect					GControl_GetClientRect
#define GStaticText_ClientToScreen					GControl_ClientToScreen
#define GStaticText_GetStyle						GControl_GetStyle
#define GStaticText_SetVisibleStatus				GControl_SetVisibleStatus
#define GStaticText_GetVisibleStatus				GControl_GetVisibleStatus
#define GStaticText_SetEnableStatus					GControl_SetEnableStatus
#define GStaticText_GetEnableStatus					GControl_GetEnableStatus
#define GStaticText_SetConsumableStatus				GControl_SetConsumableStatus
#define GStaticText_GetConsumableStatus				GControl_GetConsumableStatus
#define GStaticText_SetCaptionStatus				GControl_SetCaptionStatus
#define GStaticText_GetCaptionStatus				GControl_GetCaptionStatus
#define GStaticText_SetFocusStatus					GControl_SetFocusStatus
#define GStaticText_GetFocusStatus					GControl_GetFocusStatus
#define GStaticText_SetStyleStatus					GControl_SetStyleStatus
#define GStaticText_GetStyleStatus					GControl_GetStyleStatus
#define GStaticText_SetParent						GControl_SetParent
#define GStaticText_GetParent						GControl_GetParent
#define GStaticText_SetFocusInformation				GControl_SetFocusInformation
#define GStaticText_GetFocusInformation				GControl_GetFocusInformation
#define GStaticText_Create							GControl_Create
#define GStaticText_Paint							GControl_Paint
#define GStaticText_OnDraw							GControl_OnDraw
#define GStaticText_OnNcDraw						GControl_OnNcDraw
#define GStaticText_AddRefreshRect					GControl_AddRefreshRect
#define GStaticText_MouseMove						GControl_MouseMove
#define GStaticText_OnMouseMove						GControl_OnMouseMove
#define GStaticText_OnNcMouseMove					GControl_OnNcMouseMove
#define GStaticText_LButtonPress					GControl_LButtonPress
#define GStaticText_OnLButtonPress					GControl_OnLButtonPress
#define GStaticText_OnNcLButtonPress				GControl_OnNcLButtonPress
#define GStaticText_LButtonRelease					GControl_LButtonRelease
#define GStaticText_OnLButtonRelease				GControl_OnLButtonRelease
#define GStaticText_OnNcLButtonRelease				GControl_OnNcLButtonRelease
#define GStaticText_RButtonPress				GControl_RButtonPress
#define GStaticText_OnRButtonPress				GControl_OnRButtonPress
#define GStaticText_OnNcRButtonPress			GControl_OnNcRButtonPress
#define GStaticText_RButtonRelease				GControl_RButtonRelease
#define GStaticText_OnRButtonRelease			GControl_OnRButtonRelease
#define GStaticText_OnNcRButtonRelease			GControl_OnNcRButtonRelease
#define GStaticText_KeyPress						GControl_KeyPress
#define GStaticText_KeyRelease						GControl_KeyRelease
#define GStaticText_SetFocus						GControl_SetFocus
#define GStaticText_KillFocus						GControl_KillFocus
#define GStaticText_Timer							GControl_Timer
#define GStaticText_User							GControl_User
#define GStaticText_Char							GControl_Char
#define GStaticText_Close							GControl_Close
#define GStaticText_DeleteChild						GControl_DeleteChild
#define GStaticText_ClientToScreen					GControl_ClientToScreen
#define GStaticText_SetMemorySpace					GControl_SetMemorySpace
#define GStaticText_GetMemorySpace					GControl_GetMemorySpace
#define GStaticText_CallBackMessage					GControl_CallBackMessage
#define GStaticText_SetDrawForceStatus 				GControl_SetDrawForceStatus
#define GStaticText_GetDrawForceStatus 				GControl_GetDrawForceStatus
#define GStaticText_SetRedrawStatus 				GControl_SetRedrawStatus
#define GStaticText_GetRedrawStatus 				GControl_GetRedrawStatus
#define GStaticText_ClearDrawStatus 				GControl_ClearDrawStatus
#define GStaticText_AddDirtyRect 					GControl_AddDirtyRect
#define GStaticText_SetPrevTimerObject 				GControl_SetPrevTimerObject
#define GStaticText_GetPrevTimerObject 				GControl_GetPrevTimerObject
#define GStaticText_SetNextTimerObject 				GControl_SetNextTimerObject
#define GStaticText_GetNextTimerObject 				GControl_GetNextTimerObject
#define GStaticText_SetPrevBlinkControl 			GControl_SetPrevBlinkControl
#define GStaticText_GetPrevBlinkControl 			GControl_GetPrevBlinkControl
#define GStaticText_SetNextBlinkControl 			GControl_SetNextBlinkControl
#define GStaticText_GetNextBlinkControl 			GControl_GetNextBlinkControl
#define GStaticText_SetBlinkStatus					GControl_SetBlinkStatus
#define GStaticText_GetBlinkStatus					GControl_GetBlinkStatus
#define GStaticText_SetBlinkEnableStatus			GControl_SetBlinkEnableStatus
#define GStaticText_GetBlinkEnableStatus			GControl_GetBlinkEnableStatus
#define GStaticText_StartCaptionBlink				GControl_StartCaptionBlink
#define GStaticText_StopCaptionBlink				GControl_StopCaptionBlink
#define GStaticText_SetBlinkType					GControl_SetBlinkType
#define GStaticText_GetBlinkType					GControl_GetBlinkType
#define GStaticText_SetPrevScrollControl			GControl_SetPrevScrollControl
#define GStaticText_GetPrevScrollControl			GControl_GetPrevScrollControl
#define GStaticText_SetNextScrollControl			GControl_SetNextScrollControl
#define GStaticText_GetNextScrollControl			GControl_GetNextScrollControl
#define GStaticText_StartCaptionScroll				GControl_StartCaptionScroll
#define GStaticText_StopCaptionScroll				GControl_StopCaptionScroll
#define GStaticText_PauseCaptionScroll				GControl_PauseCaptionScroll
#define GStaticText_RestartCaptionScroll			GControl_RestartCaptionScroll
#define GStaticText_SetCaptionScrollStatus			GControl_SetCaptionScrollStatus
#define GStaticText_GetCaptionScrollStatus			GControl_GetCaptionScrollStatus
/* #define GStaticText_IsCaptionOutOfBounds			GControl_IsCaptionOutOfBounds */
#define GStaticText_SetCaptionScrollDelayTime		GControl_SetCaptionScrollDelayTime
#define GStaticText_GetCaptionScrollDelayTime		GControl_GetCaptionScrollDelayTime
#define GStaticText_SetCaptionScrollRefreshTime		GControl_SetCaptionScrollRefreshTime
#define GStaticText_GetCaptionScrollRefreshTime		GControl_GetCaptionScrollRefreshTime
#define GStaticText_SetCaptionScrollMovementValue	GControl_SetCaptionScrollMovementValue
#define GStaticText_GetCaptionScrollMovementValue	GControl_GetCaptionScrollMovementValue
#define GStaticText_SetCaptionScrollStartPosition	GControl_SetCaptionScrollStartPosition
#define GStaticText_GetCaptionScrollStartPosition	GControl_GetCaptionScrollStartPosition
#define GStaticText_SetCaptionScrollPosition		GControl_SetCaptionScrollPosition
#define GStaticText_GetCaptionScrollPosition		GControl_GetCaptionScrollPosition
#define GStaticText_UpdateScroll					GControl_UpdateScroll
/* #define GStaticText_IsCaptionScrollFinish			GControl_IsCaptionScrollFinish */
#define GStaticText_SetCaptionScrollEnable			GControl_SetCaptionScrollEnable
#define GStaticText_GetCaptionScrollEnable			GControl_GetCaptionScrollEnable
#define GStaticText_AddDirtyRectLayer				GControl_AddDirtyRectLayer			
#define GStaticText_SetDrawForceStatusLayer			GControl_SetDrawForceStatusLayer
#define GStaticText_GetDrawForceStatusLayer			GControl_GetDrawForceStatusLayer
#define GStaticText_SetRedrawStatusLayer			GControl_SetRedrawStatusLayer
#define GStaticText_GetRedrawStatusLayer			GControl_GetRedrawStatusLayer
#define GStaticText_SetLayerID						GControl_SetLayerID
#define GStaticText_GetLayerID						GControl_GetLayerID
#define GStaticText_HoldImageData					GControl_HoldImageData
#define GStaticText_GetImageData					GControl_GetImageData
#define GStaticText_CleanImageData					GControl_CleanImageData
#define GStaticText_Active							GControl_Active
#define GStaticText_OnActive						GControl_OnActive
#define GStaticText_SetActiveStatus					GControl_SetActiveStatus
#define GStaticText_GetActiveStatus					GControl_GetActiveStatus

#define GStaticText_OnCreate						GControl_OnCreate
#define GStaticText_PreDelete						GControl_PreDelete
#define GStaticText_PreKeyPress						GControl_PreKeyPress
#define GStaticText_PreKeyRelease					GControl_PreKeyRelease
#define GStaticText_OnUser							GControl_OnUser
#define GStaticText_PrePress						GControl_PrePress
#define GStaticText_PreRelease						GControl_PreRelease
#define GStaticText_PrePaint						GControl_PrePaint
#define GStaticText_OnTimer							GControl_OnTimer

#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GStaticText_SetActiveCoordinate				GControl_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

/* GUIデータベース対応 >> */
#define	GStaticText_OnUpdateDB						GControl_OnUpdateDB
/* GUIデータベース対応 << */

#define GStaticText_IsMousePointInBounds			GControl_IsMousePointInBounds

#if		(_USE_OUTPUT_SELECT_ != 0)
#define	GStaticText_SetOutputSelect					GControl_SetOutputSelect
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

#ifdef __cplusplus
};
#endif

#endif /* _GSTATICTEXT_H_ */
