#include "gcspie.hpp"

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
 *						オブジェクトの種類の設定および扇形図形の
 *						各メンバ変数の初期化を行う。
 */
GCSPie::GCSPie()
{
	m_usType = GSPIE;

	m_nStartAngle = 0;
	m_nEndAngle = 0;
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
GCSPie::~GCSPie()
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
 *						GCSPieでは無処理である。
 *						
 *						汎用イベントの振分処理は、
 *						GCDefMsg( message, method )
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassMP( GCSPie )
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
 *						GCSPieでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GCDefCBMsg( message, id, method )
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassCBMP( GCSPie )
GCEndClassCBMP();

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	扇形開始角度、終了角度設定
 *
 *	<parameter>		:	(i)short nStartAngle;	:開始角度
 *						(i)short nEndAngle;		:終了角度
 *
 *	<return>		:	なし
 *
 *	<description>	:	扇形図形の開始角度と終了角度を設定する。
 *
 *	<exception>		:	範囲外の指定角度を設定した場合:
 *						円弧／扇形角度異常(エラーコードGERROR_BAD_ARC_ANGLE)
 *						戻り値なし
 */
void GCSPie::SetAngle( short nStartAngle, short nEndAngle )
{
#ifdef CHECK_ARC_ANGLE
	if (nStartAngle < 0 || nEndAngle < 0) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_ARC_ANGLE);
		GDSetGlobalError (GERROR_BAD_ARC_ANGLE);
		return;
	}
#endif

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( ( m_nStartAngle == nStartAngle ) &&
		(m_nEndAngle == nEndAngle) ){
		return;
	}
#endif
	m_nStartAngle = nStartAngle;
	m_nEndAngle = nEndAngle;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	扇形開始角度、終了角度取得
 *
 *	<parameter>		:	(o)short *nStartAngle;	:開始角度
 *						(o)short *nEndAngle;		:終了角度
 *
 *	<return>		:	なし
 *
 *	<description>	:	扇形図形の開始角度と終了角度を取得する。
 *
 *	<exception>		:	nStartAngleがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						nEndAngleがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCSPie::GetAngle( short *nStartAngle, short *nEndAngle )
{
#ifdef CHECK_PARAMETER
	if (nStartAngle == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifdef CHECK_PARAMETER
	if (nEndAngle == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	*nStartAngle = m_nStartAngle;
	*nEndAngle = m_nEndAngle;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GSPieProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGCSPieオブジェクトの設定とし
 *						て取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						GSPieProperty*にキャストしている。
 *						GSPieProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCSPie::ImportProperty( const GBaseWindowProperty *pImport )
{
	GSPieProperty *pProperty;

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

	/* GSPiePropertyにキャスト */
	pProperty = (GSPieProperty*)pImport;

	m_nStartAngle	= (short)(pProperty->nStartAngle*10);	/* 開始角度 */
	m_nEndAngle		=(short)( pProperty->nEndAngle*10);		/* 終了角度 */

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の排出(使用禁止)
 *
 *	<parameter>		:	(o)GBaseWindowProperty *pExport;
 *											:プロパティ構造体へのポインタ
 *											 GSPieProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCSPieオブジェクトの設定をプロパティ構造体に
 *						排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGSPieProperty*にキャストしている。
 *						引数にはGSPieProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCSPie::ExportProperty( GBaseWindowProperty *pExport )
{	
	GSPieProperty *pProperty;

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

	/* GSPiePropertyにキャスト */
	pProperty = (GSPieProperty*)pExport;

	pProperty->nStartAngle = (short)(m_nStartAngle/10);	/* 開始角度 */
	pProperty->nEndAngle = (short)(m_nEndAngle/10);		/* 終了角度 */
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
 *	<description>	:	GCSPieオブジェクトのクライアント領域の描画処理を行う。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCSPie::OnDraw( GCWDC *pDC )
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

	/* 扇形描画 */
	GDDrawPie( hDraw, &grClient, m_nStartAngle, m_nEndAngle );
}
