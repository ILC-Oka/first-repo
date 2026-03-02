//Linux移植のためのOS9システムコール関数のダミー 
//戻り値として SUCCESSを返す
#include "runv3commoninclude.h"
#include "apthwchk.h"
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <semaphore.h>
#include <signal.h>
//#include <dirent.h>

#include <sys/mman.h> 
#include <errno.h> 

#ifdef DMALLOC
#include "dmalloc.h"
#endif

static void* CommDMFunc(const char* name, int flag, off_t length);

//COMMONV3\fgw_include\dbg_module.h
//Cproc\common\CommQueue.cpp
//Cproc\common\ErrMemory.cpp
//Cproc\common\SbSwExclusion.cpp
//Cproc\device\ConfigData.cpp
//Cproc\port\CNSPortPermit.cpp
//FINS\VlaExV3-2\MapView.cpp
//FINS\VlaExV3-2\MapView.cpp
//GS\GsV3\misc.cpp
//GS\GsV3\ucmfont.cpp
//IPSS\ipssrunV3\DATALOG.cpp
//IPSS\ipssrunV3\Timer.cpp
//RUNV3\AlarmRun\AlarmDataR.cpp
//RUNV3\OpelogRun\OpelogInitRun.cpp
//RUNV3\OpelogRun\OpelogRun.cpp
//RUNV3\Run\RunView.cpp
//RUNV3\TrendRun\TrendDataR.cpp
//TagList\TagListDataMod.cpp
//TrendProc\TrendMain\DView.cpp
//WINEMUV3\CloseHandle.c
//WINEMUV3\ucmfont.c
//WINEMUV3\DataMod\DataMod.cpp
error_code _os_link(
					char **mod_name, 
					mh_com **mod_head, 
					void **mod_exec,
					u_int16 */*type_lang*/, 
					u_int16 */*attr_rev*/)
{
	//printf("\n関数;_os_link \n");
	void *shared_memory = CommDMFunc(*mod_name, O_RDWR, 0);
	
	if(NULL == shared_memory)
	{
		return ERROR;
	}	
	*mod_exec = shared_memory;
	*mod_head = (mh_data *)shared_memory;
	return SUCCESS;
}

//COMMONV3\include\nsbs.h
//GS\GsV3\misc.cpp
//WINEMUV3\Sleep.c
error_code _os_sleep(u_int32 *ticks, signal_code *signal)
{
	//printf("\n関数;_os_sleep \n");
	return SUCCESS;
}

//COMMONV3\include\nsbs.h
error_code _os9_getime(
						u_int32 format, 
						u_int32 *time, 
						u_int32 *date, 
						u_int16 *day,
						u_int32 *ticks)
{
	//printf("\n関数;_os9_getime \n");
	return SUCCESS;
}

//COMMONV3\include\NS_Launch.h
//Cproc\common\EventCtrl.h
//Cproc\common\CommQueue.cpp
//Cproc\common\Pipe.cpp
//IPSS\Ipssrun3\ChgSysPage.cpp
//WINEMUV3\CreateEvent.c
//WINEMUV3\OpenEvent.c
//WINEMUV3\RegisterClass.c
error_code _os_ev_link(char *name, event_id *ev_id)
{
	//printf("\n関数;_os_ev_link \n");
	return SUCCESS;
}

//COMMONV3\include\NS_Launch.h
//IPSS\Ipssrun3\ChgSysPage.cpp
//RUNV3\NS_Launch\NS_Launch.c
//TrendProc\TrendMain\TrendProc.cpp
//WINEMUV3\RegisterClass.c
error_code _os_ev_set(event_id ev_id, int32 *value, u_int32 actv_flag)
{
	//printf("\n関数;_os_ev_set \n");
	return SUCCESS;
}

//COMMONV3\include\NS_Launch.h
//Cproc\common\EventCtrl.h
//Cproc\common\CommQueue.cpp
//Cproc\common\Pipe.cpp
//IPSS\Ipssrun3\ChgSysPage.cpp
//TrendProc\TrendMain\Init.cpp
//TrendProc\TrendMain\Term.cpp
//WINEMUV3\CloseHandle.c
//WINEMUV3\RegisterClass.c
error_code _os_ev_unlink(event_id ev_id)
{
	//printf("\n関数;_os_ev_unlink \n");
	return SUCCESS;
}

//Cproc\common\EventCtrl.h
//Cproc\common\CommQueue.cpp
//Cproc\common\Pipe.cpp
//RUNV3\NS_Launch\NS_Launch.c
//TrendProc\TrendMain\Init.cpp
//WINEMUV3\CreateEvent.c
error_code _os_ev_creat(
						int32 winc, 
						int32 sinc, 
						u_int32 perm, 
						event_id *ev_id,
						char *name, 
						int32 value, 
						u_int32 color)
{
	//printf("\n関数;_os_ev_creat \n");
	return SUCCESS;
}

//Cproc\common\EventCtrl.h
//Cproc\common\CommQueue.cpp
//Cproc\common\Pipe.cpp
//FINS\VlaExV3-2\ReadReq.cpp
//RUNV3\NS_Launch\NS_Launch.c
//TrendProc\TrendMain\TrendProc.cpp
//WINEMUV3\WinEmuH\GetMessageW.c
error_code _os_ev_wait(
						event_id ev_id, 
						int32 *value, 
						signal_code *signal,
						int32 min_val, 
						int32 max_val)
{
	//printf("\n関数;_os_ev_wait \n");
	return SUCCESS;
}

//Cproc\common\EventCtrl.h
//Cproc\common\CommQueue.cpp
//Cproc\common\Pipe.cpp
error_code _os_ev_signal(event_id ev_id, int32 *value, u_int32 actv_flag)
{
	//printf("\n関数;_os_ev_signal \n");
	return SUCCESS;
}

//Cproc\common\CNSError.cpp
//Cproc\datamod\makedatamod.cpp
error_code _os_sema_init(semaphore *sema)
{
	//printf("_os_sema_init\n");
#ifdef _LINUX
	if( sema )
	{
		int ret = sem_init( sema, 1, 1 );
		assert(ret != -1);
	}
#else
    int res = 0;
	//printf("_os_sema_init\n");

    // セマフォを取得する
    sema->sem = semget(IPC_PRIVATE, 1, 0666|IPC_CREAT);

    // セマフォに初期値を設定する(この値が、同時実行を許可する数になる)
    sema->semcmd.val = 1;
    res = semctl(sema->sem, 0, SETVAL, sema->semcmd);

#endif
	return SUCCESS;
}

//Cproc\common\MacroDataMemory.cpp
//Cproc\common\UserCmdMemory.cpp
//Cproc\port\CNSPortPermit.cpp
// セマフォから権限を取得する
error_code _os_sema_p(semaphore *sema)
{
	//printf("_os_sema_p\n");
#ifdef _LINUX
	if( sema )
	{
		int ret = sem_wait( sema );
		assert(ret != -1);
	}
#else
	int res = 0;
    struct sembuf semb; // semop へ渡す設定内容の構造体

    semb.sem_num = 0;
    semb.sem_op = -1;	 
    semb.sem_flg = SEM_UNDO;
    res = semop(sema->sem, &semb, 1);
#endif //_LINUX
	return SUCCESS;
}

//Cproc\common\MacroDataMemory.cpp
//Cproc\common\SbSwExclusion.cpp
//Cproc\common\Sema.h
//Cproc\common\UserCmdMemory.cpp
//Cproc\port\CNSPortPermit.cpp
//TagList\TagListDataMod.h

// セマフォから得た権限を返還する
error_code _os_sema_v(semaphore *sema)
{
	//printf("_os_sema_v\n");
#ifdef _LINUX
	if( sema )
	{
		int ret = sem_post( sema );
		assert( ret != -1);
	}
#else
	int res = 0;
    struct sembuf semb; // semop へ渡す設定内容の構造体

    semb.sem_num = 0;
    semb.sem_op = 1; 
    semb.sem_flg = SEM_UNDO;
    res = semop(sema->sem, &semb, 1);
#endif //_LINUX
	return SUCCESS;
}

//Cproc\common\CommQueue.cpp
//Cproc\common\ErrMemory.cpp
//Cproc\common\SbSwExclusion.cpp
//Cproc\common\SharedMemory.cpp
//Cproc\device\ConfigData.cpp
//Cproc\port\CNSPortPermit.cpp
//RUNV3\NS_Launch\NS_StartDataTrace.c
error_code _os_unload(char *mod_name, u_int32 type_lang)
{
	printf("\n関数;_os_unload \n");
	return SUCCESS;
}


//Cproc\common\Pipe.cpp
error_code _os_create(char *name, u_int32 mode, path_id *path, u_int32 perm, ...)
{
	printf("\n関数;_os_create \n");
	return SUCCESS;
}


//IPSS\Ipssrun3\IPSSUtl.cpp
error_code _os_open(char *name, u_int32 mode, path_id *path)
{
	*path = open( name , (int)(mode-0x0001));
	
	if( -1 == *path)
	{
		return (error_code)ERROR;		
	}
	return SUCCESS;
		
}

//Cproc\common\Pipe.cpp
error_code _os_read(path_id path, void *buffer, u_int32 *count)
{
	if(-1 == read((int)path , buffer , *count))
	{
		return (error_code)ERROR;
	}
	return SUCCESS;
			
}

//Cproc\common\Pipe.cpp
error_code _os_ev_read(event_id ev_id, int32 *value)
{
	//printf("\n関数;_os_ev_read \n");
	return SUCCESS;
}

//Cproc\common\Pipe.cpp
//WINEMUV3\DestroyWindow.c
error_code _os_write(path_id path, void *buffer, u_int32 *count)
{
	if(-1 == write((int)path , buffer , *count))
	{
		return (error_code)ERROR;
	}
	return SUCCESS;
	
}

//Cproc\common\Pipe.cpp
//RUNV3\TrendRun\TrendRun.cpp
//GS\GsV3\misc.cpp
//IPSS\Ipssrun3\IPSSUtl.cpp
//PARTS\SysMenu\clk_attached.cpp
//PARTS\SysMenu\CommFunc.cpp
//WINEMUV3\DestroyWindow.c
error_code _os_close(path_id path)
{
	if( 0 != close(path) )
	{
		return (error_code)ERROR; //エラー時の戻り値ERROR
	}
	return SUCCESS;	
}

//Cproc\datamod\makedatamod.cpp
//Cproc\device\ConfigData.cpp
//DatMod\MakeDataMod.cpp
//IPSS\ipssrunV3\DATALOG.cpp
//RUNV3\AlarmRun\AlarmDataR.cpp
//RUNV3\OpelogRun\OpelogRun.cpp
//RUNV3\Run\RunView.cpp
//RUNV3\TrendRun\TrendDatMod.cpp
//TagList\TagListDataMod.cpp
//WINEMUV3\DataMod\DataMod.cpp
error_code _os_datmod(
					char *mod_name, 
					u_int32 size, 
					u_int16 *attr_rev,
					u_int16 *type_lang, 
					u_int32 perm, 
					void **mod_exec, 
					mh_data **mod_head)
{
	//printf("\n関数;_os_datmod \n");
		
	void* shared_memory = CommDMFunc(mod_name, O_RDWR | O_CREAT, (off_t)size);
     
	*mod_exec = shared_memory;
	*mod_head = (mh_data *)shared_memory;
    
	return SUCCESS;
}

//Cproc\network\CFinsScheduler.cpp
//FINS\VlaExV3-2\C200com.cpp
//FINS\VlaExV3-2\FinsUtils.cpp
//FINS\VlaExV3-2\ReadReq.cpp
//COMMONV3\include\run_global.h
//IPSS\Ipssrun2\OnOffBtn.cpp
//IPSS\Ipssrun3\Security.cpp
//IPSS\ipssrunV3\DATALOG.cpp
//IPSS\ipssrunV3\Disp.cpp
//IPSS\ipssrunV3\Keyin.cpp
//IPSS\ipssrunV3\Local.cpp
//IPSS\ipssrunV3\Project.cpp
//IPSS\ipssrunV3\Timer.cpp
//IPSS\ipssrunV3\Vsmemmsg.cpp
//PARTS\RunV3\MBLPartsR\MBLutil.cpp
//PARTS\SysMenu\FinsTest.cpp
//PARTS\SysMenu\LogOpeDsp.cpp
//PARTS\SysMenu\PrcnMain.cpp
//RUNV3\ForOmron\ForOmron.cpp
//RUNV3\Run\Child.cpp
//RUNV3\Run\FrameWndProc.cpp
//RUNV3\TrendRun\TrendBatchRead.cpp
//RUNV3\TrendRun\TrendRun.cpp
//TrendProc\Include\dlogrun_global.h
//TrendProc\TrendIpss\Local.cpp
//TrendProc\TrendMain\Monitor.cpp
//WINEMUV3\FOPEN.C
//WINEMUV3\GetLocalTime.c
//WINEMUV3\GetSystemTime.c
//WinEmuH\GetMessageW.c
error_code _os_getime(time_t *time, u_int32 *ticks)
{
	struct timeval val;
	
	// システム時間取得
	if( 0 != gettimeofday( &val, NULL ) )
	{
		ASSERT(0);
		return (error_code)ERROR;	
	}
	
	*time = val.tv_sec;
	*ticks = val.tv_usec/1000;
	
	return SUCCESS;
}

//Cproc\network\TimeOut.cpp
//TrendProc\TrendMain\Init.cpp
//WINEMUV3\RegisterClass.c
error_code _os_rte(void)
{
	//printf("\n関数;_os_rte \n");
	return SUCCESS;
}

//Cproc\network\TimeOut.cpp
//TrendProc\TrendMain\Init.cpp
//WINEMUV3\RegisterClass.c
error_code _os_intercept(void (*func)(), void *data_ptr)
{
	//printf("\n関数;_os_intercept \n");
	return SUCCESS;
}

//Cproc\network\TimeOut.cpp
//TrendProc\TrendMain\Init.cpp
error_code _os_alarm_set(alarm_id *alrm_id, signal_code signal, u_int32 time)
{
	//printf("\n関数;_os_alarm_set \n");
	return SUCCESS;
}

//Cproc\network\TimeOut.cpp
//TrendProc\TrendMain\Init.cpp
//WINEMUV3\KillTimer.c
error_code _os_alarm_delete(alarm_id alrm_id)
{
	//printf("\n関数;_os_alarm_delete \n");
	return SUCCESS;
}

//DatMod\MakeDataMod.cpp
error_code _os_srtmem(u_int32 size, void *mem_ptr)
{
	//printf("\n関数;_os_srtmem \n");
	return SUCCESS;
}

//FINS\VlaExV3-2\Evntcom.cpp
error_code _os9_id(
				process_id *proc_id, 
				u_int16 *priority,
				u_int16 *group,
				u_int16 *user)
{
	//printf("\n関数;_os9_id \n");
	return SUCCESS;
}
			
//FINS\VlaExV3-2\Evntcom.cpp
//IPSS\Ipssrun3\FinsIO.cpp
//RUNV3\AlarmRun\AlarmDataR.cpp
//RUNV3\TrendRun\TrendDataR.cpp
//TrendProc\TrendMain\DView.cpp
error_code _os_permit(void *mem_ptr, u_int32 size, u_int32 perm, process_id pid)
{
	return SUCCESS;
}

//DatMod\MakeDataMod.cpp
//FINS\VlaExV3-2\MapView.cpp
//GS\GsV3\misc.cpp
//IPSS\ipssrunV3\DATALOG.cpp
//RUNV3\NS_Launch\NS_StartPlcMon.c
//RUNV3\OpelogRun\OpelogInitRun.cpp
//RUNV3\OpelogRun\OpelogRun.cpp
//RUNV3\Run\RunView.cpp
//TagList\TagListDataMod.cpp
//TrendProc\TrendMain\DView.cpp
//WINEMUV3\CloseHandle.c
//WINEMUV3\DataMod\DataMod.cpp
error_code _os_unlink(mh_com *mod_head)
{
	//printf("\n関数;_os_unlink \n");
//=========================================================
//[NSV3 Porting] unmapping shared memory used in trendproc
//=========================================================
	munmap(mod_head, sizeof(mh_com));
	return SUCCESS;
}

//FINS\VlaExV3-2\ReadReq.cpp
//TrendProc\TrendMain\Init.cpp
//WINEMUV3\WinEmuH\GetMessageW.c
error_code _os_sigmask(u_int32 mode)
{
	//printf("\n関数;_os_sigmask \n");
	return SUCCESS;
}

//GS\GsV3\JPEG.cpp
//GS\GsV3\misc.cpp
//IPSS\ipssrunV3\IPSSContents.cpp
error_code _os_gs_size(path_id path, u_int32 *size)
{
	//printf("\n関数;_os_gs_size \n");
	return SUCCESS;
}

//IPSS\Ipssrun3\FinsIO.cpp
//RUNV3\AlarmRun\AlarmDataR.cpp
//RUNV3\TrendRun\TrendDataR.cpp
//TrendProc\TrendMain\DView.cpp
error_code _os_id(
				process_id *proc_id, 
				u_int16 *priority, 
				u_int16 *age,
				int32 *schedule, 
				u_int16 *group, 
				u_int16 *user)
{
	//printf("\n関数;_os_id \n");
	return SUCCESS;
}			

//IPSS\Ipssrun3\IPSSUtl.cpp
//PARTS\SysMenu\clk_attached.cpp
//PARTS\SysMenu\CommFunc.cpp
//RUNV3\TrendRun\TrendRun.cpp
error_code _os_getstat(path_id path, u_int32 code, void *pb)
{
	//printf("\n関数;_os_getstat \n");
	return SUCCESS;
}

//IPSS\ipssrunV3\PAGE.cpp
//IPSS\ipssrunV3\Project.cpp
//PARTS\RunV3\TimeViwR\DrawParts.cpp
//RUNV3\NS_Launch\NS_Launch.c
//RUNV3\Run\MAIN.cpp
error_code _os_get_blkmap(
						void *start, 
						void *buffer, 
						u_int32 size, 
						u_int32 *min_alloc,
						u_int32 *num_segs,
						u_int32 *tot_mem, 
						u_int32 *free_mem)
{
	//printf("\n関数;_os_get_blkmap \n");
	return SUCCESS;
}						

//RUNV3\AlarmRun\AlarmDataR.cpp
//RUNV3\TrendRun\TrendDataR.cpp
error_code _os_srqmem(u_int32 *size, void **mem_ptr, u_int32 color)
{

	u_int16 attr_rev = mkattrevs (MA_REENT, 1); // for attribute / revision
	u_int16 type_lang = mktypelang (MT_DATA, ML_ANY); // for specifying and storing type / language
	Mh_com pmod_head_1 = NULL;
	error_code ec = 0;
	if( (ec = _os_datmod( "P_DLOG",
			*size,
			&attr_rev,
			&type_lang,
			( MP_OWNER_READ | MP_OWNER_WRITE ),
			( void** )&mem_ptr,
			( Mh_com* )&pmod_head_1) ) != SUCCESS){   //[NSV3 Porting]
		return -2;
	}
	return SUCCESS;
}		

//RUNV3\AlarmRun\AlarmRun.cpp
error_code _os_makdir(char *name, u_int32 mode, u_int32 perm, ...)
{
	//printf("\n関数;_os_makdir \n");
	return SUCCESS;
}
					
//RUNV3\NS_Launch\NS_Launch.c
//RUNV3\NS_Launch\NS_StartDataTrace.c
//RUNV3\NS_Launch\NS_StartPlcMon.c
//RUNV3\NS_Launch\NS_StartRun.c
error_code _os_wait(process_id *child_id, status_code *status)					
{
	//printf("\n関数;_os_wait \n");
	return SUCCESS;
}

//RUNV3\NS_Launch\NS_Launch.c
//TrendProc\TrendMain\Init.cpp
//TrendProc\TrendMain\Term.cpp
//WINEMUV3\CloseHandle.c
//WINEMUV3\CreateEvent.c
error_code _os_ev_delete(char *name)
{
	//printf("\n関数;_os_delete \n");
	return SUCCESS;
}					

//RUNV3\NS_Launch\NS_StartDataTrace.c
//RUNV3\NS_Launch\NS_StartPlcMon.c
//RUNV3\NS_Launch\NS_StartRun.c
error_code _os_exec(
					u_int32 (*func)(), 
					u_int32 priority, 
					u_int32 pathcnt,
					void *modname, 
					char **argv, 
					char **envp, 
					u_int32 datasize, ...)
{
	//printf("\n関数;_os_exec \n");
	return SUCCESS;
}					

//RUNV3\NS_Launch\NS_StartDataTrace.c
//RUNV3\NS_Launch\NS_StartPlcMon.c
//RUNV3\NS_Launch\NS_StartRun.c
//RUNV3\Run\CheckMem.cpp
error_code _os_gprdsc(process_id procid, void *buffer, u_int32 *count)
{
	//printf("\n関数;_os_gprdsc \n");
	return SUCCESS;
}

//RUNV3\NS_Launch\NS_StartPlcMon.c
//WINEMUV3\CloseHandle.c
//WINEMUV3\DataMod\LoadCnvTbl.cpp
error_code _os_load(
					char *mod_name, 
					mh_com **mod_head, 
					void **mod_exec, 
					u_int32 mode,
					u_int16 *type_lang, 
					u_int16 *attr_rev, 
					u_int32 color)
{
	//printf("\n関数;_os_load \n");
	return SUCCESS;
}

//TrendProc\TrendMain\Init.cpp
//WINEMUV3\SetTimer.c
error_code _os_alarm_cycle(alarm_id *alrm_id, signal_code signal, u_int32 time)
{
	//printf("\n関数;_os_alarm_cycle \n");
	return SUCCESS;
}

//WINEMUV3\CreateEvent.c
error_code _os_ev_info(event_id ev_id, u_int32 size, void *buffer)	//X86
{
	//printf("\n関数;_os_ev_info \n");
	return SUCCESS;
}

//WINEMUV3\SetLocalTime.c
error_code _os_setime(time_t time)
{
	//printf("\n関数;_os_setime \n");
	return SUCCESS;
}

//WINEMUV3\RegisterClass.c
error_code _os_sigrs(u_int32 signals)
{
	//printf("\n関数;_os_sigrs \n");
	return SUCCESS;
}

int _ev_link (const char *)
{
	//printf("\n関数;_ev_link \n");
	return 0;
}
int _ev_unlink (int)
{
	//printf("\n関数;_ev_unlink \n");
	return 0;
}

//_os_datmod(),_os_link()の共通処理分離
static void* CommDMFunc(const char* name, int flag, off_t length)
{
	int		fd;
	int 	error;
	struct stat stat;
	void* 	addr;
	char 	memname[PATH_MAX+1];
	uid_t 	id;	
#ifdef NB_V1	//デバック用
	char	memPath[255];
#endif		
	
	umask( 0 );
	
	id = getuid();
	snprintf(memname, sizeof(memname), "%s-%d", name,id );
	
#ifdef NB_V1	//暫定
	sprintf(memPath,"/%s",memname);
	fd = shm_open(memPath, flag, 0666);
	TRACE19(("memPath(CommDMFunc): %s,flag:%d\n", memPath,flag));
#else
	fd = shm_open(memname, flag, 0666);
#endif	
    if (-1 == fd) {
		TRACE16(("errno=%d\n" , errno));
		perror("shm_open failed");
	    return NULL;
        //exit(EXIT_FAILURE);
    }
	
	switch (flag) {
		case (O_RDWR | O_CREAT):
			error = ftruncate(fd, length);
			if (-1 == error) {
		        perror("ftruncate failed");
		        exit(EXIT_FAILURE);
		    }
		    break;
		case O_RDWR:
			error = fstat(fd, &stat);
		    if (-1 == error) {
		        perror("fstat failed");
		        exit(EXIT_FAILURE);
		    }
		    length = stat.st_size;    /* 全体のサイズ (バイト単位) */	
	    	break;
	    default:
	    	assert(0);
	    	break;
	}

	TRACE19(("mmap:length: %d,fd:%d\n", length,fd));
	addr = mmap(NULL, length, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	if (MAP_FAILED == addr) {
        perror("mmap failed");
        exit(EXIT_FAILURE);
    }   
//==================================================
//[NSV3 Porting] : to close opened shared memory
//==================================================
#ifdef _LINUX
     close(fd);
#endif
    return addr;
}
error_code _os_send(u_int32 proc_id,int signl)
{
	kill(proc_id,SIGUSR1);
#ifdef NB_V1 //暫定 ：6.6のツールチェイン対応 戻り値があるのにreturnしていない
	return (error_code)0;
#endif
	}
