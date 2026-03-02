#ifndef _GPANEL00006_H_
#define _GPANEL00006_H_
#include <genifa.h>
#include <gpanel.h>

#ifdef __cplusplus
extern "C" {
#endif

//{{CONTROL_ID
enum{
	GPANEL00006_GDUMMYTERMINATOR
};
//}}CONTROL_ID

typedef struct GPanel00006_VMT{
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
}GPanel00006_VMT;

GDefClass( GPanel00006, GPanel )
	//{{NATIVE_OBJECT_TABLE
	GBaseWindow* m_pObjectTable[194];
	//}}NATIVE_OBJECT_TABLE
GDefEnd

typedef struct GPanel00006 GPanel00006;

//{{PUBLIC_METHOD
GPanel00006 *GWNewGPanel00006( void );
const GPanel00006_VMT *GWGetGPanel00006VMT( void );
short GWInitGPanel00006( GPanel00006* pSelf );
long GPanel00006_MessageProcedure( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_CallBackMessageProcedure( void* pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
short GPanel00006_CreateChildren( void *pSelf );
GBaseWindow* GPanel00006_GetChildAt( void *pSelf, unsigned short usIdx );
//}}PUBLIC_METHOD

//{{CALLBACK_METHOD
long GPanel00006_GButton00001OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GButton00002OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GButton00003OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GButton00004OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GButton00021OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GButton00031OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GButton00041OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GButton00051OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GButton00061OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GButton00071OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GButton00081OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GButton00090OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GButton00099OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GButton00108OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GButton00117OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GButton00126OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GButton00135OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GButton00144OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GButton00153OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GButton00162OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GButton00171OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GButton00180OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GButton00189OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GButton00198OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00013OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00014OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00015OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00016OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00023OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00024OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00025OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00026OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00033OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00034OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00035OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00036OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00043OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00044OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00045OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00046OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00053OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00054OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00055OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00056OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00063OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00064OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00065OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00066OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00073OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00074OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00075OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00076OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00082OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00083OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00084OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00085OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00091OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00092OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00093OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00094OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00100OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00101OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00102OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00103OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00109OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00110OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00111OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00112OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00118OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00119OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00120OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00121OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00127OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00128OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00129OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00130OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00136OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00137OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00138OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00139OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00145OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00146OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00147OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00148OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00154OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00155OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00156OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00157OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00163OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00164OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00165OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00166OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00172OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00173OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00174OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00175OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00181OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00182OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00183OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00184OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00190OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00191OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00192OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GPanel00006_GTextBox00193OnRelease( GPanel00006 *pSelf, unsigned short usMessage, long lLParam, long lUParam );
//}}CALLBACK_METHOD

//{{OVERRIDE_CONDITION
#define OnCreate_USE 1
#define PreDelete_USE 1
#define OnTimer_USE 1
//}}OVERRIDE_CONDITION

//{{OVERRIDE_METHOD
#ifdef OnCreate_USE
void GPanel00006_OnCreate( void *pSelf, GBaseWindow *pParent, short *pReturnValue );
#endif
#ifdef PreDelete_USE
void GPanel00006_PreDelete( void *pSelf );
#endif
#ifdef PreKeyPress_USE
short GPanel00006_PreKeyPress ( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus, long *pReturnValue);
#endif
#ifdef PreKeyRelease_USE
short GPanel00006_PreKeyRelease( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
#endif
#ifdef OnUser_USE
void GPanel00006_OnUser( void *pSelf, long lLParam, long lUParam, long *pReturnValue );
#endif
#ifdef PrePress_USE
short GPanel00006_PrePress( void *pSelf, unsigned long ulStatus, GPoint gptPoint, long *pReturnValue);
#endif
#ifdef PreRelease_USE
short GPanel00006_PreRelease( void *pSelf, unsigned long ulStatus, GPoint gptPoint);
#endif
#ifdef PrePaint_USE
short GPanel00006_PrePaint( void *pSelf, GWDC *pDC );
#endif
#ifdef OnTimer_USE
void GPanel00006_OnTimer( void *pSelf, unsigned short usTimerID );
#endif
#ifdef OnActive_USE
void GPanel00006_OnActive( void *pSelf );
#endif
#ifdef OnUpdateDB_USE
void GPanel00006_OnUpdateDB( void *pSelf, void *pParam );
#endif
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
#ifdef OnMouseMove_USE
long GPanel00006_OnMouseMove( void *pSelf, unsigned long ulStatus, GPoint gptPoint);
#endif
#endif /* _ENABLE_MOUSEMOVE_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
//}}OVERRIDE_METHOD

//{{PROTECTED_METHOD
/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GPanel00006_GetType					GPanel_GetType
#define GPanel00006_GetID						GPanel_GetID
#define GPanel00006_GetXPosition				GPanel_GetXPosition
#define GPanel00006_GetYPosition				GPanel_GetYPosition
#define GPanel00006_GetPosition				GPanel_GetPosition
#define GPanel00006_GetWidth					GPanel_GetWidth
#define GPanel00006_GetHeight					GPanel_GetHeight
#define GPanel00006_GetSize					GPanel_GetSize
#define GPanel00006_SetBounds					GPanel_SetBounds
#define GPanel00006_GetBounds					GPanel_GetBounds
#define GPanel00006_CalcClientRect			GPanel_CalcClientRect
#define GPanel00006_GetClientRect				GPanel_GetClientRect
#define GPanel00006_ClientToScreen			GPanel_ClientToScreen
#define GPanel00006_GetStyle					GPanel_GetStyle
#define GPanel00006_SetVisibleStatus			GPanel_SetVisibleStatus
#define GPanel00006_GetVisibleStatus			GPanel_GetVisibleStatus
#define GPanel00006_SetEnableStatus			GPanel_SetEnableStatus
#define GPanel00006_GetEnableStatus			GPanel_GetEnableStatus
#define GPanel00006_SetConsumableStatus		GPanel_SetConsumableStatus
#define GPanel00006_GetConsumableStatus		GPanel_GetConsumableStatus
#define GPanel00006_SetCaptionStatus			GPanel_SetCaptionStatus
#define GPanel00006_GetCaptionStatus			GPanel_GetCaptionStatus
#define GPanel00006_SetFocusStatus			GPanel_SetFocusStatus
#define GPanel00006_GetFocusStatus			GPanel_GetFocusStatus
#define GPanel00006_SetStyleStatus			GPanel_SetStyleStatus
#define GPanel00006_GetStyleStatus			GPanel_GetStyleStatus
#define GPanel00006_SetParent					GPanel_SetParent
#define GPanel00006_GetParent					GPanel_GetParent
#define GPanel00006_SetFocusInformation		GPanel_SetFocusInformation
#define GPanel00006_GetFocusInformation		GPanel_GetFocusInformation
#define GPanel00006_ImportProperty			GPanel_ImportProperty
#define GPanel00006_ExportProperty			GPanel_ExportProperty
#define GPanel00006_Create					GPanel_Create
#define GPanel00006_Delete					GPanel_Delete
#define GPanel00006_Paint						GPanel_Paint
#define GPanel00006_OnDraw					GPanel_OnDraw
#define GPanel00006_OnNcDraw					GPanel_OnNcDraw
#define GPanel00006_AddRefreshRect			GPanel_AddRefreshRect
#define GPanel00006_MouseMove					GPanel_MouseMove
#define GPanel00006_OnNcMouseMove				GPanel_OnNcMouseMove
#define GPanel00006_LButtonPress				GPanel_LButtonPress
#define GPanel00006_OnLButtonPress			GPanel_OnLButtonPress
#define GPanel00006_OnNcLButtonPress			GPanel_OnNcLButtonPress
#define GPanel00006_LButtonRelease			GPanel_LButtonRelease
#define GPanel00006_OnLButtonRelease			GPanel_OnLButtonRelease
#define GPanel00006_OnNcLButtonRelease		GPanel_OnNcLButtonRelease
#define GPanel00006_RButtonPress				GPanel_RButtonPress
#define GPanel00006_OnRButtonPress			GPanel_OnRButtonPress
#define GPanel00006_OnNcRButtonPress			GPanel_OnNcRButtonPress
#define GPanel00006_RButtonRelease			GPanel_RButtonRelease
#define GPanel00006_OnRButtonRelease			GPanel_OnRButtonRelease
#define GPanel00006_OnNcRButtonRelease		GPanel_OnNcRButtonRelease
#define GPanel00006_KeyPress					GPanel_KeyPress
#define GPanel00006_KeyRelease				GPanel_KeyRelease
#define GPanel00006_SetFocus					GPanel_SetFocus
#define GPanel00006_KillFocus					GPanel_KillFocus
#define GPanel00006_Timer						GPanel_Timer
#define GPanel00006_User						GPanel_User
#define GPanel00006_Char						GPanel_Char
#define GPanel00006_Close						GPanel_Close
#define GPanel00006_DeleteChild				GPanel_DeleteChild
#define GPanel00006_GetClientRect				GPanel_GetClientRect
#define GPanel00006_ClientToScreen			GPanel_ClientToScreen
#define GPanel00006_SetMemorySpace			GPanel_SetMemorySpace
#define GPanel00006_GetMemorySpace			GPanel_GetMemorySpace
#define GPanel00006_SetDrawForceStatus 		GPanel_SetDrawForceStatus
#define GPanel00006_GetDrawForceStatus 		GPanel_GetDrawForceStatus
#define GPanel00006_SetRedrawStatus 			GPanel_SetRedrawStatus
#define GPanel00006_GetRedrawStatus 			GPanel_GetRedrawStatus
#define GPanel00006_ClearDrawStatus 			GPanel_ClearDrawStatus
#define GPanel00006_AddDirtyRect 				GPanel_AddDirtyRect
#define GPanel00006_SetPrevTimerObject GPanel_SetPrevTimerObject
#define GPanel00006_GetPrevTimerObject GPanel_GetPrevTimerObject
#define GPanel00006_SetNextTimerObject GPanel_SetNextTimerObject
#define GPanel00006_GetNextTimerObject GPanel_GetNextTimerObject

#define	GPanel00006_SetBackGroundDesign		GPanel_SetBackGroundDesign
#define	GPanel00006_GetBackGroundDesign		GPanel_GetBackGroundDesign
#define	GPanel00006_AddChild					GPanel_AddChild
#define	GPanel00006_DeleteAllChildren			GPanel_DeleteAllChildren
#define	GPanel00006_GetChild					GPanel_GetChild
#define	GPanel00006_GetChildList				GPanel_GetChildList
#define	GPanel00006_DrawChildren				GPanel_DrawChildren
#define	GPanel00006_DrawBackGround			GPanel_DrawBackGround
#define	GPanel00006_SetActiveChild			GPanel_SetActiveChild
#define	GPanel00006_GetActiveChild			GPanel_GetActiveChild
#define	GPanel00006_EndModal					GPanel_EndModal
#define	GPanel00006_AddBlinkControl			GPanel_AddBlinkControl
#define	GPanel00006_RemoveBlinkControl		GPanel_RemoveBlinkControl
#define	GPanel00006_AddScrollControl			GPanel_AddScrollControl
#define	GPanel00006_RemoveScrollControl		GPanel_RemoveScrollControl
#define GPanel00006_SetPictureData			GPanel_SetPictureData
#define GPanel00006_GetPictureData			GPanel_GetPictureData
#define GPanel00006_GetPositionChild			GPanel_GetPositionChild
#ifndef	_DISABLE_GLAYER_
	// レイヤ対応 >>
#define GPanel00006_AddDirtyRectLayer			GPanel_AddDirtyRectLayer			
#define GPanel00006_SetDrawForceStatusLayer	GPanel_SetDrawForceStatusLayer
#define GPanel00006_GetDrawForceStatusLayer	GPanel_GetDrawForceStatusLayer
#define GPanel00006_SetRedrawStatusLayer		GPanel_SetRedrawStatusLayer
#define GPanel00006_GetRedrawStatusLayer		GPanel_GetRedrawStatusLayer
#define GPanel00006_SetLayerID				GPanel_SetLayerID
#define GPanel00006_GetLayerID				GPanel_GetLayerID
	// レイヤ対応 <<
#endif /* _DISABLE_GLAYER_ */
#define GPanel00006_HoldImageData				GPanel_HoldImageData
#define GPanel00006_GetImageData				GPanel_GetImageData
#define GPanel00006_CleanImageData			GPanel_CleanImageData
#define GPanel00006_Active					GPanel_Active
#define GPanel00006_SetActiveStatus			GPanel_SetActiveStatus
#define GPanel00006_GetActiveStatus			GPanel_GetActiveStatus

#ifndef OnCreate_USE
#define GPanel00006_OnCreate					GPanel_OnCreate
#endif
#ifndef PreDelete_USE
#define GPanel00006_PreDelete					GPanel_PreDelete
#endif
#ifndef PreKeyPress_USE
#define GPanel00006_PreKeyPress				GPanel_PreKeyPress
#endif
#ifndef PreKeyRelease_USE
#define GPanel00006_PreKeyRelease				GPanel_PreKeyRelease
#endif
#ifndef OnUser_USE
#define GPanel00006_OnUser					GPanel_OnUser
#endif
#ifndef PrePress_USE
#define GPanel00006_PrePress					GPanel_PrePress
#endif
#ifndef PreRelease_USE
#define GPanel00006_PreRelease				GPanel_PreRelease
#endif
#ifndef PrePaint_USE
#define GPanel00006_PrePaint					GPanel_PrePaint
#endif
#ifndef OnTimer_USE
#define GPanel00006_OnTimer					GPanel_OnTimer
#endif
#ifndef OnActive_USE
#define GPanel00006_OnActive					GPanel_OnActive
#endif
#ifndef OnUpdateDB_USE
#define GPanel00006_OnUpdateDB				GPanel_OnUpdateDB
#endif
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
#ifndef OnMouseMove_USE
#define GPanel00006_OnMouseMove				GPanel_OnMouseMove
#endif
#endif /* _ENABLE_MOUSEMOVE_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GPanel00006_SetActiveCoordinate		GPanel_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
#define GPanel00006_IsMousePointInBounds		GPanel_IsMousePointInBounds
#define GPanel00006_SetNoResponseBaseArea		GPanel_SetNoResponseBaseArea
#define GPanel00006_GetNoResponseBaseArea		GPanel_GetNoResponseBaseArea
#define GPanel00006_SetReleaseType			GPanel_SetReleaseType
#define GPanel00006_GetReleaseType			GPanel_GetReleaseType
//#define GPanel00006_GetChildAt				GPanel_GetChildAt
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

#define GDefCBMsg_GPanel00006( GClassName, message, id, method )\
	if( (usMessage == message) && (usID == id) ){\
		return method( (GPanel00006*)pSelf, usMessage, lLParam, lUParam );\
	}\

#ifdef __cplusplus
};
#endif

#endif /* _GPANEL00006_H_ */
