/** @file
	@brief SB設定情報クラス・宣言部
*/
#ifndef ___SB_CONFIG_H___
#define ___SB_CONFIG_H___

#include "SbSwConfig.h"


/** @class
	@brief SB設定情報クラス
*/
class SbConfig : public SbSwConfig {
public:
	///コンストラクタ
	SbConfig():SbSwConfig(&sbConfig){}
	///共有メモリエリア取得(データ用)
	virtual WORD *getDataArea() const { return getSbArea(); }
	///共有メモリエリア取得(拡張フラグ用)	
	virtual const SHORT *getExtFlag() const { return getSbExtFlag(); }
	///共有メモリエリア取得(更新フラグ用)	
	virtual WORD *getUpdateFlag() const { return getSbUpdateFlag(); }
	///デストラクタ
	virtual ~SbConfig(){}
private:
	static  SbSwConfigStore   sbConfig;  ///< SBシステム監視用情報
};

#endif //__FINSADDR_H__


