///	@file
///	@brief	maui_initializer クラスのメンバの初期化を記述します
///	@author	TAKAHASHI Daisuke (OMRON HMI)
///	@note	This code is only for _OS9000

#if defined (_OS9000)
#include "Extfontcommon.h"
#include "maui_initializer.hpp"
namespace omron_ns{
	///	@sa	maui_initializer.hpp
	std::auto_ptr<maui_initializer> maui_initializer::p_only_instance;
}

#endif	//#if defined (_OS9000)
