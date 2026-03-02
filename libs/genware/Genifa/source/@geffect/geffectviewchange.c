#include <stdlib.h>
#include <string.h>
#include <geffectviewchange.h>
#include <gscreen.h>
#include <gprivate.h>

/*
 *	<summary>		:	GEffect用関数テーブル
 *
 *	<description>	:	GEffectおよびその親クラスで定義している関数
 *						テーブル構造体である。GEffectおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GEffectViewChange_VMT vmt=
{
	GEffectViewChange_MessageProcedure,
	GEffectViewChange_CallBackMessageProcedure,

	GEffectViewChange_ImportProperty,
	GEffectViewChange_Create,
	GEffectViewChange_Delete,
	GEffectViewChange_SetMemorySpace,
	GEffectViewChange_GetMemorySpace,
	GEffectViewChange_UpdateKeyFrame,
	GEffectViewChange_UpdateInbetweenFrame,
	GEffectViewChange_SetPrevEffect,
	GEffectViewChange_GetPrevEffect,
	GEffectViewChange_SetNextEffect,
	GEffectViewChange_GetNextEffect,
	GEffectViewChange_SetEffectBit,
	GEffectViewChange_GetEffectBit,
	GEffectViewChange_AccessObject,
	GEffectViewChange_BeforePaint,
	GEffectViewChange_AfterPaint,
};

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	GEffectViewChange関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GEffectViewChangeオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GEffectViewChange_VMT *GWGetGEffectViewChangeVMT( void )	/*  ILC 引数がない場合の宣言修正 */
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
 *	<description>	:	GEffectViewChangeオブジェクトのメモリを確保し、初期化を実施する。
 *
 *	<exception>		:	hDrawがNULLの場合:
 *						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
 *						戻り値:NULL
 */
GEffectViewChange* GWNewGEffectViewChange( void )
{
	unsigned char ucType,ucPlane;
	GEffectViewChange *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GEffectViewChange*)GMMemoryAlloc( ucType, ucPlane, sizeof(GEffectViewChange));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GEffectViewChange) );
	GWInitGEffectViewChange( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GEffectViewChange* pSelf;		:初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GEffectViewChangeオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	hDrawがNULLの場合:
 *						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
 *						戻り値:FALSE
 *						pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGEffectViewChange( GEffectViewChange* pSelf )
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

	return TRUE;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	キーフレーム処理
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)unsigned long ulFrameNo;	フレーム番号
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
short GEffectViewChange_ImportProperty( void *pSelf, const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame )
{
	GEffectViewChangeProperty *pEffectViewChange;
	unsigned long ulKeyFrameIndex;
	unsigned long ulEffectIndex;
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

	/*  エフェクト状態コピー用のメモリ領域確保 */
	((GEffectViewChange*)pSelf)->pKeyFrame = (GEffectViewChangeProperty*)GMMemoryAlloc( ((GEffect*)pSelf)->ucMemorySpaceType, ((GEffect*)pSelf)->ucMemorySpacePlane, sizeof(GEffectViewChangeProperty)*ulKeyFrameNum );
	if( ((GEffectViewChange*)pSelf)->pKeyFrame == NULL ){
#ifdef CHECK_MEM
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
#endif
		return FALSE;
	}

	pEffectViewChange = (GEffectViewChangeProperty*)pProperty->pvEffect;
	for( ulKeyFrameIndex = 0, ulEffectIndex = 0; ulKeyFrameIndex < ulKeyFrameNum; ulKeyFrameIndex++ ){
		if( pKeyFrame[ulKeyFrameIndex].ulExistenceEffect & ((GEffect*)pSelf)->ulEffectBit ){
			/*  エフェクト状態が存在する場合は、エフェクト状態をコピーする */
			memcpy( &((GEffectViewChange*)pSelf)->pKeyFrame[ulKeyFrameIndex],&pEffectViewChange[ulEffectIndex++], sizeof(GEffectViewChangeProperty) );
		}else{
			/*  エフェクト状態が存在しない場合は、直前のエフェクト状態をコピーする */
			memcpy( &((GEffectViewChange*)pSelf)->pKeyFrame[ulKeyFrameIndex],&((GEffectViewChange*)pSelf)->pKeyFrame[ulKeyFrameIndex-1], sizeof(GEffectViewChangeProperty) );
		}
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	キーフレーム処理
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)unsigned long ulFrameNo;	フレーム番号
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
short GEffectViewChange_UpdateKeyFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	long lX,lY;
	long lWidth,lHeight;
	/*  2004.10.02 mod by ILC >> */
	long lOldX,lOldY,lOldWidth,lOldHeight;
	short nRet = 0;
	/*  2004.10.02 mod by ILC << */

#ifdef ENABLE_INTERPOLATION
	long lNextX;
	long lNextY;
	long lNextWidth;
	long lNextHeight;
#endif /* ENABLE_INTERPOLATION */


#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError( GERROR_BAD_PARAMETER );
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/*  2004.10.02 mod by ILC >> */
	/*  前回値を記録 */
	lOldX = ((GEffectViewChange*)pSelf)->lX >> GEFFECT_FIXED_POINT_SHIFT;
	lOldY = ((GEffectViewChange*)pSelf)->lY >> GEFFECT_FIXED_POINT_SHIFT;
	lOldWidth = ((GEffectViewChange*)pSelf)->lWidth >> GEFFECT_FIXED_POINT_SHIFT;
	lOldHeight = ((GEffectViewChange*)pSelf)->lHeight >> GEFFECT_FIXED_POINT_SHIFT;
	/*  2004.10.02 mod by ILC << */

	/*  現在位置を記憶する */
	lX = ((GEffectViewChange*)pSelf)->pKeyFrame[ulKeyFrameIndex].nX;
	((GEffectViewChange*)pSelf)->lX = lX << GEFFECT_FIXED_POINT_SHIFT;
	lY = ((GEffectViewChange*)pSelf)->pKeyFrame[ulKeyFrameIndex].nY;
	((GEffectViewChange*)pSelf)->lY = lY << GEFFECT_FIXED_POINT_SHIFT;
	lWidth = ((GEffectViewChange*)pSelf)->pKeyFrame[ulKeyFrameIndex].nWidth;
	((GEffectViewChange*)pSelf)->lWidth = lWidth << GEFFECT_FIXED_POINT_SHIFT;
	lHeight = ((GEffectViewChange*)pSelf)->pKeyFrame[ulKeyFrameIndex].nHeight;
	((GEffectViewChange*)pSelf)->lHeight = lHeight << GEFFECT_FIXED_POINT_SHIFT;

	/*  2004.10.02 mod by ILC >> */
	/*  前回値と現在位置を比較 */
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
	/*  2004.10.02 mod by ILC << */

#ifdef ENABLE_INTERPOLATION
	/*  補間処理 */
	if( nInterpolation == TRUE ){
		/*  補間処理あり */
		if( pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo > 1 ){
			/*  キーフレーム間が2フレーム以上ある場合、補間用の値を計算し保持する。 */
			lNextX = ((GEffectViewChange*)pSelf)->pKeyFrame[ulNextKeyFrameIndex].nX;
			lNextX <<= GEFFECT_FIXED_POINT_SHIFT;
			((GEffectViewChange*)pSelf)->lDeltaX = (lNextX - ((GEffectViewChange*)pSelf)->lX)/(long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo);
			lNextY = ((GEffectViewChange*)pSelf)->pKeyFrame[ulNextKeyFrameIndex].nY;
			lNextY <<= GEFFECT_FIXED_POINT_SHIFT;
			((GEffectViewChange*)pSelf)->lDeltaY = (lNextY - ((GEffectViewChange*)pSelf)->lY)/(long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo);
			lNextWidth = ((GEffectViewChange*)pSelf)->pKeyFrame[ulNextKeyFrameIndex].nWidth;
			lNextWidth <<= GEFFECT_FIXED_POINT_SHIFT;
			((GEffectViewChange*)pSelf)->lDeltaWidth = (lNextWidth - ((GEffectViewChange*)pSelf)->lWidth)/(long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo);
			lNextHeight = ((GEffectViewChange*)pSelf)->pKeyFrame[ulNextKeyFrameIndex].nHeight;
			lNextHeight <<= GEFFECT_FIXED_POINT_SHIFT;
			((GEffectViewChange*)pSelf)->lDeltaHeight = (lNextHeight - ((GEffectViewChange*)pSelf)->lHeight)/(long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo);
		}else{
			/*  キーフレーム間が2フレーム以上ないため、補間用の値を0とする。 */
			((GEffectViewChange*)pSelf)->lDeltaX = 0;
			((GEffectViewChange*)pSelf)->lDeltaY = 0;
			((GEffectViewChange*)pSelf)->lDeltaWidth = 0;
			((GEffectViewChange*)pSelf)->lDeltaHeight = 0;
		}
	}
#endif

	/*  2004.10.02 mod by ILC >> */
	/* return TRUE; */
	return nRet;
	/*  2004.10.02 mod by ILC << */
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	中間フレーム処理
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)unsigned long ulFrameNo;	フレーム番号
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
short GEffectViewChange_UpdateInbetweenFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	/*  2004.10.02 mod by ILC >> */
	long lOldX,lOldY,lOldWidth,lOldHeight;
	short nRet = 0;
	/*  2004.10.02 mod by ILC << */
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError( GERROR_BAD_PARAMETER );
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	/*  2004.10.02 mod by ILC >> */
	/*  前回値を記録 */
	lOldX = ((GEffectViewChange*)pSelf)->lX >> GEFFECT_FIXED_POINT_SHIFT;
	lOldY = ((GEffectViewChange*)pSelf)->lY >> GEFFECT_FIXED_POINT_SHIFT;
	lOldWidth = ((GEffectViewChange*)pSelf)->lWidth >> GEFFECT_FIXED_POINT_SHIFT;
	lOldHeight = ((GEffectViewChange*)pSelf)->lHeight >> GEFFECT_FIXED_POINT_SHIFT;
	/*  2004.10.02 mod by ILC << */

/* GENIFA-15 2004/6/23　T.Kimura >> */
/* 	((GEffectViewChange*)pSelf)->lWidth += ((GEffectViewChange*)pSelf)->lDeltaX; */
/* 	((GEffectViewChange*)pSelf)->lHeight += ((GEffectViewChange*)pSelf)->lDeltaY; */
	((GEffectViewChange*)pSelf)->lX += ((GEffectViewChange*)pSelf)->lDeltaX;
	((GEffectViewChange*)pSelf)->lY += ((GEffectViewChange*)pSelf)->lDeltaY;
/* GENIFA-15 2004/6/23　T.Kimura << */
	((GEffectViewChange*)pSelf)->lWidth += ((GEffectViewChange*)pSelf)->lDeltaWidth;
	((GEffectViewChange*)pSelf)->lHeight += ((GEffectViewChange*)pSelf)->lDeltaHeight;

	/*  2004.10.02 mod by ILC >> */
	/*  前回値と現在位置を比較 */
	if( lOldX != (((GEffectViewChange*)pSelf)->lX >> GEFFECT_FIXED_POINT_SHIFT )){
		nRet = 1;
	}
	if( lOldY != (((GEffectViewChange*)pSelf)->lY >> GEFFECT_FIXED_POINT_SHIFT )){
		nRet = 1;
	}
	if( lOldWidth != (((GEffectViewChange*)pSelf)->lWidth >> GEFFECT_FIXED_POINT_SHIFT )){
		nRet = 1;
	}
	if( lOldHeight != (((GEffectViewChange*)pSelf)->lHeight >> GEFFECT_FIXED_POINT_SHIFT )){
		nRet = 1;
	}
	/*  2004.10.02 mod by ILC << */

	/*  2004.10.02 mod by ILC >> */
	/* return TRUE; */
	return nRet;
	/*  2004.10.02 mod by ILC << */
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
void GEffectViewChange_Delete( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( ((GEffectViewChange*)pSelf)->pKeyFrame != NULL ){
		GMMemoryFree( ((GEffect*)pSelf)->ucMemorySpaceType, ((GEffect*)pSelf)->ucMemorySpacePlane, ((GEffectViewChange*)pSelf)->pKeyFrame );		
	}
}

/*
 *	<summary>		:	描画後エフェクト処理
 *
 *	<parameter>		:	(i)void *pSelf;			:オブジェクト
 *					:	(i)GWDC *pDC;			:デバイスコンテキスト
 *					:	(i)GBitBltSrc *gbSrc;	:BitBlt元パラメータ
 *					:	(i)GBitBltDest *gbSrc;	:BitBlt先パラメータ
 *
 *	<return>		:	FALSE:	処理失敗
 *						TRUE:	処理成功
 *
 *	<description>	:	ulKeyFrameIndexで指定されるキーフレームの状態に設定する。
 *
 *	<histroy>		:	1.00    関数作成
 *
 *						2005.03.10	K. Hara
 *						- 外周線の幅に対応
 *
 */
short GEffectViewChange_AfterPaint( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest )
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

	/* 外周線の幅分のオフセット値を一旦保持	*/
	nLeft   = (short)(gbSrc->nOriginX-gbSrc->nX);
	nRight  = (short)((gbSrc->nX+gbSrc->nDrawWidth -1)-(gbSrc->nOriginX+gbSrc->nWidth -1));
	nTop    = (short)(gbSrc->nOriginY-gbSrc->nY);
	nBottom = (short)((gbSrc->nY+gbSrc->nDrawHeight-1)-(gbSrc->nOriginY+gbSrc->nHeight-1));

	nWidth  = gbSrc->nWidth;
	nHeight = gbSrc->nHeight;

	nVXmin = (short)(((GEffectViewChange*)pSelf)->lX >> GEFFECT_FIXED_POINT_SHIFT);
	nVYmin = (short)(((GEffectViewChange*)pSelf)->lY >> GEFFECT_FIXED_POINT_SHIFT);
	nVWidth = (short)(((GEffectViewChange*)pSelf)->lWidth >> GEFFECT_FIXED_POINT_SHIFT);
	nVHeight = (short)(((GEffectViewChange*)pSelf)->lHeight >> GEFFECT_FIXED_POINT_SHIFT);

	if(nVXmin > nWidth) {
		return FALSE;
	} else if((nVXmin + nVWidth) > nWidth) {
		nXOver = (nVXmin + nVWidth) - nWidth;
		nW = gbDest->nWidth * (nVWidth - nXOver) / nVWidth;
		if(nW == 0) {
			return FALSE;
		}
		gbDest->nWidth = nW;
		nVWidth = nVWidth - nXOver;
		if(nVWidth <= 0) {
			return FALSE;
		}
	}

	if(nVYmin > nHeight) {
		return FALSE;
	} else if((nVYmin + nVHeight) > nHeight) {
		nYOver = (nVYmin + nVHeight) - nHeight;
		nH = gbDest->nHeight * (nVHeight - nYOver) / nVHeight;
		if(nH == 0) {
			return FALSE;
		}
		gbDest->nHeight = nH;
		nVHeight = nVHeight - nYOver;
		if(nVHeight <= 0) {
			return FALSE;
		}
	}

	gbSrc->nX = (short)(((GEffectViewChange*)pSelf)->lX >> GEFFECT_FIXED_POINT_SHIFT);
	gbSrc->nY = (short)(((GEffectViewChange*)pSelf)->lY >> GEFFECT_FIXED_POINT_SHIFT);
	gbSrc->nWidth  = nVWidth;
	gbSrc->nHeight = nVHeight;
	/* 外周線の幅分のオフセット値を反映	*/
	gbSrc->nOriginX = (short)(gbSrc->nX+nLeft);
	gbSrc->nOriginY = (short)(gbSrc->nY+nTop );
	gbSrc->nDrawWidth  = (short)(gbSrc->nWidth +nLeft+nRight);
	gbSrc->nDrawHeight = (short)(gbSrc->nHeight+nTop+nBottom);

	return TRUE;
}

