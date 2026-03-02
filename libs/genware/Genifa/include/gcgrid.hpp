#ifndef _GCGRID_HPP_
#define _GCGRID_HPP_
#include "genifa.h"
#include "gwin.h"
#include "string.h"
#include "gccontrol.hpp"

#define GGrid_GetRowFromParam(GGrid_OnDrawCellParam) (unsigned short)( 0x0000ffff & (unsigned long)GGrid_OnDrawCellParam )
#define GGrid_GetColumnFromParam(GGrid_OnDrawCellParam) (unsigned short)( 0x0000ffff & ( (unsigned long)GGrid_OnDrawCellParam >> 16 ) )
#define GGrid_MakeParamFromIndex(GGrid_OnDrawCellRow,GGrid_OnDrawCellColumn) (unsigned long)( (0x0000ffff & (unsigned long)GGrid_OnDrawCellRow) | (0xffff0000 & ((unsigned long)GGrid_OnDrawCellColumn << 16)) )

/* グリッドコントロール */
class GCGrid : public GCControl
{
public:
	GCGrid();			/* コンストラクタ 	*/
	virtual ~GCGrid();	/* デストラクタ		*/
	
#ifndef __GDELETE_PROP_BORDER__
	/* 立体枠リソース	*/
	virtual void SetBorderID( unsigned short usID );	/* 設定 */
	virtual unsigned short GetBorderID();				/* 取得 */
#endif//__GDELETE_PROP_BORDER__
	
	/* キャプションフォントリソース */
	virtual void SetFontID( unsigned short usID );		/* 設定 */
	virtual unsigned short GetFontID();					/* 取得 */
	
#ifndef __GDELETE_PROP_FOCUS__
	/* フォーカス時効果 */
	virtual void SetFocusEffect( unsigned char ucFocusEffect );
														/* 設定 */
	virtual unsigned char GetFocusEffect();				/* 取得 */

	/* フォーカス時ブラシ */
	virtual void SetFocusBrush( GBrush* pFocusBrush );	/* 設定 */
	virtual short GetFocusBrush( GBrush* pFocusBrush );	/* 取得 */
	
	/* フォーカス時文字色 */
	virtual void SetFocusTextColor( GColor gcTextColor );
														/* 設定 */
	virtual GColor GetFocusTextColor();					/* 取得 */
#endif//__GDELETE_PROP_FOCUS__

	/* 通常時ブラシ */
	virtual void SetBrush( GBrush* pBrush );			/* 設定 */
	virtual short GetBrush( GBrush* pBrush );			/* 取得 */
	
	/* キャプション */
	virtual void SetCaption( GCaption* gcCaption );		/* 設定 */
	virtual GCaption *GetCaption();						/* 取得 */

	/* 通常時文字色 */
	virtual void SetTextColor( GColor gcTextColor );	/* 設定 */
	virtual GColor GetTextColor();						/* 取得 */
	
	/* グリッド枠線 */
	virtual void SetPenColor( GColor gcPenColor );		/* 設定 */
	virtual GColor GetPenColor();						/* 取得 */
	
	/* グリッド枠線太さ */
	virtual void SetPenSize( unsigned short usPenSize );/* 設定 */
	virtual unsigned short GetPenSize();				/* 取得 */
	
	/* グリッド枠線パターン */
	virtual short SetPenDash( unsigned short usPenDash );
														/* 設定 */
	virtual unsigned short GetPenDash();				/* 取得 */
	
	/* 行・列の追加 */
	virtual short AddRow();								/* 行の追加 */
	virtual short AddColumn();							/* 列の追加 */
	
	/* 行・列の挿入 */
	virtual short InsertRow( unsigned short usRow );	/* 行の挿入 */
	virtual short InsertColumn( unsigned short usColumn );
														/* 列の挿入 */
	
	/* 行・列の削除 */
	virtual short RemoveRow( unsigned short usRow );	/* 行の削除 */
	virtual short RemoveColumn( unsigned short usColumn );
														/* 列の削除 */
	
	/* 行・列数 */
	virtual unsigned short GetRowNum();					/* 取得 */
	virtual unsigned short GetColumnNum();				/* 取得 */
	
	/* 行ごとの高さ */
	virtual short SetRowHeight( unsigned short usRow, unsigned short nRowHeight );
														/* 設定 */
	virtual short GetRowHeight( unsigned short usRow );
														/* 取得 */

	/* 列ごとの幅 */
	virtual short SetColumnWidth( unsigned short usColumn, unsigned short nColumnWidth );
														/* 設定 */
	virtual short GetColumnWidth( unsigned short usColumn );
														/* 取得 */
	
	/* セル文字列 */
	virtual short SetCellString( unsigned short usRow, unsigned short usColumn,GTCHAR* pszString );
														/* 設定 */
	virtual GTCHAR* GetCellString( unsigned short usRow, unsigned short usColumn );
														/* 取得 */
	
	/* アクティブなセルの位置 */
	virtual short SetActiveCell( unsigned short usRow, unsigned short usColumn );
														/* 設定 */
	virtual void GetActiveCell( unsigned short* usRow, unsigned short* usColumn );
														/* 取得 */
	/* 描画原点座標 */
	virtual void SetViewPosition( GPoint* pPosition );	/* 設定 */
	virtual void GetViewPosition( GPoint* pPosition );	/* 取得 */
	
	/* セルの矩形領域 */
	virtual short GetCellRect( GRect* pCellRect, unsigned short usRow, unsigned short usColumn );
														/* 取得 */
	virtual long DrawCell( GCWDC *pDC, unsigned short usRow, unsigned short usColumn );

	/* オブジェクト属性関係 */
	virtual short ImportProperty( const GBaseWindowProperty *pImport );

	/* 終了処理	*/
	virtual void Delete();
	
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	/* マウス/タッチ移動イベント */
//	virtual long MouseMove(long ulStatus, GPoint gptPoint );
//	virtual long OnMouseMove(long ulStatus, GPoint gptPoint );
//	virtual long OnNcMouseMove(long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */
	/* 左マウスボタンプレス処理	*/
	virtual long OnLButtonPress( unsigned long ulStatus, 
											GPoint gptPoint );
										/* クライアント領域プレス			*/
#ifdef _ENABLE_RBUTTON_
	/* 右マウスボタンプレス処理	*/
	virtual long OnRButtonPress(  unsigned long ulStatus, 
											GPoint gptPoint );
										/* クライアント領域プレス			*/
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

	/* キーボタンプレス処理 */
	virtual long KeyPress( unsigned short usKeyCode, 
								unsigned long ulStatus );	/* キープレス 	*/

	/* フォーカス管理	*/
	virtual void SetFocus();	/* フォーカス設定 	*/
	virtual void KillFocus();	/* フォーカス消滅	*/

	/* 指定セルを再描画領域に登録 */
	virtual short AddRefreshRectCell( unsigned short usRow, unsigned short usColumn );

	/* 複数行のコピー */
	virtual short CopyRows( unsigned short usRowCopyFrom, unsigned short usRowCopyTo, unsigned short usRange );
	/* 複数列のコピー */
	virtual short CopyColumns( unsigned short usColumnCopyFrom, unsigned short usColumnCopyTo, unsigned short usRange );

	virtual void DrawControl(GCWDC *pDC);

protected:
	/* セルの有効範囲確認 */
	virtual short IsValidCell( unsigned short usRow, unsigned short usColumn );
	/* セルの描画範囲確認 */
	virtual short IsDrawCell( short usRow, short usColumn );
	/* 全セル情報のクリア */
	virtual void RemoveAllCell( void );
	/* 背景描画判定処理 */
	virtual short CheckBGEraseStatus();
	/* セルの背景描画判定処理 */
	virtual short CheckBGEraseStatusCell(unsigned short usRow, unsigned short usColumn );
	/* コントロール内の座標からセルインデックスを算出 */
	virtual short PointToCellIndex( GPoint gpPoint, unsigned short *usRow, unsigned short *usColumn );
	/* 行のコピー */
	virtual short CopyRow( unsigned short usRowCopyFrom, unsigned short usRowCopyTo );
	/* 列のコピー */
	virtual short CopyColumn( unsigned short usColumnCopyFrom, unsigned short usColumnCopyTo );
	/* 最終行から指定数解放 */
	virtual short FreeEndRow( unsigned short usRange );
	/* 最終列から指定数解放 */
	virtual short FreeEndColumn( unsigned short usRange );
	/* フォーカス状態設定 */
	virtual void SetFocusStatus(short fStatus);
	
	GBrush			m_gbBrush;				//通常時ブラシ
	GCaption		m_gcCaption;			//キャプション情報
	GBrush			m_gbFocus;				//フォーカス時ブラシ
	GColor			m_gcFocusTextColor;		//フォーカス時文字色
	GColor			m_gcPenColor;			//グリッド枠線の色(NO_DRAWで枠線無し)
	unsigned short	m_usPenSize;			//グリッド枠線の幅
	unsigned short	m_usPenDash;			//グリッド枠線の線種
	unsigned short	m_usFontID;				//フォント
#ifndef __GDELETE_PROP_BORDER__
	unsigned short	m_usBorderID;			//立体枠
#endif//__GDELETE_PROP_BORDER__
	short			m_nViewX;				//表示原点横位置
	short			m_nViewY;				//表示原点縦位置
	unsigned char	m_ucFocusEffect;		//フォーカス時エフェクト設定
	short*			m_nColumnWidth;			//列幅格納用テーブル
	short*			m_nRowHeight;			//行高格納用テーブル
	GTCHAR*			**m_pszCellString;		//セル文字列格納用テーブル
	GGridActiveCellInformation m_gaciAvtiveCellInfo;	//アクティブセルセル構造体
	unsigned short	m_usColumn;				//列数格納用
	unsigned short	m_usRow;				//行数格納用

	GCDefMP()		/* メッセージプロシージャ					*/
	GCDefCBMP()		/* コールバックメッセージプロシージャ		*/
};
#endif /* _GCGRID_HPP_ */
