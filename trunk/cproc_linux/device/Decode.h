/** @file
@brief	CfinsDecorderクラスで用いる定義･構造体定義部\n
		デコード処理用構造体を追加する場合はこのヘッダファイルに追記していくこと。\n
*/
#ifndef ___DECODE_H___
#define ___DECODE_H___

#include "plctable.h"
#include "C200com.h"

/****************************************************************************/
/* 各種通信処理定義															*/
/****************************************************************************/
#define BIN     			1			/* ﾃﾞｰﾀ型定義(BIN)					*/
#define HEX     			2			/* ﾃﾞｰﾀ型定義(HEX)					*/
#define OCT     			3			/* ﾃﾞｰﾀ型定義(OCT)					*/
#define DEC2    			4			/* ﾃﾞｰﾀ型定義(DEC２バイト)			*/
#define DEC3    			5			/* ﾃﾞｰﾀ型定義(DEC３バイト)			*/
#define DEC4    			6			/* ﾃﾞｰﾀ型定義(DEC４バイト)			*/

#define DATA_BIT			0						/* ﾃﾞｰﾀﾋﾞｯﾄ処理			*/
#define DATA_SHORT			1						/* ﾃﾞｰﾀﾜｰﾄﾞ処理			*/

/// 2002.12.07 add by S.Nakata
#define MULTIWRITE_TYPE			0		/// 通常書き込み処理
#define WRITEREQ_TYPE			1		/// マクロ要求書込み処理


/* 00/09/26  $SB/$SWﾀｲﾌﾟ追加 */
#define DATA_SB				10						/* $SBタイプ			*/
#define DATA_SW				11						/* $SWタイプ			*/
#define DATA_WRITE			20						/* 書き込みタイプ		*/

#define QQPORT_NUM 			2						/* QQするポート数		*/

#define COMM_BUF_SIZ		1024	/* 書き込み送信用ﾊﾞｯﾌｧｻｲｽﾞ 00/10/10 300->1024 */
#define MAX_PLCS			32						/* PLC最大接続数(未使用	*/
#define OFFLINE				0

#define	NONE				0
#define	SEND_RCV			1			/* 現在、書込み受信待機中を示す		*/
#define	RCV_RCV				2			/* 現在、読出し受信待機中を示す		*/


/*	CMメッセージ接続最大数				*/
// 00/07/04 mod naka (S) 今回メッセージ接続は１個のみ接続
#define MESS_CONECT_APP 	1				/*	メッセージ接続APP			*/
#define SB_TYPE 			0				/*	$SB通信処理中				*/
#define SW_TYPE 			1				/*	$SW通信処理中				*/
#define NOT_SBSW_TYPE 		-1				/*	ﾓﾆﾀ通信処理中				*/
// 00/07/04 mod naka (E)

/* SB/SWモニタータイプ定義 */
#define  SBSW_READ_MON		0				/* 読出し状態					*/
#define  SBSW_WRITE_MON		1				/* 書込み状態					*/
#define  SBSW_COMPLETE		2				/* 読出し／書込み完了状態		*/
#define  SBSW_NO_COMPLETE	3				/* 未完了						*/

#define READ_RESP_CHECK		0				/* 読み出しコマンド検査			*/
#define WRITE_RESP_CHECK	1				/* 書き込みコマンド検査			*/

#define READ_RESP_OK		1				/* 読み出しコマンド受信OK		*/
#define WRITE_RESP_OK		2				/* 書き込みコマンド受信OK		*/
#define WRITE_RESP_NG		3				/* 書き込みコマンドNG			*/
#define WCMEM_RESP_CHECK	4				///< マクロ書込みチェック実施用フラグ

/* Fins送受信用管理テーブル(99/11/15) */
#define FINS_SID_MIN_VAL    0				/* 最小SID 						*/
#define FINS_SID_MAX_VAL    250/*255*/		/* 最大SID 						*/

#define FINS_SID_SB_VAL     251				/* $SB用 						*/
#define FINS_SID_SW_VAL     252				/* $SW用 						*/
#define FINS_SID_REQ_VAL    255				/* 一括読み出し用 				*/

#define FINS_SID_CS1A_VAL   21			/* ＣＳ１モードきり変え用SID(ﾎﾟｰﾄA) */
#define FINS_SID_CS1B_VAL   22			/* ＣＳ１モードきり変え用SID(ﾎﾟｰﾄB) */
#define FINS_SID_ENTA_VAL   31			/* 優先登録用SID(ﾎﾟｰﾄA) 			*/
#define FINS_SID_ENTB_VAL   32			/* 優先登録用SID(ﾎﾟｰﾄB) 			*/

#define FINS_SID_SBSW_VAL	200			/* $SB/$SW用SID						*/

/****************************************************************************/
/*	CIO/TIM/CNT	ｱﾄﾞﾚｽ種別対応												*/
/****************************************************************************/
#define CIO_BOUND	2555
#define CIO_BOUND_1	2592	/* 96*27		*/
#define TIM_BOUND	2047	
#define TIM_BOUND_1	2112	/* 96*22 		*/
#define CNT_BOUND	4095	/* 2047+2048 	*/
#define CNT_BOUND_1 4160	/* 2047+96*22 	*/

#define CIO_C_BOUND			255				/* CIO Cｼﾘｰｽﾞの切れ目 		*/
#define CIO_C_BOUND_1		256				/* CIO Cｼﾘｰｽﾞの切れ目＋１	*/
#define CIO_C_MAP_BOUND		(96*3)			/* CIO Cｼﾘｰｽﾞﾏｯﾌﾟの切れ目(288)*/

#define PRIO_CLASS_NUM 3					/* 優先レベル数 					*/

#define PORT_NO_USE		-1					/* ポート使用可能フラグ				*/
#define PORT_EVT_NUM	0					/* ＰＴメモリ用ポート番号＆ＳＩＤ	*/
#define PORT_A_NUM		1					/* ポートＡ用ポート番号＆ＳＩＤ		*/
#define PORT_B_NUM		2					/* ポートＢ用ポート番号＆ＳＩＤ		*/
#define PORT_ETN_NUM	3					/* イーサネット用ポート番号＆ＳＩＤ	*/

#define WRITE_RETRY_RESET 		0
#define WRITE_RETRY_ALL_RESET 	1
#define SET_RETRY_MODE_APPEND 	0			/* append to the end of retry table */
#define SET_RETRY_MODE_INSERT	1			/* insert to the beginging of the retry table */

#define DLG_SHOW		1	  				/* 自動復帰ありの場合でも異常ﾀﾞｲｱﾛｸﾞ表示する */
#define DLG_NOT_SHOW	0	  				/* 自動復帰ありの場合は異常ﾀﾞｲｱﾛｸﾞを表示しない */

// 2008.02.18 [NSV800] 播戸:CIP通信テスト対応
//#define AD_SYSRCV	 	899					/* システム設定で受信フラグとして使用 */
#define FINS_EV_NAME 	"FINS_SEND_RECV"	/* 送受信完結型用イベント名           */

/*	CMメッセージ通信リターンコード		*/
#define CM_FUNCTION_DONE   	0x00000000L	/*	正常に完了						*/
#define CM_CONNECT_OVERFLOW 0x00000FFFL /*	接続可能数を超えた				*/
#define CM_MON_NODATA 	    0x00001000L	/*	モニタするデータがない			*/
#define CM_MON_NOSTART	   	0x00001001L	/*	モニタ中でない					*/
#define CM_MON_OVERFLOW	   	0x00001002L	/*	登録数を超えてモニタ要求した	*/
#define CM_HOST_UNKNOWN     0x00002000L	/*	知らないホストがある(扱えない)	*/
#define CM_HOST_OVERLEN     0x00002001L	/*	lenが長すぎる					*/
#define CM_HOST_OVERFLOW    0x00002FFFL	/*	登録可能数を超えた				*/
#define CM_NO_CONNECT_APP   0x00008000L	/*	接続していない					*/
#define CM_GENERAL_ERROR    0x0000FFFFL	/*	その他のエラー(CM固有など)		*/
#define CM_UNKNOWN_COMMAND  0xFFFFFFFFL	/*	知らないファンクション			*/
#define CM_NO_MEMORY	    0x00003000L	/*	メモリーがない					*/

/****************************************************************************/
/*	M:N制御用定義															*/
/****************************************************************************/
/*	2002.01.31 M:N制御用構造体	*/
#define MN_BIT_MON_START_FLAG			0x10	/* ﾋﾞｯﾄﾓﾆﾀ開始 		0001 0000		*/
#define MN_WORD_MON_START_FLAG			0x20	/* ﾜｰﾄﾞﾓﾆﾀ開始 		0010 0000		*/
#define MN_BIT_MON_END_FLAG				0x01	/* ﾋﾞｯﾄﾓﾆﾀ終了 		0000 0001		*/
#define MN_WORD_MON_END_FLAG			0x02	/* ﾜｰﾄﾞﾓﾆﾀ終了 		0000 0010		*/
#define MN_MON_ERROR_FLAG				0x08	/* 通信異常発生中	0000 1000		*/
#define MN_MON_QQ_ERROR_FLAG			0x04	/* QQ異常発生中		0000 0100		*/

#define MN_INIT_INDEX					0		/* INDEX未使用		*/
#define MN_INIT_OFFSET					0xFF	/* OFFSET未使用		*/

#define ETN_WRITE_RETRY_MODE			0		///< 書込みﾘﾄﾗｲﾓｰﾄﾞ
#define ETN_WRITE_TIME_OUT_MODE			1		///< 書込みﾀｲﾑｱｳﾄﾓｰﾄﾞ
#define	ETN_WRITE_CANCEL_MODE			2		///< 書込みｷｬﾝｾﾙﾓｰﾄﾞ

#define PT_B_MAX				(65536)	/// NS Ver3.0 でPTﾒﾓﾘ拡張
#define PT_W_MAX				(65536)	/// NS Ver3.0 でPTﾒﾓﾘ拡張
#define PT_TR_MAX				(65536)	/// TRの最大もあわせておく

/****************************************************************************/
/* 各種最大定義																*/
/****************************************************************************/
#define MAX_WORD_TYPE 96				/*	サイクリック連続ワード最大数	*/
#define MAX_BIT_TYPE 1536				/*	サイクリック連続ビット最大数	*/

// OMRON上位ﾘﾝｸﾕﾆｯﾄの不具合？により 1伝文では89点までしか応答されない  
// ので最大80点(16の倍数)とする 
#define MAX_BIT_TYPE_TSCS 1536			/*	TS/CS サイクリック連続ビット最大数	*/

#define MAX_BIT_WRITE 			160		/*	ビット最大数					*/
#define MAX_MESSAGE_MAP_WORD 	1000	/*	メッセージ通信の最大マップ数WORD*/
#define MAX_MESSAGE_MAP_BIT 	200		/*	メッセージ通信の最大マップ数BIT	*/
#define MAX_MESSAGE_TAG 		4000	/*	メッセージ通信の最大タグ数		*/

#define QQTOTAL 				127		/* 最大127点						*/

#define MAX_PORT_NUM			4		/* ポート最大数（内部、ﾎﾟｰﾄA、ﾎﾟｰﾄB、ｲｰｻ) */



/****************************************************************************/
/*ホストIDデコード用構造体													*/
/****************************************************************************/
const struct comms_data_type C200H_series[] = {
			{ 'W',	  0,   0, 32767, DEC4, DATA_SHORT},		// ＰＴメモリー$W
			{ 'S',	'W',   0, 32767, DEC4, DATA_SHORT},		// ＰＴメモリー$SW
			{ 'T',	'R',   0,  1000, DEC4, DATA_SHORT},		// ＰＴメモリー$TR
			{ 'N',	  0,   0, 32767, DEC4, DATA_SHORT},		// 入出力リレー
			{ 'H',	'R',   0, 32767, DEC4, DATA_SHORT},		// 保持リレー
			{ 'A',	'R',   0, 32767, DEC4, DATA_SHORT},		// 補助記憶リレー
			{ 'L',	'R',   0, 32767, DEC4, DATA_SHORT},		// リンクリレー
			{ 'D',	'M',   0, 32767, DEC4, DATA_SHORT},		// データメモリ(読み書きＯＫ)
			{ 'E',	'M',   0, 32767, DEC4, DATA_SHORT},		// 拡張ﾃﾞｰﾀﾒﾓﾘ
			{ 'E',	'0',   0, 32767, DEC4, DATA_SHORT},		// 拡張ﾃﾞｰﾀﾒﾓﾘ0
			{ 'E',	'1',   0, 32767, DEC4, DATA_SHORT},		// 拡張ﾃﾞｰﾀﾒﾓﾘ1
			{ 'E',	'2',   0, 32767, DEC4, DATA_SHORT},		// 拡張ﾃﾞｰﾀﾒﾓﾘ2
			{ 'E',	'3',   0, 32767, DEC4, DATA_SHORT},		// 拡張ﾃﾞｰﾀﾒﾓﾘ3
			{ 'E',	'4',   0, 32767, DEC4, DATA_SHORT},		// 拡張ﾃﾞｰﾀﾒﾓﾘ4
			{ 'E',	'5',   0, 32767, DEC4, DATA_SHORT},		// 拡張ﾃﾞｰﾀﾒﾓﾘ5
			{ 'E',	'6',   0, 32767, DEC4, DATA_SHORT},		// 拡張ﾃﾞｰﾀﾒﾓﾘ6
			{ 'E',	'7',   0, 32767, DEC4, DATA_SHORT},		// 拡張ﾃﾞｰﾀﾒﾓﾘ7
			{ 'E',	'8',   0, 32767, DEC4, DATA_SHORT},		// 拡張ﾃﾞｰﾀﾒﾓﾘ8
			{ 'E',	'9',   0, 32767, DEC4, DATA_SHORT},		// 拡張ﾃﾞｰﾀﾒﾓﾘ9
			{ 'E',	'A',   0, 32767, DEC4, DATA_SHORT},		// 拡張ﾃﾞｰﾀﾒﾓﾘA
			{ 'E',	'B',   0, 32767, DEC4, DATA_SHORT},		// 拡張ﾃﾞｰﾀﾒﾓﾘB
			{ 'E',	'C',   0, 32767, DEC4, DATA_SHORT},		// 拡張ﾃﾞｰﾀﾒﾓﾘC
			{ 'T',	'I',   0, 32767, DEC4, DATA_SHORT},		// タイマ
			{ 'C',	'N',   0, 32767, DEC4, DATA_SHORT},		// カウンタ
			{ 'W',	'R',   0, 32767, DEC4, DATA_SHORT},		// 内部補助リレー
			{ 'E',	'D',   0, 32767, DEC4, DATA_SHORT},		// 拡張ﾃﾞｰﾀﾒﾓﾘD
			{ 'E',	'E',   0, 32767, DEC4, DATA_SHORT},		// 拡張ﾃﾞｰﾀﾒﾓﾘE
			{ 'E',	'F',   0, 32767, DEC4, DATA_SHORT},		// 拡張ﾃﾞｰﾀﾒﾓﾘF
			{ 'E',	'G',   0, 32767, DEC4, DATA_SHORT},		// 拡張ﾃﾞｰﾀﾒﾓﾘG(10)
			{ 'E',	'H',   0, 32767, DEC4, DATA_SHORT},		// 拡張ﾃﾞｰﾀﾒﾓﾘH(11)
			{ 'E',	'I',   0, 32767, DEC4, DATA_SHORT},		// 拡張ﾃﾞｰﾀﾒﾓﾘI(12)
			{ 'E',	'J',   0, 32767, DEC4, DATA_SHORT},		// 拡張ﾃﾞｰﾀﾒﾓﾘJ(13)
			{ 'E',	'K',   0, 32767, DEC4, DATA_SHORT},		// 拡張ﾃﾞｰﾀﾒﾓﾘK(14)
			{ 'E',	'L',   0, 32767, DEC4, DATA_SHORT},		// 拡張ﾃﾞｰﾀﾒﾓﾘL(15)
			{ 'E',	'N',   0, 32767, DEC4, DATA_SHORT},		// 拡張ﾃﾞｰﾀﾒﾓﾘM(16)	//Mは、従来のEMエリアの重複するため抜く。
			{ 'E',	'O',   0, 32767, DEC4, DATA_SHORT},		// 拡張ﾃﾞｰﾀﾒﾓﾘM(17)
			{ 'E',	'P',   0, 32767, DEC4, DATA_SHORT},		// 拡張ﾃﾞｰﾀﾒﾓﾘM(18)
			0};

const struct comms_data_type C200H_series_BIT[] = {
			{ 'B',	 0,    0, 32767, DEC4, DATA_BIT},		// ＰＴメモリー$B
			{ 'S', 'B',    0, 32767, DEC4, DATA_BIT},		// ＰＴメモリー$SB
			{ 'N',	 0,    0, 32767, DEC4, DATA_BIT},		// 入出力リレー
			{ 'H', 'R',    0, 32767, DEC4, DATA_BIT},		// 保持リレー
			{ 'A', 'R',    0, 32767, DEC4, DATA_BIT},		// 補助記憶リレー
			{ 'L', 'R',    0, 32767, DEC4, DATA_BIT},		// リンクリレー
			{ 'D', 'M',    0, 32767, DEC4, DATA_BIT},		// データメモリ(読み書きＯＫ)
			{ 'E', 'M',    0, 32767, DEC4, DATA_BIT},		// 拡張ﾃﾞｰﾀﾒﾓﾘ
			{ 'E', '0',    0, 32767, DEC4, DATA_BIT},		// 拡張ﾃﾞｰﾀﾒﾓﾘﾊﾞﾝｸ0
			{ 'E', '1',    0, 32767, DEC4, DATA_BIT},		// 拡張ﾃﾞｰﾀﾒﾓﾘﾊﾞﾝｸ1
			{ 'E', '2',    0, 32767, DEC4, DATA_BIT},		// 拡張ﾃﾞｰﾀﾒﾓﾘﾊﾞﾝｸ2
			{ 'E', '3',    0, 32767, DEC4, DATA_BIT},		// 拡張ﾃﾞｰﾀﾒﾓﾘﾊﾞﾝｸ3
			{ 'E', '4',    0, 32767, DEC4, DATA_BIT},		// 拡張ﾃﾞｰﾀﾒﾓﾘﾊﾞﾝｸ4
			{ 'E', '5',    0, 32767, DEC4, DATA_BIT},		// 拡張ﾃﾞｰﾀﾒﾓﾘﾊﾞﾝｸ5
			{ 'E', '6',    0, 32767, DEC4, DATA_BIT},		// 拡張ﾃﾞｰﾀﾒﾓﾘﾊﾞﾝｸ6
			{ 'E', '7',    0, 32767, DEC4, DATA_BIT},		// 拡張ﾃﾞｰﾀﾒﾓﾘﾊﾞﾝｸ7
			{ 'E', '8',    0, 32767, DEC4, DATA_BIT},		// 拡張ﾃﾞｰﾀﾒﾓﾘﾊﾞﾝｸ8
			{ 'E', '9',    0, 32767, DEC4, DATA_BIT},		// 拡張ﾃﾞｰﾀﾒﾓﾘﾊﾞﾝｸ9
			{ 'E', 'A',    0, 32767, DEC4, DATA_BIT},		// 拡張ﾃﾞｰﾀﾒﾓﾘﾊﾞﾝｸA
			{ 'E', 'B',    0, 32767, DEC4, DATA_BIT},		// 拡張ﾃﾞｰﾀﾒﾓﾘﾊﾞﾝｸB
			{ 'E', 'C',    0, 32767, DEC4, DATA_BIT},		// 拡張ﾃﾞｰﾀﾒﾓﾘﾊﾞﾝｸC
			{ 'W', 'R',    0, 32767, DEC4, DATA_BIT},		// 内部補助リレー
			{ 'T', 'K',    0, 32767, DEC4, DATA_BIT},		// タスクフラグ
			{ 'T', 'U',    0, 32767, DEC4, DATA_BIT},		// タイマ
 			{ 'C', 'U',    0, 32767, DEC4, DATA_BIT},		// カウンタ
			{ 'E', 'D',    0, 32767, DEC4, DATA_BIT},		// 拡張ﾃﾞｰﾀﾒﾓﾘﾊﾞﾝｸD
			{ 'E', 'E',    0, 32767, DEC4, DATA_BIT},		// 拡張ﾃﾞｰﾀﾒﾓﾘﾊﾞﾝｸE
			{ 'E', 'F',    0, 32767, DEC4, DATA_BIT},		// 拡張ﾃﾞｰﾀﾒﾓﾘﾊﾞﾝｸF
			{ 'E', 'G',    0, 32767, DEC4, DATA_BIT},		// 拡張ﾃﾞｰﾀﾒﾓﾘﾊﾞﾝｸG(EM10)
			{ 'E', 'H',    0, 32767, DEC4, DATA_BIT},		// 拡張ﾃﾞｰﾀﾒﾓﾘﾊﾞﾝｸH(EM11)
			{ 'E', 'I',    0, 32767, DEC4, DATA_BIT},		// 拡張ﾃﾞｰﾀﾒﾓﾘﾊﾞﾝｸI(EM12)
			{ 'E', 'J',    0, 32767, DEC4, DATA_BIT},		// 拡張ﾃﾞｰﾀﾒﾓﾘﾊﾞﾝｸJ(EM13)
			{ 'E', 'K',    0, 32767, DEC4, DATA_BIT},		// 拡張ﾃﾞｰﾀﾒﾓﾘﾊﾞﾝｸK(EM14)
			{ 'E', 'L',    0, 32767, DEC4, DATA_BIT},		// 拡張ﾃﾞｰﾀﾒﾓﾘﾊﾞﾝｸL(EM15)
			{ 'E', 'N',    0, 32767, DEC4, DATA_BIT},		// 拡張ﾃﾞｰﾀﾒﾓﾘﾊﾞﾝｸN(EM16)	//Mは、従来のEMエリアの重複するため抜く。
			{ 'E', 'O',    0, 32767, DEC4, DATA_BIT},		// 拡張ﾃﾞｰﾀﾒﾓﾘﾊﾞﾝｸO(EM17)
			{ 'E', 'P',    0, 32767, DEC4, DATA_BIT},		// 拡張ﾃﾞｰﾀﾒﾓﾘﾊﾞﾝｸP(EM18)
			0};


struct comms_data_type2 {
	char	dev;			// デバイス１
	char	dev2;			// デバイス２
	char	add_type;		// デバイス基数
	short	dev_type;		// ビット/ワードタイプ
};


/****************************************************************************/
/*ホストIDデコード用構造体（マルチベンダ用）								*/
/****************************************************************************/
const struct comms_data_type2 MELSEC[] = {
	{'M', '\0', DEC4, DATA_BIT	},		// 内部リレー
	{'L', '\0', DEC4, DATA_BIT	},		// ラッチリレー
	{'X', '\0', HEX,  DATA_BIT	},		// 入力リレー
	{'Y', '\0', HEX,  DATA_BIT	},		// 出力リレー
	{'B', '\0', HEX,  DATA_BIT	},		// リンクリレー
	{'D', '\0', DEC4, DATA_SHORT},		// データレジスタ
	{'W', '\0', HEX,  DATA_SHORT},		// リンクレジスタ
	{'T', '\0', DEC4, DATA_SHORT},		// タイマ
	{'C', '\0', DEC4, DATA_SHORT},		// カウンタ
	0
};

/////////////////////////////////////////////////////////////////
/// 2006.01.13	[NSV660]マルチベンダ(Siemens)対応
struct comms_data_type3{
	char dev;
	char dev2;
	BYTE cBitCode;
	BYTE cWordCode;
	short nDeviceSize;
	short nAddressPos;
	unsigned long nMaxAddr;
};
const struct comms_data_type3 SIEMENS[] = {
	{'I', '\0', 0x30, 0x00, 1, 1, 65535},
	{'Q', '\0', 0x32, 0x00, 1, 1, 65535},
	{'M', '\0', 0x20, 0x00, 1, 1, 65535},
	{'T', '\0', 0x00, 0xB1, 1, 1, 65535},
	{'C', '\0', 0x00, 0x82, 1, 1, 65535},
	{'D', 'B' , 0x18, 0x98, 2, 7, 65535},
	{'I', 'W' , 0x00, 0xB0, 2, 2, 65535},
	{'Q', 'W' , 0x00, 0xB2, 2, 2, 65535},
	{'M', 'W' , 0x00, 0xA0, 2, 2, 65535},
};


/////////////////////////////////////////////////////////////////
// 2006.03.27	[NSV660]新温調ユニット(EJ1/E5CN)対応
struct comms_data_type4{
	char dev;
	char dev2;
	BYTE cBitCode;
	BYTE cWordCode;
	short nAddressPos;
	unsigned long nMaxAddr;
};
const struct comms_data_type4 THERMO_EJ1[] = {
	{'C', '0', 0x40, 0xC0, 2, 8191},
	{'C', '1', 0x41, 0xC1, 2, 8191},
	{'C', '2', 0x42, 0xC2, 2, 8191},
	{'C', '3', 0x43, 0xC3, 2, 8191},
	{'C', '4', 0x44, 0xC4, 2, 8191},
	{'C', '5', 0x45, 0xC5, 2, 8191},
	{'C', '6', 0x46, 0xC6, 2, 8191},
	{'C', '7', 0x47, 0xC7, 2, 8191},
	{'C', '8', 0x48, 0xC8, 2, 8191},
	{'C', '9', 0x49, 0xC9, 2, 8191},
	{'C', 'A', 0x4A, 0xCA, 2, 8191},
	{'C', 'B', 0x4B, 0xCB, 2, 8191},
	{'C', 'C', 0x4C, 0xCC, 2, 8191},
	{'C', 'D', 0x4D, 0xCD, 2, 8191},
	{'C', 'E', 0x4E, 0xCE, 2, 8191},
	{'C', 'F', 0x4F, 0xCF, 2, 8191},
	{'D', '0', 0x50, 0xD0, 2, 8191},
	{'D', '1', 0x51, 0xD1, 2, 8191},
	{'D', '2', 0x52, 0xD2, 2, 8191},
	{'D', '3', 0x53, 0xD3, 2, 8191},
	{'D', '4', 0x54, 0xD4, 2, 8191},
	{'D', '5', 0x55, 0xD5, 2, 8191},
	{'D', '6', 0x56, 0xD6, 2, 8191},
	{'D', '7', 0x57, 0xD7, 2, 8191},
	{'D', '8', 0x58, 0xD8, 2, 8191},
	{'D', '9', 0x59, 0xD9, 2, 8191},
	{'D', 'A', 0x5A, 0xDA, 2, 8191},
	{'D', 'B', 0x5B, 0xDB, 2, 8191},
	{'D', 'C', 0x5C, 0xDC, 2, 8191},
	{'D', 'D', 0x5D, 0xDD, 2, 8191},
	{'D', 'E', 0x5E, 0xDE, 2, 8191},
	{'D', 'F', 0x5F, 0xDF, 2, 8191},
	{'E', '0', 0x60, 0xE0, 2, 8191},
	{'E', '1', 0x61, 0xE1, 2, 8191},
	{'E', '2', 0x62, 0xE2, 2, 8191},
	{'E', '3', 0x63, 0xE3, 2, 8191},
	{'E', '4', 0x64, 0xE4, 2, 8191},
	{'E', '5', 0x65, 0xE5, 2, 8191},
	{'E', '6', 0x66, 0xE6, 2, 8191},
	{'E', '7', 0x67, 0xE7, 2, 8191},
	{'E', '8', 0x68, 0xE8, 2, 8191},
	{'E', '9', 0x69, 0xE9, 2, 8191},
	{'E', 'A', 0x6A, 0xEA, 2, 8191},
	{'E', 'B', 0x6B, 0xEB, 2, 8191},
	{'E', 'C', 0x6C, 0xEC, 2, 8191},
	{'E', 'D', 0x6D, 0xED, 2, 8191},
	{'E', 'E', 0x6E, 0xEE, 2, 8191},
	{'E', 'F', 0x6F, 0xEF, 2, 8191},
	{'F', '0', 0x70, 0xF0, 2, 8191},
	{'F', '1', 0x71, 0xF1, 2, 8191},
	{'F', '2', 0x72, 0xF2, 2, 8191},
	{'F', '3', 0x73, 0xF3, 2, 8191},
	{'F', '4', 0x74, 0xF4, 2, 8191},
	{'F', '5', 0x75, 0xF5, 2, 8191},
	{'F', '6', 0x76, 0xF6, 2, 8191},
	{'F', '7', 0x77, 0xF7, 2, 8191},
	{'F', '8', 0x78, 0xF8, 2, 8191},
	{'F', '9', 0x79, 0xF9, 2, 8191},
	{'F', 'A', 0x7A, 0xFA, 2, 8191},
	{'F', 'B', 0x7B, 0xFB, 2, 8191},
	{'F', 'C', 0x7C, 0xFC, 2, 8191},
	{'F', 'D', 0x7D, 0xFD, 2, 8191},
	{'F', 'E', 0x7E, 0xFE, 2, 8191},
	{'F', 'F', 0x7F, 0xFF, 2, 8191},
};
const struct comms_data_type4 THERMO_E5CN[] = {
	{'C', '0', 0x40, 0xC0, 2, 8191},
	{'C', '1', 0x41, 0xC1, 2, 8191},
	{'C', '2', 0x42, 0xC2, 2, 8191},
	{'C', '3', 0x43, 0xC3, 2, 8191},
	{'C', '4', 0x44, 0xC4, 2, 8191},
	{'C', '5', 0x45, 0xC5, 2, 8191},
	{'C', '6', 0x46, 0xC6, 2, 8191},
	{'C', '7', 0x47, 0xC7, 2, 8191},
	{'C', '8', 0x48, 0xC8, 2, 8191},
	{'C', '9', 0x49, 0xC9, 2, 8191},
	{'C', 'A', 0x4A, 0xCA, 2, 8191},
	{'C', 'B', 0x4B, 0xCB, 2, 8191},
	{'C', 'C', 0x4C, 0xCC, 2, 8191},
	{'C', 'D', 0x4D, 0xCD, 2, 8191},
	{'C', 'E', 0x4E, 0xCE, 2, 8191},
	{'C', 'F', 0x4F, 0xCF, 2, 8191},
	{'D', '0', 0x50, 0xD0, 2, 8191},
	{'D', '1', 0x51, 0xD1, 2, 8191},
	{'D', '2', 0x52, 0xD2, 2, 8191},
	{'D', '3', 0x53, 0xD3, 2, 8191},
	{'D', '4', 0x54, 0xD4, 2, 8191},
	{'D', '5', 0x55, 0xD5, 2, 8191},
	{'D', '6', 0x56, 0xD6, 2, 8191},
	{'D', '7', 0x57, 0xD7, 2, 8191},
	{'D', '8', 0x58, 0xD8, 2, 8191},
	{'D', '9', 0x59, 0xD9, 2, 8191},
	{'D', 'A', 0x5A, 0xDA, 2, 8191},
	{'D', 'B', 0x5B, 0xDB, 2, 8191},
	{'D', 'C', 0x5C, 0xDC, 2, 8191},
	{'D', 'D', 0x5D, 0xDD, 2, 8191},
	{'D', 'E', 0x5E, 0xDE, 2, 8191},
	{'D', 'F', 0x5F, 0xDF, 2, 8191},
	{'E', '0', 0x60, 0xE0, 2, 8191},
	{'E', '1', 0x61, 0xE1, 2, 8191},
	{'E', '2', 0x62, 0xE2, 2, 8191},
	{'E', '3', 0x63, 0xE3, 2, 8191},
	{'E', '4', 0x64, 0xE4, 2, 8191},
	{'E', '5', 0x65, 0xE5, 2, 8191},
	{'E', '6', 0x66, 0xE6, 2, 8191},
	{'E', '7', 0x67, 0xE7, 2, 8191},
	{'E', '8', 0x68, 0xE8, 2, 8191},
	{'E', '9', 0x69, 0xE9, 2, 8191},
	{'E', 'A', 0x6A, 0xEA, 2, 8191},
	{'E', 'B', 0x6B, 0xEB, 2, 8191},
	{'E', 'C', 0x6C, 0xEC, 2, 8191},
	{'E', 'D', 0x6D, 0xED, 2, 8191},
	{'E', 'E', 0x6E, 0xEE, 2, 8191},
	{'E', 'F', 0x6F, 0xEF, 2, 8191},
	{'F', '0', 0x70, 0xF0, 2, 8191},
	{'F', '1', 0x71, 0xF1, 2, 8191},
	{'F', '2', 0x72, 0xF2, 2, 8191},
	{'F', '3', 0x73, 0xF3, 2, 8191},
	{'F', '4', 0x74, 0xF4, 2, 8191},
	{'F', '5', 0x75, 0xF5, 2, 8191},
	{'F', '6', 0x76, 0xF6, 2, 8191},
	{'F', '7', 0x77, 0xF7, 2, 8191},
	{'F', '8', 0x78, 0xF8, 2, 8191},
	{'F', '9', 0x79, 0xF9, 2, 8191},
	{'F', 'A', 0x7A, 0xFA, 2, 8191},
	{'F', 'B', 0x7B, 0xFB, 2, 8191},
	{'F', 'C', 0x7C, 0xFC, 2, 8191},
	{'F', 'D', 0x7D, 0xFD, 2, 8191},
	{'F', 'E', 0x7E, 0xFE, 2, 8191},
	{'F', 'F', 0x7F, 0xFF, 2, 8191},
};
const struct comms_data_type4 THERMO_E5ZN_New[] = {
	{'C', '0', 0x40, 0xC0, 2, 8191},
	{'C', '1', 0x41, 0xC1, 2, 8191},
	{'C', '2', 0x42, 0xC2, 2, 8191},
	{'C', '3', 0x43, 0xC3, 2, 8191},
	{'C', '4', 0x44, 0xC4, 2, 8191},
	{'C', '5', 0x45, 0xC5, 2, 8191},
	{'C', '6', 0x46, 0xC6, 2, 8191},
	{'C', '7', 0x47, 0xC7, 2, 8191},
	{'C', '8', 0x48, 0xC8, 2, 8191},
	{'C', '9', 0x49, 0xC9, 2, 8191},
	{'C', 'A', 0x4A, 0xCA, 2, 8191},
	{'C', 'B', 0x4B, 0xCB, 2, 8191},
	{'C', 'C', 0x4C, 0xCC, 2, 8191},
	{'C', 'D', 0x4D, 0xCD, 2, 8191},
	{'C', 'E', 0x4E, 0xCE, 2, 8191},
	{'C', 'F', 0x4F, 0xCF, 2, 8191},
	{'D', '0', 0x50, 0xD0, 2, 8191},
	{'D', '1', 0x51, 0xD1, 2, 8191},
	{'D', '2', 0x52, 0xD2, 2, 8191},
	{'D', '3', 0x53, 0xD3, 2, 8191},
	{'D', '4', 0x54, 0xD4, 2, 8191},
	{'D', '5', 0x55, 0xD5, 2, 8191},
	{'D', '6', 0x56, 0xD6, 2, 8191},
	{'D', '7', 0x57, 0xD7, 2, 8191},
	{'D', '8', 0x58, 0xD8, 2, 8191},
	{'D', '9', 0x59, 0xD9, 2, 8191},
	{'D', 'A', 0x5A, 0xDA, 2, 8191},
	{'D', 'B', 0x5B, 0xDB, 2, 8191},
	{'D', 'C', 0x5C, 0xDC, 2, 8191},
	{'D', 'D', 0x5D, 0xDD, 2, 8191},
	{'D', 'E', 0x5E, 0xDE, 2, 8191},
	{'D', 'F', 0x5F, 0xDF, 2, 8191},
	{'E', '0', 0x60, 0xE0, 2, 8191},
	{'E', '1', 0x61, 0xE1, 2, 8191},
	{'E', '2', 0x62, 0xE2, 2, 8191},
	{'E', '3', 0x63, 0xE3, 2, 8191},
	{'E', '4', 0x64, 0xE4, 2, 8191},
	{'E', '5', 0x65, 0xE5, 2, 8191},
	{'E', '6', 0x66, 0xE6, 2, 8191},
	{'E', '7', 0x67, 0xE7, 2, 8191},
	{'E', '8', 0x68, 0xE8, 2, 8191},
	{'E', '9', 0x69, 0xE9, 2, 8191},
	{'E', 'A', 0x6A, 0xEA, 2, 8191},
	{'E', 'B', 0x6B, 0xEB, 2, 8191},
	{'E', 'C', 0x6C, 0xEC, 2, 8191},
	{'E', 'D', 0x6D, 0xED, 2, 8191},
	{'E', 'E', 0x6E, 0xEE, 2, 8191},
	{'E', 'F', 0x6F, 0xEF, 2, 8191},
	{'F', '0', 0x70, 0xF0, 2, 8191},
	{'F', '1', 0x71, 0xF1, 2, 8191},
	{'F', '2', 0x72, 0xF2, 2, 8191},
	{'F', '3', 0x73, 0xF3, 2, 8191},
	{'F', '4', 0x74, 0xF4, 2, 8191},
	{'F', '5', 0x75, 0xF5, 2, 8191},
	{'F', '6', 0x76, 0xF6, 2, 8191},
	{'F', '7', 0x77, 0xF7, 2, 8191},
	{'F', '8', 0x78, 0xF8, 2, 8191},
	{'F', '9', 0x79, 0xF9, 2, 8191},
	{'F', 'A', 0x7A, 0xFA, 2, 8191},
	{'F', 'B', 0x7B, 0xFB, 2, 8191},
	{'F', 'C', 0x7C, 0xFC, 2, 8191},
	{'F', 'D', 0x7D, 0xFD, 2, 8191},
	{'F', 'E', 0x7E, 0xFE, 2, 8191},
	{'F', 'F', 0x7F, 0xFF, 2, 8191},
};
const struct comms_data_type4 THERMO_E5A_ER_New[] = {
	{'C', '0', 0x40, 0xC0, 2, 8191},
	{'C', '1', 0x41, 0xC1, 2, 8191},
	{'C', '2', 0x42, 0xC2, 2, 8191},
	{'C', '3', 0x43, 0xC3, 2, 8191},
	{'C', '4', 0x44, 0xC4, 2, 8191},
	{'C', '5', 0x45, 0xC5, 2, 8191},
	{'C', '6', 0x46, 0xC6, 2, 8191},
	{'C', '7', 0x47, 0xC7, 2, 8191},
	{'C', '8', 0x48, 0xC8, 2, 8191},
	{'C', '9', 0x49, 0xC9, 2, 8191},
	{'C', 'A', 0x4A, 0xCA, 2, 8191},
	{'C', 'B', 0x4B, 0xCB, 2, 8191},
	{'C', 'C', 0x4C, 0xCC, 2, 8191},
	{'C', 'D', 0x4D, 0xCD, 2, 8191},
	{'C', 'E', 0x4E, 0xCE, 2, 8191},
	{'C', 'F', 0x4F, 0xCF, 2, 8191},
	{'D', '0', 0x50, 0xD0, 2, 8191},
	{'D', '1', 0x51, 0xD1, 2, 8191},
	{'D', '2', 0x52, 0xD2, 2, 8191},
	{'D', '3', 0x53, 0xD3, 2, 8191},
	{'D', '4', 0x54, 0xD4, 2, 8191},
	{'D', '5', 0x55, 0xD5, 2, 8191},
	{'D', '6', 0x56, 0xD6, 2, 8191},
	{'D', '7', 0x57, 0xD7, 2, 8191},
	{'D', '8', 0x58, 0xD8, 2, 8191},
	{'D', '9', 0x59, 0xD9, 2, 8191},
	{'D', 'A', 0x5A, 0xDA, 2, 8191},
	{'D', 'B', 0x5B, 0xDB, 2, 8191},
	{'D', 'C', 0x5C, 0xDC, 2, 8191},
	{'D', 'D', 0x5D, 0xDD, 2, 8191},
	{'D', 'E', 0x5E, 0xDE, 2, 8191},
	{'D', 'F', 0x5F, 0xDF, 2, 8191},
	{'E', '0', 0x60, 0xE0, 2, 8191},
	{'E', '1', 0x61, 0xE1, 2, 8191},
	{'E', '2', 0x62, 0xE2, 2, 8191},
	{'E', '3', 0x63, 0xE3, 2, 8191},
	{'E', '4', 0x64, 0xE4, 2, 8191},
	{'E', '5', 0x65, 0xE5, 2, 8191},
	{'E', '6', 0x66, 0xE6, 2, 8191},
	{'E', '7', 0x67, 0xE7, 2, 8191},
	{'E', '8', 0x68, 0xE8, 2, 8191},
	{'E', '9', 0x69, 0xE9, 2, 8191},
	{'E', 'A', 0x6A, 0xEA, 2, 8191},
	{'E', 'B', 0x6B, 0xEB, 2, 8191},
	{'E', 'C', 0x6C, 0xEC, 2, 8191},
	{'E', 'D', 0x6D, 0xED, 2, 8191},
	{'E', 'E', 0x6E, 0xEE, 2, 8191},
	{'E', 'F', 0x6F, 0xEF, 2, 8191},
	{'F', '0', 0x70, 0xF0, 2, 8191},
	{'F', '1', 0x71, 0xF1, 2, 8191},
	{'F', '2', 0x72, 0xF2, 2, 8191},
	{'F', '3', 0x73, 0xF3, 2, 8191},
	{'F', '4', 0x74, 0xF4, 2, 8191},
	{'F', '5', 0x75, 0xF5, 2, 8191},
	{'F', '6', 0x76, 0xF6, 2, 8191},
	{'F', '7', 0x77, 0xF7, 2, 8191},
	{'F', '8', 0x78, 0xF8, 2, 8191},
	{'F', '9', 0x79, 0xF9, 2, 8191},
	{'F', 'A', 0x7A, 0xFA, 2, 8191},
	{'F', 'B', 0x7B, 0xFB, 2, 8191},
	{'F', 'C', 0x7C, 0xFC, 2, 8191},
	{'F', 'D', 0x7D, 0xFD, 2, 8191},
	{'F', 'E', 0x7E, 0xFE, 2, 8191},
	{'F', 'F', 0x7F, 0xFF, 2, 8191},
};

/////////////////////////////////////////////////////////////////
// 2006.06.19	[NSV660]三菱計算機リンク対応
struct comms_data_type5 {
	char	dev;			// デバイス１
	char	dev2;			// デバイス２
	char	add_type;		// デバイス基数
	short	dev_type;		// ビット/ワードタイプ
	BYTE cBitCode;
	BYTE cWordCode;
};
const struct comms_data_type5 MELSEC_A_C24_TABLE[] = {
	{'X', '\0', HEX , DATA_BIT	, 0x10, 0x90},		// 入力リレー
	{'Y', '\0', HEX , DATA_BIT	, 0x11, 0x91},		// 出力リレー
	{'M', '\0', DEC4, DATA_BIT	, 0x12, 0x92},		// 内部リレー
	{'S', 'M' , DEC4, DATA_BIT	, 0x13, 0x93},		// 特殊内部リレー
	{'L', '\0', DEC4, DATA_BIT	, 0x14, 0x94},		// ラッチリレー
	{'S', '\0', DEC4, DATA_BIT	, 0x15, 0x95},		// ステップリレー
	{'B', '\0', HEX , DATA_BIT	, 0x16, 0x96},		// リンクリレー
	{'F', '\0', DEC4, DATA_BIT	, 0x17, 0x97},		// アナンシエータ
	{'T', 'U' , DEC4, DATA_BIT	, 0x18, 0x98},		// タイマ接点
	{'T', 'C' , DEC4, DATA_BIT	, 0x19, 0x99},		// タイマコイル
	{'C', 'U' , DEC4, DATA_BIT	, 0x1A, 0x9A},		// カウンタ接点
	{'C', 'C' , DEC4, DATA_BIT	, 0x1B, 0x9B},		// カウンタコイル
	{'D', '\0', DEC4, DATA_SHORT, 0x1C, 0x9C},		// データレジスタ
	{'S', 'D' , DEC4, DATA_SHORT, 0x1D, 0x9D},		// 特殊データレジスタ
	{'W', '\0', HEX , DATA_SHORT, 0x1E, 0x9E},		// リンクレジスタ
	{'R', '\0', DEC4, DATA_SHORT, 0x1F, 0x9F},		// ファイルレジスタ
	{'Z', 'R' , DEC4, DATA_SHORT, 0x30, 0xB0},		// 拡張ファイルレジスタ
	{'T', '\0', DEC4, DATA_SHORT, 0x00, 0xA0},		// タイマ
	{'C', '\0', DEC4, DATA_SHORT, 0x00, 0xA1},		// カウンタ
	{0},
};


/////////////////////////////////////////////////////////////////
//2006.10.11 [NSV670]安川MPシリーズ対応
struct comms_data_type6 {
	char	dev[4];			// デバイス名
	char	add_type;		// デバイス基数
	short	dev_type;		// ビット/ワードタイプ
	BYTE	cBitCode;		
	BYTE	cWordCode;
	short	nChannel;	
};


const struct comms_data_type6 YASKAWA_MP_TABLE[] = {
	{"GIB", HEX , DATA_BIT	, 0x31,	 0xB1, 21},		/// GIB
	{"GIW", HEX , DATA_SHORT, 0x32,	 0xB2, 1},		/// GIW
	{"GMB", DEC4, DATA_BIT	, 0x30,	 0xB0, 0},		/// GMB
	{"GMW",	DEC4, DATA_SHORT, 0x02,	 0x82, 6},		/// GMW
	{"IB",	HEX,  DATA_BIT	, 0x1A,	 0x9A, 32},		/// IB
	{"IW",	HEX,  DATA_SHORT, 0x1C,	 0x9C, 34},		/// IW
	{"MB",	DEC4, DATA_BIT	, 0x1B,	 0x9B, 33},		/// MB
	{"MW",	DEC4, DATA_SHORT, 0x1D,	 0x9D, 35},		/// MW
	{0},
};

/////////////////////////////////////////////////////////////////
//2008.04.17 [NSV700]横河FA-M3対応
const struct comms_data_type6 FA_M3_TABLE[] = {
	{"X",	DEC4, DATA_BIT	, 0x14,	 0x94, 60},		/// X
	{"Y",	DEC4, DATA_BIT	, 0x15,	 0x95, 61},		/// Y
	{"I",	DEC4, DATA_BIT	, 0x00,	 0x80, 40},		/// I
	{"E",	DEC4, DATA_BIT	, 0x01,	 0x81, 41},		/// E
	{"M",	DEC4, DATA_BIT	, 0x02,	 0x82, 42},		/// M
	{"L",	DEC4, DATA_BIT	, 0x13,	 0x93, 59},		/// L
//	{"TU",	DEC4, DATA_BIT	, 0x00,	 0x83, 43},		/// TU
	{"TU",	DEC4, DATA_SHORT, 0x03,	 0x83, 43},		/// TU
	{"TP",	DEC4, DATA_SHORT, 0x05,	 0x85, 45},		/// TP
	{"TI",	DEC4, DATA_SHORT, 0x06,	 0x86, 46},		/// TI
	{"TS",	DEC4, DATA_SHORT, 0x07,	 0x87, 47},		/// TS
//	{"CU",	DEC4, DATA_BIT	, 0x00,	 0x84, 44},		/// CU
	{"CU",	DEC4, DATA_SHORT, 0x04,	 0x84, 44},		/// CU
	{"CP",	DEC4, DATA_SHORT, 0x08,	 0x88, 48},		/// CP
	{"CI",	DEC4, DATA_SHORT, 0x09,	 0x89, 49},		/// CI
	{"CS",	DEC4, DATA_SHORT, 0x0A,	 0x8A, 50},		/// CS
	{"D",	DEC4, DATA_SHORT, 0x0B,	 0x8B, 51},		/// D
	{"B",	DEC4, DATA_SHORT, 0x0C,	 0x8C, 52},		/// B
	{"R",	DEC4, DATA_SHORT, 0x0D,	 0x8D, 53},		/// R
	{"Z",	DEC4, DATA_SHORT, 0x0E,	 0x8E, 54},		/// Z
	{"W",	DEC4, DATA_SHORT, 0x12,	 0x92, 58},		/// W
	{0},
};

/////////////////////////////////////////////////////////////////
//2007.08.06 [NSV700] 三菱Qシリーズ対応 
const struct comms_data_type5 MELSEC_Q_MC_TABLE[] = {
	{'X', '\0', HEX , DATA_BIT	, 0x10, 0x90},		// 入力リレー
	{'Y', '\0', HEX , DATA_BIT	, 0x11, 0x91},		// 出力リレー
	{'M', '\0', DEC4, DATA_BIT	, 0x12, 0x92},		// 内部リレー
	{'S', 'M' , DEC4, DATA_BIT	, 0x13, 0x93},		// 特殊内部リレー
	{'L', '\0', DEC4, DATA_BIT	, 0x14, 0x94},		// ラッチリレー
	{'S', '\0', DEC4, DATA_BIT	, 0x15, 0x95},		// ステップリレー
	{'V', '\0', DEC4, DATA_BIT	, 0x22, 0xA2},		// エッジリレー
	{'B', '\0', HEX , DATA_BIT	, 0x16, 0x96},		// リンクリレー
	{'S', 'B',  HEX , DATA_BIT	, 0x26, 0xA6},		// 特殊リンクリレー
	{'F', '\0', DEC4, DATA_BIT	, 0x17, 0x97},		// アナンシエータ
	{'T', 'U' , DEC4, DATA_BIT	, 0x18, 0x98},		// タイマ接点
	{'T', 'C' , DEC4, DATA_BIT	, 0x19, 0x99},		// タイマコイル
	{'C', 'U' , DEC4, DATA_BIT	, 0x1A, 0x9A},		// カウンタ接点
	{'C', 'C' , DEC4, DATA_BIT	, 0x1B, 0x9B},		// カウンタコイル
	{'S', 'U' , DEC4, DATA_BIT	, 0x23, 0xA3},		// 積算タイマ接点
	{'S', 'C' , DEC4, DATA_BIT	, 0x24, 0xA4},		// 積算タイマコイル
	{'D', '\0', DEC4, DATA_SHORT, 0x1C, 0x9C},		// データレジスタ
	{'S', 'D' , DEC4, DATA_SHORT, 0x2C, 0xAC},		// 特殊データレジスタ
	{'W', '\0', HEX , DATA_SHORT, 0x1E, 0x9E},		// リンクレジスタ
	{'S', 'W',	HEX , DATA_SHORT, 0x2E, 0xAE},		// 特殊リンクレジスタ
	{'R', '\0', DEC4, DATA_SHORT, 0x1F, 0x9F},		// ファイルレジスタ
	{'Z', 'R' , DEC4, DATA_SHORT, 0x30, 0xB0},		// 拡張ファイルレジスタ
	{'T', '\0',  DEC4, DATA_SHORT, 0x00, 0xA0},		// タイマ現在値
	{'C', '\0',  DEC4, DATA_SHORT, 0x00, 0xA1},		// カウンタ現在値
	{'S', 'N',  DEC4, DATA_SHORT, 0x00, 0xA5},		// 積算タイマ現在値
	{0},
};
/// DF1の場合のアドレス桁数
#define DF1_ADDR_DIGIT 10

/////////////////////////////////////////////////////////////////
// 2007.09.26 [NSV800] Rockwell DF1
struct comms_data_type7 {
	char	dev;			// デバイス１
	char	dev2;			// デバイス２
	char	dev3;			// デバイス３
	char	dev4;			// デバイス４	
	char	add_type;		// デバイス基数
	short	dev_type;		// ビット/ワードタイプ
	BYTE	cBitCode;		// ビットFINS種別
	BYTE	cWordCode;		// ワードFINS種別
	WORD	ChannelNo;		// デバイス種別番号
};

/////////////////////////////////////////////////////////////////
// 2007.09.26 [NSV800] Rockwell DF1 SLC-MicroLogix
const struct comms_data_type7 DF1_SLC_TABLE[] = {
	{ 'N',	'\0','\0','\0',	DEC4, DATA_SHORT, 0x00, 0x80,	6 },		// 出力(O)
	{ 'W',	'R', '\0','\0', DEC4, DATA_SHORT, 0x31, 0xB1,	25 },		// 入力(I)
	{ 'E',	'M', 'B', '\0', DEC4, DATA_SHORT, 0x2B, 0xAB,	23 },		// ステータス(S)
	{ 'H',	'R', '\0','\0', DEC4, DATA_SHORT, 0x32, 0xB2,	7 },		// ビット(B)
	{ 'E',	'M', '0', '\0', DEC4, DATA_SHORT, 0x10, 0x90,	12 },		// タイマ(T)
	{ 'E',	'M', '1', '\0', DEC4, DATA_SHORT, 0x11, 0x91,	13 },		// カウンタ(C)
	{ 'E',	'M', 'C', '\0', DEC4, DATA_SHORT, 0x2C, 0xAC,	24 },		// コントロール(R)
	{ 'D',	'M', '\0','\0', DEC4, DATA_SHORT, 0x02, 0x82,	10 },		// 整数(N)
	{ 'E',	'M', '\0','\0', DEC4, DATA_SHORT, 0x18, 0x98,	11 },		// 単精度浮動小数点(F)
	{ 'E',	'M', '2', '\0',	DEC4, DATA_SHORT, 0x12, 0x92,	14 },		// 文字列(ST)
	{ 'E',	'M', '3', '\0',	DEC4, DATA_SHORT, 0x13, 0x93,	15 },		// ASCII(A)
	{ 'E',	'M', '5', '\0',	DEC4, DATA_SHORT, 0x15, 0x95,	17 },		// 倍精度整数(L)
	{0},
};

/////////////////////////////////////////////////////////////////
//2007.09.26 [NSV800] Rockwell DF1 PLC5
const struct comms_data_type7 DF1_PLC5_TABLE[] = {
	{ 'N',	'\0','\0', '\0',OCT, DATA_SHORT, 0x00, 0x80,	6 },		// 出力(O)
	{ 'W',	'R', '\0', '\0',OCT, DATA_SHORT, 0x31, 0xB1,	25 },		// 入力(I)
	{ 'E',	'M', 'B',  '\0',DEC4, DATA_SHORT, 0x2B, 0xAB,	23 },		// ステータス(S)
	{ 'H',	'R', '\0', '\0',DEC4, DATA_SHORT, 0x32, 0xB2,	7 },		// ビット(B)
	{ 'E',	'M', '0' , '\0',DEC4, DATA_SHORT, 0x10, 0x90,	12 },		// タイマ(T)
	{ 'E',	'M', '1',  '\0',DEC4, DATA_SHORT, 0x11, 0x91,	13 },		// カウンタ(C)
	{ 'E',	'M', 'C',  '\0',DEC4, DATA_SHORT, 0x2C, 0xAC,	24 },		// コントロール(R)
	{ 'D',	'M', '\0', '\0',DEC4, DATA_SHORT, 0x02, 0x82,	10 },		// 整数(N)
	{ 'E',	'M', '\0', '\0',DEC4, DATA_SHORT, 0x18, 0x98,	11 },		// 単精度浮動小数点(F)
	{ 'E',	'M', '2',  '\0',DEC4, DATA_SHORT, 0x12, 0x92,	14 },		// 文字列(ST)
	{ 'E',	'M', '3',  '\0',DEC4, DATA_SHORT, 0x13, 0x93,	15 },		// ASCII(A)
	{ 'E',	'M', '4',  '\0',DEC4, DATA_SHORT, 0x14, 0x94,	16 },		// BCD(D)
	{0},
};

/////////////////////////////////////////////////////////////////
//2007.09.26 [NSV800] Rockwell DF1 ControlLogix/CompactLogix
const struct comms_data_type7 DF1_CTRL_COMPACT_TABLE[] = {
	{ 'H',	'R', '\0', '\0', DEC4, DATA_SHORT, 0x32, 0xB2,	7 },		// ブール(BL)
	{ 'D',	'M', '\0', '\0', DEC4, DATA_SHORT, 0x02, 0x82,	10 },		// 整数(INT)
	{ 'E',	'M', '\0', '\0', DEC4, DATA_SHORT, 0x18, 0x98,	11 },		// 単精度浮動小数点(RE)
	{ 'E',	'M', '5',  '\0', DEC4, DATA_SHORT, 0x15, 0x95,	17 },		// 倍精度整数(DIN)
	{ 'E',	'M', '6',  '\0', DEC4, DATA_SHORT, 0x16, 0x96,	18 },		// 整数(SIN)
	{0},
};


#endif //___DECODE_H_
                   
