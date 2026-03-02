/** @file
	@brief Finsコマンドクラス・宣言部
*/
#ifndef ___CCOMM_FUNC_H___
#define ___CCOMM_FUNC_H___

#define CCOMMFUNC_URL_TEST 0

#include "CprocCommonInclude.h"

#include "mes_common.h"
#include "nsconst.h"
#include "CFinsMonitorService.h"
#include "CFinsWriteService.h"
#include "ReadMacroService.h"
#include "WriteMacroService.h"
#include "MonitorControl.h"
#include "CNSError.h"
#include "SetConfigService.h"
#include "CFinsCmdDeleteService.h"
#include "CprocUserCmdService.h"	// 2008.02.18 [NSV800] 播戸:CIP-FINSカプセル化対応
#include "CommTestService.h"
#include "SBSWService.h"
#include "CTagService.h"
//#include "FinsResp.h"  //Present in OS9 NOT Required a__

#include "ConfigData.h"
using namespace CprocMessage;
const int SERVICE_TYPE_NUM  = CprocMessage::RESERVE;
//0:プロセス登録(旧データ)、1:プロセス登録(URL)、2:通常モニタ、3：書込み、
//4：読出しマクロ、5：書込みマクロ、6：SBSW開始//7：SBSWモニタ停止、
//8：SBSW設定情報取得(旧データ)、9：SBSW設定情報取得(URL)、10：常時モニタ、
//11：コマンド削除、12：ユーザ指定コマンド文字列送信、13：一括読み出し(URL)、
//14：一括書き込み(URL)、15:常時ログモニタサイクル 16:プロセス削除

/** @class
	@brief 通信処理開始クラス
*/
class CCommFunc{
public:
	/// コンストラクタ
	CCommFunc(){
		for (int i = 0; i < SERVICE_TYPE_NUM; i++)
		{
			service[i] = NULL;
		}
		
		service[CprocMessage::READ		] = new ReadMacroService;		//読出マクロ
		service[CprocMessage::WRITECMEM	] = new WriteMacroService;		//書込マクロ
		service[CprocMessage::MONSTART	] = new StartMonitor;			//SBSW開始
		service[CprocMessage::MONSTOP	] = new StopMonitor;			//SBSW停止
		service[CprocMessage::DELETECMD	] = new CFinsCmdDeleteService;	//コマンド削除
		service[CprocMessage::USERCMD	] = new CprocUserCmdService;	//ユーザ指定コマンド	// 2008.02.18 [NSV800] 播戸:CIP-FINSカプセル化対応
		service[CprocMessage::CHECKTAG	] = new TagService;				//タグ照合
		service[CprocMessage::COMMTEST	] = new CommTestService;		//通信テスト
		initFlag = false;
	}
	
	/// �f�X�g���N�^
	~CCommFunc()
	{
		for (int i = 0; i < SERVICE_TYPE_NUM; i++){
			if( service[i] != NULL ) delete service[i];
		}
	}
	
	/**
		@brief 処理実行用のオブジェクトをセットする
		@param serviceKind [in] メッセージ種別
	*/
	void setObj(TO_FINS_MSG_KIND serviceKind)
	{
	
		if( initFlag == true ){
			return;
		}
		
		if( serviceKind == SETCONFIG )
		{
			service[CprocMessage::SETCONFIG		] = new SetConfigService;
			service[CprocMessage::SBSWCONFIG	] = new SBSWService;
			service[CprocMessage::MONITOR		] = new CFinsNomalMonitorService;
			service[CprocMessage::USUALMONITOR	] = new CFinsUsualMonitorService;
			service[CprocMessage::WRITE			] = new CFinsWriteService;
		}
		initFlag = true;
		return;
	}
	
	/**
		@brief 通信処理の実行
	@param kind [in] メッセージ種別
		@param bufNum [in] アドレス数（未使用）
		@param procID [in] プロセスID
		@param cmdID  [in] コマンドID
		@param pcSend [in] メッセージデータ
	*/
	void exec(TO_FINS_MSG_KIND kind, unsigned long bufNum, int procID, unsigned long cmdID, char *pcSend )
	{
		if (pcSend == NULL){
			bufNum = 0;
		}
		
		if(kind == SETCONFIG)
		{
			setObj(kind);
			///プロセス情報登録
			Thread_Unsuspendable lock;
			CNSError err;
			err.registProc(procID);
		}
		
		///@todo サービスの構成リファクタリング要
		if(kind == USUALCYCLE)
		{
			/// 常時ログモニタ間隔登録
			ConfigData   comConfig;
			comConfig.setUsualInterval(*((int*)pcSend));
			return;
		}
		
		if( kind == DELETEPROC )
		{
			///プロセス情報登録解除現在TrendProcのみ有効
			Thread_Unsuspendable lock;
			CNSError err;
			err.cancelProc(procID);
			return;
		}
		
		if( kind >= SERVICE_TYPE_NUM || NULL == service[kind] )
		{
			///エラー処理
			Thread_Unsuspendable lock;
			CNSError err;
			const BYTE res[RESPCODE_ENDCODE_SIZE] = {0,0,MRES_COM_ERR,0x30, 0x00,0x00,0x00,0x00};	//MRES_COM_ERR==0x26
			err.set(0, res, 0);
			return;
		}
		
		service[kind]->setProcessID(procID);
		service[kind]->setCommandID(cmdID);
		
		if( service[kind]->exec(pcSend, bufNum, kind) < 0 )
		{
			///エラー処理
			Thread_Unsuspendable lock;
			CNSError err;
			const BYTE res[RESPCODE_ENDCODE_SIZE] = {0,0,MRES_COM_ERR,0x31, 0x00,0x00,0x00,0x00};	//MRES_COM_ERR==0x26
			err.set(0, res, 0);
		}
		return;
	}

private:
	CNSService *service[SERVICE_TYPE_NUM];  ///< デバイスサービスオブジェクト
	bool initFlag;  ///<初期化終了フラグ
};

#endif //___CCOMM_FUNC_H___
