#ifndef _GTextBox_H_
#define _GTextBox_H_
#include <genifa.h>
#include <gwin.h>
#include <gcontrol.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GTextBox GTextBox;

typedef struct GTextBox_VMT{
	/* GControl	>> */
	/* GBaseWindow	>> */
	long (*MessageProcedure)( void*  pSelf, unsigned short usMessage, long lLParam, long lUParam );
	long (*CallBackMessageProcedure)( void*  pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
	/* GBaseWindowのメソッド */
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
	void (*AddRefreshRect)( void* pSelf, GRect *pRefresh, short nErase );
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
	GTCHAR *( *GetCheckLetter )( void *pSelf );
	short ( *IsSameness )( void *pSelf, char usInputLetter );
	void ( *SetCursorPosition )( void *pSelf, unsigned short usPos );
	void ( *GetCursorPosition )( void *pSelf, unsigned short *usPos );
}GTextBox_VMT;

GDefClass( GTextBox, GControl )
	unsigned short usFormatID;				/* 表示フォーマット			*/
	GCaption gcCaption;						/* キャプション状態			*/
	unsigned short usFontID;				/* フォント					*/
	unsigned short usInputStringID;			/* 入力可能文字列ID			*/
	GColor gcNormalColor;					/* 塗潰し色					*/
#ifndef __GDELETE_PROP_FOCUS__
	GColor gcFocusColor;					/* 塗潰し色					*/
#endif/*__GDELETE_PROP_FOCUS__*/
#ifndef __GDELETE_PROP_ENABLE__
	GColor gcDisableColor;					/* 塗潰し色					*/
#endif/*__GDELETE_PROP_ENABLE__*/
	unsigned long ulLimitLength;			/* 最大文字数				*/
#ifndef __GDELETE_PROP_RANGE__
	GValue gvMaxValue;						/* 最大値					*/
	GValue gvMinValue;						/* 最小値					*/
#endif/*__GDELETE_PROP_RANGE__*/
	GTCHAR *pString;
	GTCHAR *pSubString;
	unsigned long ulCaretPos;
	unsigned char fUserBuffer;					
	unsigned char ucTextType;				/* 種類						*/
	short nBackGroundPattern;
#ifndef	__GDELETE_PROP_BORDER__
	unsigned short usBorderID;				/* 立体枠					*/
#endif/*__GDELETE_PROP_BORDER__*/
#ifndef __GDELETE_PROP_FOCUS__
	unsigned char ucFocusEffect;
#endif/*__GDELETE_PROP_FOCUS__*/
GDefEnd

GTextBox *GWNewGTextBox( void );
const GTextBox_VMT *GWGetGTextBoxVMT( void );
short GWInitGTextBox( GTextBox* pSelf );
long GTextBox_MessageProcedure( void*  pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GTextBox_CallBackMessageProcedure( void*  pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
short GTextBox_ImportProperty( void* pSelf, const GBaseWindowProperty *pImport );
void GTextBox_ExportProperty( void* pSelf, GBaseWindowProperty *pExport );
long GTextBox_OnLButtonPress(  void* pSelf, unsigned long ulStatus, GPoint gptPoint );
void GTextBox_OnLButtonRelease(  void* pSelf, unsigned long ulStatus, GPoint gptPoint );
void GTextBox_Char( void * pSelf, unsigned short usCharCode, unsigned long ulStatus );
long GTextBox_KeyPress( void * pSelf, unsigned short usKeyCode, unsigned long ulStatus );
void GTextBox_Delete( void *pSelf );

void GTextBox_SetTextType( void* pSelf, unsigned char ucType );
unsigned char GTextBox_GetTextType( void* pSelf );
void GTextBox_SetBorderID( void* pSelf, unsigned short usID );
unsigned short GTextBox_GetBorderID( void* pSelf );
void GTextBox_SetNormalColor( void* pSelf, GColor gcColor );
GColor GTextBox_GetNormalColor( void* pSelf );
void GTextBox_SetFocusColor( void* pSelf, GColor gcColor );
GColor GTextBox_GetFocusColor( void* pSelf );
void GTextBox_SetDisableColor( void* pSelf, GColor gcColor );
GColor GTextBox_GetDisableColor( void* pSelf );
void GTextBox_SetFontID(  void* pSelf,unsigned short usID );
unsigned short GTextBox_GetFontID( void* pSelf );
void GTextBox_SetCaption(  void* pSelf,GCaption *pCaption  );
GCaption *GTextBox_GetCaption( void* pSelf );
short GTextBox_SetString( void* pSelf, const GTCHAR *pString );
short GTextBox_GetString( void* pSelf, GTCHAR *pString, long lMaxCount );
short GTextBox_CheckBorder( void* pSelf );
GColor GTextBox_CheckStyle( void* pSelf );
void GTextBox_SetRefuseInputNumberStatus( void* pSelf, short fStatus );
short GTextBox_GetRefuseInputNumberStatus(  void* pSelf );
void GTextBox_SetRefuseInputSmallLetterStatus( void* pSelf, short fStatus );
short GTextBox_GetRefuseInputSmallLetterStatus( void* pSelf );
void GTextBox_SetRefuseInputCapitalLetterStatus( void* pSelf, short fStatus );
short GTextBox_GetRefuseInputCapitalLetterStatus( void* pSelf );
void GTextBox_SetRefuseInputSymbolLetterStatus( void* pSelf, short fStatus );
short GTextBox_GetRefuseInputSymbolLetterStatus( void* pSelf );
void GTextBox_SetRefuseInputFullLetterStatus( void* pSelf, short fStatus );
short GTextBox_GetRefuseInputFullLetterStatus(  void* pSelf );
void GTextBox_SetCheckMaxStatus( void* pSelf, short fStatus );
short GTextBox_GetCheckMaxStatus( void* pSelf );
void GTextBox_SetCheckMinStatus( void* pSelf, short fStatus );
short GTextBox_GetCheckMinStatus( void* pSelf );
short GTextBox_SetStringBuffer( void* pSelf, unsigned long ulBufferSize, GTCHAR *pStringBuffer );
GTCHAR* GTextBox_GetStringBuffer( void* pSelf, unsigned long *ulBufferSize  );
/* short GTextBox_SetString( void* pSelf, const GTCHAR *pString ); */
/* short GTextBox_GetString( void* pSelf, GTCHAR *pString, long lMaxCount ); */
short GTextBox_SetValue( void* pSelf, GValue gvValue );
short  GTextBox_GetValue( void* pSelf, GValue *gvValue );
short GTextBox_ConfirmCharacter( void* pSelf, unsigned short usCharCode );
short GTextBox_FindCharacter( void* pSelf, GTCHAR c, GTCHAR* search );
void GTextBox_SetMaxValue( void* pSelf, GValue gvValue );
GValue GTextBox_GetMaxValue( void* pSelf );
void GTextBox_SetMinValue( void* pSelf, GValue gvValue );
GValue GTextBox_GetMinValue( void* pSelf );
void GTextBox_SetPasswordStatus( void* pSelf, short fStatus );
short GTextBox_GetPasswordStatus( void* pSelf );
void GTextBox_SetCommaStatus( void* pSelf, short fStatus );
short GTextBox_GetCommaStatus( void* pSelf );
void GTextBox_SetFormatID( void *pSelf, unsigned short usID );
unsigned short GTextBox_GetFormatID( void *pSelf );
void GTextBox_CreateCommaString( void *pSelf );
void GTextBox_SetFocusStatus( void *pSelf, short fStatus );
short GTextBox_CheckBGEraseStatus( void *pSelf, GColor ucBeforeColor, GColor ucAfterColor );

void GTextBox_SetBackGroundPattern( void *pSelf, short nBackGroundPattern );
short GTextBox_GetBackGroundPattern( void *pSelf );
void GTextBox_SetFocusEffect( void *pSelf, unsigned char ucFocusEffect );
unsigned char GTextBox_GetFocusEffect( void *pSelf );
short GTextBox_IsCaptionOutOfBounds( void *pSelf );
short GTextBox_IsCaptionScrollFinish( void *pSelf );
void GTextBox_DrawControl(  void * pSelf, GWDC *pDC );
GTCHAR *GTextBox_GetCheckLetter( void *pSelf );
short GTextBox_IsSameness( void *pSelf, char usInputLetter );
void GTextBox_SetCursorPosition( void *pSelf, unsigned short usPos );
void GTextBox_GetCursorPosition ( void *pSelf,unsigned short *ucPos );


/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GTextBox_GetType						GControl_GetType
#define GTextBox_GetID							GControl_GetID
#define GTextBox_GetXPosition					GControl_GetXPosition
#define GTextBox_GetYPosition					GControl_GetYPosition
#define GTextBox_GetPosition					GControl_GetPosition
#define GTextBox_GetWidth						GControl_GetWidth
#define GTextBox_GetHeight						GControl_GetHeight
#define GTextBox_GetSize						GControl_GetSize
#define GTextBox_SetBounds						GControl_SetBounds
#define GTextBox_GetBounds						GControl_GetBounds
#define GTextBox_CalcClientRect					GControl_CalcClientRect
#define GTextBox_GetClientRect					GControl_GetClientRect
#define GTextBox_ClientToScreen					GControl_ClientToScreen
#define GTextBox_GetStyle						GControl_GetStyle
#define GTextBox_SetVisibleStatus				GControl_SetVisibleStatus
#define GTextBox_GetVisibleStatus				GControl_GetVisibleStatus
#define GTextBox_SetEnableStatus				GControl_SetEnableStatus
#define GTextBox_GetEnableStatus				GControl_GetEnableStatus
#define GTextBox_SetConsumableStatus			GControl_SetConsumableStatus
#define GTextBox_GetConsumableStatus			GControl_GetConsumableStatus
#define GTextBox_SetCaptionStatus				GControl_SetCaptionStatus
#define GTextBox_GetCaptionStatus				GControl_GetCaptionStatus
#define GTextBox_GetFocusStatus					GControl_GetFocusStatus
#define GTextBox_SetStyleStatus					GControl_SetStyleStatus
#define GTextBox_GetStyleStatus					GControl_GetStyleStatus
#define GTextBox_SetParent						GControl_SetParent
#define GTextBox_GetParent						GControl_GetParent
#define GTextBox_SetFocusInformation			GControl_SetFocusInformation
#define GTextBox_GetFocusInformation			GControl_GetFocusInformation
#define GTextBox_Create							GControl_Create
#define GTextBox_Paint							GControl_Paint
#define GTextBox_OnDraw							GControl_OnDraw
#define GTextBox_OnNcDraw						GControl_OnNcDraw
#define GTextBox_AddRefreshRect					GControl_AddRefreshRect
#define GTextBox_MouseMove						GControl_MouseMove
#define GTextBox_OnMouseMove					GControl_OnMouseMove
#define GTextBox_OnNcMouseMove					GControl_OnNcMouseMove
#define GTextBox_LButtonPress					GControl_LButtonPress
#define GTextBox_OnLButtonPress					GControl_OnLButtonPress
#define GTextBox_OnNcLButtonPress				GControl_OnNcLButtonPress
#define GTextBox_LButtonRelease					GControl_LButtonRelease
#define GTextBox_OnLButtonRelease				GControl_OnLButtonRelease
#define GTextBox_OnNcLButtonRelease				GControl_OnNcLButtonRelease
#define GTextBox_RButtonPress				GControl_RButtonPress
#define GTextBox_OnRButtonPress				GControl_OnRButtonPress
#define GTextBox_OnNcRButtonPress			GControl_OnNcRButtonPress
#define GTextBox_RButtonRelease				GControl_RButtonRelease
#define GTextBox_OnRButtonRelease			GControl_OnRButtonRelease
#define GTextBox_OnNcRButtonRelease			GControl_OnNcRButtonRelease
#define GTextBox_KeyRelease						GControl_KeyRelease
#define GTextBox_SetFocus						GControl_SetFocus
#define GTextBox_KillFocus						GControl_KillFocus
#define GTextBox_Timer							GControl_Timer
#define GTextBox_User							GControl_User
#define GTextBox_Close							GControl_Close
#define GTextBox_DeleteChild					GControl_DeleteChild
#define GTextBox_SetMemorySpace					GControl_SetMemorySpace
#define GTextBox_GetMemorySpace					GControl_GetMemorySpace
#define GTextBox_ClientToScreen					GControl_ClientToScreen
#define GTextBox_CallBackMessage				GControl_CallBackMessage
#define GTextBox_SetDrawForceStatus				GControl_SetDrawForceStatus
#define GTextBox_GetDrawForceStatus				GControl_GetDrawForceStatus
#define GTextBox_SetRedrawStatus				GControl_SetRedrawStatus
#define GTextBox_GetRedrawStatus				GControl_GetRedrawStatus
#define GTextBox_ClearDrawStatus				GControl_ClearDrawStatus
#define GTextBox_AddDirtyRect					GControl_AddDirtyRect
#define GTextBox_SetPrevTimerObject				GControl_SetPrevTimerObject
#define GTextBox_GetPrevTimerObject				GControl_GetPrevTimerObject
#define GTextBox_SetNextTimerObject				GControl_SetNextTimerObject
#define GTextBox_GetNextTimerObject				GControl_GetNextTimerObject
#define GTextBox_SetPrevBlinkControl			GControl_SetPrevBlinkControl
#define GTextBox_GetPrevBlinkControl			GControl_GetPrevBlinkControl
#define GTextBox_SetNextBlinkControl			GControl_SetNextBlinkControl
#define GTextBox_GetNextBlinkControl			GControl_GetNextBlinkControl
#define GTextBox_SetBlinkStatus					GControl_SetBlinkStatus
#define GTextBox_GetBlinkStatus					GControl_GetBlinkStatus
#define GTextBox_SetBlinkEnableStatus			GControl_SetBlinkEnableStatus
#define GTextBox_GetBlinkEnableStatus			GControl_GetBlinkEnableStatus
#define GTextBox_StartCaptionBlink				GControl_StartCaptionBlink
#define GTextBox_StopCaptionBlink				GControl_StopCaptionBlink
#define GTextBox_SetBlinkType					GControl_SetBlinkType
#define GTextBox_GetBlinkType					GControl_GetBlinkType
#define GTextBox_SetPrevScrollControl			GControl_SetPrevScrollControl
#define GTextBox_GetPrevScrollControl			GControl_GetPrevScrollControl
#define GTextBox_SetNextScrollControl			GControl_SetNextScrollControl
#define GTextBox_GetNextScrollControl			GControl_GetNextScrollControl
#define GTextBox_StartCaptionScroll				GControl_StartCaptionScroll
#define GTextBox_StopCaptionScroll				GControl_StopCaptionScroll
#define GTextBox_PauseCaptionScroll				GControl_PauseCaptionScroll
#define GTextBox_RestartCaptionScroll			GControl_RestartCaptionScroll
#define GTextBox_SetCaptionScrollStatus			GControl_SetCaptionScrollStatus
#define GTextBox_GetCaptionScrollStatus			GControl_GetCaptionScrollStatus
#define GTextBox_SetCaptionScrollDelayTime		GControl_SetCaptionScrollDelayTime
#define GTextBox_GetCaptionScrollDelayTime		GControl_GetCaptionScrollDelayTime
#define GTextBox_SetCaptionScrollRefreshTime	GControl_SetCaptionScrollRefreshTime
#define GTextBox_GetCaptionScrollRefreshTime	GControl_GetCaptionScrollRefreshTime
#define GTextBox_SetCaptionScrollMovementValue	GControl_SetCaptionScrollMovementValue
#define GTextBox_GetCaptionScrollMovementValue	GControl_GetCaptionScrollMovementValue
#define GTextBox_SetCaptionScrollStartPosition	GControl_SetCaptionScrollStartPosition
#define GTextBox_GetCaptionScrollStartPosition	GControl_GetCaptionScrollStartPosition
#define GTextBox_SetCaptionScrollPosition		GControl_SetCaptionScrollPosition
#define GTextBox_GetCaptionScrollPosition		GControl_GetCaptionScrollPosition
#define GTextBox_UpdateScroll					GControl_UpdateScroll
#define GTextBox_SetCaptionScrollEnable			GControl_SetCaptionScrollEnable
#define GTextBox_GetCaptionScrollEnable			GControl_GetCaptionScrollEnable

#define GTextBox_AddDirtyRectLayer				GControl_AddDirtyRectLayer			
#define GTextBox_SetDrawForceStatusLayer		GControl_SetDrawForceStatusLayer
#define GTextBox_GetDrawForceStatusLayer		GControl_GetDrawForceStatusLayer
#define GTextBox_SetRedrawStatusLayer			GControl_SetRedrawStatusLayer
#define GTextBox_GetRedrawStatusLayer			GControl_GetRedrawStatusLayer
#define GTextBox_SetLayerID						GControl_SetLayerID
#define GTextBox_GetLayerID						GControl_GetLayerID
#define GTextBox_HoldImageData					GControl_HoldImageData
#define GTextBox_GetImageData					GControl_GetImageData
#define GTextBox_CleanImageData					GControl_CleanImageData
#define GTextBox_Active							GControl_Active
#define GTextBox_OnActive						GControl_OnActive
#define GTextBox_SetActiveStatus				GControl_SetActiveStatus
#define GTextBox_GetActiveStatus				GControl_GetActiveStatus

#define GTextBox_OnCreate						GControl_OnCreate
#define GTextBox_PreDelete						GControl_PreDelete
#define GTextBox_PreKeyPress					GControl_PreKeyPress
#define GTextBox_PreKeyRelease					GControl_PreKeyRelease
#define GTextBox_OnUser							GControl_OnUser
#define GTextBox_PrePress						GControl_PrePress
#define GTextBox_PreRelease						GControl_PreRelease
#define GTextBox_PrePaint						GControl_PrePaint
#define GTextBox_OnTimer						GControl_OnTimer

#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GTextBox_SetActiveCoordinate			GControl_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

/* GUIデータベース対応 >> */
#define	GTextBox_OnUpdateDB						GControl_OnUpdateDB
/* GUIデータベース対応 << */

#define GTextBox_IsMousePointInBounds			GControl_IsMousePointInBounds

#if		(_USE_OUTPUT_SELECT_ != 0)
#define	GTextBox_SetOutputSelect				GControl_SetOutputSelect
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

#ifdef __cplusplus
};
#endif

#endif /* _GTextBox_H_ */
