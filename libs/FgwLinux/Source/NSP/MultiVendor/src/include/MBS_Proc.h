/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999 - 2001
 *		All Rights Reserved
 *-----------------------------------------------------*/
#ifndef _MBS_PROC_H_
#define _MBS_PROC_H_

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/*-------------------------------------------------------------
 * Memobus マクロ定義
 *-------------------------------------------------------------*/
#define	MBS_READ_NUM_MAX		125			/* 最大読込要素数						*/
#define	MBS_WRITE_NUM_MAX		125			/* 最大書込要素数						*/
#define MBS_FINS_CMDLEN0101		8			/* FINS0101コマンド長					*/
#define MBS_FINS_CMDLEN0102		10			/* FINS0102コマンド長					*/
#define MBS_FINS_CMDLEN0102BIT	9			/* FINS0102BIT最小コマンド長			*/	/* <MD> */
#define MBS_FINS_CMDLEN2301		10			/* FINS2301コマンド長					*/
#define MBS_FINS_CMDLEN0501		2			/* FINS0501コマンド長					*/
#define	MBS_BIT_NUM_MAX			1			/* 接点系要素数1固定					*/
#define MBS_NODE_MAX			254			/* 最大ノード番号						*/	/* <MD> */

/* RUT通信速度4800bps(485対策) */
#define MBS_CTL_SERIALDRIVER	4800
/* コマンド送信ディレイの算出基本データ */
#define MBS_WAIT_BIT			24			/* 3キャラクタ分, 24bit分のディレイ			*/
#define MBS_WAIT_BASE			10			/* 基本ディレイ							*/
#define MBS_WAIT_CONTROL		0			/* パフォーマンス向上の為の調整値		*/

/*FINS読出データサイズ最大値	*/
#define MBS_FINS_READVARIABLE_MAX	(cFINSMSG_SIZE-sizeof( tFinsPduResponseCode ))
/*FINS書込データサイズ最大値	*/
#define MBS_FINS_WRITEVARIABLE_MAX	(cFINSMSG_SIZE-sizeof( tFinsWriteCmdHeader ))
#define MBS_FUNCMASK				1<<7	/* ファンクションコードエラー判定数		*/

#define	MBS_RESET_CMD			0x4000		/* 強制Resetコード						*/
#define	MBS_SET_CMD				0x4001		/* 強制Setコード						*/
#define	MBS_STAY				0x00		/* 指定状態固定コード					*/
#define	MBS_RESET				0x00		/* 指定状態Resetコード					*/
#define	MBS_SET					0x01		/* 指定状態Setコード					*/


/* <MD> ↓ */
#define	MBS_ON_CMD				0x01		/* FINS0102ONコード						*/
#define	MBS_OFF_CMD				0x00		/* FINS0102OFFコード					*/
#define	MBS_FIX					0x00		/* 固定コード							*/
#define	MBS_ON					0xFF		/* シリアルONコード						*/
#define	MBS_OFF					0x00		/* シリアルOFFコード					*/
/* <MD> ↑ */

/* FINS変数種別 */
/* 2006.09.15 FINS変数種別変更 */
/* オフセットありチャネル種別 */
#define MBS_TYPE_IB				0xB1 		/* FINS変数種別_Input Bit(WORD)			*/
#define MBS_TYPE_CB_BIT			0x30 		/* FINS変数種別_Coil Bit(BIT)			*/
#define MBS_TYPE_CB_BIT2		0x00 		/* FINS変数種別_Coil Bit(BIT)予備		*/
#define MBS_TYPE_CB_WORD		0xB0 		/* FINS変数種別_Coil Bit(WORD)			*/
#define MBS_TYPE_CB_WORD2		0x80 		/* FINS変数種別_Coil Bit(WORD)			*/
#define MBS_TYPE_IR				0xB2		/* FINS変数種別_Input Register(WORD)	*/
#define MBS_TYPE_HR_BIT			0x02		/* FINS変数種別_Holding Register(BIT)	*/	/* <MD> */
#define MBS_TYPE_HR_WORD		0x82		/* FINS変数種別_Holding Register(WORD)	*/
/* 2009.07.31	[NSV821C] Modbusビット読出し対応 kajikawa */
#define MBS_TYPE_IB_BIT			0x31 		/* FINS変数種別_Input Bit(BIT)			*/
#define MBS_TYPE_IB_BIT2		0x01 		/* FINS変数種別_Coil Bit(BIT)予備		*/
	
/* オフセットなしチャネル種別 */
#define MBS_TYPE_IB_ABS			0x9A 		/* FINS変数種別_Input Bit(WORD)			*/
#define MBS_TYPE_IR_ABS			0x9C		/* FINS変数種別_Input Register(WORD)	*/
#define MBS_TYPE_CB_WORD_ABS	0x9B 		/* FINS変数種別_Coil Bit(WORD)			*/
#define MBS_TYPE_CB_BIT_ABS		0x1B 		/* FINS変数種別_Coil Bit(BIT)			*/
#define MBS_TYPE_HR_WORD_ABS	0x9D		/* FINS変数種別_Holding Register(WORD)	*/

/*ファンクションコード	*/
#define MBS_FUNC_0101_CB		0x01		/* MBS読出Coil Bit						*/
#define MBS_FUNC_0101_IB		0x02		/* MBS読出Input Bit						*/
#define MBS_FUNC_0101_HR		0x03		/* MBS読出Holding Register				*/
#define MBS_FUNC_0101_IR		0x04		/* MBS読出Input Register				*/
#define MBS_FUNC_0102_CB		0x0F		/* MBS書込Coil Bit						*/
#define MBS_FUNC_0102_HR		0x10		/* MBS書込Holding Register				*/
/* <MD> ↓ */
#define MBS_FUNC_0102_SINGLE_HR	0x06		/* MBS書込要素数1のHolding Register		*/
#define MBS_FUNC_0102_2301_CB	0x05		/* MBS要素数1の書込&強制SetResetCoil Bit*/
#define MBS_FUNC_0501_normal	0x2B		/* MBS機種情報読出_正常					*/
/* <MD> ↑ */

/* <MD> ↓ */
/* シリアルコマンドコード(固定値) */
#define MBS_MEITYPE				0x0E		/* MEIType								*/
#define MBS_IDCODE				0x01		/* Read Dev ID Code						*/
#define MBS_OBJECTID_00			0x00		/* オブジェクトID_00					*/
#define MBS_OBJECTID_01			0x01		/* オブジェクトID_01					*/
#define MBS_OBJECTID_02			0x02		/* オブジェクトID_02					*/
/* <MD> ↑ */

#define tCRC	tBigEndian					/* BigEndian型のCRC						*/

/* CRCまでの長さを計算(0101)	*/
#define CRCLEN0101	sizeof(tMBS_SerReadCmd)-sizeof(tCRC)
/* CRCまでの長さを計算(2301)	*/
#define CRCLEN2301	sizeof(tMBS_SerSetResetCmd)-sizeof(tCRC)
/* <MD> ↓ */
/* CRCまでの長さを計算(0501)	*/
#define CRCLEN0501	sizeof(tMBS_SerReadDevCmd)-sizeof(tCRC)
/* <MD> ↑ */

/* 読出データサイズ				*/
#define MBS_SERREADNORMAL		(FINS_READVARIABLE_MAX - sizeof(tMBS_SerReadCmdNormal))
/* 書込データサイズ				*/
#define MBS_SERWRITE			(FINS_WRITEVARIABLE_MAX - sizeof(tMBS_SerWriteCmd))
/* <MD> ↓ */
/* 機種情報読出データサイズ		*/
#define MBS_SERDEVREADNORMAL	(FINS_READVARIABLE_MAX - sizeof(tMBS_SerReadDevCmdNormal))
/* <MD> ↑ */

/* 2006.09.29 最上 安川MP */
#define	cPROFILE_FNAME_HOSTTABLE	"Hosttable.ini"
#define	cPROFILE_HOSTNAME			"HOST%d"
#define	cPROFILE_HOSTTYPE			"HostType"
#define	cPROFILE_NETADDR			"NetAddr"
#define	cPROFILE_NODEADDR			"NodeAddr"
#define	cPROFILE_HOSTTYPEISMP		20
#define	cPROFILE_NETISPORTA			111
#define	cPROFILE_NETISPORTB			112
#define	cPROFILE_HOSTSNUM			"Hosts"
#define	cPROFILE_IWOFFSET			"InputRegisterOffset"
#define	cPROFILE_IBOFFSET			"InputRelayOffset"
#define	cPROFILE_MWOFFSET			"HoldingRegisterOffset"
#define	cPROFILE_MBOFFSET			"CoilOffset"
#define cPROFILE_ENTRY_NET_DEFAULT  "0"

#define	cPROFILE_HOSTSNUMMAX		101
#define	cPROFILE_HOSTSNUMMIN		0

#define	cPROFILE_IWMAX				0x7fff
#define	cPROFILE_IWMIN				0x0000
#define	cPROFILE_IBMAX				0x7fff
#define	cPROFILE_IBMIN				0x0000
#define	cPROFILE_MWMAX				65535
#define	cPROFILE_MWMIN				0
#define	cPROFILE_MBMAX				65535
#define	cPROFILE_MBMIN				0

/* <MD> ↓ */
#define	cPROFILE_HOSTTYPEMod_Modicon	32				/* Modbus機器(Modiconアドレス)ホストタイプ		  */
#define	cPROFILE_HOSTTYPEMod_IEC		33				/* Modbus機器(IEC61131アドレス)ホストタイプ		  */
#define	cPROFILE_0101MAX				"0101Max"		/* Modbus 1コマンドあたり最大データ長(ワード読出) */
#define	cPROFILE_0102MAX				"0102Max"		/* Modbus 1コマンドあたり最大データ長(ワード書込) */
#define	cPROFILE_0102BITMAX				"0102BitMax"	/* Modbus 1コマンドあたり最大データ長(ビット書込) */
#define	cPROFILE_0101BITMAX				"0101BitMax"	/* Modbus 1コマンドあたり最大データ長(ビット読出) */
#define	cPROFILE_0101DataMIN			1				/* Modbus 0101要素数MIN							  */
#define	cPROFILE_0101DataMAX			125				/* Modbus 0101要素数MAX							  */
#define	cPROFILE_0102DataMIN			1				/* Modbus 0102要素数MIN							  */
#define	cPROFILE_0102DataMAX			123				/* Modbus 0102要素数MAX							  */
#define	cPROFILE_0102BitDataMIN			1				/* Modbus 0102Bit要素数MIN						  */
#define	cPROFILE_0102BitDataMAX			1968			/* Modbus 0102Bit要素数MAX						  */
#define	cPROFILE_0101BitDataMIN			1				/* Modbus 0101Bit要素数MIN						  */
#define	cPROFILE_0101BitDataMAX			1968			/* Modbus 0101Bit要素数MAX						  */
/* <MD> ↑ */


/*-------------------------------------------------------------
 * シリアルコマンド構造体 共通異常フォーマット
 *-------------------------------------------------------------*/
/* Response Format(異常)*/
typedef struct {
	BYTE				slaveId;	/* スレーブアドレス			*/
	BYTE				funcCode;	/* ファンクションコード		*/
	BYTE				errCode;	/* エラーコード				*/
	tCRC				crc;		/* 巡回冗長検査データ		*/
} tMBS_SerCmderr,*pMBS_SerCmderr;

/*-------------------------------------------------------------
 * シリアルコマンド構造体0101
 *-------------------------------------------------------------*/
/* FINS0101 エリア読出コマンド Format*/
typedef struct {
	BYTE				slaveId;	/* スレーブアドレス			*/
	BYTE				funcCode;	/* ファンクションコード		*/
	tChannelOffset		addr;		/* 読出開始アドレス			*/
	tNumberOfFactor		readNum;	/* 読出要素数				*/
	tCRC			    crc;		/* 巡回冗長検査データ		*/
} tMBS_SerReadCmd,*pMBS_SerReadCmd;

/* FINS0101 Response Format(正常)*/
typedef struct {
	BYTE				slaveId;	/* スレーブアドレス			*/
	BYTE				funcCode;	/* ファンクションコード		*/
	BYTE				dataSize;	/* 読出バイト数				*/
} tMBS_SerReadCmdNormal,*pMBS_SerReadCmdNormal;

/* FINS0101 Response Format(正常)レスポンスデータ分あり*/
typedef struct {
	tMBS_SerReadCmdNormal	CmdNormal;							/* スレーブアドレス〜読出バイト数	*/
	BYTE					data[MBS_SERREADNORMAL];			/* レスポンスデータ				 	*/
} tMBS_SerReadCmdNor,*pMBS_SerReadCmdNor;

/*-------------------------------------------------------------
 * シリアルコマンド構造体0102 < 要素数が2以上 >
 *-------------------------------------------------------------*/
/* FINS0102 エリア書込コマンド Format*/
typedef struct {
	BYTE				slaveId;	/* スレーブアドレス			*/
	BYTE				funcCode;	/* ファンクションコード		*/
	tChannelOffset		addr;		/* 書込開始アドレス			*/
	tNumberOfFactor		writeNum;	/* 書込要素数				*/
	BYTE				dataSize;	/* 書込バイト数				*/
} tMBS_SerWriteCmd,*pMBS_SerWriteCmd;

/* FINS0102 エリア書込コマンド Format 書込データ分あり*/
typedef struct {
	tMBS_SerWriteCmd	writeCmd;								/* スレーブアドレス〜書込バイト数	*/
	BYTE				data[MBS_SERWRITE];						/* 書込データ(CRC込み)				*/
} tMBS_SerWriteCommand,*pMBS_SerWriteCommand;

/* FINS0102 Response Format(正常)*/
typedef struct {
	BYTE				slaveId;	/* スレーブアドレス			*/
	BYTE				funcCode;	/* ファンクションコード		*/
	tChannelOffset		addr;		/* 書込開始アドレス			*/
	tNumberOfFactor		writeNum;	/* 書込要素数				*/
	tCRC				crc;		/* 巡回冗長検査データ		*/
} tMBS_SerWriteCmdNor,*pMBS_SerWriteCmdNor;

/* <MD> ↓ */
/*-------------------------------------------------------------
 * シリアルコマンド構造体0102 < 要素数MAX設定が1 >
 *-------------------------------------------------------------*/
/* FINS0102 エリア書込コマンド Format*/
typedef struct {
	BYTE				slaveId;	/* スレーブアドレス			*/
	BYTE				funcCode;	/* ファンクションコード		*/
	tChannelOffset		addr;		/* 書込開始アドレス			*/
	tSetReset			WriteData;	/* 書込データ				*/
	tCRC				crc;		/* 巡回冗長検査データ		*/
} tMBS_SerWriteCommandNum1,*pMBS_SerWriteCommandNum1;

/* FINS0102 Response Format(正常)*/
typedef struct {
	BYTE				slaveId;	/* スレーブアドレス			*/
	BYTE				funcCode;	/* ファンクションコード		*/
	tChannelOffset		addr;		/* 書込開始アドレス			*/
	tSetReset			WriteData;	/* 書込データ				*/
	tCRC				crc;		/* 巡回冗長検査データ		*/
} tMBS_SerWriteCmdNorNum1,*pMBS_SerWriteCmdNorNum1;
/* <MD> ↑ */

/*-------------------------------------------------------------
 * シリアルコマンド構造体2301
 *-------------------------------------------------------------*/
/* FINS2301 強制セット・リセットコマンド Format*/
typedef struct {
	BYTE				slaveId;	/* スレーブアドレス			*/
	BYTE				funcCode;	/* ファンクションコード		*/
	tChannelOffset		addr;		/* コイルアドレス			*/
	tSetReset			setReset;	/* 指定状態					*/
	tCRC				crc;		/* 巡回冗長検査データ		*/
} tMBS_SerSetResetCmd,*pMBS_SerSetResetCmd;

/* FINS2301 Response Format(正常)*/
typedef struct {
	BYTE				slaveId;	/* スレーブアドレス			*/
	BYTE				funcCode;	/* ファンクションコード		*/
	tChannelOffset		addr;		/* コイルアドレス			*/
	tSetReset			setReset;	/* 指定状態					*/
	tCRC				crc;		/* 巡回冗長検査データ		*/
} tMBS_SerSetResetCmdNor,*pMBS_SerSetResetCmdNor;

/* <MD> ↓ */
/*-------------------------------------------------------------
 * シリアルコマンド構造体0501
 *-------------------------------------------------------------*/
/* FINS0501 機種情報読出コマンド Format*/
typedef struct {
	BYTE				slaveId;	/* スレーブアドレス			*/
	BYTE				funcCode;	/* ファンクションコード		*/
	BYTE				MEIType;	/* MEIタイプ				*/
	BYTE				IDCode;		/* Read Dev ID Code			*/
	BYTE				ObjectID;	/* オブジェクトID			*/
	tCRC			    crc;		/* 巡回冗長検査データ		*/
} tMBS_SerReadDevCmd,*pMBS_SerReadDevCmd;

/* FINS0501 Response Format(正常)*/
typedef struct {
	BYTE				slaveId;	/* スレーブアドレス			*/
	BYTE				funcCode;	/* ファンクションコード		*/
	BYTE				MEIType;	/* MEIタイプ				*/
	BYTE				IDCode;		/* IDコード					*/
	BYTE				ConfLevel;	/* Conformity Level			*/
	BYTE				Follows;	/* More Follows				*/
	BYTE				NextObjID;	/* Next Object ID			*/
	BYTE				ObjectNum;	/* Number of object			*/
	BYTE				ObjectID;	/* オブジェクトID			*/
	BYTE				ObjectLen;	/* Object Length			*/
} tMBS_SerReadDevCmdNormal,*pMBS_SerReadDevCmdNormal;

/* FINS0501 Response Format(正常)レスポンスデータ分あり*/
typedef struct {
	tMBS_SerReadDevCmdNormal	CmdNormal;						/* ファンクションコード〜Object Length	  */
	BYTE						data[MBS_SERDEVREADNORMAL];		/* レスポンスデータ						  */
} tMBS_SerReadDevCmdNor,*pMBS_SerReadDevCmdNor;
/* <MD> ↑ */


/*2006.09.29 最上  安川MP対応*/
typedef struct {
	WORD				dIWoffset;	/* IWオフセット */
	WORD				dIBoffset;	/* IBオフセット */
	WORD				dMWoffset;	/* MWオフセット */
	WORD				dMBoffset;	/* MBオフセット */
} tMBS_CnvAddrInfo,*pMBS_CnvAddrInfo;

/* アドレス変換テーブル管理構造体 */
typedef struct {
	BYTE				bHostNum;		/* アドレス変換テーブル登録数	*/
	tMBS_CnvAddrInfo	tHostInfo[101];	/* アドレス変換テーブル情報		*/
	BYTE				bNodeToTbl[256];/* 各ノードに対するテーブル番号	*/
} tMBS_ConvertAddr,*pMBS_ConvertAddr;

/* <MD> ↓ */
/*-------------------------------------------------------------
 * Modbus INIファイル設定用
 *-------------------------------------------------------------*/
typedef struct {
	BYTE				by0101MAX;		/* 0101読出要素数MAX値	  */
	BYTE				by0102MAX;		/* 0102書込要素数MAX値	  */
	WORD				w0102BITMAX;	/* 0102Bit書込要素数MAX値 */
	WORD				w0101BITMAX;	/* 0101Bit読出要素数MAX値 */
	BYTE				byHosttype;		/* hostType値			  */
} tMBS_MaxDataLength, *pMBS_MaxDataLength;
/* <MD> ↑ */

/*-------------------------------------------------------------
 * Memobus 列挙型定義
 *-------------------------------------------------------------*/
/* MBSデバイスタイプ */
typedef enum {
	MBS_DEVICE_BIT,					/* ビットデバイス			*/
	MBS_DEVICE_WORD,				/* ワード(Ch)デバイス		*/
	MBS_DEVICE_UNKNOWN				/* 不明デバイス				*/
}MBS_DeviceType;
/* MBSシリアルコマンドタイプ */
typedef enum {
	MBS_READ,						/* 読出						*/
	MBS_WRITE,						/* 書込						*/
	MBS_SETRESET,					/* セットリセット			*/
	MBS_READDEV,					/* 機種情報読出				*/	/* <MD> */
	MBS_ERR							/* エラー					*/
}MBS_SerCmdCode;

/*-------------------------------------------------------------
 * プロトタイプ宣言
 *-------------------------------------------------------------*/
EXPORT	DWORD			MBS_FINStoSerial(void);
EXPORT	DWORD			MBS_SerialtoFINS(void);
EXPORT	DWORD			MBS_RecvSerialData(	pMultiMsg pRecvMsg, pMultiMsg pSendMsg );	/* <MD> */
EXPORT	MBS_SerCmdCode	MBS_GetResponseType( BYTE ResfuncCode, BYTE SerfuncCode );
EXPORT	BOOL			MBS_CheckRecvComp_2804( pMultiMsg pRecvMsg );					/* <MD> */
EXPORT	BOOL			MBS_CheckResponse( pMultiMsg pRecvMsg );
EXPORT	BYTE			MBS_GetSlaveAddr( pMultiMsg pSendMsg );
EXPORT	void			MBS_MakeResponseHeader( pFinsMsg pComFins, pFinsMsg pResFins, DWORD dwEndCode );
EXPORT	long			MBS_GetCmdDelay( void );
/*2006.09.29 最上 安川MP対応*/
EXPORT	void			MBS_SetConvertInfo( void );
/* <MD> ↓ */
EXPORT	DWORD			MBS_RecvCommandFromApp( void );
/* <MD> ↑ */
#ifdef __cplusplus
};
#endif /* __cplusplus */

#endif	/* _MBS_PROC_H_ */

