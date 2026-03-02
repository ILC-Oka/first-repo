#ifndef _GCFRAMEANIMATION_HPP_
#define _GCFRAMEANIMATION_HPP_
#include "gceffect.hpp"
#include "genifa.h"
#include "gcpanel.hpp"

class GCFrameAnimation
{
public:
	GCFrameAnimation();				/* コンストラクタ */
	virtual ~GCFrameAnimation();	/* デストラクタ */

	virtual short Create( GCBaseWindow* pBaseWindow ); 
	virtual void  Delete(); 

	virtual void SetID( unsigned short usID );
	virtual unsigned short GetID();

	virtual void SetAutoPlayStatus( unsigned char ucStatus );
	virtual unsigned char GetAutoPlayStatus();

	virtual void SetInterpolationStatus( unsigned char ucStatus );
	virtual unsigned char GetInterpolationStatus();

	virtual void SetStyleStatus( unsigned char ucStyle, unsigned char ucStatus );
	virtual unsigned char GetStyleStatus( unsigned char ucStyle );

	virtual void SetRepeatType( unsigned char ucType );
	virtual unsigned char GetRepeatType();

	virtual void SetRepeatTimes( unsigned char ucTimes );
	virtual unsigned char GetRepeatTimes();

	virtual void SetKeyFrameNum( unsigned long ulKeyFrameNum );
	virtual unsigned long GetKeyFrameNum();

	virtual void SetKeyFrame( GKeyFrameProperty *pKeyFrameProperty );
	virtual GKeyFrameProperty* GetKeyFrame();

	virtual void SetEffectNum( unsigned char ucEffectNum );
	virtual unsigned char GetEffectNum();

	virtual void SetMemorySpace( unsigned char ucType, unsigned char ucPlane );
	virtual void GetMemorySpace( unsigned char* ucType, unsigned char* ucPlane );

	/* new/delete */
#ifdef ENABLE_EXCEPTION
	void* operator new( size_t stAllocateBlock  ) throw();
#else
	void* operator new( size_t stAllocateBlock  );
#endif
	void operator delete( void *pvMem ); 


	virtual void AddEffect( GCEffect* pEffect );
	virtual void RemoveEffect( GCEffect* pEffect );

	virtual short ImportProperty(const GFrameAnimationProperty *pProperty );

	virtual void SetPrevFrameAnimation( GCFrameAnimation* pFrameAnimation );
	virtual GCFrameAnimation* GetPrevFrameAnimation();

	virtual void SetNextFrameAnimation( GCFrameAnimation* pFrameAnimation );
	virtual GCFrameAnimation* GetNextFrameAnimation();

	virtual void SetStatus( unsigned char ucStatus );
	virtual unsigned char GetStatus();

	virtual void SetKeyFrameIndex( unsigned long ulKeyFrameIndex );
	virtual unsigned long GetKeyFrameIndex();

	virtual void SetFrameNo( unsigned long ulFrameNo );
	virtual unsigned long GetFrameNo();

	virtual short Start();
	virtual short Next();
	virtual short Reset();
	virtual short Restart( unsigned long ulKeyFrame );
	virtual short UpdateFrame( unsigned long ulFrame );
	virtual short Repeat();
	virtual short Stop();
	virtual short Resume();
	virtual void IncrementRepeatCount();

	virtual short BeforePaint( GCWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest );
	virtual short AfterPaint( GCWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest );

	virtual short IsCacheFlush(void);

	virtual void SetAdvancedAnimationStatus( unsigned char ucStatus );
	virtual unsigned char GetAdvancedAnimationStatus();

	virtual unsigned long GetLastFrameNo();

	virtual void SetLongestStatus( unsigned char ucStatus );
	virtual unsigned char GetLongestStatus();

private:
	unsigned short GetPenSize(GCBaseWindow *pObject);
	void ReflectPenSizeToSrcParam(GBitBltSrc *ptSrcParam, unsigned short usPenSize);
	void LocalAddRefreshRect(GRect *pRefresh, short nErase);

public:
	unsigned short m_usID;					/* コントロール・図形ID				*/
	unsigned char m_ucStyle;					/* 形状								*/
	unsigned char m_ucRepeatType;				/* 繰り返し方法						*/
	unsigned char m_ucRepeatTimes;			/* フレームアニメーション再生回数	*/
	unsigned char m_ucEffectNum;				/* エフェクト個数					*/
	unsigned char m_ucIsFirstFrame;			/* 初回動作フラグ					*/
	unsigned char m_ucReserve1;				/* 予約領域1						*/
	unsigned long m_ulKeyFrameNum;			/* キーフレーム個数					*/
	GKeyFrameProperty *m_pKeyFrame;			/* キーフレーム情報					*/
	unsigned long m_ulEnableEffect;			/* 有効エフェクト					*/
	GCEffect *m_pEffect;						/* エフェクト情報					*/
	GCFrameAnimation *m_pPrevFrameAnimation;
	GCFrameAnimation *m_pNextFrameAnimation;
	unsigned long m_ulFrameNo;				/* 現在のフレーム番号				*/
	unsigned long m_ulKeyFrameIndex;			/* キーフレームの現在位置			*/
	unsigned long m_ulNextKeyFrameIndex;		/* 次キーフレームインデックス		*/
	unsigned long m_ulInitialFrameNum;
	unsigned long m_ulStopFrameNum;
	unsigned long m_ulLastFrameNo;
	unsigned long m_ulNormalKeyFrameNum;
	unsigned long m_ulRepeatCount;			/* 繰り返し回数						*/
	short m_fCacheFlush;					/* キャッシュバッファをフラッシュ	*/
											/* する必要があるか否か				*/
	unsigned char m_ucStatus;					/* 動作状態							*/
	unsigned char m_ucMemorySpaceType;
	unsigned char m_ucMemorySpacePlane;
	unsigned char m_ucIsLongestAnimation;		/* 最長アニメーションかどうか		*/
	unsigned char m_ucIsEnd;
	unsigned char m_ucIsRepeat;
	GCBaseWindow* m_pBaseWindow;				/* エフェクト対象オブジェクト		*/
	GRect m_grPrevOriginalRect;				/* 前回フレームのコントロール元位置 */
	GRect m_grPrevTransformRect;			/* 前回フレームのコントロール変形後位置 */
/* GENIFA-5 カラーモードを通常に戻しても無視される 2005/2/7 >> */
	unsigned long m_ulLastEnableEffect;
/* GENIFA-5 カラーモードを通常に戻しても無視される 2005/2/7 << */
	
	GCDefMP()					/* メッセージプロシージャ					*/
	GCDefCBMP()					/* コールバックメッセージプロシージャ		*/
};
#endif /* _GCFRAMEANIMATION_HPP_ */
