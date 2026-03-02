/** @file
	@brief URLデコードクラス・基底クラス（宣言部）
*/
#ifndef ___CNS_DECODER_H___
#define ___CNS_DECODER_H___

#include <string.h>
#include <stdlib.h>
#include "plctable.h"
#include "CStr2Num.h"
#include "DecodeInf.h"

class CNSDecoder;

//IF
class CNSDecoder {
public:
	CNSDecoder(){}
	CNSDecoder(const StrAndParm *_table) : table(_table){}
	virtual BYTE *decode(BYTE *, DecodeInf&) = 0;
	virtual ~CNSDecoder(){}
protected:
	BYTE *oneByOneSearch(BYTE *url, int *buf);
private:
	const StrAndParm *table;
};

#endif //___CNS_DECODER_H___
