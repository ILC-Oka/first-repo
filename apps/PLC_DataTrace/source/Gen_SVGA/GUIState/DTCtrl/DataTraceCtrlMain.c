#include "..\PLCDATATRACE.h"
#include "..\PLCDATATRACE_def.h"
#include "DataTraceCtrlMain_def.h"
#include "DataTraceCtrlMain.h"
#include "DataTraceCtrlMain.prc"

#include "..\..\GPLC_DATATRACE_SVGA_GUIStateScreen.h"
#include "..\..\GScript.h"

#include "..\..\GControlID.h"
#include "..\..\GDBObject.h"
#include "..\..\GResource.h"

#include "gbutton.h"
#include "gtextbox.h"
#include "gstatictext.h"
#include "gsrect.h"

#include "CommonDataTrace.h"

/**************************************************************************/
/***	文字列ﾘｿｰｽID定義（状態遷移による制御用）						***/
/**************************************************************************/
static WORD	gwDataTraceStrID[ID_DTCTRL_ST_MAIN_END][2] =
{
	{0,							ID_STRING00055	},	/*ﾃﾞﾌｫﾙﾄ(ｱｲﾄﾞﾙ)			*/
	{ID_MAIN_STATE_OFFLINE,		ID_STRING00060	},	/*ﾃﾞｰﾀﾄﾚｰｽ-ｵﾌﾗｲﾝ		*/
	{ID_MAIN_STATE_IDLE,		ID_STRING00055	},	/*ﾃﾞｰﾀﾄﾚｰｽ-ｱｲﾄﾞﾙ		*/
	{ID_MAIN_STATE_READING,		ID_STRING00056	},	/*ﾃﾞｰﾀﾄﾚｰｽ-読出中		*/
	{ID_MAIN_STATE_AUTOREADING,	ID_STRING00056	},	/*ﾃﾞｰﾀﾄﾚｰｽ-自動読出中	*/
	{ID_MAIN_STATE_SAMP,		ID_STRING00057	},	/*ﾃﾞｰﾀﾄﾚｰｽ-ｻﾝﾌﾟﾘﾝｸﾞ		*/
	{ID_MAIN_STATE_TRIGGER,		ID_STRING00058	},	/*ﾃﾞｰﾀﾄﾚｰｽ-ﾄﾘｶﾞ済		*/
	{ID_MAIN_STATE_END,			ID_STRING00061	},	/*ﾃﾞｰﾀﾄﾚｰｽ-終了			*/
	{ID_MAIN_STATE_COMP,		ID_STRING00059	},	/*ﾃﾞｰﾀﾄﾚｰｽ-完了			*/
};


/**************************************************************************/
/***	関数															***/
/**************************************************************************/
static	void	CtrlDataTraceBtn(WORD wCtrlIdx, BOOL bState);
static	void	CtrlDataTraceStatus(WORD wStatus);
static	WORD	getStatusStrID(WORD wStatus);

static	void	SetStatusOffLine(WORD wStatus);
static	void	SetStatusIdle(WORD wStatus);
static	void	SetStatusReading(WORD wStatus);
static	void	SetStatusAutoReading(WORD wStatus);
static	void	SetStatusSampling(WORD wStatus);
static	void	SetStatusTrigger(WORD wStatus);
static	void	SetStatusEnd(WORD wStatus);
static	void	SetStatusComplete(WORD wStatus);

void	SetCtrlStatus(WORD wStatus);
void	SetConfigReadCtrl(BOOL bState);
void	SetConfigReadVisCtrl(BOOL bState);
void	SetSampVisCtrl(BOOL bState);
void	SetConfigReadItemVisCtrl(BOOL bState);

/*[>__RD_DIV_HANDLER(_divFuncDTCtrlMain_ST003_EV009)__*/
/* 読出完了処理 */
RDST_HDLR_RET _divFuncDTCtrlMain_ST003_EV009( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
	RDST_HDLR_RET asRet = 0;

	switch(getPreviousState(hState, event, lpLParam, upUParam)) {
		case ID_MAIN_STATE_IDLE:
			asRet = doCmdMainStateReadingEventReadEnd_StateIdle( hState, event, lpLParam, upUParam );
			_RDST_SET_DIV_INFO(1);
			break;
		case ID_MAIN_STATE_END:
			asRet = doCmdMainStateReadingEventReadEnd_StateEnd( hState, event, lpLParam, upUParam );
			_RDST_SET_DIV_INFO(2);
			break;
		case ID_MAIN_STATE_COMP:
			asRet = doCmdMainStateReadingEventReadEnd_StateComp( hState, event, lpLParam, upUParam );
			_RDST_SET_DIV_INFO(3);
			break;
		default:
			asRet = doCmdMainStateReadingEventReadEnd_Default( hState, event, lpLParam, upUParam );
			_RDST_SET_DIV_INFO(4);
	}

	return asRet;
}
/*<]__RD_DIV_HANDLER(_divFuncDTCtrlMain_ST003_EV009)__*/



RDST_HDLR_RET	grdstHoldStateID = ID_MAIN_STATE_OFFLINE;


void setPreviousState(HRDSTATE hState)
{
	if (NULL != hState) {
		grdstHoldStateID = (RDST_HDLR_RET)hState->nowSt;
	}
}

/*[>__RD_DIV_FUNC(getPreviousState)__*/
RDST_HDLR_RET getPreviousState( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(getPreviousState)__[]*/

	return(grdstHoldStateID);
}
/*<]__RD_DIV_FUNC(getPreviousState)__*/

/*[>__RD_DIV_HANDLER(_divFuncDTCtrlMain_ST001_EV007)__*/
/* ｵﾝﾗｲﾝ復帰処理 */
RDST_HDLR_RET _divFuncDTCtrlMain_ST001_EV007( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
	RDST_HDLR_RET asRet = 0;

	switch(getPreviousState(hState, event, lpLParam, upUParam)) {
		case ID_MAIN_STATE_IDLE:
			asRet = doCmdMainStateOffLineEventOnLine_StateIdle( hState, event, lpLParam, upUParam );
			_RDST_SET_DIV_INFO(1);
			break;
		case ID_MAIN_STATE_READING:
			asRet = doCmdMainStateOffLineEventOnLine_StateReading( hState, event, lpLParam, upUParam );
			_RDST_SET_DIV_INFO(2);
			break;
		case ID_MAIN_STATE_AUTOREADING:
			asRet = doCmdMainStateOffLineEventOnLine_StateAutoReading( hState, event, lpLParam, upUParam );
			_RDST_SET_DIV_INFO(3);
			break;
		case ID_MAIN_STATE_SAMP:
			asRet = doCmdMainStateOffLineEventOnLine_StateSamp( hState, event, lpLParam, upUParam );
			_RDST_SET_DIV_INFO(4);
			break;
		case ID_MAIN_STATE_TRIGGER:
			asRet = doCmdMainStateOffLineEventOnLine_StateTrigger( hState, event, lpLParam, upUParam );
			_RDST_SET_DIV_INFO(5);
			break;
		case ID_MAIN_STATE_END:
			asRet = doCmdMainStateOffLineEventOnLine_StateEnd( hState, event, lpLParam, upUParam );
			_RDST_SET_DIV_INFO(6);
			break;
		case ID_MAIN_STATE_COMP:
			asRet = doCmdMainStateOffLineEventOnLine_StateComp( hState, event, lpLParam, upUParam );
			_RDST_SET_DIV_INFO(7);
			break;
		default:
			asRet = doCmdMainStateOffLineEventOnLine_Default( hState, event, lpLParam, upUParam );
			_RDST_SET_DIV_INFO(8);
	}

	return asRet;
}
/*<]__RD_DIV_HANDLER(_divFuncDTCtrlMain_ST001_EV007)__*/


/*[>__RD_HANDLER(doCmdMainStateIdleEventBtnSet)__*/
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
RDST_HDLR_RET doCmdMainStateIdleEventBtnSet( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateIdleEventBtnSet)__[]*/

/*[>HANDLER_GUISCENARIO*/

/*<]HANDLER_GUISCENARIO*/

	/******************************/
	/*	ｺﾝﾌｨｸﾞﾚｰｼｮﾝOKﾎﾞﾀﾝ押下	***/
	/******************************/
	/*ﾎﾞﾀﾝ制御					*/
	SetConfigReadCtrl(FALSE);
	/*ﾃｷｽﾄ制御					*/
	SetConfigReadVisCtrl(FALSE);

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_HDLR_RET_ST_KEEP;
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateIdleEventBtnSet)__*/

/*[>__RD_HANDLER(doCmdMainStateEndEventBtnSet)__*/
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
RDST_HDLR_RET doCmdMainStateEndEventBtnSet( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateEndEventBtnSet)__[]*/

/*[>HANDLER_GUISCENARIO*/

/*<]HANDLER_GUISCENARIO*/

	/******************************/
	/*	ｺﾝﾌｨｸﾞﾚｰｼｮﾝOKﾎﾞﾀﾝ押下	***/
	/******************************/
	/*ﾎﾞﾀﾝ制御					*/
	SetConfigReadCtrl(FALSE);
	/*ﾃｷｽﾄ制御					*/
	SetConfigReadVisCtrl(FALSE);

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_HDLR_RET_ST_KEEP;
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateEndEventBtnSet)__*/

/*[>__RD_HANDLER(doCmdMainStateCompEventBtnSet)__*/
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
RDST_HDLR_RET doCmdMainStateCompEventBtnSet( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateCompEventBtnSet)__[]*/

/*[>HANDLER_GUISCENARIO*/

/*<]HANDLER_GUISCENARIO*/

	/******************************/
	/*	ｺﾝﾌｨｸﾞﾚｰｼｮﾝOKﾎﾞﾀﾝ押下	***/
	/******************************/
	/*ﾎﾞﾀﾝ制御					*/
	SetConfigReadCtrl(FALSE);
	/*ﾃｷｽﾄ制御					*/
	SetConfigReadVisCtrl(FALSE);

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_HDLR_RET_ST_KEEP;
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateCompEventBtnSet)__*/

/*[>__RD_HANDLER(doCmdMainStateOffLineEventBtnSet)__*/
/******************************************
[>__RD_HANDLER_COMMENT__

<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_IDLE
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdMainStateOffLineEventBtnSet( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateOffLineEventBtnSet)__[]*/

/*[>HANDLER_GUISCENARIO*/
	/******************************/
	/*	ｺﾝﾌｨｸﾞﾚｰｼｮﾝOKﾎﾞﾀﾝ押下	***/
	/******************************/
	SetCtrlStatus(ID_MAIN_STATE_IDLE);
	/*状態遷移前に現在状態保存	*/
	setPreviousState(hState);
	/*ﾎﾞﾀﾝ制御					*/
	SetConfigReadCtrl(FALSE);
	/*ﾃｷｽﾄ制御					*/
	SetConfigReadVisCtrl(FALSE);

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_IDLE );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateOffLineEventBtnSet)__*/

/*[>__RD_HANDLER(doCmdMainStateIdleEventBtnExec)__*/
/******************************************
[>__RD_HANDLER_COMMENT__

<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_SAMP
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdMainStateIdleEventBtnExec( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateIdleEventBtnExec)__[]*/

/*[>HANDLER_GUISCENARIO*/
	/******************************/
	/*	実行ﾎﾞﾀﾝ押下			***/
	/******************************/
	SetCtrlStatus(ID_MAIN_STATE_SAMP);
	/*状態遷移前に現在状態保存*/
	setPreviousState(hState);
	/*ﾎﾞﾀﾝ制御					*/
	SetConfigReadCtrl(FALSE);
	/*ﾃｷｽﾄ制御					*/
	SetConfigReadVisCtrl(FALSE);

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_SAMP );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateIdleEventBtnExec)__*/

/*[>__RD_HANDLER(doCmdMainStateEndEventBtnExec)__*/
/******************************************
[>__RD_HANDLER_COMMENT__

<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_SAMP
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdMainStateEndEventBtnExec( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateEndEventBtnExec)__[]*/

/*[>HANDLER_GUISCENARIO*/
	/******************************/
	/*	実行ﾎﾞﾀﾝ押下			***/
	/******************************/
	SetCtrlStatus(ID_MAIN_STATE_SAMP);
	/*状態遷移前に現在状態保存*/
	setPreviousState(hState);
	/*ﾎﾞﾀﾝ制御					*/
	SetConfigReadCtrl(FALSE);
	/*ﾃｷｽﾄ制御					*/
	SetConfigReadVisCtrl(FALSE);

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_SAMP );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateEndEventBtnExec)__*/

/*[>__RD_HANDLER(doCmdMainStateCompEventBtnExec)__*/
/******************************************
[>__RD_HANDLER_COMMENT__

<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_SAMP
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdMainStateCompEventBtnExec( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateCompEventBtnExec)__[]*/

/*[>HANDLER_GUISCENARIO*/
	/******************************/
	/*	実行ﾎﾞﾀﾝ押下			***/
	/******************************/
	SetCtrlStatus(ID_MAIN_STATE_SAMP);
	/*状態遷移前に現在状態保存*/
	setPreviousState(hState);
	/*ﾎﾞﾀﾝ制御					*/
	SetConfigReadCtrl(FALSE);
	/*ﾃｷｽﾄ制御					*/
	SetConfigReadVisCtrl(FALSE);

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_SAMP );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateCompEventBtnExec)__*/

/*[>__RD_HANDLER(doCmdMainStateSampEventBtnStop)__*/
/******************************************
[>__RD_HANDLER_COMMENT__

<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_IDLE
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdMainStateSampEventBtnStop( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateSampEventBtnStop)__[]*/

/*[>HANDLER_GUISCENARIO*/
	/******************************/
	/*	停止ﾎﾞﾀﾝ押下			***/
	/******************************/
	SetCtrlStatus(ID_MAIN_STATE_IDLE);
	/*状態遷移前に現在状態保存*/
	setPreviousState(hState);

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_IDLE );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateSampEventBtnStop)__*/

/*[>__RD_HANDLER(doCmdMainStateTriggerEventBtnStop)__*/
/******************************************
[>__RD_HANDLER_COMMENT__

<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_END
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdMainStateTriggerEventBtnStop( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateTriggerEventBtnStop)__[]*/

/*[>HANDLER_GUISCENARIO*/
	/******************************/
	/*	停止ﾎﾞﾀﾝ押下			***/
	/******************************/
	SetCtrlStatus(ID_MAIN_STATE_END);
	/*状態遷移前に現在状態保存*/
	setPreviousState(hState);

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_END );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateTriggerEventBtnStop)__*/

/*[>__RD_HANDLER(doCmdMainStateSampEventBtnTrigger)__*/
/******************************************
[>__RD_HANDLER_COMMENT__

<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_TRIGGER
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdMainStateSampEventBtnTrigger( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateSampEventBtnTrigger)__[]*/

/*[>HANDLER_GUISCENARIO*/
	/******************************/
	/*	ﾄﾘｶﾞﾎﾞﾀﾝ押下			***/
	/******************************/
	SetCtrlStatus(ID_MAIN_STATE_TRIGGER);
	/*状態遷移前に現在状態保存*/
	setPreviousState(hState);

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_TRIGGER );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateSampEventBtnTrigger)__*/

/*[>__RD_HANDLER(doCmdMainStateIdleEventBtnRead)__*/
/******************************************
[>__RD_HANDLER_COMMENT__

<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_READING
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdMainStateIdleEventBtnRead( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateIdleEventBtnRead)__[]*/

/*[>HANDLER_GUISCENARIO*/
	/******************************/
	/*	読出ﾎﾞﾀﾝ押下			***/
	/******************************/
	SetCtrlStatus(ID_MAIN_STATE_READING);
	/*状態遷移前に現在状態保存*/
	setPreviousState(hState);

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_READING );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateIdleEventBtnRead)__*/

/*[>__RD_HANDLER(doCmdMainStateEndEventBtnRead)__*/
/******************************************
[>__RD_HANDLER_COMMENT__

<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_READING
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdMainStateEndEventBtnRead( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateEndEventBtnRead)__[]*/

/*[>HANDLER_GUISCENARIO*/
	/******************************/
	/*	読出ﾎﾞﾀﾝ押下			***/
	/******************************/
	SetCtrlStatus(ID_MAIN_STATE_READING);
	/*状態遷移前に現在状態保存*/
	setPreviousState(hState);

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_READING );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateEndEventBtnRead)__*/

/*[>__RD_HANDLER(doCmdMainStateCompEventBtnRead)__*/
/******************************************
[>__RD_HANDLER_COMMENT__

<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_READING
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdMainStateCompEventBtnRead( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateCompEventBtnRead)__[]*/

/*[>HANDLER_GUISCENARIO*/
	/******************************/
	/*	読出ﾎﾞﾀﾝ押下			***/
	/******************************/
	SetCtrlStatus(ID_MAIN_STATE_READING);
	/*状態遷移前に現在状態保存*/
	setPreviousState(hState);

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_READING );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateCompEventBtnRead)__*/

/*[>__RD_HANDLER(doCmdMainStateReadingEventReadEnd_StateIdle)__*/
/******************************************
[>__RD_HANDLER_COMMENT__
ﾃﾞ^-ﾀﾄﾚｰｽ-ｱｲﾄﾞﾙの場合
<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_IDLE
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdMainStateReadingEventReadEnd_StateIdle( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateReadingEventReadEnd_StateIdle)__[]*/

/*[>HANDLER_GUISCENARIO*/
	/******************************/
	/*	読出終了				***/
	/******************************/
	SetCtrlStatus(ID_MAIN_STATE_IDLE);
	/*状態遷移前に現在状態保存*/
	setPreviousState(hState);
	/*ﾎﾞﾀﾝ制御					*/
	SetConfigReadCtrl(TRUE);
	/*ﾃｷｽﾄ制御					*/
	SetConfigReadVisCtrl(TRUE);
	SetConfigReadItemVisCtrl(TRUE);

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_IDLE );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateReadingEventReadEnd_StateIdle)__*/

/*[>__RD_HANDLER(doCmdMainStateReadingEventReadEnd_StateEnd)__*/
/******************************************
[>__RD_HANDLER_COMMENT__
ﾃﾞｰﾀﾄﾚｰｽ-終了の場合
<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_END
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdMainStateReadingEventReadEnd_StateEnd( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateReadingEventReadEnd_StateEnd)__[]*/

/*[>HANDLER_GUISCENARIO*/
	/******************************/
	/*	読出終了				***/
	/******************************/
	SetCtrlStatus(ID_MAIN_STATE_END);
	/*状態遷移前に現在状態保存*/
	setPreviousState(hState);
	/*ﾎﾞﾀﾝ制御					*/
	SetConfigReadCtrl(TRUE);
	/*ﾃｷｽﾄ制御					*/
	SetConfigReadVisCtrl(TRUE);
	SetConfigReadItemVisCtrl(TRUE);

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_END );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateReadingEventReadEnd_StateEnd)__*/

/*[>__RD_HANDLER(doCmdMainStateReadingEventReadEnd_StateComp)__*/
/******************************************
[>__RD_HANDLER_COMMENT__
ﾃﾞｰﾀﾄﾚｰｽ-完了の場合
<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_COMP
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdMainStateReadingEventReadEnd_StateComp( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateReadingEventReadEnd_StateComp)__[]*/

/*[>HANDLER_GUISCENARIO*/
	/******************************/
	/*	読出終了				***/
	/******************************/
	SetCtrlStatus(ID_MAIN_STATE_COMP);
	/*状態遷移前に現在状態保存*/
	setPreviousState(hState);
	/*ﾎﾞﾀﾝ制御					*/
	SetConfigReadCtrl(TRUE);
	/*ﾃｷｽﾄ制御					*/
	SetConfigReadVisCtrl(TRUE);
	SetConfigReadItemVisCtrl(TRUE);

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_COMP );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateReadingEventReadEnd_StateComp)__*/

/*[>__RD_HANDLER(doCmdMainStateReadingEventReadEnd_Default)__*/
/******************************************
[>__RD_HANDLER_COMMENT__
デフォルト処理
<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_IDLE
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdMainStateReadingEventReadEnd_Default( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateReadingEventReadEnd_Default)__[]*/

/*[>HANDLER_GUISCENARIO*/
	/******************************/
	/*	読出終了				***/
	/******************************/
	SetCtrlStatus(ID_MAIN_STATE_IDLE);
	/*状態遷移前に現在状態保存*/
	setPreviousState(hState);

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_IDLE );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateReadingEventReadEnd_Default)__*/

/*[>__RD_HANDLER(doCmdMainStateAutoReadingEventReadEnd)__*/
/******************************************
[>__RD_HANDLER_COMMENT__

<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_COMP
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdMainStateAutoReadingEventReadEnd( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateAutoReadingEventReadEnd)__[]*/

/*[>HANDLER_GUISCENARIO*/
	/******************************/
	/*	読出終了				***/
	/******************************/
	SetCtrlStatus(ID_MAIN_STATE_COMP);
	/*状態遷移前に現在状態保存*/
	setPreviousState(hState);
	/*ﾎﾞﾀﾝ制御					*/
	SetConfigReadCtrl(TRUE);
	/*ﾃｷｽﾄ制御					*/
	SetConfigReadVisCtrl(TRUE);
	SetConfigReadItemVisCtrl(TRUE);

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_COMP );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateAutoReadingEventReadEnd)__*/

/*[>__RD_HANDLER(doCmdMainStateTriggerEventTraceEnd)__*/
/******************************************
[>__RD_HANDLER_COMMENT__

<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_AUTOREADING
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdMainStateTriggerEventTraceEnd( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateTriggerEventTraceEnd)__[]*/

/*[>HANDLER_GUISCENARIO*/
	/******************************/
	/*	ﾄﾚｰｽ完了				***/
	/******************************/
	SetCtrlStatus(ID_MAIN_STATE_AUTOREADING);
	/*状態遷移前に現在状態保存*/
	setPreviousState(hState);

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_AUTOREADING );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateTriggerEventTraceEnd)__*/

/*[>__RD_HANDLER(doCmdMainStateOffLineEventOnLine_StateIdle)__*/
/******************************************
[>__RD_HANDLER_COMMENT__
ﾃﾞ^-ﾀﾄﾚｰｽ-ｱｲﾄﾞﾙの場合
<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_IDLE
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdMainStateOffLineEventOnLine_StateIdle( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateOffLineEventOnLine_StateIdle)__[]*/

/*[>HANDLER_GUISCENARIO*/
	/******************************/
	/*	通信復帰				***/
	/******************************/
	SetCtrlStatus(ID_MAIN_STATE_IDLE);
	/*状態遷移前に現在状態保存*/
	setPreviousState(hState);

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_IDLE );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateOffLineEventOnLine_StateIdle)__*/

/*[>__RD_HANDLER(doCmdMainStateOffLineEventOnLine_StateReading)__*/
/******************************************
[>__RD_HANDLER_COMMENT__
ﾃﾞｰﾀﾄﾚｰｽ-読出中の場合
<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_IDLE
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdMainStateOffLineEventOnLine_StateReading( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateOffLineEventOnLine_StateReading)__[]*/

/*[>HANDLER_GUISCENARIO*/
	/******************************/
	/*	通信復帰				***/
	/******************************/
	SetCtrlStatus(ID_MAIN_STATE_IDLE);
	/*状態遷移前に現在状態保存*/
	setPreviousState(hState);

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_IDLE );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateOffLineEventOnLine_StateReading)__*/

/*[>__RD_HANDLER(doCmdMainStateOffLineEventOnLine_StateAutoReading)__*/
/******************************************
[>__RD_HANDLER_COMMENT__
自動読出中（ﾃﾞｰﾀﾄﾚｰｽ-読出中）の場合
<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_IDLE
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdMainStateOffLineEventOnLine_StateAutoReading( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateOffLineEventOnLine_StateAutoReading)__[]*/

/*[>HANDLER_GUISCENARIO*/
	/******************************/
	/*	通信復帰				***/
	/******************************/
	SetCtrlStatus(ID_MAIN_STATE_IDLE);
	/*状態遷移前に現在状態保存*/
	setPreviousState(hState);

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_IDLE );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateOffLineEventOnLine_StateAutoReading)__*/

/*[>__RD_HANDLER(doCmdMainStateOffLineEventOnLine_StateSamp)__*/
/******************************************
[>__RD_HANDLER_COMMENT__
ﾃﾞｰﾀﾄﾚｰｽ-ｻﾝﾌﾟﾘﾝｸﾞの場合
<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_SAMP
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdMainStateOffLineEventOnLine_StateSamp( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateOffLineEventOnLine_StateSamp)__[]*/

/*[>HANDLER_GUISCENARIO*/
	/******************************/
	/*	通信復帰				***/
	/******************************/
	SetCtrlStatus(ID_MAIN_STATE_SAMP);
	/*状態遷移前に現在状態保存*/
	setPreviousState(hState);

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_SAMP );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateOffLineEventOnLine_StateSamp)__*/

/*[>__RD_HANDLER(doCmdMainStateOffLineEventOnLine_StateTrigger)__*/
/******************************************
[>__RD_HANDLER_COMMENT__
ﾃﾞｰﾀﾄﾚｰｽ-ﾄﾘｶﾞ済みの場合
<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_TRIGGER
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdMainStateOffLineEventOnLine_StateTrigger( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateOffLineEventOnLine_StateTrigger)__[]*/

/*[>HANDLER_GUISCENARIO*/
	/******************************/
	/*	通信復帰				***/
	/******************************/
	SetCtrlStatus(ID_MAIN_STATE_TRIGGER);
	/*状態遷移前に現在状態保存*/
	setPreviousState(hState);

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_TRIGGER );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateOffLineEventOnLine_StateTrigger)__*/

/*[>__RD_HANDLER(doCmdMainStateOffLineEventOnLine_StateEnd)__*/
/******************************************
[>__RD_HANDLER_COMMENT__
ﾃﾞｰﾀﾄﾚｰｽ-終了の場合
<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_END
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdMainStateOffLineEventOnLine_StateEnd( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateOffLineEventOnLine_StateEnd)__[]*/

/*[>HANDLER_GUISCENARIO*/
	/******************************/
	/*	通信復帰				***/
	/******************************/
	SetCtrlStatus(ID_MAIN_STATE_END);
	/*状態遷移前に現在状態保存*/
	setPreviousState(hState);

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_END );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateOffLineEventOnLine_StateEnd)__*/

/*[>__RD_HANDLER(doCmdMainStateOffLineEventOnLine_StateComp)__*/
/******************************************
[>__RD_HANDLER_COMMENT__
ﾃﾞｰﾀﾄﾚｰｽ-完了の場合
<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_COMP
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdMainStateOffLineEventOnLine_StateComp( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateOffLineEventOnLine_StateComp)__[]*/

/*[>HANDLER_GUISCENARIO*/
	/******************************/
	/*	通信復帰				***/
	/******************************/
	SetCtrlStatus(ID_MAIN_STATE_COMP);
	/*状態遷移前に現在状態保存*/
	setPreviousState(hState);

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_COMP );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateOffLineEventOnLine_StateComp)__*/

/*[>__RD_HANDLER(doCmdMainStateOffLineEventOnLine_Default)__*/
/******************************************
[>__RD_HANDLER_COMMENT__
デフォルト処理
<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_OFFLINE
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdMainStateOffLineEventOnLine_Default( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateOffLineEventOnLine_Default)__[]*/

/*[>HANDLER_GUISCENARIO*/
	/******************************/
	/*	通信復帰				***/
	/******************************/
	SetCtrlStatus(ID_MAIN_STATE_OFFLINE);
	/*状態遷移前に現在状態保存*/
	setPreviousState(hState);

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_OFFLINE );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateOffLineEventOnLine_Default)__*/

/*[>__RD_HANDLER(doCmdMainStateReadingEventOffLine)__*/
/******************************************
[>__RD_HANDLER_COMMENT__

<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_OFFLINE
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdMainStateReadingEventOffLine( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateReadingEventOffLine)__[]*/

/*[>HANDLER_GUISCENARIO*/
	/******************************/
	/*	通信ｴﾗｰ					***/
	/******************************/
	SetCtrlStatus(ID_MAIN_STATE_OFFLINE);
	/*状態遷移前に現在状態保存*/
	setPreviousState(hState);

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_OFFLINE );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateReadingEventOffLine)__*/

/*[>__RD_HANDLER(doCmdMainStateAutoReadingEventOffLine)__*/
/******************************************
[>__RD_HANDLER_COMMENT__

<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_OFFLINE
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdMainStateAutoReadingEventOffLine( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateAutoReadingEventOffLine)__[]*/

/*[>HANDLER_GUISCENARIO*/
	/******************************/
	/*	通信ｴﾗｰ					***/
	/******************************/
	SetCtrlStatus(ID_MAIN_STATE_OFFLINE);
	/*状態遷移前に現在状態保存*/
	setPreviousState(hState);

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_OFFLINE );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateAutoReadingEventOffLine)__*/

/*[>__RD_HANDLER(doCmdMainStateSampEventOffLine)__*/
/******************************************
[>__RD_HANDLER_COMMENT__

<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_OFFLINE
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdMainStateSampEventOffLine( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateSampEventOffLine)__[]*/

/*[>HANDLER_GUISCENARIO*/
	/******************************/
	/*	通信ｴﾗｰ					***/
	/******************************/
	SetCtrlStatus(ID_MAIN_STATE_OFFLINE);
	/*状態遷移前に現在状態保存*/
	setPreviousState(hState);

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_OFFLINE );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateSampEventOffLine)__*/

/*[>__RD_HANDLER(doCmdMainStateTriggerEventOffLine)__*/
/******************************************
[>__RD_HANDLER_COMMENT__

<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_OFFLINE
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdMainStateTriggerEventOffLine( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateTriggerEventOffLine)__[]*/

/*[>HANDLER_GUISCENARIO*/
	/******************************/
	/*	通信ｴﾗｰ					***/
	/******************************/
	SetCtrlStatus(ID_MAIN_STATE_OFFLINE);
	/*状態遷移前に現在状態保存*/
	setPreviousState(hState);

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_OFFLINE );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateTriggerEventOffLine)__*/

/*[>__RD_HANDLER(doCmdMainStateEndEventOffLine)__*/
/******************************************
[>__RD_HANDLER_COMMENT__

<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_OFFLINE
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdMainStateEndEventOffLine( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateEndEventOffLine)__[]*/

/*[>HANDLER_GUISCENARIO*/
	/******************************/
	/*	通信ｴﾗｰ					***/
	/******************************/
	SetCtrlStatus(ID_MAIN_STATE_OFFLINE);
	/*状態遷移前に現在状態保存*/
	setPreviousState(hState);

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_OFFLINE );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateEndEventOffLine)__*/

/*[>__RD_HANDLER(doCmdMainStateCompEventOffLine)__*/
/******************************************
[>__RD_HANDLER_COMMENT__

<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_OFFLINE
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdMainStateCompEventOffLine( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateCompEventOffLine)__[]*/

/*[>HANDLER_GUISCENARIO*/
	/******************************/
	/*	通信ｴﾗｰ					***/
	/******************************/
	SetCtrlStatus(ID_MAIN_STATE_OFFLINE);
	/*状態遷移前に現在状態保存*/
	setPreviousState(hState);

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_OFFLINE );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateCompEventOffLine)__*/

/*[>__RD_HANDLER(doCmdMainStateIdleEventOffLine)__*/
/******************************************
[>__RD_HANDLER_COMMENT__

<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_OFFLINE
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdMainStateIdleEventOffLine( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdMainStateIdleEventOffLine)__[]*/

/*[>HANDLER_GUISCENARIO*/
	/******************************/
	/*	通信ｴﾗｰ					***/
	/******************************/
	SetCtrlStatus(ID_MAIN_STATE_OFFLINE);
	/*状態遷移前に現在状態保存*/
	setPreviousState(hState);

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_MAIN_STATE_OFFLINE );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdMainStateIdleEventOffLine)__*/


/**************************************************************************/
/***																	***/
/***	以降、状態遷移によるｺﾝﾄﾛｰﾙ制御用								***/
/***																	***/
/**************************************************************************/
void	SetCtrlStatus(WORD wStatus)
{
	switch (wStatus) {
	case ID_MAIN_STATE_OFFLINE:		/*ﾃﾞｰﾀﾄﾚｰｽ-ｵﾌﾗｲﾝ		*/
		SetStatusOffLine(wStatus);
		break;
	case ID_MAIN_STATE_IDLE:		/*ﾃﾞｰﾀﾄﾚｰｽ-ｱｲﾄﾞﾙ		*/
		SetStatusIdle(wStatus);
		break;
	case ID_MAIN_STATE_READING:		/*ﾃﾞｰﾀﾄﾚｰｽ-読出中		*/
		SetStatusReading(wStatus);
		break;
	case ID_MAIN_STATE_AUTOREADING:	/*ﾃﾞｰﾀﾄﾚｰｽ-自動読出中	*/
		SetStatusAutoReading(wStatus);
		break;
	case ID_MAIN_STATE_SAMP:		/*ﾃﾞｰﾀﾄﾚｰｽ-ｻﾝﾌﾟﾘﾝｸﾞ		*/
		SetStatusSampling(wStatus);
		break;
	case ID_MAIN_STATE_TRIGGER:		/*ﾃﾞｰﾀﾄﾚｰｽ-ﾄﾘｶﾞ済		*/
		SetStatusTrigger(wStatus);
		break;
	case ID_MAIN_STATE_END:			/*ﾃﾞｰﾀﾄﾚｰｽ-終了			*/
		SetStatusEnd(wStatus);
		break;
	case ID_MAIN_STATE_COMP:		/*ﾃﾞｰﾀﾄﾚｰｽ-完了			*/
		SetStatusComplete(wStatus);
		break;
	default:
		break;
	}
}
/*ﾃﾞｰﾀﾄﾚｰｽ-ｵﾌﾗｲﾝ		*/
static	void	SetStatusOffLine(WORD wStatus)
{
	/*各ﾎﾞﾀﾝ制御*/
	CtrlDataTraceBtn(CTRL_EXEC_BTN, FALSE);		/*実行ﾎﾞﾀﾝ押下可*/
	CtrlDataTraceBtn(CTRL_STOP_BTN, FALSE);		/*停止ﾎﾞﾀﾝ押下不可*/
	CtrlDataTraceBtn(CTRL_TRIGGER_BTN, FALSE);	/*ﾄﾘｶﾞﾎﾞﾀﾝ押下不可*/
	CtrlDataTraceBtn(CTRL_READ_BTN, FALSE);		/*読出ﾎﾞﾀﾝ押下不可*/
	/*ﾃﾞｰﾀﾄﾚｰｽｰｵﾌﾗｲﾝ*/
	CtrlDataTraceStatus(wStatus);
}
/*ﾃﾞｰﾀﾄﾚｰｽ-ｱｲﾄﾞﾙ		*/
static	void	SetStatusIdle(WORD wStatus)
{
	/*各ﾎﾞﾀﾝ制御*/
	CtrlDataTraceBtn(CTRL_EXEC_BTN, TRUE);		/*実行ﾎﾞﾀﾝ押下可*/
	CtrlDataTraceBtn(CTRL_STOP_BTN, FALSE);		/*停止ﾎﾞﾀﾝ押下不可*/
	CtrlDataTraceBtn(CTRL_TRIGGER_BTN, FALSE);	/*ﾄﾘｶﾞﾎﾞﾀﾝ押下不可*/
	CtrlDataTraceBtn(CTRL_READ_BTN, TRUE);		/*読出ﾎﾞﾀﾝ押下可*/
	/*ﾃﾞｰﾀﾄﾚｰｽｰｱｲﾄﾞﾙ*/
	CtrlDataTraceStatus(wStatus);
}
/*ﾃﾞｰﾀﾄﾚｰｽ-読出中		*/
static	void	SetStatusReading(WORD wStatus)
{
	/*各ﾎﾞﾀﾝ制御*/
	CtrlDataTraceBtn(CTRL_EXEC_BTN, FALSE);		/*実行ﾎﾞﾀﾝ押下不可*/
	CtrlDataTraceBtn(CTRL_STOP_BTN, FALSE);		/*停止ﾎﾞﾀﾝ押下不可*/
	CtrlDataTraceBtn(CTRL_TRIGGER_BTN, FALSE);	/*ﾄﾘｶﾞﾎﾞﾀﾝ押下不可*/
	CtrlDataTraceBtn(CTRL_READ_BTN, FALSE);		/*読出ﾎﾞﾀﾝ押下不可*/
	/*ﾃﾞｰﾀﾄﾚｰｽｰ読出中*/
	CtrlDataTraceStatus(wStatus);
}
/*ﾃﾞｰﾀﾄﾚｰｽ-自動読出中	*/
static	void	SetStatusAutoReading(WORD wStatus)
{
	/*各ﾎﾞﾀﾝ制御*/
	CtrlDataTraceBtn(CTRL_EXEC_BTN, FALSE);		/*実行ﾎﾞﾀﾝ押下不可*/
	CtrlDataTraceBtn(CTRL_STOP_BTN, FALSE);		/*停止ﾎﾞﾀﾝ押下不可*/
	CtrlDataTraceBtn(CTRL_TRIGGER_BTN, FALSE);	/*ﾄﾘｶﾞﾎﾞﾀﾝ押下不可*/
	CtrlDataTraceBtn(CTRL_READ_BTN, FALSE);		/*読出ﾎﾞﾀﾝ押下不可*/
	/*ﾃﾞｰﾀﾄﾚｰｽｰ読出中*/
	CtrlDataTraceStatus(wStatus);
}
/*ﾃﾞｰﾀﾄﾚｰｽ-ｻﾝﾌﾟﾘﾝｸﾞ		*/
static	void	SetStatusSampling(WORD wStatus)
{
	/*各ﾎﾞﾀﾝ制御*/
	CtrlDataTraceBtn(CTRL_EXEC_BTN, FALSE);		/*実行ﾎﾞﾀﾝ押下不可*/
	CtrlDataTraceBtn(CTRL_STOP_BTN, TRUE);		/*停止ﾎﾞﾀﾝ押下可*/
	CtrlDataTraceBtn(CTRL_TRIGGER_BTN, TRUE);	/*ﾄﾘｶﾞﾎﾞﾀﾝ押下可*/
	CtrlDataTraceBtn(CTRL_READ_BTN, FALSE);		/*読出ﾎﾞﾀﾝ押下不可*/
	/*ﾃﾞｰﾀﾄﾚｰｽｰｻﾝﾌﾟﾘﾝｸﾞ*/
	CtrlDataTraceStatus(wStatus);
}
/*ﾃﾞｰﾀﾄﾚｰｽ-ﾄﾘｶﾞ済		*/
static	void	SetStatusTrigger(WORD wStatus)
{
	/*各ﾎﾞﾀﾝ制御*/
	CtrlDataTraceBtn(CTRL_EXEC_BTN, FALSE);		/*実行ﾎﾞﾀﾝ押下不可*/
	CtrlDataTraceBtn(CTRL_STOP_BTN, TRUE);		/*停止ﾎﾞﾀﾝ押下可*/
	CtrlDataTraceBtn(CTRL_TRIGGER_BTN, FALSE);	/*ﾄﾘｶﾞﾎﾞﾀﾝ押下不可*/
	CtrlDataTraceBtn(CTRL_READ_BTN, FALSE);		/*読出ﾎﾞﾀﾝ押下不可*/
	/*ﾃﾞｰﾀﾄﾚｰｽｰﾄﾘｶﾞ済*/
	CtrlDataTraceStatus(wStatus);
}
/*ﾃﾞｰﾀﾄﾚｰｽ-終了			*/
static	void	SetStatusEnd(WORD wStatus)
{
	/*各ﾎﾞﾀﾝ制御*/
	CtrlDataTraceBtn(CTRL_EXEC_BTN, TRUE);		/*実行ﾎﾞﾀﾝ押下可*/
	CtrlDataTraceBtn(CTRL_STOP_BTN, FALSE);		/*停止ﾎﾞﾀﾝ押下不可*/
	CtrlDataTraceBtn(CTRL_TRIGGER_BTN, FALSE);	/*ﾄﾘｶﾞﾎﾞﾀﾝ押下不可*/
	CtrlDataTraceBtn(CTRL_READ_BTN, TRUE);		/*読出ﾎﾞﾀﾝ押下可*/
	/*ﾃﾞｰﾀﾄﾚｰｽｰ終了*/
	CtrlDataTraceStatus(wStatus);
}
/*ﾃﾞｰﾀﾄﾚｰｽ-完了			*/
static	void	SetStatusComplete(WORD wStatus)
{
	/*各ﾎﾞﾀﾝ制御*/
	CtrlDataTraceBtn(CTRL_EXEC_BTN, TRUE);		/*実行ﾎﾞﾀﾝ押下可*/
	CtrlDataTraceBtn(CTRL_STOP_BTN, FALSE);		/*停止ﾎﾞﾀﾝ押下不可*/
	CtrlDataTraceBtn(CTRL_TRIGGER_BTN, FALSE);	/*ﾄﾘｶﾞﾎﾞﾀﾝ押下不可*/
	CtrlDataTraceBtn(CTRL_READ_BTN, TRUE);		/*読出ﾎﾞﾀﾝ押下可*/
	/*ﾃﾞｰﾀﾄﾚｰｽｰ完了*/
	CtrlDataTraceStatus(wStatus);
}
/*ﾎﾞﾀﾝ制御		*/
static	void	CtrlDataTraceBtn(WORD wCtrlIdx, BOOL bState)
{
	unsigned long		ulColor = 0;
	if (NULL != getCtrlBtn(wCtrlIdx)) {
		/*ﾎﾞﾀﾝ状態設定		*/
		GButton_SetEnableStatus(getCtrlBtn(wCtrlIdx), bState);
		/*ﾎﾞﾀﾝ文字色設定	*/
		if (TRUE == bState) {
			ulColor = 0;		/*黒		*/
		}
		else {
			ulColor = 8;		/*濃いｸﾞﾚｰ	*/
		}
		GActButtonSetStringColor(getCtrlBtn(wCtrlIdx), ulColor);
	}
}
/*ｽﾃｰﾀｽ表示制御	*/
static	void	CtrlDataTraceStatus(WORD wStatus)
{
	if (NULL != getCtrlStatic()) {
		GStaticText_SetStringID(getCtrlStatic(), getStatusStrID(wStatus));
	}
}
/*ｽﾃｰﾀｽ表示文字列制御	*/
static	WORD	getStatusStrID(WORD wStatus)
{
	if (wStatus < ID_DTCTRL_ST_MAIN_END) {
		return(gwDataTraceStrID[wStatus][1]);
	}
	else {
		return(gwDataTraceStrID[0][1]);
	}
}

/*ｺﾝﾌｨｸﾞﾚｰｼｮﾝ設定、ﾄﾚｰｽﾃﾞｰﾀ読出によるｺﾝﾄﾛｰﾙ制御(各ﾎﾞﾀﾝ)*/
void	SetConfigReadCtrl(BOOL bState)
{
	WORD			i;
	unsigned long	ulColor = 0;	/*文字色：初期値 = 黒	*/

	if (FALSE == bState) {
		ulColor = 8;				/*文字色：濃いｸﾞﾚｰ		*/
	}
	if (GPanel00000_ScrNo == getSaveScreenNo()) {
		/*接点ｱﾄﾞﾚｽﾃﾞｰﾀﾄﾚｰｽ画面制御*/
		for (i = 0; i < CONFIGREAD_CTRL_MAX; i++) {
			if (NULL != getConfigReadCtrl(i)) {
				if (CONFIGREAD_CTRL_CVAL == i) {
					/*ﾃｷｽﾄ状態設定		*/
					GTextBox_SetEnableStatus(getConfigReadCtrl(i), bState);
					GActTextSetStringColor(getConfigReadCtrl(i), ulColor);
				}
				else {
					/*ﾎﾞﾀﾝ状態設定		*/
					GButton_SetEnableStatus(getConfigReadCtrl(i), bState);
					GActButtonSetStringColor(getConfigReadCtrl(i), ulColor);
				}
			}
		}
	}
	else {
		/*ﾁｬﾈﾙｱﾄﾞﾚｽﾃﾞｰﾀﾄﾚｰｽ画面制御*/
		for (i = 0; i < CONFIGREAD_CHLCTRL_MAX; i++) {
			if (NULL != getConfigReadChlCtrl(i)) {
				if (CONFIGREAD_CHLCTRL_CVAL == i) {
					/*ﾃｷｽﾄ状態設定		*/
					GTextBox_SetEnableStatus(getConfigReadChlCtrl(i), bState);
					GActTextSetStringColor(getConfigReadChlCtrl(i), ulColor);
				}
				else {
					/*ﾎﾞﾀﾝ状態設定		*/
					GButton_SetEnableStatus(getConfigReadChlCtrl(i), bState);
					GActButtonSetStringColor(getConfigReadChlCtrl(i), ulColor);
				}
			}
		}
	}
}

/*ｺﾝﾌｨｸﾞﾚｰｼｮﾝ設定、ﾄﾚｰｽﾃﾞｰﾀ読出によるｺﾝﾄﾛｰﾙ表示・非表示制御(ｻﾝﾌﾟﾘﾝｸﾞ時間、単位)*/
void	SetSampVisCtrl(BOOL bState)
{
	WORD		i;
	BOOL		bSetStatus = bState;

	for (i = 0; i < SAMP_IDX_MAX; i++) {
		bSetStatus = bState;
		if (NULL != getSampInfoCtrl(i)) {
			switch (i) {
			case SAMP_IDX_UNIT:								/*ｻﾝﾌﾟﾘﾝｸﾞ単位*/
				GStaticText_SetVisibleStatus(getSampInfoCtrl(i), bSetStatus);
				break;
			default:										/*ｻﾝﾌﾟﾘﾝｸﾞ時間*/
				GControl_SetVisibleStatus(getSampInfoCtrl(i), bSetStatus);
				break;
			}
		}
	}
}

/*ｺﾝﾌｨｸﾞﾚｰｼｮﾝ設定、ﾄﾚｰｽﾃﾞｰﾀ読出によるｺﾝﾄﾛｰﾙ表示・非表示制御(ｶｰｿﾙ位置値、ｻﾝﾌﾟﾘﾝｸﾞ時間、単位)*/
void	SetConfigReadVisCtrl(BOOL bState)
{
	WORD		i;
	BOOL		bSetStatus = bState;

	if (GPanel00000_ScrNo == getSaveScreenNo()) {
		/*接点ｱﾄﾞﾚｽﾃﾞｰﾀﾄﾚｰｽ画面制御*/
		for (i = 0; i < getBitGraphCount(); i++) {
			bSetStatus = bState;
			if ((TRUE == bSetStatus) && (i >= getBitAddrCount())) {
				bSetStatus = FALSE;
			}
			if (NULL != getBitAddrInfoCtrl(i, CTRL_IDX_VALUE)) {
				/*表示・非表示設定	*/
				GStaticText_SetVisibleStatus(getBitAddrInfoCtrl(i, CTRL_IDX_VALUE), bSetStatus);
			}
		}
	}
	else {
		/*ﾁｬﾈﾙｱﾄﾞﾚｽﾃﾞｰﾀﾄﾚｰｽ画面制御*/
		for (i = 0; i < getChannelGraphCount(); i++) {
			bSetStatus = bState;
			if ((TRUE == bSetStatus) && (i >= getChannelAddrCount())) {
				bSetStatus = FALSE;
			}
			/*ｶｰｿﾙ位置値*/
			if (NULL != getChannelAddrInfoCtrl(i, CTRL_IDX_VALUE)) {
				/*表示・非表示設定	*/
				GStaticText_SetVisibleStatus(getChannelAddrInfoCtrl(i, CTRL_IDX_VALUE), bSetStatus);
			}
			/*ｸﾞﾗﾌ表示色ｺﾝﾄﾛｰﾙ(画面下部ｶｰｿﾙ位置値表示用)*/
			if (NULL != getChannelAddrInfoCtrl(i, CTRL_IDX_COLOR_2)) {
				/*表示・非表示設定	*/
				GSRect_SetEnableStatus(getChannelAddrInfoCtrl(i, CTRL_IDX_COLOR_2), bSetStatus);
				GSRect_SetVisibleStatus(getChannelAddrInfoCtrl(i, CTRL_IDX_COLOR_2), bSetStatus);
			}
		}
	}
	/*ｻﾝﾌﾟﾘﾝｸﾞ時間、単位表示制御*/
	SetSampVisCtrl(bState);
}

/*ｺﾝﾌｨｸﾞﾚｰｼｮﾝ設定、ﾄﾚｰｽﾃﾞｰﾀ読出によるｺﾝﾄﾛｰﾙ表示・非表示制御(ｱﾄﾞﾚｽ情報)*/
void	SetConfigReadItemVisCtrl(BOOL bState)
{
	WORD		i = 0;
	BOOL		bSetStatus = bState;

	if (GPanel00000_ScrNo == getSaveScreenNo()) {			/*接点ﾃﾞｰﾀﾄﾚｰｽ画面*/
		/*接点ｱﾄﾞﾚｽﾃﾞｰﾀﾄﾚｰｽ画面制御*/
		for (i = 0; i < getBitGraphCount(); i++) {
			bSetStatus = bState;
			if ((TRUE == bSetStatus) && (i >= getBitAddrCount())) {
				bSetStatus = FALSE;
			}
			/*変数種別*/
			if (NULL != getBitAddrInfoCtrl(i, CTRL_IDX_KIND)) {
				GButton_SetEnableStatus(getBitAddrInfoCtrl(i, CTRL_IDX_KIND), bSetStatus);
				GControl_SetVisibleStatus(getBitAddrInfoCtrl(i, CTRL_IDX_KIND), bSetStatus);
			}
			/*ｱﾄﾞﾚｽ*/
			if (NULL != getBitAddrInfoCtrl(i, CTRL_IDX_ADDR)) {
				GButton_SetEnableStatus(getBitAddrInfoCtrl(i, CTRL_IDX_ADDR), bSetStatus);
				GControl_SetVisibleStatus(getBitAddrInfoCtrl(i, CTRL_IDX_ADDR), bSetStatus);
			}
		}
	}
	else {
		/*ﾁｬﾈﾙｱﾄﾞﾚｽﾃﾞｰﾀﾄﾚｰｽ画面制御*/
		for (i = 0; i < getChannelGraphCount(); i++) {
			bSetStatus = bState;
			if ((TRUE == bSetStatus) && (i >= getChannelAddrCount())) {
				bSetStatus = FALSE;
			}
			/*変数種別*/
			if (NULL != getChannelAddrInfoCtrl(i, CTRL_IDX_KIND)) {
				GButton_SetEnableStatus(getChannelAddrInfoCtrl(i, CTRL_IDX_KIND), bSetStatus);
				GControl_SetVisibleStatus(getChannelAddrInfoCtrl(i, CTRL_IDX_KIND), bSetStatus);
			}
			/*ｱﾄﾞﾚｽ*/
			if (NULL != getChannelAddrInfoCtrl(i, CTRL_IDX_ADDR)) {
				GButton_SetEnableStatus(getChannelAddrInfoCtrl(i, CTRL_IDX_ADDR), bSetStatus);
				GControl_SetVisibleStatus(getChannelAddrInfoCtrl(i, CTRL_IDX_ADDR), bSetStatus);
			}
			/*ｸﾞﾗﾌ表示色(画面左ｱﾄﾞﾚｽ情報表示用)*/
			if (NULL != getChannelAddrInfoCtrl(i, CTRL_IDX_COLOR_1)) {
				/*表示・非表示設定	*/
				GSRect_SetEnableStatus(getChannelAddrInfoCtrl(i, CTRL_IDX_COLOR_1), bSetStatus);
				GSRect_SetVisibleStatus(getChannelAddrInfoCtrl(i, CTRL_IDX_COLOR_1), bSetStatus);
			}
		}
	}
}

