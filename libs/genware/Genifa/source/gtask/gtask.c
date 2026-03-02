/*
 * $(s)
 * ファイル名
 *			gtask.c
 *
 * 機能
 *			GUIタスク管理
 *
 * 主関数
 *			GTInitControlTask_MS()	- 制御タスク初期処理
 *			GTQuitControlTask_MS()	- 制御タスク終了処理
 *			GTCreateTask_MS()		- GUIタスクを生成し起動する
 *			GTDeleteTask_MS()		- GUIタスクを停止し破棄する
 *			GTTaskPreempt_MS()		- GUIタスクを実行状態から実行可能状態に移す
 *			GTGetCurrentTaskID_MS()	- カレントタスクのタスク識別子を取得する
 *
 * 著作権
 *			Copyright(c) 2004-2006 International Laboratory Corp. 
 *
 * 履歴
 *			version   ( 作成/修正日 作成/修正者 )
 *			---------------------------------------
 * @(h) 	Ver 1.00　( '07.05.07	T.Sota		)
 *				- GENWARE3化に伴い関数名変更
 *				- マルチタスクGPI関数の呼出修正
 * @(h) 	ver 1.6n  ( '06.09.15	原			)
 *				- 制御タスクの初期/終了処理をGTInitControlTask_MS
 *				  /GTQuitControlTask_MSに分割
 *				- 関数名に"_MS"を追加
 * @(h) 	ver 1.6n  ( '06.04.17	原			)
 *				- マルチ画面同時出力対応用に新規作成
 *
 */
#include "genifa.h"
#include "gevent.h"
#include "gprivate.h"

/*
 *	<summary>	:	制御タスクの初期処理
 *
 *	<parameter> :	なし
 *
 *	<return>	:	TRUE	:初期処理成功
 *					FALSE	:初期処理失敗
 *
 *	<description>
 *				:	GPIInitControlTask_MSを使用して、制御タスクの初期処理を
 *					実行する。
 *					
 *	<history>	:	作成/改定日 担当者	改定内容
 *					-------------------------------------------------------
 *					'07.05.07	T.Sota	GENWARE3化に伴い関数名変更
 *					'06.09.15	原		新規作成
 */
short	GTInitControlTask(void)
{
	if( gftFunctionTable.fpGPIInitControlTask != NULL ){
		return (short)(( gftFunctionTable.fpGPIInitControlTask() == GPI_E_SUCCESS)? TRUE: FALSE);
	}
#ifdef	CHECK_GPI_FUNCTION
	else {
		GABORTERROR(1, GERROR_BAD_GPI_FUNCTION);
		GDSetError(NULL, GERROR_BAD_GPI_FUNCTION);
	}
#endif/*CHECK_GPI_FUNCTION*/
	return FALSE;
}

/*
 *	<summary>	:	制御タスクの終了処理
 *
 *	<parameter> :	なし
 *
 *	<return>	:	TRUE	:終了処理成功
 *					FALSE	:終了処理失敗
 *
 *	<description>
 *				:	GPIQuitControlTask_MSを使用して、GUI制御タスクの終了処理を
 *					実行する。
 *					
 *	<history>	:	作成/改定日 担当者	改定内容
 *					-------------------------------------------------------
 *					’07.05.07	T.Sota	GENWARE3化に伴い関数名変更
 *					'06.09.15	原		新規作成
 */
short	GTQuitControlTask(void)
{
	if( gftFunctionTable.fpGPIQuitControlTask != NULL ){
		return (short)((gftFunctionTable.fpGPIQuitControlTask() == GPI_E_SUCCESS)? TRUE: FALSE);
	}
#ifdef	CHECK_GPI_FUNCTION
	else {
		GABORTERROR(1, GERROR_BAD_GPI_FUNCTION);
		GDSetError(NULL, GERROR_BAD_GPI_FUNCTION);
	}
#endif/*CHECK_GPI_FUNCTION*/
	return FALSE;
}

/*
 *	<summary>	:	GUIタスクを生成し起動する
 *
 *	<parameter> :	(i)short nLogicalTaskID;	:タスク識別子(0～)
 *					(i)void *pTaskHandler;		:タスクハンドラ(ハンドラ関数のエントリポインタ)
 *					(i)void *pArgument; 		:引数へのポインタ（将来拡張用）
 *
 *	<return>	:	GPI_E_SUCCESS		:タスク生成成功
 *					GPI_E_DEV_FAILED	:タスク生成失敗
 *
 *	<description>
 *				:	GPICreateTaskを使用して、GUIタスクを生成し起動する。
 *					
 *					タスク識別子nLogicalTaskIDが1以上の場合は、GUIタスクを示す。
 *					タスク識別子は1からの連番で、制御タスクのヘッダ
 *					(G<プロジェクト名>.h)に生成されたタスクIDをを使用して指定する。
 *					タスク識別子nLogicalTaskIDが0の場合は、制御タスクを示す。
 *					制御タスクは既に起動済みなので、タスク管理のための処理のみを
 *					実行する。
 *					
 *					タスクハンドラpTaskHandlerはGUIタスクのエントリ関数への
 *					ポインタを指定する。
 *					タスクハンドラは以下の形式を取る。
 *					
 *					int G<スクリーン名>Main(void *pArgument);
 *					
 *					引数へのポインタpArgumentは将来拡張用に用意している。現状では未使用。
 *
 *	<hostory>	:	作成/改定日 担当者	改定内容
 *					-------------------------------------------------------
 *					’07.05.07	T.Sota	GENWARE3化に伴い関数名変更
 *					’06.04.17	原		新規作成
 */
short	GTCreateTask(short nLogicalTaskID, void *pTaskHandler, void *pArgument)
{
	if( gftFunctionTable.fpGPICreateTask != NULL ){
		return gftFunctionTable.fpGPICreateTask(nLogicalTaskID, pTaskHandler, pArgument);
	}
#ifdef	CHECK_GPI_FUNCTION
	else {
		GABORTERROR(1, GERROR_BAD_GPI_FUNCTION);
		GDSetError(NULL, GERROR_BAD_GPI_FUNCTION);
	}
#endif/*CHECK_GPI_FUNCTION*/
	return GPI_E_DEV_FAILED;
}

/*
 *	<summary>	:	GUIタスクを停止し破棄する
 *
 *	<parameter> :	(i)short nLogicalTaskID;		:タスク識別子(0～)
 *
 *	<return>	:	GPI_E_SUCCESS			:タスク破棄成功
 *					GPI_E_DEV_FAILED		:タスク破棄失敗
 *					GPI_E_INVALID_PARAM 	:該当タスク無し
 *
 *	<description>
 *				:	GPIDeleteTaskを使用して、GTCreateTaskで起動したGUIタスクを
 *					停止し破棄する。
 *					
 *					タスク識別子nLogicalTaskIDが1以上の場合は、GUIタスクを示す。
 *					タスク識別子nLogicalTaskIDが0の場合は、制御タスクを示す。
 *					制御タスクの停止・破棄は行わず、タスク管理のための終了処理
 *					のみを実行する。
 *
 *	<hostory>	:	作成/改定日 担当者	改定内容
 *					-------------------------------------------------------
 *					'07.05.07	T.Sota	GENWARE3化に伴い関数名変更
 *					’06.04.17	原		新規作成
 */
short	GTDeleteTask(short nLogicalTaskID)
{
	if( gftFunctionTable.fpGPIDeleteTask != NULL ){
		return gftFunctionTable.fpGPIDeleteTask(nLogicalTaskID);
	}
	#ifdef	CHECK_GPI_FUNCTION
	else {
		GABORTERROR(1, GERROR_BAD_GPI_FUNCTION);
		GDSetError(NULL, GERROR_BAD_GPI_FUNCTION);
	}
	#endif/*CHECK_GPI_FUNCTION*/
	return GPI_E_DEV_FAILED;
}

/*
 *	<summary>	:	GUIタスクを実行状態から実行可能状態に移す
 *
 *	<parameter> :	(i)short nLogicalTaskID;		:タスク識別子(0～)
 *
 *	<return>	:	GPI_E_SUCCESS			:状態移行成功
 *					GPI_E_DEV_FAILED		:状態移行失敗
 *					GPI_E_INVALID_PARAM 	:該当タスク無し
 *
 *	<description>
 *				:	GPITaskPreemptを使用して、GTCreateTaskで起動したGUIタスクを
 *					実行状態から実行可能状態（Lock状態）へ移行させ、他タスクへ
 *					CPUリソースを一旦解放する。
 *
 *	<hostory>	:	作成/改定日 担当者	改定内容
 *					-------------------------------------------------------
 *					’07.05.07	T.Sota	GENWARE3化に伴い関数名変更
 *					’06.04.17	原		新規作成
 */
short	GTTaskPreempt(void)
{
	if( gftFunctionTable.fpGPITaskPreempt != NULL ){
		return gftFunctionTable.fpGPITaskPreempt();
	}
	#ifdef	CHECK_GPI_FUNCTION
	else {
		GABORTERROR(1, GERROR_BAD_GPI_FUNCTION);
		GDSetError(NULL, GERROR_BAD_GPI_FUNCTION);
	}
	#endif/*CHECK_GPI_FUNCTION*/
	return GPI_E_DEV_FAILED;
}

/*
 *	<summary>	:	カレントタスクのタスク識別子を取得する
 *
 *	<parameter> :	無し
 *
 *	<return>	:	カレントタスクのタスク識別子(0～)
 *
 *	<description>
 *				:	GPIGetCurrentTaskIDを使用してカレントタスクのタスク識別子を
 *					取得する。
 *					
 *					自タスクが制御タスクならば0が返る。自タスクがGUIタスクならば
 *					1以上の値が返る。
 *
 *	<hostory>	:	作成/改定日 担当者	改定内容
 *					-------------------------------------------------------
 *					’07.05.07	T.Sota	GENWARE3化に伴い関数名変更
 *					’06.04.17	原		新規作成
 */
short	GTGetCurrentTaskID(void)
{
	if( gftFunctionTable.fpGPIGetCurrentTaskID != NULL ){
		return gftFunctionTable.fpGPIGetCurrentTaskID();
	}
	#ifdef	CHECK_GPI_FUNCTION
	else {
		GABORTERROR(1, GERROR_BAD_GPI_FUNCTION);
		GDSetError(NULL, GERROR_BAD_GPI_FUNCTION);
	}
	#endif/*CHECK_GPI_FUNCTION*/
	return GPI_E_DEV_FAILED;
}

