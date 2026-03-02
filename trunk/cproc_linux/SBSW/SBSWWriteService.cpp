/** @file
	@brief  SBSW書き込み実施クラス・実装部
*/

#include "CprocCommonInclude.h"
#include "SBSWWriteService.h"
#include "SbConfig.h"
#include "SwConfig.h"
#include "SeConfig.h"
#include "CNSError.h"
#include "CFinsRequestManager.h"
#include "CFinsRequestFactory.h"
#include "SBSWNTCompatible.h"		/// 2007.01.19 NT互換用テーブルを移動
#include "AptComDef.h"

#define SWAPWORD(a) \
		((a>>8)&0xff)|((a<<8)&0xff00)  // NSV3: Internal Memory mapping resolved
//================================================================================
//[NSV3 Porting] flag for Internal memory mapping with System Memory [$W -> $SW]
//================================================================================
#ifdef _LINUX
int INT_MAP_MEM=0;
#endif/*_LINUX*/
/**
	@brief コンストラクタ

  @todo 1.	2006.9.16 [NSV670]NT互換標準化対応
*/
SBSWWriteService::SBSWWriteService()
{
	///コマンドオブジェクト初期化
	cmdObj[0] = cmdObj[1] = cmdObj[2] = NULL;
	cmdMemLinkObj[0] = cmdMemLinkObj[1] = cmdMemLinkObj[2] = NULL;
	///書き込みデータ取得用
	mem[0] = new SBDataMemory;
	mem[1] = new SWDataMemory;
	///コンフィグデータ取得用
	config[0] = new SbConfig;
	config[1] = new SwConfig;
	///todo 1.2006.09.16 ウインドウ制御エリアの設定データクラスオブジェクト作成
	config[2] = new SeConfig;
	memLinkFlg = false;

}

/**
	@brief パルスタイミングデータ変更
	@param なし
*/
void SBSWWriteService::setPulseData(void)
{
	for(int i = 0; i < 2; i++){
		mem[i]->pulseDateSet();
	}
}

/**
	@brief SBSW書き込み実行(1サイクル分)
	@param pcSend [in] 未使用
	@param bufSize [in] 未使用
	@param kind [in] 未使用
@todo 1.	2006.09.19 [NSV670] NT互換標準化対応 \n
*/
int  SBSWWriteService::exec(char* pcSend, unsigned long bufSize, unsigned long kind)
{
	///RUNがデータをセットするまで待機
	if(false == config[0]->isInit()) return false;
	if(false == config[1]->isInit()) return false;
	if( getWriteData() < 0 ) return false;

	///2006.09.19 [NSV670] NT互換標準化対応
	if( config[1]->getNTCompatible( ) > 0 ){
		execNT();
	}
	///既存処理
	else{
		short hostID = -1;

		if( cmdObj[0] != NULL && cmdObj[0]->canRun() ){
			hostID = cmdObj[0]->getHostInfo().getHostNo();
		}else if( cmdObj[1] != NULL && cmdObj[1]->canRun() ){
			hostID = cmdObj[1]->getHostInfo().getHostNo();
		}

		CNSPortManager portMgr;
		portMgr.portLock(hostID);
		for( int i = 1; i >= 0; i--)
		{
			if( cmdObj[i] != NULL ){
				if( cmdObj[i]->canRun()){
//==============================================================================
//[NSV3 Porting] flag for Internal memory mapping with System Memory [$W -> $SW] planio: 604
//==============================================================================
#ifdef _LINUX
					if(INT_MAP_MEM != 2)
						INT_MAP_MEM=1;
#endif/*_LINUX*/
					if (cmdObj[i]->call(cmdObj[i])){
						mem[i]->clearUpdateFlag();
						if( cmdMemLinkObj[i] != NULL ){
							cmdMemLinkObj[i]->call(cmdMemLinkObj[i]);
							cmdMemLinkObj[i]->clear();
						}
					}else{
						mem[i]->rollbackUpdateFlag();
					}
				}
				cmdObj[i]->clear();
			}
			///codObjがNULLでも必ず実行する必要あり
			mem[i]->setControlData();  ///INTAPANEL用制御エリアを編集
		}
		portMgr.portUnLock(hostID);
	}
	return 0;
}

/**
@brief		SBSW書き込み実行NT互換用
@param		none

@note		SE(ウインドウ制御エリア)はSWDataMemory( mem[1] ) の領域を使うためmemは二つしかない。\n
			2006.09.19 [NSV670] NT互換標準化対応 \n
*/
void  SBSWWriteService::execNT( void )
{
	short hostID = -1;
	
	if( cmdObj[0] != NULL ){
		hostID = cmdObj[0]->getHostInfo().getHostNo();
	}
	else if( cmdObj[1] != NULL ){
		hostID = cmdObj[1]->getHostInfo().getHostNo();
	}
	else if( cmdObj[2] != NULL ){	
		hostID = cmdObj[2]->getHostInfo().getHostNo();
	}
	
	bool bRet = false;
	CNSPortManager portMgr;
	portMgr.portLock( hostID );
	
	///2006.09.19 [NSV670] NT互換標準化対応 ウインドウ制御エリア対応
	for( int i = 2; i >= 0; i-- )
	{
		if( cmdObj[i] != NULL ){
			if( cmdObj[i]->canRun()){
				///2006.09.19 [NSV670] NT30/620 制御エリアへの通知は行わない
				if(  !( i == 0 && config[1]->getNTCompatible( ) == 1 ) ){
					bRet = cmdObj[i]->call(cmdObj[i]);
				}else{
					clearFlg( i );
					bRet = false;
				}
				if(bRet){
					clearFlg( i );
					if( cmdMemLinkObj[i] != NULL ){
						///	2006.09.19 [NSV670] NT30/620 制御エリアへの通知は行わない
						if(  !( i == 0 && config[1]->getNTCompatible( ) == 1 ) ){
							cmdMemLinkObj[i]->call(cmdMemLinkObj[i]);
						}
						
						cmdMemLinkObj[i]->clear();
					}
				}else{
					///	2006.09.19 NT互換対応 ウインドウ制御エリア対応
					if( i != 2 ) {
						///NT31/631
						if( config[1]->getNTCompatible( ) == 2 ){
							if( i == 0 ){
								mem[1]->rollbackUpdateScreenNoFlag();
								mem[0]->rollbackUpdateFlag();
							}
							else{
								mem[1]->rollbackUpdateFlagForNT();
							}
						}
						///NT30/620
						else{
							mem[i]->rollbackUpdateFlag();
						}
					}
					else{
						mem[1]->rollbackUpdateWindowControlFlag();///<$W1～$W9までロールバック
					}
				}
			}
			cmdObj[i]->clear();
		}
		///codObjがNULLでも必ず実行する必要あり
		///	2006.09.19 NT互換対応 
		if( i != 2 ) {
			mem[i]->setControlData();  ///INTAPANEL用制御エリアを編集
		}
	}
	portMgr.portUnLock(hostID);
}

/**
@brief	NTにおける更新フラグ更新処理
@param	i [in] ループ番号
@note.	2006.09.17 [NSV670]NT互換対応 新規作成
*/
void SBSWWriteService::clearFlg( int i )
{
	if( i > 2 ){ return; }

	///2006.09.19 NT互換対応 ウインドウ制御エリア対応
	if( i != 2 ) {
		///NT31/631
		if( config[1]->getNTCompatible( ) == 2 ){
			if( i == 0 ){
				mem[1]->clearUpdateScreenNoFlag();
				mem[0]->clearUpdateFlag();
			}
			else{
				mem[1]->clearUpdateFlagForNT();		
				mem[0]->clearUpdateFlag();
			}
		}
		///NT30/620
		else{
			mem[i]->clearUpdateFlag();
		}
	}
	else if( i == 2 && config[1]->GetWindowControlArea() > 0 ){
		mem[1]->clearUpdateWindowControlFlag();	///<$W1～$W9まで初期化
	}
}


/**
	@brief 書き込みリクエスト作成
	@param requestBuf [in] リクエスト情報
	@param requestObj [out] リクエストオブジェクト
	@param maxCnt [in] 作成するオブジェクトの数
	@todo 1.	2006.01.17 [NSV660]マルチベンダ(Siemens)対応
*/
void SBSWWriteService::makeRequestObj(CNSRequestBuf* requestBuf[], CNSRequest* requestObj[], int maxCnt)
{
	if( requestBuf == NULL || requestObj == NULL) return;
	
	for( int i = 0; i < maxCnt; i++ )
	{
		if( requestBuf[i] == NULL ) continue;
		if( requestObj[i] == NULL ){
			CFinsRequestFactory factory;
			requestObj[i] = factory.create(requestBuf[i]->getCommandKind());
		}
		if( requestObj[i] != NULL && requestBuf[i]->getDataLen() > 0){
			CFinsRequestManager mngr;
			PLCConfig hostInfo(requestBuf[i]->getHostNo());
			hostInfo.setAutoRevMode(false);
			CNSPort* port = mngr.getPort(0, requestBuf[i]->getHostNo(), hostInfo.getProtocol());
			requestObj[i]->setPort(port);
			requestObj[i]->setHostInfo(hostInfo);
			requestObj[i]->setProcessID(0); //暫定
			requestObj[i]->setCommandID(0); //暫定 0:0101コマンド
			requestObj[i]->setTagInfo(requestBuf[i]->getTagFlg());
			requestObj[i]->setCmdType(SB_SW_WRITE);
			requestObj[i]->setComMode(protocolstate::PRIOR);
			requestObj[i]->setData(requestBuf[i]->getDataBuf(),
										requestBuf[i]->getDataLen(),requestBuf[i]->getRegAddressInfo());
		}
		delete requestBuf[i];
	}
}

/**
 * $SB/$SWの変化を割付アドレスに書き込む関数である。 \n
* @param	none \n
 * @return	int \n
 *			 1:正常終了 \n
 *			-1:異常終了 \n
 * @see		exec() \n
* @todo 1.	2006.09.16	[NSV670]NT互換開発 \n
* @todo 2.	2006.02.17	[NSV660]マルチベンダ(Siemens)対応 BYTEアドレスの連続指定対応\n
* @todo 3.	2006.12.14	[NSV670]安川MPシリーズ対応 SBSWの情報をgetCommandに渡す。\n
* @todo 4.	2014.02.28	[APT13-025]NJと接続中にNJにプロジェクトを転送すると、NSでエラーメッセージを表示する指摘対応 \n
*/
int SBSWWriteService::getWriteData()
{
	CNSRequestBuf* requestBuf[3]		= {NULL};
	CNSRequestBuf* requestBufMemLink[3] = {NULL};
	
	///todo 1.	2006.09.16	[NSV670]NT互換開発
	if( config[1]->getNTCompatible() != 0 ){	
		///NT互換用の処理
		if( getWriteNTData( requestBuf, requestBufMemLink ) == -1 ){
			return -1;
		}
	}else{
		for( int i = 0; i < 2; i++ )
		{
			//設定ナシの時
			if(config[i]->getAreaLen() == 0) continue;
	
			DecodeInf inf = config[i]->getDecodeInf();
			PLCConfig hostInfo(inf.getHost());
			
			requestBuf[i] = createRequestBuf(CprocMessage::WRITE, inf, hostInfo);
			if( memLinkFlg == true ){
				ConfigData cfg;
				PLCConfig memLinkHost(cfg.getMemoryLinkInfo());
				requestBufMemLink[i] = createRequestBuf(CprocMessage::WRITE, inf, memLinkHost);
			}
			
			if( requestBuf[i] == NULL )
			{
				Thread_Unsuspendable lock;
				{ //エラー通知?
					CNSError err;
					const BYTE res[RESPCODE_ENDCODE_SIZE] = {0,0,0x26,0x11, 0x00,0x00,0x00,0x00};
					err.set(SB_SW_WRITE, res, 0);
				}
				return -1;
			}
			short areaLen = (inf.getTypeLen() == 0) ? config[i]->getAreaLen() * 16 : config[i]->getAreaLen();
			
			// todo 2.	[NSV660]マルチベンダ(Siemens)対応
			// 2010.01.18 [NSV840]NEX-NJ対応 サイズを6から拡張 kajikawa
			BYTE command[CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE];
			
			requestBuf[i]->setTagFlg( inf.getTagFlg() );
			for( int j = 0; j < areaLen; j++ )
			{
				WORD    data;
				// 書き込みデータを取得する
				// trueだったら更新あり
				if(true == mem[i]->getWriteData(j, &data)){
					
					// todo 2. 2006.02.17	[NSV660]マルチベンダ(Siemens)対応 BYTEアドレスの連続指定対応
					bool bRef = false;
					if(inf.isByte() == true){
						bRef = inf.getCommand(j*2, command );
					}else{
						/// todo 3. 2006.12.14 現在処理しているシステムメモリの種類を渡す。
						bRef = inf.getCommand(j, command, i);
					}
					if( bRef == false ){
						// エラー通知不要。
						// todo 4. 2014.02.28 [APT13-025] エラーセットがFINSになっていたため無視するように対策する。
						// ここでは異常メッセージを表示せず、モニタ通信の方で異常を発生させるようにする。
						// ただし、このまま処理を続けると、中途半端な状態で書込み処理を実行してしまうため、エラーで上位に戻るようにする。
						// エラーで上位に戻ると、SBSW登録処理全てを中断することになる。
						// SBSW登録処理自体は、起動時、システムメニューからの復帰時、タグ照合からの復帰時に再実行されるので、中断しても問題ないと判断する。
						return -1;
					}
//==============================================
// NSV3: Host Memory mapping with System memory Planio : 604
//==============================================
#ifdef _LINUX
					if(requestBuf[i]->getHostNo() != 0)
						INT_MAP_MEM = 2;
#endif/*_LINUX*/
					//タグ情報
					requestBuf[i]->setData(data, command, inf.getTypeLen() );
					if( requestBufMemLink[i] != NULL ){
						requestBufMemLink[i]->setData(data,command, inf.getTypeLen());
					}
				}
			}
		}
	}
	if( config[1]->getNTCompatible() != 0 ){	///<NT互換
		makeRequestObj(requestBuf, cmdObj,3);
		makeRequestObj(requestBufMemLink, cmdMemLinkObj,3);
	}else{										///<既存処理
		makeRequestObj(requestBuf, cmdObj,2);
		makeRequestObj(requestBufMemLink, cmdMemLinkObj,2);	
	}
	return 1;
}																						

/**
* NT互換における$SB/$SWの変化を割付アドレスに書き込む関数である。 \n
* (注意) NT互換にタグ変数は対応していないため,タグ解決に失敗したときの処理をいれていない。
*
* @param	CNSRequestBuf* requestBuf[] \n
*			I:リクエストバッファ \n
* @param	CNSRequestBuf* requestBufMemLink[] \n
*			I:メモリリンク用リクエストバッファ \n
* @return	int \n
*			 1:正常終了 \n
*			-1:異常終了 \n
* @see		exec() \n
* @note.	2006.09.16 	[NSV670]NT互換開発 \n
* @todo 1.	2007.01.19	[NSV671]NT30/620とNT31/631では制御エリアの書込み先が違う\n
*/
int SBSWWriteService::getWriteNTData( CNSRequestBuf* requestBuf[], CNSRequestBuf* requestBufMemLink[] ) 
{
	BOOL bSBCheck = TRUE;
	const SHORT *extSBFlg = config[0]->getExtFlag();
	
	// 全SBに割付アドレス連動チェックが入っているかチェック
		for(int j = 0; j < 4; j++){
		if(( extSBFlg[j] != 0xFFFF) == 0 ){
			bSBCheck = FALSE;
				break;
			}
		}
	
	///$SW0～$SW9の割付アドレス連動チェック
	BOOL bSWCheck = TRUE;
	BOOL bSW0Check = TRUE;
	const SHORT *extSWFlg = config[1]->getExtFlag();
	
	///画面番号
	if( ( extSWFlg[0] != 0xFFFF ) == 0 ){
		bSW0Check = FALSE;
	}
	///ポップアップ
	if( ( extSWFlg[1] != 0xFFFF ) == 0 ){
		bSWCheck = FALSE;	
	}

	for( int i = 0; i < 3; i++ ){
		/// ウインドウ制御エリア設定なしのとき
		if( i == 2 && config[1]->GetWindowControlArea( ) == 0 ) continue;

		DecodeInf inf = config[i]->getDecodeInf();
		PLCConfig hostInfo(inf.getHost());
		
		requestBuf[i] = createRequestBuf(CprocMessage::WRITE, inf, hostInfo);
		
		if( memLinkFlg == true ){
			ConfigData cfg;
			PLCConfig memLinkHost(cfg.getMemoryLinkInfo());
			requestBufMemLink[i] = createRequestBuf(CprocMessage::WRITE, inf, memLinkHost);
		}
		
		if( requestBuf[i] == NULL )
		{
			Thread_Unsuspendable lock;
			{ //エラー通知?
				CNSError err;
				const BYTE res[RESPCODE_ENDCODE_SIZE] = {0,0,0x26,0x11,0x00,0x00,0x00,0x00};
				err.set(SB_SW_WRITE, res, 0);
			}
			return -1;
		}
		
		WORD    data[4] = {0};
		BYTE	command[4] = {0};
		BOOL bWriteFlg = FALSE;
		bool	bData[16] = {0};
		WORD	WorkData = 0;
		
		///制御エリア////////////////////////////////////////////
		if(i == 0){
			///画面番号のみ通知（NT31/631シリーズのみ）
			if( bSW0Check && config[1]->getNTCompatible( ) == 2 ){
				if( true == mem[1]->getWriteData( 0, &data[0], config[1]->getNTCompatible( ) ) ){
					
					///2006.09.30 NT互換対応 data[0]をビットに分解 (SB(i==0)の領域はビットで書き込むため)
					for( int l = 15; l >= 0; l-- ){
						WorkData = data[0];
						bData[l] = ( WorkData >> l ) & 0x01 ? true : false;
					}
					///1ワード書き込み
					for( int m = 0; m < 16; m++ ){
						inf.getCommand( m, command, i );
						requestBuf[0]->setData(bData[m], command, inf.getTypeLen());
					}
					if( requestBufMemLink[0] != NULL ) requestBufMemLink[0]->setData(data[0], command, inf.getTypeLen());
				}
			}
			/// 制御エリアへの通知
			/// todo 1.	2007.01.19 NT30/620モードととNT31/631モードで処理を切り替え
			/// NT30/620
			for(int j = 0; j < 16; j++){
				/// テーブルからビット位置および$SB番号を取得
				if(NTCompatibleTableControl[config[1]->getNTCompatible()][j] == -1){
					continue;
				}
				if(true == mem[0]->getWriteData( NTCompatibleTableControl[config[1]->getNTCompatible()][j], &data[0], config[1]->getNTCompatible( ) )){
					inf.getCommand( NT_CONTROL_AREA_BIT_OFFSET + j, command, i );
					requestBuf[i]->setData(data[0], command, inf.getTypeLen() );
					if( requestBufMemLink[i] != NULL ) requestBufMemLink[i]->setData(data[0], command, inf.getTypeLen());
				}
			}
			
			///通知エリア////////////////////////////////////////////
		}else if( i == 1 ){
			if( bSBCheck ){
				// 通知エリアへの通知
				// 通知エリア+0の領域(画面番号)の変化と変化値の取得(NT30/620および、NT30/620互換モードのみ)
				if( config[1]->getNTCompatible() == 1 ){
					if( true == mem[1]->getWriteData( 0, &data[0], config[1]->getNTCompatible( ) ) ){
						inf.getCommand(0, command, i);
						requestBuf[i]->setData(data[0], command, inf.getTypeLen() );
						if( requestBufMemLink[i] != NULL ) requestBufMemLink[i]->setData(data[0], command, inf.getTypeLen());
					}
				}else{
					/// NOP
				}
				
				/// システムメモリ通知エリアの領域の変化と変化値の取得
				for(int j = 0; j < 16; j++){
					if(NTCompatibleTableNotice[j] == -1){
						continue;
					}
					if( true == mem[0]->getWriteData( NTCompatibleTableNotice[j], &data[1], config[1]->getNTCompatible( ) ) ) { 
						bWriteFlg = TRUE; 
					}
					if(data[1] == 1){
						data[2] |= BIT((unsigned short)j);
					}
					/// 初期化する
					data[1] = 0;
				}
			}
			data[1] = 0;
			
			///変化があった場合は通知エリア+1～+2へ変化値を書き込む
			/// todo 1.	2007.01.19 NT30/620とNT31/631とで書き込む位置が違う
			int nNoticeAreaOffset	= 0;	/// 通知エリアの書込み先オフセット（CH単位）
			int nDest				= 0;	/// ループ終端
			
			if( config[1]->getNTCompatible() == 1 ){
				/// NT30/620 +2CH
				nNoticeAreaOffset = NT30_620_NOTICE_AREA_OFFSET;
				nDest = NT30_620_ROOP_DEST;
			}
			else{
				/// NT31/631 +1CH
				nNoticeAreaOffset = NT31_631_NOTICE_AREA_OFFSET;
				nDest = NT31_631_ROOP_DEST;
			}
			if( bWriteFlg ){
				// 2006.02.21
				for( nNoticeAreaOffset; nNoticeAreaOffset < nDest; nNoticeAreaOffset++ ){
					inf.getCommand( nNoticeAreaOffset, command, i);
					/// NT30/620
					if( config[1]->getNTCompatible() == 1 ){
						requestBuf[i]->setData(data[nNoticeAreaOffset], command, inf.getTypeLen() );
					/// NT31/631
					}else{
						requestBuf[i]->setData(data[2], command, inf.getTypeLen() );
					}
					if( requestBufMemLink[i] != NULL ) {
						requestBufMemLink[i]->setData(data[2], command, inf.getTypeLen());
					}
				}
			}
		}
		///ウインドウ制御エリア//////////////////////////////////
		/// 2006.09.16 ウインドウ制御エリア対応
		else if( i == 2 && config[1]->GetWindowControlArea() > 0){
			if( bSWCheck ){
				for( int k = 0; k < 9; k++ ){	///$SW1～$SW9
					if( true == mem[1]->getWriteData( k + 1, &data[0], config[1]->getNTCompatible( ) ) ){
						inf.getCommand( k, command, i );
						requestBuf[i]->setData( data[0], command, inf.getTypeLen( ) );
						if( requestBufMemLink[i] != NULL ) requestBufMemLink[i]->setData( data[0], command, inf.getTypeLen( ) );
					}
				}
			}
        }
	}
	return 1;
}



/**
	@brief デストラクタ
*/
SBSWWriteService::~SBSWWriteService()
{
	for( int i = 0; i < 2; i++)
	{
		if( mem[i] != NULL )	delete mem[i];
	}
	for( int i = 0; i < 3; i++)
	{
		if( cmdObj[i] != NULL )	delete cmdObj[i];
		if( config[i] != NULL ) delete config[i];
		if( cmdMemLinkObj[i] != NULL) delete cmdMemLinkObj[i];
	}
}

