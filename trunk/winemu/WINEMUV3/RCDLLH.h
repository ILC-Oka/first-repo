#ifndef __NS_LOADSTRING_RES__
#define __NS_LOADSTRING_RES__

#define IDS_APPNAME                     1
#define IDS_TITLE                       2
#define IDS_CLIENTNAME                  3
#define IDS_VERSION                     4
#define IDS_DEBUGWINDOW                 4
#define IDS_CURSORMODE_ON               5
#define IDS_CURSORMODE_OFF              6
#define IDS_CHILDNAME                   7
#define IDS_PROJECT_SELECT              8
#define IDS_PROJECT_OPEN                9
#define IDS_PROJECT_FILE                10
#define IDS_APPNAME2                    11
#define IDS_APPNAME3                    12
#define IDS_ABOUT_APP                   13
#define IDS_NAME_NS_RUNTIME             14
#define IDS_DOC_NAME                    20
#define IDR_MENU1                       101
#define IDD_ABOUT                       102
#define IDR_MENU2                       102
#define IDI_ICON1                       103
#define IDR_TOOLBAR1                    104
#define IDI_ICON2                       104
#define IDR_TOOLBAR2                    105
#define IDD_PASSWORD                    106
#define IDD_SCREEN                      107
#define IDD_DATE                        108
#define IDD_TIME                        109
#define IDD_TRACE_SET                   110
#define IDD_ERROR                       111
#define IDD_USR_MESSAGE_DLG				112		// Ver3
#define IDD_USR_MESSAGE_DLG2			113		// Ver3
#define IDC_EDIT_PASSWORD               1001
#define IDC_KEYBOARD                    1002
#define IDC_LIST1                       1003
#define IDC_CLEAR                       1003
#define IDC_CHECK1                      1004
#define IDC_CHECK2                      1006
#define IDC_STATIC_MSG					1006		// Ver3
#define IDC_STATIC_ICON_QUESTION		1008		// Ver3
#define IDC_STATIC_ICON_EXCLAMATION		1009		// Ver3
#define IDC_STATIC_ICON_INFORMATION		1010		// Ver3
#define IDC_STATIC_ICON_STOP			1011		// Ver3
#define IDS_MYMESSAGEBOX_OK             2104
#define IDS_MYMESSAGEBOX_CANCEL         2105
#define IDS_MYMESSAGEBOX_ABORT          2106
#define IDS_MYMESSAGEBOX_RETRY          2107
#define IDS_MYMESSAGEBOX_IGNORE         2108
#define IDS_MYMESSAGEBOX_YES            2109
#define IDS_MYMESSAGEBOX_NO             2110
#define IDS_SYSTEMLANG_TITLE            2111
#define IDS_SYSTEMLANG_JPN              2112
#define IDS_SYSTEMLANG_ENG              2113
#define IDS_MYMESSAGEBOX_NS             2114
#define IDS_MYMESSAGEBOX_DRIVE          2115
#define IDS_MYMESSAGEBOX_MEMORYCARD     2116
#define IDS_APPNAME_NS					5001		// [NSV670][NS]
#define IDS_CHILDNAME_NS				5002		// [NSV670][NS_CHILD]
#define	NS_CHILDTK_ID_NO				5004
#define	NS_CHLDFULL_ID_NO				5005
#define	POPMENU_ID_NO					5006
#define	SYSDLG_ID_NO					5007
#define	MSGBOX_ID_NO					5008
#define	RETRY_ID_NO						5010		// [NSV670]{ "ÄŽŽs" }
#define	CANCEL_ID_NO					5011		// [NSV670]{ "·¬Ý¾Ù" }
#define	YES_ID_NO						5012		// [NSV670]{ "‚Í‚¢" }
#define	NO_ID_NO						5013		// [NSV670]{ "‚¢‚¢‚¦" }
#define	OK_ID_NO						5014		// [NSV670]{ "OK" }
#define	ABORT_ID_NO						5015		// [NSV670]{ "’†Ž~" }
#define	IGNORE_ID_NO					5016		// [NSV670]{ "–³Ž‹" }
#define	PT_MEM_NO						5019		// [NSV670]PTÒÓØ–¼Ì(00/10/03’Ç‰Á)
#define	FROM_ID_NO						5020		// [NSV670]–{‘Ì     (01/08/16’Ç‰Á)
#define	CF_ID_NO						5021		// [NSV670]CF       (01/08/16’Ç‰Á)
#define	LDRMON_ID_NO					5022		// [NSV700M]{×ÀÞ°ÓÆÀ‹N“®}	(2007/11/29’Ç‰Á)
#define	SCRCHG_ID_NO					5023		// [NSV700M]{‰æ–ÊØŠ·}		(2007/11/29’Ç‰Á)
//====================================================
// [NSV3 Porting] <new IDs for respective messages>
//====================================================
#ifdef _LINUX
#define	USB_ID_NO						5024
#endif
#define	IDS_INIT_ERROR_NO_1				6001		// [NSV670]{ "‰Šú‰»‚ÉŽ¸”s‚µ‚Ü‚µ‚½[ERR:%%d]" },
#define	IDS_INIT_ERROR_NO_2				6002		// [NSV670]{ "ƒVƒOƒiƒ‹‚ª”­¶‚µ‚Ü‚µ‚½[ERR:%%d]" },
#define	IDS_INIT_ERROR_NO_6				6006		// [NSV670]{ "ƒoƒbƒtƒ@ƒI[ƒo[ƒtƒ[‚Å‚·[ERR:%%d]" },
#define	IDS_INIT_ERROR_NO_8				6008		// [NSV670]{ "ƒvƒƒWƒFƒNƒgƒf[ƒ^‚ª‚ ‚è‚Ü‚¹‚ñB\n‚n‚jƒ{ƒ^ƒ“‚ð‰Ÿ‚µ‚Ä‚©‚çAƒvƒƒWƒFƒNƒgƒf[ƒ^‚ð“]‘—‚µ‚Ä‚­‚¾‚³‚¢B"/* 00/11/03 •ÏX"‚h‚m‚hƒtƒ@ƒCƒ‹‚ÌƒI[ƒvƒ“‚ÉŽ¸”s‚µ‚Ü‚µ‚½[ERR:%%d]"*/ },
#define	IDS_INIT_ERROR_NO_9				6009		// [NSV670]{ "ƒvƒƒWƒFƒNƒgƒf[ƒ^‚ª‚ ‚è‚Ü‚¹‚ñB\n‚n‚jƒ{ƒ^ƒ“‚ð‰Ÿ‚µ‚Ä‚©‚çAƒvƒƒWƒFƒNƒgƒf[ƒ^‚ð“]‘—‚µ‚Ä‚­‚¾‚³‚¢B"/* 00/11/03 •ÏX"‚h‚m‚hƒtƒ@ƒCƒ‹‚ÉƒGƒ“ƒgƒŠ[‚ª‚ ‚è‚Ü‚¹‚ñ[ERR:%%d]"*/ },
#define	IDS_INIT_ERROR_NO_10			6010		// [NSV670]{ "ƒeƒ“ƒ|ƒ‰ƒŠ[ƒtƒ@ƒCƒ‹‚Ìì¬‚ÉŽ¸”s‚µ‚Ü‚µ‚½[ERR:%%d]" },
#define	IDS_INIT_ERROR_NO_11			6011		// [NSV670]{ "ƒvƒƒWƒFƒNƒgƒf[ƒ^‚ª‚ ‚è‚Ü‚¹‚ñB\n‚n‚jƒ{ƒ^ƒ“‚ð‰Ÿ‚µ‚Ä‚©‚çAƒvƒƒWƒFƒNƒgƒf[ƒ^‚ð“]‘—‚µ‚Ä‚­‚¾‚³‚¢B"/* 00/11/03 •ÏX"ƒvƒƒtƒ@ƒCƒ‹‚ÉƒZƒNƒVƒ‡ƒ“‚ª‚ ‚è‚Ü‚¹‚ñ[ERR:%%d]"*/ },
#define IDS_OUTOF_MEMORY                10000
#define IDS_WINDOW_ERROR                10001
#define IDS_PASSWORD_ERR                10002
#define IDS_PASSWORD_ERR3               10003
#define IDS_WIN95                       10004
#define IDS_DUAL_START_ERR              10005
#define IDS_VLINKS_OPEN_ERR             10006
#define IDS_VLINKS_ERR                  10007
#define IDS_VLINKS_WRITE_ERR            10008
#define IDS_PROJECT_STOP                10009
#define IDS_PROJECT_CLOSE               10010
#define IDS_CB_SIZE_ERR                 10011
#define IDS_CW_SIZE_ERR                 10012
#define IDS_PROJECT_ERR                 10013
#define IDS_VLINKS_ERR2                 10014
#define IDS_MUTEX_ERR                   10015
#define IDS_NOLOAD_PROJ                 10016
#define IDS_OUTOF_MEMORY_END            10017
#define IDS_NO_RKDLL                    10017
#define IDS_NO_RKEY                     10018
#define IDS_ERR_RKEY                    10019
#define IDS_NO_RTKDLL                   10020
#define IDS_NO_RTKEY                    10021
#define IDS_ERR_RTKEY                   10022
#define IDS_PAGE_ERR                    10023
#define IDS_NEW_TIME                    10024
#define IDS_NEW_DATE                    10025
#define IDS_DATE_ERR                    10026
#define IDS_TIME_ERR                    10027
#define IDS_USERDLL_ERR                 10028
#define IDS_USERDLL_ERR2                10029
#define IDS_USERDLL_ERR3                10030
#define IDS_USERDLL_NON                 10031
#define IDS_USERACT_ACT                 10032
#define IDS_USERACT_NON                 10032// ’†g‚ª‚È‚¢
#define IDS_VLINKS_ERR3                 10033
#define IDS_DO_WRITE                    10034
#define IDS_PNL_CLOSE                   10035
#define IDS_SYS_CLOSE                   10036
#define IDS_DO_WRITE2                   10037
#define IDS_UPPER_LIMIT                 10038
#define IDS_LOWER_LIMIT                 10039
#define IDS_INPUT_FREE                  10040
#define IDS_DATE_ERR2                   10041
#define IDS_TIME_ERR2                   10042
#define IDS_NO_CMDLL                    10043
#define IDS_NO_CMDLL2                   10044
#define IDS_LOCAL_OVER                  10045
#define IDS_INVALID_INPUT               10046
#define IDS_BUFFER_SIZE_ERR             10047
#define IDS_DO_HDCOPY                   10048
#define IDS_ERR_DUALSTART               10049
#define IDS_ERR_TOOMANYWINDOW			10050		// Ver3
#define IDS_ERR_BASENOTOPEN				10051		// Ver3
#define IDS_DO_DELETE                   10052		// Ver3
#define IDS_DO_DELETE2                  10053		// Ver3
#define IDS_DO_PRINT	                10054		// Ver3
#define IDS_DO_START	                10055		// Ver3
#define IDS_DO_STOP						10056		// Ver3
#define IDS_DO_CLEAR	                10057		// Ver3
#define IDS_DO_PAUSE	                10058		// Ver3
#define IDS_DO_SAVE						10059		// Ver3
#define IDS_MSG_COMPLETE				10060		// Ver3
#define IDS_MSG_SAVEERROR				10061		// Ver3
#define IDS_MSG_INTERLOCKED				10062		// Ver3
#define IDS_DO_LOAD						10063		// Ver3
#define IDS_DO_READ						10064		// Ver3
#define IDS_DO_ADD						10065		// Ver3
#define IDS_ERR_CANNOT_ADD				10066		// Ver3
#define IDS_PNL_CLOSE_TEST              10067		// Ver3
#define IDS_SYS_CLOSE_TEST              10068		// Ver3
#define IDS_HDCOPY_TEST                 10069		// Ver3
#define IDS_TEST_NOTSUPPORT				10070		// Ver3
#define IDS_MSG_LOADERROR				10071		// Ver3
#define IDS_PROJECT_ERRS                10072		// Ver3
#define IDS_MSG_LOADERRORS				10073		// Ver3
#define IDS_PAGE_LOADERR                10074		// Ver3 00/10/20 S.Nakata
#define IDS_MSG_WRITEERROR				10075		// Ver3
#define IDS_MSG_LOGERROR				10076		// Ver5
#define IDS_MSG_LOGSAVE					10077		// Ver5
#define IDS_DO_EXEC						10078		// Ver6 2004/05/12
#define IDS_T_DATE_ON                   10079		// Ver6.2 ±×°Ñ—š—ðÀ²ÄÙ«
#define IDS_T_TIME_ON_L                 10080
#define IDS_T_TIME_ON_S                 10081
#define IDS_T_TIME_ONOFF                10082
#define IDS_T_DATE_ONOFF                10083
#define IDS_T_TIME_ONOFF_L              10084
#define IDS_T_TIME_ONOFF_S              10085
#define IDS_T_DATE_OFF                  10086
#define IDS_T_DATE_OFF_L                10087
#define IDS_T_TIME_OFF_L                10088
#define IDS_T_DATE_OFF_S                10089
#define IDS_T_TIME_OFF_S                10090
#define IDS_T_DATE_CHK                  10091
#define IDS_T_DATE_CHK_L                10092
#define IDS_T_TIME_CHK_L                10093
#define IDS_T_DATE_CHK_S                10094
#define IDS_T_TIME_CHK_S                10095
#define IDS_T_GROUP_L                   10096
#define IDS_T_GROUP_S                   10097
#define IDS_T_TYPE_L                    10098
#define IDS_T_TYPE_S                    10099
#define IDS_T_ORDER                     10100
#define IDS_T_CNT                       10101
#define IDS_T_OPT1                      10102
#define IDS_T_OPT2                      10103
#define IDS_T_OPT3                      10104
#define IDS_T_MESSAGE                   10105		// Ver6.2 ±×°Ñ—š—ðÀ²ÄÙª
#define IDS_NSJ_ERROR                   10106		// NSJƒf[ƒ^•s®‡
#define IDS_SCRLDRCHG_CONFIRM_TITLE     10115		//[NSV700M]±×°ÑE×ÀÞ°ÓÆÀ°˜A“®‘Î‰ž
#define IDS_SCRCHG_CONFIRM_LDRSCR       10116		//[NSV700M]±×°ÑE×ÀÞ°ÓÆÀ°˜A“®‘Î‰ž
#define IDS_SCRCHG_CONFIRM_LDR          10117		//[NSV700M]±×°ÑE×ÀÞ°ÓÆÀ°˜A“®‘Î‰ž
#define IDS_SCRCHG_BTN_LDR              10118		//[NSV700M]±×°ÑE×ÀÞ°ÓÆÀ°˜A“®‘Î‰ž
#define IDS_SCRCHG_BTN_SCR              10119		//[NSV700M]±×°ÑE×ÀÞ°ÓÆÀ°˜A“®‘Î‰ž
#define IDS_SCRCHG_BTN_CANCEL           10120		//[NSV700M]±×°ÑE×ÀÞ°ÓÆÀ°˜A“®‘Î‰ž
#define	IDS_STRING_TAG_IS_SMALL         10121		//[NSV840]NEX String‘‚«ž‚Ý‘Î‰ž
#define IDS_CONFIRM_CONTINUE_EXTERNAL_1 10200		//[NSV810]¼½ÃÑÒÆ­°XGA‰»’Ç‰ÁŽd—l ŠO•”’²Œõ‘Î‰ž
#define IDS_CONFIRM_CONTINUE_EXTERNAL_2 10201		//[NSV810]¼½ÃÑÒÆ­°XGA‰»’Ç‰ÁŽd—l ŠO•”’²Œõ‘Î‰ž
#define IDS_CONFIRM_SET_EXTERNAL        10202		//[NSV810]¼½ÃÑÒÆ­°XGA‰»’Ç‰ÁŽd—l ŠO•”’²Œõ‘Î‰ž
#define IDS_CONFIRM_CANCEL_EXTERNAL     10203		//[NSV810]¼½ÃÑÒÆ­°XGA‰»’Ç‰ÁŽd—l ŠO•”’²Œõ‘Î‰ž
#define IDS_FINSCOM_OMERR1			11101
#define IDS_FINSCOM_OMERR2			11102
#define IDS_FINSCOM_OMERR3			11103
#define IDS_FINSCOM_OMERR3_1	   	11104
#define IDS_FINSCOM_OMERR4			11105
#define IDS_FINSCOM_OMERR5			11107
#define IDS_FINSCOM_OMERR6			11106		/* 00/10/03 ’Ç‰Á */
#define IDS_FINSCOM_OMERR7			11108		///>[NSV2.1]Î½Ä‘ž‚ÝŽžÀ²Ñ±³Ä´×°Ò¯¾°¼Þ—p•¶Žš—ñIDi2002.06.26 add by S.Nakataj
#define IDS_FINSCOM_OMERR8			11109		///>[NSV2.1]$SBSW—p‘ž‚ÝŽžÀ²Ñ±³Ä´×°Ò¯¾°¼Þ—p•¶Žš—ñID
#define IDS_FINSCOM_OMERR9			11110		///>[NSV2.1]Î½Ä‘ž‚ÝŽž’ÊM´×°Ò¯¾°¼Þ—p•¶Žš—ñID
#define IDS_FINSCOM_OMERR10			11111		///>[NSV2.1]$SBSW—p‘ž‚ÝŽž’ÊM´×°Ò¯¾°¼Þ—p•¶Žš—ñID
#define IDS_LOGLIST_LOGDISP			11112		///>[NSV600]ƒƒOƒOƒ‰ƒt•\Ž¦
#define IDS_LOGLIST_CLEAR			11113		///>[NSV600]d‚ËƒOƒ‰ƒtƒNƒŠƒA
#define IDS_STOP_REQEST				11114		///>[NSV600]CSV“Ço‚µŽž‚Ì’âŽ~—v‹
#define IDS_CLEAR_REQUEST			11115		///[NSV600]>CSV“Ç‚Ýo‚µŽž‚ÌƒŠƒ“ƒOŽž‚ÌƒNƒŠƒA—v‹
#define IDS_LOADING_CSV				11116		///>[NSV600]CSVƒtƒ@ƒCƒ‹“Ço‚µ’†ƒƒbƒZ[ƒW
#define	IDS_EIPCOM_REVISION_ID_ERR      12000		// Ethernet IP: Revision ID Error for Tag name difference betwen NS and PLC.
#define	IDS_EIPCOM_TAG_CHECKING_MSG     12001		// Ethernet IP: Tag checking status is displayed by this ID. (Status OK)
#define	IDS_EIPCOM_TAG_PLCMODIFY_MSG    12002		// Ethernet IP: Tag checking status is displayed by this ID. (PLC is now configured)
#define	IDS_EIPCOM_COMP_ERRT            12004		// The total number of unmatched items is
#define	IDS_EIPCOM_COMP_ERR1            12005		// No tag exists
#define	IDS_EIPCOM_COMP_ERR2            12006		// Different data type
#define	IDS_EIPCOM_COMP_ERR3            12007		// Different array variable size
#define	IDS_EIPCOM_COMP_ERR4            12008		// Communication Error
#define	IDS_EIPCOM_COMP_ERR5            12009		// Different variable size
#define	IDS_EIPCOM_OMERR3_1				12010		// Same meaning as IDS_FINSCOM_OMERR3_1 on EIP environment.
#define	IDS_EIPCOM_COMP_ERR_TOOMANYTAGS 12011		// Too many tags
#define	IDS_EIPCOM_COMP_ERR_NOT_SUPPORT 12012		// Tag is not supported
#define IDS_EIPCOM_OMERR4_FOR_SYSMENU   12013		// Almost same as IDS_FINSCOM_OMERR4 except missing Panel No.
#define	IDS_EIPCOM_PROJECT_ERR			12014		// Project data is deleted on a way tag checking.
#define	IDS_EIPCOM_SUBRANGE_ERR			12015		// Input value is out of range.
#define IDS_MACRO_ERROR0				15000		// Ver3
#define IDS_MACRO_ERROR1				15001		// Ver3
#define IDS_MACRO_ERROR2				15002		// Ver3
#define IDS_MACRO_ERROR3				15003		// Ver3
#define IDS_MACRO_ERROR4				15004		// Ver3
#define IDS_MACRO_ERRORMSG				16000		// Ver3
#define IDS_MACRO_ERRORMSG1				16001		// Ver3
#define IDS_MACRO_ERRORMSG0				16002		// [APT15-021]
#define IDS_MACRO_ERREVENT0				16010		// Ver3
#define IDS_MACRO_ERREVENT1				16011		// Ver3
#define IDS_MACRO_ERREVENT2				16012		// Ver3
#define IDS_MACRO_ERREVENT3				16013		// Ver3
#define IDS_MACRO_ERREVENT4				16014		// Ver3
#define IDS_MACRO_ERREVENT5				16015		// Ver3
#define IDS_MACRO_ERREVENT6				16016		// Ver3
#define IDS_MACRO_ERREVENT7				16017		// Ver3
#define IDS_MACRO_ERREVENT8				16018		// Ver3
#define IDS_MACRO_ERREVENT9				16019		// Ver3
#define IDS_MACRO_ERREVENT10			16020		// Ver3
#define IDS_MACRO_ERREVENT11			16021		// Ver3
#define IDS_MACRO_ERREVENT12			16022		// Ver3
#define IDS_MACRO_ERREVENT13			16023		// Ver3
#define IDS_MACRO_ERREVENT14			16024		// Ver3
#define IDS_MACRO_ERREVENT15			16025		// Ver3
#define IDS_MACRO_ERREVENT16			16026		// Ver3
#define IDS_MACRO_ERREVENT17			16027		// Ver3
#define IDS_MACRO_ERREVENT18			16028		// Ver3
#define IDS_MACRO_ERREVENT19			16029		// Ver3  00.10.20 K.Konomi
#define IDS_MACRO_ERREVENT20			16030		// Ver3  00.10.20 K.Konomi
#define IDS_MACRO_ERREVENT21			16031		// Ver3  00.10.20 K.Konomi
#define IDS_MACRO_ERREVENT22			16032		// [NSV720]  08.02.28
#define IDS_MACRO_ERREVENT23			16033		// [NSV720]  08.02.28
#define IDS_MACRO_ERREVENT24			16034		// [NSV720]  08.02.28
#define IDS_MACRO_ERREVENT25            16035		// [NSV820] ÃÞÊÞ²½ÃÞ°À“]‘——p
#define IDS_MACRO_ERREVENT26            16036		// [NSV820] ÃÞÊÞ²½ÃÞ°À“]‘——p
#define IDS_MACRO_ERREVENT27            16037		// [NSV820] ÃÞÊÞ²½ÃÞ°À“]‘——p
#define IDS_CF_PULLSUCCESS				17000	/* ÒÓØ¶°ÄÞŽæŠO‚µ¬Œ÷	   */
#define IDS_CF_PULLERROR				17001	/* ÒÓØ¶°ÄÞŽæŠO‚µ´×°		   */
//====================================================
// [NSV3 Porting] <new IDs for respective messages>
//====================================================
#ifdef _LINUX
#define IDS_USB_PULLSUCCESS             17002
#define IDS_USB_PULLERROR               17003
#define IDS_CF_FORMAT_CNF				17004
#define IDS_CF_FORMATSUCCESS			17005
#define IDS_CF_FORMATERROR				17006
#define IDS_NO_CF						17007
#define IDS_USB_PORTERROR				17008
#endif
/* ˆÈ‰ºƒrƒfƒI•”•i */
#define IDS_VIDEO_ERROR					20000	/* ƒrƒfƒIˆÙí */
#define IDS_VIDEO_MEM_ERR				20002	/* ƒƒ‚ƒŠŽæ“¾Ž¸”s */
#define IDS_VIDEO_INIR_ERR				20003	/* ƒrƒfƒI—pINI“Ç‚Ýž‚Ý */
#define IDS_VIDEO_INIW_ERR				20004	/* ƒrƒfƒI—pINI‘‚«o‚µ */
#define IDS_VIDEO_INIT_ERR				20005	/* ƒrƒfƒIƒ{[ƒhƒŠƒZƒbƒg */
#define IDS_VIDEO_BOARD_ERR				20010	/* ƒrƒfƒIƒ{[ƒh–¢‘•’… */
#define IDS_VIDEO_PARAM_ERR				20011	/* ƒrƒfƒIî•ñƒpƒ‰ƒ[ƒ^ */
#define IDS_VIDEO_BOARD_ERR2			20012	/* ƒrƒfƒIƒ{[ƒh–¢‘•’…(‰æ–ÊØ‚è‘Ö‚¦Žž) */
#define IDS_VIDEO_UNMATCH				20013	/* ‘•’…‚³‚ê‚Ä‚¢‚éƒ{[ƒh‚ªÝ’è‚ÆˆÙ‚È‚é */
#define IDS_VIDEO_PRG_ERR				20020	/* ƒrƒfƒI“ü—ÍƒvƒƒOƒ‰ƒ€ */
#define IDS_VIDEO_CFNO_ERR				20021	/* CF–¢‘•’… */
#define IDS_VIDEO_CFWR_ERR				20022	/* CF‘‚«ž‚Ý */
#define IDS_VIDEO_CAP_ERR				20023	/* ƒrƒfƒIƒLƒƒƒvƒ`ƒƒ */
#define IDS_VIDEO_CAPMEM_ERR			20024	/* ƒrƒfƒIƒLƒƒƒvƒ`ƒƒƒƒ‚ƒŠ•s‘« */
#define IDS_VIDEO_CAPPART_ERR			20025	/* ƒrƒfƒIƒLƒƒƒvƒ`ƒƒˆê•”Ž¸”s */
#define IDS_VIDEO_INIW_END				20026	/* ƒrƒfƒIî•ñ‘‚«o‚µŠ®—¹ */
#define IDS_DAYOFWEEKJPN0               20063
#define IDS_DAYOFWEEKJPN1               20064
#define IDS_DAYOFWEEKJPN2               20065
#define IDS_DAYOFWEEKJPN3               20066
#define IDS_DAYOFWEEKJPN4               20067
#define IDS_DAYOFWEEKJPN5               20068
#define IDS_DAYOFWEEKJPN6               20069
#define IDS_DAYOFWEEKENG0               20070
#define IDS_DAYOFWEEKENG1               20071
#define IDS_DAYOFWEEKENG2               20072
#define IDS_DAYOFWEEKENG3               20073
#define IDS_DAYOFWEEKENG4               20074
#define IDS_DAYOFWEEKENG5               20075
#define IDS_DAYOFWEEKENG6               20076
#define IDS_AMPM0                       20077
#define IDS_AMPM1                       20078
#define IDS_AMPM2                       20079
#define IDS_AMPM3                       20080
#define IDS_MONTHOFYEARENG1             20081
#define IDS_MONTHOFYEARENG2             20082
#define IDS_MONTHOFYEARENG3             20083
#define IDS_MONTHOFYEARENG4             20084
#define IDS_MONTHOFYEARENG5             20085
#define IDS_MONTHOFYEARENG6             20086
#define IDS_MONTHOFYEARENG7             20087
#define IDS_MONTHOFYEARENG8             20088
#define IDS_MONTHOFYEARENG9             20089
#define IDS_MONTHOFYEARENG10            20090
#define IDS_MONTHOFYEARENG11            20091
#define IDS_MONTHOFYEARENG12            20092
#define IDS_SELECT_READ					20100	/* “Ç‚Ýo‚µæ‘I‘ð */
#define IDS_SELECT_WRITE                20101	/* ‘‚«o‚µæ‘I‘ð */
#define IDS_DBLKCSV                     20102	/* DataBlock() CSV File */
#define IDS_DBLK_LOADER1                20103	/* DataBlock‰æ–ÊØ‚è‘Ö‚¦—p‚P */
#define IDS_DBLK_LOADER2                20104	/* DataBlock‰æ–ÊØ‚è‘Ö‚¦—p‚Q */
#define IDS_DBLK_DELETE                 20105	/* DataBlock‰æ–ÊØ‚è‘Ö‚¦—p‚Q */
#define IDS_ALARM_HIGH                  20201	/* [“ú‰p‘Î‰ž]ƒAƒ‰[ƒ€d */
#define IDS_ALARM_MIDDLE                20202	/* [“ú‰p‘Î‰ž]ƒAƒ‰[ƒ€’† */
#define IDS_ALARM_LOW                   20203	/* [“ú‰p‘Î‰ž]ƒAƒ‰[ƒ€Œy */
#define IDS_ALARM_EVENT                 20204   /* [“ú‰p‘Î‰ž]ƒCƒxƒ“ƒg */
#define IDS_NONE                        20211	/* ‚È‚µ             */
#define IDS_LOGOPE_00                   20221	/* ”­¶‡@‘€ì     */
#define IDS_LOGOPE_01                   20222	/* ”­¶‡@‰æ–Ê‘JˆÚ */
#define IDS_LOGOPE_02                   20223	/* ”­¶‡@ƒ}ƒNƒ   */
#define IDS_LOGOPE_10                   20224	/* •p“x‡@‘€ì     */
#define IDS_LOGOPE_11                   20225	/* •p“x‡@‰æ–Ê‘JˆÚ */
#define IDS_LOGOPE_12                   20226	/* •p“x‡@ƒ}ƒNƒ   */
#define IDS_FINS_MES0000                20231	/* ³íI—¹                 */
#define IDS_FINS_MES0100                20232	/* Ž©ƒm[ƒhˆÙí             */
#define IDS_FINS_MES0200                20233	/* ‘ŠŽèƒm[ƒhˆÙí           */
#define IDS_FINS_MES0300                20234	/* ƒRƒ“ƒgƒ[ƒ‰ˆÙí         */
#define IDS_FINS_MES0400                20235	/* ƒTƒ|[ƒgŠOÝ’èˆÙí       */
#define IDS_FINS_MES0500                20236	/* ƒ‹[ƒ`ƒ“ƒOˆÙí           */
#define IDS_FINS_MES1000                20237	/* ƒRƒ}ƒ“ƒhƒtƒH[ƒ}ƒbƒgˆÙí */
#define IDS_FINS_MES1100                20238	/* ƒpƒ‰ƒ[ƒ^ˆÙí           */
#define IDS_FINS_MES2000                20239	/* “Ç‚Ýo‚µ•s‰Â             */
#define IDS_FINS_MES2100                20240	/* ‘‚«ž‚Ý•s‰Â             */
#define IDS_FINS_MES2200                20241	/* “®ìƒ‚[ƒh•sˆê’v         */
#define IDS_FINS_MES2300                20242	/* ŠY“–ƒ†ƒjƒbƒg–³‚µ         */
#define IDS_FINS_MES2400                20243	/* ŠJŽn^’âŽ~ŽÀs•s‰Â       */
#define IDS_FINS_MES2500                20244	/* ƒ†ƒjƒbƒgˆÙí             */
#define IDS_FINS_MES2600                20245	/* ƒRƒ}ƒ“ƒhƒGƒ‰[           */
#define IDS_FINS_MES3000                20246	/* ƒAƒNƒZƒXŠÇ—ƒGƒ‰[       */
#define IDS_FINS_MES4000                20247	/* ƒAƒ{[ƒg                 */
#define IDS_FINS_MES7F00                20248	/* ’ÊMˆÙí                 */
#define IDS_FINS_MES0205                20251	/* ƒŒƒXƒ|ƒ“ƒXƒ^ƒCƒ€ƒAƒEƒg   */
#define IDS_FINS_MESNONE                20299	/* ˆÙíƒR[ƒh•s–¾           */
#define IDS_SYS_POPUP4055               20355	/* ‰¼‘z·°ÎÞ°ÄÞ */
#define IDS_SYS_POPUP4056               20356	/* ‰¼‘zŠ¿Žš·°ÎÞ°ÄÞ */
#define IDS_SYS_POPUP4057               20357	/* ‰¼‘z·°ÎÞ°ÄÞ */
#define IDS_SYS_POPUP4058               20358	/* ‰¼‘zŠ¿Žš·°ÎÞ°ÄÞ */
#define IDS_SYS_POPUP4071               20371	/* Êß½Ü°ÄÞ“ü—Í */
#define IDS_SYS_POPUP4072               20372	/* Êß½Ü°ÄÞ */
#define IDS_SYS_POPUP4073               20373	/* “ú•t“ü—Í */
#define IDS_SYS_POPUP4074               20374	/* “ú•t“ü—Í */
#define IDS_SYS_POPUP4075               20375	/* Žž“ü—Í */
#define IDS_SYS_POPUP4076               20376	/* Žž“ü—Í */
#define IDS_SYS_POPUP4077               20377	/* IP±ÄÞÚ½Ã°ÌÞÙ */
#define IDS_SYS_POPUP4078               20378	/* ƒzƒXƒg‘I‘ð */
#define IDS_SYS_POPUP4079               20379   /* ƒ‚[ƒh‘I‘ð */
#define IDS_SYS_POPUP4080               20380	/* CHŽí•Ê‘I‘ð */
#define IDS_SYS_POPUP4081               20381	/* JUMP */
#define IDS_SYS_POPUP4082               20382	/* SwitchBox */
#define IDS_SYS_POPUP4083               20383	/* SwitchBox */
#define IDS_SYS_POPUP4084               20384	/* SwitchBox */
#define IDS_SYS_POPUP4085               20385	/*  */
#define IDS_PLC_ERR0000                 20500	/* PLCˆÙí(ERRæ“ª”Ô†)                 */
#define IDS_PLC_ERR0006                 20506	/* ƒVƒXƒeƒ€ˆÙí(FALS)      */
#define IDS_PLC_ERR0008                 20508	/* ƒTƒCƒNƒ‹ƒ^ƒCƒ€ƒI[ƒo[  */
#define IDS_PLC_ERR0009                 20509	/* ƒvƒƒOƒ‰ƒ€ƒGƒ‰[        */
#define IDS_PLC_ERR0010                 20510	/* I/OÝ’èˆÙí             */
#define IDS_PLC_ERR0011                 20511	/* I/O“_”ƒI[ƒo[         */
#define IDS_PLC_ERR0012                 20512	/* INNERƒ{[ƒh’âŽ~ˆÙí     */
#define IDS_PLC_ERR0013                 20513	/* No.“ñdŽg—pƒGƒ‰[       */
#define IDS_PLC_ERR0014                 20514	/* I/OƒoƒXˆÙí             */
#define IDS_PLC_ERR0015                 20515	/* ƒƒ‚ƒŠˆÙí              */
#define IDS_PLC_ERR0052                 20552	/* ‚‹@”\I/Oƒ†ƒjƒbƒgÝ’èˆÙí */
#define IDS_PLC_ERR0053                 20553	/* ‚‹@”\CPUÝ’èˆÙí       */
#define IDS_PLC_ERR0054                 20554	/* “d’rˆÙí                */
#define IDS_PLC_ERR0055                 20555	/* SYSBUSˆÙí              */
#define IDS_PLC_ERR0056                 20556	/* ‚‹@”\I/Oƒ†ƒjƒbƒgˆÙí   */
#define IDS_PLC_ERR0057                 20557	/* CS1—pCPU‚‹@”\ƒ†ƒjƒbƒgˆÙí */
#define IDS_PLC_ERR0058                 20558	/* INNERƒ{[ƒhˆÙí         */
#define IDS_PLC_ERR0059                 20559	/* I/OÆ‡ˆÙí             */
#define IDS_PLC_ERR0060                 20560	/* PCƒVƒXƒeƒ€ˆÙí          */
#define IDS_PLC_ERR0062                 20562	/* Šî–{I/Oƒ†ƒjƒbƒgˆÙí     */
#define IDS_PLC_ERR0064                 20564	/* Š„žƒ^ƒXƒNˆÙí          */
#define IDS_PLC_ERR0065                 20565	/* ƒVƒXƒeƒ€ˆÙí(FAL)       */
#define IDS_PLC_ERR0101                 20601	/* SFCˆÙí                 */
#define IDS_PLC_ERR0102                 20602	/* ƒVƒXƒeƒ€ˆÙí(FALS)      */
#define IDS_PLC_ERR0103                 20603	/* ƒ†ƒjƒbƒgƒI[ƒo[        */
#define IDS_PLC_ERR0104                 20604	/* I/OÝ’èˆÙí             */
#define IDS_PLC_ERR0105                 20605	/* I/OƒoƒXˆÙí             */
#define IDS_PLC_ERR0106                 20606	/* END–³‚µ                 */
#define IDS_PLC_ERR0107                 20607	/* ƒƒ‚ƒŠˆÙí              */
#define IDS_PLC_ERR0150                 20650	/* DPLˆÙí                 */
#define IDS_PLC_ERR0151                 20651	/* PCƒŠƒ“ƒNˆÙí            */
#define IDS_PLC_ERR0152                 20652	/* ãˆÊƒŠƒ“ƒN”­¶í        */
#define IDS_PLC_ERR0153                 20653	/* ƒŠƒ‚[ƒgI/OˆÙí         */
#define IDS_PLC_ERR0154                 20654	/* ƒTƒCƒNƒ‹ƒ^ƒCƒ€ƒI[ƒo[  */
#define IDS_PLC_ERR0155                 20655	/* I/OÆ‡ˆÙí             */
#define IDS_PLC_ERR0156                 20656	/* “d’rˆÙí                */
#define IDS_PLC_ERR0157                 20657	/* FALˆÙí                 */
#define IDS_LOGOPE_03                   20700	/* [NSV720]”­¶‡@ƒAƒhƒŒƒX        */
#define IDS_LOGOPE_13                   20701	/* [NSV720]•p“x‡@ƒAƒhƒŒƒX        */
#define IDS_LOGOPE_100                  20702   /* [NSV720]”­¶‡@‘€ì            */
#define IDS_LOGOPE_101                  20703   /* [NSV720]”­¶‡@‰æ–Ê‘JˆÚ        */
#define IDS_LOGOPE_102                  20704   /* [NSV720]”­¶‡@ƒ}ƒNƒ          */
#define IDS_LOGOPE_103                  20705   /* [NSV720]”­¶‡@ƒAƒhƒŒƒX        */
#define IDS_LOGOPE_110                  20706   /* [NSV720]•p“x‡@‘€ì            */
#define IDS_LOGOPE_111                  20707   /* [NSV720]•p“x‡@‰æ–Ê‘JˆÚ        */
#define IDS_LOGOPE_112                  20708   /* [NSV720]•p“x‡@ƒ}ƒNƒ          */
#define IDS_LOGOPE_113                  20709   /* [NSV720]•p“x‡@ƒAƒhƒŒƒX        */
#define IDS_LOGOPE_200                  20710   /* [NSV720]”­¶‡@‘€ì            */
#define IDS_LOGOPE_201                  20711   /* [NSV720]”­¶‡@‰æ–Ê‘JˆÚ        */
#define IDS_LOGOPE_202                  20712   /* [NSV720]”­¶‡@ƒ}ƒNƒ          */
#define IDS_LOGOPE_203                  20713   /* [NSV720]”­¶‡@ƒAƒhƒŒƒX        */
#define IDS_LOGOPE_210                  20714   /* [NSV720]•p“x‡@‘€ì            */
#define IDS_LOGOPE_211                  20715   /* [NSV720]•p“x‡@‰æ–Ê‘JˆÚ        */
#define IDS_LOGOPE_212                  20716   /* [NSV720]•p“x‡@ƒ}ƒNƒ          */
#define IDS_LOGOPE_213                  20717   /* [NSV720]•p“x‡@ƒAƒhƒŒƒX        */
#define IDS_LOGOPE_04                   20718   /* [NSV820]”­¶‡@“]‘—       */
#define IDS_LOGOPE_14                   20719   /* [NSV820]•p“x‡@“]‘—        */
#define IDS_LOGOPE_104                  20720   /* [NSV820]”­¶‡@“]‘—        */
#define IDS_LOGOPE_114                  20721   /* [NSV820]•p“x‡@“]‘—        */
#define IDS_LOGOPE_204                  20722   /* [NSV820]”­¶‡@“]‘—        */
#define IDS_LOGOPE_214                  20723   /* [NSV720]•p“x‡@“]‘—        */
#define IDS_LOGOPE_000                  20724	// todo.[APT15-021]ƒV[ƒg—pƒŠƒ\[ƒX’Ç‰Á
#define IDS_LOGOPE_002                  20725	// todo.[APT15-021]ƒV[ƒg—pƒŠƒ\[ƒX’Ç‰Á
#define IDS_LOGOPE_010                  20726	// todo.[APT15-021]ƒV[ƒg—pƒŠƒ\[ƒX’Ç‰Á
#define IDS_LOGOPE_012                  20727	// todo.[APT15-021]ƒV[ƒg—pƒŠƒ\[ƒX’Ç‰Á
#define IDS_LOGOPE_0100                 20728	// todo.[APT15-021]ƒV[ƒg—pƒŠƒ\[ƒX’Ç‰Á
#define IDS_LOGOPE_0102                 20729	// todo.[APT15-021]ƒV[ƒg—pƒŠƒ\[ƒX’Ç‰Á
#define IDS_LOGOPE_0110                 20730	// todo.[APT15-021]ƒV[ƒg—pƒŠƒ\[ƒX’Ç‰Á
#define IDS_LOGOPE_0112                 20731	// todo.[APT15-021]ƒV[ƒg—pƒŠƒ\[ƒX’Ç‰Á
#define IDS_DATE0                       21400
#define IDS_DATE1                       21401
#define IDS_DATE2                       21402
#define IDS_DATE3                       21403
#define IDS_DATE4                       21404
#define IDS_DATE5                       21405
#define IDS_DATE6                       21406
#define IDS_DATE7                       21407
#define IDS_DATE8                       21408
#define IDS_DATE9                       21409
#define IDS_DATE10                      21410
#define IDS_DATE11                      21411
#define IDS_DATE12                      21412
#define IDS_DATE13                      21413
#define IDS_DATE14                      21414
#define IDS_DATE15                      21415
#define IDS_DATE16                      21416
#define IDS_DATE17                      21417
#define IDS_DATE18                      21418
#define IDS_DATE19                      21419
#define IDS_DATE20                      21420
#define IDS_DATE21                      21421
#define IDS_DATE22                      21422
#define IDS_DATE23                      21423
#define IDS_DATE24                      21424
#define IDS_DATE25                      21425
#define IDS_DATE26                      21426
#define IDS_DATE27                      21427
#define IDS_DATE28                      21428
#define IDS_DATE29                      21429
#define IDS_DATE30                      21430
#define IDS_DATE31                      21431
#define IDS_DATE32                      21432
#define IDS_DATE33                      21433
#define IDS_DATE34                      21434
#define IDS_DATE35                      21435
#define IDS_DATE36                      21436
#define IDS_DATE37                      21437
#define IDS_DATE38                      21438
#define IDS_DATE39                      21439
#define IDS_DATE40                      21440
#define IDS_DATE41                      21441
#define IDS_DATE42                      21442
#define IDS_DATE43                      21443
#define IDS_DATE44                      21444
#define IDS_TIME0                       21445
#define IDS_TIME1                       21446
#define IDS_TIME2                       21447
#define IDS_TIME3                       21448
#define IDS_TIME4                       21449
#define IDS_TIME5                       21450
#define IDS_TIME6                       21451
#define IDS_TIME7                       21452
#define IDS_TIME8                       21453
#define IDS_TIME9                       21454
#define IDS_ALARM2                      21455
#define IDS_ALARM1                      21456
#define IDS_ALARM                       21457
#define IDS_ALARMDATE                   21600
#define IDS_ALARMDATE_COMPRESS          21601
#define IDS_ALARMDATE_COMPRESS2         21602
#define IDS_SELECT_TYPE1                21603
#define IDS_SELECT_TYPE2                21604
#define IDS_SELECT_TYPE3                21605
#define IDS_SELECT_TYPE4                21606
#define IDS_SELECT_TYPE5                21607
#define IDS_SELECT_TYPE6                21608
#define IDS_SELECT_TYPE7                21609
#define IDS_SELECT_TYPE8                21610
#define IDS_SELECT_FILE                 21627
#define IDS_SELECT_FILE_FILTER          21628
#define IDS_FILE_ERROR                  21629
#define IDS_TRENDDATE                   21800
#define IDS_RC_LANG                     22000
#define IDS_V11DATEFORMAT0              22001
#define IDS_V11DATEFORMAT1              22002
#define IDS_V11DATEFORMAT2              22003
#define IDS_V11DATEFORMAT3              22004
#define IDS_V11DATEFORMAT4              22005
#define IDS_V11DATEFORMAT5              22006
#define IDS_V11DATEFORMAT6              22007
#define IDS_V11DATEFORMAT7              22008
#define IDS_V11DATEFORMAT8              22009
#define IDS_V11DATEFORMAT9              22010
#define IDS_V11DATEFORMAT10             22011
#define IDS_V11DATEFORMAT11             22012
#define IDS_V11DATEFORMAT12             22013
#define IDS_V11DATEFORMAT13             22014
#define IDS_V11DATEFORMAT14             22015
#define IDS_V11DATEFORMAT15             22016
#define IDS_V11DATEFORMAT16             22017
#define IDS_V11DATEFORMAT17             22018
#define IDS_V11DATEFORMAT18             22019
#define IDS_V11DATEFORMAT19             22020
#define IDS_V11DATEFORMAT20             22021
#define IDS_V11DATEFORMAT21             22022
#define IDS_V11DATEFORMAT22             22023
#define IDS_V11DATEFORMAT23             22024
#define IDS_V11DATEFORMAT24             22025
#define IDS_V11DATEFORMAT25             22026
#define IDS_V11DATEFORMAT26             22027
#define IDS_V11DATEFORMAT_FORDISP0      22028
#define IDS_V11DATEFORMAT_FORDISP1      22029
#define IDS_V11DATEFORMAT_FORDISP2      22030
#define IDS_V11DATEFORMAT_FORDISP3      22031
#define IDS_V11DATEFORMAT_FORDISP4      22032
#define IDS_V11DATEFORMAT_FORDISP5      22033
#define IDS_V11DATEFORMAT_FORDISP6      22034
#define IDS_V11DATEFORMAT_FORDISP7      22035
#define IDS_V11DATEFORMAT_FORDISP8      22036
#define IDS_V11DATEFORMAT_FORDISP9      22037
#define IDS_V11DATEFORMAT_FORDISP10     22038
#define IDS_V11DATEFORMAT_FORDISP11     22039
#define IDS_V11DATEFORMAT_FORDISP12     22040
#define IDS_V11DATEFORMAT_FORDISP13     22041
#define IDS_V11DATEFORMAT_FORDISP14     22042
#define IDS_V11DATEFORMAT_FORDISP15     22043
#define IDS_V11DATEFORMAT_FORDISP16     22044
#define IDS_V11DATEFORMAT_FORDISP17     22045
#define IDS_V11DATEFORMAT_FORDISP18     22046
#define IDS_V11DATEFORMAT_FORDISP19     22047
#define IDS_V11DATEFORMAT_FORDISP20     22048
#define IDS_V11DATEFORMAT_FORDISP21     22049
#define IDS_V11DATEFORMAT_FORDISP22     22050
#define IDS_V11DATEFORMAT_FORDISP23     22051
#define IDS_V11DATEFORMAT_FORDISP24     22052
#define IDS_V11DATEFORMAT_FORDISP25     22053
#define IDS_V11DATEFORMAT_FORDISP26     22054
#define IDS_V11TIMEFORMAT0              22055
#define IDS_V11TIMEFORMAT1              22056
#define IDS_V11TIMEFORMAT2              22057
#define IDS_V11TIMEFORMAT3              22058
#define IDS_V11TIMEFORMAT4              22059
#define IDS_V11TIMEFORMAT5              22060
#define IDS_V11TIMEFORMAT6              22061
#define IDS_V11TIMEFORMAT7              22062
#define IDS_V11TIMEFORMAT_FORDISP0      22063
#define IDS_V11TIMEFORMAT_FORDISP1      22064
#define IDS_V11TIMEFORMAT_FORDISP2      22065
#define IDS_V11TIMEFORMAT_FORDISP3      22066
#define IDS_V11TIMEFORMAT_FORDISP4      22067
#define IDS_V11TIMEFORMAT_FORDISP5      22068
#define IDS_V11TIMEFORMAT_FORDISP6      22069
#define IDS_V11TIMEFORMAT_FORDISP7      22070
#define IDC_KBUTTON1                    31100
#define IDC_KKBUTTON01                  31100
#define IDC_KBUTTON2                    31101
#define IDC_KKBUTTON11                  31101
#define IDC_KBUTTON3                    31102
#define IDC_KKBUTTON21                  31102
#define IDC_KBUTTON4                    31103
#define IDC_KKBUTTON31                  31103
#define IDC_KBUTTON5                    31104
#define IDC_KKBUTTON41                  31104
#define IDC_KBUTTON6                    31105
#define IDC_KKBUTTON02                  31105
#define IDC_KBUTTON7                    31106
#define IDC_KKBUTTON12                  31106
#define IDC_KBUTTON8                    31107
#define IDC_KKBUTTON22                  31107
#define IDC_KBUTTON9                    31108
#define IDC_KKBUTTON32                  31108
#define IDC_KBUTTON0                    31109
#define IDC_KKBUTTON42                  31109
#define IDC_KBUTTON00                   31110
#define IDC_KKBUTTON03                  31110
#define IDC_KBUTTON01                   31111
#define IDC_KKBUTTON13                  31111
#define IDC_KBUTTON02                   31112
#define IDC_KKBUTTON23                  31112
#define IDC_KBUTTONQ                    31113
#define IDC_KKBUTTON33                  31113
#define IDC_KBUTTONW                    31114
#define IDC_KKBUTTON43                  31114
#define IDC_KBUTTONE                    31115
#define IDC_KKBUTTON04                  31115
#define IDC_KBUTTONR                    31116
#define IDC_KKBUTTON14                  31116
#define IDC_KBUTTONT                    31117
#define IDC_KKBUTTON24                  31117
#define IDC_KBUTTONY                    31118
#define IDC_KKBUTTON34                  31118
#define IDC_KBUTTONU                    31119
#define IDC_KKBUTTON44                  31119
#define IDC_KBUTTONI                    31120
#define IDC_KKBUTTON05                  31120
#define IDC_KBUTTONO                    31121
#define IDC_KKBUTTON15                  31121
#define IDC_KBUTTONP                    31122
#define IDC_KKBUTTON25                  31122
#define IDC_KBUTTON03                   31123
#define IDC_KKBUTTON35                  31123
#define IDC_KBUTTON04                   31124
#define IDC_KKBUTTON45                  31124
#define IDC_KBUTTONA                    31125
#define IDC_KKBUTTON06                  31125
#define IDC_KBUTTONS                    31126
#define IDC_KKBUTTON16                  31126
#define IDC_KBUTTOND                    31127
#define IDC_KKBUTTON26                  31127
#define IDC_KBUTTONF                    31128
#define IDC_KKBUTTON36                  31128
#define IDC_KBUTTONG                    31129
#define IDC_KKBUTTON46                  31129
#define IDC_KBUTTONH                    31130
#define IDC_KKBUTTON07                  31130
#define IDC_KBUTTONJ                    31131
#define IDC_KKBUTTON17                  31131
#define IDC_KBUTTONK                    31132
#define IDC_KKBUTTON27                  31132
#define IDC_KBUTTONL                    31133
#define IDC_KKBUTTON37                  31133
#define IDC_KBUTTON05                   31134
#define IDC_KKBUTTON47                  31134
#define IDC_KBUTTON06                   31135
#define IDC_KKBUTTON08                  31135
#define IDC_KBUTTON07                   31136
#define IDC_KKBUTTON18                  31136
#define IDC_KBUTTONZ                    31137
#define IDC_KKBUTTON28                  31137
#define IDC_KBUTTONX                    31138
#define IDC_KKBUTTON38                  31138
#define IDC_KBUTTONC                    31139
#define IDC_KKBUTTON48                  31139
#define IDC_KBUTTONV                    31140
#define IDC_KKBUTTON09                  31140
#define IDC_KBUTTONB                    31141
#define IDC_KKBUTTON19                  31141
#define IDC_KBUTTONN                    31142
#define IDC_KKBUTTON29                  31142
#define IDC_KBUTTONM                    31143
#define IDC_KKBUTTON39                  31143
#define IDC_KBUTTON08                   31144
#define IDC_KKBUTTON49                  31144
#define IDC_KBUTTON09                   31145
#define IDC_KKBUTTON10                  31145
#define IDC_KBUTTON10                   31146
#define IDC_KKBUTTON20                  31146
#define IDC_KBUTTON11                   31147
#define IDC_KKBUTTON30                  31147
#define IDC_KKBUTTON40                  31148
#define IDC_KKBUTTON50                  31149
/* ˆÈ‰ºƒVƒXƒeƒ€ƒƒjƒ…[ */
#define IDS_MSB_WARNING                 35001
#define IDS_MSB_CONFIRM                 35002
#define IDS_ININO_ADDMEM                35010
#define IDS_INIPROJ_CONF                35011
#define IDS_INIPROJ_RUN                 35012
#define IDS_INIPROJ_STEP                35013
#define IDS_INIPROJ_ERROR               35014
#define IDS_INIPROJ_ERRFR2              35015
#define IDS_INIPROJ_END                 35020
#define IDS_INIDLOG_CONF                35021
#define IDS_INIDLOG_RUN                 35022
#define IDS_INIDLOG_END                 35030
#define IDS_INIALOG_CONF                35031
#define IDS_SAVEALOG_CONF               35036
#define IDS_INIALOG_RUN                 35032
#define IDS_INIALOG_END                 35040
#define IDS_INITRND_CONF                35041
#define IDS_SAVETRND_CONF               35046
#define IDS_INITRND_RUN                 35042
#define IDS_INITRND_END                 35050
#define IDS_INIINPL_CONF                35051
#define IDS_SAVEINPL_CONF               35056
#define IDS_INIINPL_RUN                 35052
#define IDS_INIINPL_END                 35060
#define IDS_INIELOG_CONF                35061
#define IDS_INIELOG_END                 35062
#define IDS_SAVEEELOG_CONF              35066
#define IDS_INIELOG_RUN                 35063
#define IDS_INIHBHW_CONF                35071
#define IDS_INIHBHW_END                 35080
#define IDS_HWCHK_MEM_CONF              35101    // –¢Žg—p
#define IDS_HWCHK_MEM_OK                35102    // –¢Žg—p
#define IDS_HWCHK_MEM_NG                35103    // –¢Žg—p
#define IDS_HWCHK_MEM_ITM1              35104    // –¢Žg—p
#define IDS_HWCHK_MEM_ITM2              35105    // –¢Žg—p
#define IDS_HWCHK_MEM_ITM3              35106    // –¢Žg—p
#define IDS_HWCHK_MEM_ITM4              35107    // –¢Žg—p
#define IDS_HWCHK_MEM_ITM5              35108    // –¢Žg—p
#define IDS_HWCHK_MEM_ITM6              35109    // –¢Žg—p
#define IDS_HWCHK_MEM_ITM7              35110    // –¢Žg—p
#define IDS_HWCHK_BAT_OK                35121    // –¢Žg—p
#define IDS_HWCHK_BAT_NG                35122    // –¢Žg—p
#define IDS_WRITE_YESNO                 35140
#define IDS_CMUSET_WRT_END              35141
#define IDS_APTCFG_WRT_END              35142
#define IDS_PRJCFG_WRT_END              35143
#define IDS_PSWALT_WRT_END              35144
#define IDS_PSWALT_ERR_OLD              35145
#define IDS_PSWALT_ERR_CNF              35146
#define IDS_PSWALT_ALT_ERR              35147
#define IDS_PSWALT_ALT_OK               35148
#define IDS_PSWCFG_WRT_OK              	35149		// [NSV660]ƒpƒXƒ[ƒhÝ’è‘‚«ž‚Ý
#define IDS_NO_PROJECT                  35150
#define IDS_NO_PROJECTDAT               35151
#define IDS_CONTRAST_ERROR              35152
#define IDS_EXTPROG_ERROR               35153
#define IDS_VERFILE_ERROR               35154
#define IDS_VERSION_FORMAT              35155
#define IDS_IPADR_ERROR                 35156
#define IDS_CHG_SYSLANG                 35157
#define IDS_END_SYSLANG                 35158
#define IDS_SYSTEMLANG                  35159
#define IDS_VERSION_DATA                35160
#define IDS_USB_DEVERR                  35161
#define IDS_BUTTON_WRITE                35162
#define IDS_BUTTON_ENABLE               35163
#define IDS_BUTTON_DISABLE              35164
#define IDS_PSWALT_STRING               35165
#define IDS_PSWALT_SEL_CNF              35166
#define IDS_LANG_ERROR                  35167
//====================================================
// [NSV3 Porting] <new IDs for respective messages>
//====================================================
#ifdef _LINUX
#define IDS_VNC_MON_ERR					35168
#define IDS_VNC_OPE_ERR					35169
#define IDS_FTP_ERR						35170
#define IDS_PSWD_LESS_ERR				35171
#define IDS_PSWD_SAME_ERR				35172
#define IDS_VNC_SPACE_ERR_MON			35173
#define IDS_VNC_SPACE_ERR_OPE			35174
#define IDS_VNC_SPACE_ERR_FTP			35175

#define IDS_VNC_JAPCHAR_ERR_MON			35176
#define IDS_VNC_JAPCHAR_ERR_OPE			35177
#define IDS_VNC_JAPCHAR_ERR_FTP			35178

#endif
#define IDS_DMON_NO_WRT                 35200
#define IDS_DMON_WRT_RUN                35201
#define IDS_DMON_NO_2301                35202
#define IDS_DMON_NO_PLC                 35203
#define IDS_DMON_DEV_OVER               35204
#define IDS_DMON_MONONLY                35205
#define IDS_DMON_MONONLY2               35206
#define IDS_DMON_TITLE                  35210	/* ƒ^ƒCƒgƒ‹ */
#define IDS_DMON_SWITCHBOX              35211	/* SwitchBox */
#define IDS_DMON_CHGMODE                35219	/* SwitchBox */
#define IDS_DMON_SBXBITMON				35221	/* ƒrƒbƒgƒ‚ƒjƒ^ */
#define IDS_DMON_SBXWATCHMON			35222	/* ƒEƒHƒbƒ`ƒ‚ƒjƒ^ */
#define IDS_DMON_SWBOXERR				35271	/* SwitchBoxˆÚs•s‰Â */
#define IDS_DMON_SBTERR					35272	/* SBTƒtƒ@ƒCƒ‹ƒI[ƒvƒ“ˆÙí */
#define IDS_DMON_DMONBITCHG				35273	/* ƒXƒe[ƒ^ƒX•ÏXŠm”F */
#define IDS_DMON_ERRMES1				35281	/* ƒzƒXƒg–¼ */
#define IDS_DMON_ERRMES2				35282	/* ƒAƒhƒŒƒX */
#define IDS_DMON_ERRMES3				35283	/* MRES/SRES */
#define IDS_DMON_FINS_0                 35290	/* DevMon ‘—MˆÙí         */
#define IDS_DMON_FINS_1                 35291	/* DevMon Ý’èˆÙí         */
#define IDS_DMON_FINS_2                 35292	/* DevMon ƒ^ƒCƒ€ƒAƒEƒg     */
#define IDS_DMON_FINS_3                 35293	/* DevMon ‘‚«ž‚Ý•s‰Â     */
#define IDS_DMON_FINS_4                 35294	/* DevMon ƒAƒNƒZƒXˆÙí     */
#define IDS_DMON_FINS_5                 35295	/* DevMon ‚»‚Ì‘¼FinsƒGƒ‰[ */
#define IDS_DMON_FINS_6                 35296	/* DevMon ’ÊMÝ’è•sˆê’v   */
#define IDS_DMON_FINS_7                 35297	/* DevMon ŒÌá‰ðœŽ¸”s     */
#define IDS_DMON_FINS_8                 35298	/* DevMon SwitchBoxÝ’èˆÙí*/

#define IDS_VCAP_TITLE					35300	/* ƒ^ƒCƒgƒ‹ */
#define IDS_VCAP_NOBMP					35301	/* BMPƒf[ƒ^‚È‚µ */
#define IDS_VCAP_ZOOM1					35302	/* Šg‘åƒKƒCƒ_ƒ“ƒX1s–Ú */
#define IDS_VCAP_ZOOM2					35303	/* Šg‘åƒKƒCƒ_ƒ“ƒX2s–Ú */
#define IDS_VCAP_ZOOM3					35304	/* Šg‘åƒKƒCƒ_ƒ“ƒX3s–Ú */
#define IDS_VCAP_DELETE1				35305	/* íœƒKƒCƒ_ƒ“ƒX1s–Ú */
#define IDS_VCAP_DELETE2				35306	/* íœƒKƒCƒ_ƒ“ƒX2s–Ú */
#define IDS_VCAP_DELETE3				35307	/* íœƒKƒCƒ_ƒ“ƒX3s–Ú */
#define IDS_VCAP_DELETEMSG				35308	/* íœŠm”FƒƒbƒZ[ƒW */
#define IDS_VCAP_DELETEERROR			35309	/* íœƒGƒ‰[ƒƒbƒZ[ƒW */
#define IDS_VCAP_DATEFORMAT				35310	/* ƒ^ƒCƒ€ƒXƒ^ƒ“ƒv‚Ì“ú•tƒtƒH[ƒ}ƒbƒg */
#define IDS_VCAP_TIMEFORMAT				35314	/* ƒ^ƒCƒ€ƒXƒ^ƒ“ƒv‚ÌŽžƒtƒH[ƒ}ƒbƒg */
#define IDS_VCAP_NOCF					35315	/* ÒÓØ¶°ÄÞ–¢‘}“ü */
#define IDS_CF_DRIVE                    35322
#define IDS_CONFIRM_EXECTRANS           35323
#define IDS_PTMEMORY                    35800	/* PTƒƒ‚ƒŠ					*/
#define IDS_SETHOST                     35801	/* Š„•tÎ½Ä					*/
#define IDS_SETADDR                     35802	/* Š„•t±ÄÞÚ½				*/
#define IDS_RINGBUFF_ON                 35803
#define IDS_RINGBUFF_OFF                35804
#define IDS_ERR_NUMCHECK                35805
#define IDS_ERR_COM                     35806
#define IDS_FUNC_NAME1                  35900
#define IDS_FUNC_NAME2                  35901
#define IDS_FUNC_NAME3                  35902
#define IDS_TAB_INIT                    36000
#define IDS_TAB_PT                      36001
#define IDS_TAB_PROJECT                 36002
#define IDS_TAB_PASSWORD                36003
#define IDS_TAB_COMM                    36004
#define IDM_PROJECT                     40001
#define IDM_PAGE                        40002
#define IDM_EXIT                        40003
#define IDM_CURSOR_MODE                 40004
#define IDM_ABOUT                       40005
#define ID_BUTTON40007                  40007
#define IDM_TITLE                       40008
#define IDM_TOOLBAR                     40009
#define IDM_STATUSBAR                   40010
#define IDM_FULLSCREEN                  40011
#define IDM_MENUBAR                     40012
#define IDS_VERSION_SYSTEM              40014
#define IDM_TITLEBAR                    40015
#define IDS_VERSION_MB                  40015
#define IDS_VERSION_KB                  40016
#define IDS_MSG_TITLE_NS                40017
#define IDS_MSG_TITLE_INFO              40018
#define IDS_MSG_TITLE_CONFIRM           40019
#define IDM_CAPTION_MODE                40020
#define IDS_MSG_ERR_UNINSTALL           40020
#define IDS_MSG_LEVEL_ERR               40021
#define IDS_MEM_TRANS_TITLE				40025
#define IDS_MEM_TRANS_MSG				40026
#define IDS_MSG_NET_NODE_ERR			40027	/* 2007.04.17 [NSV672]’Ç‰Á*/
#define IDS_PTCFG_WRT_END2              40028	/* 2007.05.15 [NSV700] */


// Next default values for new objects
// 
#ifdef APSTUDIO_INVOKED
#ifndef APSTUDIO_READONLY_SYMBOLS
#define _APS_NEXT_RESOURCE_VALUE        127
#define _APS_NEXT_COMMAND_VALUE         40025
#define _APS_NEXT_CONTROL_VALUE         1070
#define _APS_NEXT_SYMED_VALUE           101
#endif
#endif
/****************************************************************************/
/*50001ˆÈ~‚Í“úE‰pASVGAEVGAEQVGA‹¤’Ê‚Æ‚·‚é */
/* ˆÈ‰º•”•i‚ÌƒAƒhƒŒƒX•\Ž¦ */
#define START_COMMON_ID					50001	/* ‹¤’ÊIDŠJŽn”Ô†			*/
#define IDS_CMDBTNR_CSV_PLC				50001	/* PBC [DBLK] CSV->PLC		*/
#define IDS_CMDBTNR_PLC_CSV				50002	/* PBC [DBLK] PLC->CSV		*/
#define IDS_CMDBTNR_DELREC				50003	/* PBC [DBLK] Record Delete	*/
#define IDS_CMDBTNR_CSV_PT				50004	/* PBC [DBLK] CSV->PT		*/
#define IDS_CMDBTNR_PT_CSV				50005	/* PBC [DBLK] PT->CSV		*/
#define IDS_CMDBTNR_PT_PLC				50006	/* PBC [DBLK] PT->PLC		*/
#define IDS_CMDBTNR_PLC_PT				50007	/* PBC [DBLK] PLC->PT		*/
#define IDS_CMDBTNR_COMMENT				50008	/* PBC [DBLK] Comment Read	*/

/****************************************************************************/
#define IDM_TRACE                       40021
#define IDM_TRACE_SET                   40022
#define IDM_TRACE_START                 40023
#define IDM_TRACE_STOP                  40024

#endif /* __NS_LOADSTRING_RES__ */
