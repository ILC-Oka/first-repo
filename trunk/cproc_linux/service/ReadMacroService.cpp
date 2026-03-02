/** @file
	@brief  一括読み出しマクロ実行クラス実装部
*/
#include "CprocCommonInclude.h"
#include "ReadMacroService.h"
#include "CFinsDecoder.h"
#include "CFinsRequestManager.h"
#include "MutexLock.h"
#include "MacroResponse.h"
using namespace protocolstate;

/**
	@brief エラー送信
	@param  code [in] エラーコード
	@param  host [in] ホスト番号
	@return true
*/

bool ReadMacroService::sendError(int code, short host)
{
	Thread_Unsuspendable lock;
	//コードに関係なく同一エラーを送信
	CNSMacroError err;
	const BYTE res[RESPCODE_ENDCODE_SIZE] = {0,0,0x11,0x0b,0x00,0x00,0x00,0x00};
	err.set(MACRO_CMD,0,res,0);
	MacroResponse  macroArea;
	macroArea.setUpdateFlag(true);
	return true;
}

/**
	@brief リクエストに対する個別処理
	@param なし
	///ReadCmemの場合、自動復帰なしにする
	@return true/false
*/
bool ReadMacroService::setAdvanceData()
{
	if( p_Request != NULL ){
		if(p_Request[0] != NULL ){
			p_Request[0]->getHostInfo().setAutoRevMode(false);
		}
	}
	return true;
}
/** 
	@brief 複合文字列デコード処理
	@param  pcSend [in] コマンド文字列
	@param bufSize [in] データサイズ
	@param serviceKind [in] サービス種別
	@return 終了コード(1 or -1)
*/
int ReadMacroService::exec(char *pcSend, unsigned long bufSize, unsigned long serviceKind)
{
	if( pcSend == NULL ) return -1;

	if( false == setMaxRequestCount(1)){
		return -1;
	}
	int code; ///< エラーの場合はエラーコードが帰ってくる
	int res = 1;
	if( (code = makeRequest(serviceKind, pcSend, 1)) < 0 ){
		res =  -1;
	}
	p_MaxCount = 0;
	free(p_Request);
	free(p_RequestBuf);
	
	return res;
}
