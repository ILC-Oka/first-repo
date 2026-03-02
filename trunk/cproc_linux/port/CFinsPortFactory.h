/** @file
	@brief FinsポートクラスFactory
*/

#ifndef  __CFINS_PORT_FACTORY_H__
#define  __CFINS_PORT_FACTORY_H__

#include "nsconst.h"
#include "CNSPortFactory.h"
#include "CFinsPort.h"
#include "CCIPPort.h"
#include "CEmPort.h"
#include "PLCConfig.h"
#include "CFinsTimerPort.h"
using namespace configdata;

/** @class
	@brief ポートオブジェクト作成クラス
*/
class CFinsPortFactory : public CNSPortFactory{
public:
	CFinsPortFactory(){}
	virtual ~CFinsPortFactory(){}
	/**
	@breif ポートオブジェクト生成
	@param ホストの機種種別
	*/
	virtual CNSPort *create(int portType){
		if (portType < 0){
			return NULL;
		}
		CNSPort *ports = NULL;
		
		switch (portType)
		{
		case configdata::PTMEMORY:
			ports = new CEmPort;
			break;
		
		//ユニットにタイムアウト監視在りのプロトコル
		case configdata::NTLK_1_1:
		case configdata::NTLK_1_N:
		case configdata::MITSUBISHI:
		case configdata::THERMO:
		case configdata::HLK:
		case configdata::MEMLINK:
		case configdata::SMART_SEN:
		case configdata::MODBUSTCP:
			ports = new CFinsPort;
			break;
		
		//ユニットにタイムアウト監視無しのプロトコル（タイムアウトはCprocのタイマーで検出）
		case configdata::FINS_ETHER_CLK:
			ports = new CFinsTimerPort;
			break;
		
		case configdata::EIP:
			ports = new CCIPPort;
			break;
		default:
			ports = new CFinsTimerPort; //タイムアウトはCprocのタイマーで検出
			break;
		}
		
		return ports;
	}
private:
};

#endif //__CFINS_PORT_FACTORY_H__
