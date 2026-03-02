#ifndef _GCTEXTBOX_HPP_
#define _GCTEXTBOX_HPP_
#include "genifa.h"
#include "gwin.h"
#include "string.h"
#include "gccontrol.hpp"

/* テキストボックスコントロール */
class GCTextBox : public GCControl
{
public:
	GCTextBox();			/* コンストラクタ 	*/
	virtual ~GCTextBox();	/* デストラクタ		*/
	virtual void SetCursorPosition (unsigned short usPos );
	
	virtual void GetCursorPosition (unsigned short *ucPos );

	/* 種類 */
	virtual void SetTextType( unsigned char ucType );	/* 設定 */
	virtual unsigned char GetTextType();				/* 取得 */

	/* 表示フォーマットリソースID */
	virtual void SetFormatID( unsigned short usID );	/* 設定 */
	virtual unsigned short GetFormatID();		
														/* 取得 */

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

	/* パスワード表示状態 */
	virtual void SetPasswordStatus( short fStatus );	/* 設定 */
	virtual short GetPasswordStatus();					/* 取得 */

	/* コンマ表示状態 */
	virtual void SetCommaStatus( short fStatus );		/* 設定 */
	virtual short GetCommaStatus();						/* 取得 */

	/* 入力制御 */
	/* 数値入力制御 */
	virtual void SetRefuseInputNumberStatus( short fStatus );
														/* 設定 */
	virtual short GetRefuseInputNumberStatus();			/* 取得 */

	/* 半角小文字入力制御 */
	virtual void SetRefuseInputSmallLetterStatus( short fStatus );
														/* 設定 */
	virtual short GetRefuseInputSmallLetterStatus();	/* 取得 */

	/* 半角大文字入力制御 */
	virtual void SetRefuseInputCapitalLetterStatus( short fStatus );
														/* 設定 */
	virtual short GetRefuseInputCapitalLetterStatus();	/* 取得 */

	/* 半角記号入力制御 */
	virtual void SetRefuseInputSymbolLetterStatus( short fStatus );
														/* 設定 */
	virtual short GetRefuseInputSymbolLetterStatus();	/* 取得 */

	/* 全角入力制御 */
	virtual void SetRefuseInputFullLetterStatus( short fStatus );
														/* 設定 */
	virtual short GetRefuseInputFullLetterStatus();		/* 取得 */

#ifndef __GDELETE_PROP_RANGE__
	/* 最大値チェック */
	virtual void SetCheckMaxStatus( short fStatus );	/* 設定 */
	virtual short GetCheckMaxStatus();					/* 取得 */

	/* 最小値チェック */
	virtual void SetCheckMinStatus( short fStatus );	/* 設定 */
	virtual short GetCheckMinStatus();					/* 取得 */

	/* 最大値 */
	virtual void SetMaxValue( GValue gvValue );			/* 設定 */
	virtual GValue GetMaxValue();						/* 取得 */

	/* 最小値 */
	virtual void SetMinValue( GValue gvValue );			/* 設定 */
	virtual GValue GetMinValue();						/* 取得 */
#endif//__GDELETE_PROP_RANGE__

	/* オブジェクト属性関係 */
	virtual short ImportProperty( const GBaseWindowProperty *pImport );
	virtual void ExportProperty( GBaseWindowProperty *pExport );

	/* キー押下処理 */
	virtual long KeyPress( unsigned short usKeyCode, unsigned long ulStatus );

	/* 文字入力処理 */
	virtual void Char( unsigned short usCharCode, unsigned long ulStatus );
	
	/* 文字列 */
	//virtual short SetString( const char *pString );			/* 設定 */
	virtual short SetString( const GTCHAR *pString );			/* 設定 */
	//virtual short GetString( char *pString, long lMaxCount );
	virtual short GetString( GTCHAR *pString, long lMaxCount );
															/* 取得 */
															
	/* 数値 */														
	virtual short  SetValue( GValue gvValue );				/* 設定 */
	virtual short  GetValue( GValue *gvValue );				/* 取得 */

	/* 文字列格納バッファ */
	virtual short SetStringBuffer( unsigned long ulBufferSize, 
//												char *pStringBuffer );
												GTCHAR *pStringBuffer );
															/* 設定 */
	//virtual char* GetStringBuffer( unsigned long *ulBufferSize  );
	virtual GTCHAR* GetStringBuffer( unsigned long *ulBufferSize  );
															/* 取得 */

	virtual void SetBackGroundPattern( short nBackGroundPattern );
	virtual short GetBackGroundPattern();

	virtual GTCHAR * GetCheckLetter( void );
	virtual bool IsSameness( GTCHAR usInputLetter );

#ifndef __GDELETE_PROP_FOCUS__
	virtual void SetFocusEffect( unsigned char ucFocusEffect );
	virtual unsigned char GetFocusEffect();
#endif//__GDELETE_PROP_FOCUS__

	virtual void SetFocusStatus( short fStatus );

#ifndef __GDELETE_PROP_SCROLL__
	virtual short IsCaptionOutOfBounds();
	virtual short IsCaptionScrollFinish();
#endif//__GDELETE_PROP_SCROLL__

	/* 描画処理	*/
	virtual void DrawControl(GCWDC *pDC);

#ifdef _ENABLE_MOUSEMOVE_
	/* マウス/タッチ移動イベント */
//	virtual long MouseMove(long ulStatus, GPoint gptPoint );
//	virtual long OnMouseMove(long ulStatus, GPoint gptPoint );
//	virtual long OnNcMouseMove(long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */

protected:
	unsigned short m_usFormatID;				/* 表示リソースID			*/
	unsigned short m_usFontID;					/* フォントリソースID		*/
	unsigned short m_usInputStringID;			/* 入力可能文字列ID			*/
	GCaption m_gcCaption;						/* キャプション情報			*/
	GColor m_gcNormalColor;						/* 通常時背景色				*/
#ifndef __GDELETE_PROP_FOCUS__
	GColor m_gcFocusColor;						/* フォーカス時背景色		*/
#endif//__GDELETE_PROP_FOCUS__
#ifndef __GDELETE_PROP_ENABLE__
	GColor m_gcDisableColor;					/* 無効時背景色				*/
#endif//__GDELETE_PROP_ENABLE__
	unsigned long m_ulLimitLength;				/* 最大文字数				*/
#ifndef __GDELETE_PROP_RANGE__
	GValue m_gvMaxValue;						/* 最大値					*/
	GValue m_gvMinValue;						/* 最小値					*/
#endif//__GDELETE_PROP_RANGE__
	unsigned char m_ucTextType;					/* 種類						*/
	unsigned char m_fUserBuffer;				/* ユーザ設定バッファ使用	*/
	short m_nBackGroundPattern;					/* 背景パターン				*/
#ifndef __GDELETE_PROP_BORDER__
	unsigned short m_usBorderID;				/* 立体枠リソースID			*/
#endif//__GDELETE_PROP_BORDER__
#ifndef __GDELETE_PROP_FOCUS__
	unsigned char m_ucFocusEffect;				/* フォーカス時効果			*/
#endif//__GDELETE_PROP_FOCUS__

	//char *m_pString;							/* 表示文字列格納			*/
	GTCHAR *m_pString;							/* 表示文字列格納			*/
	//char *m_pSubString;							/* 表示文字列サブ			*/
	GTCHAR *m_pSubString;							/* 表示文字列サブ			*/
	unsigned long m_ulCaretPos;					/* 入力位置					*/

	short CheckBorder();						/* ボタンの枠の状態 		*/
	GColor CheckStyle();						/* ボタンの状態 			*/
	short ConfirmCharacter( unsigned short usCharCode );
												/* 文字コード確認			*/
	//short FindCharacter( char c, char* search );/* 文字検出					*/
	short FindCharacter( GTCHAR c, GTCHAR* search );/* 文字検出					*/
	void CreateCommaString();					/* コンマ付き表示			*/
	short CheckBGEraseStatus( GColor ucBeforeColor, GColor ucAfterColor );

	short CheckLineFeed(void);
	short GetDrawPos(GTCHAR *pString, GRect *pClipRect);

	GCDefMP()					/* メッセージプロシージャ					*/
	GCDefCBMP()					/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCTEXTBOX_HPP_ */
