/** @file
	@brief デバイスレイヤ・コマンド作成用バッファクラス・宣言部
*/
#ifndef  __CFINS_FA_M3REQUEST_BUF_H__
#define  __CFINS_FA_M3REQUEST_BUF_H__

#include "CFinsRequestBuf.h"

/** @class
	@brief デバイスレイヤ・コマンド作成用バッファクラス
	通常モニタデータセット時使用
*/
class CFinsFA_M3RequestBuf : public CFinsRequestBuf {
public:
	/// コンストラクタ
	CFinsFA_M3RequestBuf(){}
	CFinsFA_M3RequestBuf(int cmdFormat, int serialFlg):CFinsRequestBuf(cmdFormat, serialFlg){}
	/// 送信コマンド情報のセット
	virtual bool setData(unsigned short _id, const BYTE *_data, short typeLen);

	/// 優先処理対象用バッファの取得
	virtual CBinBuff* getPriorAddressBuf();
	/// 優先処理以外のバッファの取得
	virtual CBinBuff* getNomarlAddressBuf();
	/// 2ワード扱いのデータバッファ取得
	virtual CBinBuff* getDwordAddressBuf();

	/// デストラクタ
	virtual ~CFinsFA_M3RequestBuf(){}
#if 0
		if( preRegAddress != NULL ) delete preRegAddress;
#endif
//	}
private:
	/// アドレス情報を取得する
	WORD getAddresType(const BYTE *data, BYTE *trData);
	/// 書き込み用データセット(0102Bit)
	bool setWrite0102BitData(unsigned short _id, const BYTE *_data);

};

#endif //__CFINS_FA_M3REQUEST_BUF_H__

