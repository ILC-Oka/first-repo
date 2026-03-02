/*==============================================================================*/
/* Copyright(C) INTERNATIONAL LABORATORY CORPORATION 2007, All Rights Reserved. */
/*==============================================================================*/
#ifndef _RDSTATE_H_
#define _RDSTATE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "rduser.h"

/*
 *  ■ライブラリバージョン情報
 */

/* 現バージョン定義 */
/* ↓↓↓↓ バージョン変更時に修正 ↓↓↓↓ */
/* Ver 1.10.000 */
#define RD_VER_MAJOR_NO     0x01
#define RD_VER_MINOR_NO     0x30
#define RD_VER_BUGFIX_NO    0x000
/* ↑↑↑↑ バージョン変更時に修正 ↑↑↑↑ */

/* 現バージョン取得用定義 */
#define RD_VERSION_NO       ((RD_VER_MAJOR_NO << 20) | (RD_VER_MINOR_NO << 12) | (RD_VER_BUGFIX_NO))

/* バージョン情報詳細取得用定義 */
#define RD_VER_GET_MAJOR_NO(x)  (( (x) & 0x0ff00000 ) >> 20)
#define RD_VER_GET_MINOR_NO(x)  (( (x) & 0x000ff000 ) >> 12)
#define RD_VER_GET_BUGFIX_NO(x)  ( (x) & 0x00000fff )

/* バージョンサポート情報用定義 */
#define RD_VERSION_SUPPORT_OK   1
#define RD_VERSION_SUPPORT_NG   0


/*
 *  ■イベントハンドラ関数
 */
/* イベントハンドラ関数 RETURN型 */
typedef UINT16 RDST_HDLR_RET;

/* イベントハンドラ関数 返り値 状態維持 */
#define RDST_HDLR_RET_ST_KEEP   ((RDST_HDLR_RET)0x0000)

/* イベントハンドラ関数 返り値 大状態維持 */
#define RDST_ID_SUPERSTATE_KEEP (0x00)

/* イベントハンドラ関数 返り値 作成マクロ */
#define RDST_MAKE_ST_HDLR_RET( lgr_st, st )\
    ( (RDST_HDLR_RET)(((lgr_st) << 8 ) | (st)) )

/* 大状態の抽出 */
#define RDST_GET_SUPER_STATE( hdlr_ret )  ( (RDST_STATE_ID)( 0x00FF & ( (hdlr_ret) >> 8 ) ) )
/* 小状態の抽出 */
#define RDST_GET_STATE( hdlr_ret )   ( (RDST_STATE_ID)( 0x00FF & (hdlr_ret) ) )

/* ハンドラ処理中以外のハンドラNo */
#define RDST_HANDLER_NONE ((INT16)-1)

/*
 *  ■イベント→コマンド変換テーブル
 */
/* イベント→コマンド変換テーブルデータ構造体 */
typedef struct RDSTCmdTbl {
    RDST_EVENT_ID   event;   /* イベントID   */
    UINT32          command; /* コマンド     */
} RDST_CMD_TBL;

/*
 * ■オブジェクト定義
 */
typedef struct RDState {
/*
 * private members
 */
    RDST_STATE_ID   nowSuperSt;                 /* 現在の大状態             */
    RDST_STATE_ID   nowSt;                      /* 現在の小状態             */
    RDST_STATE_ID   numOfSuperSt;               /* 大状態の数               */
    const struct RDStActivity* const* pActivities;    /* アクティビティ情報配列   */
    INT16   nowHdlrNo;                          /* 現在処理中のハンドラNo   */
    INT8    divInfo;                            /* 条件分岐実行情報 */
    INT8    divInfoEntry;                       /* 状態Entry/Exit処理条件分岐実行情報 */
    INT8    divInfoExit;                        /* 状態Entry/Exit処理条件分岐実行情報 */

/*
 * public methods( 4byte * n )
 */
    /* ディスパッチ */
    RDST_RESULT (*dispatch)( struct RDState *hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );

    /* 状態参照 */
    RDST_HANDLER_RET (*getState)( struct RDState* hState );

    /* 現在処理中のハンドラNo取得(エラー時用) */
    INT16 (*getNowHandlerNo)( struct RDState* hState );

    /* ハンドラ実行排他管理情報 */
    void* hHandlerSemaphore;
} *HRDSTATE, RDSTATE;

/* イベントハンドラ関数 ポインタ */
typedef RDST_HDLR_RET (*RDSTHandler)( struct RDState* hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );

/* Entry/Exit関数 ポインタ */
typedef void (*RDSTEntryExitFunc)( struct RDState* hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );

/*
 * ■アクティビティ情報
 */
typedef struct RDStActivity {
    RDST_STATE_ID           numOfSubSt;     /* 小状態数 */
    RDST_EVENT_NUM          numOfCmds;      /* コマンド数 */
    RDST_EVENT_NUM          numOfFuncs;     /* ハンドラ関数数 */
    RDST_EVENT_NUM          numOfCmdTbl;    /* 変換テーブル数 */
    void                    *pMatrix;       /* 状態マトリックス */
    const RDSTHandler       *pHdlrTbl;      /* ハンドラ関数テーブル */
    const RDST_CMD_TBL      *pCmdTbl;       /* 変換テーブル */
    const RDSTEntryExitFunc *pEntryFuncTbl; /* 状態Entry処理関数テーブル */
    const RDSTEntryExitFunc *pExitFuncTbl;  /* 状態Exit処理関数テーブル */
    RDST_TABLETYPE          tableType;      /* 関数テーブルタイプ(8bit/16bit) */
} RDST_ACTIVITY;

/* RD-LIBプロトタイプ宣言 */

/* 状態遷移ハンドルの初期化 */
RDST_RESULT RDSTInit( HRDSTATE hState, UINT8 uiModeID, RDST_STATE_ID numOfSuperSt, const RDST_ACTIVITY* const* pActivities, RDST_STATE_ID superState, RDST_STATE_ID state );
RDST_RESULT RDSTInitStMachine( HRDSTATE hState, RDST_STATE_ID numOfSuperSt, const RDST_ACTIVITY * const *pActivities, RDST_STATE_ID superState, RDST_STATE_ID state );

/* 状態遷移ハンドルの解放 */
RDST_RESULT RDSTQuit( HRDSTATE hState );

/* 状態遷移処理の実施 */
RDST_RESULT RDSTDoEvent( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );

/* 現在の状態取得 */
RDST_HANDLER_RET RDSTGetState( HRDSTATE hState );

/* 現在の状態設定 */
RDST_HANDLER_RET RDSTSetState( HRDSTATE hState, RDST_STATE_ID superState, RDST_STATE_ID state );

/* 状態遷移ハンドラ実行排他制御の初期化 */
RDST_RESULT RDSTInitHandlerSemaphore( HRDSTATE hState );

/* 状態遷移ハンドラ実行排他制御の終了 */
RDST_RESULT RDSTQuitHandlerSemaphore( HRDSTATE hState );

/* 状態遷移処理の呼び出し実行 */
RDST_RESULT RDSTCallHandler( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam, INT32 lTimeOut );

/* デバッグ出力 */
RDST_RESULT RDInitDebug( void *pInitParam );
RDST_RESULT RDQuitDebug( void *pQuitParam );
RDST_RESULT RDOutputDebug( UINT8* lpszModeName, UINT32 ulCnt, RDST_HDLR_RET oldSt, RDST_HDLR_RET nowSt, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam, INT32 divInfo, INT32 divInfoEntry, INT32 divInfoExit );
RDST_RESULT RDPrintDebug( UINT8* lpszString );

/* バージョン番号取得 */
UINT32 RDGetVersionNo( void );
UINT32 RDIsSupportVersion( UINT32 versionNo );


/* 条件分岐実行結果格納用マクロ定義 */
#ifdef _RD_DEBUG_
#define _RDST_SET_DIV_INFO(x)  { hState->divInfo = (x); }
#else
#define _RDST_SET_DIV_INFO(x)  {}
#endif

#ifdef _RD_DEBUG_
#define _RDST_SET_ENTDIV_INFO(x)  { hState->divInfoEntry = (x); }
#else
#define _RDST_SET_ENTDIV_INFO(x)  {}
#endif

#ifdef _RD_DEBUG_
#define _RDST_SET_EXTDIV_INFO(x)  { hState->divInfoExit = (x); }
#else
#define _RDST_SET_EXTDIV_INFO(x)  {}
#endif


/* エラー */
#define RDST_NO_ERROR                       0
#define RDST_ERROR_INVALID_ARG              1
#define RDST_ERROR_ILLEGAL_STATE            2
#define RDST_ERROR_ILLEGAL_CMD              3
#define RDST_ERROR_ILLEGAL_FUNC             4
#define RDST_ERROR_NOT_ENOUGH_MEMORY        5
#define RDST_ERROR_INIT_EVENT               6
#define RDST_ERROR_FULL_EVENT               7
#define RDST_NO_EVENT                       8
#define RDST_TIMEOUT                        9
#define RDST_ERROR_GET_EVENT_SEMAPHORE      10
#define RDST_ERROR_SET_EVENT_SEMAPHORE      11
#define RDST_ERROR_RESET_EVENT_SEMAPHORE    12
#define RDST_ERROR_WAIT_EVENT               13
#define RDST_ERROR_NO_EVENT                 14
#define RDST_ERROR_EVENT_SEMAPHORE          15
#define RDST_ERROR_SEVENT_SEMAPHORE         16
#define RDST_ERROR_INIT_HANDLER_SEMAPHORE   17
#define RDST_ERROR_QUIT_HANDLER_SEMAPHORE   18
#define RDST_ERROR_GET_HANDLER_SEMAPHORE    19
#define RDST_ERROR_SET_HANDLER_SEMAPHORE    20
#define RDST_ERROR_DEBUG_INIT               21
#define RDST_ERROR_DEBUG_OUTPUT             22
#define RDST_ERROR_DEBUG_PRINT              23
#define RDST_ERROR_QUIT_EVENT               24

#ifdef __cplusplus
};
#endif

#endif /* _RDSTAUE_H_ */
