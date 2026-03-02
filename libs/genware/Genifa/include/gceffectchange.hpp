#ifndef _GCEFFECTCHANGE_HPP_
#define _GCEFFECTCHANGE_HPP_
#include "gceffect.hpp"

class GCEffectChange : public GCEffect
{
public :
	GCEffectChange();				/* コンストラクタ 	*/
	virtual ~GCEffectChange();		/* デストラクタ		*/
	virtual	short ImportProperty( const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
	virtual	short UpdateKeyFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
	virtual	void  Delete();

protected :
	GEffectChangeProperty *m_pKeyFrame;
	GCDefMP()		/* メッセージプロシージャ					*/
	GCDefCBMP()		/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCEFFECTCHANGE_HPP_ */
