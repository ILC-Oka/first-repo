#include "MessageQueue.h"
#include <fcntl.h>           /* For O_* constants */
//#include <sys/stat.h>        /* For mode constants */
#include <mqueue.h>
#include <assert.h>
#include <typeinfo>

#ifdef DMALLOC
#include "dmalloc.h"
#endif


#if USE_POSIX_MQ
static const char* queue_name = "/nsmq-9518B877-205E-4b45-A602-748939844EAC";
#else
const size_t MessageQueue::msgsize_max = 1024;	//送信可能なメッセージの最大サイズ
#endif

template<typename T>
inline T die(T ret, const char* syscall)
{
#ifdef _DEBUG
	if(ret == -1)
	{
		perror(syscall);
		exit(-1);
	}
#endif
	return ret;
}


MessageQueue::MessageQueue()
{
	pthread_cond_init( &cond, NULL );
	pthread_mutex_init( &mutex, NULL );
	
#if USE_POSIX_MQ
	//キューをオープンする
	mqdes = die( mq_open( queue_name, O_RDWR|O_CREAT|O_NONBLOCK, S_IRUSR|S_IWUSR, NULL ), "mq_open" );
	//プロセス終了時に自動削除されるようにunlinkしておく
	die( mq_unlink( queue_name ), "mq_unlink" );
	
	//キューに投入可能なメッセージの最大サイズを調べる
	mq_attr attr;
	die( mq_getattr( mqdes, &attr ), "mq_getattr" );
	msgsize_max = attr.mq_msgsize;
#else
	//パイプをオープンする
	die( pipe( fd ), "pipe" );
#endif
}


MessageQueue::~MessageQueue()
{
	pthread_cond_destroy( &cond );
	pthread_mutex_destroy( &mutex );
	
#if USE_POSIX_MQ
	// キューを閉じる
	// ほかにキューをオープンしているプロセスがなければ、キューは削除される
	die( mq_close( mqdes ), "mq_getattr" );
//	mq_unlink( queue_name );
#endif
}


MessageQueue& MessageQueue::GetInstance()
{
	static MessageQueue obj;
	return obj;
}


int MessageQueue::GetDescriptor()
{
#if USE_POSIX_MQ
	return mqdes;
#else
	return fd[0];
#endif
}


//送信
void MessageQueue::Send( const MSG& msg )
{	
	//メッセージが受信されるまで待つ
	pthread_mutex_lock( &mutex );
	Post( msg );
	pthread_mutex_unlock( &mutex );
}

void MessageQueue::Post( const MSG& msg )
{
#if USE_POSIX_MQ
	//メッセージを送信したら、受信を確認せずに即リターンする
	die( mq_send( mqdes, (const char*)&msg, sizeof(msg), 0 ), "mq_send" );
#else
	die( write( fd[1], (const char*)&msg, sizeof(msg)), "write" );
#endif
}

//受信
bool MessageQueue::Get ( MSG& msg ) const
{
#if USE_POSIX_MQ
	size_t msgsize = die( mq_receive( mqdes, (char*)&msg, sizeof(msg), NULL ), "mq_receive" );
#else
	ssize_t msgsize = die( read( fd[0], (char*)&msg, sizeof(msg) ), "read" );
#endif
	if( msgsize == -1 ) return false;
	
	//メッセージを受信したら、イベントフラグをシグナルさせる
	pthread_mutex_lock( &mutex );
	pthread_cond_broadcast( &cond );
	pthread_mutex_unlock( &mutex );
	return true;
}

#if 0
bool MessageQueue::Peek( MSG& msg )
{
	size_t msgsize = mq_receive( mqdes, (char*)&msg, sizeof(msg), NULL );
	if( msgsize == -1 || false == msg.CopyFrom( *msgptr ) ) return false;

	// メッセージキューに戻す
	//（Send/Postしたときよりも高い優先度のメッセージとする）
	mq_send( mqdes, (const char*)&msgptr, msgsize, 1 );
	return true;
}
#endif

