#include <stdlib.h>
#include <string.h>
#include "gceffectviewchange.hpp"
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
GCEffectViewChange::GCEffectViewChange()
{
	m_pKeyFrame = NULL;
	m_lX = 0;
	m_lY = 0;
	m_lWidth = 0;						// 幅
	m_lHeight = 0;						// 高さ
	m_lDeltaX = 0;
	m_lDeltaY = 0;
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
GCEffectViewChange::~GCEffectViewChange()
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
GCClassMP( GCEffectViewChange )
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
GCClassCBMP( GCEffectViewChange )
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
short GCEffectViewChange::ImportProperty( const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame )
{
	GEffectViewChangeProperty *pEffectViewChange;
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

	// エフェクト状態コピー用のメモリ領域確保
	GCEffectViewChange::m_pKeyFrame = (GEffectViewChangeProperty*)GMMemoryAlloc( GCEffectViewChange::m_ucMemorySpaceType, GCEffectViewChange::m_ucMemorySpacePlane, sizeof(GEffectViewChangeProperty)*ulKeyFrameNum );
	if( GCEffectViewChange::m_pKeyFrame == NULL ){
#ifdef CHECK_MEM
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
#endif
		return FALSE;
	}

	pEffectViewChange = (GEffectViewChangeProperty*)pProperty->pvEffect;
	for( ulKeyFrameIndex = 0, ulEffectIndex = 0; ulKeyFrameIndex < ulKeyFrameNum; ulKeyFrameIndex++ ){
		if( pKeyFrame[ulKeyFrameIndex].ulExistenceEffect & GCEffectViewChange::m_ulEffectBit ){
			// エフェクト状態が存在する場合は、エフェクト状態をコピーする
			memcpy( &GCEffectViewChange::m_pKeyFrame[ulKeyFrameIndex],&pEffectViewChange[ulEffectIndex++], sizeof(GEffectViewChangeProperty) );
		}else{
			// エフェクト状態が存在しない場合は、直前のエフェクト状態をコピーする
			memcpy( &GCEffectViewChange::m_pKeyFrame[ulKeyFrameIndex],&GCEffectViewChange::m_pKeyFrame[ulKeyFrameIndex-1], sizeof(GEffectViewChangeProperty) );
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
short GCEffectViewChange::UpdateKeyFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	long lX,lY;
	long lWidth,lHeight;
	long lOldX,lOldY,lOldWidth,lOldHeight;
	short nRet = 0;
#ifdef ENABLE_INTERPOLATION
	long lNextX;
	long lNextY;
	long lNextWidth;
	long lNextHeight;
#endif /* ENABLE_INTERPOLATION */

	// 前回値を記録
	lOldX = GCEffectViewChange::m_lX >> GEFFECT_FIXED_POINT_SHIFT;
	lOldY = GCEffectViewChange::m_lY >> GEFFECT_FIXED_POINT_SHIFT;
	lOldWidth = GCEffectViewChange::m_lWidth >> GEFFECT_FIXED_POINT_SHIFT;
	lOldHeight = GCEffectViewChange::m_lHeight >> GEFFECT_FIXED_POINT_SHIFT;

	// 現在位置を記憶する
	lX = GCEffectViewChange::m_pKeyFrame[ulKeyFrameIndex].nX;
	GCEffectViewChange::m_lX = lX << GEFFECT_FIXED_POINT_SHIFT;
	lY = GCEffectViewChange::m_pKeyFrame[ulKeyFrameIndex].nY;
	GCEffectViewChange::m_lY = lY << GEFFECT_FIXED_POINT_SHIFT;
	lWidth = GCEffectViewChange::m_pKeyFrame[ulKeyFrameIndex].nWidth;
	GCEffectViewChange::m_lWidth = lWidth << GEFFECT_FIXED_POINT_SHIFT;
	lHeight = GCEffectViewChange::m_pKeyFrame[ulKeyFrameIndex].nHeight;
	GCEffectViewChange::m_lHeight = lHeight << GEFFECT_FIXED_POINT_SHIFT;

	// 前回値と現在位置を比較
	if( lOldX != lX ){
		nRet = 1;
	}
	if( lOldY != lY ){
		nRet = 1;
	}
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
			lNextX = GCEffectViewChange::m_pKeyFrame[ulNextKeyFrameIndex].nX;
			lNextX <<= GEFFECT_FIXED_POINT_SHIFT;
			GCEffectViewChange::m_lDeltaX = (lNextX - GCEffectViewChange::m_lX)/(long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo);
			lNextY = GCEffectViewChange::m_pKeyFrame[ulNextKeyFrameIndex].nY;
			lNextY <<= GEFFECT_FIXED_POINT_SHIFT;
			GCEffectViewChange::m_lDeltaY = (lNextY - GCEffectViewChange::m_lY)/(long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo);
			lNextWidth = GCEffectViewChange::m_pKeyFrame[ulNextKeyFrameIndex].nWidth;
			lNextWidth <<= GEFFECT_FIXED_POINT_SHIFT;
			GCEffectViewChange::m_lDeltaWidth = (lNextWidth - GCEffectViewChange::m_lWidth)/(long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo);
			lNextHeight = GCEffectViewChange::m_pKeyFrame[ulNextKeyFrameIndex].nHeight;
			lNextHeight <<= GEFFECT_FIXED_POINT_SHIFT;
			GCEffectViewChange::m_lDeltaHeight = (lNextHeight - GCEffectViewChange::m_lHeight)/(long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo);
		}else{
			// キーフレーム間が2フレーム以上ないため、補間用の値を0とする。
			GCEffectViewChange::m_lDeltaX = 0;
			GCEffectViewChange::m_lDeltaY = 0;
			GCEffectViewChange::m_lDeltaWidth = 0;
			GCEffectViewChange::m_lDeltaHeight = 0;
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
 *	<return>		:	0>:	処理失敗
 *						0:	変化なし
 *						1:	変化あり
 *
 *	<description>	:	ulKeyFrameIndexで指定されるキーフレームの状態に設定する。
 *
 */
short GCEffectViewChange::UpdateInbetweenFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	long lOldX,lOldY,lOldWidth,lOldHeight;
	short nRet = 0;

	// 前回値を記録
	lOldX = GCEffectViewChange::m_lX >> GEFFECT_FIXED_POINT_SHIFT;
	lOldY = GCEffectViewChange::m_lY >> GEFFECT_FIXED_POINT_SHIFT;
	lOldWidth = GCEffectViewChange::m_lWidth >> GEFFECT_FIXED_POINT_SHIFT;
	lOldHeight = GCEffectViewChange::m_lHeight >> GEFFECT_FIXED_POINT_SHIFT;

	GCEffectViewChange::m_lX += GCEffectViewChange::m_lDeltaX;
	GCEffectViewChange::m_lY += GCEffectViewChange::m_lDeltaY;
	GCEffectViewChange::m_lWidth += GCEffectViewChange::m_lDeltaWidth;
	GCEffectViewChange::m_lHeight += GCEffectViewChange::m_lDeltaHeight;

	// 前回値と現在位置を比較
	if( lOldX != ( GCEffectViewChange::m_lX >> GEFFECT_FIXED_POINT_SHIFT )){
		nRet = 1;
	}
	if( lOldY != ( GCEffectViewChange::m_lY >> GEFFECT_FIXED_POINT_SHIFT )){
		nRet = 1;
	}
	if( lOldWidth != ( GCEffectViewChange::m_lWidth >> GEFFECT_FIXED_POINT_SHIFT )){
		nRet = 1;
	}
	if( lOldHeight != ( GCEffectViewChange::m_lHeight >> GEFFECT_FIXED_POINT_SHIFT )){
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
 *
 *	<exception>		:	
 */
void GCEffectViewChange::Delete()
{
	if( GCEffectViewChange::m_pKeyFrame != NULL ){
		GMMemoryFree( GCEffectViewChange::m_ucMemorySpaceType, GCEffectViewChange::m_ucMemorySpacePlane, GCEffectViewChange::m_pKeyFrame );		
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
 *						2005.03.10	K. Hara
 *						- 外周線の幅に対応
 *
 */
short GCEffectViewChange::AfterPaint( GCWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest )
{
	short nWidth;
	short nHeight;
	short nVXmin;
	short nVYmin;
	short nVWidth;
	short nVHeight;
	short nXOver;
	short nYOver;
	short nW, nH;
	short nLeft, nRight;	/* 外周線の幅分のオフセット値	*/
	short nTop, nBottom;	/* 〃							*/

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

	/* 外周線の幅分のオフセット値を一旦保持	*/
	nLeft   = (short)(gbSrc->nOriginX-gbSrc->nX);
	nRight  = (short)((gbSrc->nX+gbSrc->nDrawWidth -1)-(gbSrc->nOriginX+gbSrc->nWidth -1));
	nTop    = (short)(gbSrc->nOriginY-gbSrc->nY);
	nBottom = (short)((gbSrc->nY+gbSrc->nDrawHeight-1)-(gbSrc->nOriginY+gbSrc->nHeight-1));

	nWidth  = gbSrc->nWidth;
	nHeight = gbSrc->nHeight;

	nVXmin = (short)(GCEffectViewChange::m_lX >> GEFFECT_FIXED_POINT_SHIFT);
	nVYmin = (short)(GCEffectViewChange::m_lY >> GEFFECT_FIXED_POINT_SHIFT);
	nVWidth = (short)(GCEffectViewChange::m_lWidth >> GEFFECT_FIXED_POINT_SHIFT);
	nVHeight = (short)(GCEffectViewChange::m_lHeight >> GEFFECT_FIXED_POINT_SHIFT);

	if(nVXmin > nWidth) {
		return FALSE;
	} else if((nVXmin + nVWidth) > nWidth) {
		nXOver = (short)((nVXmin + nVWidth) - nWidth);
		nW = (short)(gbDest->nWidth * (nVWidth - nXOver) / nVWidth);
		if(nW == 0) {
			return FALSE;
		}
		gbDest->nWidth = nW;
		nVWidth = (short)(nVWidth - nXOver);
		if(nVWidth <= 0) {
			return FALSE;
		}
	}

	if(nVYmin > nHeight) {
		return FALSE;
	} else if((nVYmin + nVHeight) > nHeight) {
		nYOver = (short)((nVYmin + nVHeight) - nHeight);
		nH = (short)(gbDest->nHeight * (nVHeight - nYOver) / nVHeight);
		if(nH == 0) {
			return FALSE;
		}
		gbDest->nHeight = nH;
		nVHeight = (short)(nVHeight - nYOver);
		if(nVHeight <= 0) {
			return FALSE;
		}
	}

	gbSrc->nX = (short)(GCEffectViewChange::m_lX >> GEFFECT_FIXED_POINT_SHIFT);
	gbSrc->nY = (short)(GCEffectViewChange::m_lY >> GEFFECT_FIXED_POINT_SHIFT);
	gbSrc->nWidth  = nVWidth;
	gbSrc->nHeight = nVHeight;
	/* 外周線の幅分のオフセット値を反映	*/
	gbSrc->nOriginX = (short)(gbSrc->nX+nLeft);
	gbSrc->nOriginY = (short)(gbSrc->nY+nTop );
	gbSrc->nDrawWidth  = (short)(gbSrc->nWidth +nLeft+nRight);
	gbSrc->nDrawHeight = (short)(gbSrc->nHeight+nTop+nBottom);

	return TRUE;
}
