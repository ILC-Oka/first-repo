#ifndef _GEFFECTTRANSPARENTCOLOR_H_
#define _GEFFECTTRANSPARENTCOLOR_H_
#include "gobject.h"
#include "geffect.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GEffectTransparentColor GEffectTransparentColor;

typedef struct GEffectTransparentColor_VMT{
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
}GEffectTransparentColor_VMT;

GDefClass( GEffectTransparentColor, GEffect )
	GEffectTransparentColorProperty *pKeyFrame;
	GColor gcTransparentColor;				/* カラーモードエフェクトの種別 	*/
GDefEnd

GEffectTransparentColor* GWNewGEffectTransparentColor( void );
const GEffectTransparentColor_VMT *GWGetGEffectTransparentColorVMT( void );
short GWInitGEffectTransparentColor( GEffectTransparentColor* pSelf );
short GEffectTransparentColor_ImportProperty( void *pSelf, const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
short GEffectTransparentColor_UpdateKeyFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
short GEffectTransparentColor_AfterPaint( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest );

void GEffectTransparentColor_Delete( void* pSelf );

#define GEffectTransparentColor_MessageProcedure				GEffect_MessageProcedure
#define GEffectTransparentColor_CallBackMessageProcedure		GEffect_CallBackMessageProcedure
/* #define GEffectTransparentColor_ImportProperty					GEffect_ImportProperty */
#define GEffectTransparentColor_Create								GEffect_Create
/* #define GEffectTransparentColor_Delete								GEffect_Delete */
#define GEffectTransparentColor_SetMemorySpace						GEffect_SetMemorySpace
#define GEffectTransparentColor_GetMemorySpace						GEffect_GetMemorySpace
/* #define GEffectTransparentColor_UpdateKeyFrame					GEffect_UpdateKeyFrame */
#define GEffectTransparentColor_UpdateInbetweenFrame			GEffect_UpdateInbetweenFrame
#define GEffectTransparentColor_SetPrevEffect					GEffect_SetPrevEffect
#define GEffectTransparentColor_GetPrevEffect					GEffect_GetPrevEffect
#define GEffectTransparentColor_SetNextEffect					GEffect_SetNextEffect
#define GEffectTransparentColor_GetNextEffect					GEffect_GetNextEffect
#define GEffectTransparentColor_SetEffectBit					GEffect_SetEffectBit
#define GEffectTransparentColor_GetEffectBit					GEffect_GetEffectBit
#define GEffectTransparentColor_AccessObject					GEffect_AccessObject
#define GEffectTransparentColor_BeforePaint					GEffect_BeforePaint
/* #define GEffectTransparentColor_AfterPaint					GEffect_AfterPaint */


#ifdef __cplusplus
};
#endif

#endif /* _GEFFECTTRANSPARENTCOLOR_H_ */

