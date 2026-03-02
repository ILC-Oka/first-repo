/** @file
	@brief RUN-CProc共通定数定義
*/

#ifndef  ___NS_CONST_H___
#define  ___NS_CONST_H___

namespace nsconst {
	/// アロケートメモリ開放用マクロ
//	#define MEM_FREE( p ) if( p ){ free( p ); p = NULL;}

	const int MAX_PROTCOL_KIND = 4;  ///< プロトコルの種類(NSPT/NSPLC/CWAY/EXPLICIT)
	const int MAX_PORT_KIND = 4;     ///< ポートの種類数
///@todo Step2暫定処理 URL対応まで
#ifndef MAX_HOST_NUM
	const int MAX_HOST_NUM = 255;    ///< 接続ホスト数の最大
#endif
	const int MAX_MONITOROBJ_NUM = MAX_HOST_NUM * 2 + 2 + 2;///< モニターリクエストオブジェクトの数(通常接続ホスト * (0101 + 0104) 0111(SeriarA/B) + SB/SW)
	const int RECEIVE_BUF_SIZE = 3076;  ///< 受信バッファサイズ
	const int READ_WRITE_KIND_NUM = 3;	///< READ/WRITEタイプ種別数
	const int NSJ_CONTROLLER_ID = 254;	///< NSJのホストID

	/// 読み出し、書き込み種別
	enum READ_WRITE_KIND {
		AREA_READ,      ///< 読み出し（ビット/チャネル共通）
		CHANNEL_WRITE,  ///< チャネル書き込み
		BIT_WRITE,      ///< ビット書き込み
	};

	///書き込み種別
	enum WRITE_KIND {
		CHN_CHANNELWRITE, ///< チャネル書き込み(0102)
		BIT_BITWRITE,     ///< ビット書き込み(2301)
		BIT_CHANNELWRITE, ///< ビット書き込み(0102)
		SB_WRITE,         ///< $SB書き込み指定
		SW_WRITE,         ///< $SW書き込み指定
	};

	///SB/SWのホストID
	enum SBSW_HOST_ID{
		SB_HOST_ID = 500,  ///< モニタ登録先に$SBが指定された場合のホストID
		SW_HOST_ID = 501,  ///< モニタ登録先に$SWが指定された場合のホストID
	};
}

namespace protocolstate{
	/// リクエストオブジェクト（CNSRequest）の状態
	enum PROTOCOL_OBJ_STATE {
		NO_USING,  ///<0 未使用
		MONITOR,   ///<1 通常モニター
		USUAL,     ///<2 常時モニター
		PRIOR,     ///<3 優先処理（書き込み、マクロ）
		STOP,      ///<4 (常時モニタ)停止
		TRASH,     ///<5 不要になったオブジェクト
		STANDBY,   ///<6 スタンバイ
	};
}

namespace configdata{

	/// FINSコマンドの種類
	typedef enum {
		NO_SET = -1,
		FINS_0101 = 0,			//0
		FINS_0104,				//1
		FINS_0111,				//2
		FINS_0102,				//3
		FINS_0102_BIT,			//4
		FINS_2301,				//5
		SHARED_MEM_READ,		//6
		SHARED_MEM_WRITE,		//7
		FINS_0111_0101,			//8

		// 2006.02.27	[NSV660]マルチベンダ(シーメンス)対応
		// コマンド種別をシーメンスは完全に別物にする
		FINS_SIEMENS_0101,		//9
		FINS_SIEMENS_0102,		//10
		FINS_SIEMENS_0102_BIT,	//11
		FINS_SIEMENS_2301,		//12

		// 2006.03.24	[NSV660]新温調ユニット(EJ1/E5CN)対応
		FINS_EX0101,			//13
		FINS_EX0104,			//14
		FINS_EX0111,			//15
		FINS_EX0102,			//16
		FINS_EX0102_BIT,		//17
		FINS_EX2301,			//18
		FINS_EX0111_0101,		//19
		FINS_EX_DWORD_0102_BIT, //20：2ワードデバイスのビット書き込み用クラス
		FINS_0102_BIT_SET,		//21:0101を使用しないビット書き込み
		// 2008.04.17	[NSV700]横河FA-M3対応
	    FINS_SIEMENS_0104, 		//22
		// 2009.07.31	[NSV821C]Modbusビット読み込み対応 kajikawa
	    FINS_0101_BIT,	 		//23

		// 2007.12.13	[NSV800]CJ2/EIP対応
		CIP_GETADDRESSMULTIPLE = 63,			//63
		CIP_SETADDRESS,							//64
		CIP_SETADDRESS_BIT,						//65
		CIP_SETADDRESS_BITRMW,					//66(読出し書き込む)
		CIP_GET_VARIABLE_ADDRESS_LIST,			//67
		CIP_FINS_CAPSULE,						//68
		CIP_IDENTITY_NORMAL,					//69
		CIP_IDENTITY_PRIOR,						//70

		// 2009.12.01	[NSV840]NEX-NJ対応 kajikawa
		CIP_GET_VARIABLE_ACCESS_KEY_LIST,		//71
		CIP_GETACCESSKEYMULTIPLE,				//72
		CIP_SETACCESSKEYMULTIPLE,				//73
		CIP_SETACCESSKEYMULTIPLE_BIT,			//74

	// 2008.02.18 [NSV800] READ_MACRO_TYPEはCPROC_CMD_FORMAT_KINDと同じ位置付け
		READ_MACRO_0101 = 200
	,	READ_MACRO_SBSW = 201
	,	READ_MACRO_0104 = 202

	// 2006.02.27	[NSV660]マルチベンダ(Siemens)対応
	,	READ_MACRO_SIEMENS_0101 = 203
	,	READ_MACRO_SIEMENS_0104 = 204

	// 2006.03.24	[NSV660]新温調ユニット(EJ1/E5CN)対応
	,	READ_MACRO_EX_0101 = 205
	,	READ_MACRO_EX_0104 = 206

	// 2007.08.27	[NSV800]CIP対応
	,	READ_MACRO_CJ2EIP = 207
		
	,	FINS_FREE_FORMAT  = 208

	// 2009.07.31	[NSV821C]Modbusビット読み込み対応 kajikawa
	,	READ_MACRO_0101_BIT = 209

	// 2010.01.28	[NSV840]NEX-NJ対応 kajikawa
	,	READ_MACRO_NEX_NJ = 210

		/// FINSコマンドフォーマット数
	,	CPROC_CMD_FORMAT_KINDNUM		//(現在は未使用の項目)
	}CPROC_CMD_FORMAT_KIND;

	/// リクエストのコマンドタイプ
	typedef enum {
		READ_REQUEST = 0, //0：読出し
		USUAL_READ_REQUEST, //1：常時読み出し
		PRIOR_READ_REQUEST, //2：優先読み出し
		WRITE_REQUEST, //3：書込み
		OTHER, //上記以外
	}CMD_TYPE;

	/// リクエストのデータタイプ
	typedef enum{
		CHANNEL_DEVICE = 0,
		BIT_DEVICE,
	}DEVICE_TYPE;

	/// ホストタイプ
	typedef enum {
		PTMEM = 0,		//0
		SYSMAC_CS1,		//1
		SYSMAC_CV,		//2
		ONC2,			//3
		MELSEC_A,		//4
		MELSEC_Q,		//5
		E5ZN,			//6
		E5A_E_C_GN,		//7
		E5A_ER,			//8
		DRM_CV_CS_CJ,	//9

		// 2006.01.17	[NSV660]マルチベンダ(Siemens)対応
		GE,				//10
		SIEMENS_S7,		//11
		MELSEC_FX,		//12

		// 2006.03.27	[NSV660]新温調ユニット対応
		MELSEC_A_C24,	//13
		EJ1,			//14
		E5CN,			//15
		E5ZN_New,		//16
		E5A_ER_New,		//17

		// 2006.08.24	[NSV670]YASKAWA MEMOBUS RTU対応
		MEMOBUS_RTU,	/// 18
		x0,				/// 19(予約)
		// 2006.10.26	[NSV670]YASKAWA MP対応
		YASUKAWA_MP,	/// 20
		x1,				/// 21(予約)
		// 2006.10.26	[NSV700]XtraDrive対応
		XTRADRIVE,		/// 22
		DF1_SLC,		/// 23
		DF1_PLC5,		/// 24
		DF1_CTRL_COMPACT,/// 25
		// 2007.08.06	[NSV700] 三菱Qシリーズ対応
		MELSEC_Q_MC,	/// 26
		X5,				/// 27(予約)

		// 2008.01.30	[NSV800] CJ2-EIP対応
		NE1S,			/// 28 (NS-Runtimeのみ対応)
		ROBOT_NX,		/// 29 (NS-Runtimeのみ対応)
		NE1A,			/// 30 (NS-Runtimeのみ対応)
		CJ2,			/// 31

		MODBUS_MODICON,	/// 32
		MODBUS_IEC,		/// 33

		// 2008.04.17	[NSV700]横河FA-M3対応
		YOKOGAWA_FA_M3,	/// 34

		// 2009.12.02	[NSV840]NEX-NJ対応 kajikawa
		NEX_NJ,	/// 35

		// 2010.07.22	[NSV850]NEX-NJ CLK対応 kajikawa
		NEX_NJ_CLK,	/// 36

		//////////

		/// SYSMAC_PLCの場合のPLC機種番号(Serial接続時は常にSYSMAC_CS1になる）
		SYSMAC_PLC = SYSMAC_CS1,

		/// 古いOMRONPLC機種（C200など？？値が何を示すかは不明）
		SERIAL_OLD_HOSTTYPE = 0xCAFEBABE,

		NOT_SET_HOST_TYPE = -1,

	}TABLE_HOSTTYPE_DEF;

	/// OMRON_PLCコマンドリクエスト使用
	#define IS_OMRON_REQUEST( Target ) ( Target == SYSMAC_CS1 || Target == SYSMAC_CV || Target == CJ2  )
	/// シーメンス拡張FINSコマンドリクエスト使用
//	#define IS_SIEMENS_REQUEST( Target ) ( Target == SIEMENS_S7 )
/*2008.5.23*/
	#define IS_SIEMENS_REQUEST( Target ) ( Target == SIEMENS_S7 || Target == YOKOGAWA_FA_M3 )
	/// DF1用リクエスト判別マクロ
	#define IS_DF1_REQUEST( Target ) ( Target == DF1_SLC || Target == DF1_PLC5 || Target == DF1_CTRL_COMPACT )
	/// 拡張FINSコマンドリクエスト使用
	#define IS_EXT_REQUEST( Target ) ( ((EJ1 <=Target) && (Target <= E5A_ER_New)) \
							|| (Target == MELSEC_A_C24) || (Target == MELSEC_Q_MC) || IS_DF1_REQUEST( Target ) )

	/// [NSV821C]Modbusビット読み込み対応 kajikawa
	#define IS_MODBUS_BITREAD( HostType , FinsAddressType) ((HostType == 32) || (HostType == 33)) 						\
														&& ((FinsAddressType == 0x30) || (FinsAddressType == 0x00) 		\
															|| (FinsAddressType == 0x31) || (FinsAddressType == 0x01) )

	/// プロトコルの詳細分類
	typedef enum{
		NO_USE = -1,
		PTMEMORY = 0,
		NTLK_1_1,		//1
		NTLK_1_N,		//2
		FINS_ETHER_CLK,	//3
		MITSUBISHI,		//4
		THERMO,			//5
		HLK,			//6
		MEMLINK ,		//7
		SMART_SEN,		//8 (閾値として使われているケースがあり!)

		//[2008/1/15][CJ2対応EIP対応][植田]
		EIP = 31,

		MODBUSTCP = 35,
	}CONNECT_PORT_TYPE;

	// 下記CFinsRequestManager.hから移動
	const int MAX_PRIOROBJ_NUM = 30;	///< 優先コマンドリクエストオブジェクトの数
	const int MAX_SHMEMOBJ_NUM = 10;	///< SBSW用モニタリクエストオブジェクトの数


	/// モニタコマンドのインデックス
	typedef enum _MONITOR_CMD_TYPE{
		SELECT_0101 = 0,
		SELECT_0104,
		SELECT_0111,
		SELECT_0111_0101,

		// todo 1. 2006.02.27
		SELECT_SIEMENS_0101,

		// todo 2. 2006.03.24
		SELECT_EX0101,
		SELECT_EX0104,
		SELECT_EX0111,
		SELECT_EX0111_0101,

		// todo 3. 2008.02.28[NSV800]
		SELECT_CIP_GETMEMORYMULTIPLE,
		SELECT_CIP_MONITOR_IDENTITY,

		SELECT_SIEMENS_0104,	// 2008.06.3	[NSV700]横河FA-M3対応

		SELECT_0101_BIT,		// 2009.07.31	[NSV821C]Modbusビット読み込み対応 kajikawa

		SELECT_CIP_GETVARIABLEMULTIPLE,	// 2009.12.07	[NSV840]NEX-NJ対応 kajikawa

		// 2008.02.18 [NSV800] 播戸
		// ※上記に追加した場合MONITOR_OBJTYPEの値は自動的に変化(途中で代入定義すると正しい値となりません)
		MONITOR_OBJTYPE
	}MONITOR_CMD_TYPE;

	/// 優先コマンドのインデックス
	typedef enum _PRIOR_CMD_TYPE{
		SELECT_0102 = 0,
		SELECT_0102_BIT,			// 1
		SELECT_2301,				// 2
		SELECT_SBSWWRITE,			// 3
		SELECT_READMACRO,			// 4
		SELECT_READMACTOSBSW,		// 5
		SELECT_FREE_CMD,			// 6
		SELECT_READMACRO_0104,		// 7

		// 2006.02.27	todo 1.
		SELECT_SIEMENS_0102,		// 8
		SELECT_SIEMENS_0102_BIT,	// 9
		SELECT_SIEMENS_2301,		// 10
		SELECT_READMACRO_SIEMENS,	// 11

		// 2006.03.24	todo 2.
		SELECT_EX0102,				// 12
		SELECT_EX0102_BIT,			// 13
		SELECT_EX2301,				// 14
		SELECT_EXREADMACRO,			// 15
		SELECT_EXREADMACRO_0104,	// 16
		SELECT_EX_DWORD_0102_BIT,	// 17

		// 0102Bit書き込み
		SELECT_0102_BIT_SET,		// 18

		//[NSV800] CIP対応
		SELECT_CIP_SETMEMORY,		// 19
		SELECT_CIP_SETMEMORY_BIT,	// 20
		SELECT_CIP_SETMEMORY_BITRMW,// 20
		SELECT_CJ2EIP_MACRO_READ,	// 21
		SELECT_CJ2_CHECKTAG,		// 22
		SELECT_CIP_FINS_CAPSULE,	// 23
		SELECT_CIP_PRIOR_IDENTITY,	// 24

		SELECT_READMACRO_SIEMENS_0104,		// 25	[NSV700]横河FA-M3対応

		SELECT_READMACRO_0101_BIT,			// 26	[NSV821C]Modbusビット読み込み対応 kajikawa

		SELECT_NEX_NJ_MACRO_READ,			// 27	[NSV840]NEX_NJ対応 kajikawa
		SELECT_CIP_SETACCESSKEYMULTIPLE,	// 28
		SELECT_CIP_SETACCESSKEYMULTIPLE_BIT,// 29
		SELECT_NEX_CHECKTAG,// 30

		// 2008.02.18 [NSV800] 播戸
		// ※上記に追加した場合PRIOR_OBJTYPEの値は自動的に変化(途中で代入定義すると正しい値となりません)
		PRIOR_OBJTYPE
	}PRIOR_CMD_TYPE;

	/// コマンドとオブジェクトインデックス用構造体
	typedef struct _CMD_INDEX_TABLE{
		short 			nFinsCmdNo;		// 使用するFINSコマンドの番号（FINS_COMMAND_KIND）
		unsigned short	nIndex;			// 対応するインデックス番号(PRIOR_CMD_TYPE,MONITOR_CMD_TYPE)
	}CMD_INDEX_TABLE, *PCMD_INDEX_TABLE;

	/// モニタコマンドのオブジェクトインデックステーブル
	const CMD_INDEX_TABLE MonitorCmdIndexTable[] = {
		{FINS_0101,				SELECT_0101},
		{FINS_0104,				SELECT_0104},
		{FINS_0111,				SELECT_0111},
		{FINS_0111_0101,		SELECT_0111_0101},
		{FINS_SIEMENS_0101,		SELECT_SIEMENS_0101},
		{FINS_EX0101,			SELECT_EX0101},
		{FINS_EX0104,			SELECT_EX0104},
		{FINS_EX0111,			SELECT_EX0111},
		{FINS_EX0111_0101,		SELECT_EX0111_0101},
		{CIP_GETADDRESSMULTIPLE,SELECT_CIP_GETMEMORYMULTIPLE},	//[NSV800] CIP対応
		{CIP_IDENTITY_NORMAL,	SELECT_CIP_MONITOR_IDENTITY},	//[NSV800] CIP対応
		{FINS_SIEMENS_0104,		SELECT_SIEMENS_0104},	// 2008.06.3	[NSV700]横河FA-M3対応
		{FINS_0101_BIT,			SELECT_0101_BIT},		// 2009.07.31	[NSV821C]Modbusビット読み込み対応 kajikawa
		{CIP_GETACCESSKEYMULTIPLE,	SELECT_CIP_GETVARIABLEMULTIPLE},	// 2009.12.07 [NSV840] NEX-NJ対応 kajikawa
		{0,0},
	};

	/// 優先コマンドのオブジェクトインデックステーブル
	const CMD_INDEX_TABLE PriorCmdIndexTable[] = {
		{FINS_0102,						SELECT_0102},
		{FINS_0102_BIT,					SELECT_0102_BIT},
		{FINS_2301,						SELECT_2301},
		{SHARED_MEM_WRITE,				SELECT_SBSWWRITE},
		{FINS_0101,						SELECT_READMACRO},
		{SHARED_MEM_READ,				SELECT_READMACTOSBSW},
		{FINS_FREE_FORMAT,				SELECT_FREE_CMD},
		{READ_MACRO_0101,				SELECT_READMACRO},
		{READ_MACRO_SBSW,				SELECT_READMACTOSBSW},
		{READ_MACRO_0104,				SELECT_READMACRO_0104},

		{FINS_SIEMENS_0102,				SELECT_SIEMENS_0102},
		{FINS_SIEMENS_0102_BIT,			SELECT_SIEMENS_0102_BIT},
		{FINS_SIEMENS_2301,				SELECT_SIEMENS_2301},
		{FINS_SIEMENS_0101,				SELECT_READMACRO_SIEMENS},
		{READ_MACRO_SIEMENS_0101,		SELECT_READMACRO_SIEMENS},
		{FINS_SIEMENS_0104,				SELECT_READMACRO_SIEMENS_0104},	// 2008.06.3	[NSV700]横河FA-M3対応
		{READ_MACRO_SIEMENS_0104,		SELECT_READMACRO_SIEMENS_0104},	// 2008.06.3	[NSV700]横河FA-M3対応

		{FINS_EX0102,					SELECT_EX0102},
		{FINS_EX0102_BIT,				SELECT_EX0102_BIT},
		{FINS_EX2301,					SELECT_EX2301},
		{READ_MACRO_EX_0101,			SELECT_EXREADMACRO},
		{READ_MACRO_EX_0104,			SELECT_EXREADMACRO_0104},
		{FINS_EX_DWORD_0102_BIT,		SELECT_EX_DWORD_0102_BIT},
		{FINS_0102_BIT_SET,				SELECT_0102_BIT_SET},

		{READ_MACRO_CJ2EIP,				SELECT_CJ2EIP_MACRO_READ},	//[NSV800] CIP対応
		{CIP_SETADDRESS,				SELECT_CIP_SETMEMORY},
		{CIP_SETADDRESS_BIT,			SELECT_CIP_SETMEMORY_BIT},
		{CIP_SETADDRESS_BITRMW,			SELECT_CIP_SETMEMORY_BITRMW},
		{CIP_FINS_CAPSULE,				SELECT_CIP_FINS_CAPSULE},
		{CIP_IDENTITY_PRIOR,			SELECT_CIP_PRIOR_IDENTITY},	//[NSV800] CIP対応

		{READ_MACRO_0101_BIT,			SELECT_READMACRO_0101_BIT},	//[NSV821C]Modbusビット読み込み対応 kajikawa

		{READ_MACRO_NEX_NJ,				SELECT_NEX_NJ_MACRO_READ},	//[NSV840] NEX-NJ対応 kajikawa
		{CIP_SETACCESSKEYMULTIPLE,		SELECT_CIP_SETACCESSKEYMULTIPLE},
		{CIP_SETACCESSKEYMULTIPLE_BIT,	SELECT_CIP_SETACCESSKEYMULTIPLE_BIT},
		{CIP_GET_VARIABLE_ADDRESS_LIST,	SELECT_CJ2_CHECKTAG},
		{CIP_GET_VARIABLE_ACCESS_KEY_LIST,	SELECT_NEX_CHECKTAG},

		{0,0},
	};


}

#define TAG_AREANO				0xFF			//タグのエリア番号(VM)

#define RESPCODE_ENDCODE_SIZE	8			//CPROC ⇒ RUNのエラーレスポンスサイズ
#define RESPCODE_ADDRESS_SIZE	6			//CPROC ⇒ RUNのエラーレスポンスアドレス情報のサイズ

	
/// モニタ用通信用マスク
#define MONITOR_MASK 0x1
/// 常時ログ用通信用マスク
#define USUAL_MONITOR_MASK 0x2
/// SBSW用通信用マスク
#define SBSW_MASK 0x04

/// 2006.03.08	[NSV623A]NT互換開発 NT互換通知マスク
#define NT_COMPATIBLE_MASK 0x08
/// 2011.02.12 [NSV850] SBSW初期化フラグ
#define SBSW_INIT_MASK 0x10

/// 常時ログの通信更新を遅くする通信用マスク
#define USUAL_MONITOR_SLOW 0x20000
/// スケジューラの通信用マスク
#define SCHEDULER_MASK 0x40000
/// モニタ登録の最大数
#define MAX_MONITOR_CANNELS 6500

/// RUNからの通信を示すID
#define ID_RUN_FOR_CPROC 0
/// TrendProcからの通信を示すID
#define ID_TRENN_FOR_CPROC 1

/// $SB/$SWエラーイベントID作成用イベント名
#define CPROC_ERROR_EVENT "CPROC_ERROR_EVENT"

#define CPROC_SCHEDULER_EVENT "CPROC_SCHEDULER_EVENT"

///@todo コマンド作成用定数　置き場所検討要
const int ADDRESS_OFFSET = 4; 			///< 送信コマンドアドレスオフセットサイズ
const int WRITE_COUNT_POS_0102 = 6;		///< 0102コマンドの書き込みオフセット位置用オフセットサイズ
#define  MULTI_VENDOR_HOST_BIT  0x80	///< マルチベンダホスト識別用ビット
const int EX_ADDRESS_OFFSET = 6;		//拡張FINSアドレス情報サイズ([io種別:1][ブロック番号:2][アドレス位置:2][ビット位置:1]の6バイト)

#endif //___NS_CONST_H___


