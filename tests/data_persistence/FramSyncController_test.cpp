#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "FramSyncController.h"
#include <string>
#include <map>

using namespace testing;

class MockFramEnvironment : public IFramEnvironment {
public:
    MOCK_METHOD(void, SetSyncRequestBit, (bool on), (override));
    MOCK_METHOD(bool, GetSyncRequestBit, (), (override));
    MOCK_METHOD(void, ExecuteBackendSync, (), (override));
    // MOCK_METHOD(unsigned long, GetTickCountMs, (), (override));
    MOCK_METHOD(long, GetConfigInt, (const char* section, const char* key, long defaultVal, const char* filePath), (override));
};

class FramSyncControllerTest : public Test {
protected:
    MockFramEnvironment env;
    FramSyncController* controller;

    void SetUp() override {
        // Default mock behavior
        EXPECT_CALL(env, GetConfigInt(_, _, _, _))
            .WillRepeatedly(ReturnArg<2>());
            
        controller = new FramSyncController(&env);
    }

    void TearDown() override {
        delete controller;
    }
    
    // Helper to simulate timer ticks
    // Assuming 50ms period
    void TickTimer(int durationMs) {
        int ticks = durationMs / 50;
        for (int i = 0; i < ticks; i++) {
            controller->OnTimer();
        }
    }
};

/**
 * @brief 設定読み込み: 正常な設定ファイル
 * Config="[BackupMemory]\nSyncIntervalMs=10000" -> 同期間隔=10000
 */
TEST_F(FramSyncControllerTest, LoadConfig_Valid) {
    EXPECT_CALL(env, GetConfigInt(StrEq("BackupMemory"), StrEq("SyncIntervalMs"), _, StrEq("/etc/backup_memory.conf")))
        .WillOnce(Return(10000));
    
    // Interval=10000ms. 
    // Tick 9950ms -> No Trigger
    EXPECT_CALL(env, SetSyncRequestBit(true)).Times(0);
    controller->LoadConfig();
    TickTimer(9950);
    
    // Tick +50ms -> Trigger
    EXPECT_CALL(env, SetSyncRequestBit(true)).Times(1);
    TickTimer(50);
}

/**
 * @brief 設定読み込み: 不正なフォーマット, 空ファイル等 (Default fallback)
 * Config="[BackupMemory]\nSyncIntervalMs=abc" -> 同期間隔=30000(デフォルト)
 */
TEST_F(FramSyncControllerTest, LoadConfig_UseDefault) {
     EXPECT_CALL(env, GetConfigInt(_, _, _, _))
        .WillOnce(ReturnArg<2>()); // Return default (30000)
    
    EXPECT_CALL(env, SetSyncRequestBit(true)).Times(1);
    controller->LoadConfig();
    TickTimer(30000);
}

/**
 * @brief 設定読み込み: 負の値
 * Config="[BackupMemory]\nSyncIntervalMs=-100" -> 同期間隔=30000(デフォルト)
 */
TEST_F(FramSyncControllerTest, LoadConfig_Negative) {
    EXPECT_CALL(env, GetConfigInt(_, _, _, _))
        .WillOnce(Return(-100)); // Invalid negative
        
    EXPECT_CALL(env, SetSyncRequestBit(true)).Times(1);
    
    controller->LoadConfig();
    TickTimer(30000);
}

/**
 * @brief 設定読み込み: ゼロ
 * Config="[BackupMemory]\nSyncIntervalMs=0" -> 同期間隔=30000(デフォルト)
 */
TEST_F(FramSyncControllerTest, LoadConfig_Zero) {
    EXPECT_CALL(env, GetConfigInt(_, _, _, _))
        .WillOnce(Return(0)); // Invalid zero
        
    EXPECT_CALL(env, SetSyncRequestBit(true)).Times(1);
    
    controller->LoadConfig();
    TickTimer(30000);
}

/**
 * @brief 設定読み込み: オーバーフロー値 (最大値キャップ確認)
 * Config=999999999 -> 同期間隔=30000(デフォルト)
 */
TEST_F(FramSyncControllerTest, LoadConfig_Overflow) {
    // 1日(86400000ms)を超える値を返す
    EXPECT_CALL(env, GetConfigInt(_, _, _, _))
        .WillOnce(Return(90000000)); 
        
    EXPECT_CALL(env, SetSyncRequestBit(true)).Times(1);
    
    controller->LoadConfig();
    TickTimer(30000);
}

/**
 * @brief タイマー処理: 未経過
 * 間隔=10000; 経過=9000 -> $SB62=変化なし
 */
TEST_F(FramSyncControllerTest, OnTimer_NotElapsed) {
    // Set 10000
    EXPECT_CALL(env, GetConfigInt(_, _, _, _)).WillOnce(Return(10000));
    
    EXPECT_CALL(env, SetSyncRequestBit(_)).Times(0);
    
    controller->LoadConfig();
    TickTimer(9950);
}

/**
 * @brief タイマー処理: ちょうど経過/超過経過
 * 間隔=10000; 経過=10000 -> $SB62=ON
 */
TEST_F(FramSyncControllerTest, OnTimer_Elapsed) {
    // Config 10000
    EXPECT_CALL(env, GetConfigInt(_, _, _, _)).WillOnce(Return(10000));
    
    // EXACTLY 10000
    EXPECT_CALL(env, SetSyncRequestBit(true)).Times(1);
    
    controller->LoadConfig();
    TickTimer(10000);
}

/**
 * @brief タイマー処理: リセット後の再カウント確認
 * トリガー後に経過時間が0リセットされ、再度指定時間後にトリガーされるか
 */
TEST_F(FramSyncControllerTest, TimerResetAfterTrigger) {
    EXPECT_CALL(env, GetConfigInt(_, _, _, _)).WillOnce(Return(10000));
    
    // First trigger
    EXPECT_CALL(env, SetSyncRequestBit(true)).Times(1);
    controller->LoadConfig();
    TickTimer(10000);
    
    Mock::VerifyAndClearExpectations(&env);

    // Continue ticking... not yet
    EXPECT_CALL(env, SetSyncRequestBit(true)).Times(0);
    TickTimer(9950);
    
    Mock::VerifyAndClearExpectations(&env);
    
    // Second trigger
    EXPECT_CALL(env, SetSyncRequestBit(true)).Times(1);
    TickTimer(50);
}

/**
 * @brief システムチェック処理: ビットON
 * $SB62=TRUE -> ExecuteBackendSync呼び出し -> $SB62=FALSE
 */
TEST_F(FramSyncControllerTest, OnSystemCheck_BitOn) {
    EXPECT_CALL(env, GetSyncRequestBit()).WillOnce(Return(true));
    EXPECT_CALL(env, ExecuteBackendSync()).Times(1);
    EXPECT_CALL(env, SetSyncRequestBit(false)).Times(1);
    
    controller->OnSystemCheck();
}

/**
 * @brief システムチェック処理: ビットOFF
 * $SB62=FALSE -> ExecuteBackendSync呼び出されない
 */
TEST_F(FramSyncControllerTest, OnSystemCheck_BitOff) {
    EXPECT_CALL(env, GetSyncRequestBit()).WillOnce(Return(false));
    EXPECT_CALL(env, ExecuteBackendSync()).Times(0);
    
    controller->OnSystemCheck();
}

/**
 * @brief 異常系: 環境インターフェースがNULL
 */
TEST_F(FramSyncControllerTest, Construct_NullEnv) {
    FramSyncController nullController(nullptr);
    // 以下のメソッド呼び出しでクラッシュしないことを確認(ガード節が機能する)
    nullController.LoadConfig();
    nullController.OnTimer();
    nullController.OnSystemCheck();
}
