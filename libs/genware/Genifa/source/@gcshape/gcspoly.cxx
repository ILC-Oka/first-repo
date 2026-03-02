#include "gcspoly.hpp"
#include "stdlib.h"
#include <gprivate.h>

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	コンストラクタ
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	コンストラクタ
 *						オブジェクトの種類の設定および多角形図形の
 *						各メンバ変数の初期化を行う。
 */
GCSPoly::GCSPoly()
{
	m_usType = GSPOLY;

	GDMZeroClear( &m_gpPoly, sizeof(GPoly) );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	デストラクタ
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	デストラクタ
 */
GCSPoly::~GCSPoly()
{
	if( m_gpPoly.pgptPoints != NULL ){
//		free( m_gpPoly.pgptPoints );
		GMMemoryFree( m_ucMemorySpaceType, m_ucMemorySpacePlane, m_gpPoly.pgptPoints );
	}
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	イベントメッセージプロシージャ
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)unsigned short usMessage;	イベントメッセージ
 *						(i)long lLParam;		付加情報下位
 *						(i)long lUParam;		付加情報上位
 *
 *	<return>		:	-1:		対応するイベントが存在しない。
 *						0以上:	イベントに依存
 *
 *	<description>	:	外部からのイベントメッセージの振り分けを行い、
 *						対応関数の呼び出しを行っている。
 *						GCSPolyでは無処理である。
 *						
 *						汎用イベントの振分処理は、
 *						GCDefMsg( message, method )
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassMP( GCSPoly )
GCInheritMP( GCShape )

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	コールバックイベントメッセージプロシージャ
 *
 *	<parameter>		:	(i)void* pSelf;	:オブジェクト
 *						(i)unsigned short usMessage;	イベントメッセージ
 *						(i)unsigned short usID;	子オブジェクトのID
 *						(i)long lLParam;		付加情報下位
 *						(i)long lUParam;		付加情報上位
 *
 *	<return>		:	-1:		対応するイベントが存在しない。
 *						0以上:	イベントに依存
 *
 *	<description>	:	外部からのコールバックメッセージの振り分けを行
 *						い、対応関数の呼び出しを行っている。
 *						GCSPolyでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GCDefCBMsg( message, id, method )
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassCBMP( GCSPoly )
GCEndClassCBMP();

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	多角形設定
 *
 *	<parameter>		:	(i)GPoly *pPoly;	多角形へのポインタ
 *
 *	<return>		:	FALSE:	設定失敗
 *						TRUE:	設定成功
 *
 *	<description>	:	多角形データを設定する。
 *						頂点データは内部データとしてメモリ確保して保持する。
 *
 *	<exception>		:	pPolyがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *
 *						メモリ確保の戻り値がNULLの場合:
 *						メモリ確保異常(エラーコードGERROR_NO_MEM)
 *						戻り値:-1
 */
short GCSPoly::SetPoly( GPoly *pPoly )
{
	GPoint *pPoint = NULL;
	
#ifdef CHECK_PARAMETER
	if (pPoly == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	/* 頂点データコピー */
//	pPoint = (GPoint*)malloc( pPoly->nNumPoints * sizeof(GPoint) );
	pPoint = (GPoint*)GMMemoryAlloc( m_ucMemorySpaceType, m_ucMemorySpacePlane, pPoly->nNumPoints * sizeof(GPoint) );
#ifdef CHECK_MEM
	if (pPoint == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
		return -1;
	}
#endif
	if( pPoint == NULL ){
		return FALSE;
	}
	memcpy( pPoint, pPoly->pgptPoints, pPoly->nNumPoints * sizeof(GPoint) );

	/* 頂点データ解放処理 */
	if( m_gpPoly.pgptPoints != NULL ){
		//free( m_gpPoly.pgptPoints );
		GMMemoryFree( m_ucMemorySpaceType, m_ucMemorySpacePlane, m_gpPoly.pgptPoints );
		m_gpPoly.pgptPoints = NULL;
	}

	/* 多角形データ設定 */
	m_gpPoly = *pPoly;
	m_gpPoly.pgptPoints = pPoint;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	多角形取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	多角形構造体へのポインタ
 *
 *	<description>	:	多角形データを取得する。
 */
GPoly* GCSPoly::GetPoly()
{
	return &m_gpPoly;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GSPolyProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGCSPolyオブジェクトの設定とし
 *						て取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						GSPolyProperty*にキャストしている。
 *						GSPolyProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCSPoly::ImportProperty( const GBaseWindowProperty *pImport )
{
	GSPolyProperty *pProperty;

#ifdef CHECK_PARAMETER
	if (pImport == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	/* 親クラスのImportPropertyを呼び出し、親クラスのメンバを設定 */
	if( GCShape::ImportProperty( pImport ) == FALSE ){
		return FALSE;
	}

	/* GSPolyPropertyにキャスト */
	pProperty = (GSPolyProperty*)pImport;

	/* 頂点データの設定 */
	if( SetPoly( &pProperty->gpPoly ) == FALSE ){
		return FALSE;
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の排出(使用禁止)
 *
 *	<parameter>		:	(o)GBaseWindowProperty *pExport;
 *											:プロパティ構造体へのポインタ
 *											 GSPolyProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCSPolyオブジェクトの設定をプロパティ構造体に
 *						排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGSPolyProperty*にキャストしている。
 *						引数にはGSPolyProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCSPoly::ExportProperty( GBaseWindowProperty *pExport )
{	
	GSPolyProperty *pProperty;

#ifdef CHECK_PARAMETER
	if (pExport == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	/* 親クラスのExportPropertyを呼び出し、親クラスのメンバを取得 */
	GCShape::ExportProperty( pExport );

	/* GSPolyPropertyにキャスト */
	pProperty = (GSPolyProperty*)pExport;

	pProperty->gpPoly.nNumPoints	= m_gpPoly.nNumPoints;
										/* 多角形の頂点数	*/
	pProperty->gpPoly.pgptPoints	= m_gpPoly.pgptPoints;
										/* 多角形の頂点		*/
	pProperty->gpPoly.grBounds		= m_gpPoly.grBounds;
										/* 多角形の外周矩形	*/
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域描画処理
 *
 *	<parameter>		:	(i)GCWDC *pDC:	;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCSPolyオブジェクトのクライアント領域の描画処理を行う。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCSPoly::OnDraw( GCWDC *pDC )
{
#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	/* 描画ハンドル取得 */
	HGDRAW hDraw = pDC->GetHGDRAW();

	/* 描画属性設定 */
	SetDrawAttribute( pDC );

	/* 多角形描画 */
	GDDrawPoly( hDraw, &m_gpPoly );
}
