/**
 * @file NetworkConfigFuncs.cpp
 * @brief systemd-networkd設定更新機能の実装
 */
#include "NetworkConfigFuncs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fstream>
#include <sstream>

// ============================================================================
// Default Implementation of INetworkEnvironment
// ============================================================================
class RealNetworkEnvironment : public INetworkEnvironment {
public:
    virtual bool WriteTextFile(const std::string& path, const std::string& content) {
        FILE* fp = fopen(path.c_str(), "w");
        if (fp == NULL) {
            perror("Failed to open network config file");
            return false;
        }
        fprintf(fp, "%s", content.c_str());
        fclose(fp);
        return true;
    }

    virtual void Sync() {
        sync();
    }
};

// ============================================================================
// NetworkConfigController Implementation
// ============================================================================

/**
 * @brief コンストラクタ
 * @param[in] env 環境依存部へのインターフェース
 */
NetworkConfigController::NetworkConfigController(INetworkEnvironment* env) {
    if (env) {
        m_env = env;
        m_fIsEnvOwned = false;
    } else {
        m_env = new RealNetworkEnvironment();
        m_fIsEnvOwned = true;
    }
}

NetworkConfigController::~NetworkConfigController() {
    if (m_fIsEnvOwned && m_env) {
        delete m_env;
        m_env = NULL;
    }
}

/**
 * @brief サブネットマスク文字列からプレフィックス長を計算する
 * @param[in] netmask サブネットマスク (例: "255.255.255.0")
 * @return プレフィックス長 (例: 24), エラー時は -1
 */
int NetworkConfigController::NetmaskToPrefixLength(const std::string& netmask) {
    struct in_addr addr;
    if (inet_pton(AF_INET, netmask.c_str(), &addr) != 1) {
        return -1; // Invalid format
    }
    
    unsigned int mask = ntohl(addr.s_addr);
    int prefix_len = 0;
    
    // Count contiguous leading 1 bits
    while (mask & 0x80000000) {
        prefix_len++;
        mask <<= 1;
    }
    
    return prefix_len;
}

/**
 * @brief 設定ファイルの内容文字列を生成する
 * @param[in] ipAddr IPアドレス
 * @param[in] subnetMask サブネットマスク
 * @param[in] defaultGateway デフォルトゲートウェイ
 * @return 生成された設定ファイルの内容
 */
std::string NetworkConfigController::GenerateContent(const std::string& ipAddr, const std::string& subnetMask, const std::string& defaultGateway) {
    std::stringstream ss;
    int prefixLen = NetmaskToPrefixLength(subnetMask);
    if (prefixLen < 0) {
        prefixLen = 24; // Default fallback
    }

    ss << "[Match]\n";
    ss << "Name=eth0\n";
    ss << "\n";
    ss << "[Network]\n";

    if (!ipAddr.empty()) {
        ss << "Address=" << ipAddr << "/" << prefixLen << "\n";
    }

    if (!defaultGateway.empty() && defaultGateway != "0.0.0.0") {
        ss << "Gateway=" << defaultGateway << "\n";
    }

    return ss.str();
}

/**
 * @brief 設定ファイルを更新する
 * @param[in] ipAddr IPアドレス
 * @param[in] subnetMask サブネットマスク
 * @param[in] defaultGateway デフォルトゲートウェイ
 * @return true: 成功, false: 失敗
 */
bool NetworkConfigController::UpdateConfig(const std::string& ipAddr, const std::string& subnetMask, const std::string& defaultGateway) {
    std::string content = GenerateContent(ipAddr, subnetMask, defaultGateway);
    const char* configPath = "/etc/systemd/network/20-wired.network";
    
    if (m_env->WriteTextFile(configPath, content)) {
        m_env->Sync();
        return true;
    }
    return false;
}

// ============================================================================
// C-Wrapper Implementation
// ============================================================================

static INetworkEnvironment* g_pGlobalTestEnv = NULL;

void SetGlobalNetworkEnvironment(INetworkEnvironment* env) {
    g_pGlobalTestEnv = env;
}

int UpdateSystemdNetworkConfig(const char* ipAddr, const char* subnetMask, const char* defaultGateway) {
    if (ipAddr == NULL || subnetMask == NULL) {
        return -1;
    }

    // Use global test env if set, otherwise default behavior
    NetworkConfigController controller(g_pGlobalTestEnv);

    std::string sIp = ipAddr;
    std::string sMask = subnetMask;
    std::string sGw = (defaultGateway != NULL) ? defaultGateway : "";

    return controller.UpdateConfig(sIp, sMask, sGw) ? 0 : -1;
}
