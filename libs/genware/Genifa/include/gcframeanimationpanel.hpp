#ifndef _GCFRAMEANIMATIONPANEL_HPP_
#define _GCFRAMEANIMATIONPANEL_HPP_
#include <genifa.h>
#include <gwin.h>
#include <gcpanel.hpp>
#include <gcframeanimation.hpp>

class GCFrameAnimationPanel : public GCPanel
{
public:
	GCFrameAnimationPanel();				/* コンストラクタ */
	virtual ~GCFrameAnimationPanel();	/* デストラクタ */
	virtual short Create( GCBaseWindow *pParent );
	virtual void DeleteAllChildren();
	virtual void Timer( unsigned short usTimerID );

	virtual void AddFrameAnimation( GCFrameAnimation* pAddFrameAnimation );
	virtual void RemoveFrameAnimation( GCFrameAnimation* pAddFrameAnimation );
	virtual void StartAutoPlayFrameAnimation();
	virtual short StartFrameAnimation();
	virtual short ResetFrameAnimation();
	virtual GCFrameAnimation* FindFrameAnimation( unsigned short usID );
	virtual void DrawChildren( GCWDC *pDC );
	virtual void DeleteChild( GCBaseWindow *pChild );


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

	void SetFrameAnimationSet( const GFrameAnimationSetProperty *pAnimeSet );
	short SelectFrameAnimation( unsigned short usID );
	short ResumeAsyncFrameAnimation( unsigned short usID  );
	short StartAsyncFrameAnimation( unsigned short usID );
	unsigned char GetAsyncAnimationStatus(void);
	void SetAsyncAnimationStatus( unsigned char ucStatus );
	short StopAsyncFrameAnimation( unsigned short usID  );
	short RestartAsyncFrameAnimation( unsigned short usID, unsigned long ulKeyFrame );
	short ResetAsyncFrameAnimation( unsigned short usID  );
	short StopFrameAnimation();
	short ResumeFrameAnimation();
	void Delete();
	unsigned char GetAnimationStatus(){
		return m_ucAnimationStatus;
	}
	unsigned short GetAnimationId(){
		return m_usAnimationID;
	}
	GCFrameAnimation* GetFrameAnimation(){
		return m_pFrameAnimation;
	}

protected:
	unsigned short GetPenSize(GCBaseWindow *pObject);
	void ReflectPenSizeToSrcParam(GBitBltSrc *ptSrcParam, unsigned short usPenSize);

protected:
	GCFrameAnimation *m_pFrameAnimation;
	GFrameAnimationSetProperty *m_pFrameAnimationSet;
	unsigned short m_usAnimationID;
	unsigned char m_ucAnimationStatus;
	unsigned char m_ucIsEnd;
	unsigned char m_ucIsRepeat;
	unsigned char m_ucIsAsync;
	unsigned long m_ulFrameNo;
	unsigned long m_ulRepeatNum;
};

#endif /* _GCFRAMEANIMATIONPANEL_HPP_ */
