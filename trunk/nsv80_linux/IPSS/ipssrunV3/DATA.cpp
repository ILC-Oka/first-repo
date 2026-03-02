// ============================================================================
// @(h) DATA.cpp

//	
//	通信したデータを各動画データにセット
//	

// 修正履歴	2000/11/10 メモリアロケートエラーの場合にシステムメニューへ移行するよう修正

/* XXX */
#include "IPSSCommonInclude.h"
#include "pnlalarm.h"
#include "DevDataTrance.h"


#ifdef _LINUX
//#include "winemu.h"				/* 00/10/05 add  */
#include <AptComDef.h>			/// 2002.12.04 add by S.Nakata */

extern COMMON_DATA *wincmn;		/* 00/10/05 add  */
///2006.09.19 NT互換標準化対応 ウインドウ制御エリアのアドレスを追加
extern int PNLLDGetSystemMemoryAddress( void *pHandle, PADDRESS_NUM pLocAddNumSB, ULONG *ulSbExgFlag, PADDRESS_NUM pLoAddNumSW, ULONG *ulSwExgFlag, PADDRESS_NUM pLocAddNumSE );
#endif

// 2006.06.06	[NSV6266A]イビデン対応
extern SHORT 	WINAPI VLA_TR1001( VOID );

#include "SbSwExclusion.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//#define ModeNS

static int PNLGetWriteData(PPANEL_RUN_GLOBAL pprgGlobal,PPANEL_RUN_WINDOW pprwGlobal)
{
	int nPC;
	int nCM;
	PRECV_MON prmVal;
	int i;
	int nXmitCount;
	
	ASSERT(pprgGlobal != NULL);
	ASSERT(pprwGlobal != NULL);
	
	if ( pprwGlobal->getonerrormes() == 1 )		//	メッセージエラー中はだめ
		return(0);
	
	if ( pprgGlobal->getonerror() == 1 )		//	共有メモリエラー中はだめ
		return(0);
	
	nCM = 0;
	nPC = 0;
	
	if ( pprwGlobal->getpvmmsg()->bConnectCM[nPC][nCM] == 2 )
		return(0);							//	接続しない
	
	if ( pprwGlobal->getpvmmsg()->bConnectCM[nPC][nCM] == 0 )
		return(0);							//	接続していない
	
	if ( pprwGlobal->getlocaldevnum(nCM) == 0 )
		return(0);							//	通信デバイスが無い(登録なし)
	
	//	セマフォの取得
	prmVal = pprwGlobal->getpvmmsg()->prmVal[nPC][nCM];
	
	//	書込み要求をセット 
	nXmitCount = 0;
	for ( i = 0 ; i < pprwGlobal->getlocaldevnum(nCM) ; i++ )
	{
		if ( prmVal[i].nXmit == 1 )
		{
			nXmitCount++;
		}
	}
	
	return(nXmitCount);
}
// MODULE   : PNLLoadUserDef
// ABSTRACT : 日付のロード
// FUNCTION : none
// NOTE     : 
// RETURN   : 1:前回と変化あり
//			  0:前回と変化なし
// CREATE   : 98-10-08    普家浩文
// UPDATE   : none
static short WINAPI PNLLoadUserDef(PPANEL_DATA ppdOrg, PPANEL_RUN_GLOBAL pprgGlobal, int nMode)
{
	int nPC = 0;
	long lMin, lMax;
	long lStart, lEnd;
	size_t size;
    PPANEL_USER_RUN ppnlAct;                	//  ユーザ定義動画データ
    PANEL_CONTENTS pnlContents;                 //  動画のデータポインタ
	WORD *p;
    short sRet = 0;
	
	
	/* APT04-099 2004.11.04 修正 */
	/* NSｼﾘｰｽﾞでは[ﾕｰｻﾞ定義部品]をﾃﾞﾊﾞｲｽﾓﾆﾀのみで使用する       */
	/* CB/CWの領域は不要なため確保しておらず、実行するとﾛｯｸする */
	return sRet;
	
#ifdef USE_CBCW /* NSでは以下実行不要 */
	
	ASSERT(ppdOrg != NULL);
	ASSERT(pprgGlobal != NULL);
	
	pnlContents = ppdOrg->pnlContents;
	ppnlAct = pnlContents.ppnlUserRun;
	
	//	CWがすべて範囲内か？
	lStart = ppnlAct->lCWMin;
	lEnd = ppnlAct->lCWMax + 1;
	lMin = pprgGlobal->getcwmin(nPC) * 1024;
	lMax = pprgGlobal->getcwmax(nPC) * 1024;
	if ( lMin > lStart )
		lStart = lMin;
	if ( lMax < lStart )
		goto CB;
	if ( lMax < lEnd )
		lEnd = lMax;
	size = (lEnd - lStart) * sizeof(WORD);
	{
		SwExclusion sema;  ///SB/SW領域排他制御(SW)
		p = pprgGlobal->getcw(nPC);
		if ( nMode == 1 || memcmp(&p[lStart], 
			&ppnlAct->pbCWData[lStart-ppnlAct->lCWMin], size) != 0 )
		{
			memcpy(&ppnlAct->pbCWData[lStart-ppnlAct->lCWMin], &p[lStart], size);
			sRet = 1;
		}
	}
	
CB:;
   
   //	CBがすべて範囲内か？
   lStart = ppnlAct->lCBMin / 16;
   lEnd = ( ppnlAct->lCBMax + 1 ) / 16;
   lMin = ( pprgGlobal->getcbmin(nPC) * 1024 ) / 16;
   lMax = ( pprgGlobal->getcbmax(nPC) * 1024 ) / 16;
   if ( lMin > lStart )
	   lStart = lMin;
   if ( lMax < lStart )
	   goto CB;
   if ( lMax < lEnd )
	   lEnd = lMax;
   size = (lEnd - lStart) * sizeof(WORD);
   //	SBSWCBバッファよりCBの頭だし
   {
	   SbExclusion sema;  ///SB/SW領域排他制御(SB)
	   p = pprgGlobal->getsbswcb(nPC) + 
		   (pprgGlobal->getvlinkssize(nPC, 2) / 16) + 
		   pprgGlobal->getvlinkssize(nPC, 3);
	   //	変化ありか強制
	   if ( nMode == 1 || memcmp(&p[lStart], 
		   &ppnlAct->pbCBData[lStart-ppnlAct->lCBMin/16], size) != 0 )
	   {
		   memcpy(&ppnlAct->pbCBData[lStart-ppnlAct->lCBMin/16],&p[lStart],size);
		   sRet = 1;
	   }
   }
   return(sRet);
   
#endif /* USE_CBCW */
   
}
/**
 * PNLSetData()
 * モニタ結果を部品データにセットする \n
 * @param HWND hWnd \n
 *         I: Windowハンドル
 * @param PPANEL_DATA ppdOrg \n
 *         I: 部品データ \n
 * @param PPANEL_RUN_GLOBAL  pprgGlobal \n
 *         I: RUN専用GLOBAL構造体のﾎﾟｲﾝﾀ
 * @param PPANEL_RUN_WINDOW  pprwGlobal \n
 *         I: 画面用GLOBAL構造体のﾎﾟｲﾝﾀ
 * @param rect  *prectFrame \n
 *         I: フレームの矩形構造体のﾎﾟｲﾝﾀ
 * @return int \n
 *			1 : 正常終了 \n
 *			2 : モニタ再登録必要 \n
 *			-1: 異常発生 \n
 * @todo 1. 2005.10.03 [NSV6.261]フレーム切換ページ番号BCD/BIN変更対応 \n
 * @todo 2. 2006.10.30 [APT06-044]初期化漏れによりフレーム切換できない件修正 \n
 * @todo 3. 2007.06.15 [NSV700]MFのﾃﾞｨﾚｲ処理にﾌﾚｰﾑ座標情報が必要なのでﾊﾟﾗﾒｰﾀ追加
 */
int WINAPI PNLSetData(HWND hWnd, PPANEL_DATA ppdOrg, PPANEL_RUN_GLOBAL pprgGlobal,
					  PPANEL_RUN_WINDOW pprwGlobal,rect *prectFrame)
{
	PANEL_USER_DLL pudData;
	long lRet;
	BOOL bRet;
    PANEL_CONTENTS pnlContents;                 //  動画毎の実データポインタ 
    PPANEL_FRAME_RUN ppnlFrameRun;              //  フレーム動画データ 
    PPANEL_TABLE_RUN ppnlTableRun;              //  表動画データ 
    PPANEL_USER_RUN ppnlUserRun;                //  ユーザ定義動画データ 
    PPANEL_TABLE_USER_RUN ppnlTableUserRun;     //  表USER動画データ 
	PPANEL_DATA *pppdTemp;
	int i;
	int iMax;
	WORD wPage = 0;	/* int wPage */				///[NSV6.261] ﾌﾚｰﾑﾍﾟｰｼﾞ取得関数のｴﾗｰｺｰﾄﾞが0xFFFF.
	///			  ﾌﾚｰﾑﾍﾟｰｼﾞ範囲外ﾁｪｯｸをWORD型で統一するため,WORD型に変更する 2005.10.03
	WORD wPageNext = 0;							///			  切換先のﾍﾟｰｼﾞ番号
												///[APT06-044]初期化漏れによる動作異常．初期化するように変更 todo 2.
	short nConv = 0;							///			  BCD/BIN変換結果 1:成功,0:失敗
	short sRet,sRet2;
	NUM_NUM_RUN nnrTemp;
	int nTemp1,nTemp2;
	WORD nOnFrame;
	int rc;
	BOOL bFrame;		// 00.10.26 K.Konomi
	
	ASSERT(ppdOrg != NULL);
	
	pudData.setprwGlobal(pprwGlobal);
	pudData.setprgGlobal(pprgGlobal);
	pudData.setpdData(ppdOrg);
	pudData.setpppdPage(pprwGlobal->getpdpage());
	pudData.setwnd(hWnd);
	pudData.setpFrame(prectFrame);				// todo 3. MFでﾌﾚｰﾑの矩形座標が必要なため追加
	
	//	各部品毎にデータセット
    pnlContents = ppdOrg->pnlContents;          //  動画毎の実データポインタ 
	sRet = 0;
	switch(ppdOrg->wType){
	case ACT_TABLE:				//  表動画 
		ppnlTableRun = pnlContents.ppnlTableRun;
		
		//	表内部の部品表示
		iMax = (int)ppnlTableRun->nXCell * (int)ppnlTableRun->nYCell;
		pppdTemp = ppnlTableRun->pppnldataCell;
		if ( pppdTemp == NULL )
			return(1);
		
		//	再帰呼出をする
		for ( i = 0 ; i < iMax ; i++ ){
			if ( pppdTemp[i] == NULL )
				break;
			if ( PNLSetData(hWnd, pppdTemp[i], pprgGlobal, pprwGlobal,NULL)== -1 )
				return(-1);
		}
		break;
	case ACT_FRAME:				//  フレーム動画 
		ppnlFrameRun = pnlContents.ppnlFrameRun;
		
		/* 現在表示中のﾌﾚｰﾑﾍﾟｰｼﾞ取得 */
		wPage = PNLGetFramePage(ppdOrg,pprwGlobal,0);
		/* 切換先ﾌﾚｰﾑﾍﾟｰｼﾞ取得用にNUM_NUM_RUNをｺﾋﾟｰ */
		memcpy(&nnrTemp, &ppnlFrameRun->numrPage, sizeof(NUM_NUM_RUN));
		
		nOnFrame = 0;
		//	フレーム内部品のオルタネート設定中か？
		if ( pprwGlobal->getonwaitframe() == 1 && pprwGlobal->getframeorg() == ppdOrg ){
			//	フレーム内オルタネートボタン状態設定モード
			nOnFrame = 1;
		}
		
		pprgGlobal->setframeset(1);
		/* 切換先ﾌﾚｰﾑﾍﾟｰｼﾞをﾓﾆﾀ */
		sRet = PNLSetNumData(&ppnlFrameRun->addressPage, &nnrTemp, pprwGlobal, TYPE_NON);
		/* テストモードでフレームが同じであれば変化無しとする 2000.10.26 */
		if ( pprgGlobal->getmessagevalid() == 1 && wPage == nnrTemp.data.wData ){
			sRet=0;
		}
		pprgGlobal->setframeset(0);

		/// 2009/12/16 フレーム切替待ちをキャンセルした場合、保持しておいた値に切り替える必要がある。
		if( nOnFrame ) {
//			printf("<<<<<<<<<<<<<<<<<<< PNLSetData PNLGetFramePage CHANGE FRAME >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>\n");
			sRet = 1;
		}
		
		/* ﾌﾚｰﾑﾍﾟｰｼﾞに変化あり */
		if ( sRet == 1 ){
			//	ページ切り替え要求(入力中の部品があるかﾁｪｯｸ)
			if ( PNLQueryFramePageInputAll(pprwGlobal, ppdOrg, 1) == 1 ){
				//	現在入力中なので待ち
				
				///[NSV6.261] ﾌﾚｰﾑﾍﾟｰｼﾞ番号の取得に失敗した場合は,取得ｴﾗｰｺｰﾄﾞと同じ｢0xFFFF｣をｾｯﾄしておく 2005.10.03
				ppnlFrameRun->nWaitPage = ( wPage == 0xFFFF ) ? wPage :  wPage + 1;
				sRet = 0;
				nnrTemp.data.wData = wPage;		// 00.12.1 K.Konomi 追加(Frameをリフレッシュしないため)
			} else {
				//	ページ切り替えOK
				//	フレーム内オルタネートボタン状態設定モード
				nOnFrame = 1;
			}
			
			///[NSV6.261] 切り換え後のフレームページを取得しBCD対応を行う
			///			  BCD/BIN変換に失敗したら範囲外にﾍﾟｰｼﾞ切換した時と同じ動きにする 2005.10.03
			wPageNext = nnrTemp.data.wData;
			nConv = PNLCnvIndirectBcdBin( pprgGlobal, TYPE_PAGENO, CNVTYPE_BCD2BIN, &wPageNext );
			if( !nConv && sRet ){	/// nConv	= 1:BCD/BIN変換に成功	0:失敗
				/// sRet	= 1:入力中でない		0:入力中
				wPageNext = 0xFFFF;	/// ﾌﾚｰﾑﾍﾟｰｼﾞ取得のｴﾗｰｺｰﾄﾞをｾｯﾄ
			}
			
			/* 表示中のﾍﾟｰｼﾞと切換先のﾍﾟｰｼﾞが違う場合,切換処理実施 */
			/// 2009/12/16 フレーム切替待ちをキャンセルした場合、保持しておいた値に切り替える必要があるため、以下通し切替ありにする
			if( wPage != wPageNext || nOnFrame ){
				if( wPage >= 0 && wPage < ppnlFrameRun->wPageMax ) {
					/// todo. 2005.04.22[APT05-012]ﾌﾚｰﾑ内に部品がない場合、強制ＯＦＦしない
					if( ppnlFrameRun->ppppnldataCell[wPage] ) {
						PNLChangePage( pprwGlobal, ppnlFrameRun->ppppnldataCell[wPage], ppnlFrameRun->pwActNumInPage[wPage], IPPI_EVENT_FRAMECHANGE );
					}
				}
				
#ifdef _LINUX /* テストモードの場合はPNLGetWriteDataを呼び出さない 2000.10.25 */
				if ( pprgGlobal->getmessagevalid() == 1 ){
					if ( wPage == wPageNext )	rc = 1;
					else							   rc = 0;
				} else {
					rc = PNLGetWriteData(pprgGlobal,pprgGlobal->getchildrunwindow(0));
				}
				if ( rc != 0 ){
#else /*LINUX*/
					if( PNLGetWriteData(pprgGlobal,pprgGlobal->getchildrunwindow(0)) != 0 ){		// 2000.2.25
#endif /*LINUX*/
						sRet = 0;
					}else{
						/* ﾜｰｸとして扱っていた切換先ﾌﾚｰﾑﾍﾟｰｼﾞを正式のものにｺﾋﾟｰ */
						memcpy(&ppnlFrameRun->numrPage, &nnrTemp, sizeof(NUM_NUM_RUN));
						
						// 2000.2.7 タブ付きの時はフレーム内データが無くても再表示する
						// 2003.10.03 DB5634不具合対応タブ無しで色付きの場合も考慮する
						BOOL bCheckTmp=FALSE;
						if(wPage < ppnlFrameRun->wPageMax &&ppnlFrameRun->ppppnldataCell[wPage] != NULL || ppnlFrameRun->nWithTab
							|| (!ppnlFrameRun->nWithTab && ppnlFrameRun->nDirection) ) {
							bCheckTmp=TRUE;
						}
						
						// 2003.07.24 [NSV5]ﾀﾌﾞ無しでも背景色を付ける場合は、変化ﾌﾗｸﾞONにする
						if( pprgGlobal->gettestmode() != 1 && (bCheckTmp || 
							( wPageNext < ppnlFrameRun->wPageMax && (ppnlFrameRun->ppppnldataCell[wPageNext] != NULL || ppnlFrameRun->nWithTab || 
							(!ppnlFrameRun->nWithTab && ppnlFrameRun->nDirection) )))){ 
							ppdOrg->nChanged = 1;
							if( ( wPage > ppnlFrameRun->wPageMax ) ||
								( ( wPage < ppnlFrameRun->wPageMax ) &&(  ppnlFrameRun->ppppnldataCell[wPage] == NULL ) && ( !ppnlFrameRun->nWithTab && !ppnlFrameRun->nDirection ) ) ) {	// 00.7.29 bugfix
								ppnlFrameRun->nChangeFactor = 2;
							}
							/* 2001.06.13 add by S.Nakata (S) : NS_V11_114不具合修正 */
							if ( wPage >= ppnlFrameRun->wPageMax && 
								/* 無いﾌﾚｰﾑから無いﾌﾚｰﾑの切替時は、切替しない */
								wPageNext >= ppnlFrameRun->wPageMax ){
								//	範囲外
								break;							//	非表示
							}
							/* 2001.06.13 add by S.Nakata (E) */
							return 2;		// フレーム切り換え時につきおしまい 99/3/31
						}
						// 2000.2.13
						if( pprgGlobal->gettestmode() && (bCheckTmp ||
							( wPageNext < ppnlFrameRun->wPageMax && (ppnlFrameRun->ppppnldataCell[wPageNext] != NULL || ppnlFrameRun->nWithTab ||
							(!ppnlFrameRun->nWithTab && ppnlFrameRun->nDirection) )))){ 
							ppdOrg->nChanged = 1;
							if( ( wPage > ppnlFrameRun->wPageMax ) ||
								( ( wPage < ppnlFrameRun->wPageMax ) && ( ppnlFrameRun->ppppnldataCell[wPage] == NULL ) && (!ppnlFrameRun->nWithTab && !ppnlFrameRun->nDirection ) ) )	// 00.7.29 bugfix
								ppnlFrameRun->nChangeFactor = 2;
						}
					}
				}

		///[APT06-044]初期化漏れによる動作異常 todo 2.
		///			  フレーム切換を行わない場合でもwNextPageにページ番号をセットする
		}else{
			wPageNext = nnrTemp.data.wData;
			nConv = PNLCnvIndirectBcdBin( pprgGlobal, TYPE_PAGENO, CNVTYPE_BCD2BIN, &wPageNext );
			if( !nConv ){	/// nConv	= 1:BCD/BIN変換に成功	0:失敗				
				wPageNext = 0xFFFF;	/// ﾌﾚｰﾑﾍﾟｰｼﾞ取得のｴﾗｰｺｰﾄﾞをｾｯﾄ
			}
		}

			/// 2004/12/02 [NSV604]A/B接不具合修正
			PNLSetNumData(&ppnlFrameRun->addressCtrlInput, 
				&ppnlFrameRun->numrCtrlInput, pprwGlobal, TYPE_NON);
			
			nTemp1 = IPSSIsCtrlFlag(&ppnlFrameRun->numrCtrlDisp,ppnlFrameRun->nIndirectDisp);
			sRet |= PNLSetNumData(&ppnlFrameRun->addressCtrlDisp, 
				&ppnlFrameRun->numrCtrlDisp, pprwGlobal, TYPE_NON);
			nTemp2 = IPSSIsCtrlFlag(&ppnlFrameRun->numrCtrlDisp,ppnlFrameRun->nIndirectDisp);
			if ( sRet != 0 && (nTemp1 != 0 || nTemp2 != 0 )  ){
				if( nTemp1 == 1 && nTemp2 == 0 ){		// 00.10.3 K.Konomi Tab付フレームの時はFrame page data=0の時も描画する
					// 2003.10.03 DB5634不具合対応タブ無しで色付きの場合も考慮する
					if( wPage < ppnlFrameRun->wPageMax && (ppnlFrameRun->pwActNumInPage[wPage] != 0 || ppnlFrameRun->nWithTab
						|| (!ppnlFrameRun->nWithTab && ppnlFrameRun->nDirection) )) {
						ppdOrg->nChanged = 1;			//	描画後落とすこと
					}
				}else if( nTemp1 == 0 && nTemp2 == 1 ){		// 00.10.3 K.Konomi Tab付フレームの時はFrame page data=0の時も描画する
					// 2003.10.03 DB5634不具合対応タブ無しで色付きの場合も考慮する
					if( wPageNext < ppnlFrameRun->wPageMax && (ppnlFrameRun->pwActNumInPage[wPageNext] != 0 || ppnlFrameRun->nWithTab
						|| (!ppnlFrameRun->nWithTab && ppnlFrameRun->nDirection) )) {
						ppdOrg->nChanged = 1;			//	描画後落とすこと
					}
				}else if( nTemp1 == 1 && nTemp2 == 1 ){
					if( (wPage < ppnlFrameRun->wPageMax && ppnlFrameRun->pwActNumInPage[wPage] != 0 ) ||
					( wPageNext < ppnlFrameRun->wPageMax && ppnlFrameRun->pwActNumInPage[wPageNext] != 0 ) ){
						ppdOrg->nChanged = 1;			//	描画後落とすこと
				}
				}else
					ppdOrg->nChanged = 1;			//	描画後落とすこと
			}
			
			//	表示ページ番号
			WORD wPageMax;
			if( pprgGlobal->gettestmode() ){
				wPage = 0;
				wPageMax = ppnlFrameRun->wPageMax;
			}else{
				wPage = PNLGetFramePage(ppdOrg,pprwGlobal,0);
				wPageMax = wPage+1;
				if ( wPage >= ppnlFrameRun->wPageMax ){
					//	範囲外
					break;							//	非表示
				}
			}
			
			//	フレーム内部の部品
			rect	rectR;
			PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
			bFrame = FALSE;
			for ( ; wPage < wPageMax ; wPage++ )
			{
				//	フレーム内部の部品
				iMax = (int)ppnlFrameRun->pwActNumInPage[wPage];
				pppdTemp = ppnlFrameRun->ppppnldataCell[wPage];
				if ( pppdTemp == NULL ){//♪
					continue;
				}
				pprwGlobal->setonframe(nOnFrame);
				
				//	再帰呼出をする
				for ( i = 0 ; i < iMax ; i++ ){
					if ( pppdTemp[i] == NULL )
						break;
					rc = PNLSetData(hWnd, pppdTemp[i], pprgGlobal, pprwGlobal, &rectR);
					if(rc == -1 ){
						pprwGlobal->setonframe(0);
						return(-1);
					}
					if(rc == 2 ){		// 00.10.17 K.Konomi Frame内の折れ線グラフでモニタ再登録要求有り
						bFrame = TRUE;
					}
				}
			}
			pprwGlobal->setonframe(0);
			if(bFrame){		// 00.10.26 K.Konomi Frame内の折れ線グラフでモニタ再登録要求有り
				return(2);
			}
			break;
	case ACT_USER:				//  ユーザ定義動画 
		ppnlUserRun = pnlContents.ppnlUserRun;
		sRet = PNLLoadUserDef(ppdOrg, pprgGlobal, 0);
		nTemp2 = (ppnlUserRun->numrCtrlDisp.data.wData & 1);
		sRet2 = PNLSetNumData(&ppnlUserRun->addressCtrlDisp, 
			&ppnlUserRun->numrCtrlDisp, pprwGlobal, TYPE_NON);
		sRet |= sRet2;
		nTemp2 |= (ppnlUserRun->numrCtrlDisp.data.wData & 1);
		sRet |= PNLSetNumData(&ppnlUserRun->addressCtrlInput, 
			&ppnlUserRun->numrCtrlInput, pprwGlobal, TYPE_NON);
		if ( sRet != 0 && nTemp2 == 1 )
			ppdOrg->nChanged = 1;			//	描画後落とすこと
		if( sRet2 == 1 )
			ppnlUserRun->nChangeFactor = 1;
		break;
	case ACT_TABLE_USER:		//  表USER動画 
		ppnlTableUserRun = pnlContents.ppnlTableUserRun;
		
		//	表内部の部品表示
		iMax = (int)ppnlTableUserRun->nXCell * (int)ppnlTableUserRun->nYCell;
		pppdTemp = ppnlTableUserRun->pppnldataCell;
		if ( pppdTemp == NULL )
			return(1);
		
		//	再帰呼出をする
		for ( i = 0 ; i < iMax ; i++ ){
			if ( pppdTemp[i] == NULL )
				break;
			if ( PNLSetData(hWnd, pppdTemp[i], pprgGlobal, pprwGlobal,NULL) == -1 )
				return(-1);
		}
		break;
	case ACT_RECT:		// 矩形
	case ACT_OVAL:		// 円
	case ACT_LINE:		// 直線
	case ACT_POLY:		// 多角形
	case ACT_PIE:		// 扇形
	case ACT_ARC:		// 円弧
	case ACT_LINES:		// 連続直線
	case ACT_ALLOW:		// NSV62:矢印図形
		break;
	case ACT_GROUP:		// Group
		break;
	default:
		i = ppdOrg->ulSizeOfData;	// ここにDLL index no.がセットされている
		if( pprgGlobal->getpartsdllinfoaddr(i)->procIppiOnCommand != NULL ){
			lRet = 0;
			bRet = pprgGlobal->getpartsdllinfoaddr(i)->procIppiOnCommand(
				&pudData, IPPI_COMMAND_SET_DEVICE_DATA, NULL, &lRet);
			if(bRet && lRet==2)
				return 2;	// 00.7.8 モニタアドレス再登録が必要 現状では折れ線グラフ部品
		}
		break;
	}
	
	return(1);
}



// MODULE   : PNLSetDataAllProj
// ABSTRACT : １部品のデータセット
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-09-30    普家浩文
// UPDATE   :
//* @todo 1. 2017.05.27 [APT16-023]ポップアップ上に数値表示部品が置いてあり、そこにインデックス指定のアドレスが割り付けられている場合、インデックスの値を変更しても、表示更新がかからない。
int WINAPI PNLSetDataAllProj(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal)
{
	PPANEL_DATA *pppdTemp;
	PPANEL_RUN_WINDOW pprwGlobal;
	int i,rc;
	BOOL bFrame = FALSE;
	int	iRet;
	
	ASSERT(pprgGlobal != NULL);
	
	//	ウィンドウは１つ
	pprwGlobal = pprgGlobal->getrunwindow();
	if ( pprwGlobal == NULL )
		return(1);
	if ( pprwGlobal->getpageload() == 0 )			//	画面ロード済みフラグ
		return(1);

	// 2006.11.07 [NSV660C] 時刻合わせで使用するアドレスのモニタ値取得
	BOOL bEntry = FALSE;
	if( pprgGlobal->getsbswinit() == 1 && VLA_TR1001() == NO_ERROR ){
		if( pprwGlobal->getcrntpage() <= IDOL_PANEL_NO ){
			bEntry = TRUE;
		}
	}else{
		if( pprwGlobal->getcrntpage() < IDOL_PANEL_NO ){
			bEntry = TRUE;
		}
	}
	if( bEntry ){
		PNLSetDataSetTime( pprgGlobal, pprwGlobal );
	}

	pppdTemp = pprgGlobal->getrunwindow()->getpdpage();
	if ( pppdTemp == NULL )
		return(1);
#ifdef _LINUX
	pprgGlobal->setindataallproject(1);		// 00.10.2 K.Konomi 値変化時のマクロエラー後の数値文字入力のｲﾝﾀｰﾛｯｸのため
#endif

	for ( i = 0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ )
	{
		if ( pppdTemp[i] == NULL )
			break;
		if ((rc= PNLSetData(hWnd, pppdTemp[i], pprgGlobal, pprwGlobal,NULL)) == -1 ){
#ifdef _LINUX
			pprgGlobal->setindataallproject(0);		// 00.11.30 K.Konomi 値変化時のマクロエラー後の数値文字入力のｲﾝﾀｰﾛｯｸのため
#endif
			return(-1);
		}
		if(rc==2){
			bFrame = TRUE;
		}
	}
	if( bFrame == TRUE ){
		pprwGlobal->setframechange(1);

		//todo 1.[APT16-023]ポップアップ上に数値表示部品が置いてあり、そこにインデックス指定のアドレスが割り付けられている場合、インデックスの値を変更しても、表示更新がかからない。
		short nWcnt;
		PNLCommEnd(pprgGlobal->getrunwindow());			// stop message comm.
		for(nWcnt = 0; nWcnt < pprgGlobal->getmaxopen(); nWcnt++){
			if(pprgGlobal->getchildrunwindow(nWcnt)){
				PNLRecalcLocalDev(hWnd,pprgGlobal,pprgGlobal->getchildrunwindow(nWcnt));	// recalc local device
			}
		}
		iRet = PNLFrameStart(pprgGlobal->getrunwindow());			// start new message comm.		

#ifdef _LINUX		// 00.10.2 K.Konomi 値変化時のマクロエラー後の数値文字入力のｲﾝﾀｰﾛｯｸのため
		pprgGlobal->setindataallproject(0);
#endif
		/* メモリアロケートエラーチェック追加 2000.11.10 */
		if ( iRet == -12 ){
			PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0, (LPARAM)SYS_MENU_PAGE);
			return( iRet );
		}
		return 2;
	}
#ifdef _LINUX		// 00.10.2 K.Konomi 値変化時のマクロエラー後の数値文字入力のｲﾝﾀｰﾛｯｸのため
	pprgGlobal->setindataallproject(0);
#endif
	return(1);
}


/**
 * PNLSetDataAllPage()\n
 * １部品のデータをセットする関数です。\n
 *
 * @param HWND hWnd \n
 *         I: ｳｨﾝﾄﾞｳﾊﾝﾄﾞﾙ
 * @param PPANEL_RUN_WINDOW pprwGlobal\n
 *         I: Windows毎ｸﾞﾙｰﾊﾞﾙ構造体
 *
 * @return int 1:成功/-1:失敗/2:ﾌﾚｰﾑ切替
 * 
 * @see PNLReadReceive()
 * @todo 1. 2004.06.17 CPROCからのｲﾍﾞﾝﾄを受けるため新規作成
 * @todo 2. 2017.05.27 [APT16-023]ポップアップ上に数値表示部品が置いてあり、そこにインデックス指定のアドレスが割り付けられている場合、インデックスの値を変更しても、表示更新がかからない。
*/
int WINAPI PNLSetDataAllPage(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal)
{
	PPANEL_DATA *pppdTemp;
	PPANEL_RUN_GLOBAL pprgGlobal;
	int i,rc;
	BOOL bFrame = FALSE;
	int	iRet;						/* 戻り値 2000.11.10 */
	
	ASSERT(pprwGlobal != NULL);
	
	pprgGlobal = pprwGlobal->getrunglobal();
	pprgGlobal->setrunwindow(pprwGlobal);
	
	// 2006.11.07 [NSV660C] 時刻合わせで使用するアドレスのモニタ値取得
	BOOL bEntry = FALSE;
	if( pprgGlobal->getsbswinit() == 1 && VLA_TR1001() == NO_ERROR ){
		if( pprwGlobal->getcrntpage() <= IDOL_PANEL_NO ){
			bEntry = TRUE;
		}
	}else{
		if( pprwGlobal->getcrntpage() < IDOL_PANEL_NO ){
			bEntry = TRUE;
		}
	}
	if( bEntry ){
		PNLSetDataSetTime( pprgGlobal, pprwGlobal );
	}

	pppdTemp = pprgGlobal->getrunwindow()->getpdpage();
	if ( pppdTemp == NULL )
		return(1);
#ifdef _LINUX		// 00.10.2 K.Konomi 値変化時のマクロエラー後の数値文字入力のｲﾝﾀｰﾛｯｸのため
	pprgGlobal->setindataallpage(1);
#endif
	for ( i = 0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ )
	{
		if ( pppdTemp[i] == NULL )
			break;
		if ((rc=PNLSetData(hWnd, pppdTemp[i], pprgGlobal, pprwGlobal,NULL)) == -1 ){
#ifdef _LINUX		// 00.11.30 K.Konomi 値変化時のマクロエラー後の数値文字入力のｲﾝﾀｰﾛｯｸのため
			pprgGlobal->setindataallpage(0);
#endif
			return(-1);
		}
		if(rc==2){
			bFrame = TRUE;
		}
	}
	
	if( bFrame == TRUE ){
		pprwGlobal->setlocalframe(1);
		pprwGlobal->setframechange(1);

		//todo 2.[APT16-023]ポップアップ上に数値表示部品が置いてあり、そこにインデックス指定のアドレスが割り付けられている場合、インデックスの値を変更しても、表示更新がかからない。
		short nWcnt;
		PNLCommEnd(pprgGlobal->getrunwindow());			// stop message comm.
		for(nWcnt = 0; nWcnt < pprgGlobal->getmaxopen(); nWcnt++){
			if(pprgGlobal->getchildrunwindow(nWcnt)){
				PNLRecalcLocalDev(hWnd,pprgGlobal,pprgGlobal->getchildrunwindow(nWcnt));	// recalc local device
			}
		}
		iRet = PNLFrameStart(pprgGlobal->getrunwindow());			// start new message comm.		

		pprwGlobal->setlocalframe(0);
#ifdef _LINUX		// 00.10.2 K.Konomi 値変化時のマクロエラー後の数値文字入力のｲﾝﾀｰﾛｯｸのため
		pprgGlobal->setindataallpage(0);
#endif
		/* メモリアロケートエラーチェック追加 2000.11.10 */
		if ( iRet == -12 ){
			PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0, (LPARAM)SYS_MENU_PAGE);
			return( iRet );
		}
		return 2;
	}
#ifdef _LINUX		// 00.10.2 K.Konomi 値変化時のマクロエラー後の数値文字入力のｲﾝﾀｰﾛｯｸのため
	pprgGlobal->setindataallpage(0);
#endif
	return(1);
}



/**
 * PNLSetDataDefault() \n
 * １部品のデフォルトデータをセットする関数です。\n
 *
 * @param HWND hWnd \n
 * 			I: Windowsハンドル
 * @param PPANEL_DATA ppdOrg \n
 * 			I: 部品データ
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *      	I: ラン専用GLobal構造体のポインタ \n
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 *      	I: ラン専用Window毎GLobal構造体のポインタ \n
 * @param short nDataValid \n
 * 			I: データ有効無効フラグ（未使用）
 * @return NONE
 * @see PNLLoadPanelPartsData()
 * @note ユーザ定義動画はサポート外のため、デバッグ未実施
*/
void WINAPI PNLSetDataDefault(
							  HWND hWnd,
							  PPANEL_DATA ppdOrg, 
							  PPANEL_RUN_GLOBAL pprgGlobal,
							  PPANEL_RUN_WINDOW pprwGlobal,
							  short nDataValid)
{
	int i;
	PANEL_USER_DLL pudData;
	long lRet;
	BOOL bRet;
	PPANEL_DATA *pppdTemp;
    PANEL_CONTENTS pnlContents;                 //  動画毎の実データポインタ 
    PPANEL_TABLE_RUN ppnlTableRun;              //  表動画データ 
    PPANEL_FRAME_RUN ppnlFrameRun;              //  フレーム動画データ 
    PPANEL_USER_RUN ppnlUserRun;                //  ユーザ定義動画データ 
    PPANEL_TABLE_USER_RUN ppnlTableUserRun;     //  表USER動画データ 
	int iMax;
	WORD wPage;	/* int wPage */					///[NSV6.261] ﾌﾚｰﾑﾍﾟｰｼﾞ取得関数のｴﾗｰｺｰﾄﾞが0xFFFF.
	///			  ﾌﾚｰﾑﾍﾟｰｼﾞ範囲外ﾁｪｯｸをWORD型で統一するため,WORD型に変更する 2005.10.03
	WORD *pw=NULL;
	
	ASSERT(ppdOrg != NULL);
	ASSERT(pprwGlobal != NULL);
	
	pudData.setprwGlobal(pprwGlobal);
	pudData.setprgGlobal(pprgGlobal);
	pudData.setpdData(ppdOrg);
	pudData.setpppdPage(pprwGlobal->getpdpage());
	pudData.setdataValid(nDataValid);
	
    pnlContents = ppdOrg->pnlContents;          //  動画毎の実データポインタ 
	switch(ppdOrg->wType){
	case ACT_TABLE:				//  表動画 
		ppnlTableRun = pnlContents.ppnlTableRun;
		
		//	表内部の部品表示
		iMax = (int)ppnlTableRun->nXCell * (int)ppnlTableRun->nYCell;
		pppdTemp = ppnlTableRun->pppnldataCell;
		if ( pppdTemp == NULL )
			return;
		
		//	再帰呼出をする
		for ( i = 0 ; i < iMax ; i++ ){
			if ( pppdTemp[i] == NULL )
				break;
			PNLSetDataDefault(hWnd, pppdTemp[i], pprgGlobal, pprwGlobal,nDataValid);
		}
		break;
	case ACT_FRAME:				//  フレーム動画 
		ppnlFrameRun = pnlContents.ppnlFrameRun;
		pw = pprwGlobal->getlocaldevnum();
		PNLAdrCopy2NumDefault(&ppnlFrameRun->numrPage,
			&ppnlFrameRun->addressPage, pw,nDataValid);
		PNLAdrCopy2NumDefault(&ppnlFrameRun->numrCtrlInput,
			&ppnlFrameRun->addressCtrlInput, pw,nDataValid);
		PNLAdrCopy2NumDefault(&ppnlFrameRun->numrCtrlDisp,
			&ppnlFrameRun->addressCtrlDisp, pw,nDataValid);
		
		//	デフォルト設定は表示ページ番号に関係なくおこなう
		if ( ppnlFrameRun->ppppnldataCell == NULL )
			return;
		//	表示ページ番号のみ登録
		WORD wPageMax;
		if( pprgGlobal->gettestmode() ){
			PNLGetFramePage(ppdOrg,pprwGlobal,1);		// 2000.2.13
			wPage = 0;
			wPageMax = ppnlFrameRun->wPageMax;
		}else{
			wPage = PNLGetFramePage(ppdOrg,pprwGlobal,1);
			wPageMax = wPage+1;
			if ( wPage >= ppnlFrameRun->wPageMax ){
				//	範囲外
				break;							//	非表示
			}
		}
		for ( ; wPage < wPageMax ; wPage++ )
		{
			//	フレーム内部の部品
			iMax = (int)ppnlFrameRun->pwActNumInPage[wPage];
			pppdTemp = ppnlFrameRun->ppppnldataCell[wPage];
			if ( pppdTemp == NULL ){
				continue;
			}			
			//	再帰呼出をする
			for ( i = 0 ; i < iMax ; i++ ){
				if ( pppdTemp[i] == NULL )
					break;
				PNLSetDataDefault(hWnd, pppdTemp[i], pprgGlobal,pprwGlobal,0);	// frame内はまずはデータ無効とする
			}
		}
		break;
	case ACT_USER:				//  ユーザ定義動画 
		ppnlUserRun = pnlContents.ppnlUserRun;
		pw = pprwGlobal->getlocaldevnum();
		PNLLoadUserDef(ppdOrg, pprgGlobal, 1);
		PNLAdrCopy2NumDefault(&ppnlUserRun->numrCtrlDisp,
			&ppnlUserRun->addressCtrlDisp, pw,nDataValid);
		PNLAdrCopy2NumDefault(&ppnlUserRun->numrCtrlInput,
			&ppnlUserRun->addressCtrlInput, pw,nDataValid);
		PNLDispUserDefault(pprgGlobal, pprgGlobal->getdllinfo(), 
			(char *)ppdOrg->pnlContents.ppnlUser->szLibName, ppdOrg, NULL,
			NULL, 0, 0, &pudData);
		break;
	case ACT_TABLE_USER:		//  表USER動画 
		ppnlTableUserRun = pnlContents.ppnlTableUserRun;
		
		//	表内部の部品表示
		iMax = (int)ppnlTableUserRun->nXCell * (int)ppnlTableUserRun->nYCell;
		pppdTemp = ppnlTableUserRun->pppnldataCell;
		if ( pppdTemp == NULL )
			return;
		
		//	再帰呼出をする
		for ( i = 0 ; i < iMax ; i++ ){
			if ( pppdTemp[i] == NULL )
				break;
			PNLSetDataDefault(hWnd, pppdTemp[i], pprgGlobal, pprwGlobal,nDataValid);
		}
		break;
	case ACT_RECT:		// 矩形
	case ACT_OVAL:		// 円
	case ACT_LINE:		// 直線
	case ACT_POLY:		// 多角形
	case ACT_PIE:		// 扇形
	case ACT_ARC:		// 円弧
	case ACT_LINES:		// 連続直線
	case ACT_ALLOW:		// NSV62:矢印図形
		break;
	case ACT_GROUP:		// Group
		break;
	default:
		i = ppdOrg->ulSizeOfData;	// ここにDLL index no.がセットされている
		if( pprgGlobal->getpartsdllinfoaddr(i)->procIppiOnCommand != NULL ){
			bRet = pprgGlobal->getpartsdllinfoaddr(i)->procIppiOnCommand(
				&pudData, IPPI_COMMAND_SET_DEVICE_DEFAULT, NULL, &lRet);
		}
		break;
	}
}


///////////////////////////////////////////////////////////////////////////////
/**
* PNLSetDataAllPageDefault()
* 画面上にある全部品データのデフォルト設定を行う関数です \n
* @param HWND hWnd \n
*         I: Windowハンドル
* @param PPANEL_RUN_GLOBAL  pprgGlobal \n
*         I: RUN専用GLOBAL構造体のﾎﾟｲﾝﾀ
* @param PPANEL_RUN_WINDOW  pprwGlobal \n
*         I: 画面用GLOBAL構造体のﾎﾟｲﾝﾀ
* @return NONE
* @see PNLSetDataAllProj() 
* @note 2003.10.17 表示中のみﾛｷﾞﾝｸﾞするデータログの登録がﾎﾟｯﾌﾟｱｯﾌﾟ表示時、ﾍﾞｰｽで登録されるためﾃﾞﾊﾞｲｽ点数をその分\n
*                  加算しておくようにする。
*
* @todo 1. 2004.01.30 NSV6:本体でのﾃﾞｰﾀﾛｸﾞﾃﾞﾌｫﾙﾄｾｯﾄは、表示中のみとする。
* @todo 2. 2004.08.03 NSV6.1(YKK対応):ﾌﾟﾛｼﾞｪｸﾄﾄﾘｶﾞﾏｸﾛ用のﾃﾞﾌｫﾙﾄｾｯﾄ処理追加
* @todo 3. 2004.11.16 NSV603C:通信性能改善(SB/SWﾓﾆﾀをﾗﾝで実施)
* @todo 4. 2005.03.15 NSV7(NSJ対応):新ｼｽﾃﾑﾒﾆｭｰ画面切替え対応
* @todo 5.	2006.06.01 [NSV6266A]イビデン対応
* @todo 5.	2006.09.19 [NSV670]NT互換標準化対応\n
*
* @todo 5. 2006.06.01 [NSV6266A]イビデン対応
* @todo 6. 2006.11.07 [NSV660C]時刻合わせで使用するアドレスを追加
* @todo 7. 2007.10.02 [NSV700A]日本電産ｷｮｰﾘ向けｽｸﾘｰﾝｾｰﾊﾞ間接指定対応
* @todo 8. 2007.12.21 [NSV710]日本電産ｷｮｰﾘ向けﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞ間接指定対応
* @todo 9. 2008.07.16 [NSV810]NS15ﾌｧﾝｸｼｮﾝｷｰ用設定ｱﾄﾞﾚｽの初期化処理追加
* @todo 10. 2008.08.06 [NSV802]日本電産ｷｮｰﾘ向けｼｽﾃﾑﾒﾆｭｰ表示中ﾛｷﾞﾝｸﾞ停止
* @todo 11. 2008.11.03 [NSV820]日圧向け個別対応
* @todo 11.	2008.12.19 [NSV820]ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送対応
*/
void WINAPI PNLSetDataAllPageDefault(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal,
									 PPANEL_RUN_WINDOW pprwGlobal)
{
	PPANEL_DATA *pppdTemp;
	int i;
	PPANEL_BLINK ppnlBlink;            //  フリッカデータ
	PNUM_NUM_RUN pnnrTemp;
	/* XXX */
	void *pw = (void*)pprgGlobal->getrunwindow();
	
	ASSERT(pprwGlobal != NULL);
	
	pppdTemp = pprwGlobal->getpdpage();
	
	if( pprgGlobal->getmessagevalid() == 0 ){
		//	ローカルデバイス数
		pprwGlobal->setlocaldevnumall(0);
		pprgGlobal->setrunwindow(pprwGlobal);
		if(pprwGlobal->getwindowid()==0){
			// ローカルデバイスのindex付きが有るかのフラグをリセット
			PNLResetLocalIndexFlag();
		}
	}
	
	if( pprgGlobal->getmessagevalid() == 0 || pprgGlobal->getrunwindow() == NULL ){
		//	部品データのデフォルト
		for ( i = 0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ )
		{
			if ( pppdTemp == NULL) break;
			if ( pppdTemp[i] == NULL ) break;
			PNLSetDataDefault(hWnd, pppdTemp[i], pprgGlobal, pprwGlobal,0);
		}
	}
	
	//	フリッカデータのデフォルト
	ppnlBlink = pprwGlobal->getpfgpage()->pnlBlink;         //  フリッカアドレス
	pnnrTemp = pprwGlobal->getblink();					//	フリッカデータ
	for ( i = 0 ; i < BLINK_NUM ; i++ )
	{
		PNLAdrCopy2NumDefault(&pnnrTemp[i], &ppnlBlink[i].addressCtrlDisp,
			pprwGlobal->getlocaldevnum(),0);
	}
	pprgGlobal->setrunwindow((PPANEL_RUN_WINDOW)pw);
	
	/// todo 4. [NSV7]NSJ対応:ﾓﾆﾀﾌﾗｸﾞがONのものだけ監視
	int nInfo =PNLGetBackGroundMonitor(pprgGlobal, pprwGlobal->getcrntpage());
	
#ifdef _LINUX /* 2001.07.05 NS_V11_186関係不具合対応(S) */
	/* ポップアップの有無にかかわらず常のデバイスの再設定を行う */
	PANEL_USER_DLL pudData;
	memset(&pudData,0,sizeof(pudData));
	pudData.setprwGlobal(pprwGlobal);
	pudData.setprgGlobal(pprgGlobal);
	if( pprgGlobal->istrendset()&&(nInfo&DLOG_MONITOR_FALG) ){
		/// todo 1. NSV6
		pprgGlobal->trendset(&pudData, 3);
	}
#endif /* 2001.07.05 NS_V11_186関係不具合対応(E) */
	if(pprwGlobal->getwindowid() > 0){
		return;
	}
#ifdef _LINUX /* ｼｽﾃﾑﾒﾆｭｰ時は、処理しない */
	// 2006.06.01	todo 5.
	BOOL bEntry = FALSE;
	if( pprgGlobal->getsbswinit() == 1 && VLA_TR1001() == NO_ERROR
	|| pprgGlobal->getNexTSPLCCheck() == 1 && VLA_TR1001() == NO_ERROR ){
		if (pprwGlobal->getcrntpage() <= IDOL_PANEL_NO ) {
			bEntry = TRUE;
		}
	}else{
		if (pprwGlobal->getcrntpage() < IDOL_PANEL_NO ) {
			bEntry = TRUE;
		}
	}
	if(bEntry == TRUE){
#endif /* _LINUX */
		/// todo 10. [NSV802] ﾃﾞｰﾀﾛｷﾞﾝｸﾞ開始させる
		IPSSAccessTrendData( (void *)&pudData, 10, 0 );
		
		if( pprgGlobal->isalarmset()&&(nInfo&ALARM_MONITOR_FALG) ){
			pprgGlobal->alarmset(&pudData, 1, 1);
		}
#ifndef _LINUX /* 2001.07.05 NS_V11_186関係不具合対応(S) */
		if( pprgGlobal->istrendset()&&(nInfo&DLOG_MONITOR_FALG) ){
			pprgGlobal->trendset(&pudData, 1);
		}
#endif /* 2001.07.05 NS_V11_186関係不具合対応(E) */
		
		if( pprgGlobal->isdblockset()&&(nInfo&DBLK_MONITOR_FALG)){
			pprgGlobal->dblockset(&pudData, 1);
		}
		if( (nInfo&PTRG_MONITOR_FALG) ){
			/// todo 2. NSV6.1 ﾌﾟﾛｼﾞｪｸﾄﾄﾘｶﾞﾏｸﾛ用ﾃﾞﾌｫﾙﾄ設定処理追加
			PNLSetProjectMacro(&pudData, 1 );
		}
		if( (nInfo&SBSW_MONITOR_FALG) ){
			/// todo 3. [NSV603C]通信性能改善(SB/SWのモニタ登録)
			ADDRESS_NUM addrDefaultSB = {0};
			ADDRESS_NUM addrDefaultSW = {0};
			ADDRESS_NUM addrDefaultSE = {0};	///< todo 5. 2006.09.19  [NSV670] NT互換標準化 ウインドウ制御エリアのアドレス追加
			ULONG		ulSbExgFlag,ulSwExgFlag[2];

			int nCnt=PNLLDGetSystemMemoryAddress(	&pudData,
													&addrDefaultSB,
													&ulSbExgFlag,
													&addrDefaultSW,
													ulSwExgFlag,
													&addrDefaultSE );
			if ( nCnt > 0 ) {			// SBSWﾓﾆﾀ点数分加算
				pprwGlobal->addlocaldevnum(0, nCnt);
			}
		}

		// todo 6.
		// 時刻合わせで使用するアドレス 
		PNLSetDefaultSetTime( pprgGlobal, pprwGlobal, 0 );

		// todo 7.[NSV700A]
		// ｽｸﾘｰﾝｾｰﾊﾞ起動時間間接指定で使用するアドレスの初期化(初回登録)
		PNLSetDefaultScreenSaverTime( pprgGlobal, pprwGlobal, 0 );

		/*todo 8.[NSV710]*/
		/*ﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞ間接指定で使用するアドレスの初期化(初回登録)*/
		PNLSetDefaultTouchCtrl(pprgGlobal, pprwGlobal, 0);

		/*todo 9.[NSV810]*/
		/*NS15ﾌｧﾝｸｼｮﾝｷｰで使用するアドレスの初期化(初回登録)*/
		PNLSetDefaultFunctionKey(pprgGlobal, pprwGlobal, 0);

		/*todo 11.[NSV820]日圧向け個別対応*/
		/*個別対応 制御用ビットのアドレスの初期化*/
		PNLSetDefaultDataLoggerFileCtrlBit(pprgGlobal, pprwGlobal, 0);

		/*todo 11.[NSV820]*/
		/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送のﾄﾘｶﾞｱﾄﾞﾚｽの初期化*/
		DevDataTranceSetAddress(&pudData,
								DEVDATA_MONITOR_INIT,	/*モニタ情報初期化*/
								1);						/*NSﾗﾝにて実行*/
	} else {
		/// システムメニュー表示中のため、
		/// todo 10. [NSV802] ﾃﾞｰﾀﾛｷﾞﾝｸﾞ停止させる
		IPSSAccessTrendData( (void *)&pudData, 9, 0 );
	}
}

void WINAPI PNLSetDataAllPageDefaultReset(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal,
										  PPANEL_RUN_WINDOW pprwGlobal)
{
	//	ローカルデバイス数
	pprwGlobal->setlocaldevnumall(0);
	// ローカルデバイスのindex付きが有るかのフラグをリセット
	PNLResetLocalIndexFlag();
}

///////////////////////////////////////////////////////////////////////////////
/**
* PNLRecalcLocalDev()
* フレーム切り換え時のローカルデバイス再設定する関数です \n
* @param HWND hWnd \n
*         I: Windowハンドル
* @param PPANEL_RUN_GLOBAL  pprgGlobal \n
*         I: RUN専用GLOBAL構造体のﾎﾟｲﾝﾀ
* @param PPANEL_RUN_WINDOW  pprwGlobal \n
*         I: 画面用GLOBAL構造体のﾎﾟｲﾝﾀ
* @return NONE
* @see PNLSetDataAllProj() 
* @note 2003.10.17 表示中のみﾛｷﾞﾝｸﾞするデータログの登録がﾎﾟｯﾌﾟｱｯﾌﾟ表示時、ﾍﾞｰｽで登録されるためﾃﾞﾊﾞｲｽ点数をその分\n
*                  加算しておくようにする。
* @todo 1. 2004.01.30 NSV6:ﾃﾞｰﾀﾛｸﾞのﾃﾞﾊﾞｲｽ登録は、表示中のみ登録する
* @todo 2. 2004.08.03 NSV6.1(YKK対応):ﾌﾟﾛｼﾞｪｸﾄﾄﾘｶﾞﾏｸﾛ用のﾃﾞﾌｫﾙﾄｾｯﾄ処理追加
* @todo 3. 2004.11.16 NSV603C:通信性能改善(SB/SWﾓﾆﾀをﾗﾝで実施)
* @todo 4. 2005.03.15 NSV7(NSJ対応):新ｼｽﾃﾑﾒﾆｭｰ画面切替え対応
* @todo 5.	2006.08.07 [NSV6268]イビデン対応 \n
* @todo 6.	2006.09.19  ウインドウ制御エリアのアドレス追加\n
* @todo 7. 2007.10.02 [NSV700A]日本電産ｷｮｰﾘ向けｽｸﾘｰﾝｾｰﾊﾞ間接指定対応
* @todo 8. 2007.12.21 [NSV710]日本電産ｷｮｰﾘ向けﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞ間接指定対応
* @todo 9. 2008.07.16 [NSV810]NS15ﾌｧﾝｸｼｮﾝｷｰ用設定ｱﾄﾞﾚｽの初期化処理追加
* @todo 10. 2008.11.03 [NSV820]日圧向け個別対応
* @todo 10.	2008.12.19 [NSV820]ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送対応
*/
void WINAPI PNLRecalcLocalDev(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal,
							  PPANEL_RUN_WINDOW pprwGlobal)
{
	PPANEL_DATA *pppdTemp;
	int i;
	PPANEL_BLINK ppnlBlink;            //  フリッカデータ
	PNUM_NUM_RUN pnnrTemp;
	PPANEL_ALARM_RUN pAlarm;
	PPANEL_ALARM_ITEM_RUN pItem;	
	
	ASSERT(pprwGlobal != NULL);
	ASSERT(pprgGlobal != NULL);
	
	pppdTemp = pprwGlobal->getpdpage();
	
	//	ローカルデバイス数
	pprwGlobal->setlocaldevnumall(0);
	pprgGlobal->setrunwindow(pprwGlobal);
	if(pprwGlobal->getwindowid()==0){
		// ローカルデバイスのindex付きが有るかのフラグをリセット
		PNLResetLocalIndexFlag();
	}
	//	部品データの再計算
	for ( i = 0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct; i++ )
	{
		if ( pppdTemp == NULL )	break;
		if ( pppdTemp[i] == NULL )	break;
		PNLSetDataDefault(hWnd, pppdTemp[i], pprgGlobal, pprwGlobal,1);
	}
	
	//	フリッカデータの再計算
	ppnlBlink = pprwGlobal->getpfgpage()->pnlBlink;         //  フリッカアドレス
	pnnrTemp = pprwGlobal->getblink();						//	フリッカデータ
	for ( i = 0 ; i < BLINK_NUM ; i++ )
	{
		PNLAdrCopy2NumDefault(&pnnrTemp[i], &ppnlBlink[i].addressCtrlDisp,
												pprwGlobal->getlocaldevnum(),1);
	}

	/// todo 4. [NSV7]NSJ対応:ﾓﾆﾀﾌﾗｸﾞがONのものだけ監視
	int nInfo =PNLGetBackGroundMonitor(pprgGlobal, pprwGlobal->getcrntpage());
	
	PANEL_USER_DLL pudData;
	memset(&pudData,0,sizeof(pudData));
	pudData.setprwGlobal(pprwGlobal);
	pudData.setprgGlobal(pprgGlobal);
#ifdef _LINUX /* 2001.07.05 NS_V11_186関係不具合対応(S) */
	/* ポップアップの有無にかかわらず常のデバイスの再設定を行う */
	if( pprgGlobal->istrendset()&&(nInfo&DLOG_MONITOR_FALG) ){
		// todo 1. NSV6:本体ﾗﾝでは表示中のみ登録
		pprgGlobal->trendset(&pudData, 3);
	}
#endif /* 2001.07.05 NS_V11_186関係不具合対応(E) */
	if(pprwGlobal->getwindowid() > 0){
		return;
	}
	
	// 2006.08.07	todo 5.
	// システムメニュー中でもイビデン対応の場合、通信できているときは登録する
	BOOL bEntry = FALSE;
	if( pprgGlobal->getsbswinit() == 1 && VLA_TR1001() == NO_ERROR
	|| pprgGlobal->getNexTSPLCCheck() == 1 && VLA_TR1001() == NO_ERROR ){
		if (pprwGlobal->getcrntpage() <= IDOL_PANEL_NO ) {
			bEntry = TRUE;
		}
	}else{
		if (pprwGlobal->getcrntpage() < IDOL_PANEL_NO ) {
			bEntry = TRUE;
		}
	}
	if(bEntry == TRUE){
		
		if( pprgGlobal->isalarmset() && (nInfo&ALARM_MONITOR_FALG) ){
			pprgGlobal->alarmset(&pudData, 1, 1);
		}
#ifndef _LINUX /* 2001.07.05 NS_V11_186関係不具合対応(S) */
		if( pprgGlobal->istrendset() && (nInfo&DLOG_MONITOR_FALG) ){
			pprgGlobal->trendset(&pudData, 1);
		}
#endif /* 2001.07.05 NS_V11_186関係不具合対応(E) */
		if( pprgGlobal->isdblockset() && (nInfo&DBLK_MONITOR_FALG) ){
			pprgGlobal->dblockset(&pudData, 1);
		}
		/// todo 2. NSV6.1 ﾌﾟﾛｼﾞｪｸﾄﾄﾘｶﾞﾏｸﾛ用ﾃﾞﾌｫﾙﾄ設定処理追加
		if( (nInfo&PTRG_MONITOR_FALG) ) {
			PNLSetProjectMacro(&pudData, 1 );
		}
		if( (nInfo&SBSW_MONITOR_FALG) ) {
			/// todo 3. [NSV603C]通信性能改善(SB/SWのモニタ登録)
			ADDRESS_NUM addrDefaultSB = {0};
			ADDRESS_NUM addrDefaultSW = {0};
			/// todo 6.	2006.09.19 [NSV670] NT互換標準化  ウインドウ制御エリアのアドレス追加
			ADDRESS_NUM addrDefaultSE = {0};
			ULONG		ulSbExgFlag,ulSwExgFlag[2];

			int nCnt=PNLLDGetSystemMemoryAddress(&pudData,
				&addrDefaultSB,
				&ulSbExgFlag,
				&addrDefaultSW,
				ulSwExgFlag,
				&addrDefaultSE );
			if ( nCnt > 0 ) {			// SBSWﾓﾆﾀ点数分加算
				pprwGlobal->addlocaldevnum(0, nCnt);
			}
		}
		// todo 6.
		// 時刻合わせで使用するアドレス 
		PNLSetDefaultSetTime( pprgGlobal, pprwGlobal, 1 );

		// todo 7.[NSV700A]
		// ｽｸﾘｰﾝｾｰﾊﾞ起動時間間接指定で使用するアドレスの初期化(再登録)
		PNLSetDefaultScreenSaverTime( pprgGlobal, pprwGlobal, 1 );

		/*todo 8.[NSV710]*/
		/*ﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞ間接指定で使用するアドレスの初期化(再登録)*/
		PNLSetDefaultTouchCtrl(pprgGlobal, pprwGlobal, 1);
		
		/*todo 9.[NSV810]*/
		/*NS15ﾌｧﾝｸｼｮﾝｷｰで使用するアドレスの初期化(再登録)*/
		PNLSetDefaultFunctionKey(pprgGlobal, pprwGlobal, 1);

		/*todo 10.[NSV820]日圧向け個別対応*/
		/*個別対応 制御用ビットのアドレスの初期化*/
		PNLSetDefaultDataLoggerFileCtrlBit(pprgGlobal, pprwGlobal, 1);

		/*todo 10.[NSV820]*/
		/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送のﾄﾘｶﾞｱﾄﾞﾚｽの初期化*/
		DevDataTranceSetAddress(&pudData,
								DEVDATA_MONITOR_INIT,	/*モニタ情報初期化*/
								1);						/*NSﾗﾝにて実行*/

	}
}
