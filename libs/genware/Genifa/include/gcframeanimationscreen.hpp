#ifndef _GCFRAMEANIMATIONSCREEN_HPP_
#define _GCFRAMEANIMATIONSCREEN_HPP_
#include <genifa.h>
#include <gwin.h>
#include <gcscreen.hpp>
#include <gevent.h>
#include <gcpanel.hpp>
#include <gceffect.hpp>
#include <gcframeanimationframe.hpp>

#define GCDefCreateEffectInstanceClass( type, effectbit, classname )\
	case type:\
		{\
			classname *pInstance = new classname();\
			if( pInstance == NULL ) return NULL;\
			pInstance->SetMemorySpace( ucMemorySpaceType, ucMemorySpacePlane );\
			pInstance->SetEffectBit( effectbit );\
			pInstance->ImportProperty( (GEffectProperty*)pProperty, ulKeyFrameNum, pKeyFrame );\
			return pInstance;\
		}\

#define GCDefCreateFrameAnimationInstanceClass( type, effectbit, classname )\
	case type:\
		{\
			classname *pInstance = new classname();\
			if( pInstance == NULL ) return NULL;\
			pInstance->SetMemorySpace( ucMemorySpaceType, ucMemorySpacePlane );\
			pInstance->ImportProperty( (GFrameAnimationProperty*)pProperty );\
			return pInstance;\
		}\

#define GCClassCreateFrameAnimationInstance( classname )\
void *classname::CreateFrameAnimationInstance(	unsigned short usType,\
											void *pProperty,\
											unsigned long ulKeyFrameNum,\
											GKeyFrameProperty *pKeyFrame,\
											unsigned char ucMemorySpaceType,\
											unsigned char ucMemorySpacePlane )\
{\
	GCWGetScreen()->SetMemorySpace( ucMemorySpaceType,ucMemorySpacePlane );\
	switch(usType){\

#define GCEndClassCreateFrameAnimationInstance()\
		case GEFFECT_TYPE_DUMMY:\
		default:\
			break;\
	}\
	return NULL;\
}\

class GCFrameAnimationScreen : public GCScreen
{
public:
	GCFrameAnimationScreen();			/* コンストラクタ */
	virtual ~GCFrameAnimationScreen();	/* デストラクタ */
	virtual long MessageProcedure( unsigned short usMessage, long lLParam, long lUParam );
	virtual void* CreateFrameAnimationInstance( unsigned short usType, void *pProperty, unsigned long ulKeyFrameNum, GKeyFrameProperty *pKeyFrame, unsigned char ucMemorySpaceType, unsigned char ucMemorySpacePlane  );
	virtual void Timer( unsigned short nTimerID );
	virtual short ImportProperty( const GBaseWindowProperty *pImport );
	virtual short Create( GCBaseWindow *pParent );
	virtual void SetFPS( unsigned char ucFPS );
	virtual unsigned char GetFPS();
	virtual void SetPriority( unsigned char ucPriority );
	virtual unsigned char GetPriority();
	virtual GCFrame *GetFrame();
	long LButtonPress( unsigned long ulStatus, GPoint gptPoint );
	long LButtonPressFrame( unsigned long ulStatus, GPoint gptPoint );
	long OnLButtonPress( unsigned long ulStatus, GPoint gptPoint );
	void DrawFrame( GCWDC *pDC );
	short AddWindow( GCWindow *pWindow );

	HGDRAW m_hVDraw;						/* 仮想VRAM用描画ハンドル					*/
	GCWDC *m_pVDC;							/* 仮想VRAM用描画コンテキスト				*/
	HGVRAM m_hVVram;						/* 仮想VRAMハンドル						*/
	HGDRAW m_hVWDraw;						/* 仮想VRAM用描画ハンドル					*/
	GCWDC *m_pVWDC;							/* 仮想VRAM用描画コンテキスト				*/
	HGVRAM m_hVWVram;						/* 仮想VRAMハンドル							*/

	unsigned long m_ulFrameAnimationNum;	/* 動作中のフレームアニメーションの数		*/
	long m_lFrameAnimationInterval;		/* フレームアニメーション更新間隔			*/
	GSystemTime m_stPrevUpdateTime;		/* 前回更新時間							*/
	unsigned char m_ucFPS;				/* フレームアニメーション更新フレーム/1秒	*/
	unsigned char m_ucPriority;			/* 時間優先／コマ数優先識別					*/
	unsigned char m_ucReserved1;
	unsigned char m_ucReserved2;
	unsigned char m_ucReserved3;
	GCFrameAnimationFrame m_gfafFrame;	/* フレームアニメーション対応フレーム		*/
protected:
};

#endif /* _GCFRAMEANIMATIONSCREEN_HPP_ */
