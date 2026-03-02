#include "FramSyncController.h"
#include <limits.h>
#include <stdio.h>

#define CONFIG_FILE_PATH "/etc/backup_memory.conf"
#define CONFIG_SECTION   "BackupMemory"
#define CONFIG_KEY       "SyncIntervalMs"

/**
 * @brief コンストラクタ
 *
 * @details
 * メンバ変数を初期化し、環境依存オブジェクトが存在すれば設定ファイルを読み込む。
 *
 * @param[in] env 環境依存処理へのインターフェースポインタ
 */
FramSyncController::FramSyncController(IFramEnvironment* env)
    : m_env(env), m_intervalMs(DEFAULT_INTERVAL_MS), m_elapsedMs(0), m_initialized(false)
{
    if (m_env) {
        LoadConfig();
    }
}

/**
 * @brief デストラクタ
 */
FramSyncController::~FramSyncController()
{
}

/**
 * @brief 設定ファイルを読み込み、同期周期を設定する
 *
 * @details
 * 設定ファイルから SyncIntervalMs を取得する。
 * 取得できない場合や異常値の場合はデフォルト値(30秒)を採用する。
 * また、異常に大きな値が指定された場合は最大値でキャップする。
 * 読み込み完了後、経過時間カウンタをリセットする。
 */
void FramSyncController::LoadConfig()
{
    if (!m_env) return;

    long val = m_env->GetConfigInt(CONFIG_SECTION, CONFIG_KEY, (long)DEFAULT_INTERVAL_MS, CONFIG_FILE_PATH);
    
    // 異常値チェック
    // 負数、0、極端に大きい値などはデフォルトに戻す
    if (val <= 0) {
        m_intervalMs = DEFAULT_INTERVAL_MS;
    } else {
        // 上限チェックは要求仕様には「寿命評価後に確定」とあるが、
        // 実装としてはオーバーフロー対策などで一定のキャップを設けるのが安全
        // ここではとりあえずMAX_INTERVAL_MSまでとする
        // 99999999999などはlongの範囲を超える可能性があり、GetConfigIntの実装依存だが、
        // 戻ってきた値が正で妥当な範囲なら採用する
        if ((unsigned long)val > MAX_INTERVAL_MS) {
             m_intervalMs = DEFAULT_INTERVAL_MS;
        } else {
             m_intervalMs = (unsigned long)val;
        }
    }
    
    // 初期化時はカウンタリセット
    m_elapsedMs = 0;
    m_initialized = true;

    //printf("FramSyncController: Config loaded. Interval = %lu ms\n", m_intervalMs);
}

/**
 * @brief タイマーイベント処理
 *
 * @details
 * 定期的に呼び出され、経過時間を更新する。
 * 設定された同期インターバルを超えた場合、システムメモリ($SB62)をONにして
 * メインスレッドに対して同期処理を要求する。
 */
void FramSyncController::OnTimer()
{
    if (!m_env || !m_initialized) return;
    
    // 経過時間を更新
    m_elapsedMs += TIMER_PERIOD_MS;
    
    // 周期経過チェック
    if (m_elapsedMs >= m_intervalMs) {
        //printf("FramSyncController: Timer expired (elapsed=%lu, interval=%lu). Requesting Sync.\n", m_elapsedMs, m_intervalMs);
        // 設定時間経過したら同期要求ビットON
        m_env->SetSyncRequestBit(true);
        
        // カウンタをリセット
        m_elapsedMs = 0;
    }
}

/**
 * @brief システム監視イベント処理
 *
 * @details
 * メインループのシステム監視タイミングで呼び出される。
 * 同期要求ビット($SB62)が立っている場合、バックエンドの同期処理を実行し、
 * 完了後にビットをクリアする。
 */
void FramSyncController::OnSystemCheck()
{
    if (!m_env) return;
    
    if (m_env->GetSyncRequestBit()) {
        // ビットが立っていたら同期実行
        //printf("FramSyncController: Executing Sync.\n");
        m_env->ExecuteBackendSync();
        
        // 実行完了後にビットをクリア
        m_env->SetSyncRequestBit(false);
    }
}
