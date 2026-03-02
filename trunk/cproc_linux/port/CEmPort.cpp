/** @file
	@brief Finsコマンドクラス・実装部
*/
#include "CprocCommonInclude.h"
#include <Fgw/EvtMem.h>

#include "CEmPort.h"
#include "nsconst.h"
#include "ConfigData.h"
#include "CNSPortPermit.h"

using namespace nsconst;
using namespace configdata;


HANDLE emporthandle[CPROC_EM_HANDLE_NUM];
HANDLE *getEmPortHandle(){return (HANDLE *)emporthandle;}
void emport_init(){
	char* EM_NAME[] = {
		"$B",
		"$W",
		"$L",
		"$TR",
		"$HB",
		"$HW",
		"$GB",
		"$GW",
	};
	for (int i = 0; i < CPROC_EM_HANDLE_NUM; i++){
		emporthandle[i] = Em_openMemory(EM_NAME[i],0);
	}
}

// 2006.09.28	[NSV670]シリアル起動改善
static int nPortOK[2] = {0};

//====================================================================================================================
//[NSV3 Porting] flag for Internal memory mapping to disable here so it doesnt affect Hostmemory data Planio 647 & 639
//====================================================================================================================
#ifdef _LINUX
extern int INT_MAP_MEM;
#endif/*_LINUX*/


/**
   @brief コンストラクタ
*/
CEmPort::CEmPort()
{
	memset(&portCtrl, 0, sizeof(pthread_mutex_t));
	pthread_mutex_init(&portCtrl, NULL);
	h = getEmPortHandle();
}

/**
   @brief ポート使用可/不可チェック
   @retval true : 成功
*/
bool CEmPort::canFraming(){
	return true;
}

/**
   @brief コマンド送信
   @param command [in] 送信コマンド文字列
   @param size    [in] 文字列サイズ
   @return  送信バイト数
   未使用
*/
int CEmPort::send(const BYTE *command, size_t size)
{
	if ((size <= 0) || (command == NULL)){
		return UNOFFICIAL_USE;
	}
	
	return 0;
}

/**
   @brief コマンド受信
   @param buf [out] 受信用バッファ
   @param size[in] 最大受信サイズ
   @return 受信バイト数
   未使用
*/
int CEmPort::receive(BYTE *buf, size_t size)
{
	if ((size <= 0) || (buf == NULL)){
		return UNOFFICIAL_USE;
	}

	return 0;
}

/**
	@brief 内部メモリ読出し
	@param h [in] イベントハンドラ
	@param sendBuf [in] Finsコマンド(0101)
	@param sendSize [in] Finsコマンドのコマンド長
	@param recvBuf [out] 受信データバッファ
	@param recvSize [in] 受信するデータサイズ
	@return 受信したデータのサイズ
	0101コマンドを解析してイベントメモリ読出しを実行する
	@todo 1.	[NSV670]シリアル起動改善　排他制御の有無を引数に追加
*/
static int exec0101Command(
					HANDLE &h,
					const BYTE *sendBuf,
					size_t sendSize,
					BYTE *recvBuf,
					size_t recvSize,
// 2006.09.28	todo 1.
					BOOL bExclusive)
{
	DWORD size;
	EM_ADDRESS addr;
	addr.byTypeOfFactor = EM_WORD_TYPE;
	addr.byLocateOnWord = 0;
	addr.dwNumberOfFactors = (sendBuf[6] << 8) + sendBuf[7];
	addr.dwWordOffset = (sendBuf[3] << 8) + sendBuf[4];
	Em_getBytesBuffer(&addr, &size);
	int ret;
	Thread_Unsuspendable lock;
	CNSPortPermit port;
// 2006.09.28	todo 1.
	if(bExclusive == TRUE){
		port.ev_prohibit();
	}
	if (Em_readMemory(h, &addr, recvBuf + 4, size)){
		ret = addr.dwNumberOfFactors * 2 + 4;
		recvBuf[2] = recvBuf[3] = 0x0;
	} else {
		recvBuf[2] = 0x10;
		recvBuf[3] = 0x04;
		ret = 4;
	}
// 2006.09.28	todo 1.
	if(bExclusive == TRUE){
		port.ev_permit();
	}
	return ret;
}

/**
	@brief 内部メモリ読出し
	@param h [in] イベントハンドラ
	@param sendBuf [in] Finsコマンド(0101)
	@param sendSize [in] Finsコマンドのコマンド長
	@param recvBuf [out] 受信データバッファ
	@param recvSize [in] 受信するデータサイズ
	@return 受信したデータのサイズ
	0101コマンドを解析してイベントメモリ読出しを実行する
	@todo 1.	2006.02.07	[NSV660]マルチベンダ対応(Siemens)新規作成 \n
*/
static int execSiemens0101Command(
					HANDLE &h,
					const BYTE *sendBuf,
					size_t sendSize,
					BYTE *recvBuf,
					size_t recvSize)
{
	DWORD size;
	EM_ADDRESS addr;
	addr.byTypeOfFactor = EM_WORD_TYPE;
	addr.byLocateOnWord = 0;
	addr.dwNumberOfFactors = (sendBuf[8] << 8) + sendBuf[9];
	addr.dwWordOffset = (sendBuf[5] << 8) + sendBuf[6];
	Em_getBytesBuffer(&addr, &size);
	int ret;
	Thread_Unsuspendable lock;
	CNSPortPermit port;
	port.ev_prohibit();
	if (Em_readMemory(h, &addr, recvBuf + 4, size)){
		ret = addr.dwNumberOfFactors * 2 + 4;
		recvBuf[2] = recvBuf[3] = 0x0;
	} else {
		recvBuf[2] = 0x10;
		recvBuf[3] = 0x04;
		ret = 4;
	}
	port.ev_permit();
	return ret;
}

/**
	@brief 内部メモリ読出し
	@param h [in] イベントハンドラ
	@param sendBuf [in] Finsコマンド(拡張0101)
	@param sendSize [in] Finsコマンドのコマンド長
	@param recvBuf [out] 受信データバッファ
	@param recvSize [in] 受信するデータサイズ
	@return 受信したデータのサイズ
	拡張0101コマンドを解析してイベントメモリ読出しを実行する
	@todo 1.	2006.03.24	[NSV660]新温調ユニット(EJ1/E5CN)対応　新規作成 \n
*/
static int execEx0101Command(
					HANDLE &h,
					const BYTE *sendBuf,
					size_t sendSize,
					BYTE *recvBuf,
					size_t recvSize)
{
	DWORD size;
	EM_ADDRESS addr;
	addr.byTypeOfFactor = EM_WORD_TYPE;
	addr.byLocateOnWord = 0;
	addr.dwNumberOfFactors = (sendBuf[8] << 8) + sendBuf[9];
	addr.dwWordOffset = (sendBuf[5] << 8) + sendBuf[6];
	Em_getBytesBuffer(&addr, &size);
	int ret;
	Thread_Unsuspendable lock;
	CNSPortPermit port;
	port.ev_prohibit();
	if (Em_readMemory(h, &addr, recvBuf + 4, size)){
		ret = addr.dwNumberOfFactors * 2 + 4;
		recvBuf[2] = recvBuf[3] = 0x0;
	} else {
		recvBuf[2] = 0x10;
		recvBuf[3] = 0x04;
		ret = 4;
	}
	port.ev_permit();
	return ret;
}

/**
	@brief 内部メモリ書込
	@param h [in] イベントハンドラ
	@param sendBuf [in] Finsコマンド(0101)
	@param sendSize [in] Finsコマンドのコマンド長
	@param recvBuf [out] 受信データバッファ
	@param recvSize [in] 受信するデータサイズ
	@return 受信したデータのサイズ
	0102コマンドを解析してイベントメモリ書込を実行する
*/
static int exec0102Command(
					HANDLE &h,
					const BYTE *sendBuf,
					size_t sendSize,
					BYTE *recvBuf,
					size_t recvSize)
{
	DWORD size;
	EM_ADDRESS addr;
	addr.byTypeOfFactor = EM_WORD_TYPE;
	addr.byLocateOnWord = 0;
	addr.dwNumberOfFactors = (sendBuf[6] << 8) + sendBuf[7];
	addr.dwWordOffset = (sendBuf[3] << 8) + sendBuf[4];
	Em_getBytesBuffer(&addr, &size);
	int ret;
	Thread_Unsuspendable lock;
	if (Em_writeMemory(h, &addr, (PVOID)&sendBuf[8], size)){
		ret = 4;
		recvBuf[2] = recvBuf[3] = 0x0;
	} else {
		recvBuf[2] = 0x10;
		recvBuf[3] = 0x04;
		ret = 4;
	}
	return ret;
}

/**
	@brief 内部メモリ書込
	@param h [in] イベントハンドラ
	@param sendBuf [in] Finsコマンド(0101)
	@param sendSize [in] Finsコマンドのコマンド長
	@param recvBuf [out] 受信データバッファ
	@param recvSize [in] 受信するデータサイズ
	@return 受信したデータのサイズ
	0102コマンドを解析してイベントメモリ書込を実行する
	@todo 1.	2006.02.07	[NSV660]マルチベンダ対応(Siemens)新規作成 \n
*/
static int execSiemens0102Command(
					HANDLE &h,
					const BYTE *sendBuf,
					size_t sendSize,
					BYTE *recvBuf,
					size_t recvSize)
{
	DWORD size;
	EM_ADDRESS addr;
	addr.byTypeOfFactor = EM_WORD_TYPE;
	addr.byLocateOnWord = 0;
	addr.dwNumberOfFactors = (sendBuf[8] << 8) + sendBuf[9];
	addr.dwWordOffset = (sendBuf[5] << 8) + sendBuf[6];
	Em_getBytesBuffer(&addr, &size);
	int ret;
	Thread_Unsuspendable lock;
	if (Em_writeMemory(h, &addr, (PVOID)&sendBuf[8], size)){
		ret = 4;
		recvBuf[2] = recvBuf[3] = 0x0;
	} else {
		recvBuf[2] = 0x10;
		recvBuf[3] = 0x04;
		ret = 4;
	}
	return ret;
}

/**
	@brief 内部メモリ書込
	@param h [in] イベントハンドラ
	@param sendBuf [in] Finsコマンド(拡張0101)
	@param sendSize [in] Finsコマンドのコマンド長
	@param recvBuf [out] 受信データバッファ
	@param recvSize [in] 受信するデータサイズ
	@return 受信したデータのサイズ
	拡張0102コマンドを解析してイベントメモリ書込を実行する
	@todo 1.	2006.03.24	[NSV660]新温調ユニット(EJ1/E5CN)対応　新規作成 \n
*/
static int execEx0102Command(
					HANDLE &h,
					const BYTE *sendBuf,
					size_t sendSize,
					BYTE *recvBuf,
					size_t recvSize)
{
	DWORD size;
	EM_ADDRESS addr;
	addr.byTypeOfFactor = EM_WORD_TYPE;
	addr.byLocateOnWord = 0;
	addr.dwNumberOfFactors = (sendBuf[8] << 8) + sendBuf[9];
	addr.dwWordOffset = (sendBuf[5] << 8) + sendBuf[6];
	Em_getBytesBuffer(&addr, &size);
	int ret;
	Thread_Unsuspendable lock;
	if (Em_writeMemory(h, &addr, (PVOID)&sendBuf[8], size)){
		ret = 4;
		recvBuf[2] = recvBuf[3] = 0x0;
	} else {
		recvBuf[2] = 0x10;
		recvBuf[3] = 0x04;
		ret = 4;
	}
	return ret;
}

/**
   @brief コマンド送受信
   0101コマンドを解析してイベントメモリからデータを読み出す。
   0101コマンド以外はエラー
   @param sendBuf  [in] 送信コマンド文字列
   @param sendSize [in] 文字列サイズ
   @param recvBuf  [out] 受信用バッファ
   @param recvSize [in] 最大受信サイズ
   @param hostInfo [in] ホスト登録情報構造体
   @return 受信したサイズ
   @todo 1.	2006.02.07	[NSV660]マルチベンダ対応(Siemens) \n
   @todo 2.	2006.03.24	[NSV660]新温調ユニット(EJ1/E5CN)対応 \n
   @todo 3.	2006.06.19	[NSV660]三菱計算機リンク対応 \n
   @todo 4.	2006.09.28	[NSV670]シリアル起動改善 引数追加\n
   @todo 5.	2007.08.06	[NSV700]三菱Qシリーズ対応 \n
*/
int CEmPort::call(const BYTE *sendBuf,
					size_t sendSize,
					BYTE *recvBuf,
					size_t recvSize,
					PLCConfig  &hostInf)
{
	//====================================================================================================================
	//[NSV3 Porting] flag for Internal memory mapping to disable here so it doesnt affect Hostmemory data Planio 647 & 639
	//====================================================================================================================
	#ifdef _LINUX
	INT_MAP_MEM=0;
	#endif/*_LINUX*/

	
	if (!sendBuf || !recvBuf) return 0;
	if ((sendSize < 4) || (recvSize < 4)) return 0;
	recvBuf[0] = sendBuf[0];
	recvBuf[1] = sendBuf[1];
	int ret;
	int index;
	switch(sendBuf[2] & 0x7f){
	case 0x0: //$B
		index = 0;
		break;
	case 0x2: //$W
		index = 1;
		break;
	case 0x8: //$L
		index = 2;
		break;
	case 0xa: //$TR
		index = 3;
		break;
	case 0xc: //$HB
		index = 4;
		break;
	case 0xe: //$HW
		index = 5;
		break;
	case 0x12: //$GB
		index = 6;
		break;
	case 0x14: //$GW
		index = 7;
		break;
	default:
		recvBuf[2] = 0x10;
		recvBuf[3] = 0x04;
		return 4;
	}
	// FINS0101コマンド
	if (sendBuf[0] == 0x01 && sendBuf[1] == 0x01){
		// 2006.02.07	todo 1.
		if( IS_SIEMENS_REQUEST( hostInf.getHostType() ) ){
			ret =  execSiemens0101Command(h[index], sendBuf, sendSize, recvBuf, recvSize);

		// 2006.03.27	todo 2.
		// 2006.06.19	todo 3.
		// 2007.08.06	todo 5.
		}else if( IS_EXT_REQUEST( hostInf.getHostType() ) ){
			ret =  execEx0101Command(h[index], sendBuf, sendSize, recvBuf, recvSize);

		
		}else{
			// 2006.09.28	todo 4.
			ret =  exec0101Command(h[index], sendBuf, sendSize, recvBuf, recvSize, TRUE);
		}

	// FINS0102コマンド
	} else if (sendBuf[0] == 0x01 && sendBuf[1] == 0x02){
		// 2006.02.07	todo 1.
		if( IS_SIEMENS_REQUEST( hostInf.getHostType() ) ){
			ret =  execSiemens0102Command(h[index], sendBuf, sendSize, recvBuf, recvSize);

		// 2006.03.27	todo 2.
		// 2006.06.19	todo 3.
		// 2007.08.06	todo 5.			
		}else if( IS_EXT_REQUEST( hostInf.getHostType() ) ){
			ret =  execEx0102Command(h[index], sendBuf, sendSize, recvBuf, recvSize);
			
		}else{
			ret =  exec0102Command(h[index], sendBuf, sendSize, recvBuf, recvSize);
		}

	} else {
		recvBuf[2] = 0x10;
		recvBuf[3] = 0x04;
		return 4;
	}
	return ret;
}

/**
   @brief シリアルポートの場合、コマンド送受信可能か確認する。
   0101コマンドを解析してイベントメモリからデータを読み出す。
   0101コマンド以外はエラー
   @param sendBuf  [in] 送信コマンド文字列
   @param recvBuf  [out] 受信用バッファ(ﾎﾟｰﾄ使用不可の場合のみｴﾗｰﾚｽﾎﾟﾝｽｺﾏﾝﾄﾞ返す)
   @param recSize [out] 受信サイズ(ﾎﾟｰﾄ使用不可の場合のみｴﾗｰﾚｽﾎﾟﾝｽｺﾏﾝﾄﾞｻｲｽﾞ(=4)返す)
   @param hostInfo [in] ホスト登録情報構造体
   @return ポート使用許可 1:可能 / 0:不可
   @note 2006.09.08 [NSV670] ｼﾘｱﾙ接続改善で新規に追加
*/
int CEmPort::ComStateConfirm(const BYTE *sendBuf,
							BYTE *recvBuf,
							int recSize,
							PLCConfig  &hostInf)
{
	BYTE sendBuf2[50] = {0};
	BYTE recvBuf2[50] = {0};
	size_t recvSize2;
	short nHostID;
	int ret;
	nHostID = hostInf.getHostNo();
	int nWork = 0;
	int nRet = 0;
	if(nPortOK[nHostID - 1] == 1){
		return 1;
	}
	if(nHostID == 1 || nHostID == 2){
		sendBuf2[0] = 0x01;
		sendBuf2[1] = 0x01;
		sendBuf2[2] = 0x0A;
		sendBuf2[3] = 0x07;
		sendBuf2[4] = 0x9e;
		sendBuf2[5] = 0x00;
		sendBuf2[6] = 0x00;
		sendBuf2[7] = 0x01;
		if(nHostID == 2){
			sendBuf2[4] = 0x9f;
		}
		ret =  exec0101Command(h[3], sendBuf2, 8, recvBuf2, 50, FALSE);
		if(ret == 0){
			nRet = 0;
		}
		if(recvBuf2[4] == 0x00 && recvBuf2[5] == 0x00){
			nRet = 1;
			nPortOK[nHostID - 1] = 1;
		}else{
			nRet = 0;
		}
	}else{
		nRet = 1;
	}

	if(nRet == 0){
		memcpy(recvBuf, sendBuf, 2);
		recvBuf[2] = 0x02;
		recvBuf[3] = 0x05;
		recSize = 4;
#if 0	/// 2007.02.22 ﾏｸﾛ実行時待たされてしまうため、ﾀｲﾑｱｳﾄ分待たないようにする
		_SLEEP(hostInf.getTimeOut());
#else
		_SLEEP(1);
#endif
	}

	return nRet;
}

/**
   @brief シリアルポートの場合、コマンド送受信不可状態にする
   0102コマンドを解析してイベントメモリにデータ書き出す。
   0102コマンド以外はエラー
   @param sendBuf  [in] 送信コマンド文字列
   @param recvBuf  [out] 受信用バッファ(ﾎﾟｰﾄ使用不可の場合のみｴﾗｰﾚｽﾎﾟﾝｽｺﾏﾝﾄﾞ返す)
   @param recSize [out] 受信サイズ(ﾎﾟｰﾄ使用不可の場合のみｴﾗｰﾚｽﾎﾟﾝｽｺﾏﾝﾄﾞｻｲｽﾞ(=4)返す)
   @param hostInfo [in] ホスト登録情報構造体
   @return ポート使用許可 1:可能 / 0:不可
   @note 2006.09.08 [NSV670] ｼﾘｱﾙ接続改善で新規に追加
*/
int CEmPort::ComStateResetConfirm(const BYTE *sendBuf,
								BYTE *recvBuf,
								int recSize,
								PLCConfig  &hostInf)
{
	BYTE sendBuf2[50] = {0};
	BYTE recvBuf2[50] = {0};
	size_t recvSize2;
	short nHostID;
	int ret;
	nHostID = hostInf.getHostNo();
	int nWork = 0;
	int nRet = 1;
	if(nHostID == 1 || nHostID == 2){
		if(nPortOK[nHostID - 1] == 0){
			return 0;
		}
		sendBuf2[0] = 0x01;
		sendBuf2[1] = 0x02;
		sendBuf2[2] = 0x0A;
		sendBuf2[3] = 0x07;
		sendBuf2[4] = 0x9e;
		sendBuf2[5] = 0x00;
		sendBuf2[6] = 0x00;
		sendBuf2[7] = 0x01;
		sendBuf2[8] = 0x00;
		sendBuf2[9] = 0x03;
		if(nHostID == 2){
			sendBuf2[4] = 0x9f;
		}
		ret =  exec0102Command(h[3], sendBuf2, 10, recvBuf2, 50);
//printf("ComStateResetConfirm exec0102Command ret=%d nHostID=%d,recvBuf2[0x%x 0x%x]\n",ret,nHostID,recvBuf2[4],recvBuf2[5]);
		if(ret>0 && recvBuf2[4] == 0x00 && recvBuf2[5] == 0x00){
			nPortOK[nHostID - 1] = 0;
		}
		return 0;
	} else {
		return 1;
	}
}

/**
   @brief デストラクタ
*/
CEmPort::~CEmPort()
{
	pthread_mutex_destroy(&portCtrl);
	for (int i = 0; i < CPROC_EM_HANDLE_NUM; i++){
		Em_closeMemory(h[i]);
	}
}

