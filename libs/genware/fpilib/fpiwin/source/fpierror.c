/*==============================================================================*/
/* Copyright(C) INTERNATIONAL LABORATORY CORPORATION 2007, All Rights Reserved. */
/*==============================================================================*/
#include "rdstate.h"
#include "fpidebug.h"
#include "fpierror.h"
#include <stdio.h>

/*
 * 機能:
 *          エラー通知処理
 *
 * 形式:
 *          #include "fpierror.h"
 *          RDST_RESULT FPIAbortError( UINT16 usErrorCode,
 *                                     char *pszFileName,
 *                                     unsigned long ulLine);
 *
 * 引数:
 *          (i) UINT16 usErrorCode;     - エラーコード
 *          (i) UINT8 *pszFileName;     - エラー発生ファイル名
 *          (i) UINT32 ulLine;          - エラー発生行数
 *
 * 戻り値:
 *          なし
 *
 * 機能説明:
 *          本関数は、RD-LIB/FPIにおいて発生したエラー情報を、
 *          ユーザアプリケーションに通知する機能を持つ。
 *          引数で渡されたエラー情報を、ユーザ独自記述処理に渡すことに
 *          よって、エラー情報通知を行う。
 *          本サンプル版では、エラー情報をエラー文字列出力処理に対して
 *          出力する。
 *
 */
void FPIAbortError( UINT16 usErrorCode, UINT8 *pszFileName, UINT32 ulLine)
{
    UINT8 szBuff[128];
#if _MSC_VER >= 1400
    /* Visual Studio 2005用処理 */
    sprintf_s(szBuff, 128, "FPIAbortError[%.04d]%s:%d\r\n",usErrorCode, pszFileName, ulLine);
#else
    /* Visual Studio .NET 2003以前用処理 */
    sprintf(szBuff, "FPIAbortError[%.04d]%s:%d\r\n",usErrorCode, pszFileName, ulLine);
#endif

    FPIPrintDebug( szBuff );
}
