/** @file
	@brief プロトコルレイヤ・CCIPSetMemoryRequest送信要求コマンドクラス・実装部
*/
#include "CprocCommonInclude.h"

#include "CFinsRequestManager.h"
#include "CCIPSetMemoryRequest.h"
#include "ccipcommon.h"
#include "CIPCommonFunction.h"
#include "CIPObject.h"

/** @def
	@brief CCIPSetMemoryRequestでのみ使用するdefine
*/
static const int COMMAND_OFFSET = 2;
/**
	@brief コンストラクタ
*/
CCIPSetMemoryRequest::CCIPSetMemoryRequest()
	: CCIPRequest(COMMAND_OFFSET), resObj(NULL)
{
}

/**
	@brief コンストラクタ
	@param _port [in] ポートオブジェクト
*/
CCIPSetMemoryRequest::CCIPSetMemoryRequest(CNSPort *_port)
	: CCIPRequest(COMMAND_OFFSET, _port), resObj(NULL)
{
}

/**
	@brief コマンドクリア
*/
void CCIPSetMemoryRequest::clear()
{
	if( resObj != NULL ){
		delete resObj;
		resObj = NULL;
	}
	CCIPRequest::clear();
}

/**
	@brief コマンドを送信してそのレスポンスデータを共有メモリに渡す処理
	@param なし
	@return true/false
*/
bool CCIPSetMemoryRequest::call()
{
	int 	recSize=0;		/// レスポンスデータサイズ
	BYTE 	addrInfo[6];	/// アドレス情報
	bool 	ret = false;	/// 返り値用変数
	BYTE 	buf[64]={0};	/// レスポンスデータ用バッファ

	CIP_DEBUG_PRINT("CCIPSetMemoryRequest::call start\n");

	/// レスポンスバッファの初期化を行います。
	memset(static_cast<void*>(buf), 0, sizeof(buf));
	/// コマンド送信して、そのレスポンスデータを取得します。
	if(false != CCIPRequest::call(buf, sizeof(buf), &recSize, addrInfo, SETMEMORY_ADDRESS_OFFSET ))
	{
		/// レスポンスデータを解析します。
		if( CCIPRequest::setRespData(resObj, buf, recSize, addrInfo) ){
			CIP_DEBUG_PRINT("CCIPSetMemoryRequest1\n");
			/// レスポンスがOKだった場合のみ、SB、SW等のシステムデバイスに対する書き込みだったかどうかをチェックします。
			/// なぜならPLC等リモートデバイスからデータを読むのではなく、送信したデータをそのまま共有メモリに書き込むからです。
			if ( getCmdType() != SB_SW_WRITE){
				CIP_DEBUG_PRINT("CCIPSetMemoryRequest2\n");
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
				CIP_DEBUG_PRINT("CCIPSetMemoryRequest3 addr(%d)\n", addr );
				for (int i = 0; i < num; i++, addr++){
					//送信データは、CIPアドレス情報なので注意
					//CIP通信であるが、アドレス保存情報は、FINSフォーマットで行っている。
					CIP_DEBUG_PRINT("CCIPSetMemoryRequest3 [%d] addr(%d)\n", i, addr );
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
			}
			
			/// システムエリアへの書き込みでなかった場合、もしくはシステムエリアへの書き込みで問題なく終了した場合どちらもtrueを返す。
			ret = true;
		}
	}

	return ret;
}

/** 
	@brief 0102書き出しアドレスを設定
	@param address [in] 書き込み開始アドレス
	@param wData [in] 書き込みデータ
	@return true/false
*/

bool CCIPSetMemoryRequest::setStartData(BYTE *address, unsigned short wData)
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
	CIP_DEBUG_PRINT("CCIPSetMemoryRequest::setStartData %d\n", wData );
	BYTE bData[2];
	getWORD_ValueToBYTE_LH( wData, bData );	
	return set((const BYTE*)bData, sizeof(bData) );
}

/**	
	@brief 0102コマンドの作成
	@param _data [in] 登録アドレス群
	@param len [in] 登録アドレス長
	@param regData [in] 書き込みデータ情報
	@return 成功／失敗
	隣り合っているデータについては連続書き込み発行
*/
bool CCIPSetMemoryRequest::setData(const BYTE* _data, int len, AddressDataType& regData)
{
	if( _data == NULL || len <= 0 ) return false;
	if(CCIPRequest::getFrameSize() <= 0) return false;
	
	int nFrameSize = getCIPFrameDataAreaSize() - SETMEMORY_HEADER_SIZE;
	int nFrameNum = nFrameSize / 2;
	CIP_DEBUG_PRINT("CCIPSetMemoryRequest::setData nFrameSize(%d) nFrameNum(%d)\n", nFrameSize, nFrameNum );
	 
	BYTE* dataBuf = (BYTE*)_data;
	int l_len = CIP_ADDRESS_OFFSET;
	WORD setNum = 1;
	//開始アドレスをセット
	setStartData(&dataBuf[0], regData.getId(0));
	for( int i = 1; i < regData.getDataNum(); i++ ){
		if( dataBuf[l_len - CIP_ADDRESS_OFFSET] == dataBuf[l_len] ){
			unsigned short gap = getGap( &dataBuf[l_len - CIP_ADDRESS_OFFSET], &dataBuf[l_len] );
			if(( gap == 1 ) && (setNum < nFrameNum )){
				setNum++;
				WORD wData = regData.getId(i);
				CIP_DEBUG_PRINT("CCIPSetMemoryRequest::setData %d\n", wData );
				BYTE bData[2];
				getWORD_ValueToBYTE_LH( wData, bData );
				set((const BYTE*)bData, sizeof(bData));
			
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


