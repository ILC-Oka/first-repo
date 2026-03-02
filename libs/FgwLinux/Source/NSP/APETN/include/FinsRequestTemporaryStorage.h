/** @file
	@brief FINS送受信に関する共通データ格納クラス（宣言部）
*/
#ifdef DUMMY_STORAGE	//test
#include "FinsRequestDummyStorage.h"

#else	// teste

#ifndef __FINSREQUESTTEMPORARYSTORAGE_H__
#define __FINSREQUESTTEMPORARYSTORAGE_H__

#include <sys/types.h>

#include "CommonDef.h"
#include "myfins.h"
#include "MutexLock.h"

typedef struct _FinsRequestInfos {
	FinsMessage msg; 
	time_t insertTime;
	_FinsRequestInfos *next;
	ushort getTransId () const { return msg.getTransId(); }	// SIDからTransIDに変更 2015/11/02
}FinsRequestInfos;

class FinsRequestTemporaryStorage{
public :
	static FinsRequestTemporaryStorage* getInstance();

	bool  empty(){ return _head == NULL; }
	uint  size();
	bool  insert (FinsMessage* msg);
	bool  remove(ushort transId);	// SIDからTransIDに変更 2015/11/02
	bool  clear();
	const FinsMessage* getDataByKey(ushort transId);	// SIDからTransIDに変更 2015/11/02
	int getTimeoutMessage(FinsMessageArray &msgs);

private :
	FinsRequestTemporaryStorage() : _head(NULL) {}
	FinsRequestTemporaryStorage(FinsRequestTemporaryStorage& rhs);
	FinsRequestTemporaryStorage& operator=(const FinsRequestTemporaryStorage& rhs);
	~FinsRequestTemporaryStorage(){ clear(); }

	bool _remove(ushort transId);	// SIDからTransIDに変更 2015/11/02
	bool isTimeout() const;

private:
	///foreach
	const FinsMessage* start();
	const FinsMessage* next();
	
private :
	FinsRequestInfos *_head;
	static pthread_mutex_t mtx;
	FinsRequestInfos *now;
};

extern FinsRequestTemporaryStorage*		Rs;

#endif // __FINSREQUESTTEMPORARYSTORAGE_H__

#endif //#ifdef DUMMY_STORAGE	//test
