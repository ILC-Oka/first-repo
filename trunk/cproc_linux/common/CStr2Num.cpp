/** @file
    @brief 文字列・数値変換
*/
#include "CprocCommonInclude.h"

#include "CStr2Num.h"

/** 
	@brief  10進数値文字列を整数に変換する
	@param  str [in] 変換元の数値文字列
	@param  parm [out] 変換結果の数値
*/
unsigned char *CStr2Num::sz2int(unsigned char *str, unsigned long *parm)
{
	if (0 == str || 0 == parm) return 0;
	int val = 0;
	while(*str >= '0' && *str <= '9'){
		val = 10 * val + (*str++ - '0');
	}
	*parm = val;
	return str;
}

/** 
	@brief  16進数値文字列を整数に変換する
	@param  str [in] 変換元の数値文字列
	@param  parm [out] 変換結果の数値
*/
unsigned char *CStr2Num::hexSz2int(unsigned char *str, unsigned long *parm)
{
	if (0 == str || 0 == parm) return 0;
	int val = 0;
    while (*str >= '0' && *str <= '9' ||
           *str >= 'A' && *str <= 'F' ||
           *str >= 'a' && *str <= 'f')
    {
        val <<= 4;
        if      (*str >= '0' && *str <= '9') val += *str - '0';
        else if (*str >= 'A' && *str <= 'F') val += *str - 'A' + 10;
        else                                 val += *str - 'a' + 10;
        str++;
    }
	*parm = val;
	return str;
}
