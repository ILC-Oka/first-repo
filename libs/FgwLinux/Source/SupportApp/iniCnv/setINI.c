/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 2005
 *		All Rights Reserved
 *-----------------------------------------------------*/
#define _OPT_PROTOS
#include <stdio.h>

#include <FgwGenlib.h>
#include <Fgw/FgwProfile.h>

int main( int argc, char** argv){
	if ( argc != 5 ){
		puts("setINI <file> <section> <entry> <set String>");
		return -1;
	}

	return	FgwProfile_setString( argv[2], argv[3], argv[4], argv[1] );
}

