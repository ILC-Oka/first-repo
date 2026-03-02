#ifndef __PROTOCOLMAIN_H__
#define __PROTOCOLMAIN_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "rdstate.h"
#include "rdevent.h"

#include "Protocol.h"
#include "Protocol_def.h"

/*[>__RD_PARENTS_HEADER__*/
/*<]__RD_PARENTS_HEADER__*/

/*[>__RD_COMMAND_ID__*/
/* コマンド */
enum{
	/*[>__RD_COMMAND_ID_MAP__*/
	_ID_PROTOCOL_EVENT_INIT = ID_PROTOCOL_CMD_END,	/* FINS初期化実行 */
	_ID_PROTOCOL_EVENT_SEND,	/* FINSコマンド発行 */
	_ID_PROTOCOL_EVENT_RECV,	/* FINSコマンド応答受信 */
	_ID_PROTOCOL_EVENT_TERM,	/* FINS終了 */
	ID_PROTOCOL_CMD_PROTOCOL_END	/* 終端 */
	/*<]__RD_COMMAND_ID_MAP__*/
};
/*<]__RD_COMMAND_ID__*/

/*[>__RD_HANDLER_DECLARE__*/
/* 大状態固有ハンドラ定義 */
/*[>__RD_HANDLER_DECLARE_MAP__*/
RDST_HDLR_RET doCmdProtocolStateIdleEventCmdInit( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdProtocolStateSendEventCmdSend( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET getProtocolResult( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET _divFuncProtocolProtocol_ST003_EV003( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdProtocolStateRecvEventCmdRecv_01( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdProtocolStateRecvEventCmdRecv_02( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdProtocolStateRecvEventCmdRecv( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
RDST_HDLR_RET doCmdProtocolStateIdleEventCmdTerm( HRDSTATE hState, RDST_EVENT_ID event, RDST_LPARAM lpLParam, RDST_UPARAM upUParam );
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

#endif /* __PROTOCOLMAIN_H__ */
