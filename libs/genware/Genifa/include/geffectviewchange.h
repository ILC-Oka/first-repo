#ifndef _GEFFECTVIEWCHANGE_H_
#define _GEFFECTVIEWCHANGE_H_
#include "gobject.h"
#include "geffect.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GEffectViewChange GEffectViewChange;

typedef struct GEffectViewChange_VMT{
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
}GEffectViewChange_VMT;

GDefClass( GEffectViewChange, GEffect )
	GEffectViewChangeProperty *pKeyFrame;
	long lX;
	long lY;
	long lWidth;						/*  ïù */
	long lHeight;						/*  çÇÇ≥ */
	long lDeltaX;
	long lDeltaY;
	long lDeltaWidth;
	long lDeltaHeight;
	GRect grBeforeBounds;
	unsigned char ucInitial;			
GDefEnd

GEffectViewChange* GWNewGEffectViewChange( void );
const GEffectViewChange_VMT *GWGetGEffectViewChangeVMT( void );
short GWInitGEffectViewChange( GEffectViewChange* pSelf );
short GEffectViewChange_ImportProperty( void *pSelf, const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
short GEffectViewChange_UpdateKeyFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
short GEffectViewChange_UpdateInbetweenFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
short GEffectViewChange_AfterPaint( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest );

void GEffectViewChange_Delete( void* pSelf );

#define GEffectViewChange_MessageProcedure				GEffect_MessageProcedure
#define GEffectViewChange_CallBackMessageProcedure		GEffect_CallBackMessageProcedure
/* #define GEffectViewChange_ImportProperty					GEffect_ImportProperty */
#define GEffectViewChange_Create							GEffect_Create
/* #define GEffectViewChange_Delete							GEffect_Delete */
#define GEffectViewChange_SetMemorySpace						GEffect_SetMemorySpace
#define GEffectViewChange_GetMemorySpace						GEffect_GetMemorySpace
/* #define GEffectViewChange_UpdateKeyFrame					GEffect_UpdateKeyFrame */
/* #define GEffectViewChange_UpdateInbetweenFrame			GEffect_UpdateInbetweenFrame */
#define GEffectViewChange_SetPrevEffect					GEffect_SetPrevEffect
#define GEffectViewChange_GetPrevEffect					GEffect_GetPrevEffect
#define GEffectViewChange_SetNextEffect					GEffect_SetNextEffect
#define GEffectViewChange_GetNextEffect					GEffect_GetNextEffect
#define GEffectViewChange_SetEffectBit					GEffect_SetEffectBit
#define GEffectViewChange_GetEffectBit					GEffect_GetEffectBit
#define GEffectViewChange_AccessObject					GEffect_AccessObject
#define GEffectViewChange_BeforePaint					GEffect_BeforePaint
/* #define GEffectViewChange_AfterPaint					GEffect_AfterPaint */


#ifdef __cplusplus
};
#endif

#endif /* _GEFFECTVIEWCHANGE_H_ */

