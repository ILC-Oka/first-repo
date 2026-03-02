/** @file
	@brief  SBSW書き込み実施クラス・宣言部
	メモリリンク対応で姑息な構成
*/
#ifndef ___SBSW_WRITE_SERVICE_H___
#define ___SBSW_WRITE_SERVICE_H___

#include "CFinsService.h"
#include "SBSWDataMemory.h"
#include "SbSwConfig.h"

/** @class
	@brief SBSW書き込み実施クラス
*/
class SBSWWriteService : public CNSService{
public:
	SBSWWriteService();
	virtual int exec(char* pcSend, unsigned long bufSize = 0, unsigned long serviceKind = 0);
	void setPulseData(void);
	void setMemLinkFlg(bool flg){memLinkFlg = flg;};
	virtual ~SBSWWriteService();
private:
	void makeRequestObj(CNSRequestBuf* requestBuf[], CNSRequest* requestObj[], int maxCnt);
	int getWriteData(void);
	
	///2006.9.15 NT互換対応 NT用書き込み処理関数
	int		getWriteNTData( CNSRequestBuf* requestBuf[], CNSRequestBuf* requestBufMemLink[] );
	void	execNT( void );				///<2006.9.15 NT互換対応 NT用書き込み実行処理
	void	clearFlg( int i );			///<2006.9.15 NT互換対応 フラグ更新処理関数

	SBSWDataMemory      *mem[2];  ///< $SB/$SW領域アクセサ
	///2006.9.15 NT互換対応 ウインドウ制御エリア対応 配列要素数を２から３へ
	SbSwConfig          *config[3];				///< $SB/$SW設定値
	CNSRequest          *cmdObj[3];				///< 書込要求実行クラス
	CNSRequest          *cmdMemLinkObj[3];		///< メモリリンク通知処理実行クラス
	bool memLinkFlg;  ///< メモリリンク使用フラグ
};

#endif //___SBSW_WRITE_SERVICE_H___


