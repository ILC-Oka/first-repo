#ifndef _GEFFECTALPHAGRADATION_H_
#define _GEFFECTALPHAGRADATION_H_
#include "gobject.h"
#include "geffect.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GEffectAlphaGradation GEffectAlphaGradation;

typedef struct GEffectAlphaGradation_VMT{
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
}GEffectAlphaGradation_VMT;

GDefClass( GEffectAlphaGradation, GEffect )
	GEffectAlphaGradationProperty *pKeyFrame;
	unsigned char ucType;				/* 透明グラデーションエフェクトの種類		*/
	unsigned char ucStartAlpha;			/* 透明グラデーションエフェクトの始点α値	*/
	unsigned char ucEndAlpha;			/* 透明グラデーションエフェクトの終点α値	*/
GDefEnd

GEffectAlphaGradation* GWNewGEffectAlphaGradation( void );
const GEffectAlphaGradation_VMT *GWGetGEffectAlphaGradationVMT( void );
short GWInitGEffectAlphaGradation( GEffectAlphaGradation* pSelf );
short GEffectAlphaGradation_ImportProperty( void *pSelf, const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
short GEffectAlphaGradation_UpdateKeyFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
short GEffectAlphaGradation_AfterPaint( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest );

void GEffectAlphaGradation_Delete( void* pSelf );

#define GEffectAlphaGradation_MessageProcedure				GEffect_MessageProcedure
#define GEffectAlphaGradation_CallBackMessageProcedure		GEffect_CallBackMessageProcedure
/* #define GEffectAlphaGradation_ImportProperty					GEffect_ImportProperty */
#define GEffectAlphaGradation_Create								GEffect_Create
/* #define GEffectAlphaGradation_Delete								GEffect_Delete */
#define GEffectAlphaGradation_SetMemorySpace						GEffect_SetMemorySpace
#define GEffectAlphaGradation_GetMemorySpace						GEffect_GetMemorySpace
/* #define GEffectAlphaGradation_UpdateKeyFrame					GEffect_UpdateKeyFrame */
#define GEffectAlphaGradation_UpdateInbetweenFrame			GEffect_UpdateInbetweenFrame
#define GEffectAlphaGradation_SetPrevEffect					GEffect_SetPrevEffect
#define GEffectAlphaGradation_GetPrevEffect					GEffect_GetPrevEffect
#define GEffectAlphaGradation_SetNextEffect					GEffect_SetNextEffect
#define GEffectAlphaGradation_GetNextEffect					GEffect_GetNextEffect
#define GEffectAlphaGradation_SetEffectBit					GEffect_SetEffectBit
#define GEffectAlphaGradation_GetEffectBit					GEffect_GetEffectBit
#define GEffectAlphaGradation_AccessObject					GEffect_AccessObject
#define GEffectAlphaGradation_BeforePaint					GEffect_BeforePaint
/* #define GEffectAlphaGradation_AfterPaint					GEffect_AfterPaint */


#ifdef __cplusplus
};
#endif

#endif /* _GEFFECTALPHAGRADATION_H_ */

