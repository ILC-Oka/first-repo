/** @file
	@brief SW設定情報クラス・宣言部
*/
#ifndef ___SW_CONFIG_H___
#define ___SW_CONFIG_H___

#include "SbSwConfig.h"

/** @class
	@brief SW設定情報クラス
*/
class SwConfig : public SbSwConfig {
public:
	///コンストラクタ
	SwConfig():SbSwConfig(&swConfig){}
	///共有メモリエリア取得(データ用)
	virtual WORD *getDataArea() const { return getSwArea();}
	///共有メモリエリア取得(拡張フラグ用)	
	virtual const SHORT *getExtFlag() const { return getSwExtFlag(); }
	///共有メモリエリア取得(更新フラグ用)	
	virtual WORD *getUpdateFlag() const { return getSwUpdateFlag(); }
	/// システムメニューの画面番号(先頭)取得
	int getSysMenuNo() {return swConfig.getSysMenuNo();}
	///デストラクタ
	virtual ~SwConfig(){}
private:
	static  SbSwConfigStore   swConfig;  ///< SWシステム監視用情報
};

#endif //___SW_CONFIG_H___


