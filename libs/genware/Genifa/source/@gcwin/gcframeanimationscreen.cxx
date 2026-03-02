#include <stdlib.h>
#include <string.h>
#include "gcframeanimationscreen.hpp"
#include "gwin.h"
#include "gcbasiccontrol.hpp"
#include "gcbutton.hpp"
#include "gclabel.hpp"
#include "gclist.hpp"
#include "gcpicture.hpp"
#include "gctextbox.hpp"
#include "gccheckbox.hpp"
#include "gcradiobutton.hpp"
#include "gcprogressbar.hpp"
#include "gcsline.hpp"
#include "gcslines.hpp"
#include "gcsarc.hpp"
#include "gcsrect.hpp"
#include "gcsrrect.hpp"
#include "gcsoval.hpp"
#include "gcspoly.hpp"
#include "gcspie.hpp"
#include "gcwindow.hpp"
#include "gevent.h"
#include "gceffectmove.hpp"
#include "gcframeanimation.hpp"
#include <gprivate.h>

/*2005.02.20 H.Matsuo アニメーションフレームバッファ用VRAMハンドルをGPIから取得する>>*/
#ifdef __cplusplus
extern "C" {
#endif
extern GPIFunctionTable gftFunctionTable;
#ifdef __cplusplus
};
#endif
/*2005.02.20 H.Matsuo アニメーションフレームバッファ用VRAMハンドルをGPIから取得する<<*/

/*
 *	<histroy>		:  	1.00	Y.Myoi	関数作成	2005/01/21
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
GCFrameAnimationScreen::GCFrameAnimationScreen()
{
	/* フレームの初期化 */
	static const GFrameProperty gfFrame=
{
	{
		{
			GFRAME,
			1,
#if		(_USE_MULTI_COORDINATE_ == 0)
			0,
			0,
			0,
			0,
#else /*(_USE_MULTI_COORDINATE_ == 0)*/
			NULL,
#endif/*(_USE_MULTI_COORDINATE_ == 0)*/
			7,
			NULL,
#ifndef _DISABLE_GLAYER_
			0
#endif/*_DISABLE_GLAYER_*/
		},
		{
			NO_DRAW,
			NO_DRAW_COLOR,
			NO_DRAW_COLOR
		}
	}
};

	GCFrameAnimationScreen::m_lFrameAnimationInterval = 0;
	GDMZeroClear((void*)&(GCFrameAnimationScreen::m_stPrevUpdateTime), sizeof(GSystemTime) );
	GCFrameAnimationScreen::m_ucFPS = 0;
	GCFrameAnimationScreen::m_ucReserved1 = 0;
	GCFrameAnimationScreen::m_ucReserved2 = 0;
	GCFrameAnimationScreen::m_ucReserved3 = 0;

	m_gfafFrame.ImportProperty( (GBaseWindowProperty*)&gfFrame );
	m_gfafFrame.Create(this);
}
/*
 *	<histroy>		:  	1.00	Y.Myoi	関数作成	2005/01/21
 *
 *	<summary>		:	デストラクタ
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	デストラクタ
 */
GCFrameAnimationScreen::~GCFrameAnimationScreen()
{
}

GCClassMP( GCFrameAnimationScreen )
GCInheritMP( GCScreen )

GCClassCreateFrameAnimationInstance( GCFrameAnimationScreen )
GCEndClassCreateFrameAnimationInstance()

/*
 *	<histroy>		:  	1.00	Y.Myoi	関数作成	2005/01/21
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GScreenProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取り込み失敗
 *						TRUE:	取り込み成功
 *
 *	<description>	:	プロパティ設定をGScreenオブジェクトの設定として
 *						取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGScreenProperty*にキャストしている。
 *						引数にはGScreenProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCFrameAnimationScreen::ImportProperty(const GBaseWindowProperty *pImport )
{
	GFrameAnimationScreenProperty *pProperty;
	GRect grFrame;

#ifdef CHECK_PARAMETER
	if (pImport == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	/* 親クラスのImportPropertyを呼び出し、親クラスのメンバを設定 */
	if( GCScreen::ImportProperty( pImport ) == FALSE )
		return FALSE;

	/*  Frameの大きさ設定 */
	GRSetRect( &grFrame, 0, 0, (short)(m_nWidth - 1), (short)(m_nHeight - 1) );
	GetFrame()->SetBounds( &grFrame );

	/* GScreenPropertyにキャスト */
	pProperty = (GFrameAnimationScreenProperty*)pImport;

	SetFPS( pProperty->ucFPS );

	return TRUE;
}

/*
 *	<histroy>		:  	1.00	Y.Myoi	関数作成	2005/01/21
 *
 *	<summary>		:	生成処理
 *
 *	<parameter>		:	(i)GCBaseWindow *pParent;	:親オブジェクトへのポインタ
 *
 *	<return>		:	FALSE	:生成失敗
 *						TRUE	:生成成功
 *
 *	<description>	:	オブジェクトの生成処理を行う。
 *						GScreenオブジェクトの生成処理では、描画ハンドルと
 *						描画コンテキストを生成する。
 *
 */
short GCFrameAnimationScreen::Create( GCBaseWindow *pParent )
{
	/* 親クラスのCreateを呼び出し、親クラスの処理を実施 */
	if( GCScreen::Create( pParent ) == FALSE )
		return FALSE;

	// 現在時刻取得
	GEGetSystemTime( &m_stPrevUpdateTime );

	/* フレームアニメーション動作情報を初期化 */
	m_ulFrameAnimationNum = 0;

	/* 仮想VRAMハンドル作成 */
	m_hVVram = GPIGetVramHandle( m_hVDraw, MEMORY_SCREEN );
	if(m_hVVram) {
		// 仮想VRAM用描画ハンドル作成
		m_hVDraw = GDOpenDrawHandle( GCWGetScreen()->GetID(), DEFAULT_SCREEN, NULL );
		if( m_hVDraw == NULL ){
			return FALSE;
		}

		/* 仮想VRAM用描画コンテキスト取得 */
		m_pVDC = new GCWDC( m_hVDraw );
		if( m_pVDC == NULL ){
			return FALSE;
		}

		/* 親クラスのカラーモードを反映	*/
		GDSetColorMode( m_hVDraw, GDGetColorMode( m_hDraw ) );

		GDSetVram(m_hVDraw, MEMORY_SCREEN, m_hVVram);
	}

	/* 仮想VRAMハンドル作成 */
	m_hVWVram = GPIGetVramHandle( m_hVDraw, MEMORY_SCREEN_WINDOW );
	if(m_hVWVram) {
		// 仮想VRAM用描画ハンドル作成
		m_hVWDraw = GDOpenDrawHandle( GCWGetScreen()->GetID(), DEFAULT_SCREEN, NULL );
		if( m_hVWDraw == NULL ){
			return FALSE;
		}

		/* 仮想VRAM用描画コンテキスト取得 */
		m_pVWDC = new GCWDC( m_hVWDraw );
		if( m_pVWDC == NULL ){
			return FALSE;
		}

		/* 親クラスのカラーモードを反映	*/
		GDSetColorMode( m_hVWDraw, GDGetColorMode( m_hDraw ) );

		GDSetVram(m_hVWDraw, MEMORY_SCREEN, m_hVWVram);
	}

	return TRUE;
}

/*
 *	<histroy>		:  	1.00	Y.Myoi	関数作成	2005/01/21
 *
 *	<summary>		:	タイマ処理
 *
 *	<parameter>		:	(i)unsigned short usTimerID;	:タイマID
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するタイマ処理を行う。
 *
 */
void GCFrameAnimationScreen::Timer( unsigned short usTimerID )
{
	GCBaseWindow *pObject;
	GSystemTime pNowTime;
	long lDiffTime;

	switch( usTimerID ){
		case GSCREEN_BASE_TIMER_ID:
			/*  現在時刻取得 */
			GEGetSystemTime( &pNowTime );

			lDiffTime = GECompareSystemTime( &m_stPrevUpdateTime, &pNowTime );

			/* アニメーション処理 */
			if( m_ulFrameAnimationNum > 0 ) {

				if( m_lFrameAnimationInterval <= lDiffTime ) {
	
					if( m_ucPriority == GFA_PRIORITY_FRAME ) {
						/* 全コマ描画する */
						pObject = m_pTimerObject;
						while( pObject != NULL ){
							pObject->Timer(GSCREEN_FA_TIMER_ID );
							pObject = pObject->GetNextTimerObject();
						}
					} else {
						/* 更新間隔にあわせコマとびする */
						for( lDiffTime = GECompareSystemTime( &m_stPrevUpdateTime, &pNowTime ); 
														m_lFrameAnimationInterval <= lDiffTime;
															lDiffTime -= m_lFrameAnimationInterval){
							pObject = m_pTimerObject;
							while( pObject != NULL ){
								pObject->Timer( GSCREEN_FA_TIMER_ID );
								pObject = pObject->GetNextTimerObject();
							}
						}
					}
					m_stPrevUpdateTime = pNowTime;
				}
			}
			break;
	}

	GCScreen::Timer( usTimerID );
}

/*
 *	<summary>		:	左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;			:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	マウスイベント消費しない
 *						TRUE:	マウスイベント消費する
 *
 *	<description>	:	オブジェクトに対する左マウスボタンプレス処理を行う。
 *						クライアント領域に対する左マウスボタンプレス処理が
 *						呼ばれる。
 *						マウスイベントを消費しない場合にはFALSEを、
 *						マウスイベントを消費する場合にはTRUEを返す。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GCFrameAnimationScreen::LButtonPress( unsigned long ulStatus, GPoint gptPoint )
{
	return GCScreen::OnLButtonPress( ulStatus, gptPoint );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	関連付けされたGFrameオブジェクト左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。
 *						関連付けされたGFrameオブジェクトに対する処理を
 *						呼び出している。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GCFrameAnimationScreen::LButtonPressFrame( unsigned long ulStatus, GPoint gptPoint )
{
	long lRet;
	GCFrameAnimationFrame *pFrame;
	GCBaseWindow *pModal;
	GPoint gptChild;
	GRect grFrame;
	GRect grModal;

	if( m_pModal != NULL ){
		pModal = m_pModal;
		pModal->GetBounds( &grModal );
		if( GRPointInRect( &gptPoint, &grModal ) ){
			if( pModal->GetEnableStatus(  ) == TRUE ){
				/* オブジェクトの左上を原点とする */
				gptChild = gptPoint;
				GPTOffsetPoint( &gptChild, (short)-pModal->GetXPosition(), (short)-pModal->GetYPosition(  ) );

				lRet = pModal->LButtonPress( ulStatus, gptChild );
				if( lRet == TRUE ){
					m_pOnLBPPanel = (GCPanel*)pModal;
					if( pModal->GetFocusStatus( ) == FALSE ){
						ChangeFocus( pModal );
					}
				}
			}
		}
		return TRUE;
	}

	pFrame = (GCFrameAnimationFrame*)GetFrame(  );
	if( pFrame != NULL ){
		pFrame->GetBounds(  &grFrame );
		if( GRPointInRect( &gptPoint, &grFrame ) ){
			if( pFrame->GetEnableStatus(  ) == TRUE ){
				/* オブジェクトの左上を原点とする */
				gptChild = gptPoint;
				GPTOffsetPoint( &gptChild, (short)-pFrame->GetXPosition(), (short)-pFrame->GetYPosition() );

				lRet = pFrame->LButtonPress( ulStatus, gptChild );

				if( lRet == TRUE )
					m_pOnLBPPanel = (GCPanel*)pFrame;

				return lRet;
			}
		}
		if( pFrame->GetConsumableStatus(  ) == TRUE ){
			return TRUE;
		}
	}
	return FALSE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	クライアント領域左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。GFrameAnimationScreenオブジェクトでは
 *						関連付けされたGPanelオブジェクトに対する処理
 *						関連付けされたGFrameオブジェクトに対する処理
 *						を呼び出している。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GCFrameAnimationScreen::OnLButtonPress( unsigned long ulStatus, GPoint gptPoint )
{
	/* フレームに対する処理 */
	if( LButtonPressFrame( ulStatus, gptPoint ) == TRUE){
		return TRUE;
	}

	/* パネルに対する処理 */
	if( LButtonPressPanel( ulStatus, gptPoint ) == TRUE){
		return TRUE;
	}

	return FALSE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	関連付けパネル描画処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GWDC *pDC:			;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	GFrameAnimationScreenオブジェクトに関連付けしているGPanel
 *						オブジェクトの描画処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCFrameAnimationScreen::DrawFrame( GCWDC *pDC )
{
	GCFrame *pFrame;
	GRect grBounds;

#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	pFrame = GetFrame( );
	if( pFrame != NULL &&  pFrame->GetVisibleStatus(  ) == TRUE ){
		pFrame->GetBounds( &grBounds );
		/* オブジェクトの左上を原点とする */
		pDC->OffsetOrigin( (short)-pFrame->GetXPosition(), (short)-pFrame->GetYPosition() );

		pFrame->Paint( pDC );

		/* オブジェクトの左上を原点とする */
		pDC->OffsetOrigin( pFrame->GetXPosition(), pFrame->GetYPosition() );
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ウィンドウ追加
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GWindow *pWindow;	:追加するウィンドウオブジェクト
 *
 *	<return>		:	FALSE:追加失敗
 *						TRUE:追加成功
 *
 *	<description>	:	スクリーン上のフレームにウィンドウを追加する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pWindowがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCFrameAnimationScreen::AddWindow( GCWindow *pWindow )
{
#ifdef CHECK_PARAMETER
	if (pWindow == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	GetFrame()->AddChild( (GCBaseWindow*)pWindow );

	return TRUE;
}

/*
 *	<histroy>		:  	1.00	Y.Myoi	関数作成	2005/01/21
 *
 *	<summary>		:	1秒当たりのフレームアニメーション更新フレーム枚数設定処理
 *
 *	<parameter>		:	(i)unsigned char ucFPS;	:FPS
 *
 *	<return>		:	なし
 *
 *	<description>	:	1秒当たりのフレームアニメーション更新フレーム枚数の設定を行う。
 *
 */
void GCFrameAnimationScreen::SetFPS( unsigned char ucFPS )
{
	m_ucFPS = ucFPS;
	m_lFrameAnimationInterval = 1000/ucFPS;
}

/*
 *	<histroy>		:  	1.00	Y.Myoi	関数作成	2005/01/21
 *
 *	<summary>		:	1秒当たりのフレームアニメーション更新フレーム枚数取得処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	1秒当たりのフレームアニメーション更新フレーム枚数
 *
 *	<description>	:	1秒当たりのフレームアニメーション更新フレーム枚数の取得を行う。
 *
 */
unsigned char GCFrameAnimationScreen::GetFPS()
{
	return m_ucFPS;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	アニメーション処理優先度設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned char ucPriority;	:優先度識別
 *
 *	<return>		:	なし
 *
 *	<description>	:	アニメーション処理をコマ数優先とするか時間優先とするかの設定を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCFrameAnimationScreen::SetPriority( unsigned char ucPriority )
{
	m_ucPriority = ucPriority;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	アニメーション処理優先度取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	処理優先度識別
 *
 *	<description>	:	アニメーション処理をコマ数優先とするか時間優先とするかの取得を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
unsigned char GCFrameAnimationScreen::GetPriority()
{
	return m_ucPriority;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フレーム取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	スクリーンが管理するフレームへのポインタ
 *
 *	<description>	:	スクリーンが管理しているフレームのポインタ
 *						を取得する
 */
GCFrame *GCFrameAnimationScreen::GetFrame()
{
	return (GCFrame*)&m_gfafFrame;
}
