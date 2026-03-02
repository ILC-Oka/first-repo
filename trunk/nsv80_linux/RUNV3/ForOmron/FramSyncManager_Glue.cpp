#include "runv3commoninclude.h"
#include "FramSyncController.h"
#include "../../../../libs/FgwLinux/Source/lib/EvtMem/FramFileBackend.h"
#include "run.h" 
#include <time.h>
#include <stdlib.h>
#include <stdio.h>


/**
 * @brief 実機環境（PTランタイム）向けの環境依存クラス実装
 */
class RunFramEnvironment : public IFramEnvironment {
public:
    PPANEL_RUN_GLOBAL m_prg;

    RunFramEnvironment() : m_prg(NULL) {}

    /**
     * @brief ランタイムコンテキストを設定する
     * @param prg グローバル構造体ポインタ
     */
    void SetContext(PPANEL_RUN_GLOBAL prg) {
        m_prg = prg;
    }

    /**
     * @brief 同期要求ビットを設定する
     * @param on true:ON, false:OFF
     */
    void SetSyncRequestBit(bool on) override {
        if (!m_prg) return;
        long lAdrCB = PANEL_SYSMEM_OM_OFFSET;
        // PNLSetCB( PPANEL_RUN_GLOBAL pRunGlobal, long lAdrs, WORD wData, int nPC )
        PNLSetCB(m_prg, lAdrCB + PANEL_SYSCB_FRAM_SYNC_REQ, on ? 1 : 0, 0); 
    }

    /**
     * @brief 同期要求ビットを取得する
     * @return true:ON, false:OFF
     */
    bool GetSyncRequestBit() override {
        if (!m_prg) return false;
        long lAdrCB = PANEL_SYSMEM_OM_OFFSET;
        // PNLGetCB( PPANEL_RUN_GLOBAL pRunGlobal, long lAdrs, int nPC ) return WORD
        WORD val = PNLGetCB(m_prg, lAdrCB + PANEL_SYSCB_FRAM_SYNC_REQ, 0);
        return (val != 0);
    }

    /**
     * @brief バックエンドの同期処理を実行する
     */
    void ExecuteBackendSync() override {
        // バックエンドの同期処理を呼び出す
        // force=0: dirtyの場合のみ
        FramBackend_Sync(0);
    }

    /**
     * @brief 設定ファイルから整数値を取得する
     * @param section セクション名
     * @param key キー名
     * @param defaultVal デフォルト値
     * @param filePath ファイルパス
     * @return 設定値
     */
    long GetConfigInt(const char* section, const char* key, long defaultVal, const char* filePath) override {
        char defStr[32];
        char retStr[32];
        sprintf(defStr, "%ld", defaultVal);
        
        // 設定値取得
        PNLGetPrivateProfileString(section, key, defStr, retStr, sizeof(retStr), filePath);
        
        return atol(retStr);
    }
};

static RunFramEnvironment g_env;
static FramSyncController g_controller(&g_env);

// ForOmron.cpp, Timer.cpp から呼び出すための公開関数

/**
 * @brief タイマーイベントハンドラ（C言語インターフェース）
 * @details 定期タイマーから呼び出され、同期判定ロジックを実行する。
 * @param pprgGlobal ランタイムグローバル構造体
 */
extern "C" void FramSync_OnTimer(PPANEL_RUN_GLOBAL pprgGlobal) {
    if (!pprgGlobal) return;
    g_env.SetContext(pprgGlobal);
    g_controller.OnTimer();
}

/**
 * @brief システム監視イベントハンドラ（C言語インターフェース）
 * @details システムチェックループから呼び出され、実際の同期書き込み処理を実行する。
 * @param pprgGlobal ランタイムグローバル構造体
 */
extern "C" void FramSync_OnSystemCheck(PPANEL_RUN_GLOBAL pprgGlobal) {
    if (!pprgGlobal) return;
    g_env.SetContext(pprgGlobal);
    g_controller.OnSystemCheck();
}
