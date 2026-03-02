//	@(h) PartsCommon.cpp
//	@(s)
//		部品共通関数ソースファイル
//

#include "partscommoninclude.h"


/**
*部品に表示する少数桁の数値繰上げを行う関数。
* @param   double dData \n
*                      I : 対象の値 \n
* @param   unsigned short nDec \n
*                      I : 部品に表示する小数部の桁数 \n
	
* @return  部品に表示する数値\n
* @todo1.  2011.06.13[APT11-008] 新規作成
*/
double PARTSCMN_AdvanceNumber(double dData, unsigned short nDec)
{		
	//todo1 数値分割後の数値用	
	//整数部
	double DecNum =0;
	//小数部
	double IntNum =0;

	//todo1.数値を整数部と小数部に分ける
	DecNum= modf(dData,&IntNum);
	if( DecNum == 0) { return dData; } //変換する必要なし
//==============================================
//[NSV3 Porting] added condition to to avoid the negative sign
//Displayed during zero value - planio 749
//==============================================	
#ifdef _LINUX
	if(IntNum == -0.0)
	{
		IntNum = 0.0;
	}
#endif/*_LINUX*/

	double 	 nDecNum = 0;		
	int		nCount	= 0;
	double	nDigits = 1;
	//数値文字列変換用
	CHAR 	dDataNumm[(STRING_MAX_CHAR+1)*2];

	//少数部表示桁数＋１桁の数値を整数に変更する。
	for(nCount = 0; nCount < (nDec+1);nCount++){
		nDigits = nDigits *10;
	}
	//文字列に変換
	sprintf(dDataNumm,TEXT("%11.1f"),(DecNum*nDigits));
	
	//文字列を数値に置き換える。
	DecNum = atof(dDataNumm);
	
	//正負を判別し繰上げを行う
	if( DecNum >0.0){
	//正の場合
		DecNum = (DecNum + 5) * 0.1;
	}else{
	//負の場合
		DecNum = (DecNum - 5) * 0.1;
	}
	//小数部と整数部を分ける。
	modf(DecNum,&nDecNum);
//==============================================
//[NSV3 Porting] added condition to to avoid the negative sign
//Displayed during zero value - planio 749
//==============================================	
#ifdef _LINUX
	if(nDecNum == -0.0)
	{
		nDecNum = 0.0;
	}
#endif/*_LINUX*/	

	//数値の桁を元に戻す。
	for(nCount = 0; nCount < (nDec);nCount++){
		nDecNum = nDecNum *0.1;
	}
	//整数部と小数部を足して表示すり\値を作成する。
	nDecNum = IntNum+nDecNum;

	return nDecNum;
}


/**
*入力ﾊﾟｯﾄﾞ使用時のﾊﾞｰｺｰﾄﾞ入力。
* 
* @param   void* pUserDll \n
*                      I : ユーザDLLポインタ \n
*
* @return  入力ﾊﾟｯﾄﾞ使用時のﾊﾞｰｺｰﾄﾞ入力設定(true:許可 false:禁止)\n
*/
bool PARTSCMN_isEnableBCRInput(void* pUserDll)
{
	bool bRet = false;

	if (!pUserDll) { /* assert(0) */ return bRet;}
	
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pUserDll;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();

	PROJECT_FILE* pPrjData = 0;
	pPrjData = pprgGlobal->getprojectdata();

	if (pPrjData != 0)
	{
		if ((pPrjData->cOemPara[OEM_BCR_INPUT_BYTE] & OEM_BCR_INPUT_BIT) == 0)
		{
			bRet = true;
		}
	}

	return bRet;
}

//// Swaps byte order of each 16-bit unit until reaching NULL
void PARTSCMN_SwapStringByteOrder_ASCII(const char *src, char *dst)
{
	while (true)
	{
		*dst = *(src + 1);
		*(dst + 1) = *src;
		if (*dst == NULL || *(dst + 1) == NULL) { break; }
		src += 2;
		dst += 2;
	}
}

//// Swaps byte order of each 16-bit unit until reaching NULL
void PARTSCMN_SwapStringByteOrder_UTF16(const u_int16 *src, u_int16 *dst)
{
	while (true)
	{
		*dst = ((*src << 8) & 0xFF00) | ((*src >> 8) & 0xFF);
		if (*dst == NULL) { break; }
		++src;
		++dst;
	}
}
