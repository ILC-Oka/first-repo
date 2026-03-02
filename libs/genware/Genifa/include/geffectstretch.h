#ifndef _GEFFECTSTRETCH_H_
#define _GEFFECTSTRETCH_H_
#include "gobject.h"
#include "geffect.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GEffectStretch GEffectStretch;

typedef struct GEffectStretch_VMT{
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
}GEffectStretch_VMT;

GDefClass( GEffectStretch, GEffect )
	GEffectStretchProperty *pKeyFrame;
	long lWidth;						/*  ïù */
	long lHeight;						/*  çÇÇ≥ */
	long lDeltaWidth;
	long lDeltaHeight;
	GRect grBeforeBounds;
	unsigned char ucInitial;	
	char cFitting;
	GRect grBounds;
	GRect grOldBounds;
GDefEnd

GEffectStretch* GWNewGEffectStretch( void );
const GEffectStretch_VMT *GWGetGEffectStretchVMT( void );
short GWInitGEffectStretch( GEffectStretch* pSelf );
short GEffectStretch_ImportProperty( void *pSelf, const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
short GEffectStretch_UpdateKeyFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
short GEffectStretch_UpdateInbetweenFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
short GEffectStretch_AfterPaint( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest );
void GEffectStretch_Delete( void* pSelf );

#define GEffectStretch_MessageProcedure				GEffect_MessageProcedure
#define GEffectStretch_CallBackMessageProcedure		GEffect_CallBackMessageProcedure
/* #define GEffectStretch_ImportProperty					GEffect_ImportProperty */
#define GEffectStretch_Create							GEffect_Create
/* #define GEffectStretch_Delete							GEffect_Delete */
#define GEffectStretch_SetMemorySpace						GEffect_SetMemorySpace
#define GEffectStretch_GetMemorySpace						GEffect_GetMemorySpace
/* #define GEffectStretch_UpdateKeyFrame					GEffect_UpdateKeyFrame */
/* #define GEffectStretch_UpdateInbetweenFrame			GEffect_UpdateInbetweenFrame */
#define GEffectStretch_SetPrevEffect					GEffect_SetPrevEffect
#define GEffectStretch_GetPrevEffect					GEffect_GetPrevEffect
#define GEffectStretch_SetNextEffect					GEffect_SetNextEffect
#define GEffectStretch_GetNextEffect					GEffect_GetNextEffect
#define GEffectStretch_SetEffectBit					GEffect_SetEffectBit
#define GEffectStretch_GetEffectBit					GEffect_GetEffectBit
#define GEffectStretch_AccessObject					GEffect_AccessObject
#define GEffectStretch_BeforePaint					GEffect_BeforePaint
/* #define GEffectStretch_AfterPaint					GEffect_AfterPaint */


#ifdef __cplusplus
};
#endif

#endif /* _GEFFECTSTRETCH_H_ */

