/** @file
	@brief プロトコルレイヤ・ビット指定0102送信要求コマンドクラス・宣言部
	@note	2008.01.10 ビット書き込みに対応するため新規作成
*/
#ifndef  __CFINS_BITSET0102REQUEST_H__
#define  __CFINS_BITSET0102REQUEST_H__


#include <CFinsRequest.h>

/** @class	CFinsBitSet0102Request
	@brief	プロトコルレイヤ・ビット指定0102送信要求コマンドクラス・宣言部
			0102の連続ビット書き込み対応
			
	@note	2008.01.10 ビット書き込みに対応するため新規作成
*/
class CFinsBitSet0102Request : public CFinsRequest {
public:
	/// コンストラクタ
	CFinsBitSet0102Request( );
	/// デストラクタ
	CFinsBitSet0102Request(CNSPort *_port);
	/// アドレス情報のセット
	virtual bool setData(const BYTE* _data, int len, AddressDataType& regData);
	/// コマンド送受信
	virtual bool call();
	/// コマンド情報のクリア
	virtual void clear();
	/// レスポンス用オブジェクトを取得する
	virtual void setCmdType(int _type){
		CNSRequest::setCmdType(_type);
		CFinsRequest::getWriteRespObj(&resObj, _type);
	}
	/// ホスト情報の設定
	virtual void setHostInfo(PLCConfig& _plc){
		_plc.setFrameSize(_plc.get0102FrameSize());
		CFinsRequest::setHostInfo(_plc);
	}
	/// デストラクタ
	virtual ~CFinsBitSet0102Request(){
		if( resObj != NULL ) delete resObj;
	}
private:
	/// コマンドの最初のデータをセットする（すでに存在している場合は追加）
	bool setStartData(BYTE *address, BYTE Data);
	/// コマンドを取得する
	int GetCmdBuf( BYTE* _buf );
	/// 連続ビットアドレスかどうかチェックする
	BOOL CheckContinueAddress( const BYTE* src, const BYTE* dst );
	/// 共有メモリへの書き込みデータを作成する
	BOOL MakeWriteResponseData( BYTE* command, const BYTE* cmdBuf, SHORT* data, int num );
private:
	CNSResponseSetter*  resObj;  ///< レスポンス解析用オブジェクトのポインタ
};

#endif //__CFINS_BITSET0102REQUEST_H__
