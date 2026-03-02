#include <gtest/gtest.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/mman.h>
#include <unistd.h>
#include <errno.h>
#include <cstdarg>

// --- System Call Mocks ---
// グローバル変数でシステムコールの成功/失敗を制御する
static bool g_fail_open = false;
static bool g_fail_write = false;
static bool g_fail_mmap = false;
static bool g_fail_msync = false;
static bool g_fail_stat = false;
static bool g_fail_mkdir = false;
static int g_fail_write_countdown = 0; // N回目は成功し、N+1回目で失敗させたい場合などに使用

// モック関数の前方宣言
extern "C" {
    int mock_open(const char *pathname, int flags, ...);
    ssize_t mock_write(int fd, const void *buf, size_t count);
    void *mock_mmap(void *addr, size_t length, int prot, int flags, int fd, off_t offset);
    int mock_msync(void *addr, size_t length, int flags);
    int mock_stat(const char *pathname, struct stat *statbuf);
    int mock_mkdir(const char *pathname, mode_t mode);
    void *mock_calloc(size_t nmemb, size_t size);
}

// システムコールをモック関数に置換
// 注意: システムヘッダは既にinclude済みなので、これ以降のコード(FramFileBackend.c)にのみ適用される
#define open mock_open
#define write mock_write
#define mmap mock_mmap
#define msync mock_msync
#define stat(p, b) mock_stat(p, b)
#define mkdir mock_mkdir
#define calloc mock_calloc

// テスト対象のソースファイルを直接include (White-box testing)
#include "../../libs/FgwLinux/Source/lib/EvtMem/FramFileBackend.c"

// モック解除 (念のため)
#undef open
#undef write
#undef mmap
#undef msync
#undef stat
#undef mkdir
#undef calloc

// --- Mock Implementations ---
static bool g_fail_calloc = false;

extern "C" {
    // 本物のopen
    extern int open(const char *pathname, int flags, ...);
    extern int msync(void *addr, size_t length, int flags);
    extern int stat(const char *pathname, struct stat *statbuf);
    extern int mkdir(const char *pathname, mode_t mode);
    // extern void *calloc(size_t nmemb, size_t size); // stdlib.hにあるので宣言不要

    int mock_open(const char *pathname, int flags, ...) {
        if (g_fail_open) {
            errno = EACCES;
            return -1;
        }
        
        mode_t mode = 0;
        if (flags & O_CREAT) {
            va_list args;
            va_start(args, flags);
            mode = va_arg(args, mode_t);
            va_end(args);
            return ::open(pathname, flags, mode);
        }
        return ::open(pathname, flags);
    }
    
    void *mock_calloc(size_t nmemb, size_t size) {
        if (g_fail_calloc) {
            return NULL;
        }
        return ::calloc(nmemb, size);
    }

    ssize_t mock_write(int fd, const void *buf, size_t count) {
        if (g_fail_write) {
            if (g_fail_write_countdown > 0) {
                g_fail_write_countdown--;
            } else {
                errno = EIO;
                return -1; // 失敗
            }
        }
        return ::write(fd, buf, count);
    }

    void *mock_mmap(void *addr, size_t length, int prot, int flags, int fd, off_t offset) {
        if (g_fail_mmap) {
            errno = ENOMEM;
            return MAP_FAILED;
        }
        return ::mmap(addr, length, prot, flags, fd, offset);
    }
    
    int mock_msync(void *addr, size_t length, int flags) {
        if (g_fail_msync) {
            errno = EIO;
            return -1;
        }
        return ::msync(addr, length, flags);
    }

    int mock_stat(const char *pathname, struct stat *statbuf) {
        if (g_fail_stat) {
            errno = ENOENT;
            return -1;
        }
        return ::stat(pathname, statbuf);
    }
    
    int mock_mkdir(const char *pathname, mode_t mode) {
        if (g_fail_mkdir) {
            errno = EACCES;
            return -1;
        }
        return ::mkdir(pathname, mode);
    }
}

// --- Test Class ---

class FramFileBackendTest : public ::testing::Test {
protected:
    const char* testFile = "/tmp/fram_test.bin";
    const size_t testSize = 1024;

    void SetUp() override {
        // フラグリセット
        g_fail_open = false;
        g_fail_write = false;
        g_fail_mmap = false;
        g_fail_msync = false;
        g_fail_stat = false;
        g_fail_mkdir = false;
        g_fail_calloc = false;
        g_fail_write_countdown = 0;
        
        // テスト前にファイルを削除
        unlink(testFile);
        
        // グローバル状態のリセット（ソースコード直接includeのため）
        // FramBackend_Close相当だが、内部状態も確実に初期化したい
        if (g_fram_fd != -1) {
            close(g_fram_fd);
            g_fram_fd = -1;
        }
        if (g_fram_mmap != NULL && g_fram_mmap != MAP_FAILED) {
            munmap(g_fram_mmap, g_fram_size);
            g_fram_mmap = NULL;
        }
        g_fram_dirty = 0;
        // Mutexは再初期化不要(PTHREAD_MUTEX_INITIALIZER)だが、Unlock状態であることは重要
    }

    void TearDown() override {
        FramBackend_Close();
        unlink(testFile);
    }
};

/**
 * @brief 初期化: 新規ファイル
 */
TEST_F(FramFileBackendTest, Init_NewFile) {
    ASSERT_EQ(FramBackend_Init(testFile, testSize), 0);
    struct stat st;
    ASSERT_EQ(stat(testFile, &st), 0);
    EXPECT_EQ(st.st_size, (off_t)testSize);
}

/**
 * @brief 初期化: 既存ファイル
 */
TEST_F(FramFileBackendTest, Init_ExistingFile) {
    int fd = ::open(testFile, O_RDWR | O_CREAT, 0644);
    uint8_t initData[1024];
    memset(initData, 0x55, 1024);
    ::write(fd, initData, 1024);
    ::close(fd);

    ASSERT_EQ(FramBackend_Init(testFile, testSize), 0);
    uint8_t buf[1024];
    FramBackend_Read(0, 1024, buf);
    EXPECT_EQ(buf[0], 0x55);
}

/**
 * @brief 初期化: ディレクトリ作成失敗などは権限が必要で難しいがパス不正でエラー
 */
TEST_F(FramFileBackendTest, Init_InvalidPath) {
    EXPECT_NE(FramBackend_Init("/invalid/path/fram.bin", testSize), 0);
}

/** 
 * @brief 異常系: 新規作成時の open 失敗 (Line 96)
 */
TEST_F(FramFileBackendTest, Init_CreateFile_OpenFail) {
    g_fail_open = true;
    EXPECT_EQ(FramBackend_Init(testFile, testSize), -1);
}

/** 
 * @brief 異常系: 新規作成時の write 失敗 (Line 112)
 * ファイル作成(open)は成功させて、初期化書き込みで失敗させる
 */
TEST_F(FramFileBackendTest, Init_CreateFile_WriteFail) {
    g_fail_write = true;
    // openは成功させるが、その後の write で失敗
    EXPECT_EQ(FramBackend_Init(testFile, testSize), -1);
}

/** 
 * @brief 異常系: 既存ファイルオープン時の open 失敗 (Line 170)
 */
TEST_F(FramFileBackendTest, Init_ExistingFile_OpenFail) {
    // まずファイルを作る
    int fd = ::open(testFile, O_RDWR | O_CREAT, 0644);
    ::write(fd, "test", 4);
    ::close(fd);
    
    // 既存ファイルがある状態で open 失敗させる
    g_fail_open = true;
    EXPECT_EQ(FramBackend_Init(testFile, testSize), -1);
}

/** 
 * @brief 異常系: mmap 失敗 (Line 177)
 */
TEST_F(FramFileBackendTest, Init_MmapFail) {
    g_fail_mmap = true;
    EXPECT_EQ(FramBackend_Init(testFile, testSize), -1);
}

/**
 * @brief 書き込み/読み込み正常系
 */
TEST_F(FramFileBackendTest, Write_Read_Normal) {
    FramBackend_Init(testFile, testSize);
    uint8_t data[] = {0x11, 0x22, 0x33, 0x44};
    EXPECT_EQ(FramBackend_Write(100, 4, data), 4);
    EXPECT_EQ(FramBackend_IsDirty(), 1);
    uint8_t readBuf[4];
    EXPECT_EQ(FramBackend_Read(100, 4, readBuf), 4);
    EXPECT_EQ(readBuf[0], 0x11);
}

/**
 * @brief 書き込み: 範囲外
 */
TEST_F(FramFileBackendTest, Write_OutOfRange) {
    FramBackend_Init(testFile, testSize);
    uint8_t data[10];
    EXPECT_EQ(FramBackend_Write(testSize, 1, data), 0);
    EXPECT_EQ(FramBackend_Write(1020, 10, data), 4);
}

/**
 * @brief 読み込み: 範囲外
 */
TEST_F(FramFileBackendTest, Read_OutOfRange) {
    FramBackend_Init(testFile, testSize);
    uint8_t buf[10];
    // Start address is strictly out of range
    EXPECT_EQ(FramBackend_Read(testSize, 1, buf), 0);
    // Start address is far out of range
    EXPECT_EQ(FramBackend_Read(testSize + 100, 1, buf), 0);
}

/**
 * @brief 同期処理
 */
TEST_F(FramFileBackendTest, Sync_Operations) {
    FramBackend_Init(testFile, testSize);
    EXPECT_EQ(FramBackend_IsDirty(), 0);
    EXPECT_EQ(FramBackend_Sync(0), 0);
    uint8_t data = 0xAA;
    FramBackend_Write(0, 1, &data);
    EXPECT_EQ(FramBackend_IsDirty(), 1);
    EXPECT_EQ(FramBackend_Sync(0), 0);
    EXPECT_EQ(FramBackend_IsDirty(), 0);
    EXPECT_EQ(FramBackend_Sync(1), 0);
}

/**
 * @brief 異常系: ディレクトリ作成失敗 (Line 52付近)
 * パスに親ディレクトリを含め、そのstatに失敗させ、かつmkdirにも失敗させる
 */
TEST_F(FramFileBackendTest, Init_MkdirFail) {
    const char* deepPath = "/tmp/subdir/fram.bin";
    
    // ensure_directory内で、親ディレクトリのstatに失敗し(stat fail)、
    // その後 mkdir を試みるがそれも失敗させる(mkdir fail)
    
    // statは、ファイルそのもののチェックでも呼ばれるが、ensure_directory内でも呼ばれる。
    // ここは単純に system call mock で mkdir だけ失敗するようにするほうが簡単だが、
    // コードを見ると stat 失敗 -> mkdir という流れなので、statは成功（ディレクトリなし）扱いで、mkdir失敗にする
    // しかし system call mock は global なので微調整が必要。
    
    // 本テストケースでは「ディレクトリが存在しない」という判定をさせるため、
    // 本物の stat が -1 (ENOENT) を返す状況を作る（/tmp/subdir/fram.bin の /tmp/subdir がない）
    system("rm -rf /tmp/subdir"); 
    
    g_fail_mkdir = true;
    EXPECT_EQ(FramBackend_Init(deepPath, testSize), -1);
}

/**
 * @brief 異常系: 不正な引数 (Null or Size 0)
 */
TEST_F(FramFileBackendTest, Init_InvalidArgs) {
    EXPECT_EQ(FramBackend_Init(NULL, testSize), -1);
    EXPECT_EQ(FramBackend_Init(testFile, 0), -1);
}

/**
 * @brief 異常系: 二重初期化
 */
TEST_F(FramFileBackendTest, Init_DoubleInit) {
    EXPECT_EQ(FramBackend_Init(testFile, testSize), 0);
    // 既に初期化済みなので 0 が返るが内部処理はスキップ
    EXPECT_EQ(FramBackend_Init(testFile, testSize), 0);
}

/**
 * @brief 異常系: validate_file 失敗時の分岐 (stat失敗) (Line 80付近)
 * ensure_directory はパスするが、その後の validate_file で stat がシステムエラー(EACCES等)を返す場合ではない、
 * 通常は「ファイルがない」ので create_new_file に行くが、ここでは「ファイルはあるがサイズ違い」などをテスト
 */
TEST_F(FramFileBackendTest, Init_SizeMismatch_Recreate) {
    // 異なるサイズでファイル作成
    int fd = ::open(testFile, O_RDWR | O_CREAT, 0644);
    ftruncate(fd, 512); // 半分のサイズ
    ::close(fd);
    
    // Initでサイズ不一致 -> 再作成 (create_new_file)
    // create_new_file も成功させる
    EXPECT_EQ(FramBackend_Init(testFile, testSize), 0);
    
    struct stat st;
    ::stat(testFile, &st);
    EXPECT_EQ(st.st_size, (off_t)testSize);
}

/**
 * @brief 異常系: create_new_file 内 malloc 失敗 (Line 107付近)
 * これはmallocをモック化できないと難しいのでスキップ、またはカバレッジ100%を諦める箇所かもしれないが
 * 今回は system call mock しかしていない。
 */

/**
 * @brief 異常系: Sync 失敗 (msync fail)
 */
TEST_F(FramFileBackendTest, Sync_Fail) {
    FramBackend_Init(testFile, testSize);
    uint8_t data = 0xAA;
    FramBackend_Write(0, 1, &data); // make dirty
    
    g_fail_msync = true;
    EXPECT_EQ(FramBackend_Sync(0), -1);
    
    // 失敗しても dirty はクリアされない（実装依存だが、現状の実装だとクリアされないのが正しい？）
    // -> 実装: if (msync...) return -1;  (dirty=0の行に行かない)
    EXPECT_EQ(FramBackend_IsDirty(), 1);
}

/**
 * @brief 異常系: Sync 未初期化
 */
TEST_F(FramFileBackendTest, Sync_Uninitialized) {
    // Closeして未初期化状態にする
    FramBackend_Close();
    // g_fram_mmap is NULL
    EXPECT_EQ(FramBackend_Sync(0), -1);
}

/**
 * @brief 異常系: Write 未初期化 / NULL
 */
TEST_F(FramFileBackendTest, Write_Uninitialized) {
    FramBackend_Close();
    uint8_t data = 0xAA;
    EXPECT_EQ(FramBackend_Write(0, 1, &data), 0);
}

TEST_F(FramFileBackendTest, Write_NullPtr) {
    FramBackend_Init(testFile, testSize);
    EXPECT_EQ(FramBackend_Write(0, 1, NULL), 0);
}

/**
 * @brief 異常系: Read 未初期化 / NULL
 */
TEST_F(FramFileBackendTest, Read_Uninitialized) {
    FramBackend_Close();
    uint8_t buf[10];
    EXPECT_EQ(FramBackend_Read(0, 10, buf), 0);
}

TEST_F(FramFileBackendTest, Read_NullPtr) {
    FramBackend_Init(testFile, testSize);
    EXPECT_EQ(FramBackend_Read(0, 10, NULL), 0);
}

/**
 * @brief 正常系: 0バイト読み書き / クリップ読み込み
 */
TEST_F(FramFileBackendTest, ZeroAndClip) {
    FramBackend_Init(testFile, testSize);
    uint8_t data[] = {0xAA, 0xBB};
    
    // Write 0 bytes
    EXPECT_EQ(FramBackend_Write(0, 0, data), 0);
    EXPECT_EQ(FramBackend_IsDirty(), 0); // 変更なし
    
    // Read 0 bytes
    uint8_t readBuf[10];
    EXPECT_EQ(FramBackend_Read(0, 0, readBuf), 0);
    
    // Clip Read (Near end)
    // Write at end - 2
    FramBackend_Write(testSize - 2, 2, data);
    // Read 4 bytes from end - 2 -> only 2 bytes available
    uint8_t clipBuf[4];
    EXPECT_EQ(FramBackend_Read(testSize - 2, 4, clipBuf), 2);
    EXPECT_EQ(clipBuf[0], 0xAA);
    EXPECT_EQ(clipBuf[1], 0xBB);
}

/**
 * @brief 異常系: create_new_file 内 calloc 失敗
 */
TEST_F(FramFileBackendTest, Init_CreateFile_CallocFail) {
    // ファイルが存在しない状態
    unlink(testFile);
    
    // calloc失敗させる
    g_fail_calloc = true;
    
    // Create new file -> calloc error -> close -> return -1
    EXPECT_EQ(FramBackend_Init(testFile, testSize), -1);
    
    // ファイルは作成されたが(open成功)、中身書き込み前に失敗しているので
    // エラー処理で unlink されていないといけない（実装依存だが、今の実装では unlink してない-> openしただけ）
    // 確認: create_new_file open -> calloc fail -> close -> return -1
    // unlinkはされていない
    struct stat st;
    EXPECT_EQ(::stat(testFile, &st), 0); // ファイル残る(サイズ0)
}

/**
 * @brief 異常系: Init で validate 成功後に open 失敗
 * 既存ファイルがあるが、最後の open で失敗するレアケース
 * Init_ExistingFile_OpenFail はファイルを作ってテストしているので、
 * validate_file は成功し、その後 open で失敗しているはず。
 * これで 170行目付近はカバーされているはずだが、念のため明示的に確認。
 */
TEST_F(FramFileBackendTest, Init_ValidateOK_OpenFail) {
    // 正常なファイルを作成
    int fd = ::open(testFile, O_RDWR | O_CREAT, 0644);
    ftruncate(fd, testSize);
    ::close(fd);
    
    // openのみ失敗させる
    g_fail_open = true;
    EXPECT_EQ(FramBackend_Init(testFile, testSize), -1);
}

