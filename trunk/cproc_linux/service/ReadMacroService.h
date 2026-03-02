/** @file
	@brief  一括読み出しマクロ実行クラス・宣言部
*/
#ifndef ___READ_MACRO_SERVICE_H___
#define ___READ_MACRO_SERVICE_H___

#include "CFinsService.h"
#include "CFinsMessageQueue.h"

/** @class
	@brief 一括読み出しマクロ実行クラス
*/
class ReadMacroService : public CFinsService{
private:
	virtual bool setAdvanceData();
	virtual bool sendError(int code, short host);
public:
	ReadMacroService(){}
	virtual ~ReadMacroService(){}
	virtual int exec(char *pcSend, unsigned long bufSize, unsigned long serviceKind);
};

#endif //___READ_MACRO_SERVICE_H___


