#ifndef _GCRADIOBUTTON_HPP_
#define _GCRADIOBUTTON_HPP_
#include "genifa.h"
#include "gwin.h"
#include "string.h"
#include "gccontrol.hpp"


/* ラジオボタンコントロール */
class GCRadioButton : public GCControl
{
public:
	GCRadioButton();			/* コンストラクタ 	*/
	virtual ~GCRadioButton();	/* デストラクタ		*/

	/* ボックスサイズ */
	virtual void SetBoxSize( unsigned short usBoxSize );	/* 設定 */
	virtual unsigned short GetBoxSize();					/* 取得 */

	/* ラジオグループ番号 */
	virtual void SetRadioGroup( unsigned short usRadioGroup );
															/* 設定 */
	virtual unsigned short GetRadioGroup();					/* 取得 */

	/* 立体枠リソース	*/
	virtual void SetBorderID( unsigned short usID );		/* 設定 */
	virtual unsigned short GetBorderID();					/* 取得 */

#ifndef __GDELETE_PROP_CAPTION__
	/* キャプション情報 */
	virtual void SetCaption( GCaption *pCaption  );			/* 設定 */
	virtual GCaption *GetCaption();							/* 取得 */

	/* キャプションフォントリソース */
	virtual void SetFontID( unsigned short usID );			/* 設定 */
	virtual unsigned short GetFontID();						/* 取得 */

	/* キャプション文字列リソース */
	virtual void SetStringID( unsigned short usID );		/* 設定 */
	virtual unsigned short GetStringID();					/* 取得 */
#endif//__GDELETE_PROP_CAPTION__

	/* ボックス色 */
	virtual void SetBoxColor( GColor gcColor );				/* 設定 */
	virtual GColor GetBoxColor();							/* 取得 */

#ifndef __GDELETE_PROP_FOCUS__
	/* フォーカス時背景色 */
	virtual void SetFocusColor( GColor gcColor );			/* 設定 */
	virtual GColor GetFocusColor();							/* 取得 */
#endif//__GDELETE_PROP_FOCUS__

#ifndef __GDELETE_PROP_ENABLE__
	/* 無効時文字色 */
	virtual void SetDisableCaptionColor( GColor gcColor );	/* 設定 */
	virtual GColor GetDisableCaptionColor();				/* 取得 */

	/* 無効時ボックス色 */
	virtual void SetDisableBoxColor( GColor gcColor );		/* 設定 */
	virtual GColor GetDisableBoxColor();					/* 取得 */
#endif//__GDELETE_PROP_ENABLE__

#ifndef __GDELETE_PROP_FOCUS__
	/* フォーカス時効果 */
	virtual void SetFocusEffect( unsigned char ucFocusEffect );
															/* 設定 */
	virtual unsigned char GetFocusEffect();					/* 取得 */

#endif//__GDELETE_PROP_FOCUS__
	/* オブジェクト属性関係 */
	virtual short ImportProperty( const GBaseWindowProperty *pImport );
															/* 設定 */
	virtual void ExportProperty( GBaseWindowProperty *pExport );
															/* 取得 */
	/* 描画処理	*/
	void DrawPoint(GCWDC *pDC, GRect *grRect );		/* 中点描画 */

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

	/* 状態関係 */
	virtual void SetStatus( unsigned char ucStatus );		/* 設定 */
	virtual unsigned char GetStatus();						/* 取得 */

#ifndef __GDELETE_PROP_CAPTION__
#ifndef __GDELETE_PROP_SCROLL__
	virtual short IsCaptionOutOfBounds();
	virtual short IsCaptionScrollFinish();
#endif//__GDELETE_PROP_SCROLL__
#endif//__GDELETE_PROP_CAPTION__

#ifndef __GDELETE_PROP_FOCUS__
	virtual void SetFocusStatus( short fStatus );
#endif//__GDELETE_PROP_FOCUS__

	/* 描画処理	*/
	virtual void DrawControl(GCWDC *pDC);

protected:
	unsigned short m_usBoxSize;				/* ボックスの大きさ			*/
	unsigned short m_usRadioGroup;			/* ラジオグループ番号		*/
	unsigned short m_usBorderID;			/* 立体枠リソースID			*/
	unsigned char m_ucStatus;				/* ボタン状態				*/
#ifndef __GDELETE_PROP_FOCUS__
	unsigned char m_ucFocusEffect;			/* フォーカス効果			*/
#endif//__GDELETE_PROP_FOCUS__
#ifndef __GDELETE_PROP_CAPTION__
	unsigned short m_usFontID;				/* フォントリソースID		*/
	unsigned short m_usStringID;			/* 文字列リソースID			*/
	GCaption m_gcCaption;					/* キャプション情報			*/
#endif//__GDELETE_PROP_CAPTION__
	GColor m_gcBoxColor;					/* ボックス塗潰し色			*/
#ifndef __GDELETE_PROP_FOCUS__
	GColor m_gcFocusColor;					/* フォーカス時背景色		*/
#endif//__GDELETE_PROP_FOCUS__
#ifndef __GDELETE_PROP_ENABLE__
	GColor m_gcDisableBoxColor;				/* 無効時背景色				*/
	GColor m_gcDisableCaptionColor;			/* 無効時文字色				*/
#endif//__GDELETE_PROP_ENABLE__


	void GetBoxRect( GCWDC *pDC, GRect *pCheckBoxRect, GRect *grCaptionRect );
											/* 各部品の矩形取得			*/

	GCDefMP()				/* メッセージプロシージャ					*/
	GCDefCBMP()				/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCRADIOBUTTON_HPP_ */
