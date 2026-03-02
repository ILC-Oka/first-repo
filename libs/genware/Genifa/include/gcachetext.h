#ifndef _GCACHETEXT_H_
#define _GCACHETEXT_H_
#include <genifa.h>
#include <gwin.h>
#include <gcontrol.h>

#ifdef __cplusplus
extern "C" {
#endif

/* #define __GCACHETEXT_DELETE_PROP_BLINK__ */	/* BLINKさせない場合はコメントを外す */

typedef struct GCacheText GCacheText;

typedef struct GCacheText_VMT{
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
	/* スクロール関連処理 */
	/*#ifndef __GCONTROL_OPTIMIZE__*/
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
/*#endif//__GCONTROL_OPTIMIZE__*/
/*#ifndef __GCONTROL_OPTIMIZE__*/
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
/*#endif//__GCONTROL_OPTIMIZE__*/
	void (*DrawControl)( void *pSelf, GWDC *pDC );
#if		(_USE_OUTPUT_SELECT_ != 0)
	short (*SetOutputSelect)(void *pSelf, short nOutput, short nEnable);
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
	/* GControl	<< */

	/* GCacheTextのメソッド */
	short (*SetString)( void* pSelf, GTCHAR *pString );
	short (*GetString)( void* pSelf, GTCHAR *pString, long lMaxCount );
	short (*SetStringID)( void* pSelf, unsigned short usID );
	unsigned short (*GetStringID)( void* pSelf );
	short (*SetCaptionColor)( void* pSelf, GColor gcColor );
	GColor (*GetCaptionColor)( void* pSelf );
	short (*SetCacheMode)( void* pSelf, unsigned short usCacheMode );
	unsigned short (*GetCacheMode)( void* pSelf );
	unsigned short (*GetCacheStatus)( void* pSelf );
	unsigned short (*SetStringAndID)( void* pSelf, GTCHAR *pString, unsigned short usID );
	short (*RefreshCache)( void * pSelf );

	/* スクロール関連処理 */
#if 0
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
	short (*IsCaptionOutOfBounds)( void *pSelf );											// ILC修正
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
#endif
}GCacheText_VMT;

GDefClass( GCacheText, GControl )
	/* GCacheTextのメンバ変数 */
	unsigned short usCacheType;				/* キャッシュ方式 */
	unsigned long ulLimitLength;			/* 最大文字数 */
	GColor gcColor;							/* 文字色 */
	unsigned short usStringID;				/* 文字列リソースID */
	unsigned short usFontID;				/* フォントリソースID */
	GTCHAR *pString;						/* 表示文字列 */
	unsigned short usCacheStatus;			/* キャッシュ領域確保状態 */
	GCacheTextManager gcCacheMng;			/* キャッシュマネージャ */
	unsigned short usIsScrollFinished;		/* スクロール完了判定フラグ */
	unsigned short usIsRefreshCache;		/* スクロール完了判定フラグ */
GDefEnd

GCacheText *GWNewGCacheText( void );
const GCacheText_VMT *GWGetGCacheTextVMT( void );
short GWInitGCacheText( GCacheText* pSelf );

long GCacheText_MessageProcedure( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GCacheText_CallBackMessageProcedure( void* pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
short GCacheText_ImportProperty( void* pSelf, const GBaseWindowProperty *pImport );
void GCacheText_ExportProperty( void* pSelf, GBaseWindowProperty *pExport );
void GCacheText_DrawControl(  void* pSelf, GWDC *pDC );



long GCacheText_CreateFontCacheManager( void *pSelf );
long GCacheText_CreateFontCache( void *pSelf, GSimpleFont *pgsFont, char** pCache , short nWidth);

short GCacheText_SetString( void* pSelf, GTCHAR *pString );
short GCacheText_GetString( void* pSelf, GTCHAR *pString, long lMaxCount );
short GCacheText_SetStringID( void* pSelf, unsigned short usID );
unsigned short GCacheText_GetStringID( void* pSelf );
short GCacheText_SetCaptionColor( void* pSelf, GColor gcColor );
GColor GCacheText_GetCaptionColor( void* pSelf );
short GCacheText_SetCacheMode( void* pSelf, unsigned short usCacheMode );
unsigned short GCacheText_GetCacheMode( void* pSelf );
unsigned short GCacheText_GetCacheStatus( void* pSelf );
unsigned short GCacheText_SetStringAndID( void* pSelf, GTCHAR *pString, unsigned short usID );

short GCacheText_RefreshCache( void * pSelf );
long GCacheText_CallBackMessage( void * pSelf, unsigned short usMessage, long lLParam, long lUParam );
void GCacheText_Delete( void * pSelf );
short GCacheText_Create( void * pSelf, GBaseWindow *pParent );
void GCacheText_Timer(  void * pSelf, unsigned short usTimerID );

/* スクロール関連処理 */
void GCacheText_SetPrevScrollControl( void *pSelf, GControl *pvPrev );
GControl* GCacheText_GetPrevScrollControl( void *pSelf );
void GCacheText_SetNextScrollControl( void *pSelf, GControl *pvNext );
GControl* GCacheText_GetNextScrollControl( void *pSelf );
void GCacheText_StartCaptionScroll( void *pSelf );
void GCacheText_StopCaptionScroll( void *pSelf );
void GCacheText_PauseCaptionScroll( void *pSelf );
void GCacheText_RestartCaptionScroll( void *pSelf );
void GCacheText_SetCaptionScrollStatus( void *pSelf, unsigned char ucStatus );
unsigned char GCacheText_GetCaptionScrollStatus( void *pSelf );
short GCacheText_IsCaptionOutOfBounds( void *pSelf );
void GCacheText_SetCaptionScrollDelayTime( void *pSelf, unsigned long ulTime );
unsigned long GCacheText_GetCaptionScrollDelayTime( void *pSelf );
void GCacheText_SetCaptionScrollRefreshTime( void *pSelf, unsigned long ulTime );
unsigned long GCacheText_GetCaptionScrollRefreshTime( void *pSelf );
void GCacheText_SetCaptionScrollMovementValue( void *pSelf, unsigned short usMovementValue );
unsigned short  GCacheText_GetCaptionScrollMovementValue( void *pSelf );
void GCacheText_SetCaptionScrollStartPosition( void *pSelf, unsigned char ucStartPosition );
unsigned char GCacheText_GetCaptionScrollStartPosition( void *pSelf );
void GCacheText_SetCaptionScrollPosition( void *pSelf, long lPosition );
long GCacheText_GetCaptionScrollPosition( void *pSelf );
void GCacheText_UpdateScroll( void *pSelf );
short GCacheText_IsCaptionScrollFinish( void *pSelf );
void GCacheText_SetCaptionScrollEnable( void *pSelf, unsigned char ucEnable );
unsigned char GCacheText_GetCaptionScrollEnable( void *pSelf );

/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GCacheText_GetType						GControl_GetType
#define GCacheText_GetID						GControl_GetID
#define GCacheText_GetXPosition					GControl_GetXPosition
#define GCacheText_GetYPosition					GControl_GetYPosition
#define GCacheText_GetPosition					GControl_GetPosition
#define GCacheText_GetWidth						GControl_GetWidth
#define GCacheText_GetHeight					GControl_GetHeight
#define GCacheText_GetSize						GControl_GetSize
#define GCacheText_SetBounds					GControl_SetBounds
#define GCacheText_GetBounds					GControl_GetBounds
#define GCacheText_CalcClientRect				GControl_CalcClientRect
#define GCacheText_GetClientRect				GControl_GetClientRect
#define GCacheText_ClientToScreen				GControl_ClientToScreen
#define GCacheText_GetStyle						GControl_GetStyle
#define GCacheText_SetVisibleStatus				GControl_SetVisibleStatus
#define GCacheText_GetVisibleStatus				GControl_GetVisibleStatus
#define GCacheText_SetEnableStatus				GControl_SetEnableStatus
#define GCacheText_GetEnableStatus				GControl_GetEnableStatus
#define GCacheText_SetConsumableStatus			GControl_SetConsumableStatus
#define GCacheText_GetConsumableStatus			GControl_GetConsumableStatus
#define GCacheText_SetCaptionStatus				GControl_SetCaptionStatus
#define GCacheText_GetCaptionStatus				GControl_GetCaptionStatus
#define GCacheText_SetFocusStatus				GControl_SetFocusStatus
#define GCacheText_GetFocusStatus				GControl_GetFocusStatus
#define GCacheText_SetStyleStatus				GControl_SetStyleStatus
#define GCacheText_GetStyleStatus				GControl_GetStyleStatus
#define GCacheText_SetParent					GControl_SetParent
#define GCacheText_GetParent					GControl_GetParent
#define GCacheText_SetFocusInformation			GControl_SetFocusInformation
#define GCacheText_GetFocusInformation			GControl_GetFocusInformation
/*#define GCacheText_Create						GControl_Create*/
/*#define GCacheText_Delete						GControl_Delete*/
#define GCacheText_Paint						GControl_Paint
#define GCacheText_OnDraw						GControl_OnDraw
#define GCacheText_OnNcDraw						GControl_OnNcDraw
#define GCacheText_AddRefreshRect				GControl_AddRefreshRect
#define GCacheText_MouseMove					GControl_MouseMove
#define GCacheText_OnMouseMove					GControl_OnMouseMove
#define GCacheText_OnNcMouseMove				GControl_OnNcMouseMove
#define GCacheText_LButtonPress					GControl_LButtonPress
#define GCacheText_OnNcLButtonPress				GControl_OnNcLButtonPress
#define GCacheText_LButtonRelease				GControl_LButtonRelease
#define GCacheText_OnNcLButtonRelease			GControl_OnNcLButtonRelease
#define GCacheText_RButtonPress					GControl_RButtonPress
#define GCacheText_OnRButtonPress				GControl_OnRButtonPress
#define GCacheText_OnNcRButtonPress				GControl_OnNcRButtonPress
#define GCacheText_RButtonRelease				GControl_RButtonRelease
#define GCacheText_OnRButtonRelease				GControl_OnRButtonRelease
#define GCacheText_OnNcRButtonRelease			GControl_OnNcRButtonRelease
#define GCacheText_OnLButtonPress				GControl_OnLButtonPress
#define GCacheText_OnLButtonRelease				GControl_OnLButtonRelease
#define GCacheText_KeyPress						GControl_KeyPress
#define GCacheText_KeyRelease					GControl_KeyRelease
#define GCacheText_SetFocus						GControl_SetFocus
#define GCacheText_KillFocus					GControl_KillFocus
/*#define GCacheText_Timer						GControl_Timer*/
#define GCacheText_User							GControl_User
#define GCacheText_Char							GControl_Char
#define GCacheText_Close						GControl_Close
#define GCacheText_DeleteChild					GControl_DeleteChild
#define GCacheText_ClientToScreen				GControl_ClientToScreen
#define GCacheText_SetMemorySpace				GControl_SetMemorySpace
#define GCacheText_GetMemorySpace				GControl_GetMemorySpace
/*#define GCacheText_CallBackMessage				GControl_CallBackMessage*/
#define GCacheText_SetDrawForceStatus 			GControl_SetDrawForceStatus
#define GCacheText_GetDrawForceStatus 			GControl_GetDrawForceStatus
#define GCacheText_SetRedrawStatus 				GControl_SetRedrawStatus
#define GCacheText_GetRedrawStatus 				GControl_GetRedrawStatus
#define GCacheText_ClearDrawStatus 				GControl_ClearDrawStatus
#define GCacheText_AddDirtyRect 				GControl_AddDirtyRect
#define GCacheText_SetPrevTimerObject 			GControl_SetPrevTimerObject
#define GCacheText_GetPrevTimerObject 			GControl_GetPrevTimerObject
#define GCacheText_SetNextTimerObject 			GControl_SetNextTimerObject
#define GCacheText_GetNextTimerObject 			GControl_GetNextTimerObject
#define GCacheText_SetPrevBlinkControl 			GControl_SetPrevBlinkControl
#define GCacheText_GetPrevBlinkControl 			GControl_GetPrevBlinkControl
#define GCacheText_SetNextBlinkControl 			GControl_SetNextBlinkControl
#define GCacheText_GetNextBlinkControl 			GControl_GetNextBlinkControl
#define GCacheText_SetBlinkStatus 				GControl_SetBlinkStatus
#define GCacheText_GetBlinkStatus 				GControl_GetBlinkStatus
#define GCacheText_SetBlinkEnableStatus 		GControl_SetBlinkEnableStatus
#define GCacheText_GetBlinkEnableStatus 		GControl_GetBlinkEnableStatus
#define GCacheText_StartCaptionBlink 			GControl_StartCaptionBlink
#define GCacheText_StopCaptionBlink 			GControl_StopCaptionBlink
#define GCacheText_SetBlinkType 				GControl_SetBlinkType
#define GCacheText_GetBlinkType 				GControl_GetBlinkType
/*#define GCacheText_SetPrevScrollControl 		GControl_SetPrevScrollControl*/
/*#define GCacheText_GetPrevScrollControl 		GControl_GetPrevScrollControl*/
/*#define GCacheText_SetNextScrollControl 		GControl_SetNextScrollControl*/
/*#define GCacheText_GetNextScrollControl 		GControl_GetNextScrollControl*/
/*#define GCacheText_StartCaptionScroll 			GControl_StartCaptionScroll*/
/*#define GCacheText_StopCaptionScroll 			GControl_StopCaptionScroll*/
/*#define GCacheText_PauseCaptionScroll 			GControl_PauseCaptionScroll*/
/*#define GCacheText_RestartCaptionScroll 		GControl_RestartCaptionScroll*/
/*#define GCacheText_SetCaptionScrollStatus 		GControl_SetCaptionScrollStatus*/
/*#define GCacheText_GetCaptionScrollStatus 		GControl_GetCaptionScrollStatus*/

/*#define GCacheText_SetCaptionScrollDelayTime 	GControl_SetCaptionScrollDelayTime*/
/*#define GCacheText_GetCaptionScrollDelayTime 	GControl_GetCaptionScrollDelayTime*/
/*#define GCacheText_SetCaptionScrollRefreshTime 	GControl_SetCaptionScrollRefreshTime*/
/*#define GCacheText_GetCaptionScrollRefreshTime 	GControl_GetCaptionScrollRefreshTime*/
/*#define GCacheText_SetCaptionScrollMovementValue GControl_SetCaptionScrollMovementValue*/
/*#define GCacheText_GetCaptionScrollMovementValue GControl_GetCaptionScrollMovementValue*/
/*#define GCacheText_SetCaptionScrollStartPosition GControl_SetCaptionScrollStartPosition*/
/*#define GCacheText_GetCaptionScrollStartPosition GControl_GetCaptionScrollStartPosition*/
/*#define GCacheText_SetCaptionScrollPosition 	GControl_SetCaptionScrollPosition*/
/*#define GCacheText_GetCaptionScrollPosition 	GControl_GetCaptionScrollPosition*/
/*#define GCacheText_UpdateScroll 				GControl_UpdateScroll*/

/*#define GCacheText_SetCaptionScrollEnable 		GControl_SetCaptionScrollEnable*/
/*#define GCacheText_GetCaptionScrollEnable 		GControl_GetCaptionScrollEnable*/
#define GCacheText_AddDirtyRectLayer			GControl_AddDirtyRectLayer			
#define GCacheText_SetDrawForceStatusLayer			GControl_SetDrawForceStatusLayer
#define GCacheText_GetDrawForceStatusLayer			GControl_GetDrawForceStatusLayer
#define GCacheText_SetRedrawStatusLayer			GControl_SetRedrawStatusLayer
#define GCacheText_GetRedrawStatusLayer			GControl_GetRedrawStatusLayer
#define GCacheText_SetLayerID						GControl_SetLayerID
#define GCacheText_GetLayerID						GControl_GetLayerID
#define GCacheText_HoldImageData					GControl_HoldImageData
#define GCacheText_GetImageData					GControl_GetImageData
#define GCacheText_CleanImageData					GControl_CleanImageData
#define GCacheText_Active							GControl_Active
#define GCacheText_OnActive						GControl_OnActive
#define GCacheText_SetActiveStatus					GControl_SetActiveStatus
#define GCacheText_GetActiveStatus					GControl_GetActiveStatus

#define GCacheText_OnCreate						GControl_OnCreate
#define GCacheText_PreDelete						GControl_PreDelete
#define GCacheText_PreKeyPress						GControl_PreKeyPress
#define GCacheText_PreKeyRelease					GControl_PreKeyRelease
#define GCacheText_OnUser							GControl_OnUser
/*#define GCacheText_PrePress						GControl_PrePress*/
#define GCacheText_PreRelease						GControl_PreRelease
#define GCacheText_PrePaint							GControl_PrePaint
#define GCacheText_OnTimer							GControl_OnTimer

/*#define GCacheText_IsCaptionScrollFinish GControl_IsCaptionScrollFinish*/
/*#define GCacheText_IsCaptionOutOfBounds GControl_IsCaptionOutOfBounds*/
#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GCacheText_SetActiveCoordinate				GControl_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
/* GUIデータベース対応 >> */
#define	GCacheText_OnUpdateDB						GControl_OnUpdateDB
/* GUIデータベース対応 << */

#define GCacheText_IsMousePointInBounds				GControl_IsMousePointInBounds
#define GCacheText_PrePress							GControl_PrePress
/*#define GCacheText_DrawControl						GControl_DrawControl */

#if		(_USE_OUTPUT_SELECT_ != 0)
#define	GCacheText_SetOutputSelect					GControl_SetOutputSelect
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
#ifdef __cplusplus
};
#endif

#endif /* _GCACHETEXT_H_ */
