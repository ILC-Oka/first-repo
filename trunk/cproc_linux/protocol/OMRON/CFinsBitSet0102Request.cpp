/** @file
	@brief プロトコルレイヤ・ビット指定0102送信要求コマンドクラス・実装部
	@note	2008.01.10 ビット書き込みに対応するため新規作成
*/
#include "CprocCommonInclude.h"

#include "CFinsBitSet0102Request.h"
#include "CFinsResponse.h"
#include "CFinsRequestManager.h"

// 書き込み数まで含めたコマンドヘッダ
static const BYTE HEAD[] = {0x01, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01 };
// 書き込み数を含めないコマンドヘッダ
static const BYTE BIT_0102_HEAD[] = {0x01, 0x02, 0x00, 0x00, 0x00, 0x00 };

/// 書き込みのコマンドオフセット
static const int COMMAND_OFFSET = 1;


/// アドレス先頭位置
const int ADDRESS_POS_0102 = 2;
/// 書き込むビット数
const int WRITE_NUM_POS = 6;
/// 書き込むデータの先頭位置
const int WRITE_DATA_POS = 8;
/// コマンドのヘッダバイト数
const int COMMAND_HEAD_SIZE = 2;
/// コマンド送信用バッファのサイズ
const int CMD_0102_SEND_SIZE = 400;
/// 共有メモリにセットするコマンドのオフセット
const int WRITE_CMD_OFFSET = 6;

/** 
	@brief コンストラクタ
*/
CFinsBitSet0102Request::CFinsBitSet0102Request()
	: CFinsRequest(COMMAND_OFFSET),resObj(NULL)
{
}

/** 
	@brief コンストラクタ
	@param _port [in] ポートオブジェクトへのポインタ
*/
CFinsBitSet0102Request::CFinsBitSet0102Request(CNSPort *_port)
	: CFinsRequest(COMMAND_OFFSET, _port),resObj(NULL)
{
}

/** 
	@brief		送信コマンドの取得とコマンドサイズの取得
	@param		_buf [out] 送信コマンド文字列
	@return		コマンドサイズ
	@note		2008.1.10 新規作成
*/

int  CFinsBitSet0102Request::GetCmdBuf( BYTE* _buf )
{
	int i = 0;
	int bufSize = 0;
	const BYTE* setBuf = getNext(&bufSize);
	
	if((bufSize <= 0) && ( getCmdCount() > 0 )){
		setBuf = getBegin(&bufSize);
	}
		// 書き込みビット数の取得
	int WriteBitNum = (setBuf[WRITE_NUM_POS] << 8) + (setBuf[WRITE_NUM_POS + 1] & 0xFF);

	memcpy( _buf, setBuf, bufSize );
	
	return WRITE_DATA_POS + WriteBitNum; 
}

/** 
	@brief		コマンド送受信とレスポンスデータを渡す処理
	@return		true/false
	@note		2008.1.10 新規作成
*/
bool CFinsBitSet0102Request::call()
{	

	if (canRun() == false){
		return false;
	}

	BYTE buf[64] = {0};  ///< 受信バッファ
	//送信直前でコマンド文字列を解析して、データを取得する
	BYTE cmdBuf[CMD_0102_SEND_SIZE] = {0};
	int  bufSize = 0;	
	if( ( bufSize = GetCmdBuf(cmdBuf) ) <= 0 ) return false;
	int recSize;
	BYTE  address[4] = {0};
	bool ret = false;
	memcpy( address, &cmdBuf[2], 4 );
	
	recSize = CFinsRequest::sendCommandBuf( cmdBuf, bufSize, buf, sizeof( buf ) );
	if ((recSize > 0) && (getComMode() != protocolstate::TRASH) && (getComMode() != protocolstate::STOP)){
		//コマンド応答解析nsconst
		if( CFinsRequest::setRespData( resObj, buf, recSize, address ) ){
			if( getCmdType() != SB_SW_WRITE ){
				// 書き込みデータを共有メモリに反映
				const BYTE *sendBuf = cmdBuf;
				WORD num = sendBuf[WRITE_DATA_POS - 2] << 8 | sendBuf[WRITE_DATA_POS - 1];
				BYTE* command = ( BYTE* )calloc( num * 2, WRITE_CMD_OFFSET );
				SHORT* data = (SHORT *)(command + (ADDRESS_OFFSET * num));
				
				BYTE* tempCommand = command;
				SHORT* tempData = data; 
				// 書き込み用データを作成する
				MakeWriteResponseData( tempCommand, cmdBuf, tempData, num );

				CFinsRequestManager mngr;
				// 書き込んだ値を共有メモリに反映
				ret = mngr.setWriteResponseBit( command, ( const short* )data, num, getHostNo() );
				if( command ){ free( command ); command = NULL;}
				
				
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
	@param Data 	[in] 書き込みデータ
	@return true/false
	
*/
bool CFinsBitSet0102Request::setStartData(BYTE *address, BYTE Data)
{
	if(CFinsRequest::getFrameSize() <= 0 || address == NULL) return false;
	
	BYTE head0102[sizeof(HEAD)] = {0};
	memcpy(head0102, HEAD, sizeof(HEAD));
	//開始アドレスはあらかじめセットしておく
	memcpy(&head0102[2], address, ADDRESS_OFFSET);
	
	//既にコマンドがある場合はコマンド行を追加する
	if(getCmdCount() > 0){
		add( head0102, sizeof( HEAD ) );
		
	}else{
		set( head0102, sizeof( HEAD ) );
	}
	return set( ( const BYTE* )&Data );
}


/**	
	@brief	アドレス情報によるコマンドのセット
			連続している場合、まとめて発行する。
	@param _data [in] 登録アドレス群
	@param len [in] 登録アドレス長
	@param regData [in] 書き込みデータ情報
	@return 成功／失敗
	@note	2008.1.10 新規作成
*/
bool CFinsBitSet0102Request::setData(const BYTE* _data, int len, AddressDataType& regData)
{
	if( _data == NULL || len <= 0 ) return false;
	if(CFinsRequest::getFrameSize() <= 0) return false;
	// dataBufは00000001000000020000000300000004000000050000000600000007など
	BYTE* dataBuf = (BYTE*)_data;
	int l_len = ADDRESS_OFFSET;
	WORD setNum = 1;

	// 最初のコマンドをセットしておく
	if( false == setStartData( &dataBuf[0], regData.getId(0) ) ) return false;
	if( regData.getDataNum() == 1 ){
		
	}
	
	for( int i = 1; i < regData.getDataNum(); i++ ){
		// 連続アドレスの場合、データを追加する。
		// そうでない場合、コマンドを別途セットする。
		if( CheckContinueAddress( &dataBuf[l_len - ADDRESS_OFFSET], &dataBuf[l_len] ) ){
			setNum++;
			// 書き込みデータのみコマンドバッファにセットする
			BYTE Data = regData.getId(i);
			set( ( const BYTE* )&Data, sizeof( BYTE ) );
			CFinsRequest::replaceBuf( WRITE_COUNT_POS_0102,  ( const BYTE* )&setNum, sizeof( WORD ) );
		}else{
			setStartData( &dataBuf[l_len], regData.getId(i) );
			setNum = 1;
		}

		l_len += ADDRESS_OFFSET;
	}
	
	return true;
}

/**	
	@brief	共有メモリにセットするためのレスポンスデータを作成します
	@param	BYTE*		command[out]レスポンスに渡すためのコマンド配列
	@param	const BYTE*	cmdBuf[in]	送信したコマンド
	@param	SHORT*		data[out]	書き込んだデータの配列
	@param	int			num[in]		コマンド要素数（書き込んだ数）
	
	@return	成功／失敗
	@note	2008.1.28	新規作成
*/
BOOL CFinsBitSet0102Request::MakeWriteResponseData( BYTE* command, const BYTE* cmdBuf, SHORT* data, int num )
{
	WORD nAddr = cmdBuf[3] << 8 | cmdBuf[4];
	int nBitPos = cmdBuf[5];
	
	// 変数種別＋アドレス位置を作成する(例.82 0100 0A 82 0100 0B・・・)
	// cmdBufからcommandとdataへデータをセット
	for (int i = 0; i < num; i++){
		// 書き込んだ値を1ワードごとにデータ配列にする
		data[i] = ( SHORT )( cmdBuf[WRITE_DATA_POS + i] & 0x1 );
		command[0] = cmdBuf[2] + 0x80;
		command[3] = nBitPos;

		// ビット位置が16になった場合、1繰り上げてビット位置を0にする
		if( command[3] == 0x10 ){
			nAddr++;
			memcpy( ( void* )&command[1], ( void* )&nAddr, 2 );
			command[3] = 0x00;
			nBitPos = 0;
		}else{
			memcpy( ( void* )&command[1], ( void* )&nAddr, 2 );
		}
		command += ADDRESS_OFFSET;
		nBitPos++;
	}

	return TRUE;
}
/**	
	@brief	連続しているアドレス(ビット)かどうかチェックする
	@param	const BYTE* src[in] 現在処理しているアドレス
	@param	const BYTE* dst[in] 次に処理するアドレス
	@return 成功／失敗
	@note	2008.1.10 新規作成
*/
BOOL CFinsBitSet0102Request::CheckContinueAddress( const BYTE* src, const BYTE* dst )
{
	unsigned long srcAdd = ( unsigned long )(src[1] << 8) + ( unsigned long )src[2];
	unsigned long dstAdd = ( unsigned long )(dst[1] << 8) + ( unsigned long )dst[2];
	unsigned short srcBit = ( unsigned short )src[3];
	unsigned short dstBit = ( unsigned short )dst[3];
	
	// デバイス種別のチェック
	if( src[0] == dst[0] ){
		// アドレスチャネル位置のチェック		
		if( srcAdd == dstAdd ){
			// ビット位置のチェック
			if( srcBit + 1 == dstBit ){
				return TRUE;
			}else{
				return FALSE;
			}
		}else{
			// ビット位置+1が16の場合、次のアドレスが連続している可能性がある。
			if( srcBit + 1 == 16 ){
				if( ( srcAdd + 1 == dstAdd ) && ( dstBit == 0 ) ){
					return TRUE;
				}
			}
			return FALSE;
		}
	}else{
		return FALSE;
	}
}

/** 
	@brief データをクリアする
*/
void CFinsBitSet0102Request::clear()
{
	if( resObj != NULL ){
		delete resObj;
		resObj = NULL;
	}
	CFinsRequest::clear();
}

