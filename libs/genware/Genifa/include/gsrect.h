#ifndef _GSRECT_H_
#define _GSRECT_H_
#include <genifa.h>
#include <gwin.h>
#include <gshape.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GSRect GSRect;

typedef struct GSRect_VMT{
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
}GSRect_VMT;

GDefClass( GSRect, GShape )
GDefEnd

GSRect *GWNewGSRect( void );	/*  ILC 引数がない場合の宣言修正; */
const GSRect_VMT *GWGetGSRectVMT( void );	/*  ILC 引数がない場合の宣言修正; */
short GWInitGSRect( GSRect* pSelf );
long GSRect_MessageProcedure( void*  pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GSRect_CallBackMessageProcedure( void*  pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
void GSRect_OnDraw(  void* pSelf, GWDC *pDC );

/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GSRect_GetType						GShape_GetType
#define GSRect_GetID						GShape_GetID
#define GSRect_GetXPosition					GShape_GetXPosition
#define GSRect_GetYPosition					GShape_GetYPosition
#define GSRect_GetPosition					GShape_GetPosition
#define GSRect_GetWidth						GShape_GetWidth
#define GSRect_GetHeight					GShape_GetHeight
#define GSRect_GetSize						GShape_GetSize
#define GSRect_SetBounds					GShape_SetBounds
#define GSRect_GetBounds					GShape_GetBounds
#define GSRect_CalcClientRect				GShape_CalcClientRect
#define GSRect_GetClientRect				GShape_GetClientRect
#define GSRect_ClientToScreen				GShape_ClientToScreen
#define GSRect_GetStyle						GShape_GetStyle
#define GSRect_SetVisibleStatus				GShape_SetVisibleStatus
#define GSRect_GetVisibleStatus				GShape_GetVisibleStatus
#define GSRect_SetEnableStatus				GShape_SetEnableStatus
#define GSRect_GetEnableStatus				GShape_GetEnableStatus
#define GSRect_SetConsumableStatus			GShape_SetConsumableStatus
#define GSRect_GetConsumableStatus			GShape_GetConsumableStatus
#define GSRect_SetCaptionStatus				GShape_SetCaptionStatus
#define GSRect_GetCaptionStatus				GShape_GetCaptionStatus
#define GSRect_SetFocusStatus				GShape_SetFocusStatus
#define GSRect_GetFocusStatus				GShape_GetFocusStatus
#define GSRect_SetStyleStatus				GShape_SetStyleStatus
#define GSRect_GetStyleStatus				GShape_GetStyleStatus
#define GSRect_SetParent					GShape_SetParent
#define GSRect_GetParent					GShape_GetParent
#define GSRect_SetFocusInformation			GShape_SetFocusInformation
#define GSRect_GetFocusInformation			GShape_GetFocusInformation
#define GSRect_Create						GShape_Create
#define GSRect_Delete						GShape_Delete
#define GSRect_ImportProperty				GShape_ImportProperty
#define GSRect_ExportProperty				GShape_ExportProperty
#define GSRect_Paint						GShape_Paint
#define GSRect_OnNcDraw						GShape_OnNcDraw
#define GSRect_AddRefreshRect				GShape_AddRefreshRect
#define GSRect_MouseMove					GShape_MouseMove
#define GSRect_OnMouseMove					GShape_OnMouseMove
#define GSRect_OnNcMouseMove				GShape_OnNcMouseMove
#define GSRect_LButtonPress					GShape_LButtonPress
#define GSRect_OnLButtonPress				GShape_OnLButtonPress
#define GSRect_OnNcLButtonPress				GShape_OnNcLButtonPress
#define GSRect_LButtonRelease				GShape_LButtonRelease
#define GSRect_OnLButtonRelease				GShape_OnLButtonRelease
#define GSRect_OnNcLButtonRelease			GShape_OnNcLButtonRelease
#define GSRect_RButtonPress					GShape_RButtonPress
#define GSRect_OnRButtonPress				GShape_OnRButtonPress
#define GSRect_OnNcRButtonPress				GShape_OnNcRButtonPress
#define GSRect_RButtonRelease				GShape_RButtonRelease
#define GSRect_OnRButtonRelease				GShape_OnRButtonRelease
#define GSRect_OnNcRButtonRelease			GShape_OnNcRButtonRelease
#define GSRect_KeyPress						GShape_KeyPress
#define GSRect_KeyRelease					GShape_KeyRelease
#define GSRect_SetFocus						GShape_SetFocus
#define GSRect_KillFocus					GShape_KillFocus
#define GSRect_Timer						GShape_Timer
#define GSRect_User							GShape_User
#define GSRect_Char							GShape_Char
#define GSRect_Close						GShape_Close
#define GSRect_DeleteChild					GShape_DeleteChild
#define GSRect_SetMemorySpace				GShape_SetMemorySpace
#define GSRect_GetMemorySpace				GShape_GetMemorySpace
#define GSRect_ClientToScreen				GShape_ClientToScreen
#define GSRect_SetPenColor					GShape_SetPenColor
#define GSRect_GetPenColor					GShape_GetPenColor
#define GSRect_SetPenDash					GShape_SetPenDash
#define GSRect_GetPenDash					GShape_GetPenDash
#define GSRect_SetPenSize					GShape_SetPenSize
#define GSRect_GetPenSize					GShape_GetPenSize
#define GSRect_SetBrush						GShape_SetBrush
#define GSRect_GetBrush						GShape_GetBrush
#define GSRect_SetDrawAttribute				GShape_SetDrawAttribute
#define GSRect_SetDrawForceStatus			GShape_SetDrawForceStatus
#define GSRect_GetDrawForceStatus			GShape_GetDrawForceStatus
#define GSRect_SetRedrawStatus				GShape_SetRedrawStatus
#define GSRect_GetRedrawStatus				GShape_GetRedrawStatus
#define GSRect_ClearDrawStatus				GShape_ClearDrawStatus
#define GSRect_AddDirtyRect					GShape_AddDirtyRect
#define GSRect_SetPrevTimerObject			GShape_SetPrevTimerObject
#define GSRect_GetPrevTimerObject			GShape_GetPrevTimerObject
#define GSRect_SetNextTimerObject			GShape_SetNextTimerObject
#define GSRect_GetNextTimerObject			GShape_GetNextTimerObject

#define GSRect_AddDirtyRectLayer			GShape_AddDirtyRectLayer			
#define GSRect_SetDrawForceStatusLayer		GShape_SetDrawForceStatusLayer
#define GSRect_GetDrawForceStatusLayer		GShape_GetDrawForceStatusLayer
#define GSRect_SetRedrawStatusLayer			GShape_SetRedrawStatusLayer
#define GSRect_GetRedrawStatusLayer			GShape_GetRedrawStatusLayer
#define GSRect_SetLayerID					GShape_SetLayerID
#define GSRect_GetLayerID					GShape_GetLayerID
#define GSRect_HoldImageData				GShape_HoldImageData
#define GSRect_GetImageData					GShape_GetImageData
#define GSRect_CleanImageData				GShape_CleanImageData
#define GSRect_Active						GShape_Active
#define GSRect_OnActive						GShape_OnActive
#define GSRect_SetActiveStatus				GShape_SetActiveStatus
#define GSRect_GetActiveStatus				GShape_GetActiveStatus

#define GSRect_OnCreate						GShape_OnCreate
#define GSRect_PreDelete					GShape_PreDelete
#define GSRect_PreKeyPress					GShape_PreKeyPress
#define GSRect_PreKeyRelease				GShape_PreKeyRelease
#define GSRect_OnUser						GShape_OnUser
#define GSRect_PrePress						GShape_PrePress
#define GSRect_PreRelease					GShape_PreRelease
#define GSRect_PrePaint						GShape_PrePaint
#define GSRect_OnTimer						GShape_OnTimer

#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GSRect_SetActiveCoordinate		GShape_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

/* GUIデータベース対応 >> */
#define	GSRect_OnUpdateDB					GShape_OnUpdateDB
/* GUIデータベース対応 << */

#define GSRect_IsMousePointInBounds			GShape_IsMousePointInBounds

#if		(_USE_OUTPUT_SELECT_ != 0)
#define	GSRect_SetOutputSelect				GShape_SetOutputSelect
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

#ifdef __cplusplus
};
#endif

#endif /* _GSRECT_H_ */
