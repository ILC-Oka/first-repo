/** @file
	@brief  CIPハンドル受け渡し用キュークラス・実装部
*/
#include "CprocCommonInclude.h"

#include  "CCIPHandleManager.h"
#include  "MutexLock.h"
#include  "ccipcommon.h"

//bUsedListのビット指定
#define SETBIT_UCMM 		0x01		//CIPExplicitType.CIPExplicitType_UCMMと同じ値
#define SETBIT_CLASS3		0x02		//CIPExplicitType.CIPExplicitType_CLASS3と同じ値
#define SETBIT_USEWAIT		0x04		//通信開始準備中
#define SETBIT_USED			0x08		//現在通信中
#define SETBIT_USEXOR		0x03		//通信開始準備中/使用中フラグをリセットするためのフィルター

#define SETBIT_USEFILTER	0x0C		//使用中かを確認するためのフィルター

#define	NO_CLOSEHOST	-1			//ホストをクローズしない
#define NOT_CLOSEHOST	-2			//クローズするホストが存在しない

//CIPAppHandleのエラー値
#define HANDLE_NOTNEW			-1	//CIPHANDLE未生成

#define NOT_HOSTNO		0xFF		//割り付けられていないホスト番号
/**
	外部変数宣言
*/
static pthread_mutex_t cipUsedMutex = PTHREAD_MUTEX_INITIALIZER; ///< CIPハンドル取得時のmutex変数
static pthread_mutex_t cipHandleMutex = PTHREAD_MUTEX_INITIALIZER; ///< CIPハンドル取得時のmutex変数

/** 
	@brief  コンストラクタ
	@return 
*/
CCIPHandleManager::CCIPHandleManager()
{
	memset( m_explicitParamList, 0xFFFFFFFF, sizeof(CIPAppExplicitParam)*CIP_MAXHANDLENUM );
	memset( m_cipHandle, -1, sizeof(CIPAppHandle)*CIP_MAXHANDLENUM );
	memset( m_bUsedList, 0x00, sizeof(BYTE)*CIP_MAXHANDLENUM );
	memset( m_bHostList, (BYTE)NOT_HOSTNO, sizeof(BYTE)*CIP_MAX_HOST );
}

/** 
	@brief  デストラクタ
	@return 
*/
CCIPHandleManager::~CCIPHandleManager()
{
	int i;
	//コネクションのクローズ処理
	for( i = 0; i < CIP_MAXHANDLENUM; i++){
		if( m_explicitParamList[i] != 0xFFFFFFFF ){
			BYTE localErrorCode[CIPCORE_LOCALERRORSIZE];
			memset(localErrorCode, 0x0, sizeof(CIPCORE_LOCALERRORSIZE));
			closeConnection( m_cipHandle[i], m_explicitParamList[i], localErrorCode );
		}
	}
	//アプリケーションハンドルの解放
	for( i = 0; i < CIP_MAXHANDLENUM; i++ ){
		cipDelete( i );
	}
}

/** 
	@brief  CIPCoreのハンドル生成
	@return CIPハンドル
	[2008/1/15][CJ2対応EIP対応][植田]
*/
CIPAppHandle CCIPHandleManager::cipNew(void)
{
	CIPApp_cipcoreVersion version;
	version.major = CIPCORE_MAJOR_REVISION;
	version.minor = CIPCORE_MINOR_REVISION;
	return   CIPApp_new( "ns_client", &version );
}

/** 
	@brief  CIPCoreのハンドル削除
	@param  nListNo [in] ハンドルのリスト番号
	@return CIPハンドル
	[2008/1/16][CJ2対応EIP対応][植田]
*/
void CCIPHandleManager::cipDelete( int nListNo )
{
	if( nListNo < 0 || m_cipHandle[nListNo] < 0 ){
		return;
	}

	CIPApp_delete( m_cipHandle[nListNo] );
}

/** 
	@brief  CIPハンドル取得
	@param  nHostNo [in] ホスト番号
	@return CIPハンドル
	[2008/1/15][CJ2対応EIP対応][植田]
*/
CIPAppHandle   CCIPHandleManager::GetHandle( int nHostNo )
{
	MutexLock mutex(&cipHandleMutex);
	
	int nListNo = m_bHostList[nHostNo];

	if( nListNo == NOT_HOSTNO ){
		nListNo = SerchHostListNo();
		//空きcipHandleが存在する/しないを判定する
		if( nListNo >= 0 ){
			//空きが存在する。
			m_bHostList[nHostNo] = (BYTE)nListNo;
		}else{
			//使用していないハンドルをクローズする。
			nListNo = ClosedHost( nHostNo );
		}
	}

	SetUseWaitFlag( nHostNo );
	if( m_cipHandle[nListNo] < 0 ){
		CIPPORT_DEBUG_PRINT("CCIPHandleManager::GetHandle cipNew hostNo(%d)\n", nHostNo );
		m_cipHandle[nListNo] = cipNew();
	}
	return m_cipHandle[nListNo];
}

/** 
	@brief  使用していないハンドルをクローズする。
	@param  nHostNo [in] ホスト番号
	@return CIPハンドル
	[2008/1/15][CJ2対応EIP対応][植田]
*/
int   CCIPHandleManager::ClosedHost( int nHostNo )
{
	int nListNo = NOT_HOSTNO;

	for(;;){
		//使っていないnHostListを取得する
		nListNo = CanCloseHostListNo();
		CIPPORT_DEBUG_PRINT("CCIPHandleManager::GetHandle CanCloseHostListNo nHostNo %d ListNo, ClosedListNo %d\n", nHostNo, m_bHostList[nHostNo], nListNo );
		if ( nListNo >= 0 ){
			CIPPORT_DEBUG_PRINT("CCIPHandleManager::GetHandle closeConnection\n" );
			BYTE localErrorCode[CIPCORE_LOCALERRORSIZE];
			memset(localErrorCode, 0x0, sizeof(CIPCORE_LOCALERRORSIZE));
			closeConnection( m_cipHandle[ nListNo ], m_explicitParamList[nListNo], localErrorCode );

			//クローズしたホスト番号を取得する。
			int nPreHostNo = SerchHostNo( nListNo );
			CIPPORT_DEBUG_PRINT("nPreHostNo %d\n", nPreHostNo );
			//クローズ処理したホストを初期化する。
			ResetParam( nPreHostNo );

			//新たにオープンするホスト番号に割り付ける。
			m_bHostList[nHostNo] = (BYTE)nListNo;
			_SLEEP(5);
			break;
		}else{
			_SLEEP(5);
		}
	}
	
	return nListNo;
}

/** 
	@brief  空きハンドル/MessageParamの取得
	@return 空き番号/ NOT_CLOSEHOST 空いていない
	[2008/1/15][CJ2対応EIP対応][植田]
*/
int   CCIPHandleManager::SerchHostListNo()
{
	MutexLock mutex(&cipUsedMutex);
	for( int i = 0; i < CIP_MAXHANDLENUM; i++ ){
		if( ( m_cipHandle[i] == HANDLE_NOTNEW ) ||
		   ( m_cipHandle[i] != HANDLE_NOTNEW
		   	&& m_explicitParamList[i] == 0xFFFFFFFF
		   	&& ( m_bUsedList[i]&(BYTE)SETBIT_USEFILTER ) == 0 ) ){
				CIPPORT_DEBUG_PRINT("SerchHostListNo %d\n", i );
			return i;
		}
	}
	return NOT_CLOSEHOST;
}

int   CCIPHandleManager::SerchHostNo( int nListNo )
{
	int nHostNo = 0;
	for( int i = 0; i < CIP_MAX_HOST; i++ ){
		if( m_bHostList[i] == nListNo ){
			nHostNo = i;
			break;
		}
	}
	return nHostNo;
}

/** 
	@brief  ExplicitParamの取得
	@param  nHostNo [in] ホスト番号
	@return CIPハンドル
	[2008/1/15][CJ2対応EIP対応][植田]
*/
CIPAppExplicitParam   CCIPHandleManager::GetParam( int nHostNo )
{
	if( nHostNo >= CIP_MAX_HOST ){
		return -1;
	}
 
#if 0
	//-------------------------------------------
	//確認用
	CIPPORT_DEBUG_PRINT("nHostList = " );
	for( int i = 0; i < 10; i++ ){
		CIPPORT_DEBUG_PRINT("%d ",m_bHostList[i] );
	}
	CIPPORT_DEBUG_PRINT("\n");

	for( int i = 0; i < CIP_MAXHANDLENUM; i++ ){
		CIPPORT_DEBUG_PRINT("GetParam:%02d : (%08x) (%08x) (%x)\n", i, m_cipHandle[i], m_explicitParamList[i], m_bUsedList[i] );
	}
	CIPPORT_DEBUG_PRINT("\n");
	//-------------------------------------------
#endif
	
	MutexLock mutex(&cipUsedMutex);
	return  m_explicitParamList[ m_bHostList[nHostNo] ];
}

/** 
	@brief ExplicitParamをParamListにセットする
	@param nHostNo [in] ホスト番号
	@param nType   [in] コネクション方式（UCMM,class3)
	@param param   [in] ExplicitParam
	@return none
	[2008/1/15][CJ2対応EIP対応][植田]
*/
void CCIPHandleManager::SetParam( int nHostNo, int nType, CIPAppExplicitParam param )
{
	if( nHostNo < 0 || m_bHostList[nHostNo] < 0 ){
		return;
	}

	MutexLock mutex(&cipUsedMutex);
	m_explicitParamList[ m_bHostList[nHostNo] ] = (DWORD)param;
	if( nType == CIPExplicitType_CLASS3 ){
		m_bUsedList[ m_bHostList[nHostNo] ] |= (BYTE)SETBIT_CLASS3;
	}else{
		m_bUsedList[ m_bHostList[nHostNo] ] |= (BYTE)SETBIT_UCMM;
	}
}

/** 
	@brief ホストごとのParamListの値をリセットする
	@param nHostNo [in] ホスト番号
	@return 
	[2008/1/15][CJ2対応EIP対応][植田]
*/
void CCIPHandleManager::ResetParam( int nHostNo )
{
	MutexLock mutex(&cipUsedMutex);

	if( nHostNo < 0 || m_bHostList[nHostNo] < 0 || m_bHostList[nHostNo] >= CIP_MAXHANDLENUM){
		return;
	}

	CIPPORT_DEBUG_PRINT("ResetParam host:%d %d\n", nHostNo, m_bHostList[nHostNo] );
	m_explicitParamList[ m_bHostList[nHostNo] ] = 0xFFFFFFFF;
	m_bUsedList[ m_bHostList[nHostNo] ] = (BYTE)0x00;
	m_bHostList[nHostNo] = (BYTE)NOT_HOSTNO;
}

/** 
	@brief 使用していないハンドルのリスト番号の取得
	@return none
	[2008/1/15][CJ2対応EIP対応][植田]q
*/
int CCIPHandleManager::CanCloseHostListNo()
{
	MutexLock mutex(&cipUsedMutex);

#if 0
	CIPPORT_DEBUG_PRINT("GetCloseHostNo nHostList = " );
	for( int i = 0; i < 10; i++ ){
		CIPPORT_DEBUG_PRINT("%d ",m_bHostList[i] );
	}
	CIPPORT_DEBUG_PRINT("\n");

	for( int i = 0; i < CIP_MAXHANDLENUM; i++ ){
		CIPPORT_DEBUG_PRINT("CanCloseHostListNo:%02d : (%08x) (%08x) (%x)\n", i, m_cipHandle[i], m_explicitParamList[i], m_bUsedList[i] );
	}
	CIPPORT_DEBUG_PRINT("\n");
#endif
	
	for( int i = 0; i < CIP_MAXHANDLENUM; i++ ){
		if( ( m_bUsedList[i]&(BYTE)SETBIT_USEFILTER ) == 0 ){
			CIPPORT_DEBUG_PRINT("CCIPHandleManager::CanCloseHostListNo nListNo:%d\n", i );
			return i;
		}
	}
	
	return NOT_CLOSEHOST;
}

/** 
	@brief 使用中待ち情報をセットする。
	@param nHostNo [in] ホスト番号
	@return 
	[2008/1/15][CJ2対応EIP対応][植田]
*/
void CCIPHandleManager::SetUseWaitFlag( int nHostNo )
{
	if( nHostNo < 0 || m_bHostList[nHostNo] < 0 ){
		return;
	}

	CIPPORT_DEBUG_PRINT("CCIPHandleManager::SetUseWaitFlag host:%d %x\n", nHostNo, m_bUsedList[ m_bHostList[nHostNo] ] );
	MutexLock mutex(&cipUsedMutex);
	m_bUsedList[ m_bHostList[nHostNo] ] |= (BYTE)SETBIT_USEWAIT;
}
/** 
	@brief 使用中情報をセットする。
	@param nHostNo [in] ホスト番号
	@return 
	[2008/1/15][CJ2対応EIP対応][植田]
*/
void CCIPHandleManager::SetUsedFlag( int nHostNo )
{
	if( nHostNo < 0 || m_bHostList[nHostNo] < 0 ){
		return;
	}

	CIPPORT_DEBUG_PRINT("CCIPHandleManager::SetUsedFlag host:%d %x\n", nHostNo, m_bUsedList[ m_bHostList[nHostNo] ] );
	MutexLock mutex(&cipUsedMutex);
	m_bUsedList[ m_bHostList[nHostNo] ] &= (BYTE)SETBIT_USEXOR;
	m_bUsedList[ m_bHostList[nHostNo] ] |= (BYTE)SETBIT_USED;
}

/** 
	@brief 使用中情報をリセットする。
	@param nHostNo [in] ホスト番号
	@return 
	[2008/1/15][CJ2対応EIP対応][植田]
*/
void CCIPHandleManager::SetUnUsedFlag( int nHostNo )
{
	if( nHostNo < 0 || m_bHostList[nHostNo] < 0 ){
		return;
	}
	
	CIPPORT_DEBUG_PRINT("CCIPHandleManager::SetUnUsedFlag host:%d %x \n", nHostNo, m_bUsedList[ m_bHostList[nHostNo] ] & (BYTE)SETBIT_USED );
	MutexLock mutex(&cipUsedMutex);
	if( ( m_bUsedList[ m_bHostList[nHostNo] ] & (BYTE)SETBIT_USEFILTER ) != 0 ){
		m_bUsedList[ m_bHostList[nHostNo] ] &= (BYTE)SETBIT_USEXOR;
	}
}

/** 
	@brief ExplicitParamの取得
	@param hostInf 		 [in] ホスト登録情報構造体
	@param localErrorCode [out] CIPCoreのエラーコード
	@return CIPAppExplicitParam
	[2008/1/15][CJ2対応EIP対応][植田]
*/
CIPAppExplicitParam   CCIPHandleManager::GetExplicitParam( PLCConfig& hostInf, BYTE localErrorCode[CIPCORE_LOCALERRORSIZE] )
{
	CIPAppExplicitParam   explicitParam;

	explicitParam = GetParam( hostInf.getHostNo() );
	CIPPORT_DEBUG_PRINT("CCIPHandleManager::GetExplicitParam %x\n", explicitParam );
	if( explicitParam >= 0 ){
		return explicitParam;
	}

	CIPPORT_DEBUG_PRINT("CCIPHandleManager::GetExplicitParam Open\n" );
	///最大まで達していない時は新規にオープンする
	explicitParam = openConnection( hostInf, localErrorCode );
	if( explicitParam >= 0 ){
		SetParam( hostInf.getHostNo(), hostInf.getCIPMessageType(), explicitParam );
		CIPPORT_DEBUG_PRINT("CCIPHandleManager::GetExplicitParam(%x)", explicitParam );
	}else{
		ResetParam(hostInf.getHostNo());
	}
	
	return explicitParam;
}

/** 
	@brief ExplicitParamの開放
	@param nHostNo [in] ホスト番号
	@param localErrorCode [out] CIPCoreのエラーコード
	@return none
	[2008/1/15][CJ2対応EIP対応][植田]
*/
void   CCIPHandleManager::CloseExplicitParam( int nHostNo, BYTE localErrorCode[CIPCORE_LOCALERRORSIZE] )
{
	CIPAppExplicitParam		explicitParam;

	explicitParam =  GetParam(nHostNo);
	CIPPORT_DEBUG_PRINT("CCIPHandleManager::CloseExplicitParam nHostNo(%d) explicitParam(%x)\n", nHostNo, explicitParam );
	if( explicitParam < 0 ){
		return;	//何もしない
	}

	closeConnection( m_cipHandle[ m_bHostList[nHostNo] ], explicitParam, localErrorCode );
	ResetParam( nHostNo );
}

/** 
	@brief オープン処理
	@param hostInf 		 [in] ホスト登録情報構造体
	@param localErrorCode [out] CIPCoreのエラーコード
	@return CIPAppExplicitParam
	[2008/1/15][CJ2対応EIP対応][植田]
*/
CIPAppExplicitParam CCIPHandleManager::openConnection( PLCConfig& hostInf, BYTE localErrorCode[CIPCORE_LOCALERRORSIZE] )
{
	CIPAdditionalStatus	 	additionalStatus = {0};
	BYTE 					generalStatus;
	BYTE					remainingPathSize = 0;
	bool					bRef;

	/*------ ルートパスの生成 --------------*/
	CIPNetworkPath		networkPath;
	char route_Path[CIP_PATH_MAXSIZE];	// [あとでサイズ確認]
	char route_Path_Size;				// route_Pathのサイズ

	bRef = SetRoutePath( hostInf.getCIP_Path(), route_Path, route_Path_Size );
	CIPPORT_DEBUG_PRINT(" Request openConnection :\n");
	CIPPORT_DEBUG_DUMP( route_Path, route_Path_Size );
	if( !bRef ){
		CIPPORT_DEBUG_PRINT("not RoutePath nHostNo=(%d)\n", hostInf.getHostNo() );
		// [NSV8] 2008.03.31 FB/19修正
		// 2008.02.25 [NSV800]播戸 CIP通信テスト: パス異常時のレスポンスを適切化
		localErrorCode[0] = CIPCORE_LOCALERROR;
		localErrorCode[1] = 0x01;
		localErrorCode[2] = 0x12;	//L:CIPのエラーコードのためH,Lを入れ替える。
		localErrorCode[3] = 0x50;	//H:CIPのエラーコードのためH,Lを入れ替える。
		return -1;	//ルートパスが不正 
	}

	//--------
	networkPath.path 	   = (void*)route_Path;
	networkPath.byteSize   = route_Path_Size;

	CIPAppExplicitParam		explicitParam;

	//CIPポートのオープン処理
	CIPPORT_DEBUG_PRINT("openConnection#1 hostNo(%d) listNo(%d) cipHandle(%x) \n", 
	               hostInf.getHostNo(), m_bHostList[hostInf.getHostNo()], m_cipHandle[ m_bHostList[hostInf.getHostNo()] ] );
	int				currentTimeout=hostInf.getTimeOut();
//	TODO:: To be ported. glob_buff not defined.
#ifndef _LINUX
	glob_buff		ticksBuf;
	unsigned long	startTick=0;
	unsigned long	intervalTick=0;
	unsigned long	timeoutTick=(unsigned long)(currentTimeout-(currentTimeout>>3));	// 12.5%余裕を見ます。
	if(0 == _os_getsys(offsetof(sysglobs, d_ticks), 4, &ticksBuf))
	{	// Tickが取れた場合
		// 開始時のTickとして保存します。
		startTick=ticksBuf.lng;
		while(1)
		{
			// Connection要求を行います。
			explicitParam = CIPApp_openConnectionExplicit( 
		                                       m_cipHandle[ m_bHostList[hostInf.getHostNo()] ],
		                                       hostInf.getCIPMessageType(),
		                                       &networkPath, 
			                                   &generalStatus,
			                                   &additionalStatus,
			                                   &remainingPathSize,
			                                   currentTimeout,
			                                   hostInf.getCIPFrameSize()	  		//connectionSize
			                                  );
			CIPPORT_DEBUG_PRINT("openConnection#2 hostNo(%d) cipHandle(%x) explicitParam(%x) generalStatus(%d) remainingPathSize(%x)\n", 
			               hostInf.getHostNo(), m_cipHandle[ m_bHostList[hostInf.getHostNo()] ], explicitParam, generalStatus, remainingPathSize );

			if( generalStatus != 0 ){
				DWORD  errorCode = CIPApp_getCIPErrorStatus( m_cipHandle[ m_bHostList[hostInf.getHostNo()] ] );
				CIPPORT_DEBUG_PRINT("openConnection error nHostNo(%d) errorCode(%x)\n", hostInf.getHostNo(), errorCode );
				CIPPORT_DEBUG_DUMPWORD( additionalStatus.status, additionalStatus.wordSize );
				if( errorCode == 0x00 || errorCode == 0x01 ){
					localErrorCode[0] = generalStatus;
					localErrorCode[1] = additionalStatus.wordSize;
					if( additionalStatus.wordSize == 1 ){
						localErrorCode[2] = (BYTE)(  additionalStatus.status[0]       & 0x00FF); 	//CIPのエラーコードをLHの順にするため
						localErrorCode[3] = (BYTE)( (additionalStatus.status[0] >> 8) & 0x00FF);
					}else if( additionalStatus.wordSize >= 2 ) {
						//localErrorCodeの配列数が6までのため
						localErrorCode[2] = (BYTE)(  additionalStatus.status[0]       & 0x00FF); 	//CIPのエラーコードをLHの順にするため
						localErrorCode[3] = (BYTE)( (additionalStatus.status[0] >> 8) & 0x00FF);
						localErrorCode[4] = (BYTE)(  additionalStatus.status[1]       & 0x00FF); 	//CIPのエラーコードをLHの順にするため
						localErrorCode[5] = (BYTE)( (additionalStatus.status[1] >> 8) & 0x00FF);
					}
				}else{
					localErrorCode[0] = CIPCORE_LOCALERROR;
					localErrorCode[1] = 0x01;
					localErrorCode[2] = (BYTE)(errorCode&0x000000FF);		//L:CIPのエラーコードのためH,Lを入れ替える。
					localErrorCode[3] = (BYTE)((errorCode>>8)&0x000000FF);	//H:CIPのエラーコードのためH,Lを入れ替える。
					if((CIP_LOCALTIMEOUT_RESPCODE3[2] == localErrorCode[2])
					&& (CIP_LOCALTIMEOUT_RESPCODE3[3] == localErrorCode[3])
					)
					{	// タイムアウトエラーの場合
						// 本当に時間経過しているか確認します。
						if(0 == _os_getsys(offsetof(sysglobs, d_ticks), 4, &ticksBuf))
						{	// Tickが取れた場合
							// 経過時間を計算します。
							intervalTick = (unsigned long)(ticksBuf.lng - startTick);
							// タイムアウト時間経過したか確認します。
							if(intervalTick < timeoutTick)
							{	// 経過していなかった場合
								// 経過時間をタイムアウトから引いてループの先頭に戻ります。
								currentTimeout=hostInf.getTimeOut()-intervalTick;
								continue;
							}
							// 経過していた場合
							// ループから抜けます。
						}
						// Tickが取れなかった場合
						// とりあえずループから抜けます。
					}
					// タイムアウト以外のエラーの場合もループから抜けます。
				}
			}
			// Connection OKの場合、またはエラー処理を抜けてきた場合
			//すぐに抜けます。
			break;
		}
	}
#endif
	//else
	while(1)	//[NSV3 Porting] to run while loop as per NSV2 {NSV2 execute above if-clause}
	{	// Tickが取れなかった場合
		// これまでどおり1回だけConnection要求を行います。
		explicitParam = CIPApp_openConnectionExplicit( 
		                                       m_cipHandle[ m_bHostList[hostInf.getHostNo()] ],
		                                       hostInf.getCIPMessageType(),
		                                       &networkPath, 
			                                   &generalStatus,
			                                   &additionalStatus,
			                                   &remainingPathSize,
			                                   currentTimeout,
			                                   hostInf.getCIPFrameSize()	  		//connectionSize
			                                  );
		CIPPORT_DEBUG_PRINT("openConnection#3 hostNo(%d) cipHandle(%x) explicitParam(%x) generalStatus(%d) remainingPathSize(%x)\n", 
		               hostInf.getHostNo(), m_cipHandle[ m_bHostList[hostInf.getHostNo()] ], explicitParam, generalStatus, remainingPathSize );
	
		if( generalStatus != 0 ){
			DWORD  errorCode = CIPApp_getCIPErrorStatus( m_cipHandle[ m_bHostList[hostInf.getHostNo()] ] );
			CIPPORT_DEBUG_PRINT("openConnection error nHostNo(%d) errorCode(%x)\n", hostInf.getHostNo(), errorCode );
			CIPPORT_DEBUG_DUMPWORD( additionalStatus.status, additionalStatus.wordSize );
			if( errorCode == 0x00 || errorCode == 0x01 ){
				localErrorCode[0] = generalStatus;
				localErrorCode[1] = additionalStatus.wordSize;
				if( additionalStatus.wordSize == 1 ){
					localErrorCode[2] = (BYTE)(  additionalStatus.status[0]       & 0x00FF); 	//CIPのエラーコードをLHの順にするため
					localErrorCode[3] = (BYTE)( (additionalStatus.status[0] >> 8) & 0x00FF);
				}else if( additionalStatus.wordSize >= 2 ) {
					//localErrorCodeの配列数が6までのため
					localErrorCode[2] = (BYTE)(  additionalStatus.status[0]       & 0x00FF); 	//CIPのエラーコードをLHの順にするため
					localErrorCode[3] = (BYTE)( (additionalStatus.status[0] >> 8) & 0x00FF);
					localErrorCode[4] = (BYTE)(  additionalStatus.status[1]       & 0x00FF); 	//CIPのエラーコードをLHの順にするため
					localErrorCode[5] = (BYTE)( (additionalStatus.status[1] >> 8) & 0x00FF);
				}
			}else{
				localErrorCode[0] = CIPCORE_LOCALERROR;
				localErrorCode[1] = 0x01;
				localErrorCode[2] = (BYTE)(errorCode&0x000000FF);		//L:CIPのエラーコードのためH,Lを入れ替える。
				localErrorCode[3] = (BYTE)((errorCode>>8)&0x000000FF);	//H:CIPのエラーコードのためH,Lを入れ替える。
//============================================================================================
//[NSV3 Porting] taking if conditions from above if-clause {to check 0D04 error from CIPCore}
//============================================================================================
#ifdef _LINUX
				if((CIP_LOCALTIMEOUT_RESPCODE3[2] == localErrorCode[2])
				&& (CIP_LOCALTIMEOUT_RESPCODE3[3] == localErrorCode[3])
				)
				{
					continue;
				}
#endif
			}		
		}
		break; 	//[NSV3 Porting] to break while loop {same as above if-clause}
	}

	return explicitParam;
}

/** 
	@brief クローズ処理
	@param nHostNo [in] ホスト番号
	@return 成功:true 失敗:false
	[2008/1/15][CJ2対応EIP対応][植田]
*/
bool CCIPHandleManager::closeConnection(
                                 CIPAppHandle cipHandle, 
                                 CIPAppExplicitParam explicitParam,
                                 BYTE localErrorCode[CIPCORE_LOCALERRORSIZE] )
{
	if( cipHandle < 0 || explicitParam < 0 ){
		return true;;
	}
	 
	CIPAdditionalStatus	 	additionalStatus = {0};
	BYTE					remainingPathSize = 0;
 	BYTE 					generalStatus = 0;


	CIPPORT_DEBUG_PRINT("closeConnection#1 cipHandle(%x) explicitParam(%x)\n", cipHandle, explicitParam );
	BOOL bRef = CIPApp_closeConnectionExplicit( 
	                                       cipHandle,
	                                       explicitParam,
	                                       &generalStatus,
	                                       &additionalStatus,
	                                       &remainingPathSize
	                                      );
	CIPPORT_DEBUG_PRINT("closeConnection#2 generalStatus(%d) remainingPathSize(%x)\n", generalStatus, remainingPathSize );
	if( !bRef ){
		DWORD  errorCode = CIPApp_getCIPErrorStatus( cipHandle );
		CIPPORT_DEBUG_PRINT("errorCode(%x)\n", errorCode );
		if( errorCode == 0x0 ){
			localErrorCode[0] = generalStatus;
			localErrorCode[1] = additionalStatus.wordSize;
			if( additionalStatus.wordSize != 0 ){
				int cpySize = CIPCORE_LOCALERRORSIZE - sizeof(WORD)*additionalStatus.wordSize - ERROROFFSET_CIPRESPONSE;
				if( cpySize >= 0 ){
					memcpy( &localErrorCode[2], additionalStatus.status, sizeof(WORD)*additionalStatus.wordSize ); 
				}else{
					memcpy( &localErrorCode[2], additionalStatus.status, CIPCORE_LOCALERRORSIZE - ERROROFFSET_CIPRESPONSE ); 
				}
			}
		}else{
			localErrorCode[0] = CIPCORE_LOCALERROR;
			localErrorCode[1] = 0x01;
			localErrorCode[2] = (BYTE)(errorCode&0x000000FF);		//L:CIPのエラーコードのためH,Lを入れ替える。
			localErrorCode[3] = (BYTE)((errorCode>>8)&0x000000FF);	//H:CIPのエラーコードのためH,Lを入れ替える。
		}		
	}

	return true;
}

/**
	@brief 文字列情報の数値の解析
	@param strNum [in] 文字列表記の数値
	@return 数値:true 数値以外:false
	[2008/1/15][CJ2対応EIP対応][植田]
*/
bool IsDigits( char *strNum )
{
	int len;
	len = strlen( strNum );
	if( len == 0 ){
		return false;
	}
	
	for( int i = 0; i < len; i++ ){
		if( !isdigit( strNum[i] ) ){
			return false;
		}
	}

	return true;
}

#define IPADDRESS_BUFFSIZE	16
/**
	@brief IPアドレスの解析
	@param _ipAddress [in] IPアドレス
	@return IPアドレス:true IPアドレス以外:false
	[2008/1/15][CJ2対応EIP対応][植田]
*/
bool IsIPAddress( const char* _ipAddress )
{
	char 	ipAddress[IPADDRESS_BUFFSIZE];
	int		len;
	char 	*ch;
	char	numBuf[4];
	char	numBufSize;

	len = strlen( _ipAddress );
	
	if( len <= 0 || len > IPADDRESS_BUFFSIZE ){
		return false;//IPアドレスではない。
	}
	
	memset( numBuf, 0, sizeof(char)*4 );
	numBufSize = 0;

	strcpy( ipAddress, _ipAddress );

	int period_count = 0;
	for( int i = 0; i < len; i++ ){
		if( ipAddress[i] == NULL ){
			return false;
		}

		if( isdigit( ipAddress[i] ) ){
			if( numBufSize >= 3 ){
				//数字は最大３桁
				return false;
			}

			numBuf[numBufSize] = ipAddress[i];
			numBufSize++;
		}else if( ipAddress[i] == '.' ){
			if( numBufSize == 0 ){
				return false;
			}

			numBuf[numBufSize] = '\0';
			int num = atoi(numBuf);
			CIPPORT_DEBUG_PRINT("IsIPAddress %d\n", num );
			if( 0 > num && num > 255 ){
				return false;
			}

			memset( numBuf, 0, sizeof(char)*4 );
			numBufSize = 0;
			
			period_count++;
		}else{
			return false;
		}
	}

	if( period_count == 3 ){
		return true;
	}else{
		return false;
	}
}

/**
	@brief ルートパスを小文字に変換する。
	@param routepath [in] ルートパス
	@param ToRoutepath [out] 通信用に変換されたルートパス
	[2008/5/27][CJ2対応EIP対応][植田]
*/
void RoutePathtoUpper( char* routepath, char* ToRoutepath )
{
	if( routepath == NULL || ToRoutepath == NULL ){
		return;
	}

	strcpy( ToRoutepath, routepath );
	int nLen = strlen( ToRoutepath );
	for( int i = 0; i < nLen; i++ ){
		ToRoutepath[i] = tolower( ToRoutepath[i] );
	}
}

/**
	@briefルートパスの解析し、通信用のフォーマットに変換する
	@param routepath [in] ルートパス
	@param recBuf [out] 通信用に変換されたルートパス
	@param size [out] 信用に変換されたルートパスのサイズ
	@return 成功:true 失敗:false
	[2008/1/15][CJ2対応EIP対応][植田]
*/
bool CCIPHandleManager::SetRoutePath( char* routepath, char *recBuf, char &size )
{
	/********************************************************************
	// ターゲットルートパスの作成(targetPathにCPUまでのルートパスを指定) 
	// (例) 110d 3139 322e 3136 382e 3235 302e 3200 0100 					 
    //      tcp:2\192.168.250.2\backplane\0                                
	//	
	// EtherNet/IPユニットまでのパスをセット 
	// *writeData++ = 0x12;											// PortSegmentType(N Bit:0x10) + CIPPort(Ethernet Port:0x02)
	// *writeData++ = writeDataSize = sizeof( targetPathName ) - 1;	// TargetPathSize 
	// NULL文字前までコピー
	// strncpy( writeData, targetPathName, writeDataSize);
	// writeData += writeDataSize;
	// ワードアライメントにする
	// if( writeDataSize % 2 ){
	// *writeData++ = 0x00;	// Pad 
	//
	// 続いてCPUまでのパスをセット
	// *writeData++ = 0x01;	// PC21Bus Port(0x01)
	// *writeData++ = 0x00;	// CPU号機番号(0x00) 
	//
	/*********************************************************************/
	
	char	*writeData;
	char 	cPath[CIP_PATH_MAXSIZE];
	int		writeDataSize = 0;
	char 	*ch;

	//ルートパスを小文字に変換する。
	RoutePathtoUpper( routepath, cPath );
	CIPPORT_DEBUG_PRINT("%s\n", cPath);
			
 	writeData = recBuf;
	
	ch = strtok(cPath, "\\");
	if( ch != NULL ){
		if( !strcmp( ch, "tcp:2") ){
			*writeData++ = 0x12; 	// PortSegmentType(N Bit:0x10) + CIPPort(Ethernet Port:0x02)
		}
	}
	
	while( ch != NULL ){
		ch = strtok(NULL, "\\");
		if( ch != NULL ){
			CIPPORT_DEBUG_PRINT("%s\n", ch );
			if(!strcmp( ch, "backplane")){
				*writeData++ = 0x01;			// PC21Bus Port(0x01)
			}else if( IsIPAddress( ch )){	//IPアドレスかを確認する
				writeDataSize = strlen( ch );
				*writeData++ = writeDataSize; 
				strncpy( writeData, ch, writeDataSize );
				writeData += writeDataSize;
				// ワードアライメントにする
				if( writeDataSize % 2 ){
					*writeData++ = 0x00;		// Pad 
				}
			}else if( IsDigits(ch) ){
				*writeData++ = (int) strtol( ch, (char **)NULL, 10 );
			}else if( ( !strncmp( ch, "#", 1 ) ) && IsDigits( ch+1 ) ){
				*writeData++ = (int) strtol( ch+1, (char **)NULL, 10) + 16;	//#は高機能ユニットでユニット番号を+16にして計算する。
			}else if(!strcmp( ch, "tcp:2")){
				*writeData++ = 0x12; 			// PortSegmentType(N Bit:0x10) + CIPPort(Ethernet Port:0x02)
	  		}else{
				return false;
			}
		}
	}
	size = writeData - recBuf;

	return true;
}



