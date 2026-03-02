/** @file
	@brief ウインドウ制御エリア 設定情報クラス・宣言部
*/
#ifndef ___SE_CONFIG_H___
#define ___SE_CONFIG_H___

#include "SbSwConfig.h"
#include "SwConfig.h"

/** @class
	@brief ウインドウ制御エリア設定情報クラス\n
	ウインドウ制御エリアは$SW1～$SW9の領域を使用するため既存の$SWの領域を参照する。\n
*/
class SeConfig : public SbSwConfig {
public:
	///コンストラクタ
	SeConfig():SbSwConfig(&seConfig){}
	///共有メモリエリア取得(データ用)
	virtual WORD *getDataArea() const { return getSwArea();}
	///共有メモリエリア取得(拡張フラグ用)	
	virtual const SHORT *getExtFlag() const { return getSwExtFlag(); }
	///共有メモリエリア取得(更新フラグ用)	
	virtual WORD *getUpdateFlag() const { return getSwUpdateFlag(); }
	/// システムメニューの画面番号(先頭)取得
	int getSysMenuNo() {return seConfig.getSysMenuNo();}
	///デストラクタ
	virtual ~SeConfig(){}
private:
	static  SbSwConfigStore   seConfig;  ///< システム監視用情報
};

#endif //___SE_CONFIG_H___


