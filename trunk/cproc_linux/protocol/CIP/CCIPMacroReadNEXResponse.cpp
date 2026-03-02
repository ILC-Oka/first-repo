/** @file
	@brief  マクロ用コマンド応答解析クラス・実装部
*/

//CIPでは、エンディアンを反転する必要があるため、ReadMacroResponseからコピペして作成
#include "../commonLib/Include/utl_win.h"
#include "../commonLib/Include/os9000_dummy.h"
#include <limits.h>
#include "CCIPMacroReadNEXResponse.h"
#include "CNSCommon.h"
#include "CIPCommonFunction.h"
#define DEBUG_DP  0

const int RES_DATA_SIZE = 2; ///< 応答データのサイズ(データ(2バイト))

/** 
	@brief 1チャネル分の受信データをWORD値に変換する
	@param buf [in] 受信データ
	@param cntSize [in] 受信データのサイズ(SINT/USINTなら1、他は2)
	@return 変換したデータ
*/
inline WORD getDataValue(BYTE* buf, int cntSize)
{
	WORD data = 0;
	for( int i = 0; i < cntSize; i++ )
	{
		data = data << 8;
		data += (buf[i] & 0xFF);
	}
	return data;
}


/** 
	@brief ビットデータ書き出し
	@param  buf  [in] 受信データ
	@param  size  [in] バッファサイズ(未使用)
	@return true/false
*/
bool  CCIPMacroReadNEXResponse::setBitData(BYTE *buf, int size)
{
	CIP_DEBUG_PRINT("CCIPMacroReadNEXResponse::setBitData#buf=%X, size=%d\n", buf, size );
	if( buf == NULL ) return false;
	int idid = 0;
	unsigned short *data = (unsigned short*)buf;
	bool result;
	WORD  val;

	areaLock();
	int id = 0;
	int setSize = 0;
	while( id < type.getDataNum())
	{
		for( unsigned short i = 0; i < 16; i++ )
		{
			// 2007.10.10	[NSV680]CIP対応:播戸: CMEMREAD($B)時のエンディアン補正
			unsigned short	word = (unsigned short)(*(BYTE*)data) | ((unsigned short)(((BYTE*)data)[1]) << 8);
			if( type.getBitPlace(id) == BIT(i) ){
				val = (( word & type.getBitPlace(id)) > 0) ? 1 : 0;
				CIP_DEBUG_PRINT("CCIPMacroReadNEXResponse::setBitData# val=%d\n", val );
				if((result = setNext(id+1, val)) == false ) break;
				id++;
				if( id >= type.getDataNum()) break;
			}
		}
		data++;
		setSize += sizeof(short);
		if(setSize > size) break;
	}
	areaUnlock();
	return result;
}

/** 
	@brief  データ書き出し
	@param  buf  [in] 受信データ
	@param  size    [in] 受信データサイズ
	@param  cntSize [in] (SINT/USINTなら1、他は2)
	@return true/false
*/
bool  CCIPMacroReadNEXResponse::setData(BYTE *buf, int size, int cntSize)
{
	CIP_DEBUG_PRINT("CCIPMacroReadNEXResponse::setData size=%d type.getDataNum()=%d\n",size,type.getDataNum());
	if( buf == NULL ) return false;

	bool result;
	int setSize = 0;

	areaLock();
	for(int i = 0; i < type.getDataNum(); i++)
	{
		WORD data = 0;
		if(cntSize == 2){
			data = (buf[1] << 8) | buf[0];
		}else{
			data = buf[0];
		}
		CIP_DEBUG_PRINT("CCIPMacroReadNEXResponse::setData data=%x \n",data);
		if( (result = setNext(i+1, (BYTE*)&data)) == false ) break;
		buf+=cntSize;
		setSize += cntSize;
		if(setSize > size) break;
	}
	areaUnlock();
	return result;
}

/** 
	@brief 受信データ解析
	@param _host [in] ホスト番号
	@param buf [in] レスポンスコードのバッファ
	@param size [in] レスポンスコードのサイズ
	@param _cmdType [in] コマンド種別
	@param hostType [in] ホストタイプ
	@param finsAddr [in] コマンド送信時のFinsアドレス
	@return true/false
*/
bool CCIPMacroReadNEXResponse::set(short _host, BYTE *buf, int size, int _cmdType, int hostType, BYTE* finsAddr)
{
	CIP_DEBUG_PRINT("CCIPMacroReadNEXResponse::set#host=%d, buf=%X, size=%d, cmdType=%d, hostType=%d, finsAddr=%X\n", _host, buf, size, _cmdType, hostType, finsAddr );
	
	const BYTE*		pCmdData = sendcmdData->getBuffer();//送信コマンドデータ列を取得
	const BYTE*		pCmdBoolChk = cmdCipBoolChk->getBuffer();
	
	//正常終了のレスポンスの場合にデータチェックする、レスポンスがすでにエラーの場合はデータチェックせず、後の処理でエラーをセットする
	if( 0 == memcmp(&buf[ERROROFFSET_CIPRESPONSE],CIP_NOMAL_RESPCODE, sizeof(CIP_NOMAL_RESPCODE)) ){
		checkDataBytesize(pCmdData, buf);//送受信データのサイズ比較
	}
	
	if(false == CCIPMacroResponse::set(_host, buf, size, _cmdType, hostType, finsAddr)) return false;

	//正常応答でデータが無い場合
	if(size == 4) return true;
	if( finsAddr == NULL ) return false;
	
	bool result = true;
	if(size > 0){
		CIP_DEBUG_DUMP( (char*)buf, size );
		CIP_DEBUG_DUMP( (char*)finsAddr, CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE );
		
		int numberOfValues = getWORD_BYTE_LHToValue(&buf[HEADEROFFSET_CIPRESPONSE]);
		int dataByteSize = getWORD_BYTE_LHToValue(&buf[VALUEOFFSET_CIPRESPONSE]);
		
		CIP_DEBUG_PRINT("CCIPMacroReadNEXResponse::numberOfValues=%d dataByteSize=%d \n",numberOfValues,dataByteSize );
		
		int valueOffset = VALUEOFFSET_CIPRESPONSE + numberOfValues * CIPRESPONSE_DATABYTESIZE;
		BYTE*	pbuf = buf + valueOffset;
		BYTE	swapBuf;
		int adjustment_count;
		
		if( IsBYTEType( finsAddr[CIP_ACCESSKEY_SIZE] ) ){
			CIP_DEBUG_PRINT("CCIPMacroReadNEXResponse::IsBYTEType dataByteSize=%d \n",dataByteSize );
			result = setData(pbuf, size - valueOffset, sizeof(BYTE));
		}
		else if( IsNEXStringType( finsAddr[CIP_ACCESSKEY_SIZE] )){//STRING型のレスポンスデータを補正する
			CIP_DEBUG_PRINT("CCIPMacroReadNEXResponse::IsNEXStringType dataByteSize=%d \n",dataByteSize );
			adjustment_count = (dataByteSize/RES_DATA_SIZE) + (dataByteSize % RES_DATA_SIZE);
			for(int j = 0; j < adjustment_count; j++){
				swapBuf = pbuf[1];
				pbuf[1] = pbuf[0];
				pbuf[0] = swapBuf;
				pbuf += RES_DATA_SIZE;
			}
			pbuf = buf + valueOffset;
			result = setData(pbuf, size - valueOffset, sizeof(WORD));
		}
		else if(0 == type.getBitPlace(0)){
			result = setData(pbuf, size - valueOffset, sizeof(WORD));
		}else{
			CIP_DEBUG_PRINT( "bool dataByteSize=%d pCmdBoolChk=%x\n", dataByteSize,pCmdBoolChk[0] );
			if( pCmdBoolChk[0] == 1 ){
				if( dataByteSize%RES_DATA_SIZE == 1 ){//奇数バイト読み込み
					//先頭のみ補正
					CIP_DEBUG_PRINT( "size1=%d \n", size - valueOffset );
					adjustment_count = (dataByteSize/RES_DATA_SIZE) + (dataByteSize % RES_DATA_SIZE);
					memmove(pbuf + 1 , pbuf, dataByteSize );
					pbuf[0] = 0;	//先頭の補足
				}else{//偶数バイト読み込み
					//先頭と最後尾の補正
					CIP_DEBUG_PRINT( "size2=%d \n", size - valueOffset );
					adjustment_count = (dataByteSize/RES_DATA_SIZE);
					memmove(pbuf + 1 , pbuf, size - valueOffset );
					pbuf[0] = 0;	//先頭の補足
					pbuf += ( RES_DATA_SIZE * adjustment_count );
					
					memmove(pbuf + 2 , pbuf + 1, size - valueOffset );
					pbuf[1] = 0;	//最後尾の補足
					pbuf = buf + valueOffset;
				}
			}
			result = setBitData(pbuf, size - valueOffset);
		}
	}
	return result;
}

