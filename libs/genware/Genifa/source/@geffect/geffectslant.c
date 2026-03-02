#include <stdlib.h>
#include <string.h>
#include <geffectslant.h>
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
static const GEffectSlant_VMT vmt=
{
	GEffectSlant_MessageProcedure,
	GEffectSlant_CallBackMessageProcedure,

	GEffectSlant_ImportProperty,
	GEffectSlant_Create,
	GEffectSlant_Delete,
	GEffectSlant_SetMemorySpace,
	GEffectSlant_GetMemorySpace,
	GEffectSlant_UpdateKeyFrame,
	GEffectSlant_UpdateInbetweenFrame,
	GEffectSlant_SetPrevEffect,
	GEffectSlant_GetPrevEffect,
	GEffectSlant_SetNextEffect,
	GEffectSlant_GetNextEffect,
	GEffectSlant_SetEffectBit,
	GEffectSlant_GetEffectBit,
	GEffectSlant_AccessObject,
	GEffectSlant_BeforePaint,
	GEffectSlant_AfterPaint,
};

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	GEffectSlant関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GEffectSlantオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GEffectSlant_VMT *GWGetGEffectSlantVMT( void )	/*  ILC 引数がない場合の宣言修正 */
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
 *	<description>	:	GEffectSlantオブジェクトのメモリを確保し、初期化を実施する。
 *
 *	<exception>		:	hDrawがNULLの場合:
 *						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
 *						戻り値:NULL
 */
GEffectSlant* GWNewGEffectSlant( void )
{
	unsigned char ucType,ucPlane;
	GEffectSlant *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GEffectSlant*)GMMemoryAlloc( ucType, ucPlane, sizeof(GEffectSlant));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GEffectSlant) );
	GWInitGEffectSlant( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GEffectSlant* pSelf;		:初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GEffectSlantオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	hDrawがNULLの場合:
 *						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
 *						戻り値:FALSE
 *						pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGEffectSlant( GEffectSlant* pSelf )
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
short GEffectSlant_ImportProperty( void *pSelf, const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame )
{
	GEffectSlantProperty *pEffectSlant;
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
	((GEffectSlant*)pSelf)->pKeyFrame = (GEffectSlantProperty*)GMMemoryAlloc( ((GEffect*)pSelf)->ucMemorySpaceType, ((GEffect*)pSelf)->ucMemorySpacePlane, sizeof(GEffectSlantProperty)*ulKeyFrameNum );
	if( ((GEffectSlant*)pSelf)->pKeyFrame == NULL ){
#ifdef CHECK_MEM
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
#endif
		return FALSE;
	}

	pEffectSlant = (GEffectSlantProperty*)pProperty->pvEffect;
	for( ulKeyFrameIndex = 0, ulEffectIndex = 0; ulKeyFrameIndex < ulKeyFrameNum; ulKeyFrameIndex++ ){
		if( pKeyFrame[ulKeyFrameIndex].ulExistenceEffect & ((GEffect*)pSelf)->ulEffectBit ){
			/*  エフェクト状態が存在する場合は、エフェクト状態をコピーする */
			memcpy( &((GEffectSlant*)pSelf)->pKeyFrame[ulKeyFrameIndex],&pEffectSlant[ulEffectIndex++], sizeof(GEffectSlantProperty) );
		}else{
			/*  エフェクト状態が存在しない場合は、直前のエフェクト状態をコピーする */
			memcpy( &((GEffectSlant*)pSelf)->pKeyFrame[ulKeyFrameIndex],&((GEffectSlant*)pSelf)->pKeyFrame[ulKeyFrameIndex-1], sizeof(GEffectSlantProperty) );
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
short GEffectSlant_UpdateKeyFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	long lHorizontalAngle;
	long lVerticalAngle;
	/*  2004.10.02 mod by ILC >> */
	long lOldHorizontalAngle,lOldVerticalAngle;
	short nRet = 0;
	/*  2004.10.02 mod by ILC << */
#ifdef ENABLE_INTERPOLATION
	long lNextVerticalAngle;
	long lNextHorizontalAngle;
#endif /* ENABLE_INTERPOLATION */


#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError( GERROR_BAD_PARAMETER );
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	/*  前回値を記録 */
	lOldHorizontalAngle = ((GEffectSlant*)pSelf)->lHorizontalAngle >> GEFFECT_FIXED_POINT_SHIFT;
	lOldVerticalAngle = ((GEffectSlant*)pSelf)->lVerticalAngle >> GEFFECT_FIXED_POINT_SHIFT;

	/*  現在位置を記憶する */
	lHorizontalAngle = ((GEffectSlant*)pSelf)->pKeyFrame[ulKeyFrameIndex].nHorizontalAngle;
	((GEffectSlant*)pSelf)->lHorizontalAngle = lHorizontalAngle << GEFFECT_FIXED_POINT_SHIFT;
	lVerticalAngle = ((GEffectSlant*)pSelf)->pKeyFrame[ulKeyFrameIndex].nVerticalAngle;
	((GEffectSlant*)pSelf)->lVerticalAngle = lVerticalAngle << GEFFECT_FIXED_POINT_SHIFT;

	/*  前回値と現在位置を比較 */
	if( lOldHorizontalAngle != lHorizontalAngle ){
		nRet = 1;
	}
	if( lOldVerticalAngle != lVerticalAngle ){
		nRet = 1;
	}

#ifdef ENABLE_INTERPOLATION
	/*  補間処理 */
	if( nInterpolation == TRUE ){
		/*  補間処理あり */
		if( pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo > 1 ){
			/*  キーフレーム間が2フレーム以上ある場合、補間用の値を計算し保持する。 */
			lNextHorizontalAngle = ((GEffectSlant*)pSelf)->pKeyFrame[ulNextKeyFrameIndex].nHorizontalAngle;
			lNextHorizontalAngle <<= GEFFECT_FIXED_POINT_SHIFT;
			((GEffectSlant*)pSelf)->lDeltaHorizontalAngle = (lNextHorizontalAngle - ((GEffectSlant*)pSelf)->lHorizontalAngle)/(long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo);
			lNextVerticalAngle = ((GEffectSlant*)pSelf)->pKeyFrame[ulNextKeyFrameIndex].nVerticalAngle;
			lNextVerticalAngle <<= GEFFECT_FIXED_POINT_SHIFT;
			((GEffectSlant*)pSelf)->lDeltaVerticalAngle = (lNextVerticalAngle - ((GEffectSlant*)pSelf)->lVerticalAngle)/(long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo);
		}else{
			/*  キーフレーム間が2フレーム以上ないため、補間用の値を0とする。 */
			((GEffectSlant*)pSelf)->lDeltaHorizontalAngle = 0;
			((GEffectSlant*)pSelf)->lDeltaVerticalAngle = 0;
		}
	}
#endif

	/* 描画更新領域計算用パラメータ設定 */
	GDEffectParamSetSlant((short)(((GEffectSlant*)pSelf)->lHorizontalAngle >> GEFFECT_FIXED_POINT_SHIFT), 
						  (short)(((GEffectSlant*)pSelf)->lVerticalAngle >> GEFFECT_FIXED_POINT_SHIFT));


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
short GEffectSlant_UpdateInbetweenFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	/*  2004.10.02 mod by ILC >> */
	long lOldHorizontalAngle,lOldVerticalAngle;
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
	lOldHorizontalAngle = ((GEffectSlant*)pSelf)->lHorizontalAngle >> GEFFECT_FIXED_POINT_SHIFT;
	lOldVerticalAngle = ((GEffectSlant*)pSelf)->lVerticalAngle >> GEFFECT_FIXED_POINT_SHIFT;
	/*  2004.10.02 mod by ILC << */

	((GEffectSlant*)pSelf)->lHorizontalAngle += ((GEffectSlant*)pSelf)->lDeltaHorizontalAngle;
	((GEffectSlant*)pSelf)->lVerticalAngle += ((GEffectSlant*)pSelf)->lDeltaVerticalAngle;

	/*  2004.10.02 mod by ILC >> */
	/*  前回値と現在位置を比較 */
	if( lOldHorizontalAngle != ( ((GEffectSlant*)pSelf)->lHorizontalAngle >> GEFFECT_FIXED_POINT_SHIFT ) ){
		nRet = 1;
	}
	if( lOldVerticalAngle != ( ((GEffectSlant*)pSelf)->lVerticalAngle >> GEFFECT_FIXED_POINT_SHIFT ) ){
		nRet = 1;
	}
	/*  2004.10.02 mod by ILC << */

	/* 描画更新領域計算用パラメータ設定 */
	GDEffectParamSetSlant((short)(((GEffectSlant*)pSelf)->lHorizontalAngle >> GEFFECT_FIXED_POINT_SHIFT), 
						  (short)(((GEffectSlant*)pSelf)->lVerticalAngle >> GEFFECT_FIXED_POINT_SHIFT));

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
void GEffectSlant_Delete( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( ((GEffectSlant*)pSelf)->pKeyFrame != NULL ){
		GMMemoryFree( ((GEffect*)pSelf)->ucMemorySpaceType, ((GEffect*)pSelf)->ucMemorySpacePlane, ((GEffectSlant*)pSelf)->pKeyFrame );		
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
short GEffectSlant_AfterPaint( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest )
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

	gbDest->geSlant.nHorizontalAngle = (short)(((GEffectSlant*)pSelf)->lHorizontalAngle >> GEFFECT_FIXED_POINT_SHIFT);
	gbDest->geSlant.nVerticalAngle = (short)(((GEffectSlant*)pSelf)->lVerticalAngle >> GEFFECT_FIXED_POINT_SHIFT);
	if((gbDest->geSlant.nHorizontalAngle != 0) ||
	   (gbDest->geSlant.nVerticalAngle != 0)) {
		gbDest->ucIsSlant = 1;
	}

	return TRUE;
}
