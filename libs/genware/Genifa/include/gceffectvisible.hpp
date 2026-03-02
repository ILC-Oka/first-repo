#ifndef _GCEFFECTVISIBLE_HPP_
#define _GCEFFECTVISIBLE_HPP_
#include "gceffect.hpp"

class GCEffectVisible : public GCEffect
{
public :
	GCEffectVisible();				/* コンストラクタ 	*/
	virtual ~GCEffectVisible();		/* デストラクタ		*/
	virtual	short ImportProperty( const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
	virtual	short UpdateKeyFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
	virtual	void  Delete();

protected :
	GEffectVisibleProperty *m_pKeyFrame;
	GCDefMP()		/* メッセージプロシージャ					*/
	GCDefCBMP()		/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCEFFECTVISIBLE_HPP_ */
