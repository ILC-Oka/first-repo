#ifndef __PROTOCOLMAIN_PRC__
#define __PROTOCOLMAIN_PRC__

/*[>__RD_EVENT_RELATION__*/
static const RDST_CMD_TBL _cmdTblProtocol[] = {
	/*[>__RD_EVENT_RELATION_MAP__*/
	{ ID_PROTOCOL_EVENT_INIT,		_ID_PROTOCOL_EVENT_INIT },	/* FINS初期化実行 */
	{ ID_PROTOCOL_EVENT_SEND,		_ID_PROTOCOL_EVENT_SEND },	/* FINSコマンド発行 */
	{ ID_PROTOCOL_EVENT_RECV,		_ID_PROTOCOL_EVENT_RECV },	/* FINSコマンド応答受信 */
	{ ID_PROTOCOL_EVENT_TERM,		_ID_PROTOCOL_EVENT_TERM },	/* FINS終了 */
	/*<]__RD_EVENT_RELATION_MAP__*/
};


/*[>__RD_EVENT_RELATION_NUM__*/
#define _ST_MTRX_NUMOF_PROTOCOL_CMD_TBL  ((UINT16)(sizeof(_cmdTblProtocol)/sizeof(RDST_CMD_TBL)))
/*<]__RD_EVENT_RELATION_NUM__*/
/*<]__RD_EVENT_RELATION__*/

/*[>__RD_HANDLER_TABLE__*/
/* ハンドラテーブル */
/*[>__RD_HANDLER_TABLE_NUM__*/
#define _ST_MTRX_NUMOF_PROTOCOL_FUNCS	7
/*<]__RD_HANDLER_TABLE_NUM__*/
static RDSTHandler const _funcTblProtocol[_ST_MTRX_NUMOF_PROTOCOL_FUNCS] = {
	/*[>__RD_HANDLER_TABLE_MAP__*/
	CmdProtocolError,		/* 0 */
	CmdProtocolIgnore,		/* 1 */
	CmdProtocolPending,		/* 2 */
	doCmdProtocolStateIdleEventCmdInit,		/* 3 */
	doCmdProtocolStateSendEventCmdSend,		/* 4 */
	_divFuncProtocolProtocol_ST003_EV003,		/* 5 */
	doCmdProtocolStateIdleEventCmdTerm,		/* 6 */
	/*<]__RD_HANDLER_TABLE_MAP__*/
};
/*<]__RD_HANDLER_TABLE__*/

/*[>__RD_STATE_MATRIX__*/
/* 状態マトリックス */
/*[>__RD_STATE_MATRIX_COMMAND_NUM__*/
#define _ST_MTRX_NUMOF_PROTOCOL_COMMANDS ((UINT16)ID_PROTOCOL_CMD_PROTOCOL_END)
/*<]__RD_STATE_MATRIX_COMMAND_NUM__*/

/*[>__RD_STATE_MATRIX_STATE_NUM__*/
#define _ST_MTRX_NUMOF_PROTOCOL_STATUS   ((UINT8)(ID_PROTOCOL_ST_PROTOCOL_END-1))
/*<]__RD_STATE_MATRIX_STATE_NUM__*/

static const UINT8 _stMatrixProtocol[_ST_MTRX_NUMOF_PROTOCOL_COMMANDS][_ST_MTRX_NUMOF_PROTOCOL_STATUS]=
{
	/*[>__RD_STATE_MATRIX_MAP__*/
/*	 1,2,3, */
	{3,0,0},	/* ID_PROTOCOL_EVENT_INIT */
	{0,4,0},	/* ID_PROTOCOL_EVENT_SEND */
	{0,0,5},	/* ID_PROTOCOL_EVENT_RECV */
	{0,6,0} 	/* ID_PROTOCOL_EVENT_TERM */
	/*<]__RD_STATE_MATRIX_MAP__*/
};
/*<]__RD_STATE_MATRIX__*/

/*[>__RD_ENTRYFUNC_TABLE__*/
/*<]__RD_ENTRYFUNC_TABLE__*/

/*[>__RD_EXITFUNC_TABLE__*/
/*<]__RD_EXITFUNC_TABLE__*/

/*[>__RD_ACTIVITY_INFO__*/
/* アクティビティ情報 */
const RDST_ACTIVITY _ProtocolActProtocol = {
	/*[>__RD_ACTIVITY_INFO_MAP__*/
	_ST_MTRX_NUMOF_PROTOCOL_STATUS,
	_ST_MTRX_NUMOF_PROTOCOL_COMMANDS,
	_ST_MTRX_NUMOF_PROTOCOL_FUNCS,
	_ST_MTRX_NUMOF_PROTOCOL_CMD_TBL,
	(void*)_stMatrixProtocol,
	_funcTblProtocol,
	_cmdTblProtocol,
	NULL,
	NULL,
	/*<]__RD_ACTIVITY_INFO_MAP__*/
};
/*<]__RD_ACTIVITY_INFO__*/


#endif /* __PROTOCOLMAIN_PRC__ */
