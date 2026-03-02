/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999 - 2001
 *		All Rights Reserved
 *-----------------------------------------------------*/
#ifndef _MCLQ_CONV_H_	/* 重複読込防止 */
#define _MCLQ_CONV_H_

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


/*-------------------------------------------------------------
 * MCLQ マクロ定義
 *-------------------------------------------------------------*/
/* MCLQエントリ名称(.INI file) */
#define cPROFILE_FILENAME_HOSTTABLE			"Hosttable.ini"	/* Hosttable.ini				*/
#define cPROFILE_HOSTSNUM					"Hosts"			/* Hosts						*/
#define cPROFILE_HOSTNAME					"HOST%d"		/* HOST?						*/
#define cPROFILE_HOSTTYPE					"HostType"		/* HostType						*/
#define cPROFILE_NETADDR					"NetAddr"		/* NetAddr						*/
#define cPROFILE_NODEADDR					"NodeAddr"		/* NodeAddr						*/
#define MCLQ_PROFILE_MINETWORKADDR			"MiNetworkAddr" /* ネットワークアドレス			*/
#define MCLQ_PROFILE_MHostStnNo				"MHostStnNo"	/* 自局番号						*/

/* MCLQデフォルト値(.INI file) */
#define cPROFILE_HOSTSNUM_DEFAULT			"0"				/* default : 0					*/
#define cPROFILE_HOSTTYPE_DEFAULT			"0"				/* default : 0					*/
#define cPROFILE_NODEADDR_DEFAULT			"1"				/* default : 1					*/
#define cPROFILE_NETADDR_DEFAULT			"0"				/* NetAddr						*/
#define MCLQ_PROFILE_MINETWORKADDR_DEFAULT	"0.0.255.1023.0"/* default : 0.0.255.1023.0		*/
#define MCLQ_PROFILE_StnNo_DEFAULT			"0"				/* default : 0					*/
#define MCLQ_PROFILE_NetWorkNo_DEFAULT		"0"				/* default : 0					*/
#define MCLQ_PROFILE_PCNo_DEFAULT			"255"			/* default : 255				*/
#define MCLQ_PROFILE_ModuleIONo_DEFAULT		"1023"			/* default : 1023				*/
#define MCLQ_PROFILE_ModuleStnNo_DEFAULT	"0"				/* default : 0					*/
#define MCLQ_PROFILE_MHostStnNo_DEFAULT		"0"				/* default : 0					*/

/* MCLQ	HostType値 */
#define MCLQ_HOSTTYPE						26				/* 三菱Qシリーズホストタイプ	*/

#define MCLQ_READ_NUM_MAX					128				/* 最大読出要素数				*/
#define MCLQ_WRITE_NUM_MAX					256				/* 最大書込要素数				*/
#define MCLQ_SETRESET_NUM_MAX				80				/* 最大接点書込要素数			*/
#define MCLQ_NODE_MIN						1				/* 最小ノード番号(ホストID)		*/
#define MCLQ_NODE_MAX						254				/* 最大ノード番号(ホストID)		*/
#define MCLQ_BLOCKNO_MAX					511				/* 最大ブロック番号				*/
#define	MCLQ_RESET_CMD4000					0x4000			/* 強制Resetコード				*/
#define	MCLQ_RESET_CMD0000					0x0000			/* 強制Resetコード				*/
#define	MCLQ_SET_CMD4001					0x4001			/* 強制Setコード				*/
#define	MCLQ_SET_CMD0001					0x0001			/* 強制Setコード				*/

/* シリアルコマンドコード(固定値) */
#define MCLQ_DLE_CODE						0x10			/* DLEコード					*/
#define MCLQ_STX_CODE						0x02			/* STXコード					*/
#define MCLQ_ETX_CODE						0x03			/* ETXコード					*/
#define MCLQ_FRAME_NO						0xF8			/* フレーム識別番号				*/

#define MCLQ_CMDCODE0101					0x0401			/* 一括読出コマンドコード		*/
#define MCLQ_CMDCODE0102					0x1401			/* 一括書込コマンドコード		*/
#define MCLQ_CMDCODE0110					0x0802			/* モニタコマンドコード			*/
#define MCLQ_CMDCODE0111					0x0801			/* モニタ登録コマンドコード		*/




#define MCLQ_CMDCODE2301					0x1402			/* ランダム書込みコマンドコード */
#define MCLQ_CMDCODE0501					0x0101			/* CPU形名読出コマンドコード	*/

#define MCLQ_SUBCMDCODE_READ_WRITE_CTRL		0x0000			/* サブコード0101_0102_0111_0501*/
#define MCLQ_SUBCMDCODE_SETRESET			0x0001			/* サブコード2301				*/

#define	MCLQ_RESET							0x00			/* 指定状態Resetコード			*/
#define	MCLQ_SET							0x01			/* 指定状態Setコード			*/

/* FINS書込みデータサイズ最大値	*/
#define	MCLQ_FINS_WRITEVARIABLE_MAX		( cFINSMSG_SIZE - sizeof(tMclQ_FinsWriteCmdHeader))

/*-------------------------------------------------------------
 * コマンド長定義
 *-------------------------------------------------------------*/
#define MCLQ_CMDLEN0101						10				/* FINS0101拡張コマンド長		*/
#define MCLQ_CMDLEN0102						12				/* FINS0102拡張コマンド長(MIN)	*/
#define MCLQ_CMDLEN2301						12				/* FINS2301コマンド長(MIN)		*/
#define MCLQ_CMDLEN0501						2				/* FINS0501コマンド長			*/

/*-------------------------------------------------------------
* MCLQ変数種別定義
*--------------------------------------------------------------*/
#define MCLQ_BIT_WORD_X						0x90			/* 入力リレー(WORD)				*/
#define MCLQ_BIT_WORD_Y						0x91			/* 出力リレー(WORD)				*/
#define MCLQ_BIT_WORD_M						0x92			/* 補助リレー(WORD)				*/
#define MCLQ_BIT_WORD_SM					0x93			/* 特殊補助リレー(WORD)			*/
#define MCLQ_BIT_WORD_L						0x94			/* ラッチリレー(WORD)			*/
#define MCLQ_BIT_WORD_S						0x95			/* ステップリレー(WORD)			*/
#define MCLQ_BIT_WORD_V						0xA2			/* エッジリレー(WORD)			*/
#define MCLQ_BIT_WORD_B						0x96			/* リンクリレー(WORD)			*/
#define MCLQ_BIT_WORD_SB					0xA6			/* 特殊リンクリレー(WORD)		*/
#define MCLQ_BIT_WORD_F						0x97			/* アナンシェータ(WORD)			*/
#define MCLQ_BIT_WORD_TS					0x98			/* タイマ接点(WORD)				*/
#define MCLQ_BIT_WORD_TC					0x99			/* タイマコイル(WORD)			*/
#define MCLQ_BIT_WORD_CS					0x9A			/* カウンタ接点(WORD)			*/
#define MCLQ_BIT_WORD_CC					0x9B			/* カウンタコイル(WORD)			*/
#define MCLQ_BIT_WORD_SS					0xA3			/* 積算タイマ接点(WORD)			*/
#define MCLQ_BIT_WORD_SC					0xA4			/* 積算タイマコイル(WORD)		*/
#define MCLQ_WORD_D							0x9C			/* データレジスタ(WORD)			*/
#define MCLQ_WORD_SD						0xAC			/* 特殊データレジスタ(WORD)		*/
#define MCLQ_WORD_W							0x9E			/* リンクレジスタ(WORD)			*/
#define MCLQ_WORD_SW						0xAE			/* 特殊リンクレジスタ(WORD)		*/
#define MCLQ_WORD_R							0x9F			/* ファイルレジスタ(WORD)		*/
#define MCLQ_WORD_ExtR						0xB0			/* 拡張ファイルレジスタ(WORD)	*/
#define MCLQ_WORD_TN						0xA0			/* タイマ現在値(WORD)			*/
#define MCLQ_WORD_CN						0xA1			/* カウンタ現在値(WORD)			*/
#define MCLQ_WORD_SN						0xA5			/* 積算タイマ現在値(WORD)		*/

#define MCLQ_BIT_X							0x10			/* 入力リレー(BIT)				*/
#define MCLQ_BIT_Y							0x11			/* 出力リレー(BIT)				*/
#define MCLQ_BIT_M							0x12			/* 補助リレー(BIT)				*/
#define MCLQ_BIT_SM							0x13			/* 特殊補助リレー(BIT)			*/
#define MCLQ_BIT_L							0x14			/* ラッチリレー(BIT)			*/
#define MCLQ_BIT_S							0x15			/* ステップリレー(BIT)			*/
#define MCLQ_BIT_V							0x22			/* エッジリレー(BIT)			*/
#define MCLQ_BIT_B							0x16			/* リンクリレー(BIT)			*/
#define MCLQ_BIT_SB							0x26			/* 特殊リンクリレー(BIT)		*/
#define MCLQ_BIT_F							0x17			/* アナンシェータ(BIT)			*/
#define MCLQ_BIT_TS							0x18			/* タイマ接点(BIT)				*/
#define MCLQ_BIT_TC							0x19			/* タイマコイル(BIT)			*/
#define MCLQ_BIT_CS							0x1A			/* カウンタ接点(BIT)			*/
#define MCLQ_BIT_CC							0x1B			/* カウンタコイル(BIT)			*/
#define MCLQ_BIT_SS							0x23			/* 積算タイマ接点(BIT)			*/
#define MCLQ_BIT_SC							0x24			/* 積算タイマコイル(BIT)		*/
#define MCLQ_WORD_BIT_D						0x1C			/* データレジスタ(BIT)			*/
#define MCLQ_WORD_BIT_SD					0x2C			/* 特殊データレジスタ(BIT)		*/
#define MCLQ_WORD_BIT_W						0x1E			/* リンクレジスタ(BIT)			*/
#define MCLQ_WORD_BIT_SW					0x2E			/* 特殊リンクレジスタ(BIT)		*/
#define MCLQ_WORD_BIT_R						0x1F			/* ファイルレジスタ(BIT)		*/
#define MCLQ_WORD_BIT_ExtR					0x30			/* 拡張ファイルレジスタ(BIT)	*/

/*-------------------------------------------------------------
* MCLQデバイスコード定義(バイナリコード時)
*--------------------------------------------------------------*/
#define MCLQ_DEVCODE_X						0x9C			/* 入力リレー					*/
#define MCLQ_DEVCODE_Y						0x9D			/* 出力リレー					*/
#define MCLQ_DEVCODE_M						0x90			/* 補助リレー					*/
#define MCLQ_DEVCODE_SM						0x91			/* 特殊補助リレー				*/
#define MCLQ_DEVCODE_L						0x92			/* ラッチリレー					*/
#define MCLQ_DEVCODE_S						0x98			/* ステップリレー				*/
#define MCLQ_DEVCODE_V						0x94			/* エッジリレー					*/
#define MCLQ_DEVCODE_B						0xA0			/* リンクリレー					*/
#define MCLQ_DEVCODE_SB						0xA1			/* 特殊リンクリレー				*/
#define MCLQ_DEVCODE_F						0x93			/* アナンシェータ				*/
#define MCLQ_DEVCODE_TS						0xC1			/* タイマ接点					*/
#define MCLQ_DEVCODE_TC						0xC0			/* タイマコイル					*/
#define MCLQ_DEVCODE_CS						0xC4			/* カウンタ接点					*/
#define MCLQ_DEVCODE_CC						0xC3			/* カウンタコイル				*/
#define MCLQ_DEVCODE_SS						0xC7			/* 積算タイマ接点				*/
#define MCLQ_DEVCODE_SC						0xC6			/* 積算タイマコイル				*/
#define MCLQ_DEVCODE_D						0xA8			/* データレジスタ				*/
#define MCLQ_DEVCODE_SD						0xA9			/* 特殊データレジスタ			*/
#define MCLQ_DEVCODE_W						0xB4			/* リンクレジスタ				*/
#define MCLQ_DEVCODE_SW						0xB5			/* 特殊リンクレジスタ			*/
#define MCLQ_DEVCODE_R						0xAF			/* ファイルレジスタ				*/
#define MCLQ_DEVCODE_ExtR					0xB0			/* 拡張ファイルレジスタ			*/
#define MCLQ_DEVCODE_TN						0xC2			/* タイマ現在値					*/
#define MCLQ_DEVCODE_CN						0xC5			/* カウンタ現在値				*/
#define MCLQ_DEVCODE_SN						0xC8			/* 積算タイマ現在値				*/


#define	BINtoASC(x)		(((x) < 0x0a)?((x) | '0'):((x)-0x0a+'A'))
#define	ASCtoBIN(x,y)	( ( ( ((x) < 'A') ? ((x) & 0x0f) : ((x)-'A'+0x0a) ) << 4) | \
						  ( ((y) < 'A') ? ((y) & 0x0f) : ((y)-'A'+0x0a) ) )

/*-------------------------------------------------------------
 * データ構造定義
 *-------------------------------------------------------------*/
typedef struct {
	BYTE						type;			/* 変数種別				 */
	tBigEndian 					BlockNo;		/* ブロック番号			 */
	tChannelOffset				offset;			/* 開始Address			 */
	BYTE						relay;			/* 読出開始Address(bit)	 */
}tMclQFinsPduVarInfo,*pMclQFinsPduVarInfo;

#define tSUM					tBigEndian		/* BigEndian型のSUM		 */

/*-------------------------------------------------------------
 * シリアルコマンド構造体 共通フォーマット
 *-------------------------------------------------------------*/
/* <正常>書込コマンド用レスポンスフォーマット */
/* <異常>Response Format */
typedef struct {
	BYTE						Dle1;			/* DLEコード			 */
	BYTE						Stx;			/* STXコード			 */
	tNumberOfFactor				DataByteNum;	/* データバイト数		 */
	BYTE						FrameNo;		/* フレーム識別番号		 */
	BYTE						StationNo;		/* 局番号 				 */
	BYTE						NetworkNo;		/* ネットワーク番号		 */
	BYTE						PCNo;			/* PC番号				 */
	tNumberOfFactor				ModuleIONo;		/* 要求先ユニットI/O番号 */
	BYTE						ModuleStnNo;	/* 要求先ユニット局番号	 */
	BYTE						HostStationNo;	/* 自局番号				 */
	tBigEndian					CmdCode;		/* 応答識別コード		 */
	tBigEndian					EndCode;		/* 終了orエラーコード	 */
	BYTE						Dle2;			/* DLEコード			 */
	BYTE						Etx;			/* ETXコード			 */
	tSUM						SumCode;		/* サムチェックコード	 */
} tMclQ_SerResCommonCommand,*pMclQ_SerResCommonCommand;

/*-------------------------------------------------------------
 * FINSコマンド構造体0101
 *-------------------------------------------------------------*/
/* FINS0101 Command Format */
typedef struct {
	tFinsPduCommandCode			commandCode;	/* $01$01				  */
	tMclQFinsPduVarInfo			varInfo;		/* 種別,ブロックNo,offset */
	tNumberOfFactor				factor;			/* 要素数				  */
} tMclQ_FinsPduReadCommand, *pMclQ_FinsPduReadCommand;

/*-------------------------------------------------------------
 * シリアルコマンド構造体0101
 *-------------------------------------------------------------*/
/* FINS0101 Serial Format */
typedef struct {
	BYTE						Dle1;			/* DLEコード			 */
	BYTE						Stx;			/* STXコード			 */
	tNumberOfFactor				DataByteNum;	/* データバイト数		 */
	BYTE						FrameNo;		/* フレーム識別番号		 */
	BYTE						StationNo;		/* 局番号 				 */
	BYTE						NetworkNo;		/* ネットワーク番号		 */
	BYTE						PCNo;			/* PC番号				 */
	tNumberOfFactor				ModuleIONo;		/* 要求先ユニットI/O番号 */
	BYTE						ModuleStnNo;	/* 要求先ユニット局番号	 */
	BYTE						HostStationNo;	/* 自局番号				 */
	tBigEndian					CmdCode;		/* コマンドコード		 */
	tBigEndian					SCmdCode;		/* サブコマンドコード	 */
	BYTE						Offset[3];		/* 先頭デバイス			 */
	BYTE						DeviceCode;		/* デバイスコード		 */
	tNumberOfFactor				DeviceNum;		/* デバイス点数			 */
} tMclQ_SerReadCmd,*pMclQ_SerReadCmd;

/* FINS0101 Serial Format*/
typedef struct {
	tMclQ_SerReadCmd			SerReadCmd;													/* DLE〜デバイス点数						 */
	BYTE						SerCmdData[cFINSMSG_SIZE - sizeof(tMclQ_SerReadCmd)];		/* 残りデータ DLE〜サムチェックコード		 */
} tMclQ_SerReadCommand,*pMclQ_SerReadCommand;


/* FINS0101 Response Format */
typedef struct {
	BYTE						Dle1;			/* DLEコード			 */
	BYTE						Stx;			/* STXコード			 */
	tNumberOfFactor				DataByteNum;	/* データバイト数		 */
	BYTE						FrameNo;		/* フレーム識別番号		 */
	BYTE						StationNo;		/* 局番号 				 */
	BYTE						NetworkNo;		/* ネットワーク番号		 */
	BYTE						PCNo;			/* PC番号				 */
	tNumberOfFactor				ModuleIONo;		/* 要求先ユニットI/O番号 */
	BYTE						ModuleStnNo;	/* 要求先ユニット局番号	 */
	BYTE						HostStationNo;	/* 自局番号				 */
	tBigEndian					CmdCode;		/* 応答識別コード		 */
	tBigEndian					EndCode;		/* 終了コード			 */
} tMclQ_SerResReadCmd,*pMclQ_SerResReadCmd;

/* FINS0101 <正常>SerialResponse Format レスポンスデータ分あり*/
typedef struct {
	tMclQ_SerResReadCmd			readCmd;													/* DLE〜終了コード							 */
	BYTE						data[cFINSMSG_SIZE - sizeof(tMclQ_SerResReadCmd)];			/* 読出データ〜DLE,ETX,サムチェックコード	 */
} tMclQ_SerResReadCommand,*pMclQ_SerResReadCommand;

/*-------------------------------------------------------------
 * FINSコマンド構造体0102
 *-------------------------------------------------------------*/
/* 書込データより前部分のコマンド長が欲しい為に外出ししています */
typedef struct {
	tFinsPduCommandCode			commandCode;	/* $01$02				  */
	tMclQFinsPduVarInfo			varInfo;		/* 種別,ブロックNo,offset */
	tNumberOfFactor				factor;			/* 要素数				  */
} tMclQ_FinsWriteCmdHeader, *pMclQ_FinsWriteCmdHeader;

/* FINS0102 Command Format */
typedef struct {
	tMclQ_FinsWriteCmdHeader	header;														/* コマンドコード〜要素数まで				 */
	BYTE  						data[MCLQ_FINS_WRITEVARIABLE_MAX];							/* 書込データ								 */
} tMclQ_FinsPduWriteCommand, *pMclQ_FinsPduWriteCommand;

/*-------------------------------------------------------------
 * シリアルコマンド構造体0102
 *-------------------------------------------------------------*/
/* FINS0102 Serial Format */
typedef struct {
	BYTE						Dle1;			/* DLEコード			 */
	BYTE						Stx;			/* STXコード			 */
	tNumberOfFactor				DataByteNum;	/* データバイト数		 */
	BYTE						FrameNo;		/* フレーム識別番号		 */
	BYTE						StationNo;		/* 局番号 				 */
	BYTE						NetworkNo;		/* ネットワーク番号		 */
	BYTE						PCNo;			/* PC番号				 */
	tNumberOfFactor				ModuleIONo;		/* 要求先ユニットI/O番号 */
	BYTE						ModuleStnNo;	/* 要求先ユニット局番号	 */
	BYTE						HostStationNo;	/* 自局番号				 */
	tBigEndian					CmdCode;		/* コマンドコード		 */
	tBigEndian					SCmdCode;		/* サブコマンドコード	 */
	BYTE						Offset[3];		/* 先頭デバイス			 */
	BYTE						DeviceCode;		/* デバイスコード		 */
	tNumberOfFactor				DeviceNum;		/* デバイス点数			 */
} tMclQ_SerWriteCmd,*pMclQ_SerWriteCmd;

/* FINS0102 Serial Format 書込データ分あり */
typedef struct {
	tMclQ_SerWriteCmd			SerWriteCmd;												/* DLE〜デバイス点数						 */
	BYTE						SerCmdData[cFINSMSG_SIZE - sizeof(tMclQ_SerWriteCmd)];		/* 残りデータ 書込データ〜サムチェックコード */
} tMclQ_SerWriteCommand,*pMclQ_SerWriteCommand;

/*-------------------------------------------------------------
 * FINSコマンド構造体0110
 *-------------------------------------------------------------*/
typedef struct {
	tFinsPduCommandCode			commandCode;	/* $01$10				  */
} tMclQ_FinsQQReadCmdHeader, *pMclQ_FinsQQReadCmdHeader;

/*-------------------------------------------------------------
 * シリアルコマンド構造体0110
 *-------------------------------------------------------------*/
/* FINS0110 Serial Format */
typedef struct {
	BYTE						Dle1;			/* DLEコード			 */
	BYTE						Stx;			/* STXコード			 */
	tNumberOfFactor				DataByteNum;	/* データバイト数		 */
	BYTE						FrameNo;		/* フレーム識別番号		 */
	BYTE						StationNo;		/* 局番号 				 */
	BYTE						NetworkNo;		/* ネットワーク番号		 */
	BYTE						PCNo;			/* PC番号				 */
	tNumberOfFactor				ModuleIONo;		/* 要求先ユニットI/O番号 */
	BYTE						ModuleStnNo;	/* 要求先ユニット局番号	 */
	BYTE						HostStationNo;	/* 自局番号				 */
	tBigEndian					CmdCode;		/* コマンドコード		 */
	tBigEndian					SCmdCode;		/* サブコマンドコード	 */
} tMclQ_SerMonCmd,*pMclQ_SerMonCmd;

/* FINS0110 Serial Format データ分あり */
typedef struct {
	tMclQ_SerMonCmd		SerMonCmd;													/* DLE〜デバイス点数						 */
	BYTE				SerCmdData[cFINSMSG_SIZE - sizeof(tMclQ_SerMonCmd)];		/* 残りデータ 書込データ〜サムチェックコード */
} tMclQ_SerMonCommand,*pMclQ_SerMonCommand;

/*-------------------------------------------------------------
 * FINSコマンド構造体0111
 *-------------------------------------------------------------*/
typedef struct {
	tFinsPduCommandCode			commandCode;	/* $01$11				  */
	tMclQFinsPduVarInfo			varInfo;		/* 種別,ブロックNo,offset */
} tMclQ_FinsQQEntryCmdHeader, *pMclQ_FinsQQEntryCmdHeader;

/*-------------------------------------------------------------
 * シリアルコマンド構造体0111
 *-------------------------------------------------------------*/
typedef struct {
	BYTE						Offset[3];		/* 先頭デバイス			 */
	BYTE						DeviceCode;		/* デバイスコード		 */
}tMclQ_SerDeviceInfo, *pMclQ_SerDeviceInfo;

/* FINS0111 Serial Format */
typedef struct {
	BYTE						Dle1;			/* DLEコード			 */
	BYTE						Stx;			/* STXコード			 */
	tNumberOfFactor				DataByteNum;	/* データバイト数		 */
	BYTE						FrameNo;		/* フレーム識別番号		 */
	BYTE						StationNo;		/* 局番号 				 */
	BYTE						NetworkNo;		/* ネットワーク番号		 */
	BYTE						PCNo;			/* PC番号				 */
	tNumberOfFactor				ModuleIONo;		/* 要求先ユニットI/O番号 */
	BYTE						ModuleStnNo;	/* 要求先ユニット局番号	 */
	BYTE						HostStationNo;	/* 自局番号				 */
	tBigEndian					CmdCode;		/* コマンドコード		 */
	tBigEndian					SCmdCode;		/* サブコマンドコード	 */
	BYTE						NumOfWord;		/* ワードアクセス点数	 */
	BYTE						NumOfDWord;		/* ダブルワードアクセス点数	 */
} tMclQ_SerMonEntryCmd,*pMclQ_SerMonEntryCmd;

/* FINS0111 Serial Format データ分あり */
typedef struct {
	tMclQ_SerMonEntryCmd		SerMonEntryCmd;												/* DLE〜デバイス点数						 */
	BYTE						SerCmdData[cFINSMSG_SIZE - sizeof(tMclQ_SerMonEntryCmd)];		/* 残りデータ 書込データ〜サムチェックコード */
} tMclQ_SerMonEntryCommand,*pMclQ_SerMonEntryCommand;

/*-------------------------------------------------------------
 * FINSコマンド構造体2301
 *-------------------------------------------------------------*/
/* FINS2301 Command Format */
typedef struct {
	tSetReset					setReset;		/* 強制セット・リセット	  */
	tMclQFinsPduVarInfo			varInfo;		/* 種別,ブロックNo,offset */
} tMCLQ_FinsSetResetData;

typedef struct {
	tFinsPduCommandCode			commandCode;												/* $23$01									 */
	tNumberOfFactor				factor;														/* 要素数									 */
	tMCLQ_FinsSetResetData		data[MCLQ_SETRESET_NUM_MAX];								/* Set/Reset,変数種別,オフセット			 */
} tMclQ_FinsPduSetResetCommand, *pMclQ_FinsPduSetResetCommand;

/*-------------------------------------------------------------
 * シリアルコマンド構造体2301
 *-------------------------------------------------------------*/
/* FINS2301 Serial Format */
typedef struct {
	BYTE						Dle1;			/* DLEコード			 */
	BYTE						Stx;			/* STXコード			 */
	tNumberOfFactor				DataByteNum;	/* データバイト数		 */
	BYTE						FrameNo;		/* フレーム識別番号		 */
	BYTE						StationNo;		/* 局番号 				 */
	BYTE						NetworkNo;		/* ネットワーク番号		 */
	BYTE						PCNo;			/* PC番号				 */
	tNumberOfFactor				ModuleIONo;		/* 要求先ユニットI/O番号 */
	BYTE						ModuleStnNo;	/* 要求先ユニット局番号	 */
	BYTE						HostStationNo;	/* 自局番号				 */
	tBigEndian					CmdCode;		/* コマンドコード		 */
	tBigEndian					SCmdCode;		/* サブコマンドコード	 */
	BYTE						DeviceNum;		/* ビットアクセス点数	 */
} tMclQ_SerSetResetCmd,*pMclQ_SerSetResetCmd;

/* FINS2301 Serial Format 書込データ分あり */
typedef struct {
	tMclQ_SerSetResetCmd		SerSetResetCmd;												/* DLE〜ビットアクセス点数					 */
	BYTE						SerCmdData[cFINSMSG_SIZE - sizeof(tMclQ_SerSetResetCmd)];	/* 残りデータ 書込データ〜サムチェックコード */
} tMclQ_SerSetResetCommand,*pMclQ_SerSetResetCommand;

/*-------------------------------------------------------------
 * シリアルコマンド構造体0501
 *-------------------------------------------------------------*/
/* FINS0501 Serial Format */
typedef struct {
	BYTE						Dle1;			/* DLEコード			 */
	BYTE						Stx;			/* STXコード			 */
	tNumberOfFactor				DataByteNum;	/* データバイト数		 */
	BYTE						FrameNo;		/* フレーム識別番号		 */
	BYTE						StationNo;		/* 局番号 				 */
	BYTE						NetworkNo;		/* ネットワーク番号		 */
	BYTE						PCNo;			/* PC番号				 */
	tNumberOfFactor				ModuleIONo;		/* 要求先ユニットI/O番号 */
	BYTE						ModuleStnNo;	/* 要求先ユニット局番号	 */
	BYTE						HostStationNo;	/* 自局番号				 */
	tBigEndian					CmdCode;		/* コマンドコード		 */
	tBigEndian					SCmdCode;		/* サブコマンドコード	 */
} tMclQ_SerCtrlInfoCmd,*pMclQ_SerCtrlInfoCmd;

/* FINS0501 Serial Format*/
typedef struct {
	tMclQ_SerCtrlInfoCmd		SerCtrlInfoCmd;												/* DLE〜サブコマンドコード					 */
	BYTE						SerCmdData[cFINSMSG_SIZE - sizeof(tMclQ_SerCtrlInfoCmd)];	/* 残りデータ DLE〜サムチェックコード		 */
} tMclQ_SerCtrlInfoCommand,*pMclQ_SerCtrlInfoCommand;

/* FINS0501 Response Format */
typedef struct {
	BYTE						Dle1;			/* DLEコード			 */
	BYTE						Stx;			/* STXコード			 */
	tNumberOfFactor				DataByteNum;	/* データバイト数		 */
	BYTE						FrameNo;		/* フレーム識別番号		 */
	BYTE						StationNo;		/* 局番号 				 */
	BYTE						NetworkNo;		/* ネットワーク番号		 */
	BYTE						PCNo;			/* PC番号				 */
	tNumberOfFactor				ModuleIONo;		/* 要求先ユニットI/O番号 */
	BYTE						ModuleStnNo;	/* 要求先ユニット局番号	 */
	BYTE						HostStationNo;	/* 自局番号				 */
	tBigEndian					CmdCode;		/* 応答識別コード		 */
	tBigEndian					EndCode;		/* 終了コード			 */
	BYTE						CtrlType[16];	/* 形名					 */
	tNumberOfFactor				CtrlCode;		/* 形名コード			 */
	BYTE						Dle2;			/* DLEコード			 */
	BYTE						Etx;			/* ETXコード			 */
	tSUM						SumCode;		/* サムチェックコード	 */
} tMclQ_SerResCtrlInfoCommand,*pMclQ_SerResCtrlInfoCommand;

/*-------------------------------------------------------------
 * MCLQ特定のINIファイル設定用
 *-------------------------------------------------------------*/
typedef struct {
	BYTE	MCLQ_NetWorkNo;			/* ネットワーク番号		 */
	BYTE	MCLQ_PCNo;				/* PC番号				 */
	WORD	MCLQ_ModuleIONo;		/* 要求先ユニットI/O番号 */
	BYTE	MCLQ_ModuleStnNo;		/* 要求先ユニット局番号	 */
} tMCLQ_Profile, *pMCLQ_Profile;

/*-------------------------------------------------------------
 * MCLQ列挙型定義
 *-------------------------------------------------------------*/
/* MCLQデバイスタイプ */
typedef enum {
	MCLQ_DEVICE_BIT,			/* ビットデバイス		 */
	MCLQ_DEVICE_WORD,			/* ワード(Ch)デバイス	 */
	MCLQ_DEVICE_UNKNOWN			/* 不明デバイス			 */
}MCLQ_DeviceType;

/*-------------------------------------------------------------
* プロトタイプ宣言
*-------------------------------------------------------------*/
EXPORT	void			MCLQ_ReadProfile( void );
EXPORT	void			MCLQ_ReadNetworkAddr( void );

EXPORT	DWORD			MCLQ_FINStoSerial( void );
EXPORT	DWORD			MCLQ_SerialtoFINS( void );

EXPORT	DWORD			MCLQ_RecvSerialData( pMultiMsg pRecvMsg );
EXPORT	BOOL			MCLQ_CheckRecvData( int iLength, BYTE *msg );
EXPORT	DWORD			MCLQ_CheckResponse( pMultiMsg pRecvMsg );



#ifdef __cplusplus
};
#endif /* __cplusplus */

#endif	/* _MCLQ_CONV_H_ */

