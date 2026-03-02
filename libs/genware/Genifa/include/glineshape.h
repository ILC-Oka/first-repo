#ifndef _GLINESHAPE_H_
#define _GLINESHAPE_H_
#include <genifa.h>
#include <gwin.h>
#include <gbasewindow.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GLineShape GLineShape;

typedef struct GLineShape_VMT{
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
}GLineShape_VMT;

GDefClass( GLineShape, GBaseWindow )
#if		(_USE_OUTPUT_SELECT_ != 0)
	unsigned short usOutputSelect;			/* 出力先選択		*/
											/*	0x0001:出力①	*/
											/*	0x0002:出力②	*/
											/*	0x0004:出力③	*/
											/*	:				*/
#endif/*((_USE_OUTPUT_SELECT_ != 0)*/
	GColor gcPenColor;						/* 線の色		*/
	unsigned short usPenSize;				/* 線の幅		*/
	unsigned short usPenDash;				/* 線種			*/
GDefEnd

GLineShape *GWNewGLineShape( void );	/*  ILC 引数がない場合の宣言修正; */
const GLineShape_VMT *GWGetGLineShapeVMT( void );	/*  ILC 引数がない場合の宣言修正; */
short GWInitGLineShape( GLineShape* pSelf );
long GLineShape_MessageProcedure( void*  pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GLineShape_CallBackMessageProcedure( void*  pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
short GLineShape_ImportProperty( void* pSelf, const GBaseWindowProperty *pImport );
void GLineShape_ExportProperty( void* pSelf, GBaseWindowProperty *pExport );
void GLineShape_Paint( void * pSelf, GWDC *pDC );
void GLineShape_SetPenColor( void* pSelf, GColor gcColor );
GColor GLineShape_GetPenColor( void* pSelf );
void GLineShape_SetPenDash(  void* pSelf, unsigned short usPenDash );
unsigned short GLineShape_GetPenDash( void* pSelf );
void GLineShape_SetPenSize(  void* pSelf, unsigned short usPenSize );
unsigned short GLineShape_GetPenSize( void* pSelf );
void GLineShape_SetDrawAttribute( void* pSelf, GWDC *pDC );
void GLineShape_AddRefreshRect( void* pSelf, GRect *pRefresh, short fErase );
#if		(_USE_OUTPUT_SELECT_ != 0)
short GLineShape_SetOutputSelect(void *pSelf, short nOutput, short nEnable);
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GLineShape_GetType						GBaseWindow_GetType
#define GLineShape_GetID						GBaseWindow_GetID
#define GLineShape_GetXPosition					GBaseWindow_GetXPosition
#define GLineShape_GetYPosition					GBaseWindow_GetYPosition
#define GLineShape_GetPosition					GBaseWindow_GetPosition
#define GLineShape_GetWidth						GBaseWindow_GetWidth
#define GLineShape_GetHeight					GBaseWindow_GetHeight
#define GLineShape_GetSize						GBaseWindow_GetSize
#define GLineShape_SetBounds					GBaseWindow_SetBounds
#define GLineShape_GetBounds					GBaseWindow_GetBounds
#define GLineShape_CalcClientRect				GBaseWindow_CalcClientRect
#define GLineShape_GetClientRect				GBaseWindow_GetClientRect
#define GLineShape_ClientToScreen				GBaseWindow_ClientToScreen
#define GLineShape_GetStyle						GBaseWindow_GetStyle
#define GLineShape_SetVisibleStatus				GBaseWindow_SetVisibleStatus
#define GLineShape_GetVisibleStatus				GBaseWindow_GetVisibleStatus
#define GLineShape_SetEnableStatus				GBaseWindow_SetEnableStatus
#define GLineShape_GetEnableStatus				GBaseWindow_GetEnableStatus
#define GLineShape_SetConsumableStatus			GBaseWindow_SetConsumableStatus
#define GLineShape_GetConsumableStatus			GBaseWindow_GetConsumableStatus
#define GLineShape_SetCaptionStatus				GBaseWindow_SetCaptionStatus
#define GLineShape_GetCaptionStatus				GBaseWindow_GetCaptionStatus
#define GLineShape_SetFocusStatus				GBaseWindow_SetFocusStatus
#define GLineShape_GetFocusStatus				GBaseWindow_GetFocusStatus
#define GLineShape_SetStyleStatus				GBaseWindow_SetStyleStatus
#define GLineShape_GetStyleStatus				GBaseWindow_GetStyleStatus
#define GLineShape_SetParent					GBaseWindow_SetParent
#define GLineShape_GetParent					GBaseWindow_GetParent
#define GLineShape_SetFocusInformation			GBaseWindow_SetFocusInformation
#define GLineShape_GetFocusInformation			GBaseWindow_GetFocusInformation
#define GLineShape_Create						GBaseWindow_Create
#define GLineShape_Delete						GBaseWindow_Delete
/* #define GLineShape_Paint						GBaseWindow_Paint */
#define GLineShape_OnDraw						GBaseWindow_OnDraw
#define GLineShape_OnNcDraw						GBaseWindow_OnNcDraw
#define GLineShape_MouseMove					GBaseWindow_MouseMove
#define GLineShape_OnMouseMove					GBaseWindow_OnMouseMove
#define GLineShape_OnNcMouseMove				GBaseWindow_OnNcMouseMove
#define GLineShape_LButtonPress					GBaseWindow_LButtonPress
#define GLineShape_OnLButtonPress				GBaseWindow_OnLButtonPress
#define GLineShape_OnNcLButtonPress				GBaseWindow_OnNcLButtonPress
#define GLineShape_LButtonRelease				GBaseWindow_LButtonRelease
#define GLineShape_OnLButtonRelease				GBaseWindow_OnLButtonRelease
#define GLineShape_OnNcLButtonRelease			GBaseWindow_OnNcLButtonRelease
#define GLineShape_RButtonPress					GBaseWindow_RButtonPress
#define GLineShape_OnRButtonPress				GBaseWindow_OnRButtonPress
#define GLineShape_OnNcRButtonPress				GBaseWindow_OnNcRButtonPress
#define GLineShape_RButtonRelease				GBaseWindow_RButtonRelease
#define GLineShape_OnRButtonRelease				GBaseWindow_OnRButtonRelease
#define GLineShape_OnNcRButtonRelease			GBaseWindow_OnNcRButtonRelease
#define GLineShape_KeyPress						GBaseWindow_KeyPress
#define GLineShape_KeyRelease					GBaseWindow_KeyRelease
#define GLineShape_SetFocus						GBaseWindow_SetFocus
#define GLineShape_KillFocus					GBaseWindow_KillFocus
#define GLineShape_Timer						GBaseWindow_Timer
#define GLineShape_User							GBaseWindow_User
#define GLineShape_Char							GBaseWindow_Char
#define GLineShape_Close						GBaseWindow_Close
#define GLineShape_DeleteChild					GBaseWindow_DeleteChild
#define GLineShape_ClientToScreen				GBaseWindow_ClientToScreen
#define GLineShape_SetMemorySpace				GBaseWindow_SetMemorySpace
#define GLineShape_GetMemorySpace				GBaseWindow_GetMemorySpace
#define GLineShape_SetDrawForceStatus			GBaseWindow_SetDrawForceStatus
#define GLineShape_GetDrawForceStatus			GBaseWindow_GetDrawForceStatus
#define GLineShape_SetRedrawStatus				GBaseWindow_SetRedrawStatus
#define GLineShape_GetRedrawStatus				GBaseWindow_GetRedrawStatus
#define GLineShape_ClearDrawStatus				GBaseWindow_ClearDrawStatus
#define GLineShape_AddDirtyRect					GBaseWindow_AddDirtyRect
#define GLineShape_SetPrevTimerObject			GBaseWindow_SetPrevTimerObject
#define GLineShape_GetPrevTimerObject			GBaseWindow_GetPrevTimerObject
#define GLineShape_SetNextTimerObject			GBaseWindow_SetNextTimerObject
#define GLineShape_GetNextTimerObject			GBaseWindow_GetNextTimerObject
#define GLineShape_AddDirtyRectLayer			GBaseWindow_AddDirtyRectLayer
#define GLineShape_SetDrawForceStatusLayer		GBaseWindow_SetDrawForceStatusLayer
#define GLineShape_GetDrawForceStatusLayer		GBaseWindow_GetDrawForceStatusLayer
#define GLineShape_SetRedrawStatusLayer			GBaseWindow_SetRedrawStatusLayer
#define GLineShape_GetRedrawStatusLayer			GBaseWindow_GetRedrawStatusLayer
#define GLineShape_SetLayerID					GBaseWindow_SetLayerID
#define GLineShape_GetLayerID					GBaseWindow_GetLayerID
#define GLineShape_HoldImageData				GBaseWindow_HoldImageData
#define GLineShape_GetImageData					GBaseWindow_GetImageData
#define GLineShape_CleanImageData				GBaseWindow_CleanImageData
#define GLineShape_Active						GBaseWindow_Active
#define GLineShape_OnActive						GBaseWindow_OnActive
#define GLineShape_SetActiveStatus				GBaseWindow_SetActiveStatus
#define GLineShape_GetActiveStatus				GBaseWindow_GetActiveStatus

#define GLineShape_OnCreate						GBaseWindow_OnCreate
#define GLineShape_PreDelete					GBaseWindow_PreDelete
#define GLineShape_PreKeyPress					GBaseWindow_PreKeyPress
#define GLineShape_PreKeyRelease				GBaseWindow_PreKeyRelease
#define GLineShape_OnUser						GBaseWindow_OnUser
#define GLineShape_PrePress						GBaseWindow_PrePress
#define GLineShape_PreRelease					GBaseWindow_PreRelease
#define GLineShape_PrePaint						GBaseWindow_PrePaint
#define GLineShape_OnTimer						GBaseWindow_OnTimer
#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GLineShape_SetActiveCoordinate		GBaseWindow_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
/* GUIデータベース対応 >> */
#define	GLineShape_OnUpdateDB					GBaseWindow_OnUpdateDB
/* GUIデータベース対応 << */
#define GLineShape_IsMousePointInBounds			GBaseWindow_IsMousePointInBounds

#ifdef __cplusplus
};
#endif

#endif /* _GLINESHAPE_H_ */
