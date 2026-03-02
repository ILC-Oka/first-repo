/** @file
	@brief Finsバッファクラス・実装部
*/
#include "CprocCommonInclude.h"

#include "CFins.h"

const int COMMAND_MANAGE_SIZE = 10; ///< コマンド用エリア確保単位

/**
	@brief バッファが現在セットできる状態がどうかのチェック
*/
bool CFins::checkBuf()
{
	//cmdBufがNULL(再利用の状態)
	if( cmdBuf == NULL || maxCommandCnt <= 0){
		addBufArrayArea();
		if( cmdBuf != NULL ){
			cmdBuf[0] = new CBinBuff();
		}
	}
	return (cmdBuf == NULL) ? false : true;
}

/**
	@brief コマンド作成用BinBuff格納用配列を作成
*/
void CFins::addBufArrayArea()
{
	maxCommandCnt += COMMAND_MANAGE_SIZE;
	CBinBuff** tmp = cmdBuf;
	cmdBuf = (CBinBuff**)malloc(sizeof(CBinBuff*) * maxCommandCnt);
	if( cmdBuf != NULL ){
		if( tmp != NULL ){
			memcpy((void*)cmdBuf, (void*)tmp, sizeof(CBinBuff*) * (cmd_cnt+1));
			free(tmp);
		}
	}else{
		cmdBuf = tmp;
		maxCommandCnt -= COMMAND_MANAGE_SIZE;
	}
}

/**
	@brief  コンストラクタ
	@param   offset [in] オフセットサイズ
	@param   max_channel [in] 1コマンド行に含めることができるチャネルデータ
*/
CFins::CFins(unsigned long offset, int max_channel)
{
	set_size = offset;
	max_ch = max_channel;
	setd_ch = 0;
	cmd_cnt = 0;
	get_line = -1;
	memset(&cmdCtrl, 0, sizeof(pthread_mutex_t));
	pthread_mutex_init(&cmdCtrl, NULL);
	next_request = -1;
	maxCommandCnt = 0;
	cmdBuf = NULL;
	addBufArrayArea();
	if( cmdBuf != NULL ){
		cmdBuf[0] = new CBinBuff();
	}
}
/**
	@brief  繰り返しデータをセットする
	@param   code  [in] データ
	@return true/false
*/

bool CFins::setCode(WORD code)
{
	if(max_ch <= 0){return false;}
	if( false == checkBuf() ) return false;
	return cmdBuf[cmd_cnt]->append(code);
}

/**
	@brief  データセット
	@param   data  [in] データ
	@return true/false
*/
bool CFins::setData(const BYTE data[])
{
	if(max_ch <= 0){return false;}
	if(setd_ch >= max_ch){
		return false;
	}
	if( set_size <= 0 ){
		return false;
	}
	if( false == checkBuf() ) return false;
	///set_sizeはコンストラクタ生成時に取得もしくは別途指定されたもの
	if((cmdBuf[cmd_cnt]->append(data, set_size)) != false ){
		setd_ch++;
		return true;
	}
	return false;
}

/**
	@brief  データセット
	@param   data  [in] データ
	@param   size  [in] サイズ
	@return true/false
*/
bool CFins::setData(const BYTE data[], int size)
{
	if(max_ch <= 0){return false;}
	if( false == checkBuf() ) return false;
	return cmdBuf[cmd_cnt]->append(data, size);
}

/**
	@brief  データセット
	@param   pnt   [in] データをセットするポイント
	@param   data  [in] データ
	@return true/false
*/
bool CFins::setData(int pnt, const BYTE data[])
{
	if(max_ch <= 0){return false;}
	if( false == checkBuf() ) return false;
	///set_sizeはコンストラクタ生成時に取得もしくは別途指定されたもの
	return cmdBuf[cmd_cnt]->replace(pnt, data, set_size);
}

/**
	@brief  データセット
	@param   pnt   [in] データをセットするポイント
	@param   data  [in] データ
	@param   size  [in] サイズ
	@return true/false
*/
bool CFins::setData(int pnt, const BYTE data[], int size)
{
	if(max_ch <= 0){return false;}
	if( false == checkBuf() ) return false;
	return cmdBuf[cmd_cnt]->replace(pnt, data, size);
}

/**
	@brief  現在扱われているバッファを取得する
	@return  取得したバッファへのポインタ
*/
const BYTE* CFins::get()
{
	MutexLock  lock(&cmdCtrl);
	return cmdBuf[get_line]->getBuffer();
}

/**
	@brief  先頭のバッファを取得する
	@param   data  [out] 取得用バッファ
	@return  取得したバッファ長
*/
int  CFins::getBegin(const BYTE  data[])
{
	if(0 == getCount()){
		return 0;
	}
	if( cmdBuf == NULL ) return 0;
	MutexLock lock(&cmdCtrl);
	int get_size;
	if(next_request >= 0){
		get_line = next_request;
//		CFINSCMD_DEBUG_PRINT("get next is [%d]\n", next_request);
		next_request = -1;
	}else{
		get_line = 0;
	}
	get_size = cmdBuf[get_line]->getBinBuf(data, cmdBuf[get_line]->getLen());
	return get_size;
}
/**
	@brief  先頭のバッファを取得する
	@param   size  [out] バッファサイズ
	@return  バッファへのポインタ
*/
const BYTE* CFins::getBegin(int &size)
{
	size = -1;
	if(0 == getCount()){
		return NULL;
	}
	if( cmdBuf == NULL ) return NULL;
	MutexLock  lock(&cmdCtrl);
	if(next_request >= 0){
//		CFINSCMD_DEBUG_PRINT("get next is [%d]\n", next_request);
		get_line = next_request;
		next_request = -1;
	}else{
		get_line = 0;
	}
	size = cmdBuf[get_line]->getLen();
	return cmdBuf[get_line]->getBuffer();
}


/**
	@brief  次のバッファを取得する
	@param   data  [out] 取得用バッファ
	@return  取得したバッファ長
*/
int  CFins::getNext(const BYTE  data[])
{
	if(0 == getCount() || NULL == cmdBuf){
		return 0;
	}
	int get_size = 0;
	MutexLock  lock(&cmdCtrl);
	if(next_request >= 0){
//		CFINSCMD_DEBUG_PRINT("get next is [%d]\n", next_request);
		get_line = next_request;
		next_request = -1;
	} else {
		get_line++;
	}
	if( get_line <= cmd_cnt ){
		get_size = cmdBuf[get_line]->getBinBuf(data, cmdBuf[get_line]->getLen());
	}
	return get_size;
}

/**
	@brief  次のバッファを取得する
	@param   size  [out] バッファサイズ
	@return  取得したバッファ長
*/
const BYTE*  CFins::getNext( int &size )
{
	size = -1;
	if(0 == getCount()){
		return NULL;
	}
	if( cmdBuf == NULL ) return NULL;
	size = 0;
	const BYTE* retPtr = NULL;
	MutexLock  lock(&cmdCtrl);
	if(next_request >= 0){
//		CFINSCMD_DEBUG_PRINT("get next is [%d]\n", next_request);
		get_line = next_request;
		next_request = -1;
	} else {
		get_line++;
	}
	if( get_line <= cmd_cnt ){
		size = cmdBuf[get_line]->getLen();
		retPtr = cmdBuf[get_line]->getBuffer();
	}
	return (const BYTE*) retPtr;
}
/**
	@brief  現在のコマンド数を取得
	@return コマンド数(ない場合は0)
*/
int  CFins::getCount()
{
	if( cmd_cnt == 0 && setd_ch == 0){
		return 0;
	}
	return (cmd_cnt+1);
}
/**
	@brief  バッファ追加
	@return true/false
*/
bool CFins::add()
{
	if( false == checkBuf() ) return false;
	if((cmd_cnt + 1) >= MAX_CMD_NUM ){
		return false;
	}
	//現在の行に何も入ってない場合
	if( cmdBuf != NULL ){
		if( cmdBuf[cmd_cnt]->getLen() == 0 ){
			//追加する必要ナシ
			return true;
		}
	}
	//足りない時は追加する
	if( cmd_cnt + 1 >= maxCommandCnt ){
		addBufArrayArea();
	}
	cmd_cnt ++;
	bool res = false;
	if( cmdBuf != NULL ){
		cmdBuf[cmd_cnt] = new CBinBuff();
		if( cmdBuf[cmd_cnt] != NULL ){
			setd_ch = 0;
			res = true;
		}else{
			cmd_cnt--;
		}
	}
	return res;
}

/**
	@brief  バッファ削除
	@return なし
*/
void CFins::clear()
{
	if( cmdBuf == NULL ) return;
	//バッファクラス削除
	if( cmd_cnt >= 0 ){
		for( int i = 0; i <= cmd_cnt; i++ )
		{
			delete  cmdBuf[i];
			cmdBuf[i] = NULL;
		}
	}
	//格納先もFreeする
	if( cmdBuf != NULL ){
		free(cmdBuf);
		cmdBuf = NULL;
	}
	//変数に初期値を設定
	setd_ch = 0;
	cmd_cnt = 0;
	get_line = -1;
	next_request = -1;
	maxCommandCnt = 0;
}

/**
	@brief  デストラクタ
*/
CFins::~CFins()
{
	if( cmdBuf == NULL ) return;
	for( int i = 0; i <= cmd_cnt; i++ )
	{
		delete  cmdBuf[i];
	}
	if( cmdBuf != NULL ){
		free(cmdBuf);
	}
}

/**
 @brief 対象チャネルを含んだコマンドを優先的に投入するように変更する
 @param BYTE* chnlData [i/o] 優先投入対象チャネル
 @return  
*/
bool CFins::changeCmdOrder(BYTE* chnlData)
{
	if( cmdBuf == NULL ) return false;

	MutexLock lock(&cmdCtrl);
	int cnt = getCount();
//	CFINSCMD_DEBUG_PRINT("commund num=%d\n",cnt);
	
	// コマンド数1以下：検索の必要なし
	if(cnt <= 1){
		return true;
	}

	const BYTE* cmd;
	int len;
	int index = -1;
//	CFINSCMD_DEBUG_PRINT("chnlData=%02x%02x%02x%02x\n",chnlData[0],chnlData[1],chnlData[2],chnlData[3]);
	for( int i = 0; i < cnt; i++ )
	{
		cmd = cmdBuf[i]->getBuffer();
		len = cmdBuf[i]->getLen();
		int result = memcmp((char*)&cmd[2], chnlData, 4);
		if(result > 0){
			//比較して大きくなったら、1つ前のコマンドが対象コマンド
			index = i - 1;
			break;
		}else if( result == 0 ){
			index = i;
			break;
		}
	}
	//@todo 該当無い場合は最後尾に含まれているのか、該当コマンド行が存在していないのかわからない
	if( index < 0 ) index = cnt - 1;
	//次に投げるコマンド要求にコマンド番号をセットする
	next_request = index ;
//	CFINSCMD_DEBUG_PRINT("next is [%d]\n", index);
	return true;
}
