#ifndef _GTextBoxEx_H_
#define _GTextBoxEx_H_
#include <genifa.h>
#include <gwin.h>
#include <gtextbox.h>

#ifdef __cplusplus
extern "C" {
#endif

/* コントロールスタイル定義			*/
#define GTEXTBOXEX_INPUTMODE_INSERT		0x00000000
#define GTEXTBOXEX_INPUTMODE_OVERWRITE	0x00000100
#define GTEXTBOXEX_CONVERTMODE_NONE		0x00000000
#define GTEXTBOXEX_CONVERTMODE_ROM		0x00000200
#define GTEXTBOXEX_CAPSLOCK_OFF			0x00000000
#define GTEXTBOXEX_CAPSLOCK_ON			0x00000400

/* キーコード						*/
#ifdef	WIN32
#define	KEY_INSERT		0x2d		/*  Inser key */
#define	KEY_ROM			0x24		/*  ROM key		(HOMEキーで代用) */
#else /* WIN32 */
#define	KEY_INSERT		0x2d		/*  Inser key */
#define	KEY_ROM			0x24		/*  ROM key */
#endif/* WIN32 */

typedef struct GTextBoxEx GTextBoxEx;

typedef struct GTextBoxEx_VMT {
	/* GControl	>> */
	/* GBaseWindow	>> */
	long (*MessageProcedure)( void*  pSelf, unsigned short usMessage, long lLParam, long lUParam );
	long (*CallBackMessageProcedure)( void*  pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
	/* GBaseWindowのメソッド */
	unsigned short (*GetType)( void*  pSelf );
	unsigned short (*GetID)( void*	pSelf );
	short (*GetXPosition)( void*  pSelf );
	short (*GetYPosition)( void*  pSelf );
	void (*GetPosition)( void*	pSelf, GPoint *pPosition );
	short (*GetWidth)( void*  pSelf );
	short (*GetHeight)( void*  pSelf );
	void (*GetSize)( void*	pSelf, GPoint *pSize );
	void (*SetBounds)( void*  pSelf, GRect *pBounds );
	void (*GetBounds)( void*  pSelf, GRect *pBounds );
	void (*CalcClientRect)(  void*	pSelf, GRect *pClient );
	void (*GetClientRect)( void* pSelf, GRect *pClient );
	void (*ClientToScreen)( void* pSelf, GRect *pRect );
	unsigned long (*GetStyle)(	void* pSelf );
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
	short (*GetStyleStatus)( void*	pSelf, unsigned long ulStyle );
	void (*SetParent)( void*  pSelf, GBaseWindow *pParent);
	GBaseWindow* (*GetParent)( void*  pSelf );
	void (*SetFocusInformation)( void * pSelf, GFocusInformation *pFocusInfo );
	GFocusInformation *(*GetFocusInformation)( void * pSelf );
	short (*Create)( void* pSelf, GBaseWindow *pParent );
	void (*Delete)( void* pSelf );
	short (*ImportProperty)( void* pSelf, const GBaseWindowProperty *pProperty );
	void (*ExportProperty)( void* pSelf, GBaseWindowProperty *pProperty );
	void (*Paint)(	void* pSelf, GWDC *pDC );
	void (*OnDraw)(  void* pSelf, GWDC *pDC );
	void (*OnNcDraw)(  void* pSelf, GWDC *pDC );
	void (*AddRefreshRect)( void* pSelf, GRect *pRefresh, short nErase );
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	long (*MouseMove)(	void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnMouseMove)(  void* pSelf, unsigned long ulStatus, GPoint gptPoint );
	long (*OnNcMouseMove)(	void* pSelf, unsigned long ulStatus, GPoint gptPoint );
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
	void (*KillFocus)(	void* pSelf );
	void (*Timer)(	void* pSelf, unsigned short usTimerID );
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
	short (*GetDrawForceStatusLayer)( void *pSelf,	unsigned short usLayerID );						/* 取得	*/
	void (*SetRedrawStatusLayer)( void *pSelf,	unsigned short usLayerID, short nStatus );			/* 設定	*/
	short (*GetRedrawStatusLayer)( void *pSelf,  unsigned short usLayerID );						/* 取得	*/
	void (*SetLayerID)( void *pSelf, unsigned short usLayerID );
	unsigned short (*GetLayerID)( void *pSelf );
#endif/*_DISABLE_GLAYER_*/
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

	long (*CallBackMessage)( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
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
	unsigned short	(*GetCaptionScrollMovementValue)( void *pSelf );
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

	/* GTextBoxのメソッド */
	void (*SetTextType)( void* pSelf, unsigned char ucType );
	unsigned char (*GetTextType)( void* pSelf );
#ifndef __GDELETE_PROP_BORDER__
	void (*SetBorderID)( void* pSelf, unsigned short usID );
	unsigned short (*GetBorderID)( void* pSelf );
#endif/*__GDELETE_PROP_BORDER__*/
	void (*SetNormalColor)( void* pSelf, GColor gcColor );
	GColor (*GetNormalColor)( void* pSelf );
#ifndef __GDELETE_PROP_FOCUS__
	void (*SetFocusColor)( void* pSelf, GColor gcColor );
	GColor (*GetFocusColor)( void* pSelf );
#endif/*__GDELETE_PROP_FOCUS__*/
#ifndef __GDELETE_PROP_ENABLE__
	void (*SetDisableColor)( void* pSelf, GColor gcColor );
	GColor (*GetDisableColor)( void* pSelf );
#endif/*__GDELETE_PROP_ENABLE__*/
	void (*SetFontID)( void* pSelf, unsigned short usID );
	unsigned short (*GetFontID)( void* pSelf );
	void (*SetCaption)( void* pSelf, GCaption *pCaption  );
	GCaption *(*GetCaption)( void* pSelf );
	void (*SetRefuseInputNumberStatus)( void* pSelf, short fStatus );
	short (*GetRefuseInputNumberStatus)(  void* pSelf );
	void (*SetRefuseInputSmallLetterStatus)( void* pSelf, short fStatus );
	short (*GetRefuseInputSmallLetterStatus)( void* pSelf );
	void (*SetRefuseInputCapitalLetterStatus)( void* pSelf, short fStatus );
	short (*GetRefuseInputCapitalLetterStatus)( void* pSelf );
	void (*SetRefuseInputSymbolLetterStatus)( void* pSelf, short fStatus );
	short (*GetRefuseInputSymbolLetterStatus)( void* pSelf );
	void (*SetRefuseInputFullLetterStatus)( void* pSelf, short fStatus );
	short (*GetRefuseInputFullLetterStatus)(  void* pSelf );
	void (*SetCheckMaxStatus)( void* pSelf, short fStatus );
	short (*GetCheckMaxStatus)( void* pSelf );
	void (*SetCheckMinStatus)( void* pSelf, short fStatus );
	short (*GetCheckMinStatus)( void* pSelf );
	void (*SetPasswordStatus)( void* pSelf, short fStatus );
	short (*GetPasswordStatus)( void* pSelf );
	void (*SetCommaStatus)( void* pSelf, short fStatus );
	short (*GetCommaStatus)( void* pSelf );
#ifndef __GDELETE_PROP_RANGE__
	void (*SetMaxValue)( void* pSelf, GValue gvValue );
	GValue (*GetMaxValue)( void* pSelf );
	void (*SetMinValue)( void* pSelf, GValue gvValue );
	GValue (*GetMinValue)( void* pSelf );
#endif/*__GDELETE_PROP_RANGE__*/
	short (*SetStringBuffer)( void* pSelf, unsigned long ulBufferSize, GTCHAR *pStringBuffer );
	GTCHAR* (*GetStringBuffer)( void* pSelf, unsigned long *ulBufferSize  );
	short (*SetString)( void* pSelf, const GTCHAR *pString );
	short (*GetString)( void* pSelf, GTCHAR *pString, long lMaxCount );
	short (*SetValue)( void* pSelf, GValue gvValue );
	short  (*GetValue)( void* pSelf, GValue *gvValue );
	short (*CheckBorder)( void* pSelf );
	GColor (*CheckStyle)( void* pSelf );
	short (*ConfirmCharacter)( void* pSelf, unsigned short usCharCode );
	short (*FindCharacter)( void* pSelf, GTCHAR c, GTCHAR* search );
	void (*SetFormatID)( void *pSelf, unsigned short usID );
	unsigned short (*GetFormatID)( void *pSelf );
	void (*CreateCommaString)( void *pSelf );
	short (*CheckBGEraseStatus)( void *pSelf, GColor ucBeforeColor, GColor ucAfterColor );
	void (*SetBackGroundPattern)( void *pSelf, short nBackGroundPattern );
	short (*GetBackGroundPattern)( void *pSelf );
#ifndef	__GDELETE_PROP_FOCUS__
	void (*SetFocusEffect)( void *pSelf, unsigned char ucFocusEffect );
	unsigned char (*GetFocusEffect)( void *pSelf );
#endif/*__GDELETE_PROP_FOCUS__*/
	GTCHAR* ( *GetCheckLetter )( void *pSelf );  
	short ( *IsSameness )( void *pSelf, char usInputLetter );
	void ( *SetCursorPosition )( void *pSelf, unsigned short usPos );
	void ( *GetCursorPosition )( void *pSelf, unsigned short *usPos );

	/* GTextBoxExのメソッド */
	short (*SetInputMode)( void *pSelf, short nMode );
	short (*GetInputMode)( void *pSelf );
	short (*SetConvertMode)( void *pSelf, short nMode );
	short (*GetConvertMode)( void *pSelf );
	short (*SetCapslockMode)( void *pSelf, short nMode );
	short (*GetCapslockMode)( void *pSelf );
} GTextBoxEx_VMT;

GDefClass( GTextBoxEx, GTextBox )
	GColor	gcRomModeColor;		/* ローマ字カーソル色	*/
	GTCHAR	szFepBuff[4];		/* ローマ字変換用バッファ	*/
GDefEnd

GTextBoxEx *GWNewGTextBoxEx( void );
const	GTextBoxEx_VMT *GWGetGTextBoxExVMT( void );
short	GWInitGTextBoxEx( GTextBoxEx *pSelf );
long	GTextBoxEx_MessageProcedure( void *pSelf, unsigned short usMessage, long lLParam, long lUParam );
long	GTextBoxEx_CallBackMessageProcedure( void *pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );

short	GTextBoxEx_ImportProperty(void *pSelf, const GBaseWindowProperty *pImport);
void	GTextBoxEx_ExportProperty(void *pSelf, GBaseWindowProperty *pExport);
void	GTextBoxEx_Delete(void *pSelf);
void	GTextBoxEx_DrawControl(void *pSelf, GWDC *pDC);
long	GTextBoxEx_KeyPress(void *pSelf, unsigned short usKeyCode, unsigned long ulStatus);
void	GTextBoxEx_Char(void *pSelf, unsigned short usCharCode, unsigned long ulStatus);
short	GTextBoxEx_SetInputMode(void *pSelf, short nMode);
short	GTextBoxEx_GetInputMode(void *pSelf);
short	GTextBoxEx_SetConvertMode(void *pSelf, short nMode);
short	GTextBoxEx_GetConvertMode(void *pSelf);
short	GTextBoxEx_SetCapslockMode(void *pSelf, short nMode);
short	GTextBoxEx_GetCapslockMode(void *pSelf);
void	GTextBoxEx_SetVisibleStatus(void *pSelf, short fStatus);


/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GTextBoxEx_GetType							GTextBox_GetType
#define GTextBoxEx_GetID							GTextBox_GetID
#define GTextBoxEx_GetXPosition						GTextBox_GetXPosition
#define GTextBoxEx_GetYPosition						GTextBox_GetYPosition
#define GTextBoxEx_GetPosition						GTextBox_GetPosition
#define GTextBoxEx_GetWidth							GTextBox_GetWidth
#define GTextBoxEx_GetHeight						GTextBox_GetHeight
#define GTextBoxEx_GetSize							GTextBox_GetSize
#define GTextBoxEx_SetBounds						GTextBox_SetBounds
#define GTextBoxEx_GetBounds						GTextBox_GetBounds
#define GTextBoxEx_CalcClientRect					GTextBox_CalcClientRect
#define GTextBoxEx_GetClientRect					GTextBox_GetClientRect
#define GTextBoxEx_ClientToScreen					GTextBox_ClientToScreen
#define GTextBoxEx_GetStyle							GTextBox_GetStyle
//#define GTextBoxEx_SetVisibleStatus					GTextBox_SetVisibleStatus
#define GTextBoxEx_GetVisibleStatus					GTextBox_GetVisibleStatus
#define GTextBoxEx_SetEnableStatus					GTextBox_SetEnableStatus
#define GTextBoxEx_GetEnableStatus					GTextBox_GetEnableStatus
#define GTextBoxEx_SetConsumableStatus				GTextBox_SetConsumableStatus
#define GTextBoxEx_GetConsumableStatus				GTextBox_GetConsumableStatus
#define GTextBoxEx_SetCaptionStatus					GTextBox_SetCaptionStatus
#define GTextBoxEx_GetCaptionStatus					GTextBox_GetCaptionStatus
#define GTextBoxEx_SetFocusStatus					GTextBox_SetFocusStatus
#define GTextBoxEx_GetFocusStatus					GTextBox_GetFocusStatus
#define GTextBoxEx_SetStyleStatus					GTextBox_SetStyleStatus
#define GTextBoxEx_GetStyleStatus					GTextBox_GetStyleStatus
#define GTextBoxEx_SetParent						GTextBox_SetParent
#define GTextBoxEx_GetParent						GTextBox_GetParent
#define GTextBoxEx_SetFocusInformation				GTextBox_SetFocusInformation
#define GTextBoxEx_GetFocusInformation				GTextBox_GetFocusInformation
#define GTextBoxEx_Create							GTextBox_Create
/* #define GTextBoxEx_Delete							GTextBox_Delete */
#define GTextBoxEx_Paint							GTextBox_Paint
#define GTextBoxEx_OnDraw							GTextBox_OnDraw
#define GTextBoxEx_OnNcDraw							GTextBox_OnNcDraw
#define GTextBoxEx_AddRefreshRect					GTextBox_AddRefreshRect
#define GTextBoxEx_MouseMove						GTextBox_MouseMove
#define GTextBoxEx_OnMouseMove						GTextBox_OnMouseMove
#define GTextBoxEx_OnNcMouseMove					GTextBox_OnNcMouseMove
#define GTextBoxEx_LButtonPress						GTextBox_LButtonPress
#define GTextBoxEx_OnLButtonPress					GTextBox_OnLButtonPress
#define GTextBoxEx_OnNcLButtonPress					GTextBox_OnNcLButtonPress
#define GTextBoxEx_LButtonRelease					GTextBox_LButtonRelease
#define GTextBoxEx_OnLButtonRelease					GTextBox_OnLButtonRelease
#define GTextBoxEx_OnNcLButtonRelease				GTextBox_OnNcLButtonRelease
#define GTextBoxEx_RButtonPress						GTextBox_RButtonPress
#define GTextBoxEx_OnRButtonPress					GTextBox_OnRButtonPress
#define GTextBoxEx_OnNcRButtonPress					GTextBox_OnNcRButtonPress
#define GTextBoxEx_RButtonRelease					GTextBox_RButtonRelease
#define GTextBoxEx_OnRButtonRelease					GTextBox_OnRButtonRelease
#define GTextBoxEx_OnNcRButtonRelease				GTextBox_OnNcRButtonRelease
/* #define GTextBoxEx_KeyPress						GTextBox_KeyPress */
#define GTextBoxEx_KeyRelease						GTextBox_KeyRelease
#define GTextBoxEx_SetFocus							GTextBox_SetFocus
#define GTextBoxEx_KillFocus						GTextBox_KillFocus
#define GTextBoxEx_Timer							GTextBox_Timer
#define GTextBoxEx_User								GTextBox_User
/* #define GTextBoxEx_Char							GTextBox_Char */
#define GTextBoxEx_Close							GTextBox_Close
#define GTextBoxEx_DeleteChild						GTextBox_DeleteChild
#define GTextBoxEx_SetMemorySpace					GTextBox_SetMemorySpace
#define GTextBoxEx_GetMemorySpace					GTextBox_GetMemorySpace
#define GTextBoxEx_ClientToScreen					GTextBox_ClientToScreen
#define GTextBoxEx_CallBackMessage					GTextBox_CallBackMessage
#define GTextBoxEx_SetDrawForceStatus				GTextBox_SetDrawForceStatus
#define GTextBoxEx_GetDrawForceStatus				GTextBox_GetDrawForceStatus
#define GTextBoxEx_SetRedrawStatus					GTextBox_SetRedrawStatus
#define GTextBoxEx_GetRedrawStatus					GTextBox_GetRedrawStatus
#define GTextBoxEx_ClearDrawStatus					GTextBox_ClearDrawStatus
#define GTextBoxEx_AddDirtyRect						GTextBox_AddDirtyRect
#define GTextBoxEx_SetPrevTimerObject				GTextBox_SetPrevTimerObject
#define GTextBoxEx_GetPrevTimerObject				GTextBox_GetPrevTimerObject
#define GTextBoxEx_SetNextTimerObject				GTextBox_SetNextTimerObject
#define GTextBoxEx_GetNextTimerObject				GTextBox_GetNextTimerObject
#define GTextBoxEx_SetPrevBlinkControl				GTextBox_SetPrevBlinkControl
#define GTextBoxEx_GetPrevBlinkControl				GTextBox_GetPrevBlinkControl
#define GTextBoxEx_SetNextBlinkControl				GTextBox_SetNextBlinkControl
#define GTextBoxEx_GetNextBlinkControl				GTextBox_GetNextBlinkControl
#define GTextBoxEx_SetBlinkStatus					GTextBox_SetBlinkStatus
#define GTextBoxEx_GetBlinkStatus					GTextBox_GetBlinkStatus
#define GTextBoxEx_SetBlinkEnableStatus				GTextBox_SetBlinkEnableStatus
#define GTextBoxEx_GetBlinkEnableStatus				GTextBox_GetBlinkEnableStatus
#define GTextBoxEx_StartCaptionBlink				GTextBox_StartCaptionBlink
#define GTextBoxEx_StopCaptionBlink					GTextBox_StopCaptionBlink
#define GTextBoxEx_SetBlinkType						GTextBox_SetBlinkType
#define GTextBoxEx_GetBlinkType						GTextBox_GetBlinkType
#define GTextBoxEx_SetPrevScrollControl				GTextBox_SetPrevScrollControl
#define GTextBoxEx_GetPrevScrollControl				GTextBox_GetPrevScrollControl
#define GTextBoxEx_SetNextScrollControl				GTextBox_SetNextScrollControl
#define GTextBoxEx_GetNextScrollControl				GTextBox_GetNextScrollControl
#define GTextBoxEx_StartCaptionScroll				GTextBox_StartCaptionScroll
#define GTextBoxEx_StopCaptionScroll				GTextBox_StopCaptionScroll
#define GTextBoxEx_PauseCaptionScroll				GTextBox_PauseCaptionScroll
#define GTextBoxEx_RestartCaptionScroll				GTextBox_RestartCaptionScroll
#define GTextBoxEx_SetCaptionScrollStatus			GTextBox_SetCaptionScrollStatus
#define GTextBoxEx_GetCaptionScrollStatus			GTextBox_GetCaptionScrollStatus
#define GTextBoxEx_IsCaptionOutOfBounds				GTextBox_IsCaptionOutOfBounds
#define GTextBoxEx_SetCaptionScrollDelayTime		GTextBox_SetCaptionScrollDelayTime
#define GTextBoxEx_GetCaptionScrollDelayTime		GTextBox_GetCaptionScrollDelayTime
#define GTextBoxEx_SetCaptionScrollRefreshTime		GTextBox_SetCaptionScrollRefreshTime
#define GTextBoxEx_GetCaptionScrollRefreshTime		GTextBox_GetCaptionScrollRefreshTime
#define GTextBoxEx_SetCaptionScrollMovementValue	GTextBox_SetCaptionScrollMovementValue
#define GTextBoxEx_GetCaptionScrollMovementValue	GTextBox_GetCaptionScrollMovementValue
#define GTextBoxEx_SetCaptionScrollStartPosition	GTextBox_SetCaptionScrollStartPosition
#define GTextBoxEx_GetCaptionScrollStartPosition	GTextBox_GetCaptionScrollStartPosition
#define GTextBoxEx_SetCaptionScrollPosition			GTextBox_SetCaptionScrollPosition
#define GTextBoxEx_GetCaptionScrollPosition			GTextBox_GetCaptionScrollPosition
#define GTextBoxEx_IsCaptionScrollFinish			GTextBox_IsCaptionScrollFinish
#define GTextBoxEx_UpdateScroll						GTextBox_UpdateScroll
/* #define GTextBoxEx_DrawControl					GTextBox_DrawControl */
#define GTextBoxEx_SetCaptionScrollEnable			GTextBox_SetCaptionScrollEnable
#define GTextBoxEx_GetCaptionScrollEnable			GTextBox_GetCaptionScrollEnable

#define GTextBoxEx_AddDirtyRectLayer				GTextBox_AddDirtyRectLayer			
#define GTextBoxEx_SetDrawForceStatusLayer			GTextBox_SetDrawForceStatusLayer
#define GTextBoxEx_GetDrawForceStatusLayer			GTextBox_GetDrawForceStatusLayer
#define GTextBoxEx_SetRedrawStatusLayer				GTextBox_SetRedrawStatusLayer
#define GTextBoxEx_GetRedrawStatusLayer				GTextBox_GetRedrawStatusLayer
#define GTextBoxEx_SetLayerID						GTextBox_SetLayerID
#define GTextBoxEx_GetLayerID						GTextBox_GetLayerID
#define GTextBoxEx_HoldImageData					GTextBox_HoldImageData
#define GTextBoxEx_GetImageData						GTextBox_GetImageData
#define GTextBoxEx_CleanImageData					GTextBox_CleanImageData
#define GTextBoxEx_Active							GTextBox_Active
#define GTextBoxEx_OnActive							GTextBox_OnActive
#define GTextBoxEx_SetActiveStatus					GTextBox_SetActiveStatus
#define GTextBoxEx_GetActiveStatus					GTextBox_GetActiveStatus

#define GTextBoxEx_OnCreate							GTextBox_OnCreate
#define GTextBoxEx_PreDelete						GTextBox_PreDelete
#define GTextBoxEx_PreKeyPress						GTextBox_PreKeyPress
#define GTextBoxEx_PreKeyRelease					GTextBox_PreKeyRelease
#define GTextBoxEx_OnUser							GTextBox_OnUser
#define GTextBoxEx_PrePress							GTextBox_PrePress
#define GTextBoxEx_PreRelease						GTextBox_PreRelease
#define GTextBoxEx_PrePaint							GTextBox_PrePaint
#define GTextBoxEx_OnTimer							GTextBox_OnTimer
#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GTextBoxEx_SetActiveCoordinate				GTextBox_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

/* GUIデータベース対応 >> */
#define	GTextBoxEx_OnUpdateDB						GTextBox_OnUpdateDB
/* GUIデータベース対応 << */

#define GTextBoxEx_IsMousePointInBounds			GTextBox_IsMousePointInBounds

#if		(_USE_OUTPUT_SELECT_ != 0)
#define	GTextBoxEx_SetOutputSelect					GTextBox_SetOutputSelect
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

/* GTextBoxメソッド */
#define GTextBoxEx_SetTextType							GTextBox_SetTextType
#define GTextBoxEx_GetTextType							GTextBox_GetTextType
#ifndef __GDELETE_PROP_BORDER__
#define GTextBoxEx_SetBorderID							GTextBox_SetBorderID
#define GTextBoxEx_GetBorderID							GTextBox_GetBorderID
#endif/* __GDELETE_PROP_BORDER__ */
#define GTextBoxEx_SetNormalColor						GTextBox_SetNormalColor
#define GTextBoxEx_GetNormalColor						GTextBox_GetNormalColor
#ifndef __GDELETE_PROP_FOCUS__
#define GTextBoxEx_SetFocusColor						GTextBox_SetFocusColor
#define GTextBoxEx_GetFocusColor						GTextBox_GetFocusColor
#endif/* __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_ENABLE__
#define GTextBoxEx_SetDisableColor						GTextBox_SetDisableColor
#define GTextBoxEx_GetDisableColor						GTextBox_GetDisableColor
#endif/* __GDELETE_PROP_ENABLE__ */
#define GTextBoxEx_SetFontID							GTextBox_SetFontID
#define GTextBoxEx_GetFontID							GTextBox_GetFontID
#define GTextBoxEx_SetCaption							GTextBox_SetCaption
#define GTextBoxEx_GetCaption							GTextBox_GetCaption
#define GTextBoxEx_SetRefuseInputNumberStatus			GTextBox_SetRefuseInputNumberStatus
#define GTextBoxEx_GetRefuseInputNumberStatus			GTextBox_GetRefuseInputNumberStatus
#define GTextBoxEx_SetRefuseInputSmallLetterStatus		GTextBox_SetRefuseInputSmallLetterStatus
#define GTextBoxEx_GetRefuseInputSmallLetterStatus		GTextBox_GetRefuseInputSmallLetterStatus
#define GTextBoxEx_SetRefuseInputCapitalLetterStatus	GTextBox_SetRefuseInputCapitalLetterStatus
#define GTextBoxEx_GetRefuseInputCapitalLetterStatus	GTextBox_GetRefuseInputCapitalLetterStatus
#define GTextBoxEx_SetRefuseInputSymbolLetterStatus 	GTextBox_SetRefuseInputSymbolLetterStatus
#define GTextBoxEx_GetRefuseInputSymbolLetterStatus 	GTextBox_GetRefuseInputSymbolLetterStatus
#define GTextBoxEx_SetRefuseInputFullLetterStatus		GTextBox_SetRefuseInputFullLetterStatus
#define GTextBoxEx_GetRefuseInputFullLetterStatus		GTextBox_GetRefuseInputFullLetterStatus
#define GTextBoxEx_SetCheckMaxStatus					GTextBox_SetCheckMaxStatus
#define GTextBoxEx_GetCheckMaxStatus					GTextBox_GetCheckMaxStatus
#define GTextBoxEx_SetCheckMinStatus					GTextBox_SetCheckMinStatus
#define GTextBoxEx_GetCheckMinStatus					GTextBox_GetCheckMinStatus
#define GTextBoxEx_SetPasswordStatus					GTextBox_SetPasswordStatus
#define GTextBoxEx_GetPasswordStatus					GTextBox_GetPasswordStatus
#define GTextBoxEx_SetCommaStatus						GTextBox_SetCommaStatus
#define GTextBoxEx_GetCommaStatus						GTextBox_GetCommaStatus
#ifndef __GDELETE_PROP_RANGE__
#define GTextBoxEx_SetMaxValue							GTextBox_SetMaxValue
#define GTextBoxEx_GetMaxValue							GTextBox_GetMaxValue
#define GTextBoxEx_SetMinValue							GTextBox_SetMinValue
#define GTextBoxEx_GetMinValue							GTextBox_GetMinValue
#endif/* __GDELETE_PROP_RANGE__ */
#define GTextBoxEx_SetStringBuffer						GTextBox_SetStringBuffer
#define GTextBoxEx_GetStringBuffer						GTextBox_GetStringBuffer
#define GTextBoxEx_SetString							GTextBox_SetString
#define GTextBoxEx_GetString							GTextBox_GetString
#define GTextBoxEx_SetValue 							GTextBox_SetValue
#define GTextBoxEx_GetValue 							GTextBox_GetValue
#define GTextBoxEx_CheckBorder							GTextBox_CheckBorder
#define GTextBoxEx_CheckStyle							GTextBox_CheckStyle
#define GTextBoxEx_ConfirmCharacter 					GTextBox_ConfirmCharacter
#define GTextBoxEx_FindCharacter						GTextBox_FindCharacter
#define GTextBoxEx_SetFormatID							GTextBox_SetFormatID
#define GTextBoxEx_GetFormatID							GTextBox_GetFormatID
#define GTextBoxEx_CreateCommaString					GTextBox_CreateCommaString
#define GTextBoxEx_CheckBGEraseStatus					GTextBox_CheckBGEraseStatus
#define GTextBoxEx_SetBackGroundPattern 				GTextBox_SetBackGroundPattern
#define GTextBoxEx_GetBackGroundPattern 				GTextBox_GetBackGroundPattern
#ifndef __GDELETE_PROP_FOCUS__
#define GTextBoxEx_SetFocusEffect						GTextBox_SetFocusEffect
#define GTextBoxEx_GetFocusEffect						GTextBox_GetFocusEffect
#endif/* __GDELETE_PROP_FOCUS__ */
#define GTextBoxEx_GetCheckLetter                       GTextBox_GetCheckLetter 
#define GTextBoxEx_IsSameness                           GTextBox_IsSameness 
#define GTextBoxEx_SetCursorPosition					GTextBox_SetCursorPosition 
#define GTextBoxEx_GetCursorPosition					GTextBox_GetCursorPosition 

#ifdef __cplusplus
};
#endif

#endif /* _GTextBoxEx_H_ */
