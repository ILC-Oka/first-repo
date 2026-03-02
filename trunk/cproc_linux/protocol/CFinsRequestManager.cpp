/** @file
	@brief リクエストオブジェクト管理クラス（インターフェイス）・実装部
*/
#include "CprocCommonInclude.h"

#include "CFinsRequestManager.h"
#include "nsconst.h"
#include "CNSCommon.h"
#include "ConfigData.h"
#include "CFinsRequestFactory.h"
#include "BitWrite.h"
#include "MutexLock.h"
#include "PLCConfig.h"
#include "TagUtl.h"

extern int getCommandFormat( int model, int protocol, int channel, int exclusive, int type, int kind);

using namespace configdata;
using namespace CprocMessage;
using namespace protocolstate;
CNSRequest* CFinsRequestManager::monitorObj[2][MONITOR_OBJTYPE][MAX_MONITOROBJ_NUM] = {NULL}; ///< 通常(index0)/常時モニター(index1)用
CNSRequest* CFinsRequestManager::shmemMonObj[2][MAX_SHMEMOBJ_NUM] = {NULL}; ///< 通常/常時SBSWモニタ用
CNSRequest* CFinsRequestManager::priorObj[PRIOR_OBJTYPE][MAX_PRIOROBJ_NUM] = {NULL}; ///< 優先コマンド
pthread_mutex_t CFinsRequestManager::cmdProtectMutex = PTHREAD_MUTEX_INITIALIZER ; ///< コマンド配列保護用Mutex

/**
	外部変数定義
*/
//CNSPortManager CFinsRequestManager::portMngr;  ///< ポートマネージャーの実体

/** 
	@brief コンストラクタ
*/
CFinsRequestManager::CFinsRequestManager()
{
}

/**
	@brief タグが存在するホストの通信エラーが存在するかを確認
	@param nHostNo [in] ホスト番号
	@return true  エラーが存在
	        false エラーなし、ホストなし
*/
bool IsSignalErrFlg( int nHostNo )
{
	bool bSignalErrFlg = false;
	int nRef = g_TagListUse.GetSignalErrFlg( nHostNo, bSignalErrFlg );
	CIPPORT_DEBUG_PRINT("CFinsRequestManager::selectCmdFormat#1 host(%d) %d,%d\n", nHostNo, nRef, bSignalErrFlg );
	if( nRef == SUCCESS && bSignalErrFlg == true ){
		return true;
	}else{
		return false;
	}
}

inline int getDeviceType(DecodeInf &inf)
{
	///@todo ビット/チャネルの判別方法は今後カスタマイズする必要が出てくるかも
	//デバイスの長さを取得(0:BIT/1:WORD/2:DWORD(現在未使用？))
	return (inf.getTypeLen() == 0) ? configdata::BIT_DEVICE : configdata::CHANNEL_DEVICE;
}

/**
* モニタオブジェクトのインデックスを返す関数である。 \n
* @param	int cmdFormat \n
* 			I:コマンドフォーマット \n
* @return	int \n
*			負の値:エラー \n
*			0以上:モニタオブジェクトのインデックス \n
* @see		getRequestObjAccType() \n
* @todo 1. 	2006.02.27 [NSV660] マルチベンダ(Siemens)対応 \n
* @todo 2. 	2006.03.24 [NSV660] 新温調ユニット(EJ1/E5CN)対応 \n
*/
static int getMonitorObjIndex(int cmdFormat)
{
	for( int i = 0; i < (int)(sizeof( MonitorCmdIndexTable )/sizeof( CMD_INDEX_TABLE )); i++ ){
		if( MonitorCmdIndexTable[i].nFinsCmdNo == cmdFormat ){
			return MonitorCmdIndexTable[i].nIndex;
		}
	}
	
	return -1;
}

/**
* 優先オブジェクトのインデックスを返す関数である。 \n
* @param	int cmdFormat \n
* 			I:コマンドフォーマット \n
* @return	int \n
*			負の値:エラー \n
*			0以上:優先オブジェクトのインデックス \n
* @see		getRequestObjAccType() \n
* @todo 1. 	2006.02.27 [NSV660]マルチベンダ(Siemens)対応 \n
* @todo 2. 	2006.03.24 [NSV660]新温調ユニット(EJ1/E5CN)対応 \n
* @todo 3. 	2007.11.13 [NSV700E]2ワードアドレスのビット書き込み用追加
* @todo 4. 	2008.01.08 [NSV800]処理をテーブルからの取得に変更
*/
static int getPriorObjIndex( int cmdFormat )
{
	for( int i = 0; i < (int)(sizeof( PriorCmdIndexTable )/sizeof( CMD_INDEX_TABLE )); i++ ){
		if( PriorCmdIndexTable[i].nFinsCmdNo == cmdFormat ){
			return PriorCmdIndexTable[i].nIndex;
		}
	}
	return -1;
}

/**
 @brief コマンドオブジェクトの取得
	@param cmdObj [i/o]　指定配列
	@param requestType [in] createするコマンド
	@param maxObjCnt [in] 配列の最大要素数
	@return リクエストオジェクトへのポインタ or NULL
	配列を検索して空いているオブジェクトを探す。なかったら新規に生成する
*/
CNSRequest* CFinsRequestManager::getRequestObj(CNSRequest* cmdObj[], int requestType, int maxObjCnt)
{
	CFinsRequestFactory requestFactory;

	MutexLock  lock(&cmdProtectMutex);
	for(int i = 0; i < maxObjCnt; i++)
	{
		if( NULL == cmdObj[i] ){
			cmdObj[i] = requestFactory.create(requestType);
			return cmdObj[i];
		}
		if(cmdObj[i]->getComMode() == protocolstate::STANDBY){
			return cmdObj[i];
		}
	}
	return NULL;
}

/**
 @brief 使用中のリクエストを破棄モードにする
	@param cmdObj [i/o] 対象リクエスト配列
	@param proc [in] プロセスID
	@param cmdID  [in] コマンドID
	@param maxObjCnt [in] 配列の最大要素数
	@return 0のみ
 破棄モードにされたオブジェクトはスケジューラーでクリアする
*/
int CFinsRequestManager::deleteCmdObj(CNSRequest* cmdObj[], int proc, int cmdID, int maxObjCnt)
{
	for(int i = 0; i < maxObjCnt; i++)
	{
		if( cmdObj[i] == NULL ) continue;
		if( proc == cmdObj[i]->getProcessID()){
			//指定プロセスでコマンドIDが同じもしくはコマンドIDが0の時は
			//オブジェクトのモードを"TRASH(破棄)モード"にする
			if( cmdID == 0 || cmdID == cmdObj[i]->getCommandID() ){
				//使用中で無い時のみ。
				const int state = cmdObj[i]->getComMode();
				if( state != protocolstate::NO_USING &&
					state != protocolstate::STANDBY)
				{
					cmdObj[i]->setComMode( protocolstate::TRASH );
				}
			}
		}
	}
	return 0;
}

/**
	@brief リクエストオブジェクトを消去する
	@param cmdObj [i/o] リクエストオブジェクト
	@param maxObjCnt [in] 最大オジェクト数
	@return 0のみ
*/
int CFinsRequestManager::eraseCmdObj(CNSRequest* cmdObj[], int maxObjCnt)
{
	for(int i = 0; i < maxObjCnt; i++)
	{
		if( cmdObj[i] != NULL ){
			delete cmdObj[i];
			cmdObj[i] = NULL;
		}
	}
	return 0;
}


/**
 @brief コマンド削除(モニターコマンド)(画面切換時)
	@param proc [in] プロセスID
	@param targetCmdID [in] コマンドID
	@return 0のみ
*/
int CFinsRequestManager::deleteMonitorCmd(int proc, unsigned long targetCmdID)
{
	MutexLock  lock(&cmdProtectMutex);
	//通常モニタ用オブジェクト
	for( int i = 0; i < MONITOR_OBJTYPE; i++ )
	{
		// だれもprocの値をチェックしていないので、メモリ破壊の可能性があります
		deleteCmdObj(monitorObj[proc][i], proc, targetCmdID, MAX_MONITOROBJ_NUM);
	}
	//SBSWモニタ用オブジェクト
	deleteCmdObj(shmemMonObj[proc], proc, targetCmdID, MAX_SHMEMOBJ_NUM );
	return 0;
}

/**
 @brief  モニタコマンド以外のコマンドを削除する(常時コマンド以外)(システムメニュー起動時)
          危険！触るな！！
 @param int proc [i/o]
        unsigned long targetCmdID [i/o]
 @return 
*/
int CFinsRequestManager::deletePriorCmd(int proc, unsigned long targetCmdID)
{
	return 0;
}

/**
 @brief リクエストオブジェクトを取得する
	@param kind [in] サービス種別(TO_FINS_MSG_KIND型(mes_common.h))
	@param cmdFormat [in] コマンドフォーマット
	@return リクエストオブジェクト
*/
CNSRequest* CFinsRequestManager::getRequestObjAccType(unsigned long kind, int cmdFormat)
{
	int cmdType = 0, cmdMode = 0;
	CNSRequest* cmdObj = NULL;

	if( CprocMessage::MONITOR == kind || CprocMessage::USUALMONITOR == kind ){
		//通常モニタ
		cmdType = MONITOR_CMD;
		cmdMode = protocolstate::MONITOR;
		int indexCmd = 0;
		if(  CprocMessage::USUALMONITOR == kind  ){
			//常時モニタ
			cmdMode = protocolstate::USUAL;
			indexCmd = 1;
		}
		// 通常ホスト指定
		if( cmdFormat != SHARED_MEM_READ ){
			int indexMon = getMonitorObjIndex(cmdFormat);
			
			if (0 > indexMon) return NULL;
			cmdObj = getRequestObj(monitorObj[indexCmd][indexMon], cmdFormat, MAX_MONITOROBJ_NUM);
		}else{
		//SBSW読出し指定
			cmdObj = getRequestObj(shmemMonObj[indexCmd], cmdFormat,  MAX_SHMEMOBJ_NUM);
		}
	}else if( CprocMessage::CHECKTAG == kind ){
		//タグ照合を書込みと同じ優先処理で行う(PRIOR)
		cmdType = CHECKTAG_CMD;
		cmdMode = protocolstate::PRIOR;
		int indexCmd = 0;
		int indexPrior = getPriorObjIndex(cmdFormat);
		if (0 > indexPrior) return NULL;
		cmdObj = getRequestObj(priorObj[indexPrior], cmdFormat, MAX_PRIOROBJ_NUM);
	}else {
		//優先コマンド
		cmdMode = protocolstate::PRIOR;
		cmdType = MACRO_CMD;
		if( CprocMessage::WRITE == kind ){
			//書込み
			cmdType = WRITE_CMD;
		}else if( CprocMessage::USERCMD == kind ){
			//FreeCmd
			cmdType = USER_CMD;
		}
		int indexPrior = getPriorObjIndex(cmdFormat);
		if (0 > indexPrior) return NULL;
		cmdObj = getRequestObj(priorObj[indexPrior], cmdFormat, MAX_PRIOROBJ_NUM);
		
	}
	if(cmdObj != NULL){
		cmdObj->setCmdType(cmdType);
		cmdObj->setComMode(cmdMode);
	}
	return cmdObj;
}

/**
	@brief 旧データのシリアルホスト選択時にコマンドフォーマットを取得する
	@param inf [in]　デコード情報
	@param requestKind [in]　要求種別(通常読み出し/書き込み/常時読み出し/優先読み出し)
	@return コマンドフォーマット
	Bit書き込みの時はbitWriteEnable関数を使う
*/
int CFinsRequestManager::getRequestTypeCaseOldHost(DecodeInf &inf, int requestKind)
{
	int cmdFormat;
	if( requestKind == READ_REQUEST ){
		cmdFormat = configdata::FINS_0111_0101; //旧Serialホストで、通常モニタはQQ
	}else if(requestKind == PRIOR_READ_REQUEST || requestKind == USUAL_READ_REQUEST){
		if( inf.getIoKind() == 0x01 || inf.getIoKind() == 0x09 ){
			///@todo TU/CUの時は優先読み出ししない！
			cmdFormat = -1;
		}else{
			cmdFormat = configdata::FINS_0101; //旧Serialホストで優先モニタと常時モニタは0101
		}
	}else{
		//ここから書き込み要求
		int bitEnable = (int)bitWriteEnable(
							inf.getHost(),
							(u_int32)inf.getIoKind());
		//BIT指定でBIT書き込みがNGの場合
		if( configdata::BIT_DEVICE == getDeviceType(inf) ){
			if( bitEnable == 0){
				cmdFormat = configdata::FINS_0102_BIT;
			}else{
				cmdFormat = configdata::FINS_2301;
			}
		}else{
			cmdFormat = configdata::FINS_0102;
		}
	}
	return cmdFormat;
}

/**
 @brief コマンドフォーマットを取得する
	@param inf [in]　デコード情報
	@param portType [in]　排他制御あり／なし
	@param kind  [in]　コマンド種別
	@return コマンドフォーマット
	@todo 1. 	2006.02.27 [NSV660] マルチベンダ(Siemens)対応 \n
	@todo 2. 	2006.03.28 [NSV660] 新温調ユニット(EJ1/E5CN)対応 \n
	@todo 3.	2006.06.22 [NSV660] 三菱計算機リンク対応 \n
	@todo 4.	2007.08.22 [NSV700D] 三菱計算機リンク対応 \n
	@todo 5. 	2007.09.26 [NSV800] Rockwell DF1対応 \n
	@todo 6. 	2008.02.18 [NSV800] EIP-FINSカプセル対応
*/
int CFinsRequestManager::selectCmdFormat( DecodeInf &inf, int protocol, int portType, unsigned long kind, bool bAutoRevMode )
{
	int cmdFormat = 0;
	int cmdType = READ_REQUEST;
	
	//EIP,自動復帰あり、通信エラーのときの対応
	if( IsEIPTagAutoRevMode( protocol, bAutoRevMode ) )
	{
		if( IsSignalErrFlg( inf.getHostID() ) )
		{
			cmdFormat = selectCmdFormatEIPTagAutoRevMode( kind );
			if( cmdFormat >= 0 )
			{
				return cmdFormat;
			}
		}
	}

	if( CprocMessage::READ == kind )
	{
		if(inf.getHost() ==  SB_HOST_ID || inf.getHost() == SW_HOST_ID)
		{
			//SBSW指定の時はSBSWMacroに変更
			cmdFormat = SHARED_MEM_READ;
		}
		else if( protocol == configdata::EIP )
		{
			cmdFormat = READ_MACRO_CJ2EIP;
		}
		else
		{
			if( inf.getIoKind() == 0x01 || inf.getIoKind() == 0x09 )
			{
				//TU/CUの時のみ0104で読み出す
				cmdFormat = READ_MACRO_0104;
			}
			else
			{
				// 2006.02.27	todo 1.
				if( IS_SIEMENS_REQUEST( inf.getModel() ) )
				{
					cmdFormat = READ_MACRO_SIEMENS_0101;

				}					
				// todo 2. 2006.03.28	
				// todo 3. 2006.06.22	
				// todo 4. 三菱Q
				// todo 5. DF1
				else if( IS_EXT_REQUEST( inf.getModel() ) )
				{
					cmdFormat = READ_MACRO_EX_0101;
				}
				else
				{
					cmdFormat = READ_MACRO_0101;
				}
				
			}
		}
		
	}
	else if( CprocMessage::USERCMD == kind )
	{
		// 2008.02.18 [NSV800] CIP-FINSカプセル化対応
		if ( protocol == EIP )
		{
			cmdFormat = CIP_FINS_CAPSULE;
		}
		else
		{
			cmdFormat = FINS_FREE_FORMAT;
		}
	}
	else
	{
		if( CprocMessage::WRITE == kind || CprocMessage::WRITECMEM  == kind )
		{
			cmdType = WRITE_REQUEST;
		}
		//ポップアップ優先読み出し
		if (CprocMessage::MONITOR == kind && inf.getPriorMonitorFlg())
		{
			cmdType = PRIOR_READ_REQUEST; //優先読み出し
		}
		else if( CprocMessage::USUALMONITOR == kind )
		{
			//常時ログは0101読み出し
			cmdType = USUAL_READ_REQUEST; //常時読み出し
		}

		//HostTypeが旧式の時はBitWriteEnable等を使用する
		if(  SERIAL_OLD_HOSTTYPE == inf.getModel() )
		{
			cmdFormat = getRequestTypeCaseOldHost(inf, cmdType);
		}
		else if( SYSMAC_PLC == inf.getModel() && cmdType == WRITE_REQUEST && ( inf.getHost() == 1 || inf.getHost() == 2 ) )
		{
			/**
			@todo V6.03暫定 オムロンPLCに対するシリアルの書き込みは
			BitWriteEnable関数を使用する。NS-DがCS1とCVを識別しないこと、
			デコードテーブルとBitWriteEnable関数の結果を同じくするならば
			現時点ではBitWriteEnableを使用するほうがより安全
			*/
			cmdFormat = getRequestTypeCaseOldHost(inf, cmdType);
		}
		else
		{
			cmdFormat = getCommandFormat(inf.getModel(), protocol, inf.getChannelNo(), portType, getDeviceType(inf), cmdType );
//			printf("CFinsRequestManager::selectCmdFormat %d,%d,%d,%d,%d,%d\n", inf.getModel(), protocol, inf.getChannelNo(), portType, getDeviceType(inf), cmdType );
			if (MELSEC_A == inf.getModel())
			{
				if (CprocMessage::MONITOR == kind)
				{
					ConfigData cfg;
					if (cfg.getFx2pifFlag(inf.getHost()))
					{
						cmdFormat = FINS_0101;
					}
				}
			}
		}
	}
	return cmdFormat;
}

/**
	@brief コマンドフォーマットを取得する(EIPタグで自動復帰モード、通信エラーのとき)
	@param kind  [in]　コマンド種別
	@return コマンドフォーマット
*/
int CFinsRequestManager::selectCmdFormatEIPTagAutoRevMode( unsigned long kind )
{
	if( CprocMessage::MONITOR == kind || CprocMessage::USUALMONITOR == kind ){
		CIPPORT_DEBUG_PRINT("CFinsRequestManager::selectCmdFormat#2 CIP_IDENTITY_NORMAL\n" );
		return CIP_IDENTITY_NORMAL;
	}else if( CprocMessage::WRITE == kind || CprocMessage::READ == kind || CprocMessage::WRITECMEM == kind ){
		CIPPORT_DEBUG_PRINT("CFinsRequestManager::selectCmdFormat#2 CIP_IDENTITY_PRIOR\n" );
		return CIP_IDENTITY_PRIOR;
	}else{
		CIPPORT_DEBUG_PRINT("CFinsRequestManager::selectCmdFormat#2 Not Command\n" );
		return -1;
	}
}

/**
	@brief EIPタグ、自動復帰モードかを確認する
	@param inf [in]　デコード情報
	@param protocol [in] プロトコル番号
	@param bAutoRevMode  [in]自動復帰モード
	@return コマンドフォーマット
*/
bool CFinsRequestManager::IsEIPTagAutoRevMode( int protocol, bool bAutoRevMode )
{
	if( bAutoRevMode == true && protocol == configdata::EIP ){
		//自動復帰あり,プロトコルEIPのとき
		return true;
	}else{
		return false;
	}
}

/**
	@biref リクエストオブジェクトの取得
	@param kind [in] コマンド種別
	@param cmdFormat[in] コマンドフォーマット
	@param host[in] ホスト番号
	@return リクエストオブジェクトへのポインタ
*/
CNSRequest* CFinsRequestManager::get( unsigned long kind, int cmdFormat, short host , int portType)
{
	CNSPort *port = NULL;
	if(host !=  SB_HOST_ID && host != SW_HOST_ID ){
		//現在protocol_kindは未使用。。。(FinsGatewayのみ)
		int protocol_kind = 0;
		port = getPort(protocol_kind, host, portType);
	}
	CNSRequest* cmdObj = NULL;
	cmdObj = getRequestObjAccType(kind, cmdFormat);
	if( cmdObj != NULL ){
		cmdObj->setPort(port);
	}
	return cmdObj;
}

/**
	@biref リクエストオブジェクトの取得
	@param inf [in] デコードされた情報
	@param portType[in] ポート識別子
	@param serialFlg[in]コマンド送信時の排他制御の有無
	@param kind[in] コマンド種別
	@return ポートオブジェクトへのポインタ
*/
CNSRequest* CFinsRequestManager::get(DecodeInf &inf, int protocol, int portType, int serialFlg,unsigned long kind, bool bAutoRevMode )
{

	CNSPort *port = NULL;
	if( inf.getHost() !=  SB_HOST_ID && inf.getHost() != SW_HOST_ID ){
		//現在protocol_kindは未使用。。。(FinsGatewayのみ)
		int protocol_kind = 0;
		port = getPort(protocol_kind, inf.getHost(), portType);
	}
//	printf("createRequestBuf#3 %d,%d\n", protocol, serialFlg );
	int cmdFormat = selectCmdFormat(inf, protocol, serialFlg, kind, bAutoRevMode );
	if( cmdFormat < 0 ){
		return NULL;
	}
	
	CNSRequest* cmdObj = NULL;
	cmdObj = getRequestObjAccType(kind, cmdFormat);
	if(cmdObj != NULL){
		cmdObj->setPort(port);
	}	
	return cmdObj;
}

/**
	@brief コマンド一括消去
	@return true/fasel
*/
bool CFinsRequestManager::cmdClear()
{
	MutexLock  lock(&cmdProtectMutex);
	for(int i = 0; i < 2; i++)
	{
		for(int j = 0; j < MONITOR_OBJTYPE; j++)
		{
			eraseCmdObj(monitorObj[i][j], MAX_MONITOROBJ_NUM);
		}
		eraseCmdObj(shmemMonObj[i], MAX_SHMEMOBJ_NUM);
	}
	return true;
}

/**
	@brief リクエストオブジェクトのモード(ステータス)を変更する
	@param cmdObj [i/o] 対象リクエスト配列
	@param maxObjCnt [in] 配列の最大要素数
	@param srcState [in] 変更対象とするオブジェクトのステータス
	@param dstState [in] 変更後のステータス
	@return 0のみ
 破棄モードにされたオブジェクトはスケジューラーでクリアする
*/
static int changeCmdState(CNSRequest* cmdObj[], int maxObjCnt, int srcState, int dstState)
{
	for (int i = 0; i < maxObjCnt; i++)
	{
		if ( cmdObj[i] == NULL ) continue;
		//使用中で無い時のみ。
		if (cmdObj[i]->getComMode() == srcState){
			cmdObj[i]->setComMode( dstState );
		}
	}
	return 0;
}

/**
 @brief リフレッシュ
 通常モニタ用オブジェクトをリフレッシュ(NO_USING → STANDBY)する
*/

void CFinsRequestManager::refreash(int proc)
{
	MutexLock  lock(&cmdProtectMutex);
	//通常モニタ用オブジェクト
	for( int i = 0; i < MONITOR_OBJTYPE; i++ )
	{ 
		changeCmdState(monitorObj[proc][i], MAX_MONITOROBJ_NUM, protocolstate::NO_USING, protocolstate::STANDBY);
	}
	changeCmdState(shmemMonObj[proc], MAX_SHMEMOBJ_NUM, protocolstate::NO_USING, protocolstate::STANDBY);
}

/**
 @brief モニタ停止
 @param なし
 @return  なし
*/
void CFinsRequestManager::stopNomalMonitor()
{
	MutexLock  lock(&cmdProtectMutex);
	//通常モニタ用オブジェクト
	for( int i = 0; i < MONITOR_OBJTYPE; i++ )
	{ 
		for (int j = 0; j < MAX_MONITOROBJ_NUM; j++)
		{
			if ( monitorObj[0][i][j] == NULL ) continue;
			if ( monitorObj[0][i][j]->getHostInfo().getHostNo() == 0 ) continue;
			//使用中で無い時のみ。
			if (monitorObj[0][i][j]->getComMode() == protocolstate::MONITOR){
				monitorObj[0][i][j]->setComMode( protocolstate::STOP );
			}
		}
	}
}

/**
 @brief モニタ再開
 @param なし
 @return  なし
*/
void CFinsRequestManager::restartNomalMonitor()
{
	MutexLock  lock(&cmdProtectMutex);

	//通常モニタ用オブジェクト
	for( int i = 0; i < MONITOR_OBJTYPE; i++ )
	{
		changeCmdState(monitorObj[0][i], MAX_MONITOROBJ_NUM, protocolstate::STOP, protocolstate::MONITOR);
	}
}

/**
 @brief 常時モニタ停止
 @param なし
 @return  なし
*/
void CFinsRequestManager::stopUsualMonitor()
{
	//常時モニタ用オブジェクト
	for( int i = 0; i < MONITOR_OBJTYPE; i++ )
	{ 
		changeCmdState(monitorObj[1][i], MAX_MONITOROBJ_NUM, protocolstate::USUAL, protocolstate::STOP);
	}
}

/**
 @brief 常時モニタ再開(スケジューリング遅延解除)
 @param なし
 @return  なし
*/
void CFinsRequestManager::restartUsualMonitor()
{
	//常時ログのモニタ間隔は開始時にRunから渡されてくる
	ConfigData cfg;
	int comCycle = cfg.getUsualInterval();
	//常時モニタ用オブジェクト
	for( int i = 0; i < MONITOR_OBJTYPE; i++ )
	{
		for (int j = 0; j < MAX_MONITOROBJ_NUM; j++)
		{
			if (NULL != monitorObj[1][i][j])
				monitorObj[1][i][j]->setComCycle(comCycle);
		}
		changeCmdState(monitorObj[1][i], MAX_MONITOROBJ_NUM, protocolstate::STOP, protocolstate::USUAL);
	}
}

/**
 @brief 常時モニタ低速モード
 @param なし
 @return  なし
*/
void CFinsRequestManager::slowUsualMonitor(void)
{
	//常時モニタ用オブジェクト
	for( int i = 0; i < MONITOR_OBJTYPE; i++ )
	{ 
		for (int j = 0; j < MAX_MONITOROBJ_NUM; j++)
		{
			if (NULL != monitorObj[1][i][j])
				monitorObj[1][i][j]->setComCycle(400);
		}
	}
}

/**
 @brief 優先モニタチャネルの登録
	@param hostID [in] ホスト番号
	@param chnlData [in] モニタ対象チャネルデータ
	@return true/false
*/
bool CFinsRequestManager::setPriorMonitorChnl(int hostID, BYTE* chnlData)
{
	MutexLock  lock(&cmdProtectMutex);
	//通常モニタオブジェクトを検索
	for( int i = 0; i < MONITOR_OBJTYPE; i++ ){
		for (int j = 0; j < MAX_MONITOROBJ_NUM; j++){
			if (NULL != monitorObj[0][i][j]){
				const int state = monitorObj[0][i][j]->getComMode();
				//未使用モードと破棄モードのオブジェクトには登録しない
				if(state != protocolstate::NO_USING &&
					state != protocolstate::TRASH &&
					state != protocolstate::STANDBY)
				{
					const int sts = monitorObj[0][i][j]->getComMode();
					monitorObj[0][i][j]->setComMode(protocolstate::PRIOR);
					bool ret = monitorObj[0][i][j]->setCmdOrderChangeRequest(hostID, chnlData);
					monitorObj[0][i][j]->setComMode(sts);
					return ret;
				}
			}
		}
	}
	return false;
}

/**
	@brief 書き込みデータの共有メモリへの反映
*/
bool CFinsRequestManager::setWriteResponseData(BYTE buf[], const short data[], int dataNum, short host)
{
	bool ret = true;
	MutexLock  lock(&cmdProtectMutex);
	for( int i = 0; i < MONITOR_OBJTYPE; i++ ){
		for (int j = 0; j < MAX_MONITOROBJ_NUM; j++){
			if (NULL != monitorObj[0][i][j]){
				//未使用モードと破棄モードのオブジェクトには登録しない
				const int state = monitorObj[0][i][j]->getComMode();
				if( state != protocolstate::NO_USING &&
					state != protocolstate::TRASH &&
					state != protocolstate::STANDBY)
				{
					if (monitorObj[0][i][j]->getHostInfo().getHostNo() == host){
						const int sts = monitorObj[0][i][j]->getComMode();
						monitorObj[0][i][j]->setComMode(protocolstate::MONITOR);
						ret = monitorObj[0][i][j]->setWriteResponseData(buf, data, dataNum);
						monitorObj[0][i][j]->setComMode(sts);
					}
				}
			}
		}
	}

	return ret;
}

/**
	@brief 書き込みデータ(Bit)の共有メモリへの反映
*/
bool CFinsRequestManager::setWriteResponseBit(BYTE buf[], const short data[], int dataNum, short host)
{
	MutexLock  lock(&cmdProtectMutex);
	bool ret = true;
	for( int i = 0; i < MONITOR_OBJTYPE; i++ ){
		for (int j = 0; j < MAX_MONITOROBJ_NUM; j++){
			if (NULL != monitorObj[0][i][j]){
				//未使用モードと破棄モードのオブジェクトには登録しない
				const int state = monitorObj[0][i][j]->getComMode();
				if( state != protocolstate::NO_USING &&
					state != protocolstate::TRASH &&
					state != protocolstate::STANDBY)
				{
					if (monitorObj[0][i][j]->getHostInfo().getHostNo() == host){
						const int sts = monitorObj[0][i][j]->getComMode();
						monitorObj[0][i][j]->setComMode(protocolstate::MONITOR);
						ret = monitorObj[0][i][j]->setWriteResponseBit(buf, data, dataNum);
						monitorObj[0][i][j]->setComMode(sts);
					}
				}
			}
		}
	}

	return ret;
}

