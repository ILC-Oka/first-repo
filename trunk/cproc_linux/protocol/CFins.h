/** @file
	@brief Finsコマンドバッファクラス（インターフェイス）・宣言部
*/

#ifndef  __CFINS_H__
#define  __CFINS_H__

#include "MutexLock.h"
#include  "CBinBuff.h"
const int  MAX_CMD_NUM = 6500;

/** @class
	@brief Finsコマンドバッファクラス
*/
class CFins {
public:
//	CFins(){}
	CFins(unsigned long offset, int max_channel);
	bool setCode(WORD code);
	///Append BYTE[] data to the end of buffer
	bool setData(const BYTE data[]);
	bool setData(const BYTE data[], int setsize);
	///Replase BYTE[] data to the pnt position of buffer
	const BYTE* get();
	bool setData(int pnt, const BYTE data[]);
	bool setData(int pnt, const BYTE data[], int setsize);
	int  getBegin(const BYTE data[]);
	int  getNext(const BYTE data[]);
	const BYTE *getBegin();
	const BYTE *getNext();
	const BYTE *getBegin(int &size);
	const BYTE *getNext(int &size);
	int   getCount();
	WORD  getChCnt() const{return setd_ch;}
	void  setMaxCh(int _max_channel){ max_ch = _max_channel; }
	int   getFrameSize() {return max_ch;}
	bool add();
	void  clear();
	void  setDataSize(int _max_size){set_size = _max_size;}
	bool changeCmdOrder(BYTE* chnlData);
	int getPriorRequest() const {return next_request;}
	~CFins();
private:
	///BinBuff格納用配列確保
	void addBufArrayArea();
	///バッファチェック
	bool checkBuf();
	CBinBuff**  cmdBuf; ///< コマンド用BinBuff群格納用配列
	unsigned long  set_size;	///< 繰り返しセットするデータのバイト数
	int  cmd_cnt;	///< 現在データセット中のコマンドクラスオブジェクトNo
	int  get_line;	///< 次に取得するコマンドクラスオブジェクトNo
	int  max_ch;	///< 1行のコマンドに含める最大チャネル数
	WORD  setd_ch;	///< 現在セットされているチャネルデータ数
	int  next_request; ///< 次に優先的に投入したいコマンドNo
	pthread_mutex_t cmdCtrl; ///< 排他制御用変数
	unsigned long maxCommandCnt; ///< 現在作成可能なコマンド最大数
};

#endif //__CFINS_H__
