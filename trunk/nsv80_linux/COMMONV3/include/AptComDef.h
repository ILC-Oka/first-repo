/**
 * @file AptComDef.h
 *	A-PT 通信処理関連のﾍｯﾀﾞﾌｧｲﾙ定義 \n
 *	作成者 2002.06.27 S.Nakata
*/
// ==========================================================================
// @(h) AptComDef.h 			ver 01.00 ( RUN Ver 2.10 2002.06.27 S.Nakata )

// @(s)
// A-PT 通信処理関連のﾍｯﾀﾞﾌｧｲﾙ定義
// 本ファイルはFinsCom関数／FinsCom関数とのI/F関数で共通的に
// 使用する定数や変数に関するヘッダーファイルである。
//				 

#ifndef _APTCOMDEF_H_INC
#define _APTCOMDEF_H_INC 1


// ==========================================================================
//	定数宣言
// ==========================================================================

/// PNLRetryConfirmOM関数:sDlgFlagﾊﾟﾗﾒｰﾀ定義
#define DLG_NOT_SHOW				0	  	///< 自動復帰ありの場合は異常ﾀﾞｲｱﾛｸﾞを表示しない
#define DLG_SHOW					1	  	///< 自動復帰ありの場合でも異常ﾀﾞｲｱﾛｸﾞ表示する

#define READ_RETRY_CONFIRM			0	  	///< ﾓﾆﾀ処理での異常処理関数からの呼び出し
#define WRITE_RETRY_CONFIRM			10	  	///< ﾕｰｻﾞ操作での書込み異常処理関数からの呼び出し
#define SYSMEM_RETRY_CONFIRM		20	  	///< SB/SW書込み異常処理関数からの呼び出し
#define MACRO_RETRY_CONFIRM			30	  	///< マクロ異常処理関数からの呼び出し
#define TAGNAME_RETRY_CONFIRM		40	  	///< タグ解決エラーを処理するためのID（RevIDエラーはREADやWRITEのタイミングで返ります）
#define TAGLISTCFG_ERROR_CONFIRM	97	  	///< TagList.cfgが壊れていたり、存在しなかった場合にエラーを処理するためのID
#define TAGTYPE_ERROR_CONFIRM		98	  	///< タグ格納形式と変数テーブル上の型が異なるエラーを処理するためのID
#define HOST_FILE_ERROR_CONFIRM		99	  	///< SB/SW書込み異常処理関数からの呼び出し

#define AUTO_REVERT_ERROR_RESP		-1		///< 自動復帰ありでのｴﾗｰﾚｽﾎﾟﾝｽ（PNLRetryConfirmOM）

/// FGWﾕﾆｯﾄｱﾄﾞﾚｽ定義
#define NTLK_SERIALA_NET_ADDR		111		///< FGW NTLK0 のNET番号(=111固定)
#define NTLK_SERIALB_NET_ADDR		112		///< FGW NTLK1 のNET番号(=112固定)

/// NS通信ﾎﾟｰﾄ番号定義
#define NS_PORT_EVT_NUM		0				///< ＰＴメモリ用ポート番号＆ＳＩＤ
#define NS_PORT_A_NUM		1				///< ポートＡ用ポート番号＆ＳＩＤ
#define NS_PORT_B_NUM		2				///< ポートＢ用ポート番号＆ＳＩＤ
#define NS_PORT_ETN_NUM		3				///< イーサネット用ポート番号＆ＳＩＤ

#define NS_NODE_EVT_NUM		0				///< ＰＴメモリ用ノード番号
#define NS_NODE_A_NUM		1				///< ポートＡ用ノード番号
#define NS_NODE_B_NUM		2				///< ポートＢ用ノード番号
#define NS_NODE_ETN_NUM		3				///< イーサネット用ノード番号

#define NO_RESPONSE_NODE	255				///< 送信先ノード番号=255（レスポンス処理しない）

///< BIN⇒BCD変換ﾏｸﾛ定義
#define bin_to_bcd(n) ((((u_int16)(n) / (u_int16)10) << 4)\
         + (((u_int16)(n) % (u_int16)10) & 0x0F))

/// 通信要求コマンド定義(2002.12.04追加)
#define CMD_CONNECT 	 0x0000L		///< 接続
#define CMD_MONITOR 	 0x0100L		///< 登録モニタ
#define CMD_READ 		 0x0200L		///< 読み出し
#define CMD_WRITE 		 0x0300L		///< 書き込み
#define CMD_SENDRECV	 0x0400L		///< コマンド送受信用(Ver3.0用に追加)
#define CMD_TAGCHECK	 0x0500L		///< タグテーブルの照合、タグ変数からアドレスへ変換
#define CMD_USERCMD		 0x0600L		///< CPROC経由任意コマンド送信(CIP通信テスト用)

	// 2008.02.18 [NSV800] 播戸:CMD順に並び替え＋コメント追加
/// 通信要求ファンクション定義(2002.12.04追加)
	//CMD_CONNECT
#define FUNC_CONNECT 	 0x0100L		///< 接続要求
#define FUNC_VTMEXTEND 	 0x0101L		///< VTM拡張接続要求
#define FUNC_DISCONNECT  0x0200L		///< 接続解除要求

	//CMD_MONITOR
#define FUNC_MONCLEAR 	 0x0000L		///< 登録内容のクリア(Run分のみクリア)
#define FUNC_TRENDMONCLEAR 	 0x0001L	///< 登録内容のクリア(TrendProc分のみクリア)
#define FUNC_SBSWCLEAR 	 0x0002L		///< 登録内容のクリア($SB/$SW分のみクリア)
#define FUNC_MONADD0 	 0x0010L		///< 追加登録０
#define FUNC_MONADD1 	 0x0011L		///< 追加登録１
#define FUNC_MONSTART 	 0x0020L		///< モニタ開始
#define FUNC_MONSTOP 	 0x0030L		///< モニタ中断
#define FUNC_MONREQ 	 0x0040L		///< モニタ要求

	//CMD_READ
#define FUNC_READREQ 	 		0x0010L		///< 一括読み出し(Run用)
#define FUNC_READREQ_NORETRY 	0x0011L		///< 一括読み出しリトライ無要求(2009.02.10 NSV820ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送仕様変更用に追加)
#define FUNC_READREQ1 	 		0x0012L		///< 一括読み出し(TrendProc用)

	//CMD_WRITE
	// 2008.02.18 [NSV800] 播戸:直値定数を定義済定数化
#define FUNC_FINS3225   		0x0000L		///< FINS3225用(2002.12.04 Ver3.0仕様変更用に追加)
#define FUNC_WRITEREQ    		0x0020L		///< 一括書き込み(2002.12.04 Ver3.0仕様変更用に追加)
#define FUNC_WRITEREQ_NORETRY   0x0021L		///< 一括書き込みリトライ無要求(2009.02.10 NSV820ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送仕様変更用に追加)
#define FUNC_MULTIWRITE  		0x0030L		///< 複合書き込み

	//CMD_SENDRECV
#define FUNC_FINSREQ 	 0x0050L		///< FINSコマンド送受信(Ver3.0用に追加)

	//CMD_TAGCHECK
#define FUNC_TAGCHECK 	 0x0000L		///< CIPタグ照合

	//CMD_USERCMD
#define FUNC_CIPSREQ 	 0x0010L		///< CIPコマンド送受信

/// ＳＢ／ＳＷ関連定義
#define SB_MEMORY_MAX_BIT	(SB_DATA_NUM_RUN*16)// NSV6:SB(ＢＩＴ単位)

/// PTメモリアクセス関連エラー定義
#define EM_MEM_ERROR	0x7F		// イベントメモリー内部エラー
#define EM_MEM_OVER		0x2B		// イベントメモリー内部エラー（範囲オーバー）

#define EM_USERMAX_ADDR_B	2047	// ユーザ使用の最大アドレス値($BのCH番号)
#define EM_USERMAX_ADDR		32767	// ユーザ使用の最大アドレス値($B/$Wのアドレス)
#define EM_USERMAX_ADDR_HB	511		// ユーザ使用の最大アドレス値($HBのCHｱﾄﾞﾚｽ)
#define EM_USERMAX_ADDR_HW	8191	// ユーザ使用の最大アドレス値($HWのCHｱﾄﾞﾚｽ)

#define	START_SRAM_ADD		0x08000000	// [NSV6.03]SRAM先頭ｱﾄﾞﾚｽ
#define	SRAM_AREA_SIZE		0x00080000	// [NSV6.03]SRAM先頭ｻｲｽﾞ

#define	AREA_HBUSR_START	0x08073800	// [NSV6.03]$HB-ﾕｰｻﾞ領域SRAM先頭ｱﾄﾞﾚｽ
#define	AREA_HBUSR_END		0x08073BFF	// [NSV6.03]$HB-ﾕｰｻﾞ領域SRAM最終ｱﾄﾞﾚｽ
#define	AREA_HWUSR_START	0x08074000	// [NSV6.03]$HW-ﾕｰｻﾞ領域SRAM先頭ｱﾄﾞﾚｽ
#define	AREA_HWUSR_END		0x08077FFF	// [NSV6.03]$HW-ﾕｰｻﾞ領域SRAM最終ｱﾄﾞﾚｽ

#define	AREA_HBSAP_START	0x08073C00	// [NSV6.03]$HB-SAP領域SRAM先頭ｱﾄﾞﾚｽ
#define	AREA_HBSAP_END		0x08073FFF	// [NSV6.03]$HB-SAP領域SRAM最終ｱﾄﾞﾚｽ
#define	AREA_HWSAP_START	0x08078000	// [NSV6.03]$HW-SAP領域SRAM先頭ｱﾄﾞﾚｽ
#define	AREA_HWSAP_END		0x0807BFFF	// [NSV6.03]$HW-SAP領域SRAM最終ｱﾄﾞﾚｽ

#define ALARM_MONITOR_FALG		(0x1)	// [NSV7]ｱﾗｰﾑﾓﾆﾀ監視ﾌﾗｸﾞ
#define DLOG_MONITOR_FALG		(0x2)	// [NSV7]常時ﾃﾞｰﾀﾛｸﾞﾓﾆﾀ監視ﾌﾗｸﾞ
#define DBLK_MONITOR_FALG		(0x4)	// [NSV7]ﾃﾞｰﾀﾌﾞﾛｯｸﾓﾆﾀ監視ﾌﾗｸﾞ
#define PTRG_MONITOR_FALG		(0x8)	// [NSV7]ﾌﾟﾛｼﾞｪｸﾄﾄﾘｶﾞﾓﾆﾀ監視ﾌﾗｸﾞ
#define SBSW_MONITOR_FALG		(0x10)	// [NSV7]SB/SWﾓﾆﾀ監視ﾌﾗｸﾞ

/// エラー表示時のメッセージ（言語非依存のため、固定メッセージを使用。）
#define	EMSG_STRING_PRINT_FORMAT_MB			("%s")			// 文字列を表示するためのFormat（MultiByte）
#define	EMSG_STRING_PRINT_FORMAT			TEXT("%s")		// 文字列を表示するためのFormat（Flexible String）
#define	EMSG_MISSING_HOST_MESSAGE_MB		("???")			// ホストが見つからなかった時に表示するメッセージ（MultiByte）
#define	EMSG_MISSING_HOST_MESSAGE			TEXT("???")		// ホストが見つからなかった時に表示するメッセージ（Flexible String）
#define	EMSG_MISSING_ADDRESS_MESSAGE_MB		("????")		// アドレスまたはタグが見つからなかった時に表示するメッセージ（MultiByte）
#define	EMSG_MISSING_ADDRESS_MESSAGE		TEXT("????")	// アドレスまたはタグが見つからなかった時に表示するメッセージ（Flexible String）

// ==========================================================================
//	構造体宣言
// ==========================================================================
// 2006.10.15	[NSV800]アラーム・ラダーモニター連動
typedef struct {			///< エンコードアドレス構造体
	WORD 	wHostID;		///< ﾎｽﾄID(0:PT内部)
	WORD 	wNetwork;		///< ネットワークID
	WORD 	wNode;			///< ノード
	WORD 	wTarget;		///< ホスト種別
	WORD 	wEndian;		///< エンディアン種別(0:ビッグエンディアン 1:リトルエンディアン)
	BYTE 	ioKind;			///< FINSチャネル種別
	WORD 	nBit;			///< ﾋﾞｯﾄ位置(0～31)
	ULONG 	ulAddress;		///< アドレス
} ADDRESS_ENC, *PADDRESS_ENC;

// ==========================================================================
//	関数宣言
// ==========================================================================
int VLA_ExSendMsg(void *pHandle,ULONG ulCmId,ULONG ulCmd,ULONG ulFunc,ULONG ulSeqn,ULONG ulSNum,CHAR *pcSend,ULONG ulFlags,ULONG ulCmdNum);
int VLA_ExRecvMsg(void *pHandle,ULONG ulCmId,ULONG *pulRet,ULONG *pulSeqn,ULONG *pulRNum,CHAR *pcSend,ULONG ulTimeOut );
int VLA_ExWriteRecvMsg(void *pHandle);
int VLA_ExMemWriteRecvMsg(void *pHandle);

int	PNLLDGetWaitingForWriteInDemand( void *pHandle, int *pMax, int *pNow );
int IPSSGetDeviceWriteWaiting( void *pHandle, int *pMax, int *pNow );

void TermCom(void);
void VLA_ExErrorChk(void *pHandle);							// [NSV6]
HANDLE	Cproc_new(BYTE byUnitAddr, LPCSTR	lpszUnitName);	// [NSV6]
void Cproc_delete(HANDLE hNet );							// [NSV6]
event_id Cproc_getEventHandle(HANDLE hNet );				// [NSV6]

#endif			// _APT_COMDEF_H_INC
