/****************************************************/
/* @ file: main.cpp									*/
/* @ brief: To handle Buizzer Control			    */
/* @ created on: 2018.10.07							*/
/* @ created by: Agiliad Technologies				*/
/****************************************************/
#include <stdio.h>
#include <signal.h>
#include <fcntl.h>
#include <semaphore.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <sys/time.h>
#include "buzzer.h"
#include <stdlib.h>
#define EXPORT_GPIO "/sys/class/gpio/export"
#define GPIO_DIRECTION "/sys/class/gpio/gpio55/direction"
#define BUZ_OP "/sys/class/gpio/gpio55/value"

struct buz_control
{
	int st=0;	//[NSV3 Porting]:Initialized with 0 to remove the undefined behaviour of $B12,$B13,$B14.
	int sync=0;	//[NSV3 Porting]:Initialized with 0 to remove the undefined behaviour of $B12,$B13,$B14.
};

#define BUZ_ON 1
#define BUZ_ONOFF 2
#define BUZ_OFF 3
#define BUZ_TOUCH 4
#define BUZ_LONG 5
#define BUZ_SHORT 6

sem_t *semaphore;

long long current_timestamp() {
	struct timeval te;
	gettimeofday(&te, 0); // get current time
	long long milliseconds = te.tv_sec*1000LL + te.tv_usec/1000; // calculate milliseconds
	// printf("milliseconds: %lld\n", milliseconds);
	return milliseconds;
}

void _SLEEP(unsigned long dwMilliseconds)
{
	struct timeval val;

		val.tv_sec = dwMilliseconds / 1000;
		val.tv_usec = (dwMilliseconds * 1000)%(1000*1000) ;

		// �w�肵�����ԁASleep������
		select( 0, NULL, NULL, NULL, &val );
}
int main()
{
	long long cur_stmp;
	int id;
	char 	memname[255];
	struct stat stat;
	void *addr;
	int fd;
	int length;
	buz_control *ptr;
#ifndef NB_V1//暫定対応(fpを使用していないwarning回避)	
	FILE *fp;
#endif
	int flag=0;
	semaphore=sem_open("BUZ_SEMA",O_CREAT);
	if (semaphore == SEM_FAILED)
		printf("sem_open failed------------------->\n");

id = getuid();
	snprintf(memname, sizeof(memname), "%s-%d", "SHM_BUZZER",id );
fd=shm_open(memname,O_RDWR,0666);

if(fd == -1)
{
	printf("shm open failed");
}

fstat(fd,&stat);

length = stat.st_size;

addr  = mmap(NULL, length, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	ptr=(buz_control *)addr;
while(1)
{

	sem_wait(semaphore);

here1:

		switch((ptr->st))
		{
		case BUZ_ON:
			ptr->sync = 0;
			buzzerOn();
			break;

		case BUZ_OFF:
			ptr->sync = 0; //[NSV3 Porting]: Added to remove behaviour of disabling buzzer sound
			buzzerOff();
			ptr->st=0;
			ptr->sync = 1;//[NSV3 Porting]: Added to remove behaviour of disabling buzzer sound
			break;

		case BUZ_SHORT:
			ptr->sync = 0;
			while(1)
			{
				if((ptr->st)!=BUZ_SHORT)
					break;
				buzzerOn();

				usleep(500000);

				buzzerOff();

				usleep(500000);
			}
			break;
		case BUZ_LONG:
			ptr->sync = 0;
			cur_stmp	=	current_timestamp();

			while(1)
			{
				_SLEEP(5);
				if(ptr->st != BUZ_LONG)
					break;

				if(current_timestamp() - cur_stmp	<=	1000)
				{
					if(flag)
						continue;
					buzzerOn();
					flag=1;
				}
				else if(current_timestamp() - cur_stmp < 2000)
				{
					if(!flag)
						continue;
					buzzerOff();
					flag=0;
				}
				else
				{
					cur_stmp	=	current_timestamp();
				}

			}
			flag=0;

			break;
		case BUZ_TOUCH:
			ptr->sync = 0;
			buzzerOn();
			for(int i= 0 ; i<10 ; i++){

				if(ptr->st != BUZ_TOUCH ){
					goto here1;
				}

				_SLEEP(10);

			}

			if(ptr->st == BUZ_TOUCH ){
			ptr->st=0;    //[NSV3 Porting]: Added to remove double beep sound of buzzer
			}

			buzzerOff();
			ptr->sync = 1;
			break;

		default:
			break;

		}
	}
}





