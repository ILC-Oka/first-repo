#ifndef _GCLABEL_HPP_
#define _GCLABEL_HPP_
#include "genifa.h"
#include "gwin.h"
#include "string.h"
#include "gccontrol.hpp"

/* ラベルコントロール */
class GCLabel : public GCControl
{
public:
	GCLabel();				/* コンストラクタ 	*/
	virtual ~GCLabel();		/* デストラクタ		*/

	/* キャプションフォントリソース */
	virtual void SetFontID( unsigned short usID );		/* 設定 */
	virtual unsigned short GetFontID();					/* 取得 */

	/* キャプション文字列リソース */
	virtual void SetStringID( unsigned short usID );	/* 設定 */
	virtual unsigned short GetStringID();				/* 取得 */

	/* キャプション情報 */
	virtual void SetCaption( GCaption *pCaption  );		/* 設定 */
	virtual GCaption *GetCaption();						/* 取得 */

	/* オブジェクト属性関係 */
	virtual short ImportProperty( const GBaseWindowProperty *pImport );
														/* 設定 */
	virtual void ExportProperty( GBaseWindowProperty *pExport );
														/* 取得 */

#ifdef _ENABLE_MOUSEMOVE_
	/* マウス/タッチ移動イベント */
//	virtual long MouseMove(long ulStatus, GPoint gptPoint );
//	virtual long OnMouseMove(long ulStatus, GPoint gptPoint );
//	virtual long OnNcMouseMove(long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */

#ifndef __GDELETE_PROP_SCROLL__
	virtual short IsCaptionOutOfBounds();
	virtual short IsCaptionScrollFinish();
#endif//__GDELETE_PROP_SCROLL__

	/* 描画処理	*/
	virtual void DrawControl(GCWDC *pDC);

protected:
	unsigned short m_usFontID;		/* フォントリソースID			*/
	unsigned short m_usStringID;	/* 文字列リソースID				*/
	GCaption m_gcCaption;			/* キャプション情報				*/

	GCDefMP()			/* メッセージプロシージャ					*/
	GCDefCBMP()			/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCLABEL_HPP_ */
