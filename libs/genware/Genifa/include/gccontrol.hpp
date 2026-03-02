#ifndef _GCCONTROL_HPP_
#define _GCCONTROL_HPP_
#include "genifa.h"
#include "gwin.h"
#include "string.h"
#include "gcblink.h"
#include "gcbasewindow.hpp"

/* すべてのウィンドウ・コントロールのスーパークラス */
class GCControl : public GCBaseWindow
{
public:
	GCControl();
	virtual ~GCControl();

	/* 初期化/終了処理	*/
	virtual short Create( GCBaseWindow *pParent );
	virtual void Delete();
	
	/* オブジェクト属性関係 */
	virtual short ImportProperty( const GBaseWindowProperty *pProperty );

	virtual void ExportProperty( GBaseWindowProperty *pProperty );

	/* 描画処理	*/
	virtual void OnDraw( GCWDC *pDC );
	
	/* 再描画領域登録					*/
	virtual void AddRefreshRect( GRect *pRefreshRect, short fErase );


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

	/* キーボタンプレス/リリース処理 */
/*
 *	virtual void KeyPress( unsigned short usKeyCode, 
 *											unsigned long ulStatus );
 */
	virtual long KeyPress( unsigned short usKeyCode, 
											unsigned long ulStatus );
	virtual void KeyRelease( unsigned short usKeyCode,
											unsigned long ulStatus );
	/* フォーカス管理	*/
	virtual void SetFocus();
	virtual void KillFocus();

	/* タイマ処理 */
	virtual void Timer( unsigned short nTimerID );
	
	/* ユーザ処理 */
	virtual long User( long lLParam, long lUParam );

	virtual void SetPrevBlinkControl( GCControl *pvPrev );
	virtual GCControl* GetPrevBlinkControl();

	virtual void SetNextBlinkControl( GCControl *pvPrev );
	virtual GCControl* GetNextBlinkControl();

	virtual void SetBlinkStatus( unsigned char ucBlinkStatus );
	virtual unsigned char GetBlinkStatus();

	virtual void SetBlinkType( unsigned char ucBlinkType );
	virtual unsigned char GetBlinkType();

	virtual void SetBlinkEnableStatus( unsigned char ucEnable ); 
	virtual unsigned char GetBlinkEnableStatus();

	virtual void StartCaptionBlink();
	virtual void StopCaptionBlink();

	virtual void SetPrevScrollControl( GCControl *pvPrev );
	virtual GCControl* GetPrevScrollControl();

	virtual void SetNextScrollControl( GCControl *pvPrev );
	virtual GCControl* GetNextScrollControl();

	virtual void SetCaptionScrollEnable( unsigned char ucEnable );
	virtual unsigned char GetCaptionScrollEnable();

	virtual void StartCaptionScroll();
	virtual void StopCaptionScroll();
	virtual void PauseCaptionScroll();
	virtual void RestartCaptionScroll();

	virtual void SetCaptionScrollStatus( unsigned char ucStatus );
	virtual unsigned char GetCaptionScrollStatus();
	
	virtual short IsCaptionOutOfBounds();
	
	virtual void SetCaptionScrollDelayTime( unsigned long lTime );
	virtual unsigned long GetCaptionScrollDelayTime();
	
	virtual void SetCaptionScrollRefreshTime( unsigned long lTime );
	virtual unsigned long GetCaptionScrollRefreshTime();
	
	virtual void SetCaptionScrollMovementValue( unsigned short usMovementValue );
	virtual unsigned short  GetCaptionScrollMovementValue();
	
	virtual void SetCaptionScrollStartPosition( unsigned char ucStartPosition );
	virtual unsigned char GetCaptionScrollStartPosition();
	
	virtual void SetCaptionScrollPosition( long lPosition );
	virtual long GetCaptionScrollPosition();
	
	virtual void UpdateScroll();
	virtual short IsCaptionScrollFinish();

	/* コールバック処理 */
	virtual long CallBackMessage( unsigned short usMessage, long lLParam, long lUParam );

	/* 描画処理	*/
	virtual void DrawControl(GCWDC *pDC);

#if		(_USE_OUTPUT_SELECT_ != 0)
	virtual short SetOutputSelect( short nOutput, short nEnable );
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

protected:
#if		(_USE_OUTPUT_SELECT_ != 0)
	unsigned short m_usOutputSelect;		/* 出力先選択		*/
											/*	0x0001:出力①	*/
											/*	0x0002:出力②	*/
											/*	0x0004:出力③	*/
											/*	:				*/
#endif/*((_USE_OUTPUT_SELECT_ != 0)*/
	GCaptionBlink	m_gcbBlink;
	GCaptionScroll	m_gcsScroll;

	GCDefMP()
	GCDefCBMP()
};

#endif /* _GCCONTROL_HPP_ */
