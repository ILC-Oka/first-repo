#include <stdlib.h>
#include "stdio.h"

#include "gctextboxex.hpp"
#include "gcscreen.hpp"
#include "gcpanel.hpp"
#include "gprivate.h"

#include "gpiex.h"

/*
 *	<summary>		:	コンストラクタ
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	コンストラクタ
 *						オブジェクトの種類の設定および拡張テキストボックス
 *						コントロールの各メンバ変数の初期化を行う。
 *
 *	<histroy>		:
 *
 */
GCTextBoxEx::GCTextBoxEx()
{
	m_usType = GTEXTBOXEX;

	m_gcRomModeColor = 0x0000;		/* ローマ字カーソル色	*/
	m_szFepBuff[0] = 0x0000;		/* ローマ字変換用バッファ	*/
	m_szFepBuff[1] = 0x0000;
	m_szFepBuff[2] = 0x0000;
	m_szFepBuff[3] = 0x0000;
}

/*
 *	<summary>		:	デストラクタ
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	デストラクタ
 *
 *	<histroy>		:
 *
 */
GCTextBoxEx::~GCTextBoxEx()
{
	GCWDC *	pDC;
	HGDRAW	hDraw;

	// カレットを消去する
	pDC = GCWGetScreen()->GetWDC();
	hDraw = pDC->GetHGDRAW();
	GDShowCaret(hDraw, GPI_CARET_HIDE, 0, 0, 0, 0, 0);
}

/*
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
 *						GCTextBoxでは無処理である。
 *						
 *						汎用イベントの振分処理は、
 *						GCDefMsg( message, method )
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 *
 *	<histroy>		:
 *
 */
GCClassMP( GCTextBoxEx )
GCInheritMP( GCControl )

/*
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
 *						GCTextBoxでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GCDefCBMsg( message, id, method )
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 *
 *	<histroy>		:
 *
 */
GCClassCBMP( GCTextBoxEx )
GCEndClassCBMP();


/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *
 *	<return>		:	FALSE:	取り込み失敗
 *						TRUE:	取り込み成功
 *
 *	<description>	:	プロパティ設定をオブジェクトの設定として取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGTextBoxExProperty*にキャストしている。
 *
 *	<exception>		:	pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCTextBoxEx::ImportProperty( const GBaseWindowProperty *pImport )
{
	GTextBoxExProperty *pTextBoxExPropery;

#ifdef CHECK_PARAMETER
	if (pImport == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	if( GCTextBox::ImportProperty( pImport ) == FALSE )
		return FALSE;

	pTextBoxExPropery = (GTextBoxExProperty*)pImport;
	m_gcRomModeColor = pTextBoxExPropery->gcRomModeColor;

	return TRUE;
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	プロパティ設定の排出
 *
 *	<parameter>		:	(o)GBaseWindowProperty *pExport;
 *											:プロパティ構造体へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの設定をプロパティ構造体に排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGTextBoxProperty*にキャストしている。
 *
 *	<exception>		:	pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCTextBoxEx::ExportProperty( GBaseWindowProperty *pExport )
{	
	GTextBoxExProperty *pTextBoxExPropery;

#ifdef CHECK_PARAMETER
	if (pExport == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	GCTextBox::ExportProperty( pExport );

	pTextBoxExPropery = (GTextBoxExProperty*)pExport;
	pTextBoxExPropery->gcRomModeColor = m_gcRomModeColor;
}

/*
 *	<summary>		:	カレット情報取得
 *
 *	<parameter>		:	(i)HGFONT	hFont;	:フォントハンドル
 *						(i)unsigned long ulCursorPos;	:文字列上のカーソル表示位置[文字数]
 *						(o)short *	pStringWidth;		:文字列全体の幅
 *						(o)short *	pCursorPosWidth;	:文字列先頭からカーソルまでの距離
 *						(o)short *	pCaretWidth;		:カレット幅
 *						(o)short *	pCaretHeight;		:カレット高さ
 *
 *	<return>		:	なし
 *
 *	<description>	:	拡張テキストボックスに設定されているキャプション文字列
 *						(pString)に表示されるカレットに関する情報を算出し、引数
 *						で渡されるポインタの先に格納して返す
 *
 *	<histroy>		:	1.64('07.06.20)	K. Hara	新規作成
 *
 */
void GCTextBoxEx::GetCaretInfo(HGFONT hFont, unsigned long ulCursorPos,
									  short *pStringWidth,
									  short *pCursorPosWidth,
									  short *pCaretWidth,
									  short *pCaretHeight)
{
	GFontPattern	sizeInfo;			/*							*/

	unsigned long	i;					/* 汎用ループカウンタ		*/

#ifdef CHECK_GPI_FUNCTION
	if( gftFunctionTable.fpGPIGetFontSizeInfo == NULL ){
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_GPI_FUNCTION );
		GDSetError (hDraw, GERROR_BAD_GPI_FUNCTION );
	}
#endif
	
	if(hFont == NULL) {
		*pStringWidth     = 1;				/* 文字列全体の長さ[pixel]						*/
		*pCursorPosWidth  = 1;				/* 文字列先頭からカーソル位置までの距離[pixel]	*/
		*pCaretWidth  = 0;					/* カレット描画対象となる文字の幅				*/
		*pCaretHeight = 0;					/* カレット描画対象となる文字の高さ				*/
		return;
	}

	/* 戻り値初期化		*/
	*pStringWidth     = 1;				/* 文字列全体の長さ[pixel]						*/
	*pCursorPosWidth  = 1;				/* 文字列先頭からカーソル位置までの距離[pixel]	*/
	*pCaretWidth  = hFont->pgfaAttribute->usWidth;	/* カレット描画対象となる文字の幅	*/
	*pCaretHeight = hFont->pgfaAttribute->usHeight;	/* カレット描画対象となる文字の高さ	*/

	/* 文字列幅およびキャレット位置までの文字幅を算出	*/
	sizeInfo.pcChar = m_pString;
	for(i = 0; *sizeInfo.pcChar != (GTCHAR)'\0';i ++) {
		if(gftFunctionTable.fpGPIGetFontSizeInfo( hFont, &sizeInfo )) {
			short	nCharWidth;	/* 文字幅	*/

			nCharWidth = (sizeInfo.nWidth - sizeInfo.nLeftMargin - sizeInfo.nRightMargin) * hFont->pgfaAttribute->ucXScale;
			*pStringWidth += nCharWidth;
			/* キャレット位置以前ならば...	*/
			if(i < ulCursorPos) {
				*pCursorPosWidth += nCharWidth;
			}
			if(i <= ulCursorPos) {
				*pCaretWidth  = (sizeInfo.nWidth - sizeInfo.nLeftMargin - sizeInfo.nRightMargin)
												 * hFont->pgfaAttribute->ucXScale;
				*pCaretHeight = sizeInfo.nHeight * hFont->pgfaAttribute->ucYScale;
			}
		}
		sizeInfo.pcChar = sizeInfo.pcNextChar;
	}

	return;
}

/*
 *	<summary>		:	クライアント領域描画処理
 *
 *	<parameter>		:	GCWDC *pDC:	;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	GTextBoxExオブジェクトのクライアント領域の描画処理を
 *						行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *
 *	<histroy>		:
 *
 */
void GCTextBoxEx::DrawControl( GCWDC *pDC )
{
	GCaption		gcCaption;
	GRect			grClient;
	GRect			grInside;
	HGFONT			hFont;
	GTCHAR			*pszString = NULL;
	unsigned long	ulCursorPos;
	HGDRAW			hDraw;
	unsigned long	i,ulLength;
	GRect			grPhysical;
	short			nStringWidth;		/* 文字列幅 */
	short			nWidth;				/* カーソル位置までの文字列幅 */
	short			nCaretWidth;		/* カレット位置の文字幅 */
	short			nCaretHeight;		/* カレット位置の文字高さ */
	GCursor			gcuCursor;
	GCBaseWindow 	*pFocusObject;		/* フォーカスオブジェクト */

#ifdef	CHECK_PARAMETER
	if(pDC == NULL) {
		int nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
	}
#endif/*CHECK_PARAMETER*/

	/* 描画ハンドル取得 */
	hDraw = pDC->GetHGDRAW();

	/* クライアント領域取得 */
	GCTextBox::GetClientRect( &grClient );

	/* 枠描画 */
/* 色空間 */
#ifndef	_DISABLE_GLAYER_
	GDDrawRectBorderResource( hDraw, &grClient, &grInside, GCWGetScreen()->GetID(), GCBaseWindow::m_usLayerID, m_usBorderID, GCTextBox::CheckBorder());
#else
	GDDrawRectBorderResource( hDraw, &grClient, &grInside, 1, 1, m_usBorderID, GCTextBox::CheckBorder());
#endif
/* 色空間 */

	/* 中身表示 */
	GDSetPenColor( hDraw, NO_DRAW_COLOR );
	GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, GCTextBox::CheckStyle() );
	GDDrawRect( hDraw, &grInside );

	/* キャプション文字列表示 */
	if( GCTextBox::GetCaptionStatus() == TRUE && m_pString != NULL )
	{
		// フォントの取得
		hFont = GDSetSimpleFontResource( hDraw, m_usFontID );

		// 文字列の間にキャレット有りか？
		if( _gtslen( m_pString ) > m_ulCaretPos )
		{
			// キャレット位置までの文字列を取得
			_gtsncpy( m_pSubString, m_pString, m_ulCaretPos );
			m_pSubString[m_ulCaretPos]='\0';
		}else
		{
			// 全ての文字列を取得
			_gtscpy( m_pSubString, m_pString );
		}

		// 文字列の長さでキャレット位置を取得
		ulCursorPos = GDGetStringLength( hDraw, m_pSubString );

		/* パスワード表示確認 */
		if( GetPasswordStatus() == TRUE ){
			/* パスワード表示 */
			ulLength = GDGetStringLength( hDraw, m_pString );
			_gtscpy( m_pSubString, m_pString );
			for( i = 0; i < ulLength; i++ ){
				m_pSubString[i] = '*';
			}
			m_pSubString[ulLength] = 0;
			pszString = m_pSubString;

		}else if( GetCommaStatus() == TRUE &&
				  GetFocusStatus() == FALSE){
			CreateCommaString();
			pszString = m_pSubString;
		}else{
			/* 通常表示 */
			// 全ての文字列を取得
			pszString = m_pString;
		}
		// 文字描画エリアのマージン調整
		GRDuplicateRect( &grInside, &grPhysical );
		grPhysical.nXmin = (short)(grPhysical.nXmin + m_gcCaption.nLeftMargin);
		grPhysical.nXmax = (short)(grPhysical.nXmax - m_gcCaption.nRightMargin);
		grPhysical.nYmin = (short)(grPhysical.nYmin + m_gcCaption.nTopMargin);
		grPhysical.nYmax = (short)(grPhysical.nYmax - m_gcCaption.nBottomMargin);
		if( grPhysical.nXmin > grPhysical.nXmax )
		{
			return;
		}
		if( grPhysical.nYmin > grPhysical.nYmax )
		{
			return;
		}

		/**/
		GetCaretInfo(hFont, ulCursorPos,
				&nStringWidth,
				&nWidth,
				&nCaretWidth,
				&nCaretHeight);

		/* 「非フォーカス」かつ「ブリンクする」かつ
		   「ブリンクタイプは表示・非表示」かつ「ブリンク状態ON」
			以外の場合 */
		if( !( GetFocusStatus() == FALSE
			&& GetBlinkEnableStatus() == TRUE
			&& GetBlinkType() == GCBLINK_CHANGE_VISIBLE_STRING
			&& GetBlinkStatus() == GCBLINK_BLINK_ON ) ){
			//--------------------------------
			// カレットの描画
			// フォーカス有り、キャレット有り表示か？
			if((GetFocusStatus() == TRUE)
			&& (GetFocusEffect() == GFOCUS_EFFECT_CURSOR))
			{
				//-----------
				// 文字の描画
				GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
				gcuCursor.ucType = 0x80;
				if(m_ulStyle & GTEXTBOXEX_CONVERTMODE_ROM) {
					gcuCursor.ucType |= GPI_CARET_INP_ROMA;
				}
				if(m_ulStyle & GTEXTBOXEX_CAPSLOCK_ON) {
					gcuCursor.ucType |= GPI_CARET_CAPSLOCK_ENABLE;
				}
				if(m_ulStyle & GTEXTBOXEX_INPUTMODE_OVERWRITE) {
					gcuCursor.ucType |= GPI_CARET_OVERWRITE_MODE;
				}
				GDShowCaret(hDraw, gcuCursor.ucType, 0, 0, 0, 0, 0);	// 一旦消す
				gcuCursor.ucType |= GPI_CARET_SHOW;
				gcuCursor.gcColor = m_gcRomModeColor;
				GDDrawCaptionCursorString( hDraw, &grInside, &m_gcCaption, &gcuCursor, ulCursorPos, pszString );
			}else {
				/* 「非フォーカス」かつ「スクロール状態が停止ではない」かつ
					「スクロールアクションがスクロールまたはエンド」*/
				if(  GetFocusStatus() == FALSE
				  && GetCaptionScrollStatus() != GCSCROLL_STATUS_STOP
				  && ( m_gcsScroll.ucAction == GCSCROLL_ACTION_SCROLL 
					|| m_gcsScroll.ucAction == GCSCROLL_ACTION_END) ){
					/* スクロール表示 */
					GDDrawCaptionScrollString( hDraw, &grInside, 
											&m_gcCaption, pszString, m_gcsScroll.gcspProperty.ucStartPosition, m_gcsScroll.lScrollPosition );
				
				}else{
					/* 通常表示 */
					GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
					GDDrawCaptionString( hDraw, &grInside, &m_gcCaption, pszString );
				}

				/* 画面切換え時にフォーカスありの拡張テキストボックスでカレット描画後、フォーカスなしの */
				/* 拡張テキストボックス描画でカレットを消す処理が行われないようにするため、フォーカスオ */
				/* ブジェクトが拡張テキストボックスでない場合カレットを消す								*/
				pFocusObject = GCWGetScreen()->GetFocus();

				if(pFocusObject == NULL){
					// カレットを消す
					GDShowCaret(hDraw, GPI_CARET_HIDE, 0, 0, 0, 0, 0);
				}
				else if(pFocusObject->GetType() != GTEXTBOXEX)
				{
					// カレットを消す
					GDShowCaret(hDraw, GPI_CARET_HIDE, 0, 0, 0, 0, 0);
				}
				/* 拡張テキストの設定が「フォーカス時カーソル表示しない」場合カレットを消す					*/
				else if( (GetFocusStatus( ) == TRUE)
				 	  && (GetFocusEffect( ) == GFOCUS_EFFECT_NON) )
				{
				// カレットを消す
				GDShowCaret(hDraw, GPI_CARET_HIDE, 0, 0, 0, 0, 0);
				}
			}
		}
		GFReleaseFont( hFont );
	}

	/* ブリンク設定「する」でブリンク状態がON */
	if( GetBlinkEnableStatus() == TRUE 
	 && GetBlinkStatus() == GCBLINK_BLINK_ON )
	{
		/* 非フォーカス時 */
		if( !(GetFocusStatus() == TRUE ) ){
			/* ブリンク時文字色変える場合 */
			if( GetBlinkType() == GCBLINK_CHANGE_STRING_COLOR ){
				hFont = GDSetSimpleFontResource( hDraw, m_usFontID ); /* 登録 */
				GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
				gcCaption = m_gcCaption;
				gcCaption.gcColor = GCBGetCaptionBlinkColor( &m_gcbBlink );
				/* 「非フォーカス」かつ「スクロール状態が"停止"でない」かつ
					「スクロール動作状態がスクロール中またはスクロール終わり」
				*/
				if( GetFocusStatus() == FALSE
					&& GetCaptionScrollStatus() != GCSCROLL_STATUS_STOP
					&& ( m_gcsScroll.ucAction == GCSCROLL_ACTION_SCROLL
					|| m_gcsScroll.ucAction == GCSCROLL_ACTION_END) ){ 
					GDDrawCaptionScrollString( hDraw, &grInside, 
											&gcCaption, pszString, m_gcsScroll.gcspProperty.ucStartPosition, m_gcsScroll.lScrollPosition ); /* 描画 */
				}else{
					/* 通常表示 */
					GDDrawCaptionString( hDraw, &grInside, &gcCaption, pszString );
				}
				GDSetDrawingMode( hDraw, GRASTER_OPERATION_REPLACE );
				GFReleaseFont( hFont );								  /* 開放 */
			}else if( GetBlinkType() == GCBLINK_CHANGE_WHOLE_COLOR ){
				GDSetDrawingMode( hDraw, GRASTER_OPERATION_XOR );
				GDSetPenColor( hDraw, NO_DRAW_COLOR );				/* 外周線なし 		*/
				GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, GCBGetCaptionBlinkColor( &m_gcbBlink ) );	/* 塗潰しブラシ設定	*/
				GDDrawRect( hDraw, &grInside );
				GDSetDrawingMode( hDraw, GRASTER_OPERATION_REPLACE );
			}
		}
	}

	return;
}

/*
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
 *						対応しているキーコードは以下の通りである。
 *							GK_BACKSPACE:	1文字戻る(消去あり)
 *							GK_LEFT:		1文字戻る(消去無し)
 *							GK_RIGHT		1文字進む(消去無し)
 *							GK_DELETE		1文字消去
 *
 *	<exception>		:
 *
 *	<histroy>		:
 *
 */
long GCTextBoxEx::KeyPress( unsigned short usKeyCode, unsigned long ulStatus )
{
	int		nLen;

	nLen = _gtslen(&m_szFepBuff[0]);
	if(nLen > 0)
	{	
		if(usKeyCode == GK_BACKSPACE) {
			m_szFepBuff[nLen - 1] = '\0';
		}
		/* 左右キーが入力されるとバッファクリア */
		else if(usKeyCode == GK_LEFT) {
			m_szFepBuff[0] = 0x0000;
		}
		/* 右キーは最後で無いならクリア */
		else if(usKeyCode == GK_RIGHT && m_ulCaretPos < _gtslen(m_pString)){
			m_szFepBuff[0] = 0x0000;
		}
	}

#if	0	/*デバッグ用コードです*/
	/* 特殊キーの処理を記述									*/
	if(usKeyCode == KEY_INSERT) {	// Insert Key
		/* 挿入/上書きモードを切り換える		*/
		m_ulStyle ^= GTEXTBOXEX_INPUTMODE_OVERWRITE;
		GCTextBoxEx::AddRefreshRect(NULL, 0);
	}
	else if(usKeyCode == KEY_ROM) {	//
		/* 通常/ローマ字入力モードを切り換える	*/
		m_ulStyle ^= GTEXTBOXEX_CONVERTMODE_ROM;
		GCTextBoxEx::AddRefreshRect(NULL, 0);
	}
#endif	/*デバッグ用コードです*/

	/* 親オブジェクト(GTextBox)の処理をコールする			*/
	return GCTextBox::KeyPress(usKeyCode, ulStatus);
}

/*
 *	<summary>		:	文字入力処理
 *
 *	<parameter>		:	(i)unsigned short usCharCode;	:文字コード
 *						(i)unsigned long ulStatus;		:状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対する文字入力処理を行う。
 *						文字コードとして1バイト分の文字がusCharCodeに
 *						設定されている場合には、半角文字として処理し
 *						2バイト分の文字が設定されている場合には全角文字として
 *						処理する。
 *
 *	<exception>		:
 *
 *	<histroy>		:
 *
 */
void GCTextBoxEx::Char(unsigned short usCharCode, unsigned long ulStatus)
{
	GCWDC *		pDC;
	HGDRAW		hDraw;
	GTCHAR *	pcNextChar;
	short		fFEP = FALSE;	/* カナ変換中TRUE	*/

	/* カナ変換がポーティングされていれば...	*/
	if(gftFunctionTable.fpGPIConvRomaToKana != NULL) {
		GTCHAR *	pszKanaBuff;
		int			i, nLen;
		short		nResult;

		/* 変換モードがローマ字モードならば...					*/
		if(m_ulStyle & GTEXTBOXEX_CONVERTMODE_ROM) {
			/* ローマ字カナ変換	*/
			nLen = _gtslen(&m_szFepBuff[0]);
			m_szFepBuff[nLen    ] = (GTCHAR)usCharCode;	/* 一旦バッファに保存	*/
			m_szFepBuff[nLen + 1] = 0x0000;				/*						*/
			nResult = gftFunctionTable.fpGPIConvRomaToKana(&m_szFepBuff[0], &pszKanaBuff);
			if(nResult == GPI_R2K_MATCH) {
				/* 一旦入力した確定前のアルファベットを消す */
				for(i = 0; i < nLen; i++) {
					GCTextBox::KeyPress(GK_BACKSPACE, ulStatus);
				}
				/* 上書きモードの場合は、確定したカナ文字分の文字を消去する */
				if(m_ulStyle & GTEXTBOXEX_INPUTMODE_OVERWRITE) {
					nLen = _gtslen(pszKanaBuff);
					if(nLen > 0) {
						for(i = 0; i < nLen; i++) {
							GCTextBox::KeyPress(GK_DELETE, ulStatus);
						}
					}
				}
				/* 確定したカナ文字列を入力		*/
				while(*pszKanaBuff) {
					GCTextBox::Char(pszKanaBuff[i], ulStatus);
					pszKanaBuff++;
				}
				m_szFepBuff[0] = 0x0000;		/* バッファクリア	*/
				return;
			}
			else if(nResult == GPI_R2K_NONE) {
				m_szFepBuff[0] = 0x0000;		/* バッファクリア	*/
			}
			else {
				fFEP = TRUE;		/* 変換中		*/
			}
		}
	}

	/* 入力モードが上書きモードならば、カーソル位置の文字を	*/
	/* 削除してから従来の処理をコールする					*/
	if((m_ulStyle & GTEXTBOXEX_INPUTMODE_OVERWRITE) && !fFEP) {
		/* 描画ハンドル取得		*/
		pDC = GCWGetScreen()->GetWDC();
		hDraw = pDC->GetHGDRAW();

		if(m_ulCaretPos < _gtslen(m_pString)) {
			pcNextChar = GDGetNextChar(hDraw, m_pString, &m_pString[m_ulCaretPos]);
			_gtscpy(m_pSubString, pcNextChar);
			_gtscpy(&m_pString[m_ulCaretPos], m_pSubString);
		}

	}

	/* 変換モードが通常モードならば...					*/
	/* 親オブジェクト(GTextBox)の処理をコールする		*/
	GCTextBox::Char(usCharCode, ulStatus);

	return;
}

/*
 *	<summary>	:	入力モード設定
 *
 *	<parameter>	:	short nMode;		:入力モード
 *											(GTEXTBOXEX_INPUTMODE_INSERT/
 *											 GTEXTBOXEX_INPUTMODE_OVERWRITE)
 *
 *	<return>	:	設定前の入力モードが返る
 *
 *	<description>
 *				:	
 *
 *	<history>	:	
 *
 */
short GCTextBoxEx::SetInputMode(short nMode)
{
	/* スタイルを変更 */
	switch(nMode) {
		case GTEXTBOXEX_INPUTMODE_OVERWRITE:
			m_ulStyle |= GTEXTBOXEX_INPUTMODE_OVERWRITE;
			break;
		case GTEXTBOXEX_INPUTMODE_INSERT:
			m_ulStyle &= (~GTEXTBOXEX_INPUTMODE_OVERWRITE);
			break;
		default:
			/* 引数不正	*/
			return FALSE;
	}

	/* カレットのシェイプを変更		*/
	GCTextBoxEx::AddRefreshRect(NULL, 0);

	return TRUE;
}

/*
 *	<summary>	:	入力モード取得
 *
 *	<parameter>	:	なし
 *
 *	<return>	:	設定されている入力モードが返る
 *
 *	<description>
 *				:	
 *
 *	<history>	:	
 *
 */
short GCTextBoxEx::GetInputMode(void)
{
	/* スタイルで戻り値を変更	*/
	if(m_ulStyle & GTEXTBOXEX_INPUTMODE_OVERWRITE) {
		return GTEXTBOXEX_INPUTMODE_OVERWRITE;
	}
	else {
		return GTEXTBOXEX_INPUTMODE_INSERT;
	}
}

/*
 *	<summary>	:	入力文字変換モード設定
 *
 *	<parameter>	:	short nMode;		:入力モード
 *											(GTEXTBOXEX_CONVERTMODE_NONE/
 *											 GTEXTBOXEX_CONVERTMODE_ROM)
 *
 *	<return>	:	設定前の入力モードが返る
 *
 *	<description>
 *				:	
 *
 *	<history>	:	
 *
 */
short GCTextBoxEx::SetConvertMode(short nMode)
{
	/* スタイルを変更 */
	switch(nMode) {
		case GTEXTBOXEX_CONVERTMODE_ROM:
			m_ulStyle |= GTEXTBOXEX_CONVERTMODE_ROM;
			break;
		case GTEXTBOXEX_CONVERTMODE_NONE:
			m_ulStyle &= (~GTEXTBOXEX_CONVERTMODE_ROM);
			break;
		default:
			/* 引数不正	*/
			return FALSE;
	}

	/* カレットのシェイプを変更		*/
	GCTextBoxEx::AddRefreshRect(NULL, 0);

	return TRUE;
}

/*
 *	<summary>	:	入力文字変換モード取得
 *
 *	<parameter>	:	なし
 *
 *	<return>	:	設定されている変換モードが返る
 *
 *	<description>
 *				:	
 *
 *	<history>	:	
 *
 */
short GCTextBoxEx::GetConvertMode(void)
{
	/* スタイルで戻り値を変更	*/
	if(m_ulStyle & GTEXTBOXEX_CONVERTMODE_ROM) {
		return GTEXTBOXEX_CONVERTMODE_ROM;
	}
	else {
		return GTEXTBOXEX_CONVERTMODE_NONE;
	}
}

/*
 *	<summary>	:	CapsLock状態設定
 *
 *	<parameter>	:	(i)short nMode;		:CapsLock状態
 *											(GTEXTBOXEX_CAPSLOCK_ON/GTEXTBOXEX_CAPSLOCK_OFF)
 *
 *	<return>	:	設定前のCapsLock状態が返る
 *
 *	<description>
 *				:	
 *
 *	<history>	:	
 *
 */
short GCTextBoxEx::SetCapslockMode(short nMode)
{
	/* スタイルを変更 */
	switch(nMode) {
		case GTEXTBOXEX_CAPSLOCK_ON:
			m_ulStyle |= GTEXTBOXEX_CAPSLOCK_ON;
			break;
		case GTEXTBOXEX_CAPSLOCK_OFF:
			m_ulStyle &= (~GTEXTBOXEX_CAPSLOCK_ON);
			break;
		default:
			/* 引数不正	*/
			return FALSE;
	}

	/* カレットのシェイプを変更		*/
	GCTextBoxEx::AddRefreshRect(NULL, 0);

	return TRUE;
}

/*
 *	<summary>	:	CapsLock状態取得
 *
 *	<parameter>	:	なし
 *
 *	<return>	:	設定されているCapsLock状態が返る
 *
 *	<description>
 *				:	
 *
 *	<history>	:	
 *
 */
short GCTextBoxEx::GetCapslockMode(void)
{
	/* スタイルで戻り値を変更	*/
	if(m_ulStyle & GTEXTBOXEX_CAPSLOCK_ON) {
		return GTEXTBOXEX_CAPSLOCK_ON;
	}
	else {
		return GTEXTBOXEX_CAPSLOCK_OFF;
	}
}

/*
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
 *
 *	<histroy>		:
 *
 */
void GCTextBoxEx::SetVisibleStatus( short fStatus )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( GetVisibleStatus() == fStatus ){
		return;
	}
#endif

	/* 非表示ならばカレットを消去する		*/
	if(!fStatus) {
		GCWDC *	pDC = GCWGetScreen()->GetWDC();
		HGDRAW	hDraw = pDC->GetHGDRAW();

		GDShowCaret(hDraw, GPI_CARET_HIDE, 0, 0, 0, 0, 0);
	}

	/* 親オブジェクト(GTextBox)の処理をコールする		*/
	GCTextBox::SetVisibleStatus(fStatus);
}

