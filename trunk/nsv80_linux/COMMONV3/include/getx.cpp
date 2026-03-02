/*
 * getx.c
 *
 * Routines to return values based on byte streams...
 *
 */

#include "nsbs.h"
#include "os9000_dummy.h"
#include "maui_dummy.h"
//#include <MAUI/maui.h>
//#include <types.h>

#include "BmpOs9.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


u_int8	get8( char **ptr )
{
	u_int8	retval;

	retval = **ptr;

	(*ptr)++;

	return retval;
}

u_int16	get16( char **ptr )
{
	u_int16	retval;

	retval = get8( ptr ) << 8;

	retval = retval | get8( ptr );

	return retval;
}

u_int32	get32( char **ptr )
{
	u_int32	retval;

	retval = get16( ptr ) << 16;

	retval = retval | get16( ptr );

	return retval;
}
