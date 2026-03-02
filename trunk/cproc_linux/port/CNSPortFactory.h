/** @file
	@brief ポートクラスFactory（インターフェイス）・宣言部
*/

#ifndef  __CNS_PORT_FACTORY_H__
#define  __CNS_PORT_FACTORY_H__

#include "CNSPort.h"

/** @class
	@brief ポートクラス（インターフェイス）
*/
class CNSPortFactory {
public:
	/// コンストラクタ
	CNSPortFactory(){};
	/// デストラクタ
	virtual ~CNSPortFactory(){};
	/// ポートオブジェクトの作成
	virtual CNSPort * create(int _host) = 0;
private:
};

#endif //__CNS_PORT_FACTORY_H__
