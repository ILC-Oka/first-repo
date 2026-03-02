#ifndef _GEFFECTALPHA_H_
#define _GEFFECTALPHA_H_
#include "gobject.h"
#include "geffect.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GEffectAlpha GEffectAlpha;

typedef struct GEffectAlpha_VMT{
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
}GEffectAlpha_VMT;

GDefClass( GEffectAlpha, GEffect )
	GEffectAlphaProperty *pKeyFrame;
	long lAlpha;
	long lDeltaAlpha;
GDefEnd

GEffectAlpha* GWNewGEffectAlpha( void );
const GEffectAlpha_VMT *GWGetGEffectAlphaVMT( void );
short GWInitGEffectAlpha( GEffectAlpha* pSelf );
short GEffectAlpha_ImportProperty( void *pSelf, const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
short GEffectAlpha_UpdateKeyFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
short GEffectAlpha_UpdateInbetweenFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );

/* 	short GEffectAlpha_BeforePaint( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest ); */
	short GEffectAlpha_AfterPaint( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest  );

void GEffectAlpha_Delete( void* pSelf );


#define GEffectAlpha_MessageProcedure				GEffect_MessageProcedure
#define GEffectAlpha_CallBackMessageProcedure		GEffect_CallBackMessageProcedure
/* #define GEffectAlpha_ImportProperty					GEffect_ImportProperty */
#define GEffectAlpha_Create								GEffect_Create
/* #define GEffectAlpha_Delete								GEffect_Delete */
#define GEffectAlpha_SetMemorySpace						GEffect_SetMemorySpace
#define GEffectAlpha_GetMemorySpace						GEffect_GetMemorySpace
/* #define GEffectAlpha_UpdateKeyFrame					GEffect_UpdateKeyFrame */
/* #define GEffectAlpha_UpdateInbetweenFrame			GEffect_UpdateInbetweenFrame */
#define GEffectAlpha_SetPrevEffect					GEffect_SetPrevEffect
#define GEffectAlpha_GetPrevEffect					GEffect_GetPrevEffect
#define GEffectAlpha_SetNextEffect					GEffect_SetNextEffect
#define GEffectAlpha_GetNextEffect					GEffect_GetNextEffect
#define GEffectAlpha_SetEffectBit					GEffect_SetEffectBit
#define GEffectAlpha_GetEffectBit					GEffect_GetEffectBit
#define GEffectAlpha_AccessObject					GEffect_AccessObject
#define GEffectAlpha_BeforePaint					GEffect_BeforePaint
/* #define GEffectAlpha_AfterPaint						GEffect_AfterPaint */


#ifdef __cplusplus
};
#endif

#endif /* _GEFFECTALPHA_H_ */

