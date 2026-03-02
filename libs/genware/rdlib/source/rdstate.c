/*==============================================================================*/
/* Copyright(C) INTERNATIONAL LABORATORY CORPORATION 2007, All Rights Reserved. */
/*==============================================================================*/
#include "rdstate.h"
#include "fpisemaphore.h"

/* 内部関数 */
static const RDST_ACTIVITY* rdstGetNowActivity( HRDSTATE hState );
static UINT32 rdstSearchCmdTbl( HRDSTATE hState, RDST_EVENT_ID event );
static INT16 RDSTGetNowHandlerNo( HRDSTATE hState );

/*
 * 機能:
 *          状態遷移ハンドルの生成
 *
 * 形式:
 *          #include "rdstate.h"
 *          RDST_RESULT RDSTInit( HRDSTATE hState, UINT8 uiModeID, RDST_STATE_ID numOfSuperSt,
 *                          const RDST_ACTIVITY * const *pActivities,
 *                          RDST_STATE_ID superState, RDST_STATE_ID state );
 *
 * 引数:
 *          (i) UINT8 uiModeID;                             - モードID
 *          (i) RDST_STATE_ID numOfSuperSt;                 - 大状態数
 *          (i) const RDST_ACTIVITY * const *pActivities;   - アクティビティ配列
 *          (i) RDST_STATE_ID superState;                   - 初期大状態
 *          (i) RDST_STATE_ID state;                        - 初期状態
 *
 * 戻り値:
 *          NULL:       ハンドルの生成失敗
 *          NULL以外:   ハンドルの生成成功
 *
 * 機能説明:
 *          状態遷移処理の初期化を行い、状態遷移各種関数で使用するハンドルを生成する。
 *
 */
RDST_RESULT RDSTInit( HRDSTATE hState, UINT8 uiModeID, RDST_STATE_ID numOfSuperSt, const RDST_ACTIVITY * const *pActivities, RDST_STATE_ID superState, RDST_STATE_ID state )
{
    RDST_RESULT rdResult = RDST_NO_ERROR;
    UINT32 i = 0;

    /* 引数の確認 */
    if( hState == NULL ){
        return RDST_ERROR_INVALID_ARG;
    }

    /* 引数の確認 */
    if( pActivities == NULL ){
        return RDST_ERROR_INVALID_ARG;
    }

    /* ハンドラ初期化 */
    for(i=0; i<sizeof(RDSTATE); i++) {
        ((char *)hState)[i] = 0;
    }

    /* 初期化処理の呼び出し */
    rdResult = RDSTInitStMachine( hState, numOfSuperSt, pActivities, superState, state );
    if( rdResult != RDST_NO_ERROR ) {
        return rdResult;
    }

    return RDST_NO_ERROR;
}

/*
 * 機能:
 *          状態遷移ハンドルの初期化
 *
 * 形式:
 *          #include "rdstate.h"
 *          RDST_RESULT RDSTInitStMachine( HRDSTATE hState, RDST_STATE_ID numOfSuperSt,
 *                          const RDST_ACTIVITY * const *pActivities,
 *                          RDST_STATE_ID superState, RDST_STATE_ID state );
 *
 * 引数:
 *          (i) HRDSTATE hState;                            - 状態遷移ハンドル
 *          (i) RDST_STATE_ID numOfSuperSt;                 - 大状態数
 *          (i) const RDST_ACTIVITY * const *pActivities;   - アクティビティ配列
 *          (i) RDST_STATE_ID superState;                   - 初期大状態
 *          (i) RDST_STATE_ID state;                        - 初期状態
 *
 * 戻り値:
 *          RDST_NO_ERROR:          ハンドルの初期化成功
 *          RDST_NO_ERROR以外:      ハンドルの初期化失敗
 *
 * 機能説明:
 *          状態遷移ハンドルの初期化処理を行う。
 *
 */
RDST_RESULT RDSTInitStMachine( HRDSTATE hState, RDST_STATE_ID numOfSuperSt, const RDST_ACTIVITY * const *pActivities, RDST_STATE_ID superState, RDST_STATE_ID state )
{
    UINT32 i = 0;
    RDSTEntryExitFunc pEntry;         /* Entry/Exit関数ポインタ */
    const RDST_ACTIVITY* pNowAct;

    /* 引数確認 */
    if( hState == NULL ){
        return RDST_ERROR_INVALID_ARG;
    }

    /* 引数確認 */
    if( pActivities == NULL ){
        return RDST_ERROR_INVALID_ARG;
    }

    /* ハンドラ初期化 */
    for(i=0; i<sizeof(RDSTATE); i++) {
        ((char *)hState)[i] = 0;
    }

    /* メンバ関数の登録 */
    hState->dispatch = RDSTDoEvent;
    hState->getState = RDSTGetState;
    hState->getNowHandlerNo = RDSTGetNowHandlerNo;

    /* アクティビティ情報の登録 */
    hState->pActivities = pActivities;
    hState->numOfSuperSt = numOfSuperSt;

    /* 初期の状態を設定 */
    hState->nowSuperSt = superState;
    hState->nowSt = state;

    /* 処理中のハンドラNoを初期化 */
    hState->nowHdlrNo = RDST_HANDLER_NONE;

    /* 初期状態の状態Entry処理が存在するならば、実行する */
    /* 遷移後のActivity情報を取得する */
    pNowAct = rdstGetNowActivity( hState );

    /* 状態Entry処理関数テーブルの有無判定 */
    if( pNowAct->pEntryFuncTbl != NULL ) {
        pEntry = pNowAct->pEntryFuncTbl[ hState->nowSt - 1];

        /* 状態Entry処理関数の有無判定 */
        if( pEntry != NULL ) {
#ifdef _RD_DEBUG_
            /* 条件分岐実行情報初期化 */
            hState->divInfoEntry = 0;
#endif
            (*pEntry)( hState, (RDST_EVENT_ID)0, (RDST_LPARAM)0, (RDST_LPARAM)0 );
        }
    }

    return RDST_NO_ERROR;
}

/*
 * 機能:
 *          状態遷移ハンドラ実行排他制御の初期化
 *
 * 形式:
 *          #include "rdstate.h"
 *          RDST_RESULT RDSTInitHandlerSemaphore( HRDSTATE hState );
 *
 * 引数:
 *          (i) HRDSTATE hState;                - 状態遷移ハンドル
 *
 * 戻り値:
 *          RDST_NO_ERROR:          排他制御の初期化成功
 *          RDST_NO_ERROR以外:      排他制御の初期化失敗
 *
 * 機能説明:
 *          ハンドラ実行排他制御の初期化を行う。
 *
 */
RDST_RESULT RDSTInitHandlerSemaphore( HRDSTATE hState )
{
    /* 引数確認 */
    if( hState == NULL ){
        return RDST_ERROR_INVALID_ARG;
    }

    return FPIInitHandlerSemaphore( hState );
}

/*
 * 機能:
 *          状態遷移ハンドルの解放
 *
 * 形式:
 *          #include "rdstate.h"
 *          RDST_RESULT RDSTQuit( HRDSTATE hState );
 *
 * 引数:
 *          (i) HRDSTATE hState;    - 解放する状態遷移ハンドル
 *
 * 戻り値:
 *          RDST_NO_ERROR:  エラーなし
 *          RDST_ERROR_INVALID_ARG: 引数エラー(hStateがNULLの場合)
 *
 * 機能説明:
 *          状態遷移ハンドルの解放処理を行う。本関数はRDSTInitを用いて
 *          状態遷移ハンドルを生成した場合に解放をするため呼び出す。
 *
 */
RDST_RESULT RDSTQuit( HRDSTATE hState )
{
    /* 引数確認 */
    if( hState == NULL ){
        return RDST_ERROR_INVALID_ARG;
    }

    return RDST_NO_ERROR;
}

/*
 * 機能:
 *          状態遷移ハンドラ実行排他制御の終了
 *
 * 形式:
 *          #include "rdstate.h"
 *          void RDSTQuitHandlerSemaphore( HRDSTATE hState );
 *
 * 引数:
 *          (i) HRDSTATE hState;    - 状態遷移ハンドル
 *
 * 戻り値:
 *          RDST_NO_ERROR:      正常終了
 *          RDST_NO_ERROR以外:  異常終了
 *
 * 機能説明:
 *          状態遷移ハンドラ実行排他制御の終了処理を行う。
 *
 */
RDST_RESULT RDSTQuitHandlerSemaphore( HRDSTATE hState )
{
    /* 引数確認 */
    if( hState == NULL ){
        return RDST_ERROR_INVALID_ARG;
    }

    return FPIQuitHandlerSemaphore( hState );
}

/*
 * 機能:
 *          状態遷移処理の呼び出し実行
 *
 * 形式:
 *          #include "rdstate.h"
 *          RDST_RESULT RDSTCallHandler( HRDSTATE hState, RDST_EVENT_ID event,
 *                                       RDST_LPARAM lpLParam, RDST_UPARAM upUParam, INT32 lTimeOut );
 *
 * 引数:
 *          (i) HRDSTATE hState;            - 状態遷移ハンドル
 *          (i) RDST_EVENT_ID event;        - イベントID
 *          (i) RDST_LPARAM lpLParam;       - 付加情報1
 *          (i) RDST_UPARAM upUParam;       - 付加情報2
 *          (i) INT32 lTimeOut;             - タイムアウト時間[ms]
 *                                              >= 0 : 指定時間待つ
 *                                                -1 : 無限時間待つ
 *
 * 戻り値:
 *          RDST_NO_ERROR:              エラーなし
 *          RDST_ERROR_INVALID_ARG:     引数エラー(hStateがNULLの場合)
 *          RDST_ERROR_ILLEGAL_STATE:   現在状態が範囲外
 *
 * 機能説明:
 *          現在の状態においてeventに対応する関数の呼び出しを行う。
 *          呼び出した関数の戻り値がRDST_HDLR_RET_ST_KEEPの場合は
 *          状態遷移なしとする。
 *          呼び出した関数の戻り値がRDST_HDLR_RET_ST_KEEP以外の場
 *          合は状態遷移先として取り込む。
 *
 */
RDST_RESULT RDSTCallHandler( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam, INT32 lTimeOut )
{
    RDST_RESULT rdResult = RDST_NO_ERROR;

    /* 引数確認 */
    if( hState == NULL ){
        return RDST_ERROR_INVALID_ARG;
    }

    /* ハンドラ実行のための排他処理開始 */
    rdResult = FPIGetHandlerSemaphore( hState, lTimeOut );
    if( rdResult != RDST_NO_ERROR ) {
        return rdResult;
    }

    /* 状態遷移ハンドラ実行 */
    rdResult = RDSTDoEvent( hState, event, lpLParam, upUParam );
    if( rdResult != RDST_NO_ERROR ) {
        return rdResult;
    }

    /* ハンドラ実行のための排他処理終了 */
    rdResult = FPIReleaseHandlerSemaphore( hState );
    if( rdResult != RDST_NO_ERROR ) {
        return rdResult;
    }

    return rdResult;
}

/*
 * 機能:
 *          状態遷移処理の実施
 *
 * 形式:
 *          #include "rdstate.h"
 *          RDST_RESULT RDSTDoEvent( HRDSTATE hState, RDST_EVENT_ID event,
 *                                   RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
 *
 * 引数:
 *          (i) HRDSTATE hState;        - 状態遷移ハンドル
 *          (i) RDST_EVENT_ID event;    - イベントID
 *          (i) RDST_LPARAM lpLParame;  - 付加情報1
 *          (i) RDST_UPARAM upUParam;   - 付加情報2
 *
 * 戻り値:
 *          RDST_NO_ERROR:              エラーなし
 *          RDST_ERROR_INVALID_ARG:     引数エラー(hStateがNULLの場合)
 *          RDST_ERROR_ILLEGAL_STATE:   現在状態が範囲外
 *
 * 機能説明:
 *          現在の状態においてeventに対応する関数の呼び出しを行う。
 *          呼び出した関数の戻り値がRDST_HDLR_RET_ST_KEEPの場合は
 *          状態遷移なしとする。
 *          呼び出した関数の戻り値がRDST_HDLR_RET_ST_KEEP以外の場
 *          合は状態遷移先として取り込む。
 *
 */
RDST_RESULT RDSTDoEvent( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
    UINT32 idx = 0;                     /* マトリックス用インデックス */
    RDSTHandler pHandler;               /* ハンドラ関数ポインタ */
    RDSTEntryExitFunc pEntryExit;       /* Entry/Exit関数ポインタ */
    RDST_HANDLER_RET retHdlr = 0;       /* ハンドラの返り値 */
    UINT32 command = 0;                 /* コマンド */
    const RDST_ACTIVITY* pNowAct;
    RDST_STATE_ID nextSuperSt = 0;
    RDST_STATE_ID nextSt = 0;
    UINT32 isTransit = 0;               /* 状態遷移の有無フラグ */

    /* 引数確認 */
    if( hState == NULL ){
        return RDST_ERROR_INVALID_ARG;
    }

    pNowAct = rdstGetNowActivity( hState );

    /* 小状態が範囲内か確認 */
    if( hState->nowSt > pNowAct->numOfSubSt ){
        return RDST_ERROR_ILLEGAL_STATE;
    }

    command = rdstSearchCmdTbl( hState, event );

    /* コマンドが範囲内か確認 */
    if( command >= pNowAct->numOfCmds ){
        return RDST_ERROR_ILLEGAL_CMD;
    }

    /* マトリックスからハンドラNoを取得 */
    idx = (UINT32)( pNowAct->numOfSubSt * command ) + ( hState->nowSt - 1 );

    if( pNowAct->tableType == RDST_TABLETYPE_8BIT ) {
        hState->nowHdlrNo = ((UINT8*)pNowAct->pMatrix)[idx];
    } else {
        hState->nowHdlrNo = ((UINT16*)pNowAct->pMatrix)[idx];
    }

    pHandler = pNowAct->pHdlrTbl[hState->nowHdlrNo];

    /* NULLハンドラが見つかった場合 */
    if( pHandler == NULL ){
        return RDST_ERROR_ILLEGAL_FUNC;
    }

#ifdef _RD_DEBUG_
	/* 条件分岐実行情報初期化 */
	hState->divInfo = 0;
#endif

    /* ハンドラ関数の実行 */
    retHdlr = (*pHandler)( hState, event, lpLParam, upUParam );

    /* 処理中のハンドラNoを初期化 */
    hState->nowHdlrNo = RDST_HANDLER_NONE;

    nextSuperSt = RDST_GET_SUPER_STATE( retHdlr );
    nextSt = RDST_GET_STATE( retHdlr );

    /* 状態遷移の有無判定 */
    if( ( nextSuperSt == RDST_HDLR_RET_ST_KEEP ) && ( nextSt == RDST_HDLR_RET_ST_KEEP )) {
        isTransit = 0;
    } else {
        isTransit = 1;
    }

    /* 状態Exit処理の呼び出し */
    if( isTransit == 1 ) {
#ifdef _RD_DEBUG_
        /* 条件分岐実行情報初期化 */
        hState->divInfoExit = -1;
#endif
        /* 状態Exit処理関数テーブルの有無判定 */
        if( pNowAct->pExitFuncTbl != NULL ) {
            pEntryExit = pNowAct->pExitFuncTbl[ hState->nowSt - 1];

            /* 状態Exit処理関数の有無判定 */
            if( pEntryExit != NULL ) {
#ifdef _RD_DEBUG_
                /* 条件分岐実行情報初期化 */
                hState->divInfoExit = 0;
#endif
                (*pEntryExit)( hState, event, lpLParam, upUParam );
            }
        }
    }

    if( nextSuperSt != RDST_HDLR_RET_ST_KEEP ){
        /* 大状態を設定 */
        hState->nowSuperSt = nextSuperSt;
    }
    if( nextSt != RDST_HDLR_RET_ST_KEEP ){
        /* 状態を設定 */
        hState->nowSt = nextSt;
    }

    /* 状態Entry処理の呼び出し */
    if( isTransit == 1 ) {
#ifdef _RD_DEBUG_
        /* 条件分岐実行情報初期化 */
        hState->divInfoEntry = -1;
#endif
        /* 遷移後のActivity情報を取得する */
        pNowAct = rdstGetNowActivity( hState );

        /* 状態Entry処理関数テーブルの有無判定 */
        if( pNowAct->pEntryFuncTbl != NULL ) {
            pEntryExit = pNowAct->pEntryFuncTbl[ hState->nowSt - 1];

            /* 状態Entry処理関数の有無判定 */
            if( pEntryExit != NULL ) {
#ifdef _RD_DEBUG_
                /* 条件分岐実行情報初期化 */
                hState->divInfoEntry = 0;
#endif
                (*pEntryExit)( hState, event, lpLParam, upUParam );
            }
        }
    }

    return RDST_NO_ERROR;
}

/*
 * 機能:
 *          現在の状態の取得
 *
 * 形式:
 *          #include "rdstate.h"
 *          RDST_HANDLER_RET RDSTGetState( HRDSTATE hState );
 *
 * 引数:
 *          (i) HRDSTATE hState;            - 状態遷移ハンドル
 *
 * 戻り値:  0:状態不定
 *          0以外:  上位-大状態
 *                  下位-状態
 *
 * 機能説明:
 *          状態遷移ハンドル内に保持している現在の大状態と状態を返す。
 *          1つの変数の上位に大状態を下位に状態を格納している。
 *
 */
RDST_HANDLER_RET RDSTGetState( HRDSTATE hState )
{
    /* 引数確認 */
    if( hState == NULL ){
        return RDST_ERROR_INVALID_ARG;
    }

    /* 大状態と状態を組み合わせて戻り値として返す */
    return RDST_MAKE_ST_HDLR_RET( hState->nowSuperSt, hState->nowSt );
}

/*
 * 機能:
 *          現在の状態の設定
 *
 * 形式:
 *          #include "rdstate.h"
 *          RDST_HANDLER_RET RDSTSetState( HRDSTATE hState, RDST_STATE_ID superState, RDST_STATE_ID state );
 *
 * 引数:
 *          (i) HRDSTATE hState;                - 状態遷移ハンドル
 *          (i) RDST_STATE_ID superState;       - 大状態
 *          (i) RDST_STATE_ID　state;           - 状態
 *
 * 戻り値:
 *          新しい状態
 *          0:状態不定
 *          0以外:  上位-大状態
 *                  下位-状態
 *
 * 機能説明:
 *          大状態superStateと状態stateを新しい状態として登録する。
 *
 */
RDST_HANDLER_RET RDSTSetState( HRDSTATE hState, RDST_STATE_ID superState, RDST_STATE_ID state )
{
    const RDST_ACTIVITY* pNextAct;

    /* 引数確認 */
    if( hState == NULL ){
        return RDST_ERROR_INVALID_ARG;
    }

    pNextAct = hState->pActivities[superState-1];

    /* 大状態が範囲内か確認 */
    if( superState > hState->numOfSuperSt ){
        return RDST_MAKE_ST_HDLR_RET( hState->nowSuperSt, hState->nowSt );
    }

    /* 小状態が範囲内か確認 */
    if( state > pNextAct->numOfSubSt ){
        return RDST_MAKE_ST_HDLR_RET( hState->nowSuperSt, hState->nowSt );
    }

    /* 状態遷移ハンドルに大状態と状態を登録 */
    hState->nowSuperSt = superState;
    hState->nowSt = state;

    /* 大状態と状態を組み合わせて戻り値として返す */
    return RDST_MAKE_ST_HDLR_RET( hState->nowSuperSt, hState->nowSt );
}

/*
 * 機能:
 *          呼び出し中のハンドラ関数の関数テーブル番号取得
 *
 * 形式:
 *          #include "rdstate.h"
 *          INT16 RDSTGetNowHandlerNo( HRDSTATE hState );
 *
 * 引数:
 *          (i) HRDSTATE hState;                - 状態遷移ハンドル
 *
 * 戻り値:
 *          -1:     ハンドラ関数の呼び出しなし
 *          0以上:  現在呼び出しているハンドラ関数の配列番号
 *
 * 機能説明:
 *          現在呼び出しを行っているハンドラ関数の関数テーブル上の番号を取得する。
 *
 */
static INT16 RDSTGetNowHandlerNo( HRDSTATE hState )
{
    /* 引数確認 */
    if( hState == NULL ){
        return RDST_ERROR_INVALID_ARG;
    }

    return hState->nowHdlrNo;
}

/*
 * 機能:
 *          イベントIDに対するコマンド番号の検索
 *
 * 形式:
 *          #include "rdstate.h"
 *          UINT32 rdstSearchCmdTbl( HRDSTATE hState, RDST_EVENT_ID event );
 *
 * 引数:
 *          (i) HRDSTATE hState;                - 状態遷移ハンドル
 *          (i) RDST_EVENT_ID event;            - イベント
 *
 * 戻り値:
 *          コマンドテーブルの中からイベントに対応するコマンド値。
 *
 * 機能説明:
 *          コマンドテーブルの中からイベントに対応するコマンド値を検索する。
 *          コマンド値は状態遷移表上のイベント位置の行番号となる。
 *
 */
static UINT32 rdstSearchCmdTbl( HRDSTATE hState, RDST_EVENT_ID event )
{
    UINT32 command = 0xFFFF;

    INT16 i = 0;
    INT16 num = 0;

    const RDST_ACTIVITY* pNowAct;

    /* 引数異常の確認 */
    if( hState == NULL ){ /* ポインタ */
        return command;
    }

    pNowAct = rdstGetNowActivity( hState );

    /* コマンドテーブルを検索し、イベントに対応するコマンドを取得 */
    num = pNowAct->numOfCmdTbl;
    for(i=0;i<num;i++){
        if( event == pNowAct->pCmdTbl[i].event ){
            command = pNowAct->pCmdTbl[i].command;
            break;
        }
    }

    return command;
}

/*
 * 機能:
 *          現在のアクティビティ情報取得
 *
 * 形式:
 *          #include "rdstate.h"
 *          const RDST_ACTIVITY* rdstGetNowActivity( HRDSTATE hState );
 *
 * 引数:
 *          (i) HRDSTATE hState;                - 状態遷移ハンドル
 *
 * 戻り値:
 *          NULL:
 *          NULL以外:現在の大状態に対応するアクティビティ情報へのポインタ
 *
 * 機能説明:
 *          現在の大状態に対応するアクティビティ情報を取得する。
 *
 */
static const RDST_ACTIVITY* rdstGetNowActivity( HRDSTATE hState )
{
    /* 引数異常の確認 */
    if( hState == NULL ){ /* ポインタ */
        return NULL;
    }

    return hState->pActivities[hState->nowSuperSt-1];
}
