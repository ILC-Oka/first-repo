#ifndef _GCEFFECTMOVE_HPP_
#define _GCEFFECTMOVE_HPP_
#include "gceffect.hpp"

class GCEffectMove : public GCEffect
{
public :
	GCEffectMove();				/* コンストラクタ */
	virtual ~GCEffectMove();	/* デストラクタ　 */
	virtual short ImportProperty( const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
	virtual short UpdateKeyFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
	virtual short UpdateInbetweenFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
	virtual void  Delete(); 

protected :
	GEffectMoveProperty *m_pKeyFrame;
	long m_lX;
	long m_lY;
	long m_lDeltaX;
	long m_lDeltaY;

	// 加減速対応
	unsigned long m_ulInterpolationArrayIndex;		// 補間配列インデックス
	unsigned long m_ulBoundaryInterval;				// 境界間隔
	long m_lNextBoundary;								// 境界値

	GCDefMP()		/* メッセージプロシージャ					*/
	GCDefCBMP()		/* コールバックメッセージプロシージャ		*/
};

#endif /* _GEFFECTMOVE_HPP_ */
