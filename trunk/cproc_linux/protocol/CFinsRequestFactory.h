/** @file
	@brief Finsリクエストオブジェクト生成クラス
*/

#ifndef  ___CFINS_REQUEST_FACTORY_H___
#define  ___CFINS_REQUEST_FACTORY_H___
#include "ConfigData.h"
#include "nsconst.h"
using namespace configdata;

#include "CFins0104Request.h"
#include "CFins0102Request.h"
#include "CFins2301Request.h"
#include "CFinsBit0102Request.h"
// 2008.01.08	[NSV800] Modbus機器対応
#include "CFinsBitSet0102Request.h"

#include "CFins0111Request.h"
#include "CFins0101Request.h"
#include "SBSWNormalMonitorRequest.h"
#include "SBSWNormalWriteRequest.h"
#include "CFinsUserCmdRequest.h"
#include "CFins0111_0101Request.h"
///暫定
#include "CMacro0101Request.h"
#include "CMacro0104Request.h"

// 2006.01.16	[NSV660]マルチベンダ(Siemens)対応
#include "CFinsSiemens0101Request.h"
#include "CFinsSiemens0102Request.h"
#include "CFinsSiemens2301Request.h"
#include "CMacroSiemens0101Request.h"
#include "CFinsSiemensBit0102Request.h"

// 2006.03.27	[NSV660]新温調ユニット(EJ1/E5CN)対応
#include "CFinsEx0101Request.h"
#include "CFinsEx0102Request.h"
#include "CFinsExBit0102Request.h"
#include "CMacroEx0101Request.h"

// 2006.06.19	[NSV660]計算機リンク対応
#include "CFinsEx2301Request.h"

// 2007.11.15	[NSV700E] RockWell DF1対応
#include "CFinsExDwordBit0102Request.h"
//[2008.3.24][CJ2/EIP対応][植田]
#include "CCIPGetMemoryMultipleRequest.h"
#include "CCIPSetMemoryRequest.h"
#include "CCIPSetMemoryBitRequest.h"
#include "CCIPSetMemoryBitRMWRequest.h"
#include "CCIPGetVariableAddressListRequest.h"
#include "CCIPMacroGetMemoryMultipleRequest.h"
#include "CCIPIdentityRequest.h"
// 2008.02.18	[NSV800]CIP-FINSカプセル[播戸]
#include "CCipFinsCapsuleRequest.h"
//[2009.12.01? [NEX / NJ correspondence] [kajikawa]
#include "CCIPGetVariableAccessKeyListRequest.h"
#include "CCIPGetVariableMultipleByAccessKeyRequest.h"
#include "CCIPSetVariableMultipleByAccessKeyRequest.h"
#include "CCIPSetVariableMultipleByAccessKeyBitRequest.h"
#include "CCIPMacroGetVariableMultipleRequest.h"

/** @class
	@brief Request Factoryクラス
	
	@todo 1.	2007.11.13 [NSV700E] 2ワードアドレス用ビット書き込みクラス追加 
	@todo 2.	2008.01.10 [NSV800] 0102ビット書き込みクラス追加
*/
class CFinsRequestFactory {
public:
	/// コンストラクタ
	CFinsRequestFactory(){}
	/// デストラクタ
	~CFinsRequestFactory(){}
	/// リクエストオブジェクトの生成
	CNSRequest * create(int formatType){
		
		switch(formatType)
		{
		case configdata::FINS_0101:
			return new CFins0101Request();
			break;
		case configdata::FINS_0104:
			return new CFins0104Request();
			break;
		case configdata::FINS_0111:
			return new CFins0111Request();
			break;
		case configdata::FINS_0102:
			return new CFins0102Request();
			break;
		case configdata::FINS_0102_BIT:
			return new CFinsBit0102Request();
			break;
		case configdata::FINS_2301:
			return new CFins2301Request();
			break;
		case configdata::SHARED_MEM_READ:
			return new SBSWNormalMonitorRequest();
			break;
		case configdata::SHARED_MEM_WRITE:
			return new SBSWNormalWriteRequest();
			break;
		case configdata::FINS_FREE_FORMAT:
			return new CFinsUserCmdRequest();
			break;
		case configdata::FINS_0111_0101:
			return  new CFins0111_0101Request();
			break;
		case READ_MACRO_0101:
			return new CMacro0101Request();
			break;
		case READ_MACRO_0104:
			return new CMacro0101Request();
			break;

		// 2006.02.27	[NSV660]マルチベンダ(Siemnes)対応
		// 以下、シーメンス専用
		case configdata::FINS_SIEMENS_0101:
			return new CFinsSiemens0101Request();
			break;
		case configdata::FINS_SIEMENS_0102:
			return new CFinsSiemens0102Request();
			break;
		case configdata::FINS_SIEMENS_0102_BIT:
			return new CFinsSiemensBit0102Request();
			break;
		case configdata::FINS_SIEMENS_2301:
			return new CFinsSiemens2301Request();
			break;
		case READ_MACRO_SIEMENS_0101:
			return new CMacroSiemens0101Request();
			break;
		case READ_MACRO_SIEMENS_0104:
			return new CMacroSiemens0101Request();
			break;

		// 2006.03.27	[NSV660]新温調ユニット(EJ1/E5CN)対応
		// 以下、拡張コマンド用
		case configdata::FINS_EX0101:
			return new CFinsEx0101Request();
			break;
		case configdata::FINS_EX0104:
			break;
		case configdata::FINS_EX0111:
			break;
		case configdata::FINS_EX0102:
			return new CFinsEx0102Request();
			break;
		case configdata::FINS_EX0102_BIT:
			return new CFinsExBit0102Request();
			break;
		case configdata::FINS_EX2301:
			return new CFinsEx2301Request();
			break;
		case configdata::FINS_EX0111_0101:
			break;
		case READ_MACRO_EX_0101:
			return new CMacroEx0101Request();
			break;
		case READ_MACRO_EX_0104:
			return new CMacroEx0101Request();
			break;
		// todo 1.
		case configdata::FINS_EX_DWORD_0102_BIT:
			return new CFinsExDwordBit0102Request();
			break;
		// todo 2.
		case configdata::FINS_0102_BIT_SET:
			return new CFinsBitSet0102Request();
			break;

		//[NSV800]CJ2/EIP対応
		case configdata::CIP_GETADDRESSMULTIPLE:
			return new CCIPGetMemoryMultipleRequest();
		case configdata::CIP_SETADDRESS:
			return new CCIPSetMemoryRequest();
		case configdata::CIP_SETADDRESS_BIT:
			return new CCIPSetMemoryBitRequest();
		case configdata::CIP_SETADDRESS_BITRMW:
			return new CCIPSetMemoryBitRMWRequest();
		case configdata::CIP_GET_VARIABLE_ADDRESS_LIST:
			return new CCIPGetVariableAddressListRequest();
		case configdata::CIP_IDENTITY_NORMAL:
			return new CCIPIdentityRequest( IDENTITYREQUEST_NORMAL );
		case configdata::CIP_IDENTITY_PRIOR:
			return new CCIPIdentityRequest( IDENTITYREQUEST_PRIOR );
		case READ_MACRO_CJ2EIP:
			return new CCIPMacroGetMemoryMultipleRequest();
		// 2008.02.18 [NSV800] 
		case configdata::CIP_FINS_CAPSULE:
			return new CCipFinsCapsuleRequest();

			// 2009.12.01 [NSV 840] kajikawa: NEX-NJ compliant
		case configdata::CIP_GET_VARIABLE_ACCESS_KEY_LIST:
			return new CCIPGetVariableAccessKeyListRequest();
		case configdata::CIP_GETACCESSKEYMULTIPLE:
			return new CCIPGetVariableMultipleByAccessKeyRequest();
		case READ_MACRO_NEX_NJ:
			return new CCIPMacroGetVariableMultipleByAccessKeyRequest();
		case configdata::CIP_SETACCESSKEYMULTIPLE:
			return new CCIPSetVariableMultipleByAccessKeyRequest();
		case configdata::CIP_SETACCESSKEYMULTIPLE_BIT:
			return new CCIPSetVariableMultipleByAccessKeyBitRequest();
		default:
			break;
		}

		return NULL;
	}
};

#endif


