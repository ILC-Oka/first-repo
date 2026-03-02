#ifndef _GCBUTTON_HPP_
#define _GCBUTTON_HPP_
#include "genifa.h"
#include "gwin.h"
#include "string.h"
#include "gccontrol.hpp"

/* ボタンコントロール */
class GCButton : public GCControl
{
public:
	GCButton();				/* コンストラクタ 	*/
	virtual ~GCButton();	/* デストラクタ		*/

	/* 動作 */
	virtual void SetAction( unsigned char ucAction );	/* 設定 */
	virtual unsigned char GetAction();					/* 取得 */

	/* 表示状態 */
	virtual void SetDisplay( unsigned char ucDisplay );	/* 設定 */
	virtual unsigned char GetDisplay();					/* 取得 */

#ifndef __GDELETE_PROP_BORDER__
	/* 立体枠リソース	*/
	virtual void SetBorderID( unsigned short usID );	/* 設定 */
	virtual unsigned short GetBorderID();				/* 取得 */
#endif//__GDELETE_PROP_BORDER__

	/* ON状態デザイン	*/
	virtual void SetOnDesign( GDesign* pDesigne );		/* 設定 */
	virtual GDesign* GetOnDesign();						/* 取得 */

	/* OFF状態デザイン 	*/
	virtual void SetOffDesign( GDesign* pDesigne );		/* 設定 */
	virtual GDesign* GetOffDesign();					/* 取得 */

#ifndef __GDELETE_PROP_FOCUS__
	/* フォーカス状態デザイン	*/
	virtual void SetFocusDesign( GDesign* pDesigne );	/* 設定 */
	virtual GDesign* GetFocusDesign();					/* 取得 */
#endif//__GDELETE_PROP_FOCUS__

#ifndef __GDELETE_PROP_ENABLE__
	/* 無効状態デザイン	*/
	virtual void SetDisableDesign( GDesign* pDesigne );	/* 設定 */
	virtual GDesign* GetDisableDesign();				/* 取得 */
#endif//__GDELETE_PROP_ENABLE__

#ifndef __GDELETE_PROP_CAPTION__
	/* キャプションフォントリソース */
	virtual void SetFontID( unsigned short usID );		/* 設定 */
	virtual unsigned short GetFontID();					/* 取得 */

	/* キャプション文字列リソース */
	virtual void SetStringID( unsigned short usID );	/* 設定 */
	virtual unsigned short GetStringID();				/* 取得 */

	/* キャプション情報 */
	virtual void SetCaption( GCaption *pCaption  );		/* 設定 */
	virtual GCaption *GetCaption();						/* 取得 */
#endif//__GDELETE_PROP_CAPTION__

#ifndef __GDELETE_PROP_FOCUS__
	/* フォーカス時効果 */
	virtual void SetFocusEffect( unsigned char ucFocusEffect );
														/* 設定 */
	virtual unsigned char GetFocusEffect();				/* 取得 */
#endif//__GDELETE_PROP_FOCUS__

	/* オブジェクト属性関係 */
	virtual short ImportProperty( const GBaseWindowProperty *pImport );
														/* 設定 */
	virtual void ExportProperty( GBaseWindowProperty *pExport );
														/* 取得 */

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
	virtual void SetStatus( unsigned char ucStatus );	/* 設定 */
	virtual unsigned char GetStatus();					/* 取得 */

	/* ボタン意匠切換 */
	virtual void SetOmitMode( unsigned char ucMode );

#ifndef __GDELETE_PROP_FOCUS__
	virtual void SetFocusStatus( short fStatus );
#endif//__GDELETE_PROP_FOCUS__

#ifndef __GDELETE_PROP_SCROLL__
	virtual short IsCaptionOutOfBounds();
	virtual short IsCaptionScrollFinish();
#endif//__GDELETE_PROP_SCROLL__

	virtual GImage *SetPictureData( unsigned char ucType, GImage *pPicture );

	/* 描画処理	*/
	virtual void DrawControl(GCWDC *pDC);

	virtual short Create( GCBaseWindow *pParent );
	virtual void SetNoResponseArea(unsigned short usArea, long lLength );
	virtual void GetNoResponseArea(unsigned short usArea, long *lLength );
	virtual short IsMousePointInBounds( GPoint gptPoint );
	virtual short PrePress( unsigned long ulStatus, GPoint gptPoint, long *pReturnValue);

	/* 長押し状態の設定系 */
	virtual void SetPressIntervalEnable( unsigned char ucEnable , unsigned long ulTime );
	virtual void GetPressIntervalEnable( unsigned char *ucEnable , unsigned long *ulTime );
	virtual void SetPressIntervalTime( unsigned long ulTime );
	virtual void GetPressIntervalTime( unsigned long *ulTime );
protected:
	GDesign m_gdOnDesign;			/* ON状態デザイン				*/
	GDesign m_gdOffDesign;			/* OFF状態デザイン				*/
#ifndef __GDELETE_PROP_FOCUS__
	GDesign m_gdFocusDesign;		/* フォーカス状態デザイン		*/
#endif//__GDELETE_PROP_FOCUS__
#ifndef __GDELETE_PROP_ENABLE__
	GDesign m_gdDisableDesign;		/* 無効状態デザイン				*/
#endif//__GDELETE_PROP_ENABLE__
#ifndef __GDELETE_PROP_CAPTION__
	unsigned short m_usFontID;		/* フォントリソースID			*/
	unsigned short m_usStringID;	/* 文字列リソースID				*/
	GCaption m_gcCaption;			/* キャプション情報				*/
#endif//__GDELETE_PROP_CAPTION__
#ifndef __GDELETE_PROP_BORDER__
	unsigned short m_usBorderID;	/* 立体枠リソースID				*/
#endif//__GDELETE_PROP_BORDER__
#ifndef __GDELETE_PROP_FOCUS__
	unsigned char m_ucFocusEffect;	/* フォーカス時効果				*/
#endif//__GDELETE_PROP_FOCUS__

	unsigned char m_ucAction;		/* 動作							*/
	unsigned char m_ucDisplay;		/* 表示							*/
	unsigned char m_ucStatus;		/* ボタン状態					*/
	unsigned char m_ucOmitMode;		/* ボタン意匠切換モード */

	unsigned short m_usNoResponseUp;	/* 不感領域:上 */
	unsigned short m_usNoResponseDown;	/* 不感領域:下 */
	unsigned short m_usNoResponseLeft;	/* 不感領域:左 */
	unsigned short m_usNoResponseRight;	/* 不感領域:右 */
	GImage *m_pPictureData[GBTN_MAX_PICTUREDATA];		/* ピクチャデータ	*/

	unsigned char m_ucPressIntervalEnable;	/* 長押し周期タイマの有効状態(true有効/fale無効) */
	unsigned long m_ulPressIntervalTime;	/* 長押し周期タイマの周期(msec) */
	short CheckBorder();			/* ボタンの枠の状態 			*/
	GDesign* CheckStyle();			/* ボタンデザイン				*/
	short CheckBGEraseStatus( unsigned short usBeforeID, GDesign *pBefore, unsigned short usAfterID, GDesign *pAfter );
	short ConfirmBackDrawing();		/* 背面描画確認処理				*/
	GImage *CheckStylePicture();	/* スタイルのピクチャ取得		*/

	/* 長押し状態の設定系 */
	void SetPressIntervalStatus( unsigned char ucStatus );
	unsigned long GetPressIntervalStatus( void );
	void SetPressStatus( unsigned char ucStatus );
	unsigned long GetPressStatus( void );

	void Timer( unsigned short nTimerID );

	GCDefMP()			/* メッセージプロシージャ					*/
	GCDefCBMP()			/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCBUTTON_HPP_ */
