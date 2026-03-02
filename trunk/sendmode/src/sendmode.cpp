//============================================================================
// Name        : sendmode.cpp
// Author      : 
// Version     :
// Copyright   : Your copyright notice
// Description : Hello World in C++, Ansi-style
//============================================================================

/****************************************************************************/
/*				(C) Copyright OMRON Corporation. 2003						*/
/*					All Rights Reserved										*/
/****************************************************************************/
/* FTP機能を使って画面転送する際の転送開始・終了表示を行うｺﾏﾝﾄﾞ。			*/
/**
 * @file sendmode.cpp
 * NS本体の画面表示を転送準備中または転送完了表示に切り替える。
*/
/****************************************************************************/
/*ﾊﾞｰｼﾞｮﾝ* 符号 *  変更日  *       変更内容                       *  変更者 */
/****************************************************************************/
/* Vx.xx * <xx> * 03/07/29 * 新規作成                             * HMI石原 */
/****************************************************************************/
/****************************************/
/*	include 定義						*/
/****************************************/
//#include <finsgw.h>
#include <stdio.h>
#include "../../commonLib/Include/utl_win.h"
#include "../../commonLib/Include/os9000_dummy.h"
#include "../../commonLib/Include/maui_dummy.h"
//#include <modes.h>
//#include <types.h>
//#include <EvtMem.h>
#include <Fgw/EvtMem.h>
#include <string.h>
#include<fcntl.h>
//#include "os9000_dummy.h"
typedef int INT;
typedef int *PINT;
typedef void* LPVOID;//build
typedef void* PVOID;//build
typedef unsigned char BYTE;
//typedef BYTE* PBOOLEAN;//build
//typedef char* LPCTSTR;
/****************************************/
/*	define 定義							*/
/****************************************/

#define	SENDMODE_SUCCESS		(0)
#define	SENDMODE_FAIL			(1)

#define EVENTMEM_NAME			 "$TR"
#define EVENTMEM_OFFSET_STATUS		   0		/* 運転／転送		 (WORD) */
typedef int error_code;
//#include <error.h>
static	error_code	getTR0Value(unsigned short* pMode);
/****************************************************************************/
/**
 * sendmode(転送ﾓｰﾄﾞ画面表示切り替え)\n //sendmode (transfer mode screen display switching) \ n
 *     ﾊﾟﾗﾒｰﾀで指定した画面にNS本体表示を切り替える。//Switch the NS main unit display to the screen specified by the parameter.
 *          usage: sendmode [<表示画面番号>] \n //usage: sendmode [<display screen number>]
 *               <表示画面番号> \n				//<Display screen number>
 *                 0 : 「転送準備中」画面切り替え \n\\ "Preparing for transfer" screen switching
 *                 1 : 「転送完了」画面切り替え \n \\Transfer completed" screen switch
 *                 2 : 「転送中(ﾂｰﾙ→NS本体)」画面切り替え \n \\ Switching “Transferring (Tool → NS)” screen
 *                 3 : 「転送中(NS本体→ﾂｰﾙ)」画面切り替え \n \\"Transferring (NS → Tool)" screen switching
 *                 7 :  表示中画面取得 \n \\Get Displayed Screen
 *                 8 :  SRAM履歴クリア \n \\Clear SRAM history
 *                 9 :  画像ｷｬｯｼｭｴﾘｱ消去 \n \\Delete image cache
 *                 4-6,10以上 : usageを表示(画面切り替えは行わない) \n \\Above: Display usage (no screen switching)
 *               ﾊﾟﾗﾒｰﾀ項を省略した場合、usageを表示(画面切り替えは行わない)\n \\When parameter item is omitted, usage is displayed (screen switching is not performed)
 *               <転送進捗率> \n \\<Transfer progress rate>
 *                 0-100 : 転送中画面の進捗ﾊﾞｰを指定した(%)分表示 \n \\Display the progress bar of the screen during transfer for the specified (%)
 *                        <表示画面番号>で2または3が指定された場合のみ有効 \n \\Valid only when 2 or 3 is specified in <Display screen number>
 *                 0未満は0、101以上は100に補正 \n \\Corrected to 0 if less than 0, 100 to more than 101
 *               ﾊﾟﾗﾒｰﾀ項を省略した場合、進捗率は0%を指定した場合と同様 \n \\When the parameter item is omitted, the progress rate is the same as when 0% is specified
 * @return ｺﾏﾝﾄﾞ実行結果 \n \\Command execution result
 *        下記の文字列が表示される。 \n \\The following string is displayed.
 *        ・ﾊﾟﾗﾒｰﾀ=0-3/8-9の場合 \n \\・ When parameters = 0-3 / 8-9
 *          SENDMODE(0)     // ｺﾏﾝﾄﾞ正常終了 \n \\Command completed successfully
 *          SENDMODE(1)     // ｺﾏﾝﾄﾞ異常終了 \n \\Command abnormal termination
 *        ・ﾊﾟﾗﾒｰﾀ=7の場合 \n	\\ ・ When parameter = 7
 *          SENDMODE(1)     // ｺﾏﾝﾄﾞ異常終了 \n \\Command abnormal termination
 *          CURRENTMODE(%d) // ｺﾏﾝﾄﾞ正常終了 %dは現在の$TR0の値（0以外の場合は転送中ということ） \n \\Command completed normally% d is the current value of $ TR0 (other than 0 means that data is being transferred)
 *							// CURRENTMODEの前に必ずFINSGWの情報が1行表示されるので、注意。 \n \\Note that one line of FINSGW information is always displayed before
 *        ・ﾊﾟﾗﾒｰﾀ=なし/4-6,10以上の場合 \n \\ \\・ Parameter = None / 4-6, 10 or more
 *          ｺﾏﾝﾄﾞusage文字列の表示 \\ Display command usage string
*/
/****************************************************************************/
/*ﾊﾞｰｼﾞｮﾝ* 符号 *  変更日  *       変更内容                       *  変更者 */
/****************************************************************************/
/* Vx.xx * <xx> * 03/10/07 * 新規作成                             * HMI石原 */
/****************************************************************************/
# define O_APPEND	  02000
#define O_WRONLY	     01
int main(int argc, char **argv)
{
    error_code ec = SENDMODE_SUCCESS;
	int path;
	int fig = 1;	/* pipeにデータを1つ書き込む。 */
	int pipe_fd;
	WORD wMode;
	unsigned char prm_buf[2]={0};

	/* ｵﾌﾟｼｮﾝ数=1または2以外はusage表示 */
	if ((argc != 2)&&(argc != 3)) {
		ec = SENDMODE_FAIL;
		/* 第一ｵﾌﾟｼｮﾝが0-3/7-9以外はusage表示 */
	}else if ((strlen(argv[1]) != 1) || (*argv[1] < '0') || ((*argv[1] > '3')&&(*argv[1] < '7'))) {
		ec = SENDMODE_FAIL;
		/* 第一ｵﾌﾟｼｮﾝが1または2または3のときは第二ｵﾌﾟｼｮﾝを読み込む(範囲0-100) */
	}else if ((*argv[1] == '1') || (*argv[1] == '2') || (*argv[1] == '3')) {
			fig = 2;	/* pipeにデータを2つ書き込む */
			if (argc == 3) {	/* パラメータが3つあるか確認する。無い場合はdefault値として0をセットする。 */
				prm_buf[1] = (char)atoi(argv[2]);
				if (prm_buf[1] < 0) {
					prm_buf[1] = 0;
				}else if (prm_buf[1] > 100) {
					prm_buf[1] = 100;
				}
			}else{
				prm_buf[1] = 0;
			}
	}
	/* usage表示&終了 */
	if (ec == SENDMODE_FAIL) {
		printf ("usage: sendmode [<SCREEN No/Option>] [<percent>]\n");
		printf ("     <SCREEN No  0:Connection Complete\n");
		printf ("      /Option>   1:Transmission Complete\n");
		printf ("                 2:Transmitting Download\n");
		printf ("                 3:Transmitting Upload\n");
		printf ("                 9:BMP/JPG data cache area init.\n");
		printf ("     <percent> 0-100:Download or Upload percent\n");
		return SENDMODE_FAIL;
	}
	prm_buf[0] = (char)atoi(argv[1]);
	switch(prm_buf[0])
	{
	case 7:
		/* $TR0を読み出して、転送中かどうかを確認。 */
		if( (ec = getTR0Value(&wMode)) == SENDMODE_FAIL)
			{	/* 読出しに失敗した場合はエラーを返す。 */
				ec = SENDMODE_FAIL;
			}
		else
			{
				/*printf("CURRENTMODE(%d)\n",wMode);*/
				ec = SENDMODE_SUCCESS;
			}
		break;
	default:
	{
		/* ﾊﾟｲﾌﾟにﾊﾟﾗﾒｰﾀを書き込み */
//=====================================================================
//[NSV3 Porting] O_WRONLY not working properly, so replaced with O_RDWR
//=====================================================================
#ifndef _LINUX
		pipe_fd = open("/fr0/sdmode",O_WRONLY | O_APPEND );	
#else
		pipe_fd = open("/fr0/sdmode",O_RDWR| O_APPEND  );
#endif
		ec = pipe_fd;
		if(pipe_fd != -1)
		{
			write(pipe_fd,prm_buf,fig);
			close(pipe_fd);
		}
		else
		{
			//printf("pipe open failed\n");
		}

		/* ｺﾏﾝﾄﾞ実行結果を表示&終了 */
		if (ec != -1 )
		{
			ec = SENDMODE_SUCCESS;
		}
		else
		{
			ec = SENDMODE_FAIL;
		}
	}
		break;
//	case 7:
//		/* $TR0を読み出して、転送中かどうかを確認。 */
//		if( (ec = getTR0Value(&wMode)) == SENDMODE_FAIL)
//			{	/* 読出しに失敗した場合はエラーを返す。 */
//				printf("SENDMODE(1)\n");
//				ec = SENDMODE_FAIL;
//			}
//		else
//			{
//				printf("CURRENTMODE(%d)\n",wMode);
//				ec = SENDMODE_SUCCESS;
//			}
//		break;
	}
	return ec;
}

static	error_code	getTR0Value(unsigned short* pMode)
{
	HANDLE	hEventMem;
	EM_ADDRESS	stAddr;
    error_code ec = SENDMODE_FAIL;

	/* $TR0を読み出します。 */
//======================================================================
//[NSV3 Porting] reading $TR0 value from /fr0/.wMode file, written by sdmd
//======================================================================
#ifndef _LINUX
	hEventMem = Em_openMemory((LPSTR)EVENTMEM_NAME, NULL);
	if(hEventMem != NULL) {
		stAddr.byTypeOfFactor	 = EM_WORD_TYPE;
		stAddr.byLocateOnWord	 = 0;
		stAddr.dwWordOffset		 = EVENTMEM_OFFSET_STATUS;
		stAddr.dwNumberOfFactors = 1;
		ec = Em_readMemory(hEventMem, &stAddr, (PVOID)pMode, sizeof(unsigned short));

//====================================================
//[NSV3 Porting] Planio #633
//Applied swap to read buffer for handle the internal memory as BigEndian
//Wherever Em_readMemory() function is called, after read data to buffer the swap is applied
//and at the location where Em_writeMemory() function is called, applied swap to input buffer in-order to 
//store the value in Internal memory as BigEndian since buffer data given to this function
//is in Little Endian format(Since Platform is Linux Little Endian)
//====================================================	
#ifdef _LINUX
#define SWAPWORD(a) ((a>>8)&0xff)|((a<<8)&0xff00) // [NSV3 Porting]
		short pMode_tmp = *pMode;
		*pMode = SWAPWORD(pMode_tmp);
#endif/*_LINUX*/		

		Em_closeMemory(hEventMem);
		if(0 == ec)
		{	/* $TR0読出しに失敗したらエラーを返す。 */
			ec = SENDMODE_FAIL;
		}
		else
		{
			ec = SENDMODE_SUCCESS;
		}
	}
#else
    FILE *fptr=fopen("/fr0/.wMode","r");
    ec=fptr;
    if(fptr==NULL)
    	printf("file open failed\n");
    if(fptr!=NULL){
    	fscanf(fptr,"%d",pMode);
    	if(0 == ec)
    	{	/* $TR0読出しに失敗したらエラーを返す。 */
    		ec = SENDMODE_FAIL;
    	}
    	else
    	{
    		ec = SENDMODE_SUCCESS;
    	}
    }
#endif
    fclose(fptr);
	return ec;
}
