#include "gcbasewindow.hpp"
#include "gcscreen.hpp"
#include "gprivate.h"

/*	
 *
 *	<summary>		:	コンストラクタ
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	コンストラクタ
 *						オブジェクトの種類の設定および各メンバ変数の
 *						初期化を行う。
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/17	 孫諾	Ver.1.64.000 - 複数座標値配列へのポインタを初期化
 */
GCBaseWindow::GCBaseWindow()
{
	m_usType = GBASEWINDOW;
	m_usID = 0;
	m_nX = 0;
	m_nY = 0;
	m_nWidth = 0;
	m_nHeight = 0;
	m_ulStyle = 0;
	m_pParent = 0;
	m_pFocusInfo = NULL;

#ifndef	_DISABLE_GLAYER_
	m_ulLayerDrawFlag = 0;
#endif /* _DISABLE_GLAYER_ */


	/* フレームアニメーション用	*/
	m_fTransformBounds = FALSE;
	GDMZeroClear( &m_grTransformBounds, sizeof(GRect) );

	m_pvImageData = NULL;
	m_pvAlphaData = NULL;

	m_nActive = 0;

#if		(_USE_MULTI_COORDINATE_ != 0)
	m_pgbCoords = NULL;			/* 複数座標値配列へのポインタ	*/
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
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
GCBaseWindow::~GCBaseWindow()
{
}

/*
 *	<histroy>		:  1.00          関数作成		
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
 *						GCBaseWindowでは、
 *							GM_PAINT,
 *							GM_MOUSEMOVE,
 *							GM_LBUTTONPRESS,
 *							GM_LBUTTONRELEASE,
 *							GM_KEYPRESS,
 *							GM_KEYRELEASE,
 *							GM_CHAR,
 *							GM_TIMER,
 *							GM_USER,
 *							GM_DELETECHILD,
 *						に対応している。
 *						
 *						汎用イベントの振分処理は、
 *						GCDefMsg( message, method )
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassMP( GCBaseWindow )
	GCDef_GM_PAINT()
#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
	GCDef_GM_MOUSEMOVE()
#endif /* _ENABLE_MOUSEMOVE_ */
	GCDef_GM_LBUTTONPRESS()
	GCDef_GM_LBUTTONRELEASE()
#endif /* _DISABLE_POINTING_DEVICE_ */
	GCDef_GM_KEYPRESS()
	GCDef_GM_KEYRELEASE()
	GCDef_GM_CHAR()
	GCDef_GM_TIMER()
	GCDef_GM_USER()
	GCDef_GM_DELETECHILD()
	GCDef_GM_SETTRANSFORMBOUNDS()
	GCDef_GM_GETTRANSFORMBOUNDS()
	GCDef_GM_GETTRANSFORMCLIENTRECT()
	/* GUIデータベース対応	*/
	GCDef_GM_DB_NOTIFY_UPDATE()
GCEndClassMP()

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	コールバックイベントメッセージプロシージャ
 *
 *	<parameter>			(i)unsigned short usMessage;	イベントメッセージ
 *						(i)unsigned short usID;	子オブジェクトのID
 *						(i)long lLParam;		付加情報下位
 *						(i)long lUParam;		付加情報上位
 *
 *	<return>		:	-1:		対応するイベントが存在しない。
 *						0以上:	イベントに依存
 *
 *	<description>	:	外部からのコールバックメッセージの振り分けを行い、
 *						対応関数の呼び出しを行っている。
 *						GCBaseWindowでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GCDefCBMsg( message, id, method )
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassCBMP( GCBaseWindow )
GCEndClassCBMP();

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	オブジェクトの種類を取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	オブジェクトの種類
 *
 *	<description>	:	オブジェクトの種類を取得する。
 */
unsigned short GCBaseWindow::GetType(){
	return m_usType;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	オブジェクトのIDを取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	オブジェクトのID
 *
 *	<description>	:	オブジェクトのIDを取得する。
 */
unsigned short GCBaseWindow::GetID(){
	return m_usID;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	横方向の位置を取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	横方向の位置
 *
 *	<description>	:	オブジェクトの横方向の位置を取得する。
 */
short GCBaseWindow::GetXPosition()
{
	return m_nX;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	縦方向の位置を取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	縦方向の位置
 *
 *	<description>	:	オブジェクトの縦方向の位置を取得する。
 */
short GCBaseWindow::GetYPosition()
{
	return m_nY;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	位置を取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	点構造体
 *
 *	<description>	:	オブジェクトの位置を点構造体で取得する。
 */
GPoint GCBaseWindow::GetPosition()
{
	GPoint gptPosition;
	GPTSetPoint( &gptPosition, m_nX, m_nY );
	return gptPosition;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	位置を取得
 *
 *	<parameter>		:	(o)GPoint *pPosition;	:格納する点構造体へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの位置を点構造体で取得する。
 *
 *	<exception>		:	pPositionがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCBaseWindow::GetPosition( GPoint *pPosition )
{
#ifdef CHECK_PARAMETER
	if (pPosition == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	GPTSetPoint( pPosition, m_nX, m_nY );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	幅を取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	幅
 *
 *	<description>	:	オブジェクトの幅を取得する。
 */
short GCBaseWindow::GetWidth()
{
	return m_nWidth;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	高さを取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	高さ
 *
 *	<description>	:	オブジェクトの高さを取得する。
 */
short GCBaseWindow::GetHeight()
{
	return m_nHeight;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	大きさを取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	サイズ(点構造体)
 *
 *	<description>	:	オブジェクトの大きさを取得する。
 */
GPoint GCBaseWindow::GetSize()
{
	GPoint gptSize;
	
	GPTSetPoint( &gptSize, m_nWidth, m_nHeight );
	return gptSize;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	大きさを取得
 *
 *	<parameter>		:	(o)GPoint *pSize;	:サイズを格納する点構造体へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの大きさを取得する。
 *
 *	<exception>		:	pSizeがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCBaseWindow::GetSize( GPoint *pSize )
{
#ifdef CHECK_PARAMETER
	if (pSize == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	GPTSetPoint( pSize, m_nWidth, m_nHeight );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	親オブジェクト内での相対位置を設定
 *
 *	<parameter>		:	(i)GRect *pBounds;	:矩形変数へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	親オブジェクト内でのオブジェクトの相対位置を設定する。
 *
 *	<exception>		:	pBoundsがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCBaseWindow::SetBounds( GRect *pBounds )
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
	m_nWidth = (short)min( 32767,pBounds->nXmax - pBounds->nXmin + 1);
	m_nHeight = (short)min( 32767,pBounds->nYmax - pBounds->nYmin + 1);
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	親オブジェクト内での相対位置を取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	矩形領域(GRect)
 *
 *	<description>	:	オブジェクトの親オブジェクト内での相対位置を取得する。
 */
GRect GCBaseWindow::GetBounds()
{
	GRect grBounds;
	GRSetRect( &grBounds, m_nX, m_nY, 
						(short)(m_nX + m_nWidth - 1), (short)(m_nY + m_nHeight - 1) );
	return grBounds;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	親オブジェクト内での相対位置を取得
 *
 *	<parameter>		:	(o)GRect *pBounds;	:外周矩形
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの親オブジェクト内での相対位置を取得する。
 *
 *	<exception>		:	pBoundsがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCBaseWindow::GetBounds( GRect *pBounds )
{
#ifdef CHECK_PARAMETER
	if (pBounds == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	GRSetRect( pBounds, m_nX, m_nY, 
						(short)(m_nX + m_nWidth - 1), (short)(m_nY + m_nHeight - 1) );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域の座標位置を取得
 *
 *	<parameter>		:	(o)GRect *pClinet;	:クライアント領域の座標
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント領域をオブジェクトの左上を
 *						原点として取得する。
 *
 *	<exception>		:	pClientがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCBaseWindow::CalcClientRect( GRect *pClient )
{
#ifdef CHECK_PARAMETER
	if (pClient == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	GRSetRect( pClient, 0, 0, (short)(m_nWidth - 1), (short)(m_nHeight - 1) );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	オブジェクトのクライアント領域取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	矩形領域(GRect)
 *
 *	<description>	:	オブジェクトのクライアント領域を取得する。
 *						オブジェクトの左上を原点として矩形を取得する。
 */
GRect GCBaseWindow::GetClientRect()
{
	GRect grClient;
	
	GRSetRect( &grClient, 0, 0, (short)(m_nWidth - 1), (short)(m_nHeight - 1) );
	return grClient;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	オブジェクトのクライアント領域取得
 *
 *	<parameter>		:	(o)GRect *pClinet;	:クライアント領域
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント領域を取得する。
 *						オブジェクトの左上を原点として矩形を取得する。
 *
 *	<exception>		:	pClientがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCBaseWindow::GetClientRect( GRect *pClient )
{
#ifdef CHECK_PARAMETER
	if (pClient == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	GRSetRect( pClient, 0, 0, (short)(m_nWidth - 1), (short)(m_nHeight - 1) );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント座標をスクリーン座標に変換
 *
 *	<parameter>		:	(i/o)GRect *pRect;	:変換するクライアント座標矩形
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント座標をスクリーン座標に
 *						変換する。
 *
 *	<exception>		:	pRectがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCBaseWindow::ClientToScreen( GRect *pRect )
{
#ifdef CHECK_PARAMETER
	if (pRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	GROffsetRect( pRect, m_nX, m_nY );
	if( m_pParent == NULL )	return;
	m_pParent->ClientToScreen( pRect );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スタイル一括取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	スタイル値
 *
 *	<description>	:	オブジェクトのスタイルを一括で取得する。
 */
unsigned long GCBaseWindow::GetStyle()
{
	return m_ulStyle;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	表示/非表示の状態設定
 *
 *	<parameter>		:	(i)short fStatus;	:表示/非表示の状態
 *												FALSE:	非表示
 *												TRUE:	表示
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの表示/非表示状態を設定する。
 *						表示/非表示を切替えた場合、そのオブジェクトの領域を
 *						再描画領域として登録する。
 */
void GCBaseWindow::SetVisibleStatus( short fStatus )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( GetVisibleStatus() == fStatus ){
		return;
	}
#endif

	SetStyleStatus( GW_STYLE_VISIBLE, fStatus );

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	表示/非表示の状態取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	表示/非表示状態
 *							FALSE:	非表示
 *							TRUE:	表示
 *
 *	<description>	:	オブジェクトの表示/非表示状態を取得する。
 */
short GCBaseWindow::GetVisibleStatus()
{
	return GetStyleStatus( GW_STYLE_VISIBLE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	制御可/制御不可の状態設定
 *
 *	<parameter>		:	(i)short fStatus;	:制御可/制御不可の状態
 *												FALSE:	制御不可
 *												TRUE:	制御可
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの制御可/制御不可状態を設定する。
 *						このフラグでマウス入力及びキー入力による制御
 *						の可/不可を決定する。
 */
void GCBaseWindow::SetEnableStatus( short fStatus )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( GetEnableStatus() == fStatus ){
		return;
	}
#endif
	SetStyleStatus( GW_STYLE_ENABLE, fStatus );

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	制御可/制御不可の状態取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE:	制御不可
 *						TRUE:	制御可
 *
 *	<description>	:	オブジェクトの制御可/制御不可状態を取得する。
 */
short GCBaseWindow::GetEnableStatus()
{
	return GetStyleStatus( GW_STYLE_ENABLE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	入力イベント消費する/入力イベント消費しないの状態設定
 *
 *	<parameter>		:	(i)short fStatus;	:消費する/しないの状態
 *												FALSE:	消費しない
 *												TRUE:	消費する
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトが制御不可状態でのイベント消費
 *						する/しないを設定する。このフラグでこのオブ
 *						ジェクトに対するイベントを消費するかしないか
 *						を制御する。
 */
void GCBaseWindow::SetConsumableStatus( short fStatus )
{
	SetStyleStatus( GW_STYLE_CONSUMABLE, fStatus );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	入力イベント消費する/入力イベント消費しないの状態取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	消費する/しないの状態
 *						FALSE:	消費しない
 *						TRUE:	消費する
 *
 *	<description>	:	入力イベント消費する/入力イベント消費しないの状態を
 *						取得する。
 */
short GCBaseWindow::GetConsumableStatus()
{
	return GetStyleStatus( GW_STYLE_CONSUMABLE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプション表示状態設定
 *
 *	<parameter>		:	(i)short fStatus;	:表示/非表示の状態
 *												FALSE:	表示
 *												TRUE:	非表示
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのキャプション表示の状態を設定する。
 *						この設定に応じて、銘板を持っているオブジェクトは、
 *						銘板の表示/非表示を切り替える。
 */
void GCBaseWindow::SetCaptionStatus( short fStatus )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( GetCaptionStatus() == fStatus ){
		return;
	}
#endif

	SetStyleStatus( GW_STYLE_CAPTION, fStatus );

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプション表示状態取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	キャプション表示状態
 *						FALSE:	表示
 *						TRUE:	非表示
 *
 *	<description>	:	オブジェクトのキャプション表示の状態を取得する。
 */
short GCBaseWindow::GetCaptionStatus()
{
	return GetStyleStatus( GW_STYLE_CAPTION );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス状態設定
 *
 *	<parameter>		:	(i)short fStatus;	:フォーカスあり/なしの状態
 *												FALSE:	フォーカスなし
 *												TRUE:	フォーカスあり
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのフォーカス状態を設定する。
 */
void GCBaseWindow::SetFocusStatus( short fStatus )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( GetFocusStatus() == fStatus ){
		return;
	}
#endif
	SetStyleStatus( GW_STYLE_FOCUS, fStatus );

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス状態取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	フォーカス状態
 *						FALSE:	フォーカスなし
 *						TRUE:	フォーカスあり
 *
 *	<description>	:	オブジェクトのフォーカス状態を取得する。
 */
short GCBaseWindow::GetFocusStatus()
{
	return GetStyleStatus( GW_STYLE_FOCUS );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スタイルの設定
 *
 *	<parameter>		:	(i)unsigned long ulStyle;	:設定するスタイル
 *						(i)short fStatus;			:指定スタイルの状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのスタイルを設定する。
 *						このメソッドでは、設定のみを行うため、再描画が
 *						必要な場合は再描画を行う必要がある。
 */
void GCBaseWindow::SetStyleStatus( unsigned long ulStyle, 
											short fStatus )
{
	if( fStatus == FALSE )
		m_ulStyle &= ~ulStyle;
	else
		m_ulStyle |= ulStyle;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スタイルの取得
 *
 *	<parameter>		:	(i)unsigned long ulStyle;	:取得するスタイル
 *
 *	<return>		:	指定スタイルの状態
 *
 *	<description>	:	オブジェクトの指定スタイルの状態を取得する。
 */
short GCBaseWindow::GetStyleStatus( unsigned long ulStyle )
{	
	if( (m_ulStyle & ulStyle) == 0 )
		return FALSE;
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	親オブジェクトの設定
 *
 *	<parameter>		:	(i)GCBaseWindow *pParent;	:設定する親オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの親オブジェクトを設定する。
 *
 *	<exception>		:	pParentがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCBaseWindow::SetParent( GCBaseWindow *pParent )
{
//#ifdef CHECK_PARAMETER
//	if (pParent == NULL) {
//		int nCondition = 1;
//		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
//		GDSetGlobalError (GERROR_BAD_PARAMETER);
//		return;
//	}
//#endif

	m_pParent = pParent;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	親オブジェクトの取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	NULL:		親オブジェクトなし
 *						NULL以外:	親オブジェクトへのポインタ
 *
 *	<description>	:	オブジェクトに関連付けられている親オブジェクト
 *						を取得する。
 */
GCBaseWindow* GCBaseWindow::GetParent()
{
	return m_pParent;
}

/*
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *
 *	<return>		:	FALSE:	取り込み失敗
 *						TRUE:	取り込み成功
 *
 *	<description>	:	プロパティ設定をオブジェクトの設定として取り込む。
 *
 *	<exception>		:	pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/17	 孫諾	Ver.1.64.000 - 関数改造
 *
 */
short GCBaseWindow::ImportProperty( const GBaseWindowProperty *pImport )
{	
#if		(_USE_MULTI_COORDINATE_ != 0)
	short			nActiveCoordNo	= 0;
	short			nNumCoordinate	= 0;
	unsigned char	ucType			= 0;
	unsigned char	ucPlane			= 0;
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

#ifdef CHECK_PARAMETER
	if (pImport == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	m_usType = pImport->usType;				/* 種類 				*/
	m_usID = pImport->usID;					/* ID				*/
#if		(_USE_MULTI_COORDINATE_ == 0)
	m_nX = pImport->nX;						/* 横位置			*/
	m_nY = pImport->nY;						/* 縦位置			*/
	m_nWidth = pImport->nWidth;				/* 横幅				*/
	m_nHeight = pImport->nHeight;			/* 縦幅				*/
#else /*(_USE_MULTI_COORDINATE_ == 0)*/

	if( pImport->pgbCoords != NULL ) {

		/* GScreenから座標値数と現在アクティブな座標値を取得	*/
		nActiveCoordNo = GCWGetScreen()->GetActiveCoordinate();
		nNumCoordinate = GCWGetScreen()->GetNumCoordinate();

		/* 座標値格納場所を取得し、プロパティからコピー	*/
		GCWGetScreen()->GetMemorySpace( &ucType, &ucPlane );
		m_pgbCoords = ( GBound* )GMMemoryAlloc( ucType, 
												ucPlane, 
												( sizeof( GBound ) * nNumCoordinate ) );
		if( m_pgbCoords == NULL ) {
			/* メモリ取得失敗	*/
			return FALSE;
		}
		GDMMemCopy( m_pgbCoords, 
					pImport->pgbCoords, 
					( sizeof( GBound ) * nNumCoordinate ) );

		m_nX      = pImport->pgbCoords[nActiveCoordNo].nX;		/* 横位置	*/
		m_nY      = pImport->pgbCoords[nActiveCoordNo].nY;		/* 縦位置	*/
		m_nWidth  = pImport->pgbCoords[nActiveCoordNo].nWidth;	/* 横幅		*/
		m_nHeight = pImport->pgbCoords[nActiveCoordNo].nHeight;	/* 縦幅		*/
	}
#endif/*(_USE_MULTI_COORDINATE_ == 0)*/

	m_ulStyle = pImport->ulStyle;			/* 形状				*/
	m_pFocusInfo = pImport->pFocusInfo;		/* フォーカス情報	*/
#ifndef	_DISABLE_GLAYER_
	m_usLayerID = pImport->usLayerID;		/* レイヤID			*/
#endif /* _DISABLE_GLAYER_ */
	return TRUE;
}

/*
 *	<summary>		:	プロパティ設定の排出
 *
 *	<parameter>		:	(o)GBaseWindowProperty *pExport;
 *											:プロパティ構造体へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの設定をプロパティ構造体に排出する。
 *
 *	<exception>		:	pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2005.11.30	  原	Ver.1.62.000 - 複数座標対応コードを追加
 *						2007/01/17	  孫諾	Ver.1.64.000 - 関数改造
 */
void GCBaseWindow::ExportProperty( GBaseWindowProperty *pExport )
{	
#ifdef CHECK_PARAMETER
	if ( pExport == NULL ) {
		int nCondition = 1;
		GABORTERROR ( nCondition, GERROR_BAD_PARAMETER );
		GDSetGlobalError ( GERROR_BAD_PARAMETER );
		return;
	}
#endif

	pExport->usType = m_usType;				/* 種類 				*/
	pExport->usID = m_usID;					/* ID				*/
#if		(_USE_MULTI_COORDINATE_ == 0)
	pExport->nX = m_nX;						/* 横位置			*/
	pExport->nY = m_nY;						/* 縦位置			*/
	pExport->nWidth = m_nWidth;				/* 横幅				*/
	pExport->nHeight = m_nHeight;			/* 縦幅				*/
#else /*(_USE_MULTI_COORDINATE_ == 0)*/
	pExport->pgbCoords = m_pgbCoords;		/* 複数座標値配列へ	*/
											/* のポインタ		*/
#endif/*(_USE_MULTI_COORDINATE_ == 0)*/
	pExport->ulStyle = m_ulStyle;			/* 形状				*/
	pExport->pFocusInfo = m_pFocusInfo;		/* フォーカス情報	*/
#ifndef	_DISABLE_GLAYER_
	pExport->usLayerID = m_usLayerID;		/* レイヤID			*/
#endif /* _DISABLE_GLAYER_ */
}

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
 *
 *	<exception>		:	pParentがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCBaseWindow::Create( GCBaseWindow *pParent )
{
//#ifdef CHECK_PARAMETER
//	if (pParent == NULL) {
//		int nCondition = 1;
//		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
//		GDSetGlobalError (GERROR_BAD_PARAMETER);
//		return FALSE;
//	}
//#endif

	/* 親オブジェクトの設定 */
	SetParent( pParent );
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
	
	return TRUE;
}

/*
 *
 *	<summary>		:	削除処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの削除処理を行う。
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/17	 孫諾	Ver.1.64.000 - 関数改造
 */
void GCBaseWindow::Delete()
{

#if		(_USE_MULTI_COORDINATE_ != 0)
	unsigned char ucType	= 0;
	unsigned char ucPlane	= 0;
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

	/* イメージデータ領域開放 */
	if( m_pvImageData != NULL )
	{
		GMMemoryFree( GMEM_SPACE_USER, 0, m_pvImageData );
		m_pvImageData = NULL;
	}
	/* α値データ領域開放 */
	if( m_pvAlphaData != NULL )
	{
		GMMemoryFree( GMEM_SPACE_USER, 0, m_pvAlphaData );
		m_pvAlphaData = NULL;
	}

	/* フォーカスを持っていた場合、フォーカスを消滅させる */
	if( GCWGetScreen()->GetFocus() == this )
	{
		GCWGetScreen()->ChangeFocus( NULL );
	}

	/* KeyPressオブジェクトとして登録されている場合消滅させる */
	if( GCWGetScreen()->GetKeyPressObject() == this )
	{
		GCWGetScreen()->ChangeKeyPressObject( NULL );
	}


#if		(_USE_MULTI_COORDINATE_ != 0)
	/* 座標値テーブル開放	*/
	if( m_pgbCoords != NULL ) {
		GCWGetScreen()->GetMemorySpace( &ucType, &ucPlane );
		GMMemoryFree( ucType, ucPlane, m_pgbCoords );
		m_pgbCoords = NULL;
	}
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

	GEClearTargetEvent( this );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	描画処理
 *
 *	<parameter>		:	(i)GCWDC *pDC:	;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのGM_PAINTメッセージに対する描画処理
 *						を行う。GCBaseWindowクラスでは、特にクライアント
 *						領域と非クライアント領域の区別がないため、クライ
 *						アント領域の描画呼び出しのみを行う。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCBaseWindow::Paint( GCWDC *pDC )
{
#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

#ifndef	_DISABLE_GLAYER_
	// レイヤー対応 2005.01.25 >>
//	if( GCWGetScreen()->GetLayerStatus() == TRUE && pDC->GetLayer() != m_usLayerID ){
	if( GCWGetScreen()->GetLayerStatus() == TRUE &&
		pDC->GetLayer() != 0xFFFF &&
		pDC->GetLayer() != m_usLayerID ){
	// レイヤー対応 2005.01.25 <<
		return;
	}
#endif /* _DISABLE_GLAYER_ */

	OnDraw( pDC );

	if( m_nActive == 0 ){
		m_nActive = 1;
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
 *						GCBaseWindowクラスでは、特にクライアント領域と非
 *						クライアント領域の区別がないため、クライアント
 *						領域の呼び出しのみ行われる。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCBaseWindow::OnDraw( GCWDC *pDC )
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
 *	<summary>		:	非クライアント領域描画処理
 *
 *	<parameter>		:	(i)GCWDC *pDC:	;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの非クライアント領域の描画処理を行う。
 *						GCBaseWindowクラスでは、特にクライアント領域と非
 *						クライアント領域の区別がないため、非クライアント
 *						領域の呼び出しは行わない。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCBaseWindow::OnNcDraw( GCWDC *pDC )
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
 *						(i)short fErase;		:背景描画有無
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント座標での再描画領域を
 *						登録する。fEraseにより背景の再描画の有無を選択
 *						する。
 *
 *	<exception>		:	pRefreshRectがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCBaseWindow::AddRefreshRect(	GRect *pRefreshRect, 
									short fErase )
{
	GRect grRefresh;
	GCBaseWindow *pParent;
	GPoint gptPos;

//#ifdef CHECK_PARAMETER
//	if (pRefreshRect == NULL) {
//		int nCondition = 1;
//		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
//		GDSetGlobalError (GERROR_BAD_PARAMETER);
//		return;
//	}
//#endif


	if( MessageProcedure( GM_GETTRANSFORMCLIENTRECT, (long)&grRefresh, 0 ) == TRUE ){
		SetStyleStatus( GW_STYLE_REDRAW, TRUE );
		SetStyleStatus( GW_STYLE_DRAWFORCE, TRUE );
		fErase = GW_REFRESH_BGERASE;
#ifndef	_DISABLE_GLAYER_
		if( GCWGetScreen()->GetLayerStatus() == TRUE ){
			m_ulLayerDrawFlag |= 0x0000FFFF; 
			m_ulLayerDrawFlag |= 0xFFFF0000; 
		}
#endif /* _DISABLE_GLAYER_ */
	}else{
		SetStyleStatus( GW_STYLE_REDRAW, TRUE );
		if( fErase != GW_REFRESH_BGNOERASE ){
			SetStyleStatus( GW_STYLE_DRAWFORCE, TRUE );
		}
#ifndef	_DISABLE_GLAYER_
		if( GCWGetScreen()->GetLayerStatus() == TRUE ){
			m_ulLayerDrawFlag |= 0x0000FFFF; 
			if( fErase != GW_REFRESH_BGNOERASE ){
				m_ulLayerDrawFlag |= 0xFFFF0000; 
			}
		}
#endif /* _DISABLE_GLAYER_ */
	}

	if( pRefreshRect == NULL ){
		if( MessageProcedure( GM_GETTRANSFORMCLIENTRECT, (long)&grRefresh, 0 ) == FALSE ){
			grRefresh = GetClientRect();
		}
	}else{
		grRefresh = *pRefreshRect;
	}

#ifdef _OLD_REFRESH_
	ClientToScreen( &grRefresh );
	GCWGetScreen()->AddRefreshRect( &grRefresh, fErase );
#else
#ifndef	_DISABLE_GLAYER_
	if( GCWGetScreen()->GetLayerStatus() == FALSE ){
#endif /* _DISABLE_GLAYER_ */
		pParent = GetParent();
		if( pParent != NULL ){
			GetPosition( &gptPos );
			GROffsetRect( &grRefresh, gptPos.nX, gptPos.nY );
			GetParent()->AddDirtyRect( &grRefresh, fErase );
		}
#ifndef	_DISABLE_GLAYER_
	}else{
		pParent = GetParent();
		if( pParent != NULL ){
			GetPosition( &gptPos );
			GROffsetRect( &grRefresh, gptPos.nX, gptPos.nY );
			GetParent()->AddDirtyRectLayer( m_usLayerID, &grRefresh, fErase );
		}
	}
#endif /* _DISABLE_GLAYER_ */
#endif
}

#ifndef _DISABLE_POINTING_DEVICE_
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	マウスイベント消費しない
 *						TRUE:	マウスイベント消費する
 *
 *	<description>	:	オブジェクトに対する左マウスボタンプレス処理を
 *						行う。クライアント領域に対する左マウスボタンプレス処
 *						理が呼ばれる。
 *						マウスイベントを消費しない場合にはFALSEを、
 *						マウスイベントを消費する場合にはTRUEを返す。
 */
long GCBaseWindow::LButtonPress(	unsigned long ulStatus, 
									GPoint gptPoint )
{
	return OnLButtonPress( ulStatus, gptPoint );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	マウスイベント消費しない
 *						TRUE:	マウスイベント消費する
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。
 *						マウスイベントを消費しない場合にはFALSEを、
 *						マウスイベントを消費する場合にはTRUEを返す。
 */
long GCBaseWindow::OnLButtonPress(	unsigned long ulStatus, 
									GPoint gptPoint )
{
	return FALSE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	非クライアント領域左マウスボタンプレス処理(非公開)
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	マウスイベント消費しない
 *						TRUE:	マウスイベント消費する
 *
 *	<description>	:	オブジェクトの非クライアント領域に対する左マウス
 *						ボタンプレス処理を行う。
 *						マウスイベントを消費するしない場合にはFALSEを、
 *						マウスイベントを消費しない場合にはTRUEを返す。
 */
long GCBaseWindow::OnNcLButtonPress(	unsigned long ulStatus, 
										GPoint gptPoint )
{
	return FALSE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	左マウスボタンリリース処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対する左マウスボタンリリース処理を行う。
 *						クライアント領域に対する左マウスボタンリリース処理が
 *						呼ばれる。
 */
void GCBaseWindow::LButtonRelease(	unsigned long ulStatus, 
									GPoint gptPoint )
{
	OnLButtonRelease( ulStatus, gptPoint );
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
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンリリース処理を行う。
 */
void GCBaseWindow::OnLButtonRelease(	unsigned long ulStatus, 
										GPoint gptPoint )
{
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	非クライアント領域左マウスボタンリリース処理(非公開)
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの非クライアント領域に対する左マウス
 *						ボタンリリース処理を行う。
 */
void GCBaseWindow::OnNcLButtonRelease(	unsigned long ulStatus, 
										GPoint gptPoint )
{
}

#ifdef _ENABLE_MOUSEMOVE_
/*
 *	<histroy>		:  1.00          関数作成		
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
 */
long GCBaseWindow::MouseMove(	long ulStatus, 
								GPoint gptPoint )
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
 *	<description>	:	オブジェクトのクライアント領域に対するポインティング
 *						デバイス移動処理を行う。
 */
long GCBaseWindow::OnMouseMove( long ulStatus, 
								GPoint gptPoint )
{
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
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
 */
long GCBaseWindow::OnNcMouseMove(	long ulStatus, 
									GPoint gptPoint )
{
	return TRUE;
}
#endif /* _ENABLE_MOUSEMOVE_ */

#ifdef _ENABLE_RBUTTON_
/*
 *
 *	<summary>		:	右マウスボタンプレス処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;			:ポインティングデバイスの座標位置
 *						
 *
 *	<return>		:	FALSE:	マウスイベント消費しない
 *						TRUE:	マウスイベント消費する
 *
 *	<description>	:	オブジェクトに対する右マウスボタンプレス処理を行う。
 *						クライアント領域に対する右マウスボタンプレス処理が
 *						呼ばれる。
 *						マウスイベントを消費しない場合にはFALSEを、
 *						マウスイベントを消費する場合にはTRUEを返す。
 *
 *	<exception>		:	
 *						
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成						
 */
long GCBaseWindow::RButtonPress( unsigned long ulStatus, GPoint gptPoint )
{
	return OnRButtonPress( ulStatus, gptPoint );
}


/*
 *
 *	<summary>		:	クライアント領域右マウスボタンプレス処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *						
 *
 *	<return>		:	FALSE:	マウスイベント消費しない
 *						TRUE:	マウスイベント消費する
 *
 *	<description>	:	オブジェクトのクライアント領域に対する右マウス
 *						ボタンプレス処理を行う。
 *						マウスイベントを消費しない場合にはFALSEを、
 *						マウスイベントを消費する場合にはTRUEを返す。
 *
 *	<exception>		:	
 *						
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成	
 */
long GCBaseWindow::OnRButtonPress( unsigned long ulStatus, GPoint gptPoint )
{
	return FALSE;
}


/*
 *
 *	<summary>		:	非クライアント領域右マウスボタンプレス処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *						
 *
 *	<return>		:	FALSE:	マウスイベント消費しない
 *						TRUE:	マウスイベント消費する
 *
 *	<description>	:	オブジェクトの非クライアント領域に対する右マウス
 *						ボタンプレス処理を行う。
 *						マウスイベントを消費するしない場合にはFALSEを、
 *						マウスイベントを消費しない場合にはTRUEを返す。
 *
 *	<exception>		:	
 *						
 *						
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成	
 */
long GCBaseWindow::OnNcRButtonPress( unsigned long ulStatus, GPoint gptPoint )
{
	return FALSE;
}


 /*
 *
 *	<summary>		:	右マウスボタンリリース処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *						
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対する右マウスボタンリリース処理を行う。
 *						クライアント領域に対する右マウスボタンリリース処理が
 *						呼ばれる。
 *
 *	<exception>		:	
 *						
 *						
 *　	histroy>		:	作成/改定日	 担当者	改定内容
 *							2007/01/18	 孫諾	Ver.1.64.000 - 新規作成	
 */
void GCBaseWindow::RButtonRelease( unsigned long ulStatus, GPoint gptPoint )
{
	OnRButtonRelease( ulStatus, gptPoint );
}


 /*
 *
 *	<summary>		:	クライアント領域右マウスボタンリリース処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *						
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント領域に対する右マウス
 *						ボタンリリース処理を行う。
 *
 *	<exception>		:	
 *						
 *						
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成	
 */
void GCBaseWindow::OnRButtonRelease( unsigned long ulStatus, GPoint gptPoint )
{
	return;
}


/*
 *
 *	<summary>		:	非クライアント領域右マウスボタンリリース処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *						
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの非クライアント領域に対する右マウス
 *						ボタンリリース処理を行う。
 *
 *	<exception>		:	
 *						
 *		
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成	
 */
void GCBaseWindow::OnNcRButtonRelease( unsigned long ulStatus, GPoint gptPoint )
{
	return;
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
 *	<return>		:	FALSE:	キーイベント消費しない
 *						TRUE:	キーイベント消費する
 *
 *	<description>	:	オブジェクトに対するキープレス処理を行う。
 *						キーイベントを消費しない場合にはFALSEを、
 *						消費する場合にはTRUEを返す。
 */
long GCBaseWindow::KeyPress( 	unsigned short usKeyCode,	
								unsigned long ulStatus )
{
	return FALSE;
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
 */
void GCBaseWindow::KeyRelease( 	unsigned short usKeyCode,	
								unsigned long ulStatus )
{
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
 */
void GCBaseWindow::SetFocus( )
{
	GCBaseWindow *pParent;

	SetFocusStatus( TRUE );

	/* 親オブジェクトに子オブジェクトがフォーカスを持っていることを通知する */
	pParent = GetParent();
	while( pParent != NULL ){
		pParent->SetStyleStatus( GW_STYLE_FOCUS, TRUE );
		pParent = pParent->GetParent();
	}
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
 */
void GCBaseWindow::KillFocus( )
{
	GCBaseWindow *pParent;

	SetFocusStatus( FALSE );

	/* 親オブジェクトに子オブジェクトがフォーカスを持っていないことを通知する */	pParent = GetParent();
	while( pParent != NULL ){
		pParent->SetFocusStatus( FALSE );
		pParent = pParent->GetParent();
	}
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
 */
void GCBaseWindow::Timer( unsigned short usTimerID )
{
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ユーザ処理
 *
 *	<parameter>		:	(i)long lLParam;	;付随情報(下位)
 *						(i)long lUParam;	;付随情報(上位)
 *
 *	<return>		:	-1:	未対応
 *						>=0:任意
 *
 *	<description>	:	オブジェクトに対するユーザ処理を行う。
 *						無処理。
 */
long GCBaseWindow::User( long lLParam, long lUParam )
{
	long lReturnValue = -1;

	OnUser( lLParam, lUParam, &lReturnValue );

	return lReturnValue;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス移動情報設定
 *
 *	<parameter>		:	(i)GFocusInformation short *pFocusInfo;	
 *												:フォーカス移動情報
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するフォーカス移動情報を設定する。
 *						オブジェクトに対するキー操作でオブジェクトが受け
 *						取らない仮想キーコードの場合は、この設定に従い
 *						フォーカスの移動を行う。
 *
 *	<exception>		:	pFocusInfoがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCBaseWindow::SetFocusInformation( GFocusInformation *pFocusInfo )
{
#ifdef CHECK_PARAMETER
	if (pFocusInfo == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	m_pFocusInfo = pFocusInfo;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス移動情報取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	フォーカス移動情報へのポインタ
 *
 *	<description>	:	オブジェクトに対するフォーカス移動情報を取得する。
 *						オブジェクトに対するキー操作でオブジェクトが受け
 *						取らない仮想キーコードの場合は、この設定に従い
 *						フォーカスの移動を行う。
 */
GFocusInformation *GCBaseWindow::GetFocusInformation()
{
	return m_pFocusInfo;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	文字入力処理
 *
 *	<parameter>		:	unsigned short usCharCode;	:文字コード
 *						unsigned long ulStatus;		:状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対する文字入力処理を行う。
 *						文字コードとして1バイト分の文字がusCharCode
 *						に設定されている場合には、半角文字として処理し
 *						2バイト分の文字が設定されている場合には全角文字
 *						として処理する。
 */
void GCBaseWindow::Char( unsigned short usCharCode, unsigned long ulStatus )
{
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	オブジェクト終了処理要求発行
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	関連付けされている親オブジェクトに対し、
 *						自オブジェクトの終了処理要求を発行する。
 */
void GCBaseWindow::Close()
{
	GCBaseWindow *pParent;

	pParent = GetParent();
	GESetEvent( GECreateEventMessage( GM_DELETECHILD, pParent, 
											(long)this, 0 ), FALSE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	子オブジェクト削除処理
 *
 *	<parameter>		:	GCBaseWindow *pChild:	;削除する子オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	関連付けされている子オブジェクトに対し、
 *						削除処理を実施する。
 *
 *	<exception>		:	pChildがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCBaseWindow::DeleteChild( GCBaseWindow *pChild )
{
#ifdef CHECK_PARAMETER
	if (pChild == NULL) {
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
 *	<summary>		:	メモリ情報設定
 *
 *	<parameter>		:	unsigned char ucType;	:メモリ管理情報種類
 *						unsigned char ucPlane;	:メモリ管理情報プレーン	
 *
 *	<return>		:	なし
 *
 *	<description>	:	本オブジェクトで使用するメモリ管理情報を設定する。
 *
 */
void GCBaseWindow::SetMemorySpace( unsigned char ucType, unsigned char ucPlane )
{
	m_ucMemorySpaceType = ucType;
	m_ucMemorySpacePlane = ucPlane;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	メモリ情報取得
 *
 *	<parameter>		:	unsigned char *ucType;	:メモリ管理情報種類
 *						unsigned char *ucPlane;	:メモリ管理情報プレーン	
 *
 *	<return>		:	なし
 *
 *	<description>	:	本オブジェクトで使用するメモリ管理取得を設定する。
 *
 */
void GCBaseWindow::GetMemorySpace( unsigned char *ucType, unsigned char *ucPlane )
{
#ifdef CHECK_PARAMETER
	if (ucType == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifdef CHECK_PARAMETER
	if (ucPlane == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
	*ucType = m_ucMemorySpaceType;
	*ucPlane = m_ucMemorySpacePlane;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	メモリ取得
 *
 *	<parameter>		:	size_t stAllocateBlock;	:取得メモリサイズ
 *
 *	<return>		:	NULL:取得失敗
 *						NULL以外:取得したメモリへのポインタ
 *
 *	<description>	:	オブジェクトで使用するメモリを確保する。
 *
 */
#ifdef ENABLE_EXCEPTION
void *GCBaseWindow::operator new( size_t stAllocateBlock ) throw()
#else
void *GCBaseWindow::operator new( size_t stAllocateBlock )
#endif
{
	unsigned char ucType,ucPlane;
	GCWGetScreen()->GetMemorySpace( &ucType, &ucPlane );
	return GMMemoryAlloc( ucType, ucPlane, stAllocateBlock );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	メモリ解放
 *
 *	<parameter>		:	void *pvMem;	:解放するメモリ
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトで使用したメモリを解放する。
 *
 */
void GCBaseWindow::operator delete( void *pvMem )
{
	unsigned char ucType,ucPlane;
	GCWGetScreen()->GetMemorySpace( &ucType, &ucPlane );
    GMMemoryFree( ucType, ucPlane, pvMem );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	強制描画状態設定
 *
 *	<parameter>		:	(i)short fStatus;	:強制描画の状態
 *												FALSE:	強制描画なし
 *												TRUE:	強制描画あり
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの強制描画の状態を設定する。
 */
void GCBaseWindow::SetDrawForceStatus( short fStatus )
{
	SetStyleStatus( GW_STYLE_DRAWFORCE, fStatus );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	強制描画状態取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	強制描画状態
 *							FALSE:	強制描画なし
 *							TRUE:	強制描画あり
 *
 *	<description>	:	オブジェクトの強制描画状態を取得する。
 */
short GCBaseWindow::GetDrawForceStatus()
{
	return GetStyleStatus( GW_STYLE_DRAWFORCE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	再描画状態設定
 *
 *	<parameter>		:	(i)short fStatus;	:再描画の状態
 *												FALSE:	再描画なし
 *												TRUE:	再描画あり
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの再描画の状態を設定する。
 */
void GCBaseWindow::SetRedrawStatus( short fStatus )
{
	SetStyleStatus( GW_STYLE_REDRAW, fStatus );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	再描画状態取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	再描画状態
 *							FALSE:	再描画なし
 *							TRUE:	再描画あり
 *
 *	<description>	:	オブジェクトの強制描画状態を取得する。
 */
short GCBaseWindow::GetRedrawStatus()
{
	return GetStyleStatus( GW_STYLE_REDRAW );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	描画状態クリア
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの描画状態をクリアする。
 */
void GCBaseWindow::ClearDrawStatus()
{
	SetRedrawStatus( FALSE );
	SetDrawForceStatus( FALSE );

#ifndef	_DISABLE_GLAYER_
	m_ulLayerDrawFlag = 0;
#endif /* _DISABLE_GLAYER_ */
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域再描画領域登録(内部処理関数)
 *
 *	<parameter>		:	(i)GRect *pRefreshRect;	:再描画を行う領域
 *													(クライアント座標)
 *						(i)short fErase;		:背景描画有無
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント座標での再描画領域を
 *						登録する。fEraseにより背景の再描画の有無を選択
 *						する。
 *
 *	<exception>		:	pRefreshRectがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCBaseWindow::AddDirtyRect(	GRect *pRefreshRect, 
									short fErase )
{
	GRect grRefresh;
	GPoint gptPos;
	GCBaseWindow *pParent;

	SetStyleStatus( GW_STYLE_REDRAW, TRUE );
	if( fErase != GW_REFRESH_BGNOERASE ){
		SetStyleStatus( GW_STYLE_DRAWFORCE, TRUE );
	}

	if( pRefreshRect == NULL ){
		grRefresh = GetClientRect();
	}else{
		grRefresh = *pRefreshRect;
	}

	pParent = GetParent();
	if( pParent != NULL ){
		GetPosition( &gptPos );
		GROffsetRect( &grRefresh, gptPos.nX, gptPos.nY );
		GetParent()->AddDirtyRect( &grRefresh, fErase );
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	タイマ双方向リストの直前のオブジェクトの設定
 *
 *	<parameter>		:	(i)GCBaseWindow *pbwPrev;	:設定するオブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの内部に保持するタイマ双方向リスト
 *						に直前のリストのオブジェクトを設定する。
 */
void GCBaseWindow::SetPrevTimerObject( GCBaseWindow *pbwPrev )
{
	m_gcbwPrevTimerObject = pbwPrev;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	タイマ双方向リストの直前のオブジェクトの取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	タイマ双方向リストの直前のオブジェクト
 *						NULL:設定なし
 *						NULL以外:直前のオブジェクトへのポインタ
 *
 *	<description>	:	オブジェクトの内部に保持するタイマ双方向リスト
 *						に直前のリストのオブジェクトを取得する。
 */
GCBaseWindow* GCBaseWindow::GetPrevTimerObject()
{
	return m_gcbwPrevTimerObject;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	タイマ双方向リストの直後のオブジェクトの設定
 *
 *	<parameter>		:	(i)GCBaseWindow *pbwNext;	:設定するオブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの内部に保持するタイマ双方向リスト
 *						に直後のリストのオブジェクトを設定する。
 */
void GCBaseWindow::SetNextTimerObject( GCBaseWindow *pbwNext  )
{
	m_gcbwNextTimerObject = pbwNext;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	タイマ双方向リストの直後のオブジェクトの取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	タイマ双方向リストの直後のオブジェクト
 *						NULL:設定なし
 *						NULL以外:直前のオブジェクトへのポインタ
 *
 *	<description>	:	オブジェクトの内部に保持するタイマ双方向リスト
 *						に直後のリストのオブジェクトを取得する。
 */
GCBaseWindow* GCBaseWindow::GetNextTimerObject()
{
	return m_gcbwNextTimerObject;
}

#ifndef	_DISABLE_GLAYER_
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域再描画領域登録(内部処理関数)
 *
 *	<parameter>		:	(i)unsigned short usLayerID;	:対象レイヤ
 *						(i)GRect *pRefreshRect;	:再描画を行う領域
 *													(クライアント座標)
 *						(i)short fErase;		:背景描画有無
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント座標での再描画領域を
 *						登録する。fEraseにより背景の再描画の有無を選択
 *						する。
 *
 *	<exception>		:	pRefreshRectがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCBaseWindow::AddDirtyRectLayer(	unsigned short usLayerID, 
										GRect *pRefreshRect, 
										short fErase )
{
	GRect grRefresh;
	GPoint gptPos;
	GCBaseWindow *pParent;

	SetRedrawStatusLayer( usLayerID, TRUE );
	if( fErase != GW_REFRESH_BGNOERASE ){
		SetDrawForceStatusLayer( usLayerID, TRUE );
	}

	if( pRefreshRect == NULL ){
		grRefresh = GetClientRect();
	}else{
		grRefresh = *pRefreshRect;
	}

	pParent = GetParent();
	if( pParent != NULL ){
		GetPosition( &gptPos );
		GROffsetRect( &grRefresh, gptPos.nX, gptPos.nY );
		GetParent()->AddDirtyRectLayer( usLayerID, &grRefresh, fErase );
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	強制描画状態設定
 *
 *	<parameter>		:	(i)unsigned short usLayerID;	:対象レイヤ
 *						(i)short fStatus;	:強制描画の状態
 *												FALSE:	強制描画なし
 *												TRUE:	強制描画あり
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの強制描画の状態を設定する。
 */
void GCBaseWindow::SetDrawForceStatusLayer( unsigned short usLayerID, short nStatus )
{
	unsigned long ulDrawForce =	0x00010000;
	if( nStatus == TRUE ){
		m_ulLayerDrawFlag = (m_ulLayerDrawFlag & (~(ulDrawForce << ( usLayerID - 1 )))) | ( ulDrawForce << ( usLayerID - 1 ) );
	}else{
		m_ulLayerDrawFlag = (m_ulLayerDrawFlag & (~(ulDrawForce << ( usLayerID - 1 ))));
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	強制描画状態取得
 *
 *	<parameter>		:	(i)unsigned short usLayerID;	:対象レイヤ
 *
 *	<return>		:	強制描画状態
 *							FALSE:	強制描画なし
 *							TRUE:	強制描画あり
 *
 *	<description>	:	オブジェクトの強制描画状態を取得する。
 */
short GCBaseWindow::GetDrawForceStatusLayer( unsigned short usLayerID )
{
	unsigned long ulDrawForce =	0x00010000;
	if( m_ulLayerDrawFlag & (ulDrawForce << ( usLayerID - 1 )) ){
		return TRUE;
	}
	return FALSE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	再描画状態設定
 *
 *	<parameter>		:	(i)unsigned short usLayerID;	:対象レイヤ
 *						(i)short fStatus;	:再描画の状態
 *												FALSE:	再描画なし
 *												TRUE:	再描画あり
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの再描画の状態を設定する。
 */
void GCBaseWindow::SetRedrawStatusLayer( unsigned short usLayerID, short nStatus )
{
	unsigned long ulRedraw =	0x00000001;
	if( nStatus == TRUE ){
		m_ulLayerDrawFlag = (m_ulLayerDrawFlag & (~(ulRedraw << ( usLayerID - 1 )))) | ( ulRedraw << ( usLayerID - 1 ) );
	}else{
		m_ulLayerDrawFlag = (m_ulLayerDrawFlag & (~(ulRedraw << ( usLayerID - 1 ))));
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	再描画状態取得
 *
 *	<parameter>		:	(i)unsigned short usLayerID;	:対象レイヤ
 *
 *	<return>		:	再描画状態
 *							FALSE:	再描画なし
 *							TRUE:	再描画あり
 *
 *	<description>	:	オブジェクトの強制描画状態を取得する。
 */
short GCBaseWindow::GetRedrawStatusLayer( unsigned short usLayerID )
{
	unsigned long ulRedraw =	0x00000001;
	if( m_ulLayerDrawFlag & (ulRedraw << ( usLayerID - 1 )) ){
		return TRUE;
	}
	return FALSE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	レイヤID設定
 *
 *	<parameter>		:	(i)unsigned short usLayerID;	:レイヤID
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのレイヤIDを設定する。
 */
void GCBaseWindow::SetLayerID( unsigned short usLayerID )
{
	m_usLayerID = usLayerID;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	レイヤID取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	レイヤID
 *
 *	<description>	:	オブジェクトのレイヤIDを取得する。
 */
unsigned short GCBaseWindow::GetLayerID()
{
	return m_usLayerID;
}
#endif /* _DISABLE_GLAYER_ */


short GCBaseWindow::SetTransformBounds( GRect *pRect )
{
	m_fTransformBounds = TRUE;
	memcpy( &m_grTransformBounds, pRect, sizeof(GRect) );
	return m_fTransformBounds;
}


short GCBaseWindow::GetTransformBounds( GRect *pRect )
{
	memcpy( pRect, &m_grTransformBounds, sizeof(GRect) );
	return m_fTransformBounds;
}


/*
 *	<histroy>		:	2005.03.01	K. Hara
 *						- 原点座標がかならず0になっていたのでエフェクト結果が
 *						  反映されるよう修正（回転・傾斜等のアニメーション時に
 *						  クリッピング範囲がずれる不具合に対応）
 *
 */
short GCBaseWindow::GetTransformClientRect( GRect *pRect )
{
	*pRect = m_grTransformBounds;
	GROffsetRect( pRect, (-m_nX), (-m_nY) );

	return m_fTransformBounds;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	描画イメージデータの保持
 *
 *	<parameter>		:	(i)HGVRAM hGVram			:　VRAMハンドル
 *						(i)GBitBltSrc tBitBltSrc	:　アニメーション用BitBlt元パラメータ
 *
 *
 *	<return>		:	NULL以外	：　保持成功
 *						NULL		：	保持失敗（メモリ不足等）
 *
 *	<description>	:	フレームバッファ上に描画されているコントロールのイメージを
 *						GENIFA2が管理するヒープメモリ上にコピーし、
 *						オブジェクト内で保持する。
 *
 *	<exception>		:	hGVramがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *
 */
void *GCBaseWindow::HoldImageData(HGVRAM hGVram, GBitBltSrc tBitBltSrc)
{
	short	nLoop;
	void	*pSrcImage;
	void	*pDstImage;
	void	*pSrcAlpha;
	void	*pDstAlpha;
	char	nBpp;

#ifdef CHECK_PARAMETER
	if (hGVram == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return NULL;
	}
#endif
	nBpp = hGVram->nBitsPerPixel / 8;

	/* イメージデータ領域確保 */
	m_pvImageData = (void *)GMMemoryAlloc(GMEM_SPACE_USER, 0, (tBitBltSrc.nDrawHeight * tBitBltSrc.nDrawWidth * nBpp));
	if( m_pvImageData == NULL ){
/*#ifdef CHECK_MEM
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
#endif*/
		return NULL;
	}

	/* α値データ領域確保 */
	m_pvAlphaData = (void *)GMMemoryAlloc(GMEM_SPACE_USER, 0, (tBitBltSrc.nDrawHeight * tBitBltSrc.nDrawWidth));
	if( m_pvAlphaData == NULL ){
/*#ifdef CHECK_MEM
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
#endif*/
		GMMemoryFree(GMEM_SPACE_USER, 0, m_pvImageData);
		m_pvImageData = NULL;
		return NULL;
	}

	for(nLoop = 0 ; nLoop < tBitBltSrc.nDrawHeight ; nLoop++)
	{
		/* イメージデータ保持 */
		pSrcImage = hGVram->pcFrameBuffer + (nLoop * hGVram->nWidth * nBpp);
		pDstImage = (unsigned char *)m_pvImageData + (nLoop * tBitBltSrc.nDrawWidth * nBpp);
		memcpy(pDstImage, pSrcImage, (tBitBltSrc.nDrawWidth * nBpp));

		/* α値データ保持 */
		pSrcAlpha = hGVram->pcAlphaFrameBuffer + (nLoop * hGVram->nWidth);
		pDstAlpha = (unsigned char *)m_pvAlphaData + (nLoop * tBitBltSrc.nDrawWidth);
		memcpy(pDstAlpha, pSrcAlpha, tBitBltSrc.nDrawWidth);
	}

	return m_pvImageData;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	描画イメージデータの取得
 *
 *	<parameter>		:	(i)HGVRAM hGVram			:　VRAMハンドル
 *						(i)GBitBltSrc tBitBltSrc	:　アニメーション用BitBlt元パラメータ
 *
 *
 *	<return>		:	NULL以外	：　保持データ有り
 *						NULL		：	保持データ無し
 *
 *	<description>	:	コントロールオブジェクト内に保持されている
 *						描画結果のイメージを呼び出し元に返却する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						hGVramがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *
 */
void *GCBaseWindow::GetImageData(HGVRAM hGVram, GBitBltSrc tBitBltSrc)
{
	short	nLoop;
	void	*pSrcImage;
	void	*pDstImage;
	void	*pSrcAlpha;
	void	*pDstAlpha;
	char	nBpp;
	
#ifdef CHECK_PARAMETER
	if (hGVram == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return NULL;
	}
#endif
	nBpp = hGVram->nBitsPerPixel / 8;

	if((m_pvImageData != NULL) && (m_pvAlphaData != NULL))
	{
		for(nLoop = 0 ; nLoop < tBitBltSrc.nDrawHeight ; nLoop++)
		{
			/* イメージデータ取得 */
			pDstImage = hGVram->pcFrameBuffer + (nLoop * hGVram->nWidth * nBpp);
			pSrcImage = (unsigned char *)m_pvImageData + (nLoop * tBitBltSrc.nDrawWidth * nBpp);
			memcpy(pDstImage, pSrcImage, (tBitBltSrc.nDrawWidth * nBpp));

			/* α値データ取得 */
			pDstAlpha = hGVram->pcAlphaFrameBuffer + (nLoop * hGVram->nWidth);
			pSrcAlpha = (unsigned char *)m_pvAlphaData + (nLoop * tBitBltSrc.nDrawWidth);
			memcpy(pDstAlpha, pSrcAlpha, tBitBltSrc.nDrawWidth);
		}
	}

	return m_pvImageData;
}

/*
 *	<histroy>		:  1.60          関数作成
 *
 *	<summary>		:	描画イメージデータの破棄
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	コントロールオブジェクト内に保持されている描画結果の
 *						イメージを破棄する。
 *
 */
void GCBaseWindow::CleanImageData(void)
{
	/* イメージデータ領域開放 */
	if(m_pvImageData != NULL) {
		GMMemoryFree(GMEM_SPACE_USER, 0, m_pvImageData);
		m_pvImageData = NULL;
	}

	/* α値データ領域開放 */
	if(m_pvAlphaData != NULL) {
		GMMemoryFree(GMEM_SPACE_USER, 0, m_pvAlphaData);
		m_pvAlphaData = NULL;
	}

	return;
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクト表示後処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの表示処理後に呼び出される関数。
 *						初回表示後の呼び出しか確認し、初回表示時には
 *						OnActiveを呼出す。
 */
void GCBaseWindow::Active()
{
	if( m_nActive == 1 ){
		OnActive();
		m_nActive = 2;
	}
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクト初回表示後コールバック処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの初回表示処理後に呼び出される関数。
 */
void GCBaseWindow::OnActive()
{
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	Active状態設定
 *
 *	<parameter>		:	(i)short nActive:	:アクティブ状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	Active状態を設定する。
 *							0:初回表示未実施
 *							1:初回表示実施、OnActive呼出し未実施
 *							2:初回表示実施、OnActive呼出し実施
 */
void GCBaseWindow::SetActiveStatus( short nActive )
{
	m_nActive = nActive;
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	Active状態取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	Active状態
 *							0:初回表示未実施
 *							1:初回表示実施、OnActive呼出し未実施
 *							2:初回表示実施、OnActive呼出し実施
 *
 *	<description>	:	Active状態を取得する。
 */
short GCBaseWindow::GetActiveStatus()
{
	return m_nActive;
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクトのCreate処理の最後に呼び出されるコールバック関数。
 *
 *	<parameter>		:	(i)GBaseWindow *pParent;	:親オブジェクト
 *						(o)short *pReturnValue;	:Create戻り値格納
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのCreate処理の最後に呼び出されるコールバック処理。
 */
void GCBaseWindow::OnCreate( GCBaseWindow *pParent, short *pReturnValue )
{
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクトのDelete処理の最初に呼び出されるコールバック関数。
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのDelete処理の最初に呼び出されるコールバック関数。
 */
void GCBaseWindow::PreDelete()
{
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクトのKeyPress処理の最初に呼び出されるコールバック関数。
 *
 *	<parameter>		:	(i)unsigned short usKeyCode;	:仮想キーコード
 *						(i)unsigned long ulStatus;		:キー状態
 *						(o)long * pReturnValue;		:KeyPressの戻り値を格納する変数のポインタ
 *
 *	<return>		:	FALSE:	通常処理停止
 *						TRUE:	通常処理継続
 *
 *	<description>	:	オブジェクトのKeyPress処理の最初に呼び出されるコールバック処理。
 *						無処理としTRUEを返して終了。
 */
short GCBaseWindow::PreKeyPress ( unsigned short usKeyCode, unsigned long ulStatus, long *pReturnValue)
{
	return TRUE;
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクトのKeyRelease処理の最初に呼び出されるコールバック関数。
 *
 *	<parameter>		:	(i)unsigned short usKeyCode;	:仮想キーコード
 *						(i)unsigned long ulStatus;		:キー状態
 *
 *	<return>		:	FALSE:	通常処理停止
 *						TRUE:	通常処理継続
 *
 *	<description>	:	オブジェクトのKeyRelease処理の最初に呼び出されるコールバック処理。
 *						無処理としTRUEを返して終了。
 */
short GCBaseWindow::PreKeyRelease( unsigned short usKeyCode, unsigned long ulStatus )
{
	return TRUE;
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクトのUser処理の最後に呼び出されるコールバック関数。
 *
 *	<parameter>		:	(i)long lLParam;		:付加情報
 *						(i)long lUParam;		:付加情報
 *						(o)long * pReturnValue;	:Userの戻り値を格納する変数のポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのUser処理の最後に呼び出されるコールバック処理。
 */
void GCBaseWindow::OnUser( long lLParam, long lUParam, long *pReturnValue )
{
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクトのLButtonPress処理の最初に呼び出されるコールバック関数。
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:状態
 *						(i)GPoint gptPoint;			:座標
 *						(o)long * pReturnValue;		:LButtonPressの戻り値を格納する変数のポインタ
 *
 *	<return>		:	FALSE:	通常処理停止
 *						TRUE:	通常処理継続
 *
 *	<description>	:	オブジェクトのLButtonPress処理の最初に呼び出されるコールバック処理。
 *						無処理としTRUEを返して終了。
 */
short GCBaseWindow::PrePress( unsigned long ulStatus, GPoint gptPoint, long *pReturnValue)
{
	return TRUE;
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクトのLButtonRelease処理の最初に呼び出されるコールバック関数。
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:状態
 *						(i)GPoint gptPoint;			:座標
 *
 *	<return>		:	FALSE:	通常処理停止
 *						TRUE:	通常処理継続
 *
 *	<description>	:	オブジェクトのLButtonRelease処理の最初に呼び出されるコールバック処理。
 *						無処理としTRUEを返して終了。
 */
short GCBaseWindow::PreRelease( unsigned long ulStatus, GPoint gptPoint)
{
	return TRUE;
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクトのPaint処理の最初に呼び出されるコールバック関数。
 *
 *	<parameter>		:	(i)GWDC *pDC;				:描画デバイスコンテキスト
 *
 *	<return>		:	FALSE:	通常処理停止
 *						TRUE:	通常処理継続
 *
 *	<description>	:	オブジェクトのPaint処理の最初に呼び出されるコールバック処理。
 *						無処理としTRUEを返して終了。
 */
short GCBaseWindow::PrePaint( GCWDC *pDC )
{
	return TRUE;
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクトのTimer処理の最後に呼び出されるコールバック関数。
 *
 *	<parameter>		:	(i)unsigned short usTimerID;:タイマID
 *
 *	<return>		:	FALSE:	通常処理停止
 *						TRUE:	通常処理継続
 *
 *	<description>	:	オブジェクトのTimer処理の最後に呼び出されるコールバック処理。
 */
void GCBaseWindow::OnTimer( unsigned short usTimerID )
{
}


#if		(_USE_MULTI_COORDINATE_ != 0)
/*
 *	<summary>		:	表示に使用する座標値の変更
 *
 *	<parameter>		:	(i)short nActive;		:使用する座標値番号(0～255)
 *
 *	<return>		:	TRUE :正常終了
 *						FALSE:異常終了(引数不正)
 *
 *	<description>	:	
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/17	 孫諾	Ver.1.64.000 - 新規作成
 *
 */
short GCBaseWindow::SetActiveCoordinate(short nActive)
{
	if( nActive < 0 || nActive > MAX_NUM_COORDINATE ) {
#ifdef	CHECK_PARAMETER
		int	nCondition = 1;
		GABORTERROR( nCondition, GERROR_BAD_PARAMETER );
		GDSetGlobalError( GERROR_BAD_PARAMETER );
#endif/*CHECK_PARAMETER*/
		/* 異常終了		*/
		return FALSE;
	}

	/* 初期化(インポート)の確認		*/
	if( m_pgbCoords == NULL ) {
		/* 異常終了		*/
		return FALSE;
	}

	/* 座標値を複数座標配列からオブジェクト内にコピーして使用する	*/
	m_nX      = m_pgbCoords[nActive].nX;		/*			*/
	m_nY      = m_pgbCoords[nActive].nY;		/*			*/
	m_nWidth  = m_pgbCoords[nActive].nWidth;	/*			*/
	m_nHeight = m_pgbCoords[nActive].nHeight;	/*			*/

	/* 正常終了		*/
	return TRUE;
}
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/

//  GUIデータベース対応 >>
/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	GUIデータベース更新通知時に呼び出されるコールバック関数。
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	GUIデータベース更新通知時に呼び出されるコールバック関数。
 */
void GCBaseWindow::OnUpdateDB( void* pParam )
{
}
//  GUIデータベース対応 <<

short GCBaseWindow::IsMousePointInBounds( GPoint gptPoint )
{
	GRect grClient;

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

	return GRPointInRect( &gptPoint, &grClient );
}
