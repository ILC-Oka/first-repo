///	@file
///		@brief	ラスタフォントを扱うns::raster_fontクラスの補助クラスを定義します（NS本体用）

#pragma once

#if defined (_LINUX)
//#include "maui_dummy.h"
#include "_typedef_for_win.hpp"
#elif defined (_WIN32)
#include "_typedef_for_win.hpp"
#else
#error
#endif

#include <cstring>
#include <exception>
#include <climits>
using namespace std;
extern _SWAP_(void*,int);
// MWOSのコンパイラは、friend 宣言の前にプロトタイプを書いておかないとコンパイルが通らない
void omron_ns__font_block_class_test();

namespace omron_ns
{
	///	@brief	ラスタフォントのフォントブロックを扱うクラスです
	///	@author	TAKAHASHI Daisuke (OMRON HMI)
	class raster_font_block
	{
		public:
			///	コンストラクタ
			///	@param	module_name	[in]	フォントのデータが格納されたデータモジュールの名前
			explicit raster_font_block(const char* module_name)
			 : initialized_flag(false), start_char(0), end_char(0), char_width(0), char_height(0),
			   bytes_per_char(0), mod_header(NULL), table(NULL), glyph(NULL)
			{
				if(module_name==NULL) { return; } // throw exception(); }
				struct _font_header {	//フォントの情報を参照するための補助構造体
					u_int16 start_code, end_code, width, height;
					u_int32 table_offset, data_offset;  };

				//フォントのデータが格納されたデータモジュールをリンク
				_font_header *mod_exec;  void* mod_exec_voidp;
				error_code ec = link_module ( module_name, mod_header, mod_exec_voidp );
				if(ec!=SUCCESS)  {  return; }//throw exception();  }
				char * p;
				p=strstr(module_name,"GothicNumeral");
				if(p)
				mod_exec_voidp = (void*)((char*)mod_exec_voidp+136);				//[NSV3 Porting]: to point out data (after header)
				else
				mod_exec_voidp = (void*)((char*)mod_exec_voidp+120);

                mod_exec = reinterpret_cast<_font_header*>(mod_exec_voidp);

				//各メンバを適切に設定する
				//Win32の場合のみエンディアン変換する
#if defined (_OS9000)
//======================================
//NSV3 porting : swap required for Linux
//========================================
#if 0
                start_char	= mod_exec->start_code;
				end_char	= mod_exec->end_code;
				char_width	= mod_exec->width;
				char_height	= mod_exec->height;
				bytes_per_char = (char_width + 7) / 8 * char_height;
				table		= reinterpret_cast<u_int16*>
								( reinterpret_cast<u_char *>(mod_header) +			//[NSV3 Porting]: temp change
													mod_exec->table_offset );
				glyph		= reinterpret_cast<u_char *>(mod_header) +				//[NSV3 Porting]: temp change
								  					mod_exec->data_offset;
#else			//NSV3 porting : swap required for Linux
				start_char	= inverse_byte_order( mod_exec->start_code );
				end_char	= inverse_byte_order( mod_exec->end_code );
				char_width	= inverse_byte_order( mod_exec->width );
				char_height	= inverse_byte_order( mod_exec->height );
				bytes_per_char = (char_width + 7) / 8 * char_height;
				table		= reinterpret_cast<u_int16*>
								( reinterpret_cast<u_char *>(mod_header) +
													inverse_byte_order( mod_exec->table_offset ) );
				glyph		= reinterpret_cast<u_char *>(mod_header) +
								  					inverse_byte_order( mod_exec->data_offset );
#endif												
#elif defined (_WIN32)
				start_char	= inverse_byte_order( mod_exec->start_code );
				end_char	= inverse_byte_order( mod_exec->end_code );
				char_width	= inverse_byte_order( mod_exec->width );
				char_height	= inverse_byte_order( mod_exec->height );
				bytes_per_char = (char_width + 7) / 8 * char_height;
				table		= reinterpret_cast<u_int16*>
								( reinterpret_cast<u_char *>(mod_header) +
													inverse_byte_order( mod_exec->table_offset ) );
				glyph		= reinterpret_cast<u_char *>(mod_header) +
								  					inverse_byte_order( mod_exec->data_offset );
#endif
				//初期化済みフラグをオン
				initialized_flag = true;
			}

			///	デストラクタ
			~raster_font_block()
			{
				if(mod_header!=NULL)
				{
#if defined (_OS9000)
					_os_unlink( mod_header );
#elif defined (_WIN32)
					os9_module_directory::get_instance().unlink_module( mod_header );
#endif
				}
			}
			
			///	グリフデータへのポインタを取得します
			///	@param	wc	[in] 文字コード
			///	@param	w	[out] グリフデータの幅（ピクセル数）を受け取るための size_t 変数の参照
			///	@param	h	[out] グリフデータの高さ（ピクセル数）を受け取るための size_t 変数の参照
			const u_char* get_raster_image(u_int16 wc, size_t &w, size_t &h) const
			{
				size_t offset = get_image_offset(wc);
				if(offset == 0xFFFF)
				{	//フォントがない場合はNULL
					return NULL;
				}
				else
				{	//フォントがあるならそれへのポインタ
					w = char_width;  h = char_height;
					return &glyph[bytes_per_char*offset];
				}
			}
			
			///	このフォントブロックに含まれる文字の幅を取得します
			size_t get_char_width()  const { return char_width; }
			///	このフォントブロックに含まれる文字の高さを取得します
			size_t get_char_height() const { return char_height; }
			///	このフォントブロックが正しく初期化されているかを調べます
			bool   is_initialized()  const { return initialized_flag; }

		private:
			///フォントテーブルの要素数を調べます
			size_t get_table_size() const
			{
				if(initialized_flag == false)		return 0;
				else	return (end_char - start_char + 1);
			}

			///フォントテーブルのサイズをバイト単位で調べます
			size_t get_table_size_in_byte() const
			{
				return sizeof(unsigned short) * get_table_size();
			}

			///フォントのグリフデータのraster_imageメンバ内でのオフセットを求めます
			unsigned short get_image_offset(u_int16 wc) const
			{
				if( wc < start_char || wc > end_char )
					return 0xFFFF;
#if defined (_WIN32)
				return inverse_byte_order(table[wc - start_char]);
#elif defined (_LINUX)
				return inverse_byte_order(table[wc - start_char]);			//[NSV3 Porting]: temp change
#elif defined (_OS9000)
				return table[wc - start_char];
#endif
			}

		private:
			///	開始文字コード
			u_int16			start_char;
			///	終了文字コード
			u_int16			end_char;
			///	(OS9) テーブルデータへのポインタ
			const u_int16*	table;
			///	(OS9) グリフデータへのポインタ
			const u_char*	glyph;
			///	初期化フラグ
			bool			initialized_flag;
			///	文字の幅
			u_int16			char_width;
			///	文字の高さ
			u_int16			char_height;
			///	1文字のバイト数
			size_t			bytes_per_char;
			///	このフォントのデータを保持するデータモジュールのヘッダへのポインタ
			mh_com			*mod_header;
		
		/// 単体テストのための friend 宣言
		friend void ::omron_ns__font_block_class_test();
	};
}
