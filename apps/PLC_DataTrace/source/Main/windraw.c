/******************************************************************************
*
* DESCRIPTION:  Window drawing demo. The windowing device must already be
*               created before you run this program.
*
* CREATED ON:   07/30/96
*
* COPYRIGHT:    Copyright 1995 Microware Systems Corporation. All Rights
*               Reserved. Use and/or distribution subject to terms and
*               conditions of applicable Microware license agreement(s).
*
******************************************************************************/
// #include <MAUI/mauidemo.h>
// #include <MAUI/maui.h>
// #include <MAUI/maui_drw.h>

#include <signal.h>
// #include <process.h>
// #include <alarm.h>
#include <signal.h>
#include <time.h>
#include <stdio.h>
#include <stdarg.h>
// #include <events.h>
#ifdef _LINUX
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#endif

#include <gwin.h>
// #include "extfont.h"

#include "apt2api.h"

#include "CommonDataTrace.h"
#ifdef _DRAW_XGA_
#include "DevMonCommon.h"
#endif	/*#ifdef _DRAW_XGA_*/

#ifndef NB_V1 //暫定 ：ビルドが通らない、動かないため
#include <dir.h>		/*[NSV700M]外部ﾓｼﾞｭｰﾙ起動後にCFを差し込むと、RUNに戻るときにﾛｯｸする件に対応*/
#endif

/*#define	PDT_DEBUG_PRINT		1*/	///< エラー情報出力用
#ifdef PDT_DEBUG_PRINT
#define	PDTTRACE	printf
#else
#define	PDTTRACE	noFunc
#endif
/*#define	PDT_EVENT_DEBUG_PRINT		1*/	///< エラー情報出力用
#ifdef PDT_EVENT_DEBUG_PRINT
#define	PDTEVTTRACE	printf
#else
#define	PDTEVTTRACE	noFunc
#endif

/*---------------------------------------------------------------------------
    型の定義
----------------------------------------------------------------------------*/
typedef	unsigned char		BYTE;
typedef	unsigned short		WORD;
typedef	unsigned short		WCHAR;
typedef	unsigned long		DWORD;
typedef	unsigned int		UINT;

typedef	char*				LPCSTR;
typedef	WCHAR*				LPWSTR;

void WinMain(void);
// error_code set_color_pixval(u_int16 color_index, GFX_CM coding_method, GFX_PIXEL *ret_pixval);

/*---------------------------------------------------------------------------
	関数の定義
---------------------------------------------------------------------------*/


#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------
    ﾌﾟﾘﾌﾟﾛｾｯｻ
----------------------------------------------------------------------------*/
// #define _USE_MOUI_API_
// #define _USE_MOUI_FLUSH_
// #define _USE_SET_COLOR_PIXVAL_

/*#define NOUSE_FONT_LIBRARY*/		//ﾌｫﾝﾄ描画関数未使用

/*** ﾃﾞﾊﾞｯｸﾞﾌﾟﾘﾝﾄ用 >> ******************************************************/
/*#define DEBUG_DRAW_PRINT*/
/*#define DEBUG_EVENT_PRINT*/
/*** ﾃﾞﾊﾞｯｸﾞﾌﾟﾘﾝﾄ用 << ******************************************************/

/*** NS15 ﾃﾞﾊﾞｯｸﾞ用 >> ******************************************************/
//#define	TYPE_NS15
/*** NS15 ﾃﾞﾊﾞｯｸﾞ用 << ******************************************************/

/*---------------------------------------------------------------------------
	定数の定義(追加分)
---------------------------------------------------------------------------*/
#define	MBOX_NAME				"Apl_mbx"
#define	MBOX_MAX_CNT			(300)
#define	WINMAIN_NUM_COLORS		(256)

#define	NS_LAUNCH_EVENT			"NS_Launcher"
#define EVENT_ID_SYS_RUN		(101)		/* NS本体起動要求 */
#define	EVENT_ID_SYS_PLCMON		(108)		/* SYSﾗﾀﾞｰﾓﾆﾀ起動要求(日本語) */

#ifdef _DRAW_VGA_
#define	DRAW_H_SIZE				(640)		/*VGA描画時の画面横ｻｲｽﾞ*/
#elif _DRAW_SVGA_
#define	DRAW_H_SIZE				(800)		/*SVGA描画時の画面横ｻｲｽﾞ*/
#else
#define	DRAW_H_SIZE				(1024)		/*XGA描画時の画面横ｻｲｽﾞ*/
#endif	/*#ifdef _DRAW_VGA_*/

#ifdef _LINUX
#define BUFFER_SIZE 1
#define FIFO_NAME "/fr0/NS_Launcher"
#endif
enum {
	RESOLUTION_QVGA = 0,
	RESOLUTION_VGA,
	RESOLUTION_SVGA,
	RESOLUTION_XGA,
	RESOLUTION_MAX
};

/*---------------------------------------------------------------------------
	関数の定義
---------------------------------------------------------------------------*/
// void signal_handler(int sig);
// void my_sleep(u_int32 ticks);
// error_code demo_clear_dmap(GFX_DEV_ID gfxdev, GFX_DMAP *dmap, GFX_PIXEL pixval);
// error_code demo_open_gfx_dev(GFX_DEV_ID *ret_gfxdev);
// error_code demo_create_gfx_shade(GFX_DEV_ID gfxdev, u_int32 shade_id, MEM_SHADE_TYPE *ret_shade_type);
// error_code demo_error(error_code ec, char *fmt, ...);

int LauncherEvent();

/******************************************/
/***	ﾎﾟｯﾌﾟｱｯﾌﾟ画面移動制御用			***/
/******************************************/
// BOOL	getMoveMode(void);
// void	setMoveMode(BOOL bVal);
// void*	getMovePopupObject(void);
// void	setMovePopupObject(void *pVal);
// void	MovePopup(long lX, long lY);

/*---------------------------------------------------------------------------
	変数の定義
---------------------------------------------------------------------------*/
// volatile u_int32	done = 0;		/* done flag */

// DRW_CONTEXT_ID	drwctx;				/* Drawing context */
// BLT_CONTEXT_ID	bctx_off;			/* Blt context src: dmap dst: dmap_offscreen */
// BLT_CONTEXT_ID	bctx_mag;			/* BLT context src: dmap_offscreen dst: dmap */
// GFX_DMAP		*dmap;				/* Visible drawmap */
// GFX_DMAP		*dmap_offscreen;	/* Offscree drawmap */
// GFX_VPORT_ID	vport;				/* Viewport ID */
// GFX_DEV_ID		gfxdev;				/* Graphics device ID */
// GFX_PIXEL		winpix[WINMAIN_NUM_COLORS]; /* Pixel values for default colors */

/*---------------------------------------------------------------------------
	変数の定義(追加分)
---------------------------------------------------------------------------*/
// static	INP_DEV_ID		ginpAppDev = 0;
// static	MSG_MBOX_ID		gmbxAppMailBox = 0;

// static	WORD			gwResolution = RESOLUTION_XGA;

// INP_DEV_ID	getAppDevID()						{return(ginpAppDev);};
// void		setAppDevID(INP_DEV_ID inpVal)		{ginpAppDev = inpVal;};
// MSG_MBOX_ID	getAppMailBoxID()					{return(gmbxAppMailBox);};
// void		setAppMailBoxID(MSG_MBOX_ID mbxVal)	{gmbxAppMailBox = mbxVal;};

// WORD		getSaveResolution()					{return(gwResolution);};
// void		setSaveResolution(WORD wVal)		{gwResolution = wVal;};

// extern int		gnScrSizeX;			// 画面サイズ(幅)
// extern int		gnScrSizeY;			// 画面サイズ(高さ)

// extern GColor	pcData_ID_PALETTE00000[];	//ｶﾗｰﾊﾟﾚｯﾄ（GResource.cより）

// GFX_PALETTE winmain_palette = {
// 	0,							/* Start entry */
// 	WINMAIN_NUM_COLORS,			/* Number of colors */
// 	GFX_COLOR_RGB,				/* Color type */
// 	(GFX_RGB*)winpix			/* Pointer to list of colors */
// };


/*===========================================================================*/

//#define _TLB_DEBUG_			1

/*---------------------------------------------------------------------------
	以下、処理部
---------------------------------------------------------------------------*/
void main(int argc, char *argv[])
{
	error_code			ec;
	short				nrc = 0;

#ifndef NB_V1 //暫定 ：ビルドが通らない、動かないため
	/*todo 4. 2008.01.29 [NSV700M]外部ﾓｼﾞｭｰﾙ起動後にCFを差し込むと、RUNに戻るときにﾛｯｸする件に対応*/
	DIR *p_dir = opendir("/h0");
	if (p_dir == NULL) {
		;	/*nop*/
	}
	else {
		closedir(p_dir);
	}

#ifdef _TLB_DEBUG_
#ifdef _DRAW_SVGA_
	system("mdir -e pdt_svga>/h0/pdt_svga.log");
#endif	/*#ifdef _DRAW_SVGA_*/
#ifdef _DRAW_VGA_
	system("mdir -e pdt_vga>/h0/pdt_vga.log");
#endif	/*#ifdef _DRAW_VGA_*/
#endif
#endif

#ifdef NOUSE_FONT_LIBRARY
	/* nop */
#else	//#ifdef NOUSE_FONT_LIBRARY
	/*ﾌｫﾝﾄ初期化*/
	ext_txt_draw_wcs_init();
#endif	//#ifdef NOUSE_FONT_LIBRARY

#ifdef _DRAW_XGA_
	/*HW情報から画面ｻｲｽﾞ取得*/
	switch (getResolution()) {
	case NS_RESOLUTION_XGA:				/*XGA*/
		/*起動引数ﾁｪｯｸ*/
		if (2 > argc) {
			setInitializeScr(INITSCR_DATATRACE);		/*ﾃﾞｰﾀﾄﾚｰｽ起動*/
		}
		else {
			/*第2引数ﾁｪｯｸ*/
			if (LAUNCH_START_DATATRACE == *argv[1]) {
				setInitializeScr(INITSCR_DATATRACE);	/*ﾃﾞｰﾀﾄﾚｰｽ起動*/
			}
			else {		/*ﾃﾞﾊﾞｲｽﾓﾆﾀ起動の場合、初期画面取得*/
				if ((2 < argc) && (LAUNCH_DEVMON_SCR_SWITCHBOX == *argv[2])) {
					setInitializeScr(INITSCR_DEVMON_SWITCHBOX);		/*ﾃﾞﾊﾞｲｽﾓﾆﾀ：ｽｲｯﾁﾎﾞｯｸｽ*/
				}
				else {
					setInitializeScr(INITSCR_DEVMON_REGISTERED);	/*ﾃﾞﾊﾞｲｽﾓﾆﾀ：登録ﾓﾆﾀ画面*/
				}
			}
		}
		setSaveResolution(RESOLUTION_XGA);
		break;
	case NS_RESOLUTION_VGA:				/*VGA*/
		setSaveResolution(RESOLUTION_VGA);
		setInitializeScr(LAUNCH_START_DATATRACE);		/*ﾃﾞｰﾀﾄﾚｰｽ起動*/
		break;
	case NS_RESOLUTION_SVGA:			/*SVGA*/
	default:
		setSaveResolution(RESOLUTION_SVGA);
		setInitializeScr(LAUNCH_START_DATATRACE);		/*ﾃﾞｰﾀﾄﾚｰｽ起動*/
		break;
	}
	/*各初期化処理実行*/
	if (INITSCR_DATATRACE == getInitializeScr()) {		/*ﾃﾞｰﾀﾄﾚｰｽ用初期処理*/
		/*ｺﾝﾌｨｸﾞﾚｰｼｮﾝ情報初期化*/
		nrc = InitializeDataTraceConfig();
		if (0 == nrc) {
			/*ｸﾞﾗﾌ情報初期化*/
			InitializeDataTraceDraw();
		}
	}
	else {												/*ﾃﾞﾊﾞｲｽﾓﾆﾀ用初期処理*/
		nrc = InitializeDeviceMonitor();
	}
#else	/*#ifdef _DRAW_XGA_*/
	/*ｺﾝﾌｨｸﾞﾚｰｼｮﾝ情報初期化*/
	nrc = InitializeDataTraceConfig();
	if (0 == nrc) {
		/*ｸﾞﾗﾌ情報初期化*/
		InitializeDataTraceDraw();
	}
#endif	/*#ifdef _DRAW_XGA_*/

	/*************************************************************/
	/*ﾒｯｾｰｼﾞﾙｰﾌﾟ　ﾒｲﾝ処理実行　→　初期処理が正常終了した場合のみ*/
	/*************************************************************/
	if (0 == nrc) {
		WinMain();
	}

#ifdef _DRAW_XGA_
	if (INITSCR_DATATRACE == getInitializeScr()) {
		/*ｺﾝﾌｨｸﾞﾚｰｼｮﾝ情報解放*/
		TermDataTraceConfig();
	}
	else {
		/*ﾃﾞﾊﾞｲｽﾓﾆﾀ用終了処理*/
		TermDeviceMonitor();
	}
#else	/*#ifdef _DRAW_XGA_*/
	/*ｺﾝﾌｨｸﾞﾚｰｼｮﾝ情報解放*/
	TermDataTraceConfig();
#endif	/*#ifdef _DRAW_XGA_*/

#ifdef NOUSE_FONT_LIBRARY
	/* nop */
#else	//#ifdef NOUSE_FONT_LIBRARY
	/*ﾌｫﾝﾄ解放*/
	ec = ext_txt_draw_wcs_term();
#endif	//#ifdef NOUSE_FONT_LIBRARY

	/*次にﾗﾝを起動させるため、ﾗﾝﾁｬｰにｲﾍﾞﾝﾄ送信*/
	LauncherEvent();
	/*終了*/
	// exit(SUCCESS);
}



/****************************************************************************/
/*	ﾗﾝﾁｬｰ起動用																*/
/****************************************************************************/
int LauncherEvent()
{
	event_id	ev_id		= 0;				/*イベントID	*/
	error_code	ec			= 0;				/*戻り値		*/
	int32		nEventNo	= EVENT_ID_SYS_RUN;	/*NS_RUN起動	*/
#ifdef _LINUX
	int32 		pipe_fd 	= 0;
	int32 		res 		= 0;
	int32 		bytes_written = 0;
	int32 		nValue 		= 0;
	char 		buffer[BUFFER_SIZE +1]={0};
#endif

#ifndef _LINUX
	ec = _os_ev_link(NS_LAUNCH_EVENT, &ev_id);
	if (ec == SUCCESS) {
		ec = _os_ev_set(ev_id, &nEventNo, 0);
		_os_ev_unlink(ev_id);
		return 0;
	}
	else {
		return -1;
	}
#else
	/* Send event code for the selected feature to NS_Launch through fifo*/
	buffer[0] = (char)EVENT_ID_SYS_RUN;
	printf("\n In PDT_VGA, event number being passed = %d", nEventNo);
	pipe_fd = open(FIFO_NAME, O_WRONLY|O_NONBLOCK);
	if(-1 != pipe_fd)
	{
		while(bytes_written < 1)
		{
			res = write(pipe_fd, buffer, BUFFER_SIZE);
			if(res == -1){
				printf("\n In PDT_VGA, Unable to write in pipe %d in process %d", res, getpid());
			}
			bytes_written+=res;
		}
	} else {
		printf("\n In PDT_VGA, error opening pipe in process %d \n", getpid());
		return -1; //exit(EXIT_FAILURE);
	}
	nValue = (int32)buffer[0];
	(void) close(pipe_fd);
#endif
}

