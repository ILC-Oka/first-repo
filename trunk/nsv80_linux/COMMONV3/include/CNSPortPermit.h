/** @file
	@brief ポート使用許可・禁止制御クラス・宣言部
*/

#ifndef  __CNS_PORT_PERMIT_H__
#define  __CNS_PORT_PERMIT_H__

#include "nsconst.h"

using namespace nsconst;

static char *CNS_PORT_PERMIT = "CNS_PORT_PERMIT";
static char *CNS_EV_PORT_PERMIT = "CNS_EV_PORT_PERMIT";

/** @class
	@brief ポート使用許可・禁止制御クラス
	RUNが3225コマンドをダイレクトに発行するため、
	Serial A、Serial Bに対し、排他制御をかける
*/
class CNSPortPermit {
public:
	CNSPortPermit();
	bool prohibit(short host);
	bool permit(short host);
	bool check(short host);
	bool prohibit(short host, short serialFlg);
	bool permit(short host, short serialFlg);
	bool ev_prohibit();
	bool ev_permit();
	void destroy();
	~CNSPortPermit(){}
private:
/// [NSV670] ﾎﾟｰﾄ使用可能検査
//	bool lock();
//	bool unLock();
	bool lock(short host);
	bool unLock(short host);
	static semaphore *sem;
	static semaphore *ev_sem;
};

#endif //__CNS_PORT_PERMIT_H__
