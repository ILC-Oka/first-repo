/** @file
	@brief マクロ用・CCIPMacroGetMemoryMultipleRequest送信要求コマンドクラス・宣言部
*/
#ifndef __CMACRO_GETMEMORYMULTIPLE_REQUEST_H__
#define __CMACRO_GETMEMORYMULTIPLE_REQUEST_H__

#include "nsconst.h"
#include "ccipcommon.h"
#include "CCIPGetMemoryMultipleRequest.h"
#include "CCIPMacroReadResponse.h"

class CCIPMacroGetMemoryMultipleRequest : public CCIPGetMemoryMultipleRequest {
public:
	/** 
	@brief コマンド送受信とレスポンスデータを渡す処理
	@param なし
	@return true/false
	*/
	virtual bool call(){
		BYTE	buf[RECEIVE_BUF_SIZE];
		memset(static_cast<void*>(buf), 0, sizeof(buf));
		int		recSize;
		BYTE address[CIP_ADDRESS_OFFSET] = {0};
		if (false == CCIPGetMemoryMultipleRequest::call(buf, sizeof(buf), &recSize, address )) return false;
		
		CCIPMacroReadResponse	resObj(type);
		if (false == CCIPGetMemoryMultipleRequest::setRespData(&resObj, buf, recSize, address)){
			CIP_DEBUG_PRINT("CCIPMacroGetMemoryMultipleRequest call error\n");
			return	false;
		}
		return	true;
	}
};

#endif //__CMACRO_GETMEMORYMULTIPLE_REQUEST_H__
