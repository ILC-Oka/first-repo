/*==============================================================================*/
/* Copyright(C) INTERNATIONAL LABORATORY CORPORATION 2007, All Rights Reserved. */
/*==============================================================================*/
#include "rdstate.h"
#include "fpisemaphore.h"
#include "fpierror.h"

#include <windows.h>

/*
 * 機能:
 *          状態遷移用排他制御の初期化
 *
 * 形式:
 *          #include "rdstate.h"
 *          #include "fpisemaphore.h"
 *          RDST_RESULT FPIInitHandlerSemaphore( HRDSTATE hState );
 *
 * 引数:
 *          (i) HRDSTATE hState;                - 状態遷移ハンドル
 *
 * 戻り値:
 *          RDST_NO_ERROR:      正常終了
 *          RDST_NO_ERROR以外:  異常終了
 *
 * 機能説明:
 *          状態遷移に対する排他制御の初期化を行う。
 *
 */
RDST_RESULT FPIInitHandlerSemaphore( HRDSTATE hState )
{
    if( hState == NULL ) {
        FABORTERROR( RDST_ERROR_INVALID_ARG );
        return RDST_ERROR_INVALID_ARG;
    }

    /* ハンドラ実行排他制御用セマフォ生成 */
    hState->hHandlerSemaphore = CreateSemaphore(NULL, 1, 1, NULL);

    /* 状態遷移ハンドルにセマフォ情報を格納 */
    if(hState->hHandlerSemaphore == NULL) {
        FABORTERROR( RDST_ERROR_INIT_HANDLER_SEMAPHORE );
        return RDST_ERROR_INIT_HANDLER_SEMAPHORE;
    }

    return RDST_NO_ERROR;
}


/*
 * 機能:
 *          状態遷移用排他制御の終了
 *
 * 形式:
 *          #include "rdstate.h"
 *          #include "fpisemaphore.h"
 *          RDST_RESULT FPIQuitHandlerSemaphore( HRDSTATE hState );
 *
 * 引数:
 *          (i) HRDSTATE hState;    - 状態遷移ハンドル
 *
 * 戻り値:
 *          RDST_NO_ERROR:      正常終了
 *          RDST_NO_ERROR以外:  異常終了
 *
 * 機能説明:
 *          状態遷移に対する排他制御の終了処理を行う。
 *
 */
RDST_RESULT FPIQuitHandlerSemaphore( HRDSTATE hState )
{
    if( hState == NULL ) {
        FABORTERROR( RDST_ERROR_INVALID_ARG );
        return RDST_ERROR_INVALID_ARG;
    }

    /* ハンドラ実行排他制御用セマフォ破棄 */
    if(hState->hHandlerSemaphore == NULL) {
        FABORTERROR( RDST_ERROR_INVALID_ARG );
        return RDST_ERROR_INVALID_ARG;
    } else {
        CloseHandle(hState->hHandlerSemaphore);
    }

    return RDST_NO_ERROR;
}

/*
 * 機能:
 *          状態遷移用排他取得処理
 *
 * 形式:
 *          #include "rdstate.h"
 *          #include "fpisemaphore.h"
 *          RDST_RESULT FPIGetHandlerSemaphore( HRDSTATE hState );
 *
 * 引数:
 *          (i) HRDSTATE hState;    - 状態遷移ハンドル
 *          (i) INT32    lTimeOut;  - タイムアウト時間[ms]
 *                                      >= 0 : 指定時間待つ
 *                                        -1 : 無限時間待つ
 *
 * 戻り値:
 *          RDST_NO_ERROR:      正常終了
 *          RDST_NO_ERROR以外:  異常終了
 *
 * 機能説明:
 *          状態遷移に対する排他制御の取得処理を行う。
 *
 */
RDST_RESULT FPIGetHandlerSemaphore( HRDSTATE hState, INT32 lTimeOut )
{
    DWORD dwTimeOut;

    if( hState == NULL ) {
        FABORTERROR( RDST_ERROR_INVALID_ARG );
        return RDST_ERROR_INVALID_ARG;
    }

    if( lTimeOut == -1 ){
        dwTimeOut = INFINITE;
    }else{
        dwTimeOut = lTimeOut;
    }

    if( WaitForSingleObject( hState->hHandlerSemaphore, dwTimeOut ) != WAIT_OBJECT_0 ){
        FABORTERROR( RDST_ERROR_GET_HANDLER_SEMAPHORE );
        return RDST_ERROR_GET_HANDLER_SEMAPHORE;
    }

    return RDST_NO_ERROR;
}

/*
 * 機能:
 *          状態遷移用排他解放処理
 *
 * 形式:
 *          #include "rdstate.h"
 *          #include "fpisemaphore.h"
 *          RDST_RESULT FPIReleaseHandlerSemaphore( HRDSTATE hState );
 *
 * 引数:
 *          (i) HRDSTATE hState;                - 状態遷移ハンドル
 *
 * 戻り値:
 *          RDST_NO_ERROR:      正常終了
 *          RDST_NO_ERROR以外:  異常終了
 *
 * 機能説明:
 *          状態遷移に対する排他制御の解放処理を行う。
 *
 */
RDST_RESULT FPIReleaseHandlerSemaphore( HRDSTATE hState )
{
    long lPreCount;

    if( hState == NULL ) {
        FABORTERROR( RDST_ERROR_INVALID_ARG );
        return RDST_ERROR_INVALID_ARG;
    }

    if( ReleaseSemaphore(hState->hHandlerSemaphore, 1, &lPreCount) == 0 ){
        FABORTERROR( RDST_ERROR_SET_HANDLER_SEMAPHORE );
        return RDST_ERROR_SET_HANDLER_SEMAPHORE;
    }

    return RDST_NO_ERROR;
}
