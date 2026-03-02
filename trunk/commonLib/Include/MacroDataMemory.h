/** @file
@brief OS-9共有メモリ処理クラス(マクロ用)・宣言部
*/
#ifndef  __MACRO_DATAMEMORY_H__
#define  __MACRO_DATAMEMORY_H__

#include "SharedMemory.h"
#include "EventCtrl.h"

/** @class
	@brief OS-9共有メモリ処理クラス
*/
class MacroDataMemory :public SharedMemory{
public:
	MacroDataMemory():mem_point(getPoint()){}
	virtual ~MacroDataMemory(){}
	virtual bool set(unsigned short id, const BYTE* data, int proc = -1);
	virtual bool get(unsigned short id, BYTE* data, int proc = -1);
	bool hasResult();
	bool areaLock();
	bool areaUnlock();
	void setUpdateFlag(bool _flg);
	bool getUpdateFlag();
	virtual void clear();
private:
	memory_area*  mem_point;  ///共有データ領域
	static EventCtrl event;   ///データセット通知用
};

#endif //__MACRO_DATAMANAGE_H__
