#ifndef _GCEFFECTDRAWINGMODE_HPP_
#define _GCEFFECTDRAWINGMODE_HPP_
#include "gceffect.hpp"

class GCEffectDrawingMode : public GCEffect
{
public :
	GCEffectDrawingMode();				/* コンストラクタ */
	virtual ~GCEffectDrawingMode();		/* デストラクタ　 */
	virtual short ImportProperty( const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
	virtual short UpdateKeyFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
	virtual short AfterPaint( GCWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest );
	virtual void  Delete();

protected :
	GEffectDrawingModeProperty *m_pKeyFrame;
	unsigned char m_ucDrawingMode;
	unsigned char m_ucReserve1;
	unsigned char m_ucReserve2;
	unsigned char m_ucReserve3;

	GCDefMP()		/* メッセージプロシージャ					*/
	GCDefCBMP()		/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCEFFECTDRAWINGMODE_HPP_ */
