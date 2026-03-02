#ifndef _GCEFFECTALPHAGRADATION_HPP_
#define _GCEFFECTALPHAGRADATION_HPP_
#include "gceffect.hpp"

class GCEffectAlphaGradation : public GCEffect
{
public :
	GCEffectAlphaGradation();			/* コンストラクタ */
	virtual	~GCEffectAlphaGradation();	/* デストラクタ 　*/
	virtual	short ImportProperty( const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
	virtual	short UpdateKeyFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
	virtual	short AfterPaint( GCWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest );
	virtual	void  Delete();

protected :
	GEffectAlphaGradationProperty *m_pKeyFrame;
	unsigned char m_ucType;				/* 透明グラデーションエフェクトの種類		*/
	unsigned char m_ucStartAlpha;			/* 透明グラデーションエフェクトの始点α値	*/
	unsigned char m_ucEndAlpha;			/* 透明グラデーションエフェクトの終点α値	*/

	GCDefMP()		/* メッセージプロシージャ					*/
	GCDefCBMP()		/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCEFFECTALPHAGRADATION_HPP_ */


