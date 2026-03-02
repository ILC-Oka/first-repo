/** @file
	@brief デバイスレイヤ・コマンド作成用バッファクラス・宣言部
*/
#ifndef  __CFINS_EXREQUEST_BUF_H__
#define  __CFINS_EXREQUEST_BUF_H__

#include "CNSRequestBuf.h"

/** @class
	@brief デバイスレイヤ・コマンド作成用バッファクラス
	通常モニタデータセット時使用
*/
class CFinsExRequestBuf : public CNSRequestBuf {
public:
	/// コンストラクタ
	CFinsExRequestBuf(){}
	CFinsExRequestBuf(int cmdFormat, int serialFlg):CNSRequestBuf(cmdFormat, serialFlg){}
	/// 送信コマンド情報のセット
	virtual bool setData(unsigned short _id, const BYTE *_data, short typeLen);

	///登録アドレス情報の取得(データ長)
	virtual int getDataLen(){return regAddressData.getLen();};
	///登録アドレス情報の取得(データ)
	virtual const BYTE* getDataBuf(){return regAddressData.getBuffer();};
	///登録アドレス情報の取得
	virtual AddressDataType& getRegAddressInfo(){return type;};
	/// 優先処理対象用バッファの取得
	virtual CBinBuff* getPriorAddressBuf();
	/// 優先処理以外のバッファの取得
	virtual CBinBuff* getNomarlAddressBuf();
	/// 2ワード扱いのデータバッファ取得
	virtual CBinBuff* getDwordAddressBuf();

	/// デストラクタ
	virtual ~CFinsExRequestBuf(){
#if 0
		if( preRegAddress != NULL ) delete preRegAddress;
#endif
	}
private:
	/// アドレス情報を取得する
	WORD getAddresType(const BYTE *data, BYTE *trData);
	/// 書き込み用データセット(0102Bit)
	bool setWrite0102BitData(unsigned short _id, const BYTE *_data);

};

#endif //__CFINS_EXREQUEST_BUF_H__

