#ifndef _GBASEWINDOW_H_
#define _GBASEWINDOW_H_
#include <genifa.h>
#include <gwin.h>
#include <gobject.h>
#include <gwdc.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GBaseWindow GBaseWindow;

typedef struct GBaseWindow_VMT{
	/* GObjectのメソッド */
	long (*MessageProcedure)( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
	long (*CallBackMessageProcedure)( void* pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
	/* GBaseWindowのメソッド */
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
	void (*CalcClientRect)(  void* pSelf, GRect *pClient );
	void (*GetClientRect)( void *pSelf, GRect *pClient );
	void (*ClientToScreen)( void *pSelf, GRect *pRect );
	unsigned long (*GetStyle)( void *pSelf );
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
	void (*SetParent)(  void* pSelf, GBaseWindow *pParent);
	GBaseWindow* (*GetParent)(  void* pSelf );
	void (*SetFocusInformation)( void * pSelf, GFocusInformation *pFocusInfo );
	GFocusInformation *(*GetFocusInformation)( void * pSelf );
	short (*Create)( void *pSelf, GBaseWindow *pParent );
	void (*Delete)( void *pSelf );
	short (*ImportProperty)( void *pSelf, const GBaseWindowProperty *pProperty );
	void (*ExportProperty)( void *pSelf, GBaseWindowProperty *pProperty );
	void (*Paint)(  void *pSelf, GWDC *pDC );
	void (*OnDraw)(  void *pSelf, GWDC *pDC );
	void (*OnNcDraw)(  void *pSelf, GWDC *pDC );
	void (*AddRefreshRect)( void *pSelf, GRect *pRefresh, short nErase );
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	long (*MouseMove)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnMouseMove)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcMouseMove)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */
	long (*LButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnLButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcLButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*LButtonRelease)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnLButtonRelease)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnNcLButtonRelease)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
#ifdef _ENABLE_RBUTTON_
	long (*RButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnRButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcRButtonPress)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*RButtonRelease)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnRButtonRelease)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
	void (*OnNcRButtonRelease)(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */
	long (*KeyPress)(  void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
	void (*KeyRelease)(  void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
	void (*SetFocus)(  void *pSelf );
	void (*KillFocus)(  void *pSelf );
	void (*Timer)(  void *pSelf, unsigned short usTimerID );
	long (*User)(  void *pSelf, long lLParam, long lUParam );
	void (*Char)( void * pSelf, unsigned short usCharCode, unsigned long ulStatus );
	void (*Close)( void * pSelf );
	void (*DeleteChild)( void * pSelf, GBaseWindow *pChild );
	void (*SetMemorySpace)( void *pSelf, unsigned char ucType, unsigned char ucPlane );
	void (*GetMemorySpace)( void *pSelf, unsigned char* ucType, unsigned char* ucPlane );
/*  高速描画版処理追加 2003/07/15 >> */
	void (*SetDrawForceStatus)( void *pSelf, short nStatus );
	short (*GetDrawForceStatus)( void *pSelf );	
	void (*SetRedrawStatus)( void *pSelf, short nStatus );
	short (*GetRedrawStatus)( void *pSelf );
	void (*ClearDrawStatus)( void *pSelf );
	void (*AddDirtyRect)(	 void *pSelf, GRect *pRefreshRect, short fErase );
/*  高速描画版処理追加 2003/07/15 << */
	void (*SetPrevTimerObject)( void *pSelf, GBaseWindow *pbwPrev );
	GBaseWindow* (*GetPrevTimerObject)( void *pSelf );
	void (*SetNextTimerObject)( void *pSelf, GBaseWindow *pbwNext  );
	GBaseWindow* (*GetNextTimerObject)( void *pSelf );

#ifndef	_DISABLE_GLAYER_
	/*  レイヤ対応 >> */
	void (*AddDirtyRectLayer)( void *pSelf, unsigned short usLayerID, GRect *pRefreshRect, short fErase );
	void (*SetDrawForceStatusLayer)( void *pSelf,  unsigned short usLayerID, short nStatus );		/* 設定	*/
	short (*GetDrawForceStatusLayer)( void *pSelf,  unsigned short usLayerID );						/* 取得	*/
	void (*SetRedrawStatusLayer)( void *pSelf,  unsigned short usLayerID, short nStatus );			/* 設定	*/
	short (*GetRedrawStatusLayer)( void *pSelf,  unsigned short usLayerID );						/* 取得	*/
	void (*SetLayerID)( void *pSelf, unsigned short usLayerID );
	unsigned short (*GetLayerID)( void *pSelf );
	/*  レイヤ対応 << */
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
}GBaseWindow_VMT;

/* GBaseWindowのメンバ */
GDefClass( GBaseWindow, GObject )
	unsigned short usType;
	unsigned short usID;
	short nX;
	short nY;
	short nWidth;
	short nHeight;
	unsigned long ulStyle;
	GBaseWindow *pParent;
	GFocusInformation	*pFocusInfo;
	GBaseWindow *gcbwPrevTimerObject;
	GBaseWindow *gcbwNextTimerObject;
	unsigned char ucMemorySpaceType;
	unsigned char ucMemorySpacePlane;
#ifndef	_DISABLE_GLAYER_
	unsigned short usLayerID;
	unsigned long ulLayerDrawFlag;
#endif /* _DISABLE_GLAYER_ */
	short nActive;				/* アクティブフラグ				*/
	short fTransformBounds;		/*								*/
	GRect grTransformBounds;	/*								*/
	void *pvImageData;			/* イメージデータポインタ		*/
	void *pvAlphaData;			/* α値用データポインタ			*/
#if     (_USE_MULTI_COORDINATE_ != 0)
	GBound *pgbCoords;			/* 複数座標値配列へのポインタ	*/
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
GDefEnd

/* GBaseWindow生成初期化関数群 */
GBaseWindow* GWNewGBaseWindow( void );	/*  ILC 引数がない場合の宣言修正; */
const GBaseWindow_VMT *GWGetGBaseWindowVMT( void );	/*  ILC 引数がない場合の宣言修正; */
short GWInitGBaseWindow( GBaseWindow* pSelf );

/* GBaseWindow専用関数群 */
long GBaseWindow_MessageProcedure( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GBaseWindow_CallBackMessageProcedure( void* pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
unsigned short GBaseWindow_GetType( void* pSelf );
unsigned short GBaseWindow_GetID( void* pSelf );
short GBaseWindow_GetXPosition( void* pSelf );
short GBaseWindow_GetYPosition( void* pSelf );
void GBaseWindow_GetPosition( void* pSelf, GPoint *pPosition );
short GBaseWindow_GetWidth( void* pSelf );
short GBaseWindow_GetHeight( void* pSelf );
void GBaseWindow_GetSize( void* pSelf, GPoint *pSize );
void GBaseWindow_SetBounds( void* pSelf, GRect *pBounds );
void GBaseWindow_GetBounds( void* pSelf, GRect *pBounds );
void GBaseWindow_CalcClientRect(  void* pSelf, GRect *pClient );
void GBaseWindow_GetClientRect( void *pSelf, GRect *pClient );
void GBaseWindow_ClientToScreen( void *pSelf, GRect *pRect );
unsigned long GBaseWindow_GetStyle(  void *pSelf );
void GBaseWindow_SetVisibleStatus( void *pSelf, short fStatus );
short GBaseWindow_GetVisibleStatus( void *pSelf );
void GBaseWindow_SetEnableStatus( void *pSelf, short fStatus );
short GBaseWindow_GetEnableStatus( void *pSelf );
void GBaseWindow_SetConsumableStatus( void *pSelf, short fStatus );
short GBaseWindow_GetConsumableStatus( void *pSelf );
void GBaseWindow_SetCaptionStatus( void *pSelf, short fStatus );
short GBaseWindow_GetCaptionStatus( void *pSelf );
void GBaseWindow_SetFocusStatus( void *pSelf, short fStatus );
short GBaseWindow_GetFocusStatus( void *pSelf );
void GBaseWindow_SetStyleStatus( void* pSelf, unsigned long ulStyle, short fStatus );
short GBaseWindow_GetStyleStatus( void* pSelf, unsigned long ulStyle );
void GBaseWindow_SetParent(  void* pSelf, GBaseWindow *pParent);
void GBaseWindow_SetFocusInformation( void * pSelf, GFocusInformation *pFocusInfo );
GFocusInformation *GBaseWindow_GetFocusInformation( void * pSelf );
GBaseWindow* GBaseWindow_GetParent(  void* pSelf );
short GBaseWindow_ImportProperty( void *pSelf, const GBaseWindowProperty *pProperty );
void GBaseWindow_ExportProperty( void *pSelf, GBaseWindowProperty *pProperty );
short GBaseWindow_Create( void *pSelf, GBaseWindow *pParent );
void GBaseWindow_Delete( void *pSelf );
void GBaseWindow_Paint(  void *pSelf, GWDC *pDC );
void GBaseWindow_OnDraw(  void *pSelf, GWDC *pDC );
void GBaseWindow_OnNcDraw(  void *pSelf, GWDC *pDC );
void GBaseWindow_AddRefreshRect( void *pSelf, GRect *pRefresh, short nErase );

#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
long GBaseWindow_MouseMove(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
long GBaseWindow_OnMouseMove(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
long GBaseWindow_OnNcMouseMove(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */
long GBaseWindow_LButtonPress(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
long GBaseWindow_OnLButtonPress(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
long GBaseWindow_OnNcLButtonPress(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
void GBaseWindow_LButtonRelease(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
void GBaseWindow_OnLButtonRelease(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
void GBaseWindow_OnNcLButtonRelease(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
#ifdef _ENABLE_RBUTTON_
long GBaseWindow_RButtonPress(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
long GBaseWindow_OnRButtonPress(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
long GBaseWindow_OnNcRButtonPress(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
void GBaseWindow_RButtonRelease(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
void GBaseWindow_OnRButtonRelease(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
void GBaseWindow_OnNcRButtonRelease(  void *pSelf, unsigned long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

long GBaseWindow_KeyPress(  void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
void GBaseWindow_KeyRelease(  void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
void GBaseWindow_SetFocus(  void *pSelf );
void GBaseWindow_KillFocus(  void *pSelf );
void GBaseWindow_Timer(  void *pSelf, unsigned short usTimerID );
long GBaseWindow_User(  void *pSelf, long lLParam, long lUParam );
void GBaseWindow_Char( void * pSelf, unsigned short usCharCode, unsigned long ulStatus );
void GBaseWindow_Close( void * pSelf );
void GBaseWindow_DeleteChild( void * pSelf, GBaseWindow *pChild );
void GBaseWindow_SetMemorySpace( void *pSelf, unsigned char ucType, unsigned char ucPlane );
void GBaseWindow_GetMemorySpace( void *pSelf, unsigned char* ucType, unsigned char* ucPlane );
/*  高速描画版処理追加 >> */
void GBaseWindow_SetDrawForceStatus( void *pSelf, short nStatus );		/* 設定	*/
short GBaseWindow_GetDrawForceStatus( void *pSelf );					/* 取得	*/
void GBaseWindow_SetRedrawStatus( void *pSelf, short nStatus );			/* 設定	*/
short GBaseWindow_GetRedrawStatus( void *pSelf );						/* 取得	*/
void GBaseWindow_ClearDrawStatus( void *pSelf );
void GBaseWindow_AddDirtyRect(	 void *pSelf, GRect *pRefreshRect, short fErase );
/*  高速描画版処理追加 << */
void GBaseWindow_SetPrevTimerObject( void *pSelf, GBaseWindow *pbwPrev );
GBaseWindow* GBaseWindow_GetPrevTimerObject( void *pSelf );
void GBaseWindow_SetNextTimerObject( void *pSelf, GBaseWindow *pbwNext  );
GBaseWindow* GBaseWindow_GetNextTimerObject( void *pSelf );

/*  レイヤ対応 >> */
void GBaseWindow_AddDirtyRectLayer( void *pSelf, unsigned short usLayerID, GRect *pRefreshRect, short fErase );
void GBaseWindow_SetDrawForceStatusLayer( void *pSelf,  unsigned short usLayerID, short nStatus );		/* 設定	*/
short GBaseWindow_GetDrawForceStatusLayer( void *pSelf,  unsigned short usLayerID );						/* 取得	*/
void GBaseWindow_SetRedrawStatusLayer( void *pSelf,  unsigned short usLayerID, short nStatus );			/* 設定	*/
short GBaseWindow_GetRedrawStatusLayer( void *pSelf,  unsigned short usLayerID );						/* 取得	*/
void GBaseWindow_SetLayerID( void *pSelf, unsigned short usLayerID );
unsigned short GBaseWindow_GetLayerID( void *pSelf );
/*  レイヤ対応 << */

void *GBaseWindow_HoldImageData(void *pSelf, HGVRAM hGVram, GBitBltSrc tBitBltSrc);
void *GBaseWindow_GetImageData(void *pSelf, HGVRAM hGVram, GBitBltSrc tBitBltSrc);
void GBaseWindow_CleanImageData(void *pSelf);

short GBaseWindow_SetTransformBounds( void *pSelf, GRect *pRect );
short GBaseWindow_GetTransformBounds( void *pSelf, GRect *pRect );
short GBaseWindow_GetTransformClientRect( void *pSelf, GRect *pRect );

void GBaseWindow_Active( void *pSelf );
void GBaseWindow_OnActive( void *pSelf );
void GBaseWindow_SetActiveStatus( void *pSelf, short nActive );
short GBaseWindow_GetActiveStatus( void *pSelf );

void GBaseWindow_OnCreate( void *pSelf, GBaseWindow *pParent, short *pReturnValue );
void GBaseWindow_PreDelete( void *pSelf );
short GBaseWindow_PreKeyPress( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus, long *pReturnValue);
short GBaseWindow_PreKeyRelease( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
void GBaseWindow_OnUser( void *pSelf, long lLParam, long lUParam, long *pReturnValue );
short GBaseWindow_PrePress( void *pSelf, unsigned long ulStatus, GPoint gptPoint, long *pReturnValue);
short GBaseWindow_PreRelease( void *pSelf, unsigned long ulStatus, GPoint gptPoint);
short GBaseWindow_PrePaint( void *pSelf, GWDC *pDC );
void GBaseWindow_OnTimer( void *pSelf, unsigned short usTimerID );
#if		(_USE_MULTI_COORDINATE_ != 0)
short GBaseWindow_SetActiveCoordinate(void *pSelf, short nActive);
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
/* GUIデータベース対応 >> */
void GBaseWindow_OnUpdateDB( void *pSelf, void* pParam );	/* GUIデータベース 更新通知用	*/
/* GUIデータベース対応 << */
short GBaseWindow_IsMousePointInBounds( void* pSelf, GPoint gptPoint );

#ifdef __cplusplus
};
#endif

#endif /* _GBASEWINDOW_H_ */
