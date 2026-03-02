/** @file
	@brief プロトコルレイヤ・$SB/$SWデータ書き込み用クラス
*/
#include "CprocCommonInclude.h"

#include "SBSWNormalWriteRequest.h"

/**	
	@brief Finsアドレスのセット
	読み出し時に使用
	@param _id [in] ID番号
	@param _data [in] Finsアドレス
	@return true/false
*/
bool SBSWNormalWriteRequest::setData(const BYTE* _data, int len, AddressDataType& regData)
{
	if( _data == NULL || len <= 0 ) return false;
	if(CFinsRequest::getFrameSize() <= 0) return false;
	BYTE* dataBuf = (BYTE*)_data;
	int l_len = 0;
	for( int i = 0; i < regData.getDataNum(); i++ )
	{
		set(&_data[l_len]);
		BYTE wData[2];
		wData[0] = (regData.getId(i) >> 8) & 0xFF;
		wData[1] = regData.getId(i) & 0xFF;
		set(wData, sizeof(WORD));
		l_len += ADDRESS_OFFSET;
	}
	return true;
}

/** 
	@brief コマンド送受信とレスポンスデータを通知する処理
	@return true/false
*/

bool SBSWNormalWriteRequest::call()
{
	int size;
	const BYTE* buf;
	bool  result = true;
	buf = getNext(&size);
	if (size <= 0) return false;
	SBDataSet sbData;  ///<SB共有メモリ操作用オブジェクト
	SWDataSet swData;  ///<SW共有メモリ操作用オブジェクト
	SBSWDataSet *memData = NULL;
	short hostId = getHostNo();
	int l_len = 0;
	while( l_len < size )
	{
		//破棄モードの時は戻る。
		if(getComMode() == protocolstate::TRASH) return false;
		//SB読み出し指定
		if( buf[l_len] == 0x84 || buf[l_len] == 0x04 ){
			memData = &sbData;
		//SW読み出し指定
		}else if (buf[l_len] == 0x86 || buf[l_len] == 0x06){
			memData = &swData;
		}else{
			l_len += (ADDRESS_OFFSET + 2);
			continue;
		}
		WORD tmp = memData->getAddrValue(&buf[l_len]);
		l_len += ADDRESS_OFFSET;
		result = memData->set(tmp, &buf[l_len]);
		l_len += 2;
	}
	return true;
}

