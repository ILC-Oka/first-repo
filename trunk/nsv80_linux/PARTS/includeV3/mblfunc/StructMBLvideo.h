// ==========================================================================
// @(h) StructMBLvideo.h 

// @(s)
// ビデオ制御機能用ヘッダーファイル
//				 
// 作成     2006.07.21 (s.okui)

// 修正履歴
// 2006.07.21 s.okui	新規作成

#pragma pack(2)

/**
 *	prototype
 **/

long		MBLLoadVideo( void* pHandle, void* pVideoCtrl, FILE* fp );
void		MBLSetAddressVideo( void* pHandle, void* pData, short nSynchronized, short nType );
MBLRESULT	MBLFuncVideo( void* pHandle, WORD wType, void* pData, short nSynchronized );
void*		MBLAllocVideo( void* pHandle );
void		MBLFreeVideo( void* pHandle, void* pData );
/*2008.09.09 [NSV810]ｼｽﾃﾑﾒﾆｭｰXGA化追加仕様 SHIFT設定のｵﾙﾀﾈｰﾄ化対応*/
BOOL		MBLIsVideoShiftSetting(void* pHandle, void* pData);

/**
 *	define
 **/
#define MBL_VIDEO_LEN_CAPTIONNAME	33

// 動作
enum MBL_VIDEO_ACTION{
	MBL_VIDEO_CAPTURE = 0,						// ビデオキャプチャ
	MBL_VIDEO_CONTROL,							// 画質調整
	MBL_VIDEO_OUTPUT,							// 視覚センサコンソール出力
};

// 画質調整
enum MBL_ADJUST_VIDEO_ACTION{
	ADJUST_VIDEO_CONTRAST = 0,					// 画質調整(輝度)
	ADJUST_VIDEO_BRIGHTNESS,					// 画質調整(明るさ)
	ADJUST_VIDEO_DEPTH,							// 画質調整(色の濃さ)
	ADJUST_VIDEO_TONE,							// 画質調整(色合い)
	ADJUST_VIDEO_RGB,							// 画質調整(RGBゲイン調整)
};

#define ADJUST_VIDEO_RGB_R        11			// RGB_R
#define ADJUST_VIDEO_RGB_G        12			// RGB_G
#define ADJUST_VIDEO_RGB_B        13			// RGB_B


/**
 *	structure
 **/

/*** Video制御機能構造体 (26byte) ***/
typedef struct _PANEL_MULTIFUNC_VIDEOCTRL{
	WORD			wStructSize;				// 本構造体サイズ
	WORD			wCtrlType;					// ビデオ制御種別
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nType:1;					// キャプチャ時更新する
	unsigned short	nPosLT:1;					// 左上キャプチャ有り
	unsigned short	nPosLB:1;					// 左下キャプチャ有無
	unsigned short	nPosRT:1;					// 右上キャプチャ有無
	unsigned short	nPosRB:1;					// 右下キャプチャ有無
	unsigned short	zzz:11;						// 予約
#else
	unsigned short	zzz:11;						// 予約
	unsigned short	nPosRB:1;					// 右下キャプチャ有無
	unsigned short	nPosRT:1;					// 右上キャプチャ有無
	unsigned short	nPosLB:1;					// 左下キャプチャ有無
	unsigned short	nPosLT:1;					// 左上キャプチャ有り	
	unsigned short	nType:1;					// キャプチャ時更新する
#endif
	short			nOption1;					// 画質調整 調整項目
	short			nOption2;					// 画質調整 調整量
	WCHAR*			pszFileLT;					// 左上ファイル名ポインタ
	WCHAR*			pszFileLB;					// 左下ファイル名ポインタ
	WCHAR*			pszFileRT;					// 右上ファイル名ポインタ
	WCHAR*			pszFileRB;					// 右下ファイル名ポインタ
}PANEL_MULTI_FUNC_VIDEOCTRL, *PPANEL_MULTI_FUNC_VIDEOCTRL;


/*** Video制御機能構造体(RUN) ***/
typedef struct _PANEL_MULTIFUNC_VIDEOCTRL_RUN{
	WORD			wStructSize;				// 本構造体サイズ
	WORD			wCtrlType;					// ビデオ制御種別
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nType:1;					// キャプチャ時更新する
	unsigned short	nPosLT:1;					// 左上キャプチャ有り
	unsigned short	nPosLB:1;					// 左下キャプチャ有無
	unsigned short	nPosRT:1;					// 右上キャプチャ有無
	unsigned short	nPosRB:1;					// 右下キャプチャ有無
	unsigned short	zzz:11;						// 予約
#else
	unsigned short	zzz:11;						// 予約
	unsigned short	nPosRB:1;					// 右下キャプチャ有無
	unsigned short	nPosRT:1;					// 右上キャプチャ有無
	unsigned short	nPosLB:1;					// 左下キャプチャ有無
	unsigned short	nPosLT:1;					// 左上キャプチャ有り	
	unsigned short	nType:1;					// キャプチャ時更新する
#endif
	short			nOption1;					// 画質調整 調整項目
	short			nOption2;					// 画質調整 調整量
	TCHAR*			pszFileLT;					// 左上ファイル名ポインタ
	TCHAR*			pszFileLB;					// 左下ファイル名ポインタ
	TCHAR*			pszFileRT;					// 右上ファイル名ポインタ
	TCHAR*			pszFileRB;					// 右下ファイル名ポインタ
}PANEL_MULTIFUNC_VIDEOCTRL_RUN, *PPANEL_MULTIFUNC_VIDEOCTRL_RUN;


/*** Video制御機能構造体(ENDIAN) ***/
typedef struct _PANEL_MULTIFUNC_VIDEOCTRL_END{
	WORD			wStructSize;				// 本構造体サイズ
	WORD			wCtrlType;					// ビデオ制御種別
	short			nBitFld1;
	short			nOption1;					// 画質調整 調整項目
	short			nOption2;					// 画質調整 調整量	
	WCHAR*			pszFileLT;					// 左上ファイル名ポインタ
	WCHAR*			pszFileLB;					// 左下ファイル名ポインタ
	WCHAR*			pszFileRT;					// 右上ファイル名ポインタ
	WCHAR*			pszFileRB;					// 右下ファイル名ポインタ
}PANEL_MULTIFUNC_VIDEOCTRL_END, *PPANEL_MULTIFUNC_VIDEOCTRL_END;


#pragma pack()
