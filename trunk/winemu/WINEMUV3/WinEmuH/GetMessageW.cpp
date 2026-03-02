// @(h) GetMessageW.C        ver 1.01 ( '00.09.04 S.Nakata )
// @(h) GetMessageW.C        ver 1.00 ( '99.08.16 S.Nakata )

// 00/09/04 修正履歴:一括受信待ちの処理にシグナルでのイベント受信対策追加

// @(s)
//    	Intacore for OS-9対応 Window-NT エミュレート関数群
//    	本関数は、Intacore for OS-9対応 Window-NT エミュレート関数に関する
//    	関数群を集めたものである。
//
// ============================================================================
// [NSV3 Porting]	Date: 2019.07.18	Ver 02.01	Agiliad Technologies
// ============================================================================
#include "runv3commoninclude.h"
//#include <events.h>
#ifdef _LINUX
#include "XWrap.h"
#include "MessageQueue.h"
#include <sys/select.h>
#include <assert.h>
#include <errno.h>
#include <time.h>
#include <string>
//#include "winemu.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define SERVER_KEY_PATHNAME "/fr0/fgw/fisend"
#define PROJECT_ID 'M'

extern int No_of_Bytes_snd;
#endif

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#define WMIN_VL 1
#define WMAX_VL 1000

extern COMMON_DATA 			*wincmn;
extern PPANEL_RUN_GLOBAL    pprgGlobalData;		//	アプリケーション共通外部変数

extern unsigned char exit_run;//run exit flag
/* 通信プログラム定義 */

event_id FinsGetEventId(void);
event_id CprocGetEventId(void);			// [NSV6]CPROC用ｲﾍﾞﾝﾄID取得
void Pr_RcvCommand();	/* 2000.07.31 プロコン処理呼び出し */
void unexpected( char *str, long l );

static MSG_MBOX_ID msgbox;
// msg_dispatch Replace

error_code r13_msg_dispatch(const void *msg);

void  SetSBSWUpData(void);

//NSv3 :[NSV3 Porting]
//Added for Two touch point detection
#ifdef _LINUX
extern bool SysMenuStartTwoPntTouch(::WIN_MSG maui_msg, PPANEL_RUN_GLOBAL pprgGlobal);
extern BOOL SetKeepTimeSetting(PPANEL_RUN_GLOBAL pprgGlobal);
#endif

#if defined(_LINUX) && 0
#define DEBUG_ONLY(a) a
class TimingDumper
{
public:
	TimingDumper(const char* _name) : name(_name), tick(get_tick())
	{
		puts((name + ": Begin:").c_str());
	}
	~TimingDumper()
	{
		printf("%s:   End: %d ms\n", name.c_str(), get_tick()-tick);
	}
private:
	const std::string name;	
	const unsigned long tick;
};
#else
#define DEBUG_ONLY(a)
#endif


unsigned long get_tick()
{
	timespec tp;
	clock_gettime( CLOCK_REALTIME, &tp );
	return (((unsigned long long)tp.tv_sec * 1000*1000*1000) + (unsigned long long)tp.tv_nsec) / (1000*1000);
}



/*
//
//  機能     : メッセージ処理を行う
//  
//  機能説明 : メッセージ／タイマーシグナル時にメッセージ及びタイマー処理を行う
//  
//  返り値   : 正常：TRUE / 異常：FALSE
//  
//  備考     : MESSAGE_SIG/FRAME_TIMER_SIG/USER_TIMER_SIG/PAGE_TIMER_SIGのｼｸﾞﾅﾙを処理
//
*/  
static BOOL MessageSignalProc(void)
{
	error_code	ret;
	signal_code	SignalCode;
	int			nsigsnd=0;
	int			i,j;
	MSG  		winmsg;
	PPANEL_RUN_WINDOW pprwGlobalData=NULL;

	/*
	/// ƒVƒOƒiƒ‹‚ð’²‚×‚é
	*/
	for( j=0;j<4;j++ ) {

		_os_sigmask(1);								/* シグナルコードをインクリメントする */
		nsigsnd=0;

		TRACE0(("**************** Signal Check arr[%d]=%d**************\n",
				j, wincmn->getnow_sig_arr(j) ));
		/* ƒVƒOƒiƒ‹ŠÇ—ƒe[ƒuƒ‹Šm”F */
		if ( wincmn->getnow_sig_arr(j) ){
			SignalCode=MESSAGE_SIG+j;
		} else {
			_os_sigmask(0);							/* シグナルコードをクリアする */
			continue;
		}

		switch( SignalCode ) {
		case MESSAGE_SIG	:	/* MESSAGE用 */
			nsigsnd=1;
			TRACE0(("ƒVƒOƒiƒ‹ŠÇ—ƒe[ƒuƒ‹Šm”F (wincmn->getnow_sig_arr(%d)=%d)\n",
					j,wincmn->getnow_sig_arr(j) ));
			break;
		case FRAME_TIMER_SIG :	/* FRAME_TIMER用(システムデータ処理等) */
			TRACE0(("PNLCommTimerProc Call ***************************\n"));
			// todo 1. [NSV6] 終了処理時、Global構造体がない場合があるため検査する
			if ( pprgGlobalData && pprgGlobalData->getframewindow() ) {
		 	/* APT01-227 2002.01.19 move by S.Nakata 対応する場合のテスト */
				PNLCommTimerProc(pprgGlobalData->getframewindow(), pprgGlobalData);
			}
			break;
		case USER_TIMER_SIG :	/* USER_TIMER用(アラームチェック等)  */
			TRACE0(("PNLUserTimerProc Call ***************************\n"));
			// todo 1. [NSV6] 終了処理時、Global構造体がない場合があるため検査する
			if ( pprgGlobalData && pprgGlobalData->getframewindow() ) {
				PNLUserTimerProc(pprgGlobalData->getframewindow(), pprgGlobalData);
			}
			break;
		case PAGE_TIMER_SIG :
#if DEBUGMASK & DEBUG0
		{
			time_t tm;
			u_int32 tick;
			(void)_os_getime( &tm, &tick );
			printf("DispatchMessage SignalCode=%d(%d) time=%ld.%ld\n",
				   SignalCode, PAGE_TIMER_SIG, tm,tick);
		}
#endif /* DEBUGMASK & DEBUG0 */
			/* 
			/// メッセージタイマー処理(ベース画面のみですべて送受信する)
			*/
			// todo 1. [NSV6] 終了処理時、Global構造体がない場合があるため検査する
			if ( pprgGlobalData && pprgGlobalData->getchildrunwindow(0) ) {
				PNLMessTimerProc( pprgGlobalData->getchildrunwindow(0)->getwnd(),
								  pprgGlobalData->getchildrunwindow(0),0);
			}

			break;
		default:
			_os_sigmask(0);							/* ƒVƒOƒiƒ‹ƒR[ƒh‚ðƒNƒŠƒA‚·‚é */
			continue;
		}

		/*
		/// メッセージ処理を取り出しディスパッチする
		*/
		for(;;nsigsnd++) {

			/* メッセージ処理を行う */
			ret = msg_read(msgbox, &winmsg, MSG_TYPE_ANY, MSG_NOBLOCK);
			if(ret != SUCCESS || winmsg.any.callback == NULL) {
				/* メッセージがないので処理中止 */
				break;
			}
			TRACE0(("msg_dispatch ret=%d callbak=%08X\n",
					ret, winmsg.any.callback));

/// R13退避版[msg_dispatch]を呼び出す ///////////
			r13_msg_dispatch( &winmsg );

		}
		/* シグナル管理テーブルリセット*/
		if ( j == 0 ){
			if ( wincmn->getnow_sig_arr(j) == 0 ) {
				continue;
			}
			wincmn->decrementnow_sig_arr(j);
		} else {
			wincmn->setnow_sig_arr(j, 0);
		}

		_os_sigmask(0);									/* シグナルコードをクリアする */

		/*
		/// メッセージ用シグナルを送る(メッセージ処理したときのみ）
		*/
		if (nsigsnd>0) {
			msg_send_sig(msgbox, MSG_TYPE_ANY,MESSAGE_SIG);
		}
	}
	return TRUE;
}

/**
 * CPROC用イベントを受信したとき異常処理を行う関数です。\n
 *
 * @param int32 i32Value \n
 *         I: イベント値
 *
 * @return BOOL 正常：TRUE / 異常：FALSE \n
 * 
 * @see GetMessage()
 * @note 2004.06.17 CPROCからｲﾍﾞﾝﾄを受けるため新規作成
 */
static BOOL CprocEventProc(int32 i32Value)			/* イベント値 */
{
	error_code	ret;
	int			i,nsigsnd=0;
	MSG  		winmsg;

		wincmn->setnNowi32Value(i32Value);

		// 通信異常確認を行う
		PNLComErrorCheck( pprgGlobalData );

		/// メッセージが溜まっている可能性があるのでメッセージの確認を行う。
		for(;;nsigsnd++) {

			ret = msg_read(msgbox, &winmsg, MSG_TYPE_ANY, MSG_NOBLOCK);
			if(ret != SUCCESS || winmsg.any.callback == NULL) break;

				/// R13退避版[msg_dispatch]を呼び出す ///////////
				r13_msg_dispatch( &winmsg );

		}
		/// シグナルコードをクリアする
		_os_sigmask(0);
		/// メッセージ用シグナルを送る(メッセージ処理したときのみ
		if ( nsigsnd>0 ) {
			msg_send_sig(msgbox, MSG_TYPE_ANY,MESSAGE_SIG);
		}

	return TRUE;
}



int   CheckMemStatus(void);

static void OnTimerEvent()
{
	static int sequence = 0;
	if( g_SignaledTimerID == UINT_MAX )
	{
		return;
	}
	if (sequence > 3)
		sequence = 0;
#if 0
	// WM_TIMERは実際には使われていない。
	// タイマーイベントはウィンドウプロシージャではなく、
	// PNLCommTimerProc、PNLUserTimerProc、PNLMessTimerProcで処理している。
	MessageQueue::MSG msg;
	msg.hWnd = evt.hWnd;
	msg.msg  = WM_TIMER;
	msg.wParam = 0;
	msg.lParam = 0;
	display.Dispatch( msg.hWnd, msg.msg, msg.wParam, msg.lParam );
#endif

#ifndef _LINUX
	switch(g_SignaledTimerID)
#else
	switch(sequence)
#endif
	{
	case 0:
	if ( pprgGlobalData && pprgGlobalData->getframewindow() )
	{
		PNLCommTimerProc(pprgGlobalData->getframewindow(), pprgGlobalData);
		//printf("Call PNLCommTimerProc\n"); 
	}
		break;
	case 1:
	if ( pprgGlobalData && pprgGlobalData->getframewindow() )
	{
		PNLUserTimerProc(pprgGlobalData->getframewindow(), pprgGlobalData);
		//printf("Call PNLUserTimerProc\n");
	}
		break;
	case 2:
	case 3:
	if ( pprgGlobalData && pprgGlobalData->getchildrunwindow(0) )
	{
		PNLMessTimerProc( pprgGlobalData->getchildrunwindow(0)->getwnd(),
						  pprgGlobalData->getchildrunwindow(0),0);
		//printf("Call PNLMessTimerProc\n");
	}
	default:
		break;
	}
	g_SignaledTimerID = UINT_MAX;
	sequence = sequence + 1;
}

///////////////////////////************** [NSV3 Porting] To be checked ************///////////////////////////////////
/**
 * Xのイベントと、メッセージキューのメッセージが来るまで待機し、
 * 届いたら、それぞれの宛て先のウィンドウにディスパッチします。
 * @return BOOL TRUE:正常終了/FALSE:メッセージループ終了(SIGQUITのシグナル受信時)
*/
BOOL GetMessageW(LPMSG /*lpMsg*/,			/*// MSG構造体*/
				 HWND /*hWnd*/ ,				/*// ｳｨﾝﾄﾞｳﾊﾝﾄﾞﾙ*/
				 UINT /*wMsgFilterMin*/,		/*// ﾒｯｾｰｼﾞ最小値*/
				 UINT /*wMsgFilterMax*/)		/*// ﾒｯｾｰｼﾞ最大値*/
{
	struct timespec timeout;
	timeout.tv_sec = 1;
	timeout.tv_nsec = (500*1000)%(1000*1000*1000);
	using xw::Display;
	DEBUG_ONLY(unsigned long tick);
	int maxfd = 0;
	Display& display = Display::GetDefault();
	MessageQueue& msg_queue =  MessageQueue::GetInstance();
	
	// Xのイベントが送られてくるソケットのディスクリプタ
	int fd_x = display.GetConnectionDescriptor();
//NSv3 :[NSV3 Porting]
//added for two point touch system menu start
#ifndef _LINUX
		::WIN_MSG maui_msg;
		memset( &maui_msg, 0x00, sizeof(WIN_MSG));
		maui_msg.any_win.wtype = -1;
		SysMenuStartTwoPntTouch(maui_msg, pprgGlobalData);
#else
		SetKeepTimeSetting(pprgGlobalData);
#endif

	// NSV3-Porting : planio#217
	display.Dispatch();//[NSV3 Porting] :: monitor pending  X events for first time
//	if (display.Dispatch_expose()) // NSV3-Porting : Monitor pending  X events for first time
//			return true;
	assert( fd_x <= FD_SETSIZE );
	maxfd = max( maxfd, fd_x );

	// メッセージキューのディスクリプタ
	int fd_m = msg_queue.GetDescriptor();
	assert( fd_x <= FD_SETSIZE );
	maxfd = max( maxfd, fd_m );
	
	// 以上のイベントと、SIGALRMを待機する
	fd_set set;
	FD_ZERO( &set );
	FD_SET( fd_x, &set );
	FD_SET( fd_m, &set );
    sigset_t sigmask;
    sigemptyset(&sigmask);


    int ret;
    {
	    DEBUG_ONLY(TimingDumper td("pselect"));
		ret = pselect( maxfd + 1, &set, NULL, NULL, NULL, &sigmask );
    }
	if(ret == -1)
	{
		if( EINTR == errno )
		{
			// selectで待機中にシグナルを受信した : タイマーイベントが届いている
			DEBUG_ONLY(TimingDumper td("OnTimerEvent"));
#if 0
			OnTimerEvent();
#else
			// Ticket665 対応 : 正常シーケンスに対応 Timer Event処理ではなくシーケンス処理に変わったため
			// OnTimerEvent()から移植 g_SignaledTimerIDに対する処理は削除
			static int sequence = 0;

			if (sequence > 3)
				sequence = 0;

			switch(sequence)
			
			{
			case 0:
			if ( pprgGlobalData && pprgGlobalData->getframewindow() )
			{
				PNLCommTimerProc(pprgGlobalData->getframewindow(), pprgGlobalData);
				//printf("Call PNLCommTimerProc\n"); 
			}
				break;
			case 1:
			if ( pprgGlobalData && pprgGlobalData->getframewindow() )
			{
				PNLUserTimerProc(pprgGlobalData->getframewindow(), pprgGlobalData);
				//printf("Call PNLUserTimerProc\n");
			}
				break;
			case 2:
			case 3:
			if ( pprgGlobalData && pprgGlobalData->getchildrunwindow(0) )
			{
				PNLMessTimerProc( pprgGlobalData->getchildrunwindow(0)->getwnd(),
								  pprgGlobalData->getchildrunwindow(0),0);
				//printf("Call PNLMessTimerProc\n");
			}
				break;
			default:
				break;
			}

			sequence = sequence + 1;
#endif
			return TRUE;
		}
		else
		{
			// 回復不可能なエラー : プロセスを終了する
			perror("select");
			return FALSE;
		}
	}
	else if(0 < ret)	// 読み出し可能になったディスクリプタがある
	{
		// Xサーバからのイベントを、各ウィンドウにディスパッチする
		if( FD_ISSET( fd_x, &set ) )
		{
			DEBUG_ONLY(TimingDumper td("OnXServerEvent"));
			//printf("display.dispatch without msg-------!!");
			display.Dispatch();
		}
		
		// メッセージキューへのメッセージ
		if( FD_ISSET( fd_m, &set ) )
		{
			DEBUG_ONLY(TimingDumper td("OnMessageQueueEvent"));
			MessageQueue::MSG msg;
			msg_queue.Get( msg );
			
			if( msg.hWnd != NULL )
			{
				// 送信先ウィンドウが指定されているならば、ウィンドウにディスパッチする
				//display.Dispatch( msg.hWnd, msg.msg );
				if( (!msg.hWnd->root.IsNull()) && (!msg.hWnd->win.IsNull()) && (!msg.hWnd->win.IspImplNull()))
				{
					//printf("hWnd = %02x  msg = %02x  wParam = %02x lParam = %02x \n\n",msg.hWnd,msg.msg,msg.wParam,msg.lParam);
					display.Dispatch( msg.hWnd, msg.msg, msg.wParam, msg.lParam );
				}
//========================================================================================
//NSV3 Porting: Planio 497: Communication error was random making proper exiting nvs
//========================================================================================
#ifdef _LINUX
			    if (exit_run == 1)
			    	return false;//exit run ,start ext App
#endif
			}
			else
			{
				// 送信先ウィンドウが指定されていなければ、ここで処理する
				assert(0);	//けど、そんなメッセージないよね？
			}
		}
		
		return TRUE;
	}
	else
	{
		// タイムアウト : タイムアウト時間を指定していないのでここには来ないはず
		assert(0 == ret);
		return FALSE;
	}
}


/*
//
//  機能     : メッセージをディスパッチする（OS9000対応）
//  
//  機能説明 : 
//  
//  返り値   : 正常：TRUE / 異常：FALSE
//  
//  備考     : 
//
*/  
LONG DispatchMessageW(CONST MSG *lpMsg)		/*// MSG構造体*/
{
	return 1;
}

//**************** [NSV3 Porting]***************//
/**
 * イベント待ちを行う関数です。\n
 * OS-9のos_ev_wait関数を使用しイベントおよびシグナルを受ける
 * @return error_code SUCCESS(=0):イベント/ 左記以外:イベント以外発生（シグナル）
 * 
 * @see SendReceiveData(),GetReceivedSid(),UnpackReceivedData(),PNLWriteLocalDev(),ReadFinsCommand()
 *
 */
error_code Event_Wait()
{
	error_code	ret;
	int32		i32Value=0;
	signal_code	SignalCode=0;
	 struct msgbuf message;
	 int recv=0;
//===============================================
// [NSV3 Porting] port _os_ev_wait in msgrcv for reciving messege from message queue
//===============================================
#ifdef _LINUX
	ret = _os_ev_wait(FinsGetEventId(),
				  	  &i32Value,
					  &SignalCode,
					  WMIN_VL,
					  WMAX_VL);
/* ｼｸﾞﾅﾙﾏｽｸをﾘｾｯﾄする */
	_os_sigmask(1);				/* 00/11/30 add by Nakata */
// 2003.08.21 i32Value‚ª”ÍˆÍ“à‚É“ü‚Á‚Ä‚¢‚È‚©‚ê‚ÎAFGW‚ÌŽóMˆ—‚µ‚È‚¢‚æ‚¤‚É‚·‚éBi”O‚Ì‚½‚ßj
	if( ret== SUCCESS )
	{
		if(WMIN_VL<=i32Value && i32Value<=WMAX_VL)
		{
			;
		}
		else
		{
		// –³Œø‚È‚½‚ßSIGNALŽóM‚µ‚½‚±‚Æ‚Å•Ô‚·
			ret = EOS_SIGNAL;
		}
	}
	else
		// 00/09/04 add by naka(S) : ƒVƒOƒiƒ‹‚Å‚àƒCƒxƒ“ƒgŽóM‚³‚ê‚Ä‚¢‚éê‡‚ª‚ ‚é
		if( ret == EOS_SIGNAL && WMIN_VL<=i32Value && i32Value<=WMAX_VL )
		{
			ret=SUCCESS;
		}
	// 00/09/04 add by naka(E)
#else
    key_t server_queue_key;
    int myqid;
    if ((server_queue_key = ftok (SERVER_KEY_PATHNAME, PROJECT_ID)) == -1) {
            perror ("ftok");
            exit (1);
        }
    // create my client queue for receiving messages from server
    if ((myqid = msgget (server_queue_key, 0)) == -1) {
        perror ("msgget: myqid");
        exit (1);
    }
    // read response from server
    if((recv= msgrcv(myqid, &message, sizeof(message.mtext), 1, 0)) == -1)
    {
        perror ("client: msgrcv");
        exit (1);
    }
    if(No_of_Bytes_snd!=0 && recv!=-1)
    ret=SUCCESS;
	//var_nWcnt=0;
#endif
    ret=SUCCESS;
	return( ret );
}

/* 00/11/30 add by Nakata
//
//  機能     : イベント終了処理
//  
//  機能説明 : OS-9のos_ev_wait関数後にシグナルを開放する
//  
*/  
/**
 * イベント終了処理を関数です。\n
 * Event_Wait()関数でシグナルをマスクしたものをリセットする
 * 
 * @see SendReceiveData(),GetReceivedSid(),UnpackReceivedData(),PNLWriteLocalDev(),ReadFinsCoomand()
 *
 */
void Event_End()
{
	/* ｼｸﾞﾅﾙﾏｽｸをﾘｾｯﾄする */
	_os_sigmask(0);
}
