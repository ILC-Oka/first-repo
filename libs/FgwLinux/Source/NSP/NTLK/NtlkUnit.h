/*--------------------------------------------------------------------*/
/* (c) Copyright OMRON Corporation 1999-2002                          */
/* All Rights Reserved.                                               */
/*--------------------------------------------------------------------*/
#ifndef _NTLK_UNIT_H_
#define _NTLK_UNIT_H_
// #define NTLK_DBG_THREAD

#include <finsgw.h>
#include <FgwShmem.h>

#ifdef NB_V1
//	#define		NTLK_TRANSMIT_PUT		1		// transmit処理確認
//	#define		NTLK_TRANSMIT_DUMP		1		// transmit処理通信内容確認
//	#define		DEBUG_PRINT_DTA			1		// SPMAデバッグ用
//	#define		DEBUG_PRINT_PROFILE		1		// PROFILEデバッグ用

//	#define		DEBUG_PRINT_CONV_C		1		// FINS <-> NTLK変換 C  シリーズ デバッグ用
//	#define		DEBUG_PRINT_CONV_CV		1		// FINS <-> NTLK変換 CV シリーズ デバッグ用
												// RUT thread save to memory in short time,
												// DBG thread read memory slowly afterwards.
//	#define		DEBUG_PRINT_CONV_CS		1		// FINS <-> NTLK変換 CS シリーズ デバッグ用
//	#define		DEBUG_PRINT_DUMP_C		1		// FINS <-> NTLK変換 C  シリーズ デバッグ用DUMP
//	#define		DEBUG_PRINT_DUMP_CV		1		// FINS <-> NTLK変換 CV シリーズ デバッグ用DUMP
//	#define		DEBUG_PRINT_DUMP_CS		1		// FINS <-> NTLK変換 CS シリーズ デバッグ用DUMP
//	#define		DEBUG_NTLK_SID			1		// コマンド・レスポンスのずれ確認

//	#define		DEBUG_NTLK11			1		// RUT層のNTLK1:1接続のデバッグ用(not used)
//#define		DEBUG_RUT				1		// RUT層のNTLK1:N接続のデバッグ用
#endif

#ifdef __cplusplus
extern "C" {
#endif							/* __cplusplus */

/*-----------------------------------------------------
 * HLK Shard Memory Information
 *-----------------------------------------------------*/
#define cNTLK_SHMEM_NAME        "FgwSegment"

/*-----------------------------------------------------
 * HLK Common Information
 *-----------------------------------------------------*/
#define cNETTABLENAME_SIZE      128
#define cNTLKCONVFILENAME_SIZE    cNETTABLENAME_SIZE
#define cPROCESSNAME_SIZE     32
#define cNODE_MIN         1		/* MIN Node No.              */
#define cNODE_MAX         1		/* MAX Node nums(connect Serial network) */
#define cPROTOCOLNAME_SIZE      128
#define cCONTROLLERNAME_SIZE    128
#define cCONNECTIONTYPE_SIZE    4
/* Process Name */
#define cNTLKUNIT_NAME        "NTLK"	/* NTLK Unit name     */
#define cNTLKUNIT_PROCNAME      "NTLK%d"	/* NTLK Unit process name */
#define cNTLKUNIT_LOGNAME     "FGW-NTLK"	/* NTLK Unit log name   */

/*-----------------------------------------------------
 * protocol type
 *-----------------------------------------------------*/
#define PROTOTYPE_NTLK_C      "NTLinkC"
#define PROTOTYPE_NTLK_CV     "NTLinkCV"
#define PROTOTYPE_NTLK_CS1      "NTLinkCS1"

#define PROTOTYPE_NTLK_C_NUM    1
#define PROTOTYPE_NTLK_CV_NUM   2
#define PROTOTYPE_NTLK_CS1_NUM    3

/*-----------------------------------------------------
 * connection type
 *-----------------------------------------------------*/
#define CONNECTION_TYPE_1     "1:1"
#define CONNECTION_TYPE_N     "1:N"

#define CONNECTION_TYPE_1_NUM   1
#define CONNECTION_TYPE_N_NUM   2

/*-----------------------------------------------------
 * NodeID:MIN-MAX  UnitID:MIN-MAX    GokiID:MIN-MAX
 *-----------------------------------------------------*/
#define mNODEID_MIN         1	/* my NodeNo（MIN）   */
#define mNODEID_MAX         254	/* my NodeNo（MAX）   */
#define mUNITID_MIN         1	/* my UnitNo（MIN）   */
#define mUNITID_MAX         253	/* my UnitNo（MAX）   */
#define tNODEID_MIN         1	/* to NodeNo（MIN）   */
#define tNODEID_MAX         253	/* to NodeNo（MAX）   */
#define mGOKIID_MIN         0	/* my NTLink Goki No.(MIN)  */
#define mGOKIID_MAX         7	/* my NTLink Goki No.(MAX) */

/*-----------------------------------------------------
 * End
 *-----------------------------------------------------*/
	typedef struct {
		DWORD baudRate;			/* ボーレート   */
		BYTE dataBits;			/* データビット長 */
		BYTE stopBits;			/* ストップビット長 */
		BYTE parity;			/* パリティ     */
	} tCOMStat, *pCOMStat;

	typedef struct {
		BYTE finsNode;			/* ノード番号(HlkNetTbl.ini 1桁目)  */
		int protocol;			/* プロトコル番号         */
		int connectionType;		/* コネクションタイプ番号     */
		BYTE goki;				/* 号機番号  (HlkNetTbl.ini 2桁目)  */
		char controller[cCONTROLLERNAME_SIZE];	/* コントローラ名称         */
		void *pAreaInfo;		/* エリア変換テーブルへのポインタ */
	} tNodeInfo, *pNodeInfo;

/*-----------------------------------------------------
 * data length
 *-----------------------------------------------------*/
#define cCOMRECEIVELENMAX   4096	/* maximum size of receive data         */
#define cFRAME_MAX        2		/* maximum size of receive data         */
#define cFINSMSG_SIZE     2048
#define cSERIALMSG_SIZE     2048

#define cTIMEOUT_STOCK_MAX	10

#ifdef NB_V1
/*-------------------------------------------------------------
 * SPMA Timeout
 *-------------------------------------------------------------*/
#define	SPMA_TRANSFER_IS_DISABLED		(0)			/* 通常NTLK通信中 */
#define	SPMA_TRANSFER_IS_ENABLED		(1)			/* SPMA通信中 */
#define	SPMA_TRANSFER_TIMEOUT			(29900)		/* 30秒(29900ms) */

#endif


/*-------------------------------------------------------------
 * SYSWAY command data frame (structure)
 *-------------------------------------------------------------*/
	typedef struct {
		DWORD msgLen;			/* メッセージ長     */
		BYTE msg[cCOMRECEIVELENMAX];	/* メッセージ     */
		DWORD frameCount;		/* フレーム数     */
		DWORD frameIndex;		/* カレントフレーム番号 */
		DWORD frameLen[cFRAME_MAX];	/* フレーム長     */
		BYTE frame[cFRAME_MAX][cFINSMSG_SIZE];	/* フレーム       */
	} tHlkMsg, *pHlkMsg;

/*-------------------------------------------------------------
 * FINS command/response data frame
 *-------------------------------------------------------------*/
	typedef struct {
		FINSHEAD head;			/* Fins Header    */
		BYTE data[cFINSMSG_SIZE];	/* Message      */
		int dataSize;			/* Message Size   */
	} tFinsMsg, *pFinsMsg;

/* structure for convert NTLink command */
	typedef struct {
		tFinsMsg finsCommand;
		tFinsMsg finsResponse;
		tHlkMsg serialCommand;
		tHlkMsg serialResponse;
		pNodeInfo nodep;
	} tConvertBuffer, *pConvertBuffer;

	typedef struct {		/* 個別のタイムアウト監視時間設定 */
		BYTE bUnitNo;			/* 対象ユニット番号 */
		DWORD dwTimeOut;		/* タイムアウト監視時間 */
	} tExTimeOut;

	typedef struct {
		char cProtocolFileName[cNETTABLENAME_SIZE];	/* プロトコルファイル名称 */
		char cNtlkConvFileName[cNTLKCONVFILENAME_SIZE];	/* NTLinkコンバートファイル名称 */
		HNET hFinsReceiver;		/* FINSネットワークハンドル */
		FINSADDR MyAddr;		/* NTLinkユニットアドレス */
		FINSADDR RutAddr;		/* RemoteUARTユニットアドレス */
		FINSADDR UsbAddr;		/* FgwUSBユニットアドレス<2008.12.16石原> */
		tCOMStat ComStat;		/* COM設定パラメータ    */
		tNodeInfo NodeInfo[cNODE_MAX];	/* 接続ノード情報     */
		tConvertBuffer ComResBuf;	/* 送受信用バッファ     */
#ifdef NB_V1	//変換テーブル（conbtbl.c FINS -> IOMAddress ConvertTable Type）は内部保持にする
//		void*			pAreaInfo;			/* pointer of IOM address conversion table */
		// short			protocol;			/* protocol No. */
		// BYTE			bPLCtype;				// PLC type code got with C2 command

		/* structure for convert NTLink command */
		// tFinsMsg		finsCmd;
		// tFinsMsg		finsRsp;
		// tHlkFrm			seriCmd[cFRAME_MAX];
		// tHlkFrm			seriRsp[cFRAME_MAX];
		// short			frmCnt;					/* Number of Serial Frames converted */
		// short			frmIdx;					/* Serial Frame Index beeing processed */
#ifdef NTLK_DBG_THREAD
		pthread_t		DB_tid;					// AreaCheck thread handler
		pthread_attr_t	DB_tattr;				// AreaCheck thread attribute
		char			DB_tret;				// DBG thread result
#endif
#endif
		DWORD nspMode;			/* 現在のNSP状態遷移    */
		DWORD timeOut;			/* タイムアウト       */
		DWORD TtimeOut;			/* 手上げ用タイムアウト       */
		DWORD startTicks;		/* 送信時のTick数     */
		DWORD retryCnt;			/* リトライ回数(タイムアウト時) */
		DWORD retryCnt2;		/* リトライ回数(通信エラー時) */
		DWORD retryMax;			/* リトライ最大数(タイムアウト時) */
		DWORD retryMax2;		/* リトライ最大数(通信エラー時)   */
		DWORD passPass;			/* PASS送信を行わない回数 */
		DWORD nodeNum;			/* 登録ノード数       */
		DWORD initialRetryCnt;	/* RUT接続開始リトライ回数  */
		FINSADDR Tdst;			/* 手上げコマンドの発行先アドレス */
		FINSADDR Tsrc;			/* 手上げコマンドの発行元アドレス */
		BOOL signalOccurred;	/* 終了条件フラグ     */	/* BOOLはNSではFgwGenericType.hでFGWBOOLに置き換えられています。 */
		BOOL trans;				/* 送信中フラグ       */
		BOOL messageLog;		/* FgwMsgLog可否フラグ    */
		BYTE bSendUnitNo;		/* コマンド送信元ユニット番号 */
		tExTimeOut exTimeOut[cTIMEOUT_STOCK_MAX];	/* 外部から変更可能なタイムアウト監視時間 */
	} tUnitSharedInfo, *pUnitSharedInfo;

	typedef struct {
		char cUnitProcName[cPROCESSNAME_SIZE];	/* ユニットプロセス名称 */
		HANDLE hLog;			/* FINSログハンドル   */
		pFgwShmemHandle hSharedUnitData;	/* 共有メモリハンドル */
		pUnitSharedInfo pSharedUnitInfo;	/* 共有メモリデータ   */
#ifdef NB_V1
		int					nPortNo;
#endif
	} tUnitLocalInfo, *pUnitLocalInfo;

/*----------------------------------------------------------------
 * RUT - NSP Frame structure
 *----------------------------------------------------------------*/
/*----------------------------------------------------------------
 * NtlkUnit UUID
 *----------------------------------------------------------------*/

#define cUUID_SIZE    16

	extern BYTE gUUID[cUUID_SIZE];
	extern BYTE gNtlkUUID[cUUID_SIZE];

/*-------------------------------------------------------------
 * プロトタイプ宣言
 *-------------------------------------------------------------*/
	EXPORT void StartUnit(void);

#ifdef NB_V1
//--------------------------------------------------------

#ifdef NTLK_DBG_THREAD

	#define	DBGPUT_STR		1
	#define	DBGPUT_BYTE		2
	#define	DBGPUT_WORD		3
	#define	DBGPUT_LONG		4
	#define	DBGPUT_TICK		5
	#define	DBGPUT_nBYTE	6
	#define	DBGPUT_CHAR		7

	struct dbgput_work{
		char*			r;
		char*			w;
		char*			wS;
		char*			wE;
		int				cnt;

		int				sta;
		size_t			sz;
		size_t			par;
		char			id;
		char			tsec;
	};

	extern struct dbgput_work	dbgputs;

	extern int  dbgput_prepare(int len);
	extern int  dbgput_init(void);
	extern void dbgput_add(char c);
	extern void dbgput_s(char id, char* s);
	extern void dbgput_p(char id, char* s, int len);
	extern void dbgput_1C(char s);
	extern void dbgput_1B(char s);
	extern void dbgput_1W(short s);
	extern void dbgput_1L(long s);
	extern void dbgput_TK(void);
	extern int  dbgput_parser( char c );
	extern int  dbgput_print(void);

	#define		DBGPRN_char(a)			dbgput_1C(a)
	#define		DBGPRN_STRI(a)			dbgput_s(DBGPUT_STR, a)
	#define		DBGPRN_BYTE(a)			dbgput_1B(a)
	#define		DBGPRN_WORD(a)			dbgput_1W(a)
	#define		DBGPRN_LONG(a)			dbgput_1L(a)
	#define		DBGPRN_CH_N(n,b)		dbgput_p(DBGPUT_nBYTE, (char*)b,  n)
#else
	#define		dbgput_init()		1
	#define		dbgput_print()
#endif

#ifdef DEBUG_RUT
	// // RUT COMM
	// #define		DBGPRN_RUTC_T()			dbgput_TK()
	// #define		DBGPRN_RUTC_ch(a)		DBGPRN_char(a)
	// #define		DBGPRN_RUTC_S(a)		DBGPRN_STRI(a)
	// #define		DBGPRN_RUTC_C(a)		DBGPRN_BYTE(a)
	// #define		DBGPRN_RUTC_W(a)		DBGPRN_WORD(a)
	// #define		DBGPRN_RUTC_L(a)		DBGPRN_LONG(a)
	// #define		DBGPRN_RUTC_Cn(n,b)		DBGPRN_CH_N(n,b)

	// // RUT FLOW
	// #define		DBGPRN_RUTF_T()			dbgput_TK()
	// #define		DBGPRN_RUTF_ch(a)		DBGPRN_char(a)
	// #define		DBGPRN_RUTF_S(a)		DBGPRN_STRI(a)
	// #define		DBGPRN_RUTF_C(a)		DBGPRN_BYTE(a)
	// #define		DBGPRN_RUTF_W(a)		DBGPRN_WORD(a)
	// #define		DBGPRN_RUTF_L(a)		DBGPRN_LONG(a)
	// RUT COMM
	#define		DBGPRN_RUTC_T()
	#define		DBGPRN_RUTC_ch(a)		putchar(a)
	#define		DBGPRN_RUTC_S(a)	printf a
	#define		DBGPRN_RUTC_C(a)
	#define		DBGPRN_RUTC_W(a)
	#define		DBGPRN_RUTC_L(a)
	#define		DBGPRN_RUTC_Cn(n,b)

	// RUT FLOW
	#define		DBGPRN_RUTF_T()
	#define		DBGPRN_RUTF_ch(a)		putchar(a)
	#define		DBGPRN_RUTF_S(a)	printf(a)
	#define		DBGPRN_RUTF_C(a)
	#define		DBGPRN_RUTF_W(a)
	#define		DBGPRN_RUTF_L(a)
#else
	// RUT COMM
	#define		DBGPRN_RUTC_T()
	#define		DBGPRN_RUTC_ch(a)
	#define		DBGPRN_RUTC_S(a)
	#define		DBGPRN_RUTC_C(a)
	#define		DBGPRN_RUTC_W(a)
	#define		DBGPRN_RUTC_L(a)
	#define		DBGPRN_RUTC_Cn(n,b)

	// RUT FLOW
	#define		DBGPRN_RUTF_T()
	#define		DBGPRN_RUTF_ch(a)
	#define		DBGPRN_RUTF_S(a)
	#define		DBGPRN_RUTF_C(a)
	#define		DBGPRN_RUTF_W(a)
	#define		DBGPRN_RUTF_L(a)
#endif
#ifdef	TRASACTION_DBG			//debug
	#define		DBG_TRANS(a)		print	a
#else
	#define		DBG_TRANS(a)
#endif

#ifdef	TRASACTION_C2			//debug
	#define		DBG_TRANS_C2(a)		print	a
	#define		DBGPRN_VARS(a,b)				a	b
	#define		DBGPRN_RESULT_TO(a,b)			a = b
#else
	#define		DBG_TRANS_C2(a)
	#define		DBGPRN_VARS(a,b)
	#define		DBGPRN_RESULT_TO(a,b)
#endif

#ifdef	TRANSACTION_SID
	#define		DBGPRN_TRANS_SID(a)		printf	a
#else
	#define		DBGPRN_TRANS_SID(a)
#endif

#ifdef	DEBUG_NTLK_SID			//debug
	extern void	dbgSID_dump_cmd(void);
#else
	#define	dbgSID_dump_cmd()
#endif

#ifdef	DEBUG_NTLK_SID			//debug
	extern void dbgSID_dump_rsp(void);
#else
	#define dbgSID_dump_rsp()
#endif

#endif

#ifdef __cplusplus
};
#endif							/* __cplusplus */

#endif							/* _NTLK_UNIT_H_ */
