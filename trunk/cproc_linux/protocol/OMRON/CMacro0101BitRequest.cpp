/** @file
	@brief マクロ用・0101送信要求コマンドクラス・実装部
*/
#include <stdio.h>
#include <string.h>
#include "../commonLib/Include/utl_win.h"
#include "../commonLib/Include/os9000_dummy.h"
#include "maui_dummy.h"
#include "finsgateway_dummy.h"
#include <limits.h>
#include "CMacro0101BitRequest.h"
#include "ReadMacroResponse.h"

static const BYTE HEAD[] = {0x01, 0x01};
/** 
	@brief コンストラクタ
	@param 
*/
CMacro0101BitRequest::CMacro0101BitRequest()
	: CFinsRequest(ADDRESS_OFFSET)
{
}

/** 
	@brief コンストラクタ
	@param 
*/
CMacro0101BitRequest::CMacro0101BitRequest(CNSPort *_port)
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
bool CMacro0101BitRequest::setData(const BYTE* _data, int len, AddressDataType& regData)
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
bool CMacro0101BitRequest::setOptimizedData(CBinBuff* priorInf, CBinBuff* nomalInf, CBinBuff* dwordInf)
{
	//優先処理未対応
	if( priorInf != NULL ) return false;
	if( nomalInf == NULL ) return false;
	if( getFrameSize() <= 0 ) return false;
	
	CFinsRequest::set(HEAD, sizeof(HEAD));
	int len = nomalInf->getLen();
	const BYTE* bufP = nomalInf->getBuffer();
	
	//開始アドレスをセット
	set(&bufP[0]);
	//読み出し要素数はsort＋optimize済みバッファ長／アドレスサイズ
	//でたらめなデータが入ってくる場合を想定するべき？
	short setNum = len / ADDRESS_OFFSET;
	//読み出し要素数をセット
	return set((const BYTE*)&setNum, 2);
}

/** 
	@brief コマンドクリア
	@param なし
*/
void CMacro0101BitRequest::clear()
{
	type.dataClear();
	CFinsRequest::clear();
}
/** 
	@brief コマンド送受信とレスポンスデータを渡す処理
	@param なし
	@return true/false
*/
bool CMacro0101BitRequest::call()
{
	BYTE buf[RECEIVE_BUF_SIZE];
	memset(static_cast<void*>(buf), 0, sizeof(buf));
	int recSize;
	BYTE address[4];
	if (false == CFinsRequest::call(buf, sizeof(buf), &recSize, address)) return false;
	ReadMacroResponse resObj(type);
	if (false == CFinsRequest::setRespData(&resObj, buf, recSize, address)){
		return false;
	}
	return true;
}

