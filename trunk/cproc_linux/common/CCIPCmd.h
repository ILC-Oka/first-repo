/** @file
	@brief CIPコマンドクラス・宣言部
*/
#ifndef ___CCIPCMD_H___
#define ___CCIPCMD_H___

#include "CCIPHandleManager.h"
#include "PLCConfig.h"

/**
	定数定義（エラー値）
*/
/** @class
	@brief CIPコマンドクラス
*/
class CCIPCmd{
public:
	/// コンストラクタ
	CCIPCmd();
	/// デストラクタ
	~CCIPCmd(){};
	int send( const BYTE* sendBuf, int size, DWORD send_messageID, BYTE localErrorCode[CIPCORE_LOCALERRORSIZE] );
	int receive(BYTE *recBuf, int size, DWORD& recv_messageID, BYTE localErrorCode[CIPCORE_LOCALERRORSIZE] );
	int cancel();

	int catchHandle( int nHostNo );
	int catchExplicitParam( PLCConfig& hostInf, BYTE localErrorCode[CIPCORE_LOCALERRORSIZE] );
	void releaseExplicitParam();
	void closeExplicitParam();

private:
	static CCIPHandleManager handleManager;	///< CIPハンドルマネージャー￥
	CIPAppHandle 			cipHandle;			///< CIPハンドル
	CIPAppExplicitParam		explicitParam;
	int						nHostNo;			///< ホスト番号
	int						nTimeoutMilisec;	///< タイムアウト時間
	
	DWORD					dwMessageID;		///< 送信ID
};

#endif //___CCIPCMD_H___
