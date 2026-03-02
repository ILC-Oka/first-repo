//	fast_n_byte_copiers.hpp
///	@file
///	@brief	最も速い方法でバッファ間のnバイトコピーをする関数群を定義します
///	@author	TAKAHASHI Daisuke (OMRON HMI)
///	@date	2006年2月4日

#pragma once

#include <cstdlib>
#include <cstdio>
#include <cstring>


#if defined (_LINUX)
#include "maui_dummy.h"
#elif defined (_WIN32)
#else
#	error
#endif


///	高速に2バイトコピーします（バッファオーバーチェックなし）
struct fast_2_byte_copier {
	static void execute(const void* src, void* dst)  {
		*(u_int16*) dst    = *(const u_int16*) src;
	}
};
///	高速に3バイトコピーします（バッファオーバーチェックなし）
struct fast_3_byte_copier {
	static void execute(const void* src, void* dst)  {
		* (u_char*)dst    = * (const u_char*)src;
		*((u_char*)dst+1) = *((const u_char*)src+1);
		*((u_char*)dst+2) = *((const u_char*)src+2);
	}
};
///	高速に4バイトコピーを実行します（バッファオーバーチェックなし）
struct fast_4_byte_copier {
	static void execute(const void* src, void* dst)  {
		*(u_int32*)dst = *(const u_int32*)src;
	}
};

///	高速に8バイトコピーします（バッファオーバーチェックなし）
struct fast_8_byte_copier {
	static void execute(const void* src, void* dst)  {
		* (u_int32*)dst    = * (const u_int32*)src;
		*((u_int32*)dst+1) = *((const u_int32*)src+1); 
	}
};

///	各ライン右端のバイトを安全に処理しつつ、2バイトコピーします。
struct safe_2_byte_copier {
	static void execute(const void* src, void* dst, size_t src_width_pixels)  {
	// 注 : (src_width_pixels & 0x7) は src_width_pixels を 8 で割った余りを与えます。
	//      しかも (src_width_pixels % 8) と書くより高速です
	// 各ラインが 8 で割って 1～4 の余りとなる場合、
	// 1111xxxx (xは使っていないビット)を拡大すると
	// 11111111 xxxxxxxx のように、2バイト目は不要となる。
	// よって、このようなケースでは 1 バイトしかコピーしてはいけない。
		if( (src_width_pixels & 0x7) > 0  &&  (src_width_pixels & 0x7) <= 4 ) {
			// 1 バイトだけコピー
			*(u_char*) dst = *(const u_char*) src;
		} else {
			//高速コピーでも安全な場合は高速コピーを使う
			fast_2_byte_copier::execute ( src , dst );
		}
	}
};

///	safe_3_byte_copier でコピーすべきバイト数を、(幅のピクセル数 mod 8) で表にしたもの
static const size_t bytes_to_be_copied_3x[] = {3,1,1,2,2,2,3,3};

///	各ライン右端のバイトを安全に処理しつつ、3バイトコピーします。
struct safe_3_byte_copier {
	static void execute(const void* src, void* dst, size_t src_width_pixels)  {
		//安全なコピー
		memcpy ( dst , src , bytes_to_be_copied_3x[src_width_pixels & 0x7] );
	}
};

///	safe_4_byte_copier でコピーすべきバイト数を、(幅のピクセル数 mod 8) で表にしたもの
static const size_t bytes_to_be_copied_4x[] = {4,1,1,2,2,3,3,4};

///	各ライン右端のバイトを安全に処理しつつ、4バイトコピーします。
struct safe_4_byte_copier {
	static void execute(const void* src, void* dst, size_t src_width_pixels)  {
		//安全なコピー
		memcpy ( dst , src , bytes_to_be_copied_4x[src_width_pixels & 0x7] );
	}
};

//コピーすべきバイト数を、(幅のピクセル数 mod 8) で表にしたもの
static const size_t bytes_to_be_copied_8x[] = {8,1,2,3,4,5,6,7};

///	各ライン右端のバイトを安全に処理しつつ、8バイトコピーします。
struct safe_8_byte_copier {
	static void execute(const void* src, void* dst, size_t src_width_pixels)  {
		//安全なコピー
		memcpy ( dst , src , bytes_to_be_copied_8x[src_width_pixels & 0x7] );
	}
};
