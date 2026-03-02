/** @file
	[NSV821C] 2009.07.31 Modbusビット読出し対応 新規作成 kajikawa
	@brief プロトコルレイヤ・0101コマンド受信要求実行
*/

#include "../commonLib/Include/utl_win.h"
#include "../commonLib/Include/os9000_dummy.h"
#include <limits.h>
#include "CFins0101BitResponse.h"

static const int READDATA_BYTE_OFFSET = 1; ///< 応答用データオフセットサイズ

/**
	@brief レスポンスデータ(バイト)を共有メモリ用データに変換する
*/
static bool makeResponseFromByteToBit(BYTE* buf, int place, WORD bitPlace, int bufSize, WORD& data)
{
	if( place* READDATA_BYTE_OFFSET >= bufSize ) return false;
	data = static_cast<WORD>(buf[place]);
	return true;
}

/**
	@brief 受信したレスポンスコードを共有メモリにセットする
	@param _host [in] ホスト番号
	@param buf [in] レスポンスコードのバッファ
	@param size [in] レスポンスコードのサイズ
	@param _cmdType [in] コマンド種別
	@param finsAddr [in] コマンド送信時のFinsアドレス
	@return 成功/失敗
*/
bool CFins0101BitResponse::set(short _host, BYTE *buf, int size, int _cmdType, int hostType, BYTE* finsAddr)
{
	if(false == CFinsResponse::set(_host, buf, size, _cmdType, hostType, finsAddr)){
		return false;
	}
	if(0 == ( size - 4 )) return true;
	if( cmdData == NULL )  return false;
	const BYTE* baseCmdData = cmdData->getBuffer();
	
	makeResponse = makeResponseFromByteToBit;  
	if( true ==  setReadData(buf+4, size-4) )
	{
		return true;
	}
	return false;
}


