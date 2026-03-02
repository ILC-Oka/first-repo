/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999 - 2001
 *		All Rights Reserved
 *-----------------------------------------------------*/
#ifndef _MCL_TRANS_H_	/* 重複読込防止 */
#define _MCL_TRANS_H_

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


/*----------------------------------------------------
 * MCLエントリ名称(.INI file)
 *----------------------------------------------------*/
#define MCL_PROFILE_MSubCpu					"MSubCpu"
#define MCL_PROFILE_McalNo					"McalNo"
#define MCL_PROFILE_McpuNo					"McpuNo"
#define MCL_PROFILE_WaitTime				"WaitTime"
/*2007.03.27 TCS若森 三菱Fx_Interval対応*/
#define MCL_PROFILE_FxInterval				"FxWriteToReadInterval"

/*----------------------------------------------------
 * HMIデフォルト値(.INI file)
 *----------------------------------------------------*/
#define MCL_PROFILE_MSubCpu_DEFAULT		"2"
#define MCL_PROFILE_McalNo_DEFAULT		"01"
#define	MCL_PROFILE_McpuNo_DEFAULT		"FF"
#define MCL_PROFILE_WaitTime_DEFAULT	"7"
/*2007.03.27 TCS若森 三菱Fx_Interval対応*/
#define MCL_PROFILE_FxInterval_DEFAULT	"30"


/*-------------------------------------------------------------
 * 三菱シーケンサ機種
 *-------------------------------------------------------------*/
#define		MCAL_A_SERIES	0			/* Aシリーズ		ダミー	*/
#define		MCAL_FX_SERIES	1			/* ＦＸⅢ以外の機種 		*/
#define		MCAL_FX3_SERIES	2			/* ＦＸⅢシリーズ			*/
#define		MCAL_SS_SERIES	3			/* FX1,2シリーズ			*//*ADD:MOGAMI*/
#define		MCAL_A1_SERIES	4			/* Aシリーズ高機能機 QR,QW,JR,JW機能装備 AnA/AnU CPU */
#define		MCAL_A2_SERIES	5			/* Aシリーズ低機能機 上記機能無し                    */

/*-------------------------------------------------------------
 * 三菱シーケンサ操作
 *-------------------------------------------------------------*/
#define		MCL_COMMAND_READ	0
#define		MCL_COMMAND_WRITE	1
#define		MCL_COMMAND_SET		2
#define		MCL_COMMAND_MONSET	3
#define		MCL_COMMAND_MONREAD	4

/*-------------------------------------------------------------
* Aシリーズ用変数種別定義
*--------------------------------------------------------------*/
#define  MCL_BIT_WORD_X		0x90
#define  MCL_BIT_WORD_Y		0x91
#define  MCL_BIT_WORD_M		0x92
#define  MCL_BIT_WORD_SM	0x93
#define  MCL_BIT_WORD_L		0x94
#define  MCL_BIT_WORD_S		0x95
#define  MCL_BIT_WORD_B		0x96
#define  MCL_BIT_WORD_F		0x97
#define  MCL_BIT_WORD_TS	0x98
#define  MCL_BIT_WORD_TC	0x99
#define  MCL_BIT_WORD_CS	0x9A
#define  MCL_BIT_WORD_CC	0x9B
#define  MCL_WORD_D			0x9C
#define  MCL_WORD_SD		0x9D
#define  MCL_WORD_W			0x9E
#define  MCL_WORD_R			0x9F
#define  MCL_WORD_ExtR		0xB0
#define  MCL_WORD_TN		0xA0
#define  MCL_WORD_CN		0xA1

#define  MCL_BIT_X			0x10
#define  MCL_BIT_Y			0x11
#define  MCL_BIT_M			0x12
#define  MCL_BIT_SM			0x13
#define  MCL_BIT_L			0x14
#define  MCL_BIT_S			0x15
#define  MCL_BIT_B			0x16
#define  MCL_BIT_F			0x17
#define  MCL_BIT_TS			0x18
#define  MCL_BIT_TC			0x19
#define  MCL_BIT_CS			0x1A
#define  MCL_BIT_CC			0x1B
#define  MCL_WORD_BIT_D		0x1C
#define  MCL_WORD_BIT_SD	0x1D
#define  MCL_WORD_BIT_W		0x1E
#define  MCL_WORD_BIT_R		0x1F
#define  MCL_WORD_BIT_ExtR	0x30


/*-------------------------------------------------------------
 * アクセスサイズ
 *-------------------------------------------------------------*/
#define MCL_acBIT	0
#define MCL_acWORD	1
#define MCL_acDWORD	2
/*-------------------------------------------------------------
 * 読込コマンド(FINS0101)最大数
 *-------------------------------------------------------------*/
#define		MCL_RBT_NUM_MAX	256			/* BIT領域 BIT読込最大数 	*/
#define		MCL_RBW_NUM_MAX	 32			/* BIT領域 WORD読込最大数 	*/
#define		MCL_RCH_NUM_MAX	 64			/* WORD領域 WORD読込最大数 	*/
#define		MCL_RWB_NUM_MAX	 32			/* WORD領域 BIT読込最大数 	*/

/*-------------------------------------------------------------
 * コマンド長定義
 *-------------------------------------------------------------*/
#define	MCL_CMDLEN0101		8			/* FINS0101コマンド長	*/
#define	MCL_CMDLEN0501		2			/* FINS0501コマンド長	*/

enum{
	eFinsMcmd,
	eFinsScmd,
	eFinsVarKind,
	eFinsBlockNo,
	eFinsAddress = 5,
	eFinsBOffset = 7,
	eFinsReadNum
};
	
/* 書込みコマンド(FINS0102)最大数 */
#define		MCL_WCH_NUM_MAX	 	64			/* WORD領域 WORD書込最大数 		*/
#define		MCL_DWCH_NUM_MAX	32			/* DWORD領域DWORD書き込み最大数 */
#define		MCL_WBW_NUM_MAX	 	10			/* BIT領域 WORD書込最大数 		*/

/* 複合読出し登録(FINS0111)最大数 */
#define		FINS_QQ_VARINFO_MAX 20			/* 書込最大数 	*/

/* 強制セットリセット(FINS2301)最大数 */
#define		FINS2301_VARINFO_MAX 20			/* 書込最大数 	*/

/*-------------------------------------------------------------
 * MCAL(計算機リンク)特定のINIファイル設定用
 *-------------------------------------------------------------*/
typedef struct {
	BYTE	MCAL_Type;	/* 計算機シリーズ種別		*/
	BYTE	MCAL_PLC[2];	/* PLC メモリスイッチ設定値	*/
	BYTE	PC_No[2];		/* PT  メモリスイッチ設定値	*/
	BYTE	Send_Wait;	/* 伝送WAIT時間設定値		*/
	BOOL	readFlg;	/* 読込済み確認フラグ		*/
} tMCAL_Profile, *pMCAL_Profile;


 /*-------------------------------------------------------------
 * プロトタイプ宣言
 *-------------------------------------------------------------*/
EXPORT	DWORD	MCL_Ini( void );
EXPORT	DWORD	MCL_TxS( void );
EXPORT	DWORD	MCL_RxS( void );

EXPORT	DWORD	MCF_Deco( void );

EXPORT	DWORD	MCF_Enc( void );

EXPORT	DWORD	MCL_FINStoSerial(void);

EXPORT	long	MCL_CheckResponse( pMultiMsg pSendMsg, pMultiMsg pRecvMsg );

EXPORT	void	MCL_ReadProfile( void);

#ifdef __cplusplus
};
#endif /* __cplusplus */

#endif	/* _MCL_TRANS_H_ */

