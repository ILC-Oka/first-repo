/** @file
	@brief Finsコマンドクラス・実装部
*/
#include "CprocCommonInclude.h"

#include "CNSCommon.h"
#include "CFinsCmd.h"
#include "aptsidmgr.h"
//===============================================================================================
// [NSV3 Porting] timeout for detecting communication error(Taking time from CFinsTimerPort.cpp))
//===============================================================================================
extern int timeout;
extern int timeout_serial;

const BYTE FINS_ERROR_MASK_BIT = 0xc0;

//const int RES_HEAD_SIZE = 4; ///< 応答バッファのヘッダサイズ(コマンドコード+レスポンスコード)
//const int BUF_REVISE_OFFSET = 2; ///< TU/CUが含まれている時のバッファ補正時に必要なオフセットサイズ(IO＋余白用)
//const int RES_DATA_SIZE = 3; ///< 応答データのサイズ(IO種別＋データ(2バイト))

CFinsHandleManager  CFinsCmd::handleManager;  ///< ハンドルマネージャー

/**
   @brief コンストラクタ
*/
CFinsCmd::CFinsCmd()
{
	sid = 0;
	h = NULL;
}
/**
   @brief Fins_newしてハンドルを取得する
*/
void CFinsCmd::catchHandle(void)
{
	h = handleManager.get();
	if( h == NULL ){
		CFINSCMD_ERROR_TRACE("Fins_newReservedUnit Error!\n");
	}
}

/// [NSV800] 20080324 FINSもCPROC経由通信
/**
   @brief 一括読み出しコマンド送信
   @param recBuf [out] 受信バッファ
   @return  送信バイト数
*/
int CFinsCmd::send(FINSADR *dstAddr, const BYTE* sendBuf, int size)
{
	int nWcnt = 0;

	if( h == NULL || sendBuf == NULL || size <= 0){
		CFINSCMD_ERROR_TRACE("CFinsCmd::send#buf=%08x size=%d handle=%08x\n",sendBuf,size,h);
		return CFINS_PORT_INITIAL_ERROR;
	}
	if ( dstAddr != NULL ){
		// 送信先FINSアドレスが指定された場合、送信先FINSアドレスを持つFINSヘッダを自動生成する
		CFINSCMD_DEBUG_PRINT("CFinsCmd::send#finsaddr=%d.%d.%d\n",dstAddr->byNetAddr,dstAddr->byNodeAddr,dstAddr->byUnitAddr);
		sid = FinsHead_compose(&finsHead, C_FINS_PCI_ICF_DEFAULT_VALUE, (LPFINSADDR)dstAddr, -1);
	}else{
		// 送信先FINSアドレスをNULL指定した場合、FINSヘッダはfinsHeadの値をそのまま利用する
		// FINSヘッダは事前に設定しておく必要がある

		// gwPci部分は設定手段がないので、FinsHead_compose()で別に作ってコピー
		FINSHEAD	tmpHead;
		FINSADR		tmpAddr;
		FinsHead_compose(&tmpHead, C_FINS_PCI_ICF_DEFAULT_VALUE, &tmpAddr, -1);
		finsHead.gwPci = tmpHead.gwPci;
		CFINSCMD_DEBUG_PRINT("CFinsCmd::send#use finsHead without re-composing\n");
		sid = finsHead.finsPci.SID;
	}
	if (finsHead.finsPci.SID < 0){
		/// SIDはunsigned charなので、この条件式は絶対成り立たない
		CFINSCMD_ERROR_TRACE("FinsHead_compose Error\n");
		return FINS_COMPOSE_ERROR;
	}
	CFINSCMD_DEBUG_PRINT("SendData start!! handle=%d sid=%d SID=%d\n", h, sid, finsHead.finsPci.SID);

	nWcnt = Fins_sendData(h,
						  (LPFINSHEAD)&finsHead,
						  (LPVOID)sendBuf,
						  size);
	if(nWcnt <= 0) {
		CFINSCMD_ERROR_TRACE("Fins_sendData Error ret=%d\n", nWcnt);
		CFINSCMD_ERROR_DUMP((char*)sendBuf, size);
		return FINS_SEND_ERROR;
	}
	CFINSCMD_DEBUG_PRINT("send_Data\n");
	CFINSCMD_DUMP_PRINT((char*)sendBuf, size);

	return nWcnt;
}

/**
   @brief モニタデータ受信
   @param recBuf [out] 受信バッファ
   @param size [in] 受信するサイズ
   @return  受信バイト数
   @todo 1. 2006.10.20 [NSV660ﾃﾞﾝｿｰ暫定] 受信ﾊﾞｯﾌｧをﾜｰｸ用(3K)に一旦受けてから返すように改善
   // todo 1. 書込みのﾚｽﾎﾟﾝｽ受信中にﾓﾆﾀ受信した場合、書込み受信ﾊﾞｯﾌｧｻｲｽﾞが64ﾊﾞｲﾄ分しか
   // ないためﾛｯｸするのではないかと推測→上記の通り3KB(==RECEIVE_BUF_SIZE)に拡張した。
   @todo 2. 2012.03.01 [APT11-035] Fins_receiveDataの最後のパラメータを0から-1に変更（ポーリング→無限待ち）
*/
int CFinsCmd::receive(BYTE *recBuf, int size)
{
	int nWcnt = 0;
	BYTE buf[RECEIVE_BUF_SIZE];
	if( h == NULL || size <= 0 ){
		CFINSCMD_ERROR_TRACE("Handle=%08x size=%d\n",h,size);
		return CFINS_PORT_INITIAL_ERROR;
	}

	do {
#ifdef _LINUX
		finsHead.finsPci.SID = sid;
#else //_LINUX
		finsHead.finsPci.SID = ~sid;
#endif //_LINUX
		memset(buf,0,sizeof(buf));
		// todo 2.
//==================================================
//NSV3 porting : changes for timeout and reconnection for ethernet and serial comm setting
//==================================================
#ifdef _LINUX
		if(timeout != 0 && timeout_serial != 0){
			nWcnt = Fins_receiveData(h, (LPFINSHEAD)&finsHead, (LPVOID)buf, size,timeout);
		}
		else if (timeout == 0 && timeout_serial != 0)
		{
			nWcnt = Fins_receiveData(h, (LPFINSHEAD)&finsHead, (LPVOID)buf, size,timeout_serial);

		}
		else if(timeout != 0 && timeout_serial == 0)
		{
			nWcnt = Fins_receiveData(h, (LPFINSHEAD)&finsHead, (LPVOID)buf, size, timeout);// timeout for connection error
		}
		else
		{
			nWcnt = Fins_receiveData(h, (LPFINSHEAD)&finsHead, (LPVOID)buf, size, -1);
		}
#else
		nWcnt = Fins_receiveData(h, (LPFINSHEAD)&finsHead, (LPVOID)buf, size, -1);
#endif

		CFINSCMD_DEBUG_PRINT("Fins_receiveData sid=%d SID=%d\n",sid,finsHead.finsPci.SID);
		if (nWcnt <= 0) break;
	} while (sid != finsHead.finsPci.SID);

	if( nWcnt > 0 ) {
		if( nWcnt > size ) { nWcnt = size; }
		memcpy(recBuf,buf,nWcnt);
	}
	recBuf[3] &= ~FINS_ERROR_MASK_BIT;

	if(nWcnt <= 0) {
		CFINSCMD_ERROR_TRACE("Fins_receiveData Error ret = %d\n", nWcnt);
		nWcnt = FINS_RECEIVE_ERROR;
	} else {
		sid = 0;
	}

	CFINSCMD_DEBUG_PRINT("receive_Data\n");
	CFINSCMD_DUMP_PRINT((char*)recBuf, nWcnt);

	return nWcnt;
}

/**
   @brief 送信のキャンセル
   SIDを開放する。送信前にSIDを開放することも可能
   @return  エラーコード
*/
int CFinsCmd::cancel()
{
	if (sid < 0){
		CFINSCMD_ERROR_TRACE("CFinsCmd::cancel error sid=%d\n", sid);
		return 0;
	}
	APT_SIDMGR_CancelDataSend(sid);
	return 0;
}
/**
   @brief ハンドルをdeleteする
*/
void CFinsCmd::releaseHandle()
{
	if( h != NULL ) handleManager.set(h);
	h = NULL;
}

/**
   @brief モニタデータ受信
   @param recBuf [out] 受信バッファ
   @param size [in] 受信するサイズ
   @return  受信バイト数
*/
int CFinsCmd::receiveNoWite(BYTE *recBuf, int size)
{
	int nWcnt = 0;
	if( h == NULL || size <= 0 ){
		CFINSCMD_ERROR_TRACE("handle=%08x size=%d\n",h,size);
		return CFINS_PORT_INITIAL_ERROR;
	}

	nWcnt = APT_SIDMGR_Fins_getAndRemoveReceivedDataWithNoWait(h,
							 (LPFINSHEAD)&finsHead,
							 (LPVOID)recBuf,
							 size);
	//@todo nWcnt=0の時はデータ受信無し？
	if(nWcnt < 0) {
		CFINSCMD_ERROR_TRACE("Fins_receiveData Error ret = %d\n", nWcnt);
		return FINS_RECEIVE_ERROR;
	}

	CFINSCMD_DEBUG_PRINT("receive_Data\n");
	CFINSCMD_DUMP_PRINT((char*)recBuf, nWcnt);

	return nWcnt;
}


/**
   @brief デストラクタ
*/
CFinsCmd::~CFinsCmd()
{
}
