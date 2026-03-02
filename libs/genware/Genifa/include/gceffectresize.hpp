#ifndef _GCEFFECTRESIZE_HPP_
#define _GCEFFECTRESIZE_HPP_
#include "gceffect.hpp"

class GCEffectResize : public GCEffect
{
public :
	GCEffectResize();				/* コンストラクタ 	*/
	virtual ~GCEffectResize();		/* デストラクタ		*/
	virtual	short ImportProperty( const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
	virtual	short UpdateKeyFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
	virtual	void  Delete();

protected :
	GEffectResizeProperty *m_pKeyFrame;
	long m_lW;
	long m_lH;
	GCDefMP()		/* メッセージプロシージャ					*/
	GCDefCBMP()		/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCEFFECTRESIZE_HPP_ */
