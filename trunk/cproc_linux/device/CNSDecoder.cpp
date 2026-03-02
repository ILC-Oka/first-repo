/** @file
    @brief URLデコードクラス・基底クラス（宣言部）
*/
//#include "CprocCommonInclude.h"

#include "CNSDecoder.h"

/**
	@breif テーブル文字列と引数の順次検索
	テーブル内の文字列をurlの先頭から比較し、
	一致した文字列に対応するテーブルパラメータを返す。
	@param url [in] デコード対象文字列
	@param buf [out]デコード情報
	@retval NULL: 検索失敗
	@retval その他: url上で一致した文字列の次の文字へのポインタ
*/
BYTE *CNSDecoder::oneByOneSearch(BYTE *url, int *buf)
{
	BYTE * const nil = static_cast<BYTE *>(NULL);
	const StrAndParm *_table = table;
	if (nil == url || static_cast<int *>(NULL) == buf) return nil;
	while((NULL != _table) && (NULL != _table->str)){
		size_t len = strlen(_table->str);
		if (0 == strncmp(_table->str, (char *)url, len)){
			*buf = _table->parm;
			return url + len;
		}
		_table++;
	}

	return nil;
}

