#ifndef _GEFFECTFOCUSSHADE_H_
#define _GEFFECTFOCUSSHADE_H_
#include "gobject.h"
#include "geffect.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GEffectFocusShade GEffectFocusShade;

typedef struct GEffectFocusShade_VMT{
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
}GEffectFocusShade_VMT;

GDefClass( GEffectFocusShade, GEffect )
	GEffectFocusShadeProperty *pKeyFrame;
	long lWidth;
	long lDeltaWidth;
GDefEnd

GEffectFocusShade* GWNewGEffectFocusShade( void );
const GEffectFocusShade_VMT *GWGetGEffectFocusShadeVMT( void );
short GWInitGEffectFocusShade( GEffectFocusShade* pSelf );
short GEffectFocusShade_ImportProperty( void *pSelf, const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
short GEffectFocusShade_UpdateKeyFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
short GEffectFocusShade_UpdateInbetweenFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );

short GEffectFocusShade_AfterPaint( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest  );

void GEffectFocusShade_Delete( void* pSelf );

#define GEffectFocusShade_MessageProcedure				GEffect_MessageProcedure
#define GEffectFocusShade_CallBackMessageProcedure		GEffect_CallBackMessageProcedure
/* #define GEffectFocusShade_ImportProperty					GEffect_ImportProperty */
#define GEffectFocusShade_Create								GEffect_Create
/* #define GEffectFocusShade_Delete								GEffect_Delete */
#define GEffectFocusShade_SetMemorySpace						GEffect_SetMemorySpace
#define GEffectFocusShade_GetMemorySpace						GEffect_GetMemorySpace
/* #define GEffectFocusShade_UpdateKeyFrame					GEffect_UpdateKeyFrame */
/* #define GEffectFocusShade_UpdateInbetweenFrame			GEffect_UpdateInbetweenFrame */
#define GEffectFocusShade_SetPrevEffect					GEffect_SetPrevEffect
#define GEffectFocusShade_GetPrevEffect					GEffect_GetPrevEffect
#define GEffectFocusShade_SetNextEffect					GEffect_SetNextEffect
#define GEffectFocusShade_GetNextEffect					GEffect_GetNextEffect
#define GEffectFocusShade_SetEffectBit					GEffect_SetEffectBit
#define GEffectFocusShade_GetEffectBit					GEffect_GetEffectBit
#define GEffectFocusShade_AccessObject					GEffect_AccessObject
#define GEffectFocusShade_BeforePaint					GEffect_BeforePaint
/* #define GEffectFocusShade_AfterPaint						GEffect_AfterPaint */


#ifdef __cplusplus
};
#endif

#endif /* _GEFFECTFOCUSSHADE_H_ */

