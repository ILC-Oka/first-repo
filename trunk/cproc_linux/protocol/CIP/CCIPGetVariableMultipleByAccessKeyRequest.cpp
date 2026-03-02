/** @file
	@brief プロトコルレイヤ・GetVariableMultipleByAccessKeyRequest送信要求コマンドクラス・実装部
*/

#include "ccipcommon.h"
#include "CCIPGetVariableMultipleByAccessKeyRequest.h"
#include "CCIPGetVariableMultipleByAccessKeyResponse.h"
#include "CIPObject.h"
#include "CIPCommonFunction.h"

/** 
	@brief コンストラクタ
*/
CCIPGetVariableMultipleByAccessKeyRequest::CCIPGetVariableMultipleByAccessKeyRequest()
	: CCIPRequest(CIP_ADDRESS_OFFSET), size(RECEIVE_BUF_SIZE)
{
}

/** 
	@brief コンストラクタ
	@param _port [in] ポートオブジェクト
*/
CCIPGetVariableMultipleByAccessKeyRequest::CCIPGetVariableMultipleByAccessKeyRequest(CNSPort *_port)
	: CCIPRequest(CIP_ADDRESS_OFFSET, _port), size(RECEIVE_BUF_SIZE)
{
}


//アドレス情報のパックができるか判断する
bool canAddressPack(unsigned long gap, const BYTE* reqPtr,int resBufsize){
	if(0 == memcmp(reqPtr, reqPtr + CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE, CIP_ACCESSKEY_DATATYPE_SIZE)//アクセスキーと型情報が同じ
			&& ( IsContinuousAddress(gap, reqPtr) )//連続アドレスの場合
			&& ( resBufsize > (CIPRESPONSE_DATASIZE + CIPRESPONSE_DATABYTESIZE) )){//レスポンスバッファに余裕がある
				return true;
	}			
	return false;
}

//同じレスポンスデータ内にアドレス情報のパックができるか判断する
bool canSameResponsePack(unsigned long gap, const BYTE* reqPtr){
	if(0 == memcmp(reqPtr, reqPtr + CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE, CIP_ACCESSKEY_DATATYPE_SIZE)//アクセスキーと型情報が同じ
			&& ( IsContinuousAddress(gap, reqPtr) )//連続アドレスの場合
			&& ( 0 == getOffsetGap(reqPtr) )//オフセット情報のギャップが同じワード内
			){
				return true;
	}			
	return false;
}

/** 
	@brief コマンドクリア
*/
void CCIPGetVariableMultipleByAccessKeyRequest::clear()
{
	CIP_DEBUG_PRINT( "CCIPGetVariableMultipleByAccessKeyRequest::clear\n" );
	//コマンドデータをクリアする
	nowFinsCmdData.clear();
	reserveFinsCmdData.clear();
	nowCIPCmdDataType.clear();
	reserveCIPCmdDataType.clear();
	reserveCIPBOOLChk.clear();
	reserveCmdDataPos.clear();
	reserveCmdDataPosPack.clear();
	CCIPRequest::clear();
}

/**
	@brief 1コマンド作成
	@param reqBuf [in] データ
	@param reqLen [in] データ長
	@return true/false
*/
bool CCIPGetVariableMultipleByAccessKeyRequest::makeCmd( int nFrameSize, const BYTE* reqBuf, int reqLen )
{
	if( reqBuf == NULL || reqLen <= 0 || nFrameSize <=0 ){
		return true;
	}

	int		reqCntTotal = 0;//RUNから振ってきたアドレス情報すべての個数をカウント
	int		reqCntPack = 0;//パックしたアドレス情報の個数をカウント、Word単位で連続しているアドレスのパック後
	int		reqCntWord = 0;//Word単位でパックしたアドレス情報の個数をカウント、Bool単位で連続しているアドレスのパック後
	BYTE	tagDataRevision[TAGREVISION_SIZE] = {0};
	BYTE	ServiceRevision[SERVICEREVISION_SIZE] = {0};
	BYTE	NumberofVariables[NUMBER_OF_VARIABLES_SIZE] = {0};
	BYTE	Offset[OFFSET_SIZE] = {0};
	BYTE	Bit_to_be_read[BIT_TO_BE_READ_SIZE] = {0};
	BYTE*	reqPtr = (BYTE*)reqBuf;
	BYTE*	reserve_reqPtr = reqPtr;
	int		bNumberofVariables = 0;//アクセスキーの登録数
	int		resBufsize = 0;//レスポンスメッセージのフレームサイズ
	int		cnt = 0;// 送信コマンドのフレーム数カウント
	unsigned long nBit_to_be_read = 0,nOffset = 0;
	bool	AddressPackResetF = true;//連続アドレスパック処理 初期化フラグ
	BYTE	BoolResponseAdjustF = false;//BOOL型のレスポンスデータの補正コード
	bool	canAddressPackF = false;//アドレスパック実行可否フラグ
	bool	BoolResponsePackF = false;//同一レスポンスへのアドレスパック実行可否フラグ
	
	// nFrameSize：1994バイト - パス情報 - ヘッダ情報 - タグレビジョン情報 - リザーブ - 変数の数情報
	int frameNum = nFrameSize / ( CIP_ACCESSKEY_SIZE + OFFSET_SIZE + BIT_TO_BE_READ_SIZE );
	
	//１コマンドに含むアクセスキーの個数を制限する
	int accessKeyNum = frameNum;
	if(frameNum > MAX_NUMBER_OF_ACCESSKEYS){
		accessKeyNum = MAX_NUMBER_OF_ACCESSKEYS;
	}
	CIP_DEBUG_PRINT("frameNum %d accessKeyNum %d\n", frameNum,accessKeyNum );

	//送信コマンド格納バッファ初期化
	reserveFinsCmdData.clear();
	reserveCmdDataPos.clear();
	reserveCmdDataPosPack.clear();
	reserveCIPCmdDataType.clear();
	reserveCIPBOOLChk.clear();
	
	CIP_DEBUG_PRINT("CCIPGetVariableMultipleByAccessKeyRequest::makeCmd\n");
	CIPPORT_DEBUG_DUMP( (char*)reqBuf, reqLen );

	//要求されたアドレス分のGetVariableMultipleByAccessKeyコマンドを生成する(1個で足らなければ複数個)
	reserveCmdDataPos.append( (WORD)0 );
	reserveCmdDataPosPack.append( (WORD)0 );

	//TagRevisionIDの取得
	GetTagRevisionID( getHostInfo().getHostNo(), tagDataRevision );

	add( GETVARIABLEMULTIPLEBYACCESSKEY_HEAD, sizeof(GETVARIABLEMULTIPLEBYACCESSKEY_HEAD) );
	set( tagDataRevision, sizeof(tagDataRevision) );
	set( ServiceRevision, sizeof(ServiceRevision) );
	
	//読み出す変数の数をセットする
	CIP_DEBUG_PRINT("CCIPGetVariableMultipleByAccessKeyRequest::all_NumberofVariables(%d)\n",reqLen / CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE);
	bNumberofVariables = 1;
	getWORD_ValueToBYTE_LH(bNumberofVariables,NumberofVariables);
	set( NumberofVariables, sizeof(NumberofVariables) );

	resBufsize = getFrameSize() - VALUEOFFSET_CIPRESPONSE;
	CIP_DEBUG_PRINT("CCIPGet-AccessKeyRequest:: resBufsize1(%d)\n",resBufsize);
	
	while( reqCntTotal < reqLen ){
		//アクセスキーの登録数上限か、レスポンスメッセージのフレームサイズをオーバーした場合コマンドを分割する
		//BOOL型で同一レスポンスにパック可能なフラグが立っている場合はコマンド分割を後で実施する
		CIP_DEBUG_PRINT("cnt(%d) BoolResponsePackF(%d) reqCntTotal(%d)\n",cnt,BoolResponsePackF,reqCntTotal);
		if( (cnt >= accessKeyNum) || ((resBufsize < (CIPRESPONSE_DATASIZE + CIPRESPONSE_DATABYTESIZE)) && !BoolResponsePackF )){
			CIP_DEBUG_PRINT("CCIPGet-AccessKeyRequest:: cmddiv accessKeyNum(%d) resBufsize(%d)\n",accessKeyNum,resBufsize);
			//コマンド単位に分割する時の元のアドレス要求の先頭位置を記録する
			CIP_DEBUG_PRINT("CCIPGet-AccessKeyRequest:: reqCntWord(%d)\n",reqCntWord);
			reserveCmdDataPos.append( (WORD)(reqCntWord/CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE) );
			reserveCmdDataPosPack.append( (WORD)(reqCntPack/CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE) );
			add( GETVARIABLEMULTIPLEBYACCESSKEY_HEAD, sizeof(GETVARIABLEMULTIPLEBYACCESSKEY_HEAD));
			set( tagDataRevision, sizeof(tagDataRevision) );
			set( ServiceRevision, sizeof(ServiceRevision) );
			bNumberofVariables = 1;
			getWORD_ValueToBYTE_LH(bNumberofVariables,NumberofVariables);
			set( NumberofVariables, sizeof(NumberofVariables) );
			cnt = 0;
			resBufsize = getFrameSize() - VALUEOFFSET_CIPRESPONSE;
			AddressPackResetF = true;
		}
		
		if(true == AddressPackResetF){
			CIP_DEBUG_PRINT("CCIPGet-AccessKeyRequest:: AddressPackResetF\n");
			reserve_reqPtr = reqPtr;//パック開始時のアドレス情報を保存
			AddressPackResetF = false;
			BoolResponseAdjustF = false;
			BYTE searchKey[CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE];
			memcpy( searchKey, reserve_reqPtr, CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE);
			
			if ( IsBYTEType( reserve_reqPtr[CIP_ACCESSKEY_SIZE] ) ){
				nBit_to_be_read = 8;//1Byte
			}else if ( IsBOOLType( reserve_reqPtr[CIP_ACCESSKEY_SIZE] )){
				nBit_to_be_read = 1;//1Bit
				if ( (reserve_reqPtr[NJ_BIT_PLACE] & 0x0F) >= 8 ){//ビット情報のみをマスクして取り出す
					BoolResponseAdjustF = true;//読出しビット位置が8ビット目以上ならレスポンスデータを補正
				}
				searchKey[NJ_BIT_PLACE] = searchKey[NJ_BIT_PLACE] & 0xF0;//ビット情報をクリア
			}else{
				nBit_to_be_read = 16;//1Word
			}
			reserveCIPCmdDataType.append( reserve_reqPtr + CIP_ACCESSKEY_SIZE, 1 );	// 変数の型情報をレスポンスデータ解析で使用する
			
			reserveFinsCmdData.append( searchKey, CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE );
			CIPPORT_DEBUG_DUMP( (char*)searchKey, CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE );
			reserveCIPBOOLChk.append( &BoolResponseAdjustF, 1 );	// BOOL型のレスポンスデータを補正するかどうかのフラグ、レスポンスデータ解析で使用する
			reqCntWord += CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE;
			reqCntPack += CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE;
		}
		unsigned long gap= 0xFFFFFFFF;	//初期値として、パックが実行されない値をセット
		BoolResponsePackF = false;
		canAddressPackF = false;
		if( (reqLen - reqCntTotal) == CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE){
			//最後のアドレス情報なのでギャップ計算、パック処理判定は不要
		}else{
			CIP_DEBUG_DUMP( (char*)reqPtr, CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE );
			CIP_DEBUG_DUMP( (char*)reqPtr + CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE, CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE );
			//連続アドレスのパック処理
			gap = getDWORDGap(reqPtr + CIP_ACCESSKEY_DATATYPE_SIZE, reqPtr + CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE + CIP_ACCESSKEY_DATATYPE_SIZE);
			canAddressPackF = canAddressPack(gap, reqPtr, resBufsize);
		
			if ( IsBOOLType( reqPtr[CIP_ACCESSKEY_SIZE] ) ){
				//次のアドレスが同じレスポンスデータ内にパックできるか調べる
				BoolResponsePackF = canSameResponsePack(gap, reqPtr);
			}
		}
		CIP_DEBUG_PRINT("CCIPGet-AccessKeyRequest:: gap(%d) resBufsize(%d)\n",gap,resBufsize);
		CIP_DEBUG_PRINT("CCIPGet-AccessKeyRequest:: canAddressPackF(%d) BoolResponsePackF(%d)\n",canAddressPackF,BoolResponsePackF);
		if( canAddressPackF || BoolResponsePackF ){
			CIP_DEBUG_PRINT("CCIPGet-AccessKeyRequest:: pack\n");
			nBit_to_be_read += gap;
				
			//レスポンスメッセージのサイズ計算
			if ( IsBYTEType( reqPtr[CIP_ACCESSKEY_SIZE] ) && ((nBit_to_be_read & 0x0F) == 0) ){
				//SINT/USINT/BYTE型配列の読出しサイズが偶数バイトの時はレスポンスサイズの変更しない
			}else if ( IsBOOLType( reqPtr[CIP_ACCESSKEY_SIZE] ) && (0 == getOffsetGap(reqPtr)) ){
				//BOOL型配列の読出しがワード単位を超えない時はレスポンスサイズの変更しない
			}else{
				resBufsize -= CIPRESPONSE_DATASIZE;
			}
			
			//レスポンスデータ位置検索用アドレスデータの格納
			if ( IsBOOLType( reqPtr[CIP_ACCESSKEY_SIZE] )){
				if( 1 == getOffsetGap(reqPtr)){//チャネル単位の差を求め、ワード単位を超えたら新しいアドレスを格納する
					CIP_DEBUG_PRINT("CCIPGet-AccessKeyRequest::IsBOOLType w1(%x) w2(%x)\n",reqPtr[CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE-1] & 0xF0,reqPtr[(CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE * 2) - 1] & 0xF0);
					BYTE searchKey[CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE];
					memcpy( searchKey, reqPtr + CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE, CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE);
					searchKey[NJ_BIT_PLACE] = searchKey[NJ_BIT_PLACE] & 0xF0;//ビット情報をクリア
					reserveFinsCmdData.append( searchKey, CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE );
					reqCntWord += CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE;
				}
			}else{
				reserveFinsCmdData.append( reqPtr + CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE, CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE );
				reqCntWord += CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE;
			}
			reqPtr += CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE;
			reqCntTotal += CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE;;
			continue;
		}else{
			CIP_DEBUG_PRINT("CCIPGet-AccessKeyRequest:: not-pack\n");
			//読み込みデータの個数を変更
			BYTE bNum[NUMBER_OF_VARIABLES_SIZE];
			getWORD_ValueToBYTE_LH( bNumberofVariables, bNum );
			CCIPRequest::replaceBuf( GETVARIABLEMUL_NUM_OFFSET, bNum, sizeof(bNum) );
			
			CIPPORT_DEBUG_DUMP( (char*)reqPtr, CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE );
			set( reqPtr, CIP_ACCESSKEY_SIZE );//アクセスキーのセット
			
			nOffset = getDWORD_BYTE_HLToValue(reserve_reqPtr + CIP_ACCESSKEY_DATATYPE_SIZE);
			getDWORD_ValueToBYTE_LH(nOffset,Offset);
			set( Offset, sizeof(Offset) );//オフセットのセット
			
			getDWORD_ValueToBYTE_LH(nBit_to_be_read,Bit_to_be_read);
			set( Bit_to_be_read, sizeof(Bit_to_be_read) );//読出しビット数のセット
			
			reqPtr += CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE;
			reqCntTotal += CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE;
			bNumberofVariables++;
			cnt++;									//送信フレーム内アクセスキー数カウント
			resBufsize -= (CIPRESPONSE_DATABYTESIZE + CIPRESPONSE_DATASIZE);//レスポンスメッセージサイズカウント
			AddressPackResetF = true;
		}
	}
	CIP_DEBUG_PRINT("CCIPGet-AccessKeyRequest:: resBufsize2(%d) reqCntWord(%d) reqCntTotal(%d)\n",resBufsize,reqCntWord,reqCntTotal);
	reserveCmdDataPos.append( (WORD)(reqCntWord/CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE) );
	reserveCmdDataPosPack.append( (WORD)(reqCntPack/CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE) );
	return true;
}

/**	
	@brief 優先処理対象アドレスとそれ以外のアドレスのセット	
	@param priorInf [in] 優先処理対象登録アドレス群
	@param nomalInf [in] 優先処理対象以外のアドレス群
	@param dwordInf [in] 
	@return 成功／失敗
*/
bool CCIPGetVariableMultipleByAccessKeyRequest::setOptimizedData(CBinBuff* priorInf, CBinBuff* nomalInf, CBinBuff* dwordInf)
{
	//優先処理には対応していない！
	if( priorInf != NULL ) return false;
	if( nomalInf == NULL ) return false;
	if( getFrameSize() <= 0 ) return false;

	// パス情報例 (tcp:2\192.168.125.1\backplane\0)
	// frameSize：1994バイト - パス情報 - ヘッダ情報 - タグレビジョン情報 - サービスレビジョン情報 - 変数の数情報
	int frameSize = getCIPFrameDataAreaSize() - sizeof(GETVARIABLEMULTIPLEBYACCESSKEY_HEAD) - TAGREVISION_SIZE
					- SERVICEREVISION_SIZE - NUMBER_OF_VARIABLES_SIZE;
	return makeCmd( frameSize, nomalInf->getBuffer(), nomalInf->getLen() );
}

/** 
	@brief コマンド送受信とレスポンスデータを渡す処理
	@param なし
	@return true/false
*/
bool CCIPGetVariableMultipleByAccessKeyRequest::call()
{
	BYTE	recvBuf[RECEIVE_BUF_SIZE]; ///< レスポンスバッファ
	int		recvSize;

	CIP_DEBUG_PRINT("CCIPGetVariableMultipleByAccessKeyRequest::call\n");
	memset(static_cast<void*>(recvBuf), 0, sizeof(recvBuf));
	BYTE address[CIP_ACCESSKEY_SIZE] = {0};
	if(false != call(recvBuf, size, &recvSize, address )){
		//新たに送信コマンドを以下のコンストラクタの引数にセットする
		CCIPGetVariableMultipleByAccessKeyResponse	responseObj(type, getProcessID(), getCommandID(), &channelData, &nowFinsCmdData, &nowCIPCmdDataType, &nowSendCIPCmd, &nowCIPBOOLChk);
		return	CCIPRequest::setRespData(&responseObj, recvBuf, recvSize );
	}
	return false;
}

/**
	@brief Complex Block String N Read コマンド送受信実行
	@param recvBuf [out] コマンド応答受信用バッファ
	@param recvBufSize [in] 最大受信サイズ
	@param recvSize   [out] 実データサイズ
	@retval true 送受信をした
	@retval false 送受信中断
*/
bool CCIPGetVariableMultipleByAccessKeyRequest::call(BYTE *recvBuf, size_t recvBufSize, int *recvSize,  BYTE* addrInf )
{
	if (canRun() == false){
		recvSize = 0;
		return false;
	}

	int				size = 0;
	const BYTE*		buf = getNext(&size);//送信コマンドデータ列
	if(( size <= 0 ) && ( getCmdCount() > 0 )){
		buf = getBegin(&size);
	}
	
	//送信コマンドのデータ部分を取得(ヘッダは除く)
	WORD	start_pos = 0;//レスポンスデータ位置検索用アドレスデータ単位
	WORD	end_pos = 0;
	WORD	start_pos_pack = 0;//パックしたアドレスデータ単位
	WORD	end_pos_pack = 0;
	int		nCmdNo = getCmdNo();

	const BYTE*		baseCmdData = reserveFinsCmdData.getBuffer();
	const BYTE*		lenBuf = reserveCmdDataPos.getBuffer() + (nCmdNo * sizeof(WORD));
	const BYTE*		lenBufPack = reserveCmdDataPosPack.getBuffer() + (nCmdNo * sizeof(WORD));
	const BYTE*		baseCIPCmdDataType = reserveCIPCmdDataType.getBuffer();
	const BYTE*		baseCIPBOOLChk = reserveCIPBOOLChk.getBuffer();
	if( baseCmdData == NULL || lenBuf == NULL || lenBufPack == NULL ){
		recvSize = 0;
		return false;
	}
	if( addrInf != NULL ){
		///コマンド文字列のアドレス情報を取得する
		memcpy(addrInf, baseCmdData, CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE);
		CIPPORT_DEBUG_DUMP( (char*)addrInf, CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE );
	}

	memcpy( &start_pos, lenBuf, sizeof(WORD) );
	memcpy( &end_pos, lenBuf+sizeof(WORD), sizeof(WORD) );
	CIP_DEBUG_PRINT("CCIPGetVariableMultipleByAccessKeyRequest:call start(%d), end(%d)\n", start_pos, end_pos );
	WORD nsize = (end_pos - start_pos);
	
	memcpy( &start_pos_pack, lenBufPack, sizeof(WORD) );
	memcpy( &end_pos_pack, lenBufPack+sizeof(WORD), sizeof(WORD) );
	WORD nsize_pack = (end_pos_pack - start_pos_pack);

	CIP_DEBUG_PRINT("CCIPGetVariableMultipleByAccessKeyRequest:call start(%d), end(%d), nsize(%d) getCmdNo(%d)\n", start_pos, end_pos, nsize, nCmdNo );
	CIP_DEBUG_PRINT("CCIPGetVariableMultipleByAccessKeyRequest:call start2(%d), end2(%d), nsize2(%d) getCmdNo(%d)\n", start_pos_pack, end_pos_pack, nsize_pack, nCmdNo );
	
	//レスポンスデータ位置検索用アドレスデータ
	nowFinsCmdData.clear();
	CIP_DEBUG_DUMP( (char*)(baseCmdData + start_pos), (nsize * CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE) );
	nowFinsCmdData.append( (baseCmdData + (start_pos * CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE)), (nsize * CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE) );
	
	//レスポンスデータ補正用、変数の型情報
	nowCIPCmdDataType.clear();
	CIPPORT_DEBUG_DUMP( (char*)(baseCIPCmdDataType + start_pos_pack), nsize_pack );
	nowCIPCmdDataType.append( (baseCIPCmdDataType + start_pos_pack), nsize_pack );
	
	//BOOL型レスポンスデータ補正要否データ
	nowCIPBOOLChk.clear();
	CIPPORT_DEBUG_DUMP( (char*)(baseCIPBOOLChk + start_pos_pack), nsize_pack );
	nowCIPBOOLChk.append( (baseCIPBOOLChk + start_pos_pack), nsize_pack );
	
	nowSendCIPCmd.clear();
	nowSendCIPCmd.append( buf, size);//送信コマンドデータ列を格納
	CIPPORT_DEBUG_DUMP( (char*)buf, size );

	if ( size > 0){
		*recvSize = sendCommandBuf(buf, size, recvBuf, recvBufSize);
		return (*recvSize > 0) && (getComMode() != protocolstate::TRASH) && (getComMode() != protocolstate::STOP);
	}

	return false;
}
