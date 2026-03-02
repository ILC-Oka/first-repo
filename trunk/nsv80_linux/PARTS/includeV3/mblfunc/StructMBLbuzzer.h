// ==========================================================================
// @(h) StructMBLbuzzer.h 

// @(s)
// ブザー停止用ヘッダーファイル
//				 
// 作成     2006.07.21 (s.okui)

// 修正履歴
// 2006.07.21 s.okui	新規作成

#pragma pack(2)

/**
 *	prototype
 **/

long		MBLLoadBuzzer( void* pHandle, void* pBuzzer, FILE* fp );
void		MBLSetAddressBuzzer( void* pHandle, void* pData, short nSynchronized, short nType );
MBLRESULT	MBLFuncBuzzer( void* pHandle, WORD wType, void* pData, short nSynchronized );
void*		MBLAllocBuzzer( void* pHandle );
void		MBLFreeBuzzer( void* pHandle, void* pData );


/**
 *	define
 **/
enum MBL_BUZZER_ACTION{
	MBL_BUZZER_ACTION_STOP = 0,					// 停止
	MBL_BUZZER_ACTION_BUZZER1,					// 連続
	MBL_BUZZER_ACTION_BUZZER2,					// 短音
	MBL_BUZZER_ACTION_BUZZER3,					// 長音
};


/**
 *	structure
 **/

/*** ブザー機能情報構造体 (4byte) ***/
typedef struct _PANEL_MULTIFUNC_BUZZER{
	WORD			wStructSize;				// 本構造体サイズ
	WORD			wAction;					// 動作
}PANEL_MULTIFUNC_BUZZER, *PPANEL_MULTIFUNC_BUZZER;


/*** ブザー停止機能構造(RUN) ***/
typedef struct _PANEL_MULTIFUNC_BUZZER_RUN{
	WORD			wStructSize;				// 本構造体サイズ
	WORD			wAction;					// 動作
}PANEL_MULTIFUNC_BUZZER_RUN, *PPANEL_MULTIFUNC_BUZZER_RUN;


/*** ブザー停止機能構造(ENDIAN) ***/
typedef struct _PANEL_MULTIFUNC_BUZZER_END{
	WORD			wStructSize;				// 本構造体サイズ
	WORD			wAction;					// 動作
}PANEL_MULTIFUNC_BUZZER_END, *PPANEL_MULTIFUNC_BUZZER_END;

#pragma pack()
