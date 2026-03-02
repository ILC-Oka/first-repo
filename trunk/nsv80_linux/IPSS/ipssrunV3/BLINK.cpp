// ============================================================================
// @(h) Blink.cpp

//	
//	フリッカ処理
//	


#include "IPSSCommonInclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#ifdef PANEL_VER3
void PNLDispShape(HWND hWnd, AGSWINDOW_SYS *agsGS, PPANEL_DATA ppdOrg, 
			PPANEL_RUN_GLOBAL pprgGlobal, int nType,WORD wShapeType, 
			rect *prectFrame, int iIndex,short sDispMode, long* plRet);	/* [NSV700] 2007.01.19 plRet追加 */
#endif

//////////////////////////////////////////////////////////////////////////////
/**
* PNLBlinkCheckの説明\n
*   各部品のフリッカ処理を行なう\n
*   NSV5:フレーム制御フラグのA/B接点対応
*
* @param AGSWINDOW_SYS		*agsGS		I:Genifaハンドル
* @param PPANEL_RUN_WINDOW	pprgGlobal	I:画面別共通構造体
* @param PPANEL_DATA		ppdOrg		I:部品ヘッダ
* @param rect				*prectFrame	I:部品が属する矩形範囲
* @param PPANEL_DATA		ppdTable	I:表の部品ヘッダ
* @param WORD				wCellX		I:表のＸ位置
* @param WORD				wCellY		I:表のＹ位置
* @param int 				iIndex		I:部品のデータ格納位置（先頭位置0から)\n
*										ﾌﾚｰﾑの場合上位16ﾋﾞｯﾄにﾌﾚｰﾑ内部品のﾃﾞｰﾀ格納位置がｾｯﾄされる
*
* @return	int		0:フリッカ処理未実施\n
*					1:フリッカ処理実施\n
*
* @see	PNLBlinkAllCheck,PNLBlinkCheck(再帰)
*
* @todo 1. 2007.09.07 反転フリッカ以外は重なり描画を有効にする。 \n
* @todo 2.	2007.09.11 [NSV700] ﾌﾚｰﾑ内の部品に対する重ね合わせ描画処理に渡すINDEX値修正
* @todo 3.	2008.07.17 [NSV810] NS15画面切換性能改善対応
*/
int WINAPI PNLBlinkCheck(AGSWINDOW_SYS *agsGS, PPANEL_RUN_WINDOW pprwGlobal, 
		PPANEL_DATA ppdOrg, 
		rect *prectFrame, PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY, int iIndex)
{
	WORD 			wFlickerIndex=0;
	PANEL_USER_DLL 	pudData;
	short 			*psTemp=NULL;
	int 			i=0,iMax=0;
	WORD 			wPage=0;					///[NSV6.261] ﾌﾚｰﾑﾍﾟｰｼﾞ取得関数のｴﾗｰｺｰﾄﾞが0xFFFF.
												///			  ﾌﾚｰﾑﾍﾟｰｼﾞ範囲外ﾁｪｯｸをWORD型で統一するため,WORD型に変更する 2005.10.03
	long 			lRet=0;
	BOOL 			bRet=0;
	short			sRet=0;
	rect 			rectR={0},rectR1={0},rectBuf={0};
    PANEL_CONTENTS 	pnlContents={0};      		//  動画毎の実データポインタ
    PPANEL_TABLE_RUN ppnlTableRun=NULL;         //  表動画データ
    PPANEL_FRAME_RUN ppnlFrameRun=NULL;         //  フレーム動画データ
    PPANEL_TABLE_USER_RUN ppnlTableUserRun=NULL;//  表USER動画データ
	PPANEL_DATA 	*pppdTemp=NULL;
	IPPI_DRAW_PARTS idpDraw={0};
	int 			iIndexWk = 0;				// ﾌﾚｰﾑ用INDEXﾜｰｸ

	ASSERT(ppdOrg != NULL);
	
    pnlContents = ppdOrg->pnlContents;          //  動画毎の実データポインタ
	switch (ppdOrg->wType) 
	{
		case ACT_TABLE:				//  表動画
			ppnlTableRun = pnlContents.ppnlTableRun;
			
			//	表内部の部品表示
			iMax = (int)ppnlTableRun->nXCell * 
										(int)ppnlTableRun->nYCell;
			pppdTemp = ppnlTableRun->pppnldataCell;
			if ( pppdTemp == NULL )
				return(0);
			
			//	再帰呼出をする
			PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
			for ( i = 0 ; i < iMax ; i++ )
			{
				wCellX = i % ppnlTableRun->nXCell;
				wCellY = i / ppnlTableRun->nXCell;
				if ( pppdTemp[i] == NULL ){
					break;
				}
				if(prectFrame){		// 2000.2.19 フレームの中の表(フレームをまたぐものは補正する)
					PNLOffsetRect(&pppdTemp[i]->rBounds, &rectR1, &rectR);
					if(rectR1.Xmax < prectFrame->Xmin || rectR1.Ymax < prectFrame->Ymin) continue;
					if(rectR1.Xmin < prectFrame->Xmin || rectR1.Ymin < prectFrame->Ymin){
						memcpy(&rectBuf,&pppdTemp[i]->rBounds,sizeof(rect));
						PNLOffsetRect(&pppdTemp[i]->rBounds, &pppdTemp[i]->rBounds, &ppdOrg->rBounds);
						if(pppdTemp[i]->rBounds.Xmin < 0) pppdTemp[i]->rBounds.Xmin=0;
						if(pppdTemp[i]->rBounds.Ymin < 0) pppdTemp[i]->rBounds.Ymin=0;
						PNLBlinkCheck(agsGS, pprwGlobal, pppdTemp[i],
											prectFrame, NULL, wCellX, wCellY, i);
						memcpy(&pppdTemp[i]->rBounds,&rectBuf,sizeof(rect));
						continue;
					}
				}
				PNLBlinkCheck(agsGS, pprwGlobal, pppdTemp[i], 
									 &rectR, ppdOrg, wCellX, wCellY, iIndex);
			}
			return(0);
			break;
			
		case ACT_FRAME:				//  フレーム動画
			ppnlFrameRun = pnlContents.ppnlFrameRun;
			
			//	非表示なら実行しない
			//  NSV5:B接対応
			if ( IPSSIsCtrlFlag(&ppnlFrameRun->numrCtrlDisp,ppnlFrameRun->nIndirectDisp) == 0 ){
				return(0);
			}
			//	表示ページ番号
			wPage = PNLGetFramePage(ppdOrg, pprwGlobal,0);
			if ( wPage >= ppnlFrameRun->wPageMax )
			{
				//	範囲外
				return(0);							//	非表示
			}
			
			//	フレーム内部の部品
		    iMax = (int)ppnlFrameRun->pwActNumInPage[wPage];
			pppdTemp = ppnlFrameRun->ppppnldataCell[wPage];
			if ( pppdTemp == NULL )
				return(0);
			
			//	再帰呼出をする
			PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
			for ( i = 0 ; i < iMax ; i++ )
			{
				if ( pppdTemp[i] == NULL ){
					break;
				}
				/// todo 2. 2007/09/11 ﾌﾘ-ﾑの場合、上位16ﾋﾞｯﾄのところにﾃﾞｰﾀ位置+1をｾｯﾄしておく
				iIndexWk = iIndex + ((i + 1) << 16);
				PNLBlinkCheck(agsGS, pprwGlobal, pppdTemp[i], 
						 				&rectR, NULL, wCellX, wCellY, iIndexWk);
			}
			return(0);
			break;
			
		case ACT_TABLE_USER:		//  表USER動画
			ppnlTableUserRun = pnlContents.ppnlTableUserRun;
			
			//	表内部の部品表示
			iMax = (int)ppnlTableUserRun->nXCell * 
										(int)ppnlTableUserRun->nYCell;
			pppdTemp = ppnlTableUserRun->pppnldataCell;
			if ( pppdTemp == NULL )
				return(0);
			
			//	再帰呼出をする
			PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
			for ( i = 0 ; i < iMax ; i++ )
			{
				wCellX = i % ppnlTableUserRun->nXCell;
				wCellY = i / ppnlTableUserRun->nXCell;
				if ( pppdTemp[i] == NULL )
					break;
				if(prectFrame){		// 2000.2.19 フレームの中の表(フレームをまたぐものは補正する)
					PNLOffsetRect(&pppdTemp[i]->rBounds, &rectR1, &rectR);
					if(rectR1.Xmax < prectFrame->Xmin || rectR1.Ymax < prectFrame->Ymin) continue;
					if(rectR1.Xmin < prectFrame->Xmin || rectR1.Ymin < prectFrame->Ymin){
						memcpy(&rectBuf,&pppdTemp[i]->rBounds,sizeof(rect));
						PNLOffsetRect(&pppdTemp[i]->rBounds, &pppdTemp[i]->rBounds, &ppdOrg->rBounds);
						if(pppdTemp[i]->rBounds.Xmin < 0) pppdTemp[i]->rBounds.Xmin=0;
						if(pppdTemp[i]->rBounds.Ymin < 0) pppdTemp[i]->rBounds.Ymin=0;
						PNLBlinkCheck(agsGS, pprwGlobal, pppdTemp[i],prectFrame, NULL, wCellX, wCellY, i);
						memcpy(&pppdTemp[i]->rBounds,&rectBuf,sizeof(rect));
						continue;
					}
				}
				PNLBlinkCheck(agsGS, pprwGlobal, pppdTemp[i], 
									 &rectR, ppdOrg, wCellX, wCellY, iIndex);
			}
			return(0);
			break;
	}
    
	if ( ppdOrg->wFlickerIndex == 0 ) 		          	//  フリッカなし
		return(0);

	psTemp = pprwGlobal->getblinkstate();				//	フリッカ実行フラグ
	wFlickerIndex = ppdOrg->wFlickerIndex;

	if (wFlickerIndex >BLINK_NUM+3 || psTemp[wFlickerIndex-1] == -1 ) 	//  フリッカ実行なし	00.7.27 Bugfix
		return(0);

	pudData.setprwGlobal(pprwGlobal);
	pudData.setprgGlobal(pprwGlobal->getrunglobal());
	pudData.setpdData(ppdOrg);
	pudData.setpppdPage(pprwGlobal->getpdpage());
	pudData.setpFrame(prectFrame);
	pudData.setpdTable(ppdTable);
	pudData.setcellX(wCellX);
	pudData.setcellY(wCellY);
	pudData.setwnd(pprwGlobal->getwnd());
	idpDraw.hWnd = pprwGlobal->getwnd();
	PNLGenRect2Rect(  &ppdOrg->rBounds, &idpDraw.r );
	if(prectFrame){
		idpDraw.r.left += prectFrame->Xmin;
		idpDraw.r.top += prectFrame->Ymin;
		idpDraw.r.right += prectFrame->Xmin;
		idpDraw.r.bottom += prectFrame->Ymin;
	}
	switch (ppdOrg->wType) 
	{
		case ACT_USER:				//  ユーザ定義動画
			
			//	非表示なら実行しない
			if ( PNLIsNumDisp( &ppdOrg->pnlContents.ppnlUserRun->numrCtrlDisp) == 0 )
				return(0);
			
            //	描画の直前で描画ハンドルを取得する
			PNLGetAgs(pprwGlobal);//	Ver.1.00B	[256色モード高速化]
			agsGS = pprwGlobal->getgsGlobal();//	Ver.1.00B	[256色モード高速化]

			sRet = PNLUserPartsFlickerOnOff(pprwGlobal, ppdOrg, 
						(char *)ppdOrg->pnlContents.ppnlUserRun->szLibName,
						prectFrame, ppdTable, wCellX, wCellX, ppdOrg->nBlink,
						agsGS,0,NULL);
			break;

		case ACT_RECT:		// 矩形
		case ACT_OVAL:		// 円
		case ACT_LINE:		// 直線
		case ACT_POLY:		// 多角形
		case ACT_PIE:		// 扇形
		case ACT_ARC:		// 円弧
		case ACT_LINES:		// 連続直線
		case ACT_ALLOW:		// NSV62:矢印図形
			PNLGetAgs(pprwGlobal);
			agsGS = pprwGlobal->getgsGlobal();
			if ( psTemp[wFlickerIndex-1] == 1 ){
				if ( ppdOrg->nBlink == 1 )			          	//  1:フリッカON
					ppdOrg->nBlink = 0;
				else
					ppdOrg->nBlink = 1;				          	//  1:フリッカON
			} else 	{
				if ( ppdOrg->nBlink == 0 )
					return(0);
				ppdOrg->nBlink = 0;
			}
			PNLDispShape(pprwGlobal->getwnd(), agsGS, ppdOrg, pprwGlobal->getrunglobal(), 
									DRAW_OTHERS,ppdOrg->wType, prectFrame, 0 ,agsXOR, &lRet);

			/* [NSV700] 2007.01.19 重なり描画対策 */
			// todo 1. 
			if( IPSSGetFlickerType( &pudData, ppdOrg->wFlickerIndex ) != FLICKER_REVERSECOLOR ){
				PNLGetAgs(pprwGlobal);					//	Ver.1.00B	[256色モード高速化]
				agsGS = pprwGlobal->getgsGlobal();		//	Ver.1.00B	[256色モード高速化]
				/// todo 3. [NSV810]NS15画面切換性能改善：重なり情報を渡す
				PNLDispAllPageRect( pprwGlobal->getwnd(), pprwGlobal, agsGS, &ppdOrg->rBounds, prectFrame, ppdOrg->pOverLapParts,iIndex + 1 );
			}
			break;
		case ACT_GROUP:		// Group
			break;

		default:
			i = ppdOrg->ulSizeOfData;	// ここにDLL index no.がセットされている
			if ( psTemp[wFlickerIndex-1] == 1 ){
				if ( ppdOrg->nBlink == 1 )			          	//  1:フリッカON
					ppdOrg->nBlink = 0;
				else
					ppdOrg->nBlink = 1;				          	//  1:フリッカON
			} else 	{
				if ( ppdOrg->nBlink == 0 )
					return(0);
				ppdOrg->nBlink = 0;
			}
			// CB/179 修正20070608
			idpDraw.lDispIndex = iIndex;
			if( pprwGlobal->getrunglobal()->getpartsdllinfoaddr(i)->procIppiOnRefresh != NULL ){
				if( ppdOrg->nBlink == 0 ){
					pudData.setmessageType(IPPI_REFRESH_FLICKER_OFF);
					pudData.setlParam((void*)&idpDraw);
					bRet = pprwGlobal->getrunglobal()->getpartsdllinfoaddr(i)->procIppiOnRefresh(
							(void*)&pudData, IPPI_REFRESH_FLICKER_OFF, &idpDraw, (void*)&lRet);
				}else if( ppdOrg->nBlink == 1 ){
					pudData.setmessageType(IPPI_REFRESH_FLICKER_ON);
					pudData.setlParam((void*)&idpDraw);
					bRet = pprwGlobal->getrunglobal()->getpartsdllinfoaddr(i)->procIppiOnRefresh(
							(void*)&pudData, IPPI_REFRESH_FLICKER_ON, &idpDraw, (void*)&lRet);
				}

				/* [NSV700] 2007.01.19 重なり描画対策 */
				// todo 1. 
				if( IPSSGetFlickerType( &pudData, ppdOrg->wFlickerIndex ) != FLICKER_REVERSECOLOR ){
					PNLGetAgs(pprwGlobal);					//	Ver.1.00B	[256色モード高速化]
					agsGS = pprwGlobal->getgsGlobal();		//	Ver.1.00B	[256色モード高速化]

					/// 自分より上層の部品に対して重なる部品があれば再描画を行う。
					PNLDispAllPageRect( pprwGlobal->getwnd(), pprwGlobal, agsGS, &ppdOrg->rBounds, prectFrame, ppdOrg->pOverLapParts,iIndex + 1 );				
				}
			}
			break;
	}
	return(1);
}



// MODULE   : PNLBlinkAllCheck
// ABSTRACT : フリッカの実行
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-10-17    普家浩文
// UPDATE   : none
int WINAPI PNLBlinkAllCheck(PPANEL_RUN_WINDOW pprwGlobal)
{
	PPANEL_DATA *pppdTemp=NULL;
	PPANEL_RUN_GLOBAL pprgGlobal=NULL;
	AGSWINDOW_SYS *agsGS=NULL;
	int i;
	
	ASSERT(pprwGlobal);
	
	pprgGlobal = pprwGlobal->getrunglobal();
	
	pppdTemp = pprwGlobal->getpdpage();
	if ( pppdTemp == NULL )
		return(0);
	
	pprwGlobal->setondisp(1);				//	描画中
	
	for ( i = 0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ )
	{
		if ( pppdTemp[i] == NULL )
			break;
		if ( PNLBlinkCheck(agsGS, pprwGlobal, pppdTemp[i], 
									NULL, NULL, 0, 0, i) == -1 )
			break;
	}
	
	pprwGlobal->setondisp(0);				//	描画終了
	return(1);
}



// MODULE   : PNLBlinkDeviceCheck
// ABSTRACT : フリッカの確認
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-10-17    普家浩文
// UPDATE   : none
void WINAPI PNLBlinkDeviceCheck(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal, __TIMESTMP__ *ptsNow)
{
	PPANEL_DATA *pppdTemp=NULL;
	PPANEL_RUN_GLOBAL pprgGlobal=NULL;
	PPANEL_BLINK ppnlBlink=NULL;            //  フリッカデータ
	PNUM_NUM_RUN pnnrTemp=NULL;
	__TIMESTMP__ *ptsTemp=NULL;
	short *psTemp=NULL;
	ULONG ulTemp=0;
	WORD nValid=0;
#ifdef	_LINUX
	unsigned long    ulCalc;
#else //_LINUX
#ifndef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
	unsigned __int64 ulCalc;
#endif
#endif//_LINUX
	ULONG ulTiming[BLINK_TIMING] = {BLINK_TIMING9, BLINK_TIMING8,
				BLINK_TIMING7, BLINK_TIMING6, BLINK_TIMING5, BLINK_TIMING4,
				BLINK_TIMING3, BLINK_TIMING2, BLINK_TIMING1, BLINK_TIMING0};
	int i;
	BOOL bRedisp = FALSE;
	
	pprgGlobal = pprwGlobal->getrunglobal();
	
	pppdTemp = pprwGlobal->getpdpage();
	if ( pppdTemp == NULL )
		return;
	
	ppnlBlink = pprwGlobal->getpfgpage()->pnlBlink;     //  フリッカアドレス
	pnnrTemp = pprwGlobal->getblink();					//	フリッカデータ
	ptsTemp = pprwGlobal->getblinktime();				//	フリッカ時間
	psTemp = pprwGlobal->getblinkstate();				//	フリッカ実行フラグ
	for ( i = 0 ; i < BLINK_NUM ; i++ )
	{
		psTemp[i] = -1;									//	描画しない
		if ( ppnlBlink[i].addressCtrlDisp.nType == TYPE_NON )
			continue;									//	設定なし
		nValid = pnnrTemp[i].nValid;
		if ( PNLSetNumData(&ppnlBlink[i].addressCtrlDisp, 
								&pnnrTemp[i], pprwGlobal, TYPE_NON) == 1 )
		{
			//	変化あり
			ulTemp = 0;
			PNLIsNumrData(&pnnrTemp[i], &ulTemp);
			if ( nValid == 0 )
			{
				if ( ( pnnrTemp[i].data.wData & 0x01 ) == 0 )
					continue;							//	描画の必要なし
			}
			else
			{
				if ( ( pnnrTemp[i].data.wData & 0x01 ) == 0 )
				{
					//	該当データはフリッカオフ
					psTemp[i] = 0;
					memset(&ptsTemp[i], 0 , sizeof(__TIMESTMP__));
					bRedisp = TRUE;
				}
				else
				{
					//	当該データはフリッカ
					psTemp[i] = 1;
					memcpy(&ptsTemp[i], ptsNow, sizeof(__TIMESTMP__));
				}
			}
		}
		else
		{
			//	変化なし
			ulTemp = 0;
			PNLIsNumrData(&pnnrTemp[i], &ulTemp);
			if ( pnnrTemp[i].nValid == 1 )
			{
				if ( ( pnnrTemp[i].data.wData & 0x01 ) == 1 )
				{
/* XXX */
					//	フリッカ中なのでフリッカのタイミングかどうか確認
#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
					if ( nFlickerCount*100%(short)ulTiming[ppnlBlink[i].wSpeed] == 0)
					{
						//	フリッカ実行
						psTemp[i] = 1;
						memcpy(&pftTemp[i], pftNow, sizeof(__TIMESTMP__));
					}
#else
					ulCalc = PNLTimeMinus(ptsNow, &ptsTemp[i]);
					if ( ulCalc >= ulTiming[ppnlBlink[i].wSpeed] )
					{
						//	フリッカ実行
						psTemp[i] = 1;
						memcpy(&ptsTemp[i], ptsNow, sizeof(__TIMESTMP__));
					}
#endif
				}
			}
		}
	}

	ADDRESS_NUM aNum;
	short nSpeed = 1;
	for ( ; i < BLINK_NUM+3 ; i++ ,nSpeed += 4)
	{
		psTemp[i] = -1;									//	描画しない
		nValid = pnnrTemp[i].nValid;
		memset(&aNum,0,sizeof(aNum));
		aNum.nType = TYPE_CB;
		aNum.data.lCB = pprgGlobal->getprojectdata()->pnlSystem.lCB+
						PANEL_SYSCB_SHAPE_FLICKER0+i-BLINK_NUM;
		if ( PNLSetNumData(&aNum,&pnnrTemp[i], pprwGlobal, TYPE_NON) == 1 )
		{
			//	変化あり
			ulTemp = 0;
			PNLIsNumrData(&pnnrTemp[i], &ulTemp);
			if ( nValid == 0 ){
				if ( ( pnnrTemp[i].data.wData & 0x01 ) == 0 )
					continue;							//	描画の必要なし
			} else {
				if ( ( pnnrTemp[i].data.wData & 0x01 ) == 0 ){
					//	該当データはフリッカオフ
					psTemp[i] = 0;
					memset(&ptsTemp[i], 0, sizeof(__TIMESTMP__));
				} else {
					//	当該データはフリッカ
					psTemp[i] = 1;
					memcpy(&ptsTemp[i], ptsNow, sizeof(__TIMESTMP__));
				}
			}
		} else {
			//	変化なし
			ulTemp = 0;
			PNLIsNumrData(&pnnrTemp[i], &ulTemp);
			if ( pnnrTemp[i].nValid == 1 )
			{
				if ( ( pnnrTemp[i].data.wData & 0x01 ) == 1 )
				{
					//	フリッカ中なのでフリッカのタイミングかどうか確認
#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
					if ( nFlickerCount*100%(short)ulTiming[nSpeed] == 0){
						//	フリッカ実行
						psTemp[i] = 1;
						memcpy(&pftTemp[i], pftNow, sizeof(__TIMESTMP__));
					}
#else //_WIN32_WCE
					ulCalc = PNLTimeMinus(ptsNow, &ptsTemp[i]);
					if ( ulCalc >= ulTiming[nSpeed] ){
						//	フリッカ実行
						psTemp[i] = 1;
						memcpy(&ptsTemp[i], ptsNow, sizeof(__TIMESTMP__));
					}
#endif //_WIN32_WCE
				}
			}
		}
	}

	//	全部品のチェック実行
	PNLBlinkAllCheck(pprwGlobal);
	if(bRedisp)		// Flicker flagが有功から無効になったときは再表示
		InvalidateRect(pprwGlobal->getwnd(),NULL,FALSE);
}
