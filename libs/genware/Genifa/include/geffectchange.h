#ifndef _GEFFECTCHANGE_H_
#define _GEFFECTCHANGE_H_
#include "gobject.h"
#include "geffect.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GEffectChange GEffectChange;

typedef struct GEffectChange_VMT{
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
}GEffectChange_VMT;

GDefClass( GEffectChange, GEffect )
	GEffectChangeProperty *pKeyFrame;
	long lX;
	long lY;
	long lDeltaX;
	long lDeltaY;

	/*  加減速対応 */
	unsigned long ulInterpolationArrayIndex;		/*  補間配列インデックス */
	unsigned long ulBoundaryInterval;				/*  境界間隔 */
	long lNextBoundary;					/*  境界値 */
GDefEnd

GEffectChange* GWNewGEffectChange( void );
const GEffectChange_VMT *GWGetGEffectChangeVMT( void );
short GWInitGEffectChange( GEffectChange* pSelf );
short GEffectChange_ImportProperty( void *pSelf, const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
short GEffectChange_UpdateKeyFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
short GEffectChange_UpdateInbetweenFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );

void GEffectChange_Delete( void *pSelf ); 
void GEffectChange_AccessObject( void *pSelf, GBaseWindow *pObj ); 

#define GEffectChange_MessageProcedure				GEffect_MessageProcedure
#define GEffectChange_CallBackMessageProcedure		GEffect_CallBackMessageProcedure
/* #define GEffectChange_ImportProperty					GEffect_ImportProperty */
#define GEffectChange_Create								GEffect_Create
/* #define GEffectChange_Delete								GEffect_Delete */
#define GEffectChange_SetMemorySpace						GEffect_SetMemorySpace
#define GEffectChange_GetMemorySpace						GEffect_GetMemorySpace
/* #define GEffectChange_UpdateKeyFrame					GEffect_UpdateKeyFrame */
#define GEffectChange_UpdateInbetweenFrame			GEffect_UpdateInbetweenFrame
#define GEffectChange_SetPrevEffect					GEffect_SetPrevEffect
#define GEffectChange_GetPrevEffect					GEffect_GetPrevEffect
#define GEffectChange_SetNextEffect					GEffect_SetNextEffect
#define GEffectChange_GetNextEffect					GEffect_GetNextEffect
#define GEffectChange_SetEffectBit					GEffect_SetEffectBit
#define GEffectChange_GetEffectBit					GEffect_GetEffectBit
#define GEffectChange_AccessObject					GEffect_AccessObject
#define GEffectChange_BeforePaint						GEffect_BeforePaint
#define GEffectChange_AfterPaint						GEffect_AfterPaint


#ifdef __cplusplus
};
#endif

#endif /* _GEFFECTCHANGE_H_ */

