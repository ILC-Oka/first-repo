#include <stdlib.h>
#include <string.h>
#include "gceffectdrawingmode.hpp"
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
GCEffectDrawingMode::GCEffectDrawingMode()
{
	m_pKeyFrame = NULL;
	m_ucDrawingMode = 0;
	m_ucReserve1 = 0;
	m_ucReserve2 = 0;
	m_ucReserve3 = 0;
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
GCEffectDrawingMode::~GCEffectDrawingMode()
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
GCClassMP( GCEffectDrawingMode )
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
GCClassCBMP( GCEffectDrawingMode )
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
short GCEffectDrawingMode::ImportProperty( const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame )
{
	GEffectDrawingModeProperty *pEffectDrawingMode;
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
	GCEffectDrawingMode::m_pKeyFrame = (GEffectDrawingModeProperty*)GMMemoryAlloc( GCEffectDrawingMode::m_ucMemorySpaceType, GCEffectDrawingMode::m_ucMemorySpacePlane, sizeof(GEffectDrawingModeProperty)*ulKeyFrameNum );
	if( GCEffectDrawingMode::m_pKeyFrame == NULL ){
#ifdef CHECK_MEM
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
#endif
		return FALSE;
	}

	pEffectDrawingMode = (GEffectDrawingModeProperty*)pProperty->pvEffect;
	for( ulKeyFrameIndex = 0, ulEffectIndex = 0; ulKeyFrameIndex < ulKeyFrameNum; ulKeyFrameIndex++ ){
		if( pKeyFrame[ulKeyFrameIndex].ulExistenceEffect & GCEffectDrawingMode::m_ulEffectBit ){
			// エフェクト状態が存在する場合は、エフェクト状態をコピーする
			memcpy( &GCEffectDrawingMode::m_pKeyFrame[ulKeyFrameIndex],&pEffectDrawingMode[ulEffectIndex++], sizeof(GEffectDrawingModeProperty) );
		}else{
			// エフェクト状態が存在しない場合は、直前のエフェクト状態をコピーする
			memcpy( &GCEffectDrawingMode::m_pKeyFrame[ulKeyFrameIndex],&GCEffectDrawingMode::m_pKeyFrame[ulKeyFrameIndex-1], sizeof(GEffectDrawingModeProperty) );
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
short GCEffectDrawingMode::UpdateKeyFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	short nRet = 0;

	// 前回値と現在位置を比較
	if( GCEffectDrawingMode::m_ucDrawingMode != GCEffectDrawingMode::m_pKeyFrame[ulKeyFrameIndex].ucDrawingMode ){
		nRet = 1;
	}

	GCEffectDrawingMode::m_ucDrawingMode = GCEffectDrawingMode::m_pKeyFrame[ulKeyFrameIndex].ucDrawingMode;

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
void GCEffectDrawingMode::Delete()
{
	if( GCEffectDrawingMode::m_pKeyFrame != NULL ){
		GMMemoryFree( GCEffectDrawingMode::m_ucMemorySpaceType, GCEffectDrawingMode::m_ucMemorySpacePlane, GCEffectDrawingMode::m_pKeyFrame );		
	}
}

/*
 *	<histroy>		:  1.00   Y.Nakano	  関数作成		(2005/1/21)		
 *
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
 */
short GCEffectDrawingMode::AfterPaint( GCWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest )
{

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

	/* 透過色情報をBitBlt用パラメータに格納 */
	gbDest->geDrawMode.ucDrawingMode = GCEffectDrawingMode::m_ucDrawingMode;

	return TRUE;
}

