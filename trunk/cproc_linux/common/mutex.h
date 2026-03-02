#ifndef MUTEX_H_
#define MUTEX_H_

#include <pthread.h> 

class Mutex{

public:
	Mutex( pthread_mutex_t& mu, pthread_cond_t& co ) : mutex( mu ), cond( co )
	{
		//printf("pthread_mutex_lock\n");
		int err = pthread_mutex_lock( &mutex );
		//printf("pthread_mutex_locked:%d\n",err);
	}
	
	~Mutex(){
		// Waitしているプロセスを起こす
		//int err = pthread_cond_broadcast( &cond );
		//printf("pthread_cond_broadcast:%d\n",err);
		
		int err = pthread_mutex_unlock(&mutex);
		//printf("pthread_mutex_unlock:%d\n",err);
	}
	
#if 0
	void Lock(){
		printf("pthread_mutex_lock\n");
		int err = pthread_mutex_lock( &mutex );
		bLock = true;
	}
	
	void SendSignal(){
		int err = pthread_cond_signal( &cond );
		printf("pthread_cond_signal:%d\n",err);
	}
#endif
	
	void Broadcast(){
		int err = pthread_cond_broadcast( &cond );
		//printf("pthread_cond_broadcast:%d\n",err);
	}
	
	void Wait(){
		//printf("pthread_cond_wait\n");
		int err = pthread_cond_wait( &cond, &mutex );
		//printf("pthread_cond_waited:%d\n",err);
	}
	
private:
	pthread_mutex_t& mutex;
	pthread_cond_t&	cond;
}; 


#endif /*MUTEX_H_*/
