#ifndef _GCBASICCONTROL_HPP_
#define _GCBASICCONTROL_HPP_
#include "genifa.h"
#include "gwin.h"
#include "string.h"
#include "gccontrol.hpp"

/* 基本コントロール */
class GCBasicControl : public GCControl
{
public:
	GCBasicControl();			/* コンストラクタ 	*/
	virtual ~GCBasicControl();	/* デストラクタ		*/

	/* 初期化/終了処理	*/
	virtual short Create( GCBaseWindow *pParent );
	virtual void Delete();
	
	/* 描画処理	*/
	virtual void OnDraw( GCWDC *pDC );
	
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	/* マウス/タッチ移動イベント */
//	virtual long MouseMove(long ulStatus, GPoint gptPoint );
	virtual long OnMouseMove(long ulStatus, GPoint gptPoint );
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

	/* キーボタンプレス/リリース処理 */
	virtual long KeyPress( unsigned short usKeyCode, 
								unsigned long ulStatus );	/* キープレス 	*/
	virtual void KeyRelease( unsigned short usKeyCode,
								unsigned long ulStatus );	/* キーリリース	*/
	/* フォーカス管理	*/
	virtual void SetFocus();	/* フォーカス設定 	*/
	virtual void KillFocus();	/* フォーカス消滅	*/

	/* タイマ処理 */
	virtual void Timer( unsigned short nTimerID );
	
	/* ユーザ処理 */
	virtual long User( long lLParam, long lUParam );

protected:

	GCDefMP()		/* メッセージプロシージャ					*/
	GCDefCBMP()		/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCBASICCONTROL_HPP_ */
