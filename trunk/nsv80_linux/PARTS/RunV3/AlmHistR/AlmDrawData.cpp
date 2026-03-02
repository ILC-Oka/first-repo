// ============================================================================
// @(h) AlmDrawData.cpp

//	
//	アラームサマリ履歴描画関連の関数群
//	

#include "partscommoninclude.h"
#include "StructAlmHist.h"
#include "RCDLLH.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


/**
* 文字列の前後に半角ｽﾍﾟｰｽを追加する
* @param	TCHAR	*pszTitle\n
*					ｽﾍﾟｰｽを追加する文字列
* @param	short	nCnt\n
*					ｽﾍﾟｰｽの数（1=1つ、その他=2つ）
* @param	shrort	nOptDisp\n
*					ｽﾍﾟｰｽを追加有無（1=追加不要、その他=追加必要）
*
* @return	なし \n
*
* @note		NSV62:新規作成
*/
static void AddStrSpace( TCHAR *pszTitle, short nCnt, short nOptDisp ){
	char	cTemp[128];
	char	cChgTitle[128];

	if( nOptDisp==1 ){ return; }

#ifdef UNICODE
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, pszTitle, -1, cTemp, sizeof(cTemp), NULL, NULL);
#else
	strcpy( cTemp, pszTitle );
#endif
	if( nCnt == 1 ){
		sprintf( cChgTitle, " %s ", cTemp );
	}else{
		sprintf( cChgTitle, "  %s  ", cTemp );
	}

#ifdef UNICODE
	MultiByteToWideChar( CP_ACP, 0, cChgTitle, -1, pszTitle, 128 );
#else
	strcpy( pszTitle, cChgTitle );
#endif
	return;
}

/**
* アラームサマリのタイトル行描画
* @param	void	*pHandle \n
*			I : 部品ハンドル
* @param	void	*lParam \n
*			I : IPPIイベントパラメータ
* @param	AGSWINDOW_SYS *agsGS \n
*			I : 描画ハンドル
* @param	IPSS_CAPTION pCaption \n
*			I : 文字列設定情報
* @param	short	*nPosx \n
*			I : 各項目のX座標（表示する項目のみのﾘｽﾄ）
* @param	RECT	*rInside \n
*			I : アラームデータ描画矩形領域 \n
* @param	short	nLenOn \n
*			I : 発生日時文字列の文字数（半角で計算）
* @param	short	nLenOff \n
*			I : 解除日時文字列の文字数（半角で計算）
* @param	short	nLenChk \n
*			I : 確認日時文字列の文字数（半角で計算）
*
* @return	なし \n
*
* @note		NSV62:新規作成
*
* @todo 1.	2007.05.08 [NSV700] きれいなフォント対応 フォント描画時に背景色を渡す \n
* @Todo 2.	横スクロールする時に、描画範囲内のタイトルが表示される。
*/
void DrawAlmTitle( 
		void			*pHandle,
		void			*lParam,
		AGSWINDOW_SYS	*agsGS,
		IPSS_CAPTION	*pCaption,
		int				*nPosx,
		RECT			*rInside,
		short			nLenOn,
		short			nLenOff,
		short			nLenChk
){
	PPANEL_ALMHIST_RUN	pMem;
	TCHAR				szTitle[128];
	char				cTemp[128];
	short				nTime1,nTime2;
	short				nPosCnt;
	RECT				rBox;
	WORD				wLangNum;
	int					nRightPos;
	short				nSpace;
	WORD				wDispOption;

	// パラメータチェック
	if( (pHandle==NULL) || (lParam==NULL) || (agsGS==NULL) ||
		(pCaption==NULL)  || (nPosx==NULL) || (rInside==NULL) ){
		return;
	}

	// 初期設定
	pMem = (PPANEL_ALMHIST_RUN)IPSSGetMyData( pHandle );
	wLangNum = IPSSGetCurrentLanguage( pHandle );
	nRightPos = rInside->right - pMem->nScrollBarWidth*pMem->nDispScroll;

	if( pMem->nDispDate ){ wDispOption = DATE_DISP_OCCUR|DATE_DISP_RELEASE|DATE_DISP_CHECK; }
	else				 { wDispOption = 0x0000; }

	// １項目目のタイトル文字列を描画する矩形を設定する（全ての項目でtopとbottomは同じ）
	rBox.top    = rInside->top + 1;
	rBox.bottom = rBox.top + pMem->bLineHeight;
	nPosCnt     = 0;
	if ( GetAlarmStatus(pHandle) != NO_DISP_ALM_STATUS1 ) {	/* ｽﾃｰﾀｽ表示有り */
		rBox.left  = nPosx[nPosCnt++]+2;
		rBox.right = nPosx[nPosCnt++]+1;
	}else{
		rBox.left  = rInside->left   +1;
		rBox.right = nPosx[nPosCnt++]+1;
	}

	// 間隔を詰めない時の日時ﾀｲﾄﾙのｽﾍﾟｰｽ挿入数
	if(pMem->nDispDate){
		nSpace = 1;
	}else{
		nSpace = 2;
	}

	// 「発生時刻」,「解除時刻」,「確認時刻」の長い版文字列長
	IPSSLoadString( pHandle, IDS_T_TIME_ON_L, szTitle );
#ifdef UNICODE
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)szTitle, -1, cTemp, 128, NULL, NULL);
#else
	strcpy(cTemp,szTitle);
#endif
	nTime1 = (short)strlen( cTemp );

	// 間隔を詰めない場合は日時文字の前後に半角ｽﾍﾟｰｽが追加されるため補正する
	if( pMem->nOptDisp == 0 ){ nTime1 += 2; }

	///////////////////////////////////////////////////////////////////////////
	// 発生日時 or 発生／解除別行表示
	if(pMem->nDispOnDtTime == 0) {	// nDispOnDtTime==0で表示あり

		// 「発生／解除」の長い版文字列長
		IPSSLoadString( pHandle, IDS_T_TIME_ONOFF_L, szTitle );
#ifdef UNICODE
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)szTitle, -1, cTemp, 128, NULL, NULL);
#else
		strcpy(cTemp,szTitle);
#endif
		nTime2 = (short)strlen( cTemp );

		// 間隔を詰めない場合は日時文字の前後に半角ｽﾍﾟｰｽが追加されるため補正する
		if( pMem->nOptDisp == 0 ){ nTime2 += 2; }

		// 発生/解除を別行に表示
		if( IsAlmDispHistory( pMem ) && (pMem->nDispHistFormat==1) && (pMem->nDispOffDtTime==0) ){
			if(pMem->nDispDate){
				IPSSLoadString( pHandle, IDS_T_DATE_ONOFF, szTitle );
			}else if(nLenOn>=nTime2){	// 「長い版」表示可能
				IPSSLoadString( pHandle, IDS_T_TIME_ONOFF_L, szTitle );
			}else{
				IPSSLoadString( pHandle, IDS_T_TIME_ONOFF_S, szTitle );
			}
		}
		// 発生日時表示
		else{
			if(pMem->nDispDate){
				IPSSLoadString( pHandle, IDS_T_DATE_ON, szTitle );
			}else if(nLenOn>=nTime1){	// 「長い版」表示可能
				IPSSLoadString( pHandle, IDS_T_TIME_ON_L, szTitle );
			}else{
				IPSSLoadString( pHandle, IDS_T_TIME_ON_S, szTitle );
			}
		}
		AddStrSpace( szTitle, nSpace, pMem->nOptDisp );
		// todo 1.
		IPSSDrawCaptionEx( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
							agsGS, &rBox, pCaption,
							szTitle,&pMem->nFontNum[wLangNum], pMem->nBkColor );
		rBox.left  = rBox.right+1;
		rBox.right = nPosx[nPosCnt++]+1;
		// 日付表示最適化ｵﾌﾟｼｮﾝ指定時は他の項目の日付を表示しない
		if( pMem->nDateOption ){
			wDispOption &= ~DATE_DISP_RELEASE;
			wDispOption &= ~DATE_DISP_CHECK;
		}
	}
	///////////////////////////////////////////////////////////////////////////
	// 解除日時
	if( ( ( IsAlmDispOccurrence( pMem ) ) ||			// 発生中ｱﾗｰﾑは常に解除を同じ行に表示する
		  (pMem->nDispHistFormat==0)  ) &&	// nDispHistFormat==0で発生/解除を同じ行に表示
		(pMem->nDispOffDtTime == 0)     ){	// nDispOnDtTime==0で表示あり
		if(wDispOption & DATE_DISP_RELEASE){
			IPSSLoadString( pHandle, IDS_T_DATE_OFF, szTitle );
		}else if(nLenOff>=nTime1){	// 「長い版」表示可能
			IPSSLoadString( pHandle, IDS_T_TIME_OFF_L, szTitle );
		}else{
			IPSSLoadString( pHandle, IDS_T_TIME_OFF_S, szTitle );
		}
		AddStrSpace( szTitle, nSpace, pMem->nOptDisp );
		// todo 1.
		IPSSDrawCaptionEx( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
							agsGS, &rBox, pCaption,
							szTitle,&pMem->nFontNum[wLangNum], pMem->nBkColor );
		rBox.left  = rBox.right+1;
		rBox.right = nPosx[nPosCnt++]+1;
		// 日付表示最適化ｵﾌﾟｼｮﾝ指定時は他の項目の日付を表示しない
		if( pMem->nDateOption ){
			wDispOption &= ~DATE_DISP_CHECK;
		}
	}
	///////////////////////////////////////////////////////////////////////////
	// 確認日時
	if(pMem->nDispConfirmTime){
		if(wDispOption & DATE_DISP_CHECK){
			IPSSLoadString( pHandle, IDS_T_DATE_CHK, szTitle );
		}else if(nLenChk>=nTime1){	// 「長い版」表示可能
			IPSSLoadString( pHandle, IDS_T_TIME_CHK_L, szTitle );
		}else{
			IPSSLoadString( pHandle, IDS_T_TIME_CHK_S, szTitle );
		}
		AddStrSpace( szTitle, nSpace, pMem->nOptDisp );
		// todo 1.
		IPSSDrawCaptionEx( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
							agsGS, &rBox, pCaption,
							szTitle,&pMem->nFontNum[wLangNum], pMem->nBkColor );
		rBox.left  = rBox.right+1;
		rBox.right = nPosx[nPosCnt++]+1;
	}

	///////////////////////////////////////////////////////////////////////////
	// グループ番号
	// Todo.2 CB/146 修正
	if(pMem->nDispGroupNo && (rBox.left < nRightPos) ){
		if (pMem->nOptDisp == 0) {
			IPSSLoadString( pHandle, IDS_T_GROUP_L, szTitle );
		} else {									// 表示を詰める
			IPSSLoadString( pHandle, IDS_T_GROUP_S, szTitle );
		}
		// todo 1.
		IPSSDrawCaptionEx( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
							agsGS, &rBox, pCaption,
							szTitle,&pMem->nFontNum[wLangNum], pMem->nBkColor );
		rBox.left  = rBox.right+1;
		rBox.right = nPosx[nPosCnt++]+1;
	}
	// 表示種類
	// Todo.2 CB/146 修正
	if(pMem->nDispClass && (rBox.left < nRightPos) ){
		if (pMem->nOptDisp == 0) {
			IPSSLoadString( pHandle, IDS_T_TYPE_L, szTitle );
		} else {									// 表示を詰める
			IPSSLoadString( pHandle, IDS_T_TYPE_S, szTitle );
		}
		// todo 1.
		IPSSDrawCaptionEx( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
							agsGS, &rBox, pCaption,
							szTitle,&pMem->nFontNum[wLangNum], pMem->nBkColor );
		rBox.left  = rBox.right+1;
		rBox.right = nPosx[nPosCnt++]+1;
	}
	// 優先度
	// Todo.2 CB/146 修正
	if(pMem->nDispPriority && (rBox.left < nRightPos) ){
		IPSSLoadString( pHandle, IDS_T_ORDER, szTitle );
		AddStrSpace( szTitle, 1, pMem->nOptDisp );
		// todo 1.
		IPSSDrawCaptionEx( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
							agsGS, &rBox, pCaption,
							szTitle,&pMem->nFontNum[wLangNum], pMem->nBkColor );
		rBox.left  = rBox.right+1;
		rBox.right = nPosx[nPosCnt++]+1;
	}
	// 回数
	// Todo.2 CB/146 修正
	if(pMem->nDispCount && (rBox.left < nRightPos) ){
		IPSSLoadString( pHandle, IDS_T_CNT, szTitle );
		AddStrSpace( szTitle, 1, pMem->nOptDisp );
		// todo 1.
		IPSSDrawCaptionEx( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
							agsGS, &rBox, pCaption,
							szTitle,&pMem->nFontNum[wLangNum], pMem->nBkColor );
		rBox.left  = rBox.right+1;
		rBox.right = nPosx[nPosCnt++]+1;
	}
	// 付属情報１
	// Todo.2 CB/146 修正
	if(pMem->nDispOption1 && (rBox.left < nRightPos) ){
		IPSSLoadString( pHandle, IDS_T_OPT1, szTitle );
		AddStrSpace( szTitle, 1, pMem->nOptDisp );
		// todo 1.
		IPSSDrawCaptionEx( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
							agsGS, &rBox, pCaption,
							szTitle,&pMem->nFontNum[wLangNum], pMem->nBkColor );
		rBox.left  = rBox.right+1;
		rBox.right = nPosx[nPosCnt++]+1;
	}
	// 付属情報２
	// Todo.2 CB/146 修正
	if(pMem->nDispOption2 && (rBox.left < nRightPos) ){
		IPSSLoadString( pHandle, IDS_T_OPT2, szTitle );
		AddStrSpace( szTitle, 1, pMem->nOptDisp );
		// todo 1.
		IPSSDrawCaptionEx( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
							agsGS, &rBox, pCaption,
							szTitle,&pMem->nFontNum[wLangNum], pMem->nBkColor );
		rBox.left  = rBox.right+1;
		rBox.right = nPosx[nPosCnt++]+1;
	}
	// 付属情報３
	// Todo.2 CB/146 修正
	if(pMem->nDispOption3 && (rBox.left < nRightPos) ){
		IPSSLoadString( pHandle, IDS_T_OPT3, szTitle );
		AddStrSpace( szTitle, 1, pMem->nOptDisp );
		// todo 1.
		IPSSDrawCaptionEx( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
							agsGS, &rBox, pCaption,
							szTitle,&pMem->nFontNum[wLangNum], pMem->nBkColor );
		rBox.left  = rBox.right+1;
		rBox.right = nPosx[nPosCnt++]+1;
	}
	// アラームメッセージ
	if( rBox.left < nRightPos ){
		rBox.right = nRightPos;
		IPSSLoadString( pHandle, IDS_T_MESSAGE, szTitle );
		// todo 1.
		IPSSDrawCaptionEx( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
							agsGS, &rBox, pCaption,
							szTitle,&pMem->nFontNum[wLangNum], pMem->nBkColor );
	}
	return;
}
