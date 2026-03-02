#include "..\PLCDATATRACE.h"
#include "..\PLCDATATRACE_def.h"
#include "ProtocolMain_def.h"
#include "ProtocolMain.h"
#include "ProtocolMain.prc"

#include "..\..\GPLC_DATATRACE_SVGA_GUIStateScreen.h"
#include "..\..\GScript.h"

#include "..\..\GControlID.h"
#include "..\..\GDBObject.h"


enum{
	RESULT_ID_OK = 0,
	RESULT_ID_NG,
};

/*[>__RD_DIV_HANDLER(_divFuncProtocolProtocol_ST003_EV003)__*/
/* FINSコマンド応答受信 */
RDST_HDLR_RET _divFuncProtocolProtocol_ST003_EV003( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
	RDST_HDLR_RET asRet = 0;

	switch(getProtocolResult(hState, event, lpLParam, upUParam)) {
		case RESULT_ID_OK:
			asRet = doCmdProtocolStateRecvEventCmdRecv_01( hState, event, lpLParam, upUParam );
			_RDST_SET_DIV_INFO(1);
			break;
		case RESULT_ID_NG:
			asRet = doCmdProtocolStateRecvEventCmdRecv_02( hState, event, lpLParam, upUParam );
			_RDST_SET_DIV_INFO(2);
			break;
		default:
			asRet = doCmdProtocolStateRecvEventCmdRecv( hState, event, lpLParam, upUParam );
			_RDST_SET_DIV_INFO(3);
	}

	return asRet;
}
/*<]__RD_DIV_HANDLER(_divFuncProtocolProtocol_ST003_EV003)__*/


/*[>__RD_DIV_FUNC(getProtocolResult)__*/
RDST_HDLR_RET getProtocolResult( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(getProtocolResult)__[]*/

	return 0;
}
/*<]__RD_DIV_FUNC(getProtocolResult)__*/

/*[>__RD_HANDLER(doCmdProtocolStateIdleEventCmdInit)__*/
/******************************************
[>__RD_HANDLER_COMMENT__
FINS初期化
<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_PROTOCOL_STATE_SEND
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdProtocolStateIdleEventCmdInit( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdProtocolStateIdleEventCmdInit)__[]*/

/*[>HANDLER_GUISCENARIO*/

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_PROTOCOL_STATE_SEND );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdProtocolStateIdleEventCmdInit)__*/

/*[>__RD_HANDLER(doCmdProtocolStateSendEventCmdSend)__*/
/******************************************
[>__RD_HANDLER_COMMENT__
FINSコマンド発行
<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_PROTOCOL_STATE_RECV
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdProtocolStateSendEventCmdSend( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdProtocolStateSendEventCmdSend)__[]*/

/*[>HANDLER_GUISCENARIO*/

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_PROTOCOL_STATE_RECV );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdProtocolStateSendEventCmdSend)__*/

/*[>__RD_HANDLER(doCmdProtocolStateRecvEventCmdRecv_01)__*/
/******************************************
[>__RD_HANDLER_COMMENT__
受信結果OK
<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_PROTOCOL_STATE_SEND
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdProtocolStateRecvEventCmdRecv_01( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdProtocolStateRecvEventCmdRecv_01)__[]*/

/*[>HANDLER_GUISCENARIO*/

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_PROTOCOL_STATE_SEND );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdProtocolStateRecvEventCmdRecv_01)__*/

/*[>__RD_HANDLER(doCmdProtocolStateRecvEventCmdRecv_02)__*/
/******************************************
[>__RD_HANDLER_COMMENT__
受信結果NG
<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_PROTOCOL_STATE_SEND
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdProtocolStateRecvEventCmdRecv_02( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdProtocolStateRecvEventCmdRecv_02)__[]*/

/*[>HANDLER_GUISCENARIO*/

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_PROTOCOL_STATE_SEND );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdProtocolStateRecvEventCmdRecv_02)__*/

/*[>__RD_HANDLER(doCmdProtocolStateRecvEventCmdRecv)__*/
/******************************************
[>__RD_HANDLER_COMMENT__
デフォルト処理
<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_PROTOCOL_STATE_SEND
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdProtocolStateRecvEventCmdRecv( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdProtocolStateRecvEventCmdRecv)__[]*/

/*[>HANDLER_GUISCENARIO*/

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_PROTOCOL_STATE_SEND );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdProtocolStateRecvEventCmdRecv)__*/

/*[>__RD_HANDLER(doCmdProtocolStateIdleEventCmdTerm)__*/
/******************************************
[>__RD_HANDLER_COMMENT__
FINS終了
<]__RD_HANDLER_COMMENT__

@param	(i) event:  イベント
		(i) lpLParam: 付加情報
		(i) upUParam: 付加情報

@return 状態遷移先
[>__RD_TRANSITION_STATE__
	→RDST_ID_SUPERSTATE_KEEP, ID_PROTOCOL_STATE_IDLE
<]__RD_TRANSITION_STATE__

******************************************/
RDST_HDLR_RET doCmdProtocolStateIdleEventCmdTerm( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam )
{
/*[]__RD_NONIMPLEMENTFUNC(doCmdProtocolStateIdleEventCmdTerm)__[]*/

/*[>HANDLER_GUISCENARIO*/

/*<]HANDLER_GUISCENARIO*/

/*[>__RD_TRANSITION_ACTION__*/
	return RDST_MAKE_ST_HDLR_RET( RDST_ID_SUPERSTATE_KEEP, ID_PROTOCOL_STATE_IDLE );
/*<]__RD_TRANSITION_ACTION__*/
}
/*<]__RD_HANDLER(doCmdProtocolStateIdleEventCmdTerm)__*/


