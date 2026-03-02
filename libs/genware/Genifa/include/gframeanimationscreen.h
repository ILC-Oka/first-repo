#ifndef _GFRAMEANIMATIONSCREEN_H_
#define _GFRAMEANIMATIONSCREEN_H_
#include <genifa.h>
#include <gwin.h>
#include <gscreen.h>
#include <gevent.h>
#include <gpanel.h>
#include <geffect.h>
#include <gframeanimationframe.h>

#ifdef __cplusplus
extern "C" {
#endif

#define GDefCreateEffectInstanceClass( type, effectbit, classname, newfunc )\
	case type:\
		{\
			classname *pInstance = newfunc();\
			if( pInstance == NULL ) return NULL;\
			GWGetVmt( classname##_VMT, pInstance )->SetMemorySpace( pInstance, ucMemorySpaceType, ucMemorySpacePlane );\
			GWGetVmt( classname##_VMT, pInstance )->SetEffectBit( pInstance, effectbit );\
			GWGetVmt( classname##_VMT, pInstance )->ImportProperty( pInstance, pProperty, ulKeyFrameNum, pKeyFrame );\
			return (void*)pInstance;\
		}\

#define GDefCreateFrameAnimationInstanceClass( type, effectbit, classname, newfunc )\
	case type:\
		{\
			classname *pInstance = newfunc();\
			if( pInstance == NULL ) return NULL;\
			GWGetVmt( classname##_VMT, pInstance )->SetMemorySpace( pInstance, ucMemorySpaceType, ucMemorySpacePlane );\
			GWGetVmt( classname##_VMT, pInstance )->ImportProperty( pInstance, pProperty );\
			return (void*)pInstance;\
		}\

#define GClassCreateFrameAnimationInstance( classname )\
void *classname##_CreateFrameAnimationInstance(    void *pSelf,\
		unsigned short usType, void *pProperty, unsigned long ulKeyFrameNum, GKeyFrameProperty *pKeyFrame, unsigned char ucMemorySpaceType, unsigned char ucMemorySpacePlane )\
{\
	if( pSelf == NULL ){\
		return NULL;\
	}\
	GWGetVmt( GScreen_VMT, pSelf )->SetMemorySpace( pSelf, ucMemorySpaceType, ucMemorySpacePlane );\
	switch(usType){\
		case NOT_USE_CASE :\
		break;\
			
#define GEndClassCreateFrameAnimationInstance()\
		default:\
			break;\
	}\
	return NULL;\
}\

typedef struct GFrameAnimationScreen GFrameAnimationScreen;

typedef struct GFrameAnimationScreen_VMT{
	/* GScreen	>> */
	/* GBaseWindow	>> */
	long (*MessageProcedure)( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
	long (*CallBackMessageProcedure)( void* pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
	unsigned short (*GetType)( void* pSelf );
	unsigned short (*GetID)( void* pSelf );
	short (*GetXPosition)( void* pSelf );
	short (*GetYPosition)( void* pSelf );
	void (*GetPosition)( void* pSelf, GPoint *pPosition );
	short (*GetWidth)( void* pSelf );
	short (*GetHeight)( void* pSelf );
	void (*GetSize)( void* pSelf, GPoint *pSize );
	void (*SetBounds)( void* pSelf, GRect *pBounds );
	void (*GetBounds)( void* pSelf, GRect *pBounds );
	void (*CalcClinetRect)(  void* pSelf, GRect *pClient );
	void (*GetClientRect)( void *pSelf, GRect *pClient );
	void (*ClientToScreen)( void *pSelf, GRect *pRect );
	unsigned long (*GetStyle)(  void *pSelf );
	void (*SetVisibleStatus)( void *pSelf, short fStatus );
	short (*GetVisibleStatus)( void *pSelf );
	void (*SetEnableStatus)( void *pSelf, short fStatus );
	short (*GetEnableStatus)( void *pSelf );
	void (*SetConsumableStatus)( void *pSelf, short fStatus );
	short (*GetConsumableStatus)( void *pSelf );
	void (*SetCaptionStatus)( void *pSelf, short fStatus );
	short (*GetCaptionStatus)( void *pSelf );
	void (*SetFocusStatus)( void *pSelf, short fStatus );
	short (*GetFocusStatus)( void *pSelf );
	void (*SetStyleStatus)( void* pSelf, unsigned long ulStyle, short fStatus );
	short (*GetStyleStatus)( void* pSelf, unsigned long ulStyle );
	void (*SetParent)( void* pSelf, GBaseWindow *pParent);
	GBaseWindow* (*GetParent)( void* pSelf );
	void (*SetFocusInformation)( void * pSelf, GFocusInformation *pFocusInfo );
	GFocusInformation *(*GetFocusInformation)( void * pSelf );
	short (*Create)( void *pSelf, GBaseWindow *pParent );
	void (*Delete)( void *pSelf );
	short (*ImportProperty)( void *pSelf, const GBaseWindowProperty *pProperty );
	void (*ExportProperty)( void *pSelf, GBaseWindowProperty *pProperty );
	void (*Paint)( void *pSelf, GWDC *pDC );
	void (*OnDraw)( void *pSelf, GWDC *pDC );
	void (*OnNcDraw)( void *pSelf, GWDC *pDC );
	void (*AddRefreshRect)( void *pSelf, GRect *pRefresh, short nErase );
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	long (*MouseMove)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnMouseMove)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcMouseMove)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */
	long (*LButtonPress)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnLButtonPress)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcLButtonPress)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*LButtonRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnLButtonRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnNcLButtonRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
#ifdef _ENABLE_RBUTTON_
	long (*RButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnRButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcRButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*RButtonRelease)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnRButtonRelease)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnNcRButtonRelease)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	long (*KeyPress)( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
	void (*KeyRelease)( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
	void (*SetFocus)( void *pSelf );
	void (*KillFocus)( void *pSelf );
	void (*Timer)( void *pSelf, unsigned short usTimerID );
	long (*User)( void *pSelf, long lLParam, long lUParam );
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

	GBaseWindow *(*CreateInstance)( void *pSelf, unsigned short usType, const GBaseWindowProperty *pImport,	GBaseWindow *pParent );
	short (*ShowPanel)( void *pSelf, long lPage );
	short (*CreateGWindow)( void* pSelf, long lPage );
	long (*DispatchMessage)( void *pSelf, GEventMessage *gemMsg );
	GPanel* (*AttachPanel)( void *pSelf, GPanel *pPanel );
	GPanel* (*GetPanel)( void *pSelf );
#ifndef _DISABLE_POINTING_DEVICE_
	long (*LButtonPressPanel)( void *pSelf,unsigned long ulStatus, GPoint gptPoint );
#ifdef _ENABLE_RBUTTON_
	long (*RButtonPressPanel)( void* pSelf,unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	void (*DrawPanel)( void *pSelf,GWDC *pDC );
	void (*DrawBackGround)( void *pSelf, GWDC *pDC );
	void (*ChangeFocus)( void *pSelf, GBaseWindow *pNewObject );
	GBaseWindow *(*GetFocus)( void *pSelf );
	void (*DrawFrame)( void* pSelf,GWDC *pDC );
#ifndef _DISABLE_POINTING_DEVICE_
	long (*LButtonPressFrame)( void* pSelf,unsigned long ulStatus, GPoint gptPoint );
#ifdef _ENABLE_RBUTTON_
	long (*RButtonPressFrame)( void* pSelf,unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	short (*AddWindow)( void *pSelf, GWindow *pWindow );
	GFrame *(*GetFrame)( void *pSelf );
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	long (*MouseMoveFrame)( void* pSelf,unsigned long ulStatus, GPoint gptPoint );
	long (*MouseMovePanel)( void* pSelf,unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	void (*SetBackGroundDesign)( void *pSelf, GDesign *pDesign );
	GDesign* (*GetBackGroundDesign)( void *pSelf );
	void (*SetSystemFontID)( void *pSelf, unsigned short usID );
	unsigned short (*GetSystemFontID)( void *pSelf );
/* 色環境 2007/06/14 >> */	
	void (*SetSystemBorderID)( void *pSelf, unsigned short usLayerID, unsigned short usID );
	unsigned short (*GetSystemBorderID)( void *pSelf, unsigned short usLayerID );
	void (*SetSystemForeColor)( void *pSelf, unsigned short usLayerID, GColor gcColor );
	GColor (*GetSystemForeColor)( void *pSelf, unsigned short usLayerID );
	void (*SetSystemBackColor)( void *pSelf, unsigned short usLayerID, GColor gcColor );
	GColor (*GetSystemBackColor)( void *pSelf, unsigned short usLayerID );
	void (*SetSystemActiveColor)( void *pSelf, unsigned short usLayerID, GColor gcColor );
	GColor (*GetSystemActiveColor)( void *pSelf, unsigned short usLayerID );
	void (*SetSystemInactiveColor)( void *pSelf, unsigned short usLayerID, GColor gcColor );
	GColor (*GetSystemInactiveColor)( void *pSelf, unsigned short usLayerID );
/* 色環境 2007/06/14 << */	
	GWDC *(*GetWDC)( void *pSelf);
	short (*ModalGWindow)( void* pSelf, long lPage );
	void (*SetPanelPlane)(  void *pSelf, unsigned char ucIndex, unsigned char ucFlag );
	unsigned char (*GetPanelPlane)( void *pSelf, unsigned char ucIndex );
	void (*SetWindowPlane)( void *pSelf, unsigned char ucIndex, unsigned char ucFlag );
	unsigned char (*GetWindowPlane)( void *pSelf, unsigned char ucIndex );
	void (*SetSystemStatus)( void *pSelf, unsigned long ulSystem, short fStatus );
	short (*GetSystemStatus)( void *pSelf, unsigned long ulSystem );
	void (*SetExitStatus)( void *pSelf, short fStatus );
	short (*GetExitStatus)( void *pSelf );
	GWindow* (*LoadGWindow)( void *pSelf, long lPage );
	short (*DoModal)( void *pSelf, GWindow *pWindow, long lLParam, long lUParam );
	void (*OnDrawWindow)( void *pSelf, GWDC *pDC, long lStart, long lEnd, long lNow, GBaseWindow **pWinArray, GRect *pClip );
	void (*SetPaletteStatus)( void *pSelf, short nStatus );
	short (*GetPaletteStatus)( void *pSelf );
	void (*SetSystemPaletteID)( void *pSelf, unsigned short usID );
	unsigned short (*GetSystemPaletteID)( void *pSelf );
	void (*SetPaletteColors)( void *pSelf, unsigned short usPaletteColors );
	unsigned short (*GetPaletteColors)( void *pSelf );
	void (*SetSystemPalette)( void *pSelf );
	void (*AddTimerObject)( void *pSelf, GBaseWindow *pObject );
	void (*RemoveTimerObject)( void *pSelf, GBaseWindow *pObject );
	void (*SetEventSearchStatus)( void *pSelf, unsigned char ucEventSearch );
	unsigned char (*GetEventSearchStatus)( void *pSelf );
#ifndef	_DISABLE_GLAYER_
	void (*SetLayerStatus)( void *pSelf, short nStatus );		/* 設定	*/
	short (*GetLayerStatus)( void *pSelf );						/* 取得	*/
#endif /* _DISABLE_GLAYER_ */
	short (*CheckTransparentWindow)( void *pSelf, GWindow *pWindow );
	void (*AddBaseTimerControl)( void *pSelf );
	void (*RemoveBaseTimerControl)( void *pSelf );
#if		(_USE_MULTI_COORDINATE_ != 0)
	short (*GetActiveCoordinate)(void *pSelf);
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
#if		(_USE_OUTPUT_SELECT_ != 0)
	short (*SetBaseOutput)(void *pSelf, short nBaseOutput);
	short (*SetUniqueOutput)(void *pSelf, short nOutput,short nEnable);
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
	/* GUIデータベース対応 */
	long (*OnRequestUpdataDB)( void *pSelf, unsigned short usMessage, long lLParam, long lUParam );		/* GUIデータベース更新要求 */
	unsigned long (*GetBaseTimerInterval)( void *pSelf );		/* ベースタイマ更新間隔取得 */
	void (*SetReleaseType) (void *pSelf, unsigned char ucType);
	void (*GetReleaseType) (void *pSelf, unsigned char *ucType );
	void (*SetLButtonPressObject)(void *pSelf, GBaseWindow *pChild );
	GBaseWindow* (*GetLButtonPressObject)( void *pSelf );
	void (*SetPrevLButtonPressObject)(void *pSelf, GBaseWindow *pChild );
	GBaseWindow* (*GetPrevLButtonPressObject)( void *pSelf );
	GBaseWindow* (*GetKeyPressObject)( void *pSelf );			/* 取得 */
	void (*ChangeKeyPressObject)( void *pSelf, GBaseWindow* pObject);/* 切換 */
	GDBChgMgr* (*GetDBChgMgr)(void *pSelf ); /* GUIデータベース変化管理取得 */
	void (*SetCursorType) (void *pSelf, unsigned char ucType);
	unsigned char (*GetCursorType) (void *pSelf);		
	/* GScreen	<< */

	void* (*CreateFrameAnimationInstance)( void *pSelf, unsigned short usType, void *pProperty, unsigned long ulKeyFrameNum, GKeyFrameProperty *pKeyFrame, unsigned char ucMemorySpaceType, unsigned char ucMemorySpacePlane  );
	void (*SetFPS)( void *pSelf, unsigned char ucFPS );
	unsigned char (*GetFPS)( void *pSelf );
	void (*SetPriority)( void *pSelf, unsigned char ucPriority );
	unsigned char (*GetPriority)( void *pSelf );
}GFrameAnimationScreen_VMT;

GDefClass( GFrameAnimationScreen, GScreen )
	long lFrameAnimationInterval;		/* フレームアニメーション更新間隔			*/
	GSystemTime stPrevUpdateTime;		/* 前回更新時間								*/
	unsigned char ucFPS;				/* フレームアニメーション更新フレーム/1秒	*/
	unsigned char ucPriority;			/* 時間優先／コマ数優先識別					*/
	unsigned char ucReserved2;
	unsigned char ucReserved3;
	GFrameAnimationFrame gfafFrame;		/* フレームアニメーション対応フレーム		*/
	unsigned long ulFrameAnimationNum;	/* 動作中のフレームアニメーションの数		*/

	HGDRAW hVDraw;						/* 仮想VRAM用描画ハンドル					*/
	GWDC *pVDC;							/* 仮想VRAM用描画コンテキスト				*/
	HGVRAM hVVram;						/* 仮想VRAMハンドル							*/
	HGDRAW hVWDraw;						/* 仮想VRAM用描画ハンドル					*/
	GWDC *pVWDC;							/* 仮想VRAM用描画コンテキスト				*/
	HGVRAM hVWVram;						/* 仮想VRAMハンドル							*/
GDefEnd

GFrameAnimationScreen *GWNewGFrameAnimationScreen( void );
const GFrameAnimationScreen_VMT *GWGetGFrameAnimationScreenVMT( void );
short GWInitGFrameAnimationScreen( GFrameAnimationScreen* pSelf );
long GFrameAnimationScreen_MessageProcedure( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
void* GFrameAnimationScreen_CreateFrameAnimationInstance( void *pSelf, unsigned short usType, void *pProperty, unsigned long ulKeyFrameNum, GKeyFrameProperty *pKeyFrame, unsigned char ucMemorySpaceType, unsigned char ucMemorySpacePlane  );
void GFrameAnimationScreen_Timer( void *pSelf, unsigned short nTimerID );
short GFrameAnimationScreen_ImportProperty( void *pSelf, const GBaseWindowProperty *pImport );
short GFrameAnimationScreen_Create( void *pSelf, GBaseWindow *pParent );
void GFrameAnimationScreen_SetFPS( void *pSelf, unsigned char ucFPS );
unsigned char GFrameAnimationScreen_GetFPS( void *pSelf );
void GFrameAnimationScreen_SetPriority( void *pSelf, unsigned char ucPriority );
unsigned char GFrameAnimationScreen_GetPriority( void *pSelf );
long GFrameAnimationScreen_LButtonPressFrame( void* pSelf,unsigned long ulStatus, GPoint gptPoint );

GFrame *GFrameAnimationScreen_GetFrame( void *pSelf );
short GFrameAnimationScreen_AddWindow( void *pSelf, GWindow *pWindow );
void GFrameAnimationScreen_DrawFrame( void* pSelf,GWDC *pDC );
long GFrameAnimationScreen_OnLButtonPress(  void* pSelf, unsigned long ulStatus, GPoint gptPoint );
long GFrameAnimationScreen_LButtonPress(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );

/* 専用の処理を作らない関数は関数名の定義をしておくこと */
/* #define GFrameAnimationScreen_MessageProcedure		GScreen_MessageProcedure */
#define GFrameAnimationScreen_CallBackMessageProcedure	GScreen_CallBackMessageProcedure
#define GFrameAnimationScreen_GetType					GScreen_GetType
#define GFrameAnimationScreen_GetID						GScreen_GetID
#define GFrameAnimationScreen_GetXPosition				GScreen_GetXPosition
#define GFrameAnimationScreen_GetYPosition				GScreen_GetYPosition
#define GFrameAnimationScreen_GetPosition				GScreen_GetPosition
#define GFrameAnimationScreen_GetWidth					GScreen_GetWidth
#define GFrameAnimationScreen_GetHeight					GScreen_GetHeight
#define GFrameAnimationScreen_GetSize					GScreen_GetSize
#define GFrameAnimationScreen_SetBounds					GScreen_SetBounds
#define GFrameAnimationScreen_GetBounds					GScreen_GetBounds
#define GFrameAnimationScreen_CalcClientRect			GScreen_CalcClientRect
#define GFrameAnimationScreen_GetClientRect				GScreen_GetClientRect
#define GFrameAnimationScreen_ClientToScreen			GScreen_ClientToScreen
#define GFrameAnimationScreen_GetStyle					GScreen_GetStyle
#define GFrameAnimationScreen_SetVisibleStatus			GScreen_SetVisibleStatus
#define GFrameAnimationScreen_GetVisibleStatus			GScreen_GetVisibleStatus
#define GFrameAnimationScreen_SetEnableStatus			GScreen_SetEnableStatus
#define GFrameAnimationScreen_GetEnableStatus			GScreen_GetEnableStatus
#define GFrameAnimationScreen_SetConsumableStatus		GScreen_SetConsumableStatus
#define GFrameAnimationScreen_GetConsumableStatus		GScreen_GetConsumableStatus
#define GFrameAnimationScreen_SetCaptionStatus			GScreen_SetCaptionStatus
#define GFrameAnimationScreen_GetCaptionStatus			GScreen_GetCaptionStatus
#define GFrameAnimationScreen_SetFocusStatus			GScreen_SetFocusStatus
#define GFrameAnimationScreen_GetFocusStatus			GScreen_GetFocusStatus
#define GFrameAnimationScreen_SetStyleStatus			GScreen_SetStyleStatus
#define GFrameAnimationScreen_GetStyleStatus			GScreen_GetStyleStatus
/* #define GFrameAnimationScreen_ImportProperty			GScreen_ImportProperty */
#define GFrameAnimationScreen_ExportProperty			GScreen_ExportProperty
#define GFrameAnimationScreen_SetParent					GScreen_SetParent
#define GFrameAnimationScreen_GetParent					GScreen_GetParent
#define GFrameAnimationScreen_SetFocusInformation		GScreen_SetFocusInformation
#define GFrameAnimationScreen_GetFocusInformation		GScreen_GetFocusInformation
/* #define GFrameAnimationScreen_Create					GScreen_Create */
#define GFrameAnimationScreen_Delete					GScreen_Delete
#define GFrameAnimationScreen_Paint						GScreen_Paint
#define GFrameAnimationScreen_OnDraw					GScreen_OnDraw
#define GFrameAnimationScreen_OnNcDraw					GScreen_OnNcDraw
#define GFrameAnimationScreen_AddRefreshRect			GScreen_AddRefreshRect
#define GFrameAnimationScreen_MouseMove					GScreen_MouseMove
#define GFrameAnimationScreen_OnMouseMove				GScreen_OnMouseMove
#define GFrameAnimationScreen_OnNcMouseMove				GScreen_OnNcMouseMove
/* #define GFrameAnimationScreen_LButtonPress				GScreen_LButtonPress */
/* #define GFrameAnimationScreen_OnLButtonPress			GScreen_OnLButtonPress */
#define GFrameAnimationScreen_OnNcLButtonPress			GScreen_OnNcLButtonPress
#define GFrameAnimationScreen_LButtonRelease			GScreen_LButtonRelease
#define GFrameAnimationScreen_OnLButtonRelease			GScreen_OnLButtonRelease
#define GFrameAnimationScreen_OnNcLButtonRelease		GScreen_OnNcLButtonRelease
#define GFrameAnimationScreen_RButtonPress				GScreen_RButtonPress
#define GFrameAnimationScreen_OnRButtonPress			GScreen_OnRButtonPress
#define GFrameAnimationScreen_OnNcRButtonPress			GScreen_OnNcRButtonPress
#define GFrameAnimationScreen_RButtonRelease			GScreen_RButtonRelease
#define GFrameAnimationScreen_OnRButtonRelease			GScreen_OnRButtonRelease
#define GFrameAnimationScreen_OnNcRButtonRelease		GScreen_OnNcRButtonRelease
#define GFrameAnimationScreen_KeyPress					GScreen_KeyPress
#define GFrameAnimationScreen_KeyRelease				GScreen_KeyRelease
#define GFrameAnimationScreen_SetFocus					GScreen_SetFocus
#define GFrameAnimationScreen_KillFocus					GScreen_KillFocus
/* #define GFrameAnimationScreen_Timer						GScreen_Timer */
#define GFrameAnimationScreen_User						GScreen_User
#define GFrameAnimationScreen_Char						GScreen_Char
#define GFrameAnimationScreen_Close						GScreen_Close
#define GFrameAnimationScreen_DeleteChild				GScreen_DeleteChild
#define GFrameAnimationScreen_ClientToScreen			GScreen_ClientToScreen
#define GFrameAnimationScreen_SetMemorySpace			GScreen_SetMemorySpace
#define GFrameAnimationScreen_GetMemorySpace			GScreen_GetMemorySpace
#define GFrameAnimationScreen_SetDrawForceStatus 		GScreen_SetDrawForceStatus
#define GFrameAnimationScreen_GetDrawForceStatus 		GScreen_GetDrawForceStatus
#define GFrameAnimationScreen_SetRedrawStatus 			GScreen_SetRedrawStatus
#define GFrameAnimationScreen_GetRedrawStatus 			GScreen_GetRedrawStatus
#define GFrameAnimationScreen_ClearDrawStatus 			GScreen_ClearDrawStatus
#define GFrameAnimationScreen_AddDirtyRect 				GScreen_AddDirtyRect
#define GFrameAnimationScreen_SetPrevTimerObject GScreen_SetPrevTimerObject
#define GFrameAnimationScreen_GetPrevTimerObject GScreen_GetPrevTimerObject
#define GFrameAnimationScreen_SetNextTimerObject GScreen_SetNextTimerObject
#define GFrameAnimationScreen_GetNextTimerObject GScreen_GetNextTimerObject

#define	GFrameAnimationScreen_DispatchMessage			GScreen_DispatchMessage
#define	GFrameAnimationScreen_AttachPanel				GScreen_AttachPanel
#define	GFrameAnimationScreen_GetPanel					GScreen_GetPanel
#define	GFrameAnimationScreen_LButtonPressPanel			GScreen_LButtonPressPanel
#define	GFrameAnimationScreen_LButtonReleasePanel		GScreen_LButtonReleasePanel
#define	GFrameAnimationScreen_RButtonPressPanel			GScreen_RButtonPressPanel
#define	GFrameAnimationScreen_RButtonReleasePanel		GScreen_RButtonReleasePanel
#define	GFrameAnimationScreen_DrawPanel					GScreen_DrawPanel
#define	GFrameAnimationScreen_DrawBackGround			GScreen_DrawBackGround
#define	GFrameAnimationScreen_ChangeFocus				GScreen_ChangeFocus
#define	GFrameAnimationScreen_GetFocus					GScreen_GetFocus
/* #define	GFrameAnimationScreen_DrawFrame 				GScreen_DrawFrame */
/* #define	GFrameAnimationScreen_LButtonPressFrame 		GScreen_LButtonPressFrame */
#define	GFrameAnimationScreen_RButtonPressFrame 		GScreen_RButtonPressFrame
/* #define	GFrameAnimationScreen_AddWindow 				GScreen_AddWindow */
/* #define	GFrameAnimationScreen_GetFrame 					GScreen_GetFrame */
#define	GFrameAnimationScreen_MouseMoveFrame			GScreen_MouseMoveFrame
#define	GFrameAnimationScreen_MouseMovePanel			GScreen_MouseMovePanel
#define	GFrameAnimationScreen_SetBackGroundDesign 		GScreen_SetBackGroundDesign
#define	GFrameAnimationScreen_GetBackGroundDesign 		GScreen_GetBackGroundDesign
#define	GFrameAnimationScreen_SetSystemFontID 			GScreen_SetSystemFontID
#define	GFrameAnimationScreen_GetSystemFontID 			GScreen_GetSystemFontID
#define	GFrameAnimationScreen_SetSystemBorderID 		GScreen_SetSystemBorderID
#define	GFrameAnimationScreen_GetSystemBorderID 		GScreen_GetSystemBorderID
#define	GFrameAnimationScreen_SetSystemForeColor 		GScreen_SetSystemForeColor
#define	GFrameAnimationScreen_GetSystemForeColor		GScreen_GetSystemForeColor
#define	GFrameAnimationScreen_SetSystemBackColor 		GScreen_SetSystemBackColor
#define	GFrameAnimationScreen_GetSystemBackColor 		GScreen_GetSystemBackColor
#define	GFrameAnimationScreen_SetSystemActiveColor 		GScreen_SetSystemActiveColor
#define	GFrameAnimationScreen_GetSystemActiveColor 		GScreen_GetSystemActiveColor
#define	GFrameAnimationScreen_SetSystemInactiveColor 	GScreen_SetSystemInactiveColor
#define	GFrameAnimationScreen_GetSystemInactiveColor 	GScreen_GetSystemInactiveColor
#define	GFrameAnimationScreen_GetWDC 					GScreen_GetWDC
#define	GFrameAnimationScreen_SetPanelPlane				GScreen_SetPanelPlane
#define	GFrameAnimationScreen_GetPanelPlane				GScreen_GetPanelPlane
#define	GFrameAnimationScreen_SetWindowPlane			GScreen_SetWindowPlane
#define	GFrameAnimationScreen_GetWindowPlane			GScreen_GetWindowPlane
#define	GFrameAnimationScreen_SetSystemStatus			GScreen_SetSystemStatus
#define	GFrameAnimationScreen_GetSystemStatus			GScreen_GetSystemStatus
#define	GFrameAnimationScreen_SetExitStatus				GScreen_SetExitStatus
#define	GFrameAnimationScreen_GetExitStatus				GScreen_GetExitStatus
#define	GFrameAnimationScreen_DoModal					GScreen_DoModal
#define	GFrameAnimationScreen_OnDrawWindow				GScreen_OnDrawWindow
#define	GFrameAnimationScreen_SetPaletteStatus			GScreen_SetPaletteStatus
#define	GFrameAnimationScreen_GetPaletteStatus			GScreen_GetPaletteStatus
#define	GFrameAnimationScreen_SetSystemPaletteID		GScreen_SetSystemPaletteID
#define	GFrameAnimationScreen_GetSystemPaletteID		GScreen_GetSystemPaletteID
#define	GFrameAnimationScreen_SetPaletteColors			GScreen_SetPaletteColors
#define	GFrameAnimationScreen_GetPaletteColors			GScreen_GetPaletteColors
#define	GFrameAnimationScreen_SetSystemPalette			GScreen_SetSystemPalette
#define	GFrameAnimationScreen_AddTimerObject			GScreen_AddTimerObject
#define	GFrameAnimationScreen_RemoveTimerObject			GScreen_RemoveTimerObject
#define	GFrameAnimationScreen_SetEventSearchStatus		GScreen_SetEventSearchStatus
#define	GFrameAnimationScreen_GetEventSearchStatus		GScreen_GetEventSearchStatus

#define GFrameAnimationScreen_AddDirtyRectLayer			GScreen_AddDirtyRectLayer			
#define GFrameAnimationScreen_SetDrawForceStatusLayer	GScreen_SetDrawForceStatusLayer
#define GFrameAnimationScreen_GetDrawForceStatusLayer	GScreen_GetDrawForceStatusLayer
#define GFrameAnimationScreen_SetRedrawStatusLayer		GScreen_SetRedrawStatusLayer
#define GFrameAnimationScreen_GetRedrawStatusLayer		GScreen_GetRedrawStatusLayer
#define GFrameAnimationScreen_SetLayerID				GScreen_SetLayerID
#define GFrameAnimationScreen_GetLayerID				GScreen_GetLayerID
#define GFrameAnimationScreen_SetLayerStatus			GScreen_SetLayerStatus
#define GFrameAnimationScreen_GetLayerStatus			GScreen_GetLayerStatus
#define GFrameAnimationScreen_HoldImageData				GScreen_HoldImageData
#define GFrameAnimationScreen_GetImageData				GScreen_GetImageData
#define GFrameAnimationScreen_CleanImageData			GScreen_CleanImageData
#define GFrameAnimationScreen_Active					GScreen_Active
#define GFrameAnimationScreen_OnActive					GScreen_OnActive
#define GFrameAnimationScreen_SetActiveStatus			GScreen_SetActiveStatus
#define GFrameAnimationScreen_GetActiveStatus			GScreen_GetActiveStatus

#define	GFrameAnimationScreen_CreateInstance			GScreen_CreateInstance
#define	GFrameAnimationScreen_ShowPanel					GScreen_ShowPanel
#define GFrameAnimationScreen_CreateGWindow				GScreen_CreateGWindow
#define GFrameAnimationScreen_ModalGWindow				GScreen_ModalGWindow
#define GFrameAnimationScreen_LoadGWindow				GScreen_LoadGWindow

#define GFrameAnimationScreen_CheckTransparentWindow	GScreen_CheckTransparentWindow
#define	GFrameAnimationScreen_AddBaseTimerControl		GScreen_AddBaseTimerControl
#define	GFrameAnimationScreen_RemoveBaseTimerControl	GScreen_RemoveBaseTimerControl

#define GFrameAnimationScreen_OnCreate            GScreen_OnCreate
#define GFrameAnimationScreen_PreDelete           GScreen_PreDelete
#define GFrameAnimationScreen_PreKeyPress         GScreen_PreKeyPress
#define GFrameAnimationScreen_PreKeyRelease       GScreen_PreKeyRelease
#define GFrameAnimationScreen_OnUser              GScreen_OnUser
#define GFrameAnimationScreen_PrePress            GScreen_PrePress
#define GFrameAnimationScreen_PreRelease          GScreen_PreRelease
#define GFrameAnimationScreen_PrePaint            GScreen_PrePaint
#define GFrameAnimationScreen_OnTimer             GScreen_OnTimer

#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GFrameAnimationScreen_SetActiveCoordinate		GScreen_SetActiveCoordinate
#define	GFrameAnimationScreen_GetActiveCoordinate		GScreen_GetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
/* GUIデータベース対応 >> */
#define	GFrameAnimationScreen_OnUpdateDB				GScreen_OnUpdateDB
#define	GFrameAnimationScreen_OnRequestUpdataDB			GScreen_OnRequestUpdataDB
/* GUIデータベース対応 << */
#define GFrameAnimationScreen_IsMousePointInBounds		GScreen_IsMousePointInBounds
#define	GFrameAnimationScreen_GetBaseTimerInterval		GScreen_GetBaseTimerInterval

#if		(_USE_OUTPUT_SELECT_ != 0)
#define	GFrameAnimationScreen_SetBaseOutput		GScreen_SetBaseOutput
#define	GFrameAnimationScreen_SetUniqueOutput	GScreen_SetUniqueOutput
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

#define GFrameAnimationScreen_SetReleaseType		GScreen_SetReleaseType
#define GFrameAnimationScreen_GetReleaseType		GScreen_GetReleaseType
#define GFrameAnimationScreen_SetLButtonPressObject	GScreen_SetLButtonPressObject
#define GFrameAnimationScreen_GetLButtonPressObject	GScreen_GetLButtonPressObject
#define GFrameAnimationScreen_SetPrevLButtonPressObject	GScreen_SetPrevLButtonPressObject
#define GFrameAnimationScreen_GetPrevLButtonPressObject	GScreen_GetPrevLButtonPressObject
#define GFrameAnimationScreen_GetKeyPressObject			GScreen_GetKeyPressObject
#define GFrameAnimationScreen_ChangeKeyPressObject		GScreen_ChangeKeyPressObject
#define GFrameAnimationScreen_GetDBChgMgr		GScreen_GetDBChgMgr
#define GFrameAnimationScreen_GetCursorType 	GScreen_GetCursorType
#define GFrameAnimationScreen_SetCursorType 	GScreen_SetCursorType
#ifdef __cplusplus
};
#endif

#endif /* _GFRAMEANIMATIONSCREEN_H_ */
