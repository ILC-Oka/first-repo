/** @file
	@brief CIPコマンドバッファクラス（インターフェイス）・宣言部
*/

#ifndef  __CCIP_H__
#define  __CCIP_H__

#include "MutexLock.h"
#include  "CBinBuff.h"
const int  CIP_MAX_CMD_NUM = 6500;

/** @class
	@brief CIPコマンドバッファクラス
*/
class CCip {
public:
	CCip(int max_channel);
	bool setCode(WORD code);
	bool setData(const BYTE data[], int setsize);
	const BYTE* get();
	bool setData(int pnt, const BYTE data[], int setsize);
	int  getBegin(const BYTE data[]);
	int  getNext(const BYTE data[]);
	const BYTE *getBegin();
	const BYTE *getNext();
	const BYTE *getBegin(int &size);
	const BYTE *getNext(int &size);
	int   getCount();
	void  setMaxCh(int _max_channel){ max_ch = _max_channel; }
	int   getFrameSize() {return max_ch;}
	bool add();
	void  clear();
	bool changeCmdOrder(BYTE* chnlData);
	int getPriorRequest() const {return next_request;}
	int getlineNo() const { return get_line; }
	~CCip();
private:
	///BinBuff格納用配列確保
	void addBufArrayArea();
	///バッファチェック
	bool checkBuf();
	CBinBuff**  cmdBuf; ///< コマンド用BinBuff群格納用配列
	int  cmd_cnt;	///< 現在データセット中のコマンドクラスオブジェクトNo
	int  get_line;	///< 次に取得するコマンドクラスオブジェクトNo
	int  max_ch;	///< 1行のコマンドに含める最大チャネル数
	int  next_request; ///< 次に優先的に投入したいコマンドNo
	pthread_mutex_t cmdCtrl; ///< 排他制御用変数
	unsigned long maxCommandCnt; ///< 現在作成可能なコマンド最大数
};

#endif //__CCIP_H__
