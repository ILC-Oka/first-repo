#ifndef _GEFFECTTEXTALPHA_H_
#define _GEFFECTTEXTALPHA_H_
#include "gobject.h"
#include "geffect.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GEffectTextAlpha GEffectTextAlpha;

typedef struct GEffectTextAlpha_VMT{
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
}GEffectTextAlpha_VMT;

GDefClass( GEffectTextAlpha, GEffect )
	GEffectTextAlphaProperty *pKeyFrame;
	long lAlpha;
	long lDeltaAlpha;
GDefEnd

GEffectTextAlpha* GWNewGEffectTextAlpha( void );
const GEffectTextAlpha_VMT *GWGetGEffectTextAlphaVMT( void );
short GWInitGEffectTextAlpha( GEffectTextAlpha* pSelf );
short GEffectTextAlpha_ImportProperty( void *pSelf, const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
short GEffectTextAlpha_UpdateKeyFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex,const  GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
short GEffectTextAlpha_UpdateInbetweenFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
short GEffectTextAlpha_BeforePaint( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest );
short GEffectTextAlpha_AfterPaint( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest );
void GEffectTextAlpha_Delete( void* pSelf );

#define GEffectTextAlpha_MessageProcedure				GEffect_MessageProcedure
#define GEffectTextAlpha_CallBackMessageProcedure		GEffect_CallBackMessageProcedure
/* #define GEffectTextAlpha_ImportProperty					GEffect_ImportProperty */
#define GEffectTextAlpha_Create								GEffect_Create
/* #define GEffectTextAlpha_Delete								GEffect_Delete */
#define GEffectTextAlpha_SetMemorySpace						GEffect_SetMemorySpace
#define GEffectTextAlpha_GetMemorySpace						GEffect_GetMemorySpace
/* #define GEffectTextAlpha_UpdateKeyFrame					GEffect_UpdateKeyFrame */
/* #define GEffectTextAlpha_UpdateInbetweenFrame			GEffect_UpdateInbetweenFrame */
#define GEffectTextAlpha_SetPrevEffect					GEffect_SetPrevEffect
#define GEffectTextAlpha_GetPrevEffect					GEffect_GetPrevEffect
#define GEffectTextAlpha_SetNextEffect					GEffect_SetNextEffect
#define GEffectTextAlpha_GetNextEffect					GEffect_GetNextEffect
#define GEffectTextAlpha_SetEffectBit					GEffect_SetEffectBit
#define GEffectTextAlpha_GetEffectBit					GEffect_GetEffectBit
#define GEffectTextAlpha_AccessObject					GEffect_AccessObject
/* #define GEffectTextAlpha_BeforePaint					GEffect_BeforePaint */
/* #define GEffectTextAlpha_AfterPaint						GEffect_AfterPaint */


#ifdef __cplusplus
};
#endif

#endif /* _GEFFECTTEXTALPHA_H_ */

