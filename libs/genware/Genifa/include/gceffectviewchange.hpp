#ifndef _GCEFFECTVIEWCHANGE_HPP_
#define _GCEFFECTVIEWCHANGE_HPP_
#include "gceffect.hpp"

class GCEffectViewChange : public GCEffect
{
public :
	GCEffectViewChange();			/* コンストラクタ */
	virtual ~GCEffectViewChange();	/* デストラクタ 　*/
	virtual short ImportProperty( const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
	virtual short UpdateKeyFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
	virtual short UpdateInbetweenFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
	virtual short AfterPaint( GCWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest );
	virtual void  Delete();

protected:
	GEffectViewChangeProperty *m_pKeyFrame;
	long m_lX;
	long m_lY;
	long m_lWidth;						// 幅
	long m_lHeight;						// 高さ
	long m_lDeltaX;
	long m_lDeltaY;
	long m_lDeltaWidth;
	long m_lDeltaHeight;
	GRect m_grBeforeBounds;
	unsigned char m_ucInitial;

	GCDefMP()		/* メッセージプロシージャ					*/
	GCDefCBMP()		/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCEFFECTVIEWCHANGE_HPP_ */

