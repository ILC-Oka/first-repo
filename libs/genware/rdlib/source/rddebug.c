/*==============================================================================*/
/* Copyright(C) INTERNATIONAL LABORATORY CORPORATION 2007, All Rights Reserved. */
/*==============================================================================*/
#include "rduser.h"
#include "rdstate.h"
#include "fpidebug.h"

/*
 * 機能:
 *          デバッグ用文字出力処理初期化
 *
 * 形式:
 *          #include “rdstate.h”
 *          RDST_RESULT RDInitDebug( void *pInitParam  );
 *
 * 引数:
 *          (i) void *pInitParam;       - 初期化用パラメータ
 *
 * 戻り値:  RDST_NO_ERROR           :正常終了
 *          RDST_ERROR_DEBUG_INIT   :初期化失敗
 *
 * 機能説明:
 *          状態遷移デバッグを行うための出力処理を初期化する。
 *
 */
RDST_RESULT RDInitDebug( void *pInitParam )
{
    return FPIInitDebug( pInitParam );
}

/*
 * 機能:
 *          デバッグ用文字出力処理終了処理
 *
 * 形式:
 *          #include “rdstate.h”
 *          RDST_RESULT RDQuitDebug( void *pQuitParam  );
 *
 * 引数:
 *          (i) void *pQuitParam;       - 終了処理用パラメータ
 *
 * 戻り値:  RDST_NO_ERROR           :正常終了
 *          RDST_ERROR_DEBUG_INIT   :初期化失敗
 *
 * 機能説明:
 *          状態遷移デバッグを行うための出力処理を終了する。
 *
 */
RDST_RESULT RDQuitDebug( void *pQuitParam )
{
    return FPIQuitDebug( pQuitParam );
}

/*
 * 機能:
 *          デバッグ用文字列出力処理
 *
 * 形式:
 *          #include “rdstate.h”
 *          RDST_RESULT RDOutputDebug( UINT8* lpszModeName, 
 *                                     UINT32 ulCnt, 
 *                                     RDST_HDLR_RET oldSt,
 *                                     RDST_HDLR_RET nowSt,
 *                                     RDST_EVENT_ID event,
 *                                     RDST_LPARAM lpLParam,
 *                                     RDST_UPARAM upUParam,
 *                                     INT32 divInfo,
 *                                     INT32 divInfoEntry,
 *                                     INT32 divInfoExit );
 *
 * 引数:
 *          (i) UINT8* lpszModeName;    - モード名称文字列
 *          (i) UINT32 ulCnt;           - デバッグ出力番号
 *          (i) RDST_HDLR_RET oldSt;    - 遷移前状態
 *          (i) RDST_HDLR_RET nowSt;    - 遷移後状態
 *          (i) RDST_EVENT_ID event;    - イベントID
 *          (i) RDST_LPARAM lpLParam;   - イベントパラメータ1
 *          (i) RDST_UPARAM upUParam;   - イベントパラメータ2
 *          (i) INT32 divInfo;          - 条件分岐情報
 *          (i) INT32 divInfoEntry;     - Entry関数条件分岐情報
 *          (i) INT32 divInfoExit;      - Exit関数条件分岐情報
 *
 * 戻り値:
 *          RDST_NO_ERROR:          エラーなし
 *          RDST_ERROR_DEBUG_PRINT: エラー
 *
 * 機能説明:
 *          状態遷移デバッグを行うための遷移情報を出力する。
 *
 */
RDST_RESULT RDOutputDebug( UINT8* lpszModeName, UINT32 ulCnt, RDST_HDLR_RET oldSt, RDST_HDLR_RET nowSt, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam, INT32 divInfo, INT32 divInfoEntry, INT32 divInfoExit )
{
    return FPIOutputDebug( lpszModeName, ulCnt, oldSt, nowSt, event, lpLParam, upUParam, divInfo, divInfoEntry, divInfoExit );
}

/*
 * 機能:
 *          デバッグ用任意文字列出力処理
 *
 * 形式:
 *          #include “rdstate.h”
 *          RDST_RESULT RDPrintDebug( UINT8* lpszString );
 *
 * 引数:
 *          (i) UINT8* lpszString;- 出力文字列
 *
 * 戻り値:
 *          RDST_NO_ERROR:      エラーなし
 *          RDST_NO_ERROR以外:  エラー
 * 機能説明:
 *          デバッグ用の任意文字列の出力を行う。
 *
 */
RDST_RESULT RDPrintDebug( UINT8* lpszString )
{
    return FPIPrintDebug( lpszString );
}
