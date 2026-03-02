/*
* $(s)
* ファイル名
*			gpimstartanimation.c
*
* 機能
*			GPIメニュー用スクリーン処理関数群
*
* 主関数
*			GPIMInitScreen()			- スクリーン初期化
*			GPIMSetActiveScreenIndex()	- 対象となるスクリーンのインデックス設定
*			GPIMGetActiveScreenIndex()	- 対象となるスクリーンのインデックス取得
*			GPIMSetScreenBitmap()		- スクリーンビットマップ設定
*			GPIMGetScreenBitmap()		- スクリーンビットマップ取得
*
* 著作権
*			Copyright(c) 2004-2007 International Laboratory Corp. 
*
* 履歴
*          version   ( 作成/修正日 作成/修正者 )
*          ---------------------------------------
* @(h)     ver 1.00  ( '07.05.16   曽田          )
*				- GPIメニュー用スクリーン処理
*
*/
#include <windows.h>
#include <genifa.h>
#include "gpidefine.h"
#include "gpimenu.h"

GPIScreen s_gsInfo[MAX_SCREEN_NUM];		/* スクリーン情報		*/
unsigned short nActiveScreenIndex = 0;	/* アクティブスクリーン */

/*
 *	<summary>		:	GPIメニュー用スクリーン情報初期化
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	TRUE:初期化成功
 *
 *	<description>	:	GPIメニュー用スクリーン情報を初期化
 *						アクティブなスクリーンインデックスを0に設定
 *						
 */
BOOL GPIMInitScreen( void )
{
	memset( s_gsInfo, 0, sizeof(s_gsInfo) );

	GPIMSetActiveScreenIndex( 0 );

	return TRUE;
}

/*
 *	<summary>		:	GPIメニュー用アクティブスクリーン設定
 *
 *	<parameter>		:	nIndex:	インデックス番号
 *
 *	<return>		:	FALSE:設定失敗
 *						TRUE:設定成功
 *
 *	<description>	:	アクティブなスクリーンインデックスを設定
 *						
 */
BOOL GPIMSetActiveScreenIndex( int nIndex )
{
	if( nIndex >= MAX_SCREEN_NUM || nIndex < 0 ){
		return FALSE;
	}

	nActiveScreenIndex = nIndex;

	return TRUE;
}

/*
 *	<summary>		:	GPIメニュー用アクティブスクリーン取得設定
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	0～:アクティブなスクリーンのインデックス番号
 *
 *	<description>	:	現在設定しているアクティブスクリーンのインデックス番号を返す
 *						
 */
int GPIMGetActiveScreenIndex( void )
{
	return nActiveScreenIndex;
}

/*
 *	<summary>		:	GPIメニュー用スクリーンビットマップ設定
 *
 *	<parameter>		:	nIndex:	インデックス番号
 *						hScreenDibSection: スクリーンビットマップ(DIBSection)
 *
 *	<return>		:	FALSE:設定失敗
 *						TRUE:設定成功
 *
 *	<description>	:	スクリーンイメージを保持するビットマップを設定。
 *						登録するビットマップはCreateDIBSectionの必要がある。
 *						
 */
BOOL GPIMSetScreenBitmap( int nIndex, const HBITMAP hScreenDibSection )
{
	if( nIndex >= MAX_SCREEN_NUM || nIndex < 0 ){
		return FALSE;
	}

	s_gsInfo[nIndex].hScreenDibSection = hScreenDibSection;

	return TRUE;
}   

/*
 *	<summary>		:	GPIメニュー用スクリーンビットマップ取得
 *
 *	<parameter>		:	nIndex:	インデックス番号
 *
 *	<return>		:	NULL:インデックス番号が不正かビットマップが未登録
 *						NULL以外:ビットマップハンドル
 *
 *	<description>	:	指定したインデックス番号のビットマップを取得
 *						
 */
const HBITMAP GPIMGetScreenBitmap( int nIndex )
{
	if( nIndex >= MAX_SCREEN_NUM || nIndex < 0 ){
		return FALSE;
	}

	return s_gsInfo[nIndex].hScreenDibSection;
}
