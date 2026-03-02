#ifndef _GCFRAMEANIMATIONFRAME_HPP_
#define _GCFRAMEANIMATIONFRAME_HPP_
#include <genifa.h>
#include <gwin.h>
#include <gcframeanimationpanel.hpp>
#include <gcframeanimation.hpp>

class GCFrameAnimationFrame : public GCFrameAnimationPanel
{
public:
	GCFrameAnimationFrame();				/* コンストラクタ */
	virtual ~GCFrameAnimationFrame();	/* デストラクタ */
	virtual short Create( GCBaseWindow *pParent );
	virtual void Timer( unsigned short usTimerID );

	virtual void AddFrameAnimation( GCFrameAnimation* pAddFrameAnimation );
	virtual void RemoveFrameAnimation( GCFrameAnimation* pAddFrameAnimation );
	virtual GCFrameAnimation* FindFrameAnimation( unsigned short usID );
	virtual void DrawChildren( GCWDC *pDC );
	virtual void DeleteChild( GCBaseWindow *pChild );
	virtual void DeleteAllChildren();
	virtual void AddDirtyRect(	GRect *pRefreshRect, short fErase );


#ifndef _DISABLE_POINTING_DEVICE_
	/* 左マウスボタンプレス処理	*/
	virtual long OnLButtonPress( unsigned long ulStatus, 
											GPoint gptPoint );
										/* クライアント領域プレス			*/
#ifdef _ENABLE_MOUSEMOVE_
	/* マウス/タッチ移動イベント */
	virtual long OnMouseMove( long ulStatus, GPoint gptPoint );
#endif /* _ENABLE_MOUSEMOVE_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

	GCFrameAnimation *m_pFrameAnimation;
protected:
};

#endif /* _GCFRAMEANIMATIONFRAME_HPP_ */
