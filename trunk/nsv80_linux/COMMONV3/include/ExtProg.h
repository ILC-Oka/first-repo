/* ExtProg.h */

//#include <dir.h>
//#include <unix/stat.h>
//#include <modes.h>
#include <string.h>

#define ERR_CANNOTFIND_PROGLIST				-1
#define ERR_UNKNOWN_LANGTYPE				-2
#define ERR_CANNOTCREATE_PROGLIST			-3

#define ERR_FAIL_TO_EXEC					-1
#define ERR_FAIL_TO_EXEC_W					-2
#define ERR_FAIL_TO_EXEC_MSG				-3
#define ERR_INVALID_NUMTYPE					-4
#define ERR_INVALID_LINENUM					-5


#define INTPROGLISTFILE "/fr0/sys/aptextintproglist"
#define PROGLISTOUTPUT	"/r0/extprog.lst"
#define EXTPROGROOTDIR  "/at0"
#define EXTPR_CHKPROG_HDR "aptextchk"
#define EXTPR_EXECPROG_HDR "aptextexec"
#define CHKRESULTFILE	"/r0/aptextchkresult"
#define EXTPROGEXECFILE	"/fr0/sys/aptextprog"

/* 起動改善追加 T.Ohtani */
#define EXTPR_EXECPROG_HDR_FINISH "aptextfinish"/* 終了用スクリプトファイル名 */
#define NEW_EXTPROGEXECFILE "/fr0/sys/aptextprog_exec" /* 起動用ｽｸﾘﾌﾟﾄ定義ﾌｧｲﾙ */
#define EXTPROGFINISHFILE "/fr0/sys/aptextprog_finish" /* 終了用ｽｸﾘﾌﾟﾄ定義ﾌｧｲﾙ */
#define EXTCHKRUN "/fr0/sys/aptextchk_run.sh"/* RUN起動チェック */
#define EXTEXECRUN "/fr0/sys/aptextexec_run.sh"/* RUN起動用ｽｸﾘﾌﾟﾄ */
#define EXTFINISHRUN "/fr0/sys/aptextfinish_run.sh"/* RUN終了用ｽｸﾘﾌﾟﾄ */
#define EXTPROGLIST_ENTER 20 /* extprog.lstの拡張プログラム名称開始行 */

/* 外部起動用（CFに組み込まれたモジュール）プログラムは、Ver660以降＋３した画面
   番号をRUNに返す */
#define EXT_PRG_OFFSET	3		/* [NSV660]外部起動用画面番号OFFSET */

/*********ここまで********/

/* NSJ対応 Y.Sekigami */
#define NSCFTRANSFER	19	/* NSメモリカード転送(NSJ専用) */
							/* 簡易バックアップ画面から表示部メモリカード転送指定時に使用 */

#define PROGNAMELENGTH 100
#define KEYLENGTH	   32
#define MAX_PROGNUMBER 64 /* 起動改善で修正32->64 */
#define MAX_LANGNUMBER 32
#define MAX_SEARCH_AT0_DIRS 64
#define MAX_SEARCH_PATH_LENGTH 100
#define MAX_CHKPROG_LINES 1024
#define MAX_CHAR_PER_LINE 128

#ifdef __cplusplus
extern "C" {
#endif

int32 getExtProgList(u_int32 langtype);
int32 execExtProg(u_int32 prognum, u_int32 numtype, char * param );
int32 exec_Run( void );

#ifdef __cplusplus
}
#endif

