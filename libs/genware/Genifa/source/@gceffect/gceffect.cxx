#include <stdlib.h>
#include <string.h>
#include <gceffect.hpp>
#include <gcscreen.hpp>

/*
 *	<histroy>		:  1.00     Y.Myoi     関数作成		2005/01/21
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
GCEffect::GCEffect()
{
	m_pPrevEffect = NULL;
	m_pNextEffect = NULL;

	m_ulEffectBit = 0;
	m_ucType = 0;
	m_ucMemorySpaceType = 0;
	m_ucMemorySpacePlane = 0;

	GCWGetScreen()->GetMemorySpace(&m_ucMemorySpaceType,&m_ucMemorySpacePlane);
}

/*
 *	<histroy>		:  1.00     Y.Myoi     関数作成		2005/01/21
 *
 *	<summary>		:	デストラクタ
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	デストラクタ
 */
GCEffect::~GCEffect()
{
}

/*
 *	<histroy>		:  1.00     Y.Myoi     関数作成		2005/01/21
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
GCClassMP( GCEffect )
GCEndClassMP()

//GCInheritMP( GCBaseWindow )

/*
 *	<histroy>		:  1.00     Y.Myoi     関数作成		2005/01/21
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
GCClassCBMP( GCEffect )
GCEndClassCBMP()
 
/*
 *	<histroy>		:  1.00     Y.Myoi     関数作成		2005/01/21
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)const GEffectProperty *pProperty;
 *											:プロパティ構造体へのポインタ
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGCEffectオブジェクトの設定として
 *						取り込む。
 *
 *	<exception>		:	pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCEffect::ImportProperty( const GEffectProperty *pProperty, unsigned long ulKeyFrameNum, const GKeyFrameProperty *pKeyFrame )
{
#ifdef CHECK_PARAMETER
	if (pProperty == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError( GERROR_BAD_PARAMETER );
		return FALSE;
	}
#endif

	return TRUE;
}

/*
 *	<histroy>		:  1.00     Y.Myoi     関数作成		2005/01/21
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
short GCEffect::UpdateKeyFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	return 0;
}

/*
 *	<histroy>		:  1.00     Y.Myoi     関数作成		2005/01/21
 *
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
 */
short GCEffect::UpdateInbetweenFrame( GCBaseWindow* pBaseWindow, unsigned long ulFrameNo, unsigned long ulPrevKeyFrameIndex, unsigned long ulNextKeyFrameIndex, const GKeyFrameProperty* pKeyFrame, short nInterpolation, unsigned short usInterpolationID )
{
	return 0;
}

/*
 *	<histroy>		:  1.00     Y.Myoi     関数作成		2005/01/21
 *
 *	<summary>		:	双方向リストの直前オブジェクト設定
 *
 *	<parameter>		:	(i)GCEffect* pEffect;	:直前オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	双方向リストの直前オブジェクトを設定する。
 *
 */
void GCEffect::SetPrevEffect( GCEffect* pEffect )
{
	GCEffect::m_pPrevEffect = pEffect;
}

/*
 *	<histroy>		:  1.00     Y.Myoi     関数作成		2005/01/21
 *
 *	<summary>		:	双方向リストの直前オブジェクト取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	双方向リストの直前オブジェクトへのポインタ
 *
 *	<description>	:	双方向リストの直前オブジェクトを取得する。
 *
 */
GCEffect* GCEffect::GetPrevEffect()
{
	return GCEffect::m_pPrevEffect;
}


/*
 *	<histroy>		:  1.00     Y.Myoi     関数作成		2005/01/21
 *
 *	<summary>		:	双方向リストの直後オブジェクト設定
 *
 *	<parameter>		:	(i)GCEffect* pEffect;	:直後オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	双方向リストの直後オブジェクトを設定する。
 *
 */
void GCEffect::SetNextEffect( GCEffect* pEffect )
{
	GCEffect::m_pNextEffect = pEffect;
}

/*
 *	<histroy>		:  1.00     Y.Myoi     関数作成		2005/01/21
 *
 *	<summary>		:	双方向リストの直後オブジェクト取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	双方向リストの直後オブジェクトへのポインタ
 *
 *	<description>	:	双方向リストの直後オブジェクトを取得する。
 *
 */
GCEffect* GCEffect::GetNextEffect()
{
	return GCEffect::m_pNextEffect;
}

/*
 *	<histroy>		:  1.00     Y.Myoi     関数作成		2005/01/21
 *
 *	<summary>		:	エフェクト状態の設定
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	エフェクト状態を設定する。
 *
 */
void GCEffect::SetEffectBit( unsigned long ulEffectBit )
{
	GCEffect::m_ulEffectBit = ulEffectBit;
}

/*
 *	<histroy>		:  1.00     Y.Myoi     関数作成		2005/01/21
 *
 *	<summary>		:	エフェクト状態の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	エフェクト状態を取得する。
 *
 */
unsigned long GCEffect::GetEffectBit()
{
	return GCEffect::m_ulEffectBit;
}

/*
 *	<histroy>		:  1.00     Y.Myoi     関数作成		2005/01/21
 *
 *	<summary>		:	メモリ情報設定
 *
 *	<parameter>		:	unsigned char ucType;	:メモリ管理情報種類
 *						unsigned char ucPlane;	:メモリ管理情報プレーン	
 *
 *	<return>		:	なし
 *
 *	<description>	:	本オブジェクトで使用するメモリ管理情報を設定する。
 *
 */
void GCEffect::SetMemorySpace( unsigned char ucType, unsigned char ucPlane )
{
	GCEffect::m_ucMemorySpaceType = ucType;
	GCEffect::m_ucMemorySpacePlane = ucPlane;
}

/*
 *	<histroy>		:  1.00     Y.Myoi     関数作成		2005/01/21
 *
 *	<summary>		:	メモリ情報取得
 *
 *	<parameter>		:	unsigned char *ucType;	:メモリ管理情報種類
 *						unsigned char *ucPlane;	:メモリ管理情報プレーン	
 *
 *	<return>		:	なし
 *
 *	<description>	:	本オブジェクトで使用するメモリ管理取得を設定する。
 *
 */
void GCEffect::GetMemorySpace( unsigned char *ucType, unsigned char *ucPlane )
{
#ifdef CHECK_PARAMETER
	if (ucType == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifdef CHECK_PARAMETER
	if (ucPlane == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
	*ucType = GCEffect::m_ucMemorySpaceType;
	*ucPlane = GCEffect::m_ucMemorySpacePlane;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	メモリ取得
 *
 *	<parameter>		:	size_t stAllocateBlock;	:取得メモリサイズ
 *
 *	<return>		:	NULL:取得失敗
 *						NULL以外:取得したメモリへのポインタ
 *
 *	<description>	:	オブジェクトで使用するメモリを確保する。
 *
 */
#ifdef ENABLE_EXCEPTION
void *GCEffect::operator new( size_t stAllocateBlock ) throw()
#else
void *GCEffect::operator new( size_t stAllocateBlock )
#endif
{
	unsigned char ucType,ucPlane;
	GCWGetScreen()->GetMemorySpace( &ucType, &ucPlane );
    return GMMemoryAlloc( ucType, ucPlane, stAllocateBlock );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	メモリ解放
 *
 *	<parameter>		:	void *pvMem;	:解放するメモリ
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトで使用したメモリを解放する。
 *
 */
void GCEffect::operator delete( void *pvMem )
{
	unsigned char ucType,ucPlane;
	GCWGetScreen()->GetMemorySpace( &ucType, &ucPlane );
    GMMemoryFree( ucType, ucPlane, pvMem );
}


/*
 *	<histroy>		:  1.00     Y.Myoi     関数作成		2005/01/21
 *
 *	<summary>		:	生成処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE	:生成失敗
 *						TRUE	:生成成功
 *
 *	<description>	:	オブジェクトの生成処理を行う。
 *						GCControlのオブジェクト生成処理では、親クラス
 *						の処理を実施後GM_CB_ONCREATEのコールバックを実施。
 *
 */
short GCEffect::Create()
{
	return TRUE;
}
/*
 *	<histroy>		:  1.00     Y.Myoi     関数作成		2005/01/21
 *
 *	<summary>		:	削除処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの削除処理を行う。
 *						GCControlのオブジェクト削除処理では、
 *						GM_CB_ONDELETEのコールバックを実施。
 */
void GCEffect::Delete()
{
}
/*
 *	<histroy>		:  1.00     Y.Myoi     関数作成		2005/01/21
 *
 *	<summary>		:	フレームアニメーション描画前処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE:処理失敗
 *						FALSE:処理成功
 *
 *	<description>	:	フレームアニメーションの対象となるコントロールの描画処理の前に
 *						必要な処理を行う。
 *
 */
short GCEffect::BeforePaint( GCWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest )
{
	return TRUE;
}
/*
 *	<histroy>		:  1.00     Y.Myoi     関数作成		2005/01/21
 *
 *	<summary>		:	フレームアニメーション描画後処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE:処理失敗
 *						FALSE:処理成功
 *
 *	<description>	:	フレームアニメーションの対象となるコントロールの描画処理の後に
 *						必要な処理を行う。
 *
 */
short GCEffect::AfterPaint( GCWDC *pDC, GBitBltSrc *gbSrc, GBitBltDest *gbDest )
{
	return TRUE;
}
