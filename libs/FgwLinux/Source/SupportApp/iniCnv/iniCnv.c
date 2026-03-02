/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rights Reserved
 */
#ifdef __USAGE
%C	

%C is the format converter from FgwAPT.ini for NS-V2 to FinsGateway.ini for NS-V3.
#endif

#include <stdlib.h>
#include <stdio.h>
#include <Fgw/FgwProfile.h>

// 改行コードを除去する。
// 元の文字列をそのまま編集。
// 元の文字数よりは増えないため、領域サイズチェックは行わない。
void removeCR( char* ptr )
{
	char*	dst = ptr;

	if ( ptr == NULL )
		return;

	while( *ptr ){
		if ( (*ptr != 0x0D) && (*ptr != 0x0A) ){
			*dst++ = *ptr;
		}

		ptr++;
	}

	*dst = 0;
}


void simple_copy( char* sct, char* key, char* src, char* dst)
{
	char	strbuf[2048];

	FgwProfile_getString( sct, key, "", strbuf, sizeof(strbuf), src );

	// Windowsから届いたINIファイルの場合、行末にCRコードが付いているので除去
	removeCR( strbuf );

	FgwProfile_setString( sct, key, strbuf, dst );

	printf("[%s]%s=%s\n", sct, key, strbuf );
}

#define		cFGWPROFILE_SERVICES_SCT	"Services"
#define		cFGWPROFILE_SERVICES_KEY	"Services"

#define		cFGWPROFILE_ROUTE_SCT		"RouteTable"
#define		cFGWPROFILE_ROUTE_RELAY_KEY	"RelayNetworks"
#define		cFGWPROFILE_ROUTE_LOCAL_KEY	"LocalNetworks"

int	main(int argc, char* argv[])
{
	if ( argc != 3 ){
		printf("Usage: %s <FgwAPT.ini path for NS-V2> <FinsGateway.ini path for NS-V3>\n", argv[0] );
		return	0;
	}

	printf("src: %s\n", argv[1] );
	printf("dst: %s\n", argv[2] );

	// Services: the names of NSP units
	simple_copy( cFGWPROFILE_SERVICES_SCT, cFGWPROFILE_SERVICES_KEY, argv[1], argv[2] );

	// 	RouteTable: RelayNetworks
	simple_copy( cFGWPROFILE_ROUTE_SCT, cFGWPROFILE_ROUTE_RELAY_KEY, argv[1], argv[2] );

	// 	RouteTable: LocalNetworks
	simple_copy( cFGWPROFILE_ROUTE_SCT, cFGWPROFILE_ROUTE_LOCAL_KEY, argv[1], argv[2] );
		
	return	0;
}

