#ifndef _GEFFECTRESIZE_H_
#define _GEFFECTRESIZE_H_
#include "gobject.h"
#include "geffect.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GEffectResize GEffectResize;

typedef struct GEffectResize_VMT{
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
}GEffectResize_VMT;

GDefClass( GEffectResize, GEffect )
	GEffectResizeProperty *pKeyFrame;
	long lW;
	long lH;

	/*  加減速対応 */
	unsigned long ulInterpolationArrayIndex;		/*  補間配列インデックス */
	unsigned long ulBoundaryInterval;				/*  境界間隔 */
	long lNextBoundary;					/*  境界値 */
GDefEnd

GEffectResize* GWNewGEffectResize( void );
const GEffectResize_VMT *GWGetGEffectResizeVMT( void );
short GWInitGEffectResize( GEffectResize* pSelf );
short GEffectResize_ImportProperty( void *pSelf, const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
short GEffectResize_UpdateKeyFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
short GEffectResize_UpdateInbetweenFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );

void GEffectResize_Delete( void *pSelf ); 
void GEffectResize_AccessObject( void *pSelf, GBaseWindow *pObj ); 

#define GEffectResize_MessageProcedure				GEffect_MessageProcedure
#define GEffectResize_CallBackMessageProcedure		GEffect_CallBackMessageProcedure
/* #define GEffectResize_ImportProperty					GEffect_ImportProperty */
#define GEffectResize_Create								GEffect_Create
/* #define GEffectResize_Delete								GEffect_Delete */
#define GEffectResize_SetMemorySpace						GEffect_SetMemorySpace
#define GEffectResize_GetMemorySpace						GEffect_GetMemorySpace
/* #define GEffectResize_UpdateKeyFrame					GEffect_UpdateKeyFrame */
#define GEffectResize_UpdateInbetweenFrame			GEffect_UpdateInbetweenFrame
#define GEffectResize_SetPrevEffect					GEffect_SetPrevEffect
#define GEffectResize_GetPrevEffect					GEffect_GetPrevEffect
#define GEffectResize_SetNextEffect					GEffect_SetNextEffect
#define GEffectResize_GetNextEffect					GEffect_GetNextEffect
#define GEffectResize_SetEffectBit					GEffect_SetEffectBit
#define GEffectResize_GetEffectBit					GEffect_GetEffectBit
#define GEffectResize_AccessObject					GEffect_AccessObject
#define GEffectResize_BeforePaint						GEffect_BeforePaint
#define GEffectResize_AfterPaint						GEffect_AfterPaint


#ifdef __cplusplus
};
#endif

#endif /* _GEFFECTRESIZE_H_ */
