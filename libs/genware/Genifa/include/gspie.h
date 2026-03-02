#ifndef _GSPIE_H_
#define _GSPIE_H_
#include <genifa.h>
#include <gwin.h>
#include <gshape.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GSPie GSPie;

typedef struct GSPie_VMT{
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
	void (*OnLButtonRelease)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnNcLButtonRelease)(  void* pSelf, unsigned long ulStatus, GPoint gptPoint );
#ifdef _ENABLE_RBUTTON_
	long (*RButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnRButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcRButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*RButtonRelease)(  void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnRButtonRelease)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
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
	
	void (*SetAngle)( void* pSelf, short nStartAngle, short nEndAngle );
	void (*GetAngle)( void* pSelf, short *nStartAngle, short *nEndAngle );
}GSPie_VMT;

GDefClass( GSPie, GShape )
	short nStartAngle;						/* 始点角度	*/
	short nEndAngle;						/* 終点角度 */
GDefEnd

GSPie *GWNewGSPie( void );	/*  ILC 引数がない場合の宣言修正; */
const GSPie_VMT *GWGetGSPieVMT( void );	/*  ILC 引数がない場合の宣言修正; */
short GWInitGSPie( GSPie* pSelf );
long GSPie_MessageProcedure( void*  pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GSPie_CallBackMessageProcedure( void*  pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
short GSPie_ImportProperty( void* pSelf, const GBaseWindowProperty *pImport );
void GSPie_ExportProperty( void* pSelf, GBaseWindowProperty *pExport );
void GSPie_OnDraw(  void* pSelf, GWDC *pDC );
void GSPie_SetAngle( void* pSelf,  short nStartAngle, short nEndAngle );
void GSPie_GetAngle( void* pSelf,  short *nStartAngle, short *nEndAngle );

/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GSPie_GetType						GShape_GetType
#define GSPie_GetID							GShape_GetID
#define GSPie_GetXPosition					GShape_GetXPosition
#define GSPie_GetYPosition					GShape_GetYPosition
#define GSPie_GetPosition					GShape_GetPosition
#define GSPie_GetWidth						GShape_GetWidth
#define GSPie_GetHeight						GShape_GetHeight
#define GSPie_GetSize						GShape_GetSize
#define GSPie_SetBounds						GShape_SetBounds
#define GSPie_GetBounds						GShape_GetBounds
#define GSPie_CalcClientRect				GShape_CalcClientRect
#define GSPie_GetClientRect					GShape_GetClientRect
#define GSPie_ClientToScreen				GShape_ClientToScreen
#define GSPie_GetStyle						GShape_GetStyle
#define GSPie_SetVisibleStatus				GShape_SetVisibleStatus
#define GSPie_GetVisibleStatus				GShape_GetVisibleStatus
#define GSPie_SetEnableStatus				GShape_SetEnableStatus
#define GSPie_GetEnableStatus				GShape_GetEnableStatus
#define GSPie_SetConsumableStatus			GShape_SetConsumableStatus
#define GSPie_GetConsumableStatus			GShape_GetConsumableStatus
#define GSPie_SetCaptionStatus				GShape_SetCaptionStatus
#define GSPie_GetCaptionStatus				GShape_GetCaptionStatus
#define GSPie_SetFocusStatus				GShape_SetFocusStatus
#define GSPie_GetFocusStatus				GShape_GetFocusStatus
#define GSPie_SetStyleStatus				GShape_SetStyleStatus
#define GSPie_GetStyleStatus				GShape_GetStyleStatus
#define GSPie_SetParent						GShape_SetParent
#define GSPie_GetParent						GShape_GetParent
#define GSPie_SetFocusInformation			GShape_SetFocusInformation
#define GSPie_GetFocusInformation			GShape_GetFocusInformation
#define GSPie_Create						GShape_Create
#define GSPie_Delete						GShape_Delete
#define GSPie_Paint							GShape_Paint
#define GSPie_OnNcDraw						GShape_OnNcDraw
#define GSPie_AddRefreshRect				GShape_AddRefreshRect
#define GSPie_MouseMove						GShape_MouseMove
#define GSPie_OnMouseMove					GShape_OnMouseMove
#define GSPie_OnNcMouseMove					GShape_OnNcMouseMove
#define GSPie_LButtonPress					GShape_LButtonPress
#define GSPie_OnLButtonPress				GShape_OnLButtonPress
#define GSPie_OnNcLButtonPress				GShape_OnNcLButtonPress
#define GSPie_LButtonRelease				GShape_LButtonRelease
#define GSPie_OnLButtonRelease				GShape_OnLButtonRelease
#define GSPie_OnNcLButtonRelease			GShape_OnNcLButtonRelease
#define GSPie_RButtonPress					GShape_RButtonPress
#define GSPie_OnRButtonPress				GShape_OnRButtonPress
#define GSPie_OnNcRButtonPress				GShape_OnNcRButtonPress
#define GSPie_RButtonRelease				GShape_RButtonRelease
#define GSPie_OnRButtonRelease				GShape_OnRButtonRelease
#define GSPie_OnNcRButtonRelease			GShape_OnNcRButtonRelease
#define GSPie_KeyPress						GShape_KeyPress
#define GSPie_KeyRelease					GShape_KeyRelease
#define GSPie_SetFocus						GShape_SetFocus
#define GSPie_KillFocus						GShape_KillFocus
#define GSPie_Timer							GShape_Timer
#define GSPie_User							GShape_User
#define GSPie_Char							GShape_Char
#define GSPie_Close							GShape_Close
#define GSPie_DeleteChild					GShape_DeleteChild
#define GSPie_SetMemorySpace				GShape_SetMemorySpace
#define GSPie_GetMemorySpace				GShape_GetMemorySpace
#define GSPie_ClientToScreen				GShape_ClientToScreen
#define GSPie_SetPenColor					GShape_SetPenColor
#define GSPie_GetPenColor					GShape_GetPenColor
#define GSPie_SetPenDash					GShape_SetPenDash
#define GSPie_GetPenDash					GShape_GetPenDash
#define GSPie_SetPenSize					GShape_SetPenSize
#define GSPie_GetPenSize					GShape_GetPenSize
#define GSPie_SetBrush						GShape_SetBrush
#define GSPie_GetBrush						GShape_GetBrush
#define GSPie_SetDrawAttribute				GShape_SetDrawAttribute
#define GSPie_SetDrawForceStatus			GShape_SetDrawForceStatus
#define GSPie_GetDrawForceStatus			GShape_GetDrawForceStatus
#define GSPie_SetRedrawStatus				GShape_SetRedrawStatus
#define GSPie_GetRedrawStatus				GShape_GetRedrawStatus
#define GSPie_ClearDrawStatus				GShape_ClearDrawStatus
#define GSPie_AddDirtyRect					GShape_AddDirtyRect
#define GSPie_SetPrevTimerObject			GShape_SetPrevTimerObject
#define GSPie_GetPrevTimerObject			GShape_GetPrevTimerObject
#define GSPie_SetNextTimerObject			GShape_SetNextTimerObject
#define GSPie_GetNextTimerObject			GShape_GetNextTimerObject
#define GSPie_AddDirtyRectLayer				GShape_AddDirtyRectLayer			
#define GSPie_SetDrawForceStatusLayer		GShape_SetDrawForceStatusLayer
#define GSPie_GetDrawForceStatusLayer		GShape_GetDrawForceStatusLayer
#define GSPie_SetRedrawStatusLayer			GShape_SetRedrawStatusLayer
#define GSPie_GetRedrawStatusLayer			GShape_GetRedrawStatusLayer
#define GSPie_SetLayerID					GShape_SetLayerID
#define GSPie_GetLayerID					GShape_GetLayerID
#define GSPie_HoldImageData					GShape_HoldImageData
#define GSPie_GetImageData					GShape_GetImageData
#define GSPie_CleanImageData				GShape_CleanImageData
#define GSPie_Active						GShape_Active
#define GSPie_OnActive						GShape_OnActive
#define GSPie_SetActiveStatus				GShape_SetActiveStatus
#define GSPie_GetActiveStatus				GShape_GetActiveStatus

#define GSPie_OnCreate						GShape_OnCreate
#define GSPie_PreDelete						GShape_PreDelete
#define GSPie_PreKeyPress					GShape_PreKeyPress
#define GSPie_PreKeyRelease					GShape_PreKeyRelease
#define GSPie_OnUser						GShape_OnUser
#define GSPie_PrePress						GShape_PrePress
#define GSPie_PreRelease					GShape_PreRelease
#define GSPie_PrePaint						GShape_PrePaint
#define GSPie_OnTimer						GShape_OnTimer

#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GSPie_SetActiveCoordinate		GShape_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

/* GUIデータベース対応 >> */
#define	GSPie_OnUpdateDB					GShape_OnUpdateDB
/* GUIデータベース対応 << */

#define GSPie_IsMousePointInBounds			GShape_IsMousePointInBounds

#if		(_USE_OUTPUT_SELECT_ != 0)
#define	GSPie_SetOutputSelect				GShape_SetOutputSelect
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

#ifdef __cplusplus
};
#endif

#endif /* _GSPIE_H_ */
