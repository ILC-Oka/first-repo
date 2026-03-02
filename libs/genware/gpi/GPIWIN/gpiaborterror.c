/*
 * $(s)
 * ファイル名
 *			gpiaborterror.c
 *
 * 機能
 *			エラーコールバック関数
 *
 * 主関数
 *			GPIAbortError()		- エラーコールバック関数
 *
 * 著作権
 *			Copyright(c) 2004-2005 International Laboratory Corp. 
 *
 * 履歴
 *          version   ( 作成/修正日 作成/修正者 )
 *          ---------------------------------------
 * @(h)     ver 1.60  ( '05.06.05   原          )
 *				- エラーコールバックのエントリのみ用意
 *
 */
#include <genifa.h>

/*
 *	<summary>		:	エラーコールバック関数
 *
 *	<parameter>		:	(i) unsigned short usErrorCode	: エラーコード値
 *						(i) char *pszFileName			: 障害の発生したファイル名
 *						(i) unsigned long ulLine		: 障害の発生したファイル行数
 *					
 *	<return>		:	なし
 *
 *	<description>	:	GABORTERRORで条件が成立した場合に呼び出される関数
 *
 *	<histroy>		:	0.00    T.Terawaki      インタフェース作成日（2003/04/17)
 *
 */
void	GPIAbortError( unsigned short usErrorCode, char *pszFileName, unsigned long ulLine)
{
	return;
}
