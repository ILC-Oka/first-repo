/** @file
	@brief プロトコルレイヤ・リクエストクラスのインターフェイス
*/

#ifndef  __CNS_REQUEST_H__
#define  __CNS_REQUEST_H__

#include "nsconst.h"
#include "CNSPort.h"
#include "CNSError.h"
#include "AddressDataType.h"
#include "CBinBuff.h"

using namespace protocolstate;
using namespace configdata;

/** @class
	@プロトコルレイヤ・リクエストクラスのインターフェイス
*/
class CNSRequest {
public:
	/// コンストラクタ
	CNSRequest() : commandMode(protocolstate::STANDBY),
					cmdType(configdata::OTHER),
					proc_ID(-1),
					commandID(-1),
					monitorID(-1),
					tagFlag(0)
		{
			// 2010.02.25	[NSV840]NEX-NJ対応
			memset(AddressTag, 0x00, sizeof(AddressTag));
		}
	/// デストラクタ
	virtual ~CNSRequest(){}
	/// コマンド実行の可/不可チェック
	virtual bool canRun() = 0;
	/// コマンド実行
	virtual bool call() = 0;
	/// コマンド実行
	virtual bool call(CNSRequest* request) = 0;
	/// 送信コマンド情報のセット
	virtual bool setData(const BYTE* _data, int len, AddressDataType& regData) = 0;
	/// 優先処理対象アドレスとそれ以外のアドレスのセット
	virtual bool setOptimizedData(CBinBuff* priorInf, CBinBuff* nomalInf, CBinBuff* dwordInf) = 0;
	/// 自オブジェクトの持つデータのクリア
	virtual void clear(){
		port = NULL;
		cmdType = configdata::OTHER;
		proc_ID = -1;
		commandID = -1;
		monitorID = -1;
		tagFlag = 0;
		if (commandMode == protocolstate::TRASH){
			commandMode = protocolstate::NO_USING;
		} else {
			commandMode = protocolstate::STANDBY;
		}
	}
	/// ポートオブジェクトのセット
	virtual void setPort(CNSPort * _port) {port = _port;}
	/// ポートオブジェクトの取得
	virtual CNSPort *getPort() const { return port; }
	/// コマンド種別を設定
	virtual void  setCmdType(int _type){ cmdType = _type;}
	/// コマンド種別の取得
	virtual int  getCmdType() const {return cmdType;}
	/// 登録アドレス情報を取得する
	virtual PLCConfig &getHostInfo() { return hostData; }
	/// ホスト登録情報をセットする
	virtual void setHostInfo(PLCConfig &_hostInfo){hostData = _hostInfo;}
	/// コマンド投入順序の変更要求をセット
	virtual bool setCmdOrderChangeRequest(int hostId, BYTE* chnlData) = 0;
	/// モニター識別子をセットする
	virtual void setMonitorID(short _id){monitorID = _id;}
	/// モニター識別子を取得する
	virtual short getMonitorID() const {return monitorID;}
	/// 書き込みデータをレスポンスバッファにセット
	virtual bool setWriteResponseData(BYTE buf[], const short data[], int dataNum) = 0;
	/// 書き込みデータ(Bit)をレスポンスバッファにセット
	virtual bool setWriteResponseBit(BYTE buf[], const short data[], int dataNum) = 0;
	/// モニタ周期の変更
	void setComCycle(int cycle){hostData.setComCycle(cycle);}
	/// コマンドモードのセット
	void setComMode(int mode){commandMode = mode;}
	/// コマンドモードの取得
	int  getComMode() const {return commandMode;}
	/// プロセス識別IDをセットする
	void  setProcessID(int _pid){proc_ID = _pid;}
	/// プロセス識別IDを取得する
	int  getProcessID() const {return proc_ID;}
	/// コマンドIDをセットする
	void  setCommandID(int _cmdid){commandID = _cmdid;}
	/// コマンドIDを取得する
	int  getCommandID() const {return commandID;}
	/// タグ情報フラグをセットする。
	void  setTagInfo(int _tagFlag){tagFlag |= _tagFlag;}
	/// タグ情報フラグを取得する
	int  getTagInfo() const {return tagFlag;}

	//[NSV840]NEX-NJ対応  エラーダイアログにタグ名を表示させる
	void getAddressTag(BYTE *cmd){
		//VM情報もしくはFINSフォーマットアドレス情報
		memcpy( cmd, AddressTag, sizeof(AddressTag));
	}
	void setAddressTag(BYTE *cmd,int size){
		//VM情報もしくはFINSフォーマットアドレス情報
		memcpy( AddressTag, cmd, size);
	}

private:
	CNSPort *port;  ///< ポートオブジェクトへのポインタ
	int commandMode;  ///< コマンドモード（PROTOCOL_OBJ_STATE型データ）
	int cmdType;   ///< コマンド種別(MONITOR/WRITE/MACRO/SB･SW/OTHER)
	PLCConfig  hostData;   ///< ホスト登録情報
	int proc_ID;  ///< プロセス識別ID
#ifdef _LINUX	
	long commandID;  ///< コマンドID
#else
	unsigned long commandID;  ///< コマンドID
#endif
	short monitorID;  ///< モニターID(非モニタの場合は-1)
	int tagFlag;	///< タグ情報フラグ
	BYTE AddressTag[RESPCODE_ADDRESS_SIZE];	///<NEX/CJ2のタグ通信の場合のみVM、NEXのCJ互換エリア/CJ2のアドレス通信の場合はFINSフォーマット

};
#endif //__CNSREQUEST_H__
