#include <stdlib.h>
#include <string.h>
#include <geffectmove.h>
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
static const GEffectMove_VMT vmt=
{
	GEffectMove_MessageProcedure,
	GEffectMove_CallBackMessageProcedure,

	GEffectMove_ImportProperty,
	GEffectMove_Create,
	GEffectMove_Delete,
	GEffectMove_SetMemorySpace,
	GEffectMove_GetMemorySpace,
	GEffectMove_UpdateKeyFrame,
	GEffectMove_UpdateInbetweenFrame,
	GEffectMove_SetPrevEffect,
	GEffectMove_GetPrevEffect,
	GEffectMove_SetNextEffect,
	GEffectMove_GetNextEffect,
	GEffectMove_SetEffectBit,
	GEffectMove_GetEffectBit,
	GEffectMove_AccessObject,
	GEffectMove_BeforePaint,
	GEffectMove_AfterPaint,
};

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	GEffectMove関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GEffectMoveオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GEffectMove_VMT *GWGetGEffectMoveVMT( void )	/*  ILC 引数がない場合の宣言修正 */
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
 *	<description>	:	GEffectMoveオブジェクトのメモリを確保し、初期化を実施する。
 *
 *	<exception>		:	hDrawがNULLの場合:
 *						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
 *						戻り値:NULL
 */
GEffectMove* GWNewGEffectMove( void )
{
	unsigned char ucType,ucPlane;
	GEffectMove *pNewObject;

	GWGetVmt( GScreen_VMT, GWGetScreen() )->GetMemorySpace( GWGetScreen(), &ucType, &ucPlane );
	pNewObject = (GEffectMove*)GMMemoryAlloc( ucType, ucPlane, sizeof(GEffectMove));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GEffectMove) );
	GWInitGEffectMove( pNewObject );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    関数作成
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GEffectMove* pSelf;		:初期化を行うオブジェクト
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GEffectMoveオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	hDrawがNULLの場合:
 *						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
 *						戻り値:FALSE
 *						pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGEffectMove( GEffectMove* pSelf )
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
short GEffectMove_ImportProperty( void *pSelf, const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame )
{
	GEffectMoveProperty *pEffectMove;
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
	((GEffectMove*)pSelf)->pKeyFrame = (GEffectMoveProperty*)GMMemoryAlloc( ((GEffect*)pSelf)->ucMemorySpaceType, ((GEffect*)pSelf)->ucMemorySpacePlane, sizeof(GEffectMoveProperty)*ulKeyFrameNum );
	if( ((GEffectMove*)pSelf)->pKeyFrame == NULL ){
#ifdef CHECK_MEM
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
#endif
		return FALSE;
	}

	pEffectMove = (GEffectMoveProperty*)pProperty->pvEffect;
	for( ulKeyFrameIndex = 0, ulEffectIndex = 0; ulKeyFrameIndex < ulKeyFrameNum; ulKeyFrameIndex++ ){
		if( pKeyFrame[ulKeyFrameIndex].ulExistenceEffect & ((GEffect*)pSelf)->ulEffectBit ){
			/*  エフェクト状態が存在する場合は、エフェクト状態をコピーする */
			memcpy( &((GEffectMove*)pSelf)->pKeyFrame[ulKeyFrameIndex],&pEffectMove[ulEffectIndex++], sizeof(GEffectMoveProperty) );
		}else{
			/*  エフェクト状態が存在しない場合は、直前のエフェクト状態をコピーする */
			memcpy( &((GEffectMove*)pSelf)->pKeyFrame[ulKeyFrameIndex],&((GEffectMove*)pSelf)->pKeyFrame[ulKeyFrameIndex-1], sizeof(GEffectMoveProperty) );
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
short GEffectMove_UpdateKeyFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	GRect grBounds;
	long lX,lY,lNextX,lNextY;
	GIncreaseTable *pIncTable;
	/*  2004.10.02 mod by ILC >> */
	GRect grOldBounds;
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
	
	/*  現在位置を記憶する */
	lX = ((GEffectMove*)pSelf)->pKeyFrame[ulKeyFrameIndex].nX;
	((GEffectMove*)pSelf)->lX = lX << GEFFECT_FIXED_POINT_SHIFT;
	lY = ((GEffectMove*)pSelf)->pKeyFrame[ulKeyFrameIndex].nY;
	((GEffectMove*)pSelf)->lY = lY << GEFFECT_FIXED_POINT_SHIFT;

	/*  補間処理 */
	if( nInterpolation == TRUE ){
		/*  補間処理あり */
		if( pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo > 1 ){
			/*  キーフレーム間が2フレーム以上ある場合、補間用の値を計算し保持する。 */
			if( usInterpolationID == 0 ){
				/*  等速 */
				lNextX = ((GEffectMove*)pSelf)->pKeyFrame[ulNextKeyFrameIndex].nX;
				lNextX <<= GEFFECT_FIXED_POINT_SHIFT;
				((GEffectMove*)pSelf)->lDeltaX = (lNextX - ((GEffectMove*)pSelf)->lX) /
					((signed long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo -
						pKeyFrame[ulKeyFrameIndex].ulFrameNo));
				lNextY = ((GEffectMove*)pSelf)->pKeyFrame[ulNextKeyFrameIndex].nY;
				lNextY <<= GEFFECT_FIXED_POINT_SHIFT;
				((GEffectMove*)pSelf)->lDeltaY = (lNextY - ((GEffectMove*)pSelf)->lY) /
					((signed long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo -
						pKeyFrame[ulKeyFrameIndex].ulFrameNo));
			}else{
				/*  加減速 */
				pIncTable = GRCLoadIncreaseTable( usInterpolationID );
				/*  補間配列のインデックス位置初期化 */
				((GEffectMove*)pSelf)->ulInterpolationArrayIndex = 0;

				/*  境界間隔を算出 */
				((GEffectMove*)pSelf)->ulBoundaryInterval = (unsigned long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo)<<4;
				((GEffectMove*)pSelf)->ulBoundaryInterval /= pIncTable->nArrayNum;

				/*  次の境界を設定 */
				((GEffectMove*)pSelf)->lNextBoundary = ((GEffectMove*)pSelf)->ulBoundaryInterval;

				/*  移動量算出 */
				/*  X座標の処理 */
				/*  次のキーフレームのX座標を取得 */
				lNextX = ((GEffectMove*)pSelf)->pKeyFrame[ulNextKeyFrameIndex].nX;
				lNextX <<= GEFFECT_FIXED_POINT_SHIFT;
				/*  1フレームあたりの移動量算出 */
				((GEffectMove*)pSelf)->lDeltaX =
						(lNextX - ((GEffectMove*)pSelf)->lX) / 
						pIncTable->nTotalValue *
						pIncTable->pArray[((GEffectMove*)pSelf)->ulInterpolationArrayIndex] / 
						((signed long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo -
							pKeyFrame[ulKeyFrameIndex].ulFrameNo)) *
						pIncTable->nArrayNum;

				/*  Y座標の処理 */
				/*  次のキーフレームのY座標を取得 */
				lNextY = ((GEffectMove*)pSelf)->pKeyFrame[ulNextKeyFrameIndex].nY;
				lNextY <<= GEFFECT_FIXED_POINT_SHIFT;
				/*  1フレームあたりの移動量算出 */
				((GEffectMove*)pSelf)->lDeltaY =
						(lNextY - ((GEffectMove*)pSelf)->lY) /
						pIncTable->nTotalValue *
						pIncTable->pArray[((GEffectMove*)pSelf)->ulInterpolationArrayIndex] /
						((signed long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo -
							pKeyFrame[ulKeyFrameIndex].ulFrameNo)) *
						pIncTable->nArrayNum;
			}
		}else{
			/*  キーフレーム間が2フレーム以上ないため、補間用の値を0とする。 */
			((GEffectMove*)pSelf)->lDeltaX = 0;
			((GEffectMove*)pSelf)->lDeltaY = 0;
		}
	}

	/* 描画更新領域計算用パラメータ設定 */
	GDEffectParamSetMove((short)lX, (short)lY, 
						 GWGetVmt( GBaseWindow_VMT, pBaseWindow )->GetWidth( pBaseWindow ),
						 GWGetVmt( GBaseWindow_VMT, pBaseWindow )->GetHeight( pBaseWindow ));

	/*  2004.10.02 mod by ILC >> */
	GWGetVmt( GBaseWindow_VMT, pBaseWindow )->GetBounds( pBaseWindow, &grOldBounds );
	/*  2004.10.02 mod by ILC << */
	grBounds.nXmin = (short)lX;
	grBounds.nYmin = (short)lY;
	grBounds.nXmax = (short)(grBounds.nXmin + GWGetVmt( GBaseWindow_VMT, pBaseWindow )->GetWidth( pBaseWindow ) - 1);
	grBounds.nYmax = (short)(grBounds.nYmin + GWGetVmt( GBaseWindow_VMT, pBaseWindow )->GetHeight( pBaseWindow ) - 1);
	GWGetVmt( GBaseWindow_VMT, pBaseWindow )->SetBounds( pBaseWindow, &grBounds );
	
	/*  2004.10.02 mod by ILC >> */
	if( GREqualRect( &grOldBounds, &grBounds ) == FALSE ){
		nRet = 1;
	}
	/*  2004.10.02 mod by ILC << */

	/*  2004.10.02 mod by ILC >> */
	/* return TRUE; */
	return nRet;
	/*  2004.10.02 mod by ILC << */
}

/*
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
 *	<histroy>		:  1.00    関数作成
 *
 *						2005.03.08	K. Hara
 *						- m_lDeltaX,m_lDeltaYの演算中に符号がなくなってしまう
 *						  (unsigned longで演算が行われてしまう)不具合を対策
 *
 */
short GEffectMove_UpdateInbetweenFrame( void *pSelf, GBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	GRect grBounds;
	long lX,lY,lPrevX,lPrevY,lNextX,lNextY;
	long lWidth, lHeight;
	GIncreaseTable *pIncTable;
	long lFramePosition;
	long lDiff;
	/*  2004.10.02 mod by ILC >> */
	GRect grOldBounds;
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

	if( usInterpolationID == 0 ){
		/*  等速 */
		/*  すでに算出した移動量を加える */
		((GEffectMove*)pSelf)->lX += ((GEffectMove*)pSelf)->lDeltaX;
		((GEffectMove*)pSelf)->lY += ((GEffectMove*)pSelf)->lDeltaY;
	}else{
		pIncTable = GRCLoadIncreaseTable( usInterpolationID );

		/*  直前のキーフレームから現在フレームの位置までのフレーム数を求める */
		lFramePosition = ulFrameNo - pKeyFrame[ulPrevKeyFrameIndex].ulFrameNo;
		lFramePosition <<= 4;

		/*  現在のフレームが境界を越えているか確認 */
		if( ((GEffectMove*)pSelf)->lNextBoundary - lFramePosition >= 0 ){
			/*  境界を越えていない場合 */
			/* 		 現在		   境界 */
			/* 		  ↓			↓	 */
			/*  │-----│-----│-----│-----│ */
			/*  X座標に移動量を加える */
			((GEffectMove*)pSelf)->lX += ((GEffectMove*)pSelf)->lDeltaX;
			/*  Y座標に移動量を加える */
			((GEffectMove*)pSelf)->lY += ((GEffectMove*)pSelf)->lDeltaY;

			/*  次の境界と現在のフレーム位置が一致しているか確認 */
			if( ((GEffectMove*)pSelf)->lNextBoundary - lFramePosition == 0 ){
				/*  次の境界と現在のフレーム位置が一致している場合 */
				/*  配列のインデックス位置移動 */
				((GEffectMove*)pSelf)->ulInterpolationArrayIndex++;
				/*  移動量算出 */
				/*  X座標の処理 */
				lPrevX = ((GEffectMove*)pSelf)->pKeyFrame[ulPrevKeyFrameIndex].nX;
				lPrevX <<= GEFFECT_FIXED_POINT_SHIFT;
				lNextX = ((GEffectMove*)pSelf)->pKeyFrame[ulNextKeyFrameIndex].nX;
				lNextX <<= GEFFECT_FIXED_POINT_SHIFT;
				((GEffectMove*)pSelf)->lDeltaX =
						(lNextX - lPrevX) /
						pIncTable->nTotalValue *
						pIncTable->pArray[((GEffectMove*)pSelf)->ulInterpolationArrayIndex] /
						((signed long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo -
							pKeyFrame[ulPrevKeyFrameIndex].ulFrameNo)) *
						pIncTable->nArrayNum;

				/*  Y座標の処理 */
/*	GENIFA-23	加減速補間が正しく機能しない	2005/2/9						>> */
/* 				lPrevY = ((GEffectMove*)pSelf)->pKeyFrame[ulPrevKeyFrameIndex].nX; */
				lPrevY = ((GEffectMove*)pSelf)->pKeyFrame[ulPrevKeyFrameIndex].nY;
/*	GENIFA-23	加減速補間が正しく機能しない	2005/2/9						<<*/
				lPrevY <<= GEFFECT_FIXED_POINT_SHIFT;
				lNextY = ((GEffectMove*)pSelf)->pKeyFrame[ulNextKeyFrameIndex].nY;
				lNextY <<= GEFFECT_FIXED_POINT_SHIFT;
				((GEffectMove*)pSelf)->lDeltaY =
						(lNextY - lPrevY) /
						pIncTable->nTotalValue *
						pIncTable->pArray[((GEffectMove*)pSelf)->ulInterpolationArrayIndex] /
						((signed long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo -
							pKeyFrame[ulPrevKeyFrameIndex].ulFrameNo)) *
						pIncTable->nArrayNum;

				/*  境界位置更新 */
				((GEffectMove*)pSelf)->lNextBoundary += ((GEffectMove*)pSelf)->ulBoundaryInterval;
			}
		}else{
			/*  境界を越えている場合 */
			/* 		 　境界	現在	    */
			/* 		  　↓　 ↓					 */
			/*  │-----│-----│-----│-----│ */

			/*  1つ前のフレームから境界までの差を算出 */
			lDiff = ((GEffectMove*)pSelf)->lNextBoundary - (lFramePosition - (1 << 4 ));

			/*  境界までの移動量をX座標とY座標に加える */
			((GEffectMove*)pSelf)->lX += ((GEffectMove*)pSelf)->lDeltaX / 16 * lDiff;
			((GEffectMove*)pSelf)->lY += ((GEffectMove*)pSelf)->lDeltaY / 16 * lDiff;


			/*  X座標処理のためキーフレームでのX座標を取得する */
			lPrevX = ((GEffectMove*)pSelf)->pKeyFrame[ulPrevKeyFrameIndex].nX;
			lPrevX <<= GEFFECT_FIXED_POINT_SHIFT;
			lNextX = ((GEffectMove*)pSelf)->pKeyFrame[ulNextKeyFrameIndex].nX;
			lNextX <<= GEFFECT_FIXED_POINT_SHIFT;
			/*  Y座標処理のためキーフレームでのY座標を取得する */
/* GENIFA-18 X方向のみ移動するはずだが、加減速するとY方向にも移動していしまう 2005/2/4 >> */
/* 			lPrevY = ((GEffectMove*)pSelf)->pKeyFrame[ulPrevKeyFrameIndex].nX; */
			lPrevY = ((GEffectMove*)pSelf)->pKeyFrame[ulPrevKeyFrameIndex].nY;
/* GENIFA-18 X方向のみ移動するはずだが、加減速するとY方向にも移動していしまう 2005/2/4 << */
			lPrevY <<= GEFFECT_FIXED_POINT_SHIFT;
			lNextY = ((GEffectMove*)pSelf)->pKeyFrame[ulNextKeyFrameIndex].nY;
			lNextY <<= GEFFECT_FIXED_POINT_SHIFT;
			do{
				/*  配列のインデックス位置移動 */
				((GEffectMove*)pSelf)->ulInterpolationArrayIndex++;

				/*  次の境界と現在のフレーム位置の関係を確認 */
				if( ((GEffectMove*)pSelf)->lNextBoundary + ((GEffectMove*)pSelf)->ulBoundaryInterval <= (unsigned long)lFramePosition ){
					/*  現在のフレーム位置が次の境界以下の場合 */
					/*  X座標とY座標に移動量を加える */
					((GEffectMove*)pSelf)->lX += (lNextX - lPrevX)/pIncTable->nTotalValue*pIncTable->pArray[((GEffectMove*)pSelf)->ulInterpolationArrayIndex];
					((GEffectMove*)pSelf)->lY += (lNextY - lPrevY)/pIncTable->nTotalValue*pIncTable->pArray[((GEffectMove*)pSelf)->ulInterpolationArrayIndex];
					/*  現在のフレーム位置が次の境界と一致しているか確認 */
					if( ((GEffectMove*)pSelf)->lNextBoundary + ((GEffectMove*)pSelf)->ulBoundaryInterval == (unsigned long)lFramePosition ){
						/*  現在のフレーム位置が次の境界と一致している場合 */
						((GEffectMove*)pSelf)->ulInterpolationArrayIndex++;
						/*  配列のインデックス位置移動 */

						/*  移動量算出 */
						/*  X座標の処理 */
						((GEffectMove*)pSelf)->lDeltaX =
								(lNextX - lPrevX) /
								pIncTable->nTotalValue *
								pIncTable->pArray[((GEffectMove*)pSelf)->ulInterpolationArrayIndex] /
								((signed long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo -
									pKeyFrame[ulPrevKeyFrameIndex].ulFrameNo)) *
								pIncTable->nArrayNum;
						/*  Y座標の処理 */
						((GEffectMove*)pSelf)->lDeltaY =
								(lNextY - lPrevY) /
								pIncTable->nTotalValue *
								pIncTable->pArray[((GEffectMove*)pSelf)->ulInterpolationArrayIndex] /
								((signed long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo -
									pKeyFrame[ulPrevKeyFrameIndex].ulFrameNo)) *
								pIncTable->nArrayNum;
						break;
					}
				}else  if( ((GEffectMove*)pSelf)->lNextBoundary + ((GEffectMove*)pSelf)->ulBoundaryInterval > (unsigned long)lFramePosition ){
					/*  現在のフレーム位置が次の境界より大きいの場合 */
					/*  移動量算出 */
					/*  X座標の処理 */
					((GEffectMove*)pSelf)->lDeltaX =
							(lNextX - lPrevX) /
							pIncTable->nTotalValue *
							pIncTable->pArray[((GEffectMove*)pSelf)->ulInterpolationArrayIndex] /
							((signed long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo -
								pKeyFrame[ulPrevKeyFrameIndex].ulFrameNo)) *
							pIncTable->nArrayNum;
					/*  Y座標の処理 */
					((GEffectMove*)pSelf)->lDeltaY =
							(lNextY - lPrevY) /
							pIncTable->nTotalValue *
							pIncTable->pArray[((GEffectMove*)pSelf)->ulInterpolationArrayIndex] /
							((signed long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo -
								pKeyFrame[ulPrevKeyFrameIndex].ulFrameNo)) *
							pIncTable->nArrayNum;

					/*  境界からの差を算出 */
					lDiff = lFramePosition - ((GEffectMove*)pSelf)->lNextBoundary;

					/*  境界からの移動量をX座標とY座標に加える */
					((GEffectMove*)pSelf)->lX += ((GEffectMove*)pSelf)->lDeltaX / 16 * lDiff;
					((GEffectMove*)pSelf)->lY += ((GEffectMove*)pSelf)->lDeltaY / 16 * lDiff;
					break;
				}
				((GEffectMove*)pSelf)->lNextBoundary += ((GEffectMove*)pSelf)->ulBoundaryInterval;
			}while(1);
			((GEffectMove*)pSelf)->lNextBoundary += ((GEffectMove*)pSelf)->ulBoundaryInterval;
		}
	}
	lX = ((GEffectMove*)pSelf)->lX >> GEFFECT_FIXED_POINT_SHIFT;
	lY = ((GEffectMove*)pSelf)->lY >> GEFFECT_FIXED_POINT_SHIFT;

	lWidth = GWGetVmt( GBaseWindow_VMT, pBaseWindow )->GetWidth( pBaseWindow );
	lHeight = GWGetVmt( GBaseWindow_VMT, pBaseWindow )->GetHeight( pBaseWindow );

	/* 描画更新領域計算用パラメータ設定 */
	GDEffectParamSetMove((short)lX, (short)lY, (short)lWidth, (short)lHeight);

	/*  2004.10.02 mod by ILC >> */
	GWGetVmt( GBaseWindow_VMT, pBaseWindow )->GetBounds( pBaseWindow, &grOldBounds );
	/*  2004.10.02 mod by ILC << */
	grBounds.nXmin = (short)lX;
	grBounds.nYmin = (short)lY;
	grBounds.nXmax = (short)(lX + lWidth - 1);
	grBounds.nYmax = (short)(lY + lHeight - 1);
	GWGetVmt( GBaseWindow_VMT, pBaseWindow )->SetBounds( pBaseWindow, &grBounds );

	/*  2004.10.02 mod by ILC >> */
	if( GREqualRect( &grOldBounds, &grBounds ) == FALSE ){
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
void GEffectMove_Delete( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( ((GEffectMove*)pSelf)->pKeyFrame != NULL ){
		GMMemoryFree( ((GEffect*)pSelf)->ucMemorySpaceType, ((GEffect*)pSelf)->ucMemorySpacePlane, ((GEffectMove*)pSelf)->pKeyFrame );		
	}
}

