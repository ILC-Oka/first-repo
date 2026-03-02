// ============================================================================
// @(h) AlmHEvent.cpp
//
//		SelectAlarmDispType		: 重中低ｲﾍﾞﾝﾄの選択用ﾎﾟｯﾌﾟｱｯﾌﾟﾒﾆｭｰ表示
//		ALM_GetButtonRect		: スクロールボタンの矩形範囲取得
//		GetIconRect				: アイコンの矩形範囲取得
//		PartsAlmHistEvent		: タッチ位置による実行イベントの決定
//		CheckAlarmType			: アラーム／イベント種別のチェック
//		GetSummaryArray			: アラーム履歴のソート結果設定


//	
//	アラーム・イベントサマリ履歴部品のイベント処理
//	

#include "partscommoninclude.h"
#include "StructAlmHist.h"
#include "RCDLLH.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

// 2000.2.10 ﾀｲﾌﾟ選択Popup
int SelectAlarmDispType(void *pHandle,PPANEL_ALMHIST_RUN partsData,rect *rIcon)
{
	HMENU hMenu = (HMENU)NULL;
	HWND hWnd = IPSSGetHwnd(pHandle);
	int i;
	int iRet = 0;
	POINT ptc;
	_TCHAR szMenu[100];
	int nFlag[4],nID;
	int nDirection = 0;

#ifdef _LINUX /* OS-9のポップアップ処理必要 2000.2.12 */
/*KIMURA 2000/10/02 HMLアイコン（チェック付きリスト）が機能しない start*/
	RECT PopupFrame;
/*KIMURA 2000/10/02 HMLアイコン（チェック付きリスト）が機能しない end*/

	iRet = 0;
	LPCTSTR szItem[4];
	TCHAR szItem2[4][32];

	/* LoadStringを使用するように変更 2001.12.15 T.Shimizu */
	LoadString( (HINSTANCE)IPSSGetDefaultResourceInstance( pHandle ), IDS_ALARM_HIGH,   szItem2[0], 32 );
	LoadString( (HINSTANCE)IPSSGetDefaultResourceInstance( pHandle ), IDS_ALARM_MIDDLE, szItem2[1], 32 );
	LoadString( (HINSTANCE)IPSSGetDefaultResourceInstance( pHandle ), IDS_ALARM_LOW,    szItem2[2], 32 );
	LoadString( (HINSTANCE)IPSSGetDefaultResourceInstance( pHandle ), IDS_ALARM_EVENT,  szItem2[3], 32 );

	szItem[0] = &szItem2[0][0];
	szItem[1] = &szItem2[1][0];
	szItem[2] = &szItem2[2][0];
	szItem[3] = &szItem2[3][0];
	RECT rBounds;
	rBounds.left = rIcon->Xmin;
	rBounds.right = rIcon->Xmax;
	rBounds.top = rIcon->Ymin;
	rBounds.bottom = rIcon->Ymax;
	/*	メニュー項目登録 */
	nFlag[0]=partsData->nDispAlarmH;
	nFlag[1]=partsData->nDispAlarmM;
	nFlag[2]=partsData->nDispAlarmL;
	nFlag[3]=partsData->nDispEvent;
	PopupFrame.left = 0;
	PopupFrame.right = 0;
	PopupFrame.top = 0;
	PopupFrame.bottom = 0;
	iRet = IPSSPopUpMenuSel(pHandle,4,0,szItem,&rBounds,&PopupFrame,nFlag);
#else /*LINUX*/
	//	座標をクライアント座標からスクリーン座標へ変換 
	ptc.x = rIcon->Xmin;
	ptc.y = rIcon->Ymin;
	ClientToScreen(hWnd, &ptc);
	
	//	ポップアップメニュー作成 
	hMenu = CreatePopupMenu();
	if ( hMenu == (HMENU)NULL )
		return(-1);
	
	//	メニュー項目登録 
	nFlag[0]=partsData->nDispAlarmH;
	nFlag[1]=partsData->nDispAlarmM;
	nFlag[2]=partsData->nDispAlarmL;
	nFlag[3]=partsData->nDispEvent;
#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
	nID = IDS_SELECT_TYPE1;
#else
	nID = GetThreadLocale();
	nID = ((GetThreadLocale() & 0xff)==LANG_ENGLISH)? IDS_SELECT_TYPE5:IDS_SELECT_TYPE1;
#endif
	for ( i = 0 ; i < 4 ; i++ )
	{
		LoadString( GetModuleHandle( TEXT("AlmHistr.dll") ), nID+i, szMenu, 100 );
		if(nFlag[i])
			AppendMenu(hMenu, MFT_STRING | MF_CHECKED, 41000 + i, szMenu);
		else
			AppendMenu(hMenu, MFT_STRING, 41000 + i, szMenu);
	}
	
	//	メニュー表示 
	if(nDirection){		// 下方向
#ifdef _WIN32_WCE
		iRet = TrackPopupMenu(hMenu, TPM_LEFTALIGN | TPM_RETURNCMD | TPM_TOPALIGN,
						ptc.x, ptc.y, 0, hWnd, NULL);
#else
		iRet = TrackPopupMenu(hMenu, TPM_LEFTALIGN | TPM_RETURNCMD | TPM_TOPALIGN | TPM_LEFTBUTTON,
						ptc.x, ptc.y, 0, hWnd, NULL);
#endif
	} else {			// 上方向
#ifdef _WIN32_WCE
		iRet = TrackPopupMenu(hMenu, TPM_LEFTALIGN | TPM_RETURNCMD | TPM_BOTTOMALIGN ,
						ptc.x, ptc.y, 0, hWnd, NULL);
#else
		iRet = TrackPopupMenu(hMenu, TPM_LEFTALIGN | TPM_RETURNCMD | TPM_BOTTOMALIGN | TPM_LEFTBUTTON,
						ptc.x, ptc.y, 0, hWnd, NULL);
#endif
	}
	if ( iRet == 0 )
	{
		//	未選択
		//	メニューの破棄
		DestroyMenu(hMenu);
		return(-10);
	}
	else if ( iRet == -1 )
	{
		//	エラー
		//	メニューの破棄
		DestroyMenu(hMenu);
		return(-3);
	}
	
	iRet = iRet - 41000;
	
	//	メニューの破棄
	DestroyMenu(hMenu);
#endif /*LINUX*/
	switch(iRet){
	case 0:
		partsData->nDispAlarmH = 1-nFlag[0];
		break;
	case 1:
		partsData->nDispAlarmM = 1-nFlag[1];
		break;
	case 2:
		partsData->nDispAlarmL = 1-nFlag[2];
		break;
	case 3:
		partsData->nDispEvent = 1-nFlag[3];
		break;
	default:
	   return  iRet;
	}
	return 0;
}

//ボタンの矩形座標をセット
void ALM_GetButtonRect(void *pHandle, rect& r, rect& rBar, int nKind )
{
	PPANEL_ALMHIST_RUN pMem = (PPANEL_ALMHIST_RUN)IPSSGetMyData(pHandle);

	WORD wHeight = 0;
	WORD wWidth = 0;

	if (nKind <= 3) {
	//縦サイズを計算
		wHeight = pMem->nScrollBarHeight;
	if( pMem->nOneLineScroll && pMem->nMultiLineScroll ) {
		if((WORD)(rBar.Ymax - rBar.Ymin + 1) < pMem->nScrollBarHeight * 4)
			wHeight = (rBar.Ymax - rBar.Ymin + 1) / 4;
	} else if(pMem->nOneLineScroll || pMem->nMultiLineScroll) {
		if((WORD)(rBar.Ymax - rBar.Ymin + 1) < pMem->nScrollBarHeight * 2)
			wHeight = (rBar.Ymax - rBar.Ymin + 1) / 2;
	}
/*KIMURA 2000/11/25 FFBM-1085 縦の幅を小さくするとアイコンがはみ出す start */
	if( rBar.Ymin > rBar.Ymax ){
		rBar.Ymax = rBar.Ymin;
		wHeight = 0;
	}
/*KIMURA 2000/11/25 FFBM-1085 縦の幅を小さくするとアイコンがはみ出す end */
	} else {
		int nIcon = 0;
		if( pMem->nIconNew
			|| pMem->nIconOld
			|| pMem->nIconHighPriority
			|| pMem->nIconLowPriority
			|| pMem->nIconHighTimes
			|| pMem->nIconLowTimes
			|| pMem->nIconDel
			|| pMem->nIconPrint
			|| pMem->nIconConfirm
			|| pMem->nIconAllSelect
			|| pMem->nIconCancel
			|| pMem->nIconSelectType )
		{
			nIcon = 1;
		}

		if ( nIcon == 1 ) {
			wWidth = pMem->nIconWidth;
		} else {
			wWidth = pMem->nScrollBarWidth;
		}
		
		if( pMem->pOption->nHOneScroll && pMem->pOption->nHMultiScroll ) {
			if((WORD)(rBar.Xmax - rBar.Xmin + 1) < pMem->nScrollBarWidth * 4)
				wWidth = (rBar.Xmax - rBar.Xmin + 1) / 4;
		} else if(pMem->pOption->nHOneScroll || pMem->pOption->nHMultiScroll) {
			if((WORD)(rBar.Xmax - rBar.Xmin + 1) < pMem->nScrollBarWidth * 2)
				wWidth = (rBar.Xmax - rBar.Xmin + 1) / 2;
		}

		if( rBar.Xmin > rBar.Xmax ){
			rBar.Xmax = rBar.Xmin;
			wWidth = 0;
		}
	}

	switch(nKind) {
	case DOUBLEUPARROW:
		if(pMem->nOneLineScroll) {
			set_rect(&r, rBar.Xmin, rBar.Ymin + wHeight, rBar.Xmax, rBar.Ymin + wHeight * 2 - 1);
			break;
		}
		//Control through
	case UPARROW:
		set_rect(&r, rBar.Xmin, rBar.Ymin, rBar.Xmax, rBar.Ymin + wHeight - 1);
		break;
	case DOUBLEDOWNARROW:
		if(pMem->nOneLineScroll) {
			set_rect(&r, rBar.Xmin, rBar.Ymax - wHeight * 2 + 1, rBar.Xmax, rBar.Ymax - wHeight);
			break;
		}
		//Control through
	case DOWNARROW:
		set_rect(&r, rBar.Xmin, rBar.Ymax - wHeight + 1, rBar.Xmax, rBar.Ymax);
		break;


	case DOUBLELEFTARROW:
		if (pMem->pOption->nHOneScroll == 1) {
			set_rect(&r, rBar.Xmin + wWidth, rBar.Ymin, rBar.Xmin + wWidth*2, rBar.Ymax);
			break;
		}
	case LEFTARROW:
		set_rect(&r, rBar.Xmin, rBar.Ymin, rBar.Xmin + wWidth, rBar.Ymax);
		break;
	case DOUBLERIGHTARROW:
		if (pMem->pOption->nHOneScroll == 1) {
			set_rect(&r, rBar.Xmax - wWidth*2, rBar.Ymin, rBar.Xmax-wWidth, rBar.Ymax);
			break;
		}
	case RIGHTARROW:
		set_rect(&r, rBar.Xmax - wWidth, rBar.Ymin, rBar.Xmax, rBar.Ymax);
		break;
	}
}

//ボタンの矩形座標をセット
static void GetIconRect(void *pHandle, rect& r, rect& rBar, int nKind )
{
	PPANEL_ALMHIST_RUN pMem = (PPANEL_ALMHIST_RUN)IPSSGetMyData(pHandle);

	//サイズをset
	WORD wWidth = pMem->nIconWidth;
	WORD wHeight = pMem->nIconHeight;

	set_rect(&r, rBar.Xmin + nKind*wWidth, rBar.Ymax - wHeight, rBar.Xmin + (nKind+1)*wWidth, rBar.Ymax);
}

WORD GetLines( void* pHandle )
{
	rect rBar,rBox;
	short nEdgeSize;
	rect rInside,rLine;
	WORD wX,wY;
	RECT rBounds,rectFrame;
	PPANEL_ALMHIST_RUN pMem = (PPANEL_ALMHIST_RUN)IPSSGetMyData( pHandle );
	point pt;
	short lang,nLines,i,nLineHeight;
	int nIcon = 0;
	
	IPSSGetMyRect( pHandle, &rBounds );
	IPSSGetMyFrame( pHandle, &rectFrame );
	IPSSGetMousePosition( pHandle,&wX,&wY);
	
	pt.X = wX;
	pt.Y = wY;

	nEdgeSize = (pMem->nLineSize + (1 - pMem->nNoEdge)) + (1 - pMem->nNoEdge);
	rInside.Xmin = (short)(rBounds.left + rectFrame.left + nEdgeSize);
	rInside.Ymin = (short)(rBounds.top + rectFrame.top + nEdgeSize-1);		// 00.12.5 K.Konomi 最下行が押せなくなる件修正
	rInside.Xmax = (short)(rBounds.right + rectFrame.left - nEdgeSize);
	rInside.Ymax = (short)(rBounds.bottom + rectFrame.top - nEdgeSize);

	lang = IPSSGetCurrentLanguage( pHandle );
	if(pMem->bLineHeight > 0){
		nLineHeight = pMem->bLineHeight;
	}else{
		// 2007.05.10 描画文字列を渡す。高さは変わらないので空白を渡す。
		TCHAR szString[10] = { 0x20 };
		nLineHeight = (short)(IPSSGetFontHeight( pHandle, (IPSS_CAPTION*)&pMem->pCaption[lang], szString ) * 1.2);
	}
	// 2000.2.9
	if( pMem->nIconNew || pMem->nIconOld || pMem->nIconHighPriority || pMem->nIconLowPriority
			|| pMem->nIconHighTimes || pMem->nIconLowTimes || pMem->nIconDel ||
			pMem->nIconPrint || pMem->nIconConfirm || pMem->nIconAllSelect ||
			pMem->nIconCancel || pMem->nIconSelectType){
		nIcon = 1;
		nLines = (rInside.Ymax - rInside.Ymin-pMem->nIconHeight)/nLineHeight;
	}
	else if (pMem->pOption->nHScroll) {
		//横スクロールバー表示の場合、アイコンの表示高さ分引く
		//縦スクロールバーの設定は見ていないので注意
		nIcon = 1;
		nLines = (rInside.Ymax - rInside.Ymin - pMem->nIconHeight) / nLineHeight;
	} else {
		nIcon = 0;
		nLines = (rInside.Ymax - rInside.Ymin)/nLineHeight;
	}

	return nLines;
}

/**
* アラーム履歴部品上のタッチ位置から何のイベントを行うか決定する
* @param	void	*pHandle \n
*					I: 部品ハンドルのポインタ\n
* @param	WORD	*wLine\n
*					レコード押下時の行位置
* @param	rect	rIcon\n
*					アイコン押下時の矩形範囲
*
* @return	int		実行するイベント種別\n
*					1 : 1行アップ \n
*					2 : 1行ダウン \n
*					3 : 行選択 \n
*					4 : 選択項目無し \n
*					5 : 1ページアップ \n
*					6 : 1ページダウンアップ \n
*					7 : メッセージ全体表示要求 \n
*					10-21 : アイコン処理 \n
*
* @note		NSV62:タイトル行押下チェック・メッセージ範囲押下チェック追加
* @todo 1.	2007.05.09 [NSV700] きれいなフォント対応 \n
* @todo 2.	2015.07.17 [APT14-018] アイコンの右側を押すと、右隣のアイコンが動作する不具合修正
*/
int PartsAlmHistEvent(
			void* pHandle,	//(i)部品ハンドル
			WORD *wLine,
			rect *rIcon)
{
	rect rBar,rBox;
	short nEdgeSize;
	rect rInside,rLine;
	WORD wX,wY;
	RECT rBounds,rectFrame;
	PPANEL_ALMHIST_RUN pMem = (PPANEL_ALMHIST_RUN)IPSSGetMyData( pHandle );
	point pt;
	short lang,nLines,i,nLineHeight;
	int nIcon = 0;
	
	IPSSGetMyRect( pHandle, &rBounds );
	IPSSGetMyFrame( pHandle, &rectFrame );
	IPSSGetMousePosition( pHandle,&wX,&wY);
	
	pt.X = wX;
	pt.Y = wY;

	nEdgeSize = (pMem->nLineSize + (1 - pMem->nNoEdge)) + (1 - pMem->nNoEdge);
	rInside.Xmin = (short)(rBounds.left + rectFrame.left + nEdgeSize);
	rInside.Ymin = (short)(rBounds.top + rectFrame.top + nEdgeSize-1);		// 00.12.5 K.Konomi 最下行が押せなくなる件修正
	rInside.Xmax = (short)(rBounds.right + rectFrame.left - nEdgeSize);
	rInside.Ymax = (short)(rBounds.bottom + rectFrame.top - nEdgeSize);

	lang = IPSSGetCurrentLanguage( pHandle );
	if(pMem->bLineHeight > 0){
		nLineHeight = pMem->bLineHeight;
	}else{
		// todo 1.	2007.05.09 描画文字列を渡す
		TCHAR szString[10] = { 0x20 };
		nLineHeight = (short)(IPSSGetFontHeight( pHandle, (IPSS_CAPTION*)&pMem->pCaption[lang], szString ) * 1.2);
	}

	// 2000.2.9
	if( pMem->nIconNew || pMem->nIconOld || pMem->nIconHighPriority || pMem->nIconLowPriority
			|| pMem->nIconHighTimes || pMem->nIconLowTimes || pMem->nIconDel ||
			pMem->nIconPrint || pMem->nIconConfirm || pMem->nIconAllSelect ||
			// NS Ver.7.0 マルチコンテンツ不具合048修正 2007-05-10 zhangling →
			pMem->nIconCancel || pMem->nIconSelectType || hasHScroll(pMem) ){
			// NS Ver.7.0 マルチコンテンツ不具合048修正 2007-05-10 zhangling ←
		nIcon = 1;
		nLines = (rInside.Ymax - rInside.Ymin-pMem->nIconHeight)/nLineHeight;
	} else {
		nIcon = 0;
		nLines = (rInside.Ymax - rInside.Ymin)/nLineHeight;
	}
	*wLine = nLines;	// 2000.2.15

	if( pMem->nDispScroll ){
		rBar.Xmin = rInside.Xmax - pMem->nScrollBarWidth;
		rBar.Xmax = rInside.Xmax;
		rBar.Ymin = rInside.Ymin;
		rBar.Ymax = rInside.Ymax;
		if(nIcon && (hasHScroll(pMem) == 0)){
			rBar.Ymax -= pMem->nIconHeight;
		}
		if( pMem->nOneLineScroll && pMem->nMultiLineScroll ){
			ALM_GetButtonRect( pHandle, rBox, rBar, UPARROW );
			if( point_in_rect(&pt, &rBox) )
				return SC_LINEUP;
			ALM_GetButtonRect( pHandle, rBox, rBar, DOWNARROW );
			if( point_in_rect(&pt, &rBox) )
				return SC_LINEDOWN;
			ALM_GetButtonRect( pHandle, rBox, rBar, DOUBLEUPARROW );
			if( point_in_rect(&pt, &rBox) ){
				*wLine = nLines;
				return SC_MULTILINEUP;
			}
			ALM_GetButtonRect( pHandle, rBox, rBar, DOUBLEDOWNARROW );
			if( point_in_rect(&pt, &rBox) ){
				*wLine = nLines;
				return SC_MULTILINEDOWN;
			}
		}else if( pMem->nOneLineScroll ){
			ALM_GetButtonRect( pHandle, rBox, rBar, UPARROW );
			if( point_in_rect(&pt, &rBox) )
				return SC_LINEUP;
			ALM_GetButtonRect( pHandle, rBox, rBar, DOWNARROW );
			if( point_in_rect(&pt, &rBox) )
				return SC_LINEDOWN;
		}else if( pMem->nMultiLineScroll ){ 
			ALM_GetButtonRect( pHandle, rBox, rBar, DOUBLEUPARROW );
			if( point_in_rect(&pt, &rBox) ){
				*wLine = nLines;
				return SC_MULTILINEUP;
			}
			ALM_GetButtonRect( pHandle, rBox, rBar, DOUBLEDOWNARROW );
			if( point_in_rect(&pt, &rBox) ){
				*wLine = nLines;
				return SC_MULTILINEDOWN;
			}
		}
	}

	if ( hasHScroll(pMem) == 1) {
		rBar.Xmin = rInside.Xmin;
		if ( nIcon ) {
			rBar.Ymin = rInside.Ymax - pMem->nIconHeight;
		} else {
			rBar.Ymin = rInside.Ymax - pMem->nScrollBarWidth;
		}
		rBar.Xmax = rInside.Xmax - pMem->nScrollBarWidth*pMem->nDispScroll;
		rBar.Ymax = rInside.Ymax;

		if( pMem->pOption->nHOneScroll && pMem->pOption->nHMultiScroll ){
			ALM_GetButtonRect( pHandle, rBox, rBar, LEFTARROW );
			if( point_in_rect(&pt, &rBox) )
				return SC_LINELEFT;
			ALM_GetButtonRect( pHandle, rBox, rBar, RIGHTARROW );
			if( point_in_rect(&pt, &rBox) )
				return SC_LINERIGHT;
			ALM_GetButtonRect( pHandle, rBox, rBar, DOUBLELEFTARROW );
			if( point_in_rect(&pt, &rBox) ){
				return SC_MULTILINELEFT;
			}
			ALM_GetButtonRect( pHandle, rBox, rBar, DOUBLERIGHTARROW );
			if( point_in_rect(&pt, &rBox) ){
				return SC_MULTILINERIGHT;
			}
		} else if (pMem->pOption->nHOneScroll == 1) {
			ALM_GetButtonRect( pHandle, rBox, rBar, LEFTARROW );
			if( point_in_rect(&pt, &rBox) )
				return SC_LINELEFT;
			ALM_GetButtonRect( pHandle, rBox, rBar, RIGHTARROW );
			if( point_in_rect(&pt, &rBox) )
				return SC_LINERIGHT;
		} else if (pMem->pOption->nHMultiScroll == 1) {
			ALM_GetButtonRect( pHandle, rBox, rBar, DOUBLELEFTARROW );
			if( point_in_rect(&pt, &rBox) ){
				return SC_MULTILINELEFT;
			}
			ALM_GetButtonRect( pHandle, rBox, rBar, DOUBLERIGHTARROW );
			if( point_in_rect(&pt, &rBox) ){
				return SC_MULTILINERIGHT;
			}
		}

		if (pMem->pOption->nHOneScroll == 1 && pMem->pOption->nHMultiScroll == 1) {
			// APT14-018 アイコンの右側を押すと、右隣のアイコンが動作する不具合修正　14.12.17→
			rInside.Xmin += pMem->nIconHeight;
			rInside.Xmin += pMem->nIconHeight;
		} else if (pMem->pOption->nHOneScroll == 1 || pMem->pOption->nHMultiScroll == 1) {
			rInside.Xmin += pMem->nIconHeight;
			// APT14-018アイコンの右側を押すと、右隣のアイコンが動作する不具合修正　14.12.17←
		}
	}

	int nIndex = 0;
	if( pMem->nIconNew ){
		nIcon = 1;
		GetIconRect( pHandle, rBox, rInside,nIndex++);
		if( point_in_rect(&pt, &rBox) ){
			return ICON_NEW;
		}
	}
	if( pMem->nIconOld ){
		nIcon = 1;
		GetIconRect( pHandle, rBox, rInside,nIndex++);
		if( point_in_rect(&pt, &rBox) ){
			return ICON_OLD;
		}
	}
	if( pMem->nIconHighPriority ){
		nIcon = 1;
		GetIconRect( pHandle, rBox, rInside,nIndex++);
		if( point_in_rect(&pt, &rBox) ){
			return ICON_HIGHP;
		}
	}
	if( pMem->nIconLowPriority ){
		nIcon = 1;
		GetIconRect( pHandle, rBox, rInside,nIndex++);
		if( point_in_rect(&pt, &rBox) ){
			return ICON_LOWP;
		}
	}
	if( pMem->nIconHighTimes ){
		nIcon = 1;
		GetIconRect( pHandle, rBox, rInside,nIndex++);
		if( point_in_rect(&pt, &rBox) ){
			return ICON_MANY;
		}
	}
	if( pMem->nIconLowTimes ){
		nIcon = 1;
		GetIconRect( pHandle, rBox, rInside,nIndex++);
		if( point_in_rect(&pt, &rBox) ){
			return ICON_FEW;
		}
	}
	if( pMem->nIconDel ){
		nIcon = 1;
		GetIconRect( pHandle, rBox, rInside,nIndex++);
		if( point_in_rect(&pt, &rBox) ){
			return ICON_DEL;
		}
	}
	if( pMem->nIconPrint ){
		nIcon = 1;
		GetIconRect( pHandle, rBox, rInside,nIndex++);
		if( point_in_rect(&pt, &rBox) ){
			return ICON_PRINT;
		}
	}
	if( pMem->nIconConfirm ){
		nIcon = 1;
		GetIconRect( pHandle, rBox, rInside,nIndex++);
		if( point_in_rect(&pt, &rBox) ){
			return ICON_CONF;
		}
	}
	if( pMem->nIconAllSelect ){
		nIcon = 1;
		GetIconRect( pHandle, rBox, rInside,nIndex++);
		if( point_in_rect(&pt, &rBox) ){
			return ICON_SELECT;
		}
	}
	if( pMem->nIconCancel ){
		nIcon = 1;
		GetIconRect( pHandle, rBox, rInside,nIndex++);
		if( point_in_rect(&pt, &rBox) ){
			return ICON_CANCEL;
		}
	}
	if( pMem->nIconSelectType ){
		nIcon = 1;
		GetIconRect( pHandle, rBox, rInside,nIndex++);
		if( point_in_rect(&pt, &rBox) ){
			memcpy(rIcon,&rBox,sizeof(rect));	// 2000.2.10
			return ICON_SELECTTYPE;
		}
	}

	if ( hasHScroll(pMem) ) {
		if (pMem->pOption->nHOneScroll == 1 && pMem->pOption->nHMultiScroll == 1) {
			// APT14-018 アイコンの右側を押すと、右隣のアイコンが動作する不具合修正　14.12.17→
			rInside.Xmin -= pMem->nIconHeight;
			rInside.Xmin -= pMem->nIconHeight;
		} else if (pMem->pOption->nHOneScroll == 1 || pMem->pOption->nHMultiScroll == 1) {
			rInside.Xmin -= pMem->nIconHeight;
			// APT14-018アイコンの右側を押すと、右隣のアイコンが動作する不具合修正　14.12.17←
		}
	}
	
	if( nIcon == 1 ){
		rInside.Ymax -= pMem->nIconHeight;			// 00.12.13 K.Konomi 計算ミス
	}
	if( point_in_rect(&pt, &rInside) ){
		for( i = 0; i < nLines; i++ ){
			rLine.Xmin = rInside.Xmin;
			rLine.Xmax = rInside.Xmax - pMem->nScrollBarWidth*pMem->nDispScroll;
			rLine.Ymin = rInside.Ymin + i * nLineHeight+1;
			rLine.Ymax = rInside.Ymin + (i + 1) * nLineHeight;
			if( point_in_rect(&pt, &rLine) ){
				/* NSV62:タイトル行がある場合は選択行-1にする */
				if( pMem->nTitleDisp ){
					i -= 1;
				}
				/* NSV62:iがﾏｲﾅｽならタイトル行を押下した */
				if( i<0 ){
					return NO_SELECT;
				}else{
					*wLine = i;
					/* NSV62:ﾒｯｾｰｼﾞ表示領域を押下したか確認 */
					if( pMem->nAlarmFull && (pMem->nMessagePosX < pt.X) ){
						return ALARMMESBOX;
					}else{
						return ALARMLINE;
					}
				}
			}
		}
	}
	return NO_SELECT;
}

#ifdef _LINUX
extern "C" {
#endif /* LINUX */

static int CompareHighCount(const void *arg1,const void *arg2);
static int CompareLowCount(const void *arg1,const void *arg2);
static int CompareHighPriority(const void *arg1,const void *arg2);
static int CompareLowPriority(const void *arg1,const void *arg2);
static int CompareNewTime(const void *arg1,const void *arg2);
static int CompareOldTime(const void *arg1,const void *arg2);
static int CompareHighCountOnly(const void *arg1,const void *arg2);
static int CompareLowCountOnly(const void *arg1,const void *arg2);
static int CompareHighPriorityOnly(const void *arg1,const void *arg2);
static int CompareLowPriorityOnly(const void *arg1,const void *arg2);
static int CompareNewTimeOnly(const void *arg1,const void *arg2);
static int CompareOldTimeOnly(const void *arg1,const void *arg2);
static int CompareNewTimeIndex(const void *arg1, const void *arg2 );
static int CompareOldTimeIndex(const void *arg1, const void *arg2 );

/**
 * CompareNewTimeIndexの説明 \n
 * 二つのアラームデータ間の格納順を比較する \n
 * @param	const void* arg1 \n
 *				I : データ１ \n
 * @param	const void* arg2 \n
 *				I : データ２ \n
 * @return	int \n
 *				< 0 : データ１はデータ２より後に格納された \n
 *				= 0 : 一致 \n
 *				< 0 : データ１はデータ２より先に格納された \n
 * @todo 1. [NSV6265]日付が同一の場合,発生が解除よりも古くなるようにする \n
 */
int CompareNewTimeIndex( const void* arg1, const void* arg2 )
{
	PALARM_SORT s1,s2;
	WORD nIndex1,nIndex2;
	s1 = (PALARM_SORT)arg1;
	s2 = (PALARM_SORT)arg2;

	if( s1->nAlarmType != 1 && s2->nAlarmType != 1 ){
		return 0;
	}

	nIndex1 = s1->nIndex;
	nIndex2 = s2->nIndex;
	
	if( nIndex1 >= MAX_ALARMSIZE ){ nIndex1 -= MAX_ALARMSIZE; }
	if( nIndex2 >= MAX_ALARMSIZE ){ nIndex2 -= MAX_ALARMSIZE; }

	// リングしていない場合は,インデックスが大きい方が新しい
	if( s1->nHeadAlarm == -1 || s2->nHeadAlarm == -1 ||	s1->nHeadAlarm != s2->nHeadAlarm ){
		if( nIndex2 > nIndex1 ){ return  1; }
		if( nIndex2 < nIndex1 ){ return -1; }

	// リングしている場合は,最新位置のインデックスとアラームデータのインデックスから判断する
	}else{
		if( nIndex1 <= s1->nHeadAlarm && nIndex2 <= s2->nHeadAlarm ||	// ①
			nIndex1 >  s1->nHeadAlarm && nIndex2 >  s2->nHeadAlarm ){	// ②
			/**
			 *	リング位置(nHeadAlarm)を境にして同じ側に２つのデータが位置してる場合,インデックスが大きい方が新しい
			 *	①							(最新)		(最古)
			 *		s1->nIndex　s2->nIndex	nHeadAlarm												
			 *	  ――――――――――――――――――――――――――
			 *		|			|			|			|			|
			 *	  ――――――――――――――――――――――――――
			 *
			 *	②	(最新)		(最古)
			 *		nHeadAlarm				s1->nIndex　s2->nIndex					
			 *	  ――――――――――――――――――――――――――
			 *		|			|			|			|			|
			 *	  ――――――――――――――――――――――――――
			 */
			if( nIndex2 > nIndex1 ){ return  1; }
			if( nIndex2 < nIndex1 ){ return -1; }
		}else if( nIndex1 <= s1->nHeadAlarm && nIndex2 > s2->nHeadAlarm ){
			return -1;
		}else{	// nIndex1 > s1->nHeadAlarm && nIndex2 <= s2->nHeadAlarm
			return  1;
		}
	}

	// １アラーム発生／解除の場合,発生が解除よりも古くなるようにする
	if( nIndex1 == nIndex2 ){
		// s1：解除,s2:発生→s1の方が新しい
		if( s1->bOff  && !s2->bOff ){ return -1; }
		// s1：解除,s2:発生→s1の方が古い
		if( !s1->bOff && s2->bOff  ){ return  1; }
	}

	return 0;
}

/**
 * CompareOldTimeIndexの説明 \n
 * 二つのアラームデータ間の格納順を比較する \n
 * @param	const void* arg1 \n
 *				I : データ１ \n
 * @param	const void* arg2 \n
 *				I : データ２ \n
 * @return	int \n
 *				< 0 : データ１はデータ２より先に格納された \n
 *				= 0 : 一致 \n
 *				< 0 : データ１はデータ２より後に格納された \n
 * @todo 1. [NSV6265]日付が同一の場合,発生が解除よりも古くなるようにする \n
 */
int CompareOldTimeIndex( const void* arg1, const void* arg2 )
{
	return CompareNewTimeIndex( arg2, arg1 );
}

/**
 * CompareHighCountの説明 \n
 * 二つのアラームデータ間の発生頻度を比較する \n
 * 発生頻度が同一の場合は、優先度で比較する \n
 * @param	const void* arg1 \n
 *				I : データ１ \n
 * @param	const void* arg2 \n
 *				I : データ２ \n
 * @return	int \n
 *				< 0 : データ１はデータ２より発生回数が多い \n
 *				= 0 : 一致 \n
 *				< 0 : データ１はデータ２より発生回数が少ない \n
 */
static int CompareHighCount(const void *arg1,const void *arg2)
{
	PALARM_SORT s1,s2;
	s1 = (PALARM_SORT)arg1;
	s2 = (PALARM_SORT)arg2;
	if( s2->lCount - s1->lCount != 0 )
		return( s2->lCount - s1->lCount);
	return CompareLowPriorityOnly(arg1,arg2);
}

/**
 * CompareHighCountOnlyの説明 \n
 * 二つのアラームデータ間の発生頻度を比較する \n
 * @param	const void* arg1 \n
 *				I : データ１ \n
 * @param	const void* arg2 \n
 *				I : データ２ \n
 * @return	int \n
 *				< 0 : データ１はデータ２より発生回数が多い \n
 *				= 0 : 一致 \n
 *				< 0 : データ１はデータ２より発生回数が少ない \n
 */
static int CompareHighCountOnly(const void *arg1,const void *arg2)
{
	PALARM_SORT s1,s2;
	s1 = (PALARM_SORT)arg1;
	s2 = (PALARM_SORT)arg2;
	return( s2->lCount - s1->lCount);
}

/**
 * CompareLowCountの説明 \n
 * 二つのアラームデータ間の発生頻度を比較する \n
 * 発生頻度が同一の場合は、優先度で比較する \n
 * @param	const void* arg1 \n
 *				I : データ１ \n
 * @param	const void* arg2 \n
 *				I : データ２ \n
 * @return	int \n
 *				< 0 : データ１はデータ２より発生回数が少ない \n
 *				= 0 : 一致 \n
 *				< 0 : データ１はデータ２より発生回数が多い \n
 */
static int CompareLowCount(const void *arg1,const void *arg2)
{
	PALARM_SORT s1,s2;
	s1 = (PALARM_SORT)arg1;
	s2 = (PALARM_SORT)arg2;
	if( s1->lCount - s2->lCount != 0 )
		return( s1->lCount - s2->lCount);
	return CompareLowPriorityOnly(arg1,arg2);
}

/**
 * CompareLowCountOnlyの説明 \n
 * 二つのアラームデータ間の発生頻度を比較する \n
 * @param	const void* arg1 \n
 *				I : データ１ \n
 * @param	const void* arg2 \n
 *				I : データ２ \n
 * @return	int \n
 *				< 0 : データ１はデータ２より発生回数が少ない \n
 *				= 0 : 一致 \n
 *				< 0 : データ１はデータ２より発生回数が多い \n
 */
static int CompareLowCountOnly(const void *arg1,const void *arg2)
{
	PALARM_SORT s1,s2;
	s1 = (PALARM_SORT)arg1;
	s2 = (PALARM_SORT)arg2;
	return( s1->lCount - s2->lCount);
}

/**
 * CompareHighPriorityの説明 \n
 * 二つのアラームデータ間の優先度を比較する \n
 * 優先度が同一の場合は、日付で比較する \n
 * @param	const void* arg1 \n
 *				I : データ１ \n
 * @param	const void* arg2 \n
 *				I : データ２ \n
 * @return	int \n
 *				< 0 : データ１はデータ２より優先度が高い \n
 *				= 0 : 一致 \n
 *				< 0 : データ１はデータ２より優先度が低い \n
 */
static int CompareHighPriority(const void *arg1,const void *arg2)
{
	PALARM_SORT s1,s2;
	s1 = (PALARM_SORT)arg1;
	s2 = (PALARM_SORT)arg2;
	if( s2->lPriority - s1->lPriority != 0 )
		return( s2->lPriority - s1->lPriority);
	return CompareNewTimeOnly(arg1,arg2);
}

/**
 * CompareHighPriorityOnlyの説明 \n
 * 二つのアラームデータ間の優先度を比較する \n
 * @param	const void* arg1 \n
 *				I : データ１ \n
 * @param	const void* arg2 \n
 *				I : データ２ \n
 * @return	int \n
 *				< 0 : データ１はデータ２より優先度が高い \n
 *				= 0 : 一致 \n
 *				< 0 : データ１はデータ２より優先度が低い \n
 */
static int CompareHighPriorityOnly(const void *arg1,const void *arg2)
{
	PALARM_SORT s1,s2;
	s1 = (PALARM_SORT)arg1;
	s2 = (PALARM_SORT)arg2;
	return( s2->lPriority - s1->lPriority);
}

/**
 * CompareLowPriorityの説明 \n
 * 二つのアラームデータ間の優先度を比較する \n
 * 優先度が同一の場合は、日付で比較する \n
 * @param	const void* arg1 \n
 *				I : データ１ \n
 * @param	const void* arg2 \n
 *				I : データ２ \n
 * @return	int \n
 *				< 0 : データ１はデータ２より優先度が低い \n
 *				= 0 : 一致 \n
 *				< 0 : データ１はデータ２より優先度が高い \n
 */
static int CompareLowPriority(const void *arg1,const void *arg2)
{
	PALARM_SORT s1,s2;
	s1 = (PALARM_SORT)arg1;
	s2 = (PALARM_SORT)arg2;
	if( s1->lPriority - s2->lPriority != 0 )
		return( s1->lPriority - s2->lPriority);
	return CompareNewTimeOnly(arg1,arg2);
}

/**
 * CompareLowPriorityOnlyの説明 \n
 * 二つのアラームデータ間の優先度を比較する \n
 * @param	const void* arg1 \n
 *				I : データ１ \n
 * @param	const void* arg2 \n
 *				I : データ２ \n
 * @return	int \n
 *				< 0 : データ１はデータ２より優先度が低い \n
 *				= 0 : 一致 \n
 *				< 0 : データ１はデータ２より優先度が高い \n
 */
static int CompareLowPriorityOnly(const void *arg1,const void *arg2)
{
	PALARM_SORT s1,s2;
	s1 = (PALARM_SORT)arg1;
	s2 = (PALARM_SORT)arg2;
	return( s1->lPriority - s2->lPriority);
}

/**
 * CompareNewTimeの説明 \n
 * 二つのアラームデータ間の日付を比較する \n
 * 日付が同一の場合は、優先度で比較する \n
 * @param	const void* arg1 \n
 *				I : データ１ \n
 * @param	const void* arg2 \n
 *				I : データ２ \n
 * @return	int \n
 *				< 0 : データ１はデータ２より日付が新しい \n
 *				= 0 : 一致 \n
 *				< 0 : データ１はデータ２より日付が古い \n
 * @todo 1. [NSV6265]日付比較をCompareNewTimeOnlyに統一 \n
 */
static int CompareNewTime(const void *arg1,const void *arg2)
{
	PALARM_SORT s1,s2;
	int nRet;
	s1 = (PALARM_SORT)arg1;
	s2 = (PALARM_SORT)arg2;
	
	// todo 1.
	nRet = CompareNewTimeOnly( arg1, arg2 );
	if( nRet != 0 ){ return nRet; }
	return CompareLowPriorityOnly(arg1,arg2);
}

/**
 * CompareNewTimeOnlyの説明 \n
 * 二つのアラームデータ間の日付を比較する \n
 * @param	const void* arg1 \n
 *				I : データ１ \n
 * @param	const void* arg2 \n
 *				I : データ２ \n
 * @return	int \n
 *				< 0 : データ１はデータ２より日付が新しい \n
 *				= 0 : 一致 \n
 *				< 0 : データ１はデータ２より日付が古い \n
 * @todo 1. [NSV6265]日付が同一の場合,発生が解除よりも古くなるようにする \n
 */
static int CompareNewTimeOnly(const void *arg1,const void *arg2)
{
	PALARM_SORT s1,s2;	
	s1 = (PALARM_SORT)arg1;
	s2 = (PALARM_SORT)arg2;

#ifdef FILETIME_VERSION
	int nRet;
	nRet = CompareFileTime(&s2->fTime,&s1->fTime);
	if( nRet != 0 ){ return nRet; }
#else
	if((ULONG)s2->fTime > (ULONG)s1->fTime) return 1;
	if((ULONG)s2->fTime < (ULONG)s1->fTime) return -1;	
#endif

	// todo 1.
	return CompareNewTimeIndex( arg1, arg2 );
}

/**
 * CompareOldTimeの説明 \n
 * 二つのアラームデータ間の日付を比較する \n
 * 日付が同一の場合は、優先度で比較する \n
 * @param	const void* arg1 \n
 *				I : データ１ \n
 * @param	const void* arg2 \n
 *				I : データ２ \n
 * @return	int \n
 *				< 0 : データ１はデータ２より日付が古い \n
 *				= 0 : 一致 \n
 *				< 0 : データ１はデータ２より日付が新しい \n
 * @todo 1. [NSV6265]日付比較をCompareOldTimeOnlyに統一 \n
 */
static int CompareOldTime(const void *arg1,const void *arg2)
{
	PALARM_SORT s1,s2;
	int nRet;
	s1 = (PALARM_SORT)arg1;
	s2 = (PALARM_SORT)arg2;

	// todo 1.
	nRet = CompareOldTimeOnly( arg1, arg2 );
	if( nRet != 0 ){ return nRet; }
	return CompareLowPriorityOnly(arg1,arg2);
}

/**
 * CompareOldTimeの説明 \n
 * 二つのアラームデータ間の日付を比較する \n
 * @param	const void* arg1 \n
 *				I : データ１ \n
 * @param	const void* arg2 \n
 *				I : データ２ \n
 * @return	int \n
 *				< 0 : データ１はデータ２より日付が古い \n
 *				= 0 : 一致 \n
 *				< 0 : データ１はデータ２より日付が新しい \n
 * @todo 1. [NSV6265]日付が同一の場合,発生が解除よりも古くなるようにする \n
 */
static int CompareOldTimeOnly(const void *arg1,const void *arg2)
{
	PALARM_SORT s1,s2;	
	s1 = (PALARM_SORT)arg1;
	s2 = (PALARM_SORT)arg2;
#ifdef FILETIME_VERSION
	int nRet;
	nRet = CompareFileTime(&s1->fTime,&s2->fTime);
	if( nRet != 0 ){ return nRet; }	
#else
	if((ULONG)s1->fTime > (ULONG)s2->fTime) return 1;
	if((ULONG)s1->fTime < (ULONG)s2->fTime) return -1;	
#endif

	// todo 1.
	return CompareOldTimeIndex( arg1, arg2 );
}

#ifdef _LINUX
} /*end of [extern C]*/
#endif /* LINUX */

/**
 * SetCurrentlyOccurredAlarmsSortDataの説明 \n
 * 発生中アラームのソート情報を設定 \n
 * @param	PALARM_SORT pAlarmData \n
 *				O : ソートデータ \n
 * @param	WORD　nIndex \n
 *				I : ID \n
 * @param	PPANEL_ALARM_ITEM_RUN pItem \n
 *				I : アラーム情報 \n
 * @return	int \n
 *				1 : 正常終了 \n
 *				0 : 異常発生 \n
 * @todo 1. [NSV6265]新規作成 \n
 */
int SetCurrentlyOccurredAlarmsSortData( PALARM_SORT pAlarmData, WORD nIndex, PPANEL_ALARM_ITEM_RUN pItem  )
{
	if( !pAlarmData || !pItem ){ return 0; }

	pAlarmData->nIndex			= nIndex;
	pAlarmData->lPriority		= pItem->wPriority;
	pAlarmData->lCount			= pItem->ulOnCnt;
	pAlarmData->bOff			= 0;
	pAlarmData->nAlarmType		= 0;
	pAlarmData->nHeadAlarm		= -1;

	memcpy( &pAlarmData->fTime, &pItem->fTimeOn, sizeof( pItem->fTimeOn ) );

	return 1;
}

/**
 * SetAlarmHistorySortDataの説明 \n
 * アラーム履歴のソート情報を設定 \n
 * @param	PALARM_SORT pAlarmData \n
 *				O : ソートデータ \n
 * @param	WORD　nIndex \n
 *				I : ID \n
 * @param	PPANEL_ALARM_ITEM_RUN pItem \n
 *				I : アラーム情報 \n
 * @return	int \n
 *				1 : 正常終了 \n
 *				0 : 異常発生 \n
 * @todo 1. [NSV6265]新規作成 \n
 */
int SetAlarmHistorySortData( PALARM_SORT pAlarmData, WORD nIndex, short bOff, PPANEL_ALARM_DATA pData, long lPriority, long lCount, short nHeadAlarm  )
{
	if( !pAlarmData || !pData ){ return 0; }

	pAlarmData->nIndex			= nIndex;
	pAlarmData->lPriority		= lPriority;
	pAlarmData->lCount			= lCount;
	pAlarmData->bOff			= bOff;	
	pAlarmData->bOff			= bOff;	
	pAlarmData->nAlarmType		= 1;
	pAlarmData->nHeadAlarm		= nHeadAlarm;

	memcpy( &pAlarmData->fTime,
			( bOff ) ? &pData->fTimeOff : &pData->fTimeOn,
			( bOff ) ? sizeof( pData->fTimeOff ) : sizeof( pData->fTimeOn ) );

	return 1;
}


BOOL CheckAlarmType(PPANEL_ALMHIST_RUN pMem,PPANEL_ALARM_ITEM_RUN pItem,WORD wCheckType)
{
	if(pMem->nGroup && pMem->wGroupSelect != pItem->nGroup) return FALSE;
	if(pMem->nDispAlarmH && pItem->nClass == 0 && (wCheckType & ALARM_TYPE)) return TRUE;
	if(pMem->nDispAlarmM && pItem->nClass == 1 && (wCheckType & ALARM_TYPE)) return TRUE;
	if(pMem->nDispAlarmL && pItem->nClass == 2 && (wCheckType & ALARM_TYPE)) return TRUE;
	if(pMem->nDispEvent && pItem->nClass == 3 && (wCheckType & EVENT_TYPE)) return TRUE;
	return FALSE;
}

/**
* GetSummaryArrayの説明\n
* nAlarmTypeにより発生中データ(0)ならpItemより、履歴データ(1)ならpDataより\n
* アラーム表示情報を取得しAlarmDataにセットする\n
* 履歴データの表示でアラームデータとイベントデータの両方を表示する場合には
* アラームデータのインデックス番号(AlarmData[nAlarmNum].nIndex)をMAX_ALARMSIZE\n
* 以降に設定する。\n
* T.Sota 2002/2/1 APT20-144 ソート条件変更
*
* @param	void		*pHandle		I:部品ハンドル
* @param	PALARM_SORT	AlarmData		O:表示するアラーム／イベント情報
* @param	int			nAlarmNum		I:(未使用)
* @param	int			nOrder			I:並び替えの順番
* @param	int			nd				I:データの種類(0:アラーム, 1:イベント)
*
* @return	int		表示するアラーム／イベント情報数
*
* @note		2004-10-27 NSV62 ｱﾗｰﾑﾒｯｾｰｼﾞ全体表示対応 \n
* @todo 1. [NSV6265]日付が同一の場合,発生が解除よりも古くなるようにする \n
*					ソート情報にタイプ(発生中／履歴),リング位置を付加追加する \n
* @todo 2. 2007.02.14 [NSV6651] APT06-065 ｱﾗｰﾑｸﾘｱせずに設定変更されたﾃﾞｰﾀを転送されるとﾛｯｸする対策追加
* @todo 3. 2007.08.04 [NSV700] 履歴で頻度順表示の場合、同一行にまとめて表示する
* @todo 4. 2008.07.31 [NSV8002] 履歴で頻度順表示の場合、同一行にまとめて表示の場合、削除データ表示しない
* @todo 5. 2009.01.15 [NSV820] APT08-058:履歴で頻度順表示の場合、同一行にまとめて表示の場合、履歴データのみ表示する
* @todo 6. 2015.06.17 APT15-006:降順表示のときアラーム履歴が消えることがある件修正。
*/
int GetSummaryArray( void *pHandle, PALARM_SORT AlarmData, int nAlarmNum, int nOrder ,int nd)
{
	int i,j;
	short nHeadAlarm, nLastAlarm;
	PPANEL_ALARM_RUN pparData = (PPANEL_ALARM_RUN)IPSSGetAlarmData( pHandle );
	PPANEL_ALARM_DATA ppadAlarm = pparData->pData[nd];
	PPANEL_ALMHIST_RUN pMem;
	pMem = (PPANEL_ALMHIST_RUN)IPSSGetMyData( pHandle );
	WORD wCheckFlag = (nd==0)? ALARM_DATA_RINGED:EVENT_DATA_RINGED;
	WORD wCheckType = (nd==0)? ALARM_TYPE:EVENT_TYPE;

	nHeadAlarm = pparData->nHeadAlarm[nd];
	nLastAlarm = 0;
	nAlarmNum = 0;
	
	
	///	0:発生中データ or 1:履歴データかつ同一行表示の場合、事前に条件に該当するデータのみ抽出しておく
	if( IsAlmDispOccurrence( pMem ) || IsAlmHistDispSameLine( pMem ) ){	
		PPANEL_ALARM_ITEM_RUN pItem;
		pItem = &pparData->pItem[0];
		
		/// すべてのアラーム設定を確認する
		for(i=0;i<pparData->lItemNum;i++,pItem++){
#ifdef FILETIME_VERSION
			/* todo 3. 2007.08.04 [NSV700]履歴表示で頻度順の時は削除済みも表示する */
			/*todo 4. [NSV8002]頻度順表示でまとめ表示の場合、追加されたｸﾘｱｵﾌﾟｼｮﾝ4で削除されたｱﾗｰﾑは表示しない*/
			/// todo 5. APT08-058不具合対応
			///	さらに履歴に保存しないデータは表示しない条件追加
			if( IsAlmHistDispSameLine( pMem ) ) &&
					((nOrder==SORT_MANY) || (nOrder==SORT_FEW)) ){
				if(pItem->fTimeOn.dwLowDateTime==0|| pItem->nClear || !pItem->nSave){ continue; }
			} else {
				if(pItem->fTimeOn.dwLowDateTime==0 || pItem->nDeleted) {continue;}
			}
#else
			/* システムメニュー中で頻度の高い順の時は削除済みも表示する 2002.10.24 T.Shimizu */
			if( IPSSIsSystemMenu(pHandle,-1) && (nOrder==SORT_MANY) ){
				
				/// システムメニューのアラーム履歴（頻度順）発生していないもののみ対象外
				if(pItem->fTimeOn==0){ continue; }
				
			} else {
				
				/* todo 3. 2007.08.04 [NSV700]履歴表示で頻度順の時は削除済みも表示する */
				/*todo 4. [NSV8002]頻度順表示でまとめ表示の場合、追加されたｸﾘｱｵﾌﾟｼｮﾝ4で削除されたｱﾗｰﾑは表示しない*/
				if( IsAlmHistDispSameLine( pMem ) &&
						 ((nOrder==SORT_MANY) || (nOrder==SORT_FEW)) ){
						 	
					/// 履歴データかつ同一行表示で、ソートが頻度順表示の場合
					/// アラーム未発生、クリアしたものは、表示しない
					/// todo 5. APT08-058不具合対応
					///	さらに履歴に保存しないデータは表示しない条件追加
				 	if(pItem->fTimeOn == 0 || pItem->nClear || !pItem->nSave) {
				 		continue;
				 	}
				 	
				} else {
					/// 発生中アラームもしくは、履歴データかつ同一行表示で発生順、優先度順の場合
					if(pItem->fTimeOn == 0 || pItem->nDeleted) {continue;}
				}
				
			}
#endif
			/// 以下の条件に該当しないものは、対象外とする
			///	グループ指定がある場合は、指定されたグループのみ
			///	表示種別がｱﾗｰﾑ重の場合、ｱﾗｰﾑが重のもの
			///	表示種別がｱﾗｰﾑ中の場合、ｱﾗｰﾑが中のもの
			///	表示種別がｱﾗｰﾑ軽の場合、ｱﾗｰﾑが軽のもの
			///	表示種別がｲﾍﾞﾝﾄの場合、ｲﾍﾞﾝﾄのもの
			if(!CheckAlarmType(pMem,pItem,BOTH_TYPE)) {
				continue;
			}
		

			// todo 1.
			SetCurrentlyOccurredAlarmsSortData( &AlarmData[nAlarmNum], i, pItem );
			nAlarmNum++;
		}
		if(nAlarmNum == 0) return 0;
	}

	if ( pMem->nAlarmType == 1 && IsSameLineDispNow(pMem) == 0 ){
		/// アラームタイプが履歴表示且、同一行表示ではない場合、アラーム表示個数をリセットする
		nAlarmNum = 0;
	}
	
	if( nOrder == SORT_NEW ){		/* 新しい順 */
		if( IsAlmDispOccurrence( pMem ) ){		//	0:発生中データ
			qsort(AlarmData,nAlarmNum,sizeof(ALARM_SORT),CompareNewTime);
		} else {
			for( i = nHeadAlarm; i >= nLastAlarm; i-- ){
				/// todo 2. [NSV6651] APT06-065:IDとｱｲﾃﾑ数を確認する。
//printf("[%d]GetSummaryArray wID=%d,lItemNum=%d\n",__LINE__,ppadAlarm[i].wID,pparData->lItemNum);
				if(ppadAlarm[i].wID < pparData->lItemNum){
					if(CheckAlarmType(pMem,&pparData->pItem[ppadAlarm[i].wID],wCheckType) && !ppadAlarm[i].nDeleted){
						// todo 1. j = 0:発生, j = 1:解除
						for( j = 0; j < 2; j++ ){
							if( j == 1 && !( pMem->nDispHistFormat && ppadAlarm[i].fTimeOff != 0 ) ){
								continue;
							}						
							SetAlarmHistorySortData( &AlarmData[nAlarmNum],
													 i,														// ID
													 j,														// 発生／解除
													 &ppadAlarm[i],											// アラーム情報
													 pparData->pItem[ppadAlarm[i].wID].wPriority,			// 優先度
													 0,														// 発生回数
													 ( pparData->wFlag & wCheckFlag ) ? nHeadAlarm : -1 );	// リング位置
							nAlarmNum++;
						}
					}
				}
				if( i == 0 && (pparData->wFlag & wCheckFlag) ){
					i = pparData->nMaxAlarm[nd];		// 00.10.14 K.Konomi Bugfix 一つ足りない
					nLastAlarm = nHeadAlarm + 1;
				}
			}
			if(nd ==1 && (pMem->nDispAlarmH || pMem->nDispAlarmM || pMem->nDispAlarmL)){
				// アラーム重中軽も探す
				nHeadAlarm = pparData->nHeadAlarm[0];
				nLastAlarm = 0;
				ppadAlarm = pparData->pData[0];
				for( i = nHeadAlarm; i >= nLastAlarm; i-- ){
					/// todo 2. [NSV6651] APT06-065:IDとｱｲﾃﾑ数を確認する。
//printf("[%d]GetSummaryArray wID=%d,lItemNum=%d\n",__LINE__,ppadAlarm[i].wID,pparData->lItemNum);
					if(ppadAlarm[i].wID < pparData->lItemNum){
						if(CheckAlarmType(pMem,&pparData->pItem[ppadAlarm[i].wID],ALARM_TYPE) && !ppadAlarm[i].nDeleted){
							// todo 1. j = 0:発生, j = 1:解除
							for( j = 0; j < 2; j++ ){
								if( j == 1 && !( pMem->nDispHistFormat && ppadAlarm[i].fTimeOff != 0 ) ){
									continue;
								}							
								SetAlarmHistorySortData( &AlarmData[nAlarmNum],
														 i + MAX_ALARMSIZE,												// ID
														 j,																// 発生／解除
														 &ppadAlarm[i],													// アラーム情報
														 pparData->pItem[ppadAlarm[i].wID].wPriority,					// 優先度
														 0,																// 発生回数
														 ( pparData->wFlag & ALARM_DATA_RINGED ) ? nHeadAlarm : -1 );	// リング位置
								nAlarmNum++;
							}
						}
					}
					if( i == 0 && (pparData->wFlag & ALARM_DATA_RINGED) ){
						i = pparData->nMaxAlarm[0];		// 00.10.14 K.Konomi Bugfix 一つ足りない
						nLastAlarm = nHeadAlarm + 1;
					}
				}
				if(nAlarmNum == 0) return 0;
				qsort(AlarmData,nAlarmNum,sizeof(ALARM_SORT),CompareNewTime);
			} else if(pMem->nDispHistFormat){
				if(nAlarmNum == 0) return 0;
				qsort(AlarmData,nAlarmNum,sizeof(ALARM_SORT),CompareNewTime);
			}
		}
	} else if( nOrder == SORT_OLD ){		/* 古い順 */
		if( IsAlmDispOccurrence( pMem ) ){	//	0:発生中データ
			qsort(AlarmData,nAlarmNum,sizeof(ALARM_SORT),CompareOldTime);
		} else {
			// @todo 6. アラーム履歴の個数が最大レコード数になった場合履歴の表示が消える件修正。 
			BOOL bLoopEnd;
			if( pparData->wFlag & wCheckFlag){
				if( nHeadAlarm < pparData->nMaxAlarm[nd]-1 ){
				nLastAlarm = nHeadAlarm + 1;
				nHeadAlarm = pparData->nMaxAlarm[nd]-1;
					bLoopEnd = FALSE;
				}else {
					bLoopEnd = TRUE;
				}
			}else{
				nLastAlarm = 0;
				nHeadAlarm = pparData->nHeadAlarm[nd];
			}
			for( i = nLastAlarm; i < nHeadAlarm+1; i++ ){
				/// todo 2. [NSV6651] APT06-065:IDとｱｲﾃﾑ数を確認する。
//printf("[%d]GetSummaryArray wID=%d,lItemNum=%d\n",__LINE__,ppadAlarm[i].wID,pparData->lItemNum);
				if(ppadAlarm[i].wID < pparData->lItemNum){
					if(CheckAlarmType(pMem,&pparData->pItem[ppadAlarm[i].wID],wCheckType) && !ppadAlarm[i].nDeleted){
						// todo 1. j = 0:発生, j = 1:解除
						for( j = 0; j < 2; j++ ){
							if( j == 1 && !( pMem->nDispHistFormat && ppadAlarm[i].fTimeOff != 0 ) ){
								continue;
							}						
							SetAlarmHistorySortData( &AlarmData[nAlarmNum],
													 i,															// ID
													 j,															// 発生／解除
													 &ppadAlarm[i],												// アラーム情報
													 pparData->pItem[ppadAlarm[i].wID].wPriority,				// 優先度
													 0,															// 発生回数
													 ( pparData->wFlag & wCheckFlag ) ? nHeadAlarm : -1 );		// リング位置
							nAlarmNum++;
						}
					}
				}
				if( (!bLoopEnd) && (i == pparData->nMaxAlarm[nd]-1) && (pparData->wFlag & wCheckFlag) ){	// 00.10.14 K.Konomi logic miss
					i = -1;			// 00.10.14 K.Konomi Bugfix 一つ足りない
					nHeadAlarm = pparData->nHeadAlarm[nd];
				}
			}
			if(nd ==1 && (pMem->nDispAlarmH || pMem->nDispAlarmM || pMem->nDispAlarmL)){
				// アラーム重中軽も探す
				nHeadAlarm = pparData->nHeadAlarm[0];
				nLastAlarm = 0;
				ppadAlarm = pparData->pData[0];
				for( i = nHeadAlarm; i >= nLastAlarm; i-- ){
					/// todo 2. [NSV6651] APT06-065:IDとｱｲﾃﾑ数を確認する。
//printf("[%d]GetSummaryArray wID=%d,lItemNum=%d\n",__LINE__,ppadAlarm[i].wID,pparData->lItemNum);
					if(ppadAlarm[i].wID < pparData->lItemNum){
						if(CheckAlarmType(pMem,&pparData->pItem[ppadAlarm[i].wID],ALARM_TYPE) && !ppadAlarm[i].nDeleted){
							// todo 1. j = 0:発生, j = 1:解除
							for( j = 0; j < 2; j++ ){
								if( j == 1 && !( pMem->nDispHistFormat && ppadAlarm[i].fTimeOff != 0 ) ){
									continue;
								}							
								SetAlarmHistorySortData( &AlarmData[nAlarmNum],
														 i + MAX_ALARMSIZE,												// ID
														 j,																// 発生／解除
														 &ppadAlarm[i],													// アラーム情報
														 pparData->pItem[ppadAlarm[i].wID].wPriority,					// 優先度
														 0,																// 発生回数
														 ( pparData->wFlag & ALARM_DATA_RINGED ) ? nHeadAlarm : -1 );	// リング位置
								nAlarmNum++;
							}
						}
					}
					if( i == 0 && (pparData->wFlag & ALARM_DATA_RINGED) ){
						i = pparData->nMaxAlarm[0];		// 00.10.14 K.Konomi Bugfix 一つ足りない
						nLastAlarm = nHeadAlarm + 1;
					}
				}
				if(nAlarmNum == 0) return 0;
				qsort(AlarmData,nAlarmNum,sizeof(ALARM_SORT),CompareOldTime);
			} else if(pMem->nDispHistFormat){
				if(nAlarmNum == 0) return 0;
				qsort(AlarmData,nAlarmNum,sizeof(ALARM_SORT),CompareOldTime);
			}
		}
	} else if(nOrder == SORT_HIGHP || nOrder == SORT_LOWP){	/* 優先度順 */
		if( IsAlmDispHistory( pMem ) ){
			for( i = nHeadAlarm; i >= nLastAlarm; i-- ){
				/// todo 2. [NSV6651] APT06-065:IDとｱｲﾃﾑ数を確認する。
//printf("[%d]GetSummaryArray wID=%d,lItemNum=%d\n",__LINE__,ppadAlarm[i].wID,pparData->lItemNum);
				if(ppadAlarm[i].wID < pparData->lItemNum){
					if(CheckAlarmType(pMem,&pparData->pItem[ppadAlarm[i].wID],wCheckType) && !ppadAlarm[i].nDeleted){
						// todo 1. j = 0:発生, j = 1:解除
						for( j = 0; j < 2; j++ ){
							if( j == 1 && !( pMem->nDispHistFormat && ppadAlarm[i].fTimeOff != 0 ) ){
								continue;
							}						
							SetAlarmHistorySortData( &AlarmData[nAlarmNum],
													 i,														// ID
													 j,														// 発生／解除
													 &ppadAlarm[i],											// アラーム情報
													 pparData->pItem[ppadAlarm[i].wID].wPriority,			// 優先度
													 0,														// 発生回数
													 ( pparData->wFlag & wCheckFlag ) ? nHeadAlarm : -1 );	// リング位置
							nAlarmNum++;
						}
					}
				}
				if( i == 0 && (pparData->wFlag & wCheckFlag) ){
					i = pparData->nMaxAlarm[nd];	// 00.10.14 K.Konomi Bugfix 一つ足りない
					nLastAlarm = nHeadAlarm + 1;
				}
			}
			if(nd ==1 && (pMem->nDispAlarmH || pMem->nDispAlarmM || pMem->nDispAlarmL)){
				// アラーム重中軽も探す
				nHeadAlarm = pparData->nHeadAlarm[0];
				nLastAlarm = 0;
				ppadAlarm = pparData->pData[0];
				for( i = nHeadAlarm; i >= nLastAlarm; i-- ){
					/// todo 2. [NSV6651] APT06-065:IDとｱｲﾃﾑ数を確認する。
//printf("[%d]GetSummaryArray wID=%d,lItemNum=%d\n",__LINE__,ppadAlarm[i].wID,pparData->lItemNum);
					if(ppadAlarm[i].wID < pparData->lItemNum){
						if(CheckAlarmType(pMem,&pparData->pItem[ppadAlarm[i].wID],ALARM_TYPE) && !ppadAlarm[i].nDeleted){
							// todo 1. j = 0:発生, j = 1:解除
							for( j = 0; j < 2; j++ ){
								if( j == 1 && !( pMem->nDispHistFormat && ppadAlarm[i].fTimeOff != 0 ) ){
									continue;
								}							
								SetAlarmHistorySortData( &AlarmData[nAlarmNum],
														 i + MAX_ALARMSIZE,												// ID
														 j,																// 発生／解除
														 &ppadAlarm[i],													// アラーム情報
														 pparData->pItem[ppadAlarm[i].wID].wPriority,					// 優先度
														 0,																// 発生回数
														 ( pparData->wFlag & ALARM_DATA_RINGED ) ? nHeadAlarm : -1 );	// リング位置
								nAlarmNum++;
							}
						}
					}
					if( i == 0 && (pparData->wFlag & ALARM_DATA_RINGED) ){
						i = pparData->nMaxAlarm[0];	// 00.10.14 K.Konomi Bugfix 一つ足りない
						nLastAlarm = nHeadAlarm + 1;
					}
				}
			}
			if(nAlarmNum == 0) return 0;
		}
		if(nOrder == SORT_HIGHP){	/* 優先度高い順 */	// 00.12.12 K.Konomi 小さいほうが優先度が高い
			qsort(AlarmData,nAlarmNum,sizeof(ALARM_SORT),CompareLowPriority);
		} else {	/* 優先度低い順 */
			qsort(AlarmData,nAlarmNum,sizeof(ALARM_SORT),CompareHighPriority);
		}
	} else if(nOrder == SORT_MANY || nOrder == SORT_FEW){	/* 発生回数順 */
		if( IsAlmDispHistory( pMem ) && IsSameLineDispNow(pMem) == 0 ){
			for( i = nHeadAlarm; i >= nLastAlarm; i-- ){
				/// todo 2. [NSV6651] APT06-065:IDとｱｲﾃﾑ数を確認する。
//printf("[%d]GetSummaryArray wID=%d,lItemNum=%d\n",__LINE__,ppadAlarm[i].wID,pparData->lItemNum);
				if(ppadAlarm[i].wID < pparData->lItemNum){
					if(CheckAlarmType(pMem,&pparData->pItem[ppadAlarm[i].wID],wCheckType) && !ppadAlarm[i].nDeleted){
						for( j = 0; j < 2; j++ ){
							// todo 1. j = 0:発生, j = 1:解除
							if( j == 1 && !( pMem->nDispHistFormat && ppadAlarm[i].fTimeOff != 0 ) ){
								/// nDispHistFormat(0:発生解除を同じ行 1:別の行)
								continue;
							}						
							SetAlarmHistorySortData( &AlarmData[nAlarmNum],
													 i,														// ID
													 j,														// 発生／解除
													 &ppadAlarm[i],											// アラーム情報
													 pparData->pItem[ppadAlarm[i].wID].wPriority,			// 優先度
													 pparData->pData[nd][i].ulOnCnt,						// 発生回数
													 ( pparData->wFlag & wCheckFlag ) ? nHeadAlarm : -1 );	// リング位置
							nAlarmNum++;
						}
					}
				}
				if( i == 0 && (pparData->wFlag & wCheckFlag) ){
					i = pparData->nMaxAlarm[nd];	// 00.10.14 K.Konomi Bugfix 一つ足りない
					nLastAlarm = nHeadAlarm + 1;
				}
			}
			if(nd ==1 && (pMem->nDispAlarmH || pMem->nDispAlarmM || pMem->nDispAlarmL)){
				// アラーム重中軽も探す
				nHeadAlarm = pparData->nHeadAlarm[0];
				nLastAlarm = 0;
				ppadAlarm = pparData->pData[0];
				for( i = nHeadAlarm; i >= nLastAlarm; i-- ){
					/// todo 2. [NSV6651] APT06-065:IDとｱｲﾃﾑ数を確認する。
//printf("[%d]GetSummaryArray wID=%d,lItemNum=%d\n",__LINE__,ppadAlarm[i].wID,pparData->lItemNum);
					if(ppadAlarm[i].wID < pparData->lItemNum){
						if(CheckAlarmType(pMem,&pparData->pItem[ppadAlarm[i].wID],ALARM_TYPE) && !ppadAlarm[i].nDeleted){
							// todo 1. j = 0:発生, j = 1:解除
							for( j = 0; j < 2; j++ ){
								if( j == 1 && !( pMem->nDispHistFormat && ppadAlarm[i].fTimeOff != 0 ) ){
									continue;
								}							
								SetAlarmHistorySortData( &AlarmData[nAlarmNum],
														 i + MAX_ALARMSIZE,												// ID
														 j,																// 発生／解除
														 &ppadAlarm[i],													// アラーム情報
														 pparData->pItem[ppadAlarm[i].wID].wPriority,					// 優先度
														 pparData->pData[0][i].ulOnCnt,									// 発生回数
														 ( pparData->wFlag & ALARM_DATA_RINGED ) ? nHeadAlarm : -1 );	// リング位置
								nAlarmNum++;
							}
						}
					}
					if( i == 0 && (pparData->wFlag & ALARM_DATA_RINGED) ){
						i = pparData->nMaxAlarm[0];	// 00.10.14 K.Konomi Bugfix 一つ足りない
						nLastAlarm = nHeadAlarm + 1;
					}
				}
			}
			if(nAlarmNum == 0) return 0;
		}
		if(nOrder == SORT_MANY){	/* 発生回数多い順 */
			qsort(AlarmData,nAlarmNum,sizeof(ALARM_SORT),CompareHighCount);
		} else {	/* 発生回数少ない順 */
			qsort(AlarmData,nAlarmNum,sizeof(ALARM_SORT),CompareLowCount);
		}
	}
	return nAlarmNum;
}
