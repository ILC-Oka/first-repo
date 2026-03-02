#include <stdlib.h>
#include <string.h>
#include <geffectstretch.h>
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
static const GEffectStretch_VMT vmt=
{
	GEffectStretch_MessageProcedure,
	GEffectStretch_CallBackMessageProcedure,

	GEffectStretch_ImportProperty,
	GEffectStretch_Create,
	GEffectStretch_Delete,
	GEffectStretch_SetMemorySpace,
	GEffectStretch_GetMemorySpace,
	GEffectStretch_UpdateKeyFrame,
	GEffectStretch_UpdateInbetweenFrame,
	GEffectStretch_SetPrevEffect,
	GEffectStretch_GetPrevEffect,
	GEffectStretch_SetNextEffect,
	GEffectStretch_GetNextEffect,
	GEffectStretch_SetEffectBit,
	GEffectStretch_GetEffectBit,
	GEffectStretch_AccessObject,
	GEffectStretch_BeforePaint,
	GEffectStretch_AfterPaint,
};

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	GEffectStretch関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GEffectStretchオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GEffectStretch_VMT *GWGetGEffectStretchVMT( void )	/*  ILC 引数がない場合の宣言修正 */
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
 *	<description>	:	GEffectStretchオブジェクトのメモリを確保し、初期化を実施する。
 *
 *	<exception>		:	hDrawがNULLの場合:
 *						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
 *						戻り値:NULL
 */
GEffectStretch* GWNewGEffectStretch( void )
{
	unsigned char ucType,ucPlane;
	GEffectStretch *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GEffectStretch*)GMMemoryAlloc( ucType, ucPlane, sizeof(GEffectStretch));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GEffectStretch) );
	GWInitGEffectStretch( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GEffectStretch* pSelf;		:初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GEffectStretchオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	hDrawがNULLの場合:
 *						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
 *						戻り値:FALSE
 *						pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGEffectStretch( GEffectStretch* pSelf )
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
short GEffectStretch_ImportProperty( void *pSelf, const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame )
{
	GEffectStretchProperty *pEffectStretch;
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
	((GEffectStretch*)pSelf)->pKeyFrame = (GEffectStretchProperty*)GMMemoryAlloc( ((GEffect*)pSelf)->ucMemorySpaceType, ((GEffect*)pSelf)->ucMemorySpacePlane, sizeof(GEffectStretchProperty)*ulKeyFrameNum );
	if( ((GEffectStretch*)pSelf)->pKeyFrame == NULL ){
#ifdef CHECK_MEM
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
#endif
		return FALSE;
	}

	pEffectStretch = (GEffectStretchProperty*)pProperty->pvEffect;
	for( ulKeyFrameIndex = 0, ulEffectIndex = 0; ulKeyFrameIndex < ulKeyFrameNum; ulKeyFrameIndex++ ){
		if( pKeyFrame[ulKeyFrameIndex].ulExistenceEffect & ((GEffect*)pSelf)->ulEffectBit ){
			/*  エフェクト状態が存在する場合は、エフェクト状態をコピーする */
			memcpy( &((GEffectStretch*)pSelf)->pKeyFrame[ulKeyFrameIndex],&pEffectStretch[ulEffectIndex++], sizeof(GEffectStretchProperty) );
		}else{
			/*  エフェクト状態が存在しない場合は、直前のエフェクト状態をコピーする */
			memcpy( &((GEffectStretch*)pSelf)->pKeyFrame[ulKeyFrameIndex],&((GEffectStretch*)pSelf)->pKeyFrame[ulKeyFrameIndex-1], sizeof(GEffectStretchProperty) );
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
short GEffectStretch_UpdateKeyFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	long lWidth,lHeight;
	/*  2004.10.02 mod by ILC >> */
	long lOldWidth,lOldHeight;
	short nRet = 0;
	/*  2004.10.02 mod by ILC << */
#ifdef ENABLE_INTERPOLATION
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
	lOldWidth = ((GEffectStretch*)pSelf)->lWidth >> GEFFECT_FIXED_POINT_SHIFT;
	lOldHeight = ((GEffectStretch*)pSelf)->lHeight >> GEFFECT_FIXED_POINT_SHIFT;
	/*  2004.10.02 mod by ILC << */

	/*  現在位置を記憶する */
	lWidth = ((GEffectStretch*)pSelf)->pKeyFrame[ulKeyFrameIndex].nWidth;
	((GEffectStretch*)pSelf)->lWidth = lWidth << GEFFECT_FIXED_POINT_SHIFT;
	lHeight = ((GEffectStretch*)pSelf)->pKeyFrame[ulKeyFrameIndex].nHeight;
	((GEffectStretch*)pSelf)->lHeight = lHeight << GEFFECT_FIXED_POINT_SHIFT;

	/*  2004.10.02 mod by ILC >> */
	/*  前回値と現在位置を比較 */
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
			lNextWidth = ((GEffectStretch*)pSelf)->pKeyFrame[ulNextKeyFrameIndex].nWidth;
			lNextWidth <<= GEFFECT_FIXED_POINT_SHIFT;
			((GEffectStretch*)pSelf)->lDeltaWidth = (lNextWidth - ((GEffectStretch*)pSelf)->lWidth)/(long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo);
			lNextHeight = ((GEffectStretch*)pSelf)->pKeyFrame[ulNextKeyFrameIndex].nHeight;
			lNextHeight <<= GEFFECT_FIXED_POINT_SHIFT;
			((GEffectStretch*)pSelf)->lDeltaHeight = (lNextHeight - ((GEffectStretch*)pSelf)->lHeight)/(long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo);
		}else{
			/*  キーフレーム間が2フレーム以上ないため、補間用の値を0とする。 */
			((GEffectStretch*)pSelf)->lDeltaWidth = 0;
			((GEffectStretch*)pSelf)->lDeltaHeight = 0;
		}
	}
#endif

	/* 描画更新領域計算用パラメータ設定 */
	/* GDEffectParamSetStretch((short)(GWGetVmt( GBaseWindow_VMT, pBaseWindow )->GetXPosition( pBaseWindow ) + (short)((((GEffectStretch*)pSelf)->lWidth >> GEFFECT_FIXED_POINT_SHIFT) - 1)),   */
	/* 						(short)(GWGetVmt( GBaseWindow_VMT, pBaseWindow )->GetYPosition( pBaseWindow ) + (short)((((GEffectStretch*)pSelf)->lHeight >> GEFFECT_FIXED_POINT_SHIFT) - 1))); */
	GDEffectParamSetStretch((short)(((GEffectStretch*)pSelf)->lWidth >> GEFFECT_FIXED_POINT_SHIFT),  
							(short)(((GEffectStretch*)pSelf)->lHeight >> GEFFECT_FIXED_POINT_SHIFT));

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
short GEffectStretch_UpdateInbetweenFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	/*  2004.10.02 mod by ILC >> */
	long lOldWidth,lOldHeight;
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
	lOldWidth = ((GEffectStretch*)pSelf)->lWidth >> GEFFECT_FIXED_POINT_SHIFT;
	lOldHeight = ((GEffectStretch*)pSelf)->lHeight >> GEFFECT_FIXED_POINT_SHIFT;
	/*  2004.10.02 mod by ILC << */

	((GEffectStretch*)pSelf)->lWidth += ((GEffectStretch*)pSelf)->lDeltaWidth;
	((GEffectStretch*)pSelf)->lHeight += ((GEffectStretch*)pSelf)->lDeltaHeight;

	/*  2004.10.02 mod by ILC >> */
	/*  前回値と現在位置を比較 */
	if( lOldWidth != (((GEffectStretch*)pSelf)->lWidth >> GEFFECT_FIXED_POINT_SHIFT) ){
		nRet = 1;
	}
	if( lOldHeight != (((GEffectStretch*)pSelf)->lHeight >> GEFFECT_FIXED_POINT_SHIFT) ){
		nRet = 1;
	}
	/*  2004.10.02 mod by ILC << */

	/* 描画更新領域計算用パラメータ設定 */
	/* GDEffectParamSetStretch((short)(GWGetVmt( GBaseWindow_VMT, pBaseWindow )->GetXPosition( pBaseWindow ) + (short)((((GEffectStretch*)pSelf)->lWidth >> GEFFECT_FIXED_POINT_SHIFT) - 1)),   */
	/* 						(short)(GWGetVmt( GBaseWindow_VMT, pBaseWindow )->GetYPosition( pBaseWindow ) + (short)((((GEffectStretch*)pSelf)->lHeight >> GEFFECT_FIXED_POINT_SHIFT) - 1))); */
	GDEffectParamSetStretch((short)(((GEffectStretch*)pSelf)->lWidth >> GEFFECT_FIXED_POINT_SHIFT),  
							(short)(((GEffectStretch*)pSelf)->lHeight >> GEFFECT_FIXED_POINT_SHIFT));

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
void GEffectStretch_Delete( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( ((GEffectStretch*)pSelf)->pKeyFrame != NULL ){
		GMMemoryFree( ((GEffect*)pSelf)->ucMemorySpaceType, ((GEffect*)pSelf)->ucMemorySpacePlane, ((GEffectStretch*)pSelf)->pKeyFrame );		
	}
}

/*
 *	<histroy>		:  1.00    関数作成
 *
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
 */
short GEffectStretch_AfterPaint( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest )
{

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

	gbDest->nWidth = (short)(((GEffectStretch*)pSelf)->lWidth >> GEFFECT_FIXED_POINT_SHIFT);
	gbDest->nHeight = (short)(((GEffectStretch*)pSelf)->lHeight >> GEFFECT_FIXED_POINT_SHIFT);

	return TRUE;
}

