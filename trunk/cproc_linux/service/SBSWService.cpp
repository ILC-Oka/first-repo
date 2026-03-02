/** @file
	@brief SB/SWスレッド用設定値取得クラス・実装部
*/
#include "CprocCommonInclude.h"

#include "SBSWService.h"
#include "Thread.h"
#include "CFinsDecoder.h"
#include "mes_common.h"
#include "nsconst.h"
#include "TagUtl.h"
#include "AptComDef.h"

using namespace CprocMessage;

/**	
	@brief コンストラクタ
*/
SBSWService::SBSWService()
{
	sysConfig[TYPE_SYS_SB] = new SbConfig;
	sysConfig[TYPE_SYS_SW] = new SwConfig;
	sysConfig[TYPE_SYS_SE] = new SeConfig;
}

/**	
	@brief SBSW割付情報のセット
	@param pcSend [in] 受信文字列
	@param bufSize [in] 受信文字列サイズ
	@param serviceKind [in] サービス種別(TO_FINS_MSG_KIND型(mes_common.h))
	@return 成功／失敗
	@todo 1.	2006.01.16 [NSV660]マルチベンダ(Siemens)対応 \n
	@todo 2.	2006.04.24 [NSV660]新温調ユニット対応 \n
	@todo 3.	2006.06.28 [NSV660]計算機リンク対応 \n
	@todo 4.	2006.09.16 [NSV670]NT互換標準化対応 \n
	@todo 5.	2006.12.12 [NSV670]システムメモリ取得方法変更対応 通信無しの場合アドレスオフセットを0にする。\n
	@todo 6.	2007.01.19 [NSV671]SBSWの設定がおかしい場合落ちないように対策\n
	@todo 7.	2007.08.06 [NSV700]三菱Qシリーズ対応 チャネル取得処理を別メソッド化\n
	@todo 8.	2008.06.06 [NSV800]ユニット番号0固定→sSA2を使用\n
*/
int SBSWService::exec(char* pcSend, unsigned long bufSize, unsigned long kind)
{
	SB_SW_Data*  buf = (SB_SW_Data*)pcSend;
	
	//サイクル間隔を取得(現状は$SBに指定されているデータをセット。本来は$SB/$SW共通)
	comConfig.setSbSwCycle( buf->monitorCycle );
	comConfig.setPulseInterval( buf->pulseInterval );
	CFinsDecoder decode;
	
	///todo 4.	2006.09.16 [NSV670]NT互換標準化対応 3回ループ
	DecodeInf	decInf[SB_SW_KIND_NUM];
	PLCConfig   hostInfo[SB_SW_KIND_NUM];

	int channelNo = -1;	//チャネル番号

	for( int i = 0; i < SB_SW_KIND_NUM; i++, buf++ )
	{
		/// todo 6.	2007.01.19 ウインドウ制御エリアの設定がない場合decode.getChannelNoで必ずエラーが返るためループしない。
		if( i == TYPE_SYS_SE && buf->nWindowCtlArea == 0 ){
			continue;
		}
		
		//それぞれのホスト情報をセット
		if( buf->nHostID != 0 ){
			PLCConfig  plc(buf->nHostID);
			hostInfo[i] = plc;			
		} else {
			FINSADR  finsAddr = {buf->sSNA, buf->sSA1, buf->sSA2};	// todo 8.
			PLCConfig  plc(finsAddr);
			hostInfo[i] = plc;
		}

		// コンフィグデータバッファをリセットします。sysConfigが使用される、一番早いタイミングはここなので、ここでリセットします。
		sysConfig[i]->resetChannelData();

		sysConfig[i]->setAreaLen(buf->uLen);
		sysConfig[i]->setCycleValue(buf->monitorCycle, buf->pulseInterval);
		//ホスト情報デコード情報を作成
		decInf[i].setHost(hostInfo[i].getHostNo());
		decInf[i].setHostID(hostInfo[i].getHostNo());
		decInf[i].setModel(hostInfo[i].getHostType());
		decInf[i].setIoKind(buf->uDevType);
		
		// todo 1.	[NSV660]マルチベンダ(Siemens)対応
		decInf[i].setBlockNo(buf->nBlockNo);
		
		/// todo 5.	2006.12.12 [NSV670]システムメモリ取得方法変更対応 通信無しの場合アドレスオフセットを0にする
		if( buf->sb_sw == -1 ){
			decInf[i].setAddr( 0 );	/// 通信無しの場合先頭アドレスに0を入れる。（既存処理に準拠）
		}else{
			decInf[i].setAddr(buf->uAddress);
		}
		
		decInf[i].setNum(buf->uLen);
		decInf[i].setBit(0);

		decInf[i].setListNo(buf->uListNo);
		if( buf->uDevType == TAG_AREANO ){
			decInf[i].setTagFlg( true );			//タグ情報
		}

		int length = ( i == TYPE_SYS_SB ) ? 0 : 1; //0:SB(ビット指定) 1:SW(チャネル指定)
		decInf[i].setTypeLen(length);
			
		// todo 7. チャネル番号の取得を別メソッド化
		if( GetChannelNo( &decode, buf, hostInfo[i].getHostType(), channelNo ) ){
			// 対象のデバイス種別が見つからなかった
			return -1;
		}
		// todo 6.	2007.01.19 チャネル番号が存在しない場合 2631エラーとする
		if ( 0 > channelNo ){
			return -1;  
		}
		
		decInf[i].setChannelNo(channelNo);
		sysConfig[i]->setDecodeInf(decInf[i]);
		
		///todo 4.	2006.09.16 [NSV670]NT互換標準化対応 
		sysConfig[i]->setNTCompatible(buf->nNTCompatible);
		sysConfig[i]->SetWindowControlArea(buf->nWindowCtlArea);
	}
	
	Com_Config  *valueP = (Com_Config *)buf;
	comConfig.setSbExtFlag(valueP->sbExgFlag);
	comConfig.setSwExtFlag(valueP->swExgFlag);
	comConfig.setSysMenuNo(valueP->bcdbinFlag ? BIN_SYSMENU_DISPLAY_NO : BCD_SYSMENU_DISPLAY_NO);
	unsigned short *temp = (unsigned short *)valueP->sbExgFlag;
	
	for (int i = 0; i < SB_DATA_NUM; i++){
		if (temp[i] & 0xffff){
			sysConfig[0]->setOffset(i);
			break;
		}
	}

	temp = (unsigned short *)valueP->swExgFlag;
	for (int i = 0; i < SW_DATA_NUM; i++){
		if (temp[i] == 1){
			///todo 4.	2006.09.16 [NSV670]NT互換標準化対応 ウインドウ制御エリア
			if( sysConfig[0]->getNTCompatible() > 0 && sysConfig[0]->GetWindowControlArea() > 0 ){
				if( i >= 1 || i <= 9 ){	///< $W1～$W9
					sysConfig[2]->setOffset(i);
				}						
				sysConfig[1]->setOffset(i);
			}else{
				sysConfig[1]->setOffset(i);
			}
			break;
		}
	}

	//モニタ用データセット↓
	///todo 4.	2006.09.16 [NSV670]NT互換標準化対応 ウインドウ制御エリア対応
	for( int k = 0; k < SB_SW_KIND_NUM; k++ ){
		CNSRequestBuf* reqBuf = NULL ;
		if( decInf[k].getNum() == 0 ) continue;
		reqBuf = createRequestBuf(CprocMessage::MONITOR, decInf[k],hostInfo[k]);
		if( reqBuf == NULL ) continue;
		
		// todo 1.	[NSV660]マルチベンダ(Siemens)対応
		// 2010.01.18 [NSV840]NEX-NJ対応 サイズを6から拡張 kajikawa
		BYTE command[CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE] = {0};

		bool bRef = true;
		//アドレス/タグ情報
		reqBuf->setTagFlg( decInf[k].getTagFlg() );
		///todo 4.	2006.09.16 [NSV670]NT互換標準化対応 ウインドウ制御エリア対応
		if( k == TYPE_SYS_SB || k == TYPE_SYS_SW ){
			if(decInf[k].getTypeLen() == 0){
				//Bitなので、各先頭ビットのアドレスのみ取得する
				for(int i = 0; i < SB_DATA_NUM; i++){
					bRef = decInf[k].getCommand( i * 16, command );
					reqBuf->setData(i+1, command, decInf[k].getTypeLen());
				}
				sysConfig[k]->setAreaLen(SB_DATA_NUM); //Max
			}else{
				for(int i = 0; i < SW_DATA_NUM; i++){
					// todo 1.	2006.02.17	[NSV660]マルチベンダ(Siemens)対応
					// BYTEアドレスの連続指定対応
					if(decInf[k].isByte() == true){
						bRef = decInf[k].getCommand(i * 2, command );
					}else{
						bRef = decInf[k].getCommand(i, command );
					}
					
					reqBuf->setData(i+1, command, decInf[k].getTypeLen());
				}
				sysConfig[k]->setAreaLen(SW_DATA_NUM); //Max
			}
		}
		///ウインドウ制御エリア
		else if( k == TYPE_SYS_SE  && sysConfig[0]->GetWindowControlArea() > 0 ){
			for( int i = 0; i < SE_DATA_NUM; i++ ){			
				// todo 1.	2006.02.17	[NSV660]マルチベンダ(Siemens)対応
				// BYTEアドレスの連続指定対応
				if( decInf[k].isByte( ) == true ){
					bRef = decInf[k].getCommand( i * 2, command );
				}else{
					bRef = decInf[k].getCommand( i, command );
				}
				reqBuf->setData( i+1, command, decInf[k].getTypeLen() );
			}
			sysConfig[k]->setAreaLen( SE_DATA_NUM ); //Max
		}
		sysConfig[k]->setChannelData(reqBuf->getDataBuf(),reqBuf->getDataLen());
		delete reqBuf;

		if( bRef == false ){
			//タグ変数エラー
			sendError( NOTAG_ERROR,	decInf[k].getHost(), NULL );
			return -1;
		}
	}

	//モニタ用データセット↑
	///todo 4.	2006.09.16 [NSV670]NT互換標準化対応 3回ループ
	for( int i = 0; i < SB_SW_KIND_NUM; i++ )
	{
		//共通設定をセット
		sysConfig[i]->initEnd();
	}
	return 0;
}

/**	
	@brief 優先処理対象アドレスとそれ以外のアドレスのセット
*/
SBSWService::~SBSWService()
{
	for (int i = 0; i < SB_SW_KIND_NUM; i++)
	{
		delete sysConfig[i];
	}
}

/**	
	@brief 割付先のチャネル番号（変数種別）を取得します。
			ADDRESS_NUM構造体のnDevの値を返します。

	@param CFinsDecoder* decode
						[in] デコードクラスオブジェクトへのポインタ\n
	@param SB_SW_Data* buf
						[in] SBSW設定情報\n
	@param int nHostType 
						[in] PLC機種番号 \n
	@param int& channelNo
						[out] 取得したチャネル番号(変数種別) \n
	@return int 0：成功 
				0以外：失敗 \n
	@note	2007.08.06 [NSV700] 新規作成 \n
	@todo 1.2008.06.05 [NSV800] 横河FA-M3対応 \n
*/
int SBSWService::GetChannelNo( CFinsDecoder* decode, SB_SW_Data* buf, int nHostType, int& channelNo )
{
	// 引数チェック
	if( !decode || !buf || !&channelNo ){
		return -1;
	}
	
	char ioType[10] = {0};				// デバイス種別格納
	const StrAndParm *_table = NULL;	// デバイス種別テーブル
	
	switch( nHostType ){
	// Siemens
	case configdata::SIEMENS_S7:
		_table = IOKIND_NAME_SIEMENS;
		break;

	// 新温調	
	case configdata::EJ1:
	case configdata::E5CN:
	case configdata::E5ZN_New:
	case configdata::E5A_ER_New:
		_table = IOKIND_NAME_EJ1;
		break;

	// 三菱計算機リンク
	case configdata::MELSEC_A_C24:
		_table = IOKIND_NAME_MELSEC_A_C24;
		break;

	// 三菱Qシリーズ（MCプロトコル）
	case configdata::MELSEC_Q_MC:
		_table = IOKIND_NAME_MELSEC_Q_MC;
		break;

	// 横河FA-M3 todo 1.
	case configdata::YOKOGAWA_FA_M3:
		_table = IOKIND_NAME_FAM3;
		break;

	// OMRON/温調/三菱
	default:
		channelNo = decode->getChannelNo( ( BYTE* )buf->chStr );
		return 0;
		break;
	}

	// デバイス種別の検索処理
	::strcpy( ioType, buf->chStr );
	
	while( ( NULL != _table ) && ( NULL != _table->str ) ){
		size_t len = strlen( _table->str );
		if( 0 == strncmp( _table->str, ioType, len ) ){
			channelNo = _table->parm;
			break;
		}
		_table++;
	}
	
	// 見つからなかったのでエラー
	if( _table == NULL || _table->str == NULL ){
		return -1;
	}
	
	return 0;
	
}

bool SBSWService::sendError(int code, short host, BYTE* _finsAddr )
{
	Thread_Unsuspendable lock;
	if( code == NOTAG_ERROR ){
		CNSError err;
		const BYTE res[RESPCODE_ENDCODE_SIZE] = {0,0,0x0,0x0,0x00,0x00,0x00,0x00};
		err.set( TAGLISTCFG_ERROR_CONFIRM, host, res, 0);
	}
	return true;
}
