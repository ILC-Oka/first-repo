/*==============================================================================*/
/* Copyright(C) INTERNATIONAL LABORATORY CORPORATION 2007, All Rights Reserved. */
/*==============================================================================*/
#include <stdio.h>
#include "rduser.h"
#include "rdstate.h"
#include "fpidebug.h"
#include "stdio.h"
#include "rdevent.h"


/*
 * 機能:
 *          デバッグ入出力の初期化
 *
 * 形式:
 *          #include "fpidebug.h"
 *          RDST_RESULT FPIInitDebug( void );
 *
 * 引数:
 *          (i) void *pInitParam;       - 初期化用パラメータ
 *
 * 戻り値:  RDST_NO_ERROR           :正常終了
 *          RDST_ERROR_DEBUG_INIT   :初期化失敗
 *
 * 機能説明:
 *          状態遷移デバッグを行うための遷移情報を出力する。
 *
 */
RDST_RESULT FPIInitDebug( void *pInitParam )
{
    return RDST_NO_ERROR;
}

/*
 * 機能:
 *          デバッグ入出力の終了処理
 *
 * 形式:
 *          #include "fpidebug.h"
 *          RDST_RESULT FPIQuitDebug( void );
 *
 * 引数:
 *          (i) void *pQuitParam;       - 終了処理用パラメータ
 *
 * 戻り値:  RDST_NO_ERROR           :正常終了
 *          RDST_ERROR_DEBUG_INIT   :初期化失敗
 *
 * 機能説明:
 *          状態遷移デバッグを行うための遷移情報を出力する。
 *
 */
RDST_RESULT FPIQuitDebug( void *pQuitParam )
{
    return RDST_NO_ERROR;
}

/*
 * 機能:
 *          デバッグ用状態遷移情報の出力処理
 *
 * 形式:
 *          #include "fpidebug.h"
 *          RDST_RESULT FPIOutputDebug( UINT8* lpszModeName, 
 *                                      UINT32 ulCnt, 
 *                                      RDST_HDLR_RET oldState,
 *                                      RDST_HDLR_RET nowState,
 *                                      RDST_EVENT_ID event,
 *                                      RDST_LPARAM lpLParam,
 *                                      RDST_UPARAM upUParam,
 *                                      INT32 divInfo,
 *                                      INT32 divInfoEntry,
 *                                      INT32 divInfoExit );
 *
 * 引数:
 *          (i) UINT8* lpszModeName;    - モード名称文字列
 *          (i) UINT32 ulCnt;           - デバッグ出力番号
 *          (i) RDST_HDLR_RET oldState; - 遷移前状態
 *          (i) RDST_HDLR_RET nowState; - 遷移後状態
 *          (i) RDST_EVENT_ID event;    - イベントID
 *          (i) RDST_LPARAM lpLParam;   - イベントパラメータ1
 *          (i) RDST_UPARAM upUParam;   - イベントパラメータ2
 *          (i) INT32 divInfo;          - 条件分岐情報
 *          (i) INT32 divInfoEntry;     - Entry関数条件分岐情報
 *          (i) INT32 divInfoExit;      - Exit関数条件分岐情報
 *
 * 戻り値:  RDST_NO_ERROR           :正常終了
 *          RDST_ERROR_DEBUG_PRINT  :文字列出力失敗
 *
 * 機能説明:
 *          状態遷移デバッグを行うための遷移情報を出力する。
 *
 */
RDST_RESULT FPIOutputDebug( UINT8* lpszModeName, UINT32 ulCnt, RDST_HDLR_RET oldState, RDST_HDLR_RET nowState, RDST_EVENT_ID event,  RDST_LPARAM lpLParam, RDST_UPARAM upUParam, INT32 divInfo, INT32 divInfoEntry, INT32 divInfoExit )
{
    UINT8 szBuff[128];
    // sprintf_s(szBuff, 128, "[%s: state-log %04d][%04x -> %04x][%08x][%d][%d][%d][%08x][%08x]\n", lpszModeName, ulCnt, oldState, nowState, event, divInfo, divInfoEntry, divInfoExit, (UINT32)lpLParam, (UINT32)upUParam );

    return FPIPrintDebug( szBuff );
}

/*
 * 機能:
 *          デバッグ用文字列の出力処理
 *
 * 形式:
 *          #include "fpidebug.h"
 *          RDST_RESULT FPIPrintDebug( UINT8* lpszString );
 *
 * 引数:
 *          (i) UINT8* lpszString;  - 出力文字列
 *
 * 戻り値:  RDST_NO_ERROR           :正常終了
 *          RDST_ERROR_DEBUG_PRINT  :文字列出力失敗
 *
 * 機能説明:
 *          デバッグのための文字列出力を行う。
 *
 */
RDST_RESULT FPIPrintDebug( UINT8* lpszString )
{
    printf( "%s", lpszString );
    return RDST_NO_ERROR;
}

