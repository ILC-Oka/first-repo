/************************************************************************/
/*																		*/
/*	ﾌｧｲﾙ名	：io_read.c													*/
/*	説 明	：各種ﾎﾟｰﾄからﾃﾞｰﾀをreadします。							*/
/*																		*/
/*																		*/
/*													作成者:				*/
/*													作成日:00/00/00		*/
/*													更新日:00/00/00		*/
/*																		*/
/************************************************************************/

/************************/
/*		ｲﾝｸﾙｰﾄﾞ定義		*/
/************************/
#if 0
#include <modes.h>
/*#include "apthwchk.h"*/
#include "portwr_common.h"

#include <types.h>
#include <sg_codes.h>
#include <stdio.h>
#include <port7750.h>

/************************************************/
/*	関数名	:	io_read							*/
/*	機能	:	各ﾎﾟｰﾄからﾃﾞｰﾀを読み込む		*/
/*	引き数	:	addr:各ﾎﾟｰﾄのｱﾄﾞﾚｽ				*/
/*				stsz:読み込みｻｲｽﾞ				*/
/*	戻り値	:	-1/0=異常終了/正常終了			*/
/************************************************/

error_code io_read( void *addr, u_int32 *data, u_int32 stsz )
{
	int			err;
	int			stat_err;
	char		name[ 5 ];
	u_int32		mode;
	u_int32		code;
	path_id		path;	/*	u_int32	*/

	ss_pt_prm	gs_port;

	/*	ﾃﾞﾊﾞｲｽ名			*/
	strcpy( name, "/po0" );
	/*	ｱｸｾｽﾓｰﾄﾞ			*/
	mode = S_IREAD | S_IWRITE;

	/*	I/Oﾎﾟｰﾄ出力のｵｰﾌﾟﾝ	*/
	err = _os_open( name, mode, &path );
	if( err != 0 ){
#ifdef DBG
	printf( "io_read._os_open.error\n" );
#endif
	return( -1 );
	}

	/*	SetStat				*/
	code = GS_PORTGET;

	/*	読み出しｱﾄﾞﾚｽ		*/
	gs_port.addr = ( u_int32 )addr;
	/*	読み出しﾊﾞｲﾄ数		*/
	gs_port.size = stsz;

	/*	_os_getstat関数	ﾃﾞｰﾀのread	*/
	stat_err = _os_getstat( path, code, &gs_port );

	/*	ﾃﾞｰﾀ	*/
	*data = gs_port.data;

	/*	I/Oﾎﾟｰﾄ出力のｸﾛｰｽﾞ	*/
	err = _os_close( path );
	if( err != 0 ){
#ifdef DBG
	printf( "io_read._os_close.error\n" );
#endif
	return( -1 );
	}

	if( stat_err != 0 ){
#ifdef DBG
	printf( "io_read._os_getstat.error\n" );
#endif
	return( -1 );}

	return( 0 );
}
#endif
