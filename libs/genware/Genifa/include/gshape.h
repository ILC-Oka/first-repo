#ifndef _GSHAPE_H_
#define _GSHAPE_H_
#include <genifa.h>
#include <gwin.h>
#include <gbasewindow.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GShape GShape;

typedef struct GShape_VMT{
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
}GShape_VMT;

GDefClass( GShape, GBaseWindow )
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
	GBrush gbFillBrush;						/* 塗潰しブラシ	*/
GDefEnd

GShape *GWNewGShape( void );	/*  ILC 引数がない場合の宣言修正; */
const GShape_VMT *GWGetGShapeVMT( void );	/*  ILC 引数がない場合の宣言修正; */
short GWInitGShape( GShape* pSelf );
long GShape_MessageProcedure( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GShape_CallBackMessageProcedure( void* pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
short GShape_ImportProperty( void* pSelf, const GBaseWindowProperty *pImport );
void GShape_ExportProperty( void* pSelf, GBaseWindowProperty *pExport );
void GShape_Paint( void * pSelf, GWDC *pDC );
void GShape_SetPenColor( void* pSelf, GColor gcColor );
GColor GShape_GetPenColor( void* pSelf );
void GShape_SetPenDash(  void* pSelf, unsigned short usPenDash );
unsigned short GShape_GetPenDash( void* pSelf );
void GShape_SetPenSize(  void* pSelf, unsigned short usPenSize );
unsigned short GShape_GetPenSize( void* pSelf );
void GShape_SetBrush(  void* pSelf, GBrush *pBrush );
GBrush* GShape_GetBrush( void* pSelf );
void GShape_SetDrawAttribute( void* pSelf, GWDC *pDC );
void GShape_AddRefreshRect( void* pSelf, GRect *pRefresh, short fErase );
#if		(_USE_OUTPUT_SELECT_ != 0)
short GShape_SetOutputSelect(void *pSelf, short nOutput, short nEnable);
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GShape_GetType						GBaseWindow_GetType
#define GShape_GetID						GBaseWindow_GetID
#define GShape_GetXPosition					GBaseWindow_GetXPosition
#define GShape_GetYPosition					GBaseWindow_GetYPosition
#define GShape_GetPosition					GBaseWindow_GetPosition
#define GShape_GetWidth						GBaseWindow_GetWidth
#define GShape_GetHeight					GBaseWindow_GetHeight
#define GShape_GetSize						GBaseWindow_GetSize
#define GShape_SetBounds					GBaseWindow_SetBounds
#define GShape_GetBounds					GBaseWindow_GetBounds
#define GShape_CalcClientRect				GBaseWindow_CalcClientRect
#define GShape_GetClientRect				GBaseWindow_GetClientRect
#define GShape_ClientToScreen				GBaseWindow_ClientToScreen
#define GShape_GetStyle						GBaseWindow_GetStyle
#define GShape_SetVisibleStatus				GBaseWindow_SetVisibleStatus
#define GShape_GetVisibleStatus				GBaseWindow_GetVisibleStatus
#define GShape_SetEnableStatus				GBaseWindow_SetEnableStatus
#define GShape_GetEnableStatus				GBaseWindow_GetEnableStatus
#define GShape_SetConsumableStatus			GBaseWindow_SetConsumableStatus
#define GShape_GetConsumableStatus			GBaseWindow_GetConsumableStatus
#define GShape_SetCaptionStatus				GBaseWindow_SetCaptionStatus
#define GShape_GetCaptionStatus				GBaseWindow_GetCaptionStatus
#define GShape_SetFocusStatus				GBaseWindow_SetFocusStatus
#define GShape_GetFocusStatus				GBaseWindow_GetFocusStatus
#define GShape_SetStyleStatus				GBaseWindow_SetStyleStatus
#define GShape_GetStyleStatus				GBaseWindow_GetStyleStatus
#define GShape_SetParent					GBaseWindow_SetParent
#define GShape_GetParent					GBaseWindow_GetParent
#define GShape_SetFocusInformation			GBaseWindow_SetFocusInformation
#define GShape_GetFocusInformation			GBaseWindow_GetFocusInformation
#define GShape_Create						GBaseWindow_Create
#define GShape_Delete						GBaseWindow_Delete
/* #define GShape_Paint						GBaseWindow_Paint */
#define GShape_OnDraw						GBaseWindow_OnDraw
#define GShape_OnNcDraw						GBaseWindow_OnNcDraw
#define GShape_MouseMove					GBaseWindow_MouseMove
#define GShape_OnMouseMove					GBaseWindow_OnMouseMove
#define GShape_OnNcMouseMove				GBaseWindow_OnNcMouseMove
#define GShape_LButtonPress					GBaseWindow_LButtonPress
#define GShape_OnLButtonPress				GBaseWindow_OnLButtonPress
#define GShape_OnNcLButtonPress				GBaseWindow_OnNcLButtonPress
#define GShape_LButtonRelease				GBaseWindow_LButtonRelease
#define GShape_OnLButtonRelease				GBaseWindow_OnLButtonRelease
#define GShape_OnNcLButtonRelease			GBaseWindow_OnNcLButtonRelease
#define GShape_RButtonPress					GBaseWindow_RButtonPress
#define GShape_OnRButtonPress				GBaseWindow_OnRButtonPress
#define GShape_OnNcRButtonPress				GBaseWindow_OnNcRButtonPress
#define GShape_RButtonRelease				GBaseWindow_RButtonRelease
#define GShape_OnRButtonRelease				GBaseWindow_OnRButtonRelease
#define GShape_OnNcRButtonRelease			GBaseWindow_OnNcRButtonRelease
#define GShape_KeyPress						GBaseWindow_KeyPress
#define GShape_KeyRelease					GBaseWindow_KeyRelease
#define GShape_SetFocus						GBaseWindow_SetFocus
#define GShape_KillFocus					GBaseWindow_KillFocus
#define GShape_Timer						GBaseWindow_Timer
#define GShape_User							GBaseWindow_User
#define GShape_Char							GBaseWindow_Char
#define GShape_Close						GBaseWindow_Close
#define GShape_DeleteChild					GBaseWindow_DeleteChild
#define GShape_ClientToScreen				GBaseWindow_ClientToScreen
#define GShape_SetMemorySpace				GBaseWindow_SetMemorySpace
#define GShape_GetMemorySpace				GBaseWindow_GetMemorySpace
#define GShape_SetDrawForceStatus			GBaseWindow_SetDrawForceStatus
#define GShape_GetDrawForceStatus			GBaseWindow_GetDrawForceStatus
#define GShape_SetRedrawStatus				GBaseWindow_SetRedrawStatus
#define GShape_GetRedrawStatus				GBaseWindow_GetRedrawStatus
#define GShape_ClearDrawStatus				GBaseWindow_ClearDrawStatus
#define GShape_AddDirtyRect					GBaseWindow_AddDirtyRect
#define GShape_SetPrevTimerObject			GBaseWindow_SetPrevTimerObject
#define GShape_GetPrevTimerObject			GBaseWindow_GetPrevTimerObject
#define GShape_SetNextTimerObject			GBaseWindow_SetNextTimerObject
#define GShape_GetNextTimerObject			GBaseWindow_GetNextTimerObject

#define GShape_AddDirtyRectLayer			GBaseWindow_AddDirtyRectLayer			
#define GShape_SetDrawForceStatusLayer		GBaseWindow_SetDrawForceStatusLayer
#define GShape_GetDrawForceStatusLayer		GBaseWindow_GetDrawForceStatusLayer
#define GShape_SetRedrawStatusLayer			GBaseWindow_SetRedrawStatusLayer
#define GShape_GetRedrawStatusLayer			GBaseWindow_GetRedrawStatusLayer
#define GShape_SetLayerID					GBaseWindow_SetLayerID
#define GShape_GetLayerID					GBaseWindow_GetLayerID
#define GShape_HoldImageData				GBaseWindow_HoldImageData
#define GShape_GetImageData					GBaseWindow_GetImageData
#define GShape_CleanImageData				GBaseWindow_CleanImageData
#define GShape_Active						GBaseWindow_Active
#define GShape_OnActive						GBaseWindow_OnActive
#define GShape_SetActiveStatus				GBaseWindow_SetActiveStatus
#define GShape_GetActiveStatus				GBaseWindow_GetActiveStatus

#define GShape_OnCreate						GBaseWindow_OnCreate
#define GShape_PreDelete					GBaseWindow_PreDelete
#define GShape_PreKeyPress					GBaseWindow_PreKeyPress
#define GShape_PreKeyRelease				GBaseWindow_PreKeyRelease
#define GShape_OnUser						GBaseWindow_OnUser
#define GShape_PrePress						GBaseWindow_PrePress
#define GShape_PreRelease					GBaseWindow_PreRelease
#define GShape_PrePaint						GBaseWindow_PrePaint
#define GShape_OnTimer						GBaseWindow_OnTimer
	
#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GShape_SetActiveCoordinate		GBaseWindow_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

/* GUIデータベース対応 >> */
#define	GShape_OnUpdateDB					GBaseWindow_OnUpdateDB
/* GUIデータベース対応 << */

#define GShape_IsMousePointInBounds			GBaseWindow_IsMousePointInBounds

#ifdef __cplusplus
};
#endif

#endif /* _GSHAPE_H_ */
