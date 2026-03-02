#include <stdlib.h>
#include <string.h>
#include <geffecttextshade.h>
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
static const GEffectTextShade_VMT vmt=
{
	GEffectTextShade_MessageProcedure,
	GEffectTextShade_CallBackMessageProcedure,

	GEffectTextShade_ImportProperty,
	GEffectTextShade_Create,
	GEffectTextShade_Delete,
	GEffectTextShade_SetMemorySpace,
	GEffectTextShade_GetMemorySpace,
	GEffectTextShade_UpdateKeyFrame,
	GEffectTextShade_UpdateInbetweenFrame,
	GEffectTextShade_SetPrevEffect,
	GEffectTextShade_GetPrevEffect,
	GEffectTextShade_SetNextEffect,
	GEffectTextShade_GetNextEffect,
	GEffectTextShade_SetEffectBit,
	GEffectTextShade_GetEffectBit,
	GEffectTextShade_AccessObject,
	GEffectTextShade_BeforePaint,
	GEffectTextShade_AfterPaint,
};

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	GEffectTextShade関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GEffectTextShadeオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GEffectTextShade_VMT *GWGetGEffectTextShadeVMT( void )	/*  ILC 引数がない場合の宣言修正 */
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
 *	<description>	:	GEffectTextShadeオブジェクトのメモリを確保し、初期化を実施する。
 *
 *	<exception>		:	hDrawがNULLの場合:
 *						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
 *						戻り値:NULL
 */
GEffectTextShade* GWNewGEffectTextShade( void )
{
	unsigned char ucType,ucPlane;
	GEffectTextShade *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GEffectTextShade*)GMMemoryAlloc( ucType, ucPlane, sizeof(GEffectTextShade));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GEffectTextShade) );
	GWInitGEffectTextShade( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GEffectTextShade* pSelf;		:初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GEffectTextShadeオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	hDrawがNULLの場合:
 *						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
 *						戻り値:FALSE
 *						pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGEffectTextShade( GEffectTextShade* pSelf )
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
short GEffectTextShade_ImportProperty( void *pSelf, const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame )
{
	GEffectTextShadeProperty *pEffectTextShade;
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
	((GEffectTextShade*)pSelf)->pKeyFrame = (GEffectTextShadeProperty*)GMMemoryAlloc( ((GEffect*)pSelf)->ucMemorySpaceType, ((GEffect*)pSelf)->ucMemorySpacePlane, sizeof(GEffectTextShadeProperty)*ulKeyFrameNum );
	if( ((GEffectTextShade*)pSelf)->pKeyFrame == NULL ){
#ifdef CHECK_MEM
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
#endif
		return FALSE;
	}

	pEffectTextShade = (GEffectTextShadeProperty*)pProperty->pvEffect;
	for( ulKeyFrameIndex = 0, ulEffectIndex = 0; ulKeyFrameIndex < ulKeyFrameNum; ulKeyFrameIndex++ ){
		if( pKeyFrame[ulKeyFrameIndex].ulExistenceEffect & ((GEffect*)pSelf)->ulEffectBit ){
			/*  エフェクト状態が存在する場合は、エフェクト状態をコピーする */
			memcpy( &((GEffectTextShade*)pSelf)->pKeyFrame[ulKeyFrameIndex],&pEffectTextShade[ulEffectIndex++], sizeof(GEffectTextShadeProperty) );
		}else{
			/*  エフェクト状態が存在しない場合は、直前のエフェクト状態をコピーする */
			memcpy( &((GEffectTextShade*)pSelf)->pKeyFrame[ulKeyFrameIndex],&((GEffectTextShade*)pSelf)->pKeyFrame[ulKeyFrameIndex-1], sizeof(GEffectTextShadeProperty) );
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
 *	<return>		:	0:	変化なし (or 処理失敗)
 *						1:	変化あり
 *						2:	変化あり＆キャッシュクリア要
 *
 *	<description>	:	ulKeyFrameIndexで指定されるキーフレームの状態に設定する。
 *
 */
short GEffectTextShade_UpdateKeyFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	long lWidth;
	long lOldWidth;
	GColor gcOldShadeColor;
	unsigned char ucDirection;
	short nRet = 0;

#ifdef ENABLE_INTERPOLATION
	long lNextWidth;
#endif /* ENABLE_INTERPOLATION */

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError( GERROR_BAD_PARAMETER );
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	
	/*  前回値を記録 */
	lOldWidth = ((GEffectTextShade*)pSelf)->lWidth >> GEFFECT_FIXED_POINT_SHIFT;
	gcOldShadeColor = ((GEffectTextShade*)pSelf)->gcShadeColor;
	ucDirection = ((GEffectTextShade*)pSelf)->ucDirection;

	/*  現在位置を記憶する */
	lWidth = ((GEffectTextShade*)pSelf)->pKeyFrame[ulKeyFrameIndex].ucWidth;
	((GEffectTextShade*)pSelf)->lWidth = lWidth << GEFFECT_FIXED_POINT_SHIFT;

	((GEffectTextShade*)pSelf)->gcShadeColor = ((GEffectTextShade*)pSelf)->pKeyFrame[ulKeyFrameIndex].gcShadeColor;
	((GEffectTextShade*)pSelf)->ucDirection = ((GEffectTextShade*)pSelf)->pKeyFrame[ulKeyFrameIndex].ucDirection;

	/*  前回値と現在位置を比較 */
	if( lOldWidth != lWidth ){
		if( (lOldWidth == 0 && lWidth != 0) ||
			(lOldWidth != 0 && lWidth == 0) ) {
			nRet = 2;
		}
		else {
			nRet = 1;
		}
	}
	if( gcOldShadeColor != ((GEffectTextShade*)pSelf)->gcShadeColor  ){
		nRet = 2;
	}
	if( ucDirection != ((GEffectTextShade*)pSelf)->ucDirection  ){
		nRet = 2;
	}

#ifdef ENABLE_INTERPOLATION
	/*  補間処理 */
	if( nInterpolation == TRUE ){
		/*  補間処理あり */
		if( pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo > 1 ){
			/*  キーフレーム間が2フレーム以上ある場合、補間用の値を計算し保持する。 */
			lNextWidth = ((GEffectTextShade*)pSelf)->pKeyFrame[ulNextKeyFrameIndex].ucWidth;
			lNextWidth <<= GEFFECT_FIXED_POINT_SHIFT;
			((GEffectTextShade*)pSelf)->lDeltaWidth = (lNextWidth - ((GEffectTextShade*)pSelf)->lWidth)/(long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo);
		}else{
			/*  キーフレーム間が2フレーム以上ないため、補間用の値を0とする。 */
			((GEffectTextShade*)pSelf)->lDeltaWidth = 0;
		}
	}
#endif

/* for Debug */
/* 	GWGetVmt( GBaseWindow_VMT, pBaseWindow )->GetBounds( pBaseWindow, &grBounds ); */
/* 	GWGetVmt( GBaseWindow_VMT, GWGetVmt( GBaseWindow_VMT, pBaseWindow )->GetParent( pBaseWindow ) )->AddRefreshRect( GWGetVmt( GBaseWindow_VMT, pBaseWindow )->GetParent( pBaseWindow ),  &grBounds, GW_REFRESH_BGERASE ); */
/* for Debug */

	return nRet;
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
 *	<return>		:	0:	変化なし (or 処理失敗)
 *						1:	変化あり
 *						2:	変化あり＆キャッシュクリア要
 *
 *	<description>	:	ulKeyFrameIndexで指定されるキーフレームの状態に設定する。
 *
 */
short GEffectTextShade_UpdateInbetweenFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	long lOldWidth;
	long lNewWidth;
	short nRet = 0;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError( GERROR_BAD_PARAMETER );
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/*  前回値を記録 */
	lOldWidth = ((GEffectTextShade*)pSelf)->lWidth >> GEFFECT_FIXED_POINT_SHIFT;

	((GEffectTextShade*)pSelf)->lWidth += ((GEffectTextShade*)pSelf)->lDeltaWidth;
	lNewWidth = ((GEffectTextShade*)pSelf)->lWidth >> GEFFECT_FIXED_POINT_SHIFT;

	/*  前回値と現在値を比較 */
	if( lOldWidth != lNewWidth ) {
		if( (lOldWidth == 0 && lNewWidth != 0) ||
			(lOldWidth != 0 && lNewWidth == 0) ) {
			nRet = 2;
		}
		else {
			nRet = 1;
		}
	}

/* for Debug */
/* 	GWGetVmt( GBaseWindow_VMT, pBaseWindow )->GetBounds( pBaseWindow, &grBounds ); */
/* 	GWGetVmt( GBaseWindow_VMT, GWGetVmt( GBaseWindow_VMT, pBaseWindow )->GetParent( pBaseWindow ) )->AddRefreshRect( GWGetVmt( GBaseWindow_VMT, pBaseWindow )->GetParent( pBaseWindow ),  &grBounds, GW_REFRESH_BGERASE ); */
/* 	GWGetVmt( GBaseWindow_VMT, GWGetVmt( GBaseWindow_VMT, pBaseWindow )->GetParent( pBaseWindow ) )->AddRefreshRect( GWGetVmt( GBaseWindow_VMT, pBaseWindow )->GetParent( pBaseWindow ),  NULL, GW_REFRESH_BGERASE ); */
/* for Debug */

	return nRet;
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
void GEffectTextShade_Delete( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( ((GEffectTextShade*)pSelf)->pKeyFrame != NULL ){
		GMMemoryFree( ((GEffect*)pSelf)->ucMemorySpaceType, ((GEffect*)pSelf)->ucMemorySpacePlane, ((GEffectTextShade*)pSelf)->pKeyFrame );		
	}
}

/*
 *	<summary>		:	描画前エフェクト処理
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
short GEffectTextShade_BeforePaint( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest )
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
	GDEffectTextShade( hDraw, &rRect, 0,
		(short)(((GEffectTextShade*)pSelf)->lWidth >> GEFFECT_FIXED_POINT_SHIFT),
		((GEffectTextShade*)pSelf)->ucDirection, ((GEffectTextShade*)pSelf)->gcShadeColor) ;

	return TRUE;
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
short GEffectTextShade_AfterPaint( void *pSelf, GWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest )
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
	GDEffectTextShade( hDraw, &rRect, 1,
		(short)(((GEffectTextShade*)pSelf)->lWidth >> GEFFECT_FIXED_POINT_SHIFT),
		((GEffectTextShade*)pSelf)->ucDirection, ((GEffectTextShade*)pSelf)->gcShadeColor) ;
	return TRUE;
}
