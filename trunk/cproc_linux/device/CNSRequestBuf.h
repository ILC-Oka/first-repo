/** @file
	@brief デバイスレイヤ・リクエスト生成用バッファクラスのインターフェイス
*/

#ifndef  __CNS_REQUEST_BUF_H__
#define  __CNS_REQUEST_BUF_H__

#include "nsconst.h"
using namespace configdata;
#include "CBinBuff.h"
#include "AddressDataType.h"

/** @class
	@デバイスレイヤ・リクエスト生成用バッファクラスのインターフェイス
*/
class CNSRequestBuf {
private:
	int commandKind;  	///< モニターコマンド識別子(非モニタの場合は-1)
	int bSerialFlg; 	///< シリアルホストかどうかのフラグ
	short hostID;		///< ホストID
	bool m_bTagFlg;		///< タグ情報フラグ 1:Tag,0:アドレス
	// [NSV840]NEX-NJ対応
	BYTE AddressTag[RESPCODE_ADDRESS_SIZE];	///<NEX/CJ2のタグ通信の場合のみVM、NEXのCJ互換エリア/CJ2のアドレス通信の場合はFINSフォーマット


protected:
	CBinBuff regAddressData;  ///< 登録されたアドレスデータ
	CBinBuff *preRegAddress;  ///< 優先処理対象のアドレスデータ
	CBinBuff *dwordAddress;  ///< 2ワード扱いのアドレスデータ()
	CBinBuff nomalRegAddress; ///< 通常登録アドレス
	AddressDataType type;  ///< 共有メモリへのレスポンス位置情報h
	

public:
	/// コンストラクタ
	CNSRequestBuf() : commandKind(configdata::NO_SET),hostID(-1),bSerialFlg(0),m_bTagFlg(0){
		preRegAddress = dwordAddress = NULL;
		// 2010.02.25	[NSV840]NEX-NJ対応
		memset(AddressTag, 0x00, sizeof(AddressTag));
	}
	CNSRequestBuf(int _format, int serialFlg) : commandKind(_format),hostID(-1), bSerialFlg(serialFlg),m_bTagFlg(0){
		preRegAddress = dwordAddress = NULL;
		// 2010.02.25	[NSV840]NEX-NJ対応
		memset(AddressTag, 0x00, sizeof(AddressTag));
	}
	
	/// デストラクタ
	virtual ~CNSRequestBuf(){
		if( preRegAddress != NULL ) delete preRegAddress;
		if( dwordAddress != NULL ) delete dwordAddress;
	}
	/// 登録アドレス情報のセット
	virtual bool setData(unsigned short _id, const BYTE *_data, short typeLen) = 0;
	/// 登録アドレス長の取得
	virtual int getDataLen() = 0;
	/// 登録アドレスの取得(データ)
	virtual const BYTE* getDataBuf() = 0;
	/// 登録アドレス情報の取得
	virtual AddressDataType& getRegAddressInfo() = 0;
	/// 優先処理対象用バッファの取得
	virtual CBinBuff* getPriorAddressBuf() = 0;
	/// 優先処理以外のバッファの取得
	virtual CBinBuff* getNomarlAddressBuf() = 0;
	/// 2ワード扱いのデータバッファ取得
	virtual CBinBuff* getDwordAddressBuf() = 0;

	
	virtual void clearInfo(){
		commandKind = configdata::NO_SET;
		hostID = -1;
		regAddressData.clear();
		nomalRegAddress.clear();
		if( preRegAddress != NULL ){
			delete preRegAddress;
			preRegAddress = NULL;
		}
		if( dwordAddress != NULL ){
			delete dwordAddress;
			dwordAddress = NULL;
		}
		type.dataClear();
	}
	/****** コンフィグ情報設定／取得用 ****/
	/// モニターコマンド識別子をセットする
	virtual void setCommandKind(int _kind){commandKind = _kind;}
	/// モニターコマンド識別子を取得する
	virtual int getCommandKind() const {return commandKind;}
	/// ホストIDのセット
	virtual void setHostNo( short _host ){hostID = _host;}
	/// ホストIDの取得
	virtual short getHostNo(){return hostID;};
	/// シリアルホストフラグのセット
	virtual void setSerialFlg(int flg){bSerialFlg = flg;}
	/// シリアルホストフラグのセット
	virtual int getSerialFlg(){return bSerialFlg;}

#ifdef NB_V1//暫定 ：6.6のツールチェイン対応 戻り値があるのにreturnしていない
	void setTagFlg( bool bTagFlg ){ m_bTagFlg |= bTagFlg;}
#else
	bool setTagFlg( bool bTagFlg ){ m_bTagFlg |= bTagFlg;}
#endif	

	bool getTagFlg(){ return m_bTagFlg;}
	
		//[NSV840]NEX-NJ対応  エラーダイアログにタグ名を表示させる
	void getAddressTag(BYTE *cmd){
		//VM情報もしくはFINSフォーマットアドレス情報
		memcpy( cmd, AddressTag, sizeof(AddressTag));
	}
	void setAddressTag(BYTE *cmd,int size){
		//VM情報もしくはFINSフォーマットアドレス情報
		memcpy( AddressTag, cmd, size);
	}

};
#endif //__CNS_REQUEST_BUF_H__
