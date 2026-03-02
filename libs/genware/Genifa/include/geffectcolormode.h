#ifndef _GEFFECTCOLORMODE_H_
#define _GEFFECTCOLORMODE_H_
#include "gobject.h"
#include "geffect.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GEffectColorMode GEffectColorMode;

typedef struct GEffectColorMode_VMT{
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
}GEffectColorMode_VMT;

GDefClass( GEffectColorMode, GEffect )
	GEffectColorModeProperty *pKeyFrame;
	unsigned char ucColorMode;				/* カラーモードエフェクトの種別 	*/
	unsigned char ucRParam;					/* 赤用パラメータ					*/
	unsigned char ucGParam;					/* 緑用パラメータ					*/
	unsigned char ucBParam;					/* 青用パラメータ					*/
GDefEnd

GEffectColorMode* GWNewGEffectColorMode( void );
const GEffectColorMode_VMT *GWGetGEffectColorModeVMT( void );
short GWInitGEffectColorMode( GEffectColorMode* pSelf );
short GEffectColorMode_ImportProperty( void *pSelf, const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame );
short GEffectColorMode_UpdateKeyFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty *pKeyFrame, short nInterpolation, unsigned short usInterpolationID );
short GEffectColorMode_AfterPaint( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest );

void GEffectColorMode_Delete( void* pSelf );

#define GEffectColorMode_MessageProcedure				GEffect_MessageProcedure
#define GEffectColorMode_CallBackMessageProcedure		GEffect_CallBackMessageProcedure
/* #define GEffectColorMode_ImportProperty					GEffect_ImportProperty */
#define GEffectColorMode_Create								GEffect_Create
/* #define GEffectColorMode_Delete								GEffect_Delete */
#define GEffectColorMode_SetMemorySpace						GEffect_SetMemorySpace
#define GEffectColorMode_GetMemorySpace						GEffect_GetMemorySpace
/* #define GEffectColorMode_UpdateKeyFrame					GEffect_UpdateKeyFrame */
#define GEffectColorMode_UpdateInbetweenFrame			GEffect_UpdateInbetweenFrame
#define GEffectColorMode_SetPrevEffect					GEffect_SetPrevEffect
#define GEffectColorMode_GetPrevEffect					GEffect_GetPrevEffect
#define GEffectColorMode_SetNextEffect					GEffect_SetNextEffect
#define GEffectColorMode_GetNextEffect					GEffect_GetNextEffect
#define GEffectColorMode_SetEffectBit					GEffect_SetEffectBit
#define GEffectColorMode_GetEffectBit					GEffect_GetEffectBit
#define GEffectColorMode_AccessObject					GEffect_AccessObject
#define GEffectColorMode_BeforePaint					GEffect_BeforePaint
/* #define GEffectColorMode_AfterPaint					GEffect_AfterPaint */


#ifdef __cplusplus
};
#endif

#endif /* _GEFFECTCOLORMODE_H_ */

