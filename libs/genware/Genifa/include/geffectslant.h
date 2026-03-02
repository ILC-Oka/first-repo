#ifndef _GEFFECTSLANT_H_
#define _GEFFECTSLANT_H_
#include "gobject.h"
#include "geffect.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GEffectSlant GEffectSlant;

typedef struct GEffectSlant_VMT{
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
}GEffectSlant_VMT;

GDefClass( GEffectSlant, GEffect )
	GEffectSlantProperty *pKeyFrame;
	long lHorizontalAngle;
	long lVerticalAngle;
	long lDeltaHorizontalAngle;
	long lDeltaVerticalAngle;
GDefEnd

GEffectSlant* GWNewGEffectSlant( void );
const GEffectSlant_VMT *GWGetGEffectSlantVMT( void );
short GWInitGEffectSlant( GEffectSlant* pSelf );
short GEffectSlant_ImportProperty( void *pSelf, const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
short GEffectSlant_UpdateKeyFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
short GEffectSlant_UpdateInbetweenFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );

short GEffectSlant_AfterPaint( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest );
void GEffectSlant_Delete( void* pSelf );

#define GEffectSlant_MessageProcedure				GEffect_MessageProcedure
#define GEffectSlant_CallBackMessageProcedure		GEffect_CallBackMessageProcedure
/* #define GEffectSlant_ImportProperty					GEffect_ImportProperty */
#define GEffectSlant_Create								GEffect_Create
/* #define GEffectSlant_Delete								GEffect_Delete */
#define GEffectSlant_SetMemorySpace						GEffect_SetMemorySpace
#define GEffectSlant_GetMemorySpace						GEffect_GetMemorySpace
/* #define GEffectSlant_UpdateKeyFrame					GEffect_UpdateKeyFrame */
/* #define GEffectSlant_UpdateInbetweenFrame			GEffect_UpdateInbetweenFrame */
#define GEffectSlant_SetPrevEffect					GEffect_SetPrevEffect
#define GEffectSlant_GetPrevEffect					GEffect_GetPrevEffect
#define GEffectSlant_SetNextEffect					GEffect_SetNextEffect
#define GEffectSlant_GetNextEffect					GEffect_GetNextEffect
#define GEffectSlant_SetEffectBit					GEffect_SetEffectBit
#define GEffectSlant_GetEffectBit					GEffect_GetEffectBit
#define GEffectSlant_AccessObject					GEffect_AccessObject
#define GEffectSlant_BeforePaint						GEffect_BeforePaint
/* #define GEffectSlant_AfterPaint						GEffect_AfterPaint */


#ifdef __cplusplus
};
#endif

#endif /* _GEFFECTSLANT_H_ */

