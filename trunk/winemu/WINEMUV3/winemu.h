//////////////////////////////////////////////////////////////////////

/**

 * @file RKChina.h

 *

 * @brief	Window-NT ?G?~?????[?g??`\n

 *			?{?????AWindow ?G?~?????[?g???????`???W??????^l???\n

 * 

 * @note 

 * @(h) WINEMU.H        ver 1.0 ( '99.08.20 K.Hara)

 * @(h) WINEMU.H        ver 1.1 ( '00.07.29 S.Nakata) : 共通領域のｳｨﾝﾄﾞｳ管理関係見直し

 * @(h) WINEMU.H        ver 1.1 ( '00.10.10 s.nakamura) : nNowErrorBeep ERROR??BEEP???t???O???

 * @(h) WINEMU.H        ver 1.1 ( '00.10.24 s.nakamura) : nNowMsgBox MessageBoxW?\?????t???O???

 * @(s)

 *

 * @todo1				2006.6.20 [NSV7] ?f?[?^???W???[?????????`????

 *      

*/

//////////////////////////////////////////////////////////////////////



//===========================================================================

//	Handle management.

//===========================================================================

#ifndef __WINEMU_INCLUDED

#define	__WINEMU_INCLUDED



#if !defined(_STDIO_H)

#include <stdio.h>

#endif





#ifdef _OS9000



#if !defined(_SEMAPHORE_H)

#include <semaphore.h>

#endif



#ifndef _MAUI_H

#include <maui/maui.h>

#endif



#endif





#include <extfont.h>



#ifdef	_OS9000

#include <Video_API.h>

#endif /*OS9000*/



#include <string.h>



#define WIN_COLOR_BLACK 0

#define WIN_COLOR_MGREY 7

#define WIN_COLOR_DGREY 8

#define WIN_COLOR_BLUE  9

#define WIN_COLOR_WHITE 15



#define WIN_BACK_COLOR	  WIN_COLOR_MGREY

#define WIN_TITLE_COLOR	  1

#define WIN_TITLE_TXT_COLOR  WIN_COLOR_WHITE

#define WIN_BUTTON_COLOR  WIN_COLOR_MGREY

#define WIN_MSG_TXT_COLOR  WIN_COLOR_BLACK



#define MAX_SIGNALS			100				/* 00.12.14 ????????o?		*/

//---------------------------------------------------------------------------

#define	WEM_EXT_SEMAPHORE	".SEM"

#define	WEM_EXT_EVENT		".EVE"

#define	WEM_EXT_MUTEX		".MUT"

#define	WEM_EXT_FONT		".FNT"



#define	NAME_MAX	255



#ifndef	SUCCESS

#define	SUCCESS	0

#endif//SUCCESS



#define	 MBOX_NAME			"inta_mbx1" 	/*// ?f?[?^?E???W???[????C?x???g????~|?C???^?B*/

#define	 MBOX_MAX_CNT		300				/* MW????? 8/4 // ???[???{?b?N?X??i?[?l????b?Z?[?W????o?l?B*/



#define FONT_NAME_FINE			"Fine"

#define FONT_NAME_STANDARD		"Standard"

#define FONT_NAME_STANDARD_T	TEXT("Standard")

#define FONT_NAME_ROUGHT		"Rough"

#define FONT_NAME_FINE_MODE		2

#define FONT_NAME_STANDARD_MODE	1

#define FONT_NAME_ROUGHT_MODE	0



//---------------------------------------------------------------------------

typedef void (*MAUI_CALLBACK_C)(const void *msg);



//---------------------------------------------------------------------------

#define SIG_CODE_OFF	256

//enum tagMES_TIM_SIG {
	//MESSAGE_SIG = 256,		/* MESSAGE用  	 */
	//FRAME_TIMER_SIG,		/* FRAME_TIMER用 */
	//USER_TIMER_SIG,			/* USER_TIMER用  */
	//PAGE_TIMER_SIG,			/* PAGE_TIMER用  */
//};

#define	PAGE_TIMER_SIG_MAX (PAGE_TIMER_SIG+10)



//---------------------------------------------------------------------------

enum tagHTYPE {

	WEM_HT_SEMAPHORE = 1,			// semaphore

	WEM_HT_EVENT,					// event object

	WEM_HT_MUTEX,					// mutex object

	WEM_HT_PROCESS,					// process

	WEM_HT_THREAD,					// thread

	WEM_HT_FILE,					// file

	WEM_HT_HWND,					// Window Handle

	WEM_HT_FONT,					// font object

	WEM_HT_RC,						// ??? object

};



//---------------------------------------------------------------------------

// todo1.[NSV7] ?f?[?^???W???[???p?\????

typedef struct tagUNIRES {

	mh_com		*mh;				// ?????????

	void 		*pmod;				// ???????????

} UNIRES;

typedef UNIRES *	PUNIRES;



//---------------------------------------------------------------------------

//---------------------------------------------------------------------------

// handle descriptor of part of local memory

// Ver4 ?t?H???g???\?????X(S_UNICODE_LINK??UNIFONT)

typedef struct tagEMU_HANDLE {

	int			type;				// ?????????

	char		szName[NAME_MAX+1];	// ??????

	union {

		event_id	event;			// ????l??ID

		UNIFONT 	font;			// UNICODE ??j?????

		HWND	    hWnd;			// OS9????????

		UNIRES		datamod;		// ?????????

	} loc;

} EMU_HANDLE;

typedef EMU_HANDLE *	PEMU_HANDLE;



//---------------------------------------------------------------------------

// ?f?[?^???W???[???p?\????

#define PANEL_RUN_GLOBAL_DATA_NAME 	"PANEL_RUN_GLOBAL"

#define COMMON_DATA_NAME			"WINMGR_COMMON"

#define CM_GLOBALS_DATA_NAME		"CM_GLOBALS"

#define SB_GLOBALS_DATA_NAME		"SB_GLOBALS"

#define SW_GLOBALS_DATA_NAME		"SW_GLOBALS"

#define C200H_GLOBALS_DATA_NAME		"C200H_GLOBALS"		/* 00/09/26 add */

#define C200H_RETBUF_DATA_NAME 		"CM_RETBUF"			/* 00/09/27 add */



/// [NSV670] ??????/????????p?????????

#define NS_RC_PATH				"/fr0/font"



#define LD_M_TO_W_FILE_NAME		"/fr0/font/%s.bin"

#define NS_M_TO_W_ASC_FN		"NS_M_TO_W_ASC"

#define NS_M_TO_W_Latin1_FN		"NS_M_TO_W_Latin1"

#define NS_M_TO_W_FN			"NS_M_TO_W"

#define NS_W_TO_M_FN 			"NS_W_TO_M"

#define NS_W_TO_M_Latin1_FN 	"NS_W_TO_M_Latin1"



#define NS_M_TO_W_CH_FN 		"NS_M_TO_W_CH"

#define NS_W_TO_M_CH_FN 		"NS_W_TO_M_CH"

#define NS_W_TO_M_CH_Latin1_FN "NS_W_TO_M_CH_Latin1"



#define NS_M_TO_W_TW_FN 		"NS_M_TO_W_TW"

#define NS_W_TO_M_TW_FN 		"NS_W_TO_M_TW"



// [NSV670] ?????????p??

#define LD_RESOUCE_FILE_NAME	"%s/RC_%01d.gz"	///< ???\?[?X?t?@?C???????p

#define RESOUCE_FILE_NAME 		"RC_%01d.dat"	///< ???\?[?X?t?@?C???????p

#define RESOUCE_FILE_JPN 		"RC_JP.dat"		///<	???{???\?[?X?t?@?C??

#define RESOUCE_FILE_ENG 		"RC_en_us.dat"	///<	?p???\?[?X?t?@?C??

#define	RESOUCE_FILE_CHN 		"RC_China.dat"	///<	???????\?[?X?t?@?C??



#define PANEL_RUN_PIPE_NAME  		"/pipe/run_param"



// 00/07/29 add by Naka (S) : ??v??????????U??e?[?u???C??

#define	MAX_WINMGR_BASE				1		// WINﾏﾈｰｼﾞｬ最大ｳｨﾝﾄﾞｳ個数
#define	MAX_WIN_BASE				1		// 子画面親ｳｨﾝﾄﾞｳ最大ｳｨﾝﾄﾞｳ個数
#define	MAX_CHILD_WIN				3		// 子画面最大ｳｨﾝﾄﾞｳ個数
#define	MAX_KEY_WIN					2		// TenKey?AFullKey最大ｳｨﾝﾄﾞｳ個数
#define	MAX_MSG_WIN					10		// ?????BOX最大ｳｨﾝﾄﾞｳ個数		// 00.9.8 K.Konomi ????MsgBox???
#define	MAX_POP_MENU				1		// PopUp選択最大ｳｨﾝﾄﾞｳ個数
#define	MAX_SYS_DLG					1		// ｼｽﾃﾑﾀﾞｲｱﾛｸﾞ最大ｳｨﾝﾄﾞｳ個数

#define MAX_CHILD					(MAX_WIN_BASE+MAX_CHILD_WIN+MAX_KEY_WIN+MAX_MSG_WIN+MAX_POP_MENU+MAX_SYS_DLG)



#define	TKEY_WIN_NO					4		// TenKey??????p?z??C?u

#define	FKEY_WIN_NO					5		// FullKey??????p?z??C?u

#define	MSG_WIN_NO					8		// ?????BOX?o?????z??C?u		// 00.9.8 K.Konomi ????MsgBox???

#define	POP_MENU_NO					6		// PopUp?I???o?????z??C?u		// 00.9.8 K.Konomi ????MsgBox???

#define	SYS_DLG_NO					7		// ?????????o?????z??C?u		// 00.9.8 K.Konomi ????MsgBox???

// 00/08/13 add by Naka (S)

#define	ROOT_WIN_NO					9		// Root??????p?z??C?u		not used

// 00/08/13 add by Naka (E)



// ???????????N 2003.5.9

#define	STR_SERIALA_NO				17		// SerialA????

#define	STR_SERIALB_NO				18		// SerialB????



#define	PT_MEM_NO					5019		// PT??????(00/10/03???)

#define	FROM_ID_NO					5020		// ?{??     (01/08/16???)

#define	CF_ID_NO					5021		// CF       (01/08/16???)



#define WINDISP_OFF					0		// ?q???\?????OFF

#define WINDISP_ON					1		// ?q???\?????ON

#define	APP_NAME_MAX				32		// ?A?v????

// 00/07/29 add by Naka (E) : ??v??????????U??e?[?u???C??

// 00.9.4 K.Konomi(S)

#define TOUCH_ON_EVENT_SET			1		// uiEventChkTbl[]??l???Z?b?g

#define TOUCH_ON_EVENT_POST			2		// uiEventChkTbl[]??l??Post????K?v????

// 00.9.4 K.Konomi(E)



/* 00/09/23 add by naka(S) */

#define DEFAULT_TREND_DATA_LOAD		0x01	// ﾃﾞﾌｧﾙﾄﾄﾚﾝﾄﾞﾃﾞｰﾀﾛｰﾄﾞ

#define ALARM_DATA_LOAD				0x02	// ???????

/* 00/09/23 add by naka(E) */



/* 2001.12.15 LoadString??A??? =========================================== */

#define TIME_INSTANCE				101		// ?????p???????

#define SYSTEM_INSTANCE				201		// ????p???????

#define FGWCOM_INSTANCE				301		// FGW??M?p???????



#define SYS_LANG_NUM_V6				2		// ?V?X?e?????? [NSV700]V7?????A????2

#define SYS_LANG_NUM_V1				8		// ?V?X?e?????? [NSV700]V1ﾊｰﾄﾞも銘板数8

#define SYS_LANG_NUM_V2				8		// ?V?X?e?????? [NSV700]V2ﾊｰﾄﾞ以降は、銘板数8

#define LANG_JPN					0		// ?????? - ???{??

#define LANG_ENG					1		// ?????? - ?p??

#define LANG_CHN					6		/* ?????? - ??????(??"?)*/

#define LANG_TAW					7		/* ?????? - ??????(??"?)*/



#define	TIMEFORMAT					27		// ????t?H?[?}?b?g??

#define	CNT_DATETIME				55		// ?????t?H?[?}?b?g

#define	MAX_SYSMSG_STR				22		// ???b?Z?[?W?{?b?N?X

#define	MAX_FINSCOMMSG_STR			12		// ?N????A

/* 2001.12.15 LoadString??A??? =========================================== */



/* ﾊﾞｯｸﾗｲﾄ制御情報 */

#define LIGHTOFF_DELAY				3		// ????d??????????



/* 2001.09.27 add by S.Nakata : SONY?????s??????No10??? */

#define	NO_DIALOG		-1



//---------------------------------------------------------------------------

// ?G???[??`

//---------------------------------------------------------------------------

#define FINS_SEND_ERROR1		0x100	// FisnSendData????G???[ /* 01/11/05 add by nakata */

#define FINS_SEND_ERROR2		0x200	// FisnSendData????G???[ /* 01/11/05 add by nakata */



//---------------------------------------------------------------------------

// 00/08/05 add by naka (S) : CallBack関数へのユーザーデータ領域定義

typedef struct tagUser_Data {

	HWND		hWnd;					// ?E?B???h?E?n???h??

	UINT 		message;				// ?E?B???h?E???b?Z?[?W

	WPARAM		wParam;					// WORD ?p?????[?^???b?Z?[?W

	LPARAM		lParam;					// LONG ?p?????[?^???b?Z?[?W

} USER_DATA;

typedef USER_DATA *	PUSER_DATA;

// 00/08/05 add by naka (E)



typedef struct tagChild_Data {

// 00/07/29 add by Naka (S) : ??v??????????U??e?[?u???C??

	SHORT	    nstatus;				// 画面ｽﾃｰﾀｽ　0:???\??/1:?\????

	PEMU_HANDLE	hObject;				// ?n???h??

	WNDCLASSW	child_wc;				// ?q?E?B???h?E?N???X??`

// 00/07/29 add by Naka (E)

	HWND		child_hwnd;				// ?q?E?B???h?E?n???h??

	LPCWSTR 	lpString;				// ?E?B???h?E?^?C?g??

	TCHAR		szAppName[APP_NAME_MAX];// ?????????

	VOID 		*user_data;				// CallBack?????~p?????[?^?g?p??????p

	VOID		*pTemp;					// ???????????

} CHILD_DATA;

typedef CHILD_DATA *	PCHILD_DATA;



//------------------------------------------------------------------------------

typedef class tagCOMMON_DATA {

private:

	DWORD	    StyleMsg;				/* ?N??Window?X?^?C?? 	*/

	WIN_ID 		root_mgr;				// WINMGR ??????ID

	GFX_DIMEN   win_titleh;				// ???^?C?g??????

	GFX_DIMEN   mgr_width;				// ???o?

	GFX_DIMEN	mgr_height;				// ???o???

	MSG_MBOX_ID mgr_mbox;				/* Mailbox ID 			*/

	UINT		nLinkCount;				// ????

	UINT		root_wc_cnt;			// ?e?E?B???h?E?N???X??`??		// 00/07/29 add by Naka : ??v??????????U??e?[?u???C??

	WNDCLASSW	root_wc;				// ?e?E?B???h?E?N???X??`

	UINT		child_wc_cnt;			// ?q?E?B???h?E?N???X??`??

	ULONG		ulNextCell;				// ???~Z???????				// 00/08/05 add by Naka : ?\?p???????

	VOID        *pprwNextCell;			// ?\??PPRWGLOBAL?~|?C???^?[	// 00/08/05 add by Naka : ?\?p???????

	PEMU_HANDLE	hObject;				// ?e?G?~?????[?g?n???h??		// 00/07/29 add by Naka : ??v??????????U??e?[?u???C??

	HWND		root_hwnd;				// ?e?E?B???h?E?n???h??

	UINT		child_cnt;				// ?q?E?B???h?E??

	CHILD_DATA	Child_Data[MAX_CHILD];	// ?q?E?B???h?E???

	FILE		*fpipe;					// ???b?Z?[?W?p?????[?^?p?p?C?v?n???h??

	SHORT		nParaCount;				// ????p?????[?^?i?[??

	WPARAM		wParam;					// WORD ?p?????[?^???b?Z?[?W

	LPARAM		lParam;					// LONG ?p?????[?^???b?Z?[?W



	CHAR		now_sig_arr[5];			// ?V?O?i???U??e?[?u??(MESSAGE_SIG,FRAME_TIMER_SIG,USER_TIMER_SIG,PAGE_TIMER_SIG,?\??)



	SHORT		nSysMenuFlag;			// ?V?X?e?????j???[?N????=1		// 00/08/05 add by Naka : ?V?X?e?????j???[?A?o?????t???O

	SHORT		nBackPage;				// ?A???y?[?W????i?V?X?e?????p?j

	SHORT		nNowPage;				// ?A??y?[?W????i?V?X?e?????p?j



	SHORT		nNowError1;				// ?G???[?P

	SHORT		nNowError2;				// ?G???[?Q

	void*		pNowError;				// ?G???[(?ep?I??g?p?l??????A?|?C???^???????B)

	SHORT		nCommFlag1;				// ??M?p1(1:?v???R??)

	SHORT		nCommFlag2;				// ??M?p2

	SHORT	    nPageFlag;				/* ?y?[?W??????t???O */

	SHORT	    nSysStyle;				/* ?V?X?e?????j???[?N???X?^?C?? 0:???/1:popup	*/

	RECT 		rErea;					// ??`?G???A

										// .left .top .right .bottom

	time_t 		StartTime ;				///< ????N??????

										///< fScreenSaver=1のときｽｸﾘｰﾝｾｰﾊﾞの監視開始時間として使用する

	BOOL 		fTouchSound ;			// ?????

	int 		fScreenSaver ;			///< ???????

										/// fScreenSaver??A?????????????B????????????s???A???^?ASB/SW???????(PNLCommTimerProc)

										/// ??fScreenSaver???????StartTime?????o??????????s?????B

										/// fScreenSaver?t???O?"????l

										/// ?O?F?X?N???[???Z?[?o???g?p?????

										/// ?P?F?X?N???[???Z?[?o???g?p????B?D????(StartTime?????o???????D??j

										/// ?Q?F?X?N???[???Z?[?o???g?p????B?X?N???[???Z?[?o???i???????????D????????j

	long 		lScreenSavrTime ;		// ???????N??????

	SHORT 		nBuzzer ;				// ?????

	BOOL    	fAutoRevert;			// ???????A?i0/1?j



	PVOID       pSBSW;					// $SB/$SW?D??p?|?C???^?[

	PVOID		pTemp1;					// ???[?N?|?C???^?[?P

	PVOID		pTemp2;					// ???[?N?|?C???^?[?Q



	short 		nNowStn;				//	Port

	short		nNowCmd1;				//	Fins?R?}???h?^?C?v

	short		nNowCmd2;				//	Fins?R?}???h?^?C?v



	BOOL		fErrorReadIPP;			// KIMURA 2000/08/10 IPP??????????



	short 		nNowi32Value;			// ????~C?x???g???????

	short 		nDlgFlag;				// 00/08/30 Jiang ???t?^???????p?_?C?A???O?p	 00.11.2 K.Konomi B0,B1?????t??

	short 		bEndFlag;				// 00/08/30 Jiang ???t?^???????p?_?C?A???O?p

	short 		nMacroProjectLoad;		// 00/10/12 S.Nakata ??????????????s?p(0:不可／１：可)

	short 		nLoadDefaultTrend;		// 00/09/23 S.Nakata ﾃﾞﾌｧﾙﾄﾄﾚﾝﾄﾞﾌｧｲﾙﾛｰﾄﾞ？(=0x01:ﾃﾞﾌｫﾙﾄﾌｧｲﾙﾛｰﾄﾞ中)

										// 0x02=?????????A???

	TIMESTAMP 	tsNow;

	TIMESTAMP  	tsLast;

	BOOL 		bRtnFlag;



	UINT		uiEventChkTbl[4];		// 00.9.4 K.Konomi ?^?b?`?I?t?????p???? [0]:flag [1]:x [2]:y [3]:window handle



	short		nModalParentID;			// 00.9.11 K.Konomi system modal dialog?????window ID(pprwGlobalTb[n])

	RECT		invalidateRect;			// 00.9.20 K.Konomi InvalidateRect()?l??`?w??p

	RECT		invalidateRect2;		// 00.9.20 K.Konomi InvalidateRect()?l??`?w??p

	short		invalidateRectFlag;		// 00.9.20 K.Konomi InvalidateRect()?l??`?w??pFlag

	short		PageChangePostedFlag;	// 00.9.21 K.Konomi PageChange message??Post?????Mainが受け取るまでの間ON



	USER_DATA   *pUserBuf;				// 00.9,26 K.Konomi PostMessage??wParam,lParam?p?~o?b?t?@



	HWND		hWnd4MoveMsgBox;		// 00.10.2 K.Konomi MsgBox????p?~n???h??



	short		nNowErrorBeep;			// 00.10.10 s.nakamura ERROR??BEEP???t???O

	short		nNowMsgBox;				// 00.10.24 s.nakamura MessageBoxW?\?????t???O

	short		nLockMsgExpose;			// 00.11.21 K.Konomi Page?????????Popup????Close???WM_PAINT??r`????????????

	short		nNoCheckStartInput;		// 00.11.23 K.Konomi SetFocus????2?_?????`?F?b?N???????

	short		nNoMoveMsgBox;			// 00.12.6 K.Konomi MsgBox?????~?t???O



										// ??~?AVersion1.10?p????

	WORD		wSB_12;					// 01.05.20 T.Shimizu ?u?U?[?pSB保持領域（連続）

	WORD		wSB_13;					// 01.05.20 T.Shimizu ?u?U?[?pSB保持領域（単音）

	WORD		wSB_14;					// 01.05.20 T.Shimizu ?u?U?[?pSB保持領域（長音）



										// ??~?AVersion2.00?p????

	short		nVideoBoard;			// 01.07.24 T.Shimizu ?r?f?I?{?[?h?????L??

	void		*VideoInfo;				// 01.07.24 T.Shimizu ?r?f?I???\????p?|?C???^

	short		nVideoCapture;			// 01.07.24 T.Shimizu ?r?f?I?L???v?`???[??

	short		nShiftFlg;				// 01.07.24 T.Shimizu ???o????????SHIFT?t???O



	short		nSysLangCnt;			// 01.12.14 T.Shimizu ?V?X?e??????   (System.ini??LangNum)

	short		nSysLangType;			// 01.12.14 T.Shimizu ?V?X?e???????? (0:Jpn, 1:Eng, ...)



										// ??~?AVersion2.00?i?????P?p????

	short 		nWaitMsgbox;			// 02.01.16 S.Nakata ?????BOX?\????@?p??? (0:???, 1:??@??)

	WPARAM 		nWaitMsgboxuParam;		// 02.01.16 S.Nakata ?????BOX?\????@?p?????1

	LPARAM 		nWaitMsgboxlParam;		// 02.01.16 S.Nakata ?????BOX?\????@?p?????2



	short 		nInitMsgbox;			// 02.02.07 T.Shimizu ?N???????b?Z?[?W?{?b?N?X?\?????t???O



										// ???\???P2?p????

	short 		nErrToSysMenu;			// 02.02.25 T.Shimizu ?G???[????V?X?e?????j???[??s



	short		nSysCaptureSet;			// 02.10.02 $SB24????r?f?I?L???v?`????????@

										//			(-1:???{??????A0:??~?A1:?X?V)

	short		nSysCaptureStat;		// 02.10.02 $SB24????r?f?I?L???v?`?????



										// Ver4 ?s?????

	HWND		hWndEnter;				// 03.02.14 ?L?[???M?????????????Z?b?g

	short		nPostOff;				// 03.02.17 ON?????????????\??????????OFF???M?p

	HWND		hWndVkey;				// 03.03.26 ???z???????Enter??ON?c?????p



										// Ver5???

	int 		fScreenSaverType;		///< ini??????????(????d???????????g?p)

	char		cResolution;			///< ???T?C?Y(S=SVGA, V=VGA, Q=QVGA)

	

										///< Ver6???

	int			nExitCode;				///< ?I???R?[?hPostQuitMessage()関数でｾｯﾄされる

	u_int32		done;					///< ?????I???t???O(0:??????????/1:?????????I??)

	short		nTransBackPage;			///< ?]???J?n???A???y?[?W???(?]????????A??????????????p)



	WIN_ID		drag_win ;				///< ????????????pWIN-ID(??NULL:???????WindowsID)

	int			nDragOn ;				///< ?o???????????????????????(0:??????/1:?o?/2:?????)

	int			nPopTouchCnt;			///< ?????????p????????

	int			nCmdTouchCnt;			///< ???????????????p????????

	int			nMenuTouchCnt;			///< ???????????p????????

	int			nMsgTouchCnt;			///< ??????????p????????

	int			nSysTouchCnt;			///< ???????????p????????

	BOOL		nCornerSelect[4];		///< 4?????????(0:OFF/1:ON)

	short		nReqSysMenu;			///< ?????????????v?????

	HINSTANCE 	hInstanceMtoW[3];		///< [NSV670] ﾏﾙﾁﾊﾞｲﾄ→ﾕﾆｺｰﾄﾞ変換ﾃｰﾌﾞﾙ用ｲﾝｽﾀﾝｽﾊﾝﾄﾞﾙ

	HINSTANCE 	hInstanceWtoM[3];		///< [NSV670] ﾕﾆｺｰﾄﾞ→ﾏﾙﾁﾊﾞｲﾄ変換ﾃｰﾌﾞﾙ用ｲﾝｽﾀﾝｽﾊﾝﾄﾞﾙ

	HINSTANCE 	hInstanceRC;			///< [NSV670] ??????p?????????



										// Ver8 EIP?^?O??M???

	int			tagCheckMessageDisp;	///< PLC??NS?N^?O??RevisionID????????A???b?Z?[?W?\?????A???A??????J?n??????~t???O?B?i0?F?\???????/1?F?\??????j
//=============================================
//[NSV3 Porting]
//Added for window creation handle
//=============================================
#ifdef _LINUX
	bool		bWinCreate;
#endif/*_LINUX*/
//===================================================
//[NSV3 Porting]
// The flags are used to handle the endianness issue
// related to SAP data, while inputing value from SAP
// SAP Keboard to StringIO and NumIO
// seting bSapSwapCtrl = 1 when there is user keyboard popup with 
//						command button as key(OnEvent.cpp of cmd button)
//						where SAP keyboard is user popup
//						= 0 when there is user keyboard popup with
//						   multifunction buttons (MBLKey.cpp of multifuction button)
// blongSwapFlag 	= 1 No swapping to be done on Long PNLWriteaddres function in Write.cpp file
//					= 0 Swapping to be done on Long PNLWriteaddres function in Write.cpp file

//===================================================
#ifdef _LINUX
	bool		bSapSwapCtrl;
	bool		bSapSwapFlag;
	bool		blongSwapFlag;

#endif

public:
//===========================================================
// [NSV3 Porting] Functios use to hanlde SAP endianess issue
// while inputing to stringIO and numIO through SAP keyboard
//===========================================================
#ifdef _LINUX
	void setsapswapFlag(bool flag){
		bSapSwapFlag = flag;
	}

	bool getsapswapFlag(){
		return bSapSwapFlag;
	}
	void setsapswapCtrl(bool val)
	{
		bSapSwapCtrl = val;
	}

	bool getsapswapCtrl(){
		return bSapSwapCtrl;
	}

	void setlongswapFlag(bool flag){
		blongSwapFlag = flag;
	}

	bool getlongswapFlag(){
		return blongSwapFlag;
	}


#endif

unsigned short getpwFlag()
	{
		return pwFlag;
	}

	void setpwFlag(unsigned short flag)
	{
		pwFlag = flag;
	}

	tagCOMMON_DATA() {
		memset(this, 0, sizeof(*this));
	}

	void setStyleMsg(DWORD _StyleMsg) {

		StyleMsg = _StyleMsg;

	}

	DWORD getStyleMsg() const {

		return StyleMsg;

	}



	void setroot_mgr(WIN_ID _root_mgr) {

		root_mgr = _root_mgr;

	}

	WIN_ID getroot_mgr() const {

		return root_mgr;

	}



	void setwin_titleh(GFX_DIMEN _win_titleh) {

		win_titleh = _win_titleh;

	}

	GFX_DIMEN getwin_titleh() const {

		return win_titleh;

	}



	void setmgr_width(GFX_DIMEN _mgr_width) {

		mgr_width = _mgr_width;

	}

	GFX_DIMEN getmgr_width() const {

		return mgr_width;

	}



	void setmgr_height(GFX_DIMEN _mgr_height) {

		mgr_height = _mgr_height;

	}

	GFX_DIMEN getmgr_height() const {

		return mgr_height;

	}



	void setmgr_mbox(MSG_MBOX_ID _mgr_mbox) {

		mgr_mbox = _mgr_mbox;

	}

	MSG_MBOX_ID getmgr_mbox() const {

		return mgr_mbox;

	}



	void setnLinkCount(UINT _nLinkCount) {

		nLinkCount = _nLinkCount;

	}

	UINT getnLinkCount() const {

		return nLinkCount;

	}



	void setroot_wc_cnt(UINT _root_wc_cnt) {

		root_wc_cnt = _root_wc_cnt;

	}

	UINT getroot_wc_cnt() const {

		return root_wc_cnt;

	}



	void setroot_wc(WNDCLASSW _root_wc) {

		root_wc = _root_wc;

	}

	WNDCLASSW getroot_wc() const {

		return root_wc;

	}

	WNDCLASSW *getproot_wc() {

		return &root_wc;

	}

	void *copyroot_wcpointer(const WNDCLASSA *wc) {

		return memcpy( &root_wc, wc, sizeof(WNDCLASSA));

	}

	void *copyroot_wcpointer(const WNDCLASSW *wc) {

		return memcpy( &root_wc, wc, sizeof(WNDCLASSW));

	}



	void setchild_wc_cnt(UINT _child_wc_cnt) {

		child_wc_cnt = _child_wc_cnt;

	}

	UINT getchild_wc_cnt() const {

		return child_wc_cnt;

	}

	UINT incrementchild_wc_cnt() {

		return child_wc_cnt++;

	}

	UINT decrementchild_wc_cnt() {

		return child_wc_cnt--;

	}



	void setulNextCell(ULONG _ulNextCell) {

		ulNextCell = _ulNextCell;

	}

	ULONG getulNextCell() const {

		return ulNextCell;

	}



	void setpprwNextCell(VOID *_pprwNextCell) {

		pprwNextCell = _pprwNextCell;

	}

	VOID *getpprwNextCell() const {

		return pprwNextCell;

	}



	void sethObject(PEMU_HANDLE _hObject) {

		hObject = _hObject;

	}

	PEMU_HANDLE gethObject() const {

		return hObject;

	}



	void setroot_hwnd(HWND _root_hwnd) {

		root_hwnd = _root_hwnd;

	}

	HWND getroot_hwnd() const {

		return root_hwnd;

	}



	void setchild_cnt(UINT _child_cnt) {

		child_cnt = _child_cnt;

	}

	UINT getchild_cnt() const {

		return child_cnt;

	}



	void setChild_Data(int num, CHILD_DATA _Child_Data) {

		Child_Data[num] = _Child_Data;

	}

	CHILD_DATA getChild_Data(int num) {

		return Child_Data[num];

	}

	CHILD_DATA *getChild_Dataaddr(int num) {

		return &Child_Data[num];

	}



	void setfpipe(FILE *_fpipe) {

		fpipe = _fpipe;

	}

	FILE *getfpipe() const {

		return fpipe;

	}



	void setnParaCount(SHORT _nParaCount) {

		nParaCount = _nParaCount;

	}

	SHORT getnParaCount() const {

		return nParaCount;

	}

	SHORT incrementnParaCount() {

		return nParaCount++;

	}

	SHORT decrementnParaCount() {

		return nParaCount--;

	}



	void setwParam(WPARAM _wParam) {

		wParam = _wParam;

	}

	WPARAM getwParam() const {

		return wParam;

	}



	void setlParam(LPARAM _lParam) {

		lParam = _lParam;

	}

	LPARAM getlParam() const {

		return lParam;

	}



	void setnow_sig_arr(int num, CHAR _now_sig_arr) {

		now_sig_arr[num] = _now_sig_arr;

	}

	CHAR getnow_sig_arr(int num) {

		return now_sig_arr[num];

	}

	void incrementnow_sig_arr(int num) {

		now_sig_arr[num]++;

	}

	void decrementnow_sig_arr(int num) {

		now_sig_arr[num]--;

	}

	void addnow_sig_arr(int num, int val) {

		now_sig_arr[num] += val;

	}



	void setnSysMenuFlag(SHORT _nSysMenuFlag) {

		nSysMenuFlag = _nSysMenuFlag;

	}

	SHORT getnSysMenuFlag() const {

		return nSysMenuFlag;

	}



	void setnBackPage(SHORT _nBackPage) {

		nBackPage = _nBackPage;

	}

	SHORT getnBackPage() const {

		return nBackPage;

	}



	void setnNowPage(SHORT _nNowPage) {

		nNowPage = _nNowPage;

	}

	SHORT getnNowPage() const {

		return nNowPage;

	}



	void setnNowError1(SHORT _nNowError1) {

		nNowError1 = _nNowError1;

	}

	SHORT getnNowError1() const {

		return nNowError1;

	}



	void setnNowError2(SHORT _nNowError2) {

		nNowError2 = _nNowError2;

	}

	SHORT getnNowError2() const {

		return nNowError2;

	}



	void setnNowResponseBufer(void* _pErr) {

		pNowError = _pErr;

	}

	void* getnNowResponseBufer() const {

		return pNowError;

	}



	void setnCommFlag1(SHORT _nCommFlag1) {

		nCommFlag1 = _nCommFlag1;

	}

	SHORT getnCommFlag1() const {

		return nCommFlag1;

	}



	void setnCommFlag2(SHORT _nCommFlag2) {

		nCommFlag2 = _nCommFlag2;

	}

	SHORT getnCommFlag2() const {

		return nCommFlag2;

	}



	void setnPageFlag(SHORT _nPageFlag) {

		nPageFlag = _nPageFlag;

	}

	SHORT getnPageFlag() const {

		return nPageFlag;

	}



	void setnSysStyle(SHORT _nSysStyle) {

		nSysStyle = _nSysStyle;

	}

	SHORT getnSysStyle() const {

		return nSysStyle;

	}



	void setrErea(RECT _rErea) { // RECT WINDEF.H

		rErea = _rErea;

	}

	RECT getrErea() const {

		return rErea;

	}

	RECT *getrEreaaddr() {

		return &rErea;

	}



	void setStartTime(time_t _StartTime) {

		StartTime = _StartTime;

	}

	time_t getStartTime() const {

		return StartTime;

	}

	time_t *getpStartTime() {

		return &StartTime;

	}



	void setfTouchSound(BOOL _fTouchSound) {

		fTouchSound = _fTouchSound;

	}

	BOOL getfTouchSound() const {

		return fTouchSound;

	}



	void setfScreenSaver(int _fScreenSaver) {

		fScreenSaver = _fScreenSaver;

	}

	int getfScreenSaver() const {

		return fScreenSaver;

	}



	void setlScreenSavrTime(long _lScreenSavrTime) {

		lScreenSavrTime = _lScreenSavrTime;

	}

	long getlScreenSavrTime() const {

		return lScreenSavrTime;

	}



	void setnBuzzer(SHORT _nBuzzer) {

		nBuzzer = _nBuzzer;

	}

	SHORT getnBuzzer() const {

		return nBuzzer;

	}



	void setfAutoRevert(BOOL _fAutoRevert) {

		fAutoRevert = _fAutoRevert;

	}

	BOOL getfAutoRevert() const {

		return fAutoRevert;

	}



	void setpSBSW(PVOID _pSBSW) {

		pSBSW = _pSBSW;

	}

	PVOID getpSBSW() const {

		return pSBSW;

	}



	void setpTemp1(PVOID _pTemp1) {

		pTemp1 = _pTemp1;

	}

	PVOID getpTemp1() const {

		return pTemp1;

	}



	void setpTemp2(PVOID _pTemp2) {

		pTemp2 = _pTemp2;

	}

	PVOID getpTemp2() const {

		return pTemp2;

	}



	void setnNowStn(short _nNowStn) {

		nNowStn = _nNowStn;

	}

	short getnNowStn() const {

		return nNowStn;

	}



	void setnNowCmd1(short _nNowCmd1) {

		nNowCmd1 = _nNowCmd1;

	}

	short getnNowCmd1() const {

		return nNowCmd1;

	}



	void setnNowCmd2(short _nNowCmd2) {

		nNowCmd2 = _nNowCmd2;

	}

	short getnNowCmd2() const {

		return nNowCmd2;

	}



	void setfErrorReadIPP(BOOL _fErrorReadIPP) {

		fErrorReadIPP = _fErrorReadIPP;

	}

	BOOL getfErrorReadIPP() const {

		return fErrorReadIPP;

	}



	void setnNowi32Value(short _nNowi32Value) {

		nNowi32Value = _nNowi32Value;

	}

	short getnNowi32Value() const {

		return nNowi32Value;

	}



	void setnDlgFlag(short _nDlgFlag) {

		nDlgFlag = _nDlgFlag;

	}

	short getnDlgFlag() const {

		return nDlgFlag;

	}



	void setbEndFlag(short _bEndFlag) {

		bEndFlag = _bEndFlag;

	}

	short getbEndFlag() const {

		return bEndFlag;

	}



	void setnMacroProjectLoad(short _nMacroProjectLoad) {

		nMacroProjectLoad = _nMacroProjectLoad;

	}

	short getnMacroProjectLoad() const {

		return nMacroProjectLoad;

	}



	void setnLoadDefaultTrend(short _nLoadDefaultTrend) {

		nLoadDefaultTrend = _nLoadDefaultTrend;

	}

	short getnLoadDefaultTrend() const {

		return nLoadDefaultTrend;

	}



	void settsNow(TIMESTAMP _tsNow) {

		tsNow = _tsNow;

	}

	TIMESTAMP gettsNow() const {

		return tsNow;

	}



	void settsLast(TIMESTAMP _tsLast) {

		tsLast = _tsLast;

	}

	TIMESTAMP gettsLast() const {

		return tsLast;

	}



	void setbRtnFlag(BOOL _bRtnFlag) {

		bRtnFlag = _bRtnFlag;

	}

	BOOL getbRtnFlag() const {

		return bRtnFlag;

	}



	void setuiEventChkTbl(int num, UINT _uiEventChkTbl) {

		uiEventChkTbl[num] = _uiEventChkTbl;

	}

	UINT getuiEventChkTbl(int num) {

		return uiEventChkTbl[num];

	}



	void setnModalParentID(short _nModalParentID) {

		nModalParentID = _nModalParentID;

	}

	short getnModalParentID() const {

		return nModalParentID;

	}



	void setinvalidateRect(RECT _invalidateRect) {

		invalidateRect = _invalidateRect;

	}

	RECT getinvalidateRect() const {

		return invalidateRect;

	}

	RECT *getinvalidateRectaddr() {

		return &invalidateRect;

	}

	void *copyinvalidateRectpointer(const RECT *lpRect) {

		return memcpy( &invalidateRect, lpRect, sizeof(RECT));

	}



	void setinvalidateRect2(RECT _invalidateRect2) {

		invalidateRect2 = _invalidateRect2;

	}

	RECT getinvalidateRect2() const {

		return invalidateRect2;

	}

	RECT *getinvalidateRectaddr2() {

		return &invalidateRect2;

	}

	void *copyinvalidateRect2pointer(const RECT *lpRect) {

		return memcpy( &invalidateRect2, lpRect, sizeof(RECT));

	}



	void setinvalidateRectFlag(short _invalidateRectFlag) {

		invalidateRectFlag = _invalidateRectFlag;

	}

	short getinvalidateRectFlag() const {

		return invalidateRectFlag;

	}



	void setPageChangePostedFlag(short _PageChangePostedFlag) {

		PageChangePostedFlag = _PageChangePostedFlag;

	}

	short getPageChangePostedFlag() const {

		return PageChangePostedFlag;

	}



	void setpUserBuf(USER_DATA *_pUserBuf) {

		pUserBuf = _pUserBuf;

	}

	USER_DATA *getpUserBuf() {

		return pUserBuf;

	}

	USER_DATA *getpUserBuf(int num) {

		return &pUserBuf[num];

	}

	void *copyUserBufpointer(int num1, int num2) {

		return memcpy( &pUserBuf[num1], &pUserBuf[num2], sizeof(USER_DATA));

	}

	void *copyUserBufpointer(int num, USER_DATA *user_data) {

		return memcpy( &pUserBuf[num], user_data, sizeof(USER_DATA));

	}

	void *clearpUserBuf() {

		return memset( pUserBuf, 0, MBOX_MAX_CNT * sizeof(USER_DATA));

	}



	void sethWnd4MoveMsgBox(HWND _hWnd4MoveMsgBox) {

		hWnd4MoveMsgBox = _hWnd4MoveMsgBox;

	}

	HWND gethWnd4MoveMsgBox() const {

		return hWnd4MoveMsgBox;

	}



	void setnNowErrorBeep(short _nNowErrorBeep) {

		nNowErrorBeep = _nNowErrorBeep;

	}

	short getnNowErrorBeep() const {

		return nNowErrorBeep;

	}



	void setnNowMsgBox(short _nNowMsgBox) {

		nNowMsgBox = _nNowMsgBox;

	}

	short getnNowMsgBox() const {

		return nNowMsgBox;

	}



	void setnLockMsgExpose(short _nLockMsgExpose) {

		nLockMsgExpose = _nLockMsgExpose;

	}

	short getnLockMsgExpose() const {

		return nLockMsgExpose;

	}



	void setnNoCheckStartInput(short _nNoCheckStartInput) {

		nNoCheckStartInput = _nNoCheckStartInput;

	}

	short getnNoCheckStartInput() const {

		return nNoCheckStartInput;

	}



	void setnNoMoveMsgBox(short _nNoMoveMsgBox) {

		nNoMoveMsgBox = _nNoMoveMsgBox;

	}

	short getnNoMoveMsgBox() const {

		return nNoMoveMsgBox;

	}



	void setwSB_12(WORD _wSB_12) {

		wSB_12 = _wSB_12;

	}

	WORD getwSB_12() const {

		return wSB_12;

	}



	void setwSB_13(WORD _wSB_13) {

		wSB_13 = _wSB_13;

	}

	WORD getwSB_13() const {

		return wSB_13;

	}



	void setwSB_14(WORD _wSB_14) {

		wSB_14 = _wSB_14;

	}

	WORD getwSB_14() const {

		return wSB_14;

	}



	void setnVideoBoard(short _nVideoBoard) {

		nVideoBoard = _nVideoBoard;

	}

	short getnVideoBoard() const {

		return nVideoBoard;

	}



	void setVideoInfo(void *_VideoInfo) {

		VideoInfo = _VideoInfo;

	}

	void *getVideoInfo() const {

		return VideoInfo;

	}

	void *copyVideoInfopointer(VIDEO_CAPT *_VideoInfo) const {

		return memcpy( VideoInfo, _VideoInfo, sizeof(VIDEO_CAPT) );

	}

	void *clearVideoInfo() {

		return memset( VideoInfo, 0x00, sizeof(VIDEO_CAPT) );

	}

	void setnVideoCapture(short _nVideoCapture) {

		nVideoCapture = _nVideoCapture;

	}

	short getnVideoCapture() const {

		return nVideoCapture;

	}



	void setnShiftFlg(short _nShiftFlg) {

		nShiftFlg = _nShiftFlg;

	}

	short getnShiftFlg() const {

		return nShiftFlg;

	}



	void setnSysLangCnt(short _nSysLangCnt) {

		nSysLangCnt = _nSysLangCnt;

	}

	short getnSysLangCnt() const {

		return nSysLangCnt;

	}



	void setnSysLangType(short _nSysLangType) {

		nSysLangType = _nSysLangType;

	}

	short getnSysLangType() const {

		return nSysLangType;

	}

	short *getpnSysLangType() {

		return &nSysLangType;

	}



	void setnWaitMsgbox(short _nWaitMsgbox) {

		nWaitMsgbox = _nWaitMsgbox;

	}

	short getnWaitMsgbox() const {

		return nWaitMsgbox;

	}



	void setnWaitMsgboxuParam(WPARAM _nWaitMsgboxuParam) {

		nWaitMsgboxuParam = _nWaitMsgboxuParam;

	}

	WPARAM getnWaitMsgboxuParam() const {

		return nWaitMsgboxuParam;

	}



	void setnWaitMsgboxlParam(LPARAM _nWaitMsgboxlParam) {

		nWaitMsgboxlParam = _nWaitMsgboxlParam;

	}

	LPARAM getnWaitMsgboxlParam() const {

		return nWaitMsgboxlParam;

	}



	void setnInitMsgbox(short _nInitMsgbox) {

		nInitMsgbox = _nInitMsgbox;

	}

	short getnInitMsgbox() const {

		return nInitMsgbox;

	}



	void setnErrToSysMenu(short _nErrToSysMenu) {

		nErrToSysMenu = _nErrToSysMenu;

	}

	short getnErrToSysMenu() const {

		return nErrToSysMenu;

	}



	void setnSysCaptureSet(short _nSysCaptureSet) {

		nSysCaptureSet = _nSysCaptureSet;

	}

	short getnSysCaptureSet() const {

		return nSysCaptureSet;

	}



	void setnSysCaptureStat(short _nSysCaptureStat) {

		nSysCaptureStat = _nSysCaptureStat;

	}

	short getnSysCaptureStat() const {

		return nSysCaptureStat;

	}



	HWND gethWndEnter() const {

		return hWndEnter;

	}

	void sethWndEnter(HWND _hWndEnter) {

		hWndEnter = _hWndEnter;

	}



	short getnPostOff() const {

		return nPostOff;

	}

	void setnPostOff(short _nPostOff) {

		nPostOff = _nPostOff;

	}



	HWND gethWndVkey() const {

		return hWndVkey;

	}

	void sethWndVkey(HWND _hWndVkey) {

		hWndVkey = _hWndVkey;

	}



	/* NSV5:?X?N???[???Z?[?o???@???^?? */

	void setfScreenSaverType(int nType) {

		fScreenSaverType = nType;

	}

	int getfScreenSaverType() const {

		return fScreenSaverType;

	}



	/* NSV5:???T?C?Y???^?? */

	void setcResolution(char cType) {

		cResolution = cType;

	}

	char getcResolution() const {

		return cResolution;

	}



	/* NSV6:?????I???t???O???^?? */

	void setDoneFlag(u_int32 nFlag) {

		done = nFlag;

	}

	u_int32 getDoneFlag() const {

		return done;

	}

	

	void setnExitCode(int nCode) {

		nExitCode = nCode;

	}

	int getnExitCode() const {

		return nExitCode;

	}



	void setnTransBackPage(short nPage) {

		nTransBackPage = nPage;

	}

	short getnTransBackPage() const {

		return nTransBackPage;

	}



	/* NSV6:????????A?t???O???^?? */

	void setdrag_win(WIN_ID id) {

		drag_win = id;

	}

	WIN_ID getdrag_win() const {

		return drag_win;

	}

	void setnDragOn(int no) {

		nDragOn = no;

	}

	int getnDragOn() const {

		return nDragOn;

	}

	void setnPopTouchCnt(int nCnt) {

		nPopTouchCnt = nCnt;

	}

	int getnPopTouchCnt() const {

		return nPopTouchCnt;

	}

	void setnCmdTouchCnt(int nCnt) {

		nCmdTouchCnt = nCnt;

	}

	int getnCmdTouchCnt() const {

		return nCmdTouchCnt;

	}

	void setnMenuTouchCnt(int nCnt) {

		nMenuTouchCnt = nCnt;

	}

	int getnMenuTouchCnt() const {

		return nMenuTouchCnt;

	}

	void setnMsgTouchCnt(int nCnt) {

		nMsgTouchCnt = nCnt;

	}

	int getnMsgTouchCnt() const {

		return nMsgTouchCnt;

	}

	void setnSysTouchCnt(int nCnt) {

		nSysTouchCnt = nCnt;

	}

	int getnSysTouchCnt() const {

		return nSysTouchCnt;

	}

	void setnCornerSelectTbl(int num, BOOL f) {

		nCornerSelect[num] = f;

	}

	BOOL getnCornerSelectTbl(int num) {

		return nCornerSelect[num];

	}



	void set_nReqSysMenu(short nFlg) {

		nReqSysMenu = nFlg;

	}

	int get_nReqSysMenu() const {

		return nReqSysMenu;

	}



	void set_hInstanceMtoW(int num, HINSTANCE hInstance) {

		hInstanceMtoW[num] = hInstance;

	}



	HINSTANCE get_hInstanceMtoW(int num) {

		return hInstanceMtoW[num] ;

	}



	void *get_hInstance_DataPoint(HINSTANCE hObject) {

		PEMU_HANDLE	pLom = NULL;

		if ( hObject == NULL ) {return NULL;}

		pLom = (PEMU_HANDLE)hObject;

		if( pLom->type==WEM_HT_FILE || pLom->type==WEM_HT_RC) {

			return pLom->loc.datamod.pmod;

		} else {

			return NULL;

		}

	}

	

	void set_hInstanceWtoM(int num, HINSTANCE hInstance) {

		hInstanceWtoM[num] = hInstance;

	}



	HINSTANCE get_hInstanceWtoM(int num) {

		return hInstanceWtoM[num] ;

	}



	/// ?????\?[?X??Get,Set

	void setresourceinstance(HINSTANCE instance) {

		hInstanceRC = instance;

	}

	HINSTANCE getresourceinstance() {

		return hInstanceRC;

	}



	/// V8 ?^?O???????A???b?Z?[?W?\??????/しないを決めるフラグを取得するための関数。

	int getTagCheckMode()

	{

		return tagCheckMessageDisp;

	}

	/// V8 ?^?O???????A???b?Z?[?W?\??????/しないを決めるフラグを設定するための関数。

	void setTagCheckMode(int mode)

	{

		tagCheckMessageDisp=mode;

	}
//=============================================
//[NSV3 Porting] : Added for window creation handle
//=============================================
#ifdef _LINUX
	void setWinCreateStatus(bool flag)
	{
		bWinCreate = flag;
	}

	bool getWinCreateStatus()
	{
		return bWinCreate;
	}
#endif/*_LINUX*/
} COMMON_DATA;

typedef COMMON_DATA *	PCOMMON_DATA;



//-----------------------------------

//	local function prototype define.

//-----------------------------------

PEMU_HANDLE CreateNamedHandle(char *pszName, int nType);

PEMU_HANDLE OpenNamedHandle(char *pszName, int nType);

void		GetNonameName(char *pName);



error_code text_get_wcs_width(GFX_DIMEN *ret_swidth, GFX_DIMEN ret_cwidth[],

  	                          TXT_CONTEXT_ID context,  TCHAR *string, size_t *max_chars);

short em_get_ucm_font_mode(TCHAR *pszFontName);

BOOL ChildDrawBorder(HWND  hwnd,DWORD dwStyle,GFX_POS x,GFX_POS y,GFX_DIMEN width,GFX_DIMEN height);



/*-----------------------------------*/

void strupr( char *buf );

void strlwr( char *buf );

/*-----------------------------------*/

char *FromPathCheck(const char *fname, int mode);

/*KIMURA 2001/12/19 FROM?`?F?b?N????? start */

char *MakeFromPath1(const char *fname, int mode);// /fr1 ?A?N?Z?X?p?~p?X????????

char *MakeFromPath2(const char *fname, int mode);// /fr2 ?A?N?Z?X?p?~p?X????????

/*KIMURA 2001/12/19 FROM?`?F?b?N????? end */

//char *SearchIPP( char *lpPath );



/* ???t?@?C??????(?V(prj)??(IPP)????????) */

char *SearchPrjFile( char *lpPath );

	

/*-----------------------------------*/

// 00/08/13 mod by naka (S)

BOOL WinEmuWriteParam( HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam, int nPos );

BOOL WinEmuReadParam ( HWND hWnd, UINT Msg, WPARAM *wpParam, LPARAM *lplParam);

// 00/08/13 mod by naka (E)





// 00/07/29 add by naka (S)

void MessageBoxWndProc(const WIN_MSG *message, void *user_data);

void PopupMenuWndProc(const WIN_MSG *message, void *user_data);

// 00/07/29 add by naka (E)



#endif//_WINEMU_INCLUDED



// 00/08/13 add by naka (S)

#define SET_EVNT_CVR 	500

// 00/08/13 add by naka (E)



/* for password dialog  00.11.2 K.Konomi ??? */

#define DIALOG_DISPLAYED	1		// dialog box ?\????

#define IN_DIALOG_FUNCTION	2		// dialog ??????s??



/* 2001.12.16 add by S.Nakata : ?_?C?A???O?\???m?F?p?????`??? */

#define CHK_ALL_DISP		1		/* ????A~E?B???h?E???\???m?F?i?x?[?X???j */

#define CHK_SYSDLG_DISP		2		/* ????n?????\???m?F */

#define CHK_POPUP_DISP		3		/* ?????????\???m?F */

#define CHK_MSGBOX_DISP		4		/* MSGBOX?\???m?F */



/* 2005.09.29 TrendProc?p?C?x???g?????`(??J:\Apt_SH4\TrendProc\Include\dlogrun.hにも定義があるので注意) */

#define DATALOGTASK_NAME	"DlogProc"		///< ?^?X?N???i?C?x???g???^?g?p????j



// 2003.06.17 NSV5 ??????????P

void SetPopupMenuStatus(HMENU hMenu, short nPopMenuColor, short nPopMenuSize, short nPopMenuBack, short nPopupMenuSeparate );



int CheckSystemDialog( short nmode );

void SystemDialogClose( short nmode );



// 2003.10.24 NSV6:?????I?????????

/*****************************************************************************/

/* ?f?[?^???W???[???A?N?Z?X???  RUN.H??????                               */

/*****************************************************************************/

void* LinkData2PanelRunGlobal( int* lpmode );

void UnLinkData2PanelRunGlobal( void );

void* LinkData2Common( int* lpmode );

void UnLinkData2Common( void );

void *LinkData2CmGlobals( int *lpmode );

void UnLinkData2CmGlobals(void);

void *LinkData2SBGlobals( int *lpmode );

void UnLinkData2SBGlobals(void);

void *LinkData2SWGlobals( int *lpmode );

void UnLinkData2SWGlobals(void);

void *LinkData2C200HGlobals( int *lpmode );

void UnLinkData2C200HGlobals(void);

void *LinkData2CMRetBufGlobals( int *lpmode, int nsize );

void UnLinkData2CMRetBufGlobals(void);

void LoadConvM_to_W( COMMON_DATA *wincmn, int nLangType ) ;

void UnLoadConvM_to_W( COMMON_DATA *wincmn ) ;



/*****************************************************************************/

/* ?v?????G?~?????[?g?I?????????                                            */

/*****************************************************************************/

int WinEmuTerm( void );



/*****************************************************************************/

/* ?v?????G?~?????[?g?E?B???h?E?????????                                  */

/*****************************************************************************/

int	PopupWindowCtrl(HWND hWnd, WIN_MSG_TYPE wtype,LPARAM lParam,LPARAM lParam2);

int	ModalWindowCtrl(HWND hWnd, WIN_MSG_TYPE wtype,LPARAM lParam,LPARAM lParam2);



/****************************************************************************/

/* ???????????															*/

/****************************************************************************/

void ChgDateTimeFormat( WORD wVersion );	/* ???????e?X??? */

HINSTANCE LoadMultLangResource( int nLangType ) ;

void UnLoadMultLangResource( HINSTANCE hInstance );

