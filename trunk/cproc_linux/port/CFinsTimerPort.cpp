/** @file
	@brief Finsコマンドクラス・実装部
*/
#include "CprocCommonInclude.h"

#include "CNSCommon.h"
#include "CFinsTimerPort.h"
#include "nsconst.h"
//=========================================================
// [NSV3 Porting] timeout for detecting communication error
//=========================================================
int timeout;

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
int CFinsTimerPort::call(const BYTE *sendBuf,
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
	if( hostInf.getnoRetryTime() ) {nRetry=0;}

	///送信2回目からリトライ(retryTime=0の時は1回だけ送信する)
	for(int i = 0; i <= (nRetry); i++)
	{
		alarm_id  id;
//=========================================================
// [NSV3 Porting] timeout for detecting communication error
//=========================================================
#ifdef _LINUX
		timeout = hostInf.getTimeOut();
#endif
		id = timerSet(DEFAULT_SIGNAL_CODE, hostInf.getTimeOut());
		bool res = sendCommand(sendBuf, sendSize, recvBuf,recvSize,hostInf, recSize);
		timerCancel(id);
		if( res == true ){
			break;
		}else{
			_SLEEP(1);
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
	fins.releaseHandle();
	return  recSize;
}



/// [NSV800] 20080324 FINSもCPROC経由通信
/**
   @brief コマンド送受信( 送信先はFINSPCIにより指定 )
   @param sendBuf  [in] 送信コマンド文字列
   @param sendSize [in] 文字列サイズ
   @param recvBuf  [out] 受信用バッファ
   @param recvSize [in] 最大受信サイズ
   @param hostInfo [in] ホスト登録情報構造体
   @return 受信したサイズ
*/
int CFinsTimerPort::callOnce(
	const BYTE*		sendBuf
,	size_t			sendSize
,	BYTE*			recvBuf
,	size_t			recvSize
,	PLCConfig&		hostInf
){
	CCPROC_DEBUG_PRINT("CFinsTimerPort::callOnce#sB=%X,sL=%d,rB=%X,rL=%d\n", sendBuf, sendSize, recvBuf, recvSize );
	int recSize = 0;

	alarm_id  id;
//=========================================================
// [NSV3 Porting] timeout for detecting communication error
//=========================================================
#ifdef _LINUX
	timeout = hostInf.getTimeOut();
#endif
	id = timerSet(DEFAULT_SIGNAL_CODE, hostInf.getTimeOut());
	recSize = CFinsPort::callOnce(sendBuf, sendSize, recvBuf, recvSize, hostInf );
	timerCancel(id);

	return  recSize;
}
