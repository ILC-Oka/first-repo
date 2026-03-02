///	@file
///		@brief	7セグフォントに対応します
///		@author	TAKAHASHI Daisuke (OMRON HMI)

#pragma once

#if defined(_OS9000)
#include "maui_dummy.h"
//#	include <module.h>
#	include "os9_module_utilities.hpp"
#elif defined (_WIN32)
#	pragma warning(disable:4267)
#	include "path_utilities.hpp"
#	include <io.h>
#	include <fcntl.h>
#endif

#include <string.h>
#include <memory>
#include <vector>
#include <utility>
using namespace std;

#include "ns_font_base.hpp"
#include "ns_7seg_font_block.hpp"
#include "draw_map.hpp"
#include "bit_blt_gray_bitmap.hpp"

namespace omron_ns
{
	///	@brief	7セグフォントを扱うクラスです
	///	@author	TAKAHASHI Daisuke (OMRON HMI)
	///	@note 固定サイズ版をとりまとめて、数段階のサイズ指定が可能なフォントとして振る舞います
	class seven_seg_font : public font_base
	{
		public:
			///	コンストラクタ
			///	@param	name_			[in]	フォント名
			///	@param	module_name_	[in]	モジュール名の基本部分
			seven_seg_font(const char* name_, const char* module_name_)
				: name(NULL)
			{
				size_t name_len = strlen(name_);
				name = new char[name_len+1];
				if(name==NULL) return;
				strncpy(name,name_,name_len+1);
				///@todo 設定ファイル等からフォントの情報を得るように修正する
				size_t module_name_len = strlen(module_name_);
				char* module_name = new char[module_name_len+16];
				strncpy(module_name,module_name_,module_name_len+1);

#if defined (_OS9000)
#	define THIRD_ARG ,seven_seg_font::tmp_drawmap
#elif defined (_WIN32)
#	define THIRD_ARG 
#endif
 				module_name[module_name_len]=0; strncat(module_name,"_008x014.7seg",13); font_blocks.push_back(make_pair((u_int32)0x0008000E,new seven_seg_font_block ( module_name THIRD_ARG )));
				module_name[module_name_len]=0; strncat(module_name,"_012x021.7seg",13); font_blocks.push_back(make_pair((u_int32)0x000C0015,new seven_seg_font_block ( module_name THIRD_ARG )));
				module_name[module_name_len]=0; strncat(module_name,"_016x027.7seg",13); font_blocks.push_back(make_pair((u_int32)0x0010001B,new seven_seg_font_block ( module_name THIRD_ARG )));
				module_name[module_name_len]=0; strncat(module_name,"_020x034.7seg",13); font_blocks.push_back(make_pair((u_int32)0x00140022,new seven_seg_font_block ( module_name THIRD_ARG )));
				module_name[module_name_len]=0; strncat(module_name,"_024x041.7seg",13); font_blocks.push_back(make_pair((u_int32)0x00180029,new seven_seg_font_block ( module_name THIRD_ARG )));
				module_name[module_name_len]=0; strncat(module_name,"_032x054.7seg",13); font_blocks.push_back(make_pair((u_int32)0x00200036,new seven_seg_font_block ( module_name THIRD_ARG )));
				module_name[module_name_len]=0; strncat(module_name,"_048x082.7seg",13); font_blocks.push_back(make_pair((u_int32)0x00300052,new seven_seg_font_block ( module_name THIRD_ARG )));
				module_name[module_name_len]=0; strncat(module_name,"_064x108.7seg",13); font_blocks.push_back(make_pair((u_int32)0x0040006C,new seven_seg_font_block ( module_name THIRD_ARG )));
				module_name[module_name_len]=0; strncat(module_name,"_080x135.7seg",13); font_blocks.push_back(make_pair((u_int32)0x00500087,new seven_seg_font_block ( module_name THIRD_ARG )));
				module_name[module_name_len]=0; strncat(module_name,"_096x161.7seg",13); font_blocks.push_back(make_pair((u_int32)0x006000A1,new seven_seg_font_block ( module_name THIRD_ARG )));
				module_name[module_name_len]=0; strncat(module_name,"_112x188.7seg",13); font_blocks.push_back(make_pair((u_int32)0x007000BC,new seven_seg_font_block ( module_name THIRD_ARG )));
				module_name[module_name_len]=0; strncat(module_name,"_128x216.7seg",13); font_blocks.push_back(make_pair((u_int32)0x008000D8,new seven_seg_font_block ( module_name THIRD_ARG )));
				module_name[module_name_len]=0; strncat(module_name,"_160x269.7seg",13); font_blocks.push_back(make_pair((u_int32)0x00A0010D,new seven_seg_font_block ( module_name THIRD_ARG )));
				module_name[module_name_len]=0; strncat(module_name,"_200x336.7seg",13); font_blocks.push_back(make_pair((u_int32)0x00C80150,new seven_seg_font_block ( module_name THIRD_ARG )));
#undef THIRD_ARG
				delete []module_name;
			}

			///	デストラクタ
			~seven_seg_font()
			{
				for(font_blocks_t::iterator it = font_blocks.begin();
					it != font_blocks.end();  ++it)
				{
					delete (*it).second;
				}
				delete []name;
			}

			///	@brief	ラスタライズします
			///	@note	drawn_width と drawn_height の両方に 0 を代入した GFX_DIMEN の参照を渡すと、サイズを再計算します。
			///	@return	0ならば成功、それ以外の値はOS9のエラーコード
			error_code rasterize (
				DRW_CONTEXT_ID drwctx,			///< [in]	描画先のドローコンテキスト
				DRW_CONTEXT_ID drwctx_mask, 	///< [in]	マスクビットマップを描画させます(Win32版のみ動作)
                GFX_DIMEN dst_x,				///< [in]	描画先の左上の x 座標
                GFX_DIMEN dst_y,				///< [in]	描画先の左上の y 座標
				u_int32 attrib,					///< [in]	描画属性(上位16ビットのうちの下位10ビットが幅，下位16ビットのうちの下位10ビットが高さ)
				const u_int16* drwstring,		///< [in]	描画するUnicode文字列
				size_t &num_chars_to_be_drawn,	///< [i/o]	描画する最大文字数。関数終了後は実際に描画した文字数で置き換わります。
				GFX_DIMEN &drawn_width,			///< [i/o]	描画する幅
				GFX_DIMEN &drawn_height,		///< [i/o]	描画する高さ
				const int16 pad_array[]			///< [in]	パディング情報。現時点では NULL を指定してください
				) const
			{
				font_blocks_t::const_iterator it;
				for( it = font_blocks.begin();  it != font_blocks.end();  ++it) {  if( (*it).first==attrib ) break;  }
				if ( it == font_blocks.end() || (*it).second==NULL ) { return EOS_UNKSVC; }
				return (*it).second->rasterize(
					drwctx, drwctx_mask, dst_x, dst_y, attrib,
					drwstring, num_chars_to_be_drawn,
					drawn_width, drawn_height, pad_array);
			}

			///	@brief	文字列の描画結果を囲む矩形のサイズを取得します
			///	@return	0ならば成功、それ以外の値はOS9のエラーコード
			error_code get_string_boundingbox(
				u_int32                  attrib,					///< [in]	描画属性(上位16ビットのうちの下位10ビットが幅，下位16ビットのうちの下位10ビットが高さ)
				const u_int16            *drwstring,				///< [in]	描画するUnicode文字列
				size_t                   &num_chars_to_be_drawn,	///< [i/o]	描画する最大文字数。関数終了後は実際に描画した文字数で置き換わります。
				const int16              pad_array[],				///< [in]	パディング情報。現時点では NULL を指定してください
				GFX_DIMEN                &drawn_width,				///< [i/o]	描画する幅
				GFX_DIMEN                &drawn_height,				///< [i/o]	描画する高さ
				bool                     prerasterize_flag			///< [in]	現時点では無効です false を指定してください
				) const
			{
 				font_blocks_t::const_iterator it;
				for( it = font_blocks.begin();  it != font_blocks.end();  ++it) {  if( (*it).first==attrib ) break;  }
				if ( it == font_blocks.end() || (*it).second==NULL ) {
					drawn_height = drawn_width = 0;
					return EOS_UNKSVC;
				}
				return (*it).second->get_string_boundingbox(
					attrib, drwstring, num_chars_to_be_drawn, pad_array, drawn_width, drawn_height, prerasterize_flag);
			}

			///	@brief	フォントの種類を取得します
			font_type_t get_type() const { return font_base::FONT_TYPE_7SEG; }
			///	@brief	フォント名を取得します
			const char* get_name() const { return name; }

			unsigned int get_internal_bpp() const { return 4; }

			///	@see	font_base::get_internal_coding_method()
			unsigned int get_internal_coding_method() const { return GFX_CM_4BIT; }

		private:
			///	フォントブロックの配列
			typedef vector<pair<u_int32,seven_seg_font_block*> > font_blocks_t;
			///	フォント名
			char*								name;
			///	特定のサイズだけのフォントを含むブロックの集合
			font_blocks_t						font_blocks;
			///	テンポラリドローマップ
			static draw_map	 tmp_drawmap;
	};

	///	@brief	7セグフォントを初期化します
	///	@author	TAKAHASHI Daisuke (OMRON HMI)
	class seven_seg_font_initializer
	{
		public:
			///	唯一のインスタンスを取得します
			static seven_seg_font_initializer& get_instance()
			{
				if(p_only_instance.get()==NULL) {
					p_only_instance = std::auto_ptr<seven_seg_font_initializer>(new seven_seg_font_initializer);
				}
				return *p_only_instance;
			}

			///	@brief	7セグフォントを1度だけ初期化します
			///	@param	font_list	[i/o]	この配列の後ろにフォントが追加されます
			///	@retval	true	初期化は成功しました、または既に初期化されています
			///	@retval	false	初期化に失敗しました
			bool init_once(vector<font_base*> &font_list)
			{
				if(!valid_flag) {
					///	@todo	設定ファイルからフォント情報を取得するように変更する
					seven_seg_font* new_font=
						new seven_seg_font("OMR_COOL_7SEG" ,"HG7S");
					if(new_font==NULL) return false;
					font_list.push_back(new_font);
					valid_flag = true;
				}
				return true;
			}

		private:
			///	@brief	コンストラクタ
			///	@note	Singleton のため、コンストラクタは private です
			seven_seg_font_initializer() : valid_flag(false) {}

		private:
			///	唯一のインスタンス
			static auto_ptr<seven_seg_font_initializer> p_only_instance;
			///	このインスタンスが有効であるとき、trueにします
			bool valid_flag;
	};
}
