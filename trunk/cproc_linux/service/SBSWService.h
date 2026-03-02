/** @file
	@brief SB/SWスレッド用設定値取得クラス・宣言部
*/
#ifndef ___SBSW_SERVICE_H___
#define ___SBSW_SERVICE_H___

#include "CFinsService.h"
#include "SbConfig.h"
#include "SwConfig.h"
#include "SeConfig.h"
#include "ConfigData.h"
#include "Thread.h"
#include <nsbs.h>

#include "CFinsDecoder.h"
#include "mes_common.h"
using namespace CprocMessage;
const int BIN_SYSMENU_DISPLAY_NO = 4000;
const int BCD_SYSMENU_DISPLAY_NO = 0x4000;

/** @class
	@brief  SB/SWスレッド用設定値取得クラス
	SBSW設定情報の設定を取得＆セットする。設定情報はSB用情報(群)、
	SW用情報(群)の順にバッファ内セットされたものをRunから受信する。
	
	@todo 1. 2007.08.06 [NSV700] 変数種別の取得を別メソッド化 \n
*/
class SBSWService : public CNSService{
public:
	SBSWService();
	virtual int exec(char* pcSend, unsigned long bufSize, unsigned long kind);
	virtual ~SBSWService();
private:
	/// todo 1. デバイス種別の取得
	virtual int GetChannelNo( CFinsDecoder* decode, SB_SW_Data* buf, int nHostType, int& channelNo );
	bool sendError(int code, short host, BYTE* _finsAddr );

	SbSwConfig*  sysConfig[SB_SW_KIND_NUM];  ///< $SB/$SW通信ホスト情報
	ConfigData   comConfig;  ///< 設定情報
};

#endif //___SBSW_SERVICE_H___

