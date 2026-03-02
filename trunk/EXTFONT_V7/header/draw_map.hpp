///	@file
///	@brief	ドローマップを管理するクラスを実装します
///	@author	TAKAHASHI Daisuke (OMRON HMI)

#pragma once

#if defined (_OS9000)
#include "maui_initializer.hpp"
#include "maui_dummy.h"
#include <stdio.h>
#include <sys/types.h>
#elif defined (_WIN32)
#	pragma warning(disable:4267)
#	include <stdexcept>
//#	include <windows.h>
#	include "_typedef_for_win.hpp"
#	include <assert.h>
#endif

#include <string.h>
#define INT_MAX 0x7FFFFFFF   //tbd

namespace omron_ns {
	///	@brief	ドローマップを管理するクラスです
	///	@author	TAKAHASHI Daisuke (OMRON HMI)
	class draw_map
	{
		public:
			///	@brief	新規にドローマップを作成します
			///	@note	ピクセルメモリ等は MEM_DEF_SHADE から確保されます
			draw_map(
				GFX_DIMEN width_,	///< [in]	作成するドローマップの幅（単位：ピクセル）
				GFX_DIMEN height_,	///< [in]	作成するドローマップの高さ（単位：ピクセル）
				GFX_CM coding_method_ = GFX_CM_1BIT	///< [in]	ドローマップのコーディングメソッド
			)	: m_last_ec(SUCCESS), m_wrapped_flag(false)
			{
#if defined(_WIN32)
				maui_initializer::init_once();
				m_last_ec = gfx_create_dmap(&m_dmap, MEM_DEF_SHADE);
				if ( m_last_ec!=SUCCESS ) { fprintf(stderr,"error : draw_map::draw_map - 1\n");  return; }
				m_last_ec = gfx_set_dmap_size(m_dmap, coding_method_, width_, height_);
				if ( m_last_ec!=SUCCESS ) { fprintf(stderr,"error : draw_map::draw_map - 2\n");  return; }
				m_last_ec = gfx_set_dmap_pixmem(m_dmap, NULL, MEM_DEF_SHADE, 0);
				if ( m_last_ec!=SUCCESS ) { fprintf(stderr,"error : draw_map::draw_map - 3\n");  return; }
#elif defined(_OS9000)
				m_dmap = new GFX_DMAP;
				m_dmap->width = width_;
				m_dmap->height = height_;
				m_dmap->coding_method = coding_method_;
				switch(coding_method_){
					case GFX_CM_1BIT:				m_dmap->line_size = static_cast<u_int32>((m_dmap->width+15)/16*2);	break;
					case GFX_CM_4BIT_64BYTE_ALIGN:	m_dmap->line_size = static_cast<u_int32>((m_dmap->width+127)/128*64);	break;
					case GFX_CM_4BIT_4BYTE_ALIGN:	m_dmap->line_size = static_cast<u_int32>((m_dmap->width+7)/8*4);		break;
					case GFX_CM_RGB555:
					case GFX_CM_RGB565:				m_dmap->line_size = static_cast<u_int32>(m_dmap->width*2);						break;
					case GFX_CM_RGB888:				m_dmap->line_size = static_cast<u_int32>((m_dmap->width*3+1) | (INT_MAX-1));	break;
					default:						m_dmap->line_size = 0;						break;
				}
				m_dmap->pixmem = (GFX_PIXEL *)new char*[get_pixmem_size()];
				if(m_dmap->pixmem==NULL) throw std::exception();
#endif
			}
			
#if defined(_OS9000)
			///	@brief	既に構築済みのドローマップをラップする draw_map オブジェクトを生成します
			///	@note	src_dmap に指定されたドローマップは、デストラクタで<strong>破壊されません</strong>。
			///	@note	OS9000専用
			draw_map(
				GFX_DMAP* src_dmap	///< [in]	ラップされるドローマップを指すポインタ
			) : m_dmap(src_dmap), m_wrapped_flag(true) {}
#endif
			///	@brief	デストラクタ
			~draw_map()
			{
/*#if defined(_OS9000)
				// ドローマップを破壊する
				if(!m_wrapped_flag) {
					mem_sfree(m_dmap->pixmem_shade, m_dmap->pixmem);
					gfx_destroy_dmap (m_dmap);
					m_dmap = NULL;
				}*/
//#elif defined (_WIN32)
				if( m_dmap != NULL ) { delete []m_dmap->pixmem; }
				delete []m_dmap;
//#endif
			}
			
			///	このドローマップの高さを取得します
			GFX_DIMEN	get_height() const			{	return m_dmap->height;			}
			///	このドローマップの幅を取得します
			GFX_DIMEN	get_width() const			{	return m_dmap->width;			}
			///	このドローマップの1ラインのバイト数を返します
			int			get_bytes_per_line() const	{	return m_dmap->line_size;		}
			///	ピクセルデータが格納されているバッファへのポインタを取得します
			void*		get_pixel_buffer() const	{	return m_dmap->pixmem;			}
			///	このドローマップのコーディングメソッドを取得します
			GFX_CM		get_coding_method() const	{	return m_dmap->coding_method;	}
			///	MAUI等の引数に指定するためのドローマップポインタを取得します
			GFX_DMAP*	get_dmap() const			{	return m_dmap;					}
#if defined (_OS9000)
			///	このドローマップのピクセルバッファの総バイト数を取得します
			size_t		get_pixmem_size() const		{	return get_bytes_per_line()*get_height();}		//[NSV3 Porting]
#elif defined (_WIN32)
			size_t		get_pixmem_size() const		{	return get_bytes_per_line()*get_height();	}
#endif

			///	@brief	指定された位置のピクセルデータを含む32ビット整数値へのポインタを得ます
			///	@note	1ビットビットマップのみサポート
			u_int32* get_pixel_buffer_u_int32 (GFX_DIMEN x, GFX_DIMEN y) const
			{
				GFX_CM pixel_fmt = get_coding_method()&0x0000FFFF;
				if(pixel_fmt==GFX_CM_1BIT) {
					return (u_int32*)get_pixel_buffer() + (m_dmap->line_size>>2)*y + (x>>5);
				} else if (pixel_fmt==GFX_CM_RGB555 || pixel_fmt==GFX_CM_RGB565) {
					return (u_int32*)get_pixel_buffer() + (m_dmap->line_size>>2)*y + (x*2);
				} else {
					return NULL;
				}
			}

			///	@brief	1ビットドローマップの(0,0)から指定のサイズを0でクリアします
			///	@retval	true	成功
			///	@retval	false	このピクセルフォーマットはサポートされません
			bool clear_dmap(GFX_DIMEN width, GFX_DIMEN height, GFX_PIXEL color = 0x00000000)
			{
				if ( width  > get_width()  ) { width  = get_width();  }
				if ( height > get_height() ) { height = get_height(); }

				GFX_CM pixel_fmt = get_coding_method()&0x0000FFFF;
				if(pixel_fmt==GFX_CM_1BIT) {
					u_char c = color ? 0xFF : 0x00;
					for(GFX_DIMEN i=0; i<height; ++i) {
						memset(	get_pixel_buffer_u_int32(0,i),c,(width+7)>>3 );
					}
					return true;
				} else if (pixel_fmt==GFX_CM_RGB555 || pixel_fmt==GFX_CM_RGB565) {
					// 0xPQRSTUVW → 0xTUVWTUVW
					color &= 0x0000FFFF;	color |= (color<<16);

					GFX_PIXEL *p_start_pixmem = (GFX_PIXEL*)get_pixel_buffer();
					int gfx_pixel_num_per_line = get_bytes_per_line()>>2;
					int gfx_pixel_num_to_be_cleared_per_line = width>>1;
					for(GFX_DIMEN i=0; i<height; ++i) {
						GFX_PIXEL *p_end_pixmem   = p_start_pixmem + gfx_pixel_num_to_be_cleared_per_line;
						std::fill(p_start_pixmem,p_end_pixmem,color);
						p_start_pixmem += gfx_pixel_num_per_line;
					}
					return true;
				} else {
					return false;
				}
			}

			///	本クラスで最後に発生したエラーを返します
			error_code get_last_error_code () const {	return m_last_ec;	}

		private:
			///	ドローマップ本体へのポインタ
			GFX_DMAP	*m_dmap;
			///	このインスタンスで最後に発生したエラー
			error_code	m_last_ec;
			///	@brief	このオブジェクトが既に生成済みのドローマップをラップする目的で生成された場合はtrue
			///	@note	このフラグは、デストラクタでドローマップ m_dmap を破壊するかしないかを判断するために使われます。
			const bool	m_wrapped_flag;
};

}
