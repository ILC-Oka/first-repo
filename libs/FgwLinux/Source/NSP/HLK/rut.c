#include <pthread.h>
#include <semaphore.h>
#include <termios.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <sys/file.h>
#include <unistd.h>

#if defined(DEBUG_RUT)
	#define	DBGP(a)		printf	a
#else
	#define	DBGP(a)
#endif

extern int ioctl (int __fd, unsigned long int __request, ...) __THROW;

//	SendCommandToRut
//	RecvCommandFromRut
//	RecvResponseFromRut

//	int tcgetattr(int fd, struct termios *termios_p);
//	int tcsetattr(int fd, int optional_actions, const struct termios *termios_p);

#define		RUT_RBUFSZ		4096

typedef struct {
	int					fd;
	struct termios		tio;
	int					spd;
	int					daw;
	int					stw;
	int					par;

	int					rlen;
	int					usec;
	short				loop;
	short				ignore;
	char				dev[16];
	char				rbuf[RUT_RBUFSZ];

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

RUT_INFO		gRUT;

char* rut_rbuf(void){
	return	gRUT.rbuf;
}

int rut_timeAbyte(int blen, int baudrate){
	int usec = 100;

	if ( baudrate > 0 )
		usec = blen * 1000 * 1000 / baudrate;

//	DBGP(("rut_timeAbyte: baud=%d, timeAbyte=%d\n", baudrate, usec ));
	return	usec;
}

//------------------------------------------------------
int rut_comm_open(void)
{
	// open COMM port
	gRUT.fd = open( gRUT.dev, O_RDWR );
	if ( gRUT.fd < 0 ){
		char err_msg[] = "open error: COMM\n";
		write(2, err_msg, sizeof( err_msg ) );
		return	-1;
	}

	// Acquire non-blocking exclusive lock
	if(flock(gRUT.fd, LOCK_EX | LOCK_NB) == -1) {
		char warn_msg[] = "warning: cannot get non-blocking exclusive lock\n";
		write(2, warn_msg, sizeof( warn_msg ) );
	}

	cfsetspeed( &(gRUT.tio), gRUT.spd );
	tcsetattr( gRUT.fd, TCSAFLUSH, &(gRUT.tio) );

	return	gRUT.fd;
}

// send message
int rut_send(char* ptr, int len){
	int ret = 0;

	if ( ! ptr )
		return	-1;

#if defined(DEBUG_RUT_SEND)
	if ( len > 2 ){
		char	led[3] = { ']', 0x0D, 0x0A };
		write(1, "rutS:[", 6 );
		write(1, ptr, len - 1 );
		write(1, led , 3 );
	}else{
		DBGP(("rutS:=%d.", len ));
	}
#endif

	if ( len > 0 ){
		ret = write( gRUT.fd, ptr, len );
	}

	return	ret;
}

int rut_comm_close(void){
	flock(gRUT.fd, LOCK_UN);

	return	close( gRUT.fd );
}

//------------------------------------------------------
int rut_existRcvT(int usec){
//	int ret;
	struct timeval	tv;
	fd_set			rfds;

	tv.tv_sec = 0;
	tv.tv_usec = usec;

	memset( &rfds, 0, sizeof(fd_set) );
	FD_SET( gRUT.fd, &rfds );

	// wait for a read event.
//	ret = 
		select( gRUT.fd+1, &rfds, NULL, NULL, &tv );
	// if ret >  0 then, R/W/E event happens.
	// if ret == 0 then, timeout happens.
	// if ret <  0 then, another signal or error is detected.
	return	FD_ISSET( gRUT.fd, &rfds );
}

// receiving after checking exitRcv() and with checking timeout
int rut_recvT(int usec){
	int len;

#if defined(SWAY_CANONICAL_MODE)
	//カノニカルモード
	// カノニカルモードの方が低負荷と見込まれたが、非カノニカルモード4%に対し、カノニカルモード40%
	len = read(gRUT.fd, gRUT.rbuf + gRUT.rlen, 140 );
	gRUT.rlen += len;
#else
	//非カノニカルモード
//	DBGP(("rut_rT=%d", gRUT.rlen ));
	do{
		len = read(gRUT.fd, gRUT.rbuf + gRUT.rlen, 140 );
//		DBGP(("+%d", len ));
		gRUT.rlen += len;
		if ( gRUT.rlen > (RUT_RBUFSZ - 140) ) {
			break;
		}
	}while( rut_existRcvT( usec ) );
#endif

//	DBGP(("=%d!\n", gRUT.rlen ));
	return	gRUT.rlen;
}

void rut_rFlush(void){
	gRUT.rlen = 0;
}

void rut_ignore(int sw){
	gRUT.ignore = sw;
}

//------------------------------------------------------

int rut_start(int nNo, int spd, int daw, int stw, int par )
{
	int		blen = 1 + 7 + 1 + 1;

	// device name: ttyS# (# == "Sway -n #" in command line)
#ifdef NB_V1//暫定対応(sd.nDeviceNoは0始まりでttySのファイル名も0始まりなので1+は不要)
	sprintf( gRUT.dev, "/dev/ttyS%d", nNo );
#else	
	sprintf( gRUT.dev, "/dev/ttyS%d", 1 + nNo );
#endif
	DBGP(("port=[%s:%d,%d,%d,%c]\n", gRUT.dev, spd, daw, stw, par));

	// 通信速度
	switch( spd ){
	case 115200: gRUT.spd = B115200;	break;
	case  57600: gRUT.spd = B57600;		break;
	case  38400: gRUT.spd = B38400;		break;
	default:
	case  19200: gRUT.spd = B19200;	spd = 19200;	break;
	case   9600: gRUT.spd = B9600;		break;
	case   4800: gRUT.spd = B4800;		break;
	case   2400: gRUT.spd = B2400;		break;
	case   1200: gRUT.spd = B1200;		break;
	}

	// set COMM attrubutes
	gRUT.tio.c_cc[VTIME] = 0;		// 文字間待ち時間：設定単位は0.1秒単位
	gRUT.tio.c_cc[VMIN] = 0;		// 最小文字数：これ以下では受信完了までブロックする
									// VTIME=0 && VMIN = 0 ならブロックされず、すぐ戻ってくる

#if defined(SWAY_CANONICAL_MODE)
	gRUT.tio.c_cflag  = (CREAD | CLOCAL | ICANON);
#else
	gRUT.tio.c_cflag  = (CREAD | CLOCAL);
#endif

	// データビット幅
	if ( daw == 8 ){
		gRUT.tio.c_cflag  |= CS8;
		blen += 1;
	}else{
		gRUT.tio.c_cflag  |= CS7;
	}

	// ストップビット幅
	if ( stw == 2 ){
		gRUT.tio.c_cflag  |= CSTOPB;	// ストップビットを２ビット幅にする(無指定は１ビット幅)
		blen += 1;
	}	

	// パリティビット指定
	if ( par == 'E' ){
		gRUT.tio.c_cflag  |= PARENB;				//偶数パリティ
	}else if ( par == 'O' ){
		gRUT.tio.c_cflag  |= (PARENB | PARODD);		//奇数パリティ
	}else{
		blen -= 1;									//無指定はパリティなし
	}

	// １バイト受信時間幅
	gRUT.usec = rut_timeAbyte( blen, spd );

	//Open COMM port
	return	rut_comm_open();
}

