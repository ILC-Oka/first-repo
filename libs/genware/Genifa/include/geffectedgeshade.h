#ifndef _GEFFECTEDGESHADE_H_
#define _GEFFECTEDGESHADE_H_
#include "gobject.h"
#include "geffect.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GEffectEdgeShade GEffectEdgeShade;

typedef struct GEffectEdgeShade_VMT{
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
}GEffectEdgeShade_VMT;

GDefClass( GEffectEdgeShade, GEffect )
	GEffectEdgeShadeProperty *pKeyFrame;
	long lWidth;
	long lDeltaWidth;
	unsigned char ucDirection;
	unsigned char ucReserve1;
	unsigned char ucReserve2;
	unsigned char ucReserve3;
GDefEnd

GEffectEdgeShade* GWNewGEffectEdgeShade( void );
const GEffectEdgeShade_VMT *GWGetGEffectEdgeShadeVMT( void );
short GWInitGEffectEdgeShade( GEffectEdgeShade* pSelf );
short GEffectEdgeShade_ImportProperty( void *pSelf, const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
short GEffectEdgeShade_UpdateKeyFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
short GEffectEdgeShade_UpdateInbetweenFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );

short GEffectEdgeShade_AfterPaint( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest );

void GEffectEdgeShade_Delete( void* pSelf );

#define GEffectEdgeShade_MessageProcedure				GEffect_MessageProcedure
#define GEffectEdgeShade_CallBackMessageProcedure		GEffect_CallBackMessageProcedure
/* #define GEffectEdgeShade_ImportProperty					GEffect_ImportProperty */
#define GEffectEdgeShade_Create								GEffect_Create
/* #define GEffectEdgeShade_Delete								GEffect_Delete */
#define GEffectEdgeShade_SetMemorySpace						GEffect_SetMemorySpace
#define GEffectEdgeShade_GetMemorySpace						GEffect_GetMemorySpace
/* #define GEffectEdgeShade_UpdateKeyFrame					GEffect_UpdateKeyFrame */
/* #define GEffectEdgeShade_UpdateInbetweenFrame			GEffect_UpdateInbetweenFrame */
#define GEffectEdgeShade_SetPrevEffect					GEffect_SetPrevEffect
#define GEffectEdgeShade_GetPrevEffect					GEffect_GetPrevEffect
#define GEffectEdgeShade_SetNextEffect					GEffect_SetNextEffect
#define GEffectEdgeShade_GetNextEffect					GEffect_GetNextEffect
#define GEffectEdgeShade_SetEffectBit					GEffect_SetEffectBit
#define GEffectEdgeShade_GetEffectBit					GEffect_GetEffectBit
#define GEffectEdgeShade_AccessObject					GEffect_AccessObject
#define GEffectEdgeShade_BeforePaint					GEffect_BeforePaint
/* #define GEffectEdgeShade_AfterPaint						GEffect_AfterPaint */


#ifdef __cplusplus
};
#endif

#endif /* _GEFFECTEDGESHADE_H_ */

