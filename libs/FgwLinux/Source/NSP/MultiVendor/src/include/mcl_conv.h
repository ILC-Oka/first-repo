/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999 - 2001
 *		All Rights Reserved
 *-----------------------------------------------------*/
#ifndef _MCL_CONV_H_	/* 重複読込防止 */
#define _MCL_CONV_H_

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

typedef	unsigned short	u_int16;

/*-------------------------------------------------------------
 * 計算機リンクコマンド集
 *-------------------------------------------------------------*/
#define	MCODE_ENQ	0x05
#define	MCODE_EOT	0x04
#define	MCODE_STX	0x02
#define	MCODE_ETX	0x03
#define	MCODE_ACK	0x06
#define	MCODE_NAK	0x15


/*-------------------------------------------------------------
 * 計算機リンクエラーコード
 *-------------------------------------------------------------*/
#define	MSumError		0x02	/* サムチェックエラー */
#define	MProError		0x03	/* プロトコルエラー */
#define	MChrError		0x06	/* キャラクタ部エラー */
#define MChrHexDecError 0x07	/* キャラクタ部エラー16進文字以外*/
#define	MPNoError		0x0A	/* PC番号エラー */
#define MPNoError2		0x10	/* PC番号エラー2 */
#define MRemoteError	0x18	/* リモートエラー*/

/*-------------------------------------------------------------
 * FINS QQコマンド 指令コード
 *-------------------------------------------------------------*/
 #define MCL_QQ_KRST	0x0000	/* 強制リセット */
 #define MCL_QQ_NRST	0x4000	/* リセット */

 #define MCL_QQ_KSET	0x0001	/* 強制セット */
 #define MCL_QQ_NSET	0x4001	/* セット */
 
/*-------------------------------------------------------------
 * PC形名定義
 *-------------------------------------------------------------*/
#define	MCL_CPU_FX1S		0x4632		/* FX1S    ="F2"	*/
#define	MCL_CPU_FXON		0x3845		/* FXON    ="8E"	*/
#define	MCL_CPU_FX2			0x3844		/* FX2     ="8D"	*/
#define	MCL_CPU_FX1N		0x3945		/* FX1N    ="9E"	*/
#define	MCL_CPU_FX2N		0x3944		/* FX2N    ="9D"	*/
#define	MCL_CPU_FX3U		0x4633		/* FX3U    ="F3"	*/
#define	MCL_CPU_AOJ2HCPU	0x3938		/* AOK2HCPU="98"	*/
#define	MCL_CPU_A1CPU		0x4131		/* A1CPU   ="A1"	*/
#if 0	/* 同値の為判別できない */
#define	MCL_CPU_A1SCPU		0x3938		/* A1SCPU  ="98"	*/
#endif
#define	MCL_CPU_A2CPU		0x4132		/* A2CPU   ="A2"	*/
#define	MCL_CPU_A2ACPU		0x3932		/* A2CPU   ="92"	*/
#define	MCL_CPU_A2ACPUS1	0x3933		/* A2CPU-S1="93"	*/
#define	MCL_CPU_A2CCPU		0x3941		/* A2CCPU  ="9A"	*/
#define	MCL_CPU_A2USCPU		0x3832		/* A2USCPU ="82"	*/
#define	MCL_CPU_A2CPUS1		0x3833		/* A2CPU-S1="83"	*/
#define	MCL_CPU_A3CPU		0x4133		/* A3CPU   ="A3"	*/
#define	MCL_CPU_A3ACPU		0x3934		/* A3ACPU  ="94"	*/
#define	MCL_CPU_A3HCPU		0x4134		/* A3HCPU  ="A4"	*/
#define	MCL_CPU_A3UCPU		0x3834		/* A3HCPU  ="84"	*/
#define	MCL_CPU_A4UCPU		0x3835		/* A4UCPU  ="85"	*/
#if 0	/* 同値の為判別できない */
#define	MCL_CPU_A52GCPU		0x3941		/* A52GCPU ="9A"	*/
#define	MCL_CPU_A73CPU		0x4133		/* A52GCPU ="A3"	*/
#define	MCL_CPU_A7LMSF		0x4133		/* A7LMSF  ="A3"	*/
#endif
#define	MCL_CPU_AJ72P25		0x4142		/* AJ72P25 ="AB"	*/
#define	MCL_CPU_AJ72LP25	0x3842		/* AJ72LP25="8B"	*/

/*-----------------------------------------------------------*/

/*
*特殊領域境界定義
*/
#define  DWORD_COUNTER_START_ADDR	200
#define  SDATA_AREA_START_ADDR		8000

/*-------------------------------------------------------------
 * データ構造定義
 *-------------------------------------------------------------*/
typedef struct {
	BYTE type;				/*Var Type*/
	tBigEndian 		BlockNo;/*Block No*/
	tChannelOffset offset;	/**/
	BYTE relay;				/**/
}tFinsExtPduVarInfo;

typedef struct {
	tFinsPduCommandCode	commandCode;	/* MRC SRC*/
	tFinsPduVarInfo	varInfo;			/* 変数種別, オフセット */
	tNumberOfFactor	factor;				/* 要素数 */
} tMclFinsPduReadVariableCommand, *pMclFinsPduReadVariableCommand;

typedef struct {
	tFinsPduCommandCode	commandCode;	/* MRC SRC*/
	tFinsExtPduVarInfo	varInfo;			/* 変数種別, オフセット */
	tNumberOfFactor	factor;				/* 要素数 */
} tMclExtFinsPduReadVariableCommand, *pMclExtFinsPduReadVariableCommand;


typedef struct {
	tFinsPduResponseCode responseCode;
	BYTE data[FINS_READVARIABLE_MAX];
} tMclFinsPduReadVariableResponse, *pMclFinsPduReadVariableResponse;

typedef struct {
	tFinsPduCommandCode	commandCode;	/* MRC SRC*/
	tFinsPduVarInfo	varInfo;			/* 変数種別, オフセット */
	tNumberOfFactor	factor;				/* 要素数 */
	BYTE  data[2048]; /* データ */
} tMclFinsPduWriteVariableCommand, *pMclFinsPduWriteVariableCommand;

typedef struct {
	tFinsPduCommandCode	commandCode;	/* MRC SRC*/
	tFinsExtPduVarInfo	varInfo;			/* 変数種別, オフセット */
	tNumberOfFactor	factor;				/* 要素数 */
	BYTE  data[2048]; /* データ */
} tMclExtFinsPduWriteVariableCommand, *pMclExtFinsPduWriteVariableCommand;


typedef struct {
	tSetReset	setReset;		/* 強制セット・リセット */
	tFinsPduVarInfo	varInfo;	/* 変数種別とアドレス	*/
} tFins2301Data;

typedef struct {
	tFinsPduCommandCode commandCode;
	tNum		num;
	tFins2301Data	com[FINS2301_VARINFO_MAX];
} tFins2301Command;

typedef struct {
	tSetReset	setReset;		/* 強制セット・リセット */
	tFinsExtPduVarInfo	varInfo;	/* 変数種別とアドレス	*/
} tFinsExt2301Data;

typedef struct {
	tFinsPduCommandCode commandCode;
	tNum		num;
	tFinsExt2301Data	com[FINS2301_VARINFO_MAX];
} tFinsExt2301Command;

/*-------------------------------------------------------------
 * レスポンスコマンドフォーマット
 *-------------------------------------------------------------*/
typedef struct {
	tFinsPduResponseCode responseCode;
} tMclFinsPduWriteVariableResponse, *pMclFinsPduWriteVariableResponse;

/* 三菱シーケンサからのデータ応答（リード系） */
typedef struct {
	BYTE	stx_code;		/* STX */
	BYTE	kyoku_no[2];	/* 局アドレス */
	BYTE	pc_no[2];		/* PC番号 */
} tMcl_DataResponse;

/* 機種情報読み出しレスポンスコマンド */
typedef struct {
	BYTE	stx_code;		/* STX			*/
	BYTE	kyoku_no[2];	/* 局アドレス	*/
	BYTE	pc_no[2];		/* PC番号		*/
	BYTE	pcName[2];		/* PC形名		*/
	BYTE	etx_code;		/* ETX			*/
	BYTE	crc_code;		/* CRC値		*/
} tMcl_readDevResponseCmd;

/* 機種情報読み出しFINSレスポンスコマンド */
typedef struct {
	tFinsPduResponseCode	cmd;			/* $05$01+終了Code	*/
	BYTE					devKind[2];		/* 機種情報			*/
} tMcl_readDevFinsResCmd;

/*-------------------------------------------------------------
 * 複合読出し登録テーブル
 *-------------------------------------------------------------*/
typedef struct{
	BOOL			Set_flag;		/* 登録完了フラグ */
	BYTE			Mq_num;			/* 変数読出登録数 */
	tFinsPduVarInfo	Mq_table[20];	/* 変数登録領域   */
} tMqtable;

typedef struct {
	u_int16			wSpComMode;		/* 分割送信状態フラグ(0:未分割、1:分割中、2:分割最後) */
	u_int16			wStartAddress;	/* 先頭アドレス */
	u_int16			wAllReadCnt;	/* 全読出チャネル数 */
	u_int16			wOffset;		/* オフセット */
	u_int16			wLoopCnt;		/* ループカウンタ */
	u_int16			wNumber;		/* ループ番号 */
	u_int16			wLastReadCnt;	/* 最終読出しチャネル数 */
	u_int16			wSpecial_S;		/* 最終Sエリア読出フラグ */
	u_int16			wSpecial_TSCS;	/* TSCSエリア読出フラグ */
} tMcl_FinsMsg;

#define		NON_SPLIT	0			/* 未分割 */
#define		DRV_SPLIT	1			/* 分割中 */
#define		END_SPLIT	2			/* 分割最後 */

/*-------------------------------------------------------------
 * プロトタイプ宣言
 *-------------------------------------------------------------*/
EXPORT	DWORD MCL_FINStoSerial(void);
EXPORT	DWORD MCL_GetDeviceKind( BYTE *pcName );



#ifdef __cplusplus
};
#endif /* __cplusplus */

#endif	/* _MCL_CONV_H_ */
