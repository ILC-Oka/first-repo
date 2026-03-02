#ifndef _GFRAMEANIMATION_H_
#define _GFRAMEANIMATION_H_
#include "gobject.h"
#include "geffect.h"
#include "genifa.h"
#include "gpanel.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GFrameAnimation GFrameAnimation;

typedef struct GFrameAnimation_VMT{
	/* GObjectのメソッド */
	long (*MessageProcedure)( void* pSelf, unsigned short usMessage, long lLParam, long lUParam );
	long (*CallBackMessageProcedure)( void* pSelf, unsigned short usID, unsigned short usMessage, long lLParam, long lUParam );
	/* GFrameAnimationのメソッド */
	short (*ImportProperty)( void* pSelf, const GFrameAnimationProperty *pProperty );
	short (*Create)( void *pSelf, GBaseWindow* pBaseWindow ); 
	void (*Delete)( void *pSelf ); 
	void (*SetID)( void *pSelf, unsigned short usID );
	unsigned short (*GetID)( void *pSelf );
	void (*SetAutoPlayStatus)( void *pSelf, unsigned char ucStatus );
	unsigned char (*GetAutoPlayStatus)( void *pSelf );
	void (*SetInterpolationStatus)( void *pSelf, unsigned char ucStatus );
	unsigned char (*GetInterpolationStatus)( void *pSelf );
	void (*SetStyleStatus)( void *pSelf, unsigned char ucStyle, unsigned char ucStatus );
	unsigned char (*GetStyleStatus)( void *pSelf, unsigned char ucStyle );
	void (*SetRepeatType)( void *pSelf, unsigned char ucType );
	unsigned char (*GetRepeatType)( void *pSelf );
	void (*SetRepeatTimes)( void *pSelf, unsigned char ucTimes );
	unsigned char (*GetRepeatTimes)( void *pSelf );
	void (*SetKeyFrameNum)(  void *pSelf, unsigned long ulKeyFrameNum );
	unsigned long (*GetKeyFrameNum)(  void *pSelf );
	void (*SetKeyFrame)( void *pSelf, GKeyFrameProperty *pKeyFrameProperty );
	GKeyFrameProperty* (*GetKeyFrame)( void *pSelf );
	void (*SetEffectNum)(  void *pSelf, unsigned char ucEffectNum );
	unsigned char (*GetEffectNum)(  void *pSelf );
	void (*SetMemorySpace)( void *pSelf, unsigned char ucType, unsigned char ucPlane );
	void (*GetMemorySpace)( void *pSelf, unsigned char* ucType, unsigned char* ucPlane );
	void (*AddEffect)( void *pSelf, GEffect* pEffect );
	void (*RemoveEffect)( void *pSelf, GEffect* pEffect );
	void (*SetPrevFrameAnimation)( void *pSelf, GFrameAnimation* pFrameAnimation );
	GFrameAnimation* (*GetPrevFrameAnimation)( void *pSelf );
	void (*SetNextFrameAnimation)( void *pSelf, GFrameAnimation* pFrameAnimation );
	GFrameAnimation* (*GetNextFrameAnimation)( void *pSelf );
	void (*SetStatus)( void *pSelf, unsigned char ucStatus );
	unsigned char (*GetStatus)( void *pSelf );
	void (*SetKeyFrameIndex)( void *pSelf, unsigned long ulKeyFrameIndex );
	unsigned long (*GetKeyFrameIndex)( void *pSelf );
	void (*SetFrameNo)( void *pSelf, unsigned long ulFrameNo );
	unsigned long (*GetFrameNo)( void *pSelf );
	short (*Start)( void *pSelf );
	short (*Next)( void *pSelf );
	short (*Reset)( void *pSelf );
	short (*Stop)( void *pSelf );
	short (*Resume)( void *pSelf );
	short (*Restart)( void *pSelf, unsigned long ulKeyFrame );
	short (*UpdateFrame)( void *pSelf, unsigned long ulFrame );
	void (*IncrementRepeatCount)( void *pSelf );
	short (*Repeat)( void *pSelf );
	unsigned long (*GetLastFrameNo)( void *pSelf );
	void (*SetLongestStatus)( void *pSelf, unsigned char ucStatus );
	unsigned char (*GetLongestStatus)( void *pSelf );
	short (*BeforePaint)( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest );
	short (*AfterPaint)( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest );
	short (*IsCacheFlush)( void *pSelf );
	void (*SetAdvancedAnimationStatus)( void *pSelf, unsigned char ucStatus );
	unsigned char (*GetAdvancedAnimationStatus)( void *pSelf );
}GFrameAnimation_VMT;

GDefClass( GFrameAnimation, GObject )
	unsigned short usID;					/* コントロール・図形ID				*/
	unsigned char ucStyle;					/* 形状								*/
	unsigned char ucRepeatType;				/* 繰り返し方法						*/
	unsigned char ucRepeatTimes;			/* フレームアニメーション再生回数	*/
	unsigned char ucEffectNum;				/* エフェクト個数					*/
	unsigned char ucIsFirstFrame;			/* 初回動作フラグ					*/
	unsigned char ucReserve1;				/* 予約領域1						*/
	unsigned long ulKeyFrameNum;			/* キーフレーム個数					*/
	GKeyFrameProperty *pKeyFrame;			/* キーフレーム情報					*/
	unsigned long ulEnableEffect;			/* 有効エフェクト					*/
	GEffect *pEffect;						/* エフェクト情報					*/
	GFrameAnimation *pPrevFrameAnimation;
	GFrameAnimation *pNextFrameAnimation;
	unsigned long ulFrameNo;				/* 現在のフレーム番号				*/
	unsigned long ulKeyFrameIndex;			/* キーフレームの現在位置			*/
	unsigned long ulNextKeyFrameIndex;		/* 次キーフレームインデックス		*/
	unsigned long ulInitialFrameNum;
	unsigned long ulStopFrameNum;
	unsigned long ulLastFrameNo;			/* 最終フレーム番号 */
	unsigned long ulNormalKeyFrameNum;
	unsigned long ulRepeatCount;			/* 繰り返し回数						*/
	short fCacheFlush;						/* キャッシュバッファをフラッシュ	*/
											/* する必要があるか否か				*/
	unsigned char ucStatus;					/* 動作状態							*/
	unsigned char ucMemorySpaceType;
	unsigned char ucMemorySpacePlane;
	unsigned char ucIsLongestAnimation;		/* 最長アニメーションかどうか		*/
	unsigned char ucIsEnd;
	unsigned char ucIsRepeat;
	GBaseWindow* pBaseWindow;				/* エフェクト対象オブジェクト		*/
	GRect grPrevOriginalRect;				/* 前回フレームのコントロール元位置 */
	GRect grPrevTransformRect;				/* 前回フレームのコントロール変形後位置 */
	unsigned long ulLastEnableEffect;

GDefEnd

/* GFrameAnimation生成初期化関数群 */
GFrameAnimation* GWNewGFrameAnimation( void );
const GFrameAnimation_VMT *GWGetGFrameAnimationVMT( void );
short GWInitGFrameAnimation( GFrameAnimation* pSelf );

short GFrameAnimation_Create( void *pSelf, GBaseWindow* pBaseWindow ); 
void GFrameAnimation_Delete( void *pSelf ); 

void GFrameAnimation_SetID( void *pSelf, unsigned short usID );
unsigned short GFrameAnimation_GetID( void *pSelf );

void GFrameAnimation_SetAutoPlayStatus( void *pSelf, unsigned char ucStatus );
unsigned char GFrameAnimation_GetAutoPlayStatus( void *pSelf );

void GFrameAnimation_SetInterpolationStatus( void *pSelf, unsigned char ucStatus );
unsigned char GFrameAnimation_GetInterpolationStatus( void *pSelf );

void GFrameAnimation_SetStyleStatus( void *pSelf, unsigned char ucStyle, unsigned char ucStatus );
unsigned char GFrameAnimation_GetStyleStatus( void *pSelf, unsigned char ucStyle );

void GFrameAnimation_SetRepeatType( void *pSelf, unsigned char ucType );
unsigned char GFrameAnimation_GetRepeatType( void *pSelf );

void GFrameAnimation_SetRepeatTimes( void *pSelf, unsigned char ucTimes );
unsigned char GFrameAnimation_GetRepeatTimes( void *pSelf );

void GFrameAnimation_SetKeyFrameNum(  void *pSelf, unsigned long ulKeyFrameNum );
unsigned long GFrameAnimation_GetKeyFrameNum(  void *pSelf );

void GFrameAnimation_SetKeyFrame( void *pSelf, GKeyFrameProperty *pKeyFrameProperty );
GKeyFrameProperty* GFrameAnimation_GetKeyFrame( void *pSelf );

void GFrameAnimation_SetEffectNum(  void *pSelf, unsigned char ucEffectNum );
unsigned char GFrameAnimation_GetEffectNum(  void *pSelf );

void GFrameAnimation_SetMemorySpace( void *pSelf, unsigned char ucType, unsigned char ucPlane );
void GFrameAnimation_GetMemorySpace( void *pSelf, unsigned char* ucType, unsigned char* ucPlane );

void GFrameAnimation_AddEffect( void *pSelf, GEffect* pEffect );
void GFrameAnimation_RemoveEffect( void *pSelf, GEffect* pEffect );

short GFrameAnimation_ImportProperty( void* pSelf, const GFrameAnimationProperty *pProperty );

void GFrameAnimation_SetPrevFrameAnimation( void *pSelf, GFrameAnimation* pFrameAnimation );
GFrameAnimation* GFrameAnimation_GetPrevFrameAnimation( void *pSelf );

void GFrameAnimation_SetNextFrameAnimation( void *pSelf, GFrameAnimation* pFrameAnimation );
GFrameAnimation* GFrameAnimation_GetNextFrameAnimation( void *pSelf );

void GFrameAnimation_SetStatus( void *pSelf, unsigned char ucStatus );
unsigned char GFrameAnimation_GetStatus( void *pSelf );

void GFrameAnimation_SetKeyFrameIndex( void *pSelf, unsigned long ulKeyFrameIndex );
unsigned long GFrameAnimation_GetKeyFrameIndex( void *pSelf );

void GFrameAnimation_SetFrameNo( void *pSelf, unsigned long ulFrameNo );
unsigned long GFrameAnimation_GetFrameNo( void *pSelf );

short GFrameAnimation_Start( void *pSelf );
short GFrameAnimation_Next( void *pSelf );
short GFrameAnimation_Reset( void *pSelf );
short GFrameAnimation_Restart( void *pSelf, unsigned long ulKeyFrame );
short GFrameAnimation_Stop( void *pSelf );
short GFrameAnimation_Resume( void *pSelf );
short GFrameAnimation_UpdateFrame( void *pSelf, unsigned long ulFrame );
short GFrameAnimation_Repeat( void *pSelf );
void GFrameAnimation_IncrementRepeatCount( void *pSelf );

short GFrameAnimation_BeforePaint( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest );
short GFrameAnimation_AfterPaint( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest );

short GFrameAnimation_IsCacheFlush( void *pSelf );
unsigned long GFrameAnimation_GetLastFrameNo( void *pSelf );
void GFrameAnimation_SetLongestStatus( void *pSelf, unsigned char ucStatus );
unsigned char GFrameAnimation_GetLongestStatus( void *pSelf );

void GFrameAnimation_SetAdvancedAnimationStatus( void *pSelf, unsigned char ucStatus );
unsigned char GFrameAnimation_GetAdvancedAnimationStatus( void *pSelf );

#define GFrameAnimation_MessageProcedure				GObject_MessageProcedure
#define GFrameAnimation_CallBackMessageProcedure		GObject_CallBackMessageProcedure


#ifdef __cplusplus
};
#endif

#endif /* _GFRAMEANIMATION_H_ */

