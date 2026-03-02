#ifndef _GSLINE_H_
#define _GSLINE_H_
#include <genifa.h>
#include <gwin.h>
#include <glineshape.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GSLine GSLine;

typedef struct GSLine_VMT{
	/* GLineShape	>> */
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
	/* GLineShape	<< */

	void (*SetLine)( void* pSelf, GLine *pLine );
	void (*GetLine)( void* pSelf, GLine *pLine );
	void (*SetStartPoint)( void *pSelf, GPoint *pPoint );
	void (*GetStartPoint)( void *pSelf, GPoint *pPoint);
	void (*SetEndPoint)( void *pSelf, GPoint *pPoint );
	void (*GetEndPoint)(void *pSelf, GPoint *pPoint);
}GSLine_VMT;

GDefClass( GSLine, GLineShape )
	GLine glLine;
GDefEnd

GSLine *GWNewGSLine( void );	/*  ILC 引数がない場合の宣言修正; */
const GSLine_VMT *GWGetGSLineVMT( void );	/*  ILC 引数がない場合の宣言修正; */
short GWInitGSLine( GSLine* pSelf );
long GSLine_MessageProcedure( void*  pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GSLine_CallBackMessageProcedure( void*  pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
short GSLine_ImportProperty( void* pSelf, const GBaseWindowProperty *pImport );
void GSLine_ExportProperty( void* pSelf, GBaseWindowProperty *pExport );
void GSLine_OnDraw(  void* pSelf, GWDC *pDC );
void GSLine_SetLine( void* pSelf, GLine *pLine );
void GSLine_GetLine( void* pSelf, GLine *pLine );
void GSLine_SetStartPoint( void *pSelf, GPoint *pPoint );
void GSLine_GetStartPoint( void *pSelf, GPoint *pPoint);
void GSLine_SetEndPoint( void *pSelf, GPoint *pPoint );
void GSLine_GetEndPoint(void *pSelf, GPoint *pPoint);
void GSLine_SetBounds( void* pSelf, GRect *pBounds );

/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GSLine_GetType						GLineShape_GetType
#define GSLine_GetID						GLineShape_GetID
#define GSLine_GetXPosition					GLineShape_GetXPosition
#define GSLine_GetYPosition					GLineShape_GetYPosition
#define GSLine_GetPosition					GLineShape_GetPosition
#define GSLine_GetWidth						GLineShape_GetWidth
#define GSLine_GetHeight					GLineShape_GetHeight
#define GSLine_GetSize						GLineShape_GetSize
#define GSLine_GetBounds					GLineShape_GetBounds
#define GSLine_CalcClientRect				GLineShape_CalcClientRect
#define GSLine_GetClientRect				GLineShape_GetClientRect
#define GSLine_ClientToScreen				GLineShape_ClientToScreen
#define GSLine_GetStyle						GLineShape_GetStyle
#define GSLine_SetVisibleStatus				GLineShape_SetVisibleStatus
#define GSLine_GetVisibleStatus				GLineShape_GetVisibleStatus
#define GSLine_SetEnableStatus				GLineShape_SetEnableStatus
#define GSLine_GetEnableStatus				GLineShape_GetEnableStatus
#define GSLine_SetConsumableStatus			GLineShape_SetConsumableStatus
#define GSLine_GetConsumableStatus			GLineShape_GetConsumableStatus
#define GSLine_SetCaptionStatus				GLineShape_SetCaptionStatus
#define GSLine_GetCaptionStatus				GLineShape_GetCaptionStatus
#define GSLine_SetFocusStatus				GLineShape_SetFocusStatus
#define GSLine_GetFocusStatus				GLineShape_GetFocusStatus
#define GSLine_SetStyleStatus				GLineShape_SetStyleStatus
#define GSLine_GetStyleStatus				GLineShape_GetStyleStatus
#define GSLine_SetParent					GLineShape_SetParent
#define GSLine_GetParent					GLineShape_GetParent
#define GSLine_SetFocusInformation			GLineShape_SetFocusInformation
#define GSLine_GetFocusInformation			GLineShape_GetFocusInformation
#define GSLine_Create						GLineShape_Create
#define GSLine_Delete						GLineShape_Delete
#define GSLine_Paint						GLineShape_Paint
#define GSLine_OnNcDraw						GLineShape_OnNcDraw
#define GSLine_AddRefreshRect				GLineShape_AddRefreshRect
#define GSLine_MouseMove					GLineShape_MouseMove
#define GSLine_OnMouseMove					GLineShape_OnMouseMove
#define GSLine_OnNcMouseMove				GLineShape_OnNcMouseMove
#define GSLine_LButtonPress					GLineShape_LButtonPress
#define GSLine_OnLButtonPress				GLineShape_OnLButtonPress
#define GSLine_OnNcLButtonPress				GLineShape_OnNcLButtonPress
#define GSLine_LButtonRelease				GLineShape_LButtonRelease
#define GSLine_OnLButtonRelease				GLineShape_OnLButtonRelease
#define GSLine_OnNcLButtonRelease			GLineShape_OnNcLButtonRelease
#define GSLine_RButtonPress					GLineShape_RButtonPress
#define GSLine_OnRButtonPress				GLineShape_OnRButtonPress
#define GSLine_OnNcRButtonPress				GLineShape_OnNcRButtonPress
#define GSLine_RButtonRelease				GLineShape_RButtonRelease
#define GSLine_OnRButtonRelease				GLineShape_OnRButtonRelease
#define GSLine_OnNcRButtonRelease			GLineShape_OnNcRButtonRelease
#define GSLine_KeyPress						GLineShape_KeyPress
#define GSLine_KeyRelease					GLineShape_KeyRelease
#define GSLine_SetFocus						GLineShape_SetFocus
#define GSLine_KillFocus					GLineShape_KillFocus
#define GSLine_Timer						GLineShape_Timer
#define GSLine_User							GLineShape_User
#define GSLine_Char							GLineShape_Char
#define GSLine_Close						GLineShape_Close
#define GSLine_DeleteChild					GLineShape_DeleteChild
#define GSLine_SetMemorySpace				GLineShape_SetMemorySpace
#define GSLine_GetMemorySpace				GLineShape_GetMemorySpace
#define GSLine_ClientToScreen				GLineShape_ClientToScreen
#define GSLine_SetPenColor					GLineShape_SetPenColor
#define GSLine_GetPenColor					GLineShape_GetPenColor
#define GSLine_SetPenDash					GLineShape_SetPenDash
#define GSLine_GetPenDash					GLineShape_GetPenDash
#define GSLine_SetPenSize					GLineShape_SetPenSize
#define GSLine_GetPenSize					GLineShape_GetPenSize
#define GSLine_SetDrawAttribute				GLineShape_SetDrawAttribute
#define GSLine_SetDrawForceStatus			GLineShape_SetDrawForceStatus
#define GSLine_GetDrawForceStatus			GLineShape_GetDrawForceStatus
#define GSLine_SetRedrawStatus				GLineShape_SetRedrawStatus
#define GSLine_GetRedrawStatus				GLineShape_GetRedrawStatus
#define GSLine_ClearDrawStatus				GLineShape_ClearDrawStatus
#define GSLine_AddDirtyRect					GLineShape_AddDirtyRect
#define GSLine_SetPrevTimerObject			GLineShape_SetPrevTimerObject
#define GSLine_GetPrevTimerObject			GLineShape_GetPrevTimerObject
#define GSLine_SetNextTimerObject			GLineShape_SetNextTimerObject
#define GSLine_GetNextTimerObject			GLineShape_GetNextTimerObject
#define GSLine_AddDirtyRectLayer			GLineShape_AddDirtyRectLayer			
#define GSLine_SetDrawForceStatusLayer		GLineShape_SetDrawForceStatusLayer
#define GSLine_GetDrawForceStatusLayer		GLineShape_GetDrawForceStatusLayer
#define GSLine_SetRedrawStatusLayer			GLineShape_SetRedrawStatusLayer
#define GSLine_GetRedrawStatusLayer			GLineShape_GetRedrawStatusLayer
#define GSLine_SetLayerID					GLineShape_SetLayerID
#define GSLine_GetLayerID					GLineShape_GetLayerID
#define GSLine_HoldImageData				GLineShape_HoldImageData
#define GSLine_GetImageData					GLineShape_GetImageData
#define GSLine_CleanImageData				GLineShape_CleanImageData
#define GSLine_Active						GLineShape_Active
#define GSLine_OnActive						GLineShape_OnActive
#define GSLine_SetActiveStatus				GLineShape_SetActiveStatus
#define GSLine_GetActiveStatus				GLineShape_GetActiveStatus

#define GSLine_OnCreate						GLineShape_OnCreate
#define GSLine_PreDelete					GLineShape_PreDelete
#define GSLine_PreKeyPress					GLineShape_PreKeyPress
#define GSLine_PreKeyRelease				GLineShape_PreKeyRelease
#define GSLine_OnUser						GLineShape_OnUser
#define GSLine_PrePress						GLineShape_PrePress
#define GSLine_PreRelease					GLineShape_PreRelease
#define GSLine_PrePaint						GLineShape_PrePaint
#define GSLine_OnTimer						GLineShape_OnTimer

#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GSLine_SetActiveCoordinate		GLineShape_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

/* GUIデータベース対応 >> */
#define	GSLine_OnUpdateDB					GLineShape_OnUpdateDB
/* GUIデータベース対応 << */

#define GSLine_IsMousePointInBounds			GLineShape_IsMousePointInBounds

#if		(_USE_OUTPUT_SELECT_ != 0)
#define	GSLine_SetOutputSelect				GLineShape_SetOutputSelect
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

#ifdef __cplusplus
};
#endif

#endif /* _GSLINE_H_ */
