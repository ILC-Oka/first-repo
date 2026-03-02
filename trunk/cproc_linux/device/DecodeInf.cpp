/** @file
	@brief	DecodeInfクラス・基底クラス（宣言部）\n
			安川MP対応時に関数として長い物を移した。\n
*/
#include "CprocCommonInclude.h"

#include "CNSDecoder.h"
#include "CNSCommon.h"
#include "ccipcommon.h"
#include "nsconst.h"
#include "DecodeInf.h"
#include "host.h"
#include "TagUtl.h"
#include "CIPObject.h" //[NSV3 Porting]
#include "CIPCommonFunction.h"

using namespace configdata;


//ARエリアの、不連続エリア 基準アドレスとオフセット値計算
//[2011/04/27][NSV850][NEX-NJ対応][kajikawa]
void GetARAddressListNo( BYTE* tempAddress, unsigned long &tempListNo )
{
	//ARエリアの基準アドレスはAR10000
	if( tempListNo < RANGE_NEX_AR_L0 ){//存在しないエリア、無効なデータをセット
		tempListNo = 0xFFFF;//アドレス範囲外エラーにする
	}else if( tempListNo < RANGE_NEX_AR_H0 ){//基準アドレスを補正
		CIPPORT_DEBUG_DUMP( (char*)tempAddress, CIP_ACCESSKEY_SIZE );
		BYTE bAddress[4];
		DWORD	dwAddressSize = getDWORD_BYTE_LHToValue(&tempAddress[1]);
		dwAddressSize += ( OEESET_NEX_AR0 * 2 );
		getDWORD_ValueToBYTE_LH(dwAddressSize,bAddress);
		memcpy( &tempAddress[1], bAddress, sizeof(bAddress) );//基準アドレスをAR0に再設定
	}else if( tempListNo < RANGE_NEX_AR_L1 ){//存在しないエリア、無効なデータをセット
		tempListNo = 0xFFFF;//アドレス範囲外エラーにする
	}else if( tempListNo < RANGE_NEX_AR_H1 ){//オフセット値を補正
		tempListNo -= RANGE_NEX_AR_L1;
	}else{//AR11536～は存在しないエリア、無効なデータをセット
		tempListNo = 0xFFFF;//アドレス範囲外エラーにする
	}
	CIP_DEBUG_PRINT("DecodeInf::GetARAddressListNo tempListNo(%d)\n", tempListNo );
	CIPPORT_DEBUG_DUMP( (char*)tempAddress, CIP_ACCESSKEY_SIZE );
}

bool GetTagToAddressOffset( const char* cAddr, unsigned long listNo, int nDataType, BYTE *cmd )
{
	if( listNo == 0 ){
		//オフセット計算をしない。
		memcpy( cmd, cAddr, CIP_ADDRESS_OFFSET );	//4:CIP_ADDRESS_OFFSET
		return true;
	}
	BYTE _cmd[CIP_ADDRESS_OFFSET];
	memcpy( _cmd, cAddr, sizeof(_cmd) );
	unsigned long dwAddr = (((unsigned long)_cmd[1]) << 12 ) + (((unsigned long)_cmd[2]) << 4 ) + (unsigned long)_cmd[3];
	CIP_DEBUG_PRINT("GetAddressOffset %08x %d %x\n", dwAddr, listNo, nDataType );
	if( nDataType == CIP_DATATYPECODE_BOOL ){
		dwAddr += listNo;
	}else{//Channel系
		dwAddr += (listNo*16);
	}
	CIP_DEBUG_PRINT("GetAddressOffset %08x\n", dwAddr );
	cmd[0] = _cmd[0];
	cmd[1] = (BYTE)((dwAddr >> 12) & 0x000000FF);
	cmd[2] = (BYTE)((dwAddr >>  4) & 0x000000FF);
	cmd[3] = (BYTE)(dwAddr & 0x0000000F );
	
	return true;
}

bool GetTagToAccessKeyOffset( const char* cAddr, unsigned long listNo, int nDataType, BYTE *cmd, unsigned long tempBit)
{
	BYTE cOffset[4];
	CIP_DEBUG_PRINT("DecodeInf::GetTagToAccessKeyOffset tempBit(%d)\n", tempBit );
	
	memcpy( cmd, cAddr, CIP_ACCESSKEY_SIZE );//アクセスキー
	cmd[CIP_ACCESSKEY_SIZE] = (BYTE)nDataType;//型情報
	cmd[CIP_ACCESSKEY_SIZE + 1] = 0x00;//リザーブ
	
	//配列型タグでない場合や、CJ互換エリアで先頭ビット読み出し（DM0.0、HR0.0等）の場合はオフセット計算不要
	//ただしCJ互換エリアで先頭ビットでない場合（DM0.1、HR0.15等）の場合はオフセット計算必要
	//BOOL型の場合はビットオフセットを考慮する
	if( listNo == 0 && tempBit == 0 && nDataType != CIP_DATATYPECODE_BOOL ){
		//オフセット計算をしない。
		memset( cmd + CIP_ACCESSKEY_DATATYPE_SIZE, 0, sizeof(cOffset) );//オフセット情報
		return true;
	}
	
	switch(nDataType){
	case CIP_DATATYPECODE_SINT:
	case CIP_DATATYPECODE_USINT:
	case CIP_DATATYPECODE_BYTE:
		listNo *= 8;//オフセットをビット単位に変換
		break;
	case CIP_DATATYPECODE_BOOL:
	{
		//listNoにはビット情報含め、すでにビット単位で配列要素数が入っている
		//Address InfoのBitOffset情報をlistNoに移し、オフセットにビット情報を追加
		unsigned long	dwBitOffset 		= getDWORD_BYTE_LHToValue( &cmd[CIP_ACCESSKEY_BIT_OFFSET_PLACE] );
		CIP_DEBUG_PRINT("dwBitOffset %d\n", dwBitOffset );
		if( dwBitOffset != 0 ){
			listNo += dwBitOffset;
			memset( &cmd[CIP_ACCESSKEY_BIT_OFFSET_PLACE], 0, BIT_OFFSET_SIZE );
		}
		break;
	}
	default:
		listNo *= 16;//オフセットをビット単位に変換
		listNo += (BYTE)tempBit;//CJ互換のビットアクセス用、オフセットにビット情報を追加
		break;
	}
	
	memcpy( cmd + CIP_ACCESSKEY_DATATYPE_SIZE, &listNo, sizeof(listNo) );//オフセット情報
	CIP_DEBUG_DUMP((char*)cmd,CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE);
	return true;
}

//配列の場合は値分オフセットする。
//[2008/02/01][NSV800][CJ2/EIP対応][植田]
bool GetTagToAddress( int nHostNo, unsigned long key, unsigned long listNo, BYTE *cmd )
{
	const char	*pTag;
	int 		nDataType = 0;
	int 		type = 0;
	DWORD		dwArrayElementNum = 0;

	CIP_DEBUG_PRINT("DecodeInf::GetTagToAddress:VM[%08x][%08x]\n", key, listNo );
	pTag =g_TagListUse.FindTag( nHostNo, (DWORD)key, nDataType, dwArrayElementNum, type );
	if( pTag != NULL && type == TYPE_ADDRESS ){
		GetTagToAddressOffset( pTag, listNo, nDataType, cmd );
		CIP_DEBUG_PRINT("DecodeInf::GetTagToAddress TYPE_ADDRESS host(%d)\n", nHostNo );
		CIP_DEBUG_PRINT("DecodeInf::GetTagToAddress:VM[%02X]%02X%02X.%02X)\n",cmd[0],cmd[1],cmd[2],cmd[3] );
		return true;
	}else{
		//タグ解決したアドレスが存在しない。(念のため存在しないアドレス)
		cmd[0] = 0xFF;
		cmd[1] = 0xFF;
		cmd[2] = 0xFF;
		cmd[3] = 0xFF;
		CIP_DEBUG_PRINT("DecodeInf::GetTagToAddress: NotVM[%02X]%02X%02X.%02X)\n",cmd[0],cmd[1],cmd[2],cmd[3] );
		return false;
	}
}

//配列の場合は値分オフセットする。
//[2009/12/18][NSV840][NEX-NJ対応][kajikawa]
bool GetTagToAccessKey( int nHostNo, unsigned long key, unsigned long listNo, BYTE *cmd, unsigned long tempBit)
{
	const char	*pTag;
	int 		nDataType = 0;
	int 		type = 0;
	DWORD		dwArrayElementNum = 0;

	CIP_DEBUG_PRINT("DecodeInf::GetTagToAccessKey:VM[%08x][%08x]\n", key, listNo );
	//pTagの返り値を確認
	pTag = g_TagListUse.FindTag( nHostNo, (DWORD)key, nDataType, dwArrayElementNum, type );
	CIPPORT_DEBUG_DUMP( (char*)pTag, CIP_ACCESSKEY_SIZE );
	
	CIP_DEBUG_PRINT("DecodeInf::FindTag: nHostNo(%d) VM[%08x][%08x] \n nDataType(%d) dwArrayElementNum(%d) type(%d)\n ", nHostNo, (DWORD)key, listNo, nDataType, dwArrayElementNum, type );
	if( (pTag != NULL) && (type == TYPE_ADDRESS) && (memcmp( PARAMETER_ERROR_ACCESSKEY, pTag, CIP_ACCESSKEY_SIZE ) != 0) ){//TYPE_ADDRESS:1
		CIP_DEBUG_PRINT("DecodeInf::GetTagToAccessKey tempBit(%d)\n", tempBit );
		if( key == ( 0xFFFF0000 + ((nHostNo - 1) * 0x00000080) + 0x03 ) ){//ARエリアの場合は不連続エリアを考慮する
			CIP_DEBUG_PRINT("AR-DecodeInf::GetTagToAccessKey:VM[%08x][%08x]\n", key, listNo );
			BYTE cAddress[CIP_ACCESSKEY_SIZE];
			memcpy( cAddress, (char*)pTag, CIP_ACCESSKEY_SIZE );//アクセスキー
			GetARAddressListNo(cAddress,listNo);
			GetTagToAccessKeyOffset( (char*)cAddress, listNo, nDataType, cmd, tempBit );
		}else{
			GetTagToAccessKeyOffset( pTag, listNo, nDataType, cmd, tempBit );
		}
		CIP_DEBUG_PRINT("DecodeInf::GetTagToAccessKey TYPE_ADDRESS host(%d)\n", nHostNo );
		CIP_DEBUG_PRINT("DecodeInf::GetTagToAccessKey:VM[%02X]%02X%02X.%02X)\n",cmd[0],cmd[1],cmd[2],cmd[3] );
		CIP_DEBUG_DUMP((char*)cmd,CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE);
		return true;
	}else{
		//タグ解決したアドレスが存在しない。(念のため存在しないアドレス)
		//もしくはタグ解決していないIOMエリア(アドレスがエラーアドレス)
		memset(cmd, 0xFF, CIP_ACCESSKEY_SIZE);
		CIP_DEBUG_PRINT("DecodeInf::GetTagToAccessKey: NotVM[%02X]%02X%02X.%02X)\n",cmd[0],cmd[1],cmd[2],cmd[3] );
		return false;
	}
}

//CJ互換エリアの場合の、タグリスト問い合わせ用VM,オフセット計算
//[2010/01/25][NSV840][NEX-NJ対応][kajikawa]
void GetTaglistKeyCJCompatible( int nHostNo, unsigned long &key, unsigned long &tempListNo, BYTE iokind )
{
	CIP_DEBUG_PRINT("DecodeInf::GetTaglistKeyCJCompatible: iokind[%02X]\n",iokind );
	
	key = 0xFFFF0000 + (nHostNo - 1) * 0x00000080;//VM：ホスト番号とエリア種別によりオフセットを加える
					//CIOの場合：0xFFFF0000 + (N-1) * 0x00000080 : (Nはホスト番号)
	
	switch( iokind ){
	case 0x80:	//CIO チャネル
	case 0xB0:	//CIO チャネル
	case 0x30:	//CIO ビット
	case 0x00:	//CIO ビット
		key += 0;
		break;
	case 0xB1:	//WR チャネル
	case 0x31:	//WR ビット
		key += 0x01;
		break;
	case 0xB2:	//HR チャネル
	case 0x32:	//HR ビット
		key += 0x02;
		break;
	case 0xB3:	//AR チャネル
	case 0x33:	//AR ビット
		key += 0x03;
		break;
	case 0x82:	//DM チャネル
	case 0x02:	//DM ビット
		key += 0x04;
		break;
	case 0x98:	//EM チャネル
	case 0x0A:	//EM ビット
		key += 0x09;
		break;
	case 0xA0:	//EM_0 チャネル
	case 0x90:	//EM_0 チャネル
	case 0x20:	//EM_0 ビット
		key += 0x0A;
		break;
	case 0xA1:	//EM_1 チャネル
	case 0x91:	//EM_1 チャネル
	case 0x21:	//EM_1 ビット
		key += 0x0B;
		break;
	case 0xA2:	//EM_2 チャネル
	case 0x92:	//EM_2 チャネル
	case 0x22:	//EM_2 ビット
		key += 0x0C;
		break;
	case 0xA3:	//EM_3 チャネル
	case 0x93:	//EM_3 チャネル
	case 0x23:	//EM_3 ビット
		key += 0x0D;
		break;
	case 0xA4:	//EM_4 チャネル
	case 0x94:	//EM_4 チャネル
	case 0x24:	//EM_4 ビット
		key += 0x0E;
		break;
	case 0xA5:	//EM_5 チャネル
	case 0x95:	//EM_5 チャネル
	case 0x25:	//EM_5 ビット
		key += 0x0F;
		break;
	case 0xA6:	//EM_6 チャネル
	case 0x96:	//EM_6 チャネル
	case 0x26:	//EM_6 ビット
		key += 0x10;
		break;
	case 0xA7:	//EM_7 チャネル
	case 0x97:	//EM_7 チャネル
	case 0x27:	//EM_7 ビット
		key += 0x11;
		break;
	case 0xA8:	//EM_8 チャネル
	case 0x28:	//EM_8 ビット
		key += 0x12;
		break;
	case 0xA9:	//EM_9 チャネル
	case 0x29:	//EM_9 ビット
		key += 0x13;
		break;
	case 0xAA:	//EM_A チャネル
	case 0x2A:	//EM_A ビット
		key += 0x14;
		break;
	case 0xAB:	//EM_B チャネル
	case 0x2B:	//EM_B ビット
		key += 0x15;
		break;
	case 0xAC:	//EM_C チャネル
	case 0x2C:	//EM_C ビット
		key += 0x16;
		break;
	case 0xAD:	//EM_D チャネル
	case 0x2D:	//EM_D ビット
		key += 0x17;
		break;
	case 0xAE:	//EM_E チャネル
	case 0x2E:	//EM_E ビット
		key += 0x18;
		break;
	case 0xAF:	//EM_F チャネル
	case 0x2F:	//EM_F ビット
		key += 0x19;
		break;
	case 0xE0:	//EM_10 チャネル
	case 0x60:	//EM_10 ビット
		key += 0x1A;
		break;
	case 0xE1:	//EM_11 チャネル
	case 0x61:	//EM_11 ビット
		key += 0x1B;
		break;
	case 0xE2:	//EM_12 チャネル
	case 0x62:	//EM_12 ビット
		key += 0x1C;
		break;
	case 0xE3:	//EM_13 チャネル
	case 0x63:	//EM_13 ビット
		key += 0x1D;
		break;
	case 0xE4:	//EM_14 チャネル
	case 0x64:	//EM_14 ビット
		key += 0x1E;
		break;
	case 0xE5:	//EM_15 チャネル
	case 0x65:	//EM_15 ビット
		key += 0x1F;
		break;
	case 0xE6:	//EM_16 チャネル
	case 0x66:	//EM_16 ビット
		key += 0x20;
		break;
	case 0xE7:	//EM_17 チャネル
	case 0x67:	//EM_17 ビット
		key += 0x21;
		break;
	case 0xE8:	//EM_18 チャネル
	case 0x68:	//EM_18 ビット
		key += 0x22;
		break;

	default:
		//TIM,CNT,TU,CU型はエラーとする
		key = 0xFFFFFFFF;	//不正な値
	}
	
	CIP_DEBUG_PRINT("DecodeInf::GetTaglistKeyCJCompatible_e: key[%08X] \n",key );

}



/**
@breif チャネル番号の取得
@retval 
*/
int DecodeInf::getChannelNum() {
	if (len == 0){
		int ret = (bit == 0) ? 0 : 1;
		if (num > 16){
			ret += num / 16;
			ret += (num % 16 == (16 - bit)) ? 0 : 1;
		}
		return ret;
	} else {
		return num * len;
	}
}

void DecodeInf::CalcAddressOffset( int chNo, unsigned long &tempAddr, unsigned long &tempBit, unsigned long &tempListNo )
{
	if (len == 0){
		// 2006.02.06	[NSV660]マルチベンダ(Siemens)対応
		div_t d = {0};
		
		if( ISSIEMENS( model ) ){	// Siemens_S7
			tempBit = 8 * addr + bit + chNo;
			d = div(tempBit, 8);
		}else{
			tempBit = 16 * addr + bit + chNo;
			d = div(tempBit, 16);
		}
		
		tempAddr = d.quot;
		tempBit = d.rem;
	} else {
		tempAddr = addr + chNo;
		tempBit = 0;
	}

	tempListNo = listNo;
}

void DecodeInf::CalcTagOffset( int chNo, unsigned long &tempAddr, unsigned long &tempBit, unsigned long &tempListNo )
{
	tempAddr = addr;
	tempBit = bit;
	tempListNo = listNo + chNo;
}

void DecodeInf::GetOffset( int chNo, unsigned long &tempAddr, unsigned long &tempBit, unsigned long &tempListNo )
{
	if( channelNo == TAG_AREANO ){
		CalcTagOffset( chNo, tempAddr, tempBit, tempListNo );
		CIP_DEBUG_PRINT("DecodeInf::GetOffset:VM(%d)(%d)(%d)(%d)\n", chNo, tempAddr, tempBit, tempListNo );
	}else{
		CalcAddressOffset( chNo, tempAddr, tempBit, tempListNo );
		CIP_DEBUG_PRINT("DecodeInf::GetOffset:UM(%d)(%d)(%d)(%d)\n", chNo, tempAddr, tempBit, tempListNo );
	}
}

/**
@breif コマンドの取得
下記のコマンドを取得する
	cmd[0]：IO種別
	cmd[1]：アドレスのオフセット
	cmd[2]：
	cmd[3]：ビット位置
	
拡張の場合
	cmd[0]：IO種別
	cmd[1]：ブロック番号、バンク番号
	cmd[2]：
	cmd[3]：アドレスのオフセット
	cmd[4]：
	cmd[5]：ビット位置

  @retval none
  @note		2006.12.14 安川MPシリーズ対応\n
*/	
bool DecodeInf::getCommand( int chNo, BYTE *cmd )
{
	return getCommand( chNo, cmd, INVALID_SBSWTYPE );
}

bool DecodeInf::getCommand(int chNo, BYTE *cmd, int SBSWType)
{
	if (chNo < 0 || NULL == cmd) return false;
	unsigned long tempAddr	= 0;
	unsigned long tempBit	= 0;
	unsigned long tempListNo = 0;
	
	GetOffset( chNo, tempAddr, tempBit, tempListNo );

	// 2006.01.12	[NSV660]マルチベンダ(Siemens)対応
	// シーメンスPLCの場合、ブロック番号を設定するようにする
	// 2006.03.27	[NSV660]新温調ユニット(EJ1/E5CN)対応
	// EJ1/E5CNの場合、ブロック番号(号機番号)を設定するようにする
	// 2006.06.19	[NSV660]三菱計算機リンク対応
	// 三菱計算機リンクの場合、拡張ファイルレジスタのバンク番号を設定するようにする
	// 2008.04.28   タグ解決処理を追加する。
	if ( channelNo == TAG_AREANO && model == configdata::CJ2 ){
		//タグリストのアドレス情報取得
		return GetTagToAddress( host, tempAddr, tempListNo, cmd );
	
	//NEX-NJ タグ変数
	}else if(model == configdata::NEX_NJ ){
		
		if( channelNo == TAG_AREANO ){
			//タグリストのアドレス情報(アクセスキー)取得
			return GetTagToAccessKey( host, tempAddr, tempListNo, cmd, tempBit);
		}
		else{//NEX-NJ CJ互換エリア
			CIP_DEBUG_PRINT("DecodeInf::GetTaglistKeyCJCompatible\n");
			CIP_DEBUG_PRINT("DecodeInf::temp:[%08x][%08x][%08x]\n", tempAddr, tempListNo ,tempBit );

			tempListNo = tempAddr;//DM12345.12の場合 tempAddrには「12345」が入っている
			GetTaglistKeyCJCompatible ( host, tempAddr, tempListNo, ioKind );
			//タグリストのアドレス情報(アクセスキー)取得
			return GetTagToAccessKey( host, tempAddr, tempListNo, cmd, tempBit);
		}
	}else if( IS_EXT_REQUEST_TARGET( model ) ){	// Siemens_S7
		cmd[0] = ioKind;
		cmd[1] = (BYTE)((nBlockNo & 0xff00) >> 8);
		cmd[2] = (BYTE)(nBlockNo & 0x00ff);
		cmd[3] = (BYTE)((tempAddr & 0xff00) >> 8);
		cmd[4] = (BYTE)(tempAddr & 0xff);
		cmd[5] = (BYTE)(tempBit & 0xff);
		CIP_DEBUG_PRINT("DecodeInf::getCommand#1:UM[%02X]%02X%02X.%02X)\n",cmd[0],cmd[1],cmd[2],cmd[3], cmd[4], cmd[5] );
	}else if( model == configdata::YASUKAWA_MP ){
		/// 2006.12.14 安川MPシリーズ対応 SBの場合のIO種別をビットタイプに変換する
		if( SBSWType == 0 ){
			cmd[0] = ioKind - 0x80;
		}else{
			cmd[0] = ioKind;
		}
		cmd[1] = (BYTE)((tempAddr & 0xff00) >> 8);
		cmd[2] = (BYTE)(tempAddr & 0xff);
		cmd[3] = (BYTE)(tempBit & 0xff);
		CIP_DEBUG_PRINT("DecodeInf::getCommand#2:UM[%02X]%02X%02X.%02X)\n",cmd[0],cmd[1],cmd[2],cmd[3] );
	}else if( IS_OMRON_REQUEST( model ) ){
		cmd[0] = ChgIoKindForOmDevice( ioKind, tempAddr );
		cmd[1] = (BYTE)((tempAddr & 0xff00) >> 8);
		cmd[2] = (BYTE)(tempAddr & 0xff);
		cmd[3] = (BYTE)(tempBit & 0xff);
		CIP_DEBUG_PRINT("DecodeInf::getCommand#3:UM[%02X]%02X%02X.%02X)\n",cmd[0],cmd[1],cmd[2],cmd[3] );
	}else if( model == configdata::NEX_NJ_CLK ){
		cmd[0] = ChgIoKindForOmDevice( ioKind, tempAddr );
		cmd[1] = (BYTE)((tempAddr & 0xff00) >> 8);
		cmd[2] = (BYTE)(tempAddr & 0xff);
		cmd[3] = (BYTE)(tempBit & 0xff);
		CIP_DEBUG_PRINT("DecodeInf::getCommand#5:UM[%02X]%02X%02X.%02X)\n",cmd[0],cmd[1],cmd[2],cmd[3] );
	}else{
		cmd[0] = ioKind;
		cmd[1] = (BYTE)((tempAddr & 0xff00) >> 8);
		cmd[2] = (BYTE)(tempAddr & 0xff);
		cmd[3] = (BYTE)(tempBit & 0xff);
		CIP_DEBUG_PRINT("DecodeInf::getCommand#4:UM[%02X]%02X%02X.%02X)\n",cmd[0],cmd[1],cmd[2],cmd[3] );
	}
	
	return true;
}

/**
  @breif 範囲外のCVモードをCSモードに変換する(OMRONデバイス用)
  @param fromIoKind [in] 	I/O種別番号
  @param tempAddr [in/out] 	チャネルのアドレス値（変換前,後)
  @return 変換後のI/O種別番号
  [2008/04/28][NSV800][CJ2/EIP対応][植田]
*/
BYTE DecodeInf::ChgIoKindForOmDevice( BYTE fromIoKind, unsigned long &tempAddr )
{
	switch (fromIoKind ){
	case 0x00://CIO,AR CVモード(ビット)
		if      ( tempAddr < 0x09FC ){	//0x09FC(2556)   CIO(CVモード)の領域
			return fromIoKind;
		}else if( tempAddr < 0x0B00 ){ //0x0B00(2816)    CIO(CSモード)の領域
			return 0x30;
		}else if( tempAddr < 0x0EC0 ){	//0x0EC0(3776)   AR(CVモード)の領域
			return fromIoKind;
		}else{							//               AR(CSモード)の領域
			tempAddr -= 0x0B00;
			return 0x33;
		}
	case 0x80://CIO,AR CVモード(チャネル)
		if     ( tempAddr < 0x09FC ){	//0x09FC(2556)   CIO(CVモード)の領域
			return fromIoKind;
		}else if( tempAddr < 0x0B00 ){	//0x0B00(2816)   CIO(CSモード)の領域
			return 0xB0;
		}else if( tempAddr < 0x0EC0 ){	//0x0EC0(3776)   AR(CVモード)の領域
			return fromIoKind;
		}else{							//               AR(CSモード)の領域
			tempAddr -= 0x0B00;
			return 0xB3;
		}
	case 0x01://CU,TU
		if     ( tempAddr < 0x0800 ){					//0x0800  TU(CVモード)の領域
			return fromIoKind;
		}else if( addr < 0x0800 && tempAddr >= 0x0800 ){//0x0800  TU(CSモード)の領域
			return 0x09;
		}else if( tempAddr < 0x1000 ){					//0x1000  CU(CVモード)の領域
			return fromIoKind;
		}else{											//        CU(CSモード)の領域
			tempAddr = tempAddr - 0x0800 + 0x8000;
			return 0x09;
		}
	case 0x81://CNT,TIM
		if     ( tempAddr < 0x0800 ){					//0x0800  TIM(CVモード)の領域
			return fromIoKind;
		}else if( addr < 0x0800 && tempAddr >= 0x0800 ){//0x0800  TIM(CSモード)の領域
			return 0x89;
		}else if( tempAddr < 0x1000 ){					//0x1000  CNT(CVモード)の領域
			return fromIoKind;
		}else{											//        CNT(CSモード)の領域
			tempAddr = tempAddr - 0x0800 + 0x8000;
			return 0x89;
		}
	default:
		//何もしない
		return fromIoKind;
	}
	return fromIoKind;
}

/**
  @breif タグのキーを取得する。
  @param cmd [out] 			コマンドデータ
  @return true/false		取得の成功/失敗
  [2008/02/01][NSV800][CJ2/EIP対応][植田]
*/
bool DecodeInf::getCommandTag(BYTE *cmd){

	if ( channelNo != TAG_AREANO ){ 
		ASSERT(0);
		return false;
	}
	
	//VM情報
	memcpy( cmd, &addr, sizeof(BYTE)*4);	//4:CIP_ADDRESS_OFFSET
	
	return true;
}

// 2006.02.17	[NSV660]マルチベンダ(Siemens)対応
bool DecodeInf::isByte(){
	if( ISSIEMENS( model ) ){	// Siemens_S7
		
		// 2006.02.22	[NSV660]マルチベンダ(Siemens)対応　不具合No.4対応
		if((ioKind & 0x80) != 0){
			
			if((channelNo == 41) || (channelNo == 42) || (channelNo == 43) || ((channelNo >= 46) && (channelNo <= 4140))){
				return true;
			}
		}
	}
	return false;
}
