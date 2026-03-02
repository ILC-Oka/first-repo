/*
	INTACORE for OS-9
		SH-4‚Ì\‘¢‘Ì‹«ŠE–â‘è‘Îôˆ—
		Windows\‘¢‘Ì(2Pack)‚ÌOS-9\‘¢‘Ì‚Ö‚ÌƒRƒ“ƒo[ƒg

	WinToOs9.h ( for IPSS2 )

*/

// C³—š—ð
// 2002.09.11 S.Nakata	ƒfƒoƒCƒXƒ‰ƒCƒuƒ‰ƒŠ—p’è‹`’Ç‰Á(V3.0)

#define SZ_PROJECT_FILE			65454

#define SZ_ADDRESS_NUM			12
#define SZ_PANEL_FRAME			50
#define SZ_PANEL_TABLE			14
#define SZ_PANEL_TABLE_USER		74
#define SZ_PANEL_USER			102
#define	SZ_PANEL_SHAPE			56
#define SZ_PANEL_DATA			78
#define SZ_PANEL_MESSAGE		1162
#define SZ_PANEL_MESSAGE_TABLE	206
#define SZ_PANEL_FILE			6

#define SZ_PANEL_ALARM			1162
#define SZ_PANEL_ALARM_ITEM		2068

#define SZ_PANEL_ALARM_V5		21162		///< SZ_PANEL_ALARM+4*3000¨[NSV6]*5000‚É•ÏX
											///< 13162¨21162
#define SZ_PANEL_ALARM_ITEM_V5	56			///< SZ_PANEL_ALARM_ITEM-(2*16*64)
#define SZ_PANEL_ALARM_ITEM_V660		4	/// [NSV700]
#define SZ_PANEL_ALARM_ITEM_V700		4	/// [NSV700]
#define SZ_PANEL_ALARM_ITEM_FILE_V710	2	/*[NSV710]2007.12.20 “ú–{“dŽYƒLƒ‡[ƒŠ‘Î‰ž*/
											/*Ì§²Ù‚Å‚Í1WORD‚¾‚ªAÒÓØã‚Å‚ÌV710’Ç‰Á•ª‚Í2WORD‚Ì‚½‚ß’ˆÓ*/

#define SZ_PANEL_FONT           72
#define SZ_PANEL_CAPTION1       82
#define SZ_PANEL_CAPTION2       76
#define SZ_PANEL_CAPTION3       78
#define SZ_PANEL_CAPTION4       104
#define SZ_PANEL_CAPTION5       88
#define SZ_PANEL_BUTTON1        364
#define SZ_PANEL_BUTTON2        354
#define SZ_PBW_POPMENU          140
#define SZ_PANEL_BUTTON3        346
#define SZ_PBC_POPMENU          132
#define SZ_PANEL_LAMP_BIT       236
#define SZ_PANEL_LAMP_WORD      344
#define SZ_PANEL_NUM            428
#define SZ_PANEL_STRING3        344
#define SZ_PANEL_LABEL2         214
#define SZ_PANEL_DATE           218
#define SZ_PANEL_TIME           218
#define SZ_PANEL_LEVEL          336
#define SZ_PANEL_AMETER         428
#define SZ_PANEL_LIST3          320
#define SZ_PANEL_LGRAPH         286
#define SZ_PARTS_LGLINE         46
#define SZ_PANEL_DLOG           6
#define SZ_PANEL_DLOG_ITEM_V5   696
#define SZ_PANEL_DLOG_ITEM      718
#define SZ_PANEL_DLOG_SET       38
#define SZ_PANEL_DATALOG        402
#define SZ_PANEL_DLOG_OPTION    182
#define SZ_PANEL_ALMDISP        286
#define SZ_PANEL_ALMHIST        302
#define SZ_PANEL_BMP            262
#define SZ_PANEL_DBLOCK         128
#define SZ_DBLK_NUM             72
#define SZ_DBLK_STR             10
#define SZ_DBLK_ONOFF           10
#define SZ_PANEL_DBLOCK_ITEM_V6 110
#define SZ_PANEL_DBLOCK_ITEM    114
#define SZ_PANEL_DBLOCK_SET     100
#define SZ_PANEL_DBCMD          256
#define SZ_PANEL_DBSEL          271
#define SZ_PANEL_DBFLD          290
#define SZ_PANEL_DBTBL          325
#define SZ_PANEL_CAPTION_FIELD  146
#define SZ_PANEL_SUMROT         340
#define SZ_PANEL_VIDEO_OM       102
#define SZ_PANEL_DEVPARTS_OM    456			///< ƒfƒoƒCƒXƒ‰ƒCƒuƒ‰ƒŠ•”•iƒf[ƒ^ƒTƒCƒY(V3.0)
#define SZ_PANEL_TEMPIN_OM      90			///< NSV6:ÃÝÎß×Ø“ü—Í•”•i»²½Þ
#define SZ_PANEL_LAMP_BIT_OPTION 36			///< NSV62:ËÞ¯Ä×ÝÌßŠg’£î•ñ»²½Þ
											///< NSV700:8¨36‚É•ÏX
#define SZ_PANEL_NUM_OPTION      64			///< NSV6.1:”’lŠg’£î•ñ»²½Þ
#define SZ_PANEL_LGRAPH_OPTION	44			///< NSV64: Ü‚êü•”•iŠg’£î•ñ»²½Þ
#define SZ_PARTS_LGLINE_OPTION	30			///< NSV64: Ü‚êüŠg’£î•ñ»²½Þ
#define SZ_PANEL_SAVEGRAPH_HEAD	4			///< NSV64: Ü‚êü¸Þ×Ì¸ÞÙ°ÌßÌ§²ÙÍ¯ÀÞî•ñ»²½Þ
#define SZ_PANEL_SAVEGRAPH_GROUP 116		///< NSV64: Ü‚êü¸Þ×Ì¸ÞÙ°Ìßî•ñ»²½Þ

#define SZ_HOST_INFO 			46
#define SZ_AREA_LIST_FILE_DATA		340		///< [NSV800]:ÏÙÁÍÞÝÀÞ‘Î‰ž—p’è‹`»²½Þ

#define SW_INDEX_OFFSET			192

/* [NSV700]ƒ}ƒ‹ƒ`ƒtƒ@ƒ“ƒNƒVƒ‡ƒ“•”•i */
#define SZ_MULTIFUNC_COLOR				14
#define SZ_MULTIFUNC_WORDDATA			4
#define SZ_MULTIFUNC_DBLK_DIRECT		16
#define SZ_MULTIFUNC_DBLK_INDIRECT		16
#define SZ_MULTIFUNC_DBLK_RECORDCOMMENT 14
#define SZ_MULTIFUNC_POPMENU			142

//ƒRƒ“ƒeƒ“ƒc
#define SZ_PANEL_CONTENTS_CAPTION			16
#define SZ_PANEL_CONTENTS_HEAD				6
#define SZ_PANEL_CONTENTS_INFO				4
#define SZ_PANEL_CONTENTS_OFFSET			8
#define SZ_PANEL_CONTENTS_COLOR				6
#define SZ_PANEL_CONTENTS_RELATION			4
#define SZ_PANEL_FONT_INDEX					8
#define SZ_PANEL_MULTICONTENTS_PARTS		212


/* --------------------------------------------------------------- */
#ifndef _ILC_IPSS_RUN_
void IPSSChgEndian32( long *Num );
void IPSSChgEndian16( short *Num );
void IPSSChgEndian64( double *Num );
void IPSSChgEndianAdr( void *Adr );
#endif

/* --------------------------------------------------------------- */
size_t IPSSfread_sh( void *buffer, size_t size, size_t count, FILE *fp);
int    IPSSfseek_sh( FILE *fp, long offset, DWORD origin );

/* --------------------------------------------------------------- */
void cpy_NUM_NUM( void *pTo, void *pFrom );
void cpy_NUM_NUM_RUN( void *pTo, void *pFrom );
void cpy_ADDRESS_NUM( void *pTo, void *pFrom );
void cpy_PANEL_FONT( void *pTo, void *pFrom );
void cpy_PANEL_FRAME( void *pTo, void *pFrom );
void cpy_PANEL_TABLE( void *pTo, void *pFrom );
void cpy_PANEL_TABLE_USER( void *pTo, void *pFrom );
void cpy_PANEL_USER( void *pTo, void *pFrom );
void cpy_PANEL_SHAPE( void *pTo, void *pFrom );
void cpy_PANEL_FILE( void *pTo, void *pFrom );
void cpy_PANEL_DATA( void *pTo, void *pFrom );
void cpy_PANEL_MESSAGE( void *pTo, void *pFrom );
void cpy_PANEL_MESSAGE_TABLE( void *pTo, void *pFrom );
void cpy_PROJECT_FILE( void *pTo, void *pFrom );
void cpy_PAGE_FILE_HEAD( void *pTo, void *pFrom );
void cpy_PAGE_FILE_HEAD_OPT( void *pTo, void *pFrom );	// 2007.01.09 [NSV700] Added by zzl 
void cpy_PAGE_FILE_HEAD_OPT_V810( void *pTo, void *pFrom );	// 2008.07.15 [NSV810] NS15‘Î‰ž

void cpy_PANEL_ALARM( void *pTo, void *pFrom );
void cpy_PANEL_ALARM_ITEM( void *pTo, void *pFrom );
void cpy_PANEL_ALARM_V5_1( void *pTo, void *pFrom );
void cpy_PANEL_ALARM_V5_2( void *pTo, void *pFrom, long lItemNum, long lang );
void cpy_PANEL_ALARM_ITEM_V5( void *pTo, void *pFrom );
void cpy_PANEL_ALARM_ITEM_V660(void *pTo, void *pFrom);		/// [NSV700]
void cpy_PANEL_ALARM_ITEM_V700(void *pTo, void *pFrom);		/// [NSV700]
void cpy_PANEL_ALARM_ITEM_V710(void *pTo, void *pFrom);		/*[NSV710]2007.12.20 “ú–{“dŽYƒLƒ‡[ƒŠ‘Î‰ž*/

void cpy_IPSS_MACRO( void *pTo, void *pFrom );
void cpy_PANEL_CAPTION( void *pTo, void *pFrom );
void cpy_PANEL_CAPTION1( void *pTo, void *pFrom );
void cpy_PANEL_CAPTION2( void *pTo, void *pFrom );
void cpy_PANEL_CAPTION3( void *pTo, void *pFrom );
void cpy_PANEL_CAPTION4( void *pTo, void *pFrom );
void cpy_PANEL_CAPTION5( void *pTo, void *pFrom );

void cpy_PANEL_DBLOCK_ITEM( void *pTo, void *pFrom );

///[NSV640]Ü‚êüƒOƒ‰ƒt‰ü‘P•Ò
void cpy_PANEL_LGRAPH_OPTION( void *pTo, void *pFrom );
void cpy_PARTS_LGLINE_OPTION( void *pTo, void *pFrom );
void cpy_PANEL_SAVEGRAPH_HEAD( void *pTo, void *pFrom );
void cpy_PANEL_SAVEGRAPH_GROUP( void *pTo, void *pFrom );

/* [NSV700]ƒ}ƒ‹ƒ`ƒtƒ@ƒ“ƒNƒVƒ‡ƒ“•”•i */
void cpy_PANEL_MULTIFUNC_PARTS( void *pTo, void *pFrom, WORD wStructSize );
void cpy_PANEL_MULTIFUNC_TOUCH( void *pTo, void *pFrom, WORD wStructSize );
void cpy_PANEL_MULTIFUNC_TOUCHON( void *pTo, void *pFrom, WORD wStructSize );
void cpy_PANEL_MULTIFUNC_TOUCHOFF( void *pTo, void *pFrom, WORD wStructSize );
void cpy_PANEL_MULTIFUNC_VALUECHANGE( void *pTo, void *pFrom, WORD wStructSize );
void cpy_PANEL_MULTIFUNC_COLOR( void *pTo, void *pFrom );
void cpy_PANEL_MULTIFUNC_WORDDATA( void *pTo, void *pFrom );
void cpy_PANEL_MULTIFUNC_ALARMCTRL( void *pTo, void *pFrom, WORD wStructSize );
void cpy_PANEL_MULTIFUNC_BITSET( void *pTo, void *pFrom, WORD wStructSize );
void cpy_PANEL_MULTIFUNC_BUZZER( void *pTo, void *pFrom, WORD wStructSize );
void cpy_PANEL_MULTIFUNC_CONFIRM( void *pTo, void *pFrom, WORD wStructSize );
void cpy_PANEL_MULTIFUNC_DBLKCTRL( void *pTo, void *pFrom, WORD wStructSize );
void cpy_PANEL_MULTIFUNC_DBLK_DIRECT( void *pTo, void *pFrom );
void cpy_PANEL_MULTIFUNC_DBLK_INDIRECT( void *pTo, void *pFrom );
void cpy_PANEL_MULTIFUNC_DBLK_RECORDCOMMENT( void *pTo, void *pFrom );
void cpy_PANEL_MULTIFUNC_DATALOGCTRL( void *pTo, void *pFrom, WORD wStructSize );
void cpy_PANEL_MULTIFUNC_KEYBTN( void *pTo, void *pFrom, WORD wStructSize );
void cpy_PANEL_MULTIFUNC_MACRO( void *pTo, void *pFrom, WORD wStructSize );
void cpy_PANEL_MULTIFUNC_NONE( void *pTo, void *pFrom, WORD wStructSize );
void cpy_PANEL_MULTIFUNC_PASSWORD( void *pTo, void *pFrom, WORD wStructSize );
void cpy_PANEL_MULTIFUNC_POPUPCTRL( void *pTo, void *pFrom, WORD wStructSize );
void cpy_PANEL_MULTIFUNC_POPUP_MENU( void *pTo, void *pFrom );
void cpy_PANEL_MULTIFUNC_CONTENTSCTRL( void *pTo, void *pFrom, WORD wStructSize );
void cpy_PANEL_MULTIFUNC_SCREENCHANGE( void *pTo, void *pFrom, WORD wStructSize );
void cpy_PANEL_MULTIFUNC_SCROLL( void *pTo, void *pFrom, WORD wStructSize );
void cpy_PANEL_MULTIFUNC_SECULITY( void *pTo, void *pFrom, WORD wStructSize );
void cpy_PANEL_MULTIFUNC_SHUTDOWN( void *pTo, void *pFrom, WORD wStructSize );
void cpy_PANEL_MULTIFUNC_SETSTRING( void *pTo, void *pFrom, WORD wStructSize );
void cpy_PANEL_MULTIFUNC_VIDEOCTRL( void *pTo, void *pFrom, WORD wStructSize );
void cpy_PANEL_MULTIFUNC_WORDSET( void *pTo, void *pFrom, WORD wStructSize );
void cpy_PANEL_MULTIFUNC_SYSMEM( void *pTo, void *pFrom, WORD wStructSize );/*[NSV720]2008.3.4*/


/* --------------------------------------------------------------- */
short get_PROJECT_FILE( void *pTo, FILE *fp );
short put_PROJECT_FILE( void *pOrg, void *pData, FILE *fp, char *pMacro, long lMacro );

short get_PANEL_CAPTION1( void *pTo, FILE *fp );
short get_PANEL_CAPTION2( void *pTo, int nCnt, FILE *fp );
short get_PANEL_CAPTION3( void *pTo, int nCnt, FILE *fp );
short get_PANEL_CAPTION4( void *pTo, FILE *fp );
short get_PANEL_CAPTION5( void *pTo, FILE *fp );
short get_PANEL_ALARM( void *pTo, FILE *fp );
short get_PANEL_ALARM_ITEM( void *pTo, FILE *fp );
short get_PANEL_ALARM_V5_1( void *pTo, FILE *fp );
short get_PANEL_ALARM_V5_2( void *pTo, FILE *fp, long lItemNum, long lang );
short get_PANEL_ALARM_ITEM_V5( void *pTo, FILE *fp );
short get_PANEL_MESSAGE( void *pTo, FILE *fp );
short get_PANEL_MESSAGE_TABLE( void *pTo, FILE *fp );
short get_ADDRESS_INFO( void *pTo, int nCnt, FILE *fp );
short get_PANEL_ALARM_ITEM_V660(void *pTo, FILE *fp);		/// [NSV700]
short get_PANEL_ALARM_ITEM_V700( void *pTo, FILE *fp );		/// [NSV700]
short get_PANEL_ALARM_ITEM_V710( void *pTo, FILE *fp );		/*[NSV710]2007.12.20 “ú–{“dŽYƒLƒ‡[ƒŠ‘Î‰ž*/

short get_PANEL_BUTTON1( void *pTo, FILE *fp );
short get_PANEL_BUTTON1_OPTION( void *pTo, FILE *fp );		/// [NSV700]
short get_PANEL_BUTTON2( void *pTo, FILE *fp );
short get_PANEL_BUTTON2_OPTION( void *pTo, FILE *fp );		/// [NSV700]
short get_PBW_POPMENU( void *pTo, int nCnt, FILE *fp );
short get_PANEL_BUTTON3( void *pTo, FILE *fp );
short get_PANEL_BUTTON3_OPTION( void *pTo, FILE *fp );
short get_PBC_POPMENU( void *pTo, int nCnt, FILE *fp );
short get_PANEL_LAMP_BIT( void *pTo, FILE *fp );
short get_PANEL_LAMP_BIT_OPTION( void *pTo, FILE *fp );
short get_PANEL_LAMP_WORD( void *pTo, FILE *fp );
short get_PANEL_LAMP_WORD_OPTION( void *pTo, FILE *fp );
short get_PANEL_LABEL2( void *pTo, FILE *fp );
short get_PANEL_LABEL2_OPTION( void *pTo, FILE *fp );
short get_PANEL_NUM( void *pTo, FILE *fp );
short get_PANEL_NUM_OPTION( void *pTo, FILE *fp );
short get_PANEL_STRING3( void *pTo, FILE *fp );
short get_PANEL_DATE( void *pTo, FILE *fp );
short get_PANEL_TIME( void *pTo, FILE *fp );
short get_PANEL_LEVEL( void *pTo, FILE *fp );
short get_PANEL_AMETER( void *pTo, FILE *fp );
short get_PANEL_LIST3( void *pTo, FILE *fp );
short get_PANEL_LGRAPH( void *pTo, FILE *fp );
short get_PARTS_LGLINE( void *pTo, FILE *fp );
short get_PANEL_DLOG( void *pTo, FILE *fp );
short get_PANEL_DLOG_ITEM( void *pTo, FILE *fp );
short get_PANEL_DLOG_ITEM_V5( void *pTo, FILE *fp );
short get_PANEL_DATALOG( void *pTo, FILE *fp );
short get_DLOG_OPTION( void *pTo, FILE *fp );
short get_PANEL_ALMDISP( void *pTo, FILE *fp );
short get_PANEL_ALMHIST_OPTION( void *pTo, FILE *fp );
short get_PANEL_ALMHIST( void *pTo, FILE *fp );
short get_PANEL_BMP( void *pTo, FILE *fp );
short get_PANEL_DBLOCK( void *pTo, FILE *fp );
short get_PANEL_DBLOCK_ITEM( void *pTo, FILE *fp, WORD wVersion );
short get_PANEL_DBLOCK_SET( void *pTo, FILE *fp );
short get_PANEL_DBLK_FIELD( void *pTo, short nType, FILE *fp );
short get_PANEL_DBLOCKC( void *pTo, FILE *fp );
short get_PANEL_DBLOCKS( void *pTo, FILE *fp );
short get_PANEL_DBLOCKF( void *pTo, FILE *fp );
short get_PANEL_DBLOCKT( void *pTo, FILE *fp );
short get_PANEL_CAPTION_FIELD( void *pTo, short  nCnt, FILE *fp );
short get_PANEL_SUMROT( void *pTo, FILE *fp );
short get_PANEL_VIDEO_OM( void *pTo, FILE *fp );
short get_PANEL_DEVPARTS_OM( void *pTo, FILE *fp );	///< ƒfƒoƒCƒXƒ‰ƒCƒuƒ‰ƒŠ•”•iƒf[ƒ^Žæ“¾ŠÖ”(V3.0)
short get_PANEL_TEMPIN_OM( void *pTo, FILE *fp );	///< NSV60:ÃÝÎß×Ø“ü—Í•”•i
short get_PANEL_LINE_DRAW( void *pTo, FILE *fp );	///< NSV63:˜A‘±ü•`‰æ•”•i

///[NSV640]Ü‚êüƒOƒ‰ƒt‰ü‘P•Ò
short get_PANEL_LGRAPH_OPTION( void *pTo, FILE *fp );
short get_PARTS_LGLINE_OPTION( void *pTo, FILE *fp );
short get_PANEL_SAVEGRAPH_HEAD( void *pTo, FILE *fp );
short get_PANEL_SAVEGRAPH_GROUP( void *pTo, FILE *fp );

/* [NSV700]ƒ}ƒ‹ƒ`ƒtƒ@ƒ“ƒNƒVƒ‡ƒ“•”•i */
short get_PANEL_STRUCT( char** ppData, WORD* pwStructSize, FILE* fp );
short get_PANEL_MULTIFUNC_PARTS( void *pTo, FILE *fp );
short get_PANEL_MULTIFUNC_TOUCH( void *pTo, FILE *fp );
short get_PANEL_MULTIFUNC_TOUCHON( void *pTo, FILE *fp );
short get_PANEL_MULTIFUNC_TOUCHOFF( void *pTo, FILE *fp );
short get_PANEL_MULTIFUNC_VALUECHANGE( void *pTo, FILE *fp );
short get_PANEL_MULTIFUNC_COLOR( void *pTo, FILE *fp );
short get_PANEL_MULTIFUNC_WORDDATA( void *pTo, FILE *fp );
short get_PANEL_MULTIFUNC_ALARMCTRL( void *pTo, FILE *fp );
short get_PANEL_MULTIFUNC_BITSET( void *pTo, FILE *fp );
short get_PANEL_MULTIFUNC_BUZZER( void *pTo, FILE *fp );
short get_PANEL_MULTIFUNC_CONFIRM( void *pTo, FILE *fp );
short get_PANEL_MULTIFUNC_DBLKCTRL( void *pTo, FILE *fp );
short get_PANEL_MULTIFUNC_DBLK_DIRECT( void *pTo, FILE *fp );
short get_PANEL_MULTIFUNC_DBLK_INDIRECT( void *pTo, FILE *fp );
short get_PANEL_MULTIFUNC_DBLK_RECORDCOMMENT( void *pTo, FILE *fp );
short get_PANEL_MULTIFUNC_DATALOGCTRL( void *pTo, FILE *fp );
short get_PANEL_MULTIFUNC_KEYBTN( void *pTo, FILE *fp );
short get_PANEL_MULTIFUNC_MACRO( void *pTo, FILE *fp );
short get_PANEL_MULTIFUNC_NONE( void *pTo, FILE *fp );
short get_PANEL_MULTIFUNC_PASSWORD( void *pTo, FILE *fp );
short get_PANEL_MULTIFUNC_POPUPCTRL( void *pTo, FILE *fp );
short get_PANEL_MULTIFUNC_POPUP_MENU( void *pTo, WORD wNum, FILE *fp );
short get_PANEL_MULTIFUNC_CONTENTSCTRL( void *pTo, FILE *fp );
short get_PANEL_MULTIFUNC_SCREENCHANGE( void *pTo, FILE *fp );
short get_PANEL_MULTIFUNC_SCROLL( void *pTo, FILE *fp );
short get_PANEL_MULTIFUNC_SECULITY( void *pTo, FILE *fp );
short get_PANEL_MULTIFUNC_SHUTDOWN( void *pTo, FILE *fp );
short get_PANEL_MULTIFUNC_SETSTRING( void *pTo, FILE *fp );
short get_PANEL_MULTIFUNC_VIDEOCTRL( void *pTo, FILE *fp );
short get_PANEL_MULTIFUNC_WORDSET( void *pTo, FILE *fp );
short get_PANEL_MULTIFUNC_SYSMEM( void *pTo, FILE *fp );/*[NSV720]2008.3.4*/

/* --------------------------------------------------------------- */
void chg_PANEL_FONT( void *pBuf );
void chg_PANEL_MESSAGE( void *pBuf );
void chg_PANEL_MESSAGE_TABLE( void *pBuf );

void chg_PANEL_ALARM( void *pBuf );

void chg_PANEL_ALARM( void *pBuf );
void chg_PANEL_ALARM_ITEM( void *pBuf );

void chg_PANEL_ALARM_V5_1( void *pBuf );
void chg_PANEL_ALARM_V5_2( void *pBuf );
void chg_PANEL_ALARM_ITEM_V5( void *pBuf );
void chg_PANEL_ALARM_ITEM_V660(void *pBuf);		/// [NSV700]
void chg_PANEL_ALARM_ITEM_V700( void *pBuf );		/// [NSV700]
void chg_PANEL_ALARM_ITEM_V710( void *pBuf );		/*[NSV710]2007.12.20 “ú–{“dŽYƒLƒ‡[ƒŠ‘Î‰ž*/

void chg_PANEL_BUTTON1( void *pBuf );
void chg_PANEL_BUTTON1_OPTION( void *pBuf );	/// [NSV700]
void chg_PANEL_BUTTON2( void *pBuf );
void chg_PANEL_BUTTON2_OPTION( void *pBuf );	/// [NSV700]
void chg_PANEL_BUTTON3( void *pBuf );
void chg_PANEL_BUTTON3_OPTION( void *pBuf );
void chg_PANEL_LAMP_BIT( void *pBuf );
void chg_PANEL_LAMP_BIT_OPTION( void *pBuf );
void chg_PANEL_LAMP_WORD( void *pBuf );
void chg_PANEL_LAMP_WORD_OPTION( void *pBuf );
void chg_PANEL_LABEL2( void *pBuf );
void chg_PANEL_LABEL2_OPTION( void *pBuf );
void chg_PANEL_NUM( void *pBuf );
void chg_PANEL_NUM_OPTION( void *pBuf );
void chg_PANEL_STRING3( void *pBuf );
void chg_PANEL_DATE( void *pBuf );
void chg_PANEL_TIME( void *pBuf );
void chg_PANEL_LEVEL( void *pBuf );
void chg_PANEL_AMETER( void *pBuf );
void chg_PANEL_LIST3( void *pBuf );
void chg_PANEL_LGRAPH( void *pBuf );
void chg_PARTS_LGLINE( void *pBuf );
void chg_PANEL_DLOG( void *pBuf );
void chg_PANEL_DLOG_ITEM( void *pBuf );
void chg_PANEL_DLOG_ITEM_V5( void *pBuf );
void chg_PANEL_DATALOG( void *pBuf );
void chg_DLOG_OPTION( void *pBuf );
void chg_PANEL_ALMDISP( void *pBuf );
void chg_PANEL_ALMHIST( void *pBuf );
void chg_PANEL_ALMHIST_OPTION( void *pBuf );
void chg_PANEL_ALARM_ITEM( void *pBuf );
void chg_PANEL_BMP( void *pBuf );
void chg_PANEL_DBLOCK( void *pBuf );
void chg_PANEL_DBLOCK_ITEM( void *pBuf );
void chg_PANEL_DBLOCK_SET( void *pBuf );
void chg_DBLK_NUM( void *pBuf );
void chg_DBLK_STR( void *pBuf );
void chg_DBLK_ONOFF( void *pBuf );
void chg_PANEL_DBLOCKC( void *pBuf );
void chg_PANEL_DBLOCKS( void *pBuf );
void chg_PANEL_DBLOCKF( void *pBuf );
void chg_PANEL_DBLOCKT( void *pBuf );
void chg_PANEL_CAPTION_FIELD( void *pBuf );
void chg_PANEL_SUMROT( void *pBuf );
void chg_PANEL_VIDEO_OM( void *pBuf );
void chg_PANEL_DEVPARTS_OM( void *pBuf );		///< ƒfƒoƒCƒXƒ‰ƒCƒuƒ‰ƒŠ•”•iƒGƒ“ƒfƒBƒAƒ“•ÏŠ·ŠÖ”(V3.0)
void chg_PANEL_TEMPIN_OM( void *pBuf );			///< NSV60:ÃÝÎß×Ø“ü—Í•”•i
void chg_PANEL_LINE_DRAW( void *pBuf );			///< NSV63:˜A‘±ü•`‰æ•”•i
void cpy_HOST_TABLE( void *pTo, void *pFrom );
void chg_HOST_TABLE( void *pBuf );
void cpy_AREA_LIST_TABLE( void *pTo, void *pFrom );	///< [NSV7]ÏÙÁÍÞÝÀÞ‘Î‰ž
void chg_AREA_LIST_TABLE( void *pBuf );			///< [NSV7]ÏÙÁÍÞÝÀÞ‘Î‰ž
void chg_MACRO_OBJ( long lSize, void *pBuf );

/* GenifaŠÖ˜A */
short get_disp_item( void *pTo, FILE *fp );
short get_item_data( void *pTo, FILE *fp );
short get_poly( void *pTo, FILE *fp );

void chg_vect_head( void *pBuf );
void chg_point( void *pBuf );
void chg_line( void *pBuf );
void chg_rect( void *pBuf );
void chg_rrect( void *pBuf );
void chg_poly( void *pBuf );
void chg_rpoly_pt( void *pBuf );
void chg_rpoly( void *pBuf );
void chg_is_arc( void *pBuf );
void chg_is_str( void *pBuf );
void chg_item_data( void *pBuf, short nType );
void chg_disp_item( void *pBuf );

///[NSV640]Ü‚êüƒOƒ‰ƒt‰ü‘P•Ò
void chg_PANEL_LGRAPH_OPTION( void *pBuf );
void chg_PARTS_LGLINE_OPTION( void *pBuf );
void chg_PANEL_SAVEGRAPH_HEAD( void *pBuf );
void chg_PANEL_SAVEGRAPH_GROUP( void *pBuf );

/* [NSV700]ƒ}ƒ‹ƒ`ƒtƒ@ƒ“ƒNƒVƒ‡ƒ“•”•i */
void chg_PANEL_MULTIFUNC_PARTS( void *pBuf );
void chg_PANEL_MULTIFUNC_TOUCH( void *pBuf );
void chg_PANEL_MULTIFUNC_TOUCHON( void *pBuf );
void chg_PANEL_MULTIFUNC_TOUCHOFF( void *pBuf );
void chg_PANEL_MULTIFUNC_VALUECHANGE( void *pBuf );
void chg_PANEL_MULTIFUNC_COLOR( void *pBuf );
void chg_PANEL_MULTIFUNC_WORDDATA( void *pBuf );
void chg_PANEL_MULTIFUNC_ALARMCTRL( void *pBuf );
void chg_PANEL_MULTIFUNC_BITSET( void *pBuf );
void chg_PANEL_MULTIFUNC_BUZZER( void *pBuf );
void chg_PANEL_MULTIFUNC_CONFIRM( void *pBuf );
void chg_PANEL_MULTIFUNC_DBLKCTRL( void *pBuf );
void chg_PANEL_MULTIFUNC_DBLK_DIRECT( void *pBuf );
void chg_PANEL_MULTIFUNC_DBLK_INDIRECT( void *pBuf );
void chg_PANEL_MULTIFUNC_DBLK_RECORDCOMMENT( void *pBuf );
void chg_PANEL_MULTIFUNC_DATALOGCTRL( void *pBuf );
void chg_PANEL_MULTIFUNC_KEYBTN( void *pBuf );
void chg_PANEL_MULTIFUNC_MACRO( void *pBuf );
void chg_PANEL_MULTIFUNC_NONE( void *pBuf );
void chg_PANEL_MULTIFUNC_PASSWORD( void *pBuf );
void chg_PANEL_MULTIFUNC_POPUPCTRL( void *pBuf );
void chg_PANEL_MULTIFUNC_POPUP_MENU( void *pBuf );
void chg_PANEL_MULTIFUNC_CONTENTSCTRL( void *pBuf );
void chg_PANEL_MULTIFUNC_SCREENCHANGE( void *pBuf );
void chg_PANEL_MULTIFUNC_SCROLL( void *pBuf );
void chg_PANEL_MULTIFUNC_SECULITY( void *pBuf );
void chg_PANEL_MULTIFUNC_SHUTDOWN( void *pBuf );
void chg_PANEL_MULTIFUNC_SETSTRING( void *pBuf );
void chg_PANEL_MULTIFUNC_VIDEOCTRL( void *pBuf );
void chg_PANEL_MULTIFUNC_WORDSET( void *pBuf );
void chg_PANEL_MULTIFUNC_SYSMEM( void *pBuf );/*[NSV720]2008.3.4*/

// [NSV6.1] OEMŠÖ˜A
void cpy_PROJECT_TRIGER_INFO( void *pTo, void *pFrom );
//ƒRƒ“ƒeƒ“ƒcV‹K
void 	cpy_PANEL_CONTENTS_HEAD (void *pTo, void *pFrom);
void 	cpy_PANEL_CONTENTS_OFFSET (void *pTo, void *pFrom);
void 	cpy_PANEL_CONTENTS_INFO (void *pTo, void *pFrom);

void 	chg_PANEL_CONTENTS_HEAD (void *pBuf);
void 	chg_PANEL_CONTENTS_OFFSET (void *pBuf);
void 	chg_PANEL_CONTENTS_INFO (void *pBuf);

short 	get_PANEL_CONTENTS_HEAD (void *pTo, FILE *fp);
short 	get_PANEL_CONTENTS_OFFSET (void *pTo, FILE *fp);
short 	get_PANEL_CONTENTS_INFO (void *pTo, FILE *fp);

void cpy_PANEL_MULTICONTENTS_PARTS( void *pTo, void *pFrom );
void cpy_PANEL_CONTENTS_RELATION( void *pTo, void *pFrom );
void cpy_PANEL_CONTENTS_COLOR( void *pTo, void *pFrom );
void cpy_PANEL_CONTENTS_CAPTION( void *pTo, void *pFrom );

short get_PANEL_MULTICONTENTS_PARTS( void *pTo, FILE *fp );
short get_PANEL_CONTENTS_RELATION( void *pTo, FILE *fp );
short get_PANEL_CONTENTS_COLOR( void *pTo, FILE *fp );
short get_PANEL_CONTENTS_CAPTION( void *pTo, FILE *fp );

void chg_PANEL_CONTENTS_CAPTION( void *pBuf );
void chg_PANEL_CONTENTS_COLOR( void *pBuf );
void chg_PANEL_CONTENTS_RELATION( void *pBuf );
void chg_PANEL_MULTICONTENTS_PARTS( void *pBuf );

/*[NSV720] ‘€ìƒƒO‹­‰» 2008.3.4 >>*/
void chg_PANEL_OPELOG_HEAD( void *pBuf );
void chg_PANEL_OPELOG_MESSAGE( void *pBuf );
void chg_PANEL_OPELOG_STRING( void *pBuf );
/*[NSV720] ‘€ìƒƒO‹­‰» 2008.3.4 >>*/

/*[NSV820]ÃÞÊÞ²½ÃÞ°À“]‘—‘Î‰ž >>*/
void	cpy_PANEL_DEV_GROUP_HEAD(void *pTo, void *pFrom);
void	cpy_PANEL_DEV_GROUP_INFO(void *pTo, void *pFrom);
void	cpy_PANEL_DEV_ITEM_HEAD(void *pTo, void *pFrom);
void	cpy_PANEL_DEV_ITEM_INFO(void *pTo, void *pFrom);

short	get_PANEL_DEVDATA_STRUCTSIZE(void *pTo, FILE *fp);
short	get_PANEL_DEVDATA_STRING(void *pTo, FILE *fp, WORD wStrCount);
short	get_PANEL_DEV_GROUP_HEAD(void *pTo, FILE *fp);
short	get_PANEL_DEV_GROUP_INFO(void *pTo, FILE *fp);
short	get_PANEL_DEV_ITEM_HEAD(void *pTo, FILE *fp);
short	get_PANEL_DEV_ITEM_INFO(void *pTo, FILE *fp);

void	chg_PANEL_DEVDATA_STRUCTSIZE(void *pBuf);
void	chg_PANEL_DEVDATA_STRING(void *pBuf, WORD wStrCount);
void	chg_PANEL_DEV_GROUP_HEAD(void *pBuf);
void	chg_PANEL_DEV_GROUP_INFO(void *pBuf);
void	chg_PANEL_DEV_ITEM_HEAD(void *pBuf);
void	chg_PANEL_DEV_ITEM_INFO(void *pBuf);
/*[NSV820]ÃÞÊÞ²½ÃÞ°À“]‘—‘Î‰ž <<*/
