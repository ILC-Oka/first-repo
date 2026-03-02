#include <stdlib.h>
#include <string.h>
#include "gceffectrotate.hpp"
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
GCEffectRotate::GCEffectRotate()
{
	m_pKeyFrame = NULL;
	m_lAngle = 0;
	m_lDeltaAngle = 0;
	m_ucCenter = 0;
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
GCEffectRotate::~GCEffectRotate()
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
GCClassMP( GCEffectRotate )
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
GCClassCBMP( GCEffectRotate )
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
short GCEffectRotate::ImportProperty( const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame )
{
	GEffectRotateProperty *pEffectRotate;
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
	GCEffectRotate::m_pKeyFrame = (GEffectRotateProperty*)GMMemoryAlloc( GCEffectRotate::m_ucMemorySpaceType, GCEffectRotate::m_ucMemorySpacePlane, sizeof(GEffectRotateProperty)*ulKeyFrameNum );
	if( GCEffectRotate::m_pKeyFrame == NULL ){
#ifdef CHECK_MEM
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
#endif
		return FALSE;
	}

	pEffectRotate = (GEffectRotateProperty*)pProperty->pvEffect;
	for( ulKeyFrameIndex = 0, ulEffectIndex = 0; ulKeyFrameIndex < ulKeyFrameNum; ulKeyFrameIndex++ ){
		if( pKeyFrame[ulKeyFrameIndex].ulExistenceEffect & GCEffectRotate::m_ulEffectBit ){
			// エフェクト状態が存在する場合は、エフェクト状態をコピーする
			memcpy( &GCEffectRotate::m_pKeyFrame[ulKeyFrameIndex],&pEffectRotate[ulEffectIndex++], sizeof(GEffectRotateProperty) );
		}else{
			// エフェクト状態が存在しない場合は、直前のエフェクト状態をコピーする
			memcpy( &GCEffectRotate::m_pKeyFrame[ulKeyFrameIndex],&GCEffectRotate::m_pKeyFrame[ulKeyFrameIndex-1], sizeof(GEffectRotateProperty) );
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
short GCEffectRotate::UpdateKeyFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	long lAngle;
#ifdef ENABLE_INTERPOLATION
	long lNextAngle;
#endif /*ENABLE_INTERPOLATION*/
	long lOldAngle;
	unsigned char ucOldCenter;
	short nRet = 0;

	// 前回値を記録
	lOldAngle =  GCEffectRotate::m_lAngle >> GEFFECT_FIXED_POINT_SHIFT;
	ucOldCenter = GCEffectRotate::m_ucCenter;

	// 現在位置を記憶する
	lAngle = GCEffectRotate::m_pKeyFrame[ulKeyFrameIndex].nAngle;
	GCEffectRotate::m_lAngle = lAngle << GEFFECT_FIXED_POINT_SHIFT;
	GCEffectRotate::m_ucCenter = GCEffectRotate::m_pKeyFrame[ulKeyFrameIndex].ucCenter;

	// 前回値と現在位置を比較
	if( lOldAngle != lAngle ){
		nRet = 1;
	}
	if( ucOldCenter != GCEffectRotate::m_ucCenter ){
		nRet = 1;
	}

#ifdef ENABLE_INTERPOLATION
	// 補間処理
	if( nInterpolation == TRUE ){
		// 補間処理あり
		if( pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo > 1 ){
			// キーフレーム間が2フレーム以上ある場合、補間用の値を計算し保持する。
			lNextAngle = GCEffectRotate::m_pKeyFrame[ulNextKeyFrameIndex].nAngle;
			lNextAngle <<= GEFFECT_FIXED_POINT_SHIFT;
			GCEffectRotate::m_lDeltaAngle = (lNextAngle - GCEffectRotate::m_lAngle)/(long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo);
		}else{
			// キーフレーム間が2フレーム以上ないため、補間用の値を0とする。
			GCEffectRotate::m_lDeltaAngle = 0;
		}
	}
#endif /*ENABLE_INTERPOLATION*/

	/* 描画更新領域計算用パラメータ設定 */
	GDEffectParamSetRotate( (short)(GCEffectRotate::m_lAngle >> GEFFECT_FIXED_POINT_SHIFT), GCEffectRotate::m_ucCenter);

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
short GCEffectRotate::UpdateInbetweenFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	long lOldAngle;
	short nRet = 0;

	// 前回値を記録
	lOldAngle =  GCEffectRotate::m_lAngle >> GEFFECT_FIXED_POINT_SHIFT;

	GCEffectRotate::m_lAngle += GCEffectRotate::m_lDeltaAngle;

	// 前回値と現在位置を比較
	if( lOldAngle != ( GCEffectRotate::m_lAngle >> GEFFECT_FIXED_POINT_SHIFT ) ){
		nRet = 1;
	}

	/* 描画更新領域計算用パラメータ設定 */
	GDEffectParamSetRotate( (short)(GCEffectRotate::m_lAngle >> GEFFECT_FIXED_POINT_SHIFT), GCEffectRotate::m_ucCenter);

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
 *
 */
void GCEffectRotate::Delete()
{
	if( GCEffectRotate::m_pKeyFrame != NULL ){
		GMMemoryFree( GCEffectRotate::m_ucMemorySpaceType, GCEffectRotate::m_ucMemorySpacePlane, GCEffectRotate::m_pKeyFrame );		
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
short GCEffectRotate::AfterPaint( GCWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest )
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

	gbDest->geRotate.nAngle = (short)(GCEffectRotate::m_lAngle >> GEFFECT_FIXED_POINT_SHIFT);
	gbDest->geRotate.ucCenter = GCEffectRotate::m_ucCenter;
	if(gbDest->geRotate.nAngle != 0) {
		gbDest->ucIsRotate = 1;
	}

	return TRUE;
}
