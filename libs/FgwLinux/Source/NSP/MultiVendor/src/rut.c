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
#include <linux/serial.h>
#include <debug_p.h>


extern int	gDeviceNo;
extern void *rut_thread(void *arg);

typedef struct {
	int					fd;
	struct termios		tio;
	struct serial_rs485	rs485;

	int					para_spd;
	int					para_wid;
	int					para_stp;
	int					para_par;

	int					rlen;
	int					usec;
	short				loop;

	char				dev[16];
	char				rbuf[1024];

	pthread_t			tid;
	pthread_attr_t		tattr;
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

RUT_INFO*		rut;
RUT_INFO		gRUT;


char* rut_rbuf(void){
	return	gRUT.rbuf;
}

int rut_timeAbyte( int baudrate ){
	int usec = 100;

	if ( baudrate > 0 )
		usec = 11 * 1000 * 1000 / baudrate;

	DBGP(("rut_timeAbyte: baud=%d, timeAbyte=%d\n", baudrate, usec ));
	return	usec;
}

int rut_baudrate(void)
{
	int		spd;

	// COMM attribute: baudrate
	switch( gRUT.para_spd ){
	default:
	case 115200: spd = B115200;	break;
	case  57600: spd = B57600;	break;
	case  38400: spd = B38400;	break;
	case  19200: spd = B19200;	break;
	case   9600: spd = B9600;	break;
	case   4800: spd = B4800;	break;
	case   2400: spd = B2400;	break;
	}

	return	spd;
}

void rut_set_baud(void)
{
	int	spd = rut_baudrate();

	gRUT.usec = rut_timeAbyte( gRUT.para_spd );
	DBGP(("CP:%s %d spd=%d\n",__FILE__,__LINE__, spd));
	cfsetspeed( &(gRUT.tio), spd );
}

void rut_set_attr(void)
{
	// set COMM attrubutes
	gRUT.tio.c_cflag |= (CREAD | CLOCAL);	// 受信有効 //modified

	// COMM attribute: data bit width
	if ( gRUT.para_wid )
		gRUT.tio.c_cflag |= CS8;
	else
		gRUT.tio.c_cflag |= CS7;

	// COMM attribute: parity
	if ( 2 == gRUT.para_par )			//modified
		gRUT.tio.c_cflag |= PARENB;
	else if ( 1 == gRUT.para_par )	//modified
		gRUT.tio.c_cflag |= (PARENB | PARODD);
	else if ( 3 == gRUT.para_par )	//modified
		gRUT.tio.c_cflag |= CMSPAR;

	// COMM attribute: stop bit width
	if ( gRUT.para_stp )
		gRUT.tio.c_cflag |= CSTOPB;

	tcsetattr( gRUT.fd, TCSAFLUSH, &(gRUT.tio) );
}

#define		__TIOCMGET		0x5415
#define		__TIOCMSET		0x5418
#define		__TIOCM_RTS		0x04
#define		__TIOCM_CTS		0x20

//set CTS signal
void rut_set_CTS(int sta)
{
	int		arg;

	ioctl(gRUT.fd, __TIOCMGET, &arg);

	if ( sta ){
		arg |=  __TIOCM_CTS;
	}else{
		arg &= ~__TIOCM_CTS;
	}

	ioctl(gRUT.fd, __TIOCMSET, &arg);	
}

//get RTS signal
int rut_get_RTS(int sta)
{
	int		arg;

	ioctl(gRUT.fd, __TIOCMGET, &arg);

	return	arg & __TIOCM_RTS;
}

int rut_setRS485flag(int sw)
{
	if ( sw )
		gRUT.rs485.flags = SER_RS485_ENABLED | SER_RS485_RTS_ON_SEND;
	else
		gRUT.rs485.flags = 0;

	return	ioctl( gRUT.fd, TIOCSRS485, &gRUT.rs485 );
}

static void set_fl(int fd, int flags) {
	int val;

	if ((val = fcntl(fd, F_GETFL, 0)) < 0) {
		fprintf(stderr, "fcntl F_GETFL error");
		return;
	}

	val |= flags;  /* turn on flags */

	if (fcntl(fd, F_SETFL, val) < 0) {
		fprintf(stderr, "fcntl F_SETFL error");
	}
}

int rut_comm_open(void)
{
	// open COMM port
	gRUT.fd = open( gRUT.dev, O_RDWR );
	if ( gRUT.fd < 0 ){
		fprintf(stderr,"open error: COMM\n");
		return	-1;
	}

	set_fl( gRUT.fd, O_NONBLOCK );

	// Acquire non-blocking exclusive lock
	if(flock(gRUT.fd, LOCK_EX | LOCK_NB) == -1) {
		fprintf(stderr,"warning: cannot get non-blocking exclusive lock\n");
	}

	gRUT.tio.c_cflag = 0;//modified
	rut_set_baud();
	rut_set_attr();
	rut_set_CTS(1);

	return	gRUT.fd;
}

// send message
int rut_send(unsigned char* ptr, int len){
	int ret = 0;

	if ( len > 0 ){
		DBGP(("rut_send: len=%d\n", len ));
#ifdef RUT_DUMP
		printf("CP:%s %d len=%d\n",__FILE__,__LINE__, len);
		{
			int i;
			for (i = 0; i < len; ++i)
			{
				printf("%02X",ptr[i]);
			}
			printf("\n");
		}
#endif
		ret = write( gRUT.fd, ptr, len );
	}

	return	ret;
}

// send BRAKE
int rut_sendBrake(void){
	return	tcsendbreak( gRUT.fd, 0 );
}

int rut_comm_close(){
	return	close( gRUT.fd );
}

//------------------------------------------------------
int rut_existRcvT(int sec, int usec){
//	int ret;
	struct timeval	tv;
	fd_set			rfds;

	tv.tv_sec = sec;
	tv.tv_usec = usec;

	memset( &rfds, 0, sizeof(fd_set) );
	FD_SET( gRUT.fd, &rfds );

	// wait for a read event.
	select( gRUT.fd+1, &rfds, NULL, NULL, &tv );
	return	FD_ISSET( gRUT.fd, &rfds );
}

// check byte by byte
// the laps of transmitting one byte on 115200bps is about 96us
// Maybe the wait time should be changed by the baudrate
int rut_existRcv(void){
	return	rut_existRcvT( 0, gRUT.usec );
}

// receiving after checking exitRcv() and with checking timeout
int rut_recvOne(char* ch){
	int len;

	if ( ch == NULL )
		return	0;

	do{
		len = read(gRUT.fd, ch, 1 );
	}while( rut_existRcv() && (len == 0) );

	DBGP(("rut_recvOne:len=%d:ch=0x%02X\n", len, *ch ));
	return	len;
}

// receiving without checking exitRcv() before
int rut_recv(void){
	while( rut_existRcv() ){
		int len;
		len = read(gRUT.fd, gRUT.rbuf + gRUT.rlen, 256 );
		gRUT.rlen += len;
	}

	DBGP(("rut_recv:len=%d!\n", gRUT.rlen ));

#ifdef RUT_DUMP
	if ( gRUT.rlen > 0 ){
		int i;
		for (i = 0; i < gRUT.rlen; ++i)
		{
			printf("%02X",gRUT.rbuf[i]);
		}
		printf("\n");
	}
#endif

	return	gRUT.rlen;
}

int rut_rlen(void){
	return	gRUT.rlen;
}


void rut_rFlush(void){
	gRUT.rlen = 0;
}

//------------------------------------------------------

#ifdef USE_RUT_THREAD
void *rut_thread(void *arg)
{
	// loop
	// Wait message from COMM port
	// Wait massgeg from App
	gRUT.loop = 1;

	do{
		if ( rut_existRcv() ){
			rut_recv();
		}
	}while ( gRUT.loop );

	DBGP(("rut_thread(): terminated !!!\n"));
	pthread_join( gRUT.tid, NULL);
	//Close COMM port
	return	NULL;
}

int rut_thread_start(void){
	int	ret;

	// Launch the RUT thread
	pthread_attr_init( &(gRUT.tattr) );
	DBGP(("rut_thread_start: create thread\n"));
	ret = pthread_create( &(gRUT.tid), &(gRUT.tattr), rut_thread, arg);
	DBGP(("rut_thread_start: pthread_create: ret=%d\n", ret ));
	return	ret;
}

void rut_thread_term(void){
	gRUT.loop = 0;
}

#endif

int rut_param(int baudrate, int width, int stopwidth, int parity)
{
	if ( gRUT.para_spd != baudrate ){
		int	spd;

		gRUT.para_spd = baudrate;

		spd = rut_baudrate();
		cfsetspeed( &(gRUT.tio), spd );
	}

	if (	(gRUT.para_wid != width)
		||	(gRUT.para_stp != stopwidth)
		||	(gRUT.para_par != parity)
	){
		gRUT.para_wid = width;
		gRUT.para_stp = stopwidth;
		gRUT.para_par = parity;

		tcsetattr( gRUT.fd, TCSAFLUSH, &(gRUT.tio) );
	}

	return	0;
}

int rut_start(int baudrate, int width, int stopwidth, int parity)
{
	int ret;

	// set RUT_INFO
	memset( &gRUT, 0, sizeof(gRUT) );

#ifdef NB_V1//暫定対応
	sprintf( gRUT.dev, "/dev/ttyS%d", gDeviceNo );
#else
	sprintf( gRUT.dev, "/dev/ttyS%d", 1 + gDeviceNo );
#endif

	gRUT.para_spd = baudrate;
	gRUT.para_wid = (width == 8) ? 1 : 0;
	gRUT.para_stp = (stopwidth == 2) ? 1 : 0;
	if ( parity == 'E' ){
		gRUT.para_par = 2;	//偶数パリティ
	}else if ( parity == 'O' ){
		gRUT.para_par = 1;	//奇数パリティ
	}else if ( parity == 'S' ){
		gRUT.para_par = 3;	//マーク(パリティビットを常に１)
	}else{
		gRUT.para_par = 0;	//パリティなし
	}

	DBG_CP
	DBGP(("baudrate=%d\n",gRUT.para_spd));
	DBGP(("width=%d\n",gRUT.para_wid));
	DBGP(("stopwidth=%d\n",gRUT.para_stp));
	DBGP(("parity=%d\n",gRUT.para_par));

	//Open COMM port
	rut_comm_open();

#ifdef USE_RUT_THREAD
	ret = rut_thread_start();
#else
	ret = 0;
#endif

	return	ret;
}

