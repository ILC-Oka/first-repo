#ifndef _GCEFFECTFOCUSSHADE_HPP_
#define _GCEFFECTFOCUSSHADE_HPP_
#include "gceffect.hpp"

class GCEffectFocusShade : public GCEffect
{
public :
	GCEffectFocusShade();			/* コンストラクタ */
	virtual ~GCEffectFocusShade();	/* デストラクタ 　*/
	virtual short ImportProperty( const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
	virtual short UpdateKeyFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
	virtual short UpdateInbetweenFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
	virtual short AfterPaint( GCWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest  );
	virtual void  Delete();

protected :
	GEffectFocusShadeProperty *m_pKeyFrame;
	long m_lWidth;
	long m_lDeltaWidth;

	GCDefMP()		/* メッセージプロシージャ					*/
	GCDefCBMP()		/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCEFFECTFOCUSSHADE_HPP_ */


