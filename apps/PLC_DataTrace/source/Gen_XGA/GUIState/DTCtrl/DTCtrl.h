#include "..\PLCDATATRACE.h"
#ifndef __DTCTRL_H__
#define __DTCTRL_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "rdstate.h"
#include "rdevent.h"

/*[>__GUISTATE_SET_HANDLE_DECLARE__*/
void SetDTCtrlStateHandle( HRDSTATE hState );
/*<]__GUISTATE_SET_HANDLE_DECLARE__*/

/*[>__RD_MODE_ID__*/
/*モード*/
/*[>__RD_MODE_ID_MAP__*/
#define ID_DTCTRL	1 /**/
/*<]__RD_MODE_ID_MAP__*/
/*<]__RD_MODE_ID__*/


/*[>__RD_SUPERSTATE_ID__*/
/*大状態*/
enum{
	/*[>__RD_SUPERSTATE_ID_MAP__*/
	ID_DATATRACE_CTRL_MAIN = 1,	/**/
	ID_DTCTRL_ST_LRG_END	/*終端*/
	/*<]__RD_SUPERSTATE_ID_MAP__*/
};
/*<]__RD_SUPERSTATE_ID__*/


/*[>__RD_ALL_STATE_ID__*/

/*[>__RD_STATE_ID(ID_DATATRACE_CTRL_MAIN)__*/
/*  */
enum{
	/*[>__RD_STATE_ID_MAP(ID_DATATRACE_CTRL_MAIN)__*/
	ID_MAIN_STATE_OFFLINE = 1,	/* ﾃﾞｰﾀﾄﾚｰｽ-ｵﾌﾗｲﾝ */
	ID_MAIN_STATE_IDLE,	/* ﾃﾞｰﾀﾄﾚｰｽ-ｱｲﾄﾞﾙ */
	ID_MAIN_STATE_READING,	/* ﾃﾞｰﾀﾄﾚｰｽ-読出中 */
	ID_MAIN_STATE_AUTOREADING,	/* ﾃﾞｰﾀﾄﾚｰｽ-自動読出中 */
	ID_MAIN_STATE_SAMP,	/* ﾃﾞｰﾀﾄﾚｰｽ-ｻﾝﾌﾟﾘﾝｸﾞ */
	ID_MAIN_STATE_TRIGGER,	/* ﾃﾞｰﾀﾄﾚｰｽ-ﾄﾘｶﾞ済 */
	ID_MAIN_STATE_END,	/* ﾃﾞｰﾀﾄﾚｰｽ-終了 */
	ID_MAIN_STATE_COMP,	/* ﾃﾞｰﾀﾄﾚｰｽ-完了 */
	ID_DTCTRL_ST_MAIN_END	/* 終端 */
	/*<]__RD_STATE_ID_MAP(ID_DATATRACE_CTRL_MAIN)__*/
};
/*<]__RD_STATE_ID(ID_DATATRACE_CTRL_MAIN)__*/


/*<]__RD_ALL_STATE_ID__*/


/*[>__RD_COMMON_COMMAND_ID__*/
/* モード共通コマンド */
enum{
	/*[>__RD_COMMON_COMMAND_ID_MAP__*/
	ID_DTCTRL_CMD_END = ID_PLCDATATRACE_CMD_END,	/* 終端 */
	/*<]__RD_COMMON_COMMAND_ID_MAP__*/
};
/*<]__RD_COMMON_COMMAND_ID__*/


/*[>__RD_STATE_MACHINE_INIT_DECLARE__*/
RDST_RESULT DTCtrlStMachineInit( HRDSTATE hState );
/*<]__RD_STATE_MACHINE_INIT_DECLARE__*/


/*[>__RD_MODE_MAIN_DECLARE__*/
void DTCtrlMain( void );
/*<]__RD_MODE_MAIN_DECLARE__*/


/*[>__RD_COMMON_HANDLER_DECLARE__*/
/* 共通ハンドラ定義 */
/*[>__RD_COMMON_HANDLER_DECLARE_MAP__*/
RDST_HDLR_RET CmdDataTraceCtrError( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET CmdDataTraceCtrIgnore( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET CmdDataTraceCtrPending( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
/*<]__RD_COMMON_HANDLER_DECLARE_MAP__*/
/*<]__RD_COMMON_HANDLER_DECLARE__*/


/*[>__RD_GET_HANDLE_DECLARE__*/
HRDSTATE GetDTCtrlHandle( void );
/*<]__RD_GET_HANDLE_DECLARE__*/


/*[>__RD_GET_EVENT_HANDLE_DECLARE__*/
HRDEVENT GetDTCtrlEventHandle( void );
/*<]__RD_GET_EVENT_HANDLE_DECLARE__*/


#ifdef __cplusplus
};
#endif

#endif /* __DTCTRL_H__ */
