/** @file
	@brief ポートマネージャークラス（インターフェイス）・宣言部
*/

#ifndef  __CNS_PORT_MANAGER_H__
#define  __CNS_PORT_MANAGER_H__

#include "nsconst.h"
#include "CFinsPort.h"
#include "CFinsPortFactory.h"

using namespace nsconst;

/** @class
	@brief ポートマネージャークラス
*/
class CNSPortManager {
public:
	/// コンストラクタ
	CNSPortManager();
	/// ポートオブジェクトの取得
	CNSPort *get(int protcol, int hostNo, int portType);
	/// デストラクタ
	~CNSPortManager();
	void incrementPriorReqCount(int hostNo);
	void CatchPort(int hostNo);
	void ReleasePort(int hostNo);
	void portLock(int hostNo);
	void portUnLock(int hostNo);
private:
	static CNSPort *ports[MAX_HOST_NUM];   ///ポートオブジェクト

};

#endif //__CNS_PORT_MANAGER_H__
