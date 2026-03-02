#include "PerformanceTimer.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <time.h> 
#include <sys/time.h>

static struct timespec tpBuf[8]; 
static short nTimerCount = 0;

void GetMilliSec(const char *location)
{    
//	int error;
//
//	error = clock_gettime(CLOCK_REALTIME, &tpBuf[nTimerCount]);
// 	if (EFAULT  == error || EINVAL == error || EPERM == error)
// 	{
//       perror("clock_gettime failed");
//       exit(EXIT_FAILURE);
// 	}
//
//	nTimerCount++;
//
//	if(0 == strcmp("End", location))
//	{
//		FILE *fp;
//		int i;
//		unsigned msec;
//
//		fp = fopen("times.txt","a+");
//	 	if (NULL == fp)
//	 	{
//	 		perror("fopen");
//	 		exit(1);
//	 	}
//
//		for(i=0;i<nTimerCount;i++)
//		{
//			msec = (tpBuf[i].tv_nsec / (1000*1000));
//			fprintf(fp, " %d  %08d.%03d s\n", i+1, tpBuf[i].tv_sec, msec);
//			printf(" %d  %08d.%03d s\n", i+1, tpBuf[i].tv_sec, msec);
//		}
//		nTimerCount = 0;
//		fclose(fp);
//		fp = NULL;
//	}
}
