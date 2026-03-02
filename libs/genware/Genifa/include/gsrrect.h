#ifndef _GSRRECT_H_
#define _GSRRECT_H_
#include <genifa.h>
#include <gwin.h>
#include <gshape.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GSRRect GSRRect;

typedef struct GSRRect_VMT{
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
}GSRRect_VMT;

GDefClass( GSRRect, GShape )
	short nRoundX;
	short nRoundY;
GDefEnd

GSRRect *GWNewGSRRect( void );	/*  ILC 引数がない場合の宣言修正; */
const GSRRect_VMT *GWGetGSRRectVMT( void );	/*  ILC 引数がない場合の宣言修正; */
short GWInitGSRRect( GSRRect* pSelf );
long GSRRect_MessageProcedure( void*  pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GSRRect_CallBackMessageProcedure( void*  pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
void GSRRect_OnDraw(  void* pSelf, GWDC *pDC );
void GSRRect_SetRoundX( void *pSelf, short nRoundX );
void GSRRect_SetRoundY( void *pSelf, short nRoundY );
short GSRRect_GetRoundX( void *pSelf );
short GSRRect_GetRoundY(void *pSelf );
short GSRRect_ImportProperty( void * pSelf,  const GBaseWindowProperty *pImport );
void GSRRect_ExportProperty( void * pSelf, GBaseWindowProperty *pExport );

/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GSRRect_GetType						GShape_GetType
#define GSRRect_GetID						GShape_GetID
#define GSRRect_GetXPosition				GShape_GetXPosition
#define GSRRect_GetYPosition				GShape_GetYPosition
#define GSRRect_GetPosition					GShape_GetPosition
#define GSRRect_GetWidth					GShape_GetWidth
#define GSRRect_GetHeight					GShape_GetHeight
#define GSRRect_GetSize						GShape_GetSize
#define GSRRect_SetBounds					GShape_SetBounds
#define GSRRect_GetBounds					GShape_GetBounds
#define GSRRect_CalcClientRect				GShape_CalcClientRect
#define GSRRect_GetClientRect				GShape_GetClientRect
#define GSRRect_ClientToScreen				GShape_ClientToScreen
#define GSRRect_GetStyle					GShape_GetStyle
#define GSRRect_SetVisibleStatus			GShape_SetVisibleStatus
#define GSRRect_GetVisibleStatus			GShape_GetVisibleStatus
#define GSRRect_SetEnableStatus				GShape_SetEnableStatus
#define GSRRect_GetEnableStatus				GShape_GetEnableStatus
#define GSRRect_SetConsumableStatus			GShape_SetConsumableStatus
#define GSRRect_GetConsumableStatus			GShape_GetConsumableStatus
#define GSRRect_SetCaptionStatus			GShape_SetCaptionStatus
#define GSRRect_GetCaptionStatus			GShape_GetCaptionStatus
#define GSRRect_SetFocusStatus				GShape_SetFocusStatus
#define GSRRect_GetFocusStatus				GShape_GetFocusStatus
#define GSRRect_SetStyleStatus				GShape_SetStyleStatus
#define GSRRect_GetStyleStatus				GShape_GetStyleStatus
#define GSRRect_SetParent					GShape_SetParent
#define GSRRect_GetParent					GShape_GetParent
#define GSRRect_SetFocusInformation			GShape_SetFocusInformation
#define GSRRect_GetFocusInformation			GShape_GetFocusInformation
#define GSRRect_Create						GShape_Create
#define GSRRect_Delete						GShape_Delete
#define GSRRect_Paint						GShape_Paint
#define GSRRect_OnNcDraw					GShape_OnNcDraw
#define GSRRect_AddRefreshRect				GShape_AddRefreshRect
#define GSRRect_MouseMove					GShape_MouseMove
#define GSRRect_OnMouseMove					GShape_OnMouseMove
#define GSRRect_OnNcMouseMove				GShape_OnNcMouseMove
#define GSRRect_LButtonPress				GShape_LButtonPress
#define GSRRect_OnLButtonPress				GShape_OnLButtonPress
#define GSRRect_OnNcLButtonPress			GShape_OnNcLButtonPress
#define GSRRect_LButtonRelease				GShape_LButtonRelease
#define GSRRect_OnLButtonRelease			GShape_OnLButtonRelease
#define GSRRect_OnNcLButtonRelease			GShape_OnNcLButtonRelease
#define GSRRect_RButtonPress				GShape_RButtonPress
#define GSRRect_OnRButtonPress				GShape_OnRButtonPress
#define GSRRect_OnNcRButtonPress			GShape_OnNcRButtonPress
#define GSRRect_RButtonRelease				GShape_RButtonRelease
#define GSRRect_OnRButtonRelease			GShape_OnRButtonRelease
#define GSRRect_OnNcRButtonRelease			GShape_OnNcRButtonRelease
#define GSRRect_KeyPress					GShape_KeyPress
#define GSRRect_KeyRelease					GShape_KeyRelease
#define GSRRect_SetFocus					GShape_SetFocus
#define GSRRect_KillFocus					GShape_KillFocus
#define GSRRect_Timer						GShape_Timer
#define GSRRect_User						GShape_User
#define GSRRect_Char						GShape_Char
#define GSRRect_Close						GShape_Close
#define GSRRect_DeleteChild					GShape_DeleteChild
#define GSRRect_SetMemorySpace				GShape_SetMemorySpace
#define GSRRect_GetMemorySpace				GShape_GetMemorySpace
#define GSRRect_ClientToScreen				GShape_ClientToScreen
#define GSRRect_SetPenColor					GShape_SetPenColor
#define GSRRect_GetPenColor					GShape_GetPenColor
#define GSRRect_SetPenDash					GShape_SetPenDash
#define GSRRect_GetPenDash					GShape_GetPenDash
#define GSRRect_SetPenSize					GShape_SetPenSize
#define GSRRect_GetPenSize					GShape_GetPenSize
#define GSRRect_SetBrush					GShape_SetBrush
#define GSRRect_GetBrush					GShape_GetBrush
#define GSRRect_SetDrawAttribute			GShape_SetDrawAttribute
#define GSRRect_SetDrawForceStatus			GShape_SetDrawForceStatus
#define GSRRect_GetDrawForceStatus			GShape_GetDrawForceStatus
#define GSRRect_SetRedrawStatus				GShape_SetRedrawStatus
#define GSRRect_GetRedrawStatus				GShape_GetRedrawStatus
#define GSRRect_ClearDrawStatus				GShape_ClearDrawStatus
#define GSRRect_AddDirtyRect				GShape_AddDirtyRect
#define GSRRect_SetPrevTimerObject			GShape_SetPrevTimerObject
#define GSRRect_GetPrevTimerObject			GShape_GetPrevTimerObject
#define GSRRect_SetNextTimerObject			GShape_SetNextTimerObject
#define GSRRect_GetNextTimerObject			GShape_GetNextTimerObject

#define GSRRect_AddDirtyRectLayer			GShape_AddDirtyRectLayer			
#define GSRRect_SetDrawForceStatusLayer		GShape_SetDrawForceStatusLayer
#define GSRRect_GetDrawForceStatusLayer		GShape_GetDrawForceStatusLayer
#define GSRRect_SetRedrawStatusLayer		GShape_SetRedrawStatusLayer
#define GSRRect_GetRedrawStatusLayer		GShape_GetRedrawStatusLayer
#define GSRRect_SetLayerID					GShape_SetLayerID
#define GSRRect_GetLayerID					GShape_GetLayerID
#define GSRRect_HoldImageData				GShape_HoldImageData
#define GSRRect_GetImageData				GShape_GetImageData
#define GSRRect_CleanImageData				GShape_CleanImageData
#define GSRRect_Active						GShape_Active
#define GSRRect_OnActive					GShape_OnActive
#define GSRRect_SetActiveStatus				GShape_SetActiveStatus
#define GSRRect_GetActiveStatus				GShape_GetActiveStatus

#define GSRRect_OnCreate					GShape_OnCreate
#define GSRRect_PreDelete					GShape_PreDelete
#define GSRRect_PreKeyPress					GShape_PreKeyPress
#define GSRRect_PreKeyRelease				GShape_PreKeyRelease
#define GSRRect_OnUser						GShape_OnUser
#define GSRRect_PrePress					GShape_PrePress
#define GSRRect_PreRelease					GShape_PreRelease
#define GSRRect_PrePaint					GShape_PrePaint
#define GSRRect_OnTimer						GShape_OnTimer

#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GSRRect_SetActiveCoordinate		GShape_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

/* GUIデータベース対応 >> */
#define	GSRRect_OnUpdateDB					GShape_OnUpdateDB
/* GUIデータベース対応 << */

#define GSRRect_IsMousePointInBounds		GShape_IsMousePointInBounds

#if		(_USE_OUTPUT_SELECT_ != 0)
#define	GSRRect_SetOutputSelect				GShape_SetOutputSelect
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

#ifdef __cplusplus
};
#endif

#endif /* _GSRRECT_H_ */
