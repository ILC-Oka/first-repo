/*==============================================================================*/
/* Copyright(C) INTERNATIONAL LABORATORY CORPORATION 2007, All Rights Reserved. */
/*==============================================================================*/
#include "rdstate.h"
#include "rdevent.h"
#include "fpievent.h"
#include "fpierror.h"

#include <windows.h>

/*
 * 機能:
 *          イベント関連初期化処理
 *
 * 形式:
 *          #include "fpievent.h"
 *          RDST_RESULT FPIInitEvent( HRDEVENT hEvent );
 *
 * 引数:
 *          (i) HRDEVENT hEvent;    - 初期化するイベントハンドル
 *
 * 戻り値:
 *          RDST_NO_ERROR       :初期化成功
 *          RDST_NO_ERROR以外   :初期化失敗
 *
 * 機能説明:
 *          本関数は、RDSTInitEvent内で呼び出される関数である。
 *          イベントシステム用として初期化が必要な場合、この
 *          関数内で行う。
 *          サンプル版では、イベント待ちで使用するハンドルと
 *          イベント登録/取得関数で使用する排他処理用のハンドル
 *          を生成している。
 *
 */
RDST_RESULT FPIInitEvent( HRDEVENT hEvent )
{
    /* イベント発生待ち用イベントオブジェクト生成 */
    hEvent->hEventWait = CreateEvent(NULL, TRUE, FALSE, NULL);
    if(hEvent->hEventWait == NULL) {
        FPIQuitEvent( hEvent );
    }

    /* イベントキュー操作用セマフォ生成 */
    hEvent->hEventSemaphore = CreateSemaphore(NULL, 1, 1, NULL);;
    if(hEvent->hEventSemaphore == NULL) {
        FPIQuitEvent( hEvent );
    }

    return RDST_NO_ERROR;
}

/*
 * 機能:
 *          イベント関連終了処理
 *
 * 形式:
 *          #include "fpievent.h"
 *          RDST_RESULT FPIQuitEvent( HRDEVENT hEvent );
 *
 * 引数:
 *          (i) HRDEVENT hEvent;    - 終了するイベントハンドル
 *
 * 戻り値:
 *          RDST_NO_ERROR       :正常終了
 *          RDST_NO_ERROR以外   :異常終了
 *
 * 機能説明:
 *          本関数は、RDSTQuitEvent内で呼び出される関数である。
 *          本関数では、イベントシステム用として使用した変数
 *          などの終了処理を行う。
 *          サンプル版では、ハンドルの解放を行っている。
 *
 */
RDST_RESULT FPIQuitEvent( HRDEVENT hEvent )
{
    /* イベント発生待ち用イベントオブジェクト破棄 */
    if(hEvent->hEventWait != NULL) {
        CloseHandle(hEvent->hEventWait);
    }

    /* イベントキュー操作用セマフォ破棄 */
    if(hEvent->hEventSemaphore != NULL) {
        CloseHandle(hEvent->hEventSemaphore);
    }

    return RDST_NO_ERROR;
}

/*
 * 機能:
 *          イベント登録付加処理
 *
 * 形式:
 *          #include "fpievent.h"
 *          RDST_RESULT FPIOnSetEvent( HRDEVENT hEvent );
 *
 * 引数:
 *          (i) HRDEVENT hEvent;    - イベントハンドル
 *
 * 戻り値:
 *          RDST_NO_ERROR       :正常終了
 *          RDST_NO_ERROR以外   :異常終了
 *
 * 機能説明:
 *          本関数は、RDSTSetEvent内で呼び出される関数である。
 *          本関数では、イベントシステムにイベントが登録された
 *          時に呼び出される関数である。
 *          サンプル版では、イベントハンドルをシグナル状態にしている。
 *
 */
RDST_RESULT FPIOnSetEvent( HRDEVENT hEvent )
{
    /* イベント待ち用セマフォをシグナル状態にする */
    if(SetEvent(hEvent->hEventWait) == 0) {
        FABORTERROR( RDST_ERROR_SET_EVENT_SEMAPHORE );
        return RDST_ERROR_SET_EVENT_SEMAPHORE;
    }

    return RDST_NO_ERROR;
}

/*
 * 機能:
 *          イベント取得付加処理
 *
 * 形式:
 *          #include "fpievent.h"
 *          RDST_RESULT FPIOnGetEvent( HRDEVENT hEvent );
 *
 * 引数:
 *          (i) HRDEVENT hEvent;    - イベントハンドル
 *
 * 戻り値:
 *          RDST_NO_ERROR       :正常終了
 *          RDST_NO_ERROR以外   :異常終了
 *
 * 機能説明:
 *          本関数は、RDSTGetEvent内で呼び出される関数である。
 *          イベントシステムからイベントが取得された時に呼び出される
 *          関数であり、イベント取得時に付加処理が必要であれば
 *          本関数内に記述する。
 *          サンプル版では、nEventCountから取得されたイベント数を
 *          減らし、イベント数が0になった場合にイベントハンドルを
 *          非シグナル状態にしている。
 *
 */
RDST_RESULT FPIOnGetEvent( HRDEVENT hEvent )
{
    /* イベントカウンタが0になったらイベント待ち用セマフォのシグナル状態を解除する */
    /* (複数のイベントが同時に発生した場合、全てのイベント処理を完了して初めて     */
    /*  セマフォがシグナル解除になるようにする)                                    */
    if(hEvent->uiCount == 0 ) {
        if(ResetEvent(hEvent->hEventWait) == 0){
            FABORTERROR( RDST_ERROR_RESET_EVENT_SEMAPHORE );
            return RDST_ERROR_RESET_EVENT_SEMAPHORE;
        }
    }

    return RDST_NO_ERROR;
}

/*
 * 機能:
 *          イベント待ち処理
 *
 * 形式:
 *          #include "fpievent.h"
 *          RDST_RESULT FPIWaitEvent( HRDEVENT hEvent, INT32 lTimeOut );
 *
 * 引数:
 *          (i) HRDEVENT hEvent;    - イベントハンドル
 *          (i) INT32    lTimeOut;  - タイムアウト時間[ms]
 *                                      >= 0 : 指定時間待つ
 *                                        -1 : 無限時間待つ
 *
 * 戻り値:
 *          RDST_NO_ERROR       :正常終了
 *          RDST_NO_ERROR以外   :異常終了
 *
 * 機能説明:
 *          本関数は、RDSTGetEvent内で呼び出される関数である。
 *          本関数では、RDSTGetEvent呼び出した場合必ず呼び出され、
 *          登録されているイベントが0の場合、lTimeOut時間イベント
 *          発生を待つ。
 *          サンプル版では、MsgWaitForMultipleObjectsを用い、イベント
 *          ハンドルとWindowsメッセージでどちらかが発生するまでイベント
 *          待ちを行う。
 *
 */
RDST_RESULT FPIWaitEvent( HRDEVENT hEvent, INT32 lTimeOut )
{
    DWORD dwRet;
    DWORD dwTimeOut;

    if( hEvent->hEventWait == NULL ){
        FABORTERROR( RDST_ERROR_EVENT_SEMAPHORE );
        return RDST_ERROR_EVENT_SEMAPHORE;
    }

    if( lTimeOut == -1 ){
        dwTimeOut = INFINITE;
    }else{
        dwTimeOut = lTimeOut;
    }

    dwRet = MsgWaitForMultipleObjects( 1, &hEvent->hEventWait, FALSE, dwTimeOut, QS_ALLEVENTS );
    if( dwRet != WAIT_OBJECT_0 && dwRet != WAIT_OBJECT_0 + 1 ){
        FABORTERROR( RDST_ERROR_SEVENT_SEMAPHORE );
        return RDST_ERROR_SEVENT_SEMAPHORE;
    }

    return RDST_NO_ERROR;
}

/*
 * 機能:
 *          イベントセマフォ取得処理
 *
 * 形式:
 *          #include "fpievent.h"
 *          RDST_RESULT FPIGetEventSemaphore( HRDEVENT hEvent, INT32 lTimeOut );
 *
 * 引数:
 *          (i) HRDEVENT hEvent;    - イベントハンドル
 *          (i) INT32    lTimeOut;  - タイムアウト時間[ms]
 *                                      >= 0 : 指定時間待つ
 *                                        -1 : 無限時間待つ
 *
 * 戻り値:
 *          RDST_NO_ERROR       :正常終了
 *          RDST_NO_ERROR以外   :異常終了
 *
 * 機能説明:
 *          本関数は、RDSTSetEvent、RDSTGetEvent内で呼び出される関数
 *          である。本関数は、セマフォの取得を行う。
 *          サンプル版では、WaitForSingleObjectを用い、セマフォ用イベント
 *          ハンドル待ちを行う。
 *
 */
RDST_RESULT FPIGetEventSemaphore( HRDEVENT hEvent, INT32 lTimeOut )
{
    DWORD dwTimeOut;

    if( hEvent == NULL ) {
        FABORTERROR( RDST_ERROR_INVALID_ARG );
        return RDST_ERROR_INVALID_ARG;
    }

    if( lTimeOut == -1 ){
        dwTimeOut = INFINITE;
    }else{
        dwTimeOut = lTimeOut;
    }

    if( WaitForSingleObject( hEvent->hEventSemaphore, dwTimeOut ) != WAIT_OBJECT_0 ){
        FABORTERROR( RDST_ERROR_SEVENT_SEMAPHORE );
        return RDST_ERROR_SEVENT_SEMAPHORE;
    }

    return RDST_NO_ERROR;
}

/*
 * 機能:
 *          イベントセマフォ解放処理
 *
 * 形式:
 *          #include "fpievent.h"
 *          RDST_RESULT FPIReleaseEventSemaphore( HRDEVENT hEvent );
 *
 * 引数:
 *          (i) HRDEVENT hEvent;    - イベントハンドル
 *
 * 戻り値:
 *          RDST_NO_ERROR       :正常終了
 *          RDST_NO_ERROR以外   :異常終了
 *
 * 機能説明:
 *          本関数は、RDSTSetEvent、RDSTGetEvent内で呼び出される関数
 *          である。本関数は、セマフォの解放を行う。
 *          サンプル版では、セマフォの解放をしている。
 *
 */
RDST_RESULT FPIReleaseEventSemaphore( HRDEVENT hEvent )
{
    long lPreCount;

    if( ReleaseSemaphore(hEvent->hEventSemaphore, 1, &lPreCount) == 0 ){
        FABORTERROR( RDST_ERROR_SET_EVENT_SEMAPHORE );
        return RDST_ERROR_SET_EVENT_SEMAPHORE;
    }
    return RDST_NO_ERROR;
}
