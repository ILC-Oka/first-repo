/** @file
	@brief メッセージ通信用定義：CIP通信テスト用、CIP-FINSカプセル化用
	@brief (Run⇔Cprocプロセス間通信I/F)
*/
#ifndef ___CPROCCOMMTEST_MSG_H___
#define ___CPROCCOMMTEST_MSG_H___

#include "CprocInfoSegments.h"
#include "nsconst.h"
///////////////////////////////////////////////////////////////////////////
///	送信メッセージ用クラス：	CprocCommTestCmd
///	応答メッセージ用クラス：	CprocCommTestRsp

/**
	@brief CIP通信テスト送信パラメータ用クラス・宣言部
*/
typedef struct _CPROC_COMMTEST{
	int			msgLen;			///< メッセージ文字列のバイト数
	int			nTimeOut;		///< 受信タイムアウト時間の設定値(ミリ秒単位)
	DWORD		nSid;			///< メッセージのシリアルID
} CPROC_COMMTEST;

class CprocCommTestCmd : CprocInfoSegments{
private:
	CPROC_COMMTEST*	infp;
	const int	cRoutePathMaxLen = 256 + 4;

public:
	const int	infMaxSize = nsconst::RECEIVE_BUF_SIZE;
	const int	infMinSize = sizeof(CPROC_COMMTEST);

		//コンストラクタ
	CprocCommTestCmd(char* bufp);

	// パラメータ入出力
	void  setCmndLen( int cmndLen );
	int   getCmndLen(void);
	void  setTimeOut( int nTimeOut );
	int   getTimeOut(void);
	void  setSID( int nSid );
	int   getSID(void);

	// セグメント情報の読出/書込
	void  setRoutePath( char* path );
	char* getRoutePath(void);
	void  setCommand( char* cmd, int len );
	char* getCommand(void);

	// メッセージバイト長(全セグメントサイズの和)
	int  getSize();

	//デストラクタ
	~CprocCommTestCmd(){}
};


/**
	@brief CIP通信テスト受信パラメータ用クラス・宣言部
*/
class CprocCommTestRsp : CprocInfoSegments {
private:
	CPROC_COMMTEST*	infp;

public:
	const int	infMaxSize = nsconst::RECEIVE_BUF_SIZE;
	const int	infMinSize = sizeof(CPROC_COMMTEST);

	
	//コンストラクタ
	CprocCommTestRsp(char* bufp);

	// パラメータ入出力
	void  setRespLen( int respLen );
	int   getRespLen(void);
	void  setSID( int nSid );
	int   getSID(void);

	// セグメント情報の読出/書込
	void  setResponse( char* rsp, int len );
	char* getResponse(void);

	// メッセージバイト長(全セグメントサイズの和)
	int  getSize();

	//デストラクタ
	~CprocCommTestRsp(){}
};

#endif	//___CPROCCOMMTEST_MSG_H___
