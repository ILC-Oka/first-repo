#include <stdlib.h>
#include <string.h>
#include "gceffectstretch.hpp"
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
GCEffectStretch::GCEffectStretch()
{
	m_pKeyFrame = NULL;
	m_lWidth = 0;						// 幅
	m_lHeight = 0;						// 高さ
	m_lDeltaWidth = 0;
	m_lDeltaHeight = 0;
	m_grBeforeBounds.nXmin = 0;
	m_grBeforeBounds.nYmin = 0;
	m_grBeforeBounds.nXmax = 0;
	m_grBeforeBounds.nYmax = 0;
	m_ucInitial = 0;			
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
GCEffectStretch::~GCEffectStretch()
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
GCClassMP( GCEffectStretch )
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
GCClassCBMP( GCEffectStretch )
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
short GCEffectStretch::ImportProperty( const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame )
{
	GEffectStretchProperty *pEffectStretch;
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
	GCEffectStretch::m_pKeyFrame = (GEffectStretchProperty*)GMMemoryAlloc( GCEffectStretch::m_ucMemorySpaceType, GCEffectStretch::m_ucMemorySpacePlane, sizeof(GEffectStretchProperty)*ulKeyFrameNum );
	if( GCEffectStretch::m_pKeyFrame == NULL ){
#ifdef CHECK_MEM
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
#endif
		return FALSE;
	}

	pEffectStretch = (GEffectStretchProperty*)pProperty->pvEffect;
	for( ulKeyFrameIndex = 0, ulEffectIndex = 0; ulKeyFrameIndex < ulKeyFrameNum; ulKeyFrameIndex++ ){
		if( pKeyFrame[ulKeyFrameIndex].ulExistenceEffect & GCEffectStretch::m_ulEffectBit ){
			// エフェクト状態が存在する場合は、エフェクト状態をコピーする
			memcpy( &GCEffectStretch::m_pKeyFrame[ulKeyFrameIndex],&pEffectStretch[ulEffectIndex++], sizeof(GEffectStretchProperty) );
		}else{
			// エフェクト状態が存在しない場合は、直前のエフェクト状態をコピーする
			memcpy( &GCEffectStretch::m_pKeyFrame[ulKeyFrameIndex],&GCEffectStretch::m_pKeyFrame[ulKeyFrameIndex-1], sizeof(GEffectStretchProperty) );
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
short GCEffectStretch::UpdateKeyFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	long lWidth,lHeight;
#ifdef ENABLE_INTERPOLATION
	long lNextWidth;
	long lNextHeight;
#endif /* ENABLE_INTERPOLATION */
	long lOldWidth,lOldHeight;
	short nRet = 0;

	// 前回値を記録
	lOldWidth = GCEffectStretch::m_lWidth >> GEFFECT_FIXED_POINT_SHIFT;
	lOldHeight = GCEffectStretch::m_lHeight >> GEFFECT_FIXED_POINT_SHIFT;

	// 現在位置を記憶する
	lWidth = GCEffectStretch::m_pKeyFrame[ulKeyFrameIndex].nWidth;
	GCEffectStretch::m_lWidth = lWidth << GEFFECT_FIXED_POINT_SHIFT;
	lHeight = GCEffectStretch::m_pKeyFrame[ulKeyFrameIndex].nHeight;
	GCEffectStretch::m_lHeight = lHeight << GEFFECT_FIXED_POINT_SHIFT;

	// 前回値と現在位置を比較
	if( lOldWidth != lWidth ){
		nRet = 1;
	}
	if( lOldHeight != lHeight ){
		nRet = 1;
	}

#ifdef ENABLE_INTERPOLATION
	// 補間処理
	if( nInterpolation == TRUE ){
		// 補間処理あり
		if( pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo > 1 ){
			// キーフレーム間が2フレーム以上ある場合、補間用の値を計算し保持する。
			lNextWidth = GCEffectStretch::m_pKeyFrame[ulNextKeyFrameIndex].nWidth;
			lNextWidth <<= GEFFECT_FIXED_POINT_SHIFT;
			GCEffectStretch::m_lDeltaWidth = (lNextWidth - GCEffectStretch::m_lWidth)/(long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo);
			lNextHeight = GCEffectStretch::m_pKeyFrame[ulNextKeyFrameIndex].nHeight;
			lNextHeight <<= GEFFECT_FIXED_POINT_SHIFT;
			GCEffectStretch::m_lDeltaHeight = (lNextHeight - GCEffectStretch::m_lHeight)/(long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo);
		}else{
			// キーフレーム間が2フレーム以上ないため、補間用の値を0とする。
			GCEffectStretch::m_lDeltaWidth = 0;
			GCEffectStretch::m_lDeltaHeight = 0;
		}
	}
#endif /* ENABLE_INTERPOLATION */

	/* 描画更新領域計算用パラメータ設定 */
	GDEffectParamSetStretch((short)(GCEffectStretch::m_lWidth >> GEFFECT_FIXED_POINT_SHIFT),  
							(short)(GCEffectStretch::m_lHeight >> GEFFECT_FIXED_POINT_SHIFT));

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
short GCEffectStretch::UpdateInbetweenFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	long lOldWidth,lOldHeight;
	short nRet = 0;

	// 前回値を記録
	lOldWidth = GCEffectStretch::m_lWidth >> GEFFECT_FIXED_POINT_SHIFT;
	lOldHeight = GCEffectStretch::m_lHeight >> GEFFECT_FIXED_POINT_SHIFT;

	GCEffectStretch::m_lWidth += GCEffectStretch::m_lDeltaWidth;
	GCEffectStretch::m_lHeight += GCEffectStretch::m_lDeltaHeight;

	// 前回値と現在位置を比較
	if( lOldWidth != (GCEffectStretch::m_lWidth >> GEFFECT_FIXED_POINT_SHIFT) ){
		nRet = 1;
	}
	if( lOldHeight != (GCEffectStretch::m_lHeight >> GEFFECT_FIXED_POINT_SHIFT) ){
		nRet = 1;
	}

	/* 描画更新領域計算用パラメータ設定 */
	GDEffectParamSetStretch((short)(GCEffectStretch::m_lWidth >> GEFFECT_FIXED_POINT_SHIFT),  
							(short)(GCEffectStretch::m_lHeight >> GEFFECT_FIXED_POINT_SHIFT));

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
void GCEffectStretch::Delete()
{
	if( GCEffectStretch::m_pKeyFrame != NULL ){
		GMMemoryFree( GCEffectStretch::m_ucMemorySpaceType, GCEffectStretch::m_ucMemorySpacePlane, GCEffectStretch::m_pKeyFrame );		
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
short GCEffectStretch::AfterPaint( GCWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest )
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

	gbDest->nWidth = (short)(GCEffectStretch::m_lWidth >> GEFFECT_FIXED_POINT_SHIFT);
	gbDest->nHeight = (short)(GCEffectStretch::m_lHeight >> GEFFECT_FIXED_POINT_SHIFT);

	return TRUE;
}


