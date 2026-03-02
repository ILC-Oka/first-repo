/** @file
	@brief プロトコルレイヤ・CCIPGetVariableMultipleByAccessKeyResponseサービス受信要求実行のインターフェイス・実装部
*/
#include "../commonLib/Include/utl_win.h"
#include "../commonLib/Include/os9000_dummy.h"
#include <limits.h>
#include "CCIPGetVariableMultipleByAccessKeyResponse.h"
#include "ccipcommon.h"
#include "CIPCommonFunction.h"

//SBSWデータセット用
#include "SbConfig.h"
#include "SwConfig.h"
#include "SeConfig.h"
#include "SBSWDataMemory.h"
#include "SBSWNTCompatible.h"
#include "nsconst.h"

const int READDATA_OFFSET = 2; ///< 応答用データオフセットサイズ
const int RES_HEAD_SIZE = 4; ///< 応答バッファのヘッダサイズ(コマンドコード+レスポンスコード)
const int RES_DATA_SIZE = 2; ///< 応答データのサイズ(データ(2バイト))
const int BUF_REVISE_OFFSET = 2; ///< SINTが含まれている時のバッファ補正時に必要なオフセットサイズ(上位バイトにゼロを付加し2バイトで扱う)
const int RES_DATA_OFFSET = 4; ///< 応答用データオフセットサイズ

/**
	@brief SINT配列 レスポンスデータ補正
	@param size [in] size バッファ長
	@param buf [in] 受信バッファ
	@param dataSize [in] 受信データ長
	@return SINT分を補正した後のデータ長
*/
int CCIPGetVariableMultipleByAccessKeyResponse::measure_SINT(int size, BYTE *buf, int dataSize)
{
	if( cmdCipDataType == NULL ){
		return dataSize;	//NULLのときは、SINTの確認を行わない。
	}
	
	const BYTE*		pCmdDataType = cmdCipDataType->getBuffer();
	const BYTE*		pCmdBoolChk = cmdCipBoolChk->getBuffer();
	CIP_DEBUG_PRINT("CCIPGetVariableMultipleByAccessKeyResponse::measure_SINT#pCmdDataType=%X(it should be !0)\n", pCmdDataType );
	if( pCmdDataType == NULL ){
		return dataSize;	//NULLのときは、SINTの確認を行わない。
	}

	CIP_DEBUG_PRINT("CCIPGetVariableMultipleByAccessKeyResponse::measure_SINT Num(%d)\n", type.getDataNum() );
	CIP_DEBUG_PRINT("CCIPGetVariableMultipleByAccessKeyResponse::measure_SINT size-o(%d)\n", size );
	CIPPORT_DEBUG_DUMP( (char*)buf, dataSize );

	//コマンドコード、レスポンスコードを除外
	int		numberOfValues	= getWORD_BYTE_LHToValue(&buf[HEADEROFFSET_CIPRESPONSE]);
	int		dataCount		= RES_HEAD_SIZE + RES_DATA_OFFSET + (RES_DATA_SIZE * numberOfValues);
	BYTE*	pbuf = buf + dataCount;
	size -= dataCount;
	BYTE	swapBuf;
	int adjustment_count;
	
	for( int i = 0; i < numberOfValues; i++){
		CIP_DEBUG_PRINT( "pCmdDataType[%3d]=%02X\n", i, pCmdDataType[i] );
		int		dataByteSize = getWORD_BYTE_LHToValue(&buf[HEADEROFFSET_CIPRESPONSE + RES_DATA_OFFSET + (RES_DATA_SIZE * i)]);
		//SINT/USINT/BYTE配列のレスポンスデータを補正する
		if ( IsBYTEType( pCmdDataType[i] ) ){
			CIP_DEBUG_PRINT( "pCmdDataType[%3d]=%02X:pbuf[0,1]=(%02X.%02X) %d#%d\n", i, pCmdDataType[i], pbuf[0], pbuf[1], dataByteSize, size );
			//奇数バイトの読出し時は最後にパディングが入っているため、最後のデータは補正しない
			adjustment_count = dataByteSize - (dataByteSize % RES_DATA_SIZE);
			
			for(int j = 0; j < adjustment_count; j++){//配列でないSINT型変数のレスポンスは補正しない
				memmove(pbuf + 1 , pbuf, size - 1 );
				pbuf[1] = 0;	//CIPの2byte値は、LHの順で並んでいる 2byte値にするためH側を追加する。
				size -= RES_DATA_SIZE;
				pbuf += RES_DATA_SIZE;
			}
			dataSize += adjustment_count;	//adjustment_count個について1BYTEずつ増えるため
			if ( (dataByteSize % RES_DATA_SIZE) == 1){//SINT型変数の奇数バイト読出し時
				size -= RES_DATA_SIZE;
				pbuf += RES_DATA_SIZE;//補正をしないデータ部分のサイズをずらす
			}
		//STRING型のレスポンスデータを補正する
		}else if ( IsNEXStringType( pCmdDataType[i] ) ){
			CIP_DEBUG_PRINT( "string dataByteSize[%d]=%d\n", i, dataByteSize );
			//奇数バイトの読出し時は最後にパディングが入っているため、最後のデータも補正する
			adjustment_count = (dataByteSize/RES_DATA_SIZE) + (dataByteSize % RES_DATA_SIZE);
			for(int j = 0; j < adjustment_count; j++){
				swapBuf = pbuf[1];
				pbuf[1] = pbuf[0];
				pbuf[0] = swapBuf;
				size -= RES_DATA_SIZE;
				pbuf += RES_DATA_SIZE;
			}
		//BOOL型のレスポンスデータを補正する
		}else if ( IsBOOLType( pCmdDataType[i] ) ){
			CIP_DEBUG_PRINT( "bool dataByteSize[%d]=%d pCmdBoolChk[%x]\n", i, dataByteSize,pCmdBoolChk[i] );
			if( 1 == pCmdBoolChk[i] ){
				if( 1 == (dataByteSize % RES_DATA_SIZE) ){//奇数バイト読み込み
					//先頭のみ補正
					CIP_DEBUG_PRINT( "size1=%d \n", size );
					adjustment_count = (dataByteSize/RES_DATA_SIZE) + (dataByteSize % RES_DATA_SIZE);
					memmove(pbuf + 1 , pbuf, dataByteSize );
					pbuf[0] = 0;	//先頭の補足
					size -= ( RES_DATA_SIZE * adjustment_count );
					pbuf += ( RES_DATA_SIZE * adjustment_count );
				}else{//偶数バイト読み込み
					//先頭と最後尾の補正
					CIP_DEBUG_PRINT( "size2=%d \n", size );
					adjustment_count = (dataByteSize/RES_DATA_SIZE);
					memmove(pbuf + 1 , pbuf, size - 1 );
					pbuf[0] = 0;	//先頭の補足
					size -= ( RES_DATA_SIZE * adjustment_count );
					pbuf += ( RES_DATA_SIZE * adjustment_count );
					
					memmove(pbuf + 2 , pbuf + 1, size - 1 );
					pbuf[1] = 0;	//最後尾の補足
					size -= RES_DATA_SIZE;
					pbuf += RES_DATA_SIZE;
					dataSize += RES_DATA_SIZE;
				}
			}else{
				size -= (dataByteSize + (dataByteSize%RES_DATA_SIZE) );//pad分も含めてずらす;
				pbuf += (dataByteSize + (dataByteSize%RES_DATA_SIZE) );//pad分も含めてずらす
			}
		}else{
			size -= dataByteSize;
			pbuf += dataByteSize;
		}

		dataCount += dataByteSize;
		if( dataCount >= dataSize ){
			break;
		}
	}
	CIP_DEBUG_PRINT("CCIPGetVariableMultipleByAccessKeyResponse::measure_SINT_e size-o(%d)\n", size );
	CIPPORT_DEBUG_DUMP( (char*)buf, dataSize );

	return dataSize;
}

/**
	@brief 受信したレスポンスコードを共有メモリにセットする
	@param _host [in] ホスト番号
	@param buf [in] レスポンスコードのバッファ
	@param size [in] レスポンスコードのサイズ
	@param _cmdType [in] コマンド種別
	@param finsAddr [in] コマンド送信時のFinsアドレス
	@return 成功/失敗
*/
bool CCIPGetVariableMultipleByAccessKeyResponse::set(short _host, BYTE *buf, int size, int _cmdType, int hostType, BYTE* finsAddr)
{
	CIP_DEBUG_PRINT("CCIPGetVariableMultipleByAccessKeyResponse::set\n");
	CIP_DEBUG_DUMP( (char*)buf, 4 );
	if(sendcmdData != NULL){//書き込みコマンド実行後の場合はNULLをセットしている
		//正常終了のレスポンスの場合にデータチェックする、レスポンスがすでにエラーの場合はデータチェックせず、後の処理でエラーをセットする
		if( 0 == memcmp(&buf[ERROROFFSET_CIPRESPONSE],CIP_NOMAL_RESPCODE, sizeof(CIP_NOMAL_RESPCODE)) ){
			CIP_DEBUG_PRINT("CCIPGetVariableMultipleByAccessKeyResponse::checkDataBytesize\n" );
			const BYTE*		pCmdData = sendcmdData->getBuffer();//送信コマンドデータ列を取得
			checkDataBytesize(pCmdData, buf);//送受信データのサイズ比較
		}
	}
	
	if(false == CCIPResponse::set(_host, buf, size, _cmdType, hostType,finsAddr)){
		return false;
	}
	if( 0 == size ) return true;

	size = measure_SINT( nsconst::RECEIVE_BUF_SIZE, buf, size );

	if( chnlData == NULL || cmdData == NULL ){
		return setReadData(buf, size);
	}
	
	int numberOfValues = getWORD_BYTE_LHToValue(&buf[HEADEROFFSET_CIPRESPONSE]);
	int dsize = HEADEROFFSET_CIPRESPONSE + RES_DATA_OFFSET + numberOfValues * RES_DATA_SIZE;
	BYTE*	pbuf = buf + dsize;
	
	if ( false == setOptData( pbuf, size - dsize ) ){
		return	false;
	}
	setSBSWData( pbuf, size - dsize, _host );

	return	true;
}

/**
	@brief 読み出したデータを共有メモリに書き込む
	@param buf [in] 書き込みデータ
	@param id  [in] 書込み用情報を取得するID
	@return true/false
*/
bool  CCIPGetVariableMultipleByAccessKeyResponse::setData(BYTE* buf, int id)
{
	WORD data = getWORD_BYTE_LHToValue(buf);
	CIP_DEBUG_PRINT("CCIPGetVariableMultipleByAccessKeyResponse::setData id(%d) data(%d)\n", id, data );
	if (0 != type.getBitPlace(id)){
		data = ((data & type.getBitPlace(id)) == 0) ? 0 : 1;
	}
	CIP_DEBUG_PRINT("CCIPGetVariableMultipleByAccessKeyResponse::setData2\n");
	return  setNext(type.getId(id), data);
}

/**
	@brief 最適化されたコマンド応答を共有メモリに書き込む
	@param buf [] 応答バッファ
	@param bufSize 応答バッファ長
	@return true/false
*/
bool  CCIPGetVariableMultipleByAccessKeyResponse::setOptData(BYTE* buf, int bufSize)
{
	//バッファサイズが０の時は何もせずに正常終了
	if( bufSize == 0 ) return true;
	if( bufSize < 0 ) return false;
	if( buf == NULL ) return false;

	const BYTE*		baseCmdData = chnlData->getBuffer();
	CIP_DEBUG_DUMP( (char*)baseCmdData, type.getDataNum()*CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE );
	int		place;
	
	CIP_DEBUG_PRINT("CCIPGetVariableMultipleByAccessKeyResponse::setOptData#baseCmdData=%X(it should be !0)\n", baseCmdData );
	if (baseCmdData == NULL) return false;

	CIP_DEBUG_PRINT("CCIPGetVariableMultipleByAccessKeyResponse::setOptData Loop(%d) Num(%d)\n",  type.getWriteCount(), type.getDataNum() );
	
	for( int i = 0; i < type.getDataNum(); i++)
	{
		if( IsBOOLType(baseCmdData[CIP_ACCESSKEY_SIZE + i*CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE]) ){
			CIP_DEBUG_PRINT("BOOLTypeSearch\n");
			//アクセスキーと変数の型と、ビット情報をクリアしたオフセット値を検索キーとしてサーチする
			BYTE searchKey[CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE];
			memcpy( searchKey, &baseCmdData[i*CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE], CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE);
			searchKey[NJ_BIT_PLACE] = searchKey[NJ_BIT_PLACE] & 0xF0;//ビット情報をクリア
			place = cmdData->search(searchKey, CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE);
		}else{
			//アクセスキーと変数の型とオフセット値を検索キーとしてサーチする
			place = cmdData->search(&baseCmdData[i*CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE], CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE);
		}
		CIPPORT_DEBUG_DUMP( (char*)&baseCmdData[i*CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE], CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE );
		CIP_DEBUG_PRINT("place=%d\n", place );
		if( -1 == place ) continue;
		if( false == setData(&buf[ place * READDATA_OFFSET ], i)) break;
	}
	return true;
}

/**
	@brief 読み出したデータを共有メモリに書き込む
	@param buf [in] 書き込みデータ
	@param bufSize [in] 書込み用情報を取得するID
	@return true/false
*/
bool  CCIPGetVariableMultipleByAccessKeyResponse::setReadData(BYTE* buf, int bufSize)
{
	CIP_DEBUG_PRINT("CCIPGetVariableMultipleByAccessKeyResponse::setReadData (%d) Num(%d)\n",  type.getWriteCount(), type.getDataNum() );
	if( bufSize == 0 ) return true;
	if( bufSize < 0 ) return false;
	if( buf == NULL ) return false;

	BYTE* pbuf = buf;
	buf += HEADEROFFSET_CIPRESPONSE;
	for (int i = 0; i < type.getDataNum(); i++)
	{
		if(false == setData(buf, i)){
			break;
		}

		buf += READDATA_OFFSET;
		//応答の終端
		if(buf == pbuf+bufSize){
			return true;
		}
	}
	return true;
}

/**
	@brief 最適化されたレスポンスコードを共有メモリに書き込む
	@param BYTE* buf [in] レスポンスバッファ
	@param bufSize [in] レスポンスバッファ長
	@param _host [in] ホストID
	@return true/false

  	@todo1.	2006.09.16 [NSV670] NT互換標準化対応 \n
  	@todo 2.	2011.02.14 [NSV850] EIP接続時にPLC初期化しない機能が動作しない件を修正
*/

bool  CCIPGetVariableMultipleByAccessKeyResponse::setSBSWData(BYTE* buf, int bufSize, short _host)
{
	CIP_DEBUG_PRINT("CCIPGetVariableMultipleByAccessKeyResponse::setSBSWData bufSize(%d)\n", bufSize );
	
	//バッファサイズが０の時は何もせずに正常終了
	if( bufSize == 0 ) return true;
	if( bufSize < 0 ) return false;
	if( buf == NULL ) return false;
	if( cmdData == NULL ) return false;

	//SBSWの情報をセットする
	SbConfig sbDataConfig;
	SwConfig swDataConfig;
	SeConfig seDataConfig;	///<todo1.	2006.09.16 ウインドウ制御エリア設定情報追加
	SBDataMemory sbMemory;
	SWDataMemory swMemory;

	SbSwConfig* sbswConfig[3]={ &sbDataConfig, &swDataConfig, &seDataConfig };///<todo1.	2006.09.16 ウインドウ制御エリア設定情報追加
	SBSWDataMemory* sbswDataMemory[2] = {&sbMemory, &swMemory};
	RunMemory mem;
	Thread_Unsuspendable lock;
	bool res = false;

	// todo 2. モニタ値取得初回フラグ
	static bool bMonitorInitial = false;
	if( !mem.getSBSWInitialFlg() ){
		bMonitorInitial = false;
	}

	///todo1.	2006.09.16 [NSV670] NT互換標準化対応
	if(sbswConfig[0]->getNTCompatible() > 0){	// NT互換
		if(sbswConfig[0]->getHostNo() == 0) return res; // $SBの割付先がPTメモリの場合NG
		if(!sbswConfig[0]->isInit()) return res;

		if( _host == sbswConfig[0]->getHostNo() ){
			BOOL bSBCheck = TRUE;
			const SHORT *extSBFlg = sbswConfig[0]->getExtFlag();
			// 全SBにチェックが入っているかチェック
			for(int j = 0; j < 4; j++){
				if(( extSBFlg[j] != 0xFFFF) == 0 ){
					bSBCheck = FALSE;
					break;
				}
			}
			///$SW0～$SW9の割付アドレス連動チェック
			BOOL bSWCheck = TRUE;
			BOOL bSW0Check = TRUE;
			const SHORT *extSWFlg = sbswConfig[1]->getExtFlag();
			///画面番号
			if( ( extSWFlg[0] != 0xFFFF ) == 0 ){
				bSW0Check = FALSE;
			}
			///ポップアップ
			if( ( extSWFlg[1] != 0xFFFF ) == 0 ){
				bSWCheck = FALSE;
			}

			int nOffset = 0;
			BYTE nDataWork;

			///todo1.	2006.09.16 ウインドウ制御エリア対応
			for( int i = 0; i < 3; i++ ){
				/// ウインドウ制御エリア設定なしのとき
				if( i == 2 && sbswConfig[1]->GetWindowControlArea( ) == 0 ) continue;

				// 全SBにチェックが入っている場合のみ
				if( bSBCheck ){
					if(i == 1){
						nOffset = NT_CONTROL_AREA_CH_OFFSET;
					}
					const BYTE* sbswAreaData = sbswConfig[0]->getChannelData();
					int place = cmdData->search(&sbswAreaData[nOffset*CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE], CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE);
					if(-1 == place){
						continue;
					}
					if( (place * READDATA_OFFSET) >= bufSize){
						continue;
					}
					WORD data = getWORD_BYTE_LHToValue(&buf[place*READDATA_OFFSET]);

					if(i == 0){
						if( bSW0Check ){
							// $SW0へ画面番号書き込み
							sbswDataMemory[1]->setReadData(0, &data, 1, sbswConfig[0]->getNTCompatible() );
							res = true;
						}
					}
					if( i == 1 ){
						/// $SBへ各項目を書き込み
						for(int j = 0; j < NT_TABLE_NUM; j++){
							nDataWork = 0;
							if((data & BIT((unsigned short)NT_CompatibleTable[sbswConfig[0]->getNTCompatible()][j].nBit)) != 0){
								nDataWork = 1;
							}
							((SBDataMemory *)sbswDataMemory[0])->setReadDataBit(NT_CompatibleTable[sbswConfig[0]->getNTCompatible()][j].nNo, nDataWork);
							res = true;
						}
					}
				}
				///todo1. 2006.09.16 ウインドウ制御エリアの処理（$SW1～$SW9）
				if( i == 2 && sbswConfig[0]->GetWindowControlArea() > 0){
					if( bSWCheck ){
						nOffset = 0;
						const BYTE* sbswAreaData = sbswConfig[2]->getChannelData();

						for( int k = 0; k <= 9; k++ ){
							int place = cmdData->search( &sbswAreaData[k*CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE], CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE );
							if( -1 == place ){
								continue;
							}
							if( place >= bufSize ){
								continue;
							}

							WORD data = getWORD_BYTE_LHToValue( &buf[place*READDATA_OFFSET] );
							sbswDataMemory[1]->setReadData( 1 + k, &data, 1, sbswConfig[0]->getNTCompatible() ); ///<+1は$SW1に対応
						}
					}
				}
			}
		}
		///通常処理（NT互換以外の処理）
	}else{
		for( int i = 0; i < 2; i++ ){
			if(!sbswConfig[i]->isInit()){
				continue;
			}
			if( _host == sbswConfig[i]->getHostNo() ){
				const BYTE* sbswAreaData = sbswConfig[i]->getChannelData();
				const SHORT *extFlg = sbswConfig[i]->getExtFlag();
				for( unsigned short j = 0; j < sbswConfig[i]->getAreaLen(); j++ ){
					if( (extFlg[j] & 0xFFFF) == 0 ){
						continue;
					}
					
					int place = cmdData->search(&sbswAreaData[j*CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE], CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE);
					CIPPORT_DEBUG_DUMP( (char*)&sbswAreaData[j*CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE], CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE );
					CIP_DEBUG_PRINT("place=%d\n", place );
					if( -1 == place ){
						continue;
					}
					if( (place*READDATA_OFFSET) >= bufSize ){
						continue;
					}
					WORD data = getWORD_BYTE_LHToValue(&buf[place*READDATA_OFFSET]);
					sbswDataMemory[i]->setReadData(j, &data, 1);
					res = true;
				}
			}
		}
	}

	// todo 2. モニタ値を取得した最初にはRUN側にPLCの値を通知する
	if( res && !bMonitorInitial ){
		sbswConfig[0]->setInitialFlag( FALSE );
		bMonitorInitial = true;
	}
	// 2006.09.23	[NSV660B]
	if(sbswConfig[0]->getInitialFlag() == FALSE){
		for(int k = 0;k < 2; k++){
			sbswDataMemory[k]->setControlData();
			sbswConfig[k]->setInitialFlag(TRUE);
			mem.setSBSWInitialFlg( true );
		}
	}

	CIP_DEBUG_PRINT("CCIPGetVariableMultipleByAccessKeyResponse::setSBSWData2 bufSize(%d)\n", bufSize );
	return res;
}
/**
	@brief ビット値を共有メモリに複合セット
	ビット書き込み成功時に書き込み値を共有メモリにセットする処理
	@param cmd 送信したCIPコマンド
	@param num CIPコマンドの要素数
	@param data セットするデータ(チャネル値)
	@return true/false
*/
bool CCIPGetVariableMultipleByAccessKeyResponse::set( BYTE cmd[], int num, const short data[])
{
	CIP_DEBUG_PRINT("CCIPGetVariableMultipleByAccessKeyResponse::set-bit\n");
	if (NULL == cmd || NULL == data || 0 >= num) return false;
	
	unsigned short *bit = (unsigned short *)calloc(num, sizeof(unsigned short));
	unsigned short *bind_bit = (unsigned short *)calloc(num, sizeof(unsigned short));
	if (NULL == bit) return false;
	
	for (int i = 0; i < num; i++){
		bit[i] = (unsigned short)(cmd[ ( CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE  * i ) + NJ_BIT_PLACE] & 0x0F);
		//ビット書き込みの場合はここでアドレス情報を最適化している
		//最適化1 ビット情報のクリア、サーチ処理ではビット情報をチャネル単位に丸めて扱う
		if( !IsBOOLType(cmd[CIP_ACCESSKEY_SIZE]) ){//CJ互換エリアのビット読出しの場合
			cmd[ ( CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE * i ) + NJ_BIT_PLACE ] &= 0xF0;
		}
	}
	int len = CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE * num;
	CBinBuff binbuf(len);

	binbuf.append(cmd, CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE);
	
	int divcnt=0;
	bind_bit[0] |= BIT((WORD)( bit[0] ));
	CIP_DEBUG_PRINT("divcnt=%d bind_bit=%d\n", divcnt,bind_bit[divcnt] );
	
	//連続ビット書込み対応
	for (int i = 1; i < num; i++){
		if( 0 != memcmp(&(cmd[CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE  * (i-1) ] )
				,&(cmd[CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE * i ] )
				,CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE )){
			divcnt++;
			bind_bit[divcnt] |= BIT((WORD)(bit[i] ));
			
			//最適化2 サーチ処理において、同じキーがあるとplaceの値が一意にならないためダブリをなくして格納する
			binbuf.append(&cmd[CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE * i], CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE);
		}
		else {
			bind_bit[divcnt] |= BIT((WORD)(bit[i] ));
		}
		CIP_DEBUG_PRINT("divcnt=%d bind_bit=%d\n", divcnt,bind_bit[divcnt] );
	}

	const BYTE* baseCmdData = chnlData->getBuffer();
	bool check = true;
	for (int i = 0; i < type.getDataNum(); i++){
		int place = binbuf.search(&baseCmdData[i*CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE], CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE);
		CIPPORT_DEBUG_DUMP( (char*)&baseCmdData[i*CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE], CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE );
		CIP_DEBUG_PRINT("place=%d\n", place );
		if( -1 != place ) {
			WORD bitdata = getWORD_BYTE_LHToValue((BYTE*)&data[place]);
			if (0 != type.getBitPlace(i)){
				if ( (bind_bit[place] & type.getBitPlace(i)) == type.getBitPlace(i)){
					bitdata = ((bitdata & type.getBitPlace(i)) == 0) ? 0 : 1;
					CIP_DEBUG_PRINT("type.getId(i)=%d data[place] =%x type.getBitPlace(i) =%d bitdata=%d bind_bit[place]=%X\n", type.getId(i),data[place],type.getBitPlace(i),bitdata,bind_bit[place]);
					CIP_DEBUG_PRINT("set- bind_bit[place] & type.getBitPlace(i) = %d\n",bind_bit[place] & type.getBitPlace(i) );
					check = setNext(type.getId(i), bitdata);
				}
			} else {
				CIP_DEBUG_PRINT("set2- bind_bit[place] = %d bitdata = %d\n",bind_bit[place], bitdata);
				check = setChannelRMW(type.getId(i), bind_bit[place], bitdata);
			}
			if (check == false) break;
		}
	}
	free(bit);
	free(bind_bit);
	return true;
}
