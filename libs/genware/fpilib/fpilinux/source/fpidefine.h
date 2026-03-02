#ifndef	_FPIDEFINE_H
#define	_FPIDEFINE_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <time.h>
#include <sys/time.h>
#include <signal.h>
#include <pthread.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned long GUInt32;
typedef unsigned short GUInt16;
typedef unsigned char GUInt8;

typedef signed long GInt32;
typedef signed short GInt16;
typedef signed char GInt8;
	
#define G_TRUE 1
#define G_FALSE 0

/* -------------------------------- */
/* プロセス同期用変数郡             */
/* -------------------------------- */
typedef struct tagFPITaskInfo {
    GInt16			nEventCount;		/*!< キューに格納されているイベント数 */ 
	pthread_mutex_t	mutexEventQueue;	/*!<  */
	pthread_mutex_t	mutexEventFlag;		/*!< イベントキュー操作用ミューテックスフラグ*/
	pthread_cond_t	condEventFlag;		/*!< */
} FPITaskInfo;


#ifdef __cplusplus
}
#endif	

#endif	/* _FPIDEFINE_H */