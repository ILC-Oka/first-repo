// @(h) AlmDDRaw.cpp

// @(s) 
//		アラーム表示部品のメンバ関数群
//		本ファイルはNSシリーズRUN(テストラン、本体ラン)の
//		アラーム表示部品に関する描画関数群を集めたものである。
//		Ver6.21開発時にアラーム表示部品用のソースが１本だったので描画部分を分離した。
//

// 作成     2005.02.15 (清水剛)


#include "partscommoninclude.h"
#include "StructAlmDisp.h"
#include "RCDLLH.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

BOOL ALM_CheckAlarmType(PPANEL_ALMDISP_USER_RUN pMem,PPANEL_ALARM_ITEM_RUN pItem);
BOOL ALM_GetAlarmStatus(void *pHandle,int nVal,PPANEL_ALARM_RUN pAlarm, int nPos );

// 2007.01.04 [NSV700] フリッカ機能改善 Added by langxj 
static void FlickerReverseColor(void* pHandle,AGSWINDOW_SYS *agsGS,RECT* rBounds,RECT* rIn,RECT* rectFrame,int nType);
static BOOL FlickerSpecifyColor(void* pHandle,void* lParam,void* pResult,AGSWINDOW_SYS *agsGS,RECT* rectFrame);
static void FlickerDisplayParts(void* pHandle,void* lParam,void* pResult,AGSWINDOW_SYS *agsGS,RECT* rBounds,RECT* rIn,RECT* rectFrame,int nType);
static BOOL FlickerParts(void* pHandle,	int wParam,	void* lParam,void* pResult);

//#define DBG_PRN 1

//////////////////////////////////////////////////////////////////////////////
/**
* GetMessageDataの説明\n
*   アラームIDからメッセージを取得してフォーマットに従い日時情報を追加した\n
*   文字列を作成して返す\n
*
* @param WORD			wID				I:アラームメッセージID
* @param _TCHAR			*szString		O:作成した文字列を返すバッファのポインタ
* @param _TCHAR			*szDate			I:日付文字列
* @param _TCHAR			*szTime			I:時刻文字列
* @param BOOL			bDispDate		I:日付表示有無
* @param BOOL			bDispTime		I:時刻表示有無
* @param short			lang			I:現在の銘板番号
* @param void			*pHandle		I:部品ハンドル
* @param HINSTANCE		hInst			I:インスタンスハンドル
* @param BOOL			bFlowAllMessage	I:流れ文字有無
* @param WORD			wFlowRange		I:流れ文字表示間隔
*
* @return	なし
*
* @see	DispParts
*/
static void GetMessageData(WORD wID,_TCHAR *szString,_TCHAR *szDate,_TCHAR *szTime,BOOL bDispDate,BOOL bDispTime,
							short lang,void *pHandle,HINSTANCE hInst,BOOL bFlowAllMessage,WORD wFlowRange)
{
	_TCHAR szMessage[128*2];
	_TCHAR szSpace[4];
	PPANEL_ALMDISP_USER_RUN pMem;

	IPSSGetAlarmString( pHandle, wID - 1, lang, szMessage );
	_stprintf( szSpace, (" ") );

	/* APT20-218 全ての文字列はMultiByte変換しないで_tcscpy or _tcsrcatする 2002.03.06 T.Shimizu(S) */
	/* APT20-238 メッセージはMultiByte変換しないで_tcscatする 2002.02.06 T.Shimizu(S) */
	if( bDispDate && bDispTime ){		/* 日付と時刻表示 = [Data Time Message] */
		_tcscpy( szString, szDate );
		_tcscat( szString, szSpace );
		_tcscat( szString, szTime );
		_tcscat( szString, szSpace );
		_tcscat( szString, szMessage );
	}else if( bDispDate ){				/* 日付 = [Data Message] */
		_tcscpy( szString, szDate );
		_tcscat( szString, szSpace );
		_tcscat( szString, szMessage );
	}else if( bDispTime ){				/* 時刻 = [Time Message] */
		_tcscpy( szString, szTime );
		_tcscat( szString, szSpace );
		_tcscat( szString, szMessage );
	}else{								/* ﾒｯｾｰｼﾞのみ = [Message] */
		_tcscpy( szString, szMessage );
	}
	/* APT20-238 メッセージはMultiByte変換しないで_tcscatする 2002.02.06 T.Shimizu(E) */
//	TRACE_W2M1(cStr, 256, szString, -1, ("ALMMES : %s\n", cStr));

	// APT20-035対応 H.Ishii
	pMem = (PPANEL_ALMDISP_USER_RUN)IPSSGetMyData( pHandle );

	if(bFlowAllMessage){

		// APT20-035対応
		// スペースを付加する条件を追加
		// いつも流れる場合か、アドレスにより流れる場合はONしているかをチェックする
		if(pMem->nFlowIndirect == 0 || (pMem->nFlowIndirect == 1 && pMem->numrFlowOn.data.wData == 1)){
			/* wFlowRange : 0=一番広い ･･･ 4(FLOW_RANGE_MAX)=一番狭い */
			if(pMem->nFlowFlg){	/* NSV6:流れ文字の空白部分改善 */
				if(wFlowRange > 0){
					int i;
					for(i=0;i<(FLOW_RANGE_MAX-wFlowRange+1)*5;i++){
						_tcscat(szString,szSpace);
					}
				}
			}else{
				if(wFlowRange == FLOW_RANGE_MAX){
					_tcscat(szString,szSpace);
				// [SAKAUE_2000_09_19]
				// [アラーム表示間隔の設定値を1から5までとしてコーディングされていました]
				// [実際は設定値は0から4であり、0の場合の処理が漏れていました]
				// [Start]
				} else if(wFlowRange >= 0){
				// [End]
					int i;
					for(i=0;i<(FLOW_RANGE_MAX-wFlowRange)*5;i++){
						_tcscat(szString,szSpace);
					}
				}
			}
		}	/* APT20-035 */
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
* GetNextMessageIDの説明\n
*   指定されたアラームメッセージIDの次に表示する優先順位が高いアラームの\n
*   IDを検索して返す\n
*
* @param WORD		wID			I:アラームメッセージID
* @param void		*pHandle	I:部品ハンドル
*
* @return	!=wID : 次に表示する優先順位が高いアラームID番号
* @return	==wID : 次に表示すべきIDは無い
*
* @see	DispParts
* @todo 1. 2007/07/11 [NSV700] INTAPANEL不具合修正反映「発生・解除を繰り返すとﾛｯｸする」
* @todo 2. 2017/02/15 [APT16-017]アラーム発生中にアラーム履歴を初期化すると、$SW18の値が初期化されず、0に戻らなくなる
*/
static WORD GetNextMessageID(WORD wID,void *pHandle)
{
	PPANEL_ALARM_RUN pparAlarm = (PPANEL_ALARM_RUN)IPSSGetAlarmData( pHandle );
	PPANEL_ALARM_ITEM_RUN pItem = &pparAlarm->pItem[0];
	PPANEL_ALMDISP_USER_RUN pMem =(PPANEL_ALMDISP_USER_RUN)IPSSGetMyData( pHandle );
	BOOL bFirst = TRUE;
#ifdef FILETIME_VERSTION
	FILETIME fTime;
#else
	time_t fTime;
#endif
	WORD wPriority;
	int i,nIndex;
	/* ONしているAlarmで最も新しく優先度の高いものを探す */
	nIndex = -1;
	if(pMem->bpFlowStrTb) {
		pMem->bpFlowStrTb[wID-1] |= 2;
	}
	for(i=0;i<pparAlarm->lItemNum;i++,pItem++){
		/* 2001.02.21 mod by Nakata :NS-D Null参照対策 (S) */		
		if(pMem->bpFlowStrTb && pMem->bpFlowStrTb[i]) continue;
		if(!ALM_CheckAlarmType(pMem,pItem)) continue;	/* 表示対象外 */
		//todo 2. [APT16-017]修正した後、初期化する時にnLastをクリアしないので、「ON回数!=0」の判断処理を追加する。
		if( ALM_GetAlarmStatus(pHandle,pItem->nLast,pparAlarm, i) && // [NSV5]2003.09.26 DB5616対応
			!pItem->nConfirmed &&
			pItem->ulOnCnt != 0){		/* ON している && 未確認 && ON 回数!=0 */
			if(bFirst){
				bFirst = FALSE;
#ifdef FILETIME_VERSTION
				memcpy(&fTime,&pItem->fTimeOn,sizeof(FILETIME));
#else
				memcpy(&fTime,&pItem->fTimeOn,sizeof(time_t));
#endif
				wPriority = pItem->wPriority;
				nIndex = i;
			} else {
#ifdef FILETIME_VERSTION
				if(CompareFileTime(&pItem->fTimeOn,&fTime) > 0 && pItem->wPriority>=wPriority){
					memcpy(&fTime,&pItem->fTimeOn,sizeof(FILETIME));
#else
				/* 優先順位は小さいほど高い、優先順位が同じなら時間が新しいほど優先 */
				if(pItem->wPriority < wPriority || ((ULONG)pItem->fTimeOn > (ULONG)fTime && pItem->wPriority==wPriority)){	// 01.1.7 K.Konomi 優先度が逆
					memcpy(&fTime,&pItem->fTimeOn,sizeof(time_t));
#endif
					wPriority = pItem->wPriority;
					nIndex = i;
				}
			}
		}
	}
	if(nIndex < 0){
		/// todo 1. [NSV700] INTAPANEL不具合修正反映「発生・解除を繰り返すとﾛｯｸする」
		if(pMem->bpFlowStrTb) {
			for(i=0;i<pparAlarm->lItemNum;i++){
				pMem->bpFlowStrTb[i] &= 1;		/* 仮の表示済みフラグをクリア */
			}
		}
		return wID;
	}
	return (WORD)(nIndex+1);
}

//////////////////////////////////////////////////////////////////////////////
/**
* GetMessageWidthの説明\n
*   文字列データと半角１文字分の幅から文字列全体の幅を算出して返す\n
*
* @param _TCHAR			*szMessage		I:文字列のポインタ
* @param short			nFontSize		I:半角１文字分の幅
*
* @return	long	文字列全体の幅
*
* @see	DispParts
*/
static long GetMessageWidth(_TCHAR *szMessage,short nFontSize)
{
#ifdef _UNICODE
	int i,nLen;
	nLen = 0;
	for(i=0;i<(int)_tcslen(szMessage);i++){
		if( GetTcharCnt(&szMessage[i]) == 2 ){ nLen++; }
		nLen++;
	}
	return nFontSize * nLen;
#else
	return nFontSize*_tcslen(szMessage);
#endif
}

//////////////////////////////////////////////////////////////////////////////
/**
* DispPartsの説明\n
*   アラーム表示部品の描画処理を行なう\n
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	なし
*
* @see	DrawParts
*
* @todo 1.	2007.01.04 [NSV700] フリッカ機能改善\n
* @todo 2.	2007.05.08 [NSV700] きれいなフォント対応 フォント描画時に背景色を渡す \n
* @todo 3.	2008.09.25 [NSV810] APT08-042 サムスン様指摘不具合対応
*
* @note 2005.01.15 NSV621:流れ文字で全角が消える時に加速しないように修正
*/
static void DispParts(
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	RECT rInside, rectFrame;
	WORD wBuffer;
	short nMainColor, nEdgeColor, nULColor, nLRColor;
	PPANEL_ALMDISP_USER_RUN pMem;
	AGSWINDOW_SYS *agsGS = NULL;
	short nFlowLen;

	IPSSGenifaGetAgs( pHandle, &agsGS );

	pMem = (PPANEL_ALMDISP_USER_RUN)IPSSGetMyData( pHandle );

	/* NSV6:nFlowRangeのオフセット値設定 */
	if(pMem->nFlowFlg){
		nFlowLen = 1;
	}else{
		nFlowLen = 0;
	}

	/* 部品の描画色の設定 */
	if( pMem->nDraw == 0 ){
		nMainColor = -1;
	} else {
		if( pMem->addrColor.nType  <= TYPE_DOUBLE ){
			nMainColor = pMem->nBkColor;
		}else{
			IPSSIsNumrData( &pMem->numrColor, &wBuffer ); 
			nMainColor = wBuffer;
		}
	}
	if( pMem->nLineOut == 0 ) nEdgeColor = -1;
	else nEdgeColor = pMem->nLineOutCol;
	if( pMem->nState == 1 ){
		nULColor = pMem->nLineRBCol;
		nLRColor = pMem->nLineLTCol;
	}else if( pMem->nState == 0 ){
		nULColor = pMem->nLineLTCol;
		nLRColor = pMem->nLineRBCol;
	}

	// todo 1. 2007.01.04 [NSV700] フリッカ機能改善 Added by langxj 
	if (pMem->bFlickerIn != FLICKER_PARTSCOLOR_SPECIFICATION && 
		pMem->bFlickerIn != FLICKER_BOTHCOLOR_SPECIFICATION) {
		if (pMem->bFlickerIn == FLICKER_PARTS_HIDE) {
			return;
#if 0		/// 2007.05.21 見直しが必要
		// 2007.02.21 フリッカ時指定色から戻すため部品の背景色を渡す。
		}else{
			if( pMem->nDraw ){
				nMainColor = pMem->nBkColor;
			}else{
				nMainColor = IPSSGetScreenBackColor( pHandle );
			}
#endif
		}
	} else { // bFlickerIn == 3 || bFlickerIn == 5 ;
		//背景色を指定色にする
		nMainColor = IPSSGetFlickerColor(pHandle, pMem->nBlink);
	}

	IPSSGetMyFrame( pHandle, &rectFrame );
	if( pMem->bFlickerIn == FLICKER_LABEL_HIDE ){
		IPSSDispClip( pHandle,agsGS, &rectFrame );
	}

	/* モニタ値変更のみの場合は枠内側のみ再描画 2000.07.07 */
	/* 全部表示済みかどうかをnDispAllでチェック 2000.11.28 */
	if ( wParam ==IPPI_REFRESH_CHANGED && pMem->nDraw && pMem->nDrawInside &&
	     pMem->nDispAll == 0 ){
#ifdef _LINUX	// 00.10.16 K.Konomi bugfix
		IPSSDrawBox( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, NULL,
					&((IPPI_DRAW_PARTS*)lParam)->r, &rInside,
					IPSS_RECT1, nMainColor,	-1, pMem->nLineSize,
					nULColor, nLRColor,	nEdgeColor);
		GsLockDctx( agsGS, 1, (short)rInside.left, (short)rInside.top,
					(short)(rInside.right-rInside.left), (short)(rInside.bottom-rInside.top) );
#endif
		IPSSDrawBox( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, agsGS,
					&((IPPI_DRAW_PARTS*)lParam)->r, &rInside,
					(short)(IPSS_RECT1 | IPSS_INSIDE_ONLY), nMainColor,	-1, pMem->nLineSize,
					nULColor, nLRColor,	nEdgeColor);
	} else {
#ifdef _LINUX
		if(pMem->nDraw || (pMem->nDraw==0 && wParam ==IPPI_REFRESH_OVERLAP)){	// 00.10.16 K.Konomi bugfix 背景無し表示対応
			// OFFスクリーン設定 2000.07.09
			GsLockDctx( agsGS, 1, (short)(((IPPI_DRAW_PARTS*)lParam)->r.left), (short)(((IPPI_DRAW_PARTS*)lParam)->r.top),
				(short)(((IPPI_DRAW_PARTS*)lParam)->r.right-((IPPI_DRAW_PARTS*)lParam)->r.left) ,
				(short)(((IPPI_DRAW_PARTS*)lParam)->r.bottom-((IPPI_DRAW_PARTS*)lParam)->r.top) );
		}
#endif
		IPSSDrawBox( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, agsGS,
					&((IPPI_DRAW_PARTS*)lParam)->r, &rInside,
					IPSS_RECT1, nMainColor,	-1, pMem->nLineSize,
					nULColor, nLRColor,	nEdgeColor);
	}
	if( pMem->wID != 0 ){
		short lang = IPSSGetCurrentLanguage(pHandle);
		IPSS_CAPTION pCaption;
		PPANEL_ALARM_RUN pparAlarm;
		SYSTEMTIME stTime;
#ifdef FILETIME_VERSTION
		FILETIME ftLocal,fTime;
#else
		time_t fTime;
#endif
		pparAlarm = (PPANEL_ALARM_RUN)IPSSGetAlarmData( pHandle );
		memcpy(&pCaption,&pMem->pCaption[lang],sizeof(IPSS_CAPTION));
#ifdef _LINUX
//KIMURA 2000/05/04 文字属性が効かない start
//部品構造体で使用している型にあわせる
		pCaption.nCaptionAttrH = pMem->pCaption[lang].nCaptionAttrH;
		pCaption.nCaptionOfstH = pMem->pCaption[lang].nCaptionOfstH;
		pCaption.xxx = pMem->pCaption[lang].xxx;
		pCaption.nCaptionAttrV = pMem->pCaption[lang].nCaptionAttrV;
		pCaption.nCaptionOfstV = pMem->pCaption[lang].nCaptionOfstV;
		pCaption.yyy = pMem->pCaption[lang].yyy;
//KIMURA 2000/05/04 文字属性が効かない end
#endif

		pCaption.font.bFontColor = (BYTE)pparAlarm->pItem[pMem->wID-1].wColor;
		_TCHAR szString[1025*2],szDate[2][101*2],szTime[2][101*2];

#ifdef _LINUX
		LoadString( (HINSTANCE)IPSSGetDefaultResourceInstance( pHandle ), IDS_DATE0 + pMem->wDateFormat[lang], szDate[0], 100 );
		LoadString( (HINSTANCE)IPSSGetDefaultResourceInstance( pHandle ), IDS_TIME0 + pMem->wTimeFormat[lang], szTime[0], 100 );
#else
		LoadString( ((IPPI_DRAW_PARTS*)lParam)->hInst, IDS_DATE0 + pMem->wDateFormat[lang], szDate[0], 100 );
		LoadString( ((IPPI_DRAW_PARTS*)lParam)->hInst, IDS_TIME0 + pMem->wTimeFormat[lang], szTime[0], 100 );
#endif

	#ifdef FILETIME_VERSION
		memcpy( &fTime,&pparAlarm->pItem[pMem->wID-1].fTimeOn,sizeof(FILETIME));
		FileTimeToLocalFileTime( &fTime, &ftLocal );
	#else
		memcpy( &fTime,&pparAlarm->pItem[pMem->wID-1].fTimeOn,sizeof(time_t));
	#endif

#ifdef FILETIME_VERSION
		FileTimeToSystemTime( &ftLocal, &stTime ); 
#else
		IPSSTimeToSystemTime(&fTime,&stTime);
#endif

		// 日付・時間フォーマットの仕様変更に対応
		// Ver5 英語版Ver1.1対応	2003-08-20
		// todo 3. [APT08-042] 条件が足りないため、Ver5 英語版Ver1.1対応の処理に入ってしまいリソースがとれなくロックしていた。
		if(IPSSGetVersionInfo(pHandle) == 0x110 && IPSSGetRcLang(pHandle) == 1){
			IPSSGetDateFormat( pHandle, LOCALE_SYSTEM_DEFAULT, (DWORD)NULL, &stTime, 
								IPSSGetDateDispFormat(pHandle, pMem->wDateFormat[lang]), szDate[1],100); 
			IPSSGetTimeFormat( pHandle, LOCALE_SYSTEM_DEFAULT, (DWORD)NULL, &stTime, 
								IPSSGetTimeDispFormat(pHandle, pMem->wTimeFormat[lang]), szTime[1],100); 
		}else{
			IPSSGetDateFormat( pHandle, LOCALE_SYSTEM_DEFAULT, (DWORD)NULL, &stTime, szDate[0], szDate[1],100); 
			IPSSGetTimeFormat( pHandle, LOCALE_SYSTEM_DEFAULT, (DWORD)NULL, &stTime, szTime[0], szTime[1],100); 
		}

		GetMessageData(pMem->wID,szString,szDate[1],szTime[1],pMem->nDispDate,pMem->nDispTime,lang,pHandle,
			((IPPI_DRAW_PARTS*)lParam)->hInst,pMem->nFlowAllMessage,pMem->wFlowRange);

		_TCHAR szStringw[1025*2];

		/* 流れ文字有り */
		if(pMem->nFlowStrOn){
			long nWidth,nAddSize,nLeftPos;
			short nFontSize;
			WORD wID,wOrgID;		// 下から移動 2001.01.16 T.Shimizu
			BOOL bClip;
			rect rClip;

			bClip = IPSSStartClip( pHandle, agsGS, &rInside, &rClip );

			if( pCaption.font.nFontPoint & 0x8000 ){
				/* NSV6:流れ文字の空白部分改善･･･半角時の文字幅取得処理変更 */
				if(pMem->nFlowFlg){
					// todo 2.
					nFontSize = IPSSGetFontWidthForFlowString( pHandle, &pCaption, &szString[pMem->nFlowStrPosCnt] );
				}else{
					short XSize = (pCaption.font.nFontPoint>>8) & 0x003F;
					short YSize = pCaption.font.nFontPoint & 0x00FF;
					nFontSize = IPSSGetFontHeight( pHandle, &pCaption, szString );
					if(YSize != 0){
						nFontSize = (nFontSize*XSize)/YSize;
					}
				}
			} else {
				nFontSize = IPSSGetFontHeight( pHandle, &pCaption, szString)/2+2;
			}
			nLeftPos = rInside.left;	/* 部品内側先頭位置設定 */

			// 次のアラームメッセージ有無チェック
			//（表示上最後なら後ろのスペースをカット）2001.01.16 T.Shimizu
/* APT20-329 全てのアラーム表示の時のみスペースカットする 2002.02.14 T.Shimizu */
			if(pMem->nFlowAllMessage){
				wID    = pMem->wID;
				wOrgID = wID;
				wID    = GetNextMessageID(wID,pHandle);
				if(wID == wOrgID){
					short nLen;
					nLen = (short)_tcslen( szString );
/* APT20-290 流れ文字の最後のスペースカット処理を修正 2002.02.07 T.Shimizu(S) */
/* pMem->wFlowRange : 0=一番広い ･･･ 4(FLOW_RANGE_MAX)=一番狭い */
					/* NSV6:流れ文字の空白部分改善 */
					/* pMem->wFlowRangeが0の時はｽﾍﾟｰｽが付いて無いのでカット不要 */
					if ( pMem->wFlowRange>0 && pMem->wFlowRange<FLOW_RANGE_MAX &&
						 nLen>(FLOW_RANGE_MAX-pMem->wFlowRange+nFlowLen)*5 ){
						nLen -= (FLOW_RANGE_MAX-pMem->wFlowRange+nFlowLen)*5;
						szString[nLen] = 0x00;
					} else if ( pMem->wFlowRange==FLOW_RANGE_MAX && nLen>0 ){
						szString[nLen-1] = 0x00;
					}
/* APT20-290 流れ文字の最後のスペースカット処理を修正 2002.02.07 T.Shimizu(E) */
				}
			}

			/* 表示する文字列を設定する */
			if( pMem->nFlowStart > rInside.left ){		// ｱﾗｰﾑの先頭左端が切れていない
				if( !pMem->nFlowFlg ){	/* NSV6:Ver5まではここで描画先頭位置を設定 */
					rInside.left = pMem->nFlowStart;
				}
				/* APT01-002 (APT20-036) : 再描画がくるたびに描画位置を変更してはダメ */
				/* nFlowStrCntが0の時は表示更新のタイミング */
				/* nChengedが0で無いのに描画に来た場合は流さない */
				if(pMem->nFlowStrCnt == 0 && pMem->nChanged == 0 && wParam==IPPI_REFRESH_CHANGED){
					// todo 2. 今から描画する文字の幅を再計算する。
					nFontSize = IPSSGetFontWidthForFlowString( pHandle, &pCaption, &szString[pMem->nFlowStrPosCnt] );
    				pMem->nFlowStart -= nFontSize;
					if( pMem->nFlowFlg ){
						if( GetTcharCnt( szString ) == 2 ){
							pMem->nSavePos = 0;
							pMem->nFlowPosShift = SHIFT_SET;
						}else{
							pMem->nFlowPosShift = SHIFT_CLEAR;
						}
					}
				}
				if( pMem->nFlowFlg ){	/* NSV6:描画先頭位置の設定を移動 */
					rInside.left = pMem->nFlowStart;
				}

				/* NSV6:流れ文字の空白部分改善 */
				if(pMem->nFlowFlg){
					pMem->nFlowStrPosCnt = 0;		// 00.11.3 K.Konomi ずれ補正
				}else{
					pMem->nFlowStrPosCnt = -1;		// 00.11.3 K.Konomi ずれ補正
				}
				if(pMem->nFlowStrPosCnt > 0){
					if(pMem->nFlowStrPosCnt >= (short)_tcslen(szString)){
						pMem->nFlowStrPosCnt = -1;
						szStringw[0] = 0;
						if(pMem->bpFlowStrTb)		/* 流れ文字表示済み */
							pMem->bpFlowStrTb[pMem->wID-1]=1;
					} else {
						_tcscpy(szStringw,&szString[pMem->nFlowStrPosCnt]);
					}
				} else {
					_tcscpy(szStringw,szString);
				}
			} else {	// ｱﾗｰﾑの先頭左端が切れている
				if(pMem->nFlowStrPosCnt > 0){
					/* 流れ文字の最後が左端に消えた */
					if( pMem->nFlowStrPosCnt >= (short)_tcslen(szString) &&
					    pMem->nFlowPosShift == SHIFT_CLEAR ){
						/* APT01-002 (APT20-036) : 再描画がくるたびに描画位置を変更してはダメ */
						if( (pMem->nFlowStrCnt==0) && (pMem->nChanged==0) && (wParam==IPPI_REFRESH_CHANGED) ){
							if(pMem->wFlowRange != 0){
								pMem->nFlowStrPosCnt = 0;
							}else{
								pMem->nFlowStrPosCnt = -1;		// 00.11.3 K.Konomi ずれ補正
							}
							szStringw[0] = 0;
							pMem->nFlowPosShift = SHIFT_CLEAR;	/* NSV621:流れ文字ずらしﾌﾗｸﾞｸﾘｱ */
							if(pMem->bpFlowStrTb){		/* 流れ文字表示済み */
								pMem->bpFlowStrTb[pMem->wID-1]=1;
							}
							if(pMem->nFlowAllMessage && pMem->wFlowRange==0 || !pMem->nFlowAllMessage){	// １番広く表示するとき or 高優先のみのとき
								/* NSV6:流れ文字の空白部分改善 */
								if(pMem->nFlowFlg){
									pMem->nFlowStart=(short)(rInside.right - pMem->nFlowOffset);
								}else{
									pMem->nFlowStart=(short)rInside.right;
								}
							}
						}
					}
					/* 流れ文字の左端が切れているがまだ表示する文字がある */
					else {
						if(pMem->nFlowFlg){
							/* NSV621:全角が消える時に半角サイズ分ずつ消す */
							/* == 前回描画した文字の先頭が全角の場合 == */
							if( (pMem->nFlowPosShift==SHIFT_NEXT) || (pMem->nFlowPosShift==SHIFT_END) ){
								// todo 2. 今から描画する文字の幅を再計算する。
								nFontSize = IPSSGetFontWidthForFlowString( pHandle, &pCaption, &szString[pMem->nFlowStrPosCnt] );		
								rInside.left -= nFontSize;				/* 描画位置をずらす */
#ifdef DBG_PRN
								printf("(%d) rInside.left = (%d) nFontSize = (%d)\n",__LINE__,rInside.left, nFontSize );
#endif
								pMem->nFlowStrPosCnt = pMem->nSavePos;	/* 表示ｲﾝﾃﾞｯｸｽをｾｯﾄ */
								if( (pMem->nFlowStrCnt==0) && (pMem->nChanged==0) && (wParam==IPPI_REFRESH_CHANGED) ){
									pMem->nFlowPosShift = SHIFT_END;
								}
							}
							/* == 今回描画する文字の先頭が全角の場合 == */
							else if( GetTcharCnt( &szString[pMem->nFlowStrPosCnt] ) == 2 ){
								if( (pMem->nFlowStrCnt==0) && (pMem->nChanged==0) && (wParam==IPPI_REFRESH_CHANGED) ){
									pMem->nSavePos = pMem->nFlowStrPosCnt;	/* 表示ｲﾝﾃﾞｯｸｽを保存 */
									pMem->nFlowPosShift = SHIFT_SET;
								}
							}else{
								if( (pMem->nFlowStrCnt==0) && (pMem->nChanged==0) && (wParam==IPPI_REFRESH_CHANGED) ){
									pMem->nFlowPosShift = SHIFT_CLEAR;
								}
							}
						}
#ifdef _UNICODE
						_tcscpy(szStringw,&szString[pMem->nFlowStrPosCnt]);
#else
						int k;
						unsigned char cc;
						for(k=0;k<(int)strlen(szString);k++){
							if(k == pMem->nFlowStrPosCnt) break;
							cc = szString[k];
							if(cc>=0x80 && cc<0xa0 || cc>=0xe0){
								k++;
								if(k == pMem->nFlowStrPosCnt){
									pMem->nFlowStrPosCnt++;
									if( pMem->nFlowFlg && (pMem->nFlowPosShift == SHIFT_CLEAR) ){
										pMem->nSavePos = pMem->nFlowStrPosCnt;	/* 表示ｲﾝﾃﾞｯｸｽを保存 */
										pMem->nFlowPosShift = SHIFT_SET;
									}
									break;
								}
							}
						}
						_tcscpy(szStringw,&szString[pMem->nFlowStrPosCnt]);
#endif
					}
				} else {
					/* == 前回描画した文字の先頭が全角の場合 == */
					if( pMem->nFlowPosShift==SHIFT_NEXT || pMem->nFlowPosShift==SHIFT_END ){
						// todo 2. 今から描画する文字の幅を再計算する。
						nFontSize = IPSSGetFontWidthForFlowString( pHandle, &pCaption, &szString[pMem->nFlowStrPosCnt] );		
						rInside.left -=	nFontSize;	/* 描画位置をずらす */
#ifdef DBG_PRN
						printf("(%d) rInside.left = (%d) nFontSize = (%d)\n",__LINE__,rInside.left, nFontSize );
#endif
						if( (pMem->nFlowStrCnt==0) && (pMem->nChanged==0) && (wParam==IPPI_REFRESH_CHANGED) ){
							pMem->nFlowPosShift = SHIFT_END;
						}
					}
					_tcscpy(szStringw,szString);
				}
			}
			pCaption.nCaptionAttrH = CAPTION_ATTR_LEFT;
			// todo 2. 
			IPSSDrawCaptionEx( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, agsGS,
									&rInside, &pCaption, szStringw, &pMem->nFontNum[lang], nMainColor );
			// todo 2. 複数発生させた場合にずれるので、ここは固定の文字を渡す
			// ※ 2007.06.28 現状はこれでよくても、今後のことを考えると構造を見直す必要あり。
			TCHAR szbuf[10] = {0};
//			szbuf[0] = L'�O';
		//	szbuf[0] = L'０';
			szbuf[0] = L'‚O';
			nFontSize = IPSSGetFontWidthForFlowString( pHandle, &pCaption, szbuf );		
			nWidth = GetMessageWidth(szStringw,nFontSize);
			RECT rInsidew = rInside;
			rInsidew.left += nWidth;

#ifdef DBG_PRN
			printf("(%d) rInsidew.left = (%d) nWidth = (%d) nFontSize = (%d)\n",__LINE__,rInsidew.left, nWidth, nFontSize );
#endif

			nAddSize = 0;
			/* NSV6:流れ文字の空白部分改善(文字間隔が一番狭い時の補正は不要) */
			if(pMem->nFlowAllMessage && pMem->nFlowFlg==0){
				if(pMem->wFlowRange == FLOW_RANGE_MAX){
					// todo 2. 今から描画する文字の幅を再計算する。
					nFontSize = IPSSGetFontWidthForFlowString( pHandle, &pCaption, &szString[pMem->nFlowStrPosCnt] );		
					nAddSize = nFontSize*2;
					rInsidew.left += nAddSize;
#ifdef DBG_PRN
					printf("(%d) rInsidew.left = (%d) nWidth = (%d) nFontSize = (%d)\n",__LINE__,rInsidew.left, nWidth, nFontSize );
#endif					
				}
			}
			// ２つ目以降のアラームメッセージ表示処理を行う条件変更 2001.01.16 T.Shimizu
			while(rInsidew.left < rInsidew.right && wID != wOrgID){
				if(pMem->nFlowAllMessage){
					if(pMem->wFlowRange == 0)	/* 全部表示するまでは次は表示しない */
						break;
#ifdef FILETIME_VERSION
					memcpy( &fTime,&pparAlarm->pItem[wID-1].fTimeOn,sizeof(FILETIME));
					FileTimeToLocalFileTime( &fTime, &ftLocal );
					FileTimeToSystemTime( &ftLocal, &stTime ); 
#else
					memcpy( &fTime,&pparAlarm->pItem[wID-1].fTimeOn,sizeof(time_t));
					IPSSTimeToSystemTime(&fTime,&stTime);
#endif
					// 日付・時間フォーマットの仕様変更に対応
					// Ver5 英語版Ver1.1対応	2003-08-20
					// todo 3. [APT08-042] 条件が足りないため、Ver5 英語版Ver1.1対応の処理に入ってしまいリソースがとれなくロックしていた。
					if(IPSSGetVersionInfo(pHandle) == 0x110 && IPSSGetRcLang(pHandle) == 1){
						IPSSGetDateFormat( pHandle,LOCALE_SYSTEM_DEFAULT, (DWORD)NULL, &stTime, 
													IPSSGetDateDispFormat(pHandle, pMem->wDateFormat[lang]), szDate[1],100);
						IPSSGetTimeFormat( pHandle,LOCALE_SYSTEM_DEFAULT, (DWORD)NULL, &stTime, 
													IPSSGetTimeDispFormat(pHandle, pMem->wTimeFormat[lang]), szTime[1],100);
					}else{
						IPSSGetDateFormat( pHandle,LOCALE_SYSTEM_DEFAULT, (DWORD)NULL, &stTime, szDate[0], szDate[1],100); 
						IPSSGetTimeFormat( pHandle,LOCALE_SYSTEM_DEFAULT, (DWORD)NULL, &stTime, szTime[0], szTime[1],100); 
					}

					GetMessageData(wID,szStringw,szDate[1],szTime[1],pMem->nDispDate,pMem->nDispTime,lang,pHandle,
							((IPPI_DRAW_PARTS*)lParam)->hInst,pMem->nFlowAllMessage,pMem->wFlowRange);

					/* NSV621:前のメッセージが消えた直後のメッセージ先頭文字をチェックする */
					if( pMem->nFlowFlg && (nWidth == 0) ){
						if( (pMem->nFlowStrCnt==0) && (pMem->nChanged==0) && (wParam==IPPI_REFRESH_CHANGED) ){
							if( GetTcharCnt( szStringw ) == 2 ){
								pMem->nSavePos = 0;
								pMem->nFlowPosShift = SHIFT_SET;
							}
						}
					}

					pCaption.font.bFontColor = (BYTE)pparAlarm->pItem[wID-1].wColor;
					// todo 2.
					IPSSDrawCaptionEx( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, agsGS,
										&rInsidew, &pCaption, szStringw, &pMem->nFontNum[lang], nMainColor);
					nWidth = GetMessageWidth(szStringw,nFontSize);
					if(nWidth <= 0) break;
					rInsidew.left += (nWidth+nAddSize);
					// 次のアラームＩＤ取り出し 2001.01.16 T.Shimizu
					wOrgID =wID;
					wID = GetNextMessageID(wID,pHandle);
				} else {
					break;
					_tcscpy(szStringw,szString);
					// todo 2.
					IPSSDrawCaptionEx( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, agsGS,
										&rInsidew, &pCaption, szStringw, &pMem->nFontNum[lang], nMainColor);
					// todo 2. 今から描画する文字の幅を再計算する。
					nFontSize = IPSSGetFontWidthForFlowString( pHandle, &pCaption, &szString[pMem->nFlowStrPosCnt] );		
					nWidth = GetMessageWidth(szStringw,nFontSize);
					rInsidew.left += (nWidth+nAddSize);
#ifdef DBG_PRN
					printf("(%d)  rInsidew.left = (%d) nWidth = (%d) nFontSize = (%d)\n",__LINE__,rInsidew.left, nWidth, nFontSize );
#endif

					if(nWidth <= 0) break;
				}
			}
			if(pMem->nFlowAllMessage && pMem->bpFlowStrTb){
				int i;
				for(i=0;i<pparAlarm->lItemNum;i++){
					pMem->bpFlowStrTb[i] &= 1;		/* 仮の表示済みフラグをクリア */
				}
			}
			if( bClip ){ clip_rect( agsGS, &rClip ); }
		} else {
			// todo 1. 2007.01.04 [NSV700] フリッカ機能改善 Added by langxj 
			if (pMem->bFlickerIn == FLICKER_LABEL_HIDE) {
				/// todo 2007.01.26 [NSV700] FB/No8 Lock/Unlockのペアが崩れる
				goto END_PROC;
			}
			if ( pMem->bFlickerIn == FLICKER_LABELCOLOR_SPECIFICATION ||
				 pMem->bFlickerIn == FLICKER_BOTHCOLOR_SPECIFICATION) {
					pCaption.font.bFontColor = (BYTE)IPSSGetLabelFlickerColor(pHandle, pMem->nBlink);
			}

			// todo 2. 
			IPSSDrawCaptionEx( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, agsGS,
									&rInside, &pCaption, szString, &pMem->nFontNum[lang], nMainColor );
		}
	}else{
		/* NSV6:流れ文字の空白部分改善 */
		if(pMem->nFlowFlg){
			pMem->nFlowStart=(short)(rInside.right - pMem->nFlowOffset);
		}else{
			pMem->nFlowStart=(short)rInside.right;
		}
		pMem->nFlowPosShift = SHIFT_CLEAR;	/* NSV621:流れ文字ずらしﾌﾗｸﾞｸﾘｱ */
	}

	// todo 1. 2007.01.04 [NSV700] フリッカ機能改善 Added by langxj 
	if( pMem->nBlinkOnOff && pMem->bFlickerIn == FLICKER_NORMAL ){
		FlickerParts(pHandle, IPPI_REFRESH_FLICKER_ON, lParam, pResult );
	}

/// todo 2007.01.26 [NSV700] FB/No8 不具合Lock/Unlockのペアが崩れる
END_PROC:
#ifdef _LINUX
	// lock-unlockは部品単位で行う 2000.07.05
	RECT rFrame;
	rect rClip,rClip1;
	IPSSGetMyFrame( pHandle, &rFrame );
	if(rFrame.left || rFrame.top || rFrame.right || rFrame.bottom){
		rClip = agsGS->agsUser.cliprect;
		IPSSStartClip( pHandle, agsGS, &agsGS->agsUser.rectClip,&rClip1 );	// 00.12.7 K.Konomi Clipのかけ方を変更
		GsUnlockDctx( agsGS );
		clip_rect(agsGS,&rClip);
	} else {
		GsUnlockDctx( agsGS );
	}
#endif
	/* OVERLAPの場合はクリップで書いていない場合があることを考慮 2000.11.28 */
	if ( wParam != IPPI_REFRESH_OVERLAP ){
		pMem->nDispAll = 0;
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
* FlickerPartsの説明\n
*   アラーム表示部品のフリッカ表示を行なう\n
*   NSV5:制御フラグのA/B接点対応
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	TRUEのみ
*
* @todo 1. 2007.01.04 [NSV700] フリッカ機能改善 
* @todo 2. 2007.09.07 反転フリッカ以外は重なり描画を有効にする。 \n 
* @see	IPPIOnRefresh
*/
static BOOL FlickerParts(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	void* pMem;
	PPANEL_ALMDISP_USER_RUN partsData; 
	RECT rBounds, rectFrame, rInside;
	AGSWINDOW_SYS *agsGS = NULL;
	int nType = 0;
	int nFlickerType = 0;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_ALMDISP_USER_RUN)pMem;
	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsNumrDisp(&partsData->numrCtrlAll) == 0 ||
		 IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp) == 0 ){
		return TRUE;		// 非表示 2000.2.9 Bugfix
	}

	IPSSGenifaGetAgs( pHandle, &agsGS );
	IPSSGetMyRect( pHandle, &rBounds );
	IPSSGetMyFrame( pHandle, &rectFrame );
	IPSSDrawBox( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
							NULL, &rBounds,
							&rInside, IPSS_RECT1, -1,	-1,
							partsData->nLineSize, -1, -1, -partsData->nNoEdge);

	/// todo 1. 2007.01.04 [NSV700] フリッカ機能改善 Added by langxj
	nFlickerType = IPSSGetFlickerType( pHandle, partsData->nBlink );
	partsData->nBlinkOnOff = ( wParam == IPPI_REFRESH_FLICKER_ON ) ? 1 : 0;
	
	switch( nFlickerType ) {
	case FLICKER_REVERSECOLOR:    //色を反転して表示
		FlickerReverseColor(pHandle,agsGS,&rBounds, &rInside, &rectFrame, nType);
		break;
	case FLICKER_DISPLAYPARTS:		//表示/非表示でフリッカ
		if (IPSSGetDispType(pHandle, partsData->nBlink) != 0 &&
			partsData->nFlowStrOn) { // 銘板非表示---流れ文字を指定した場合はフリッカ除外
			return TRUE;
		}
		FlickerDisplayParts(pHandle, lParam, pResult, agsGS, &rBounds, &rInside, &rectFrame, nType);
		break;
	case FLICKER_SPECIFYCOLOR:    // 指定色でフリッカ
		if (FlickerSpecifyColor(pHandle, lParam, pResult,agsGS,&rectFrame) == FALSE ) {
			return FALSE;		
		}
		break;
	default:
		break;
	}

	// todo 2. 
	if( ( nFlickerType != FLICKER_REVERSECOLOR &&
	( IPSSGetFlickerMessageType( pHandle ) & 0x7FFFFFFF ) != IPPI_REFRESH_CHANGED ) ){
			partsData->nOverlap = 1;
			PIPPI_DRAW_PARTS pidpDraw = (IPPI_DRAW_PARTS*)lParam;
			IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame, pidpDraw->lDispIndex);
			partsData->nOverlap = 0;
	}
	
	return TRUE;
}

/* ALM__IsSecondRefreshの説明\n
*   アラーム部品の枠優先描画の2回目に更新描画を行うかを判定\n
*   本来は、必要ないが、本来は下記アドレスが割り付けられている場合で枠優先描画の対象となるが、
*   NSV8.1の仕様により枠優先描画の対象とならない。
*   そのため、2回目の更新では変化フラグが立たないため、
*   この関数内で対象となるアドレスが存在するかを確認して変化フラグをONにする。
*
* @param PRUNPARTSSTRUCT	partsData	部品ハンドル(アラーム部品)
* @param int			nChanged	描画更新フラグ
* @return	void
*
* @note 2009.11.6 [APT09-032]不具合対応
*/
void ALM_IsSecondRefresh( void* pHandle, PPANEL_ALMDISP_USER_RUN pMem, short &nChanged )
{
	if( nChanged ){
		//更新描画をおこなう
		return;
	}

	if( !IPSSGetAtDraw(pHandle) ){
		nChanged = 1;
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
* ALH_CanDispの説明\n
*  アラーム部品の表示が可能/不可能の判定\n
*
* @param void				*pHandle	I:部品ハンドル
* @param PRUNPARTSSTRUCT		partsData	部品ハンドル(アラーム部品)
* @param int				nChanged	描画更新フラグ
*
* @return	BOOL	TRUE:可能/FALSE:不可能
*
* @note 2009.11.6 [APT09-032]不具合対応
*/
BOOL ALM_CanDisp( void* pHandle, PPANEL_ALMDISP_USER_RUN pMem, short &nChanged )
{
	switch( IPSSGetDrawStatus(pHandle) ){
	case DRAWSTATUS_PREFERENCEDRAW_1ST:
		//先描き処理は描画対象にする。
		return TRUE;//描画する。
	case DRAWSTATUS_PREFERENCEDRAW_2ND:
		//枠優先描画2回目のときのみ再描画を行うか確認を行う
		ALM_IsSecondRefresh( pHandle, pMem, nChanged );
		break;
	}
	
	return TRUE;//描画する
}


//////////////////////////////////////////////////////////////////////////////
/**
* DrawPartsの説明\n
*   アラーム表示部品の描画前後処理を行なう\n
*   NSV5:制御フラグのA/B接点対応
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	TRUEのみ
* @see	IPPIOnRefresh
*/
static BOOL DrawParts(
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	int iRet = 1;
	RECT rBounds, rectFrame;
	short nChanged;
	PPANEL_ALMDISP_USER_RUN pMem;
	AGSWINDOW_SYS *agsGS = NULL;
	long *plRet = (long *)pResult;	/* NSV6:重なり描画改善 */
	PIPPI_DRAW_PARTS pidpDraw; 

	pidpDraw = (IPPI_DRAW_PARTS*)lParam;
	pMem = (PPANEL_ALMDISP_USER_RUN)IPSSGetMyData( pHandle );

	nChanged = pMem->nChanged;			//	変化フラグ

	//	重なり時の再描画のときは変化フラグはそのまま 
	// 04.08.31 K.Konomi 全表示のとき自分の矩形がクリップと交差しているときは変化フラグは落とさない
	if ( wParam == IPPI_REFRESH_CHANGED || 
		(wParam == IPPI_REFRESH_DRAW && IPSSCheckMyRectClipped(pHandle,&pidpDraw->r) < 1)){
		pMem->nChanged = 0;				//	変化フラグOFF
	}
	
	
	//	NSV6:下側部品の重なり再描画が終了した
	if ( wParam == IPPI_REFRESH_OVERLAP && pMem->nOverlap == 2 ){
		if(plRet){ *plRet=RET_UNDER_DISP; }
		return TRUE;
	}
	//	重なり時の再描画のときは自分自身は表示しない
	if ( wParam == IPPI_REFRESH_OVERLAP && pMem->nOverlap == 1 )
		return TRUE;

	if( !ALM_CanDisp( pHandle, pMem, nChanged ) ){
		return TRUE;
	}

	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsNumrDisp(&pMem->numrCtrlAll) == 0 ||
		 IPSSIsCtrlFlag(&pMem->numrCtrlDisp,pMem->nIndirectDisp) == 0 ){
		// 無効 もしくは 非表示の時
		if ( wParam == IPPI_REFRESH_CHANGED && nChanged == 1 )	//	変更箇所描画
		{
			//	背景画を描画
			IPSSGetMyRect( pHandle, &rBounds );
			IPSSGetMyFrame( pHandle, &rectFrame );

			/// todo . 2009/11/06 Lock/Unlock追加
			rect						rLock		= { 0 };	
			///	背景描画で一旦部品の矩形部分を塗りつぶす
			IPSSGenifaGetAgs( pHandle, &agsGS );
			IPSSDispClip( pHandle, agsGS, &rectFrame );		// 部品領域でクリップをかける
			IPSSRect2GenRect( &( ( IPPI_DRAW_PARTS* )lParam )->r, &rLock );
			GsLockDctx( agsGS, 1, rLock.Xmin, rLock.Ymin, rLock.Xmax - rLock.Xmin, rLock.Ymax - rLock.Ymin );

			IPSSDispBack( pHandle, &rBounds, &rectFrame);

			/// todo . 2009/11/06 補正はしない！！！
//			rBounds.left--;
//			rBounds.top--;
//			rBounds.right++;
//			rBounds.bottom++;

			//	重なっている部分を再描画
			pMem->nOverlap = 1;
			IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,0);
			pMem->nOverlap = 0;

			/// todo . 2009/11/06 Lock/Unlock追加
			GsUnlockDctx( agsGS );
		}
		pMem->nDispAll = 1;						//  次回は全部表示 2000.11.28
		return TRUE;							//	非表示
	}

	if ( wParam == IPPI_REFRESH_CHANGED && nChanged == 0 )	//	変更箇所描画
		return TRUE;							//	変更なし

	IPSSGenifaGetAgs( pHandle, &agsGS );

	pMem->nDisp = 1;				//	表示中

	if( iRet == 1 ){
		// 2000.2.9 Bugfix
		IPSSGetMyRect ( pHandle, &rBounds );
		IPSSGetMyFrame ( pHandle, &rectFrame );
		if ( wParam ==IPPI_REFRESH_CHANGED ){	//	変更箇所描画
			//	描画領域をクリップ
			IPSSDispClip(pHandle,agsGS,&rectFrame);		// 2000.2.9 Bugfix
			if ( pMem->nDraw == 0 ){
#ifdef _LINUX
				// OFFスクリーン設定 2000.10.16 bugfix
				GsLockDctx( agsGS, 1, (short)(((IPPI_DRAW_PARTS*)lParam)->r.left), (short)(((IPPI_DRAW_PARTS*)lParam)->r.top),
						(short)(((IPPI_DRAW_PARTS*)lParam)->r.right-((IPPI_DRAW_PARTS*)lParam)->r.left),
						(short)(((IPPI_DRAW_PARTS*)lParam)->r.bottom-((IPPI_DRAW_PARTS*)lParam)->r.top) );
#endif
				// 背景が無しの場合は背景から書き直す
				IPSSDispBack( pHandle, &rBounds, &rectFrame);
				pMem->nOverlap = 2;		// 00.7.29 bugfix
				/// todo . 2009/11/06 補正はしない！！！
//				rBounds.left--;
//				rBounds.top--;
//				rBounds.right++;
//				rBounds.bottom++;
				IPSSDispAllPageRect(pHandle, &rBounds, &rectFrame, 0);
				pMem->nOverlap = 0;		// 00.7.29 bugfix
			}
		}
		DispParts( pHandle, wParam, lParam, pResult); 

		if ( wParam ==IPPI_REFRESH_CHANGED ){	//	変更箇所描画
			// 2000.2.9 Bugfix
			pMem->nOverlap = 1;
			IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,((IPPI_DRAW_PARTS*)lParam)->lDispIndex);
			pMem->nOverlap = 0;
		}
#ifdef _LINUX
		// 00.12.2 K.Konomi フリッカ部品で全体を描かないときはもう一度描きなおすようにする
		if(pMem->nBlink > 0 && wParam == IPPI_REFRESH_DRAW && IPSSCheckMyRectClipped(pHandle,&((IPPI_DRAW_PARTS*)lParam)->r) == 1){
			pMem->nChanged = 1;
		}
#endif

	}

	pMem->nDisp = 0;				//	表示中
		
	return 0;
}

//////////////////////////////////////////////////////////////////////////////
/**
* ALM_IPPIOnRefresh(部品描画要求処理)\n
* 変化、全体、重なりの各種別毎の描画処理を実行する\n
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	TRUE  : 非表示\n
*			FALSE : 表示\n
*/
#ifdef _LINUX
BOOL ALM_IPPIOnRefresh(
#else
BOOL IPPIOnRefresh(
#endif
			void*	pHandle,	//(i)部品ハンドル
			int 	wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	BOOL bFlag = 0;

	switch( wParam ){
		case IPPI_REFRESH_DRAW:
		case IPPI_REFRESH_CHANGED:
		case IPPI_REFRESH_OVERLAP:
			bFlag = DrawParts( pHandle, wParam, lParam, pResult );
			break;
		case IPPI_REFRESH_FLICKER_ON:
		case IPPI_REFRESH_FLICKER_OFF:
			bFlag = FlickerParts(pHandle, wParam, lParam, pResult );
			break;
	}

	return 0;
}

///////////////////////////////////////////////////////////////////////
/**
* 部品の反転色フリッカ処理を行う
* @param   void* pHandle \n
*                      I : 部品ハンドル \n
* @param   AGSWINDOW_SYS *agsGS \n
*                      I : GENIFA描画ハンドル \n
* @param   RECT* rBounds \n
*                      I : 矩形領域 \n
* @param   RECT* rIn \n
*                      I : 内部矩形エリア格納用 \n
* @param   RECT* rectFrame \n
*                      I : フレーム領域 \n
* @param   int nType \n
*                      I : 結果格納エリア \n
* @return  なし \n
* @todo1.  2007.01.24 [NSV700] 新規作成 \n
*/
void FlickerReverseColor(
						 void* pHandle,	//(i)部品ハンドル	
						 AGSWINDOW_SYS *agsGS,
						 RECT* rBounds,
						 RECT* rIn,
						 RECT* rectFrame,
						 int nType)
{
	PPANEL_ALMDISP_USER_RUN partsData = (PPANEL_ALMDISP_USER_RUN)IPSSGetMyData(pHandle);
	int nMsgType = 0;
	int nMsgTypeOrg = 0;
	nMsgTypeOrg = IPSSGetFlickerMessageType( pHandle );   
	nMsgType = nMsgTypeOrg | 0x80000000;

	// 指定したタイプの標準のフリッカ
	IPSSDispFlicker(pHandle,agsGS,rBounds, rIn, rectFrame, nType, partsData->nBlink);

}


///////////////////////////////////////////////////////////////////////
/**
* 部品や銘板を指定の色でフリッカする処理を行う
* @param   void* pHandle \n
*                      I : 部品ハンドル \n
* @param   AGSWINDOW_SYS *agsGS \n
*                      I : GENIFA描画ハンドル \n
* @param   RECT* rBounds \n
*                      I : 矩形領域 \n
* @param   RECT* rIn \n
*                      I : 内部矩形エリア格納用 \n
* @param   RECT* rectFrame \n
*                      I : フレーム領域 \n
* @return  なし \n
* @todo1.  2007.01.24 [NSV700] 新規作成 \n
*/
BOOL FlickerSpecifyColor(
	void* pHandle,	//(i)部品ハンドル
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult,
	AGSWINDOW_SYS *agsGS,
	RECT* rectFrame)
{
	PPANEL_ALMDISP_USER_RUN partsData = (PPANEL_ALMDISP_USER_RUN)IPSSGetMyData(pHandle);
	BOOL bBakColor = FALSE;
	BOOL bLabelColor = FALSE;
	
	bBakColor = IPSSGetBackColorPartsFlag(pHandle, partsData->nBlink);
	bLabelColor = IPSSGetLabelColorPartsFlag( pHandle, partsData->nBlink );

	if (partsData->nFlowStrOn && bLabelColor && !bBakColor) {
		return FALSE;
	}
	
	if ( partsData->nBlinkOnOff == 1 ) {
		if ( bBakColor && bLabelColor ) {
			partsData->bFlickerIn = FLICKER_BOTHCOLOR_SPECIFICATION;
		} else if ( bBakColor ) {
			partsData->bFlickerIn = FLICKER_PARTSCOLOR_SPECIFICATION;
		} else if ( bLabelColor ) {
			partsData->bFlickerIn = FLICKER_LABELCOLOR_SPECIFICATION;
		} else {
			return FALSE;
		}

		push_graphics(agsGS);
		IPSSDispClip(pHandle,agsGS,rectFrame);
		DrawParts( pHandle, IPPI_REFRESH_OVERLAP, lParam, pResult );
		partsData->bFlickerIn = FLICKER_NORMAL;
		pop_graphics( agsGS );
	} else {
		push_graphics(agsGS);
		IPSSDispClip(pHandle,agsGS,rectFrame);
		DrawParts( pHandle, IPPI_REFRESH_OVERLAP, lParam, pResult );
		pop_graphics( agsGS );
	}
	
	return TRUE;
}

///////////////////////////////////////////////////////////////////////
/**
* 部品や銘板を表示/非表示させるフリッカ処理を行う
* @param   void* pHandle \n
*                      I : 部品ハンドル \n
* @param   void* lParam \n
*                      I : メッセージのパラメータ格納エリア \n
* @param   void* pResult \n
*                      I :  \n
* @param   AGSWINDOW_SYS *agsGS \n
*                      I : GENIFA描画ハンドル \n
* @param   RECT* rBounds \n
*                      I : 矩形領域 \n
* @param   RECT* rIn \n
*                      I : 内部矩形エリア格納用 \n
* @param   RECT* rectFrame \n
*                      I : フレーム領域 \n
* @param   int nType \n
*                      I : 結果格納エリア \n
* @return	なし \n
* @note.	2007.01.24 [NSV700] 新規作成 \n
* @todo1.	2007.12.03 [NSV700E] 表示・非表示フリッカを重ねて配置した部品に設定するとロックしたように見える。\n
*/
void FlickerDisplayParts(
						 void* pHandle,	//(i)部品ハンドル
						 void* lParam,	//(i)メッセージのパラメータ格納エリア
						 void* pResult,
						 AGSWINDOW_SYS *agsGS,
						 RECT* rBounds,
						 RECT* rIn,
						 RECT* rectFrame,
						 int nType)
{
	PPANEL_ALMDISP_USER_RUN partsData = (PPANEL_ALMDISP_USER_RUN)IPSSGetMyData(pHandle);

	if ( partsData->nBlinkOnOff == 1 ) {		
		if ( IPSSGetDispType(pHandle, partsData->nBlink) == 0) {//部品非表示
			IPSSGetMyRect( pHandle, rBounds );
			IPSSGetMyFrame( pHandle, rectFrame );
			push_graphics(agsGS);
			IPSSDispBack( pHandle, rBounds, rectFrame);
			partsData->nOverlap = 1;
			IPSSDispAllPageRect( pHandle,  rBounds, rectFrame, 0 );
			partsData->nOverlap = 0;
			pop_graphics( agsGS );
			
			// todo 1. フリッカ描画は完了しているのでここでパラメータをリセットしておかないと、
			// 再帰呼び出しで無限ループに陥る。
			// 部品にフラグを追加し、非表示の場合には描画しないようにするなどの処理が必要。
			// partsData->nBlinkOnOff = 0;
			
		} else {	//銘板非表示
			push_graphics(agsGS);
			partsData->bFlickerIn = FLICKER_LABEL_HIDE;
			DrawParts( pHandle, IPPI_REFRESH_OVERLAP, lParam, pResult );
			partsData->bFlickerIn = FLICKER_NORMAL;
			pop_graphics( agsGS );
		}

		return;
	}

	partsData->bFlickerIn = FLICKER_NORMAL;  //	部品再描画フラグフラグ解除
	push_graphics(agsGS);
	IPSSDispClip(pHandle,agsGS,rectFrame);
	DrawParts( pHandle, IPPI_REFRESH_OVERLAP, lParam, pResult );
	pop_graphics( agsGS );
}
