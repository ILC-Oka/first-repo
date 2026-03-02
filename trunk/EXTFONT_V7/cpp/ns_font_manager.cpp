// ns_font_manager.cpp
///	@file
///		@brief	NS本体用のフォントマネージャクラスの定数定義です
///		@author	TAKAHASHI Daisuke (OMRON HMI)
///		@date	2006年1月13日
#include "Extfontcommon.h"
#include "ns_font_manager.hpp"

namespace omron_ns{
	///	@sa ns_font_manager.hpp
	const size_t font_manager::max_font_id = 32;
	///	@sa ns_font_manager.hpp
	const char*  font_manager::font_name[] = {
		"Rough",			//	0
		"Standard",			//	1
		"Fine",				//	2
		"ProconBtc",		//	3
		"ProconBts",		//	4
		"ProconLcd",		//	5
		"ProconBtc-NS5",	//	6
		"ProconBts-NS5",	//	7
		"ProconLcd-NS5",	//  8
		"Petit",			//	9
		"NUMERAL_GOTHIC",	//	10
		"Mini",				//	11
		NULL,				//	12
		NULL,				//	13
		NULL,				//	14
		NULL,				//	15
		NULL,				//	16
		NULL,				//	17
		NULL,				//	18
		NULL,				//	19
		"ARP_MB_GOTHIC",	//	20
		NULL,				//	21
		NULL,				//	22
		NULL,				//	23
		NULL,				//	24
		NULL,				//	25
		NULL,				//	26
		NULL,				//	27
		NULL,				//	28
		NULL,				//	29
		"OMR_COOL_7SEG",	//	30
		NULL,				//	31
		NULL,				//	32
	};

	///	@sa ns_font_manager.hpp
	std::auto_ptr<font_manager> font_manager::p_only_instance;
}

