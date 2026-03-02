///	@file
///	@brief	ラスタライザが文字列のサイズ計算の段階で行うプリラスタライズにつけるIDを管理します
///	@author	TAKAHASHI Daisuke (OMRON HMI)
///	@date	Jan. 24. 2007

#include "extfont.h"
#include <limits.h>
#include <memory>
using std::auto_ptr;

#if defined (_WIN32)
#	include "_typedef_for_win.hpp"
#endif


namespace omron_ns{
	///	ラスタライザが文字列のサイズ計算の段階で行うプリラスタライズにつけるIDを管理するクラス
	///	@author	TAKAHASHI Daisuke (OMRON HMI)
	class prerasterize_id_manager{
		private:
			///	@brief	コンストラクタ (Singletonのため、コンストラクタは private です
			prerasterize_id_manager() : current_id(1) {}
			///	@brief	デストラクタ (Singletonのため、デストラクタは private です
			~prerasterize_id_manager() {}
			///	唯一のインスタンス
			static auto_ptr<prerasterize_id_manager> p_only_instance;

		public:
			///	prerasterize_id_manager の唯一のインスタンスを取得します
			static prerasterize_id_manager& get_instance()
			{
				if(p_only_instance.get()==NULL) {
					p_only_instance = auto_ptr<prerasterize_id_manager>(new prerasterize_id_manager);
				}
				return *p_only_instance;
			}

			///	発行されるプリラスタライズIDの最大値
			static const unsigned int EXT_TXT_PRERASTERIZE_ID_MAX;

			///	プリラスタライズIDを発行します
			EXT_TXT_PRERASTERIZE_ID create_id(GFX_DIMEN width_, GFX_DIMEN height_) {
				++current_id;
				if ( current_id > EXT_TXT_PRERASTERIZE_ID_MAX ) { current_id = 1; }
				width = width_;  height = height_;
				return current_id;
			}
			
			GFX_DIMEN get_prerasterized_width()  const { return width;  }
			GFX_DIMEN get_prerasterized_height() const { return height; }
			
			///	指定されたプリラスタライズIDが、前回 create_id で発行したIDと同じかテストします
			bool operator ==(EXT_TXT_PRERASTERIZE_ID tested_id)
			{
				return current_id == tested_id;
			}

		private:
			EXT_TXT_PRERASTERIZE_ID current_id;
			GFX_DIMEN width, height;

		friend class std::auto_ptr<prerasterize_id_manager>;
	};

} //namespace omron_ns
