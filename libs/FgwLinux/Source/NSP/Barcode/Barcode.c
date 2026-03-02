/*=================================================================================
//	Barcode reader unit
//================================================================================
*/

typedef	unsigned short		u_int16;
typedef	unsigned long		u_int32;
typedef	long				LONG;

#include	<stdlib.h>
#include	<stdio.h>
#include	<errno.h>
#include	<sys/types.h>		 
#include	<signal.h>
#include	<string.h>
#include	<FgwGenlib.h>
#include	<Fgw/finsgw.h>
#include	<Fgw/finshead.h>
#include	<RutMethodDefs.h>
#include	<FgwProfile.h>

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#if 0
#include <X11/Xlib.h>
#include <X11/Xatom.h>
#endif

#include "X11/Xlib.h"
#include "X11/keysym.h"

#define		DEBUG

#if defined(DEBUG)
	#define		DBGP(a)		printf	a
#else
	#define		DBGP(a)
#endif

#define		STX				0x02
#define		ETX				0x03
#define		CR				0x0d			/* リターンコード				*/

#define		BARCODE_BUF_LEN	128			/* バーコード受信バッファ長 */
#define		DATA_MAX_LEN	40
#define		AUTO_ENTER		1			/* 自動確定		*/
#define		ManualEnter		0				/* 手動確定モード			*/
#define		AutoEnter		1				/* 自動確定モード			*/

//----------------------------------------------
extern		int 	rut_start(int nPort, int bps, int datalen, int parity, int stopbit);
extern		int		rut_comm_close(void);
extern		int		rut_recv(void);
extern		char*	rut_rbuf(void);
extern		void	rut_rFlush(void);

//----------------------------------------------


//----------------------------------------------
typedef struct {
	u_int32		bps;						/* 通信速度				*/
	char		datalen;					/* データ長				*/
	char		stopbit;					/* ストップビット			*/
	char		parity;						/* パリティ				*/
} tComSet;									/* 通信条件				*/

struct {
	int					port;							/* 0:BCR0 or 1:BCR1 */
	short				EnterMode;						/* 確定モード*/
	int					count;
	char				stx_flg;
	char				editbuf[BARCODE_BUF_LEN];		/*文字入力送信データ*/
	tComSet				ComSet;
} g;

//struct input_dev	inputDevReg;

Display*				dpy;

//------------------------------------------------------------------

int readProfile(void)
{
	char*		Section     = "Barcode";		/* INIファイル内のセクション名	*/
	char*		IniFileName = "Barcode.ini";	/* INIファイル名				*/
	char*		EnterAuto   = "Auto"	;		/* 自動確定						*/

	char		IniItem[32];					/* INIファイルの項目	*/
	char		EntryValue[32];					/* エントリ値			*/
	int			ValueLen;

	DBGP(("readProfile start\n")) ;

	/* 通信条件を取得する */
	ValueLen = GetPrivateProfileString(Section, "ComSet", "9600,7,2,E", IniItem, sizeof(IniItem), IniFileName) ;
	DBGP(("GetPrivateProfileString() Call  ValueLen =%d ComSet = %s\n", ValueLen, IniItem));

	{
		char*	p1;
		char*	p2;
		int		i;

		for(i=0, p1=IniItem ; i<4; i++) {
			switch(i) {
			case 0 :	g.ComSet.bps = atol(p1) ;				break ;
			case 1 :	g.ComSet.datalen = (BYTE)atoi(p1) ;	break ;
			case 2 :	g.ComSet.stopbit = (BYTE)atoi(p1) ;	break ;
			case 3 :	g.ComSet.parity = *p1;				break ;
			}
			if(p2 = strchr(p1,',')) {
				p1 = p2 + 1 ;
			}
		}
	}

	GetPrivateProfileString(Section, "Enter", "Manual", EntryValue, sizeof(EntryValue), IniFileName) ;
	if(memcmp(EntryValue, EnterAuto, strlen(EnterAuto)) == 0) {	/* 自動確定モード?	*/
		g.EnterMode = AutoEnter;					/* 自動確定			*/
	}
	else
	{
		g.EnterMode = ManualEnter;				/* 手動確定			*/
	}

	return	0;
}


int		init_proc(void)
{
	memset( &g, 0, sizeof(g) );

	readProfile();
	
	if(rut_start(g.port, g.ComSet.bps, g.ComSet.datalen, g.ComSet.parity, g.ComSet.stopbit )) {
		return		-1;
	}	

	dpy = XOpenDisplay( NULL );
	if ( ! dpy ) {
		rut_comm_close();
		return		-2;
	}

	return		0;
}

void	term_proc(void)
{
	rut_comm_close();
	XCloseDisplay( dpy );
}

#if 0
//---------------------------------------------------------------
// X WindowのX selectionを用いたコピー＆ペーストによる実装
// xclipの実装を参考にする。
void write_keys(char* p, int nLen)
	Display*		dpy;					/* connection to X11 display */
	XEvent			res;					/* response to event */
	Atom			sseln = XA_PRIMARY;		/* X selection to work with */
	Atom			target = XA_STRING;
	Atom			targets = XInternAtom(dpy, "TARGETS", False);
	Atom			inc = XInternAtom(dpy, "INCR", False);
    Atom			types[2] = { targets, target };
	long			chunk_size;
	unsigned long	chunk_len;

	/* copy to X-selection */
	chunk_size = XExtendedMaxRequestSize(dpy) / 4;
	if (!chunk_size) {
		chunk_size = XMaxRequestSize(dpy) / 4;
	}

	/* set the window and property that is being used */
	*win = evt.xselectionrequest.requestor;
	*pty = evt.xselectionrequest.property;
	*pos = 0;	/* reset position to 0 */

    XChangeProperty(dpy, *win, *pty, XA_ATOM, 32, PropModeReplace, (unsigned char *) types, (int) (sizeof(types) / sizeof(Atom)) );

	res.xselection.property = *pty;
	res.xselection.type = SelectionNotify;
	res.xselection.display = evt.xselectionrequest.display;
	res.xselection.requestor = *win;
	res.xselection.selection = evt.xselectionrequest.selection;
	res.xselection.target = evt.xselectionrequest.target;
	res.xselection.time = evt.xselectionrequest.time;

	/* send the response event */
	XSendEvent(dpy, evt.xselectionrequest.requestor, 0, 0, &res);
	XFlush(dpy);

	/* paste from X-Selection */
}
#endif

#if 0
//---------------------------------------------------------------
// XTestFakeKeyEvent()による実装
void write_keys(char* p, int nLen)
{
	while( nLen-- > 0 ) {
		KeyCode		kc = XKeysymToKeycode( dpy, *p++ );
		XTestFakeKeyEvent( dpy, kc, 1,  CurrentTime );
		XTestFakeKeyEvent( dpy, kc, 0, CurrentTime );
	}
}
#endif

//---------------------------------------------------------------
// X Windowのキー入力イベントによる実装
void write_keys(char* p, int nLen)
{
	XKeyEvent	xk;

	xk.display = dpy;
	xk.subwindow = None;
	xk.time = CurrentTime;
	xk.same_screen = True;
	xk.window = InputFocus;
	xk.state = 0;	//TODO:

	while( nLen-- > 0 ) {
		xk.keycode = XKeysymToKeycode( dpy, *p++ );
		xk.type = KeyPress;
		XSendEvent( dpy, InputFocus, True, KeyPressMask, (XEvent*)&xk );
		xk.type = KeyRelease;
		XSendEvent( dpy, InputFocus, True, KeyPressMask, (XEvent*)&xk );
	}
}

//---------------------------------------------------------------
void	edit_writedata( char* bText, int nLen )
{
	int			i;
	char		ch;

	if(nLen > BARCODE_BUF_LEN)
		return;

	for(i=0; i < nLen; i++) {
		ch = bText[i];
		switch( ch ) {
		case STX:
			g.stx_flg = 1;
			g.editbuf[0] = 0;	/* 編集バッファクリア		*/
			g.count = 0;
			DBGP(("STX\n"));
			break;

		case ETX:
			if(g.stx_flg) {
				DBGP(("ETX : string[%s](len=%d)", g.editbuf, g.count ));
				if( g.EnterMode ) {
					/* 自動確定モードなら改行コードを付ける	*/ 
					DBGP(("+AutoEnter"));
					g.editbuf[g.count++] = CR;
				}
				DBGP(("\n"));
			}else{
				DBGP(("ETX\n"));
			}

			g.stx_flg = 0;
			write_keys( g.editbuf, g.count );
			break;

		default:
			if( g.stx_flg ) {
				if( (0x20 <= ch) && (ch <= 0x7f) ) {
					// 有効な文字を追加
					g.editbuf[ g.count++ ] = ch;
				}
			}
			break;
		}
	}
}

int main(int argc, char *argv[])
{
	int				ret ;
	int				RcvLen;
	int				i;
	int				TextLen;

	DBGP(("Barcode Reader Process Start argc=%d\n",argc)) ;

	if( argc < 2 ) {		/* シリアルポートの指定無し */
		g.port = 0;
	}else {
		for( i = 1; i < argc; i++ ) {
			if( memcmp(argv[i], "-n", strlen(argv[i]) ) == 0) {
				if( atoi( argv[i+1] ) < 2 )
					g.port = 1 + atoi( argv[i+1] );
				else
					g.port = 1;
				break;
			}
		}
	}

	DBGP(("Barcode: Port = %d\n", g.port));

	atexit(term_proc);

	/* 初期化する		*/
	ret = init_proc();	
	if( ret ){
		fprintf(stderr,"Barcode: Failed to initialize: ret=%d\n ",ret) ;
		return ret;
	}
	
	DBGP(("Barcode: Reading...Waiting for Message...\n"));

	/* バーコードを受信する	*/
	rut_rFlush();

	for(;;) {
		RcvLen = rut_recv();
		if(RcvLen > 0) {
			edit_writedata( rut_rbuf(), RcvLen );
			rut_rFlush();
		}
	}

	term_proc();
}
