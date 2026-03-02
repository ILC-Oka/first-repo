//============================================================================
// Name        : sdmd.cpp
// Author      : 
// Version     :
// Copyright   : Your copyright notice
// Description : Hello World in C++, Ansi-style
//============================================================================

/****************************************************************************/
/*				(C) Copyright OMRON Corporation. 2003						*/
/*					All Rights Reserved										*/
/****************************************************************************/
/* FTP機能を使って画面転送する際の転送開始・終了表示を行うｺﾏﾝﾄﾞ用ﾃﾞｰﾓﾝ      */
/**
 * @file sdmd.c
 * NS本体の画面表示を転送準備中または転送完了表示に切り替える。
*/
/****************************************************************************/
/*ﾊﾞｰｼﾞｮﾝ* 符号 *  変更日  *       変更内容                       *  変更者 */
/****************************************************************************/
/* Vx.xx * <xx> * 03/10/07 * 新規作成                             * HMI石原 */
/****************************************************************************/
/****************************************/
/*	include 定義						*/
/****************************************/
#include "../../commonLib/Include/utl_win.h"
#include "../../commonLib/Include/os9000_dummy.h"
#include "../../commonLib/Include/maui_dummy.h"
#include <finsgw.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <FgwShmem.h>
#include <EvtMem.h>
#include <FgwGenlib.h>

#ifndef _LINUX
// #include <modes.h>
// #include <process.h>
// #include <types.h>
#endif

#include <signal.h>
#include <errno.h>

#ifdef _LINUX
 #include <sys/types.h>
 #include <fcntl.h>           /* Definition of AT_* constants */
 #include <sys/stat.h>
 #include <unistd.h>
#endif
/****************************************/
/*	define 定義							*/
/****************************************/
//modes.h
#ifdef _LINUX
#define FAM_READ	 0x0001		/* read mode */
#define FAM_WRITE	 0x0002		/* write mode */
#define FAM_EXEC	 0x0004		/* execute mode (search execution directory) */
#define FAM_BLKMODE  0x0080		/* block mode */
#define FAM_NOCREATE 0x0400		/* don't recreate existing file mode */
#define FAM_APPEND	 0x1000		/* append mode */
#define FAM_SIZE	 0x2000		/* initial size specified mode */
#define FAM_NONSHARE 0x4000		/* non-sharable mode */
#define FAM_DIR		 0x8000		/* directory mode */
typedef int                 BOOL;
typedef int error_code;
typedef unsigned short u_int16;
#define SUCCESS 	0
#define ERROR		(-1)
#endif

#define G_MODE					2003			/* sendmodeからのｼｸﾞﾅﾙｺｰﾄﾞ	*/

#define RUNMODE_IDLE			0				/* 運転中					*/
#define RUNMODE_DOWNLOADING		1				/* ダウンロード処理中 		*/
#define RUNMODE_UPLOADING		2				/* アップロード処理中 		*/
#define RUNMODE_PREPARE			3				/* 準備中 					*/
#define RUNMODE_LOADING_END		4				/* 転送完了 				*/
#define RUNMODE_RESET			5				/* 再起動 					*/

#define EVENTMEM_OFFSET_STATUS		   0		/* 運転／転送		 (WORD) */
#define EVENTMEM_OFFSET_LOADPERCENT	  17		/* 転送状況（％）	 (WORD) */
#define EVENTMEM_OFFSET_BMPCFLASH	1900		/* 画像ﾃﾞｰﾀｷｬｯｼｭ消去 (WORD) */

#define EVENTMEM_NAME			 "$TR"

/****************************************/
/*	ﾌﾟﾛﾄﾀｲﾌﾟ宣言						*/
/****************************************/

BOOL  AptEventRunModeSave(WORD);
BOOL  AptEventLoadPercentSave(INT);
BOOL  AptEventSRAMClear();
BOOL  AptEventBMPCacheFlash();

/****************************************/
/*	外部変数定義						*/
/****************************************/

HANDLE	hEventMem;

short dataready;

//========================================
//[NSV3 Porting] Planio #633
//Added for Internal Memory handling in BigEndian format
//========================================
#ifdef _LINUX
#define SWAPWORD(a) ((a>>8)&0xff)|((a<<8)&0xff00) // [NSV3 Porting]
#endif/*_LINUX*/

/****************************************************************************/
/* 関数名		: void sighand ( int signal )								*/
/* 機能			: ｼｸﾞﾅﾙｺｰﾄﾞを確認してﾊﾟｲﾌﾟにﾃﾞｰﾀが整ったかどうかを判定		*/
/* 引数			: signal :ｼｸﾞﾅﾙｺｰﾄﾞ											*/
/* 戻り値		: dataready : 1:ﾊﾟｲﾌﾟにﾃﾞｰﾀ準備完了							*/
/****************************************************************************/
/*ﾊﾞｰｼﾞｮﾝ* 符号 *  変更日  *       変更内容                       *  変更者 */
/****************************************************************************/
/* Vx.xx * <xx> * 03/10/07 * 新規作成                             * HMI石原 */
/****************************************************************************/

void sighand(int signal)
{
	switch (signal)
	{
		case G_MODE:
			dataready = 1;
			break;
		default:
			dataready = 0;
			puts("unkown signal received\n");
			break;
	}
	//_os_rte(); //TBD:[NSV3 Porting]
}

/****************************************************************************/
/* 関数名		: void main (  )											*/
/* 機能			: ﾊﾟｲﾌﾟの準備、ｼｸﾞﾅﾙの設定、ﾊﾟｲﾌﾟからﾃﾞｰﾀの読み込みと$TR	*/
/*				: への値の書き込み。ﾊﾟｲﾌﾟへのﾃﾞｰﾀ書き込みはsendmodeｺﾏﾝﾄﾞ	*/
/*				: で行うこと。												*/
/* 引数			: なし														*/
/*				: ﾊﾟｲﾌﾟへはﾊﾞｲﾄ単位でﾃﾞｰﾀを送ること。1byte目がﾓｰﾄﾞ。2byte目	*/
/*				: がﾊﾟｰｾﾝﾄﾃﾞｰﾀ。											*/
/* 戻り値		: なし														*/
/****************************************************************************/
/*ﾊﾞｰｼﾞｮﾝ* 符号 *  変更日  *       変更内容                       *  変更者 */
/****************************************************************************/
/* Vx.xx * <xx> * 03/10/07 * 新規作成                             * HMI石原 */
/****************************************************************************/

int  main()
{
    error_code ec;
	int ret_dt;
	int path;
	int fig;
	int		prm_mod = 0;
	int		prm_per = 0;
	char buf_A[1];
	char buf_B[1];
	int max_fd = 0;
	int pipe_fd ;
	/* ﾊﾟｲﾌﾟの準備(ﾊﾟｰﾐｯｼｮﾝをpublic R/Wに設定すること) */
#ifndef _LINUX
	if(( ec = _os_create("/tmp/sdmode",FAM_READ|FAM_WRITE, &path, S_IOWRITE|S_IOREAD)) != 0)
#else
	if (access("/fr0/sdmode",F_OK))
	{
	if( (ec = mkfifo("/fr0/sdmode",0777) )!= SUCCESS)//[NSV3 Porting]
#endif
	{
		fprintf(stderr, "can't open pipe: error %d\n",ec);
		exit(1);
	}
	}
	/* ｼｸﾞﾅﾙﾊﾝﾄﾞﾗの登録 */
	//intercept(sighand);

	/* ｼｸﾞﾅﾙ待ちと$TRへの書き込み */
	for (;;)
	{
		//_os_sigmask(1);//incrremented signal//tmp
		//_os_ss_sendsig(path, G_MODE);
		dataready = 1;
		sleep(0);			/* ｼｸﾞﾅﾙ待ち */
		pipe_fd = open("/fr0/sdmode" ,O_RDONLY );
		 if(pipe_fd == -1 )
		 {
			 printf("pipe open failed \n");
			 exit(1);
		 }
		puts("Signal!\n");
		if (dataready == 1) {
			dataready = 0;
			fig = 1;
			/* ﾓｰﾄﾞﾃﾞｰﾀをﾊﾟｲﾌﾟより読み出し */

#ifndef _LINUX
			ec=_os_read(path,buf_A,&fig);
			if (ec != EOS_EOF)
#else
//:[NSV3 Porting]
			ec = read(pipe_fd , buf_A , fig);
			if(ec == -1)
			{
				printf("error reading pipe\n");
				return (error_code)ERROR;
			}
			else
#endif
			{
				printf("data1=%d\n",buf_A[0]);
				prm_mod = buf_A[0];
			}
			/* ﾊﾟｰｾﾝﾄﾃﾞｰﾀをﾊﾟｲﾌﾟより読み出し */
#ifndef _LINUX
			ec=_os_read(path,buf_B,&fig);
			if (ec != EOS_EOF)
#else
			//:[NSV3 Porting]
			ec=read(pipe_fd , buf_B , fig);
			if(ec == -1)
			{
				printf("error reading pipe for data2\n");
				return (error_code)ERROR;
			}
			else
#endif
			{
				printf("data2=%d\n",buf_B[0]);
				prm_per = buf_B[0];
			}
			close(pipe_fd);
			hEventMem = Em_openMemory((LPSTR)EVENTMEM_NAME, NULL);
			switch (prm_mod) {
				case 0:			/* 転送準備中画面表示 */
					ret_dt = AptEventRunModeSave(RUNMODE_PREPARE);
					break;
				case 1:			/* 転送完了画面表示 */
					ret_dt = AptEventRunModeSave(RUNMODE_LOADING_END);
					break;
				case 2:			/* 転送中(download)画面表示 */
					ret_dt = AptEventRunModeSave(RUNMODE_DOWNLOADING);
					ret_dt |= AptEventLoadPercentSave(prm_per);
					break;
				case 3:			/* 転送中(upload)画面表示 */
					ret_dt = AptEventRunModeSave(RUNMODE_UPLOADING);
					ret_dt |= AptEventLoadPercentSave(prm_per);
					break;
				case 8:			/* SRAM履歴消去 */
					ret_dt = AptEventSRAMClear();
					break;
				case 9:			/* 画像ﾃﾞｰﾀｷｬｯｼｭ消去 */
					ret_dt = AptEventBMPCacheFlash();
					break;
			}
		}

	}
}

/*-------------------------------------------------------*/
/*	@@@															*/
/*	関数名		：	BOOL  AptEventRunModeSave(WORD	wMode)		*/
/*	機能		：	イベントメモリに運転状況（転送中か）を書込む*/
/*	引数		：	wMode  状況	   0:運転中	 1:転送処理中		*/
/*	戻り値		：	書込み結果(TRUE, FALSE)						*/
/*	解説		：												*/
/** AptEventRunModeSave()の詳細説明です。 \n					*/
/* ・ｲﾍﾞﾝﾄﾒﾓﾘに運転状況を書き込む。\n							*/
/* @param WORD	wMode \n									*/
/*		I: 書込ﾃﾞｰﾀ \n										*/
/* @return BOOL \n											*/
/*		FALSE:異常終了、TRUE:正常終了 \n					*/
/* 																*/
/*-------------------------------------------------------*/

BOOL  AptEventRunModeSave(WORD	wMode)
{
	EM_ADDRESS	stAddr;
	BOOL		bResult;
	/* NS Ver3 DTA */

	/* イベントメモリに運転状況を書込む */
	bResult	 = FALSE;
	if(hEventMem != NULL) {
		stAddr.byTypeOfFactor	 = EM_WORD_TYPE;
		stAddr.byLocateOnWord	 = 0;
		stAddr.dwWordOffset		 = EVENTMEM_OFFSET_STATUS;
		stAddr.dwNumberOfFactors = 1;

//====================================================
//[NSV3 Porting] Planio #633
//Applied swap to Input buffer for handle the internal memory as BigEndian
//Wherever Em_readMemory() function is called, after read data to buffer the swap is applied
//and at the location where Em_writeMemory() function is called, applied swap to input buffer in-order to 
//store the value in Internal memory as BigEndian since buffer data given to this function
//is in Little Endian format(Since Platform is Linux Little Endian)
//====================================================	
#ifndef _LINUX
		bResult = Em_writeMemory(hEventMem, &stAddr, (PVOID)&wMode, sizeof(wMode));
#else
		WORD wMode_tmp = SWAPWORD(wMode);		
		bResult = Em_writeMemory(hEventMem, &stAddr, (PVOID)&wMode_tmp, sizeof(wMode));
#endif
	}
//===============================================================================================
//[NSV3 Porting] writing $TR0 value in /fr0/.wMode file, so sendmode command can read $TR0 value
//===============================================================================================
#ifdef _LINUX
	if(bResult){
		FILE *fptr=fopen("/fr0/.wMode","w");
		fprintf(fptr,"%d",wMode);
		fclose(fptr);
	}
#endif
	/* NS Ver3 DTA */
	return(bResult);
}

/*-------------------------------------------------------*/
/*	@@@														*/
/*	関数名		：	BOOL  AptEventLoadPercentSave(INT percent)	*/
/*	機能		：	イベントメモリにローデイング状況（％）を書込む	*/
/*	引数		：	percent	 処理済みパーセント					*/
/*	戻り値		：	書込み結果(TRUE, FALSE)						*/
/*	解説		：												*/
/*-------------------------------------------------------*/

BOOL  AptEventLoadPercentSave(INT percent)
{
	EM_ADDRESS	stAddr;
	WORD		wPercent;
	BOOL		bResult;

	/* イベントメモリにローディング状況（％）を書込む */

	wPercent = (WORD)percent;
	bResult	 = FALSE;


	if(hEventMem != NULL) {
		stAddr.byTypeOfFactor	 = EM_WORD_TYPE;
		stAddr.byLocateOnWord	 = 0;
		stAddr.dwWordOffset		 = EVENTMEM_OFFSET_LOADPERCENT;
		stAddr.dwNumberOfFactors = 1;

//====================================================
//[NSV3 Porting] Planio #633
//Applied swap to Input buffer for handle the internal memory as BigEndian
//Wherever Em_readMemory() function is called, after read data to buffer the swap is applied
//and at the location where Em_writeMemory() function is called, applied swap to input buffer in-order to 
//store the value in Internal memory as BigEndian since buffer data given to this function
//is in Little Endian format(Since Platform is Linux Little Endian)
//====================================================	
#ifdef NB_V1
		bResult = Em_writeMemory(hEventMem, &stAddr, (PVOID)&wPercent, sizeof(wPercent));
#else
		WORD wPercent_tmp  = SWAPWORD(wPercent);
		bResult = Em_writeMemory(hEventMem, &stAddr, (PVOID)&wPercent_tmp, sizeof(wPercent));
#endif
	}

	return(bResult);
}

/*-------------------------------------------------------*/
/*	@@@															*/
/*	関数名		：	BOOL  AptEventSRAMClear()	*/
/*	機能		：	SRAM上の履歴データを直接消去する。*/
/*	引数		：	なし										*/
/*	戻り値		：	書込み結果(TRUE, FALSE)						*/
/*	解説		：												*/
/*-------------------------------------------------------		*/
/* NS Ver4 */
#define	START_SRAM_ADD		0x08000000
#define	AREA_L_START		0x08000000
#define	AREA_L_END			0x080737FF
#define	AREA_HBSAP_START	0x08073C00
#define	AREA_HBSAP_END		0x08073FFF
#define	AREA_HWSAP_START	0x08078000
#define	AREA_HWSAP_END		0x0807BFFF
#define	SRAM_AREA_SIZE		0x00080000
BOOL  AptEventSRAMClear()
{
	BOOL		bResult=FALSE;
	//u_int16*	addr=(u_int16 *)START_SRAM_ADD;
	error_code	ec=0;

	//ec = _os_permit(addr,SRAM_AREA_SIZE,0x0003,getpid());//use ram api
	if( ec == 0 ){
		memset((char *)AREA_L_START,0,AREA_L_END-AREA_L_START+1);				/* $L初期化 */
		memset((char *)AREA_HBSAP_START,0,AREA_HBSAP_END-AREA_HBSAP_START+1);	/* $HB SAP領域初期化 */
		memset((char *)AREA_HWSAP_START,0,AREA_HWSAP_END-AREA_HWSAP_START+1);	/* $HW SAP領域初期化 */
		bResult=TRUE;
	}
	return(bResult);
}

/*-------------------------------------------------------*/
/*	@@@															*/
/*	関数名		：	BOOL  AptEventBMPCacheFlash()	*/
/*	機能		：	イベントメモリに画像データキャッシュの消去要求を書込む*/
/*	引数		：	なし										*/
/*	戻り値		：	書込み結果(TRUE, FALSE)						*/
/*	解説		：												*/
/*-------------------------------------------------------		*/

BOOL  AptEventBMPCacheFlash()
{
	EM_ADDRESS	stAddr;
	WORD		wCFlash;
	BOOL		bResult;

	wCFlash = (WORD)0x0001;
	bResult	 = FALSE;

	if(hEventMem != NULL) {
		stAddr.byTypeOfFactor	 = EM_WORD_TYPE;
		stAddr.byLocateOnWord	 = 0;
		stAddr.dwWordOffset		 = EVENTMEM_OFFSET_BMPCFLASH;
		stAddr.dwNumberOfFactors = 1;

//====================================================
//[NSV3 Porting] Planio #633
//Applied swap to Input buffer for handle the internal memory as BigEndian
//Wherever Em_readMemory() function is called, after read data to buffer the swap is applied
//and at the location where Em_writeMemory() function is called, applied swap to input buffer in-order to 
//store the value in Internal memory as BigEndian since buffer data given to this function
//is in Little Endian format(Since Platform is Linux Little Endian)
//====================================================	
#ifndef _LINUX
		bResult = Em_writeMemory(hEventMem, &stAddr, (PVOID)&wCFlash, sizeof(wCFlash));
#else
		WORD wCFlash_tmp = SWAPWORD(wCFlash);
		bResult = Em_writeMemory(hEventMem, &stAddr, (PVOID)&wCFlash_tmp, sizeof(wCFlash));
#endif
	}

	return(bResult);
}

