#include <stdlib.h>
#include <string.h>
#include <gcframeanimation.hpp>
#include <gcframeanimationscreen.hpp>
#include <gcshape.hpp>
#include <gclineshape.hpp>
#include <gprivate.h>

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	コンストラクタ
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	コンストラクタ
 *						オブジェクトの種類の設定を行う。
 */
GCFrameAnimation::GCFrameAnimation()
{
	GCFrameAnimation::m_usID = 0;
	GCFrameAnimation::m_ucStyle = 0;
	GCFrameAnimation::m_ucRepeatType = 0;
	GCFrameAnimation::m_ucRepeatTimes = 0;
	GCFrameAnimation::m_ucEffectNum = 0;
	GCFrameAnimation::m_ucIsFirstFrame = 0;
	GCFrameAnimation::m_ucReserve1 = 0;
	GCFrameAnimation::m_ulKeyFrameNum = 0;
	GCFrameAnimation::m_pKeyFrame = NULL;
	GCFrameAnimation::m_ulEnableEffect = 0;
	GCFrameAnimation::m_pEffect = NULL;
	GCFrameAnimation::m_ulInitialFrameNum = 0;
	GCFrameAnimation::m_ulStopFrameNum = 0;
	GCFrameAnimation::m_ulLastFrameNo = 0;
	GCFrameAnimation::m_ulNormalKeyFrameNum = 0;
	GCFrameAnimation::m_ucStatus = 0;
	GCFrameAnimation::m_ulRepeatCount = 0;
	GCFrameAnimation::m_ucMemorySpaceType = 0;
	GCFrameAnimation::m_ucMemorySpacePlane = 0;
	GCFrameAnimation::m_pBaseWindow = NULL;
	GDMZeroClear( (void*)&(GCFrameAnimation::m_grPrevOriginalRect), sizeof(GRect) );
	GDMZeroClear( (void*)&(GCFrameAnimation::m_grPrevTransformRect), sizeof(GRect) );

	GCFrameAnimation::m_pPrevFrameAnimation = NULL;
	GCFrameAnimation::m_pNextFrameAnimation = NULL;
	GCFrameAnimation::m_ulKeyFrameIndex = 0;
	GCFrameAnimation::m_ulNextKeyFrameIndex = 0;
	GCFrameAnimation::m_ulFrameNo = 0xFFFFFFFF;
/* GENIFA-5 カラーモードを通常に戻しても無視される 2005/2/7 >> */
	GCFrameAnimation::m_ulLastEnableEffect = 0;
/* GENIFA-5 カラーモードを通常に戻しても無視される 2005/2/7 << */
	GCFrameAnimation::m_fCacheFlush = FALSE;

	GCFrameAnimation::m_ucIsLongestAnimation = FALSE;
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	デストラクタ
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	デストラクタ
 */
GCFrameAnimation::~GCFrameAnimation()
{
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	イベントメッセージプロシージャ
 *
 *	<parameter>		:	(i)unsigned short usMessage;	イベントメッセージ
 *						(i)long lLParam;		付加情報下位
 *						(i)long lUParam;		付加情報上位
 *
 *	<return>		:	-1:		対応するイベントが存在しない。
 *						0以上:	イベントに依存
 *
 *	<description>	:	外部からのイベントメッセージの振り分けを行い、
 *						対応関数の呼び出しを行っている。
 *						GCControlでは無処理である。
 *						
 *						汎用イベントの振分処理は、
 *						GCDefMsg( message, method )
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassMP( GCFrameAnimation )
GCEndClassMP()


/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	コールバックイベントメッセージプロシージャ
 *
 *	<parameter>		:	(i)unsigned short usMessage;	イベントメッセージ
 *						(i)unsigned short usID;	子オブジェクトのID
 *						(i)long lLParam;		付加情報下位
 *						(i)long lUParam;		付加情報上位
 *
 *	<return>		:	-1:		対応するイベントが存在しない。
 *						0以上:	イベントに依存
 *
 *	<description>	:	外部からのコールバックメッセージの振り分けを行
 *						い、対応関数の呼び出しを行っている。
 *						GCControlでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GDefCBMsg( message, id, method )
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassCBMP( GCFrameAnimation )
GCEndClassCBMP()

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	生成処理
 *
 *	<parameter>		:	(i)GCBaseWindow *pParent;	:親オブジェクトへのポインタ
 *
 *	<return>		:	FALSE	:生成失敗
 *						TRUE	:生成成功
 *
 *	<description>	:	オブジェクトの生成処理を行う。
 */
short GCFrameAnimation::Create( GCBaseWindow* pBaseWindow )
{
	GCFrameAnimation::m_pBaseWindow = pBaseWindow;
	Reset();

	GCFrameAnimation::m_ucIsFirstFrame = 1;

	if( GCFrameAnimation::m_pBaseWindow ){
		if( GetAdvancedAnimationStatus() == TRUE ){
			m_pBaseWindow->SetStyleStatus( GW_STYLE_ADVANCEDANIMATION, TRUE );
		}else{
			m_pBaseWindow->SetStyleStatus( GW_STYLE_ADVANCEDANIMATION, FALSE );
		}
	}

	return TRUE;
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	双方向リストの直前オブジェクト設定
 *
 *	<parameter>		:	(i)GFrameAnimation* pFrameAnimation;	:直前オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	双方向リストの直前オブジェクトを設定する。
 *
 */
void GCFrameAnimation::SetPrevFrameAnimation(  GCFrameAnimation* pFrameAnimation )
{
	GCFrameAnimation::m_pPrevFrameAnimation = pFrameAnimation;
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	双方向リストの直前オブジェクト取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	双方向リストの直前オブジェクトへのポインタ
 *
 *	<description>	:	双方向リストの直前オブジェクトを取得する。
 *
 */
GCFrameAnimation* GCFrameAnimation::GetPrevFrameAnimation()
{
	return GCFrameAnimation::m_pPrevFrameAnimation;
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	双方向リストの直後オブジェクト設定
 *
 *	<parameter>		:	(i)GFrameAnimation* pFrameAnimation;	:直後オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	双方向リストの直後オブジェクトを設定する。
 *
 */
void GCFrameAnimation::SetNextFrameAnimation( GCFrameAnimation* pFrameAnimation )
{
	GCFrameAnimation::m_pNextFrameAnimation = pFrameAnimation;
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	双方向リストの直後オブジェクト取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	双方向リストの直後オブジェクトへのポインタ
 *
 *	<description>	:	双方向リストの直後オブジェクトを取得する。
 *
 */
GCFrameAnimation* GCFrameAnimation::GetNextFrameAnimation()
{
	return GCFrameAnimation::m_pNextFrameAnimation;
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)const GFrameAnimationProperty *pImport;
 *											:フレームアニメーションプロパティへのポインタ
 *
 *	<return>		:	FALSE:	取り込み失敗
 *						TRUE:	取り込み成功
 *
 *	<description>	:	プロパティ設定をGFrameAnimationオブジェクトの設定とし
 *						て取り込む。
 *
 *	<exception>		:	pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCFrameAnimation::ImportProperty( const GFrameAnimationProperty *pProperty )
{
	unsigned char ucType,ucPlane;
	unsigned short usEffect;
	GCEffect *pEffect;

#ifdef CHECK_PARAMETER
	if (pProperty == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError( GERROR_BAD_PARAMETER );
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GCFrameAnimation::m_usID = pProperty->usID;
	GCFrameAnimation::m_ucStyle = pProperty->ucStyle;
	GCFrameAnimation::m_ucRepeatType = pProperty->ucRepeatType;
	GCFrameAnimation::m_ucRepeatTimes = pProperty->ucRepeatTimes;
	GCFrameAnimation::m_ulKeyFrameNum = pProperty->ulKeyFrameNum;
	GCFrameAnimation::m_pKeyFrame = (GKeyFrameProperty *)pProperty->pKeyFrame;
	GCFrameAnimation::m_ucEffectNum = pProperty->ucEffectNum;
	GCFrameAnimation::m_ulEnableEffect = pProperty->ulEnableEffect;

	GCFrameAnimation::m_ulLastFrameNo = pProperty->pKeyFrame[pProperty->ulKeyFrameNum - 1].ulFrameNo;

	// エフェクトの登録
	for( usEffect = 0; usEffect < GCFrameAnimation::m_ucEffectNum; usEffect++ ){
		pEffect = (GCEffect*)((GCFrameAnimationScreen*)GCWGetScreen())->CreateFrameAnimationInstance(
																pProperty->pvEffect[usEffect].usType, 
																(void *)&pProperty->pvEffect[usEffect], 
																GCFrameAnimation::m_ulKeyFrameNum, 
																GCFrameAnimation::m_pKeyFrame, 
																GCFrameAnimation::m_ucMemorySpaceType,  
																GCFrameAnimation::m_ucMemorySpacePlane );
		if( pEffect ){
			AddEffect( pEffect ); 
			if( pEffect->Create() == FALSE )
			{
				pEffect->GetMemorySpace( &ucType, &ucPlane );
				GCWGetScreen()->SetMemorySpace( ucType, ucPlane );
				pEffect->Delete();
				GMMemoryFree( ucType, ucPlane, pEffect );
			}
		}
	}

	return TRUE;
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	対応するコントロール・図形IDの設定
 *
 *	<parameter>		:	(i)unsigned short usID;					:コントロール・図形ID
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションが対応するコントロール・図形IDを設定する。
 *
 */
void GCFrameAnimation::SetID( unsigned short usID )
{
	GCFrameAnimation::m_usID = usID;
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	対応するコントロール・図形IDの取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	コントロール・図形ID
 *
 *	<description>	:	フレームアニメーションが対応するコントロール・図形IDを取得する。
 *
 */
unsigned short GCFrameAnimation::GetID()
{
	return GCFrameAnimation::m_usID;
}
/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	自動再生状態の設定
 *
 *	<parameter>		:	(i)unsigned char ucStatus;				:自動再生状態(FALSE:しない、TRUE:する)
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションの自動再生状態を設定する。
 *
 */
void GCFrameAnimation::SetAutoPlayStatus( unsigned char ucStatus )
{
	SetStyleStatus( GFA_STYLE_AUTOPLAY, ucStatus );
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	自動再生状態の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	自動再生状態
 *							FALSE:しない
 *							TRUE:する
 *
 *	<description>	:	フレームアニメーションの自動再生状態を取得する。
 *
 */
unsigned char GCFrameAnimation::GetAutoPlayStatus()
{
	return 	GetStyleStatus( GFA_STYLE_AUTOPLAY );
}
/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	補間状態の設定
 *
 *	<parameter>		:	(i)unsigned char ucStatus;	:補間状態(FALSE:しない、TRUE:する)
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションの補間状態を設定する。
 *
 */
void GCFrameAnimation::SetInterpolationStatus( unsigned char ucStatus )
{
	SetStyleStatus( GFA_STYLE_INTERPOLATION, ucStatus );
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	補間状態の取得
 *
 *	<parameter>		:	なし
 *	<return>		:	補間状態
 *							FALSE:しない
 *							TRUE:する
 *
 *	<description>	:	フレームアニメーションの補間状態を取得する。
 *
 */
unsigned char GCFrameAnimation::GetInterpolationStatus()
{
	return GetStyleStatus( GFA_STYLE_INTERPOLATION );
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	フレームアニメーション形状の状態の設定
 *
 *	<parameter>		:	(i)unsigned char ucStyle;	:形状
 *						(i)unsigned char ucStatus;	:状態(FALSE:しない、TRUE:する)
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションの形状の状態を設定する。
 *
 */
void GCFrameAnimation::SetStyleStatus( unsigned char ucStyle, unsigned char ucStatus )
{

	if( ucStatus == FALSE )
		GCFrameAnimation::m_ucStyle &= ~ucStyle;
	else if( ucStatus == TRUE )
		GCFrameAnimation::m_ucStyle |= ucStyle;
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	フレームアニメーション形状の状態の取得
 *
 *	<parameter>		:	(i)unsigned char ucStyle;				:形状
 *
 *	<return>		:	状態
 *							FALSE:しない
 *							TRUE:する
 *
 *	<description>	:	フレームアニメーションの形状の状態を取得する。
 *
 */
unsigned char GCFrameAnimation::GetStyleStatus( unsigned char ucStyle )
{
	if((GCFrameAnimation::m_ucStyle & ucStyle) == 0 ){
		return FALSE;
	}
	return TRUE;
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	フレームアニメーションの繰り返し方法の設定
 *
 *	<parameter>		:	(i)unsigned char ucType;	:繰り返し方法
 *														GFA_REPEAT_TYPE_ONETIME:	1回のみ
 *														GFA_REPEAT_TYPE_TIMES:		回数指定
 *														GFA_REPEAT_TYPE_ENDLESS:	繰り返し
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションの繰り返し方法を設定する。
 *
 */
void GCFrameAnimation::SetRepeatType( unsigned char ucType )
{
	GCFrameAnimation::m_ucRepeatType = ucType;
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	フレームアニメーションの繰り返し方法の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	繰り返し方法
 *						GFA_REPEAT_TYPE_ONETIME:	1回のみ
 *						GFA_REPEAT_TYPE_TIMES:		回数指定
 *						GFA_REPEAT_TYPE_ENDLESS:	繰り返し
 *
 *	<description>	:	フレームアニメーションの繰り返し方法を取得する。
 *
 */
unsigned char GCFrameAnimation::GetRepeatType()
{
	return GCFrameAnimation::m_ucRepeatType;
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	フレームアニメーションの繰り返し回数の設定
 *
 *	<parameter>		:	(i)unsigned char ucTimes;		:繰り返し回数
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションの繰り返し回数を設定する。
 *
 */
void GCFrameAnimation::SetRepeatTimes( unsigned char ucTimes )
{
	GCFrameAnimation::m_ucRepeatTimes = ucTimes;
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	フレームアニメーションの繰り返し回数の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	繰り返し回数
 *
 *	<description>	:	フレームアニメーションの繰り返し回数を取得する。
 *
 */
unsigned char GCFrameAnimation::GetRepeatTimes()
{
	return GCFrameAnimation::m_ucRepeatTimes;
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	フレームアニメーションのキーフレーム数の設定
 *
 *	<parameter>		:	(i)unsigned long ulKeyFrameNum;	:キーフレーム数
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションのキーフレーム数を設定する。
 *
 */
void GCFrameAnimation::SetKeyFrameNum( unsigned long ulKeyFrameNum )
{
	GCFrameAnimation::m_ulKeyFrameNum = ulKeyFrameNum;
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	フレームアニメーションのキーフレーム数の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	キーフレーム数
 *
 *	<description>	:	フレームアニメーションのキーフレーム数を取得する。
 *
 */
unsigned long GCFrameAnimation::GetKeyFrameNum()
{
	return GCFrameAnimation::m_ulKeyFrameNum;
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	フレームアニメーションのキーフレームの設定
 *
 *	<parameter>		:	(i)GKeyFrameProperty *pKeyFrameProperty;:キーフレーム情報へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションのキーフレームを設定する。
 *
 */
void GCFrameAnimation::SetKeyFrame( GKeyFrameProperty *pKeyFrameProperty )
{
	GCFrameAnimation::m_pKeyFrame = pKeyFrameProperty;
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	フレームアニメーションのキーフレームの取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	キーフレーム情報
 *
 *	<description>	:	フレームアニメーションのキーフレームを取得する。
 *
 */
GKeyFrameProperty* GCFrameAnimation::GetKeyFrame()
{
	return GCFrameAnimation::m_pKeyFrame;
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	フレームアニメーションのエフェクト数の設定
 *
 *	<parameter>		:	(i)GKeyFrameProperty *pKeyFrameProperty;:エフェクト数
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションのエフェクト数を設定する。
 *
 */
void GCFrameAnimation::SetEffectNum( unsigned char ucEffectNum )
{
	GCFrameAnimation::m_ucEffectNum = ucEffectNum;
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	フレームアニメーションのエフェクト数の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	エフェクト数
 *
 *	<description>	:	フレームアニメーションのエフェクト数を取得する。
 *
 */
unsigned char GCFrameAnimation::GetEffectNum()
{
	return GCFrameAnimation::m_ucEffectNum;
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	エフェクトの追加
 *
 *	<parameter>		:	(i)GEffect *pEffect;	:追加するエフェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	エフェクトを追加する。
 */
void GCFrameAnimation::AddEffect( GCEffect* pAddEffect )
{
	GCEffect *pEffect;
	GCEffect *pNext;

	pEffect = GCFrameAnimation::m_pEffect;
	if( pEffect == NULL ){
		GCFrameAnimation::m_pEffect = pAddEffect;
		pAddEffect->SetPrevEffect( NULL );
		pAddEffect->SetNextEffect( NULL );
		return;
	}

	while( pEffect != NULL ){
		if( pEffect == pAddEffect ){
			return;
		}
		pNext = pEffect->GetNextEffect();
		if( pNext == NULL ){
			pEffect->SetNextEffect( pAddEffect );
			pAddEffect->SetPrevEffect( pEffect );
			pAddEffect->SetNextEffect( NULL );
			return;
		}
		pEffect = pNext;
	}
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	エフェクトを削除する
 *
 *	<parameter>		:	(i)GEffect *pEffect;	:削除するエフェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	エフェクトを削除する。
 */
void GCFrameAnimation::RemoveEffect( GCEffect* pRemoveEffect )
{
	GCEffect *pEffect;
	GCEffect *pPrev,*pNext;

#ifdef CHECK_PARAMETER
	if (pRemoveEffect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	pEffect = GCFrameAnimation::m_pEffect;
	if( pEffect == NULL ){
		return;
	}

	if( pEffect == pRemoveEffect ){
		pNext = pEffect->GetNextEffect();
		if( pNext ){
			pNext->SetPrevEffect( NULL );
		}
		GCFrameAnimation::m_pEffect = pNext;
		return;
	}

	while( pEffect != NULL ){
		pNext = pEffect->GetNextEffect();
		if( pNext == NULL ){
			return;
		}
		if( pNext == pRemoveEffect ){
			pPrev = pRemoveEffect->GetPrevEffect();
			pNext = pRemoveEffect->GetNextEffect();
			if( pNext )
			{
				pNext->SetPrevEffect( pPrev );
			}
			if( pPrev ){
				pPrev->SetNextEffect( pNext );
			}
			return;
		}
		pEffect = pNext;
	}
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	フレームアニメーションの動作状態設定
 *
 *	<parameter>		:	(i)unsigned char ucStatus;		:動作状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションの動作状態を設定する。
 *
 */
void GCFrameAnimation::SetStatus( unsigned char ucStatus )
{

	GCFrameAnimation::m_ucStatus = ucStatus;
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	フレームアニメーションの動作状態取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	動作状態
 *						　GFA_STATUS_STOP(0):停止状態
 *						　GFA_STATUS_RUN(1):再生状態
 *
 *	<description>	:	フレームアニメーションの動作状態を設定する。
 *
 */
unsigned char GCFrameAnimation::GetStatus()
{
	return GCFrameAnimation::m_ucStatus;
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	フレームアニメーションの現在のキーフレーム配列インデックス設定
 *
 *	<parameter>		:	(i)unsigned long ulKeyFrameIndex;	:キーフレーム配列インデックス
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションのキーフレーム配列インデックスを設定する。
 *
 */
void GCFrameAnimation::SetKeyFrameIndex( unsigned long ulKeyFrameIndex )
{
	GCFrameAnimation::m_ulKeyFrameIndex = ulKeyFrameIndex;
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	フレームアニメーションの現在のキーフレーム配列インデックス取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	現在のキーフレーム配列インデックス
 *
 *	<description>	:	フレームアニメーションのキーフレーム配列インデックスを取得する。
 *
 */
unsigned long GCFrameAnimation::GetKeyFrameIndex()
{
	return GCFrameAnimation::m_ulKeyFrameIndex;
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	フレームアニメーションのフレーム番号設定
 *
 *	<parameter>		:	(i)unsigned long ulFrameNo;		:フレーム番号
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションのフレーム番号を設定する。
 *
 */
void GCFrameAnimation::SetFrameNo( unsigned long ulFrameNo )
{
	GCFrameAnimation::m_ulFrameNo = ulFrameNo;
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	フレームアニメーションのフレーム番号取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	現在のフレーム番号
 *
 *	<description>	:	フレームアニメーションのフレーム番号を取得する。
 *
 */
unsigned long GCFrameAnimation::GetFrameNo()
{
	return GCFrameAnimation::m_ulFrameNo;
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	フレームアニメーションの開始
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE:処理失敗
 *						TRUE:処理成功
 *
 *	<description>	:	フレームアニメーションを開始する。
 *
 */
short GCFrameAnimation::Start()
{
	if( GFA_STATUS_STOP != GetStatus() ){
		return FALSE;
	}

	// 初期フレームのみのデータか確認
	if( GCFrameAnimation::m_ulInitialFrameNum == GCFrameAnimation::m_ulKeyFrameNum ){
		// 初期フレームしかないため再生できない
		return FALSE;
	}

	// 繰り返し回数を0に設定
	GCFrameAnimation::m_ucIsEnd = 0;
	GCFrameAnimation::m_ucIsRepeat = 0;
	GCFrameAnimation::m_ulRepeatCount = 0;
	GCFrameAnimation::m_ulNextKeyFrameIndex = 1;

	SetStatus( GFA_STATUS_RUN );

	return UpdateFrame( 1 );
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	フレームアニメーションのフレーム更新
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE:処理失敗
 *						TRUE:処理成功
 *
 *	<description>	:	フレームアニメーションのフレームを更新する。
 *
 */
short GCFrameAnimation::Next()
{
	if( GFA_STATUS_RUN != GetStatus() ){
		return FALSE;
	}
	
	return UpdateFrame( GetFrameNo() + 1 );
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	フレームアニメーションを初期フレームに戻す
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE:処理失敗
 *						TRUE:処理成功
 *
 *	<description>	:	フレームアニメーションを初期フレームに戻す。
 *
 */
short GCFrameAnimation::Reset()
{
/* リミックス対応 2004/9/21 >> */
//動作中でもリセット可能にする
//	if( GFA_STATUS_STOP != GetStatus() ){
//		return FALSE;
//	}
/* リミックス対応 2004/9/21 << */

/* GENIFA-26	OnNextFrameがコールされ続ける	2005/02/09		>>　*/
//	GCFrameAnimation::m_ulKeyFrameIndex = 0;
//	GCFrameAnimation::m_ulNextKeyFrameIndex = 0;
//	UpdateFrame( 0 );

	// 繰り返し回数、キーフレームの現在位置、次キーフレームインデックスを0に設定
	GCFrameAnimation::m_ucIsEnd = 0;
	GCFrameAnimation::m_ucIsRepeat = 0;
	GCFrameAnimation::m_ulRepeatCount = 0;
	GCFrameAnimation::m_ulKeyFrameIndex = 0;
	GCFrameAnimation::m_ulNextKeyFrameIndex = 0;

	SetStatus( GFA_STATUS_STOP );
	UpdateFrame( 0 );
/* GENIFA-26	OnNextFrameがコールされ続ける	2005/02/09		<<　*/
	return TRUE;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	フレームアニメーションを停止する
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE:処理失敗
 *						TRUE:処理成功
 *
 *	<description>	:	フレームアニメーションを停止する
 *
 */
short GCFrameAnimation::Stop()
{
	SetStatus( GFA_STATUS_PAUSE );

	return TRUE;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	フレームアニメーションを再開する
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE:処理失敗
 *						TRUE:処理成功
 *
 *	<description>	:	フレームアニメーションを再開する
 *
 */
short GCFrameAnimation::Resume()
{
	short nRet = FALSE;
/* 	GKeyFrameProperty *pKeyFrame; */

	if( GFA_STATUS_PAUSE == GetStatus() ){
		SetStatus( GFA_STATUS_RUN );

		if( GCFrameAnimation::m_ulFrameNo ==	1 ){
			UpdateFrame( m_ulFrameNo );
		}

		nRet = TRUE;
	}

	return nRet;
}


/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	フレームアニメーションを指定フレームから開始する。
 *
 *	<parameter>		:	(i)unsigned long ulKeyFrame;	:開始キーフレーム
 *
 *	<return>		:	FALSE:処理失敗
 *						TRUE:処理成功
 *
 *	<description>	:	フレームアニメーションを指定したキーフレームから開始する。
 *
 */
short GCFrameAnimation::Restart( unsigned long ulKeyFrame )
{
	unsigned ulIndex,ulMinIndex,ulMaxIndex;

/* リミックス対応 2004/9/21 >> */
//動作中でもリスタート可能にする
//	if( GFA_STATUS_STOP != GetStatus() ){
//		return FALSE;
//	}
/* リミックス対応 2004/9/21 << */

	if( GCFrameAnimation::m_ulKeyFrameNum == 0 || GCFrameAnimation::m_pKeyFrame == NULL ){
		// キーフレームがないためNULLを返す
		return FALSE;
	}

	if( ulKeyFrame == 0 ){
/* リミックス対応 2004/9/29 >> */
//動作中でもリスタート可能にする
		SetStatus( GFA_STATUS_STOP );
/* リミックス対応 2004/9/29 << */

		// 初期フレームを指定
		if( Reset() == FALSE ){
			return FALSE;
		}
		if( Start() == FALSE ){
			return FALSE;
		}
	}else{
		// 初期化
		ulMinIndex = 0;
		ulMaxIndex = GCFrameAnimation::m_ulKeyFrameNum - 1;

		// 初期位置を配列の中心に設定
		ulIndex = (ulMinIndex + ulMaxIndex) >> 1;

		while( GCFrameAnimation::m_pKeyFrame[ulIndex].ulFrameNo != ulKeyFrame ){
/*
			// 検索範囲が残っているか確認
			if( ulMinIndex == ulMaxIndex ){
				// 最大値と最小値が同じため検索範囲なし
				return FALSE;
			}
*/
			/*2005.02.09 emi 修正	>>*/
			// 検索範囲が残っているか確認
			if( ulMinIndex >= ulMaxIndex ){
				// 最大値と最小値が同じまたは最小値が最大値を超えたため検索範囲なし
				return FALSE;
			}
			/*2005.02.09 emi 修正	<<*/

			// 検索範囲変更
			if( GCFrameAnimation::m_pKeyFrame[ulIndex].ulFrameNo < ulKeyFrame ){
				ulMinIndex = ulIndex + 1;
			}else{
				ulMaxIndex = ulIndex - 1;
			}

			// 検索範囲の中心に設定
			ulIndex = (ulMinIndex + ulMaxIndex) >> 1;
		}

		// 繰り返し回数を0に設定
		GCFrameAnimation::m_ucIsEnd = 0;
		GCFrameAnimation::m_ulRepeatCount = 0;
		GCFrameAnimation::m_ulKeyFrameIndex = ulIndex;
		GCFrameAnimation::m_ulNextKeyFrameIndex = ulIndex;

		SetStatus( GFA_STATUS_RUN );
		UpdateFrame( ulKeyFrame );
	}

	return TRUE;
}

/*
 *	<summary>		:	フレームアニメーションを指定フレームに更新する。
 *
 *	<parameter>		:	(i)unsigned long ulFrame;		:更新するフレーム番号
 *
 *	<return>		:	FALSE:処理失敗
 *						TRUE:処理成功
 *
 *	<description>	:	フレームアニメーションを指定フレームに更新する。
 *
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *						2005.03.01	K. Hara
 *						- キーフレームが0フレームのみの場合が考慮されておらず不定
 *						  な動作を行っていたので対策を実施
 *
 *						2005.03.03	K. Hara
 *						- エフェクト時に外周線の幅が考慮されていなかったので対策を実施
 *						- grRefreshRectが初期化されておらず不具合になる可能性があった
 *						  ので初期化を実施
 *
 */
short GCFrameAnimation::UpdateFrame( unsigned long ulFrameNo )
{
	GKeyFrameProperty *pKeyFrame;
	GCEffect *pEffect;
	GRect grRefreshRect;
	GRect grRect;
	GBitBltSrc gbSrc;
	GBitBltDest gbDest;
	GCBaseWindow *pParent;
	short nChangeEffect = 0;
	short nUpdateResult = 0;
	/*修正 emi 2005/02/04*/
	unsigned char ucUParam;			/*OnStopFrameのlUParam*/
	/*修正 emi 2005/02/04*/
	GKeyFrameProperty	tKeyFrame;
	unsigned short usPenSize = 0;

	short nResult = 0;

	GCFrameAnimation::m_ulFrameNo = ulFrameNo;
	pKeyFrame = &GCFrameAnimation::m_pKeyFrame[GCFrameAnimation::m_ulNextKeyFrameIndex];

	/* 初期化 */
	m_pBaseWindow->GetClientRect(&grRefreshRect);

	/* キーフレームが0フレームのみの場合、停止フレーム(GFA_FRAME_TYPE_STOP)が	*/
	/* 存在しないので、動作停止フレーム用の特殊処理を行う						*/
	if(m_ulKeyFrameNum == 1 && m_ulFrameNo != 0) {
		/* フレームNo.が0以外ならば、描画処理をパスして強制的に動作停止フレーム	*/
		/* の処理を実行させる													*/
		tKeyFrame = m_pKeyFrame[0];
		pKeyFrame = &tKeyFrame;
		pKeyFrame->ulFrameNo = ulFrameNo;
		pKeyFrame->ucFrameType = GFA_FRAME_TYPE_STOP;
		goto UpdateFrame_LABEL00;
	}

	if( GCFrameAnimation::m_ulFrameNo ==	pKeyFrame->ulFrameNo ){
		// キーフレームに到達
		switch( pKeyFrame->ucFrameType ){
			case GFA_FRAME_TYPE_INITIAL:
				// 初期フレーム
				break;
			case GFA_FRAME_TYPE_STOP:
				// 動作停止フレーム
				GCFrameAnimation::m_ulKeyFrameIndex = GCFrameAnimation::m_ulNextKeyFrameIndex;
				break;
			case GFA_FRAME_TYPE_LAST:
				GCFrameAnimation::m_ulKeyFrameIndex = GCFrameAnimation::m_ulNextKeyFrameIndex;
				break;
			default:
				GCFrameAnimation::m_ulKeyFrameIndex = GCFrameAnimation::m_ulNextKeyFrameIndex++;
				break;
		}
	}

	/* 外周線の幅を取得 */
	usPenSize = GetPenSize(m_pBaseWindow);

	/* 描画更新領域判定初期化 */
	GCFrameAnimation::m_pBaseWindow->GetBounds( &grRect);
	if( GetAdvancedAnimationStatus() == TRUE ){
		gbSrc.nX = (short)( grRect.nXmin - GCFrameAnimation::m_pBaseWindow->GetXPosition() );
		gbSrc.nY = (short)( grRect.nYmin - GCFrameAnimation::m_pBaseWindow->GetYPosition() );
		gbSrc.nWidth = (short)(grRect.nXmax - grRect.nXmin + 1);
		gbSrc.nHeight = (short)(grRect.nYmax - grRect.nYmin + 1);
		/* 外周線の幅をパラメータに反映 */
		ReflectPenSizeToSrcParam(&gbSrc, usPenSize);
		GDEffectParamInit(&gbSrc);
	}

	/* フレームアニメーションの更新処理 */
	pEffect = GCFrameAnimation::m_pEffect;
	pKeyFrame = &GCFrameAnimation::m_pKeyFrame[GCFrameAnimation::m_ulKeyFrameIndex];

	/* キーフレームかまたは表示中の場合はエフェクト処理を実施 */
	if( GCFrameAnimation::m_ulFrameNo ==	pKeyFrame->ulFrameNo ||
		GCFrameAnimation::m_pBaseWindow->GetVisibleStatus() == TRUE ){
		while( pEffect != NULL ){
/* GENIFA-5 カラーモードを通常に戻しても無視される 2005/2/7 >> */
			//エフェクトありからなしになった場合は強制再描画する
			if( m_ulLastEnableEffect != pKeyFrame->ulEnableEffect ){
				nChangeEffect = 1;
			}
/* GENIFA-5 カラーモードを通常に戻しても無視される 2005/2/7 << */
			if( pKeyFrame->ulEnableEffect & pEffect->GetEffectBit() ){
				if( GCFrameAnimation::m_ulFrameNo ==	pKeyFrame->ulFrameNo ){
					
					nUpdateResult = pEffect->UpdateKeyFrame(
											GCFrameAnimation::m_pBaseWindow,
											GCFrameAnimation::m_ulFrameNo,
											GCFrameAnimation::m_ulKeyFrameIndex,
											GCFrameAnimation::m_ulNextKeyFrameIndex,
											GCFrameAnimation::m_pKeyFrame,
											(short)((pKeyFrame->ucStyle & GFA_STYLE_INTERPOLATION) ? TRUE : FALSE ),
											pKeyFrame->usInterpolationID );

				}else if( ((pKeyFrame->ucStyle & GFA_STYLE_INTERPOLATION) != 0) &&
						  GCFrameAnimation::m_ulKeyFrameIndex != 0 &&
						  (GCFrameAnimation::m_ulKeyFrameIndex < GCFrameAnimation::m_ulNextKeyFrameIndex ) ) {

					nUpdateResult = pEffect->UpdateInbetweenFrame(
											GCFrameAnimation::m_pBaseWindow,
											GCFrameAnimation::m_ulFrameNo,
											GCFrameAnimation::m_ulKeyFrameIndex,
											GCFrameAnimation::m_ulNextKeyFrameIndex,
											GCFrameAnimation::m_pKeyFrame,
											(short)((pKeyFrame->ucStyle & GFA_STYLE_INTERPOLATION) ? TRUE : FALSE ),
											pKeyFrame->usInterpolationID );

				}
				// アップデートの結果が2ならば、キャッシュをフラッシュする必要有り
				if(nUpdateResult == 2) {
					// fCacheFlushフラグをTRUEにする
					// 本フラグはGCFrameAnimation::DrawChildlenで使用される
					m_fCacheFlush = TRUE;
				}
				// アップデート結果をnChangeEffectに反映
				nChangeEffect |= nUpdateResult;
			}
			pEffect = pEffect->GetNextEffect();
		}
	}

	if( nChangeEffect || GCFrameAnimation::m_ucIsFirstFrame != 0 ){

		/*=== 描画更新領域取得処理 ===*/
		/* エフェクト処理前矩形を再描画領域に登録 */
		LocalAddRefreshRect( &grRect, GW_REFRESH_BGERASE );

		if( GetAdvancedAnimationStatus() == TRUE ){
			if( GCFrameAnimation::m_pBaseWindow->GetVisibleStatus() == TRUE ){ 
				GDEffectParamGet(&gbSrc, &gbDest);
				/* エフェクト処理後矩形取得 */
				GDGetTransformRect(gbSrc, gbDest, &grRefreshRect);
				/* エフェクト処理後矩形を再描画領域に登録 */
				LocalAddRefreshRect( &grRefreshRect, GW_REFRESH_BGERASE );
			}
		}

		/* 前回の描画領域を再描画領域に登録 */
		if(GCFrameAnimation::m_ucIsFirstFrame == 0) {
			/*=== 初回フレーム以外の場合 ===*/
			/* 前回の描画領域を再描画領域に追加 */
			if( !(	(GCFrameAnimation::m_ulFrameNo !=	pKeyFrame->ulFrameNo ) &&
					(((pKeyFrame->ucStyle & GFA_STYLE_INTERPOLATION) == 0 ) ||
					(GCFrameAnimation::m_ulKeyFrameIndex == 0 ) || 
					(GCFrameAnimation::m_ulKeyFrameIndex > GCFrameAnimation::m_ulNextKeyFrameIndex))))
			{
				LocalAddRefreshRect( &(GCFrameAnimation::m_grPrevTransformRect), GW_REFRESH_BGERASE );
				LocalAddRefreshRect( &(GCFrameAnimation::m_grPrevOriginalRect), GW_REFRESH_BGERASE );
			}
		} else {
			/* 初回フレームの場合 */
			GCFrameAnimation::m_ucIsFirstFrame = 0;
		}

		/*=== 今回描画領域の保存 ===*/
		if( GetAdvancedAnimationStatus() == TRUE ){
/* GENIFA-27 ResetFrameAnimation後コントロールが消える 2005/2/9 >> */
//		if(!(( GCFrameAnimation::m_pBaseWindow->GetVisibleStatus() == FALSE ) || 
//			 ( GCFrameAnimation::m_ulFrameNo != pKeyFrame->ulFrameNo ) &&
//			 ( GetInterpolationStatus() == FALSE ) ||
//			 ( GCFrameAnimation::m_ulKeyFrameIndex == 0 ) || 
//			 ( GCFrameAnimation::m_ulKeyFrameIndex > GCFrameAnimation::m_ulNextKeyFrameIndex ) ) )
			if(!(( GCFrameAnimation::m_pBaseWindow->GetVisibleStatus() == FALSE ) || 
				 ( GCFrameAnimation::m_ulFrameNo != pKeyFrame->ulFrameNo ) &&
				 (( GetInterpolationStatus() == FALSE ) ||
				 ( GCFrameAnimation::m_ulKeyFrameIndex == 0 ) || 
				 ( GCFrameAnimation::m_ulKeyFrameIndex > GCFrameAnimation::m_ulNextKeyFrameIndex ) ) ) )
/* GENIFA-27 ResetFrameAnimation後コントロールが消える 2005/2/9 >> */
			{
				GCFrameAnimation::m_grPrevTransformRect = grRefreshRect;
				GCFrameAnimation::m_grPrevOriginalRect = grRect;

				GCFrameAnimation::m_pBaseWindow->MessageProcedure( GM_SETTRANSFORMBOUNDS, (long)&grRefreshRect, 0 );
			}
		}else{
			/*=== 描画更新領域取得処理 ===*/
			GCFrameAnimation::m_pBaseWindow->GetBounds(&grRect);

			/* エフェクト処理前矩形を再描画領域に登録 */
			LocalAddRefreshRect( &grRect, GW_REFRESH_BGERASE);
		}

	}

	if(GCFrameAnimation::m_ulFrameNo == pKeyFrame->ulFrameNo) {
		nResult = (short)(nResult | GFA_UPDATE_KEYFRAME);
	}

UpdateFrame_LABEL00:
	// 動作停止か確認
	if( GCFrameAnimation::m_ulFrameNo == pKeyFrame->ulFrameNo ){
		if( (GFA_FRAME_TYPE_LAST == pKeyFrame->ucFrameType) ){
			// 繰り返し回数を1増加させる
			IncrementRepeatCount();
			/* 最長フレームの場合は、繰り返し処理を実施する */
			if( GetLongestStatus() == TRUE ) {
			/*  繰り返しの確認 */
				if(GCFrameAnimation::m_ucRepeatType != GFA_REPEAT_TYPE_ONETIME) {
					return (short)(nResult | GFA_UPDATE_REPEAT);
				} else {
					SetStatus( GFA_STATUS_END );
					return (short)(nResult | GFA_UPDATE_END);
				}
			}
		}
		if( (GFA_FRAME_TYPE_STOP == pKeyFrame->ucFrameType) ||	// 動作停止フレームか
				(GFA_FRAME_TYPE_LAST == pKeyFrame->ucFrameType) ){	// 最終フレームの場合は
			// 動作停止
			SetStatus( GFA_STATUS_END );
			if( GetLongestStatus() == TRUE ) {
				/*  動作停止のため停止コールバック呼出し */
				pParent = GCFrameAnimation::m_pBaseWindow->GetParent();
				if( pParent != NULL ){
					if(GFA_FRAME_TYPE_LAST == pKeyFrame->ucFrameType || GFA_FRAME_TYPE_STOP == pKeyFrame->ucFrameType){
						ucUParam = TRUE;
					} else{
						ucUParam = FALSE;
					}
					pParent->CallBackMessageProcedure( GM_CB_ONSTOPFRAME, GCFrameAnimation::m_pBaseWindow->GetID(), ulFrameNo, ucUParam );
				}
			}
		}
	}
	return (short)(nResult | GFA_UPDATE_NORMAL);
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	繰り返し状態を確認。
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE:繰り返しなし
 *						TRUE:繰り返しあり
 *
 *	<description>	:	フレームアニメーションの繰り返し状態を確認する。
 *
 */
short GCFrameAnimation::Repeat()
{
	short nRet = FALSE;
	switch( GCFrameAnimation::m_ucRepeatType ){
		case GFA_REPEAT_TYPE_ONETIME:
			SetStatus( GFA_STATUS_END );
			// 1回のみ
			GCFrameAnimation::m_ulKeyFrameIndex = GCFrameAnimation::m_ulNextKeyFrameIndex;
			break;
		case GFA_REPEAT_TYPE_TIMES:
			/*  回数指定 */
			if( GCFrameAnimation::m_ulRepeatCount < GCFrameAnimation::m_ucRepeatTimes ){
				GCFrameAnimation::m_ulFrameNo = 0;
				GCFrameAnimation::m_ulNextKeyFrameIndex = 0;
				if(GetStatus() != GFA_STATUS_STOP ) {
					SetStatus( GFA_STATUS_RUN );
				}
				nRet = TRUE;
				if( GCFrameAnimation::m_ulFrameNo == GCFrameAnimation::m_pKeyFrame[GCFrameAnimation::m_ulNextKeyFrameIndex].ulFrameNo ){
					GCFrameAnimation::m_ulKeyFrameIndex = GCFrameAnimation::m_ulNextKeyFrameIndex;
					if( GCFrameAnimation::m_pKeyFrame[GCFrameAnimation::m_ulNextKeyFrameIndex].ucFrameType != GFA_FRAME_TYPE_STOP &&
						GCFrameAnimation::m_pKeyFrame[GCFrameAnimation::m_ulNextKeyFrameIndex].ucFrameType != GFA_FRAME_TYPE_LAST ){
						GCFrameAnimation::m_ulNextKeyFrameIndex++;
					}
				}
			}else{
				SetStatus( GFA_STATUS_STOP );
				GCFrameAnimation::m_ulKeyFrameIndex = GCFrameAnimation::m_ulNextKeyFrameIndex;
			}
			break;
		case GFA_REPEAT_TYPE_ENDLESS:
			if(GetStatus() == GFA_STATUS_END ) {
				SetStatus( GFA_STATUS_RUN );
			}
			nRet = TRUE;
			/*  繰り返し */
			GCFrameAnimation::m_ulFrameNo = 0;
			GCFrameAnimation::m_ulNextKeyFrameIndex = 0;
			if( GCFrameAnimation::m_ulFrameNo == GCFrameAnimation::m_pKeyFrame[GCFrameAnimation::m_ulNextKeyFrameIndex].ulFrameNo ){
				GCFrameAnimation::m_ulKeyFrameIndex = GCFrameAnimation::m_ulNextKeyFrameIndex;
					if( GCFrameAnimation::m_pKeyFrame[GCFrameAnimation::m_ulKeyFrameIndex].ucFrameType != GFA_FRAME_TYPE_STOP &&
						GCFrameAnimation::m_pKeyFrame[GCFrameAnimation::m_ulKeyFrameIndex].ucFrameType != GFA_FRAME_TYPE_LAST ){
						GCFrameAnimation::m_ulNextKeyFrameIndex++;
					}
			}
			break;
		default:
			break;
	}

	return nRet;
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	繰り返し回数を増加。
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションの繰り返し回数を1増やす。
 *
 */
void GCFrameAnimation::IncrementRepeatCount()
{
/*	if( GCFrameAnimation::m_ucRepeatType == GFA_REPEAT_TYPE_TIMES ){*/
		GCFrameAnimation::m_ulRepeatCount++;
/*	}*/
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	メモリ情報設定
 *
 *	<parameter>		:	unsigned char ucType;	:メモリ管理情報種類
 *						unsigned char ucPlane;	:メモリ管理情報プレーン	
 *
 *	<return>		:	なし
 *
 *	<description>	:	本オブジェクトで使用するメモリ管理情報を設定する。
 *
 */
void GCFrameAnimation::SetMemorySpace( unsigned char ucType, unsigned char ucPlane )
{
	GCFrameAnimation::m_ucMemorySpaceType = ucType;
	GCFrameAnimation::m_ucMemorySpacePlane = ucPlane;
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	メモリ情報取得
 *
 *	<parameter>		:	unsigned char *ucType;	:メモリ管理情報種類
 *						unsigned char *ucPlane;	:メモリ管理情報プレーン	
 *
 *	<return>		:	なし
 *
 *	<description>	:	本オブジェクトで使用するメモリ管理取得を設定する。
 *
 */
void GCFrameAnimation::GetMemorySpace( unsigned char *ucType, unsigned char *ucPlane )
{
#ifdef CHECK_PARAMETER
	if (ucType == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifdef CHECK_PARAMETER
	if (ucPlane == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
	*ucType = GCFrameAnimation::m_ucMemorySpaceType;
	*ucPlane = GCFrameAnimation::m_ucMemorySpacePlane;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	メモリ取得
 *
 *	<parameter>		:	size_t stAllocateBlock;	:取得メモリサイズ
 *
 *	<return>		:	NULL:取得失敗
 *						NULL以外:取得したメモリへのポインタ
 *
 *	<description>	:	オブジェクトで使用するメモリを確保する。
 *
 */
#ifdef ENABLE_EXCEPTION
void *GCFrameAnimation::operator new( size_t stAllocateBlock ) throw()
#else
void *GCFrameAnimation::operator new( size_t stAllocateBlock )
#endif
{
	unsigned char ucType,ucPlane;
	GCWGetScreen()->GetMemorySpace( &ucType, &ucPlane );
    return GMMemoryAlloc( ucType, ucPlane, stAllocateBlock );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	メモリ解放
 *
 *	<parameter>		:	void *pvMem;	:解放するメモリ
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトで使用したメモリを解放する。
 *
 */
void GCFrameAnimation::operator delete( void *pvMem )
{
	unsigned char ucType,ucPlane;
	GCWGetScreen()->GetMemorySpace( &ucType, &ucPlane );
    GMMemoryFree( ucType, ucPlane, pvMem );
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	削除処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの削除処理を行う。
 *
 */
void GCFrameAnimation::Delete()
{
	unsigned char ucType,ucPlane;
	GCEffect *pEffect,*pNext;

	if( GFA_STATUS_RUN == GetStatus() ){
		SetStatus( GFA_STATUS_STOP );
	}

	pEffect = GCFrameAnimation::m_pEffect;

	while( pEffect != NULL ){
		pNext = pEffect->GetNextEffect();
		pEffect->GetMemorySpace( &ucType, &ucPlane );
		GCWGetScreen()->SetMemorySpace( ucType, ucPlane );
		pEffect->Delete();
		GMMemoryFree( ucType, ucPlane, pEffect );
		pEffect = pNext;
	}
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	最終フレーム番号取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対応するキーフレーム情報の最終フレーム番号を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
unsigned long GCFrameAnimation::GetLastFrameNo()
{
	/* フレームアニメーションの更新処理 */
	return GCFrameAnimation::m_ulLastFrameNo;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	最長アニメーション状態設定
 *
 *	<parameter>		:	(i)unsigned char ucStatus;	:最長状態(TRUE/FALSE)
 *
 *	<return>		:	なし
 *
 *	<description>	:	現オブジェクトが最長アニメーションかどうかを設定する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCFrameAnimation::SetLongestStatus( unsigned char ucStatus )
{
	GCFrameAnimation::m_ucIsLongestAnimation = ucStatus;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	最長アニメーション状態取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	現オブジェクトが最長アニメーションかどうかを取得する
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
unsigned char GCFrameAnimation::GetLongestStatus()
{
	return GCFrameAnimation::m_ucIsLongestAnimation;
}

/*
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<summary>		:	描画前エフェクト処理呼出し
 *
 *	<parameter>		:	(i)GCWDC *pDC;			:デバイスコンテキスト
 *					:	(i)GBitBltSrc *gbSrc;	:BitBlt元パラメータ
 *					:	(i)GBitBltDest *gbSrc;	:BitBlt先パラメータ
 *
 *	<return>		:	なし
 *
 *	<description>	:	描画前のエフェクト処理を呼び出す
 *
 */
short GCFrameAnimation::BeforePaint( GCWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest )
{
	GKeyFrameProperty *pKeyFrame;
	GCEffect *pEffect;
	short nResult = TRUE;

#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/*		return FALSE;*/
	}
#endif
#ifdef CHECK_PARAMETER
	if (gbSrc == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/*		return FALSE;*/
	}
#endif
#ifdef CHECK_PARAMETER
	if (gbDest == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/*		return FALSE;*/
	}
#endif

	/* フレームアニメーションの更新処理 */
	pEffect = GCFrameAnimation::m_pEffect;
	pKeyFrame = &GCFrameAnimation::m_pKeyFrame[GCFrameAnimation::m_ulKeyFrameIndex];
	while( pEffect != NULL ){
		if( pKeyFrame->ulEnableEffect & pEffect->GetEffectBit() ){
			if( pEffect->BeforePaint( pDC, gbSrc, gbDest ) == FALSE) {
				nResult = FALSE;
			}
		}
		pEffect = pEffect->GetNextEffect();
	}

	return nResult;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<histroy>		:	1.00     Y.Myoi     関数作成	2005/01/21
 *
 *	<parameter>		:	(i)GCWDC *pDC;			:デバイスコンテキスト
 *					:	(i)GBitBltSrc *gbSrc;	:BitBlt元パラメータ
 *					:	(i)GBitBltDest *gbSrc;	:BitBlt先パラメータ
 *
 *	<return>		:	なし
 *
 *	<description>	:	描画後のエフェクト処理を呼び出す
 *
 */
short GCFrameAnimation::AfterPaint( GCWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest )
{
	GKeyFrameProperty *pKeyFrame;
	GCEffect *pEffect;
	short nResult = TRUE;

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
	pEffect = GCFrameAnimation::m_pEffect;
	pKeyFrame = &GCFrameAnimation::m_pKeyFrame[GCFrameAnimation::m_ulKeyFrameIndex];
	while( pEffect != NULL ){
		if( pKeyFrame->ulEnableEffect & pEffect->GetEffectBit() ){
			if( pEffect->AfterPaint( pDC, gbSrc, gbDest) == FALSE) {
				nResult = FALSE;
			};
		}
		pEffect = pEffect->GetNextEffect();
	}

	return nResult;
}

/*
 *	<histroy>		:	1.60	K. Hara		関数作成	(2005.07.21)
 *
 *	<summary>		:	キャッシュフラッシュ要か否かを取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	TRUE  : フラッシュ要
 *						FALSE : フラッシュ不要
 *
 *	<description>	:	アニメーション用のイメージキャッシュのフラッシュが
 *						必要か否かを返す
 *
 */
short GCFrameAnimation::IsCacheFlush(void)
{
	if(m_fCacheFlush) {
		m_fCacheFlush = FALSE;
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
 *	<parameter>		:	(i)unsigned char ucStatus;				:自動再生状態(FALSE:しない、TRUE:する)
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションの自動再生状態を設定する。
 *
 */
void GCFrameAnimation::SetAdvancedAnimationStatus( unsigned char ucStatus )
{
	SetStyleStatus( GFA_STYLE_ADVANCED_ANIMATION, ucStatus );
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	自動再生状態の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	自動再生状態
 *							FALSE:しない
 *							TRUE:する
 *
 *	<description>	:	フレームアニメーションの自動再生状態を取得する。
 *
 */
unsigned char GCFrameAnimation::GetAdvancedAnimationStatus()
{
	return 	GetStyleStatus( GFA_STYLE_ADVANCED_ANIMATION );
}


/*
 *	<summary>		:	図形の外周線の幅を取得する
 *
 *	<parameter>		:	(i) GCBaseWindow *pObject;	- 対象オブジェクト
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
unsigned short GCFrameAnimation::GetPenSize(GCBaseWindow *pObject)
{
	unsigned short	usType;
	GColor			gcPenColor;		/* 外周線の色	*/
	unsigned short	usPenSize = 0;	/* 外周線の幅	*/

	/* 外周線の幅を取得 */
	usType = (unsigned short)(pObject->GetType() & 0xF000);	/* 最上位バイトのみ使用 */
	if(usType == GSHAPE_BASE) {
		/* 図形オブジェクトの場合 */
		gcPenColor = ((GCShape *)pObject)->GetPenColor();		/* 外周線の色取得	*/
		if(gcPenColor != NO_DRAW_COLOR ) {	/* 外周線の色が NO_DRAW_COLOR の場合は外周線なし		*/
			usPenSize = ((GCShape *)pObject)->GetPenSize();
		}
	}
	else if(usType == GLINESHAPE_BASE) {
		/* 線図形オブジェクトの場合 */
		gcPenColor = ((GCLineShape *)pObject)->GetPenColor();	/* 外周線の色取得	*/
		if(gcPenColor != NO_DRAW_COLOR ) {	/* 外周線の色が NO_DRAW_COLOR の場合は外周線なし		*/
			usPenSize = ((GCLineShape *)pObject)->GetPenSize();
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
void GCFrameAnimation::ReflectPenSizeToSrcParam(GBitBltSrc *ptSrcParam, unsigned short usPenSize)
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
void GCFrameAnimation::LocalAddRefreshRect(GRect *pRefreshRect, short fErase)
{
	GRect	grRect;		/* 補正後の矩形値			*/
	GPoint	gpPos;		/* 親オブジェクト表示位置	*/

	/* 親オブジェクトの座標系に合わせて補正をかける	*/
	grRect = *pRefreshRect;
	m_pBaseWindow->GetPosition(&gpPos);
	GROffsetRect(&grRect, -gpPos.nX, -gpPos.nY);

	/* 再描画矩形を登録する	*/
	m_pBaseWindow->AddRefreshRect(&grRect, fErase);
}
