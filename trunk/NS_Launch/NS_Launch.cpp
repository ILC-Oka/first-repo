/* ========================================================================= */
/*
// 	@(h) NS_Launch.c
//	Launcher for NS Series
//	Auther : T.Shimizu (2005.08.12)
*/

/* Include File */
//#include <const.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../commonLib/Include/utl_win.h"
#include "../commonLib/Include/os9000_dummy.h"
#include "../commonLib/Include/maui_dummy.h"
#include "../commonLib/Include/Fgw/FgwProfile.h"
#include <fcntl.h>
//#include <process.h>
//#include <events.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#include <sys/eventfd.h>
#include <memory.h>
#include <os9_modes.h>
#include "LancRst.h"
#include "../nsv80_linux/COMMONV3/include/ns_launch.h"
/*#define LAUNCH_TRACE printf*/

#define BUFFER_SIZE 1
#define FIFO_NAME "/fr0/NS_Launcher"
/******************************************************/
/* 残メモリ容量取得 --- NS12,10,8デバッグ用 ---       */
/* ラダーモニタ実装時にメモリリークチェックをすること */
/******************************************************/
#define _MEMORY_DBG_	0
#ifdef _MEMORY_DBG_
int get_free_mem( void )
{
	u_int32 mem_size;
	u_int32 size_a,min_alloc,num_segs,tot_mem;
	int i;
	int fmem_size;
	u_int32 start;
	u_int32 start_img;
	u_int32 memInfo[100][2];

	start    =0x0C400000;
	start_img=0x0E200000;

	size_a = sizeof(memInfo);
	memset( memInfo, 0x00, sizeof(memInfo) );
	_os_get_blkmap(&start,memInfo,size_a,&min_alloc,&num_segs,&tot_mem,&mem_size);
	fmem_size=0;
	for( i=0 ; i<100 ; i++ ){
		if( memInfo[i][0] == 0 ){ break; }
		if( memInfo[i][0] < start_img ){
			fmem_size += (int)memInfo[i][1];
		}
	}

	return( (int)fmem_size );
}
#endif /* _DEBUG_ */

/* ========================================================================= */
/**
* 前回プロコン起動していたか確認する関数 \n
* プロコン起動中に電断した場合、再度同じモジュールを起動させる。\n
* Connect.tmpファイルの有無で起動するモジュールを判断する
*
* @return	  0   : 正常終了\n
* @note 2008.03.25 [NSV700M] 前回ﾗﾀﾞｰﾓﾆﾀ起動中に電断時、再起動した場合常にNS本体を起動するように仕様変更
*/
int32 IsConnectProcon(int nInput )
{

	int32		nLaunch     = EVENT_ID_SYS_RUN;	/* デフォルトはNS本体ランを起動する */

	if( nInput == EVENT_ID_CF_PLCMON ) {	/* 前回日本語版CFラダーモニタ起動していた */
		if (access(RESTART_CF_PROCON_FILE, 0) != 0) {
			/* 前回CFプロコンは、起動していなかったので、ランを起動する*/
			unlink(RESTART_START_FILE);
			nLaunch = EVENT_ID_SYS_RUN;
		} else {
			/* 前回CFラダーモニタからプロコンが起動されていたため、CS用プロコンを起動する*/
			nLaunch = EVENT_ID_CF_PROCON_CS;
		}
	}else
	if( nInput == EVENT_ID_SYS_PLCMON ) {	/* 前回日本語版内蔵ラダーモニタ起動していた */
		if (access(RESTART_SYS_PROCON_FILE, 0) != 0) {
			/* 前回内蔵プロコンは、起動していなかったので、ランを起動する*/
			unlink(RESTART_START_FILE);
			nLaunch = EVENT_ID_SYS_RUN;
		} else {
			/* 前回内蔵ラダーモニタからプロコンが起動されていたため、CS用プロコンを起動する*/
			nLaunch = EVENT_ID_SYS_PROCON_CS;
		}
	}else
	if( nInput == EVENT_ID_CF_PLCMON_ENG ) {	/* 前回英語版CFラダーモニタ起動していた */
		if (access(RESTART_CF_PROCON_FILE, 0) != 0) {
			/* 前回CFプロコンは、起動していなかったので、ランを起動する*/
			unlink(RESTART_START_FILE);
			nLaunch = EVENT_ID_SYS_RUN;
		} else {
			/* 前回CFラダーモニタからプロコンが起動されていたため、CS用プロコンを起動する*/
			nLaunch = EVENT_ID_CF_PROCON_CS_ENG;
		}
	}else
	if( nInput == EVENT_ID_SYS_PLCMON_ENG ) {	/* 前回英語版内蔵ラダーモニタ起動していた */
		if (access(RESTART_SYS_PROCON_FILE, 0) != 0) {
			/* 前回内蔵プロコンは、起動していなかったので、ランを起動する*/
			unlink(RESTART_START_FILE);
			nLaunch = EVENT_ID_SYS_RUN;
		} else {
			/* 前回内蔵ラダーモニタからプロコンが起動されていたため、CS用プロコンを起動する*/
			nLaunch = EVENT_ID_SYS_PROCON_CS_ENG;
		}
	}
	return nLaunch;
}

/* ========================================================================= */
/**
 ラダーモニタ／プロコン起動確認処理 \n
 ラダーモニタ／プロコン起動中に電断した場合、再度同じモジュールを起動させる。\n
 /fr0/sys/aptextexecldrmtファイルの内容で起動するモジュールを判断する\n
 トラブルシュータが起動中に伝断した場合、起動中の設定ファイルを削除して、RUNを起動させる。\n

 @return	  0   : 正常終了\n
 @return	114   : winmgrロード失敗\n
 @return	116   : proconロード失敗\n
 @return	210   : winmgr起動失敗\n
 @return	211   : procon起動失敗
 @return	 -1   : ﾊﾟﾗﾒｰﾀ異常
 @note		2006.02.07 [NSV660] ﾗﾀﾞｰﾓﾆﾀ内蔵化
 @todo 1.	2008.03.25 [NSV700M] 再起動時,ﾗﾀﾞｰﾓﾆﾀ起動時常にNS本体を起動するように仕様変更
 @todo 2.	2010.09.27 [NSV850] NEXトラブルシュータ対応
*/
static int32 NS_RestartFileCheck( void )
{
	int32		nLaunch     = EVENT_ID_SYS_RUN;	/* デフォルトはNS本体ランを起動する */
	FILE 		*extprog_lst=NULL;			/* ファイルポインタ */
	char		szServices[256];			/* キー用ワーク */
	char		szPath[256];				/* キー用ワーク */
	int			nsize=0;
	int ret = 0;

	/* /fr0/sys/aptextexecldrmtファイルの有無で判断する */
	extprog_lst = fopen(RESTART_START_FILE,"r");
	if (extprog_lst == NULL) {
		/* todo 2. NEXトラブルシュータの起動ファイルチェック */
		extprog_lst = fopen( TS_EXECFILE,"r" );
		if( !extprog_lst ){
			nLaunch = EVENT_ID_SYS_RUN;
		}else{
			fclose( extprog_lst );
			extprog_lst = NULL;
			/* トラブルシュータ起動中に電源断した場合は、トラブルシュータ再起動ではなく、RUNを起動する。 */
			nLaunch = EVENT_ID_SYS_RUN;
			ret = unlink(TS_EXECFILE);
			ret = unlink(RESTART_PAGE_FILE);
		}
	} else {
		fclose(extprog_lst);
		nsize = GetPrivateProfileString(LAUNCH_SERVICES_KEY,LAUNCH_SERVICES_KEY,"", szServices,256,RESTART_START_FILE);
		if(nsize) {
			GetPrivateProfileString(LAUNCH_SERVICES_KEY,LAUNCH_PATH_KEY,"", szPath,256,RESTART_START_FILE);
			if( !strcmp(szServices,LAUNCH_PLCMON_J) ) {			/* "PLCMON_J" */
				if( !strcmp(szPath,LDRMT_CF_PATH_V2) ) {		/* "/h0/ldrmt/ldrmt_v2/" */
					nLaunch = EVENT_ID_CF_PLCMON;
				} else {										/* "/fr0/ldrmt" */
					nLaunch = EVENT_ID_SYS_PLCMON;
				}
				/* todo 1. [NSV700M] */
				nLaunch=IsConnectProcon( nLaunch ) ;
			} else if( !strcmp(szServices,LAUNCH_PLCMON_E) ) {	/* "PLCMON_E" */
				if( !strcmp(szPath,LDRMT_CF_PATH_V2) ) {		/* "/h0/ldrmt/ldrmt_v2/" */
					nLaunch = EVENT_ID_CF_PLCMON_ENG;
				} else {										/* "/fr0/ldrmt" */
					nLaunch = EVENT_ID_SYS_PLCMON_ENG;
				}
				/* todo 1. [NSV700M] */
				nLaunch=IsConnectProcon( nLaunch ) ;
			} else if( !strcmp(szServices,LAUNCH_PROCON_CS_J) ) {/* "PROCON_CS_J" */
				if( !strcmp(szPath,PROCON_CF_PATH_V2) ) {		/* "/h0/procon/procon_v2/" */
					nLaunch = EVENT_ID_CF_PROCON_CS;
				} else {										/* "/fr0/ldrmt" */
					nLaunch = EVENT_ID_SYS_PROCON_CS;
				}
			} else if( !strcmp(szServices,LAUNCH_PROCON_CS_E) ) {/* "PROCON_CS_E" */
				if( !strcmp(szPath,PROCON_CF_PATH_V2) ) {		/* "/h0/procon/procon_v2/" */
					nLaunch = EVENT_ID_CF_PROCON_CS_ENG;
				} else {										/* "/fr0/ldmt" */
					nLaunch = EVENT_ID_SYS_PROCON_CS_ENG;
				}
			} else if( !strcmp(szServices,LAUNCH_PROCON_C_J) ) {/* "PROCON_C_J" */
				if( !strcmp(szPath,PROCON_CF_PATH_V2) ) {		/* "/h0/procon/procon_v2/" */
					nLaunch = EVENT_ID_CF_PROCON_C;
				} else {										/* "/fr0/ldrmt" */
					nLaunch = EVENT_ID_SYS_PROCON_C;
				}
			} else if( !strcmp(szServices,LAUNCH_PROCON_C_E) ) {/* "PROCON_C_E" */
				if( !strcmp(szPath,PROCON_CF_PATH_V2) ) {		/* "/h0/procon/procon_v2/" */
					nLaunch = EVENT_ID_CF_PROCON_C_ENG;
				} else {										/* "/fr0/ldmt" */
					nLaunch = EVENT_ID_SYS_PROCON_C_ENG;
				}
			} else {
				nLaunch = EVENT_ID_SYS_RUN;
			}
		} else {
			/* ファイル内に何もない場合は、V1ハード */
			nLaunch = EVENT_ID_CF_PLCMON;
		}
	}

	return nLaunch;
}
/* ========================================================================= */
/**
* NS用ランチャー \n
* NS本体ランとラダーモニタの切り替えを行う \n
*
* @param	int		argc	I:ﾊﾟﾗﾒｰﾀ数\n
* @param	char	**argv	O:ﾊﾟﾗﾒｰﾀ( ﾊﾟﾗﾒｰﾀなし：RUN起動/ﾊﾟﾗﾒｰﾀ=plcmon：ラダーモニタ)\n
*
* @return	0   : 正常終了\n
* @return	1   : NS本体ラン起動失敗\n
* @return	2   : ラダーモニタ起動失敗\n
* @return	100 : ｲﾍﾞﾝﾄ作成失敗\n
*           101 : ﾗﾝ起動失敗
* @note	2006.02.07 [NSV660] ﾗﾀﾞｰﾓﾆﾀ内蔵化:aptextexecldrmtﾌｧｲﾙの内容確認し起動するように変更
*
*/
int main( int argc, char **argv )
{
	int32		nLaunch     = EVENT_ID_SYS_RUN;	/* 初回はNS本体ランを起動する */
	error_code	ec          = 0;			/* 戻り値 */
	event_id	ev_id       = 0;			/* イベントID */
	int32		nValue      = 0;			/* イベント取得値 */
	signal_code	SignalCode  = 0;			/* シグナルコード */
	LAUNCH_HANDLE stHandle;					/* ランチャー用ハンドル */
	int32 		pipe_fd		= 0;
	int32		res			= 0;
	int32		bytes_read  = 0;
	char  		buffer[BUFFER_SIZE+1];
#ifdef NB_V1
	int status;
#endif
#ifdef NB_V1//暫定対応
	int first = 0;
#endif /* NB_V1(暫定対応) */

	/* 初期処理 */
	memset(&stHandle,0,sizeof(LAUNCH_HANDLE));
	if ( argc <= 1 ) {
		/* デファルトは、RUN起動 */
		/* 但し、ﾗﾀﾞ-ﾓﾆﾀ/ﾌﾟﾛｺﾝ動作中に電断した場合は、ﾗﾀﾞｰﾓﾆﾀ/ﾌﾟﾛｺﾝを再度起動させる */
		nLaunch=NS_RestartFileCheck();
	} else {
		/* ユーザ指定(DEBUG用) */
		nLaunch = atoi(argv[1]);
		if( nLaunch != EVENT_ID_SYS_RUN || nLaunch != EVENT_ID_SYS_PLCMON ) {
			nLaunch = EVENT_ID_SYS_RUN;
		}
	}
#ifndef _LINUX
	/* 起動したﾓｼﾞｭｰﾙの終了を確認するためのｲﾍﾞﾝﾄを作成する */
	/* _LINUX
	ec = _os_ev_creat(-1, -1, (S_IREAD+S_IWRITE+S_IOREAD+S_IOWRITE),
						&ev_id, NS_LAUNCH_EVENT, 1, MEM_ANY);
	if( ec != SUCCESS ){
		exit(100);
	}
	*/
#else
	/*
	 * Create Fifo (named pipe) to communicate selection of functionality and launch it
	 * through NS_Launch
	 */
	if(access(FIFO_NAME, F_OK) == -1) // if it doesn't exist, create it.
	{
		ec = mkfifo(FIFO_NAME, (S_IRWXU|S_IRWXG|S_IRWXO));
		if(SUCCESS != ec)
		{
			printf("\n Unable to create FIFO \n");
			exit(100);
		}
	}

	printf("\n Process %d opening FIFO \n", getpid());
	pipe_fd = open(FIFO_NAME,O_RDWR);
	if(pipe_fd == -1)
	{
		printf("\n Error opening FIFO in process %d", getpid());
	}
#endif

	/* ランチャーのプロセスID取得 */
	stHandle.p_pid=getpid();

	/* nLaunchが[Run]or[Plcmon]の場合は起動処理を行う           */
	/* ﾓｼﾞｭｰﾙ起動ｲﾍﾞﾝﾄを受け取った場合は該当ﾌﾟﾛｾｽの終了を待って */
	/* 終了したのと別のﾓｼﾞｭｰﾙを起動する                         */
	while( 1 ){
/*LAUNCH_TRACE("<<< Launcher NS_StartMain nLaunch= %d->", nLaunch );*/
		ec = NS_StartMain( &stHandle,nLaunch );
/*LAUNCH_TRACE("ec= %d >>>\n", ec  );*/
		if( nLaunch!=EVENT_ID_SYS_RUN && ec != SUCCESS ){
			/* ﾗﾀﾞｰﾓﾆﾀ起動失敗時は、RUNを起動させる */
			nValue=EVENT_ID_SYS_RUN;
			goto END_FUNC;
		} else if( nLaunch==EVENT_ID_SYS_RUN && ec != SUCCESS ){
			/* RUN起動失敗時は、ｼｽﾃﾑが異常の可能性があるので再起動しない */
			ec=EVENT_ID_SYS_RUN;
			goto END_PROC;
		} else {
			/* 対応していない処理を起動した場合はNOP */
			;
		}
#ifndef _LINUX
		ec = _os_ev_wait( ev_id,		// Event ID
						  &nValue,		// Event Value
						  &SignalCode,
						  EVENT_ID_END,
						  EVENT_ID_MAX);
#else
		/* Get code of next event from FIFO */
		bytes_read = 0;
		if(-1 != pipe_fd)
		{
			res = read(pipe_fd, buffer, BUFFER_SIZE);
			bytes_read += res;
			printf("\n In NS_Launch Number of bytes read = %d in process %d \n", bytes_read, getpid());
		} else
		{
			//Do nothing. FIFO opening error already reported above.
		}

		nValue = (int32)buffer[0];
#endif

#ifdef NB_V1
		status = 0;
#else
		int status = 0;
#endif

		if( pipe_fd > SUCCESS ){
			if(nValue>=EVENT_ID_END && nValue<=EVENT_ID_MAX) {
				/* プロセスの終了を待つ */
#ifndef _LINUX
				_os_wait(&stHandle.pid_end,&stHandle.st_end);
#else


#ifdef NB_V1//暫定対応
				/* 初回はプロセスの終了を待たない */
				if (first != 0 ){
					stHandle.pid_end = wait(&status);
				}
				first = 1;
#else
				/* Wait for child termination */
				stHandle.pid_end = wait(&status);
#endif

#endif

/*LAUNCH_TRACE("<<< Launcher _os_ev_wait nValue= %d\n", nValue );*/
				if( nValue == EVENT_ID_END ){
					/* 終了イベントを受けたら再起動 */
					execute_reset();
					break;
				}else{
END_FUNC:
					/* 終了処理（今起動しているIDを渡して後処理を行う） */
					NS_EndMain( &stHandle,nLaunch);
					nLaunch = nValue;	/* 次回起動番号セット */
					nValue = 0;
//#ifdef _MEMORY_DBG_
/*LAUNCH_TRACE( "<<< Launcher mem_free = %d >>>\n", (get_free_mem()/1024) );*/
//#endif
#ifndef _LINUX
					_os_ev_set( ev_id, &nValue, 0 );
#else
					/* No need to set event again */
#endif
				}
			}else{
				;	/* NOP */
			}
		}else{
			;	/* NOP */
			/* printf( "NS Launcher _os_ev_wait error [%X]\n", ec ); */
		}

	}

END_PROC:
	/* ｲﾍﾞﾝﾄを削除してから終了する */
	//
#ifndef _LINUX
    _os_ev_delete( NS_LAUNCH_EVENT );
#else
    /* Close fifo before exit */
  	(void) close(pipe_fd);
#endif
	exit(ec);
}




