/*
 *  (c) Copyright OMRON Corporation 2026
 *      All Rights Reserved
 */

#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/mman.h>
#include <errno.h>
#include <stdio.h>
#include <pthread.h>

#include "FramFileBackend.h"

// 内部状態管理
static uint8_t *g_fram_mmap = NULL;
static int g_fram_fd = -1;
static pthread_mutex_t g_fram_mutex = PTHREAD_MUTEX_INITIALIZER;
static int g_fram_dirty = 0;
static size_t g_fram_size = 0;

/**
 * @brief 指定されたパスのディレクトリが存在することを確認する（なければ作成）
 *
 * @param[in] filepath ファイルパス
 * @return 0: 成功, -1: 失敗
 */
static int ensure_directory(const char *filepath)
{
    char *path = strdup(filepath);
    if (!path) return -1;
    
    char *dir = strrchr(path, '/');
    if (dir) {
        *dir = '\0';
        if (strlen(path) > 0) {
            struct stat st;
            if (stat(path, &st) != 0) {
                // 簡易実装：親ディレクトリが存在することを前提とする
                // 本来は再帰的に作成する方が堅牢だが現状はmkdir一発
                if (mkdir(path, 0755) != 0 && errno != EEXIST) {
                    free(path);
                    return -1;
                }
            }
        }
    }
    free(path);
    return 0;
}

/**
 * @brief ファイルのサイズを検証する
 *
 * @param[in] filepath ファイルパス
 * @param[in] size     期待するサイズ
 * @return 0: 正常, -1: 異常または存在しない
 */
static int validate_file(const char *filepath, size_t size)
{
    struct stat st;
    
    //printf("FramFileBackend: validate_file checking %s\n", filepath);
    
    if (stat(filepath, &st) != 0) {
        //printf("FramFileBackend: validate_file stat failed (errno=%d: %s)\n", errno, strerror(errno));
        return -1;
    }
    
    //printf("FramFileBackend: validate_file size=%ld, expected=%ld\n", (long)st.st_size, (long)size);
    
    if (st.st_size != (off_t)size) {
        //printf("FramFileBackend: size mismatch!\n");
        return -1;
    }
    
    //printf("FramFileBackend: validate_file OK\n");
    return 0;
}

/**
 * @brief 新規ファイルを作成しゼロクリアする
 *
 * @param[in] filepath ファイルパス
 * @param[in] size     作成サイズ
 * @return 0: 成功, -1: 失敗
 */
static int create_new_file(const char *filepath, size_t size)
{
    int fd = open(filepath, O_RDWR | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        perror("FramFileBackend: create_new_file open failed");
        return -1;
    }
    
    // サイズ文だけ確保するためにftruncateやseek+writeを使う
    // 既存実装に合わせて zeros 書き込みを行う
    uint8_t *zero_buf = (uint8_t*)calloc(1, size);
    if (!zero_buf) {
        close(fd);
        return -1;
    }
    
    ssize_t written = write(fd, zero_buf, size);
    free(zero_buf);
    
    if (written != (ssize_t)size) {
        perror("FramFileBackend: create_new_file write failed");
        close(fd);
        unlink(filepath);
        return -1;
    }
    
    fsync(fd);
    close(fd);
    return 0;
}

/**
 * @brief FRAMバックエンドを初期化する
 *
 * @details
 * 指定されたファイルパスに対して以下の処理を行う。
 * 1. 親ディレクトリの生成（存在しない場合）
 * 2. ファイルの存在確認とサイズ検証
 * 3. 必要に応じた新規ファイル作成（ゼロクリア）
 * 4. mmapによるメモリマッピング
 *
 * @param[in] filepath バックアップファイルのパス
 * @param[in] size     FRAMのサイズ（バイト）
 * @return 0: 成功, -1: 失敗
 */
int FramBackend_Init(const char* filepath, size_t size)
{
    pthread_mutex_lock(&g_fram_mutex);
    
    if (g_fram_mmap != NULL) {
        // 既に初期化済み
        pthread_mutex_unlock(&g_fram_mutex);
        return 0;
    }
    
    if (size == 0 || filepath == NULL) {
        pthread_mutex_unlock(&g_fram_mutex);
        return -1;
    }

    g_fram_size = size;
    
    if (ensure_directory(filepath) != 0) {
        fprintf(stderr, "FramFileBackend: failed to create directory\n");
        pthread_mutex_unlock(&g_fram_mutex);
        return -1;
    }
    
    if (validate_file(filepath, size) != 0) {
        //printf("FramFileBackend: creating new FRAM backup file\n");
        if (create_new_file(filepath, size) != 0) {
            pthread_mutex_unlock(&g_fram_mutex);
            return -1;
        }
    }
    
    g_fram_fd = open(filepath, O_RDWR);
    if (g_fram_fd < 0) {
        perror("FramFileBackend: open failed");
        pthread_mutex_unlock(&g_fram_mutex);
        return -1;
    }
    
    g_fram_mmap = (uint8_t*)mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, g_fram_fd, 0);
    if (g_fram_mmap == MAP_FAILED) {
        perror("FramFileBackend: mmap failed");
        g_fram_mmap = NULL;
        close(g_fram_fd);
        g_fram_fd = -1;
        pthread_mutex_unlock(&g_fram_mutex);
        return -1;
    }
    
    g_fram_dirty = 0;
    //printf("FramFileBackend: initialized successfully\n");
    
    pthread_mutex_unlock(&g_fram_mutex);
    return 0;
}

/**
 * @brief FRAMバックエンドを終了する
 *
 * @details
 * 以下の終了処理を行う。
 * 1. mmapされたメモリの同期(msync)
 * 2. munmapによるマップ解除
 * 3. ファイルディスクリプタのクローズ
 * 4. 内部変数のクリア
 *
 * @return なし
 */
void FramBackend_Close(void)
{
    pthread_mutex_lock(&g_fram_mutex);
    
    if (g_fram_mmap != NULL) {
        msync(g_fram_mmap, g_fram_size, MS_SYNC);
        munmap(g_fram_mmap, g_fram_size);
        g_fram_mmap = NULL;
    }
    
    if (g_fram_fd >= 0) {
        fsync(g_fram_fd);
        close(g_fram_fd);
        g_fram_fd = -1;
    }
    
    g_fram_dirty = 0;
    g_fram_size = 0;
    //printf("FramFileBackend: closed\n");
    
    pthread_mutex_unlock(&g_fram_mutex);
}

/**
 * @brief FRAMデータをディスクに同期する
 *
 * @details
 * メモリ上の変更をディスクに書き出す。
 * dirtyフラグが立っている場合、またはforceフラグが立っている場合に
 * msyncを実行し、完了後にdirtyフラグをクリアする。
 *
 * @param[in] force 1: 強制的に同期, 0: ダーティフラグがある場合のみ同期
 * @return 0: 成功, -1: 失敗
 */
int FramBackend_Sync(int force)
{
    pthread_mutex_lock(&g_fram_mutex);
    
    if (g_fram_mmap == NULL) {
        pthread_mutex_unlock(&g_fram_mutex);
        return -1;
    }
    
    // force=0: dirtyフラグがある場合のみsync
    // force=1: 強制sync
    if (force || g_fram_dirty) {
        // printf("FramFileBackend: Syncing to disk (force=%d, dirty=%d)\n", force, g_fram_dirty);
        if (msync(g_fram_mmap, g_fram_size, MS_SYNC) != 0) {
            perror("FramFileBackend: msync failed");
            pthread_mutex_unlock(&g_fram_mutex);
            return -1;
        }
        //TODO:タイマーは50msにみえるが
		// printf("FramFileBackend: msync succeeded for force=%d\n", force);
        g_fram_dirty = 0;
    } else {
         //printf("FramFileBackend: Sync skipped (not dirty)\n");
    }
    
    pthread_mutex_unlock(&g_fram_mutex);
    return 0;
}

/**
 * @brief FRAMにデータを書き込む
 *
 * @details
 * 指定されたオフセット位置にデータを書き込む。
 * 1. 範囲チェック（サイズ超過時はクリッピング）
 * 2. memcpyによるデータ更新
 * 3. dirtyフラグの設定
 *
 * @param[in] offset 書き込み開始オフセット
 * @param[in] bytes  書き込むバイト数
 * @param[in] data   書き込むデータへのポインタ
 * @return 書き込んだバイト数 (0の場合は失敗または書き込みなし)
 */
uint32_t FramBackend_Write(uint32_t offset, uint32_t bytes, const uint8_t *data)
{
    pthread_mutex_lock(&g_fram_mutex);
    
    if (g_fram_mmap == NULL) {
        fprintf(stderr, "FramFileBackend: Write not initialized\n");
        pthread_mutex_unlock(&g_fram_mutex);
        return 0;
    }

    if (data == NULL) {
        pthread_mutex_unlock(&g_fram_mutex);
        return 0;
    }
    
    // 範囲チェック (クリッピング)
    // 開始位置が範囲外の場合は書き込まない
    if (g_fram_size == 0 || offset >= g_fram_size) {
        pthread_mutex_unlock(&g_fram_mutex);
        return 0;
    }

    // 範囲を超える場合はサイズを調整する
    if ((uint64_t)offset + bytes > g_fram_size) {
        bytes = (uint32_t)(g_fram_size - offset);
    }
    
    if (bytes == 0) {
        pthread_mutex_unlock(&g_fram_mutex);
        return 0;
    }

    // デバッグ出力
    // printf("FramBackend_Write adrs=%08X bytes=%u\n", offset, bytes);
    
    memcpy(g_fram_mmap + offset, data, bytes);
    g_fram_dirty = 1;
    
    pthread_mutex_unlock(&g_fram_mutex);
    return bytes;
}

/**
 * @brief FRAMからデータを読み込む
 *
 * @details
 * 指定されたオフセット位置からデータを読み込む。
 * 1. 範囲チェック（サイズ超過時はクリッピング）
 * 2. memcpyによるデータ取得
 *
 * @param[in] offset 読み込み開始オフセット
 * @param[in] bytes  読み込むバイト数
 * @param[out] data  読み込んだデータを格納するバッファ
 * @return 読み込んだバイト数 (0の場合は失敗または読み込みなし)
 */
uint32_t FramBackend_Read(uint32_t offset, uint32_t bytes, uint8_t *data)
{
    pthread_mutex_lock(&g_fram_mutex);
    
    if (g_fram_mmap == NULL) {
        fprintf(stderr, "FramFileBackend: Read not initialized\n");
        pthread_mutex_unlock(&g_fram_mutex);
        return 0;
    }

    if (data == NULL) {
        pthread_mutex_unlock(&g_fram_mutex);
        return 0;
    }
    
    // 範囲チェック (クリッピング)
    if (g_fram_size == 0 || offset >= g_fram_size) {
        pthread_mutex_unlock(&g_fram_mutex);
        return 0;
    }
    
    if ((uint64_t)offset + bytes > g_fram_size) {
        bytes = (uint32_t)(g_fram_size - offset);
    }
    
    if (bytes == 0) {
        pthread_mutex_unlock(&g_fram_mutex);
        return 0;
    }

    memcpy(data, g_fram_mmap + offset, bytes);
    
    pthread_mutex_unlock(&g_fram_mutex);
    return bytes;
}

/**
 * @brief ダーティフラグの状態を取得する（テスト用）
 *
 * @return 1: ダーティ, 0: クリーン
 */
int FramBackend_IsDirty(void)
{
    int dirty;
    pthread_mutex_lock(&g_fram_mutex);
    dirty = g_fram_dirty;
    pthread_mutex_unlock(&g_fram_mutex);
    return dirty;
}
