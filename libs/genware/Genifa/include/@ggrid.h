#ifndef _GGRID_H_
#define _GGRID_H_
#include <genifa.h>
#include <gwin.h>
#include <gcontrol.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GGrid GGrid;

typedef struct GGrid_VMT{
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
	void (*SetStyleStatus)( void *pSelf, unsigned long ulStyle, short fStatus );
	short (*GetStyleStatus)( void *pSelf, unsigned long ulStyle );
	void (*SetParent)( void *pSelf, GBaseWindow *pParent);
	GBaseWindow* (*GetParent)( void *pSelf );
	void (*SetFocusInformation)( void *pSelf, GFocusInformation *pFocusInfo );
	GFocusInformation *(*GetFocusInformation)( void *pSelf );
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
#ifdef _ENABLE_RBUTTON_	/*  */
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
	void (*Char)( void *pSelf, unsigned short usCharCode, unsigned long ulStatus );
	void (*Close)( void *pSelf );
	void (*DeleteChild)( void *pSelf, GBaseWindow *pChild );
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
	void (*SetDrawForceStatusLayer)( void *pSelf,  unsigned short usLayerID, short nStatus );
	short (*GetDrawForceStatusLayer)( void *pSelf,  unsigned short usLayerID );
	void (*SetRedrawStatusLayer)( void *pSelf,  unsigned short usLayerID, short nStatus );
	short (*GetRedrawStatusLayer)( void *pSelf,  unsigned short usLayerID );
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

	/* GControlのメソッド */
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

	/* GGridのメソッド */
#ifndef __GDELETE_PROP_BORDER__
	void (*SetBorderID)( void *pSelf, unsigned short usID );
	unsigned short (*GetBorderID)( void *pSelf );
#endif/* __GDELETE_PROP_BORDER__ */
	void (*SetFontID)( void *pSelf, unsigned short usID );
	unsigned short (*GetFontID)( void *pSelf );
#ifndef __GDELETE_PROP_FOCUS__
	void (*SetFocusEffect)( void *pSelf,unsigned char ucFocusEffect );
	unsigned char (*GetFocusEffect)( void *pSelf );
	void (*SetFocusBrush)( void *pSelf, GBrush* pFocusBrush );
	short (*GetFocusBrush)( void *pSelf, GBrush* pFocusBrush );
	void (*SetFocusTextColor)( void *pSelf, GColor gcTextColor );
	GColor (*GetFocusTextColor)( void *pSelf );
#endif/* __GDELETE_PROP_FOCUS__ */
	void (*SetBrush)( void *pSelf, GBrush* pBrush );
	short (*GetBrush)( void *pSelf, GBrush* pBrush );
	void (*SetCaption)( void *pSelf, GCaption* gcCaption );
	GCaption *(*GetCaption)( void *pSelf );
	void (*SetTextColor)( void *pSelf, GColor gcTextColor );
	GColor (*GetTextColor)( void *pSelf );
	void (*SetPenColor)( void *pSelf, GColor gcPenColor );
	GColor (*GetPenColor)( void *pSelf );
	void (*SetPenSize)( void *pSelf, unsigned short usPenSize );
	unsigned short (*GetPenSize)( void *pSelf );
	short (*SetPenDash)( void *pSelf, unsigned short usPenDash );
	unsigned short (*GetPenDash)( void *pSelf );
	short (*AddRow)( void *pSelf );
	short (*AddColumn)( void *pSelf );
	short (*InsertRow)( void *pSelf, unsigned short usRow );
	short (*InsertColumn)( void *pSelf, unsigned short usColumn );
	short (*RemoveRow)( void *pSelf, unsigned short usRow );
	short (*RemoveColumn)( void *pSelf, unsigned short usColumn );
	unsigned short (*GetRowNum)( void *pSelf );
	unsigned short (*GetColumnNum)( void *pSelf );
	short (*SetRowHeight)( void *pSelf, unsigned short usRow, short nRowHeight );
	short (*GetRowHeight)( void *pSelf, unsigned short usRow );
	short (*SetColumnWidth)( void *pSelf, unsigned short usColumn, short nColumnWidth );
	short (*GetColumnWidth)( void *pSelf, unsigned short usColumn );
	short (*SetCellString)( void *pSelf, unsigned short usRow, unsigned short usColumn,GTCHAR* pszString );
	GTCHAR* (*GetCellString)( void *pSelf, unsigned short usRow, unsigned short usColumn );
	short (*SetActiveCell)( void *pSelf, unsigned short usRow, unsigned short usColumn );
	void (*GetActiveCell)( void *pSelf, unsigned short* usRow, unsigned short* usColumn );
	void (*SetViewPosition)( void *pSelf, GPoint* pPosition );
	void (*GetViewPosition)( void *pSelf, GPoint* pPosition );
	short (*GetCellRect)( void *pSelf, GRect* pCellRect, unsigned short usRow, unsigned short usColumn );
	long  (*DrawCell)( void *pSelf, GWDC *pDC, unsigned short usRow, unsigned short usColumn );

	short (*AddRefreshRectCell)( void *pSelf, unsigned short usRow, unsigned short usColumn );
	short (*CopyRows)( void *pSelf, unsigned short usRowCopyFrom, unsigned short usRowCopyTo, unsigned short usRange );
	short (*CopyColumns)( void *pSelf, unsigned short usColumnCopyFrom, unsigned short usColumnCopyTo, unsigned short usRange );
	short (*IsValidCell)( void *pSelf, unsigned short usRow, unsigned short usColumn );
	short (*IsDrawCell)( void *pSelf, short nRow, short nColumn );
	void (*RemoveAllCell)( void *pSelf );
	short (*CheckBGEraseStatus)( void *pSelf );
	short (*CheckBGEraseStatusCell)( void *pSelf, unsigned short usRow, unsigned short usColumn );
	short (*PointToCellIndex)( void *pSelf, const GPoint gpPoint, unsigned short *usRow, unsigned short *usColumn );
	short (*CopyRow)( void *pSelf, unsigned short usRowCopyFrom, unsigned short usRowCopyTo );
	short (*CopyColumn)( void *pSelf, unsigned short usColumnCopyFrom, unsigned short usColumnCopyTo );
	short (*FreeEndRow)( void *pSelf, unsigned short usRange );
	short (*FreeEndColumn)( void *pSelf, unsigned short usRange );
}GGrid_VMT;

GDefClass( GGrid, GControl )
	GBrush m_gbBrush;			/* 通常時ブラシ */
	GCaption m_gcCaption;		/* キャプション情報 */
	GBrush m_gbFocus;			/* フォーカス時ブラシ */
	GColor m_gcFocusTextColor;	/* フォーカス時文字色 */
	GColor m_gcPenColor;		/* グリッド枠線の色(NO_DRAWで枠線無し) */
	unsigned short m_usPenSize;	/* グリッド枠線の幅 */
	unsigned short m_usPenDash;	/* グリッド枠線の線種 */
	unsigned short m_usFontID;	/* フォント */
#ifndef __GDELETE_PROP_BORDER__
	unsigned short m_usBorderID;/* 立体枠 */
#endif/* __GDELETE_PROP_BORDER__ */
	short m_nViewX;						/* 表示原点横位置 */
	short m_nViewY;						/* 表示原点縦位置 */
	unsigned char m_ucFocusEffect;/* フォーカス時エフェクト設定 */
	short*	m_nColumnWidth;   /* 列幅格納用テーブル */
	short*	m_nRowHeight;     /* 行高格納用テーブル */
	GTCHAR*	**m_pszCellString;  /* セル文字列格納用テーブル */
	GGridActiveCellInformation m_gaciAvtiveCellInfo;	/* アクティブセル構造体 */
	unsigned short	m_usColumn;          /* 列数格納用 */
	unsigned short	m_usRow;             /* 行数格納用 */
GDefEnd

GGrid *GWNewGGrid( void );
const GGrid_VMT *GWGetGGridVMT( void );
short GWInitGGrid( GGrid* pSelf );
long GGrid_MessageProcedure( void *  pSelf, unsigned short usMessage, long lLParam, long lUParam );
long GGrid_CallBackMessageProcedure( void *  pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
short GGrid_ImportProperty( void *pSelf, const GBaseWindowProperty *pImport );
void GGrid_ExportProperty( void *pSelf, GBaseWindowProperty *pExport );
void GGrid_DrawControl( void *pSelf, GWDC *pDC );
long GGrid_OnLButtonPress( void *pSelf, unsigned long ulStatus, GPoint gptPoint );
void GGrid_OnLButtonRelease( void *pSelf, unsigned long ulStatus, GPoint gptPoint );

#ifndef __GDELETE_PROP_BORDER__
void GGrid_SetBorderID( void *pSelf, unsigned short usID );
unsigned short GGrid_GetBorderID( void *pSelf );
#endif/* __GDELETE_PROP_BORDER__ */
void GGrid_SetFontID( void *pSelf, unsigned short usID );
unsigned short GGrid_GetFontID( void *pSelf );
void GGrid_SetFocusEffect( void *pSelf,unsigned char ucFocusEffect );
unsigned char GGrid_GetFocusEffect( void *pSelf );
void GGrid_SetFocusBrush( void *pSelf, GBrush* pFocusBrush );
short GGrid_GetFocusBrush( void *pSelf, GBrush* pFocusBrush );
void GGrid_SetFocusTextColor( void *pSelf, GColor gcTextColor );
GColor GGrid_GetFocusTextColor( void *pSelf );
void GGrid_SetBrush( void *pSelf, GBrush* pBrush );
short GGrid_GetBrush( void *pSelf, GBrush* pBrush );
void GGrid_SetCaption( void *pSelf, GCaption* gcCaption );
GCaption *GGrid_GetCaption( void *pSelf );
void GGrid_SetTextColor( void *pSelf, GColor gcTextColor );
GColor GGrid_GetTextColor( void *pSelf );
void GGrid_SetPenColor( void *pSelf, GColor gcPenColor );
GColor GGrid_GetPenColor( void *pSelf );
void GGrid_SetPenSize( void *pSelf, unsigned short usPenSize );
unsigned short GGrid_GetPenSize( void *pSelf );
short GGrid_SetPenDash( void *pSelf, unsigned short usPenDash );
unsigned short GGrid_GetPenDash( void *pSelf );
short GGrid_AddRow( void *pSelf );
short GGrid_AddColumn( void *pSelf );
short GGrid_InsertRow( void *pSelf, unsigned short usRow );
short GGrid_InsertColumn( void *pSelf, unsigned short usColumn );
short GGrid_RemoveRow( void *pSelf, unsigned short usRow );
short GGrid_RemoveColumn( void *pSelf, unsigned short usColumn );
unsigned short GGrid_GetRowNum( void *pSelf );
unsigned short GGrid_GetColumnNum( void *pSelf );
short GGrid_SetRowHeight( void *pSelf, unsigned short usRow, short nRowHeight );
short GGrid_GetRowHeight( void *pSelf, unsigned short usRow );
short GGrid_SetColumnWidth( void *pSelf, unsigned short usColumn, short nColumnWidth );
short GGrid_GetColumnWidth( void *pSelf, unsigned short usColumn );
short GGrid_SetCellString( void *pSelf, unsigned short usRow, unsigned short usColumn, GTCHAR* pszString );
GTCHAR* GGrid_GetCellString( void *pSelf, unsigned short usRow, unsigned short usColumn );
short GGrid_SetActiveCell( void *pSelf, unsigned short usRow, unsigned short usColumn );
void GGrid_GetActiveCell( void *pSelf, unsigned short* usRow, unsigned short* usColumn );
void GGrid_SetViewPosition( void *pSelf, GPoint* pPosition );
void GGrid_GetViewPosition( void *pSelf, GPoint* pPosition );
short GGrid_GetCellRect( void *pSelf, GRect* pCellRect, unsigned short usRow, unsigned short usColumn );
long GGrid_DrawCell( void *pSelf, GWDC *pDC, unsigned short usRow, unsigned short usColumn );

void GGrid_Delete( void *pSelf );
long GGrid_KeyPress( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
void GGrid_KeyRelease( void *pSelf, unsigned short usKeyCode, unsigned long ulStatus );
void GGrid_SetFocus( void *pSelf );
void GGrid_KillFocus( void *pSelf );
short GGrid_AddRefreshRectCell( void *pSelf, unsigned short usRow, unsigned short usColumn );
short GGrid_CopyRows( void *pSelf, unsigned short usRowCopyFrom, unsigned short usRowCopyTo, unsigned short usRange );
short GGrid_CopyColumns( void *pSelf, unsigned short usColumnCopyFrom, unsigned short usColumnCopyTo, unsigned short usRange );
short GGrid_IsValidCell( void *pSelf, unsigned short usRow, unsigned short usColumn );
short GGrid_IsDrawCell( void *pSelf, short nRow, short nColumn );
void GGrid_RemoveAllCell( void *pSelf );
short GGrid_CheckBGEraseStatus( void *pSelf );
short GGrid_CheckBGEraseStatusCell( void *pSelf, unsigned short usRow, unsigned short usColumn );
short GGrid_PointToCellIndex( void *pSelf, const GPoint gpPoint, unsigned short *usRow, unsigned short *usColumn );
short GGrid_CopyRow( void *pSelf, unsigned short usRowCopyFrom, unsigned short usRowCopyTo );
short GGrid_CopyColumn( void *pSelf, unsigned short usColumnCopyFrom, unsigned short usColumnCopyTo );
short GGrid_FreeEndRow( void *pSelf, unsigned short usRange );
short GGrid_FreeEndColumn( void *pSelf, unsigned short usRange );
/*  グリッドコントロール機能追加対応 2004.12.17 by Sugaya >> */
void GGrid_SetFocusStatus( void* pSelf, short fStatus );
/*  グリッドコントロール機能追加対応 2004.12.17 by Sugaya << */

#define GGrid_GetRowFromParam(GGrid_OnDrawCellParam) (unsigned short)( 0x0000ffff & (unsigned long)GGrid_OnDrawCellParam )
#define GGrid_GetColumnFromParam(GGrid_OnDrawCellParam) (unsigned short)( 0x0000ffff & ( (unsigned long)GGrid_OnDrawCellParam >> 16 ) )
#define GGrid_MakeParamFromIndex(GGrid_OnDrawCellRow,GGrid_OnDrawCellColumn) (unsigned long)( (0x0000ffff & (unsigned long)GGrid_OnDrawCellRow) | (0xffff0000 & ((unsigned long)GGrid_OnDrawCellColumn << 16)) )

/* 専用の処理を作らない関数は関数名の定義をしておくこと */
#define GGrid_GetType						GControl_GetType
#define GGrid_GetID							GControl_GetID
#define GGrid_GetXPosition					GControl_GetXPosition
#define GGrid_GetYPosition					GControl_GetYPosition
#define GGrid_GetPosition					GControl_GetPosition
#define GGrid_GetWidth						GControl_GetWidth
#define GGrid_GetHeight						GControl_GetHeight
#define GGrid_GetSize						GControl_GetSize
#define GGrid_SetBounds						GControl_SetBounds
#define GGrid_GetBounds						GControl_GetBounds
#define GGrid_CalcClientRect				GControl_CalcClientRect
#define GGrid_GetClientRect					GControl_GetClientRect
#define GGrid_ClientToScreen				GControl_ClientToScreen
#define GGrid_GetStyle						GControl_GetStyle
#define GGrid_SetVisibleStatus				GControl_SetVisibleStatus
#define GGrid_GetVisibleStatus				GControl_GetVisibleStatus
#define GGrid_SetEnableStatus				GControl_SetEnableStatus
#define GGrid_GetEnableStatus				GControl_GetEnableStatus
#define GGrid_SetConsumableStatus			GControl_SetConsumableStatus
#define GGrid_GetConsumableStatus			GControl_GetConsumableStatus
#define GGrid_SetCaptionStatus				GControl_SetCaptionStatus
#define GGrid_GetCaptionStatus				GControl_GetCaptionStatus
#define GGrid_GetFocusStatus				GControl_GetFocusStatus
#define GGrid_SetStyleStatus				GControl_SetStyleStatus
#define GGrid_GetStyleStatus				GControl_GetStyleStatus
#define GGrid_SetParent						GControl_SetParent
#define GGrid_GetParent						GControl_GetParent
#define GGrid_SetFocusInformation			GControl_SetFocusInformation
#define GGrid_GetFocusInformation			GControl_GetFocusInformation
#define GGrid_Create						GControl_Create
#define GGrid_ExportProperty				GControl_ExportProperty
#define GGrid_Paint							GControl_Paint
#define GGrid_OnDraw						GControl_OnDraw
#define GGrid_OnNcDraw						GControl_OnNcDraw
#define GGrid_AddRefreshRect				GControl_AddRefreshRect
#define GGrid_MouseMove						GControl_MouseMove
#define GGrid_OnMouseMove					GControl_OnMouseMove
#define GGrid_OnNcMouseMove					GControl_OnNcMouseMove
#define GGrid_LButtonPress					GControl_LButtonPress
#define GGrid_OnNcLButtonPress				GControl_OnNcLButtonPress
#define GGrid_LButtonRelease				GControl_LButtonRelease
#define GGrid_OnNcLButtonRelease			GControl_OnNcLButtonRelease
#define GGrid_RButtonPress			GControl_RButtonPress
#define GGrid_OnRButtonPress		GControl_OnRButtonPress
#define GGrid_OnNcRButtonPress		GControl_OnNcRButtonPress
#define GGrid_RButtonRelease		GControl_RButtonRelease
#define GGrid_OnRButtonRelease		GControl_OnRButtonRelease
#define GGrid_OnNcRButtonRelease	GControl_OnNcRButtonRelease
#define GGrid_Timer							GControl_Timer
#define GGrid_User							GControl_User
#define GGrid_Char							GControl_Char
#define GGrid_Close							GControl_Close
#define GGrid_DeleteChild					GControl_DeleteChild
#define GGrid_SetMemorySpace				GControl_SetMemorySpace
#define GGrid_GetMemorySpace				GControl_GetMemorySpace
#define GGrid_SetDrawForceStatus			GControl_SetDrawForceStatus
#define GGrid_GetDrawForceStatus			GControl_GetDrawForceStatus
#define GGrid_SetRedrawStatus				GControl_SetRedrawStatus
#define GGrid_GetRedrawStatus				GControl_GetRedrawStatus
#define GGrid_ClearDrawStatus				GControl_ClearDrawStatus
#define GGrid_AddDirtyRect					GControl_AddDirtyRect
#define GGrid_SetPrevTimerObject			GControl_SetPrevTimerObject
#define GGrid_GetPrevTimerObject			GControl_GetPrevTimerObject
#define GGrid_SetNextTimerObject			GControl_SetNextTimerObject
#define GGrid_GetNextTimerObject			GControl_GetNextTimerObject
#define GGrid_AddDirtyRectLayer				GControl_AddDirtyRectLayer
#define GGrid_SetDrawForceStatusLayer		GControl_SetDrawForceStatusLayer
#define GGrid_GetDrawForceStatusLayer		GControl_GetDrawForceStatusLayer
#define GGrid_SetRedrawStatusLayer			GControl_SetRedrawStatusLayer
#define GGrid_GetRedrawStatusLayer			GControl_GetRedrawStatusLayer
#define GGrid_SetLayerID					GControl_SetLayerID
#define GGrid_GetLayerID					GControl_GetLayerID
#define GGrid_HoldImageData					GControl_HoldImageData
#define GGrid_GetImageData					GControl_GetImageData
#define GGrid_CleanImageData				GControl_CleanImageData
#define GGrid_Active						GControl_Active
#define GGrid_OnActive						GControl_OnActive
#define GGrid_SetActiveStatus				GControl_SetActiveStatus
#define GGrid_GetActiveStatus				GControl_GetActiveStatus

#define GGrid_CallBackMessage				GControl_CallBackMessage
#define GGrid_SetPrevBlinkControl			GControl_SetPrevBlinkControl
#define GGrid_GetPrevBlinkControl			GControl_GetPrevBlinkControl
#define GGrid_SetNextBlinkControl			GControl_SetNextBlinkControl
#define GGrid_GetNextBlinkControl			GControl_GetNextBlinkControl
#define GGrid_SetBlinkStatus				GControl_SetBlinkStatus
#define GGrid_GetBlinkStatus				GControl_GetBlinkStatus
#define GGrid_SetBlinkEnableStatus			GControl_SetBlinkEnableStatus
#define GGrid_GetBlinkEnableStatus			GControl_GetBlinkEnableStatus
#define GGrid_StartCaptionBlink				GControl_StartCaptionBlink
#define GGrid_StopCaptionBlink				GControl_StopCaptionBlink
#define GGrid_SetBlinkType					GControl_SetBlinkType
#define GGrid_GetBlinkType					GControl_GetBlinkType
#define GGrid_SetPrevScrollControl			GControl_SetPrevScrollControl
#define GGrid_GetPrevScrollControl			GControl_GetPrevScrollControl
#define GGrid_SetNextScrollControl			GControl_SetNextScrollControl
#define GGrid_GetNextScrollControl			GControl_GetNextScrollControl
#define GGrid_StartCaptionScroll			GControl_StartCaptionScroll
#define GGrid_StopCaptionScroll				GControl_StopCaptionScroll
#define GGrid_PauseCaptionScroll			GControl_PauseCaptionScroll
#define GGrid_RestartCaptionScroll			GControl_RestartCaptionScroll
#define GGrid_SetCaptionScrollStatus		GControl_SetCaptionScrollStatus
#define GGrid_GetCaptionScrollStatus		GControl_GetCaptionScrollStatus
#define GGrid_IsCaptionOutOfBounds			GControl_IsCaptionOutOfBounds
#define GGrid_SetCaptionScrollDelayTime		GControl_SetCaptionScrollDelayTime
#define GGrid_GetCaptionScrollDelayTime		GControl_GetCaptionScrollDelayTime
#define GGrid_SetCaptionScrollRefreshTime	GControl_SetCaptionScrollRefreshTime
#define GGrid_GetCaptionScrollRefreshTime	GControl_GetCaptionScrollRefreshTime
#define GGrid_SetCaptionScrollMovementValue	GControl_SetCaptionScrollMovementValue
#define GGrid_GetCaptionScrollMovementValue	GControl_GetCaptionScrollMovementValue
#define GGrid_SetCaptionScrollStartPosition	GControl_SetCaptionScrollStartPosition
#define GGrid_GetCaptionScrollStartPosition	GControl_GetCaptionScrollStartPosition
#define GGrid_SetCaptionScrollPosition		GControl_SetCaptionScrollPosition
#define GGrid_GetCaptionScrollPosition		GControl_GetCaptionScrollPosition
#define GGrid_IsCaptionScrollFinish			GControl_IsCaptionScrollFinish
#define GGrid_SetCaptionScrollEnable		GControl_SetCaptionScrollEnable
#define GGrid_GetCaptionScrollEnable		GControl_GetCaptionScrollEnable
#define GGrid_UpdateScroll					GControl_UpdateScroll

#define GGrid_OnCreate						GControl_OnCreate
#define GGrid_PreDelete						GControl_PreDelete
#define GGrid_PreKeyPress					GControl_PreKeyPress
#define GGrid_PreKeyRelease					GControl_PreKeyRelease
#define GGrid_OnUser						GControl_OnUser
#define GGrid_PrePress						GControl_PrePress
#define GGrid_PreRelease					GControl_PreRelease
#define GGrid_PrePaint						GControl_PrePaint
#define GGrid_OnTimer						GControl_OnTimer

#if		(_USE_MULTI_COORDINATE_ != 0)
#define	GGrid_SetActiveCoordinate			GControl_SetActiveCoordinate
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
/* GUIデータベース対応 >> */
#define	GGrid_OnUpdateDB					GControl_OnUpdateDB
/* GUIデータベース対応 << */
#define GGrid_IsMousePointInBounds				GControl_IsMousePointInBounds

#if		(_USE_OUTPUT_SELECT_ != 0)
#define	GGrid_SetOutputSelect				GControl_SetOutputSelect
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

#ifdef __cplusplus
};
#endif

#endif /* _GGRID_H_ */
