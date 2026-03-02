/**
	@file APETNMain.cpp
	@brief APETNのメイン処理
*/

#include <pthread.h>
#include "myglobalvar.h"
#include "ApEtn.h"
#include "Fins2TCPRequest.h"
#include "Fins2TCPResponse.h"
#include "SharedData.h"
#include "FinsRequestTemporaryStorage.h"

bool myglobalvar::ExitFlag = false;
SharedData*						SD;
FinsRequestTemporaryStorage*	Rs;

/** 
	@brief 受信スレッドのメイン
	@param arg [in] 任意の引数（未使用）
*/
extern "C" void* thread_main(void* arg)
{
	sleep(1);

	MultiComunicationTemplate *unit = new Fins2TCPResponse;
	unit->run();

	delete unit;
	pthread_exit((void *)0);
	ERROR_PRINT("thread main exit. \n");
	return 0;
}


/**
	メイン処理（送信処理）
*/
int main(int argc, char** av )
{
	if(argc > 3)
	{
		ERROR_PRINT("Invalid Argument \n");
		return APETN_FATAL_ERROR;
	}

	SD = SharedData::getInstance();
	Rs = FinsRequestTemporaryStorage::getInstance();

	MultiComunicationTemplate*		unit = new Fins2TCPRequest;

	pthread_t thread_id = 0;
	pthread_attr_t attr;
	pthread_attr_init(&attr);
	pthread_attr_setstacksize(&attr, 256*1024);
	if( pthread_create(&thread_id, &attr,
		thread_main, static_cast<void*>(NULL)) != 0 ){
	}

	unit->run();

	delete unit;
	ERROR_PRINT("main exit. \n");
	return 0;
}
