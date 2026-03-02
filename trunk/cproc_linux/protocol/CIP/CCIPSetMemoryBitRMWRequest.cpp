/** @file
	@brief プロトコルレイヤ・ビット指定SetMemory送信要求コマンドクラス・実装部
	最初に読み出して、書き込む
*/
#include "CprocCommonInclude.h"

#include "CFinsRequestManager.h"
#include "CCIPSetMemoryBitRMWRequest.h"
#include "ccipcommon.h"
#include "CIPCommonFunction.h"
#include "CIPObject.h"

/** @def
	@brief CCIPSetMemoryBitRMWRequestでのみ使用するdefine
*/
static const int COMMAND_OFFSET = 2;

/** 
	@brief コンストラクタ
*/
CCIPSetMemoryBitRMWRequest::CCIPSetMemoryBitRMWRequest()
	: CCIPRequest(COMMAND_OFFSET), resObj(NULL)
{
}

/** 
	@brief コンストラクタ
	@param _port [in] ポートオブジェクトへのポインタ
*/
CCIPSetMemoryBitRMWRequest::CCIPSetMemoryBitRMWRequest(CNSPort *_port)
	: CCIPRequest(COMMAND_OFFSET, _port), resObj(NULL)
{
}

/** 
	@brief  送信コマンド組み立て
	@param _buf [out] 送信コマンド文字列
	@return  コマンドサイズ
*/

int  CCIPSetMemoryBitRMWRequest::getCmdBuf( BYTE* _buf )
{
	int bufSize;
	const BYTE* setBuf;
	setBuf = getNext(&bufSize);
	if((bufSize <= 0) && ( getCmdCount() > 0 )){
		setBuf = getBegin(&bufSize);
	}
	//GetMemoryMultipleコマンドに置き換えて送信
	memcpy(_buf, setBuf, GETMEMORYMUL_ADDRESS_OFFSET + CIP_ADDRESS_SIZE );
	memcpy(_buf, GETMEMORYMULTIPLE_HEAD, sizeof(GETMEMORYMULTIPLE_HEAD));
	if(false == canRun()) return -1;
	
	int _size;
	BYTE buf[64];  ///< 受信バッファ
	if((_size = CCIPRequest::sendCommandBuf(_buf, GETMEMORYMUL_ADDRESS_OFFSET + CIP_ADDRESS_SIZE, buf, sizeof(buf))) <= 4){
		//エラー処理(通知)？
		memcpy(buf, SETMEMORY_HEAD, sizeof(SETMEMORY_HEAD) );
		CCIPRequest::setRespData(resObj, buf, _size, (BYTE*)&setBuf[GETMEMORYMUL_ADDRESS_OFFSET]);
		return -1;
	}

	
	//書き込み値を取得
	WORD   val0, val1, wVal;
	val0 = (setBuf[SETMEMORY_HEADER_SIZE] << 8) + (setBuf[SETMEMORY_HEADER_SIZE+1] & 0xFF);
	val1 = (setBuf[SETMEMORY_HEADER_SIZE+2] << 8) + (setBuf[SETMEMORY_HEADER_SIZE+3] & 0xFF);
	wVal = getWORD_BYTE_LHToValue(&buf[4]);
	CIP_DEBUG_PRINT("CCIPSetMemoryBitRMWRequest::getCmdBuf1 [%02x][%02x][%02x]\n", val0, val1, wVal );
	
	wVal &= val0;
	wVal |= val1;
	CIP_DEBUG_PRINT("CCIPSetMemoryBitRMWRequest::getCmdBuf2 wVal[%02x]\n", wVal );
	memcpy(_buf, setBuf, SETMEMORY_HEADER_SIZE);
	
	BYTE bVal[2];
	getWORD_ValueToBYTE_LH( wVal, bVal );
	memcpy( &_buf[SETMEMORY_HEADER_SIZE], static_cast<void*>(bVal), sizeof(bVal));
	return SETMEMORY_HEADER_SIZE + 2; //送信サイズになる！
}

/** 
	@brief コマンド送受信とレスポンスデータを渡す処理
	@return true/false
*/
bool CCIPSetMemoryBitRMWRequest::call()
{
	if (canRun() == false){
		return false;
	}

	BYTE buf[64];  ///< 受信バッファ
	memset(static_cast<void*>(buf), 0, sizeof(buf));

	//送信直前でコマンド文字列を解析して、データを取得する
	BYTE cmdBuf[48]={0};
	int  bufSize;
	if(( bufSize = getCmdBuf(cmdBuf)) <= 0) return false;
	
	CIP_DEBUG_PRINT("CCIPSetMemoryBitRMWRequest bufSize(%d)\n", bufSize );

	int 	recSize=0;		/// レスポンスデータサイズ
	BYTE 	addrInfo[6];	/// アドレス情報
	bool 	ret = false;	/// 返り値用変数
	/// コマンド送信して、そのレスポンスデータを取得します。
	if(false != CCIPRequest::call( cmdBuf, bufSize, buf, sizeof(buf), &recSize, addrInfo, SETMEMORY_ADDRESS_OFFSET )){
		//コマンド応答解析
		if( CCIPRequest::setRespData(resObj, buf, recSize, addrInfo) ){
			if ( getCmdType() != SB_SW_WRITE){
				CIP_DEBUG_PRINT("CCIPSetMemoryBitRMWRequest\n");
				/// SB、SW等のシステムデバイスに対する書き込みだった場合、返ってきたデータを通常のPLCデータとは異なるフォーマットで共有メモリに書き込みます。
				const BYTE *sendBuf = getCmd();

				WORD num = getWORD_BYTE_LHToValue( &sendBuf[SETMEMORY_NUM_OFFSET] );

				/// テンポラリバッファ用のメモリを確保します。データ順の入れ替え等に使用します。
				BYTE *command = (BYTE *)malloc(CIP_ADDRESS_OFFSET * num);
				if (NULL==command){
					return false;
				}

				BYTE *tmpBuf = command;
				/// 送信したデータのデバイスアドレスを共有メモリに反映します。
				WORD addr = getWORD_BYTE_LHToValue( &sendBuf[SETMEMORY_ADRRESSVALUE_OFFSET] );
				CIP_DEBUG_PRINT("CCIPSetMemoryBitRMWRequest addr(%d)\n", addr );
				for (int i = 0; i < num; i++, addr++){
					//送信データは、CIPアドレス情報なので注意
					//CIP通信であるが、アドレス保存情報は、FINSフォーマットで行っている。
					CIP_DEBUG_PRINT("CCIPSetMemoryBitRMWRequest [%d] addr(%d)\n", i, addr );
					tmpBuf[0] = sendBuf[SETMEMORY_ADDRESS_OFFSET];		//変数種別
					tmpBuf[1] = (BYTE)( ( addr >> 8 ) & 0x00FF);		//アドレス(H)
					tmpBuf[2] = (BYTE)(addr & 0x00FF);					//アドレス(L)
					tmpBuf[3] = 0x00;									//ビット
					tmpBuf += CIP_ADDRESS_OFFSET;
				}

				/// 共有メモリにレスポンスデータをセットします。
				CFinsRequestManager mngr;
				ret = mngr.setWriteResponseData(command, (const short *)&sendBuf[SETMEMORY_HEADER_SIZE], num, getHostNo());

				/// テンポラリバッファを開放します。
				free(command);
			} else {
				ret = true;
			}
		}
	}
	return ret;
}

/** 
	@brief SetMemoryアドレスを設定(ヘッダ部)
	@param address [in] 書き込み開始アドレス
	@return true/false
*/
bool CCIPSetMemoryBitRMWRequest::setStartData(BYTE *address)
{
	if(CCIPRequest::getFrameSize() <= 0 || address == NULL) return false;
	
	BYTE	explicitMessage[SETMEMORY_HEADER_SIZE] = {0};		/// 送信バッファに書き込む前にテンポラリとして使用するバッファ。
	BYTE	tagDataRevision[TAGREVISION_SIZE] = {0};
	BYTE	cipBlk[CIP_ADDRESS_SIZE] = {0};

	memcpy( explicitMessage, SETMEMORY_HEAD, sizeof(SETMEMORY_HEAD) );

	//TagRevisionIDの取得
	GetTagRevisionID( getHostInfo().getHostNo(), tagDataRevision );
	memcpy( &explicitMessage[SETMEMORY_TAGDATAREVISION_OFFSET], tagDataRevision, sizeof(tagDataRevision) );		/// TagDataRevison

	ConvFINStoCIP( address, cipBlk );
	memcpy( &explicitMessage[SETMEMORY_ADDRESS_OFFSET], cipBlk, sizeof(cipBlk) );								/// TagDataRevison

	BYTE bNum[2];
	getWORD_ValueToBYTE_LH( (WORD)1, bNum );	//1をセットする(個数)
	memcpy( &explicitMessage[SETMEMORY_NUM_OFFSET], bNum, sizeof(bNum) );		

	//既にコマンドがある場合はコマンド行を追加する
	if( getCmdCount() > 0){
		if( false == add(explicitMessage, sizeof(explicitMessage))) return false;
	}else{
		set(explicitMessage, sizeof(explicitMessage));
	}
	return true;
}

/**	
	@brief アドレス情報の取得
	@param _data [in] 登録アドレス群
	@param len [in] 登録アドレス長
	@param regData [in] 書き込みデータ情報
	@return 成功／失敗
*/
bool CCIPSetMemoryBitRMWRequest::setData(const BYTE* _data, int len, AddressDataType& regData)
{
	if( _data == NULL || len <= 0 ) return false;
	if(CCIPRequest::getFrameSize() <= 0) return false;

	int nFrameSize = getCIPFrameDataAreaSize() - SETMEMORY_HEADER_SIZE;
	int nFrameNum = nFrameSize / 2;
	CIP_DEBUG_PRINT("CCIPSetMemoryBitRMWRequest::setData nFrameSize(%d) nFrameNum(%d)\n", nFrameSize, nFrameNum );

	BYTE* dataBuf = (BYTE*)_data;
	int l_len = 0;
	for( int i = 0; i < regData.getDataNum(); i++ ){
		if( false == setStartData(&dataBuf[l_len]) ) return false;

		WORD wData[2] = {0xFFFF, 0x0000};
		if( regData.getId(i) == 0 ) wData[0] &= ~(regData.getBitPlace(i));
		else 						wData[1] |= regData.getBitPlace(i);

		while( (l_len +CIP_ADDRESS_OFFSET) < len ){
			if( dataBuf[l_len] == dataBuf[l_len + CIP_ADDRESS_OFFSET] ){
				unsigned short gap = getGap( &dataBuf[l_len], &dataBuf[l_len + CIP_ADDRESS_OFFSET] );

				if(gap == 0){
					i++;
					if( regData.getId(i) == 0 )	wData[0] &= ~(regData.getBitPlace(i));
					else						wData[1] |= regData.getBitPlace(i);
					
					l_len += CIP_ADDRESS_OFFSET;
					continue;
				}
			}
			break;
		}
		
		CIP_DEBUG_PRINT("CCIPSetMemoryBitRMWRequest::setData wData[%02x][%02x]\n", wData[0], wData[1] );
		set((const BYTE*)wData, sizeof(wData) );
		l_len += CIP_ADDRESS_OFFSET;
	}
	
	return true;
}

/** 
	@brief データをクリアする
*/
void CCIPSetMemoryBitRMWRequest::clear()
{
	if( resObj != NULL ){
		delete resObj;
		resObj = NULL;
	}
	CCIPRequest::clear();
}

