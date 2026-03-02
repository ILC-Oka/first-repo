#include <stdlib.h>
#include <string.h>
#include "gceffecttextalpha.hpp"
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
GCEffectTextAlpha::GCEffectTextAlpha()
{
	m_pKeyFrame = NULL;
	m_lAlpha = 0;
	m_lDeltaAlpha = 0;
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
GCEffectTextAlpha::~GCEffectTextAlpha()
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
GCClassMP( GCEffectTextAlpha )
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
GCClassCBMP( GCEffectTextAlpha )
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
short GCEffectTextAlpha::ImportProperty( const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame )
{
	GEffectTextAlphaProperty *pEffectTextAlpha;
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
	 GCEffectTextAlpha::m_pKeyFrame = (GEffectTextAlphaProperty*)GMMemoryAlloc( GCEffectTextAlpha::m_ucMemorySpaceType, GCEffectTextAlpha::m_ucMemorySpacePlane, sizeof(GEffectTextAlphaProperty)*ulKeyFrameNum );
	if(  GCEffectTextAlpha::m_pKeyFrame == NULL ){
#ifdef CHECK_MEM
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
#endif
		return FALSE;
	}

	pEffectTextAlpha = (GEffectTextAlphaProperty*)pProperty->pvEffect;
	for( ulKeyFrameIndex = 0, ulEffectIndex = 0; ulKeyFrameIndex < ulKeyFrameNum; ulKeyFrameIndex++ ){
		if( pKeyFrame[ulKeyFrameIndex].ulExistenceEffect & GCEffectTextAlpha::m_ulEffectBit ){
			// エフェクト状態が存在する場合は、エフェクト状態をコピーする
			memcpy( & GCEffectTextAlpha::m_pKeyFrame[ulKeyFrameIndex],&pEffectTextAlpha[ulEffectIndex++], sizeof(GEffectTextAlphaProperty) );
		}else{
			// エフェクト状態が存在しない場合は、直前のエフェクト状態をコピーする
			memcpy( & GCEffectTextAlpha::m_pKeyFrame[ulKeyFrameIndex],& GCEffectTextAlpha::m_pKeyFrame[ulKeyFrameIndex-1], sizeof(GEffectTextAlphaProperty) );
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
 *	<return>		:	0:	変化なし (or 処理失敗)
 *						1:	変化あり
 *						2:	変化あり＆キャッシュクリア要
 *
 *	<description>	:	ulKeyFrameIndexで指定されるキーフレームの状態に設定する。
 *
 */
short GCEffectTextAlpha::UpdateKeyFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	long lAlpha;
	long lOldAlpha;
	short nRet = 0;
#ifdef ENABLE_INTERPOLATION
	long lNextAlpha;
#endif /* ENABLE_INTERPOLATION */

	// 前回値を記録
	lOldAlpha =  GCEffectTextAlpha::m_lAlpha >> GEFFECT_FIXED_POINT_SHIFT;

	// 現在位置を記憶する
	lAlpha =  GCEffectTextAlpha::m_pKeyFrame[ulKeyFrameIndex].ucAlpha;
	 GCEffectTextAlpha::m_lAlpha = lAlpha << GEFFECT_FIXED_POINT_SHIFT;

	// 前回値と現在位置を比較
	if( lOldAlpha != lAlpha ){
		nRet = 2;
	}

#ifdef ENABLE_INTERPOLATION
	// 補間処理
	if( nInterpolation == TRUE ){
		// 補間処理あり
		if( pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo > 1 ){
			// キーフレーム間が2フレーム以上ある場合、補間用の値を計算し保持する。
			lNextAlpha =  GCEffectTextAlpha::m_pKeyFrame[ulNextKeyFrameIndex].ucAlpha;
			lNextAlpha <<= GEFFECT_FIXED_POINT_SHIFT;
			 GCEffectTextAlpha::m_lDeltaAlpha = (lNextAlpha -  GCEffectTextAlpha::m_lAlpha)/(long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo);
		}else{
			// キーフレーム間が2フレーム以上ないため、補間用の値を0とする。
			 GCEffectTextAlpha::m_lDeltaAlpha = 0;
		}
	}
#endif /* ENABLE_INTERPOLATION */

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
 *	<return>		:	0:	変化なし (or 処理失敗)
 *						1:	変化あり
 *						2:	変化あり＆キャッシュクリア要
 *
 *	<description>	:	ulKeyFrameIndexで指定されるキーフレームの状態に設定する。
 *
 */
short GCEffectTextAlpha::UpdateInbetweenFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	long lOldAlpha;
	short nRet = 0;

	// 前回値を記録
	lOldAlpha =  GCEffectTextAlpha::m_lAlpha >> GEFFECT_FIXED_POINT_SHIFT;

	GCEffectTextAlpha::m_lAlpha +=  GCEffectTextAlpha::m_lDeltaAlpha;

	// 前回値と現在位置を比較
	if( lOldAlpha != ( GCEffectTextAlpha::m_lAlpha >> GEFFECT_FIXED_POINT_SHIFT) ){
		nRet = 2;
	}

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
void GCEffectTextAlpha::Delete()
{
	if(  GCEffectTextAlpha::m_pKeyFrame != NULL ){
		GMMemoryFree( GCEffectTextAlpha::m_ucMemorySpaceType, GCEffectTextAlpha::m_ucMemorySpacePlane,  GCEffectTextAlpha::m_pKeyFrame );		
	}
}

/*
 *	<histroy>		:  1.00   Y.Nakano	  関数作成		(2005/1/21)		
 *
 *	<summary>		:	描画前エフェクト処理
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
short GCEffectTextAlpha::BeforePaint( GCWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest )
{
	HGDRAW hDraw;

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

	/* 描画ハンドル取得 */
	hDraw = pDC->GetHGDRAW();

	hDraw->ucHasTextAlpha = 1;
	hDraw->ucTextAlpha = (unsigned char)( GCEffectTextAlpha::m_lAlpha >> GEFFECT_FIXED_POINT_SHIFT );

	return TRUE;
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
short GCEffectTextAlpha::AfterPaint( GCWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest )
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

	return TRUE;
}
