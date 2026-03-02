/// 	Include file for INTAPANEL opelog functions
/**
 * @file PnlOpelog.h
 *	ユーザ操作ログ関数用INCLUDEファイル
*/

//////////////////////////////////////////////////////////////////////////////////////////////
/// 定数定義
#define PANEL_OPELOG_COMMON_DATA_NAME 	"PANEL_OPELOG_COMMON"	// [NSV720]ﾕｰｻﾞ操作ﾛｸﾞ専用ﾃﾞｰﾀﾓｼﾞｭｰﾙ名（RUN、TREND)


//////////////////////////////////////////////////////////////////////////////////////////////
///< ユーザ操作ログ関数構造体定義
#pragma pack(2)

#pragma pack()

//////////////////////////////////////////////////////////////////////////////////////////////
#define MAKE_USEROPELOG_PATH_FNAME "Opelog.cfg"		//	Opelog設定ファイルフルパス生成用 

//////////////////////////////////////////////////////////////////////////////////////////////
//	関数定義						 					 	*/
int WINAPI OpelogMemInit(PPANEL_RUN_GLOBAL pprgGlobal);
void WINAPI OpelogMemQuit(PPANEL_RUN_GLOBAL pprgGlobal);
void WINAPI OpelogMemSave(PPANEL_RUN_GLOBAL pprgGlobal,short nType,short nPara0,short nPara1,short nPara2,short nPara3);
