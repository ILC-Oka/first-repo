#ifndef __DATATRACECTRLMAIN_PRC__
#define __DATATRACECTRLMAIN_PRC__

/*[>__RD_EVENT_RELATION__*/
static const RDST_CMD_TBL _cmdTblMain[] = {
	/*[>__RD_EVENT_RELATION_MAP__*/
	{ ID_MAIN_EVENT_BTN_SET,		_ID_MAIN_EVENT_BTN_SET },	/* ｺﾝﾌｨｸﾞﾚｰｼｮﾝ設定完了(OKボタン押下) */
	{ ID_MAIN_EVENT_BTN_EXEC,		_ID_MAIN_EVENT_BTN_EXEC },	/* ｻﾝﾌﾟﾘﾝｸﾞ実行 */
	{ ID_MAIN_EVENT_BTN_STOP,		_ID_MAIN_EVENT_BTN_STOP },	/* 停止ﾎﾞﾀﾝ押下 */
	{ ID_MAIN_EVENT_BTN_TRIGGER,		_ID_MAIN_EVENT_BTN_TRIGGER },	/* ﾄﾘｶﾞﾎﾞﾀﾝ押下 */
	{ ID_MAIN_EVENT_BTN_READ,		_ID_MAIN_EVENT_BTN_READ },	/* 読出ﾎﾞﾀﾝ押下 */
	{ ID_MAIN_EVENT_OFFLINE,		_ID_MAIN_EVENT_OFFLINE },	/* ｵﾌﾗｲﾝになった場合、ﾎｽﾄ未接続の場合の通知 */
	{ ID_MAIN_EVENT_ONLINE,		_ID_MAIN_EVENT_ONLINE },	/* ｵﾝﾗｲﾝになった場合の通知 */
	{ ID_MAIN_EVENT_TRACEEND,		_ID_MAIN_EVENT_TRACEEND },	/* ｻﾝﾌﾟﾘﾝｸﾞが完了してﾄﾚｰｽ完了になった状態 */
	{ ID_MAIN_EVENT_READEND,		_ID_MAIN_EVENT_READEND },	/* 読出完了 */
	/*<]__RD_EVENT_RELATION_MAP__*/
};


/*[>__RD_EVENT_RELATION_NUM__*/
#define _ST_MTRX_NUMOF_MAIN_CMD_TBL  ((UINT16)(sizeof(_cmdTblMain)/sizeof(RDST_CMD_TBL)))
/*<]__RD_EVENT_RELATION_NUM__*/
/*<]__RD_EVENT_RELATION__*/

/*[>__RD_HANDLER_TABLE__*/
/* ハンドラテーブル */
/*[>__RD_HANDLER_TABLE_NUM__*/
#define _ST_MTRX_NUMOF_MAIN_FUNCS	27
/*<]__RD_HANDLER_TABLE_NUM__*/
static RDSTHandler const _funcTblMain[_ST_MTRX_NUMOF_MAIN_FUNCS] = {
	/*[>__RD_HANDLER_TABLE_MAP__*/
	CmdDataTraceCtrError,		/* 0 */
	CmdDataTraceCtrIgnore,		/* 1 */
	CmdDataTraceCtrPending,		/* 2 */
	doCmdMainStateOffLineEventBtnSet,		/* 3 */
	doCmdMainStateIdleEventBtnExec,		/* 4 */
	doCmdMainStateEndEventBtnExec,		/* 5 */
	doCmdMainStateCompEventBtnExec,		/* 6 */
	doCmdMainStateSampEventBtnStop,		/* 7 */
	doCmdMainStateTriggerEventBtnStop,		/* 8 */
	doCmdMainStateSampEventBtnTrigger,		/* 9 */
	doCmdMainStateIdleEventBtnRead,		/* 10 */
	doCmdMainStateEndEventBtnRead,		/* 11 */
	doCmdMainStateCompEventBtnRead,		/* 12 */
	_divFuncDTCtrlMain_ST003_EV009,		/* 13 */
	doCmdMainStateAutoReadingEventReadEnd,		/* 14 */
	doCmdMainStateTriggerEventTraceEnd,		/* 15 */
	_divFuncDTCtrlMain_ST001_EV007,		/* 16 */
	doCmdMainStateReadingEventOffLine,		/* 17 */
	doCmdMainStateAutoReadingEventOffLine,		/* 18 */
	doCmdMainStateSampEventOffLine,		/* 19 */
	doCmdMainStateTriggerEventOffLine,		/* 20 */
	doCmdMainStateEndEventOffLine,		/* 21 */
	doCmdMainStateCompEventOffLine,		/* 22 */
	doCmdMainStateIdleEventOffLine,		/* 23 */
	doCmdMainStateIdleEventBtnSet,		/* 24 */
	doCmdMainStateEndEventBtnSet,		/* 25 */
	doCmdMainStateCompEventBtnSet,		/* 26 */
	/*<]__RD_HANDLER_TABLE_MAP__*/
};
/*<]__RD_HANDLER_TABLE__*/

/*[>__RD_STATE_MATRIX__*/
/* 状態マトリックス */
/*[>__RD_STATE_MATRIX_COMMAND_NUM__*/
#define _ST_MTRX_NUMOF_MAIN_COMMANDS ((UINT16)ID_DTCTRL_CMD_MAIN_END)
/*<]__RD_STATE_MATRIX_COMMAND_NUM__*/

/*[>__RD_STATE_MATRIX_STATE_NUM__*/
#define _ST_MTRX_NUMOF_MAIN_STATUS   ((UINT8)(ID_DTCTRL_ST_MAIN_END-1))
/*<]__RD_STATE_MATRIX_STATE_NUM__*/

static const UINT8 _stMatrixMain[_ST_MTRX_NUMOF_MAIN_COMMANDS][_ST_MTRX_NUMOF_MAIN_STATUS]=
{
	/*[>__RD_STATE_MATRIX_MAP__*/
/*	  1, 2, 3, 4, 5, 6, 7, 8, */
	{ 3,24, 0, 0, 0, 0,25,26},	/* ID_MAIN_EVENT_BTN_SET */
	{ 0, 4, 0, 0, 0, 0, 5, 6},	/* ID_MAIN_EVENT_BTN_EXEC */
	{ 0, 0, 0, 0, 7, 8, 0, 0},	/* ID_MAIN_EVENT_BTN_STOP */
	{ 0, 0, 0, 0, 9, 0, 0, 0},	/* ID_MAIN_EVENT_BTN_TRIGGER */
	{ 0,10, 0, 0, 0, 0,11,12},	/* ID_MAIN_EVENT_BTN_READ */
	{ 1,23,17,18,19,20,21,22},	/* ID_MAIN_EVENT_OFFLINE */
	{16, 1, 1, 1, 1, 1, 1, 1},	/* ID_MAIN_EVENT_ONLINE */
	{ 0, 0, 0, 0, 0,15, 0, 0},	/* ID_MAIN_EVENT_TRACEEND */
	{ 0, 0,13,14, 0, 0, 0, 0} 	/* ID_MAIN_EVENT_READEND */
	/*<]__RD_STATE_MATRIX_MAP__*/
};
/*<]__RD_STATE_MATRIX__*/

/*[>__RD_ENTRYFUNC_TABLE__*/
/*<]__RD_ENTRYFUNC_TABLE__*/

/*[>__RD_EXITFUNC_TABLE__*/
/*<]__RD_EXITFUNC_TABLE__*/

/*[>__RD_ACTIVITY_INFO__*/
/* アクティビティ情報 */
const RDST_ACTIVITY _DTCtrlActMain = {
	/*[>__RD_ACTIVITY_INFO_MAP__*/
	_ST_MTRX_NUMOF_MAIN_STATUS,
	_ST_MTRX_NUMOF_MAIN_COMMANDS,
	_ST_MTRX_NUMOF_MAIN_FUNCS,
	_ST_MTRX_NUMOF_MAIN_CMD_TBL,
	(void*)_stMatrixMain,
	_funcTblMain,
	_cmdTblMain,
	NULL,
	NULL,
	/*<]__RD_ACTIVITY_INFO_MAP__*/
};
/*<]__RD_ACTIVITY_INFO__*/


#endif /* __DATATRACECTRLMAIN_PRC__ */
