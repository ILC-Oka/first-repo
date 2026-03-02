// ==========================================================================
// @(h) StructMBLalarm.h 

// @(s)
// アラーム制御機能用ヘッダーファイル
//				 
// 作成     2006.07.21 (s.okui)

// 修正履歴
// 2006.07.21 s.okui	新規作成


#pragma pack(2)

/**
 *	prototype
 **/

long		MBLLoadAlarm( void* pHandle, void* pAlmCtrl, FILE* fp );
void		MBLSetAddressAlarm( void* pHandle, void* pData, short nSynchronized, short nType );
MBLRESULT	MBLFuncAlarm( void* pHandle, WORD wType, void* pData, short nSynchronized );
void*		MBLAllocAlarm( void* pHandle );
void		MBLFreeAlarm( void* pHandle, void* pData );


/**
 *	define
 **/

enum MBL_ALARM_ACTION{
	MBL_ALARM_CLEAR = 0,						// クリア
	MBL_ALARM_SAVE,								// 保存
	MBL_ALARM_HOME,								// ホーム
	MBL_ALARM_END,								// エンド
	MBL_ALARM_NEXT,								// 次へ
	MBL_ALARM_PREV,								// 前へ	
	MBL_ALARM_SORTTIMEUP,						// 日付の新しい順に表示
	MBL_ALARM_SORTTIMEDOWN,						// 日付の古い順に表示	
	MBL_ALARM_SORTPRIOLITYUP,					// 優先度の高い順に表示
	MBL_ALARM_SORTPRIOLITYDOWN,					// 優先度の低い順に表示
	MBL_ALARM_SORTOCCURUP,						// 発生頻度の高い順に表示
	MBL_ALARM_SORTOCCURDOWN,					// 発生頻度の低い順に表示
	MBL_ALARM_CONFIRM,							// 確認
	MBL_ALARM_DELETE,							// 削除
	MBL_ALARM_ALLCONFIRM,						// 全てのアラームを確認
	MBL_ALARM_CANCEL,							// 全てのアラームの確認を削除
	MBL_ALARM_DIPSCHANGE,						// 表示種別切換
	MBL_ALARM_PRINT,							// 印刷
};

/**
 *	structure
 **/

/*** アラーム制御情報構造体 (10byte) ***/
typedef struct _PANEL_MULTIFUNC_ALARMCTRL{
	WORD			wStructSize;				// 本構造体のサイズ
	WORD			wAction;					// 動作
	WORD			wPartsID;					// 制御対象部品のID
	unsigned short	xxx;						// 予約
	unsigned short	xxx2;						// 予約
}PANEL_MULTIFUNC_ALARMCTRL, *PPANEL_MULTIFUNC_ALARMCTRL;


/*** アラーム制御機能構造体(RUN) ***/
typedef struct _PANEL_MULTIFUNC_ALARMCTRL_RUN{
	WORD			wStructSize;				// 本構造体のサイズ
	WORD			wAction;					// 動作
	WORD			wPartsID;					// 制御対象部品のID
	unsigned short	xxx;						// 予約
	unsigned short	xxx2;						// 予約
}PANEL_MULTIFUNC_ALARMCTRL_RUN, *PPANEL_MULTIFUNC_ALARMCTRL_RUN;


/*** アラーム制御機能構造体(ENDIAN) ***/
typedef struct _PANEL_MULTIFUNC_ALARMCTRL_END{
	WORD			wStructSize;				// 本構造体のサイズ
	WORD			wAction;					// 動作
	WORD			wPartsID;					// 制御対象部品のID
	unsigned short	xxx;						// 予約
	unsigned short	xxx2;						// 予約
}PANEL_MULTIFUNC_ALARMCTRL_END, *PPANEL_MULTIFUNC_ALARMCTRL_END;


#pragma pack()
