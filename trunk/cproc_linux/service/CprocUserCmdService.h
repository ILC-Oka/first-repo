/** @file
	@brief  ユーザ指定コマンド用Finsデバイスサービスクラス・宣言部
*/
#ifndef ___CPROC_USERCMD_SERVICE_H___
#define ___CPROC_USERCMD_SERVICE_H___

#include "CFinsService.h"
#include "cproccipfinscapsule.h"

/// CPROC内で発生したエラーについて、RUNにCIP-FINSカプセル化コマンドに対するエラーレスポンスを返す
/// (CIPホストから戻ってきたエラーは、Protocol層で処理される)
void makeCipFinsError( int code );

/** @class
	@brief 書き込み用Finsデバイスサービスクラス
	デコード不要な生のFINSコマンドを発行する
*/
class CprocUserCmdService : public CFinsService{
private:
	short	protocol_type;

private:
	/// RUNからのコマンドデータをデコードし、デコード情報にセット
	virtual BYTE* decode(BYTE* _host, DecodeInf& inf);
	/// デコード情報を元にリクエストバッファを準備
	virtual BYTE* setDecodeData(DecodeInf& inf, int dataCount, BYTE* _data, CNSRequestBuf* request, bool& errorFlag);
	/// リクエストバッファにデータを格納
	virtual bool setAdvanceData();
	/// エラー時にRUNにエラーレスポンスを返す
	virtual bool sendError(int code, short host);

public:
	/// コンストラクタ
	CprocUserCmdService(){}
	/// デストラクタ
	virtual ~CprocUserCmdService(){}

	/// サービスの実行(CPROCのメイン関数より呼び出される)
	virtual int exec(char *pcSend, unsigned long bufSize, unsigned long serviceKind);

};

#endif //___CFINS_USERCMD_SERVICE_H___


