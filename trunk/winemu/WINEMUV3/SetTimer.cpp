// @(h) SetTimer.c        ver 3.0 ( '99.08.12 中田 信吾 )
// @(s)
// @(s)
//    	Intacore for OS-9対応 Window-NT エミュレート関数群
//		本関数は、Intacore for OS-9対応 Window-NT エミュレート関数に関する
//      関数群を集めたものである。
//
#include "runv3commoninclude.h"
#include "MessageQueue.h"
#include "static_assert.h"
#include <assert.h>
#include <time.h>
#include <signal.h>
#include <set>

#ifdef DMALLOC
#include "dmalloc.h"
#endif


#if 0
#define DEBUG_ONLY(a) a
#else
#define DEBUG_ONLY(a)
#endif


//シグナルしたタイマーのID (無効値:UINT_MAX)
UINT g_SignaledTimerID = UINT_MAX;

//外出しのタイマーIDをインデックスとする
static timer_t s_TimerID[PAGE_TIMER];		//OS発行のタイマーID
static std::set<HWND> s_hWnd[PAGE_TIMER];	//タイマーイベントの送信先ウィンドウ


//#define STOP_ALMTIMER
//#define STOP_SBSWTIMER
//#define STOP_MONTIMER

static int set_alarm_handler();
static UINT ostid2extid(timer_t ostid);


//OSのタイマーIDを、外出しのタイマーIDに変換する
static UINT ostid2extid(timer_t ostid)
{
	for(UINT extid=0; extid<PAGE_TIMER; ++extid)
	{
		if(ostid == s_TimerID[extid])
		{
			return extid;
		}
	}
	//変換できなかったときは終了
	return UINT_MAX;
}


// タイマーがタイムアウトすると呼び出されるシグナルハンドラ（タイマーハンドラ）
static void alarm_handler(int signum, siginfo_t *siginfo, void *)
{
	timer_t osTimerID = *reinterpret_cast<timer_t*>(siginfo->si_value.sival_ptr);
	DEBUG_ONLY(printf("alarm_handler: osTimerID=%08x\n", osTimerID));
	
	//シグナルしたタイマーのIDを記録
	g_SignaledTimerID = ostid2extid( osTimerID );
	assert(g_SignaledTimerID != UINT_MAX);
	
	// タイマーハンドラ設定を復旧
	set_alarm_handler();
}


// タイマーハンドラを設定
static int set_alarm_handler()
{
	struct sigaction sigact = {0};
//	sigact.sa_handler = alarm_handler;
	sigact.sa_sigaction = alarm_handler;
	sigact.sa_flags  = SA_RESTART;	//システムコール実行中にタイムアウトしたならば、ハンドラ呼出後にシステムコールを再実行する
	sigact.sa_flags |= SA_SIGINFO;	//旧式の引数1つのシグナルハンドラではなく、引数3つのハンドラを使用する
	sigemptyset(&sigact.sa_mask);
	return sigaction( SIGALRM, &sigact, NULL );
}



/**	@return 設定したタイマーのID(uTimerIDと同じ値)。失敗した時は0を返す.
 */
UINT SetTimer(HWND 		hWnd,				/* ｳｨﾝﾄﾞｳﾊﾝﾄﾞﾙ*/
			  UINT		uTimerID,			/* ﾀｲﾏｰID*/
			  UINT 		uInterval,			/* ﾀｲﾏｰ間隔*/
			  TIMERPROC	fnTimerProc)		/* ﾀｲﾏｰ用ﾌﾟﾛｼｼﾞｬｰ*/
{
	DEBUG_ONLY(printf("SetTimer: uInterval=%d\n", uInterval));
	STATIC_ASSERT( FRAME_TIMER == 1 );
	assert( FRAME_TIMER <= uTimerID && uTimerID <= PAGE_TIMER );
	assert( uInterval != 0 );
	timer_t& osTimerID = s_TimerID[uTimerID - 1];

	// メッセージループに入るまで、SIGALRMの受信をペンディングする
    sigset_t sigmask;
    sigemptyset(&sigmask);
    sigaddset(&sigmask, SIGALRM);
    sigprocmask(SIG_BLOCK, &sigmask, NULL);
    
	// タイマー未作成ならば、タイマーを作成する
	// どちらかでエラーが出たら終了
	if( osTimerID == 0 )
	{
		sigevent evp = {0};
		evp.sigev_notify = SIGEV_SIGNAL;
		evp.sigev_signo  = SIGALRM;
		evp.sigev_value.sival_ptr = &osTimerID;
		if(	timer_create( CLOCK_REALTIME, &evp, &osTimerID ) == -1 )
		{
			return 0;
		}
	}

	// タイマー間隔を設定	
	struct itimerspec itval;
    itval.it_interval.tv_sec  =  uInterval / 1000;
    itval.it_interval.tv_nsec = (uInterval % 1000) * 1000 * 1000;
    itval.it_value = itval.it_interval;
	if( timer_settime( osTimerID, 0, &itval, NULL ) == -1 )
	{
		return 0;
	}
	DEBUG_ONLY(printf("SetTimer: tv_sec=%d, tv_nsec=%d\n", itval.it_interval.tv_sec, itval.it_interval.tv_nsec));
	
	// 指定されたウィンドウをタイマーに関連付ける
	s_hWnd[uTimerID - 1].insert( hWnd );
	DEBUG_ONLY(printf("SetTimer: osTimerID=%08x, extTimerID=%08x, hWnd=%08x\n", osTimerID, uTimerID, hWnd));
    
	// シグナルの受信を開始する
	return ( set_alarm_handler() == -1 ) ? 0 : uTimerID;	//この戻り値は、呼出側では誰も見ていない
}


BOOL KillTimer(HWND 	hWnd,			// ｳｨﾝﾄﾞｳﾊﾝﾄﾞﾙ
			   UINT		uTimerID)		// ﾀｲﾏｰID
{
	assert( FRAME_TIMER == 1 );
	assert( FRAME_TIMER <= uTimerID && uTimerID <= PAGE_TIMER );
	
	// 指定されたウィンドウを、タイマーからデタッチする
	s_hWnd[uTimerID - 1].erase( hWnd );
	if( 0 < s_hWnd[uTimerID - 1].size() )
	{
		// まだアタッチされているウィンドウが残っているので、タイマーを止めずに終了
		return TRUE;
	}
	
	// タイマーを止める
	if( timer_delete(s_TimerID[uTimerID - 1]) == 0 )
	{
		s_TimerID[uTimerID - 1] = NULL;
		return TRUE;
	}
	
	// タイマーを止めるのに失敗
	return FALSE;
}


