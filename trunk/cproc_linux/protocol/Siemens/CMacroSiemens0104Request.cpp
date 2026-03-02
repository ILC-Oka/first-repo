/** @file
	@brief マクロ用・0104送信要求コマンドクラス・実装部
*/

#include "CMacroSiemens0104Request.h"

// 2006.02.02	[NSV660]マルチベンダ対応(Siemens)
#include "SiemensReadMacroResponse.h"

#define SIEMENS_ADDRESS_OFFSET	6

static const BYTE HEAD[] = {0x01, 0x04};
/** 
	@brief コンストラクタ
	@param 
*/
CMacroSiemens0104Request::CMacroSiemens0104Request()
	: CFinsRequest(SIEMENS_ADDRESS_OFFSET)
{
}

/** 
	@brief コンストラクタ
	@param 
*/
CMacroSiemens0104Request::CMacroSiemens0104Request(CNSPort *_port)
	: CFinsRequest(SIEMENS_ADDRESS_OFFSET, _port)
{
}

/**	
	@brief アドレス情報の取得
	@param _data [in] 登録アドレス群
	@param len [in] 登録アドレス長
	@param regData [in] 登録情報
	@return 成功／失敗
*/
bool CMacroSiemens0104Request::setData(const BYTE* _data, int len, AddressDataType& regData)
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
	@param dwordInf [in] 2ワード扱いのデータ
	@return 成功／失敗
*/
bool CMacroSiemens0104Request::setOptimizedData(CBinBuff* priorInf, CBinBuff* nomalInf, CBinBuff* dwordInf)
{
	//優先処理未対応
	if( priorInf != NULL ) return false;
	if( nomalInf == NULL ) return false;
	if( getFrameSize() <= 0 ) return false;
	
	CFinsRequest::set(HEAD, sizeof(HEAD));
	int len = nomalInf->getLen();
	const BYTE* bufP = nomalInf->getBuffer();
	if( len == 0 && dwordInf != NULL ){
		len = dwordInf->getLen();
		bufP = dwordInf->getBuffer();
	}
	//開始アドレスをセット
	int l_len = 0;
	while(l_len < len) {
		set(&bufP[l_len]);
		l_len += SIEMENS_ADDRESS_OFFSET;
	}

	return true;
}

/** 
	@brief コマンドクリア
	@param なし
*/
void CMacroSiemens0104Request::clear()
{
	type.dataClear();
	CFinsRequest::clear();
}
/** 
	@brief コマンド送受信とレスポンスデータを渡す処理
	@param なし
	@return true/false
*/
bool CMacroSiemens0104Request::call()
{
	BYTE buf[RECEIVE_BUF_SIZE];
	memset(static_cast<void*>(buf), 0, sizeof(buf));
	int recSize;
	BYTE address[6];

	memcpy(address, &buf[2], 6);

	if (false == CFinsRequest::call(buf, sizeof(buf), &recSize, address)) return false;

	// 応答を0101風に加工
	int i = 4;
	while(i < recSize)
	{
		memmove(&buf[i], &buf[i+1],2);
		i+=2;
		recSize--;
	}

	SiemensReadMacroResponse resObj(type, address[0]);
	if (false == CFinsRequest::setRespData(&resObj, buf, recSize, address)){
		return false;
	}
	return true;
}

