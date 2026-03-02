#ifndef _GEFFECTROTATE_H_
#define _GEFFECTROTATE_H_
#include "gobject.h"
#include "geffect.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GEffectRotate GEffectRotate;

typedef struct GEffectRotate_VMT{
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
}GEffectRotate_VMT;

GDefClass( GEffectRotate, GEffect )
	GEffectRotateProperty *pKeyFrame;
	long lAngle;
	long lDeltaAngle;
	unsigned char ucCenter;
GDefEnd

GEffectRotate* GWNewGEffectRotate( void );
const GEffectRotate_VMT *GWGetGEffectRotateVMT( void );
short GWInitGEffectRotate( GEffectRotate* pSelf );
short GEffectRotate_ImportProperty( void *pSelf, const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
short GEffectRotate_UpdateKeyFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
short GEffectRotate_UpdateInbetweenFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );

short GEffectRotate_AfterPaint( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest );

void GEffectRotate_Delete( void* pSelf );

#define GEffectRotate_MessageProcedure				GEffect_MessageProcedure
#define GEffectRotate_CallBackMessageProcedure		GEffect_CallBackMessageProcedure
/* #define GEffectRotate_ImportProperty					GEffect_ImportProperty */
#define GEffectRotate_Create								GEffect_Create
/* #define GEffectRotate_Delete								GEffect_Delete */
#define GEffectRotate_SetMemorySpace						GEffect_SetMemorySpace
#define GEffectRotate_GetMemorySpace						GEffect_GetMemorySpace
/* #define GEffectRotate_UpdateKeyFrame					GEffect_UpdateKeyFrame */
/* #define GEffectRotate_UpdateInbetweenFrame			GEffect_UpdateInbetweenFrame */
#define GEffectRotate_SetPrevEffect					GEffect_SetPrevEffect
#define GEffectRotate_GetPrevEffect					GEffect_GetPrevEffect
#define GEffectRotate_SetNextEffect					GEffect_SetNextEffect
#define GEffectRotate_GetNextEffect					GEffect_GetNextEffect
#define GEffectRotate_SetEffectBit					GEffect_SetEffectBit
#define GEffectRotate_GetEffectBit					GEffect_GetEffectBit
#define GEffectRotate_AccessObject					GEffect_AccessObject
#define GEffectRotate_BeforePaint						GEffect_BeforePaint
/* #define GEffectRotate_AfterPaint						GEffect_AfterPaint */


#ifdef __cplusplus
};
#endif

#endif /* _GEFFECTROTATE_H_ */

