typedef	unsigned long		DWORD;
typedef	unsigned char		BYTE;

typedef struct {
	int					fd;

	//通信設定関連
	struct termios	tio;
	DWORD				spd;
	BYTE				wid;
	BYTE				stp;
	BYTE				par;
	BYTE				flw;

	//通信状態制御
	int					rlen;
	int					usec;
	short				loop;
	short				ignore;

	char				dev[16];
	char				rbuf[1024];

	// スレッド関連
	pthread_t			tid;
	pthread_attr_t		tattr;
} RUT_INFO;

