#include <stdlib.h>
#include <string.h>
#include "gceffectfocusshade.hpp"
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
GCEffectFocusShade::GCEffectFocusShade()
{
	m_pKeyFrame = NULL;
	m_lWidth = 0;
	m_lDeltaWidth = 0;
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
GCEffectFocusShade::~GCEffectFocusShade()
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
GCClassMP( GCEffectFocusShade )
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
GCClassCBMP( GCEffectFocusShade )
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
short GCEffectFocusShade::ImportProperty( const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame )
{
	GEffectFocusShadeProperty *pEffectFocusShade;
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
	GCEffectFocusShade::m_pKeyFrame = (GEffectFocusShadeProperty*)GMMemoryAlloc( GCEffectFocusShade::m_ucMemorySpaceType, GCEffectFocusShade::m_ucMemorySpacePlane, sizeof(GEffectFocusShadeProperty)*ulKeyFrameNum );
	if( GCEffectFocusShade::m_pKeyFrame == NULL ){
#ifdef CHECK_MEM
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
#endif
		return FALSE;
	}

	pEffectFocusShade = (GEffectFocusShadeProperty*)pProperty->pvEffect;
	for( ulKeyFrameIndex = 0, ulEffectIndex = 0; ulKeyFrameIndex < ulKeyFrameNum; ulKeyFrameIndex++ ){
		if( pKeyFrame[ulKeyFrameIndex].ulExistenceEffect & GCEffectFocusShade::m_ulEffectBit ){
			// エフェクト状態が存在する場合は、エフェクト状態をコピーする
			memcpy( &GCEffectFocusShade::m_pKeyFrame[ulKeyFrameIndex],&pEffectFocusShade[ulEffectIndex++], sizeof(GEffectFocusShadeProperty) );
		}else{
			// エフェクト状態が存在しない場合は、直前のエフェクト状態をコピーする
			memcpy( &GCEffectFocusShade::m_pKeyFrame[ulKeyFrameIndex],&GCEffectFocusShade::m_pKeyFrame[ulKeyFrameIndex-1], sizeof(GEffectFocusShadeProperty) );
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
short GCEffectFocusShade::UpdateKeyFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	long lWidth;
#ifdef ENABLE_INTERPOLATION
	long lNextWidth;
#endif /*ENABLE_INTERPOLATION*/
	long lOldWidth;
	short nRet = 0;

	// 前回値を記録
	lOldWidth = GCEffectFocusShade::m_lWidth >> GEFFECT_FIXED_POINT_SHIFT;

	// 現在位置を記憶する
	lWidth = GCEffectFocusShade::m_pKeyFrame[ulKeyFrameIndex].ucWidth;
	GCEffectFocusShade::m_lWidth = lWidth << GEFFECT_FIXED_POINT_SHIFT;

	// 前回値と現在位置を比較
	if( lOldWidth != lWidth ){
		nRet = 1;
	}

#ifdef ENABLE_INTERPOLATION
	// 補間処理
	if( nInterpolation == TRUE ){
		// 補間処理あり
		if( pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo > 1 ){
			// キーフレーム間が2フレーム以上ある場合、補間用の値を計算し保持する。
			lNextWidth = GCEffectFocusShade::m_pKeyFrame[ulNextKeyFrameIndex].ucWidth;
			lNextWidth <<= GEFFECT_FIXED_POINT_SHIFT;
			GCEffectFocusShade::m_lDeltaWidth = (lNextWidth - GCEffectFocusShade::m_lWidth)/(long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo);
		}else{
			// キーフレーム間が2フレーム以上ないため、補間用の値を0とする。
			GCEffectFocusShade::m_lDeltaWidth = 0;
		}
	}
#endif /*ENABLE_INTERPOLATION*/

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
short GCEffectFocusShade::UpdateInbetweenFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	long lOldWidth;
	short nRet = 0;

	// 前回値を記録
	lOldWidth = GCEffectFocusShade::m_lWidth >> GEFFECT_FIXED_POINT_SHIFT;

	GCEffectFocusShade::m_lWidth += GCEffectFocusShade::m_lDeltaWidth;

	// 前回値と現在位置を比較
	if( lOldWidth != ( GCEffectFocusShade::m_lWidth >> GEFFECT_FIXED_POINT_SHIFT )){
		nRet = 1;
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
void GCEffectFocusShade::Delete()
{
	if( GCEffectFocusShade::m_pKeyFrame != NULL ){
		GMMemoryFree( GCEffectFocusShade::m_ucMemorySpaceType, GCEffectFocusShade::m_ucMemorySpacePlane, GCEffectFocusShade::m_pKeyFrame );		
	}
}

/*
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
 *	<histroy>		:  1.00   Y.Nakano	  関数作成		(2005/1/21)		
 *
 *						2005.03.09	K. Hara
 *						- 外周線の幅に対応
 *
 */
short GCEffectFocusShade::AfterPaint( GCWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest )
{
	HGDRAW hDraw;
	GRect rRect;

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

	rRect.nXmin = gbSrc->nX;
	rRect.nYmin = gbSrc->nY;
	rRect.nXmax = (short)(gbSrc->nX + gbSrc->nDrawWidth  - 1);
	rRect.nYmax = (short)(gbSrc->nY + gbSrc->nDrawHeight - 1);
	GDEffectFocusShade( hDraw, &rRect, (short)(GCEffectFocusShade::m_lWidth >> GEFFECT_FIXED_POINT_SHIFT) );

	return TRUE;
}




