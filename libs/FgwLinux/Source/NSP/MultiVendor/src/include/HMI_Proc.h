/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999 - 2001
 *		All Rights Reserved
 *-----------------------------------------------------*/
#ifndef _HMI_PROC_H_
#define _HMI_PROC_H_

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/*-------------------------------------------------------------
 * 変数エリアの読出 (0101) / 書込 (0102)
 *-------------------------------------------------------------*/
#define	FINS_CMDLEN0101			10	/* FINS0101コマンド長 → $01$01〜読出要素数まで			*/
#define	FINS_CMDLEN0102			10	/* FINS0102コマンド長 → $01$02〜書込要素数まで			*/
#define	FINS_CMDLEN2301			12	/* FINS2301コマンド長 → $23$01〜強制位置Addressまで	*/

#define	HMI_READ_CMDLEN			17	/* HMI読出コマンド長(DB無)  → $21〜BCCまで					*/
#define	HMI_READ_DB_CMDLEN		19	/* HMI読出コマンド長(DB有)  → $21〜BCCまで					*/
#define	HMI_WRITE_CMDLEN		17	/* HMI書込コマンド長(DB無)  → $21〜BCCまで(但し書込データは除く)	*/
#define	HMI_WRITE_DB_CMDLEN		19	/* HMI書込コマンド長(DB有)  → $21〜BCCまで(但し書込データは除く)	*/
#define	HMI_SETRESET_CMDLEN		16	/* HMI接点書込コマンド長    → $21〜BCCまで					*/
#define	HMI_CONNECT1_CMDLEN		13	/* HMI接続確認コマンド1長   → $21〜BCCまで					*/
#define	HMI_CONNECT2_CMDLEN		14	/* HMI接続確認コマンド2長   → $21〜BCCまで					*/
#define	HMI_CONNECT3_CMDLEN		26	/* HMI接続確認コマンド3長   → $01〜BCCまで					*/
#define	HMI_CONNECT4_CMDLEN		29	/* HMI接続確認コマンド4長   → $21〜BCCまで					*/

/* FINS書込みデータサイズ最大値 */
#define	HMI_FINS_WRITEVARIABLE_MAX	(cFINSMSG_SIZE-sizeof(tHMI_FinsWriteCmdHeader))


/*-------------------------------------------------------------
 * HMI関連
 *-------------------------------------------------------------*/
#define	HMI_BIT_NUM_MAX				   1	/* 接点系要素数1固定				*/
#define	HMI_READ_NUM_MAX			 127	/* 最大読み込みCH数					*/
#define	HMI_WRITE_NUM_MAX			 125	/* 最大書き込みCH数					*/
#define	HMI_PROTOCOL_ID_CMD			0x21	/* HMIプロトコルIDコード			*/
#define	HMI_CON3_PROTOCOL_ID_CMD	0x01	/* 接続確認コマンド3プロトコルID	*/
#define	HMI_NUM_OF_CON_CMD			0x01	/* Number of Connectionコード		*/
#define	HMI_COUNT_OF_DB_CMD			0x01	/* Count of Data Blockコード		*/
#define	HMI_NUM_OF_CUR_DB_CMD		0x00	/* Number of Current DBコード		*/
#define	HMI_ID2_CMD					0x00	/* ID2コード						*/
#define	HMI_DLE_CMD					0x10	/* DLEコード						*/
#define	HMI_ETX_CMD					0x03	/* ETXコード						*/
#define	HMI_RESET_CMD				0x4000	/* 強制Resetコード					*/
#define	HMI_SET_CMD					0x4001	/* 強制Setコード					*/

/* FINS変数種別 CSモード */
#define	HMI_CSMODE_I				0x30	/* %I  (BIT)	*/
#define	HMI_CSMODE_Q				0x32	/* %Q  (BIT)	*/
#define	HMI_CSMODE_M_BIT			0x20	/* %M  (BIT)	*/
#define	HMI_CSMODE_M_WORD			0xA0	/* %M  (WORD)	*/
#define	HMI_CSMODE_T				0xB1	/* %T  (CH)		*/
#define	HMI_CSMODE_C				0x82	/* %C  (CH)		*/
#define	HMI_CSMODE_DB				0x98	/* %DB (WORD)	*/
#define	HMI_CSMODE_IW				0xB0	/* %IW (WORD)	*/
#define	HMI_CSMODE_QW				0xB2	/* %QW (WORD)	*/
/* FINS変数種別 CVモード */
#define	HMI_CVMODE_I				0x00	/* %I  (BIT)	*/
#define	HMI_CVMODE_M_WORD			0x90	/* %M  (WORD)	*/
#define	HMI_CVMODE_C				0x82	/* %C  (CH)		*/
#define	HMI_CVMODE_DB				0x98	/* %DB (WORD)	*/
#define	HMI_CVMODE_IW				0x80	/* %IW (WORD)	*/

/* デバイス読み出し HMIファンクションコード */
#define	HMI_FUNC_0101_I				0x12	/* Inputs		*/
#define	HMI_FUNC_0101_Q				0x10	/* Outputs		*/
#define	HMI_FUNC_0101_M				0x14	/* Memory Flag	*/
#define	HMI_FUNC_0101_T				0x16	/* Timer		*/
#define	HMI_FUNC_0101_C				0x18	/* Counter		*/
#define	HMI_FUNC_0101_DB			0x1A	/* Data Block	*/
/* デバイス書き込み HMIファンクションコード */
#define	HMI_FUNC_0102_M				0x15	/* Memory Flag	*/
#define	HMI_FUNC_0102_T				0x17	/* Timer		*/
#define	HMI_FUNC_0102_C				0x19	/* Counter		*/
#define	HMI_FUNC_0102_DB			0x1B	/* Data Block	*/
/* 接点書き込み HMIファンクションコード */
#define	HMI_FUNC_2301_R				0x05	/* Reset		*/
#define	HMI_FUNC_2301_S				0x06	/* Set			*/
/* 接続確認コマンド HMIファンクションコード */
#define	HMI_FUNC_CONNECT1			0x81	/* 接続確認CMD1	*/
#define	HMI_FUNC_CONNECT2			0x83	/* 接続確認CMD2	*/
#define	HMI_FUNC_CONNECT3			0x03	/* 接続確認CMD3	*/
#define	HMI_FUNC_CONNECT4			0x80	/* 接続確認CMD4	*/

/*----------------------------------------------------
 * HMIエントリ名称(.INI file)
 *----------------------------------------------------*/
#define HMI_PROFILE_MPIADDR_PT				"MPIAddr_PT"
#define	HMI_PROFILE_MPIADDR_PLC				"MPIAddr_PLC"
#define	HMI_PROFILE_MPIADDR_MAX				"MPIAddr_MAX"
#define	HMI_PROFILE_SLOTNO_CPU				"SlotNo_CPU"
#define	HMI_PROFILE_RACKNO_PLC				"RackNo_PLC"

/*----------------------------------------------------
 * HMIデフォルト値(.INI file)
 *----------------------------------------------------*/
#define	HMI_PROFILE_MPIADDR_PT_DEFAULT		"1"
#define HMI_PROFILE_MPIADDR_PLC_DEFAULT		"2"
#define HMI_PROFILE_MPIADDR_MAX_DEFAULT		"15"
#define HMI_PROFILE_SLOTNO_CPU_DEFAULT		"2"
#define HMI_PROFILE_RACKNO_PLC_DEFAULT		"0"

/*----------------------------------------------------
 * HMI接続確認コマンドのウェイト時間
 *----------------------------------------------------*/
#define HMI_CONNECTCMD_SLEEP	60		/* 接続確認コマンドは60msec間隔を設ける */

/*----------------------------------------------------
 * HMI通信設定初期値
 *----------------------------------------------------*/
#define HMI_BAUDRATE_DEFAULT	9600	/* HMIボーレート初期値		*/
#define HMI_DATABITS_DEFAULT	0x08	/* HMIデータビット初期値	*/
#define HMI_STOPBITS_DEFAULT	0x01	/* HMIストップビット初期値	*/
#define HMI_PARITY_DEFAULT		0x4F	/* HMIパリティ初期値		*/


/* HMIデバイスタイプ */
typedef enum {
	HMI_DEVICE_BIT,						/* ビットデバイス		*/
	HMI_DEVICE_BYTE,					/* バイトデバイス		*/
	HMI_DEVICE_WORD,					/* ワード(Ch)デバイス	*/
	HMI_DEVICE_UNKNOWN					/* 不明デバイス			*/
}HMI_DeviceType;

/* HMI通信速度種別 */
typedef enum{
	HMI_9600BPS,						/* 通信速度9600bps		*/
	HMI_19200BPS,						/* 通信速度19200bps		*/
	HMI_38400BPS,						/* 通信速度38400bps		*/
	HMI_57600BPS,						/* 通信速度57600bps		*/ /* ※Siemens純正品にはない、Renu Gateway 独自の拡張 */
	HMI_115200BPS						/* 通信速度115200bps	*/ /* ※Siemens純正品にはない、Renu Gateway 独自の拡張 */
}HMI_SpeedType;

/* MAX MPI Address種別 */
typedef enum{
	HMI_MPIADDR_15,						/* MAX MPIAddress=15	*/
	HMI_MPIADDR_31,						/* MAX MPIAddress=31	*/
	HMI_MPIADDR_63,						/* MAX MPIAddress=63	*/
	HMI_MPIADDR_126						/* MAX MPIAddress=126	*/
}HMI_MaxMpiAddrType;


/*-------------------------------------------------------------
 * CProcからのHMI(Siemens)オリジナルコマンド構造体
 *-------------------------------------------------------------*/

/* FINS0101 Command Format */
typedef struct {
	tFinsPduCommandCode	code;		/* $01$01				*/
	BYTE				type;		/* 変数種別				*/
	tBigEndian			blockId;	/* ブロック番号			*/
	tChannelOffset		offset;		/* 読出開始Address		*/
	BYTE				relay;		/* 読出開始Address(bit)	*/
	tNumberOfFactor		factor;		/* 読出要素数			*/
} tHMI_FinsPduReadCmd, *pHMI_FinsPduReadCmd;

/* 書込データより前部分のコマンド長が欲しい為に外出ししています */
typedef struct {
	tFinsPduCommandCode	code;		/* $01$02				*/
	BYTE				type;		/* 変数種別				*/
	tBigEndian			blockId;	/* ブロック番号			*/
	tChannelOffset		offset;		/* 書込開始Address		*/
	BYTE				relay;		/* 書込開始Address(bit)	*/
	tNumberOfFactor		factor;		/* 書込要素数			*/
} tHMI_FinsWriteCmdHeader;

/* FINS0102 Command Format */
typedef struct {
	tHMI_FinsWriteCmdHeader	header;								/* $32$25~書込要素数まで	*/
	BYTE  					data[HMI_FINS_WRITEVARIABLE_MAX];	/* 書込data					*/
} tHMI_FinsPduWriteCmd, *pHMI_FinsPduWriteCmd;

/* FINS2301 Command Format */
typedef struct {
	tFinsPduCommandCode	code;		/* $23$01				*/
	tNumberOfFactor		factor;		/* 要素数				*/
	tSetReset			setReset;	/* Set/Reset指定		*/
	BYTE				type;		/* 変数種別				*/
	tBigEndian			blockId;	/* ブロック番号			*/
	tChannelOffset		offset;		/* 強制位置Address		*/
	BYTE				relay;		/* 強制位置Address(bit)	*/
} tHMI_FinsPduSetResetCmd, *pHMI_FinsPduSetResetCmd;

/*-------------------------------------------------------------
 * RUTからのHMIレスポンスコマンド構造体
 *-------------------------------------------------------------*/
 /* レスポンスコマンド共通部 */
typedef struct {
	BYTE			protocolID;							/* HMI プロトコルID ($21)		*/
	BYTE			funcCode;							/* HMI ファンクションコード		*/
	tBigEndian		retValue;							/* HMI レスポンスコード			*/
} tHMI_ResponseCmd, *pHMI_ResponseCmd;

/* エリア読出 Response Format */
typedef struct {
	tHMI_ResponseCmd	retHead;						/* HMI レスポンスコマンド共通部	*/
	tBigEndian			lenPdu;							/* HMI レスポンスデータサイズ	*/
	BYTE				numOfCon;						/* HMI Number of Connetion		*/
	BYTE				cntOfDB;						/* HMI Count of Data Block		*/
	BYTE				numOfCurDB;						/* HMI Number of Current DB		*/
	BYTE				ID2;							/* HMI ID2						*/
	BYTE				data[FINS_READVARIABLE_MAX];	/* HMI 読出データ~DLE,ETX,BCC	*/
} tHMI_ReadResCmd, *pHMI_ReadResCmd;

/* エリア書込 Response Format */
/* 接点書込 Response Format */
typedef struct {
	tHMI_ResponseCmd	retHead;						/* HMI レスポンスコマンド共通部	*/
	tBigEndian			lenPdu;							/* HMI レスポンスデータサイズ	*/
	BYTE				numOfCon;						/* HMI Number of Connetion		*/
	BYTE				cntOfDB;						/* HMI Count of Data Block		*/
	BYTE				numOfCurDB;						/* HMI Number of Current DB		*/
	BYTE				ID2;							/* HMI ID2						*/
	BYTE				DLE;							/* HMI DLE						*/
	BYTE				ETX;							/* HMI ETX						*/
	BYTE				BCC;							/* HMI BCC						*/
} tHMI_WriteResCmd, *pHMI_WriteResCmd;

/* 接続確認コマンド3 Response Format (return value以降は不要) */
typedef struct {
	BYTE	head[2];				/* "E="							*/
	BYTE	ErrCode[4];				/* レスポンスコード4Byte		*/
} tHMI_Con3Response, *pHMI_Con3Response;

/* 接続確認コマンド3 Response Format (エラー情報以降は不要) */
typedef struct {
	BYTE				protocolID;	/* HMI プロトコルID ($21)		*/
	BYTE				funcCode;	/* HMI ファンクションコード		*/
	BYTE				status;		/* HMI ステータスバイト			*/
	tHMI_Con3Response	retValue;	/* HMI レスポンスコード			*/
} tHMI_Connect3ResCmd, *pHMI_Connect3ResCmd;


/*-------------------------------------------------------------
 * HMI_CheckResponse用
 *-------------------------------------------------------------*/
/* HMIコマンド用ヘッダ */
typedef struct {
	BYTE	protocolId;	/* HMI Protocolコード			*/
	BYTE	funcCmd;	/* HMI Functionコード(未使用)	*/
} tHMIHead, *pHMIHead;

/*-------------------------------------------------------------
 * HMI(Siemens)特定のINIファイル設定用
 *-------------------------------------------------------------*/
typedef struct {
	BYTE	MPIAddr_PT;		/* PT  メモリスイッチ設定値	*/
	BYTE	MPIAddr_PLC;	/* PLC メモリスイッチ設定値	*/
	BYTE	MPIAddr_Max;	/* メモリスイッチ最大値		*/
	BYTE	SlotNo_CPU;		/* CPU Slot番号				*/
	BYTE	RackNo_PLC;		/* PLC Rack番号				*/
	BOOL	readFlg;		/* 読込済み確認フラグ		*/
} tHMI_Profile, *pHMI_Profile;

/*-------------------------------------------------------------
 * 接続確認コマンドのリトライ情報用
 *-------------------------------------------------------------*/
typedef struct {
	BOOL			bFlg;			/* Msgデータの有無(TRUE:有, FALSE:無)		*/
	tFinsMsg		tmpMsg;			/* 通信エラー中にCProcから受信した要求Msg	*/
} tHMI_FinsMsg;

typedef struct {
	BOOL			bErrFlg;		/* 通信エラー中FLG							*/
	tHMI_FinsMsg	finsMsg;		/* 通信エラー中にCProcから受信した要求Msg	*/
} tHMI_ConnectRetryTbl;


/*-------------------------------------------------------------
 * プロトタイプ宣言
 *-------------------------------------------------------------*/
EXPORT	DWORD	HMI_FINStoSerial(void);
EXPORT	DWORD	HMI_SerialtoFINS(void);
EXPORT	DWORD	HMI_RecvSerialData( pMultiMsg pResponseMsg );
EXPORT	DWORD	HMI_SendCmdToRut( BYTE *inputBuffer, size_t inputSize );
EXPORT	DWORD	HMI_RutReceiver(void);
EXPORT	BOOL	HMI_CheckRecvData( void );
EXPORT	void	HMI_ReadProfile( void );
EXPORT	BOOL	HMI_SetBaudRate( DWORD baudRate, BYTE dataBits, BYTE stopBits, BYTE parity );
EXPORT	int		HMI_convDLECmd( BYTE *data, int iSize );
EXPORT	int		HMI_delDLECmd( BYTE *data, int iSize );
EXPORT	DWORD	HMI_SetBackFinsMsg( void );


#ifdef __cplusplus
};
#endif /* __cplusplus */

#endif	/* _HMI_PROC_H_ */

