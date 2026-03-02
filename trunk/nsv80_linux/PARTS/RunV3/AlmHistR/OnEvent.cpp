// ============================================================================
// @(h) OnEvent.cpp
//
//		EventParts
//		IPPIOnEvent

//	
//	アラーム・イベントサマリ履歴部品のイベント処理
//	

#include "partscommoninclude.h"
#include "StructAlmHist.h"
#include "RCDLLH.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/**
* EventPartsの説明\n
* アラーム／イベント履歴表示部品のタッチイベント処理を行なう\n
* アラーム表示情報を取得しAlarmDataにセットする\n
* 履歴データの表示でアラームデータとイベントデータの両方を表示する場合には
* アラームデータのインデックス番号(AlarmData[nAlarmNum].nIndex)をMAX_ALARMSIZE\n
* 以降に設定する。ソースコードが長すぎる\n
*   NSV5:制御フラグのA/B接点対応\n
*
* @param	void		*pHandle		I:部品ハンドル
* @param	int			wParam			I:タッチイベント種別(IPPI_XXXX)
* @param	void		*lParam			I:SENDCMDマクロ使用時のコマンド種別
* @param	void		*pResult		O:処理結果
*
* @return	BOOL		TRUE  : 基本的には全てTRUE\n
*						FALSE : SENDCMDマクロのコマンド種別が無効
*
* @note		2004-04-26 NSV60 BCD／BIN対応 \n
* @note		2004-10-27 NSV62 ｱﾗｰﾑﾒｯｾｰｼﾞ全体表示対応・履歴ﾃﾞｰﾀ削除対応 \n
* @todo 1. 2004.06.03 [NSV6]ｿｰﾄ用ﾜｰｸ領域を5000点対応に拡張(No6103不具合対応)
* @todo 2. 2007.03.28 [NSV700]アラームに連動してコンテンツを切り換える
* @todo 3. 2007.12.11 [NSV701]発生頻度順で同一ｱﾗｰﾑはまとめる表示の場合、ｱﾗｰﾑ選択でﾌﾘｰｽﾞする件に対応
* @todo 4. 2007.12.14 [NSV701]ｱﾗｰﾑ/ｲﾍﾞﾝﾄ両方表示で履歴表示の場合に、ｺﾝﾃﾝﾂ表示で不正ｱｸｾｽとなる件対応
* @todo 5. 2007.12.18 [NSV701]ｱﾗｰﾑ/ｲﾍﾞﾝﾄ両方表示で履歴表示の場合に、削除で不正ｱｸｾｽとなる件対応
* @todo 3. 2007.08.30 [NSV700M]松下向けﾗﾀﾞｰﾓﾆﾀ＋ｱﾗｰﾑ連動対応
* @todo 4. 2008.01.18 [NSV700M]松下向けﾗﾀﾞｰﾓﾆﾀ切換確認ﾒｯｾｰｼﾞ
* @todo 5. 2008.01.23 [NSV700M][NSV701_20071219版反映]発生頻度順で同一ｱﾗｰﾑはまとめる表示の場合、ｱﾗｰﾑ選択でﾌﾘｰｽﾞする件に対応
* @todo 6. 2008.01.23 [NSV700M][NSV701_20071219版反映]ｱﾗｰﾑ/ｲﾍﾞﾝﾄ両方表示で履歴表示の場合に、ｺﾝﾃﾝﾂ表示で不正ｱｸｾｽとなる件対応
* @todo 7. 2008.01.23 [NSV700M][NSV701_20071219版反映]ｱﾗｰﾑ/ｲﾍﾞﾝﾄ両方表示で履歴表示の場合に、削除で不正ｱｸｾｽとなる件対応
* @todo 8. 2008.05.22 [NSV800]コンテンツ切り替え設定がある場合にソートのアイコンを押していると落ちる
*/
static BOOL EventParts( 
					   void* pHandle,	//(i)部品ハンドル
					   int wParam,		//(i)メッセージ番号
					   void* lParam,	//(i)メッセージのパラメータ格納エリア/SENDCMD no.
					   void* pResult)	//(o)結果格納エリア
{
	PPANEL_ALMHIST_RUN partsData=NULL;
	void* pMem=NULL;
	short nPassword=0;
	RECT rBounds, rectFrame;
	long *lRet=0;
	time_t ftNow;
	int iEvent=0,i,iRet=0;
	WORD wLine=0;
	short sTemp=0;
	int nAlarmNum = 0;
	int nIndex=0;
	WORD wCheckFlag,wCheckType;
	PPANEL_ALARM_RUN pparData=NULL;
	PPANEL_ALARM_DATA ppadAlarm=NULL;
	short nID=0,nCheckType=0;
	int nCurPos=0;
	PALARM_SORT pAlarmData=NULL;							// [NSV6]5000点対応とするためｱﾛｹｰｼｮﾝするように変更
	long	lSortSize=MAX_ALARMSIZE;
	rect rIcon;			// 2000.2.10
	int	j;				// 2002.10.22 カウンタ 
	int nMaxData;		// ログ最大数
	PIPPI_SCROLL_INFO		pScrollInfo = NULL;
	PIPPI_ALARMCTRL_INFO	pCtrlInfo	= NULL;	
	BOOL					bFromParts	= FALSE;
	WORD					wLines		= 0;
	SHORT					nSelectOption	= 0;		// [NSV800] ﾗﾀﾞｰﾓﾆﾀ起動ｵﾌﾟｼｮﾝ
	ALARM_MAINTE_INFO		AlameInfo		= {0};		// [NSV800] ｱﾗｰﾑ選択行保持用
	BOOL bFlag = FALSE;
	
	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_ALMHIST_RUN)pMem;
	
	lRet = (long *)pResult;
	*lRet = 0;
	//	入力許可を確認
	if ( IPSSIsNumrDisp(&partsData->numrCtrlAll) == 0)
		return TRUE;									//	無効時
	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsCtrlFlag(&partsData->numrCtrlInput,partsData->nIndirectInput) == 0 ){
		return TRUE;									//	入力禁止中
	}
	if(wParam == IPPI_EVENT_PRECHECK){
		*lRet = 1;
		return TRUE;		// 入力は受け付ける時
	}
	
	//	パスワード確認
	if ( wParam == IPPI_EVENT_MOUSE_ON || wParam == IPPI_EVENT_HOT_KEY  || wParam == IPPI_EVENT_SENDCMD)
	{
		nPassword = partsData->nPassWord;
		if( IPSSPasswordStringCheck( pHandle, nPassword ) == 1 ){
			//	パスワードも登録がある
			IPSSGetMyRect( pHandle, &rBounds );
			IPSSGetMyFrame( pHandle, &rectFrame );
			if ( IPSSInputPassword(pHandle,	nPassword,
				&rBounds, &rectFrame) != 1 )
			{
				*lRet = -1;
				return TRUE;						//	パスワード間違え
			}
		}
	}
	pparData = (PPANEL_ALARM_RUN )IPSSGetAlarmData( pHandle );
	
	if( pparData != NULL ){
		if(partsData->nDispEvent){
			nIndex = 1;
			wCheckFlag = EVENT_DATA_RINGED;
			if(partsData->nDispAlarmH || partsData->nDispAlarmM || partsData->nDispAlarmL) 
				wCheckType = BOTH_TYPE;
			else
				wCheckType = EVENT_TYPE;
		} else {
			nIndex = 0;
			wCheckFlag = ALARM_DATA_RINGED;
			wCheckType = ALARM_TYPE;
		}
		ppadAlarm = pparData->pData[nIndex];
		//	書き込み実施
		switch(wParam)
		{
		case IPPI_EVENT_MOUSE_OFF:					//	マウスOFF
			break;
		case IPPI_EVENT_MOUSE_ON:
		case IPPI_EVENT_SENDCMD:
			if( partsData->nAlarmType == 2){
				if( partsData->pCsvAlarm == NULL ){
					return TRUE;
				}
			}
			// todo 1. [NSV6]ALARM_SORT用領域をｱﾛｹｰｼｮﾝする
			if(MAX_ALARMSIZE<pparData->lItemNum) {			// 点数以下の場合、履歴の最大とする
				lSortSize=pparData->lItemNum;
			}
			pAlarmData = ( PALARM_SORT )calloc( 1, ( sizeof( ALARM_SORT ) * lSortSize * 4 ) );
			if(!pAlarmData) {
				IPSSMsbContinueIDUlong( pHandle, IDS_OUTOF_MEMORY, 2200);
				return(FALSE);
			}
			if( partsData->nAlarmType != 2 ){
				nAlarmNum = GetSummaryArray( pHandle, pAlarmData, nAlarmNum, partsData->nSortOrder ,nIndex);
				partsData->wMaxLines = nAlarmNum;
			}
			if(IsAlmDispHistory( partsData ) && partsData->nDispEvent && 
				(partsData->nDispAlarmH || partsData->nDispAlarmM || partsData->nDispAlarmL)) {
				nCheckType = BOTH_TYPE;
			} else {
				nCheckType = 0;
			}
			if(wParam==IPPI_EVENT_MOUSE_ON){
				/// マウスONイベント処理
				iEvent = PartsAlmHistEvent( pHandle, &wLine ,&rIcon);	// 2000.2.10
			} else {
				
				/// IPPI_EVENT_SENDCMDイベント処理[指定ﾌｧﾝｸｼｮﾝ処理を実施]
				short nCmd = *(short*)lParam;
				
				pCtrlInfo = ( PIPPI_ALARMCTRL_INFO )lParam;
				
				switch(nCmd){
				case IPPI_EVENT_SENDCMD_PAGEUP:			// SENDCMDによる命令送信(PageUp)
					iEvent = SC_MULTILINEUP;
					break;
				case IPPI_EVENT_SENDCMD_PAGEDN:			// SENDCMDによる命令送信(PageDown)
					iEvent = SC_MULTILINEDOWN;
					break;
				case IPPI_EVENT_SENDCMD_LINEUP:			// SENDCMDによる命令送信(LineUp)
					iEvent = SC_LINEUP;
					break;
				case IPPI_EVENT_SENDCMD_LINEDN:			// SENDCMDによる命令送信(LineDown)
					iEvent = SC_LINEDOWN;
					break;
				case IPPI_EVENT_SENDCMD_ALARM_HOME:		// SENDCMDによる命令送信(HOME)
					iEvent = ALARM_HOME;
					bFromParts = TRUE;
					/* 最上行選択中の場合、無処理とする */
					if( partsData->nSelect == 0 ){
						iEvent = ALARM_NOACTION;
					}else{
						partsData->nTop			= 0;
						partsData->nSelect		= 0;
						partsData->nChanged		= 1;
						iEvent = ALARMLINE;
						/// todo 3.[NSV700M]松下向けﾗﾀﾞｰﾓﾆﾀ＋ｱﾗｰﾑ連動対応
						nSelectOption = 1;
					}
					break;
				case IPPI_EVENT_SENDCMD_ALARM_END:		// SENDCMDによる命令送信(END)
					iEvent = ALARM_END;
					bFromParts = TRUE;
					/* 最下行選択中の場合、無処理とする */
					wLines = GetLines( pHandle );
					if( partsData->nSelect + 1 >= nAlarmNum ){
						iEvent = ALARM_NOACTION;
					}else{
						/* 表示最下行の場合、スクロールする */
						/// todo 3.[NSV700M] 最終行の位置を改善
						if( nAlarmNum <= wLines ) {
							partsData->nTop 	= 0;
						} else {
							partsData->nTop 	= nAlarmNum - wLines;
						}
						partsData->nSelect	= nAlarmNum - 1;
						wLine 				= partsData->nSelect - partsData->nTop;
						partsData->nChanged		= 1;
						iEvent = ALARMLINE;
						/// todo 3.[NSV700M]松下向けﾗﾀﾞｰﾓﾆﾀ＋ｱﾗｰﾑ連動対応
						nSelectOption = 1;
					}
					break;
				case IPPI_EVENT_SENDCMD_ALARM_NEXT:		// SENDCMDによる命令送信(次へ)
					bFromParts = TRUE;
					wLines = GetLines( pHandle );
					/* 最下行選択中の場合、無処理とする */
					if( partsData->nSelect + 1 >= nAlarmNum ){
						iEvent = ALARM_NOACTION;
						/* 下に項目がある場合 */
					}else{
						wLine = partsData->nSelect - partsData->nTop;
						/* 表示最下行の場合、スクロールする */
						if( wLine == wLines - 1 ){
							if( nAlarmNum > wLines ){
								partsData->nTop++;
							}
							/* スクロール不要の場合、選択行をずらす */
						}else{
							wLine++;
						}
						partsData->nChanged = 1;
						iEvent = ALARMLINE;
						/// todo 3.[NSV700M]松下向けﾗﾀﾞｰﾓﾆﾀ＋ｱﾗｰﾑ連動対応
						nSelectOption = 1;
					}
					break;
				case IPPI_EVENT_SENDCMD_ALARM_PREV:		// SENDCMDによる命令送信(前へ)
					bFromParts = TRUE;
					wLines = GetLines( pHandle );
					/* 最上行選択中の場合、無処理とする */
					if( partsData->nSelect == 0 ){
						iEvent = ALARM_NOACTION;
						/* 上に項目がある場合 */
					}else{
						wLine = partsData->nSelect - partsData->nTop;
						/* 表示最上行の場合、スクロールする */
						if( wLine == 0 ){
							if( partsData->nTop ){								
								partsData->nTop--;
							}
							/* スクロール不要の場合、選択行ずらす */
						}else{
							wLine--;
						}
						partsData->nChanged = 1;
						iEvent = ALARMLINE;
						/// todo 3.[NSV700M]松下向けﾗﾀﾞｰﾓﾆﾀ＋ｱﾗｰﾑ連動対応
						nSelectOption = 1;
					}
					break;
				case IPPI_EVENT_SENDCMD_ALARM_SORTTIMEUP:			// SENDCMDによる命令送信(日付の新しい順)
					bFromParts = TRUE;
					iEvent = ICON_NEW;
					break;
				case IPPI_EVENT_SENDCMD_ALARM_SORTTIMEDOWN:			// SENDCMDによる命令送信(日付の古い順)
					bFromParts = TRUE;
					iEvent = ICON_OLD;
					break;
				case IPPI_EVENT_SENDCMD_ALARM_SORTOCCURUP:			// SENDCMDによる命令送信(発生頻度の高い順)
					bFromParts = TRUE;
					iEvent = ICON_MANY;
					break;
				case IPPI_EVENT_SENDCMD_ALARM_SORTOCCURDOWN:		// SENDCMDによる命令送信(発生頻度の低い順)
					bFromParts = TRUE;
					iEvent = ICON_FEW;
					break;
				case IPPI_EVENT_SENDCMD_ALARM_SORTPRIOLITYUP:		// SENDCMDによる命令送信(優先順位の高い順)
					bFromParts = TRUE;
					iEvent = ICON_HIGHP;
					break;
				case IPPI_EVENT_SENDCMD_ALARM_SORTPRIOLITYDOWN:		// SENDCMDによる命令送信(優先順位の低い順D)
					bFromParts = TRUE;
					iEvent = ICON_LOWP;
					break;
				case IPPI_EVENT_SENDCMD_ALARM_CONFIRM:				// SENDCMDによる命令送信(確認)
					bFromParts = TRUE;
					iEvent = ICON_CONF;
					break;
				case IPPI_EVENT_SENDCMD_ALARM_DELETE:				// SENDCMDによる命令送信(削除)
					bFromParts = TRUE;
					iEvent = ICON_DEL;
					break;
				case IPPI_EVENT_SENDCMD_ALARM_ALLCONFIRM:			// SENDCMDによる命令送信(全て確認)
					bFromParts = TRUE;
					iEvent = ICON_SELECT;
					break;
				case IPPI_EVENT_SENDCMD_ALARM_CANCEL:				// SENDCMDによる命令送信(全て確認解除)
					bFromParts = TRUE;
					iEvent = ICON_CANCEL;
					break;
				case IPPI_EVENT_SENDCMD_ALARM_DISPCHANGE:			// SENDCMDによる命令送信(表示種別切換)
					bFromParts = TRUE;
					iEvent = ICON_SELECTTYPE;
					break;
				case IPPI_EVENT_SENDCMD_ALARM_PRINT:				// SENDCMDによる命令送信(印刷)
					bFromParts = TRUE;
					iEvent = ICON_PRINT;
					break;
				case IPPI_EVENT_SENDCMD_SCROLL_UP:					// SENDCMDによる命令送信(スクロールアップ)
					bFromParts = TRUE;
					iEvent = SC_MULTILINEUP;						
					break;
				case IPPI_EVENT_SENDCMD_SCROLL_DOWN:				// SENDCMDによる命令送信(スクロールダウン)
					bFromParts = TRUE;
					iEvent = SC_MULTILINEDOWN;
					break;
					// CB/18 不具合修正　左右方向に動作しない　↓
				case IPPI_EVENT_SENDCMD_SCROLL_LEFT:				// SENDCMDによる命令送信(Scroll left)
					bFromParts = TRUE;
					iEvent = SC_MULTILINELEFT;
					break;
				case IPPI_EVENT_SENDCMD_SCROLL_RIGHT:				// SENDCMDによる命令送信(Scroll right)
					bFromParts = TRUE;
					iEvent = SC_MULTILINERIGHT;
					break;
					// CB/18 不具合修正　左右方向に動作しない　↑
				case IPPI_EVENT_SENDCMD_SCRRIGHT:		// SENDCMDによる命令送信(Scroll right)
				case IPPI_EVENT_SENDCMD_SCRLEFT:		// SENDCMDによる命令送信(Scroll left)
					*lRet = 1;			
					// todo . [NSV700]ALARM_SORT用領域を開放漏れ追加
					IPSS_MEM_FREE(pAlarmData);
					return TRUE;
				default:
					// todo . [NSV700]ALARM_SORT用領域を開放漏れ追加
					IPSS_MEM_FREE(pAlarmData);
					return FALSE;		// not supported
					}
					
					if( nCmd != IPPI_EVENT_SENDCMD_ALARM_HOME	&&
						nCmd != IPPI_EVENT_SENDCMD_ALARM_END	&&
						nCmd != IPPI_EVENT_SENDCMD_ALARM_NEXT	&&
						nCmd != IPPI_EVENT_SENDCMD_ALARM_PREV	){
						PartsAlmHistEvent( pHandle, &wLine ,&rIcon);	// 2000.2.15 wLineをｾｯﾄ
					}
					
					if( nCmd == IPPI_EVENT_SENDCMD_ALARM_DISPCHANGE ){
						pCtrlInfo = ( PIPPI_ALARMCTRL_INFO )lParam;
						rIcon.Xmin = (short)pCtrlInfo->rPartsRect.left;
						rIcon.Ymin = (short)pCtrlInfo->rPartsRect.top;
						rIcon.Xmax = (short)pCtrlInfo->rPartsRect.right;
						rIcon.Ymax = (short)pCtrlInfo->rPartsRect.bottom;
					}
				}
				time(&ftNow);
				/* スクロール、データ選択、アイコン処理等を実施する	*/
				switch(iEvent){
				case SC_LINELEFT:
					if ( partsData->nLeftColDisp == 1) {
						break;
					}
					partsData->nLeftColDisp--;
					partsData->nChanged = 1;
					partsData->nDispAll = 1;
					IPSSReadAndDraw(pHandle);
					break;
				case SC_LINERIGHT:
					if ( (partsData->nColDispCnt+1) == partsData->nLeftColDisp) {
						break;
					}
					partsData->nLeftColDisp++;
					partsData->nChanged = 1;
					partsData->nDispAll = 1;
					IPSSReadAndDraw(pHandle);
					break;
				case SC_MULTILINELEFT:
					if ( multiLineScroll(partsData, 0) != 1) {
						break;
					}
					
					partsData->nChanged = 1;
					partsData->nDispAll = 1;
					IPSSReadAndDraw(pHandle);
					break;
				case SC_MULTILINERIGHT:
					if ( multiLineScroll(partsData, 1) != 1) {
						break;
					}
					partsData->nChanged = 1;
					partsData->nDispAll = 1;
					IPSSReadAndDraw(pHandle);
					break;
				case SC_LINEUP: /* 上スクロール */
					if ( 0 >= partsData->nTop )
						break;					//	これ以上上へは表示できない
					partsData->nTop--;
					partsData->nChanged = 1;
					IPSSReadAndDraw(pHandle);
					break;
				case SC_LINEDOWN: /* 下スクロール */
					if ( (short)partsData->wMaxLines <= (partsData->nTop + 1) )
						break;					//	これ以上下へは表示できない
					//	書き込み実施
					partsData->nTop++;
					partsData->nChanged = 1;
					//	書き込んだ結果を読みだす
					IPSSReadAndDraw(pHandle);
					break;
				case ALARMLINE:		/* データ選択 */
				case ALARMMESBOX:	/* メッセージボックス表示 */
					if( partsData->nAlarmType != 2 ){
						sTemp = wLine + partsData->nTop;
						if ( (short)nAlarmNum <= sTemp )
							break;					//	範囲外
						/* @todo 5. 2008.01.23 [NSV700M]*/
						if( IsAlmDispOccurrence( partsData )	||			/*発生中表示*/
							( IsAlmHistDispSameLine( partsData ) )	/*履歴で発生頻度順でまとめ表示あり*/
							) {
							nID =  pAlarmData[sTemp].nIndex+1;
							
							/// [NSV700M] ｱﾗｰﾑ選択行を保持する
							AlameInfo.nSelect = sTemp;
							AlameInfo.nTop = partsData->nTop;
							AlameInfo.wItemID = pAlarmData[sTemp].nIndex;
							PNLSetAlarmMentenanceInfo(pHandle, -1, &AlameInfo);
							
							if( partsData->nSelect != sTemp ){
								partsData->nSelect = sTemp;
								partsData->nChanged = 1;
								/* NSV62:ﾒｯｾｰｼﾞﾎﾞｯｸｽ表示するｲﾝﾃﾞｯｸｽをｾｯﾄ */
								if(iEvent==ALARMMESBOX){
									partsData->nMessageIndex = (nID-1);
								}
							}
							/* NSV62:ﾒｯｾｰｼﾞﾎﾞｯｸｽ表示要求なら表示する */
							else if(iEvent==ALARMMESBOX){
								DrawAlmMesBox( pHandle, (nID-1) );
							}
						} else {
							nCurPos = pAlarmData[sTemp].nIndex;
							if(nCheckType){		// 両方表示の時
								if(nCurPos >= MAX_ALARMSIZE){		// alarm
									nCurPos -= MAX_ALARMSIZE;
									ppadAlarm = pparData->pData[0];
								} else {							// event
									ppadAlarm = pparData->pData[1];
								}
							}
							nID =  ppadAlarm[nCurPos].wID+1;
							
							/// [NSV700M] ｱﾗｰﾑ選択行を保持する
							AlameInfo.nSelect = sTemp;
							AlameInfo.nTop = partsData->nTop;
							AlameInfo.wItemID = ppadAlarm[nCurPos].wID;
							PNLSetAlarmMentenanceInfo(pHandle, -1, &AlameInfo);
							
							if( partsData->nSelect != sTemp){
								partsData->nSelect = sTemp;
								partsData->nChanged = 1;
								/* NSV62:ﾒｯｾｰｼﾞﾎﾞｯｸｽ表示するｲﾝﾃﾞｯｸｽをｾｯﾄ */
								if(iEvent==ALARMMESBOX){
									partsData->nMessageIndex = (nID-1);
								}
							}
							/* NSV62:ﾒｯｾｰｼﾞﾎﾞｯｸｽ表示要求なら表示する */
							else if(iEvent==ALARMMESBOX){
								DrawAlmMesBox( pHandle, (nID-1) );
							}
						}
						//	書き込み実施
						if(partsData->nAlarmWrite){
							
							short sNum;
							sNum = nID;
							IPSSCnvIndirectBcdBin(pHandle, TYPE_ALARMID, CNVTYPE_BIN2BCD, &sNum);
							if ( IPSSDeviceWriteAddress(pHandle, &partsData->addrWrite, 
								(ULONG)sNum, partsData->numrWrite.wLocalNum) == -1 )
								break;
						}
						if( partsData->nMacroClick && partsData->dMacro[0][1].ulByteSize > 0 &&
							partsData->dMacro[0][1].pBuf){
							/* ｱﾗｰﾑ押下時のﾏｸﾛ */
							long lAdrCB,lAdrCW;
							WORD wNum;
							
							IPSSGetSystemAddress(pHandle,&lAdrCB,&lAdrCW);
							wNum = nID;
							IPSSCnvSWBcdBin(pHandle, TYPE_ALARM, CNVTYPE_BIN2BCD, &wNum);
							IPSSVsmSetCWWord(pHandle, lAdrCW + PANEL_SYSCW_ALARM_ID,wNum, 0);
							iRet = IPSSCallMacroProgram(pHandle,&partsData->dMacro[0][1],0,0,IPSS_MACRO_ALARM_SELECT,NULL);
							if(iRet != 0){
								*lRet = -1;
							}
						}
						/* todo 2. */
						if( partsData->pOption ){
							/* コンテンツ切換有無 */
							if( partsData->pOption->nUseContents ){
								ADDRESS_NUM addrContents	= {0};
								BOOL bRet = FALSE;
								/* アラーム連動情報取得 */
								bRet = IPSSGetContentsInfo4Alarm(pHandle, partsData->nPageJump ? &pparData->pItem[nID-1].wPage : NULL, NULL, &addrContents);
								/* コンテンツ切換実施 */
								if (bRet)
								{
									IPSSSetMemData(pHandle, &addrContents, &pparData->pItemV700[nID-1].wContents, 1, 0, CHECK_CHANNEL, false );
								}
							}
						}
						/// todo 3.[NSV700M] ﾗﾀﾞｰﾓﾆﾀ強化
						AlmEventPageJump(pHandle, iEvent, nSelectOption, nID);
						}
						break;
					case 4:
						break;
					case SC_MULTILINEUP: /* 上スクロール（複数行）*/
						if( bFromParts ){
							pScrollInfo = ( PIPPI_SCROLL_INFO )lParam;
							if( pScrollInfo->wType == 0 ){
								;
							}else if( pScrollInfo->wType == 1 ){
								wLine /= 2;
							}else{
								wLine = pScrollInfo->wValue;
							}															
						}else{
							if( partsData->nScrollValueCheck == 1 ){
								wLine /= 2;
							}else if( partsData->nScrollValueCheck == 2 ){
								wLine = partsData->nScrollRange;
							}
						}
						
						if ( 0 > partsData->nTop - wLine){
							if(  partsData->nTop == 0 )
								break;
							else
								partsData->nTop = 0;
						}else{
							partsData->nTop -= wLine;
						}
						partsData->nChanged = 1;
						IPSSReadAndDraw(pHandle);
						break;
					case SC_MULTILINEDOWN: /* 下スクロール（複数行）*/
						if( bFromParts ){
							pScrollInfo = ( PIPPI_SCROLL_INFO )lParam;
							if( pScrollInfo->wType == 0 ){
								;
							}else if( pScrollInfo->wType == 1 ){
								wLine /= 2;
							}else{
								wLine = pScrollInfo->wValue;
							}															
						}else{
							if( partsData->nScrollValueCheck == 1 ){
								wLine /= 2;
							}else if( partsData->nScrollValueCheck == 2 ){
								wLine = partsData->nScrollRange;
							}
						}
						
						if ( (short)partsData->wMaxLines <= (partsData->nTop + wLine) ){
							if ( (short)partsData->wMaxLines  == partsData->nTop)
								break;
							else
								partsData->nTop = (short)partsData->wMaxLines - 1;
						}else{
							//	書き込み実施
							partsData->nTop += wLine;
						}
						/* APT03-085(1):nTopがﾏｲﾅｽ値になる場合の対策追加 */
						if( partsData->nTop < 0 ){ partsData->nTop = 0; }
						partsData->nChanged = 1;
						//	書き込んだ結果を読みだす
						IPSSReadAndDraw(pHandle);
						break;
					case ICON_NEW: /* 新しい順アイコン */
						if( partsData->nSortOrder != SORT_NEW ){
							partsData->nSortOrder = SORT_NEW; 
							partsData->nChanged = 1;
							IPSSReadAndDraw(pHandle);
						}
						break;
					case ICON_OLD: /* 古い順アイコン */
						if( partsData->nSortOrder != SORT_OLD ){
							partsData->nSortOrder = SORT_OLD; 
							partsData->nChanged = 1;
							IPSSReadAndDraw(pHandle);
						}
						break;
					case ICON_HIGHP: /* 優先順位高い順アイコン */
						if( partsData->nSortOrder != SORT_HIGHP ){
							partsData->nSortOrder = SORT_HIGHP; 
							partsData->nChanged = 1;
							IPSSReadAndDraw(pHandle);
						}
						break;
					case ICON_LOWP: /* 優勢順位低い順アイコン */
						if( partsData->nSortOrder != SORT_LOWP ){
							partsData->nSortOrder = SORT_LOWP; 
							partsData->nChanged = 1;
							IPSSReadAndDraw(pHandle);
						}
						break;
					case ICON_MANY: /* 発生頻度高い順アイコン */
						if( partsData->nSortOrder != SORT_MANY ){
							partsData->nSortOrder = SORT_MANY; 
							partsData->nChanged = 1;
							IPSSReadAndDraw(pHandle);
						}
						break;
					case ICON_FEW: /* 発生順位低い順アイコン */
						if( partsData->nSortOrder != SORT_FEW ){
							partsData->nSortOrder = SORT_FEW; 
							partsData->nChanged = 1;
							IPSSReadAndDraw(pHandle);
						}
						break;
					case ICON_DEL: /* 削除アイコン */
						if(nAlarmNum <= 0){
							break;		// ｱﾗｰﾑが何も無いときはｲﾍﾞﾝﾄは無効
						}
						/* 個別に選択している場合 */
						if( partsData->nSelect >= 0 ){
							/* 表示最大行以上が選択されていたら削除しない 2000.11.15 */
							if ( partsData->nSelect >= partsData->wMaxLines ){
								break;
							}
							
							/* pItemがアラーム設定の各アドレスの情報を保持している           */
							/* pparData->pDataが履歴情報を保持している [0]=alarm, [1]=event  */
							/* アラーム設定情報のテーブル番号を履歴データのwIDに保持している */
							/* 発生中データ */
							if(IsAlmDispOccurrence( partsData ) || (IsAlmHistDispSameLine( partsData ))){ 
								if(pparData->pItem[pAlarmData[partsData->nSelect].nIndex].fTimeOff == 0  && !partsData->nDelOption3)
									break;		/* ONしているときは削除しない */
								if(pparData->pItem[pAlarmData[partsData->nSelect].nIndex].nConfirmed == 0  && !partsData->nDelOption2)
									break;	/* 未確認の時は削除しない */
								if(partsData->nDelOption4 && IPSSMsbYesNoID(pHandle, IDS_DO_DELETE) != 1 ) break;
								pparData->pItem[pAlarmData[partsData->nSelect].nIndex].nDeleted = 1;
								
								// APT02-080 表示中データを削除した情報を履歴データ保存する仕組みを追加 2002.10.22 T.Shimizu */
								pparData->pItem[pAlarmData[partsData->nSelect].nIndex].nConfirmed = 0;
								nCurPos = pAlarmData[partsData->nSelect].nIndex;
								/* アラームかイベントかを判断し、履歴データ情報を取得する */
								if( pparData->pItem[nCurPos].nClass==EVENT_CLASS_NO ){		/* イベントデータ */
									ppadAlarm = pparData->pData[1];
									if( pparData->wFlag & EVENT_DATA_RINGED ){
										nMaxData = pparData->nMaxAlarm[1]-1;
									} else {
										nMaxData = pparData->nHeadAlarm[1];
									}
								} else {											/* アラームデータ */
									ppadAlarm = pparData->pData[0];
									if( pparData->wFlag & ALARM_DATA_RINGED ){
										nMaxData = pparData->nMaxAlarm[0]-1;
									} else {
										nMaxData = pparData->nHeadAlarm[0];
									}
								}
								/* 履歴データを検索し、設定データのテーブル番号と一致するデータの削除フラグをONする */
								for(j=nMaxData;j>=0;j--){
									if(ppadAlarm[j].wID == nCurPos){
										ppadAlarm[j].nDelItem = 1;
									}
								}
								
								if ( IsAlmDispHistory( partsData ) ) {
									for( i = pparData->nHeadAlarm[nIndex]; i >= 0; i-- ){
										if(!CheckAlarmType(partsData,&pparData->pItem[ppadAlarm[i].wID],nIndex+1)) continue;
										if(ppadAlarm[i].nDeleted ==0 && (pAlarmData[partsData->nSelect].nIndex == ppadAlarm[i].wID)){
											ppadAlarm[i].nDeleted = 1;
										}
									}
								}
								
								pparData->wFlag |= ALARMS_CHANGED;		// 00.11.25 K.Konomi 変化フラグON
								partsData->nChanged = 1;
								/* $Lに更新した履歴データを保存する */
								IPSSSaveDataLog(pHandle,(ppadAlarm==pparData->pData[0])? SAVE_ALL_ALARM_FUNC:SAVE_ALL_EVENT_FUNC);
							}
							/* 履歴データ */
							else {
								/* NSV62:履歴ﾃﾞｰﾀの保存も可能にした */
								if(partsData->nDelOption4 && IPSSMsbYesNoID(pHandle, IDS_DO_DELETE) != 1 ){
									break;
								}
								nCurPos = pAlarmData[partsData->nSelect].nIndex;
								
								WORD wIDChk = 0;
								// CB/64 不具合修正 アラーム/イベント履歴・サマリ部品の
								//「選択中のアラームを削除」アイコンをタッチすると、
								// 以降タッチ操作を受け付けない ↓
								int nTmpPos = nCurPos;
								if(nCheckType){		// 両方表示の時
									if(nCurPos >= MAX_ALARMSIZE){		// alarm
										nTmpPos = nCurPos - MAX_ALARMSIZE;
										/* @todo 7. 2008.01.23 [NSV700M]*/
										ppadAlarm = pparData->pData[0];
									}
									/* @todo 7. 2008.01.23 [NSV700M]*/
									else {
										ppadAlarm = pparData->pData[1];
									}
								}
								wIDChk = ppadAlarm[nTmpPos].wID;
								// CB/64 不具合修正 アラーム/イベント履歴・サマリ部品の
								//「選択中のアラームを削除」アイコンをタッチすると、
								// 以降タッチ操作を受け付けない ↑
								
								iRet = DelAlarmData( pHandle, nCurPos );
								if( iRet < 1 ){
									break;
								}
								
								if ( IsAlmDispHistory( partsData ) ) {
									BOOL bAllDeleted = TRUE;
									if ( pparData->nHeadAlarm[nIndex] != -1 ) {
										for( i = 0; i<=pparData->nHeadAlarm[nIndex]; i++ ){
											if(!CheckAlarmType(partsData,&pparData->pItem[ppadAlarm[i].wID],nIndex+1)) continue;
											if ( ppadAlarm[i].wID == wIDChk ) {
												if( ppadAlarm[i].nDeleted == 0 ){
													bAllDeleted = FALSE;
													break;
												}
											}
										}
										if ( bAllDeleted ) {
											for( j=0; j<pparData->lItemNum; j++ ){
												if(!CheckAlarmType(partsData,&pparData->pItem[wIDChk],nIndex+1)) continue;
												if ( pparData->pItem[j].nClass == wIDChk ) {
													pparData->pItem[j].nDeleted = 1;
												}
											}
										}
									} else {
										for( j=0; j<pparData->lItemNum; j++ ){
											pparData->pItem[j].nDeleted = 1;
										}
									}
								}
							}
							partsData->nChanged = 1;
							IPSSReadAndDraw(pHandle);
						}
						/* 全選択している場合 */
						else if( partsData->nSelect == ALLSELECT ){
							if(partsData->nDelOption4 && IPSSMsbYesNoID(pHandle, IDS_DO_DELETE) != 1 ) break;
							if(IsAlmDispOccurrence( partsData ) || IsAlmHistDispSameLine( partsData ) ){
								for(i=0;i<pparData->lItemNum;i++){
									if(!CheckAlarmType(partsData,&pparData->pItem[i],BOTH_TYPE)) continue;
									if(pparData->pItem[i].fTimeOff == 0  && !partsData->nDelOption3)
										continue;	/* ONしているときは削除しない */
									if(pparData->pItem[i].nConfirmed == 0 && !partsData->nDelOption2)
										continue;	/* 未確認の時は削除しない */
									if(pparData->pItem[i].nDeleted == 0){
										pparData->pItem[i].nDeleted = 1;
										partsData->nChanged = 1;
									}
									
									/* APT02-080 表示中データを削除した情報を履歴データ保存する仕組みを追加 2002.10.22 T.Shimizu */
									/* V40DB_5357 pItemのｲﾝﾃﾞｯｸｽを[i]に修正 2003.03.28 */
									/* アラームかイベントかを判断し、履歴データ情報を取得する */
									if( pparData->pItem[i].nClass==EVENT_CLASS_NO ){		/* イベントデータ */
										ppadAlarm = pparData->pData[1];
										if( pparData->wFlag & EVENT_DATA_RINGED ){
											nMaxData = pparData->nMaxAlarm[1]-1;
										} else {
											nMaxData = pparData->nHeadAlarm[1];
										}
									} else {											/* アラームデータ */
										ppadAlarm = pparData->pData[0];
										if( pparData->wFlag & ALARM_DATA_RINGED ){
											nMaxData = pparData->nMaxAlarm[0]-1;
										} else {
											nMaxData = pparData->nHeadAlarm[0];
										}
									}
									/* 履歴データを検索し、設定データのテーブル番号と一致するデータの削除フラグをONする */
									for(j=nMaxData;j>=0;j--){
										if(ppadAlarm[j].wID == i){
											ppadAlarm[j].nDelItem = 1;
										}
									}
								}
								pparData->wFlag |= ALARMS_CHANGED;		// 00.12.13 K.Konomi 変化フラグON
								/* $Lに更新した履歴データを保存する */
								IPSSSaveDataLog(pHandle,(ppadAlarm==pparData->pData[0])? SAVE_ALL_ALARM_FUNC:SAVE_ALL_EVENT_FUNC);
							} 
							if ( !IsAlmDispOccurrence( partsData ) ) {
								/* NSV62:履歴データ表示で全選択している場合の削除処理 */
								/* アラームデータ削除 */
								if(partsData->nDispAlarmH || partsData->nDispAlarmM || partsData->nDispAlarmL){
									iRet = DelAlarmData( pHandle, -1 );
								}
								/* イベントデータ削除 */
								if(partsData->nDispEvent){
									iRet = DelAlarmData( pHandle, -2 );
								}
							}
							/* NSV62:何か変化したら全選択ﾌﾗｸﾞをｸﾘｱする */
							if( pparData->wFlag & (ALARMS_CHANGED|ALARMH_CHANGED|EVENTH_CHANGED) ){
								partsData->nSelect = ALLCANCEL;
								IPSSReadAndDraw(pHandle);
							}
						}
						break;
					case ICON_PRINT:
						break;
					case ICON_CONF: /* 確認アイコン */
						if(nAlarmNum <= 0)
							break;		// ｱﾗｰﾑが何も無いときはｲﾍﾞﾝﾄは無効
						if( partsData->nSelect >= 0 ){
							if(IsAlmDispOccurrence( partsData ) || IsAlmHistDispSameLine( partsData ) ){
								if(pparData->pItem[pAlarmData[partsData->nSelect].nIndex].nConfirmed == 0){
									pparData->pItem[pAlarmData[partsData->nSelect].nIndex].nConfirmed = 1;
									memcpy(&pparData->pItem[pAlarmData[partsData->nSelect].nIndex].fTimeConfirm,&ftNow,sizeof(time_t));
									pparData->wFlag |= ALARMS_CHANGED;		// 00.11.25 K.Konomi 変化フラグON
									partsData->nChanged = 1;
								}
								
								if ( IsAlmDispHistory( partsData ) ) {
									for( i = pparData->nHeadAlarm[nIndex]; i >= 0; i-- ){
										if(!CheckAlarmType(partsData,&pparData->pItem[ppadAlarm[i].wID],nIndex+1)) continue;
										if(ppadAlarm[i].nConfirmed ==0 && (pAlarmData[partsData->nSelect].nIndex == ppadAlarm[i].wID)){
											ppadAlarm[i].nConfirmed = 1;
											if(ppadAlarm == pparData->pData[1])
												pparData->wFlag |= EVENTH_CHANGED;		// 00.11.25 K.Konomi 変化フラグON
											else
												pparData->wFlag |= ALARMH_CHANGED;		// 00.11.25 K.Konomi 変化フラグON
											memcpy(&ppadAlarm[i].fTimeConfirm,&ftNow,sizeof(time_t));
										}
									}
									partsData->nChanged = 1;
								}
								
								partsData->nChanged = 1;
								IPSSReadAndDraw(pHandle);
							} else {
								nCurPos = pAlarmData[partsData->nSelect].nIndex;
								if(nCheckType){		// 両方表示の時
									if(nCurPos >= MAX_ALARMSIZE){		// alarm
										nCurPos -= MAX_ALARMSIZE;
										ppadAlarm = pparData->pData[0];
									} else {							// event
										ppadAlarm = pparData->pData[1];
									}
								}
								if(ppadAlarm[nCurPos].nConfirmed ==0){
									ppadAlarm[nCurPos].nConfirmed = 1;
									memcpy(&ppadAlarm[nCurPos].fTimeConfirm,&ftNow,sizeof(time_t));
									if(ppadAlarm == pparData->pData[1])
										pparData->wFlag |= EVENTH_CHANGED;		// 00.11.25 K.Konomi 変化フラグON
									else
										pparData->wFlag |= ALARMH_CHANGED;		// 00.11.25 K.Konomi 変化フラグON
									partsData->nChanged = 1;
									IPSSReadAndDraw(pHandle);
									IPSSSaveDataLog(pHandle,(ppadAlarm==pparData->pData[0])? SAVE_ALL_ALARM_FUNC:SAVE_ALL_EVENT_FUNC);
								}
								if ( IsSameLineDispNow(partsData) == 1 ) {
									int nConfirm = 1;
									for( i = pparData->nHeadAlarm[nIndex]; i >= 0; i-- ){
										if(!CheckAlarmType(partsData,&pparData->pItem[ppadAlarm[i].wID],nIndex+1)) continue;
										if(ppadAlarm[i].nConfirmed == 0){
											nConfirm = 0;
										}
									}
									if ( nConfirm == 1 ) {
										if(pparData->pItem[ppadAlarm[nCurPos].wID].nConfirmed == 0){
											pparData->pItem[ppadAlarm[nCurPos].wID].nConfirmed = 1;
											memcpy(&pparData->pItem[ppadAlarm[nCurPos].wID].fTimeConfirm,&ftNow,sizeof(time_t));
										}
									}
								}
							}
						} else if( partsData->nSelect == ALLSELECT ){
							if(IsAlmDispOccurrence( partsData )){
								for(i=0;i<pparData->lItemNum;i++){
									if(!CheckAlarmType(partsData,&pparData->pItem[i],BOTH_TYPE)) continue;
									if(pparData->pItem[i].nConfirmed == 0){
										memcpy(&pparData->pItem[i].fTimeConfirm,&ftNow,sizeof(time_t));
										pparData->pItem[i].nConfirmed = 1;
										partsData->nChanged = 1;
										pparData->wFlag |= ALARMS_CHANGED;		// 00.11.25 K.Konomi 変化フラグON
									}
								}
							} else {
								for( i = pparData->nHeadAlarm[nIndex]; i >= 0; i-- ){
									if(!CheckAlarmType(partsData,&pparData->pItem[ppadAlarm[i].wID],nIndex+1)) continue;
									if(ppadAlarm[i].nConfirmed == 0){
										memcpy(&ppadAlarm[i].fTimeConfirm,&ftNow,sizeof(time_t));
										ppadAlarm[i].nConfirmed = 1;
										partsData->nChanged = 1;
										if(ppadAlarm == pparData->pData[1])
											pparData->wFlag |= EVENTH_CHANGED;		// 00.11.25 K.Konomi 変化フラグON
										else
											pparData->wFlag |= ALARMH_CHANGED;		// 00.11.25 K.Konomi 変化フラグON
									}
								}
								if( pparData->wFlag & wCheckFlag){
									for( i = pparData->nMaxAlarm[nIndex]-1; i > pparData->nHeadAlarm[nIndex]; i-- ){
										if(!CheckAlarmType(partsData,&pparData->pItem[ppadAlarm[i].wID],nIndex+1)) continue;
										if(ppadAlarm[i].nConfirmed == 0){
											memcpy(&ppadAlarm[i].fTimeConfirm,&ftNow,sizeof(time_t));
											ppadAlarm[i].nConfirmed = 1;
											partsData->nChanged = 1;
											if(ppadAlarm == pparData->pData[1])
												pparData->wFlag |= EVENTH_CHANGED;		// 00.11.25 K.Konomi 変化フラグON
											else
												pparData->wFlag |= ALARMH_CHANGED;		// 00.11.25 K.Konomi 変化フラグON
										}
									}
								}
								IPSSSaveDataLog(pHandle,(ppadAlarm==pparData->pData[0])? SAVE_ALL_ALARM_FUNC:SAVE_ALL_EVENT_FUNC);
								if( (nIndex==1) && (wCheckType==BOTH_TYPE) ){		// 両方の時
									ppadAlarm = pparData->pData[0];
									for( i = pparData->nHeadAlarm[0]; i >= 0; i-- ){
										if(!CheckAlarmType(partsData,&pparData->pItem[ppadAlarm[i].wID],ALARM_TYPE)) continue;
										if(ppadAlarm[i].nConfirmed == 0){
											memcpy(&ppadAlarm[i].fTimeConfirm,&ftNow,sizeof(time_t));
											ppadAlarm[i].nConfirmed = 1;
											partsData->nChanged = 1;
											pparData->wFlag |= ALARMH_CHANGED;		// 00.11.25 K.Konomi 変化フラグON
										}
									}
									if( pparData->wFlag & ALARM_DATA_RINGED){
										for( i = pparData->nMaxAlarm[0]-1; i > pparData->nHeadAlarm[0]; i-- ){
											if(!CheckAlarmType(partsData,&pparData->pItem[ppadAlarm[i].wID],ALARM_TYPE)) continue;
											if(ppadAlarm[i].nConfirmed == 0){
												memcpy(&ppadAlarm[i].fTimeConfirm,&ftNow,sizeof(time_t));
												ppadAlarm[i].nConfirmed = 1;
												partsData->nChanged = 1;
												pparData->wFlag |= ALARMH_CHANGED;		// 00.11.25 K.Konomi 変化フラグON
											}
										}
									}
									IPSSSaveDataLog(pHandle,SAVE_ALL_ALARM_FUNC);
								}
							}
							IPSSReadAndDraw(pHandle);
						}
						break;
					case ICON_SELECT: /* 選択アイコン */
						/* APT20-444 全確認の場合もｱﾗｰﾑが無い時は無効とする 2002.03.11 T.Shimizu */
						if(nAlarmNum <= 0){
							break;
						}
						partsData->nSelect = ALLSELECT;
						if(IsAlmDispOccurrence( partsData ) || (IsAlmHistDispSameLine( partsData ))){
							for(i=0;i<pparData->lItemNum;i++){
								if(!CheckAlarmType(partsData,&pparData->pItem[i],BOTH_TYPE)) continue;
								if(pparData->pItem[i].nConfirmed ==0){
									pparData->pItem[i].nConfirmed = 1;
									pparData->wFlag |= ALARMS_CHANGED;		// 00.11.25 K.Konomi 変化フラグON
									memcpy(&pparData->pItem[i].fTimeConfirm,&ftNow,sizeof(time_t));
								}
							}
							
							if ( IsAlmDispHistory( partsData ) ) {
								for( i = pparData->nHeadAlarm[nIndex]; i >= 0; i-- ){
									if(!CheckAlarmType(partsData,&pparData->pItem[ppadAlarm[i].wID],nIndex+1)) continue;
									if(ppadAlarm[i].nConfirmed ==0){
										ppadAlarm[i].nConfirmed = 1;
										if(ppadAlarm == pparData->pData[1])
											pparData->wFlag |= EVENTH_CHANGED;		// 00.11.25 K.Konomi 変化フラグON
										else
											pparData->wFlag |= ALARMH_CHANGED;		// 00.11.25 K.Konomi 変化フラグON
										memcpy(&ppadAlarm[i].fTimeConfirm,&ftNow,sizeof(time_t));
									}
								}
							}
						} else {
							if ( IsSameLineDispNow(partsData) == 1) {
								for(i=0;i<pparData->lItemNum;i++){
									if(!CheckAlarmType(partsData,&pparData->pItem[i],BOTH_TYPE)) continue;
									if(pparData->pItem[i].nConfirmed ==0){
										pparData->pItem[i].nConfirmed = 1;
										pparData->wFlag |= ALARMS_CHANGED;		// 00.11.25 K.Konomi 変化フラグON
										memcpy(&pparData->pItem[i].fTimeConfirm,&ftNow,sizeof(time_t));
									}
								}
							}
							for( i = pparData->nHeadAlarm[nIndex]; i >= 0; i-- ){
								if(!CheckAlarmType(partsData,&pparData->pItem[ppadAlarm[i].wID],nIndex+1)) continue;
								if(ppadAlarm[i].nConfirmed ==0){
									ppadAlarm[i].nConfirmed = 1;
									if(ppadAlarm == pparData->pData[1])
										pparData->wFlag |= EVENTH_CHANGED;		// 00.11.25 K.Konomi 変化フラグON
									else
										pparData->wFlag |= ALARMH_CHANGED;		// 00.11.25 K.Konomi 変化フラグON
									memcpy(&ppadAlarm[i].fTimeConfirm,&ftNow,sizeof(time_t));
								}
							}
							if( pparData->wFlag & wCheckFlag){
								for( i = pparData->nMaxAlarm[nIndex]-1; i > pparData->nHeadAlarm[nIndex]; i-- ){
									if(!CheckAlarmType(partsData,&pparData->pItem[ppadAlarm[i].wID],nIndex+1)) continue;
									if(ppadAlarm[i].nConfirmed ==0){
										ppadAlarm[i].nConfirmed = 1;
										if(ppadAlarm == pparData->pData[1])
											pparData->wFlag |= EVENTH_CHANGED;		// 00.11.25 K.Konomi 変化フラグON
										else
											pparData->wFlag |= ALARMH_CHANGED;		// 00.11.25 K.Konomi 変化フラグON
										memcpy(&ppadAlarm[i].fTimeConfirm,&ftNow,sizeof(time_t));
									}
								}
							}
							IPSSSaveDataLog(pHandle,(ppadAlarm==pparData->pData[0])? SAVE_ALL_ALARM_FUNC:SAVE_ALL_EVENT_FUNC);
							if( (nIndex==1) && (wCheckType==BOTH_TYPE) ){		// 両方の時
								ppadAlarm = pparData->pData[0];
								for( i = pparData->nHeadAlarm[0]; i >= 0; i-- ){
									if(!CheckAlarmType(partsData,&pparData->pItem[ppadAlarm[i].wID],ALARM_TYPE)) continue;
									if(ppadAlarm[i].nConfirmed == 0){
										memcpy(&ppadAlarm[i].fTimeConfirm,&ftNow,sizeof(time_t));
										pparData->wFlag |= ALARMH_CHANGED;		// 00.11.25 K.Konomi 変化フラグON
										ppadAlarm[i].nConfirmed = 1;
										partsData->nChanged = 1;
									}
								}
								if( pparData->wFlag & ALARM_DATA_RINGED){
									for( i = pparData->nMaxAlarm[0]-1; i > pparData->nHeadAlarm[0]; i-- ){
										if(!CheckAlarmType(partsData,&pparData->pItem[ppadAlarm[i].wID],ALARM_TYPE)) continue;
										if(ppadAlarm[i].nConfirmed == 0){
											memcpy(&ppadAlarm[i].fTimeConfirm,&ftNow,sizeof(time_t));
											pparData->wFlag |= ALARMH_CHANGED;		// 00.11.25 K.Konomi 変化フラグON
											ppadAlarm[i].nConfirmed = 1;
											partsData->nChanged = 1;
										}
									}
								}
								IPSSSaveDataLog(pHandle,SAVE_ALL_ALARM_FUNC);
							}
						}
						partsData->nChanged = 1;
						IPSSReadAndDraw(pHandle);
						break;
					case ICON_CANCEL: /* 選択解除アイコン */
						bFlag = FALSE;
						if(IsAlmDispOccurrence( partsData ) || IsAlmHistDispSameLine( partsData ) ){
							for(i=0;i<pparData->lItemNum;i++){
								if(!CheckAlarmType(partsData,&pparData->pItem[i],BOTH_TYPE)) continue;
								if( pparData->pItem[i].nConfirmed ){
									bFlag = TRUE;
									break;
								}
							}
						}
						if ( !IsAlmDispOccurrence( partsData ) ) {
							if ( IsAlmHistDispSameLine( partsData ) ) {
								for(i=0;i<pparData->lItemNum;i++){
									if(!CheckAlarmType(partsData,&pparData->pItem[i],BOTH_TYPE)) continue;
									if( pparData->pItem[i].nConfirmed ){
										bFlag = TRUE;
										break;
									}
								}
							}
							for( i = pparData->nHeadAlarm[nIndex]; i >= 0; i-- ){
								if(!CheckAlarmType(partsData,&pparData->pItem[ppadAlarm[i].wID],nIndex+1)) continue;
								if( ppadAlarm[i].nConfirmed ){
									bFlag = TRUE;
									break;
								}
							}
							if( !bFlag && (pparData->wFlag & wCheckFlag)){
								for( i = pparData->nMaxAlarm[nIndex]-1; i > pparData->nHeadAlarm[nIndex]; i-- ){
									if(!CheckAlarmType(partsData,&pparData->pItem[ppadAlarm[i].wID],nIndex+1)) continue;
									if( ppadAlarm[i].nConfirmed ){
										bFlag = TRUE;
										break;
									}
								}
							}
							if( !bFlag && (nIndex==1) && (wCheckType==BOTH_TYPE) ){	// 両方の時
								ppadAlarm = pparData->pData[0];
								for( i = pparData->nHeadAlarm[0]; i >= 0; i-- ){
									if(!CheckAlarmType(partsData,&pparData->pItem[ppadAlarm[i].wID],ALARM_TYPE)) continue;
									if( ppadAlarm[i].nConfirmed ){
										bFlag = TRUE;
										break;
									}
								}
								if( !bFlag && (pparData->wFlag & ALARM_DATA_RINGED)){
									for( i = pparData->nMaxAlarm[0]-1; i > pparData->nHeadAlarm[0]; i-- ){
										if(!CheckAlarmType(partsData,&pparData->pItem[ppadAlarm[i].wID],ALARM_TYPE)) continue;
										if( ppadAlarm[i].nConfirmed ){
											bFlag = TRUE;
											break;
										}
									}
								}
							}
						}
						if( bFlag == FALSE ) {
							// todo . [NSV700]ALARM_SORT用領域を開放漏れ追加
							IPSS_MEM_FREE(pAlarmData);
							return TRUE;
						}
						if(partsData->nDelOption5 && IPSSMsbYesNoID(pHandle, IDS_DO_DELETE2) != 1 ) break;
						partsData->nSelect = ALLCANCEL;		// 00.10.21 K.Konomi Yesの後にセット
						if( IsAlmDispOccurrence( partsData ) || IsAlmHistDispSameLine( partsData ) ){
							for(i=0;i<pparData->lItemNum;i++){
								if(!CheckAlarmType(partsData,&pparData->pItem[i],BOTH_TYPE)) continue;
								pparData->pItem[i].nConfirmed = 0;
								pparData->wFlag |= ALARMS_CHANGED;		// 00.11.25 K.Konomi 変化フラグON
								memset(&pparData->pItem[i].fTimeConfirm,0,sizeof(time_t));
							}
						} 
						
						if ( !IsAlmDispOccurrence( partsData ) ) {
							for( i = pparData->nHeadAlarm[nIndex]; i >= 0; i-- ){
								if(!CheckAlarmType(partsData,&pparData->pItem[ppadAlarm[i].wID],nIndex+1)) continue;
								ppadAlarm[i].nConfirmed = 0;
								if(ppadAlarm == pparData->pData[1])
									pparData->wFlag |= EVENTH_CHANGED;		// 00.11.25 K.Konomi 変化フラグON
								else
									pparData->wFlag |= ALARMH_CHANGED;		// 00.11.25 K.Konomi 変化フラグON
								memset(&ppadAlarm[i].fTimeConfirm,0,sizeof(time_t));
							}
							if( pparData->wFlag & wCheckFlag){
								for( i = pparData->nMaxAlarm[nIndex]-1; i > pparData->nHeadAlarm[nIndex]; i-- ){
									if(!CheckAlarmType(partsData,&pparData->pItem[ppadAlarm[i].wID],nIndex+1)) continue;
									ppadAlarm[i].nConfirmed = 0;
									if(ppadAlarm == pparData->pData[1])
										pparData->wFlag |= EVENTH_CHANGED;		// 00.11.25 K.Konomi 変化フラグON
									else
										pparData->wFlag |= ALARMH_CHANGED;		// 00.11.25 K.Konomi 変化フラグON
									memset(&ppadAlarm[i].fTimeConfirm,0,sizeof(time_t));
								}
							}
							IPSSSaveDataLog(pHandle,(ppadAlarm==pparData->pData[0])? SAVE_ALL_ALARM_FUNC:SAVE_ALL_EVENT_FUNC);
							if( (nIndex==1) && (wCheckType==BOTH_TYPE) ){		// 両方の時
								ppadAlarm = pparData->pData[0];
								for( i = pparData->nHeadAlarm[0]; i >= 0; i-- ){
									if(!CheckAlarmType(partsData,&pparData->pItem[ppadAlarm[i].wID],ALARM_TYPE)) continue;
									ppadAlarm[i].nConfirmed = 0;
									pparData->wFlag |= ALARMH_CHANGED;		// 00.11.25 K.Konomi 変化フラグON
									memset(&ppadAlarm[i].fTimeConfirm,0,sizeof(time_t));
								}
								if( pparData->wFlag & ALARM_DATA_RINGED){
									for( i = pparData->nMaxAlarm[0]-1; i > pparData->nHeadAlarm[0]; i-- ){
										if(!CheckAlarmType(partsData,&pparData->pItem[ppadAlarm[i].wID],ALARM_TYPE)) continue;
										ppadAlarm[i].nConfirmed = 0;
										pparData->wFlag |= ALARMH_CHANGED;		// 00.11.25 K.Konomi 変化フラグON
										memset(&ppadAlarm[i].fTimeConfirm,0,sizeof(time_t));
									}
								}
								IPSSSaveDataLog(pHandle,SAVE_ALL_ALARM_FUNC);
							}
						}
						partsData->nChanged = 1;
						IPSSReadAndDraw(pHandle);
						break;
					case ICON_SELECTTYPE:		// 2000.2.10
						if(!SelectAlarmDispType(pHandle,partsData,&rIcon)){
							partsData->nChanged = 1;
							IPSSReadAndDraw(pHandle);
						}else{
							if( bFromParts ){
								*lRet = -1;
							}
						}
						break;
					case ALARM_HOME:	/* HOME */
						partsData->nTop			= 0;
						partsData->nSelect		= 0;
						partsData->nChanged		= 1;
						IPSSReadAndDraw( pHandle );
						break;
					case ALARM_END:		/* END */
						partsData->nTop			= partsData->wMaxLines - 1;
						partsData->nSelect		= partsData->wMaxLines - 1;
						partsData->nChanged		= 1;
						IPSSReadAndDraw( pHandle );
						break;
					default :
						break;
				}
				/* todo 2. ALARMLINE,ALARMMESBOXは個別のイベント処理内で実施している */
				if( iEvent != ALARMLINE && iEvent != ALARMMESBOX ){
					if( partsData->pOption && partsData->pOption->nUseContents ){
						ADDRESS_NUM addrContents = {0};
						BOOL bRet = FALSE;
						WORD wAlarmContents = 0;					
						if( partsData->nSelect != ALLSELECT && partsData->nSelect != ALLCANCEL ){
							// todo 8. ソートしているのにデータをソートしていないため不正アクセスしていた
							nAlarmNum = GetSummaryArray( pHandle, pAlarmData, nAlarmNum, partsData->nSortOrder ,nIndex );
							
							/* 現在の画面のコンテンツ機能のアラーム連動情報取得 */
							bRet = IPSSGetContentsInfo4Alarm(pHandle, NULL, &wAlarmContents, &addrContents);
							if (bRet)
							{
								sTemp = partsData->nTop + partsData->nSelect;
								
								/* 範囲外 */
								if( sTemp + 1 >= nAlarmNum ){
									IPSSSetMemData(pHandle, &addrContents, &wAlarmContents, 1, 0, CHECK_CHANNEL, false );
								}
								/* 選択中のアラーム／イベントに関連付けられたコンテンツに切り換える */
								else {
									/* @todo 6. 2008.01.23 [NSV700M]*/
									if( IsAlmDispOccurrence( partsData )	||			/*発生中表示*/
										( IsAlmHistDispSameLine( partsData ) )	/*履歴で発生頻度順でまとめ表示あり*/
										) {
										nID = pAlarmData[sTemp].nIndex;
									}else {
										nCurPos = pAlarmData[sTemp].nIndex;
										
										if (nCheckType) {		// 両方表示の時
											if (nCurPos >= MAX_ALARMSIZE) {		// alarm
												nCurPos -= MAX_ALARMSIZE;
												ppadAlarm = pparData->pData[0];
											}
											else {							// event
												ppadAlarm = pparData->pData[1];
											}
										}
										nID =  ppadAlarm[nCurPos].wID + 1;
									}
									
									IPSSSetMemData(pHandle, &addrContents, &pparData->pItemV700[nID].wContents, 1, 0, CHECK_CHANNEL, false );
								}
							}
						}
					}
				}
				// todo 1. [NSV6]ALARM_SORT用領域を開放する
				IPSS_MEM_FREE(pAlarmData);
				break;
				
			case IPPI_EVENT_HOT_KEY:
				break;
		}
	}
	
	if( bFromParts && *lRet == 0 ){
		*lRet = 1;
	}
	
	return TRUE;
}

BOOL ALH_IPPIOnEvent(
					 void* pHandle,	//(i)部品ハンドル
					 int wParam,		//(i)メッセージ番号
					 void* lParam,	//(i)メッセージのパラメータ格納エリア
					 void* pResult)	//(o)結果格納エリア
{
	BOOL bFlag = 0;
	
	switch( wParam ){
	case IPPI_EVENT_MOUSE_ON:
	case IPPI_EVENT_MOUSE_OFF:
	case IPPI_EVENT_HOT_KEY:
	case IPPI_EVENT_PRECHECK:
	case IPPI_EVENT_SENDCMD:		// Ver3
		bFlag = EventParts( pHandle, wParam, lParam, pResult );
		break;
	default:
		bFlag = TRUE;
		break;
	}
	
	return bFlag;
}
