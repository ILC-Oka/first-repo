#ifndef _GSPOLY_H_
#define _GSPOLY_H_
#include <genifa.h>
#include <gwin.h>
#include <gshape.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GSPoly GSPoly;

typedef struct GSPoly_VMT{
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

	short (*SetPoly)( void* pSelf, GPoly *pPoly );
	GPoly *(*GetPoly)( void* pSelf );
}GSPoly_VMT;

GDefClass( GSPoly, GShape )
	GPoly gpPoly;
GDefEnd

GSPoly *GWNewGSPoly( void );	/*  ILC 引数がない場合の宣言修正; */
const GSPoly_VMT *GWGetGSPolyVMT( void );	/*  ILC 引数がない場合の宣言修正; */
short GWInitGSPoly( GSPoly* pSelf );
long GSPoly_MessageProcedure( void*  pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GSPoly_CallBackMessageProcedure( void*  pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
short GSPoly_ImportProperty( void* pSelf, const GBaseWindowProperty *pImport );
void GSPoly_ExportProperty( void* pSelf, GBaseWindowProperty *pExport );
void GSPoly_Delete( void* pSelf );
void GSPoly_OnDraw(  void* pSelf, GWDC *pDC );
short GSPoly_SetPoly( void* pSelf, GPoly *pPoly );
GPoly *GSPoly_GetPoly( void* pSelf );

/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GSPoly_GetType						GShape_GetType
#define GSPoly_GetID						GShape_GetID
#define GSPoly_GetXPosition					GShape_GetXPosition
#define GSPoly_GetYPosition					GShape_GetYPosition
#define GSPoly_GetPosition					GShape_GetPosition
#define GSPoly_GetWidth						GShape_GetWidth
#define GSPoly_GetHeight					GShape_GetHeight
#define GSPoly_GetSize						GShape_GetSize
#define GSPoly_SetBounds					GShape_SetBounds
#define GSPoly_GetBounds					GShape_GetBounds
#define GSPoly_CalcClientRect				GShape_CalcClientRect
#define GSPoly_GetClientRect				GShape_GetClientRect
#define GSPoly_ClientToScreen				GShape_ClientToScreen
#define GSPoly_GetStyle						GShape_GetStyle
#define GSPoly_SetVisibleStatus				GShape_SetVisibleStatus
#define GSPoly_GetVisibleStatus				GShape_GetVisibleStatus
#define GSPoly_SetEnableStatus				GShape_SetEnableStatus
#define GSPoly_GetEnableStatus				GShape_GetEnableStatus
#define GSPoly_SetConsumableStatus			GShape_SetConsumableStatus
#define GSPoly_GetConsumableStatus			GShape_GetConsumableStatus
#define GSPoly_SetCaptionStatus				GShape_SetCaptionStatus
#define GSPoly_GetCaptionStatus				GShape_GetCaptionStatus
#define GSPoly_SetFocusStatus				GShape_SetFocusStatus
#define GSPoly_GetFocusStatus				GShape_GetFocusStatus
#define GSPoly_SetStyleStatus				GShape_SetStyleStatus
#define GSPoly_GetStyleStatus				GShape_GetStyleStatus
#define GSPoly_SetParent					GShape_SetParent
#define GSPoly_GetParent					GShape_GetParent
#define GSPoly_SetFocusInformation			GShape_SetFocusInformation
#define GSPoly_GetFocusInformation			GShape_GetFocusInformation
#define GSPoly_Create						GShape_Create
#define GSPoly_Paint						GShape_Paint
#define GSPoly_OnNcDraw						GShape_OnNcDraw
#define GSPoly_AddRefreshRect				GShape_AddRefreshRect
#define GSPoly_MouseMove					GShape_MouseMove
#define GSPoly_OnMouseMove					GShape_OnMouseMove
#define GSPoly_OnNcMouseMove				GShape_OnNcMouseMove
#define GSPoly_LButtonPress					GShape_LButtonPress
#define GSPoly_OnLButtonPress				GShape_OnLButtonPress
#define GSPoly_OnNcLButtonPress				GShape_OnNcLButtonPress
#define GSPoly_LButtonRelease				GShape_LButtonRelease
#define GSPoly_OnLButtonRelease				GShape_OnLButtonRelease
#define GSPoly_OnNcLButtonRelease			GShape_OnNcLButtonRelease
#define GSPoly_RButtonPress					GShape_RButtonPress
#define GSPoly_OnRButtonPress				GShape_OnRButtonPress
#define GSPoly_OnNcRButtonPress				GShape_OnNcRButtonPress
#define GSPoly_RButtonRelease				GShape_RButtonRelease
#define GSPoly_OnRButtonRelease				GShape_OnRButtonRelease
#define GSPoly_OnNcRButtonRelease			GShape_OnNcRButtonRelease
#define GSPoly_KeyPress						GShape_KeyPress
#define GSPoly_KeyRelease					GShape_KeyRelease
#define GSPoly_SetFocus						GShape_SetFocus
#define GSPoly_KillFocus					GShape_KillFocus
#define GSPoly_Timer						GShape_Timer
#define GSPoly_User							GShape_User
#define GSPoly_Char							GShape_Char
#define GSPoly_Close						GShape_Close
#define GSPoly_DeleteChild					GShape_DeleteChild
#define GSPoly_SetMemorySpace				GShape_SetMemorySpace
#define GSPoly_GetMemorySpace				GShape_GetMemorySpace
#define GSPoly_ClientToScreen				GShape_ClientToScreen
#define GSPoly_SetPenColor					GShape_SetPenColor
#define GSPoly_GetPenColor					GShape_GetPenColor
#define GSPoly_SetPenDash					GShape_SetPenDash
#define GSPoly_GetPenDash					GShape_GetPenDash
#define GSPoly_SetPenSize					GShape_SetPenSize
#define GSPoly_GetPenSize					GShape_GetPenSize
#define GSPoly_SetBrush						GShape_SetBrush
#define GSPoly_GetBrush						GShape_GetBrush
#define GSPoly_SetDrawAttribute				GShape_SetDrawAttribute
#define GSPoly_SetDrawForceStatus			GShape_SetDrawForceStatus
#define GSPoly_GetDrawForceStatus			GShape_GetDrawForceStatus
#define GSPoly_SetRedrawStatus				GShape_SetRedrawStatus
#define GSPoly_GetRedrawStatus				GShape_GetRedrawStatus
#define GSPoly_ClearDrawStatus				GShape_ClearDrawStatus
#define GSPoly_AddDirtyRect					GShape_AddDirtyRect
#define GSPoly_SetPrevTimerObject			GShape_SetPrevTimerObject
#define GSPoly_GetPrevTimerObject			GShape_GetPrevTimerObject
#define GSPoly_SetNextTimerObject			GShape_SetNextTimerObject
#define GSPoly_GetNextTimerObject			GShape_GetNextTimerObject
#define GSPoly_AddDirtyRectLayer			GShape_AddDirtyRectLayer			
#define GSPoly_SetDrawForceStatusLayer		GShape_SetDrawForceStatusLayer
#define GSPoly_GetDrawForceStatusLayer		GShape_GetDrawForceStatusLayer
#define GSPoly_SetRedrawStatusLayer			GShape_SetRedrawStatusLayer
#define GSPoly_GetRedrawStatusLayer			GShape_GetRedrawStatusLayer
#define GSPoly_SetLayerID					GShape_SetLayerID
#define GSPoly_GetLayerID					GShape_GetLayerID
#define GSPoly_HoldImageData				GShape_HoldImageData
#define GSPoly_GetImageData					GShape_GetImageData
#define GSPoly_CleanImageData				GShape_CleanImageData
#define GSPoly_Active						GShape_Active
#define GSPoly_OnActive						GShape_OnActive
#define GSPoly_SetActiveStatus				GShape_SetActiveStatus
#define GSPoly_GetActiveStatus				GShape_GetActiveStatus

#define GSPoly_OnCreate						GShape_OnCreate
#define GSPoly_PreDelete					GShape_PreDelete
#define GSPoly_PreKeyPress					GShape_PreKeyPress
#define GSPoly_PreKeyRelease				GShape_PreKeyRelease
#define GSPoly_OnUser						GShape_OnUser
#define GSPoly_PrePress						GShape_PrePress
#define GSPoly_PreRelease					GShape_PreRelease
#define GSPoly_PrePaint						GShape_PrePaint
#define GSPoly_OnTimer						GShape_OnTimer

#if		(_USE_MULTI_COORDINATE_ != 0)
#define GSPoly_SetActiveCoordinate		GShape_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
	
/* GUIデータベース対応 >> */
#define	GSPoly_OnUpdateDB					GShape_OnUpdateDB
/* GUIデータベース対応 << */

#define GSPoly_IsMousePointInBounds			GShape_IsMousePointInBounds

#if		(_USE_OUTPUT_SELECT_ != 0)
#define	GSPoly_SetOutputSelect				GShape_SetOutputSelect
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

#ifdef __cplusplus
};
#endif

#endif /* _GSPOLY_H_ */
