// ==========================================================================
// @(h) StructLineDraw.h 

// @(s)
// オムロン NSシリーズ専用
// 連続線描画部品用ヘッダーファイル
//				 
// 作成     2005.01.17 (RUNﾊﾞｰｼﾞｮﾝ V6.2 S.Okui)

// 修正履歴
// 2005.01.17 S.Okui	新規作成

#pragma pack(2)

/////////////////////////////////////////////////////////////////////////
///	共通ヘッダに入れるべき物
/////////////////////////////////////////////////////////////////////////
#define	MY_VERSION			300					///< NS Ver3.00
#define NAM_DEFFILE			_T("LineDraw.Def")

#ifdef _UNICODE
#define CHAR_SIZE 1	//UNICODE
#else
#define CHAR_SIZE 2	//MBCS
#endif

// 連続線の最大値
#define MAX_LINE_DRAW		128			///< 頂点の最大数

// 図形形式
#define LDRAW_TYPE_POINT	0			///< 頂点指定
#define LDRAW_TYPE_ANGLE	1			///< 長さ／角度指定

//////////////////////////////////////////////////////////////////////////////
///  連続線描画部品構造体(BLDR)
typedef struct _PANEL_LINE_DRAW{
	WORD	wStructSize;				///< _PANEL_LINE_DRAW構造体のｻｲｽﾞ
	WCHAR	szComment[MAX_COMMENT+1];	///< 部品ｺﾒﾝﾄ
	BYTE	ucShapeType;				///< 図形形式
										///<	0:連続直線(頂点指定),1:連続直線(長さ/角度指定)
	BYTE	ucLineWidth;				///< 線幅(0～8)
	BYTE	ucLineType;					///< 線種
										///<	0:実線,1:点線,2:破線,3:1点鎖線,4:2点鎖線
	BYTE	ucValidUse;					///< 座標有効数の指定有無
										///<	0:無し.1:有り
	short	nCnt;						///< 頂点の数
	BYTE	ucPosMagniType;				///< 座標の倍率指定方法
										///<	0:等倍(倍率変換不要),1:1倍以上,2:1倍未満
	BYTE	ucLenMagniType;				///< 長さの倍率指定方法
										///<	0:等倍(倍率変換不要),1:1倍以上,2:1倍未満
	unsigned short	wPosMagnification;	///< 座標の倍率
	unsigned short	wLenMagnification;	///< 長さの倍率
	ADDRESS_NUM		addrLineColor;		///< 線の色番号または線の色を指定するアドレス
	ADDRESS_NUM		addrPointValid;		///< 有効座標数のアドレス
	ADDRESS_NUM		addrFirstPoint;		///< 座標先頭アドレス

} PANEL_LINE_DRAW, *PPANEL_LINE_DRAW;


//////////////////////////////////////////////////////////////////////////////
///  連続線描画部品構造体(RUN)
typedef struct _PANEL_LINE_DRAW_RUN {
	WORD	wStructSize;				///< _PANEL_LINE_DRAW構造体のｻｲｽﾞ
	WCHAR	szComment[MAX_COMMENT+1];	///< 部品ｺﾒﾝﾄ
	BYTE	ucShapeType;				///< 図形形式
										///<	0:連続直線(頂点指定),1:連続直線(長さ/角度指定)
	BYTE	ucLineWidth;				///< 線幅(0～8)
	BYTE	ucLineType;					///< 線種
										///<	0:実線,1:点線,2:破線,3:1点鎖線,4:2点鎖線
	BYTE	ucValidUse;					///< 座標有効数の指定有無
										///<	0:無し.1:有り
	short	nCnt;						///< 頂点の数
	BYTE	ucPosMagniType;				///< 座標の倍率指定方法
										///<	0:等倍(倍率変換不要),1:1倍以上,2:1倍未満
	BYTE	ucLenMagniType;				///< 長さの倍率指定方法
										///<	0:等倍(倍率変換不要),1:1倍以上,2:1倍未満
	unsigned short	wPosMagnification;	///< 座標の倍率
	unsigned short	wLenMagnification;	///< 長さの倍率
	ADDRESS_NUM		addrLineColor;		///< 線の色番号または線の色を指定するアドレス
	ADDRESS_NUM		addrPointValid;		///< 有効座標数のアドレス
	ADDRESS_NUM		addrFirstPoint;		///< 座標先頭アドレス

	// === 以下RUN用情報 ======================================================
	unsigned short bInit		: 1;	///< 初期フラグ(1=初期状態)
	unsigned short bReDraw		: 1;	///< 再描画フラグ(1=再描画必要)
	unsigned short bDisp		: 1;	///< 表示中フラグ(1=表示中)
	unsigned short bChanged		: 1;	///< 変更有無フラグ(1=変化有り)
	unsigned short nOverlap		: 2;	///< 自部品以外の重なり再描画
	unsigned short fff			: 10;	///< 予約(0固定)
	NUM_NUM_RUN		numrLineColor;		///< 線の色番号または線の色を指定するアドレス
	NUM_NUM_RUN		numrPointValid;		///< 有効座標数のアドレス
	NUM_NUM_RUN		numrFirstPoint;		///< 座標先頭アドレス
	WORD			wDrawCnt;			///< 描画する座標数
	WORD			*pwDrawData;		///< 描画データ領域
	WORD			*pwGetData;			///< モニタ結果取得領域

} PANEL_LINE_DRAW_RUN, *PPANEL_LINE_DRAW_RUN;



/////////////////////////////////////////////////////////////////////////
// コマンド処理関数
long LDR_PartsDataRead( LPVOID pHandle, FILE *fp );
long LDR_PartsDataInit( LPVOID pHandle );
long LDR_PartsDataQuit( LPVOID pHandle );
void LDR_PartsDeviceInit( LPVOID pHandle );
void LDR_PartsLocalInit( LPVOID pHandle );
long LDR_PartsDataGet( LPVOID pHandle );

#ifndef _LINUX
// 描画関連
BOOL DrawNormal ( void* pHandle, int wParam, void* lParam, void* pResult);
BOOL DrawChange ( void* pHandle, int wParam, void* lParam, void* pResult);
BOOL DrawOverlap( void* pHandle, int wParam, void* lParam, void* pResult);
BOOL DrawParts( void* pHandle, void* lParam, PPANEL_LINE_DRAW_RUN pMem);

#endif
// =========================  RUN  ↑====================================== //

#pragma pack()
