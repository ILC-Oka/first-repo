#ifndef _GCPICTURE_HPP_
#define _GCPICTURE_HPP_
#include "genifa.h"
#include "gwin.h"
#include "string.h"
#include "gccontrol.hpp"

/* ピクチャコントロール */
class GCPicture : public GCControl
{
public:
	GCPicture();			/* コンストラクタ 	*/
	virtual ~GCPicture();	/* デストラクタ		*/

	/* 表示状態 */
	virtual void SetDisplay( unsigned char ucDisplay );		/* 設定 */
	virtual unsigned char GetDisplay();						/* 取得 */

#ifndef __GDELETE_PROP_BORDER__
	/* 立体枠リソース	*/
	virtual void SetBorderID( unsigned short usID );		/* 設定 */
	virtual unsigned short GetBorderID();					/* 取得 */
#endif//__GDELETE_PROP_BORDER__

	/* 最大状態数 */
	virtual void SetMaxStatus( unsigned char ucStatus );	/* 設定 */
	virtual unsigned char GetMaxStatus();					/* 取得 */

	/* ピクチャ状態デザイン */
	virtual void SetStatusDesign( GDesign* pDesigne );		/* 設定 */
	virtual GDesign* GetStatusDesign();						/* 取得 */

#ifndef __GDELETE_PROP_CAPTION__
	/* キャプションフォントリソース */
	virtual void SetFontID( unsigned short usID );			/* 設定 */
	virtual unsigned short GetFontID();						/* 取得 */

	/* キャプション文字列リソース */
	virtual void SetStringID( unsigned short usID );		/* 設定 */
	virtual unsigned short GetStringID();					/* 取得 */

	/* キャプション情報 */
	virtual void SetCaption( GCaption *pCaption  );			/* 設定 */
	virtual GCaption *GetCaption();							/* 取得 */
#endif//__GDELETE_PROP_CAPTION__

	/* オブジェクト属性関係 */
	virtual short ImportProperty( const GBaseWindowProperty *pImport );
															/* 設定 */
	virtual void ExportProperty( GBaseWindowProperty *pExport );
															/* 取得	*/
	/* 状態関係 */
	virtual void SetStatus( unsigned char ucStatus );		/* 設定 */
	virtual unsigned char GetStatus();						/* 取得	*/
	
	/*イメージ横位置/縦位置*/
	virtual void SetImagePos( unsigned long ulHPos, unsigned long ulVPos );  /* 設定 */
	virtual void GetImagePos( unsigned long *ulHPos, unsigned long *ulVPos );/* 取得 */

#ifdef _ENABLE_MOUSEMOVE_
	/* マウス/タッチ移動イベント */
//	virtual long MouseMove(long ulStatus, GPoint gptPoint );
//	virtual long OnMouseMove(long ulStatus, GPoint gptPoint );
//	virtual long OnNcMouseMove(long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */

#ifndef __GDELETE_PROP_CAPTION__
#ifndef __GDELETE_PROP_SCROLL__
	virtual short IsCaptionOutOfBounds();
	virtual short IsCaptionScrollFinish();
#endif//__GDELETE_PROP_SCROLL__
#endif//__GDELETE_PROP_CAPTION__

	virtual GImage *SetPictureData( unsigned char ucStatus, GImage *pPicture );

	/* 描画処理	*/
	virtual void DrawControl(GCWDC *pDC);

protected:
#ifndef __GDELETE_PROP_BORDER__
	unsigned short m_usBorderID;		/* 立体枠リソースID			*/
#endif//__GDELETE_PROP_BORDER__
	unsigned char m_ucDisplay;			/* 表示						*/
	unsigned char m_ucMaxStatus;		/* 最大状態数				*/
	unsigned char m_ucStatus;			/* ピクチャ状態				*/
	GDesign *m_pStatusDesign;			/* ブラシへのポインタ		*/
#ifndef __GDELETE_PROP_CAPTION__
	unsigned short m_usFontID;			/* フォントリソースID		*/
	unsigned short m_usStringID;		/* 文字列リソースID			*/
	GCaption m_gcCaption;				/* キャプション情報			*/
#endif//__GDELETE_PROP_CAPTION__

	short CheckBGEraseStatus( unsigned short usBeforeID, GDesign *pBefore, unsigned short usAfterID, GDesign *pAfter );

	GImage* m_pPictureData[GPCTR_MAX_PICTUREDATA];	/* ピクチャデータ	*/

	short ConfirmBackDrawing();		/* 背面描画確認処理				*/

	GCDefMP()			/* メッセージプロシージャ					*/
	GCDefCBMP()			/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCPICTURE_HPP_ */
