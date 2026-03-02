#include "stdlib.h"
#include "gclist.hpp"
#include "gcscreen.hpp"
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
 *						オブジェクトの種類の設定およびリストコントロールの
 *						各メンバ変数の初期化を行う。
 */
GCList::GCList()
{
	m_usType = GLIST;

#ifndef __GDELETE_PROP_BORDER__
	m_usBorderID	= 0;
#endif//__GDELETE_PROP_BORDER__
	m_usFontID		= 0;
	m_gcNormalColor = 0;
#ifndef __GDELETE_PROP_FOCUS__
	m_gcFocusColor = 0;
#endif//__GDELETE_PROP_FOCUS__
#ifndef __GDELETE_PROP_ENABLE__
	m_gcDisableColor = 0;
#endif//__GDELETE_PROP_ENABLE__
	m_ucScrollBarWidth = 0;
	m_gcSelectBarColor = 0;
	m_usMaxListLines = 0;
// 2005.02.04 GScrollBar→GScrollBarExに変更
	m_gcSelectStringColor = 0;			/* 選択行文字色		*/
// 2005.02.04 GScrollBar→GScrollBarExに変更

	GDMZeroClear( &m_gcCaption, sizeof(GCaption));

	m_lSelect = -1;
	m_ucSelectPart = GLIST_PART_NOTHING;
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
GCList::~GCList()
{
	RemoveAllStrings();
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
 *						GCListでは、無処理となる。
 *						
 *						汎用イベントの振分処理は、
 *						GCDefMsg( message, method )
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassMP( GCList )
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
 *						GCListではスクロールバーからのGM_CB_ONSCROLLに
 *						対応している。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GCDefCBMsg( message, id, method )
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassCBMP( GCList )
	GCDefCBMsg( GM_CB_ONSCROLL, 1, OnScroll )
GCEndClassCBMP();

#ifndef __GDELETE_PROP_BORDER__
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	立体枠リソースID設定
 *
 *	<parameter>		:	(i)unsigned short usID;	:立体枠リソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	立体枠のリソースIDを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCList::SetBorderID( unsigned short usID )
{
	GRect grClient;
	GRect grScroll;

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_usBorderID == usID ){
		return;
	}
#endif
	m_usBorderID = usID;

	/* スクロールバーの領域算出	*/
	GetClientRect( &grClient );	
	GetScrollBarRect( &grClient, &grScroll );

	GetScrollBar()->SetBounds( &grScroll );

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	立体枠リソースID取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	立体枠リソースID
 *
 *	<description>	:	立体枠のリソースID設定を取得する。
 */
unsigned short GCList::GetBorderID()
{
	return m_usBorderID;
}
#endif//__GDELETE_PROP_BORDER__

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォントリソースID設定
 *
 *	<parameter>		:	(i)unsigned short usID;	:フォントリソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	フォントのリソースIDを設定する
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCList::SetFontID( unsigned short usID )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_usFontID == usID ){
		return;
	}
#endif
	m_usFontID = usID;
	
	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォントリソースID取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	フォントリソースID
 *
 *	<description>	:	フォントのリソースIDを取得する。
 */
unsigned short GCList::GetFontID()
{
	return m_usFontID;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプション情報設定
 *
 *	<parameter>		:	(i)GCaption *pCaption;	:キャプション情報へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	キャプション情報にpCaptionを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pCaptionがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCList::SetCaption( GCaption *pCaption  )
{
#ifdef CHECK_PARAMETER
	if (pCaption == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	// 2004.08.04 mod by ILC GEN2ALL-37 >>
	// 引数のアドレスが内部変数のアドレスと一致するか確認
	if( &m_gcCaption != pCaption ){
	// 2004.08.04 mod by ILC GEN2ALL-37 <<
	if( (m_gcCaption.gcColor == pCaption->gcColor) &&
		(m_gcCaption.ucHPosition == pCaption->ucHPosition) &&
		(m_gcCaption.ucVPosition == pCaption->ucVPosition) &&
		(m_gcCaption.nLeftMargin == pCaption->nLeftMargin) &&
		(m_gcCaption.nTopMargin == pCaption->nTopMargin) &&
		(m_gcCaption.nRightMargin == pCaption->nRightMargin) &&
		(m_gcCaption.nBottomMargin == pCaption->nBottomMargin)){
		return;
	}
	// 2004.08.04 mod by ILC GEN2ALL-37 >>
	}
	// 2004.08.04 mod by ILC GEN2ALL-37 <<
#endif

	m_gcCaption = *pCaption;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプション情報取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	キャプション情報へのポインタ
 *
 *	<description>	:	キャプション情報の設定を取得する。
 */
GCaption *GCList::GetCaption()
{
	return &m_gcCaption;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	通常時背景色設定
 *
 *	<parameter>		:	(i)GColor gcColor;	:通常時背景色の色コード
 *
 *	<return>		:	なし
 *
 *	<description>	:	通常時の背景色を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCList::SetNormalColor( GColor gcColor )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_gcNormalColor == gcColor ){
		return;
	}
#endif
	m_gcNormalColor = gcColor;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	通常時背景色取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	通常時背景色の色コード
 *
 *	<description>	:	通常時背景色を取得する。
 */
GColor GCList::GetNormalColor()
{
	return m_gcNormalColor;
}

#ifndef __GDELETE_PROP_FOCUS__
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス時背景色設定
 *
 *	<parameter>		:	(i)GColor gcColor;	:フォーカス時背景色の色コード
 *
 *	<return>		:	なし
 *
 *	<description>	:	フォーカス時の背景色を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCList::SetFocusColor( GColor gcColor )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_gcFocusColor == gcColor ){
		return;
	}
#endif
	m_gcFocusColor = gcColor;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス時背景色取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	フォーカス時背景色の色コード
 *
 *	<description>	:	フォーカス時の背景色を取得する。
 */
GColor GCList::GetFocusColor()
{
	return m_gcFocusColor;
}
#endif//__GDELETE_PROP_FOCUS__

#ifndef __GDELETE_PROP_ENABLE__
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	無効時背景色設定
 *
 *	<parameter>		:	(i)GColor gcColor;	:無効時背景色設定の色コード
 *
 *	<return>		:	なし
 *
 *	<description>	:	無効時背景色設定を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCList::SetDisableColor( GColor gcColor )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_gcDisableColor == gcColor ){
		return;
	}
#endif
	m_gcDisableColor = gcColor;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	無効時背景色取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	無効時背景色の色コード
 *
 *	<description>	:	無効時背景色を取得する。
 */
GColor GCList::GetDisableColor()
{
	return m_gcDisableColor;
}
#endif//__GDELETE_PROP_ENABLE__

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバー色設定
 *
 *	<parameter>		:	(i)GColor gcColor;	:スクロールバー色の色コード
 *
 *	<return>		:	なし
 *
 *	<description>	:	スクロールバー色を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCList::SetScrollBarColor( GColor gcColor )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( GetScrollBar()->GetScrollBarColor() == gcColor ){
		return;
	}
#endif

	GetScrollBar()->SetScrollBarColor( gcColor );

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバー色取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	色コード
 *
 *	<description>	:	スクロールバー色を取得する。
 */
GColor GCList::GetScrollBarColor()
{
	return GetScrollBar()->GetScrollBarColor();
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールボタン色設定
 *
 *	<parameter>		:	(i)GColor gcColor;	:スクロールボタン色の色コード
 *
 *	<return>		:	なし
 *
 *	<description>	:	スクロールボタン色を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCList::SetScrollButtonColor( GColor gcColor )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( GetScrollBar()->GetScrollButtonColor() == gcColor ){
		return;
	}
#endif
	GetScrollBar()->SetScrollButtonColor( gcColor );

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールボタン色取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	色コード
 *
 *	<description>	:	スクロールボタン色を取得する。
 */
GColor GCList::GetScrollButtonColor()
{
	return GetScrollBar()->GetScrollButtonColor();
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバーの幅設定
 *
 *	<parameter>		:	(i)unsigned char ucScrollBarWidth;	:スクロールバーの幅
 *
 *	<return>		:	なし
 *
 *	<description>	:	スクロールバーの幅を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCList::SetScrollBarWidth( unsigned char ucScrollBarWidth )
{
	GRect grClient;
	GRect grScroll;
	
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_ucScrollBarWidth == ucScrollBarWidth ){
		return;
	}
#endif

	m_ucScrollBarWidth = ucScrollBarWidth;

	/* スクロールバーの領域算出	*/
	GetClientRect( &grClient );	
	GetScrollBarRect( &grClient, &grScroll );

	GetScrollBar()->SetBounds( &grScroll );

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバーの幅取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	スクロールバーの幅
 *
 *	<description>	:	スクロールバーの幅を取得する。
 */
unsigned char GCList::GetScrollBarWidth()
{
	return m_ucScrollBarWidth;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	選択バー色設定
 *
 *	<parameter>		:	(i)GColor gcColor;	:選択バー色の色コード
 *
 *	<return>		:	なし
 *
 *	<description>	:	選択バー色を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCList::SetSelectBarColor( GColor gcColor )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_gcSelectBarColor == gcColor ){
		return;
	}
#endif
	m_gcSelectBarColor = gcColor;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );
}



/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	選択バー色取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	選択バーの色コード
 *
 *	<description>	:	選択バー色を取得する。
 */
GColor GCList::GetSelectBarColor()
{
	return m_gcSelectBarColor;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	リスト最大行数設定
 *
 *	<parameter>		:	unsigned short usMaxListLines;	:最大行数 0～32767
 *
 *	<return>		:	なし
 *
 *	<description>	:	リストコントロールの最大行数を設定する。
 *						設定可能範囲は0～32767である。
 *						設定した最大表示行数が現在登録してあるリスト
 *						行数以下の場合は、オーバーするリスト文字列を削除する。
 */
void GCList::SetMaxListLines( unsigned short usMaxListLines )
{
	/* 32767以下になるよう設定 */
	usMaxListLines = (short)min( usMaxListLines, 32767 );

	/* 最大表示行数が現在のリスト行数以下か */
	if( GetLineCount() > usMaxListLines ){
		/* オーバーするリストは削除する */
		
	}

	m_usMaxListLines = usMaxListLines;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	リスト最大行数取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	リスト最大行数
 *
 *	<description>	:	リストコントロールの最大行数を取得する。
 */
unsigned short GCList::GetMaxListLines()
{
	return m_usMaxListLines;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GListProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGCListオブジェクトの設定とし
 *						て取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGListProperty*にキャストしている。
 *						引数にはGListProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *
 *	<hostory>		:	作成/改定日 担当者	改定内容
 *					-------------------------------------------------------
 *					2007.01.16  孫諾	複数座標の際にスクロールバーの座標
 *								の算出が行われていなかった不具合を
 *								対策(C言語版の反映)
 */
short GCList::ImportProperty( const GBaseWindowProperty *pImport )
{
	GRect grClient;
	GRect grScroll;
	
#if		(_USE_MULTI_COORDINATE_ != 0)
	int		i;
	short	nActive;
	static GBound	sbBound[MAX_NUM_COORDINATE];
#endif/*(_USE_MULTI_COORDINATE_ == 0)*/

	GListProperty *pProperty;
// 2005.02.04 GScrollBar→GScrollBarExに変更
	GScrollBarExProperty sbpProperty=
	{/* GScrollBarExProperty */
		{/* GScrollBarProperty */
			{/* GControlProperty */
				{/* GBaseWindowProperty */
					GSCROLLBAREX,						/* オブジェクトの種類 		*/
					1,									/* オブジェクトのID			*/
#if		(_USE_MULTI_COORDINATE_ == 0)
					0,									/* X座標 					*/
					0,									/* Y座標 					*/
					0,									/* 幅 						*/
					0,									/* 高さ 					*/
#else /*(_USE_MULTI_COORDINATE_ == 0)*/
					sbBound,							/* 表示位置・サイズ(複数座標)*/
#endif/*(_USE_MULTI_COORDINATE_ == 0)*/
					GW_STYLE_VISIBLE|GW_STYLE_ENABLE,	/* オブジェクトの形状		*/
					NULL								/* フォーカスオブジェクト	*/
				},
	}, 
#ifndef __GDELETE_PROP_BORDER__
			0,											/* 立体枠リソースID			*/
#endif//__GDELETE_PROP_BORDER__
			0,											/* スクロールボタン色		*/
			0,											/* スクロールバー色			*/
			0,											/* 最小値					*/
			0,											/* 最大値					*/
		},
		GSBAR_VERTICAL,									/* スクロールバーの方向		*/
#ifndef __GDELETE_PROP_DESIGN__
		GSBAR_DISP_NORMAL,								/* 表示タイプ				*/
#endif// __GDELETE_PROP_DESIGN__
		0,												/* ボタン矢印色				*/
#ifndef __GDELETE_PROP_DESIGN__
		0,												/* ボタン１ON時意匠ID		*/
		0,												/* ボタン１OFF時意匠ID		*/
		0,												/* ボタン２ON時意匠ID		*/
		0,												/* ボタン２OFF時意匠ID		*/
#endif// __GDELETE_PROP_DESIGN__
		0,												/* 背景色					*/
		0,												/* 1ページサイズ			*/
		NO_DRAW_COLOR,										/* 外周線の色				*/
};
// 2005.02.04 GScrollBar→GScrollBarExに変更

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

	/* GListPropertyにキャスト */
	pProperty = (GListProperty*)pImport;

	//2007.01.17 Add by sunn start : /* キャプション情報	*/
	m_gcCaption = pProperty->gcCaption;
	//2007.01.17 Add by sunn end : /* キャプション情報	*/

	m_usFontID = pProperty->usFontID;				/* フォントリソース 	*/
#ifndef __GDELETE_PROP_BORDER__
	m_usBorderID = pProperty->usBorderID;			/* 立体枠リソース		*/
#endif//__GDELETE_PROP_BORDER__
	m_gcNormalColor = pProperty->gcNormalColor;		/* 通常時背景色			*/
#ifndef __GDELETE_PROP_FOCUS__
	m_gcFocusColor = pProperty->gcFocusColor;		/* フォーカス時背景色	*/
#endif//__GDELETE_PROP_FOCUS__
#ifndef __GDELETE_PROP_ENABLE__
	m_gcDisableColor = pProperty->gcDisableColor;	/* 無効時背景色			*/
#endif//__GDELETE_PROP_ENABLE__
	m_ucScrollBarWidth = pProperty->ucScrollBarWidth;
													/* スクロールバー幅		*/
	m_gcSelectBarColor = pProperty->gcSelectBarColor;
													/* 選択バー色			*/
	m_usMaxListLines = pProperty->usMaxListLines;	/* 最大行数				*/

	memcpy( &m_gcCaption, &pProperty->gcCaption, sizeof(GCaption) );
													/* キャプション情報 	*/
// 2005.02.04 GScrollBar→GScrollBarExに変更
	m_gcSelectStringColor = pProperty->gcCaption.gcColor;		/* 選択行文字色					*/
																/*	(初期値は未選択行と一緒)	*/
// 2005.02.04 GScrollBar→GScrollBarExに変更

// 2007.01.17 Modify by sunn start
	/* スクロールバーの生成 */
#if		(_USE_MULTI_COORDINATE_ == 0)
	/* スクロールバーの領域算出	*/
	GetClientRect( &grClient );	
	GetScrollBarRect( &grClient, &grScroll );
	
	/* 位置、サイズ設定 */
	((GBaseWindowProperty*)&sbpProperty)->nX = grScroll.nXmin;
	((GBaseWindowProperty*)&sbpProperty)->nY = grScroll.nYmin;
	((GBaseWindowProperty*)&sbpProperty)->nWidth = 
								(short)(grScroll.nXmax - grScroll.nXmin + 1);
	((GBaseWindowProperty*)&sbpProperty)->nHeight = 
								(short)(grScroll.nYmax - grScroll.nYmin + 1);
#else /*(_USE_MULTI_COORDINATE_ == 0)*/
	/* 現在選択されている座標系をスクリーンから取得	*/
	nActive = GCWGetScreen()->GetActiveCoordinate();
	for( i = GCWGetScreen()->GetNumCoordinate()-1; i >= 0; i-- ) {

		/* スクロールバーの表示位置算出のために一旦座標系を変更	*/
		SetActiveCoordinate( ( short )i );
		GetClientRect( &grClient );	
		GetScrollBarRect( &grClient, &grScroll );

		sbBound[i].nX      = grScroll.nXmin;
		sbBound[i].nY      = grScroll.nYmin;
		sbBound[i].nWidth  = (short)(grScroll.nXmax - grScroll.nXmin + 1);
		sbBound[i].nHeight = (short)(grScroll.nYmax - grScroll.nYmin + 1);
	}

	/* 座標系を元に戻す					*/
	SetActiveCoordinate( nActive );
#endif /*(_USE_MULTI_COORDINATE_ == 0)*/
// 2007.01.17 Modify by sunn end

#ifndef	_DISABLE_GLAYER_
	((GBaseWindowProperty*)&sbpProperty)->usLayerID = pImport->usLayerID;
#endif /* _DISABLE_GLAYER_ */
	
	/* 立体枠リソースID設定(リストと同じリソースを使用する) */
#ifndef __GDELETE_PROP_BORDER__
	sbpProperty.gscBase.usBorderID = m_usBorderID;
#endif//__GDELETE_PROP_BORDER__
	
	/* スクロールボタン色、スクロールバー色設定 */
	sbpProperty.gscBase.gcScrollButtonColor = pProperty->gcScrollButtonColor;
	sbpProperty.gscBase.gcScrollBarColor = pProperty->gcScrollBarColor;

	/* リストの最小値、最大値設定 */
	sbpProperty.gscBase.lMin = 0;
	sbpProperty.gscBase.lMax = 0;
	
// 2005.02.04 GScrollBar→GScrollBarExに変更
	sbpProperty.gcBackColor = pProperty->gcScrollBarColor;
	sbpProperty.gcScrollArrowColor = pProperty->gcScrollArrowColor;
// 2005.02.04 GScrollBar→GScrollBarExに変更
	
	/* スクロールバー設定取り込み */
	if( m_sbScroll.ImportProperty( (const GBaseWindowProperty*)&sbpProperty ) 
																	== FALSE ){
		return FALSE;
	}
	
	/* 初期化処理 */
	if( m_sbScroll.Create( this ) == FALSE ){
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
 *											 GListProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCListオブジェクトの設定をプロパティ構造体に
 *						排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGListProperty*にキャストしている。
 *						引数にはGListProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCList::ExportProperty( GBaseWindowProperty *pExport )
{	
	GListProperty *pProperty;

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

	/* GListPropertyにキャスト */
	pProperty = (GListProperty*)pExport;

	pProperty->usFontID = m_usFontID;			/* フォントリソース 	*/
#ifndef __GDELETE_PROP_BORDER__
	pProperty->usBorderID = m_usBorderID;		/* 立体枠リソース		*/
#endif//__GDELETE_PROP_BORDER__
	pProperty->gcNormalColor = m_gcNormalColor;	/* 通常時背景色			*/
#ifndef __GDELETE_PROP_FOCUS__
	pProperty->gcFocusColor = m_gcFocusColor;	/* フォーカス時背景色	*/
#endif//__GDELETE_PROP_FOCUS__
#ifndef __GDELETE_PROP_ENABLE__
	pProperty->gcDisableColor = m_gcDisableColor;
												/* 無効時背景色			*/
#endif//__GDELETE_PROP_ENABLE__
	pProperty->gcScrollBarColor = GetScrollBar()->GetScrollBarColor();
												/* スクロールバー色		*/
	pProperty->gcScrollButtonColor = GetScrollBar()->GetScrollButtonColor();
												/* スクロールボタン色	*/
	pProperty->ucScrollBarWidth = m_ucScrollBarWidth;
												/* スクロールバー幅		*/
	pProperty->gcSelectBarColor = m_gcSelectBarColor;
												/* 選択バー色			*/
	pProperty->usMaxListLines = m_usMaxListLines;
												/* 最大行数				*/
	memcpy( &pProperty->gcCaption, &m_gcCaption, sizeof(GCaption) );
												/* キャプション情報 	*/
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
 *	<description>	:	GCListオブジェクトのクライアント領域の描画処理を行う。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCList::DrawControl( GCWDC *pDC )
{
	GRect grClient;
	GRect grInside;
	short fBorder;
	GColor gcColor;
	HGFONT hFont;
	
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
	grClient = GetClientRect();

	/* 表示状態確認 */
	fBorder = CheckBorder();	/* 立体枠 	*/
	gcColor = CheckStyle();		/* 表示		*/

#ifndef __GDELETE_PROP_BORDER__
	/* 枠表示 */
/* 色空間 */
#ifndef	_DISABLE_GLAYER_
	GDDrawRectBorderResource( hDraw, &grClient, &grInside, 
											GCWGetScreen()->GetID(), GCBaseWindow::m_usLayerID, m_usBorderID, fBorder );
#else
	GDDrawRectBorderResource( hDraw, &grClient, &grInside, 
											1, 1, m_usBorderID, fBorder );
#endif
/* 色空間 */
#else//__GDELETE_PROP_BORDER__
	grInside = grClient;
#endif//__GDELETE_PROP_BORDER__

	/* 中身表示 */
	GDSetPenColor( hDraw, NO_DRAW_COLOR );
	GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, gcColor );
	GDDrawRect( hDraw, &grInside );

	/* スクロールバー表示 */
	DrawScrollBar( pDC );

	/* 選択行表示 */
	hFont = GDSetSimpleFontResource( hDraw, m_usFontID );
	DrawSelectBar( pDC, &grClient );

	/* リスト文字列表示	*/
	if( GetCaptionStatus() == TRUE ){
		DrawListString( pDC, &grClient );
	}
	
	/* フォント解放 */
	GFReleaseFont( hFont );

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
 *						GCListのオブジェクト削除処理では、
 *						内部コントロールであるスクロールバーの削除処理を行う。
 */
void GCList::Delete()
{
	m_sbScroll.Delete();
	GCControl::Delete();
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	オブジェクトの枠状態確認
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	オブジェクトの表示状態
 *							FALSE	:OFF状態
 *							TRUE	:ON状態
 *
 *	<description>	:	GCListオブジェクトの枠状態を確認する。
 */
short GCList::CheckBorder()
{
	short fBorder = FALSE;
	return fBorder;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	オブジェクトの状態色確認
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	オブジェクトの状態色
 *
 *	<description>	:	GCListオブジェクトの状態色を確認する。
 */
GColor GCList::CheckStyle()
{
#ifndef __GDELETE_PROP_ENABLE__
	/* 無効状態か確認 		*/
	if( GetEnableStatus() == FALSE ) return m_gcDisableColor;
#endif//__GDELETE_PROP_ENABLE__
#ifndef __GDELETE_PROP_FOCUS__
	/* フォーカス状態か確認 */
	if( GetFocusStatus() == TRUE ) return m_gcFocusColor;
#endif//__GDELETE_PROP_FOCUS__
	/* 通常状態				*/
	return m_gcNormalColor;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	リスト文字列の追加
 *
 *	<parameter>		:	(i)char *pszString;	:追加する文字列
 *
 *	<return>		:	-1:	追加失敗
 *						>=0: 追加行
 *
 *	<description>	:	リストの最後に文字列を追加する。
 *
 *	<exception>		:	pszStringがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:-1
 * 
 *						メモリ確保の戻り値がNULLの場合:
 *						メモリ確保異常(エラーコードGERROR_NO_MEM)
 *						戻り値:-1 
 */
//short GCList::AddString( char *pszString )
short GCList::AddString( GTCHAR *pszString )
{
	long lLen;
	//char *pszCopyString;
	GTCHAR *pszCopyString;
	
#ifdef CHECK_PARAMETER
	if (pszString == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return -1;
	}
#endif

	/* 文字列確認 */
	if( pszString == NULL ) return -1;
	/* リスト行数が最大行数以上か確認 */
	if( m_lstString.Count() >= m_usMaxListLines ) return -1;

	/* 文字列をコピー */
	lLen = _gtslen( pszString );
	pszCopyString = (GTCHAR*)GMMemoryAlloc( m_ucMemorySpaceType, m_ucMemorySpacePlane, (lLen+1) * sizeof(GTCHAR) );
#ifdef CHECK_MEM
	if (pszCopyString == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
		return -1;
	}
#endif
	if( pszCopyString == NULL ) return -1;
	//strcpy( pszCopyString, pszString );
	_gtscpy( pszCopyString, pszString );

	/* リストの最後に追加 */
	if( m_lstString.Add( pszCopyString ) != TRUE )
	{
		/* 追加に失敗した場合は、追加用文字列を開放して処理を終わる */
		GMMemoryFree( m_ucMemorySpaceType, m_ucMemorySpacePlane, pszCopyString );
		return -1;
	}

	/* スクロールバーのMAX更新 */
	GetScrollBar()->SetRange( 0, max( GetLineCount() - 1, 0 ) );

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );

	/* 追加行を戻り値とする */
	return (short)(m_lstString.Count() - 1);
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	リスト文字列の挿入
 *
 *	<parameter>		:	(i)short nIndex;	:挿入する行番号(-1:最後に追加)
 *						(i)char *pszString;	:追加する文字列
 *
 *	<return>		:	-1:	追加失敗
 *						>=0: 追加行
 *
 *	<description>	:	リストの指定行に文字列を追加する。
 *						nIndexに追加する行番号を指定する。
 *						nIndexに-1を指定した場合はリストの最後に追加する。
 *						nIndexで指定した行が存在しない場合は追加失敗となる。
 *
 *	<exception>		:	pszStringがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:-1
 *
 *						メモリ確保の戻り値がNULLの場合:
 *						メモリ確保異常(エラーコードGERROR_NO_MEM)
 *						戻り値:-1
 */
//short GCList::InsertString( short nIndex, char *pszString )
short GCList::InsertString( short nIndex, GTCHAR *pszString )
{
	long lLen;
	//char *pszCopyString;
	GTCHAR *pszCopyString;
	
#ifdef CHECK_PARAMETER
	if (pszString == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return -1;
	}
#endif

	/* 文字列確認 */
	if( pszString == NULL ) return -1;
	/* リスト行数が最大行数以上か確認 */
	if( m_lstString.Count() >= m_usMaxListLines ) return -1;

	/* -1の場合は一番最後に追加 */
	if( nIndex == -1 ){
		return AddString( pszString );
	}

	/* 文字列をコピー */
	lLen = _gtslen( pszString );
	pszCopyString = (GTCHAR*)GMMemoryAlloc( m_ucMemorySpaceType, m_ucMemorySpacePlane, (lLen+1) * sizeof(GTCHAR) );
#ifdef CHECK_MEM
	if (pszCopyString == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
		return -1;
	}
#endif
	if( pszCopyString == NULL ) return -1;
	//strcpy( pszCopyString, pszString );
	_gtscpy( pszCopyString, pszString );

	/* リストの指定位置に追加 */
	if( m_lstString.Insert( nIndex, pszCopyString ) != TRUE )
	{
		/* 挿入に失敗した場合は、追加用文字列を開放して処理を終わる */
		GMMemoryFree( m_ucMemorySpaceType, m_ucMemorySpacePlane, pszCopyString );
		return -1;
	}

	/* スクロールバーのMAX更新 */
	GetScrollBar()->SetRange( 0, max( GetLineCount() - 1, 0 ) );

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );

	/* 挿入行を戻り値とする */
	return nIndex;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	リスト文字列の削除
 *
 *	<parameter>		:	(i)short nIndex;	:削除する行番号
 *
 *	<return>		:	FALSE:	削除失敗
 *						TRUE:	削除成功
 *
 *	<description>	:	リストの指定行の文字列を削除する。
 */
short GCList::RemoveString( short nIndex )
{
	//char *pszCopyString;
	GTCHAR *pszCopyString;

	/* 指定のインデックス位置にある文字列を取得しメモリ解放する */
	if( m_lstString.GetAt( nIndex, &pszCopyString ) == FALSE ){
		/* みつからなかった */
		return FALSE;
	}
//	free( pszCopyString );
	GMMemoryFree( m_ucMemorySpaceType, m_ucMemorySpacePlane, pszCopyString );
	
	/* リストの要素削除 */
	m_lstString.RemoveAt( nIndex );

	/* スクロールバーのMAX更新 */
	GetScrollBar()->SetRange( 0, max( GetLineCount() - 1, 0 ) );
	
	/* 選択行の更新 */
	if( GetLineCount() - 1 < GetCurrentSelect() ){
		SetCurrentSelect( GetLineCount() - 1 );
	}

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	リスト文字列の取得
 *
 *	<parameter>		:	(i)short nIndex;	:取得する行番号
 *						(o)char* pszString;	:取得文字列を格納するバッファ
 *						(i)short nLength;	:バッファのサイズ　
 *
 *	<return>		:	FALSE:	取得失敗
 *						TRUE:	取得成功
 *
 *	<description>	:	リストの指定行の文字列を取得する。
 *
 *	<exception>		:	pszStringがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
//short GCList::GetString( short nIndex, char *pszString, short nLength )
short GCList::GetString( short nIndex, GTCHAR *pszString, short nLength )
{
	//char *pszCopyString;
	GTCHAR *pszCopyString;
	long lLen;

#ifdef CHECK_PARAMETER
	if (pszString == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	/* 指定インデックスの文字列を取得 */
	if( m_lstString.GetAt( nIndex, &pszCopyString ) == FALSE ){
		/* みつからなかった */
		return FALSE;
	}

	/* 文字列コピー */
	//lLen = strlen( pszCopyString );
	lLen = _gtslen( pszCopyString );
	if( lLen > nLength )
		//memcpy( pszString, pszCopyString, nLength );
		memcpy( pszString, pszCopyString, nLength*sizeof(GTCHAR) );
	else
		//strcpy( pszString, pszCopyString );
		_gtscpy( pszString, pszCopyString );

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	リスト文字列の全削除
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	リストの文字列をすべて削除する。
 */
void GCList::RemoveAllStrings()
{
	long n = 0;
	long lCount;
	//char *pszCopyString;
	GTCHAR *pszCopyString;

	/* 指定行の文字列を取得しメモリ解放 */
	lCount = m_lstString.Count();
	for( n = 0; n < lCount; n++ ){
		if( m_lstString.GetAt( n, &pszCopyString ) == FALSE ) continue;
		if( pszCopyString != NULL ){
//			free( pszCopyString );
			GMMemoryFree( m_ucMemorySpaceType, m_ucMemorySpacePlane, pszCopyString );
		}
	}
	/* リストの要素を全解放 */
	m_lstString.Clear();

	/* スクロールバーのMAX更新 */
	GetScrollBar()->SetRange( 0, max( GetLineCount() - 1, 0 ) );

	/* 選択行なし */
	SetCurrentSelect( -1 );

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	選択行設定
 *
 *	<parameter>		:	(i)long lSelect;	:選択行設定
 *												-1:選択行無し
 *												>=0:選択行指定
 *
 *	<return>		:	FALSE:設定失敗(不正な設定)
 *						TRUE:設定成功
 *
 *	<description>	:	リストの選択行を設定する。
 *						-1を指定した場合は、選択行がないことになる。
 *						最大行数を設定した場合はFALSEを戻り値として返す。
 */
short GCList::SetCurrentSelect( long lSelect )
{
	long lBeforeSelect;

	/* 行数以下か確認 */
	if( lSelect >= GetLineCount() ) return FALSE;

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_lSelect == lSelect ){
		return TRUE;
	}
#endif

	/* -1以下の場合は-1にする */
	lBeforeSelect = m_lSelect;
	m_lSelect = max( lSelect,-1 );

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );

	if( lBeforeSelect != m_lSelect ){
		CallBackMessage( GM_CB_ONSELECTCHANGE, m_lSelect, 0 );
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	選択行取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	>=0:現在の選択行
 *						-1:選択行なし
 *
 *	<description>	:	リストの選択行を取得する。
 */
long GCList::GetCurrentSelect()
{
	return m_lSelect;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	リスト行数取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	現在のリスト行数
 *
 *	<description>	:	現在のリストの行数を取得する。
 */
short GCList::GetLineCount()
{
	return (short)m_lstString.Count();
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバーの矩形領域取得
 *
 *	<parameter>		:	(i)GRect *pBounds;	:オブジェクトの外周矩形
 *						(o)GRect *pBar;		:スクロールバーの矩形エリア
 *
 *	<return>		:	なし
 *
 *	<description>	:	リストスクロールバーの矩形領域を取得する。
 *
 *	<exception>		:	pBoundsがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pBarがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCList::GetScrollBarRect( GRect *pBounds, GRect *pBar )
{
	GRect grInside;
	short nLeft,nRight;
	unsigned char ucDirection = 0; 	/* 文字の読み3方向*/
#ifdef CHECK_PARAMETER
	if (pBounds == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pBar == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	/* 立体枠を除いた矩形領域を取得 */
#ifndef __GDELETE_PROP_BORDER__
/* 色環境 >> */
#ifndef	_DISABLE_GLAYER_
	GDDrawRectBorder( NULL, pBounds, &grInside, 
							GRCLoadBorder( GCWGetScreen()->GetID(), GCBaseWindow::m_usLayerID, m_usBorderID), FALSE );
#else
	GDDrawRectBorder( NULL, pBounds, &grInside, 
							GRCLoadBorder( 1, 1, m_usBorderID), FALSE );
#endif /* _DISABLE_GLAYER_ */
/* 色環境 << */
#else//__GDELETE_PROP_BORDER__
	grInside = *pBounds;
#endif//__GDELETE_PROP_BORDER__

	/* 右端と左端を算出 */
	ucDirection = (unsigned char)GRCLoadFont( m_usFontID )->ucDirection;
	if( ucDirection == GFONTATTR_RDIRECTION_L_TO_R ){
		nLeft = (short)(grInside.nXmax - m_ucScrollBarWidth + 1);
		nRight = grInside.nXmax;
	}else{
		/*スクロールバーの位置 左寄せ*/	
		nLeft = grInside.nXmin;
		nRight = (short)(grInside.nXmin + m_ucScrollBarWidth - 1);
	}

	/* 矩形設定 */
	GRSetRect(pBar, nLeft, grInside.nYmin, nRight, grInside.nYmax );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	リスト文字列の矩形領域取得
 *
 *	<parameter>		:	(i)GRect *pBounds;	:オブジェクトの外周矩形
 *						(o)GRect *pBar;		:リスト文字列の矩形エリア
 *
 *	<return>		:	なし
 *
 *	<description>	:	リスト文字列の矩形領域を取得する。
 *
 *	<exception>		:	pBoundsがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pListStringRectがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCList::GetListStringRect( GRect *pBounds, GRect *pListStringRect )
{
	GRect grInside;
	unsigned char ucDirection = 0;
	
#ifdef CHECK_PARAMETER
	if (pBounds == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pListStringRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

#ifndef __GDELETE_PROP_BORDER__
	/* 立体枠を除いた矩形領域を取得 */
/* 色空間 */
#ifndef	_DISABLE_GLAYER_
	GDDrawRectBorder( NULL, pBounds, &grInside, 
						GRCLoadBorder( GCWGetScreen()->GetID(), GCBaseWindow::m_usLayerID, m_usBorderID), FALSE );
#else
	GDDrawRectBorder( NULL, pBounds, &grInside, 
						GRCLoadBorder( 1, 1, m_usBorderID), FALSE );
#endif/*_DISABLE_GLAYER_*/
/* 色空間 */
#else//__GDELETE_PROP_BORDER__
	grInside = *pBounds;
#endif//__GDELETE_PROP_BORDER__

	if( m_sbScroll.GetVisibleStatus() == TRUE ){/* スクロールバー表示状態 */
		ucDirection = GRCLoadFont( m_usFontID )->ucDirection;
		if( ucDirection == GFONTATTR_RDIRECTION_L_TO_R ){
			GRSetRect( pListStringRect, grInside.nXmin, 
										grInside.nYmin, 
										(short)(grInside.nXmax - m_ucScrollBarWidth), 
										grInside.nYmax );
		}else{
			GRSetRect( pListStringRect, (short)(grInside.nXmin + m_ucScrollBarWidth), 
										grInside.nYmin, 
										grInside.nXmax, 
										grInside.nYmax );
		}
	}else{										/* スクロールバー非表示状態 */
		GRSetRect( pListStringRect, grInside.nXmin, 
									grInside.nYmin, 
									grInside.nXmax, 
									grInside.nYmax );
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバー描画
 *
 *	<parameter>		:	(i)GCWDC *pDC;	:描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	スクロールバーを表示する。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCList::DrawScrollBar( GCWDC *pDC )
{
// 2005.02.04 GScrollBar→GScrollBarExに変更
	unsigned long ulScrMax,ulScrMin;/* スクロールバーの先頭、最後尾	*/
	unsigned long ulPage;			/* ページサイズ					*/
	unsigned long ulDispLines;		/* 表示行数						*/
	unsigned long ulLineHeight;		/* 1行の文字の高さ				*/
	GRect grListString,grClient;
// 2005.02.04 GScrollBar→GScrollBarExに変更
	long			lPosition;

#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

// 2005.02.04 GScrollBar→GScrollBarExに変更
	/* リスト文字列表示領域取得 */
	GetClientRect(&grClient );

	/* 1行の文字の高さを取得 */
	ulLineHeight = (long)GRCLoadFont( m_usFontID )->ucSize;
	if( ulLineHeight == 0 ) return ;

	/* 文字列表示領域取得 */
	GetListStringRect(&grClient, &grListString );

	/* 表示行数を算出 */
	ulDispLines = (grListString.nYmax -  grListString.nYmin + 1)/ulLineHeight;

	/* スクロールバーの最大値、最小値、ページサイズ設定 */
	m_sbScroll.GetRange((long*)&ulScrMin, (long*)&ulScrMax );
	ulPage = m_sbScroll.GetPageSize();

	/* 表示行数に変化あり */
	if( ulPage != ulDispLines ){
		/* スクロールバーページサイズ更新 */
		m_sbScroll.SetupPageSize(ulDispLines);

		/* スクロールバー位置を算出 */
		lPosition = m_sbScroll.GetScrollPosition();
		lPosition = min( lPosition, (long)(m_sbScroll.GetScrollRangeMax() - m_sbScroll.GetPageSize() + 1) );
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
		/* 表示行数変化によりスクロールバー位置に変化あり */
		if( m_sbScroll.GetScrollPosition() != lPosition ){
			/* スクロールバー位置設定 */
			m_sbScroll.SetScrollPosition( lPosition );
		}
#endif

	}
// 2005.02.04 GScrollBar→GScrollBarExに変更

// 2005.02.04 GScrollBar→GScrollBarExに変更
	if( m_sbScroll.GetVisibleStatus() == TRUE ){
		pDC->OffsetOrigin((short)(-m_sbScroll.GetXPosition()), (short)(-m_sbScroll.GetYPosition()));
		m_sbScroll.Paint( pDC );
		pDC->OffsetOrigin( m_sbScroll.GetXPosition(), m_sbScroll.GetYPosition());
	}
// 2005.02.04 GScrollBar→GScrollBarExに変更
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	選択バー描画
 *
 *	<parameter>		:	(i)GCWDC *pDC;		:描画コンテキスト
 *						(i)GRect *pClient;	:オブジェクトの外周矩形
 *
 *	<return>		:	なし
 *
 *	<description>	:	選択バーを表示する。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pClientがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCList::DrawSelectBar( GCWDC *pDC, GRect *pClient )
{
	long lLineHeight;	/* 1行の高さ 			*/
	long lDispLines;	/* 表示可能行数 		*/
	long lSelect;		/* 表示選択行			*/
	GRect grLine;		/* 選択行の矩形			*/
	GRect grListString;	/* リスト文字列表示矩形 */
	HGDRAW hDraw;		/* 描画ハンドル			*/
	long lTopIndex;		/* 表示先頭行			*/

#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pClient == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	/* 描画ハンドル取得 */
	hDraw = pDC->GetHGDRAW();

	/* 表示先頭行を取得する */
	lTopIndex = m_sbScroll.GetScrollPosition();

	/* リスト文字列表示領域取得 */
	GetListStringRect( pClient, &grListString );

	/* 1行の文字の高さを取得 */
	lLineHeight = (long)GRCLoadFont( m_usFontID )->ucSize;
	if( lLineHeight == 0 ) return ;
	
	/* 表示行数を算出 */
	lDispLines = (grListString.nYmax -  grListString.nYmin + 1)/lLineHeight;

	/* リスト文字列表示矩形設定 */
	GRSetRect( &grLine, grListString.nXmin, 
						grListString.nYmin, 
						grListString.nXmax, 
						min( (short)(grListString.nYmin + lLineHeight), 
											grListString.nYmax ));
	/* 表示上の先頭行から表示上の最終行までに選択行がある場合は描画 */
	if( lTopIndex <= m_lSelect && m_lSelect <= lTopIndex + lDispLines ){
		lSelect = m_lSelect - lTopIndex;
		grLine.nYmin = (short)(grLine.nYmin + (short)(lSelect * lLineHeight));
		grLine.nYmax =  min( (short)(grLine.nYmin + lLineHeight), grListString.nYmax );
		
		/* 描画 */
		GDSetPenColor( hDraw, NO_DRAW_COLOR );
		GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, m_gcSelectBarColor );
		GDDrawRect( hDraw, &grLine ); 
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	リスト文字列描画
 *
 *	<parameter>		:	(i)GCWDC *pDC;		:描画コンテキスト
 *						(i)GRect *pClient;	:オブジェクトの外周矩形
 *
 *	<return>		:	なし
 *
 *	<description>	:	リスト文字列を描画する。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pClientがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCList::DrawListString( GCWDC *pDC, GRect *pClient )
{
	GRect grListString;
	GRect grLine;
	long lListCount;
	long lDispLines;
	long lLineHeight;
	long lIndex;
	long lTopIndex;
//	char *pszString;
	GTCHAR *pszString;
	GCaption gcCaption;
	HGDRAW hDraw;

#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pClient == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	/* 描画ハンドル取得 */
	hDraw = pDC->GetHGDRAW();

	/* 表示先頭行を取得する */
	lTopIndex = m_sbScroll.GetScrollPosition();

	/* リスト文字列表示領域取得 */
	GetListStringRect( pClient, &grListString );

	/* 1行の文字の高さを取得 */
	lLineHeight = (long)GRCLoadFont( m_usFontID )->ucSize;
	if( lLineHeight == 0 ) return ;

	lListCount = m_lstString.Count();

	/* 表示行数を算出 */
	lDispLines = (grListString.nYmax -  grListString.nYmin + 1)/lLineHeight;

	/* 1行あたりの矩形を設定 */
	GRSetRect( &grLine, grListString.nXmin, 
						grListString.nYmin, 
						grListString.nXmax, 
						min( (short)(grListString.nYmin + lLineHeight), 
											grListString.nYmax ));
	
	/* 表示行数分リスト文字列を表示する */
	for( lIndex = 0; lIndex < lDispLines 
					&& lTopIndex + lIndex< lListCount ; lIndex++ ){
		
		/* リスト表示行更新 */
		grLine.nYmin = (short)(grListString.nYmin + lIndex * lLineHeight);
		grLine.nYmax = min( (short)(grLine.nYmin + lLineHeight), grListString.nYmax );

		/* 表示文字列取得 */
		pszString = NULL;
		m_lstString.GetAt( lTopIndex + lIndex, &pszString );
		
		/* 描画 */
		if( pszString != NULL ){
			gcCaption = m_gcCaption;
			
			/* 縦中央固定 */
			gcCaption.ucVPosition = GCAPTION_POS_CENTER;

			/* マージン0固定 */
			gcCaption.nTopMargin = 0;
			gcCaption.nBottomMargin = 0;

// 2005.02.04 GScrollBar→GScrollBarExに変更
			/* 選択行ならば文字色を変更		*/
			if( (lTopIndex + lIndex) == m_lSelect ) {
				gcCaption.gcColor = m_gcSelectStringColor;
			}
// 2005.02.04 GScrollBar→GScrollBarExに変更

			/* 文字列描画			*/
			GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
			GDDrawCaptionString( hDraw, &grLine, &gcCaption, pszString );
		}
	}
}

#ifndef _DISABLE_POINTING_DEVICE_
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
 *　<hostory>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	  孫諾	Ver.1.64.000 - 新規作成
 */
long GCList::MouseMove(	long ulStatus, 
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
 *						(i)GPoint gptPoint;			:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント領域に対するポインティング
 *						デバイス移動処理を行う。
 *	<hostory>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成
 */
long GCList::OnMouseMove( long ulStatus, 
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
 *	<hostory>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成
 */
long GCList::OnNcMouseMove(	long ulStatus, 
									GPoint gptPoint )
{
	return TRUE;
}
#endif /* _ENABLE_MOUSEMOVE_ */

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
 *	<description>	:	CCListオブジェクトのクライアント領域に対する
 *						左マウスボタンプレス処理を行う。
 *						コントロールの領域をリスト文字列領域とスクロールバー
 *						の領域に分ける。
 *						リスト文字列領域では選択処理を実施する。
 *						スクロールバー領域では、スクロールバーに対し左マウス
 *						ボタン、押下処理を呼び出す。
 */
long GCList::OnLButtonPress(	unsigned long ulStatus, 
								GPoint gptPoint )
{
	GRect grClient;
	GRect grListString;
	GRect grScroll;
	long lLine;

	/* スクロールバーの領域とリスト文字列の領域を取得 */
	GetClientRect( &grClient );
	GetScrollBarRect( &grClient, &grScroll );
	GetListStringRect( &grClient, &grListString );

	if( GRPointInRect( &gptPoint, &grScroll ) == TRUE 
					&& m_sbScroll.GetEnableStatus() == TRUE ){
		/* スクロールバーの領域内でスクロールバーが有効の場合 */
		/*
		 *スクロールバーの左上を原点としてスクロールバーの左マウスボタン
		 *押下処理を呼び出し。
		 */
		GPTOffsetPoint( &gptPoint, (short)(-grScroll.nXmin), (short)(-grScroll.nYmin) );
		m_sbScroll.LButtonPress( ulStatus, gptPoint );
		/* 原点位置を元に戻す */
		GPTOffsetPoint( &gptPoint, grScroll.nXmin, grScroll.nYmin );
		
		m_ucSelectPart = GLIST_PART_SCROLL;
	}else if( GRPointInRect( &gptPoint, &grListString ) == TRUE ){
		/* リスト文字列の領域内の場合			*/
		/* マウス選択行を取得し、選択行とする 	*/
		lLine = GetListStringLine( &gptPoint );
		SetCurrentSelect( lLine );
		m_ucSelectPart = GLIST_PART_LISTSTRING;
	}

	/* リストかスクロールバーのどちらかが選択された場合再描画 */
	if( m_ucSelectPart != GLIST_PART_NOTHING ){
		AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );
	}

	/* 標準の処理呼出 */
	GCControl::OnLButtonPress( ulStatus, gptPoint );
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域左マウスボタンリリース処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;			:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	CCListオブジェクトのクライアント領域に対する
 *						左マウスボタンリリース処理を行う。
 */
void GCList::OnLButtonRelease(	unsigned long ulStatus, 
									GPoint gptPoint )
{
	GRect grClient;
	GRect grScroll;

	/* スクロールバーの領域取得 */
	GetClientRect( &grClient );
	GetScrollBarRect( &grClient, &grScroll );

	switch( m_ucSelectPart ){
		case GLIST_PART_SCROLL:	/*押下処理がスクロールバーに対して */
			/*
			 *スクロールバーの左上を原点としてスクロールバーの左マウスボタン
			 *離上処理を呼び出し。
			 */
			GPTOffsetPoint( &gptPoint, (short)(-grScroll.nXmin), (short)(-grScroll.nYmin) );
			m_sbScroll.LButtonRelease( ulStatus, gptPoint );
			/* 原点位置を元に戻す */
			GPTOffsetPoint( &gptPoint, grScroll.nXmin, grScroll.nYmin );
			break;
		case GLIST_PART_LISTSTRING: /* 押下処理が文字列リストに対して */
			break;
	}
	
	/*2005/01/26 modify by Sugaya*/
	/*スクロールバーを移動させても中身がスクロールしない不具合改修*/
	if( m_ucSelectPart != GLIST_PART_NOTHING ){
		/* 再描画領域登録(背景再描画あり) */
		AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );
	}

	/* 標準の処理呼出 */
	GCControl::OnLButtonRelease( ulStatus, gptPoint );
}

#ifdef _ENABLE_RBUTTON_
/*
 *
 *	<summary>		:	クライアント領域右マウスボタンプレス処理
 *
 *	<parameter>	:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *					(i)GPoint gptPoint;			:ポインティングデバイスの座標位置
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
 *	<hostory>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成	
 */
long GCList::OnRButtonPress( unsigned long ulStatus, GPoint gptPoint )
{
	return FALSE;
}

/*
 *
 *	<summary>		:	クライアント領域右マウスボタンリリース処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;			:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント領域に対する右マウス
 *						ボタンリリース処理を行う。
 *
 *	<exception>		:	
 *
 *	<hostory>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成	
 */
void GCList::OnRButtonRelease( unsigned long ulStatus, GPoint gptPoint )
{
	return;
}
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	指定座標位置のリスト文字列の行を取得
 *
 *	<parameter>		:	(i)GPoint *pPoint;	:指定座標
 *
 *	<return>		:	-1:リスト文字列領域外
 * 						>=0:指定座標位置のリスト行数
 *
 *	<description>	:	指定座標位置に表示されているリスト文字列の
 *						行を取得する。
 *
 *	<exception>		:	pPointがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:-1
 */
long GCList::GetListStringLine( GPoint *pPoint )
{
	GRect grClient;		/* クライアント領域 */
	GRect grListString;	/* リスト文字列領域 */
	long lHeight;		/* リストの最上部から指定座標までの高さ	*/
	long lLineHeight;	/* 1行の高さ */
	long lPosition;		/* 指定座標における選択行 */

#ifdef CHECK_PARAMETER
	if (pPoint == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return -1;
	}
#endif

	/* リスト文字列領域取得 */
	GetClientRect( &grClient );
	GetListStringRect( &grClient, &grListString );

	/* リスト文字列領域にないに指定座標が入っているか確認 */
	if( GRPointInRect( pPoint, &grListString ) == FALSE ) return -1;
	lHeight = pPoint->nY - grListString.nYmin;
	lLineHeight = (long)GRCLoadFont( m_usFontID )->ucSize;
	if( lLineHeight == 0 ) return -1;

	/* リスト文字列の行取得 */
	lPosition = m_sbScroll.GetScrollPosition() + lHeight/lLineHeight;

	return lPosition;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバーコールバック処理
 *
 *	<parameter>		:	(i)unsigned short usMessage;	:メッセージ
 *						(i)long lLParam;				:付加情報下位
 *						(i)long lUParam;				:付加情報上位
 *
 *	<return>		:	FALSE:	処理失敗
 *						TRUE:	処理成功
 *
 *	<description>	:	スクロールバーの押下時のコールバックに対応する
 *						処理を実施。
 *						1行スクロールの処理に対応している。
 */
long GCList::OnScroll( unsigned short usMessage, long lLParam , long lUParam )
{
	long lPos;

	/* スクロールバーの現在位置取得 */
	lPos = m_sbScroll.GetScrollPosition();
	switch( lLParam ){
		case GSBAR_PART_PREV:	/* 前 */
// 2005.02.04 GScrollBar→GScrollBarExに変更
			m_sbScroll.SetScrollPosition( lPos );
// 2005.02.04 GScrollBar→GScrollBarExに変更
			break;
		case GSBAR_PART_NEXT:	/* 次 */
// 2005.02.04 GScrollBar→GScrollBarExに変更
			m_sbScroll.SetScrollPosition( lPos );
// 2005.02.04 GScrollBar→GScrollBarExに変更
			break;
	}
	return TRUE;
}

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
 *						GK_UPおよびGK_DOWNのキーコードに対応して、
 *						選択行の上下を行う。
 *						選択行が表示範囲外に出た場合は、1行スクロールを行う。
 */
long GCList::KeyPress( 	unsigned short usKeyCode,	
								unsigned long ulStatus )
{
	long lPos,lMin,lMax,lDispLines;
	long lRet = FALSE;

	/* 未選択状態 */
	if( m_lSelect == -1 ) return FALSE; 

	/* スクロールバーの現在位置取得 */
	lPos = m_sbScroll.GetScrollPosition();
	
	/* スクロールバーの範囲取得 */
	m_sbScroll.GetRange( &lMin, &lMax );
	
	/* キーコードに応じた処理 */
	switch( usKeyCode ){
		case GK_UP:	/* 上 */
			m_lSelect = max( lMin, m_lSelect - 1 );
			if( m_lSelect < lPos ){
				m_sbScroll.SetScrollPosition( m_lSelect );
			}
			lRet = TRUE;
			break;
		case GK_DOWN: /* 下 */
			m_lSelect = min( lMax, m_lSelect + 1 );
			lDispLines = GetDispLines();
			if( m_lSelect > lPos + ( lDispLines - 1) ){
				m_sbScroll.SetScrollPosition( m_lSelect - lDispLines + 1);
			}
			lRet = TRUE;
			break;
	}
	
	/* 再描画処理 */
	if( lRet == TRUE )
		AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );
		
	/* 標準の処理呼出 */
	GCControl::KeyPress( usKeyCode, ulStatus );

	return lRet;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	リスト表示可能行数取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	表示可能行数
 *
 *	<description>	:	リストの表示可能行数を取得する。
 */
long GCList::GetDispLines()
{
	long lLineHeight;
	GRect grListString,grClient;

	/* リスト文字列表示領域取得 */
	GetClientRect( &grClient );
	GetListStringRect( &grClient, &grListString );

	lLineHeight = (long)GRCLoadFont( m_usFontID )->ucSize;
	if( lLineHeight == 0 ) return 0;
	return (grListString.nYmax -  grListString.nYmin + 1)/lLineHeight;
}

/*
 *	<histroy>		:  1.00          関数作成		（2002/10/26)
 *
 *	<summary>		:	スクロールバー表示/非表示の状態設定
 *
 *	<parameter>		:	(i)short fStatus;	:表示/非表示の状態
 *												FALSE:	非表示
 *												TRUE:	表示
 *
 *	<return>		:	なし
 *
 *	<description>	:	スクロールバーの表示/非表示状態を設定する。
 *						表示/非表示を切替えた場合、そのオブジェクトの領域を
 *						再描画領域として登録する。
 */
void GCList::SetVisibleScrollBarStatus( short fStatus )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_sbScroll.GetVisibleStatus( ) == fStatus ){
		return;
	}
#endif

	m_sbScroll.SetVisibleStatus( fStatus );

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		（2002/10/26)
 *
 *	<summary>		:	スクロールバー表示/非表示の状態取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE:	非表示
 *						TRUE:	表示 
 *
 *	<description>	:	スクロールバーの表示/非表示状態を取得する。
 */
short GCList::GetVisibleScrollBarStatus()
{
	return m_sbScroll.GetVisibleStatus();
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバー制御可/制御不可の状態設定
 *
 *	<parameter>		:	(i)short fStatus;	:制御可/制御不可の状態
 *												FALSE:	制御不可
 *												TRUE:	制御可
 *
 *	<return>		:	なし
 *
 *	<description>	:	スクロールバーの制御可/制御不可状態を設定する。
 *						このフラグでマウス入力及びキー入力による制御の
 *						可/不可を決定する。
 */
void GCList::SetEnableScrollBarStatus( short fStatus )
{
	m_sbScroll.SetEnableStatus( fStatus );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバー制御可/制御不可の状態取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE:	制御不可
 *						TRUE:	制御可
 *
 *	<description>	:	スクロールバーの制御可/制御不可状態を取得する。
 */
short GCList::GetEnableScrollBarStatus()
{
	return m_sbScroll.GetEnableStatus();
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバー取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	スクロールバーコントロールへのポインタ
 *
 *	<description>	:	リストコントロールに関連付けされている
 *						スクロールバーコントロールを取得する。
 */
GCScrollBar* GCList::GetScrollBar()
{
// 2005.02.04 GScrollBar→GScrollBarExに変更
	return (GCScrollBar*)&m_sbScroll;
// 2005.02.04 GScrollBar→GScrollBarExに変更
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	リスト先頭行設定
 *
 *	<parameter>		:	long lPosition;	:先頭行番号
 *
 *	<return>		:	なし
 *
 *	<description>	:	リストの先頭行をlPositionに変更する。
 *						範囲外の値を指定した場合には、最小行または最大行
 *						に変更される。
 */
void GCList::SetTopLine( long lPosition )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_sbScroll.GetScrollPosition( ) == lPosition ){
		return;
	}
#endif

	m_sbScroll.SetScrollPosition( lPosition );

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	リスト先頭行取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	先頭行番号
 *
 *	<description>	:	リストの現在の先頭行を取得する。
 */
long GCList::GetTopLine()
{
	return m_sbScroll.GetScrollPosition();
}

// 2005.02.04 GScrollBar→GScrollBarExに変更
/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	親オブジェクト内での相対位置を設定
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GRect *pBounds;	:設定する外周矩形
 *
 *	<return>		:	なし
 *
 *	<description>	:	親オブジェクト内でのオブジェクトの相対位置を設定する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pBoundsがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCList::SetBounds( GRect *pBounds )
{
	GRect grClient;
	GRect grScroll;

	/* 標準の処理呼出 */
	GCControl::SetBounds( pBounds );

	/* スクロールバーの位置・サイズ */
	GetClientRect(&grClient );
	GetScrollBarRect(&grClient, &grScroll );

	m_sbScroll.SetBounds( &grScroll );

}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	選択文字色設定
 *
 *	<parameter>		:	(i)GColor gcColor;	:選択文字色の色コード
 *
 *	<return>		:	なし
 *
 *	<description>	:	選択文字色を設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCList::SetSelectStringColor( GColor gcColor )
{
	m_gcSelectStringColor = gcColor;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	選択文字色取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	選択文字色の色コード
 *
 *	<description>	:	選択文字色を取得する。
 */
GColor GCList::GetSelectStringColor()
{
	return m_gcSelectStringColor;
}
// 2005.02.04 GScrollBar→GScrollBarExに変更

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
void GCList::SetFocusStatus( short fStatus )
{
//	GColor gcBefore, gcAfter;

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( GetFocusStatus() == fStatus ){
		return;
	}
#endif

//	gcBefore = CheckStyle();
	SetStyleStatus( GW_STYLE_FOCUS, fStatus );
//	gcAfter = CheckStyle();

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );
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
 *	<hostory>		:	作成/改定日	 担当者	改定内容
 *						2007/01/17	 孫諾	Ver.1.64.000 - 新規作成
 *
 */
short GCList::SetActiveCoordinate( short nActive )
{
	GRect grClient;
	GRect grScroll;

	/* 標準の処理呼出 */
	GCControl::SetActiveCoordinate( nActive );

	/* スクロールバーの位置・サイズ */
	GetClientRect( &grClient );
	GetScrollBarRect( &grClient, &grScroll );

	m_sbScroll.SetBounds( &grScroll );

	return TRUE;
}
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
