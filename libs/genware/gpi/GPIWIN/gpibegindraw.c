/*
 * $(s)
 * ファイル名
 *			gpibegindraw.c
 *
 * 機能
 *			描画開始通知用GPI
 *
 * 主関数
 *			GPIBeginDraw()		- 描画処理開始通知関数。
 *
 * 著作権
 *			Copyright(c) 2008 International Laboratory Corp. 
 *
 * 履歴
 *          version   ( 作成/修正日 作成/修正者 )
 *          ---------------------------------------
 * @(h)     ver 2.10  ( '08.11.11   ILC          )
 *
 *
 */
#include <genifa.h>

/*
 *	<summary>	:	描画処理開始通知関数。
 *
 *	<parameter>	:	(i)short nTaskID;		:タスクID
 *											 マルチスクリーンの場合：タスクID
 *											 マルチスクリーン以外の場合:0
 *
 *	<return>	:	なし
 *
 *	<description>
 *				:	GPIに描画化の開始を通知するGPI関数。
 *				 	GDBeginDrawから呼び出される。
 *
 *	<hostory>	:	作成/改定日	担当者	改定内容
 *					-------------------------------------------------------
 *					'08.11.11	ILC 	新規作成
 */
void GPIBeginDraw ( short nTaskID )
{
    /*  描画前に必要な処理がある場合はここに記述する。 */
	/*  現状では無処理 */
	return ;
}
