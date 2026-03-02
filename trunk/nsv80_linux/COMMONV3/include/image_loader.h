/**
	@file
	@brief	image_loader.l の外部インタフェース定義
*/

#if !defined(_IMAGE_FILE_LOADER_H)
#define _IMAGE_FILE_LOADER_H

#include <stdio.h>
#ifndef NB_V1
#include <MAUI/maui.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

/** @brief	ビットマップファイルを GFX_DMAP オブジェクトに読み込みます
	@return OS9 のエラーコード
*/
error_code	load_bmp_to_dmap(
	const char	*name,		/**< [in]  ビットマップファイルのパス */
	GFX_DMAP	*dmap,		/**< [in]  このドローマップオブジェクトにロードします */
	u_int32		shade,		/**< [in]  メモリを確保するシェード */
	BOOLEAN		is_normal_bmp	/**< [in]	事前にラスタライズされたWindowsフォントのイメージをロードするときは 0, それ以外のときは 1 にします。*/
);

/** @brief	ビットマップファイルを GFX_DMAP オブジェクトに読み込みます
	@return OS9 のエラーコード
*/
error_code	load_bmp_to_dmap_fp(
	FILE		*fp,		/**< [in]  ビットマップファイルを開いたファイルポインタ(要 Read & Binary 属性) */
	GFX_DMAP	*dmap,		/**< [in]  このドローマップオブジェクトにロードします */
	u_int32		shade		/**< [in]  メモリを確保するシェード */
);

/**	@brief	既にメモリ上に展開されている BMP ファイルデータを GFX_DMAP オブジェクトに変換します
	@return OS9 のエラーコード
*/
error_code	bmp_to_dmap(
	char		*start_ptr,		/**< [in]   ビットマップデータが格納されているアドレス */
	GFX_DMAP	*dmap,			/**< [in]   このドローマップオブジェクトにロードします */
	u_int32		pixmem_shade,	/**< [in]   このシェードからメモリを確保します */
	BOOLEAN		is_normal_bmp	/**< [in]   false にすると 1bpp のドローマップを作成します */
);

/** @brief	JPEGファイルを GFX_DMAP オブジェクトに読み込みます
	@return OS9 のエラーコード
*/
error_code	load_jpg_to_dmap(
	const char	*name,		/**< [in]	ビットマップファイルのパス */
	GFX_DMAP	*dmap,		/**< [out]	このドローマップオブジェクトにロードします */
	u_int32		shade		/**< [in]	メモリを確保するシェード */
);
/** @brief	JPEGファイルを GFX_DMAP オブジェクトに読み込みます
	@return OS9 のエラーコード
*/
error_code	load_jpg_to_dmap_fp(
	FILE		*fp,		/**< [in]  ビットマップファイルを開いたファイルポインタ(要 Read & Binary 属性) */
	GFX_DMAP	*dmap,		/**< [out]	このドローマップオブジェクトにロードします */
	u_int32		shade		/**< [in]	メモリを確保するシェード */
);

#ifdef __cplusplus
}
#endif

#endif /* #if !defined(_IMAGE_FILE_LOADER_H) */

/* end of file */
