#ifndef _GCSTATICTEXT_HPP_
#define _GCSTATICTEXT_HPP_
#include "genifa.h"
#include "gwin.h"
#include "string.h"
#include "gccontrol.hpp"

/* スタティックテキストコントロール */
class GCStaticText : public GCControl
{
public:
	GCStaticText( void );			/* コンストラクタ 	*/
	virtual ~GCStaticText( void );	/* デストラクタ		*/

	/* キャプションフォントリソース */
	virtual void SetFontID( unsigned short usID );		/* 設定 */
	virtual unsigned short GetFontID( void );			/* 取得 */

	/* キャプション文字列リソース */
	virtual void SetStringID( unsigned short usID );	/* 設定 */
	virtual unsigned short GetStringID( void );			/* 取得 */

	/* キャプション情報 */
	virtual void SetCaption( GCaption *pCaption  );		/* 設定 */
	virtual GCaption *GetCaption( void );				/* 取得 */

	/* 背景色 */
	virtual void SetBackColor( GColor gcColor );		/* 設定 */
	virtual GColor GetBackColor( void );				/* 取得 */

	/* 表示文字列 */
	virtual short SetString( const GTCHAR *pString );			/* 設定 */
	virtual short GetString( GTCHAR *pString, long lMaxCount );	/* 取得 */

	/* 表示バッファ */
	virtual short SetStringBuffer( unsigned long ulBufferSize, GTCHAR *pStringBuffer );	/* 設定 */
	virtual GTCHAR* GetStringBuffer( unsigned long *ulBufferSize );						/* 取得 */

	/* 文字色設定 */
	virtual void SetTextColor( GColor gcTextColor );	/* 設定 */
	virtual GColor GetTextColor( void );				/* 取得 */

	/* 背景色 */
	virtual short GetBackGroundPattern( void );
	virtual GColor CheckStyle( void );
	virtual short CheckBGEraseStatus( GColor ucAfterColor );

#ifdef _ENABLE_MOUSEMOVE_
	/* マウス/タッチ移動イベント */
//	virtual long MouseMove(long ulStatus, GPoint gptPoint );
//	virtual long OnMouseMove(long ulStatus, GPoint gptPoint );
//	virtual long OnNcMouseMove(long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */

#ifndef __GDELETE_PROP_BORDER__
	/* 立体枠 */
	virtual void SetBorderID( unsigned short usID );
	virtual unsigned short GetBorderID();
#endif//__GDELETE_PROP_BORDER__
	virtual short CheckBorder( void );

	/* 行間ピッチ */
	virtual void SetLeading( unsigned short usLeading );
	virtual unsigned short GetLeading( void );

	/* オブジェクト属性関係 */
	virtual short ImportProperty( const GBaseWindowProperty *pImport ); /* 設定 */
	virtual void ExportProperty( GBaseWindowProperty *pExport );		/* 取得 */

#ifndef __GDELETE_PROP_SCROLL__
	virtual short IsCaptionOutOfBounds( void );
	virtual short IsCaptionScrollFinish( void );
#endif//__GDELETE_PROP_SCROLL__

	/* 描画処理	*/
	virtual void DrawControl(GCWDC *pDC);

protected:
	unsigned short m_usFontID;			/* フォントリソースID		*/
	unsigned short m_usStringID;		/* 文字列リソースID			*/
	GCaption m_gcCaption;				/* キャプション情報			*/
	GTCHAR *m_pString;					/* 表示文字列バッファ		*/
	unsigned long m_ulLimitLength;		/* 文字列長 				*/
	unsigned short m_usLeading;			/* 行間ピッチ 				*/
	short m_nBackGroundPattern;			/* 背景色パターン			*/
	GColor m_gcBackColor;				/* 背景色					*/
#ifndef __GDELETE_PROP_BORDER__
	unsigned short m_usBorderID;		/* 立体枠情報				*/
#endif//__GDELETE_PROP_BORDER__
	unsigned char m_ucLineDisplayMode;	/* 折り返し情報				*/

	GCDefMP()			/* メッセージプロシージャ					*/
	GCDefCBMP()			/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCSTATICTEXT_HPP_ */
