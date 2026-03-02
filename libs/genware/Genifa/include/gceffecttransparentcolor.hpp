#ifndef _GCEFFECTTRANSPARENTCOLOR_HPP_
#define _GCEFFECTTRANSPARENTCOLOR_HPP_
#include "gceffect.hpp"

class GCEffectTransparentColor : public GCEffect
{
public :
	GCEffectTransparentColor();				/* コンストラクタ */
	virtual ~GCEffectTransparentColor();	/* デストラクタ 　*/
	virtual short ImportProperty( const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
	virtual short UpdateKeyFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
	virtual short AfterPaint( GCWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest );
	virtual void  Delete();

protected :
	GEffectTransparentColorProperty *m_pKeyFrame;
	GColor m_gcTransparentColor;				/* カラーモードエフェクトの種別 	*/

	GCDefMP()		/* メッセージプロシージャ					*/
	GCDefCBMP()		/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCEFFECTTRANSPARENTCOLOR_HPP_ */

