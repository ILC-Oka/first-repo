#ifndef _GPANEL00000_H_
#define _GPANEL00000_H_
#include <genifa.h>
#include <gpanel.h>

#ifdef __cplusplus
extern "C" {
#endif

//{{CONTROL_ID
enum{
	GPANEL00000_GDUMMYTERMINATOR
};
//}}CONTROL_ID

typedef struct GPanel00000_VMT{
	//{{FUNCTION_TABLE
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
	long (*RButtonPress)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnRButtonPress)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcRButtonPress)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*RButtonRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnRButtonRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnNcRButtonRelease)( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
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
	// レイヤ対応 >>
	void (*AddDirtyRectLayer)( void *pSelf, unsigned short usLayerID, GRect *pRefreshRect, short fErase );
	void (*SetDrawForceStatusLayer)( void *pSelf,  unsigned short usLayerID, short nStatus );		/* 設定	*/
	short (*GetDrawForceStatusLayer)( void *pSelf,  unsigned short usLayerID );						/* 取得	*/
	void (*SetRedrawStatusLayer)( void *pSelf,  unsigned short usLayerID, short nStatus );			/* 設定	*/
	short (*GetRedrawStatusLayer)( void *pSelf,  unsigned short usLayerID );						/* 取得	*/
	void (*SetLayerID)( void *pSelf, unsigned short usLayerID );
	unsigned short (*GetLayerID)( void *pSelf );
	// レイヤ対応 <<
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
	void (*OnUpdateDB)( void *pSelf, void* pParam );
	short (*IsMousePointInBounds)( void* pSelf, GPoint gptPoint );

	// GPanel
	void (*SetBackGroundDesign)( void *pSelf, GDesign *pDesign );
	GDesign *(*GetBackGroundDesign)( void *pSelf );
	short (*CreateChildren)( void *pSelf );
	short (*AddChild)( void *pSelf, GBaseWindow *pChild );
	void (*DeleteAllChildren)( void *pSelf );
	GBaseWindow *(*GetChild)( void *pSelf, unsigned short usID );
	GBaseWindowList* (*GetChildList)( void *pSelf );
	void (*DrawChildren)( void *pSelf, GWDC *pDC );
	void (*DrawBackGround)( void *pSelf, GWDC *pDC );
	short (*SetActiveChild)( void *pSelf, short nSearch, GBaseWindow *pActiveChild );
	GBaseWindow* (*GetActiveChild)( void *pSelf );
	void (*EndModal)( void *pSelf, short nRetValue );
	void (*AddBlinkControl)( void *pSelf, GControl *pControl );
	void (*RemoveBlinkControl)( void *pSelf, GControl *pControl );
	void (*AddScrollControl)( void *pSelf, GControl *pControl );
	void (*RemoveScrollControl)( void *pSelf, GControl *pControl );
	GImage *(*SetPictureData)( void *pSelf, GImage *pPictureData );
	GImage *(*GetPictureData)( void *pSelf );
	GBaseWindow* (*GetPositionChild)( void *pSelf, GPoint gptPoint);
	void (*SetNoResponseBaseArea)( void *pSelf, unsigned short usArea, long lLength );
	void (*GetNoResponseBaseArea)(void *pSelf, unsigned short usArea, long *lLength );
	void (*SetReleaseType) (void *pSelf, unsigned char ucType);
	void (*GetReleaseType) (void *pSelf, unsigned char *ucType );
	GBaseWindow* (*GetChildAt)( void *pSelf, unsigned short usIdx );
	//}}FUNCTION_TABLE
}GPanel00000_VMT;

GDefClass( GPanel00000, GPanel )
	//{{NATIVE_OBJECT_TABLE
	GBaseWindow* m_pObjectTable[78];
	//}}NATIVE_OBJECT_TABLE
GDefEnd

typedef struct GPanel00000 GPanel00000;

//{{PUBLIC_METHOD
GPanel00000 *GWNewGPanel00000( void );
const GPanel00000_VMT *GWGetGPanel00000VMT( void );
short GWInitGPanel00000( GPanel00000* pSelf );
long GPanel00000_MessageProcedure( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_CallBackMessageProcedure( void* pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
short GPanel00000_CreateChildren( void *pSelf );
GBaseWindow* GPanel00000_GetChildAt( void *pSelf, unsigned short usIdx );
//}}PUBLIC_METHOD

//{{CALLBACK_METHOD
long GPanel00000_GBasicControl00102OnDraw( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GBtnBackOnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GBtnCapturOnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GBtnChannelOnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GBtnCommentOnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GBtnCurHLOnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GBtnCurHPageLOnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GBtnCurHPageROnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GBtnCurHROnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GBtnDispOnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GBtnDownOnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GBtnExecOnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GBtnFarOnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GBtnGraphOnDraw( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GBtnGraphOnUser( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GBtnHLOnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GBtnHPageLOnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GBtnHPageROnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GBtnHROnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GBtnInitOnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GBtnReadOnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GBtnSaveOnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GBtnSetOnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GBtnStopOnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GBtnTriggerOnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GBtnUpOnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GBtnZoomOnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GButton00103OnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GTxtItem10_1OnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GTxtItem10_2OnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GTxtItem11_1OnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GTxtItem11_2OnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GTxtItem12_1OnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GTxtItem12_2OnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GTxtItem1_1OnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GTxtItem1_2OnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GTxtItem2_1OnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GTxtItem2_2OnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GTxtItem3_1OnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GTxtItem3_2OnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GTxtItem4_1OnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GTxtItem4_2OnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GTxtItem5_1OnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GTxtItem5_2OnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GTxtItem6_1OnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GTxtItem6_2OnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GTxtItem7_1OnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GTxtItem7_2OnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GTxtItem8_1OnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GTxtItem8_2OnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GTxtItem9_1OnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GTxtItem9_2OnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00000_GTxtTimeOnRelease( GPanel00000 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
//}}CALLBACK_METHOD

//{{OVERRIDE_CONDITION
#define OnCreate_USE 1
#define PreDelete_USE 1
#define OnUser_USE 1
#define OnTimer_USE 1
//}}OVERRIDE_CONDITION

//{{OVERRIDE_METHOD
#ifdef OnCreate_USE
void GPanel00000_OnCreate( void *pSelf, GBaseWindow *pParent, short *pReturnValue );
#endif
#ifdef PreDelete_USE
void GPanel00000_PreDelete( void *pSelf );
#endif
#ifdef PreKeyPress_USE
short GPanel00000_PreKeyPress ( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus, long *pReturnValue);
#endif
#ifdef PreKeyRelease_USE
short GPanel00000_PreKeyRelease( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
#endif
#ifdef OnUser_USE
void GPanel00000_OnUser( void *pSelf, long lLParam, long lUParam, long *pReturnValue );
#endif
#ifdef PrePress_USE
short GPanel00000_PrePress( void *pSelf, unsigned long ulStatus, GPoint gptPoint, long *pReturnValue);
#endif
#ifdef PreRelease_USE
short GPanel00000_PreRelease( void *pSelf, unsigned long ulStatus, GPoint gptPoint);
#endif
#ifdef PrePaint_USE
short GPanel00000_PrePaint( void *pSelf, GWDC *pDC );
#endif
#ifdef OnTimer_USE
void GPanel00000_OnTimer( void *pSelf, unsigned short usTimerID );
#endif
#ifdef OnActive_USE
void GPanel00000_OnActive( void *pSelf );
#endif
#ifdef OnUpdateDB_USE
void GPanel00000_OnUpdateDB( void *pSelf, void *pParam );
#endif
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
#ifdef OnMouseMove_USE
long GPanel00000_OnMouseMove( void *pSelf, unsigned long ulStatus, GPoint gptPoint);
#endif
#endif /* _ENABLE_MOUSEMOVE_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
//}}OVERRIDE_METHOD

//{{PROTECTED_METHOD
/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GPanel00000_GetType					GPanel_GetType
#define GPanel00000_GetID						GPanel_GetID
#define GPanel00000_GetXPosition				GPanel_GetXPosition
#define GPanel00000_GetYPosition				GPanel_GetYPosition
#define GPanel00000_GetPosition				GPanel_GetPosition
#define GPanel00000_GetWidth					GPanel_GetWidth
#define GPanel00000_GetHeight					GPanel_GetHeight
#define GPanel00000_GetSize					GPanel_GetSize
#define GPanel00000_SetBounds					GPanel_SetBounds
#define GPanel00000_GetBounds					GPanel_GetBounds
#define GPanel00000_CalcClientRect			GPanel_CalcClientRect
#define GPanel00000_GetClientRect				GPanel_GetClientRect
#define GPanel00000_ClientToScreen			GPanel_ClientToScreen
#define GPanel00000_GetStyle					GPanel_GetStyle
#define GPanel00000_SetVisibleStatus			GPanel_SetVisibleStatus
#define GPanel00000_GetVisibleStatus			GPanel_GetVisibleStatus
#define GPanel00000_SetEnableStatus			GPanel_SetEnableStatus
#define GPanel00000_GetEnableStatus			GPanel_GetEnableStatus
#define GPanel00000_SetConsumableStatus		GPanel_SetConsumableStatus
#define GPanel00000_GetConsumableStatus		GPanel_GetConsumableStatus
#define GPanel00000_SetCaptionStatus			GPanel_SetCaptionStatus
#define GPanel00000_GetCaptionStatus			GPanel_GetCaptionStatus
#define GPanel00000_SetFocusStatus			GPanel_SetFocusStatus
#define GPanel00000_GetFocusStatus			GPanel_GetFocusStatus
#define GPanel00000_SetStyleStatus			GPanel_SetStyleStatus
#define GPanel00000_GetStyleStatus			GPanel_GetStyleStatus
#define GPanel00000_SetParent					GPanel_SetParent
#define GPanel00000_GetParent					GPanel_GetParent
#define GPanel00000_SetFocusInformation		GPanel_SetFocusInformation
#define GPanel00000_GetFocusInformation		GPanel_GetFocusInformation
#define GPanel00000_ImportProperty			GPanel_ImportProperty
#define GPanel00000_ExportProperty			GPanel_ExportProperty
#define GPanel00000_Create					GPanel_Create
#define GPanel00000_Delete					GPanel_Delete
#define GPanel00000_Paint						GPanel_Paint
#define GPanel00000_OnDraw					GPanel_OnDraw
#define GPanel00000_OnNcDraw					GPanel_OnNcDraw
#define GPanel00000_AddRefreshRect			GPanel_AddRefreshRect
#define GPanel00000_MouseMove					GPanel_MouseMove
#define GPanel00000_OnNcMouseMove				GPanel_OnNcMouseMove
#define GPanel00000_LButtonPress				GPanel_LButtonPress
#define GPanel00000_OnLButtonPress			GPanel_OnLButtonPress
#define GPanel00000_OnNcLButtonPress			GPanel_OnNcLButtonPress
#define GPanel00000_LButtonRelease			GPanel_LButtonRelease
#define GPanel00000_OnLButtonRelease			GPanel_OnLButtonRelease
#define GPanel00000_OnNcLButtonRelease		GPanel_OnNcLButtonRelease
#define GPanel00000_RButtonPress				GPanel_RButtonPress
#define GPanel00000_OnRButtonPress			GPanel_OnRButtonPress
#define GPanel00000_OnNcRButtonPress			GPanel_OnNcRButtonPress
#define GPanel00000_RButtonRelease			GPanel_RButtonRelease
#define GPanel00000_OnRButtonRelease			GPanel_OnRButtonRelease
#define GPanel00000_OnNcRButtonRelease		GPanel_OnNcRButtonRelease
#define GPanel00000_KeyPress					GPanel_KeyPress
#define GPanel00000_KeyRelease				GPanel_KeyRelease
#define GPanel00000_SetFocus					GPanel_SetFocus
#define GPanel00000_KillFocus					GPanel_KillFocus
#define GPanel00000_Timer						GPanel_Timer
#define GPanel00000_User						GPanel_User
#define GPanel00000_Char						GPanel_Char
#define GPanel00000_Close						GPanel_Close
#define GPanel00000_DeleteChild				GPanel_DeleteChild
#define GPanel00000_GetClientRect				GPanel_GetClientRect
#define GPanel00000_ClientToScreen			GPanel_ClientToScreen
#define GPanel00000_SetMemorySpace			GPanel_SetMemorySpace
#define GPanel00000_GetMemorySpace			GPanel_GetMemorySpace
#define GPanel00000_SetDrawForceStatus 		GPanel_SetDrawForceStatus
#define GPanel00000_GetDrawForceStatus 		GPanel_GetDrawForceStatus
#define GPanel00000_SetRedrawStatus 			GPanel_SetRedrawStatus
#define GPanel00000_GetRedrawStatus 			GPanel_GetRedrawStatus
#define GPanel00000_ClearDrawStatus 			GPanel_ClearDrawStatus
#define GPanel00000_AddDirtyRect 				GPanel_AddDirtyRect
#define GPanel00000_SetPrevTimerObject GPanel_SetPrevTimerObject
#define GPanel00000_GetPrevTimerObject GPanel_GetPrevTimerObject
#define GPanel00000_SetNextTimerObject GPanel_SetNextTimerObject
#define GPanel00000_GetNextTimerObject GPanel_GetNextTimerObject

#define	GPanel00000_SetBackGroundDesign		GPanel_SetBackGroundDesign
#define	GPanel00000_GetBackGroundDesign		GPanel_GetBackGroundDesign
#define	GPanel00000_AddChild					GPanel_AddChild
#define	GPanel00000_DeleteAllChildren			GPanel_DeleteAllChildren
#define	GPanel00000_GetChild					GPanel_GetChild
#define	GPanel00000_GetChildList				GPanel_GetChildList
#define	GPanel00000_DrawChildren				GPanel_DrawChildren
#define	GPanel00000_DrawBackGround			GPanel_DrawBackGround
#define	GPanel00000_SetActiveChild			GPanel_SetActiveChild
#define	GPanel00000_GetActiveChild			GPanel_GetActiveChild
#define	GPanel00000_EndModal					GPanel_EndModal
#define	GPanel00000_AddBlinkControl			GPanel_AddBlinkControl
#define	GPanel00000_RemoveBlinkControl		GPanel_RemoveBlinkControl
#define	GPanel00000_AddScrollControl			GPanel_AddScrollControl
#define	GPanel00000_RemoveScrollControl		GPanel_RemoveScrollControl
#define GPanel00000_SetPictureData			GPanel_SetPictureData
#define GPanel00000_GetPictureData			GPanel_GetPictureData
#define GPanel00000_GetPositionChild			GPanel_GetPositionChild
#ifndef	_DISABLE_GLAYER_
	// レイヤ対応 >>
#define GPanel00000_AddDirtyRectLayer			GPanel_AddDirtyRectLayer			
#define GPanel00000_SetDrawForceStatusLayer	GPanel_SetDrawForceStatusLayer
#define GPanel00000_GetDrawForceStatusLayer	GPanel_GetDrawForceStatusLayer
#define GPanel00000_SetRedrawStatusLayer		GPanel_SetRedrawStatusLayer
#define GPanel00000_GetRedrawStatusLayer		GPanel_GetRedrawStatusLayer
#define GPanel00000_SetLayerID				GPanel_SetLayerID
#define GPanel00000_GetLayerID				GPanel_GetLayerID
	// レイヤ対応 <<
#endif /* _DISABLE_GLAYER_ */
#define GPanel00000_HoldImageData				GPanel_HoldImageData
#define GPanel00000_GetImageData				GPanel_GetImageData
#define GPanel00000_CleanImageData			GPanel_CleanImageData
#define GPanel00000_Active					GPanel_Active
#define GPanel00000_SetActiveStatus			GPanel_SetActiveStatus
#define GPanel00000_GetActiveStatus			GPanel_GetActiveStatus

#ifndef OnCreate_USE
#define GPanel00000_OnCreate					GPanel_OnCreate
#endif
#ifndef PreDelete_USE
#define GPanel00000_PreDelete					GPanel_PreDelete
#endif
#ifndef PreKeyPress_USE
#define GPanel00000_PreKeyPress				GPanel_PreKeyPress
#endif
#ifndef PreKeyRelease_USE
#define GPanel00000_PreKeyRelease				GPanel_PreKeyRelease
#endif
#ifndef OnUser_USE
#define GPanel00000_OnUser					GPanel_OnUser
#endif
#ifndef PrePress_USE
#define GPanel00000_PrePress					GPanel_PrePress
#endif
#ifndef PreRelease_USE
#define GPanel00000_PreRelease				GPanel_PreRelease
#endif
#ifndef PrePaint_USE
#define GPanel00000_PrePaint					GPanel_PrePaint
#endif
#ifndef OnTimer_USE
#define GPanel00000_OnTimer					GPanel_OnTimer
#endif
#ifndef OnActive_USE
#define GPanel00000_OnActive					GPanel_OnActive
#endif
#ifndef OnUpdateDB_USE
#define GPanel00000_OnUpdateDB				GPanel_OnUpdateDB
#endif
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
#ifndef OnMouseMove_USE
#define GPanel00000_OnMouseMove				GPanel_OnMouseMove
#endif
#endif /* _ENABLE_MOUSEMOVE_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GPanel00000_SetActiveCoordinate		GPanel_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
#define GPanel00000_IsMousePointInBounds		GPanel_IsMousePointInBounds
#define GPanel00000_SetNoResponseBaseArea		GPanel_SetNoResponseBaseArea
#define GPanel00000_GetNoResponseBaseArea		GPanel_GetNoResponseBaseArea
#define GPanel00000_SetReleaseType			GPanel_SetReleaseType
#define GPanel00000_GetReleaseType			GPanel_GetReleaseType
//#define GPanel00000_GetChildAt				GPanel_GetChildAt
//}}PROTECTED_METHOD

//{{UNDEF_OVERRIDE_CONDITION
#undef OnCreate_USE
#undef PreDelete_USE
#undef PreKeyPress_USE
#undef PreKeyRelease_USE
#undef OnUser_USE
#undef PrePress_USE
#undef PreRelease_USE
#undef PrePaint_USE
#undef OnTimer_USE
#undef OnActive_USE
#undef OnUpdateDB_USE
#undef OnMouseMove_USE
//}}UNDEF_OVERRIDE_CONDITION


#define GDefCBMsg_GPanel00000( GClassName, message, id, method )\
	if( (usMessage == message) && (usID == id) ){\
		return method( (GPanel00000*)pSelf, usMessage, lLParam, lUParam );\
	}\


#ifdef __cplusplus
};
#endif

#endif /* _GPANEL00000_H_ */
