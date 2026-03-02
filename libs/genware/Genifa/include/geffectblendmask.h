#ifndef _GEFFECTBLENDMASK_H_
#define _GEFFECTBLENDMASK_H_
#include "gobject.h"
#include "geffect.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GEffectBlendMask GEffectBlendMask;

typedef struct GEffectBlendMask_VMT{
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
}GEffectBlendMask_VMT;

GDefClass( GEffectBlendMask, GEffect )
	GEffectBlendMaskProperty *pKeyFrame;
	long lOffsetX;      /* X座標オフセット     */
	long lOffsetY;      /* Y座標オフセット     */
	long lWidth;      /* マスクの表示幅     */
	long lHeight;      /* マスクの表示高さ     */
	long lDeltaOffsetX;     /* X座標オフセット     */
	long lDeltaOffsetY;     /* Y座標オフセット     */
	long lDeltaWidth;     /* マスクの表示幅     */
	long lDeltaHeight;     /* マスクの表示高さ     */
	unsigned char *pcMaskPattern;  /* マスクパターンのバッファアドレス  */
	unsigned short usMaskID;   /* ブレンドマスクID     */
	unsigned char ucOutOfBoundsEffect; /* マスク領域外の表示状態   */
	unsigned char ucReserve1;   /* 予約領域1      */
GDefEnd
GEffectBlendMask* GWNewGEffectBlendMask( void );
const GEffectBlendMask_VMT *GWGetGEffectBlendMaskVMT( void );
short GWInitGEffectBlendMask( GEffectBlendMask* pSelf );
short GEffectBlendMask_ImportProperty( void *pSelf, const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
short GEffectBlendMask_UpdateKeyFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
short GEffectBlendMask_UpdateInbetweenFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );

short GEffectBlendMask_AfterPaint( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest );

void GEffectBlendMask_Delete( void* pSelf );

#define GEffectBlendMask_MessageProcedure				GEffect_MessageProcedure
#define GEffectBlendMask_CallBackMessageProcedure		GEffect_CallBackMessageProcedure
/* #define GEffectBlendMask_ImportProperty					GEffect_ImportProperty */
#define GEffectBlendMask_Create								GEffect_Create
/* #define GEffectBlendMask_Delete								GEffect_Delete */
#define GEffectBlendMask_SetMemorySpace						GEffect_SetMemorySpace
#define GEffectBlendMask_GetMemorySpace						GEffect_GetMemorySpace
/* #define GEffectBlendMask_UpdateKeyFrame					GEffect_UpdateKeyFrame */
/* #define GEffectBlendMask_UpdateInbetweenFrame			GEffect_UpdateInbetweenFrame */
#define GEffectBlendMask_SetPrevEffect					GEffect_SetPrevEffect
#define GEffectBlendMask_GetPrevEffect					GEffect_GetPrevEffect
#define GEffectBlendMask_SetNextEffect					GEffect_SetNextEffect
#define GEffectBlendMask_GetNextEffect					GEffect_GetNextEffect
#define GEffectBlendMask_SetEffectBit					GEffect_SetEffectBit
#define GEffectBlendMask_GetEffectBit					GEffect_GetEffectBit
#define GEffectBlendMask_AccessObject					GEffect_AccessObject
#define GEffectBlendMask_BeforePaint					GEffect_BeforePaint
/* #define GEffectBlendMask_AfterPaint						GEffect_AfterPaint */


#ifdef __cplusplus
};
#endif

#endif /* _GEFFECTBLENDMASK_H_ */

