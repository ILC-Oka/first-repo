
/** @file	host.h        ver 1.0 
	@brief	HOST登録用ヘッダ定義
	
*/
#ifndef ___HOST_H___
#define ___HOST_H___

#define MAX_COLUMN 			5
#define MAX_HOST_NAME 		16
#define MAX_HOST 			100
#define NSJ_HOST_ID			254

#define NETWORK_MIN 		1    /* 2001.5.17 0→1   */
#define NETWORK_MAX 		127  /* 2001.5.17 255→127 */
#define NODE_MIN 			1
#define NODE_MAX 			126  /* 2001.5.17 62→126  */

#define HOST_FILE_ID		0x19990913	/* ファイルID						*/
#define HOST_FILE_VERSION	0x0100		/* ファイルバージョン				*/

#ifdef _LINUX

#define ERR_STN				255			/*  ｴﾗｰ時の局番						*/
#define ERR_NET_ADDR		255			/*  FGW ERROR のNET番号				*/
#define ERR_NODE_ADDR		255			/*									*/
#define ERR_UNIT_ADDR		255			/*  								*/

#define FINS_SEND_ERR1		0x100		/* Fins_sendData関数ﾒｲﾝﾚｽﾎﾟﾝｽｴﾗｰｺｰﾄﾞ*/
#define FINS_SEND_RESP_ERR	0x100		/* Fins_sendData関数ﾚｽﾎﾟﾝｽ異常		*/
#define FINS_SEND_ERR		0x200		/* Fins_sendData関数異常			*/
#define UNKNOWN_HOST_ERR	0x300		/* 無効なホストアドレス異常			*/

#define HOST_PROJ_NAME		"omron"
#define SUBPROJPATH 		"%s/%s.hst"
#define HOST_PROJ_FNAME		"omron.hst"
#define HOST_NSJ_DEFNAME	"/fr0/run/omron.hst"



///2006.10.12 [NSV670]PLCのエンディアンをHosttable.iniから取得 GethostAllDataにて使用
const char INI_KEY_ENDIAN[] = {"Endian"};			///< PLCのエンディアン種別


#else /*_LINUX */
#define SUBPROJPATH 	TEXT("%s%s%s.hst")

#endif /*_LINUX */

enum HOSTTYPE{C200H,C200HS};
#ifdef _LINUX
enum CHANNELTYPE {
	DEV_RELAY, DEV_HRELAY, DEV_ARELAY, DEV_LRELAY, DEV_TIM, DEV_CNT, DEV_DM,
	DEV_EM, DEV_EM0,DEV_EM1,DEV_EM2,DEV_EM3,DEV_EM4,DEV_EM5,DEV_EM6,DEV_EM7,
	DEV_EM8,DEV_EM9,DEV_EMA,DEV_EMB,DEV_EMC, 
	DEV_WR, DEV_TK, DEV_TU, DEV_CU, DEV_LM,
	// for MITSUBISHI
	MDEV_M = 30, MDEV_L, MDEV_X, MDEV_Y, MDEV_B, MDEV_D, MDEV_W, MDEV_T, MDEV_C,	/*A*/
};
enum PTMEMORYTYPE {
	DEV_B, DEV_W, DEV_SB, DEV_SW, DEV_TR, DEV_HB, DEV_HW, DEV_GB, DEV_GW,
};
#else // _LINUX
enum CHANNEKTYPE{RELAY,HRELAY,ARELAY,LRELAY,TIM,CNT,DM};
enum PTMEMORYTYPE{$B,$W,$SB,$SW,$TR,$HB,$HW,$GB,$GW};
#endif // _LINUX

/// CIOの場合のFINS種別変更アドレスオフセット(CIO 2556.00-6143.15)
const int CIO_FINS_CHANGE_OFFSET = 2556;

/////////////////////////////////////////////////////////////////////////////////
///PLCの種類(HOST構造体のwTargetに対応)
/////////////////////////////////////////////////////////////////////////////////
#define PLC_TYPE_SERIAL	0	///< シリアル			*A*
#define PLC_TYPE_NONE	1	///< 予約				*A*
#define PLC_TYPE_CV		2	///< オムロンCVシリーズ	*A*
#define PLC_TYPE_CS1	3	///< オムロンCS1シリーズ*A*
#define PLC_TYPE_MIA	4	///< 三菱Aシリーズ		*A*
#define PLC_TYPE_MIQ	5	///< 三菱Qシリーズ		*A*
#define PLC_TYPE_E5ZN	50	///< 温調E5ZN			*B*
#define PLC_TYPE_E5xN	51	///< 温調E5□N			*B*
#define PLC_TYPE_E5xR	52	///< 温調E5□R			*B*
// 2006.02.17	[NSV660]マルチベンダ(Siemens)対応
// BYTEアドレスの連続指定対応	
#define PLC_TYPE_SS7		11	///< シーメンス						*NSV660*
#define PLC_TYPE_MIFX		12	///< 三菱FXシリーズ					*NSV660*

// 2006.06.19	[NSV660]三菱計算機リンク対応
#define PLC_TYPE_MIC24		13	///< 三菱Aシリーズ					*NSV660*

// 2006.03.24	[NSV660]新温調ユニット対応
#define PLC_TYPE_EJ1		14	///< 温調EJ1						*NSV660*
#define PLC_TYPE_E5CN		15	///< 温調E5CN						*NSV660*
#define PLC_TYPE_E5ZN_New	16	///< 温調E5ZNNew					*NSV660*
#define PLC_TYPE_E5xR_New	17	///< 温調E5xRNew					*NSV660*

// 2006.08.24	[NSV670]YASKAWA MemobusRTU対応
#define PLC_TYPE_RTU		19	///< Memobus RTU					*NSV670*

// 2006.12.05	[NSV670]YASKAWA MemobusRTU対応(MP9xxシリーズ)
#define PLC_TYPE_RTU_MP		20	///< Memobus RTU（MP9xxシリーズ）	*NSV670*

// 2007.01.05 [NSV670]OMRON Trajexia対応
#define PLC_TYPE_TRAJEXIA	21	///< OMRON Trajexia	 				*NSV670*

// 2007.06.20 [NSV700]XtraDrive対応
#define PLC_TYPE_XTRADRIVE	22			///< XtraDrive				*NSV700*

// 2007.09.26 [NSV800] RockWell DF1対応 
#define PLC_TYPE_DF1_SLC			23	///< DF1 SLC				*NSV800*
#define PLC_TYPE_DF1_PLC5			24	///< DF1 PLC5				*NSV800*
#define PLC_TYPE_DF1_CTRL_COMPACT	25	///< DF1 CTRL-COMPACT		*NSV800*

// 2007.06.20 [NSV700D]三菱Qシリーズ（MCプロトコル）対応
#define PLC_TYPE_MIQ_MC			26			///< 三菱Q,QnA			*NSV700D*


#define PLC_TYPE_NE1S			28		///< NE1S(CIP機種)
#define PLC_TYPE_ROBOT_NX		29		///< ロボット 形式NX（CIP機種）
#define PLC_TYPE_CIP_GENERAL	30		///< CIP汎用デバイス(CIP機種)
#define PLC_TYPE_CJ2            31      ///< CJ2
#define PLC_TYPE_MODBUS_MODICON		32	///< Modbus機器（Modiconアドレス）
#define PLC_TYPE_MODBUS_IEC61131	33	///< Modbus機器（IEC61131）

// 2008.04.17 [NSV700]横河FA-M3対応
#define PLC_TYPE_FA_M3			34		///< 横河FA-M3機器

// 2009.10.19 [NSV840]NEX_NJ対応
#define PLC_TYPE_NJ				35      ///< NEX_NJ

// 2010.07.22 [NSV850]NEX_NJ CLK対応
#define PLC_TYPE_NJ_CLK			36      ///< NEX_NJ CLK

/// DF1 ワード番号の最大番号
#define DF1_MAX_WORD_NUM	3
/// DF1ビット位置/16の取りうる値の最大値
#define DF1_MAX_BIT_POS		2
// 拡張ファイルレジスタのStart,End
#define EX_REGISTER_START	64
#define EX_REGISTER_END		128


//[NSV840]NEX-NJ対応 エラーダイアログにタグ名を表示させる
//VM情報かFINSフォーマットアドレス情報かを判別するためのID
#define TAG_AREA_ID		0xFF

//[NSV840]NEX-NJ対応 送受信データのサイズ比較用エラーコード
//CPROCがAdditionalにセットして返す値
#define DATA_BYTE_SIZE_ERRID		0x80

/////////////////////////////////////////////////////////////////////////////////
// PLC機種判定用マクロ
/////////////////////////////////////////////////////////////////////////////////

/// OMRON PLC判定マクロ
// 2008.02.15 [NSV800] CJ2追加
// 2009.12.07 [NSV840] NEX_NJ追加
// 2010.07.22 [NSV840] NEX_NJ_CLK追加
#define ISOMRON( wTarget )		( wTarget == PLC_TYPE_SERIAL || wTarget == PLC_TYPE_CV || wTarget == PLC_TYPE_CS1 || wTarget == PLC_TYPE_TRAJEXIA || wTarget == PLC_TYPE_CJ2 || wTarget == PLC_TYPE_NJ || wTarget == PLC_TYPE_NJ_CLK)
/// 三菱シリーズ判定マクロ
#define ISMELSEC( wTarget )		( wTarget == PLC_TYPE_MIA || wTarget == PLC_TYPE_MIQ || wTarget == PLC_TYPE_MIFX )
/// 温調判定マクロ
#define ISTHERMO( Target )		( wTarget == PLC_TYPE_E5ZN || wTarget == PLC_TYPE_E5xN || wTarget == PLC_TYPE_E5xR )
/// Siemens判定マクロ
#define ISSIEMENS( wTarget )	( wTarget == PLC_TYPE_SS7 )	// 2006.02.07 [NSV660]
/// 新温調判定マクロ
#define ISCWAY( wTarget )		( wTarget == PLC_TYPE_EJ1 || wTarget == PLC_TYPE_E5CN || wTarget == PLC_TYPE_E5ZN_New || wTarget == PLC_TYPE_E5xR_New )
/// Modbus機器判定マクロ
#define ISMODBUS( wTarget )		( wTarget == PLC_TYPE_MODBUS_MODICON || wTarget == PLC_TYPE_MODBUS_IEC61131 )
/// 2008.04.17 [NSV700] 横河FA-M3機器判定マクロ
#define ISFA_M3( wTarget )		( wTarget == PLC_TYPE_FA_M3 )
/// 三菱シリーズで拡張ファイルレジスタのある機種判別マクロ
#define IS_MEL_EX_REGISTER( wTarget ) ( wTarget == PLC_TYPE_MIQ_MC || wTarget == PLC_TYPE_MIC24 )

////////////////////////
/// DF1 PLC判定マクロ
#define ISDF1( wTarget )		( wTarget == PLC_TYPE_DF1_SLC || wTarget == PLC_TYPE_DF1_PLC5 || wTarget == PLC_TYPE_DF1_CTRL_COMPACT )
/// DF1 特殊アドレスフォーマットかどうかを判定するマクロ
#define IS_DF1_SPECIAL_ADDRESS( nDev )	( nDev == 7 || nDev == 12 || nDev == 13 || nDev == 24 || nDev == 11 || nDev == 14 || nDev == 18 || nDev ==17 )
/// DF1 ワード番号の有無
#define IS_DF1_WORD_NUM( nDev )	( nDev == 12 || nDev == 13 || nDev == 24 || nDev == 14 )
/// DF1 インデックスの特殊なアドレス(T,C,R)
#define IS_DF1_INDEX_SP_ADDR( nDev )	( nDev == 12 || nDev == 13 || nDev == 24 )
/// DF1 2ワードアドレスでビット指定のできるデバイス(L,BL,DIN)判別用 inline関数
inline bool IS_DF1_DWORD_BIT( unsigned short nDev, WORD wTarget )
{
	if( ISDF1( wTarget ) ){
		// ControlLogix/CompactLogixのBL,DINかMicroLogixのLか同かを判定する。
		if( ( nDev == 7 && wTarget == PLC_TYPE_DF1_CTRL_COMPACT ) ||
		  ( nDev == 17 && ( wTarget == PLC_TYPE_DF1_CTRL_COMPACT ||  wTarget == PLC_TYPE_DF1_SLC ) ) ){
			return true;
		}else{
			return false;
		}
	}else{
		return false;
	}
}

////////////////////////
/// OMRONPLCとマルチバイト文字列の格納が逆かどうかの判定マクロ
#define IS_CPU_LITTLE_END( wTarget ) ( wTarget == PLC_TYPE_MIFX || wTarget == PLC_TYPE_MIC24 || wTarget == PLC_TYPE_RTU_MP || wTarget == PLC_TYPE_MIQ_MC )
/// CPUがビッグエンディアンかどうかの判定マクロ
#define IS_CPU_BIG_END( wTarget ) ( wTarget == PLC_TYPE_SS7 )
/// 拡張Finsコマンド使用機種
//#define IS_EXT_REQUEST_TARGET( wTarget ) ( ISCWAY( wTarget ) || ISSIEMENS( wTarget ) || ISDF1( wTarget ) || wTarget == PLC_TYPE_MIC24 || wTarget == PLC_TYPE_MIQ_MC )
/*2008.5.22*/
#define IS_EXT_REQUEST_TARGET( wTarget ) ( ISCWAY( wTarget ) || ISSIEMENS( wTarget ) || ISDF1( wTarget ) || wTarget == PLC_TYPE_MIC24 || wTarget == PLC_TYPE_MIQ_MC ) || ISFA_M3( wTarget )
/// Modbus機器ビットアドレス
#define IS_MODBUS_BIT_ADDRESS( nDev ) ( nDev == 0 || nDev == 21 )
/// 通信用アドレスがCIOタイプのデバイス番号
#define IS_COMM_TYPE_CIO( FinsWordKind ) ( FinsWordKind == 0x80 || FinsWordKind == 0xB0 )

////////////////////////////////////////////////////////////////////////
// 構造体定義
////////////////////////////////////////////////////////////////////////

#pragma pack(2)
///////////////////////////////////////
///ホスト情報ヘッダ構造体
typedef struct _HOST_FILE_HEADER{
	DWORD dwFileID;
	WORD  wFileVersion;
	WORD  wTotalHost;
}HOST_FILE_HEADER;


///////////////////////////////////////
///ホスト情報構造体
typedef struct _HOST{
	WORD wHostID;
#ifdef _UNICODE
	TCHAR szHostName[MAX_HOST_NAME+1];
#else // _UNICODE
	TCHAR szHostName[(MAX_HOST_NAME+1)*2];
#endif // _UNICODE
	WORD wNetwork;					///< ネットワークID
	WORD wNode;						///< ノード
	WORD wTarget;					///< ホスト種別
	TCHAR temp;  // [NSV3 Porting]: Padding of 2 bytes to make sizeof(MSG_HOST_INFO)=4824
	_HOST *hNextHost;
}HOST,*PHOST;

///////////////////////////////////////
///RUN用ホスト情報構造体
typedef struct _HOST_RUN{
	WORD wHostID;
#ifdef _UNICODE
	TCHAR szHostName[MAX_HOST_NAME+1];
#else // _UNICODE
	TCHAR szHostName[(MAX_HOST_NAME+1)*2];
#endif // _UNICODE
	WORD wNetwork;					///< ネットワークID
	WORD wNode;						///< ノード
	WORD wTarget;					///< ホスト種別
	_HOST *hNextHost;

	WORD wEndian;					///< 2006.10.12 [NSV800]エンディアン種別
									/// (0:設定なし 1:上位バイトが前の文字 2:下位バイトが前の文字)
	WORD wDwordEndian;				///< 2008.01.21 [NSV800]ダブルワードデータのエンディアン種別
									/// (0:設定なし 1:上位ワード→下位ワード 2:下位ワード→上位ワード)
	WORD Max0101CmdNum;				///< 0101コマンドの最大送信パケットチャネル数
	char IPAddress[32];				///< IPアドレス
}HOST_RUN,*PHOST_RUN;

////////////////////////////////////////////////////////////
/// OMRON用デバイス構造体
typedef struct _OMRON_DEVICE{
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short bIndex:1;        //  1:INDEX指定あり          (*1)
	unsigned short nSpare1:1;		//  1:局番指定あり
	unsigned short nCmNo:4;         //  CM NO.(0:CM1 ～ 15:CM16) (*1)
	unsigned short nDev:8;			//	デバイス種類
	unsigned short bBit:1;          // 1:Wordﾃﾞﾊﾞｲｽのﾋﾞｯﾄ指定あり
	unsigned short nSpare2:1;       //  (未使用)
	unsigned short nIndexNo :8;		//	INDEX番号(0～9)          (*1)
	unsigned short nBitPos :6;		//	ﾋﾞｯﾄ位置(0～31)
	unsigned short nSpare3:2;           //  (未使用)
#else /* SH系 (上位から)*/
	unsigned short nSpare2:1;       //  (未使用)
	unsigned short bBit:1;          // 1:Wordﾃﾞﾊﾞｲｽのﾋﾞｯﾄ指定あり
	unsigned short nDev:8;			//	デバイス種類
	unsigned short nCmNo:4;         //  CM NO.(0:CM1 ～ 15:CM16) (*1)
	unsigned short nSpare1:1;		//  1:局番指定あり
	unsigned short bIndex:1;        //  1:INDEX指定あり          (*1)
	unsigned short nSpare3:2;           //  (未使用)
	unsigned short nBitPos :6;		//	ﾋﾞｯﾄ位置(0～31)
	unsigned short nIndexNo :8;		//	INDEX番号(0～9)          (*1)
#endif /* CPU_BIGEND */
	WORD wHostID;					//	ﾎｽﾄID(0:PT内部)
	long lAddress;                  //  アドレス
}OMRON_DEVICE,*POMRON_DEVICE;

/// SIEMENS用デバイス構造体
typedef struct _SIEMENS_DEVICE{
#ifndef CPU_BIGEND /* Intel系 (下位から)*/	
	unsigned short bIndex:1;        //  1:INDEX指定あり          (*1)
	unsigned short nDev:13;			//	デバイス種類
	unsigned short bBit:1;          // 1:Wordﾃﾞﾊﾞｲｽのﾋﾞｯﾄ指定あり
	unsigned short nSpare2:1;       //  (未使用)
	
	unsigned short nIndexNo :8;		//	INDEX番号(0～9)          (*1)
	unsigned short nBitPos :6;		//	ﾋﾞｯﾄ位置(0～31)
	unsigned short nSpare3:2;           //  (未使用)
#else
	unsigned short nSpare2:1;       //  (未使用)
	unsigned short bBit:1;          // 1:Wordﾃﾞﾊﾞｲｽのﾋﾞｯﾄ指定あり	
	unsigned short nDev:13;			//	デバイス種類
	unsigned short bIndex:1;        //  1:INDEX指定あり          (*1)
	
	unsigned short nSpare3:2;           //  (未使用)
	unsigned short nBitPos :6;		//	ﾋﾞｯﾄ位置(0～31)
	unsigned short nIndexNo :8;		//	INDEX番号(0～9)          (*1)
#endif
	
	WORD wHostID;					//	ﾎｽﾄID(0:PT内部)
	long lAddress;                  //  アドレス
}SIEMENS_DEVICE,*PSIEMENS_DEVICE;


////////////////////////////////////////////////////////////
/// DF1用デバイス構造体
typedef struct _DF1_DEVICE{
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short bIndex:1;        //  1:INDEX指定あり          (*1)
	unsigned short nSpare1:1;		//  1:局番指定あり
	unsigned short nCmNo:4;         //  CM NO.(0:CM1 ～ 15:CM16) (*1)
	unsigned short nDev:8;			//	デバイス種類
	unsigned short bBit:1;          // 1:Wordﾃﾞﾊﾞｲｽのﾋﾞｯﾄ指定あり
	unsigned short nSpare2:1;       //  (未使用)
	unsigned short nIndexNo :8;		//	INDEX番号(0～9)          (*1)
	unsigned short nBitPos :6;		//	ﾋﾞｯﾄ位置(0～31)
	unsigned short nSpare3:2;           //  (未使用)
#else /* SH系 (上位から)*/
	unsigned short nSpare2:1;       //  (未使用)
	unsigned short bBit:1;          // 1:Wordﾃﾞﾊﾞｲｽのﾋﾞｯﾄ指定あり
	unsigned short nDev:8;			//	デバイス種類
	unsigned short nCmNo:4;         //  CM NO.(0:CM1 ～ 15:CM16) (*1)
	unsigned short nSpare1:1;		//  1:局番指定あり
	unsigned short bIndex:1;        //  1:INDEX指定あり          (*1)
	unsigned short nSpare3:2;           //  (未使用)
	unsigned short nBitPos :6;		//	ﾋﾞｯﾄ位置(0～31)
	unsigned short nIndexNo :8;		//	INDEX番号(0～9)          (*1)
#endif /* CPU_BIGEND */
	
	WORD	wHostID;				//	ﾎｽﾄID(0:PT内部)
	WORD	dummy;					//	OMRON_DEVICEはここに1ワード空きがある。
	
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nElement:16;		//  エレメント番号
	unsigned short	xxx:4;				//  予約
	unsigned short	nFileNumber:10;		//  ファイル番号（またはスロット番号）
	unsigned short	xxxx:2;				//  予約
#else /* SH系 (上位から)*/
	unsigned short	xxxx:2;				//  予約
	unsigned short	nFileNumber:10;		//  ファイル番号（またはスロット番号）
	unsigned short	xxx:4;				//  予約0
	unsigned short	nElement:16;		//  エレメント番号
#endif /* CPU_BIGEND */
	
}DF1_DEVICE,*PDF1_DEVICE;

/////////////////////////////////////////////////
/// DF1アドレス用構造体（lAddressを分解するため）
typedef struct _DF1_ADDRESS{
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	ULONG	nElement:16;			//  エレメント番号
	ULONG	xxx:4;					//  予約
	ULONG	nFileNumber:10;			//  ファイル番号（またはスロット番号）
	ULONG	xxxx:2;					//  予約
#else /* SH系 (上位から)*/
	ULONG	xxxx:2;					//  予約
	ULONG	nFileNumber:10;			//  ファイル番号（またはスロット番号）
	ULONG	xxx:4;					//  予約0
	ULONG	nElement:16;			//  エレメント番号
#endif /* CPU_BIGEND */
}DF1_ADDRESS, *PDF1_ADDRESS;

// [2008/1/21][CJ2対応EIP対応][植田]
typedef struct _TAG_DEVICE{
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	WORD	lListNo2:6;     //	(予約)順番号         16～21bit :使用していない
	WORD 	nDev:8;			//	デバイス種類
	WORD 	bReserve1:2;	//	予備
	WORD	lListNo1;		//	順番号（配列要素番号）0～15bit
	WORD	wHostID:8;		// ホストＩＤ　
	WORD	nBitPos:7;		//  (予約)ﾋﾞｯﾄ位置(0～31)
	WORD	bBit:1;         // 1:Wordﾃﾞﾊﾞｲｽのﾋﾞｯﾄ指定あり
#else /* SH系 (上位から)*/
	WORD	bReserve1:2;	//	予備
	WORD	nDev:8;			//	デバイス種類
	WORD	lListNo2:6;     //  (予約)順番号         16～21bit :使用していない
	WORD	lListNo1;		//	順番号（配列要素番号）0～15bit
	WORD	bBit:1;         // 1:Wordﾃﾞﾊﾞｲｽのﾋﾞｯﾄ指定あり
	WORD	nBitPos:7;		//  (予約)ﾋﾞｯﾄ位置(0～31)
	WORD	wHostID:8;		// ホストＩＤ　
#endif /* CPU_BIGEND */
	DWORD 	dwKey;          // タグのキー
}TAG_DEVICE,*PTAG_DEVICE;

/// iniファイルのデータとそのデータ番号との対応用構造体
typedef struct _INI_DATA_TABLE{
	char szIniData[256];		///< iniファイルのキーなどの文字列値
	WORD nData;					///< 対応する番号
}INI_DATA_TABLE, *PINI_DATA_TABLE;

#pragma pack()

////////////////////////////////////////////////////////////////////////
// テーブル・列挙型定義
////////////////////////////////////////////////////////////////////////
/// ダブルワードエンディアンのインデックス
typedef enum {
	DWORD_END_INDEX_NON = 0,
	DWORD_END_INDEX_HL,
	DWORD_END_INDEX_LH,
} DWORD_END_INDEX;
/// マルチバイト文字列のエンディアンのインデックス
typedef enum {
	MBCHAR_END_INDEX_NON = 0,
	MBCHAR_END_INDEX_ORDER_FH,
	MBCHAR_END_INDEX_ORDER_LH,
} MBCHAR_END_INDEX;

// HostTable.iniの取得値とHOST構造体に格納する値のテーブル
/// ダブルワードのエンディアン
const INI_DATA_TABLE DwordEndTable[] = {
	{ "HL", DWORD_END_INDEX_HL },
	{ "LH", DWORD_END_INDEX_LH },
};
/// マルチバイト文字列のエンディアン
const INI_DATA_TABLE MbCharEndTable[] = {
	{ "FormerCharHigher", MBCHAR_END_INDEX_ORDER_FH },
	{ "LatterCharHigher", MBCHAR_END_INDEX_ORDER_LH },
};

////////////////////////////////////////////////////////////////////////
/// 関数定義
////////////////////////////////////////////////////////////////////////

extern BOOL ExtGetHostName( WORD wHostID, HOST *hData );
extern WORD ExtGetTotalHost( VOID );
extern BOOL ExtGetHostData( WORD wHostNo, HOST *hData );

/* [NSV672] ﾎｽﾄ情報更新処理で追加 */
extern BOOL ExtSetHostName( HOST *hData );

/// ホストIDからホスト情報を取得する関数
BOOL GetHostFromHostID( WORD wHostID, HOST *hData );
/// ネットワークアドレスからホストIDを取得する関数
short NetAddr2HostID( short sSNA, short sSA1, short sSA2 );
/// RUN用のホスト情報を取得する関数
BOOL PNLLDGetHostRunData( WORD wHostID, HOST_RUN *hData );
/// プロジェクトに登録されているホストの総数を取得する関数
WORD PNLLDGetHostTotalNum();
/// NEXホストが登録されているか確認する関数
BOOL PNLLDCheckNexHost( void );
/// 指定ホストIDがNEXホストかどうか確認する関数
BOOL PNLLDIsNexHost( WORD wHostID );
/// プロジェクトに登録されているホストの情報を登録のindexで取得する関数
BOOL PNLLDGetHostRunDataByIndex( WORD wHostIndex, HOST_RUN *hData );


#endif //___HOST_H___
