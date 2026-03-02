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

#define		RUT_RBUF_SZ		256
typedef struct {
	int					fd;
	struct termios		tio;
	int					bps;						/* 通信速度				*/
	char				datalen;					/* データ長				*/
	char				stopbit;					/* ストップビット		*/
	char				parity;						/* パリティ				*/
	int					rlen;
	int					usec;
	short				loop;
	short				ignore;
	char				dev[16];
	char				rbuf[RUT_RBUF_SZ];
} RUT_INFO;

//------------------------------------------------------
void wait_us(int usec){
	struct timeval	tv;

	tv.tv_sec = 0;
	tv.tv_usec = usec;

	select( 0, NULL, NULL, NULL, &tv );
}
void wait_ms(int msec){
	wait_us( msec * 1000 );
}

//---------------------------------------------------

RUT_INFO		rut;


char* rut_rbuf(void){
	return	rut.rbuf;
}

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
		printf("open error: COMM\n");
		return	-1;
	}

	// Acquire non-blocking exclusive lock
	if(flock(rut.fd, LOCK_EX | LOCK_NB) == -1) {
		printf("warning: cannot get non-blocking exclusive lock\n");
	}

	// set COMM attrubutes
	rut.tio.c_cflag  = (CREAD | CLOCAL);	// 受信有効
	rut.tio.c_cc[VTIME] = 100;

	rut.tio.c_cflag  |= ( rut.datalen == 8) ? CS8 : CS7;	// data bit width : 8 or 7

	if ( rut.parity == 2 )
		rut.tio.c_cflag  |= PARENB;						// parity: even
	else if ( rut.parity == 1 )
		rut.tio.c_cflag  |= (PARENB | PARODD);			// parity: odd

	if ( rut.stopbit == 2 )
		rut.tio.c_cflag  |= CSTOPB;						// stop bit : 2 or 1

	switch( rut.bps ){
	case 115200: spd = B115200;	break;
	case  38400: spd = B38400;	break;
	case  19200: spd = B19200;	break;
	case   9600: spd = B9600;	break;
	case   4800: spd = B4800;	break;
	case   2400: spd = B2400;	break;
	}

	cfsetspeed( &(rut.tio), spd );
	tcsetattr( rut.fd, TCSAFLUSH, &(rut.tio) );

	rut.usec = rut_timeAbyte( rut.bps );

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
		ret = write( rut.fd, ptr, len );
	}
	return	ret;
}

int rut_comm_close(void){
	close( rut.fd );
#ifdef NB_V1 //暫定 ：6.6のツールチェイン対応 戻り値があるのにreturnしていない
	return 0;
#endif
}

//------------------------------------------------------
int rut_existRcvT(int usec){
	int ret;
	struct timeval	tv;
	fd_set			rfds;

	tv.tv_sec = 0;
	tv.tv_usec = usec;

	memset( &rfds, 0, sizeof(fd_set) );
	FD_SET( rut.fd, &rfds );

	// wait for a read event.
	ret = select( rut.fd+1, &rfds, NULL, NULL, &tv );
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
		len = read(rut.fd, rut.rbuf + rut.rlen, 16 );
		rut.rlen += len;
		if ( rut.rlen >= (RUT_RBUF_SZ-16) ){
			break;
		}
	}while( rut_existRcvT( usec ) );

	printf("rut_recvT:len=%d\n", rut.rlen );
	return	rut.rlen;
}

// receiving without checking exitRcv() before
int rut_recv(void){
	while( rut_existRcv() ){
		int len;
		len = read(rut.fd, rut.rbuf + rut.rlen, 16 );
		rut.rlen += len;
		if ( rut.rlen >= (RUT_RBUF_SZ-16) ){
			break;
		}
	}

	if ( rut.rlen ){
		printf("rut_recv:len=%d\n", rut.rlen );
	}

	return	rut.rlen;
}

void rut_rFlush(void){
	rut.rlen = 0;
}

#ifdef NB_V1 //暫定 ：6.6のツールチェイン対応 戻り値があるのにreturnしていない
void rut_ignore(int sw){
#else
int rut_ignore(int sw){
#endif
	rut.ignore = sw;
}

int rut_start(int nPort, int bps, int datalen, int parity, int stopbit)
{
	int		ret = 0;

	sprintf( rut.dev, "/dev/ttyS%d", nPort );

	rut.bps     = bps;
	rut.datalen = datalen;
	rut.parity  = parity;
	rut.stopbit = stopbit;

	//Open COMM port
	rut_comm_open();

	return	ret;
}

