#include "gcprogressbar.hpp"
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
 *						オブジェクトの種類の設定およびボタンコントロールの
 *						各メンバ変数の初期化を行う。
 */
GCProgressBar::GCProgressBar()
{
	m_usType = GPROGRESSBAR;

	GDMZeroClear( &m_gdBackGroundDesign, sizeof(GDesign) );
	GDMZeroClear( &m_gdBarDesign, sizeof(GDesign) );
	
	m_ucDirection = GPROG_DIR_LEFT2RIGHT;
	m_lMin = GPROG_DEFAULT_MIN;
	m_lMax = GPROG_DEFAULT_MAX;

	m_lValue = 0;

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
GCProgressBar::~GCProgressBar()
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
 *						GCProgressBarでは、無処理である。
 *						
 *						汎用イベントの振分処理は、
 *						GCDefMsg( message, method )
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassMP( GCProgressBar )
GCInheritMP( GCControl )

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
 *						GCProgressBarでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GCDefCBMsg( message, id, method )
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassCBMP( GCProgressBar )
GCEndClassCBMP();

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	背景デザイン設定
 *
 *	<parameter>		:	(i)GDesign* pDesign;	:デザインへのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	プログレスバー背景のデザインを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pDesignがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCProgressBar::SetBackGroundDesign( GDesign *pDesign )
{
#ifdef CHECK_PARAMETER
	if (pDesign == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	// 2004.08.04 mod by ILC GEN2ALL-37 >>
	// 引数のアドレスが内部変数のアドレスと一致するか確認
	if( &m_gdBackGroundDesign != pDesign ){
	// 2004.08.04 mod by ILC GEN2ALL-37 <<
	if( ( m_gdBackGroundDesign.gbBrush.nFillPattern == pDesign->gbBrush.nFillPattern) &&
		( m_gdBackGroundDesign.gbBrush.gcForeColor == pDesign->gbBrush.gcForeColor) &&
		( m_gdBackGroundDesign.gbBrush.gcBackColor == pDesign->gbBrush.gcBackColor) &&
		( m_gdBackGroundDesign.usImageID == pDesign->usImageID) ){
		return;
	}
	// 2004.08.04 mod by ILC GEN2ALL-37 >>
	}
	// 2004.08.04 mod by ILC GEN2ALL-37 <<
#endif

	m_gdBackGroundDesign = *pDesign;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, CheckBGEraseStatus() );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	背景デザイン取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	デザインへのポインタ
 *
 *	<description>	:	プログレスバー背景のデザインを取得する。
 */
GDesign* GCProgressBar::GetBackGroundDesign()
{
	return &m_gdBackGroundDesign;
}	

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	バーデザイン設定
 *
 *	<parameter>		:	(i)GDesign* pDesign;	:デザインへのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	プログレスバーのデザインを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pDesignがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCProgressBar::SetBarDesign( GDesign *pDesign )
{
#ifdef CHECK_PARAMETER
	if (pDesign == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	// 2004.08.04 mod by ILC GEN2ALL-37 >>
	// 引数のアドレスが内部変数のアドレスと一致するか確認
	if( &m_gdBackGroundDesign != pDesign ){
	// 2004.08.04 mod by ILC GEN2ALL-37 <<
	if( ( m_gdBarDesign.gbBrush.nFillPattern == pDesign->gbBrush.nFillPattern) &&
		( m_gdBarDesign.gbBrush.gcForeColor == pDesign->gbBrush.gcForeColor) &&
		( m_gdBarDesign.gbBrush.gcBackColor == pDesign->gbBrush.gcBackColor) &&
		( m_gdBarDesign.usImageID == pDesign->usImageID) ){
		return;
	}
	// 2004.08.04 mod by ILC GEN2ALL-37 >>
	}
	// 2004.08.04 mod by ILC GEN2ALL-37 <<
#endif
	m_gdBarDesign = *pDesign;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, CheckBGEraseStatus() );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	バーデザイン取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	デザインへのポインタ
 *
 *	<description>	:	プログレスバーのデザインを取得する。
 */
GDesign* GCProgressBar::GetBarDesign()
{
	return &m_gdBarDesign;
}
	
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	塗潰し方向設定
 *
 *	<parameter>		:	(i)unsigned char ucDirection;	:塗潰し方向
 *
 *	<return>		:	なし
 *
 *	<description>	:	プログレスバーの塗潰し方向を設定する。
 *						ucDirectionは以下のいずれかを設定する。
 *							GPROG_DIR_LEFT2RIGHT:	左->右
 *							GPROG_DIR_RIGHT2LEFT:	右->左
 *							GPROG_DIR_TOP2BOTTOM:	上->下
 *							GPROG_DIR_BOTTOM2TOP:	下->上
 *						範囲外の値を設定した場合は、設定値の強制変更はしない。
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCProgressBar::SetDirection( unsigned char ucDirection )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_ucDirection == ucDirection ){
		return;
	}
#endif
	m_ucDirection = ucDirection;
	
	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, CheckBGEraseStatus() );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	塗潰し方向取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	GPROG_DIR_LEFT2RIGHT:	左->右
 *						GPROG_DIR_RIGHT2LEFT:	右->左
 *						GPROG_DIR_TOP2BOTTOM:	上->下
 *						GPROG_DIR_BOTTOM2TOP:	下->上
 *						上記以外:不正な表示設定
 *
 *	<description>	:	塗潰し方向設定を取得する。
 */
unsigned char GCProgressBar::GetDirection()
{
	return m_ucDirection;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プログレスバー範囲設定
 *
 *	<parameter>		:	(i)short lMin;	:最小値
 *						(i)short lMax;	:最大値
 *
 *	<return>		:	なし
 *
 *	<description>	:	プログレスバーの範囲を設定する。
 *						最小値と最大値の設定が逆転している場合は、入れ替える。
 */
void GCProgressBar::SetRange( short nMin, short nMax )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_lMin == min( nMin, nMax) && m_lMax == max( nMin, nMax) ){
		return;
	}
#endif
	m_lMin = min( nMin, nMax);	/* 最小値 */
	m_lMax = max( nMin, nMax);	/* 最大値 */
	
	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, CheckBGEraseStatus() );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プログレスバー範囲取得
 *
 *	<parameter>		:	(o)short *lMin;	:最小値格納変数へのポインタ
 *						(o)short *lMax;	:最大値格納変数へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	プログレスバーの範囲を取得する。
 *
 *	<exception>		:	pMinがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pMaxがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCProgressBar::GetRange( short *pMin, short *pMax )
{
	*pMin = (short)m_lMin;	/* 最小値 */
	*pMax = (short)m_lMax; /* 最大値 */
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GProgressBarProperty*をキャスト
 *											 して渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGCProgressBarオブジェクトの設定とし
 *						て取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGProgressBarProperty*にキャストしている。
 *						引数にはGProgressBarProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCProgressBar::ImportProperty( const GBaseWindowProperty *pImport )
{
	GProgressBarProperty *pProperty;

#ifdef CHECK_PARAMETER
	if (pImport == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	/* 親クラスのImportPropertyを呼び出し、親クラスのメンバを設定 */
	if( GCControl::ImportProperty( pImport ) == FALSE )
		return FALSE;

	/* GProgressBarPropertyにキャスト */
	pProperty = (GProgressBarProperty*)pImport;

	/* 各種デザイン */
	memcpy( &m_gdBackGroundDesign, &pProperty->gdBackGroundDesign, 
														sizeof(GDesign) );
	memcpy( &m_gdBarDesign, &pProperty->gdBarDesign, sizeof(GDesign) );

	m_ucDirection = pProperty->ucDirection;				/* 塗潰し方向 */
	m_lMin = min( pProperty->nMin,pProperty->nMax ) ;	/* 最小値	  */
	m_lMax = max( pProperty->nMin,pProperty->nMax ) ;	/* 最大値     */

	/* 現在値を範囲内に収める */
	SetValue( (short)m_lValue );

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の排出(使用禁止)
 *
 *	<parameter>		:	(o)GBaseWindowProperty *pExport;
 *											:プロパティ構造体へのポインタ
 *											 GProgressBarProperty*をキャスト
 *											 して渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCProgressBarオブジェクトの設定をプロパティ構造体
 *						に排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGProgressBarProperty*にキャストしている。
 *						引数にはGProgressBarProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCProgressBar::ExportProperty( GBaseWindowProperty *pExport )
{	
	GProgressBarProperty *pProperty;

#ifdef CHECK_PARAMETER
	if (pExport == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	/* 親クラスのExportPropertyを呼び出し、親クラスのメンバを取得 */
	GCControl::ExportProperty( pExport );

	/* GProgressBarPropertyにキャスト */
	pProperty = (GProgressBarProperty*)pExport;

	/* 各種デザイン */
	memcpy( &pProperty->gdBackGroundDesign, &m_gdBackGroundDesign, 
														sizeof(GDesign) );
	memcpy( &pProperty->gdBarDesign, &m_gdBarDesign, sizeof(GDesign) );

	pProperty->ucDirection = m_ucDirection;	/* 塗潰し方向 */
	pProperty->nMin = (short)m_lMin;				/* 最小値	  */
	pProperty->nMax = (short)m_lMax;				/* 最大値     */
}

/*
 *	<summary>		:	クライアント領域描画処理
 *
 *	<parameter>		:	(i)GCWDC *pDC:	;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCProgressBarオブジェクトのクライアント領域の描画処理
 *						を行う。
 *						なお、塗潰し方向の設定が不正な場合は、プログレスバーの
 *						描画は行わない。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *
 *	<histroy>		:	1.00					関数作成
 *						'05.07.21	K. Hara		最大値と最小値プロパティが同値の場合に
 *												発生するゼロ除算を対策
 *
 */
void GCProgressBar::DrawControl( GCWDC *pDC )
{
	short nLength=0;/* 塗潰しの長さ				*/
	GRect grClient;	/* クライアント矩形 		*/
	GRect grBar;	/* バー矩形					*/
	long lValue;	/* 現在値					*/
	// 浮動小数禁止対応 >>
	long lLength;
	// 浮動小数禁止対応 <<
	long lRange;	/* 最大値と最小値の間隔		*/

#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	/* 描画ハンドル取出 */
	HGDRAW hDraw = pDC->GetHGDRAW();

	/* クライアント領域取得 */
	GetClientRect( &grClient );

	/* 中身表示 */
	/* 背景描画 */
	GDSetPenColor( hDraw, NO_DRAW_COLOR );
	GDSetBrush( hDraw, &m_gdBackGroundDesign.gbBrush );
	GDDrawRect( hDraw, &grClient );

	lRange = m_lMax - m_lMin;
	lValue = min( m_lMax, m_lValue );
	lValue = max( m_lMin, lValue );

	/* 描画するプログレスバーの長さを算出 */
	if( m_ucDirection == GPROG_DIR_LEFT2RIGHT 
				|| m_ucDirection == GPROG_DIR_RIGHT2LEFT )	/* 横方向 */
	// 浮動小数禁止対応 >>
	{
		//nLength = (short)((double)GetWidth()
		//				/( m_lMax - m_lMin )*(lValue - m_lMin));
		lLength = (long)GetWidth();
		if(lRange == 0L) {
			nLength = 0;
		} else {
			nLength = (short)(lLength*(lValue - m_lMin)/lRange);
		}
	}
	// 浮動小数禁止対応 >>
	else if( m_ucDirection == GPROG_DIR_TOP2BOTTOM 
				|| m_ucDirection == GPROG_DIR_BOTTOM2TOP )	/* 縦方向 */
	// 浮動小数禁止対応 >>
	{
		//nLength = (short)((double)GetHeight()
		//				/( m_lMax - m_lMin )*(lValue - m_lMin));
		lLength = (long)GetHeight();
		if(lRange == 0L) {
			nLength = 0;
		} else {
			nLength = (short)(lLength*(lValue - m_lMin)/lRange);
		}
	}
	// 浮動小数禁止対応 <<

	if( nLength != 0 ){	/* 描画領域有り */
		/* 描画 */
		GDSetPenColor( hDraw, NO_DRAW_COLOR );
		GDSetBrush( hDraw, &m_gdBarDesign.gbBrush );
		/* バー矩形設定・描画 */
		switch( m_ucDirection ){
			case GPROG_DIR_LEFT2RIGHT:	/* 左->右 */
				GRSetRect( &grBar, 	grClient.nXmin, 
									grClient.nYmin, 
									(short)min( grClient.nXmin + nLength, 
													grClient.nXmax ),
									grClient.nYmax );
				GDDrawRect( hDraw, &grBar );
				break;
			case GPROG_DIR_RIGHT2LEFT:	/* 右->左 */
				GRSetRect( &grBar,  (short)max( grClient.nXmax - nLength, 
												grClient.nXmin ),
									grClient.nYmin, 
									grClient.nXmax, 
									grClient.nYmax );
				GDDrawRect( hDraw, &grBar );
				break;
			case  GPROG_DIR_TOP2BOTTOM:	/* 上->下 */
				GRSetRect( &grBar,  grClient.nXmin, 
									grClient.nYmin, 
									grClient.nXmax, 
									(short)min( grClient.nYmin + nLength, 
													grClient.nYmax ));
				GDDrawRect( hDraw, &grBar );
				break;
			case GPROG_DIR_BOTTOM2TOP:	/* 下->上 */
				GRSetRect( &grBar,  grClient.nXmin, 
									(short)max( grClient.nYmax - nLength, 
													grClient.nYmin ),
									grClient.nXmax, 
									grClient.nYmax );
				GDDrawRect( hDraw, &grBar );
				break;
		}
	}

}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プログレスバー現在値設定
 *
 *	<parameter>		:	(i)long lValue;	:現在値
 *
 *	<return>		:	なし
 *
 *	<description>	:	プログレスバーの現在値を設定する。
 *						設定可能範囲は、SetRangeで指定する範囲であり、
 *						範囲外の値は、最大値もしくは最小値になる。
 */
void GCProgressBar::SetValue( short nValue )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_lValue == nValue ){
		return;
	}
#endif

	nValue = min( (short)m_lMax, nValue );		/* 最大値との比較 	*/
	nValue = max( (short)m_lMin, nValue );		/* 最小値との比較 	*/
	m_lValue = nValue;					/* 現在値として設定 */

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, CheckBGEraseStatus() );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プログレスバー現在値取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	現在値
 *
 *	<description>	:	プログレスバーの現在値を取得する。
 */
short GCProgressBar::GetValue()
{
	return (short)m_lValue;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	背景描画判定処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	再描画の状態:
 *							GW_REFRESH_BGNOERASE:背景の描画の必要なし
 *							GW_REFRESH_BGERASE:背景の描画の必要あり
 *
 *	<description>	:	背景色の変化から背景の再描画状態を取得する。
 */
short GCProgressBar::CheckBGEraseStatus()
{
	if( m_gdBackGroundDesign.gbBrush.nFillPattern == NO_DRAW ){
		return GW_REFRESH_BGERASE;
	}
	return GW_REFRESH_BGNOERASE;
}
