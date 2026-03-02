#ifndef _GSVFrame_H_
#define _GSVFrame_H_
#include <genifa.h>
#include <gwin.h>
#include <gframe.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GSVFrame GSVFrame;

typedef struct GSVFrame_VMT{
	/* GFrame	>> */
	/* GPanel	>> */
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
	void (*Paint)( void* pSelf, GWDC *pDC );
	void (*OnDraw)( void* pSelf, GWDC *pDC );
	void (*OnNcDraw)( void* pSelf, GWDC *pDC );
	void (*AddRefreshRect)( void* pSelf, GRect *pRefresh, short nErase );
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	long (*MouseMove)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnMouseMove)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcMouseMove)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */
	long (*LButtonPress)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnLButtonPress)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcLButtonPress)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*LButtonRelease)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnLButtonRelease)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnNcLButtonRelease)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
#ifdef _ENABLE_RBUTTON_
	long (*RButtonPress)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnRButtonPress)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcRButtonPress)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*RButtonRelease)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnRButtonRelease)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnNcRButtonRelease)( void* pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	long (*KeyPress)( void* pSelf, unsigned short usKeyCode, unsigned long ulStatus );
	void (*KeyRelease)( void* pSelf, unsigned short usKeyCode, unsigned long ulStatus );
	void (*SetFocus)( void* pSelf );
	void (*KillFocus)( void* pSelf );
	void (*Timer)( void* pSelf, unsigned short usTimerID );
	long (*User)( void* pSelf, long lLParam, long lUParam );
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
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/	/* GBaseWindow	<< */
/* GUIデータベース対応 >> */
	void (*OnUpdateDB)( void *pSelf, void* pParam );
/* GUIデータベース対応 << */
	short (*IsMousePointInBounds)( void* pSelf, GPoint gptPoint );
	/* GBaseWindow	<< */

	void (*SetBackGroundDesign)( void* pSelf, GDesign *pDesign );
	GDesign *(*GetBackGroundDesign)( void* pSelf );
	short (*CreateChildren)( void* pSelf );
	short (*AddChild)( void* pSelf, GBaseWindow *pChild );
	void (*DeleteAllChildren)( void* pSelf );
	GBaseWindow *(*GetChild)( void* pSelf, unsigned short usID );
	GBaseWindowList* (*GetChildList)( void* pSelf );
	void (*DrawChildren)( void* pSelf, GWDC *pDC );
	void (*DrawBackGround)( void* pSelf, GWDC *pDC );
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
	/* GPanel	<< */
	/* GFrame	<< */

	short (*ShowPanel)( void* pSelf, long lPage );
	void (*SetViewPosition)( void* pSelf, GPoint *pPosition);
	void (*GetViewPosition)( void* pSelf, GPoint *pPosition);

}GSVFrame_VMT;

GDefClass( GSVFrame, GFrame )
	long lPanel;
	long lTotalPanel;

	GBaseWindow *pShowChild;
	short nViewX;
	short nViewY;
GDefEnd

GSVFrame *GWNewGSVFrame( void );
const GSVFrame_VMT *GWGetGSVFrameVMT( void );
short GWInitGSVFrame( GSVFrame* pSelf );

long GSVFrame_MessageProcedure( void*  pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GSVFrame_CallBackMessageProcedure( void*  pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
short GSVFrame_Create( void* pSelf, GBaseWindow *pParent );
short GSVFrame_CreateChildren( void* pSelf );
short GSVFrame_AddChild( void* pSelf, GBaseWindow *pChild );
void GSVFrame_DrawChildren( void* pSelf, GWDC *pDC );

#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
long GSVFrame_MouseMove( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */
long GSVFrame_OnLButtonPress(  void* pSelf, unsigned long ulStatus, GPoint gptPoint );
void GSVFrame_OnLButtonRelease(  void* pSelf, unsigned long ulStatus, GPoint gptPoint );
#ifdef _ENABLE_RBUTTON_
long GSVFrame_OnRButtonPress(  void* pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
short GSVFrame_ShowPanel( void* pSelf,long lPage );
/* 表示原点移動 >> */
void GSVFrame_SetViewPosition( void* pSelf, GPoint *pPosition );
void GSVFrame_GetViewPosition( void* pSelf, GPoint *pPosition );
void GSVFrame_AddDirtyRect(	 void *pSelf, GRect *pRefreshRect, short fErase );
void GSVFrame_AddDirtyRectLayer( void *pSelf, unsigned short usLayerID, GRect *pRefreshRect, short fErase );
/* 表示原点移動 << */

void GSVFrame_Active( void* pSelf );

/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GSVFrame_GetType					GFrame_GetType
#define GSVFrame_GetID						GFrame_GetID
#define GSVFrame_GetXPosition				GFrame_GetXPosition
#define GSVFrame_GetYPosition				GFrame_GetYPosition
#define GSVFrame_GetPosition				GFrame_GetPosition
#define GSVFrame_GetWidth					GFrame_GetWidth
#define GSVFrame_GetHeight					GFrame_GetHeight
#define GSVFrame_GetSize					GFrame_GetSize
#define GSVFrame_SetBounds					GFrame_SetBounds
#define GSVFrame_GetBounds					GFrame_GetBounds
#define GSVFrame_CalcClientRect				GFrame_CalcClientRect
#define GSVFrame_GetClientRect				GFrame_GetClientRect
#define GSVFrame_ClientToScreen				GFrame_ClientToScreen
#define GSVFrame_GetStyle					GFrame_GetStyle
#define GSVFrame_SetVisibleStatus			GFrame_SetVisibleStatus
#define GSVFrame_GetVisibleStatus			GFrame_GetVisibleStatus
#define GSVFrame_SetEnableStatus			GFrame_SetEnableStatus
#define GSVFrame_GetEnableStatus			GFrame_GetEnableStatus
#define GSVFrame_SetConsumableStatus		GFrame_SetConsumableStatus
#define GSVFrame_GetConsumableStatus		GFrame_GetConsumableStatus
#define GSVFrame_SetCaptionStatus			GFrame_SetCaptionStatus
#define GSVFrame_GetCaptionStatus			GFrame_GetCaptionStatus
#define GSVFrame_SetFocusStatus				GFrame_SetFocusStatus
#define GSVFrame_GetFocusStatus				GFrame_GetFocusStatus
#define GSVFrame_SetStyleStatus				GFrame_SetStyleStatus
#define GSVFrame_GetStyleStatus				GFrame_GetStyleStatus
#define GSVFrame_SetParent					GFrame_SetParent
#define GSVFrame_GetParent					GFrame_GetParent
#define GSVFrame_SetFocusInformation		GFrame_SetFocusInformation
#define GSVFrame_GetFocusInformation		GFrame_GetFocusInformation
#define GSVFrame_ImportProperty				GFrame_ImportProperty
#define GSVFrame_ExportProperty				GFrame_ExportProperty
#define GSVFrame_Delete						GFrame_Delete
#define GSVFrame_Paint						GFrame_Paint
#define GSVFrame_OnDraw						GFrame_OnDraw
#define GSVFrame_OnNcDraw					GFrame_OnNcDraw
#define GSVFrame_AddRefreshRect				GFrame_AddRefreshRect
#define GSVFrame_OnMouseMove				GFrame_OnMouseMove
#define GSVFrame_OnNcMouseMove				GFrame_OnNcMouseMove
#define GSVFrame_LButtonPress				GFrame_LButtonPress
#define GSVFrame_OnNcLButtonPress			GFrame_OnNcLButtonPress
#define GSVFrame_LButtonRelease				GFrame_LButtonRelease
#define GSVFrame_OnLButtonRelease			GFrame_OnLButtonRelease
#define GSVFrame_OnNcLButtonRelease			GFrame_OnNcLButtonRelease
#define GSVFrame_RButtonPress				GFrame_RButtonPress
#define GSVFrame_OnNcRButtonPress			GFrame_OnNcRButtonPress
#define GSVFrame_RButtonRelease				GFrame_RButtonRelease
#define GSVFrame_OnRButtonRelease			GFrame_OnRButtonRelease
#define GSVFrame_OnNcRButtonRelease			GFrame_OnNcRButtonRelease
#define GSVFrame_KeyPress					GFrame_KeyPress
#define GSVFrame_KeyRelease					GFrame_KeyRelease
#define GSVFrame_SetFocus					GFrame_SetFocus
#define GSVFrame_KillFocus					GFrame_KillFocus
#define GSVFrame_Timer						GFrame_Timer
#define GSVFrame_User						GFrame_User
#define GSVFrame_Char						GFrame_Char
#define GSVFrame_Close						GFrame_Close
#define GSVFrame_DeleteChild				GFrame_DeleteChild
#define GSVFrame_ClientToScreen				GFrame_ClientToScreen
#define GSVFrame_SetMemorySpace				GFrame_SetMemorySpace
#define GSVFrame_GetMemorySpace				GFrame_GetMemorySpace
#define GSVFrame_SetDrawForceStatus GFrame_SetDrawForceStatus
#define GSVFrame_GetDrawForceStatus GFrame_GetDrawForceStatus
#define GSVFrame_SetRedrawStatus GFrame_SetRedrawStatus
#define GSVFrame_GetRedrawStatus GFrame_GetRedrawStatus
#define GSVFrame_ClearDrawStatus GFrame_ClearDrawStatus
#define GSVFrame_SetPrevTimerObject GFrame_SetPrevTimerObject
#define GSVFrame_GetPrevTimerObject GFrame_GetPrevTimerObject
#define GSVFrame_SetNextTimerObject GFrame_SetNextTimerObject
#define GSVFrame_GetNextTimerObject GFrame_GetNextTimerObject
#define GSVFrame_AddBlinkControl GFrame_AddBlinkControl
#define GSVFrame_RemoveBlinkControl GFrame_RemoveBlinkControl
#define GSVFrame_AddScrollControl GFrame_AddScrollControl
#define GSVFrame_RemoveScrollControl GFrame_RemoveScrollControl
#define GSVFrame_SetPictureData			GFrame_SetPictureData
#define GSVFrame_GetPictureData			GFrame_GetPictureData
#define GSVFrame_GetPositionChild		GFrame_GetPositionChild
#define GSVFrame_SetNoResponseBaseArea	GFrame_SetNoResponseBaseArea
#define GSVFrame_GetNoResponseBaseArea	GFrame_GetNoResponseBaseArea
#define GSVFrame_SetReleaseType			GFrame_SetReleaseType
#define GSVFrame_GetReleaseType			GFrame_GetReleaseType
#define GSVFrame_GetChildAt				GFrame_GetChildAt
#define GSVFrame_SetBackGroundDesign		GFrame_SetBackGroundDesign
#define GSVFrame_GetBackGroundDesign		GFrame_GetBackGroundDesign
#define GSVFrame_CreateChildren				GFrame_CreateChildren
#define GSVFrame_DeleteAllChildren			GFrame_DeleteAllChildren
#define GSVFrame_GetChild					GFrame_GetChild
#define GSVFrame_GetChildList				GFrame_GetChildList
#define GSVFrame_DrawBackGround				GFrame_DrawBackGround
#define GSVFrame_SetActiveChild				GFrame_SetActiveChild
#define GSVFrame_GetActiveChild				GFrame_GetActiveChild
#define GSVFrame_EndModal					GFrame_EndModal
#define GSVFrame_SetDrawForceStatusLayer	GFrame_SetDrawForceStatusLayer
#define GSVFrame_GetDrawForceStatusLayer	GFrame_GetDrawForceStatusLayer
#define GSVFrame_SetRedrawStatusLayer		GFrame_SetRedrawStatusLayer
#define GSVFrame_GetRedrawStatusLayer		GFrame_GetRedrawStatusLayer
#define GSVFrame_SetLayerID				GFrame_SetLayerID
#define GSVFrame_GetLayerID				GFrame_GetLayerID
#define GSVFrame_HoldImageData			GFrame_HoldImageData
#define GSVFrame_GetImageData			GFrame_GetImageData
#define GSVFrame_CleanImageData			GFrame_CleanImageData
#define GSVFrame_OnActive					GFrame_OnActive
#define GSVFrame_SetActiveStatus			GFrame_SetActiveStatus
#define GSVFrame_GetActiveStatus			GFrame_GetActiveStatus

#define GSVFrame_OnCreate                         GFrame_OnCreate
#define GSVFrame_PreDelete                        GFrame_PreDelete
#define GSVFrame_PreKeyPress                      GFrame_PreKeyPress
#define GSVFrame_PreKeyRelease                    GFrame_PreKeyRelease
#define GSVFrame_OnUser                           GFrame_OnUser
#define GSVFrame_PrePress                         GFrame_PrePress
#define GSVFrame_PreRelease                       GFrame_PreRelease
#define GSVFrame_PrePaint                         GFrame_PrePaint
#define GSVFrame_OnTimer                          GFrame_OnTimer
	
#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GSVFrame_SetActiveCoordinate		GFrame_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

/* GUIデータベース対応 >> */
#define	GSVFrame_OnUpdateDB					GFrame_OnUpdateDB
/* GUIデータベース対応 << */

#define GSVFrame_IsMousePointInBounds		GFrame_IsMousePointInBounds

#ifdef __cplusplus
};
#endif

#endif /* _GSVFrame_H_ */
