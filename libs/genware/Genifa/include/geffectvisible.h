#ifndef _GEFFECTVISIBLE_H_
#define _GEFFECTVISIBLE_H_
#include "gobject.h"
#include "geffect.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GEffectVisible GEffectVisible;

typedef struct GEffectVisible_VMT{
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
}GEffectVisible_VMT;

GDefClass( GEffectVisible, GEffect )
	GEffectVisibleProperty *pKeyFrame;
	long lX;
	long lY;
	long lDeltaX;
	long lDeltaY;

	/*  加減速対応 */
	unsigned long ulInterpolationArrayIndex;		/*  補間配列インデックス */
	unsigned long ulBoundaryInterval;				/*  境界間隔 */
	long lNextBoundary;					/*  境界値 */
GDefEnd

GEffectVisible* GWNewGEffectVisible( void );
const GEffectVisible_VMT *GWGetGEffectVisibleVMT( void );
short GWInitGEffectVisible( GEffectVisible* pSelf );
short GEffectVisible_ImportProperty( void *pSelf, const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
short GEffectVisible_UpdateKeyFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
short GEffectVisible_UpdateInbetweenFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );

void GEffectVisible_Delete( void* pSelf );
void GEffectVisible_AccessObject( void *pSelf, GBaseWindow *pObj ); 

#define GEffectVisible_MessageProcedure				GEffect_MessageProcedure
#define GEffectVisible_CallBackMessageProcedure		GEffect_CallBackMessageProcedure
/* #define GEffectVisible_ImportProperty					GEffect_ImportProperty */
#define GEffectVisible_Create								GEffect_Create
/* #define GEffectVisible_Delete								GEffect_Delete */
#define GEffectVisible_SetMemorySpace						GEffect_SetMemorySpace
#define GEffectVisible_GetMemorySpace						GEffect_GetMemorySpace
/* #define GEffectVisible_UpdateKeyFrame					GEffect_UpdateKeyFrame */
#define GEffectVisible_UpdateInbetweenFrame			GEffect_UpdateInbetweenFrame
#define GEffectVisible_SetPrevEffect					GEffect_SetPrevEffect
#define GEffectVisible_GetPrevEffect					GEffect_GetPrevEffect
#define GEffectVisible_SetNextEffect					GEffect_SetNextEffect
#define GEffectVisible_GetNextEffect					GEffect_GetNextEffect
#define GEffectVisible_SetEffectBit					GEffect_SetEffectBit
#define GEffectVisible_GetEffectBit					GEffect_GetEffectBit
#define GEffectVisible_AccessObject					GEffect_AccessObject
#define GEffectVisible_BeforePaint					GEffect_BeforePaint
#define GEffectVisible_AfterPaint					GEffect_AfterPaint


#ifdef __cplusplus
};
#endif

#endif /* _GEFFECTVISIBLE_H_ */

