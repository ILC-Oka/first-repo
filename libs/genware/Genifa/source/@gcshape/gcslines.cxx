#include "gcslines.hpp"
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
 *						オブジェクトの種類の設定および連続直線図形の
 *						各メンバ変数の初期化を行う。
 */
GCSLines::GCSLines()
{
	m_usType = GSLINES;
	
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
GCSLines::~GCSLines()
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
 *	<parameter>		:	(i)unsigned short usMessage;	イベントメッセージ
 *						(i)long lLParam;		付加情報下位
 *						(i)long lUParam;		付加情報上位
 *
 *	<return>		:	-1:		対応するイベントが存在しない。
 *						0以上:	イベントに依存
 *
 *	<description>	:	外部からのイベントメッセージの振り分けを行い、
 *						対応関数の呼び出しを行っている。
 *						GCSLinesでは無処理である。
 *						
 *						汎用イベントの振分処理は、
 *						GCDefMsg( message, method )
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassMP( GCSLines )
GCInheritMP( GCLineShape )

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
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
 *						GSLineでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GCDefCBMsg( message, id, method )
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassCBMP( GCSLines )
GCEndClassCBMP();

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	連続直線設定
 *
 *	<parameter>		:	(i)GPoly *pPoly;	多角形へのポインタ
 *
 *	<return>		:	FALSE:	設定失敗
 *						TRUE:	設定成功
 *
 *	<description>	:	連続直線データを設定する。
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
short GCSLines::SetPoly( GPoly *pPoly )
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
//		free( m_gpPoly.pgptPoints );
		GMMemoryFree( m_ucMemorySpaceType, m_ucMemorySpacePlane, m_gpPoly.pgptPoints );
		m_gpPoly.pgptPoints = NULL;
	}

	/* 多角形データ設定 */
	m_gpPoly = *pPoly;
	m_gpPoly.pgptPoints = pPoint;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, TRUE );

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	連続直線取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	多角形構造体へのポインタ
 *
 *	<description>	:	連続直線データを取得する。
 */
GPoly* GCSLines::GetPoly()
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
 *											 GSLinesProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGCSPolyオブジェクトの設定とし
 *						て取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						GSLinesProperty*にキャストしている。
 *						GSLinesProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCSLines::ImportProperty( const GBaseWindowProperty *pImport )
{
	GSLinesProperty *pProperty;

#ifdef CHECK_PARAMETER
	if (pImport == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	/* 親クラスのImportPropertyを呼び出し、親クラスのメンバを設定 */
	if( GCLineShape::ImportProperty( pImport ) == FALSE )
		return FALSE;

	/* GSPolyPropertyにキャスト */
	pProperty = (GSLinesProperty*)pImport;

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
 *											 GSLinesProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCSPolyオブジェクトの設定をプロパティ構造体に
 *						排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGSLinesProperty*にキャストしている。
 *						引数にはGSLinesProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCSLines::ExportProperty( GBaseWindowProperty *pExport )
{	
	GSLinesProperty *pProperty;

#ifdef CHECK_PARAMETER
	if (pExport == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	/* 親クラスのExportPropertyを呼び出し、親クラスのメンバを取得 */
	GCLineShape::ExportProperty( pExport );

	/* GSPolyPropertyにキャスト */
	pProperty = (GSLinesProperty*)pExport;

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
 *	<description>	:	GCSLinesオブジェクトのクライアント領域の描画処理
 *						を行う。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCSLines::OnDraw( GCWDC *pDC )
{
//	GRect grClient;

#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	HGDRAW hDraw = pDC->GetHGDRAW();

	if( m_gpPoly.nNumPoints == 0 ) return;

	/* クライアント領域取得 */
//	grClient = GetClientRect();

	SetDrawAttribute( pDC );
	GDMoveTo( hDraw, m_gpPoly.pgptPoints[0].nX, m_gpPoly.pgptPoints[0].nY );
	for( short n = 1; n < m_gpPoly.nNumPoints; n++ ){
		GDLineTo( hDraw, m_gpPoly.pgptPoints[n].nX, m_gpPoly.pgptPoints[n].nY );
	}
}

