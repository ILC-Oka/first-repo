#include <stdlib.h>
#include <string.h>
#include <gframeanimation.h>
#include <gframeanimationscreen.h>
#include <gshape.h>
#include <glineshape.h>
#include <gprivate.h>

static unsigned short GetPenSize(GBaseWindow *pObject);
static void ReflectPenSizeToSrcParam(GBitBltSrc *ptSrcParam, unsigned short usPenSize);
static void LocalAddRefreshRect(void *pSelf, GRect *pRefreshRect, short fErase);

/*
 *	<summary>		:	GFrameAnimation用関数テーブル
 *
 *	<description>	:	GFrameAnimationおよびその親クラスで定義している関数
 *						テーブル構造体である。GFrameAnimationおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GFrameAnimation_VMT vmt=
{
	GFrameAnimation_MessageProcedure,
	GFrameAnimation_CallBackMessageProcedure,

	GFrameAnimation_ImportProperty,
	GFrameAnimation_Create,
	GFrameAnimation_Delete,
	GFrameAnimation_SetID,
	GFrameAnimation_GetID,
	GFrameAnimation_SetAutoPlayStatus,
	GFrameAnimation_GetAutoPlayStatus,
	GFrameAnimation_SetInterpolationStatus,
	GFrameAnimation_GetInterpolationStatus,
	GFrameAnimation_SetStyleStatus,
	GFrameAnimation_GetStyleStatus,
	GFrameAnimation_SetRepeatType,
	GFrameAnimation_GetRepeatType,
	GFrameAnimation_SetRepeatTimes,
	GFrameAnimation_GetRepeatTimes,
	GFrameAnimation_SetKeyFrameNum,
	GFrameAnimation_GetKeyFrameNum,
	GFrameAnimation_SetKeyFrame,
	GFrameAnimation_GetKeyFrame,
	GFrameAnimation_SetEffectNum,
	GFrameAnimation_GetEffectNum,
	GFrameAnimation_SetMemorySpace,
	GFrameAnimation_GetMemorySpace,
	GFrameAnimation_AddEffect,
	GFrameAnimation_RemoveEffect,
	GFrameAnimation_SetPrevFrameAnimation,
	GFrameAnimation_GetPrevFrameAnimation,
	GFrameAnimation_SetNextFrameAnimation,
	GFrameAnimation_GetNextFrameAnimation,
	GFrameAnimation_SetStatus,
	GFrameAnimation_GetStatus,
	GFrameAnimation_SetKeyFrameIndex,
	GFrameAnimation_GetKeyFrameIndex,
	GFrameAnimation_SetFrameNo,
	GFrameAnimation_GetFrameNo,
	GFrameAnimation_Start,
	GFrameAnimation_Next,
	GFrameAnimation_Reset,
	GFrameAnimation_Stop,
	GFrameAnimation_Resume,
	GFrameAnimation_Restart,
	GFrameAnimation_UpdateFrame,
	GFrameAnimation_IncrementRepeatCount,
	GFrameAnimation_Repeat,
	GFrameAnimation_GetLastFrameNo,
	GFrameAnimation_SetLongestStatus,
	GFrameAnimation_GetLongestStatus,
	GFrameAnimation_BeforePaint,
	GFrameAnimation_AfterPaint,
	GFrameAnimation_IsCacheFlush,
	GFrameAnimation_SetAdvancedAnimationStatus,
	GFrameAnimation_GetAdvancedAnimationStatus,
};

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	GFrameAnimation関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GFrameAnimationオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GFrameAnimation_VMT *GWGetGFrameAnimationVMT( void )	/*  ILC 引数がない場合の宣言修正 */
{
	return &vmt;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	オブジェクト生成
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	NULL:		生成失敗
 *						NULL以外:	オブジェクトへのポインタ
 *
 *	<description>	:	GFrameAnimationオブジェクトのメモリを確保し、初期化を実施する。
 *
 *	<exception>		:	hDrawがNULLの場合:
 *						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
 *						戻り値:NULL
 */
GFrameAnimation* GWNewGFrameAnimation( void )
{
	unsigned char ucType,ucPlane;
	GFrameAnimation *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GFrameAnimation*)GMMemoryAlloc( ucType, ucPlane, sizeof(GFrameAnimation));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GFrameAnimation) );
	GWInitGFrameAnimation( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;		:初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GFrameAnimationオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	hDrawがNULLの場合:
 *						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
 *						戻り値:FALSE
 *						pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGFrameAnimation( GFrameAnimation* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError( GERROR_BAD_PARAMETER );
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWInitGObject( (GObject*)pSelf );
	((GObject*)pSelf)->vmt = (const GObject_VMT*)&vmt;

	pSelf->pPrevFrameAnimation = NULL;
	pSelf->pNextFrameAnimation = NULL;
	pSelf->ulKeyFrameIndex = 0;
	pSelf->ulNextKeyFrameIndex = 0;
	pSelf->ulFrameNo = 0xFFFFFFFF;
/* GENIFA-5 カラーモードを通常に戻しても無視される 2005/2/7 >> */
	pSelf->ulLastEnableEffect = 0;
/* GENIFA-5 カラーモードを通常に戻しても無視される 2005/2/7 << */
	pSelf->fCacheFlush = FALSE;

	pSelf->ucIsLongestAnimation = FALSE;

	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	生成処理
 *
 *	<parameter>		:	(i)void *pSelf;				:オブジェクト
 *						(i)GCBaseWindow *pParent;	:親オブジェクトへのポインタ
 *
 *	<return>		:	FALSE	:生成失敗
 *						TRUE	:生成成功
 *
 *	<description>	:	オブジェクトの生成処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pParentがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GFrameAnimation_Create( void *pSelf, GBaseWindow* pBaseWindow )
{
	((GFrameAnimation*)pSelf)->pBaseWindow = pBaseWindow;
	GWGetVmt( GFrameAnimation_VMT, pSelf )->Reset( pSelf );

	((GFrameAnimation*)pSelf)->ucIsFirstFrame = 1;

	if( pBaseWindow ){
		if( GWGetVmt( GFrameAnimation_VMT, pSelf )->GetAdvancedAnimationStatus( pSelf ) == TRUE ){
			GWGetVmt( GBaseWindow_VMT, pBaseWindow )->SetStyleStatus( pBaseWindow, GW_STYLE_ADVANCEDANIMATION, TRUE );
		}else{
			GWGetVmt( GBaseWindow_VMT, pBaseWindow )->SetStyleStatus( pBaseWindow, GW_STYLE_ADVANCEDANIMATION, FALSE );
		}
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	双方向リストの直前オブジェクト設定
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *						(i)GFrameAnimation* pFrameAnimation;	:直前オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	双方向リストの直前オブジェクトを設定する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
void GFrameAnimation_SetPrevFrameAnimation( void *pSelf, GFrameAnimation* pFrameAnimation )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError( GERROR_BAD_PARAMETER );
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	((GFrameAnimation*)pSelf)->pPrevFrameAnimation = pFrameAnimation;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	双方向リストの直前オブジェクト取得
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *
 *	<return>		:	双方向リストの直前オブジェクトへのポインタ
 *
 *	<description>	:	双方向リストの直前オブジェクトを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
GFrameAnimation* GFrameAnimation_GetPrevFrameAnimation( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError( GERROR_BAD_PARAMETER );
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GFrameAnimation*)pSelf)->pPrevFrameAnimation;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	双方向リストの直後オブジェクト設定
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *						(i)GFrameAnimation* pFrameAnimation;	:直後オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	双方向リストの直後オブジェクトを設定する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
void GFrameAnimation_SetNextFrameAnimation( void *pSelf, GFrameAnimation* pFrameAnimation )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError( GERROR_BAD_PARAMETER );
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	((GFrameAnimation*)pSelf)->pNextFrameAnimation = pFrameAnimation;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	双方向リストの直後オブジェクト取得
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *
 *	<return>		:	双方向リストの直後オブジェクトへのポインタ
 *
 *	<description>	:	双方向リストの直後オブジェクトを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
GFrameAnimation* GFrameAnimation_GetNextFrameAnimation( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError( GERROR_BAD_PARAMETER );
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GFrameAnimation*)pSelf)->pNextFrameAnimation;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)const GFrameAnimationProperty *pImport;
 *											:フレームアニメーションプロパティへのポインタ
 *
 *	<return>		:	FALSE:	取り込み失敗
 *						TRUE:	取り込み成功
 *
 *	<description>	:	プロパティ設定をGFrameAnimationオブジェクトの設定とし
 *						て取り込む。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GFrameAnimation_ImportProperty( void* pSelf, const GFrameAnimationProperty *pProperty )
{
	unsigned char ucType,ucPlane;
	unsigned short usEffect;
	GEffect *pEffect;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError( GERROR_BAD_PARAMETER );
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pProperty == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError( GERROR_BAD_PARAMETER );
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	((GFrameAnimation*)pSelf)->usID = pProperty->usID;
	((GFrameAnimation*)pSelf)->ucStyle = pProperty->ucStyle;
	((GFrameAnimation*)pSelf)->ucRepeatType = pProperty->ucRepeatType;
	((GFrameAnimation*)pSelf)->ucRepeatTimes = pProperty->ucRepeatTimes;
	((GFrameAnimation*)pSelf)->ulKeyFrameNum = pProperty->ulKeyFrameNum;
	((GFrameAnimation*)pSelf)->pKeyFrame = (GKeyFrameProperty *)pProperty->pKeyFrame;
	((GFrameAnimation*)pSelf)->ucEffectNum = pProperty->ucEffectNum;
	((GFrameAnimation*)pSelf)->ulEnableEffect = pProperty->ulEnableEffect;

	((GFrameAnimation*)pSelf)->ulLastFrameNo = pProperty->pKeyFrame[pProperty->ulKeyFrameNum - 1].ulFrameNo;

	/*  エフェクトの登録 */
	for( usEffect = 0; usEffect < ((GFrameAnimation*)pSelf)->ucEffectNum; usEffect++ ){
		pEffect = GWGetVmt( GFrameAnimationScreen_VMT, GWGetScreen() )->CreateFrameAnimationInstance(	GWGetScreen(), 
																								pProperty->pvEffect[usEffect].usType, 
																								(void *)&pProperty->pvEffect[usEffect], 
																								((GFrameAnimation*)pSelf)->ulKeyFrameNum, 
																								((GFrameAnimation*)pSelf)->pKeyFrame, 
																								((GFrameAnimation*)pSelf)->ucMemorySpaceType,  
																								((GFrameAnimation*)pSelf)->ucMemorySpacePlane );
		if( pEffect ){
			GWGetVmt( GFrameAnimation_VMT, pSelf )->AddEffect( pSelf, pEffect ); 
			if( GWGetVmt( GEffect_VMT, pEffect )->Create( pEffect ) == FALSE ){
				GWGetVmt( GEffect_VMT, pEffect )->GetMemorySpace( pEffect, &ucType, &ucPlane );
				GWGetVmt( GScreen_VMT, GWGetScreen() )->SetMemorySpace( GWGetScreen(), ucType, ucPlane );
				GWGetVmt( GEffect_VMT, pEffect )->Delete( pEffect );
				GMMemoryFree( ucType, ucPlane, pEffect );
			}
		}
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	対応するコントロール・図形IDの設定
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *						(i)unsigned short usID;					:コントロール・図形ID
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションが対応するコントロール・図形IDを設定する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
void GFrameAnimation_SetID( void *pSelf, unsigned short usID )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	((GFrameAnimation*)pSelf)->usID = usID;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	対応するコントロール・図形IDの取得
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *
 *	<return>		:	コントロール・図形ID
 *
 *	<description>	:	フレームアニメーションが対応するコントロール・図形IDを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
unsigned short GFrameAnimation_GetID( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	return ((GFrameAnimation*)pSelf)->usID;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	自動再生状態の設定
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *						(i)unsigned char ucStatus;				:自動再生状態(FALSE:しない、TRUE:する)
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションの自動再生状態を設定する。
 *
 */
void GFrameAnimation_SetAutoPlayStatus( void *pSelf, unsigned char ucStatus )
{
	GWGetVmt( GFrameAnimation_VMT, pSelf)->SetStyleStatus( pSelf, GFA_STYLE_AUTOPLAY, ucStatus );
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	自動再生状態の取得
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *
 *	<return>		:	自動再生状態
 *							FALSE:しない
 *							TRUE:する
 *
 *	<description>	:	フレームアニメーションの自動再生状態を取得する。
 *
 */
unsigned char GFrameAnimation_GetAutoPlayStatus( void *pSelf )
{
	return 	GWGetVmt( GFrameAnimation_VMT, pSelf)->GetStyleStatus( pSelf, GFA_STYLE_AUTOPLAY );
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	補間状態の設定
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *						(i)unsigned char ucStatus;				:補間状態(FALSE:しない、TRUE:する)
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションの補間状態を設定する。
 *
 */
void GFrameAnimation_SetInterpolationStatus( void *pSelf, unsigned char ucStatus )
{
	GWGetVmt( GFrameAnimation_VMT, pSelf)->SetStyleStatus( pSelf, GFA_STYLE_INTERPOLATION, ucStatus );
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	補間状態の取得
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *
 *	<return>		:	補間状態
 *							FALSE:しない
 *							TRUE:する
 *
 *	<description>	:	フレームアニメーションの補間状態を取得する。
 *
 */
unsigned char GFrameAnimation_GetInterpolationStatus( void *pSelf )
{
	return GWGetVmt( GFrameAnimation_VMT, pSelf)->GetStyleStatus( pSelf, GFA_STYLE_INTERPOLATION );
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	フレームアニメーション形状の状態の設定
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *						(i)unsigned char ucStyle;				:形状
 *						(i)unsigned char ucStatus;				:状態(FALSE:しない、TRUE:する)
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションの形状の状態を設定する。
 *
 */
void GFrameAnimation_SetStyleStatus( void *pSelf, unsigned char ucStyle, unsigned char ucStatus )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( ucStatus == FALSE )
		((GFrameAnimation*)pSelf)->ucStyle &= ~ucStyle;
	else if( ucStatus == TRUE )
		((GFrameAnimation*)pSelf)->ucStyle |= ucStyle;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	フレームアニメーション形状の状態の取得
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *						(i)unsigned char ucStyle;				:形状
 *
 *	<return>		:	状態
 *							FALSE:しない
 *							TRUE:する
 *
 *	<description>	:	フレームアニメーションの形状の状態を取得する。
 *
 */
unsigned char GFrameAnimation_GetStyleStatus( void *pSelf, unsigned char ucStyle )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if((((GFrameAnimation*)pSelf)->ucStyle & ucStyle) == 0 ){
		return FALSE;
	}
	return TRUE;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	フレームアニメーションの繰り返し方法の設定
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *						(i)unsigned char ucType;				:繰り返し方法
 *															GFA_REPEAT_TYPE_ONETIME:	1回のみ
 *															GFA_REPEAT_TYPE_TIMES:		回数指定
 *															GFA_REPEAT_TYPE_ENDLESS:	繰り返し
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションの繰り返し方法を設定する。
 *
 */
void GFrameAnimation_SetRepeatType( void *pSelf, unsigned char ucType )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	((GFrameAnimation*)pSelf)->ucRepeatType = ucType;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	フレームアニメーションの繰り返し方法の取得
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *
 *	<return>		:	繰り返し方法
 *						GFA_REPEAT_TYPE_ONETIME:	1回のみ
 *						GFA_REPEAT_TYPE_TIMES:		回数指定
 *						GFA_REPEAT_TYPE_ENDLESS:	繰り返し
 *
 *	<description>	:	フレームアニメーションの繰り返し方法を取得する。
 *
 */
unsigned char GFrameAnimation_GetRepeatType( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	return ((GFrameAnimation*)pSelf)->ucRepeatType;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	フレームアニメーションの繰り返し回数の設定
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *						(i)unsigned char ucTimes;				:繰り返し回数
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションの繰り返し回数を設定する。
 *
 */
void GFrameAnimation_SetRepeatTimes( void *pSelf, unsigned char ucTimes )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	((GFrameAnimation*)pSelf)->ucRepeatTimes = ucTimes;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	フレームアニメーションの繰り返し回数の取得
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *
 *	<return>		:	繰り返し回数
 *
 *	<description>	:	フレームアニメーションの繰り返し回数を取得する。
 *
 */
unsigned char GFrameAnimation_GetRepeatTimes( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	return ((GFrameAnimation*)pSelf)->ucRepeatTimes;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	フレームアニメーションのキーフレーム数の設定
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *						(i)unsigned long ulKeyFrameNum;			:キーフレーム数
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションのキーフレーム数を設定する。
 *
 */
void GFrameAnimation_SetKeyFrameNum(  void *pSelf, unsigned long ulKeyFrameNum )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	((GFrameAnimation*)pSelf)->ulKeyFrameNum = ulKeyFrameNum;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	フレームアニメーションのキーフレーム数の取得
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *
 *	<return>		:	キーフレーム数
 *
 *	<description>	:	フレームアニメーションのキーフレーム数を取得する。
 *
 */
unsigned long GFrameAnimation_GetKeyFrameNum(  void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	return ((GFrameAnimation*)pSelf)->ulKeyFrameNum;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	フレームアニメーションのキーフレームの設定
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *						(i)GKeyFrameProperty *pKeyFrameProperty;:キーフレーム情報へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションのキーフレームを設定する。
 *
 */
void GFrameAnimation_SetKeyFrame( void *pSelf, GKeyFrameProperty *pKeyFrameProperty )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return ;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	((GFrameAnimation*)pSelf)->pKeyFrame = pKeyFrameProperty;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	フレームアニメーションのキーフレームの取得
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *
 *	<return>		:	キーフレーム情報
 *
 *	<description>	:	フレームアニメーションのキーフレームを取得する。
 *
 */
GKeyFrameProperty* GFrameAnimation_GetKeyFrame( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	return ((GFrameAnimation*)pSelf)->pKeyFrame;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	フレームアニメーションのエフェクト数の設定
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *						(i)GKeyFrameProperty *pKeyFrameProperty;:エフェクト数
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションのエフェクト数を設定する。
 *
 */
void GFrameAnimation_SetEffectNum(  void *pSelf, unsigned char ucEffectNum )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	((GFrameAnimation*)pSelf)->ucEffectNum = ucEffectNum;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	フレームアニメーションのエフェクト数の取得
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *
 *	<return>		:	エフェクト数
 *
 *	<description>	:	フレームアニメーションのエフェクト数を取得する。
 *
 */
unsigned char GFrameAnimation_GetEffectNum(  void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	return ((GFrameAnimation*)pSelf)->ucEffectNum;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	エフェクトの追加
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GEffect *pEffect;	:追加するエフェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	エフェクトを追加する。
 */
void GFrameAnimation_AddEffect(  void *pSelf, GEffect* pAddEffect )
{
	GEffect *pEffect;
	GEffect *pNext;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	pEffect = ((GFrameAnimation*)pSelf)->pEffect;
	if( pEffect == NULL ){
		((GFrameAnimation*)pSelf)->pEffect = pAddEffect;
		GWGetVmt( GEffect_VMT, pAddEffect )->SetPrevEffect( pAddEffect, NULL );
		GWGetVmt( GEffect_VMT, pAddEffect )->SetNextEffect( pAddEffect, NULL );
		return;
	}

	while( pEffect != NULL ){
		if( pEffect == pAddEffect ){
			return;
		}
		pNext = GWGetVmt( GEffect_VMT, pEffect )->GetNextEffect( pEffect );
		if( pNext == NULL ){
			GWGetVmt( GEffect_VMT, pEffect )->SetNextEffect( pEffect, pAddEffect );
			GWGetVmt( GEffect_VMT, pAddEffect )->SetPrevEffect( pAddEffect, pEffect );
			GWGetVmt( GEffect_VMT, pAddEffect )->SetNextEffect( pAddEffect, NULL );
			return;
		}
		pEffect = pNext;
	}

}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	エフェクトを削除する
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GEffect *pEffect;	:削除するエフェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	エフェクトを削除する。
 */
void GFrameAnimation_RemoveEffect(  void *pSelf, GEffect* pRemoveEffect )
{
	GEffect *pEffect;
	GEffect *pPrev,*pNext;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pRemoveEffect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pEffect = ((GFrameAnimation*)pSelf)->pEffect;
	if( pEffect == NULL ){
		return;
	}

	if( pEffect == pRemoveEffect ){
		pNext = GWGetVmt( GEffect_VMT, pEffect )->GetNextEffect(pEffect);
		if( pNext ){
			GWGetVmt( GEffect_VMT, pNext )->SetPrevEffect( pNext, NULL);
		}
		((GFrameAnimation*)pSelf)->pEffect = pNext;
		return;
	}

	while( pEffect != NULL ){
		pNext = GWGetVmt( GEffect_VMT, pEffect )->GetNextEffect(pEffect);
		if( pNext == NULL ){
			return;
		}
		if( pNext == pRemoveEffect ){
			pPrev = GWGetVmt( GEffect_VMT, pRemoveEffect )->GetPrevEffect(pRemoveEffect);
			pNext = GWGetVmt( GEffect_VMT, pRemoveEffect )->GetNextEffect(pRemoveEffect);
			if( pNext )
			{
				GWGetVmt( GEffect_VMT, pNext )->SetPrevEffect(pNext, pPrev);
			}
			if( pPrev ){
				GWGetVmt( GEffect_VMT, pPrev )->SetNextEffect(pPrev, pNext);
			}
			return;
		}
		pEffect = pNext;
	}
}


/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	フレームアニメーションの動作状態設定
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *						(i)unsigned char ucStatus;				:動作状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションの動作状態を設定する。
 *
 */
void GFrameAnimation_SetStatus( void *pSelf, unsigned char ucStatus )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	((GFrameAnimation*)pSelf)->ucStatus = ucStatus;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	フレームアニメーションの動作状態取得
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *
 *	<return>		:	動作状態
 *						　GFA_STATUS_STOP(0):停止状態
 *						　GFA_STATUS_RUN(1):再生状態
 *
 *	<description>	:	フレームアニメーションの動作状態を設定する。
 *
 */
unsigned char GFrameAnimation_GetStatus( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GFrameAnimation*)pSelf)->ucStatus;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	フレームアニメーションの現在のキーフレーム配列インデックス設定
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *						(i)unsigned long ulKeyFrameIndex;		:キーフレーム配列インデックス
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションのキーフレーム配列インデックスを設定する。
 *
 */
void GFrameAnimation_SetKeyFrameIndex( void *pSelf, unsigned long ulKeyFrameIndex )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	((GFrameAnimation*)pSelf)->ulKeyFrameIndex = ulKeyFrameIndex;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	フレームアニメーションの現在のキーフレーム配列インデックス取得
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *
 *	<return>		:	現在のキーフレーム配列インデックス
 *
 *	<description>	:	フレームアニメーションのキーフレーム配列インデックスを取得する。
 *
 */
unsigned long GFrameAnimation_GetKeyFrameIndex( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GFrameAnimation*)pSelf)->ulKeyFrameIndex;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	フレームアニメーションのフレーム番号設定
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *						(i)unsigned long ulFrameNo;				:フレーム番号
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションのフレーム番号を設定する。
 *
 */
void GFrameAnimation_SetFrameNo( void *pSelf, unsigned long ulFrameNo )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	((GFrameAnimation*)pSelf)->ulFrameNo = ulFrameNo;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	フレームアニメーションのフレーム番号取得
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *
 *	<return>		:	現在のフレーム番号
 *
 *	<description>	:	フレームアニメーションのフレーム番号を取得する。
 *
 */
unsigned long GFrameAnimation_GetFrameNo( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GFrameAnimation*)pSelf)->ulFrameNo;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	フレームアニメーションの開始
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *
 *	<return>		:	FALSE:処理失敗
 *						TRUE:処理成功
 *
 *	<description>	:	フレームアニメーションを開始する。
 *
 */
short GFrameAnimation_Start( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( GFA_STATUS_STOP != GWGetVmt( GFrameAnimation_VMT, pSelf )->GetStatus( pSelf ) ){
		return FALSE;
	}

	/*  初期フレームのみのデータか確認 */
	if( ((GFrameAnimation*)pSelf)->ulInitialFrameNum == ((GFrameAnimation*)pSelf)->ulKeyFrameNum ){
		/*  初期フレームしかないため再生できない */
		return FALSE;
	}

	/*  繰り返し回数を0に設定 */
	((GFrameAnimation*)pSelf)->ucIsEnd = 0;
	((GFrameAnimation*)pSelf)->ucIsRepeat = 0;
	((GFrameAnimation*)pSelf)->ulRepeatCount = 0;
	((GFrameAnimation*)pSelf)->ulNextKeyFrameIndex = 1;

	GWGetVmt( GFrameAnimation_VMT, pSelf )->SetStatus( pSelf, GFA_STATUS_RUN );

	return GWGetVmt( GFrameAnimation_VMT, pSelf )->UpdateFrame( pSelf, 1 );
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	フレームアニメーションのフレーム更新
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *
 *	<return>		:	FALSE:処理失敗
 *						TRUE:処理成功
 *
 *	<description>	:	フレームアニメーションのフレームを更新する。
 *
 */
short GFrameAnimation_Next( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( GFA_STATUS_RUN != GWGetVmt( GFrameAnimation_VMT, pSelf )->GetStatus( pSelf ) ){
		return FALSE;
	}
	
	return GWGetVmt( GFrameAnimation_VMT, pSelf )->UpdateFrame( pSelf, GWGetVmt( GFrameAnimation_VMT, pSelf )->GetFrameNo( pSelf ) + 1 );
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	フレームアニメーションを初期フレームに戻す
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *
 *	<return>		:	FALSE:処理失敗
 *						TRUE:処理成功
 *
 *	<description>	:	フレームアニメーションを初期フレームに戻す。
 *
 */
short GFrameAnimation_Reset( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

/* リミックス対応 2004/9/21 >> */
/* 動作中でもリセット可能にする */
/* 	if( GFA_STATUS_STOP != GWGetVmt( GFrameAnimation_VMT, pSelf )->GetStatus( pSelf ) ){ */
/* 		return FALSE; */
/* 	} */
/* リミックス対応 2004/9/21 << */

	/*  繰り返し回数、キーフレームの現在位置、次キーフレームインデックスを0に設定 */
	((GFrameAnimation*)pSelf)->ucIsEnd = 0;
	((GFrameAnimation*)pSelf)->ucIsRepeat = 0;
	((GFrameAnimation*)pSelf)->ulRepeatCount = 0;
	((GFrameAnimation*)pSelf)->ulKeyFrameIndex = 0;
	((GFrameAnimation*)pSelf)->ulNextKeyFrameIndex = 0;

	GWGetVmt( GFrameAnimation_VMT, pSelf )->SetStatus( pSelf, GFA_STATUS_STOP );
	GWGetVmt( GFrameAnimation_VMT, pSelf )->UpdateFrame( pSelf, 0 );

	return TRUE;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	フレームアニメーションを停止する
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *
 *	<return>		:	FALSE:処理失敗
 *						TRUE:処理成功
 *
 *	<description>	:	フレームアニメーションを停止する
 *
 */
short GFrameAnimation_Stop( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	GWGetVmt( GFrameAnimation_VMT, pSelf )->SetStatus( pSelf, GFA_STATUS_PAUSE );

	return TRUE;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	フレームアニメーションを再開する
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *
 *	<return>		:	FALSE:処理失敗
 *						TRUE:処理成功
 *
 *	<description>	:	フレームアニメーションを停止する
 *
 */
short GFrameAnimation_Resume( void *pSelf )
{
	short nRet = FALSE;
/* 	GKeyFrameProperty *pKeyFrame; */
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	if( GFA_STATUS_PAUSE == GWGetVmt( GFrameAnimation_VMT, pSelf )->GetStatus( pSelf ) ){
		GWGetVmt( GFrameAnimation_VMT, pSelf )->SetStatus( pSelf, GFA_STATUS_RUN );

		if( ((GFrameAnimation*)pSelf)->ulFrameNo ==	1 ){
			GWGetVmt( GFrameAnimation_VMT, pSelf )->UpdateFrame( pSelf, ((GFrameAnimation*)pSelf)->ulFrameNo );
		}

		nRet = TRUE;
	}

	return nRet;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	フレームアニメーションを指定フレームから開始する。
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *						(i)unsigned long ulKeyFrame;			:開始キーフレーム
 *
 *	<return>		:	FALSE:処理失敗
 *						TRUE:処理成功
 *
 *	<description>	:	フレームアニメーションを指定したキーフレームから開始する。
 *
 */
short GFrameAnimation_Restart( void *pSelf, unsigned long ulKeyFrame )
{
	unsigned ulIndex,ulMinIndex,ulMaxIndex;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

/* リミックス対応 2004/9/21 >> */
/* 動作中でもリスタート可能にする */
/* 	if( GFA_STATUS_STOP != GWGetVmt( GFrameAnimation_VMT, pSelf )->GetStatus( pSelf ) ){ */
/* 		return FALSE; */
/* 	} */
/* リミックス対応 2004/9/21 << */

	if( ((GFrameAnimation*)pSelf)->ulKeyFrameNum == 0 || ((GFrameAnimation*)pSelf)->pKeyFrame == NULL ){
		/*  キーフレームがないためNULLを返す */
		return FALSE;
	}

	if( ulKeyFrame == 0 ){
/* リミックス対応 2004/9/29 >> */
/* 動作中でもリスタート可能にする */
		GWGetVmt( GFrameAnimation_VMT, pSelf )->SetStatus( pSelf, GFA_STATUS_STOP );
/* リミックス対応 2004/9/29 << */

		/*  初期フレームを指定 */
		if( GWGetVmt( GFrameAnimation_VMT, pSelf )->Reset( pSelf ) == FALSE ){
			return FALSE;
		}
		if( GWGetVmt( GFrameAnimation_VMT, pSelf )->Start( pSelf ) == FALSE ){
			return FALSE;
		}
	}else{
		/*  初期化 */
		ulMinIndex = 0;
		ulMaxIndex = ((GFrameAnimation*)pSelf)->ulKeyFrameNum - 1;

		/*  初期位置を配列の中心に設定 */
		ulIndex = (ulMinIndex + ulMaxIndex) >> 1;

		while( ((GFrameAnimation*)pSelf)->pKeyFrame[ulIndex].ulFrameNo != ulKeyFrame ){
			/*  検索範囲が残っているか確認 */
			if( ulMinIndex >= ulMaxIndex ){
				/*  最大値と最小値が同じまたは最小値が最大値を超えたため検索範囲なし */
				return FALSE;
			}

			/*  検索範囲変更 */
			if( ((GFrameAnimation*)pSelf)->pKeyFrame[ulIndex].ulFrameNo < ulKeyFrame ){
				ulMinIndex = ulIndex + 1;
			}else{
				ulMaxIndex = ulIndex - 1;
			}

			/*  検索範囲の中心に設定 */
			ulIndex = (ulMinIndex + ulMaxIndex) >> 1;
		}

		/*  繰り返し回数を0に設定 */
		((GFrameAnimation*)pSelf)->ucIsEnd = 0;
		((GFrameAnimation*)pSelf)->ulRepeatCount = 0;
		((GFrameAnimation*)pSelf)->ulKeyFrameIndex = ulIndex;
		((GFrameAnimation*)pSelf)->ulNextKeyFrameIndex = ulIndex;

		GWGetVmt( GFrameAnimation_VMT, pSelf )->SetStatus( pSelf, GFA_STATUS_RUN );
		GWGetVmt( GFrameAnimation_VMT, pSelf )->UpdateFrame( pSelf, ulKeyFrame );
	}

	return TRUE;
}

/*
 *	<summary>		:	フレームアニメーションを指定フレームに更新する。
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;			:オブジェクト
 *						(i)unsigned long ulFrame;			:更新するフレーム番号
 *
 *	<return>		:	FALSE:処理失敗
 *						TRUE:処理成功
 *
 *	<description>	:	フレームアニメーションを指定フレームに更新する。
 *
 *	<histroy>		:  1.00    関数作成
 *
 *						2005.03.01	K. Hara
 *						- キーフレームが0フレームのみの場合が考慮されておらず不定
 *						  な動作を行っていたので対策を実施
 *
 *						2005.03.03	K. Hara
 *						- エフェクト時に外周線の幅が考慮されていなかったので対策を実施
 *						- grRefreshRectが初期化されておらず不具合になる可能性があった
 *						  ので初期化を実施
 */
short GFrameAnimation_UpdateFrame( void *pSelf, unsigned long ulFrameNo )
{
	GKeyFrameProperty *pKeyFrame;
	GEffect *pEffect;
	GRect grRefreshRect;
	GRect grRect;
	GBitBltSrc gbSrc;
	GBitBltDest gbDest;
	GBaseWindow *pParent;
	short nChangeEffect = 0;
	short nUpdateResult = 0;

	unsigned char ucUParam;
	GKeyFrameProperty	tKeyFrame;
	unsigned short usPenSize = 0;

	short nResult = 0;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	((GFrameAnimation*)pSelf)->ulFrameNo = ulFrameNo;
	pKeyFrame = &((GFrameAnimation*)pSelf)->pKeyFrame[((GFrameAnimation*)pSelf)->ulNextKeyFrameIndex];

	/* 初期化 */
	GWGetVmt( GBaseWindow_VMT, ((GFrameAnimation*)pSelf)->pBaseWindow )->GetClientRect( ((GFrameAnimation*)pSelf)->pBaseWindow, &grRefreshRect );

	/*  キーフレームが0フレームのみの場合、停止フレーム(GFA_FRAME_TYPE_STOP)が */
	/*  存在しないので、動作停止フレーム用の特殊処理を行う */
	if(((GFrameAnimation*)pSelf)->ulKeyFrameNum == 1 && ((GFrameAnimation*)pSelf)->ulFrameNo != 0) {
		/*  フレームNo.が0以外ならば、描画処理をパスして強制的に動作停止フレーム */
		/*  の処理を実行させる */
		tKeyFrame = ((GFrameAnimation*)pSelf)->pKeyFrame[0];
		pKeyFrame = &tKeyFrame;
		pKeyFrame->ulFrameNo = ulFrameNo;
		pKeyFrame->ucFrameType = GFA_FRAME_TYPE_STOP;
		goto UpdateFrame_LABEL00;
	}

	if( ((GFrameAnimation*)pSelf)->ulFrameNo ==	pKeyFrame->ulFrameNo ){
		/*  キーフレームに到達 */
		switch( pKeyFrame->ucFrameType ){
			case GFA_FRAME_TYPE_INITIAL:
				/*  初期フレーム */
				break;
			case GFA_FRAME_TYPE_STOP:
				/*  動作停止フレーム */
				((GFrameAnimation*)pSelf)->ulKeyFrameIndex = ((GFrameAnimation*)pSelf)->ulNextKeyFrameIndex;
				break;
			case GFA_FRAME_TYPE_LAST:
				((GFrameAnimation*)pSelf)->ulKeyFrameIndex = ((GFrameAnimation*)pSelf)->ulNextKeyFrameIndex;
				break;
			default:
				((GFrameAnimation*)pSelf)->ulKeyFrameIndex = ((GFrameAnimation*)pSelf)->ulNextKeyFrameIndex++;
				break;
		}
	}

	/* 外周線の幅を取得 */
	usPenSize = GetPenSize( ((GFrameAnimation*)pSelf)->pBaseWindow );

	/* 描画更新領域判定初期化 */
	GWGetVmt( GBaseWindow_VMT, ((GFrameAnimation*)pSelf)->pBaseWindow )->GetBounds( ((GFrameAnimation*)pSelf)->pBaseWindow, &grRect);
	if( GWGetVmt( GFrameAnimation_VMT, pSelf )->GetAdvancedAnimationStatus( pSelf ) == TRUE ){
		gbSrc.nX = (short)(grRect.nXmin - GWGetVmt( GBaseWindow_VMT, ((GFrameAnimation*)pSelf)->pBaseWindow )->GetXPosition(((GFrameAnimation*)pSelf)->pBaseWindow));
		gbSrc.nY = (short)(grRect.nYmin - GWGetVmt( GBaseWindow_VMT, ((GFrameAnimation*)pSelf)->pBaseWindow )->GetYPosition(((GFrameAnimation*)pSelf)->pBaseWindow));
		gbSrc.nWidth = (short)(grRect.nXmax - grRect.nXmin + 1);
		gbSrc.nHeight = (short)(grRect.nYmax - grRect.nYmin + 1);
		/* 外周線の幅をパラメータに反映 */
		ReflectPenSizeToSrcParam(&gbSrc, usPenSize);
		GDEffectParamInit(&gbSrc);
	}

	/* フレームアニメーションの更新処理 */
	pEffect = ((GFrameAnimation*)pSelf)->pEffect;
	pKeyFrame = &((GFrameAnimation*)pSelf)->pKeyFrame[((GFrameAnimation*)pSelf)->ulKeyFrameIndex];

	/* キーフレームかまたは表示中の場合はエフェクト処理を実施 */
	if( ((GFrameAnimation*)pSelf)->ulFrameNo ==	pKeyFrame->ulFrameNo ||
		 GWGetVmt( GBaseWindow_VMT, ((GFrameAnimation*)pSelf)->pBaseWindow )->GetVisibleStatus( ((GFrameAnimation*)pSelf)->pBaseWindow ) == TRUE ){
		while( pEffect != NULL ){
			/* エフェクトありからなしになった場合は強制再描画する */
			if( ((GFrameAnimation*)pSelf)->ulLastEnableEffect != pKeyFrame->ulEnableEffect ){
				nChangeEffect = 1;
			}

			if( pKeyFrame->ulEnableEffect & GWGetVmt( GEffect_VMT, pEffect )->GetEffectBit( pEffect ) ){
				if( ((GFrameAnimation*)pSelf)->ulFrameNo ==	pKeyFrame->ulFrameNo ){
					
					nUpdateResult = GWGetVmt( GEffect_VMT, pEffect )->UpdateKeyFrame(
																		pEffect, 
																		((GFrameAnimation*)pSelf)->pBaseWindow,
																		((GFrameAnimation*)pSelf)->ulFrameNo,
																		((GFrameAnimation*)pSelf)->ulKeyFrameIndex,
																		((GFrameAnimation*)pSelf)->ulNextKeyFrameIndex,
																		((GFrameAnimation*)pSelf)->pKeyFrame,
																		(short)((pKeyFrame->ucStyle & GFA_STYLE_INTERPOLATION) ? TRUE : FALSE ),
																		pKeyFrame->usInterpolationID );
				}else if( ((pKeyFrame->ucStyle & GFA_STYLE_INTERPOLATION) != 0) &&
						  ((GFrameAnimation*)pSelf)->ulKeyFrameIndex != 0 &&
						  (((GFrameAnimation*)pSelf)->ulKeyFrameIndex < ((GFrameAnimation*)pSelf)->ulNextKeyFrameIndex) ) {

					nUpdateResult = GWGetVmt( GEffect_VMT, pEffect )->UpdateInbetweenFrame(
																		pEffect,
																		((GFrameAnimation*)pSelf)->pBaseWindow,
																		((GFrameAnimation*)pSelf)->ulFrameNo,
																		((GFrameAnimation*)pSelf)->ulKeyFrameIndex,
																		((GFrameAnimation*)pSelf)->ulNextKeyFrameIndex,
																		((GFrameAnimation*)pSelf)->pKeyFrame,
																		(short)((pKeyFrame->ucStyle & GFA_STYLE_INTERPOLATION) ? TRUE : FALSE ),
																		pKeyFrame->usInterpolationID );
				}
				/*  アップデートの結果が2ならば、キャッシュをフラッシュする必要有り */
				if(nUpdateResult == 2) {
					/*  fCacheFlushフラグをTRUEにする */
					/*  本フラグはgframeanimationpanel_DrawChildlenで使用される */
					((GFrameAnimation*)pSelf)->fCacheFlush = TRUE;
				}
				/*  アップデート結果をnChangeEffectに反映 */
				nChangeEffect |= nUpdateResult;
			}
			pEffect = GWGetVmt( GEffect_VMT, pEffect )->GetNextEffect( pEffect );
		}
	}

	if( nChangeEffect || (((GFrameAnimation*)pSelf)->ucIsFirstFrame != 0 ) ){

		/*=== 描画更新領域取得処理 ===*/
		/* エフェクト処理前矩形を再描画領域に登録 */
		LocalAddRefreshRect(pSelf, &grRect, GW_REFRESH_BGERASE);

		if( GWGetVmt( GFrameAnimation_VMT, pSelf )->GetAdvancedAnimationStatus( pSelf ) == TRUE ){
			/*  2004.09.08 mod by ILC >> */
			if( GWGetVmt( GBaseWindow_VMT, ((GFrameAnimation*)pSelf)->pBaseWindow )->GetVisibleStatus( ((GFrameAnimation*)pSelf)->pBaseWindow ) == TRUE ){ 
				GDEffectParamGet(&gbSrc, &gbDest);
				/* エフェクト処理後矩形取得 */
				GDGetTransformRect(gbSrc, gbDest, &grRefreshRect);
				/* エフェクト処理後矩形を再描画領域に登録 */
				LocalAddRefreshRect(pSelf, &grRefreshRect, GW_REFRESH_BGERASE);
			}
			/*  2004.09.08 mod by ILC << */
		}

		/* 前回の描画領域を再描画領域に登録 */
		if(((GFrameAnimation*)pSelf)->ucIsFirstFrame == 0) {
			/*=== 初回フレーム以外の場合 ===*/
			/* 前回の描画領域を再描画領域に追加 */
			if( !(	(((GFrameAnimation*)pSelf)->ulFrameNo !=	pKeyFrame->ulFrameNo ) &&
					(((pKeyFrame->ucStyle & GFA_STYLE_INTERPOLATION) == 0 ) ||
					(((GFrameAnimation*)pSelf)->ulKeyFrameIndex == 0 ) || 
					(((GFrameAnimation*)pSelf)->ulKeyFrameIndex > ((GFrameAnimation*)pSelf)->ulNextKeyFrameIndex)))){
				LocalAddRefreshRect(pSelf, &(((GFrameAnimation*)pSelf)->grPrevTransformRect), GW_REFRESH_BGERASE);
				LocalAddRefreshRect(pSelf, &(((GFrameAnimation*)pSelf)->grPrevOriginalRect ), GW_REFRESH_BGERASE);
			}
		} else {
			/* 初回フレームの場合 */
			((GFrameAnimation*)pSelf)->ucIsFirstFrame = 0;
		}

		/*=== 今回描画領域の保存 ===*/
		if( GWGetVmt( GFrameAnimation_VMT, pSelf )->GetAdvancedAnimationStatus( pSelf ) == TRUE ){
			/*  2004.09.08 mod by ILC >> */
			if( !(	(GWGetVmt( GBaseWindow_VMT, ((GFrameAnimation*)pSelf)->pBaseWindow )->GetVisibleStatus( ((GFrameAnimation*)pSelf)->pBaseWindow ) == FALSE ) || 
					((((GFrameAnimation*)pSelf)->ulFrameNo !=	pKeyFrame->ulFrameNo ) &&
					(((pKeyFrame->ucStyle & GFA_STYLE_INTERPOLATION) == 0 ) ||
					(((GFrameAnimation*)pSelf)->ulKeyFrameIndex == 0 ) || 
					((((GFrameAnimation*)pSelf)->ulKeyFrameIndex) > ((GFrameAnimation*)pSelf)->ulNextKeyFrameIndex))))){
					((GFrameAnimation*)pSelf)->grPrevTransformRect = grRefreshRect;
					((GFrameAnimation*)pSelf)->grPrevOriginalRect = grRect;

					GWGetVmt( GBaseWindow_VMT, ((GFrameAnimation*)pSelf)->pBaseWindow )->MessageProcedure( ((GFrameAnimation*)pSelf)->pBaseWindow, GM_SETTRANSFORMBOUNDS, (long)&grRefreshRect, 0 );
			}
			/*  2004.09.08 mod by ILC << */
		}else{
			/*=== 描画更新領域取得処理 ===*/
			GWGetVmt( GBaseWindow_VMT, ((GFrameAnimation*)pSelf)->pBaseWindow )->GetBounds( ((GFrameAnimation*)pSelf)->pBaseWindow, &grRect);

			/* エフェクト処理前矩形を再描画領域に登録 */
			LocalAddRefreshRect(pSelf, &grRect, GW_REFRESH_BGERASE);
		}

	/*  2004.10.02 mod by ILC >> */
	}
	/*  2004.10.02 mod by ILC << */

	if(((GFrameAnimation*)pSelf)->ulFrameNo == pKeyFrame->ulFrameNo) {
		nResult = (short)(nResult | GFA_UPDATE_KEYFRAME);
	}

UpdateFrame_LABEL00:
	/*  動作停止か確認 */
	if( ((GFrameAnimation*)pSelf)->ulFrameNo ==	pKeyFrame->ulFrameNo ){
		if( (GFA_FRAME_TYPE_LAST == pKeyFrame->ucFrameType) ){
			/*  繰り返し回数を1増加させる */
			GWGetVmt( GFrameAnimation_VMT, pSelf )->IncrementRepeatCount( pSelf );

			/* 最長フレームの場合は、繰り返し処理を実施する */
			if( GWGetVmt( GFrameAnimation_VMT, pSelf )->GetLongestStatus( pSelf ) == TRUE ) {
			/*  繰り返しの確認 */
				if(((GFrameAnimation*)pSelf)->ucRepeatType != GFA_REPEAT_TYPE_ONETIME) {
					return (short)(nResult | GFA_UPDATE_REPEAT);
				} else {
					GWGetVmt( GFrameAnimation_VMT, pSelf )->SetStatus( pSelf, GFA_STATUS_END );
					return (short)(nResult | GFA_UPDATE_END);
				}
			}
		}
		if( (GFA_FRAME_TYPE_STOP == pKeyFrame->ucFrameType) ||	/*  動作停止フレームか */
				(GFA_FRAME_TYPE_LAST == pKeyFrame->ucFrameType) ){	/*  最終フレームの場合は */
			/*  動作停止 */
/* 			GWGetVmt( GFrameAnimation_VMT, pSelf )->SetStatus( pSelf, GFA_STATUS_STOP ); */
			GWGetVmt( GFrameAnimation_VMT, pSelf )->SetStatus( pSelf, GFA_STATUS_END );

			if( GWGetVmt( GFrameAnimation_VMT, pSelf )->GetLongestStatus( pSelf ) == TRUE ) {
				/*  動作停止のため停止コールバック呼出し */
				pParent = GWGetVmt( GBaseWindow_VMT, ((GFrameAnimation*)pSelf)->pBaseWindow)->GetParent( ((GFrameAnimation*)pSelf)->pBaseWindow );
				if( pParent != NULL ){
					if(GFA_FRAME_TYPE_LAST == pKeyFrame->ucFrameType || GFA_FRAME_TYPE_STOP == pKeyFrame->ucFrameType){
						ucUParam = TRUE;
					} else{
						ucUParam = FALSE;
					}
					GWGetVmt( GBaseWindow_VMT, pParent )->CallBackMessageProcedure( pParent, GM_CB_ONSTOPFRAME, GWGetVmt( GBaseWindow_VMT, ((GFrameAnimation*)pSelf)->pBaseWindow )->GetID( ((GFrameAnimation*)pSelf)->pBaseWindow ), ulFrameNo, ucUParam );
				}
			}
		}
	}
	return (short)(nResult | GFA_UPDATE_NORMAL);
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	繰り返し状態を確認。
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;			:オブジェクト
 *
 *	<return>		:	FALSE:繰り返しなし
 *						TRUE:繰り返しあり
 *
 *	<description>	:	フレームアニメーションの繰り返し状態を確認する。
 *
 */
short GFrameAnimation_Repeat( void *pSelf )
{
	short nRet = FALSE;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	switch( ((GFrameAnimation*)pSelf)->ucRepeatType ){
		case GFA_REPEAT_TYPE_ONETIME:
/* 			GWGetVmt( GFrameAnimation_VMT, pSelf )->SetStatus( pSelf, GFA_STATUS_STOP ); */
			GWGetVmt( GFrameAnimation_VMT, pSelf )->SetStatus( pSelf, GFA_STATUS_END );
			/*  1回のみ */
			((GFrameAnimation*)pSelf)->ulKeyFrameIndex = ((GFrameAnimation*)pSelf)->ulNextKeyFrameIndex;
			break;
		case GFA_REPEAT_TYPE_TIMES:
			/*  回数指定 */
			if( ((GFrameAnimation*)pSelf)->ulRepeatCount < ((GFrameAnimation*)pSelf)->ucRepeatTimes ){
				((GFrameAnimation*)pSelf)->ulFrameNo = 0;
				((GFrameAnimation*)pSelf)->ulNextKeyFrameIndex = 0;
				if(GWGetVmt( GFrameAnimation_VMT, pSelf )->GetStatus( pSelf ) != GFA_STATUS_STOP ) {
					GWGetVmt( GFrameAnimation_VMT, pSelf )->SetStatus( pSelf, GFA_STATUS_RUN );
				}
				nRet = TRUE;
				if( ((GFrameAnimation*)pSelf)->ulFrameNo == ((GFrameAnimation*)pSelf)->pKeyFrame[((GFrameAnimation*)pSelf)->ulNextKeyFrameIndex].ulFrameNo ){
					((GFrameAnimation*)pSelf)->ulKeyFrameIndex = ((GFrameAnimation*)pSelf)->ulNextKeyFrameIndex;
					if( ((GFrameAnimation*)pSelf)->pKeyFrame[((GFrameAnimation*)pSelf)->ulNextKeyFrameIndex].ucFrameType != GFA_FRAME_TYPE_STOP &&
						((GFrameAnimation*)pSelf)->pKeyFrame[((GFrameAnimation*)pSelf)->ulNextKeyFrameIndex].ucFrameType != GFA_FRAME_TYPE_LAST ){
						((GFrameAnimation*)pSelf)->ulNextKeyFrameIndex++;
					}
				}
			}else{
				GWGetVmt( GFrameAnimation_VMT, pSelf )->SetStatus( pSelf, GFA_STATUS_STOP );
				((GFrameAnimation*)pSelf)->ulKeyFrameIndex = ((GFrameAnimation*)pSelf)->ulNextKeyFrameIndex;
			}
			break;
		case GFA_REPEAT_TYPE_ENDLESS:
/* 			if(GWGetVmt( GFrameAnimation_VMT, pSelf )->GetStatus( pSelf ) != GFA_STATUS_STOP ) { */
			if(GWGetVmt( GFrameAnimation_VMT, pSelf )->GetStatus( pSelf ) == GFA_STATUS_END ) {
				GWGetVmt( GFrameAnimation_VMT, pSelf )->SetStatus( pSelf, GFA_STATUS_RUN );
			}
			nRet = TRUE;
			/*  繰り返し */
			((GFrameAnimation*)pSelf)->ulFrameNo = 0;
			((GFrameAnimation*)pSelf)->ulNextKeyFrameIndex = 0;
			if( ((GFrameAnimation*)pSelf)->ulFrameNo == ((GFrameAnimation*)pSelf)->pKeyFrame[((GFrameAnimation*)pSelf)->ulNextKeyFrameIndex].ulFrameNo ){
				((GFrameAnimation*)pSelf)->ulKeyFrameIndex = ((GFrameAnimation*)pSelf)->ulNextKeyFrameIndex;
					if( ((GFrameAnimation*)pSelf)->pKeyFrame[((GFrameAnimation*)pSelf)->ulKeyFrameIndex].ucFrameType != GFA_FRAME_TYPE_STOP &&
						((GFrameAnimation*)pSelf)->pKeyFrame[((GFrameAnimation*)pSelf)->ulKeyFrameIndex].ucFrameType != GFA_FRAME_TYPE_LAST ){
						((GFrameAnimation*)pSelf)->ulNextKeyFrameIndex++;
					}
			}
			break;
		default:
			break;
	}

	return nRet;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	繰り返し回数を増加。
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;			:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションの繰り返し回数を1増やす。
 *
 */
void GFrameAnimation_IncrementRepeatCount( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

/* 	if( ((GFrameAnimation*)pSelf)->ucRepeatType == GFA_REPEAT_TYPE_TIMES ){ */
		((GFrameAnimation*)pSelf)->ulRepeatCount++;
/* 	} */
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	メモリ情報設定
 *
 *	<parameter>		:	void *pSelf;			:オブジェクト
 *						unsigned char ucType;	:メモリ管理情報種類
 *						unsigned char ucPlane;	:メモリ管理情報プレーン	
 *
 *	<return>		:	なし
 *
 *	<description>	:	本オブジェクトで使用するメモリ管理情報を設定する。
 *
 */
void GFrameAnimation_SetMemorySpace( void * pSelf, unsigned char ucType, unsigned char ucPlane )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	((GFrameAnimation*)pSelf)->ucMemorySpaceType = ucType;
	((GFrameAnimation*)pSelf)->ucMemorySpacePlane = ucPlane;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	メモリ情報取得
 *
 *	<parameter>		:	void *pSelf;			:オブジェクト
 *						unsigned char *ucType;	:メモリ管理情報種類
 *						unsigned char *ucPlane;	:メモリ管理情報プレーン	
 *
 *	<return>		:	なし
 *
 *	<description>	:	本オブジェクトで使用するメモリ管理取得を設定する。
 *
 */
void GFrameAnimation_GetMemorySpace( void * pSelf, unsigned char *ucType, unsigned char *ucPlane )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (ucType == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (ucPlane == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	*ucType = ((GFrameAnimation*)pSelf)->ucMemorySpaceType;
	*ucPlane = ((GFrameAnimation*)pSelf)->ucMemorySpacePlane;
}


/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	削除処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの削除処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GFrameAnimation_Delete( void* pSelf )
{
	unsigned char ucType,ucPlane;
	GEffect *pEffect,*pNext;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( GFA_STATUS_RUN == GWGetVmt( GFrameAnimation_VMT, pSelf )->GetStatus( pSelf ) ){
		GWGetVmt( GFrameAnimation_VMT, pSelf )->SetStatus( pSelf, GFA_STATUS_STOP );
	}

	pEffect = ((GFrameAnimation*)pSelf)->pEffect;

	while( pEffect != NULL ){
		pNext = GWGetVmt( GEffect_VMT, pEffect )->GetNextEffect( pEffect );
		GWGetVmt( GEffect_VMT, pEffect )->GetMemorySpace( pEffect, &ucType, &ucPlane );
		GWGetVmt( GScreen_VMT, GWGetScreen() )->SetMemorySpace( GWGetScreen(), ucType, ucPlane );
		GWGetVmt( GEffect_VMT, pEffect )->Delete( pEffect );
		GMMemoryFree( ucType, ucPlane, pEffect );
		pEffect = pNext;
	}
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	最終フレーム番号取得
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対応するキーフレーム情報の最終フレーム番号を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
unsigned long GFrameAnimation_GetLastFrameNo( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	/* フレームアニメーションの更新処理 */
	return ((GFrameAnimation*)pSelf)->ulLastFrameNo;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	最長アニメーション状態設定
 *
 *	<parameter>		:	(i)void *pSelf;				:オブジェクト
 *						(i)unsigned char ucStatus;	:最長状態(TRUE/FALSE)
 *
 *	<return>		:	なし
 *
 *	<description>	:	現オブジェクトが最長アニメーションかどうかを設定する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GFrameAnimation_SetLongestStatus( void* pSelf, unsigned char ucStatus )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	((GFrameAnimation*)pSelf)->ucIsLongestAnimation = ucStatus;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	最長アニメーション状態取得
 *
 *	<parameter>		:	(i)void *pSelf;				:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	現オブジェクトが最長アニメーションかどうかを取得する
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
unsigned char GFrameAnimation_GetLongestStatus( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	return ((GFrameAnimation*)pSelf)->ucIsLongestAnimation;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	描画前エフェクト処理呼出し
 *
 *	<parameter>		:	(i)void *pSelf;			:オブジェクト
 *					:	(i)GWDC *pDC;			:デバイスコンテキスト
 *					:	(i)GBitBltSrc *gbSrc;	:BitBlt元パラメータ
 *					:	(i)GBitBltDest *gbSrc;	:BitBlt先パラメータ
 *
 *	<return>		:	なし
 *
 *	<description>	:	描画前のエフェクト処理を呼び出す
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
short GFrameAnimation_BeforePaint( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest )
{
	GKeyFrameProperty *pKeyFrame;
	GEffect *pEffect;
	short nResult = TRUE;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (gbSrc == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (gbDest == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* フレームアニメーションの更新処理 */
	pEffect = ((GFrameAnimation*)pSelf)->pEffect;
	pKeyFrame = &((GFrameAnimation*)pSelf)->pKeyFrame[((GFrameAnimation*)pSelf)->ulKeyFrameIndex];
	while( pEffect != NULL ){
		if( pKeyFrame->ulEnableEffect & GWGetVmt( GEffect_VMT, pEffect )->GetEffectBit( pEffect ) ){
			if(GWGetVmt( GEffect_VMT, pEffect )->BeforePaint( pEffect, 
															  pDC,
															  gbSrc,
															  gbDest) == FALSE) {
				nResult = FALSE;
			}
		}
		pEffect = GWGetVmt( GEffect_VMT, pEffect )->GetNextEffect( pEffect );
	}

	return nResult;
}


/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	描画後エフェクト処理呼出し
 *
 *	<parameter>		:	(i)void *pSelf;			:オブジェクト
 *					:	(i)GWDC *pDC;			:デバイスコンテキスト
 *					:	(i)GBitBltSrc *gbSrc;	:BitBlt元パラメータ
 *					:	(i)GBitBltDest *gbSrc;	:BitBlt先パラメータ
 *
 *	<return>		:	なし
 *
 *	<description>	:	描画後のエフェクト処理を呼び出す
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
short GFrameAnimation_AfterPaint( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest )
{
	GKeyFrameProperty *pKeyFrame;
	GEffect *pEffect;
	short nResult = TRUE;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (gbSrc == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (gbDest == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* フレームアニメーションの更新処理 */
	pEffect = ((GFrameAnimation*)pSelf)->pEffect;
	pKeyFrame = &((GFrameAnimation*)pSelf)->pKeyFrame[((GFrameAnimation*)pSelf)->ulKeyFrameIndex];
	while( pEffect != NULL ){
		if( pKeyFrame->ulEnableEffect & GWGetVmt( GEffect_VMT, pEffect )->GetEffectBit( pEffect ) ){
			if(GWGetVmt( GEffect_VMT, pEffect )->AfterPaint( pEffect, 
															 pDC,
															 gbSrc,
															 gbDest) == FALSE) {
				nResult = FALSE;
			};
		}
		pEffect = GWGetVmt( GEffect_VMT, pEffect )->GetNextEffect( pEffect );
	}

	return nResult;
}

/*
 *	<histroy>		:	1.60	K. Hara		関数作成	(2005.07.21)
 *
 *	<summary>		:	キャッシュフラッシュ要か否かを取得
 *
 *	<parameter>		:	(i) void *pSelf;	:自オブジェクトへのポインタ
 *
 *	<return>		:	TRUE  : フラッシュ要
 *						FALSE : フラッシュ不要
 *
 *	<description>	:	アニメーション用のイメージキャッシュのフラッシュが
 *						必要か否かを返す
 *
 */
short GFrameAnimation_IsCacheFlush( void *pSelf )
{
	if(((GFrameAnimation *)pSelf)->fCacheFlush) {
		((GFrameAnimation *)pSelf)->fCacheFlush = FALSE;
		return TRUE;
	}
	else {
		return FALSE;
	}
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	自動再生状態の設定
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *						(i)unsigned char ucStatus;				:自動再生状態(FALSE:しない、TRUE:する)
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションの自動再生状態を設定する。
 *
 */
void GFrameAnimation_SetAdvancedAnimationStatus( void *pSelf, unsigned char ucStatus )
{
	GWGetVmt( GFrameAnimation_VMT, pSelf)->SetStyleStatus( pSelf, GFA_STYLE_ADVANCED_ANIMATION, ucStatus );
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	自動再生状態の取得
 *
 *	<parameter>		:	(i)GFrameAnimation* pSelf;				:オブジェクト
 *
 *	<return>		:	自動再生状態
 *							FALSE:しない
 *							TRUE:する
 *
 *	<description>	:	フレームアニメーションの自動再生状態を取得する。
 *
 */
unsigned char GFrameAnimation_GetAdvancedAnimationStatus( void *pSelf )
{
	return 	GWGetVmt( GFrameAnimation_VMT, pSelf)->GetStyleStatus( pSelf, GFA_STYLE_ADVANCED_ANIMATION );
}

/*
 *	<summary>		:	図形の外周線の幅を取得する
 *
 *	<parameter>		:	(i) GBaseWindow *pObject;	- 対象オブジェクト
 *
 *	<return>		:	外周線の幅[ピクセル]
 *
 *	<description>	:	オブジェクトのタイプを判定し、図形(GSHAPE_BASE/GLINESHAPE_BASE)だった
 *						場合には外周線の幅をオブジェクトから取得して戻り値として返す
 *						図形でない場合には外周線がないので必ず0を戻り値として返す
 *
 *	<histroy>		:  	2005.03.02	K. Hara
 *						- 新規作成
 *
 */
static unsigned short GetPenSize(GBaseWindow *pObject)
{
	unsigned short	usType;
	GColor			gcPenColor;		/* 外周線の色	*/
	unsigned short	usPenSize = 0;	/* 外周線の幅	*/

	/* 外周線の幅を取得 */
	usType = (unsigned short)(GWGetVmt(GBaseWindow_VMT, pObject)->GetType(pObject) & 0xF000);
															/* 最上位バイトのみ使用 */
	if(usType == GSHAPE_BASE) {
		/* 図形オブジェクトの場合 */
		gcPenColor = GWGetVmt(GShape_VMT, pObject)->GetPenColor(pObject);
															/* 外周線の色取得		*/
		if(gcPenColor != NO_DRAW_COLOR) {	/* 外周線の色が NO_DRAW_COLOR の場合は外周線なし		*/
			usPenSize = GWGetVmt(GShape_VMT, pObject)->GetPenSize(pObject);
		}
	}
	else if(usType == GLINESHAPE_BASE) {
		/* 線図形オブジェクトの場合 */
		gcPenColor = GWGetVmt(GLineShape_VMT, pObject)->GetPenColor(pObject);
															/* 外周線の色取得		*/
		if(gcPenColor != NO_DRAW_COLOR) {	/* 外周線の色が NO_DRAW_COLOR の場合は外周線なし		*/
			usPenSize = GWGetVmt(GLineShape_VMT, pObject)->GetPenSize(pObject);
		}
	}

	return usPenSize;
}

/*
 *	<summary>		:	外周線の幅をGBitBltSrcに反映
 *
 *	<parameter>		:	(i/o) GBitBltSrc *ptSrcParam;	- GBitBltSrc構造体
 *						(i)   unsigned short usPenSize;	- 外周線の幅
 *
 *	<return>		:	なし
 *
 *	<description>	:	指定されたGBitBltSrc構造体内の座標値要素にに
 *						外周線の幅を反映する
 *
 *						【外周線に関する注意点】
 *						1.外周線の幅が奇数の場合は内/外均等に外周線が引かれる
 *						2.外周線の幅が偶数の場合には外側が1ピクセル太く引かれる
 *						3.polygon描画のロジックの問題(最終ラスタが描画されない)
 *						  で天地が1ピクセル足りなくなる
 *
 *	<histroy>		:  	2005.03.03	K. Hara
 *						- 新規作成
 *
 *						2005.03.24	K. Hara
 *						- 問題点3.を考慮した為にアニメーション時の表示サイズが
 *						  若干小さくなってしまっていた不具合を対策
 *
 */
static void ReflectPenSizeToSrcParam(GBitBltSrc *ptSrcParam, unsigned short usPenSize)
{
	short	sHalfSize;

	sHalfSize = (short)(usPenSize/2);

	ptSrcParam->nOriginX = (short)sHalfSize;
	ptSrcParam->nDrawWidth  = (short)(ptSrcParam->nWidth +(sHalfSize*2));

	ptSrcParam->nOriginY = (short)sHalfSize;
	ptSrcParam->nDrawHeight = (short)(ptSrcParam->nHeight+(sHalfSize*2));

	return;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域再描画領域登録
 *
 *	<parameter>		:	(i)GRect *pRefreshRect;	:再描画を行う領域
 *						(i)short fErase;		:背景描画有無
 *
 *	<return>		:	なし
 *
 *	<description>	:	再描画矩形領域を設定する
 *						pRefreshRectは親オブジェトの座標系なので
 *						強制的に補正をかけてから親オブジェクトの
 *						AddRefreshRectを呼出す
 *
 */
static void LocalAddRefreshRect(void *pSelf, GRect *pRefreshRect, short fErase)
{
	GRect	grRect;		/* 補正後の矩形値			*/
	GPoint	gpPos;		/* 親オブジェクト表示位置	*/
	GBaseWindow *	pBaseWindow = ((GFrameAnimation*)pSelf)->pBaseWindow;
						/*							*/

	/* 親オブジェクトの座標系に合わせて補正をかける	*/
	grRect = *pRefreshRect;

	GWGetVmt(GBaseWindow_VMT, pBaseWindow)->GetPosition(pBaseWindow, &gpPos);
	GROffsetRect(&grRect, (short)-gpPos.nX, (short)-gpPos.nY);

	/* 再描画矩形を登録する	*/
	GWGetVmt(GBaseWindow_VMT, pBaseWindow)->AddRefreshRect(pBaseWindow, &grRect, fErase);
}
