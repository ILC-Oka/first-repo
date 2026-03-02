#include <stdlib.h>
#include <string.h>
#include <geffectblendmask.h>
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
static const GEffectBlendMask_VMT vmt=
{
	GEffectBlendMask_MessageProcedure,
	GEffectBlendMask_CallBackMessageProcedure,

	GEffectBlendMask_ImportProperty,
	GEffectBlendMask_Create,
	GEffectBlendMask_Delete,
	GEffectBlendMask_SetMemorySpace,
	GEffectBlendMask_GetMemorySpace,
	GEffectBlendMask_UpdateKeyFrame,
	GEffectBlendMask_UpdateInbetweenFrame,
	GEffectBlendMask_SetPrevEffect,
	GEffectBlendMask_GetPrevEffect,
	GEffectBlendMask_SetNextEffect,
	GEffectBlendMask_GetNextEffect,
	GEffectBlendMask_SetEffectBit,
	GEffectBlendMask_GetEffectBit,
	GEffectBlendMask_AccessObject,
	GEffectBlendMask_BeforePaint,
	GEffectBlendMask_AfterPaint,
};

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	GEffectBlendMask関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GEffectBlendMaskオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GEffectBlendMask_VMT *GWGetGEffectBlendMaskVMT( void )	/*  ILC 引数がない場合の宣言修正 */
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
 *	<description>	:	GEffectBlendMaskオブジェクトのメモリを確保し、初期化を実施する。
 *
 *	<exception>		:	hDrawがNULLの場合:
 *						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
 *						戻り値:NULL
 */
GEffectBlendMask* GWNewGEffectBlendMask( void )
{
	unsigned char ucType,ucPlane;
	GEffectBlendMask *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GEffectBlendMask*)GMMemoryAlloc( ucType, ucPlane, sizeof(GEffectBlendMask));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GEffectBlendMask) );
	GWInitGEffectBlendMask( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GEffectBlendMask* pSelf;		:初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GEffectBlendMaskオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	hDrawがNULLの場合:
 *						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
 *						戻り値:FALSE
 *						pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGEffectBlendMask( GEffectBlendMask* pSelf )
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
short GEffectBlendMask_ImportProperty( void *pSelf, const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame )
{
	GEffectBlendMaskProperty *pEffectBlendMask;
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

	/*  エフェクト状態コピーようのメモリ領域確保 */
	((GEffectBlendMask*)pSelf)->pKeyFrame = (GEffectBlendMaskProperty*)GMMemoryAlloc( ((GEffect*)pSelf)->ucMemorySpaceType, ((GEffect*)pSelf)->ucMemorySpacePlane, sizeof(GEffectBlendMaskProperty)*ulKeyFrameNum );
	if( ((GEffectBlendMask*)pSelf)->pKeyFrame == NULL ){
#ifdef CHECK_MEM
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
#endif
		return FALSE;
	}

	pEffectBlendMask = (GEffectBlendMaskProperty*)pProperty->pvEffect;
	for( ulKeyFrameIndex = 0, ulEffectIndex = 0; ulKeyFrameIndex < ulKeyFrameNum; ulKeyFrameIndex++ ){
		if( pKeyFrame[ulKeyFrameIndex].ulExistenceEffect & ((GEffect*)pSelf)->ulEffectBit ){
			/*  エフェクト状態が存在する場合は、エフェクト状態をコピーする */
			memcpy( &((GEffectBlendMask*)pSelf)->pKeyFrame[ulKeyFrameIndex],&pEffectBlendMask[ulEffectIndex++], sizeof(GEffectBlendMaskProperty) );
		}else{
			/*  エフェクト状態が存在しない場合は、直前のエフェクト状態をコピーする */
			memcpy( &((GEffectBlendMask*)pSelf)->pKeyFrame[ulKeyFrameIndex],&((GEffectBlendMask*)pSelf)->pKeyFrame[ulKeyFrameIndex-1], sizeof(GEffectBlendMaskProperty) );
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
short GEffectBlendMask_UpdateKeyFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
#if 0	/*  補完しないためカット */
	long lOffsetX,lOffsetY,lNextOffsetX,lNextOffsetY;
	long lWidth,lHeight,lNextWidth,lNextHeight;
#else
	long lOffsetX,lOffsetY;
	long lWidth,lHeight;
#endif
	unsigned char usOldMaskID,ucOldOutOfBoundsEffect;
	/*  2004.10.02 mod by ILC >> */
	long lOldOffsetX,lOldOffsetY;
	long lOldWidth,lOldHeight;
	short nRet = 0;
	short nMask = 0;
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
	usOldMaskID = (unsigned char)((GEffectBlendMask*)pSelf)->usMaskID;
	lOldOffsetX = ((GEffectBlendMask*)pSelf)->lOffsetX >> GEFFECT_FIXED_POINT_SHIFT;
	lOldOffsetY = ((GEffectBlendMask*)pSelf)->lOffsetY >> GEFFECT_FIXED_POINT_SHIFT;
	lOldWidth = ((GEffectBlendMask*)pSelf)->lWidth >> GEFFECT_FIXED_POINT_SHIFT;
	lOldHeight = ((GEffectBlendMask*)pSelf)->lHeight >> GEFFECT_FIXED_POINT_SHIFT;
	ucOldOutOfBoundsEffect = ((GEffectBlendMask*)pSelf)->ucOutOfBoundsEffect;
	/*  2004.10.02 mod by ILC << */

	/*  現在設定を記憶する */
	((GEffectBlendMask*)pSelf)->usMaskID = ((GEffectBlendMask*)pSelf)->pKeyFrame[ulKeyFrameIndex].usMaskID;
	lOffsetX = ((GEffectBlendMask*)pSelf)->pKeyFrame[ulKeyFrameIndex].nOffsetX;
	((GEffectBlendMask*)pSelf)->lOffsetX = lOffsetX << GEFFECT_FIXED_POINT_SHIFT;
	lOffsetY = ((GEffectBlendMask*)pSelf)->pKeyFrame[ulKeyFrameIndex].nOffsetY;
	((GEffectBlendMask*)pSelf)->lOffsetY = lOffsetY << GEFFECT_FIXED_POINT_SHIFT;
	lWidth = ((GEffectBlendMask*)pSelf)->pKeyFrame[ulKeyFrameIndex].nWidth;
	((GEffectBlendMask*)pSelf)->lWidth = lWidth << GEFFECT_FIXED_POINT_SHIFT;
	lHeight = ((GEffectBlendMask*)pSelf)->pKeyFrame[ulKeyFrameIndex].nHeight;
	((GEffectBlendMask*)pSelf)->lHeight = lHeight << GEFFECT_FIXED_POINT_SHIFT;
	((GEffectBlendMask*)pSelf)->ucOutOfBoundsEffect = ((GEffectBlendMask*)pSelf)->pKeyFrame[ulKeyFrameIndex].ucOutOfBoundsEffect;

	/*  2004.10.02 mod by ILC >> */
	/*  前回値と現在位置を比較 */
	if( usOldMaskID != ((GEffectBlendMask*)pSelf)->usMaskID ){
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
	if( ucOldOutOfBoundsEffect != ((GEffectBlendMask*)pSelf)->ucOutOfBoundsEffect ){
		nRet = 1;
	}
	/*  2004.10.02 mod by ILC << */

	/* マスクのストレッチが必要かつマスクパターンが保持されている場合は一旦破棄する */
	if(nMask && (((GEffectBlendMask*)pSelf)->pcMaskPattern != NULL))
	{
		GMMemoryFree(GMEM_SPACE_USER, 0, ((GEffectBlendMask*)pSelf)->pcMaskPattern);
		((GEffectBlendMask*)pSelf)->pcMaskPattern = NULL;
	}

#if 0	/*  補完しないためカット */
	/*  補間処理 */
	if( nInterpolation == TRUE ){
		/*  補間処理あり */
		if( pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo > 1 ){
			/*  キーフレーム間が2フレーム以上ある場合、補間用の値を計算し保持する。 */
			lNextOffsetX = ((GEffectBlendMask*)pSelf)->pKeyFrame[ulNextKeyFrameIndex].nOffsetX;
			lNextOffsetX <<= GEFFECT_FIXED_POINT_SHIFT;
			((GEffectBlendMask*)pSelf)->lDeltaOffsetX = (lNextOffsetX - ((GEffectBlendMask*)pSelf)->lOffsetX)/(long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo-1);
			lNextOffsetY = ((GEffectBlendMask*)pSelf)->pKeyFrame[ulNextKeyFrameIndex].nOffsetY;
			lNextOffsetY <<= GEFFECT_FIXED_POINT_SHIFT;
			((GEffectBlendMask*)pSelf)->lDeltaOffsetY = (lNextOffsetY - ((GEffectBlendMask*)pSelf)->lOffsetY)/(long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo-1);

			lNextWidth = ((GEffectBlendMask*)pSelf)->pKeyFrame[ulNextKeyFrameIndex].nWidth;
			lNextWidth <<= GEFFECT_FIXED_POINT_SHIFT;
			((GEffectBlendMask*)pSelf)->lDeltaWidth = (lNextWidth - ((GEffectBlendMask*)pSelf)->lWidth)/(long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo-1);
			lNextHeight = ((GEffectBlendMask*)pSelf)->pKeyFrame[ulNextKeyFrameIndex].nHeight;
			lNextHeight <<= GEFFECT_FIXED_POINT_SHIFT;
			((GEffectBlendMask*)pSelf)->lDeltaHeight = (lNextHeight - ((GEffectBlendMask*)pSelf)->lHeight)/(long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo-1);

		}else{
			/*  キーフレーム間が2フレーム以上ないため、補間用の値を0とする。 */
			((GEffectBlendMask*)pSelf)->lDeltaOffsetX = 0;
			((GEffectBlendMask*)pSelf)->lDeltaOffsetY = 0;
			((GEffectBlendMask*)pSelf)->lDeltaWidth = 0;
			((GEffectBlendMask*)pSelf)->lDeltaHeight = 0;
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
short GEffectBlendMask_UpdateInbetweenFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	/*  2004.10.02 mod by ILC >> */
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
#if 0	/*  補完しないためカット */
	((GEffectBlendMask*)pSelf)->lOffsetX += ((GEffectBlendMask*)pSelf)->lDeltaOffsetX;
	((GEffectBlendMask*)pSelf)->lOffsetY += ((GEffectBlendMask*)pSelf)->lDeltaOffsetY;
	((GEffectBlendMask*)pSelf)->lWidth += ((GEffectBlendMask*)pSelf)->lDeltaWidth;
	((GEffectBlendMask*)pSelf)->lHeight += ((GEffectBlendMask*)pSelf)->lDeltaHeight;
#endif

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
void GEffectBlendMask_Delete( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if(((GEffectBlendMask*)pSelf)->pcMaskPattern != NULL)
	{
		GMMemoryFree(GMEM_SPACE_USER, 0, ((GEffectBlendMask*)pSelf)->pcMaskPattern);
		((GEffectBlendMask*)pSelf)->pcMaskPattern = NULL;
	}

	if( ((GEffectBlendMask*)pSelf)->pKeyFrame != NULL ){
		GMMemoryFree( ((GEffect*)pSelf)->ucMemorySpaceType, ((GEffect*)pSelf)->ucMemorySpacePlane, ((GEffectBlendMask*)pSelf)->pKeyFrame );		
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
 *						2005.03.09	K. Hara
 *						- 外周線の幅に対応
 *
 */
short GEffectBlendMask_AfterPaint( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest )
{
	HGDRAW hDraw;
	GRect rRect;
	unsigned char	*pMaskPattern;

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

	/* 描画ハンドル取得 */
	hDraw = GWGetVmt( GWDC_VMT, pDC)->GetHGDRAW( pDC );

	rRect.nXmin = gbSrc->nX;
	rRect.nYmin = gbSrc->nY;
	rRect.nXmax = (short)(gbSrc->nX + gbSrc->nDrawWidth  - 1);
	rRect.nYmax = (short)(gbSrc->nY + gbSrc->nDrawHeight - 1);
	pMaskPattern = GDEffectBlendMask( hDraw,
		&rRect,	((GEffectBlendMask*)pSelf)->usMaskID,
		((GEffectBlendMask*)pSelf)->pcMaskPattern, 
		(short)(((GEffectBlendMask*)pSelf)->lOffsetX >> GEFFECT_FIXED_POINT_SHIFT),
		(short)(((GEffectBlendMask*)pSelf)->lOffsetY >> GEFFECT_FIXED_POINT_SHIFT),
		(short)(((GEffectBlendMask*)pSelf)->lWidth >> GEFFECT_FIXED_POINT_SHIFT),
		(short)(((GEffectBlendMask*)pSelf)->lHeight >> GEFFECT_FIXED_POINT_SHIFT),
		((GEffectBlendMask*)pSelf)->ucOutOfBoundsEffect );

	/* マスクパターンが更新(NULL以外)の場合はメンバ変数を更新する */
	if(pMaskPattern != NULL)
	{
		((GEffectBlendMask*)pSelf)->pcMaskPattern = pMaskPattern;
	}

	return TRUE;
}

