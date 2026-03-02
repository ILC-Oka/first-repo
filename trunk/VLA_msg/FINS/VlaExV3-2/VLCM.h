/********************************************************************
*																	*
*																	*
*	Communication Managerヘッダファイル								*
*																	*
*																	*
*												H.Fuke '95.08.23～	*
********************************************************************/
/**		Modefy list
	1)  96_01_09 英語版に対応                   T.Iwai
	2)  98_01_07 通信異常時のSW要求に対応		T.Bessho
**/
#ifndef ___VLCM_H___
#define ___VLCM_H___

typedef unsigned char BYTE;     	/* b   */
typedef BYTE *PBYTE;

#define INT  int             		/* i   */


/********************************************************************
*																	*
*	グローバル定義													*
*																	*
********************************************************************/
#define MESSAGE_FILE "C24_CM.MSG"		/*	メッセージファイル名		*/
#define MESSAGE_ENG  "C24_CM.ENG"		/*	メッセージファイル名(英語)	*/
#define MESSAGE_VER  50000L				/*	メッセージバージョン		*/
#define CONFIG_FILE "CM.CFG"			/*	環境ファイル名				*/
#ifndef NO_ERROR
#define NO_ERROR	0
#endif
#define MAX_CM_ID 16		
#define MAX_MSG_BUF 256L

#define MAX_FGW_DATASIZE		1024	/* FINSコマンド最大要求バイト数 */
/*****	エラー情報格納デバイス先頭	*****/
#define ERROR_SB_DEVICE 64UL
#define ERROR_SW_DEVICE 64UL

/*****	環境ファイル読み出しタイプ	*****/
#define cf_SHORT 1
#define cf_LONG 6
#define cf_USHORT 7
#define cf_XSHORT 8
#define cf_BYTE 9
#define cf_STRING 10

/*****	スレッド	*****/
#ifndef _OS9000
#define STACKSIZE 32767				/*	スレッドのスタックサイズ			*/
#endif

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

/// 2002.12.05 add by S.Nakata
/// 【仕様変更対応】マクロのリトライ仕様に変更したためエラーコード追加
#define CM_FINS_RETRY_ERROR	    0x00004000L	/*	リトライ可能な通信エラー発生	*/
#define CM_FINS_RETRYOVER_ERROR	0x00004001L	/*	リトライ不可能な通信エラー発生	*/

/// 以下の設定は、ConfigData.hで定義されている。コンパイルがとおらないため別定義とする
/// ※ConfigData.h修正したら絶対同じにしておくこと
/// SB_DATA_NUM = SB_DATA_NUM_RUN / SW_DATA_NUM=SW_DATA_NUM_RUN
#define SB_DATA_NUM_RUN		4		// SB最大CH数
#define SW_DATA_NUM_RUN		41		// SW最大CH数 [NSV700] 40->41:ｱﾗｰﾑｵﾌﾟｼｮﾝ追加

#define SB_MAX_TEMP		(SB_DATA_NUM_RUN)				// NSV6:SB拡張
#define SW_MAX_TEMP		(SW_DATA_NUM_RUN)				// NSV6:SW拡張

#define MAX_SB_OM_NUM			(SB_MAX_TEMP*16)	/* A-PT用$SB配列数					*/
#define MAX_SW_OM_NUM			(SW_MAX_TEMP)		/* A-PT用$SW配列数					*/

#define FINS_SID_MAX_TBL    	256		/* SID最大値						*/

#define MIN_RUN_WAIT_TIME		0		/* RUNの起動時間最小				*/
#define MAX_RUN_WAIT_TIME		10		/* RUNの起動時間最大				*/


#define PROC_CONTINU_RESP 			0	///< 継続レスポンス
#define PROC_DISCONTINU_RESP		1	///< 中断レスポンス

#define MAX_PTMEM_NUM 			10		// 2005.10.07 NSV627:PTﾒﾓﾘ使用数変更($B,$W,$SB,$SW,$L,$TR,$HB,$HW,$GB,$GW)

/********************************************************************
*																	*
*	構造体															*
*																	*
********************************************************************/

typedef struct _CM_ERROR_SET_DEVICE {
	/* 以下の、デバイス番号は、必ず、偶数番号となる							*/
	ULONG ulSBNo;						/*	エラー時ＯＮするビットデバイス	*/
	ULONG ulSWNo;						/*	エラー時エラー番号をセットする	*/
} _ERR_SET_DEV;							/*	ワードデバイス(詳細エラー番号は	*/
										/*	この変数＋１のワードデバイス)	*/

/*--------------------------------------------------------------------------*/
/*	＄SB/$SW用更新フラグ定義	(00/05/13)									*/
/*--------------------------------------------------------------------------*/
typedef struct _oem_SysMem {
//	SHORT	SBUpBit[SB_MAX_TEMP];// 更新フラグ
	SHORT	*SBUpBit;			// 更新フラグ
	SHORT	SBSendUpBit[SB_MAX_TEMP];	// 2003.03.04 add $SB用送信フラグ
	SHORT 	NSBBasic;			// $SB基本動作
	SHORT	NSBExt;				// $SB拡張
	SHORT	*SWUpBit;			// 更新フラグ
	SHORT	SWSendUpBit[SW_MAX_TEMP];	// 2003.03.04 add $SW用送信フラグ
	SHORT  	NSWDisp;			// $SW画面
	SHORT	NSWPopup;			// $SWﾎﾟｯﾌﾟｱｯﾌﾟ画面
	SHORT	NSWPt;				// $SWPT動作
	SHORT	NSWDate;			// $SW日付・時間
	SHORT	NSWAlarm;			// $SWアラーム
	SHORT	NSWMacro;			// $SWマクロ
	SHORT	NSWIndex;			// $SWアドレスインッデックス
} OEM_SYSMEM;
typedef OEM_SYSMEM * POEM_SYSMEM;

/*--------------------------------------------------------------------------*/
/*****		外部変数構造体												*****/
/*--------------------------------------------------------------------------*/
typedef struct _CM_GLOBALS {
	short sTimeRep;						/*	時間表示間隔			*/
	short sSMemRetry;					/*	SMEMリトライ回数		*/
	long lMaxRetryNum;					/*	2003.04.09 mod by 書き込みリトライ最大数	*/
	short sSMemOpen;					/*	SMEMオープンフラグ		*/
	struct VLC_Open_Para vopP;			/*	SMEM接続パラメータ		*/
	short sTimeOver;					/*	キー入力タイムオーバーSec*/
	short sDebug;						/*	デバッグモード			*/
	short sDebug2;						/*	デバッグモード			*/
	short sWait;						/*	受信待ち時間の設定 		*/
										/*	受信予定時間のxx%DosSleepする	*/
	short sMapRep;						/*	デバイスマップ表示フラグ*/
	long lCommError;					/*	通信エラーコード		*/
	long lSemTime;						/*							*/
	long lRetSize;						/*	返信サイズ				*/
	short sStopMain;

	_ERR_SET_DEV sErrSetDev;			/*	エラー発生時、エラーを	*/
										/*	セットするデバイス		*/
	ULONG ulQuitSBNo;					/*	終了指示のデバイス		*/
										/*	->1:終了				*/
	LONG lSleep;						/*	スリープ		*/

	OEM_SYSMEM	SysMemArr;				/* $SB/$SW用更新ﾌﾗｸﾞ定義  	*/

	short ScreenTimeOut;
	short MessageInterval;
	short TimeOut;
	short RetryCnt;
	short AutoRevert;
	short sPulseInterval;				/*	運転信号間隔					*/
	short sPulseCount;					/*	運転信号ｶｳﾝﾀｰ回数				*/

	ULONG  ulReqCmd;						/* 00/10/05 要求ｺﾏﾝﾄﾞNO 	 	*/
	ULONG  ulReqFunc;						/* 00/10/05 要求ﾌｧﾝｸｼｮﾝNO		*/
	ULONG  ulAnsRet;						/* 00/10/05 ﾚｽﾎﾟﾝｽｺｰﾄﾞ保管用 	*/
	ULONG  ulAnsSeqn;						/* 00/10/05 ｼｰｹﾝｽ番号保管用 	*/
	
	char sErrMsg[256];
	
	FINSHEAD 	FinsHead;						/* 00/10/25 Finsﾍｰﾀﾞ		*/
	short  	nComRcvCnt;							/* 00/10/25 ﾓﾆﾀ受信ｻｲｽﾞ 	*/
	char 	cComRcvBuf[MAX_FGW_DATASIZE];		/* 00/10/25 ﾓﾆﾀ用ﾊﾞｯﾌｧ		*/
	
} CM_GLOBALS;



/*****	環境ファイル読み出し構造体	*****/
struct config{
	char *key;
	short type;
	union{
		short *is_short;
		long  *is_long;
		char  *is_string;
		BYTE  *is_byte;
	}data;
};


/// FINSマクロコマンド用データ構造体定義
/// FinsStrToStruct関数でFINSコマンド文字列から以下の構造体にセットされる。
/// 構造体は、SendFinsCommand、ReadFinsCmmmand関数でFINSｺﾏﾝﾄﾞ送受信時のパラメータ
/// として使用する。
typedef struct _FINS_STRUCT{
	short			sN;				///< 送信先ネットワークアドレス	定数：0～127
	short			sn;				///< 送信先ノードアドレス	定数：0～255
	short			su;				///< 送信先号機アドレス	定数：0～254
	BYTE			cS[MAX_FGW_DATASIZE];	///< 送信するＦＩＮＳコマンド1024バイト
	short			sS_leng;		///< 送信するＦＩＮＳコマンド長
	short			sSource;		///< コマンド送信を行うＮＳの通信ポート（送信元）(1,2,3)
	short			sRes_offset;	///< レスポンス格納開始位置オフセット
	short			sRes_Leng;		///< レスポンス格納バイト数
	char			cRes_adr[16];	///< レスポンス格納先頭アドレス	内部メモリ：$W0～$W65535
	BOOL 			bICF;			///< レスポンス要／不要ビット	定数：[0：要/１：不要]
}FINS_STRUCT,*PFINS_STRUCT;


/********************************************************************
*																	*
*	関数定義														*
*																	*
********************************************************************/
short DPrintf(short n, ...);

void ReleaseCMMemory(void);
void ReleaseComMemory(void);
BOOL ReleaseHostAllData( void );
#endif //___VLCM_H___
