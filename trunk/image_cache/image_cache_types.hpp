///	@file
///	@brief	画像キャッシュの各種パラメータ、共通マクロ等を定義します
///	@author	TAKAHASHI Daisuke (OMRON HMI)
///	@date	Apr 18 2008

#pragma once

///	@brief	キャッシュできるDMAPの個数の最大値
#define IMG_CACHE_MAX_ENTRY_NUM   (1024)
///	@brief	ハッシュテーブルのサイズ
#define IMG_CACHE_HASH_TABLE_SIZE (509)

///	@brief	大文字を小文字に変換します
template<typename char_type>
char_type tolower ( char_type c ) { return c>=0x41&&c<=0x5A ? c+=0x20 : c; }


///	BMPファイルの拡張子かどうかを判定します
#define IS_BMP_EXTENSION(ext) (strcmp(ext,".bmp")==0)
///	JPEGファイルの拡張子かどうかを判定します
#define IS_JPEG_EXTENSION(ext) (strcmp(ext,".jpg")==0 || strcmp(ext,".jpeg")==0 || strcmp(ext,".jpe")==0)
