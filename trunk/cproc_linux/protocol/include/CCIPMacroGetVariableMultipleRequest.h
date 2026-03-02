/** @file
	@brief マクロ用・CCIPMacroGetVariableMultipleByAccessKeyRequest送信要求コマンドクラス・宣言部
*/
#ifndef __CMACRO_GETVARIABLEMULTIPLE_REQUEST_H__
#define __CMACRO_GETVARIABLEMULTIPLE_REQUEST_H__

#include "nsconst.h"
#include "ccipcommon.h"
#include "CCIPGetVariableMultipleByAccessKeyRequest.h"
#include "CCIPMacroReadNEXResponse.h"

class CCIPMacroGetVariableMultipleByAccessKeyRequest : public CCIPGetVariableMultipleByAccessKeyRequest {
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
		BYTE address[CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE] = {0};
		if (false == CCIPGetVariableMultipleByAccessKeyRequest::call(buf, sizeof(buf), &recSize, address )) return false;

		CIP_DEBUG_PRINT("CCIPMacroGetVariableMultipleByAccessKeyRequest call\n");
		CCIPMacroReadNEXResponse	resObj(type,&nowSendCIPCmd,&nowCIPBOOLChk);
		if (false == CCIPGetVariableMultipleByAccessKeyRequest::setRespData(&resObj, buf, recSize, address)){
			CIP_DEBUG_PRINT("CCIPMacroGetVariableMultipleByAccessKeyRequest call error\n");
			return	false;
		}
		return	true;
	}
};

#endif //__CMACRO_GETVARIABLEMULTIPLE_REQUEST_H__
