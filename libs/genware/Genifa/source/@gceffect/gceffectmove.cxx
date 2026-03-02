#include <stdlib.h>
#include <string.h>
#include "gceffectmove.hpp"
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
GCEffectMove::GCEffectMove()
{
	m_pKeyFrame = NULL;
	m_lX = 0;
	m_lY = 0;
	m_lDeltaX = 0;
	m_lDeltaY = 0;

	// 加減速対応
	m_ulInterpolationArrayIndex = 0;		// 補間配列インデックス
	m_ulBoundaryInterval = 0;				// 境界間隔
	m_lNextBoundary = 0;								// 境界値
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
GCEffectMove::~GCEffectMove()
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
GCClassMP( GCEffectMove )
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
GCClassCBMP( GCEffectMove )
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
short GCEffectMove::ImportProperty( const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame )
{
	GEffectMoveProperty *pEffectMove;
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
	GCEffectMove::m_pKeyFrame = (GEffectMoveProperty*)GMMemoryAlloc( GCEffectMove::m_ucMemorySpaceType, GCEffectMove::m_ucMemorySpacePlane, sizeof(GEffectMoveProperty)*ulKeyFrameNum );
	if( GCEffectMove::m_pKeyFrame == NULL ){
#ifdef CHECK_MEM
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
#endif
		return FALSE;
	}

	pEffectMove = (GEffectMoveProperty*)pProperty->pvEffect;
	for( ulKeyFrameIndex = 0, ulEffectIndex = 0; ulKeyFrameIndex < ulKeyFrameNum; ulKeyFrameIndex++ ){
		if( pKeyFrame[ulKeyFrameIndex].ulExistenceEffect & GCEffectMove::m_ulEffectBit ){
			// エフェクト状態が存在する場合は、エフェクト状態をコピーする
			memcpy( &GCEffectMove::m_pKeyFrame[ulKeyFrameIndex],&pEffectMove[ulEffectIndex++], sizeof(GEffectMoveProperty) );
		}else{
			// エフェクト状態が存在しない場合は、直前のエフェクト状態をコピーする
			memcpy( &GCEffectMove::m_pKeyFrame[ulKeyFrameIndex],&GCEffectMove::m_pKeyFrame[ulKeyFrameIndex-1], sizeof(GEffectMoveProperty) );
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
 *	<histroy>		:  1.00   Y.Nakano	  関数作成		(2005/1/21)		
 *
 *						2005.03.08	K. Hara
 *						- m_lDeltaX,m_lDeltaYの演算中に符号がなくなってしまう
 *						  (unsigned longで演算が行われてしまう)不具合を対策
 *
 */
short GCEffectMove::UpdateKeyFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	GRect grBounds;
	long lX,lY,lNextX,lNextY;
	GIncreaseTable *pIncTable;
	GRect grOldBounds;
	short nRet = 0;
	
	// 現在位置を記憶する
	lX = GCEffectMove::m_pKeyFrame[ulKeyFrameIndex].nX;
	GCEffectMove::m_lX = lX << GEFFECT_FIXED_POINT_SHIFT;
	lY = GCEffectMove::m_pKeyFrame[ulKeyFrameIndex].nY;
	GCEffectMove::m_lY = lY << GEFFECT_FIXED_POINT_SHIFT;

	// 補間処理
	if( nInterpolation == TRUE ){
		// 補間処理あり
		if( pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo > 1 ){
			// キーフレーム間が2フレーム以上ある場合、補間用の値を計算し保持する。
			if( usInterpolationID == 0 ){
				// 等速
				lNextX = GCEffectMove::m_pKeyFrame[ulNextKeyFrameIndex].nX;
				lNextX <<= GEFFECT_FIXED_POINT_SHIFT;
				m_lDeltaX = (lNextX - m_lX) /
						((signed long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo -
							pKeyFrame[ulKeyFrameIndex].ulFrameNo));
				lNextY = GCEffectMove::m_pKeyFrame[ulNextKeyFrameIndex].nY;
				lNextY <<= GEFFECT_FIXED_POINT_SHIFT;
				m_lDeltaY = (lNextY - m_lY) /
						((signed long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo -
							pKeyFrame[ulKeyFrameIndex].ulFrameNo));
			}else{
				// 加減速
				pIncTable = GRCLoadIncreaseTable( usInterpolationID );
				// 補間配列のインデックス位置初期化
				GCEffectMove::m_ulInterpolationArrayIndex = 0;

				// 境界間隔を算出
				GCEffectMove::m_ulBoundaryInterval = (unsigned long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo - pKeyFrame[ulKeyFrameIndex].ulFrameNo)<<4;
				GCEffectMove::m_ulBoundaryInterval /= pIncTable->nArrayNum;

				// 次の境界を設定
				GCEffectMove::m_lNextBoundary = GCEffectMove::m_ulBoundaryInterval;

				// 移動量算出
				// X座標の処理
				// 次のキーフレームのX座標を取得
				lNextX = GCEffectMove::m_pKeyFrame[ulNextKeyFrameIndex].nX;
				lNextX <<= GEFFECT_FIXED_POINT_SHIFT;
				// 1フレームあたりの移動量算出
				m_lDeltaX = (lNextX - m_lX) /
						pIncTable->nTotalValue *
						pIncTable->pArray[m_ulInterpolationArrayIndex] /
						((signed long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo -
							pKeyFrame[ulKeyFrameIndex].ulFrameNo)) *
						pIncTable->nArrayNum;

				// Y座標の処理
				// 次のキーフレームのY座標を取得
				lNextY = GCEffectMove::m_pKeyFrame[ulNextKeyFrameIndex].nY;
				lNextY <<= GEFFECT_FIXED_POINT_SHIFT;
				// 1フレームあたりの移動量算出
				m_lDeltaY = (lNextY - m_lY) /
						pIncTable->nTotalValue *
						pIncTable->pArray[m_ulInterpolationArrayIndex] /
						((signed long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo -
							pKeyFrame[ulKeyFrameIndex].ulFrameNo)) *
						pIncTable->nArrayNum;
			}
		}else{
			// キーフレーム間が2フレーム以上ないため、補間用の値を0とする。
			GCEffectMove::m_lDeltaX = 0;
			GCEffectMove::m_lDeltaY = 0;
		}
	}

	/* 描画更新領域計算用パラメータ設定 */
	GDEffectParamSetMove((short)lX, (short)lY, pBaseWindow ->GetWidth(), pBaseWindow ->GetHeight());

	pBaseWindow ->GetBounds( &grOldBounds );
	grBounds.nXmin = (short)lX;
	grBounds.nYmin = (short)lY;
	grBounds.nXmax = (short)(grBounds.nXmin + pBaseWindow ->GetWidth() - 1);
	grBounds.nYmax = (short)(grBounds.nYmin + pBaseWindow ->GetHeight() - 1);
	pBaseWindow ->SetBounds( &grBounds );
	
	if( GREqualRect( &grOldBounds, &grBounds ) == FALSE ){
		nRet = 1;
	}

	return nRet;
}

/*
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
 *	<histroy>		:  1.00   Y.Nakano	  関数作成		(2005/1/21)		
 *
 *						2005.03.08	K. Hara
 *						- m_lDeltaX,m_lDeltaYの演算中に符号がなくなってしまう
 *						  (unsigned longで演算が行われてしまう)不具合を対策
 */
short GCEffectMove::UpdateInbetweenFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	GRect grBounds;
	long lX,lY,lPrevX,lPrevY,lNextX,lNextY;
	long lWidth, lHeight;
	GIncreaseTable *pIncTable;
	unsigned long lFramePosition;
	long lDiff;
	GRect grOldBounds;
	short nRet = 0;

	if( usInterpolationID == 0 ){
		// 等速
		// すでに算出した移動量を加える
		GCEffectMove::m_lX += GCEffectMove::m_lDeltaX;
		GCEffectMove::m_lY += GCEffectMove::m_lDeltaY;
	}else{
		pIncTable = GRCLoadIncreaseTable( usInterpolationID );

		// 直前のキーフレームから現在フレームの位置までのフレーム数を求める
		lFramePosition = ulFrameNo - pKeyFrame[ulPrevKeyFrameIndex].ulFrameNo;
		lFramePosition <<= 4;

		// 現在のフレームが境界を越えているか確認
		if( GCEffectMove::m_lNextBoundary - (long)lFramePosition >= 0 ){
			// 境界を越えていない場合
			//		 現在		   境界
			//		  ↓			↓	
			// │-----│-----│-----│-----│
			// X座標に移動量を加える
			GCEffectMove::m_lX += GCEffectMove::m_lDeltaX;
			// Y座標に移動量を加える
			GCEffectMove::m_lY += GCEffectMove::m_lDeltaY;

			// 次の境界と現在のフレーム位置が一致しているか確認
			if( GCEffectMove::m_lNextBoundary - lFramePosition == 0 ){
				// 次の境界と現在のフレーム位置が一致している場合
				// 配列のインデックス位置移動
				GCEffectMove::m_ulInterpolationArrayIndex++;
				// 移動量算出
				// X座標の処理
				lPrevX = GCEffectMove::m_pKeyFrame[ulPrevKeyFrameIndex].nX;
				lPrevX <<= GEFFECT_FIXED_POINT_SHIFT;
				lNextX = GCEffectMove::m_pKeyFrame[ulNextKeyFrameIndex].nX;
				lNextX <<= GEFFECT_FIXED_POINT_SHIFT;
				m_lDeltaX = (lNextX - lPrevX) /
						pIncTable->nTotalValue *
						pIncTable->pArray[m_ulInterpolationArrayIndex] /
						((signed long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo -
							pKeyFrame[ulPrevKeyFrameIndex].ulFrameNo)) *
						pIncTable->nArrayNum;

				// Y座標の処理
				// Y座標の処理
/* GENIFA-23 加減速補間が正しく機能しない 2005/2/9						>> */
//				lPrevY = GCEffectMove::m_pKeyFrame[ulPrevKeyFrameIndex].nX;
				lPrevY = GCEffectMove::m_pKeyFrame[ulPrevKeyFrameIndex].nY;
/* GENIFA-23 加減速補間が正しく機能しない 2005/2/9						<<*/
				lPrevY <<= GEFFECT_FIXED_POINT_SHIFT;
				lNextY = GCEffectMove::m_pKeyFrame[ulNextKeyFrameIndex].nY;
				lNextY <<= GEFFECT_FIXED_POINT_SHIFT;
				m_lDeltaY = (lNextY - lPrevY) /
						pIncTable->nTotalValue *
						pIncTable->pArray[m_ulInterpolationArrayIndex] /
						((signed long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo -
							pKeyFrame[ulPrevKeyFrameIndex].ulFrameNo)) *
						pIncTable->nArrayNum;

				// 境界位置更新
				GCEffectMove::m_lNextBoundary += GCEffectMove::m_ulBoundaryInterval;
			}
		}else{
			// 境界を越えている場合
			//		 　境界	現在	   
			//		  　↓　 ↓					
			// │-----│-----│-----│-----│

			// 1つ前のフレームから境界までの差を算出
			lDiff = GCEffectMove::m_lNextBoundary - (lFramePosition - (1 << 4 ));

			// 境界までの移動量をX座標とY座標に加える
			GCEffectMove::m_lX += GCEffectMove::m_lDeltaX / 16 * lDiff;
			GCEffectMove::m_lY += GCEffectMove::m_lDeltaY / 16 * lDiff;


			// X座標処理のためキーフレームでのX座標を取得する
			lPrevX = GCEffectMove::m_pKeyFrame[ulPrevKeyFrameIndex].nX;
			lPrevX <<= GEFFECT_FIXED_POINT_SHIFT;
			lNextX = GCEffectMove::m_pKeyFrame[ulNextKeyFrameIndex].nX;
			lNextX <<= GEFFECT_FIXED_POINT_SHIFT;
			// Y座標処理のためキーフレームでのY座標を取得する
/* GENIFA-18 X方向のみ移動するはずだが、加減速するとY方向にも移動していしまう 2005/2/4 >> */
//			lPrevY = GCEffectMove::m_pKeyFrame[ulPrevKeyFrameIndex].nX;
			lPrevY = GCEffectMove::m_pKeyFrame[ulPrevKeyFrameIndex].nY;
/* GENIFA-18 X方向のみ移動するはずだが、加減速するとY方向にも移動していしまう 2005/2/4 << */
			lPrevY <<= GEFFECT_FIXED_POINT_SHIFT;
			lNextY = GCEffectMove::m_pKeyFrame[ulNextKeyFrameIndex].nY;
			lNextY <<= GEFFECT_FIXED_POINT_SHIFT;
			do{
				// 配列のインデックス位置移動
				GCEffectMove::m_ulInterpolationArrayIndex++;

				// 次の境界と現在のフレーム位置の関係を確認
				if( GCEffectMove::m_lNextBoundary + GCEffectMove::m_ulBoundaryInterval <= lFramePosition ){
					// 現在のフレーム位置が次の境界以下の場合
					// X座標とY座標に移動量を加える
					GCEffectMove::m_lX += (lNextX - lPrevX)/pIncTable->nTotalValue*pIncTable->pArray[GCEffectMove::m_ulInterpolationArrayIndex];
					GCEffectMove::m_lY += (lNextY - lPrevY)/pIncTable->nTotalValue*pIncTable->pArray[GCEffectMove::m_ulInterpolationArrayIndex];
					// 現在のフレーム位置が次の境界と一致しているか確認
					if( GCEffectMove::m_lNextBoundary + GCEffectMove::m_ulBoundaryInterval == lFramePosition ){
						// 現在のフレーム位置が次の境界と一致している場合
						GCEffectMove::m_ulInterpolationArrayIndex++;
						// 配列のインデックス位置移動

						// 移動量算出
						// X座標の処理
						m_lDeltaX = (lNextX - lPrevX) /
							pIncTable->nTotalValue *
							pIncTable->pArray[m_ulInterpolationArrayIndex] /
							((signed long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo -
								pKeyFrame[ulPrevKeyFrameIndex].ulFrameNo)) *
							pIncTable->nArrayNum;
						// Y座標の処理
						m_lDeltaY = (lNextY - lPrevY) /
							pIncTable->nTotalValue *
							pIncTable->pArray[m_ulInterpolationArrayIndex] /
							((signed long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo -
								pKeyFrame[ulPrevKeyFrameIndex].ulFrameNo)) *
							pIncTable->nArrayNum;
						break;
					}
				}else  if( GCEffectMove::m_lNextBoundary + GCEffectMove::m_ulBoundaryInterval > lFramePosition ){
					// 現在のフレーム位置が次の境界より大きいの場合
					// 移動量算出
					// X座標の処理
					m_lDeltaX = (lNextX - lPrevX) /
						pIncTable->nTotalValue *
						pIncTable->pArray[m_ulInterpolationArrayIndex] /
						((signed long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo -
							pKeyFrame[ulPrevKeyFrameIndex].ulFrameNo)) *
						pIncTable->nArrayNum;
					// Y座標の処理
					m_lDeltaY = (lNextY - lPrevY) /
						pIncTable->nTotalValue *
						pIncTable->pArray[m_ulInterpolationArrayIndex] /
						((signed long)(pKeyFrame[ulNextKeyFrameIndex].ulFrameNo -
							pKeyFrame[ulPrevKeyFrameIndex].ulFrameNo)) *
						pIncTable->nArrayNum;

					// 境界からの差を算出
					lDiff = lFramePosition - GCEffectMove::m_lNextBoundary;

					// 境界からの移動量をX座標とY座標に加える
					GCEffectMove::m_lX += GCEffectMove::m_lDeltaX / 16 * lDiff;
					GCEffectMove::m_lY += GCEffectMove::m_lDeltaY / 16 * lDiff;
					break;
				}
				GCEffectMove::m_lNextBoundary += GCEffectMove::m_ulBoundaryInterval;
			}while(1);
			GCEffectMove::m_lNextBoundary += GCEffectMove::m_ulBoundaryInterval;
		}
	}
	lX = GCEffectMove::m_lX >> GEFFECT_FIXED_POINT_SHIFT;
	lY = GCEffectMove::m_lY >> GEFFECT_FIXED_POINT_SHIFT;

	lWidth = pBaseWindow ->GetWidth();
	lHeight = pBaseWindow ->GetHeight();

	/* 描画更新領域計算用パラメータ設定 */
	GDEffectParamSetMove((short)lX, (short)lY, (short)lWidth, (short)lHeight);

	pBaseWindow ->GetBounds( &grOldBounds );
	grBounds.nXmin = (short)lX;
	grBounds.nYmin = (short)lY;
	grBounds.nXmax = (short)(lX + lWidth - 1);
	grBounds.nYmax = (short)(lY + lHeight - 1);
	pBaseWindow ->SetBounds( &grBounds );

	if( GREqualRect( &grOldBounds, &grBounds ) == FALSE ){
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
 */
void GCEffectMove::Delete()
{
	if( GCEffectMove::m_pKeyFrame != NULL ){
		GMMemoryFree( GCEffectMove::m_ucMemorySpaceType, GCEffectMove::m_ucMemorySpacePlane, GCEffectMove::m_pKeyFrame );		
	}
}




