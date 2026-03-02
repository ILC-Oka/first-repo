#ifndef __DATATRACECTRLMAIN_H__
#define __DATATRACECTRLMAIN_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "rdstate.h"
#include "rdevent.h"

#include "DTCtrl.h"
#include "DTCtrl_def.h"

/*[>__RD_PARENTS_HEADER__*/
/*<]__RD_PARENTS_HEADER__*/

/*[>__RD_COMMAND_ID__*/
/* コマンド */
enum{
	/*[>__RD_COMMAND_ID_MAP__*/
	_ID_MAIN_EVENT_BTN_SET = ID_DTCTRL_CMD_END,	/* ｺﾝﾌｨｸﾞﾚｰｼｮﾝ設定完了(OKボタン押下) */
	_ID_MAIN_EVENT_BTN_EXEC,	/* ｻﾝﾌﾟﾘﾝｸﾞ実行 */
	_ID_MAIN_EVENT_BTN_STOP,	/* 停止ﾎﾞﾀﾝ押下 */
	_ID_MAIN_EVENT_BTN_TRIGGER,	/* ﾄﾘｶﾞﾎﾞﾀﾝ押下 */
	_ID_MAIN_EVENT_BTN_READ,	/* 読出ﾎﾞﾀﾝ押下 */
	_ID_MAIN_EVENT_OFFLINE,	/* ｵﾌﾗｲﾝになった場合、ﾎｽﾄ未接続の場合の通知 */
	_ID_MAIN_EVENT_ONLINE,	/* ｵﾝﾗｲﾝになった場合の通知 */
	_ID_MAIN_EVENT_TRACEEND,	/* ｻﾝﾌﾟﾘﾝｸﾞが完了してﾄﾚｰｽ完了になった状態 */
	_ID_MAIN_EVENT_READEND,	/* 読出完了 */
	ID_DTCTRL_CMD_MAIN_END	/* 終端 */
	/*<]__RD_COMMAND_ID_MAP__*/
};
/*<]__RD_COMMAND_ID__*/

/*[>__RD_HANDLER_DECLARE__*/
/* 大状態固有ハンドラ定義 */
/*[>__RD_HANDLER_DECLARE_MAP__*/
RDST_HDLR_RET doCmdMainStateOffLineEventBtnSet( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdMainStateIdleEventBtnExec( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdMainStateEndEventBtnExec( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdMainStateCompEventBtnExec( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdMainStateSampEventBtnStop( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdMainStateTriggerEventBtnStop( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdMainStateSampEventBtnTrigger( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdMainStateIdleEventBtnRead( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdMainStateEndEventBtnRead( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdMainStateCompEventBtnRead( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET getPreviousState( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
void setPreviousState(HRDSTATE hState);
RDST_HDLR_RET _divFuncDTCtrlMain_ST003_EV009( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdMainStateReadingEventReadEnd_StateIdle( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdMainStateReadingEventReadEnd_StateEnd( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdMainStateReadingEventReadEnd_StateComp( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdMainStateReadingEventReadEnd_Default( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdMainStateAutoReadingEventReadEnd( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdMainStateTriggerEventTraceEnd( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET _divFuncDTCtrlMain_ST001_EV007( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdMainStateOffLineEventOnLine_StateIdle( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdMainStateOffLineEventOnLine_StateReading( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdMainStateOffLineEventOnLine_StateAutoReading( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdMainStateOffLineEventOnLine_StateSamp( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdMainStateOffLineEventOnLine_StateTrigger( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdMainStateOffLineEventOnLine_StateEnd( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdMainStateOffLineEventOnLine_StateComp( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdMainStateOffLineEventOnLine_Default( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdMainStateReadingEventOffLine( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdMainStateAutoReadingEventOffLine( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdMainStateSampEventOffLine( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdMainStateTriggerEventOffLine( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdMainStateEndEventOffLine( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdMainStateCompEventOffLine( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdMainStateIdleEventOffLine( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdMainStateIdleEventBtnSet( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdMainStateEndEventBtnSet( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdMainStateCompEventBtnSet( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
/*<]__RD_HANDLER_DECLARE_MAP__*/
/*<]__RD_HANDLER_DECLARE__*/

/*[>__RD_ENTRYFUNC_DECLARE__*/
/* 状態Entry関数定義 */
/*[>__RD_ENTRYFUNC_DECLARE_MAP__*/
/*<]__RD_ENTRYFUNC_DECLARE_MAP__*/
/*<]__RD_ENTRYFUNC_DECLARE__*/

/*[>__RD_EXITFUNC_DECLARE__*/
/* 状態Exit関数定義 */
/*[>__RD_EXITFUNC_DECLARE_MAP__*/
/*<]__RD_EXITFUNC_DECLARE_MAP__*/
/*<]__RD_EXITFUNC_DECLARE__*/


#ifdef __cplusplus
};
#endif

#endif /* __DATATRACECTRLMAIN_H__ */
