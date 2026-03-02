/** @file
	@brief SB/SW設定情報クラス
*/

#include "CprocCommonInclude.h"

#include "SbConfig.h"
#include "SwConfig.h"
#include "SeConfig.h"
SbSwConfigStore SbConfig::sbConfig;   ///< SBシステム監視用コンフィグ情報
SbSwConfigStore SwConfig::swConfig;   ///< SWシステム監視用コンフィグ情報
SbSwConfigStore SeConfig::seConfig;   ///< ウインドウ制御エリア システム監視用コンフィグ情報


