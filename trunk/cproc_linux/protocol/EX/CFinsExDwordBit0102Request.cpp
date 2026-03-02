/** @file
	@brief プロトコルレイヤ・2ワードアドレスビット指定0102送信要求コマンドクラス・実装部
	@note	2007.11.21 [NSV700E] DF1 2ワードアドレスビット指定対応 新規作成
*/
#include "CprocCommonInclude.h"

#include "CFinsExDwordBit0102Request.h"
#include "CFinsResponse.h"
#include "CFinsRequestManager.h"

static const BYTE HEAD[] = {0x01, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01,};
static const int COMMAND_OFFSET = 2;
static const BYTE READ_HEAD[] = {0x01, 0x01};

/// アドレス位置
const int ADDRESS_POS_0102		= 2;
/// アドレスのオフセット位置
const int ADDRESS_PLACE			= 5;
/// アドレスのオフセット位置
const int BIT_PLACE				= 7;
/// 送信CH数の位置
const int SEND_CMD_NUM_PLACE	= 9;

/// IPSSGetDF1DwordBit�Ԃ�l�萔
enum DWORD_BIT_RETURN{
	TYPE_ADDRESS_ERROR = 0,
	TYPE_EVEN_NUMBER,
	TYPE_ODD_NUMBER,
	TYPE_NORMAL_ADDRESS
};

//#define COMMAND_DEBUG 1

/** 
	@brief コンストラクタ
*/
CFinsExDwordBit0102Request::CFinsExDwordBit0102Request()
	: CFinsRequest(COMMAND_OFFSET),resObj(NULL)
{
}

/** 
	@brief コンストラクタ
	@param _port [in] ポートオブジェクトへのポインタ
*/
CFinsExDwordBit0102Request::CFinsExDwordBit0102Request(CNSPort *_port)
	: CFinsRequest(COMMAND_OFFSET, _port),resObj(NULL)
{
}

/** 
	@brief  2ワードビット書込み送信コマンド組み立て
			全て2ワード単位で発行する。
	@param _buf [out] 送信コマンド文字列
	@return  コマンドサイズ
*/

int  CFinsExDwordBit0102Request::getCmdBuf( BYTE* _buf, short& NumType )
{
	int bufSize = 0;
	BYTE DwordSetBuf[64] = {0};		// 2ワードコマンド格納用バッファ
	/// 0102のコマンド取得（例.01029500020001000001fffd）
	const BYTE* setBuf = getNext( &bufSize );
	
#ifdef COMMAND_DEBUG		
	printf("CFinsExDwordBit0102Request::getCmdBuf called\n");
	printf("bufSize(%d)getCmdCount(%d)setBuf[",bufSize,getCmdCount());
	for( int i = 0; i < 48; i++ ){
		printf("%02x",setBuf[i]);
	}
	printf("]\n");
#endif
	
	if((bufSize <= 0) && ( getCmdCount() > 0 )){
		setBuf = getBegin(&bufSize);
	}
	//0101コマンドに置き換えて送信
	memcpy( _buf, setBuf, sizeof( HEAD ) );
	memcpy( _buf, READ_HEAD, sizeof( READ_HEAD ) );

	// DWORD用にコマンドをバッファをコピー
	if( bufSize < sizeof( DwordSetBuf ) ){
		memcpy( DwordSetBuf, setBuf, bufSize );
	}else{
		memcpy( DwordSetBuf, setBuf, sizeof( DwordSetBuf ) );		
	}
	
	if( false == canRun() ) return -1;
	
	WORD Addr = ( _buf[ADDRESS_PLACE] << 8 | _buf[ADDRESS_PLACE + 1] );
	BOOL bEvenWord = FALSE;

#ifdef COMMAND_DEBUG		
	printf("Addr(%d)\n",Addr);
	printf("bufSize(%d)getCmdCount(%d)DwordSetBuf[",bufSize,getCmdCount());
	for( int i = 0; i < 48; i++ ){
		printf("%02x",DwordSetBuf[i]);
	}
	printf("]\n");
#endif

	if( Addr == 1 || Addr % 2 ){
		Addr -= 1;
		// コマンドに先頭位置のセット
		_buf[ADDRESS_PLACE] = ( Addr >> 8 ) & 0xff;
		_buf[ADDRESS_PLACE + 1] = Addr & 0xFF;
		DwordSetBuf[ADDRESS_PLACE] = ( Addr >> 8 ) & 0xff;
		DwordSetBuf[ADDRESS_PLACE + 1] = Addr & 0xFF;
		bEvenWord = TRUE;
	}
	
	// 2ワードアドレスの先頭から2ワード読み出す。
	_buf[SEND_CMD_NUM_PLACE] = 0x02;

#ifdef COMMAND_DEBUG		
	printf("After Addr(%d)\n",Addr);
	printf("_buf[");
	for( int i = 0; i < 48; i++ ){
		printf("%02x",_buf[i]);
	}
	printf("]\n");
#endif
	
	int _size = 0;
	BYTE buf[64] = {0};  ///< 0101コマンドの送信結果格納用バッファ(例.01010000ffff)
	
	if( ( _size = CFinsRequest::sendCommandBuf( _buf, 10, buf, sizeof( buf ) ) ) <= 4 ){
		//エラー処理(通知)？
		memcpy( buf, HEAD, 2 );
		CFinsRequest::setRespData( resObj, buf, _size, ( BYTE* )&setBuf[2] );
		return -1;
	}
	
	if(false == canRun()) return -1;
	
#ifdef COMMAND_DEBUG	
	printf("setBuf[");
	for( int i = 0; i < 48; i++ ){
		printf("%02x",setBuf[i]);
	}
	printf("]\n");
#endif

	//書き込み値を取得
	WORD val0 = ( setBuf[10] << 8 ) + ( setBuf[11] & 0xFF );
	WORD val1 = ( setBuf[12] << 8 ) + ( setBuf[13] & 0xFF );
	
	// 0101の送信結果から現在値を取得(例.buf→0101000000000200)
	WORD wValSrc = ( buf[4] << 8 ) + ( buf[5] & 0xFF );			// 前1ワードの値
	WORD wValDst = ( buf[6] << 8 ) + ( buf[7] & 0xFF );			// 後1ワードの値
	WORD wVal = ( bEvenWord == TRUE ) ? wValDst : wValSrc;

	// 現在値に書き込み値をセットする	
	wVal &= val0;
	wVal |= val1;
	
	// 2ワードアドレスの1ワード目からの書き込み
	memcpy( _buf, DwordSetBuf, sizeof( HEAD ) );
	_buf[BIT_PLACE] = 0x00;
	// 2ワード書込みであることをセットしておく。
	_buf[SEND_CMD_NUM_PLACE] = 0x02;
	// 奇数の場合1ワード目は読み出したそのままの値をセット、2ワード目は書き込む値をセット
	// 偶数の場合は逆
	if( bEvenWord ){
		memcpy( &_buf[sizeof( HEAD )], static_cast< void* >( &wValSrc ), 2 );
		memcpy( &_buf[sizeof( HEAD ) + 2], static_cast< void* >( &wVal ), 2 );
	}else{
		memcpy( &_buf[sizeof( HEAD )], static_cast< void* >( &wVal ), 2 );
		memcpy( &_buf[sizeof( HEAD ) + 2], static_cast< void* >( &wValDst ), 2 );
	}
	
	// 奇数アドレスか偶数アドレスかを呼び出し元に通知する
	NumType = ( bEvenWord == TRUE ) ? TYPE_EVEN_NUMBER : TYPE_ODD_NUMBER;
	
	return sizeof( HEAD ) + 4; //送信サイズになる！
}

/** 
	@brief コマンド送受信とレスポンスデータを渡す処理
	@return true/false
*/
bool CFinsExDwordBit0102Request::call()
{
	if (canRun() == false){
		return false;
	}

	BYTE buf[64] = {0};  ///< 受信バッファ
	short NumType = 0;	// アドレスのタイプ（先頭アドレスが奇数か、偶数か）
	
	//送信直前でコマンド文字列を解析して、データを取得する
	BYTE cmdBuf[48] = {0};
	int  bufSize = 0;
	
	// 0101コマンドを発行して現在値を取得
	if( ( bufSize = getCmdBuf( cmdBuf, NumType ) ) <= 0){
		return false;
	}
	
	int recSize = 0;
	BYTE  address[6] = {0};
	bool ret = false;
	
	memcpy( address, &cmdBuf[2], 6 );
	
	// 0102コマンド送信
	recSize = CFinsRequest::sendCommandBuf( cmdBuf, bufSize, buf, sizeof( buf ) );
#ifdef COMMAND_DEBUG	
	printf("call NumType(%d) cmdBuf[",NumType);
	for( int i = 0; i < 48; i++ ){
		printf("%02x",cmdBuf[i]);
	}
	printf("]\n");
#endif
	
	short nCmdValuePos = 0;
	
	if ( ( recSize > 0 ) && ( getComMode() != protocolstate::TRASH ) && ( getComMode() != protocolstate::STOP ) ){
		//コマンド応答解析
		if( CFinsRequest::setRespData( resObj, buf, recSize, address ) ){
			if( getCmdType() != SB_SW_WRITE ){
				// 奇数の場合、偶数の場合で共有メモリにセットする値をコマンドから取得する場所が違う
				if( NumType == TYPE_EVEN_NUMBER ){
					nCmdValuePos = 12;
				}else{
					nCmdValuePos = 10;
				}
				/// 書き込みデータを共有メモリに反映
				const BYTE *sendBuf = cmdBuf;
				WORD num = sendBuf[8] << 8 | sendBuf[9];
				BYTE *command = ( BYTE * )malloc( EX_ADDRESS_OFFSET * num );
				if ( !command ) return false;
				BYTE *tmpBuf = command;
				WORD addr = sendBuf[ADDRESS_PLACE] << 8 | sendBuf[ADDRESS_PLACE + 1];
				
				for ( int i = 0; i < num; i++, addr++ ){
					tmpBuf[0] = sendBuf[2];					// I/O Kind
					memcpy( &tmpBuf[1], &sendBuf[3], 2 );	// ブロック番号転送
					memcpy( &tmpBuf[3], &addr, 2 );			// アドレス転送
					tmpBuf[5] = 0;							// bit=0
					tmpBuf += EX_ADDRESS_OFFSET;
				}
				
				// 共有メモリにセットした値を書き込む
				CFinsRequestManager mngr;
				// 元のコマンドを無理矢理2ワードにして呼んでいるので、元のコマンドにセットする場所がないため反映しない。
				//ret = mngr.setWriteResponseData(command, (const short *)&sendBuf[nCmdValuePos], num, getHostNo());
				ret = true;
				free( command );
				command = NULL;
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
bool CFinsExDwordBit0102Request::setStartAddress(const BYTE* _address)
{
	if( _address == NULL ) return false;

	BYTE head0102[sizeof(HEAD)];
	memcpy(head0102, HEAD, sizeof(HEAD));
	//開始アドレスはあらかじめセットしておく
	memcpy(&head0102[ADDRESS_POS_0102],_address,EX_ADDRESS_OFFSET);
	bool res;
	if( getCmdCount() > 0 ){
		res = add(head0102, sizeof(HEAD));
	}else{
		res = set(head0102, sizeof(HEAD));
	}
	return res;
}


/**	
	@brief アドレス情報の取得
	@param _data [in] 登録アドレス群
	@param len [in] 登録アドレス長
	@param regData [in] 書き込みデータ情報
	@return 成功／失敗
*/
bool CFinsExDwordBit0102Request::setData(const BYTE* _data, int len, AddressDataType& regData)
{
	if( _data == NULL || len <= 0 ){
		return false;
	}
	if( CFinsRequest::getFrameSize() <= 0 ){
		return false;
	}
	
	BYTE* dataBuf = ( BYTE* )_data;

	unsigned short nSrcBlockNo = 0;
	unsigned short nDstBlockNo = 0;

	int l_len = 0;
	
	for( int i = 0; i < regData.getDataNum(); i++ )
	{
		if( false == setStartAddress( &dataBuf[l_len] ) ){
			return false;
		}
	
		WORD wData[2] = { 0xFFFF, 0x0000 };
		
		if( regData.getId(i) == 0 ){
			wData[0] &= ~( regData.getBitPlace( i ) );
		}else{
			wData[1] |= regData.getBitPlace( i );
		}

		while( ( l_len + EX_ADDRESS_OFFSET ) < len )
		{
			nSrcBlockNo = (dataBuf[l_len-EX_ADDRESS_OFFSET + 1] << 8 | dataBuf[l_len-EX_ADDRESS_OFFSET + 2]);
			nDstBlockNo = (dataBuf[l_len + 1] << 8 | dataBuf[l_len + 2]);

			if( dataBuf[l_len] == dataBuf[l_len + EX_ADDRESS_OFFSET] && (nSrcBlockNo == nDstBlockNo)){
				unsigned short gap = getGap( &dataBuf[l_len], &dataBuf[l_len + EX_ADDRESS_OFFSET] );
				if(gap == 0){
					i++;
					if( regData.getId(i) == 0 ) wData[0] &= ~(regData.getBitPlace(i));
					else wData[1] |= regData.getBitPlace(i);
					
					l_len += EX_ADDRESS_OFFSET;
					continue;
				}
			}
			break;
		}
		set((const BYTE*) &wData[0] );
		set((const BYTE*) &wData[1] );
		l_len += EX_ADDRESS_OFFSET;
	}
	return true;
}
/** 
	@brief データをクリアする
*/
void CFinsExDwordBit0102Request::clear()
{
	if( resObj != NULL ){
		delete resObj;
		resObj = NULL;
	}
	CFinsRequest::clear();
}

