// ============================================================================
// @(h) AlmEventUtil.cpp
//
//		AlmEventPageJump			: 画面切換時処理


//	
//	アラーム・イベントサマリ履歴部品のイベント処理関数群
//	

#include "partscommoninclude.h"
#include "StructAlmHist.h"
#include "RCDLLH.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#define SCR_SYS_LADDERMONITOR			4036	/*ﾗﾀﾞｰﾓﾆﾀ画面番号*/

/**
* アラーム履歴部品の画面切換処理を行う
* @param	void	*pHandle \n
*					I: 部品ハンドルのポインタ\n
* @param	int		iEvent\n
*					処理ｲﾍﾞﾝﾄ	ALARMLINE または ALARMMESBOX \n
* @param	SHORT	nSelectOption\n
*					ﾏﾙﾄﾌｧﾝｸｼｮﾝからのｲﾍﾞﾝﾄﾌﾗｸﾞ	0:ﾏﾙﾄﾌｧﾝｸｼｮﾝ以外,　1:ﾏﾙﾄﾌｧﾝｸｼｮﾝ
* @param	SHORT	nID\n
*					選択されているｱﾗｰﾑ/ｲﾍﾞﾝﾄID
*
* @return	int		実行結果\n
*					0 : 切換なし \n
*					1 : 画面切換実行 \n
*
* @note		NSV700M　ﾗﾀﾞｰﾓﾆﾀ強化用に新規作成
*/
SHORT AlmEventPageJump(
						void	*pHandle,	//(i)部品ハンドル
						int		iEvent,
						SHORT	nSelectOption,
						SHORT	nID
						)
{
	SHORT				nRet = 0;
	PPANEL_ALMHIST_RUN	partsData = NULL;
	PPANEL_ALARM_RUN	pparData = NULL;

	/*引数ﾁｪｯｸ*/
	if (NULL == pHandle) {
		return(0);
	}
	/*部品ﾃﾞｰﾀ取得*/
	partsData = (PPANEL_ALMHIST_RUN)IPSSGetMyData(pHandle);
	pparData = (PPANEL_ALARM_RUN)IPSSGetAlarmData(pHandle);
	/*設定ﾁｪｯｸ*/
	if (partsData->nPageJump && (iEvent==ALARMLINE) && !nSelectOption) {
		//確認ﾒｯｾｰｼﾞﾌﾗｸﾞがON時、確認ﾒｯｾｰｼﾞを表示し、画面切換かﾗﾀﾞｰﾓﾆﾀｰ切換か選択させる
		if (IPSSGetLdrMonChange(pHandle)) {
			//Ver700以前
			int		nChangePage = -1;
			int		ret=0;
			_TCHAR	szTitle[STRING_MAX_CHAR] = {0};
			_TCHAR	szText[STRING_MAX_CHAR] = {0};
			/*確認ﾒｯｾｰｼﾞ画面ﾀｲﾄﾙ("NS")取得*/
			IPSSLoadString(pHandle, IDS_SCRLDRCHG_CONFIRM_TITLE, szTitle);
			/*確認ﾒｯｾｰｼﾞ("ﾗﾀﾞｰﾓﾆﾀを起動しますか？\nｱﾗｰﾑ/ｲﾍﾞﾝﾄに設定した画面を表示しますか？")取得*/
			IPSSLoadString(pHandle, IDS_SCRCHG_CONFIRM_LDRSCR, szText);
			/*確認ﾒｯｾｰｼﾞ表示*/
			ret = IPSSMessageBox(pHandle, szText, szTitle, MB_ICONQUESTION | MB_LDRSCRCANCEL);
			switch (ret) {
			case IDLDRMON:		/*ﾗﾀﾞｰﾓﾆﾀ起動*/
				nChangePage = SCR_SYS_LADDERMONITOR;
				break;
			case IDSCREEN:		/*画面切換*/
				nChangePage = pparData->pItem[nID - 1].wPage;
				break;
			case IDCANCEL:
				break;
			}
			if (nChangePage >= 0) {
				/*画面切換実行*/
				IPSSPnlCommandButton(pHandle, 0, (int)nChangePage);
				if (IPSSIsPopupPage(pHandle, nChangePage) > 0) {
					IPSSReadAndDraw(pHandle);		/* popup なら描画する */
				}
				/*戻り値設定*/
				nRet = 1;
			}
		}
		else {
			//Ver700以降
			IPSSPnlCommandButton(pHandle, 0, (int)pparData->pItem[nID - 1].wPage);
			if (IPSSIsPopupPage(pHandle, pparData->pItem[nID - 1].wPage) > 0) {
				IPSSReadAndDraw(pHandle);		/* popup なら描画する */
			}
			/*戻り値設定*/
			nRet = 1;
		}
	}
	else {
		//確認ﾒｯｾｰｼﾞﾌﾗｸﾞがON時、確認ﾒｯｾｰｼﾞを表示し、画面切換かﾗﾀﾞｰﾓﾆﾀｰ切換か選択させる
		if ((0 != IPSSGetLdrMonChange(pHandle)) && (iEvent==ALARMLINE) && !nSelectOption) {
			//確認ﾒｯｾｰｼﾞﾌﾗｸﾞがON時
			int		ret = 0;
			_TCHAR	szTitle[STRING_MAX_CHAR] = {0};
			_TCHAR	szText[STRING_MAX_CHAR] = {0};
			/*確認ﾒｯｾｰｼﾞ画面ﾀｲﾄﾙ("NS")取得*/
			IPSSLoadString(pHandle, IDS_SCRLDRCHG_CONFIRM_TITLE, szTitle);
			/*確認ﾒｯｾｰｼﾞ("ﾗﾀﾞｰﾓﾆﾀを起動しますか？")取得*/
			IPSSLoadString(pHandle, IDS_SCRCHG_CONFIRM_LDR, szText);
			/*確認ﾒｯｾｰｼﾞ表示*/
			ret = IPSSMessageBox(pHandle, szText, szTitle, (MB_ICONQUESTION | MB_OKCANCEL));
			switch (ret) {
			case IDOK:		/// ﾗﾀﾞｰﾓﾆﾀ起動にする
				IPSSPnlCommandButton(pHandle, 0, (int)SCR_SYS_LADDERMONITOR);
				/*戻り値設定*/
				nRet = 1;
				break;
			case IDCANCEL:
				break;
			}
		}
		else {
			//確認ﾒｯｾｰｼﾞﾌﾗｸﾞがON時
			//	書き込んだ結果を読みだす
			IPSSReadAndDraw(pHandle);
		}
	}

	return(nRet);
}

/**
 アラーム未選択時のコンテンツをセットする。

 @param	pHandle <BR>
					I: 部品ハンドルのポインタ<BR>
 @param	partsData<BR>
					I: アラーム履歴部品情報<BR>

 @return	void
 @note		[NSV823B] 新規作成
*/
void SetUnSelectContents( void* pHandle, PPANEL_ALMHIST_RUN partsData )
{
	ADDRESS_NUM addrContents = {0};
	WORD wAlarmContents = 0;
	if( IsAlarmHistUseContents( partsData ) ){
		if( FALSE != IPSSGetContentsInfo4Alarm( pHandle, NULL, &wAlarmContents, &addrContents ) ){
			IPSSSetMemData(pHandle, &addrContents, &wAlarmContents, 1, 0,  CHECK_CHANNEL, false );
		}
	}
}


/**
  現在選択されているｱﾗｰﾑ/ｲﾍﾞﾝﾄIDを返す関数です \n
  
  @param	void			*pHandle	I:部品ハンドル
  @param	PALARM_SORT		pAlarmData	I:表示するアラーム／イベント情報のポインタ
  @param	int				nAlarmNum	I:表示するアラーム／イベント数
  
  @return	short				0 <=	: 選択されているｱﾗｰﾑ/ｲﾍﾞﾝﾄID
 											エラー時は「-1」を返す
  @see  DrawAlarmParts() \n
  @note 2007.10.20	[NSV700M]ﾗﾀﾞｰﾓﾆﾀｰ起動改善 新規作成 \n
  
  @todo 1. 2008.01.23 [NSV700M]履歴で頻度順・まとめ表示の場合、選択されたｱﾗｰﾑ情報が保持されない件に対応
  @todo 2. 2008.01.29 [NSV700M]履歴でｲﾍﾞﾝﾄのみ表示の場合、ｶｰｿﾙ位置のﾃﾞｰﾀが不正となる件に対応
  @todo 3. 2010.05.21 [NSV823B]アラーム総数よりカーソル選択位置が大きい場合にはエラーとする
  
@note	※必読 この関数を使うと使用箇所によってはロックする可能性あり(todo 3で対応はしている)
  		この関数を使用する場合は配列番号に使用しているpMem->nSelectやnCurPosの値をチェックし確認すること！
 
*/
short GetSelectedID(void* pHandle, PALARM_SORT pAlarmData, int nAlarmNum)
{
	short				nID = 0,
						nCheckType = 0;
	short				nIndex = 0;			/*todo 2. 2008.01.29 [NSV700M]*/
	PPANEL_ALMHIST_RUN	pMem = NULL;

	//引数チェック
	if (!pHandle || !pAlarmData) {
		goto END_GetSelectedID;
	}
	//部品情報取得
	pMem = (PPANEL_ALMHIST_RUN)IPSSGetMyData(pHandle);
	if (!pMem) {
		goto END_GetSelectedID;
	}
	/*todo 2. 2008.01.29 [NSV700M]*/
	if (pMem->nDispEvent) {
		nIndex = 1;
	}
	else {
		nIndex = 0;
	}
	
	//履歴データ種別確認
	if ( IsAlmDispHistory( pMem ) && pMem->nDispEvent &&
		(pMem->nDispAlarmH || pMem->nDispAlarmM || pMem->nDispAlarmL)
		) {
		nCheckType = BOTH_TYPE;
	}
	else {
		nCheckType = 0;
	}
	
	// todo 3. アラーム総数より選択位置が多い場合は、カーソルが消えるのを防ぐために選択位置を先頭に戻す
	if( pMem->nSelect > nAlarmNum ){
		pMem->nSelect = 0;
		return 0;
	}
	
	if( IsAlmDispOccurrence( pMem ) || IsAlmHistDispSameLine( pMem ) ) { 
		//発生中データもしくは、履歴まとめ表示
		nID = pAlarmData[pMem->nSelect].nIndex;
		
	}else {
		PPANEL_ALARM_RUN	ppnlAlmRun = (PPANEL_ALARM_RUN)IPSSGetAlarmData(pHandle);
		/*todo 2. 2008.01.29 [NSV700M]*/
		PPANEL_ALARM_DATA	ppnlAlmData = ppnlAlmRun->pData[nIndex];
		/*todo 1. 2008.01.23 [NSV700M]*/
		//履歴データ
		int nCurPos = pAlarmData[pMem->nSelect].nIndex;
		if (nCheckType) {		// 両方表示の時
			if (nCurPos >= MAX_ALARMSIZE) {		// alarm
				nCurPos -= MAX_ALARMSIZE;
				ppnlAlmData = ppnlAlmRun->pData[0];
			} else {							// event
				ppnlAlmData = ppnlAlmRun->pData[1];
			}
		}
//	printf("GetSelectedID pAlarmData[pMem->nSelect].nIndex( %d ) nCurPos( %d )nAlarmNum( %d )\n",pAlarmData[pMem->nSelect].nIndex,nCurPos,nAlarmNum);
		nID = ppnlAlmData[nCurPos].wID;
	}

END_GetSelectedID:;
//	printf("GetSelectedID nID( %d )\n",nID);
	return(nID);
}

/**
 * 現在選択されているｱﾗｰﾑ/ｲﾍﾞﾝﾄの情報を表示状態によって更新する関数です \n
 * @param	void				*pHandle	I:部品ハンドル
 * @param	int					wParam		I:IPPIイベント種別
 * @param	PALARM_SORT			pAlarmData	I:表示するアラーム／イベント情報のポインタ
 * @param	int					nAlarmNum	I:表示するアラーム／イベント数
 * @param	short				nLines		I:データ表示可能行数
 * @return	なし
 * @see  DrawAlarmParts() \n
 * @note 2007.10.26	[NSV700M]ﾗﾀﾞｰﾓﾆﾀｰ起動改善 新規作成 \n
 * @todo 1. 2008.01.22	[NSV700M]ﾗﾀﾞｰﾓﾆﾀｰ強化 ﾎﾟｯﾌﾟｱｯﾌﾟにおいてInitPartsではｶﾚﾝﾄ画面番号が取れないため、
 *									InitPartsでﾌﾗｸﾞをONし、最初の部品描画時にﾌﾗｸﾞONならｱﾗｰﾑ情報に沿って
 *									描画するようにする
 * @todo 2. 2008.03.19	[NSV700M]ﾒｯｾｰｼﾞﾎﾞｯｸｽを閉じた時に選んだｱﾗｰﾑが変わってしまう件に対応
 * @todo 3. 2008.03.25	[NSV700M]ｼｰﾄのｱﾗｰﾑ選択時には検索に行かないようにする
 * @todo 4. 2008.04.24	[NSV700M]複数ﾎﾟｯﾌﾟｱｯﾌﾟ表示の場合、選択していない方でｱﾄﾞﾚｽ検索してしまう件対応
 *
*/
short UpdateAlarmMaintenanceInfo(void* pHandle, int wParam, PALARM_SORT pAlarmData, int nAlarmNum, short nLines)
{
	short					nReturn = 0;
	PPANEL_ALMHIST_RUN		pMem = NULL;	//ｱﾗｰﾑ部品構造体へのﾎﾟｲﾝﾀ
	ALARM_MAINTE_INFO		stAlmInfo = {0};
	//引数ﾁｪｯｸ
	if (NULL == pHandle) {
		nReturn = -1;
		goto END_UpdateAlarmMaintenanceInfo;
	}
	//ｱﾗｰﾑ部品構造体へのﾎﾟｲﾝﾀ取得
	pMem = (PPANEL_ALMHIST_RUN)IPSSGetMyData(pHandle);
	if (NULL == pMem) {
		nReturn = -1;
		goto END_UpdateAlarmMaintenanceInfo;
	}
	/*
	// -----------------------------------------------------------------
	// NSV700M:選択状態により、選択ｱﾗｰﾑ情報を更新する
	// -----------------------------------------------------------------
	*/
	if (0 >= nAlarmNum) {
		//表示するデータなしの場合、先頭行、選択行をクリアする
		if (pMem->nTop) {
			pMem->nTop = 0;
		}
		if (pMem->nSelect) {
			pMem->nSelect = ALLCANCEL;
		}
		//選択アラーム情報取得
		memset(&stAlmInfo, '\0', sizeof(ALARM_MAINTE_INFO));
		short	nRc = PNLGetAlarmMentenanceInfo(pHandle, -1, &stAlmInfo);
		//取得成功、すなわち、自分が保存したアラーム情報の場合
		if (0 == nRc) {
			//選択アラーム情報クリア
			IPSSResetAlarmMentenanceInfo(pHandle);
			//表示中のアラーム/イベントサマリ・履歴部品に選択アラーム情報設定コマンド送信
			IPSSSetAlarmInfoAllAlmHist(pHandle);
		}
		/*todo 4. 2008.04.24*/
		/*部品再描画時、ﾌﾗｸﾞを落とさないとﾒｯｾｰｼﾞﾎﾞｯｸｽを閉じた時の再描画でｱﾗｰﾑ情報を書き換えてしまう*/
		/// 2009/06/04 表示するデータがない場合、フラグを落とすタイミングがなくなるので以下条件不要
//		if (IPPI_REFRESH_DRAW == wParam) {
			if (pMem->nInitializeParts) {
				pMem->nInitializeParts = 0;
			}
//		}
	}
	else {
		/* 選択中の行が見えなくなる場合は位置を変更する */
		if(pMem->nSelect != ALLSELECT){
			if(pMem->nSelect < pMem->nTop){
				pMem->nSelect = pMem->nTop;
			}else if(pMem->nSelect > pMem->nTop+nLines-1){
				pMem->nSelect = pMem->nTop+nLines-1;
			}
		}
		//********************************************************************
		//値変化による部品再描画要求の場合に、選択アラーム情報と現在の
		//選択アラームをつき合わせ、違っていたら更新する
		//********************************************************************
		short	nID = 0;
		short	nRc = 0;
		//値変化による再描画
		/// 2009/06/03 枠優先描画時、初回CHANGEDでくるのでその場合、ELSE条件の処理をさせる
		if (IPPI_REFRESH_CHANGED == wParam && (0 == pMem->nInitializeParts)) {
			//選択アラーム情報取得
			memset(&stAlmInfo, '\0', sizeof(ALARM_MAINTE_INFO));
			nRc = PNLGetAlarmMentenanceInfo(pHandle, -1, &stAlmInfo);
			//********************************************************************
			//選択アラーム情報が、自部品のもの(戻り値0)、または初期化状態(戻り値-2)の場合のみ更新
			//********************************************************************
			if ((0 == nRc) || (-2 == nRc)) {
				if (pMem->nAlarmType != 2) {
					//選択状態とｱﾗｰﾑ数ﾁｪｯｸ
					if (nAlarmNum < (pMem->nSelect + 1)) {
						//選択と表示ｱﾗｰﾑ数が食い違っている場合
						if (0 == nRc) {
							//自分自身が保存した情報の場合、
							//選択されているｱﾗｰﾑが表示されないなら、選択ｱﾗｰﾑ情報初期化
							IPSSResetAlarmMentenanceInfo(pHandle);
						}
						else {
							//nop
							;
						}
					}
					else {
						//選択状態ﾁｪｯｸ
						if (ALLSELECT == pMem->nSelect) {
							//全選択状態で、自分が保存したアラーム情報の場合
							if (0 == nRc) {
								//選択アラーム情報クリア
								IPSSResetAlarmMentenanceInfo(pHandle);
								//表示中のアラーム/イベントサマリ・履歴部品に選択アラーム情報設定コマンド送信
								IPSSSetAlarmInfoAllAlmHist(pHandle);
							}
							else {
								//nop
								;
							}
						}
						else {
							//アラーム/イベントID取得
							nID = GetSelectedID(pHandle, pAlarmData, nAlarmNum);
							//アラーム/イベントIDチェック
							//選択アラームが変化した場合、表示状態が変化した場合、または、選択アラーム情報初期化状態
							if (
								((0 == nRc) && (nID != stAlmInfo.wItemID)) ||
								((0 == nRc) && (pMem->nSelect != stAlmInfo.nSelect)) ||
								((0 == nRc) && (pMem->nTop != stAlmInfo.nTop)) ||
								(-2 == nRc)
								) {
								//選択が変わっているので、データ更新
								stAlmInfo.nSelect = pMem->nSelect;
								stAlmInfo.nTop = pMem->nTop;
								stAlmInfo.wItemID = nID;
								PNLSetAlarmMentenanceInfo(pHandle, -1, &stAlmInfo);
							}
							else {
								//nop
								;
							}
						}
					}
				}
				else {
					//nop
					;
				}
			}
			else {
				//nop
				;
			}
		}
		else {
			//部品再描画
			/// 2009/06/03 枠優先描画時、初回はこの処理を実行させる
			if (0 != pMem->nInitializeParts) {
//			if (IPPI_REFRESH_DRAW == wParam) {
				//選択アラーム情報取得
				memset(&stAlmInfo, '\0', sizeof(ALARM_MAINTE_INFO));
				nRc = PNLGetAlarmMentenanceInfo(pHandle, -1, &stAlmInfo);
				/*todo 2. 書き換えるのは起動時のみとする（ﾒｯｾｰｼﾞﾎﾞｯｸｽを閉じた場合にもここにくるため）*/
				/*todo 3. ｼｰﾄのｱﾗｰﾑ選択時には検索しないようにする*/
				if (((-2 == nRc) || (-3 == nRc)) && (0 != pMem->nInitializeParts)) {
					//初期化状態またはページが違う場合、自部品の情報に更新する
					//すなわち、同一画面上の最背面の部品の選択状態にする
					if (pMem->nAlarmType != 2) {
						//アラーム/イベントID取得
						nID = GetSelectedID(pHandle, pAlarmData, nAlarmNum);
						//選択アラーム情報設定
						stAlmInfo.nSelect = pMem->nSelect;
						stAlmInfo.nTop = pMem->nTop;
						stAlmInfo.wItemID = nID;
						PNLSetAlarmMentenanceInfo(pHandle, -1, &stAlmInfo);
					}
				}
				else {
					//部品IDが違う場合、表示中部品かﾁｪｯｸ
					if (-4 == nRc) {
						//選択ｱﾗｰﾑ情報の部品ID取得
						short	nPartsID = 0;
						nPartsID = IPSSGetAlarmMentenancePartsID(pHandle);
						//表示中部品かﾁｪｯｸ
						BOOL	bRet = FALSE;
						bRet = IPSSIsIndicateParts(pHandle, (WORD)nPartsID);
						if (!bRet) {
							//表示しない部品なので、自部品の情報に更新する
							if (pMem->nAlarmType != 2) {
								//アラーム/イベントID取得
								nID = GetSelectedID(pHandle, pAlarmData, nAlarmNum);
								//選択アラーム情報設定
								stAlmInfo.nSelect = pMem->nSelect;
								stAlmInfo.nTop = pMem->nTop;
								stAlmInfo.wItemID = nID;
								PNLSetAlarmMentenanceInfo(pHandle, -1, &stAlmInfo);
							}
						}
					}
					else {
						/*todo 1. [NSV700M]ﾗﾀﾞｰﾓﾆﾀ強化対応　部品初期化ﾌﾗｸﾞONならｱﾗｰﾑに沿って描画*/
						if (pMem->nInitializeParts) {
							SetAlarmSelect(pHandle);
						}
					}
				}
				/*todo 1. [NSV700M]ﾗﾀﾞｰﾓﾆﾀ強化対応　部品初期化ﾌﾗｸﾞONならﾌﾗｸﾞOFF*/
				if (pMem->nInitializeParts) {
					pMem->nInitializeParts = 0;
				}
			}
			else {
				//nop
				;
			}
		}
	}

END_UpdateAlarmMaintenanceInfo:;
	return(nReturn);
}

//////////////////////////////////////////////////////////////////////////////
/**
* SetAlarmSelectの説明\n
*   保持している選択行が妥当か調べて、正しければ選択行をセットする
* @param	void			*pHandle	I:部品ハンドル
* @param	PALARM_SORT		pAlarmData	I:表示するアラーム／イベント情報のポインタ
* @return	なし\n
* @see	InitParts()
* @note [NSV700M] 新規作成
* @note 2008.01.22 [NSV700M]	InitPartsでなく、DrawAlarmParts→UpdateAlarmMaintenanceInfoでｺｰﾙする
*								AlmHist.cppから移動
*/
void SetAlarmSelect(void *pHandle)
{
	PPANEL_ALARM_RUN 	pparData	= NULL;
	PPANEL_ALMHIST_RUN 	partsData	= NULL;
	PALARM_SORT 		pAlarmData	= NULL;
	PPANEL_ALARM_DATA 	ppadAlarm	= NULL;
	ALARM_MAINTE_INFO 	AlameInfo 	= {0};
	long				lSortSize	= MAX_ALARMSIZE;
	int 				nAlarmNum 	= 0;
	int 				nIndex		= 0;
	int					nLine		= 0;
	int 				nCurPos		= 0;
	short				nID = 0;

	if(!pHandle) {
		goto END_SetAlarmSelect;
	}

	partsData = (PPANEL_ALMHIST_RUN)IPSSGetMyData(pHandle);
	pparData = (PPANEL_ALARM_RUN )IPSSGetAlarmData( pHandle );

	if(!partsData) {
		goto END_SetAlarmSelect;
	}

	/// 初期値をセットしておく。（初期値は、キャンセル状態）
	partsData->nTop = 0;
	partsData->nSelect = ALLCANCEL;

	if(!pparData) {
		goto END_SetAlarmSelect;
	}

	// ALARM_SORT用領域をｱﾛｹｰｼｮﾝする
	if(MAX_ALARMSIZE<pparData->lItemNum) {			// 点数以下の場合、履歴の最大とする
		lSortSize=pparData->lItemNum;
	}
	pAlarmData = (PALARM_SORT)calloc( 1, (sizeof(ALARM_SORT)*lSortSize*4) );
	if(!pAlarmData) {
		goto END_SetAlarmSelect;
	}

	if (partsData->nDispEvent) {	/*ｲﾍﾞﾝﾄ表示*/
		nIndex = 1;
	}
	else {
		nIndex = 0;
	}
	// アラーム／イベント表示データ取得
	if( partsData->nAlarmType != 2 ){
		nAlarmNum = GetSummaryArray( pHandle, pAlarmData, nAlarmNum, partsData->nSortOrder ,nIndex);
	}
	else {
		goto END_SetAlarmSelect;
	}

	/// 保持していたｱﾗｰﾑ選択行情報取得
	if (PNLGetAlarmMentenanceInfo(pHandle, -1, &AlameInfo) < 0) {
		goto END_SetAlarmSelect;
	}

	nLine = AlameInfo.nSelect ;
	/* アラーム表示されていて、個別に選択している場合 */
	if( nAlarmNum > 0 && nLine >= 0 && nLine < nAlarmNum ){
		/* pItemがアラーム設定の各アドレスの情報を保持している           */
		/* pparData->pDataが履歴情報を保持している [0]=alarm, [1]=event  */
		/* アラーム設定情報のテーブル番号を履歴データのwIDに保持している */
		if( IsAlmDispOccurrence( partsData ) || IsAlmHistDispSameLine( partsData ) ){ 
			/* 発生中データもしくは、履歴まとめ表示 */
			//ｱﾗｰﾑID比較
			if( pAlarmData[nLine].nIndex == AlameInfo.wItemID ) {
				partsData->nTop = AlameInfo.nTop;
				partsData->nSelect = AlameInfo.nSelect;	
			}
			else {
				/*部品情報に選択ｱﾗｰﾑ情報を設定*/
				partsData->nTop = AlameInfo.nTop;
				partsData->nSelect = AlameInfo.nSelect;	
				//自身がセットしたものと状態が変わっていたら初期化する
				//すなわち、同一画面上の最背面の部品の選択状態にする
				IPSSResetAlarmMentenanceInfo(pHandle);
				//アラーム/イベントID取得
				nID = GetSelectedID(pHandle, pAlarmData, nAlarmNum);
				//選択アラーム情報を自身の今の状態に設定
				AlameInfo.wItemID = nID;
				PNLSetAlarmMentenanceInfo(pHandle, -1, &AlameInfo);
			}
		} else {
			/* 履歴データ */
			nCurPos = pAlarmData[nLine].nIndex;
			ppadAlarm = pparData->pData[nIndex];
			if(IsAlmDispHistory( partsData ) && partsData->nDispEvent && 
					(partsData->nDispAlarmH || partsData->nDispAlarmM || partsData->nDispAlarmL)) {
				// 両方表示の時
				if(nCurPos >= MAX_ALARMSIZE){		// alarm
					nCurPos -= MAX_ALARMSIZE;
					ppadAlarm = pparData->pData[0];
				} else {							// event
					ppadAlarm = pparData->pData[1];
				}
			}
			//ｱﾗｰﾑID比較
			if( ppadAlarm && ppadAlarm[nCurPos].wID == AlameInfo.wItemID ) {
				partsData->nTop = AlameInfo.nTop;
				partsData->nSelect = AlameInfo.nSelect;	
			}
			else {
				/*部品情報に選択ｱﾗｰﾑ情報を設定*/
				partsData->nTop = AlameInfo.nTop;
				partsData->nSelect = AlameInfo.nSelect;	
				//自身がセットしたものと状態が変わっていたら初期化する
				//すなわち、同一画面上の最背面の部品の選択状態にする
				IPSSResetAlarmMentenanceInfo(pHandle);
				//アラーム/イベントID取得
				nID = GetSelectedID(pHandle, pAlarmData, nAlarmNum);
				//選択アラーム情報を自身の今の状態に設定
				AlameInfo.wItemID = nID;
				PNLSetAlarmMentenanceInfo(pHandle, -1, &AlameInfo);
			}
		}
	}
	
END_SetAlarmSelect:
	ALARM_MEM_FREE(pAlarmData);
}
