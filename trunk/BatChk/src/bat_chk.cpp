//============================================================================
// Name        : bat_chk.cpp
// Author      : 
// Version     :
// Copyright   : Your copyright notice
// Description : Hello World in C++, Ansi-style
//============================================================================

/************************************************************************/
/*																		*/
/*	ﾌｧｲﾙ名	：batchk.c													*/
/*	説 明	：バッテリチェックを実行する。								*/
/*																		*/
/*																		*/
/*													作成者:	松下		*/
/*													作成日:01/03/22		*/
/*													更新日:00/00/00		*/
/*																		*/
/************************************************************************/

#include <sys/types.h>
#include "os9_modes.h"
#include <stdio.h>
//#include "../../../commonLib/Include/portwr_common.h"
#include "../../../commonLib/Include/os9000_dummy.h"
#include "LancRst.h"
#include<stdlib.h>
#include <portwr_common.h>
#include<unistd.h>
//====================================================
// [NSV3 Porting] API for battery and FRAM
//====================================================
#ifdef _LINUX
extern "C" int writeFram( int adrs, int bytes, const char *data );
extern "C" bool isBatteryLow( void );
#endif

#define PDTRA		0xFF800030
#define BATLOWFLG	0xA807E81E
#define REDLED		0x1000
#define BATTERY		0x0002

#define SS_LEDONOFF		0x413

#define POLLINGTIME		2500		/* ticks (means 1ms) */
#define ERRORCOUNT		5
#define RECOVERTIME		1000	/* ticks (1ms) */
#define RECOVERCOUNT	3

#define LEDON	1
#define LEDOFF	2

/* LEDを橙色に点灯する */
error_code RED_LED(u_int16 onoff) {
	error_code 	ec = 0;
	path_id		path;
	ss_pt_prm	pb;
	/*u_int16		pdata;*/

//=================================================================
// [NSV3 Porting] LED control accessed through system call
// 				writing the battery status to the FRAM @ 0xA807E81E
//=================================================================
#ifndef _LINUX
//	ec = _os_open("/po0",S_IREAD|S_IWRITE,&path);
//	if (ec!=0) {
//		return ec;
//	}
#endif
	pb.addr = (u_int32)BATLOWFLG;
	pb.size = (char) 2;
	if (LEDON == onoff) {
		pb.data = 1; /* BATLOW FLAG ON */
	} else {
		pb.data = 0; /* BATLOW FLAG OFF */
	}
//==================================================
// [NSV3 Porting] /* writing to FRAM @ 0xA807E81E*/
//====================================================
#ifndef _LINUX
	//	ec = _os_setstat(path,SS_PORTSET,&pb);
#else
	ec= writeFram(pb.addr,pb.size,(char*)&pb.data);

#endif

#ifndef _LINUX
//	if (ec!=0) {
//		_os_close(path);
//		return ec;
//	}
#endif
// led ctrl

	if (LEDON == onoff) {

#ifndef _LINUX
		//	pb.data = 7; /* magic no.7 is LED RED ON */

#else
		system("led_ctrl 2 1"); 	// [NSV3 Porting]
#endif
	} else {

#ifndef _LINUX
		//pb.data = 6; /* magic no.6 is LED RED OFF */

#else
		system("led_ctrl 1 1");		// [NSV3 Porting]
#endif
	}
#ifndef _LINUX
//	ec = _os_setstat(path,SS_LEDONOFF,&pb);
//	if (ec!=0) {
//		_os_close(path);
//		return ec;
//	}
//	_os_close(path);
#endif
	return 0;
}

#define LOWBATT		1
#define HIGHBATT	0
#define GETERR		0xFFFF

//======================================================================================
// [NSV3 Porting] Function not used in ported code instead replaced with API getBatFLG()
//======================================================================================
#ifndef _LINUX
u_int16 getBatinfo(void) {
	u_int16 	result = 0;
	error_code	ec;
	path_id		path;
	ss_pt_prm	pb;


	ec = _os_open("/po0",S_IREAD|S_IWRITE,&path);
	if (ec!=0) {
		return GETERR;
	}

	pb.addr = (u_int32)PDTRA;
	pb.size = (char) 2;

	ec = _os_getstat(path,GS_PORTGET,&pb);
	if (ec!=0) {
		_os_close(path);
		return GETERR;
	}
	if ((pb.data&BATTERY)!=0) {
		result = LOWBATT;
	} else {
		result = HIGHBATT;
	}
	_os_close(path);
	return (result);
}
#endif

/* バッテリのチェックをする */
void batchk(void) {
	u_int32 ticks = 0;
	signal_code signal;
	u_int16 lowtimes = 0;
	u_int16 result;
	u_int16 batinfo = 0;
	u_int16 batinfo2 = 0;
	u_int32 ticks1,ticks2;
	u_int16 i;
	u_int16 redled =0;

	lowtimes = ERRORCOUNT*2;
	for(;;) {
//====================================================
// [NSV3 Porting] batterycheck call replaced with API
//====================================================
#ifndef _LINUX
		//batinfo = getBatinfo();
#else
		batinfo = isBatteryLow();

#endif
//	printf("batterycheck hit = %d \n",batinfo);
		switch (batinfo) {
		case LOWBATT:
			if (lowtimes == ERRORCOUNT*2) {
				/* 初期値の時 */
				lowtimes = 1;
			} else if (lowtimes >= ERRORCOUNT) {
				/* 電源異常検出が規定回数を超えたとき */
				if (redled == 0) {
					RED_LED(LEDON);
					redled = 1 ;
				}
			} else {
				/* 電源異常検出が規定回数を超えた */
				lowtimes++;
			}
			break;
		case HIGHBATT:
			if (lowtimes >= ERRORCOUNT) {
				/* エラー検知状態から元に戻った状態（電池交換された） */
				/* 初期状態 */
				for(i=0;i<RECOVERCOUNT;i++) {
					ticks2 = RECOVERTIME;
//====================================================
// [NSV3 Porting] _os_sleep replaced with linux system sleep
//====================================================
#ifndef _LINUX
					//_os_sleep(&ticks2,&signal);
#else
					sleep(1); 																		 // [NSV3 Porting]
#endif
//====================================================
// [NSV3 Porting] batterycheck call replaced with API
//====================================================
#ifndef _LINUX
					//batinfo2 = getBatinfo();
#else
					batinfo2 = isBatteryLow();

#endif
																			// [NSV3 Porting]
					if (batinfo2 != HIGHBATT) {
						break;
					}
				}
				if (RECOVERCOUNT==i) {
					/* 規定回数正常なので、電池正常とする */
					lowtimes = 0;
					RED_LED(LEDOFF);
					redled = 0;
				} else {
					/* 規定回数以下戻ったときは、たまたま戻った */
					;
				}
			} else {
				/* 一瞬電圧が下がったが戻ったとき */
				lowtimes = 0;
			}
			break;
		default:
			/* 電池の検出ができなかったとき */
			break;
		}
#ifdef DBG
printf("batinfo: %x lowtimes:%d \n",batinfo,lowtimes);
#endif
		ticks = POLLINGTIME;
//==========================================================
// [NSV3 Porting] _os_sleep replaced with linux system sleep
//==========================================================
#ifndef _LINUX
					//_os_sleep(&ticks2,&signal);
#else
				usleep(2500000);																	 // [NSV3 Porting]
#endif



	}
	return ;
}

int main(void) {
	batchk();
}


#if 0
/************************/
/*		ｲﾝｸﾙｰﾄﾞ定義		*/
/************************/

#include "modes.h"
#include "apthwchk.h"
#include "portwr_common.h"

#include "types.h"
#include "sg_codes.h"
#include "stdio.h"
#include "port7750.h"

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
	printf( "io_read._os_open.error\n" );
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
	printf( "io_read._os_close.error\n" );
	return( -1 );
	}

	if( stat_err != 0 ){
	printf( "io_read._os_getstat.error\n" );
	return( -1 );}

	return( 0 );
}
#endif
