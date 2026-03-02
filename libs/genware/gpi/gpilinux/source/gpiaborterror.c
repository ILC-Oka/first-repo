/******************************************************************************/
/*! 
 *	@mainpage
 *		GPI for Armadillo-840 <BR>
 */
/******************************************************************************/
/*! 
 * @file		gpiaborterror.c
 * @brief		エラーコールバック関数
 * @author		ILC
 * @date		2014/04/22
 * @copyright	(c) 2014 International Laboratory Corporation.
*******************************************************************************
 *	@par		History
 *				- 2014/04/22
 *					-# 新規作成
*******************************************************************************
 *	@par		主関数
 *				- GPIAbortError()	エラーコールバック関数
 */
/*****************************************************************************/
#include "genifa.h"


/*-----------------------------------------------------------------------------
     GPIAbortError
-----------------------------------------------------------------------------*/
/*!
 *	@brief			エラーコールバック関数
 *	@param[in]		usErrorCode		エラーコード値
 *	@param[in]		pszFileName		障害の発生したファイル名
 *	@param[in]		ulLine			障害の発生したファイル行数
 *	@return			なし
 *	@par			description
 */
void	GPIAbortError(unsigned short usErrorCode, char *pszFileName, unsigned long ulLine)
{
	printf("error code = %d, file:%s(%d)\n", usErrorCode, pszFileName, ulLine );

	return;
}
