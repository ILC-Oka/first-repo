// ==========================================================================
// @(h) StructUserFunc.h 			ver 01.00 ( 1999.09.25 上原　智良 )

// @(s)
// ユーザー拡張部品用ヘッダー
// 本ファイルはユーザー関数部品で使用する
// 構造体に関するヘッダーファイルである。
//
// ==========================================================================

#ifndef _STRUCTUSERFUNC_H_INC
#define _STRUCTUSERFUNC_H_INC 1

#include	<tchar.h>

#include	"pnlcomm.h"					// INTACORE 共通インクルードヘッダ

// ==========================================================================
//	DLL Information
// ==========================================================================

#define DLL_VERSION			(1)			// 本DLLのバージョン
#define DLL_TYPE			(1)			// 本DLLのユーザー部品タイプ
#define PARTS_NUMBER 		(3)			// 本DLL内のユーザー部品数


// ==========================================================================
//	ユーザー定数定義
// ==========================================================================

// --------------------------------------------------------------------------
// システムメニューの機能ID
// --------------------------------------------------------------------------
#define SMN_FUNC_ID			(1)			// ユーザ関数識別用ID
#define SMN_ITMNUM			(143)		// システムメニューの選択機能数
#define SMN_BASE_ID			(0)			// String table base ID

#define SMN_NON				(0)			// (機能選択なし)
#define SMN_INIT_PROJ		(1)			// [データ初期化] - 画面データ初期化
#define SMN_INIT_DSPLOG		(2)			// [データ初期化] - 画面表示履歴初期化
#define SMN_INIT_ALMLOG		(3)			// [データ初期化] - アラーム履歴初期化
#define SMN_INIT_TRDDAT		(4)			// [データ初期化] - トレンドデータ初期化
#define SMN_INIT_INPLOG		(5)			// [データ初期化] - 入力履歴初期化
#define SMN_INIT_ERRLOG		(6)			// [データ初期化] - エラー履歴初期化
#define SMN_PTACT_WRITE		(7)			// [PT動作設定] - 設定書き込み
#define SMN_PJCNF_WRITE		(8)			// [ﾌﾟﾛｼﾞｪｸﾄ設定] - 設定書き込み
#define SMN_PASS_WRITE		(9)			// [ﾊﾟｽﾜｰﾄﾞ設定] - 設定書き込み
#define SMN_COMU_WRITE		(10)		// [通信設定] - 設定書き込み
#define SMN_DSPDT_DISP		(11)		// [画面データ確認] - 表示
#define SMN_SPDSP_DSPLOG1	(12)		// [特殊画面] - 画面表示履歴－発生順
#define SMN_SPDSP_DSPLOG2	(13)		// [特殊画面] - 画面表示履歴－頻度順
#define SMN_SPDSP_ALMLOG1	(14)		// [特殊画面] - アラーム履歴－発生順
#define SMN_SPDSP_ALMLOG2	(15)		// [特殊画面] - アラーム履歴－頻度順
#define SMN_SPDSP_PRGCONS	(16)		// [特殊画面] - ﾌﾟﾛｸﾞﾗﾐﾝｸﾞｺﾝｿｰﾙ
#define SMN_SPDSP_DEVMON	(17)		// [特殊画面] - デバイスモニタ
#define SMN_SPDSP_CMTEST	(18)		// [特殊画面] - 通信テスト
#define SMN_SPDSP_VERSION	(19)		// [特殊画面] - バージョン表示
#define SMN_HRDCHK_BUZZER	(20)		// [ﾊｰﾄﾞｳｪｱﾁｪｯｸ] - ブザーチェック
#define SMN_HRDCHK_LED		(21)		// [ﾊｰﾄﾞｳｪｱﾁｪｯｸ] - ＬＥＤチェック
#define SMN_HRDCHK_LCD		(22)		// [ﾊｰﾄﾞｳｪｱﾁｪｯｸ] - ＬＣＤチェック
#define SMN_HRDCHK_BLIGHT	(23)		// [ﾊｰﾄﾞｳｪｱﾁｪｯｸ] - バックライトチェック
#define SMN_HRDCHK_MEMORY	(24)		// [ﾊｰﾄﾞｳｪｱﾁｪｯｸ] - メモリチェック
#define SMN_HRDCHK_TOUCH	(25)		// [ﾊｰﾄﾞｳｪｱﾁｪｯｸ] - タッチスイッチチェック
#define SMN_HRDCHK_BATTERY	(26)		// [ﾊｰﾄﾞｳｪｱﾁｪｯｸ] - バッテリ電圧
#define SMN_HRDCHK_SERIAL	(27)		// [ﾊｰﾄﾞｳｪｱﾁｪｯｸ] - シリアルポートチェック
#define SMN_HRDCHK_FULLAT	(28)		// [ﾊｰﾄﾞｳｪｱﾁｪｯｸ] - 全自動チェック
#define SMN_COMU_ANON		(29)		// [通信設定] - シリアルA 使用しない
#define SMN_COMU_A1_1		(30)		// [通信設定] - シリアルA NT Link 1:1
#define SMN_COMU_A1_N		(31)		// [通信設定] - シリアルA NT Link 1:n
#define SMN_COMU_ALNK		(32)		// [通信設定] - シリアルA 上位リンク
#define SMN_COMU_ABAR		(33)		// [通信設定] - シリアルA バーコード
#define SMN_COMU_BNON		(34)		// [通信設定] - シリアルB 使用しない
#define SMN_COMU_B1_1		(35)		// [通信設定] - シリアルB NT Link 1:1
#define SMN_COMU_B1_N		(36)		// [通信設定] - シリアルB NT Link 1:n
#define SMN_COMU_BLNK		(37)		// [通信設定] - シリアルB 上位リンク
#define SMN_COMU_BBAR		(38)		// [通信設定] - シリアルB バーコード
#define SMN_COMU_ENON		(39)		// [通信設定] - Ethernet 使用しない
#define SMN_COMU_EUSE		(40)		// [通信設定] - Ethernet 使用する
#define SMN_COMU_CNON		(41)		// [通信設定] - Controller Link 使用しない
#define SMN_COMU_CUSE		(42)		// [通信設定] - Controller Link 使用する
#define SMN_PJCNF_LANGUP	(43)		// [ﾌﾟﾛｼﾞｪｸﾄ設定] - 表示言語番号UP
#define SMN_PJCNF_LANGDN	(44)		// [ﾌﾟﾛｼﾞｪｸﾄ設定] - 表示言語番号DN
#define SMN_PASS_LVL1SEL	(45)		// [ﾊﾟｽﾜｰﾄﾞ設定] - レベル１選択
#define SMN_PASS_LVL2SEL	(46)		// [ﾊﾟｽﾜｰﾄﾞ設定] - レベル２選択
#define SMN_PASS_LVL3SEL	(47)		// [ﾊﾟｽﾜｰﾄﾞ設定] - レベル３選択
#define SMN_PASS_LVL4SEL	(48)		// [ﾊﾟｽﾜｰﾄﾞ設定] - レベル４選択
#define SMN_PASS_LVL5SEL	(49)		// [ﾊﾟｽﾜｰﾄﾞ設定] - レベル５選択
#define SMN_PASS_ALTERPASS	(50)		// [ﾊﾟｽﾜｰﾄﾞ設定] - 変更ＯＫ
#define SMN_TEST_SEND		(51)		// [通信テスト] - 送信
#define SMN_IPTBL			(52)		// [通信設定] - IPテーブル起動
#define SMN_IPTBL_UP		(53)		// [通信設定] - IPテーブルスクロールアップ
#define SMN_IPTBL_DOWN		(54)		// [通信設定] - IPテーブルスクロールダウン
#define SMN_SPECIAL_FUNCTION (55)		// [特殊機能] - 実行
#define SMN_CONTRAST_UP10   (56)		// [STNコントラスト] - >>
#define SMN_CONTRAST_UP1    (57)		// [STNコントラスト] - >
#define SMN_CONTRAST_DOWN1  (58)		// [STNコントラスト] - <
#define SMN_CONTRAST_DOWN10 (59)		// [STNコントラスト] - <<
#define	SMN_CLK_START		(60)		// [通信設定] - データリンク開始
#define	SMN_CLK_END			(61)		// [通信設定] - データリンク終了
#define	SMN_VIDEO_SET		(62)		// [ビデオ調整] - 設定書き込み
#define	SMN_CHG_LANGUAGE	(63)		// [データ初期化] - システム言語切替
#define	SMN_VIDEO_NTSC		(64)		// [ビデオ入力方式] - NTSC
#define	SMN_VIDEO_PAL		(65)		// [ビデオ入力方式] - PAL
#define	SMN_USB_UPDATE		(66)		// [USBデバイス一覧] - 更新
#define	SMN_VIDEO_CH1		(67)		// [ビデオ入力] - 1ch
#define	SMN_VIDEO_CH2		(68)		// [ビデオ入力] - 2ch
#define	SMN_VIDEO_RGB		(69)		// [ビデオ入力] - RGB
#define	SMN_VIDEO_SYNC1		(70)		// [ビデオ調整] - SYNC Type1
#define	SMN_VIDEO_SYNC2		(71)		// [ビデオ調整] - SYNC Type2
#define	SMN_VIDEO_SYNC3		(72)		// [ビデオ調整] - SYNC Type3
#define	SMN_VIDEO_SYNC4		(73)		// [ビデオ調整] - SYNC Type4
#define	SMN_CAPTURE_REALSIZE	(74)	// [キャプチャデータ表示] - データ表示(原寸)
#define	SMN_CAPTURE_LEFTTOP		(75)	// [キャプチャデータ表示] - データ表示(左上)
#define	SMN_CAPTURE_RIGHTTOP	(76)	// [キャプチャデータ表示] - データ表示(右上)
#define	SMN_CAPTURE_LEFTBOTTOM	(77)	// [キャプチャデータ表示] - データ表示(左下)
#define	SMN_CAPTURE_RIGHTBOTTOM	(78)	// [キャプチャデータ表示] - データ表示(右下)
#define SMN_CAPTURE_REALDISP	(79)	// [キャプチャデータ表示] - 原寸表示
#define SMN_CAPTURE_DELETE		(80)	// [キャプチャデータ表示] - 削除
#define SMN_CAPTURE_FILEUP		(81)	// [キャプチャデータ表示] - ファイル名で昇順
#define SMN_CAPTURE_FILEDOWN	(82)	// [キャプチャデータ表示] - ファイル名で降順
#define SMN_CAPTURE_TIMEUP		(83)	// [キャプチャデータ表示] - 日付の古い順
#define SMN_CAPTURE_TIMEDOWN	(84)	// [キャプチャデータ表示] - 日付の新しい順
#define	SMN_CAPTURE_LASTPAGE	(85)	// [キャプチャデータ表示] - 前ページ
#define	SMN_CAPTURE_NEXTPAGE	(86)	// [キャプチャデータ表示] - 次ページ
#define	SMN_CAPTURE_LASTPAGES	(87)	// [キャプチャデータ表示] - 前数ページ
#define	SMN_CAPTURE_NEXTPAGES	(88)	// [キャプチャデータ表示] - 次数ページ
#define	SMN_CAPTURE_REALSIZEEND	(89)	// [キャプチャデータ表示] - 原寸表示終了
#define	SMN_CF_POWEROFF			(90)	// [データ初期化] - メモリカード取外し
#define	SMN_SAVE_ALMLOG			(91)	// [データ初期化] - アラーム履歴保存
#define	SMN_SAVE_TRDDAT			(92)	// [データ初期化] - トレンドデータ保存
#define	SMN_SAVE_INPLOG			(93)	// [データ初期化] - 入力履歴保存
#define	SMN_SAVE_ERRLOG			(94)	// [データ初期化] - エラー履歴保存
#define SMN_CAPTURE_ALLPAGE		(95)	// [キャプチャデータ表示] - データ表示(全画面)
#define SMN_CAPTURE_ALLPAGECHANGE	(96)// [キャプチャデータ表示] - 全画面表示切換
#define SMN_INIT_HBHW			(97)	// [データ初期化] - HB/HW初期化
#define SMN_NSJ_MEMCARD_TRANS	(98)	// [NSJ] - メモリカード転送
#define SMN_NSJ_CTRL_TRANS		(99)	// [NSJ] - コントローラ側転送
#define SMN_PLC_CF_SEL1				(100)	// [ﾒﾓﾘｶｰﾄﾞ一覧] - 行選択 1行目
#define SMN_PLC_CF_SEL2				(101)	// [ﾒﾓﾘｶｰﾄﾞ一覧] - 行選択 2行目
#define SMN_PLC_CF_SEL3				(102)	// [ﾒﾓﾘｶｰﾄﾞ一覧] - 行選択 3行目
#define SMN_PLC_CF_SEL4				(103)	// [ﾒﾓﾘｶｰﾄﾞ一覧] - 行選択 4行目
#define SMN_PLC_CF_SEL5				(104)	// [ﾒﾓﾘｶｰﾄﾞ一覧] - 行選択 5行目
#define SMN_PLC_CF_SEL6				(105)	// [ﾒﾓﾘｶｰﾄﾞ一覧] - 行選択 6行目
#define SMN_PLC_CF_SEL7				(106)	// [ﾒﾓﾘｶｰﾄﾞ一覧] - 行選択 7行目
#define SMN_PLC_CF_SEL8				(107)	// [ﾒﾓﾘｶｰﾄﾞ一覧] - 行選択 8行目
#define SMN_PLC_CF_SEL9				(108)	// [ﾒﾓﾘｶｰﾄﾞ一覧] - 行選択 9行目
#define SMN_PLC_CF_SEL10			(109)	// [ﾒﾓﾘｶｰﾄﾞ一覧] - 行選択10行目
#define SMN_PLC_CF_SEL11			(110)	// [ﾒﾓﾘｶｰﾄﾞ一覧] - 行選択11行目
#define SMN_PLC_CF_SEL12			(111)	// [ﾒﾓﾘｶｰﾄﾞ一覧] - 行選択12行目
#define SMN_PLC_CF_SEL13			(112)	// [ﾒﾓﾘｶｰﾄﾞ一覧] - 行選択13行目
#define SMN_PLC_CF_SEL14			(113)	// [ﾒﾓﾘｶｰﾄﾞ一覧] - 行選択14行目
#define SMN_PLC_CF_SEL15			(114)	// [ﾒﾓﾘｶｰﾄﾞ一覧] - 行選択15行目
#define SMN_PLC_CF_DEL				(115)	// [ﾒﾓﾘｶｰﾄﾞ一覧] - 削除ボタン
#define SMN_PLC_CF_FOLDER1			(116)	// [ﾒﾓﾘｶｰﾄﾞ一覧] - 一つ上のフォルダへ
#define SMN_PLC_CF_FOLDER2			(117)	// [ﾒﾓﾘｶｰﾄﾞ一覧] - 一つ下のフォルダへ
#define SMN_PLC_CF_UPDATE			(118)	// [ﾒﾓﾘｶｰﾄﾞ一覧] - 更新ボタン
#define SMN_PLC_CF_SCRUP			(119)	// [ﾒﾓﾘｶｰﾄﾞ一覧] - スクロールアップボタン
#define SMN_PLC_CF_SCRDOWN			(120)	// [ﾒﾓﾘｶｰﾄﾞ一覧] - スクロールダウンボタン
#define SMN_SELECTHOST_INIT			(121)	// [ホスト選択] - 初期化		[V6.243A]
#define SMN_SELECTHOST_SELECT		(122)	// [ホスト選択] - 選択			[V6.243A]
#define SMN_SELECTHOST_SCROLLUP		(123)	// [ホスト選択] - 上スクロール	[V6.243A]
#define SMN_SELECTHOST_SCROLLDOWN	(124)	// [ホスト選択] - 下スクロール	[V6.243A]
#define	SMN_VIDEO_STANDARD		(125)	// [ビデオ調整] - 標準
#define	SMN_VIDEO_SET1			(126)	// [ビデオ調整] - 設定1
#define	SMN_VIDEO_SET2			(127)	// [ビデオ調整] - 設定2
#define	SMN_VIDEO_POSUP			(128)	// [ビデオ調整] - 位置調整－上
#define	SMN_VIDEO_POSDOWN		(129)	// [ビデオ調整] - 位置調整－下
#define	SMN_VIDEO_POSLEFT		(130)	// [ビデオ調整] - 位置調整－左
#define	SMN_VIDEO_POSRIGHT		(131)	// [ビデオ調整] - 位置調整－右
#define	SMN_VIDEO_QUIT			(132)	// [ビデオ調整] - 戻る
#define SMN_HOSTDISP_INIT			(133)	// [ホスト表示] - 初期化		[NSV672]
#define SMN_HOSTDISP_SELECT			(134)	// [ホスト表示] - 選択			[NSV672]
#define SMN_HOSTDISP_SCROLLUP		(135)	// [ホスト表示] - 上スクロール	[NSV672]
#define SMN_HOSTDISP_SCROLLDOWN		(136)	// [ホスト表示] - 下スクロール	[NSV672]
#define SMN_TAGCHECK_PROGRESS		(137)	// [タグ照合] - プログレスバー更新		[NSV8_CIP]
#define SMN_COMTEST_HOSTINIT		(138)	// [CIP通信テスト] - ホスト初期化		[NSV8_CIP]
#define SMN_COMTEST_HOSTSELECT		(139)	// [CIP通信テスト] - ホスト選択			[NSV8_CIP]
#define SMN_COMTEST_HOSTUP			(140)	// [CIP通信テスト] - ホスト上スクロール [NSV8_CIP]
#define SMN_COMTEST_HOSTDOWN		(141)	// [CIP通信テスト] - ホスト下スクロール [NSV8_CIP]
#define SMN_TAGCMPER_DISP			(142)	// [ﾀｸﾞ照合結果表示] - リストファイル作成 [NSV8_CIP]

// --------------------------------------------------------------------------
// プロコンの機能ID
// --------------------------------------------------------------------------
#define PCN_FUNC_ID			(2)			// ユーザ関数識別用ID
#define PCN_ITMNUM			(49)		// プロコンの選択機能数
#define PCN_BASE_ID			(200)		// String table base ID

#define PCN_NOM				(0)			// (機能選択なし)
#define PCN_PORT_CHANGE		(1)			// ポート切替キー
#define PCN_MODE_RUN		(2)			// モード切替キー（RUN）
#define PCN_MODE_MON		(3)			// モード切替キー（MONITOR）
#define PCN_MODE_PRG		(4)			// モード切替キー（PROGRAM）
#define PCN_MODE_LOCK		(5)			// モードロックキー
#define PCN_DISP_END		(6)			// 終了ボタン
#define PCN_KYSH_FUN		(61)		// FUN キー
#define PCN_KYSH_SFT		(60)		// SFT キー
#define PCN_KYSH_NOT		(59)		// NOT キー
#define PCN_KYSH_SP1		(56)		// スペアキー
#define PCN_KYSH_SP2		(57)		// スペアキー
#define PCN_KYSH_SHIFT		(58)		// シフトキー
#define PCN_KYSH_AND		(53)		// AND キー
#define PCN_KYSH_OR			(52)		// OR キー
#define PCN_KYSH_CNT		(51)		// CNT キー
#define PCN_KYSH_TR			(48)		// TR キー
#define PCN_KYSH_LR			(49)		// LR キー
#define PCN_KYSH_HR			(50)		// HR キー
#define PCN_KYSH_LD			(45)		// LD キー
#define PCN_KYSH_OUT		(44)		// OUT キー
#define PCN_KYSH_TIM		(43)		// TIM キー
#define PCN_KYSH_DM			(40)		// DM キー
#define PCN_KYSH_CH			(41)		// CH キー
#define PCN_KYSH_COIL		(42)		// 接点キー
#define PCN_KYSH_EXT		(32)		// EXT キー
#define PCN_KYSH_PLAY		(24)		// 再生セットキー
#define PCN_KYSH_REC		(16)		// 録音リセットキー
#define PCN_KYSH_COMP		(8)			// 照合キー
#define PCN_KYSH_CHG		(33)		// 変更キー
#define PCN_KYSH_DEL		(25)		// 削除キー
#define PCN_KYSH_ADD		(17)		// 挿入キー
#define PCN_KYSH_WRT		(9)			// 書込キー
#define PCN_KYSH_SERCH		(34)		// 検索キー
#define PCN_KYSH_MON		(26)		// モニタキー
#define PCN_KYSH_UP			(18)		// ↑キー
#define PCN_KYSH_DOWN		(10)		// ↓キー
#define PCN_KYSH_NUM0		(13)		// 0 キー
#define PCN_KYSH_NUM1		(21)		// 1 キー
#define PCN_KYSH_NUM2		(20)		// 2 キー
#define PCN_KYSH_NUM3		(19)		// 3 キー
#define PCN_KYSH_NUM4		(29)		// 4 キー
#define PCN_KYSH_NUM5		(28)		// 5 キー
#define PCN_KYSH_NUM6		(27)		// 6 キー
#define PCN_KYSH_NUM7		(37)		// 7 キー
#define PCN_KYSH_NUM8		(36)		// 8 キー
#define PCN_KYSH_NUM9		(35)		// 9 キー
#define PCN_KYSH_CLR		(11)		// クリアキー
#define PCN_KYSH_SP3		(12)		// スペアキー


// --------------------------------------------------------------------------
// デバイスモニタの機能ID
// --------------------------------------------------------------------------
#define DMN_FUNC_ID			(3)			// ユーザ関数識別用ID
#define DMN_ITMNUM			(155)		// デバイスモニタの選択機能数
										// 29 + 60 + 22	+ 44
#define DMN_BASE_ID			(300)		// String table base ID

#define DMN_NOM				(0)			// (機能選択なし)
#define DMN_RGMN_END		(1)			// [登録モニタ] - 終了ボタン
#define DMN_RGMN_PCMOD		(2)			// [登録モニタ] - PLCモード

#define DMN_SQMN_END		(5)			// [連続モニタ] - 終了ボタン
#define DMN_SQMN_PCMOD		(6)			// [連続モニタ] - PLCモード
#define DMN_SQMN_PRVPG		(7)			// [連続モニタ] - ページ替え（前）
#define DMN_SQMN_NXTPG		(8)			// [連続モニタ] - ページ替え（次）
#define DMN_SQMN_JUMP		(9)			// [連続モニタ] - ジャンプ
#define DMN_SQMN_PCMOD2		(10)		// [連続モニタ] - PLCモード2
#define DMN_SQMN_PRVPG2		(11)		// [連続モニタ] - ページ替え（前）2
#define DMN_SQMN_NXTPG2		(12)		// [連続モニタ] - ページ替え（次）2
#define DMN_SQMN_JUMP2		(13)		// [連続モニタ] - ジャンプ2

#define DMN_FAIL_END		(20)		// [故障情報] - 終了ボタン
#define DMN_FAIL_PCMOD		(21)		// [故障情報] - PLCモード
#define DMN_FAIL_CANCEL		(22)		// [故障情報] - 故障解除

#define DMN_PCWN_BACK		(25)		// [PLC選択] - 戻るボタン
#define DMN_PCWN_LIST		(26)		// [PLC選択] - PLCリスト
#define DMN_PCWN_WRT		(27)		// [PLC選択] - 書込ボタン
#define DMN_PCWN_UP			(28)		// [PLC選択] - アップ
#define DMN_PCWN_DOWN		(29)		// [PLC選択] - ダウン

#define DMN_MDWN_BACK		(30)		// [モード選択] - 戻るボタン
#define DMN_MDWN_RUN		(31)		// [モード選択] - 運転ボタン
#define DMN_MBWM_MON		(32)		// [モード選択] - モニタボタン
#define DMN_MBWN_PRG		(33)		// [モード選択] - プログラムボタン

#define DMN_CHWN_BACK		(35)		// [チャネル選択] - 戻るボタン
#define DMN_CHWN_CHTYP		(36)		// [チャネル選択] - チャネル種別
#define DMN_CHWN_WRT		(37)		// [チャネル選択] - 書込
#define DMN_CHWN_UP			(38)		// [チャネル選択] - 前チャネル
#define DMN_CHWN_DOWN		(39)		// [チャネル選択] - 次チャネル

#define DMN_SEL				(50)		// [モニタ登録] - ホスト選択
#define DMN_SEL1			(51)		//
#define DMN_SEL2			(52)		//
#define DMN_SEL3			(53)		//
#define DMN_SEL4			(54)		//
#define DMN_SEL5			(55)		//
#define DMN_SEL6			(56)		//
#define DMN_SEL7			(57)		//
#define DMN_SEL8			(58)		//
#define DMN_SEL9			(59)		//
#define DMN_SEL10			(60)		//
#define DMN_SEL11			(61)		//
#define DMN_SEL12			(62)		//
#define DMN_SEL13			(63)		//
#define DMN_SEL14			(64)		//
#define DMN_CHG				(65)		// [モニタ登録] - 変更画面遷移
#define DMN_CHG1			(66)		//
#define DMN_CHG2			(67)		//
#define DMN_CHG3			(68)		//
#define DMN_CHG4			(69)		//
#define DMN_CHG5			(70)		//
#define DMN_CHG6			(71)		//
#define DMN_CHG7			(72)		//
#define DMN_CHG8			(73)		//
#define DMN_CHG9			(74)		//
#define DMN_CHG10			(75)		//
#define DMN_CHG11			(76)		//
#define DMN_CHG12			(77)		//
#define DMN_CHG13			(78)		//
#define DMN_CHG14			(79)		//
#define DMN_MOD				(80)		// [モニタ登録] - モード変更
#define DMN_MOD1			(81)		//
#define DMN_MOD2			(82)		//
#define DMN_MOD3			(83)		//
#define DMN_MOD4			(84)		//
#define DMN_MOD5			(85)		//
#define DMN_MOD6			(86)		//
#define DMN_MOD7			(87)		//
#define DMN_MOD8			(88)		//
#define DMN_MOD9			(89)		//
#define DMN_MOD10			(90)		//
#define DMN_MOD11			(91)		//
#define DMN_MOD12			(92)		//
#define DMN_MOD13			(93)		//
#define DMN_MOD14			(94)		//
#define DMN_DEV				(95)		// [モニタ登録] - デバイス選択
#define DMN_DEV1			(96)		//
#define DMN_DEV2			(97)		//
#define DMN_DEV3			(98)		//
#define DMN_DEV4			(99)		//
#define DMN_DEV5			(100)		//
#define DMN_DEV6			(101)		//
#define DMN_DEV7			(102)		//
#define DMN_DEV8			(103)		//
#define DMN_DEV9			(104)		//
#define DMN_DEV10			(105)		//
#define DMN_DEV11			(106)		//
#define DMN_DEV12			(107)		//
#define DMN_DEV13			(108)		//
#define DMN_DEV14			(109)		//

#define DMN_DCHG0			(200)		// [モニタ登録] - ビット値変更
#define DMN_DCHG1			(201)		//
#define DMN_DCHG2			(202)		//
#define DMN_DCHG3			(203)		//
#define DMN_DCHG4			(204)		//
#define DMN_DCHG5			(205)		//
#define DMN_DCHG6			(206)		//
#define DMN_DCHG7			(207)		//
#define DMN_DCHG8			(208)		//
#define DMN_DCHG9			(209)		//
#define DMN_DCHG10			(210)		//
#define DMN_DCHG11			(211)		//
#define DMN_DCHG12			(212)		//
#define DMN_DCHG13			(213)		//
#define DMN_DCHG14			(214)		//
#define DMN_DCHG15			(215)		//
#define DMN_DCHGWRT			(216)		//　書き込み
#define DMN_DCHGWM1			(217)		//　ワード書き込みモード
#define DMN_DCHGWM2			(218)		//　ビット書き込みモード
#define DMN_DCHGWM3			(219)		//　強制セット
#define DMN_DCHGWM4			(220)		//　強制リセット
#define DMN_DCHGWM5			(221)		//　強制解除

#define DMN_SBX_MAKELIST	(230)		//　[SwitchBox] SBTファイルリスト作成
#define DMN_SBX_SELSBT		(231)		//　[SwitchBox] SBTファイル選択
#define DMN_SBX_SELGROUP	(232)		//　[SwitchBox] グループ選択
#define DMN_SBX_CHGMONTYPE	(233)		//　[SwitchBox] モニタタイプ変更
#define DMN_SBX_CHGCH1		(234)		//　[SwitchBox] 値変更１
#define DMN_SBX_CHGCH2		(235)		//　[SwitchBox] 値変更２
#define DMN_SBX_SCRUP		(236)		//　[SwitchBox] スクロールアップ
#define DMN_SBX_SCRDOWN		(237)		//　[SwitchBox] スクロールダウン
#define DMN_SBX_STAT1_1		(238)		//　[SwitchBox] ステータス変更1
#define DMN_SBX_STAT1_2		(239)		//　
#define DMN_SBX_STAT1_3		(240)		//　
#define DMN_SBX_STAT1_4		(241)		//　
#define DMN_SBX_STAT1_5		(242)		//　
#define DMN_SBX_STAT1_6		(243)		//　
#define DMN_SBX_STAT1_7		(244)		//　
#define DMN_SBX_STAT1_8		(245)		//　
#define DMN_SBX_STAT1_9		(246)		//　
#define DMN_SBX_STAT1_10	(247)		//　
#define DMN_SBX_STAT1_11	(248)		//　
#define DMN_SBX_STAT1_12	(249)		//　
#define DMN_SBX_STAT1_13	(250)		//　
#define DMN_SBX_STAT1_14	(251)		//　
#define DMN_SBX_STAT1_15	(252)		//　
#define DMN_SBX_STAT1_16	(253)		//　
#define DMN_SBX_STAT2_1		(254)		//　[SwitchBox] ステータス変更2
#define DMN_SBX_STAT2_2		(255)		//　
#define DMN_SBX_STAT2_3		(256)		//　
#define DMN_SBX_STAT2_4		(257)		//　
#define DMN_SBX_STAT2_5		(258)		//　
#define DMN_SBX_STAT2_6		(259)		//　
#define DMN_SBX_STAT2_7		(260)		//　
#define DMN_SBX_STAT2_8		(261)		//　
#define DMN_SBX_STAT2_9		(262)		//　
#define DMN_SBX_STAT2_10	(263)		//　
#define DMN_SBX_STAT2_11	(264)		//　
#define DMN_SBX_STAT2_12	(265)		//　
#define DMN_SBX_STAT2_13	(266)		//　
#define DMN_SBX_STAT2_14	(267)		//　
#define DMN_SBX_STAT2_15	(268)		//　
#define DMN_SBX_STAT2_16	(269)		//　
#define DMN_SBX_POPGRP		(270)		//　グループ選択画面表示
#define DMN_SBX_COMMENT		(271)		//　グループコメント表示
#define DMN_SBX_END			(272)		//　NSV5:QVGA用SWBOX終了
#define DMN_END				(273)		//　NSV5:デバイスモニタ終了

// ==========================================================================
//	構造体定義
// ==========================================================================

#pragma pack(2)

typedef struct _UF_SYS_MENU {		// VSMアドレスの構造体
	UINT	unFuncID;									// ユーザ関数機能ID
	UINT	unSysFunc;									// システムメニュー機能ID
	//	以下にランで使用するメンバを追加する
	char	cForFuture[56];								// 将来用(構造体のサイズ調整に使用)
} UF_SYS_MENU, *PUF_SYS_MENU;

typedef struct _UF_PRCN_FUNC {		// VSMアドレスの構造体
	UINT	unFuncID;									// ユーザ関数機能ID
	UINT	unPrcnFunc;									// プロコン画面機能ID
	//	以下にランで使用するメンバを追加する
} UF_PRCN_FUNC, *PUF_PRCN_FUNC;

typedef struct _UF_DMON_FUNC {		// VSMアドレスの構造体
	UINT	unFuncID;									// ユーザ関数機能ID
	UINT	unDmonFunc;									// デバイスモニタ画面機能ID
	//	以下にランで使用するメンバを追加する
} UF_DMON_FUNC, *PUF_DMON_FUNC;


typedef struct _USR_PARTS_INF	{				// 部品情報用構造体
#ifdef _UNICODE
	TCHAR	szPatName[DLLPARTS_NAME_MAX+1];				// 部品名称 for UNICODE
#else	// _UNICODE
	TCHAR	szPatName[(DLLPARTS_NAME_MAX+1)*2];			// 部品名称 for MBCS
#endif	// _UNICODE
	DWORD	dwPatSize;									// 部品の設定データサイズ
} USR_PARTS_INFO;


#ifdef _BLDDLL		// ビルダ専用構造体

typedef struct _UF_SMN_DLGITM	{				// システムメニューの機能項目
	UINT	unFunc;										// 機能項目ID
} UF_SMN_DLGITM;

#endif	// _BLDDLL


/* ========================================================================= */

#pragma pack()

#endif								// _STRUCTUSERFUNC_H_INC
