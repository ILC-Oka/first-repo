///	@file
///	@brief	ラスタライザが文字列のサイズ計算の段階で行うプリラスタライズにつけるIDを管理します
///	@author	TAKAHASHI Daisuke (OMRON HMI)
///	@date	Jan. 24. 2007
#include "Extfontcommon.h"
#include "ns_prerasterize_id_manager.hpp"

namespace omron_ns{
	///	@sa	ns_prerasterize_id_manager.hpp
	auto_ptr<prerasterize_id_manager> prerasterize_id_manager::p_only_instance;

	///	@sa	ns_prerasterize_id_manager.hpp
	const unsigned int prerasterize_id_manager::EXT_TXT_PRERASTERIZE_ID_MAX = UINT_MAX-0xFF;
}
