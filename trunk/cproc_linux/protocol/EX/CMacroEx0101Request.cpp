/** @file
	@brief マクロ用・0101送信要求コマンドクラス・実装部
*/
#include "CprocCommonInclude.h"

#include "CMacroEx0101Request.h"
#include "ExReadMacroResponse.h"

#define EX_ADDRESS_OFFSET 6

static const BYTE HEAD[] = {0x01, 0x01};
/** 
	@brief コンストラクタ
	@param 
*/
CMacroEx0101Request::CMacroEx0101Request()
	: CFinsRequest(EX_ADDRESS_OFFSET)
{
}

/** 
	@brief コンストラクタ
	@param 
*/
CMacroEx0101Request::CMacroEx0101Request(CNSPort *_port)
	: CFinsRequest(EX_ADDRESS_OFFSET, _port)
{
}

/**	
	@brief アドレス情報の取得
	@param _data [in] 登録アドレス群
	@param len [in] 登録アドレス長
	@param regData [in] 登録情報
	@return 成功／失敗
*/
bool CMacroEx0101Request::setData(const BYTE* _data, int len, AddressDataType& regData)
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
bool CMacroEx0101Request::setOptimizedData(CBinBuff* priorInf, CBinBuff* nomalInf, CBinBuff* dwordInf)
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
	set(&bufP[0]);
	//読み出し要素数はsort＋optimize済みバッファ長／アドレスサイズ
	//でたらめなデータが入ってくる場合を想定するべき？
	short setNum = len / EX_ADDRESS_OFFSET;
	//読み出し要素数をセット
	return set((const BYTE*)&setNum, 2);
}

/** 
	@brief コマンドクリア
	@param なし
*/
void CMacroEx0101Request::clear()
{
	type.dataClear();
	CFinsRequest::clear();
}
/** 
	@brief コマンド送受信とレスポンスデータを渡す処理
	@param なし
	@return true/false
*/
bool CMacroEx0101Request::call()
{
	BYTE buf[RECEIVE_BUF_SIZE];
	memset(static_cast<void*>(buf), 0, sizeof(buf));
	int recSize;
	BYTE address[6];

	memcpy(address, &buf[2], 6);

	if (false == CFinsRequest::call(buf, sizeof(buf), &recSize, address)) return false;
	ExReadMacroResponse resObj(type);
	if (false == CFinsRequest::setRespData(&resObj, buf, recSize, address)){
		printf("Macro0101Request call error\n");
		return false;
	}
	return true;
}

