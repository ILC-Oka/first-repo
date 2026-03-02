#ifndef _GCTEXTBOXEX_HPP_
#define _GCTEXTBOXEX_HPP_
#include <string.h>
#include "genifa.h"
#include "gwin.h"
#include "gctextbox.hpp"

/* コントロールスタイル定義			*/
#define GTEXTBOXEX_INPUTMODE_INSERT		0x00000000
#define GTEXTBOXEX_INPUTMODE_OVERWRITE	0x00000100
#define GTEXTBOXEX_CONVERTMODE_NONE		0x00000000
#define GTEXTBOXEX_CONVERTMODE_ROM		0x00000200
#define GTEXTBOXEX_CAPSLOCK_OFF			0x00000000
#define GTEXTBOXEX_CAPSLOCK_ON			0x00000400

/* キーコード						*/
#ifdef	WIN32
#define	KEY_INSERT		0x2d		// Inser key
#define	KEY_ROM			0x24		// ROM key		(HOMEキーで代用)
#else //WIN32
#define	KEY_INSERT		0x2d		// Inser key
#define	KEY_ROM			0x24		// ROM key
#endif//WIN32

/* テキストボックスコントロール */
class GCTextBoxEx : public GCTextBox
{
public:
	GCTextBoxEx();			/* コンストラクタ 	*/
	virtual ~GCTextBoxEx();	/* デストラクタ		*/

	GTCHAR	m_szFepBuff[4];

	/* 種類 */
//	virtual void SetTextType( unsigned char ucType );	/* 設定 */
//	virtual unsigned char GetTextType();				/* 取得 */

	/* 表示フォーマットリソースID */
//	virtual void SetFormatID( unsigned short usID );	/* 設定 */
//	virtual unsigned short GetFormatID();		
														/* 取得 */

#ifndef __GDELETE_PROP_BORDER__
	/* 立体枠リソース	*/
//	virtual void SetBorderID( unsigned short usID );	/* 設定 */
//	virtual unsigned short GetBorderID();				/* 取得 */
#endif//__GDELETE_PROP_BORDER__

	/* キャプションフォントリソース */
//	virtual void SetFontID( unsigned short usID );		/* 設定 */
//	virtual unsigned short GetFontID();					/* 取得 */

	/* キャプション情報 */
//	virtual void SetCaption( GCaption *pCaption  );		/* 設定 */
//	virtual GCaption *GetCaption();						/* 取得 */

	/* 通常時背景色 */
//	virtual void SetNormalColor( GColor gcColor );		/* 設定 */
//	virtual GColor GetNormalColor();					/* 取得 */

#ifndef __GDELETE_PROP_FOCUS__
	/* フォーカス時背景色 */
//	virtual void SetFocusColor( GColor gcColor );		/* 設定 */
//	virtual GColor GetFocusColor();						/* 取得 */
#endif//__GDELETE_PROP_FOCUS__

#ifndef __GDELETE_PROP_ENABLE__
	/* 無効時背景色 */
//	virtual void SetDisableColor( GColor gcColor );		/* 設定 */
//	virtual GColor GetDisableColor();					/* 取得 */
#endif//__GDELETE_PROP_ENABLE__

	/* パスワード表示状態 */
//	virtual void SetPasswordStatus( short fStatus );	/* 設定 */
//	virtual short GetPasswordStatus();					/* 取得 */

	/* コンマ表示状態 */
//	virtual void SetCommaStatus( short fStatus );		/* 設定 */
//	virtual short GetCommaStatus();						/* 取得 */

	/* 入力制御 */
	/* 数値入力制御 */
//	virtual void SetRefuseInputNumberStatus( short fStatus );
														/* 設定 */
//	virtual short GetRefuseInputNumberStatus();			/* 取得 */

	/* 半角小文字入力制御 */
//	virtual void SetRefuseInputSmallLetterStatus( short fStatus );
														/* 設定 */
//	virtual short GetRefuseInputSmallLetterStatus();	/* 取得 */

	/* 半角大文字入力制御 */
//	virtual void SetRefuseInputCapitalLetterStatus( short fStatus );
														/* 設定 */
//	virtual short GetRefuseInputCapitalLetterStatus();	/* 取得 */

	/* 半角記号入力制御 */
//	virtual void SetRefuseInputSymbolLetterStatus( short fStatus );
														/* 設定 */
//	virtual short GetRefuseInputSymbolLetterStatus();	/* 取得 */

	/* 全角入力制御 */
//	virtual void SetRefuseInputFullLetterStatus( short fStatus );
														/* 設定 */
//	virtual short GetRefuseInputFullLetterStatus();		/* 取得 */

#ifndef __GDELETE_PROP_RANGE__
	/* 最大値チェック */
//	virtual void SetCheckMaxStatus( short fStatus );	/* 設定 */
//	virtual short GetCheckMaxStatus();					/* 取得 */

	/* 最小値チェック */
//	virtual void SetCheckMinStatus( short fStatus );	/* 設定 */
//	virtual short GetCheckMinStatus();					/* 取得 */

	/* 最大値 */
//	virtual void SetMaxValue( GValue gvValue );			/* 設定 */
//	virtual GValue GetMaxValue();						/* 取得 */

	/* 最小値 */
//	virtual void SetMinValue( GValue gvValue );			/* 設定 */
//	virtual GValue GetMinValue();						/* 取得 */
#endif//__GDELETE_PROP_RANGE__

	/* オブジェクトの表示/非表示 */
	virtual void SetVisibleStatus( short nStatus );			/* 設定	*/
//	virtual short GetVisibleStatus();						/* 取得	*/

	/* オブジェクト属性関係 */
	virtual short ImportProperty( const GBaseWindowProperty *pImport );
	virtual void ExportProperty( GBaseWindowProperty *pExport );

	/* キー押下処理 */
	virtual long KeyPress( unsigned short usKeyCode, unsigned long ulStatus );

	/* 文字入力処理 */
	virtual void Char( unsigned short usCharCode, unsigned long ulStatus );
	
	/* 文字列 */
//	virtual short SetString( const GTCHAR *pString );			/* 設定 */
//	virtual short GetString( GTCHAR *pString, long lMaxCount );
															/* 取得 */
															
	/* 数値 */														
//	virtual short  SetValue( GValue gvValue );				/* 設定 */
//	virtual short  GetValue( GValue *gvValue );				/* 取得 */

	/* 文字列格納バッファ */
//	virtual short SetStringBuffer( unsigned long ulBufferSize, 
//												GTCHAR *pStringBuffer );
															/* 設定 */
//	virtual GTCHAR* GetStringBuffer( unsigned long *ulBufferSize  );
															/* 取得 */

//	virtual void SetBackGroundPattern( short nBackGroundPattern );
//	virtual short GetBackGroundPattern();

#ifndef __GDELETE_PROP_FOCUS__
//	virtual void SetFocusEffect( unsigned char ucFocusEffect );
//	virtual unsigned char GetFocusEffect();
#endif//__GDELETE_PROP_FOCUS__

//	virtual void SetFocusStatus( short fStatus );

//	/* 汎用形状状態設定/取得	*/
//	virtual void SetStyleStatus( unsigned long ulStyle, short nStatus );
//	virtual short GetStyleStatus( unsigned long ulStyle );

#ifndef __GDELETE_PROP_SCROLL__
//	virtual short IsCaptionOutOfBounds();
//	virtual short IsCaptionScrollFinish();
#endif//__GDELETE_PROP_SCROLL__

	/* 描画処理	*/
	virtual void DrawControl(GCWDC *pDC);

#ifdef _ENABLE_MOUSEMOVE_
	/* マウス/タッチ移動イベント */
//	virtual long MouseMove(long ulStatus, GPoint gptPoint );
//	virtual long OnMouseMove(long ulStatus, GPoint gptPoint );
//	virtual long OnNcMouseMove(long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */

	virtual short SetInputMode(short nMode);
	virtual short GetInputMode(void);
	virtual short SetConvertMode(short nMode);
	virtual short GetConvertMode(void);
	virtual short SetCapslockMode(short nMode);
	virtual short GetCapslockMode(void);

protected:
	GColor m_gcRomModeColor;			/* ローマ字カーソル色	*/


	void GetCaretInfo(HGFONT hFont, unsigned long ulCursorPos,
									  short *pStringWidth,
									  short *pCursorPosWidth,
									  short *pCaretWidth,
									  short *pCaretHeight);

	GCDefMP()					/* メッセージプロシージャ					*/
	GCDefCBMP()					/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCTEXTBOX_HPP_ */
