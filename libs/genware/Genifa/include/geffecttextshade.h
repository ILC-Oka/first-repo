#ifndef _GEFFECTTEXTSHADE_H_
#define _GEFFECTTEXTSHADE_H_
#include "gobject.h"
#include "geffect.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GEffectTextShade GEffectTextShade;

typedef struct GEffectTextShade_VMT{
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
}GEffectTextShade_VMT;

GDefClass( GEffectTextShade, GEffect )
	GEffectTextShadeProperty *pKeyFrame;
	long lWidth;
	long lDeltaWidth;
	unsigned char ucDirection;
	unsigned char ucReserve1;
	unsigned char ucReserve2;
	unsigned char ucReserve3;
	GColor gcShadeColor;
GDefEnd

GEffectTextShade* GWNewGEffectTextShade( void );
const GEffectTextShade_VMT *GWGetGEffectTextShadeVMT( void );
short GWInitGEffectTextShade( GEffectTextShade* pSelf );
short GEffectTextShade_ImportProperty( void *pSelf, const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
short GEffectTextShade_UpdateKeyFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
short GEffectTextShade_UpdateInbetweenFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );


short GEffectTextShade_BeforePaint( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest );
short GEffectTextShade_AfterPaint( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest  );

void GEffectTextShade_Delete( void* pSelf );

#define GEffectTextShade_MessageProcedure				GEffect_MessageProcedure
#define GEffectTextShade_CallBackMessageProcedure		GEffect_CallBackMessageProcedure
/* #define GEffectTextShade_ImportProperty					GEffect_ImportProperty */
#define GEffectTextShade_Create								GEffect_Create
/* #define GEffectTextShade_Delete								GEffect_Delete */
#define GEffectTextShade_SetMemorySpace						GEffect_SetMemorySpace
#define GEffectTextShade_GetMemorySpace						GEffect_GetMemorySpace
/* #define GEffectTextShade_UpdateKeyFrame					GEffect_UpdateKeyFrame */
/* #define GEffectTextShade_UpdateInbetweenFrame			GEffect_UpdateInbetweenFrame */
#define GEffectTextShade_SetPrevEffect					GEffect_SetPrevEffect
#define GEffectTextShade_GetPrevEffect					GEffect_GetPrevEffect
#define GEffectTextShade_SetNextEffect					GEffect_SetNextEffect
#define GEffectTextShade_GetNextEffect					GEffect_GetNextEffect
#define GEffectTextShade_SetEffectBit					GEffect_SetEffectBit
#define GEffectTextShade_GetEffectBit					GEffect_GetEffectBit
#define GEffectTextShade_AccessObject					GEffect_AccessObject
/* #define GEffectTextShade_BeforePaint					GEffect_BeforePaint */
/* #define GEffectTextShade_AfterPaint						GEffect_AfterPaint */


#ifdef __cplusplus
};
#endif

#endif /* _GEFFECTTEXTSHADE_H_ */

