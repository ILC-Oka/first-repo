///	@file
///		@brief	各行がバイト境界にパディングされた1ビットビットマップを操作する関数です。
///		@author	TAKAHASHI Daisuke (OMRON HMI)
///		@date	2005年12月13日	初版

#pragma once

#include "fast_n_byte_copiers.hpp"
#include "blow_up_bitarray.hpp"
#include <cstdlib>
#include "_typedef_for_win.hpp"
///	整数値を8で割って、整数値に切り上げます。
template <typename T>
inline T divide_by_8_w_round_out ( T src )
{
	return ( src + 7 ) >> 3;
}

/// @brief	メモリ上の画像の行データを指すポインタを求めます
///	@note	画像は各ピクセル1ビットで、かつ各行は1バイト境界にパディング
///			されていることを前提とします。
///			それ以外の場合、正しいアドレスは得られません。
///	@note	width == 0 の場合、この関数は address_for_first_pixel を返します。
inline const u_char* get_address_for_line (
	const u_char* address_for_first_pixel,	///< 画像のピクセルの先頭のアドレス
	size_t width,	///< 画像の幅(ピクセル)
	size_t y )		///< メモリ上の位置を求めたいピクセルのy座標
{
	return address_for_first_pixel + //< 先頭アドレス ＋ …
			divide_by_8_w_round_out(width) * y;	//< 1行のバイト数 × 縦位置
}
/// @brief	メモリ上の画像の行データを指すポインタを求めます
///	@note	画像は各ピクセル1ビットで、かつ各行は1バイト境界にパディング
///			されていることを前提とします。
///			それ以外の場合、正しいアドレスは得られません。
inline u_char* get_address_for_line (
	u_char* address_for_first_pixel,	///< 画像のピクセルの先頭のアドレス
	size_t width,	///< 画像の幅(ピクセル)
	size_t y )		///< メモリ上の位置を求めたいピクセルのy座標
{
	return address_for_first_pixel + //< 先頭アドレス ＋ …
			divide_by_8_w_round_out(width) * y;	//< 1行のバイト数 × 縦位置
}

///	@brief	拡大によるバッファオーバーランを防ぎつつ、安全にビット列をコピーします
///	@note	Ultra C++ コンパイラのテンプレートのテンプレートの仕様制限により、<!--
///		--> 引数 dummy1, dummy2 は高速/安全コピーのために用いられるクラスを指定するために必要です。<!--
///		--> 必ず、(const コピーに使うクラスの型*) NULL を指定してください。
///		--> （Ultra C++ コンパイラでは、テンプレート引数の型は、デフォルト引数を伴わない形で<!--
///		--> 関数の引数リストに現れなければなりません。
template<typename fast_copier_fuction_t, typename safe_copier_fuction_t, typename copier_fuction_for_not_byte_boundary_t>
inline void safe_bitarray_copy (
	size_t							src_width_pixel,	///<[in] ソース画像の幅（ピクセル）
	size_t							src_bytes_per_line, ///<[in] ソース画像の1行のバイト数
	size_t							src_current_byte,   ///<[in] 処理するバイトがソース画像の現在のラインの何バイト目か
	const void*						src_address,        ///<[in] コピーされるデータへのポインタ
	void*							dst_address,        ///<[in] コピー先のバイトの先頭アドレス
	unsigned int					dst_bitpos,			///<[in] コピー先のバイトの先頭アドレスのビット位置
	const fast_copier_fuction_t*	dummy1,             ///<[in] 高速コピーに用いるクラスを指定するためダミー引数。[覚え書き]を参照。
	const safe_copier_fuction_t*	dummy2,             ///<[in] 安全コピーに用いるクラスを指定するためダミー引数。[覚え書き]を参照。
	const copier_fuction_for_not_byte_boundary_t*	dummy3  ///<[in] 転送先がバイト境界から始まらない場合のコピーに用いるクラスを指定するためのダミー引数。[覚え書き]を参照。
)
{
	if( dst_bitpos  == 0 ) { //転送先がちょうどバイト境界の場合
		if( src_current_byte < src_bytes_per_line || (src_width_pixel & 0x7) == 0 ) {
			// 各ラインの「右端以外」のバイトをコピーする場合、または、
			// 幅のピクセル数が8で割りきれる場合はバッファオーバーランの危険なし。
			// よって高速コピーを実行する。
			fast_copier_fuction_t::execute ( src_address , dst_address );
		} else {
			//さもなくば、慎重にコピー
			safe_copier_fuction_t::execute ( src_address , dst_address , src_width_pixel );
		}
	} else {	// if( bitpos == 0 )
//		copier_fuction_for_not_byte_boundary_t::execute ( src_address , dst_address , dst_bitpos , src_width_pixel );
	}
}

	//
	static const u_char dst_bit_mask[8] = {0x00,0x80,0xC0,0xE0,0xF0,0xF8,0xFC,0xFE};

///	@brief	グリフデータを単純拡大しドローマップにセットします。
///	@author	TAKAHASHI Daisuke (OMRON HMI)
///	@date	2005年12月5日
///	@note	この関数はベクタフォント対応に伴うリファクタリング
///			（ソフトウェアの構造改善）で新規に作成しました。
inline void make_blew_up_pixel_image (
	const u_char*	src_image,		///< [in]	拡大元のピクセルイメージ
	size_t			src_width,		///< [in]	拡大元ピクセルバッファの横方向のサイズ(ピクセル)
	size_t			src_height,		///< [in]	拡大元ピクセルバッファの縦方向のサイズ(ピクセル)
	u_char*			dst_image,		///< [out]	拡大された結果が格納されるピクセルバッファ
	size_t			dst_width,		///< [in]	拡大された結果が格納されるピクセルバッファの横方向のサイズ(ピクセル)
	size_t			dst_width_bytes,///< [in]	拡大された結果が格納されるピクセルバッファの1ラインのバイト数(バイト)
	size_t			dst_height,		///< [in]	拡大された結果が格納されるピクセルバッファの縦方向のサイズ(ピクセル)
	size_t			dst_x_from,		///< [in]	ピクセルバッファのこの座標からグリフデータを格納します
	size_t			dst_y_from,		///< [in]	ピクセルバッファのこの座標からグリフデータを格納します
	int				multiplier_x,	///< [in]	横方向の拡大率
	int				multiplier_y )	///< [in]	縦方向の拡大率
{
	// 
	if ( src_image == NULL || src_height == 0 || src_width == 0 ||
		 dst_image == NULL || dst_height == 0 || dst_width == 0 ||
		 multiplier_x == 0 || multiplier_y == 0 )
	{	return;		}

	// ソース画像の1行分のバイト数
	const size_t src_bytes_per_line = divide_by_8_w_round_out ( src_width );
	// 拡大後のビット列が格納される
	u_int16 _16;    u_int32 _32;    u_int64ty_t _64;
	

	// すべての行について拡大処理を実行
	// ただし、拡大後のイメージが格納先のピクセルバッファからはみ出る場合はクリップする
	for( size_t src_y = 0;  //< ソースイメージの注目行
		 src_y < src_height  &&  src_y*multiplier_y < dst_height;
		 ++src_y )
	{	// この行のすべてのバイトに対して
		const u_char* src_address = get_address_for_line ( src_image , src_width , src_y );
		for( size_t src_x_byte = 0;  src_x_byte < src_bytes_per_line;  ++src_x_byte, ++src_address )
		{
			// 拡大先のすべての行に対して横方向に拡大したビット列をコピーする
			for( size_t dst_y = dst_y_from + src_y * multiplier_y,  i=0;
				 i < static_cast<size_t>(multiplier_y)  &&  dst_y < dst_height;
				 ++dst_y, ++i )
			{
				// 拡大結果が格納されるアドレス
				u_char* dst_address = dst_image + dst_width_bytes * dst_y + src_x_byte * multiplier_x /*+ (dst_x_from / 8)*/;		//[NSV3 Porting]
				// 拡大結果が格納される先のビット開始位置 2007.11.9 高橋
				unsigned int dst_bitpos = (dst_x_from & 0x7);
				switch ( multiplier_x )
				{
					///	@note	ソース画像の1バイトを単純に「(横拡大率)バイト」に拡大コピーしてはいけない!!<!--
					///		-->	各ラインごとに1バイト境界にパディングする必要があるので、<!--
					///		-->	たとえば横4ドットの画像を2倍に拡大したときは、<!--
					///		-->	"1100****(*は未使用ビット)"->"11110000 ********"のようになり、<!--
					///		--> 2バイトコピーすると1バイトのバッファオーバーランとなる。<!--
					///		-->	必ず safe_bitarray_copy でコピーすること。
					case 1:	//バッファオーバーランの心配はない
						if(dst_bitpos==0){
							*dst_address = *src_address;
						} else {
							* dst_address    = ((*dst_address) & dst_bit_mask[dst_bitpos]) | ((*src_address) >> dst_bitpos);
							///	@todo 描画バッファの端をチェックする
							*(dst_address+1) = *src_address << (8-dst_bitpos);
						}
						break;
					case 2:
						_16 = inverse_byte_order(blow_up_bitarray_2x ( *src_address ));
						safe_bitarray_copy ( src_width , src_bytes_per_line , src_x_byte , &_16 , dst_address , dst_bitpos, (const fast_2_byte_copier*)NULL , (const safe_2_byte_copier*)NULL , (const safe_2_byte_copier*)NULL );
						break;
					case 3:
						_32 = inverse_byte_order(blow_up_bitarray_3x ( *src_address ));
						safe_bitarray_copy ( src_width , src_bytes_per_line , src_x_byte , &_32 , dst_address , dst_bitpos, (const fast_3_byte_copier*)NULL , (const safe_3_byte_copier*)NULL , (const safe_2_byte_copier*)NULL );
						break;
					case 4:
						_32 = inverse_byte_order(blow_up_bitarray_4x ( *src_address ));
						safe_bitarray_copy ( src_width , src_bytes_per_line , src_x_byte , &_32 , dst_address , dst_bitpos, (const fast_4_byte_copier*)NULL , (const safe_4_byte_copier*)NULL , (const safe_2_byte_copier*)NULL );
						break;
					case 8:
						_64 = blow_up_bitarray_8x ( *src_address );
						_64.hi = inverse_byte_order(_64.hi);
						_64.lo = inverse_byte_order(_64.lo);
						safe_bitarray_copy ( src_width , src_bytes_per_line , src_x_byte , &_64 , dst_address , dst_bitpos, (const fast_8_byte_copier*)NULL , (const safe_8_byte_copier*)NULL , (const safe_2_byte_copier*)NULL );
						break;
				}
			}
		}
	}
}

///	@brief	src に格納されているデータを dst の 第 dst_start_bit ビットからコピーします。
///	@note	dst_start_bit が 0 以外の場合、 dst と その次の u_int32 に対して書き込みが発生します。
inline void copy_u_int32_from_specific_bit(const u_int32* src, u_int32* dst, size_t dst_start_bit)
{
	switch (dst_start_bit)
	{
		case  0:	*dst = *src;														break;
		case  1:	*dst = (*dst & 0x80000000) | (*src >> 1);	*(dst+1) = *src << 31;	break;
		case  2:	*dst = (*dst & 0xC0000000) | (*src >> 2);	*(dst+1) = *src << 30;	break;
		case  3:	*dst = (*dst & 0xE0000000) | (*src >> 3);	*(dst+1) = *src << 29;	break;
		case  4:	*dst = (*dst & 0xF0000000) | (*src >> 4);	*(dst+1) = *src << 28;	break;
		case  5:	*dst = (*dst & 0xF8000000) | (*src >> 5);	*(dst+1) = *src << 27;	break;
		case  6:	*dst = (*dst & 0xFC000000) | (*src >> 6);	*(dst+1) = *src << 26;	break;
		case  7:	*dst = (*dst & 0xFE000000) | (*src >> 7);	*(dst+1) = *src << 25;	break;
		case  8:	*dst = (*dst & 0xFF000000) | (*src >> 8);	*(dst+1) = *src << 24;	break;
		case  9:	*dst = (*dst & 0xFF800000) | (*src >> 9);	*(dst+1) = *src << 23;	break;
		case 10:	*dst = (*dst & 0xFFC00000) | (*src >> 10);	*(dst+1) = *src << 22;	break;
		case 11:	*dst = (*dst & 0xFFE00000) | (*src >> 11);	*(dst+1) = *src << 21;	break;
		case 12:	*dst = (*dst & 0xFFF00000) | (*src >> 12);	*(dst+1) = *src << 20;	break;
		case 13:	*dst = (*dst & 0xFFF80000) | (*src >> 13);	*(dst+1) = *src << 19;	break;
		case 14:	*dst = (*dst & 0xFFFC0000) | (*src >> 14);	*(dst+1) = *src << 18;	break;
		case 15:	*dst = (*dst & 0xFFFE0000) | (*src >> 15);	*(dst+1) = *src << 17;	break;
		case 16:	*dst = (*dst & 0xFFFF0000) | (*src >> 16);	*(dst+1) = *src << 16;	break;
		case 17:	*dst = (*dst & 0xFFFF8000) | (*src >> 17);	*(dst+1) = *src << 15;	break;
		case 18:	*dst = (*dst & 0xFFFFC000) | (*src >> 18);	*(dst+1) = *src << 14;	break;
		case 19:	*dst = (*dst & 0xFFFFE000) | (*src >> 19);	*(dst+1) = *src << 13;	break;
		case 20:	*dst = (*dst & 0xFFFFF000) | (*src >> 20);	*(dst+1) = *src << 12;	break;
		case 21:	*dst = (*dst & 0xFFFFF800) | (*src >> 21);	*(dst+1) = *src << 11;	break;
		case 22:	*dst = (*dst & 0xFFFFFC00) | (*src >> 22);	*(dst+1) = *src << 10;	break;
		case 23:	*dst = (*dst & 0xFFFFFE00) | (*src >> 23);	*(dst+1) = *src << 9;	break;
		case 24:	*dst = (*dst & 0xFFFFFF00) | (*src >> 24);	*(dst+1) = *src << 8;	break;
		case 25:	*dst = (*dst & 0xFFFFFF80) | (*src >> 25);	*(dst+1) = *src << 7;	break;
		case 26:	*dst = (*dst & 0xFFFFFFC0) | (*src >> 26);	*(dst+1) = *src << 6;	break;
		case 27:	*dst = (*dst & 0xFFFFFFE0) | (*src >> 27);	*(dst+1) = *src << 5;	break;
		case 28:	*dst = (*dst & 0xFFFFFFF0) | (*src >> 28);	*(dst+1) = *src << 4;	break;
		case 29:	*dst = (*dst & 0xFFFFFFF8) | (*src >> 29);	*(dst+1) = *src << 3;	break;
		case 30:	*dst = (*dst & 0xFFFFFFFC) | (*src >> 30);	*(dst+1) = *src << 2;	break;
		case 31:	*dst = (*dst & 0xFFFFFFFE) | (*src >> 31);	*(dst+1) = *src << 1;	break;
	}
}
