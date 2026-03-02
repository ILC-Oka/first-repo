
/** @file
	@brief CIP関連で使用するinline共通関数
*/
#ifndef __CCIP_COMMON_FUNCTION_H__
#define __CCIP_COMMON_FUNCTION_H__ 

/**	
	@brief [L][H]でBYTE配列からWORD値を取得する。
	@param buf [in] 配列値
	@return WORD値
*/
inline WORD getWORD_BYTE_LHToValue( const BYTE* buf )
{
	WORD data =  (WORD)(*buf) | ( (WORD)(*(buf+1)) << 8 );
	return data;
}

/**	
	@brief [LL][LH][HL][HH]で並んでいるDWORDの値を取得する。
	@param buf [in] 配列値
	@return DWORD値
*/
inline DWORD getDWORD_BYTE_LHToValue( const BYTE* buf )
{
	DWORD data = (DWORD)(*buf) | (DWORD)(*(buf + 1)) << 8 | (DWORD)(*(buf + 2)) << 16 | (DWORD)(*(buf + 3)) << 24;
	return data;
}

/**	
	@brief [HH][HL][LH][LL]で並んでいるDWORDの値を取得する。
	@param buf [in] 配列値
	@return DWORD値
*/
inline DWORD getDWORD_BYTE_HLToValue( const BYTE* buf )
{
//=============================================================================
//NSV3 Porting: swap not required for screen to appear: CIP Core
//=============================================================================
#ifndef _LINUX
	DWORD data = (DWORD)(*buf) << 24 | (DWORD)(*(buf + 1)) << 16 | (DWORD)(*(buf + 2)) << 8 | (DWORD)(*(buf + 3));
#else
	DWORD data = *((DWORD*)buf);  
#endif
	return data;
}

/**	
	@brief WORD値から[L][H]のBYTE配列を取得する。
	@param value [in] 値
	@param bNum [out] 配列値
	@return 
*/
inline void getWORD_ValueToBYTE_LH( WORD value, BYTE bNum[2]  )
{
	bNum[0] = (BYTE)(value & 0x00FF);
	bNum[1] = (BYTE)((value>>8) & 0x00FF);
}

/**
	@brief WORD値から[H][L]のBYTE配列を取得する。
	@param value [in] 値
	@param bNum [out] 配列値
	@return
*/
inline void getWORD_ValueToBYTE_HL( WORD value, BYTE bNum[2]  )
{
	bNum[0] = (BYTE)((value>>8) & 0x00FF);
	bNum[1] = (BYTE)(value & 0x00FF);
}

/**
	@brief DWORD値から[LL][LH][HL][HH]のBYTE配列を取得する。
	@param value [in] 値
	@param bNum [out] 配列値
	@return
*/
inline void getDWORD_ValueToBYTE_LH( DWORD value, BYTE bNum[4]  )
{
	bNum[3] = (BYTE)((value >> 24) & 0x000000FF);
	bNum[2] = (BYTE)((value >> 16) & 0x000000FF);
	bNum[1] = (BYTE)((value >>  8) & 0x000000FF);
	bNum[0] = (BYTE)(value & 0x000000FF );
}

//////////////////////////////////////////////////////////////////////////////
/**
 * IsBYTETypeの説明\n
 *  データ型がSINT/USINT/BYTE型か判断する関数です。\n
 *
 * @param int nTagDataType \n
 *         I: データ型 \n
 * @return	bool 判定 true:OK false:NG
 */
inline bool IsBYTEType( int nTagDataType )
{
	switch( nTagDataType ){
	case CIP_DATATYPECODE_SINT:
	case CIP_DATATYPECODE_USINT:
	case CIP_DATATYPECODE_BYTE:
		return true;
	default:
		return false;
	}
}
/**
 * IsNEXStringTypeの説明\n
 *  データ型がSTRING型か判断する関数です。\n
 *
 * @param int nTagDataType \n
 *         I: データ型 \n
 * @return	bool 判定 true:OK false:NG
 */
inline bool IsNEXStringType( int nTagDataType )
{
	switch( nTagDataType ){
	case CIP_DATATYPECODE_STRING:
		return true;
	default:
		return false;
	}
}
/**
 * IsBOOLTypeの説明\n
 *  データ型がBOOL型か判断する関数です。\n
 *
 * @param int nTagDataType \n
 *         I: データ型 \n
 * @return	bool 判定 true:OK false:NG
 */
inline bool IsBOOLType( int nTagDataType )
{
	switch( nTagDataType ){
	case CIP_DATATYPECODE_BOOL:
		return true;
	default:
		return false;
	}
}

//オフセット情報部分のビット情報を除いたギャップを計算する
inline unsigned long getOffsetGap(const BYTE* srcPtr){
	unsigned long srcAdd =  getDWORD_BYTE_HLToValue( &srcPtr[ CIP_ACCESSKEY_DATATYPE_SIZE ] );
	unsigned long dstAdd =  getDWORD_BYTE_HLToValue( &srcPtr[ CIP_ACCESSKEY_DATATYPE_SIZE + CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE ] );
	return (dstAdd >> 4) - (srcAdd >> 4);
}

//連続アドレスかどうか判定
inline bool IsContinuousAddress(unsigned long gap, const BYTE* req_buf){
	const BYTE CmdDataType = req_buf[CIP_ACCESSKEY_SIZE];

	if(IsBOOLType( CmdDataType )){
		if( ( 1 >= getOffsetGap(req_buf)) && (gap < 32)){
		//ギャップが1ワード内もしくは次のワードに含まれる
			return true;
		}
	}else if( (gap == 16 && !IsBYTEType( CmdDataType ))
		|| (gap == 8 && IsBYTEType( CmdDataType )) ){
		return true;
	}
	return false;
}

//アドレスのギャップを計算
inline unsigned long getDWORDGap(const BYTE* src, const BYTE* dst){
	unsigned long srcAdd =  getDWORD_BYTE_HLToValue(src);
	unsigned long dstAdd =  getDWORD_BYTE_HLToValue(dst);
	return dstAdd - srcAdd;
}

/**
	@brief 送信コマンドと受信データの読出しデータ数とサイズを比較する
			異なっていれば、エラーコードをセットする
	@param send_buf 	[in] 送信コマンド
	@param receive_buf 	[in] 受信データ
*/
inline bool checkDataBytesize(const BYTE* send_buf, BYTE* receive_buf)
{
	//データ数チェック
	int send_numberOfValues = getWORD_BYTE_LHToValue(&send_buf[GETVARIABLEMUL_NUM_OFFSET]);
	int receive_numberOfValues = getWORD_BYTE_LHToValue(&receive_buf[HEADEROFFSET_CIPRESPONSE]);
	if(send_numberOfValues != receive_numberOfValues){
		memcpy( &receive_buf[ERROROFFSET_CIPRESPONSE],CIP_DATABYTESIZE_ERROR_RESPCODE, sizeof(CIP_DATABYTESIZE_ERROR_RESPCODE));
		return false;
	}
	CIP_DEBUG_PRINT("checkDataBytesize::send_numberOfValues=%d receive_numberOfValues=%d \n",send_numberOfValues,receive_numberOfValues );

	//データサイズチェック
	int bit_to_be_read_offset = 0;
	int data_byte_size_offset = 0;
	for (int i = 0; i < send_numberOfValues; i++){
		int send_dataByteSize = 0;
		int recv_dataByteSize = 0;

		BYTE startBit = send_buf[GETVARIABLEMUL_OFFSET_OFFSET + bit_to_be_read_offset] & 0x0F;
		CIP_DEBUG_PRINT("startBit=%d \n",startBit );

		if( startBit > 7){//7ビット目以降からの読出し
			send_dataByteSize -= 1;//BOOL型配列の読出しバイト数補正1
		}
		if(( getDWORD_BYTE_LHToValue(&send_buf[GETVARIABLEMUL_BIT_TO_BE_READ_OFFSET + bit_to_be_read_offset]) + startBit ) % 8 != 0){//バイト単位を超える読出し
			send_dataByteSize += 1;//BOOL型配列の読出しバイト数補正2
		}
		CIP_DEBUG_PRINT("send_dataByteSize=%d \n",send_dataByteSize );
		send_dataByteSize += (getDWORD_BYTE_LHToValue(&send_buf[GETVARIABLEMUL_BIT_TO_BE_READ_OFFSET + bit_to_be_read_offset]) + startBit ) / 8;
		recv_dataByteSize = getWORD_BYTE_LHToValue(&receive_buf[VALUEOFFSET_CIPRESPONSE + data_byte_size_offset]);
		CIP_DEBUG_PRINT("checkDataBytesize::send_dataByteSize=%d recv_dataByteSize=%d \n",send_dataByteSize,recv_dataByteSize );
		if(send_dataByteSize != recv_dataByteSize){
			memcpy( &receive_buf[ERROROFFSET_CIPRESPONSE],CIP_DATABYTESIZE_ERROR_RESPCODE, sizeof(CIP_DATABYTESIZE_ERROR_RESPCODE));
			return false;
		}
		bit_to_be_read_offset += ( BIT_TO_BE_READ_SIZE + CIP_ACCESSKEY_SIZE + OFFSET_SIZE );
		data_byte_size_offset += CIPRESPONSE_DATABYTESIZE;
	}
	return true;
}

#endif //__CCIP_COMMON_FUNCTION_H__
