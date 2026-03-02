#ifndef MESSAGEQUEUE_H_
#define MESSAGEQUEUE_H_

#include <sys/types.h>
#include <pthread.h>
#include "runv3commoninclude.h"


//シグナルしたタイマーのID (シグナルしていなければUINT_MAX) : 実体はSetTimer.cにある
extern UINT g_SignaledTimerID;

//タイマーイベントを伝達するパイプに入れるデータ型
struct TimerEvent
{
	HWND	hWnd;	//送信先ウィンドウ
	int		tid;	//タイマーID
};


unsigned long get_tick();


// POSIXメッセージキューを使用する実装にするなら1に設定
#define USE_POSIX_MQ 0


//タイマーイベント以外のメッセージ
class MessageQueue
{
private:
	//Singletonクラスなので、コンストラクタを隠蔽する
	MessageQueue();
public:
	~MessageQueue();

	//Singletonインスタンスを得る	
	static MessageQueue& GetInstance();
	
	//メッセージキューのディスクリプタ（これをselect()等に渡せるのはLinuxの独自仕様）
	int GetDescriptor();
	
	//送受信できるメッセージ構造体
	struct MSG
	{
		HWND hWnd;
		UINT   msg;
		WPARAM wParam;
		LPARAM lParam;
	};
	
	//送信
	void Send( const MSG& msg );
	void Post( const MSG& msg );
	
	//受信
	bool Get ( MSG& msg ) const;
//	bool Peek( MSG& msg );
		
private:
#if USE_POSIX_MQ
	int mqdes;				//メッセージキューのディスクリプタ（これをselect()等に渡せるのはLinuxの独自仕様）
	size_t msgsize_max;		//送信可能なメッセージの最大サイズ
#else
	int fd[2];				//メッセージキューとして使用するパイプのディスクリプタ (0:読出側 1:書込側)
	static const size_t msgsize_max;	//送信可能なメッセージの最大サイズ
#endif
	mutable pthread_cond_t cond;	//メッセージが受信されたらシグナルするイベントフラグ
	mutable pthread_mutex_t mutex;	//↑を保護する
};

#endif /*MESSAGEQUEUE_H_*/
