/*
 * os9000_dummy.cpp
 *
 *  Created on: 04-Sep-2018
 *      Author: ashish
 */
#if 0
#include "Extfontcommon.h"

error_code _os_link(
					char **mod_name,
					mh_com **mod_head,
					void **mod_exec,
					u_int16 */*type_lang*/,
					u_int16 */*attr_rev*/)
{
	return ;
}

error_code _os_load(
					char *mod_name,
					mh_com **mod_head,
					void **mod_exec,
					u_int32 mode,
					u_int16 *type_lang,
					u_int16 *attr_rev,
					u_int32 color)
{
	printf("\n�֐�;_os_load \n");
	return SUCCESS;
}
#endif
