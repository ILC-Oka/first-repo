/******************************************************************************/
/*					(C) Copyright OMRON Corporation 2007					  */
/*							 All rights reserved.							  */
/******************************************************************************/
/******************************************************************************/
/*																			  */
/*	 File Name : eusvc.h	 												  */
/*																			  */
/*	 Purpose   : Ethernet Driver I/F										  */
/*																			  */
/*	 Note	   :															  */
/*																			  */
/******************************************************************************/
/******************************************************************************/
/* 符号  *	変更日	*  変更内容 								*	 変更者   */
/******************************************************************************/
/*		 * xx/xx/xx * 新規作成									* xxxxxx	  */
/*		 *			*											*			  */
/******************************************************************************/
#ifndef __EUSVC_H
#define __EUSVC_H

/*----------------------------------*/
/*			Include					*/
/*----------------------------------*/


/*----------------------------------*/
/*			Define					*/
/*----------------------------------*/
/**************/
/* 各種型定義 */
/**************/
typedef	int					ETN_OSEVTFLG;		/* イベントフラグ型			*/
typedef	int					ETN_OSSEMAPHORE;	/* セマフォ型				*/
typedef	unsigned short	ETN_OSTASKID;		/* タスクID型				*/
typedef	unsigned short	ETN_OSMAILID;		/* メールBOX ID型			*/
typedef	unsigned short	ETN_SERVICECODE;	/* サービスコード型			*/
typedef	unsigned long		ETN_SOCKIPADDR;	/* ソケット:IPアドレス型	*/
typedef	unsigned short	ETN_SOCKPORT;		/* ソケット:ポート番号型	*/
typedef	void * (*ETN_FUNCPTR)(void *);		/* ポインタ返却型関数		*/
typedef	void   (*ETN_FUNCVOID)(void *);	/* VOID型関数				*/
typedef	void   (*ETN_FUNCVOIDNP)(void);	/* VOID型関数(パラメータ無)	*/

typedef	enum ETN_BOOLEAN						/* BOOL型定義		 		*/
{											/*							*/
	 ETN_FALSE = (0)						/*							*/
	,ETN_TRUE								/*							*/
} ETN_BOOLEAN;								/*							*/

/*****************************/
/* 関数I/F要求パラメータ定義 */
/*****************************/
										/* ETN_ELGetConfigStatus		*/
typedef struct T_ETN_ETHERCONFIG		/* リクエストパラメータ			*/
{										/*								*/
	unsigned long	lInterfaceSpeed;	/* 回線速度(10,100)				*/
	unsigned long	lInterfaceFlag;		/* リンク、duplexモード状態		*/
	unsigned char	abEnetAddr[6];		/* MACアドレス					*/
} T_ETN_ETHERCONFIG;					/*								*/

										/* ETN_ELGetInterfaceControl	*/
typedef union							/* control flag BIT Map			*/
{										/*								*/
	unsigned short	WORD;				/* 16BITアクセス用				*/
	struct								/*								*/
	{
//=============================================================================
//[NSV3 Porting] : swapped the declaration order due to endianness issue, negotiation bit was MSB which is now the LSB.
//=============================================================================									/*								*/
	//	unsigned short	reserve		:14;	/* reserve					*/	//OS9000 code
	//	unsigned short	duplex		:1;		/* forced duplex mode		*/	//OS9000 code
	//	unsigned short	negotiation	:1;		/* auto Negotiation			*/	//OS9000 code
	
		unsigned short	negotiation	:1;		/* auto Negotiation			*/	//NSV3 Porting: Changed declaration order
		unsigned short	duplex		:1;		/* forced duplex mode		*/	//NSV3 Porting
		unsigned short	reserve		:14;	/* reserve					*/	//NSV3 Porting
	} BIT;								/*								*/	
} T_ETN_ETHIFCONT;						/*								*/
										/*								*/
typedef struct T_ETN_ETHIFCONTROL		/* interface control			*/
{										/*								*/
	T_ETN_ETHIFCONT		control;		/* コントロールフラグ			*/
	unsigned short		forcedSpeed;	/* auto Negotiation無効時速度	*/
} T_ETN_ETHIFCONTROL;					/*								*/

										/* ETN_ETHGetInterfaceCount		*/
typedef struct T_ETN_IFCOUNTER			/* リクエストパラメータ			*/
{										/*								*/
	unsigned long	lInOctets;			/* 総受信データサイズ			*/
	unsigned long	lInUcastPackets;	/* ユニキャスト受信				*/
	unsigned long	lInNUcastPackets;	/* ノンユニキャスト受信			*/
	unsigned long	lInDiscards;		/* フレーム破棄					*/
	unsigned long	lInErrors;			/* エラーフレーム受信			*/
	unsigned long	lInUnknownProtos;	/* 不明プロトコル受信			*/
	unsigned long	lOutOctets;			/* 総送信データサイズ			*/
	unsigned long	lOutUcastPackets;	/* ユニキャスト送信				*/
	unsigned long	lOutNUcastPackets;	/* ノンユニキャスト送信			*/
	unsigned long	lOutDiscards;		/* 送信フレーム破棄				*/
	unsigned long	lOutErrors;			/* 送信エラーフレーム			*/
} T_ETN_IFCOUNTER;						/*								*/

										/* ETN_ETHGetMediaCount			*/
typedef struct T_ETN_MEDIACOUNTER		/* リクエストパラメータ			*/
{										/*								*/
	unsigned long	lAlignmentErrors;	/* アライメントエラー			*/
	unsigned long	lFcsErrors;			/* FCSエラー					*/
	unsigned long	lSingleCollisions;	/* シングルコリジョン			*/
	unsigned long	lMultipleCollisions;	/* マルチコリジョン			*/
	unsigned long	lSqeTestErrors;		/* SQEテストエラー				*/
	unsigned long	lDeferredTransmission;	/* 送信フレーム遅延			*/
	unsigned long	lLateCollisions;	/* コリジョンによる遅延			*/
	unsigned long	lExcessiveCollisions;	/* コリジョンによる失敗		*/
	unsigned long	lMacTransmitErrors;	/* MAC送信エラー				*/
	unsigned long	lCarrierSenseErrors;	/* キャリア未検出			*/
	unsigned long	lFrameTooLong;		/* ロングフレーム受信			*/
	unsigned long	lMacReceiveErrors;	/* MAC受信エラー				*/
} T_ETN_MEDIACOUNTER;					/*								*/

										/* ETN_TCPGetConfigStatus		*/
#define	ETN_CONFCAPBOOTP		(0x00000001)		/* BOOTP利用可能フラグ		*/
#define	ETN_CONFSETTABLE		(0x00000010)		/* attribute設定可能フラグ	*/
#define	ETN_CONFCONTBOOTP	(0x00000001)		/* BOOTP機能利用			*/
#define	ETN_CONFSTATUS		 0x00000000		/* 0:初期状態				*/
#define	ETN_CONFCAPABILITY	 0x00000010		/* Bit4:1 アトリビュート セット可能	*/
#define	ETN_CONFCONTROL		 0x00000000		/* 0:前回保存値使用&DNS disable */
#define	ETN_CONFDEFAULT		 0x00000000		/* 0:正常コンフィグ			*/
typedef struct T_ETN_TPCONFIGSTATUS		/* リクエストパラメータ			*/
{										/*								*/
	unsigned long	lStatus;			/* コンフィグレーション状態		*/
	unsigned long	lCapability;		/* コンフィグ可能能力			*/
	unsigned long	lControl;			/* コンフィグに利用した機能		*/
	unsigned long	lDefault;			/* 正常 or デフォルトコンフィグ	*/
} T_ETN_TPCONFIGSTATUS;					/*								*/

										/* ETN_TCPGetConfigControl		*/
typedef union							/* control flag BIT Map			*/
{										/*								*/
	unsigned long	DWORD;				/* 32BITアクセス用				*/
	struct								/*								*/
	{									/*								*/
		unsigned long				:27;/* reserve						*/
		unsigned long	dnsEnable	:1;	/* DNS client falg				*/
		unsigned long	startupConf	:4;	/* startup configration			*/
	} BIT;								/*								*/
} T_ETN_TCPCONFIGCONT;					/*								*/
typedef struct T_ETN_INTERFACECONTROL	/* リクエストパラメータ			*/
{										/*								*/
	T_ETN_TCPCONFIGCONT	control;		/* コントロールフラグ			*/
} T_ETN_INTERFACECONTROL;				/*								*/

										/* ETN_TCPGetInterfaceConfig	*/
typedef struct T_ETN_INTERFACECONFIG	/* リクエストパラメータ			*/
{										/*								*/
	unsigned long		lIpAddr;				/* IPアドレス					*/
	unsigned long		lSubnetMask;			/* サブネットマスク				*/
	unsigned long		lGatewayAddr;			/* デフォルトゲートウェイ		*/
	unsigned long		lNameServer;			/* プライマリネームサーバ		*/
	unsigned long		lNameServer_2;		/* セカンダリネームサーバ		*/
	unsigned short	iDomainNameSize;		/* ドメイン名サイズ				*/
	unsigned char		abDomainName[48];	/* ドメイン名文字列				*/
} T_ETN_INTERFACECONFIG;				/*								*/

										/* ETN_TCPGetHostName			*/
typedef struct T_ETN_HOSTNAME			/* リクエストパラメータ			*/
{										/*								*/
	unsigned short	iHostNameLength;		/* ホスト名サイズ				*/
	unsigned char		abHostName[64];		/* ホスト名文字列				*/
} T_ETN_HOSTNAME;						/*								*/

//====================================================================
// [ NSV3 Porting ] : Structure declaration for Encapsulation Inactivity Timeout
//====================================================================
typedef struct T_ETN_ENCAPINAC
{
	UINT16 encap_timeout;
} T_ETN_ENCAPINAC;

										/* ETN_TCPSetIPAddress			*/
typedef struct T_ETN_IPADDRPARAM		/* リクエストパラメータ			*/
{										/*								*/
	ETN_SOCKIPADDR	IpAddr;				/* IPアドレス					*/
	ETN_SOCKIPADDR	NetMask;			/* ネットワークマスク			*/
} T_ETN_IPADDRPARAM;					/*								*/

										/* ETN_ETHGetExtConfig			*/
typedef struct T_ETN_ETHEXTCONFIG		/* リクエストパラメータ			*/
{										/*								*/
	unsigned long	lTotalPps;			/* total PPS					*/
	unsigned long	lRtUdpPps;			/* Real UDP PPS					*/
	unsigned long	lIpMultiAddress;	/* multicast address			*/
	unsigned long	lRtConfigSpeed;		/* Real UDP configration speed	*/
} T_ETN_ETHEXTCONFIG;					/*								*/

										/* ETN_Add_Port/ETN_Del_Port	*/
typedef struct T_ETN_EVENTID			/* リクエストパラメータ			*/
{										/*								*/
	ETN_OSTASKID	taskid;				/* タスクID						*/
	ETN_OSMAILID	mailid;				/* メールBOX ID					*/
	ETN_SERVICECODE	servicecode;		/* サービスコード				*/
} T_ETN_EVENTID;						/*								*/
enum									/* 振り分けID定義 				*/
{										/*								*/
	 ETN_BRIDGEID001 = (0)				/* ARPフレーム用ID				*/
	,ETN_BRIDGEID002					/* IPフレーム用ID				*/
	,ETN_BRIDGEID999					/* (最終ID)						*/
};										/*								*/

										/* ETN_DrvSignalStatus			*/
enum									/* 変更ID定義					*/
{										/*								*/
	 ETN_DRVSTATIGMPHWERR = (0)			/* CAMハードウェア異常			*/
	,ETN_DRVSTATCODEEND					/* (最終ID)						*/
};										/*								*/

										/* ETN_GetDiagnostic7			*/
typedef struct T_ETN_DIAGNO7			/* リクエストパラメータ			*/
{										/*								*/
	unsigned long	rtUdpPpsAve;		/* RT-UDP送受信の16秒間平均		*/
	unsigned long	rtUdpPpsMax;		/* RT-UDP送受信の最大			*/
	unsigned long	rtUdpRecvPpsAve;	/* RT-UDP受信の16秒間平均		*/
	unsigned long	rtUdpRecvPpsMax;	/* RT-UDP受信の最大				*/
	unsigned long	rtUdpSendPpsAve;	/* RT-UDP送信の16秒間平均		*/
	unsigned long	rtUdpSendPpsMax;	/* RT-UDP送信の最大				*/
	unsigned long	multicastRecv;		/* マルチキャスト受信数			*/
	unsigned long	tcpIpDest;			/* TCP/IPブリッジでの破棄数		*/
	unsigned long	hiPriPacketDest;	/* 高優先パケット破棄数			*/
	unsigned long	linkOffCount;		/* Link OFF した回数			*/
	unsigned long	overLoadCount;		/* 高負荷軽減制御した回数		*//*<B>*/
} T_ETN_DIAGNO7;						/*								*/

										/* ETN_GetDiagnostic8			*/
typedef struct T_ETN_DIAGNO8			/* リクエストパラメータ			*/
{										/*								*/
	unsigned long	normalRecv;			/* 通常フレーム受信数			*/
	unsigned long	rtUdpRecv;			/* RT-UDP受信数					*/
	unsigned long	shortFrameRecv;		/* ショートフレーム受信数		*/
	unsigned long	phyRecvError;		/* PHY LSI受信エラー数			*/
	unsigned long	recvDiscEmpty;		/* 受信ディスクリプタ枯渇数		*/
	unsigned long	normalBuffEmpty;	/* 通常フレームバッファ枯渇数	*/
	unsigned long	rtUdpBuffEmpty;		/* RT-UDPバッファ枯渇数			*/
	unsigned long	normalSend;			/* 通常フレーム送信数			*/
	unsigned long	rtUdpSend;			/* RT-UDP送信数					*/
	unsigned long	lostCarrier;		/* キャリア消失数				*/
	unsigned long	transRetryOver;		/* 送信リトライオーバ数			*/
	unsigned long	bridgeBuffEmpty;	/* ブリッジ送信バッファ枯渇数	*/
	unsigned long	intRecvMax;			/* キュープロセス最大受信数		*/
	unsigned long	intSendCompMax;		/* キュープロセス最大送信数		*/
	unsigned long	secRecvMax;			/* 秒間最大受信数				*/
	unsigned long	kernelMemEmpty;		/* カーネルメモリ枯渇数			*/
} T_ETN_DIAGNO8;						/*								*/

										/* ETN_RegistCallback			*/
typedef enum ETN_DRIVEREVENT			/* コールバックイベント			*/
{										/*								*/
	 ETN_EVT_LINK_STATUS = (0)			/* リンク状態(ON/OFF)			*/
	,ETN_EVT_DUPLICATE_IP				/* IP重複発生(要IPの下位8bit)	*/
	,ETN_EVT_EDMAC_ERROR				/* E-DMAC異常発生(E-DMAC/CAM)	*/
	,ETN_EVT_MACADDR_ERROR				/* MACアドレス異常				*/
	,ETN_EVT_PARAM_ENABLE				/* パラメータ有り(Ether/TCP)	*/
	,ETN_EVT_PARAM_DISABLE				/* パラメータ無し(Ether/TCP)	*/
	,ETN_EVT_SUM_ERROR					/* サム値異常(Ether/TCP)		*/
	,ETN_EVT_MEM_ERROR					/* メモリ異常(Read/Write)		*/
	,ETN_EVT_SETTING_ERROR				/* 基本設定論理異常(item code)	*/
	,ETN_EVT_TERMINATE					/* (最終コード)					*/
} ETN_DRIVEREVENT;						/*								*/
										/*								*/
typedef union T_ETN_EVENTPARAM			/* イベントパラメータ			*/
{										/*								*/
	unsigned short	linkStatus;			/* リンクステータス				*/
	unsigned short	duplicateIp;		/* IPアドレスの下位8bit			*/
	unsigned short	hardware;			/* ハード異常種別				*/
	unsigned short	paramEnable;		/* エリア種別					*/
	unsigned short	paramDisable;		/* エリア種別					*/
	unsigned short	sumError;			/* エリア種別					*/
	unsigned short	memoryError;		/* Read/Write					*/
	struct {							/* 設定論理異常パラメータ		*/
		unsigned short	type;			/* 設定種別						*/
		unsigned short	area;			/* エリア種別					*/
	} settingError;
} T_ETN_EVENTPARAM;						/*								*/
#define	ETN_NULLEVT	(T_ETN_EVENTPARAM *)0	/* NULLイベントパラメータ	*/
										/* コールバック関数型定義		*/
typedef void (*ETN_FUNCEVTCB)(ETN_DRIVEREVENT, T_ETN_EVENTPARAM *);

										/* ETN_AddBridgePort			*/
typedef enum ETN_BRIGDEPORTTYPE			/* ブリッジポート種別			*/
{										/*								*/
	 ETN_BRPORTTYPE_USERVER = (0)		/* サーバータイプ(UDP)			*/
	,ETN_BRPORTTYPE_UCLIENT				/* クライアントタイプ(UDP)		*/
	,ETN_BRPORTTYPE_TSERVER				/* サーバータイプ(TCP)			*/
	,ETN_BRPORTTYPE_TCLIENT				/* クライアントタイプ(TCP)		*/
} ETN_BRIGDEPORTTYPE;					/*								*/

/***********************************/
/* 関数I/Fレスポンスパラメータ定義 */
/***********************************/
typedef enum ETN_ELSTATUSTYPE			/* Ethernet Link Service 		*/
{										/*								*/
	 ETN_ELSUCCESS = (0)				/* 正常終了						*/
	,ETN_ELFAIL							/* 異常終了						*/
	,ETN_ELFAILHARDWARE					/* ハードウェア異常				*/
	,ETN_ELFAILTIMING					/* 要求タイミング異常			*/
	,ETN_ELFAILPARAMETER				/* パラメータ異常				*/
	,ETN_OBJECT_STATE_CONFLICT			/* 状態衝突異常					*/
	,ETN_INVALID_ATTR_VALUE				/* アトリビュート値異常			*/
} ETN_ELSTATUSTYPE;						/*								*/

typedef enum ETN_TPSTATUSTYPE			/* TCP/IP Interface Service		*/
{										/*								*/
	 ETN_TPSUCCESS = (0)				/* 正常終了						*/
	,ETN_TPFAIL							/* 異常終了						*/
	,ETN_TPFAILHARDWARE					/* ハードウェア異常				*/
	,ETN_TPFAILTIMING					/* 要求タイミング異常			*/
	,ETN_TPFAILPARAMETER				/* パラメータ異常				*/
	,ETN_TPFAILATTR_VALUE				/* アトリビュート値異常			*/
} ETN_TPSTATUSTYPE;						/*								*/

typedef enum ETN_ECSTATUSTYPE			/* TCP/IP extend configration	*/
{										/*								*/
	 ETN_ECSUCCESS = (0)				/* 正常終了						*/
	,ETN_ECFAIL							/* 異常終了						*/
	,ETN_ECFAILHARDWARE					/* ハードウェア異常				*/
	,ETN_ECFAILTIMING					/* 要求タイミング異常			*/
	,ETN_ECFAILPARAMETER				/* パラメータ異常				*/
} ETN_ECSTATUSTYPE;						/*								*/

										/* ETN_GetBridgeStatus			*/
#define	ETN_BRIDGESTSDISABLE		(0)		/* TCP/IPブリッジ無効			*/
#define	ETN_BRIDGESTSENABLE		(1)		/* TCP/IPブリッジ有効			*/
										/* ETN_GetDiagnostic7/8			*/
#define	ETN_DIAGNOSHORTBUFF		(-1)	/* 格納領域数が不足している		*/
										/* ETN_CheckHardware			*/
#define	ETN_HARDWAREOK			(0)		/* バードウェア正常				*/
#define	ETN_HARDWARENG			(-1)	/* バードウェア異常				*/

/**********************************/
/*メッセージI/F共通パラメータ定義 */
/**********************************/
#define	TSKID_ETN_MAIN		0	//TODO:linux
#define	MBXID_ETN_MAIN		0	//TODO:linux

												/* Ether部OSリソースID			*/
#define	ETN_OSMSGBLOCKID		MPLID_MAIL			/* OSメッセージのメモリID		*/
#define	ETN_TSKID_BRIDGE		TSKID_ETN_BRIDGE	/* TCP/IP Bridge Driver TASK ID	*/
#define	ETN_TSKID_MAIN		TSKID_ETN_MAIN		/* Ethernetメインタスク TASK ID	*/
#define	ETN_TSKID_BRSEND		TSKID_ETN_BRSND		/* Bridge Send Driver TASK ID	*/
#define	ETN_MBXID_MAIN		MBXID_ETN_MAIN		/* Ethernetメインタスク MAIL ID	*/
#define	ETN_MBXID_BRSEND		MBXID_ETN_BRSND		/* Bridge Send Driver MAIL ID	*/

typedef struct ETN_MessageType					/* Ether部へのOSメッセージ		*/
{
	unsigned long			lMsghead;					/* OSヘッダ						*/
	unsigned short		iDtskid;					/* 宛先タスクID					*/
	unsigned short		iDmbxid;					/* 宛先メールBOX ID				*/
	unsigned short		iStskid;					/* 送信元タスクID				*/
	unsigned short		iSmbxid;					/* 送信元メールBOX ID			*/
	unsigned short		iSrvcode;					/* サービスコード				*/
	unsigned short		iRespsts;					/* レスポンス					*/
	unsigned char			abPad[12];				/* フリー領域					*/
	void*					pParam;					/* パラメータへのポインタ		*/
} ETN_MessageType;

														/* サービスコード操作ビット		*/
#define	ETN_SVCRESFLAG		(0x8000)			/* レスポンスフラグ				*/
#define	ETN_SVCRESSUPPRESS	(0x4000)			/* レスポンス不要フラグ			*/
#define	ETN_SVCCODEMASK		(0x3fff)			/* サービスコードマスク			*/
#define	ETN_SVCCODESTART	(0x3f00)			/* Ether部割当サービスコード	*/
#define	ETN_SVCCODELIMIT	(0x3fff)			/* 最終割当サービスコード		*/

/**********************************/
/*メッセージI/F要求パラメータ定義 */
/**********************************/
#define cETNPROFILE_IPTABLEPROXY	"IpTableProxy"

typedef struct T_ETN_SETTCPIP			/* (TCP/IPパラメータ設定)		*/
{										/*								*/
	unsigned long			*plControl;				/* configuration	*/
	T_ETN_INTERFACECONFIG	*pTpInterfaceConfig;	/* I/F config		*/
	T_ETN_HOSTNAME			*pTpHostName;			/* host name		*/
} T_ETN_SETTCPIP;						/*								*/

										/* (Ethernet Linkパラメータ設定)*/
typedef struct T_ETN_SETETHLINK			/*								*/
{										/*								*/
	T_ETN_ETHIFCONTROL	*pElInterfaceControl;	/* interface control	*/
} T_ETN_SETETHLINK;						/*								*/

										/* 要求パラメータの構造			*/
typedef union							/* OSメッセージabPad[]部から	*/
{										/********************************/
	struct								/* Ethernet Bridgeフレーム受信	*/
	{									/********************************/
		unsigned char	reserve[10];	/* 未使用領域					*/
		unsigned short	size;			/* Ethernetフレーム長			*/
	} ethBriRecv;						/*								*/
										/********************************/
	struct								/* Ethernet Bridgeフレーム送信	*/
	{									/********************************/
		unsigned char	reserve[10];	/* 未使用領域					*/
		unsigned short	size;			/* Ethernetフレーム長			*/
	} ethBriSend;						/*								*/
										/********************************/
	struct								/* Etherスタート要求			*/
	{									/********************************/
		ETN_SOCKIPADDR	ipAddress;		/* IPアドレス					*/
		unsigned long	nodeNo;			/* FINSノードNo.				*/
	} ethStart;							/*								*/
} ETN_OSMSGREQ;							/*								*/
										/* レスポンス領域の構造			*/
typedef union							/* OSメッセージabPad[]部から	*/
{										/********************************/
	struct								/* Etherスタートレスポンス		*/
	{									/********************************/
		ETN_SOCKIPADDR	ipAddress;		/* IPアドレス					*/
		ETN_SOCKIPADDR	netMask;		/* サブネットマスク				*/
		unsigned char	macAddress[6];	/* MACアドレス					*/
		unsigned char	bootMode;		/* 起動モード(0:通常 1:BOOTP	*/
										/* 2:DM 3:default)				*/
	} ethStart;							/*								*/
										/********************************/
	struct								/* IPアドレス解決レスポンス		*/
	{									/********************************/
		ETN_SOCKIPADDR	ipAddress;		/* IPアドレス					*/
		ETN_SOCKIPADDR	netMask;		/* サブネットマスク				*/
	} fixedIP;							/*								*/
} ETN_OSMSGRESP;						/*								*/
										/*								*/

/**********************************/
/*メッセージI/Fサービスコード定義 */
/**********************************/
enum									/* (Ethernetメインタスク宛)		*/
{										/* 								*/
	 ETN_SVCMAINTASK = ETN_SVCCODESTART	/* メインタスク割当開始コード	*/
	,ETN_SVCSTART = ETN_SVCCODESTART	/* 00:Etherスタート				*/
	,ETN_SVCFIXEDIP						/* 01:IPアドレス決定			*/
	,ETN_SVCSETTCPIP					/* 02:TCP/IP設定書き込み		*/
	,ETN_SVCCLRTCPIP					/* 03:TCP/IP設定クリア			*/
	,ETN_SVCSETEXTCFG					/* 04:TCP/IP拡張設定書き込み	*/
	,ETN_SVCCLREXTCFG					/* 05:TCP/IP拡張設定クリア		*/
	,ETN_SVCSETETHLINK					/* 06:Ethet設定書き込み			*/
	,ETN_SVCCLRETHLINK					/* 07:Ethet設定クリア			*/
	,ETN_SVCCODEEND						/* (最終コード)					*/
};										/*								*/

enum									/* (ドライバ送信タスク宛)		*/
{										/* 								*/
	 ETN_SVCDRVSEND = (0x0000)			/* 00:Ethernetフレーム送信		*/
	,ETN_SVCDRVCODEEND					/* (最終コード)					*/
};										/*								*/

/************************************/
/*メッセージI/Fレスポンスコード定義 */
/************************************/
										/* (Etherスタート)				*/
#define	ETN_IRESPMACERR		(0x0001)	/* MACアドレス異常ビット		*/
#define	ETN_IRESPTCPIPERR	(0x0002)	/* TCP/IP基本設定異常ビット		*/
#define	ETN_IRESPTCPEXTERR	(0x0004)	/* TCP/IP拡張設定異常ビット(未使用)	*/
#define	ETN_IRESPEIPEXTERR	(0x0008)	/* EtherNet/IP拡張設定異常ビット*/
										/* (Etherスタートの起動モード)	*/
#define	ETN_INITNORMAL			(0)		/* スイッチ or システム設定		*/
#define	ETN_INITBOOTP			(1)		/* BOOTPを使用してIPを取得		*/
#define	ETN_INITDM				(2)		/* DMに設定されたIPで起動		*/
#define	ETN_INITDEFAULT			(3)		/* デフォルト値で起動			*/
										/* (IPアドレスの解決)			*/
#define	ETN_FIXEDIPOK			(0)		/* 正常終了						*/
#define	ETN_FIXEDIPDUP			(1)		/* IPアドレス衝突検出			*/
#define	ETN_FIXEDIPMAC			(2)		/* MACアドレス破損状態			*/
#define	ETN_INITIPINITIAL		(0)		/* プロトコルスタック初期化中	*/
#define	ETN_INITIPOK			(10)	/* IPアドレス解決				*/
#define	ETN_INITIPBTWAIT		(20)	/* BOOTPサーバ応答待ち			*/
#define	ETN_INITIPBTTIMEOUT		(21)	/* BOOTPサーバ応答無し			*/
#define	ETN_INITIPBTIPERROR		(22)	/* BOOTP取得IPアドレス異常		*/
										/* IPアドレス解析の戻り値		*/
#define	ETN_UTILIPINVIP	(0x00000000)	/* IPアドレス異常				*/
#define	ETN_UTILIPINVMS	(0x00000001)	/* ネットワークマスク異常		*/
#define	ETN_UTILIPCLSA	(0x00010000)	/* クラスAのIPアドレス			*/
#define	ETN_UTILIPCLSB	(0x00020000)	/* クラスBのIPアドレス			*/
#define	ETN_UTILIPCLSC	(0x00030000)	/* クラスCのIPアドレス			*/


/********************/
/* REAL UDP環境設定 */
/********************/
#define	ETN_REALUDPMAX			(1)		/* REAL UDP使用可能ポート数		*/
#define	ETN_REALUDPBUFFER		(256)	/* Real UDP受信バッファ数		*/
#define	ETN_REALUDPNOTIFY		(12)	/* 500u間隔での通知可能数		*/
#define	ETN_REALUDPOVERLOADTIME	(120)	/* REAL UDP高負荷判別時間(60ms)	*//*<B>*/
#define	ETN_REALUDPLIMITTIME	(2000)	/* REAL UDP高負荷軽減時間(1s)	*//*<B>*/
#define	ETN_REALUDPTHRESHOLD	(6)		/* REAL UDP高負荷判別閾値		*//*<B>*/
#define	ETN_REALUDPNOTIFYLIMIT	(6)		/* REAL UDP高負荷時通知可能数	*//*<B>*/
										/* REAL UDPエラー情報定義		*/
#define	ETN_REALUDPSUCCESS		(0)		/* 正常終了						*/
#define	ETN_REALUDPBADF			(1)		/* NULLディスクリプタ(予約)		*/
#define	ETN_REALUDPCLOSE		(2)		/* オープンしていない			*/
#define	ETN_REALUDPCONNECTED	(3)		/* 既に接続されている(予約)		*/
#define	ETN_REALUDPWPROTOCOL	(4)		/* プロトコル種別不正(予約)		*/
#define	ETN_REALUDPUNREACH		(5)		/* ホストが見つからない			*/
#define	ETN_REALUDPDRVERROR		(100)	/* ドライバレベルのエラー		*/

/**********************************************************************/
/* 性能測定関連の定義(現在未使用 / CIPコアに提供しているため削除不可) */
/**********************************************************************/
#define	ETN_MEASUREID000	(0x01000000UL)	/* 割り込み処理開始			*/
#define	ETN_MEASUREID100	(0x81000000UL)	/* 割り込み処理終了			*/
#define	ETN_MEASUREID001	(0x02000000UL)	/* キュープロセス処理開始	*/
#define	ETN_MEASUREID101	(0x82000000UL)	/* キュープロセス処理終了	*/
#define	ETN_MEASUREID002	(0x03000000UL)	/* 受信処理開始				*/
#define	ETN_MEASUREID102	(0x83000000UL)	/* 受信処理終了				*/
#define	ETN_MEASUREID003	(0x04000000UL)	/* 数パケット処理開始		*/
#define	ETN_MEASUREID103	(0x84000000UL)	/* 数パケット処理終了		*/
#define	ETN_MEASUREID004	(0x05000000UL)	/* 1パケット処理開始		*/
#define	ETN_MEASUREID104	(0x85000000UL)	/* 1パケット処理終了		*/
#define	ETN_MEASUREID005	(0x06000000UL)	/* REAL UDP通知開始			*/
#define	ETN_MEASUREID105	(0x86000000UL)	/* REAL UDP通知終了			*/
#define	ETN_MEASUREID006	(0x07000000UL)	/* 1送信完了処理開始		*/
#define	ETN_MEASUREID106	(0x87000000UL)	/* 1送信完了処理終了		*/
#define	ETN_MEASUREID007	(0x08000000UL)	/* REAL UDP送信完了通知開始	*/
#define	ETN_MEASUREID107	(0x88000000UL)	/* REAL UDP送信完了通知終了	*/
#define	ETN_MEASUREID008	(0x09000000UL)	/* REAL UDP未送信送信開始	*/
#define	ETN_MEASUREID108	(0x89000000UL)	/* REAL UDP未送信送信終了	*/
#define	ETN_MEASUREID009	(0x0a000000UL)	/* REAL UDP更新送信開始		*/
#define	ETN_MEASUREID109	(0x8a000000UL)	/* REAL UDP更新送信終了		*/
#define	ETN_MEASUREID010	(0x0b000000UL)	/* REAL UDP再送開始			*/
#define	ETN_MEASUREID110	(0x8b000000UL)	/* REAL UDP再送終了			*/
#define	ETN_MEASUREID011	(0x0c000000UL)	/* REAL UDP内packet送信開始	*/
#define	ETN_MEASUREID111	(0x8c000000UL)	/* REAL UDP内packet送信終了	*/
#define	ETN_MEASUREID012	(0x0d000000UL)	/* 通常パケット受信開始		*/
#define	ETN_MEASUREID112	(0x8d000000UL)	/* 通常パケット受信終了		*/
#define	ETN_MEASUREID013	(0x0e000000UL)	/* 通常1パケット受信開始	*/
#define	ETN_MEASUREID113	(0x8e000000UL)	/* 通常1パケット受信終了	*/
#define	ETN_MEASUREID014	(0x0f000000UL)	/* CIPコア測定用			*/
#define	ETN_MEASUREID114	(0x8f000000UL)	/* CIPコア測定用			*/
#define	ETN_MEASUREID015	(0x10000000UL)	/* CIPコア測定用			*/
#define	ETN_MEASUREID115	(0x90000000UL)	/* CIPコア測定用			*/
#define	ETN_MEASUREID016	(0x11000000UL)	/* TCP/IP Bridge全体開始	*/
#define	ETN_MEASUREID116	(0x91000000UL)	/* TCP/IP Bridge全体終了	*/
#define	ETN_MEASUREPOINT(x)					/*							*/
#define	ETN_MEASUREPOINTCR(x)				/*							*/

/*----------------------------------*/
/*			Public					*/
/*----------------------------------*/

/*----------------------------------*/
/*			Private					*/
/*----------------------------------*/

/*----------------------------------*/
/*			extern					*/
/*----------------------------------*/


/* TCP/IP interface services */

extern ETN_TPSTATUSTYPE	ETN_TCPGetConfigStatus(T_ETN_TPCONFIGSTATUS *,BOOL interface_change);
extern ETN_TPSTATUSTYPE	ETN_TCPGetInterfaceConfig(T_ETN_INTERFACECONFIG *);
extern ETN_TPSTATUSTYPE	ETN_TCPGetHostName(T_ETN_HOSTNAME *);
extern ETN_TPSTATUSTYPE	ETN_TCPSetTcpIp(T_ETN_SETTCPIP *);
extern ETN_TPSTATUSTYPE	ETN_TCPClearTcpIp(void);
extern ETN_TPSTATUSTYPE	ETN_TCPGetConfigControl(T_ETN_INTERFACECONTROL *);

/* Ethernet link services */
extern ETN_ELSTATUSTYPE	ETN_ETHGetConfigStatus(T_ETN_ETHERCONFIG *);
extern ETN_ELSTATUSTYPE	ETN_ETHGetInterfaceCount(T_ETN_IFCOUNTER *, ETN_BOOLEAN);
extern ETN_ELSTATUSTYPE	ETN_ETHGetMediaCount(T_ETN_MEDIACOUNTER *, ETN_BOOLEAN);
extern ETN_ELSTATUSTYPE	ETN_ELGetInterfaceControl(T_ETN_ETHIFCONTROL *);
extern ETN_ELSTATUSTYPE	ETN_ETHSetEtherLink(T_ETN_SETETHLINK *);
extern ETN_ELSTATUSTYPE	ETN_ETHClearEtherLink(void);


#endif /* __EUSVC_H */

