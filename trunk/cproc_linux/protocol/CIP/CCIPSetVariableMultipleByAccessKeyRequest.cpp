/** @file
	@brief プロトコルレイヤ・CCIPSetVariableMultipleByAccessKeyRequest送信要求コマンドクラス・実装部
*/

#include <stdio.h>
#include <string.h>
#include "../commonLib/Include/utl_win.h"
#include "../commonLib/Include/os9000_dummy.h"
#include "maui_dummy.h"
#include "finsgateway_dummy.h"
#include <limits.h>
#include "CFinsRequestManager.h"
#include "CCIPSetVariableMultipleByAccessKeyRequest.h"
#include "ccipcommon.h"
#include "CIPCommonFunction.h"
#include "CIPObject.h"

/** @def
	@brief CCIPSetVariableMultipleByAccessKeyRequestでのみ使用するdefine
*/
static const int COMMAND_OFFSET = 2;
/**
	@brief コンストラクタ
*/
CCIPSetVariableMultipleByAccessKeyRequest::CCIPSetVariableMultipleByAccessKeyRequest()
	: CCIPRequest(COMMAND_OFFSET), resObj(NULL)
{
}

/**
	@brief コンストラクタ
	@param _port [in] ポートオブジェクト
*/
CCIPSetVariableMultipleByAccessKeyRequest::CCIPSetVariableMultipleByAccessKeyRequest(CNSPort *_port)
	: CCIPRequest(COMMAND_OFFSET, _port), resObj(NULL)
{
}


//変数の型に応じたsetByteNumをセットする
void resetByteNum(const BYTE* _data,WORD &setByteNum){
	
	if ( IsBYTEType( _data[CIP_ACCESSKEY_SIZE] ) ){
		setByteNum=1;
	}else{
		setByteNum=2;
	}
}
/**
	@brief コマンドクリア
*/
void CCIPSetVariableMultipleByAccessKeyRequest::clear()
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
bool CCIPSetVariableMultipleByAccessKeyRequest::call()
{
	int 	recSize=0;		/// レスポンスデータサイズ
	BYTE 	addrInfo[20];	/// アドレス情報
	bool 	ret = false;	/// 返り値用変数
	BYTE 	buf[64]={0};	/// レスポンスデータ用バッファ

	CIP_DEBUG_PRINT("CCIPSetVariableMultipleByAccessKeyRequest::call start\n");

	/// レスポンスバッファの初期化を行います。
	memset(static_cast<void*>(buf), 0, sizeof(buf));
	/// コマンド送信して、そのレスポンスデータを取得します。
	if(false != CCIPRequest::call(buf, sizeof(buf), &recSize, addrInfo, SETVARIABLEMUL_ACCESSKEY_OFFSET ))
	{
		CIP_DEBUG_PRINT("CCIPSetVariableMultipleByAccessKeyRequest::recSize(%d)\n",recSize);
		CIP_DEBUG_DUMP( (char*)buf, sizeof(buf) );
		/// レスポンスデータを解析します。
		if( CCIPRequest::setRespData(resObj, buf, recSize, addrInfo) ){
			CIP_DEBUG_PRINT("CCIPSetVariableMultipleByAccessKeyRequest Res:OK \n");
			/// レスポンスがOKだった場合のみ、SB、SW等のシステムデバイスに対する書き込みだったかどうかをチェックします。
			/// なぜならPLC等リモートデバイスからデータを読むのではなく、送信したデータをそのまま共有メモリに書き込むからです。
			if ( getCmdType() != SB_SW_WRITE){
				
				/// SB、SW等のシステムデバイスに対する書き込みだった場合、返ってきたデータを通常のPLCデータとは異なるフォーマットで共有メモリに書き込みます。
				const BYTE *sendBuf = getCmd();
				CIP_DEBUG_DUMP((char*)sendBuf,SETVARIABLEMUL_HEADER_SIZE+10);
				
				//送信コマンドのアクセスキー情報部分を取得(ヘッダは除く)
				WORD	start_pos = 0;
				WORD	end_pos = 0;
				int		nCmdNo = getCmdNo();
				
				const BYTE* accessKey_forWrite = reserveAccessKeyData.getBuffer();
				const BYTE* lenBuf = reserveAccessKeyDataPos.getBuffer() + (nCmdNo * sizeof(WORD));
				if( accessKey_forWrite == NULL || lenBuf == NULL ){
					return false;
				}
				memcpy( &start_pos, lenBuf, sizeof(WORD) );
				memcpy( &end_pos, lenBuf + sizeof(WORD), sizeof(WORD) );
				WORD nsize = end_pos - start_pos;
				
				//レスポンスデータ解析用アクセスキー情報の個数計算
				WORD num = nsize / CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE;
				CIP_DEBUG_PRINT("CCIPSetVariableMultipleByAccessKeyRequest sendBufInf num=%d nCmdNo=%d\n",num,nCmdNo);
				CIP_DEBUG_DUMP((char*)lenBuf,2);
				if(num == 0){
					return false;
				}
				
				/// テンポラリバッファ用のメモリを確保します。
				BYTE *command = (BYTE *)malloc(nsize);
				if (NULL==command){
					return false;
				}
				BYTE *tmpBuf = command;
				
				//レスポンスデータ解析用のアクセスキー情報をセット
				memcpy( tmpBuf, accessKey_forWrite + start_pos, nsize );
				CIP_DEBUG_DUMP( (char*)tmpBuf, nsize );
				
				/// 共有メモリにレスポンスデータをセットします。
				CIP_DEBUG_DUMP((char*)command,CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE);
				CIP_DEBUG_PRINT("WriteData: %x\n",(BYTE)sendBuf[SETVARIABLEMUL_HEADER_SIZE]);
				CFinsRequestManager mngr;
				ret = mngr.setWriteResponseData(command, (const short *)&sendBuf[SETVARIABLEMUL_HEADER_SIZE], num, getHostNo());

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
	@brief NEX_NJ用CIPコマンド（ベース）を作成
	@param address [in] 書き込み開始アドレス
	@param wData [in] 書き込みデータ
	@return true/false
*/

bool CCIPSetVariableMultipleByAccessKeyRequest::setStartData(BYTE *address, unsigned short wData, AddressDataType& regData)
{
	if(CCIPRequest::getFrameSize() <= 0 || address == NULL) return false;
	
	BYTE	explicitMessage[SETVARIABLEMUL_HEADER_SIZE] = {0};		/// 送信バッファに書き込む前にテンポラリとして使用するバッファ。
	BYTE	tagDataRevision[TAGREVISION_SIZE] = {0};
	BYTE	ServiceRevision[SERVICEREVISION_SIZE] = {0};
	BYTE	NumberofVariables[NUMBER_OF_VARIABLES_SIZE] = {0};
	BYTE	dataByteSize[DATABYTE_SIZE] = {0};
	BYTE	Offset[OFFSET_SIZE] = {0};
	BYTE	Bit_to_be_written[BIT_TO_BE_READ_SIZE] = {0};
	unsigned long nDataByteSize, nBit_to_be_written, nOffset;
	
	//SINT型の書込み
	if ( IsBYTEType( address[CIP_ACCESSKEY_SIZE] ) ){
		nDataByteSize = 1;//1Byte
		nBit_to_be_written = 8;//1Byte

	//上記型以外の書込み
	}else{
		nDataByteSize = 2;//1Word
		nBit_to_be_written = 16;//1Word
	}
	
	memcpy( explicitMessage, SETVARIABLEMULTIPLEBYACCESSKEY_HEAD, sizeof(SETVARIABLEMULTIPLEBYACCESSKEY_HEAD) );

/// TagDataRevison
	GetTagRevisionID( getHostInfo().getHostNo(), tagDataRevision );
	CIP_DEBUG_DUMP((char*)tagDataRevision,sizeof(tagDataRevision));
	memcpy( &explicitMessage[SETVARIABLEMUL_TAGDATAREVISION_OFFSET], tagDataRevision, sizeof(tagDataRevision) );
	
/// ServiceRevision
	memcpy( &explicitMessage[SETVARIABLEMUL_SERVICEREVISION_OFFSET], ServiceRevision, sizeof(ServiceRevision) );
	
///NumberofVariables
	getWORD_ValueToBYTE_LH( (WORD)1, NumberofVariables );	//1をセットする(個数)
	memcpy( &explicitMessage[SETVARIABLEMUL_NUM_OFFSET], NumberofVariables, sizeof(NumberofVariables) );

/// dataByteSize
	getWORD_ValueToBYTE_LH( nDataByteSize, dataByteSize );
	memcpy( &explicitMessage[SETVARIABLEMUL_DATABYTE_OFFSET], dataByteSize, sizeof(dataByteSize) );

/// AccessKey
	memcpy( &explicitMessage[SETVARIABLEMUL_ACCESSKEY_OFFSET], address, CIP_ACCESSKEY_SIZE );

/// Offset
	nOffset = getDWORD_BYTE_HLToValue(address + CIP_ACCESSKEY_DATATYPE_SIZE);
	getDWORD_ValueToBYTE_LH(nOffset,Offset);
	memcpy( &explicitMessage[SETVARIABLEMUL_OFFSET_OFFSET], Offset, sizeof(Offset) );
	
/// Bit_to_be_written
	getDWORD_ValueToBYTE_LH(nBit_to_be_written,Bit_to_be_written);
	memcpy( &explicitMessage[SETVARIABLEMUL_BITTOBEWRITTEN_OFFSET], Bit_to_be_written, sizeof(Bit_to_be_written) );
	
	//既にコマンドがある場合はコマンド行を追加する
	if(getCmdCount() > 0){
		if( false == add(explicitMessage, sizeof(explicitMessage))) return false;
	}else{
		set(explicitMessage, sizeof(explicitMessage));
	}
	CIP_DEBUG_PRINT("CCIPSetVariableMultipleByAccessKeyRequest::setStartData wData %d\n", wData );

/// 書き込みデータ
	BYTE bData[WRITEDATABYTE_SIZE];
	if ( IsNEXStringType( address[CIP_ACCESSKEY_SIZE] ) ){//STRING型の書き込みはエンディアン変換しない
		getWORD_ValueToBYTE_HL( wData, bData );
	}else{
		getWORD_ValueToBYTE_LH( wData, bData );
	}
	return set((const BYTE*)bData, sizeof(bData) );
}

/**	
	@brief NEX_NJ用CIPコマンドの作成
	@param _data [in] 登録アドレス群
	@param len [in] 登録アドレス長
	@param regData [in] 書き込みデータ情報
	@return 成功／失敗
	隣り合っているデータについては連続書き込み発行
*/
bool CCIPSetVariableMultipleByAccessKeyRequest::setData(const BYTE* _data, int len, AddressDataType& regData)
{
	if( _data == NULL || len <= 0 ) return false;
	if(CCIPRequest::getFrameSize() <= 0) return false;
	
	int nFrameSize = getCIPFrameDataAreaSize() - SETVARIABLEMUL_HEADER_SIZE;
	int nFrameNum = nFrameSize / 2;
	CIP_DEBUG_PRINT("CCIPSetVariableMultipleByAccessKeyRequest::setData nFrameSize(%d) nFrameNum(%d)\n", nFrameSize, nFrameNum );
	
	BYTE* dataBuf = (BYTE*)_data;
	int l_len = CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE;
	WORD setNum = 1;
	WORD setByteNum;//連続書き込み用増分
	
	resetByteNum(&dataBuf[l_len], setByteNum);
	
	//初期化
	reserveAccessKeyData.clear();
	reserveAccessKeyDataPos.clear();
	//コマンド単位に分割する前のアドレス要求を保存する
	reserveAccessKeyData.append( _data, len );
	reserveAccessKeyDataPos.append((WORD)0);
	
	CIP_DEBUG_PRINT("CCIPSetVariable::setData WriteData(%d) getBitPlace(%d) regData.getDataNum(%d)\n", regData.getId(0), regData.getBitPlace(0), regData.getDataNum() );
	
	//開始アドレスをセット
	setStartData(&dataBuf[0], regData.getId(0), regData);
	for( int i = 1; i < regData.getDataNum(); i++ ){
		if( 0 == memcmp(&dataBuf[l_len - CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE], &dataBuf[l_len], CIP_ACCESSKEY_DATATYPE_SIZE )){
			unsigned long gap = getDWORDGap(&dataBuf[l_len - CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE + CIP_ACCESSKEY_DATATYPE_SIZE], &dataBuf[l_len + CIP_ACCESSKEY_DATATYPE_SIZE]);
			
			CIP_DEBUG_PRINT("CCIPSetVariableMultipleByAccessKeyRequest:: gap=%d nFrameNum=%d\n", gap,nFrameNum);
			
			if(( IsContinuousAddress(gap, _data) ) && (setNum < nFrameNum )){

				setNum++;
	
				WORD wData = regData.getId(i);
				CIP_DEBUG_PRINT("CCIPSetVariableMultipleByAccessKeyRequest::setData_wData %d\n", wData );
				if ( IsBYTEType( _data[CIP_ACCESSKEY_SIZE] ) ){
					//書き込みデータを追加 1バイトずつ追加する
					//SINT/USINT/BYTE連続書き込み対応
					BYTE bData[WRITEDATABYTE_SIZE];
					getWORD_ValueToBYTE_LH( wData, bData );
					int setDataSize = 1;
					if( (setByteNum % WRITEDATABYTE_SIZE) == 0){//既に登録されている書込データのサイズが偶数バイトの場合
						setDataSize++;//追加する書き込みデータを2バイトにサイズ補正する
					}
					CCIPRequest::replaceBuf( SETVARIABLEMUL_WRITEVALUE_OFFSET + setByteNum, bData, setDataSize );
					setByteNum+=1;
				}else{
					//書き込みデータを追加
					BYTE bData[WRITEDATABYTE_SIZE];
					if ( IsNEXStringType( _data[CIP_ACCESSKEY_SIZE] ) ){//STRING型の書き込みはエンディアン変換しない
						getWORD_ValueToBYTE_HL( wData, bData );
					}else{
						getWORD_ValueToBYTE_LH( wData, bData );
					}
					set((const BYTE*)bData, sizeof(bData));
					setByteNum+=WRITEDATABYTE_SIZE;
				}

				//書き込み値のデータバイトサイズを変更
				BYTE bByteNum[WRITEDATABYTE_SIZE];
				getWORD_ValueToBYTE_LH( setByteNum, bByteNum );
				CCIPRequest::replaceBuf( SETVARIABLEMUL_DATABYTE_OFFSET, bByteNum, sizeof(bByteNum) );
				
				//書き込み値のBit_to_be_writtenを変更
				BYTE bBit_to_be_written[4];
				getDWORD_ValueToBYTE_LH((setByteNum * 8),bBit_to_be_written);
				CCIPRequest::replaceBuf( SETVARIABLEMUL_BITTOBEWRITTEN_OFFSET, bBit_to_be_written, sizeof(bBit_to_be_written) );
			}else{
				CIP_DEBUG_PRINT("CCIPSetVariableMultipleByAccessKeyRequest:: gap=%d\n", gap);
				resetByteNum(&dataBuf[l_len], setByteNum);
				setStartData(&dataBuf[l_len], regData.getId(i), regData);
				setNum = 1;
				reserveAccessKeyDataPos.append((WORD)l_len);
			}
		}else{
			CIP_DEBUG_PRINT("CCIPSetVariableMultipleByAccessKeyRequest:: memcmp_not\n" );
			resetByteNum(&dataBuf[l_len], setByteNum);
			setStartData(&dataBuf[l_len], regData.getId(i), regData);
			setNum = 1;
			reserveAccessKeyDataPos.append((WORD)l_len);
		}
		l_len += CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE;
	}
	reserveAccessKeyDataPos.append((WORD)l_len);
	return true;
}


