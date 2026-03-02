#include <stdlib.h>
#include <string.h>
#include "gceffectslant.hpp"
#include "gcscreen.hpp"

/*
 *	<histroy>		:  1.00   Y.Nakano	  関数作成		(2005/1/21)		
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
GCEffectSlant::GCEffectSlant()
{
	m_pKeyFrame = NULL;
	m_lHorizontalAngle = 0;
	m_lVerticalAngle = 0;
	m_lDeltaHorizontalAngle = 0;
	m_lDeltaVerticalAngle = 0;
}

/*
 *	<histroy>		:  1.00   Y.Nakano	  関数作成		(2005/1/21)		
 *
 *	<summary>		:	デストラクタ
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	デストラクタ
 */
GCEffectSlant::~GCEffectSlant()
{
}

/*
 *	<histroy>		:  1.00   Y.Nakano	  関数作成		(2005/1/21)		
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
GCClassMP( GCEffectSlant )
GCInheritMP( GCEffect ) 

/*
 *	<histroy>		:  1.00   Y.Nakano	  関数作成		(2005/1/21)		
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
GCClassCBMP( GCEffectSlant )
GCEndClassCBMP();	

/*
 *	<histroy>		:  1.00   Y.Nakano	  関数作成		(2005/1/21)		
 *
 *	<summary>		:	キーフレーム処理
 *
 *	<parameter>		:	(i)unsigned long ulFrameNo;	フレーム番号
 *						(i)unsigned long ulKeyFrameIndex;		:現在のキーフレームインデックス
 *						(i)unsigned long ulNextKeyFrameIndex;	:次のキーフレームインデックス
 *						(i)short nInterpolation;	:補間の有無
 *
 *	<return>		:	FALSE:	処理失敗
 *						TRUE:	処理成功
 *
 *	<description>	:	ulKeyFrameIndexで指定されるキーフレームの状態に設定する。
 *
 */
short GCEffectSlant::ImportProperty( const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame )
{
	GEffectSlantProperty *pEffectSlant;
	unsigned long ulKeyFrameIndex;
	unsigned long ulEffectIndex;

#ifdef CHECK_PARAMETER
	if (pProperty == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError( GERROR_BAD_PARAMETER );
		return FALSE;
	}
#endif

	// エフェクト状態コピーようのメモリ領域確保
	GCEffectSlant::m_pKeyFrame = (GEffectSlantProperty*)GMMemoryAlloc( GCEffectSlant::m_ucMemorySpaceType, GCEffectSlant::m_ucMemorySpacePlane, sizeof(GEffectSlantProperty)*ulKeyFrameNum );
	if( GCEffectSlant::m_pKeyFrame == NULL ){
#ifdef CHECK_MEM
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
#endif
		return FALSE;
	}

	pEffectSlant = (GEffectSlantProperty*)pProperty->pvEffect;
	for( ulKeyFrameIndex = 0, ulEffectIndex = 0; ulKeyFrameIndex < ulKeyFrameNum; ulKeyFrameIndex++ ){
		if( pKeyFrame[ulKeyFrameIndex].ulExistenceEffect & GCEffectSlant::m_ulEffectBit ){
			// エフェクト状態が存在する場合は、エフェクト状態をコピーする
			memcpy( &GCEffectSlant::m_pKeyFrame[ulKeyFrameIndex],&pEffectSlant[ulEffectIndex++], sizeof(GEffectSlantProperty) );
		}else{
			// エフェクト状態が存在しない場合は、直前のエフェクト状態をコピーする
			memcpy( &GCEffectSlant::m_pKeyFrame[ulKeyFrameIndex],&GCEffectSlant::m_pKeyFrame[ulKeyFrameIndex-1], sizeof(GEffectSlantProperty) );
		}
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00   Y.Nakano	  関数作成		(2005/1/21)		
 *
 *	<summary>		:	キーフレーム処理
 *
 *	<parameter>		:	(i)unsigned long ulFrameNo;	フレーム番号
 *						(i)unsigned long ulKeyFrameIndex;		:現在のキーフレームインデックス
 *						(i)unsigned long ulNextKeyFrameIndex;	:次のキーフレームインデックス
 *						(i)short nInterpolation;	:補間の有無
 *
 *	<return>		:	0>:	処理失敗
 *						0:	変化なし
 *						1:	変化あり
 *
 *	<description>	:	ulKeyFrameIndexで指定されるキーフレームの状態に設定する。
 *
 */
short GCEffectSlant::UpdateKeyFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	long lHorizontalAngle;
	long lVerticalAngle;
	long lOldHorizontalAngle,lOldVerticalAngle;
#ifdef ENABLE_INTERPOLATION
	long lNextVerticalAngle;
	long lNextHorizontalAngle;
#endif /* ENABLE_INTERPOLATION */
	short nRet = 0;

	// 前回値を記録
	lOldHorizontalAngle = GCEffectSlant::m_lHorizontalAngle >> GEFFECT_FIXED_POINT_SHIFT;
	lOldVerticalAngle = GCEffectSlant::m_lVerticalAngle >> GEFFECT_FIXED_POINT_SHIFT;

	// 現在位置を記憶する
	lHorizontalAngle = GCEffectSlant::m_pKeyFrame[ulKeyFrameIndex].nHorizontalAngle;
	GCEffectSlant::m_lHorizontalAngle = lHorizontalAngle << GEFFECT_FIXED_POINT_SHIFT;
	lVerticalAngle = GCEffectSlant::m_pKeyFrame[ulKeyFrameIndex].nVerticalAngle;
	GCEffectSlant::m_lVerticalAngle = lVerticalAngle << GEFFECT_FIXED_POINT_SHIFT;

	// 前回値と現在位置を比較
	if( lOldHorizontalAngle != lHorizontalAngle ){
		nRet = 1;
	}
	if( lOldVerticalAngle != lVerticalAngle ){
		nRet = 1;
	}

#ifdef ENABLE_INTERPOLATION
	// 補間処理
	if( nInterpolation == TRUE ){
		// 補間処理あり
		if( pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo > 1 ){
			// キーフレーム間が2フレーム以上ある場合、補間用の値を計算し保持する。
			lNextHorizontalAngle = GCEffectSlant::m_pKeyFrame[ulNextKeyFrameIndex].nHorizontalAngle;
			lNextHorizontalAngle <<= GEFFECT_FIXED_POINT_SHIFT;
			GCEffectSlant::m_lDeltaHorizontalAngle = (lNextHorizontalAngle - GCEffectSlant::m_lHorizontalAngle)/(long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo);
			lNextVerticalAngle = GCEffectSlant::m_pKeyFrame[ulNextKeyFrameIndex].nVerticalAngle;
			lNextVerticalAngle <<= GEFFECT_FIXED_POINT_SHIFT;
			GCEffectSlant::m_lDeltaVerticalAngle = (lNextVerticalAngle - GCEffectSlant::m_lVerticalAngle)/(long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo);
		}else{
			// キーフレーム間が2フレーム以上ないため、補間用の値を0とする。
			GCEffectSlant::m_lDeltaHorizontalAngle = 0;
			GCEffectSlant::m_lDeltaVerticalAngle = 0;
		}
	}
#endif /* ENABLE_INTERPOLATION */

	/* 描画更新領域計算用パラメータ設定 */
	GDEffectParamSetSlant( (short)(GCEffectSlant::m_lHorizontalAngle >> GEFFECT_FIXED_POINT_SHIFT), (short)(GCEffectSlant::m_lVerticalAngle >> GEFFECT_FIXED_POINT_SHIFT) );

	return nRet;
}

/*
 *	<histroy>		:  1.00   Y.Nakano	  関数作成		(2005/1/21)		
 *
 *	<summary>		:	中間フレーム処理
 *
 *	<parameter>		:	(i)unsigned long ulFrameNo;	フレーム番号
 *						(i)unsigned long ulKeyFrameIndex;		:現在のキーフレーム
 *						(i)unsigned long ulNextKeyFrameIndex;	:次のキーフレーム
 *						(i)short nInterpolation;	:補間の有無
 *
 *	<return>		:	0>:	処理失敗
 *						0:	変化なし
 *						1:	変化あり
 *
 *	<description>	:	ulKeyFrameIndexで指定されるキーフレームの状態に設定する。
 *
 */
short GCEffectSlant::UpdateInbetweenFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	long lOldHorizontalAngle,lOldVerticalAngle;
	short nRet = 0;

	// 前回値を記録
	lOldHorizontalAngle = GCEffectSlant::m_lHorizontalAngle >> GEFFECT_FIXED_POINT_SHIFT;
	lOldVerticalAngle = GCEffectSlant::m_lVerticalAngle >> GEFFECT_FIXED_POINT_SHIFT;

	GCEffectSlant::m_lHorizontalAngle += GCEffectSlant::m_lDeltaHorizontalAngle;
	GCEffectSlant::m_lVerticalAngle += GCEffectSlant::m_lDeltaVerticalAngle;

	// 前回値と現在位置を比較
	if( lOldHorizontalAngle != ( GCEffectSlant::m_lHorizontalAngle >> GEFFECT_FIXED_POINT_SHIFT ) ){
		nRet = 1;
	}
	if( lOldVerticalAngle != ( GCEffectSlant::m_lVerticalAngle >> GEFFECT_FIXED_POINT_SHIFT ) ){
		nRet = 1;
	}

	/* 描画更新領域計算用パラメータ設定 */
	GDEffectParamSetSlant( (short)(GCEffectSlant::m_lHorizontalAngle >> GEFFECT_FIXED_POINT_SHIFT), (short)(GCEffectSlant::m_lVerticalAngle >> GEFFECT_FIXED_POINT_SHIFT));

	return nRet;
}

/*
 *	<histroy>		:  1.00   Y.Nakano	  関数作成		(2005/1/21)		
 *
 *	<summary>		:	削除処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの削除処理を行う。
 */
void GCEffectSlant::Delete()
{
	if( GCEffectSlant::m_pKeyFrame != NULL ){
		GMMemoryFree( GCEffectSlant::m_ucMemorySpaceType, GCEffectSlant::m_ucMemorySpacePlane, GCEffectSlant::m_pKeyFrame );		
	}
}

/*
 *	<histroy>		:  1.00   Y.Nakano	  関数作成		(2005/1/21)		
 *
 *	<summary>		:	描画後エフェクト処理
 *
 *	<parameter>		:	(i)GCWDC *pDC;			:デバイスコンテキスト
 *					:	(i)GBitBltSrc *gbSrc;	:BitBlt元パラメータ
 *					:	(i)GBitBltDest *gbSrc;	:BitBlt先パラメータ
 *
 *	<return>		:	FALSE:	処理失敗
 *						TRUE:	処理成功
 *
 *	<description>	:	ulKeyFrameIndexで指定されるキーフレームの状態に設定する。
 *
 */
short GCEffectSlant::AfterPaint( GCWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest )
{

#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
#ifdef CHECK_PARAMETER
	if (gbSrc == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
#ifdef CHECK_PARAMETER
	if (gbDest == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	gbDest->geSlant.nHorizontalAngle = (short)(GCEffectSlant::m_lHorizontalAngle >> GEFFECT_FIXED_POINT_SHIFT);
	gbDest->geSlant.nVerticalAngle = (short)(GCEffectSlant::m_lVerticalAngle >> GEFFECT_FIXED_POINT_SHIFT);
	if((gbDest->geSlant.nHorizontalAngle != 0) ||
	   (gbDest->geSlant.nVerticalAngle != 0)) {
		gbDest->ucIsSlant = 1;
	}

	return TRUE;
}




