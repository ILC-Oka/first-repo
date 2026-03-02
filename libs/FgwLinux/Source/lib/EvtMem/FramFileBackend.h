#ifndef FRAM_FILE_BACKEND_H
#define FRAM_FILE_BACKEND_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

// エラーコード定義
#define FRAM_SUCCESS 0
#define FRAM_ERROR_INIT -1
#define FRAM_ERROR_IO -2
#define FRAM_ERROR_PARAM -3

/**
 * @brief FRAMバックエンドを初期化する
 *
 * 指定されたパスにFRAMバックアップファイルを作成・オープンし、
 * メモリマップを行う。ディレクトリが存在しない場合は作成する。
 *
 * @param[in] filepath バックアップファイルのパス
 * @param[in] size     FRAMのサイズ（バイト）
 * @return 0: 成功, -1: 失敗
 */
int FramBackend_Init(const char* filepath, size_t size);

/**
 * @brief FRAMバックエンドを終了する
 *
 * メモリマップを同期・解除し、ファイルをクローズする。
 *
 * @return なし
 */
void FramBackend_Close(void);

/**
 * @brief FRAMデータをディスクに同期する
 *
 * @param[in] force 1: 強制的に同期, 0: ダーティフラグがある場合のみ同期
 * @return 0: 成功, -1: 失敗
 */
int FramBackend_Sync(int force);

/**
 * @brief FRAMにデータを書き込む
 *
 * @param[in] offset 書き込み開始オフセット
 * @param[in] bytes  書き込むバイト数
 * @param[in] data   書き込むデータへのポインタ
 * @return 書き込んだバイト数 (0の場合は失敗または書き込みなし)
 */
uint32_t FramBackend_Write(uint32_t offset, uint32_t bytes, const uint8_t *data);

/**
 * @brief FRAMからデータを読み込む
 *
 * @param[in] offset 読み込み開始オフセット
 * @param[in] bytes  読み込むバイト数
 * @param[out] data  読み込んだデータを格納するバッファ
 * @return 読み込んだバイト数 (0の場合は失敗または読み込みなし)
 */
uint32_t FramBackend_Read(uint32_t offset, uint32_t bytes, uint8_t *data);

/**
 * @brief ダーティフラグの状態を取得する（テスト用）
 *
 * @return 1: ダーティ, 0: クリーン
 */
int FramBackend_IsDirty(void);

#ifdef __cplusplus
}
#endif

#endif // FRAM_FILE_BACKEND_H
