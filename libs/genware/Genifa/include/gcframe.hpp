#ifndef _GCFRAME_HPP_
#define _GCFRAME_HPP_
#include "genifa.h"
#include "gwin.h"
#include "gcpanel.hpp"

/* フレームオブジェクト */
class GCFrame : public GCPanel
{
public:
	GCFrame();			/* コンストラクタ	*/
	virtual ~GCFrame();	/* デストラクタ		*/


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
#ifdef _ENABLE_RBUTTON_
	/* 右マウスボタンプレス処理	*/
	virtual long OnRButtonPress(  unsigned long ulStatus, 
											GPoint gptPoint );
										/* クライアント領域プレス			*/
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

	virtual void AddDirtyRect(	GRect *pRefreshRect, short fErase );
protected:

	GCDefMP()					/* メッセージプロシージャ					*/
	GCDefCBMP()					/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCFRAME_HPP_ */
