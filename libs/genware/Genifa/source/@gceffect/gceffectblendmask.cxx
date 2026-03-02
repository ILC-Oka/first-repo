#include <stdlib.h>
#include <string.h>
#include "gceffectblendmask.hpp"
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
GCEffectBlendMask::GCEffectBlendMask()
{
	m_pKeyFrame = NULL;
	m_usMaskID = 0;						/* ブレンドマスクID					*/
	m_lOffsetX = 0;						/* X座標オフセット					*/
	m_lOffsetY = 0;						/* Y座標オフセット					*/
	m_lWidth = 0;						/* マスクの表示幅					*/
	m_lHeight = 0;						/* マスクの表示高さ					*/
	m_lDeltaOffsetX = 0;				/* X座標オフセット					*/
	m_lDeltaOffsetY = 0;				/* Y座標オフセット					*/
	m_lDeltaWidth = 0;					/* マスクの表示幅					*/
	m_lDeltaHeight = 0;					/* マスクの表示高さ					*/
	m_pcMaskPattern = NULL;				/* マスクパターンのバッファアドレス  */
	m_ucOutOfBoundsEffect = 0;			/* マスク領域外の表示状態			*/
	m_ucReserve1 = 0;					/* 予約領域1						*/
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
GCEffectBlendMask::~GCEffectBlendMask()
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
GCClassMP( GCEffectBlendMask )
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
GCClassCBMP( GCEffectBlendMask )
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
short GCEffectBlendMask::ImportProperty( const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame )
{
	GEffectBlendMaskProperty *pEffectBlendMask;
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
	GCEffectBlendMask::m_pKeyFrame = (GEffectBlendMaskProperty*)GMMemoryAlloc( GCEffectBlendMask::m_ucMemorySpaceType, GCEffectBlendMask::m_ucMemorySpacePlane, sizeof(GEffectBlendMaskProperty)*ulKeyFrameNum );
	if( GCEffectBlendMask::m_pKeyFrame == NULL ){
#ifdef CHECK_MEM
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
#endif
		return FALSE;
	}

	pEffectBlendMask = (GEffectBlendMaskProperty*)pProperty->pvEffect;
	for( ulKeyFrameIndex = 0, ulEffectIndex = 0; ulKeyFrameIndex < ulKeyFrameNum; ulKeyFrameIndex++ ){
		if( pKeyFrame[ulKeyFrameIndex].ulExistenceEffect & GCEffectBlendMask::m_ulEffectBit ){
			// エフェクト状態が存在する場合は、エフェクト状態をコピーする
			memcpy( &GCEffectBlendMask::m_pKeyFrame[ulKeyFrameIndex],&pEffectBlendMask[ulEffectIndex++], sizeof(GEffectBlendMaskProperty) );
		}else{
			// エフェクト状態が存在しない場合は、直前のエフェクト状態をコピーする
			memcpy( &GCEffectBlendMask::m_pKeyFrame[ulKeyFrameIndex],&GCEffectBlendMask::m_pKeyFrame[ulKeyFrameIndex-1], sizeof(GEffectBlendMaskProperty) );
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
short GCEffectBlendMask::UpdateKeyFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	long lOffsetX,lOffsetY;
	long lWidth,lHeight;
	unsigned char usOldMaskID,ucOldOutOfBoundsEffect;
	long lOldOffsetX,lOldOffsetY;
	long lOldWidth,lOldHeight;
	short nRet = 0;
	short nMask = 0;

	// 前回値を記録
	usOldMaskID = (unsigned char)GCEffectBlendMask::m_usMaskID;
	lOldOffsetX = GCEffectBlendMask::m_lOffsetX >> GEFFECT_FIXED_POINT_SHIFT;
	lOldOffsetY = GCEffectBlendMask::m_lOffsetY >> GEFFECT_FIXED_POINT_SHIFT;
	lOldWidth = GCEffectBlendMask::m_lWidth >> GEFFECT_FIXED_POINT_SHIFT;
	lOldHeight = GCEffectBlendMask::m_lHeight >> GEFFECT_FIXED_POINT_SHIFT;
	ucOldOutOfBoundsEffect = GCEffectBlendMask::m_ucOutOfBoundsEffect;

	// 現在設定を記憶する
	GCEffectBlendMask::m_usMaskID = GCEffectBlendMask::m_pKeyFrame[ulKeyFrameIndex].usMaskID;
	lOffsetX = GCEffectBlendMask::m_pKeyFrame[ulKeyFrameIndex].nOffsetX;
	GCEffectBlendMask::m_lOffsetX = lOffsetX << GEFFECT_FIXED_POINT_SHIFT;
	lOffsetY = GCEffectBlendMask::m_pKeyFrame[ulKeyFrameIndex].nOffsetY;
	GCEffectBlendMask::m_lOffsetY = lOffsetY << GEFFECT_FIXED_POINT_SHIFT;
	lWidth = GCEffectBlendMask::m_pKeyFrame[ulKeyFrameIndex].nWidth;
	GCEffectBlendMask::m_lWidth = lWidth << GEFFECT_FIXED_POINT_SHIFT;
	lHeight = GCEffectBlendMask::m_pKeyFrame[ulKeyFrameIndex].nHeight;
	GCEffectBlendMask::m_lHeight = lHeight << GEFFECT_FIXED_POINT_SHIFT;
	GCEffectBlendMask::m_ucOutOfBoundsEffect = GCEffectBlendMask::m_pKeyFrame[ulKeyFrameIndex].ucOutOfBoundsEffect;

	// 前回値と現在位置を比較
	if( usOldMaskID != GCEffectBlendMask::m_usMaskID ){
		nRet = 1;
		nMask = 1;
	}
	if( lOldOffsetX != lOffsetX ){
		nRet = 1;
	}
	if( lOldOffsetY != lOffsetY ){
		nRet = 1;
	}
	if( lOldWidth != lWidth ){
		nRet = 1;
		nMask = 1;
	}
	if( lOldHeight != lHeight ){
		nRet = 1;
		nMask = 1;
	}
	if( ucOldOutOfBoundsEffect != GCEffectBlendMask::m_ucOutOfBoundsEffect ){
		nRet = 1;
	}

	/* マスクのストレッチが必要かつマスクパターンが保持されている場合は一旦破棄する */
	if(nMask && (GCEffectBlendMask::m_pcMaskPattern != NULL))
	{
		GMMemoryFree(GMEM_SPACE_USER, 0, GCEffectBlendMask::m_pcMaskPattern);
		GCEffectBlendMask::m_pcMaskPattern = NULL;
	}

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
short GCEffectBlendMask::UpdateInbetweenFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	short nRet = 0;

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
void GCEffectBlendMask::Delete()
{
	if(GCEffectBlendMask::m_pcMaskPattern != NULL)
	{
		GMMemoryFree( GMEM_SPACE_USER, 0, GCEffectBlendMask::m_pcMaskPattern );		
	}

	if( GCEffectBlendMask::m_pKeyFrame != NULL ){
		GMMemoryFree( GCEffectBlendMask::m_ucMemorySpaceType, GCEffectBlendMask::m_ucMemorySpacePlane, GCEffectBlendMask::m_pKeyFrame );		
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
short GCEffectBlendMask::AfterPaint( GCWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest )
{
	HGDRAW hDraw;
	GRect rRect;
	unsigned char	*pMaskPattern;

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
	pMaskPattern = GDEffectBlendMask( hDraw,
		&rRect,	GCEffectBlendMask::m_usMaskID,
		GCEffectBlendMask::m_pcMaskPattern,
		(short)(GCEffectBlendMask::m_lOffsetX >> GEFFECT_FIXED_POINT_SHIFT),
		(short)(GCEffectBlendMask::m_lOffsetY >> GEFFECT_FIXED_POINT_SHIFT),
		(short)(GCEffectBlendMask::m_lWidth >> GEFFECT_FIXED_POINT_SHIFT),
		(short)(GCEffectBlendMask::m_lHeight >> GEFFECT_FIXED_POINT_SHIFT),
		GCEffectBlendMask::m_ucOutOfBoundsEffect );

	/* マスクパターンが更新(NULL以外)の場合はメンバ変数を更新する */
	if(pMaskPattern != NULL)
	{
		GCEffectBlendMask::m_pcMaskPattern = pMaskPattern;
	}

	return TRUE;
}


