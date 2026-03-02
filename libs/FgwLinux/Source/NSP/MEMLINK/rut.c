#include <pthread.h>
#include <semaphore.h>
#include <termios.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <sys/file.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include "rut.h"
#ifdef NB_V1
#include "errmsg.h"
#endif

extern void *rut_thread(void *arg);

//------------------------------------------------------
void wait_ms(int msec){
	struct timeval	tv;

	DBG_LOGP(("MEMLINK: wait_ms msec=%d\n", msec ));
	tv.tv_sec = 0;
	tv.tv_usec = msec * 1000;

	select( 0, NULL, NULL, NULL, &tv );
}
void wait_us(int usec){
	struct timeval	tv;

	tv.tv_sec = 0;
	tv.tv_usec = usec;

	select( 0, NULL, NULL, NULL, &tv );
}
//---------------------------------------------------

RUT_INFO		rut;

char*	rut_rbuf(void){	return	rut.rbuf;		}
int		rut_rlen(void){	return	rut.rlen;		}
void	rut_rFlush(void){		rut.rlen = 0;	}
void	rut_ignore(int sw){		rut.ignore = sw;	}

int rut_timeAbyte( int baudrate ){
	int usec = 100;

	if ( baudrate > 0 )
		usec = 11 * 1000 * 1000 / baudrate;

	printf("rut_timeAbyte: baud=%d, timeAbyte=%d\n", baudrate, usec );
	return	usec;
}

//------------------------------------------------------
int rut_comm_open(void)
{
	int		spd = B115200;
	int		arg;

	// open COMM port
	rut.fd = open( rut.dev, O_RDWR );
	if ( rut.fd < 0 ){
		printf("open error: COMM rut.dev=%s\n", rut.dev );
		return	-1;
	}

	// Acquire non-blocking exclusive lock
	if(flock(rut.fd, LOCK_EX | LOCK_NB) == -1) {
		printf("warning: cannot get non-blocking exclusive lock\n");
	}

	// set COMM attrubutes
	rut.tio.c_cflag  = (CREAD | CLOCAL);	// 受信有効, 7bit, 2bit, even

	// データビット長
	if ( rut.wid ){
		rut.tio.c_cflag  |= CS8;
	}else{
		rut.tio.c_cflag  |= CS7;
	}

	// パリティ
	if ( rut.par == 2 ){		//奇数パリティ
		rut.tio.c_cflag  |= PARENB;
	}else if ( rut.par == 1 ){	//偶数パリティ
		rut.tio.c_cflag  |= (PARENB | PARODD);
	}

	// ストップビット長
	printf("CP:%s %d rut.stp=%d\n",__FILE__,__LINE__, rut.stp);//patch
	if ( rut.stp ){		//２ストップビット
		rut.tio.c_cflag  |= CSTOPB;
	}

	// フロー制御
	if ( rut.flw == 1 ){			// ソフトフロー制御：XON/XOFF制御
		rut.tio.c_cflag  |= (IXON | IXOFF);
	}else if ( rut.flw == 2 ){	// ハードフロー制御
		rut.tio.c_cflag  |= CRTSCTS;
	}

	// 通信速度
	switch( rut.spd ){
	case 115200: spd = B115200;	break;
	case  38400: spd = B38400;	break;
	case  19200: spd = B19200;	break;
	case   9600: spd = B9600;	break;
	case   4800: spd = B4800;	break;
	case   2400: spd = B2400;	break;
	}

	//１バイト分伝送時間
	rut.usec = rut_timeAbyte( rut.spd );

	rut.tio.c_cc[VTIME] = 100;

	cfsetspeed( &(rut.tio), spd );
	tcsetattr( rut.fd, TCSAFLUSH, &(rut.tio) );


#define		__TIOCMGET		0x5415
#define		__TIOCMSET		0x5418
//#define		__TIOCM_RTS		0x04
#define		__TIOCM_RTS		0x20

	//set CTS signal
	ioctl(rut.fd, __TIOCMGET, &arg);
//	arg &= ~__TIOCM_RTS;
	arg |=  __TIOCM_RTS;
	ioctl(rut.fd, __TIOCMSET, &arg);	

	return	rut.fd;
}

// send message
int rut_send(char* ptr, int len){
	int ret = 0;
	if ( len > 0 ){
		printf("rutS=%d!", len );
		ret = write( rut.fd, ptr, len );
	}
	return	ret;
}

int rut_comm_close(void){
	return	close( rut.fd );
}

//------------------------------------------------------
int rut_existRcvT(int usec){
//	int ret;
	struct timeval	tv;
	fd_set			rfds;

	tv.tv_sec = 0;
	tv.tv_usec = usec;

	memset( &rfds, 0, sizeof(fd_set) );
	FD_SET( rut.fd, &rfds );

	// wait for a read event.
		  select( rut.fd+1, &rfds, NULL, NULL, &tv );
//	ret = select( rut.fd+1, &rfds, NULL, NULL, &tv );
	// if ret >  0 then, R/W/E event happens.
	// if ret == 0 then, timeout happens.
	// if ret <  0 then, another signal or error is detected.
	return	FD_ISSET( rut.fd, &rfds );
}

// check byte by byte
// the laps of transmitting one byte on 115200bps is about 96us
// Maybe the wait time should be changed by the baudrate
int rut_existRcv(void){
	return	rut_existRcvT( rut.usec );
}

// receiving after checking exitRcv() and with checking timeout
int rut_recvT(int usec){
	int len;

	do{
		len = read(rut.fd, rut.rbuf + rut.rlen, 256 );
//		printf("rut_recvT:len=%d + %d\n", rut.rlen, len );
		rut.rlen += len;
	}while( rut_existRcvT( usec ) );

	if( rut.rlen ){
		printf("rutT=%d!", rut.rlen );
	}else{
		putchar('^');
	}
	return	rut.rlen;
}

// receiving without checking exitRcv() before
int rut_recv(void){
	while( rut_existRcv() ){
		int len;
		len = read(rut.fd, rut.rbuf + rut.rlen, 256 );
//		printf("rut_recv:len=%d + %d\n", rut.rlen, len );
		rut.rlen += len;
	}

	if( rut.rlen ){
		printf("rutR=%d!", rut.rlen );
	}else{
//		putchar('~');
	}
	return	rut.rlen;
}

//------------------------------------------------------

extern	int		rut_receiver(void);

void *rut_thread(void *arg)
{
	rut.loop = 1;

	do{
		rut_receiver();
	}while ( rut.loop );

	printf("rut_thread(): terminated !!!\n");
	pthread_join( rut.tid, NULL);

	//Close COMM port
	rut_comm_close();

	return	NULL;
}

int rut_thread_start(void){
	int	ret;
	char*	arg[] = { "s", 0 };

	// Launch the RUT thread
	pthread_attr_init( &(rut.tattr) );
	DBG_LOGP(("MEMLINK: rut_start(): create thread\n"));
	ret = pthread_create( &(rut.tid), &(rut.tattr), rut_thread, arg);
	DBG_LOGP(("MEMLINK: rut_start(): pthread_create: ret=%d\n", ret ));
	return	ret;
}

void rut_thread_term(void){
	rut.loop = 0;
}

#ifdef NB_V1
int rut_start(int nPortNo, DWORD spd, BYTE wid, BYTE stp, BYTE par)
{
	DBG_LOGP(("MEMLINK: rut_start 1\n" ));
	sprintf( rut.dev, "/dev/ttyS%d", nPortNo );
#else
int rut_start(int nPortNo, DWORD spd, BYTE wid, BYTE stp, BYTE par, BYTE flw )
{
	DBG_LOGP(("MEMLINK: rut_start 1\n" ));
	sprintf( rut.dev, "/dev/ttyS%d", 1 + nPortNo );
#endif
	DBG_LOGP(("MEMLINK: rut.dev=%s\n", rut.dev ));

	// 通信速度
	rut.spd = spd;

	// データビット長
	rut.wid = (wid == 8) ? 1 : 0;

	// ストップビット長
	rut.stp = (stp == 2) ? 1 : 0;

	// パリティ
	if ( par == 'E' ){
		rut.par = 2;	//偶数パリティ
	}else if ( par == 'O' ){
		rut.par = 1;	//奇数パリティ
	}else{
		rut.par = 0;	//パリティなし
	}

#ifndef NB_V1
	// フロー制御
	rut.flw = flw;
#endif
	rut_comm_open();

	return	rut_thread_start();
}

