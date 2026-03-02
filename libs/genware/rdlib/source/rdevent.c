/*==============================================================================*/
/* Copyright(C) INTERNATIONAL LABORATORY CORPORATION 2007, All Rights Reserved. */
/*==============================================================================*/
#include "rdstate.h"
#include "rdevent.h"
#include "fpievent.h"

/* 内部関数 */
#define RDEVENT_NOT_USE 0
#define RDEVENT_USED    1
/*
 * 機能:
 *          イベントハンドルの生成
 *
 * 形式:
 *          #include "rdevent.h"
 *          RDST_RESULT RDSTInitEvent( HRDEVENT hEvent );
 *
 * 引数:
 *          (i) HRDEVENT hEvent;    - 初期化するイベントハンドル
 *
 * 戻り値:
 *          NULL:       イベントハンドルの生成失敗
 *          NULL以外:   イベントハンドルの生成成功
 *
 * 機能説明:
 *          イベントハンドルをメモリ確保し、初期化処理を行う。
 *
 */
RDST_RESULT RDSTInitEvent( HRDEVENT hEvent )
{
    RDST_RESULT rdResult = RDST_NO_ERROR;
    UINT32 i;

    /* 引数の確認 */
    if( hEvent == NULL ){
        return RDST_ERROR_INVALID_ARG;
    }

    /* ハンドラ初期化 */
    for(i=0; i<sizeof(RDEVENT); i++) {
        ((char *)hEvent)[i] = 0;
    }

    /* FPIの呼び出し */
    rdResult = FPIInitEvent( hEvent );
    if( rdResult != RDST_NO_ERROR ) {
        return rdResult;
    }

    return RDST_NO_ERROR;
}

/*
 * 機能:
 *          イベントハンドルの解放
 *
 * 形式:
 *          #include "rdevent.h"
 *          RDST_RESULT RDSTQuitEvent( HRDEVENT hEvent );
 *
 * 引数:
 *          (i) HRDEVENT hEvent;    - 解放するイベントハンドル
 *
 * 戻り値:
 *          RDST_NO_ERROR:          エラーなし
 *          RDST_ERROR_INVALID_ARG: 引数エラー(hEventがNULLの場合)
 *
 * 機能説明:
 *          イベントハンドルの解放処理を行う。本関数はRDSTInitEventを用いて
 *          イベントハンドルを生成した場合に解放をするため呼び出す。
 *
 */
RDST_RESULT RDSTQuitEvent( HRDEVENT hEvent )
{
    RDST_RESULT rdResult = RDST_NO_ERROR;

    /* 引数確認 */
    if( hEvent == NULL ){
        return RDST_ERROR_INVALID_ARG;
    }

    /* FPIの呼び出し */
    rdResult = FPIQuitEvent( hEvent );
    if( rdResult != RDST_NO_ERROR ) {
        return rdResult;
    }

    return RDST_NO_ERROR;
}

/*
 * 機能:
 *          イベント送信
 *
 * 形式:
 *          #include "rdevent.h"
 *          RDST_RESULT RDSTSetEvent( HRDEVENT hEvent, RDST_EVENT_ID event,
 *                                    INT16 priority, RDST_LPARAM lparam,
 *                                    RDST_UPARAM uparam );
 *
 * 引数:
 *          (i) HRDEVENT hEvent;            - イベントハンドル
 *          (i) RDST_EVENT_ID event;        - イベントID
 *          (i) INT16 priority;             - イベント優先順位(拡張用予約引数)
 *          (i) RDST_LPARAM lparam;         - 付加情報1
 *          (i) RDST_UPARAM uparam;         - 付加情報2
 *
 * 戻り値:
 *          RDST_NO_ERROR:          エラーなし
 *          RDST_ERROR_INVALID_ARG: 引数エラー(hEventがNULLの場合)
 *          RDST_ERROR_FULL_EVENT:  イベントが満杯の場合
 *
 * 機能説明:
 *          指定したイベントハンドルを用いたイベントの送信処理を行う。
 *
 */
RDST_RESULT RDSTSetEvent( HRDEVENT hEvent, RDST_EVENT_ID event, INT16 priority, RDST_LPARAM lparam, RDST_UPARAM uparam )
{
    return RDSTSetEventTo( hEvent, 0, event, priority, lparam, uparam );
}

/*
 * 機能:
 *          送信先指定付きイベント送信
 *
 * 形式:
 *          #include "rdevent.h"
 *          RDST_RESULT RDSTSetEvent( HRDEVENT hEvent, RDST_EVENT_ID event,
 *                                    INT16 priority, RDST_LPARAM lparam,
 *                                    RDST_UPARAM uparam );
 *
 * 引数:
 *          (i) HRDEVENT hEvent;            - イベントハンドル
 *          (i) INT16 nTarget;              - イベント送信先モードID
 *          (i) RDST_EVENT_ID event;        - イベントID
 *          (i) INT16 priority;             - イベント優先順位(拡張用予約引数)
 *          (i) RDST_LPARAM lparam;         - 付加情報1
 *          (i) RDST_UPARAM uparam;         - 付加情報2
 *
 * 戻り値:
 *          RDST_NO_ERROR:          エラーなし
 *          RDST_ERROR_INVALID_ARG: 引数エラー(hEventがNULLの場合)
 *          RDST_ERROR_FULL_EVENT:  イベントが満杯の場合
 *
 * 機能説明:
 *          指定したイベントハンドルを用いたイベントの送信処理を行う。
 *
 */
RDST_RESULT RDSTSetEventTo( HRDEVENT hEvent, INT16 target, RDST_EVENT_ID event, INT16 priority, RDST_LPARAM lparam, RDST_UPARAM uparam )
{
    RDST_RESULT rdResult = RDST_NO_ERROR;

    /* イベントシステムの初期化確認 */
    if( hEvent == NULL ){
        return RDST_ERROR_INVALID_ARG;
    }

    /* セマフォ取得処理 */
    if( FPIGetEventSemaphore( hEvent, -1 ) != RDST_NO_ERROR ){
        return RDST_ERROR_GET_EVENT_SEMAPHORE;
    }

    if( hEvent->arrayUseFlag[hEvent->uiWrite] == RDEVENT_USED ){
        /* すでにイベントが使用されている場合 */

        /* セマフォ解放処理 */
        rdResult = FPIReleaseEventSemaphore( hEvent );
        if( rdResult != RDST_NO_ERROR ) {
            return rdResult;
        }

        return RDST_ERROR_FULL_EVENT;
    }

    hEvent->arrayUseFlag[hEvent->uiWrite] = RDEVENT_USED;
    hEvent->arrayEventMessage[hEvent->uiWrite].priority = priority;
    hEvent->arrayEventMessage[hEvent->uiWrite].event = event;
    hEvent->arrayEventMessage[hEvent->uiWrite].lparam = lparam;
    hEvent->arrayEventMessage[hEvent->uiWrite].uparam = uparam;
    hEvent->arrayEventMessage[hEvent->uiWrite].target = target;

    hEvent->uiWrite++;

    if( hEvent->uiWrite >= RD_MAX_EVENT_MESSAGE ){
        hEvent->uiWrite = 0;
    }

    hEvent->uiCount++;
    /* イベント追加処理 */
    rdResult = FPIOnSetEvent( hEvent );
    if( rdResult != RDST_NO_ERROR ) {
        return rdResult;
    }

    /* セマフォ解放処理 */
    rdResult = FPIReleaseEventSemaphore( hEvent );
    if( rdResult != RDST_NO_ERROR ) {
        return rdResult;
    }

    return RDST_NO_ERROR;
}

/*
 * 機能:
 *          イベントキュー先頭へのイベント挿入
 *
 * 形式:
 *          #include "rdevent.h"
 *          RDST_RESULT RDSTInsertEventTop( HRDEVENT hEvent, INT16 target, 
 *                                          RDST_EVENT_ID event, INT16 priority,
 *                                          RDST_LPARAM lparam, RDST_UPARAM uparam )
 *
 * 引数:
 *          (i) HRDEVENT hEvent;            - イベントハンドル
 *          (i) INT16 nTarget;              - イベント送信先モードID
 *          (i) RDST_EVENT_ID event;        - イベントID
 *          (i) INT16 priority;             - イベント優先順位(拡張用予約引数)
 *          (i) RDST_LPARAM lparam;         - 付加情報1
 *          (i) RDST_UPARAM uparam;         - 付加情報2
 *
 * 戻り値:
 *          RDST_NO_ERROR:          エラーなし
 *          RDST_ERROR_INVALID_ARG: 引数エラー(hEventがNULLの場合)
 *          RDST_ERROR_FULL_EVENT:  イベントが満杯の場合
 *
 * 機能説明:
 *          指定したイベントハンドルを用いたイベントの送信処理を行う。
 *
 */
RDST_RESULT RDSTInsertEventTop( HRDEVENT hEvent, INT16 target, RDST_EVENT_ID event, INT16 priority, RDST_LPARAM lparam, RDST_UPARAM uparam )
{
    UINT16 uiWritePos = 0;
    RDST_RESULT rdResult = RDST_NO_ERROR;

    /* イベントシステムの初期化確認 */
    if( hEvent == NULL ){
        return RDST_ERROR_INVALID_ARG;
    }

    /* セマフォ取得処理 */
    if( FPIGetEventSemaphore( hEvent, -1 ) != RDST_NO_ERROR ){
        return RDST_ERROR_GET_EVENT_SEMAPHORE;
    }

    /* イベントキューの先頭位置の算出 */
    if( hEvent->uiRead > 0 ) {
        /* uiRead が 0より大の場合 */
        uiWritePos = (UINT16)(hEvent->uiRead - 1);
    } else {
        /* uiRead が 0の場合 */
        uiWritePos = RD_MAX_EVENT_MESSAGE - 1;
    }

    if( hEvent->arrayUseFlag[uiWritePos] == RDEVENT_USED ){
        /* すでにイベントが使用されている場合 */

        /* セマフォ解放処理 */
        rdResult = FPIReleaseEventSemaphore( hEvent );
        if( rdResult != RDST_NO_ERROR ) {
            return rdResult;
        }

        return RDST_ERROR_FULL_EVENT;
    }

    hEvent->uiRead = uiWritePos;

    hEvent->arrayUseFlag[uiWritePos] = RDEVENT_USED;
    hEvent->arrayEventMessage[uiWritePos].priority = priority;
    hEvent->arrayEventMessage[uiWritePos].event = event;
    hEvent->arrayEventMessage[uiWritePos].lparam = lparam;
    hEvent->arrayEventMessage[uiWritePos].uparam = uparam;
    hEvent->arrayEventMessage[uiWritePos].target = target;

    hEvent->uiCount++;
    /* イベント追加処理 */
    rdResult = FPIOnSetEvent( hEvent );
    if( rdResult != RDST_NO_ERROR ) {
        return rdResult;
    }

    /* セマフォ解放処理 */
    rdResult = FPIReleaseEventSemaphore( hEvent );
    if( rdResult != RDST_NO_ERROR ) {
        return rdResult;
    }

    return RDST_NO_ERROR;
}

/*
 * 機能:
 *          現在の状態の取得
 *
 * 形式:
 *          #include "rdevent.h"
 *          RDST_HANDLER_RET RDSTGetEvent( HRDEVENT hEvent, INT16 priority,
 *                                         RDEventMessage *pEventMessage,
 *                                         long lTimeOut )
 *
 * 引数:
 *          (i) HRDEVENT hEvent;                - イベントハンドル
 *          (i) INT16 priority;                 - イベント優先順位
 *          (o) RDEventMessage *pEventMessage;  - イベント受信内容
 *          (i) INT32 lTimeOut;                 - イベント待ちタイムアウト時間
 *
 * 戻り値:  0:状態不定
 *          0以外:  上位-大状態
 *                  下位-状態
 *
 * 機能説明:
 *          指定したイベントハンドルを用いたイベントの受信処理を行う。
 *
 */
RDST_RESULT RDSTGetEvent( HRDEVENT hEvent, INT16 priority, RDEventMessage *pEventMessage, INT32 lTimeOut )
{
    RDST_RESULT rdResult = RDST_NO_ERROR;

    /* 引数確認 */
    if( pEventMessage == NULL ){
        return RDST_ERROR_INVALID_ARG;
    }

    /* イベントシステムの初期化確認 */
    if( hEvent == NULL ){
        return RDST_ERROR_INVALID_ARG;
    }

    /* イベントキューにイベントがたまるのを待つ */
    if( FPIWaitEvent( hEvent, lTimeOut ) != RDST_NO_ERROR ){
        return RDST_ERROR_WAIT_EVENT;
    }

    /* セマフォ取得処理 */
    if( FPIGetEventSemaphore( hEvent, -1 ) != RDST_NO_ERROR ){
        return RDST_ERROR_GET_EVENT_SEMAPHORE;
    }

    if( hEvent->arrayUseFlag[hEvent->uiRead] == RDEVENT_USED ){
        *pEventMessage = hEvent->arrayEventMessage[hEvent->uiRead];
        hEvent->arrayUseFlag[hEvent->uiRead] = RDEVENT_NOT_USE;
        hEvent->uiRead++;
        if( hEvent->uiRead >= RD_MAX_EVENT_MESSAGE ){
            hEvent->uiRead = 0;
        }
        hEvent->uiCount--;
    } else {
        /* セマフォ解放処理 */
        rdResult = FPIReleaseEventSemaphore( hEvent );
        if( rdResult != RDST_NO_ERROR ) {
            return rdResult;
        }

        return RDST_ERROR_NO_EVENT;
    }

    /* イベント追加処理 */
    rdResult = FPIOnGetEvent( hEvent );
    if( rdResult != RDST_NO_ERROR ) {
        return rdResult;
    }

    /* セマフォ解放処理 */
    rdResult = FPIReleaseEventSemaphore( hEvent );
    if( rdResult != RDST_NO_ERROR ) {
        return rdResult;
    }

    /* 大状態と状態を組み合わせて戻り値として返す */
    return RDST_NO_ERROR;
}
