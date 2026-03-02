/** @file
	@brief  書き込み用Finsデバイスサービスクラス・実装部
*/
#include "CprocCommonInclude.h"
#include "CFinsWriteService.h"
#include "CFinsDecoder.h"
#include "nsconst.h"
#include "CNSError.h"
#include "MonitorControl.h"
#include "CFinsRequestManager.h"
#include "MutexLock.h"
#include "AptComDef.h"

using namespace protocolstate;


/**
	@brief エラー送信
	@param  code [in] エラーコード
	@param  host [in] ホスト番号
	@return true/false
*/

bool CFinsWriteService::sendError(int code, short host )
{
	return sendError( code, host, NULL );
}

bool CFinsWriteService::sendError(int code, short host, BYTE* _finsAddr )
{
	//ホスト異常
	Thread_Unsuspendable lock;
	if( code == UNKNOWN_HOST ){
		CNSError err;
		const BYTE res[RESPCODE_ENDCODE_SIZE] = {0,0,0x0,0x0, 0x00,0x00,0x00,0x00};
		err.set( HOST_FILE_ERROR_CONFIRM, host, res, 0);
	}else if( code == COMMAND_NOTFOUND ){
		const BYTE res[RESPCODE_ENDCODE_SIZE] = {0,0,0x11,0x02, 0x00,0x00,0x00,0x00};
		CNSError err;
		err.set( host, res, 0);
	}else if( code == DATATYPE_ERROR ){
		BYTE finsAddr[RESPCODE_ADDRESS_SIZE];
		memset( finsAddr, 0x00, sizeof(finsAddr) );
		if( _finsAddr != NULL ){
			memcpy( finsAddr, _finsAddr, sizeof(DWORD) );
		}
		const BYTE res[RESPCODE_ENDCODE_SIZE] = {0,0,0x0,0x0,0x00,0x00,0x00,0x00};
		CNSError err;
		err.set( TAGTYPE_ERROR_CONFIRM, host, res, finsAddr,  0);
	}else if( code == NOTAG_ERROR ){
		CNSError err;
		const BYTE res[RESPCODE_ENDCODE_SIZE] = {0,0,0x0,0x0,0x00,0x00,0x00,0x00};
		err.set( TAGLISTCFG_ERROR_CONFIRM, host, res, 0);
	}
	/* それ以外はエラー送信なし */
	return true;
}

/**
	@brief リクエストに対する個別処理
	@param  なし
	@return true
*/
bool CFinsWriteService::setAdvanceData()
{
	/* 特になにもしない */
	return true;
}

/**
	@breif デコード処理
	@param _host [in] デコード対象文字列
	@param inf [out]デコード情報
	@return 次のデコード対象文字列(MON_CONTENT)
*/
BYTE* CFinsWriteService::decode(BYTE* _host,DecodeInf& inf)
{
	if( _host == NULL ) return (BYTE*)false;
	CFinsDecoder decoder;
	MON_CONTENS *buf = (MON_CONTENS *)_host;
	inf.setNum(buf->len/2);
	decoder.decode((BYTE*)buf->host, inf);
	/// メモリリンクの書き込みではホスト番号を変更する
	if (0 == inf.getHost()){
		ConfigData cfg;
		if (0 != cfg.getMemoryLinkInfo()){
			inf.setHost(cfg.getMemoryLinkInfo());
		}
	}
	( inf.getHost() == -2 ) ? buf++ : buf;
	return (BYTE*)buf;
}

/**
	@breif データセットをセットする
	@param inf [in] デコード情報
	@param dataCount [in] トータルセットデータ数
	@param _data [in] データ
	@param requestBuf [in] データをセットするリクエスト作成用バッファ
	@return 
	@todo 1.	2006.01.16 [NSV660]マルチベンダ(Siemens)対応
*/
BYTE* CFinsWriteService::setDecodeData(DecodeInf& inf, int dataCount, BYTE* _data, CNSRequestBuf* request, bool& errorFlag)
{
	if( _data == NULL || request == NULL ) return _data;

	// 2010.01.18 [NSV840]NEX-NJ対応 サイズを6から拡張 kajikawa
	BYTE command[CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE];
	
	//[NSV840]NEX-NJ対応 エラーダイアログにタグ名を表示させる
	BYTE temp_AddressTag[RESPCODE_ADDRESS_SIZE];

	//アドレス/タグ情報
	request->setTagFlg( inf.getTagFlg() );
	inf.getAddressTag(temp_AddressTag);
	request->setAddressTag(temp_AddressTag,sizeof(temp_AddressTag));

	MON_CONTENS *buf = (MON_CONTENS *)_data;
	bool bRef = inf.getCommand(0, command );
	if ( bRef == false ){
		short host = inf.getHost();
		PLCConfig  hostInfo(host);
		if( !hostInfo.getAutoRevMode()  && (false == errorFlag) ){
			//自動復帰なしのときのみエラーメッセージを表示する。
			//アドレス取得失敗エラー(タグ)
			sendError( NOTAG_ERROR, inf.getHost() );
			errorFlag=true;
		}
	}
	
	unsigned short wData = buf->spare;
	buf++;
	if( false == request->setData(wData, command, inf.getTypeLen())){
		buf = NULL;
	}else{	
		if( inf.getNum() == 2 || inf.getNum() == 4 ){
		 	for( int i = 1; i < inf.getNum(); i++ ){
				dataCount++;
#ifdef _LINUX
				unsigned short parm = *((short *)buf);
#else
				unsigned short parm = BIN2SHORT((char *)buf);
#endif
				inf.getCommand( i ,command );
				request->setData(parm, command, inf.getTypeLen());
				// 連続書き込み指定
				buf = (MON_CONTENS *)((char*)buf+sizeof(short));
			}
		}
	}
	return (BYTE*)buf;
}

/** 
	@brief 複合文字列デコード処理
	@param  pcSend [in] コマンド文字列
	@param bufSize [in] pcSendのバッファサイズ
	@param kind [in ] サービス種別(TO_FINS_MSG_KIND型(mes_common.h))
	@return モニタ登録したチャネル数
*/
int CFinsWriteService::exec(char *pcSend, unsigned long bufSize,unsigned long kind)
{
	if( pcSend == NULL ) return -1;
	ConfigData config;
	int count = config.getHostNum() * 3 + 2; //生成されうるコマンド数(0102,2301,0102Bit,SB,SW)
	if( false == setMaxRequestCount(count)){
		return -1;
	}
	unsigned short bufNum;
	bufNum = *((short *)pcSend);
	int code; 
	int res = 1;
	if( (code = makeRequest(kind, (char*)(pcSend+sizeof(short)), bufNum ))< 0 ){
		res =  -1;
	}
	p_MaxCount = 0;
	free(p_Request);
	free(p_RequestBuf);
	
	return res;
}

