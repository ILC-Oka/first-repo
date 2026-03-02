/** @file
	@brief プロトコルレイヤ・0111送信要求コマンドクラス・実装部
*/
#include "CprocCommonInclude.h"

#include "CFins0111_0101Request.h"
#include "CFins0104Response.h"
#include "CFins0101Response.h"

static const BYTE HEAD[] = {0x01, 0x11};
static const BYTE COMMAND[] = {0x01, 0x10};
static const BYTE HEAD0101[] = {0x01,0x01};

/** 
	@brief コンストラクタ
*/
CFins0111_0101Request::CFins0111_0101Request()
	: CFinsRequest(ADDRESS_OFFSET),sendFlg(false)
{
}

/** 
	@brief コンストラクタ
	@param _port [in] ポートオブジェクト
*/
CFins0111_0101Request::CFins0111_0101Request(CNSPort *_port)
	: CFinsRequest(ADDRESS_OFFSET, _port),sendFlg(false)
{
}
/** 
	@brief コマンドクリア
	@param なし
*/
void CFins0111_0101Request::clear()
{
	sendFlg = false;
	//コマンドデータをクリアする
	CFinsRequest::clear();
}

/**	
	@brief 優先処理対象アドレスとそれ以外のアドレスのセット	
	@param priorInf [in] 優先処理対象登録アドレス群(NULLの場合は優先処理ナシ)
	@param nomalInf [in] 優先処理対象以外のアドレス群
	@param dwordInf [in] 
	@return 成功／失敗
*/
bool CFins0111_0101Request::setOptimizedData(CBinBuff* priorInf, CBinBuff* otherData, CBinBuff* dwordInf)
{
	if( otherData == NULL ) return false;
	if( getFrameSize() <= 0 ) return false;
	
	int priorDataLen = (priorInf == NULL) ? 0 : priorInf->getLen();
	int dWordDataLen = (dwordInf == NULL) ? 0 : dwordInf->getLen() * 2;
	int len = priorDataLen + otherData->getLen() + dWordDataLen;
	CBinBuff cmd0111Data;
	int maxLen = getFrameSize() * ADDRESS_OFFSET;
	//QQ+0101対応
	//FrameSizeより小さい時は0111で一括送信
	if(maxLen >= len ){
		if( priorDataLen > 0 ){
			cmd0111Data.append(priorInf->getBuffer(), priorInf->getLen());
		}
		if( dWordDataLen > 0 ){
			cmd0111Data.append(dwordInf->getBuffer(), dwordInf->getLen());
		}
		cmd0111Data.append(otherData->getBuffer(), otherData->getLen());
		return make0111Cmd(&cmd0111Data);
	}else{
		//優先対象データがあるとき
		if( priorDataLen > 0 ){
			if( priorInf->getLen() > maxLen ){
				///優先対象データ数がフレームサイズより大きくなった場合はデータの後半は０１０１にまわす
				const BYTE* bufP = priorInf->getBuffer();
				cmd0111Data.append(bufP, maxLen);
				otherData->append(&bufP[maxLen], priorInf->getLen() - maxLen);
				otherData->sort(ADDRESS_OFFSET);
			}else{
				cmd0111Data.append(priorInf->getBuffer(), priorInf->getLen());
			}
		}
		//0101コマンド用にバッファを解析
		CBinBuff cmdInfo;
		int cmdCnt = getDataInfoFor0101Cmd(&cmdInfo, otherData);
		if( cmdCnt < 0 ) return false;
		//0111用コマンドバッファ作成
		makeCmd((Cmd0101Info*)cmdInfo.getBuffer(), cmdCnt, &cmd0111Data, 1);
		//2ワードデータがあるときは0101用にして、入りそうなら0111に詰める
		if( dwordInf != NULL ){
			CBinBuff cmdInfo2;
			int cmdCnt2 = getDataInfoFor0101Cmd(&cmdInfo2, dwordInf);
			if( cmdCnt2 < 0 ) return false;
			makeCmd((Cmd0101Info*)cmdInfo2.getBuffer(), cmdCnt2, &cmd0111Data, 2);
		}
		//0111コマンド作成
		///@todo この作り方で行くと0101が先に作られる(投入される)けど問題ないか？？(QQ+0101)
		make0111Cmd(&cmd0111Data);
	}
	return true;
}

/**
	@brief コマンド送信実行
	@param sendCommand [in] 送信コマンド
	@param sendSize [in] 送信サイズ
	@param recBuf [out] コマンド応答受信用バッファ
	@param recBufSize [in] 最大受信サイズ
	@param recSize   [out] 実データサイズ
	@return 成功／失敗
*/
bool CFins0111_0101Request::commandSend(
							const BYTE* sendCommand, 
							int sendSize, BYTE *recBuf, 
							size_t recBufSize, 
							int *recSize)
{
	if( sendCommand == NULL || recBuf == NULL || sendSize <= 0 ) return false;
	*recSize = CFinsRequest::sendCommandBuf(sendCommand, sendSize, recBuf, recBufSize);
	return (*recSize > 0) && (getComMode() != protocolstate::TRASH) && (getComMode() != protocolstate::STOP);
}


/** 
	@brief 0111コマンド送受信と応答の解析+0110コマンド送信
	@param command  [in] 送信コマンド
	@param cmdSize  [in] 送信コマンド長
	@return true/false
*/
bool CFins0111_0101Request::send0111Command(const BYTE* command, int cmdSize)
{
	if( command == NULL || cmdSize <= 0 ) return false;
	BYTE recvBuf[RECEIVE_BUF_SIZE];  ///< コマンドバッファ
	memset(static_cast<void*>(recvBuf), 0, sizeof(recvBuf));
	int recSize;
	CFinsResponse  resObj(getProcessID(), getCommandID());
	//0111コマンド送信未送信
	if(true != sendFlg){
		if( false == commandSend(command, cmdSize, recvBuf, RECEIVE_BUF_SIZE,&recSize)) return false;
		if (false == CFinsRequest::setRespData(&resObj, recvBuf, recSize)){
			sendFlg = false;
			return false;
		}
		sendFlg = true;
	}
	///0110コマンド発行
	memset(static_cast<void*>(recvBuf), 0, sizeof(recvBuf));
	if( false == commandSend(COMMAND, 2,recvBuf, RECEIVE_BUF_SIZE,&recSize)) return false;

	//QQ未登録エラーチェック
	if(false == resObj.checkQQEntry(recvBuf, recSize)){
		//再登録要求
		sendFlg = false;
		//共有メモリへのセットは行えない
		return true;
	}

	//送信コマンドのデータ部分を取得(ヘッダは除く)
	CBinBuff  nowCmdData(cmdSize); ///< 送信したチャネルデータ
	nowCmdData.append(&command[sizeof(HEAD)], cmdSize - sizeof(HEAD));

	//応答解析
	CFins0104Response memData(type, getProcessID(), getCommandID(), &channelData, &nowCmdData);
	if (false == CFinsRequest::setRespData(&memData, recvBuf, recSize)){
		//再登録要求
		sendFlg = false;
		return false;
	}

	return true;
}

/** 
	@brief 0101コマンド送受信と応答の解析+0110コマンド送信
	@param command  [in] 送信コマンド
	@param cmdSize  [in] 送信コマンド長
	@return true/false
*/
bool CFins0111_0101Request::send0101Command(const BYTE* command, int cmdSize)
{
	if( command == NULL || cmdSize <= 0 ) return false;
	BYTE recvBuf[RECEIVE_BUF_SIZE];  ///< コマンドバッファ
	memset(static_cast<void*>(recvBuf), 0, sizeof(recvBuf));
	int recSize;
	if( false == commandSend(command, cmdSize, recvBuf, RECEIVE_BUF_SIZE,&recSize)) return false;
	//送信コマンドのデータ部分を取得(ヘッダは除いて、要素数を考慮し読み出しアドレス一覧を作成)for optimize
	unsigned short cnt = BIN2SHORT((char *)&command[6]);
	CBinBuff  nowCmdData(cnt*ADDRESS_OFFSET); ///< 送信したチャネルデータ
	BYTE readAddress[4] = {0};
	memcpy( readAddress, &command[sizeof(HEAD0101)], ADDRESS_OFFSET );
	nowCmdData.append(readAddress, ADDRESS_OFFSET);
	for( int i = 1; i < cnt; i++ )
	{
		getNextAddress(readAddress, 1);
		nowCmdData.append(readAddress, ADDRESS_OFFSET);
	}
	CFins0101Response resObj(type, getProcessID(), getCommandID(), &channelData, &nowCmdData);
	/// @todo [NSV660] 0206通信異常時、QQ再登録
	bool ret = CFinsRequest::setRespData(&resObj, recvBuf, recSize);
	if (!ret){
		if (recvBuf[2] == 0x02 && recvBuf[3] == 0x06){
			sendFlg = false;
		}
	}
	return ret;

}

/** 
	@brief コマンド送受信とレスポンスデータを渡す処理
	@param なし
	@return true/false
*/
bool CFins0111_0101Request::call()
{
	if (canRun() == false){
		return false;
	}
	int size;
	const BYTE* commandBuf = getNext(&size);
	if(( size <= 0 ) && ( getCmdCount() > 0 )){
		commandBuf = getBegin(&size);
	}
	bool res = false;
	//コマンドが0111だった場合
	
	if(commandBuf[1] == 0x11){
		res = send0111Command(commandBuf, size);
	}else {
		res = send0101Command(commandBuf,size);
	}
	return res;
}


/**
 @brief 0101�R�}���h�쐬���\�[�g�p
	@param src [i/o] �\�[�X�f�[�^
	@param dst [i/o] �f�X�e�B�l�[�V�����f�[�^
	@retval 0: ������
	@retval 0: 1 src�̕����傫��
	@retval 0: -1 src�̕���������
*/
extern "C" int infoOptimize(const void *src, const void *dst)
{
	Cmd0101Info *srcStr = (Cmd0101Info*) src;
	Cmd0101Info *dstStr = (Cmd0101Info*) dst;
	//�ǂݏo�����j�^���͑����قǑ傫���I
	if( srcStr->chnlCnt > dstStr->chnlCnt ){
		return 1;
	}
	if( srcStr->chnlCnt == dstStr->chnlCnt ){
		//0101�R�}���h�ǂݏo���͏��Ȃ�������Ƃ���
		if( srcStr->cmdChnlCnt < dstStr->cmdChnlCnt ){
			return 1;
		}else if( srcStr->cmdChnlCnt == dstStr->cmdChnlCnt){
			//�����������ꍇ
			return 0;
		}
	}
	//������
	return -1;
}

/*
	@brief 0111コマンド作成
	@param cmd0111Data [in] 0111用のデータが入っているバッファ
	@return true/flase
*/
bool CFins0111_0101Request::make0111Cmd(CBinBuff* cmd0111Data)
{
	if( cmd0111Data == NULL ) return false;
	if( cmd0111Data->getLen() < 0 ) return true; //コマンド作る必要なし
	//データはソートされていないとbsearchが出来ない。
	if( false == cmd0111Data->sort(ADDRESS_OFFSET)) return false;
	if( getCmdCount() > 0 ){
		if( add(HEAD, sizeof(HEAD)) == false ) return false;
	}else{
		CFinsRequest::set(HEAD, sizeof(HEAD));
	}
	int l_len = 0;
	const BYTE* cmdBuf = cmd0111Data->getBuffer();
	while(l_len <cmd0111Data->getLen())
	{
		if( false == set(&cmdBuf[l_len]) ){
			//ここには来ないはず。。
		}
		l_len += ADDRESS_OFFSET;
	}
	return true;
}

/*
	@brief 複合コマンド生成(0111+0101)
	@param info[in] 0101向け解析情報(ソート済み)
	@param infoCnt[in] 情報数
	@param cmd0111Data [in] 0111用バッファ
	@param orderSize [in] チャネルカウントオーダー
	@return true/false
*/
bool CFins0111_0101Request::makeCmd(Cmd0101Info *info, int infoCnt, CBinBuff* cmd0111Data, int orderSize)
{
	if( info == NULL || infoCnt < 0 || cmd0111Data == NULL ) return false;
	//0111決定コマンド数
	unsigned short dataCnt = cmd0111Data->getLen()/ADDRESS_OFFSET;
	//0111コマンド作成用バッファ(ソートの必要があるので)
	for(int i = 0; i < infoCnt; i++ )
	{
		dataCnt += info[i].chnlCnt * orderSize;
		if( getFrameSize() >= dataCnt ){
			cmd0111Data->append(info[i].data, ADDRESS_OFFSET * info[i].chnlCnt);
			info[i].cmdChnlCnt = 0;
			info[i].chnlCnt = 0;
		}else{
			add(HEAD0101, sizeof(HEAD0101));
			set(info[i].data);
			BYTE chnlCnt[2];
			chnlCnt[0] =( info[i].cmdChnlCnt >> 8 ) & 0xFF;
			chnlCnt[1] = ( info[i].cmdChnlCnt ) &  0xFF;
			set((const BYTE*)chnlCnt, 2);
		}
	}
	return true;
}

/*
	@brief 複合コマンド用データ生成(通常アドレスを0101コマンドとして整形してみたデータを作成する)
	@param cmdInfoBuf 0101用情報格納用バッファ
	@param otherData 解析対象コマンドバッファ
	@return 0101に分割した場合のコマンド数
*/
int CFins0111_0101Request::getDataInfoFor0101Cmd(CBinBuff* cmdInfoBuf, CBinBuff* otherData)
{
	if( cmdInfoBuf == NULL || otherData == NULL ) return -1;
	const BYTE* dataBuf = otherData->getBuffer();
	int len = otherData->getLen();
	if( len < ADDRESS_OFFSET ) return 0;
	//それ以外のときは0111+0101で送信できるようにする
	int max0101FrameSize = getHostInfo().get0101FrameSize();
	
	//初期値をセット
	int l_len = ADDRESS_OFFSET;
	int cmdCnt = 1;
	Cmd0101Info cmdInfo;
	cmdInfo.cmdChnlCnt = 1;
	cmdInfo.chnlCnt = 1;
	cmdInfo.data = &dataBuf[0];
	//0101用コマンド情報作成
	while(l_len < len)
	{
		if( dataBuf[l_len - ADDRESS_OFFSET] == dataBuf[l_len] ){
			unsigned short gap = getGap( &dataBuf[l_len - ADDRESS_OFFSET], &dataBuf[l_len] );
			if( (cmdInfo.cmdChnlCnt + gap) <= max0101FrameSize ){
				cmdInfo.cmdChnlCnt += gap;
				cmdInfo.chnlCnt++;
				l_len += ADDRESS_OFFSET;
				continue;
			}
		}
		cmdInfoBuf->append((unsigned char*)&cmdInfo, sizeof(Cmd0101Info));
		memset(&cmdInfo, 0, sizeof(Cmd0101Info));
		cmdInfo.cmdChnlCnt = 1;
		cmdInfo.chnlCnt = 1;
		cmdInfo.data = &dataBuf[l_len];
		cmdCnt++;
		l_len += ADDRESS_OFFSET;
	}
	cmdInfoBuf->append((unsigned char*)&cmdInfo, sizeof(Cmd0101Info));
	//少ない順にソート
	qsort((void*)cmdInfoBuf->getBuffer(), cmdCnt, sizeof(Cmd0101Info), infoOptimize);
	return cmdCnt;
}

