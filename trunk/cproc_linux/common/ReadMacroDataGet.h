/** @file
	@brief Run側マクロデータ受信用クラス
*/

#ifndef __READ_MACRO_DATA_GET_H__
#define __READ_MACRO_DATA_GET_H__

#include "CNSResponseGetter.h"
#include "MacroDataMemory.h"

/** @class
	@brief Run側マクロコマンドデータ取得クラス
*/
class ReadMacroDataGet : public CNSResponseGetter {
public:
	/// コンストラクタ
	ReadMacroDataGet(){}
	/// コマンドの有無のチェック
	virtual bool hasResult(){
		return memory.hasResult();
	}
	/// データ取得
	/// @param _id [in] バッファ位置
	/// @param buf [out] データ取得用バッファ
	/// @param proc [in] プロセスID(Run/Trendproc)
	virtual bool result(unsigned short _id, unsigned char *buf, int proc){
		return memory.get(_id, buf, proc);
	}
	/// データ取得
	/// @param buf [out] データ取得用バッファ
	/// @param count [in] 取得するデータ数
	virtual unsigned long get(char* buf, int count)
	{
		unsigned long getVal=0;
		memory.areaLock();
		if (MAX_AREADATA_NUM < count) count = MAX_AREADATA_NUM;
		for(int i = 1; i <= count; i++)
		{
			if( false == result(i, (BYTE*)&buf[getVal], 0) ) break;
			///データは2バイトづつ取得する
			getVal+=2;
		}
		memory.areaUnlock();
		return getVal / 2;
	}
	/// デストラクタ
	virtual ~ReadMacroDataGet(){
		memory.setUpdateFlag(false);  ///@todo 明示的に呼んだほうがよいなあ。。。
	}
private:
	MacroDataMemory  memory;  ///< マクロデータ領域アクセスオブジェクト
};

#endif //__READ_MACRO_DATA_GET_H__
