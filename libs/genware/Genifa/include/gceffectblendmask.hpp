#ifndef _GCEFFECTBLENDMASK_HPP_
#define _GCEFFECTBLENDMASK_HPP_
#include "gceffect.hpp"

class GCEffectBlendMask : public GCEffect
{
public :
	GCEffectBlendMask();			/* コンストラクタ */
	virtual ~GCEffectBlendMask();	/* デストラクタ　 */
	virtual short ImportProperty( const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
	virtual short UpdateKeyFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
	virtual short UpdateInbetweenFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
	virtual short AfterPaint( GCWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest );
	virtual void  Delete();

protected :
	GEffectBlendMaskProperty *m_pKeyFrame;
	long m_lOffsetX;						/* X座標オフセット					*/
	long m_lOffsetY;						/* Y座標オフセット					*/
	long m_lWidth;						/* マスクの表示幅					*/
	long m_lHeight;						/* マスクの表示高さ					*/
	long m_lDeltaOffsetX;					/* X座標オフセット					*/
	long m_lDeltaOffsetY;					/* Y座標オフセット					*/
	long m_lDeltaWidth;					/* マスクの表示幅					*/
	long m_lDeltaHeight;					/* マスクの表示高さ					*/
	unsigned char *m_pcMaskPattern;		/* マスクパターンのバッファアドレス  */
	unsigned short m_usMaskID;			/* ブレンドマスクID					*/
	unsigned char m_ucOutOfBoundsEffect;	/* マスク領域外の表示状態			*/
	unsigned char m_ucReserve1;			/* 予約領域1						*/

	GCDefMP()		/* メッセージプロシージャ					*/
	GCDefCBMP()		/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCEFFECTBLENDMASK_HPP_ */
