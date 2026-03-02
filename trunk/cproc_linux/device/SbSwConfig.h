/** @file
	@brief SB/SW設定情報クラス・宣言部
*/
#ifndef ___SBSW_CONFIG_H___
#define ___SBSW_CONFIG_H___

#include "DeviceConfig.h"
#include "SbSwConfigStore.h"
#include "CBinBuff.h"

/**
定数定義
*/

/** @class
	@brief SBSW設定情報クラス

	@todo 1.	2006.9.16 [NSV670]NT互換標準化対応
*/
class SbSwConfig : public DeviceConfig {
public:
	///コンストラクタ
	SbSwConfig(SbSwConfigStore  * _obj):configObj(_obj){}
	///監視エリア長セット
	void setAreaLen(unsigned short uLen)
		{configObj->setAreaLen(uLen);}

	///初期化終了通知
	void initEnd(){ configObj->setInitFlg(true); }
	///監視領域長取得
	unsigned short getAreaLen() const { return configObj->getAreaLen(); }
	///監視ホスト番号取得
	virtual int getHostNo(void) const { return configObj->getHostNo(); }
	///共通設定値セット(監視サイクル回数、通信信号間隔)
	int setCycleValue(int _cycle, int _pulse){
		configObj->setSbSwCycle(_cycle);
		configObj->setPulseInterval(_pulse);
		return 0;
	}

	///サイクル回数取得
	int getCycle() const {return configObj->getSbSwCycle();}
	///運転信号間隔取得
	int getPulseInterval() const {return configObj->getPulseInterval();}
	///情報取得チェック
	bool isInit() const{return configObj->initCheck();}
	void setDecodeInf(DecodeInf& _dec){configObj->setDecodeInf(_dec);}
	DecodeInf&  getDecodeInf(){return configObj->getDecodeInf();}
	int getOffset() const {return configObj->getOffset();}
	void setOffset(int _offset) {configObj->setOffset(_offset);}

	/// SBSW設定アドレスデータリセット
	virtual void resetChannelData(){configObj->resetChannelData();}
	/// SBSW設定アドレスデータ作成
	virtual void setChannelData(const BYTE *_data, int len){configObj->setChannelData(_data, len);}
	/// SBSW設定アドレスデータ取得
	virtual const BYTE* getChannelData(){return configObj->getChannelData().getBuffer();}
	virtual WORD *getDataArea() const = 0;
	virtual const SHORT *getExtFlag() const = 0;
	virtual WORD *getUpdateFlag() const = 0;

/// todo 1.2006.9.16 [NSV670]NT互換標準化対応 NT互換設定 設定/取得
	void	setNTCompatible( short nNT ){ configObj->setNTCompatible( nNT ); }
	short	getNTCompatible( ){ return configObj->getNTCompatible( );}
	void	SetWindowControlArea( short nWin ){ configObj->SetWindowControlArea( nWin ); }
	short	GetWindowControlArea( ){ return configObj->GetWindowControlArea( );}
// 2006.09.23	[NSV660B]
	void setInitialFlag(BOOL bInit){ configObj->setInitialFlag(bInit); }
	BOOL getInitialFlag(){ return configObj->getInitialFlag(); }

/// todo 1.2006.9.16 [NSV670]NT互換標準化対応 稼働状況 設定/取得
	void	setRunSignalUpdate( short nOn ){ configObj->setRunSignalUpdate( nOn ); }
	short	getRunSignalUpdate(){ return configObj->getRunSignalUpdate( ); }

	virtual ~SbSwConfig(){}

protected:
	///共有メモリデータエリア取得
	unsigned short	*getSbArea() const {return getTable().getSbArea();}
	unsigned short	*getSwArea() const {return getTable().getSwArea();}
	const short *getSbExtFlag() const {return getTable().getSbExtFlag();}
	const short *getSwExtFlag() const {return getTable().getSwExtFlag();}
	WORD *getSbUpdateFlag() const {return getTable().getSbUpdateFlag();}
	WORD *getSwUpdateFlag() const {return getTable().getSwUpdateFlag();}
	
private:
	SbSwConfigStore  *configObj;
};

#endif //__FINSADDR_H__


