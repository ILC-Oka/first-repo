#ifndef _GSOVAL_H_
#define _GSOVAL_H_
#include <genifa.h>
#include <gwin.h>
#include <gshape.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GSOval GSOval;

typedef struct GSOval_VMT{
	/* GShape	>> */
	/* GBaseWindow	>> */
	long (*MessageProcedure)( void*  pSelf, unsigned short usMessage, long lLParam, long lUParam );
	long (*CallBackMessageProcedure)( void*  pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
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
	void (*AddRefreshRect)( void *pSelf, GRect *pRefresh, short nErase );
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

	void (*SetPenColor)( void* pSelf, GColor gcColor );
	GColor (*GetPenColor)( void* pSelf );
	void (*SetPenDash)(  void* pSelf, unsigned short usPenDash );
	unsigned short (*GetPenDash)( void* pSelf );
	void (*SetPenSize)(  void* pSelf, unsigned short usPenSize );
	unsigned short (*GetPenSize)( void* pSelf );
	void (*SetBrush)(  void* pSelf, GBrush *pBrush );
	GBrush* (*GetBrush)( void* pSelf );
	void (*SetDrawAttribute)( void* pSelf, GWDC *pDC );
#if		(_USE_OUTPUT_SELECT_ != 0)
	short (*SetOutputSelect)(void *pSelf, short nOutput, short nEnable);
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
	/* GShape	<< */
}GSOval_VMT;

GDefClass( GSOval, GShape )
GDefEnd

GSOval *GWNewGSOval( void );	/*  ILC 引数がない場合の宣言修正; */
const GSOval_VMT *GWGetGSOvalVMT( void );	/*  ILC 引数がない場合の宣言修正; */
short GWInitGSOval( GSOval* pSelf );
long GSOval_MessageProcedure( void*  pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GSOval_CallBackMessageProcedure( void*  pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
void GSOval_OnDraw(  void* pSelf, GWDC *pDC );

/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GSOval_GetType						GShape_GetType
#define GSOval_GetID						GShape_GetID
#define GSOval_GetXPosition					GShape_GetXPosition
#define GSOval_GetYPosition					GShape_GetYPosition
#define GSOval_GetPosition					GShape_GetPosition
#define GSOval_GetWidth						GShape_GetWidth
#define GSOval_GetHeight					GShape_GetHeight
#define GSOval_GetSize						GShape_GetSize
#define GSOval_SetBounds					GShape_SetBounds
#define GSOval_GetBounds					GShape_GetBounds
#define GSOval_CalcClientRect				GShape_CalcClientRect
#define GSOval_GetClientRect				GShape_GetClientRect
#define GSOval_ClientToScreen				GShape_ClientToScreen
#define GSOval_GetStyle						GShape_GetStyle
#define GSOval_SetVisibleStatus				GShape_SetVisibleStatus
#define GSOval_GetVisibleStatus				GShape_GetVisibleStatus
#define GSOval_SetEnableStatus				GShape_SetEnableStatus
#define GSOval_GetEnableStatus				GShape_GetEnableStatus
#define GSOval_SetConsumableStatus			GShape_SetConsumableStatus
#define GSOval_GetConsumableStatus			GShape_GetConsumableStatus
#define GSOval_SetCaptionStatus				GShape_SetCaptionStatus
#define GSOval_GetCaptionStatus				GShape_GetCaptionStatus
#define GSOval_SetFocusStatus				GShape_SetFocusStatus
#define GSOval_GetFocusStatus				GShape_GetFocusStatus
#define GSOval_SetStyleStatus				GShape_SetStyleStatus
#define GSOval_GetStyleStatus				GShape_GetStyleStatus
#define GSOval_SetParent					GShape_SetParent
#define GSOval_GetParent					GShape_GetParent
#define GSOval_SetFocusInformation			GShape_SetFocusInformation
#define GSOval_GetFocusInformation			GShape_GetFocusInformation
#define GSOval_Create						GShape_Create
#define GSOval_Delete						GShape_Delete
#define GSOval_ImportProperty				GShape_ImportProperty
#define GSOval_ExportProperty				GShape_ExportProperty
#define GSOval_Paint						GShape_Paint
#define GSOval_OnNcDraw						GShape_OnNcDraw
#define GSOval_AddRefreshRect				GShape_AddRefreshRect
#define GSOval_MouseMove					GShape_MouseMove
#define GSOval_OnMouseMove					GShape_OnMouseMove
#define GSOval_OnNcMouseMove				GShape_OnNcMouseMove
#define GSOval_LButtonPress					GShape_LButtonPress
#define GSOval_OnLButtonPress				GShape_OnLButtonPress
#define GSOval_OnNcLButtonPress				GShape_OnNcLButtonPress
#define GSOval_LButtonRelease				GShape_LButtonRelease
#define GSOval_OnLButtonRelease				GShape_OnLButtonRelease
#define GSOval_OnNcLButtonRelease			GShape_OnNcLButtonRelease
#define GSOval_RButtonPress					GShape_RButtonPress
#define GSOval_OnRButtonPress				GShape_OnRButtonPress
#define GSOval_OnNcRButtonPress				GShape_OnNcRButtonPress
#define GSOval_RButtonRelease				GShape_RButtonRelease
#define GSOval_OnRButtonRelease				GShape_OnRButtonRelease
#define GSOval_OnNcRButtonRelease			GShape_OnNcRButtonRelease
#define GSOval_KeyPress						GShape_KeyPress
#define GSOval_KeyRelease					GShape_KeyRelease
#define GSOval_SetFocus						GShape_SetFocus
#define GSOval_KillFocus					GShape_KillFocus
#define GSOval_Timer						GShape_Timer
#define GSOval_User							GShape_User
#define GSOval_Char							GShape_Char
#define GSOval_Close						GShape_Close
#define GSOval_DeleteChild					GShape_DeleteChild
#define GSOval_SetMemorySpace				GShape_SetMemorySpace
#define GSOval_GetMemorySpace				GShape_GetMemorySpace
#define GSOval_ClientToScreen				GShape_ClientToScreen
#define GSOval_SetPenColor					GShape_SetPenColor
#define GSOval_GetPenColor					GShape_GetPenColor
#define GSOval_SetPenDash					GShape_SetPenDash
#define GSOval_GetPenDash					GShape_GetPenDash
#define GSOval_SetPenSize					GShape_SetPenSize
#define GSOval_GetPenSize					GShape_GetPenSize
#define GSOval_SetBrush						GShape_SetBrush
#define GSOval_GetBrush						GShape_GetBrush
#define GSOval_SetDrawAttribute				GShape_SetDrawAttribute
#define GSOval_SetDrawForceStatus			GShape_SetDrawForceStatus
#define GSOval_GetDrawForceStatus			GShape_GetDrawForceStatus
#define GSOval_SetRedrawStatus				GShape_SetRedrawStatus
#define GSOval_GetRedrawStatus				GShape_GetRedrawStatus
#define GSOval_ClearDrawStatus				GShape_ClearDrawStatus
#define GSOval_AddDirtyRect					GShape_AddDirtyRect
#define GSOval_SetPrevTimerObject			GShape_SetPrevTimerObject
#define GSOval_GetPrevTimerObject			GShape_GetPrevTimerObject
#define GSOval_SetNextTimerObject			GShape_SetNextTimerObject
#define GSOval_GetNextTimerObject			GShape_GetNextTimerObject
#define GSOval_AddDirtyRectLayer			GShape_AddDirtyRectLayer			
#define GSOval_SetDrawForceStatusLayer		GShape_SetDrawForceStatusLayer
#define GSOval_GetDrawForceStatusLayer		GShape_GetDrawForceStatusLayer
#define GSOval_SetRedrawStatusLayer			GShape_SetRedrawStatusLayer
#define GSOval_GetRedrawStatusLayer			GShape_GetRedrawStatusLayer
#define GSOval_SetLayerID					GShape_SetLayerID
#define GSOval_GetLayerID					GShape_GetLayerID
#define GSOval_HoldImageData				GShape_HoldImageData
#define GSOval_GetImageData					GShape_GetImageData
#define GSOval_CleanImageData				GShape_CleanImageData
#define GSOval_Active						GShape_Active
#define GSOval_OnActive						GShape_OnActive
#define GSOval_SetActiveStatus				GShape_SetActiveStatus
#define GSOval_GetActiveStatus				GShape_GetActiveStatus

#define GSOval_OnCreate						GShape_OnCreate
#define GSOval_PreDelete					GShape_PreDelete
#define GSOval_PreKeyPress					GShape_PreKeyPress
#define GSOval_PreKeyRelease				GShape_PreKeyRelease
#define GSOval_OnUser						GShape_OnUser
#define GSOval_PrePress						GShape_PrePress
#define GSOval_PreRelease					GShape_PreRelease
#define GSOval_PrePaint						GShape_PrePaint
#define GSOval_OnTimer						GShape_OnTimer

#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GSOval_SetActiveCoordinate		GShape_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	
/* GUIデータベース対応 >> */
#define	GSOval_OnUpdateDB				GShape_OnUpdateDB
/* GUIデータベース対応 << */

#define GSOval_IsMousePointInBounds		GShape_IsMousePointInBounds

#if		(_USE_OUTPUT_SELECT_ != 0)
#define	GSOval_SetOutputSelect				GShape_SetOutputSelect
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

#ifdef __cplusplus
};
#endif

#endif /* _GSOVAL_H_ */
