/*
 * PartsCommon.h
 * 部品共通関数ヘッダファイル
*/
#ifndef PARTS_COMMON_H
#define PARTS_COMMON_H

//2011/06/17 [APT11-008] *部品に表示する少数桁の数値繰上げを行う関数
double PARTSCMN_AdvanceNumber(double dData, unsigned short nDec);

bool PARTSCMN_isEnableBCRInput(void* pUserDll);

/// <summary>
/// [FOR ASCII STRING] Swaps byte order of each 16-bit unit until reaching NULL character.
/// </summary>
/// <remarks>
/// This can be used only for ASCII string.
/// DO NOT use this with UTF-8 or UTF-16 string.
/// </remarks>
void PARTSCMN_SwapStringByteOrder_ASCII(const char *src, char *dst);
/// <summary>
/// [FOR UTF-8 STRING] Swaps byte order of each 16-bit unit until reaching NULL character.
/// </summary>
/// <remarks>
/// This can be used only for ASCII string.
/// DO NOT use this with UTF-16 string.
/// </remarks>
inline void PARTSCMN_SwapStringByteOrder_UTF8(const char *src, char *dst)
{
	/// We can use the ASCII logic for UTF-8 as well.
	PARTSCMN_SwapStringByteOrder_ASCII(src, dst);
}
/// <summary>
/// [FOR UTF-16 STRING] Swaps byte order of each 16-bit unit until reaching NULL character.
/// </summary>
/// <remarks>
/// This can be used only for ASCII string.
/// DO NOT use this with UTF-16 string.
/// </remarks>
void PARTSCMN_SwapStringByteOrder_UTF16(const u_int16 *src, u_int16 *dst);

#endif //PARTS_COMMON_H

