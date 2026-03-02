// ==========================================================================
// @(h) ProtUserFuncRun.h 			ver 01.00 ( 1999.11.06 上原　智良 )

// @(s)
// ユーザ関数Run用ヘッダー
// 本ファイルはユーザ関数部品の関数の
// プロトタイプに関するヘッダーファイルである。
//
// ==========================================================================
/****************************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* *A*	 :	MV	: OSK 大貫	  :02/12/13:三菱対応追加						*/
/*-------:------:-------------:--------:------------------------------------*/
/* *B*	 :		: OSK 山本	  :03/04/15:メモリリンク、温調対応				*/
/****************************************************************************/
/// [NSV800] 20080324 デバイスモニタのCJ2対応
// ============================================================================
// [NSV3 Porting]	Date: 2019.07.03	Ver 02.01	Agiliad Technologies
// ============================================================================
#ifndef _PROTUSERFUNCRUN_H_INC
#define _PROTUSERFUNCRUN_H_INC 1

#include	<tchar.h>
//#include	"Genifa.h"
#include	"Apt_CommRun.h"
//#include	"pnlComm.h"

// ==========================================================================
//	定数宣言
// ==========================================================================

#define FR1_ALLFILE		"/r0/*.*" 			/* テスト用 */
#define R0_MESFILE		"/r0/extresultmsg"	/* 外部プログラム起動エラーメッセージ */

#define SMEM_OM_SYS		SMEM_OM_TR
#define AD_OFFSET		0

/* 画面切り換え禁止フラグ */
#define AD_DSPCHGLOCK					(29)
#define AD_KEYBORAD						(999)

/* システム言語番号 2005.10.03 */
#define AD_SYSTEMLANG					(998)

/* 初期化処理 */
#define AD_DSPFLG						(32)
#define AD_ADDMEM						(33)
#define AD_ALMFLG						(34)
#define AD_TRDFLG						(35)
#define AD_OPEFLG						(36)
#define AD_MCRFLG						(37)
#define AD_MEMINFO						(39)
#define AD_SYSLANG						(50)
#define AD_INIMES1						(43)
#define AD_INIMES2						(51)
#define AD_INIMES3						(83)
#define AD_INIMESFLG					(122)

/* PT動作設定 */
#define AD_STRTIM						(30)
#define AD_SCRONOFF						(31)
#define AD_SCRTIM						(32)
#define AD_TSW							(33)
#define AD_BZR							(34)
#define AD_BKLIGHT						(35)		/* ３段階のバックライト輝度 */
#define AD_CONTRAST						(36)		/* ｺﾝﾄﾗｽﾄ調整用ﾌﾚｰﾑ 2001.03.06 */
#define AD_BKLIGHT32					(38)		/*[NSV841] 32段階のバックライト輝度 */
#define AD_BKLIGHT32_RCVRY_CNT			(39)		/*[NSV841]バックライト輝度：30秒後復帰：減算タイマ */
#define AD_SCRBACK						(40)		/* ｽｸﾘｰﾝｾｰﾊﾞ起動時間背景色設定 */
#define ADPR_CONTROL					(41)		/* プリンタ制御方式 */
#define ADPR_TYPE						(42)		/* 印刷方式 */
#define AD_DEVMODE						(43)		/* ﾃﾞﾊﾞｲｽﾓﾆﾀのﾓﾆﾀﾓｰﾄﾞ */
#define AD_LANDSCAPE					(44)		/* ﾗﾝﾄﾞｽｹｰﾌﾟ印刷 */
#define AD_CJKPRIORITY  				(45)		/* [NSV7]CJK統合漢字優先順位の$TRのオフセット。*/
#define AD_ALARMMON_MODE				(46)		/* [NSV7]ｱﾗｰﾑﾓﾆﾀ登録方式 */

#define AD_CJK_STR_CTL 					(47)		/* [NSV7]CJK統合漢字優先順位の文字色間接指定 */
#define AD_CJK_CTL 						(48)		/* [NSV7]CJK統合漢字優先順位の入力禁止制御フラグ */
#define AD_ALARMMON_STR_CTL				(49)		/* [NSV7]アラームモニタ登録方式の文字色間接指定 */
#define AD_ALARMMON_CTL					(50)		/* [NSV7]アラームモニタ登録方式の入力禁止制御フラグ */
#define AD_CJK_DISP_CTL 				(51)		/* [NSV7]CJK統合漢字優先順位の表示制御フラグ */

#define AD_SCRSVR_HOST 					(52)		///< [NSV700A] ｽｸﾘｰﾝｾｰﾊﾞ間接指定ﾎｽﾄ表示


#define ADSW_STRTIM						(65)		/* システム起動待ち（INIのみ） */
#define ADSW_SCRONOFF					(65)		/* スクリーンセーバON/OFF */
#define ADSW_SCRTIM						(65)		/* スクリーンセーバ起動待ち時間 */
#define ADSW_TSW						(65)		/* タッチスイッチ入力音 */

#define AD_SCRSVR_ADDR 					(84)		///< [NSV700A] ｽｸﾘｰﾝｾｰﾊﾞ間接指定ｱﾄﾞﾚｽ表示

#define AD_SCRSVR_INP_CTL 				(116)		///< [NSV700A] ｽｸﾘｰﾝｾｰﾊﾞ入力制御(ﾎﾞﾀﾝは表示にも使用)
#define AD_SCRSVR_DSP_CTL 				(117)		///< [NSV700A] ｽｸﾘｰﾝｾｰﾊﾞ表示制御(間接指定ｱﾄﾞﾚｽ表示)

#define AD_EXEC_LDR_MON 				(119)		/* [NSV700M]ｱﾗｰﾑ履歴からﾗﾀﾞｰﾓﾆﾀ起動有無 */

#define AD_TAGMESS_MODE					(120)		/* [NSV8]タグ更新通知メッセージ方式 */
#define AD_TAGMESS_STR_CTL				(121)		/* [NSV8]タグ更新通知メッセージの文字色間接指定 */
#define AD_TAGMESS_DISP_CTL				(122)		/* [NSV8]タグ更新通知メッセージの入力禁止制御フラグ */

#define AD_TOUCH_INTERVAL 				(123)		/*[NSV810]ﾀｯﾁ間隔設定対応*/
#define AD_ANALOG_RGB_OUT 				(124)		/*[NSV811]ｱﾅﾛｸﾞRGB出力設定対応*/
#define AD_SYSMENU_KEEPTIME				(125)		/*[NSV820]画面4隅2点長押し*/

#ifndef _LINUX
#define AD_PTCONFIG_BKL_3_32			(126)		/*[NSV841]バックライト輝度３段階⇔32段階切替*/
#else
//===============================================================
//[NSV3 Porting]:: Display brightness Level
//===============================================================
#define AD_PTCONFIG_BKL_LEVEL			(126)		//NSv3 porting: to set next display level
#endif
#define AD_PTCONFIG_BKL_3_32_WORK		(127)		/*[NSV841]バックライト輝度３段階⇔32段階切替のワーク*/
#define AD_PTCONFIG_BKL_to32			(128)		/*[NSV841]バックライト輝度⇒32段階へ切替 */
#define AD_PTCONFIG_BKL_RCVR_METHOD		(129)		/*[NSV841]バックライト輝度：30秒後復帰：復帰方法*/
#define AD_PTCONFIG_BKL_RCVR_VALUE		(130)		/*[NSV841]バックライト輝度：30秒後復帰：復帰値 */
#define AD_PTCONFIG_BKL_BRIGHT32		(131)		/*[NSV841]バックライト輝度：PT動作設定内の輝度制御値 */

#ifdef _LINUX		//NSv3 Porting: for save data destination frame-5 in PTsetting tab as per new SysMenu specs.
#define AD_PTCONFIG_BKL_3_32			(132)
#define AD_PTCONFIG_BKL_32_200			(133)
#define AD_PTCONFIG_BKL_200_3			(134)
#define AD_BKLIGHT200					(135)
#define AD_PTCONFIG_SAVEDATADEST_ALARM	(136)
#define AD_PTCONFIG_SAVEDATADEST_DATAL	(137)
#define AD_PTCONFIG_SAVEDATADEST_OPLOG	(138)
#define AD_PTCONFIG_SAVEDATADEST_ERLOG	(139)
#define AD_PTCONFIG_SAVEDATADEST_DATAB	(140)
#define AD_PTCONFIG_SAVEDATADEST_SCCAP	(141)
#define AD_PTCONFIG_SAVEDATADEST_MACRO	(142)
#define AD_PTCONFIG_SAVEDATADEST_PLCDT	(143)
#define AD_PTCONFIG_SAVEDATADEST_LM		(144)
#define AD_PTCONFIG_SAVEDATADEST_NJTRB	(145)

#endif


/* プロジェクト設定 */
#define AD_PRJTIT						(30)
#define AD_MBNCNT						(96)
#define AD_MBNMAX						(97)
#define AD_MBNNO						(98)
#define AD_MBNNAM						(99)
#define AD_FIRSTDSP						(133)
#define AD_ALMPAT						(134)
#define AD_OPEPAT						(135)
#define AD_TRDPAT						(136)
#define AD_MCRPAT						(137)
#define AD_SB							(138)
#define AD_SB2							(150)
#define AD_SW							(170)
#define AD_SW2							(182)
#define AD_STARTLANG					(205)
#define AD_SE							(207)		/* [NSV700] ｳｨﾝﾄﾞｳ制御ｴﾘｱ表示用 */
#define AD_SE2							(219)		/* [NSV700] ｳｨﾝﾄﾞｳ制御ｴﾘｱ表示用 */

#define AD_NTCOMPAT						(239)		/* [NSV700] ｼｽﾃﾑﾒﾓﾘとNT互換用切換制御ﾌﾗｸﾞ */

#define AD_BCR_INPUT					(240)		/* バーコード入力を受け入れるか */
//=======================================================================
// [NSV3 Porting] memory for writing Enable/Disable for Barcode order
//=======================================================================
#ifdef _LINUX
#define AD_BCR_INPORDER					(241)
#endif

#define ADSW_MBNNO						(10)		/* 銘板書き換え実行（ｼｽﾃﾑ設定）*/

/* パスワード設定 */
#define AD_OLDPASS						(30)
#define AD_NEWPASS						(50)
#define AD_CHKPASS						(70)
#define AD_PASSLEV						(90)
#define AD_PASSFRAME					(91)		/* [NSV660]機能切替   */
#define AD_PASSFUNC						(92)		/* [NSV660]機能選択   */
#define AD_LGOUTTM						(93)		/* [NSV660]ﾀｲﾑｱｳﾄ有無 */
#define AD_LGOUTTMVAL					(95)		/* [NSV660]ﾀｲﾑｱｳﾄ時間 */
#define AD_LGOUTPAGE					(94)		/* [NSV660]切替有無   */
#define AD_LGOUTPAGENO					(96)		/* [NSV660]切替先画面 */
#define AD_PASSSEITCH					(97)		/* [NSV660]機能切替制御 */
#define AD_LOGOUTCTLTM					(98)		/* [NSV660]ﾀｲﾑｱｳﾄ時間制御 */
#define AD_LOGOUTCTLNO					(99)		/* [NSV660]切替先画面制御 */
#define AD_LOGOUTCTLCP					(100)		/* [NSV660]銘板色制御 */
#define AD_PASSLEVEL1					(101)		/* [NSV660]ﾚﾍﾞﾙ1制御 */

/* 通信設定 － 共通 */
#define AD_PTMEM						(30)		/* PTメモリ更新周期 */
#define AD_PORTA						(31)		/* シリアルＡの種別 */
#define AD_PORTB						(32)		/* シリアルＡの種別 */
#define AD_ETN							(33)		/* イーサ使用有無   */
#define AD_CLK							(34)		/* ＣＬＫ使用有無   */
#define AD_FRAME						(35)		/* 表示フレーム番号 */

#define AD_AUTORET						(36)		/* 自動復帰フラグ   */
#define AD_TIMEOUT						(37)		/* タイムアウト時間 */
#define AD_RETRY						(38)		/* リトライ回数     */
#define AD_PLCBOARD						(39)		/* NSV5:PLCボード   */

/* 通信設定 － ｼﾘｱﾙﾎﾟｰﾄA */
#define AD_ANT1N_NO						(50)
#define AD_ANT1N_SP						(51)
#define AD_AUP_SP						(60)
#define AD_AMODEM_SP					(65)		/* NSV6:MODEM */
#define AD_AMODEM_DAT					(66)
#define AD_AMODEM_STOP					(67)
#define AD_AMODEM_PARITY				(68)
#define AD_ABAR_SP						(70)
#define AD_ABAR_DAT						(71)
#define AD_ABAR_STOP					(72)
#define AD_ABAR_PARITY					(73)
#define AD_ABAR_ENTRY					(74)
#define AD_ABAR_CHECK					(75)
#define AD_BAR_CONTINU					(76)		/* バーコード連続入力 */
#define AD_AMPRO_SP						(180)		/* 三菱Qプロコンポート 通信速度 *A*/
#define AD_AMPRO_2PIF					(181)		/* 三菱Aプロコンポート 2PIF有無 *A*/
#define AD_ATHERMO_SP					(182)		/* 温度調節器 通信速度          *B*/
#define AD_AMEM_SP						(183)		/* メモリリンク 通信速度        *B*/
#define AD_AMEM_DAT						(184)		/* メモリリンク データ長        *B*/
#define AD_AMEM_STOP					(185)		/* メモリリンク ストップビット  *B*/
#define AD_AMEM_PARITY					(186)		/* メモリリンク パリティビット  *B*/
#define AD_AMEM_FLOW					(187)		/* メモリリンク フロー          *B*/
#define AD_AMEM_RES						(188)		/* メモリリンク レスポンス要    *B*/

#define AD_AMVEN_SP						(250)		/* [NSV660]マルチベンダ共通　通信速度 */
#define AD_AMVEN_DAT					(251)		/* [NSV660]マルチベンダ共通　データ長 */
#define AD_AMVEN_STOP					(252)		/* [NSV660]マルチベンダ共通　ｽﾄｯﾌﾟﾋﾞｯﾄ */
#define AD_AMVEN_PARITY					(253)		/* [NSV660]マルチベンダ共通　ﾊﾟﾘﾃｨ */
#define AD_AMVEN_CPU					(254)		/* [NSV660]マルチベンダ共通　CPU TYPE */

#define AD_AMVEN_MCALNO					(255)		/* [NSV660]マルチベンダ共通　三菱PC番号背景色制御 */
#define AD_AMVEN_MCPUNO					(256)		/* [NSV660]マルチベンダ共通　三菱PC番号入力制御 */

#define AD_AMVEN_MPIADDRPT				(255)		/* [NSV660]マルチベンダ共通　SI NS MPI */
#define AD_AMVEN_MPIADDRPLC				(256)		/* [NSV660]マルチベンダ共通　SI PLC MPI */
#define AD_AMVEN_MPIADDRMAX				(257)		/* [NSV660]マルチベンダ共通　SI MPI最大 */
#define AD_AMVEN_SLOTNO					(258)		/* [NSV660]マルチベンダ共通　SI ｽﾄｯﾄ番号 */
#define AD_AMVEN_RACKNO					(259)		/* [NSV660]マルチベンダ共通　SI ﾗｯｸ番号 */

#define AD_AMVEN_MCPUNO_INP				(270)		/* [NSV660]マルチベンダ共通　PC番号制御 */
#define AD_AMVEN_MCPUNO_CLR				(272)		/* [NSV660]マルチベンダ共通　PC番号背景色 */

#define AD_AMVEN_MESSAGEWAIT			(274)		/* [NSV660]マルチベンダ共通　三菱伝文ウエイト */
#define AD_AMVEN_ERRORCHECK				(276)		/* [NSV700E]マルチベンダ共通 エラーチェック */
#define AD_AMVEN_DUPLEXMODE				(278)		/* [NSV700E]マルチベンダ共通 二重通信モード */

#define AD_AMVEN_ERRCHECK				(255)		/* [NSV700]マルチベンダ共通　横河FA-M3サムチェック */
#define AD_AMVEN_TERMINATOR				(256)		/* [NSV700]マルチベンダ共通　横河FA-M3終端文字	   */

/* 通信設定 － ｼﾘｱﾙﾎﾟｰﾄB */
#define AD_BNT1N_NO						(90)
#define AD_BNT1N_SP						(91)
#define AD_BUP_SP						(100)
#define AD_BMODEM_SP					(105)		/* NSV6:MODEM */
#define AD_BMODEM_DAT					(106)
#define AD_BMODEM_STOP					(107)
#define AD_BMODEM_PARITY				(108)
#define AD_BBAR_SP						(110)
#define AD_BBAR_DAT						(111)
#define AD_BBAR_STOP					(112)
#define AD_BBAR_PARITY					(113)
#define AD_BBAR_ENTRY					(114)
#define AD_BBAR_CHECK					(115)
#define AD_BMPRO_SP						(190)		/* 三菱Qプロコンポート 通信速度 *A*/
#define AD_BMPRO_2PIF					(191)		/* 三菱Aプロコンポート 2PIF有無 *A*/
#define AD_BTHERMO_SP					(192)		/* 温度調節器 通信速度          *B*/
#define AD_BMEM_SP						(193)		/* メモリリンク 通信速度        *B*/
#define AD_BMEM_DAT						(194)		/* メモリリンク データ長        *B*/
#define AD_BMEM_STOP					(195)		/* メモリリンク ストップビット  *B*/
#define AD_BMEM_PARITY					(196)		/* メモリリンク パリティビット  *B*/
#define AD_BMEM_FLOW					(197)		/* メモリリンク フロー          *B*/
#define AD_BMEM_RES						(198)		/* メモリリンク レスポンス要    *B*/

#define AD_BMVEN_SP						(260)		/* [NSV660]マルチベンダ共通　通信速度 */
#define AD_BMVEN_DAT					(261)		/* [NSV660]マルチベンダ共通　データ長 */
#define AD_BMVEN_STOP					(262)		/* [NSV660]マルチベンダ共通　ｽﾄｯﾌﾟﾋﾞｯﾄ */
#define AD_BMVEN_PARITY					(263)		/* [NSV660]マルチベンダ共通　ﾊﾟﾘﾃｨ */
#define AD_BMVEN_CPU					(264)		/* [NSV660]マルチベンダ共通　CPU TYPE */

#define AD_BMVEN_MCALNO					(265)		/* [NSV660]マルチベンダ共通　FX局ｱﾄﾞﾚｽ */
#define AD_BMVEN_MCPUNO					(266)		/* [NSV660]マルチベンダ共通　FXPC番号 */

#define AD_BMVEN_MPIADDRPT				(265)		/* [NSV660]マルチベンダ共通　SI NS MPI */
#define AD_BMVEN_MPIADDRPLC				(266)		/* [NSV660]マルチベンダ共通　SI PLC MPI */
#define AD_BMVEN_MPIADDRMAX				(267)		/* [NSV660]マルチベンダ共通　SI MPI最大 */
#define AD_BMVEN_SLOTNO					(268)		/* [NSV660]マルチベンダ共通　SI ｽﾄｯﾄ番号 */
#define AD_BMVEN_RACKNO					(269)		/* [NSV660]マルチベンダ共通　SI ﾗｯｸ番号 */

#define AD_BMVEN_MCPUNO_INP				(271)		/* [NSV660]マルチベンダ共通　三菱PC番号背景色制御 */
#define AD_BMVEN_MCPUNO_CLR				(273)		/* [NSV660]マルチベンダ共通　PC番号背景色 */

#define AD_BMVEN_MESSAGEWAIT			(275)		/* [NSV660]マルチベンダ共通　三菱伝文ウエイト */
#define AD_BMVEN_ERRORCHECK				(277)		/* [NSV700E]マルチベンダ共通 エラーチェック */
#define AD_BMVEN_DUPLEXMODE				(279)		/* [NSV700E]マルチベンダ共通 二重通信モード */

#define AD_BMVEN_ERRCHECK				(265)		/* [NSV700]マルチベンダ共通　横河FA-M3サムチェック */
#define AD_BMVEN_TERMINATOR				(266)		/* [NSV700]マルチベンダ共通　横河FA-M3終端文字	   */

/* 通信設定 － ｲｰｻﾈｯﾄ */
#define AD_ETN_NET						(120)
#define AD_ETN_NODE						(121)
#define AD_ETN_IP1						(122)
#define AD_ETN_IP2						(123)
#define AD_ETN_IP3						(124)
#define AD_ETN_IP4						(125)
#define AD_ETN_SUB1						(126)
#define AD_ETN_SUB2						(127)
#define AD_ETN_SUB3						(128)
#define AD_ETN_SUB4						(129)
#define AD_ETN_GW1						(130)
#define AD_ETN_GW2						(131)
#define AD_ETN_GW3						(132)
#define AD_ETN_GW4						(133)
#define AD_ETN_MAC						(134)		// 134-143
#define AD_ETN_SPEED					(144)
#define AD_ETN_FTP						(145)		/* NSV5:FTP */

/* 通信設定 － CLK */
#define AD_CLK_NET						(160)
#define AD_CLK_NODE						(161)
#define AD_CLK_SP						(162)
#define AD_CLK_STAT						(163)
#define AD_CLK_STATADR					(164)


/* IPアドレステーブル */
#define AD_ADRTBL1						(200)
#define AD_ADRTBL2						(201)
#define AD_ADRTBL3						(202)
#define AD_ADRTBL4						(203)
#define AD_NODE_MAX						(232)
#define AD_ADRLIST						(233)
#define AD_IP_PAGE						(241)
#define OFF_ADRTBL						(4)

/* NS15 プロトコル設定画面用 ステータス */
#define AD_PROTOCOL_SET_XGA 			(437)
#define AD_SERIALB_SWITCH_232C 			(438)		/*[NSV810]ｼﾘｱﾙBﾎﾟｰﾄ切替ｽｲｯﾁ状態表示対応*/
#define AD_SERIALB_SWITCH_422A 			(439)		/*[NSV810]ｼﾘｱﾙBﾎﾟｰﾄ切替ｽｲｯﾁ状態表示対応*/
#define AD_SERIALB_SWITCH_LABEL			(440)		/*[NSV810]ｼﾘｱﾙBﾎﾟｰﾄ切替ｽｲｯﾁ状態表示対応*/


/* 画面表示 */
#define AD_DISPNO						(30)
#define AD_ADRDISP						(31)
#define AD_SMPDISP						(32)
#define AD_HOSTDISP						(33)

/* 特殊画面 */
#define AD_FUNCNO	    				(100)
#define AD_FUNCHG	    				(99)

/* バージョン表示 */
#define	AD_VERSIONINFO					(30)
#define	AD_DATEINFO						(60)
#define	AD_LANGINFO						(70)
#define	AD_DATAINFO						(100)

/* 通信テスト */
#define AD_COMMADR						(30)		//FINS通信テスト:送信先FINSアドレス、CIP通信テスト:コマンド
#define AD_COMMMES						(46)		//FINS通信テスト:コマンド、CIP通信テスト:コマンドの続き
	//通信制御パラメータ群
#define AD_RSPFRAME						(109)		//CIP受信メッセージのフレーム番号(NS5の場合に使用)
#define AD_COMMCNT						(110)		//CIP受信メッセージのフレーム番号(NS5の場合に使用)
#define AD_COMMTIM						(111)
#define AD_COMMSID						(112)
#define AD_RCVAVE						(113)
#define AD_RCVMIN						(114)
#define AD_RCVMAX						(115)
#define AD_FINS_CIP						(116)
#define AD_TESTLAMP						(117)		// 送信中ランプ・受信中ランプ
	//FINS通信テストでは受信FINSヘッダ文字列
#define AD_RCVHED11						(130)
#define AD_RCVHED21						(178)
#define AD_RCVHED12						(230)
#define AD_RCVHED22						(246)
	//CIP通信テストでは送信先CIPネットワークパス
#define AD_CIP_PATH						(130)
	//受信メッセージ表示(HEXダンプ):FINS_NS5-12
#define OFF_RCVINFO						(48 )
#define AD_RCVDAT11						(270)
#define AD_RCVDAT21						(318)
#define AD_RCVDAT31						(366)
#define AD_RCVDAT41						(414)
#define AD_RCVDAT51						(462)
	//受信メッセージ表示(HEXダンプ):FINS_NS15
#define OFF_RCVINFO_XGA					(60 )
#define AD_RCVDAT11_XGA					(270)
#define AD_RCVDAT21_XGA					(330)
#define AD_RCVDAT31_XGA					(390)
#define AD_RCVDAT41_XGA					(450)
#define AD_RCVDAT51_XGA					(510)
#define AD_RCVDAT61_XGA					(570)
	//受信メッセージ表示(HEXダンプ):CIP
#define AD_RCVDAT11_CIP					(1300)
#define AD_RCVDAT21_CIP					(1360)
#define AD_RCVDAT31_CIP					(1420)
#define AD_RCVDAT41_CIP					(1480)
#define AD_RCVDAT51_CIP					(1540)
#define AD_RCVDAT61_CIP					(1600)
#define AD_RCVDAT61_CIP_END				(1659)
	//受信メッセージ表示(ASCダンプ):FINS_NS5-12
#define OFF_ASCINFO						(16 )
#define AD_RCVDAT12						(510)
#define AD_RCVDAT22						(526)
#define AD_RCVDAT32						(542)
#define AD_RCVDAT42						(558)
#define AD_RCVDAT52						(574)
#define AD_RCVDAT52_END					(589)
	//受信メッセージ表示(ASCダンプ):FINS_NS15
#define OFF_ASCINFO_XGA					(24 )
#define AD_RCVDAT12_XGA					(690)
#define AD_RCVDAT22_XGA					(714)
#define AD_RCVDAT32_XGA					(738)
#define AD_RCVDAT42_XGA					(762)
#define AD_RCVDAT52_XGA					(786)
#define AD_RCVDAT62_XGA					(810)
#define AD_RCVDAT62_XGA_END				(833)
	//受信メッセージ表示(ASCダンプ):CIP
#define AD_RCVDAT12_XGA_CIP				(1660)
#define AD_RCVDAT22_XGA_CIP				(1684)
#define AD_RCVDAT32_XGA_CIP				(1708)
#define AD_RCVDAT42_XGA_CIP				(1732)
#define AD_RCVDAT52_XGA_CIP				(1756)
#define AD_RCVDAT62_XGA_CIP				(1780)
#define AD_RCVDAT62_XGA_CIP_END			(1803)
	//コメントメッセージ表示
#define AD_COMMNET						(590)
#define AD_COMMNET_END					(599)
#define AD_COMMNET_XGA					(834)
#define AD_COMMNET_XGA_END				(866)
#define AD_COMMNET_XGA_CIP	(1804)
#define AD_COMMNET_XGA_CIP_END			(1868)


/* デバイスモニタ - ホスト選択 */
#define AD_DMSELHOST					(700)		// + (12 * N)	:: ホスト名
#define AD_DMSELNET						(708)		// + (12 * N)	:: FINSADDR::nNet
#define AD_DMSELNODE					(709)		// + (12 * N)	:: FINSADDR::nNode
#define AD_DMSELNO						(710)		// + (12 * N)	:: ホスト番号
#define AD_DMSELID						(796)
#define AD_DMSEL_DMN					(799)
#define AD_DMSEL_CIP					(800)
#define AD_DMSELCTRL					(801)		// 8words		:: ホスト行選択可否
#define AD_DMNODECTRL					(809)		// 8words		:: Net/node数値表示可否(FINSホスト=可/EIPホスト=不可)

#define OFS_DMSEL						(12)

/* デバイスモニタ - デバイス選択 */
#define AD_DMDEVNAME					(700)
#define AD_DMDEVADDR					(710)

/* デバイスモニタ - モード選択 */
#define AD_DMPLCMODE					(700)
#define AD_DMPLCMODEMON					(701)

/* デバイスモニタ - 登録モニタ */
#define AD_DMENTHOST					(30)
#define AD_DMENTMODE					(38)
#define AD_DMENTTYPE					(42)
#define AD_DMENTADR						(46)
#define AD_DMENTDATA    				(288)
#define AD_DMENTBIN     				(290)
#define AD_DMENTFLG     				(289)

#define OFF_DMENT						(18)
#define OFF_DMENTDAT					(12)

/* デバイスモニタ - モニタ値変更 */
#define AD_DMCHGHOST					(530)
#define AD_DMCHGMODE    				(546)
#define AD_DMCHGTYPE					(550)
#define AD_DMCHGADR						(555)
#define AD_DMCHGDAT     				(561)
#define AD_DMCHGBITDAT  				(562)
#define AD_DMCHGWFLG    				(580)
#define AD_DMCHGBFLG    				(581)
#define AD_DMCHGMFLG    				(582)
#define AD_DMNCHGRET					(898)		/* 戻り先画面番号 */

/* デバイスモニタ - 連続モニタ */
#define AD_DMMONHOST					(30)		/* ホスト名称   */
#define AD_DMMONTYPE					(40)		/* デバイス種別 */
#define AD_DMMONADR						(44)		/* 先頭アドレス */
#define AD_DMMONMODE					(46)		/* モード名称   */
#define AD_DMMONADRNO					(80)
#define AD_DMMONADRDAT					(100)
#define AD_DMMONADRSTR					(300)
#define AD_DMMONJPMAX					(708)
#define AD_DMMONCLR0					(500)
#define AD_DMMONCLR1					(600)
#define AD_DMMONCLRAD0					(840)
#define AD_DMMONCLRAD1					(850)

#define OFF_DMMON		(20)
#define OFF_DMADRMON	(100)
#define OFF_DMADRNO		(10)

/* デバイスモニタ - 故障情報 */
#define AD_DMERRHOST					(30)
#define AD_DMERRMODE					(40)
#define AD_DMERRINFO					(50)

#define OFF_DMERR						(16)

/* デバイスモニタ - SwitchBox */
#define AD_DMNRETURN					(895)		/* デバイス戻り先画面番号 */
#define AD_SELSBTNAME					(830)		/* 選択名 */
#define AD_SELSBTNO						(896)		/* 選択SBTファイル番号 */
#define AD_SELGRPNO						(897)		/* 選択グループ番号 */
#define AD_SBXSBTFILE					(632)		/* SBTファイル名 */
#define AD_SBXGROUP						(650)		/* グループ名 */
#define AD_SBXHOST						(670)		/* ホスト名 */
#define AD_SBXMODE						(680)		/* モード名 */
#define AD_SBXPAGENOW					(684)		/* 現在ページ */
#define AD_SBXPAGEALL					(685)		/* 全ページ数 */
#define AD_SBXDISPTYPE					(686)		/* 表示中機能 */
#define AD_SBXCHADR1					(600)		/* チャネルアドレス1 */
#define AD_SBXCHMON1					(630)		/* チャネルモニタ結果1 */
#define AD_SBXCHCMNT1					(608)		/* チャネルコメント1 */
#define AD_SBXLSTADR1					( 30)		/* アドレスリスト1 */
#define AD_SBXLSTCMNT1					(158)		/* アドレスコメント1 */
#define AD_SBXLSTCOL1					(510)		/* ステータス色1 */
#define AD_SBXCHADR2					(1800)		/* チャネルアドレス2 */
#define AD_SBXCHMON2					(1830)		/* チャネルモニタ結果2 */
#define AD_SBXCHCMNT2					(1808)		/* チャネルコメント2 */
#define AD_SBXLSTADR2					(1300)		/* アドレスリスト2 */
#define AD_SBXLSTCMNT2					(1428)		/* アドレスコメント2 */
#define AD_SBXLSTCOL2					(1780)		/* ステータス色2 */
#define AD_SBXFRAME						(800)		/* QVGA用フレーム */
#define AD_SBXMONMODE					(809)		/* モニタモード */

#define OFF_SBXCH						(1200)
#define OFF_SBXBIT						(1270)
#define OFF_SBXADR						(8)
#define OFF_SBXCMNT						(22)
#define OFF_SBXCOL						(1)

/* プロコン －  */
#define	AD_DISPLAY						(30)
#define	AD_PRCNPORT						(50)
#define	AD_PRCNMODE						(51)
#define	AD_PRCNKEY						(52)

/* ハードウェアチェック */
#define	AD_BUZZER						(598)

/* ビデオ調整 */
#define	AD_VIDEOMODE					(30)
#define	AD_VIDEOCH						(31)
#define	AD_VIDEOFRAME					(32)
#define	AD_VIDEOCLOCK					(34)
#define AD_VIDEODISPMODE				(35)

/* キャプチャデータ表示 */
#define AD_VCAPDISP						(30)
#define AD_VCAPRETURN					(31)
#define AD_VCAPEDIT						(32)
#define AD_VCAPPAGENO					(33)
#define AD_VCAPPAGENUM					(34)
#define AD_VCAPSORT						(35)
#define AD_VCAPPRINTMODE				(36)
#define AD_VCAPNOBMP					(40)
#define AD_VCAPLEFTTOP					(100)
#define AD_VCAPRIGHTTOP					(200)
#define AD_VCAPLEFTBOTTOM				(300)
#define AD_VCAPRIGHTBOTTOM				(400)
#define AD_VCAPALLPAGE					(500)
#define AD_VCAPGUIDANCE					(600)

/* キャプチャデータ表示 */
#define	VCAP_CHANGEPAGES				(3)
#define VCAP_DISP_ALLPAGE				(0)
#define VCAP_DISP_REALSIZE				(1)
#define VCAP_DISP_LEFTTOP				(2)
#define VCAP_DISP_RIGHTTOP				(3)
#define VCAP_DISP_LEFTBOTTOM			(4)
#define VCAP_DISP_RIGHTBOTTOM			(5)
#define VCAP_EVENT_REALSIZE				(0)
#define VCAP_EVENT_DELETE				(1)
#define VCAP_SETTYPE_NORMAL				(0)
#define VCAP_SETTYPE_LASTPAGE			(1)
#define VCAP_SETTYPE_NEXTPAGE			(2)
#define VCAP_SETTYPE_LASTPAGES			(3)
#define VCAP_SETTYPE_NEXTPAGES			(4)
#define VCAP_SETTYPE_FILEUP				(5)
#define VCAP_SETTYPE_FILEDOWN			(6)
#define VCAP_SETTYPE_TIMEUP				(7)
#define VCAP_SETTYPE_TIMEDOWN			(8)
#define VCAP_LOAD_COMPLETE				(0)
#define VCAP_LOAD_NOTCOMPLETE			(1)
#define VCAP_LOAD_DURING				(2)
#define VCAP_DIVISION_MODE				(0)
#define VCAP_REALSIZE_MODE				(1)
#define VCAP_LOAD_MODE					(2)
#define VCAP_ALLPAGE_MODE				(3)

// 特殊画面：USBデバイスリスト
#define AD_USBROOT						(50)		/* USBルートハブ */
#define AD_USBPORT1						(100)		/* USBポート１ */
#define AD_USBPORT2						(150)		/* USBポート２ */
#define AD_USBPORT3						(200)		/* USBポート３ */
#define AD_USBPORT4						(250)		/* USBポート４ */
#define AD_USBDRV1						(300)		/* USBドライバ */
#define OFF_USBDEV						(50)		/* USBデバイス名称用オフセット */
#define OFF_USBDRV						(20)		/* USBドライバ名称用オフセット */

/* [V6.243A]データトレース(ホスト選択) */
#define AD_HSELECT_WORKNAME				(684)		/// 選択中のﾎｽﾄ名称
#define AD_HSELECT_INPUT				(692)		/// 入力許可
#define AD_HSELECT_NAME					(700)		/// ﾎｽﾄ名称
#define AD_HSELECT_NET					(708)		/// ﾈｯﾄﾜｰｸｱﾄﾞﾚｽ
#define AD_HSELECT_NODE					(709)		/// ﾉｰﾄﾞｱﾄﾞﾚｽ
#define AD_HSELECT_NO					(710)		/// ﾎｽﾄ番号
#define AD_HSELECT_SELECT				(796)		/// 選択状態
#define AD_HSELECT_WORKNO				(797)		/// 選択中のﾎｽﾄ番号
#define AD_HSELECT_WORKNET				(798)		/// 選択中のﾎｽﾄﾈｯﾄﾜｰｸｱﾄﾞﾚｽ
#define AD_HSELECT_WORKNODE				(799)		/// 選択中のﾎｽﾄﾉｰﾄﾞｱﾄﾞﾚｽ

#define AD_HSELECT_SELNAME				(987)		/// 選択中のﾎｽﾄ名称
#define AD_HSELECT_SELNO				(995)		/// 選択中のﾎｽﾄ番号
#define AD_HSELECT_SELNET				(996)		/// 選択中のﾎｽﾄﾈｯﾄﾜｰｸｱﾄﾞﾚｽ
#define AD_HSELECT_SELNODE				(997)		/// 選択中のﾎｽﾄﾉｰﾄﾞｱﾄﾞﾚｽ
#define OFS_HSELECT						(12)

#define SELECTHOST_SUCCESS					1		/// 正常終了
#define SELECTHOST_ERROR					0		/// 異常発生
#define SELECTHOST_SCROLL_UP				0		/// 上ｽｸﾛｰﾙ
#define SELECTHOST_SCROLL_DOWN				1		/// 下ｽｸﾛｰﾙ
#define SELECTHOST_REFRESH_NORMAL			0		/// 表示更新ﾉｰﾏﾙﾓｰﾄﾞ
#define SELECTHOST_REFRESH_FORCE			1		/// 表示更新強制ﾓｰﾄﾞ

/* ＮＳＪ簡易バックアップ */
#define AD_NSJ_FRAME					(30)



/* 特殊画面番号 */
#define IPW_SPECIAL						4008		/* 特殊画面 */
#define IPW_FINSTEST					4017		/* FINS通信テスト */
#define IPW_VIDEOCTRL					4019		/* ビデオ */
#define IPW_USBDEVLIST					4020		/* USBデバイスリスト */
#define IPW_RGBDISP						4024		/* RGB表示画面 */
#define IPW_CAPTUREDISP					4029		/* キャプチャデータ表示 */
#define IPW_DEVICEMON					4031		/* 登録モニタ */
#define IPW_SWITCHBOX					4035		/* SwitchBox  */
#define IPW_CIPTEST						4503		/* CIP通信テスト */

/* [V6.72]ホスト設定変更 */
#define AD_HSTDISP_CTL					(391)		/// 入力許可

#define AD_HSTDISP_NO_CTL				(392)		/// ﾎｽﾄID番号
#define AD_HSTDISP_NO					(282)		/// ﾎｽﾄID番号
#define AD_HSTDISP_NAME					(283)		/// ﾎｽﾄ名称
#define AD_HSTDISP_NET					(291)		/// ﾈｯﾄﾜｰｸｱﾄﾞﾚｽ
#define AD_HSTDISP_NODE					(292)		/// ﾉｰﾄﾞｱﾄﾞﾚｽ

#define AD_HSTDISP_SELNO				(280)		/// 選択中のﾎｽﾄ番号
#define AD_HSTDISP_SELNOWK				(281)		/// 保持用選択中のﾎｽﾄ番号
#define AD_HSTDISP_SELNAME				(380)		/// 選択中のﾎｽﾄ名称
#define AD_HSTDISP_SELTYPE				(388)		/// 選択中のﾎｽﾄType
#define AD_HSTDISP_SELNET				(389)		/// 選択中のﾎｽﾄﾈｯﾄﾜｰｸｱﾄﾞﾚｽ
#define AD_HSTDISP_SELNODE				(390)		/// 選択中のﾎｽﾄﾉｰﾄﾞｱﾄﾞﾚｽ
#define AD_HSTDISP_SELPAGE				(35)		/// ﾌﾚｰﾑﾍﾟｰｼﾞ番号制御
	// [V8.00]EIP対応 
#define AD_HSTDISP_SETPAGE				(38)		/// FINSﾎｽﾄの設定ﾌﾚｰﾑﾍﾟｰｼﾞ番号
#define AD_HSTDISP_EIP_SETPAGE			(39)		/// EIPﾎｽﾄの設定ﾌﾚｰﾑﾍﾟｰｼﾞ番号

/*[NS15]ｼｽﾃﾑﾒﾆｭｰXGA化*/
#define AD_HSTDISP_SETPAGE_XGA			(7)			/// FINSﾎｽﾄの設定ﾌﾚｰﾑﾍﾟｰｼﾞ番号
#define AD_HSTDISP_EIP_SETPAGE_XGA		(8)			/// EIPﾎｽﾄの設定ﾌﾚｰﾑﾍﾟｰｼﾞ番号

#define AD_HSTDISP_EIP_CTL				(401)		/// ﾎｽﾄﾈｯﾄﾜｰｸ･ﾉｰﾄﾞｱﾄﾞﾚｽの表示制御
#define AD_HSTDISP_EIP_IP				(409)		/// EIPのIPｱﾄﾞﾚｽ
#define AD_HSTDISP_EIP_IP_CTL			(413)		/// EIPのIPｱﾄﾞﾚｽ表示制御
#define AD_HSTDISP_EIP_ROUTE			(414)		/// EIPのﾙｰﾄﾊﾟｽ
#define AD_HSTDISP_EIP_ROUTE_CTL		(434)		/// EIPのﾙｰﾄﾊﾟｽ表示制御
#define SZ_ROUTEPATH					(20)		/// EIPのﾙｰﾄﾊﾟｽ表示文字数

#define AD_HSTTYPE_NOU					(435)		/// ﾎｽﾄTypeリストファイルの上限値
#define AD_HSTTYPE_NOD					(436)		/// ﾎｽﾄTypeリストファイルの下限値

/* [V700]ホストセクションの取得 */
#define HOSTTABLE_SECTION_TOP_NUMBER		4		// [NSV700] Ethernetホストの最初

/* Ethernet IPタグ照合 */
#define AD_EIPTAG_HOST_NAME				(700)		/// ホスト名称。タグ照合中のみ使用。
#define AD_EIPTAG_DISP_COMM_STATE		(740)		/// タグ照合状態表示用エリア。タグ照合中のみ使用。
#define AD_EIPTAG_PROGRESS_BAR			(800)		/// Progress Bar進捗。タグ照合中のみ使用。
#define AD_EIPTAG_CHECK_AGAIN_STATE		(802)		/// タグ照合エラー時に再照合か、次ホスト照合かをあらわすSTATUS。タグ照合中のみ使用。
#define AD_EIPTAG_CHANGE_EXIT_BUTTON	(1290)		/// タグ照合エラー時にシステムメニューに行った時、終了ボタンを戻るボタンに変更するためのフラグ。画面依存せずに使用。
#define AD_EIPTAG_NEXT_BUTTON_FLAG		(1291)		/// タグ照合エラー時の次ホスト照合ボタン表示／非表示フラグ。画面依存せずに使用。

//[V820]画面４隅２点長押し対応
#define AD_SYSMENU_KEEPTIME_UPLIMIT			5		//長押し時間の上限値[単位:秒]

/* [V850] システムテンキー */
/* 他のシステム画面との競合を避けるため$TR1960-2019に移動 */
#define AD_TENKEY_MAX					(1960)		/// ホスト名称。タグ照合中のみ使用。
#define AD_TENKEY_MIN					(1980)		/// タグ照合状態表示用エリア。タグ照合中のみ使用。
#define AD_TENKEY_TMP					(2000)		/// タグ照合状態表示用エリア。タグ照合中のみ使用。

//NSv3: addition of VNC and FTP password
#define AD_FTP_PSW						(442)
#define AD_VNC_MON						(462)
#define AD_VNC_OPE						(482)
#define AD_VNC_CLIENTS					(502)

// ==========================================================================
//	プロトタイプ宣言
// ==========================================================================

#ifdef _LINUX
/* ----- UserFunc.cpp ----- */
short FNC_GetDllInfo(HWND, HINSTANCE, short*, short*, short*);
short FNC_GetPartsInfo(HWND, HINSTANCE, short, _TCHAR*, _TCHAR*, DWORD*);
/* ----- SystMenu.cpp ----- */
short SYSTMENUInit(void*);
short SYSTMENUQuit(void*);
short SYSTMENURefresh(void*);
short SYSTMENUOnEvent(void*);
short SYSTMENUOffEvent(void*);
/* ----- DmonFunc.cpp ----- */
short DMONFUNCInit(void*);
short DMONFUNCQuit(void*);
short DMONFUNCOnEvent(void*);
short DMONFUNCOffEvent(void*);
/* ----- PrcnFunc.cpp ----- */
short PRCNFUNCInit(void*);
short PRCNFUNCOnEvent(void*);
short PRCNFUNCOffEvent(void*);
#else /*OS9000*/
/* ----- UserFunc.cpp ----- */
extern "C" __declspec(dllexport) short GetDllInfo(HWND, HINSTANCE, short*, short*, short*);
extern "C" __declspec(dllexport) short GetPartsInfo(HWND, HINSTANCE, short, _TCHAR*, _TCHAR*, DWORD*);
extern "C" __declspec(dllexport) short USERFUNCInit(void*);
extern "C" __declspec(dllexport) short USERFUNCQuit(void*);
extern "C" __declspec(dllexport) short USERFUNCRefresh(void*);
extern "C" __declspec(dllexport) short USERFUNCOnEvent(void*);
extern "C" __declspec(dllexport) short USERFUNCOffEvent(void*);
extern "C" __declspec(dllexport) short USERFUNCFlickerOn(void*);
extern "C" __declspec(dllexport) short USERFUNCFlickerOff(void*);

/* ----- SystMenu.cpp ----- */
extern "C" __declspec(dllexport) short SYSTMENUInit(void*);
extern "C" __declspec(dllexport) short SYSTMENURefresh(void*);
extern "C" __declspec(dllexport) short SYSTMENUOnEvent(void*);
extern "C" __declspec(dllexport) short SYSTMENUOffEvent(void*);

/* ----- DmonFunc.cpp ----- */
extern "C" __declspec(dllexport) short DMONFUNCInit(void*);
extern "C" __declspec(dllexport) short DMONFUNCOnEvent(void*);
extern "C" __declspec(dllexport) short DMONFUNCOffEvent(void*);

/* ----- PrcnFunc.cpp ----- */
extern "C" __declspec(dllexport) short PRCNFUNCInit(void*);
extern "C" __declspec(dllexport) short PRCNFUNCOnEvent(void*);
extern "C" __declspec(dllexport) short PRCNFUNCOffEvent(void*);
#endif /*OS9000*/

/* ----- CommFunc.cpp ----- */
BOOL CheckForMyPartsClick(HWND, RECT);
BOOL CheckForMyPartsClickAfter(HWND, RECT);
void Refresh_Sysmem();
void Refresh_Sysmem_Dm(short);
/// NS15のCIP画面の受信メッセージ領域クリア
void Refresh_XGACommTestTRArea( void );

void GetIniFileData(void*,TCHAR*,PROFILE_INF,void*);
void SetIniFileData(void*,TCHAR*,PROFILE_INF,void*);
BOOL GetProjectFileData(TCHAR*,PROJECT_FILE*);
BOOL SetProjectFileData(TCHAR*,PROJECT_FILE*);
BOOL FreeMacroData(void);
VOID	FreeProjectFileData( void );		// 2003.10.31 NSV6
int GetIniData( INI_INF, char * );
int SetIniData( INI_INF, char * );
void SetSampleDisp( void *, short, short, short);	//2008.01.28 ﾎｽﾄ名称表示用引数追加
short SysSetContrast( void *, UINT );
short SysDoExtProg(void *);
short VersionDisp(void *);
short IsDspChg();
void SetDspChg( short );
void SetPasswordFlg(void *);
void ClrPasswordFlg(void *);
void ClrTouchCnt( void * );
void SetVideoCtrl(void*);
void SetVideoMode(void*, int);
void SetVideoFrame(int);
int SetVideoCH(int, int);
void SetVideoDispMode( void *, int );
void InitSystemLang();
short GetSystemLang();
void ChgSystemLanguage(void *);
int UsbDevUpdate( void * );
void SetVideoPositionRGB( void*, int, int );
void GetVideoPositionRGB( void*, int*, int* );
void OffsetVideoPositionRGB( void*, int, int );
int SetKeepTime2Coreners();

/* ----- DataInit.cpp ----- */
int SetAddMemSize();
int InitPrjData(void*, short);
int InitDisplayLog(void*);
int InitAlarmLog(void*);
int InitTrendData(void*);
int InitInputLog(void*);
int InitErrorLog(void*);
int InitHBHW(void*);
int SaveAlarmLog(void*);
int SaveTrendData(void*);
int SaveInputLog(void*);
int SaveErrorLog(void*);
int InitMemoryCard(void*, short);

/* ----- Hw_Check.cpp ----- */
int CheckBZR(void*);
int CheckLED(void*);
int CheckLCD(void*);
int CheckBKLT(void*);
int CheckMEM(void*);
int InitTSW(void*);
int ClickTSWRect(void*);
int DrawTSW(void*);
void DrawTSWRect(void*,AGSWINDOW_SYS*,long,long,RECT);
void DrawTSWRect2(void*,AGSWINDOW_SYS*);
int CheckBATT(void*);
int CheckPORT(void*);

/* ----- ComuConf.cpp ----- */
short GetSerialA( char * );
short GetSerialB( char * );
short GetEthernet( char * );
short GetClk( char * );
short GetEtherNetIP( char * );
void ChgIP_Str2Num( const char *, short * );
short ChgIP_Num2Str( char *, short * );
void GetProfieComuInf(void*);
void SetProfieComuInf(void*);
//NSv3: addition of VNC and FTP password
void ChgPsw_Num2Str( char* ,short* );
void ChgPsw_Str2Num( char* ,short* );

void ChangeProtocolPage(void*, UINT);
void ChangeXGAProtocolPage(void *, UINT);
void ChangeEthernetPage(void*, UINT);
void ChangeCLKPage(void*, UINT);
void ChangeNoUsePage(void*, UINT);

short CheckSerialPortProtocol(void *, unsigned char);		/*A*/
short Sys_MesBox( short, char * );
short CheckVenderProtocol(void *pvPnlHndl, unsigned char ucCFlag, int nKeyBtn );
bool getEtherNetIPAvailable();
bool getAPETNAvailable();  /*MODBUSTCP*/

void getIPaddress( char* pBuf );

/* ----- IpTable.cpp ----- */
void  InitIpTable();
short GetIpTable();
short SetIpTable();
short ReadIpTable(void *, INI_INF);
short WriteIpTable(INI_INF);
short ScrIpTable( short );
short FreeIpTable();

/* ----- mvComuConf.cpp ----- */
void miGetProfieComuInf(void *);				/*A*/
void miSetProfieComuInf(void *, short);			/*A*/
void thGetProfieComuInf(void *);				/*B*/
void thSetProfieComuInf(void *, short);			/*B*/
void memGetProfieComuInf(void *);				/*B*/
void memSetProfieComuInf(void *, short);		/*BA*/
void cwGetProfieComuInf(void *);				/*NSV660*/
void cwSetProfieComuInf(void *, short);			/*NSV660*/

/* ----- mltComuConf.cpp ----- */
void mltGetProfieComuInf(void *);				/*NSV660*/
void mltSetProfieComuInf(void *, short);		/*NSV660*/
void mltGetProfieComuInfForDF1( void* pvPnlHndl, short nPortNo );	/*NSV700E*/
void mltSetProfieComuInfForDF1( void* pvPnlHndl, short nPortNo );	/*NSV700E*/


/* ----- PTConfig.cpp ----- */
void GetPTConfig(void*);
void SetPTConfig(void*);
short GetKeepTime2CorenersFromIni();

/* ----- PrjConfig.cpp ----- */
void GetPrjConfig(void*);
void SetPrjConfig(void*);
void ClickNowLangUpDn(void*);

/* ----- AlterPsw.cpp ----- */
void GetNowPassWord(void*);
void SetNewPassWord(void*);
void ClickLevelBtn(void*, short);
void ClearPassWord(void*);
short AlterPassWord(void*);

/* ----- LogData.cpp ----- */
short GetLogHead( long, void * );
short ClrLogHead( long );
void  DelTempLogFile();

/* ----- CStrCom.cpp ----- */
long GetCsvDat( char *cSrc, char *cRcv, short nNo, short nflg );
long ChgCsvDat( char *cSrc, char *cSet, short nNo );
long GetFgwDat( char *cSrc, char *cRcv, short nNo, short nflg );
long ChgFgwDat( char *cSrc, char *cSet, short nNo );
long DelFgwDat( char *cSrc, short nNo );

/* ----- FinsTest.cpp ----- */
void Ts_Init();
void Ts_SendRcv( void *pvPnlHndl );

/* ----- FinsComu.cpp ----- */
short FinsSndRcvPr( void*, char *, short, char * );
short FinsSndPr( void *, char *, short );
short FinsRcvPr( void *, char * );
void  SetComParam();

/* ----- LogXXXDsp.cpp ---- */
long MakOpeTxt( short, char *, void * );/*[NSV720]第三引数追加 2008.2.22*/
long MakErrTxt( short, char * );

/* ----- NSJ_Func.cpp ----- */
short NSJ_ChkTrans();
int32 NSJ_execPrg(u_int32 ulFunc);
void NSJ_VersionInfo(char *pVerNo);

/* ----- DmonMain.cpp ----- */
void  Dm_Save();
int   Dm_Init( short, short );
int   Dm_Term();
void  Dm_SetDmonDisp( short );
int   Dm_InitHostInfo( short );
int   Dm_GetHostInfo();
//int   Dm_SetHostInfo();
int   Dm_SelectHost( void * );
short Dm_ScrHost( short );
//short Dm_ModeName( char *, char *, short );	//[V850]NEX対応
//WORD  CalDevReadSize( void * );

//int   Dm_MonEntry( void * );
int   Dm_Mon100( void * );
short Dm_Mon100Scr( short, short );
short Dm_Mon100JumpS( short );
short Dm_Mon100JumpE( short );
//int   Dm_ErrInfo( void * );
int   Dm_ErrCancel( void * );
short Dm_SetDevInfo( short );
short Dm_ScrDevInfo( short );
short Dm_SelectDev( short );
short Dm_ClearHost( short );
short Dm_MonChgCheck( void *, short );
short Dm_MonChangeInit( void *, short );
short Dm_MonChangeMode( void *, short );
short Dm_MonChangeBit( short );
short Dm_MonChangeWrite( void * );
short Dm_ModeChangeInit( short );
short Dm_ModeChange( short );

/* ----- DmonMonitor.cpp ----- */
//int   Dm_SwitchBox( void * );


/* ----- SbxMain.cpp ----- */
short SBX_Init();
void  SBX_Quit();
short SBX_Check();
short SBX_MakeSBTList();
short SBX_SelectSBT();
short SBX_SelectGroup();
BOOL  SBX_Scroll( short );
short SBX_ChangeInit( short, short );
BOOL  SBX_ChgStat( short );
void  SBX_ChgMonitorType();

/* ----- SbxSub.cpp ----- */
short SBX_ChkInfoType( FILE *, short, short, short );
short SBX_GetInfoType( FILE	*, char	* );
short SBX_MakeGroupList( FILE *, short );
short SBX_MakeGroupComment( FILE *, short );
void  SBX_ClrMonitorInfo( void * );
void  SBX_ClrRcvData( void * );
short SBX_GetMonitorInfo( void *, FILE *, short );
void  SBX_DispMonitorInfo( void * );
//short SBX_SetBit_Addr( void *, short, char * );
//short SBX_SetBit_Info( void *, short, short, char * );
//short SBX_SetWatch_Bit( void *, short, char * );
//short SBX_SetWatch_CH( void *, short, char * );
//BOOL  SBX_ChkSection( FILE *, short );
//short SBX_GetPage( void * );
//short SBX_GetCount(	FILE *, short, short );

/* ----- SbxString.cpp ----- */
BOOL  SBX_StrToAddr( char *, WORD *, WORD *, short * );
void  SBX_AddrToStr( char *, WORD, WORD wAddr, short );
BOOL GetCsvStr( short, char *, char * );
BOOL AddrStrToNum( char *, WORD *, short * );

/*----- VideoCapture.cpp ----- */
short VideoCap_Init( void* pvPnlHndl, short nPage );
short VideoCap_Quit( void* pvPnlHndl );
short DispCaptureData( void* pvPnlHndl, short nType );
short CaptureDataEvent( void* pvPnlHndl, short nType );
void  UnionDrawArea( void* pvPnlHndl, short nType );

/* ----- PrcnMain.cpp ----- */
int Pr_Init();
int Pr_ChgPrcnBus();
int Pr_PrcnKey( BYTE );
int Pr_EndPrcnbus( BYTE );
int Pr_DoCommand( BYTE * );
void Pr_SetResTime();
long Pr_GetWaitTime();
short Pr_ModeChange( short );
void Pr_RcvCommand();
short Pr_MakeCommand( BYTE *, short );
short Pr_RetryCommand();

/* ----- PrcnComm.cpp ----- */
int		CheckBccData ( BYTE *, short );

/* ----- HostTableWrite.cpp ----- */
short SetSerialInfo(void *,	short, short, char *);
void SetRetryInfo(void *, FGW_INF, char * );
void SetEtnClkHostInfo(void	*pHostInfo );	// [NSV672]
#include "host.h"
int GetHostSectionID( HOST Host );				// [NSV700] 対象ホストのセクション取得関数

 //[NSV800] EIP対応
void SetCipIpRouteInfo( void *, short []);
void GetCipIpRouteInfo( int , short [], char [], short &);
void SetCipIpAddressInfo( int nHostNo, short ipAddress[4] );
void GetProtocolInfo( int , int &);

/* ----- SelectHost.cpp ----- */
short SetHostInfo( short nDispNo, short nMode );
short SelectHost_Init( void* pvPnlHndl );
short SelectHost_Select( void* pvPnlHndl );
short SelectHost_Scroll( short nDirection );
short SetHostInfo_TsCip( short nDispNo, short nMode );
short SelectHost_Select_TsCip( void* pvPnlHndl );
short SelectHost_Scroll_TsCip( short nDirection );

/* ----- [NSV672]SettingHost.cpp ----- */
short SettingHostInfo_Init( void* pvPnlHndl );
short SettingHostInfo_Select( void* pvPnlHndl );
short SettingHostInfo_Scroll( short nDirection );
short SettingHostInfo_Write( void );
short SettingHostInfo_Read( short nDispNo, short nMode );
short SettingHostInfo_Read( void );

/* ----- [NSV800]TagCompResult.cpp ----- */
void MakTagCompList();


#endif								// _PROTUSERFUNCRUN_H_INC
