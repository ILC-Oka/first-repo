#include <stdlib.h>
#include <string.h>
#include <geffectresize.h>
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
static const GEffectResize_VMT vmt=
{
	GEffectResize_MessageProcedure,
	GEffectResize_CallBackMessageProcedure,

	GEffectResize_ImportProperty,
	GEffectResize_Create,
	GEffectResize_Delete,
	GEffectResize_SetMemorySpace,
	GEffectResize_GetMemorySpace,
	GEffectResize_UpdateKeyFrame,
	GEffectResize_UpdateInbetweenFrame,
	GEffectResize_SetPrevEffect,
	GEffectResize_GetPrevEffect,
	GEffectResize_SetNextEffect,
	GEffectResize_GetNextEffect,
	GEffectResize_SetEffectBit,
	GEffectResize_GetEffectBit,
	GEffectResize_AccessObject,
	GEffectResize_BeforePaint,
	GEffectResize_AfterPaint,
};

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	GEffectResize関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GEffectResizeオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GEffectResize_VMT *GWGetGEffectResizeVMT( void )	/*  ILC 引数がない場合の宣言修正 */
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
 *	<description>	:	GEffectResizeオブジェクトのメモリを確保し、初期化を実施する。
 *
 *	<exception>		:	hDrawがNULLの場合:
 *						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
 *						戻り値:NULL
 */
GEffectResize* GWNewGEffectResize( void )
{
	unsigned char ucType,ucPlane;
	GEffectResize *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GEffectResize*)GMMemoryAlloc( ucType, ucPlane, sizeof(GEffectResize));
	if( pNewObject == NULL )
		return NULL;

	memset( pNewObject, 0, sizeof(GEffectResize) );
	GWInitGEffectResize( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GEffectResize* pSelf;		:初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GEffectResizeオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	hDrawがNULLの場合:
 *						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
 *						戻り値:FALSE
 *						pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGEffectResize( GEffectResize* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError( GERROR_BAD_PARAMETER );
		return FALSE;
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
short GEffectResize_ImportProperty( void *pSelf, const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame )
{
	GEffectResizeProperty *pEffectMove;
	unsigned long ulKeyFrameIndex;
	unsigned long ulEffectIndex;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError( GERROR_BAD_PARAMETER );
		return FALSE;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pProperty == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError( GERROR_BAD_PARAMETER );
		return FALSE;
	}
#endif

	/*  エフェクト状態コピー用のメモリ領域確保 */
	((GEffectResize*)pSelf)->pKeyFrame = (GEffectResizeProperty*)GMMemoryAlloc( ((GEffect*)pSelf)->ucMemorySpaceType, ((GEffect*)pSelf)->ucMemorySpacePlane, sizeof(GEffectResizeProperty)*ulKeyFrameNum );
	if( ((GEffectResize*)pSelf)->pKeyFrame == NULL ){
#ifdef CHECK_MEM
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
#endif
		return FALSE;
	}

	pEffectMove = (GEffectResizeProperty*)pProperty->pvEffect;
	for( ulKeyFrameIndex = 0, ulEffectIndex = 0; ulKeyFrameIndex < ulKeyFrameNum; ulKeyFrameIndex++ ){
		if( pKeyFrame[ulKeyFrameIndex].ulExistenceEffect & ((GEffect*)pSelf)->ulEffectBit ){
			/*  エフェクト状態が存在する場合は、エフェクト状態をコピーする */
			memcpy( &((GEffectResize*)pSelf)->pKeyFrame[ulKeyFrameIndex],&pEffectMove[ulEffectIndex++], sizeof(GEffectResizeProperty) );
		}else{
			/*  エフェクト状態が存在しない場合は、直前のエフェクト状態をコピーする */
			memcpy( &((GEffectResize*)pSelf)->pKeyFrame[ulKeyFrameIndex],&((GEffectResize*)pSelf)->pKeyFrame[ulKeyFrameIndex-1], sizeof(GEffectResizeProperty) );
		}
	}

	return TRUE;
}

/*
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
 *	<histroy>		:  1.00    関数作成
 *
 *						2005.03.08	K. Hara
 *						- m_lDeltaX,m_lDeltaYの演算中に符号がなくなってしまう
 *						  (unsigned longで演算が行われてしまう)不具合を対策
 *
 */
short GEffectResize_UpdateKeyFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	GRect grBounds;
	GRect grOldBounds;
	long lW, lH;
	short nRet = 0;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError( GERROR_BAD_PARAMETER );
		return FALSE;
	}
#endif
	
	/*  現在サイズを記憶する */
	lW = ((GEffectResize*)pSelf)->pKeyFrame[ulKeyFrameIndex].nW;
	((GEffectResize*)pSelf)->lW = lW << GEFFECT_FIXED_POINT_SHIFT;
	lH = ((GEffectResize*)pSelf)->pKeyFrame[ulKeyFrameIndex].nH;
	((GEffectResize*)pSelf)->lH = lH << GEFFECT_FIXED_POINT_SHIFT;

	GWGetVmt( GBaseWindow_VMT, pBaseWindow )->GetBounds( pBaseWindow, &grOldBounds );
	grBounds.nXmin = grOldBounds.nXmin;
	grBounds.nYmin = grOldBounds.nYmin;
	grBounds.nXmax = (short)(grOldBounds.nXmin + (short)lW - 1);
	grBounds.nYmax = (short)(grOldBounds.nYmin + (short)lH - 1);
	GWGetVmt( GBaseWindow_VMT, pBaseWindow )->SetBounds( pBaseWindow, &grBounds );
	
	GDEffectParamSetResize((short)(((GEffectResize*)pSelf)->lW >> GEFFECT_FIXED_POINT_SHIFT),  
							(short)(((GEffectResize*)pSelf)->lH >> GEFFECT_FIXED_POINT_SHIFT));

	if( GREqualRect( &grOldBounds, &grBounds ) == FALSE ){
		nRet = 1;
	}
	if( ((grOldBounds.nXmax - grOldBounds.nXmin) 
			!= (grBounds.nXmax - grBounds.nXmin))
		|| ((grOldBounds.nYmax - grOldBounds.nYmin) 
			!= (grBounds.nYmax - grBounds.nYmin))){
		nRet = 2;
	}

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
void GEffectResize_Delete( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	if( ((GEffectResize*)pSelf)->pKeyFrame != NULL ){
		GMMemoryFree( ((GEffect*)pSelf)->ucMemorySpaceType, ((GEffect*)pSelf)->ucMemorySpacePlane, ((GEffectResize*)pSelf)->pKeyFrame );		
	}
}

