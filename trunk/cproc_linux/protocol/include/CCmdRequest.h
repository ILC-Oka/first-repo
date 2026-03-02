/** @file
	@brief プロトコルレイヤ・送信処理実行クラス・宣言部
*/
#ifndef  __CCMD_REQUEST_H__
#define  __CCMD_REQUEST_H__

#include "CCip.h"
#include "CNSCommon.h"
using namespace nsconst;

const int cDEFAULT_COMMAND_LEN = 63;

/** @class
	@brief プロトコルレイヤ・送信処理実行クラス
*/
class CCmdRequest{
public:
	/// コンストラクタ
	CCmdRequest() : binCommand(0){}
	/// コンストラクタ
	CCmdRequest( unsigned long offset ) : binCommand(1){}

	/// デストラクタ
	virtual ~CCmdRequest(){}
	virtual void dumpCommand(){
		int size;
		for( int i = 0; i < getCmdCount(); i++ )
		{
			char* command = (char*)getNext(&size);
			if( size <= 0 ) command = (char*)getBegin(&size);
			debug_dump((char*)command, size);
		}
	}

protected:
	/// バッファにデータをセットする
	bool set(const BYTE *data, int size){ return binCommand.setData(data, size); }
	/// バッファにデータをセットする
	bool replaceBuf(int pnt, const BYTE *data, int size){return binCommand.setData(pnt, data, size);}
	/// 登録された最初のFinsコマンドを取得
	const BYTE *getBegin(int *size){return binCommand.getBegin(*size);}
	/// 最後に取得したFinsコマンドの次のFinsコマンドを取得
	const BYTE *getNext(int *size){ return binCommand.getNext(*size); }
	/// バッファにコマンド行を追加し、指定されたヘッダをセットする
	bool add(const BYTE* _headStr, int size){
		CFINSCMD_DEBUG_PRINT("CCmdRequest_add getFrameSize(%d)\n",getFrameSize());
		if( 0 >= getFrameSize() ) return false;
		if( false == binCommand.add() ) return false;
		CFINSCMD_DEBUG_PRINT("CCmdRequest_add size(%d) getFrameSize(%x)\n", size, _headStr );
		if( size <= 0 || NULL == _headStr ) return true;
		return set(_headStr, size);
	}
	/// 作成されたコマンドの数を取得する
	int getCmdCount() { return binCommand.getCount(); }

	/// バッファのクリア
	void clearBuf(){ binCommand.clear(); }
	/// コマンドの1フレームのサイズを取得する
	const int getFrameSize(){return binCommand.getFrameSize();}
	bool changeCmdOrder(BYTE* chnlData){return binCommand.changeCmdOrder(chnlData);}
	/// 現在扱われているバッファを取得する
	const BYTE * getCmd() {return binCommand.get();}
	const int getCmdNo() {return binCommand.getlineNo();}

protected:
	CCip binCommand;  ///< 送信するFinsコマンド
};

#endif //__CCMD_REQUEST_H__

