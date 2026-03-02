#include "..\PLCDATATRACE.h"
#ifndef __PROTOCOL_H__
#define __PROTOCOL_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "rdstate.h"
#include "rdevent.h"

/*[>__GUISTATE_SET_HANDLE_DECLARE__*/
void SetProtocolStateHandle( HRDSTATE hState );
/*<]__GUISTATE_SET_HANDLE_DECLARE__*/

/*[>__RD_MODE_ID__*/
/*モード*/
/*[>__RD_MODE_ID_MAP__*/
#define ID_PROTOCOL	2 /*FINSコマンド送受信*/
/*<]__RD_MODE_ID_MAP__*/
/*<]__RD_MODE_ID__*/


/*[>__RD_SUPERSTATE_ID__*/
/*大状態*/
enum{
	/*[>__RD_SUPERSTATE_ID_MAP__*/
	ID_PROTOCOL_MAIN = 1,	/**/
	ID_PROTOCOL_ST_LRG_END	/*終端*/
	/*<]__RD_SUPERSTATE_ID_MAP__*/
};
/*<]__RD_SUPERSTATE_ID__*/


/*[>__RD_ALL_STATE_ID__*/

/*[>__RD_STATE_ID(ID_PROTOCOL_MAIN)__*/
/*  */
enum{
	/*[>__RD_STATE_ID_MAP(ID_PROTOCOL_MAIN)__*/
	ID_PROTOCOL_STATE_IDLE = 1,	/* アイドル */
	ID_PROTOCOL_STATE_SEND,	/* コマンド送信待ち */
	ID_PROTOCOL_STATE_RECV,	/* コマンド受信待ち */
	ID_PROTOCOL_ST_PROTOCOL_END	/* 終端 */
	/*<]__RD_STATE_ID_MAP(ID_PROTOCOL_MAIN)__*/
};
/*<]__RD_STATE_ID(ID_PROTOCOL_MAIN)__*/


/*<]__RD_ALL_STATE_ID__*/


/*[>__RD_COMMON_COMMAND_ID__*/
/* モード共通コマンド */
enum{
	/*[>__RD_COMMON_COMMAND_ID_MAP__*/
	ID_PROTOCOL_CMD_END = ID_PLCDATATRACE_CMD_END,	/* 終端 */
	/*<]__RD_COMMON_COMMAND_ID_MAP__*/
};
/*<]__RD_COMMON_COMMAND_ID__*/


/*[>__RD_STATE_MACHINE_INIT_DECLARE__*/
RDST_RESULT ProtocolStMachineInit( HRDSTATE hState );
/*<]__RD_STATE_MACHINE_INIT_DECLARE__*/


/*[>__RD_MODE_MAIN_DECLARE__*/
void ProtocolMain( void );
/*<]__RD_MODE_MAIN_DECLARE__*/


/*[>__RD_COMMON_HANDLER_DECLARE__*/
/* 共通ハンドラ定義 */
/*[>__RD_COMMON_HANDLER_DECLARE_MAP__*/
RDST_HDLR_RET CmdProtocolError( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET CmdProtocolIgnore( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET CmdProtocolPending( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
/*<]__RD_COMMON_HANDLER_DECLARE_MAP__*/
/*<]__RD_COMMON_HANDLER_DECLARE__*/


/*[>__RD_GET_HANDLE_DECLARE__*/
HRDSTATE GetProtocolHandle( void );
/*<]__RD_GET_HANDLE_DECLARE__*/


/*[>__RD_GET_EVENT_HANDLE_DECLARE__*/
HRDEVENT GetProtocolEventHandle( void );
/*<]__RD_GET_EVENT_HANDLE_DECLARE__*/


#ifdef __cplusplus
};
#endif

#endif /* __PROTOCOL_H__ */
