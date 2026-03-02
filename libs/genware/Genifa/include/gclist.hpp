#ifndef _GCLIST_HPP_
#define _GCLIST_HPP_
#include "genifa.h"
#include "gwin.h"
#include "string.h"
#include "gccontrol.hpp"
#include "gcstringlist.hpp"
// 2005.02.04 GScrollBar→GScrollBarExに変更
#include "gcscrollbarex.hpp"
// 2005.02.04 GScrollBar→GScrollBarExに変更

/* リストコントロール */
class GCList : public GCControl
{
public:
	GCList();			/* コンストラクタ 	*/
	virtual ~GCList();	/* デストラクタ		*/

#ifndef __GDELETE_PROP_BORDER__
	/* 立体枠リソース	*/
	virtual void SetBorderID( unsigned short usID );	/* 設定 */
	virtual unsigned short GetBorderID();				/* 取得 */
#endif//__GDELETE_PROP_BORDER__

	/* キャプションフォントリソース */
	virtual void SetFontID( unsigned short usID );		/* 設定 */
	virtual unsigned short GetFontID();					/* 取得 */

	/* キャプション情報 */
	virtual void SetCaption( GCaption *pCaption  );		/* 設定 */
	virtual GCaption *GetCaption();						/* 取得 */

	/* 通常時背景色 */
	virtual void SetNormalColor( GColor gcColor );		/* 設定 */
	virtual GColor GetNormalColor();					/* 取得 */

#ifndef __GDELETE_PROP_FOCUS__
	/* フォーカス時背景色 */
	virtual void SetFocusColor( GColor gcColor );		/* 設定 */
	virtual GColor GetFocusColor();						/* 取得 */
#endif//__GDELETE_PROP_FOCUS__

#ifndef __GDELETE_PROP_ENABLE__
	/* 無効時背景色 */
	virtual void SetDisableColor( GColor gcColor );		/* 設定 */
	virtual GColor GetDisableColor();					/* 取得 */
#endif//__GDELETE_PROP_ENABLE__

	/* スクロールバー色 */
	virtual void SetScrollBarColor( GColor gcColor );	/* 設定 */
	virtual GColor GetScrollBarColor();					/* 取得 */

	/* スクロールボタン色 */
	virtual void SetScrollButtonColor( GColor gcColor );/* 設定 */
	virtual GColor GetScrollButtonColor();				/* 取得 */

	/* スクロールバーの幅 */
	virtual void SetScrollBarWidth( unsigned char ucScroolBarWidth );
														/* 設定 */
	virtual unsigned char GetScrollBarWidth();			/* 取得 */

	/* 選択バーの色 */
	virtual void SetSelectBarColor( GColor gcColor );	/* 設定 */
	virtual GColor GetSelectBarColor();					/* 取得 */

	/* 最大表示行数 */
	virtual void SetMaxListLines( unsigned short usMaxListLines );
														/* 設定 */
	virtual unsigned short GetMaxListLines();			/* 取得 */

	/* オブジェクト属性関係 */
	virtual short ImportProperty( const GBaseWindowProperty *pImport );
														/* 設定 */
	virtual void ExportProperty( GBaseWindowProperty *pExport );
														/* 取得 */
	/* 終了処理	*/
	virtual void Delete();

#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	/* マウス/タッチ移動イベント */
	virtual long MouseMove(long ulStatus, GPoint gptPoint );
	virtual long OnMouseMove(long ulStatus, GPoint gptPoint );
	virtual long OnNcMouseMove(long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */
	/* 左マウスボタンプレス処理	*/
	virtual long OnLButtonPress( unsigned long ulStatus, 
											GPoint gptPoint );
										/* クライアント領域プレス			*/
	/* 左マウスボタンリリース処理 */
	virtual void OnLButtonRelease( unsigned long ulStatus, 
											GPoint gptPoint );
										/* クライアント領域リリース		*/
#ifdef _ENABLE_RBUTTON_
	/* 右マウスボタンプレス処理	*/
	virtual long OnRButtonPress(  unsigned long ulStatus, 
											GPoint gptPoint );
										/* クライアント領域プレス			*/
	/* 右マウスボタンリリース処理 */
	virtual void OnRButtonRelease( unsigned long ulStatus, 
											GPoint gptPoint );
										/* クライアント領域リリース		*/
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

	/* キー押下処理 */
	virtual long KeyPress( 	unsigned short usKeyCode, unsigned long ulStatus );

	/* リスト操作 */
	/* リスト文字列追加 */
	//virtual short AddString( char *pszString );
	virtual short AddString( GTCHAR *pszString );
	/* リスト文字列挿入 */
	//virtual short InsertString( short nIndex, char *pszString );
	virtual short InsertString( short nIndex, GTCHAR *pszString );
	/* 指定行リスト文字列削除 */
	virtual short RemoveString( short nIndex );
	/* 指定行リスト文字列取得 */
	//virtual short GetString( short nIndex, char *pszString, short nLength );
	virtual short GetString( short nIndex, GTCHAR *pszString, short nLength );
	/* リスト文字列全削除 */
	virtual void RemoveAllStrings();
	/* リスト行数取得 */
	virtual short GetLineCount();
	
	/* 現在選択行 */
	virtual short SetCurrentSelect( long nSel );		/* 設定 */
	virtual long GetCurrentSelect();					/* 取得 */

	/* スクロール処理コールバック */
	virtual long OnScroll( unsigned short usMessage, 
									long lLParam , long lUParam );

	/* スクロールバー表示 */
	virtual void SetVisibleScrollBarStatus( short fStatus );
														/* 設定 */
	virtual short GetVisibleScrollBarStatus();			/* 取得 */
	
	/* スクロールバー制御 */
	virtual void SetEnableScrollBarStatus( short fStatus );
														/* 設定 */
	virtual short GetEnableScrollBarStatus();			/* 取得 */
	
	/* スクロールバーコントロール取得 */
	virtual GCScrollBar* GetScrollBar();

	/* 先頭行制御 */
	virtual void SetTopLine( long lIndex );				/* 設定 */
	virtual long GetTopLine();				/* 取得 */

	virtual void SetFocusStatus( short fStatus );

// 2005.02.04 GScrollBar→GScrollBarExに変更
	virtual void 	SetBounds( GRect *pBounds );
	virtual void	SetSelectStringColor( GColor gcColor );
	virtual GColor 	GetSelectStringColor();
// 2005.02.04 GScrollBar→GScrollBarExに変更

#if		(_USE_MULTI_COORDINATE_ != 0)
	/* 複数座標系			*/
	virtual short SetActiveCoordinate( short nActive );
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

	/* 描画処理	*/
	virtual void DrawControl(GCWDC *pDC);

protected:
	unsigned short m_usMaxListLines;			/* 最大行数					*/
	unsigned short m_usFontID;					/* フォントリソースID		*/
	GColor m_gcNormalColor;						/* 通常時背景色				*/
#ifndef __GDELETE_PROP_FOCUS__
	GColor m_gcFocusColor;						/* フォーカス時背景色		*/
#endif//__GDELETE_PROP_FOCUS__
#ifndef __GDELETE_PROP_ENABLE__
	GColor m_gcDisableColor;					/* 無効時背景色				*/
#endif//__GDELETE_PROP_ENABLE__
	GCaption m_gcCaption;						/* キャプション情報			*/
	GColor m_gcSelectBarColor;					/* 選択バーの色				*/

	GCStringList m_lstString;					/* 文字列リスト				*/
	long m_lSelect;								/* 選択行					*/
// 2005.02.04 GScrollBar→GScrollBarExに変更
	GCScrollBarEx m_sbScroll;					/* スクロールバー		 	*/
	GColor	m_gcSelectStringColor;				/* 選択行文字色				*/
// 2005.02.04 GScrollBar→GScrollBarExに変更

#ifndef __GDELETE_PROP_BORDER__
	unsigned short m_usBorderID;				/* 立体枠リソースID			*/
#endif//__GDELETE_PROP_BORDER__
	unsigned char m_ucSelectPart;
	unsigned char m_ucScrollBarWidth;			/* スクロールバーの幅		*/

	short CheckBorder();					/* ボタンの枠の状態 			*/
	GColor CheckStyle();					/* ボタンデザイン				*/
	void GetScrollBarRect( GRect *pClient, GRect *pBar );
											/* スクロールバー矩形領域取得	*/
	void GetListStringRect( GRect *pClient, GRect *pListStringRect );
											/* リスト文字列領域取得			*/
	void DrawScrollBar( GCWDC *pDC );		/* スクロールバー描画			*/
	void DrawListString( GCWDC *pDC, GRect *pClient );
											/* リスト文字列描画				*/
	void DrawSelectBar( GCWDC *pDC, GRect *pClient );
											/* 選択バー描画					*/
	long GetListStringLine( GPoint *pPoint );
											/* 指定座標のリスト行数取得		*/
	long GetDispLines();					/* リスト表示行数取得			*/

	GCDefMP()					/* メッセージプロシージャ					*/
	GCDefCBMP()					/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCLIST_HPP_ */
