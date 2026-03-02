#ifndef _GNUMBMP_H_
#define _GNUMBMP_H_
#include <genifa.h>
#include <gwin.h>
#include <gcontrol.h>

#ifdef __cplusplus
extern "C" {
#endif

#define MAX_DIGIT_NUM 32	/*桁数最大値*/

typedef struct GNumbmp GNumbmp;

typedef struct GNumbmp_VMT{
	/* GControl	>> */
	/* GBaseWindow	>> */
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
	/* GBaseWindow	>> */

	long (*CallBackMessage)( void *pSelf, unsigned short usMessage, long lLParam, long lUParam );
	void (*SetPrevBlinkControl)( void *pSelf, GControl *pvPrev );
	GControl* (*GetPrevBlinkControl)( void *pSelf );
	void (*SetNextBlinkControl)( void *pSelf, GControl *pvNext );
	GControl* (*GetNextBlinkControl)( void *pSelf );
	void (*SetBlinkStatus)( void *pSelf, unsigned char ucBlinkStatus );
	unsigned char (*GetBlinkStatus)( void *pSelf );
	void (*SetBlinkEnableStatus)( void *pSelf, unsigned char ucEnable );
	unsigned char (*GetBlinkEnableStatus)( void *pSelf ); 
	void (*StartCaptionBlink)( void *pSelf );
	void (*StopCaptionBlink)( void *pSelf );
	void (*SetBlinkType)( void *pSelf, unsigned char ucBlinkType );
	unsigned char (*GetBlinkType)( void *pSelf );
	void (*SetPrevScrollControl)( void *pSelf, GControl *pvPrev );
	GControl* (*GetPrevScrollControl)( void *pSelf );
	void (*SetNextScrollControl)( void *pSelf, GControl *pvNext );
	GControl* (*GetNextScrollControl)( void *pSelf );
	void (*StartCaptionScroll)( void *pSelf );
	void (*StopCaptionScroll)( void *pSelf );
	void (*PauseCaptionScroll)( void *pSelf );
	void (*RestartCaptionScroll)( void *pSelf );
	void (*SetCaptionScrollStatus)( void *pSelf, unsigned char ucStatus );
	unsigned char (*GetCaptionScrollStatus)( void *pSelf );
	short (*IsCaptionOutOfBounds)( void *pSelf );
	void (*SetCaptionScrollDelayTime)( void *pSelf, unsigned long ulTime );
	unsigned long (*GetCaptionScrollDelayTime)( void *pSelf );
	void (*SetCaptionScrollRefreshTime)( void *pSelf, unsigned long ulTime );
	unsigned long (*GetCaptionScrollRefreshTime)( void *pSelf );
	void (*SetCaptionScrollMovementValue)( void *pSelf, unsigned short usMovementValue );
	unsigned short  (*GetCaptionScrollMovementValue)( void *pSelf );
	void (*SetCaptionScrollStartPosition)( void *pSelf, unsigned char ucStartPosition );
	unsigned char (*GetCaptionScrollStartPosition)( void *pSelf );
	void (*SetCaptionScrollPosition)( void *pSelf, long lPosition );
	long (*GetCaptionScrollPosition)( void *pSelf );
	short (*IsCaptionScrollFinish)( void *pSelf );
	void (*SetCaptionScrollEnable)( void *pSelf, unsigned char ucEnable );
	unsigned char (*GetCaptionScrollEnable)( void *pSelf );
	void (*UpdateScroll)( void *pSelf );
	void (*DrawControl)( void *pSelf, GWDC *pDC );
#if		(_USE_OUTPUT_SELECT_ != 0)
	short (*SetOutputSelect)(void *pSelf, short nOutput, short nEnable);
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
	/* GControl	<< */

	/* GNumbmpのメソッド */
	short (*ChangeCalcMode)( void* pSelf, unsigned char ucMode );
	short (*SetNumberString)( void* pSelf, GTCHAR* pNumString );
	short (*GetNumberString)( void* pSelf, GTCHAR* pNumString, long lMaxCount );
	short (*SetNumBitmapDataID)( void* pSelf, unsigned short usID );
	unsigned short (*GetNumBitmapDataID)( void* pSelf );
	short (*SetDigit)( void* pSelf, unsigned short usDigit );
	unsigned short (*GetDigit)( void* pSelf );
}GNumbmp_VMT;

GDefClass( GNumbmp, GControl )
	/* GNumbmpのメンバ変数 */
	unsigned short usNumBitmapID;			/* ビットマップリソースID	*/
	unsigned short usDigit;					/* 表示桁数 */
	GTCHAR* pNumberString;					/* 表示文字列 */
	GRect* pStringRect;						/* 表示各桁矩形領域配列 */
	unsigned char ucAutoCalcMode;			/* 領域自動計算モード */
	unsigned short* pusImageID;				/* 表示各桁イメージID配列 */
GDefEnd

GNumbmp *GWNewGNumbmp( void );
const GNumbmp_VMT *GWGetGNumbmpVMT( void );
short GWInitGNumbmp( GNumbmp* pSelf );

long GNumbmp_MessageProcedure( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GNumbmp_CallBackMessageProcedure( void* pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
short GNumbmp_ImportProperty( void* pSelf, const GBaseWindowProperty *pImport );
void GNumbmp_ExportProperty( void* pSelf, GBaseWindowProperty *pExport );
void GNumbmp_DrawControl(  void* pSelf, GWDC *pDC );

/*short GNumbmp_IsCaptionOutOfBounds( void *pSelf );*/
/*short GNumbmp_IsCaptionScrollFinish( void *pSelf );*/
/*short GNumbmp_CalcStringRec( void* pSelf );*/
short GNumbmp_ChangeCalcMode( void* pSelf, unsigned char ucMode );
short GNumbmp_SetNumberString( void* pSelf, GTCHAR* pNumString );
short GNumbmp_GetNumberString( void* pSelf, GTCHAR* pNumString, long lMaxCount );
short GNumbmp_SetNumBitmapDataID( void* pSelf, unsigned short usID );
unsigned short GNumbmp_GetNumBitmapDataID( void* pSelf );
short GNumbmp_SetDigit( void* pSelf, unsigned short usDigit );
unsigned short GNumbmp_GetDigit( void* pSelf );
void GNumbmp_Delete( void * pSelf );
/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GNumbmp_GetType						GControl_GetType
#define GNumbmp_GetID						GControl_GetID
#define GNumbmp_GetXPosition				GControl_GetXPosition
#define GNumbmp_GetYPosition				GControl_GetYPosition
#define GNumbmp_GetPosition					GControl_GetPosition
#define GNumbmp_GetWidth					GControl_GetWidth
#define GNumbmp_GetHeight					GControl_GetHeight
#define GNumbmp_GetSize						GControl_GetSize
#define GNumbmp_SetBounds					GControl_SetBounds
#define GNumbmp_GetBounds					GControl_GetBounds
#define GNumbmp_CalcClientRect				GControl_CalcClientRect
#define GNumbmp_GetClientRect				GControl_GetClientRect
#define GNumbmp_ClientToScreen				GControl_ClientToScreen
#define GNumbmp_GetStyle					GControl_GetStyle
#define GNumbmp_SetVisibleStatus			GControl_SetVisibleStatus
#define GNumbmp_GetVisibleStatus			GControl_GetVisibleStatus
#define GNumbmp_SetEnableStatus				GControl_SetEnableStatus
#define GNumbmp_GetEnableStatus				GControl_GetEnableStatus
#define GNumbmp_SetConsumableStatus			GControl_SetConsumableStatus
#define GNumbmp_GetConsumableStatus			GControl_GetConsumableStatus
#define GNumbmp_SetCaptionStatus			GControl_SetCaptionStatus
#define GNumbmp_GetCaptionStatus			GControl_GetCaptionStatus
#define GNumbmp_SetFocusStatus				GControl_SetFocusStatus
#define GNumbmp_GetFocusStatus				GControl_GetFocusStatus
#define GNumbmp_SetStyleStatus				GControl_SetStyleStatus
#define GNumbmp_GetStyleStatus				GControl_GetStyleStatus
#define GNumbmp_SetParent					GControl_SetParent
#define GNumbmp_GetParent					GControl_GetParent
#define GNumbmp_SetFocusInformation			GControl_SetFocusInformation
#define GNumbmp_GetFocusInformation			GControl_GetFocusInformation
#define GNumbmp_Create						GControl_Create
/*#define GNumbmp_Delete					    GControl_Delete*/
#define GNumbmp_Paint						GControl_Paint
#define GNumbmp_OnDraw						GControl_OnDraw
#define GNumbmp_OnNcDraw					GControl_OnNcDraw
#define GNumbmp_AddRefreshRect				GControl_AddRefreshRect
#define GNumbmp_MouseMove					GControl_MouseMove
#define GNumbmp_OnMouseMove					GControl_OnMouseMove
#define GNumbmp_OnNcMouseMove				GControl_OnNcMouseMove
#define GNumbmp_LButtonPress				GControl_LButtonPress
#define GNumbmp_OnLButtonPress				GControl_OnLButtonPress
#define GNumbmp_OnNcLButtonPress			GControl_OnNcLButtonPress
#define GNumbmp_LButtonRelease				GControl_LButtonRelease
#define GNumbmp_OnLButtonRelease			GControl_OnLButtonRelease
#define GNumbmp_OnNcLButtonRelease			GControl_OnNcLButtonRelease
#define GNumbmp_RButtonPress				GControl_RButtonPress
#define GNumbmp_OnRButtonPress				GControl_OnRButtonPress
#define GNumbmp_OnNcRButtonPress			GControl_OnNcRButtonPress
#define GNumbmp_RButtonRelease				GControl_RButtonRelease
#define GNumbmp_OnRButtonRelease			GControl_OnRButtonRelease
#define GNumbmp_OnNcRButtonRelease			GControl_OnNcRButtonRelease
#define GNumbmp_KeyPress					GControl_KeyPress
#define GNumbmp_KeyRelease					GControl_KeyRelease
#define GNumbmp_SetFocus					GControl_SetFocus
#define GNumbmp_KillFocus					GControl_KillFocus
#define GNumbmp_Timer						GControl_Timer
#define GNumbmp_User						GControl_User
#define GNumbmp_Char						GControl_Char
#define GNumbmp_Close						GControl_Close
#define GNumbmp_DeleteChild					GControl_DeleteChild
#define GNumbmp_ClientToScreen				GControl_ClientToScreen
#define GNumbmp_SetMemorySpace				GControl_SetMemorySpace
#define GNumbmp_GetMemorySpace				GControl_GetMemorySpace
#define GNumbmp_CallBackMessage				GControl_CallBackMessage
#define GNumbmp_SetDrawForceStatus 			GControl_SetDrawForceStatus
#define GNumbmp_GetDrawForceStatus 			GControl_GetDrawForceStatus
#define GNumbmp_SetRedrawStatus 			GControl_SetRedrawStatus
#define GNumbmp_GetRedrawStatus 			GControl_GetRedrawStatus
#define GNumbmp_ClearDrawStatus 			GControl_ClearDrawStatus
#define GNumbmp_AddDirtyRect 				GControl_AddDirtyRect
#define GNumbmp_SetPrevTimerObject 			GControl_SetPrevTimerObject
#define GNumbmp_GetPrevTimerObject 			GControl_GetPrevTimerObject
#define GNumbmp_SetNextTimerObject 			GControl_SetNextTimerObject
#define GNumbmp_GetNextTimerObject 			GControl_GetNextTimerObject
#define GNumbmp_SetPrevBlinkControl			GControl_SetPrevBlinkControl
#define GNumbmp_GetPrevBlinkControl 		GControl_GetPrevBlinkControl
#define GNumbmp_SetNextBlinkControl 		GControl_SetNextBlinkControl
#define GNumbmp_GetNextBlinkControl 		GControl_GetNextBlinkControl
#define GNumbmp_SetBlinkStatus 				GControl_SetBlinkStatus
#define GNumbmp_GetBlinkStatus 				GControl_GetBlinkStatus
#define GNumbmp_SetBlinkEnableStatus 		GControl_SetBlinkEnableStatus
#define GNumbmp_GetBlinkEnableStatus 		GControl_GetBlinkEnableStatus
#define GNumbmp_StartCaptionBlink 			GControl_StartCaptionBlink
#define GNumbmp_StopCaptionBlink 			GControl_StopCaptionBlink
#define GNumbmp_SetBlinkType 				GControl_SetBlinkType
#define GNumbmp_GetBlinkType 				GControl_GetBlinkType
#define GNumbmp_SetPrevScrollControl 		GControl_SetPrevScrollControl
#define GNumbmp_GetPrevScrollControl 		GControl_GetPrevScrollControl
#define GNumbmp_SetNextScrollControl 		GControl_SetNextScrollControl
#define GNumbmp_GetNextScrollControl 		GControl_GetNextScrollControl
#define GNumbmp_StartCaptionScroll 			GControl_StartCaptionScroll
#define GNumbmp_StopCaptionScroll 			GControl_StopCaptionScroll
#define GNumbmp_PauseCaptionScroll 			GControl_PauseCaptionScroll
#define GNumbmp_RestartCaptionScroll 		GControl_RestartCaptionScroll
#define GNumbmp_SetCaptionScrollStatus 		GControl_SetCaptionScrollStatus
#define GNumbmp_GetCaptionScrollStatus 		GControl_GetCaptionScrollStatus
#define GNumbmp_SetCaptionScrollDelayTime 	GControl_SetCaptionScrollDelayTime
#define GNumbmp_GetCaptionScrollDelayTime 	GControl_GetCaptionScrollDelayTime
#define GNumbmp_SetCaptionScrollRefreshTime GControl_SetCaptionScrollRefreshTime
#define GNumbmp_GetCaptionScrollRefreshTime GControl_GetCaptionScrollRefreshTime
#define GNumbmp_SetCaptionScrollMovementValue GControl_SetCaptionScrollMovementValue
#define GNumbmp_GetCaptionScrollMovementValue GControl_GetCaptionScrollMovementValue
#define GNumbmp_SetCaptionScrollStartPosition GControl_SetCaptionScrollStartPosition
#define GNumbmp_GetCaptionScrollStartPosition GControl_GetCaptionScrollStartPosition
#define GNumbmp_SetCaptionScrollPosition 	GControl_SetCaptionScrollPosition
#define GNumbmp_GetCaptionScrollPosition 	GControl_GetCaptionScrollPosition
#define GNumbmp_UpdateScroll 				GControl_UpdateScroll
/*#define GNumbmp_DrawControl					GControl_DrawControl*/
#define GNumbmp_SetCaptionScrollEnable 		GControl_SetCaptionScrollEnable
#define GNumbmp_GetCaptionScrollEnable 		GControl_GetCaptionScrollEnable
#define GNumbmp_AddDirtyRectLayer			GControl_AddDirtyRectLayer			
#define GNumbmp_SetDrawForceStatusLayer		GControl_SetDrawForceStatusLayer
#define GNumbmp_GetDrawForceStatusLayer		GControl_GetDrawForceStatusLayer
#define GNumbmp_SetRedrawStatusLayer		GControl_SetRedrawStatusLayer
#define GNumbmp_GetRedrawStatusLayer		GControl_GetRedrawStatusLayer
#define GNumbmp_SetLayerID					GControl_SetLayerID
#define GNumbmp_GetLayerID					GControl_GetLayerID
#define GNumbmp_HoldImageData				GControl_HoldImageData
#define GNumbmp_GetImageData				GControl_GetImageData
#define GNumbmp_CleanImageData				GControl_CleanImageData
#define GNumbmp_Active						GControl_Active
#define GNumbmp_OnActive					GControl_OnActive
#define GNumbmp_SetActiveStatus				GControl_SetActiveStatus
#define GNumbmp_GetActiveStatus				GControl_GetActiveStatus
#define GNumbmp_IsCaptionOutOfBounds		GControl_IsCaptionOutOfBounds
#define GNumbmp_IsCaptionScrollFinish		GControl_IsCaptionScrollFinish

#define GNumbmp_OnCreate					GControl_OnCreate
#define GNumbmp_PreDelete					GControl_PreDelete
#define GNumbmp_PreKeyPress					GControl_PreKeyPress
#define GNumbmp_PreKeyRelease				GControl_PreKeyRelease
#define GNumbmp_OnUser						GControl_OnUser
#define GNumbmp_PrePress					GControl_PrePress
#define GNumbmp_PreRelease					GControl_PreRelease
#define GNumbmp_PrePaint					GControl_PrePaint
#define GNumbmp_OnTimer						GControl_OnTimer

#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GNumbmp_SetActiveCoordinate				GControl_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
/* GUIデータベース対応 >> */
#define	GNumbmp_OnUpdateDB						GControl_OnUpdateDB
/* GUIデータベース対応 << */
#define	GNumbmp_IsMousePointInBounds            GControl_IsMousePointInBounds
#if		(_USE_OUTPUT_SELECT_ != 0)
#define	GNumbmp_SetOutputSelect					GControl_SetOutputSelect
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
#ifdef __cplusplus
};
#endif

#endif /* _GNUMBMP_H_ */
