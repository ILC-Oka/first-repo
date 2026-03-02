/*==============================================================================*/
/* Copyright(C) INTERNATIONAL LABORATORY CORPORATION 2007, All Rights Reserved. */
/*==============================================================================*/
#include "rdstate.h"

/*
 * 機能:
 *          RD-LIBのバージョン番号取得処理
 *
 * 形式:
 *          #include “rdstate.h”
 *          UINT32 RDGetVersionNo( void );
 *
 * 引数:
 *          なし
 *
 * 戻り値:  バージョン番号(16進数)
 *          0x0nnmmooo
 *            nn  : メジャーバージョン番号(BCD表記)
 *            mm  : マイナーバージョン番号(BCD表記)
 *            ooo : 不具合修正バージョン番号(BCD表記)
 *
 *          例) Ver 1.23.456の場合
 *            バージョン番号 : 0x00123456
 *
 * 機能説明:
 *          RD-LIBのバージョン番号を取得する。
 *
 */
UINT32 RDGetVersionNo( void )
{
    return RD_VERSION_NO;
}

/*
 * 機能:
 *          RD-LIBのサポートバージョン情報取得処理
 *
 * 形式:
 *          #include “rdstate.h”
 *          RDST_RESULT RDIsSupportVersion( UINT32 versionNo );
 *
 * 引数:
 *          (i) UINT32 versionNo;       - 問い合わせバージョン番号
 *
 * 戻り値:  サポートの有無
 *            RD_VERSION_SUPPORT_OK     : 問い合わせバージョン番号をサポート
 *            RD_VERSION_SUPPORT_NG     : 問い合わせバージョン番号を非サポート
 *
 * 機能説明:
 *          問い合わせたバージョン番号に対して、RD-LIBのサポートの有無情報
 *          を取得する。
 *
 */
UINT32 RDIsSupportVersion( UINT32 versionNo )
{
    UINT32 result = RD_VERSION_SUPPORT_NG;

    if( RD_VERSION_NO >= versionNo ) {
        result = RD_VERSION_SUPPORT_OK;
    }

    return result;
}
