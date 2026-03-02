#ifndef _GEFFECT_H_
#define _GEFFECT_H_
#include "gobject.h"
#include "gbasewindow.h"

#ifdef __cplusplus
extern "C" {
#endif

#define GEFFECT_FIXED_POINT_SHIFT	15

typedef struct GEffect GEffect;

typedef struct GEffect_VMT{
	long (*MessageProcedure)( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
	long (*CallBackMessageProcedure)( void* pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );

	short (*ImportProperty)( void *pSelf, const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
	short (*Create)( void *pSelf ); 
	void (*Delete)( void *pSelf ); 
	void (*SetMemorySpace)( void *pSelf, unsigned char ucType, unsigned char ucPlane );
	void (*GetMemorySpace)( void *pSelf, unsigned char* ucType, unsigned char* ucPlane );
	short (*UpdateKeyFrame)( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
	short (*UpdateInbetweenFrame)( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
	void (*SetPrevEffect)( void *pSelf, GEffect* pEffect );
	GEffect* (*GetPrevEffect)( void *pSelf );
	void (*SetNextEffect)( void *pSelf, GEffect* pEffect );
	GEffect* (*GetNextEffect)( void *pSelf );
	void (*SetEffectBit)( void* pSelf, unsigned long ulEffectBit );
	unsigned long (*GetEffectBit)( void* pSelf );
	short (*AccessObject)( void *pSelf, GBaseWindow *pObj );
	short (*BeforePaint)( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest );
	short (*AfterPaint)( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest  );
}GEffect_VMT;

GDefClass( GEffect, GObject )
	GEffect *pPrevEffect;
	GEffect *pNextEffect;
	unsigned long ulEffectBit;
	unsigned char ucType;
	unsigned char ucMemorySpaceType;
	unsigned char ucMemorySpacePlane;
GDefEnd

const GEffect_VMT *GWGetGEffectVMT( void );
short GWInitGEffect( GEffect* pSelf );
short GEffect_ImportProperty( void *pSelf, const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
short GEffect_Create( void *pSelf ); 
void GEffect_Delete( void *pSelf ); 
short GEffect_UpdateKeyFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
short GEffect_UpdateInbetweenFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
void GEffect_SetPrevEffect( void *pSelf, GEffect* pEffect );
GEffect* GEffect_GetPrevEffect( void *pSelf );
void GEffect_SetNextEffect( void *pSelf, GEffect* pEffect );
GEffect* GEffect_GetNextEffect( void *pSelf );
void GEffect_SetEffectBit( void* pSelf, unsigned long ulEffectBit );
unsigned long GEffect_GetEffectBit( void* pSelf );
void GEffect_SetMemorySpace( void *pSelf, unsigned char ucType, unsigned char ucPlane );
void GEffect_GetMemorySpace( void *pSelf, unsigned char* ucType, unsigned char* ucPlane );
short GEffect_AccessObject( void *pSelf, GBaseWindow *pObj );
short GEffect_BeforePaint( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest );
short GEffect_AfterPaint( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest  );

#define GEffect_MessageProcedure				GObject_MessageProcedure
#define GEffect_CallBackMessageProcedure		GObject_CallBackMessageProcedure


#ifdef __cplusplus
};
#endif

#endif /* _GEFFECT_H_ */

