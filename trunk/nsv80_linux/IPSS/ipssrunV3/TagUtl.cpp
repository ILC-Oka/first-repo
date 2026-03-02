// ============================================================================
// @(h) IPSSTagUtl.cpp
// ============================================================================


#include "IPSSCommonInclude.h"
#include "TagUtl.h"
#include "ccipcommon.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//////////////////////////////////////////////////////////////////////////////
/**
 * IsTagDeviceの説明\n
 *  TYPE_TAGDVICE/TYPE_TAGDVICE_WORD/TYPE_TAGDEVICE_LONGか判断する関数です。\n
 *
 * @param unsigned short nType \n
 *         I: デバイスタイプ \n
 * @return	bool 判定 true:OK false:NG
 */
bool IsTagDevice( unsigned short nType )
{
	switch( nType ){
	case TYPE_TAGDEVICE:
	case TYPE_TAGDEVICE_BOOL:
	case TYPE_TAGDEVICE_BYTE:
	case TYPE_TAGDEVICE_WORD:
	case TYPE_TAGDEVICE_LONG:
	case TYPE_TAGDEVICE_LONGLONG:
		return true;
	default:
		return false;
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
 * IsStringTypeの説明\n
 *  データ型がSTRING/CJ_STRING型か判断する関数です。\n
 *
 * @param int nTagDataType \n
 *         I: データ型 \n
 * @return	bool 判定 true:OK false:NG
 */
bool IsStringType( int nTagDataType )
{
	switch( nTagDataType ){
	case CIP_DATATYPECODE_STRING:
	case CIP_DATATYPECODE_CJSTRING:
		return true;
	default:
		return false;
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
 * IsByteTypeの説明\n
 *  データ型がSINT/USINT/BYTE型か判断する関数です。\n
 *
 * @param int nTagDataType \n
 *         I: データ型 \n
 * @return	bool 判定 true:OK false:NG
 */
bool IsByteType( int nTagDataType )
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

//////////////////////////////////////////////////////////////////////////////
/**
 * GetAddressNumDataTypeの説明\n
 *  TYPE_TAGDVICEのサイズを判定し、
 *  TYPE_WORD/TYPE_LONG/TYPE_NONEを返す。\n
 *
 * @param unsigned short nType \n
 *         I: デバイスタイプ \n
 * @return	int 判定 TYPE_***を返す。
 */
int GetAddressNumDataType( unsigned short nType )
{
	switch( nType ){
	case TYPE_TAGDEVICE_BYTE:		//  タグデバイス(BYTE)
		return TYPE_BYTE;
	case TYPE_TAGDEVICE_LONG:		//  タグデバイス(LONG)
		return TYPE_LONG;
	case TYPE_TAGDEVICE_LONGLONG:	//  タグデバイス(LONGLONG)
		return TYPE_LINT;
	default:
//	case TYPE_TAGDEVICE:		//  タグデバイス
//	case TYPE_TAGDEVICE_BOOL:	//  タグデバイス(BOOL)
//	case TYPE_TAGDEVICE_BYTE:	//  タグデバイス(BYTE)
//	case TYPE_TAGDEVICE_WORD:	//  タグデバイス(WORD)
		return TYPE_WORD;
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
 * GetAddressNumDataSizeの説明\n
 *  TYPE_TAGDVICEの種類から送受信行うデータのサイズ数(BYTE単位)を返す。\n
 *
 * @param short nType \n
 *         I: デバイスタイプ \n
 * @return	int サイズ。
 */
int GetAddressNumDataSize( unsigned short nType )
{
	int	typeSize;
	typeSize = GetAddressNumDataSizeForByte(nType);
	// タイプがBYTEかどうか、確認する。
	if(sizeof(char) == typeSize)
	{	// タイプがBYTEだった場合
		// サイズをWORDに丸める。→この関数を呼ぶ、上位層がBYTEに対応していないため。
		typeSize = sizeof(WORD);
	}
	else
	{	// BYTE以外の場合
		// そのまま値を返す。
	}
	return typeSize;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * GetAddressNumDataSizeForByteの説明\n
 *  TYPE_TAGDVICEの種類から送受信行うデータのサイズ数(BYTE単位)を返す。\n
 *	BYTE単位のPLCアクセスに対応していなかったころの名残で、\n
 *	TYPE_TAGDEVICE_BYTEをsizeof(WORD)(2byte)として扱わなければならない場合がある。\n
 *	そのため、GetAddressNumDataSizeとこの関数を別に分けることにする。\n
 *
 * @param short nType \n
 *         I: デバイスタイプ \n
 * @return	int サイズ。
 */
int GetAddressNumDataSizeForByte( unsigned short nType )
{
	switch( nType ){
	case TYPE_TAGDEVICE_BYTE:		//  タグデバイス(BYTE)
		return sizeof(char);
	case TYPE_LONG:
	case TYPE_LOCALL:
	case TYPE_TAGDEVICE_LONG:		//  タグデバイス(LONG)
		return sizeof(LONG);
	case TYPE_LOCALLL:
	case TYPE_TAGDEVICE_LONGLONG:	//  タグデバイス(LONGLONG)
		return sizeof(double);
	default:
//	case TYPE_WORD:
//	case TYPE_LOCAL:
//	case TYPE_TAGDEVICE:			//  タグデバイス
//	case TYPE_TAGDEVICE_BOOL:		//  タグデバイス(WORD)
//	case TYPE_TAGDEVICE_WORD:		//  タグデバイス(WORD)
		return sizeof(WORD);
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
 * GetAddressNumDataSizeForWordの説明\n
 *  TYPE_TAGDVICEの種類から送受信行うデータのサイズ数(WORD単位)を返す。\n
 *
 * @param short nType \n
 *         I: デバイスタイプ \n
 * @return	int サイズ。
 */
int GetAddressNumDataSizeForWord( unsigned short nType )
{
	switch( nType ){
	case TYPE_LONG:
	case TYPE_ULONG:
	case TYPE_LOCALL:
	case TYPE_TAGDEVICE_LONG:		//  タグデバイス(LONG)
		return 2;
	case TYPE_LOCALLL:
	case TYPE_LINT:
	case TYPE_ULINT:
	case TYPE_DOUBLE:
	case TYPE_TAGDEVICE_LONGLONG:	//  タグデバイス(LONGLONG)
		return 4;					//対応してない。(とりあえず)
	default:
//  case TYPE_INT:
//  case TYPE_UINT:
//	case TYPE_LOCAL:
//	case TYPE_TAGDEVICE:			//  タグデバイス
//	case TYPE_TAGDEVICE_BOOL:		//  タグデバイス(BOOL)
//	case TYPE_TAGDEVICE_BYTE:		//  タグデバイス(BYTE)
//	case TYPE_TAGDEVICE_WORD:		//  タグデバイス(WORD)
		return 1;
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
  モニタ登録時、nType(TYPE_LONG,TYPE_LINTなど)からバイトサイズを返す

  @param unsigned short nType
          I: デバイスタイプ

  @return	int 対象のデータ型におけるバイトサイズ

*/
int GetRecvMonDataSize( unsigned short nType )
{
	switch( nType ){
	case TYPE_LONG:
	case TYPE_ULONG:
	case TYPE_FLOAT:
		return sizeof( DWORD );
	case TYPE_LINT:
	case TYPE_ULINT:
	case TYPE_DOUBLE:
		return sizeof( double );
	default:
//  case TYPE_INT:
//  case TYPE_UINT:
//  case TYPE_WORD:
		return sizeof( WORD );
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
 * GetTagDeviceTypeの説明\n
 *  CIPで定義されたデータ型ID(CJ2からのレスポンス値)からTYPEを判定する。\n
 *
 * @param int nTagDataType \n
 *         I: デバイスタイプ \n
 * @return	unsigned short 判定 TYPE_***を返す。
 */
unsigned short GetTagDeviceType( int nTagDataType )
{
	switch( nTagDataType ){
	case CIP_DATATYPECODE_BOOL:
		return TYPE_TAGDEVICE_BOOL;
	case CIP_DATATYPECODE_SINT:
	case CIP_DATATYPECODE_USINT:
	case CIP_DATATYPECODE_STRING:
	case CIP_DATATYPECODE_CJSTRING:
	case CIP_DATATYPECODE_BYTE:
		return TYPE_TAGDEVICE_BYTE;
	case CIP_DATATYPECODE_DINT:
	case CIP_DATATYPECODE_UDINT:
	case CIP_DATATYPECODE_REAL:
	case CIP_DATATYPECODE_DWORD:
	case CIP_DATATYPECODE_UDINTBCD:
		return TYPE_TAGDEVICE_LONG;
	case CIP_DATATYPECODE_LINT:
	case CIP_DATATYPECODE_ULINT:
	case CIP_DATATYPECODE_LREAL:
	case CIP_DATATYPECODE_LWORD:
	case CIP_DATATYPECODE_ULINTBCD:
	case CIP_DATATYPECODE_NJDATE:
	case CIP_DATATYPECODE_NJTIME_OF_DAY:
	case CIP_DATATYPECODE_NJDATE_AND_TIME:
	case CIP_DATATYPECODE_NJTIME:
		return TYPE_TAGDEVICE_LONGLONG;
	default:
//	case CIP_DATATYPECODE_CHANNEL:
//	case CIP_DATATYPECODE_UINTBCD:
//	case CIP_DATATYPECODE_INT:
//	case CIP_DATATYPECODE_UINT:
//	case CIP_DATATYPECODE_WORD:
		return TYPE_TAGDEVICE_WORD;
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
 * GetTagDataTypeSizeの説明\n
 *  CIPで定義されたデータ型ID(タグリスト)からbit数を返す。\n
 *
 * @param int nTagDataType \n
 *         I: デバイスタイプ \n
 * @return	int ビット数。
 */
//ビット単位
int GetTagDataTypeSize( int nTagDataType )
{
	switch( nTagDataType ){
	case CIP_DATATYPECODE_BOOL:
		return 0x0001;	//1bit
	case CIP_DATATYPECODE_SINT:
	case CIP_DATATYPECODE_USINT:
	case CIP_DATATYPECODE_STRING:
	case CIP_DATATYPECODE_CJSTRING:
	case CIP_DATATYPECODE_BYTE:
		return 0x0008;	//8bit
	case CIP_DATATYPECODE_INT:
	case CIP_DATATYPECODE_UINT:
	case CIP_DATATYPECODE_WORD:
	case CIP_DATATYPECODE_CHANNEL:
	case CIP_DATATYPECODE_UINTBCD:
		return 0x0010;	//16bit
	case CIP_DATATYPECODE_DINT:
	case CIP_DATATYPECODE_UDINT:
	case CIP_DATATYPECODE_REAL:
	case CIP_DATATYPECODE_DWORD:
	case CIP_DATATYPECODE_UDINTBCD:
		return 0x0020;	//32bit
	case CIP_DATATYPECODE_LINT:
	case CIP_DATATYPECODE_ULINT:
	case CIP_DATATYPECODE_LREAL:
	case CIP_DATATYPECODE_LWORD:
	case CIP_DATATYPECODE_ULINTBCD:
	case CIP_DATATYPECODE_NJDATE:
	case CIP_DATATYPECODE_NJTIME_OF_DAY:
	case CIP_DATATYPECODE_NJDATE_AND_TIME:
	case CIP_DATATYPECODE_NJTIME:
		return 0x0040;	//64bit
	default:
		return 0;
	}
}


//////////////////////////////////////////////////////////////////////////////
/**
 * GetPartDataTypeSizeの説明\n
 *  部品のデータ型とタグリストのデータ型にビット数の比較を行う。\n
 *
 * @param int nPartDataType \n
 *         I: 部品のデータ型ID \n
 * @param int nTagDataTypeBitSize \n
 *         I: タグリストのデータ型のビット数 \n
 * @return	bool 判定 true:OK false:NG
 */
bool GetPartDataTypeSize( int nPartDataType, int nTagDataTypeBitSize )
{
	TAG_DEBUG_PRINT("IsDataTypeSize Tag %d\n", nTagDataTypeBitSize );

	switch( nPartDataType ){
	case CHECK_BOOL:			//1bit
		return	( nTagDataTypeBitSize == 0x0001 );

	case CHECK_BYTE:
	case IPSS_NUM_SEL_SINT:
	case IPSS_NUM_SEL_USINT:
		// CHANNEL割付も可能なため、8bit幅だけでなく16bit幅もOKとする
		return	( nTagDataTypeBitSize == 8 ) || ( nTagDataTypeBitSize == 16 );
	case CHECK_CHANNEL:			//16bit
	case IPSS_NUM_SEL_INT:
	case IPSS_NUM_SEL_UINT:
	case IPSS_NUM_SEL_BCD2:
	case IPSS_NUM_SEL_BCD1S:
	case IPSS_NUM_SEL_BCD2S:
		return	( nTagDataTypeBitSize == 0x0010 );

	case CHECK_DCHANNEL:		//32bit
	case IPSS_NUM_SEL_DINT:
	case IPSS_NUM_SEL_UDINT:
	case IPSS_NUM_SEL_REAL:
	case IPSS_NUM_SEL_BCD2L:
	case IPSS_NUM_SEL_BCD1SL:
	case IPSS_NUM_SEL_BCD2SL:
		return	( nTagDataTypeBitSize == 0x0020 );

	case CHECK_LCHANNEL:		//64bit
	case IPSS_NUM_SEL_LINT:
	case IPSS_NUM_SEL_ULINT:
	case IPSS_NUM_SEL_LREAL:
		return	( nTagDataTypeBitSize == 0x0040 );

	case CHECK_BOOL_CHANNEL:	//1bit or 16 bit
		return	( nTagDataTypeBitSize == 0x0001 || nTagDataTypeBitSize == 0x0010 );

	case CHECK_BYTE_CHANNEL:
		return	( nTagDataTypeBitSize == 0x0008 || nTagDataTypeBitSize == 0x0010 );

	case CHECK_CHANNEL_DCHANNEL://16bit or 32 bit
		return	( nTagDataTypeBitSize == 0x0010 || nTagDataTypeBitSize == 0x0020 );

	case CHECK_BOOL_DCHANNEL:
		return	( nTagDataTypeBitSize == 0x0001 || nTagDataTypeBitSize == 0x0020 );

	default:
		return false;
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
 * IsDataTypeSizeの説明\n
 *  部品のデータ型とタグリストのデータ型にビット数の比較を行う。\n
 *
 * @param int nPartDataType \n
 *         I: 部品のデータ型ID \n
 * @param int TagDataType \n
 *         I: タグリストのデータ型 \n
 * @return	bool 判定 true:OK false:NG
 */
bool IsDataTypeSize( int nPartDataType, int TagDataType )
{
	int nTagDataTypeBitSize = GetTagDataTypeSize(TagDataType);
	return GetPartDataTypeSize( nPartDataType, nTagDataTypeBitSize );
}

//////////////////////////////////////////////////////////////////////////////
/**
 * IsDataTypeSizeの説明\n
 *  部品のデータ型とタグリストのデータ型にビット数の比較を行う。(マクロ用)\n
 *
 * @param int nWordNum \n
 *         I: サイズ(READCMEM/WRITECMEMで設定する値 CHANNEL単位) \n
 * @param DWORD dwTagListNo \n
 *         I: タグリストの配列要素番号 \n
 * @param int TagDataType \n
 *         I: タグリストのデータ型 \n
 * @param DWORD dwArraySize \n
 *         I: タグリストの最大要素番号 \n
 * @return	bool 判定 true:OK false:NG
 */
bool IsMacroDataSize( int nWordNum, DWORD dwTagListNo, int TagDataType, DWORD dwArraySize )
{
	if( nWordNum <= 0 ){
		TAG_DEBUG_PRINT("IsMacroDataSize##nWordNum <= 0\n" );
		return false;
	}

	if( !CheckArraySize( dwTagListNo, TagDataType, dwArraySize ) ){
		TAG_DEBUG_PRINT("IsMacroDataSize##CheckArraySize()==0\n" );
		return false;		//配列の要素が配列の最大要素数を超えている。
	}

	int nTagDataTypeBitSize = GetTagDataTypeSize(TagDataType);

	long	remainElemNum = 1;	//配列でない場合は1
	if( dwArraySize != 0 ){
		//配列の場合
		remainElemNum = dwArraySize - dwTagListNo;	//配列の残りの要素数
		TAG_DEBUG_PRINT("IsMacroDataSize##remainElemNum=%d\n", remainElemNum );
		if( remainElemNum <= 0 ){
			// 開始の要素番号が範囲外
			return false;
		}
	}

	TAG_DEBUG_PRINT("IsMacroDataSize##nWordNum=%d, dwTagListNo=%d, TagDataType=%x, dwArraySize=%x\n", nWordNum, dwTagListNo, TagDataType, dwArraySize );

	// 終端の要素番号が範囲内かを確認
	long	remainElemWord = remainElemNum;
	if( IsByteType( TagDataType ) ){
		// BYTEサイズ型の場合、最後の１バイト分端数を認める(ここではエラーにせず、コマンド発行時に丸める)
		remainElemWord = (remainElemWord + 1) / 2;	//チャネル単位のデータ数に変換
	}else if( TagDataType == CIP_DATATYPECODE_BOOL ){
		remainElemWord *= nTagDataTypeBitSize;			//ビット単位のデータ数に変換
	}else{
		remainElemWord *= nTagDataTypeBitSize;			//ビット単位のデータ数に変換
		remainElemWord /= 16;							//チャネル単位のデータ数に変換

		//STRING/CJ_STRING型は、1BYTE単位だが、1CHANNELとみなす。
		int nChannelSize = 1;
		if( ! IsStringType( TagDataType ) ){
			nChannelSize = nTagDataTypeBitSize / 16;
		}

		TAG_DEBUG_PRINT("IsMacroDataSize#1 nWordNum[%d] mod nChannelSize[%d]\n", nWordNum, nChannelSize );

		if( nChannelSize == 0 ){
			TAG_DEBUG_PRINT("IsMacroDataSize#4_Error\n" );
			return false;	//ありえないケースだが念のため。
		}

		if( nWordNum % nChannelSize != 0 ){
			TAG_DEBUG_PRINT("IsMacroDataSize#2_Error\n" );
			//タグ変数のサイズは、CHANNELで割り切れなければエラーにする。
			return false;
		}
	}

	TAG_DEBUG_PRINT("IsMacroDataSize##return Tag[%d] >= Macro[%d])\n", remainElemWord, nWordNum );
	return	( remainElemWord >= nWordNum );
}

//////////////////////////////////////////////////////////////////////////////
/**
 * CheckArraySizeの説明\n
 *  配列要素の比較を行う\n
 *
 * @param DWORD dwTagListNo \n
 *         I: タグリストの配列要素番号 \n
 * @param DWORD dwArraySize \n
 *         I: タグリストの最大要素番号 \n
 * @return	bool 判定 true:OK false:NG
 */
bool CheckArraySize( DWORD _dwTagListNo, int TagDataType, DWORD dwArraySize )
{
	if( dwArraySize == 0 ){
		return true;
	}

	int dwTagListNo = _dwTagListNo;
	
	int nTagDataTypeBitSize = GetTagDataTypeSize(TagDataType);
	/*		配列開始番号と先頭からの要素数とで意味が異なる。配列開始番号を２倍するのは間違い。
	if( nTagDataTypeBitSize == 0x0008 ){		//BYTEデータのときは、配列比較をするとき2倍にする。
		dwTagListNo *= 2;
	}
	*/
	
	return	( dwTagListNo < dwArraySize );
}

#ifdef _LINUX	// Added implementation
DWORD GetTagDeviceToListNo( WORD dwListNo1 )
{
	return dwListNo1;
}

void GetListNoToTagDevice( DWORD dwListNo, WORD &wListNo1 )
{
	wListNo1 = (WORD)(dwListNo & 0x0000FFFF);
}

bool IsDataTypeCheckError( DWORD dwListNo )
{
	if( dwListNo == DATATYPEERROR_FLG ){
		return true;
	}
	return false;
}
#endif

//////////////////////////////////////////////////////////////////////////////
/**
 * TAG_DEVICEで分散している配列要素番号を計算する\n
 *
 * @param WORD dwListNo1 \n
 *         I: タグリストの配列要素番号1 \n
 * @param WORD dwListNo2 \n
 *         I: タグリストの配列要素番号2 \n
 * @return	DWORD 配列要素番号
 */
DWORD GetTagDeviceToListNo( WORD dwListNo1, WORD dwListNo2 )
{
	// ListNo1に0xFFFFが入っているとエラーとして扱う仕様なため、
	// 最上位ビットが立つと（32768以上になると）ListNo2のビットを立てる仕様になっている。
	// そのため、元に戻す時にはListNo2をシフトするビット数を15bitとしている。
	if(dwListNo1 == (WORD)DATATYPEERROR_FLG)
	{
		return DATATYPEERROR_FLG;
	}
	return (DWORD)dwListNo1 + ( (DWORD)dwListNo2 << 15 );
}

//////////////////////////////////////////////////////////////////////////////
/**
 * 配列要素番号をTAG_DEVICEで分散して保存しているためその計算を行う\n
 *
 * @param DWORD dwListNo \n
 *         I: 配列要素番号 \n
 * @param WORD &dwListNo1 \n
 *         I: タグリストの配列要素番号1 \n
 * @param WORD &dwListNo2 \n
 *         I: タグリストの配列要素番号2 \n
 * @return	DWORD 配列要素番号
 */
void GetListNoToTagDevice( DWORD dwListNo, WORD &wListNo1, WORD &wListNo2 )
{
	// 既にエラーフラグがセットされているか確認する。
	// DATATYPEERROR_FLGにオフセット分がプラスされて渡されてくる可能性があるので、>=で確認する。
	if(dwListNo>=DATATYPEERROR_FLG)
	{	// エラーだった場合はwListNo1にエラーコード0xFFFFをセットします。
		wListNo1 = (WORD)0xFFFF;
		wListNo2 = (WORD)0xFFFF;
	}
	else
	{	// エラーでなかった場合は、普通にリスト番号をwListNo1とwListNo2にわけて戻します。
		wListNo1 = (WORD)(dwListNo & 0x00007FFF);
		wListNo2 = (WORD)((dwListNo>>15) & 0x00007);
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
 * データ型比較、サイズ比較のエラー値を取得する。\n
 *
 * @param WORD &dwListNo1 \n
 *         I: タグリストの配列要素番号1 \n
 * @return	WORD エラーコード
 */
WORD SetDataTypeCheckError( WORD wListNo1 )
{
	return DATATYPEERROR_FLG;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * データ型比較、サイズ比較のエラーかを確認する。\n
 * この関数に対する引数は本来の配列要素番号ではなく、PTAG_DEVICEの配列要素番号1であることに注意。\n
 * PTAG_DEVICEの配列要素番号1が0xFFFFの場合は特別な意味を持つ仕様ということ。\n
 *
 * @param WORD dwListNo \n
 *         I: タグリストの配列要素番号1 \n
 * @return	bool 判定 true:OK false:NG
 */
bool IsDataTypeCheckError( WORD dwListNo )
{
	return	( (WORD)dwListNo == (WORD)DATATYPEERROR_FLG );
}

