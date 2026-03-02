/** @file
	@brief 通信プロセスからモニター結果を受信するクラスのインターフェイス
*/

#ifndef __CNS_RESPONSE_GETTER_H__
#define __CNS_RESPONSE_GETTER_H__


/** @class
	@brief 通信プロセスから結果を受信するクラスのインターフェイス
*/
class CNSResponseGetter {
public:
	/// コンストラクタ
	CNSResponseGetter(){}
	/// レスポンスデータの有無をチェックする
	virtual bool hasResult() = 0;
	/// レスポンスデータを取得する
	virtual bool result(unsigned short _id, unsigned char *buf, int proc) = 0;
	/// デストラクタ
	virtual ~CNSResponseGetter(){}
};

#endif //__CNS_RESPONSE_GETTER_H__
