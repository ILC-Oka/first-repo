#include "gcbasiccontrol.hpp"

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
 *						オブジェクトの種類の設定を行う。
 */
GCBasicControl::GCBasicControl()
{
	m_usType = GBASICCONTROL;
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
GCBasicControl::~GCBasicControl()
{
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	メッセージ処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	外部からのイベントメッセージの振り分けを行い、
 *						対応関数の呼び出しを行っている。
 *						基本コントロールでは無処理である。
 */
GCClassMP( GCBasicControl )
GCInheritMP( GCControl )

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	コールバック処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	外部からのコールバックメッセージの振り分けを行
 *						い、対応関数の呼び出しを行っている。
 *						基本コントロールでは無処理である。
 */
GCClassCBMP( GCBasicControl )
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
 *						GCBasicControlのオブジェクト生成処理では、親クラス
 *						の処理としてGM_CB_ONCREATEのコールバックを実施。
 *
 *	<exception>		:	pParentがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCBasicControl::Create( GCBaseWindow *pParent )
{
//#ifdef CHECK_PARAMETER
//	if (pParent == NULL) {
//		int nCondition = 1;
//		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
//		GDSetGlobalError (GERROR_BAD_PARAMETER);
//		return FALSE;
//	}
//#endif

	return GCControl::Create( pParent );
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
 *						GCBasicControlのオブジェクト削除処理では、
 *						親クラスの処理としてGM_CB_ONDELETEのコールバックを実施。
 */
void GCBasicControl::Delete()
{
	GCControl::Delete();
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
 *						GCBasicControlのクライアント領域描画処理では、
 *						親クラスの処理としてGM_CB_ONDRAWのコールバックを実施。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCBasicControl::OnDraw( GCWDC *pDC )
{
#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	GCControl::OnDraw( pDC );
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
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	オブジェクトに対する左マウスボタンプレス処理を
 *						行う。GCBasicControlの左マウスボタンプレス処理で
 *						は、親クラスの処理としてGM_CB_ONPRESSのコールバック
 *						処理を実施。
 */
long GCBasicControl::OnLButtonPress( unsigned long ulStatus, 
								GPoint gptPoint )
{
	GCControl::OnLButtonPress( ulStatus, gptPoint );
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域左マウスボタンリリース処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対する左マウスボタンリリース処理を
 *						行う。GCBasicControlの左マウスボタンリリース処理で
 *						は、親クラスの処理としてGM_CB_ONRELEASEのコールバック
 *						処理を実施。
 */
void GCBasicControl::OnLButtonRelease( unsigned long ulStatus, GPoint gptPoint )
{
	GCControl::OnLButtonRelease( ulStatus, gptPoint );
}

#ifdef _ENABLE_MOUSEMOVE_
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
 *						処理を行う。GCBasicControlのポインティングデバイス移動処
 *						理では、親クラスの処理としてGM_CB_ONMOUSEMOVEの
 *						コールバック処理を実施。
 */
long GCBasicControl::OnMouseMove( long ulStatus, GPoint gptPoint )
{
	return GCControl::OnMouseMove( ulStatus, gptPoint );
}
#endif /*_ENABLE_MOUSEMOVE_*/
#endif /*_DISABLE_POINTING_DEVICE_*/

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キープレス処理
 *
 *	<parameter>		:	(i)unsigned short usKeyCode;	:仮想キーコード
 *						(i)unsigned long ulStatus;		:キー状態
 *
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	オブジェクトに対するキープレス処理を行う。
 *						GCBasicControlのキープレス処理では、親クラスの処理
 *						としてGM_CB_ONKEYPRESSのコールバック処理を実施。
 */
long GCBasicControl::KeyPress( 	unsigned short usKeyCode,	
							unsigned long ulStatus )
{
	return GCControl::KeyPress( usKeyCode, ulStatus );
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
 *						GCBasicControlのキーリリース処理では、親クラスの
 *						処理としてGM_CB_ONKEYRELEASEのコールバック処理を実施。
 */
void GCBasicControl::KeyRelease( 	unsigned short usKeyCode,	
								unsigned long ulStatus )
{
	GCControl::KeyRelease( usKeyCode, ulStatus );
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
 *						GCBasicControlのフォーカス設定処理では、親クラスの
 *						処理としてGM_CB_ONSETFOCUSのコールバック処理
 *						を実施。
 */
void GCBasicControl::SetFocus( )
{
	GCControl::SetFocus();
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
 *						GCBasicControlのフォーカス消滅処理では、親クラスの
 *						処理としてGM_CB_ONKILLFOCUSのコールバック処理
 *						を実施。
 */
void GCBasicControl::KillFocus( )
{
	GCControl::KillFocus();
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
 *						GCBasicControlのタイマ処理では、親クラスの
 *						処理としてGM_CB_ONTIMERのコールバック処理
 *						を実施。
 */
void GCBasicControl::Timer( unsigned short usTimerID )
{
	GCControl::Timer(usTimerID);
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
 *						GCBasicControlのユーザ処理では、親クラスの
 *						処理としてGM_CB_ONUSERのコールバック処理
 *						を実施。
 */
long GCBasicControl::User( long lLParam, long lUParam )
{
	return GCControl::User( lLParam, lUParam );
}


