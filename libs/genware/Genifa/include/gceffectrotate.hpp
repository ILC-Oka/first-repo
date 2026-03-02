#ifndef _GCEFFECTROTATE_HPP_
#define _GCEFFECTROTATE_HPP_
#include "gceffect.hpp"

class GCEffectRotate : public GCEffect
{
public :
	GCEffectRotate();			/* コンストラクタ */
	virtual	~GCEffectRotate();	/* デストラクタ 　*/
	virtual	short ImportProperty( const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
	virtual	short UpdateKeyFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
	virtual	short UpdateInbetweenFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
	virtual	short AfterPaint( GCWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest );
	virtual	void  Delete();

protected :
	GEffectRotateProperty *m_pKeyFrame;
	long m_lAngle;
	long m_lDeltaAngle;
	unsigned char m_ucCenter;

	GCDefMP()		/* メッセージプロシージャ					*/
	GCDefCBMP()		/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCEFFECTROTATE_HPP_ */
