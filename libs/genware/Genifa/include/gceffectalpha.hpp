#ifndef _GCEFFECTALPHA_HPP_
#define _GCEFFECTALPHA_HPP_
#include "gceffect.hpp"

class GCEffectAlpha : public GCEffect
{
public :
	GCEffectAlpha();			/* コンストラクタ */
	virtual ~GCEffectAlpha();	/* デストラクタ 　*/
	virtual short ImportProperty( const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
	virtual short UpdateKeyFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
	virtual short UpdateInbetweenFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
	virtual short AfterPaint( GCWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest  );
	virtual void  Delete();

protected :
	GEffectAlphaProperty *m_pKeyFrame;
	long m_lAlpha;
	long m_lDeltaAlpha;

	GCDefMP()		/* メッセージプロシージャ					*/
	GCDefCBMP()		/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCEFFECTALPHA_HPP_ */
