#include <pthread.h>
#include <semaphore.h>
#include <termios.h>
#include <unistd.h>
#include <linux/serial.h>


// #define RUT_8250_DMA_MODE			// When RUT 8250 driver is DMA mode, define RUT_8250_DMA_MODE.

//	int tcgetattr(int fd, struct termios *termios_p);
//	int tcsetattr(int fd, int optional_actions, const struct termios *termios_p);

#define		RUT_RCV_SZ		64
#define		RUT_BUFF_SZ		4096
#define		RUT_RBF_SZ		RUT_BUFF_SZ

#define		MAX_EP_EVENT	10
typedef struct {
	int					fd;				// tty handler
	fd_set				rfds;			// tty event handler for select() function
	struct termios		tio;			// tty io setting information
	struct serial_rs485	rs485;

	pthread_t			tid_wake;		// thread handler for parent thread
	pthread_t			tid;			// thread handler for rut thread
	pthread_attr_t		tattr;			// thread attribute

	int					spd;			// transmit speed : 115200 / 38400
	int					usec;			// timespan(micro sec.) between receiving one byte
	int					nsec;			// timespan(nano  sec.) between receiving one byte
	short				loop;			// loop watchman of loop on thread
	short				rlen;			// [low level] recv length
	short				rcvErr;			// first receive error detected point
	char				dev[16];		// device name of tty
	char				pNo;			// device port number

	// for NTLK
	char				goki;			// ID address No. of NT Link 1:N
	char				parity;			// parity mode : odd (token space) or even (message space)
	char				c_cscj;			// C mode (before C203 )or CS/CJ mode (after C203 )
	char				C2cmd;			// the length byte of C2 command and its response is always 1 byte
	
	char				duringN;		// now transmitting : noraml
	char				duringT;		// now transmitting : teage

	char				tokenN;			// Token character code : noraml : 0xD0 + goki       (FINS acceptable)
	char				tokenF;			// Token character code : noraml : 0xD0 + goki + bit3(FINS disabled) 
	char				tokenT;			// Token character code : trage  : 0xE0 + goki (FINS acceptable)
	char				tokenX;			// Token character code : trage  : 0xE0 + goki + bit3(FINS disabled)

	short				cmdLenN;
	short				rspLenN;

	short				cmdLenT;
	short				rspLenT;

	short				passCnt;
	short				passMax;

	int					fdWait;			/* pipe read  end: wait_msW() で select 監視 */
	int					fdWakeW;		/* pipe write end: rut_awakeW() で書き込み起床 */

	// ** A teage transmit can be interrupted between NT/FINS on normal transmit,
	// ** so teage transmit information is separated from normal transmit information.
	char				rbuf[RUT_BUFF_SZ];	// recv (RUT <-- PLC)

	// normal command/response
	char				cmdN[RUT_BUFF_SZ];	// send (RUT --> PLC)
	char				rspN[RUT_BUFF_SZ];	// recv (RUT <-- PLC)

	// teage command/response
	// ** SPMA can be interrupted between normal transmission,
	// ** so SPMA buffer is separated from normal transmission buffer.
	char				rspT[4096];	// send (RUT --> PLC)
} RUT_INFO;

extern	RUT_INFO	gRUT;

//------------------------------------------------------

static inline	int 	rut_rlen(void){		return	gRUT.rlen;	}
static inline	void 	rut_rFlush(void){	gRUT.rlen = 0;		}
static inline	void 	rut_flush(void){	read(gRUT.fd, gRUT.rspN, sizeof(gRUT.rspN) ); 	}

static inline	void	rut_passPass(int passPass){ gRUT.passMax = passPass; }


static inline	char	rut_c_cscj(){		return	gRUT.c_cscj;	}
static inline	void	rut_set_c_cscj(char sw){	gRUT.c_cscj = sw; }

static inline	char*	rut_cmdN(){			return	gRUT.cmdN;		}
static inline	char*	rut_rspN(){			return	gRUT.rspN;		}
static inline	char*	rut_rspT(){			return	gRUT.rspT;		}

static inline	int		rut_duringN(void){	return	gRUT.duringN;	}
static inline	int		rut_duringT(void){	return	gRUT.duringT;	}

static inline	void	rut_clr_rspLenN(void){	gRUT.rspLenN = 0;	}
static inline	int		rut_rspLenN(void){	return	gRUT.rspLenN;	}
static inline	int		rut_cmdLenT(void){	return	gRUT.cmdLenT;	}



//------------------------------------------------------
extern		void	wait_msW(void);

extern 		int 	rut_timeAbyte(int baudrate);
extern		int 	rut_comm_open(void);
extern		int 	rut_parity(short isEvenParity);
extern		int 	rut_comm_close(void);

extern 		int 	rut_comm(int timeouts);
extern		void 	rut_recv(void);
extern		int 	rut_rlen(void);

extern		void	rut_sendN( int len, char* buf);
extern		void	rut_sendT( int len, char* buf);

extern		void*	rut_thread(void *arg);
extern		int		rut_thread_start(void);
extern		void	rut_thread_term(void);

extern		int 	rut_start(char cPortNo, char nGoki, int nBaud);
