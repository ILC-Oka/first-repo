/*--------------------------------------------------------------------------,
|                                                                           |
|              Copyright 1999 by Microware Systems Corporation              |
|                            All Rights Reserved                            |
|                          Reproduced Under License                         |
|                                                                           |
|  This software is confidential property of Microware Systems Corporation, |
|  and is provided under license for internal development purposes only.    |
|  Reproduction, publication, distribution, or creation of derivative works |
|  in any form to any party other than the licensee is strictly prohibited, |
|  unless expressly authorized in writing by Microware Systems Corporation. |
|                                                                           |
|---------------------------------------------------------------------------|
|                                                                           |
| isaBus.h : Definitions for the isaBus port and isaInt device driver       |
|                                                                           |
| Edition History:                                                          |
| #   Date     Comments                                                 By  |
| --- -------- -------------------------------------------------------  --- |
|  01 01/01/25 Created from sc7750 driver.                              bay |
`--------------------------------------------------------------------------*/

#if !defined(__ISABUS_H_)
#define __ISABUS_H_

#include <types.h>
#include <scf.h>

#define ISA_BASE			(0xb4000000)
#define ISA_BASE_MEM		 ISA_BASE
#define ISA_BASE_IOA		(ISA_BASE+0x1000000)
#define ISA_BASE_BRG		(ISA_BASE+0x2000000)

#define bPTR_ISA_MEM(a)		((u_int8  *)(ISA_BASE_MEM+a))
#define wPTR_ISA_MEM(a)		((u_int16 *)(ISA_BASE_MEM+a))
#define lPTR_ISA_MEM(a)		((u_int32 *)(ISA_BASE_MEM+a))

#define bPTR_ISA_IOA(a)		((u_int8  *)(ISA_BASE_IOA+a))
#define wPTR_ISA_IOA(a)		((u_int16 *)(ISA_BASE_IOA+a))
#define lPTR_ISA_IOA(a)		((u_int32 *)(ISA_BASE_IOA+a))

#define bPTR_ISA_BRG(a)		((u_int8  *)(ISA_BASE_BRG+a))
#define wPTR_ISA_BRG(a)		((u_int16 *)(ISA_BASE_BRG+a))
#define lPTR_ISA_BRG(a)		((u_int32 *)(ISA_BASE_BRG+a))

#define bPTR_ISA(b,a)		((u_int8  *)(b+a))
#define wPTR_ISA(b,a)		((u_int16 *)(b+a))
#define lPTR_ISA(b,a)		((u_int32 *)(b+a))

#define bPTR(a)				((u_int8  *)(a))
#define wPTR(a)				((u_int16 *)(a))
#define lPTR(a)				((u_int32 *)(a))

#define ISA_IRQNO_INT15		 7
#define ISA_IRQNO_INT12		 8
#define ISA_IRQNO_INT11		 9
#define ISA_IRQNO_INT10		10
#define ISA_IRQNO_INT5		11

/* isaIntのsetstat/getstatで使用する実行種別コード(128以上がユーザ定義で使用可能) */
/* Kitagawa 140番台に変更しました 2001.12.11 */
#define SS_ISAINT_CFG		0x141			/* (isaInt)受信ﾌﾟﾛｾｽ設定*/
#define SS_ISAINT_RST		0x142			/* (isaInt)設定解除     */
#define SS_ISAINT_PTR		0x143			/* (isaInt)ポートR/W    */
#define SS_ISAINT_PTW		0x144			/* (isaInt)ポートR/W    */
#define SS_ISAINT_BLS		0x145			/* (isaInt)連続領域指定 */
#define SS_ISAINT_BLR		0x146			/* (isaInt)連続領域読出 */
#define SS_ISAINT_BLW		0x147			/* (isaInt)連続領域書込 */
#define SS_ISAINT_SND		0x148			/* (isaInt)送信ﾌﾟﾛｾｽ設定*/
#define SS_ISAINT_DLK		0x149			/* (isaInt)ﾃﾞｰﾀﾘﾝｸﾌﾟﾛｾｽ設定*/

#define SG_ISACLK_CFG		0x110			/* CLKボードドライバの初期化 */
#define SG_ISACLK_INI		0x111			/* CLKボードの初期化 */
#define SG_ISACLK_NAM		0x112			/* CLKボードのボード種別確認 */
#define SG_ISACLK_STA		0x113			/* CLKボードの状態 */
#define SG_ISACLK_BNK		0x114			/* CLKボードのバンクNo.指定 */
#define SG_ISACLK_BRD		0x115			/* CLKボードの割込通知読出(ボード→ＡＰＴ) */
#define SG_ISACLK_HST		0x116			/* CLKボードの割込通知書込(ボード←ＡＰＴ) */
#define SG_ISACLK_ENT		0x117			/* CLKボードのネットワーク加入／離脱 */
#define SG_ISACLK_DLK		0x118			/* CLKボードのデータリンク開始／停止 */
#define SG_ISACLK_AUD		0x119			/* CLKボードのドライバ内自動実行制御(データリンク) */
#define SG_ISACLK_AUC		0x11A			/* CLKボードのドライバ内自動実行制御(時計設定) */
#define SG_ISACLK_ROU		0x11B			/* CLKボードのルーチングテーブル転送 */
#define SG_ISACLK_RES		0x11C			/* CLKボードの割込通知読出(ボード→ＡＰＴ)リセット */
#define SG_ISACLK_TIM		0x11D			/* CLKボードのタイマ書込み */
#define SG_ISACLK_DLF		0x11E			/* CLKボードのデータリンク起動要因読み込み */
#define SG_ISACLK_WDF		0x11F			/* CLKボードのデータリンク起動要因読み込み */

#define SG_ISACLK_SND		0x120			/* CLKボードのＦＩＮＳ送信 */
#define SG_ISACLK_RCV		0x121			/* CLKボードのＦＩＮＳ受信 */

#define SG_ISACLK_DLR		0x130			/* CLKボードのデータリンクエリア読出 */
#define SG_ISACLK_DLW		0x131			/* CLKボードのデータリンクエリア書込 */
#define SG_ISACLK_DAT		0x132			/* CLKボードのデータリンク転送自動実行テーブル書込 */

#define SG_ISAVID_INI		0x200			/* ビデオボードの初期化・キャプチャ用シグナル登録 */
#define SG_ISAVID_CFG		0x201			/* ビデオボードの設定 */
#define SG_ISAVID_REF		0x202			/* ビデオボードの獲得 */
#define SG_ISAVID_CAP		0x205			/* ビデオボードのキャプチャ実行(転送準備)   */
#define SG_ISAVID_CON		0x206			/* コンソール出力   */
#define SG_ISAVID_THRU		0x207			/* ビデオボード経由／非経由選択 */

/****************************************/

#define ISA_TYPE_ABS		0
#define ISA_TYPE_MEM		1
#define ISA_TYPE_IOA		2
#define ISA_TYPE_BRG		3

#define ISA_SIZE_BYTE		1
#define ISA_SIZE_SHORT		2
#define ISA_SIZE_LONG		4

#ifndef BOOL
#define BOOL unsigned char
#endif

typedef struct tagClk_fins_event{
	u_int16	flag;
	u_int8	dstUnit;
	u_int8	srcUnit;
	u_int16	length;
	u_int8	frame[2012];
} clk_fins_evt;

#define CLK_INIPARM_BASE	0x80
#define CLK_INIPARM_RESET	0x40
#define CLK_INIPARM_QUEUE	0x20


/****************************************/

typedef struct ss_isaInt_status {
	u_int8		intNo;		/* ISAバスの割込番号(定数 ISA_IRQNO_INT# で指定)  */
	u_int32		r_procID;	/* 受信プロセス通知先プロセス番号 */
	u_int16		r_sigCode;	/* 受信プロセス通知用シグナル番号 */
	u_int32		s_procID;	/* 送信プロセス通知先プロセス番号 */
	u_int16		s_sigCode;	/* 送信プロセス通知用シグナル番号 */
	u_int32		d_procID;	/* データリンクプロセス通知先プロセス番号 */
	u_int16		d_sigCode;	/* データリンクプロセス通知用シグナル番号 */
	void*		intFunc;	/* 通知用シグナルアドレス */
	u_int8		NSBhndl;	/* オムロン通信ボードの割込処理を行なうかどうかのSW */
	u_int16		irqMask;	/* IRQマスクデータ */
} ss_isaInt_status, *Ss_isaInt_status;

typedef struct ss_isaInt_block {
	void		*blkBuf;	/* プロセス側転送バッファの先頭アドレス(絶対) */
	u_int16		blkUnit;	/* 連続領域：アクセス幅(1:Byte/2:ShortWord/4:LongWord) */
	u_int16		blkArea;	/* 連続領域：エリア種別(0:絶対/1:isaMem/2:isaIo/3:isaBrg) */
	u_int32		blkAddr;	/* 連続領域：オフセット(転送を行う先頭のアドレス(相対)) */
	int32		blkLeng;	/* 連続領域：転送長    (転送を行う個数 (Unit)) */
} ss_isaInt_block, *Ss_isaInt_block;

typedef struct ss_isaClk_status {
	u_int32			BaseAddr;		/* ＣＬＫボードのＩＯアドレス */
	int16			parm;			/* 通常引数 */
	int16			status;			/* 通常戻値 */
	void			*ptr;			/* 構造体渡し用ポインタ */
	clk_fins_evt	*rcvQueBuf;		/* ＦＩＮＳ受信バッファ */
	u_int8			rcvQueNum;		/* ＦＩＮＳ受信キュー個数 */
	u_int8			rcvQuePos;		/* ＦＩＮＳ受信キュー取出位置 */
	u_int8			rcvQueEnt;		/* ＦＩＮＳ受信キュー追加位置 */
	u_int8			rcvQue;			/* ＦＩＮＳ受信キュー残数 */
	u_int8			myNetNo;		/* 自ネットワーク番号 */
	u_int8			myNodeNo;		/* 自ノード番号       */
	u_int8			myUnitNo;		/* ユニット号機番号 */
	u_int8			systemSW;		/* システム設定ＳＷ */
	u_int32			capaDlink;		/* データリンク容量 */
	int				NetEntry;		/* ネットワーク加入状態フラグ */
	int				DLnkEntry;		/* データリンク加入状態フラグ */
	int				AutoDlink;		/* データリンク時イベントメモリ自動転送フラグ */
	u_int16			toutReg;		/* ドライバ内センスフラグ */
	int				AutoTime;		/* 時間情報自動設定フラグ */
	u_int16			timeReg;		/* 時間計測タイマ */
	u_int16			dlkReg;			/* データリンクタイマ */
	u_int16			dlkRegCount;	/* データリンクタイマ */
	u_int32			curCycle;		/* 通信サイクルタイム */
	u_int32			maxCycle;		/* 最大通信サイクルタイム */
	u_int8			sendFlg;		/* 送信タスク送信中フラグ */
	u_int8			dlkKind;		/* データリンク起動要因 */
} ss_isaClk_status, *Ss_isaClk_status;

typedef struct ss_isaClk_fins {
	u_int16	status;		/* キューがなくなった時１ */
	u_int8	event;		/* イベント制御フラグ */
	u_int8	space;		/* ダミー */
	u_int8	dstUnit;	/* 宛先　号機アドレス */
	u_int8	orgUnit;	/* 発信元号機アドレス */
	u_int16	length;		/* データ長 */
	u_int8	*header;	/* ＦＩＮＳヘッダ部  （    １４バイト） */
	u_int8	*message;	/* ＦＩＮＳテキスト部（１９９８バイト） */
	u_int8	rcvQue;		/* ＦＩＮＳ受信キュー残数 */
	u_int8	rcvQuePos;	/* ＦＩＮＳ受信キュー取出位置 */
} ss_isaClk_fins, *Ss_isaClk_fins;

typedef struct ss_isaClk_dtLnk {
	u_int16	*memPtr;
	u_int16	nodeNo;
	u_int32	size;
} ss_isaClk_dtLnk, *Ss_isaClk_dtLnk;

#define	VID_CAP_VOL800		1080000L	/* (800*600/8*18) */
#define	VID_CAP_VOL640		 691200L	/* (640*480/8*18) */
#define	VID_CAP_VOL320		 172800L	/* (320*240/8*18) */

typedef struct ss_isaVid_status {
	/* 通常動作用の設定値 */
	u_int8	HSET;
	u_int8	VSET;
	u_int16	WinX;
	u_int16	WinY;
	u_int8	Channel;
	u_int8	FrameColor;
	u_int8	Test;
	u_int8	ntscPal;
	BOOL	Refresh;
	BOOL	WinSize;
	BOOL	Frame;
	BOOL	RegBusy;
	BOOL	Reset;

	/* キャプチャ動作用の設定値 */
	BOOL	CapStatus;	/* キャプチャ実行中/通常動作 */
	u_int8	*CapBuffer;	/* 転送バッファ */
	u_int32	CapSize;	/* 転送バッファの容量(バイト単位)：１８の倍数 */

	/* キャプチャ動作時の戻り値 */
	int32	Remainder;	/* 転送の残り回数：転送最後は負値で有効バイト数を返す */
	u_int16	CapSY;		/* 直前のキャプチャ開始座標・開始Ｙ */
	u_int16	CapEY;		/* 直前のキャプチャ開始座標・終端Ｙ */

	/* レジスタ操作 */
	u_int16	*p_address;
	u_int16	*value;
	u_int16	size;

	/* コンソール文字列出力用 */
	u_int32	Cons_Str_Len;	/* コンソール出力文字列長 */
	u_int8	*Cons_Str_Ptr;	/* コンソール出力文字列ポインタ */

	/* キャプチャ入力用 */
	u_int32	Cap_Wide;		/* キャプチャ入力幅 */
	u_int32	Cap_High;		/* キャプチャ入力高さ */
	u_int16	*Cap_Ptr;		/* コンソール入力文字列ポインタ */

	/* デバッグ用バッファ */
	u_int8	*Debug_buf;

} ss_isaVid_status, *Ss_isaVid_status;

/*************************************************************************/

/* ＩＳＡブリッジの制御レジスタ */
#define ISA_BRG_IRQPOL		0x00	/* 割込信号Ｈ／Ｌアクティブ設定 */
#define ISA_BRG_IRQMASK		0x02	/* 割込マスク設定 */
#define ISA_BRG_BUFENV		0x04	/* 3.3V⇔5V双方向バッファ有効／無効設定 */
#define ISA_BRG_CFCYCLE		0x06	/* ＣＦカード・アクセス時サイクル設定 */
#define ISA_BRG_CFCTRL		0x08	/* ＣＦカード・Ｉ／Ｆ制御 ＋ ＳＨ４リセット */
#define ISA_BRG_UARTCLKR	0x0A	/* ＵＡＲＴクロックレート設定 */
#define ISA_BRG_STNCNT		0x0C	/* ＳＴＮコントラスト */
#define ISA_BRG_IRQEDGE		0x10	/* レベル割込／エッジ割込の切替設定 */
#define ISA_BRG_IRQCLR		0x12	/* エッジ割込の割込クリア */

#define _ISA_BRG_IRQPOL		(ISA_BRG+_ISA_BRG_IRQPOL)
#define _ISA_BRG_IRQMASK	(ISA_BRG+_ISA_BRG_IRQMASK)
#define _ISA_BRG_BUFENV		(ISA_BRG+_ISA_BRG_BUFENV)
#define _ISA_BRG_CFCYCLE	(ISA_BRG+_ISA_BRG_CFCYCLE)
#define _ISA_BRG_CFCTRL		(ISA_BRG+_ISA_BRG_CFCTRL)
#define _ISA_BRG_UARTCLKR	(ISA_BRG+_ISA_BRG_UARTCLKR)
#define _ISA_BRG_STNCNT		(ISA_BRG+_ISA_BRG_STNCNT)
#define _ISA_BRG_IRQEDGE	(ISA_BRG+_ISA_BRG_IRQEDGE)
#define _ISA_BRG_IRQCLR		(ISA_BRG+_ISA_BRG_IRQCLR)

/* ビデオボードのレジスタ */
#define ISA_VID_BASE		0x460
#define ISA_VID_CTRL		0x00	/* 制御レジスタ */
#define ISA_VID_HSET		0x02	/* 微調整・信号取込開始位置(水平) */
#define ISA_VID_VSET		0x04	/* 微調整・信号取込開始位置(垂直) */
#define ISA_VID_WINX		0x06	/* 表示ウィンドウ位置(Ｘ) */
#define ISA_VID_WINY		0x08	/* 表示ウィンドウ位置(Ｙ) */
#define ISA_VID_CPSX		0x0A	/* キャプチャ先頭座標(Ｘ) */
#define ISA_VID_CPSY		0x0C	/* キャプチャ先頭座標(Ｘ) */
#define ISA_VID_CPEX		0x0E	/* キャプチャ先頭座標(Ｙ) */
#define ISA_VID_CPEY		0x10	/* キャプチャ終了座標(Ｘ) */
#define ISA_VID_CPDT		0x12	/* キャプチャ終了座標(Ｙ) */
#define ISA_VID_STAT		0x14	/* キャプチャ時のデータレディ ＋ レジスタBUSY */
#define ISA_VID_RSET		0x16	/* リセット ＋ NTSC/PAL切替*/
#define ISA_VID_TEST		0x18	/* テスト */

#define _ISA_VID_BASE		(ISA_BASE_IOA+ISA_VID_BASE)
#define _ISA_VID_CTRL		(ISA_VID_BASE+ISA_VID_CTRL)
#define _ISA_VID_HSET		(ISA_VID_BASE+ISA_VID_HSET)
#define _ISA_VID_VSET		(ISA_VID_BASE+ISA_VID_VSET)
#define _ISA_VID_WINX		(ISA_VID_BASE+ISA_VID_WINX)
#define _ISA_VID_WINY		(ISA_VID_BASE+ISA_VID_WINY)
#define _ISA_VID_CPSX		(ISA_VID_BASE+ISA_VID_CPSX)
#define _ISA_VID_CPSY		(ISA_VID_BASE+ISA_VID_CPSY)
#define _ISA_VID_CPEX		(ISA_VID_BASE+ISA_VID_CPEX)
#define _ISA_VID_CPEY		(ISA_VID_BASE+ISA_VID_CPEY)
#define _ISA_VID_CPDT		(ISA_VID_BASE+ISA_VID_CPDT)
#define _ISA_VID_STAT		(ISA_VID_BASE+ISA_VID_STAT)
#define _ISA_VID_RSET		(ISA_VID_BASE+ISA_VID_RSET)
#define _ISA_VID_TEST		(ISA_VID_BASE+ISA_VID_TEST)

/* ＣＬＫボードのレジスタ */
#define _ISA_CLK_BASE(a)	(ISA_BASE_MEM+a*16)
#define ISA_CLK_STAT_A		0x0330		/* ステータスエリア　　　の先頭 */
#define ISA_CLK_EVTS_A		0x0400		/* 送信イベントデータ　　の先頭 */
#define ISA_CLK_EVTR_A		0x0C00		/* 受信イベントデータ　　の先頭 */
#define ISA_CLK_DTLS_A		0x1400		/* データリンクステータスの先頭 */
#define ISA_CLK_DTLT_A		0x1580		/* データリンクテーブル　の先頭 */
#define ISA_CLK_REGS_A		0x17FA		/* レジスタエリア　　　　の先頭 */
#define ISA_CLK_BANK_A		0x1800		/* バンク切替エリア　　　の先頭 */

#define	ISA_CLK_BANKNO		0x17FA		/* バンク切替レジスタ */
#define	ISA_CLK_INT_HST		0x17FD		/* ＭＰＵ→ホスト割込通知：ボードからの割込状態 */
#define	ISA_CLK_INT_BRD		0x17FF		/* ホスト→ＭＰＵ割込通知：ボードへ　の割込状態 */

#define ISA_CLK_ROUTETBL	0x0330		/* ルーチングテーブル先頭 */
#define ISA_CLK_RT_MYCNT	0x0330		/* ルーチングテーブル・自ネット・設定ネット数 */
#define ISA_CLK_RT_GTWAY	0x0331		/* ルーチングテーブル・自ネット・ゲートウェイ回数 */
#define ISA_CLK_RT_MYOWN	0x0332		/* ルーチングテーブル・自ネット・テーブル先頭 */
#define ISA_CLK_RT_RECNT	0x0352		/* ルーチングテーブル・中継・設定ネット数 */
#define ISA_CLK_RT_RELAY	0x0353		/* ルーチングテーブル・中継・テーブル先頭 */
#define ISA_CLK_RT_INHBT	0x038F		/* ルーチングテーブル・書込禁止フラグ・ */

#define ISA_CLK_NET_NET		0x03B0		/* ネットワーク情報・自アドレス・ネット   */
#define ISA_CLK_NET_NODE	0x03B1		/* ネットワーク情報・自アドレス・ノード   */
#define ISA_CLK_NET_UNIT	0x03B2		/* ネットワーク情報・自アドレス・ユニット */
#define ISA_CLK_NET_MSTR	0x03B3		/* ネットワーク情報・管理局アドレス */
#define ISA_CLK_CYCTIM_R	0x03B4		/* ネットワーク情報・通信サイクルタイム実時間 */
#define ISA_CLK_CYCTIM_X	0x03B6		/* ネットワーク情報・通信サイクルタイム最大値 */
#define ISA_CLK_NODE_STA	0x03B8		/* ネットワーク情報・ネットワーク加入局リスト */

#define ISA_CLK_BRD_NAME	0x03C0		/* ボード情報・ボード型式 */
#define ISA_CLK_BRD_FVER	0x03D4		/* ボード情報・ファームのバージョン */
#define ISA_CLK_BRD_CVER	0x03D9		/* ボード情報・通信チップのバージョン */
#define ISA_CLK_BRD_TRNS	0x03DE		/* ボード情報・ファーム状態遷移 */
#define ISA_CLK_BRD_BOOT	0x03E0		/* ボード情報・ファーム起動モード */
#define ISA_CLK_BRD_M_SW	0x03E2		/* ボード情報・システム設定ＳＷ */
#define ISA_CLK_BRD_BSTA	0x03E3		/* ボード情報・ボードステータス */
#define ISA_CLK_BRD_TSTA	0x03E4		/* ボード情報・テーブルステータス */
#define ISA_CLK_BRD_NSTA	0x03E5		/* ボード情報・ネットワークステータス */
#define ISA_CLK_CALENDAR	0x03F8		/* 時間情報（カレンダタイマ） */

#define ISA_CLK_EVTS_FLG	0x0400		/* イベントエリア（送信）・制御フラグ   */
#define ISA_CLK_EVTS_SND	0x0402		/* イベントエリア（送信）・宛先号機     */
#define ISA_CLK_EVTS_ORG	0x0403		/* イベントエリア（送信）・発信元号機   */
#define ISA_CLK_EVTS_LEN	0x0404		/* イベントエリア（送信）・データ長     */
#define ISA_CLK_EVTS_FRM	0x0406		/* イベントエリア（送信）・FINSヘッダ   */
#define ISA_CLK_EVTS_TXT	0x0410		/* イベントエリア（送信）・FINSテキスト */

#define ISA_CLK_EVTR_FLG	0x0C00		/* イベントエリア（受信）・制御フラグ   */
#define ISA_CLK_EVTR_SND	0x0C02		/* イベントエリア（受信）・宛先号機     */
#define ISA_CLK_EVTR_ORG	0x0C03		/* イベントエリア（受信）・発信元号機   */
#define ISA_CLK_EVTR_LEN	0x0C04		/* イベントエリア（受信）・データ長     */
#define ISA_CLK_EVTR_FRM	0x0C06		/* イベントエリア（受信）・FINSヘッダ   */
#define ISA_CLK_EVTR_TXT	0x0C10		/* イベントエリア（受信）・FINSテキスト */

#define ISA_CLK_DLS_CTRL	0x1400		/* データリンクステータス・制御エリア先頭   */
#define ISA_CLK_DLS_SIZE	0x1440		/* データリンクステータス・データサイズ先頭 */
#define ISA_CLK_DLS_BMOD	0x153E		/* データリンクステータス・起動モード       */
#define ISA_CLK_DLS_BADR	0x153F		/* データリンクステータス・起動アドレス     */
#define ISA_CLK_DLS_STAT	0x1540		/* データリンクステータス・ステータス       */

#define ISA_CLK_DLT_VOLM	0x1580		/* データリンクテーブル・データリンク容量 */
#define ISA_CLK_DLT_NCNT	0x1585		/* データリンクテーブル・登録ノード数 */
#define ISA_CLK_DLT_S_TP	0x1586		/* データリンクテーブル・ステータス・ＣＨ種別 */
#define ISA_CLK_DLT_S_CH	0x1587		/* データリンクテーブル・ステータス・ＣＨ番号 */
#define ISA_CLK_DLT_A1TP	0x158A		/* データリンクテーブル・エリア１・ＣＨ種別 */
#define ISA_CLK_DLT_A1CH	0x158B		/* データリンクテーブル・エリア１・ＣＨ番号 */
#define ISA_CLK_DLT_A2TP	0x158E		/* データリンクテーブル・エリア２・ＣＨ種別 */
#define ISA_CLK_DLT_A2CH	0x158F		/* データリンクテーブル・エリア２・ＣＨ番号 */
#define ISA_CLK_DLT_STAT	0x1592		/* データリンクテーブル・ステータス */
#define ISA_CLK_DLT_DATA	0x15D0		/* データリンクテーブル・データ */

#endif
