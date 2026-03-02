// ============================================================================
// Date: 2018-08-22 ver 2.01 [NSV3 Porting]: Agiliad
// FinsGatewayインクルード
#include "VlaCommonInclude.h"
#include "PNLLD.h"
#include "Mlkcom.h"
#include "AptComDef.h"
#include "VLC_WIN.h"
#include "VLCM.h"
#include "C200com.h"
#include "apt2api.h"
#include "mes_common.h"
#include "RunResponseBuf.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif
//=============================
//[NSV3 Porting] swap macros
//=============================
#ifdef _LINUX
#define SWAPWORD(a) ((a>>8)&0xff)|((a<<8)&0xff00)
#define SWAPINT(a) (((a&0xff000000)>>8)|((a & 0x00ff0000)<<8)|((a & 0xff00)>>8)|((a&0xff)<<8)) 
#endif
extern bool g_bit;

extern long FinsStrToStruct( char *pString, PFINS_STRUCT pStruct );

HANDLE hfCom=NULL;			/// todo 2006.05.26 SPU対応

///@todo 旧データ用のバッファが使いまわせるかわからなかったので作成したURL用バッファ
///Ver7では使用しない(削除する)予定
#define _CHAR_SEMICOL ';'
#define _CHAR_NULL '\0'
class UrlStringForSend{								//[NSV3 Porting]
public:
	UrlStringForSend() :
		url(static_cast<char *>(NULL)),
		point(url),
		inited(false),
		bufsize(0)
	{
		if (NULL != url){
			inited = true;
			bufsize = MAX_MESSAGE_COM;
			point = url;
			clear();
		}
	}
	char *getUrlBuf() const { return url; }
	int storeUrl(PLOCAL_DEVICE key){
		int ret = getUrl(key);
		if (ret){	
			*point = _CHAR_NULL;
		}
		TRACE7(("%s %d URL:%s\n",__FILE__, __LINE__, url));
		return ret;
	}
	int storeUrl(PLOCAL_DEVICE key, BYTE *data, int len){
		int ret = getUrl(key);
		if (ret){
			memcpy(point, data, len);
			point += len;
			*point = _CHAR_NULL;
		}
		TRACE7(("%s %d\n", __FILE__,__LINE__));
		return ret;
	}
	int getUrlLen() const {return (int)point - (int)url + 1;}
	void clear(){
		memset(url, _CHAR_NULL, MAX_MESSAGE_COM);
		point = url;
	}
	~UrlStringForSend(){
		if (NULL != url) free(url);
	}
private:
	char * const url;  ///< URL�o�b�t�@
	char *point;  ///< seek point
	bool inited;  ///< �������`�F�b�N�t���O
	size_t bufsize;  ///< �o�b�t�@�T�C�Y
private:
	int getUrl(PLOCAL_DEVICE key){
		if (false == inited) return FALSE;
		return TRUE;
	}
};

static UrlStringForSend urlMsg;

int PNLLDUrlStringFromLDStruct(
	void *pHandle,			///< (i)���i�n���h��
	PLOCAL_DEVICE pLocDev,	///< (i)�f�o�C�X������
	_TCHAR *pszString )		///< (o)�ϊ�������
{
	TRACE7(("%s %d\n", __FILE__,__LINE__));
	return urlMsg.storeUrl(pLocDev);
}

/**

*/
int PNLLDUrlStringFromLDStructForWrite(
	void *pHandle,			// (i)���i�n���h��
	PLOCAL_DEVICE pLocDev,	// (i)�f�o�C�X������
	_TCHAR *pszString ,		// (o)�ϊ�������
	BYTE *data,              // (i)�������ݒl
	int len)		        // (i)�������݃f�[�^��
{
	return urlMsg.storeUrl(pLocDev, data, len);
}

extern PPANEL_RUN_GLOBAL pprgGlobalData;

#include "commsg.h"
#include "pipe.h"
#include "CommQueue.h"
using namespace CprocMessage;

#include "RunResponseBuf.h"

#include "ReadMacroDataGet.h"
#include "CNSPortPermit.h"

// 2008.02.18 [NSV800] 播戸:CIP-FINSカプセル化対応
#include "UserCmdMemory.h"

typedef struct _cmdinfo{
	unsigned long  ulReqCmd;	/* 要求ｺﾏﾝﾄﾞNO保管 		*/
	unsigned long  ulReqFunc;	/* 要求ﾌｧﾝｸｼｮﾝNO保管	*/
	unsigned long  ulAnsSeqn;	/* ｼｰｹﾝｽ番号を保管 		*/
	unsigned long  ulAnsRet;	/* コマンド送信結果		*/
	unsigned long  ulReadLen;   /* READCMEM読み出しサイズ */
}cmdinfo;

static cmdinfo CmdInfo;
static MESSAGE_BUF send_buf;
static CommQueue *msg_com = NULL;
static bool oneCycleFlag = false; //@todo 暫定
static int twoWordNum = 0;
static RunResponseBuf mem;
static event_id cprocStopEvent;

extern void resetSBSWInitialFlg();

int getTotalMsg()
{
//	RunResponseBuf mem;
	return msg_com->getTotalMsgNum() + mem.getQRequestCount();
}
int getMaxMsgNum()
{
	return QUEUE_SIZE;
}

//#undef		TRACE4
//#define		TRACE4(x)	printf	x

/**
 * ﾒｯｾｰｼﾞ通信内容ごとの処理を行う関数
 * @param void  *pHandle \n
 *         I: ﾊﾝﾄﾞﾙのﾎﾟｲﾝﾀｰ
 * @param ULONG ulCmdId \n
 *         I: CMDID
 * @param ULONG ulCmd \n
 *         I: 要求ｺﾏﾝﾄﾞNO
 * @param ULONG ulFunc \n
 *         I: 要求ﾌｧﾝｸｼｮﾝNO
 * @param ULONG ulSeqn \n
 *         I: ｼｰｹﾝｽ番号（VLA_ExSendMsg関数とVLA_ExRecvMsg関数との関連ずけ）
 * @param CHAR *pcSend \n
 *         I: 要求ﾊﾞｯﾌｧのﾎﾟｲﾝﾀ
 * @param ULONG ulFlags \n
 *         I: 送信ﾌﾗｸﾞ（未使用）
 *
 * @return int	メッセージより結果\n
 *				   0 : 正常終了\n
 *				  -1 : 不明なメッセージ\n
 *				       ReadSendInSystemMemory関数でエラー\n
 *				   1 : ReadSendInSystemMemory関数で処理未完了
 * @see PNLVLA_SendMsgN() 
 * @todo 1. 2003.03.03 [NSV7]ﾏﾙﾁﾍﾞﾝﾀﾞ対応
 * @note    2006.05.26 [NSV660] NSV6260Eで実装したSPU対応を隠しとして実装しておく
 * @note    2010.01.20 [NSV840] L系対応
 *
 */
//暫定の受信バッファ情報設定
static int setRecvInf(const char *_buf, short num)
{
	twoWordNum = 0;
//=======================================================================================
// [NSV3 Porting] <BIN2SHORT not required as data is already swapped compared to NS-V2>
//=======================================================================================
#ifndef _LINUX
	short addressNum = BIN2SHORT(_buf);
#endif/*_LINUX*/
	short addressNum = *((short*)_buf);
	const char *point = _buf + 2;
	for (int i = 0; i< addressNum; i++){
//=======================================================================================
// [NSV3 Porting] <BIN2SHORT not required as data is already swapped compared to NS-V2>
//=======================================================================================
#ifndef _LINUX
	short data = BIN2SHORT(point + 20);
#endif/*_LINUX*/
		short data = *((short*)((char*)point + 20));
		if (data == static_cast<short>(4)){
			twoWordNum++;
		}else if( data == static_cast<short>(8) ){
			twoWordNum+=3;
		}
		point += 24;
	}
	
	return twoWordNum + num;
}
static const int RUN_VLA_SENDWAITE = 3;

/**
 * CPROCに対して要求したモニタ登録がすべて完了するまで待ち合わせを実施する関数
 * @return NONE
 * @see start_permit() 
 * @note 2005.06.15 [BTS2245]V6.22以降ﾎﾟｯﾌﾟｱｯﾌﾟ画面ﾛｰﾄﾞ時にReadCmem等のﾏｸﾛがあるとﾛｯｸする不具合の対策\n
 *       を行うにあたり関数追加
 */
void  waitCprocRegist()
{
//	RunResponseBuf mem;
	while(false ==mem.isRegist()){
		_SLEEP(RUN_VLA_SENDWAITE);
	}
}

/**
 タイムアウトしているホストがいないかどうかチェックする
 
 @return	bool true：タイムアウトホストあり false：タイムアウトホストなし
 @see		DialogBoxParamW()
 
 @note 2011.02.18 [APT10-051] 通信エラー時に日付・時刻ダイアログが表示されない
*/
bool getTimeOutCheck( void )
{
	return true;//mem.getTimeOutCheck();			//[NSV3 Porting]
}

/**
 * 
 */
bool getCprocError(int _mode, respCode* _data, int proc)
{
	return mem.getError(_mode, _data, proc);
}
/**
 * 
 */
void endErrorProc(int _mode)
{
	mem.endErrorProc(_mode);
}



/**
	@brief 通信プロセスに溜まっている優先コマンドがはけるのを待つ(同期通信)
	@param int procID 自分のプロセスID(Run：(ID_RUN_FOR_CPROC：0)/TrendProc：(ID_TRENN_FOR_CPROC：1))
*/
void  waitCprocTransaction(int procID)
{
	//処理はRunの時のみ行う
	if( procID != ID_RUN_FOR_CPROC ){
		return;
	}
//	RunResponseBuf mem;
	//１：Stop要求終了通知を待つ
	while( false == mem.getCprocStopMonitorNotice()){
		_SLEEP(RUN_VLA_SENDWAITE);
	}
	//２：自動復帰停止フラグON
	mem.setStopAutoRetryCommandFlag(true);
	//３：優先コマンドが投入されるのを、エラー通知を空取りしながら待つ
	while(true == mem.cancelErrNotice(procID) ||  mem.getQRequestCount() > 0)
	{
		_SLEEP(RUN_VLA_SENDWAITE);
	}
	mem.setStopAutoRetryCommandFlag(false);
}


/**
	@brief PLCからの値をSBSWに反映させるためのフラグを落とす
	
	@note PLCからの値を初期化しない設定か、NEXTSからの再起動時以外は使用しないこと
*/
void resetSBSWInitialFlg( void )
{
	mem.resetSBSWInitialFlg();
}


// 2008.02.18 [NSV800] 播戸:関数の記述箇所が他の関数の定義とコメントの間に挟まっていたので位置変更
/**
 * @brief 通常モニタにおけるCPROCからの受信データを内部ワークへの反映
 * @param PPANEL_RUN_WINDOW		pprwGlobal	I: ウィンドウ毎Global構造体のポインタ
 * @param unsigned char*		buf			I: 要求バッファのポインタ
 * @param ULONG					proc		I: プロセス番号(0=RUN/1=TrendProc/else=その他)
 * @param int					loop		I: レスポンスデータサイズ
*/
static int setRecvData2Buf(PPANEL_RUN_WINDOW pprwGlobal, unsigned char *buf, ULONG proc, int loop)
{
	int i;
	int parm = 0;

	loop = (loop + twoWordNum) / 3;
	oneCycleFlag = true;  ///@todo 暫定
	for (i = 0; i < loop; i++){
		if (false == mem.read(i + 1, &buf[parm], proc)){
			oneCycleFlag = false;  ///@todo 暫定
			buf[parm + 2] = 0;
		} else {
			buf[parm + 2] = 1;
		}
		parm += 3;
	}

	#if 0
	TRACE4(("readData Num=%d\n",loop * 3));
	debug_dump(buf, loop * 3);
	for (int i=0; i<(loop * 3); i++){
		TRACE4(("0x%02x", (unsigned char)buf[i]));
	}
	TRACE4(("\n"));
	#endif

	return loop * 3;
}


/*
 *	@brief	ホスト番号からホストの通信プロトコルを求める
 *	@brief	※FinsUtil.cppに、ConfigData.hをincludeしたくないため、ここに置く
 *	@param	int		hostNo		ホスト番号
 *	@return	int					通信プロトコル番号: HostTable.iniの[HOST*]のProtocol=##の値	\n
 *								正常に取得できなかった場合は-1を返す
 */
int VLA_getHostProtocol( int hostNo ){
	ConfigData	cfg;
	if ( NULL == cfg.getHostTable() ){
		TRACE4(("VLA_getHostProtocol#makeHostTable\n" ));
		cfg.makeHostTable();
	}

	hostRegInfo	hostInfo;
	if ( cfg.getHostInfo( hostNo, hostInfo ) == 0){
		TRACE4(("VLA_getHostProtocol#Error on getHostInfo\n", hostInfo.protocol ));
		return -1;
	}

	TRACE4(("VLA_getHostProtocol#Host[%d].protocol=%d\n", hostNo, hostInfo.protocol ));
	return	hostInfo.protocol;
}



/*
 *	@brief	NSJ本体かどうかを確認し、NSJ本体ならNSJ背面CPUボードのHostTableのホスト番号を返す
 *	@param	short&		NSJ本体で、かつ、NSJ背面CPUボードのHostTableのホスト番号が確認できれば、その値を代入
 *		1)	FINSマクロで、内蔵CPU宛てを意味するホスト番号0が指定されている場合、NSJでは254にリダイレクトする
 *		2)	NSJトラブルシュータなどでシステムメニュー画面内で、機能部品の通信アドレスは/fr0/run/omron.hstのホスト番号
 *			によるローカルデバイスアドレスで割付けられているため、背面CPUボード宛てのホスト番号がHostTableのホスト番号
 *			と一致しない状態になり、正常に通信できない。
 *	@return	なし
 */
/// [NSV800] FB/95
void checkNSJ_CPU_host( short& hostNo ){
	static int	isNSJ = 0;

	if ( 0 != hostNo ){
		// ホスト番号補正はホスト番号0の場合のみ
		return;
	}

	if ( 0 == isNSJ ){
		// まだNSJ本体かどうかは未確認
		// RUN稼動中にNSJ本体かどうかは変動することはないため、最初に1回だけ確認すればよい
		isNSJ = getNSJ() ? 1 : -1;
	}
	if ( isNSJ < 0 ){
		// NSJ本体ではない
		return;
	}

	// NSJ本体の場合は、ホスト番号を254に振り替える
	hostNo = nsconst::NSJ_CONTROLLER_ID;
}

/*
 *	@brief	ホスト番号からホストの通信プロトコルがEIPかどうかを返す
 *	@param	int		hostNo		ホスト番号
 *	@return	bool				true: EIPホスト、false: EIPホスト以外
 */
bool VLA_isEipHost( int hostNo ){
	return	configdata::EIP == VLA_getHostProtocol( hostNo );
}


/*
 *	@brief	CPROC宛てにUSERCMDコマンドを送信する
 *	@brief	※FinsUtil.cppに、定数USERCMDや、本ファイルのstaticな msg_com*を渡す関数I/Fも面倒なので、ここに置く。
 *	@param	CHAR*		buf			USERCMDコマンドのコマンドパラメータ部分
 *	@param	int			len			USERCMDコマンドのコマンドパラメータ部分のバイト長
*	@return	int						msg_com->sendData()の戻り値
 */
int sendMsgToCproc_FINS_USERCMD( CHAR* buf, int len ){
	error_code	ec;

	send_buf.inf.kind = USERCMD;
	send_buf.inf.bufSize = len;
	memcpy( send_buf.buf, buf, len );
	ec = msg_com->sendData( &send_buf, (send_buf.inf.bufSize + sizeof(CPROC_MSG)));
	return	ec;
}



/**
 * ﾒｯｾｰｼﾞ通信内容ごとの処理を行う関数
 * @param void  *pHandle \n
 *         I: ﾊﾝﾄﾞﾙのﾎﾟｲﾝﾀｰ
 * @param ULONG ulCmdId \n
 *         I: CMDID
 * @param ULONG ulCmd \n
 *         I: 要求ｺﾏﾝﾄﾞNO
 * @param ULONG ulFunc \n
 *         I: 要求ﾌｧﾝｸｼｮﾝNO
 * @param ULONG ulSeqn \n
 *         I: ｼｰｹﾝｽ番号（VLA_ExSendMsg関数とVLA_ExRecvMsg関数との関連付け）
 * @param CHAR *pcSend \n
 *         I: 要求ﾊﾞｯﾌｧのﾎﾟｲﾝﾀ
 * @param ULONG ulFlags \n
 *         I: 送信ﾌﾗｸﾞ（未使用）
 * @param ULONG ulCmdNum \n
 *         I: コマンド数: 常時モニタ・登録モニタでのコマンド文字列長指定
 *
 * @return int	メッセージより結果\n
 *				   0 : 正常終了\n
 *				  -1 : 不明なメッセージ\n
 *				       ReadSendInSystemMemory関数でエラー\n
 *				   1 : ReadSendInSystemMemory関数で処理未完了
 * @see PNLVLA_SendMsgN()
 * @todo 1. 2003.03.03 [NSV7]ﾏﾙﾁﾍﾞﾝﾀﾞ対応
 * @todo 2. 2009.02.13 [NSV820] 一括書込／読出でリトライ無要求追加（ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送時ﾘﾄﾗｲしない）
 * @note    2006.05.26 [NSV660] NSV6260Eで実装したSPU対応を隠しとして実装しておく
 *
 */
int VLA_ExSendMsg(
					void *pHandle,		// ﾊﾝﾄﾞﾙのﾎﾟｲﾝﾀｰ
					ULONG ulCmId,		// CMID
					ULONG ulCmd,		// ｺﾏﾝﾄﾞNO (要求ｺﾏﾝﾄﾞ)
					ULONG ulFunc,		// ﾌｧﾝｸｼｮﾝNO
					ULONG ulSeqn,		// ｼｰｹﾝｽ番号 
					ULONG ulSNum,		// ﾊﾞｯﾌｧｻｲｽﾞ 
					CHAR *pcSend,		// ﾊﾞｯﾌｧ 
					ULONG ulFlags,		// 送信ﾌﾗｸﾞ
					ULONG ulCmdNum)		//コマンド数
{
	static BOOL bInitComFlg=FALSE;
	CmdInfo.ulReqCmd = ulCmd;		/* 要求ｺﾏﾝﾄﾞNO保管 		*/
	CmdInfo.ulReqFunc= ulFunc;		/* 要求ﾌｧﾝｸｼｮﾝNO保管	*/
	CmdInfo.ulAnsSeqn = ulSeqn;		/* ｼｰｹﾝｽ番号を保管 		*/

	//メッセージ共通
	send_buf.inf.head.type = MSG_TYPE_ANY;
	send_buf.inf.head.callback = NULL;
	send_buf.inf.bufSize = ulSNum;
	memcpy(send_buf.buf, pcSend, ulSNum);
	//プロセスIDセット
	send_buf.inf.proc_ID = ulFlags;
	send_buf.inf.cmd_ID = 0;

	while(msg_com != NULL && msg_com->getTotalMsgNum() == QUEUE_SIZE){
		_SLEEP(RUN_VLA_SENDWAITE);
	}
///test
#if 0
if( pcSend != NULL ){
	debug_dump((char*)pcSend, ulSNum);
}
#endif
	//接続要求
	if( ulCmd == CMD_CONNECT){ //0H
		// 接続要求
		if( ulFunc == FUNC_CONNECT){
			if(bInitComFlg==FALSE) {
				if (msg_com) return CM_FUNCTION_DONE;
				char name[] = RUN_CPROC_Q_NAME;
				msg_com = new CommQueue(name);  ///@todo どこでDeleteする？
				if (!msg_com) return -1;
				msg_com->startComm( toFinsMbox, sizeof(MESSAGE_BUF), ulFlags);
				bInitComFlg = TRUE;
			}
			if (ulFlags == ID_TRENN_FOR_CPROC){
				send_buf.inf.kind = USUALCYCLE;
				msg_com->sendData(&send_buf, (send_buf.inf.bufSize + sizeof(CPROC_MSG)));
			}
		}
		//接続解除
		if(ulFunc == FUNC_DISCONNECT){
			send_buf.inf.kind = DELETEPROC;
			msg_com->sendData(&send_buf, (send_buf.inf.bufSize + sizeof(CPROC_MSG)));
			_SLEEP(RUN_VLA_SENDWAITE);
			CNSPortPermit port;
			port.destroy();
			ConfigData cfg;
			cfg.unlinkDataMod();
			extern void VLA_DisconnectSysMem();
			VLA_DisconnectSysMem();
			msg_com->endComm();
			return CM_FUNCTION_DONE;
		}
		CmdInfo.ulAnsRet = CM_FUNCTION_DONE;
//		return CM_FUNCTION_DONE;
	}
	//モニタ登録
	if (ulCmd == CMD_MONITOR){
		//通常モニタ
		if(ulFunc == FUNC_MONADD1){
			oneCycleFlag = false;  ///@todo 暫定
			send_buf.inf.kind = MONITOR;
			int cnt = setRecvInf(pcSend, ulCmdNum);  //レシーブ情報のセット
			/// 共有メモリにモニタ登録を通知
			send_buf.inf.cmd_ID = mem.regist();
			
#if 0
			TRACE4(("CMD_MONIADD(1)["));
			for (int i=0; i<ulSNum; i++){
				TRACE4(("%02x ", (unsigned char)pcSend[i]));
			}
			TRACE4(("]\n"));
#endif

		}else if(ulFunc == FUNC_MONADD0 ){
			send_buf.inf.kind = USUALMONITOR;
			int cnt = setRecvInf(pcSend, ulCmdNum);  //レシーブ情報のセット
#if 0
			TRACE4(("CMD_MONIADD(0)[%02X%02X", pcSend[0], pcSend[1]));
			for (int i=2; i<ulSNum; i++){
				if ( (i-2) % 24){ TRACE4(("\n")); }
				TRACE4(("%02x ", (unsigned char)pcSend[i]));
			}
			TRACE4(("]\n"));
#endif
		//モニタ開始
		}else if (ulFunc == FUNC_MONSTART){
			send_buf.inf.kind = MONSTART;
		}else if(ulFunc == FUNC_MONSTOP){
			send_buf.inf.kind = MONSTOP;
		//登録コマンド全クリア要求
		}else if( ulFunc == FUNC_MONCLEAR ){
			send_buf.inf.kind = DELETECMD;
			send_buf.inf.cmd_ID = 0;
			///共有メモリをクリアしておく
//			RunResponseBuf mem;
			mem.clear();
		}else if( FUNC_TRENDMONCLEAR == ulFunc ){
			//常時モニタ登録コマンド全クリア要求（基本的には通常モニタと同じ処理。ただしproc_IDが異なるので、CProcではそれで判断している。）
			send_buf.inf.kind = DELETECMD;
			send_buf.inf.cmd_ID = 0;
			///共有メモリをクリアしておく
			mem.clear();
		}else if(FUNC_SBSWCLEAR == ulFunc){
			send_buf.inf.kind = DELETECMD;
			send_buf.inf.cmd_ID = 0;
			mem.clear();
		} else {
			CmdInfo.ulAnsRet = CM_FUNCTION_DONE;
			return CM_FUNCTION_DONE;
		}
	//書込み要求
	} else if (ulCmd == CMD_WRITE) {
		/// WriteCmem
		/// todo 2. [NSV820] ﾘﾄﾗｲなし一括書込要求追加
		if( ulFunc == FUNC_WRITEREQ || ulFunc == FUNC_WRITEREQ_NORETRY) {
			send_buf.inf.kind = WRITECMEM;
			if (ulFunc == FUNC_WRITEREQ_NORETRY){
				send_buf.inf.cmd_ID = RUN_NORETRY_ID;		// ﾘﾄﾗｲ無しｺﾏﾝﾄﾞID
			}else{
				send_buf.inf.cmd_ID = RUN_COMMAND_ID;
			}
		} else if (ulFunc == 0){  //一点書き込み
			extern int getNSBBasic();
			if (getNSBBasic() == 0) return(CM_FUNCTION_DONE);
			send_buf.inf.kind = USERCMD;
		} else {
			//書き込み
			//書き込み要求が溜まりすぎた時は書き込みを送信しない
			if( mem.getQRequestCount() >= QUEUE_SIZE ){
				return CM_FUNCTION_DONE;
			}
			send_buf.inf.kind = WRITE;
		}
#if 0
		TRACE4(("CMD_WRITE: func=%X[", ulFunc ));
		for (int i=0; i<ulSNum; i++){
			TRACE4(("%02x,", (unsigned char)pcSend[i]));
		}
		TRACE4(("]\n"));
#endif
	//読出しマクロ
	}else if (ulCmd == CMD_READ ){
#if 0
		TRACE4(("CMD_READ:func=%X[",ulFunc));
		for (int i=0; i<ulSNum; i++){
			TRACE4(("%02x,", (unsigned char)pcSend[i]));
		}
		TRACE4(("]\n"));
#endif
		/// SPU対応　ﾌｧﾝｸｼｮﾝ番号(0x10:CPROCによる一括読出し／0x11:TrendProcから一括読出し)
		/// todo 2. [NSV820] ﾘﾄﾗｲなし一括読込要求
		if( ulFunc == FUNC_READREQ || ulFunc == FUNC_READREQ_NORETRY ){
			// ulFunc == FUNC_READREQ : RUNからREADCMEM系のマクロによるメモリ読出し。CPROCによる実行
			MON_CONTENS temp;
			
			// todo 3. tempのサイズを超えてmemcpyしていたため修正
//=================================================
//[NSV3 Porting] : copying correct number of bytes
//=================================================
#ifndef _LINUX
			memcpy( &temp, pcSend, sizeof( MON_CONTENS ) );
#else
			memcpy(&temp, pcSend, sizeof(CPROC_MSG) + sizeof(MON_CONTENS) + 2);
#endif
//=======================================================================================
// [NSV3 Porting] : SWAP required to get division of unswapped data
//=======================================================================================
#ifdef _LINUX
			temp.len=SWAPWORD((short)(temp.len));
			CmdInfo.ulReadLen = temp.len / 2;
			CmdInfo.ulReadLen = SWAPWORD((short)(CmdInfo.ulReadLen));
#else
			CmdInfo.ulReadLen = temp.len / 2;
#endif
			send_buf.inf.kind = READ;
			if( ulFunc == FUNC_READREQ_NORETRY ){
				send_buf.inf.cmd_ID = RUN_NORETRY_ID;			// ﾘﾄﾗｲ無しｺﾏﾝﾄﾞID
			} else {
				send_buf.inf.cmd_ID = RUN_COMMAND_ID;
			}
		} else {
			// ulFunc == FUNC_READREQ1: TrendProcからSPUの一括読出し。RUN内でFGW_API実行
			extern short ReadRequest(ULONG ulRNum,char *szBuf);
			MON_CONTENS temp;
			unsigned long  ulRet=CM_FUNCTION_DONE;
			memcpy(&temp, pcSend, sizeof(MON_CONTENS));
			CmdInfo.ulReadLen = temp.len / 2;
			CNSPortPermit permit;  ///NSBS2 STEP2 3225コマンド時の排他制御
			ulRet = ReadRequest(ulSNum, pcSend ) ;
			CmdInfo.ulAnsRet = ulRet;
			return CmdInfo.ulAnsRet;
		}
	// Finsマクロ
	}else if( ulCmd == CMD_SENDRECV ){
		unsigned long  ulRet=CM_FUNCTION_DONE;
		if(ulFunc == FUNC_FINSREQ) {
			/// 処理完了するまでリトライする。
			/// 但しリトライオーバーした場合は、中断し次に呼び出される受信データ確認
			/// 処理でエラーダイアログ表示させる。
			FINS_STRUCT FinsStruct;
			if ( FinsStrToStruct( pcSend, &FinsStruct ) < 0 ) {
				return CM_UNKNOWN_COMMAND;
			}

			// [NSV800] FB/44修正 : CPROC側で行うため不要
			#if 0
			CNSPortPermit permit;  ///NSBS2 STEP2 3225コマンド時の排他制御
			if( 1 == FinsStruct.sSource || 2 == FinsStruct.sSource ){
				permit.prohibit(FinsStruct.sSource);  ///NSBS2 STEP2 3225コマンド時の排他制御
			}
			#endif

			int sBatchRetry=0;
			while(1){
				/// FINSコマンド送信処理実行
				/// 本処理を実行する前にすべての送受信を終えている必要がある。
				ulRet = SendFinsCommand(ulSNum, pcSend,&sBatchRetry);

				TRACE4(("VLA_ExSendMsg SendFinsCommand ret=%d\n", ulRet));

				if ( ulRet != CM_FUNCTION_DONE ){
					/// SendFinsCommand関数から異常が返されたため、受信処理を行わずに返る
					/// FINSコマンド送信異常
					/// レスポンスは、正常レスポンスにしておき受信データ確認時
					/// CmdInfo.ulAnsRetがCM_FUNCTION_DONEでなければ、既に書込み異常処理
					/// の対応しているため受信処理せずに抜けること
					CmdInfo.ulAnsRet = ulRet;
					break;
				} else {
					/// FINSコマンド受信処理実行 todo 1. [NSV7]pHandleﾊﾟﾗﾒｰ追加
					ulRet = ReadFinsCmmmand(pHandle, ulSNum, pcSend,&sBatchRetry);

					TRACE4(("VLA_ExSendMsg ReadFinsCmmmand ret=%d\n", ulRet));

					if( ulRet != CM_FINS_RETRY_ERROR ) {
						/// 処理完了したためループ中断
						CmdInfo.ulAnsRet = ulRet;
						/// FINSレスポンス異常の確認は、受信データ確認で行う
						break;
					}
					/// 異常レスポンスのためリトライ処理実行
				}
			}

			// [NSV800] FB/44修正 : CPROC側で行うため不要
			#if 0
			if( 1 == FinsStruct.sSource || 2 == FinsStruct.sSource ){
				permit.permit(FinsStruct.sSource);  ///NSBS2 STEP2 3225コマンド時の排他制御
			}
			#endif

			return CmdInfo.ulAnsRet;
		}
	}else if(ulCmd == SETCONFIG){// プロセス登録
		char name[] = RUN_CPROC_Q_NAME;
		msg_com = new CommQueue(name);  ///@todo どこでDeleteする？
		if (!msg_com) return -1;
		msg_com->startComm( toFinsMbox, sizeof(MESSAGE_BUF), ulFlags);
		send_buf.inf.kind = (CprocMessage::TO_FINS_MSG_KIND) ulCmd;
		bInitComFlg = TRUE;
	}else if(ulCmd == SBSWCONFIG){//SBSW情報登録モニタスタート
		msg_com->startComm( toFinsMbox, sizeof(MESSAGE_BUF), ulFlags);
		send_buf.inf.kind = (CprocMessage::TO_FINS_MSG_KIND)ulCmd;

	}else if(ulCmd == CMD_TAGCHECK ){
		//タグテーブルの照合/タグアドレス変換処理
		send_buf.inf.kind = CHECKTAG;

	}else if(ulCmd == CMD_USERCMD){
		//CIP通信テスト
		UserCmdMemory	userMem;
		userMem.setUpdateLength(0);
		send_buf.inf.kind = COMMTEST;
		TRACE1(("VLA_ExSendMsg:CMD_USERCMD#COMMTEST# ulCmd=%d -> inf.kind=%d\n", ulCmd, send_buf.inf.kind ));

	}else{
		//その他
		CmdInfo.ulAnsRet = CM_FUNCTION_DONE;
		return  CM_FUNCTION_DONE;
	}
	
#if 0
	TRACE4(("sendData kind=%d,proc_ID=%d,cmd_ID=%d\n",send_buf.inf.kind,send_buf.inf.proc_ID,send_buf.inf.cmd_ID));
	for (int i=0; i<send_buf.inf.bufSize; i++){	TRACE4(("%02x ", (unsigned char)send_buf.buf[i])); }
	TRACE4(("\n"));
#endif

	int ret = msg_com->sendData(&send_buf, (send_buf.inf.bufSize + sizeof(CPROC_MSG)));
	if (ret == 0){
		CmdInfo.ulAnsRet = CM_FUNCTION_DONE;
		ret = CM_FUNCTION_DONE;
	}

	if( send_buf.inf.kind == MONSTOP ){
		//通信プロセス内の優先コマンドが全て終わるまで待つ。
		waitCprocTransaction(send_buf.inf.proc_ID);
	}
	return ret;
}


/**
 * ﾒｯｾｰｼﾞ通信結果を受け取る関数
 * @param void  *pHandle \n
 *         I: ﾊﾝﾄﾞﾙのﾎﾟｲﾝﾀｰ
 * @param ULONG ulCmdId \n
 *         I: CMのID番号（常に0）
 * @param ULONG ulCmd \n
 *         I: 要求ｺﾏﾝﾄﾞNO
 * @param ULONG ulFunc \n
 *         I: 要求機能NO
 * @param ULONG ulSeqn \n
 *         I: ｼｰｹﾝｽ番号（VLA_ExSendMsg関数とVLA_ExRecvMsg関数との関連ずけ）
 * @param CHAR *pcSend \n
 *         I: 受信ﾊﾞｯﾌｧのﾎﾟｲﾝﾀ
 * @param ULONG ulTimeOut \n
 *         I: ﾀｲﾑｱｳﾄ時間（未使用）
 *
 * @return int	メッセージより結果\n
 *				   0 : 正常終了
 *				  -1 : ReceiveRequestData関数で受信エラー\n
 *				  CmdInfo.ulAnsRet : 送信時の結果
 * @todo 1. 2009.02.13 [NSV820] 一括書込／読出でリトライ無要求追加（ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送時ﾘﾄﾗｲしない）
 */
int VLA_ExRecvMsg( 
					void *pHandle,			// ﾊﾝﾄﾞﾙのﾎﾟｲﾝﾀｰ
					ULONG ulCmId,			// CM ID
					ULONG *pulRet,			// 結果
					ULONG *pulSeqn,			// ｼｰｹﾝｽ番号
					ULONG *pulRNum,			// ﾚｽﾎﾟﾝｽﾊﾞｯﾌｧｻｲｽﾞ 
					CHAR *pcSend,			// ﾚｽﾎﾟﾝｽﾊﾞｯﾌｧ 
					ULONG ulTimeOut  )		// ﾀｲﾑｱｳﾄ(使用せず) ==>プロセス番号に使用 Ver6対策
{
	ASSERT((pulRet!=NULL)&&(pulSeqn!=NULL)&&(pulRNum!=NULL));

	*pulRet = CmdInfo.ulAnsRet;				// 結果
	*pulSeqn = CmdInfo.ulAnsSeqn;				// 送信時保管していたｼｰｹﾝｽ番号を返す
	short sRet;

	PPANEL_USER_DLL ppudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_WINDOW pprwGlobal = ppudData->getprwGlobal();
	PPANEL_RUN_GLOBAL pprgGlobal = pprwGlobal->getrunglobal();
	int x;
	short port,sMres,sSres;
	int nCM=0;
	
	/// F032_5072 2002.11.29 mod by S.nakata : 呼び出し元により受信ｺﾏﾝﾄﾞ変更
	switch ( ulCmId ) {
	case CMD_READ:		/// ReadCmemマクロの受信要求
	case CMD_SENDRECV:	/// FINSマクロの受信要求
		if ( ulCmId != CmdInfo.ulReqCmd ){
			/// 要求ｺﾏﾝﾄﾞと内部保持CMDが違う場合、
			/// ﾏｸﾛ通信ｴﾗｰ中にM:N処理により他のﾎﾟｰﾄのﾓﾆﾀしているため、ﾏｸﾛのﾚｽﾎﾟﾝｽは異常で返す
			return -1;
		}
	default:		   /// その他受信時
		break;
	}

	/* 00/10/04
	/// 送信時要求コマンドごとの処理
	*/
	unsigned long cmd = CmdInfo.ulReqCmd;
	switch( cmd ){
	case CMD_CONNECT:				/* 接続要求コマンド 	*/
		/* ﾒｯｾｰｼﾞ受信処理で処理なし */
		switch(CmdInfo.ulReqFunc) {
		case FUNC_VTMEXTEND:
			/* 
			/// SMEM経由のメッセージ通信サポート無しなので
			/// 結果には、CM_NO_CONNECT_APPを入れておく 
			*/

			return CM_FUNCTION_DONE;/* 正常レスポンスとする	*/
		default:
			break;
		}

		return CmdInfo.ulAnsRet;		/* 送信時の結果を返す 	*/

	case CMD_MONITOR:				/* モニター要求 		*/
		/*
		/// 送信時要求ファンクションごとの処理
		*/
		switch(CmdInfo.ulReqFunc) {
		case FUNC_MONCLEAR:			/* 登録内容の全クリア	*/
		case FUNC_TRENDMONCLEAR:	/* 登録内容の全クリア（常時モニタ）	*/
		case FUNC_SBSWCLEAR:		/* 登録内容の全クリア（$SB/$SW）	*/
		case FUNC_MONADD0:			/* 追加登録				*/
		case FUNC_MONADD1:			/* モニタ登録			*/
		case FUNC_MONSTART:			/* モニタ開始			*/
		case FUNC_MONSTOP:			/* モニタ中断			*/
			/* ﾒｯｾｰｼﾞ受信処理で処理なし */
			return CmdInfo.ulAnsRet;	/* 送信時の結果を返す 	*/
		case FUNC_MONREQ:			/* モニタ要求			*/
			/* 以下の処理で受信処理を行う */
			break;
		}

		break;
	case CMD_SENDRECV:		/// コマンド送受信用(Ver3.0用に追加) 400H
		switch(CmdInfo.ulReqFunc) {
		case FUNC_FINSREQ:	/// FINSコマンド送受信(Ver3.0用に追加)
			/* ﾒｯｾｰｼﾞ受信処理で処理なし */
			if ( CmdInfo.ulAnsRet == CM_FUNCTION_DONE ) 	return (0);
			else 										return (-1);
			break;
		}

		break;
	case CMD_READ:				/* 読み出し要求			*/
		/* 一括の読み出しは、以下の処理で受信処理を行う */
//test
//printf("CMD_Read Rcv\n");
//test
		if ( ulCmId != CmdInfo.ulReqCmd ){
			return 0;
		} else {

			/// SPU対応　ﾌｧﾝｸｼｮﾝ番号(0x10:CPROCによる一括読出し／0x12:TrendProcから一括読出し)
			/// todo 1. [NSV820] ﾃﾞﾊﾞｲｽﾃﾞﾃﾞｰﾀ転送時ﾘﾄﾗｲ無要求対応
			if( CmdInfo.ulReqFunc == FUNC_READREQ || CmdInfo.ulReqFunc == FUNC_READREQ_NORETRY){
				ReadMacroDataGet  macroData;
				///通信プロセスがデータをセットするのを待機する(event)
				if( pprgGlobal->geterrorfunction(nCM) != NULL ){
					while(1){
						if(1 == (pprgGlobal->geterrorfunction(nCM))( pHandle, 0, CMD_READ,MACRO_CMD,0,ulTimeOut )) {
							while (macroData.hasResult() == false) _SLEEP(3);
							return -1;
						}
						if (macroData.hasResult() == false){
							_SLEEP(3);
						} else {
							break;
						}
					}
				}
				///データ取得
//=======================================================================================
// [NSV3 Porting] SWAP required for 8792 WORD with longer value of length (workaround for bit and word flag)
//=======================================================================================
#ifndef _LINUX
				*pulRNum = macroData.get(pcSend, (int)CmdInfo.ulReadLen);
#else
				if(g_bit == true)
				{
					*pulRNum = macroData.get(pcSend, (int)SWAPINT(CmdInfo.ulReadLen));
				}else
				{
					*pulRNum = macroData.get(pcSend, (int)CmdInfo.ulReadLen);
				}
#endif
				CmdInfo.ulReadLen = 0;
				if( *pulRNum <= 0 ){
					return (-1);
				}
			} else {
				/// FINSコマンド受信処理実行(TrendProcから一括読出し受信)
				extern ULONG UnpackReceivedData(char *pcSend, ULONG ulRNum );
				*pulRNum = UnpackReceivedData(pcSend,(int)CmdInfo.ulReadLen);
				CmdInfo.ulReadLen = 0;
				if( *pulRNum <= 0 ){
					return (-1);
				}
			}
		}
//test
//		debug_dump(pcSend, *pulRNum);
//test
		return 0;
//test
	case CMD_WRITE:
		if ( ulCmId != CmdInfo.ulReqCmd ){
			return 0;
		}
			/// todo 1. [NSV820] ﾃﾞﾊﾞｲｽﾃﾞﾃﾞｰﾀ転送時ﾘﾄﾗｲ無要求対応
		if( CmdInfo.ulReqFunc == FUNC_WRITEREQ || CmdInfo.ulReqFunc == FUNC_WRITEREQ_NORETRY) {  ///WriteCmemならば
			ReadMacroDataGet  macroData;
			///通信プロセスがデータをセットするのを待機する
			if( pprgGlobal->geterrorfunction(nCM) != NULL ){
				while(1){
					if(1 == (pprgGlobal->geterrorfunction(nCM))( pHandle, 0, CMD_WRITE,MACRO_CMD,0,ulTimeOut )) {
						while (macroData.hasResult() == false) _SLEEP(3);
						return -1;
					}
					if (macroData.hasResult() == false){
						_SLEEP(3);
					} else {
						break;
					}
				}
			}
			return 0;

/*			上のreturn 0;で抜けるので、ここには来ない。
			/// WriteCmemコマンド終了まで待つ
				/// FINS送受信処理時の結果を確認しレスポンスを返す
			if (  CmdInfo.ulAnsRet == CM_FUNCTION_DONE ) {
#ifdef DBGMAC
printf("VLA_ExMemWriteRecvMsg OK\n");
#endif
				return (0);
			} else {
#ifdef DBGMAC
printf("VLA_ExMemWriteRecvMsg NG\n");
#endif
				return (-1);
			}
*/
		}

	case CMD_TAGCHECK:
	default:
		return CmdInfo.ulAnsRet;		/* 送信時の結果を返す 	*/

	case CMD_USERCMD:
		{
			TRACE1(("VLA_ExRecvMsg:CMD_USERCMD#COMMTEST# cmd=%X\n", cmd ));
			UserCmdMemory	userMem;
			///通信プロセスがデータをセットするのを待機する
			while( false == userMem.hasResult() ){
						TRACE1(("VLA_ExRecvMsg:CMD_USERCMD#COMMTEST# userMem.hasResult() is false\n" ));
						_SLEEP(3);
				}

				///データ取得
				int		userCmdRspLen;
			userCmdRspLen = userMem.getUpdateLength();
				TRACE1(("VLA_ExRecvMsg:CMD_USERCMD#COMMTEST# respInfLen=%d\n", userCmdRspLen ));
				userMem.getMessage( (BYTE*)pcSend, userCmdRspLen );

				*pulRNum = userCmdRspLen;
				CmdInfo.ulReadLen = 0;
				if( *pulRNum <= 0 ){
					TRACE1(("VLA_ExRecvMsg:CMD_USERCMD#COMMTEST# recvLen<=0\n" ));
					return -1;
			}
		}
		return 0;

	}
#ifdef NB_V1
	TRACE0(("VLA_ExRecvMsg Start req_flg\n"));
#else
	TRACE0(("VLA_ExRecvMsg Start req_flg=%d\n", read_req_flg1));
#endif
	/// 通常モニター受信処理(内部メモリー含む)

	/**
	NSBS2データ受信処理
	*/
	if( pprgGlobal->geterrorfunction(nCM) != NULL ){
		if(-1 == (pprgGlobal->geterrorfunction(nCM))( pHandle, 0, cmd,CMD_MONITOR,0,ulTimeOut )) { 
			return -1;
		}
	} else {
//		RunResponseBuf mem;
		respCode res;
		bool fret = 0;
		int modeExe = 0;
//		memset(&res,0,sizeof(respCode));
		fret=mem.getError(modeExe, &res, ulTimeOut);
#if 0
		printf("Errror fret=%d,host=%d, %02x%02x%02x%02x, res.cmdType=%d\n",fret,
						res.hostId,
						res.endCode[0],
						res.endCode[1],
						res.endCode[2],
						res.endCode[3],
						res.cmdType);
#endif
		if( fret == true ){
			if( res.endCode[2]&0xF7F != 0 ) {
				return (-1);
			}
		}
	}

	*pulRNum = setRecvData2Buf(pprwGlobal, (unsigned char *)pcSend, ulTimeOut, *pulRNum);
	
#if 0
	printf("readData Num=%d\n",*pulRNum);
	debug_dump(pcSend, *pulRNum);
#endif
#if 0
	for (int i=0; i<*pulRNum; i++){
		printf("0x%02x", (unsigned char)pcSend[i]);
	}
	printf("\n");
#endif

	return 0;
}

/*
//
//  機能     : 通信１サイクル完了フラグ監視
//  
//  機能説明 : 全マップの通信１サイクル完了フラグを監視する
//
//  返り値   : 0以外:通信１サイクル完了フラグが全てONした
*/
int _Chk1CycleFlags(PPANEL_RUN_GLOBAL pprgGlobal)
{
	if( !pprgGlobal ) return -1;
	PANEL_USER_DLL pudData;
	pudData.setprwGlobal(pprgGlobal->getchildrunwindow(0));
	pudData.setprgGlobal(pprgGlobal);
//	if( pprgGlobal->geterrorfunction(0) != NULL ){
//		(pprgGlobal->geterrorfunction(0))(&pudData, 0, 0,CMD_MONITOR,0,0);
//	}
//	RunResponseBuf mem;
	if(true == mem.getTagCmpStartSignal())
	{	// タグ解決処理中
		/// タグ解決中は必ずモニタは止まっている仕様です。
		return (int)true;
	}
	return (int)mem.hasAllResult();
}

/*
//
//  機能     : タグ照合中フラグを落としてCProcに知らせます。
//  
//  機能説明 : タグ照合中フラグをfalseにすることでCProcにタグ照合が
//				終了したことを知らせます。
//
*/
void _ChkResetTagCheckFlags()
{
	mem.setTagCmpStartSignal(false);
}

/*
//
//  機能     : エラーチェック
//  
//  機能説明 : Cproc(通信プロセス)からのエラーを受信しエラー処理を実行する
//             V6では$SB/$SWのエラーが発生した場合に使用する
//  補足     : Run専用
//
*/
void VLA_ExErrorChk(void *pHandle)
{
	PPANEL_USER_DLL ppudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_WINDOW pprwGlobal = ppudData->getprwGlobal();
	PPANEL_RUN_GLOBAL pprgGlobal = pprwGlobal->getrunglobal();

	if( pprgGlobal->geterrorfunction(0) != NULL ){
		(pprgGlobal->geterrorfunction(0))( pHandle, 0, 0,CMD_MONITOR,0,0);
	}
}
