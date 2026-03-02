#include "gccontrol.hpp"
#include "gcpanel.hpp"
#include <gprivate.h>

/*		
 *
 *	<summary>		:	コンストラクタ
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	コンストラクタ
 *	<hostory>		:	作成/改定日	 担当者	改定内容
 *						2007/01/17	 孫諾	Ver.1.64.000 - 変数m_usOutputSelect初期化
 */
GCControl::GCControl()
{
	m_usType = GCONTROL;
#if		(_USE_OUTPUT_SELECT_ != 0)

	m_usOutputSelect = 0x0000;		/* 出力先選択		*/
#endif/*((_USE_OUTPUT_SELECT_ != 0)*/

	GDMZeroClear( &m_gcbBlink, sizeof(GCaptionBlink) );
	GDMZeroClear( &m_gcsScroll, sizeof(GCaptionScroll) );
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
GCControl::~GCControl()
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
 *						GCControlでは無処理である。
 *						
 *						汎用イベントの振分処理は、
 *						GCDefMsg( message, method )
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassMP( GCControl )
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
 *						GCControlでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GDefCBMsg( message, id, method )
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassCBMP( GCControl )
GCEndClassCBMP();

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	生成処理
 *
 *	<parameter>		:	(i)GCBaseWindow *pParent;	:親オブジェクトへのポインタ
 *
 *	<return>		:	FALSE	:生成失敗
 *						TRUE	:生成成功
 *
 *	<description>	:	オブジェクトの生成処理を行う。
 *						GCControlのオブジェクト生成処理では、親クラス
 *						の処理を実施後GM_CB_ONCREATEのコールバックを実施。
 *
 *	<exception>		:	pParentがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCControl::Create( GCBaseWindow *pParent )
{
//#ifdef CHECK_PARAMETER
//	if (pParent == NULL) {
//		int nCondition = 1;
//		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
//		GDSetGlobalError (GERROR_BAD_PARAMETER);
//		return FALSE;
//	}
//#endif
	if( GCBaseWindow::Create( pParent ) == FALSE ) return FALSE;

	if( m_gcsScroll.gcspProperty.ucScroll != GCSCROLL_SCROLL_DISABLE ){
		StartCaptionScroll();
	}

	if( GetBlinkEnableStatus() == TRUE ){
		((GCPanel*)GetParent())->AddBlinkControl( this );
	}
	return (short)CallBackMessage( GM_CB_ONCREATE, 0, 0 );
}

/*
 *	<histroy>		:  1.00          関数作成		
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
void GCControl::Delete()
{

	if( m_gcsScroll.gcspProperty.ucScroll != GCSCROLL_SCROLL_DISABLE ){
		StopCaptionScroll();
	}

	if( GetBlinkEnableStatus() == TRUE ){
		((GCPanel*)GetParent())->RemoveBlinkControl( this );
	}

	GCBaseWindow::Delete();
	CallBackMessage( GM_CB_ONDELETE, 0, 0 );
	// 停止忘れ回避の為、使用していたタイマを強制的に停止させる
	GEKillTargetTimer( this );
}

/*
 *	<summary>		:	プロパティ値をインポートする
 *
 *	<parameter>		:	(i)GBaseWindowProperty *pProperty;
 *													:プロパティ情報へのポインタ
 *
 *	<return>		:	TRUE(=0以外)	:成功
 *						FALSE(=0)		:失敗(引数不正)
 *
 *	<description>	:	
 *
 *	<histroy>		:	2005.12.06	Ver.1.62.000	原
 *							- 従来はGControlにはImportPropertyメソッドが実装され
 *							ていなかったが、GControlにメンバ変数が追加されたの
 *							で新規に実装を行う。
 *						2007.01.17	Ver.1.64.000	孫諾 C++対応
 *
 */
short GCControl::ImportProperty( const GBaseWindowProperty *pProperty )
{
#if		(_USE_OUTPUT_SELECT_ != 0)
	const GControlProperty *	pControlProperty = NULL;
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

	/* 親クラス(GBaseWindow)のプロパティをインポートする	*/
	if(!GCBaseWindow::ImportProperty(pProperty)) {
		return FALSE;
	}

#if		(_USE_OUTPUT_SELECT_ != 0)
	/* コントロール特有なプロパティをインポートする			*/
	pControlProperty = (const GControlProperty *)pProperty;
	m_usOutputSelect = pControlProperty->usOutputSelect;
													/* 出力先選択	*/
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

	/* gcbBlinkとgcsScrollに関しては派生クラス側でインポート	*/
	/* 処理が実装されるのでここでは実装しない					*/

	return TRUE;
}


/*
 *	<summary>		:	プロパティ値をエクスポートする
 *
 *	<parameter>		:	(i)void *pSelf;				:コントロールオブジェクトへのポインタ
 *						(i)GBaseWindowProperty *pProperty;
 *													:プロパティ情報を格納するポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	
 *
 *	<histroy>		:	2007.01.17	Ver.1.64.000	孫諾
 *						  - 従来はGControlにはExportPropertyメソッドが実装され
 *							ていなかったが、GControlにメンバ変数が追加されたの
 *							で新規に実装を行う。
 *
 */
void GCControl::ExportProperty( GBaseWindowProperty *pProperty )
{
#if		(_USE_OUTPUT_SELECT_ != 0)
	GControlProperty *		pControlProperty = NULL;
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

#ifdef	CHECK_PARAMETER
	if (pProperty == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif/*CHECK_PARAMETER*/
	/* 親クラス(GBaseWindow)のプロパティをエクスポートする	*/
	GCBaseWindow::ExportProperty( pProperty );

#if		(_USE_OUTPUT_SELECT_ != 0)

	/* コントロール特有なプロパティをエクスポートする		*/
	pControlProperty = (GControlProperty *)pProperty;

	/* 出力先選択	*/
	pControlProperty->usOutputSelect = m_usOutputSelect;
													
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

	/* gcbBlinkとgcsScrollに関しては派生クラス側でエクスポート	*/
	/* 処理が実装されるのでここでは実装しない					*/
	return;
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
 *	<description>	:	オブジェクトのクライアント領域の描画処理を行う。
 *						GCControlのクライアント領域描画処理では、
 *						GM_CB_ONDRAWのコールバックを実施。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *	<hostory>		:	作成/改定日	 担当者	改定内容
 *						2007/01/17	 孫諾	Ver.1.64.000 - 改造
 */
void GCControl::OnDraw( GCWDC *pDC )
{
#if		(_USE_OUTPUT_SELECT_ != 0)
	HGDRAW		hDraw;
	unsigned short	usOutput	= 0;
	GCScreen *		pScreen		= NULL;		/* スクリーンオブジェクト	*/
	short			nOutput		= 0;		/* ループカウンタ			*/
	unsigned short	usBit		= 0;		/* ビット操作用ワーク		*/
	short			nOutputBak	= 0;		/* */
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

#ifdef	CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif/*CHECK_PARAMETER*/

	if( GetStyleStatus( GW_STYLE_USERDRAW ) == FALSE ){
#if		(_USE_OUTPUT_SELECT_ == 0)
		DrawControl( pDC );
#else /*(_USE_OUTPUT_SELECT_ == 0)*/

		pScreen = GCWGetScreen();

		/* 描画ハンドルを取得		*/
		hDraw = pDC->GetHGDRAW();

		usBit = 0x0001;
		for( nOutput = 0; nOutput< 16; nOutput++ ) {
			if(pScreen->m_usUniqueOutput & usBit) {

				/* 描画先フレームバッファを変更する	*/
				nOutputBak = GDGetCurrentFrameBuffer( hDraw );
				GDSelectFrameBuffer(hDraw, nOutput);

				/* 現在選択されているフレームバッファの出力先ビットを取得	*/
				usOutput = (0x0001 << GDGetCurrentFrameBuffer(hDraw));

				/* 出力先選択ビットがONしていれば描画実行	*/
				if(m_usOutputSelect & usOutput) {
					DrawControl( pDC );
				}
				/* 描画先フレームバッファを元に戻す	*/
				GDSelectFrameBuffer(hDraw, nOutputBak);
			}
			usBit <<= 1;
		}
#endif/*(_USE_OUTPUT_SELECT_ == 0)*/
	}
	CallBackMessage( GM_CB_ONDRAW, (long)pDC, 0 );
}


#ifndef _DISABLE_POINTING_DEVICE_
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対する左マウスボタンプレス処理を行う。
 *						GCControlの左マウスボタンプレス処理では、
 *						GM_CB_ONPRESSのコールバック処理を実施。
 */
long GCControl::OnLButtonPress( unsigned long ulStatus, 
								GPoint gptPoint )
{
	long lUParam = 0;

	memcpy( &lUParam, &gptPoint, sizeof(GPoint) );
	CallBackMessage( GM_CB_ONPRESS, ulStatus, (long)lUParam );
	return TRUE;
}

/*
 *	<summary>		:	クライアント領域左マウスボタンリリース処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対する左マウスボタンリリース処理を行う。
 *						GCControlの左マウスボタンリリース処理では、
 *						GM_CB_ONRELEASEのコールバック処理を実施。
 *
 *	<histroy>		:  1.00          関数作成
 *
 *						2005.03.05	K. Hara
 *						- アニメーション効果時のクライアント矩形取得に対応して
 *						  いなかったので対応
 *
 */
void GCControl::OnLButtonRelease( unsigned long ulStatus, GPoint gptPoint )
{
	GRect grClient;
	long lUParam = 0;

	memcpy( &lUParam, &gptPoint, sizeof(GPoint) );
	CallBackMessage( GM_CB_ONRELEASE, ulStatus, lUParam );

	/* クライアント領域の矩形座標値を取得 */
	if( MessageProcedure( GM_GETTRANSFORMBOUNDS, (long)&grClient, 0 )){
		/* GCFrameAnimationPanel::OnLButtonRelease内でgptPointがクライアント*/
		/* 矩形の左上座標を原点にするようにオフセットされているのでここでは	*/
		/* クライアント領域をオフセットさせて調整する						*/
		grClient.nXmin -= grClient.nXmin;
		grClient.nXmax -= grClient.nXmin;
		grClient.nYmin -= grClient.nYmin;
		grClient.nYmax -= grClient.nYmin;
	}
	else {
		grClient = GetClientRect();
	}
	//if( GRPointInRect( &gptPoint, &grClient ) == TRUE ){
	if( IsMousePointInBounds( gptPoint ) == TRUE ){
		CallBackMessage( GM_CB_ONCLICK, 0, 0 );
	}

}

#ifdef _ENABLE_MOUSEMOVE_
/*		
 *
 *	<summary>		:	ポインティングデバイス移動処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するポインティングデバイス移動
 *						処理を行う。クライアント領域に対するポインティング
 *						デバイス移動処理が呼ばれる。
 *
 *<hostory>			:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成	
 */
long GCControl::MouseMove( long ulStatus, GPoint gptPoint )
{
	return OnMouseMove( ulStatus, gptPoint );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ポインティングデバイスクライアント領域移動処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するポインティングデバイス移動
 *						処理を行う。GCControlの左マウスボタンリリース処理では、
 *						GM_CB_ONMOUSEMOVEのコールバック処理を実施。
 */
long GCControl::OnMouseMove( long ulStatus, GPoint gptPoint )
{
	long lUParam = 0;

	memcpy( &lUParam, &gptPoint, sizeof(GPoint) );
	CallBackMessage( GM_CB_ONMOUSEMOVE, ulStatus, lUParam );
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
 *	<hostory>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成
 */
long GCControl::OnNcMouseMove(	long ulStatus, GPoint gptPoint )
{
	return TRUE;
}
#endif /* _ENABLE_MOUSEMOVE_ */

#ifdef _ENABLE_RBUTTON_	
/*
 *
 *	<summary>		:	クライアント領域右マウスボタンプレス処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *						
 *
 *	<return>		:	FALSE	:処理失敗
 *						TRUE	:処理成功
 *
 *	<description>	:	オブジェクトに対する右マウスボタンプレス処理を行う。
 *						GControlの右マウスボタンプレス処理では、
 *						GM_CB_ONPRESSのコールバック処理を実施。
 *
 *	<exception>		:	
 *						
 *
 *	<hostory>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成	
 */
long GCControl::OnRButtonPress( unsigned long ulStatus, GPoint gptPoint )
{
	CallBackMessage( GM_CB_ONPRESS, ulStatus, *((long*)(&gptPoint)));
	return TRUE;
}

/*
 *	<summary>		:	クライアント領域右マウスボタンリリース処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *						
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対する右マウスボタンリリース処理を行う。
 *						GControlの右マウスボタンリリース処理では、
 *						GM_CB_ONRELEASEのコールバック処理を実施。
 *
 *	<exception>		:	
 *						
 *						
 *
 *	<hostory>		:	作成/改定日	 担当者		改定内容
 *						2007/01/18	 孫諾		Ver.1.64.000 - 新規作成	
 *						
 */
void GCControl::OnRButtonRelease( unsigned long ulStatus, GPoint gptPoint )
{
	CallBackMessage( GM_CB_ONRELEASE, ulStatus, *((long*)(&gptPoint)) );
}
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */


/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キープレス処理
 *
 *	<parameter>		:	(i)unsigned short usKeyCode;	:仮想キーコード
 *						(i)unsigned long ulStatus;		:キー状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するキープレス処理を行う。
 *						GCControlのキープレス処理では、GM_CB_ONKEYPRESS
 *						のコールバック処理を実施。
 */
long GCControl::KeyPress( 	unsigned short usKeyCode,	
							unsigned long ulStatus )
{
	long lRet;
	if( (lRet = CallBackMessage( GM_CB_ONKEYPRESS, usKeyCode, ulStatus )) == -1 )
		return FALSE;
	return lRet;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キーリリース処理
 *
 *	<parameter>		:	(i)unsigned short usKeyCode;	:仮想キーコード
 *						(i)unsigned long ulStatus;		:キー状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するキーリリース処理を行う。
 *						GCControlのキープレス処理では、GM_CB_ONKEYRELEASE
 *						のコールバック処理を実施。
 */
void GCControl::KeyRelease( 	unsigned short usKeyCode,	
								unsigned long ulStatus )
{
	CallBackMessage( GM_CB_ONKEYRELEASE, usKeyCode, ulStatus );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス設定処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するフォーカス設定処理を行う。
 *						GCControlのフォーカス設定処理では、親クラスの
 *						処理を実施後GM_CB_ONSETFOCUSのコールバック処理を実施。
 */
void GCControl::SetFocus( )
{
	GCBaseWindow::SetFocus();
	CallBackMessage( GM_CB_ONSETFOCUS, 0, 0 );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス消滅処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するフォーカス消滅処理を行う。
 *						GCControlのフォーカス消滅処理では、親クラスの
 *						処理を実施後GM_CB_ONKILLFOCUSのコールバック処理を実施。
 */
void GCControl::KillFocus( )
{
	GCBaseWindow::KillFocus();
	CallBackMessage( GM_CB_ONKILLFOCUS, 0, 0 );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	タイマ処理
 *
 *	<parameter>		:	(i)unsigned short usTimerID;	:タイマID
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するタイマ処理を行う。
 *						GCControlのタイマ処理では、親クラスの
 *						処理を実施後GM_CB_ONTIMERのコールバック処理を実施。
 */
void GCControl::Timer( unsigned short usTimerID )
{
	switch( usTimerID ){
		case GSCREEN_BASE_TIMER_ID:
			UpdateScroll();
			break;
	}

	CallBackMessage( GM_CB_ONTIMER, usTimerID, 0 );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ユーザ処理
 *
 *	<parameter>		:	(i)long lLParam;	;付随情報(下位)
 *						(i)long lUParam;	;付随情報(上位)
 *
 *	<return>		:	任意
 *
 *	<description>	:	オブジェクトに対するユーザ処理を行う。
 *						GCControlのユーザ処理では、親クラスの
 *						処理を実施後GM_CB_ONUSERのコールバック処理を実施。
 */
long GCControl::User( long lLParam, long lUParam )
{
	return 	CallBackMessage( GM_CB_ONUSER, lLParam, lUParam );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	コールバックメッセージ実行処理
 *
 *	<parameter>		:	(i)unsigned short usMessage;	:コールバックイベント種類
 *						(i)long lLParam;	;付随情報(下位)
 *						(i)long lUParam;	;付随情報(上位)
 *
 *	<return>		:	任意
 *
 *	<description>	:	オブジェクトを管理する親クラスに対し、オブジェクトID
 *						に対して準備してあるコールバック処理を実施する。
 */
long GCControl::CallBackMessage( unsigned short usMessage, long lLParam, long lUParam )
{
	GCBaseWindow *pParent = GetParent();

	if( pParent == NULL ) return -1;
	return pParent->CallBackMessageProcedure( usMessage, GetID(), lLParam, lUParam );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ブリンク双方向リストの直前のオブジェクトの設定
 *
 *	<parameter>		:	(i)GCControl *pbwPrev;	:設定するオブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの内部に保持するブリンク双方向リスト
 *						に直前のリストのオブジェクトを設定する。
 */
void GCControl::SetPrevBlinkControl( GCControl *pvPrev )
{
	m_gcbBlink.pvPrev = (void*)pvPrev;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ブリンク双方向リストの直前のオブジェクトの取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	ブリンク双方向リストの直前のオブジェクト
 *						NULL:設定なし
 *						NULL以外:直前のオブジェクトへのポインタ
 *
 *	<description>	:	オブジェクトの内部に保持するブリンク双方向リスト
 *						に直前のリストのオブジェクトを取得する。
 */
GCControl* GCControl::GetPrevBlinkControl()
{
	return (GCControl*)m_gcbBlink.pvPrev;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール双方向リストの直後のオブジェクトの設定
 *
 *	<parameter>		:	(i)GCControl *pvNext;	:設定するオブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの内部に保持するスクロール双方向リスト
 *						に直後のリストのオブジェクトを設定する。
 */
void GCControl::SetNextBlinkControl( GCControl *pvNext )
{
	m_gcbBlink.pvNext = (void*)pvNext;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ブリンク双方向リストの直後のオブジェクトの取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	ブリンク双方向リストの直後のオブジェクト
 *						NULL:設定なし
 *						NULL以外:直後のオブジェクトへのポインタ
 *
 *	<description>	:	オブジェクトの内部に保持するブリンク双方向リスト
 *						に直後のリストのオブジェクトを取得する。
 */
GCControl* GCControl::GetNextBlinkControl()
{
	return (GCControl*)m_gcbBlink.pvNext;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ブリンク状態の設定
 *
 *	<parameter>		:	unsigned char ucBlinkStatus;	:ブリンク状態
 *													GCBLINK_BLINK_OFF:OFF状態
 *													GCBLINK_BLINK_OFF:ON状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのブリンク状態を設定する。
 */
void GCControl::SetBlinkStatus( unsigned char ucBlinkStatus )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_gcbBlink.ucStatus == ucBlinkStatus ){
		return;
	}
#endif

	m_gcbBlink.ucStatus = ucBlinkStatus;
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ブリンク状態の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	ブリンク状態
 *						GCBLINK_BLINK_OFF:OFF状態
 *						GCBLINK_BLINK_OFF:ON状態
 *
 *	<description>	:	オブジェクトのブリンク状態を設定する。
 */
unsigned char GCControl::GetBlinkStatus()
{
	return m_gcbBlink.ucStatus;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ブリンク動作の設定
 *
 *	<parameter>		:	unsigned char ucEnable;	:ブリンク動作の設定
 *										GCBLINK_BLINK_DISABLE:動作しない
 *										GCBLINK_BLINK_ENABLE:動作する
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのブリンク動作を設定する。
 */
void GCControl::SetBlinkEnableStatus( unsigned char ucEnable ) 
{
	m_gcbBlink.gcbpProperty.ucBlink = ucEnable;
	if( ucEnable == GCBLINK_BLINK_DISABLE ){
		((GCPanel*)GetParent())->RemoveBlinkControl( this );
	}else if( ucEnable == GCBLINK_BLINK_ENABLE ){
		((GCPanel*)GetParent())->AddBlinkControl( this );
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ブリンク動作の取得
 *
 *	<parameter>		:	unsigned char ucEnable;	:ブリンク動作の設定
 *													FALSE:動作しない
 *													TRUE:動作する
 *
 *	<return>		:	ブリンク動作の設定
 *						FALSE:動作しない
 *						TRUE:動作する
 *
 *	<description>	:	オブジェクトのブリンク動作を取得する。
 */
unsigned char GCControl::GetBlinkEnableStatus() 
{
	return m_gcbBlink.gcbpProperty.ucBlink;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ブリンク動作の開始
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのブリンク動作を開始する。
 */
void GCControl::StartCaptionBlink()
{
	SetBlinkEnableStatus( GCBLINK_BLINK_ENABLE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ブリンク動作の停止
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのブリンク動作を停止する。
 */
void GCControl::StopCaptionBlink()
{
	SetBlinkEnableStatus( GCBLINK_BLINK_DISABLE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ブリンク種類の設定
 *
 *	<parameter>		:	unsigned char ucBlinkType;
 *							GCBLINK_CHANGE_VISIBLE_STRING:文字列の表示非表示
 *							GCBLINK_CHANGE_STRING_COLOR:文字色の変更
 *							GCBLINK_CHANGE_WHOLE_COLOR:全体色の変更
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのブリンク種類を設定する。
 *							GCBLINK_CHANGE_VISIBLE_STRING:文字列の表示非表示
 *							GCBLINK_CHANGE_STRING_COLOR:文字色の変更
 *							GCBLINK_CHANGE_WHOLE_COLOR:全体色の変更
 */
void GCControl::SetBlinkType( unsigned char ucBlinkType )
{
	m_gcbBlink.gcbpProperty.ucBlinkType = ucBlinkType;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ブリンク種類の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	ブリンク種類:
 *							GCBLINK_CHANGE_VISIBLE_STRING:文字列の表示非表示
 *							GCBLINK_CHANGE_STRING_COLOR:文字色の変更
 *							GCBLINK_CHANGE_WHOLE_COLOR:全体色の変更
 *
 *	<description>	:	オブジェクトのブリンク種類を取得する。
 */
unsigned char GCControl::GetBlinkType()
{
	return m_gcbBlink.gcbpProperty.ucBlinkType;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール双方向リストの直前のオブジェクトの設定
 *
 *	<parameter>		:	(i)GCControl *pbwPrev;	:設定するオブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの内部に保持するスクロール双方向リスト
 *						に直前のリストのオブジェクトを設定する。
 */
void GCControl::SetPrevScrollControl( GCControl *pvPrev )
{
	m_gcsScroll.pvPrev = (void*)pvPrev;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ブリンク双方向リストの直前のオブジェクトの取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	ブリンク双方向リストの直前のオブジェクト
 *						NULL:設定なし
 *						NULL以外:直前のオブジェクトへのポインタ
 *
 *	<description>	:	オブジェクトの内部に保持するブリンク双方向リスト
 *						に直前のリストのオブジェクトを取得する。
 */
GCControl* GCControl::GetPrevScrollControl()
{
	return (GCControl*)m_gcsScroll.pvPrev;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール双方向リストの直後のオブジェクトの設定
 *
 *	<parameter>		:	(i)GCControl *pvNext;	:設定するオブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの内部に保持するスクロール双方向リスト
 *						に直後のリストのオブジェクトを設定する。
 */
void GCControl::SetNextScrollControl( GCControl *pvNext )
{
	m_gcsScroll.pvNext = (void*)pvNext;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール双方向リストの直後のオブジェクトの取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	スクロール双方向リストの直後のオブジェクト
 *						NULL:設定なし
 *						NULL以外:直後のオブジェクトへのポインタ
 *
 *	<description>	:	オブジェクトの内部に保持するスクロール双方向リスト
 *						に直後のリストのオブジェクトを取得する。
 */
GCControl* GCControl::GetNextScrollControl()
{
	return (GCControl*)m_gcsScroll.pvNext;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール動作の設定
 *
 *	<parameter>		:	(i)unsigned char ucEnable;	:スクロール動作の設定
 *										GCSCROLL_SCROLL_DISABLE:動作しない
 *										GCSCROLL_SCROLL_ENABLE:動作する
 *										GCSCROLL_SCROLL_OUTOFBOUNDS:はみ出している場合する
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスクロール動作を設定する。
 */
void GCControl::SetCaptionScrollEnable( unsigned char ucEnable )
{
	m_gcsScroll.gcspProperty.ucScroll = ucEnable;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール動作の設定
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	スクロール動作
 *						GCSCROLL_SCROLL_DISABLE:動作しない
 *						GCSCROLL_SCROLL_ENABLE:動作する
 *						GCSCROLL_SCROLL_OUTOFBOUNDS:はみ出している場合する
 *
 *	<description>	:	オブジェクトのスクロール動作を取得する。
 */
unsigned char GCControl::GetCaptionScrollEnable()
{
	return  m_gcsScroll.gcspProperty.ucScroll;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール動作の開始
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスクロール動作を開始する。
 *						なお、あらかじめスクロール動作を
 *						GCSCROLL_SCROLL_ENABLEかGCSCROLL_SCROLL_OUTOFBOUNDS
 *						に設定しておく必要がある。
 */
void GCControl::StartCaptionScroll()
{
	if( m_gcsScroll.gcspProperty.ucScroll == GCSCROLL_SCROLL_DISABLE ){
		return;
	}
	SetCaptionScrollStatus( GCSCROLL_STATUS_PLAY );
	((GCPanel*)GetParent())->AddScrollControl( this );
	m_gcsScroll.ucAction = GCSCROLL_ACTION_STOP;
	SetCaptionScrollPosition( 0 );
	GEGetSystemTime( &m_gcsScroll.stPrev );
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール動作の停止
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスクロール動作を停止する。
 */
void GCControl::StopCaptionScroll()
{
	if( m_gcsScroll.gcspProperty.ucScroll == GCSCROLL_SCROLL_DISABLE ){
		return;
	}
	SetCaptionScrollStatus( GCSCROLL_STATUS_STOP );
	m_gcsScroll.ucAction = GCSCROLL_ACTION_STOP;
	SetCaptionScrollPosition( 0 );
	((GCPanel*)GetParent())->RemoveScrollControl( this );
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール動作の一時停止
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスクロール動作を一時停止する。
 */
void GCControl::PauseCaptionScroll()
{
	if( m_gcsScroll.gcspProperty.ucScroll == GCSCROLL_SCROLL_DISABLE ){
		return;
	}
	SetCaptionScrollStatus( GCSCROLL_STATUS_PAUSE );
	((GCPanel*)GetParent())->RemoveScrollControl( this );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール動作の一時停止の解除
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスクロール動作を一時停止を解除する。
 */
void GCControl::RestartCaptionScroll()
{
	if( m_gcsScroll.gcspProperty.ucScroll == GCSCROLL_SCROLL_DISABLE ){
		return;
	}
	SetCaptionScrollStatus( GCSCROLL_STATUS_PLAY );
	((GCPanel*)GetParent())->AddScrollControl( this );
	GEGetSystemTime( &m_gcsScroll.stPrev );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール動作状態の設定
 *
 *	<parameter>		:	(i)unsigned char ucStatus;	:スクロール動作状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスクロール動作状態を設定する。
 */
void GCControl::SetCaptionScrollStatus( unsigned char ucStatus )
{
	m_gcsScroll.ucStatus = ucStatus;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール動作状態の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	スクロール動作状態
 *
 *	<description>	:	オブジェクトのスクロール動作状態を取得する。
 */
unsigned char GCControl::GetCaptionScrollStatus()
{
	return m_gcsScroll.ucStatus;
}
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプション文字列のはみ出し確認
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	はみ出し状態
 *							FALSE:はみ出してない
 *							TRUE:はみ出している
 *
 *	<description>	:	コントロールに設定されているキャプション文字列が
 *						コントロールのキャプション表示領域からはみ出して
 *						いるかどうかの確認関数
 */
short GCControl::IsCaptionOutOfBounds()
{
	return FALSE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール遅延時間の設定
 *
 *	<parameter>		:	(i)unsigned long ulTime;	:遅延時間の設定
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスクロール開始時の遅延時間を設定する。
 */
void GCControl::SetCaptionScrollDelayTime( unsigned long ulTime )
{
	m_gcsScroll.gcspProperty.ulDelayTime = ulTime;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール遅延時間の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	遅延時間
 *
 *	<description>	:	オブジェクトのスクロール開始時の遅延時間を取得する。
 */
unsigned long GCControl::GetCaptionScrollDelayTime()
{
	return m_gcsScroll.gcspProperty.ulDelayTime;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール間隔時間の設定
 *
 *	<parameter>		:	(i)unsigned long ulTime;	:間隔時間の設定
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスクロール間隔時間を設定する。
 */
void GCControl::SetCaptionScrollRefreshTime( unsigned long ulTime )
{
	m_gcsScroll.gcspProperty.ulInterval = ulTime;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール間隔時間の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	間隔時間
 *
 *	<description>	:	オブジェクトのスクロール間隔時間を取得する。
 */
unsigned long GCControl::GetCaptionScrollRefreshTime()
{
	return m_gcsScroll.gcspProperty.ulInterval;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール移動量の設定
 *
 *	<parameter>		:	unsigned short usMovementValue;	:移動量の設定
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスクロール移動量を設定する。
 */
void GCControl::SetCaptionScrollMovementValue( unsigned short usMovementValue )
{
	m_gcsScroll.gcspProperty.usMovementValue = usMovementValue;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール移動量の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	移動量
 *
 *	<description>	:	オブジェクトのスクロール移動量を取得する。
 */
unsigned short  GCControl::GetCaptionScrollMovementValue()
{
	return m_gcsScroll.gcspProperty.usMovementValue;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール開始位置の設定
 *
 *	<parameter>		:	(i)unsigned char ucStartPosition;	:開始位置の設定
 *						GCSCROLL_START_NOW:現在のキャプション設定に従う。
 *						GCSCROLL_START_RIGHT:右端から。
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスクロール開始位置を設定する。
 *						GCSCROLL_START_NOW:現在のキャプション設定に従う。
 *						GCSCROLL_START_RIGHT:右端から。
 */
void GCControl::SetCaptionScrollStartPosition( unsigned char ucStartPosition )
{
	m_gcsScroll.gcspProperty.ucStartPosition = ucStartPosition;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール開始位置の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	開始位置
 *						GCSCROLL_START_NOW:現在のキャプション設定に従う。
 *						GCSCROLL_START_RIGHT:右端から。
 *
 *	<description>	:	オブジェクトのスクロール開始位置を取得する。
 */
unsigned char GCControl::GetCaptionScrollStartPosition()
{
	return m_gcsScroll.gcspProperty.ucStartPosition;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール全体移動量の設定
 *
 *	<parameter>		:	(i)unsigned short usMovementValue;	:全体移動量の設定
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの開始位置からのスクロール全体移動量を設定する。
 */
void GCControl::SetCaptionScrollPosition( long lPosition )
{
	m_gcsScroll.lScrollPosition = lPosition;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール全体移動量の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	全体移動量
 *
 *	<description>	:	オブジェクトの開始位置からのスクロール全体移動量を取得する。
 */
long GCControl::GetCaptionScrollPosition()
{
	return m_gcsScroll.lScrollPosition;
}
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプションスクロールの終了状態確認
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	スクロール終了状態
 *							FALSE:スクロール中
 *							TRUE:スクロール終了
 *
 *	<description>	:	コントロールに設定されているキャプション文字列が
 *						スクロール途中かの確認関数。
 */
short GCControl::IsCaptionScrollFinish()
{
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール更新処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスクロール更新処理を行う。
 */
void GCControl::UpdateScroll()
{
	GSystemTime stNow;
	GEGetSystemTime( &stNow );

	if( GCSCROLL_STATUS_PLAY != GetCaptionScrollStatus() ){
		return;
	}

	switch( m_gcsScroll.ucAction ){
		case GCSCROLL_ACTION_STOP:
			if( m_gcsScroll.gcspProperty.ulDelayTime != 0 )
			{
				m_gcsScroll.ucAction = GCSCROLL_ACTION_WAIT;
			}
			else
			{
				if( m_gcsScroll.gcspProperty.ucScroll == GCSCROLL_SCROLL_OUTOFBOUNDS ){
					if( IsCaptionOutOfBounds() == FALSE ){
						CallBackMessage( GM_CB_ONSCROLLFINISH, 0, 0 );
						if( m_gcsScroll.gcspProperty.ucScrollTimes == GCSCROLL_ONE_SCROLL ){
							StopCaptionScroll();
						}else{
							m_gcsScroll.ucAction = GCSCROLL_ACTION_BEFORE;
						}
						break;
					}
				}
				m_gcsScroll.ucAction = GCSCROLL_ACTION_SCROLL;
			}
			break;
		case GCSCROLL_ACTION_WAIT:
			if( m_gcsScroll.gcspProperty.ulDelayTime <= (unsigned)GECompareSystemTime( &m_gcsScroll.stPrev, &stNow ) )
			{
				if( m_gcsScroll.gcspProperty.ucScroll == GCSCROLL_SCROLL_OUTOFBOUNDS ){
					if( IsCaptionOutOfBounds() == FALSE ){
						CallBackMessage( GM_CB_ONSCROLLFINISH, 0, 0 );
						if( m_gcsScroll.gcspProperty.ucScrollTimes == GCSCROLL_ONE_SCROLL ){
							StopCaptionScroll();
						}else{
							m_gcsScroll.ucAction = GCSCROLL_ACTION_BEFORE;
						}
						break;
					}
				}
				m_gcsScroll.ucAction = GCSCROLL_ACTION_SCROLL;
				m_gcsScroll.stPrev = stNow;
			}
			break;
		case GCSCROLL_ACTION_BEFORE:
			if( m_gcsScroll.gcspProperty.ucScroll == GCSCROLL_SCROLL_OUTOFBOUNDS ){
				if( IsCaptionOutOfBounds() == FALSE ){
					CallBackMessage( GM_CB_ONSCROLLFINISH, 0, 0 );
					if( m_gcsScroll.gcspProperty.ucScrollTimes == GCSCROLL_ONE_SCROLL ){
						StopCaptionScroll();
					}
					break;
				}
				m_gcsScroll.ucAction = GCSCROLL_ACTION_SCROLL;
				m_gcsScroll.stPrev = stNow;
			}
			break;
		case GCSCROLL_ACTION_SCROLL:
			if( m_gcsScroll.gcspProperty.ucScroll == GCSCROLL_SCROLL_OUTOFBOUNDS ){
				if( IsCaptionOutOfBounds() == FALSE ){
					m_gcsScroll.ucAction = GCSCROLL_ACTION_END;
					break;
				}
			}
			if( m_gcsScroll.gcspProperty.ulInterval != 0 && m_gcsScroll.gcspProperty.ulInterval <= (unsigned)GECompareSystemTime( &m_gcsScroll.stPrev, &stNow ) )
			{
				m_gcsScroll.lScrollPosition += m_gcsScroll.gcspProperty.usMovementValue;
				m_gcsScroll.stPrev = stNow;
				AddRefreshRect( NULL, GW_REFRESH_BGERASE );
				if( IsCaptionScrollFinish() ==TRUE ){
					m_gcsScroll.ucAction = GCSCROLL_ACTION_END;
				}
			}
			break;
		case GCSCROLL_ACTION_END:
			CallBackMessage( GM_CB_ONSCROLLFINISH, 0, 0 );
			if( m_gcsScroll.gcspProperty.ucScrollTimes == GCSCROLL_ONE_SCROLL ){
				StopCaptionScroll();
			}else{
				if( m_gcsScroll.gcspProperty.ucScroll == GCSCROLL_SCROLL_OUTOFBOUNDS ){
					if( IsCaptionOutOfBounds() == FALSE ){
						m_gcsScroll.ucAction = GCSCROLL_ACTION_BEFORE;
						break;
					}
				}
				SetCaptionScrollPosition( 0 );
				m_gcsScroll.ucAction = GCSCROLL_ACTION_SCROLL;
			}
			m_gcsScroll.stPrev = stNow;
			AddRefreshRect( NULL, GW_REFRESH_BGERASE );
			break;
	}	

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
 *	<description>	:	オブジェクトのクライアント領域の描画処理を行う。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCControl::DrawControl( GCWDC *pDC )
{
#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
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
void GCControl::AddRefreshRect(GRect *pRefreshRect, short fErase )
{
	GCBaseWindow::AddRefreshRect( pRefreshRect, fErase );
}

#if		(_USE_OUTPUT_SELECT_ != 0)
/*
 *	<summary>		:	コントロールの出力先指定を変更する
 *
 *	<parameter>		:	(i)short nOutpuｔ;		:出力先指定(0～15)
 *						(i)short nEnable;		:出力選択
 *													TRUE :Enable
 *													FALSE:Disable
 *
 *	<return>		:	出力先指定に成功した場合はTRUE、失敗した場合はFALSEが返る。
 *						失敗の原因は以下の通り。
 *						1).	出力先指定nOutputが不正な値
 *
 *	<description>	:	コントロールに対して出力先指定を変更（設定）する。
 *						出力先指定nOutputは、GResource.hに定義される出力先定義
 *						を指定する。
 *						出力選択nEnableは、nOutputで指定される出力先に対して該当
 *						コントロールを出力するか否かを指定する。TRUEの場合は出力
 *						イネーブルで、FALSEの場合はディゼーブルとなる。
 *
 *  <hostory>		:	作成/改定日	 担当者	改定内容
 *						2005/12/05	  原	Ver.1.62.000 - 新規作成
 *
 */
short GCControl::SetOutputSelect(short nOutput, short nEnable)
{
	unsigned short	usLastValue = 0;

#ifdef	CHECK_PARAMETER
	/* 引数チェック		*/
	if(nOutput < 0 || nOutput >= 16) {
		int	nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif/*CHECK_PARAMETER*/

	/* 設定前の値を保持			*/
	usLastValue = m_usOutputSelect;

	if(nEnable) {
		/* イネーブルの場合		*/
		m_usOutputSelect |= (0x0001 << (nOutput - 1));			/* 該当ビットをONする	*/
	}
	else {
		/* ディゼーブルの場合	*/
		m_usOutputSelect &= (0xFFFF^(0x0001 << (nOutput - 1)));	/* 該当ビットをOFFする	*/
	}

	/* 設定が変更になっていれば再描画準備	*/
	if(usLastValue != m_usOutputSelect) {
		AddRefreshRect(NULL, GW_REFRESH_BGERASE);
	}

	return TRUE;
}
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/
