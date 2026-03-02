/** @file
	@brief プロトコルレイヤ・コマンド受信処理クラスのインターフェイス
*/

#ifndef __CNS_RESPONSE_SETTER_H__
#define __CNS_RESPONSE_SETTER_H__


/** @class
	@brief プロトコルレイヤ・コマンド受信処理クラスのインターフェイス
*/
class CNSResponseSetter {
public:
	/// コンストラクタ
	CNSResponseSetter(){}
	/// Finsコマンドのレスポンスを共有メモリにセットする
	virtual bool set(short _host, unsigned char *buf, int size, int _cmdType, int hostType,unsigned char* finsAddr) = 0;
	/// デストラクタ
	virtual ~CNSResponseSetter(){}
};

#endif //__CNS_RESPONSE_SETTER_H__
