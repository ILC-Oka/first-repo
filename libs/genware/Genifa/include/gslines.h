#ifndef _GLINES_H_
#define _GLINES_H_
#include <genifa.h>
#include <gwin.h>
#include <glineshape.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GSLines GSLines;

typedef struct GSLines_VMT{
	/* GSLineShape	>> */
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
	void (*SetDrawAttribute)( void* pSelf, GWDC *pDC );
#if		(_USE_OUTPUT_SELECT_ != 0)
	short (*SetOutputSelect)(void *pSelf, short nOutput, short nEnable);
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
	/* GSLineShape	<< */

	short (*SetPoly)( void* pSelf, GPoly *pPoly );
	GPoly* (*GetPoly)( void * pSelf );
}GSLines_VMT;

GDefClass( GSLines, GLineShape )
	GPoly gpPoly;
GDefEnd

GSLines *GWNewGSLines( void );	/*  ILC 引数がない場合の宣言修正; */
const GSLines_VMT *GWGetGSLinesVMT( void );	/*  ILC 引数がない場合の宣言修正; */
short GWInitGSLines( GSLines* pSelf );
long GSLines_MessageProcedure( void*  pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GSLines_CallBackMessageProcedure( void*  pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
short GSLines_ImportProperty( void* pSelf, const GBaseWindowProperty *pImport );
void GSLines_ExportProperty( void* pSelf, GBaseWindowProperty *pExport );
void GSLines_Delete( void* pSelf );
void GSLines_OnDraw(  void* pSelf, GWDC *pDC );
short GSLines_SetPoly( void* pSelf, GPoly *pPoly );
GPoly* GSLines_GetPoly( void* pSelf );

/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GSLines_GetType						GLineShape_GetType
#define GSLines_GetID						GLineShape_GetID
#define GSLines_GetXPosition				GLineShape_GetXPosition
#define GSLines_GetYPosition				GLineShape_GetYPosition
#define GSLines_GetPosition					GLineShape_GetPosition
#define GSLines_GetWidth					GLineShape_GetWidth
#define GSLines_GetHeight					GLineShape_GetHeight
#define GSLines_GetSize						GLineShape_GetSize
#define GSLines_SetBounds					GLineShape_SetBounds
#define GSLines_GetBounds					GLineShape_GetBounds
#define GSLines_CalcClientRect				GLineShape_CalcClientRect
#define GSLines_GetClientRect				GLineShape_GetClientRect
#define GSLines_ClientToScreen				GLineShape_ClientToScreen
#define GSLines_GetStyle					GLineShape_GetStyle
#define GSLines_SetVisibleStatus			GLineShape_SetVisibleStatus
#define GSLines_GetVisibleStatus			GLineShape_GetVisibleStatus
#define GSLines_SetEnableStatus				GLineShape_SetEnableStatus
#define GSLines_GetEnableStatus				GLineShape_GetEnableStatus
#define GSLines_SetConsumableStatus			GLineShape_SetConsumableStatus
#define GSLines_GetConsumableStatus			GLineShape_GetConsumableStatus
#define GSLines_SetCaptionStatus			GLineShape_SetCaptionStatus
#define GSLines_GetCaptionStatus			GLineShape_GetCaptionStatus
#define GSLines_SetFocusStatus				GLineShape_SetFocusStatus
#define GSLines_GetFocusStatus				GLineShape_GetFocusStatus
#define GSLines_SetStyleStatus				GLineShape_SetStyleStatus
#define GSLines_GetStyleStatus				GLineShape_GetStyleStatus
#define GSLines_SetParent					GLineShape_SetParent
#define GSLines_GetParent					GLineShape_GetParent
#define GSLines_SetFocusInformation			GLineShape_SetFocusInformation
#define GSLines_GetFocusInformation			GLineShape_GetFocusInformation
#define GSLines_Create						GLineShape_Create
#define GSLines_Paint						GLineShape_Paint
#define GSLines_OnNcDraw					GLineShape_OnNcDraw
#define GSLines_AddRefreshRect				GLineShape_AddRefreshRect
#define GSLines_MouseMove					GLineShape_MouseMove
#define GSLines_OnMouseMove					GLineShape_OnMouseMove
#define GSLines_OnNcMouseMove				GLineShape_OnNcMouseMove
#define GSLines_LButtonPress				GLineShape_LButtonPress
#define GSLines_OnLButtonPress				GLineShape_OnLButtonPress
#define GSLines_OnNcLButtonPress			GLineShape_OnNcLButtonPress
#define GSLines_LButtonRelease				GLineShape_LButtonRelease
#define GSLines_OnLButtonRelease			GLineShape_OnLButtonRelease
#define GSLines_OnNcLButtonRelease			GLineShape_OnNcLButtonRelease
#define GSLines_RButtonPress				GLineShape_RButtonPress
#define GSLines_OnRButtonPress				GLineShape_OnRButtonPress
#define GSLines_OnNcRButtonPress			GLineShape_OnNcRButtonPress
#define GSLines_RButtonRelease				GLineShape_RButtonRelease
#define GSLines_OnRButtonRelease			GLineShape_OnRButtonRelease
#define GSLines_OnNcRButtonRelease			GLineShape_OnNcRButtonRelease
#define GSLines_KeyPress					GLineShape_KeyPress
#define GSLines_KeyRelease					GLineShape_KeyRelease
#define GSLines_SetFocus					GLineShape_SetFocus
#define GSLines_KillFocus					GLineShape_KillFocus
#define GSLines_Timer						GLineShape_Timer
#define GSLines_User						GLineShape_User
#define GSLines_Char						GLineShape_Char
#define GSLines_Close						GLineShape_Close
#define GSLines_DeleteChild					GLineShape_DeleteChild
#define GSLines_SetMemorySpace				GLineShape_SetMemorySpace
#define GSLines_GetMemorySpace				GLineShape_GetMemorySpace
#define GSLines_ClientToScreen				GLineShape_ClientToScreen
#define GSLines_SetPenColor					GLineShape_SetPenColor
#define GSLines_GetPenColor					GLineShape_GetPenColor
#define GSLines_SetPenDash					GLineShape_SetPenDash
#define GSLines_GetPenDash					GLineShape_GetPenDash
#define GSLines_SetPenSize					GLineShape_SetPenSize
#define GSLines_GetPenSize					GLineShape_GetPenSize
#define GSLines_SetDrawAttribute			GLineShape_SetDrawAttribute
#define GSLines_SetDrawForceStatus			GLineShape_SetDrawForceStatus
#define GSLines_GetDrawForceStatus			GLineShape_GetDrawForceStatus
#define GSLines_SetRedrawStatus				GLineShape_SetRedrawStatus
#define GSLines_GetRedrawStatus				GLineShape_GetRedrawStatus
#define GSLines_ClearDrawStatus				GLineShape_ClearDrawStatus
#define GSLines_AddDirtyRect				GLineShape_AddDirtyRect
#define GSLines_SetPrevTimerObject			GLineShape_SetPrevTimerObject
#define GSLines_GetPrevTimerObject			GLineShape_GetPrevTimerObject
#define GSLines_SetNextTimerObject			GLineShape_SetNextTimerObject
#define GSLines_GetNextTimerObject			GLineShape_GetNextTimerObject
#define GSLines_AddDirtyRectLayer			GLineShape_AddDirtyRectLayer			
#define GSLines_SetDrawForceStatusLayer		GLineShape_SetDrawForceStatusLayer
#define GSLines_GetDrawForceStatusLayer		GLineShape_GetDrawForceStatusLayer
#define GSLines_SetRedrawStatusLayer		GLineShape_SetRedrawStatusLayer
#define GSLines_GetRedrawStatusLayer		GLineShape_GetRedrawStatusLayer
#define GSLines_SetLayerID					GLineShape_SetLayerID
#define GSLines_GetLayerID					GLineShape_GetLayerID
#define GSLines_HoldImageData				GLineShape_HoldImageData
#define GSLines_GetImageData				GLineShape_GetImageData
#define GSLines_CleanImageData				GLineShape_CleanImageData
#define GSLines_Active						GLineShape_Active
#define GSLines_OnActive					GLineShape_OnActive
#define GSLines_SetActiveStatus				GLineShape_SetActiveStatus
#define GSLines_GetActiveStatus				GLineShape_GetActiveStatus

#define GSLines_OnCreate					GLineShape_OnCreate
#define GSLines_PreDelete					GLineShape_PreDelete
#define GSLines_PreKeyPress					GLineShape_PreKeyPress
#define GSLines_PreKeyRelease				GLineShape_PreKeyRelease
#define GSLines_OnUser						GLineShape_OnUser
#define GSLines_PrePress					GLineShape_PrePress
#define GSLines_PreRelease					GLineShape_PreRelease
#define GSLines_PrePaint					GLineShape_PrePaint
#define GSLines_OnTimer						GLineShape_OnTimer

#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GSLines_SetActiveCoordinate		GLineShape_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

/* GUIデータベース対応 >> */
#define	GSLines_OnUpdateDB					GLineShape_OnUpdateDB
/* GUIデータベース対応 << */

#define GSLines_IsMousePointInBounds		GLineShape_IsMousePointInBounds

#if		(_USE_OUTPUT_SELECT_ != 0)
#define	GSLines_SetOutputSelect				GLineShape_SetOutputSelect
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

#ifdef __cplusplus
};
#endif

#endif /* _GSLines_H_ */
