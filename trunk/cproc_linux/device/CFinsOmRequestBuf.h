/** @file
	@brief デバイスレイヤ・コマンド作成用バッファクラス・宣言部
*/
#ifndef  __CFINS_OM_REQUEST_BUF_H__
#define  __CFINS_OM_REQUEST_BUF_H__

#include "CFinsRequestBuf.h"

/** @class
	@brief デバイスレイヤ・コマンド作成用バッファクラス
	通常モニタデータセット時使用
*/
class CFinsOmRequestBuf : public CFinsRequestBuf {
public:
	/// コンストラクタ
	CFinsOmRequestBuf(){}
	CFinsOmRequestBuf(int cmdFormat, int serialFlg):CFinsRequestBuf(cmdFormat, serialFlg){}
	/// 送信コマンド情報のセット
	virtual bool setData(unsigned short _id, const BYTE *_data, short typeLen);

	///登録アドレス情報の取得(データ長)
	virtual int getDataLen(){return regAddressData.getLen();};
	///登録アドレス情報の取得(データ)
	virtual const BYTE* getDataBuf(){return regAddressData.getBuffer();};
	/// デストラクタ
	virtual ~CFinsOmRequestBuf(){}
private:
	/// アドレスを種別に応じて振り分ける
	bool classifyData(int cmdType, BYTE* _data);
	/// アドレス情報を取得する
	WORD getAddresType(const BYTE *data, BYTE *trData);
	/// 書き込み用データセット(0101+0102Bit)
	bool setWrite0102BitData(unsigned short _id, const BYTE *_data);
	/// 書き込み用データセット(0102Bit)
	bool setWrite0102BitSetData(unsigned short _id, const BYTE *_data);
	
	//[NSV821C] Modbus0101ビット読み込み対応
	/// 読み込み用データセット(0101Bit)
	bool setRead0101BitSetData(unsigned short _id, const BYTE *_data);

};

#endif //__CFINS_REQUEST_BUF_H__

