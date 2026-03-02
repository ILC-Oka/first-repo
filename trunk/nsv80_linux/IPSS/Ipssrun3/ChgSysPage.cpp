// ============================================================================
// @(h) ChgSysPage.cpp		NS_Ver6.25	( 2005.09.06 T.Shimizu )

// ============================================================================
// @(s) システム画面の切換に関する処理群
//  

// ============================================================================
/**
 * @file ChgSysPage.cpp
 * システム画面の切り換えに関する処理\n
 *
*/

// ============================================================================
// Date: 2018.08.17 ver 1.1 [NSV3 Porting]: Agiliad

#define	_OPT_PROTOS
#include "IPSSCommonInclude.h"
//#include <events.h>
#include "apt2api.h"
#include "ns_launch.h"
#include "LancRst.h"	/* LANｺﾝﾄﾛｰﾗ有無・RESET用 */
#include <pnlalarm.h>
#include "unistd.h"
#include "sys/stat.h"
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>
#ifdef DMALLOC
#include "dmalloc.h"
#endif

// ==========================================================================
//	変数宣言
// ==========================================================================
extern COMMON_DATA 		*wincmn;			// OS-9専用共通データモジュール

#if 0
#define RUN_DBG_TRACE_1 printf
#else
#define RUN_DBG_TRACE_1 noFunc
#endif


#ifdef _LINUX
#define BUFFER_SIZE 1
#define FIFO_NAME "/fr0/NS_Launcher"
#endif
// ==========================================================================
//	関数宣言
// ==========================================================================

unsigned char exit_run = 0;//run exit flag ext app startup
//////////////////////////////////////////////////////////////////////////////
/**
 * IPSSPrepareSysPageの説明 (Ver6.25)\n
 *   指定のシステム画面に切り換える前の処理を実行する\n
 *
 * @param void			*pHandle	I:部品ハンドル
 * @param short			nPage		I:切り換え先ページ番号
 * @param short			nType		I:呼び出し元種別 \n
 *									 (0=ｼｽﾃﾑﾒﾆｭｰ, 1=2点押し, 2=$SW0,  3=ｺﾏﾝﾄﾞﾎﾞﾀﾝ, 4以降=無効)
 *
 * @return	int \n
 *			-1 : パラメータ異常
 *			0  : 正常終了－NS本体ラン終了
 *			1  : 正常終了－処理継続
 * @see \n
 */
int WINAPI IPSSPrepareSysPage(
	void	*pHandle,
	short	nPage,
	short	nCallType)
{
	int					nRet=0;				/* 戻り値 */
	PPANEL_RUN_GLOBAL	pprgGlobal=NULL;	/* RUN共通構造体 */

	if( !pHandle ){
		return -1;
	}

	pprgGlobal = (PPANEL_RUN_GLOBAL)((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	nRet = PNLPrepareSysPage( pprgGlobal, nPage, nCallType );

	return nRet;
}

//////////////////////////////////////////////////////////////////////////////
/**
  PNLPrepareSysPageの説明 (Ver6.25)\n
    IPSSPrepareSysPageのPNL版
    指定のシステム画面に切り換える前の処理を実行する\n

  @param PPANEL_RUN_GLOBAL	pprgGlobal	I:ラン共通外部変数
  @param short				nPage		I:切り換え先ページ番号
  @param short				nType		I:呼び出し元種別 \n
 										 (0=ｼｽﾃﾑﾒﾆｭｰ, 1=2点押し, 2=$SW0,  3=ｺﾏﾝﾄﾞﾎﾞﾀﾝ, 4以降=無効)

  @return	int \n
 			-1 : パラメータ異常
 			0  : 正常終了－NS本体ラン終了
 			1  : 正常終了－処理継続
  @see PNLCommTimerProc, SysDoExtProg\n
  @note	2006.02.07 [NSV660] ﾗﾀﾞｰﾓﾆﾀ、ﾌﾟﾛｺﾝ起動を内蔵とCFそれぞれ対応
  @todo 1. 2007.06.19 [NSV700] V1ﾊｰﾄﾞに対して、CFのﾌﾟﾛｺﾝ起動を対応する
  @todo 2. 2007.10.15 [NSV700M]ｱﾗｰﾑ・ﾗﾀﾞｰﾓﾆﾀｰ連動対応
  @todo 3. 2008.02.21 [NSV800] ﾃﾞｰﾀﾄﾚｰｽを外部起動に変更する
  @todo 4. 2008.04.15 [NSV800] NS5の拡張メモリ版は、内蔵ﾌﾟﾛｺﾝを起動するように変更する
  @todo 5. 2008.07.18 [NSV810] XGAの場合、ﾃﾞﾊﾞｲｽﾓﾆﾀを外部起動に変更する
  @todo 6. 2010.09.23 [NSV850] NEXトラブルシュータ対応
 */
int PNLPrepareSysPage(
	PPANEL_RUN_GLOBAL	pprgGlobal,
	short				nPage,
	short				nCallType)
{
	int		nRet=0;				/* 戻り値 */
	int 	nCheck=0;
	short	nLang = 0;			/* システム言語 */
	char 	cHWver = 0;			/* バージョン */
	char	cResolution = 0;	/* 解像度(QVGAとそれ以外の識別用) */
	short ret = 0;

	if( !pprgGlobal ){
		return -1;
	}
RUN_DBG_TRACE_1("PNLPrepareSysPage : nPage=%d, nCallType=%d\n",	nPage, nCallType);
	switch( nPage ){
	case SYS_LADDERMON :		/* [NSV625]ラダーモニタ=4036(V1:CF/V2:SYS) / QVGAは、SwichBox2*/
	case (SYS_LADDERMON+3) :	/* [NSV660]ラダーモニタ=4039(V1:CF/V2:CF) */
		/* Ver6.25ではラダーモニタ起動時にランを終了する */
		/* ランチャーによりラダーモニタを起動するためラダーモニタ起動を要求する */
		/* イベントをランチャーに送信する */
		/* また、ラダーモニタから戻った時に表示する画面番号を保存しておく */
		cResolution = getResolution();
		if( cResolution == 'Q' ){		/* QVGAの場合 */
			/// QVGA はラダーモニタをサポートしておらず、スイッチBOXの2画面目を表示させる。
			return 1;
		}
		PNLSaveUserPage(pprgGlobal);
		//todo 2. 2007.10.15 >>
		//ﾗﾀﾞｰﾓﾆﾀｰI/F用INIﾌｧｲﾙに選択ｱﾗｰﾑ情報書き込み
		PNLSetLaddrMonitorSearchOption(pprgGlobal);
		//todo 2. 2007.10.15 <<
		/* 言語により起動するモジュールを変更する */
		cHWver = getHWver();				/* ハードウェアバージョン取得 */
		nLang  = wincmn->getnSysLangType();
RUN_DBG_TRACE_1("PNLPrepareSysPage : cHWver=%c, nLang=%d\n",	cHWver, nLang);
		if( nLang == LANG_JPN ) {
			if( cHWver == '1' ) {			/* V1ハード */
				pprgGlobal->set_nEventEndNo( EVENT_ID_CF_PLCMON );
			} else {						/* V2ハード */
				if(nPage==SYS_LADDERMON){
					pprgGlobal->set_nEventEndNo( EVENT_ID_SYS_PLCMON );
					exit_run = 1;
				} else {
					pprgGlobal->set_nEventEndNo( EVENT_ID_CF_PLCMON );
				}
			}
		} else {
			if( cHWver == '1' ) {			/* V1ハード */
				pprgGlobal->set_nEventEndNo( EVENT_ID_CF_PLCMON_ENG );
			} else {						/* V2ハード */
				if(nPage==SYS_LADDERMON){
					pprgGlobal->set_nEventEndNo( EVENT_ID_SYS_PLCMON_ENG );
					exit_run = 1;
				} else {
					pprgGlobal->set_nEventEndNo( EVENT_ID_CF_PLCMON_ENG );
				}
			}
		}
		nRet = 0;
		break;
	case SYS_PROCON_CS :		/* [NSV660]プロコンCS=4037(V1:CF/V2-NS12,10,8:SYS/V2-NS5_32MB:CF/V2-NS5_64MB:SYS) */
	case SYS_PROCON_C :			/* [NSV660]プロコンC =4038(V1:CF/V2-NS12,10,8:SYS/V2-NS5_32MB:CF/V2-NS5_64MB:SYS) */
	case (SYS_PROCON_CS+3) :	/* [NSV660]プロコンCS=4040(V1:NONE/V2:CF) (現在未対応)*/
	case (SYS_PROCON_C+3) :		/* [NSV660]プロコンC =4041(V1:NONE/V2:CF) (現在未対応)*/
		{						//[NSV3 Porting]: To resolve cross initialization error
		/// システムメニューからCF版起動した場合は、選択し実行した時点で再起動するため、ここには来ない。
		/// ここにくるのは、内蔵版を選択したか、MFから起動したもしくは、$SW0に画面番号指定した場合のみ
		static event_id Procon_Evnt_List[][4]={
				// CF版プロコンCS版			CF版プロコンC版			内蔵プロコンCS版			内蔵プロコンC版
			{ EVENT_ID_CF_PROCON_CS, 	EVENT_ID_CF_PROCON_C,	 EVENT_ID_SYS_PROCON_CS,	EVENT_ID_SYS_PROCON_C}, 	// 日本語
			{ EVENT_ID_CF_PROCON_CS_ENG,EVENT_ID_CF_PROCON_C_ENG,EVENT_ID_SYS_PROCON_CS_ENG,EVENT_ID_SYS_PROCON_C_ENG},	// 英語
			{ EVENT_ID_CF_PROCON_CS_ENG,EVENT_ID_CF_PROCON_C_ENG,EVENT_ID_SYS_PROCON_CS_ENG,EVENT_ID_SYS_PROCON_C_ENG},	// イタリア語(英語にする)
			{ EVENT_ID_CF_PROCON_CS_ENG,EVENT_ID_CF_PROCON_C_ENG,EVENT_ID_SYS_PROCON_CS_ENG,EVENT_ID_SYS_PROCON_C_ENG},	// スペイン語(英語にする)
			{ EVENT_ID_CF_PROCON_CS_ENG,EVENT_ID_CF_PROCON_C_ENG,EVENT_ID_SYS_PROCON_CS_ENG,EVENT_ID_SYS_PROCON_C_ENG},	// ドイツ語(英語にする)
			{ EVENT_ID_CF_PROCON_CS_ENG,EVENT_ID_CF_PROCON_C_ENG,EVENT_ID_SYS_PROCON_CS_ENG,EVENT_ID_SYS_PROCON_C_ENG},	// フランス語(英語にする)
			{ EVENT_ID_CF_PROCON_CS_ENG,EVENT_ID_CF_PROCON_C_ENG,EVENT_ID_SYS_PROCON_CS_ENG,EVENT_ID_SYS_PROCON_C_ENG},	// 中国語（簡体字）(英語にする)
			{ EVENT_ID_CF_PROCON_CS_ENG,EVENT_ID_CF_PROCON_C_ENG,EVENT_ID_SYS_PROCON_CS_ENG,EVENT_ID_SYS_PROCON_C_ENG},	// 中国語（繁体字）(英語にする)
			{ 0,0,0,0}	// 終端
		};	
		
		enum eProconType {
				eProconType_CF_CS		=	0	/* CF版CSプロコン		*/
			,	eProconType_CF_C		=	1	/* CF版Cプロコン		*/
			,	eProconType_SYS_CS		=	2	/* 内蔵版CSプロコン		*/
			,	eProconType_SYS_C		=	3	/* 内蔵版Cプロコン		*/
		};

		int	nIndex = 0;

		/* Ver6.60ではプロコン起動時にランを終了する */
		/* ランチャーによりプロコンを起動するためプロコン起動を要求する */
		/* イベントをランチャーに送信する */
		/* また、プロコンから戻った時に表示する画面番号を保存しておく */
		PNLSaveUserPage(pprgGlobal);
		/* 言語により起動するモジュールを変更する */
		cHWver = getHWver();				// ハードウェアバージョン取得
		cResolution = getResolution();		// 解像度の取得 'S': SVGA/'V': VGA/'Q': QVGA/'X': XGA
		nLang  = wincmn->getnSysLangType();	// 言語番号取得

		RUN_DBG_TRACE_1("PNLPrepareSysPage : cHWver=%c, nLang=%d\n",	cHWver, nLang);
//printf("PNLPrepareSysPage : nPage=%d, cHWver[%c], cResolution[%c], nLang=%d,getRamAreaInfo[%c]\n",	nPage, cHWver, cResolution, nLang,getRamAreaInfo());
		if( cHWver == '1' ) {			/* V1ハード */
			/// V1ハードは、解像度によらずすべてCFから起動する
			if( nPage==SYS_PROCON_CS || nPage==(SYS_PROCON_CS+3) ) {
				nIndex = eProconType_CF_CS;		// CF CS版プロコン
			} else {
				nIndex = eProconType_CF_C;		// CF C版プロコン
			}
		} else {						/* V2ハード */
			/// V2ハードの場合、解像度により起動をかえる
			if( cResolution == 'Q' ){	// NS5,NSJ5は、拡張ﾒﾓﾘ版かどうかで切替える
				/// todo 4. NS5の拡張版を確認し内蔵かCFかを切替える
				if(nPage==SYS_PROCON_CS) {				// 内蔵CSプロコン起動要求
					if( '1' == getRamAreaInfo() ) {		// ﾒﾓﾘ容量確認
						// NS5-V2のSDO-RAM32MiB→64MiB拡張
						nIndex = eProconType_SYS_CS;	// 内蔵 CS版プロコン
					} else {
						// NS5-V2のSDO-RAM32MiB または NS5-V1/-Vなし
						nIndex = eProconType_CF_CS;		// CF CS版プロコン
					}
				} else if (nPage==(SYS_PROCON_C) ){		// 内蔵Cプロコン起動要求
					if( '1' == getRamAreaInfo() ) {		// ﾒﾓﾘ容量確認
						// NS5-V2のSDO-RAM32MiB→64MiB拡張
						nIndex = eProconType_SYS_C;		// 内蔵 C版プロコン
					} else {
						// NS5-V2のSDO-RAM32MiB または NS5-V1/-Vなし
						nIndex = eProconType_CF_C;		// CF C版プロコン
					}
				} else if (nPage==(SYS_PROCON_CS+3) ){	// CFのCSプロコン起動要求(現在未対応)
					nIndex = eProconType_CF_CS;			// CF CS版プロコン
				} else {								// CFのCプロコン起動要求(現在未対応)
					nIndex = eProconType_CF_C;			// CF C版プロコン
				}
			} else {
				// NS12,10,8は、内蔵とCFそれぞれ画面番号で切替える
				if(nPage==SYS_PROCON_CS) {
					nIndex = eProconType_SYS_CS;		// 内蔵 CS版プロコン
				} else if (nPage==(SYS_PROCON_C) ){
					nIndex = eProconType_SYS_C;			// 内蔵 C版プロコン
				} else if (nPage==(SYS_PROCON_CS+3) ){
					nIndex = eProconType_CF_CS;			// CF CS版プロコン(現在未対応)
				} else {
					nIndex = eProconType_CF_C;			// CF C版プロコン(現在未対応)
				}
			}
		}
//printf("set_nEventEndNo : %d=Procon_Evnt_List[%d][%d]\n",	Procon_Evnt_List[nLang][nIndex],nLang,nIndex);
		pprgGlobal->set_nEventEndNo( Procon_Evnt_List[nLang][nIndex] );
		nRet = 0;
		}
		break;
	case SYS_DATATRACE :	/* PLCデータトレース */
		/* ﾌﾟﾛｼﾞｪｸﾄが入っていない場合はｴﾗｰとする */
		switch ( GetLastError() ) { /* 最後に発生したｴﾗｰを確認 */
		case PLACE_PROJECT_ERR 	:	/*	プロジェクトファイルロード時 */
		case PLACE_HOST_ERR     :	/*	ホスト設定ファイルロード時 */
			return -1;
		default:
			break;
		}
		/// todo 3. [NSV800] 戻りの画面番号保存し、戻りをNS本体終了にする
		/// イベント番号は、ﾃﾞｰﾀﾄﾚｰｽ用ｾｯﾄ(=114)
		PNLSaveUserPage( pprgGlobal );
		pprgGlobal->set_nEventEndNo( EVENT_ID_SYS_DATATRACE );
		exit_run = 1;
		nRet = 0;
		break;
	/*todo 5. [NSV810] XGAの場合、ﾃﾞﾊﾞｲｽﾓﾆﾀを外部起動に変更する*/
	case SYS_DEVICEMONITOR:	/*ﾃﾞﾊﾞｲｽﾓﾆﾀ*/
		/*ﾌﾟﾛｼﾞｪｸﾄが入っている/いないにかかわらず実行する*/
		/*解像度ﾁｪｯｸ*/
		cResolution = getResolution();
		if( cResolution != 'X' ){		/*XGAでない場合*/
			/*XGA以外は画面切換のため、正常終了する*/
			nRet = 1;
		}
		else {
			/// イベント番号は、ﾃﾞﾊﾞｲｽﾓﾆﾀ用ｾｯﾄ(=115)
			PNLSaveUserPage4DevaiceMonitor(pprgGlobal);
			pprgGlobal->set_nEventEndNo(EVENT_ID_SYS_DEVICEMONITOR);
#ifdef NB_V1//暫定対応：外部アプリケーションの起動フラグ
			exit_run = 1;
#endif
			nRet = 0;
		}
		break;
	/*todo 5. [NSV810] XGAの場合、ﾃﾞﾊﾞｲｽﾓﾆﾀを外部起動に変更する*/
	case SYS_SWITCHBOX:		/*ｽｲｯﾁﾎﾞｯｸｽ*/
		/*ﾌﾟﾛｼﾞｪｸﾄが入っている/いないにかかわらず実行する*/
		/*解像度ﾁｪｯｸ*/
		cResolution = getResolution();
		if( cResolution != 'X' ){		/*XGAでない場合*/
			/*XGA以外は画面切換のため、正常終了する*/
			nRet = 1;
		}
		else {
			/// イベント番号は、ｽｲｯﾁﾎﾞｯｸｽ用ｾｯﾄ(=116)
			PNLSaveUserPage4DevaiceMonitor(pprgGlobal);
			pprgGlobal->set_nEventEndNo(EVENT_ID_SYS_SWITCHBOX);
			nRet = 0;
		}
		break;
	case SYS_CALIBRATION_TOOL :	/* todo . [NSV810]NS15キャリブレーション設定起動(=4507) */
		/// イベント番号は、ｷｬﾘﾌﾞﾚｰｼｮﾝ用ｾｯﾄ(=117)
		PNLSaveUserPage4DevaiceMonitor(pprgGlobal);
		pprgGlobal->set_nEventEndNo( EVENT_ID_SYS_SYSTOOL);
		nRet = 0;
		break;

	// todo 6.
	case SYS_NEX_TS_USER_ERROR:					/* NEXトラブルシュータ ユーザ異常画面*/
	case SYS_NEX_TS_USER_LOG:					/* NEXトラブルシュータ ユーザログ画面*/
	case SYS_NEX_TS_CTRL_ERROR_MODULE:			/* NEXトラブルシュータ コントロール異常モジュール*/
	case SYS_NEX_TS_CTRL_LOG:					/* NEXトラブルシュータ コントローラ異常画面*/
	case SYS_NEX_TS_USER_ERROR_NODE:			/* NEXトラブルシュータ ユーザ異常ノード一覧画面*/
		// TbShoot.iniへトラブルシュータへ引き継ぐ情報を保存する
//==============================================================
//  [NSV3 Porting] : NJ troubleshooter
//==============================================================
		ret = PNLSetNexTroubleShooterExecInfo( pprgGlobal, nPage );		//[NSV3 Porting]: TBD
		if( ret == 0 ){
			nRet = 0;
		}
		else{
			nRet = -1;
		}
		break;
	default :
		nRet = 1;
		break;
	}

	return nRet;
}

//////////////////////////////////////////////////////////////////////////////
/**
  PNLSaveUserPage4DevaiceMonitorの説明 (Ver8.10)\n
 		NS本体終了後にリセットせずに再起動した場合の起動時画面を保存する\n
 		ﾃﾞﾊﾞｲｽﾓﾆﾀ起動専用

  @param PPANEL_RUN_GLOBAL	pprgGlobal	I:ラン共通外部変数

  @return	short \n
 			-2 : ファイル作成失敗
 			-1 : パラメータ異常
 			0  : 正常終了
  @see	PNLPrepareSysPage, \n
  @note. 2008.07.29 [NSV810]ﾃﾞﾊﾞｲｽﾓﾆﾀXGA化のために新規作成
 */
int	PNLSaveUserPage4DevaiceMonitor(
											PPANEL_RUN_GLOBAL	pprgGlobal
											)
{
	WORD				wUserPage	= 0;	/* ユーザ画面番号 */
	WORD				wSysPage	= 0;	/* システムメニュー画面番号 */
	char				cPageNo[8] 	= {0};	/* ページ番号文字列 */
	FILE				*fp 		= NULL;	/* ファイルポインタ */
	ALARM_MAINTE_INFO	AlarmInfo	= {0};

	if( !pprgGlobal ){
		return -1;
	}
	wUserPage = pprgGlobal->getchildrunwindow(0)->getcrntpage();
	if( wUserPage > PAGE_USER_MAX ){
		/*ｼｽﾃﾑﾒﾆｭｰから起動した場合、戻りの番号および、ｼｽﾃﾑﾒﾆｭｰ番号両方を覚える*/
		wSysPage = wUserPage;
		wUserPage = wincmn->getnBackPage();
	}

	fp = fopen( RESTART_PAGE_FILE, "w" );
	if( fp != NULL ){
		fprintf( fp, "%d\n", wUserPage );
		/*再起動時ｼｽﾃﾑﾒﾆｭｰ画面表示させるかどうかのﾌﾗｸﾞを持つ*/
		if (0 != wSysPage) {
			fprintf( fp, "%d\n", 1 );
		} else {
			fprintf( fp, "%d\n", 0 );
		}
		/*ｼｽﾃﾑﾒﾆｭｰ画面番号保存*/
		fprintf( fp, "%d\n", wSysPage );
		/*[NSV800]ﾗﾀﾞｰﾓﾆﾀに切替えて戻った場合、終了時に保持した情報を展開する*/
		PANEL_USER_DLL pudData ;
		memset(&pudData,0,sizeof(PANEL_USER_DLL));
		pudData.setprgGlobal(pprgGlobal);
		PNLGetAlarmMentenanceInfo( &pudData, wUserPage, &AlarmInfo );
		fprintf( fp, "%d\n", AlarmInfo.wPageNo );
		fprintf( fp, "%d\n", AlarmInfo.wID );
		fprintf( fp, "%d\n", AlarmInfo.nSelect );
		fprintf( fp, "%d\n", AlarmInfo.nTop );
		fprintf( fp, "%d\n", AlarmInfo.wItemID );
		fclose( fp );
		return 0;
	}else{
		return -2;
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLSaveUserPageの説明 (Ver6.25)\n
 *   NS本体終了後にリセットせずに再起動した場合の起動時画面を保存する\n
 *
 * @param PPANEL_RUN_GLOBAL	pprgGlobal	I:ラン共通外部変数
 *
 * @return	short \n
 *			-2 : ファイル作成失敗
 *			-1 : パラメータ異常
 *			0  : 正常終了
 * @see SysDoExtProg, \n
 * @todo 1. 2008.07.29 [NSV810]XGAの場合、ﾃﾞﾊﾞｲｽﾓﾆﾀを外部起動に変更する
 */
int PNLSaveUserPage(
	PPANEL_RUN_GLOBAL	pprgGlobal )
{
	WORD				wUserPage	= 0;	/* ユーザ画面番号 */
	char				cPageNo[8] 	= {0};	/* ページ番号文字列 */
	FILE				*fp 		= NULL;	/* ファイルポインタ */
	ALARM_MAINTE_INFO	AlarmInfo	= {0};

	if( !pprgGlobal ){
		return -1;
	}
	wUserPage = pprgGlobal->getchildrunwindow(0)->getcrntpage();
	if( wUserPage > PAGE_USER_MAX ){
		wUserPage = wincmn->getnBackPage();
	}

	fp = fopen( RESTART_PAGE_FILE, "w" );
	if( fp != NULL ){
		fprintf( fp, "%d\n", wUserPage );

		/*todo 1. [NSV810]再起動時システムメニュー画面表示させるかどうかのフラグを持つ*/
		fprintf( fp, "%d\n", 0 );	/*再起動時、ユーザ画面起動なのでフラグ=0*/
		fprintf( fp, "%d\n", 0 );	/*システムメニュー画面番号は、0固定*/

		/// [NSV800] ﾗﾀﾞｰﾓﾆﾀに切替えて戻った場合、終了時に保持した情報を展開する
		PANEL_USER_DLL pudData ;
		memset(&pudData,0,sizeof(PANEL_USER_DLL));
		pudData.setprgGlobal(pprgGlobal);
		PNLGetAlarmMentenanceInfo( &pudData, wUserPage, &AlarmInfo );
		fprintf( fp, "%d\n", AlarmInfo.wPageNo );
		fprintf( fp, "%d\n", AlarmInfo.wID );
		fprintf( fp, "%d\n", AlarmInfo.nSelect );
		fprintf( fp, "%d\n", AlarmInfo.nTop );
		fprintf( fp, "%d\n", AlarmInfo.wItemID );
		fclose( fp );
		return 0;
	}else{
		return -2;
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLLoadUserPageの説明 (Ver6.25)\n
 *   /r0/etc/Launcher.datがあったら起動時の画面番号を取得して返す\n
 *   ファイルが無い場合に備えて、パラメータにIPP内の起動画面番号が渡ってくる\n
 *   ことを前提とする。
 *
 * @param void				*pHandle	I:ハンドル
 * @param WORD				wStartPage	I:プロジェクトデータの起動画面番号
 *
 * @return	short \n
 *			-1    : 起動画面番号の保存無し
 *			0以上 : 起動画面番号
 *
 * @see PNLGetOpenProject\n
 * @todo 1. 2007.08.16 [NSV800] 松下PDP向けﾗﾀﾞｰﾓﾆﾀ起動改善対応
 * @todo 2. 2008.07.29 [NSV810]ｼｽﾃﾑﾒﾆｭｰ→ﾃﾞﾊﾞｲｽﾓﾆﾀの場合の、ｼｽﾃﾑﾒﾆｭｰ起動対応
 * @todo 3. 2008.08.21 [NSV810]外部ﾓｼﾞｭｰﾙからｼｽﾃﾑﾒﾆｭｰに戻った場合に、ｼｽﾃﾑﾒﾆｭｰ間の画面遷移ができない件対応
 * @todo 4. 2010.09.24 [NSV850]トラブルシュータからRUN起動した時の画面切り替えに対応
 */
short PNLLoadUserPage(
	void 				*pHandle,
	WORD				wStartPage )
{
	short	nPageNo = 0;
	short	nWkPageNo = 0;
	char	cPageNo[16] = {"-1"};	/* ページ番号文字列 */
	FILE	*fp = NULL;			/* ファイルポインタ */
	ALARM_MAINTE_INFO	AlarmInfo	= {0};
	short				nResult		= 0;
	short pageNoWork = 0;

	if( !pHandle ){
		return -1;
	}

	/* todo 4.[NSV850]
	 * トラブルシュータからRUNを起動した時の処理をここで行う。
	 */
	/* トラブルシュータのcfg、iniファイルを読み出す。 */
	PPANEL_USER_DLL pPnlData = ( PPANEL_USER_DLL )pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pPnlData->getprgGlobal();
	TBSHOOT_INI TbShootIni = {0};



	/* iniファイルのIDを書き換える */


	/* ページ番号をファイルから読み出す */
	fp = fopen( RESTART_PAGE_FILE, "r" );
	memset(&AlarmInfo, 0, sizeof(ALARM_MAINTE_INFO));
	AlarmInfo.nSelect = -1;
	AlarmInfo.nTop = -1;
	if (fp != NULL) {
		if (fgets(cPageNo,sizeof(cPageNo),fp) == NULL) {
			nPageNo = (short)wStartPage;
		}
		else {
			/* 起動する画面番号を確認して返す */
			nPageNo = atoi( cPageNo );
			/* todo 4.[NSV850]
			 * トラブルシュータではシステムメニューを表示しないのでページ番号を
			 * 保持しておく。
			 */
			pageNoWork = nPageNo;
			/*todo 2. [NSV810]ﾃﾞﾊﾞｲｽﾓﾆﾀXGA化対応*/
			/*起動ﾌﾗｸﾞをみてﾕｰｻﾞ画面・ｼｽﾃﾑﾒﾆｭｰ画面起動か決める*/
			WORD	wFlag = 0;
			WORD	wSysPage	= 0;	/* システムメニュー画面番号 */
			/// 起動フラグ読込
			if(fgets(cPageNo,sizeof(cPageNo),fp) != NULL){
				wFlag = atoi( cPageNo );
				if( (wFlag != 0 ) && (wFlag != 1 ) ){
					wFlag = 0;
				}
			} else {
				wFlag = 0;
			}
			/// システムメニュー画面番号読込
			if(fgets(cPageNo,sizeof(cPageNo),fp) != NULL){
				wSysPage = atoi( cPageNo );
				if( ((nPageNo < PAGE_USER_MIN) || (nPageNo > PAGE_USER_MAX)) && (nPageNo != SYS_MENU_SPECIAL) ){
					nPageNo = (short)wStartPage;
				} else {
					/// システムメニュー起動なら、元の画面番号を覚え、システムメニュー画面を起動させる
					if( (wFlag == 1 ) ){
						wincmn->setnBackPage(nPageNo);
						/*todo 3. [NSV810]ｼｽﾃﾑﾒﾆｭｰ間の画面遷移が可能なように、ｼｽﾃﾑﾒﾆｭｰ表示中ﾌﾗｸﾞを更新*/
						wincmn->setnSysMenuFlag((short)wSysPage);
						nPageNo = (short)wSysPage;
					}
				}
			} else {
				wFlag = 0;
			}
			/// アラーム選択した画面番号
			if(fgets(cPageNo,sizeof(cPageNo),fp) != NULL){
				nWkPageNo = atoi( cPageNo );
				if( (nWkPageNo < PAGE_USER_MIN) || (nWkPageNo > PAGE_USER_MAX) ){
					AlarmInfo.wPageNo = wStartPage;
				} else {
					AlarmInfo.wPageNo = nWkPageNo;
				}
			} else {
				nResult = -1;
			}
			/// アラーム選択した部品ID
			if(!nResult && fgets(cPageNo,sizeof(cPageNo),fp) != NULL){
				AlarmInfo.wID = atoi( cPageNo );
			} else {
				nResult = -1;
			}
			/// アラーム選択した行番号
			if(!nResult && fgets(cPageNo,sizeof(cPageNo),fp) != NULL){
				AlarmInfo.nSelect = atoi( cPageNo );
			} else {
				nResult = -1;
			}
			/// アラーム選択したスクロール行番号
			if(!nResult && fgets(cPageNo,sizeof(cPageNo),fp) != NULL){
				AlarmInfo.nTop = atoi( cPageNo );
			} else {
				nResult = -1;
			}
			/// アラーム選択したアラーム／イベントID番号
			if(!nResult && fgets(cPageNo,sizeof(cPageNo),fp) != NULL){
				AlarmInfo.wItemID = atoi( cPageNo );
			} else {
				nResult = -1;
			}
			/* todo 4.[NSV850]
			 * トラブルシュータからのフラグを取得する。
			 */
			WORD tsFlag = 0;
			nPageNo = pageNoWork;
			if( fgets( cPageNo, sizeof( cPageNo ),fp ) != NULL ){
				tsFlag = atoi( cPageNo );
				if( ( tsFlag != 0  ) && ( tsFlag != 1  ) ){
					tsFlag = 0;
				}
				if( tsFlag == 1 ){
					/* フラグ1の場合はRUN終了前からPLCの値がが変化しているか確認する。
					 * ただしここではチェックせず、イビデン対応と同様の動作とする。
					 */
					nPageNo = pageNoWork;
					if( nPageNo > PAGE_EXTSHEET_MIN ){
						nPageNo = pageNoWork;
					}
				}
			}
			/* todo 4.[NSV850]
			 * 異常詳細で表示する画面番号を取得する。
			 */
			if( fgets( cPageNo, sizeof( cPageNo ),fp ) != NULL ){
				nPageNo = atoi( cPageNo );
				if( nPageNo > PAGE_EXTSHEET_MIN ){
					nPageNo = pageNoWork;
				}
			}
		}
		fclose( fp );
	}
	else {
		/// [NSV800] ﾗﾀﾞｰﾓﾆﾀに切替えて戻った場合、終了時に保持した情報を展開する
		PNLSetAlarmMentenanceInfo( pHandle, wStartPage, &AlarmInfo );
		return ((short)wStartPage);
	}
	/// [NSV800] ﾗﾀﾞｰﾓﾆﾀに切替えて戻った場合、終了時に保持した情報を展開する
	if( nResult == -1 ) {
		memset(&AlarmInfo,0,sizeof(ALARM_MAINTE_INFO));
		AlarmInfo.nSelect = -1;
		AlarmInfo.nTop = -1;
	}
	else {
		//選択アラーム情報の画面がﾎﾟｯﾌﾟｱｯﾌﾟの場合、初期化して保存する
		short nIsPopup = IPSSIsPopupPage(pHandle, AlarmInfo.wPageNo);
		if (0 != nIsPopup) {
			memset(&AlarmInfo,0,sizeof(ALARM_MAINTE_INFO));
			AlarmInfo.nSelect = -1;
			AlarmInfo.nTop = -1;
		}
	}
	//選択アラーム情報保存
	PNLSetAlarmMentenanceInfo( pHandle, AlarmInfo.wPageNo, &AlarmInfo );
	//読み込んだﾌｧｲﾙを削除する
	unlink( RESTART_PAGE_FILE );

	return nPageNo;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLIsIndicatePage関数の説明 \n
 * 表示中の画面番号かﾁｪｯｸする
 * @param	PPANEL_RUN_GLOBAL	*pprgGlobal \n
 *						I : 共通管理情報
 * @param	WORD				wPageNo \n
 *						I : ﾍﾟｰｼﾞ番号
 * @return	BOOL	TRUE - 表示する
 *					FALSE - 表示しない\n
 */
static	BOOL	PNLIsIndicatePage(PPANEL_RUN_GLOBAL pprgGlobal, WORD wPageNo)
{
	BOOL				bReturn		= FALSE;
	short				nWcnt		= 0;
	PPANEL_RUN_WINDOW	pprwGlobal	= NULL;
	//引数ﾁｪｯｸ
	if (!pprgGlobal) {
		return FALSE;
	}
	//表示中の全画面でﾁｪｯｸ
	for (nWcnt = 0; nWcnt < pprgGlobal->getmaxopen(); nWcnt++) {
		pprwGlobal = pprgGlobal->getchildrunwindow(nWcnt);
		if (pprwGlobal) {
			/*指定画面と同一画面かﾁｪｯｸ*/
			if (wPageNo == pprwGlobal->getcrntpage()) {
				bReturn = TRUE;
				break;
			}
		}
	}
	return(bReturn);
}

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLSetLaddrMonitorSearchOption関数の説明 \n
 * 選択アラーム情報のアドレスをラダーモニタI/F用INIファイルに出力する
 * @param	PPANEL_RUN_GLOBAL	*pprgGlobal \n
 *						I : 共通管理情報
 * @return	short	-1 - 引数エラー
 *					 0 - 成功 \n
 * todo 1. 20080421 [NSV700M]ﾎﾟｯﾌﾟｱｯﾌﾟが閉じられていても検索してしまう件対応
 */
short PNLSetLaddrMonitorSearchOption(PPANEL_RUN_GLOBAL pprgGlobal)
{
	short				nRet		= 0;
	WORD				wUserPage	= 0;	/* ユーザ画面番号 */
	char				cPageNo[8] 	= {0};	/* ページ番号文字列 */
	FILE				*fp 		= NULL;	/* ファイルポインタ */
	ALARM_MAINTE_INFO	AlarmInfo	= {0};
	ADDRESS_NUM			*pAddrNum	= NULL;

	if (!pprgGlobal) {
		return -1;
	}
	wUserPage = pprgGlobal->getchildrunwindow(0)->getcrntpage();
	//システムメニューチェック
	if (wUserPage <= PAGE_USER_MAX) {
		PANEL_USER_DLL pudData ;
		memset(&pudData, 0, sizeof(PANEL_USER_DLL));
		pudData.setprgGlobal(pprgGlobal);
		//選択アラーム情報取得
		nRet = PNLGetAlarmMentenanceInfo(&pudData, wUserPage, &AlarmInfo);
		if (0 == nRet) {
			//選択ｱﾗｰﾑ情報のアドレス取得
			PPANEL_ALARM_RUN pparData = (PPANEL_ALARM_RUN)pprgGlobal->getalarmdata();
			if (pparData) {
				//選択アラーム情報の画面番号と、現在表示中画面番号比較
				if (AlarmInfo.wPageNo == wUserPage) {
					if ((0 <= AlarmInfo.nSelect) && (0 <= AlarmInfo.nTop)) {
						//選択ｱﾗｰﾑ情報をﾗﾀﾞｰﾓﾆﾀｰI/F用INIファイルに出力
						pAddrNum = &pparData->pItem[AlarmInfo.wItemID].addressAlarm;
					}
					else {
						//初期状態のため、設定クリア
						pAddrNum = NULL;
					}
				}
				else {
					//選択アラーム情報の画面がﾎﾟｯﾌﾟｱｯﾌﾟの場合、
					short nIsPopup = IPSSIsPopupPage(&pudData, AlarmInfo.wPageNo);
					if (0 != nIsPopup) {
						//初期化状態でなければ
						if ((0 <= AlarmInfo.nSelect) && (0 <= AlarmInfo.nTop)) {
							/*todo.1 ﾎﾟｯﾌﾟｱｯﾌﾟが表示中かﾁｪｯｸ*/
							if (PNLIsIndicatePage(pprgGlobal, AlarmInfo.wPageNo)) {
								//選択ｱﾗｰﾑ情報をﾗﾀﾞｰﾓﾆﾀｰI/F用INIファイルに出力
								pAddrNum = &pparData->pItem[AlarmInfo.wItemID].addressAlarm;
							}
							else {
								/*ﾎﾟｯﾌﾟｱｯﾌﾟが表示されていないため、設定クリア*/
								pAddrNum = NULL;
							}
						}
						else {
							//初期状態のため、設定クリア
							pAddrNum = NULL;
						}
					}
					else {
						//アラーム部品がない画面のため、設定クリア
						pAddrNum = NULL;
					}
				}
			}
			else {
				//エラーのため、設定クリア
				pAddrNum = NULL;
			}
		}
		else {
			//エラーのため、設定クリア
			pAddrNum = NULL;
		}
	}
	else {
		//システムメニューのため、設定クリア
		pAddrNum = NULL;
	}

	//ﾗﾀﾞｰﾓﾆﾀｰI/F用INIファイルに出力
	nRet = PNLSetLaddrMonitorOption(pprgGlobal, pAddrNum);

	return(nRet);
}

static int ExecCFProcon (char *execprogname )
{
	FILE * execfile = NULL;

	/* "/fr0/sys/aptextprog" を作成 */
	execfile = fopen(PROGEXECFILE,"w");
	if (NULL != execfile) {
		/* execfile名生成 */
		fputs(execprogname,execfile);
		fclose(execfile);
//printf("ExecCFProcon PROGEXECFILE[%s],execprogname[%s]\n",PROGEXECFILE,execprogname);
		if (0!=chmod(PROGEXECFILE,0x00000777)) {
			return -1;
		}
		/// 再起動
		execute_reset();
		return 0;
	} else {
		return -1;
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLLauncherEventの説明 (Ver6.25)\n
 *   イベント名[NS_LAUNCHER]に指定のイベントをセットする\n
 *
 * @param int32				nEventNo	I:イベント番号
 *
 * @return	int \n
 *			-1 : イベントのリンクに失敗
 *			0  : イベントセット終了
 * @see \n
 * @todo 1. 2007.07.19 [NSV700] V1用プロコン（CF起動）は再起動して切り替えるように変更
 */
int PNLLauncherEvent(
	int32	nEventNo )
{
	event_id	ev_id = 0;		/* イベントID */
	error_code	ec    = 0;		/* 戻り値 */
#ifdef _LINUX
	int32 pipe_fd = 0;
	int32 res = 0;
	int32 bytes_written = 0;
	char buffer[BUFFER_SIZE +1]={0,0};
#endif
	switch (nEventNo) {
	case EVENT_ID_CF_PROCON_CS	 	:		/* CFﾌﾟﾛｺﾝ起動要求(日本語) */
	case EVENT_ID_CF_PROCON_CS_ENG 	:		/* CFﾌﾟﾛｺﾝ起動要求(英語) */
		return ExecCFProcon (PROG_PROCON_CS);
	case EVENT_ID_CF_PROCON_C	 	:		/* CFﾌﾟﾛｺﾝ起動要求(日本語) */
	case EVENT_ID_CF_PROCON_C_ENG 	:		/* CFﾌﾟﾛｺﾝ起動要求(英語) */
		return ExecCFProcon (PROG_PROCON_C);
	default:
		break;
	}
	
	//==============================================================
	//  [NSV3 Porting] : FIFO implementation
	//==============================================================

#ifndef _LINUX
	ec = _os_ev_link( NS_LAUNCH_EVENT, &ev_id );		//[NSV3 Porting]: TBD

	if( ec == SUCCESS ){
		ec=_os_ev_set( ev_id, &nEventNo, 0 );
		_os_ev_unlink( ev_id );
		return 0;
	}else{
		return -1;
	}

#else
	/* Send event code for the selected feature to NS_Launch through fifo*/
	buffer[0] = (char)nEventNo;
	printf("\n In nvs, event number being passed = %d", nEventNo);
	pipe_fd = open(FIFO_NAME, O_WRONLY|O_NONBLOCK);
	if(-1 != pipe_fd)
	{
		while(bytes_written < 1)
		{
			res = write(pipe_fd, buffer, BUFFER_SIZE);
			if(res == -1){
				printf("\n In nvs, Unable to write in pipe %d in process %d", res, getpid());
			}
			bytes_written+=res;
		}
	} else {
		printf("\n In nvs, error opening pipe in process %d \n", getpid());
		return -1; //exit(EXIT_FAILURE);
	}
	(void) close(pipe_fd);
#endif
	return 0;
}

