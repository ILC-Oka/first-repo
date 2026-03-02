/// @file
///	@brief	MAUIを一度だけ初期化する機能を提供するクラスを提供します
///	@author	TAKAHASHI Daisuke (OMRON HMI)
///	@note	This code is only for _OS9000

#pragma once

#if defined (_OS9000)

#include "maui_dummy.h"
#include <memory>

namespace omron_ns{
	///	MAUIを一度だけ初期化する機能を提供するクラス
	class maui_initializer
	{
		public:
			static void init_once() {
				if(p_only_instance.get()==NULL)
					p_only_instance = std::auto_ptr<maui_initializer>(new maui_initializer);
			}

		private:
			static std::auto_ptr<maui_initializer> p_only_instance;
		private:
			maui_initializer()
			{
				maui_init();
			}
			~maui_initializer() { /*maui_term();*/ }

		friend class std::auto_ptr<maui_initializer>;
	};
}// namespace omron_ns 
#endif //#if defined (_OS9000)
