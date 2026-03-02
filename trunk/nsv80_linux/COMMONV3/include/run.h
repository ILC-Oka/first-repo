/**
* @file Run.h
* ラン実行に必要な共通定義
* 全体的な設定を保持するGlobal変数用構造体を含む
*/


#ifndef _PNLRUN_INC
#define _PNLRUN_INC 1

#define RUN_DBG_PRINT   0  ///< エラー情報出力用

#include "PNLFILE.h"

#include "VLA_WIN.h"

//  OEMフラグ

#define OEM_MODE_NSD			7		///<  for NS-D  2000.12.12



////////////////////////////////////////////////////////////////////////////////////
// RUN / TrendProc 共通部分　その１
#include "run_tproc.h"	// Run.hとdlogrun.hの共通部



////////////////////////////////////////////////////////////////////////////////////
//	定数定義
#define COMMAND_BAR_ID 1					///<	コマンドバーID
#define PASSWORD_RETRY 3					///<	パスワード入力回数
#define IDM_CHANGE_STYLE 0x100				///<	ウィンドウスタイル変更
#define IDM_CHANGE_STYLE2 0x101				///<	ウィンドウスタイル変更
#define PANEL_CB_MAX_SIZE (64L*1024L)		///<	CBの最大点数
#define PANEL_CW_MAX_SIZE (512L*1024L)		///<	CWの最大点数
#define PANEL_SB_MAX_SIZE 256L				///<	SBの最大点数
#define PANEL_SW_MAX_SIZE 256L				///<	SWの最大点数
#define PRJECT_FILTER TEXT("*." PRJECT_EXT)	///<	プロジェクト選択フィルタ
#define FRAME_TIMER 1						///<	通信用タイマーID
#define USER_TIMER 2						///<	ユーザ定義部品用タイマーID
#define PAGE_TIMER 3						///<	メッセージ通信用タイマーID
#define USER_TIME_INTERVAL 100				///<	ユーザ定義部品用タイマー時間

/*------------------------------------------------------------------------------*/
// システムビットメモリー
// メモリマップ[NSV6現在]
// ●SB領域(7CH)
// 0
// ~ OMRON専用ｼｽﾃﾑﾒﾓﾘ領域
// 3
// 4
// ~ INTA専用ｼｽﾃﾑﾒﾓﾘ領域：将来削除したい領域
// 6
// ●SW領域(128CH)
// 0
// ~ OMRON専用ｼｽﾃﾑﾒﾓﾘ領域(39CH)
// 38
// 39
// ~ INTA専用ｼｽﾃﾑﾒﾓﾘ領域(32CH)：将来削除したい領域
// 70
// 71
// ~ 予約
// 89
// 90
// ~  INDEX用ﾜｰｸ領域(10CH):前回値比較用
// 99
// 100
// ~ 予約
// 127
//
/*------------------------------------------------------------------------------*/
enum{
		PANEL_SYSCB_ALIVE					///<	 0:	システムCBのオフセット
	,	PANEL_SYSCB_PAGE					///<	 1:	システムCBのオフセット
	,	PANEL_SYSCB_CAPTION					///<	 2:	システムCBのオフセット
	,	PANEL_SYSCB_CAPTIONOUT				///<	 3:	システムCBのオフセット
	,	PANEL_SYSCB_LANG					///<	 4:	システムCBのオフセット
	,	PANEL_SYSCB_NOOPE					///<	 5:	システムCBのオフセット
	,	PANEL_SYSCB_WINDOW					///<	 6:	システムCBのオフセット
	,	PANEL_SYSCB_CURCOR					///<	 7:	システムCBのオフセット
	,	PANEL_SYSCB_CURCOROUT				///<	 8:	システムCBのオフセット
	,	PANEL_SYSCB_DBLCLK					///<	 9:	システムCBのオフセット
	,	PANEL_SYSCB_MOUSE					///<	10:	システムCBのオフセット
	,	PANEL_SYSCB_INPUT					///<	11:	システムCBのオフセット
	,	PANEL_SYSCB_ALARM_PAGE				///<	12:	システムCBのオフセット
	,	PANEL_SYSCB_ALARM_FILE				///<	13:	システムCBのオフセット
	,	PANEL_SYSCB_TIMER					///<	14:	システムCBのオフセット
	,	PANEL_SYSCB_EXIT					///<	15:	システムCBのオフセット
	,	PANEL_SYSCB_DISABLE					///<	16:	システムCBのオフセット
	,	PANEL_SYSCB_POPPAGE					///<	17:	システムCBのオフセット
	,	PANEL_SYSCB_OPELOG0					///<	18:	システムCBのオフセット
	,	PANEL_SYSCB_OPELOG1					///<	19:	システムCBのオフセット
	,	PANEL_SYSCB_OPELOG2					///<	20:	システムCBのオフセット
	,	PANEL_SYSCB_SHAPE_FLICKER0			///<	21:	システムCBのオフセット
	,	PANEL_SYSCB_SHAPE_FLICKER1			///<	22:	システムCBのオフセット
	,	PANEL_SYSCB_SHAPE_FLICKER2			///<	23:	システムCBのオフセット
	,	PANEL_SYSCB_SAVE_ALARMLOG			///<	24:	システムCBのオフセット
	,	PANEL_SYSCB_SAVE_DATALOG			///<	25:	システムCBのオフセット
	,	PANEL_SYSCB_SAVE_OPELOG				///<	26:	システムCBのオフセット
	,	PANEL_SYSCB_SAVE_ERRLOG				///<	27:	システムCBのオフセット
	,	PANEL_SYSCB_SAVE_CSVFILE			///<	28:	システムCBのオフセット
	,	PANEL_SYSCB_MACRO_CYCLIC			///<	29:	システムCBのオフセット
	,	PANEL_SYSCB_MACRO_ERR_ACTION		///<	30:	システムCBのオフセット
	,	PANEL_SYSCB_MACRO_ERR_FLAG			///<	31:	システムCBのオフセット
};

enum{
		PANEL_SYSCW_ALIVE					///<	 0:	システムCWのオフセット
	,	PANEL_SYSCW_PAGE					///<	 1:	システムCWのオフセット
	,	PANEL_SYSCW_PAGEOUT					///<	 2:	システムCWのオフセット
	,	PANEL_SYSCW_LANGOUT					///<	 3:	システムCWのオフセット
	,	PANEL_SYSCW_LANG					///<	 4:	システムCWのオフセット
	,	PANEL_SYSCW_NOOPE					///<	 5:	システムCWのオフセット
	,	PANEL_SYSCW_WINDOW					///<	 6:	システムCWのオフセット
	,	PANEL_SYSCW_ALARM_CNT				///<	 7:	システムCWのオフセット
	,	PANEL_SYSCW_EVENT_CNT				///<	 8:	システムCWのオフセット
	,	PANEL_SYSCW_SPECIAL_FLAG			///<	 9:	システムCWのオフセット 2000.2.10 追加
	,	PANEL_SYSCW_CURSOR_X				///<	10:	システムCWのオフセット
	,	PANEL_SYSCW_CURSOR_Y				///<	11:	システムCWのオフセット
	,	PANEL_SYSCW_reserved_12				///<	12:	システムCWのオフセット
	,	PANEL_SYSCW_reserved_13				///<	13:	システムCWのオフセット
	,	PANEL_SYSCW_TIMER					///<	14:	システムCWのオフセット
	,	PANEL_SYSCW_EXIT					///<	15:	システムCWのオフセット
	,	PANEL_SYSCW_DISABLE					///<	16:	システムCWのオフセット
	,	PANEL_SYSCW_POPPAGE					///<	17:	システムCWのオフセット
	,	PANEL_SYSCW_POPPAGE0				///<	18:	システムCWのオフセット
	,	PANEL_SYSCW_POPPAGE1				///<	19:	システムCWのオフセット
	,	PANEL_SYSCW_POPPAGE2				///<	20:	システムCWのオフセット
	,	PANEL_SYSCW_OPELOG2					///<	21:	システムCWのオフセット
	,	PANEL_SYSCW_ALARM_ON				///<	22:	システムCWのオフセット
	,	PANEL_SYSCW_ALARM_OFF				///<	23:	システムCWのオフセット
	,	PANEL_SYSCW_ALARM_ID				///<	24:	システムCWのオフセット
	,	PANEL_SYSCW_reserved_25				///<	25:	システムCWのオフセット
	,	PANEL_SYSCW_reserved_26				///<	26:	システムCWのオフセット
	,	PANEL_SYSCW_reserved_27				///<	27:	システムCWのオフセット
	,	PANEL_SYSCW_MACRO_ERR_PAGE			///<	28:	システムCWのオフセット
	,	PANEL_SYSCW_MACRO_ERR_ID			///<	29:	システムCWのオフセット
	,	PANEL_SYSCW_MACRO_ERR_EVENT			///<	30:	システムCWのオフセット
	,	PANEL_SYSCW_MACRO_ERR_NO			///<	31:	システムCWのオフセット
};

/********************************************************************************/
/*   オムロン専用																*/
/********************************************************************************/
#ifdef _LINUX
/// 以下の設定は、ConfigData.hで定義されている。コンパイルがとおらないため別定義とする
/// ※ConfigData.h修正したら絶対同じにしておくこと
/// SB_DATA_NUM = SB_DATA_NUM_RUN / SW_DATA_NUM=SW_DATA_NUM_RUN
#define SB_DATA_NUM_RUN		4		// SB最大CH数
#define SW_DATA_NUM_RUN		41		// SW最大CH数 [NSV700] 40->41:ｱﾗｰﾑｵﾌﾟｼｮﾝ追加

#define PANEL_SYSMEM_OM_OFFSET   100		///<	OMRON 専用部分へのOFFSET
/*------------------------------------------------------------------------------*/
/* システムビットメモリー（＄ＳＢ） 											*/
/*------------------------------------------------------------------------------*/
#define PANEL_SYSCB_OM_OFFSET   0			///<	OMRON 専用部分へのOFFSET
#define PANEL_SYSCB_OM_OFFSET_BIT  64		///<	OMRON 専用部分へのOFFSET
#define PANEL_SYSCB_OM_AREA     (SB_DATA_NUM_RUN)			///<	OMRON 専用部分へ配列OFFSET

#define PANEL_SYSCB_ALIVE_OM    		  0									///<	生存信号●
#define PANEL_SYSCB_ALIVE2 	    		( 1+PANEL_SYSCB_OM_OFFSET)			///<	稼動状況
#define PANEL_SYSCB_PAGECHANGE  		( 2+PANEL_SYSCB_OM_OFFSET)			///<	画面切り替えストローブ
#define PANEL_SYSCB_PAGEDISABLE 		( 3+PANEL_SYSCB_OM_OFFSET)			///<	画面切り換え許可
#define PANEL_SYSCB_BATTERYLOW  		( 4+PANEL_SYSCB_OM_OFFSET)			///<[NSV6]バッテリー電圧低下通知
#define PANEL_SYSCB_INPUT_OM			  5									///<	数値入力パッド表示状態
#define PANEL_SYSCB_LIGHT1				( 6+PANEL_SYSCB_OM_OFFSET)			///<  バックライト高輝度
#define PANEL_SYSCB_LIGHT2				( 7+PANEL_SYSCB_OM_OFFSET)			///<  バックライト中輝度
#define PANEL_SYSCB_LIGHT3				( 8+PANEL_SYSCB_OM_OFFSET)			///<  バックライト低輝度
#define PANEL_SYSCB_LIGHTOFF			( 9+PANEL_SYSCB_OM_OFFSET)			///<  バックライトOFF
#define PANEL_SYSCB_LIGHTMODE			(10+PANEL_SYSCB_OM_OFFSET)			///<  バックライトMODE
#define PANEL_SYSCB_LIGHTINF			(11+PANEL_SYSCB_OM_OFFSET)			///<  バックライト状況
#define PANEL_SYSCB_BUZZER1				(12+PANEL_SYSCB_OM_OFFSET)			///<  連続ブザー
#define PANEL_SYSCB_BUZZER2				(13+PANEL_SYSCB_OM_OFFSET)			///<  連続ブザー短音
#define PANEL_SYSCB_BUZZER3				(14+PANEL_SYSCB_OM_OFFSET)			///<  連続ブザー長音

#define PANEL_SYSCB_VIDEO_DISP  		(15+PANEL_SYSCB_OM_OFFSET)			///<  ビデオ表示制御

#define PANEL_SYSCB_NTLKA				(16+PANEL_SYSCB_OM_OFFSET)			///<  ポートA NTリンク優先登録(1:N)
#define PANEL_SYSCB_NTLKB				(17+PANEL_SYSCB_OM_OFFSET)			///<  ポートB NTリンク優先登録(1:N)
#define PANEL_SYSCB_TMPKEY				(18+PANEL_SYSCB_OM_OFFSET)			///<  テンポラリー入力用2001.08.12 Ver2対応

#define PANEL_SYSCB_NOOPE_OM			 18									///<	タッチ操作なし検知
#define PANEL_SYSCB_DISABLE_OM  		 19									///<	入力禁止

#define PANEL_SYSCB_NUMDISABLE  		(20+PANEL_SYSCB_OM_OFFSET)			///<	数値文字列入力禁止
#define PANEL_SYSCB_SHAPE_FLICKER0_OM    21									///<	図形フリッカ（低速）
#define PANEL_SYSCB_SHAPE_FLICKER1_OM    22									///<	図形フリッカ（中速）
#define PANEL_SYSCB_SHAPE_FLICKER2_OM    23									///<	図形フリッカ（高速）

#define PANEL_SYSCB_CONTRAST_P10	    (20+PANEL_SYSCB_OM_OFFSET)			///<	コントラスト調整（+10段階）
#define PANEL_SYSCB_CONTRAST_P1 	    (21+PANEL_SYSCB_OM_OFFSET)			///<	コントラスト調整（+1 段階）
#define PANEL_SYSCB_CONTRAST_M1 	    (22+PANEL_SYSCB_OM_OFFSET)			///<	コントラスト調整（-1 段階）
#define PANEL_SYSCB_CONTRAST_M10	    (23+PANEL_SYSCB_OM_OFFSET)			///<	コントラスト調整（-10段階）

#define PANEL_SYSCB_VIDEO_CAPTURE       (24+PANEL_SYSCB_OM_OFFSET)			///<	ビデオキャプチャ

#define PANEL_SYSCB_PRT_START			(25+PANEL_SYSCB_OM_OFFSET)			///<	印刷開始
#define PANEL_SYSCB_PRT_STOP			(26+PANEL_SYSCB_OM_OFFSET)			///<	印刷停止
#define PANEL_SYSCB_PRT_TEST			(27+PANEL_SYSCB_OM_OFFSET)			///<	ﾃｽﾄ印刷
#define PANEL_SYSCB_PRT_CLEAN			(28+PANEL_SYSCB_OM_OFFSET)			///<	ﾍｯﾀﾞｸﾘｰﾆﾝｸﾞ
#define PANEL_SYSCB_PRT_STATREAD		(29+PANEL_SYSCB_OM_OFFSET)			///<	ﾌﾟﾘﾝﾀｽﾃｰﾀｽ確認開始
#define PANEL_SYSCB_PRT_STAT			(30+PANEL_SYSCB_OM_OFFSET)			///<	ﾌﾟﾘﾝﾀ稼動状態
#define PANEL_SYSCB_PRT_ERROR			(31+PANEL_SYSCB_OM_OFFSET)			///<	ﾌﾟﾘﾝﾀｽﾃｰﾀｽ

#define PANEL_SYSCB_ALARM_INIT 		  	(32+PANEL_SYSCB_OM_OFFSET)			///<	アラーム履歴初期化
#define PANEL_SYSCB_SAVE_ALARMLOG_OM     33									///<	アラーム履歴保存

#define PANEL_SYSCB_HBHW_INIT			(34+PANEL_SYSCB_OM_OFFSET)			///<	$HB/$HW初期化[NSV6.03]

#define PANEL_SYSCB_INIT_DATALOG      	(35+PANEL_SYSCB_OM_OFFSET)			///<	データログ初期化
#define PANEL_SYSCB_SAVE_DATALOG_OM      36									///<	データログ保存

#define PANEL_SYSCB_INIT_OPELOG		  	(37+PANEL_SYSCB_OM_OFFSET)			///<	操作ログ初期化
#define PANEL_SYSCB_SAVE_OPELOG_OM	 	 38									///<	操作ログ保存
#define PANEL_SYSCB_OPELOG0_OM	   	 	 39									///<	機能部品操作ログ実行
#define PANEL_SYSCB_OPELOG1_OM	     	 40									///<	画面切り替え操作ログ実行
#define PANEL_SYSCB_OPELOG2_OM       	 41									///<	マクロ実行操作ログ実行

#define PANEL_SYSCB_INIT_ERRLOG         (42+PANEL_SYSCB_OM_OFFSET)			///<	エラーログ初期化
#define PANEL_SYSCB_SAVE_ERRLOG_OM       43									///<	エラーログ保存
#define PANEL_SYSCB_MACRO_CYCLIC_OM	     44									///<	定周期マクロ停止
#define PANEL_SYSCB_MACRO_ERR_ACTION_OM  45									///<	マクロ実行時エラー処理
#define PANEL_SYSCB_MACRO_ERR_FLAG_OM 	 46									///<	マクロ実行エラー通知
#define PANEL_SYSCB_LOG_ERR_OM 	 	 	 47									///<	履歴処理エラーフラグ
#define PANEL_SYSCB_CF_REMAIN			 48 								///< [NSV6]メモリカード残容量警告ステータス
#define PANEL_SYSCB_CF_POWEROFF			 49 								///< [NSV6]メモリカード電源OFF実行
#define PANEL_SYSCB_CF_PULLSTATE		 50 								///< [NSV6]メモリカード取り外し可能ステータス
#define PANEL_SYSCB_SAVE_DLOGSTATE		 51 								///< [NSV6]ﾃﾞｰﾀﾛｸﾞ定期保存中ﾌﾗｸﾞ
#define PANEL_SYSCB_END_DBLKCTRL		 52 								///< [NSV650]ﾃﾞｰﾀﾌﾞﾛｯｸ制御完了
#define PANEL_SYSCB_SCREEN_LOCK          53									///< [NSV650]ｽｸﾘｰﾝｾｰﾊﾞ起動禁止ﾌﾗｸﾞ(1=禁止)

#define PANEL_SYSCB_LOGIN_LEVEL1         54									///< [NSV660]ﾛｸﾞｲﾝﾚﾍﾞﾙ1ﾌﾗｸﾞ
#define PANEL_SYSCB_LOGIN_LEVEL2         55									///< [NSV660]ﾛｸﾞｲﾝﾚﾍﾞﾙ2ﾌﾗｸﾞ
#define PANEL_SYSCB_LOGIN_LEVEL3         56									///< [NSV660]ﾛｸﾞｲﾝﾚﾍﾞﾙ3ﾌﾗｸﾞ
#define PANEL_SYSCB_LOGIN_LEVEL4         57									///< [NSV660]ﾛｸﾞｲﾝﾚﾍﾞﾙ4ﾌﾗｸﾞ
#define PANEL_SYSCB_LOGIN_LEVEL5         58									///< [NSV660]ﾛｸﾞｲﾝﾚﾍﾞﾙ5ﾌﾗｸﾞ
//===============================================================
//[NSV3 Porting]::USB settings
//===============================================================
#ifdef _LINUX
#define PANEL_SYSCB_USB_POWEROFF		 59		//[NSv3 porting] : Stop USB Memory
#define PANEL_SYSCB_USB_PULLSTATE		 60		//[NSv3 porting] : USB Memory Removing status(Power OFF)
#define PANEL_SYSCB_USB_REMAIN			 61		//[NSv3 porting] : USB Memory Free status flag
#define PANEL_SYSCB_FRAM_SYNC_REQ		 62		// FRAM Sync Request
#endif

/*------------------------------------------------------------------------------*/
/* システムビットメモリー（＄ＳＷ） 											*/
/*------------------------------------------------------------------------------*/
#define PANEL_SYSCW_OM_OFFSET   0			///<	OMRON 専用部分へのOFFSET
#define PANEL_SYSCW_OM_AREA     (SW_DATA_NUM_RUN)			///<	OMRON 専用部分へ配列OFFSET

#define PANEL_SYSCW_PAGEOUT_OM			 0							///<	システムCWのオフセット
#define PANEL_SYSCW_POPPAGE0_OM 		 1							///<	ポップアップウィンドウ１画面番号
#define PANEL_SYSCW_POPPAGE0_X  		(2+PANEL_SYSCW_OM_OFFSET)	///<	ポップアップウィンドウ１画面X座標
#define PANEL_SYSCW_POPPAGE0_Y  		(3+PANEL_SYSCW_OM_OFFSET)	///<	ポップアップウィンドウ１画面Y座標
#define PANEL_SYSCW_POPPAGE1_OM 		 4							///<	ポップアップウィンドウ２画面番号
#define PANEL_SYSCW_POPPAGE1_X  		(5+PANEL_SYSCW_OM_OFFSET)	///<	ポップアップウィンドウ２画面X座標
#define PANEL_SYSCW_POPPAGE1_Y  		(6+PANEL_SYSCW_OM_OFFSET)	///<	ポップアップウィンドウ２画面Y座標
#define PANEL_SYSCW_POPPAGE2_OM 		 7							///<	ポップアップウィンドウ３画面番号
#define PANEL_SYSCW_POPPAGE2_X		    (8+PANEL_SYSCW_OM_OFFSET)	///<	ポップアップウィンドウ３画面X座標
#define PANEL_SYSCW_POPPAGE2_Y		    (9+PANEL_SYSCW_OM_OFFSET)	///<	ポップアップウィンドウ３画面Y座標
#define PANEL_SYSCW_LANGOUT_OM		    10							///<	現在表示中の銘板切り換え番号
#define PANEL_SYSCW_PRINTMODE		   (11+PANEL_SYSCW_OM_OFFSET)	///<	NSV6 画面印刷/画面ｷｬﾌﾟﾁｬ切換
#define PANEL_SYSCW_LIGHT32						12			///<	バックライト輝度(32段階)
#define PANEL_SYSCW_DISABLE_OM		    13							///<	入力禁止解除パスワード

#define PANEL_SYSCW_DATETIMEM 		   (14+PANEL_SYSCW_OM_OFFSET)	///<	現在日付
#define PANEL_SYSCW_DATETIMED 		   (15+PANEL_SYSCW_OM_OFFSET)	///<	現在日付
#define PANEL_SYSCW_DATETIMEY 		   (16+PANEL_SYSCW_OM_OFFSET)	///<	現在日付
#define PANEL_SYSCW_DATETIMEW 		   (17+PANEL_SYSCW_OM_OFFSET)	///<	現在日付

#define PANEL_SYSCW_ALARM_CNT_OM	    18							///<	発生アラーム数
#define PANEL_SYSCW_ALARM_ON_OM 	    19							///<	アラーム・イベントON時のアラームID番号
#define PANEL_SYSCW_ALARM_OFF_OM	    20							///<	アラーム・イベントOFF時のアラームID番号
#define PANEL_SYSCW_ALARM_ID_OM 	    21							///<	アラーム・イベント部品押下時のアラームID番号
#define PANEL_SYSCW_OPELOG2_OM  	    22							///<	操作ログ
#define PANEL_SYSCW_MACRO_ERR_NO_OM     23							///<	マクロエラー番号
#define PANEL_SYSCW_MACRO_ERR_PAGE_OM   24							///<	マクロ発生ページ番号
#define PANEL_SYSCW_MACRO_ERR_ID_OM     25							///<	マクロエラー発生機能部品ID
#define PANEL_SYSCW_MACRO_ERR_EVENT_OM  26							///<	マクロエラー実行タイミング

#define PANEL_SYSCW_INDEX0			   (27+PANEL_SYSCW_OM_OFFSET)	///<	アドレスインデックス(I0)
#define PANEL_SYSCW_INDEX1			   (28+PANEL_SYSCW_OM_OFFSET)	///<	アドレスインデックス(I1)
#define PANEL_SYSCW_INDEX2			   (29+PANEL_SYSCW_OM_OFFSET)	///<	アドレスインデックス(I2)
#define PANEL_SYSCW_INDEX3			   (30+PANEL_SYSCW_OM_OFFSET)	///<	アドレスインデックス(I3)
#define PANEL_SYSCW_INDEX4			   (31+PANEL_SYSCW_OM_OFFSET)	///<	アドレスインデックス(I4)
#define PANEL_SYSCW_INDEX5			   (32+PANEL_SYSCW_OM_OFFSET)	///<	アドレスインデックス(I5)
#define PANEL_SYSCW_INDEX6			   (33+PANEL_SYSCW_OM_OFFSET)	///<	アドレスインデックス(I6)
#define PANEL_SYSCW_INDEX7			   (34+PANEL_SYSCW_OM_OFFSET)	///<	アドレスインデックス(I7)
#define PANEL_SYSCW_INDEX8			   (35+PANEL_SYSCW_OM_OFFSET)	///<	アドレスインデックス(I8)
#define PANEL_SYSCW_INDEX9			   (36+PANEL_SYSCW_OM_OFFSET)	///<	アドレスインデックス(I9)

#define PANEL_SYSCW_LOG_GROUP		   (37+PANEL_SYSCW_OM_OFFSET)	///< [NSV600] データロググループ番号

#define PANEL_SYSCW_RET_DBLKCTRL	   (38+PANEL_SYSCW_OM_OFFSET)	///< [NSV650] ﾃﾞｰﾀﾌﾞﾛｯｸ制御結果
#define PANEL_SYSCW_LOGIN 			   (39+PANEL_SYSCW_OM_OFFSET)	///< [NSV660] ﾛｸﾞｲﾝ情報
#define PANEL_SYSCW_ALARM_OP		   (40+PANEL_SYSCW_OM_OFFSET)	///< [NSV700] ｱﾗｰﾑｵﾌﾟｼｮﾝ情報

/* PROJECT_FILEのOEM内データの位置と項目 */
#define OEM_NSD_VER1		2807							///< NS-Designer ﾒｼﾞｬｰﾊﾞｰｼﾞｮﾝ
#define OEM_NSD_VER2		2806							///< NS-Designer ﾏｲﾅｰﾊﾞｰｼﾞｮﾝ
#define OEM_STARTLANG		2982							///< 起動時銘板番号(short)
#define OEM_VIDEOCAP		2984							///< $SB24のビデオキャプチャ(short)
#define	OEM_TRANSFER_HASH_OFFSET	3782					///< 転送セキュリティのパスワード
#define	OEM_NSTYPE_OFFSET			2811					///< 機種名称
#define	OEM_PROJ_VER_OFFSET			2806					///< プロジェクトバージョン

//_OMRON_OEM構造体の起動時銘板番号（nLangStart）から数え（ツールに合わせてpaddingを考慮しない）、計算した結果。
//テストコードでoffsetを見て決めるのが正しくない。（paddingが入ってしまうため）
#define OEM_BCR_INPUT_BYTE	3049							///< バーコード入力を受け入れるかのオプションのバイトオフセット（Omron_OEM.hを参照）

//

//ツールでシステム設定→イニシャル→システムメモリ一覧→画面のBCD/BINを変え、変更前後のIPPファイルをバイナリ比較した
//結果は00と01の違いなので、下記の値は0x01ではなく、0x80であること
#define OEM_BCR_INPUT_BIT	0x80							///< バーコード入力を受け入れるかのオプションのビット位置（Omron_OEM.hを参照）


/* ビデオキャプチャ方法 */
#define VDO_CAPSTOP			0								///< ビデオキャプチャ保存方法（停止）
#define VDO_CAPUPDATE		1								///< ビデオキャプチャ保存方法（更新）
#define VDO_NOCAPTURE		-1								///< ビデオキャプチャ保存方法（実施しない）
/* ビデオキャプチャ状態 */
#define VDO_CAPNONE			0								///< ビデオキャプチャ未実行
#define VDO_CAPDOING		1								///< ビデオキャプチャ実行中
#define VDO_CAPEND			2								///< ビデオキャプチャ終了

/*KIMURA 2000/10/27 メモリ残量 より大きいファイルは読まない*/
#define USEMEM_SYSMENU (700*1024)	/* システム画面動作のため700K余裕を持っておく */
#define USEMEM_AGS (32*1024)	    /* メッセージボックス表示用のメモリサイズ     */

/* ﾌｧｲﾙ読込み状態 */
#define PSTAT_NON			0				///< 未処理
#define PSTAT_NOFILE		1				///< ﾌｧｲﾙ無し
#define PSTAT_SUMERROR		2				///< ｻﾑ値NG
#define PSTAT_SUMOK			10				///< ｻﾑ値OK
#define PSTAT_ONMEMORY		11				///< ﾒﾓﾘ読込み済み(現在未使用)


/* ﾒﾓﾘｶｰﾄﾞ電源OFFﾘﾀｰﾝ値 */
#define CF_POWEROFF_SUCCESS		0			///< 電源OFF成功
#define CF_POWEROFF_ERROR		-1			///< 電源OFFｴﾗｰ
#define CF_POWEROFF_ALREADY		-2			///< 既に電源OFF状態

/* ﾒﾓﾘｶｰﾄﾞ状態 */
#define CF_PULLSTATE_ENABLE		0			///< ﾒﾓﾘｶｰﾄﾞを抜いてよい状態
#define CF_PULLSTATE_NOUSE		-1			///< 電源OFF状態(挿入後未アクセス)
#define CF_PULLSTATE_DISABLE	-2			///< ﾒﾓﾘｶｰﾄﾞを抜いてはいけない状態
#define CF_PULLSTATE_NOCF		246			///< 未挿入

/* $Lﾃﾞｰﾀ保持種別 */
#define SAVEDATATYPE_DLOG		0			///< ﾃﾞｰﾀﾛｸﾞの常時ﾛｸﾞﾃﾞｰﾀ
#define SAVEDATATYPE_LGRAPH		1			///< 折れ線ｸﾞﾗﾌの履歴ﾃﾞｰﾀ

/* [NSV700] VER7で追加 */
#define ALARM_ALL_CLEAR			0		///< ｱﾗｰﾑ/ｲﾍﾞﾝﾄﾃﾞｰﾀすべてｸﾘｱ
#define ALARM_CLEAR_OP1			1		///< ｱﾗｰﾑ/ｲﾍﾞﾝﾄ解除ﾃﾞｰﾀで確認済みﾃﾞｰﾀｸﾘｱ
#define ALARM_CLEAR_OP2			2		///< ｱﾗｰﾑ/ｲﾍﾞﾝﾄ解除ﾃﾞｰﾀをｸﾘｱ
#define ALARM_CLEAR_OP3			3		///< ｱﾗｰﾑ/ｲﾍﾞﾝﾄ確認済みﾃﾞｰﾀｸﾘｱ
#define ALARM_CLEAR_OP4			4		///< [NSV8002]ｱﾗｰﾑ/ｲﾍﾞﾝﾄ確認済みﾃﾞｰﾀｸﾘｱ+発生回数=1

/*[NSV810]ｼｽﾃﾑﾒﾆｭｰXGA化追加仕様 外部調光設定対応*/
#define EXTERNAL_CONFIRM_TIME	15000	///< [NSV810]外部調光設定確認監視時間(ms)
#define TOUCH_INTARVAL_MAX		1500	///< [NSV810]ﾀｯﾁ間隔設定最大値
#define TOUCH_INTARVAL_MIN		500		///< [NSV810]ﾀｯﾁ間隔設定最小値

#endif /* _LINUX */
/********************************************************************************/
/*   オムロン専用（ここまで）													*/
/********************************************************************************/

#define OLD_SBSW_SIZE			256			///< 旧VLINKSのSB,SB点数
#define PANEL_DEF_SBSIZE		2048		///< PANELの使用するSB点数(default)
#define PANEL_DEF_SWSIZE		2048		///< PANELの使用するSW点数(default)

#ifdef _LINUX
#define PANEL_OM_DEF_SBSIZE		112			///< [NSV6]96->112に拡張OMRON版PANELの使用するSB点数(default)
#define PANEL_OM_DEF_SWSIZE		128			///< 00/10/27 OMRON版PANELの使用するSW点数(default)
#define PANEL_INDEX_HEAD		 90			///< 前回値保管用INDEX registor先頭(SW)
#define PANEL_INDEX_HEAD_OM		 27			///< OMRON専用INDEX registor先頭(SW)
#else /* _LINUX */
#define PANEL_INDEX_HEAD		256			///< INDEX registor先頭(SW)
#endif /* _LINUX */

#define PANEL_INDEX_SIZE		10			///< INDEX size
#define MAX_DLL	10							///<	DLL最大数
#define MAX_ACT_IN_DLL 100					///<	DLL内最大部品数
#define MAX_COMM_LOCAL 6500					///< １画面のローカルデバイス最大
											///< 2003.08.28 NSV5 ｱﾗｰﾑ点数500→1000点に拡張したため,2000→2500に拡張
											///< [NSV6]ｱﾗｰﾑ点数1000→5000点に拡張したため,2500→6500に拡張
#define STATIC_SSIZE	(512+2)				///<  内部変数Sの１点当たりのバイト長
#define MAX_U32_F_1 4294967296.0
#define MAX_U32_F 4294967295.0
#define MAX_S32_F 2147483647.0
#define MIN_S32_F -2147483648.0
#define MAX_U32_I 4294967295UL
#define MAX_S32_I 2147483647UL
#define MIN_S32_I -2147483648UL
#define PEEK_EVENT_TIMES 4

#ifdef	_LINUX
	#define WM_USER_KEY			(WM_USER+0x01000000) 	///<	ダイアログ経由キー入力処理
	#define WM_USER_PAGE		(WM_USER+0x02000000) 	///<	画面切替
	#define WM_USER_HWND 		(WM_USER+0x03000000) 	///<  Keyboard dialogのWindow handle登録
	#define WM_PROJ_MACRO		(WM_USER+0x04000000)	///< Project 定周期マクロ実行
	#define WM_PAGE_MACRO		(WM_USER+0x05000000)	///< Page 定周期マクロ実行
	#define WM_USER_MSGBOX		(WM_USER+0x06000000)	///< 2002.01.15 S.Nakata  ﾒｯｾｰｼﾞBOX再表示要求
	#define WM_USER_NEXTCELL	(WM_USER+0x07000000)	///< 2002.10.01 T.Shimizu 表のセル移動用
	#define WM_USER_ONDELAY		(WM_USER+0x08000000)	///< 2006.10.16 ONディレイ要求
	#define WM_USER_OFFDELAY	(WM_USER+0x09000000)	///< 2006.10.16 OFFディレイ要求
#else //_LINUX
	#define WM_USER_KEY (WM_USER+100)		///<	ダイアログ経由キー入力処理
	#define WM_USER_PAGE (WM_USER+101)		///<	画面切替
	#define WM_USER_HWND (WM_USER+102)		///<  Keyboard dialogのWindow handle登録
	#define WM_PROJ_MACRO (WM_USER+103)		///< Project 定周期マクロ実行
	#define WM_PAGE_MACRO (WM_USER+104)		///< Page 定周期マクロ実行
#endif//_LINUX

#ifdef _LINUX
	#define RUNDLL_DIR TEXT("/h0")			///<	RUN用USERDLLのディレクトリ
#else /* _LINUX*/
	#define RUNDLL_DIR TEXT("RUNDLL")		///<	RUN用USERDLLのディレクトリ
#endif /* _LINUX*/

#define RUNPARTS_DIR TEXT("RUNPARTS")	///<	RUN用PARTSDLLのディレクトリ

#define USER_FUNC_QUIT 		0
#define USER_FUNC_INIT 		1
#define USER_FUNC_TIMER 	2

#define MOUSE_OFF_EVENT 			0				///<	マウス左ボタンOFF
#define MOUSE_ON_EVENT  			1				///<	マウス左ボタンON
#define MOUSE_DBL_EVENT 			2				///<	マウス左ダブルクリック
#define MOUSE_ON_DELAY				3				///<	マウス左ボタンONディレイ
#define MOUSE_OFF_DELAY				4				///<	マウス左ボタンOFFディレイ
#define MOUSE_MOVE_EVENT			5				///<	マウス左ボタン移動（NSV8.10/NS15対応時追加）
#define KEY_ON_EVENT				11				///<	キー
#define WRITE_EVENT					20				///<	文字列など書き込みイベント
#define NEXT_EVENT					30				///<	次検索イベント
#define CURSOR_EVENT				40				///<	カーソル移動イベント
#define RADIO_OFF_EVENT 			90				///<  ラジオボタンOFFイベント
#define PRECHECK_EVENT				91				///<  部品が貼り付けてあるかのチェック
#define PRECHECK_OFF_EVENT			92				///<  部品が貼り付けてあるかのチェック(MOUSE OFFのとき)
#define PRECHECK_EVENT_ON_DELAY		93				///<	ONディレイ対象の部品かチェック
#define PRECHECK_EVENT_OFF_DELAY	94				///<	OFFディレイ対象の部品かチェック(MOUSE OFFのとき)
#define CANCEL_EVENT				100				///<	文字列など書き込みキャンセル
#define CANCEL_EVENT1				101				///<	文字列など書き込みキャンセル(入力中以外のエリアをｸﾘｯｸ)
#define CANCEL_EVENT2				102				///<	文字列など書き込みキャンセル(check有り)(入力中以外のエリアをｸﾘｯｸ)(Base window切換時)
#define CANCEL_EVENT3				103				///<	文字列など書き込みキャンセル(check無し)(入力中以外のエリアをｸﾘｯｸ)(Base window切換時)
#define CANCEL_EVENT4				104				///<	文字列など書き込みキャンセル(check有り)(入力中以外のエリアをｸﾘｯｸ)(Base window切換時)
													///<	PNLStringEnterからの戻り値がマイナスの時は入力を継続する
#define DRAW_OTHERS 3
#define DRAW_FORCE 2					///<	重なる部品描画
#define DRAW_ALL 1						///<	全再描画
#define DRAW_CHANGED 0					///<	変化再描画
#define DRAW_PARTS_ONLY 104				///<	部品のみ全描画　PNLDispAllPage()のみ対応

#define DRAW_PITCHX 8					///<	描画ウィンドウスクロール
#define DRAW_PITCHY 8					///<	描画ウィンドウスクロール
#define DRAW_PAGE_PITCHX 6				///<	描画ウィンドウスクロールページ
#define DRAW_PAGE_PITCHY 6				///<	描画ウィンドウスクロールページ

#define IPPI_COMMAND_GET_PARTS_INFO 0			///<部品情報取得要求
#define IPPI_COMMAND_GET_PARTS_NAME 1			///<部品識別名称取得要求
#define IPPI_COMMAND_READ_PARTS 2				///<部品データのファイル読込み要求
#define IPPI_COMMAND_INIT_PARTS 3				///<部品初期化要求
#define IPPI_COMMAND_QUIT_PARTS 4				///<部品終了処理要求
#define IPPI_COMMAND_SET_DEVICE_DEFAULT 5		///<部品使用デバイス初期化処理要求
#define IPPI_COMMAND_SET_DEVICE_LOCAL 6			///<部品使用ローカルデバイス初期化処理要求
#define IPPI_COMMAND_SET_DEVICE_DATA 7			///<部品使用デバイスモニタ値取得処理
#define IPPI_COMMAND_GET_CAPTION 8				///<現在表示されている銘板文字列取得要求
#define IPPI_COMMAND_GET_INPUTNO 50				///<NSV5:部品の入力フォーカス移動順序取得要求
#define IPPI_COMMAND_IS_TEMPIN 51				///<NSV6:テンポラリ入力項目の確認
#define IPPI_COMMAND_START_TEMPIN 52			///<NSV6:テンポラリ入力対象部品に設定
#define IPPI_COMMAND_IS_CYCLIC 60				///<NSV6:定期発行マクロ確認要求
#define IPPI_COMMAND_DO_CYCLIC 61				///<NSV6:定期発行マクロ実行要求
#define IPPI_COMMAND_CHECK_MOMENTARY 70			///[松下PDP対応] モーメンタリチェック要求 2005.04.26
#define IPPI_COMMNAD_CHECK_INPUTTYPE 71			///[APT05-048]入力方法チェック 2005.10.25
#define IPPI_COMMAND_SET_ALMHISTINFO 72			///[NS700M]松下PDP対応ラダーモニター起動改善

#define IPPI_REFRESH_CHANGED 0					///<値変化による部品再描画要求
#define IPPI_REFRESH_DRAW 1						///<部品再描画処理要求
#define IPPI_REFRESH_OVERLAP 2					///<重ねあわせによる領域再描画処理
#define IPPI_REFRESH_FLICKER_ON 3				///<部品フリッカON描画処理要求
#define IPPI_REFRESH_FLICKER_OFF 4				///<部品フリッカOFFによる描画処理要求
#define IPPI_REFRESH_DRAW_DEVICE 5				///<[NSV700]部品デバイス描画処理要求(SAPのみ)

#define IPPI_EVENT_MOUSE_ON 0					///<部品マウスオンイベント処理要求
#define IPPI_EVENT_MOUSE_OFF 1					///<部品マウスオフイベント処理要求
#define IPPI_EVENT_HOT_KEY 2					///<部品ホットキーイベント処理要求
#define IPPI_EVENT_INPUT_CANCEL 3				///<部品フォーカスキャンセルイベント処理要求
#define IPPI_EVENT_INPUT_END 4					///<部品フォーカス終了イベント処理要求
#define IPPI_EVENT_KEY_INPUT 5					///<部品文字入力処理要求
#define IPPI_EVENT_RADIO_OFF 6					///<部品ラジオグループオフイベント処理要求
#define IPPI_EVENT_PRECHECK  7					///<部品入力有効・無効確認要求
#define IPPI_EVENT_NEXTCELL	 8					///< 表の次セル選択
#define IPPI_EVENT_CURSOR	 9					///< 表の次セル選択
#define IPPI_EVENT_FRAMECHANGE 10				///<フレーム切換イベント
#define IPPI_EVENT_PAGECHANGE 11				///<ページ切換イベント
#define IPPI_EVENT_SENDCMD	 12					// SENDCMDによる命令送信
#define IPPI_EVENT_PRECHECK_ON_DELAY  13		// 部品入力有効・無効確認要求(ディレイON専用)
#define IPPI_EVENT_PRECHECK_OFF_DELAY 14		// 部品入力有効・無効確認要求(ディレイON専用)
#define IPPI_EVENT_CHECK_WITHTOUCHOUT 15		// 同時押し禁止確認要求

#define IPPI_EVENT_COMPULSIVEOFF		90		///<強制ＯＦＦイベント
#define IPPI_EVENT_COMPULSION_RELEASE	91		///<[NSV700] MFに対して強制ＯＦＦイベント

#define IPPI_DLL_INIT		0					///< ユーザＤＬＬの初期化関数呼び出し
#define IPPI_DLL_QUIT		1					///< ユーザＤＬＬの終了関数呼び出し
#define IPPI_DLL_ON_EVENT	2					///< ユーザＤＬＬのMOUSE ON関数呼び出し
#define IPPI_DLL_OFF_EVENT	3					///< ユーザＤＬＬのMOUSE OFF関数呼び出し
#define IPPI_DLL_REFRESH	4					///< ユーザＤＬＬのRefresh関数呼び出し
#define IPPI_DLL_CONFIRM	5					///< ユーザＤＬＬの確認メッセージ関数呼び出し
#define IPPI_DLL_KEY_EVENT  6					///< ユーザＤＬＬのHOT KEY関数呼び出し
#define IPPI_DLL_FLICKER_ON  7					///< ユーザＤＬＬのFlicker On関数呼び出し
#define IPPI_DLL_FLICKER_OFF 8					///< ユーザＤＬＬのFlicker Off関数呼び出し
#define IPPI_DLL_LISTBAR	 9					///< ユーザＤＬＬのList bar関数呼び出し
#define IPPI_DLL_SETDATA	10					///< ユーザＤＬＬのList bar関数呼び出し
#define IPPI_DLL_REFRESHBACK 11					///< ユーザＤＬＬのList bar関数呼び出し
#define IPPI_DLL_ENTRY 12						///< ユーザＤＬＬのFlicker Off関数呼び出し
#define IPPI_DLL_DEFAULT 13						///< ユーザＤＬＬのFlicker Off関数呼び出し

#define MASTER_PAGE_MAX			10				///< Ver660以前マスタページの最大数

#define PNL_DEBUG_LINES 256
#define PNL_DEBUG_LINES_MAX 10000
#define PNL_DEBUG_COLUMN 100
#define THIS_FOPEN_MODE TEXT("rb")

//	ユーザ関数実行メッセージID
enum{
		USERPROC_GETDLLINFONAME			//  1
	,	USERPROC_GETPARTSINFONAME		//  2
	,	USERPROC_INITNAME				//  3
	,	USERPROC_QUITNAME				//  4
	,	USERPROC_REFLESHNAME			//  5
	,	USERPROC_ONEVENTNAME			//  6
	,	USERPROC_OFFEVENTNAME			//  7
	,	USERPROC_FLICKERONNAME			//  8
	,	USERPROC_FLICKEROFFNAME			//  9
	,	USERPROC_CONFIRMNAME 			// 10
	,	USERPROC_LISTBARNAME 			// 11
	,	USERPROC_NEXTCELLNAME 			// 12
	,	USERPROC_POSTQUERYFUNCNAME 		// 13
	,	USERPROC_TIMERNAME 				// 14
	,	USERPROC_DIALOGNAME 			// 15
	,	USERPROC_DRAWNAME 				// 16
	,	USERPROC_BITMAPNAME 			// 17
	,	USERPROC_ENTRY 					// 18
	,	USERPROC_DEFAULT 				// 19
	,	USERPROC_SETDATA 				// 20
	,	USERPROC_REFRESHBACK 			// 21
};

// システム言語複数対応 2001.12.18 T.Shimizu
#define PLACE_BACK_NORMAL   4900		///<	ユーザ画面に戻る時
// [NSV7] コンテンツ機能
#define MAX_OPEN_MASTER_NUM			10 	//	シートの最大オープン数（画面に適用できるシートの最大数）
#define MAX_OPEN_POPUP_NUM			3	//	同時に開けるポップアップの最大値
#define PAGE_ATTRIBUTE_BASE			0	//	ベース画面（setContents引数用）
#define PAGE_ATTRIBUTE_POPUP		1	//	ポップアップ画面（setContents引数用）
#define PAGE_ATTRIBUTE_SHEET		2	//	シート画面（setContents引数用）


//	DLL
#define DRAWDLL TEXT("PNLDRAW.DLL")		///<	描画DLL
#define RCDLL TEXT("RC.DLL")			///<	リソースDLL
#define RCGETMODE "RCDLLGetMode"		///<	OEMモード取得関数
#define RKDLL TEXT("RK.DLL")			///<	仮想キーボードDLL
#define RKDLLKEYBOARD "RKDLLKeyboard"	///<	仮想キーボード表示関数
#define RTKDLL TEXT("RTK.DLL")			///<	仮想テンキーDLL
#define RTKDLLTENKEY "RTKDLLTenKey"		///<	仮想テンキー表示関数
#define EXTVSMMNG TEXT("ESMMng")		///<
#define OEMHALDLL TEXT("OEMHAL.DLL")
#define OEMHALPADONEVENT TEXT("pad_on_event")
#define OEMHALGETRESUMESTATE TEXT("get_resume_state")
#define OEMHALRESETRESUMESTATE TEXT("reset_resume_state")
#define MACRODLL TEXT("MacroRun.Dll")	///<  Macro DLL
#define MACRORUN "RunMacro"				///<  Macro実行関数
#define ALARMDLL TEXT("AlarmRun.Dll")	///<  Alarm DLL
#define ALARMINIT "AlmInit"				///<  Alarm Init実行関数
#define ALARMQUIT "AlmQuit"				///<  Alarm Quit実行関数
#define ALARMCHECK "AlmCheck"			///<  Alarm Check実行関数
#define ALARMSAVE "AlmSave"				///<  Alarm Save実行関数
#define ALARMSET "AlmSetAddress"		///<  Alarm Set実行関数
#define ALARMMSG "AlmGetMessage"		///<  Alarm Get message実行関数
#define ALARMCLEAR "AlmClear"			///<  Alarm Clear実行関数


#define OPELOGDLL TEXT("OpeLogRun.Dll")	///<  [NSV720]Opelog DLL


#define DBLOCKDLL TEXT("DblkRun.Dll")	///<  Data block DLL
#define DBLOCKINIT "DBlockInit"			///<  Data block Init実行関数
#define DBLOCKQUIT "DBlockQuit"			///<  Data block Quit実行関数
#define DBLOCKSET "DBlockSetAddress"	///<  Data block Set実行関数
#define DBLOCKCHECK "DBlockCheck"		///<  Data block Check実行関数
#define DBLOCKACCESS "DBlockAccess"		///<  Data block data access実行関数

//////////////////////////////////////////////////////////////////////////////////////////////////
// 			NS機種番号範囲																		//
//////////////////////////////////////////////////////////////////////////////////////////////////
#define NS_TYPE_NORMAL_MIN	(0)				// 通常のNSシリーズ
#define NS_TYPE_NORMAL_MAX	(99)
#define NS_TYPE_WIN_MIN		(100)			// NSPシリーズ（WindowsRuntime）
#define NS_TYPE_WIN_MAX		(199)
#define NS_TYPE_NSJ_MIN		(200)			// NSJシリーズ
#define NS_TYPE_NSJ_MAX		(299)
#define NS_TYPE_HANDY_MIN	(300)			// ハンディシリーズ
#define NS_TYPE_HANDY_MAX	(399)

//////////////////////////////////////////////////////////////////////////////////////////////////
// 			画面関連定義																		//
//////////////////////////////////////////////////////////////////////////////////////////////////
#define USER_PAGE_COUNT		(4000)			// ﾕｰｻﾞ画面4000枚:0～3999
#define PAGE_USER_MIN		(0)
#define PAGE_USER_MAX		(PAGE_USER_MIN+USER_PAGE_COUNT-1)

#define SHEET_PAGE_COUNT	(10)			// ｼｰﾄ画面10枚:4086～4095
#define PAGE_SHEET_MIN		(4086)
#define PAGE_SHEET_MAX		(PAGE_SHEET_MIN+SHEET_PAGE_COUNT-1)

#define EXTSHEET_COUNT		(32)			// 拡張ｼｰﾄ画面32枚:4096～4127
#define PAGE_EXTSHEET_MIN	(4096)
#define PAGE_EXTSHEET_MAX	(PAGE_EXTSHEET_MIN+EXTSHEET_COUNT-1)

#define SYSMENU_COUNT		(86)			// 既存ｼｽﾃﾑ画面86枚:4000～4085
#define PAGE_SYSMENU_MIN	(4000)
#define PAGE_SYSMENU_MAX	(PAGE_SYSMENU_MIN+SYSMENU_COUNT-1)


#define SYSMENU_TR_ADDR		(1901)			// ｼｽﾃﾑﾒﾆｭｰ表示中ﾌﾗｸﾞ$TR1901ｱﾄﾞﾚｽ
#define SYSMENU_TR_OFFSET	(14)			// ｼｽﾃﾑﾒﾆｭｰ表示中ﾌﾗｸﾞ$TR1901ｱﾄﾞﾚｽの14ビット目

/* システム画面への切り換え方法 */
#define CHG_SYSMENU_SYSTEM	(0)				// システムメニュー内
#define CHG_SYSMENU_2TOUCH	(1)				// ユーザ画面で４隅２点押し
#define CHG_SYSMENU_SW0		(2)				// $SW0
#define CHG_SYSMENU_CMDBTN	(3)				// コマンドボタン

#ifdef _LINUX
#define SBSW_PRIORTY	256			/*	SB/SWﾀｽｸﾌﾟﾗｲｵﾘﾃｨ		*/
#endif

// システム画面番号定義
#define SYS_SCREEN_SAVER_PAGE		4050				/* スクリーンセーバ（システム画面）	*/
#define SYS_MENU_PAGE				4002				/* システムメニュー画面	*/
#define SYS_MENU_POPUP_PAGE_TOP		4046				/* ポップアップ先頭ページ 4046～ */
#define SYS_MENU_POP_CNT			40					/* ポップアップ画面数 */
#define SYS_MENU_POPUP_PAGE_TMP		4046				/* テンポラリキー先頭 */
#define SYS_MENU_POPUP_PAGE			4050				/* ポップアップ用ページ 4050～ */
#define SYS_MENU_PASSWORDSET		4005				/* パスワード設定画面 */
#define SYS_MENU_SAMPLE				4007				/* 画面データ表示画面 */
#define SYS_MENU_SPECIAL			4008				/* 特殊画面 */
#define SYS_MENU_OPELOG1			4013				/* [NSV720]操作ログ画面（発生順）*/
#define SYS_MENU_OPELOG2			4014				/* [NSV720]操作ログ画面（頻度順）*/
#define SYS_MENU_EIP_TAG_CHECK		4505				/* EtherNet/IPタグ照合画面 */
#define SYS_MENU_EIP_TAG_RESULT		4506				/* EtherNet/IPタグ照合結果画面 */
#define SYS_LADDERMON				4036				/* ラダーモニタ */
#define SYS_PROCON_CS				4037				/* プロコン(CSｼﾘｰｽﾞ用) */
#define SYS_PROCON_C				4038				/* プロコン(Cｼﾘｰｽﾞ用) */
#define SYS_DATATRACE				4501				/* PLCデータトレース */
#define SYS_DEVICEMONITOR			4031				/*todo 2008.07.18 [NSV810]ﾃﾞﾊﾞｲｽﾓﾆﾀXGA化*/
#define SYS_SWITCHBOX				4035				/*todo 2008.07.18 [NSV810]ﾃﾞﾊﾞｲｽﾓﾆﾀXGA化(ｽｲｯﾁﾎﾞｯｸｽ)*/
#define SYS_NEX_TS_USER_ERROR			4508			/* NEXトラブルシュータ ユーザ異常画面*/
#define SYS_NEX_TS_USER_LOG				4509			/* NEXトラブルシュータ ユーザログ画面*/
#define SYS_NEX_TS_CTRL_ERROR_MODULE	4510			/* NEXトラブルシュータ コントロール異常モジュール*/
#define SYS_NEX_TS_CTRL_LOG				4511			/* NEXトラブルシュータ コントローラ異常画面*/
#define SYS_NEX_TS_USER_ERROR_NODE		4512			/* NEXトラブルシュータ ユーザ異常ノード一覧画面*/


#define SYS_TENKY_MIN_PAGE1			4051				/* テンキーボード用ページ 4051～ 		*/
#define SYS_TENKY_MAX_PAGE1			4059				/* テンキーボード用ページ 最大4059 		*/ /* 00.9.9 K.Konomi for password */
#define SYS_TENKY_MIN_PAGE2			4060				/* テンキーボード用ページ 4070～ 		*/
#define SYS_TENKY_MAX_PAGE2			4071				/* テンキーボード用ページ最大 4081 		*/
#define SYS_DLG_PAGE				4072				/* ダイアログ用ページ 4063 				*/
#define SYS_POPUP_PAGE				4077				/* システムメニュー内部用ページ 4077	*/
#define SYS_TENSO_PAGE				4026				/* 転送画面 							*/
#define SYS_TENSOKAN_PAGE			4027				/* 転送完了画面							*/
#define SYS_TENSO_DWNLD_PAGE 		4026				///< ダウンロード時
#define SYS_TENSO_UPLD_PAGE 		4028				///< アップロード時
#define SYS_TENSO_IDOL_PAGE 		4025				///< アイドリング時（準備中）
#define SYS_TENSO_FINISH_PAGE 		4027				///< 転送完了時

#define SYS_KEY_FULL				(SYS_MENU_POPUP_PAGE+5)
#define SYS_KEY1_DEC				(SYS_MENU_POPUP_PAGE+9)
#define SYS_KEY1_HEX				(SYS_MENU_POPUP_PAGE+10)
#define SYS_KEY2_DEC				(SYS_MENU_POPUP_PAGE+11)
#define SYS_KEY2_HEX				(SYS_MENU_POPUP_PAGE+12)
#define SYS_KEY3_DEC				(SYS_MENU_POPUP_PAGE+13)
#define SYS_KEY3_HEX				(SYS_MENU_POPUP_PAGE+14)
#define SYS_KEY_FULL_LARGE			(SYS_MENU_POPUP_PAGE+7)
#define SYS_KEY1_DEC_LARGE			(SYS_MENU_POPUP_PAGE+15)
#define SYS_KEY1_HEX_LARGE			(SYS_MENU_POPUP_PAGE+16)
#define SYS_KEY2_DEC_LARGE			(SYS_MENU_POPUP_PAGE+17)
#define SYS_KEY2_HEX_LARGE			(SYS_MENU_POPUP_PAGE+18)
#define SYS_KEY3_DEC_LARGE			(SYS_MENU_POPUP_PAGE+19)
#define SYS_KEY3_HEX_LARGE			(SYS_MENU_POPUP_PAGE+20)
#define SYS_TENKEY_DEC				(SYS_MENU_POPUP_PAGE+1)
#define SYS_TENKEY_HEX				(SYS_MENU_POPUP_PAGE+2)
#define SYS_TENKEY_DEC_LARGE		(SYS_MENU_POPUP_PAGE+3)
#define SYS_TENKEY_HEX_LARGE		(SYS_MENU_POPUP_PAGE+4)
#define SYS_KEY_FULL_PASSWORD		(SYS_MENU_POPUP_PAGE+21)		///< 00.9.9 K.Konomi Password用
#define SYS_TMP_TENKEY_DEC			(SYS_MENU_POPUP_PAGE_TMP+0)		///< テンポラリ入力画面番号
#define SYS_TMP_TENKEY_HEX			(SYS_MENU_POPUP_PAGE_TMP+1)
#define SYS_TMP_TENKEY_DEC_LARGE	(SYS_MENU_POPUP_PAGE_TMP+2)
#define SYS_TMP_TENKEY_HEX_LARGE	(SYS_MENU_POPUP_PAGE_TMP+3)
#define SYS_DATETIME_PAGE			(SYS_MENU_POPUP_PAGE+23)	///< 日付・時刻用画面番号
#define SYS_PASSWORD_PAGE			(SYS_MENU_POPUP_PAGE+22)	///< ﾊﾟｽﾜｰﾄﾞ用画面番号

/* システムのポップアップ画面の日英切り換え対策でLoadStringでタイトルを取得する 2001.12.15 T.Shimizu */
#define SYS_POP_OFFSET				16300

#define SYSMENU_POP_START			4077
#define SYSMENU_POP_END				4085
#define SYS_SWITCHBOX				4035		// SwitchBox画面
#define SYS_CAPTUREDISP				4029		// キャプチャデータ表示画面
#define SYS_TROUBLESHOOT			4402		// トラブルシュータ画面
#define SYS_MEMORY_CARD_TRANSFER	4042		// メモリカード転送挿入確認画面[NSV660]
#define SYS_SPECIAL_SCREEN_NO		4008		// 特殊画面番号
#define SYS_LADDERMONITOR			4036		// [NSV700]ラダーモニタ機能
#define SYS_PROCON_CS				4037		// [NSV700]プロコン機能(CS)
#define SYS_PROCON_C				4038		// [NSV700]プロコン機能(C)
#define SYS_DATATRACE				4501		// [NSV700]データトレース機能
#define SYS_OPELOG_1				4013		// [NSV720]操作ログ　発生順
#define SYS_OPELOG_2				4014		// [NSV720]操作ログ　頻度順
#define SYS_CALIBRATION_TOOL		4507		// [NSV810]NS15 アナログタッチパネル キャリブレーション設定画面

/* NSV5:テンキーサイズ変更用情報 */
#define SYS_TEKEY_NUM_TN1			4046		// TEMPキー10進
#define SYS_TEKEY_NUM_TN2			4047		// TEMPキー16進
#define SYS_TEKEY_NUM_TB1			4048		// TEMPキー10進 (大)
#define SYS_TEKEY_NUM_TB2			4049		// TEMPキー16進 (大)
#define SYS_TEKEY_NUM_NN1			4051		// 標準キー10進
#define SYS_TEKEY_NUM_NN2			4052		// 標準キー16進
#define SYS_TEKEY_NUM_NB1			4053		// 標準キー10進 (大)
#define SYS_TEKEY_NUM_NB2			4054		// 標準キー16進 (大)
#define SYS_TEKEY_STR_N1			4059		// 文字標準キー
#define SYS_TEKEY_STR_N2			4064		// 文字標準キー
#define SYS_TEKEY_STR_B1			4065		// 文字標準キー (大)
#define SYS_TEKEY_STR_B2			4070		// 文字標準キー (大)
#define CHG_TENKEY_SIZEN			38			// 普通のキーボードの変更サイズ
#define CHG_TENKEY_SIZEB			42			// 大きいキーボードの変更サイズ
#define CHG_TENKEY_NS5				25			// NS5用のキーボードの変更サイズ

/* [APT06-064] 2006.12.24 書込み種別情報 */
/// PANEL_RUN_GLOBALのnWriteType,nAddrIndexTypeに使用
enum _WRITE_TYPE{
	WRITE_TYPE_NON = 0,		// 0:書き込み無し
	xx,						// 1:予約
	xxx,					// 2:予約
	WRITE_TYPE_SYNC			// 3:WRITECMEM
};

/// todo . [APT15-021] 操作ログ用画面タイプ定義
typedef enum _OPELOG_PAGE_TYPE{
	OPE_PAGE_ERROR = -1,
	OPE_PAGE_NORMAL = 0,		///< ユーザ画面
	OPE_PAGE_SHEET,				///< シート
	OPE_PAGE_SYSTEM,			///< 既存システム画面
	OPE_PAGE_SYSMENU,			///< システムメニュー画面
	OPE_PAGE_TAGCHECK,			///< タグ照合用画面
}OPELOG_PAGE_TYPE;

///////////////////////////////////////////////////////////////////////////////

#ifdef _WIN32_WCE
#define WS_MINIMIZE 0
#define WS_MAXIMIZE 0
#define WS_THICKFRAME 0
#endif

//	Windows 種類取得マクロ
#ifdef WIN32
	#define IS_WIN32 TRUE
#else
	#define IS_WIN32 FALSE
#endif

#define IS_NT      IS_WIN32 && (BOOL)(GetVersion() < 0x80000000)
#define IS_WIN32S  IS_WIN32 && (BOOL)(!(IS_NT) && (LOBYTE(LOWORD(GetVersion()))<4))
#define IS_WIN95 (BOOL)(!(IS_NT) && !(IS_WIN32S)) && IS_WIN32

enum{
		PARTSINDEX_PB			//  0:	ON/OFFボタン
	,	PARTSINDEX_PBW			//  1:	WORDボタン
	,	PARTSINDEX_PBC			//  2:	コマンドボタン
	,	PARTSINDEX_PL			//  3:	Bitランプ
	,	PARTSINDEX_PLW			//  4:	WORDランプ
	,	PARTSINDEX_LBL			//  5:	ラベル表示
	,	PARTSINDEX_NUM			//  6:	数値表示入力
	,	PARTSINDEX_STR			//  7:	文字列表示入力
	,	PARTSINDEX_ALM			//  8:	アラーム表示
	,	PARTSINDEX_ALH			//  9:	アラーム履歴
	,	PARTSINDEX_DAT			// 10:	日付
	,	PARTSINDEX_TIM			// 11:	時間
	,	PARTSINDEX_BMP			// 12:	ビットマップ表示
	,	PARTSINDEX_LEV			// 13:	レベル表示
	,	PARTSINDEX_ANA			// 14:	アナログメータ
	,	PARTSINDEX_LST			// 15:	リスト表示
	,	PARTSINDEX_LIG			// 16:	折れ線グラフ
	,	PARTSINDEX_SUM			// 17:	サムロータリＳＷ
	,	PARTSINDEX_DTL			// 18:	データログ
	,	PARTSINDEX_DBT			// 19:	データブロックテーブル
	,	PARTSINDEX_VDO			// 20:	ビデオ表示
	,	PARTSINDEX_DEV			// 21:	デバイスライブラリ部品
	,	PARTSINDEX_TMP			// 22:	テンポラリ入力部品
	,	PARTSINDEX_LDR			// 23:	連続線描画部品
	,	PARTSINDEX_MBL			// 24:	マルチファンクション部品
	,	PARTSINDEX_CNT			// 25:	マルチファコンテンツ部品
};

// todo1 [NSV70] コンテンツ機能
typedef struct _CONTENTS_INFO {
	FILE*	fpContents;		//	ファイルポインタ
	WORD	wPageNo;		//	ページ番号
}CONTENTS_INFO, *PCONTENTS_INFO;

/// 開いたコンテンツファイルのファイルポインタを保持しておくための構造体
typedef struct _CONTENTS_PARAMETER {
	CONTENTS_INFO	BaseContents;								//	ベース画面のコンテンツファイルポインタ情報
	CONTENTS_INFO	PopupContents[MAX_OPEN_POPUP_NUM];		//	ポップアップ画面のコンテンツファイルポインタ情報
	CONTENTS_INFO	MasterContents[MAX_OPEN_MASTER_NUM];	//	シートのコンテンツファイルポインタ情報
}CONTENTS_PARAMETER, *PCONTENTS_PARAMETER;

//typedef struct _IPPI_DRAW_PARTS {			//[NSV3 Porting]: redefined here
//	HWND hWnd;
//	HINSTANCE hInst;
//	RECT r;		///<(i)再描画矩形
//	long lDispIndex;
//} IPPI_DRAW_PARTS,*PIPPI_DRAW_PARTS;





////////////////////////////////////////////////////////////////////////////////////
// RUN⇔TrendProc 共通部分　その２
#include "run_tproc2.h"	// Run.hとdlogrun.hの共通部(関数プロトタイプ部分)
////////////////////////////////////////////////////////////////////////////////////






////////////////////////////////////////////////////////////////////////////////////
//	関数プロトタイプ
//===============================================================
//[NSV3 Porting]:: Datalog changes
//===============================================================
#ifdef trendproc
DllExport int WINAPI PNLGetOpenProject(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, _TCHAR *ptcProj);		//[NSV3 Porting]
#else
DllExport void WINAPI PNLGetOpenProject(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, _TCHAR *ptcProj);
#endif
// ※TrendProcでは戻り値int、Runではvoidです


SHORT WINAPI PNLGetTR(void *pHandle,ULONG ulTop, ULONG ulNum,PSHORT psValue);
SHORT WINAPI PNLSetTR(void *pHandle,ULONG ulTop, ULONG ulNum,PSHORT psSend);
// ※TrendProcでは戻り値WORD、Runではshortで、引数は異なります

DllExport int WINAPI PNLSetData(HWND hWnd, PPANEL_DATA ppdOrg, PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal,rect *prectFrame);
// ※TrendProcより、Runは引数が1個多いです





// 以下はRunとTrendProcで全く異なる定義です

int PNLWMCreate(HWND hwnd, UINT message, WPARAM uParam, LPARAM lParam, PPANEL_RUN_WINDOW pprwGlobal);

#ifdef _LINUX
void PNLChildWndProc (const WIN_MSG *message, void *user_data);
#else //_LINUX
LRESULT CALLBACK PNLChildWndProc (	HWND hWnd, UINT message, WPARAM uParam, LPARAM lParam);
#endif //_LINUX

DllExport void WINAPI PNLFrameContinID(PPANEL_RUN_GLOBAL pprgGlobal, ULONG dwMsg);
DllExport void WINAPI PNLChildContinID(PPANEL_RUN_WINDOW pprwGlobal, ULONG dwMsg);
DllExport void WINAPI PNLFrameContinStr(PPANEL_RUN_GLOBAL pprgGlobal, _TCHAR *pszStr);
DllExport void WINAPI PNLChildContinStr(PPANEL_RUN_WINDOW pprwGlobal, _TCHAR *pszStr);
DllExport int  WINAPI PNLFrameYesNoID(PPANEL_RUN_GLOBAL pprgGlobal, ULONG dwMsg);
DllExport int  WINAPI PNLFrameYesNoID2(PPANEL_RUN_GLOBAL pprgGlobal, ULONG dwMsg);
DllExport int  WINAPI PNLChildYesNoID(PPANEL_RUN_WINDOW pprwGlobal, ULONG dwMsg);
DllExport int  WINAPI PNLFrameYesNoStr(PPANEL_RUN_GLOBAL pprgGlobal, _TCHAR *pszStr);
DllExport int  WINAPI PNLChildYesNoStr(PPANEL_RUN_WINDOW pprwGlobal, _TCHAR *pszStr);
DllExport int  WINAPI PNLFrameMessageID(PPANEL_RUN_GLOBAL pprgGlobal, ULONG dwMsg, UINT uiStyle, UINT uiBeep);
DllExport int  WINAPI PNLChildMessageID(PPANEL_RUN_WINDOW pprwGlobal, ULONG dwMsg, UINT uiStyle, UINT uiBeep);
DllExport int  WINAPI PNLFrameMessageStr(PPANEL_RUN_GLOBAL pprgGlobal, _TCHAR *pszStr, UINT uiStyle, UINT uiBeep);
DllExport int  WINAPI PNLChildMessageStr(PPANEL_RUN_WINDOW pprwGlobal, _TCHAR *pszStr, UINT uiStyle, UINT uiBeep);
DllExport int  WINAPI PNLLoadStringGlobal(PPANEL_RUN_GLOBAL pprgGlobal, DWORD dwID, _TCHAR *pszStr);
DllExport int  WINAPI PNLLoadStringWindow(PPANEL_RUN_WINDOW pprwGlobal, DWORD dwID, _TCHAR *pszStr);
DllExport int  WINAPI PNLSelectPage(HWND hWnd, UINT message, WPARAM uParam, LPARAM lParam, PPANEL_RUN_GLOBAL pprgGlobal, int nMode);
DllExport void WINAPI PNLSetWindowStyle(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport void WINAPI PNLSetTitle(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, WORD wMode, WORD wDo);
DllExport void WINAPI PNLSetMenu(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, WORD wMode, WORD wDo);
DllExport void WINAPI PNLSetFullScreen(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, WORD wMode, WORD wDo);
DllExport void WINAPI PNLCreateCommand(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport void WINAPI PNLCloseCommand(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport int  WINAPI PNLInputPassword(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, WORD nPassword, rect *psBounds, rect *prectFrame);
/* [NS] 2014.09.16 パスワードの間接指定対応 */
DllExport BOOL WINAPI PNLGetIndirectPasswordData(void *pHandle, PPANEL_RUN_GLOBAL pprgGlobal);

#ifndef _LINUX
void PNLDialogAbout(HWND hWnd, UINT message, WPARAM uParam, LPARAM lParam, PPANEL_RUN_GLOBAL pprgGlobal);

DllExport void WINAPI PNLLeftMouseDble(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, int nMode);
DllExport void WINAPI PNLChangeTitle(HWND hWnd, UINT message, WPARAM uParam, LPARAM lParam, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport void WINAPI PNLChangeMenu(HWND hWnd, UINT message, WPARAM uParam, LPARAM lParam, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport void WINAPI PNLChangeFullScreen(HWND hWnd, UINT message, WPARAM uParam, LPARAM lParam, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport void WINAPI PNLSetCursorMode(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal, WORD wMode);
DllExport void WINAPI PNLChangeCursorMode(HWND hWnd, UINT message, WPARAM uParam, LPARAM lParam, PPANEL_RUN_WINDOW pprwGlobal);
#endif


#ifndef	_LINUX
ATOM MyRegisterClass(CONST WNDCLASSW *lpwc);
#endif

DllExport void WINAPI PNLProjToGlobal(PPANEL_RUN_GLOBAL pprgGlobal);
DllExport int WINAPI PNLReadVlinks(PPANEL_RUN_GLOBAL pprgGlobal, int nPC);

#ifndef	_LINUX
DllExport WORD  WINAPI PNLGetSB(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC);
DllExport WORD  WINAPI PNLGetSW(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC);
DLLExport int   WINAPI PNLGetLocalStaticMem(PPANEL_RUN_GLOBAL pprgGlobal,int nMemNo,long lAdrs,void *p,int nByteLen);
DLLExport int   WINAPI PNLSetLocalStaticMem(PPANEL_RUN_GLOBAL pprgGlobal,int nMemNo,long lAdrs,void *p,int nByteLen);
DllExport long  WINAPI PNLGetSWLong(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC);
DllExport long  WINAPI PNLGetCWLong(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC);
DllExport unsigned long WINAPI PNLGetCWULong(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC);
DllExport float WINAPI PNLGetCWFloat(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC);
DllExport void  WINAPI PNLGetCWStringU(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, long lLen, _TCHAR *pszData, int nPC);
DllExport void  WINAPI PNLGetCWStringM(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, long lLen, char *pszData, int nPC);
DllExport int   WINAPI PNLSetSB(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, WORD wData, int nPC);
DllExport int   WINAPI PNLSetSW(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, WORD wData, int nPC);
DllExport int   WINAPI PNLSetSWLong(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, long lData, int nPC);
DllExport int   WINAPI PNLSetSWBit(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, WORD wData, int nPC);
DllExport int   WINAPI PNLSetCWBit(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, WORD wData, int nPC);
DllExport int   WINAPI PNLSetCWLong(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, long lData, int nPC);
DllExport int   WINAPI PNLSetCWULong(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, unsigned long ulData, int nPC);
DllExport int   WINAPI PNLSetCWFloat(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, float fData, int nPC);
DllExport int   WINAPI PNLSetCWStringU(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, unsigned long ulLen, _TCHAR *pszData, int nPC);
DllExport int   WINAPI PNLSetCWStringM(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, unsigned long lLen, char *pszData, int nPC);
DllExport int   WINAPI PNLGetAndResetCB(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrsm, int nPC);
DllExport int   WINAPI PNLReverseCB(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrsm, int nPC);
#endif

DLLExport short WINAPI PNLWriteLocalDev(PPANEL_RUN_GLOBAL pprgGlobal, int nPC, int nCM,PADDRESS_NUM paddressV, void *pVal,long lPoints,long lOffset,bool noRetry);
DLLExport short WINAPI PNLWriteTagDevice(PPANEL_RUN_GLOBAL pprgGlobal, int nPC, int nCM,PADDRESS_NUM paddressV, void *pVal,long lPoints,long lOffset,bool noRetry);
DLLExport short WINAPI PNLReadLocalDev(PPANEL_RUN_GLOBAL pprgGlobal, int nPC, int nCM,PADDRESS_NUM paddressV, void *pVal,long lPoints,long lOffset,bool noRetry);
DLLExport short WINAPI PNLReadTagDevice(PPANEL_RUN_GLOBAL pprgGlobal, int nPC, int nCM,PADDRESS_NUM paddressV, void *pVal,long lPoints,long lOffset,bool noRetry);

DllExport WORD  WINAPI PNLGetCB(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC);
DllExport void  WINAPI PNLGetCW(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, unsigned long ulSize, void *pData, int nPC);
DllExport WORD  WINAPI PNLGetCWWord(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC);
DllExport short WINAPI PNLGetCWShort(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC);

DllExport int   WINAPI PNLSetCB(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, WORD wData, int nPC);
DllExport int   WINAPI PNLSetCW(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, unsigned long ulSize, void *pData, int nPC);

DllExport int   WINAPI PNLSetCWWord(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, WORD wData, int nPC);
DllExport int   WINAPI PNLSetCWShort(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, short sData, int nPC);

DllExport int   WINAPI PNLReopenVlinks(PPANEL_RUN_GLOBAL pprgGlobal, int nPC, int nPlace);
DllExport int   WINAPI PNLRetryConfirm(PPANEL_RUN_GLOBAL pprgGlobal, int nPC, ULONG rc, int nPlace);
DllExport int   WINAPI PNLRetryConfirm2(PPANEL_RUN_GLOBAL pprgGlobal, int nPC, ULONG rc, int nPlace, DWORD dwID);
DllExport int   WINAPI PNLPageDlg(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal);
DllExport void  WINAPI PNLDebug(void);
DllExport int   WINAPI PNLCloseProjConfirm(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, int nMode);

DllExport ULONG WINAPI PNLGetVlinksBuf(PPANEL_RUN_GLOBAL pprgGlobal, int nPC);
DllExport void  WINAPI PNLReleaseVlinksBuf(PPANEL_RUN_GLOBAL pprgGlobal, int nPC);
DllExport void  WINAPI PNLCommTimerProc(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport void  WINAPI PNLUserTimerProc(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport void  WINAPI PNLFrameContinIDUlong(PPANEL_RUN_GLOBAL pprgGlobal, ULONG dwMsg, ULONG ulCode);
DllExport int   WINAPI PNLRetryConfirmMes(PPANEL_RUN_WINDOW pprwGlobal, int nPC, int nCM, ULONG rc, int nPlace);
DllExport int   WINAPI PNLRetryConfirmMes2(PPANEL_RUN_WINDOW pprwGlobal, int nPC, int nCM, ULONG rc, int nPlace, DWORD dwID);
DllExport void  WINAPI PNLMessTimerProc(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal,short nType);
DllExport int   WINAPI PNLKeyboard(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, WORD wType, rect *prBounds, rect *prectFrame);
DllExport int   WINAPI PNLTenKeyboard(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, WORD wType, rect *prBounds, rect *prectFrame, _TCHAR *pszUpper, _TCHAR *pszLower);
DllExport void  WINAPI PNLSplitProjectPath( LPTSTR prjpath, LPTSTR prjname, LPCTSTR fpath );
DllExport void  WINAPI PNLSplitProjectPath( LPSTR prjpath, LPSTR prjname, LPSTR fpath );

DllExport int   WINAPI PNLKeyDown(HWND hWnd, WPARAM uParam, LPARAM lParam,  PPANEL_RUN_WINDOW pprwGlobal);
DllExport void  WINAPI PNLChar(HWND hWnd, WPARAM uParam, LPARAM lParam, PPANEL_RUN_WINDOW pprwGlobal);
DllExport int   WINAPI PNLDialogKey(HWND hWnd, WPARAM uParam, LPARAM lParam, PPANEL_RUN_WINDOW pprwGlobal);
DllExport int   WINAPI PNLStringEnter(PPANEL_RUN_WINDOW pprwGlobal, int nMode);
DllExport void  WINAPI PNLDispInputString(PPANEL_RUN_WINDOW pprwGlobal, PPANEL_DATA ppdOrg, rect *prectFrame, PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,short nStatus);
DllExport void  WINAPI PNLSetInputMode(PPANEL_RUN_WINDOW pprwGlobal);
DllExport void  WINAPI PNLInputString(PPANEL_RUN_WINDOW pprwGlobal, _TCHAR tcKey);

#ifndef	_LINUX
DllExport void  WINAPI PNLHotkey(PPANEL_RUN_WINDOW pprwGlobal, ULONG ulHotkey);
DllExport void  WINAPI PNLChangeCaptionMode(HWND hWnd, UINT message, WPARAM uParam, LPARAM lParam, PPANEL_RUN_WINDOW pprwGlobal);
DllExport void  WINAPI PNLSetPanelTest(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal);
#endif

/// APT02-007(2) PNLPageEndにパラメータを追加する(通信設定領域解放有無)
DllExport void  WINAPI PNLPageEnd(PPANEL_RUN_WINDOW pprwGlobal, long lStopMon);
DllExport void  WINAPI PNLFrameEnd(PPANEL_RUN_WINDOW pprwGlobal);
DllExport int   WINAPI PNLFrameStart(PPANEL_RUN_WINDOW pprwGlobal);
DllExport void  WINAPI PNLFrameContinIDUlong2(PPANEL_RUN_GLOBAL pprgGlobal, ULONG dwMsg, ULONG ulCode, ULONG ulCOde2);
          void  WINAPI PNLCommEnd(PPANEL_RUN_WINDOW pprwGlobal);

DllExport short WINAPI PNLGetLocalDouble(PPANEL_RUN_WINDOW pprwGlobal, int nPC, int nCM, WORD wNum, double *pdData);
DllExport void  WINAPI PNLDispAllPage(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal, int nType, RECT *prectClip);
DllExport void  WINAPI PNLDispAllProj(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, int nType);
DllExport void  WINAPI PNLSetCaption(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal, WORD wMode);
DllExport void  WINAPI PNLDispBak(HWND hWnd, AGSWINDOW_SYS *agsGS, PPANEL_DATA ppdOrg, PPANEL_RUN_WINDOW pprwGlobal, rect *prectFrame);
DllExport long  WINAPI PNLDisp(HWND hWnd, AGSWINDOW_SYS *agsGS, PPANEL_DATA ppdOrg, PPANEL_RUN_GLOBAL pprgGlobal, int nType, rect *prectFrame, PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,int lDispIndex);
DllExport int   WINAPI PNLLoadUserDll(PPANEL_RUN_GLOBAL pprgGlobal);
DllExport void  WINAPI PNLReleaseUserDll(ULONG *pulDllNum, PPANEL_DLL_INFO *pppdiDll);
DllExport void  WINAPI PNLOffsetRect(rect *Org, rect *Dest, rect *Frame);
DllExport void  WINAPI PNLUserDllErr(PPANEL_RUN_GLOBAL pprgGlobal, DWORD dwID, _TCHAR *ptcName, _TCHAR *pszFunc, short sErr);
DllExport void  WINAPI PNLFrameContinIDTchar(PPANEL_RUN_GLOBAL pprgGlobal, ULONG dwMsg, _TCHAR *ptcStr);

#ifndef	_LINUX
void *PNLQueryProc(WORD *wType, WORD *wNum);
#endif

void *PNLSetUserFuncProc(HINSTANCE hInstanceDll, _TCHAR *pszActName, _TCHAR *pszAct);

#ifdef	_LINUX
DllExport void WINAPI PNLUserDllParts(PPANEL_RUN_WINDOW pprwGlobal, PPANEL_DATA ppdOrg, WORD wType, rect *prectFrame, PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY, TIMESTAMP *pftNow);
#else //_LINUX
DllExport void WINAPI PNLUserDllParts(PPANEL_RUN_WINDOW pprwGlobal, PPANEL_DATA ppdOrg, WORD wType, rect *prectFrame, PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY, FILETIME *pftNow);
#endif //_LINUX

DllExport void WINAPI PNLUserDllPartsInit(PPANEL_RUN_WINDOW pprwGlobal);
DllExport void WINAPI PNLUserDllPartsQuit(PPANEL_RUN_WINDOW pprwGlobal);
DllExport short WINAPI PNLUserPartsInit(PPANEL_RUN_WINDOW pprwGlobal, PPANEL_DATA ppdOrg, _TCHAR *pszDll, rect *prectFrame, PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,int nMessageType, void *lPrame);
DllExport short WINAPI PNLUserPartsQuit(PPANEL_RUN_WINDOW pprwGlobal, PPANEL_DATA ppdOrg, char *pcLib,    rect *prectFrame, PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,int nMessageType, void *lPrame);
DllExport void WINAPI PNLFrameContinIDTchar2(PPANEL_RUN_GLOBAL pprgGlobal, ULONG dwMsg, _TCHAR *ptcStr1, _TCHAR *ptcStr2);
DllExport void WINAPI PNLUserDllActErr(PPANEL_RUN_GLOBAL pprgGlobal, DWORD dwID, _TCHAR *ptcName, _TCHAR *ptcAct, short sErr);
DllExport void WINAPI PNLUserDllActErr(PPANEL_RUN_GLOBAL pprgGlobal, DWORD dwID, PPANEL_DLL_INFO ppdiDll, char *pcLib, _TCHAR *pszFunc, short sErr);
DllExport int WINAPI PNLMouseLeft(HWND hWnd, UINT message, WPARAM uParam, LPARAM lParam, PPANEL_RUN_WINDOW pprwGlobal, WORD wType);

DllExport short WINAPI PNLChangeEventCode(WORD wInternal);
DllExport int WINAPI PNLWriteAddress(PPANEL_RUN_WINDOW pprwGlobal, PADDRESS_NUM paddressV, ULONG ulData, WORD wNum);
DllExport int WINAPI PNLWriteTag(PPANEL_RUN_WINDOW pprwGlobal, PADDRESS_NUM paddressV, ULONG ulData, WORD wNum, int nDataType );
DllExport void WINAPI PNLCommandLine(PPANEL_RUN_GLOBAL prgGlobal, LPTSTR pszCmd);
DllExport long WINAPI PNLGetPanelScreenComment(_TCHAR *pszPath, short nNumber, _TCHAR *comment);
DllExport void WINAPI PNLLoadList(PPANEL_DATA ppdOrg, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport void WINAPI PNLLoadUserList(PPANEL_DATA ppdOrg, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport int WINAPI PNLLoadString(PPANEL_DATA ppdOrg, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport int WINAPI PNLLoadUserString(PPANEL_DATA ppdOrg, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport int WINAPI PNLLoadTime(PPANEL_DATA ppdOrg, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport int WINAPI PNLLoadUserTime(PPANEL_DATA ppdOrg, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport int WINAPI PNLLoadDate(PPANEL_DATA ppdOrg, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport int WINAPI PNLLoadUserDate(PPANEL_DATA ppdOrg, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport void WINAPI PNLGenRect2Rect(rect *Org, RECT *Dest);
DllExport void WINAPI PNLSetDlgPos(HWND hwnd, RECT *prTg);
DllExport int WINAPI PNLFrameYesNoIDTchar(PPANEL_RUN_GLOBAL pprgGlobal, ULONG dwMsg, _TCHAR *ptcStr);
DllExport double WINAPI PNL_LINT2double(   LONGLONG  ll );
DllExport double WINAPI PNL_ULINT2double( ULONGLONG ull );
DllExport double WINAPI  PNLIsNumrDouble(PNUM_NUM_RUN pnumrV);
DllExport double WINAPI PNLIsNumDouble(PNUM_NUM pnumV);
DllExport int WINAPI PNLIsNumrSet(PNUM_NUM_RUN pnumrV);
DllExport int WINAPI PNLWriteAddressNum(PPANEL_RUN_WINDOW pprwGlobal, PADDRESS_NUM paddressV, PNUM_NUM pnumV, WORD wNum);
DllExport int WINAPI PNLWriteAddressNumTag(PPANEL_RUN_WINDOW pprwGlobal, PADDRESS_NUM paddressV, PNUM_NUM pnumV, WORD wNum, int nDataType );
DllExport int WINAPI PNLGetFileText(void *pvBuf, _TCHAR *ptcPath, _TCHAR *ptcTextFile, WORD wPage, WORD wLines, WORD wLength, WORD wType);
DllExport void WINAPI PNLRect2GenRect(RECT *Org, rect *Dest);

#ifndef _LINUX
DllExport void WINAPI PNLPaswordDialogKey(HWND hWnd, WPARAM uParam, LPARAM lParam, PPANEL_RUN_GLOBAL pprgGlobal, DWORD dwID);
DllExport void WINAPI PNLPasswordKeyboard(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, WORD wType, RECT *prErea, DWORD dwID);
#endif

DllExport int WINAPI PNLInputTime(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, WORD wType, SYSTEMTIME *stNew, rect *prBounds, rect *prectFrame);

DllExport void WINAPI PNLSetHistory(PPANEL_RUN_WINDOW pprwGlobal, WORD wNewPage);
DllExport int WINAPI PNLGetLastHistory(PPANEL_RUN_WINDOW pprwGlobal);
DllExport int WINAPI PNLGetNextHistory(PPANEL_RUN_WINDOW pprwGlobal);
DllExport void WINAPI PNLGetLimitText(PPANEL_RUN_GLOBAL pprgGlobal, WORD nMode, PPANEL_DATA ppdOrg, WORD nAdrType, WORD nNumType, WORD nSign, WORD nCardinal, _TCHAR *pszStr);
DllExport void WINAPI PNLContinID(HWND hWnd, HINSTANCE hInst, _TCHAR *pszTitle, ULONG dwMsg);
DllExport int WINAPI PNLMessageID(HWND hWnd, HINSTANCE hInst, _TCHAR *pszTitle, ULONG dwMsg, UINT uiStyle, UINT uiBeep);
DllExport int WINAPI PNLMessageStr(HWND hWnd, HINSTANCE hInst, _TCHAR *pszTitle, _TCHAR *pszStr, UINT uiStyle, UINT uiBeep);
DllExport int WINAPI PNLCheckInputTime(PPANEL_RUN_GLOBAL pprgGlobal, SYSTEMTIME *pstInput, _TCHAR *pszStr);
DllExport int WINAPI PNLCheckInputDate(PPANEL_RUN_GLOBAL pprgGlobal, SYSTEMTIME *pstInput, _TCHAR *pszStr);
DllExport short WINAPI PNLLoadUserDef(PPANEL_DATA ppdOrg, PPANEL_RUN_GLOBAL pprgGlobal, int nMode);

#ifdef	_LINUX
DllExport void WINAPI PNLUserDllPartsQuitTimer(PPANEL_RUN_WINDOW pprwGlobal, TIMESTAMP *pftNow);
#else //_LINUX
DllExport void WINAPI PNLUserDllPartsQuitTimer(PPANEL_RUN_WINDOW pprwGlobal, FILETIME *pftNow);
#endif //_LINUX

DllExport void WINAPI PNLRadioAllCheck(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal, PPANEL_DATA ppdOrg, WORD nRadio);
DllExport void WINAPI PNLBlinkDeviceCheck(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal,
#ifdef	_LINUX
								TIMESTAMP *pftNow);
#else //_LINUX
								FILETIME *pftNow);
#endif //_LINUX

DllExport void WINAPI PNLDrawSetCursor(PPANEL_RUN_WINDOW pprwGlobal, HWND hWnd, PPANEL_DATA ppdOrg, WORD nMode);
DllExport int WINAPI PNLMouseRight(HWND hWnd, UINT message, WPARAM uParam, LPARAM lParam, PPANEL_RUN_WINDOW pprwGlobal, WORD wType);
DllExport void WINAPI PNLCursorKeyDown(ULONG ulKey, PPANEL_RUN_WINDOW pprwGlobal, int nType);
DllExport WORD WINAPI PNLGetFramePage(PPANEL_DATA ppdOrg, PPANEL_RUN_WINDOW pprwGlobal, short nUpdate);
DllExport int WINAPI PNLQueryFramePageInputAll(PPANEL_RUN_WINDOW pprwGlobal, PPANEL_DATA ppdOrg, int nMode);
DllExport void WINAPI PNLChangeWaitFramePageAll(PPANEL_RUN_WINDOW pprwGlobal);
DllExport void WINAPI PNLCursorDisp(PPANEL_RUN_WINDOW pprwGlobal);
int WINAPI PNLSearchInputPos(PPANEL_RUN_WINDOW pprwGlobal,short nType);
DllExport int PNLSetFirstFocus( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal, WORD wID );
DllExport int WINAPI PNLLoadCMDll(PPANEL_RUN_GLOBAL pprgGlobal, int nCM);
DllExport void WINAPI PNLCloseCMDll(PPANEL_RUN_GLOBAL pprgGlobal, int nCM);

DllExport short WINAPI PNLUserPartsFlickerOnOff(PPANEL_RUN_WINDOW pprwGlobal,
			PPANEL_DATA ppdOrg, char *pcLib, rect *prectFrame, PPANEL_DATA ppdTable,
			WORD wCellX, WORD wCellY, WORD wMode, void *pvGenifa,int nMessageType,void *lParam);

DllExport int WINAPI PNLUserNextCell(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_DLL_INFO ppdiDll,
			char *pcInfo, PPANEL_DATA ppdOrg, rect *prectFrame,
			PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,
			WORD *pwNewCellX, WORD *pwNewCellY,int nMessageType, void *lPrame);

DllExport int WINAPI PNLDispUserListBar(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_DLL_INFO ppdiDll,
			char *pcInfo, PPANEL_DATA ppdOrg, rect *prectFrame,
			PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,
			short nRow, short nOldRow,
			void *pvGenifa, WORD wDrawType,int nMessageType, void *lPrame);

DllExport int WINAPI PNLDebugWindow(PPANEL_RUN_GLOBAL pprgGlobal);
DllExport int WINAPI PNLDebugWindowText(PPANEL_RUN_GLOBAL pprgGlobal, _TCHAR *ptcString);
DllExport int WINAPI PNLDebugWindowTextTime(PPANEL_RUN_GLOBAL pprgGlobal, _TCHAR *ptcString);
DllExport int WINAPI PNLDebugWindowTextID(PPANEL_RUN_GLOBAL pprgGlobal, int nMode, int iRet, _TCHAR *pszProc, char *pcLib, SYSTEMTIME *pstNow, SYSTEMTIME *pstOld, ULONG ulSequence);
DllExport int WINAPI PNLTraceSetting(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport void WINAPI PNLTraceStart(PPANEL_RUN_GLOBAL pprgGlobal, int nMode);

DllExport short WINAPI PNLSetLocalDouble(PPANEL_RUN_WINDOW pprwGlobal, int nPC, int nCM, PADDRESS_NUM paddressV, WORD wNum, double *pdData);
DllExport int WINAPI PNLReadReceiveOnly(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal, PPANEL_RUN_GLOBAL pprgGlobal, int nPC, PPANEL_VLK_MSG ppvmMsg);
DllExport int WINAPI PNLWriteSend(PPANEL_RUN_WINDOW pprwGlobal, PPANEL_RUN_GLOBAL pprgGlobal, int nPC, PPANEL_VLK_MSG ppvmMsg);
DllExport int WINAPI PNLWriteReceive(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal, PPANEL_RUN_GLOBAL pprgGlobal, int nPC, PPANEL_VLK_MSG ppvmMsg);
DllExport int WINAPI PNLWriteSendMsg(PPANEL_RUN_WINDOW pprwGlobal, int nPC, PPANEL_VLK_MSG ppvmMsg);
DllExport int WINAPI PNLWriteReceiveMsg(PPANEL_RUN_WINDOW pprwGlobal, int nPC,PPANEL_VLK_MSG ppvmMsg);
DllExport int WINAPI PNLMemWriteReceiveMsg(PPANEL_RUN_WINDOW pprwGlobal, int nPC,PPANEL_VLK_MSG ppvmMsg);
DllExport int WINAPI PNLReadReceiveMsg(PPANEL_RUN_WINDOW pprwGlobal, int nPC, PPANEL_VLK_MSG ppvmMsg,void *pVal,int nRecvLen);
DllExport void WINAPI PNLSetWindowTitle(PPANEL_RUN_GLOBAL pprgGlobal);
DllExport void WINAPI PNLDispClip(HWND hWnd, AGSWINDOW_SYS *agsGS, PPANEL_DATA ppdOrg, PPANEL_RUN_WINDOW pprwGlobal, rect *prectFrame);
DllExport int WINAPI PNLSetListSelString(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_DATA ppdOrg, ULONG ulSelNum);
DllExport BOOL WINAPI  PNLSetWindowOrgEx(HDC hdc, int x, int y, LPPOINT lppt);
DllExport void WINAPI PNLSetSign(PPANEL_RUN_WINDOW pprwGlobal, _TCHAR tcKey);
DllExport int WINAPI PNLCheckPriod(PPANEL_RUN_WINDOW pprwGlobal);

// [NSV810] NS15 性能改善 重なり描画情報を渡す
DllExport void WINAPI PNLDispAllPageRect(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal, AGSWINDOW_SYS *agsGS, rect *prBounds, rect *prFrameRect, void* pOverlapParts,long lDispIndex);
DllExport void WINAPI PNLReadAndDraw(PPANEL_RUN_GLOBAL pprgGlobal);
DllExport void WINAPI PNLGetAgs(PPANEL_RUN_WINDOW pprwGlobal);
DllExport void WINAPI PNLReleaseAgs(PPANEL_RUN_WINDOW pprwGlobal);

DllExport void WINAPI PNLAdr2LocalEx(WORD *pwLocalNum, PADDRESS_NUM paddressV, int nCM,
				ULONG *pulCount, ULONG *pulSize, PPANEL_RUN_GLOBAL pprgGlobal,
				PRECV_MON prmVal, PENT_MON_HOST pemhLocal,long lOffset, int nDataType );
DllExport void WINAPI PNLAdr2LocalAddressEx(WORD *pwLocalNum, PADDRESS_NUM paddressV, int nCM,
				ULONG *pulCount, ULONG *pulSize, PPANEL_RUN_GLOBAL pprgGlobal,
				PRECV_MON prmVal, PENT_MON_HOST pemhLocal,long lOffset);

DllExport int WINAPI PNLLoadPartsDll( PPANEL_RUN_GLOBAL pprgGlobal, int nPlace );
DllExport int WINAPI PNLReceiveMonSmem(PPANEL_RUN_WINDOW pprwGlobal, int nPC);
DllExport int WINAPI PNLReadReceiveSmem(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal, PPANEL_RUN_GLOBAL pprgGlobal, int nPC, PPANEL_VLK_MSG ppvmMsg);

int WINAPI PNLPartsInit( PPANEL_RUN_WINDOW pprwGlobal );
void WINAPI PNLPartsQuit( PPANEL_RUN_WINDOW pprwGlobal );
long WINAPI PNLLoadScreenData( PPANEL_RUN_GLOBAL pprgGlobal, _TCHAR *pszPath, short nNumber, PAGE_FILE_HEAD **ppPageHead, PANEL_DATA ***pppPanelData, int nMode,int nOnlyHead);

short WINAPI PNLEvent(HWND hWnd, PPANEL_DATA ppdOrg, PPANEL_RUN_WINDOW pprwGlobal,
			int nType, point *ptMouse, WORD wKey, rect *prectFrame,
			PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,short sRetType);
short WINAPI PNLEventFrame(HWND hWnd, PPANEL_DATA ppdOrg,
			PPANEL_RUN_WINDOW pprwGlobal, int nType, point *ptMouse,
			WORD wKey, rect *prectFrame,
			PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,short sRetType);
short WINAPI PNLEventTable(HWND hWnd, PPANEL_DATA ppdOrg,
			PPANEL_RUN_WINDOW pprwGlobal, int nType, point *ptMouse,
			WORD wKey, rect *prectFrame,
			PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,short sRetType);
int WINAPI PNLDispSetCaption(PPANEL_RUN_GLOBAL pprgGlobal, PADDRESS_NUM padnumData,  _TCHAR *pszBuf, int szAddString);
int WINAPI PNLEventUser(HWND hWnd, PPANEL_DATA ppdOrg,
			PPANEL_RUN_WINDOW pprwGlobal, int nType, point *ptMouse,
			WORD wKey, rect *prectFrame,
			PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY);
int WINAPI PNLDispUserReflesh(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_DLL_INFO ppdiDll,
			char *pcInfo, PPANEL_DATA ppdOrg, rect *prectFrame,
			PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,
			void *pvGenifa, WORD wDrawType,int nMessageType, void *lPrame);
int WINAPI PNLDispUserOnEvent(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_DLL_INFO ppdiDll,
			char *pcInfo, PPANEL_DATA ppdOrg, int nType, point *ptMouse,
			WORD wKey, rect *prectFrame,
			PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,int nMessageType, void *lPrame);
int WINAPI PNLDispUserOffEvent(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_DLL_INFO ppdiDll,
			char *pcInfo, PPANEL_DATA ppdOrg, int nType, point *ptMouse,
			WORD wKey, rect *prectFrame,
			PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,int nMessageType, void *lPrame);
int WINAPI PNLDispUserConfirm(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_DLL_INFO ppdiDll,
			char *pcInfo, PPANEL_DATA ppdOrg, rect *prectFrame,
			PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,int nMessageType, void *lPrame);
int WINAPI PNLHardCopy(PPANEL_RUN_WINDOW pprwGlobal, _TCHAR *pszTtl, _TCHAR *pszDateTime);
int WINAPI PNLInitDatalog(PPANEL_RUN_GLOBAL pprgGlobal);
void WINAPI PNLEndDatalog(PPANEL_RUN_GLOBAL pprgGlobal);
// todo NS [APT15-021]操作ログシート対応 nPara4追加（シートNo用）
void WINAPI PNLAddDatalog(PPANEL_RUN_GLOBAL pprgGlobal,short nType,short nPara0,short nPara1,short nPara2,short nPara3,short nPara4);
int WINAPI PNLSaveDatalog(PPANEL_RUN_GLOBAL pprgGlobal,short nType);
void WINAPI PNLSaveAlarmData(PPANEL_RUN_GLOBAL pprgGlobal,void *pAlarmData);
int WINAPI PNLLoadAlarm(PPANEL_RUN_GLOBAL pprgGlobal);
void WINAPI PNLRleaseAlarm(PPANEL_RUN_GLOBAL pprgGlobal);

#ifdef	_LINUX
void WINAPI PNLAlarmDeviceCheck(PPANEL_RUN_WINDOW pprwGlobal,TIMESTAMP *fTime);
#else //_LINUX
void WINAPI PNLAlarmDeviceCheck(PPANEL_RUN_WINDOW pprwGlobal,FILETIME *fTime);
#endif //_LINUX

void WINAPI PNLResetLocalIndexFlag(void);
int WINAPI PNLGetLocalIndexFlag(void);
int WINAPI PNLDispUserEntry(  PPANEL_RUN_GLOBAL,PPANEL_DLL_INFO,char*,PPANEL_DATA,rect*, PPANEL_DATA,WORD,WORD,PANEL_USER_DLL*);
int WINAPI PNLDispUserDefault(PPANEL_RUN_GLOBAL,PPANEL_DLL_INFO,char*,PPANEL_DATA,rect*, PPANEL_DATA,WORD,WORD,PANEL_USER_DLL*);

// シート画面情報の読み込み
long WINAPI PNLLoadMasterData( PPANEL_RUN_GLOBAL pprgGlobal, _TCHAR *pszPath, short nNumber, PAGE_FILE_HEAD **ppPageHead, PANEL_DATA ***pppPanelData,int nMode, int nAllPartsNum );
void WINAPI PNLSetDataAllPageDefaultReset(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal);
int WINAPI PNLDispUserSetData(PPANEL_RUN_GLOBAL,PPANEL_DLL_INFO,char*,PPANEL_DATA,rect*, PPANEL_DATA,WORD,WORD,int nMessageType, void *lPrame);
void PNLDoCyclicPageMacro(void *param);
void PNLDoCyclicProjectMacro(void *param);
void PNLDoTimeEventProjectMacro(void *param);
long PNLDoPartsOperation(PPANEL_DATA *pppdPage,short nType,short nID,PPANEL_RUN_WINDOW pprwGlobal,void *pPara1,void *pPara2);
int WINAPI PNLGetAndResetSB(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC);
void WINAPI PNLLoadOemDll( PPANEL_RUN_GLOBAL pprgGlobal );
void WINAPI PNLReleaseOemDll( PPANEL_RUN_GLOBAL pprgGlobal );

// T.Sota ｲﾍﾞﾝﾄ追加
void WINAPI PNLChangePageEvent( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal, PPANEL_DATA ppdOrg, int nType, rect *prectFrame, PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY );
void WINAPI	PNLChangePage( PPANEL_RUN_WINDOW pprwGlobal, PPANEL_DATA *ppnlData, int nMaxParts, int nType );
int WINAPI PNLDispUserRefleshBack(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_DLL_INFO ppdiDll,
			char *pcInfo, PPANEL_DATA ppdOrg, rect *prectFrame,
			PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,
			void *pvGenifa, WORD wDrawType,int nMessageType,void *lParam);
int WINAPI PNLMessageBox(HWND hwnd,HINSTANCE hInst,_TCHAR *pszMessage,_TCHAR *pszTitle,UINT uiStyle,short nButtonType);
void PNLClearAllWinSelectFlag(PPANEL_RUN_GLOBAL pprgGlobal,HWND hWnd);

short PNLCheckDataType( PADDRESS_NUM paddressV, long lPoints, int nDataType );
short PNLCheckDataType( PADDRESS_NUM paddressV, long lPoints, long lOffset, int nDataType, bool nForcedCheck );

/*****************************************************************************/
/* ＯＮＯＦＦボタン(PB)                                                      */
/*****************************************************************************/
void* PB_IPPINewParts(void* pHandle);
void PB_IPPIDeleteParts(void* pHandle);
BOOL PB_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL PB_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL PB_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* ＷＯＲＤボタン(PBW)                                                       */
/*****************************************************************************/
void* PBW_IPPINewParts(void* pHandle);
void PBW_IPPIDeleteParts(void* pHandle);
BOOL PBW_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL PBW_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL PBW_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* コマンドボタン(PBC)                                                       */
/*****************************************************************************/
void* PBC_IPPINewParts(void* pHandle);
void PBC_IPPIDeleteParts(void* pHandle);
BOOL PBC_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL PBC_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL PBC_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* Ｂｉｔランプ(PL)                                                          */
/*****************************************************************************/
void* PL_IPPINewParts(void* pHandle);
void PL_IPPIDeleteParts(void* pHandle);
BOOL PL_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL PL_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL PL_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* ＷＯＲＤランプ(PLW)                                                       */
/*****************************************************************************/
void* PLW_IPPINewParts(void* pHandle);
void PLW_IPPIDeleteParts(void* pHandle);
BOOL PLW_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL PLW_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL PLW_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* 数値表示＆入力(NUM)                                                       */
/*****************************************************************************/
void* NUM_IPPINewParts(void* pHandle);
void NUM_IPPIDeleteParts(void* pHandle);
BOOL NUM_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL NUM_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL NUM_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* 文字列表示＆入力(STR)                                                     */
/*****************************************************************************/
void* STR_IPPINewParts(void* pHandle);
void STR_IPPIDeleteParts(void* pHandle);
BOOL STR_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL STR_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL STR_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* ラベル表示(LBL)                                                           */
/*****************************************************************************/
void* LBL_IPPINewParts(void* pHandle);
void LBL_IPPIDeleteParts(void* pHandle);
BOOL LBL_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL LBL_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL LBL_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* リスト表示(LST)                                                           */
/*****************************************************************************/
void* LST_IPPINewParts(void* pHandle);
void LST_IPPIDeleteParts(void* pHandle);
BOOL LST_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL LST_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL LST_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* レベル表示(LEV)                                                           */
/*****************************************************************************/
void* LEV_IPPINewParts(void* pHandle);
void LEV_IPPIDeleteParts(void* pHandle);
BOOL LEV_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL LEV_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL LEV_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* ビットマップ表示(BMP)                                                     */
/*****************************************************************************/
void* BMP_IPPINewParts(void* pHandle);
void BMP_IPPIDeleteParts(void* pHandle);
BOOL BMP_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL BMP_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL BMP_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* アラーム表示(ALM)                                                         */
/*****************************************************************************/
void* ALM_IPPINewParts(void* pHandle);
void ALM_IPPIDeleteParts(void* pHandle);
BOOL ALM_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL ALM_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL ALM_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* アラームサマリ(ALS)                                                       */
/*****************************************************************************/
void* ALS_IPPINewParts(void* pHandle);
void ALS_IPPIDeleteParts(void* pHandle);
BOOL ALS_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL ALS_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL ALS_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* 日付表示(DAT)                                                             */
/*****************************************************************************/
void* DAT_IPPINewParts(void* pHandle);
void DAT_IPPIDeleteParts(void* pHandle);
BOOL DAT_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL DAT_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL DAT_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* 時間表示(TIM)                                                             */
/*****************************************************************************/
void* TIM_IPPINewParts(void* pHandle);
void TIM_IPPIDeleteParts(void* pHandle);
BOOL TIM_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL TIM_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL TIM_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* アラーム履歴(ALH)                                                         */
/*****************************************************************************/
void* ALH_IPPINewParts(void* pHandle);
void ALH_IPPIDeleteParts(void* pHandle);
BOOL ALH_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL ALH_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL ALH_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* アナログメータ(ANA)                                                       */
/*****************************************************************************/
void* ANA_IPPINewParts(void* pHandle);
void ANA_IPPIDeleteParts(void* pHandle);
BOOL ANA_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL ANA_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL ANA_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* 折れ線グラフ(LIG)                                                         */
/*****************************************************************************/
void* LIG_IPPINewParts(void* pHandle);
void LIG_IPPIDeleteParts(void* pHandle);
BOOL LIG_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL LIG_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL LIG_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* サムロータリＳＷ(SUM)                                              */
/*****************************************************************************/
void* SUM_IPPINewParts(void* pHandle);
void SUM_IPPIDeleteParts(void* pHandle);
BOOL SUM_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL SUM_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL SUM_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* 操作履歴(HST)                                                             */
/*****************************************************************************/
void* HST_IPPINewParts(void* pHandle);
void HST_IPPIDeleteParts(void* pHandle);
BOOL HST_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL HST_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL HST_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* データログ表示(DTL)                                                       */
/*****************************************************************************/
void* DTL_IPPINewParts(void* pHandle);
void DTL_IPPIDeleteParts(void* pHandle);
BOOL DTL_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL DTL_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL DTL_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* データブロックテーブル                                                    */
/*****************************************************************************/
void* DBT_IPPINewParts(void* pHandle);
void DBT_IPPIDeleteParts(void* pHandle);
BOOL DBT_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL DBT_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL DBT_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* データブロックフィールド                                                  */
/*****************************************************************************/
void* DBF_IPPINewParts(void* pHandle);
void DBF_IPPIDeleteParts(void* pHandle);
BOOL DBF_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL DBF_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL DBF_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* データブロックコマンド                                                    */
/*****************************************************************************/
void* DBC_IPPINewParts(void* pHandle);
void DBC_IPPIDeleteParts(void* pHandle);
BOOL DBC_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL DBC_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL DBC_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* データブロック選択                                                        */
/*****************************************************************************/
void* DBS_IPPINewParts(void* pHandle);
void DBS_IPPIDeleteParts(void* pHandle);
BOOL DBS_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL DBS_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL DBS_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* ビデオ表示 (Ver2.0で追加)                                                 */
/*****************************************************************************/
void* VDO_IPPINewParts(void* pHandle);
void VDO_IPPIDeleteParts(void* pHandle);
BOOL VDO_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL VDO_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL VDO_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* デバイスライブラリ部品                                    				 */
/*****************************************************************************/
void* DEV_IPPINewParts(void* pHandle);
void DEV_IPPIDeleteParts(void* pHandle);
BOOL DEV_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL DEV_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL DEV_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* テンポラリ入力部品 (Ver6.0で追加)                                         */
/*****************************************************************************/
void* TMP_IPPINewParts(void* pHandle);
void TMP_IPPIDeleteParts(void* pHandle);
BOOL TMP_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL TMP_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL TMP_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* 連続線描画部品 (Ver6.3で追加)                                             */
/*****************************************************************************/
void* LDR_IPPINewParts(void* pHandle);
void LDR_IPPIDeleteParts(void* pHandle);
BOOL LDR_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL LDR_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL LDR_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* マルチファンクション部品 (Ver7.0で追加)                                   */
/*****************************************************************************/
void* MBL_IPPINewParts(void* pHandle);
void MBL_IPPIDeleteParts(void* pHandle);
BOOL MBL_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL MBL_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL MBL_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* コンテンツ部品(CNT)                                                       */
/*****************************************************************************/
void* CNT_IPPINewParts(void* pHandle);
void CNT_IPPIDeleteParts(void* pHandle);
BOOL CNT_IPPIOnCommand(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL CNT_IPPIOnRefresh(void* pHandle,int wParam,void* lParam,void* pResult);
BOOL CNT_IPPIOnEvent(void* pHandle,int wParam,void* lParam,void* pResult);

/*****************************************************************************/
/* マクロ実行関数呼び出し                                                    */
/*****************************************************************************/
int RunMacro(void*,int,void*,int,void *);

/*****************************************************************************/
/*  データブロック関数呼び出し												 */
/*****************************************************************************/
void *DBlockInit(void*,int *);
void  DBlockQuit(void*);
void  DBlockCheck(void*);
void  DBlockSetAddress(void*,short);
int   DBlockAccess(void*,short,short);

/*****************************************************************************/
/*  折れ線グラフグループ関連関数呼び出し									 */
/*****************************************************************************/
BOOL LGraphCmd( void*, short, void*, void* );

/*****************************************************************************/
/*  [NSV720]トレンド関数呼び出し 2008.2.18									 */
/*****************************************************************************/
void *OpelogInitForRun(void*,int *, int);
void  OpelogCheckForRun(void*);
void  OpelogSetAddressForRun(void*,short);
void  OpelogQuitForRun(void*);

/*****************************************************************************/
/*  [NSV850]NEXトラブルシュータ関数呼び出し 2010.10.15						 */
/*****************************************************************************/
void *NexTSInitForRun(void*,int *, int);
void  NexTSCheckForRun(void*);
void  NexTSSetAddressForRun(void*,short);
void  NexTSQuitForRun(void*);

/*****************************************************************************/
/*	OMRON専用通信リカバー処理												 */
/*****************************************************************************/
int WINAPI PNLRetryConfirmOM(char*,short);

/*****************************************************************************/
/*	NS-Designerとアドレス表示を合わせる処理		2000.11.01					 */
/*****************************************************************************/
short PNLHostNoToNameOM( TCHAR * );

#endif 											///<	#ifdef _PNLRUN_INC





#define IDOL_PANEL_NO				4001				///< 起動中画面番号


/*****************************************************************************/
/*	FGWとの同期をとるための関数定義 					 					*/
/*****************************************************************************/
SHORT StartRunInit( HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal );
SHORT StartRunCheck( PPANEL_RUN_GLOBAL pprgGlobal );
LPARAM SystemMenuPageCheck( PPANEL_RUN_GLOBAL pprgGlobal,LPARAM lParam );
short IPSSGetPanelStatus( void *pHandle );
short  	ForOmronRunInitProcs (PPANEL_RUN_GLOBAL pprgGlobal);
VOID ForOmronRunInitWait (PPANEL_RUN_GLOBAL pprgGlobal);
int		ForOmronSystemCheck(short nmode, PPANEL_RUN_GLOBAL pprgGlobal);
int		ForOmronTensoCheck(PPANEL_RUN_GLOBAL pprgGlobal);
int	CheckScreenSaver(PPANEL_RUN_GLOBAL pprgGlobal);
BOOL GetStat_fOnOffBright(void);
WORD GetVal_wBrightMode(void);

/* 00.12.08 ﾀｯﾁ反応ﾎﾟｲﾝﾄ最小ﾋﾟｸｾﾙ値 */
//====================================================
// [NSV3 Porting] increased the area for two point touch detection
//====================================================
#ifndef _LINUX
#define NS12_TOUCH_PIC 16
#else  /* _LINUX */
#define NS12_TOUCH_PIC 40
#endif /* _LINUX */

BOOL PNLClearSelectSysMenu( int  	nDialogNo, HWND	hwnd,point 	ptMouse);
short PNLReadConfig(PPANEL_RUN_GLOBAL pprgGlobal);

/*****************************************************************************/
/*	以降、NS Ver2.00用に追加							 					 */
/*****************************************************************************/
int PNLVideoCapture( int nArea, short nFileMode, TCHAR *pFileName, int nCnt, int nStat );
int PNLVideoError(PPANEL_RUN_GLOBAL pprgGlobal, short nErrCode, short nCtrl);

/*****************************************************************************/
/*	以降、NS Ver3.00用に追加							 					 */
/*****************************************************************************/
int PNLGetCaptureFile( PPANEL_RUN_GLOBAL, TCHAR *, TCHAR *, TCHAR *, TCHAR * );
int PNLSysVideoCap( PPANEL_RUN_GLOBAL );

/*****************************************************************************/
/*	以降、NS Ver4.00用に追加							 					 */
/*****************************************************************************/
long CheckSum_SaveMem(void* pHandle,short nNumber, unsigned char *CheckPageStatus, char **file_dmy );

int DrawBmp_SaveMem( AGSWINDOW_SYS *, char*, rect *, WORD );
int DrawJpg_SaveMem( AGSWINDOW_SYS *, char*,  rect *, WORD );
void UpdateImgMem( short );
int EntryImgMem( char *, GFX_DMAP *, BOOL, rect *, GFX_RGB );
short DelImgMem( char * );
short GetImgMem( AGSWINDOW_SYS *, char *, GFX_DMAP **, BOOL, rect *, GFX_RGB * );
void SetImageCache(unsigned long size);

/*****************************************************************************/
/*	以降、NS Ver5.00用に追加							 					 */
/*****************************************************************************/
short WINAPI PNLGetInputID(PPANEL_RUN_WINDOW pprwGlobal,short nPos);
short PNLGetInputNo(PPANEL_RUN_WINDOW pprwGlobal,PPANEL_DATA ppdData);
int WINAPI PNLSerchInputParts(PPANEL_RUN_WINDOW pprwGlobal,short nType,short nNowNo);

///[APT05-048]
WORD WINAPI PNLCheckFocusParts( PPANEL_RUN_WINDOW pprwGlobal, PPANEL_DATA *pppdPage, WORD wID, WORD* pType, WORD* pTemp );

int WINAPI PNLGetBarcodeInputMode(PPANEL_RUN_WINDOW pprwGlobal);
//===============================================================
//[NSV3 Porting]:: Declaration for barcode
//===============================================================
// [NSV3 Porting] declaration for BarCode Input Order function
#ifdef _LINUX
int WINAPI PNLGetBarcodeInputOrder();
#endif

int CreateStretchDmap( AGSWINDOW_SYS *agsGS, char *cFileName, rect *r, GFX_DMAP *src_dmap,  GFX_DMAP **dst_dmap );
short DelStretchMem( void );
long GetImgMemSize( GFX_DMAP *dmap, GFX_DIMEN *w, GFX_DIMEN *h );


/*****************************************************************************/
/*	以降、NS Ver6.00用に追加							 					 */
/*****************************************************************************/
void PNLVideoInit( PPANEL_RUN_GLOBAL pprgGlobal );		/* NSV51 */
short PNLGetVideoBoard( PPANEL_RUN_GLOBAL pprgGlobal ); /* NSV51 */
void PNLReDispVideo( PPANEL_RUN_GLOBAL pprgGlobal );	/* NSV51 */
int WINAPI PNLCheckBarcodeSetting( void );
int RunTerm( void );				// 2003.10.24 NSV6:ラン終了処理追加
BOOL PNLStartSysMenu(const WIN_MSG *message,PPANEL_RUN_GLOBAL pprgGlobal);
int WINAPI PNLOFFEventCheck(HWND hWnd, WIN_MSG_TYPE wtype,LPARAM lParam,LPARAM lParam2, PPANEL_RUN_GLOBAL pprgGlobal);
int WINAPI PNLEventClearCheck(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal, int mode );
WORD WINAPI PNLCountDlogLocalDev( void *pHandle, short nType );
int WINAPI PNLStartMonitorControl(void *pHandle, int nMonFlag );
int WINAPI PNLStopMonitorControl(void *pHandle, int nMonFlag );
short PNLComErrorCheck(  PPANEL_RUN_GLOBAL pprgGlobal );	///< [NSV6]通信異常チェック用
short PNLPTMemClear(  PPANEL_RUN_GLOBAL pprgGlobal, int nType );	///< [V6.03]$HB/$HW初期化用


/*****************************************************************************/
/*	以降、NS Ver6.10用に追加							 					 */
/*****************************************************************************/
int PNLInitProjectMacro(FILE *file,	PROJECT_FILE *pProjHead);
void PNLTermProjectMacro(PROJECT_FILE *pProjHead);
void PNLSetProjectMacro(void *pHandle, short nType);
int PNLCheckProjectMacro(PPANEL_RUN_GLOBAL pprgGlobal);


/*****************************************************************************/
/*	以降、NS Ver6.243A用に追加							 					 */
/*****************************************************************************/
short PNLIsSystemMenu( PPANEL_RUN_GLOBAL pprgGlobal, int nPage );
short PNLIsPopupPage( PROJECT_FILE *pProj, int nPage );
short PNLChkChgSysPage( PPANEL_RUN_GLOBAL pprgGlobal, short nPage, short nCallType );
int   PNLPrepareSysPage( PPANEL_RUN_GLOBAL pprgGlobal, short nPage, short nCallType);
int   PNLSaveUserPage( PPANEL_RUN_GLOBAL pprgGlobal );
short PNLLoadUserPage( void *pHandle,WORD wStartPage );
int   PNLLauncherEvent( int32 nEventNo );


/*****************************************************************************/
/*	以降、NS Ver6.26用に追加							 					 */
/*****************************************************************************/
int PNLGetPrivateProfileString( const char*, const char*, const char*, char *, int, const char* );


/*****************************************************************************/
/*	以降、NS Ver6.5用に追加							 					 */
/*****************************************************************************/
int PNLGetBackGroundMonitor(PPANEL_RUN_GLOBAL pprgGlobal, WORD wPage);
short PNLGetNsType( void *pGlobal );


/*****************************************************************************/
/*	以降、NS Ver6.6用に追加							 					 */
/*****************************************************************************/
int PNLLogoutCheck(PPANEL_RUN_GLOBAL pprgGlobal);
int PNLLogout(PPANEL_RUN_GLOBAL pprgGlobal);


/*****************************************************************************/
/*	以降、NS Ver6.60C用に追加							 					 */
/*****************************************************************************/
short PNLGetConfigSetTime( PPANEL_RUN_GLOBAL pprgGlobal );
short PNLSetDefaultSetTime( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal, short nDataValid );
short PNLSetDeviceSetTime( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal, ULONG* pulCount, ULONG* pulSize, PRECV_MON prmVal, PENT_MON_HOST pemhLocal );
short PNLSetDataSetTime( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal );
short PNLSetTime( PPANEL_RUN_GLOBAL pprgGlobal );


/*****************************************************************************/
/*	以降、NS Ver7.0用に追加							 					 */
/*****************************************************************************/
int WINAPI PNLGetRcLang(void *pprg);
short PNLGetSysLangNum(void);
HINSTANCE WINAPI PNLGetInstanceRC(void *pprg);
short PNLSetLangResource( PPANEL_RUN_GLOBAL pprgGlobal, int nLangType );
void WINAPI PNLDispDevInofo( HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal, rect *prBounds, rect *prectFrame, WORD wCellX, WORD wCellY , int nGroupID );


/*****************************************************************************/
/*	以降、NS Ver7.0 NT互換用に追加						 					 */
/*****************************************************************************/
#define PANEL_SYSMEM_OM_CHGSCR_NOTIFICATION   (22 + PANEL_SYSMEM_OM_OFFSET)		///OMRON 専用画面切換通知(RUN→PLC)部分へのOFFSET


/*****************************************************************************/
/*	以降、NS Ver7.00A用に追加							 					 */
/*****************************************************************************/
#define SIZE_OF_MAX_HOSTNAME	32		/* ホスト名最大長 	*/
#define SIZE_OF_MAX_ADDRESSNAME	32		/* デバイス名最大長 */
int PNLLDAddressDataIsConvertString( void *pHandle, ADDRESS_NUM* pAddr_num,char *pszHost_String, char *pszAddr_String);
short PNLGetScreenSaverTimeConfig( PPANEL_RUN_GLOBAL pprgGlobal );
short PNLSetDefaultScreenSaverTime( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal, short nDataValid );
short PNLSetDeviceScreenSaverTime( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal, ULONG* pulCount, ULONG* pulSize, PRECV_MON prmVal, PENT_MON_HOST pemhLocal );
short PNLSetDataScreenSaverTime( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal,LPWORD lpwScreenSavrTime  );
short PNLScreenSaverStateUpdate( PPANEL_RUN_GLOBAL pprgGlobal );


/*****************************************************************************/
/*	以降、NS Ver7.10用に追加							 					 */
/*****************************************************************************/
short PNLGetTouchCtrlConfig(PPANEL_RUN_GLOBAL pprgGlobal);
short PNLSetDefaultTouchCtrl(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal, short nDataValid);
short PNLSetDeviceTouchCtrl( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal,
									 ULONG* pulCount, ULONG* pulSize, PRECV_MON prmVal, PENT_MON_HOST pemhLocal );
short PNLSetDataTouchCtrl( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal, LPWORD pwTouchCtrl);
short PNLGetTouchCtrlFlg(PPANEL_RUN_GLOBAL pprgGlobal);


/*****************************************************************************/
/*	以降、NS Ver8.0用に追加							 					 */
/*****************************************************************************/
//IPSSLaddrMonitor.cpp
short PNLSetAlarmMentenanceInfo( void *pHandle, short nCrntPage, PALARM_MAINTE_INFO pAlameInfo );
short PNLGetAlarmMentenanceInfo( void *pHandle, short nCrntPage, PALARM_MAINTE_INFO pAlameInfo );
short PNLSetLaddrMonitorOption( PPANEL_RUN_GLOBAL pprgGlobal, ADDRESS_NUM *pAddressAlarm);
short PNLSetAlarmInfoAllAlmHist(
			PPANEL_RUN_GLOBAL	pprgGlobal,
			PPANEL_DATA*		pppdPage,
			PPANEL_RUN_WINDOW	pprwGlobal,
			WORD				wSrcPageNo,
			WORD				wSrcPartsID
			);
short PNLSetAlarmInfoAlmHist(
			PPANEL_RUN_GLOBAL	pprgGlobal,
			PPANEL_DATA*		pppdPage,
			PPANEL_RUN_WINDOW	pprwGlobal
			);
short PNLCheckSelectedAlarmAddr(PPANEL_RUN_GLOBAL *pprgGlobal);
BOOL PNLIsIndicateParts(
			PPANEL_RUN_GLOBAL	pprgGlobal,
			PPANEL_DATA*		pppdPage,
			PPANEL_RUN_WINDOW	pprwGlobal,
			WORD				wPartsID
			);
//ChgSysPage.cpp
short PNLSetLaddrMonitorSearchOption(PPANEL_RUN_GLOBAL pprgGlobal);
//IPSSPageUtil.cpp
PPANEL_RUN_WINDOW PNLGetActivePage(PPANEL_RUN_GLOBAL pprgGlobal);

bool IPSSCipMsgSend( void*, BYTE*, BYTE *, short , BYTE* , short& , long&, long  );
bool isNSHWtypeCipAvailable();
bool PNLGetAutoRecoveryMode();

bool PNLIsByteAddressNum( PADDRESS_NUM paddressV );
bool PNLIsWordAddressNum( PADDRESS_NUM paddressV );
bool PNLIsLongAddressNum( PADDRESS_NUM paddressV );
bool PNLIsLongLongAddressNum( PADDRESS_NUM paddressV );

/// PLCのCPUがビッグエンディアンであるかどうか返す
BOOL PNLIsCPUBigEnd( PPANEL_RUN_GLOBAL pprgGlobal, PADDRESS_NUM pAddrNum );

DWORD PNLgetTagArraySize( PADDRESS_NUM paddressV );
WORD  PNLgetTagArrayIndex( PADDRESS_NUM paddressV );

/*****************************************************************************/
/*	以降、NS Ver8.10用に追加							 					 */
/*****************************************************************************/
#define LOCAL_WRITE_GO		10		// Local device の書き込みが必要

short WINAPI PNLMouseMove(HWND hWnd, UINT message, WPARAM uParam, LPARAM lParam, PPANEL_RUN_WINDOW pprwGlobal, WORD wType);
short PNLGetHiPriorityFunctioKey(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal);
short PNLGetConfigFunctionKey(PPANEL_RUN_GLOBAL pprgGlobal);
short PNLSetDefaultFunctionKey(PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal, short nDataValid);
short PNLSetDeviceFunctionKey( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal, ULONG* pulCount, ULONG* pulSize, PRECV_MON prmVal, PENT_MON_HOST pemhLocal );
short PNLFunctionKeyEvent(UINT message,int subtype,PPANEL_RUN_WINDOW pprwGlobal);
void  PNLFunctionKeyClearEvent(PPANEL_RUN_GLOBAL pprgGlobal);
DllExport int WINAPI PNLKeyUp(HWND hWnd, WPARAM uParam, LPARAM lParam, PPANEL_RUN_WINDOW pprwGlobal);
int	PNLSaveUserPage4DevaiceMonitor( PPANEL_RUN_GLOBAL pprgGlobal );
/*****************************************************************************/
/*	NS Ver8.23B用										 					 */
/*****************************************************************************/
/// コンテンツオフセット情報を読み直す
short PNLReadAgainContents( PPANEL_RUN_GLOBAL pprgGlobal, const WORD nLangNum );

/*****************************************************************************/
// フォーカス設定用
/*****************************************************************************/
#define FOCUS_CTRL_OFFSET			10				///< 画面切替フォーカス設定用(ｾｯﾄ待ち状態)
#define FOCUS_CTRL_END				99				///< 画面切替フォーカス設定用(ｾｯﾄ済み状態)

/*****************************************************************************/
/*	NS Ver.8.50 NEXトラブルシュータ										 	 */
/*****************************************************************************/

/// トラブルシュータ用の情報をTbShoot.iniに保存する
int PNLSaveInfo4TroubleShooter( PPANEL_RUN_GLOBAL pprgGlobal, short nPage );

/// トラブルシュータ起動前に必要な情報を作成・セットする。
short PNLSetNexTroubleShooterExecInfo( PPANEL_RUN_GLOBAL pprgGlobal, short nPage );

/// NEXトラブルシュータ終了かどうかを確認し、必要な情報を保持。
bool PNLGetExecNexTSInfo( PPANEL_RUN_GLOBAL pprgGlobal );

/// NEXトラブルシュータ終了かどうかを確認し、必要な情報をセット
bool PNLSetExecNexTSInfo( PPANEL_RUN_GLOBAL pprgGlobal );

/*****************************************************************************/
/*	NS [APT15-021]操作ログシート対応									 	 */
/*****************************************************************************/
// シート画面チェック処理を行う関数です。シート画面の場合、画面番号を0～に変更して返す
int WINAPI PNLIsSheetPage ( int nSrcPage, int *pnDispPage );
// シート画面番号を元の4096以降の画面番号に戻します。
int WINAPI PNLGetSheetPage( int nSheetNo ) ;

//====================================================
// [NSV3 Porting] sets the mouse move touch flag
//====================================================
#ifdef _LINUX
void PnlSetTouchFlags(PPANEL_DATA pData, bool bState); 
#endif/*_LINUX*/
