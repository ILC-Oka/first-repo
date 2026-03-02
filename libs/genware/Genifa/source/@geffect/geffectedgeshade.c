#include <stdlib.h>
#include <string.h>
#include <geffectedgeshade.h>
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
static const GEffectEdgeShade_VMT vmt=
{
	GEffectEdgeShade_MessageProcedure,
	GEffectEdgeShade_CallBackMessageProcedure,

	GEffectEdgeShade_ImportProperty,
	GEffectEdgeShade_Create,
	GEffectEdgeShade_Delete,
	GEffectEdgeShade_SetMemorySpace,
	GEffectEdgeShade_GetMemorySpace,
	GEffectEdgeShade_UpdateKeyFrame,
	GEffectEdgeShade_UpdateInbetweenFrame,
	GEffectEdgeShade_SetPrevEffect,
	GEffectEdgeShade_GetPrevEffect,
	GEffectEdgeShade_SetNextEffect,
	GEffectEdgeShade_GetNextEffect,
	GEffectEdgeShade_SetEffectBit,
	GEffectEdgeShade_GetEffectBit,
	GEffectEdgeShade_AccessObject,
	GEffectEdgeShade_BeforePaint,
	GEffectEdgeShade_AfterPaint,
};

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	GEffectEdgeShade関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GEffectEdgeShadeオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GEffectEdgeShade_VMT *GWGetGEffectEdgeShadeVMT( void )	/*  ILC 引数がない場合の宣言修正 */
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
 *	<description>	:	GEffectEdgeShadeオブジェクトのメモリを確保し、初期化を実施する。
 *
 *	<exception>		:	hDrawがNULLの場合:
 *						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
 *						戻り値:NULL
 */
GEffectEdgeShade* GWNewGEffectEdgeShade( void )
{
	unsigned char ucType,ucPlane;
	GEffectEdgeShade *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GEffectEdgeShade*)GMMemoryAlloc( ucType, ucPlane, sizeof(GEffectEdgeShade));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GEffectEdgeShade) );
	GWInitGEffectEdgeShade( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GEffectEdgeShade* pSelf;		:初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GEffectEdgeShadeオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	hDrawがNULLの場合:
 *						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
 *						戻り値:FALSE
 *						pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGEffectEdgeShade( GEffectEdgeShade* pSelf )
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
short GEffectEdgeShade_ImportProperty( void *pSelf, const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame )
{
	GEffectEdgeShadeProperty *pEffectEdgeShade;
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
	((GEffectEdgeShade*)pSelf)->pKeyFrame = (GEffectEdgeShadeProperty*)GMMemoryAlloc( ((GEffect*)pSelf)->ucMemorySpaceType, ((GEffect*)pSelf)->ucMemorySpacePlane, sizeof(GEffectEdgeShadeProperty)*ulKeyFrameNum );
	if( ((GEffectEdgeShade*)pSelf)->pKeyFrame == NULL ){
#ifdef CHECK_MEM
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
#endif
		return FALSE;
	}

	pEffectEdgeShade = (GEffectEdgeShadeProperty*)pProperty->pvEffect;
	for( ulKeyFrameIndex = 0, ulEffectIndex = 0; ulKeyFrameIndex < ulKeyFrameNum; ulKeyFrameIndex++ ){
		if( pKeyFrame[ulKeyFrameIndex].ulExistenceEffect & ((GEffect*)pSelf)->ulEffectBit ){
			/*  エフェクト状態が存在する場合は、エフェクト状態をコピーする */
			memcpy( &((GEffectEdgeShade*)pSelf)->pKeyFrame[ulKeyFrameIndex],&pEffectEdgeShade[ulEffectIndex++], sizeof(GEffectEdgeShadeProperty) );
		}else{
			/*  エフェクト状態が存在しない場合は、直前のエフェクト状態をコピーする */
			memcpy( &((GEffectEdgeShade*)pSelf)->pKeyFrame[ulKeyFrameIndex],&((GEffectEdgeShade*)pSelf)->pKeyFrame[ulKeyFrameIndex-1], sizeof(GEffectEdgeShadeProperty) );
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
short GEffectEdgeShade_UpdateKeyFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	long lWidth;
	/*  2004.10.02 mod by ILC >> */
	unsigned char ucOldDirection;
	long lOldWidth;
	short nRet = 0;
	/*  2004.10.02 mod by ILC << */

#ifdef ENABLE_INTERPOLATION
	long lNextWidth;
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
	lOldWidth = ((GEffectEdgeShade*)pSelf)->lWidth >> GEFFECT_FIXED_POINT_SHIFT;
	ucOldDirection = ((GEffectEdgeShade*)pSelf)->ucDirection;
	/*  2004.10.02 mod by ILC << */

	/*  現在位置を記憶する */
	lWidth = ((GEffectEdgeShade*)pSelf)->pKeyFrame[ulKeyFrameIndex].ucWidth;
	((GEffectEdgeShade*)pSelf)->lWidth = lWidth << GEFFECT_FIXED_POINT_SHIFT;
	((GEffectEdgeShade*)pSelf)->ucDirection = ((GEffectEdgeShade*)pSelf)->pKeyFrame[ulKeyFrameIndex].ucDirection;

	/*  2004.10.02 mod by ILC >> */
	/*  前回値と現在位置を比較 */
	if( lOldWidth != lWidth ){
		nRet = 1;
	}
	if( ucOldDirection != ((GEffectEdgeShade*)pSelf)->ucDirection ){
		nRet = 1;
	}
	/*  2004.10.02 mod by ILC << */

#ifdef ENABLE_INTERPOLATION
	/*  補間処理 */
	if( nInterpolation == TRUE ){
		/*  補間処理あり */
		if( pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo > 1 ){
			/*  キーフレーム間が2フレーム以上ある場合、補間用の値を計算し保持する。 */
			lNextWidth = ((GEffectEdgeShade*)pSelf)->pKeyFrame[ulNextKeyFrameIndex].ucWidth;
			lNextWidth <<= GEFFECT_FIXED_POINT_SHIFT;
			((GEffectEdgeShade*)pSelf)->lDeltaWidth = (lNextWidth - ((GEffectEdgeShade*)pSelf)->lWidth)/(long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo);
		}else{
			/*  キーフレーム間が2フレーム以上ないため、補間用の値を0とする。 */
			((GEffectEdgeShade*)pSelf)->lDeltaWidth = 0;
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
short GEffectEdgeShade_UpdateInbetweenFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	/*  2004.10.02 mod by ILC >> */
	long lOldWidth;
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
	lOldWidth = ((GEffectEdgeShade*)pSelf)->lWidth >> GEFFECT_FIXED_POINT_SHIFT;
	/*  2004.10.02 mod by ILC << */

	((GEffectEdgeShade*)pSelf)->lWidth += ((GEffectEdgeShade*)pSelf)->lDeltaWidth;

	/*  2004.10.02 mod by ILC >> */
	/*  前回値と現在位置を比較 */
	if( lOldWidth != ( ((GEffectEdgeShade*)pSelf)->lWidth >> GEFFECT_FIXED_POINT_SHIFT )){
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
void GEffectEdgeShade_Delete( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( ((GEffectEdgeShade*)pSelf)->pKeyFrame != NULL ){
		GMMemoryFree( ((GEffect*)pSelf)->ucMemorySpaceType, ((GEffect*)pSelf)->ucMemorySpacePlane, ((GEffectEdgeShade*)pSelf)->pKeyFrame );		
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
short GEffectEdgeShade_AfterPaint( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest )
{
	HGDRAW hDraw;
	GRect rRect;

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
	rRect.nXmax = gbSrc->nX + gbSrc->nDrawWidth  - 1;
	rRect.nYmax = gbSrc->nY + gbSrc->nDrawHeight - 1;
	GDEffectEdgeShade( hDraw, &rRect, (short)(((GEffectEdgeShade*)pSelf)->lWidth >> GEFFECT_FIXED_POINT_SHIFT), ((GEffectEdgeShade*)pSelf)->ucDirection );

	return TRUE;
}
