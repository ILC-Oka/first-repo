/** @file
	@brief FinsアドレスのID番号とビット位置のデータプール・宣言部
	読み出したいデータがビットデータの場合でもチャネル読み出しするため、
	このクラスのオブジェクトにビット位置を格納しておく。レスポンスオブジェクトは
	読み出したデータを返す前に、ここにプールした情報を元にチャネルデータを
	ビットデータに変換してRun側に返す。
*/
#include "CprocCommonInclude.h"

#include "AddressDataType.h"

static const int DATA_MANAGE_SIZE = MAX_DATA_NUM / 10;

/**
	@brief データ格納用の領域を確保する
*/
bool AddressDataType::allocateBuf()
{
	bool res = true;
	//領域が足りなかったら追加する
	maxDataCount += DATA_MANAGE_SIZE;
	setDataInfo* tmp = dataTbl;
	dataTbl = (setDataInfo*)malloc(maxDataCount * sizeof(setDataInfo));
	if( dataTbl == NULL )
	{
		res = false;
		maxDataCount = 0;
		pos = 0;
	}else{
		//posは現在の登録数
		if( pos > 0 && tmp != NULL){
			memcpy(dataTbl, tmp, pos * sizeof(setDataInfo));
		}
	}
	if( tmp != NULL )
	{
		free(tmp);
	}
	
	return res;
}

/**
	@brief データ格納用の領域を開放する
*/
void AddressDataType::freeBuf()
{
	if( dataTbl != NULL ){
		free(dataTbl);
		dataTbl = NULL;
	}
	maxDataCount = 0;
}

/**
	@brief ID番号の取得
	@param _num [in] 登録した番号（_num番目に登録したデータ）
	@return ID番号
*/
unsigned short AddressDataType::getId(unsigned int num) const
{
	if( pos == 0 ) return 0;
	if( dataTbl == NULL ) return 0;
	return (pos > num) ? dataTbl[num].value : 0;
}

/**
	@brief ビット位置の取得
	@param _num [in] 登録した番号（_num番目に登録したデータ）
	@return ビット位置
*/
WORD AddressDataType::getBitPlace(unsigned int num) const 
{
	if( pos == 0 ) return 0;
	if( dataTbl == NULL ) return 0;
	return (pos > num) ? dataTbl[num].bitPlace : 0;
}
/**
	@brief ID番号とビット位置のセット
	@param _id [in] ID番号
	@param data [in] ビット位置
	@retval 0 : 成功
	@retval 1 : 失敗
*/
int AddressDataType::setData(unsigned short _id, WORD data)
{
	if (1 > _id || _id > MAX_DATA_NUM ) return -1;
	//書き込みと共通処理
	return setWriteData(_id, data);
}

/**
	@brief ID番号とビット位置のセット
	@param _id [in] ID番号
	@param data [in] ビット位置
	@retval 0 : 成功
	@retval 1 : 失敗
*/
int AddressDataType::setWriteData(unsigned short _id, WORD data)
{
	if( 0 > data || data > 16 ) return -1;
	if (MAX_DATA_NUM == pos) return -1;
	if( pos + 1 > maxDataCount ){
		if( false == allocateBuf()) return -1;
	}
	if( dataTbl == NULL ) return -1;
	dataTbl[pos].value = _id;
	if( data != 0 ){
		dataTbl[pos].bitPlace = BIT((unsigned short)(data-1));
	}else{
		dataTbl[pos].bitPlace = data;
	}
	pos++;
	return 0;
}

/**
	@brief オブジェクトのコピー
	@param ob [in] コピー元オブジェクト
	@return コピーオブジェクト
*/
AddressDataType& AddressDataType::operator=(const AddressDataType &ob)
{
	if( this == &ob ) return *this;
	//領域確保
	dataTbl = (setDataInfo*)malloc(ob.maxDataCount * sizeof(setDataInfo));
	//データコピー
	if( dataTbl != NULL ){
		memcpy(dataTbl, ob.dataTbl, ob.pos * sizeof(setDataInfo));
		maxDataCount = ob.maxDataCount;
		pos = ob.pos;
	}
	return *this;
}
/// 登録データのクリア
void AddressDataType::dataClear()
{
	pos = wpos = 0;
	freeBuf();
}
