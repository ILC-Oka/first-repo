// ============================================================================
// @(h) TrendProc.cpp 	2004.01.26

//	
// @(s) データログタスク・メイン処理
//	

// 修正履歴: 2004/01/26 新規
#include "TrendCommonInclude.h"
#include "TagCheck.h"
/*
_asm("_sysedit: equ 653");		 //TrendProc ﾘﾘｰｽﾚﾍﾞﾙ V6.53 20051117版

#include "nsbs.h"

#include <windows.h>
#include <tchar.h>
#include <stdlib.h>
#include <string.h>

#include <events.h>
#include <types.h>
#include <errno.h>

#include "dlogrun.h"
#include <PnlTrend.h>
*/

#if DEBUGMASK & DEBUG0
#include <memory.h>
#include <types.h>
#endif /* DEBUGMASK & DEBUG0 */

/*
#include <dir.h>		//[NSV700M]外部ﾓｼﾞｭｰﾙ起動後にCFを差し込むと、RUNに戻るときにﾛｯｸする件に対応

#include "TagCheck.h"
*/

#ifdef MEMORY_DEBUG
#define verboseflag	flag.verbose
#define warnflag	flag.warn

#define malloc_called	called.malloc
#define calloc_called	called.calloc
#define realloc_called	called.realloc
#define free_called	called.free

#define malloc_success	success.malloc
#define calloc_success	success.calloc
#define realloc_success	success.realloc

#define paddingchar	padding.padchar
#define mallocpadding	padding.malloc
#define reallocpadding	padding.realloc
#define freepadding	padding.free

#define rc		nullreturn.randomcount
#define mallocrand	nullreturn.malloc
#define callocrand	nullreturn.calloc
#define reallocrand	nullreturn.realloc
#endif

void DlogRunSigQuit();

/**
 * データログタスク・メイン処理関数です。\n
 * @param int argc \n
 *         I: タスクへの引数の数(現在使用していない)
 * @param char *argv[] \n
 *         I: タスクへの引数(現在使用していない)
 * @return int  0:正常終了/-1:設定ﾌｧｲﾙなし/-2:ﾒﾓﾘ不足/-3:ｼｽﾃﾑ異常
 * @see none
 * @note 
 * @todo 1. 2005.11.16 [NSV626]SIGQUITを取りこぼす場合があり修正
 * @todo 2. 2008.04.03 [NSV700M]外部ﾓｼﾞｭｰﾙ起動後にCFを差し込むと、RUNに戻るときにﾛｯｸする件に対応
*/
int main(int argc, char *argv[])
{
	int 	nExitCode=0;
	PPANEL_USER_DLL		ppudData=NULL;
	PPANEL_RUN_GLOBAL	pprgGlobal=NULL;
	int32 	i32Value;
	signal_code	sigcode;
	int 	done = 1;
	error_code	ec=0;
	//[NSV3 Porting] timeval variable declaration
	struct timeval val;
	/*todo 2. 2008.04.03 [NSV700M]外部ﾓｼﾞｭｰﾙ起動後にCFを差し込むと、RUNに戻るときにﾛｯｸする件に対応*/
	DIR *p_dir = opendir("/h0");
	if (p_dir == NULL) {
		;	/*nop*/
	}
	else {
		closedir(p_dir);
	}
	
	ppudData =  (PPANEL_USER_DLL)Init( argc, argv,  &nExitCode );
#ifdef _DBUG_
printf("Init ppudData=%p\n",ppudData);
#endif
	if(!ppudData) {
		// RUNにTrendが死んだことを知らせるため、フラグを設定します。Exception等で強制終了した場合は、この処理では対応できません。
		SetTrendSyncStatus((int)TGCHK_STATE_TREND_IS_DEAD);
		exit (nExitCode);
	}
	done = 1;
	pprgGlobal = (PPANEL_RUN_GLOBAL)ppudData->getprgGlobal();
	if(!pprgGlobal) {
		// RUNにTrendが死んだことを知らせるため、フラグを設定します。Exception等で強制終了した場合は、この処理では対応できません。
		SetTrendSyncStatus((int)TGCHK_STATE_TREND_IS_DEAD);
		exit (-2);
	}
	i32Value=2;
	_os_ev_set( pprgGlobal->getevent_id(), &i32Value, 0 );
	while (done) {
		//==========================================
		//[NSV3 Porting] to register signal handler
		//==========================================
		DlogRunSigQuit();
		ec = _os_ev_wait(
				pprgGlobal->getevent_id(),
				&i32Value,&sigcode,
				WMIN_VL,WMAX_VL);
		//========================================
		//[NSV3 Porting] tiemout of 5 miliseconds
		//========================================
		val.tv_sec = 480 / 1000;
		val.tv_usec = (480 * 1000)%(1000*1000) ;
		ec = select(0,NULL,NULL,NULL,&val);

		switch (ec) {
		case SUCCESS :						/* イベントが受信された */
			/// todo 1. [NSV626] イベント処理 ﾗﾀﾞｰﾓﾆﾀ高速起動評価時不具合修正
			if(WMIN_VL<=i32Value && i32Value<=WMAX_VL) {
				Monitor(ppudData);			//[NSV3 Porting]: for DataLog
				if( getExtFlag() == 1 ) {	// 終了要求あり
					DlogRunSigQuit();
					nExitCode = 0;			// 終了要求
					done = 0;
				}
			} else {
				/// 終了イベント受信
				DlogRunSigQuit();
				nExitCode = 0;				// 終了要求
				done = 0;
			}
			break;
		case EINTR:					/* シグナルが受信された */
			if(WMIN_VL<=i32Value && i32Value<=WMAX_VL) {
				/// イベント処理
				;
			}
			/// シグナル受信処理()
//[NSV3 Porting] condition commented till porting completed : TBD
#ifndef _LINUX
			if( (nExitCode=Monitor(ppudData)) != 1 ) {
#else
			if( 1 ) {	//TBD
#endif			
#ifdef _DBUG_
printf("Monitor nExitCode=%d\n",nExitCode);
#endif
				DlogRunSigQuit();
				nExitCode = 0;				// 終了要求
				done = 0;
				break;
			}
			break;
		default:							/* その他の予期しないエラーの場合 */
			/* 終了処理を行います。 */
			DlogRunSigQuit();
			nExitCode = -3;
			done = 0;
			break;
		}
	}
	Term(ppudData);
#ifdef _DBUG_
printf("Term End\n");
#endif
	
	exit (nExitCode);
}

/*==========================================================================================
 * [NSV3 Porting]: to remove extra '\r' from buffer getting from GetPrivateProfileString()
============================================================================================ */
void RemoveExtraR(char *sBuf)
{
	for(int i=0; sBuf[i] != '\0'; i++)
	{
		if(sBuf[i] == '\r')
		{
			sBuf[i] = '\0';
		}
	}
}
