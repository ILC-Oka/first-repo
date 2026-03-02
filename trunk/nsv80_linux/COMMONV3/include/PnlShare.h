/*
	PnlShare.h
	ラン本体とタスクで共用するデータモジュールの構造
		
*/
#ifdef _WIN32_WCE
#define _TCHAR TCHAR
#endif

#pragma pack(2)

#define SHARE_ACTIVE_END			0			///< ﾀｽｸ状態 0:停止/終了要求
#define SHARE_ACTIVE_INIT			1			///< ﾀｽｸ状態 1:初期化中
#define SHARE_ACTIVE_MONITOR		2			///< ﾀｽｸ状態 2:ﾓﾆﾀ中(無処理)
#define SHARE_ACTIVE_PROC			3			///< ﾀｽｸ状態 3:ﾃﾞｰﾀ更新中
#define SHARE_ACTIVE_ACCESS			4			///< ﾀｽｸ状態 4:ﾃﾞｰﾀ参照中(本体ﾗﾝ操作中)

#define SHARE_TYPE_DLOG				0
#define SHARE_TYPE_ALARM			1

/// NEXトラブルシュータの異常監視状態
typedef enum _NEX_TS_ERROR_STATUS{
	NEX_TS_ERROR_NON = 0,				///< 異常なし
	NEX_TS_CTRL_ERROR,					///< コントローラ異常発生
	NEX_TS_USER_ERROR,					///< ユーザ設定異常発生
}NEX_TS_ERROR_STATUS;
/// ホスト情報の構造体
typedef struct _TS_ERRORHOST_INFO{
	NEX_TS_ERROR_STATUS	TSStatus;
	unsigned short hostId;       /*!< ホストID*/
	unsigned char	userInvoked;		/*!< トラブルシュータユーザ異常で起動済みフラグ*/
	unsigned char	controllerInvoked;	/*!< トラブルシュータコントローラ異常で起動済みフラグ*/
}TS_ERRORHOST_INFO, *PTS_ERRORHOST_INFO;
/// NEXトラブルシュータ異常監視設定の構造体
typedef struct _TS_OBSERVE_TREND{
	unsigned long numOfHosts;		/*!< 登録ホストの個数*/
	PTS_ERRORHOST_INFO hostInfo;	/*!< 可変長ホスト情報*/
}TS_OBSERVE_TREND;
/// NEXトラブルシュータ常時監視フラグの構造体
typedef struct _PANEL_OBSERVE_RUN{
	unsigned short	userErrorFlag;			/*!< ユーザ異常の有無*/
	unsigned short	controllerErrorFlag;	/*!< コントローラ異常の有無*/
}PANEL_OBSERVE_RUN;
/// RUN-TrendProc間 共有データ
typedef struct _PANEL_SHARE_DATA{
	short				nInActive;				///< ﾀｽｸ状態
	short				nScreenMode;				///< 画面切換高速化ﾌﾗｸﾞ
												///< 0:標準
												///< 1:高速化
	Mh_com				pmod_head;				///< ﾃﾞｰﾀﾓｼﾞｭｰﾙﾍｯﾀﾞ
	Mh_com				pmod_head_alarm;		///< [NSV6651] ｱﾗｰﾑﾃﾞｰﾀﾓｼﾞｭｰﾙﾍｯﾀﾞ(VRAM->ﾃﾞｰﾀﾓｼﾞｭｰﾙ化)
	long				lVramSize[2];			///< VRAMサイズ
	long				lIndexOffset;			///< ｱﾄﾞﾚｽINDEX-OFFSET値
	PPANEL_DLOG_RUN		pDlog;					///< ﾃﾞｰﾀﾛｸﾞ情報
	PPANEL_ALARM_RUN	pAlarm;					///< ｱﾗｰﾑ情報
} PANEL_SHARE_DATA, *PPANEL_SHARE_DATA;


#pragma pack()
