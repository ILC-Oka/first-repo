#define _GNU_SOURCE
#ifdef NB_V1
#include <sched.h>
#endif
#include <pthread.h>
#include <semaphore.h>
#include <termios.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <signal.h>
#include <fcntl.h>
#include <sys/file.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <poll.h>

#include "NtlkUnit.h"
#include "rut.h"
#include "errmsg.h"


#define VNTLKMODE 	12		//VREPRINT	::	NTLink Mode
#define VNTNRESPL 	13		//VDISCARD	::	NTLink1:N cmndResponseMode(L)
#define VNTNRESPH 	14		//VWERASE	::	NTLink1:N cmndResponseMode(H)

#define cRUT_FRAMERCV_WAIT_TIME		5000	// 5 ms
#define cRUT_FRAMERCV_WAIT_SIZE		10		// 10 bytes
#define cRUT_FRAMERCV_POLL_TIME		10000	// 10 ms

#define cNTLINK_RESP_MONITORING_TIME	1000000	// Response Montiring Time = 1000 ms

extern
int ppoll(struct pollfd *fds, nfds_t nfds, 
        const struct timespec *timeout_ts, const sigset_t *sigmask);

extern int		SPMA_SendCommandToApp( char* ptr, int len );
extern int		SPMA_convResoponse(char** msg);

//------------------------------------------------------

RUT_INFO		gRUT;
struct serial_icounter_struct	gICount;

// parity mode
enum 
{
	eRUT_PARITY_ODD = 0,
	eRUT_PARITY_EVEN = 1,
};

// return value of rut_recv_1N()
enum 
{
	eNTLINK_RECV_NO_DATA = 0,
	eNTLINK_RECV_PASS = -1,
	eNTLINK_RECV_ERROR = -2,
	eNTLINK_RECV_PARITY = -3,
	eNTLINK_RECV_INVALID_LEN = -4,
	eNTLINK_RECV_INVALID_HEAD = -5,
	eNTLINK_RECV_TIMEOUT = -6,
	eNTLINK_RECV_UNEXPECTED = -9,
};

#define	isFrameLen2byte(ch)	\
	((gRUT.c_cscj && !(gRUT.C2cmd) && ((ch & 0x8F) != 0x02)) || gRUT.duringT)
//------------------------------------------------------
//Wait precess that is not needed to suspend

// 1ms wait process that can be canceled
// It can be canceled with the rut_awakeW() function.
void wait_msW(void){
	struct timeval	tv;
	fd_set			fds;

	FD_ZERO(&fds);
	FD_SET(gRUT.fdWait, &fds);
	tv.tv_sec  = 0;
	tv.tv_usec = 10000;

#ifdef NB_V1
	/* pipe の read端を監視: rut_awakeW() で即時起床できる。
	 * 通常ファイルは Linux で常に readable のため nfds=0 では select が起床判定として機能しない。 */
	if (select(gRUT.fdWait + 1, &fds, NULL, NULL, &tv) > 0) {
		/* パイプのデータを消費して次回も正しく待てるようにする */
		char buf[1];
		read(gRUT.fdWait, buf, sizeof(buf));
	}
#else
	select( 0, &fds, NULL, NULL, &tv );
#endif
}

// Awake wait_msW()
static inline void rut_awakeW(void){
	char ch = 0;
#ifdef NB_V1
	/* pipe の write端に書き込むことで select が即時起床する */
	write(gRUT.fdWakeW, &ch, 1);
#else
	lseek( gRUT.fdWait, 0, SEEK_SET );
	write( gRUT.fdWait, &ch, 1 );
#endif
}

//initial setting of rut_awakeW()
static void rut_set_wake(void){
#ifdef NB_V1
	/* pipe を使用: 書き込み側(fdWakeW)→読み取り側(fdWait) で select 起床が正しく機能する。
	 * 通常ファイルは Linux で常に readable 扱いになるため select の起床判定として使えない。 */
	int pipefd[2];
	if (pipe(pipefd) < 0) {
		fprintf(stderr, "rut_set_wake: pipe() failed\n");
		return;
	}
	gRUT.fdWait  = pipefd[0];	/* read  end */
	gRUT.fdWakeW = pipefd[1];	/* write end */
#else
	char	pipename[64];
	sprintf( pipename, "/var/fgw/ntlp%d", gRUT.pNo  );
	gRUT.fdWait = open( pipename, O_CREAT | O_RDWR );
#endif
}

//---------------------------------------------------

int rut_timeAbyte( int baudrate ){
	int usec = 100;

	if ( baudrate > 0 ){
		usec = 11 * 1000 * 1000 / baudrate;
		usec += 4;
	}

#ifdef DEBUG_PRINT_PROFILE
	printf( "rut_timeAbyte: baud=%d, timeAbyte=%d\n", baudrate, usec );
#endif

	return	usec;
}

//------------------------------------------------------
int rut_comm_open(void)
{
	// open COMM port
#ifdef NB_V1
	gRUT.fd = open( gRUT.dev, O_RDWR | O_NOCTTY );
#else
	gRUT.fd = open( gRUT.dev, O_RDWR );
#endif
	if ( gRUT.fd < 0 ){
		fprintf(stderr, "NTLK:open dev=%s\n", gRUT.dev );
		fprintf(stderr, "rut_comm_open: open error[%s]\n", gRUT.dev);
		return	-1;
	}

#ifdef NB_V1
	// Initialize termios from current state
	tcgetattr(gRUT.fd, &gRUT.tio);

	//OSの不要な設定（エコーバックなど）を無効にする
	gRUT.tio.c_iflag &= ~(IGNBRK | BRKINT | PARMRK | ISTRIP | INLCR | IGNCR | ICRNL | IXON);
	gRUT.tio.c_oflag &= ~OPOST;
	gRUT.tio.c_lflag &= ~(ECHO | ECHONL | ICANON | ISIG | IEXTEN);
#endif

	// Acquire non-blocking exclusive lock
	if(flock(gRUT.fd, LOCK_EX | LOCK_NB) == -1) {
		fprintf(stderr, "rut_comm_open: Warning: cannot get non-blocking exclusive lock\n");
	}

	// set COMM attrubutes: 81E
	if ( gRUT.goki < 0x10 ){
		// NT Link 1:N :: starting Even parity for receiving Token
		gRUT.parity = eRUT_PARITY_EVEN;
#ifdef NB_V1
		// nt_client.c に合わせる: INPCK(入力パリティチェック)は c_iflag なので c_cflag からは外す
		gRUT.tio.c_cflag  = (CREAD | CLOCAL | CS8 | PARENB);
#else
		gRUT.tio.c_cflag  = (CREAD | CLOCAL | CS8 | PARENB | INPCK);
#endif
		// Non-Blocking mode
		gRUT.tio.c_cc[VMIN] = 0;
#ifdef NB_V1
		gRUT.tio.c_cc[VTIME] = 1; // nt_client.c に合わせる (0.1s wait)
#else
		gRUT.tio.c_cc[VTIME] = 0;
#endif
	}else{
		// NT Link 1:1 :: set Odd parity (No change after that)
		gRUT.parity = eRUT_PARITY_ODD;
#ifdef NB_V1
		gRUT.tio.c_cflag  = (CREAD | CLOCAL | CS8 | PARENB | PARODD);
#else
		gRUT.tio.c_cflag  = (CREAD | CLOCAL | CS8 | PARENB | PARODD | INPCK);
#endif
		// Blocking mode
		gRUT.tio.c_cc[VMIN] = 0;
		gRUT.tio.c_cc[VTIME] = 1;
	}

	// This RS485 rts assert/unassert delay setting is msec order in standard linux tty driver.
	//TODO: It may be necessary to shorten it to about 300us @38400bps (90us @115200bps).
	gRUT.rs485.delay_rts_before_send = 0;	// no delay send
	gRUT.rs485.delay_rts_after_send = 1;	// delay 1 msec after send

#ifdef NB_V1
	// nt_client.c では RS485 ioctl を使用していないため、NB_V1でも無効化する
	// これによりドライバの余計な介入（RTS制御やバッファリング干渉）を防ぐ
#else
	gRUT.rs485.flags =  SER_RS485_ENABLED | SER_RS485_RTS_ON_SEND | SER_RS485_RX_DURING_TX;
	ioctl( gRUT.fd, TIOCSRS485, &gRUT.rs485 );
#endif


	gRUT.tio.c_cc[VNTNRESPL] = 0;		// expire flag of receiving contorl
	gRUT.tio.c_cc[VNTNRESPH] = 0;		// expire ExpectedFrameLen

	gRUT.tio.c_cc[VNTLKMODE] = 'N';		// expire nN_Flag of tty NTLK mode
	tcsetattr( gRUT.fd, TCSAFLUSH, &(gRUT.tio) );
	usleep(1000);

	{
		int		nSpeed;

		switch( gRUT.spd ){
		case 19200:	nSpeed = B19200;	break;
		case 38400:	nSpeed = B38400;	break;
		default:	nSpeed = B115200;	break;
		}

		cfsetspeed( &(gRUT.tio), nSpeed );
	}

	gRUT.tio.c_cc[VNTLKMODE] = 0;		// expire tty NTLK mode
	tcsetattr( gRUT.fd, TCSAFLUSH, &(gRUT.tio) );

	gRUT.usec = rut_timeAbyte( gRUT.spd );
	gRUT.nsec = gRUT.nsec * 1000;

	gRUT.tokenN = 0xD0 | gRUT.goki;
	gRUT.tokenF = 0xD8 | gRUT.goki;
	gRUT.tokenT = 0xB0 | gRUT.goki;
	gRUT.tokenX = 0xB8 | gRUT.goki;

#ifdef NB_V1
	// nt_client.c に合わせる: ブロッキングモードを確実に設定
	{
		int flags = fcntl(gRUT.fd, F_GETFL, 0);
		fcntl(gRUT.fd, F_SETFL, flags & ~O_NONBLOCK);
	}
#endif

	return	gRUT.fd;
}

int rut_comm_close(void){
	close( gRUT.fd );
	close( gRUT.fdWait );
#ifdef NB_V1
	close( gRUT.fdWakeW );
#endif
	return 0;
}

//------------------------------------------------------
// RUT Receive Error Functions
//------------------------------------------------------
static WORD gLastRcvErr = 0x0000;
#define cRUT_RCVERR_PARITY	0x0001
#define cRUT_RCVERR_OVERRUN	0x0002
#define cRUT_RCVERR_FRAME	0x0004
#define mRUT_GET_LAST_RCVERR()	(gLastRcvErr)
#define mRUT_HAS_RCVERR_PARITY	((gLastRcvErr & cRUT_RCVERR_PARITY) != 0)
#define mRUT_HAS_RCVERR_OVERRUN	((gLastRcvErr & cRUT_RCVERR_OVERRUN) != 0)
#define mRUT_HAS_RCVERR_FRAME	((gLastRcvErr & cRUT_RCVERR_FRAME) != 0)

// Get the recieve error count
static int rut_getRcvErrCount(void)
{
	static int prevParityCnt = 0;
	static int prevOverrunCnt = 0;
	static int prevFrameCnt = 0;
	
	ioctl( gRUT.fd, TIOCGICOUNT, &gICount );

	gLastRcvErr = 0x0000;
	if ( prevParityCnt != gICount.parity)
	{
		gLastRcvErr |= cRUT_RCVERR_PARITY;
		prevParityCnt = gICount.parity;
	}
	if ( prevOverrunCnt != gICount.overrun)
	{
		gLastRcvErr |= cRUT_RCVERR_OVERRUN;
		prevOverrunCnt = gICount.overrun;
	}
	if ( prevFrameCnt != gICount.frame)
	{
		gLastRcvErr |= cRUT_RCVERR_FRAME;
		prevFrameCnt = gICount.frame;
	}

#ifdef	DEBUG_RUT
	if ( mRUT_HAS_RCVERR_PARITY ) { DBGPRN_RUTC_ch('/');DBGPRN_RUTC_ch('p'); }
	if ( mRUT_HAS_RCVERR_OVERRUN ){ DBGPRN_RUTC_ch('/');DBGPRN_RUTC_ch('o'); }
	if ( mRUT_HAS_RCVERR_FRAME )  { DBGPRN_RUTC_ch('/');DBGPRN_RUTC_ch('f'); }
#endif

	return	gICount.parity + gICount.overrun + gICount.frame;
}

// Report the first detected receive error position
static inline int rut_detectRcvError(int beforeCnt)
{
	if ( gRUT.rcvErr > 0 )
	{
		// already have detected receive error.
		return 0;
	}

	if ( beforeCnt != rut_getRcvErrCount() )
	{
		gRUT.rcvErr = 1 + gRUT.rlen;
		DBGPRN_RUTC_ch('?');
		DBGPRN_RUTF_C( gRUT.rcvErr );
		DBGPRN_RUTF_ch('?');
		return 1;
	}
	return 0;
}

//------------------------------------------------------

// Wait coming recievable byte until wait time elapsed
// Wait time for a byte is variable with function parameter
static int rut_existRcvW(int nsec){
	struct timespec	tim;
	struct pollfd	fds[1];
	
	tim.tv_sec = 0;
	tim.tv_nsec = gRUT.nsec + nsec;
	fds[0].fd = gRUT.fd;
	fds[0].events = POLLIN;
	fds[0].revents = 0;

	ppoll( fds, 1, &tim, NULL );
	return	(fds[0].revents == POLLIN);
}



// Store normal NTLink command to buffer
// This command will be sent to UART when next my Normal Token
void rut_sendN( int len, char* buf){
	if ( gRUT.cmdLenN )
		return;	// yet another transmit is executed.

	// (cmdLenN: 0 --> !0) uses as a sequential trigger, so memcpy executes before this set 
	memcpy( gRUT.cmdN, buf, len );
	gRUT.cmdLenN = len;
}

// Store Teage NTLink response to buffer
// This response will be sent to UART when next my Teage Token
void rut_sendT( int len, char* buf) {
	if ( gRUT.rspLenT )
		return;	// yet another transmit is executed.

	// (cmdLenT: 0 --> !0) uses as a sequential trigger, so memcpy executes before this set 
	memcpy( gRUT.rspT, buf, len );
	gRUT.rspLenT = len;
}

//------------------------------------------------------
// NT Link 1:N

//**************	It's confusing, but there are two types of PASS
// F1					Pass				issued by PLC
// E0					Pass/NACK			issued by NS
//**************	
// E1 | (goki << 1)		ACK					issued by NS	(NS does not use)
// F0					Initial Token		issued by PLC
// FF					Resp.Timer.Reset	issued by PLC
//**************
// 06					ACK					issued by NS	(Reply for Teage)

#ifdef RUT_8250_DMA_MODE

// set LTLink data frame length to DMA
static void rut_setFrameLen(short expectedFrameLen)
{
	gRUT.tio.c_cc[VNTLKMODE] = 'N';						// tty NTLK mode (quick parity changing)
	gRUT.tio.c_cc[VNTNRESPL] = (expectedFrameLen ^ 0x01);	// Flag of receiving control
	gRUT.tio.c_cc[VNTNRESPH] = (expectedFrameLen >> 8);		// ExpectedFrameLen
	
	//	Since tty driver does not call our modified NTLK function with judging that parameter is not changed,
	//	Invert unused bits, then tty driver call our function.
	gRUT.tio.c_cflag ^= 0x080000;

	tcsetattr( gRUT.fd, TCSANOW, &(gRUT.tio) );
	return ;
}

#endif

// set parity mode: eRUT_PARITY_ODD = 0 | eRUT_PARITY_EVEN = 1
static void rut_setParity(short parity)
{
#ifdef NB_V1
	struct termios tio;
	if (tcgetattr(gRUT.fd, &tio) != 0) {
		perror("tcgetattr");
		return;
	}

	tio.c_cflag &= ~(PARENB | PARODD);
	if (parity == eRUT_PARITY_EVEN) {
		tio.c_cflag |= PARENB;
	} else if (parity == eRUT_PARITY_ODD) {
		tio.c_cflag |= (PARENB | PARODD);
	}
	// eRUT_PARITY_NONE: No bits set

	if (tcsetattr(gRUT.fd, TCSANOW, &tio) != 0) {
		perror("tcsetattr");
	}
	gRUT.parity = parity;
	return;
#else
	gRUT.tio.c_cc[VNTLKMODE] = 'N';				// tty NTLK mode (quick parity changing)
	gRUT.tio.c_cc[VNTNRESPL] = (parity ^ 0x01);	// Flag of receiving control
	gRUT.tio.c_cc[VNTNRESPH] = 0x00;			// ExpectedFrameLen

	//	Parity changing
	gRUT.parity = parity;		//	set parity

	gRUT.tio.c_cflag &= ~(PARENB | PARODD);
	if ( gRUT.parity == eRUT_PARITY_EVEN)
	{
		gRUT.tio.c_cflag |= PARENB;
	}
	else
	{
		gRUT.tio.c_cflag |= PARODD;
	}

	tcsetattr( gRUT.fd, TCSANOW, &(gRUT.tio) );
	return;
#endif
}

// get Expected Frame Length from response message.
static short rut_getRespFrameLen(BYTE*	pRes)
{
	short	frameLen = 0;

	DBGPRN_RUTC_S(("rut_getRespFrameLen: pRes[0]=0x%02X ", pRes[0]));
	//	Receiving 3 byte or later, then frame length is available
	if( isFrameLen2byte(pRes[0]) ) 
	{
		DBGPRN_RUTC_S(("CS/CJ mode: pRes[1]=0x%02X pRes[2]=0x%02X", pRes[1], pRes[2]));
		// CS/CJ mode
		frameLen  = (short)((WORD)pRes[1]) << 8;
		frameLen += (short)((WORD)pRes[2]);
		if ( (frameLen > 0) && (frameLen < 1024) ) 
		{	
			//	ExpectedFrameLen is OK?
			frameLen += 3;	//	add size of [Header(1B)][FrameLen(2B)]
		} 
		else 
		{								
			//	ExpectedFrameLen is invalid
			return -1;
		}
	} 
	else 
	{
		DBGPRN_RUTC_S(("CV mode: pRes[1]=0x%02X", pRes[1]));
		// CV mode
		frameLen = (short)((WORD)pRes[1]);
		if ( frameLen == 0 ) 
		{
			// In CV mode, ( frameLen == 0 ) means that length is 256 byte.
			frameLen = 256;
		}
		frameLen += 2;		//	add size of [Header(1B)][FrameLen(1B)]
	}
	DBGPRN_RUTC_S((": frameLen=%d\n", frameLen));
	return frameLen;
}

/*
 * rut_recv_1N() -- NTLink 1:N フレーム受信
 *
 * 呼び出し元が Odd parity に切り替えた直後に呼ぶ。
 * PLC から 1 フレーム分のデータを受信し完了するまでブロックする。
 *
 * 戻り値:
 *   > 0  : 受信完了。値は受信バイト数
 *   -1   : PASS(0xF1) を受信（PLC が応答を次トークンへ延期）
 *   <= -2: エラー検出（eNTLINK_RECV_* 参照）
 */
static int rut_recv_1N(void)
{
	int		beforeCnt = rut_getRcvErrCount();
	BYTE*	pRes = (BYTE*)(gRUT.rbuf);			//	Recv Buffer pointer
	short	ResL = 0;							//	Expected Frame Length
	short	rdSz = RUT_RCV_SZ;					//	Size to read() at once
	int ret = eNTLINK_RECV_NO_DATA;
	int parityErrIgnored = 0;
#ifndef NB_V1
	int respMonitoringTimer = cNTLINK_RESP_MONITORING_TIME;
#else
	/* NB_V1: clock_gettime ベースの 1 秒タイムアウト。
	 * read() は VTIME=1 (0.1s) 設定のため、データが来なければ 0 を返して
	 * continue し続け、タイムアウト機構がないと永久ループになる。 */
	struct timespec _ts_start, _ts_now;
	clock_gettime(CLOCK_MONOTONIC, &_ts_start);
	const long RECV_TIMEOUT_MS = 1000; /* 1 秒 */
#endif

	while( TRUE )
	{
		int len = 0;

		// ---- フレーム完成チェック (ループ先頭で毎回確認) ----
		// ResL==rlen のとき rdSz=0 になり read(fd,buf,0) が常に 0 を返して
		// 無限ループになるのを防ぐため、ここで早期リターンする。
		if ( ResL > 0 && ResL <= gRUT.rlen )
		{
			if ( ResL < gRUT.rlen )
			{
				gRUT.rlen = ResL;
			}
			return ResL;
		}

#ifndef NB_V1
		// 最大 10ms ポーリング待ち。データなしなら応答監視タイマーを減算。
		if ( !rut_existRcvW( cRUT_FRAMERCV_POLL_TIME * 1000 ) )
		{
			respMonitoringTimer -= cRUT_FRAMERCV_POLL_TIME;
			if (respMonitoringTimer < 0)
			{
				ret = eNTLINK_RECV_TIMEOUT;
				goto ERR_HANDLER;
			}
			continue;
		}
#endif
		// ---- データ読み取り ----
		if( gRUT.rlen < 3 )
		{
			// [ヘッダフェーズ] 先頭3バイトをまとめて読む
			len = read(gRUT.fd, &pRes[gRUT.rlen], (3 - gRUT.rlen) );
			DBG_LOGP(("rut_recv_1N  First 3 bytes of frame len=%d\n", len));
		}
		else
		{
			// [ボディフェーズ] 残りバイト数が判明していれば rdSz を絞る
			if( (ResL > 0) && (RUT_RCV_SZ > (ResL - gRUT.rlen) ) )
			{
				rdSz = (ResL - gRUT.rlen);
			}
			len = read(gRUT.fd, &pRes[gRUT.rlen], rdSz );
		}

		if ( len == 0 )
		{
#ifdef NB_V1
			/* データなし: 経過時間をチェックしてタイムアウト判定。
			 * clock_gettime(CLOCK_MONOTONIC) は Linux vDSO 経由でカーネルに入らないため
			 * オーバーヘッドは ~10ns 程度で無視できる。
			 * wait_msW() は gRUT.fdWait（ウェイカーファイル）を select するものであり、
			 * シリアルポート gRUT.fd のデータ待ちには使用できないため、ここでは使わない。 */
			clock_gettime(CLOCK_MONOTONIC, &_ts_now);
			long _elapsed_ms = (_ts_now.tv_sec  - _ts_start.tv_sec ) * 1000L
			                 + (_ts_now.tv_nsec - _ts_start.tv_nsec) / 1000000L;
			if (_elapsed_ms >= RECV_TIMEOUT_MS) {
				fprintf(stderr, "[TIMEOUT] rut_recv_1N: %ldms elapsed, rlen=%d ResL=%d pRes[0]=%02X\n",
					_elapsed_ms, gRUT.rlen, (int)ResL, (unsigned)pRes[0]);
				ret = eNTLINK_RECV_TIMEOUT;
				goto ERR_HANDLER;
			}
#endif
			continue;
		}
		else if ( len < 0 )
		{
			// read() system call failed.
			ret = eNTLINK_RECV_UNEXPECTED;
			goto ERR_HANDLER;
		}

		gRUT.rlen += len;
		if ( gRUT.rlen >= RUT_RBF_SZ )
		{
			// receive buffer overflow
			DBGPRN_RUTF_S(("OVF\n" ));
			ret = eNTLINK_RECV_UNEXPECTED;
			goto ERR_HANDLER;
		}

		// ---- フレーム解析 ----
		if( ResL == 0 )
		{
			// フレーム長未確定：先頭バイトで種別を判定する
			if( (pRes[0] == 0xF1) && (gRUT.rlen > 0) )
			{
				// PASS 受信: PLC が応答を次トークンへ延期
				gRUT.rlen = 0;
				return eNTLINK_RECV_PASS;
			}
			else if( (pRes[0] == 0xFF) && (gRUT.rlen > 0) )
			{
				// タイマーリセット受信: 状態を初期値に戻して再受信
				gRUT.rlen = 0;
				beforeCnt = rut_getRcvErrCount();
				rdSz = RUT_RCV_SZ;
#ifndef NB_V1
				respMonitoringTimer = cNTLINK_RESP_MONITORING_TIME;
#else
				// 0xFF はPLCが応答監視タイマーのリセットを要求するコマンド。
				// 非NB_V1と同様に、タイムアウト起点をリセットして継続する。
				clock_gettime(CLOCK_MONOTONIC, &_ts_start);
#endif
				continue;
			}
			else if( (gRUT.rlen > 0) && (pRes[0] & 0x80) )
			{
				// 不正ヘッダ: 通常応答の MSB は 0 でなければならない
				ret = eNTLINK_RECV_INVALID_HEAD;
				goto ERR_HANDLER;
			}
			else if( gRUT.rlen > 2 )
			{
				// 3バイト受信完了でフレーム長を確定させる
				ResL = rut_getRespFrameLen(pRes);
				if ( ResL < 0 )
				{
					// フレーム長が不正（受信誤り？）
					ret = eNTLINK_RECV_INVALID_LEN;
					goto ERR_HANDLER;
				}

#ifdef RUT_8250_DMA_MODE
				if( (ResL < RUT_RBF_SZ) && ((gRUT.tio.c_cc[VNTNRESPL] & 0x4) == 0) )
				{
					rut_setFrameLen( ((ResL << 4) + 4) );
				}
#endif
			}
		}
		else if( ResL <= gRUT.rlen )
		{
			// 期待フレーム長に達した（余剰バイトは切り捨て）
			if (ResL < gRUT.rlen)
			{
				gRUT.rlen = ResL;
			}
			return ResL;
		}

		// ---- パリティ／受信エラー処理 ----
		if( rut_detectRcvError(beforeCnt) )
		{
			// オーバーランまたはフレーミングエラーは致命的
			if ( mRUT_HAS_RCVERR_OVERRUN || mRUT_HAS_RCVERR_FRAME )
			{
				DBGPRN_RUTC_S(("rut_recv_1N: Critical Error! LastErr=%04X (Ovr=%d Frm=%d) rlen=%d\n",
					mRUT_GET_LAST_RCVERR(), mRUT_HAS_RCVERR_OVERRUN, mRUT_HAS_RCVERR_FRAME, gRUT.rlen));
				ret = eNTLINK_RECV_ERROR;
				goto ERR_HANDLER;
			}

			// パリティエラー処理
			if( ResL == 0 )
			{
				// ヘッダ受信中のパリティエラー
#ifndef NB_V1
				ret = eNTLINK_RECV_PARITY;
				goto ERR_HANDLER;
#else
				if (gRUT.rlen == 1)
				{
					// 1バイト目のパリティエラーはパリティ切り替え直後に想定される誤検出。
					// 0x00/0xFF はラインノイズとして破棄。それ以外はデータ採用し
					// 上位層（FCS等）に判断を委ねる。
					DBGPRN_RUTC_S(("rut_recv_1N: Parity Error at 1st byte. val=%02X. ", pRes[0]));
					if (pRes[0] == 0x00 || pRes[0] == 0xFF)
					{
						DBGPRN_RUTC_S(("Discarding junk (00/FF).\n"));
						gRUT.rlen = 0;
					}
					else
					{
						DBGPRN_RUTC_S(("Accepting.\n"));
						parityErrIgnored++;
					}
				}
				else
				{
					// 2〜3バイト目のパリティエラーも値が正常なケースがあるため採用する。
					DBGPRN_RUTC_S(("rut_recv_1N: Parity Error in header. rlen=%d val=%02X. Accepting.\n", gRUT.rlen, pRes[gRUT.rlen-1]));
					parityErrIgnored++;
				}
				beforeCnt = rut_getRcvErrCount();
				gRUT.rcvErr = 0;
				continue;
#endif
			}
			else
			{
#ifdef NB_V1
				// ボディ受信中のパリティエラー（ノイズ等）。上位層の FCS チェックに委ねて継続。
				DBGPRN_RUTC_S(("rut_recv_1N: Parity Error in body. rlen=%d ResL=%d val=%02X\n", gRUT.rlen, ResL, pRes[gRUT.rlen-1]));
				parityErrIgnored++;
#endif
				beforeCnt = rut_getRcvErrCount();
				gRUT.rcvErr = 0;
				continue;
			}
		}
	}

ERR_HANDLER:
	tcflush( gRUT.fd, TCIFLUSH );
	rut_flush();
	gRUT.rlen = 0;
	return ret;
}

static void*	rut_thread1N(void *arg_nouse)
{
	const char	rut_PASS_E0[1] = { 0xE0 };		// Pass/NACK (issued by clients)
	const char	rut_PASS_F1[1] = { 0xF1 };		// Pass      (issued by clients)
	const char	rut_cACK_06[1] = { 0x06 };		// ACK       (issued by clients)
	const char	rut_cNAK_15[1] = { 0x15 };		// NAK       (issued by clients)
	char		rch;
	int			ret;
	int			tkRxErr1 = 0;	//Old RxErr counter on receiving Token (0==may not be set yet)
	int			tkRxErr2;		//Now RxErr counter on receiving Token


	(void)arg_nouse;
	DBGPRN_RUTC_S( "** Starting: rut_thread 1:N **\n" );

	gRUT.passCnt = gRUT.passMax;
	gRUT.loop = 1;

	DBGPRN_RUTC_T();
	DBGPRN_RUTC_T();

	while ( gRUT.loop )
	{
		// ================================================================
		// Even parity: Token Space
		//   PLC からトークンバイト 1 バイトを受信し、種別に応じて処理する。
		//   VTIME=1 設定により read() は最大 0.1s でカーネル内でブロックする。
		// ================================================================
		if ( gRUT.parity == eRUT_PARITY_EVEN)
		{
			// トークン受信前のエラーカウントを取得（比較用ベースライン）
			if ( ! tkRxErr1 )
			{
				tkRxErr1 = rut_getRcvErrCount();
			}

#ifndef NB_V1
			// NB_V1 以外は poll で 11ms 待つ（VTIME=1 が同等の役割を担うため NB_V1 では不要）
			rut_existRcvW(11000000L);	//11ms
#endif
			// トークン 1 バイト読み取り（データなし → continue してリトライ）
			if ( 1 != read( gRUT.fd, &rch, 1 ) )
			{
				continue;
			}

			tkRxErr2 = rut_getRcvErrCount();
			if ( tkRxErr2 != tkRxErr1 ){
				DBGPRN_RUTC_S(("rut_thread1N: Token Rx Error! rch=%02X err1=%d err2=%d\n", rch, tkRxErr1, tkRxErr2));
				tcflush( gRUT.fd, TCIFLUSH );
				rut_flush();
				DBGPRN_RUTC_ch( 'K' );
				DBGPRN_RUTC_L( tkRxErr1 );
				DBGPRN_RUTC_L( tkRxErr2 );
				DBGPRN_RUTC_ch( 0x0D );
				tkRxErr1 = tkRxErr2;
				continue;
			}

			gRUT.rlen = 0;		// clear receiving buffer
			gRUT.rcvErr = 0;	// clear receiving error
			tkRxErr1 = 0;		// get rcvErr at next token

			if ( (rch == gRUT.tokenN) || (rch == gRUT.tokenF) ){
				// my own Normal Token
				if ( gRUT.duringN ){
					// At the previous token timing, NS received PASS(0xF1) instead of the response.
					// NS sends PASS to request PLC to send the response, then NS waits the response.
					rut_setParity( eRUT_PARITY_ODD );	//	set FrameRecvFlag with changing Odd parity
					gRUT.rlen = 0;		// Empty the receiving buffer
					gRUT.rbuf[0] = 0;	// for debug
					write( gRUT.fd, rut_PASS_E0, 1 );	// PASS(0xE0)
					usleep( gRUT.usec );
					DBGPRN_RUTC_ch('p');
				}else if ( gRUT.cmdLenN ){
					if ( (gRUT.cmdN[0] == 0xCE) && (rch == gRUT.tokenF) )
					{
						// On receiving FINS inhibit token but NS want to send FINS command
						// send PASS, and waiting for NORMAL token
						rut_setParity( eRUT_PARITY_ODD );
						write( gRUT.fd, rut_PASS_E0, 1 );	// PASS(0xE0)
						usleep( gRUT.usec );	// parity change waits until completion of sending 
						rut_setParity( eRUT_PARITY_EVEN );
						DBGPRN_RUTC_ch('P');
						continue;
					}

					rut_setParity( eRUT_PARITY_ODD );					//	set FrameRecvFlag with changing Odd parity

					// send NTLK command frame (Normal)
					gRUT.C2cmd = ( gRUT.cmdN[0] == 0xC2 );

					DBG_LOGP(("rut_thread1N: Send Command len=%d cmd=%02X\n", gRUT.cmdLenN, gRUT.cmdN[0]));
					// send NTLK command frame (Normal)
					write( gRUT.fd, gRUT.cmdN, gRUT.cmdLenN );

#ifndef NB_V1
					DBGPRN_RUTF_ch( 'N' );
					DBGPRN_RUTF_C( gRUT.cmdN[0] );
					DBGPRN_RUTF_W( gRUT.cmdLenN );
#endif
					gRUT.cmdLenN = 0;	// clear cmdLenN after sending cmdN
					gRUT.duringN = 1;	// in Normal Tranaction
					gRUT.rlen = 0;		// Empty the receiving buffer
					gRUT.rbuf[0] = 0;	// for debug
				}else{
					// NS-V2 or older cannot reply PASS against each my token.
					// So, this process limites to once in 'passMax' times.

					if ( gRUT.passCnt++ > gRUT.passMax ){
						gRUT.passCnt = 0;

						// if cmd is not available, send pass
						rut_setParity( eRUT_PARITY_ODD );
						write( gRUT.fd, rut_PASS_E0, 1 );	// PASS(0xE0)
						usleep( gRUT.usec );	// parity change waits until completion of sending 
						rut_setParity( eRUT_PARITY_EVEN );
						DBGPRN_RUTC_ch('P');
					}
				}
				gRUT.duringT = 0;		// 20201203
				continue;

			}else if ( rch == gRUT.tokenT ){
				// my own Teage Token
				if ( gRUT.duringT ){
					// Wainting Teage Respose from App
					if ( gRUT.rspLenT ){
						// Teage Response is available! --> send Teage Response
						rut_setParity( eRUT_PARITY_ODD );
						write( gRUT.fd, gRUT.rspT, gRUT.rspLenT );
						tcdrain( gRUT.fd );	// parity change waits until completion of sending 
						rut_setParity( eRUT_PARITY_EVEN );
						DBGPRN_RUTF_ch( 'T' );
						DBGPRN_RUTF_C( gRUT.rspT[0] );
						DBGPRN_RUTF_W( gRUT.rspLenT );

						// finish TeageTransmit!
						gRUT.rspLenT = 0;
						gRUT.duringT = 0;
						continue;

					}else{
						// Teage Response is not yet available --> send PASS(0xF1)
						rut_setParity( eRUT_PARITY_ODD );
						DBGPRN_RUTC_ch('Q');
						write( gRUT.fd, rut_PASS_F1, 1 );
						usleep( gRUT.usec );	// parity change waits until completion of sending 
						rut_setParity( eRUT_PARITY_EVEN );
						continue;

					}
				}
				else if ( gRUT.duringN )
				{
					// At the previous token timing, NS received PASS(0xF1) instead of the response.
					// NS expected to NORMAL token, but receiving TEAGE token.
					// Send NAK and retry sending command
					rut_setParity( eRUT_PARITY_ODD );
					write( gRUT.fd, rut_cNAK_15, 1 );
					usleep( gRUT.usec );
					rut_setParity( eRUT_PARITY_EVEN );
					gRUT.duringN = 0;	// finish Normal Transaction
					gRUT.rspLenN = 1;	// awake parent thread with error
					rut_awakeW();
					continue;

				}else{
					// Receive Teage command --> send ACK(0x06) to request PLC to send Teage Command
					gRUT.duringT = 1;
					rut_setParity( eRUT_PARITY_ODD );
					DBGPRN_RUTC_ch('u');
					write( gRUT.fd, rut_cACK_06, 1 );		//send ACK(0x06)
					continue;
				}
			}else{
				// not my own Token or the other junk byte
				// Not to change parity and receive data with parity error and ignore them
				DBGPRN_RUTF_ch( 't' );
				DBGPRN_RUTF_C( rch );
				continue;
			}

		}
		else
		{
			// ================================================================
			// Odd parity: Message Space
			//   rut_recv_1N() で 1 フレーム分受信し、duringT/duringN に応じて処理する。
			// ================================================================
			DBGPRN_RUTC_ch('~');
			ret = rut_recv_1N();
			if ( gRUT.duringT ){
				// in Teage processing
				if ( ret < eNTLINK_RECV_NO_DATA )
				{
					//Error detected or receving PASS
					//--> Fail to receive Teage Command --> retry from getting my Teage Token
					DBGPRN_RUTC_S( "<-2>" );
					gRUT.duringT = 0;
					gRUT.cmdLenT = 0;
					rut_setParity( eRUT_PARITY_EVEN );
					continue;
				}

#ifndef NB_V1	//暫定　TODO: SPMA
				// transmit Teage Command to FINS layer of NTLK unit
				DBGPRN_RUTC_ch('#');
				gRUT.cmdLenT = gRUT.rlen;
				ret = SPMA_SendCommandToApp( gRUT.rbuf, gRUT.cmdLenT );
				if ( ret <= 0 ){
					// Failure if there were fomat error in SPMA command or communication error.
					if ( ret == -2 ){
						char*	msg;
						int		msgLen;

						// Needed FINS response : reply FINS 0x0202 error [ No Unit Found ]
						msgLen = SPMA_convResoponse( &msg );
						write( gRUT.fd, msg, msgLen );
						tcdrain( gRUT.fd );	// parity change waits until completion of sending 
						DBGPRN_RUTC_S( "Er0202=" );
						DBGPRN_RUTC_W( msgLen );
					}else{
						// Not needed FINS response or Error in converting NTLK->FINS
						write( gRUT.fd, rut_cNAK_15, 1 );	// send NAK (0x15)
						usleep( gRUT.usec );	// parity change waits until completion of sending 
						DBGPRN_RUTC_S( "NAK\n" );
					}

					gRUT.duringT = 0;
					gRUT.cmdLenT = 0;

					rut_setParity( eRUT_PARITY_EVEN );
					continue;
				}
#endif

				// Always send PASS(0xF1) in this timing even if the Teage Response has been available.
				// Teage Response will be sent after next my Teage Token time or later
				write( gRUT.fd, rut_PASS_F1, 1 );
				usleep( gRUT.usec );	// parity change waits until completion of sending 
				rut_setParity( eRUT_PARITY_EVEN );
				continue;

			}else if ( gRUT.duringN ){
				// Recieving NTLK frame (not Teage) completed !
				// At the time, NS have no sending/receiving data, so change parity for receiving token.
				rut_setParity( eRUT_PARITY_EVEN );

				if ( ret == eNTLINK_RECV_PASS ){
					//received PASS(0xF1)
					// NS postpones receiving response to next token timing
					DBGPRN_RUTC_ch('_');	//detect PASS(0xF1)
					gRUT.rlen = 0;			// clear receiving buffer

					// Already parity has been changed, so next loop is started in token space.
					// NS will try getting my own token and send PASS and receive response.
					continue;
				}
				else if ( ret <= eNTLINK_RECV_ERROR ){
					// Error detected
					// NS retry sending command on the layer of NtlkTransaction()
					DBGPRN_RUTC_ch( '<' );
					DBGPRN_RUTC_W( ret );
					DBGPRN_RUTC_ch( '>' );
					gRUT.duringN = 0;	// finish Normal Transaction
					gRUT.rspLenN = 1;	// awake parent thread with error
#ifdef NB_V1
					gRUT.rspN[0] = 0xEE; // Set dummy invalid data to prevent stale data usage
#endif
					rut_awakeW();
					continue;
				}
				DBG_LOGP(("RES ret=%d gRUT.rlen=%d [%02X,%02X,%02X,%02X,%02X]\n", ret, gRUT.rlen, gRUT.rbuf[0], gRUT.rbuf[1], gRUT.rbuf[2], gRUT.rbuf[3], gRUT.rbuf[4]));
				// ResponseReceiving is done, so transmit it to the parent thread
				gRUT.rspLenN = gRUT.rlen;
				memcpy( gRUT.rspN, gRUT.rbuf, gRUT.rlen );
				gRUT.duringN = 0;	// finish Normal Transaction
				rut_awakeW();		// awake the parent thread
				DBGPRN_RUTC_ch('n');	
			}
		}
	}

	DBGPRN_RUTC_S( "** rut_thread1N: terminated **\n" );

	pthread_join( gRUT.tid, NULL);

	return	NULL;
}

#if 1 //def NB_V1  //realtime
int rut_thread1N_start(void)
{
    int ret;
    pthread_attr_t attr;
    struct sched_param param;

    /* SCHED_FIFO p=40 で起動する。
     * パリティ切り替えタイミングがシビアなため RT 優先度が必要。
     * p=80（旧値）は "rdSz=0 無限ループ" 等の障害時に CPU を手放さず
     * 他プロセスを全停止させる危険があったが、そのバグは修正済み。
     * p=40 は描画等の通常タスクより優先しつつ、カーネル RT タスク
     * (p>60 程度) には譲る中程度の値。 */
    ret = pthread_attr_init(&attr);
    if (ret != 0) {
        fprintf(stderr, "rut_thread1N_start: pthread_attr_init: %s\n", strerror(ret));
        return ret;
    }

    /* 親スレッドの優先度を継承せず、以下の設定を明示的に適用する */
    ret = pthread_attr_setinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);
    if (ret != 0) {
        fprintf(stderr, "rut_thread1N_start: pthread_attr_setinheritsched: %s\n", strerror(ret));
        pthread_attr_destroy(&attr);
        return ret;
    }

    ret = pthread_attr_setschedpolicy(&attr, SCHED_FIFO);
    if (ret != 0) {
        fprintf(stderr, "rut_thread1N_start: pthread_attr_setschedpolicy(SCHED_FIFO): %s\n", strerror(ret));
        pthread_attr_destroy(&attr);
        return ret;
    }

    param.sched_priority = 40;
    ret = pthread_attr_setschedparam(&attr, &param);
    if (ret != 0) {
        fprintf(stderr, "rut_thread1N_start: pthread_attr_setschedparam(p=40): %s\n", strerror(ret));
        pthread_attr_destroy(&attr);
        return ret;
    }

    ret = pthread_create(&gRUT.tid, &attr, rut_thread1N, NULL);
    pthread_attr_destroy(&attr);
    if (ret != 0) {
        fprintf(stderr, "rut_thread1N_start: pthread_create failed: %s\n", strerror(ret));
        return ret;
    }

    printf("rut_thread1N started: tid=%lu (SCHED_FIFO p=40)\n", (unsigned long)gRUT.tid);
    return 0;
}
#else
int rut_thread1N_start(void){
	pthread_attr_init( &(gRUT.tattr) );
	return	pthread_create( &(gRUT.tid), &(gRUT.tattr), rut_thread1N, "");
}
#endif

//------------------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------------------
// NT Link 1:1

// receiving for NTLK frame ( NTLK Normal response / NTLK Teage command )
// for NTLink 1:1
void rut_recv_11(void){
	BYTE*	pRes = (BYTE*)(gRUT.rspN);			//	Recv Buffer pointer
	short	ResL = 0;							//	Expected Frame Length

	while( rut_existRcvW( gRUT.nsec ) ){
		int len = 0;
		if ( gRUT.rlen >= RUT_RBF_SZ ){
			// receive buffer overflow
			DBGPRN_RUTF_S(("OVF\n" ));
			gRUT.rlen = 0;
			return;
		}

		if( ResL == 0 ) {	//	ExpectedFrameLen has not been configured yet
			if( gRUT.rlen > 2 ) {
				ResL = (short)((WORD)pRes[1]);
				if ( ResL == 0 ) ResL = 256;
				ResL += 2;										//	calc ExepectedFrameLen
			}
		} else if( ResL <= gRUT.rlen ) {				//	Received len is equal or more than ExpectedFrameLen
			// Due to a problem that parity error cannot be detected during DMA,
			// some bytes may be received without parity error.
			// So that, round the received length to the expected frame length.
			gRUT.rlen = ResL;
			return;											//	Receiving completed
		}

		len = read(gRUT.fd, &pRes[gRUT.rlen], 256 );
		gRUT.rlen += len;
	}
}

//------------------------------------------------------
// Check whether received bytes are enough for the length of NTLK response frame
// Return >0  if the length of received bytes is enough
// Return  0  if receiving continued
// Return -1  if PASS is received from PLC
// Return<-2  if error detected
static int	 ntlk_chkFrameLen_11(void)
{
	short			len;

	if ( gRUT.rlen < 4 ){
		if ( gRUT.rcvErr ){
			rut_flush();
			DBGPRN_RUTC_ch('$');
			DBGPRN_RUTC_Cn( 3, gRUT.rspN );
			DBGPRN_RUTC_ch('$');
			return	-2;	// RecvError detected before MinimumLen of Frame
		}

		return	0;	//Continue receiving
	}

	len  = (short) gRUT.rspN[1];
	if ( len == 0 ) len = 256;
	len += 2;

	if ( gRUT.rcvErr && (gRUT.rcvErr < len) ){
		rut_flush();
		DBGPRN_RUTC_ch('#');
		DBGPRN_RUTC_Cn( 3, gRUT.rspN );
		DBGPRN_RUTC_ch('#');
		return	-4;		// RecvError detected before ExpectedFrameLen
	}

	if ( gRUT.rlen < len ){
		DBGPRN_RUTC_ch('m');
		return	0;	//Continue receiving
	}

	DBGPRN_RUTF_ch('z');
	DBGPRN_RUTF_W( len );
	DBGPRN_RUTF_ch('!');

	return	1;	//Receiving completed
}

void*	rut_thread11(void *arg_nouse)
{
	int		beforeCnt = rut_getRcvErrCount();

	(void)arg_nouse;
	DBGPRN_RUTC_S( "** Starting: rut_thread 1:1 **\n" );
	gRUT.loop = 1;
	while ( gRUT.loop ){
		if ( gRUT.cmdLenN ){
			// send NTLK command
			tcflush( gRUT.fd, TCOFLUSH );
			tcflush( gRUT.fd, TCIFLUSH );
			rut_flush();
			gRUT.rlen = 0;
			gRUT.rcvErr = 0;
			beforeCnt = rut_getRcvErrCount();
			gRUT.cmdN[gRUT.cmdLenN] = 0;

			write( gRUT.fd, gRUT.cmdN, gRUT.cmdLenN );
			DBGPRN_RUTF_ch( 'N' );
			DBGPRN_RUTF_C( gRUT.cmdN[0] );
			DBGPRN_RUTF_W( gRUT.cmdLenN );
			gRUT.cmdLenN = 0;
			gRUT.duringN = 1;
		}
		
		if ( gRUT.duringN ) {
			int		ret;

			// receiving NTLK response
			DBGPRN_RUTC_ch('~');
			rut_recv_11();
			rut_detectRcvError(beforeCnt);		// if error detected, gRUT.rcvErr is set

			// check whether received bytes are enough as length of NTLK response frame
			// return -1 if PASS is received from PLC.
			// Even if rcvErr is not 0, ignore it depending on the reception status.
			ret = ntlk_chkFrameLen_11();
			if ( ret != 0 ){
				if ( ret > 0 ){
					// push recv data to rspN
					gRUT.rspLenN = gRUT.rlen;
					gRUT.rlen = 0;
					DBGPRN_RUTC_ch('n');	
				}else{
					//receiving error happened
					DBGPRN_RUTC_ch('e');	
				}
					
				// Transmit finish!
				gRUT.duringN = 0;

				// awake the parent thread
				rut_awakeW();
			}
		}else{
			usleep(1000);
		}
	}

	DBGPRN_RUTC_S( "** rut_thread11: terminated **\n" );

	pthread_join( gRUT.tid, NULL);

	return	NULL;
}

int rut_thread11_start(void){
	pthread_attr_init( &(gRUT.tattr) );
	return	pthread_create( &(gRUT.tid), &(gRUT.tattr), rut_thread11, "");
}

//------------------------------------------------------
void rut_thread_term(void){
	gRUT.loop = 0;
}

int rut_start(char cPortNo, char nGoki, int nBaud)
{
	int ret;

#ifdef NB_V1 // `/dev/ttyS0`からはじまるので 1足さない
	sprintf( gRUT.dev, "/dev/ttyS%d", cPortNo );
#else
	sprintf( gRUT.dev, "/dev/ttyS%d", 1 + cPortNo );
#endif
	gRUT.pNo  = cPortNo;
	gRUT.goki = nGoki;
	gRUT.spd  = nBaud;
	DBG_LOGP(("Ntlk:rut_start gRUT.pNo=%d gRUT.goki=%d gRUT.spd=%d\n", gRUT.pNo, gRUT.goki, gRUT.spd));

	//Open COMM port
	rut_comm_open();

	if ( gRUT.goki < 0x10 ){
		// NTLK 1:N
		ret = rut_thread1N_start();
	}else{
		// NTLK 1:1
		ret = rut_thread11_start();
	}

	// prepare waker
	rut_set_wake();

	return	ret;
}

