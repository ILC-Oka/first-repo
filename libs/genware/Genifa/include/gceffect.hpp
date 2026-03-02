#ifndef _GCEFFECT_HPP_
#define _GCEFFECT_HPP_
#include "gcbasewindow.hpp"

#define GEFFECT_FIXED_POINT_SHIFT	15

class GCEffect
{
public:
	GCEffect();				/* コンストラクタ */
	virtual ~GCEffect();	/* デストラクタ */

	virtual short ImportProperty( const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
	virtual short Create();
	virtual void Delete(); 
	virtual short UpdateKeyFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
	virtual short UpdateInbetweenFrame(  GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
	virtual void SetPrevEffect( GCEffect* pEffect );
	virtual GCEffect* GetPrevEffect();
	virtual void SetNextEffect(GCEffect* pEffect );
	virtual GCEffect* GetNextEffect();
	virtual void SetEffectBit( unsigned long ulEffectBit );
	virtual unsigned long GetEffectBit();
	virtual void SetMemorySpace( unsigned char ucType, unsigned char ucPlane );
	virtual void GetMemorySpace( unsigned char* ucType, unsigned char* ucPlane );

	/* new/delete */
#ifdef ENABLE_EXCEPTION
	void* operator new( size_t stAllocateBlock  ) throw();
#else
	void* operator new( size_t stAllocateBlock  );
#endif
	void operator delete( void *pvMem ); 
	virtual short BeforePaint( GCWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest );
	virtual short AfterPaint( GCWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest  );

protected:
	GCEffect *m_pPrevEffect;
	GCEffect *m_pNextEffect;

	unsigned long m_ulEffectBit;
	unsigned char m_ucType;
	unsigned char m_ucMemorySpaceType;
	unsigned char m_ucMemorySpacePlane;
	
	GCDefMP()					/* メッセージプロシージャ					*/
	GCDefCBMP()					/* コールバックメッセージプロシージャ		*/
};

#endif /* _GCEFFECT_HPP_ */
