/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 2005
 *		All Rights Reserved
 *-----------------------------------------------------*/
#define _OPT_PROTOS
#include <stdio.h>

#include <FgwGenlib.h>
#include <Fgw/FgwProfile.h>

#define	LEN	1024

int main( int argc, char** argv){
	char	buff[LEN];
	int		ret;

	if ( argc != 5 ){
		puts("getINI <file> <section> <entry> <default string>");
		return	-1;
	}

	if ( (argv[2][0] == 0) || (argv[2][0] == '-') || (argv[2][0] == '.') ){
		// without section
		ret = GetPrivateProfileString( NULL, argv[3], argv[4], buff, LEN, argv[1] );
	}else{
		ret = FgwProfile_getString( argv[2], argv[3], argv[4], buff, LEN, argv[1] );
	}

	if ( ret > 0 ){
		puts( buff );
	}

	return	ret;
}

