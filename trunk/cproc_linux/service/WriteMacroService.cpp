/** @file
	@brief  書き込み用Finsデバイスサービスクラス・実装部
*/
#include "CprocCommonInclude.h"
#include "WriteMacroService.h"
#include "MonitorControl.h"
#include "CFinsRequestManager.h"
#include "MacroResponse.h"

/**
	@brief エラー送信
	@param  code [in] エラーコード
	@param  host [in] ホスト番号
	@return true
*/
bool WriteMacroService::sendError(int code, short host)
{
	Thread_Unsuspendable lock;
	if( code == COMMAND_NOTFOUND ){
		BYTE res[RESPCODE_ENDCODE_SIZE] = {0,0,0x11,0x02,0x00,0x00,0x00,0x00};
		CNSMacroError err;
		err.set(MACRO_CMD, host,res,0);
	}else{
		CNSMacroError err;
		BYTE res[RESPCODE_ENDCODE_SIZE] = {0,0,0x11,0x0b,0x00,0x00,0x00,0x00};
		err.set(MACRO_CMD,host,res,0);
	}
	MacroResponse  macroArea;
	macroArea.setUpdateFlag(true);
	return true;
}


/**
	@brief リクエストに対する個別処理
	@param なし
	///WriteCmemの場合、自動復帰なしにする
	@return true/false
*/
bool WriteMacroService::setAdvanceData()
{
	bool res = false;
	if( p_Request != NULL ){
		for( int i = 0; i < p_MaxCount; i++ )
		{
			if(p_Request[i] != NULL ){
				p_Request[i]->getHostInfo().setAutoRevMode(false);
				res = true;
			}
		}
	}
	return res;
}

