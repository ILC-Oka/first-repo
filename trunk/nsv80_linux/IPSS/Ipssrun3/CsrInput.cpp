// ============================================================================
// @(h) CsrInout.cpp		NS_Ver5.0	( 2003.04.25 T.Shimizu )

// ============================================================================
// @(s) 入力フォーカス移動順序に従い次に入力フォーカスをあてる部品を検索する
//  

// ============================================================================
/**
 * @file CsrInout.cpp
 * 入力フォーカス移動順序の昇順、降順、先頭の部品を検索する\n
 *
*/

// ============================================================================

#include "IPSSCommonInclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLFrameGetFirstInputの説明\n
 *   画面内で入力フォーカス移動順序が先頭の部品IDを返す\n
 *   フレーム内専用版
 *
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 * 			I: ウィンドウ毎Global構造体のポインタ \n
 * @param short nPos \n
 * 			I: 入力順序 \n
 * 				0  : 入力順序先頭の部品\n
 *				他 : 入力順序最後の部品\n
 * @param PPANEL_DATA ppdOrg \n
 *			I: フレームの部品情報 \n
 * @param short *nInput \n
 *			O: フレーム内で発見したIDの入力フォーカス移動番号\n
 *
 * @return short -1 : パラメータ異常 \n
 *			     他 : 部品ID \n
 *
 * @see \n
 */
short WINAPI PNLFrameGetInputID(
	PPANEL_RUN_WINDOW pprwGlobal,
	short nPos,
	PPANEL_DATA ppdOrg,
	short *nInput)
{
	PPANEL_DATA			*pppdTemp;
	PPANEL_RUN_GLOBAL	pprgGlobal;
    PANEL_CONTENTS		pnlContents;    			// 動画のデータポインタ 
    PPANEL_FRAME_RUN	ppnlAct;					// フレーム動画データ 
	WORD				wPage;						// 表示中フレームのページ
	int					i;
	int					iMax;
	short				nRet   = -1;
	short				nMax   = -1;
	short				nMin   = 9999;
	short				nMaxID = -1;
	short				nMinID = -1;
	ULONG				ulLib;

	/* パラメータチェック */
	if ( (pprwGlobal==NULL) || (ppdOrg==NULL) || (nInput==NULL) ){
		return(-1);
	}
	*nInput = -1;

	//	表示ページ番号取得
	pnlContents = ppdOrg->pnlContents;
	ppnlAct = pnlContents.ppnlFrameRun;
	wPage = PNLGetFramePage(ppdOrg,pprwGlobal,0);
	if ( wPage >= ppnlAct->wPageMax ){ return nRet; }	/* 範囲外チェック */

	pprgGlobal = pprwGlobal->getrunglobal();

	iMax = (int)ppnlAct->pwActNumInPage[wPage];
	if ( iMax <= 0  ){ return(-1); }					/* データ有無チェック */
	pppdTemp = ppnlAct->ppppnldataCell[wPage];
	if ( pppdTemp == NULL ){ return(-1); }				/* データポインタチェック */

	for ( i = 0 ; i < iMax ; i++ ){
		/* 部品情報が無い場合には処理しない */
		if ( pppdTemp[i] == NULL ){ break; }

		switch (pppdTemp[i] ->wType) {
		case ACT_TABLE:				//  表動画 
		case ACT_TABLE_USER:		//  表USER動画 
		case ACT_USER:				//  ユーザ定義動画 
		case ACT_RECT:				// 矩形
		case ACT_OVAL:				// 円
		case ACT_LINE:				// 直線
		case ACT_POLY:				// 多角形
		case ACT_PIE:				// 扇形
		case ACT_ARC:				// 円弧
		case ACT_LINES:				// 連続直線
		case ACT_ALLOW:				// NSV62:矢印図形
		case ACT_GROUP:				// Group
			break;
		default:					// 機能部品
			nRet = PNLGetInputNo( pprwGlobal, pppdTemp[i] );
			/* 入力順が1以上の場合は入力順指定があるのでID検索対象とする */
			if( nRet > 0 ){
				if( nMax < nRet ){
					nMax   = nRet;
					nMaxID = pppdTemp[i]->wID;
				}
				if( nMin > nRet ){
					nMin   = nRet;
					nMinID = pppdTemp[i]->wID;
				}
			}
			break;
		}

	}

	/* 指定の入力順IDを返す */
	if( nPos == 0 ){
		*nInput = nMin;
		return( nMinID );
	} else {
		*nInput = nMax;
		return( nMaxID );
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLGetFirstInputの説明\n
 *   画面内で入力フォーカス移動順序が先頭の部品IDを返す\n
 *
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 * 			I: ウィンドウ毎Global構造体のポインタ \n
 * @param short nPos \n
 * 			I: 入力順序 \n
 * 				0  : 入力順序先頭の部品\n
 *				他 : 入力順序最後の部品\n
 *
 * @return short -1 : パラメータ異常 or 入力部品なし \n
 *			     他 : 部品ID \n
 *
 * @see \n
 */
short WINAPI PNLGetInputID(PPANEL_RUN_WINDOW pprwGlobal,short nPos)
{
	int					i;
	PPANEL_DATA			*pppdTemp;
	PPANEL_RUN_GLOBAL	pprgGlobal;
	ULONG				ulLib;
	short				nInputNo;
	short				nMax   = -1;
	short				nMin   = 9999;
	short				nMaxID = -1;
	short				nMinID = -1;
	short				nFrameID;

	/* グローバル領域の情報チェック */
	if ( pprwGlobal == NULL ){ return(0); }
	pprgGlobal = pprwGlobal->getrunglobal();
	if ( pprgGlobal == NULL ){ return(0); }
	pppdTemp = pprwGlobal->getpdpage();
	if ( pppdTemp == NULL ){ return(0); }

	for ( i = 0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ ){
		/* 部品情報が無い場合には処理しない */
		if ( pppdTemp[i] == NULL ){ break; }
		/* シートの部品は無視 */
		if ( pppdTemp[i]->nMaster == 1 ){ continue; }

		switch (pppdTemp[i] ->wType) {
		case ACT_TABLE:				//  表動画 
		case ACT_TABLE_USER:		//  表USER動画 
		case ACT_USER:				//  ユーザ定義動画 
		case ACT_RECT:				// 矩形
		case ACT_OVAL:				// 円
		case ACT_LINE:				// 直線
		case ACT_POLY:				// 多角形
		case ACT_PIE:				// 扇形
		case ACT_ARC:				// 円弧
		case ACT_LINES:				// 連続直線
		case ACT_ALLOW:				// NSV62:矢印図形
		case ACT_GROUP:				// Group
			break;
		case ACT_FRAME:				//  フレーム内部品の入力順とその部品のIDを取得 
			nInputNo = -1;
			nFrameID = PNLFrameGetInputID( pprwGlobal, nPos, pppdTemp[i], &nInputNo ); 
			if( nInputNo >= 0 ){
				if( nMax < nInputNo ){
					nMax   = nInputNo;
					nMaxID = nFrameID;
				}
				if( nMin > nInputNo ){
					nMin   = nInputNo;
					nMinID = nFrameID;
				}
			}
			break;
		default:					// 機能部品
			nInputNo = PNLGetInputNo( pprwGlobal, pppdTemp[i] );
			/* 入力順が1以上の場合は入力順指定があるのでID検索対象とする */
			if( nInputNo > 0 ){
				if( nMax < nInputNo ){
					nMax   = nInputNo;
					nMaxID = pppdTemp[i]->wID;
				}
				if( nMin > nInputNo ){
					nMin   = nInputNo;
					nMinID = pppdTemp[i]->wID;
				}
			}
			break;
		}

	}

	if( nMax == -1 ){
		return( -1 );
	}

	/* 指定の入力順IDを返す */
	if( nPos == 0 ){
		return( nMinID );
	} else {
		return( nMaxID );
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLGetInputNoの説明\n
 *   入力フォーカスを持っている部品の移動順序番号を返す\n
 *
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 * 			I: ウィンドウ毎Global構造体のポインタ \n
 * @param PPANEL_DATA ppdData \n
 * 			I: 移動順序を取得する部品の部品ヘッダ情報\n
 *
 * @return short -1 : パラメータ異常 or 入力順序無し\n
 *			     他 : 入力順序番号（0の場合はVer4より前のデータ） \n
 *
 * @see PNLSerchInputParts\n
 */
short PNLGetInputNo(PPANEL_RUN_WINDOW pprwGlobal,PPANEL_DATA ppdData)
{
	ULONG				ulLib;
	short				nInputNo;
	PPANEL_RUN_GLOBAL	pprgGlobal;
	PANEL_USER_DLL		pudData;

	/* パラメータチェック */
	if ( (pprwGlobal==NULL) || (ppdData==NULL) ){ return(-1); }
	pprgGlobal = pprwGlobal->getrunglobal();

	/* 必要最小限の部品ハンドルを作成 */
	pudData.setprwGlobal(pprwGlobal);
	pudData.setprgGlobal(pprgGlobal);
	pudData.setpdData(ppdData);		// 部品情報ｾｯﾄ 

	/* 入力順序を取得 */
	nInputNo = -1;
	ulLib = ppdData->ulSizeOfData;	// ここにDLL index no.がセットされている
	/* V5DB_5424:表やﾌﾚｰﾑの時にulLibに0xFFFFFFFFが入っているのを回避する 2003.05.30 */
	if( ulLib < pprgGlobal->getmaxparts() ){
		pprgGlobal->getpartsdllinfoaddr(ulLib)->procIppiOnCommand(
						&pudData,IPPI_COMMAND_GET_INPUTNO,NULL,&nInputNo);
	}
	return( nInputNo );
}

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLSerchInputPartsSubの説明\n
 *   移動タイプに従い次にフォーカスがあたる部品ならば入力順序情報を更新する\n
 *   表内の部品、表示中以外のフレームページは無視する\n
 *
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 * 			I: ウィンドウ毎Global構造体のポインタ \n
 * @param short nType \n
 * 			I: 移動タイプ \n
 *				0 : ﾌｫｰｶｽ入力順序先頭(入力順序1以上)／画面左上の入力\n
 *				5 : ﾌｫｰｶｽ入力順序昇順(入力順序1以上)／登録昇順(入力順序0)\n
 *				6 : ﾌｫｰｶｽ入力順序昇順(入力順序1以上)／登録昇順(入力順序0)\n
 *				7 : ﾌｫｰｶｽ入力順序最後(入力順序1以上)／処理なし(入力順序0)\n
 * @param PPANEL_DATA ppdOrg\n
 *			I: 部品ヘッダ情報
 * @param rect *rectFrame
 *			I: フレーム矩形ポインタ（フレーム外の場合はNULL）
 * @param short nNowNo
 *			I: 現在入力フォーカスを持つ部品の入力順序
 *
 *
 * @return int  1 : 入力順序情報更新有り \n
 *			    0 : 入力順序情報更新無し \n
 *			   -1 : パラメータ異常 \n
 *
 * @see PNLSerchInputParts\n
 */
static int WINAPI PNLSerchInputPartsSub(
	PPANEL_RUN_WINDOW pprwGlobal,
	short nType,
	PPANEL_DATA ppdOrg,
	rect *prectFrame,
	short nNowNo)
{
	int					i;
	PPANEL_DATA			*pppdTemp;
	PPANEL_RUN_GLOBAL	pprgGlobal;
    PANEL_CONTENTS		pnlContents;    	// 動画のデータポインタ 
	PPANEL_FRAME_RUN	ppnlFrameRun;		// フレーム動画データ 
	int					iMax;				// フレームページ内部品数
	WORD				wPage;				// 表示中フレームのページ
	ULONG				ulLib;
	short				nInputNo;
	BOOL				bSetCurInfo;
	rect				rectR;
	short				nDistance;

	/* グローバル領域の情報チェック */
	if ( pprwGlobal == NULL ){ return(-1); }
	pprgGlobal = pprwGlobal->getrunglobal();
	if ( pprgGlobal == NULL ){ return(-1); }
	if ( ppdOrg == NULL ){ return(-1); }
	/* シートの部品は無視 */
	if ( ppdOrg->nMaster == 1 ){ return(0); }

	pnlContents = ppdOrg->pnlContents;

	switch (ppdOrg->wType) {
	case ACT_TABLE:				// 表動画 
	case ACT_TABLE_USER:		// 表USER動画 
	case ACT_USER:				// ユーザ定義動画 
	case ACT_RECT:				// 矩形
	case ACT_OVAL:				// 円
	case ACT_LINE:				// 直線
	case ACT_POLY:				// 多角形
	case ACT_PIE:				// 扇形
	case ACT_ARC:				// 円弧
	case ACT_LINES:				// 連続直線
	case ACT_ALLOW:				// NSV62:矢印図形
	case ACT_GROUP:				// Group
		return( 0 );
		break;
	case ACT_FRAME:				//  フレーム内部品の入力順とその部品のIDを取得 
		ppnlFrameRun = pnlContents.ppnlFrameRun;
		if ( PNLIsNumDisp(&ppnlFrameRun->numrCtrlDisp) == 0 ) {return(0);}
		if ( PNLIsNumDisp(&ppnlFrameRun->numrCtrlInput) == 0 ){return(0);}
		
		//	表示ページ番号
		wPage = PNLGetFramePage(ppdOrg,pprwGlobal,0);
		if ( wPage >= ppnlFrameRun->wPageMax ){return(0);}	// ページ範囲外
		
		//	フレーム内部の部品
	    iMax = (int)ppnlFrameRun->pwActNumInPage[wPage];
		pppdTemp = ppnlFrameRun->ppppnldataCell[wPage];
		if ( pppdTemp == NULL ){ return(0); }				// 部品データ無し

		pprwGlobal->setclipframe(&ppdOrg->rBounds);
		
		//	再帰呼出をする
		PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
		for ( i = 0 ; i < iMax ; i++ ){
			if ( pppdTemp[i] == NULL ){	break; }
			PNLSerchInputPartsSub(pprwGlobal, nType, pppdTemp[i], &rectR,nNowNo);
		}
		pprwGlobal->setclipframe(NULL);
		return(0);
		break;
	default:					// 機能部品
		nInputNo = PNLGetInputNo( pprwGlobal, ppdOrg );
		if( nInputNo >= 0 ){
			break;
		}
		return( 0 );
		break;
	}

	bSetCurInfo = FALSE;
	/* 入力順の昇順・・・先頭or次 */
	if( (nType==0) || (nType==5) ){
		if( nNowNo < nInputNo ){
			nDistance = nInputNo - nNowNo;
			if( pprwGlobal->getcursordistance() > nDistance ){
				bSetCurInfo = TRUE;
			}
		}
	}
	/* 入力順の降順・・・最後or前 */
	else if ( (nType==6) || (nType==7) ){
		if( nNowNo > nInputNo ){
			nDistance = nNowNo - nInputNo;
			if( pprwGlobal->getcursordistance() > nDistance ){
				bSetCurInfo = TRUE;
			}
		}
	}

	if( bSetCurInfo == TRUE ){
		//	今回のほうが近い
		pprwGlobal->setcursordistance(nDistance);
		pprwGlobal->setcursorsearch(ppdOrg);
		pprwGlobal->setrectcursorsearchpointer(prectFrame);
		if ( prectFrame != NULL ){
			pprwGlobal->setrectcursorsearch(prectFrame);
		}
		pprwGlobal->setcursorsearchtable(NULL);
		pprwGlobal->setcursorsearchcell(0,0);
		pprwGlobal->setcursorframe(pprwGlobal->getclipframe());
		return( 1 );
	}else{
		return( 0 );
	}

}

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLSerchInputPartsの説明\n
 *   画面表示中の全部品を確認し、次にフォーカスがあたる部品のポインタを\n
 *   pprwGlobalのppdCursorSearchに設定する。\n
 *   各異動タイプ毎の検索処理は本関数から呼び出すPNLSerchInputPartsSub関数\n
 *   にて実施する\n
 *
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 * 			I: ウィンドウ毎Global構造体のポインタ \n
 * @param short nType \n
 * 			I: 移動タイプ \n
 *				0 : ﾌｫｰｶｽ入力順序先頭(入力順序1以上)／画面左上の入力\n
 *				5 : ﾌｫｰｶｽ入力順序昇順(入力順序1以上)／登録昇順(入力順序0)\n
 *				6 : ﾌｫｰｶｽ入力順序昇順(入力順序1以上)／登録昇順(入力順序0)\n
 *				7 : ﾌｫｰｶｽ入力順序最後(入力順序1以上)／処理なし(入力順序0)\n
 * @param short nNowNo
 *			I: 現在入力フォーカスを持つ部品の入力順序
 *
 * @return int  1 : 検索処理完了 \n
 *			   -1 : パラメータ異常 \n
 *
 * @see PNLSearchInputPos\n
 */
int WINAPI PNLSerchInputParts(PPANEL_RUN_WINDOW pprwGlobal,short nType,short nNowNo)
{
	PPANEL_RUN_GLOBAL pprgGlobal;
	PPANEL_DATA *pppdTemp;
	point ptMouse = {0};
	int i;

	/* パラメータチェック */
	if ( pprwGlobal == NULL )	{ return(-1); }
	if ( nNowNo < 1 )			{ return(-1); }

	pprgGlobal = pprwGlobal->getrunglobal();
	pppdTemp = pprwGlobal->getpdpage();
	if ( pppdTemp == NULL ){ return (-1); }

	if(nType == 5){		/* 登録昇順 */
		if(pprwGlobal->getoninput()==1 && pprwGlobal->getcursor()){
			for( i=0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ ){
				if ( pppdTemp[i] == NULL )	break;
				PNLSerchInputPartsSub(pprwGlobal, nType, pppdTemp[i], NULL, nNowNo);
			}
		}
	} else if(nType == 6){	/* 登録降順 */
		if(pprwGlobal->getoninput()==1 && pprwGlobal->getcursor()){
			for( i=0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ ){
				if ( pppdTemp[i] == NULL ) break;
				PNLSerchInputPartsSub(pprwGlobal, nType, pppdTemp[i], NULL, nNowNo);
			}
		}
	} else if(nType == 0 ){
		if(pprwGlobal->getoninput()==1 && pprwGlobal->getcursor()){
			for( i=0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ ){
				if ( pppdTemp[i] == NULL ) break;
				PNLSerchInputPartsSub(pprwGlobal, nType, pppdTemp[i], NULL, -1);
			}
		}
	} else if(nType == 7 ){
		if(pprwGlobal->getoninput()==1 && pprwGlobal->getcursor()){
			for( i=0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ ){
				if ( pppdTemp[i] == NULL ) break;
				PNLSerchInputPartsSub(pprwGlobal, nType, pppdTemp[i], NULL, 9999);
			}
		}
	}

	return( 1 );
}

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLCheckFocusPartsの説明\n
 *   フォーカスを移す先の部品の入力方式をチェック \n
 *   文字列部品、テンポラリ入力を使用する数値部品の場合は
 *   通信1サイクル待ってからフォーカスを移す
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 * 			I: ウィンドウ毎Global構造体のポインタ \n
 * @param WORD wID \n
 * 			I: フォーカスを移す部品のID \n
 * @param WORD* pType \n
 *			O : 数値部品/文字列部品 \n
 *				0 : 数値部品 \n
 *				1 : 文字列部品 \n
 * @param WORD* pTemp \n
 *			O : テンポラリ入力使用有無 \n
 *				0x0000 : テンポラリ入力無し \n
 *				0x0001 : 他の入力方法でテンポラリ入力有り \n
 *				0x0002 : テンポラリ付きシステムキーボード \n
 *
 * @return WORD  1 : 正常終了 \n
 *			     0 : 異常発生 \n
 * @note	[APT05-048] 新規作成 2005.10.25
 * 
 * @see PNLReadReceive \n
 */
WORD WINAPI PNLCheckFocusParts( PPANEL_RUN_WINDOW pprwGlobal, PPANEL_DATA *pppdPage, WORD wID, WORD* pType, WORD* pTemp )
{
	int IPSSGetInputMode( void* );
	PPANEL_RUN_GLOBAL	pprgGlobal;
	PANEL_USER_DLL		pudData;
	PPANEL_DATA			*pppdTemp;
	PPANEL_DATA			ppdData;
	PANEL_CONTENTS		pnlContents;
	PPANEL_FRAME_RUN	ppnlActF;
	WORD				wPage;
	WORD				wResult;
	int					index;
	int					i;

	/* パラメータチェック */
	if ( pprwGlobal == NULL )	{ return( 0 ); }
	if ( pppdPage == NULL )		{ return( 0 ); }
	if ( pType == NULL )		{ return( 0 ); }
	if ( pTemp == NULL )		{ return( 0 ); }

	pprgGlobal = pprwGlobal->getrunglobal();	

	for( i = 0 ; pppdPage[i]; i++ ){
		ppdData = pppdPage[i];

		/// ｼｰﾄの部品は無視
		if ( ppdData->nMaster == 1 ){ continue; }

		///部品種別で分岐
		switch( ppdData->wType ){
		case ACT_FRAME:
			///ﾌﾚｰﾑ内の部品をﾁｪｯｸ
			pnlContents = ppdData->pnlContents;
			ppnlActF	= pnlContents.ppnlFrameRun;
			///表示中ﾍﾟｰｼﾞ番号取得
			wPage = PNLGetFramePage(ppdData,pprwGlobal,0);
			if( wPage >= ppnlActF->wPageMax ){ continue; }			
			pppdTemp = ppnlActF->ppppnldataCell[wPage];
			if( PNLCheckFocusParts( pprwGlobal, pppdTemp, wID, pType, pTemp ) ){
				return( 1 );
			}
			break;
		case ACT_TABLE:				// 表動画 
		case ACT_TABLE_USER:		// 表USER動画 
		case ACT_USER:				// ユーザ定義動画 
		case ACT_RECT:				// 矩形
		case ACT_OVAL:				// 円
		case ACT_LINE:				// 直線
		case ACT_POLY:				// 多角形
		case ACT_PIE:				// 扇形
		case ACT_ARC:				// 円弧
		case ACT_LINES:				// 連続直線
		case ACT_ALLOW:				// NSV62:矢印図形
		case ACT_GROUP:				// Group
			break;
		default:
			///IDが一致していれば部品側に入力方法を尋ねる
			if( ppdData->wID == wID ){
				index =  ppdData->ulSizeOfData;	// ここにDLL index no.がセットされている
				if( index < pprgGlobal->getmaxparts() ){

					///必要最小限の部品ハンドルを作成
					pudData.setprwGlobal( pprwGlobal );
					pudData.setprgGlobal( pprgGlobal );
					pudData.setpdData( ppdData );

					///IPPI_COMMAND_CHECK_INPUTTYPE発行
					///wResult : 上位ﾊﾞｲﾄ-部品種別,下位ﾊﾞｲﾄ-ﾃﾝﾎﾟﾗﾘ入力有無
					wResult = 0;

					pprgGlobal->getpartsdllinfoaddr( index )->procIppiOnCommand( &pudData, IPPI_COMMNAD_CHECK_INPUTTYPE, NULL, &wResult );					

					///取得した結果を部品種別とﾃﾝﾎﾟﾗﾘ入力有無情報に分ける
					*pType = ( wResult >> 8 ) & 0x00ff;
					*pTemp = wResult & 0x00ff;

					///ｼｽﾃﾑのﾃﾝﾎﾟﾗﾘ付きｷｰﾊﾟｯﾄﾞ使用有無を考慮($SB18)
					*pTemp |= ( pprgGlobal->getnumnewinput() == 1 && IPSSGetInputMode( &pudData ) == 0 ) * 0x0002;

					return( 1 );
				}
			}
		}
	}

	return( 0 );
}
