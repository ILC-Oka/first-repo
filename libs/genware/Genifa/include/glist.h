#ifndef _GList_H_
#define _GList_H_
#include <genifa.h>
#include <gwin.h>
#include "gcontrol.h"
#include "gscrollbarex.h"
#include "gstringlist.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GList GList;

typedef struct GList_VMT{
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

	/* GListのメソッド */
#ifndef __GDELETE_PROP_BORDER__
	void (*SetBorderID)( void* pSelf, unsigned short usID );
	unsigned short (*GetBorderID)( void* pSelf );
#endif/* __GDELETE_PROP_BORDER__ */
	void (*SetNormalColor)( void* pSelf, GColor gcColor );
	GColor (*GetNormalColor)( void* pSelf );
#ifndef __GDELETE_PROP_FOCUS__
	void (*SetFocusColor)( void* pSelf, GColor gcColor );
	GColor (*GetFocusColor)( void* pSelf );
#endif/* __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_ENABLE__
	void (*SetDisableColor)( void* pSelf, GColor gcColor );
	GColor (*GetDisableColor)( void* pSelf );
#endif/* __GDELETE_PROP_ENABLE__ */
	void (*SetScrollBarColor)( void* pSelf, GColor gcColor );
	GColor (*GetScrollBarColor)( void* pSelf );
	void (*SetScrollButtonColor)( void* pSelf, GColor gcColor );
	GColor (*GetScrollButtonColor)( void* pSelf );
	void (*SetScrollBarWidth)( void* pSelf, unsigned char ucScrollBarWidth );
	unsigned char (*GetScrollBarWidth)( void* pSelf );
	void (*SetSelectBarColor)( void* pSelf, GColor gcColor );
	GColor (*GetSelectBarColor)( void* pSelf );
	void (*SetFontID)( void* pSelf, unsigned short usID );
	unsigned short (*GetFontID)( void* pSelf );
	void (*SetCaption)( void* pSelf, GCaption *pCaption  );
	GCaption *(*GetCaption)( void* pSelf );
	short (*CheckBorder)( void* pSelf );
	GColor (*CheckStyle)( void* pSelf );

	short (*AddString)( void* pSelf, GTCHAR *pszString );
	short (*InsertString)( void* pSelf, short nIndex, GTCHAR *pszString );
	short (*RemoveString)( void* pSelf, short nIndex );
	short (*GetString)( void* pSelf, short nIndex, GTCHAR *pszString, short nLength );
	void (*RemoveAllStrings)( void* pSelf );
	short (*SetCurrentSelect)( void* pSelf, long nSel );
	long (*GetCurrentSelect)( void* pSelf );
	void (*GetScrollBarRect)( void* pSelf, GRect *pInside, GRect *pBar );
	void (*GetListStringRect)( void* pSelf, GRect *pInside, GRect *pListStringRect );
	void (*DrawScrollBar)( void* pSelf, GWDC *pDC );
	void (*DrawSelectBar)( void* pSelf, GWDC *pDC, GRect *pInside );
	void (*DrawListString)( void* pSelf, GWDC *pDC, GRect *grInside );
	long (*GetListStringLine)( void* pSelf, GPoint *pPoint );
	long (*GetDispLines)( void * pSelf );
	void (*SetMaxListLines)( void *pSelf, unsigned short usMaxListLines );
	unsigned short (*GetMaxListLines)( void *pSelf );
	void (*SetVisibleScrollBarStatus)( void * pSelf, short fStatus );
	short (*GetVisibleScrollBarStatus)( void * pSelf );
	void (*SetEnableScrollBarStatus)( void * pSelf, short fStatus );
	short (*GetEnableScrollBarStatus)( void * pSelf );
	GScrollBar* (*GetScrollBar)( void * pSelf );
	void (*SetTopLine)( void * pSelf, long lPosition );
	long (*GetTopLine)( void * pSelf );
	short (*GetLineCount)( void *pSelf );
}GList_VMT;

GDefClass( GList, GControl )
	GCaption gcCaption;						/* キャプション				*/
	unsigned short usFontID;				/* フォント					*/
#ifndef __GDELETE_PROP_BORDER__
	unsigned short usBorderID;				/* 立体枠					*/
#endif/* __GDELETE_PROP_BORDER__ */
	GColor gcNormalColor;					/* 塗潰し色					*/
#ifndef __GDELETE_PROP_FOCUS__
	GColor gcFocusColor;					/* 塗潰し色					*/
#endif/* __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_ENABLE__
	GColor gcDisableColor;					/* 塗潰し色					*/
#endif/* __GDELETE_PROP_ENABLE__ */
	GColor gcScrollBarColor;				/* スクロールバーの色		*/
	GColor gcScrollButtonColor;				/* スクロールボタンの色		*/
	GColor gcSelectBarColor;				/* 選択バーの色				*/
	GStringList lstString;					/* 文字列リスト				*/
	long lSelect;							/* 選択行					*/
	GScrollBarEx sbScrollEx;				/* 拡張スクロールバー		*/
	GColor	gcSelectStringColor;			/* 選択行文字色				*/
	unsigned short usMaxListLines;			/* 最大行数					*/
	unsigned char ucScrollBarWidth;			/* スクロールバーの幅		*/
	unsigned char ucSelectPart;
GDefEnd

GList *GWNewGList( void );	/*  ILC 引数がない場合の宣言修正; */
const GList_VMT *GWGetGListVMT( void );	/*  ILC 引数がない場合の宣言修正; */
short GWInitGList( GList* pSelf );
long GList_MessageProcedure( void*  pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GList_CallBackMessageProcedure( void*  pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
short GList_ImportProperty( void* pSelf, const GBaseWindowProperty *pImport );
void GList_ExportProperty( void* pSelf, GBaseWindowProperty *pExport );
void GList_Delete( void *pSelf );
long GList_OnLButtonPress(  void* pSelf, unsigned long ulStatus, GPoint gptPoint );
void GList_OnLButtonRelease(  void* pSelf, unsigned long ulStatus, GPoint gptPoint );
long GList_KeyPress(  void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );

void GList_SetBorderID( void* pSelf, unsigned short usID );
unsigned short GList_GetBorderID( void* pSelf );
void GList_SetNormalColor( void* pSelf, GColor gcColor );
GColor GList_GetNormalColor( void* pSelf );
void GList_SetFocusColor( void* pSelf, GColor gcColor );
GColor GList_GetFocusColor( void* pSelf );
void GList_SetDisableColor( void* pSelf, GColor gcColor );
GColor GList_GetDisableColor( void* pSelf );
void GList_SetScrollBarColor( void* pSelf, GColor gcColor );
GColor GList_GetScrollBarColor( void* pSelf );
void GList_SetScrollButtonColor( void* pSelf, GColor gcColor );
GColor GList_GetScrollButtonColor( void* pSelf );
void GList_SetScrollBarWidth( void* pSelf, unsigned char ucScrollBarWidth );
unsigned char GList_GetScrollBarWidth( void* pSelf );
void GList_SetSelectBarColor( void* pSelf, GColor gcColor );
GColor GList_GetSelectBarColor( void* pSelf );
void GList_SetFontID(  void* pSelf,unsigned short usID );
unsigned short GList_GetFontID( void* pSelf );
void GList_SetCaption(  void* pSelf,GCaption *pCaption  );
GCaption *GList_GetCaption( void* pSelf );
short GList_CheckBorder( void* pSelf );
GColor GList_CheckStyle( void* pSelf );
short GList_AddString( void* pSelf, GTCHAR *pszString );
short GList_InsertString( void* pSelf, short nIndex, GTCHAR *pszString );
short GList_RemoveString( void* pSelf, short nIndex );
short GList_GetString( void* pSelf, short nIndex, GTCHAR *pszString, short nLength );
void GList_RemoveAllStrings( void* pSelf);
short GList_SetCurrentSelect(  void* pSelf, long lSelect );
long GList_GetCurrentSelect(  void* pSelf );
void GList_GetScrollBarRect(  void* pSelf, GRect *pBounds, GRect *pBar );
void GList_GetListStringRect(  void* pSelf, GRect *pBounds, GRect *pListStringRect );
void GList_DrawScrollBar(  void* pSelf, GWDC *pDC );
void GList_DrawSelectBar(  void* pSelf, GWDC *pDC, GRect *pInside );
void GList_DrawListString(  void* pSelf,GWDC *pDC, GRect *pInside );
long GList_GetListStringLine(  void* pSelf, GPoint *pPoint );
long GList_GetDispLines( void * pSelf );
void GList_SetMaxListLines( void *pSelf, unsigned short usMaxListLines );
unsigned short GList_GetMaxListLines( void *pSelf );
void GList_SetVisibleScrollBarStatus( void * pSelf, short fStatus );
short GList_GetVisibleScrollBarStatus( void * pSelf );
void GList_SetEnableScrollBarStatus( void * pSelf, short fStatus );
short GList_GetEnableScrollBarStatus( void * pSelf );
GScrollBar* GList_GetScrollBar( void * pSelf );
void GList_SetTopLine( void * pSelf, long lPosition );
long GList_GetTopLine( void * pSelf );
short GList_GetLineCount( void *pSelf );
void GList_SetBounds( void* pSelf, GRect *pBounds );
void GList_SetSelectStringColor( void *pSelf, GColor gcColor );	/* 選択行文字色設定 */
GColor GList_GetSelectStringColor( void *pSelf );				/* 選択行文字色取得 */
void GList_DrawControl(  void * pSelf, GWDC *pDC );

#if		(_USE_MULTI_COORDINATE_ != 0)
short GList_SetActiveCoordinate(void *pSelf, short nActive);
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GList_GetType						GControl_GetType
#define GList_GetID							GControl_GetID
#define GList_GetXPosition					GControl_GetXPosition
#define GList_GetYPosition					GControl_GetYPosition
#define GList_GetPosition					GControl_GetPosition
#define GList_GetWidth						GControl_GetWidth
#define GList_GetHeight						GControl_GetHeight
#define GList_GetSize						GControl_GetSize
#define GList_GetBounds						GControl_GetBounds
#define GList_CalcClientRect				GControl_CalcClientRect
#define GList_GetClientRect					GControl_GetClientRect
#define GList_ClientToScreen				GControl_ClientToScreen
#define GList_GetStyle						GControl_GetStyle
#define GList_SetVisibleStatus				GControl_SetVisibleStatus
#define GList_GetVisibleStatus				GControl_GetVisibleStatus
#define GList_SetEnableStatus				GControl_SetEnableStatus
#define GList_GetEnableStatus				GControl_GetEnableStatus
#define GList_SetConsumableStatus			GControl_SetConsumableStatus
#define GList_GetConsumableStatus			GControl_GetConsumableStatus
#define GList_SetCaptionStatus				GControl_SetCaptionStatus
#define GList_GetCaptionStatus				GControl_GetCaptionStatus
#define GList_SetFocusStatus				GControl_SetFocusStatus
#define GList_GetFocusStatus				GControl_GetFocusStatus
#define GList_SetStyleStatus				GControl_SetStyleStatus
#define GList_GetStyleStatus				GControl_GetStyleStatus
#define GList_SetParent						GControl_SetParent
#define GList_GetParent						GControl_GetParent
#define GList_SetFocusInformation			GControl_SetFocusInformation
#define GList_GetFocusInformation			GControl_GetFocusInformation
#define GList_Create						GControl_Create
#define GList_Paint							GControl_Paint
#define GList_OnDraw						GControl_OnDraw
#define GList_OnNcDraw						GControl_OnNcDraw
#define GList_AddRefreshRect				GControl_AddRefreshRect
#define GList_MouseMove						GControl_MouseMove
#define GList_OnMouseMove					GControl_OnMouseMove
#define GList_OnNcMouseMove					GControl_OnNcMouseMove
#define GList_LButtonPress					GControl_LButtonPress
#define GList_OnNcLButtonPress				GControl_OnNcLButtonPress
#define GList_LButtonRelease				GControl_LButtonRelease
#define GList_OnNcLButtonRelease			GControl_OnNcLButtonRelease
#define GList_RButtonPress					GControl_RButtonPress
#define GList_OnRButtonPress				GControl_OnRButtonPress
#define GList_OnNcRButtonPress				GControl_OnNcRButtonPress
#define GList_RButtonRelease				GControl_RButtonRelease
#define GList_OnRButtonRelease				GControl_OnRButtonRelease
#define GList_OnNcRButtonRelease			GControl_OnNcRButtonRelease
#define GList_KeyRelease					GControl_KeyRelease
#define GList_SetFocus						GControl_SetFocus
#define GList_KillFocus						GControl_KillFocus
#define GList_Timer							GControl_Timer
#define GList_User							GControl_User
#define GList_Char							GControl_Char
#define GList_Close							GControl_Close
#define GList_DeleteChild					GControl_DeleteChild
#define GList_ClientToScreen				GControl_ClientToScreen
#define GList_SetMemorySpace				GControl_SetMemorySpace
#define GList_GetMemorySpace				GControl_GetMemorySpace
#define GList_CallBackMessage				GControl_CallBackMessage
#define GList_SetDrawForceStatus			GControl_SetDrawForceStatus
#define GList_GetDrawForceStatus			GControl_GetDrawForceStatus
#define GList_SetRedrawStatus				GControl_SetRedrawStatus
#define GList_GetRedrawStatus				GControl_GetRedrawStatus
#define GList_ClearDrawStatus				GControl_ClearDrawStatus
#define GList_AddDirtyRect					GControl_AddDirtyRect
#define GList_SetPrevTimerObject			GControl_SetPrevTimerObject
#define GList_GetPrevTimerObject			GControl_GetPrevTimerObject
#define GList_SetNextTimerObject			GControl_SetNextTimerObject
#define GList_GetNextTimerObject			GControl_GetNextTimerObject
#define GList_SetPrevBlinkControl			GControl_SetPrevBlinkControl
#define GList_GetPrevBlinkControl			GControl_GetPrevBlinkControl
#define GList_SetNextBlinkControl			GControl_SetNextBlinkControl
#define GList_GetNextBlinkControl			GControl_GetNextBlinkControl
#define GList_SetBlinkStatus				GControl_SetBlinkStatus
#define GList_GetBlinkStatus				GControl_GetBlinkStatus
#define GList_SetBlinkEnableStatus			GControl_SetBlinkEnableStatus
#define GList_GetBlinkEnableStatus			GControl_GetBlinkEnableStatus
#define GList_StartCaptionBlink				GControl_StartCaptionBlink
#define GList_StopCaptionBlink				GControl_StopCaptionBlink
#define GList_SetBlinkType					GControl_SetBlinkType
#define GList_GetBlinkType					GControl_GetBlinkType
#define GList_SetPrevScrollControl			GControl_SetPrevScrollControl
#define GList_GetPrevScrollControl			GControl_GetPrevScrollControl
#define GList_SetNextScrollControl			GControl_SetNextScrollControl
#define GList_GetNextScrollControl			GControl_GetNextScrollControl
#define GList_StartCaptionScroll			GControl_StartCaptionScroll
#define GList_StopCaptionScroll				GControl_StopCaptionScroll
#define GList_PauseCaptionScroll			GControl_PauseCaptionScroll
#define GList_RestartCaptionScroll			GControl_RestartCaptionScroll
#define GList_SetCaptionScrollStatus		GControl_SetCaptionScrollStatus
#define GList_GetCaptionScrollStatus		GControl_GetCaptionScrollStatus
#define GList_IsCaptionOutOfBounds			GControl_IsCaptionOutOfBounds
#define GList_SetCaptionScrollDelayTime		GControl_SetCaptionScrollDelayTime
#define GList_GetCaptionScrollDelayTime		GControl_GetCaptionScrollDelayTime
#define GList_SetCaptionScrollRefreshTime	GControl_SetCaptionScrollRefreshTime
#define GList_GetCaptionScrollRefreshTime	GControl_GetCaptionScrollRefreshTime
#define GList_SetCaptionScrollMovementValue	GControl_SetCaptionScrollMovementValue
#define GList_GetCaptionScrollMovementValue	GControl_GetCaptionScrollMovementValue
#define GList_SetCaptionScrollStartPosition	GControl_SetCaptionScrollStartPosition
#define GList_GetCaptionScrollStartPosition	GControl_GetCaptionScrollStartPosition
#define GList_SetCaptionScrollPosition		GControl_SetCaptionScrollPosition
#define GList_GetCaptionScrollPosition		GControl_GetCaptionScrollPosition
#define GList_UpdateScroll					GControl_UpdateScroll
#define GList_IsCaptionScrollFinish			GControl_IsCaptionScrollFinish
#define GList_SetCaptionScrollEnable		GControl_SetCaptionScrollEnable
#define GList_GetCaptionScrollEnable		GControl_GetCaptionScrollEnable
#define GList_AddDirtyRectLayer				GControl_AddDirtyRectLayer			
#define GList_SetDrawForceStatusLayer		GControl_SetDrawForceStatusLayer
#define	GList_GetDrawForceStatusLayer		GControl_GetDrawForceStatusLayer
#define GList_SetRedrawStatusLayer			GControl_SetRedrawStatusLayer
#define GList_GetRedrawStatusLayer			GControl_GetRedrawStatusLayer
#define GList_SetLayerID					GControl_SetLayerID
#define GList_GetLayerID					GControl_GetLayerID
#define GList_HoldImageData					GControl_HoldImageData
#define GList_GetImageData					GControl_GetImageData
#define GList_CleanImageData				GControl_CleanImageData
#define GList_Active						GControl_Active
#define GList_OnActive						GControl_OnActive
#define GList_SetActiveStatus				GControl_SetActiveStatus
#define GList_GetActiveStatus				GControl_GetActiveStatus

#define GList_OnCreate						GControl_OnCreate
#define GList_PreDelete						GControl_PreDelete
#define GList_PreKeyPress					GControl_PreKeyPress
#define GList_PreKeyRelease					GControl_PreKeyRelease
#define GList_OnUser						GControl_OnUser
#define GList_PrePress						GControl_PrePress
#define GList_PreRelease					GControl_PreRelease
#define GList_PrePaint						GControl_PrePaint
#define GList_OnTimer						GControl_OnTimer

#if		(_USE_MULTI_COORDINATE_ != 0)
/* #define	GList_SetActiveCoordinate		GControl_SetActiveCoordinate */
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
/* GUIデータベース対応 >> */
#define	GList_OnUpdateDB					GControl_OnUpdateDB
/* GUIデータベース対応 << */
#define GList_IsMousePointInBounds			GControl_IsMousePointInBounds

#if		(_USE_OUTPUT_SELECT_ != 0)
#define	GList_SetOutputSelect				GControl_SetOutputSelect
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

#ifdef __cplusplus
};
#endif

#endif /* _GList_H_ */
