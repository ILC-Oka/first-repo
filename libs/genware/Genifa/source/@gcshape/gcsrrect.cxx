#include "gcsrrect.hpp"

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
 *						オブジェクトの種類の設定および矩形図形の
 *						各メンバ変数の初期化を行う。
 */
GCSRRect::GCSRRect()
{
	m_usType = GSRRECT;
	m_nRoundX = 0;
	m_nRoundY = 0;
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
GCSRRect::~GCSRRect()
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
 *						GCSRRectでは無処理である。
 *						
 *						汎用イベントの振分処理は、
 *						GCDefMsg( message, method )
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassMP( GCSRRect )
GCInheritMP( GCShape )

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
 *						GCSRRectでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GCDefCBMsg( message, id, method )
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassCBMP( GCSRRect )
GCEndClassCBMP();

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域描画処理
 *
 *	<parameter>		:	(i)GCWDC *pDC:	;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCSRRectオブジェクトのクライアント領域の描画処理を行う。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCSRRect::OnDraw( GCWDC *pDC )
{
	GRect grClient;	/* クライアント領域 */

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

	/* クライアント領域取得 */
	grClient = GetClientRect();

	/* 描画属性設定 */
	SetDrawAttribute( pDC );

	/* 矩形描画 */
	GDDrawRRect( hDraw, &grClient, m_nRoundX, m_nRoundY );
}


/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	角の弧の水平方向半径設定
 *
 *	<parameter>		:	(i)short nRoundX:	;角の弧の水平方向半径
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCSRRectオブジェクトの角の弧の水平方向半径の設定を行う。
 *
 */
void GCSRRect::SetRoundX( short nRoundX )
{
	m_nRoundX = nRoundX;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	角の弧の垂直方向半径設定
 *
 *	<parameter>		:	(i)short nRoundY:	;角の弧の垂直方向半径
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCSRRectオブジェクトの角の弧の垂直方向半径の設定を行う。
 *
 */
void GCSRRect::SetRoundY( short nRoundY )
{
	m_nRoundY = nRoundY;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	角の弧の水平方向半径取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	角の弧の水平方向半径
 *
 *	<description>	:	GCSRRectオブジェクトの角の弧の水平方向半径の取得を行う。
 *
 */
short GCSRRect::GetRoundX()
{
	return m_nRoundX;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	角の弧の垂直方向半径取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	角の弧の垂直方向半径
 *
 *	<description>	:	GCSRRectオブジェクトの角の弧の垂直方向半径の取得を行う。
 *
 */
short GCSRRect::GetRoundY()
{
	return m_nRoundY;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GSRRectProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGCSRRectオブジェクトの設定とし
 *						て取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						GSRRectProperty*にキャストしている。
 *						GSRRectProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCSRRect::ImportProperty( const GBaseWindowProperty *pImport )
{
	GSRRectProperty *pProperty;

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

	/* GSRRectPropertyにキャスト */
	pProperty = (GSRRectProperty*)pImport;
	m_nRoundX = pProperty->nRoundX;
	m_nRoundY = pProperty->nRoundY;

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の排出(使用禁止)
 *
 *	<parameter>		:	(o)GBaseWindowProperty *pExport;
 *											:プロパティ構造体へのポインタ
 *											 GSRRectProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCSRRectオブジェクトの設定をプロパティ構造体に
 *						排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGSRRectProperty*にキャストしている。
 *						引数にはGSRRectProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCSRRect::ExportProperty( GBaseWindowProperty *pExport )
{	
	GSRRectProperty *pProperty;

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

	/* GSRRectPropertyにキャスト */
	pProperty = (GSRRectProperty*)pExport;

	pProperty->nRoundX = m_nRoundX;
	pProperty->nRoundY = m_nRoundY;
}
