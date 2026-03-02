/// LGraph.h
///
/// 折れ線グラフグループ情報
///

#ifndef _PNLLGRAPH
#define _PNLLGRAPH 1
#ifdef LGRAPH_RUN
#else
#include "pnlcomm.h"
#endif

///***** 定義 *****///
#ifdef _LINUX
#define LGRAPH_PATH 				"/fr1"
#endif /* _LINUX */
#define LGRAPH_PATH_FNAME			_T("LGraph.cfg")

#define LGRAH_HEADCHAR_SIZE			6					///"LGRAPH"
#define MAX_LGRAPH_GROUP			16					/// 最大ｸﾞﾙｰﾌﾟ数
#define MAX_LINES					256					/// 最大本数
#define MAX_GROUP_NAME				32					/// 最大ｸﾞﾙｰﾌﾟ名文字数

///***** マクロ *****///
#define LGRAPH_MEM_ALLOC( n, s )	calloc( n, s );
#define LGRAPH_MEM_FREE( p )		if( p ){ free( p ); p = NULL; }
#define LGRAPH_NUMTYPE_1WORD( n )	( n == 0 || n == 1 || n == 4 || n == 6 || n == 8 )				///格納形式1ﾜｰﾄﾞ
#define LGRAPH_NUMTYPE_2WORD( n )	( n == 2 || n == 3 || n == 5 || n == 7 || n == 9 || n == 10 )	///格納形式2ﾜｰﾄﾞ

///***** 折れ線グラフグループ情報要求 *****///
#define	LGRAPH_COMMAND_INIT				0
#define	LGRAPH_COMMAND_QUIT				1
#define	LGRAPH_COMMAND_SAVE				2
#define	LGRAPH_COMMAND_LOAD				3
#define	LGRAPH_COMMAND_CLEAR			4
#define	LGRAPH_COMMAND_UPDATE			5
#define	LGRAPH_COMMAND_GET_GROUPINFO	6
#define	LGRAPH_COMMAND_GET_LINEINFO		7

///***** 明示的な未使用 *****///
#define	LGRAPH_NOT_USE					0

///***** $Lアクセスモード *****///
#define LGRAPH_ACCESS_LOAD				0
#define LGRAPH_ACCESS_SAVE				1

///***** $L操作モード *****///
#define	LGRAPH_MEM_HEAD					0
#define	LGRAPH_MEM_GROUP				1
#define	LGRAPH_MEM_DATA					2

#pragma pack(2)

#define MAX_GROUPCNT 16
#define MAX_LINECNT  256
#define MAX_CAPACITY 300000
#define MAX_GROUPNAME 32

///***** 折れ線グラフグループ履歴ヘッダ(BLD) *****///
typedef struct _PANEL_SAVEGRAPH_HEAD{
	WORD			wVersion;	/// ﾊﾞｰｼﾞｮﾝ
	WORD			wNum;		/// ｸﾞﾙｰﾌﾟ数
} PANEL_SAVEGRAPH_HEAD, *PPANEL_SAVEGRAPH_HEAD;

///***** 折れ線グラフグループ履歴ヘッダ(RUN) *****///
typedef struct _PANEL_SAVEGRAPH_HEAD_RUN{
	WORD			wVersion;	/// ﾊﾞｰｼﾞｮﾝ
	WORD			wNum;		/// ｸﾞﾙｰﾌﾟ数
} PANEL_SAVEGRAPH_HEAD_RUN, *PPANEL_SAVEGRAPH_HEAD_RUN;

///***** 折れ線グラフグループ履歴グループ(BLD) *****///
typedef struct _PANEL_SAVEGRAPH_GROUP{
#ifdef _UNICODE	
    TCHAR	             szGroupName[(MAX_GROUP_NAME+1)];	    //   ｸﾞﾙｰﾌﾟ名
#else
	TCHAR	             szGroupName[(MAX_GROUP_NAME+1)*2];	    //   ｸﾞﾙｰﾌﾟ名
#endif
	WORD			wLineCnt;							/// 線の数
	WORD			wMonitor;							/// ﾓﾆﾀ点数
	long			lHistory;							/// 履歴数
	WORD			wNumType;							/// 格納形式
	WORD			wNum;								/// ｸﾞﾙｰﾌﾟ番号
	unsigned short	nDrawOver:1;							/// 範囲外の値を描画する
														///  0:しない 1:する
	unsigned short	nTrigger:1;							/// 一括読出しを行う
														///  0:しない 1:する
	unsigned short	nClear:1;							/// 指定アドレスON時に履歴をクリアする
														///  0:しない 1:する
	unsigned short	xxx:13;								/// 予約
	ADDRESS_NUM		addrTrigger;							/// 一括読出ﾄﾘｶﾞｱﾄﾞﾚｽ
	ADDRESS_NUM		addrComplete;							/// 一括読出完了通知ｱﾄﾞﾚｽ
	ADDRESS_NUM		addrClearHistory;						/// 履歴ｸﾘｱﾄﾘｶﾞｱﾄﾞﾚｽ
} PANEL_SAVEGRAPH_GROUP, *PPANEL_SAVEGRAPH_GROUP;

///***** 折れ線グラフグループ履歴グループ(RUN) *****///
typedef struct _PANEL_SAVEGRAPH_GROUP_RUN{
	WCHAR			szGroupName[MAX_GROUP_NAME + 1];	/// ｸﾞﾙｰﾌﾟ名
	WORD			wLineCnt;							/// 線の数
	WORD			wMonitor;							/// ﾓﾆﾀ点数
	long			lHistory;							/// 履歴数
	WORD			wNumType;							/// 格納形式
	WORD			wNum;								/// ｸﾞﾙｰﾌﾟ番号
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nDrawOver:1;						/// 範囲外の値を描画する
														///  0:しない 1:する
	unsigned short	nTrigger:1;							/// 一括読出しを行う
														///  0:しない 1:する
	unsigned short	nClear:1;							/// 指定アドレスON時に履歴をクリアする
														///  0:しない 1:する
	unsigned short	xxx:13;								/// 予約
#else /* SH系 (上位から)*/
	unsigned short	xxx:13;								/// 予約
	unsigned short	nClear:1;							/// 指定アドレスON時に履歴をクリアする
														///  0:しない 1:する
	unsigned short	nTrigger:1;							/// 一括読出しを行う
														///  0:しない 1:する
	unsigned short	nDrawOver:1;						/// 範囲外の値を描画する
														///  0:しない 1:する
#endif /* CPU_BIGEND */
	ADDRESS_NUM		addrTrigger;						/// 一括読出ﾄﾘｶﾞｱﾄﾞﾚｽ
	ADDRESS_NUM		addrComplete;						/// 一括読出完了通知ｱﾄﾞﾚｽ
	ADDRESS_NUM		addrClearHistory;					/// 履歴ｸﾘｱﾄﾘｶﾞｱﾄﾞﾚｽ

	///RUN ->
	long			lPos;								/// 最新履歴ﾃﾞｰﾀ位置
														///  -1:ﾃﾞｰﾀ無し 0>=:ﾃﾞｰﾀ有り
	short			nRing;								/// ﾘﾝｸﾞﾌﾗｸﾞ
														///  0:ﾘﾝｸﾞしていない 1:ﾘﾝｸﾞしている
} PANEL_SAVEGRAPH_GROUP_RUN, *PPANEL_SAVEGRAPH_GROUP_RUN;


///***** 折れ線グラフ線拡張情報(BLD) *****///
typedef struct _PARTS_LGLINE_OPTION {
	WORD			wStructSize;						/// PARTS_LGLINE_OPTION構造体のｻｲｽﾞ
	unsigned short	nIndirectDisp:1;					/// ｸﾞﾗﾌ表示を指定ｱﾄﾞﾚｽと連動する
	unsigned short	nIndirectOverlap:1;					/// 間接指定時の動作
	unsigned short	xxx:14;								/// 予約
	BYTE			nNormalColHistory;					/// 履歴ｸﾞﾗﾌ通常色
	BYTE			nOutColHistory;						/// 履歴ｸﾞﾗﾌ範囲外色
	ADDRESS_NUM		addrIndirectOverlap;				/// 履歴ｸﾞﾗﾌ表示間接指定ｱﾄﾞﾚｽ
	ADDRESS_NUM		addrIndirectDisp;					/// ｸﾞﾗﾌ表示連動ｱﾄﾞﾚｽ

} PARTS_LGLINE_OPTION, *PPARTS_LGLINE_OPTION;


///***** 折れ線グラフ線拡張情報(RUN) *****///
typedef struct _PARTS_LGLINE_OPTION_RUN {
	WORD			wStructSize;						/// PARTS_LGLINE_OPTION構造体のｻｲｽﾞ
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nIndirectDisp:1;					/// ｸﾞﾗﾌ表示を指定ｱﾄﾞﾚｽと連動する
	unsigned short	nIndirectOverlap:1;					/// 間接指定時の動作
	unsigned short	xxx:14;								/// 予約
#else /* SH系 (上位から)*/
	unsigned short	xxx:14;								/// 予約
	unsigned short	nIndirectOverlap:1;					/// 間接指定時の動作
	unsigned short	nIndirectDisp:1;					/// ｸﾞﾗﾌ表示を指定ｱﾄﾞﾚｽと連動する
#endif /* CPU_BIGEND */
	BYTE			nNormalColHistory;					/// 履歴ｸﾞﾗﾌ通常色
	BYTE			nOutColHistory;						/// 履歴ｸﾞﾗﾌ範囲外色
	ADDRESS_NUM		addrIndirectOverlap;				/// 履歴ｸﾞﾗﾌ表示間接指定ｱﾄﾞﾚｽ
	ADDRESS_NUM		addrIndirectDisp;					/// ｸﾞﾗﾌ表示連動ｱﾄﾞﾚｽ

	///RUN ->
	NUM_NUM_RUN		numrIndirectOverlap;				/// 履歴ｸﾞﾗﾌ表示間接指定ｱﾄﾞﾚｽ
	NUM_NUM_RUN		numrIndirectDisp;					/// ｸﾞﾗﾌ表示連動ｱﾄﾞﾚｽ

} PARTS_LGLINE_OPTION_RUN, *PPARTS_LGLINE_OPTION_RUN;

///***** 折れ線グラフ線情報(BLD) *****///
typedef struct _PARTS_LGLINE {
	ADDRESS_NUM		addressStart;						/// 先頭ｱﾄﾞﾚｽ

    unsigned short	nMin	:1;							/// 最小値を間接指定する
    unsigned short	nMax	:1;							/// 最大値を間接指定する
	unsigned short	nStyle : 4;							/// 線の種類
														///  0:実線 1:点線 2:破線 3:一点鎖線 4:二点鎖線
	unsigned short	nStepDraw	:1;
	unsigned short	nMarkerType	:3;
	unsigned short	nLineOption	:1;						/// 拡張情報有無(Ver6.4以降有り)
														///  0:無し 1:有り
    unsigned short	aaa          :5;					/// 予約(0固定)
	ADDRESS_NUM		addressMin;							/// 最小値
	ADDRESS_NUM		addressMax;							/// 最大値

	BYTE			nNormalCol;							/// 通常の色
	BYTE			nOutCol;							/// 範囲外の色
	unsigned short	nOffset;
	unsigned short	nMarkerCol;
	unsigned short	nMarkerSize;

#ifndef LGRAPH_RUN
	PPARTS_LGLINE_OPTION pLineOption;
#endif
} PARTS_LGLINE, *PPARTS_LGLINE;

///***** 折れ線グラフ線情報(RUN) *****///
typedef struct _PARTS_LGLINE_RUN {
	ADDRESS_NUM		addressStart;						/// 先頭ｱﾄﾞﾚｽ

#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short	nMin	:1;							/// 最小値を間接指定する
    unsigned short	nMax	:1;							/// 最大値を間接指定する
	unsigned short	nStyle : 4;							/// 線の種類
														///  0:実線 1:点線 2:破線 3:一点鎖線 4:二点鎖線
	unsigned short	nStepDraw	:1;
	unsigned short	nMarkerType	:3;
	unsigned short	nLineOption	:1;						/// 拡張情報有無(Ver6.4以降有り)
														///  0:無し 1:有り
    unsigned short aaa          :5;						/// 予約(0固定)
#else /* SH系 (上位から)*/
    unsigned short	aaa          :5;					/// 予約(0固定)
	unsigned short	nLineOption	:1;						/// 拡張情報有無(Ver6.4以降有り)
														///  0:無し 1:有り
	unsigned short	nMarkerType	:3;
	unsigned short	nStepDraw	:1;
	unsigned short	nStyle : 4;							/// 線の種類
    unsigned short	nMax	:1;							/// 最大値を間接指定する
    unsigned short	nMin	:1;							/// 最小値を間接指定する
#endif /* CPU_BIGEND */
	ADDRESS_NUM		addressMin;							/// 最小値
	ADDRESS_NUM		addressMax;							/// 最大値

	BYTE			nNormalCol;							/// 通常の色
	BYTE			nOutCol;							/// 範囲外の色
	unsigned short	nOffset;
	unsigned short	nMarkerCol;
	unsigned short	nMarkerSize;

	NUM_NUM_RUN		numrStart;
	NUM_NUM_RUN		numrMin;
	NUM_NUM_RUN		numrMax;
	long			lBufferSize;						/// pBufferのバイト数
	void			*pBuffer;
	PPARTS_LGLINE_OPTION_RUN pLineOption;					/// 線拡張情報のﾎﾟｲﾝﾀ

} PARTS_LGLINE_RUN, *PPARTS_LGLINE_RUN;


///***** 折れ線グラフグループ管理情報 *****///
#ifdef LGRAPH_RUN
typedef struct _PANEL_LGRAPH_GROUP{
	PPANEL_SAVEGRAPH_GROUP_RUN 	pGroup;					/// 折れ線ｸﾞﾗﾌｸﾞﾙｰﾌﾟ情報のﾎﾟｲﾝﾀ
	PPARTS_LGLINE_RUN			pLgline;				/// 線情報のﾎﾟｲﾝﾀ.登録されている線の数分領域を確保する
	PPARTS_LGLINE_OPTION_RUN	pLglineOption;			/// 線拡張情報のﾎﾟｲﾝﾀ.登録されている線の数分領域を確保する
} PANEL_LGRAPH_GROUP, *PPANEL_LGRAPH_GROUP;
#else
typedef struct _PANEL_LGRAPH_GROUP {
	PANEL_SAVEGRAPH_GROUP*    pGroup;	              //  折れ線グラフグループ情報のポインタ
	PARTS_LGLINE*	          pLgline[MAX_LINECNT];	          //  線情報のポインタ
    PARTS_LGLINE_OPTION*	  pLglineOption[MAX_LINECNT];	  //  線拡張情報のポインタ

} PANEL_LGRAPH_GROUP;
#endif

///***** 折れ線グラフグループ情報要求付加パラメータ/結果 *****///
typedef struct _PANEL_LGRAPH_PARAM{
	WORD			wGroup;								/// ｸﾞﾙｰﾌﾟ番号
	WORD			wLine;								/// 線番号
	long			lIndex;								/// ﾃﾞｰﾀ位置
	unsigned short	nMode;								/// ﾓｰﾄﾞ
														///  LGRAPH_MEM_HEAD		: ﾍｯﾀﾞ情報ｱｸｾｽ
														///  LGRAPH_MEM_GROUP		: ｸﾞﾙｰﾌﾟ情報ｱｸｾｽ
														///  LGRAPH_MEM_DATA		: ｸﾞﾗﾌﾃﾞｰﾀｱｸｾｽ
	void*			pData;								/// ﾃﾞｰﾀ
														///  ｸﾞﾙｰﾌﾟ情報のﾎﾟｲﾝﾀ
														///  ｸﾞﾗﾌﾃﾞｰﾀのﾎﾟｲﾝﾀ
														///  ｸﾞﾗﾌﾃﾞｰﾀのﾎﾟｲﾝﾀﾃｰﾌﾞﾙ

} PANEL_LGRAPH_PARAM, *PPANEL_LGRAPH_PARAM;


/*****************************************************************************/
/* Endian変換 */
typedef struct _PANEL_SAVEGRAPH_HEAD_END{
	WORD			wVersion;							/// ﾊﾞｰｼﾞｮﾝ
	WORD			wNum;								/// ｸﾞﾙｰﾌﾟ数
} PANEL_SAVEGRAPH_HEAD_END, *PPANEL_SAVEGRAPH_HEAD_END;

typedef struct _PANEL_SAVEGRAPH_GROUP_END{
	WCHAR			szGroupName[MAX_GROUP_NAME + 1];	/// ｸﾞﾙｰﾌﾟ名
	WORD			wLineCnt;							/// 線の数
	WORD			wMonitor;							/// ﾓﾆﾀ点数
	long			lHistory;							/// 履歴数
	WORD			wNumType;							/// 格納形式
	WORD			wNum;								/// ｸﾞﾙｰﾌﾟ番号
	short			nBitFld1;	
	ADDRESS_NUM		addrTrigger;						/// 一括読出ﾄﾘｶﾞｱﾄﾞﾚｽ
	ADDRESS_NUM		addrComplete;						/// 一括読出完了通知ｱﾄﾞﾚｽ
	ADDRESS_NUM		addrClearHistory;					/// 履歴ｸﾘｱﾄﾘｶﾞｱﾄﾞﾚｽ
} PANEL_SAVEGRAPH_GROUP_END, *PPANEL_SAVEGRAPH_GROUP_END;

typedef struct _PARTS_LGLINE_OPTION_END {
	WORD			wStructSize;						/// PARTS_LGLINE_OPTION構造体のｻｲｽﾞ
	short			nBitFld1;
	BYTE			nNormalColHistory;					/// 履歴ｸﾞﾗﾌ通常色
	BYTE			nOutColHistory;						/// 履歴ｸﾞﾗﾌ範囲外色
	ADDRESS_NUM		addrIndirectOverlap;				/// 履歴ｸﾞﾗﾌ表示間接指定ｱﾄﾞﾚｽ
	ADDRESS_NUM		addrIndirectDisp;					/// ｸﾞﾗﾌ表示連動ｱﾄﾞﾚｽ

} PARTS_LGLINE_OPTION_END, *PPARTS_LGLINE_OPTION_END;

typedef struct _PARTS_LGLINE_END {
	ADDRESS_NUM		addressStart;						/// 先頭ｱﾄﾞﾚｽ
	short			nBitFld1;
	ADDRESS_NUM		addressMin;							/// 最小値
	ADDRESS_NUM		addressMax;							/// 最大値
	BYTE			nNormalCol;							/// 通常の色
	BYTE			nOutCol;							/// 範囲外の色
	unsigned short	nOffset;
	unsigned short	nMarkerCol;
	unsigned short	nMarkerSize;
} PARTS_LGLINE_END, *PPARTS_LGLINE_END;


#pragma pack()

///***** プロトタイプ *****///
BOOL LGraphInit( void* pHandle );
BOOL LGraphQuit( void* pHandle );
BOOL LGraphMemAccess( void* pHandle, WORD wGroup, WORD wLine, long lIndex, short nAccess, short nMode, void* pData );
BOOL LGraphMemUpdate( void* pHandle, WORD wGroup, WORD wLine, void** pData );
BOOL LGraphMemClear( void* pHandle, WORD wGroup );
BOOL LGraphGetGroupInfo( void* pHandle, WORD wGroup, PPANEL_SAVEGRAPH_GROUP_RUN	pGroup );
BOOL LGraphGetLineInfo( void* pHandle, WORD wGroup, WORD wLine, PPARTS_LGLINE_RUN pLgline, PPARTS_LGLINE_OPTION_RUN pLglineOption );

#endif /* _PNLLGRAPH */
