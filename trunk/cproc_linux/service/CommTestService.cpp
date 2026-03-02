/** @file
	@brief CIP通信テストサービス用クラス・実装部
*/
#include "CprocCommonInclude.h"

#include "CommTestService.h"
// 2008.02.18 [NSV800] 播戸:未参照includeを削除

/** 
	@brief 擬似ネットワーク層
		リクエスト生成
		CIP通信テスト用のホスト情報にエンコード
		CIP通信テスト用のコマンド情報にエンコード
		リクエストの実行を依頼

	@param  pcSend [in] コマンド文字列
	@param bufSize [in] pcSendのバッファサイズ
	@return 実行結果
*/
void CommTestService::pseudoNetworkLayer(char* pcSend, unsigned long bufSize)
{
	request = new CCipCommTestRequest;
	request->setPLCConfig( pcSend, bufSize );
	request->makeCmd( pcSend, bufSize );
	request->call();
	delete request;
}


/** 
	@brief サービス要求のデコード処理
	@param  pcSend [in] コマンド文字列
	@param bufSize [in] pcSendのバッファサイズ
	@param kind サービス種別(TO_FINS_MSG_KIND型(mes_common.h))
	@return 実行結果
*/
int CommTestService::exec(char* pcSend, unsigned long bufSize, unsigned long serviceKind )
{
	if ( pcSend == NULL ){
		return	-1;
	}

	pseudoNetworkLayer(pcSend, bufSize);

	return 0;
}
