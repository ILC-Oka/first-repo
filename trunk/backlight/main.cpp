/*
 * @ file: main.cpp
 * @ brief: To handle Brightness Control
 * @ created on: 2018.08.08
 * @ created by: Agiliad
 */
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/stat.h>        /* For mode constants */
#include <fcntl.h>
#include <signal.h>
#include <unistd.h>
#include <stdint.h>
#include "nsv3api.h"
#define PATH "/sys/class/backlight/backlight/brightness"    //sysfs file path for brightness
#define shm_name "BRIGHT_MEM" // shared memory name as created by Makedatamod

extern "C" void setBacklight200( uint8_t brightness );
#define PRINTF(p)	p

typedef unsigned short u_int16;
typedef unsigned int u_int32;

typedef struct _DMOD_BKL_LED {
	u_int16 method;       //3-Level or 32-Level
	u_int16 value;         //backlight change value
	u_int32 proc_id;       //process id
} DMOD_BKL_LED;

#define MAX_BRIGHT 32
unsigned short const backlight_val[MAX_BRIGHT] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
		12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29,
		30, 31 };


#define		BKL_LED_BRIGHT_HIGH		31
#define		BKL_LED_BRIGHT_MID		24
#define		BKL_LED_BRIGHT_LOW		19

//For 3-step
#define		ZHW_CK_H_BRT			4
#define		ZHW_CK_M_BRT			3
#define     ZHW_CK_M2_BRT           2
#define		ZHW_CK_L_BRT			1
#define     ZHW_CK_OFF_BRT          0

#define		STEP_03                1
#define		STEP_32				   2
#define		STEP_200			   3

#define     PATH_MAX               255

void sig_catch(int sig) {
	printf("signal received\n");
}

int main() {

	uint8_t brightness = 0;
	(void) signal(SIGUSR1, sig_catch);

	char 	memname[PATH_MAX+1]={0};

	uid_t 	id;

	DMOD_BKL_LED *ptr;

	void * addr;

	struct stat stat;

	int fd, length, err;

     //get user id
	id = getuid();
	snprintf(memname, sizeof(memname), "%s-%d", shm_name,id );

	fd = shm_open(memname, O_RDWR, 0666); //open shared memory
	if (fd == -1)
	{
		PRINTF(printf("shmopen failed\n"));
		exit(EXIT_FAILURE);
	}

	err = fstat(fd, &stat);          //file stats
	if (err == -1)
	{
		printf("fstat failed\n");
		exit(EXIT_FAILURE);
	}
	length = stat.st_size;

	//map shared memory to process
	addr = mmap(NULL, length, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	if (MAP_FAILED == addr) {
		PRINTF(printf("mmap failed\n"));
		exit(EXIT_FAILURE);
	}

	ptr = (DMOD_BKL_LED *) addr;
	//process id of current process
	ptr->proc_id = getpid();

	while (1) {

		pause();

		// 3-level brightness
		if ((ptr->method) == STEP_03) {

			switch(ptr->value)
			{

				case 4:
					brightness = BKL_LED_BRIGHT_HIGH;
					break;
				case 3:
					brightness = BKL_LED_BRIGHT_MID;
					break;
				case 1:
					brightness = BKL_LED_BRIGHT_LOW;
					break;
				case 0:
					brightness = ZHW_CK_OFF_BRT;
					 break;
				default:
					brightness = BKL_LED_BRIGHT_HIGH;
					break;
			}

			setBacklight(brightness);

		}
		// 32-level brightness
		else if ((ptr->method) == STEP_32) {

			setBacklight(ptr->value - 1);
		}
		else if((ptr->method) == STEP_200)
		{
			setBacklight200((uint8_t)(ptr->value - 1));
		}

	}
}

