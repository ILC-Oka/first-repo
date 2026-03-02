/** @file
    @brief 文字列・数値変換
*/
#ifndef ___CSTR2NUM_H___
#define ___CSTR2NUM_H___

class CStr2Num {
public:
	unsigned char *sz2int(unsigned char *str, unsigned long *parm);
	unsigned char *hexSz2int(unsigned char *str, unsigned long *parm);
};

#endif //___CSTR2NUM_H___
