/*
 *	(c) Copyright OMRON Corporation 1998
 *		All Rgihts Reserved
 */

#include <unistd.h>
#include <sys/sem.h>
#include <Fgw/FgwError.h>
#include "FgwSyncObj.h"
#include <malloc.h>
#include <sched.h>

//==================================================
//	MONITOR Sync Object
//==================================================
//-----------------------------------
int FgwSyncObj_getKeyFromFile(
	char* filePath
	)
{
	return ftok( filePath, 1 );
}
//-----------------------------------
pFgwSyncObj FgwSyncObjMonitor_open(
	int key
	)
{
	pFgwSyncObj sync;
//	int semid;

	sync = (pFgwSyncObj)calloc(1, sizeof(tFgwSyncObj));
	if ( sync == NULL )
	{
		mFgwError_pushOsError();
		return NULL;
	}

	CHECKPOINT
	//----- semaphore get -----
	sync->semaphore = semget( key, 1, 0666|IPC_CREAT|IPC_EXCL);
	if ( sync->semaphore  == -1 )
	{
		CHECKPOINT
		if ( errno == EEXIST )
		{
			CHECKPOINT
			sync->semaphore = semget( key, 1, 0666);
			{
				struct semid_ds seminfo;
				union semun
				{
					int val;
					struct semid_ds *buf;
					unsigned short int *array;
					struct seminfo *__buf;
				} arg;
				enum {maxRetry = 10};
				int count;
				arg.buf = &seminfo;
				for(count = 0;count < maxRetry;count++)
				{
					int ret;
CHECKPOINT
					ret = semctl(sync->semaphore, 0, IPC_STAT, arg);
#if 0
					printf(
						"ret:%d, errno:%d, Pid:%4d semId:%6d otime:%d ctime%d\n",
						ret,
						errno,
						getpid(),
						sync->semaphore,
						arg.buf->sem_otime,
						arg.buf->sem_ctime
					);
#endif
#if 0	//ALGO
					if ( arg.buf->sem_otime != 0 )
					{
						return sync;
					}
					sleep(1);
#else
					if ( ret == 0 )
					{
						return sync;
					}
#endif //0
#ifdef NB_V1
					sleep(10);
#endif
				}
			}
		}
		mFgwError_pushPoint();
		free(sync);
		return NULL;
	}
	else
	{
		CHECKPOINT
		//----- set initial value on semaphore ----
		short initval = 1;
		semctl(sync->semaphore, 0, SETALL, &initval);
	}

	return sync;
}
//-----------------------------------
void FgwSyncObjMonitor_delete(
	pFgwSyncObj syncObj
	)
{
	free(syncObj);
}
//-----------------------------------
int FgwSyncObjMonitor_enter(
	pFgwSyncObj syncObj
	)
{
	struct sembuf semb;
	semb.sem_num = 0;
	semb.sem_op = -1;
	semb.sem_flg = SEM_UNDO;
	return semop(syncObj->semaphore, &semb, 1);
}
//-----------------------------------
int FgwSyncObjMonitor_exit(
	pFgwSyncObj syncObj
	)
{
	int	result;
	struct sembuf semb;
	semb.sem_num = 0;
	semb.sem_op = 1;
	semb.sem_flg = SEM_UNDO;

	result = semop(syncObj->semaphore, &semb, 1);
	sched_yield();
	return result;
}

