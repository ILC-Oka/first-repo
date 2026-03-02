#ifndef _GCEFFECTSLANT_HPP_
#define _GCEFFECTSLANT_HPP_
#include "gceffect.hpp"

class GCEffectSlant : public GCEffect
{
public :
	GCEffectSlant();
	virtual ~GCEffectSlant();
	virtual short ImportProperty( const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
	virtual short UpdateKeyFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
	virtual short UpdateInbetweenFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
	virtual short AfterPaint( GCWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest );
	virtual void  Delete();

protected :
	GEffectSlantProperty *m_pKeyFrame;
	long m_lHorizontalAngle;
	long m_lVerticalAngle;
	long m_lDeltaHorizontalAngle;
	long m_lDeltaVerticalAngle;

	GCDefMP()		/* メッセージプロシージャ					*/
	GCDefCBMP()		/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCEFFECTSLANT_HPP_ */

