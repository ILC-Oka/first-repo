#ifndef _GSArc_H_
#define _GSArc_H_
#include <genifa.h>
#include <gwin.h>
#include <glineshape.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GSArc GSArc;

typedef struct GSArc_VMT{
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

	void (*SetAngle)( void* pSelf, short nStartAngle, short nEndAngle );
	void (*GetAngle)( void* pSelf, short *nStartAngle, short *nEndAngle );
}GSArc_VMT;

GDefClass( GSArc, GLineShape )
	short nStartAngle;						/* 始点角度	*/
	short nEndAngle;						/* 終点角度 */
GDefEnd

GSArc *GWNewGSArc( void );	/*  ILC 引数がない場合の宣言修正; */
const GSArc_VMT *GWGetGSArcVMT( void );	/*  ILC 引数がない場合の宣言修正; */
short GWInitGSArc( GSArc* pSelf );
long GSArc_MessageProcedure( void*  pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GSArc_CallBackMessageProcedure( void*  pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
short GSArc_ImportProperty( void* pSelf, const GBaseWindowProperty *pImport );
void GSArc_ExportProperty( void* pSelf, GBaseWindowProperty *pExport );
void GSArc_OnDraw(  void* pSelf, GWDC *pDC );
void GSArc_SetAngle( void* pSelf,  short nStartAngle, short nEndAngle );
void GSArc_GetAngle( void* pSelf,  short *nStartAngle, short *nEndAngle );

/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GSArc_GetType						GLineShape_GetType
#define GSArc_GetID							GLineShape_GetID
#define GSArc_GetXPosition					GLineShape_GetXPosition
#define GSArc_GetYPosition					GLineShape_GetYPosition
#define GSArc_GetPosition					GLineShape_GetPosition
#define GSArc_GetWidth						GLineShape_GetWidth
#define GSArc_GetHeight						GLineShape_GetHeight
#define GSArc_GetSize						GLineShape_GetSize
#define GSArc_SetBounds						GLineShape_SetBounds
#define GSArc_GetBounds						GLineShape_GetBounds
#define GSArc_CalcClientRect				GLineShape_CalcClientRect
#define GSArc_GetClientRect					GLineShape_GetClientRect
#define GSArc_ClientToScreen				GLineShape_ClientToScreen
#define GSArc_GetStyle						GLineShape_GetStyle
#define GSArc_SetVisibleStatus				GLineShape_SetVisibleStatus
#define GSArc_GetVisibleStatus				GLineShape_GetVisibleStatus
#define GSArc_SetEnableStatus				GLineShape_SetEnableStatus
#define GSArc_GetEnableStatus				GLineShape_GetEnableStatus
#define GSArc_SetConsumableStatus			GLineShape_SetConsumableStatus
#define GSArc_GetConsumableStatus			GLineShape_GetConsumableStatus
#define GSArc_SetCaptionStatus				GLineShape_SetCaptionStatus
#define GSArc_GetCaptionStatus				GLineShape_GetCaptionStatus
#define GSArc_SetFocusStatus				GLineShape_SetFocusStatus
#define GSArc_GetFocusStatus				GLineShape_GetFocusStatus
#define GSArc_SetStyleStatus				GLineShape_SetStyleStatus
#define GSArc_GetStyleStatus				GLineShape_GetStyleStatus
#define GSArc_SetParent						GLineShape_SetParent
#define GSArc_GetParent						GLineShape_GetParent
#define GSArc_SetFocusInformation			GLineShape_SetFocusInformation
#define GSArc_GetFocusInformation			GLineShape_GetFocusInformation
#define GSArc_Create						GLineShape_Create
#define GSArc_Delete						GLineShape_Delete
#define GSArc_Paint							GLineShape_Paint
#define GSArc_OnNcDraw						GLineShape_OnNcDraw
#define GSArc_AddRefreshRect				GLineShape_AddRefreshRect
#define GSArc_MouseMove						GLineShape_MouseMove
#define GSArc_OnMouseMove					GLineShape_OnMouseMove
#define GSArc_OnNcMouseMove					GLineShape_OnNcMouseMove
#define GSArc_LButtonPress					GLineShape_LButtonPress
#define GSArc_OnLButtonPress				GLineShape_OnLButtonPress
#define GSArc_OnNcLButtonPress				GLineShape_OnNcLButtonPress
#define GSArc_LButtonRelease				GLineShape_LButtonRelease
#define GSArc_OnLButtonRelease				GLineShape_OnLButtonRelease
#define GSArc_OnNcLButtonRelease			GLineShape_OnNcLButtonRelease
#define GSArc_RButtonPress					GLineShape_RButtonPress
#define GSArc_OnRButtonPress				GLineShape_OnRButtonPress
#define GSArc_OnNcRButtonPress				GLineShape_OnNcRButtonPress
#define GSArc_RButtonRelease				GLineShape_RButtonRelease
#define GSArc_OnRButtonRelease				GLineShape_OnRButtonRelease
#define GSArc_OnNcRButtonRelease			GLineShape_OnNcRButtonRelease
#define GSArc_KeyPress						GLineShape_KeyPress
#define GSArc_KeyRelease					GLineShape_KeyRelease
#define GSArc_SetFocus						GLineShape_SetFocus
#define GSArc_KillFocus						GLineShape_KillFocus
#define GSArc_Timer							GLineShape_Timer
#define GSArc_User							GLineShape_User
#define GSArc_Char							GLineShape_Char
#define GSArc_Close							GLineShape_Close
#define GSArc_DeleteChild					GLineShape_DeleteChild
#define GSArc_SetMemorySpace				GLineShape_SetMemorySpace
#define GSArc_GetMemorySpace				GLineShape_GetMemorySpace
#define GSArc_ClientToScreen				GLineShape_ClientToScreen
#define GSArc_SetPenColor					GLineShape_SetPenColor
#define GSArc_GetPenColor					GLineShape_GetPenColor
#define GSArc_SetPenDash					GLineShape_SetPenDash
#define GSArc_GetPenDash					GLineShape_GetPenDash
#define GSArc_SetPenSize					GLineShape_SetPenSize
#define GSArc_GetPenSize					GLineShape_GetPenSize
#define GSArc_SetDrawAttribute				GLineShape_SetDrawAttribute
#define GSArc_SetDrawForceStatus			GLineShape_SetDrawForceStatus
#define GSArc_GetDrawForceStatus			GLineShape_GetDrawForceStatus
#define GSArc_SetRedrawStatus				GLineShape_SetRedrawStatus
#define GSArc_GetRedrawStatus				GLineShape_GetRedrawStatus
#define GSArc_ClearDrawStatus				GLineShape_ClearDrawStatus
#define GSArc_AddDirtyRect					GLineShape_AddDirtyRect
#define GSArc_SetPrevTimerObject			GLineShape_SetPrevTimerObject
#define GSArc_GetPrevTimerObject			GLineShape_GetPrevTimerObject
#define GSArc_SetNextTimerObject			GLineShape_SetNextTimerObject
#define GSArc_GetNextTimerObject			GLineShape_GetNextTimerObject

#define GSArc_AddDirtyRectLayer				GLineShape_AddDirtyRectLayer			
#define GSArc_SetDrawForceStatusLayer		GLineShape_SetDrawForceStatusLayer
#define GSArc_GetDrawForceStatusLayer		GLineShape_GetDrawForceStatusLayer
#define GSArc_SetRedrawStatusLayer			GLineShape_SetRedrawStatusLayer
#define GSArc_GetRedrawStatusLayer			GLineShape_GetRedrawStatusLayer
#define GSArc_SetLayerID					GLineShape_SetLayerID
#define GSArc_GetLayerID					GLineShape_GetLayerID
#define GSArc_HoldImageData					GLineShape_HoldImageData
#define GSArc_GetImageData					GLineShape_GetImageData
#define GSArc_CleanImageData				GLineShape_CleanImageData
#define GSArc_Active						GLineShape_Active
#define GSArc_OnActive						GLineShape_OnActive
#define GSArc_SetActiveStatus				GLineShape_SetActiveStatus
#define GSArc_GetActiveStatus				GLineShape_GetActiveStatus

#define GSArc_OnCreate						GLineShape_OnCreate
#define GSArc_PreDelete						GLineShape_PreDelete
#define GSArc_PreKeyPress					GLineShape_PreKeyPress
#define GSArc_PreKeyRelease					GLineShape_PreKeyRelease
#define GSArc_OnUser						GLineShape_OnUser
#define GSArc_PrePress						GLineShape_PrePress
#define GSArc_PreRelease					GLineShape_PreRelease
#define GSArc_PrePaint						GLineShape_PrePaint
#define GSArc_OnTimer						GLineShape_OnTimer

#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GSArc_SetActiveCoordinate		GLineShape_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

/* GUIデータベース対応 >> */
#define	GSArc_OnUpdateDB					GLineShape_OnUpdateDB
/* GUIデータベース対応 << */

#define GSArc_IsMousePointInBounds			GLineShape_IsMousePointInBounds

#if		(_USE_OUTPUT_SELECT_ != 0)
#define	GSArc_SetOutputSelect				GLineShape_SetOutputSelect
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

#ifdef __cplusplus
};
#endif

#endif /* _GSArc_H_ */
