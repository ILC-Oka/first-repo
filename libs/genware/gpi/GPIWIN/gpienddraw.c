/*
 * $(s)
 * ファイル名
 *			gpienddraw.c
 *
 * 機能
 *			描画終了通知用GPI
 *
 * 主関数
 *			GPIEndDraw()		- 描画処理終了通知関数。
 *
 * 著作権
 *			Copyright(c) 2008 International Laboratory Corp. 
 *
 * 履歴
 *          version   ( 作成/修正日 作成/修正者 )
 *          ---------------------------------------
 * @(h)     ver 2.10  ( '08.11.11   ILC         )
 *
 *
 */
#include <genifa.h>

/*
 *	<summary>	:	描画処理終了通知関数。
 *
 *	<parameter>	:	(i)short nTaskID;		:タスクID
 *											 マルチスクリーンの場合：タスクID
 *											 マルチスクリーン以外の場合:0
 *
 *	<return>	:	なし
 *
 *	<description>
 *				:	GPIに描画化の終了を通知するGPI関数
 *				 	GDEndDrawから呼び出される。
 *
 *	<hostory>	:	作成/改定日	担当者	改定内容
 *					-------------------------------------------------------
 *					'08.11.11	ILC 	新規作成
 */
void GPIEndDraw ( short nTaskID )
{
    /*  描画終了に必要な処理がある場合はここに記述する。 */
	/*  現状では無処理 */
	return ;
}
