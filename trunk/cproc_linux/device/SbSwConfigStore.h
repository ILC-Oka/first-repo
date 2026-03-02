/** @file
	@brief デバイス初期設定クラス（インターフェイス）・宣言部
*/
#ifndef ___SBSW_CONFIG__STORE_H___
#define ___SBSW_CONFIG__STORE_H___

#include "DeviceConfig.h"
#include "PLCConfig.h"

#include "MutexLock.h"
#include "CNSDecoder.h"
#include "mes_common.h"
#include "ConfigData.h"
#include "CBinBuff.h"

using namespace CprocMessage;
/**
定数定義
*/
const int COMMAND_FORMAT_BYTES = 4;


/** @class
	@brief デバイス初期設定クラス
*/
class SbSwConfigStore{
public:
	/// コンストラクタ
	SbSwConfigStore() : setFlg(false), offset(0), areaLen(0),cfgChannelData(256){
		memset(&dataMutex, 0, sizeof(pthread_mutex_t));
		pthread_mutex_init(&dataMutex, NULL);
// 2006.03.08	[NSV623A]NT互換開発
		nRunSignalUpdate = 1;
	}
	/// データセットチェック
	bool  initCheck(){
		MutexLock lock(&dataMutex);
		return setFlg;
	}
	/// 初期化終了フラグセット
	void  setInitFlg(bool _flg){
		MutexLock lock(&dataMutex);
		setFlg = _flg;
	}
	/// エリア領域長セット
	void setAreaLen(unsigned short uLen){
		areaLen = uLen;
	}
	/// pulse更新回数セット
	void  setPulseInterval(int _cycle){ConfigData::setPulseInterval(_cycle);}
	/// sbswサイクル回数セット
	void  setSbSwCycle(int _cycle){ConfigData::setSbSwCycle(_cycle);}
	void setDecodeInf(DecodeInf& _dec){
		decodeInf = _dec;
	}
	/// オフセットのセット
	virtual void setOffset(int _offset) {offset = _offset;}
	/// 読み出し要素数取得
	unsigned short getAreaLen() const{return areaLen;}
	/// sbswサイクル回数取得
	int getSbSwCycle() const
		{
			PLCConfig  hostInfo(decodeInf.getHost());
			return (hostInfo.getComCycle() * ConfigData::getSbSwCycle());
		}
	/// pulse更新回数取得
	int getPulseInterval() const {return ConfigData::getPulseInterval();}
	DecodeInf& getDecodeInf(){return decodeInf;};
	/// ホスト番号の取得
	virtual int getHostNo(void) const { return decodeInf.getHost(); }
	/// オフセットの取得
	virtual int getOffset(void) const {return offset;}
	/// システムメニューの画面番号(先頭)セット
	void setSysMenuNo(int _no) {ConfigData::setSysMenuNo(_no);}
	/// システムメニューの画面番号(先頭)取得
	int getSysMenuNo() {return ConfigData::getSysMenuNo();}
	/// SBSW設定アドレスデータのリセット
	void resetChannelData()
	{
		cfgChannelData.clear();
	}
	/// SBSW設定アドレスデータの保持
	void setChannelData(const BYTE *_data, int len)
	{
		if( _data == NULL || len <= 0 ) return;
		cfgChannelData.append(_data,len);
	}
	/// SBSW割付アドレス一覧取得
	CBinBuff& getChannelData(){return cfgChannelData;}

// 2006.02.17	[NSV623A]NT互換開発
	void setNTCompatible(short nNT){
		nNTCompatible = nNT;
	}
	short getNTCompatible(){
		return nNTCompatible;
	}
	///ウインドウ制御エリアの設定
	void SetWindowControlArea( short nWin ){
		nWindowCtlArea = nWin;
	}
	short GetWindowControlArea( ){
		return nWindowCtlArea;
	}

// 2006.03.08	[NSV623A]NT互換開発
	void setRunSignalUpdate(short nOn){
		nRunSignalUpdate = nOn;
	}
	short getRunSignalUpdate(){
		return nRunSignalUpdate;
	}
// 2006.09.23	[NSV660B]
	void setInitialFlag(BOOL bInit){ bInitialFlag = bInit; }
	BOOL getInitialFlag(){ return bInitialFlag; }

	/// デストラクタ
	~SbSwConfigStore(){}
private:
	DecodeInf   decodeInf;                  ///< モニタ先ホストデコード情報
	int offset;                             ///< 使用するアドレスの先頭からのオフセット
	unsigned short  areaLen;                ///< 領域長
	bool setFlg;                            ///< 初期化終了フラグ
	BYTE command[COMMAND_FORMAT_BYTES];		///< コマンド作成用文字列
	pthread_mutex_t dataMutex;
	CBinBuff  cfgChannelData;

// 2006.02.17	[NSV623A]NT互換開発
	short nNTCompatible;

// 2006.03.08	[NSV623A]NT互換開発
	short nRunSignalUpdate;
	short nWindowCtlArea;
// 2006.09.23	[NSV660B]
	BOOL bInitialFlag;

};

#endif //___SBSW_CONFIG__STORE_H___


