#ifndef _GCEFFECTSTRETCH_HPP_
#define _GCEFFECTSTRETCH_HPP_
#include "gceffect.hpp"
#include <gcframeanimation.hpp>

class GCEffectStretch : public GCEffect
{
public :
	GCEffectStretch();				/* コンストラクタ */
	virtual ~GCEffectStretch();	/* デストラクタ　 */
	virtual short ImportProperty( const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
	virtual short UpdateKeyFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
	virtual short UpdateInbetweenFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
	virtual short AfterPaint( GCWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest );
	virtual void  Delete();

protected :
	GEffectStretchProperty *m_pKeyFrame;
	long m_lWidth;						// 幅
	long m_lHeight;						// 高さ
	long m_lDeltaWidth;
	long m_lDeltaHeight;
	GRect m_grBeforeBounds;
	unsigned char m_ucInitial;	

	char m_ucFitting;
	GRect m_grBounds;
	GRect m_grOldBounds; 


	GCDefMP()		/* メッセージプロシージャ					*/
	GCDefCBMP()		/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCEFFECTSTRETCH_HPP_ */

