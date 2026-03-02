// ============================================================================
// @(h) PAGE.cpp		   		( '01.08.01 S.Nakata )
// @(h) PAGE.cpp		   		( '00.09.08 S.Nakata )
// @(h) PAGE.cpp

//
// @(s) 画面選択
//
// 修正履歴: 00/09/08 一括処理の場合、すべてのポートが完全に受信完了後実行するように修正
//	         00/10/04 パスワード入力ダイアログが画面からはみ出す
//           2000/10/04 圧縮保存しているシートがひらかない
//           2000/10/05 s.nakamura ページ番号のBCD変換
//           2000/10/06 ポップアップのフォントが変わってしまう
//           2000/10/10 圧縮保存しているシート(ページ)がひらかない
//           2000/10/11 Connecting画面表示時にﾌﾟﾛｼﾞｪｸﾄﾛｰﾄﾞ時ﾏｸﾛ実行しないようにする
//           2000/10/13 ポップアップ内の部品がずれて表示される
//			 2000/10/14 Page切換で既に開いているpopupの時モーダルフラグをセット
//           2000/10/27 /fr2を見に行く
//           2000/10/27 メモリ残量 より大きいファイルは読まない
//           2000/10/27 画面切換でエラー発生時は、画面切換ストローブOFF
//           2000/11/01 APTではﾃｽﾄﾓｰﾄﾞ時はフレーム番号は常に０
//			 2000/11/09 画面データ確認で2000点以上の場合に画面データ確認へ戻るように修正
//			 2000/11/09 キーパッド表示により2000点以上になった場合は入力中フラグをクリア
//			 2000/11/10 メモリアロケートエラーの場合にシステムメニューへ移行するよう修正
//			 2000/11/25 起動画面表示時の画面履歴登録を初期画面にするように修正
//			 2000/11/29 シート読み出しでエラーの場合は、即エラーにするように修正
//			 2000/12/05 起動画面から復旧後のﾏｸﾛSHOWPAGEを実行可能にするように修正
//			 2000/12/05 T.Shimizu PNLSetDataAllPageの前に背景クリアするように変更
//           2001/04/13 S.Nakata 同一ﾋﾞｯﾄﾊﾟﾀｰﾝ32767個連続の場合の圧縮処理との整合性不具合
//           2001/08/01 S.Nakata Ver2対応（ｼｽﾃﾑﾎﾟｯﾌﾟｱｯﾌﾟ画面開始番号変更）
//			 2001/10/05 T.Shimizu ﾌﾚｰﾑ切換、ﾎﾟｯﾌﾟｱｯﾌﾟ表示時に書き残し分書き出し処理を追加
//			 2002/07/29 Ishihara 圧縮画面ﾌｧｲﾙ展開処理改良(Comp_Fread.hを追加)
//                               圧縮画面ﾌｧｲﾙを開く際の初期化処理と後処理を追加

#ifndef TRACE
#if 1
#define TRACE printf
#else
inline void TRACE(...){}
#endif
#endif

#include <unistd.h>
#include "PerformanceTimer.h"

#define	_OPT_PROTOS
#include "IPSSCommonInclude.h"
#include "NsMemMap.h"
#include "comp_fread.h"		// ���k���̧�ٓW�J���(Comp_Fread)�p
#include "pnltable.h"		// 2007.02.27 [NSV700] �R���e���c�@�
#include "RCDLLH.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

static long DeCompress( long lSize, FILE *fpRead, FILE *fpWrite );

// prottype define
void WINAPI PNLFreePanelDataArrayRun(PPANEL_DATA *ppData,PPANEL_RUN_GLOBAL pprgGlobal,short nFreeFlag);

static long WINAPI PNLLoadOverlapParts(FILE *file, PAGE_FILE_HEAD *pPageHead, PPANEL_DATA pInfo );
static long WINAPI PNLLoadPanelPartsData(FILE *file, PPANEL_DATA *ppInfo, PAGE_FILE_HEAD* pPageFileHead, WORD wProjectVer,
										PPANEL_RUN_GLOBAL pprgGlobal, rect *prectFrame, PPANEL_DATA ppdTable,
										WORD wCellX, WORD wCellY ,int iIndex, int nDispFlag );
static long PNLLoadPageFileParts( PPANEL_RUN_GLOBAL pprgGlobal, FILE* file, PAGE_FILE_HEAD *pPageHead );

static long WINAPI PNLConvertOverlapParts( PPANEL_RUN_GLOBAL pprgGlobal, PPAGE_FILE_HEAD pPageHead,
										PPANEL_DATA* pInfo, WORD nSheetPartsNum, BOOL nMaster );

extern int PNLPartsInitFunc( PPANEL_RUN_WINDOW pprwGlobal ,PPANEL_DATA ppdOrg );
void Init1CycleFlags(void);	/* 性能改善：通信１サイクル終了フラグ初期化 */
int  Chk1CycleFlags(void);	/* 性能改善：通信１サイクル終了確認 */
int WINAPI PNLGetLastScreenNumberHistory(PPANEL_RUN_WINDOW pprwGlobal);		/// 2003.01.15 add by S.Nakata:$SW0改善
extern SHORT 	WINAPI VLA_TR0000( VOID );

extern void do_bright_recovery();		//NSv3 porting :

extern COMMON_DATA *wincmn;
extern PPANEL_RUN_GLOBAL pprgGlobalData;		//	アプリケーション共通外部変数
#ifdef SH_4
/* 最も多く使用される部品ヘッダーの変換用なのでstaticで保持 */
static char cPnlDatDmy[SZ_PANEL_DATA] = {0};
#endif
static int nExistPage = 0;
static short *nPageIndex = 0;
/*KIMURA 2000/10/27 �������c�� ���傫���t�@�C���͓ǂ܂Ȃ� start*/
#define USEMEM_SYSMENU (700*1024)	/* システム画面動作のため700K余裕を持っておく */
#define USEMEM_AGS (32*1024)	    /* メッセージボックス表示用のメモリサイズ     */
#define IPW_PTCONFIG					4003	/* システムメニュ：PT動作設定 */
/*KIMURA 2000/11/07 �������`�F�b�N��@�ύX start*/
#define CHKMEM_2ND
#ifdef CHKMEM_2ND
u_int32 free_mem;
#endif/*CHKMEM_2ND*/
/*KIMURA 2000/11/07 �������`�F�b�N��@�ύX end*/


/**
* 	未使用メモリ容量取得\n
*	NS-V1(Ver4以降のHard)用にメインメモリの容量のみ取得する\n
*	アドレス範囲は0x0C400000～0x0E200000
* @param	none
* @return	int		メインメモリ未使用サイズ
* @todo 1. 2007.06.26 [NSV700] NSV7よりワークメモリ先頭アドレスを機種で変更する
*/
int get_free_mem( void )
{
	u_int32 mem_size;
	u_int32 size_a,min_alloc,num_segs,tot_mem;
	int i;
	int fmem_size;
	u_int32 start    =NS_WORK_START;		// ワークメモリ先頭
	u_int32 start_img=NS_IMAGE_START;		// BMPキャッシュ先頭
	u_int32 memInfo[100][2];

	// QVGA(NS5)の場合はメモリマップを変更する
	if( wincmn->getcResolution()=='Q' ){
		start    = NS5_WORK_START;			// ワークメモリ先頭
		start_img= NS5_IMAGE_START;
	}	

	size_a = sizeof(memInfo);
	memset( memInfo, 0x00, sizeof(memInfo) );
	_os_get_blkmap(&start,memInfo,size_a,&min_alloc,&num_segs,&tot_mem,&mem_size);
	fmem_size=0;
	for( i=0 ; i<100 ; i++ ){
		if( memInfo[i][0] == 0 ){ break; }
		if( memInfo[i][0] < start_img ){
			fmem_size += (int)memInfo[i][1];
		}
	}

	return( (int)fmem_size );
}
// MODULE   : check_free_mem
// ABSTRACT : 残りメモリが足りない 1を返す
// FUNCTION : none
// NOTE     :
// RETURN   :
// CREATE   :
// UPDATE   : none
int check_free_mem( void )
{
/*KIMURA 2000/11/07 メモリチェック方法変更 start*/
#ifndef CHKMEM_2ND
	void *start,*buffer;
	u_int32 size_a,min_alloc,num_segs,tot_mem,free_mem;	size_a = 0;
	_os_get_blkmap(start,buffer,size_a,&min_alloc,&num_segs,&tot_mem,&free_mem);
#endif/*CHKMEM_2ND*/
/*KIMURA 2000/11/07 メモリチェック方法変更 end*/

#ifndef _LINUX
	if( free_mem < USEMEM_SYSMENU ){ /* システム画面動作のため余裕を持っておく */
		return( 1 );
	}
#endif //_LINUX
	return( 0 );
}

#ifndef _LINUX
// MODULE   : compare_filesize_freemem
// ABSTRACT : 残りメモリより大きいサイズのファイルなら 1を返す
// FUNCTION : none
// NOTE     :
// RETURN   :
// CREATE   :
// UPDATE   : none
int compare_filesize_freemem( CHAR *sztxtbuf )
{
	struct stat fstat;
/*KIMURA 2000/11/07 メモリチェック方法変更 start*/
#ifndef CHKMEM_2ND
	void *start,*buffer;
	u_int32 size_a,min_alloc,num_segs,tot_mem,free_mem;	size_a = 0;
	_os_get_blkmap(start,buffer,size_a,&min_alloc,&num_segs,&tot_mem,&free_mem);
#endif/*CHKMEM_2ND*/
/*KIMURA 2000/11/07 メモリチェック方法変更 end*/
	if( stat(sztxtbuf, &fstat ) >= 0 ){
		if( free_mem < (fstat.st_size + USEMEM_SYSMENU) ){ /* システム画面動作のため300K余裕を持っておく */
			return( 1 );
		}
	}
	return( 0 );
}
#endif //_LINUX

////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
* ●PNLSelectPageの説明\n
* 画面切り替え処理\n
* フレームウィンドウから画面選択が実施された\n
* つまり新規に子ウィンドウを作成する必要がある\n
 *
* @param HWND				hWnd		I:ウィンドウハンドル\n
* @param UINT				message		I:メッセージ\n
* @param WPARAM				uParam		I:メッセージパラメータ\n
* @param LPARAM				lParam		I:メッセージパラメータ\n
* @param PPANEL_RUN_GLOBAL	pprgGlobal	I:RUN共通構造体\n
* @param int				nMode		I:ページ番号\n
 *
* @return int	画面切り替え結果(1:画面切り替えした／0:画面はもとのまま)\n
 *
* @todo 1. 全部のﾛｰｶﾙﾃﾞﾊﾞｲｽ数を合計してﾁｪｯｸ\n
* @todo 2. 2004.02.02 NSV6:常時ﾛｸﾞ分は、別ﾀｽｸで登録されているのでその分考慮してﾛｰｶﾙﾃﾞﾊﾞｲｽ数をﾁｪｯｸする。\n
* @todo 3. 2004.05.14 NSV6:No5967不具合修正。ﾍﾞｰｽ画面を切り替えるときuiEventChkTblﾌﾗｸﾞ初期化する\n
 * @todo 4. 2005.03.16 NSV7:NSJ対応：ｼｽﾃﾑﾒﾆｭｰ画面表示時は、$TR1901の14ﾋﾞｯﾄ目をONする
 * @todo 5. 2005.06.06 NSV626A:ｲﾋﾞﾃﾞﾝ対応
* @todo 6. 2006.11.13 NT互換ドライバ不具合修正 通知エリアに画面番号を通知するため値が同じでも共有メモリに通知するように変更\n
 * @todo 7. 2006.09.27 [NSV700]NT30にてPLCからの連続画面変更通知を取りこぼす件対応 \n
 *
 * @note	2004-04-26 NSV6 BCD／BIN対応 \n
 * 			2005.12.02 [NSV660] ログアウト監視用開始時刻の再設定を組み込む。
*
* @author	98-09-17    普家浩文 \n
*/
/* XXX */
int WINAPI PNLSelectPage(HWND hWnd, UINT message, WPARAM uParam, LPARAM lParam,
						 PPANEL_RUN_GLOBAL pprgGlobal, int nMode)
{
	//���Ԍv��aruga
	GetMilliSec("Start");

	static PANEL_RUN_WINDOW prwGlobal(0);
	PPANEL_RUN_WINDOW pprwGlobal;
	int i = 0;
	HWND hWndChild;
	PANEL_PASGESEL_DATA ppageselData = {0};
	long lRet = 0;
	int nPC = 0;
	int nCM = 0;
	int iRet = 0;
	WORD	wNum = 0;
	short	sNum = 0;
	long 	lAdrCB=PANEL_SYSMEM_OM_OFFSET;		/* 00/10/27 add by nakata */
	void *pGlobal;		// 00.11.1 K.Konomi
	int nMaxWin;		// 00.11.21 K.Konomi
	short	nVkeyDisp=0;	/* 2003.03.26 */

	ASSERT(pprgGlobal != NULL);

	if ( pprgGlobal->getprojectload() == 0 )
	{
		//	プロジェクトがロードされていない ここには来ない
		return(0);
	}

	prwGlobal.setrunglobal(pprgGlobal);
	prwGlobal.setpageseldata(&ppageselData);

	//	既にページ選択されていれば現在のページをセット
	if ( pprgGlobal->getrunwindow() != NULL )
	{
		ppageselData.wSelPage = pprgGlobal->getrunwindow()->getcrntpage();
	}

	if ( nMode == -1 ) nMode = 0;
	//	�y�[�W���w�肳�ꂽ
	ppageselData.wSelPage = (WORD)nMode;
	//	画面が選択された
	TRACE0(("PNLSelectPage Start Page=%d prjfileData=%p\n",
			ppageselData.wSelPage, pprgGlobal->getprojectdata()));

	PROJECT_FILE *pProj = pprgGlobal->getprojectdata();				//	プロジェクトデータ
	int nPg = ppageselData.wSelPage;
	int nOrgBasePage = -1;

	if(pprgGlobal->getchildrunwindow(0))
	{
		// base window page no. 00.7.27
		nOrgBasePage = pprgGlobal->getchildrunwindow(0)->getcrntpage();
	}

#ifdef _LINUX
	// [NSV841] PT動作設定でバックライト輝度を一時変更後、保存せずに
	// システムメニュ＃PT動作設定を抜けた場合にバックライト輝度が戻す
	// 切り替え前のベース画面の番号を得る
	if ( wincmn->getBacklightType() ){
		TRACE0(("BASE#getcrntpage()=%d\n", nOrgBasePage ));
		if ( (IPW_PTCONFIG == nOrgBasePage)		// 切替前ベース画面がシステムメニューＰＴ動作設定画面
		&&   (IPW_PTCONFIG != nPg )				// かつ、切替先はシステムメニューＰＴ動作設定画面以外
		&& ! PNLIsPopupPage(pProj,nPg)			// かつ、切替先はポップアップ画面ではない
		){
			// バックライト輝度が変更後保存されてないなら輝度を復帰
			do_bright_recovery();
		}
	}
#endif

	if ( pprgGlobal->getrunwindow() != NULL )
	{
		// Popup window
		if((PNLIsPopupPage(pProj,nPg)>0) && pprgGlobal->gettestmode() == 0 )
		{
			int nWcnt;
			int bSWfound = FALSE,m = 0,sRet = 0;
			WORD wSW = 0;
			short sSW = 0;

			if(nPg >= IDOL_PANEL_NO)
			{
				pprgGlobal->addmaxopen(1);
				if ( nPg >= SYS_POPUP_PAGE )
					nWcnt = 1;
				else
					nWcnt = 1+MAX_POPUP_CNT;
			}
			else
			{

				nWcnt = 1;
				for (m=PANEL_SYSCW_POPPAGE0; m <= PANEL_SYSCW_POPPAGE2; m++)
				{
					wSW = PNLGetCWWord(pprgGlobal, m, 0);
					// 2004-04-27	$SWのBCD／バイナリ対応
					sSW = wSW;
					sRet = PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BCD2BIN, &sSW);

					if(sRet == 0 || sSW != nPg) continue;

					// SWに今開こうとしている番号が有ったのでWindowIDはこれにする
					nWcnt = m-PANEL_SYSCW_POPPAGE0+1;
					bSWfound = TRUE;
					break;
				}
			}
			/* todo 2010/04/14 すでに開いている場合も強制OFFを実行しておくように下の場所から移動 */
			/* APT04-050 通信終了前に強制OFFイベントを発行する必要があるためWM_CREATEから移動 */
			/* todo 13. パスワードダイアログはここでクリアすると選択フラグが落ちるのでこの後に実施する。*/
			if( nPg != SYS_PASSWORD_PAGE ){
				PNLEventClearCheck(pprgGlobal->getchildrunwindow(0)->getwnd(), pprgGlobal,
									pprgGlobal->getchildrunwindow(0), 1 );
			}

			for(; nWcnt < pprgGlobal->getmaxopen(); nWcnt++)
			{
				if(pprgGlobal->getchildrunwindow(nWcnt))
				{
					if(pprgGlobal->getchildrunwindow(nWcnt)->getcrntpage()==ppageselData.wSelPage)
					{
						/* todo 9.[NSV810] */
						/* 最前面画面が切り替わるので一度ファンクションキーのON状態をクリアする。 */
						PNLFunctionKeyClearEvent( pprgGlobal );
						SetForegroundWindow(pprgGlobal->getchildrunwindow(nWcnt)->getwnd());
						TRACE0(("Popup window alread-opened\n"));
						// 数値／文字入力キー表示中の位置ずれ対策 2000.08.09
						pprgGlobal->setinputpopuptype(0);
						if(nPg >= IDOL_PANEL_NO)
						{
							pprgGlobal->addmaxopen(-1);
						}
						else
						{
							// 00.10.14 K.Konomi set modal window
							if(!pprgGlobal->getchildrunwindow(nWcnt)->getpfgpage()->nModeless)
								pprgGlobal->setmodalwindow(pprgGlobal->getchildrunwindow(nWcnt)->getwnd());
							else
								pprgGlobal->setmodalwindow(NULL);
						}
						return(FALSE);		// alread opened
					}
				}
				else
				{
//=========================================================
//[NSV3 Porting]
//if popup window is created and same user popup page is selected to open-Before
//WM_CREATE Posted Message is being processed which is sent after window creation
//then donot create popup window return from the function Planio-293	
//=========================================================			
#ifdef _LINUX
					if(bSWfound & wincmn->getWinCreateStatus())
						return(FALSE);
#endif/*_LINUX*/					
					break;
				}
			}

			if(nWcnt >= pprgGlobal->getmaxopen())
			{
				PNLFrameContinID(pprgGlobal,IDS_ERR_TOOMANYWINDOW);
				if(nPg >= IDOL_PANEL_NO)
				{
					pprgGlobal->addmaxopen(-1);
				}
				return(FALSE);		// no space
			}

			if(IsIconic(pprgGlobal->getframewindow()))
			{
				ShowWindow(pprgGlobal->getframewindow(),SW_RESTORE);
			}

			/* APT04-050 CreateWindow前に強制OFFするのでCreateWindowで行うON残り情報をここで実施する */
			if( (nPg==SYS_PASSWORD_PAGE) && (wincmn->getuiEventChkTbl(0)==TOUCH_ON_EVENT_SET) )
			{
				wincmn->setuiEventChkTbl(0, TOUCH_ON_EVENT_SET | TOUCH_ON_EVENT_POST);
			}

			/* todo 2010/04/14 すでに開いている場合も強制OFFを実行しておくように上に移動 */
			/* APT04-050 通信終了前に強制OFFイベントを発行する必要があるためWM_CREATEから移動 */
			/* todo 13. パスワードダイアログはここでクリアしないと、setuiEventChkTblが更新されていない*/
			if( nPg == SYS_PASSWORD_PAGE ){
				PNLEventClearCheck(pprgGlobal->getchildrunwindow(0)->getwnd(), pprgGlobal, pprgGlobal->getchildrunwindow(0), 1 );
			}

			//	ここで描画、通信などの処理の停止を発行(直接入力中処理は止めない)
			PNLCommEnd(pprgGlobal->getchildrunwindow(0));

			pprgGlobal->setrunwindow(NULL);
			prwGlobal.setrunglobal(pprgGlobal);
			prwGlobal.setpageseldata(&ppageselData);
			prwGlobal.setcrntpage(ppageselData.wSelPage);
			pprwGlobal = &prwGlobal;
			pprwGlobal->setwindeoid(nWcnt);

		}
		else
		{
			// base screen
			pprwGlobal = pprgGlobal->getchildrunwindow(0);
			pprgGlobal->setrunwindow(pprwGlobal);
			if( !pprgGlobal->getchangesamepage() )
			{
				if ( pprgGlobal->getrunwindow()->getcrntpage() == ppageselData.wSelPage && ppageselData.wSelPage != IDOL_PANEL_NO)
				{
					/* 00/10/27 エラー時は、SystemMenuPageCheck関数で１を立てているので０にしておく */
					if( (PNLIsPopupPage(pProj,ppageselData.wSelPage)>0) )
					{
						// pageがPopup windowなら何もしない
					}
					else
					{
						PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_PAGECHANGE, 0, nPC);
					}
					return(FALSE);					//	同じ画面を選択
				}
			}

			// popup window close check
			int nWcnt;
			pGlobal = pprgGlobal;	// 00.11.1 K.Konomi Sendmessage後にpprgGlobal=NULLとなってしまうので記憶しておく
			nMaxWin = pprgGlobal->getmaxopen();

			for(nWcnt=1;nWcnt<nMaxWin;nWcnt++)
			{
				// 00.11.21 K.Konomi WM_CLOSEでnMaxOpenは-1されるので一旦変数で置き換えておく
				if(pprgGlobal->getchildrunwindow(nWcnt))
				{
					if(pprgGlobal->getchildrunwindow(nWcnt)->getpfgpage()->nAutoClose)
					{
						// 自動終了
						//	ここでPopup Windowを閉じる
						SendMessage(pprgGlobal->getchildrunwindow(nWcnt)->getwnd(),WM_CLOSE,0,1L);	// 00.11.1 引数にて通信再開しない様にセット
						pprgGlobal = (PPANEL_RUN_GLOBAL)pGlobal;
						wincmn->setnLockMsgExpose(TRUE);			// 00.11.21 K.Konomi Page切り替え時のPopup強制Close後にWM_PAINTまで描画しないようにする
					}
					else if(nWcnt < 1+MAX_POPUP_CNT)
					{
						// 00.12.5 K.Konomi 自動Closeしないpopupが数値・文字入力中の時はキーダイアログは閉じない
						if(pprgGlobal->getchildrunwindow(nWcnt)->getcursor() && wincmn->getChild_Dataaddr(TKEY_WIN_NO)->child_hwnd)
						{
							nMaxWin = 1+MAX_POPUP_CNT;
						}
					}
				}
			}

			//	ここで描画、通信などの処理の停止を発行
			pprwGlobal = pprgGlobal->getchildrunwindow(0);	// 2000.1.31
			pprgGlobal->setrunwindow(pprwGlobal);		// 2000.1.31

			/// APT02-007(2) PNLPageEndにパラメータを追加する(通信設定領域解放有り)
			PNLPageEnd(pprgGlobal->getrunwindow(),0);

			// APT02-008 解放した部品ヘッダのポインタはNULLクリアしておく 2002.10.20 T.Shimizu
			pprwGlobal->setcursor(NULL);
			pprwGlobal->settable( NULL);
			pprwGlobal->setcursorsearch(NULL);
			pprwGlobal->setcursorsearchtable(NULL);
			pprwGlobal->setradioorg(NULL);
			pprwGlobal->setframeorg(NULL);

			pprgGlobal->getrunwindow()->setcrntpage(ppageselData.wSelPage);
			wincmn->setuiEventChkTbl(0, 0);		// todo 3. [NSV6]NO5967不具合修正
		}
	}
	else
	{
		wincmn->setuiEventChkTbl(0, 0);			// todo 3. [NSV6]NO5967不具合修正
		if( (PNLIsPopupPage(pProj,nPg)>0) )
		{
			// Popup window
			// base window無し
			PNLFrameContinID(pprgGlobal,IDS_ERR_BASENOTOPEN);
			return(FALSE);
		}

		prwGlobal.setrunglobal(pprgGlobal);
		prwGlobal.setpageseldata(&ppageselData);
		prwGlobal.setcrntpage(ppageselData.wSelPage);
		pprwGlobal = &prwGlobal;
		pprwGlobal->setwindeoid(0);
	}

	/* テストモード中に転送画面表示になったらテストモードを中止 2000.10.18 */
	if( pprgGlobal->gettestmode() == 1 ){
		if( nPg >= SYS_TENSO_IDOL_PAGE && nPg <= SYS_TENSO_UPLD_PAGE ){
			pprgGlobal->settestmode(0);	/* テストモード */
			pprgGlobal->setmessagevalid(0);	/* Validフラグ  */
			pprgGlobal->setcaption(0);	/* アドレス表示モード */
		}
	}
	/* 画面切り換え時はスクリーンセーバー解除 2000.10.23 */
	if ( wincmn->getfScreenSaver() == 2 ) {
		wincmn->setfScreenSaver(1);
		time(wincmn->getpStartTime());
	}
	/// [NSV660] ﾛｸﾞｱｳﾄ監視用開始時刻再ｾｯﾄ
	pprgGlobal->SettsLogoutLastTime();

	/******************************************************************/
	/// ※※※メッセージバリッドがたつことは現状(2006/11/16現在)のNSではありえない。
	/// このif文内の処理は無効となる。 
	/******************************************************************/
	if( pprgGlobal->getmessagevalid() == 1 )
	{
		//	pprwGlobalDmyは初期画面時、ユーザ関数InitからPostQueryFuncが
		//	コールできない件に対応するため作成
		if ( pprgGlobal->getrunwindow() == NULL )
		{
			pprgGlobal->setdummyrunwindow(pprwGlobal);
		}
		else
		{
			pprgGlobal->setdummyrunwindow(NULL);
		}

		int nCWno = 0;
		short sRet = 0,sNum = 0;
		WORD wNum = 0;

		if(pprwGlobal->getwindowid() > 0)
		{
			// Popup window
			if(pprwGlobal->getwindowid()-1 < PANEL_SYSCW_POPPAGE2-PANEL_SYSCW_POPPAGE)
			{
				nCWno = pprgGlobal->getprojectdata()->pnlSystem.lCW + PANEL_SYSCW_POPPAGE+pprwGlobal->getwindowid();
			
				// 別の位置に同じpage no.があれば-1をセットする 00.7.29
				for(i=PANEL_SYSCW_POPPAGE;i<=PANEL_SYSCW_POPPAGE2;i++)
				{
					if(i+pprgGlobal->getprojectdata()->pnlSystem.lCW == nCWno) continue;

					wNum = PNLGetCWWord(pprgGlobal,i+pprgGlobal->getprojectdata()->pnlSystem.lCW,nPC);

					// 2004-04-27	$SWのBCD／バイナリ対応
					sNum = wNum;
					sRet = PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BCD2BIN, &sNum);

					if(sRet == 0) continue;		// wrong BCD

					if(sNum < 0 || sNum >= IDOL_PANEL_NO) continue;		// system page no.

					if(sNum == ppageselData.wSelPage)
					{
						// 同じPage no.があるので０をセット
						PNLSetCWShort(pprgGlobal,i+pprgGlobal->getprojectdata()->pnlSystem.lCW ,0, nPC);	// 0(無し)をセット
					}
				}
			}
			else
			{
				nCWno = -1;
			}
		}
		else
		{
			nCWno = pprgGlobal->getprojectdata()->pnlSystem.lCW + PANEL_SYSCW_PAGEOUT;
		}

		// 00/08/15 add by Naka (S) : システムメニュー画面は、通知しない(ｼｽﾑﾒﾆｭｰ初期画面は除く)
		if (ppageselData.wSelPage != SYS_MENU_PAGE && ppageselData.wSelPage >= IDOL_PANEL_NO )
		{
			nCWno = -1;
		}

		// 00/08/15 add by Naka (E)
		if(nCWno >= 0)
		{
			/* 2000.10.5 s.nakamura BCD変換処理を追加	*/
			// 2004-04-27	$SWのBCD／バイナリ対応
			wNum = ppageselData.wSelPage;
			PNLCnvSWBcdBin(pprgGlobal, TYPE_DISP, CNVTYPE_BIN2BCD, &wNum);
			//	新しいページを共有メモリに通知 << 場所移動

			/// 2003.01.10 add by S.Nakata
			/// V4.0対応($SB/SW改善) 共有メモリの値と違う場合のみ、PLCに通知しない
			/// 但し、起動時の画面番号は通知する必要があるため画面履歴を確認し判断する
			/// ※画面データ確認時に呼び出される。これら一連の処理は必要ないと思われる。将来
			/// 共有メモリにセットする処理すべて削除する方向で検討する必要がある。
			TRACE0(("共有メモリの現在値① wNum=%X,PNLGetCWWord=%X,PNLGetLastHistory=%d \n",wNum,PNLGetCWWord(pprgGlobal,nCWno, nPC),PNLGetLastScreenNumberHistory(pprwGlobal)));

			if ( (PNLGetLastScreenNumberHistory(pprwGlobal) < 0) ||
				 (PNLGetLastScreenNumberHistory(pprwGlobal) == IDOL_PANEL_NO) ||
				 (PNLGetCWWord(pprgGlobal,nCWno, nPC) != wNum) )
			{

				TRACE0(("新しいページを共有メモリに通知 PNLSetCWWord nCWno=%d wNum=%X\n ",nCWno, wNum));

				if ( PNLSetCWWord(pprgGlobal, nCWno, wNum, nPC) == -1 )
				{
					InvalidateRect(pprgGlobal->getrunwindow()->getwnd(), NULL, TRUE);
					return(0);
				}
			}
		}

		PNLReadVlinks( pprgGlobal, nPC );

		//	データデフォルトをセット
		PNLSetDataAllPageDefaultReset(hWnd, pprgGlobal, pprwGlobal);
	}

	TRACE19(("PNLSelectPage_17:ppageselData.wSelPage=%d\n", ppageselData.wSelPage));

	// システム画面フラグ
	/// todo 4. [NSV7]NSJ対応：ｼｽﾃﾑﾒﾆｭｰ画面表示時は、$TR1901の14ﾋﾞｯﾄ目をONする
	pprgGlobal->setloadpage(ppageselData.wSelPage);
	PANEL_USER_DLL pudData;
	short sFlag;
	memset(&pudData,0,sizeof(pudData));
	pudData.setprwGlobal(pprwGlobal);
	pudData.setprgGlobal(pprwGlobal->getrunglobal());
	PNLGetTR(&pudData,SYSMENU_TR_ADDR, 1, &sFlag);
	if(	 (IPSSIsSystemMenu(&pudData, pprgGlobal->getloadpage())) || (IPSSIsPopupPage( &pudData, pprgGlobal->getloadpage())==2) )
	{
		// 開く画面がｼｽﾃﾑ画面(ﾃﾝｷｰ含む)の場合のみﾌﾗｸﾞを立てる
		pprgGlobal->setsystem(1);
		if ( !(sFlag & (0x01 << SYSMENU_TR_OFFSET)) && (IPSSIsPopupPage( &pudData, pprgGlobal->getloadpage())!=2) )
		{
			sFlag|=(0x01<<SYSMENU_TR_OFFSET);
			PNLSetTR(&pudData,SYSMENU_TR_ADDR, 1, &sFlag);
		}
	}
	else
	{
		pprgGlobal->setsystem(0);
		/// 開こうとしている画面がﾕｰｻﾞ画面の場合のみﾌﾗｸﾞを落とす
		if ( (sFlag & (0x01 << SYSMENU_TR_OFFSET)) && (pprgGlobal->getloadpage()<PAGE_SYSMENU_MIN) )
		{
			sFlag &= ~(0x01 << SYSMENU_TR_OFFSET);
			PNLSetTR(&pudData,SYSMENU_TR_ADDR, 1, &sFlag);
		}
	}
	// [NSV821] パスワード用ユーザキーボードに非POP画面を指定した場合は、ここで画面ヒストリに追加
	if ( (SYS_KEY_FULL_PASSWORD == nPg) && IPSSPnlisUsingPWD_POP() ){
		// POP画面/非POP画面の判定はサブ関数に任せる
		PNLSetHistory(&prwGlobal, pprgGlobal->getnPageNum_PWD_POP() );
	}
	//���Ԍv��aruga
	GetMilliSec("before PNLLoadScreenData");
	lRet = PNLLoadScreenData( pprgGlobal,
						  pprgGlobal->getprojectdatapath(),
						  (short)ppageselData.wSelPage,
						  pprwGlobal->getpfgpagepointer(),
						  pprwGlobal->getpdpagepointer(), 0, 0);
	//���Ԍv��aruga
	GetMilliSec("after PNLLoadScreenData");

	/* 通常画面への移行で正常の場合の空き容量チェック 2000.11.15 */
	/* メッセージボックスが表示できる程度の空きを最低限確保する  */
#ifndef _LINUX
	if ( lRet == 0 && nPg < SYS_MENU_PAGE ){
		int	mem_size;
		mem_size = get_free_mem();
		if ( mem_size < USEMEM_AGS ){
			lRet = -105;				/* メモリ不足とする */
		}
	}
#endif //_LINUX

	if ( lRet != 0 )
	{
#ifndef _LINUX
		// 00.9.30 K.Konomi エラー時はすべてのpopupを閉じる
		int nWcnt;
		int bClosed = FALSE;
		pGlobal = pprgGlobal;	// 00.11.1 K.Konomi Sendmessage後にpprgGlobal=NULLとなってしまうので記憶しておく
		nMaxWin = pprgGlobal->getmaxopen();
		for(nWcnt=1;nWcnt<nMaxWin;nWcnt++)
		{
			// 00.11.21 K.Konomi WM_CLOSEでnMaxOpenは-1されるので一旦変数で置き換えておく
			if(pprgGlobal->getchildrunwindow(nWcnt))
			{
				//	ここでPopup Windowを閉じる
				SendMessage(pprgGlobal->getchildrunwindow(nWcnt)->getwnd(),WM_CLOSE,0,1L);	// 0.11.1 K.Konomi 引数にて通信再開しない様にセット
				bClosed = TRUE;
				pprgGlobal = (PPANEL_RUN_GLOBAL)pGlobal;
				wincmn->setnLockMsgExpose(TRUE);			// 00.11.21 K.Konomi Page切り替え時のPopup強制Close後にWM_PAINTまで描画しないようにする
			}
		}

		if(bClosed)
		{
			// 画面をクリアするためにセット
			pprgGlobal->setrunwindow(pprgGlobal->getchildrunwindow(0));
			if ( pprgGlobal->getrunwindow())
			{
				pprgGlobal->getrunwindow()->setondispok(FALSE);
			}
		}
#endif
		if( (nPg >= IDOL_PANEL_NO) && PNLIsPopupPage( pProj, (short)nPg ) && (pprgGlobal->gettestmode() == 0) ){
			pprgGlobal->addmaxopen(-1);
			pprgGlobal->setmodalwindow(NULL);	//はしなくても問題ない？
		}
		if ( pprgGlobal->getrunwindow() != NULL )
		{
			InvalidateRect(pprgGlobal->getrunwindow()->getwnd(), NULL, TRUE);
		}

		// 00.9.21 K.Konomi Page Changeの多重要求のロック解除
		wincmn->setPageChangePostedFlag(FALSE);

		/*KIMURA 2000/10/27 メモリ無し対応 start*/
		/* メモリ不足の場合もシステムメニューへ */
		if( ( lRet == -11 )||( lRet == -105 ) )
		{
			//IDS_OUTOF_MEMORY
			pprgGlobal->setloadpage(-1);			// 00.10.25 K.Konomi 変数クリア抜け
			if ( lRet == -11 )
			{
				PNLFrameContinIDUlong(pprgGlobal, IDS_OUTOF_MEMORY, 0);
			}
			else
			{
				PNLFrameContinIDUlong(pprgGlobal, IDS_OUTOF_MEMORY, 1);
			}

			PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0, (LPARAM)SYS_MENU_PAGE);
			return 0;
		}

		/*KIMURA 2000/10/27 メモリ無し対応 end*/
		int iPage = PNLGetLastHistory(pprwGlobal);
		// [NSV821] 初期表示画面が存在しない時、ベース画面なしで、pprgGlobal->getchildrunwindow(0)はNULLであり例外エラー
		// [NSV820.2] パスワード用ユーザ画面でのエラーの異常回避
		// エラーダイアログを閉じる時にベース画面の再描画が行われない件の対策(このフラグで描画禁止していたため)
		// 他のシステムキーパッド/ダイアログでのエラーでも同様の問題が考えられる。
		if ( pprgGlobal->getchildrunwindow(0) ){
			pprgGlobal->getchildrunwindow(0)->setondispok(1);
		}

		/* 00/11/25 add by nakata 起動画面から復帰し、その後ﾍﾟｰｼﾞ切り替え
		   したﾍﾟｰｼﾞがない場合、画面履歴にまだ起動画面番号が入っている為の対策 */
		if( iPage == IDOL_PANEL_NO )
		{
			iPage = nOrgBasePage;
		}

		/* 00/10/20 ﾌﾟﾛｼﾞｪｸﾄﾛｰﾄﾞ時と画面切替え時とでｴﾗｰ表示を変える */
		 // �V�X�e����ʂł����Ă��A���ꂪ�^�O�ƍ���ʂȂ�΁A�N�����Ȃ̂Ńv���W�F�N�g���[�h�G���[�Ƃ���B
		if ( (iPage < 0) &&
			 (pprgGlobal->gettestmode() == 0) &&
			 ( (nOrgBasePage < SYS_MENU_PAGE) || ((int)SYS_MENU_EIP_TAG_CHECK == nOrgBasePage) ) )
		{
			/* 00/10/20 エラーセット */
			SetLastError(PLACE_PAGE_ERR);
			//	プロジェクトロード時に画面ファイル読みだしエラー
			PNLFrameContinIDUlong(pprgGlobal, IDS_PAGE_LOADERR, 0);
			/* 異常ﾒｯｾｰｼﾞを抜けるとｼｽﾃﾑﾒﾆｭｰへ移行するのみ */
		}
		else
		{
			/* 00/10/27 エラー時は、SystemMenuPageCheck関数で１を立てているので０にしておく */
			if( (PNLIsPopupPage(pProj,iPage)>0) )
			{
				// pageがPopup windowなら何もしない
			}
			else
			{
				PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_PAGECHANGE, 0, nPC);
			}
			//[NSV820] パスワードキーボード改善:SYSPWDKBD画面番号ではなく実画面番号を表示
			short	nNumber = ppageselData.wSelPage;
			if ( SYS_KEY_FULL_PASSWORD == nNumber ){
				if ( SYS_KEY_FULL_PASSWORD != pprgGlobal->getnPageNum_PWD_POP() ){
					nNumber = pprgGlobal->getnPageNum_PWD_POP();
					TRACE0(("ScreenLoadError#nNumber=%d//%d\n", nNumber, nPg ));
				}
				//[NSV820.2]  画面ファイルは存在するが非POP画面の場合はエラーコード-3にする。
				if( (PNLIsPopupPage(pProj,nNumber)==0) && IPSSChkScreenExist(nNumber) ){
					lRet = -3;
				}
				// エラーダイアログを閉じた後はシステムメニューに切り替える
				iPage = -1;
			}

			//	通常の画面切換時での画面ファイル読出しエラー
			PNLFrameContinIDUlong2(pprgGlobal, IDS_PAGE_ERR, nNumber, lRet);

			/* 異常ﾒｯｾｰｼﾞを抜けると現在の画面を表示する。
			   ���N�������ꍇ���A����̂ł��̏ꍇ�́A���Ƃ̉�ʂɖ߂��Ă͂����Ȃ� */
			/* このﾀﾞｲｱﾛｸﾞ表示中に転送画面やシステムメニューが起動された場合、元の画面に戻ってはいけない */
			if( wincmn->getnSysMenuFlag() == SYS_TENSO_IDOL_PAGE ||
				wincmn->getnSysMenuFlag() == SYS_MENU_PAGE       ||
				VLA_TR0000() )
			{
				// todo . 2006.04.20 CB/79不具合対策
				pprgGlobal->setloadpage(-1);			// 00.10.25 K.Konomi 変数クリア抜け
				return 0;
			}
		}

		/* テストモードの場合は画面データ確認へ戻る 2000.09.26 */
		/* MessageValidはOFFにしておく              2000.11.04 */
		if ( pprgGlobal->gettestmode() == 1 )
		{
			pprgGlobal->setmessagevalid(0);
			iPage = SYS_MENU_SAMPLE;
		}

		if ( iPage < 0 )
		{
			// [NSV821] システムメニューへ移行するので、システムダイアログを閉じる
			SystemDialogClose(1);
			pprgGlobal->setloadpage(-1);			// 00.10.25 K.Konomi 変数クリア抜け
			//	これ以上ページが無い
			MessageBeep(MB_ICONASTERISK);
			PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0, (LPARAM)SYS_MENU_PAGE);
			return 0;
		}

		if( (PNLIsPopupPage(pProj,iPage)>0) )
		{
			// 元のpageがPopup windowなら
			if(nOrgBasePage < 0)
			{
				pprgGlobal->setloadpage(-1);		// 00.10.25 K.Konomi 変数クリア抜け
				return 0;
			}
			iPage = nOrgBasePage;		// 00.7.27 元のbase windowを開くようにする
		}

		//	ページ変更メッセージをポスト
		PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0, (LPARAM)iPage);
		pprgGlobal->setloadpage(-1);			// 00.10.25 K.Konomi 変数クリア抜け
		return(0);
	}
	// 画面データファイル読出し成功
	/// todo . [NSV820] CB#31 起動時画面がない場合、システムメニュー切り替え後、タブ切替ができない件修正
	if ( (ppageselData.wSelPage == SYS_MENU_PAGE) || (ppageselData.wSelPage == SYS_MENU_SPECIAL) ){
		wincmn->setnSysMenuFlag(ppageselData.wSelPage);
	}

	// [NSV820] 画面切換高速化 FB35
	int nRef = PNLIsPopupPage( pProj, (short)ppageselData.wSelPage );
	if( nRef == 2 ){//システムのポップアップ画面
		pprwGlobal->setDrawStatus( DRAWSTATUS_SYSTEMPOPUP_1ST );
	}else if( nRef == 1 ){//ポップアップ画面
		pprwGlobal->getpfgpage()->nDrawPreference = 0;
		pprwGlobal->setDrawStatus( DRAWSTATUS_POPUP_1ST );
	}else if( pprwGlobal->getpfgpage()->nDrawPreference && PNLGetNsdVersion( pprgGlobal ) >= 0x810 && !pprgGlobal->gettestmode()  ) {
		pprwGlobal->setDrawStatus( DRAWSTATUS_PREFERENCEDRAW_1ST );
	}else{
		pprwGlobal->getpfgpage()->nDrawPreference = 0;
		pprwGlobal->setDrawStatus( DRAWSTATUS_DRAW_1ST );
	}
	//	ブリンク情報リセット
	pprwGlobal->clearblink(0);
	pprwGlobal->clearblinktime();
	//	pprwGlobalDmyは初期画面時、ユーザ関数InitからPostQueryFuncが
	//	コールできない件に対応するため作成
	if( pprgGlobal->getmessagevalid() == 0 )
	{
		if ( pprgGlobal->getrunwindow() == NULL )
		{
			pprgGlobal->setdummyrunwindow(pprwGlobal);
		}
		else
		{
			pprgGlobal->setdummyrunwindow(NULL);
		}
	}

	if( pprgGlobal->getrunwindow() == NULL || pprgGlobal->getmessagevalid() == 0 )
	{
		//	ユーザ部品のInitを実施 OK
		PNLUserDllPartsInit(pprwGlobal);
	}

	//  部品のInitを実施 OK
	iRet = PNLPartsInit( pprwGlobal );
	TRACE0(("PNLPartsInit=%d nMessageValid=%d\n",iRet, pprgGlobal->getmessagevalid()));

	if( pprgGlobal->getmessagevalid() == 0 )
	{
		int nCWno;
		if(pprwGlobal->getwindowid() > 0)
		{
			// Popup window
			if(pprwGlobal->getwindowid()-1 < PANEL_SYSCW_POPPAGE2-PANEL_SYSCW_POPPAGE)
			{
				nCWno = pprgGlobal->getprojectdata()->pnlSystem.lCW + PANEL_SYSCW_POPPAGE+pprwGlobal->getwindowid();
				// 別の位置に同じpage no.があれば-1をセットする 00.7.29
				for(i=PANEL_SYSCW_POPPAGE;i<=PANEL_SYSCW_POPPAGE2;i++)
				{
					if(i+pprgGlobal->getprojectdata()->pnlSystem.lCW == nCWno) {continue;}

					/* 2000.10.5 s.nakamura BCD変換処理を追加	*/
					// 2004-04-27	$SWのBCD／バイナリ対応
					if(pprgGlobal->getbcdbinflag(TYPE_POPUP) == 0)
					{
						wNum = PNLGetCWWord(pprgGlobal,i+pprgGlobal->getprojectdata()->pnlSystem.lCW, nPC);
						switch (IPSSPNLConvBcd2BinShortForSW(wNum, &sNum)) {
						case 0:		/* BCDモードでBCDとして異常な値(AAAA等)		*/
							break;
						case 1:		/* BCDで正しい値							*/
							if((WORD)sNum == ppageselData.wSelPage) {
								PNLSetCWWord(pprgGlobal,i+pprgGlobal->getprojectdata()->pnlSystem.lCW ,0xf001, nPC);
							}
						}
					}
					else
					{				/* SWはバイナリモード	*/
						if(PNLGetCWWord(pprgGlobal,i+pprgGlobal->getprojectdata()->pnlSystem.lCW,nPC) == ppageselData.wSelPage)
						{
							PNLSetCWShort(pprgGlobal,i+pprgGlobal->getprojectdata()->pnlSystem.lCW ,-1, nPC);
						}
					}
				}
			}
			else
			{
				nCWno = -1;
			}
		}
		else
		{
//#ifndef _LINUX
			nCWno = pprgGlobal->getprojectdata()->pnlSystem.lCW + PANEL_SYSCW_PAGEOUT;
//#else
			//nCWno = -1;
//#endif //_LINUX
		}

		// 00/08/15 add by Naka (S) : システムメニュー画面は、通知しない
		/* ﾕｰｻﾞ画面のみ$SW0への書込み対応とする */
		if (ppageselData.wSelPage != SYS_MENU_PAGE && ppageselData.wSelPage >= IDOL_PANEL_NO )
		{
			nCWno = -1;
		}

		if(nCWno >= 0)
		{
			/* 2000.10.5 s.nakamura BCD変換処理を追加	*/
			// 2004-04-27	$SWのBCD／バイナリ対応
			wNum = ppageselData.wSelPage;
			// todo . 2006.01.20 [WinRun] WinRunTimeで画面切換でｺﾞﾐ表示不具合対策を反映
			if( nCWno == pprgGlobal->getprojectdata()->pnlSystem.lCW + PANEL_SYSCW_PAGEOUT )
			{
				PNLCnvSWBcdBin(pprgGlobal, TYPE_DISP, CNVTYPE_BIN2BCD, &wNum);
			}
			else
			{
				PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
			}

			/// 2003.01.10 add by S.Nakata
			/// V4.0対応($SB/SW改善) 共有メモリの値と違う場合のみ、PLCに通知しない
			/// 但し、起動時の画面番号は通知する必要があるため画面履歴を確認し判断する
			TRACE0(("共有メモリの現在値② wNum=%X,PNLGetCWWord=%X,PNLGetLastHistory=%d\n",wNum,PNLGetCWWord(pprgGlobal,nCWno, nPC),PNLGetLastScreenNumberHistory(pprwGlobal)));

//todo 7. 2007.09.27 >>
			//NT互換(NT30/620)の場合
			if (pprgGlobal->getntcompatible() == 1)
			{
				if (((PNLGetLastScreenNumberHistory(pprwGlobal) < 0) ||
						(PNLGetLastScreenNumberHistory(pprwGlobal) == IDOL_PANEL_NO) ||
						(PNLGetCWWord(pprgGlobal, PANEL_SYSMEM_OM_CHGSCR_NOTIFICATION, nPC) != wNum)
					)
					&&
					(
						(PNLIsPopupPage(pProj, ppageselData.wSelPage) <= 0)		//Popup windowでなければ(Binで比較)
					)
					)
				{
					//printf("新しいページを共有メモリに通知 PNLSetCWWord wNum=%x, $SW12(12)=%x\n ",wNum,PNLGetCWWord(pprgGlobal,12+PANEL_SYSMEM_OM_OFFSET, nPC));
					TRACE0(("新しいページを共有メモリに通知 PNLSetCWWord nCWno=%d wNum=%X\n ",nCWno, wNum));
					//通知用ワークメモリ $SW12に新しいページを共有メモリに通知 
					if (PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_CHGSCR_NOTIFICATION, wNum, nPC) == -1 ){
						InvalidateRect(pprgGlobal->getrunwindow()->getwnd(), NULL, TRUE);
						pprgGlobal->setloadpage(-1);			// 00.10.25 K.Konomi 変数クリア抜け
						return(0);
					}
					/// todo 4. 2006.11.16 NT互換ドライバ不具合修正 画面ストローブONと画面番号通知を同じタイミングで行なう。。
					PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_PAGECHANGE, 1, nPC);
				}
			}
			//NT互換なし、またはNT互換(NT31/621)の場合
			else
			{
				if (
					(PNLGetLastScreenNumberHistory(pprwGlobal) < 0) ||
					(PNLGetLastScreenNumberHistory(pprwGlobal) == IDOL_PANEL_NO) ||
					(PNLGetCWWord(pprgGlobal,nCWno, nPC) != wNum)
					)
				{
					TRACE0(("新しいページを共有メモリに通知 PNLSetCWWord nCWno=%d wNum=%X\n ",nCWno, wNum));
					//	新しいページを共有メモリに通知 << 場所移動
					if (PNLSetCWWord(pprgGlobal, nCWno, wNum, nPC) == -1) {
						InvalidateRect(pprgGlobal->getrunwindow()->getwnd(), NULL, TRUE);
						pprgGlobal->setloadpage(-1);			// 00.10.25 K.Konomi 変数クリア抜け
						return(0);
					}
				}
//todo 7. 2007.09.27 <<
			}

			if( iRet != 0 )
			{
				PNLReadVlinks( pprgGlobal, nPC );
			}
		}

		//	データデフォルトをセット
		PNLSetDataAllPageDefault(hWnd, pprgGlobal, pprwGlobal);
	// todo 1
	}


	//	初期描画
	//	現在すでに読んでいるデータをセット
	//	ここで、ローカルデバイス個数の確認
	//  todo 2. NSV6:常時ﾛｸﾞ分ﾌﾟﾗｽしてﾁｪｯｸする
	WORD nTotal = pprwGlobal->getlocaldevnum(nCM);
	{
		PANEL_USER_DLL pudData;
		pudData.setprwGlobal(pprwGlobal);
		pudData.setprgGlobal(pprwGlobal->getrunglobal());
		nTotal+=PNLCountDlogLocalDev(&pudData,0);
	}

	if ( nTotal > MAX_COMM_LOCAL )
	{
		if(pprgGlobal->getchildrunwindow(0))
		{
			// 2000.2.10 Bugfix
			/// APT02-007(2) PNLPageEndにパラメータを追加する(通信設定領域解放有り)
			PNLPageEnd(pprwGlobal,0);
		}

		if ( pprgGlobal->getrunwindow() != NULL )
		{
			InvalidateRect(pprgGlobal->getrunwindow()->getwnd(), NULL, TRUE);
		}

		//	画面ファイル読みだしエラー
		PNLFrameContinIDUlong(pprgGlobal, IDS_LOCAL_OVER, MAX_COMM_LOCAL);
		if (pprgGlobal->getchildrunwindow(0))
		{
			/* 00/11/24 add by Nakata 初期画面でｴﾗｰ時は、まだ存在しない */
			/* 入力中の場合を考慮し入力中フラグクリア 2000.11.09 T.Shimizu */
			pprgGlobal->getchildrunwindow(0)->setoninput(0);

			if ( pprgGlobal->getchildrunwindow(0)->getcursor() != NULL )
			{
				pprgGlobal->getchildrunwindow(0)->getcursor()->nInput = 0;
			}
		}

		wincmn->setPageChangePostedFlag(FALSE);	// 強制的にページ切換
		pGlobal = pprgGlobal;					/* 00.11.6 add by Nakata Sendmessage後にpprgGlobal=NULLとなってしまうので記憶しておく */
		SystemDialogClose(0);					// 00/11/04 ﾎﾟｯﾌﾟｱｯﾌﾟ画面をｸﾛｰｽﾞする
		pprgGlobal = (PPANEL_RUN_GLOBAL)pGlobal;
		/* テストモードの場合は画面データ確認へ戻る 2000.11.09 T.Shimizu */
		if ( pprgGlobal->gettestmode() == 1 )
		{
			pprgGlobal->setmessagevalid(0);
			PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0, (LPARAM)SYS_MENU_SAMPLE);
		}
		else
		{
			/* 00/10/21
			   /// 異常ﾀﾞｲｱﾛｸﾞ表示中に転送画面が起動される場合があるので、その場合は、
			   /// システムメニューへいってはいけない。
			*/
			if( wincmn->getnSysMenuFlag() != SYS_TENSO_IDOL_PAGE )
			{
				PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0, (LPARAM)SYS_MENU_PAGE);
			}
		}

		pprgGlobal->setloadpage(-1);			// 00.10.25 K.Konomi 変数クリア抜け
		return(0);
	}

	pprgGlobal->setdummyrunwindow(NULL);

	pprwGlobal->setpageload(1);				//	読みだし完了
	{
		// 00.02.21ポップアップ画面対応
		PPANEL_DATA *pppdTemp;
		int n;
		WORD wY=0;
		/*KIMURA 2000/10/13 ポップアップ内の部品がずれて表示される start*/
		WORD wX=0;
		/*KIMURA 2000/10/13 ポップアップ内の部品がずれて表示される end*/
		TRACE0(("PouupCheck Page=%d,nTotal=%d\n", nPg, pprwGlobal->getpfgpage()->nTotalAct));
		// 00.9.6 K.Konomi �^�C�g���o�[�����̎��͍��W�͕ς��Ȃ�
		//[NSV820] パスワードキーボード改善
		if ( IPSSPnlisUsingPWD_POP(&pudData) ){
			// パスワード入力にユーザPOP画面を使用する場合、タイトルバーを常に表示させる
			pprwGlobal->getpfgpage()->nNoTitleBar = 0;
			pprwGlobal->getpfgpage()->nModeless = 0;
		}
		if((PNLIsPopupPage(pProj,nPg)>0) && !pprwGlobal->getpfgpage()->nNoTitleBar)
		{
			// Popup window
			wY=GetSystemMetrics(SM_CYMINIMIZED);
			/*KIMURA 2000/10/13 ポップアップ内の部品がずれて表示される start*/
			wX=GetSystemMetrics(SM_CXFRAME);
			/*KIMURA 2000/10/13 ポップアップ内の部品がずれて表示される end*/
			pppdTemp = pprwGlobal->getpdpage();

			for ( n = 0 ; n < (int)pprwGlobal->getpfgpage()->nTotalAct ; n++ )
			{
				pppdTemp[n]->rBounds.Ymin += wY;
				pppdTemp[n]->rBounds.Ymax += wY;
/*KIMURA 2000/10/13 ポップアップ内の部品がずれて表示される start*/
				pppdTemp[n]->rBounds.Xmin += wX;
				pppdTemp[n]->rBounds.Xmax += wX;
/*KIMURA 2000/10/13 ポップアップ内の部品がずれて表示される end*/
			}
		}
	}

	if ( pprgGlobal->getrunwindow() != NULL )
	{
		//先描き描画(通信処理より前に行う)
		if( pprwGlobal->getDrawStatus() == DRAWSTATUS_PREFERENCEDRAW_1ST
		 || pprwGlobal->getDrawStatus() == DRAWSTATUS_SYSTEMPOPUP_1ST
		 || pprwGlobal->getDrawStatus() == DRAWSTATUS_POPUP_1ST ){
			PNLGetAgs(pprwGlobal);
			pprwGlobal->getgsGlobal()->do_offscreen = 1;
			GsLockDctx(pprwGlobal->getgsGlobal(), 1, 0, 0,	pprwGlobal->getgsGlobal()->GetWidth(), pprwGlobal->getgsGlobal()->GetHeight());
			PNLDispAllPage(pprgGlobal->getrunwindow()->getwnd(), pprgGlobal->getrunwindow(), DRAW_ALL, NULL);
			GsUnlockDctx(pprwGlobal->getgsGlobal());

			pprgGlobal->setFistDrawTicks((DWORD)getGlobalTicks());
			pprgGlobal->setSignalError(false);
		}
		/* ベース画面切替時は以下の処理を行なう */
		pprgGlobal->getrunwindow()->setviewscrollpos(0, 0);
		if ( (iRet=PNLPageStart(pprgGlobal->getrunwindow(),FALSE)) != 1 )
		{
			InvalidateRect(pprgGlobal->getrunwindow()->getwnd(), NULL, TRUE);
			// Page Changeの多重要求のロック解除
			wincmn->setPageChangePostedFlag(FALSE);
			pprgGlobal->setloadpage(-1);			// 00.10.25 K.Konomi 変数クリア抜け
			if ( iRet == -12 )
			{
				PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0, (LPARAM)SYS_MENU_PAGE);
			}
			return(0);
		}
		
		/* ��ʐؑ֎��ɕ`��P��ڃt���O��ON����(TRUE:�P��ڂ̕`��) 2002.01.06 T.Shimizu */
//		pprgGlobal->setdrawfirsttime(TRUE);	/* �`��P��ڃt���O true:�P��ڂ̕`�� */
		/*  NS�\����P�F�ʐM�����폜 */
		//通信１サイクルフラグ初期化
		Init1CycleFlags();
		/* 通信しない場合があるので初期化直後にチェックする */
		if( Chk1CycleFlags() )
		{
//			puts("PAGE.cpp Line 1066 value is TRUE\n");
			pprgGlobal->setcompletefirstdraw(TRUE);
		}
		/*KIMURA 2001/12/18 �ʐM�P�T�C�N���҂� end */

		/* �ĕ`��v�����f�[�^�Z�b�g(PNLSetDataAllPage)�̑O�Ɉړ� 2000.12.05 T.Shimizu */
		//	�ĕ`��v��
		if( pprwGlobal->getDrawStatus() == DRAWSTATUS_DRAW_1ST || pprgGlobal->gettestmode() ){
			if( pprgGlobal->getmessagevalid() == 0 )
			{
				InvalidateRect(pprwGlobal->getwnd(), NULL, TRUE);		// 00.10.31 K.Konomi Page backが描かれない時があるため
			}
		
			else if( pprgGlobal->getmessagevalid() == 1 )
			{
				//	画面再描画
				if ( pprgGlobal->gettestmode() == 1 )
				{
					PNLDispAllProj(hWnd, pprgGlobal, DRAW_ALL);
				} else {
					PNLDispAllProj(hWnd, pprgGlobal, DRAW_CHANGED);
				}
			}
		}

		//	ウィンドウタイトルセット
		PNLSetWindowTitle(pprgGlobal);
		pprgGlobal->setloadpage(-1);			// 00.10.25 K.Konomi 変数クリア抜け
		/* システムメニュー切換時にポップアップメニューが表示されるのを防ぐ 2001.11.09 T.Shimizu↓ */
		/* NSV625:2点押し時の切り換え先を特殊画面に変更 */
		if ( ((wincmn->getnSysMenuFlag() == SYS_MENU_PAGE) ||
			  (wincmn->getnSysMenuFlag() == SYS_MENU_SPECIAL) )&&
			 (nOrgBasePage<SYS_MENU_PAGE) )
		{

			/* 2001.12.16 add by S.Nakata : 画面表示確認追加 */
			if( CheckSystemDialog( CHK_ALL_DISP ) > 0 )
			{
				pGlobal = pprgGlobal;
				SystemDialogClose(0);					// 00/11/04 ﾎﾟｯﾌﾟｱｯﾌﾟ画面をｸﾛｰｽﾞする
				pprgGlobal = (PPANEL_RUN_GLOBAL)pGlobal;
			}

			/* APT03-046:ﾎﾟｯﾌﾟｱｯﾌﾟ画面用$SWに0をセットしておく */
			for( i=PANEL_SYSCW_POPPAGE0 ; i<=PANEL_SYSCW_POPPAGE2 ; i++ ){
				PNLSetCWWord(pprgGlobal, i, 0, 0);
			}
		}

		/* システムメニュー切換時にポップアップメニューが表示されるのを防ぐ 2001.11.09 T.Shimizu↑ */
		return(TRUE);
	}

	/* 起動時のベース画面作成時とポップアップ画面表示時は以下の処理を行なう */
	//	現在この子ウィンドウは、フレームウィンドウの下に作っているが、
	//	MDI対応するには、クライアントウィンドウを作って、
	//	クライアントウィンドウの子として作る必要がある。
	//	(CEではクライアントウィンドウが作れない)
	HWND hWndx;
	DWORD dwStyle;
	TRACE0(("CreateWindows nwindowID=%d,popup=%d\n",
			prwGlobal.getwindowid(), pprwGlobal->getpfgpage()->nPopupPos));
	if(prwGlobal.getwindowid())
	{
		// ちょうどClient Window sizeがPage sizeになるようにCreate
		hWndx = pprgGlobal->getchildrunwindow(0)->getwnd();		// base window handle
		dwStyle = WS_VISIBLE | WS_CHILD | WS_CLIPSIBLINGS | WS_POPUP;		// 2000.2.26 Popup属性を付加
		int x,y,cx,cy;

		// 2000.2.7 Popup windowサイズ計算方法修正
		if( !pprwGlobal->getpfgpage()->nNoTitleBar ){
			if(pprwGlobal->getpfgpage()->nFixWinSize)
			{
				cx = pprwGlobal->getpfgpage()->nXScreen+GetSystemMetrics(SM_CXFIXEDFRAME)*2;
				cy = pprwGlobal->getpfgpage()->nYScreen+GetSystemMetrics(SM_CYFIXEDFRAME);
			}
			else
			{
				cx = pprwGlobal->getpfgpage()->nXScreen+GetSystemMetrics(SM_CXFRAME)*2;
				cy = pprwGlobal->getpfgpage()->nYScreen+GetSystemMetrics(SM_CYFRAME);
				dwStyle |= WS_SIZEBOX;
			}
			cy += GetSystemMetrics(SM_CYMINIMIZED);
			dwStyle |= (WS_CAPTION | WS_SYSMENU);
		}
		else
		{
			/// タイトルバーなしの場合
			/// todo APT06-039 タイトルバーなしの場合、補正不要
			if( IPSSGetVersionInfo( &pudData ) >= 0x820 ) {
				cx = pprwGlobal->getpfgpage()->nXScreen;
				cy = pprwGlobal->getpfgpage()->nYScreen;
			} else {
				if(pprwGlobal->getpfgpage()->nFixWinSize){
					cx = pprwGlobal->getpfgpage()->nXScreen+GetSystemMetrics(SM_CXFIXEDFRAME)*2;
					cy = pprwGlobal->getpfgpage()->nYScreen+GetSystemMetrics(SM_CYFIXEDFRAME);
					cx -= GetSystemMetrics(SM_CXFIXEDFRAME);
				} else {
					/// 常にココを通る（nFixWinSizeフラグが１になることは現状ない）
					/// ココを通るので高さ＋２ドットされる
					cx = pprwGlobal->getpfgpage()->nXScreen+GetSystemMetrics(SM_CXFRAME)*2;
					cy = pprwGlobal->getpfgpage()->nYScreen+GetSystemMetrics(SM_CYFRAME);
					cy += GetSystemMetrics(SM_CYFRAME);
					dwStyle |= WS_SIZEBOX;
				}
			}
		}

		// ���l�E��������̃|�b�v�A�b�v��ʈʒu�w��
		// ���z�L�[�{�[�h�p��ʂ��|�b�v�A�b�v��ʂƂ��ĊJ��
		if ( pprgGlobal->getinputpopuptype() > 0 ||
			 (wincmn->getStyleMsg()&WS_POPUP)    )
		{

			/* 仮想キーの処理で指定された場所に表示する  */
			nVkeyDisp=1;			/* 仮想ｷｰ表示ﾌﾗｸﾞON(これから仮想ｷｰを表示する) 2003.03.26 */
			wincmn->setStyleMsg(wincmn->getStyleMsg() & ~WS_POPUP);//			wincmn->StyleMsg &= ~WS_POPUP;

			POINT pt;
			switch(pprgGlobal->getinputpopuptype()){
			case 2:		// 画面左上
				x = y = 0;
				break;
			case 3:		// 画面左下
				x = 0;
				y = pprgGlobal->getclientframeheight()-cy;
				break;
			case 4:		// 画面右上
				x = pprgGlobal->getclientframewidth()-cx;
				y = 0;
				break;
			case 5:		// 画面右下
				x = pprgGlobal->getclientframewidth()-cx;
				y = pprgGlobal->getclientframeheight()-cy;
				break;
			case 6:		// 画面中央
				x = (pprgGlobal->getclientframewidth()-cx)/2;
				y = (pprgGlobal->getclientframeheight()-cy)/2;
				break;
			case 7:		// 直接指定
				pt.x = pprgGlobal->getinputpopupx();
				pt.y = pprgGlobal->getinputpopupy();
				ClientToScreen(pprgGlobal->getframewindow(),&pt);
				x = pt.x; y = pt.y;
				if ( x > pprgGlobal->getclientframewidth()-cx )
					x = pprgGlobal->getclientframewidth()-cx;
				if ( y > pprgGlobal->getclientframeheight()-cy )
					y = pprgGlobal->getclientframeheight()-cy;
#ifdef DBG0702
				printf("Page x=%d,cx=%d,y=%d,cy=%d(w=%d,h=%d)\n",x,cx,y,cy,pprgGlobal->getclientframewidth(),pprgGlobal->getclientframeheight());
#endif
				break;

			case 8:		// 部品の下
				pt.x = pprgGlobal->getinputpopupx();
				pt.y = pprgGlobal->getinputpopupy();
				ClientToScreen(pprgGlobal->getframewindow(),&pt);
				x = pt.x; y = pt.y;
				/*KIMURA 2000/10/04 パスワード入力ダイアログが画面からはみ出す start*/
				/* パスワード入力キーボードの場合位置を自動調整する */
				if( pprgGlobal->getloadpage() == SYS_KEY_FULL_PASSWORD )
				{
					/* 縦が画面外なら上へ移動 */
					if( (y + cy) > pprgGlobal->getclientframeheight() )
					{
						pt.x = pprgGlobal->getinputpopupx();
						pt.y = pprgGlobal->getinputpopupy()-cy-24;/* 24は入力欄の高さ */
						ClientToScreen(pprgGlobal->getframewindow(),&pt);
						x = pt.x; y = pt.y;
					}
				}

				/*KIMURA 2000/10/04 パスワード入力ダイアログが画面からはみ出す end*/
				if ( x > pprgGlobal->getclientframewidth()-cx )
				{
					x = pprgGlobal->getclientframewidth()-cx;
				}

				if ( y > pprgGlobal->getclientframeheight()-cy )
				{
					y = pprgGlobal->getclientframeheight()-cy;
				}
				break;

			case 9:		// 部品の上
				pt.x = pprgGlobal->getinputpopupx();
				pt.y = pprgGlobal->getinputpopupy() - cy;
				ClientToScreen(pprgGlobal->getframewindow(),&pt);
				x = pt.x; y = pt.y;
				/* V110_2-02 入力パッドが画面からはみ出す件対応 2001.06.09 T.Shimizu */
				if ( x > pprgGlobal->getclientframewidth()-cx )
				{
					x = pprgGlobal->getclientframewidth()-cx;
				}

				if ( y < 0 ) y = 0;

				break;

			default:	// ありえない
				x = y = 0;
				break;
			}

		}
		else
		{
			switch(pprwGlobal->getpfgpage()->nPopupPos)
			{
			case 0:		// 画面中央
				x = (pprgGlobal->getclientframewidth()-cx)/2;
				y = (pprgGlobal->getclientframeheight()-cy)/2;
				break;
			case 1:		// 画面左上
				x = y = 0;
				break;
			case 2:		// 画面左下
				x = 0;
				y = pprgGlobal->getclientframeheight()-cy;
				break;
			case 3:		// 画面右上
				x = pprgGlobal->getclientframewidth()-cx;
				y = 0;
				break;
			case 4:		// 画面右下
				x = pprgGlobal->getclientframewidth()-cx;
				y = pprgGlobal->getclientframeheight()-cy;
				break;
			case 5:		// 指定
				x = pprwGlobal->getpfgpage()->nPopupX;
				y = pprwGlobal->getpfgpage()->nPopupY;
				break;
			}
		}
		/* 2001.07.02 (NS_V11-174不具合対応) S.Nakata ------------------------------
		   /// ﾍﾞｰｽｳｨﾝﾄﾞｳからがはみ出さないように仕様変更
	   ----------------------------------------------------------------------------*/
		if ( x > pprgGlobal->getclientframewidth()-cx )
		{
			x = pprgGlobal->getclientframewidth()-cx;
		}

		if ( y > pprgGlobal->getclientframeheight()-cy )
		{
			y = pprgGlobal->getclientframeheight()-cy;
		}

		if(x < 0) x = 0;	// 00.11.4 K.Konomi 画面からはみ出さないように
		if(y < 0) y = 0;	// 00.11.4 K.Konomi 画面からはみ出さないように

		// 00/07/31 add by naka (S) :設計見直しにより、WIN管理ﾃｰﾌﾞﾙ変更
		/* スクリーンセーバ画面をシステム画面として考慮する 2000.10.17 */
		if ( pprgGlobal->getloadpage() == SYS_SCREEN_SAVER_PAGE ||
			 (pprgGlobal->getloadpage() >= SYS_TMP_TENKEY_DEC  &&
			  pprgGlobal->getloadpage() <= SYS_TMP_TENKEY_HEX_LARGE) ||
			 (pprgGlobal->getloadpage() >= SYS_TENKY_MIN_PAGE1  &&
			  pprgGlobal->getloadpage() <= SYS_TENKY_MAX_PAGE1) ||
			 (pprgGlobal->getloadpage() >= SYS_TENKY_MIN_PAGE2  &&
			  pprgGlobal->getloadpage() <= SYS_TENKY_MAX_PAGE2) ||
			 (pprgGlobal->getloadpage() >= SYS_PASSWORD_PAGE    &&		// 00.10.12 K.Konomi ｼｽﾃﾑ画面4000番以降へ移動に伴い修正
			  pprgGlobal->getloadpage() <= SYS_DATETIME_PAGE+3) )
		{
			int	ntky;
			if ( pprgGlobal->getloadpage() == SYS_SCREEN_SAVER_PAGE )
			{
				// スクリーンセーバの場合
				if ( wincmn->getChild_Dataaddr(TKEY_WIN_NO)->nstatus == WINDISP_OFF )
				{
					ntky = TKEY_WIN_NO;
				}
				else
				{
					ntky = FKEY_WIN_NO;
				}
			}
			else if( pprgGlobal->getloadpage() >= SYS_PASSWORD_PAGE &&
						pprgGlobal->getloadpage() <= SYS_DATETIME_PAGE+3 )
			{
				// 00.10.12 K.Konomi ｼｽﾃﾑ画面4000番以降へ移動に伴い修正
				// 日付・時刻／パスワード指定の場合
				// 仮想ｷｰ用は、管理テーブル7番を使用する
				x = wincmn->getrEreaaddr()->left;
				y = wincmn->getrEreaaddr()->top;
				cx = pprwGlobal->getpfgpage()->nXScreen+GetSystemMetrics(SM_CXFIXEDFRAME)*2;
				cy = pprwGlobal->getpfgpage()->nYScreen+GetSystemMetrics(SM_CYFIXEDFRAME);
				cy += GetSystemMetrics(SM_CYMINIMIZED);
				ntky = SYS_DLG_NO;
			}
			else
			{
				// 仮想キーボード指定の場合
				// 仮想ｷｰ用は、管理テーブル4.5番を使用する (0:base win 1-3:popup win 6:pop menu 8-17:for MsgBox)
				if ( wincmn->getChild_Dataaddr(TKEY_WIN_NO)->nstatus == WINDISP_OFF )
				{
					ntky = TKEY_WIN_NO;
				}
				else
				{
					ntky = FKEY_WIN_NO;
				}
			}

// 00/08/19 add by naka (E)
#ifdef DBG0702
			printf("CreateWindow Call ntky=%d x=%d,y=%d,cx=%d,cy=%d\n",ntky,x,y,cx,cy);
#endif
// ウィンドウタイトルを設定  2000.08.20 (S)

			if ( wincmn->getChild_Dataaddr(ntky)->lpString == NULL )
			{
#ifndef _LINUX
				wincmn->getChild_Dataaddr(ntky)->lpString = (TCHAR *)malloc(130);
#else
				wincmn->getChild_Dataaddr(ntky)->lpString = (TCHAR *)calloc(130,sizeof(unsigned char));	//[NSV3 Porting]: need to allocate and initialize memory with 0
#endif
			}

			if ( wincmn->getChild_Dataaddr(ntky)->lpString != NULL )
			{
				/* システムのタイトル用文字列をLoadStringで取得する 2001.12.15 T.Shimizu */
				if ( (pprgGlobal->getloadpage() >= SYS_KEY_FULL   &&
					  pprgGlobal->getloadpage() <= SYS_KEY_FULL+3  ) ||
					 (pprgGlobal->getloadpage() > SYS_KEY_FULL_PASSWORD   &&
					  pprgGlobal->getloadpage() <= SYS_KEY_FULL_PASSWORD+5  )
					  ||(pprgGlobal->getloadpage() ==  SYS_KEY_FULL_PASSWORD   &&
					  					! IPSSPnlisUsingPWD_POP() ))
				{
					LoadString( pprgGlobal->getresourceinstance(), SYS_POP_OFFSET+pprgGlobal->getloadpage(),
								(WCHAR *)wincmn->getChild_Dataaddr(ntky)->lpString, 32 );
				}
				else
				{
					_tcscpy( (WCHAR *)wincmn->getChild_Dataaddr(ntky)->lpString, (WCHAR *)pprwGlobal->getpfgpage()->szComment );
				}
				TRACE_W2M3(szMulti, STRING_MAX + 1,
						   wincmn->getChild_Dataaddr(ntky)->lpString, -1,
						   ("title=%s\n", szMulti));
			}
// ウィンドウタイトルを設定 2000.08.20 (E)

			hWndChild = CreateWindow(
				wincmn->getChild_Dataaddr(ntky)->szAppName,
				NULL,dwStyle,x,y,cx,cy,
				hWndx, NULL,
				pprgGlobal->getpanelinstance(),
				(void *)&prwGlobal);

		}
		else
		{
			// 00/07/31 add by naka (E)
			// ウィンドウタイトルを設定 R-288 2000.08.05 (S)
			if ( wincmn->getChild_Dataaddr(prwGlobal.getwindowid())->lpString == NULL )
			{
				wincmn->getChild_Dataaddr(prwGlobal.getwindowid())->lpString = (TCHAR *)malloc(130);
			}

			if ( wincmn->getChild_Dataaddr(prwGlobal.getwindowid())->lpString != NULL )
			{
				/* システムのタイトル用文字列をLoadStringで取得する 2001.12.15 T.Shimizu */
				if ( (pprgGlobal->getloadpage() >= SYSMENU_POP_START) &&
					 (pprgGlobal->getloadpage() <= SYSMENU_POP_END)   )
				{
					LoadString( pprgGlobal->getresourceinstance(), SYS_POP_OFFSET+pprgGlobal->getloadpage(),
								(WCHAR *)wincmn->getChild_Dataaddr(prwGlobal.getwindowid())->lpString, 32 );
				}
				else
				{
					_tcscpy( (WCHAR *)wincmn->getChild_Dataaddr(prwGlobal.getwindowid())->lpString, (WCHAR *)pprwGlobal->getpfgpage()->szComment );
				}
			}

			// ウィンドウタイトルを設定 R-288 2000.08.05 (E)
			hWndChild = CreateWindow(
				pprgGlobal->getpopupchildname(prwGlobal.getwindowid()-1),
				NULL,dwStyle,x,y,cx,cy,
				hWndx, NULL,
				pprgGlobal->getpanelinstance(),
				(void *)&prwGlobal);

			// 00.9.21 K.Konomi WM_ACTIVEがこないのでここでModal window handleをセットしておく
			if(prwGlobal.getpfgpage()->nModeless)
			{
				pprgGlobal->setmodalwindow(NULL);
			}
			else
			{
				pprgGlobal->setmodalwindow(hWndChild);
			}

			// 座標通知
			if(prwGlobal.getwindowid()==1)
			{
				/* 2000.10.6 s.nakamura BCD変換を追加		*/
				// 2004-04-27	$SWのBCD／バイナリ対応
				wNum = x;
				PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
				PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE0_X, wNum, nPC);
				wNum = y;
				PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
				PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE0_Y, wNum, nPC);
			}
			else if(prwGlobal.getwindowid()==2)
			{
				// 2004-04-27	$SWのBCD／バイナリ対応
				wNum = x;
				PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
				PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE1_X, wNum, nPC);
				wNum = y;
				PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
				PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE1_Y, wNum, nPC);
			}
			else if(prwGlobal.getwindowid()==3)
			{
				// 00.9.13 K.Konomi ID > 3 はセットしない
				// 2004-04-27	$SWのBCD／バイナリ対応
				wNum = x;
				PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
				PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE2_X, wNum, nPC);
				wNum = y;
				PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
				PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE2_Y, wNum, nPC);
			}
			pprgGlobal->setloadpage(-1);		// 00.9.19 K.Konomi Load 終了
			TRACE0(("CreateWindows(PopUp) nXScreen=%d (%d,%d)-(%d,%d)\n",
					pprwGlobal->getpfgpage()->nXScreen, x, y, cx, cy));
		}

	}
	else
	{
		hWndx = pprgGlobal->getmessagewindow();	// frame window handle
/*#ifdef _LINUX
		hWndChild = 0;
#else //_LINUX*/
		hWndChild = CreateWindow(
			pprgGlobal->getchildname(),
			NULL,
			//	スクロールはここで指定しなくてもよい
			WS_VISIBLE | WS_CHILD | WS_CLIPCHILDREN,
			0,
			0,
			pprgGlobal->getclientframewidth(),
			pprgGlobal->getclientframeheight(),
			hWndx, NULL,
			pprgGlobal->getpanelinstance(),
			(void *)&prwGlobal);
/*#endif //_LINUX*/

		//	画面ヒストリに登録 ( Project読み込み時はpprwGlobalが無いため移動 ) 2000.08.09
		PANEL_SYSTEM *pnlSystem;                 //  システムデータ
		pnlSystem = &pprgGlobal->getprojectdata()->pnlSystem;

		if (ppageselData.wSelPage==IDOL_PANEL_NO )
		{
			/* 00/11/25 起動画面の時は、本来の番号 */
			if(pprgGlobal->gettestmode() && pprgGlobal->getinitpage() > 0)
			{
				prwGlobal.setpagehist(0, pprgGlobal->getinitpage() - 1);
			}
			else
			{
				prwGlobal.setpagehist(0, pnlSystem->wStartScreen);
			}
		}
		else
		{
			if((WORD)SYS_MENU_EIP_TAG_CHECK == ppageselData.wSelPage)
			{	// 初期画面がタグ照合画面だった場合はuser初期画面をセットする。
				prwGlobal.setpagehist(0, pnlSystem->wStartScreen);
			}
			else
			{	// �^�O�ƍ���ʂłȂ���΁A����܂łƓ����������s���B
				// タグ照合画面でなければ、これまでと同じ処理を行う。
				// todo 10 [NSV810] ただし、起動画面がシステムメニューの画面もありうるので、
				// その場合は、戻りの画面番号を保存しておく。
				if((WORD)IDOL_PANEL_NO < ppageselData.wSelPage){
					/// システムメニューからの戻り画面番号を保存する
					prwGlobal.setpagehist(0, wincmn->getnBackPage());
				} else {
					/// ユーザ指定の起動画面を保存する。
					prwGlobal.setpagehist(0, ppageselData.wSelPage);
				}
			}
		}
		prwGlobal.setpagehistpos(1);
		prwGlobal.setpagehistmaxpos(1);
		TRACE0(("CreateWindows hwnd=%p  (0,0)-(%d,%d)\n",
				hWndChild, pprgGlobal->getclientframewidth(),
				pprgGlobal->getclientframeheight()));
	}

	pprgGlobal->setinputpopuptype(0);
	pprgGlobal->setloadpage(-1);		// 00.10.25 K.Konomi Load 終了

	//	�����ɖ߂��Ă���̂̓E�B���h�E�쐬�Ɏ��s�������A
	//	ここに戻ってくるのはウィンドウ作成に失敗したか、
	//	ウィンドウを終了したとき

//#ifndef _LINUX
#ifdef _UNICODE
	if ( hWndChild == 0 || IsWindow(hWndChild) != TRUE)
#else
	if ( hWndChild == 0 )
#endif
	{
		//	ウィンドウ作成に失敗
		if ( pprgGlobal->getonerrorend() == 0 &&		//	通信エラーによる終了中
			 pprgGlobal->getonremote() == 0 )//	CBによる終了要求
			PNLFrameContinID(pprgGlobal, IDS_WINDOW_ERROR);
		return(FALSE);
	}
//#endif //_LINUX
	/* 仮想ｷｰの場合はﾊﾝﾄﾞﾙを保存する 2003.03.26 */
	if ( nVkeyDisp == 1 ){
		wincmn->sethWndVkey(hWndChild);
	}

	ShowWindow(hWndChild, SW_SHOW);

	return(TRUE);
}


/**
* 画面表示終了処理時モニタ停止する関数です。\n
* @param PPANEL_RUN_WINDOW	pprwGlobal	I:RUN共通ウィンドウ別情報
* @param long				lStopMon	I:通信領域解放有無(0=解放する,1=解放しない)
* @return 無し
* @note ベース画面切り替え時とポップアップ画面クローズ時に呼び出される
* @note		2004-04-26 NSV6 BCD／BIN対応 \n
*
* @todo 1. 2004.04.23[NSV6]定期ﾏｸﾛ発行終了処理を組み込む
* @todo 2. 2007.01.08[NSV700]フリッカ機能改善\n
* @author	98-09-17    普家浩文
*/
/* XXX */
void WINAPI PNLPageEnd(PPANEL_RUN_WINDOW pprwGlobal, long lStopMon )
{
	PPANEL_VLK_MSG ppvmMsg;					//	メッセージ通信用
	PPANEL_RUN_GLOBAL pprgGlobal;
	int nPC = 0;
	PPANEL_RUN_WINDOW pprwGlobalOrg;

	ASSERT(pprwGlobal != NULL);

	/// todo 1. [NSV6]定期ﾏｸﾛ発行終了処理
	PANEL_USER_DLL pudData;
	memset(&pudData,0,sizeof(pudData));
	pudData.setprgGlobal(pprwGlobal->getrunglobal());
	IPSSDoCyclicMacroEnd( &pudData,0 );

	///	画面アンロード時マクロ実行処理
	if(pprwGlobal->getpfgpage() && pprwGlobal->getpfgpage()->dMacro.nUnLoad &&
		pprwGlobal->getpfgpage()->dMacro.data[1][1].ulByteSize > 0 &&
		pprwGlobal->getpfgpage()->dMacro.data[1][1].pBuf){
		PANEL_USER_DLL pudData;
		memset(&pudData,0,sizeof(pudData));
		pudData.setprwGlobal(pprwGlobal);
		pudData.setprgGlobal(pprwGlobal->getrunglobal());
		pudData.setpppdPage(pprwGlobal->getpdpage());
		pudData.setwnd(pprwGlobal->getwnd());		// 2000.2.10 Bugfix
		IPSSCallMacroProgram(&pudData,&pprwGlobal->getpfgpage()->dMacro.data[1][1],
			pprwGlobal->getcrntpage(),-1,IPSS_MACRO_PAGE_UNLOAD,NULL);
	}

	pprgGlobal = pprwGlobal->getrunglobal();
	//  ページ切換イベント（ON中のモーメンタリボタンをOFFする等）
	PNLChangePage( pprwGlobal, NULL, 0, IPPI_EVENT_PAGECHANGE );

	pprgGlobal->getchildrunwindow(0)->setoncommok(0);				//	メッセージ通信停止
	pprgGlobal->getchildrunwindow(0)->setondispok(0);				//	描画停止

	/// 画面が入力中か確認する
	if ( pprwGlobal->getoninput() == 1 && pprwGlobal->getcursor() != NULL )
	{
		///	部品に入力中か（何か入力したから）を確認する
		if ( pprwGlobal->getcursor()->nInput == 1 )
		{
			///	システムキー以外の入力の時に入力中文字列をキャンセルする
			if(pprwGlobal->getrunglobal()->getcursormode() == 1 || pprwGlobal->getcursor()->nInputMode==1){	// カーソルモード
				PNLStringEnter(pprwGlobal, CANCEL_EVENT2);	// 入力をやめる
			}
		} else {
			//	まだ１文字も入力していない
			//	したがって、入力をキャンセル
			pprwGlobal->getcursor()->nInput = 0;       //  1:入力中(ラン)
			PNLStringEnter(pprwGlobal, CANCEL_EVENT);
		}
	}

	pprwGlobalOrg = pprwGlobal;
	pprwGlobal = pprgGlobal->getchildrunwindow(0);

#ifdef NSV100_500							// [V6.02]不要な待ち合わせ削除
	for ( ; pprwGlobal->getcommmode() == 1 || pprwGlobal->getcommmode() == 3 ; )
	{
		//	受信待ちなら受信する
		ppvmMsg = pprwGlobal->getpvmmsg();

		switch(pprwGlobal->getcommmode())
		{
			case 1:				//	読み出し受信
				iRet = PNLReadReceiveOnly(pprwGlobal->getwnd(), pprwGlobal,
												pprgGlobal, nPC, ppvmMsg);
				if ( iRet == -1 )
					pprwGlobal->setcommmode(0);
				break;
			case 3:				//	書き込み受信
				iRet = PNLWriteReceive(pprwGlobal->getwnd(), pprwGlobal,
												pprgGlobal, nPC, ppvmMsg);
				if ( iRet == -1 )
					pprwGlobal->setcommmode(0);
				break;
		}
		if ( iRet == 0 )
			Sleep(20);			//	CMに処理時間を与える
	}
#else
	if ( pprwGlobal->getcommmode() == 1 || pprwGlobal->getcommmode() == 3 ) {
		pprwGlobal->setcommmode(0);
	}
#endif
	// 2000.2.15 Local deviceの書込みの残りが無いかを調べる
	if(pprwGlobal->getcommmode()==0 || pprwGlobal->getcommmode()==2){
		pprwGlobal = pprgGlobal->getchildrunwindow(0);
		ppvmMsg = pprwGlobal->getpvmmsg();
		PNLWriteSend(pprwGlobal, pprgGlobal, nPC, ppvmMsg);
		/* Ver620:PNLWriteReceiveは不要のため削除･･･無限ﾙｰﾌﾟしてしまうため */
	}
	pprwGlobal->setcommmode(0);
	pprwGlobal = pprwGlobalOrg;

	//	CMのモニタを終了
	//	現在のバージョンでは、PCは0番目の1つのみ
	nPC = 0;
/// APT02-007(2) 通信設定情報解放無しの場合はモニタ停止処理しない 2002.06.10 T.Shimizu */
	if ( lStopMon != 1 ){
		PNLStopMonitor(pprwGlobal, nPC);
	}

	//	ユーザ部品のQuitを実施
	PNLUserDllPartsQuit(pprwGlobal);

	//  部品のQuit処理
	PNLPartsQuit( pprwGlobal );

	pprwGlobal->setpageload(0);						//	読みだし未(ここでフラグを落としておく)

	PNLReleaseAgs(pprwGlobal);
	pprwGlobal->setloaddwg(0);

	// todo 5. シート情報の初期化処理は、ポップアップ画面のときは実施しないように処理を修正。
	// ポップアップやシステムテンキーを閉じた際にシートのオプション（コンテンツ）情報を解放してしまうと、
	// その後シートのコンテンツなどが動作しなくなる（V7追加機能が動作しない）
	if( !PNLIsPopupPage( pprgGlobal->getprojectdata(), pprwGlobal->getcrntpage() ) ){
		// ポップアップでなければ画面切替であるため、登録されているコンテンツ情報を削除する。
		for(int i=0;i<MAX_SHEET_NO;i++){
			pprgGlobal->setpagefileheadOption( i, NULL );
			// todo 4. [NSV810]RUN用画面ヘッダオプション開放
			pprgGlobal->freesheetpagefileparts( i );
		}
	}
	// 2007.07.25 [NSV700] コンテンツ機能 ポップアップはクローズする。
	if( ( IPSSGetVersionInfo( &pudData ) >= 0x700 )
		&& IPSSIsPopupPage( &pudData, pprwGlobal->getcrntpage() ) ){
		if( pprwGlobal->getpfgpage()->nOption && pprwGlobal->getpfgpage()->pOption ){
			if( pprwGlobal->getpfhOptpage()->nContents ){
				IPSSCloseContents( &pudData, PANEL_CONTENTS_SCREEN, pprwGlobal->getcrntpage() );
			}
		}
	}

	// todo 2. 2007.01.08 Added by zzl 画面データ拡張情報の開放
	if ( pprwGlobal->getpfhOptpage() != NULL) {
		free(pprwGlobal->getpfhOptpage());
		pprwGlobal->setpfhOptpage(NULL);
	}
	//	画面データの開放
	if ( pprwGlobal->getpfgpage() != NULL )
	{
		FreePanelScreenHeader(pprwGlobal->getpfgpage());//	ファイルヘッダ
		pprwGlobal->setpfgpage(NULL);					//	ファイルヘッダ
	}
	if ( pprwGlobal->getpdpage() != NULL )				//	部品データ
	{
		// 部品データメモリを全部開放する
		PNLFreePanelDataArrayRun(pprwGlobal->getpdpage(),pprgGlobal,0);
		//	ライブラリのフリー関数を使う
		//	この関数はフリーしかしていないので流用
	 if(pprwGlobal->getpdpage())		// ちゃんとフリーする
		free(pprwGlobal->getpdpage());
		pprwGlobal->setpdpage(NULL);				//	部品データ
	}

	pprwGlobal->setpageload(0);						//	読みだし未
	pprwGlobal->setframechange(0);
	pprgGlobal->setinit(1);
	if(pprwGlobal->getwindowid() > 0 && pprwGlobal->getcrntpage() < IDOL_PANEL_NO){
		// system CW（popup画面番号）に0/-1をセット
		if(pprwGlobal->getwindowid()-1 < PANEL_SYSCW_POPPAGE2-PANEL_SYSCW_POPPAGE){
			// 00.10.17 K.Konomi 自分の番号であれば０にする。それ以外は別のページを開くのだからそのまま
			WORD wNum;
			short sNum,sRet,bSetZero;
			wNum = PNLGetCWWord(pprgGlobal,
				pprgGlobal->getprojectdata()->pnlSystem.lCW + PANEL_SYSCW_POPPAGE+pprwGlobal->getwindowid(), nPC);
			bSetZero = TRUE;
// 2004-04-27	$SWのBCD／バイナリ対応
			sNum = wNum;
			sRet = PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BCD2BIN, &sNum);
			if(sRet && sNum != pprwGlobal->getcrntpage()){
				bSetZero = FALSE;		// 違う番号がセットしてあるのでClose後に開く
			}
			if(bSetZero){
				PNLSetCWWord(pprgGlobal,
						pprgGlobal->getprojectdata()->pnlSystem.lCW + PANEL_SYSCW_POPPAGE+pprwGlobal->getwindowid(),
							0, nPC);
				/// 2004.11.19[NSV603D]ポップアップ画面を次開く場合は、０リセットしない
/* 固定値0の書き込みのため、BCDモード対応の必要なし		*/
			      // 座標リセット
			      if(pprwGlobal->getwindowid()==1){
				      PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE0_X,0,nPC);
				      PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE0_Y,0,nPC);
			      } else
			      if(pprwGlobal->getwindowid()==2){
				      PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE1_X,0,nPC);
				      PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE1_Y,0,nPC);
			      } else {
				      PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE2_X,0,nPC);
				      PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE2_Y,0,nPC);
			      }
			}
		}
	}
	//	ウィンドウタイトルセット
	PNLSetWindowTitle(pprgGlobal);

	if ( pprwGlobal->getgsGlobal() ){
		end_paint(pprwGlobal->getgsGlobal());
		pprwGlobal->setgsGlobal(NULL);
	}
#ifdef CHK_TIM
{
time_t			tTime;
u_int32			tTick;
_os_getime( &tTime, &tTick );
tTick &= 0x0000FFFF;
printf( "PNLPageEnd            (%ld.%03ld)\n", tTime%100000, tTick );
}
#endif

}

// MODULE   : PNLFrameEnd
// ABSTRACT : Frame切り換え時の処理
// FUNCTION : none
// NOTE     :
// RETURN   :
// CREATE   : 99-03-31    K.Konomi
// UPDATE   : none
/**
* Frame切り換え時モニタ停止する関数です。\n
* @param PPANEL_RUN_WINDOW	pprwGlobal	I:RUN共通ウィンドウ別情報
* @return 無し
* @todo 1. 2004.04.23[NSV6]定期ﾏｸﾛ発行終了処理を組み込む
*/
void WINAPI PNLFrameEnd(PPANEL_RUN_WINDOW pprwGlobal)
{
	PPANEL_VLK_MSG ppvmMsg;					//	メッセージ通信用
	PPANEL_RUN_GLOBAL pprgGlobal;
	int nPC = 0;
	PPANEL_RUN_WINDOW pprwGlobalOrg;

	ASSERT(pprwGlobal != NULL);

	pprgGlobal = pprwGlobal->getrunglobal();
	pprgGlobal->getchildrunwindow(0)->setoncommok(0);				//	メッセージ通信停止
	pprgGlobal->getchildrunwindow(0)->setondispok(0);				//	描画停止

	/// todo 1. [NSV6]定期ﾏｸﾛ発行終了処理
	PANEL_USER_DLL pudData;
	memset(&pudData,0,sizeof(pudData));
	pudData.setprgGlobal(pprgGlobal);
	IPSSDoCyclicMacroEnd( &pudData,1 );

	if ( pprwGlobal->getoninput() == 1 && pprwGlobal->getcursor() != NULL )
	{
		if ( pprwGlobal->getcursor()->nInput == 1 )
		{

			if(pprwGlobal->getrunglobal()->getcursormode() == 1){	// カーソルモード
				PNLStringEnter(pprwGlobal, CANCEL_EVENT1);	// 入力をやめる
			}
		} else {
			//	まだ１文字も入力していない
			//	したがって、入力をキャンセル
			pprwGlobal->getcursor()->nInput = 0;       //  1:入力中(ラン)
			PNLStringEnter(pprwGlobal, CANCEL_EVENT);
		}
	}

	pprwGlobalOrg = pprwGlobal;
	pprwGlobal = pprgGlobal->getchildrunwindow(0);
#ifdef NSV100_500							// [V6.02]不要な待ち合わせ削除
	for ( ; pprwGlobal->getcommmode() == 1 || pprwGlobal->getcommmode() == 3 ; )
	{
		//	受信待ちなら受信する
		ppvmMsg = pprwGlobal->getpvmmsg();

		switch(pprwGlobal->getcommmode())
		{
			case 1:				//	読み出し受信
				iRet = PNLReadReceiveOnly(pprwGlobal->getwnd(), pprwGlobal,
												pprgGlobal, nPC, ppvmMsg);
				if ( iRet == -1 ){
					pprwGlobal->setcommmode(0);
					break;
				}
				break;
			case 3:				//	書き込み受信
				iRet = PNLWriteReceive(pprwGlobal->getwnd(), pprwGlobal,
												pprgGlobal, nPC, ppvmMsg);
				if ( iRet == -1 )
					pprwGlobal->setcommmode(0);
				break;
		}
		if ( iRet == 0 )
			Sleep(20);			//	CMに処理時間を与える
	}
#else
	if ( pprwGlobal->getcommmode() == 1 || pprwGlobal->getcommmode() == 3 ) {
		pprwGlobal->setcommmode(0);
	}
#endif
	pprwGlobalOrg = pprwGlobal;
	pprwGlobal = pprgGlobal->getchildrunwindow(0);

/* Sony No2 画面切り換え同様の通信残処理を行う 2001.10.03 T.Shimizu↓ */
	// 2000.2.15 Local deviceの書込みの残りが無いかを調べる
	if(pprwGlobal->getcommmode()==0 || pprwGlobal->getcommmode()==2){
		pprwGlobal = pprgGlobal->getchildrunwindow(0);
		ppvmMsg = pprwGlobal->getpvmmsg();
		PNLWriteSend(pprwGlobal, pprgGlobal, nPC, ppvmMsg);
		/* Ver620:PNLWriteReceiveは不要のため削除･･･無限ﾙｰﾌﾟしてしまうため */
	}
/* Sony No2 画面切り換え同様の通信残処理を行う 2001.10.03 T.Shimizu↑ */

	TRACE0(("PNLFrameEnd !!!\n"));
	pprwGlobal->setcommmode(0);
	pprwGlobal = pprwGlobalOrg;

	//	CMのモニタを終了
	//	現在のバージョンでは、PCは0番目の1つのみ
	/// NSでは通信停止処理実施
	nPC = 0;
	PNLStopMonitor(pprwGlobal, nPC);

}

// MODULE   : PNLCommEnd
// ABSTRACT : Index切り換え時,Popup Window Open時の処理
// FUNCTION : none
// NOTE     :
// RETURN   :
// CREATE   : 99-10-9    K.Konomi
// UPDATE   : none
/**
* @param PPANEL_RUN_WINDOW	pprwGlobal	I:RUN共通ウィンドウ別情報
* todo 1. 2003.11.19 NSV6:ON残り対策 APT02-007不具合修正で組み込まれたPNLChangePage()削除⇒別で処理する
* @return 無し
*/
void WINAPI PNLCommEnd(PPANEL_RUN_WINDOW pprwGlobal)
{
	PPANEL_VLK_MSG ppvmMsg;					//	メッセージ通信用
	PPANEL_RUN_GLOBAL pprgGlobal;
	int nPC = 0;
	PPANEL_RUN_WINDOW pprwGlobalOrg;

	ASSERT(pprwGlobal != NULL);

	/// APT02-007? ポップアップ画面表示時に他のウィンドウのモーメンタリを無条件OFFにする
	///              ヤナギヤ様向けVer2.05より追加 2002.06.20 T.Shimizu
	//  ページ切換イベント（ON中のモーメンタリボタンをOFFする等）
///	PNLChangePage( pprwGlobal, NULL, 0, IPPI_EVENT_COMPULSIVEOFF );

	pprgGlobal = pprwGlobal->getrunglobal();

	// 通信終了状態を設定 2000.1.26
	pprgGlobal->getchildrunwindow(0)->setoncommok(0);				//	メッセージ通信停止
	//=======================================================================
	// [DB6339参考 2004.09.07]
	//  setondispok(0)をやめることでWIN_MSG_EXPOSEで描画処理しないために、
	//  描画残りが発生する件を回避できる。
	//	但し、但し描画処理を実行した場合の影響範囲が不明なためVer6.02では
	//	保留とした。→Ver7で対策するか検討する
	//=======================================================================
//	pprgGlobal->getchildrunwindow(0)->setondispok(0) 描画停止を削除することで、再描画を実施するように修正。

	/// 仮想キーによる入力処理中であれば、入力を中止する
	/* 直接入力は止めない */
	if ( pprwGlobal->getoninput() == 1 && pprwGlobal->getcursor() != NULL &&
		pprwGlobal->getrunglobal()->getcursormode() ==0 && pprwGlobal->getcursor()->nInputMode==0){
		if ( pprwGlobal->getcursor()->nInput == 1 )
		{
			if(pprwGlobal->getrunglobal()->getcursormode() == 1){	// カーソルモード
				PNLStringEnter(pprwGlobal, CANCEL_EVENT1);	// 入力をやめる
			}
		} else {
			//	まだ１文字も入力していない
			//	したがって、入力をキャンセル
			pprwGlobal->getcursor()->nInput = 0;       //  1:入力中(ラン)
			PNLStringEnter(pprwGlobal, CANCEL_EVENT);
		}
	}


	pprwGlobalOrg = pprwGlobal;
	pprwGlobal = pprgGlobal->getchildrunwindow(0);

#ifdef NSV100_500							// [V6.02]不要な待ち合わせ削除
	for ( ; pprwGlobal->getcommmode() == 1 || pprwGlobal->getcommmode() == 3 ; )
	{
		//	受信待ちなら受信する

		ppvmMsg = pprwGlobal->getpvmmsg();
		switch(pprwGlobal->getcommmode())
		{
			case 1:				//	読み出し受信
				iRet = PNLReadReceiveOnly(pprwGlobal->getwnd(), pprwGlobal,
												pprgGlobal, nPC, ppvmMsg);
				if ( iRet == -1 ){
					pprwGlobal->setcommmode(0);
					break;
				}
				break;
			case 3:				//	書き込み受信
				iRet = PNLWriteReceive(pprwGlobal->getwnd(), pprwGlobal,
												pprgGlobal, nPC, ppvmMsg);
				if ( iRet == -1 )
					pprwGlobal->setcommmode(0);
				break;
		}
		if ( iRet == 0 )
			Sleep(20);			//	CMに処理時間を与える
	}
#else
	if ( pprwGlobal->getcommmode() == 1 || pprwGlobal->getcommmode() == 3 ) {
		pprwGlobal->setcommmode(0);
	}
#endif
/* Sony No2 画面切り換え同様の通信残処理を行う 2001.10.03 T.Shimizu↓ */
	// 2000.2.15 Local deviceの書込みの残りが無いかを調べる
	if(pprwGlobal->getcommmode()==0 || pprwGlobal->getcommmode()==2){
		pprwGlobal = pprgGlobal->getchildrunwindow(0);
		ppvmMsg = pprwGlobal->getpvmmsg();
		PNLWriteSend(pprwGlobal, pprgGlobal, nPC, ppvmMsg);
		/* Ver620:PNLWriteReceiveは不要のため削除･･･無限ﾙｰﾌﾟしてしまうため */
	}
/* Sony No2 画面切り換え同様の通信残処理を行う 2001.10.03 T.Shimizu↑ */

	pprwGlobal->setcommmode(0);

	// 2000.1.26
	pprwGlobal = pprwGlobalOrg;

	//	CMのモニタを終了
	//	現在のバージョンでは、PCは0番目の1つのみ
	/// NSでは通信停止処理実施
	nPC = 0;
	PNLStopMonitor(pprwGlobal, nPC);
}

// MODULE   : PNLPageStart
// ABSTRACT : 画面表示開始処理(ウィンドウを閉じるときではない)
// FUNCTION : none
// NOTE     :
// RETURN   : 1:成功
//			 -1:エラーのため終了
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
/**
* 画面表示開始処理を行う関数です。\n
* @param PPANEL_RUN_WINDOW	pprwGlobal	I:RUN共通ウィンドウ別情報
* @param BOOL 				bProjFirst	I:プロジェクトロード時フラグ(TRUE:ロード時/FALSE:画面切替時)
* @return 1:成功/-1:エラーのため終了
* @todo 1. 2004.04.23[NSV6]定期ﾏｸﾛ発行初期化処理を組み込む
*/
int WINAPI PNLPageStart(PPANEL_RUN_WINDOW pprwGlobal,BOOL bProjFirst)
{
	int nPC;
	PPANEL_RUN_GLOBAL pprgGlobal;
/* XXX */
	ASSERT(pprwGlobal != NULL);
	pprgGlobal = pprwGlobal->getrunglobal();
	int	iRet;	/* 戻り値チェック用 2000.11.10 */

	nPC = 0;

	//	画面モニタの開始
	if ( (iRet = PNLStartMonitor(pprwGlobal, nPC,0)) != 1 ){
		if ( iRet == -12 ) return( iRet );	//  メモリアロケートエラーチェック 2000.11.10 */
		return(-1);							//	終了
	}

	TRACE("");
	/* begin_paintを1回だけ行う為の処理 */
	PNLGetAgs(pprwGlobal);
	// Genifaハンドル取得失敗時はメモリ不足エラー表示 2000.08.13
	if ( pprwGlobal->getgsGlobal() == NULL ){
		pprgGlobal->setloadpage(-1);			// 00.10.25 K.Konomi 変数クリア抜け
		PNLStopMonitor( pprwGlobal, nPC );
		InvalidateRect( pprwGlobal->getwnd(), NULL, TRUE );
 		pprwGlobal->setonerrormes(1);
		//	メモリ不足
		PNLFrameContinIDUlong(pprgGlobal, IDS_OUTOF_MEMORY, PLACE_DISP_ACT);
 		pprwGlobal->setonerrormes(0);
		return( -12 );		/* メモリアロケートエラーは[-12] 2000.11.15*/
	}

	pprwGlobal->setoncommok(1);				//	メッセージ通信OK
	pprwGlobal->setondispok(1);				//	描画描画OK
//前回表示ページでのクリック情報によりフレーム切り替えでアプリケーションエラーとなる件修正 ariyoshi 2000.7.25 ↓
	pprwGlobal->seteventparts(-1);
//前回表示ページでのクリック情報によりフレーム切り替えでアプリケーションエラーとなる件修正 ariyoshi 2000.7.25 ↑

	pprgGlobal->getchildrunwindow(0)->setduringpageinit(1);		// 00.7.27 Page初期化処理実行中

	/* 00/10/12 mod by Nakata Connecting画面表示時ﾌﾟﾛｼﾞｪｸﾄﾛｰﾄﾞ時ﾏｸﾛ実行しない対策 */
	if ( wincmn->getnMacroProjectLoad() == 1) {

		wincmn->setnMacroProjectLoad(2);		/* 2回目以降は、モニター処理のみ */

		/* 起動画面から復旧後、最初の画面にPostMessageしているのでPageChangePostedFlagがON	*/
		/* になっている。ﾏｸﾛ実行時PostMessageを有効にするためFALSEにしておく 				*/
		wincmn->setPageChangePostedFlag(FALSE);	/* 00.12.05 add by Nakata */

		if(pprgGlobal->getprojectdata()->dMacro.nLoad &&
			pprgGlobal->getprojectdata()->dMacro.data[0][1].ulByteSize > 0 &&
			pprgGlobal->getprojectdata()->dMacro.data[0][1].pBuf){
			/* Project loadマクロを実行する */
			PANEL_USER_DLL pudData;
			memset(&pudData,0,sizeof(pudData));
			pudData.setprgGlobal(pprgGlobal);
			IPSSCallMacroProgram(&pudData,&pprgGlobal->getprojectdata()->dMacro.data[0][1],-1,-1,IPSS_MACRO_PROJECT_LOAD,NULL);
		}
	}
	if(pprwGlobal->getwindowid() > 0){
		if(pprgGlobal->getchildrunwindow(0)){	// set base window flag
			pprgGlobal->getchildrunwindow(0)->setoncommok(1);
			pprgGlobal->getchildrunwindow(0)->setondispok(1);
		}
	}
	if(pprwGlobal->getpfgpage()->dMacro.nLoad &&
		pprwGlobal->getpfgpage()->dMacro.data[0][1].ulByteSize > 0 &&
		pprwGlobal->getpfgpage()->dMacro.data[0][1].pBuf){
		PANEL_USER_DLL pudData;
		memset(&pudData,0,sizeof(pudData));
		pudData.setprwGlobal(pprwGlobal);
		pudData.setprgGlobal(pprwGlobal->getrunglobal());
		pudData.setpppdPage(pprwGlobal->getpdpage());
		IPSSCallMacroProgram(&pudData,&pprwGlobal->getpfgpage()->dMacro.data[0][1],
						pprwGlobal->getcrntpage(),-1,IPSS_MACRO_PAPGE_LOAD,NULL);
	}
	/// todo 1. [NSV6]定期ﾏｸﾛ発行初期化処理
	PANEL_USER_DLL pudData;
	memset(&pudData,0,sizeof(pudData));
	pudData.setprgGlobal(pprgGlobal);
	if(pprwGlobal->getwindowid() > 0){			// Popup表示の時は一旦終了してから
		IPSSDoCyclicMacroEnd( &pudData,0 );
	}
	IPSSDoCyclicMacroStart( &pudData,0 );

	pprgGlobal->getchildrunwindow(0)->setduringpageinit(0);		// 00.7.27 Page初期化処理終了

	// [Ver5.00ﾌｫｰｶｽ改善]フォーカス移動オプション対応
	if( pprwGlobal->getpfgpage()->nInputFocus ) {
		pprgGlobal->SetFirstFocus(pprwGlobal->getwindowid());		// ﾌｫｰｶｽｾｯﾄ=WindowsID
	} else {
		pprgGlobal->SetFirstFocus(FOCUS_CTRL_END);		// ﾌｫｰｶｽｾｯﾄ=WindowsID
	}

	return(1);
}

// MODULE   : PNLFrameStart
// ABSTRACT : 画面表示開始処理(Frame切り換え後)
// FUNCTION : none
// NOTE     :
// RETURN   : 1:成功
//			 -1:エラーのため終了
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
/**
* フレーム切替時画面表示処理を行う関数です。\n
* @param PPANEL_RUN_WINDOW	pprwGlobal	I:RUN共通ウィンドウ別情報
* @return 1:成功/-1:エラーのため終了
* @todo 1. 2004.04.23[NSV6]定期ﾏｸﾛ発行初期化処理を組み込む
*/
int WINAPI PNLFrameStart(PPANEL_RUN_WINDOW pprwGlobal)
{
	int nPC;
	int	iRet;	/* 戻り値チェック用 2000.11.10 */

	nPC = 0;

	//	画面モニタの開始
	if ( (iRet=PNLStartMonitor(pprwGlobal, nPC,1)) != 1 ){
		if ( iRet==-12 ) return( iRet );
		return(-1);						//	終了
	}
	ASSERT(pprwGlobal != NULL);

	pprwGlobal->setoncommok(1);				//	メッセージ通信OK
	pprwGlobal->setondispok(1);				//	描画描画OK
	if(pprwGlobal->getwindowid() > 0){
		PPANEL_RUN_GLOBAL pprgGlobal;
		pprgGlobal = pprwGlobal->getrunglobal();
		if(pprgGlobal->getchildrunwindow(0)){	// set base window flag
			pprgGlobal->getchildrunwindow(0)->setoncommok(1);
			pprgGlobal->getchildrunwindow(0)->setondispok(1);
		}
	}
	/* 2001.12.27 add by S.Nakata :性能改善フレームは、フラグを落とさない */
	PPANEL_RUN_GLOBAL pprgGlobal;
	pprgGlobal = pprwGlobal->getrunglobal();
	/// todo 1. [NSV6]定期ﾏｸﾛ発行初期化処理
	PANEL_USER_DLL pudData;
	memset(&pudData,0,sizeof(pudData));
	pudData.setprgGlobal(pprgGlobal);
	IPSSDoCyclicMacroStart( &pudData,1 );

	return(1);
}

// MODULE   : PNLGetPanelScreenComment
// ABSTRACT : 画面ファイルコメントをセット(デフォルト値)
// FUNCTION : none
// NOTE     :
// RETURN   : 0:成功
//			 他:エラー
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
long WINAPI PNLGetPanelScreenComment(_TCHAR *pszPath, short nNumber, _TCHAR *comment)
{
	long		lRetThis = 0;
	PAGE_FILE_HEAD	*pPageHead = NULL;
	FILE		*file = NULL;
	size_t		ret;
	CHAR		sztxtbuf[1024];
    DWORD dwProjectID;                              //  ファイルID=0x08270943
    WORD wProjectVer;                               //  ファイルバージョン
	ULONG ulHeaderSize;								//	ヘッダ構造体サイズ

	// 画面ファイルのオープン
	sprintf(sztxtbuf, MAKE_PAGE_PATH_FNAME, MAKE_PROJ_PATH_APTR1, nNumber);
//#ifndef _LINUX
	if (access(sztxtbuf, 00) != 0) {
		sprintf(sztxtbuf, MAKE_PAGE_PATH_FNAME, MAKE_PROJ_PATH_APTR2, nNumber);
		if (access(sztxtbuf, 00) != 0)
			return(-1);
	}
//#endif //_LINUX
	file = fopen(sztxtbuf, THIS_FOPEN_MODE);
	if (file == NULL) {
		return(-2);
	}

	//	FUKE	'98.10.10
	//	まず、ファイルID読みだし
	ret = fread(&dwProjectID, sizeof(dwProjectID), 1, file);
	if (ret != 1) {
		lRetThis = -20;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	IPSSChgEndian32( (long *)&dwProjectID );
#endif /* CPU_BIGEND */
	// ID を検査
	if (dwProjectID != PAGE_ID) {
		lRetThis = -30;
		goto EXIT;
	}

	//	次に、ファイルVer読みだし
	ret = fread(&wProjectVer, sizeof(wProjectVer), 1, file);
	if (ret != 1) {
		lRetThis = -20;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	IPSSChgEndian16( (short *)&wProjectVer );
#endif /* CPU_BIGEND */
	// Ver を検査
	if (wProjectVer != PAGE_VER) {
		lRetThis = -40;
		goto EXIT;
	}

	// CheckSum 00/02/13
	if(wProjectVer > PAGE_VER_0)
	{
		if(CheckCheckSum(sztxtbuf) < 0)	//CheckSum
		{
			lRetThis = -50;
			goto EXIT;
		}
	}

	//	次に、ファイルヘッダサイズ読みだし
	ret = fread(&ulHeaderSize, sizeof(ulHeaderSize), 1, file);
	if (ret != 1) {
		lRetThis = -20;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	IPSSChgEndian32( (long *)&ulHeaderSize );
#endif /* CPU_BIGEND */

	// 画面ヘッダ領域を獲得
#ifdef SH_4
{
	char	*pPageHead_dmy;
	pPageHead_dmy = (char *)malloc(ulHeaderSize);
	pPageHead = (PAGE_FILE_HEAD	*)malloc(sizeof(PAGE_FILE_HEAD));
	if ( pPageHead_dmy == NULL || pPageHead == NULL ) {
		lRetThis = -10;
		goto EXIT;
	}
	//	ファイルの先頭へ
	fseek(file, 0, FILE_BEGIN);
	// 画面ヘッダを読み込み
	ret = IPSSfread(pPageHead_dmy, ulHeaderSize, 1, file);
	cpy_PAGE_FILE_HEAD( (void *)pPageHead, (void *)pPageHead_dmy );
	free( pPageHead_dmy );
}
#else
	pPageHead = (PAGE_FILE_HEAD	*)malloc(ulHeaderSize);
	if (pPageHead == NULL) {
		lRetThis = -10;
		goto EXIT;
	}
	//	ファイルの先頭へ
	fseek(file, 0, FILE_BEGIN);

	// 画面ヘッダを読み込み
	//	FUKE	'98.10.10
	ret = fread(pPageHead, ulHeaderSize, 1, file);
#endif /* SH_4 */
	if (ret != 1) {
		lRetThis = -20;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	IPSSChgEndianPag( pPageHead );
#endif /* CPU_BIGEND */

#ifndef _UNICODE
	TCHAR szBuf[STRING_MAX];
	// コメント
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pPageHead->szComment,
							-1, szBuf, STRING_MAX, NULL, NULL);
	_tcscpy( pPageHead->szComment, szBuf );
	// 背景描画ファイル名
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pPageHead->szDwgName,
							-1, szBuf, STRING_MAX, NULL, NULL);
	_tcscpy( pPageHead->szDwgName, szBuf );

#endif

EXIT:

	// 画面ファイルのクローズ
	if (file != NULL) {
		fclose(file);
	}

	// 結果を返す
	if (lRetThis == 0) {
		_tcscpy( comment, pPageHead->szComment );
	}

	// メモリを開放(結果がNGの場合)
	if (pPageHead != NULL) {
		free(pPageHead);
	}

	return(lRetThis);
}
//-------------------------------------------------------------------
// PURPOSE  : INTAPANELフレーム情報(PANEL_FRAME)用のメモリを開放する
// RETURN   : なし
// ARGUMENT : PPANEL_FRAME pData=開放するデータ
//
//-- DESCRIPTION ----------------------------------------------------
//-------------------------------------------------------------------
static void WINAPI PNLFreePanelFrameDataRun(PPANEL_FRAME_RUN pData,PPANEL_RUN_GLOBAL pprgGlobal)
{
	int		i;

	if (pData == NULL) {
		return;
	}

	// 各ページの動画構造体ポインタ配列と以下の情報を開放
	if (pData->ppppnldataCell != NULL) {
		for (i = 0; i < pData->wPageMax; i++) {
			if (pData->ppppnldataCell[i] != NULL) {
				PNLFreePanelDataArrayRun(pData->ppppnldataCell[i],pprgGlobal,1);
				free(pData->ppppnldataCell[i]);
			}
		}
	}

	// 各ページの動画構造体ポインタ配列へのポインタ配列を開放
	if (pData->ppppnldataCell != NULL) {
		free(pData->ppppnldataCell);
	}

	// 各ページの動画構造体数配列を開放
	if (pData->pwActNumInPage != NULL) {
		free(pData->pwActNumInPage);
	}

	// フレーム情報を開放
	free(pData);
	return;
}
//-------------------------------------------------------------------
// PURPOSE  : INTAPANEL_FRAME_RUN	ppInfo		O:フレーム情報のポインタ
// RETURN   : @param PPANEL_DATA		ppdTable	I:表の部品ヘッダ
// RETURN   : -1=ファイル読込エラー(フレーム情報)
// RETURN   : -2=ファイル読込エラー(各フレームページの動画数格納配列)
// RETURN   : -10=メモリ不足(フレーム情報)
// RETURN   : -11=メモリ不足(各フレームページの動画数格納配列)
// RETURN   : -12=メモリ不足(フレーム以下の動画構造体へのポインタ配列)
// RETURN   : -13=メモリ不足(フレームページ以下の動画構造体配列)
// RETURN   : -20=部品情報の読み込み失敗
// ARGUMENT : FILE *file=�Ǎ��݃t�@�C��
// ARGUMENT : PPANEL_FRAME_RUN *ppInfo=�Ǎ��f�[�^�|�C���^�̊i�[�|�C���^
//
//-- DESCRIPTION ----------------------------------------------------
//-------------------------------------------------------------------
static long WINAPI PNLLoadPanelFrameData(FILE *file, PPANEL_DATA pInfo, PAGE_FILE_HEAD* pPageFileHead, PPANEL_FRAME_RUN *ppInfo,
	WORD wProjectVer,PPANEL_RUN_GLOBAL pprgGlobal, rect *prectFrame, PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY ,int iIndex)
{
	int				i, j;
	size_t			ret;
	PANEL_FRAME		tmpData;
	PPANEL_FRAME_RUN	ptrData = NULL;
	WORD			*pwActNumInPage = NULL;
	PPANEL_DATA		**ppptrCell = NULL;
	PPANEL_DATA		*pptrCellArray = NULL;
	long			lRet;
	WORD wPage;
	WORD *pw=NULL;
	int nTemp;

	// フレーム情報を読み込み	
#ifdef SH_4
	char	*pData_dmy;
	pData_dmy = (char *)calloc(1, SZ_PANEL_FRAME);
	if ( pData_dmy == NULL ) return( -1 );
	ret = IPSSfread(pData_dmy, SZ_PANEL_FRAME, 1, file);
	cpy_PANEL_FRAME( (void *)&tmpData, (void *)pData_dmy );
	IPSS_MEM_FREE( pData_dmy );
#else
	ret = IPSSfread(&tmpData, sizeof(PANEL_FRAME), 1, file);
#endif
	if (ret != 1) {
		return(-1);
	}
#ifdef CPU_BIGEND
{
	char	*pcwk;
	IPSSChgEndianAdr( &tmpData.addressPage );
	IPSSChgEndianAdr( &tmpData.addressCtrlInput );
	IPSSChgEndianAdr( &tmpData.addressCtrlDisp );
	IPSSChgEndian16(  (short *)&tmpData.wPage );
	IPSSChgEndian16(  (short *)&tmpData.wPageMax );
	pcwk = (char *)(&tmpData.ppppnldataCell);
	pcwk += 4;
	IPSSChgEndian16(  (short *)pcwk );
}
#endif /* CPU_BIGEND */

	// todo 1. [NSV810] NS15 フレーム部品の重なり情報があれば情報を読み出す
	lRet = PNLLoadOverlapParts( file, pPageFileHead, pInfo );
	if( lRet != 0 ){
		return -20;
	}
	ptrData = (PPANEL_FRAME_RUN)calloc(1, sizeof(PANEL_FRAME_RUN));
	if (ptrData == NULL) {
		return(-10);
	}

	// 読み込んだフレーム情報をコピー
	memcpy(ptrData, &tmpData, sizeof(PANEL_FRAME));
	ptrData->pwActNumInPage = NULL;
	ptrData->ppppnldataCell = NULL;

	// 各フレームページの動画数格納配列を確保し、読み込み
	if (ptrData->wPageMax > 0) {
		pwActNumInPage = ( WORD* )calloc( ptrData->wPageMax, sizeof( WORD ) );
		if (pwActNumInPage == NULL) {
			PNLFreePanelFrameDataRun(ptrData,pprgGlobal);
			return(-11);
		}
		ptrData->pwActNumInPage = pwActNumInPage;
		ret = IPSSfread(pwActNumInPage, sizeof(WORD) * ptrData->wPageMax, 1, file);
		if (ret != 1) {
			PNLFreePanelFrameDataRun(ptrData,pprgGlobal);
			return(-2);
		}
#ifdef CPU_BIGEND
		for( i=0 ; i<ptrData->wPageMax ; i++ ){
			IPSSChgEndian16( (short *)&pwActNumInPage[i] );
		}
#endif /* CPU_BIGEND */
	}

	ASSERT(pprgGlobal != NULL);
	if( pprgGlobal->getmessagevalid() == 1 && pprgGlobal->getrunwindow() != NULL ){
		pw = pprgGlobal->getrunwindow()->getlocaldevnum();
		PNLAdrCopy2NumDefault(&ptrData->numrPage,
									&ptrData->addressPage, pw, 0);
		PNLAdrCopy2NumDefault(&ptrData->numrCtrlInput,
									&ptrData->addressCtrlInput, pw, 0);
		PNLAdrCopy2NumDefault(&ptrData->numrCtrlDisp,
									&ptrData->addressCtrlDisp, pw, 0);
		ASSERT(pInfo != NULL);
		pInfo->pnlContents.ppnlFrameRun = ptrData;
		//	表示ページ番号のみ登録

		wPage = PNLGetFramePage(pInfo,pprgGlobal->getrunwindow(),1);
		/* ﾃｽﾄﾓｰﾄﾞ時にはwPageを０とする 2000.11.01 T.Shimizu */
		if ( pprgGlobal->gettestmode() ){
			wPage = 0;
		}

		PNLSetNumData(&ptrData->addressCtrlInput,
			&ptrData->numrCtrlInput, pprgGlobal->getrunwindow(), TYPE_NON);
		PNLSetNumData(&ptrData->addressCtrlDisp,
			&ptrData->numrCtrlDisp, pprgGlobal->getrunwindow(), TYPE_NON);
		nTemp = (ptrData->numrCtrlDisp.data.wData & 1);
	}

	// フレーム以下の動画構造体ポインタ配列へのポインタ配列を確保
	if (ptrData->wPageMax > 0) {
		ppptrCell = ( PPANEL_DATA** )calloc( ptrData->wPageMax, sizeof( PPANEL_DATA* ) );
		if (ppptrCell == NULL) {
			PNLFreePanelFrameDataRun(ptrData,pprgGlobal);
			return(-12);
		}
		memset(ppptrCell, 0, sizeof(PPANEL_DATA *) * ptrData->wPageMax);
		ptrData->ppppnldataCell = ppptrCell;
	}

	// フレームページ以下の動画構造体配列を確保し、読み込み
	for (i = 0; i < ptrData->wPageMax; i++) {
		if (pwActNumInPage[i] > 0) {
			pptrCellArray = ( PPANEL_DATA* )calloc( ( pwActNumInPage[i] + 1 ), sizeof( PPANEL_DATA ) );
								/* +1はターミネータ分			*/
			if (pptrCellArray == NULL) {
				PNLFreePanelFrameDataRun(ptrData,pprgGlobal);
				return(-13);
			}
			memset(pptrCellArray, 0, sizeof(PPANEL_DATA) * (pwActNumInPage[i] + 1));
			ppptrCell[i] = pptrCellArray;
			for (j = 0; j < pwActNumInPage[i]; j++) {
				if( wPage == i && nTemp == 1 ){
					lRet = PNLLoadPanelPartsData(file, &(pptrCellArray[j]), pPageFileHead, wProjectVer,pprgGlobal,prectFrame,ppdTable,0,0,0, 1);
				}else{
					lRet = PNLLoadPanelPartsData(file, &(pptrCellArray[j]), pPageFileHead, wProjectVer,pprgGlobal,prectFrame,ppdTable,0,0,0, 0);
				}
				if (lRet != 0) {
					PNLFreePanelFrameDataRun(ptrData,pprgGlobal);
					return(-20);
				}
				// todo 1. フレーム内部品フラグをセット
				if( pptrCellArray[j]->pOverLapParts ){
					PPANEL_OVERLAP_PARTS_RUN pOver = ( PPANEL_OVERLAP_PARTS_RUN )pptrCellArray[j]->pOverLapParts;
					pOver->nFrame = TRUE;
				}

			}
		}
	}
	// 読み込んだメモリ領域をセット
	ASSERT(ppInfo != NULL);
	*ppInfo = ptrData;
	return(0);
}

//-------------------------------------------------------------------
// PURPOSE  : INTAPANEL表情報(PANEL_TABLE_RUN)用のメモリを確保する
// RETURN   : 獲得したメモリポインタ (NULL=失敗)
// ARGUMENT : none
//
//-- DESCRIPTION ----------------------------------------------------
// 表内部品情報分はこの関数では確保されない。
// メモリ内は、0クリアで初期化される。
//-------------------------------------------------------------------
static PPANEL_TABLE_RUN WINAPI PNLAllocPanelTableDataRun(void)
{
	PPANEL_TABLE_RUN	ptrPnl = NULL;

	ptrPnl = (PPANEL_TABLE_RUN)malloc(sizeof(PANEL_TABLE_RUN));
	if (ptrPnl == NULL) {
		return(NULL);
	}
	memset(ptrPnl, 0, sizeof(PANEL_TABLE_RUN));

	// 初期値をセット
	ptrPnl->wType = ACT_BUTTON1;
	ptrPnl->lAddressAdd = 1;

	return(ptrPnl);
}
//-------------------------------------------------------------------
// PURPOSE  : INTAPANEL表情報(PANEL_TABLE)用のメモリを開放する
// RETURN   : なし
// ARGUMENT : PPANEL_TABLE pData=開放するデータ
//
//-- DESCRIPTION ----------------------------------------------------
//-------------------------------------------------------------------
static void WINAPI PNLFreePanelTableDataRun(PPANEL_TABLE_RUN pData,PPANEL_RUN_GLOBAL pprgGlobal)
{
	if (pData == NULL) {
		return;
	}

	// 動画構造体のポインタ配列と以下の情報を開放
	if (pData->pppnldataCell != NULL) {
		PNLFreePanelDataArrayRun(pData->pppnldataCell,pprgGlobal,1);
		free(pData->pppnldataCell);
	}

	// 表情報を開放
	free(pData);
	return;
}
//-------------------------------------------------------------------
// PURPOSE  : INTAPANEL表USER情報(PANEL_TABLE_USER_RUN)用のメモリを確保する
// RETURN   : 獲得したメモリポインタ (NULL=失敗)
// ARGUMENT : DWORD dwUserDataSize=ユーザデータサイズ [i]
//
//-- DESCRIPTION ----------------------------------------------------
// 表内部品情報分はこの関数では確保されない。
// メモリ内は、0クリアで初期化される。(dwUserDataSize pvUserData除く)
//-------------------------------------------------------------------
static PPANEL_TABLE_USER_RUN WINAPI PNLAllocPanelTableUserDataRun(DWORD dwUserDataSize)
{
	PPANEL_TABLE_USER_RUN	ptrPnl = NULL;
	void				*ptrUser = NULL;

	ptrPnl = (PPANEL_TABLE_USER_RUN)malloc(sizeof(PANEL_TABLE_USER_RUN));
	if (ptrPnl == NULL) {
		return(NULL);
	}
	memset(ptrPnl, 0, sizeof(PANEL_TABLE_USER_RUN));

	if (dwUserDataSize > 0) {
		ptrUser = (void *)malloc(dwUserDataSize);
		if (ptrUser == NULL) {
			if (ptrPnl != NULL) {
				free(ptrPnl);
			}
			return(NULL);
		}
		memset(ptrUser, 0, dwUserDataSize);
		ptrPnl->pvUserData = ptrUser;
		ptrPnl->dwUserDataSize = dwUserDataSize;
	}

	// 初期値をセット
	ptrPnl->wType = ACT_BUTTON1;
	ptrPnl->lAddressAdd = 1;

	return(ptrPnl);
}

//-------------------------------------------------------------------
// PURPOSE  : INTAPANELE_HEAD*	pPageFileHead	I:画面ヘッダ情報へのポインタ
// RETURN   : PPANEL_DATA		ppdTable	I:表の部品ヘッダ
// RETURN   : -1=ファイル読込エラー(フレーム情報)
// RETURN   : -10=メモリ不足(表情報)
// RETURN   : -11=メモリ不足(表内動画構造体配列)
// RETURN   : -20=部品情報の読み込み失敗
// ARGUMENT : FILE *file=�Ǎ��݃t�@�C��
// ARGUMENT : PPANEL_TABLE_RUN *ppInfo=�Ǎ��f�[�^�|�C���^�̊i�[�|�C���^
//
//-- DESCRIPTION ----------------------------------------------------
//-------------------------------------------------------------------
static long WINAPI PNLLoadPanelTableData(FILE *file, PPANEL_TABLE_RUN *ppInfo, PAGE_FILE_HEAD* pPageFileHead,
										WORD wProjectVer,PPANEL_RUN_GLOBAL pprgGlobal,rect *prectFrame, PPANEL_DATA ppdTable,
										WORD wCellX, WORD wCellY ,int iIndex, int nDispFlag)
{
	int				i;
	int				nCount;						/* 表内部品数						*/
	size_t			ret;
	PANEL_TABLE		tmpData;
	PPANEL_TABLE_RUN	ptrData = NULL;
	PPANEL_DATA		*pptrCellArray = NULL;
	long			lRet;

	// 表情報を読み込み
#ifdef SH_4
	char	*pData_dmy;
	pData_dmy = (char *)calloc( 1, SZ_PANEL_TABLE );
	ret = IPSSfread(pData_dmy, SZ_PANEL_TABLE, 1, file);
	cpy_PANEL_TABLE( (void *)&tmpData, (void *)pData_dmy );
	free( pData_dmy );
#else
	ret = IPSSfread(&tmpData, sizeof(PANEL_TABLE), 1, file);
#endif
	if (ret != 1) {
		return(-1);
	}
#ifdef CPU_BIGEND
	IPSSChgEndianTbl( (PANEL_TABLE_USER *)&tmpData, 0 );
#endif /* CPU_BIGEND */

	// 表情報をメモリ獲得
	ptrData = PNLAllocPanelTableDataRun();
	if (ptrData == NULL) {
		return(-10);
	}

	// 読み込んだ表情報をコピー
	memcpy(ptrData, &tmpData, sizeof(PANEL_TABLE));
	ptrData->pppnldataCell = NULL;

	// todo 1. [NSV810] NS15 表部品の重なり情報があれば情報を読み出す
	lRet = PNLLoadOverlapParts( file, pPageFileHead, ppdTable );
	if (lRet != 0) {
		PNLFreePanelTableDataRun( ptrData, pprgGlobal );
		return -20;
	}
	// =============================================================
	// 表内の部品数を確定する
	// 項目名をチェックしている場合、項目名部はラベル部品となるため
	// 部品数としては、項目名をチェックしていない場合と変わらず、
	// X * Y となる
	// =============================================================
	nCount = ptrData->nXCell * ptrData->nYCell;

	// 表内動画構造体へのポインタ配列を確保(+1はターミネータ)
	if (nCount > 0) {
		pptrCellArray = ( PPANEL_DATA* )calloc( ( nCount + 1 ), sizeof( PPANEL_DATA ) );
		if (pptrCellArray == NULL) {
			PNLFreePanelTableDataRun(ptrData,pprgGlobal);
			return(-11);
		}
		memset(pptrCellArray, 0, sizeof(PPANEL_DATA) * (nCount + 1));
		ptrData->pppnldataCell = pptrCellArray;
	}

	// 表内部品情報を読み込み
	for (i = 0; i < nCount; i++) {
		lRet = PNLLoadPanelPartsData(file, &(pptrCellArray[i]), pPageFileHead, wProjectVer,pprgGlobal,prectFrame,ppdTable, 0, 0, 0, nDispFlag);
		if (lRet != 0) {
			PNLFreePanelTableDataRun(ptrData,pprgGlobal);
			return(-20);
		}
		// todo 1. 表内の部品フラグをセット
		if( pptrCellArray[i]->pOverLapParts ){
			PPANEL_OVERLAP_PARTS_RUN pOver = ( PPANEL_OVERLAP_PARTS_RUN )pptrCellArray[i]->pOverLapParts;
			pOver->nTable = TRUE;
		}
	}
	// 読み込んだメモリ領域をセット
	ASSERT(ppInfo != NULL);
	*ppInfo = ptrData;
	return(0);
}
//-------------------------------------------------------------------
// PURPOSE  : INTAPANEL表USER情報(PANEL_TABLE_USER)用のメモリを開放する
// RETURN   : なし
// ARGUMENT : PPANEL_TABLE_USER pData=開放するデータ
//
//-- DESCRIPTION ----------------------------------------------------
//-------------------------------------------------------------------
static void WINAPI PNLFreePanelTableUserDataRun(PPANEL_TABLE_USER_RUN pData,PPANEL_RUN_GLOBAL pprgGlobal)
{
	if (pData == NULL) {
		return;
	}

	if (pData->pvUserData != NULL) {
		free(pData->pvUserData);
	}

	// 動画構造体のポインタ配列と以下の情報を開放
	if (pData->pppnldataCell != NULL) {
		PNLFreePanelDataArrayRun(pData->pppnldataCell,pprgGlobal,1);
		free(pData->pppnldataCell);
	}

	// 表情報を開放
	free(pData);
	return;
}

//-------------------------------------------------------------------
// PURPOSE  : INTAPANEL表(USER動画)情報をロードする
// RETURN   : 0=正常終了
// RETURN   : -1=ファイル読込エラー(フレーム情報)
// RETURN   : -4=ファイル読込エラー(ユーザデータ)
// RETURN   : -10=メモリ不足(表情報)
// RETURN   : -11=メモリ不足(表内動画構造体配列)
// RETURN   : -20=部品情報の読み込み失敗
// ARGUMENT : FILE *file=読込みファイル
// ARGUMENT : PPANEL_TABLE_USER_RUN *ppInfo=読込データポインタの格納ポインタ
//
//-- DESCRIPTION ----------------------------------------------------
//-------------------------------------------------------------------
static long WINAPI PNLLoadPanelTableUserData(FILE *file, PPANEL_TABLE_USER_RUN *ppInfo, PAGE_FILE_HEAD* pPageFileHead,
											WORD wProjectVer,PPANEL_RUN_GLOBAL pprgGlobal,rect *prectFrame, PPANEL_DATA ppdTable,
											WORD wCellX, WORD wCellY ,int iIndex, int nDispFlag)
{
	int					i;
	int					nCount;						/* 表内部品数						*/
	size_t				ret;
	PANEL_TABLE_USER	tmpData;
	PPANEL_TABLE_USER_RUN	ptrData = NULL;
	PPANEL_DATA			*pptrCellArray = NULL;
	long				lRet;
	void				*ptrUser;

	// 表情報を読み込み
#if SH_4
	char	*pData_dmy;
	pData_dmy = (char *)malloc( SZ_PANEL_TABLE_USER );
	ret = IPSSfread(pData_dmy, SZ_PANEL_TABLE_USER, 1, file);
	cpy_PANEL_TABLE_USER( (void *)&tmpData, (void *)pData_dmy );
	free( pData_dmy );
#else
	ret = IPSSfread(&tmpData, sizeof(PANEL_TABLE_USER), 1, file);
#endif
	if (ret != 1) {
		return(-1);
	}
#ifdef CPU_BIGEND
	IPSSChgEndianTbl( &tmpData, 1 );
#endif /* CPU_BIGEND */
#ifndef _UNICODE
	TCHAR szTemp[(BUTTON_LIBNAME_LENGTH+1)*2];
	WideCharToMultiByte(CP_ACP,WC_COMPOSITECHECK,(WCHAR*)tmpData.szLibName,
						-1,szTemp,BUTTON_LIBNAME_LENGTH+1,NULL,NULL);
	_tcscpy(tmpData.szLibName,szTemp);
#endif
	// 表情報をメモリ獲得
	ptrData = PNLAllocPanelTableUserDataRun(tmpData.dwUserDataSize);
	if (ptrData == NULL) {
		return(-10);
	}

	// 読み込んだ表情報をコピー
	ptrUser = ptrData->pvUserData;
	memcpy(ptrData, &tmpData, sizeof(PANEL_TABLE_USER));
	ptrData->pvUserData = ptrUser;
	ptrData->pppnldataCell = NULL;

	// =============================================================
	// 表内の部品数を確定する
	// 項目名をチェックしている場合、項目名部はラベル部品となるため
	// 部品数としては、項目名をチェックしていない場合と変わらず、
	// X * Y となる
	// =============================================================
	nCount = ptrData->nXCell * ptrData->nYCell;

	// 表内動画構造体配列を確保
	if (nCount > 0) {
		pptrCellArray = (PPANEL_DATA *)malloc(sizeof(PPANEL_DATA) * (nCount + 1));
		if (pptrCellArray == NULL) {
			PNLFreePanelTableUserDataRun(ptrData,pprgGlobal);
			return(-11);
		}
		memset(pptrCellArray, 0, sizeof(PPANEL_DATA) * (nCount + 1));
		ptrData->pppnldataCell = pptrCellArray;
	}

	// 表内部品情報を読み込み
	for (i = 0; i < nCount; i++) {
		lRet = PNLLoadPanelPartsData(file, &(pptrCellArray[i]), pPageFileHead, wProjectVer,pprgGlobal,prectFrame,ppdTable, 0, 0, 0, nDispFlag);
		if (lRet != 0) {
			PNLFreePanelTableUserDataRun(ptrData,pprgGlobal);
			return(-20);
		}
	}

	// ユーザデータ読込
	if (ptrData->dwUserDataSize > 0) {
		ret = IPSSfread(ptrUser, ptrData->dwUserDataSize, 1, file);
		if (ret != 1) {
			PNLFreePanelTableUserDataRun(ptrData,pprgGlobal);
			return(-4);
		}
	}

	// 読み込んだメモリ領域をセット
	ASSERT(ppInfo != NULL);
	*ppInfo = ptrData;
	return(0);
}
//-------------------------------------------------------------------
// PURPOSE  : INTAPANELユーザ定義部品情報(PANEL_USER_RUN)用のメモリを確保する
// RETURN   : 獲得したメモリポインタ (NULL=失敗)
// ARGUMENT : DWORD dwUserDataSize=ユーザデータサイズ [i]
//
//-- DESCRIPTION ----------------------------------------------------
// 文字列実体分はこの関数では確保されない。
// メモリ内は、0クリアで初期化される。(dwUserDataSize pvUserData除く)
//-------------------------------------------------------------------
static PPANEL_USER_RUN WINAPI PNLAllocPanelUserDataRun(DWORD dwUserDataSize)
{
	PPANEL_USER_RUN			ptrPnl = NULL;
	void				*ptrUser = NULL;

	ptrPnl = (PPANEL_USER_RUN)malloc(sizeof(PANEL_USER_RUN));
	if (ptrPnl == NULL) {
		return(NULL);
	}
	memset(ptrPnl, 0, sizeof(PANEL_USER_RUN));

	if (dwUserDataSize > 0) {
		ptrUser = (void *)malloc(dwUserDataSize);
		if (ptrUser == NULL) {
			if (ptrPnl != NULL) {
				free(ptrPnl);
			}
			return(NULL);
		}
		memset(ptrUser, 0, dwUserDataSize);
		ptrPnl->pvUserData = ptrUser;
		ptrPnl->dwUserDataSize = dwUserDataSize;
	}

	return(ptrPnl);
}
//-------------------------------------------------------------------
// PURPOSE  : INTAPANELユーザ定義部品情報(PANEL_USER)用のメモリを開放する
// RETURN   : なし
// ARGUMENT : PPANEL_USER pData=開放するデータ
//
//-- DESCRIPTION ----------------------------------------------------
//-------------------------------------------------------------------
static void WINAPI PNLFreePanelUserDataRun(PPANEL_USER_RUN pData)
{
	if (pData == NULL) {
		return;
	}

	if (pData->pvUserData != NULL) {
		free(pData->pvUserData);
	}

	if (pData->pbCBData != NULL) {
		free(pData->pbCBData);
	}

	if (pData->pbCWData != NULL) {
		free(pData->pbCWData);
	}

	// ユーザ定義部品情報を開放
	free(pData);
	return;
}
//-------------------------------------------------------------------
// PURPOSE  : INTAPANELユーザ定義部品情報をロードする
// RETURN   : 0=正常終了
// RETURN   : -1=ファイル読込エラー(ユーザ定義部品情報)
// RETURN   : -4=ファイル読込エラー(ユーザ情報)
// RETURN   : -10=メモリ不足(ユーザ定義部品情報)
// ARGUMENT : FILE *file=読込みファイル
// ARGUMENT : PPANEL_USER_RUN *ppInfo=読込データポインタの格納ポインタ
//
//-- DESCRIPTION ----------------------------------------------------
//-------------------------------------------------------------------
static long WINAPI PNLLoadPanelUserData(FILE *file, PPANEL_USER_RUN *ppInfo, WORD wProjectVer)
{
	size_t			ret;
	PANEL_USER		tmpData;
	PPANEL_USER_RUN		ptrData;
	void			*ptrUser;
	BYTE			*bpTmpCb = NULL;
	BYTE			*bpTmpCw = NULL;

	// ユーザ定義部品情報を読み込み
#if SH_4
	char	*pData_dmy;
	pData_dmy = (char *)malloc( SZ_PANEL_USER );
	ret = IPSSfread(pData_dmy, SZ_PANEL_USER, 1, file);
	cpy_PANEL_USER( (void *)&tmpData, (void *)pData_dmy );
	free( pData_dmy );
#else
	ret = IPSSfread(&tmpData, sizeof(PANEL_USER), 1, file);
#endif
	if (ret != 1) {
		return(-1);
	}
#ifdef CPU_BIGEND
	IPSSChgEndianAdr( &tmpData.addressCtrlInput );
	IPSSChgEndianAdr( &tmpData.addressCtrlDisp );
	IPSSChgEndian16(  (short *)&tmpData.wCycle );
	IPSSChgEndian32(  &tmpData.lCBMin );
	IPSSChgEndian32(  &tmpData.lCBMax );
	IPSSChgEndian32(  &tmpData.lCWMin );
	IPSSChgEndian32(  &tmpData.lCWMax );
	for( short i=0 ; i<BUTTON_LIBNAME_LENGTH ; i++ ){
		IPSSChgEndian16( (short *)&tmpData.szLibName[i] );
	}
	IPSSChgEndian32( (long *)&tmpData.dwUserDataSize );
#endif /* CPU_BIGEND */
#ifndef _UNICODE
	TCHAR szTemp[(BUTTON_LIBNAME_LENGTH+1)*2];
	WideCharToMultiByte(CP_ACP,WC_COMPOSITECHECK,(WCHAR*)tmpData.szLibName,
						-1,szTemp,BUTTON_LIBNAME_LENGTH+1,NULL,NULL);
	_tcscpy(tmpData.szLibName,szTemp);
#endif
	// ユーザ定義部品情報をメモリ獲得
	ptrData = PNLAllocPanelUserDataRun(tmpData.dwUserDataSize);
	if (ptrData == NULL) {
		return(-10);
	}

	// 読み込んだユーザ定義部品情報をコピー
	ptrUser = ptrData->pvUserData;
	memcpy(ptrData, &tmpData, sizeof(PANEL_USER));
	ptrData->pvUserData = ptrUser;

	// ユーザデータ読込
	if (ptrData->dwUserDataSize > 0) {
		ret = IPSSfread(ptrUser, ptrData->dwUserDataSize, 1, file);
		if (ret != 1) {
			PNLFreePanelUserDataRun(ptrData);
			return(-4);
		}
	}

	// CB CW エリアをメモリ獲得
	bpTmpCb = (BYTE *)malloc(sizeof(BYTE) * (ptrData->lCBMax - ptrData->lCBMin + 1) / 8);
	if (bpTmpCb == NULL) {
		PNLFreePanelUserDataRun(ptrData);
		return(-11);
	}

	//	FUKE	'98.10.15
	memset(bpTmpCb, 0,
				sizeof(BYTE) * (ptrData->lCBMax - ptrData->lCBMin + 1) / 8);

	bpTmpCw = (BYTE *)malloc(sizeof(BYTE) * (ptrData->lCWMax - ptrData->lCWMin + 1) * 2);
	if (bpTmpCw == NULL) {
		PNLFreePanelUserDataRun(ptrData);
		return(-12);
	}

	//	FUKE	'98.10.15
	memset(bpTmpCw, 0,
				sizeof(BYTE) * (ptrData->lCWMax - ptrData->lCWMin + 1) * 2);

	ptrData->pbCBData = bpTmpCb;
	ptrData->pbCWData = bpTmpCw;

	// 読み込んだメモリ領域をセット
	ASSERT(ppInfo != NULL);
	*ppInfo = ptrData;
	return(0);
}

//-------------------------------------------------------------------
// PURPOSE  : INTAPANEL図形用のメモリを確保する
// RETURN   : 獲得したメモリポインタ (NULL=失敗)
// ARGUMENT : WORD wType 図形ID[i]
//
//-- DESCRIPTION ----------------------------------------------------
// メモリ内は、0クリアで初期化される。
//-------------------------------------------------------------------
static PPANEL_SHAPE PNLAllocPanelShapeData(WORD wType)
{
	PPANEL_SHAPE ptrPnl = ( PPANEL_SHAPE )calloc( 1, sizeof( PANEL_SHAPE ) );
	if (ptrPnl == NULL) {
		return(NULL);
	}
	memset(ptrPnl, 0, sizeof(PANEL_SHAPE));

	switch(wType){
	case ACT_RECT:		// 矩形
		break;
	case ACT_OVAL:		// 円
		break;
	case ACT_LINE:		// 直線
		break;
	case ACT_POLY:		// 多角形
		break;
	case ACT_PIE:		// 扇形
		ptrPnl->shape_data.data.is_arc.no_pie = 1;
		break;
	case ACT_ARC:		// 円弧
		ptrPnl->shape_data.data.is_arc.no_pie = 0;
		break;
	case ACT_LINES:		// 連続直線
		break;
	}
	return(ptrPnl);
}
//-------------------------------------------------------------------
// PURPOSE  : INTAPANEL図形情報(PANEL_SHAPE)用のメモリを開放する
// RETURN   : なし
// ARGUMENT : PPANEL_SHAPE pData=開放するデータ
//
//-- DESCRIPTION ----------------------------------------------------
//-------------------------------------------------------------------
static void PNLFreePanelShapeData(WORD wType,PPANEL_SHAPE pData)
{
	if (pData == NULL) {
		return;
	}
	if(wType == ACT_POLY || wType == ACT_LINES){
		if(pData->shape_data.data.is_poly.num_pts > 0 && pData->shape_data.data.is_poly.pts){
			free(pData->shape_data.data.is_poly.pts);
		}
	}
	// 図形情報を開放
	free(pData);

	return;
}

/////////////////////////////////////////////////////////////////////////////
/**
* 矢印図形の外接矩形を再計算する \n
* (NSV62で新規作成)

* @param	PANEL_DATA		*pData \n
*			I : 部品ヘッダ
* @param	PPANEL_SHAPE	*pShape \n
*			I : 読み出した図形データの格納ポインタ
*
* @return	なし\n
*/

void PNLSetAllowRect( PANEL_DATA *pData, PPANEL_SHAPE pShape )
{
	rect	rNew;	/* 新しい外接矩形の計算用 */
	short	i;		/* カウンタ */
	
	if( (pData==NULL) || (pShape==NULL) ){ return; }

	/* 矢印図形の各座標の最大／最小を求める */
	memset( &rNew, 0x00, sizeof(rNew) );
	rNew.Xmax = pData->rBounds.Xmax - pData->rBounds.Xmin;
	rNew.Ymax = pData->rBounds.Ymax - pData->rBounds.Ymin;
	/* 始点側の矢印有り */
	if( pShape->shape_data.allow.nAllowStyle & 0x1 ){
		for( i=2 ; i<4 ; i++ ){
			rNew.Xmin = min( rNew.Xmin, pShape->shape_data.allow.pts[i].X );
			rNew.Ymin = min( rNew.Ymin, pShape->shape_data.allow.pts[i].Y );
			rNew.Xmax = max( rNew.Xmax, pShape->shape_data.allow.pts[i].X );
			rNew.Ymax = max( rNew.Ymax, pShape->shape_data.allow.pts[i].Y );
		}
	}
	/* 終点側の矢印有り */
	if( pShape->shape_data.allow.nAllowStyle & 0x2 ){
		for( i=4 ; i<6 ; i++ ){
			rNew.Xmin = min( rNew.Xmin, pShape->shape_data.allow.pts[i].X );
			rNew.Ymin = min( rNew.Ymin, pShape->shape_data.allow.pts[i].Y );
			rNew.Xmax = max( rNew.Xmax, pShape->shape_data.allow.pts[i].X );
			rNew.Ymax = max( rNew.Ymax, pShape->shape_data.allow.pts[i].Y );
		}
	}

	/* 外接矩形を算出する */
	pData->rBounds.Xmin = pData->rBounds.Xmin + rNew.Xmin;
	pData->rBounds.Ymin = pData->rBounds.Ymin + rNew.Ymin;
	pData->rBounds.Xmax = pData->rBounds.Xmin + (rNew.Xmax - rNew.Xmin);
	pData->rBounds.Ymax = pData->rBounds.Ymin + (rNew.Ymax - rNew.Ymin);

	/* 矢印の各座標を求めなおす */
	for( i=0 ; i<6 ; i++ ){
		pShape->shape_data.allow.pts[i].X -= rNew.Xmin;
		pShape->shape_data.allow.pts[i].Y -= rNew.Ymin;
	}

	return;
}


/////////////////////////////////////////////////////////////////////////////
/**
* 図形情報を読み出す
*
* @param	FILE	*file \n
*			I : ファイルハンドル
* @param	WORD	wType \n
*			I : 図形種別
* @param	PPANEL_SHAPE	ppInfo \n
*			I : 読み出した図形データの格納ポインタ
* @param	WORD	wProjectVer \n
*			I : プロジェクトバージョン
*
* @return	0   = 正常終了 \n
* @return	-1  = ファイル読込エラー(図形情報) \n
* @return	-4  = ファイル読込エラー(図形) \n
* @return	-10 = メモリ不足(図形情報) \n
*
* @note		NSV62:図形タイプの設定追加・図形別データの共用体化に対応
*/
static long PNLLoadPanelShapeData(FILE *file, WORD wType,PPANEL_SHAPE *ppInfo, WORD wProjectVer)
{
	size_t			ret = 0;
	PANEL_SHAPE		tmpData = {0};
	PPANEL_SHAPE	ptrData = NULL;

	// 図形情報を読み込み
#ifdef SH_4
	char	*pData_dmy = ( char* )calloc( 1, SZ_PANEL_SHAPE );
	ret = IPSSfread(pData_dmy, SZ_PANEL_SHAPE, 1, file);
	tmpData.para.wType = wType;	/* 図形のタイプをセットする */
	cpy_PANEL_SHAPE( (void *)&tmpData, (void *)pData_dmy );
	free( pData_dmy );
#else
	ret = fread(&tmpData, sizeof(PANEL_SHAPE), 1, file);
#endif
	if (ret != 1) {
		return(-1);
	}
#ifdef CPU_BIGEND
	IPSSChgEndianShape( &tmpData );
#endif /* CPU_BIGEND */

	// 図形情報をメモリ獲得
	ptrData = PNLAllocPanelShapeData(wType);
	if (ptrData == NULL) {
		return(-10);
	}
	// 読み込んだ図形情報をコピー
	memcpy(ptrData, &tmpData, sizeof(PANEL_SHAPE));

	// 多角形または連続直線の場合は頂点を読み出す
	if(wType == ACT_POLY || wType == ACT_LINES){
		if(ptrData->shape_data.data.is_poly.num_pts > 0){	// 頂点分のpointをallocしてread
			void *p;
			p = malloc(ptrData->shape_data.data.is_poly.num_pts*sizeof(point));
			if(p == NULL) return -1;
			ptrData->shape_data.data.is_poly.pts = (point *)p;
			ret = fread(p, ptrData->shape_data.data.is_poly.num_pts*sizeof(point), 1, file);
			if (ret != 1) {
				free(p);
				return(-1);
			}
#ifdef CPU_BIGEND
			for( short i=0 ; i<ptrData->shape_data.data.is_poly.num_pts ; i++ ){
				IPSSChgEndian16( &ptrData->shape_data.data.is_poly.pts[i].X );
				IPSSChgEndian16( &ptrData->shape_data.data.is_poly.pts[i].Y );
			}
#endif
		}
	}

	// 読み込んだメモリ領域をセット
	*ppInfo = ptrData;
	return(0);
}

//
// ＤＬＬ部品の内容を開放する
//
static long WINAPI PNLDeleteDllPartsData(PPANEL_DATA pInfo,PPANEL_RUN_GLOBAL pprgGlobal)
{
	PANEL_USER_DLL pudData;
	UINT i;

	ASSERT(pprgGlobal != NULL);
	ASSERT(pInfo != NULL);

	pudData.setprwGlobal(pprgGlobal->getrunwindow());
	pudData.setprgGlobal(pprgGlobal);
	pudData.setpdData(pInfo);

	i = pInfo->ulSizeOfData;	// ここにDLL index no.がセットされている
	if( pprgGlobal->getpartsdllinfoaddr(i)->procIppiDeleteParts == NULL )
				return -1;		// 不正なDLL
	pprgGlobal->getpartsdllinfoaddr(i)->procIppiDeleteParts(&pudData);
			return 0;			// OK
}
//-------------------------------------------------------------------
// PURPOSE  : INTAPANEL部品情報用のメモリを開放する
// RETURN   : なし
// ARGUMENT : PPANEL_DATA pData=開放するデータ
//
//-- DESCRIPTION ----------------------------------------------------
// この関数はPANEL_DATA自身は開放しない
// PANEL_DATAのpnlContents以下を開放する
//-------------------------------------------------------------------
static void WINAPI PNLFreePanelDataContents(PPANEL_DATA pData,PPANEL_RUN_GLOBAL pprgGlobal)
{
	// 部品データを開放
	switch (pData->wType) {
	case ACT_TABLE:				//  表動画
		PNLFreePanelTableDataRun((PPANEL_TABLE_RUN)pData->pnlContents.ppnlTable,pprgGlobal);
		break;
	case ACT_FRAME:				//  フレーム動画
		PNLFreePanelFrameDataRun((PPANEL_FRAME_RUN)pData->pnlContents.ppnlFrame,pprgGlobal);
		break;
	case ACT_USER:				//  ユーザ定義動画
		PNLFreePanelUserDataRun((PPANEL_USER_RUN)pData->pnlContents.ppnlUser);
		break;
	case ACT_TABLE_USER:		//  表USER動画
		PNLFreePanelTableUserDataRun((PPANEL_TABLE_USER_RUN)pData->pnlContents.ppnlTableUser,pprgGlobal);
		break;
	case ACT_RECT:		// 矩形
	case ACT_OVAL:		// 円
	case ACT_LINE:		// 直線
	case ACT_POLY:		// 多角形
	case ACT_PIE:		// 扇形
	case ACT_ARC:		// 円弧
	case ACT_LINES:		// 連続直線
	case ACT_ALLOW:		// NSV62:矢印図形
		PNLFreePanelShapeData(pData->wType,pData->pnlContents.ppnlShape);
		break;
	case ACT_GROUP:		// Group
		break;
	default:
		PNLDeleteDllPartsData(pData,pprgGlobal);
		break;
	}
//#ifndef _LINUX
	free(pData);
//#endif //_LINUX
	return;
}

/////////////////////////////////////////////////////////////////////////////
/**
* 画面読み込み時に確保した部品の重なり描画情報用メモリを解放します。
*
* @param	PPANEL_RUN_GLOBAL	pprgGlobal \n
*			I : RUN外部共通情報
* @param	PPANEL_DATA	pData \n
*			I : 部品情報
*
* @return	void	none
*
* @note		[NSV810] NS15対応 性能改善 新規作成
*/
void WINAPI PNLFreeOverlapPartsInfo( PPANEL_DATA pData )
{
	if( !pData ){
		return;
	}

	PPANEL_OVERLAP_PARTS_RUN pOverlapR = ( PPANEL_OVERLAP_PARTS_RUN )( pData->pOverLapParts );
	if( pOverlapR ){
		IPSS_MEM_FREE( pOverlapR->pOverLap );
	}
	IPSS_MEM_FREE( pData->pOverLapParts );
}

/////////////////////////////////////////////////////////////////////////////
/**
* 動画構造体PANEL_DATA配列に保持している部品の重なり描画情報用メモリを解放します。
*
* @param	PPAGE_FILE_HEAD	pPageHead \n
*			I : 画面ヘッダ
* @param	PPANEL_DATA	pData \n
*			I : 開放する動画構造体へのポインタ配列
*
* @return	void	none
*
* @note		[NSV810] NS15対応 性能改善 新規作成
*/
void WINAPI PNLFreePanelDataOverlapArrayRun(PPAGE_FILE_HEAD pPageHead,PPANEL_DATA *ppData)
{
	// 重なり情報が設定されていない場合は処理しない
	PPAGE_FILE_HEAD_OPTION_RUN pOptionR = (PPAGE_FILE_HEAD_OPTION_RUN)pPageHead->pOptionRun;
	if( pOptionR ){
		if( !pOptionR->nDrawOverlap ){
			return;
		}
	}else{
		// pPageHead->pOptionRunがない場合、重なり描画情報はない
		return;
	}
	if (ppData == NULL) {
		return;
	}

	// ぶら下がる部品の重なり情報をすべて開放する
	for (int i = 0; ; i++) {
		if (ppData[i] == NULL) {
			break;
		}
		/// 部品の重なり情報領域解放
		PNLFreeOverlapPartsInfo( ppData[i] );
	}
	return;
}
//-------------------------------------------------------------------
// PURPOSE  : INTAPANEL部品情報(動画構造体PANEL_DATA)配列のメモリを開放する
// RETURN   : なし
// ARGUMENT : PPANEL_DATA *ppData=開放する動画構造体へのポインタ配列
//
//-- DESCRIPTION ----------------------------------------------------
// この関数はPANEL_DATAへのポインタ配列をNULLターミネートまで順次、
// ぶら下がるPANEL_DATA以下の全ての部品情報を開放する
//-------------------------------------------------------------------
/**
 * todo 1. 2007.04.24 [NSV663] APT06-084不具合修正：画面データ領域初期化するように修正
 */
void WINAPI PNLFreePanelDataArrayRun(PPANEL_DATA *ppData,PPANEL_RUN_GLOBAL pprgGlobal,short nFreeFlag)
{
	unsigned short i,j,k;
	WORD wParts;
	ULONG ulSheet=0x1;

	if (ppData == NULL) {
		return;
	}

	// ぶら下がる部品情報を開放する
	if( nFreeFlag ){
		/// 画面データを開放する
		for (i = 0; ; i++) {
			if (ppData[i] == NULL) {
				break;
			}
			/// todo 2. 部品の重なり情報領域解放
			PNLFreeOverlapPartsInfo( ppData[i] );
			PNLFreePanelDataContents(ppData[i],pprgGlobal);
			/// todo 1. [NSV663] APT06-084不具合対応
			ppData[i] = NULL;
		}
	}else{
		ASSERT(pprgGlobal != NULL);
		/// シート画面データを開放する
		for( i = 0; i < MAX_SHEET_NO; i++, ulSheet<<=1 ){
			if( !(pprgGlobal->getsheetinfo() & ulSheet ) && pprgGlobal->getsheetparts(i) != 0 && pprgGlobal->getsheetparts(i) != 1 ){ //[NSV3 Porting] :: defect fix #126
				for( k = i + 1, wParts = 0xFFFF; k <= MAX_SHEET_NO; k++ ){
					if( pprgGlobal->getsheetparts(k) != 0 ){
						wParts = pprgGlobal->getsheetparts(k) - 1;
						break;
					}
				}
				for( j = pprgGlobal->getsheetparts(i) - 1; j < wParts; j++ ){
					if (ppData[j] == NULL) {
						return;
					}
					/// todo 2. 部品の重なり情報領域解放
					PNLFreeOverlapPartsInfo( ppData[j] );
					PNLFreePanelDataContents(ppData[j],pprgGlobal);
					/// todo 1. [NSV663] APT06-084不具合対応
					ppData[j] = NULL;
				}
			}
		}
		/// シートの後に連結されている画面データを開放する
		for (i = pprgGlobal->getsheetparts(MAX_SHEET_NO) - 1; ; i++) {
			if (ppData[i] == NULL) {
				break;
			}
			/// todo 2. 部品の重なり情報領域解放
			PNLFreeOverlapPartsInfo( ppData[i] );
			PNLFreePanelDataContents(ppData[i],pprgGlobal);
			/// todo 1. [NSV663] APT06-084不具合対応
			ppData[i] = NULL;
		}
	}
	return;
}


int lstrcmp2( TCHAR *szStr1, TCHAR *szStr2 )
{
	int i;

	ASSERT((szStr1 != NULL) && (szStr2 != NULL));
//#ifndef _LINUX
	for( i = 0; i < 16; i++ ){
		if( szStr1[i] != szStr2[i]){
			return 1;
		}else if( szStr1[i] == szStr2[i] && szStr1[i] == ('\0') )
			return 0;
	}
//#endif //_LINUX
	return 0;
}

//
// int				iIndex		I:部品配列位置
//
/* XXX */

static long WINAPI PNLLoadDllPartsData(FILE *file, PPANEL_DATA pInfo, WORD wProjectVer,PPANEL_RUN_GLOBAL pprgGlobal,rect *prectFrame, PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY ,int iIndex, int nDispFlag)
{
	PANEL_USER_DLL pudData;
	void *p;
	UINT i;
	BOOL bRet;
	long lRet;
	AGSWINDOW_SYS *agsGS=NULL;

	ASSERT(pprgGlobal != NULL);

	pudData.setprwGlobal(pprgGlobal->getrunwindow());
	pudData.setprgGlobal(pprgGlobal);

//#ifndef _LINUX
	for( i = 0; i < pprgGlobal->getmaxparts(); i++ )
	{
		PANEL_PARTSDLL_INFO* test = pprgGlobal->getpartsdllinfoaddr(i);
		if( lstrcmp2(pInfo->szPartsName, pprgGlobal->getpartsdllinfoaddr(i)->szIDString) == 0 )
		{

			if( pprgGlobal->getpartsdllinfoaddr(i)->procIppiNewParts == NULL )
				return -1;		// 不正なDLL
			if( pprgGlobal->getpartsdllinfoaddr(i)->procIppiDeleteParts == NULL )
				return -1;		// 不正なDLL
			if( pprgGlobal->getpartsdllinfoaddr(i)->procIppiOnCommand == NULL )
				return -1;		// 不正なDLL

			p = pprgGlobal->getpartsdllinfoaddr(i)->procIppiNewParts(&pudData);
			if(p){
				pInfo->pnlContents.vContents = p;
				pudData.setpdData(pInfo);

				bRet = pprgGlobal->getpartsdllinfoaddr(i)->procIppiOnCommand( &pudData,IPPI_COMMAND_READ_PARTS,(void *)file,&lRet);
				if(bRet==0 && lRet==0)
				{
					pInfo->ulSizeOfData = i;	// このエリアにDLL index no.をセット
					if(  pprgGlobal->getmessagevalid() == 1 && pprgGlobal->getrunwindow() != NULL )
					{
						PNLPartsInitFunc( pprgGlobal->getrunwindow(), pInfo );
						if( nDispFlag >= 1 )
						{
							PNLSetDataDefault(pprgGlobal->getrunwindow()->getwnd(), pInfo, pprgGlobal, pprgGlobal->getrunwindow(),0);
							PNLSetData(pprgGlobal->getrunwindow()->getwnd(), pInfo, pprgGlobal, pprgGlobal->getrunwindow(),NULL);

							if( nDispFlag == 1 && pprgGlobal->gettestmode() == 0 ){
								PNLDisp(pprgGlobal->getrunwindow()->getwnd(), agsGS, pInfo, pprgGlobal, DRAW_ALL, prectFrame, ppdTable, wCellX, wCellY ,i);
							}
						}
					}
					return 0;		// OK
				}
				else
				{
					pprgGlobal->getpartsdllinfoaddr(i)->procIppiDeleteParts(&pudData);
					return -2;		// read 失敗
				}
			}
			else
			{
				return -3;		// 新しく作れない
			}
		}
	}
	return -4;	// 知らない部品
//#endif //_LINUX

//#ifdef _LINUX
	//return 0;
//#endif //_LINUX
}

/////////////////////////////////////////////////////////////////////////////
/**
* PNLLoadPanelPartsDataの説明（部品データの読み出し処理）\n
* 部品ヘッダを読み出し、ヘッダにより各部品・図形の読み出し処理を実施する
*
* @param FILE				*file		I:ファイルポインタ
* @param PPANEL_DATA		ppInfo		I:読み込む部品の部品ヘッダ用ポインタ
* @param WORD				wProjectVer	I:プロジェクトバージョン\n
* @param PPANEL_RUN_GLOBAL	pprgGlobal	I:RUN画面共通構造体
* @param rect				*prectFrame	I:部品が属する矩形範囲(フレームなのでNULL)
* @param PPANEL_DATA		ppdTable	I:表の部品ヘッダ
* @param WORD				wCellX		I:表のＸ位置
* @param WORD				wCellY		I:表のＹ位置
* @param int				iIndex		I:部品配列位置
* @param int				nDispFlag	I:表示モード
*
* @return    0=正常終了 \n
*			-1=データ格納領域が異常 \n
*			-2=部品ヘッダ読出しエラー \n
*			-3=知らない部品種類 \n
*			-4=部品情報読出し中にエラー \n
*			-5=メモリ不足 (PANEL_DATA) \n
*
* @note		NSV50:図形の直線・連続直線の場合に太線分外接矩形を大きくする
* @note		NSV62:矢印図形の対応を追加
* @todo 1. 2005.03.16 [NSV7]NSJ対応：ｼｽﾃﾑﾒﾆｭｰ拡張によりﾕｰｻﾞ画面かどうかを関数で判定
*/
static long WINAPI PNLLoadPanelPartsData(FILE *file, PPANEL_DATA *ppInfo, PAGE_FILE_HEAD* pPageFileHead, WORD wProjectVer,
										PPANEL_RUN_GLOBAL pprgGlobal, rect *prectFrame, PPANEL_DATA ppdTable,
										WORD wCellX, WORD wCellY ,int iIndex, int nDispFlag )
{
	size_t		ret;

	long		lRet;
	int			unKnouwnParts;
	PPANEL_DATA	pInfo = NULL;
	AGSWINDOW_SYS *agsGS=NULL;
	rect rBox;
	short		nGrow;

	// データ格納領域が異常
	if (ppInfo == NULL) {
		return(-1);
	}

/*KIMURA 2000/10/27 �������c�� ���傫���t�@�C���͓ǂ܂Ȃ� start*/
	ASSERT(pprgGlobal != NULL);

	/// todo 1. [NSJ]ｼｽﾃﾑ画面以外のときのみ確認
	PANEL_USER_DLL pudData;
	pudData.setprgGlobal(pprgGlobal);
	if(	 (!IPSSIsSystemMenu(&pudData, pprgGlobal->getloadpage())) &&
		 (IPSSIsPopupPage( &pudData, pprgGlobal->getloadpage())!=2) ) {
		if( check_free_mem() ){
			return(-5);
		}
	}
/*KIMURA 2000/10/27 �������c�� ���傫���t�@�C���͓ǂ܂Ȃ� end*/
	// 動画構造体をメモリ獲得
	pInfo = ( PPANEL_DATA )calloc( 1, sizeof( PANEL_DATA ) );
	if (pInfo == NULL) {
		return(-5);
	}

	// 動画構造体をロード
#if SH_4
	//ret = IPSSfread(cPnlDatDmy, 4, 1, file);//
	ret = IPSSfread(cPnlDatDmy, SZ_PANEL_DATA, 1, file);
	cpy_PANEL_DATA( (void *)pInfo, (void *)cPnlDatDmy );
#else
	ret = IPSSfread(pInfo, sizeof(PANEL_DATA), 1, file);
#endif
	if (ret != 1) {
		free(pInfo);
		return(-2);
	}
#ifdef CPU_BIGEND
	IPSSChgEndianPnl( pInfo );
#endif /* CPU_BIGEND */
	if(pInfo->wType < ACT_RECT || pInfo->wType>=ACT_GROUP)
		pInfo->wFlickerIndex = 0;
	pInfo->nSelected = 0;
	pInfo->nErr = 0;
	pInfo->nInput = 0;		// 2000.2.20

// K.Onishi 95�Ή� >>
#ifndef _UNICODE
	TCHAR szBuf[STRING_MAX];
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pInfo->szPartsName,
							-1, szBuf, STRING_MAX, NULL, NULL);
	_tcscpy( pInfo->szPartsName, szBuf );
#endif
// << K.Onishi 95�Ή�

// 各部品に付属するデータを読み込み
	unKnouwnParts = 0;
	lRet = 0;
	switch (pInfo->wType) {
	case ACT_TABLE:				//  表動画
		{
			PPANEL_TABLE_RUN	ptrData = NULL;
			if( prectFrame == NULL )
				lRet = PNLLoadPanelTableData(file, &ptrData, pPageFileHead, wProjectVer,pprgGlobal, &pInfo->rBounds, pInfo, 0, 0, 0, nDispFlag);
			else{
				rBox.Xmin = prectFrame->Xmin + pInfo->rBounds.Xmin;
				rBox.Ymin = prectFrame->Ymin + pInfo->rBounds.Ymin;
				rBox.Xmax = prectFrame->Xmax + pInfo->rBounds.Xmax;
				rBox.Ymax = prectFrame->Ymax + pInfo->rBounds.Ymax;
				lRet = PNLLoadPanelTableData(file, &ptrData, pPageFileHead, wProjectVer,pprgGlobal, &rBox, pInfo, 0, 0, 0, nDispFlag);
			}
			if (lRet == 0) {
				pInfo->pnlContents.ppnlTableRun = ptrData;
			}
		}
		break;
	case ACT_FRAME:				//  フレーム動画
		{
			PPANEL_FRAME_RUN	ptrData = NULL;
			lRet = PNLLoadPanelFrameData( file, pInfo, pPageFileHead, &ptrData, wProjectVer, pprgGlobal, &pInfo->rBounds, pInfo, 0, 0, 0 );
			if (lRet == 0) {
				pInfo->pnlContents.ppnlFrameRun = ptrData;
			}
		}
		break;
	case ACT_USER:				//  ユーザ定義動画
		{
			PPANEL_USER_RUN	ptrData = NULL;
			lRet = PNLLoadPanelUserData(file, &ptrData, wProjectVer);
			if (lRet == 0) {
				pInfo->pnlContents.ppnlUserRun = ptrData;
				if( pprgGlobal->getrunwindow() != NULL && pprgGlobal->getmessagevalid() == 1){
					PNLUserDllParts(pprgGlobal->getrunwindow(), pInfo, USER_FUNC_INIT,NULL, NULL, 0, 0, NULL);
					if( nDispFlag == 1 ){
						PNLSetDataDefault(pprgGlobal->getrunwindow()->getwnd(), pInfo, pprgGlobal, pprgGlobal->getrunwindow(),0);
						PNLSetData(pprgGlobal->getrunwindow()->getwnd(), pInfo, pprgGlobal, pprgGlobal->getrunwindow(),NULL);
						PNLDisp(pprgGlobal->getrunwindow()->getwnd(), agsGS, pInfo, pprgGlobal, DRAW_ALL, prectFrame, ppdTable, wCellX , wCellY ,0);
					}
				}
			}
		}
		break;
	case ACT_TABLE_USER:		//  表USER動画
		{
			PPANEL_TABLE_USER_RUN	ptrData = NULL;
			if( prectFrame == NULL )
				lRet = PNLLoadPanelTableUserData(file, &ptrData, pPageFileHead, wProjectVer,pprgGlobal, &pInfo->rBounds, pInfo, 0, 0, 0, nDispFlag);
			else{
				rBox.Xmin = prectFrame->Xmin + pInfo->rBounds.Xmin;
				rBox.Ymin = prectFrame->Ymin + pInfo->rBounds.Ymin;
				rBox.Xmax = prectFrame->Xmax + pInfo->rBounds.Xmax;
				rBox.Ymax = prectFrame->Ymax + pInfo->rBounds.Ymax;
				lRet = PNLLoadPanelTableUserData(file, &ptrData, pPageFileHead, wProjectVer,pprgGlobal, &rBox, pInfo, 0, 0, 0, nDispFlag);
			}
			if (lRet == 0) {
				pInfo->pnlContents.ppnlTableUserRun = ptrData;
			}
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
		{
			PPANEL_SHAPE	ptrData = NULL;

			lRet = PNLLoadPanelShapeData(file, pInfo->wType, &ptrData, wProjectVer);
			if (lRet == 0) {
				pInfo->pnlContents.ppnlShape = ptrData;
				pInfo->pnlContents.ppnlShape->para.nOverlap = 0;

				/* NSV62:矢印図形の場合は外接矩形を変更する */
				if( pInfo->wType == ACT_ALLOW ){
					PNLSetAllowRect( pInfo, ptrData );
				}
				/* NSV5 :直線、連続直線の場合は外接矩形を太線幅分大きくする */
				/* NSV62:矢印図形追加 */
				if( pInfo->pnlContents.ppnlShape->para.bPenWidth > 1 ){
					if( pInfo->wType == ACT_LINE  ||
						pInfo->wType == ACT_LINES ||
						pInfo->wType == ACT_ALLOW ){
						nGrow = (short)pInfo->pnlContents.ppnlShape->para.bPenWidth / 2;
						/* X軸の左側を小さく、右側を大きくする */
						if( pInfo->rBounds.Xmin <= pInfo->rBounds.Xmax ){
							pInfo->rBounds.Xmin -= nGrow;
							pInfo->rBounds.Xmax += nGrow;
						} else {
							pInfo->rBounds.Xmin += nGrow;
							pInfo->rBounds.Xmax -= nGrow;
						}
						/* Y軸の上側を小さく、下側を大きくする */
						if( pInfo->rBounds.Ymin <= pInfo->rBounds.Ymax ){
							pInfo->rBounds.Ymin -= nGrow;
							pInfo->rBounds.Ymax += nGrow;
						} else {
							pInfo->rBounds.Ymin += nGrow;
							pInfo->rBounds.Ymax -= nGrow;
						}
					}
				}
			}
			// todo 2. [NSV810] NS15 部品重なり情報があれば情報を読み出す
			lRet = PNLLoadOverlapParts( file, pPageFileHead, pInfo );
		}
		break;
	case ACT_GROUP:		// Group
		pInfo->pnlContents.ppnlShape = NULL;
		// todo 2. [NSV810] NS15 部品重なり情報があれば情報を読み出す
		lRet = PNLLoadOverlapParts( file, pPageFileHead, pInfo );
		break;
	default:
		if(PNLLoadDllPartsData(file,pInfo,wProjectVer,pprgGlobal, prectFrame, ppdTable, wCellX , wCellY ,0, nDispFlag)){
			unKnouwnParts = 1;
		}
		// todo 2. [NSV810] NS15 部品重なり情報があれば情報を読み出す
		lRet = PNLLoadOverlapParts( file, pPageFileHead, pInfo );
		break;
	}

	if (unKnouwnParts != 0) {
//KIMURA 2000/07/27 pInfo��Free���� start
		free(pInfo);
		pInfo = NULL;
		return(-3);
	}

	if (lRet != 0) {
//KIMURA 2000/07/27 pInfo��Free���� start
		free(pInfo);
		pInfo = NULL;
		return(-4);
	}

	// 結果を返す
	*ppInfo = pInfo;

	return(0);
}

// ==========================================================================
/**
* PNLLoadMasterData(�V�[�g�f�[�^�Ǎ��ݏ���) \n
* �EVer4�ȍ~�A�������ꊇ�Ǎ��݂Ƃ��邽�ߖ{�֐���NS��p�Ƃ���\n
*   �w���ʔԍ��̃V�[�g�f�[�^��ǂݍ���()\n
*   1.pszPath�Ŏ������t�H���_�ɂ����ʔԍ�nNumber�̉�ʃt�@�C�������[�h���܂��B\n
*   2.PAGE_FILE_HEAD�\���̗̈�͖{�֐����Ŋl������A�l�������������̃|�C���^��\n
*     ppPageHead�ɕԂ���܂��B  \n
*   3.PANEL_DATA�\���̃|�C���^�z��̈�͖{�֐����Ŋl������A�l�������������̃|�C���^��\n
*     pppPanelData�ɕԂ���܂��B  \n
*   4.ppPanelData�ɕԂ����PANEL_DATA�\���̃|�C���^�z��̈�̔z�񐔂́AppPageHead�ɕԂ����\n
*     PAGE_FILE_HEAD�\���̂̃����o�[nTotalAct+1���m�ۂ���AnTotalAct���ǂݍ��݂܂��B\n
*     (�Ō�̔z��v�f��NULL�Ń^�[�~�l�[�g)\n
*
* @param	PPANEL_RUN_GLOBAL	pprgGlobal		I:RUN���ʍ\����
* @param	_TCHAR				*pszPath		I:�Ǐo�v���W�F�N�g�ւ̃p�X �Ō��\�͊܂߂Ȃ�����
* @param	short				nNumber			I:�V�[�g��ʔԍ��i�t�@�C���ԍ�=0xFFF-nNumber�j
* @param	PAGE_FILE_HEAD		**ppPageHead	I/O:�Ǎ��񂾃w�b�_���ւ̃|�C���^���i�[����|�C���^
* @param	PANEL_DATA			***pppPanelData	I/O:�Ǎ��񂾓���\���̏��ւ̃|�C���^�z��ւ̃|�C���^���i�[����̈�̃|�C���^
* @param	int					nMode			I:Ver�`�F�b�N (0�F���{����A���̑��F���{�Ȃ�)
*
* @return	0     = ����I��\n
*			-1    = �w�肵����ʃt�@�C���͌�����Ȃ�\n
*			-2    = �w�肵����ʃt�@�C���̃I�[�v���ŃG���[\n
*			-10   = �������s�� (��ʃw�b�_)\n
*			-11   = �������s�� (PANEL_DATA�z��)\n
*			-20   = �t�@�C���Ǎ��ŃG���[ (��ʃw�b�_)\n
*			-30   = ID�G���[\n
*			-40   = VER�G���[\n
*			-100�`= ���i���ǂݍ��ݒ��ɃG���[\n
*
* @see		PNLLoadScreenData
* @todo 1. 2005.03.16 NSV7(NSJ�Ή�):�V�����ƭ���ʐؑւ��Ή�
* @todo 2. 2006.01.16 [NSV660] ��Ė���32���Ɋg��
* @todo 3. 2007.01.09 [NSV700] �t���b�J�@�\��P
*/
// ==========================================================================
long WINAPI PNLLoadMasterData(
						PPANEL_RUN_GLOBAL pprgGlobal,
						_TCHAR *pszPath,
						short nNumber,
						PAGE_FILE_HEAD **ppPageHead,
						PANEL_DATA ***pppPanelData,int nMode,
						int nAllPartsNum)
{
	short		i;
	long		lRet;
	long		lRetThis = 0;
	PAGE_FILE_HEAD	*pPageHead = NULL;
	PAGE_FILE_HEAD_OPTION *pPageHeadOpt = NULL;	// todo 3. 2007.01.09 Added by zzl
	PANEL_DATA		**ppPanelData = NULL;
	FILE		*file = NULL;
	size_t		ret;
	short		nTotalAct;

	//	FUKE	'98.10.10
    DWORD dwProjectID;                              //  �t�@�C��ID=0x08270943
    WORD wProjectVer;                               //  �t�@�C���o�[�W����
	ULONG ulHeaderSize;								//	�w�b�_�\���̃T�C�Y

	// Ver4 ̧�ق͏����؂Ɉꊇ�Ǎ��݂��Ă��珈������
	// ���̂���[file]�ϐ��͎��ۂ�̧�ق�ǂݍ�����؂��߲���ƂȂ�
	// todo 1. ���Ұ��ǉ�
	PANEL_USER_DLL pudData;
	pudData.setprgGlobal(pprgGlobal);
	pudData.setprwGlobal(NULL);
	
	
//printf("PNLLoadMasterData sSetSelect[%d],nNumber[%d]\n",pprgGlobal->getprojectdata()->sSetSelect,nNumber);
	
	/// todo 2. [NSV660] ��ēK�p���0�̏ꍇ�́A���32���Ȃ̂�4096(0x1000)�`4127(0x101F)
	if( pprgGlobal->getprojectdata()->sSetSelect <= 1 ) {
		/// Ver6.6�ȉ�:���0��4095(0xFFF)�`���9��4086(0xFF6)
		lRet = CheckSum_SaveMem( &pudData,(0xfff-nNumber), 
					pprgGlobal->getcheckpagestatusaddr((0xfff-nNumber)), (char **)&file );
	} else {
		/// Ver6.6�ȏ�:���0��4096(0x1000)�`���32��4127(0x101F)
		lRet = CheckSum_SaveMem( &pudData,(PAGE_EXTSHEET_MIN+nNumber), 
					pprgGlobal->getcheckpagestatusaddr((PAGE_EXTSHEET_MIN+nNumber)), (char **)&file );
	}
	if( lRet < 0 ){
		return( lRet );
	}

	// �t�@�C���w�b�_���Ǐo�� /////////////////////////////////////////////
	//	FUKE	'98.10.10
	//	�܂��A�t�@�C��ID�ǂ݂���
	ret = IPSSfread(&dwProjectID, sizeof(dwProjectID), 1, file);
	if (ret != 1) {
		lRetThis = -20;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	IPSSChgEndian32( (long *)&dwProjectID );
#endif /* CPU_BIGEND */
	// ID ������
	if (dwProjectID != PAGE_ID) {
		lRetThis = -30;
		goto EXIT;
	}

	//	���ɁA�t�@�C��Ver�ǂ݂���
	ret = IPSSfread(&wProjectVer, sizeof(wProjectVer), 1, file);
	if (ret != 1) {
		lRetThis = -20;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	IPSSChgEndian16( (short *)&wProjectVer );
#endif /* CPU_BIGEND */
	// Ver ������
	if ( nMode == 0 ){
		if (wProjectVer != PAGE_VER) {
			lRetThis = -40;
			goto EXIT;
		}
	}

	//	���ɁA�t�@�C���w�b�_�T�C�Y�ǂ݂���
	ret = IPSSfread(&ulHeaderSize, sizeof(ulHeaderSize), 1, file);
	if (ret != 1) {
		lRetThis = -20;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	IPSSChgEndian32( (long *)&ulHeaderSize );
#endif /* CPU_BIGEND */
	// ��ʃw�b�_�̈���l��
#ifdef SH_4
{
	char	*pPageHead_dmy;
	pPageHead_dmy = (char *)malloc(ulHeaderSize);
	pPageHead = (PAGE_FILE_HEAD	*)malloc(sizeof(PAGE_FILE_HEAD));
	if ( pPageHead_dmy == NULL || pPageHead == NULL ) {
		lRetThis = -10;
		goto EXIT;
	}
	//	�t�@�C���̐擪��
	fseek(file, 0, FILE_BEGIN);
	// ��ʃw�b�_��ǂݍ���
	ret = IPSSfread(pPageHead_dmy, ulHeaderSize, 1, file);
	cpy_PAGE_FILE_HEAD( (void *)pPageHead, (void *)pPageHead_dmy );
	free( pPageHead_dmy );
}
#else
	pPageHead = (PAGE_FILE_HEAD*)malloc(ulHeaderSize);
	if (pPageHead == NULL) {
		lRetThis = -10;
		goto EXIT;
	}
	//	�t�@�C���̐擪��
	IPSSfseek(file, 0, FILE_BEGIN);

	// ��ʃw�b�_��ǂݍ���
	ret = IPSSfread(pPageHead, ulHeaderSize, 1, file);
#endif /* SH_4 */
	if (ret != 1) {
		lRetThis = -20;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	IPSSChgEndianPag( pPageHead );
#endif /* CPU_BIGEND */

	// Ver4 ���k���͓Ǎ��݃��[�h��ύX����
	if( pPageHead->nFilePack ){
		Set_Read_Mode( READ_MEM_COMP );
	}

	// todo 3. 2007.01.09 Added by zzl
	if (pPageHead->nOption == 1) {
#ifdef SH_4
{
		char *pPageHeadOpt_dmy = NULL;
		WORD stSize = 0;
		WORD wBuf;

		// �t�@�C���w�b�_�g�����Ǐo�� /////////////////////////////////////////////
		ret = IPSSfread(&wBuf, sizeof(wBuf), 1, file);
		if (ret != 1) {
			lRetThis = -20;
			goto EXIT;
		}
		stSize = wBuf;
#ifdef CPU_BIGEND
		IPSSChgEndian16( (short *)&stSize );
#endif /* CPU_BIGEND */

		pPageHeadOpt_dmy = (char*)malloc(stSize);
		pPageHeadOpt = (PAGE_FILE_HEAD_OPTION*)malloc(sizeof(PAGE_FILE_HEAD_OPTION));
		if (pPageHeadOpt_dmy == NULL) {
			lRetThis = -20;
			goto EXIT;
		}
		if (pPageHeadOpt == NULL) {
			free(pPageHeadOpt_dmy);
			pPageHeadOpt_dmy = NULL;
			lRetThis = -20;
			goto EXIT;
		}

		memcpy( pPageHeadOpt_dmy, &wBuf, sizeof( wBuf ) );
		ret = IPSSfread(&pPageHeadOpt_dmy[sizeof(WORD)], stSize - sizeof(WORD), 1, file);
		if (ret != 1) {
			free(pPageHeadOpt_dmy);
			free(pPageHeadOpt);
			pPageHeadOpt_dmy = NULL;
			pPageHeadOpt = NULL;
			lRetThis = -20;
			goto EXIT;
		}
		/// todo 4. [NSV810]NS15対応。イネーブルキー情報を展開する
		if( PNLGetNsdVersion((void *)pprgGlobal) < 0x0810 ){
			cpy_PAGE_FILE_HEAD_OPT((void*)pPageHeadOpt, (void*)pPageHeadOpt_dmy);
		} else {
			/// イネーブルキー分考慮する
			cpy_PAGE_FILE_HEAD_OPT_V810((void*)pPageHeadOpt, (void*)pPageHeadOpt_dmy);
		}
		free(pPageHeadOpt_dmy);
		pPageHeadOpt_dmy = NULL;
}
#endif
#ifdef CPU_BIGEND
		IPSSChgEndianPageOption(pPageHeadOpt);
#endif /* CPU_BIGEND */

}

	/* [NSV700] 2007.01.19 */
	/* �g�����̃|�C���^�Z�b�g */
	pPageHead->pOption = pPageHeadOpt;
	// ID ������
	if (pPageHead->dwPageID != PAGE_ID) {
		lRetThis = -30;
		goto EXIT;
	}


	// todo 5. 部品IDとZオーダーの情報を読み出す
	lRet = PNLLoadPageFileParts( pprgGlobal, file, pPageHead );
	if( lRet != 0 ){
		lRetThis = lRet;
		goto EXIT;
	}

	// PPANEL_DATAを獲得
	if( pPageHead->nTotalAct > 0 ){
		ppPanelData = (PANEL_DATA **)malloc(sizeof(PPANEL_DATA) * (pPageHead->nTotalAct + 1));
		if( ppPanelData == NULL ){
			lRetThis = -11;
			goto EXIT;
		}
		nTotalAct = pPageHead->nTotalAct;
		memset(ppPanelData, 0, sizeof(PPANEL_DATA) * (pPageHead->nTotalAct + 1));
	}

	TRACE0(("Master nTotalAct=%d\n", pPageHead->nTotalAct));

	// PANEL_DATA��ǂݍ��� (�e���i�ް��̓Ǐo��) ////////////////////////////
	for(i=0;i<pPageHead->nTotalAct;i++){
		lRet = PNLLoadPanelPartsData(file, &(ppPanelData[i]), pPageHead, pPageHead->wPageVer,pprgGlobal,NULL,NULL,0,0,0,1);
		if (lRet != 0) {
			lRetThis = -100 + lRet;
			goto EXIT;
		}
		// [Ver5.0̫�����P]SetFocusϸۑΉ�:��ď�ɂ�̫�����Ă��Ȃ�
		ppPanelData[i]->nMaster = 1;
		// todo 6. [APT15-021]シート上の部品操作ログを区別させるため、シートNoを部品で保持する。
		if( pprgGlobal->getprojectdata()->sSetSelect <= 1 ) {
			/// Ver6.6以下:ｼｰﾄ0→4095(0xFFF)～ｼｰﾄ9→4086(0xFF6)
			ppPanelData[i]->wSheetNo=(0xfff-nNumber);
		} else {
			/// Ver6.6以上:ｼｰﾄ0→4096(0x1000)～ｼｰﾄ32→4127(0x101F)
			ppPanelData[i]->wSheetNo=(PAGE_EXTSHEET_MIN+nNumber);
		}

		// todo 5. 描画インデックスを保持しておく
		if( ppPanelData[i]->pOverLapParts ){
			PPANEL_OVERLAP_PARTS_RUN pOver = ( PPANEL_OVERLAP_PARTS_RUN )ppPanelData[i]->pOverLapParts;
			pOver->nDispIndex = i + nAllPartsNum;
			pOver->nMaster = TRUE;
		}
	}
	
	// todo 5. 部品ID情報をZオーダー情報に変換する
	lRet = PNLConvertOverlapParts( pprgGlobal, pPageHead, ppPanelData, nAllPartsNum, TRUE );
	if( lRet != 0 ){
		lRetThis = lRet;
		goto EXIT;
	}
EXIT:
	// Ver4 ��؂Ɉꊇ�œǂݏo��������ް��A���ķ�ق̏ꍇ�̊֘A�ް����
	term_comp_fread();

	// ���������J��(���ʂ�NG�̏ꍇ)
	if (lRetThis != 0) {

		// [NSV700]�߰��ͯ�޵�߼�݊J��
		if( pPageHeadOpt != NULL ) {
			free(pPageHeadOpt);
		}
		// �߰��ͯ�މ��
		if (pPageHead != NULL) {
			free(pPageHead);
		}
		// ���iͯ�މ��
		if (ppPanelData != NULL) {
			PNLFreePanelDataArrayRun(ppPanelData,pprgGlobal,1);
			free(ppPanelData);
		}
	}

	// ���ʂ�Ԃ�(���ʂ�OK�̏ꍇ)
	if (lRetThis == 0) {
		ASSERT(ppPageHead != NULL);
		ASSERT(pppPanelData != NULL);
		*ppPageHead = pPageHead;
		*pppPanelData = ppPanelData;
		if (pPageHead->nOption == 1) {
			/// todo 3. 2007.01.15 Added by zzl
			(*ppPageHead)->pOption = pPageHeadOpt;
		}
	}
	return(lRetThis);
}
////////////////////////////////////////////////////////////////////
/// NS15 ���\���P �ȈՏ����֐��Q
/////////////////////////////////////////////////////////////////////////////
/**
* PNLLoadOverlapParts�̐����i���i�d�Ȃ���̓ǂݏo�������j\n
* ���i�d�Ȃ��񂪐ݒ肳��Ă���Ώ��̓Ǐo���s��
*
* @param FILE				*file		I:ファイルポインタ
* @param PAGE_FILE_HEAD		*pPageHead	I:ヘッダ情報へのポインタを格納するポインタ
* @param PPANEL_DATA		*ppInfo		I/O:読み込む部品の部品ヘッダ用ポインタ
*
* @return    0=正常終了 \n
*			-1=データ格納領域が異常 \n
*			-4=部品情報読出し中にエラー \n
*			-5=メモリ不足 (PANEL_DATA) \n
*
* @note		[NSV810]NS15開発　画面切換性能改善対応
*/
static long WINAPI PNLLoadOverlapParts(FILE *file, PAGE_FILE_HEAD *pPageHead, PPANEL_DATA pInfo )
{
	long	lRet=0;
	const	int nDataStart = 3 * sizeof( WORD );	// 重なり描画情報の始まる構造体上のバイト位置
	WORD	wStructSize=0;							// 重なり情報構造体のサイズ
	PPANEL_OVERLAP_PARTS_RUN	pOverLapRun=NULL;	// RUNに保存する領域
	PPANEL_OVERLAP_PARTS pOverLapParts = NULL;
	if( !pPageHead->pOption || !pInfo->nOverlap ) {
		/// 重なり情報設定されていないため処理せずに抜ける
		if( pInfo ){
			pInfo->pOverLapParts = NULL;
		}
		return 0;
	}
	/// 重なり情報格納サイズ情報読み出す
	if( IPSSfread( &wStructSize, sizeof( wStructSize ), 1, file ) != 1 ){
		return -4;
	}
#ifdef CPU_BIGEND
	IPSSChgEndian16( ( short* )&wStructSize );
#endif /* CPU_BIGEND */

	if(wStructSize==0){
		if( pInfo ){
			pInfo->pOverLapParts = NULL;
		}
		return 0;
	}

	// ファイル読み込み用のバッファと、実際に情報を格納する構造体の領域を確保する
	BYTE* pInfoTemp = ( BYTE* )calloc( wStructSize, sizeof( BYTE ) );
	if ( !pInfoTemp ) {
		lRet = -5;
		goto EXIT;
	}

	// WORD分進んだ先の重なり情報をファイルから読み出し
	if( IPSSfread( pInfoTemp + sizeof( wStructSize ), wStructSize - sizeof( wStructSize ), 1, file ) != 1 ){
		lRet = -4;
		goto EXIT;
	}
	memcpy( pInfoTemp, &wStructSize, sizeof( WORD ) );

#ifdef CPU_BIGEND
	IPSSChgEndianOverLapParts( ( void* )pInfoTemp );
#endif /* CPU_BIGEND */

	pOverLapRun = ( PPANEL_OVERLAP_PARTS_RUN )calloc( 1, sizeof( PANEL_OVERLAP_PARTS_RUN ));
	if ( pOverLapRun == NULL ) {
		lRet = -5;
		goto EXIT;
	}

	pOverLapParts = ( PPANEL_OVERLAP_PARTS )pInfoTemp;
//	printf("pOverLapParts[%p],pOverLapRun[%p],wOnOverlapNum[%d],wUnderOverlapNum[%d]\n",pOverLapParts,pOverLapRun,pOverLapParts->wOnOverlapNum,pOverLapParts->wUnderOverlapNum);

	// RUN用領域にデータをコピーする
	pOverLapRun->wOnOverlapNum = pOverLapParts->wOnOverlapNum;
	pOverLapRun->wUnderOverlapNum = pOverLapParts->wUnderOverlapNum;

	// 重なり描画情報をメモリに保持（画面終了時に破棄）
	pOverLapRun->pOverLap = pOverLapParts;

	// 重なり描画情報の部品IDが格納されている先頭ポインタをセットする
	// 詳細はNSファイル構造定義書を参照すること。
	if( pOverLapRun->wOnOverlapNum > 0){
		pOverLapRun->pOnOverlapArrayNo = ( WORD* )( (BYTE *)( pOverLapParts ) + nDataStart );
//		printf("PNLLoadOverlapParts pOnOverlapArrayNo[%p]=pOverLapParts[%p]+[%d]\n",pOverLapRun->pOnOverlapArrayNo,pOverLapParts,nDataStart);
	}else{
		pOverLapRun->pOnOverlapArrayNo = NULL;
	}
	if( pOverLapRun->wUnderOverlapNum > 0 ){
		pOverLapRun->pUnderOverlapArrayNo =
		( WORD *)( ( BYTE* )( pOverLapParts ) + ( nDataStart +( sizeof( WORD ) * pOverLapParts->wOnOverlapNum ) ) );
//		printf("PNLLoadOverlapParts pUnderOverlapArrayNo[%p]=pOverLapParts[%p]+[%d]+[%d]\n",pOverLapRun->pUnderOverlapArrayNo,pOverLapParts,nDataStart,( sizeof( WORD ) * pOverLapParts->wOnOverlapNum ) );
	}else{
		pOverLapRun->pUnderOverlapArrayNo = NULL;
	}

	pInfo->pOverLapParts = ( void* )pOverLapRun;

	// 表、グループは現状（2008年8月現在）重なり描画情報を保持しない
	if( pInfo->wType == ACT_TABLE ||
		pInfo->wType == ACT_TABLE_USER ||
		pInfo->wType == ACT_GROUP ){
		lRet = 0;
		goto EXIT;
	}

	return 0;

EXIT:
	/// 異常処理
	IPSS_MEM_FREE( pOverLapRun );
	IPSS_MEM_FREE( pInfoTemp );
	pInfo->pOverLapParts = NULL;
	return lRet;
}
// NS15 性能改善 簡易処理関数群 // 画面ファイルのデータから検索用キーを作成して返す
static inline ULONG GetOrderKey( PPAGE_FILE_PARTS_RUN pPageFileParts, int nZOrder )
{
	// Zオーダーも含めたキーを作成する
	PAGE_FILE_PARTS_RUN pTemp = {0};
	memcpy( &pTemp, pPageFileParts, sizeof( PAGE_FILE_PARTS_RUN ) );
	pTemp.nZOrder = nZOrder;

	// 検索用キー
	// 上位14ビット：Zオーダー 残りの2ビットがフレーム、表フラグ 下位16ビット：部品ID
	return ( ( pTemp.nZOrder << 18 ) | ( pTemp.nFrameParts << 17 ) | ( pTemp.nTableParts << 16 ) | ( pTemp.wPartsID ) );
}

/// 検索用のキーからZオーダーを取得して返す
static inline WORD GetZOrder( ULONG Key )
{
	// 上位14ビットがZオーダー
	return 	( Key & 0xFFFC0000 ) >> 18;
}
/// 表部品かどうか判定する
static inline BOOL GetTableParts( ULONG Key )
{
	return 	( Key & 0x00010000 ) >> 16;
}
/// フレーム部品かどうか判定する
static inline BOOL GetFrameParts( ULONG Key )
{
	return 	( Key & 0x00020000 ) >> 17;
}

/// qsortの比較関数
extern "C" int CompareFuncID( const void* FuncIDSrc, const void* FuncIDDst );
extern "C" int CompareFuncID( const void* FuncIDSrc, const void* FuncIDDst ){
	// 下位から18ビットをキーとする。下位16ビットに部品IDが格納されている
	// 17,18ビット目に表、フレームフラグが設定されている
	WORD Src = ( *(ULONG *)FuncIDSrc ) & 0x3ffff;
	WORD Dst = ( *(ULONG *)FuncIDDst ) & 0x3ffff;

	if( Src < Dst ){
		return -1;
	}else if( Src > Dst ){
		return 1;
	}else{
		return 0;
	}
}

/*
* todo [NSV810]NS15性能改善対応 部品が持つ重なり情報をZｵｰﾀﾞｰ順にｿｰﾄ
*/
extern "C" int CompareZOrder( const void* ZOrderSrc, const void* ZOrderDst );
extern "C" int CompareZOrder( const void* ZOrderSrc, const void* ZOrderDst )
{
	// 下位から18ビットをキーとする。下位16ビットに部品IDが格納されている
	// 17,18ビット目に表、フレームフラグが設定されている
	WORD Src = ( *(WORD*)ZOrderSrc );
	WORD Dst = ( *(WORD*)ZOrderDst );

	if( Src < Dst ){
		return -1;
	}else if( Src > Dst ){
		return 1;
	}else{
		return 0;
	}
}
/// MakeOverlapPartsInfoの引数用
typedef enum _CONVERT_TYPE{
	TYPE_OVER_TYPE = 0,
	TYPE_UNDER_TYPE,
}CONVERT_TYPE;

/// NS15 性能改善 簡易処理関数群
////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
/**
* CX-Designerによって作成された重なり描画情報をRUN用に変換する
* 部品IDをキーとしてZオーダーを取得し、部品の重なり描画情報にセットする。
* パラメータにより上、下の重なり描画情報を処理する。
*
* @param PPANEL_OVERLAP_PARTS_RUN	pOverlapParts		I/O:画面ファイルヘッダ情報
* @param  int						nZOrder				I:フレーム内の部品を除いた総部品数
* @param  int						nSheetPartsNum		I:シート部品の総数
* @param  ULONG*					OrderKeyTable		I:部品IDでソートされたZオーダーとの対応テーブル
* @param  int						nTotalAct			I:表、フレーム内の部品を除いた画面上の総部品数
* @param  CONVERT_TYPE				nConvType			I:	TYPE_OVER_TYPE：上の重なり情報<BR>
*															TYPE_UNDER_TYPE:下の重なり情報
*
* @return    0 =正常終了	<BR>
*			-1 =パラメータ異常	<BR>
*			-20=部品がテーブル上に見つからない	<BR>
*			-21=部品の描画インデックスの最大値を超えている	<BR>
*
* @note	1.	2008.10.01 [NSV810] NS15 性能改善対応 新規作成
*/
static long MakeOverlapPartsInfo( PPANEL_OVERLAP_PARTS_RUN pOverlapParts, int nZOrder, int nSheetPartsNum,
									ULONG* OrderKeyTable, int nTotalAct, CONVERT_TYPE nConvType  )
{
	if( !pOverlapParts || !OrderKeyTable ){
		return -1;
	}

	// 自部品より上の部品の部品ID→Zオーダー変換処理
	int nZOrderIndex = 0;
	int nOverlapNum = ( nConvType == TYPE_OVER_TYPE ) ? pOverlapParts->wOnOverlapNum : pOverlapParts->wUnderOverlapNum;
	PWORD nOverlapArrayNo = ( nConvType == TYPE_OVER_TYPE ) ? pOverlapParts->pOnOverlapArrayNo : pOverlapParts->pUnderOverlapArrayNo;

	// 無い場合はV810以前のデータではエラーではないので正常終了を返す
	if( !nOverlapArrayNo || nOverlapNum == 0 ){
		return 0;
	}

	for( int k = 0; k < nOverlapNum; k++ ){
		// ※※※※2008.08.04 M.Sato 現状nKeyはフレーム、表のフラグを考慮していないので注意※※※※
		ULONG nKey = nOverlapArrayNo[k];
		ULONG* Result = ( ULONG* )bsearch( &nKey, OrderKeyTable, nZOrder, sizeof( ULONG ), CompareFuncID );
		if( !Result ){
			return -20;
		}else{
			// 表内の部品の場合、RUN側で描画する場合には不要となるので描画インデックスは保持しない
			// ※※CX-Designerが今後の拡張を考え表内の部品情報を部品の重なり情報にセットしているため

			if( !GetTableParts( *Result ) ){
				// 部品総数を超えるインデックスが入った場合、部品情報配列のオーバーランを起こすのでエラー

				if( nTotalAct < ( GetZOrder( *Result ) + nSheetPartsNum ) ){
					return -21;
				}
				// 描画インデックス（Zオーダーをセット）
				nOverlapArrayNo[nZOrderIndex] = GetZOrder( *Result ) + nSheetPartsNum;
				nZOrderIndex++;

			}else{
				// 現状表内部品の場合重なり情報を変換しない
				continue;
			}
		}
	}

	// nZOrderIndexが表内の部品を除いた総部品数となる
	// 部品が持つ重なり情報は初期状態であり、最新のものではないため
	// もう一度Zｵｰﾀﾞｰ順にｿｰﾄし直す
	if( 0 < nZOrderIndex ){
		qsort( nOverlapArrayNo, nZOrderIndex, sizeof( WORD ), CompareZOrder );
	}

	// 取得したZオーダー情報をセットする
	if( nConvType == TYPE_OVER_TYPE ){
		pOverlapParts->wOnOverlapNum = nZOrderIndex;
	}else{
		pOverlapParts->wUnderOverlapNum = nZOrderIndex;
	}

	return 0;
}

/////////////////////////////////////////////////////////////////////////////
/**
* CX-Designerによって作成された重なり描画情報をRUN用に変換する
* CX-Dは重なり描画情報を部品IDで保持しているが、RUNではZオーダーで持つ必要がある。
* 部品IDのテーブル情報からZオーダーと部品IDのテーブルを作成し、そのテーブルから
* Zオーダーを取得しRUN用の重なり描画情報を作成する。
*
* @param PPANEL_RUN_GLOBAL*	pprgGlobal	I:RUN共通画面ヘッダ情報
* @param PAGE_FILE_HEAD*	pPageHead	I:画面ファイルヘッダ情報
* @param PPANEL_DATA		pInfo		I/O:読み込む部品の部品ヘッダ用ポインタ
* @param WORD				nSheetPartsNum	I:シートの部品総数
* @param BOOL				nMaster		I:シートかどうかのフラグ（ベース：FALSE シート：TRUE）
*
* @return    0 =正常終了
*			-1 =パラメータ異常
*			-10=メモリ不足
*			-20=部品がテーブル上に見つからない
*
* @note	1.	[NSV810] NS15 性能改善対応 新規作成
* @note	2.	現状表内部品については重なり描画情報は考慮しないが、今後の対応で考慮に入れて対応する。
*			ただしフレーム内部品については除外する（フレームは複数毎あるため）
*/
static long WINAPI PNLConvertOverlapParts( PPANEL_RUN_GLOBAL pprgGlobal, PPAGE_FILE_HEAD pPageHead,
										PPANEL_DATA* pInfo, WORD nSheetPartsNum, BOOL nMaster )
{

	// 引数チェック
	if( !pPageHead ){
		return -1;
	// V8未満の場合
	// またpInfoがNULLの場合、画面に部品が配置されていない場合があるのでエラーなしで返す
	}else if( !pPageHead->pOption || !pPageHead->pOptionRun ||
			( PNLGetNsdVersion( pprgGlobal ) < 0x810 ) || !pInfo  ){
		return 0;
	}

	static long nRet = 0;
	WORD OrderNum = pPageHead->pOption->wOrderNum;		// 画面の部品の総数

	if( OrderNum == 0 ){
		return 0;
	}

	ULONG* OrderKeyTable = ( ULONG* )calloc( OrderNum, sizeof( ULONG ) );
	if( !OrderKeyTable ){
		return -10;
	}
	// フレーム内部の部品を除く部品IDとZオーダーのテーブルを作成する
	int nZOrder = 0;		/// Zオーダーのカウント用
	int nTablePartsNum = 0;
	for( int i = 0; i < OrderNum; i++ ){
		// フレーム内部の部品はカウントしない（部品の重なり情報に入らない）
		if( pPageHead->pOptionRun->pPageFileParts[i].nFrameParts ){
			continue;
		}else{
			// 表部品の場合部品数をカウントしてRUN側の描画インデックスに合わせる
			if( pPageHead->pOptionRun->pPageFileParts[i].nTableParts ){
				nTablePartsNum++;
			}
			// iが配列番号となり、nZOrderがZオーダーとなる。
			// 上位14ビットにZオーダーを格納し、下位16ビットに部品IDを格納し、検索用のテーブルを作成する
			OrderKeyTable[nZOrder] = GetOrderKey( &pPageHead->pOptionRun->pPageFileParts[i], nZOrder - nTablePartsNum );
			nZOrder++;
		}
	}

	// 部品ID(下位18ビット)で作成したテーブルをソートしておく
	qsort( OrderKeyTable, nZOrder, sizeof( ULONG ), CompareFuncID );

	// 対象のZオーダー位置を検索し、重なり描画情報をセット
	for( int j = 0; j < pPageHead->nTotalAct; j++ ){
		// 画面の重なり描画情報
		// ベース画面の部品情報はシートの部品情報の後に格納されるため
		PPANEL_OVERLAP_PARTS_RUN pOverlapParts = NULL;
		if( nMaster ){
			pOverlapParts = ( PPANEL_OVERLAP_PARTS_RUN )( pInfo[j]->pOverLapParts );
		}else{
			pOverlapParts = ( PPANEL_OVERLAP_PARTS_RUN )( pInfo[j + nSheetPartsNum]->pOverLapParts );
		}
		if( !pOverlapParts ){
			continue;
		}

		// 自部品より上の部品の部品ID→Zオーダー変換処理
		nRet = MakeOverlapPartsInfo( pOverlapParts, nZOrder, nSheetPartsNum, OrderKeyTable,
									pPageHead->nTotalAct + nSheetPartsNum, TYPE_OVER_TYPE );
		if( nRet != 0 ){
			goto END_CONVERT_OVERLAP;
		}

		// 自部品より下の部品の部品ID→Zオーダー変換処理
		nRet = MakeOverlapPartsInfo( pOverlapParts, nZOrder, nSheetPartsNum, OrderKeyTable,
									pPageHead->nTotalAct + nSheetPartsNum, TYPE_UNDER_TYPE );
		if( nRet != 0 ){
			goto END_CONVERT_OVERLAP;
		}
	}

END_CONVERT_OVERLAP:
	IPSS_MEM_FREE( OrderKeyTable );
	return nRet;
}

//
// ���k���ꂽ���i�ް�̧�ق��𓀂���
//
/////////////////////////////////////////////////////////////////////////////
/**
* 部品IDとZオーダーの情報を画面ファイルからロードして、
* 画面情報にセットする。（アロケートしたメモリをセットします）
* 解放はPNLFreePanelDataArrayRunにて行う
*
* @param PPANEL_RUN_GLOBAL	pprgGlobal	I:RUN共通外部変数へのポインタ
* @param FILE*				file		I:読み込む部品の部品ヘッダ用ポインタ
* @param PAGE_FILE_HEAD*	pPageHead	I/O:画面ファイルヘッダ情報
*
* @return    0 =正常終了
*			-10=メモリ不足
*			-20=部品がテーブル上に見つからない
*
* @note		[NSV810] NS15 性能改善対応 新規作成
*/
static long PNLLoadPageFileParts( PPANEL_RUN_GLOBAL pprgGlobal, FILE* file, PAGE_FILE_HEAD *pPageHead )
{
	static long nRet	= 0;
	int nReadNum		= 0;
	WORD wOrderNum = 0;
	PPAGE_FILE_HEAD_OPTION_RUN pOptionR = NULL;
 	PPAGE_FILE_PARTS_RUN pPageFileParts = NULL;

	// 引数チェック
	if( !pPageHead || !file ){
		return -1;
	// V810未満のプロジェクトの場合処理しない
	}else if( !pPageHead->pOption || ( PNLGetNsdVersion( pprgGlobal ) < 0x810 ) ){
		nRet = 0;
		goto PAGE_FILE_PARTS_READ_ERROR;
	}

	wOrderNum = pPageHead->pOption->wOrderNum;

	// 情報がない場合は読み込まない
	if( wOrderNum <= 0 ){
		nRet = 0;
		goto PAGE_FILE_PARTS_READ_ERROR;
	}

	pOptionR		= ( PPAGE_FILE_HEAD_OPTION_RUN )calloc( 1, sizeof( PAGE_FILE_HEAD_OPTION_RUN ) );
 	pPageFileParts	= ( PPAGE_FILE_PARTS_RUN )calloc( wOrderNum, sizeof( PAGE_FILE_PARTS_RUN ) );
	if( !pPageFileParts || !pOptionR ){
		nRet = -10;
		goto PAGE_FILE_PARTS_READ_ERROR;
	}

	// 画面に設定してある部品数分読み出す
	for( int i = 0; i < wOrderNum; i++ ){
		nReadNum = IPSSfread( &pPageFileParts[i], sizeof( PAGE_FILE_PARTS ), 1, file );
		if( nReadNum <= 0 ){
			nRet = -20;
			goto PAGE_FILE_PARTS_READ_ERROR;
		}
	}

#ifdef CPU_BIGEND
	IPSSChgEndianPageFileParts( ( void* )pPageFileParts, wOrderNum );
#endif

	// 画面情報に取得した情報をセット
	pPageHead->pOptionRun = pOptionR;
	memcpy( pPageHead->pOptionRun, pPageHead->pOption, sizeof( PAGE_FILE_HEAD_OPTION ) );
	pPageHead->pOptionRun->pPageFileParts = pPageFileParts;

	return 0;

PAGE_FILE_PARTS_READ_ERROR:
	IPSS_MEM_FREE( pPageFileParts );
	if( pPageHead->pOptionRun ){
		pPageHead->pOptionRun->pPageFileParts = NULL;
	}
	IPSS_MEM_FREE( pOptionR );
	pPageHead->pOptionRun = NULL;

	return nRet;
}

static long DeCompress( long lSize, FILE *fpRead, FILE *fpWrite )
{
	short nFlag, nDataSize, j, nDataTemp;
	BYTE bTemp, bData, bDataSize, i;
	long l;

	nFlag = -1;


	if( lSize == -1 ) lSize = 0x7FFFFFFF;
	for( l = 0; l < lSize; l++ ){
		if( fread( &bTemp, sizeof(BYTE), 1, fpRead ) == 0 ) break;
		if( nFlag == -1 ){
			bData = bTemp;
			nFlag = 0;
			fwrite( &bTemp, sizeof(BYTE), 1, fpWrite );
		}else if( nFlag == 0 ){
			if( bData == bTemp ){
				fwrite( &bTemp, sizeof(BYTE), 1, fpWrite );
				bDataSize = 0;
				nDataSize = 0;
				if( fread( &bDataSize, sizeof(BYTE), 1, fpRead ) != 0 ){
					l++;
					if( bDataSize < 128 ){
						for( i = 0; i < bDataSize; i++ ){
							fwrite( &bTemp, sizeof(BYTE), 1, fpWrite );
						}
					}else{
						fseek( fpRead, -1, SEEK_CUR );
						if( fread( &nDataSize, sizeof(short), 1, fpRead ) != 0 ){
							l++;
#ifdef CPU_BIGEND
							IPSSChgEndian16( &nDataSize );
#endif
							nDataTemp = (nDataSize << 8) & 0xFF00 ;
							nDataSize = (nDataSize >> 8) & 0x00FF;
							nDataSize |= nDataTemp;
							nDataSize *= -1;
							for( j = 0; j < nDataSize; j++ ){
									fwrite( &bTemp, sizeof(BYTE), 1, fpWrite );
							}
						}
/* 2001.4.13 add by S.Nakata : 同一ﾋﾞｯﾄﾊﾟﾀｰﾝ32767個連続の場合の圧縮処理との整合性不具合対応(S) */
						nFlag=-1;
/* 2001.4.13 add by S.Nakata : 同一ﾋﾞｯﾄﾊﾟﾀｰﾝ32767個連続の場合の圧縮処理との整合性不具合対応(E) */
					}
				}else
					break;
			}else{
				bData = bTemp;
				nFlag = 0;
				fwrite( &bTemp, sizeof(BYTE), 1, fpWrite );
			}
		}
	}
	return 0;
}

// ==========================================================================
/**
* PNLLoadScreenData(画面データ読込み処理) \n
* ・Ver4以降、メモリ一括読込みとするため本関数はNS専用とする\n
*   指定画面番号の画面データを読み込む\n
*   画面にシートが設定されている場合はシート画面も読み込む\n
*   1.pszPathで示したフォルダにある画面番号nNumberの画面ファイルをロードします。\n
*   2.PAGE_FILE_HEAD構造体領域は本関数内で獲得され、獲得したメモリのポインタが\n
*     ppPageHeadに返されます。  \n
*   3.PANEL_DATA構造体ポインタ配列領域は本関数内で獲得され、獲得したメモリのポインタが\n
*     pppPanelDataに返されます。  \n
*   4.ppPanelDataに返されるPANEL_DATA構造体ポインタ配列領域の配列数は、ppPageHeadに返される\n
*     PAGE_FILE_HEAD構造体のメンバーnTotalAct+1分確保され、nTotalAct分読み込みます。\n
*     (最後の配列要素はNULLでターミネート)\n
*
* @param	PPANEL_RUN_GLOBAL	pprgGlobal		I:RUN共通構造体
* @param	_TCHAR				*pszPath		I:読出プロジェクトへのパス 最後に\は含めないこと
* @param	short				nNumber			I:画面ファイル番号
* @param	PAGE_FILE_HEAD		**ppPageHead	I/O:読込んだヘッダ情報へのポインタを格納するポインタ
* @param	PANEL_DATA			***pppPanelData	I/O:読込んだ動画構造体情報へのポインタ配列へのポインタを格納する領域のポインタ
* @param	int					nMode			I:Verチェック (0：実施あり、その他：実施なし)
* @param	int					nOnlyHead		I:ﾍｯﾀﾞのみ読出し (0：部品含めてすべて、1：画面HEADのみ)
*
* @return	0     = 正常終了\n
*			-1    = 指定した画面ファイルは見つからない\n
*			-2    = 指定した画面ファイルのオープンでエラー\n
*			-10   = メモリ不足 (画面ヘッダ)\n
*			-11   = メモリ不足 (PANEL_DATA配列)\n
*			-20   = ファイル読込でエラー (画面ヘッダ)\n
*			-30   = IDエラー\n
*			-40   = VERエラー\n
*			-100～= 部品情報読み込み中にエラー\n
*
* @see		PNLSelectPage
* @todo 1. 2004.04.28[NSV6]:定期ﾏｸﾛ発行機能用にｼｰﾄにﾃﾞﾊﾞｲｽﾗｲﾌﾞﾗﾘが設定されている場合\n
*          設定ﾌﾗｸﾞを画面に反映しておく
* @todo 2. 2005.03.16 [NSV650] (NSJ対応):新ｼｽﾃﾑﾒﾆｭｰ画面切替え対応
* @todo 3. 2006.01.16 [NSV660] ｼｰﾄ枚数32枚に拡張
* @todo 3. 2007.01.09 [NSV700] フリッカ機能改善
* @todo 4. 2007.04.24 [NSV663] APT06-084 ｼｰﾄ枚数32枚対応不具合修正
*/
// ==========================================================================
long WINAPI PNLLoadScreenData(
						PPANEL_RUN_GLOBAL pprgGlobal,
						_TCHAR *pszPath,
						short nNumber,
						PAGE_FILE_HEAD **ppPageHead,
						PANEL_DATA ***pppPanelData,
						int nMode,
						int nOnlyHead)
{
	int 		i,j;
	long		lRet;
	long		lRetThis = 0;
	// T.Sota	背景描画処理実行 '99/08/03
	AGSWINDOW_SYS *agsGS = NULL;
	PAGE_FILE_HEAD	*pPageHead = NULL;
	PAGE_FILE_HEAD_OPTION *pPageHeadOpt = NULL;	// todo 3. 2007.01.09 Added by zzl
	PANEL_DATA		**ppPanelData = NULL;
	PAGE_FILE_HEAD	*pMasterPageHead[EXTSHEET_COUNT];		// todo 3.
	PANEL_DATA		**ppMasterPanelData[EXTSHEET_COUNT];	// todo 3.
	FILE		*file = NULL;
	size_t		ret;
	short		nTotalAct;
	PANEL_USER_DLL pudData;
	int nBit,nActSize,nHead;
	int cPnlDatDmy1 = 0;
	// Macro data�̓ǂݏo��
	BOOL bCheck;
	ULONG ulByteSize;
	char *pMem=NULL;
	//KIMURA 2000/07/26 �}�N���p���������J��� start
	int cnt_alloc = 0;
	//KIMURA 2000/07/26 �}�N���p���������J��� end

	pudData.setprgGlobal(pprgGlobal);
	pudData.setprwGlobal(NULL);

	//	FUKE	'98.10.10
    DWORD dwProjectID;                              //  ファイルID=0x08270943
    WORD wProjectVer;                               //  ファイルバージョン
	ULONG ulHeaderSize;								//	ヘッダ構造体サイズ
	//[NSV820] パスワードキーボード改善
	if ( SYS_KEY_FULL_PASSWORD == nNumber ){
		//もし、パスワードキーボードにユーザ画面を使用する設定になっていれば、ここで画面データ番号を挿げ替える
		if ( SYS_KEY_FULL_PASSWORD != pprgGlobal->getnPageNum_PWD_POP() ){
			nNumber = pprgGlobal->getnPageNum_PWD_POP();
			TRACE2(("PWD_POP#%d as #%d\n", nNumber, SYS_KEY_FULL_PASSWORD));

			// [NSV820] FB87：非POPUP画面はエラーにする
			if ( 0 >= PNLIsPopupPage(pprgGlobal->getprojectdata(), nNumber) ){
				// POPUP画面でない場合
				return -2;	//ファイル読出エラー扱い
			}
		}
	}
	// Ver4 ﾌｧｲﾙは常にﾒﾓﾘに一括読込みしてから処理する
	// このため[file]変数は実際はﾌｧｲﾙを読み込んだﾒﾓﾘのﾎﾟｲﾝﾀとなる 
	// todo 2. ﾊﾟﾗﾒｰﾀ追加
	lRet = CheckSum_SaveMem( &pudData,nNumber, pprgGlobal->getcheckpagestatusaddr(nNumber), (char **)&file );
	if( lRet < 0 ){
		return( lRet );
	}

	// ファイルヘッダ情報読出し /////////////////////////////////////////////
	//	FUKE	'98.10.10
	//	まず、ファイルID読みだし
	ret = IPSSfread(&dwProjectID, sizeof(dwProjectID), 1, file);
	if (ret != 1) {
		lRetThis = -20;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	IPSSChgEndian32( (long *)&dwProjectID );
#endif /* CPU_BIGEND */
	// ID を検査
	if (dwProjectID != PAGE_ID) {
		lRetThis = -30;
		goto EXIT;
	}

	//	次に、ファイルVer読みだし
	ret = IPSSfread(&wProjectVer, sizeof(wProjectVer), 1, file);
	if (ret != 1) {
		lRetThis = -20;
		goto EXIT;
	}

#ifdef CPU_BIGEND
	IPSSChgEndian16( (short *)&wProjectVer );
#endif /* CPU_BIGEND */
	// Ver を検査
	if ( nMode == 0 ){
		if (wProjectVer != PAGE_VER) {
			lRetThis = -40;
			goto EXIT;
		}
	}

	//	次に、ファイルヘッダサイズ読みだし
	ret = IPSSfread(&ulHeaderSize, sizeof(ulHeaderSize), 1, file);
	if (ret != 1) {
		lRetThis = -20;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	IPSSChgEndian32( (long *)&ulHeaderSize );
#endif /* CPU_BIGEND */
	// 画面ヘッダ領域を獲得
	TRACE19((":PNLLoadScreenData_SIZECHECK:ulHeaderSize=%d, sizeof(PAGE_FILE_HEAD)=%d\n" , ulHeaderSize, sizeof(PAGE_FILE_HEAD)));
#ifdef SH_4
{
	char	*pPageHead_dmy;
	pPageHead_dmy = (char *)malloc(ulHeaderSize);
	pPageHead = (PAGE_FILE_HEAD	*)malloc(sizeof(PAGE_FILE_HEAD));
	if ( pPageHead_dmy == NULL || pPageHead == NULL ) {
//KIMURA 2000/07/26 pProjHead_dmy��Free���� start
		//作業用なので必ず開放
		if (pPageHead_dmy != NULL) {
			free( pPageHead_dmy );
			pPageHead_dmy = NULL;
		}
//KIMURA 2000/07/26 pProjHead_dmy��Free���� end
		lRetThis = -10;
		goto EXIT;
	}
	memset(pPageHead_dmy,0,ulHeaderSize);
	memset(pPageHead,0,sizeof(PAGE_FILE_HEAD));
	//	ファイルの先頭へ
	fseek(file, 0, FILE_BEGIN);
	// 画面ヘッダを読み込み
	//���Ԍv��aruga
	GetMilliSec("before IPSSfread");
	ret = IPSSfread(pPageHead_dmy, ulHeaderSize, 1, file);
	//���Ԍv��aruga
	GetMilliSec("after IPSSfread");
	cpy_PAGE_FILE_HEAD( (void *)pPageHead, (void *)pPageHead_dmy );
	free( pPageHead_dmy );
	pPageHead_dmy = NULL;
}
#else

//#ifndef _LINUX
	pPageHead = (PAGE_FILE_HEAD*)malloc( ulHeaderSize );
//#else
	//pPageHead = (PAGE_FILE_HEAD*)malloc( max(ulHeaderSize,sizeof(PAGE_FILE_HEAD)) );
//#endif //_LINUX

	if (pPageHead == NULL) {
		lRetThis = -10;
		goto EXIT;
	}
//#ifndef _LINUX
	memset(pPageHead,0,ulHeaderSize);
//#else
	//memset(pPageHead,0,max(ulHeaderSize,sizeof(PAGE_FILE_HEAD)));
//#endif //_LINUX

	ファイルの先頭へ
	IPSSfseek(file, 0, FILE_BEGIN);

	// 画面ヘッダを読み込み
	ret = IPSSfread(pPageHead, ulHeaderSize, 1, file);
#endif /* SH_4 */
	if (ret != 1) {
		lRetThis = -20;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	IPSSChgEndianPag( pPageHead );
#endif /* CPU_BIGEND */

	// Ver4 圧縮時は読込みモードを変更する
	if( pPageHead->nFilePack ){
		Set_Read_Mode( READ_MEM_COMP );
	}

	// todo 3. 2007.01.09 Added by zzl
	if (pPageHead->nOption == 1)
	{
#ifdef SH_4

		char *pPageHeadOpt_dmy = NULL;
		WORD stSize = 20;
		WORD wBuf;

		// ファイルヘッダ拡張情報読出し /////////////////////////////////////////////
		ret = IPSSfread(&wBuf, sizeof(wBuf), 1, file);
		if (ret != 1) {
			lRetThis = -20;
			goto EXIT;
		}
		stSize = wBuf;
#ifdef CPU_BIGEND
		IPSSChgEndian16( (short *)&stSize );
#endif /* CPU_BIGEND */		

		pPageHeadOpt_dmy = (char*)malloc(stSize);
		pPageHeadOpt = (PAGE_FILE_HEAD_OPTION*)malloc(sizeof(PAGE_FILE_HEAD_OPTION));
		if (pPageHeadOpt_dmy == NULL) {
			lRetThis = -20;
			goto EXIT;
		}
		if (pPageHeadOpt == NULL) {
			free(pPageHeadOpt_dmy);
			pPageHeadOpt_dmy = NULL;
			lRetThis = -20;
			goto EXIT;
		}

		memcpy( pPageHeadOpt_dmy, &wBuf, sizeof( wBuf ) );		
		ret = IPSSfread(&pPageHeadOpt_dmy[sizeof(WORD)], stSize - sizeof(WORD), 1, file);
		if (ret != 1) {
			free(pPageHeadOpt_dmy);
			free(pPageHeadOpt);
			pPageHeadOpt_dmy = NULL;
			pPageHeadOpt = NULL;
			lRetThis = -20;
			goto EXIT;
		}
		/// todo 5. [NSV810]NS15対応。イネーブルキー情報を展開する
		if( PNLGetNsdVersion((void *)pprgGlobal) < 0x0810 ){
			cpy_PAGE_FILE_HEAD_OPT((void*)pPageHeadOpt, (void*)pPageHeadOpt_dmy);
		} else {
			/// ファンクションキー分考慮する
			cpy_PAGE_FILE_HEAD_OPT_V810((void*)pPageHeadOpt, (void*)pPageHeadOpt_dmy);
		}
		free(pPageHeadOpt_dmy);
		pPageHeadOpt_dmy = NULL;

#endif // SH_4
#ifdef CPU_BIGEND
	IPSSChgEndianPageOption(pPageHeadOpt);
#endif /* CPU_BIGEND */
}

	/* [NSV700] 2007.01.19 */
	/* 拡張情報のポインタセット */
	pPageHead->pOption = pPageHeadOpt;

	/* 2007.03.28 */
	if( nOnlyHead ){
		*ppPageHead = pPageHead;
		term_comp_fread();
		return 0;
	}

	// ID を検査
	if (pPageHead->dwPageID != PAGE_ID) {
		lRetThis = -30;
		goto EXIT;
	}

// K.Onishi 95�Ή� >>
#ifndef _UNICODE
	TCHAR szBuf[STRING_MAX];
	// �R�����g
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pPageHead->szComment,
							-1, szBuf, STRING_MAX, NULL, NULL);
	_tcscpy( pPageHead->szComment, szBuf );
	// �w�i�`��t�@�C����
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pPageHead->szDwgName,
							-1, szBuf, STRING_MAX, NULL, NULL);
	_tcscpy( pPageHead->szDwgName, szBuf );

#endif
// << K.Onishi 95�Ή�

	lRet = PNLLoadPageFileParts( pprgGlobal, file, pPageHead );
	if( lRet != 0 ){
		lRetThis = lRet;
		goto EXIT;
	}

	// Macro dataの読み出し

	TRACE19((" pPageHead:-----\n"));
	TRACE19((" pPageHead->nDummy1=%d\n", pPageHead->nDummy1));
	TRACE19((" pPageHead->sDummy2[0]/[20]=%d,%d\n", pPageHead->sDummy2[0],pPageHead->sDummy2[20]));
	TRACE19((" pPageHead->xxx=%d\n", pPageHead->xxx));
	TRACE19((" pPageHead->yyy=%d\n", pPageHead->yyy));
	TRACE19((" pPageHead->nDispType=%d\n", pPageHead->nDispType));
	TRACE19((" pPageHead->nMasterEnable=%d\n", pPageHead->nMasterEnable));
	TRACE19((" pPageHead->nWinSizeXmin=%d\n", pPageHead->nWinSizeXmin));
	TRACE19((" pPageHead->nWinSizeYmin=%d\n", pPageHead->nWinSizeYmin));
	TRACE19((" pPageHead->nWinSizeXmax=%d\n", pPageHead->nWinSizeXmax));
	TRACE19((" pPageHead->nWinSizeYmax=%d\n", pPageHead->nWinSizeYmax));
	TRACE19((" pPageHead->nWinType=%d\n", pPageHead->nWinType));
	TRACE19((" pPageHead->nZoom=%d\n", pPageHead->nZoom));
	TRACE19((" pPageHead->bDummy[0]/[1]=%d,%d\n", pPageHead->bDummy[0],pPageHead->bDummy[1]));
	TRACE19((" pPageHead->dMacro.dummy[0]/[1]/[2]=%d,%d,%d\n", pPageHead->dMacro.dummy[0],pPageHead->dMacro.dummy[1],pPageHead->dMacro.dummy[2]));
	TRACE19((" pPageHead->dMacro.data[0][0]~[1].ulByteSize=%d,%d\n", pPageHead->dMacro.data[0][0].ulByteSize,pPageHead->dMacro.data[0][1].ulByteSize));
	TRACE19((" pPageHead->dMacro.data[1][0]~[1].ulByteSize=%d,%d\n", pPageHead->dMacro.data[1][0].ulByteSize,pPageHead->dMacro.data[1][1].ulByteSize));
	TRACE19((" pPageHead->dMacro.data[2][0]~[1].ulByteSize=%d,%d\n", pPageHead->dMacro.data[2][0].ulByteSize,pPageHead->dMacro.data[2][1].ulByteSize));
	TRACE19((" pPageHead->dMacro.data[3][0]~[1].ulByteSize=%d,%d\n", pPageHead->dMacro.data[3][0].ulByteSize,pPageHead->dMacro.data[3][1].ulByteSize));
	TRACE19((" sizeof(TCHAR)=%d\n", sizeof(TCHAR)));
	TRACE19((" -------\n"));

	// Macro dataの読み出し
	for(i=0;i<3;i++){
		switch(i){
		case 0:
			bCheck = pPageHead->dMacro.nLoad;
			break;
		case 1:
			bCheck = pPageHead->dMacro.nUnLoad;
			break;
		case 2:
			bCheck = pPageHead->dMacro.nCyclic;
			break;
		}
		for(j=0;j<2;j++){
			ulByteSize = pPageHead->dMacro.data[i][j].ulByteSize;
			if(ulByteSize > 0){
				pMem = (char *)malloc(ulByteSize);
				if(pMem == NULL){
					lRetThis = -12;
					goto EXIT;
				}
				ret = fread(pMem, ulByteSize, 1, file);
				if (ret != 1) {
					lRetThis = -21;
					goto EXIT;
				}
				if(j==0 || !bCheck){	/* text data と Checkされていないデータは開放 */
					free(pMem);
					pMem = NULL;
				}
#ifdef CPU_BIGEND
				if(pMem != NULL){
  					chg_MACRO_OBJ( ulByteSize, pMem );
				}
#endif
				pPageHead->dMacro.data[i][j].pBuf = pMem;
//KIMURA 2000/07/26 �}�N���p���������J��� start
				pMem = NULL;
//KIMURA 2000/07/26 �}�N���p���������J��� end
			} else {
				pPageHead->dMacro.data[i][j].pBuf = NULL;
			}
//KIMURA 2000/07/26 �}�N���p���������J��� start
			cnt_alloc++;
//KIMURA 2000/07/26 �}�N���p���������J��� end
		}
	}	
	// [NSV6.02] No6313不具合対応(2004.07.14) NSD設定デフォルト値=4→5に変更に合わせて対応する(IPSSDoCyclicMacroStartから場所移動)
	if( !pPageHead->nMonitorCycle ) {		// 0の時はﾃﾞﾌｫﾙﾄ5にする
		pPageHead->nMonitorCycle = 5;
	}
	if( pprgGlobal->getmessagevalid() == 1 && pprgGlobal->getrunwindow() != NULL ){
		pprgGlobal->getrunwindow()->setpfgpage(pPageHead);
		pprgGlobal->getrunwindow()->setpfhOptpage(pPageHeadOpt);	// Added by zzl 2007/01/09
		PNLDispBak(pprgGlobal->getrunwindow()->getwnd(), agsGS, NULL,
									pprgGlobal->getrunwindow(), NULL);
		/* 正常終了したら改めて設定されるのでクリアしておく 2000.12.13 */
		pprgGlobal->getrunwindow()->setpfgpage(NULL);
		/// todo 3. 2007.01.09 Added by zzl
		pprgGlobal->getrunwindow()->setpfhOptpage(NULL);
	}

	nActSize = 0;

	// @todo 4. 2007.02.27 [NSV700] 文字列／画像テーブルオープン
	if( PNLGetNsdVersion((void *)pprgGlobal) >= 0x0700 ){	
		if( pPageHeadOpt && pPageHeadOpt->nContents ) {
			if (IPSSOpenContents(&pudData, PANEL_CONTENTS_SCREEN, nNumber) == -1) {
				lRetThis = -2;
				goto EXIT;
			}
		}
	}
	
	// ｼｰﾄﾃﾞｰﾀの読み出し ////////////////////////////////////////////////////
	/// todo 3. [NSV660] Ver6.6以前と以降でｼｰﾄ最大数を変える
	short nSheet_max;
	/// todo 1. [NSV660] Ver660以降は、以下のﾌﾗｸﾞ使用しない
	if( PNLGetNsdVersion((void *)pprgGlobal) < 0x0660 ){	// 2006.04.18 NSJ初期化漏れ対策
		pPageHead->nSheetOption=0;
		// 2007.08.03 V660以下はシートは10枚なのでそれ以外のビットは全て0としておく
		pPageHead->nMasterEnable &= 0x3FF;
	}
	/// todo 4. [NSV663] 常にシート３２枚分調べるように変更
	nSheet_max = MAX_SHEET_NO;			// 最大ｼｰﾄ数32枚

	//[NSV820] パスワードキーボード改善: パスワード用ユーザキーボードではシート適用しない
//	if ( SYS_KEY_FULL_PASSWORD != pprgGlobal->getnPageNum_PWD_POP() ){
//		pPageHead->ulSheetAplly  = 0;
//		pPageHead->nMasterEnable = 0;
//	}
	for(i=0,nBit=1;i<nSheet_max;i++,nBit<<=1){
		pMasterPageHead[i]=NULL;
		/// todo 3. [NSV660] Ver6.6以前と以降でｼｰﾄ適用情報の有無を確認することをかえる
//printf("PNLLoadScreenData nSheetOption[%d],Sheet[%d],nMasterEnable[0x%X],ulSheetAplly[0x%X],nBit[0x%X]\n",pPageHead->nSheetOption,i,pPageHead->nMasterEnable,pPageHead->ulSheetAplly,nBit);
		if( ( !pPageHead->nSheetOption && ( pPageHead->nMasterEnable & nBit ) ) ||
		   ( pPageHead->nSheetOption && (pPageHead->ulSheetAplly & nBit)) ){		// master 有効
			if( pprgGlobal->getsheetinfo() & nBit ){
				pMasterPageHead[i] = pprgGlobal->getpagefilehead(i);
				ppMasterPanelData[i] = pprgGlobal->getpaneldata(i);
				pprgGlobal->setsheetparts(i, nActSize + 1);
				nActSize += pMasterPageHead[i]->nTotalAct;
			}else{
//printf("PNLLoadScreenData getsheetinfo[0x%X],nBit[0x%X] OFF\n",pprgGlobal->getsheetinfo(),nBit);
				lRet = PNLLoadMasterData( pprgGlobal,
							pprgGlobal->getprojectdatapath(),
							(short)i,
							&pMasterPageHead[i],
							&ppMasterPanelData[i], 0, nActSize);
				if(lRet==0) {	// read OK
					pprgGlobal->setsheetparts(i, nActSize + 1);
					nActSize += pMasterPageHead[i]->nTotalAct;

					// @todo. 2007.05.10 [NSV700] シート用拡張オプション保持
					if( pMasterPageHead[i]->pOption ) {
						pprgGlobal->setpagefileheadOption(i, pMasterPageHead[i]->pOption );
					}else{
						pprgGlobal->setpagefileheadOption(i, NULL );
					}
					// @todo 5. [NSV810] RUN用シート用拡張オプション保持
					if( pMasterPageHead[i]->pOptionRun ) {
						pprgGlobal->setsheetpagefileparts( i, pMasterPageHead[i]->pOptionRun );
					}else{
						pprgGlobal->setsheetpagefileparts( i, NULL );
					}

					if( PNLGetNsdVersion((void *)pprgGlobal) >= 0x0700 ){	
						// @todo 4. 2007.02.27 [NSV700] 文字列／画像テーブルオープン
						if( pMasterPageHead[i]->pOption && pMasterPageHead[i]->pOption->nContents ) {
							IPSSOpenContents(&pudData, PANEL_CONTENTS_SCREEN, PAGE_EXTSHEET_MIN+i);
						}
					}
				/*KIMURA 2000/10/27 �������c�� ���傫���t�@�C���͓ǂ܂Ȃ� start*/
				/*2000/11/29 PNLLoadMasterDataでエラーが発生した場合はファイルは読まないように修正(S) */
				}else if( lRet == -11 || 		/* -11:メモリエラー 		*/
						  lRet <= -100 ) { 		/* -10x:部品ロードエラー 	*/
				/*2000/11/29 シートのメモリを開放 */
					int page_max;
					page_max = i;/* i番目まで読んでいる */
					for(i=0,nBit=1;i<page_max;i++,nBit<<=1){
						if(pPageHead->nMasterEnable & nBit){		// master 有効
							if( !(pprgGlobal->getsheetinfo() & nBit) ){
								if( pMasterPageHead[i] ){
									// todo 4. [NSV810]ｼｰﾄ用画面ヘッダオプション開放忘れているので処理追加
									// todo 7. set前にメモリ解放も実施する
									pprgGlobal->setpagefileheadOption(i,NULL);

									// todo 4. [NSV810]ｼｰﾄ画面RUN用ヘッダオプション開放
									pprgGlobal->freesheetpagefileparts( i );
									FreePanelScreenHeader(pMasterPageHead[i]);
									pMasterPageHead[i] = NULL;
									PNLFreePanelDataArrayRun(ppMasterPanelData[i],pprgGlobal,0);
									free(ppMasterPanelData[i]);
									ppMasterPanelData[i] = NULL;
								}
							}
						}
					}
					lRetThis = lRet;
					goto EXIT;
/*KIMURA 2000/10/27 �������c�� ���傫���t�@�C���͓ǂ܂Ȃ� end*/
				}
			}
		}else{
			pprgGlobal->setsheetparts(i, 0);
			// @todo. 2007.05.10 [NSV700] �V�[�g�p�g���I�v�V�����ێ��̈揉��
			// todo 7. シートが設定されていないポップアップ、システムテンキーの場合初期化すると
			// シートのコンテンツ等が動作せず、さらにalloc領域をNULLで埋めるためメモリリークしていた
			if( !PNLIsPopupPage( pprgGlobal->getprojectdata(), nNumber ) ){
				// todo 3. 2007.05.10 [NSV700] シート用拡張オプション保持領域初期化
				// todo 7. set前にメモリ解放も実施する
				pprgGlobal->setpagefileheadOption( i, NULL );
				// todo 5. [NSV810] RUN用シート用拡張オプション保持領域初期化
				pprgGlobal->setsheetpagefileparts( i, NULL );
			}
		}
	}
	pprgGlobal->setsheetparts(MAX_SHEET_NO, nActSize + 1);

	// PPANEL_DATAを獲得
	if (pPageHead->nTotalAct+nActSize > 0) {
		ppPanelData = (PANEL_DATA **)malloc(sizeof(PPANEL_DATA) * (pPageHead->nTotalAct+nActSize + 1));
		if (ppPanelData == NULL) {
			lRetThis = -11;
			goto EXIT;
		}
		nTotalAct = pPageHead->nTotalAct;
		memset(ppPanelData, 0, sizeof(PPANEL_DATA) * (pPageHead->nTotalAct+nActSize + 1));
	}

	// Master Dataをセット
	nHead = 0;
	for(i=0,nBit=1;i<nSheet_max;i++,nBit<<=1){
		/// todo 3. [NSV660] Ver6.6以前と以降でｼｰﾄ適用情報の有無を確認することをかえる
		if((!pPageHead->nSheetOption && (pPageHead->nMasterEnable & nBit)) ||
		   ( pPageHead->nSheetOption && (pPageHead->ulSheetAplly & nBit)) ){		// master 有効
			if(pMasterPageHead[i]){
				for(j=0;j<pMasterPageHead[i]->nTotalAct;j++){
					ppPanelData[nHead+j] = *(ppMasterPanelData[i]+j);
				}
				/// todo 1. [NSV6]定期ﾏｸﾛ発行機能：ﾃﾞﾊﾞｲｽﾗｲﾌﾞﾗﾘがｼｰﾄにあったら画面HEADにﾌﾗｸﾞを反映する
				if( pMasterPageHead[i]->nDeviceLib && !pPageHead->nDeviceLib) {
					pPageHead->nDeviceLib=1;
				}
				if( !(pprgGlobal->getsheetinfo() & nBit) ){
					free(pMasterPageHead[i]);
					free(ppMasterPanelData[i]);
					pMasterPageHead[i] = NULL;
					ppMasterPanelData[i] = NULL;
				}
				nHead += j;
			}
		}
	}

	pprgGlobal->setnewtime(0);
	pprgGlobal->setreadtime(0);

	TRACE0(("LoadScreenData nTotalAct=%d\n", pPageHead->nTotalAct));

	// PANEL_DATAを読み込み (各部品ﾃﾞｰﾀの読出し) ////////////////////////////

	//ret = IPSSfread(&cPnlDatDmy1, 4, 1, file);//
	for(i=0;i<pPageHead->nTotalAct;i++){
		lRet = PNLLoadPanelPartsData(file, &(ppPanelData[i+nHead]), pPageHead, pPageHead->wPageVer,pprgGlobal,NULL,NULL,0,0,i,1 );
		if (lRet != 0) {
			lRetThis = -100 + lRet;
			goto EXIT;
		}
		// todo 8. [APT15-021]シート上の部品操作ログを区別させるため、シートNoを部品で保持する。※シート以外は初期化
		ppPanelData[i+nHead]->wSheetNo=0;

		// todo 5. 描画インデックスを保持しておく
		if( ppPanelData[i+nHead]->pOverLapParts ){
			PPANEL_OVERLAP_PARTS_RUN pOver = ( PPANEL_OVERLAP_PARTS_RUN )ppPanelData[i+nHead]->pOverLapParts;
			pOver->nDispIndex = i + nHead;
		}
	}
	// todo 5. 部品ID情報をZオーダー情報に変換する
	lRet = PNLConvertOverlapParts( pprgGlobal, pPageHead, ppPanelData, nHead, FALSE );
	if( lRet != 0 ){
		lRetThis = lRet;
		goto EXIT;
	}
	pPageHead->nTotalAct += nHead;

// ここから異常処理を含めた終了処理 /////////////////////////////////////////
EXIT:
	// Ver4 ﾒﾓﾘに一括で読み出した画面ﾃﾞｰﾀ、圧縮ﾌｧｲﾙの場合の関連ﾃﾞｰﾀ解放
	term_comp_fread();

	// メモリを開放(結果がNGの場合)
	if (lRetThis != 0) {
		// ﾏｸﾛ用ﾒﾓﾘを解放する
		if (pMem != NULL) {
			free( pMem );
			pMem = NULL;
		}
		// cnt_allocはﾏｸﾛﾃﾞｰﾀ読込み時にｶｳﾝﾄしている
		for (i = 0; (i < 3) && (cnt_alloc > 0); i++) {
			for (j = 0; (j < 2) && (cnt_alloc > 0); j++, cnt_alloc--) {
				if (pPageHead->dMacro.data[i][j].pBuf != NULL) {
					free( pPageHead->dMacro.data[i][j].pBuf );
					pPageHead->dMacro.data[i][j].pBuf = NULL;
				}
			}
		}

		// [NSV700]ﾍﾟｰｼﾞﾍｯﾀﾞｵﾌﾟｼｮﾝ開放
		if( pPageHeadOpt != NULL ) {
			free(pPageHeadOpt);
			pPageHeadOpt = NULL;
		}

		// ﾍﾟｰｼﾞﾍｯﾀﾞ解放
		if (pPageHead != NULL) {
//			FreePanelScreenHeader(pPageHead);
		}
		// 部品ﾍｯﾀﾞ解放
		if (ppPanelData != NULL) {
			PNLFreePanelDataArrayRun(ppPanelData,pprgGlobal,0);
			free(ppPanelData);
			ppPanelData = NULL;
		}
	}

	// 結果を返す(結果がOKの場合)
	if (lRetThis == 0) {
		ASSERT(ppPageHead != NULL);
		ASSERT(pppPanelData != NULL);

		// NSV5:Ver4以前のデータの場合はテンキーサイズを小さくする 2003.05.29
		//      これはVer5以降でｶｰｿﾙ移動用のﾎﾞﾀﾝを追加したため、Ver4以前のﾃﾞｰﾀの時に
		//      以前のｼｽﾃﾑとｻｲｽﾞの互換性が無くなることを防ぐための処理である
		if( PNLGetNsdVersion((void *)pprgGlobal) < 0x0500 ){
			// 普通サイズのテンキー
			if( ((nNumber >= SYS_TEKEY_NUM_TN1)  &&
				 (nNumber <= SYS_TEKEY_NUM_TN2)) ||
				((nNumber >= SYS_TEKEY_NUM_NN1)  &&
				 (nNumber <= SYS_TEKEY_NUM_NN2)) ||
				((nNumber >= SYS_TEKEY_STR_N1)   &&
				 (nNumber <= SYS_TEKEY_STR_N2))  ){
				if( wincmn->getcResolution() == 'Q' ){
					pPageHead->nYScreen -= (CHG_TENKEY_NS5);
				}else{
					pPageHead->nYScreen -= (CHG_TENKEY_SIZEN+1);
				}
			}
			// 大きいサイズのテンキー
			else if( ((nNumber >= SYS_TEKEY_NUM_TB1)  &&
					  (nNumber <= SYS_TEKEY_NUM_TB2)) ||
					 ((nNumber >= SYS_TEKEY_NUM_NB1)  &&
					  (nNumber <= SYS_TEKEY_NUM_NB2)) ||
					 ((nNumber >= SYS_TEKEY_STR_B1)   &&
					  (nNumber <= SYS_TEKEY_STR_B2))  ){
				if( wincmn->getcResolution() == 'Q' ){
					pPageHead->nYScreen -= (CHG_TENKEY_NS5);
				}else{
					pPageHead->nYScreen -= (CHG_TENKEY_SIZEB+1);
				}
			}
		}

		*ppPageHead = pPageHead;
		*pppPanelData = ppPanelData;
		if (pPageHead->nOption == 1) {
			/// todo 3. 2007.01.09 Added by zzl
			(*ppPageHead)->pOption = pPageHeadOpt;
		}
	}
	return(lRetThis);
}


//-----------

/**
* 画面切替用イベントを部品に通知する関数です \n
* @param PPANEL_RUN_GLOBAL	pprgGlobal	I:RUN共通情報
* @param PPANEL_RUN_WINDOW	pprwGlobal	I:RUN共通ウィンドウ別情報
* @param PPANEL_DATA		ppdOrg		I:部品ヘッダのポインタ（NULLの時はpprwGlobalから取得）
* @param int				int			I:部品に渡すイベントの種類 \n
*										  1)IPPI_EVENT_PAGECHANGE	:画面切り替え発生\n
*										  2)IPPI_EVENT_FRAMECHANGE	:フレーム切り替え発生\n
*										  3)IPPI_EVENT_COMPULSIVEOFF:強制OFF通知処理
* @param rect				*prectFrame	I:部品が属する矩形範囲(フレームなのでNULL)
* @param PPANEL_DATA		ppdTable	I:表の部品ヘッダ
* @param WORD				wCellX		I:表のＸ位置
* @param WORD				wCellY		I:表のＹ位置
* @return 無し
* @see PNLChangePage()
* @todo 1. 2003.11.19 NSV6:ON残り対策 ﾊﾟﾗﾒｰﾀ変更&IPPI_EVENT_COMPULSIVEOFFｲﾍﾞﾝﾄ追加し、選択ﾌﾗｸﾞ初期化処理追加
* @note 
*/
void WINAPI PNLChangePageEvent( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal, PPANEL_DATA ppdOrg, int nType,
									rect *prectFrame, PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY )
{
	int i;
	PANEL_USER_DLL pudData;
	long lRet;
	BOOL bRet;
	PPANEL_DATA *pppdTemp;
    PANEL_CONTENTS pnlContents;                 //  動画毎の実データポインタ
    PPANEL_TABLE_RUN ppnlTableRun;              //  表動画データ
    PPANEL_FRAME_RUN ppnlFrameRun;              //  フレーム動画データ
    PPANEL_TABLE_USER_RUN ppnlTableUserRun;     //  表USER動画データ
	int iMax;
	int wPage;
	rect rectR;

/* ページ全体かフレームかを判断する 2001.06.14 T.Shimizu↓ */
	short nFrameData=1;
	if ( nType & 0x8000 ){
		nType &= 0x7FFF;
		nFrameData=0;
	}
/* ページ全体かフレームかを判断する 2001.06.14 T.Shimizu↑ */

	ASSERT(pprwGlobal != NULL);

	pudData.setprwGlobal(pprwGlobal);
	pudData.setprgGlobal(pprgGlobal);
	pudData.setpdData(ppdOrg);
	pudData.setpppdPage(pprwGlobal->getpdpage());

	ASSERT(ppdOrg != NULL);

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
		PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
		for ( i = 0 ; i < iMax ; i++ ){
			if ( pppdTemp[i] == NULL )
				break;
			/// todo 1. NSV6.ﾊﾟﾗﾒｰﾀ変更
			wCellX = i % ppnlTableRun->nXCell;
			wCellY = i / ppnlTableRun->nXCell;
			PNLChangePageEvent( pprgGlobal, pprwGlobal, pppdTemp[i], nType,
 									&rectR, ppdOrg, wCellX, wCellY );
 		}
		break;
	case ACT_FRAME:				//  フレーム動画
		ppnlFrameRun = pnlContents.ppnlFrameRun;

		//	デフォルト設定は表示ページ番号に関係なくおこなう
		if ( ppnlFrameRun->ppppnldataCell == NULL )
			return;
		//	表示ページ番号のみ登録
		for ( wPage  = 0 ; wPage < ppnlFrameRun->wPageMax ; wPage++ )
		{
			//	フレーム内部の部品
		    iMax = (int)ppnlFrameRun->pwActNumInPage[wPage];
			pppdTemp = ppnlFrameRun->ppppnldataCell[wPage];
			if ( pppdTemp == NULL ){
				continue;
			}
			//	再帰呼出をする
			PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
			for ( i = 0 ; i < iMax ; i++ ){
				if ( pppdTemp[i] == NULL )
					break;
				/// todo 1. NSV6.ﾊﾟﾗﾒｰﾀ変更
				PNLChangePageEvent( pprgGlobal, pprwGlobal, pppdTemp[i], nType,
 									&rectR, ppdTable, wCellX, wCellY );
				if(nType == IPPI_EVENT_FRAMECHANGE && pppdTemp[i]->nSelected){
					pppdTemp[i]->nSelected = 0;
					pppdTemp[i]->cDownUp = 0;
				}
			}
		}
		break;
	case ACT_USER:				//  ユーザ定義動画
		break;
	case ACT_TABLE_USER:		//  表USER動画
		ppnlTableUserRun = pnlContents.ppnlTableUserRun;

		//	表内部の部品表示
		iMax = (int)ppnlTableUserRun->nXCell * (int)ppnlTableUserRun->nYCell;
		pppdTemp = ppnlTableUserRun->pppnldataCell;
		if ( pppdTemp == NULL )
			return;

		//	再帰呼出をする
		PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
		for ( i = 0 ; i < iMax ; i++ ){
			if ( pppdTemp[i] == NULL )
				break;
			/// todo 1. NSV6.ﾊﾟﾗﾒｰﾀ変更
			wCellX = i % ppnlTableUserRun->nXCell;
			wCellY = i / ppnlTableUserRun->nXCell;
			PNLChangePageEvent( pprgGlobal, pprwGlobal, pppdTemp[i], nType,
 									&rectR, ppdOrg, wCellX, wCellY );
		}
		break;
	default:
		i = ppdOrg->ulSizeOfData;	// ここにDLL index no.がセットされている
		if( i == -1 ) return;
		ASSERT(pprgGlobal != NULL);
		 
		if( pprgGlobal->getpartsdllinfoaddr(i)->procIppiOnEvent != NULL ){
			/// todo 1. NSV6:ON残り対策(強制OFF通知の場合、後でON/OFF処理するﾌﾗｸﾞが
			///			立っていたらそれ以外の部品に対して、強制OFF通知要求を行う
			if( ((nType&0x7FFF) == IPPI_EVENT_COMPULSIVEOFF) && 
					(wincmn->getuiEventChkTbl(0)==(TOUCH_ON_EVENT_SET|TOUCH_ON_EVENT_POST)) ) {
				point 	ptMouse;
				ptMouse.X = wincmn->getuiEventChkTbl(1);
				ptMouse.Y = wincmn->getuiEventChkTbl(2);
				if( PNLEvent(pprwGlobal->getwnd(),ppdOrg, pprwGlobal, 
								PRECHECK_EVENT, &ptMouse, 0, prectFrame, 
									ppdTable, wCellX, wCellY,0) != 0 ) {
					/// 入力中のため、その部品は今回クリアーしない
					if( pprwGlobal->getonevent() ){
						return;
					}
				}
			}
			bRet = pprgGlobal->getpartsdllinfoaddr(i)->procIppiOnEvent(
					&pudData, nType, NULL, &lRet);
		}
		break;
	}
/* フレーム切り換え時にクリア処理を行うように変更 2001.06.14 T.Shimizu */
	if(nType == IPPI_EVENT_FRAMECHANGE && ppdOrg->nSelected && nFrameData){
		/// todo 2. [NSV810] NS15 OFFされたので保持していたON中の部品ﾃﾞｰﾀを解除する
		// OFFする部品とON中部品が同じ場合はON中部品データを解除する
		if ( ppdOrg == pprwGlobal->getppdOnData() ) {
			pprwGlobal->setppdOnData(NULL);
			pprwGlobal->setrectFram( NULL );
		}
		ppdOrg->nSelected = 0;
		ppdOrg->cDownUp = 0;
	}
	/// todo 1. NSV6:ON残り対策(強制OFF通知処理イベントのときﾌﾗｸﾞ初期化)
	if ( ((nType&0x7FFF) == IPPI_EVENT_COMPULSIVEOFF) || (nType == IPPI_EVENT_PAGECHANGE) ){
		/// todo 2. [NSV810] NS15 OFFされたので保持していたON中の部品ﾃﾞｰﾀを解除する
		// OFFする部品とON中部品が同じ場合はON中部品データを解除する
		if ( ppdOrg == pprwGlobal->getppdOnData() ) {
			pprwGlobal->setppdOnData(NULL);
			pprwGlobal->setrectFram( NULL );
		}
		/// 画面切替、強制OFF通知要求時は、すべての選択中フラグをOFFする。
		if(ppdOrg->nSelected){				// 部品選択中
			ppdOrg->nSelected = 0;			// 選択中ﾌﾗｸﾞﾘｾｯﾄ
			ppdOrg->cDownUp = 0;			// ﾀｯﾁｶｳﾝﾄﾘｾｯﾄ
		}
	}
}

///	画面切り替え、ポップアップクローズ、フレーム切り替え時処理
/**
* @param PPANEL_RUN_WINDOW	pprwGlobal	I:RUN共通ウィンドウ別情報
* @param PPANEL_DATA		ppnlData	I:部品ヘッダのポインタ（NULLの時はpprwGlobalから取得）
* @param int				nMaxParts	I:ppnlDataから取得する部品ヘッダ数
* @param int				int			I:部品に渡すイベントの種類 \n
*										  1)IPPI_EVENT_PAGECHANGE	:画面切り替え発生\n
*										  2)IPPI_EVENT_FRAMECHANGE	:フレーム切り替え発生\n
*										  3)IPPI_EVENT_COMPULSIVEOFF:強制OFF通知処理
* @return 無し
* @todo1 2003.11.20 NSV6:ON残り対策 IPPI_EVENT_COMPULSIVEOFF時、ﾓｰﾄﾞﾀﾞﾙ画面のみ対象
*/
void WINAPI	PNLChangePage( PPANEL_RUN_WINDOW pprwGlobal, PPANEL_DATA *ppnlData, int nMaxParts, int nType )
{
	int i,j,nMax;
	PPANEL_DATA *ppnlTemp;

	if( ppnlData != NULL ){
		ppnlTemp = ppnlData;
		nMax = nMaxParts;
	}else{
		if( pprwGlobal->getpageload() == 0 ) return;
		ppnlTemp = pprwGlobal->getpdpage();
		nMax = pprwGlobal->getpfgpage()->nTotalAct;
		nType |= 0x8000;
	}

	///	強制OFFイベントは全ウィンドウに行う
	if ( (nType&0x7FFF) == IPPI_EVENT_COMPULSIVEOFF ){
///////////////////////////////////////////////////////////////////////////////
/* APT04-050 �{�֐��̋���OFF����Ă͕K�����{ */
#if 0
		/// todo 1. 2003.11.20 �߯�߱��߉�ʕ\�����A����OFF���邩�ǂ����߯�߱��߉�ʂ𒲂ׂ�
		bModal=FALSE;
		for( j = 1; j < pprwGlobal->getrunglobal()->getmaxopen() ; j++ ){
			/// todo 1. 2003.11.20 �߯�߱��߉�ʕ\�����A����OFF���邩�ǂ������f����
			/// ������OFF�ʒm�́AӰ��ى�ʂ��\������Ă���ꍇ�̂ݑΏۂƂ���B
			if ( pprwGlobal->getrunglobal()->getchildrunwindow(j) == NULL ){
				continue;
			}
			TRACE2(("PNLChangePage(j=%d) modeless=%d\n",j,
						pprwGlobal->getrunglobal()->getchildrunwindow(j)->getpfgpage()->nModeless));
			if( !(pprwGlobal->getrunglobal()->getchildrunwindow(j)->getpfgpage()->nModeless) ) {
				// ��ʐ؊��C�x���g�v�����A��ʂ�Ӱ��ڽ��ʂł���΃N���A�[���Ȃ�
				bModal=TRUE ;
				break;
			}
		}
		if( !bModal ) {
			///  ү����BOX�APopUp�ƭ���޲�۸�(system modal window)�\������Ă��邩�ǂ����m�F
			for(j=POP_MENU_NO;j<MSG_WIN_NO+MAX_MSG_WIN;j++){
				if( wincmn->getChild_Dataaddr(j)->nstatus == WINDISP_ON){
					bModal = TRUE;	// system modal��ʂ��J���Ă���
					break;
				}
			}
			if( !bModal ) {
				return;					// Ӱ��ڽ�̂ݕ\�����̏ꍇ�́A���OFF�ŏ�������
			}
		}
#endif /* APT04-050 �{�֐��̋���OFF����Ă͕K�����{ */
///////////////////////////////////////////////////////////////////////////////
		/// todo 2. [NSV810]NS15 ﾌｧﾝｸｼｮﾝｷｰのON残り対策
		if( IPSSIsAnalogTouchPanel() ) {
			/// ファンクションキーがON中ならOFF通信しステータスを０にする
			PNLFunctionKeyClearEvent( pprwGlobal->getrunglobal() );
		}
		/// ベース＋ポップアップウィンドウ数分ループ
		for( j = 0; j < pprwGlobal->getrunglobal()->getmaxopen() ; j++ ){
			if ( pprwGlobal->getrunglobal()->getchildrunwindow(j) == NULL ){
				continue;
			}
			ppnlTemp = pprwGlobal->getrunglobal()->getchildrunwindow(j)->getpdpage();
			nMax     = pprwGlobal->getrunglobal()->getchildrunwindow(j)->getpfgpage()->nTotalAct;
			nType |= 0x8000;
			///	ウィンドウ内の全部品に通知する
			for( i = 0; i < nMax; i++ ){
				if( ppnlTemp[i] == NULL ){
					break;
				}
				/// todo 1. NSV6.ﾊﾟﾗﾒｰﾀ変更
				PNLChangePageEvent( pprwGlobal->getrunglobal(), pprwGlobal->getrunglobal()->getchildrunwindow(j), ppnlTemp[i], nType,
										NULL, NULL, 0, 0 );
			}
		}
	} else {
		/// todo 2. [NSV810]NS15 ﾌｧﾝｸｼｮﾝｷｰのON残り対策
		if( IPSSIsAnalogTouchPanel() ) {
			/// ファンクションキーがON中ならOFF通信しステータスを０にする
			PNLFunctionKeyClearEvent( pprwGlobal->getrunglobal() );
		}
		for( i = 0; i < nMax; i++ ){
			if( ppnlTemp[i] == NULL ) break;
			/// todo 1. NSV6.ﾊﾟﾗﾒｰﾀ変更
			PNLChangePageEvent( pprwGlobal->getrunglobal(), pprwGlobal, ppnlTemp[i], nType,
										NULL, NULL, 0, 0 );
		}
	}
}

u_int32 getGlobalTicks()
{
//	glob_buff		ticksBuf;
//	_os_getsys(offsetof(sysglobs, d_ticks), 4, &ticksBuf);

	return 0;//ticksBuf.lng;
}

u_int32 diffGlobalTicks( u_int32 con_tick, u_int32 gen_tick )
{
	u_int32			rel_tick;

	if( con_tick > gen_tick ){
		rel_tick = ( 0xffffffff - con_tick ) + gen_tick + 1;
	}else{
		rel_tick = gen_tick - con_tick;
	}

	return rel_tick;
}
