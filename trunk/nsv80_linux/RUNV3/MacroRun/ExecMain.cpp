/*	@(h) ExecMain.cpp

    @(s) 
		Operand 実行 mainﾌﾟﾛｸﾞﾗﾑ
*/
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


/// マクロ命令コード処理関数定義
static FUNC_LIST f[] = {
	{NULL},			/* 0 */
	{ExecCompare},		/* == */
	{ExecCompare},		/* != */
	{ExecCompare},		/* > */
	{ExecCompare},		/* >= */
	{ExecCompare},		/* < */
	{ExecCompare},		/* <= */
	{ExecLOR},			/* || */
	{ExecLAND},			/* && */
	{ExecIfDummy},		/* if */
	{ExecIfDummy},		/* elseif */
	{ExecIfDummy},		/* else */
	{ExecIfDummy},		/* endif */
	{ExecIfDummy},		/* if then,elseif then */
	{NULL},
	{NULL},
	{ExecEqual},		/* 0x10 */	/* = */
	{ExecAdd},					/* + */
	{ExecSubtract},				/* - */
	{ExecMul},					/* * */
	{ExecDiv},					/* / */
	{ExecMod},					/* % */
	{ExecShift},					/* >> */
	{ExecShift},					/* << */
	{ExecOr},						/* | */
	{ExecAnd},					/* & */
	{ExecLnot},					/* ! */
	{ExecBnot},					/* ~ */
	{ExecXor},					/* ^ */
	{ExecNeg},					/* - */
	{NULL},
	{NULL},
	{ExecABS},			/* 0x20 */
	{ExecASC},
	{ExecASCW},
	{ExecATOI},
	{ExecATOL},
	{ExecAVERAGE},
	{ExecATOI},
	{ExecATOL},
	{ExecMath},			/* ACOS */
	{ExecMath},			/* ASIN */
	{ExecMath},			/* ATAN */
	{ExecMath},			/* ATAN2 */
	{ExecATOF},
	{ExecATOF},
	{NULL},
	{NULL},
	{ExecBCD},			/* 0x30 */
	{ExecBIN},
	{ExecBITCPY},
	{ExecBITSET},
	{ExecBYTESHIFT},		/* BYTESHIFT */
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{ExecMath},			/* 0x40 */ /* CEIL */
	{ExecMath},			/* COS */
	{ExecCLOSEPOPW},
	{ExecCLICKEVENT},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{ExecDSORT},			/* 0x50 */
	{ExecDFC},
	{ExecMath},			/* DEG2RAD */
	{ExecDFC},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{ExecMath},			/* 0x60 */ /* EXP */
	{ExecExec},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{ExecMath},			/* 0x70 */ /* FLOOR */
	{ExecFTOA},
	{ExecFTOA},
	{NULL},				/* FORで使用する */
	{ExecFINS},			/* Ver3.0 追加(0x74) */
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{ExecGETMAX},			/* 0x80 */
	{ExecGETMIN},
	{ExecGETPARTS},
	{ExecGETNUMVAL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{ExecHTOI},			/* 0x90 */
	{ExecHTOL},
	{ExecHTOI},
	{ExecHTOL},
	{ExecHARDCOPY},
	{ExecHEX},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{ExecITOA},			/* 0xa0 */
	{ExecITOH},
	{ExecITOA},
	{ExecITOH},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},			/* 0xb0 */
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},			/* 0xc0 */
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{ExecLOADDB},			/* 0xd0 */
	{ExecLOCALTIME},
	{ExecMath},			/* LOG */
	{ExecMath},			/* LOG10 */
	{ExecLTOA},
	{ExecLTOH},
	{ExecLTOA},
	{ExecLTOH},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{ExecMAX},			/* 0xe0 */
	{ExecMEMCPY},
	{ExecMEMSET},
	{ExecMIN},
	{ExecMKTIME},
	{ExecMOVEPARTS},
	{ExecMovePopw},
	{ExecMSGBOX},
	{ExecMovePopw},
	{ExecMovePopw},
	{ExecMovePopw},
	{ExecMovePopw},
	{ExecMEMCOPY},			/* MEMCOPY */
	{NULL},
	{NULL},
	{NULL},
	{ExecNEXTPAGE},			/* 0xf0 */
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},			/* 0x100 */
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{ExecPOW},			/* 0x110 */
	{ExecPREVPAGE},
	{ExecPOLYPOINTS},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},			/* 0x120 */
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{ExecREADCMEM},			/* 0x130 */
	{ExecREADDB},
	{ExecMath},				/* RAD2DEG */
	{NULL},					/* RETURN */
	{ExecRESET},				/* RSTALARMLOG */
	{ExecRESET},				/* RSTALARMCNT */
	{ExecRESET},				/* RSTERRORLOG */
	{ExecRESET},				/* RSTOPELOG */
	{ExecREDRAW},
	{ExecRESIZEPARTS},
	{ExecRESET},				/* RSTDATALOG */
#ifndef _LINUX
	{ExecRESTORESMEM},		/* RESTORESMEM(not for APT) */
#else /* _LINUX */
	{NULL},
#endif/* _LINUX */
//Ver4 データリードライトマクロ 2002.12.13 >>
#ifdef _LINUX
	{ExecREADCF},				/* READCF */
#else
	{NULL},
#endif
//Ver4 データリードライトマクロ 2002.12.13 <<
	{ExecRELEASEFOCUS},		/* RELEASEFOCUS(V5より対応) */
	{ExecReadHostB},			// NSV6.1 ReadHostB 2004.08.04
	{ExecReadHostW},			// NSV6.1 ReadHostW 2004.08.04
	{ExecSAVEDB},			/* 0x140 */
	{ExecSEC2HMS},
	{ExecSENDCAPTION},
	{ExecSENDDB},
	{ExecSENDKEY},
	{ExecSENDSTR},
	{ExecSETTIME},
	{ExecSHOWPAGE},
	{ExecSHOWSYSTEM},
	{ExecMath},				/* SQRT */
	{ExecSTARTBUZZER},
	{ExecSTOPBUZZER},
	{ExecStrings},			/* STRCAT */
	{ExecStrings},			/* STRCMP */
	{ExecStrings},			/* STRCPY */
	{ExecStrings},			/* STRICMP */
	{ExecStrings},			/* 0x150 */ /* STRLEFT */
	{ExecStrings},			/* STRLTRIM */
	{ExecStrings},			/* STRLEN */
	{ExecStrings},			/* STRLWR */
	{ExecStrings},			/* STRMID */
	{ExecStrings},			/* STRM2W */
	{ExecStrings},			/* STRRIGHT */
	{ExecStrings},			/* STRRTRIM */
	{ExecStrings},			/* STRTRIM */
	{ExecStrings},			/* STRUPR */
	{ExecStrings},			/* STRW2M */
	{ExecSUM},
	{ExecMath},				/* SIN */
	{ExecStringsW},			/* STRCATW */
	{ExecStringsW},			/* STRCMPW */
	{ExecStringsW},			/* STRCPYW */
	{ExecStringsW},			/* 0x160 */	/* STRICMPW */
	{ExecStringsW},			/* STRLEFTW */
	{ExecStringsW},			/* STRLTRIMW */
	{ExecStringsW},			/* STRLENW */
	{ExecStringsW},			/* STRLWRW */
	{ExecStringsW},			/* STRMIDW */
	{ExecStringsW},			/* STRRIGHTW */
	{ExecStringsW},			/* STRRTRIMW */
	{ExecStringsW},			/* STRTRIMW */
	{ExecStringsW},			/* STRUPRW */
	{ExecSPRINTF},
	{ExecSPRINTF},
	{ExecSAVESCREEN},
	{ExecSETFOCUS},			/* SETFOCUS(V5より対応) */
	{ExecSETVIEWPOS},
	{ExecSENDCMD},
	{ExecTIME},			/* 0x170 */
	{ExecMath},			/* TAN */
	{ExecSWAP},			/* SWAP */
	{ExecSWAPL},			/* SWAPL */
	{ExecSHOWPAGEBCD},	/* SHOWPAGEBCD *//* <NSDV6> 2004/02/20 T.Bessho */
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{ExecUSORT},			/* 0x180 */
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},			/* 0x190 */
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{ExecWRITECMEM},			/* 0x1a0 */
	{ExecWRITEDB},
	{ExecWinFunc},		/* WinFind */
	{ExecWinFunc},		/* WinMax */
	{ExecWinFunc},		/* WinMin */
	{ExecWinFunc},		/* WinTerm */
	{ExecWinFunc},		/* WinTop */	/* 2000.2.16 */
//Ver4 データリードライトマクロ 2002.12.13 >>
#ifdef _LINUX
	{ExecWRITECF},		/* WRITECF */
#else
	{NULL},
#endif	
//Ver4 データリードライトマクロ 2002.12.13 <<
	{ExecWriteHostB},		// NSV6.1 WriteHostB 2004.08.04
	{ExecWriteHostW},		// NSV6.1 WriteHostW 2004.08.04
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},			/* 0x1b0 */
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{ExecFAdd},		/* 0x1c0, + for float */
	{ExecFSubst},		/* 0x1c1, - for float */
	{ExecFMul},		/* 0x1c2, * for float */
	{ExecFDiv},		/* 0x1c3, / for float */
	{ExecFCompare},	/* 0x1c4, Comparing for float */
	{ExecFSet},		/* 0x1c5, = for float */
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},			/* 0x1d0 */
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{ExecLogFunc},		/* 0x1e0 */ /* StopDataLog */
	{ExecLogFunc},					/* StartDataLog */ 
	{ExecLogFunc},					/* SaveDataLog */
	{ExecLogFunc},					/* SaveAlarmLog */
	{ExecLogFunc},					/* SaveErrorLog */
	{ExecLogFunc},					/* SaveOpeLog */
#ifndef _LINUX
	{ExecSAVESMEM},					/* SaveSmem(not for APT) */
#else /* _LINUX */
	{NULL},
#endif/* _LINUX */
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},			/* 0x1f0 */
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL},
	{NULL}
};

/**
 * Operand 実行メイン処理関数です \n
 * 指定されたマクロ命令コードの処理関数を実行する。
 * 
 * @param int  nCode \n
 *         I: マクロ命令コード（0～1FF）
 * @param PMACRO_STACK stk \n
 *         I: マクロ情報スタックの先頭ポインタ
 * @param int  *stkp \n
 *         I: マクロ情報スタックの現在処理位置
 * @param void *pHandle \n
 *         I: 部品ハンドル
 * @param int nEventNo \n
 *         I: イベント処理番号 0:Project load 1:Project unload 2:Project cyclic 3:Project time event
 *						      10:Page load 11:Page unload 12:Page cyclic
 *						      20:HMI parts ON 21:HMI parts OFF (2,3,12は現在使用していない)
 * @param void *inpData \n
 *         I: 入力情報（GETNUMVALマクロのみで使用する。数値書込み前データが入る）
 *
 * @return 0:正常終了／-1:ｴﾗｰ発生
 *
 * @see RunMacro()
 *
 */
int ExecMain(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_OBJ pMacro,void *pHandle,int nEventNo,void *inpData)
{
	MACRO_PARAM para;
	if(nCode < 0 || nCode >= 0x200)
		return -1;		/* error */
	if(f[nCode].func == NULL)
		return -1;		/* error */
	para.pHandle = pHandle;
	para.pMacro = pMacro;
	para.nEventNo = nEventNo;
	para.inpData = inpData;
	return f[nCode].func(nCode,stk,stkp,&para);
}
