#include <stdlib.h>
#include <string.h>
#include "gceffecttextshade.hpp"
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
GCEffectTextShade::GCEffectTextShade()
{
	m_pKeyFrame = NULL;
	m_lWidth = 0;
	m_lDeltaWidth = 0;
	m_ucDirection = 0;
	m_ucReserve1 = 0;
	m_ucReserve2 = 0;
	m_ucReserve3 = 0;

	m_gcShadeColor = RGB16(0, 0, 0);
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
GCEffectTextShade::~GCEffectTextShade()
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
GCClassMP( GCEffectTextShade )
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
GCClassCBMP( GCEffectTextShade )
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
short GCEffectTextShade::ImportProperty( const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame )
{
	GEffectTextShadeProperty *pEffectTextShade;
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
	GCEffectTextShade::m_pKeyFrame = (GEffectTextShadeProperty*)GMMemoryAlloc( GCEffectTextShade::m_ucMemorySpaceType, GCEffectTextShade::m_ucMemorySpacePlane, sizeof(GEffectTextShadeProperty)*ulKeyFrameNum );
	if( GCEffectTextShade::m_pKeyFrame == NULL ){
#ifdef CHECK_MEM
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
#endif
		return FALSE;
	}

	pEffectTextShade = (GEffectTextShadeProperty*)pProperty->pvEffect;
	for( ulKeyFrameIndex = 0, ulEffectIndex = 0; ulKeyFrameIndex < ulKeyFrameNum; ulKeyFrameIndex++ ){
		if( pKeyFrame[ulKeyFrameIndex].ulExistenceEffect & GCEffectTextShade::m_ulEffectBit ){
			// エフェクト状態が存在する場合は、エフェクト状態をコピーする
			memcpy( &GCEffectTextShade::m_pKeyFrame[ulKeyFrameIndex],&pEffectTextShade[ulEffectIndex++], sizeof(GEffectTextShadeProperty) );
		}else{
			// エフェクト状態が存在しない場合は、直前のエフェクト状態をコピーする
			memcpy( &GCEffectTextShade::m_pKeyFrame[ulKeyFrameIndex],&GCEffectTextShade::m_pKeyFrame[ulKeyFrameIndex-1], sizeof(GEffectTextShadeProperty) );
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
short GCEffectTextShade::UpdateKeyFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	long lWidth;
#ifdef ENABLE_INTERPOLATION
	long lNextWidth;
#endif /* ENABLE_INTERPOLATION */
	long lOldWidth;
	GColor gcOldShadeColor;
	unsigned char ucDirection;
	short nRet = 0;

	// 前回値を記録
	lOldWidth = GCEffectTextShade::m_lWidth >> GEFFECT_FIXED_POINT_SHIFT;
	gcOldShadeColor = GCEffectTextShade::m_gcShadeColor;
	ucDirection = GCEffectTextShade::m_ucDirection;

	// 現在位置を記憶する
	lWidth = GCEffectTextShade::m_pKeyFrame[ulKeyFrameIndex].ucWidth;
	GCEffectTextShade::m_lWidth = lWidth << GEFFECT_FIXED_POINT_SHIFT;

	GCEffectTextShade::m_gcShadeColor = GCEffectTextShade::m_pKeyFrame[ulKeyFrameIndex].gcShadeColor;
	GCEffectTextShade::m_ucDirection = GCEffectTextShade::m_pKeyFrame[ulKeyFrameIndex].ucDirection;

	// 前回値と現在位置を比較
	if( lOldWidth != lWidth ){
		if( (lOldWidth == 0 && lWidth != 0) ||
			(lOldWidth != 0 && lWidth == 0) ) {
			nRet = 2;
		}
		else {
			nRet = 1;
		}
	}	
	if( gcOldShadeColor != GCEffectTextShade::m_gcShadeColor  ){
		nRet = 2;
	}
	if( ucDirection != GCEffectTextShade::m_ucDirection  ){
		nRet = 2;
	}

#ifdef ENABLE_INTERPOLATION
	// 補間処理
	if( nInterpolation == TRUE ){
		// 補間処理あり
		if( pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo > 1 ){
			// キーフレーム間が2フレーム以上ある場合、補間用の値を計算し保持する。
			lNextWidth = GCEffectTextShade::m_pKeyFrame[ulNextKeyFrameIndex].ucWidth;
			lNextWidth <<= GEFFECT_FIXED_POINT_SHIFT;
			GCEffectTextShade::m_lDeltaWidth = (lNextWidth - GCEffectTextShade::m_lWidth)/(long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo);
		}else{
			// キーフレーム間が2フレーム以上ないため、補間用の値を0とする。
			GCEffectTextShade::m_lDeltaWidth = 0;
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
short GCEffectTextShade::UpdateInbetweenFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	long lOldWidth;
	long lNewWidth;
	short nRet = 0;

	// 前回値を記録
	lOldWidth = GCEffectTextShade::m_lWidth >> GEFFECT_FIXED_POINT_SHIFT;

	GCEffectTextShade::m_lWidth += GCEffectTextShade::m_lDeltaWidth;
	lNewWidth = GCEffectTextShade::m_lWidth >> GEFFECT_FIXED_POINT_SHIFT;

	// 前回値と現在値を比較
	if( lOldWidth != lNewWidth ) {
		if( (lOldWidth == 0 && lNewWidth != 0) ||
			(lOldWidth != 0 && lNewWidth == 0) ) {
			nRet = 2;
		}
		else {
			nRet = 1;
		}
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
void GCEffectTextShade::Delete()
{
	if( GCEffectTextShade::m_pKeyFrame != NULL ){
		GMMemoryFree( GCEffectTextShade::m_ucMemorySpaceType, GCEffectTextShade::m_ucMemorySpacePlane, GCEffectTextShade::m_pKeyFrame );		
	}
}

/*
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
 *	<histroy>		:  1.00   Y.Nakano	  関数作成		(2005/1/21)		
 *
 *						2005.03.09	K. Hara
 *						- 外周線の幅に対応
 *
 */
short GCEffectTextShade::BeforePaint( GCWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest )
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
	GDEffectTextShade( hDraw, &rRect, 0, (short)(GCEffectTextShade::m_lWidth >> GEFFECT_FIXED_POINT_SHIFT), GCEffectTextShade::m_ucDirection, GCEffectTextShade::m_gcShadeColor) ;

	return TRUE;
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
short GCEffectTextShade::AfterPaint( GCWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest )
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

	GDEffectTextShade( hDraw, &rRect, 1, (short)(GCEffectTextShade::m_lWidth >> GEFFECT_FIXED_POINT_SHIFT), GCEffectTextShade::m_ucDirection, GCEffectTextShade::m_gcShadeColor) ;

	return TRUE;
}


