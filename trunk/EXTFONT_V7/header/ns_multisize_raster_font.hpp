///	@file
///		@brief	複数サイズのグリフを持つラスタフォントを扱うクラスを定義します
///		@author	TAKAHASHI Daisuke (OMRON HMI)
///		@date	2007年7月2日


#pragma once

#if defined (_OS9000)
#include "maui_dummy.h"
#	include "os9_module_utilities.hpp"
#elif defined (_WIN32)
#	include "path_utilities.hpp"
#	include "os9_module_utilities.hpp"
#	include "os9_module_emulator.hpp"
#	include <algorithm>
#endif

#include "extfont.h"
#include "draw_map.hpp"
#include "bit_blt.hpp"
#include "bit_image_utilities.hpp"

#include <string.h>	
#include <vector>
using namespace std;

#include "ns_raster_font_block.hpp"
#include "ns_font_base.hpp"

///	テンポラリドローマップ
extern	omron_ns::draw_map g_extdmap;

namespace omron_ns
{
	//#####################################################
	//#####################################################
	///	@brief	複数のサイズのグリフを個別に持っているラスタフォントを扱うクラスです
	///	@author	TAKAHASHI Daisuke (OMRON HMI)
	///	@note	ゴシック数字(V7～)用
	class multisize_raster_font : public font_base
	{
	public:
		///	フォントの種類を示す型です
		typedef font_base::font_type_t font_type_t;


		///	コンストラクタ
		explicit multisize_raster_font(const char* name_)
			: name(NULL)
		{
			name = new char[strlen(name_)+1];
			if(name==NULL) return;
			strcpy(name,name_);
		}

		///	デストラクタ
		~multisize_raster_font()
		{
			for(vector<raster_font_block*>::iterator it = raster_font_blocks.begin();
				it != raster_font_blocks.end(); ++it)
				delete *it;
			delete []name;
		}

		///	フォントブロックを追加します
		bool add_raster_font_block(const char* module_name)
		{
			raster_font_blocks.push_back(new raster_font_block(module_name));
			return true;
		}

		/// フォント名を取得します
		const char* get_name() const {  return name;  }

		///	フォントの種類を調べます
		font_type_t get_type() const { return font_base::FONT_TYPE_NUM_GOTHIC; }

		///	指定のドローコンテキストを使ってテキストを描画します
		error_code rasterize (
			DRW_CONTEXT_ID drwctx, //for WIN32, DRW_CONTEXT_ID is type-defined as HDC
			DRW_CONTEXT_ID drwctx_mask,
			GFX_DIMEN dst_x, GFX_DIMEN dst_y,
			u_int32 attrib,
			const u_int16* drwstring,
			size_t &num_chars_to_be_drawn,
			GFX_DIMEN &drawn_width,
			GFX_DIMEN &drawn_height,
			const int16 pad_array[]
			) const
			{
				// 描画結果の大きさが不明な場合は問い合わせる
				if( drawn_width==0 && drawn_height==0 )
				{
					get_string_boundingbox(attrib,drwstring,num_chars_to_be_drawn,pad_array,drawn_width,drawn_height,false);
				}

				// 指定されたフォント属性から横、縦のサイズを取得する
				int	char_width, char_height;
				parse_attribute ( attrib , char_width , char_height );
				
				// 指定されたフォントサイズのグリフデータを持つフォントブロックを探す
				const raster_font_block* target_font_block = NULL;
				for(vector<raster_font_block*>::const_iterator it = raster_font_blocks.begin();
					it != raster_font_blocks.end(); ++it)
				{
					//printf("---------------------------> width %d*******height %d\n",(*it)->get_char_width(),(*it)->get_char_height());
					if( (*it)->get_char_width()==char_width  &&  (*it)->get_char_height()==char_height )
					{
						target_font_block = (*it);
					}
				}
				if ( target_font_block == NULL )	//サイズの指定に一致するフォントブロックがない場合は何もしない
				{
					drawn_width=0;		drawn_height=0;
					return -1;
				}
				int	multiplier_x, multiplier_y;
				u_int16   wc;					//<これから描画されようとしている文字
				size_t chars_processed = 0;		//<描画した文字数
				drawn_width = 0;				//<描画した幅（ピクセル）
				GFX_DIMEN ext_dstx_base = 0;	//<次の文字の描画開始位置のx座標
                const u_char *pix_mem;
				GFX_DIMEN already_blted_width = 0; //<描画バッファを超える幅の文字列を描いたため既に転送された幅
				int count = 0;
//=============================================
//[NSV3 Porting]:: Performance improvement of raster font
//==============================================
#ifdef _LINUX
				u_char blew_up_image[2048*256] = {0};
#else
				u_char blew_up_image[2048*448] = {0};
#endif
				while ( num_chars_to_be_drawn-- != 0)    //<指定された文字数までしか描画しない
				{
					if (*drwstring == 0)  { break; }        //< NULL文字で終了
					else                  { wc = *drwstring; } //< 描画される文字列を参照
					//グリフデータを取得
					size_t  width, height, bytes_per_line;
					pix_mem = target_font_block->get_raster_image( wc, width, height );
					//pix_mem = this->get_raster_image( wc, width, height, bytes_per_line ); //[NSV3 Porting]
					if ( pix_mem==NULL ) { pix_mem = target_font_block->get_raster_image( 0x0020, width, height ); }
					bytes_per_line = (width+7)>>3;
					//この文字を描くとバッファの右端を越える場合は
					//いったん最終描画先にBitBLTしてしまう
					if( ext_dstx_base + width  >  g_extdmap.get_width() )
					//if( ext_dstx_base + width * multiplier_x  >  g_extdmap.get_width() )
					{
						bit_blt(g_extdmap,drwctx, dst_x+already_blted_width, dst_y-drawn_height, ext_dstx_base, drawn_height,0,0,drwctx_mask,NULL );		//[NSV3 Porting]: TBD
						already_blted_width += ext_dstx_base;
						ext_dstx_base = 0;
					}
					//次の文字へポインタを進める
					++drwstring;
					//拡大コピー処理
					/*make_blew_up_pixel_image(
						pix_mem , width , height ,
						(u_char*)(g_extdmap.get_pixel_buffer()), g_extdmap.get_width(), g_extdmap.get_bytes_per_line(), g_extdmap.get_height(),
						ext_dstx_base, 0 , 1, 1); //< 1倍固定 */
					//
#ifdef _LINUX										
					make_blew_up_pixel_image(
						pix_mem , width , height ,
						blew_up_image, 2048, bytes_per_line, 256,
						ext_dstx_base, 0 , 1, 1);//[NSV3 Porting]

#else
					make_blew_up_pixel_image(
						pix_mem , width , height ,
						blew_up_image, 2048, bytes_per_line, 448,
						ext_dstx_base, 0 , 1, 1);//[NSV3 Porting]
#endif
					ext_dstx_base += width;
					//描画済みの幅を更新
					//注：この処理をパディング適用のあとに移動してはならない。
					//    最後の文字の後ろにさらにパディングを加算するのは誤りであるため。
					drawn_width = already_blted_width + ext_dstx_base;
					//パディングの指定がある場合はそれを適用
					if(pad_array != NULL)
					{
						ext_dstx_base += *pad_array;
						++pad_array;
					}
					++chars_processed;
					bit_blt(g_extdmap,drwctx, dst_x+already_blted_width+(count * width), dst_y-drawn_height, width, drawn_height,0,0,drwctx_mask,blew_up_image );		//[NSV3 Porting]: TBD
					count++;
				}
				//未転送の文字が残っている場合はBitBLTする
				if ( ext_dstx_base != 0 ){
					//bit_blt(g_extdmap,drwctx, dst_x+already_blted_width, dst_y-drawn_height, ext_dstx_base, drawn_height,0,0,drwctx_mask,NULL );		//[NSV3 Porting]: TBD
				}
				num_chars_to_be_drawn = chars_processed;
				return SUCCESS;
			}

			error_code get_string_boundingbox(
				u_int32 attrib,
				const u_int16* drwstring,
				size_t &num_chars_to_be_drawn,
				const int16 pad_array[],
				GFX_DIMEN &drawn_width,
				GFX_DIMEN &drawn_height,
				bool prerasterize_flag ) const
			{
				// 指定されたフォント属性から横、縦の拡大率を取得する
				int	char_width, char_height;
				if(!parse_attribute ( attrib , char_width , char_height ))
				{
					drawn_width = drawn_height = 0;
					return -1;
				}				
				drawn_height = char_height;
				drawn_width = 0;
			
				while ( num_chars_to_be_drawn-- != 0) {   //<指定された文字数までしか描画しない
					if( *drwstring == 0 ) { break; }
					drawn_width += char_width;
					++drwstring;
				}
				return SUCCESS;
			}

			unsigned int get_internal_bpp() const { return 1; }

			///	@see	font_base::get_internal_coding_method()
			unsigned int get_internal_coding_method() const { return GFX_CM_1BIT; }
	private:
		///	@brief	グリフデータがなかったときに代わりに表示する「豆腐」のビットマップデータ
		///	@note	最大64×128ピクセルまで対応（1024=64/8*128)
		static const u_char tofu[1024];
		///	@brief	グリフデータがなかったときに代わりに表示する「豆腐」のビットマップデータを指すポインタを取得します
		static const u_char* get_tofu()
		{
			return tofu;
		}

		///	@brief	attrib 引数を解釈してフォントの幅と高さを取り出します
		static bool parse_attribute(u_int32 attrib, int& w, int& h)
		{
			w = (attrib>>16) & 0x3FF;
			h =  attrib      & 0x3FF;
			return true;
		}

	private:
		///	フォント名
		char*		name;
		///	フォントブロックの配列
		vector<raster_font_block*>	raster_font_blocks;
	};

}
