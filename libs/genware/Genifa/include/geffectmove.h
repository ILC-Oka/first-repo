#ifndef _GEFFECTMOVE_H_
#define _GEFFECTMOVE_H_
#include "gobject.h"
#include "geffect.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GEffectMove GEffectMove;

typedef struct GEffectMove_VMT{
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
}GEffectMove_VMT;

GDefClass( GEffectMove, GEffect )
	GEffectMoveProperty *pKeyFrame;
	long lX;
	long lY;
	long lDeltaX;
	long lDeltaY;

	/*  加減速対応 */
	unsigned long ulInterpolationArrayIndex;		/*  補間配列インデックス */
	unsigned long ulBoundaryInterval;				/*  境界間隔 */
	long lNextBoundary;					/*  境界値 */
GDefEnd

GEffectMove* GWNewGEffectMove( void );
const GEffectMove_VMT *GWGetGEffectMoveVMT( void );
short GWInitGEffectMove( GEffectMove* pSelf );
short GEffectMove_ImportProperty( void *pSelf, const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
short GEffectMove_UpdateKeyFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
short GEffectMove_UpdateInbetweenFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );

void GEffectMove_Delete( void *pSelf ); 
void GEffectMove_AccessObject( void *pSelf, GBaseWindow *pObj ); 

#define GEffectMove_MessageProcedure				GEffect_MessageProcedure
#define GEffectMove_CallBackMessageProcedure		GEffect_CallBackMessageProcedure
/* #define GEffectMove_ImportProperty					GEffect_ImportProperty */
#define GEffectMove_Create								GEffect_Create
/* #define GEffectMove_Delete								GEffect_Delete */
#define GEffectMove_SetMemorySpace						GEffect_SetMemorySpace
#define GEffectMove_GetMemorySpace						GEffect_GetMemorySpace
/* #define GEffectMove_UpdateKeyFrame					GEffect_UpdateKeyFrame */
/* #define GEffectMove_UpdateInbetweenFrame			GEffect_UpdateInbetweenFrame */
#define GEffectMove_SetPrevEffect					GEffect_SetPrevEffect
#define GEffectMove_GetPrevEffect					GEffect_GetPrevEffect
#define GEffectMove_SetNextEffect					GEffect_SetNextEffect
#define GEffectMove_GetNextEffect					GEffect_GetNextEffect
#define GEffectMove_SetEffectBit					GEffect_SetEffectBit
#define GEffectMove_GetEffectBit					GEffect_GetEffectBit
#define GEffectMove_AccessObject					GEffect_AccessObject
#define GEffectMove_AccessObject					GEffect_AccessObject
#define GEffectMove_BeforePaint						GEffect_BeforePaint
#define GEffectMove_AfterPaint						GEffect_AfterPaint


#ifdef __cplusplus
};
#endif

#endif /* _GEFFECTMOVE_H_ */

