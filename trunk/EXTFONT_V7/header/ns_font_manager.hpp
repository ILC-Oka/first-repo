// ns_font_manager.hpp
///	@file
///		@brief	NS本体用のフォントマネージャクラスを定義します
///		@author	TAKAHASHI Daisuke (OMRON HMI)
///		@date	2006年1月13日

#pragma once
#ifndef NS_FONT_MANAGER_HPP_INCLUDED__
#define NS_FONT_MANAGER_HPP_INCLUDED__


#if defined (_OS9000)
#	include "extfont.h"
#	include "os9_module_utilities.hpp"
#elif defined (_WIN32)
#	include "os9_module_emulator.hpp"
#endif

#include "ns_raster_font.hpp"
#include "ns_mobile_font.hpp"
#include "ns_7seg_font.hpp"


#include <stdlib.h>
#include <stdio.h>
#include <vector>
#include <memory>
using std::vector;
using std::auto_ptr;

/// font_manager クラスの単体テスト用関数
void omron_ns__font_manager_class_test();

namespace omron_ns {
	///	@brief	NS本体用のフォントマネージャクラス
	///	@author	TAKAHASHI Daisuke (OMRON HMI)
	class font_manager
	{
		private:
			///	コンストラクタ
			explicit font_manager() : is_initialized(false), current_cjk_priority(EXT_TXT_CJK_PRIORITY_JP_CH_TW_KR), prjver_major(7), prjver_minor(0)
#if defined (_OS9000)
									 , mod_header(NULL)
#endif
			{
#if defined (_WIN32)
				//try{
				os9_module_directory &os9md = os9_module_directory::get_instance(); 
				os9md.load_module(make_font_path(_T("FONTS")).c_str());
				os9md.load_module(make_font_path(_T("HG7S")).c_str());
#endif

				bool r1 = raster_font_initializer::get_instance().init_once(fonts);
				bool r2 = mobile_font_initializer::get_instance().init(fonts, prjver_major, prjver_minor);		//[NSV3 Porting]: temp change
				bool r3 = seven_seg_font_initializer::get_instance().init_once(fonts);							//[NSV3 Porting]: temp change

/*				for(font_ptr_list_t::const_iterator it = fonts.begin();
					it!=fonts.end(); ++it)
				{
					printf("%s\n",(*it)->get_name());
				}
*/
				if(r1||r2||r3) {				//[NSV3 Porting]: temp change (r1/*||r2||r3*/)
					is_initialized = true;
				} else  {
					is_initialized = false;
					#if defined (_OS9000)
										return;
					#elif defined (_WIN32)
										throw std::exception();
					#endif
				}
#if defined (_WIN32)
/*				}catch(...){
					is_initialized = false;
					return;
				}*/
#endif
			}
			
			///	デストラクタ
			~font_manager()
			{
				clear();
			}

			///	@brief	登録されているフォントオブジェクトを全て削除します
			void clear()
			{
				is_initialized = false;
				for( font_ptr_list_t::iterator it=fonts.begin();
					it != fonts.end();  ++it )
					delete *it;
				fonts.clear();
#if defined (_OS9000)
				_os_unlink( mod_header );
#endif
			}

		public:
			///	font_manager クラスの唯一のインスタンスの参照を取得します
			static font_manager& get_instance() {
				if( p_only_instance.get() == NULL ) {
					p_only_instance = std::auto_ptr<font_manager>(new font_manager);
				}
				return *p_only_instance;
			}

			///	フォントオブジェクトのポインタを取得します。
			///	@param	id	[in]  フォントを識別するID。font_manager::FONT_????のenum定数定義を参照
			///	@return	フォントがない場合はNULL、それ以外の場合はidに相当するフォントオブジェクトへのポインタ
			UNIFONT get_font(int id) const
			{
				return get_font(font_id_to_name(id));
			}

			///	フォントオブジェクトのポインタを取得します。
			///	@return	フォントがない場合はNULL、それ以外の場合はidに相当するフォントのハンドラ
			UNIFONT get_font(const char* fontname) const
			{
				//"まさかのNULL"チェック
				if(fontname == NULL) return NULL;
				
				for( font_ptr_list_t::const_iterator it=fonts.begin();
					 it != fonts.end();  ++it )
				{
					//printf("%s\n",(*it)->get_name());
					if( strcmp( (*it)->get_name(),fontname) == 0 )
					{
						return *it;
					}
				}
				return NULL;
			}

			///	CJK優先順位を設定します
			error_code set_cjk_priority ( ext_txt_cjk_priority_t new_priority )
			{
				current_cjk_priority = new_priority;
				return SUCCESS;
			}

			///	CJK優先順位を取得します
			ext_txt_cjk_priority_t get_cjk_priority () const
			{
				return current_cjk_priority;
			}

			///	プロジェクトバージョンを設定します
			bool set_project_version ( u_int16 major_version, u_int16 minor_version )
			{
				prjver_major = major_version;
				prjver_minor = minor_version;
				mobile_font_initializer::get_instance().init(fonts, major_version,minor_version);
				return true;
			}

			///	プロジェクトバージョンを取得します
			void get_project_version ( u_int16 &major, u_int16 &minor ) const
			{
				major = prjver_major;
				minor = prjver_minor;
			}
			///	プロジェクトバージョンを単一の32ビット値として取得します
			///	@note	上位16ビットにメジャーバージョンが、下位16ビットにマイナーバージョンが入ります
			u_int32 get_project_version () const
			{
				return static_cast<u_int32>(prjver_major) << 16  |
				       static_cast<u_int32>(prjver_minor);
			}

			///	明示的にフォントの使用を終了します
			void terminate()
			{
				clear();
			}

		private:
			///	フォントIDをフォント名に変換します
			static const char* font_id_to_name(size_t id) 
			{
				if(id < 0 || id > max_font_id) return NULL;
				return font_name[id];
			}

			/// フォントオブジェクトへのポインタのリスト型
			typedef vector<font_base*> font_ptr_list_t;

			/// font_id_to_name でサポートされるフォントIDの最大値
			///	@note	extfont.l が管理できるフォント数の上限を示すものではない。<!--
			///		-->	フォント名で直接アクセスする方式であれば、いくつフォントがあっても<!--
			///		--> get_font を使って問題なくハンドルを取得できる。
			static const size_t		max_font_id;
			///	フォントIDとフォント名の対応表
			static const char*		font_name[];
			///	フォントオブジェクトへのポインタの配列
			font_ptr_list_t			fonts;
			///	初期化済みフラグ
			bool					is_initialized;
			///	現在のCJK優先順位
			ext_txt_cjk_priority_t	current_cjk_priority;
#if defined (_OS9000)
			///	フォント情報モジュールのモジュールヘッダ
			mh_com*					mod_header;
#endif
			///	プロジェクトのメジャーバージョン
			///	@note	MobileFontの品位向上版を表示するかどうかの選択に使用する
			u_int16					prjver_major;
			///	プロジェクトのマイナーバージョン
			///	@note	MobileFontの品位向上版を表示するかどうかの選択に使用する
			u_int16					prjver_minor;

			///	唯一のインスタンス
			static std::auto_ptr<font_manager> p_only_instance;

		///	単体テスト用関数の friend 宣言
		friend class std::auto_ptr<font_manager>;
		///	単体テスト用関数の friend 宣言
		friend void ::omron_ns__font_manager_class_test();
	};

}

#endif //#ifndef NS_FONT_MANAGER_HPP_INCLUDED__
