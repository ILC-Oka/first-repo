/** @file
	@brief プロトコルレイヤ・ビット指定CCIPSetMemoryBitRequest送信要求コマンドクラス・実装部
*/
#include "CprocCommonInclude.h"

#include "CFinsRequestManager.h"
#include "CCIPSetMemoryBitRequest.h"
#include "ccipcommon.h"
#include "CIPCommonFunction.h"
#include "CIPObject.h"
#include "DeviceCommon.h"
/** @def
	@brief CCIPSetMemoryBitRequestでのみ使用するdefine
*/
static const int COMMAND_OFFSET = 1;

/** 
	@brief コンストラクタ
*/
CCIPSetMemoryBitRequest::CCIPSetMemoryBitRequest()
	: CCIPRequest(COMMAND_OFFSET),resObj(NULL)
{
}

/** 
	@brief コンストラクタ
	@param _port [in] ポートオブジェクトへのポインタ
*/
CCIPSetMemoryBitRequest::CCIPSetMemoryBitRequest(CNSPort *_port)
	: CCIPRequest(COMMAND_OFFSET, _port),resObj(NULL)
{
}

/** 
	@brief コマンド送受信とレスポンスデータを渡す処理
	@return true/false
*/
bool CCIPSetMemoryBitRequest::call()
{
	int recSize;
	BYTE addrInfo[4];
	bool ret = false;
	BYTE buf[64];	  ///< レスポンスバッファ

   	CIP_DEBUG_PRINT("CCIPSetMemoryBitRequest::call#1\n" );

	memset(static_cast<void*>(buf), 0, sizeof(buf));
	if(false != CCIPRequest::call(buf, sizeof(buf), &recSize, addrInfo, SETMEMORY_ADDRESS_OFFSET )){
		//コマンド応答解析
		if( CCIPRequest::setRespData(resObj, buf, recSize, addrInfo)){
			if (getCmdType() != SB_SW_WRITE ){
				/// 書き込みデータを共有メモリに反映
				const BYTE *sendBuf = getCmd();
				const BYTE *tmpSendBuf = sendBuf + SETMEMORY_HEADER_SIZE;
				
				//個数,IO種別番号,アドレス,ビットをレスポンスデータから取得する。
				WORD num = getWORD_BYTE_LHToValue( &sendBuf[SETMEMORY_NUM_OFFSET] );
				BYTE ioKind = (BYTE)sendBuf[SETMEMORY_ADDRESS_OFFSET];
				ChgIoKindOmAddressBitToChannel( ioKind, ioKind );	//IoKind
				WORD addr = getWORD_BYTE_LHToValue( &sendBuf[SETMEMORY_ADRRESSVALUE_OFFSET] );
				WORD bit = (WORD)sendBuf[SETMEMORY_ADRRESSBITVALUE_OFFSET];
				CIP_DEBUG_PRINT("CCIPSetMemoryBitRequest::call#2 num %d io %02x addr %d bit %d\n", num, ioKind, addr, bit );

				BYTE *command = (BYTE *)malloc(CIP_ADDRESS_OFFSET * num);
				if (command==NULL){
					return false;
				}
				SHORT *data = (SHORT *)malloc( sizeof(SHORT) * num );
				if (data==NULL){
					return false;
				}
				
				BYTE *tmpBuf = command;
				for (int i = 0; i < num; i++){
					data[i] = (SHORT)tmpSendBuf[i];
					CIP_DEBUG_PRINT("CCIPSetMemoryBitRequest::call#3 [%d] addr[%d] bit[%d] data[%d]\n", i, addr, bit, data[i] );
					//Finsアドレスフォーマットにする。（CIPアドレスフォーマットにしない)
					tmpBuf[0] = ioKind;										//IoKind
					tmpBuf[1] = (BYTE)( ( addr >> 8 ) & 0x00FF);			//アドレス(H)
					tmpBuf[2] = (BYTE)(addr & 0x00FF);						//アドレス(L)
					tmpBuf[3] = (BYTE)bit;								  	//ビット
					tmpBuf += CIP_ADDRESS_OFFSET;
					bit++;
					if( bit > 0xF ){
						bit = 0;
						addr++;
					}
				}

				CFinsRequestManager mngr;
				ret = mngr.setWriteResponseBit( command, (const short *)data, num, getHostNo() );
				free(command);
				free(data);
			} else {
				ret = true;
			}
		}
	}
	return ret;
}

/**	
	@brief アドレス情報の取得
	@param _address [in] コマンド開始アドレス
	@return true/false
*/
bool CCIPSetMemoryBitRequest::setStartData(BYTE *address, BYTE bData)
{
   	CIP_DEBUG_PRINT("CCIPSetMemoryBitRequest::setStartData#1\n" );
	if(CCIPRequest::getFrameSize() <= 0 || address == NULL) return false;
	
	BYTE	explicitMessage[SETMEMORY_HEADER_SIZE] = {0};
	BYTE	tagDataRevision[TAGREVISION_SIZE] = {0};
	BYTE	cipBlk[CIP_ADDRESS_SIZE] = {0};

	memcpy( explicitMessage, SETMEMORY_HEAD, sizeof(SETMEMORY_HEAD) );

	//TagRevisionIDの取得
	GetTagRevisionID( getHostInfo().getHostNo(), tagDataRevision );
	memcpy( &explicitMessage[SETMEMORY_TAGDATAREVISION_OFFSET], tagDataRevision, sizeof(tagDataRevision) );		/// TagDataRevison

	ConvFINStoCIP( address, cipBlk );
	memcpy( &explicitMessage[SETMEMORY_ADDRESS_OFFSET], cipBlk, sizeof(cipBlk) );		/// TagDataRevison

	BYTE bNum[2];
	getWORD_ValueToBYTE_LH( (WORD)1, bNum );	//1をセットする(個数)
	memcpy( &explicitMessage[SETMEMORY_NUM_OFFSET], bNum, sizeof(bNum) );		

	//既にコマンドがある場合はコマンド行を追加する
	if(getCmdCount() > 0){
		if( false == add(explicitMessage, sizeof(explicitMessage))) return false;
	}else{
		set(explicitMessage, sizeof(explicitMessage));
	}
	return set((const BYTE*)&bData, sizeof(BYTE) );
}

/**	
	@brief アドレス情報の取得
	@param _data [in] 登録アドレス群
	@param len [in] 登録アドレス長
	@param regData [in] 書き込みデータ情報
	@return 成功／失敗
*/
bool CCIPSetMemoryBitRequest::setData(const BYTE* _data, int len, AddressDataType& regData)
{
	if( _data == NULL || len <= 0 ) return false;
	if(CCIPRequest::getFrameSize() <= 0) return false;
	
	int nFrameSize = getCIPFrameDataAreaSize() - SETMEMORY_HEADER_SIZE;
	int nFrameNum = nFrameSize;
	CIP_DEBUG_PRINT("CCIPSetMemoryBitRequest::setData#1 nFrameSize(%d) nFrameNum(%d)\n", nFrameSize, nFrameNum );
	 
	BYTE* dataBuf = (BYTE*)_data;
	int l_len = CIP_ADDRESS_OFFSET;
	WORD setNum = 1;
	//開始アドレスをセット
	setStartData(&dataBuf[0], regData.getId(0));
	for( int i = 1; i < regData.getDataNum(); i++ ){
		if( dataBuf[l_len - CIP_ADDRESS_OFFSET] == dataBuf[l_len] ){
			//ビット差の確認
			unsigned long gap = getGapBit( &dataBuf[l_len - CIP_ADDRESS_OFFSET], &dataBuf[l_len] );
			if(( gap == 1 ) && (setNum < nFrameNum )){
				setNum++;
				BYTE bData = (BYTE)regData.getId(i);
				set((const BYTE*)&bData, sizeof(BYTE));
			
				BYTE bNum[2];
				getWORD_ValueToBYTE_LH( setNum, bNum );
				CCIPRequest::replaceBuf( SETMEMORY_NUM_OFFSET, bNum, sizeof(bNum) );
			}else{
				setStartData(&dataBuf[l_len], regData.getId(i));
				setNum = 1;
			}
		}else{
			setStartData(&dataBuf[l_len], regData.getId(i));
			setNum = 1;
		}
		l_len += CIP_ADDRESS_OFFSET;
	}
	return true;
}

/** 
	@brief データをクリアする
*/
void CCIPSetMemoryBitRequest::clear()
{
   	CIP_DEBUG_PRINT("CCIPSetMemoryBitRequest::clear#1\n" );
	if( resObj != NULL ){
		delete resObj;
		resObj = NULL;
	}
	CCIPRequest::clear();
}

