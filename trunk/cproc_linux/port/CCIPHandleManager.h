/** @file
	@brief  CIPハンドル受け渡し管理クラス・宣言部
*/
#ifndef __CCIP_HANDLE_MANAGER_H__
#define __CCIP_HANDLE_MANAGER_H__

#include "cipcoreapi.h"
#include "PLCConfig.h"
#include "ccipcommon.h"

/**
	定数定義
*/
const  int  CIP_MAXHANDLENUM = 8;		///< UCMM+CLASS3最大PARAM数
const  int  CIP_MAX_HOST = 101;			///< 最大ホスト数

/** @class
	@brief メッセージオブジェクト受け渡し用キュークラス
	扱えるCIPハンドルに限りがあるので、必要に応じて空きハンドルを渡す
	（ホスト単位でCIPハンドルを取得できない）
*/
class CCIPHandleManager{
public:
	/// コンストラクタ
	CCIPHandleManager();
	/// デストラクタ
	virtual ~CCIPHandleManager();

	CIPAppHandle   		GetHandle( int nHostNo );
	CIPAppExplicitParam GetExplicitParam( PLCConfig& hostInf, BYTE localErrorCode[CIPCORE_LOCALERRORSIZE] );
	void CloseExplicitParam( int nHostNo, BYTE localErrorCode[CIPCORE_LOCALERRORSIZE] );

	void SetUsedFlag( int nHostNo );
	void SetUnUsedFlag( int nHostNo );
	void SetUseWaitFlag( int nHostNo );

private:
	CIPAppHandle 		cipNew();
	void 				cipDelete( int nListNo );
	CIPAppExplicitParam	GetParam(int nHostNo);
	void				SetParam(int nHostNo, int nType, CIPAppExplicitParam param );
	void				ResetParam(int nHostNo );
	
	int   				ClosedHost( int nHostNo );
	int					CanCloseHostListNo();
	int   				SerchHostListNo();
	int   				SerchHostNo( int nListNo );

	CIPAppExplicitParam openConnection( PLCConfig& hostInf, BYTE localErrorCode[CIPCORE_LOCALERRORSIZE] );
	bool 	closeConnection( CIPAppHandle cipHandle, CIPAppExplicitParam explicitParam, BYTE localErrorCode[CIPCORE_LOCALERRORSIZE] );

	bool				SetRoutePath( char* cip_Path, char *recBuf, char &size );

private:
	CIPAppHandle   		m_cipHandle[CIP_MAXHANDLENUM];
	CIPAppExplicitParam	m_explicitParamList[CIP_MAXHANDLENUM];
	BYTE				m_bUsedList[CIP_MAXHANDLENUM];
 	BYTE				m_bHostList[CIP_MAX_HOST];
};



#endif //__CCIP_HANDLE_MANAGER_H__
