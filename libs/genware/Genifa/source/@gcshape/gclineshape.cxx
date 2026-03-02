#include "gclineshape.hpp"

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
 *						オブジェクトの種類の設定および線図形の各メンバ
 *						変数の初期化を行う。
 */
GCLineShape::GCLineShape()
{
	m_usType = GLINESHAPE;

#if		(_USE_OUTPUT_SELECT_ != 0)
	m_usOutputSelect = 0x0000;		/* 出力先選択		*/
#endif/*((_USE_OUTPUT_SELECT_ != 0)*/

	/* 線色、線種 、線幅初期化 */
	m_gcPenColor = 0;
	m_usPenDash = 0;
	m_usPenSize = 1;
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
GCLineShape::~GCLineShape()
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
 *						GCLineShapeでは、無処理となる。
 *						
 *						汎用イベントの振分処理は、
 *						GCDefMsg( message, method )
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassMP( GCLineShape )
GCInheritMP( GCBaseWindow )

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
 *						GCLineShapeでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GCDefCBMsg( message, id, method )
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassCBMP( GCLineShape )
GCEndClassCBMP();

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	線色設定
 *
 *	<parameter>		:	(i)GColor gcColor;	:線色
 *
 *	<return>		:	なし
 *
 *	<description>	:	線図形の線色を設定する。
 *						設定後、線図形の領域を再描画領域として登録する。
 */
void GCLineShape::SetPenColor( GColor gcColor )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_gcPenColor == gcColor ){
		return;
	}
#endif
	m_gcPenColor = gcColor;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	線色取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	線色
 *
 *	<description>	:	線図形の線色を取得する。
 */
GColor GCLineShape::GetPenColor()
{
	return m_gcPenColor;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	線種設定
 *
 *	<parameter>		:	(i)unsigned short usPenDash;	線種
 *
 *	<return>		:	なし
 *
 *	<description>	:	線図形の線種を設定する。
 *						usPenDashは以下の値のいずれかを設定する。
 *							0:		実線
 *							1-8:	線種
 *						範囲外の値を設定した場合は、設定値の強制変更はしない。
 *						設定後、線図形の領域を再描画領域として登録する。
 */
void GCLineShape::SetPenDash( unsigned short usPenDash )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_usPenDash == usPenDash ){
		return;
	}
#endif
	m_usPenDash = usPenDash;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	線種取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	0:		実線
 *						1-8:	線種
 *
 *	<description>	:	線図形の線種を取得する。
 */
unsigned short GCLineShape::GetPenDash()
{
	return m_usPenDash;
}
	
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	線幅設定
 *
 *	<parameter>		:	(i)unsigned short usPenSize;	線の太さ
 *
 *	<return>		:	なし
 *
 *	<description>	:	線図形の線幅を設定する。
 *						設定後、線図形の領域を再描画領域として登録する。
 */
void GCLineShape::SetPenSize( unsigned short usPenSize )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_usPenSize == usPenSize ){
		return;
	}
#endif
	m_usPenSize = usPenSize;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	線幅取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	線幅
 *
 *	<description>	:	線図形の線幅を取得する。
 */
unsigned short GCLineShape::GetPenSize()
{
	return m_usPenSize;
}

/*		
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GLineShapeProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGCLineShapeオブジェクトの設定とし
 *						て取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						GLineShapeProperty*にキャストしている。
 *						GLineShapeProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *
 *　<hostory>		:	作成/改定日	 担当者	改定内容
 *						2007/01/17	  孫諾	Ver.1.64.000 - 関数改造
 */
short GCLineShape::ImportProperty( const GBaseWindowProperty *pImport )
{
	GLineShapeProperty *pProperty;

#ifdef CHECK_PARAMETER
	if ( pImport == NULL ) {
		int nCondition = 1;
		GABORTERROR ( nCondition, GERROR_BAD_PARAMETER );
		GDSetGlobalError ( GERROR_BAD_PARAMETER );
		return FALSE;
	}
#endif

	/* 親クラスのImportPropertyを呼び出し、親クラスのメンバを設定 */
	if( GCBaseWindow::ImportProperty( pImport ) == FALSE ){
		return FALSE;
	}

	/* GLineShapePropertyにキャスト */
	pProperty = ( GLineShapeProperty* )pImport;

	/* コントロール特有なプロパティをインポートする			*/
#if		(_USE_OUTPUT_SELECT_ != 0)
	m_usOutputSelect = pProperty->usOutputSelect;
											/* 出力先選択	*/
#endif/*((_USE_OUTPUT_SELECT_ != 0)*/
	m_gcPenColor = pProperty->gcPenColor;	/* 線色			*/
	m_usPenDash  = pProperty->usPenDash;	/* 線種			*/
	m_usPenSize  = pProperty->usPenSize;	/* 線幅			*/

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の排出(使用禁止)
 *
 *	<parameter>		:	(o)GBaseWindowProperty *pExport;
 *											:プロパティ構造体へのポインタ
 *											 GLineShapeProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCLineShapeオブジェクトの設定をプロパティ構造体に
 *						排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGLineShapeProperty*にキャストしている。
 *						引数にはGLineShapeProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCLineShape::ExportProperty( GBaseWindowProperty *pExport )
{	
	GLineShapeProperty *pProperty;

#ifdef CHECK_PARAMETER
	if (pExport == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	/* 親クラスのExportPropertyを呼び出し、親クラスのメンバを取得 */
	GCBaseWindow::ExportProperty( pExport );

	/* GLineShapePropertyにキャスト */
	pProperty = (GLineShapeProperty*)pExport;

	pProperty->gcPenColor = m_gcPenColor;	/* 線色 */
	pProperty->usPenDash = m_usPenDash;		/* 線種 */
	pProperty->usPenSize = m_usPenSize;		/* 線幅 */
}


/*
 *	<summary>		:	描画処理
 *
 *	<parameter>		:	(i)GWDC *pDC;		:描画コンテキスト
 *						
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのGM_PAINTメッセージに対する描画処理を
 *						行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *
 *　<hostory>		:	作成/改定日	 担当者		改定内容
 *						2007/01/17	  孫諾		Ver.1.64.000 - 新規作成
 *							
 *
 */
void GCLineShape::Paint( GCWDC *pDC )
{
#if		(_USE_OUTPUT_SELECT_ != 0)
	HGDRAW			hDraw;
	unsigned short	usOutput	=0;
	GCScreen		*pScreen	= NULL;		/* スクリーンオブジェクト	*/
	short			nOutput		= 0;		/* ループカウンタ			*/
	unsigned short	usBit		= 0;		/* ビット操作用ワーク		*/
	short			nOutputBak	= 0;		/* */
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

#ifdef	CHECK_PARAMETER
	/* 引数チェック			*/
	if( pDC == NULL ) {
		int	nCondition = 1;
		GABORTERROR( nCondition, GERROR_BAD_PARAMETER );
		GDSetGlobalError( GERROR_BAD_PARAMETER );
		return;
	}
#endif/*CHECK_PARAMETER*/

#if		(_USE_OUTPUT_SELECT_ == 0)
	/* 描画実行					*/
	GCBaseWindow::Paint( pDC );
#else /*(_USE_OUTPUT_SELECT_ == 0)*/
	pScreen = GCWGetScreen();

	/* 現在選択されているフレームバッファの出力先ビットを取得	*/
	hDraw = pDC->GetHGDRAW();	/* 描画ハンドル取得	*/
	usBit = 0x0001;
	for( nOutput = 0; nOutput< 16; nOutput++ ) {
		if( pScreen->usUniqueOutput & usBit ) {

			/* 描画先フレームバッファを変更する	*/
			nOutputBak = GDGetCurrentFrameBuffer( hDraw );
			GDSelectFrameBuffer( hDraw, nOutput );

			usOutput = ( 0x0001 << GDGetCurrentFrameBuffer( hDraw ) );

			/* 出力先選択ビットがONしていれば描画実行	*/
			if( m_usOutputSelect & usOutput ) {

				GCBaseWindow::Paint( pDC );
			}

			/* 描画先フレームバッファを元に戻す	*/
			GDSelectFrameBuffer( hDraw, nOutputBak );
		}
		usBit <<= 1;
	}

#endif/*(_USE_OUTPUT_SELECT_ == 0)*/
}


/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	線図形の描画属性設定
 *
 *	<parameter>		:	(i/o) GCWDC *pDC;	:描画ハンドル
 *
 *	<return>		:	なし
 *
 *	<description>	:	線図形の描画属性を設定する。
 *						設定する描画属性は線色、線幅、線種である。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCLineShape::SetDrawAttribute(  GCWDC *pDC )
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

	/* 設定 */
	GDSetPenColor( hDraw, m_gcPenColor );				/* 線色 */
	GDSetPenDash( hDraw, m_usPenDash );					/* 線種 */
	GDSetPenSize( hDraw, m_usPenSize, m_usPenSize );	/* 線幅 */
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域再描画領域登録
 *
 *	<parameter>		:	(i)GRect *pRefreshRect;	:再描画を行う領域
 *													(クライアント座標)
 *						(i)short nErase;		:背景描画有無(将来拡張用)
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント座標での再描画領域を
 *						登録する。nEraseにより背景の再描画の有無を選択
 *						する。
 *
 *	<exception>		:	pRefreshRectがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCLineShape::AddRefreshRect(	GRect *pRefreshRect, 
									short fErase )
{
	GRect grRefresh;

//#ifdef CHECK_PARAMETER
//	if (pRefreshRect == NULL) {
//		int nCondition = 1;
//		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
//		GDSetGlobalError (GERROR_BAD_PARAMETER);
//		return;
//	}
//#endif

	if( pRefreshRect == NULL ){
		grRefresh = GetClientRect();
		if( m_usPenSize > 1 ){
			GRResizeRect( &grRefresh, (short)(m_usPenSize - 1), (short)(m_usPenSize - 1) );
		}
		GCBaseWindow::AddRefreshRect( &grRefresh, fErase );
	}else{
		GCBaseWindow::AddRefreshRect( pRefreshRect, fErase );
	}
}

#if		(_USE_OUTPUT_SELECT_ != 0)
/*
 *	<summary>		:	図形の出力先指定を変更する
 *
 *	<parameter>		:	(i)short nOutpuｔ;		:出力先指定(0～15)
 *					(i)short nEnable;		:出力選択
 *									TRUE :Enable
 *									FALSE:Disable
 *
 *	<return>		:	出力先指定に成功した場合はTRUE、失敗した場合はFALSEが返る。
 *						失敗の原因は以下の通り。
 *						1).	出力先指定nOutputが不正な値
 *
 *	<description>	:	図形に対して出力先指定を変更（設定）する。
 *						出力先指定nOutputは、GResource.hに定義される出力先定義
 *						を指定する。
 *						出力選択nEnableは、nOutputで指定される出力先に対して
 *						該当図形を出力するか否かを指定する。TRUEの場合は出力
 *						イネーブルで、FALSEの場合はディゼーブルとなる。
 *
 *						上記設定結果は図形オブジェクト内（GLineShape構造体）
 *						のm_usOutputSelectに反映される。
 *
 *	<hostory>	:	作成/改定日	担当者	改定内容
 *					2005.12.05	原		Ver.1.62.000 - 新規作成
 *
 */
short GCLineShape::SetOutputSelect(short nOutput, short nEnable)
{
	unsigned short	usLastValue;

#ifdef	CHECK_PARAMETER
	/* 引数チェック		*/
	if( nOutput < 0 || nOutput >= 16 ) {
		int	nCondition = 1;
		GABORTERROR( nCondition, GERROR_BAD_PARAMETER );
		GDSetGlobalError( GERROR_BAD_PARAMETER );
		return FALSE;
	}
#endif/*CHECK_PARAMETER*/

	/* 設定前の値を保持			*/
	usLastValue = m_usOutputSelect;

	if( nEnable ) {
		/* イネーブルの場合		*/
		m_usOutputSelect |= ( 0x0001 << nOutput );				/* 該当ビットをONする	*/
	}
	else {
		/* ディゼーブルの場合	*/
		m_usOutputSelect &= ( 0xFFFF^( 0x0001 << nOutput ) );	/* 該当ビットをOFFする	*/
	}

	/* 設定が変更になっていれば再描画準備	*/
	if( usLastValue != m_usOutputSelect ) {
		AddRefreshRect( NULL, GW_REFRESH_BGERASE );
	}

	return TRUE;
}
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/


#ifdef _ENABLE_MOUSEMOVE_
/*		
 *
 *	<summary>		:	ポインティングデバイス移動処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;			:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するポインティングデバイス移動
 *						処理を行う。クライアント領域に対するポインティング
 *						デバイス移動処理が呼ばれる。
 *
 *	<hostory>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成	
 */
long GCLineShape::MouseMove( long ulStatus, GPoint gptPoint )
{
	return OnMouseMove( ulStatus, gptPoint );
}

/*	
 *
 *	<summary>		:	ポインティングデバイスクライアント領域移動処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;			:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント領域に対するポインティング
 *						デバイス移動処理を行う。
 *
 *	<hostory>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成	
 */
long GCLineShape::OnMouseMove( long ulStatus, GPoint gptPoint )
{
	return TRUE;
}

/*	
 *
 *	<summary>		:	ポインティングデバイス非クライアント領域移動処理
 *
 *	<parameter>		:	(i)long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの非クライアント領域に対するポインティング
 *						デバイス移動処理を行う。
 *
 *	<hostory>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成	
 */
long GCLineShape::OnNcMouseMove( long ulStatus, GPoint gptPoint )
{
	return TRUE;
}
#endif /* _ENABLE_MOUSEMOVE_ */
