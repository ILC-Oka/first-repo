#ifndef _GCEFFECTCOLORMODE_HPP_
#define _GCEFFECTCOLORMODE_HPP_
#include "gceffect.hpp"

class GCEffectColorMode : public GCEffect
{
public :
	GCEffectColorMode();			/* コンストラクタ */
	virtual ~GCEffectColorMode();	/* デストラクタ　 */
	virtual short ImportProperty( const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
	virtual short UpdateKeyFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
	virtual short AfterPaint( GCWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest );
	virtual void  Delete();

protected :
	GEffectColorModeProperty *m_pKeyFrame;
	unsigned char m_ucColorMode;				/* カラーモードエフェクトの種別 	*/
	unsigned char m_ucRParam;					/* 赤用パラメータ					*/
	unsigned char m_ucGParam;					/* 緑用パラメータ					*/
	unsigned char m_ucBParam;					/* 青用パラメータ					*/

	GCDefMP()		/* メッセージプロシージャ					*/
	GCDefCBMP()		/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCEFFECTCOLORMODE_HPP_ */
