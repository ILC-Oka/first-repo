///	@file
///	@brief	Arphic Mobile Font (with Layout Engine) を取り扱うクラスの宣言、および実装の一部
///	@author	TAKAHASHI Daisuke (OMRON HMI)
///	@date	Jan. 16. 2007

#pragma once

#if defined (_OS9000)
#	include "os9_module_utilities.hpp"
#elif defined (_WIN32)
#	include "path_utilities.hpp"
#endif

#include "draw_map.hpp"
#include "bit_blt.hpp"
#include "ns_font_base.hpp"
#include <aleuser.h>
#include <bi_lib.h>
#include "alemobi.h"
#include <assert.h>
#include <memory>
//#include <string>
#include <vector>
using namespace std;
#include "maui_dummy.h"
//#include <stddef.h>

extern omron_ns::draw_map g_extdmap;  ///< declared in extfont.cpp

namespace omron_ns {
	//#####################################################
	//#####################################################
	///	@brief	Arphic Mobile Font を初期化し、プログラム終了時には自動的に終了処理を行います。
	///	@author	TAKAHASHI Daisuke (OMRON HMI)
	///	@note	V8用からは、Win32版のみ、プロジェクトバージョンによって使用するフォントを切り替えるために再初期化できるよう機能拡張されています。
	///	@note	このクラスは Singleton です
	class mobile_font_initializer
	{
		public:
			///	@brief	このクラスの唯一のインスタンスを取得します
            static mobile_font_initializer& get_instance()
            {
				if(p_only_instance.get()==NULL) {
					p_only_instance = std::auto_ptr<mobile_font_initializer>(new mobile_font_initializer);
				}
				return *p_only_instance;
            }

			///	@brief	MobileFontを初期化します
			bool init(
				vector<font_base*> &font_list,	///< [out]	フォントクラスのポインタがここに追加されます（初回の初期化成功時のみ）
				u_int16 prjver_major,			///< [in]	プロジェクトのメジャーバージョンを指定します
				u_int16 prjver_minor			///< [in]	プロジェクトのマイナーバージョンを指定します
			); //実装は cpp

			///	@brief	レイアウトエンジン用ワーキングバッファのアドレスを取得します
            char* get_layout_working_buffer() const
			{
				if(valid_flag) {
					return layout_working_buffer;
				} else {
					return NULL;
				}
			}

			///	@brief	レイアウトエンジンに渡すパラメータ構造体の参照を取得します
			TArFontInfo& get_font_info()
			{
				if(valid_flag) {
					return ar_font_info;
				} else {
#if defined(_OS9000)
					return *(TArFontInfo*)NULL;
#elif defined (_WIN32)
					throw;
#endif
				}
			}

		private:
			///	@brief	コンストラクタ
			///	@note	Singleton クラスのため、コンストラクタは private です
			mobile_font_initializer() : valid_flag(false), mobile_font_working_buffer(NULL), layout_working_buffer(NULL)
										, font_module_header(NULL)
			{
                //初期化子で初期化できないデータメンバの初期化
				memset(&ar_font_info,0,sizeof(ar_font_info));
			}
			
			///	@brief	デストラクタ
			///	@note	Singleton クラスのため、デストラクタは private です
			~mobile_font_initializer()
			{
				//Mobile Font Engineを終了(現状無処理)
				//ワーキングバッファを解放
				delete []mobile_font_working_buffer;
				delete []layout_working_buffer;
                //フォントデータのデータモジュールをアンリンク
#if defined (_OS9000)
				if(font_module_header){	_os_unlink(font_module_header); }
#elif defined (_WIN32)
				if(font_module_header){ fclose(font_module_header); }
#endif
			}

			///	MobileFont Engine を初期化します
			///	@retval	true	成功
			///	@retval	false	失敗
			///	@note Mar. 17. 2008 HMI TAKAHASHI font_managerクラスを利用する関係で、実装を .cpp へ移動しました
			bool init_mobile_font_engine (
				u_int16 prjver_major,	///< [in] プロジェクトのメジャーバージョン
				u_int16 prjver_minor,	///< [in] プロジェクトのマイナーバージョン
				bool reinit_flag		///< [in] 再初期化フラグ、初回の初期化のときのみ false 、２度目以降の初期化のときは true にします
			);

			///	Mobile Font Engine を初期化します
			///	@retval	true	成功
			///	@retval	false	失敗
			bool init_layout_engine (
				bool reinit_flag		///< [in] 再初期化フラグ、初回の初期化のときのみ false 、２度目以降の初期化のときは true にします
			)
			{
				//ワーキングバッファの確保
				if ( layout_working_buffer == NULL ) {
					layout_working_buffer = new char[LAYOUT_WORK_BUF_SIZE];
				}
				if ( layout_working_buffer == NULL ) return false;
				//初期化実行 戻りが0の場合は成功、その他は失敗
				ALE_INT16 result = AleReset ( layout_working_buffer, LAYOUT_WORK_BUF_SIZE,
				                  GetMobileFontAleInterface(),
				                  reinterpret_cast<char*>(&ar_font_info));
                if ( result == 0 ) {
                    return true;
                } else {
                    delete []layout_working_buffer;
                    layout_working_buffer = NULL;
#if defined (_OS9000)
					if(font_module_header){
                        _os_unlink(font_module_header);
                    }
                    font_module_header = NULL;
#endif	//#if defined (_OS9000)
                    return false;
                }
			}
			
		private:
			///	Mobile Font Engine 用ワーキングバッファのサイズ
			static const size_t  MOBILE_FONT_WORK_BUF_SIZE;
			///	Layout Engine 用ワーキングバッファのサイズ
			static const size_t  LAYOUT_WORK_BUF_SIZE;
			///	唯一のインスタンス
			static std::auto_ptr<mobile_font_initializer>	p_only_instance;

			///	Mobile Font Engineが正しく初期化されているかどうかのフラグ
			bool         valid_flag;
			///	Mobile Font Engine用ワーキングバッファ
			char	     *mobile_font_working_buffer;
			/// Layout Engine用ワーキングバッファ
			char	     *layout_working_buffer;
#if defined(_OS9000)
            /// (NS) フォントのデータモジュールヘッダへのポインタ
            mh_com       *font_module_header;
#elif defined (_WIN32)
            /// (Win32) フォントのデータファイルのファイルポインタ
			FILE         *font_module_header;
#endif
			///	TArFontInfo
			TArFontInfo  ar_font_info;
		///	std::auto_ptr が private デストラクタにアクセスできるようにするためのfriend宣言
		friend class std::auto_ptr<mobile_font_initializer>;
	};


	//#####################################################
	//#####################################################
	///	@brief	Arphic Mobile Font を取り扱うクラスです。
	///	@author	TAKAHASHI Daisuke (OMRON HMI)
	class mobile_font : public font_base
	{
		public:
			///	@brief	コンストラクタ
			mobile_font(
				const char* font_name_	///< [in]	フォント名
			)	: name(NULL), valid_flag(false)
			{
				size_t font_name_len = strlen(font_name_);
				name = new char[font_name_len+1];
				strncpy(name,font_name_,font_name_len+1);
				valid_flag = true;
			}

			///	@brief	デストラクタ
			~mobile_font()
			{
				delete []name;
			}

			///	@brief	このクラスが正常に構築され、使用可能であるかどうかを調べます
			bool is_valid() const { return valid_flag; }

			///	@brief	フォントの種類を表す型
			typedef font_base::font_type_t font_type_t;
			///	@see	font_base::get_type()
			font_type_t get_type() const { return font_base::FONT_TYPE_ARPHIC_MOBILE; }
			///	@see	font_base::get_name()
			const char* get_name() const { return name; }
			///	@see	font_base::get_internal_bpp()
			unsigned int get_internal_bpp() const { return 1; }
			///	@see	font_base::get_internal_coding_method()
			unsigned int get_internal_coding_method() const { return GFX_CM_1BIT; }

		private:
			///	タイ語が入っているか調べるとともに、実際に描画すべき文字列を作成します
			static bool is_thai_included_and_make_real_string(const u_int16* src, u_int16* dst, size_t &num_chars_to_be_drawn)
			{
				bool result = false;
				size_t i=0; //chsnged size_t to unsigned long
				for(; i<num_chars_to_be_drawn; ++i) {
					if(src[i]==0) break;	//NULLで終了
					if(!result &&
						(
							( src[i]>=0x0900 && src[i]<0x0980 ) ||
							( src[i]>=0x0E00 && src[i]<0x0E7F )
						)
					)
					{	//タイ文字またはヒンディ語が見つかったら結果をtrueにする
						result = true;
					}
					dst[i]=src[i];
				}
				num_chars_to_be_drawn = i;
				dst[i]=0;
				return result;
			}
		public:
			///	@see	font_base::get_string_boundingbox()
			error_code get_string_boundingbox(
				u_int32 attrib,
				const u_int16* drwstring,
				size_t &num_chars_to_be_drawn, //tbd changed size_t to unsigned long
		        const int16 pad_array[],
				GFX_DIMEN &drawn_width,
				GFX_DIMEN &drawn_height,
				bool prerasterize_flag
			) const;

			///	@see	font_base::rasterize()
			error_code rasterize(
				DRW_CONTEXT_ID drwctx,
				DRW_CONTEXT_ID drwctx_mask,
				GFX_DIMEN dst_x,
				GFX_DIMEN dst_y,
				u_int32 attrib,
				const u_int16* drwstring,
				size_t &num_chars_to_be_drawn,
				GFX_DIMEN &drawn_width,
				GFX_DIMEN &drawn_height,
				const int16 pad_array[]
			) const;



		private:
			/// @brief	attrib 引数を解釈して文字の幅と高さの設定値を取り出します
			static void decode_attribute ( u_int32 attrib, unsigned short &width, unsigned short &height )
			{
				width  = (attrib>>16) & 0x3FF;
				height =  attrib      & 0x3FF;
			}

			/// @brief	Arphic Layout Engine に対してこのフォントを設定します
			///	@param	width_pixels	[in]	フォントの標準幅
			///	@param	height_pixels	[in]	フォントの標準高さ
			///	@retval	true	成功
			///	@retval	false	失敗
			bool set_font ( unsigned short width_pixels, unsigned short height_pixels ) const;

			///	@brief	AleGetStringFontInfo の各メンバを適切に設定します
			static bool set_rasterize_info (
				AleGetStringFontInfo& info,	///< [out]	メンバを設定する構造体の参照
				const u_int16* drwstring,	///< [in]	描画するワイド文字列を指すポインタ
				AleFontMetrics* pMetrics,	///< [in]	描画結果を受け取るための AleFontMetrics オブジェクトを指すポインタ
				bool calc_size_only			///< [in]	実際の描画はさせずに描画結果の矩形の大きさだけを取得したい場合は true にします
			)
			{
				memset(&info,0,sizeof(AleGetStringFontInfo));
				info.CodeType       = 1;  // the value 1 means UNICODE
				info.String         = reinterpret_cast<ALE_UINT16*>(const_cast<u_int16*>(drwstring));
				info.FontBuffer     = calc_size_only ? NULL : (reinterpret_cast<char*>(g_extdmap.get_pixel_buffer()));
				info.BufferRowByteTotal    = static_cast<ALE_INT16>(g_extdmap.get_bytes_per_line());
				info.BufferColumnByteTotal = static_cast<ALE_INT16>(g_extdmap.get_height());
				info.FontMetrics    = pMetrics;
				info.CharFontBuffer = NULL;
				info.CharSpace      = 0;
				info.CharPosition   = NULL;
				info.DoNotClearBuffer = 1; // バッファは自前でクリアする
				info.StartX         = 0;
				info.StartY         = 0;
				info.Padding        = 0;

				return true;
			}

		private:
			/// フォント名
			char *name;
			/// @brief	Arphic Mobile Font の FONTID
			///	@note	[0]:CJK優先順位JGB, [1]:CJK優先順位GBJ, [2]:CJK優先順位BGJ
			static const unsigned short  font_id[4];
			///	有効フラグ。正しく初期化されているときにtrue
			bool            valid_flag;
	};
} //namespace omron_ns
