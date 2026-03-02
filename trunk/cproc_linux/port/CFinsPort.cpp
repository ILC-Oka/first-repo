/** @file
	@brief Finsコマンドクラス・実装部
*/
#include "CprocCommonInclude.h"

#include "CNSCommon.h"
#include "CFinsPort.h"
#include "nsconst.h"
#include "sema.h"
#include "ConfigData.h"
#include "SBSWDataMemory.h"


// 2006.01.18	[NSV660]マルチベンダ(Siemens)対応

// [NSV670]シリアル起動改善対応
#include "CNSPortManager.h"
int timeout_serial;
using namespace nsconst;

/**
	@brief 機種読みｺﾏﾝﾄﾞ発行(通信異常0206が返されてきた場合の対処)
	@todo 2005.12.28 [NSV660] 0206対策
	@return NONE
	
*/
void  CFinsPort::sendResetCmd(PLCConfig& hostInf)
{
	BYTE  recvBuf[50];
	int   recSize;
	//リセットコマンドはSerialAとSerialBのみ
	//@todo　ホストIDで判別

	// 2006.02.08	[NSV660]マルチベンダ対応(Siemens)
	// シーメンスPLCに対してはリセットコマンドではなく、0501コマンドを投げる
	// 2006.02.06	[NSV660]Debug
	if(hostInf.getHostType() == configdata::SIEMENS_S7){
		// 2006.02.01	[NSV660]マルチベンダ対応(Siemens)
		const BYTE c0501Cmd[2] = {	0x05, 0x01	};
		recSize = send(c0501Cmd, sizeof(c0501Cmd));
		if (0 <= recSize){
			recSize = receive(recvBuf, 50);
		}

	}
//======================================
//[NSV3 Porting] Before the change, the conditional expression was true in the case 
//that the communication method was the Sysway, NTLink1:1, MITSUBISH, Memory-link and Thermo.
//After the change, it becomes true only if communication method is NTLink1: N.
//Planio - 644
//======================================	
#ifdef _LINUX
	else if( hostInf.getProtocol() == configdata::NTLK_1_N)
#else
	else if( hostInf.getProtocol() <= configdata::SMART_SEN &&
		hostInf.getProtocol() != configdata::FINS_ETHER_CLK)
#endif
	{
		const BYTE resetCmd[27] = {	0x32, 0x25,
					0x24, 0x27, 0x86, 0x40, 0x9B, 0x1A, 0x11, 0xD3,
					0x83, 0x1F, 0x00, 0x00, 0xF4, 0x90, 0x31, 0x26,
					0x00, 0x00, 0x00, 0x06, 0xC2, 0x03, 0x00, 0x00, 0xC5 };
		//コマンド送信
		recSize = send(resetCmd, sizeof(resetCmd));
		if (0 <= recSize){
			recSize = receive(recvBuf, 50);
		}
		//応答解析なども行わない
	}
	return;
}

/**
	@brief システムメニュー判定
	@todo V6.02暫定(にしたい)
	@return true/false
*/
inline bool checkSysMenu()
{
	SWDataMemory mem;
        BYTE data[2],temp;
	mem.get(0, data);
	ConfigData cfg;
	bool ret;
//===================================================================================
//	NSV3 Porting : swap added for screen number loading from $SW0 Planio 598
//===================================================================================
#ifdef _LINUX
	temp=data[0];
	data[0]=data[1];
	data[1]=temp;
#endif
	if (BIN2SHORT((char *)data) >= cfg.getSysMenuNo()){
		ret = true;
	} else {
		ret = false;
	}
	return ret;
}

/**
   @brief コンストラクタ
*/
CFinsPort::CFinsPort()
{
	memset(&portCtrl, 0, sizeof(pthread_mutex_t));
	pthread_mutex_init(&portCtrl, NULL);

	memset(&dataMutex, 0, sizeof(pthread_mutex_t));
	pthread_mutex_init(&dataMutex, NULL);

	memset(static_cast<void*>(&dstAddress), 0, sizeof(FINSADR));
	
	bPortLock = false;
	priorReqCount = 0;
}

/**
   @brief ポート使用可/不可チェック
   @retval true : 成功
	@retval true : 失敗(未使用)
*/
bool CFinsPort::canFraming(){
	return true;
}

/**
   @brief コマンド送信
   @param command [in] 送信コマンド文字列
	@param size    [in] 文字列サイズ or エラー
   @return  送信バイト数
*/
int CFinsPort::send(const BYTE *command, size_t size)
{
	if ((size <= 0) || (command == NULL)){
		return UNOFFICIAL_USE;
	}
	return fins.send(&dstAddress, command, size);
}

/**
   @brief コマンド受信
   @param buf [out] 受信用バッファ
   @param size[in] 最大受信サイズ
   @return 受信バイト数
*/
int CFinsPort::receive(BYTE *buf, size_t size)
{
	if ((size <= 0) || (buf == NULL)){
		return UNOFFICIAL_USE;
	}
	return fins.receive(buf, size);
}

/**
   @brief コマンド送受信
   @param sendBuf  [in] 送信コマンド文字列
   @param sendSize [in] 文字列サイズ
   @param recvBuf  [out] 受信用バッファ
   @param recvSize [in] 最大受信サイズ
   @param hostInfo [in] ホスト登録情報構造体
   @param recSize [out] 受信サイズ
   @return リトライ必要：0 リトライ不要：１
   @todo 1.	2006.01.18 [NSV660]マルチベンダ(Siemens)対応
   @todo 2.	2006.09.08 [NSV670]シリアル起動改善対応
*/
#include "CEmPort.h"
bool CFinsPort::sendCommand(const BYTE *sendBuf,
							size_t sendSize,
							BYTE *recvBuf,
							size_t recvSize,
							PLCConfig& hostInf,
							int &recSize)
{
	recSize = 0;
	if(DEVICE_INIT_ERR == hostInf.getFinsAddress(dstAddress)) return true;
	int resFlg = false; //リトライフラグ

	/// todo 2. ポート検査追加！！！
	CEmPort *pEmPort;
	CNSPortManager portMgr;
	pEmPort = (CEmPort *)portMgr.get(0, 0, configdata::PTMEMORY);
	if(pEmPort == NULL){
		//システムメニュー切換要求の時はリトライしない
		if (checkSysMenu()){
			return true;
		}
	}
	size_t size;
	if(pEmPort->ComStateConfirm(sendBuf, recvBuf, recvSize, hostInf) == true){

		recSize = send(sendBuf, sendSize);
		if (0 <= recSize){
			recSize = receive(recvBuf, recvSize);
		}
		if(recSize != FINS_SEND_ERROR && recSize != FINS_RECEIVE_ERROR){
			if (recvBuf[2] == 0x21 || recvBuf[2] == 0x11 || (recvBuf[2] == 0x00 && recvBuf[3] == 0x00)){
				//正常終了、コマンドフォーマット異常などはリトライしない
				resFlg = true;
			} else if (recvBuf[2] == 0x02 && recvBuf[3] == 0x06){
				sendResetCmd(hostInf);  			///@todo [NSV660] 機種読みｺﾏﾝﾄﾞ送信
				_SLEEP(hostInf.getTimeOut());  ///@todo V6.02暫定対応 タイムアウト時間分スリープ
			}
		}
		//システムメニュー切換要求の時はリトライしない
		if (checkSysMenu()){
			resFlg = true;
		}
	
	/// todo 2. ポート検査追加！！！
	}else{
		recSize = 4;
		//システムメニュー切換要求の時はリトライしない
		if (checkSysMenu()){
			resFlg = true;
		}
	}
	return resFlg;
	
}

/**
   @brief コマンド送受信
   @param sendBuf  [in] 送信コマンド文字列
   @param sendSize [in] 文字列サイズ
   @param recvBuf  [out] 受信用バッファ
   @param recvSize [in] 最大受信サイズ
   @param hostInfo [in] ホスト登録情報構造体
   @return 受信したサイズ
   @todo 1. 2009/02/09 [NSV820] ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送時ﾘﾄﾗｲしない仕様に変更
*/
int CFinsPort::call(const BYTE *sendBuf,
					size_t sendSize,
					BYTE *recvBuf,
					size_t recvSize,
					PLCConfig  &hostInf)
{
	int recSize;
	if (!sendBuf || !recvBuf) return 0;
	if ((sendSize <= 0 ) || (recvSize < 4)) return 0;

	fins.catchHandle();

	///todo 1. [NSV820] ﾘﾄﾗｲ無ﾌﾗｸﾞがONならリトライ無とする
	int nRetry=hostInf.getRetryTime();
	if(hostInf.getnoRetryTime()) {nRetry=0;}

	///送信2回目からリトライ(retryTime=0の時は1回だけ送信する)
//=========================================================
// [NSV3 Porting] timeout for detecting communication error
//=========================================================
#ifdef _LINUX
	timeout_serial = hostInf.getTimeOut();
#endif

	for(int i = 0; i <= (nRetry); i++)
	{
		if(sendCommand(sendBuf, sendSize, recvBuf,recvSize,hostInf, recSize)){
			break;
		}
	}
	if(recSize == FINS_SEND_ERROR || recSize == FINS_RECEIVE_ERROR){
		//タイムアウト＆リトライエラー
		///コマンドコードをコピーする
		memcpy(recvBuf, sendBuf, 2);
		///エラーコードをセットする(レスポンスタイムアウト(0x0205))
		recvBuf[2] = 0x02;
		recvBuf[3] = 0x05;
		recSize = 4;
	}
	
#if 1	/// 2007.02.22 ｼﾘｱﾙ接続ﾎﾟｰﾄがﾀｲﾑｱｳﾄの場合、再度ﾎﾟｰﾄ使用不可にする
	ConfigData cfg;
	CFINSCMD_DEBUG_PRINT("sendCommand getSerialInclusive=%d,recvBuf[0x%x 0x%x] \n",cfg.getSerialInclusive() ,recvBuf[2],recvBuf[3]);
	if(cfg.getSerialInclusive() == 1){
		if( recvBuf[2] == 0x02 && recvBuf[3] == 0x05 ) {
			CEmPort *pEmPort;
			CNSPortManager portMgr;
			pEmPort = (CEmPort *)portMgr.get(0, 0, configdata::PTMEMORY);
			if(pEmPort == NULL){
				//システムメニュー切換要求の時はリトライしない
				if (checkSysMenu()){
					return true;
				}
			}
			pEmPort->ComStateResetConfirm(sendBuf, recvBuf, recvSize, hostInf);
		}
	}
#endif
	fins.releaseHandle();
	return  recSize;
}

/// [NSV800] 20080324 FINSもCPROC経由通信
/**
	@brief コマンド送受信( 送信先はFINSPCIにより指定 )
	@param sendBuf  [in] 送信コマンド文字列
	@param sendSize [in] 文字列サイズ
	@param recvBuf  [out] 受信用バッファ
	@param recvBufSize [in] 最大受信サイズ
	@param hostInfo [in] ホスト登録情報構造体
	@return 受信したサイズ
*/
int CFinsPort::callOnce(
	const BYTE *	sendBuf
,	size_t			sendSize
,	BYTE *			recvBuf
,	size_t			recvBufSize
,	PLCConfig&		hostInf
){
	CFINSCMD_DEBUG_PRINT("CFinsPort::callOnce#sB=%X,sL=%d,rB=%X,rL=%d\n", sendBuf, sendSize, recvBuf, recvBufSize );
	const int	cmdOffset = sizeof(WORD) + sizeof(WORD) + sizeof(FINSPCI);
	if (!sendBuf || !recvBuf) return 0;
	if ((sendSize <= cmdOffset ) || (recvBufSize < 4)) return 0;

	fins.catchHandle();

	int recSize = 0;

	hostInf.getFinsAddress(dstAddress);

	/// ポート検査
	CEmPort *pEmPort;
	CNSPortManager portMgr;
	pEmPort = (CEmPort *)portMgr.get(0, 0, configdata::PTMEMORY);
	if(pEmPort == NULL){
		/*
		if (checkSysMenu()){
			return 0;
		}
		*/
	}

	CFINSCMD_DEBUG_PRINT("CFinsPort::callOnce#portOK\n");

	// sendBuf[] : { WORD	nHostNo }, { WORD msgLen }, { FINSPCI }, { FinsCmd }

	const BYTE* sendBufPci = sendBuf + sizeof(WORD) + sizeof(WORD);
	const BYTE* sendBufCmd = sendBuf + cmdOffset;
	sendSize -= cmdOffset;
	bool noResp_ICF = (sendBufPci[0] & C_FINS_PCI_ICF_NO_ACK_RESPONSE) != 0;

	{
		int i;
		CFINSCMD_DEBUG_PRINT("FINSPCI:"); for( i=0; i < sizeof(FINSPCI); i++ ){	CFINSCMD_DEBUG_PRINT("%02X.", sendBufPci[i] ); }	CFINSCMD_DEBUG_PRINT("\n");
		CFINSCMD_DEBUG_PRINT("FINSCMD[%d]:", sendSize); for( i=0; i < sendSize; i++ ){	CFINSCMD_DEBUG_PRINT("%02X.", sendBufCmd[i] ); }	CFINSCMD_DEBUG_PRINT("\n");
	}

	CFINSCMD_DEBUG_PRINT("Dst[%d.%d.%d] Src[%d.%d.%d] SID[%d]\n", 
		sendBufPci[3],sendBufPci[4],sendBufPci[5],
		sendBufPci[6],sendBufPci[7],sendBufPci[8],
		sendBufPci[9] );

	fins.setHead( *(FINSPCI*)sendBufPci );

	CFINSCMD_DEBUG_PRINT("CFinsPort::callOnce#setHead\n");

	if(pEmPort->ComStateConfirm(sendBufCmd, recvBuf, recvBufSize, hostInf) == true){
		CFINSCMD_DEBUG_PRINT("CFinsPort::callOnce#fins.send#sendSize=%d\n", sendSize );
		recSize = fins.send( NULL, sendBufCmd, sendSize);
		CFINSCMD_DEBUG_PRINT("CFinsPort::callOnce#fins.send: ret=%d\n", recSize );

		if ( noResp_ICF ){
			// レスポンス不要の場合
			CFINSCMD_DEBUG_PRINT("CFinsPort::callOnce#no need response: %d\n", recSize );
			return	0;
		}

		if (0 <= recSize){
			// 送信に成功したので、続けて受信を行う
			recSize = receive(recvBuf, recvBufSize);
			CFINSCMD_DEBUG_PRINT("CFinsPort::callOnce#receive: ret=%d\n", recSize );
			if ( 0 < recSize ){
				// 受信に成功したので、受信したFINSPCIを受信レスポンスメッセージの後ろに追加
				FINSPCI	pci = fins.getHead();
				memcpy( recvBuf + recSize, (void*)&pci, sizeof(FINSPCI) );
				recSize += sizeof(FINSPCI);
			}
		}
	}

	fins.releaseHandle();
	return  recSize;
}

/**
	@brief ポートの排他制御開始
	@param なし
*/
void CFinsPort::portLock(){
	MutexFunc mutexF;
	mutexF.lock(&portCtrl);
}

/**
	@brief ポートの排他制御終了
*/
void CFinsPort::portUnLock()
{
	MutexFunc mutexF;
	mutexF.unlock(&portCtrl);
}

/**
	@brief ポートの排他制御開始(優先処理スレッド用)
*/
void CFinsPort::portLockForPriorReq()
{
	MutexLock lock(&dataMutex);
	if(bPortLock == false){
		portLock();
		bPortLock = true;
	}
}

/**
	@brief ポートの排他制御終了(優先処理スレッド用)
*/
void CFinsPort::portUnLockForPriorReq()
{
	MutexLock lock(&dataMutex);
	priorReqCount--;
	if( priorReqCount <= 0 ){
		//それ以外はロック開放
		if( bPortLock == true ){
			portUnLock();
			bPortLock = false;
			priorReqCount = 0;
		}
	}
}

/**
	@brief ポートの排他制御カウンタインクリメント
*/
void CFinsPort::incrementPriReqCount()
{
	MutexLock lock(&dataMutex);
	priorReqCount++;
}

