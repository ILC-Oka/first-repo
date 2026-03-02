#pragma once

// 周辺機能へのアクセスを抽象化するインターフェース
// これによりハードウェア依存部やOS依存部を切り離し、C0カバレッジテストを可能にする
class IFramEnvironment {
public:
    virtual ~IFramEnvironment() {}
    
    /**
     * @brief 同期要求ビット($SB62)を設定する
     * @param on true: ON, false: OFF
     */
    virtual void SetSyncRequestBit(bool on) = 0;
    
    /**
     * @brief 同期要求ビット($SB62)の状態を取得する
     * @return true: ON, false: OFF
     */
    virtual bool GetSyncRequestBit() = 0;
    
    /**
     * @brief FRAMの同期処理(syncFRAM)を実行する
     */
    virtual void ExecuteBackendSync() = 0;
    
    /**
     * @brief 設定ファイルから整数値を取得する(GetPrivateProfileInt相当)
     * @param section セクション名
     * @param key キー名
     * @param defaultVal デフォルト値
     * @param filePath ファイルパス
     * @return 設定値
     */
    virtual long GetConfigInt(const char* section, const char* key, long defaultVal, const char* filePath) = 0;
};

class FramSyncController {
public:
    /**
     * @brief コンストラクタ
     * @param env 環境依存部へのインターフェース
     */
    FramSyncController(IFramEnvironment* env);
    virtual ~FramSyncController();
    
    /**
     * @brief 定期的なタイマー処理から呼び出す(例: 50ms周期)
     * 時間経過を監視し、必要なら同期要求ビットをONにする
     */
    void OnTimer();
    
    /**
     * @brief システムのアイドル時などのチェック処理から呼び出す
     * 同期要求ビットがONの場合、実際の同期処理を実行する
     */
    void OnSystemCheck();
    
    /**
     * @brief 設定ファイルを読み込む
     */
    void LoadConfig();

private:
    IFramEnvironment* m_env;
    unsigned long m_intervalMs; // 設定周期(ms)
    unsigned long m_elapsedMs;  // 最終同期からの経過時間(ms)
    bool m_initialized;
    
    static const unsigned long DEFAULT_INTERVAL_MS = 30000;
    static const unsigned long MAX_INTERVAL_MS = 24 * 60 * 60 * 1000; // 1日（適当な上限）
    static const unsigned long TIMER_PERIOD_MS = 50; // タイマー呼び出し周期   //TODO:タイマーは50msにみえるが 
};
