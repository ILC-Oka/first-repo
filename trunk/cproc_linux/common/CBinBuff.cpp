/** @file
	@brief バイナリバッファクラス・実装部
*/

#include "CprocCommonInclude.h"

#include "CBinBuff.h"
#include "ccipcommon.h"
/**
	@brief  バッファを確保する
*/
void CBinBuff::allocateBuf(int size)
{
	if( size == 0 ){
		if( m_buf != NULL ){
			free(m_buf);
		}
		m_buf = NULL;
		return;
	}
	int allocSize = ( size < 0 ) ? DEFALT_DATA_LEN : size;
	m_buf = (BYTE*)malloc(allocSize);
	if( m_buf != NULL ){
		memset(m_buf,0,allocSize);
	}
}

/**
	@brief  バッファを再確保する
*/
bool CBinBuff::reAllocateBuf(int size)
{
	if( size == 0 ){
		if( m_buf != NULL ){
			free (m_buf);
		}
		m_buf = NULL;
		return true;
	}
	int allocSize = ( size < 0 ) ? DEFALT_DATA_LEN : size;
	bool res = false;
	if( m_maxsize != allocSize && allocSize > m_len){
		BYTE* tmp = (BYTE*)malloc(allocSize);
		if( tmp != NULL ){
			memset(tmp,0,allocSize);
			memcpy(tmp, m_buf,m_len);
			free(m_buf);
			m_buf = tmp;
			res = true;
		}
	}
	return res;
}

/**
	@brief  バッファを開放する
*/
void CBinBuff::freedBuf()
{
	if( m_buf != NULL ) {
		free(m_buf);
		m_buf = NULL;
	}
}

/**
	@brief  コンストラクタ
*/
CBinBuff::CBinBuff()
{
	m_len = NO_DATA;
	m_maxsize = 0;
	m_buf = NULL;

	add_offset = DEFALT_DATA_LEN;
//	///デフォルト値を適用してバッファを確保
//	allocateBuf(DEFALT_DATA_LEN);
}
/**
	@brief  コンストラクタ
	@param  maxsize [in] バッファの最大長
*/
CBinBuff::CBinBuff(int maxsize)
{
	m_len = NO_DATA;
	m_maxsize = 0;
	add_offset =  maxsize;
	m_buf = NULL;
//	///デフォルト値を適用してバッファを確保
//	allocateBuf(maxsize);
}

/**
	@brief  コンストラクタ
*/
CBinBuff::CBinBuff(const CBinBuff &ob)
{
	m_len = ob.m_len;
	m_maxsize = ob.m_maxsize;
	allocateBuf(ob.m_maxsize);
	if( m_buf != NULL && ob.m_buf != NULL ){
		if( ob.m_len > NO_DATA ){
			memcpy(m_buf, ob.m_buf, ob.m_len);
		}
	}
}

/**
	@brief  =演算子オーバーロード
*/

CBinBuff & CBinBuff::operator=(const CBinBuff &ob)
{
	if( this == &ob ){
		return *this;
	}
	if( m_len >= 0 ){
		freedBuf();
	}
	allocateBuf(ob.m_maxsize);
	if( m_buf != NULL && ob.m_buf != NULL ){
		if( ob.m_len != m_maxsize ){
			memcpy(m_buf, ob.m_buf, ob.m_len);
		}
	}
	return *this;
}


/**
	@brief  バッファを初期化する
	@return true/false
*/
bool CBinBuff::clear()
{
	m_len = NO_DATA;
	freedBuf();
	m_maxsize = 0;
	m_buf = NULL;
#if 0
	//領域を拡張した場合
	if( m_maxsize > add_offset){
		//初期サイズに戻しておく
		setBufLen(add_offset);
	}
	if( m_buf != NULL ){
		memset(m_buf,0,m_maxsize);
	}
#endif
	return true;
}

/**
	@brief  バッファ一括確保(サイズ指定)
	@param size [in] 確保するバッファサイズ
	@return true/false
*/
bool CBinBuff::setBufLen(int size)
{
	///allocate buffer to hold up to size bytes.
	if(m_len > NO_DATA){
		//既にデータがある場合
		return false;
	}
	//前の指定しているサイズと同じばやい
	if( size != m_maxsize ){
		if( size < 0 ){
			m_len = -1;
		}else{
			//既存領域を開放
			freedBuf();
			//領域を確保
			allocateBuf(size);
			m_len = NO_DATA;
		}
	}
	//バッファサイズ上限値を更新
	add_offset = m_maxsize = size;
	return true;
}

/**
	@brief  バッファ長を指定したサイズ分大きくする
	@param size [in] 拡張するサイズ(拡張後のサイズではない)
	@return true/false
*/
bool CBinBuff::extBufLen(int size)
{
	if(size < 0){
		return false;
	}
	if(size == 0){
		///サイズが0の時はそのままにする
		return true;
	}
	if( false == reAllocateBuf(m_maxsize + size)){
		return false;
	}
	if( m_buf == NULL ){
		return false;
	}
	m_maxsize += size;
	return true;
}

/**
	@brief  データサイズチェック
	@param t_size [in] チェック対象となるサイズ
	@return true/false
*/
bool CBinBuff::maxSizeCheck( int t_size )
{
	//セットできない
	if(add_offset <= 0)
	{
		return false;
	}
	if( t_size > m_maxsize ){
//		return false;
		//バッファが足りなくなったら追加する
		int size = m_maxsize;
		while (size <= t_size) size += add_offset;
		extBufLen(size);
	}
	return ( m_buf != NULL ) ? true : false;
}

/**
	@brief  データをバッファに追加する
	@param data [in] 追加するデータ
	@param size [in] 追加するサイズ
	@return true/false
*/
bool CBinBuff::appendData(char* data, int size )
{
	if(size < 0 || m_len < 0 ){
		return false;
	}
	if (size == 0){
		return true;
	}
	if( data == NULL ){
		return false;
	}
	///指定したデータがサイズ的に追加可能かチェックする
	if(!maxSizeCheck(m_len + size)){
		return false;
	}
	memcpy((char*)&m_buf[m_len], (char*)data, size);
	m_len += size;
	return true;
}

/**
	@brief  データをバッファに追加する(BYTE)
	@param data [in] 追加するデータ
	@return true/false
*/
bool CBinBuff::append(BYTE data)
{
	///append BYTE to the end of buffer
	return appendData((char*)&data, sizeof(BYTE));
}

/**
	@brief  データをバッファに追加する(WORD)
	@param data [in] 追加するデータ
	@return true/false
*/
bool CBinBuff::append(WORD data)
{
	///append WORD to the end of buffer
	return appendData((char*)&data, sizeof(WORD));
}
/**
	@brief  データをバッファに追加する(DWORD)
	@param data [in] 追加するデータ
	@return true/false
*/
bool CBinBuff::append(DWORD data)
{
	///append DWORD to the end of buffer
	return appendData((char*)&data, sizeof(DWORD));
}

/**
	@brief  データをバッファに追加する(BYTE [])
	@param data [in] 追加するデータ
	@param size [in] 追加するデータサイズ
	@return true/false
*/
bool CBinBuff::append(const BYTE data[], int size)
{
	///append BYTE[] to the end of buffer
	return appendData((char*)&data[0], size);
}

/**
	@brief  データをバッファに追加する(char*)
	@param data [in] 追加するデータ
	@return true/false
*/
bool CBinBuff::append(const char *data)
{
	///append a string pointed by char * to the end of buffer
	return appendData((char*)data, strlen(data) );
}


/**
	@brief  該当部分をデータで置き換える(共通)
	@param pnt [in] 置き換える位置
	@param data [in] 置き換えるデータ
	@param data [in] データサイズ
	@return true/false
*/
bool CBinBuff::replaceData(int pnt, char* data, int size)
{
	///replace BYTE to the p position of buffer
	///指定した箇所とサイズが異常値ならエラー
	if(size < 0 || pnt < 0 || m_len < 0 ){
		return false;
	}
	///指定サイズが０の場合正常(仮)
	if( size == 0 ){
		return true;
	}
	if( data == NULL ){
		return false;
	}
	///指定した個所がバッファからあふれた位置でないかチェック
	if(!maxSizeCheck( pnt + size )){
		return false;
	}
	memcpy((char*)&m_buf[pnt], data, size);
	if( pnt >= m_len ){
		m_len = pnt+size;
	}
	return true;
}

/**
	@brief  該当部分をデータで置き換える(BYTE)
	@param pnt [in] 置き換える位置
	@param data [in] 置き換えるデータ
	@return true/false
*/
bool CBinBuff::replace(int pnt, BYTE data)
{
	///replace BYTE to the pnt position of buffer
	return replaceData(pnt, (char*)&data, sizeof(BYTE));
}

/**
	@brief  該当部分をデータで置き換える(WORD)
	@param pnt [in] 置き換える位置
	@param data [in] 置き換えるデータ
	@return true/false
*/
bool CBinBuff::replace(int pnt, WORD data)
{
	///insert WORD to the p position
	return replaceData(pnt, (char*)&data, sizeof(WORD));
}

/**
	@brief  該当部分をデータで置き換える(DWORD)
	@param pnt [in] 置き換える位置
	@param data [in] 置き換えるデータ
	@return true/false
*/
bool CBinBuff::replace(int pnt, DWORD data)
{
///replace DWORD to the p position
	return replaceData(pnt, (char*)&data, sizeof(DWORD));
}
	
/**
	@brief  該当部分をデータで置き換える(BYTE[])
	@param p [in] 置き換える位置
	@param data [in] 置き換えるデータ
	@param data [in] データサイズ
	@return true/false
*/
bool CBinBuff::replace(int p, const BYTE data[], int size)
{
	///replace BYTE[] to the p position
	return replaceData(p, (char*)&data[0], size);
}

/**
	@brief  該当部分をデータで置き換える(char*)
	@param p [in] 置き換える位置
	@param data [in] 置き換えるデータ
	@return true/false
*/
bool CBinBuff::replace(int p, const char *data){
	///replace a string pointed by char * to the p position
	return replaceData(p, (char*)data, strlen(data));
}

/**
	@brief  バッファを取得する
	@param data [out] データを取得するバッファ
	@param data [in] 取得する最大サイズ
	@return 取得したデータ長
*/
int CBinBuff::getBinBuf(const  BYTE data[], int maxsize)
{
	int getSize;
	if(maxsize <= 0 || m_len < 0 ){
		return 0;
	}
	if( data == NULL ){
		return 0;
	}

	///returns binary buffer that is up to maxsize in size
	if(maxsize >= m_len){
		getSize = m_len;
	}else{
		getSize = maxsize;
	}
	if (getSize > 0){
		memcpy((char*)&data[0], (char*)m_buf, getSize);
	}
	return getSize;
}

/**
//  returns Ascii buffer that is up to maxsize in size
//	virtual int GetASCBuf(char *, int maxsize);
**/

/**
	@brief  データをバッファに挿入する(共通)
	@param pos [in] 挿入位置
	@param data [in] データ
	@param data [in] データサイズ
	@return true/false
*/
bool CBinBuff::insertData(int pos, char* data, int size)
{
	if( data == NULL ){
		return false;
	}
	///指定した位置、サイズがマイナスの場合はエラー
	if(size < 0 || pos < 0 || m_len < 0 ){
		return false;
	}
	if( size == 0){
		return true;
	}
	///指定位置までデータが達して居ない場合はエラー
	if( pos > m_len){
		return false;
	}
	///指定したデータがサイズ的に追加可能かチェックする
	if(!maxSizeCheck(m_len + size)){
		return false;
	}
	BYTE* tmp;
	tmp = (BYTE *)malloc(m_maxsize);
	if( tmp == NULL ){
		return false;
	}
	memcpy((char*)tmp, (char*)m_buf, size);
	memcpy((char*)&tmp[pos], data, size);
	memcpy((char*)&tmp[pos+size],(char*)&m_buf[pos], m_len-pos);
	freedBuf();
	m_buf = tmp;
	m_len += size;
	return true;
}

/**
	@brief  データをバッファに挿入する(BYTE)
	@param p [in] 挿入位置
	@param data [in] データ
	@return true/false
*/
bool CBinBuff::insert(int p, BYTE data)
{
	///insert BYTE to the p position of buffer
	return insertData(p, (char*)&data, sizeof(BYTE));
}

/**
	@brief  データをバッファに挿入する(WORD)
	@param p [in] 挿入位置
	@param data [in] データ
	@return true/false
*/
bool CBinBuff::insert(int p,WORD data)
{
	///insert WORD to the p position
	return insertData(p, (char*)&data, sizeof(WORD));
}

/**
	@brief  データをバッファに挿入する(DWORD)
	@param p [in] 挿入位置
	@param data [in] データ
	@return true/false
*/
bool CBinBuff::insert(int p,DWORD data){
	///insert DWORD to the p position
	return insertData(p, (char*)&data, sizeof(DWORD));
}

/**
	@brief  データをバッファに挿入する(BYTE[])
	@param p [in] 挿入位置
	@param data [in] データ
	@param data [in] データサイズ
	@return true/false
*/
bool CBinBuff::insert(int p, const BYTE data[], int size)
{
	///insert BYTE[] to the p position
	return insertData(p, (char*)&data, size);
}
	
/**
	@brief  データをバッファに挿入する(char*)
	@param p [in] 挿入位置
	@param data [in] データ
	@return true/false
*/
bool CBinBuff::insert(int p, const char * data){
	///insert a string pointed by char * to the p position
	return insertData(p, (char*)&data, strlen(data));
}
/**
 @brief コメント
 @param const void ** src [i/o]
        const void **dst [i/o]
 @return 
*/
extern "C" int bufComp(const void *src, const void *dst)
{
	return memcmp(src, dst, 4);
}

/**
* アドレス設定を6バイトで比較する関数である。 \n
* 本関数はqsort,bsearchで使用するcompare関数である。 \n
* @param	const void *src \n
* 			I:比較元アドレス \n
* @param	const void *dst \n
* 			I:比較先アドレス \n
* @return	int \n
*			負の値:srcがdstより小さい \n
*			0:srcとdstは等しい \n
*			正の値:srcがdstより大きい \n
* @see		sort(),search() \n
* @note 	2006.01.16 [NSV660]マルチベンダ(Siemens)対応　新規作成 \n
*/
extern "C" int bufComp2(const void *src, const void *dst)
{
	return memcmp(src, dst, 6);
}

extern "C" int bufComp3(const void *src, const void *dst)
{
	return memcmp(src, dst, CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE);
}
/**
 @brief sortbuf
 @param size_t size [i/o] sort size
        int (*cmpFunc)(const void *a ,const void *b)[i/o]compare function
 @return true/false
*/
bool CBinBuff::sort(size_t size)
{
	if(m_len < NO_DATA ) return false;
	if( size <= 0 ) return false;
	int dataNum = m_len / size;
	if( dataNum == 0 || dataNum == 1 ) return true;
//	qsort(m_buf, dataNum, size, (int(*)(const void*, const void*))bufComp);
// 2006.01.17	[NSV660]マルチベンダ(Siemens)対応
// size=6のときはbufComp2を使用するようにする
	if(size == 6){
		qsort(m_buf, dataNum, size, bufComp2);
	}
	else if(size == CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE){
			qsort(m_buf, dataNum, size, bufComp3);
		}
	else{
		qsort(m_buf, dataNum, size, bufComp);
	}
	return true;
}

/**
 @brief 
 @param const void *sKey [i/o] search key
        size_t size [i/o] search offset size
       int (*cmpFunc)(const void *a ,const void *b)[i/o]compare function
 @return 
*/
int CBinBuff::search(const void *sKey, size_t size)
{
	/// search buf
	if( m_len <= NO_DATA  ) return -1;
	if( sKey == NULL ){
		return -1;
	}
	if(size <= 0 ) return -1;
	int dataNum = m_len / size;
//	void *hitP = bsearch(sKey, m_buf, dataNum, size, (int(*)(const void*, const void*))bufComp);
// 2006.01.17	[NSV660]マルチベンダ(Siemens)対応
// size=6のときはbufComp2を使用するようにする
	void *hitP;
	if(size == 6){
		hitP = bsearch(sKey, m_buf, dataNum, size, bufComp2);
	}
	else if(size == CIP_ACCESSKEY_DATATYPE_LISTNO_SIZE){
			hitP = bsearch(sKey, m_buf, dataNum, size, bufComp3);
		}
	else{
		hitP = bsearch(sKey, m_buf, dataNum, size, bufComp);
	}

	if(hitP == NULL) return -1;
	//何番目の要素かを算出する
	return ((BYTE*)hitP - m_buf)/size;
}


/**
 @brief Optimization sorted buf
 @param size_t size [i/o]
 @return  true /false
*/
bool CBinBuff::optimize(size_t size)
{
	/// optimize buf
	if( m_len < NO_DATA ) return false;
	if(size <= 0 ) return false;
	int dataNum = m_len / size;
	if( dataNum == 0 || dataNum == 1 ) return true;//Optimizeの必要がない。
	int base = 0;
	for( int i = 0; i < (dataNum-1); i++ )
	{
		int cmpP = (i+1)*size;
		//等しかったらバッファを詰める
		if( 0 == memcmp(&m_buf[base], &m_buf[cmpP], size )){
			memset(&m_buf[cmpP], NULL, size );
			m_len -= size;
		}else{
			base += size;
			if( &m_buf[base] != &m_buf[cmpP] ){
				memcpy(&m_buf[base], &m_buf[cmpP], size );
				memset(&m_buf[cmpP], NULL, size );
			}
		}
	}
	return true;
}


/**
	@brief  デストラクタ
	@return true/false
*/
CBinBuff::~CBinBuff()
{
	freedBuf();
}



///internal use only, should not call this method in app, may be removed in future
/**
	@brief  
	@return true/false
*/

bool CBinBuff::isEqual(BYTE toBeCompared[], int size)
{
	///Test if the buffer is the same as toBeCompared
	if((memcmp((char*)toBeCompared, m_buf, size)) == 0){
		return true;
	}
	return false;
}

