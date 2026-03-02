/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */
#ifdef __USAGE
%C	

%C is replacer of key value on INI file.
#endif

#include <stdlib.h>
#include <stdio.h>
#include <Fgw/FgwProfile.h>

int	main(int argc, char* argv[])
{
	if ( argc != 5 ){
		printf("Usage: %s IniFile Section Key SetString\n", argv[0] );
		return	0;
	}

	FgwProfile_setString( argv[2], argv[3], argv[4], argv[1] );
		
	return	0;
}

