#pragma once

#ifdef __cplusplus
#include <string>

/**
 * @brief ネットワーク設定に関わる環境依存部（ファイルシステム等）を抽象化するインターフェース
 * これによりファイル操作を伴わないユニットテストを可能にする
 */
class INetworkEnvironment {
public:
    virtual ~INetworkEnvironment() {}

    /**
     * @brief テキストファイルを書き込む
     * @param path ファイルパス
     * @param content 書き込む内容
     * @return true: 成功, false: 失敗
     */
    virtual bool WriteTextFile(const std::string& path, const std::string& content) = 0;

    /**
     * @brief ディスクへの同期(sync)を実行する
     */
    virtual void Sync() = 0;
};

/**
 * @brief systemd-networkd設定ファイルの生成と更新を制御するクラス
 */
class NetworkConfigController {
public:
    /**
     * @brief コンストラクタ
     * @param[in] env 環境依存部へのインターフェース（NULLの場合はデフォルトの実装を使用）
     */
    NetworkConfigController(INetworkEnvironment* env = nullptr);
    virtual ~NetworkConfigController();

    /**
     * @brief 設定ファイルを更新する
     * @param[in] ipAddr IPアドレス (例: "192.168.1.10")
     * @param[in] subnetMask サブネットマスク (例: "255.255.255.0")
     * @param[in] defaultGateway デフォルトゲートウェイ (例: "192.168.1.1")
     * @return true: 成功, false: 失敗
     */
    bool UpdateConfig(const std::string& ipAddr, const std::string& subnetMask, const std::string& defaultGateway);

    /**
     * @brief 設定ファイルの内容文字列を生成する（テスト用）
     * @param[in] ipAddr IPアドレス
     * @param[in] subnetMask サブネットマスク
     * @param[in] defaultGateway デフォルトゲートウェイ
     * @return 生成された設定ファイルの内容
     */
    std::string GenerateContent(const std::string& ipAddr, const std::string& subnetMask, const std::string& defaultGateway);

    /**
     * @brief サブネットマスク文字列からプレフィックス長を計算する
     * @param[in] netmask サブネットマスク (例: "255.255.255.0")
     * @return プレフィックス長 (例: 24), エラー時は -1
     */
    int NetmaskToPrefixLength(const std::string& netmask);

private:
    INetworkEnvironment* m_env;
    bool m_fIsEnvOwned; // m_envをこのクラスで確保したかどうかのフラグ
};

// Injection function for testing the global C wrapper
void SetGlobalNetworkEnvironment(INetworkEnvironment* env);

#endif // __cplusplus

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief systemdネットワーク設定ファイル(/etc/systemd/network/20-wired.network)を更新する
 * C言語から呼び出し可能なエントリーポイント
 * 
 * @param ipAddr        IP Address string (e.g. "192.168.1.10")
 * @param subnetMask    Subnet Mask string (e.g. "255.255.255.0")
 * @param defaultGateway Default Gateway string (e.g. "192.168.1.1") or NULL/empty
 * @return              0 on success, -1 on failure
 */
int UpdateSystemdNetworkConfig(const char* ipAddr, const char* subnetMask, const char* defaultGateway);

#ifdef __cplusplus
}
#endif

