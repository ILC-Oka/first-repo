///	@file
///	@brief	OS9 のデータモジュール周りのユーティリティ関数群です
///	@note	This code is only for _OS9000


#pragma once

#ifndef OS9_MODULE_UTILITIES_HPP__INCLUDED
#define OS9_MODULE_UTILITIES_HPP__INCLUDED

//#if defined (_OS9000)

#if defined (_OS9000)
//#	include <module.h>
#include <string.h>

#elif defined (_WIN32)
#	include "os9_module_emulator.hpp"
#endif

///	データモジュールをリンクします
///	@param	module_name	[in]	モジュール名
///	@param	mod_header	[out]	モジュールのヘッダ部分の先頭アドレス
///	@param	mod_exec	[out]	モジュールの実体部分の先頭アドレス
///	@return	成功した場合は SUCCESS, さもなくば OS9 のエラーコード
#if defined (_OS9000)
	inline error_code link_module (const char* module_name, mh_com*& mod_header, void*& mod_exec)
	{
		char* tmp_modname = new char[strlen(module_name)+1];
		strcpy(tmp_modname, module_name);
		u_int16  type_lang=0, attr_rev;
		error_code ec = _os_link(&tmp_modname, &mod_header, &mod_exec, &type_lang, &attr_rev);
		delete []tmp_modname;
		return ec;
	}
#elif defined(_WIN32)
	inline error_code link_module (const char* module_name, mh_com*& mod_header, void*& mod_exec)
	{
		mod_header = os9_module_directory::get_instance().link_module(module_name);
		if ( mod_header != NULL ) {
			mod_exec = reinterpret_cast<void*>(
							reinterpret_cast<char*>(mod_header) + mod_header->m_exec
					);
			return SUCCESS;
		} else {
			return EOS_UNKSVC;
		}
	}
#endif

///	データモジュールをロードします
///	@param	module_name	[in]	モジュール名
///	@param	mod_header	[out]	モジュールのヘッダ部分の先頭アドレス
///	@param	mod_exec	[out]	モジュールの実体部分の先頭アドレス
///	@return	成功した場合は SUCCESS, さもなくば OS9 のエラーコード
#if defined (_OS9000)
	inline error_code load_module (const char* module_name, mh_com*& mod_header, void*& mod_exec)
	{
		static const u_int32	DEFAULT_MEMORY_COLOR = 0x8000;
		char* tmp_modname = new char[strlen(module_name)+1];
		strcpy(tmp_modname, module_name);
		u_int16  type_lang=0, attr_rev;
		error_code ec = _os_load(tmp_modname, &mod_header, &mod_exec, 0x0001, &type_lang, &attr_rev, DEFAULT_MEMORY_COLOR);
		delete []tmp_modname;
		return ec;
	}
#elif defined(_WIN32)
	inline error_code load_module (const char* module_name, mh_com*& mod_header, void*& mod_exec)
	{
		mod_header = os9_module_directory::get_instance().load_module(module_name);
		if ( mod_header != NULL ) {
			mod_exec = reinterpret_cast<void*>(
							reinterpret_cast<char*>(mod_header) + mod_header->m_exec
					);
			return SUCCESS;
		} else {
			return EOS_UNKSVC;
		}
	}
#endif //#if defined (_OS9000)

#endif	//#ifndef OS9_MODULE_UTILITIES_HPP__INCLUDED
