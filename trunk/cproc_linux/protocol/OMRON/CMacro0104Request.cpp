/** @file
	@brief マクロ用・0104送信要求コマンドクラス・実装部
*/
#include "CprocCommonInclude.h"

#include "CMacro0104Request.h"
#include "ReadMacroResponse.h"

static const BYTE HEAD[] = {0x01, 0x04};

/** 
	@brief コンストラクタ
	@param 
*/
CMacro0104Request::CMacro0104Request()
	: CFinsRequest(ADDRESS_OFFSET)
{
}

/** 
	@brief コンストラクタ
	@param 
*/
CMacro0104Request::CMacro0104Request(CNSPort *_port)
	: CFinsRequest(ADDRESS_OFFSET, _port)
{
}

/**	
	@brief アドレス情報の取得
	@param _data [in] 登録アドレス群
	@param len [in] 登録アドレス長
	@param regData [in] 登録情報
	@return 成功／失敗
*/
bool CMacro0104Request::setData(const BYTE* _data, int len, AddressDataType& regData)
{
	if( _data == NULL || len <= 0 ) return false;
	if( getFrameSize() <= 0 ) return false;
	
	type = regData;
	return true;
}

/**	
	@brief 優先処理対象アドレスとそれ以外のアドレスのセット	
	@param priorInf [in] 優先処理対象登録アドレス群
	@param nomalInf [in] 優先処理対象以外のアドレス群
	@param dwordInf [in] 
	@return 成功／失敗
*/
bool CMacro0104Request::setOptimizedData(CBinBuff* priorInf, CBinBuff* nomalInf, CBinBuff* dwordInf)
{
	//優先処理未対応
	if( priorInf != NULL ) return false;
	if( nomalInf == NULL ) return false;
	if( getFrameSize() <= 0 ) return false;
	
	CFinsRequest::set(HEAD, sizeof(HEAD));
	int len = nomalInf->getLen();
	int l_len = 0;
	const BYTE* bufP = nomalInf->getBuffer();
		while(l_len < len)
	{
		set(&bufP[l_len]);
		l_len += ADDRESS_OFFSET;
	}
	return true;
}

/** 
	@brief コマンドクリア
	@param なし
*/
void CMacro0104Request::clear()
{
	type.dataClear();
	CFinsRequest::clear();
}
/** 
	@brief コマンド送受信とレスポンスデータを渡す処理
	@param なし
	@return true/false
*/
bool CMacro0104Request::call()
{
	BYTE buf[RECEIVE_BUF_SIZE];
	memset(static_cast<void*>(buf), 0, sizeof(buf));
	int recSize;
	BYTE address[ADDRESS_OFFSET];
	if (false == CFinsRequest::call(buf, sizeof(buf), &recSize, address)) return false;
	
	///@todo　応答を0101風に加工(MacroとMonitorのリクエストが統合できればいらなくなるかも)↓
	int i = 4;
	int count = 5;
	///@todo 暫定　ＴＵ／ＣＵ考慮
	int offsetSize = 2;
	if( getHostInfo().getHostType() < MULTI_VENDOR_HOST_BIT && (buf[i] == 0x01 || buf[i] == 0x09)){
		offsetSize = 1;
	}

	while(i < recSize)
	{
		memmove(&buf[i], &buf[i+1],offsetSize);
		i+=offsetSize;
		recSize--;
	}
	///@todo　応答を0101風に加工(MacroとMonitorのリクエストが統合できればいらなくなるかも)↑
	
	ReadMacroResponse resObj(type);
	if (false == CFinsRequest::setRespData(&resObj, buf, recSize, address)){
		printf("Macro0104Request call error\n");
		return false;
	}
	return true;
}

