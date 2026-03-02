#ifndef _GEFFECTDRAWINGMODE_H_
#define _GEFFECTDRAWINGMODE_H_
#include "gobject.h"
#include "geffect.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GEffectDrawingMode GEffectDrawingMode;

typedef struct GEffectDrawingMode_VMT{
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
}GEffectDrawingMode_VMT;

GDefClass( GEffectDrawingMode, GEffect )
	GEffectDrawingModeProperty *pKeyFrame;
	unsigned char ucDrawingMode;
	unsigned char ucReserve1;
	unsigned char ucReserve2;
	unsigned char ucReserve3;
GDefEnd

GEffectDrawingMode* GWNewGEffectDrawingMode( void );
const GEffectDrawingMode_VMT *GWGetGEffectDrawingModeVMT( void );
short GWInitGEffectDrawingMode( GEffectDrawingMode* pSelf );
short GEffectDrawingMode_ImportProperty( void *pSelf, const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
short GEffectDrawingMode_UpdateKeyFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );

short GEffectDrawingMode_AfterPaint( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest );

void GEffectDrawingMode_Delete( void* pSelf );

#define GEffectDrawingMode_MessageProcedure				GEffect_MessageProcedure
#define GEffectDrawingMode_CallBackMessageProcedure		GEffect_CallBackMessageProcedure
/* #define GEffectDrawingMode_ImportProperty					GEffect_ImportProperty */
#define GEffectDrawingMode_Create								GEffect_Create
/* #define GEffectDrawingMode_Delete								GEffect_Delete */
#define GEffectDrawingMode_SetMemorySpace						GEffect_SetMemorySpace
#define GEffectDrawingMode_GetMemorySpace						GEffect_GetMemorySpace
/* #define GEffectDrawingMode_UpdateKeyFrame					GEffect_UpdateKeyFrame */
#define GEffectDrawingMode_UpdateInbetweenFrame			GEffect_UpdateInbetweenFrame
#define GEffectDrawingMode_SetPrevEffect					GEffect_SetPrevEffect
#define GEffectDrawingMode_GetPrevEffect					GEffect_GetPrevEffect
#define GEffectDrawingMode_SetNextEffect					GEffect_SetNextEffect
#define GEffectDrawingMode_GetNextEffect					GEffect_GetNextEffect
#define GEffectDrawingMode_SetEffectBit					GEffect_SetEffectBit
#define GEffectDrawingMode_GetEffectBit					GEffect_GetEffectBit
#define GEffectDrawingMode_AccessObject					GEffect_AccessObject
#define GEffectDrawingMode_BeforePaint					GEffect_BeforePaint
/* #define GEffectDrawingMode_AfterPaint					GEffect_AfterPaint */


#ifdef __cplusplus
};
#endif

#endif /* _GEFFECTDRAWINGMODE_H_ */

