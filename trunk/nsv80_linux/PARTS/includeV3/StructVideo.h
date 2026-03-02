// ==========================================================================
// @(h) StructVideo.h 			Ver 02.00 ( 2001.07.19 T.Shimizu )

// @(s)
// オムロン NSシリーズ専用
// ビデオ部品用ヘッダーファイル
//				 
// ==========================================================================

// 2001.07.19 T.Shimizu	新規作成
// 2001.07.31 T.Shimizu	ビルダ側のヘッダとマージ
// ==========================================================================

#pragma pack(2)

/////////////////////////////////////////////////////////////////////////
//	共通ヘッダに入れるべき物
/////////////////////////////////////////////////////////////////////////
#define	MY_VERSION			300					// NS Ver2.00
#define NAM_DEFFILE			_T("VideoParts.Def")

#define VIDEO_FONT_NAME		_T("Standard")
#define DEMO_BACK_COLOR		7					// Windowsと画面確認用の背景色
#define DEMO_VIDEO_STR		_T("Video %dch\n(%s)")
#define DEMO_NTSC_STR		_T("NTSC")
#define DEMO_PAL_STR		_T("PAL")
#define DEMO_RGB_STR		_T("RGB")

#define VIDEO_INPUT_NTSC	0		// NTSC
#define VIDEO_INPUT_PAL		1		// PAL

// サイズ
#define SIZE_QVGA			0		// QVGA ( 320 X 240 )
#define SIZE_VGA			1		// VGA  ( 640 X 480 )
#define SIZE_SVGA			2		// SVGA ( 800 X 600 )
#define SIZE_XGA			3		// XGA ( 1024 X 768 )

// 周辺枠の色
#define COLOR_BLACK			0
#define COLOR_RED			12
#define COLOR_GREEN			10
#define COLOR_YELLOW		14
#define COLOR_BLUE			9
#define COLOR_PURPLE		176
//#define COLOR_PURPLE		13
#define COLOR_CYAN			11
#define COLOR_WHITE			15
#define COLOR_NON			-1

// ch
#define CH_1				0
#define CH_2				1
#define CH_3				2
#define CH_4				3
#define CH_RGB				2

// 位置
#define POS_LU				0		// 左上 or 分割無し
#define POS_LD				1		// 左下
#define POS_RU				2		// 右上
#define POS_RD				3		// 右下
#define POS_NONDIV			-1		// 位置指定無し（ビデオ表示無し）
#define POS_NEW				100		// 新ボード指定（位置情報無し）


///ビデオ部品設定情報
#define CA001_CH_1			0
#define CA001_CH_2			1
#define CA001_CH_3			2
#define CA001_CH_4			3

#define CA002_CH_1			100
#define CA002_CH_2			101
#define CA002_CH_RGB		102
typedef struct _PANEL_VIDEO_INFO{
	short nCh;									///入力ch選択( 0:1ch 1:2ch 2:RGB )
	BOOL bSize43;								///4:3固定比率( TRUE:有り FALSE:無し )
	double dRateH;								///高さの変化の割合
	double dRateW;								///幅の変換の割合
}PANEL_VIDEO_INFO, *PPANEL_VIDEO_INFO;

// 2ch(RGB付き)ビデオボード表示
#define VIDEO_DISP			100		// CHの表示指定あり

//////////////////////////////////////////////////////////////////////////////
//  ビデオ部品構造体(BLDR)
typedef struct _PANEL_VIDEO_OM {
												// === 一般タブ ===
#ifdef _UNICODE
    TCHAR		szComment[MAX_COMMENT+1];			//  コメント 
#else
    TCHAR		szComment[(MAX_COMMENT+1)*2];		//  コメント 
#endif

    unsigned short nDispSize	: 4;            //  表示サイズ
												//    0:QVGA, 1:VGA, 2:SVGA
    unsigned short nLineOut		: 1;            //  周辺枠有無(0:無 / 1:有)
	unsigned short nSize43		: 1;			//  4:3固定比率
    unsigned short zzz          : 10;           //  予約(0固定)

												// <入力位置>
												//  -1:設定無し
												//   0:分割無し or 左上
												//   1:左下、2:右上、3:右下
	short		nPos1ch;						// 1ch入力位置
	short		nPos2ch;						// 2ch入力位置
	short		nPos3ch;						// 3ch入力位置
	short		nPos4ch;						// 4ch入力位置

												// === 周辺枠タブ ===
												// 周辺枠有無：一般タブ内Bit指定
	short		nLineOutCol;					// 周辺枠色No

												// === 画像位置タブ ===
	short		nXpos1ch;						// 1ch画像取り込み開始ﾄﾞｯﾄ
	short		nYpos1ch;						// 1ch画像取り込み開始ﾗｲﾝ
	short		nXpos2ch;						// 2ch画像取り込み開始ﾄﾞｯﾄ
	short		nYpos2ch;						// 2ch画像取り込み開始ﾗｲﾝ
	short		nXpos3ch;						// 3ch画像取り込み開始ﾄﾞｯﾄ
	short		nYpos3ch;						// 3ch画像取り込み開始ﾗｲﾝ
	short		nXpos4ch;						// 4ch画像取り込み開始ﾄﾞｯﾄ
	short		nYpos4ch;						// 4ch画像取り込み開始ﾗｲﾝ
	short		nSpaceLine[4];					// ｽﾍﾟｰｽﾗｲﾝ数
												//   0:分割無し or 左上
												//   1:左下、2:右上、3:右下
} PANEL_VIDEO_OM, *PPANEL_VIDEO_OM;


//////////////////////////////////////////////////////////////////////////////
//  ビデオ部品構造体(RUN)
typedef struct _PANEL_VIDEO_OM_RUN {
												// === 一般タブ ===
#ifdef _UNICODE
    TCHAR		szComment[MAX_COMMENT+1];			//  コメント 
#else
    TCHAR		szComment[(MAX_COMMENT+1)*2];		//  コメント 
#endif

#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short nDispSize	: 4;            //  表示サイズ
												//    0:QVGA, 1:VGA, 2:SVGA
    unsigned short nLineOut		: 1;            //  周辺枠有無(0:無 / 1:有)
    unsigned short zzz          : 11;           //  予約(0固定)
#else /* SH系 (上位から)*/
    unsigned short zzz          : 11;           //  予約(0固定)
    unsigned short nLineOut		: 1;            //  周辺枠有無(0:無 / 1:有)
    unsigned short nDispSize	: 4;            //  表示サイズ
												//    0:QVGA, 1:VGA, 2:SVGA
#endif /* CPU_BIGEND */

												// <入力位置>
												//  -1:設定無し
												//   0:分割無し or 左上
												//   1:左下、2:右上、3:右下
	short		nPos1ch;						// 1ch入力位置
	short		nPos2ch;						// 2ch入力位置
	short		nPos3ch;						// 3ch入力位置
	short		nPos4ch;						// 4ch入力位置

												// === 周辺枠タブ ===
												// 周辺枠有無：一般タブ内Bit指定
	short		nLineOutCol;					// 周辺枠色No

												// === 画像位置タブ ===
	short		nXpos1ch;						// 1ch画像取り込み開始ﾄﾞｯﾄ
	short		nYpos1ch;						// 1ch画像取り込み開始ﾗｲﾝ
	short		nXpos2ch;						// 2ch画像取り込み開始ﾄﾞｯﾄ
	short		nYpos2ch;						// 2ch画像取り込み開始ﾗｲﾝ
	short		nXpos3ch;						// 3ch画像取り込み開始ﾄﾞｯﾄ
	short		nYpos3ch;						// 3ch画像取り込み開始ﾗｲﾝ
	short		nXpos4ch;						// 4ch画像取り込み開始ﾄﾞｯﾄ
	short		nYpos4ch;						// 4ch画像取り込み開始ﾗｲﾝ
	short		nSpaceLine[4];					// ｽﾍﾟｰｽﾗｲﾝ数
												//   0:分割無し or 左上
												//   1:左下、2:右上、3:右下

	// === 以下RUN用情報 ======================================================
    unsigned short bReDraw		: 1;            //  再描画フラグ
    unsigned short bDelete		: 1;            //  消去フラグ
    unsigned short bDisp		: 1;            //  表示中フラグ
    unsigned short bOverlap		: 1;            //  自部品以外の重なり再描画
    unsigned short bBlinkOn		: 1;            //  再描画フラグ
    unsigned short fff			: 11;           //  予約(0固定)
												// 入力chと有効無効(0:無効, 1:ch1, 2:ch2, 3:ch3, 4:ch4)
	int			chA;							// ４分割表示時の左上(領域A) or 分割なし時の入力Ch
	int			chB;							// ４分割表示時の左下(領域B)の入力Ch
	int			chC;							// ４分割表示時の右上(領域C)の入力Ch
	int			chD;							// ４分割表示時の右下(領域D)の入力Ch
	short		*nFontNum;						// フォント番号 (IPSSDrawCaption用)
	int			nInputType;						// 入力タイプ (ProjectDataより取得する)
} PANEL_VIDEO_OM_RUN, *PPANEL_VIDEO_OM_RUN;

// =========================  RUN  ↓====================================== //


/////////////////////////////////////////////////////////////////////////
//	ラン用関数宣言
long VDO_PartsInfoSet( LPVOID pHandle, FILE *fp );
long VDO_PartsDataInit( LPVOID pHandle );
long VDO_PartsDataQuit( LPVOID pHandle );
void VDO_PartsDeviceInit( LPVOID pHandle );
void VDO_PartsLocalInit( LPVOID pHandle );
long VDO_PartsDataGet( LPVOID pHandle );

#ifndef _LINUX
BOOL DrawNormal ( void* pHandle, int wParam, void* lParam, void* pResult);
BOOL DrawChange ( void* pHandle, int wParam, void* lParam, void* pResult);
BOOL DrawOverlap( void* pHandle, int wParam, void* lParam, void* pResult);
BOOL DrawParts( void* pHandle, void* lParam, PPANEL_VIDEO_OM_RUN pData);
#endif //_LINUX

BOOL EventParts( void* pHandle, int wParam, void* lParam, void* pResult);

// =========================  RUN  ↑====================================== //

/*****************************************************************************/
/* Endian変換 */
typedef struct _PANEL_VIDEO_OM_END {
	TCHAR		szComment[MAX_COMMENT+1];		// コメント 
	short		nBitFld1;						// 表示情報
	short		nPos1ch;						// 1ch入力位置
	short		nPos2ch;						// 2ch入力位置
	short		nPos3ch;						// 3ch入力位置
	short		nPos4ch;						// 4ch入力位置
	short		nLineOutCol;					// 周辺枠色No
	short		nXpos1ch;						// 1ch画像取り込み開始ﾄﾞｯﾄ
	short		nYpos1ch;						// 1ch画像取り込み開始ﾗｲﾝ
	short		nXpos2ch;						// 2ch画像取り込み開始ﾄﾞｯﾄ
	short		nYpos2ch;						// 2ch画像取り込み開始ﾗｲﾝ
	short		nXpos3ch;						// 3ch画像取り込み開始ﾄﾞｯﾄ
	short		nYpos3ch;						// 3ch画像取り込み開始ﾗｲﾝ
	short		nXpos4ch;						// 4ch画像取り込み開始ﾄﾞｯﾄ
	short		nYpos4ch;						// 4ch画像取り込み開始ﾗｲﾝ
	short		nSpaceLine[4];					// ｽﾍﾟｰｽﾗｲﾝ数
} PANEL_VIDEO_OM_END, *PPANEL_VIDEO_OM_END;


#pragma pack()

