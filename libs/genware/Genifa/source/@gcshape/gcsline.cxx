#include "gcsline.hpp"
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
 *						オブジェクトの種類の設定および直線図形の
 *						各メンバ変数の初期化を行う。
 */
GCSLine::GCSLine()
{
	m_usType = GSLINE;

	GDMZeroClear( &m_glLine, sizeof(GLine) );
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
GCSLine::~GCSLine()
{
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
 *						GSLineでは無処理である。
 *						
 *						汎用イベントの振分処理は、
 *						GCDefMsg( message, method )
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassMP( GCSLine )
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
 *						GCSLineでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GCDefCBMsg( message, id, method )
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassCBMP( GCSLine )
GCEndClassCBMP();

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	直線図形始点設定
 *
 *	<parameter>		:	(i)GPoint *pPoint;	:直線図形の始点
 *
 *	<return>		:	なし
 *
 *	<description>	:	直線図形の始点を設定する。
 *
 *	<exception>		:	pPointがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCSLine::SetStartPoint( GPoint *pPoint )
{
	GRect grBounds;

#ifdef CHECK_PARAMETER
	if (pPoint == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( ( m_glLine.nX1 == pPoint->nX ) &&
		( m_glLine.nY1 == pPoint->nY ) ){
		return;
	}
#endif

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );

	/* 始点取得 */
	GPTGetPoint( pPoint, &m_glLine.nX1, &m_glLine.nY1 );

	/* 始点と終点で外周矩形再構築 */
	GRSetRect( &grBounds,	m_glLine.nX1, m_glLine.nY1, 
							m_glLine.nX2, m_glLine.nY2 );

	/* 外周矩形設定 */
	SetBounds( &grBounds );

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	直線図形始点取得
 *
 *	<parameter>		:	(o)GPoint *pPoint;	:直線図形の始点を格納する
 *											 変数へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	直線図形の始点を取得する。
 *
 *	<exception>		:	pPointがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCSLine::GetStartPoint( GPoint *pPoint)
{
#ifdef CHECK_PARAMETER
	if (pPoint == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	GPTSetPoint( pPoint, m_glLine.nX1, m_glLine.nY1 );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	直線図形終点設定
 *
 *	<parameter>		:	(i)GPoint *pPoint;	直線の始点
 *
 *	<return>		:	なし
 *
 *	<description>	:	直線図形の終点を設定する。
 *
 *	<exception>		:	pPointがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCSLine::SetEndPoint( GPoint *pPoint )
{
	GRect grBounds;

#ifdef CHECK_PARAMETER
	if (pPoint == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( ( m_glLine.nX2 == pPoint->nX ) &&
		( m_glLine.nY2 == pPoint->nY ) ){
		return;
	}
#endif

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );

	/* 始点取得 */
	GPTGetPoint( pPoint, &m_glLine.nX2, &m_glLine.nY2 );

	/* 始点と終点で外周矩形再構築 */
	GRSetRect( &grBounds,	m_glLine.nX1, m_glLine.nY1, 
							m_glLine.nX2, m_glLine.nY2 );

	/* 外周矩形設定 */
	SetBounds( &grBounds );

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	直線図形終点取得
 *
 *	<parameter>		:	(o)GPoint *pPoint;	直線図形の終点を格納する
 *											変数へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	直線図形の終点を取得する。
 *
 *	<exception>		:	pPointがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCSLine::GetEndPoint(GPoint *pPoint)
{
#ifdef CHECK_PARAMETER
	if (pPoint == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	GPTSetPoint( pPoint, m_glLine.nX2, m_glLine.nY2 );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GSLineProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGCSLineオブジェクトの設定とし
 *						て取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						GSLineProperty*にキャストしている。
 *						GSLineProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCSLine::ImportProperty( const GBaseWindowProperty *pImport )
{
	GSLineProperty *pProperty;

#ifdef CHECK_PARAMETER
	if (pImport == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	/* 親クラスのImportPropertyを呼び出し、親クラスのメンバを設定 */
	if( GCLineShape::ImportProperty( pImport ) == FALSE ){
		return FALSE;
	}

	/* GSLinePropertyにキャスト */
	pProperty = (GSLineProperty*)pImport;

	m_glLine = pProperty->glLine;	/* 直線 */

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の排出(使用禁止)
 *
 *	<parameter>		:	(o)GBaseWindowProperty *pExport;
 *											:プロパティ構造体へのポインタ
 *											 GSLineProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCSLineオブジェクトの設定をプロパティ構造体に
 *						排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGSLineProperty*にキャストしている。
 *						引数にはGSLineProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCSLine::ExportProperty( GBaseWindowProperty *pExport )
{	
	GSLineProperty *pProperty;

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

	/* GSLinePropertyにキャスト */
	pProperty = (GSLineProperty*)pExport;

	pProperty->glLine = m_glLine;	/* 直線 */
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
 *	<description>	:	GCSLineオブジェクトのクライアント領域の描画処理を行う。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCSLine::OnDraw( GCWDC *pDC )
{
	GRect grClient;
	HGDRAW hDraw;
#if		(_USE_MULTI_COORDINATE_ != 0)
	short nX1,nX2,nY1,nY2;
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	/* 描画ハンドル取得 */
	hDraw = pDC->GetHGDRAW();

	/* クライアント領域取得 */
	GetClientRect( &grClient);

	/* 描画属性設定 */
	SetDrawAttribute( pDC );
	
#if		(_USE_MULTI_COORDINATE_ != 0)

	if( m_glLine.nX1 < m_glLine.nX2 ){
		nX1 = grClient.nXmin;	
		nX2 = grClient.nXmax;	
	}
	else{
		nX1 = grClient.nXmax;	
		nX2 = grClient.nXmin;	
	}

	if( m_glLine.nY1 < m_glLine.nY2 ){
		nY1 = grClient.nYmin;	
		nY2 = grClient.nYmax;	
	}
	else{
		nY1 = grClient.nYmax;	
		nY2 = grClient.nYmin;	
	}

	GDMoveTo( hDraw, nX1, nY1 );
	GDLineTo(  hDraw, nX2, nY2 );
#else
	/* ペン位置を始点に移動 */
	GDMoveTo( hDraw, (short)(m_glLine.nX1 - GetXPosition()), (short)(m_glLine.nY1 - GetYPosition()) );
	/* 終点にむけて描画 */
	GDLineTo( hDraw, (short)(m_glLine.nX2 - GetXPosition()), (short)(m_glLine.nY2 - GetYPosition()) );

#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

}

/*
 *	<histroy>		:  1.00    Y.Myoi      関数作成		（2005/02/04)
 *
 *	<summary>		:	親オブジェクト内での相対位置を設定
 *
 *	<parameter>		:	(i)GRect *pBounds;	:設定する外周矩形
 *
 *	<return>		:	なし
 *
 *	<description>	:	親オブジェクト内でのオブジェクトの相対位置を設定する。
 *
 *	<exception>		:	pBoundsがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCSLine::SetBounds( GRect *pBounds )
{

#ifdef CHECK_PARAMETER
	if (pBounds == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	m_nX = pBounds->nXmin;
	m_nY = pBounds->nYmin;
	m_nWidth = (short)min( 32767, pBounds->nXmax - pBounds->nXmin + 1);
	m_nHeight = (short)min( 32767, pBounds->nYmax - pBounds->nYmin + 1);

	if( m_glLine.nX1 < m_glLine.nX2 ){
		m_glLine.nX1 = pBounds->nXmin;
		m_glLine.nX2 = pBounds->nXmax;
	}
	else{
		m_glLine.nX1 = pBounds->nXmax;
		m_glLine.nX2 = pBounds->nXmin;
	}

	if( m_glLine.nY1 < m_glLine.nY2 ){
		m_glLine.nY1 = pBounds->nYmin;
		m_glLine.nY2 = pBounds->nYmax;
	}
	else{
		m_glLine.nY1 = pBounds->nYmax;
		m_glLine.nY2 = pBounds->nYmin;
	}
}
