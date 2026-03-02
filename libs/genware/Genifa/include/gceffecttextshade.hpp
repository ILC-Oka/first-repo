#ifndef _GCEFFECTTEXTSHADE_HPP_
#define _GCEFFECTTEXTSHADE_HPP_
#include "gceffect.hpp"

class GCEffectTextShade : public GCEffect
{
public :
	GCEffectTextShade();			/* コンストラクタ */
	virtual ~GCEffectTextShade();	/* デストラクタ　 */
	virtual short ImportProperty( const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
	virtual short UpdateKeyFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
	virtual short UpdateInbetweenFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
	virtual short BeforePaint( GCWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest );
	virtual short AfterPaint( GCWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest  );
	virtual void  Delete();

protected :
	GEffectTextShadeProperty *m_pKeyFrame;
	long m_lWidth;
	long m_lDeltaWidth;
	unsigned char m_ucDirection;
	unsigned char m_ucReserve1;
	unsigned char m_ucReserve2;
	unsigned char m_ucReserve3;
	GColor m_gcShadeColor;

	GCDefMP()		/* メッセージプロシージャ					*/
	GCDefCBMP()		/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCEFFECTTEXTSHADE_HPP_ */

