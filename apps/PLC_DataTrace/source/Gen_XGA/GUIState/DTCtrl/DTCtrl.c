#include "..\PLCDATATRACE.h"
#include "DTCtrl_def.h"
#include "DTCtrl.h"

#include "DataTraceCtrlMain_def.h"
#include "DataTraceCtrlMain.h"
#include "DataTraceCtrlMain.prc"

/******************************************************************************
	xxxMAIN関数は、FS使用時の関数のため、ｺﾝﾊﾟｲﾙｽｲｯﾁで切っておく
******************************************************************************/
/*#define USE_MAIN_FUNCTION*/

/*[>__RD_ACTIVITY_ARRAY__*/
/* アクティビティ情報配列 */
/*[>__RD_ACTIVITY_EXTERN__*/
extern const RDST_ACTIVITY _DTCtrlActMain;
/*<]__RD_ACTIVITY_EXTERN__*/

const RDST_ACTIVITY* const arrayActivityDTCtrl[]=
{
	/*[>__RD_ACTIVITY_ARRAY_MAP__*/
	&_DTCtrlActMain,	/**/
	/*<]__RD_ACTIVITY_ARRAY_MAP__*/
};
/*<]__RD_ACTIVITY_ARRAY__*/


/*[>__RD_STATE_MACHINE_INIT__*/
RDST_RESULT DTCtrlStMachineInit( HRDSTATE hState )
{
	RDST_RESULT rdResult = RDST_NO_ERROR;
	rdResult = RDSTInitStMachine( hState, (ID_DTCTRL_ST_LRG_END-1), arrayActivityDTCtrl, ID_DATATRACE_CTRL_MAIN, ID_MAIN_STATE_OFFLINE );

	return rdResult;
}
/*<]__RD_STATE_MACHINE_INIT__*/


static RDSTATE thisState;
static RDEVENT thisEvent;
static HRDSTATE hThisState = NULL;
static HRDEVENT hThisEvent = NULL;

/*[>__GUISTATE_SET_HANDLE__*/
void SetDTCtrlStateHandle( HRDSTATE hState )
{
	hThisState = hState;
}
/*<]__GUISTATE_SET_HANDLE__*/

/*[>__RD_GET_HANDLE__*/
HRDSTATE GetDTCtrlHandle(void)
/*<]__RD_GET_HANDLE__*/
{
	return hThisState;
}

/*[>__RD_GET_EVENT_HANDLE__*/
HRDEVENT GetDTCtrlEventHandle(void)
/*<]__RD_GET_EVENT_HANDLE__*/
{
	return hThisEvent;
}

#ifdef USE_MAIN_FUNCTION

/*[>__RD_MODE_MAIN__*/
void DTCtrlMain(void)
/*<]__RD_MODE_MAIN__*/
{
	RDEventMessage msg;
	RDST_RESULT rdResult = RDST_NO_ERROR;
#ifdef _RD_DEBUG_
	static RDST_HANDLER_RET oldState = 0;
	static RDST_HANDLER_RET nowState = 0;
	static UINT32 nCnt = 0;
#endif

	rdResult = RDSTInitEvent( &thisEvent );
	if( rdResult != RDST_NO_ERROR ){
		/* システム固有で使用可能なエラー処理があればここに記述してください */

		return;
	}
    hThisEvent = &thisEvent;

	/*[>__RD_INIT__*/
	rdResult = RDSTInit( &thisState, ID_DTCTRL, (ID_DTCTRL_ST_LRG_END-1), arrayActivityDTCtrl, ID_DATATRACE_CTRL_MAIN, ID_MAIN_STATE_OFFLINE );
	/*<]__RD_INIT__*/


	if( rdResult != RDST_NO_ERROR ){
		/* システム固有で使用可能なエラー処理があればここに記述してください */

		return;
	}
    hThisState = &thisState;

#ifdef _RD_DEBUG_
	oldState = RDSTGetState( hThisState );
#endif

	while( 1 ){
		if( RDSTGetEvent( hThisEvent, 0, &msg, -1 ) != RDST_NO_ERROR ){
			continue;
		}


		/* 無限ループを避けるため終了処理を追加してください。 */


		/* 状態遷移処理 */
		rdResult = RDSTDoEvent( hThisState, msg.event, msg.lparam, msg.uparam );
		if( rdResult != RDST_NO_ERROR ){
			/* システム固有で使用可能なエラー処理があればここに記述してください */

			return;
		}

#ifdef _RD_DEBUG_
		/* 状態遷移ログ出力処理 */
		nowState = RDSTGetState( hThisState );
		rdResult = RDOutputDebug( (UINT8*)"DTCtrl", nCnt, oldState, nowState, msg.event, msg.lparam, msg.uparam, hThisState->divInfo, hThisState->divInfoEntry, hThisState->divInfoExit );
		if( rdResult != RDST_NO_ERROR ){
			/* システム固有で使用可能なエラー処理があればここに記述してください */

			return;
		}

		nCnt++;
		oldState = nowState;
#endif
	}

	rdResult = RDSTQuitEvent(hThisEvent);
	if( rdResult != RDST_NO_ERROR ){
		/* システム固有で使用可能なエラー処理があればここに記述してください */

		return;
	}

	rdResult = RDSTQuit( hThisState );
	if( rdResult != RDST_NO_ERROR ){
		/* システム固有で使用可能なエラー処理があればここに記述してください */

		return;
	}
}

#endif	/*#ifdef USE_MAIN_FUNCTION*/

/*[>__RD_HANDLER(CmdDataTraceCtrError)__*/
/******************************************
[>__RD_HANDLER_COMMENT__

<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→状態維持
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET CmdDataTraceCtrError( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(CmdDataTraceCtrError)__[]*/

/*[>HANDLER_GUISCENARIO*/

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_HDLR_RET_ST_KEEP;
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(CmdDataTraceCtrError)__*/

/*[>__RD_HANDLER(CmdDataTraceCtrIgnore)__*/
/******************************************
[>__RD_HANDLER_COMMENT__

<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→状態維持
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET CmdDataTraceCtrIgnore( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(CmdDataTraceCtrIgnore)__[]*/

/*[>HANDLER_GUISCENARIO*/

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_HDLR_RET_ST_KEEP;
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(CmdDataTraceCtrIgnore)__*/

/*[>__RD_HANDLER(CmdDataTraceCtrPending)__*/
/******************************************
[>__RD_HANDLER_COMMENT__

<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→状態維持
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET CmdDataTraceCtrPending( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(CmdDataTraceCtrPending)__[]*/

/*[>HANDLER_GUISCENARIO*/

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_HDLR_RET_ST_KEEP;
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(CmdDataTraceCtrPending)__*/


