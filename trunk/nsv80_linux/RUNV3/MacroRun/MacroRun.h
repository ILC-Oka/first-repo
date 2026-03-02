/*	@(h) MacroRun.h

    @(s) 
		Macro実行 includeﾌﾟﾛｸﾞﾗﾑ
		#include <WinToOs9.h>
*/
///< constants */
#define ANS_INT_F		0x100		///< 演算結果(整数)
#define ANS_FLOAT_F		0x101		///< 演算結果(float)
#define ANS_DOUBLE_F	0x102		///< 演算結果(double)
#define ANS_STR_F		0x103		///< 演算結果(文字列)
#define ANS_DOUBLE_L	0x104		/* 演算結果(double->整数) 2010/07/09追加 */

#define MAX_STRING_CHAR		256
#define STRING_TYPE_M		0
#define STRING_TYPE_M2U		1
#define STRING_TYPE_U		2
#define STRING_TYPE_U2M		3

#define MAX_RWCMEM_SIZE		256		///< ReadCmem/WriteCmemの最大点数
#define MAX_RWHOST_SIZE		126		///< ReadHostB/ReadHostW/WriteHostB/WriteHostWの最大点数
#define MAX_COMM_BUF_SIZ	1024	///< 2003.06.30 Finsﾏｸﾛ送受信用最大ﾊﾞｯﾌｧｻｲｽﾞ

/* Error Code */
#define MACRO_RUN_ERR_PROGRAM		1		///< program error 
#define MACRO_RUN_ERR_ZERODIV		2		///< 0割エラー
#define MACRO_RUN_ERR_BCD			3		///< BCDエラー
#define MACRO_RUN_ERR_ARG			4		///< 引数値エラー

/* NUM_NUM type */
#define TYPE_CHAR 1                             ///<  char型
#define TYPE_BYTE 2                             ///<  byte(unsigned char)型
#define TYPE_SHORT 3                            ///<  short型
#define TYPE_WORD 4                             ///<  WORD(unsigned short)型
#define TYPE_LONG 5                             ///<  long型
#define TYPE_ULONG 6                            ///<  unsigned long型
#define TYPE_FLOAT 7                            ///<  float型
#define TYPE_DOUBLE 8                           ///<  double型

#pragma pack(2)
/// マクロ情報スタック構造体定義
typedef struct _MACRO_STACK {
	unsigned short nFlag;	///< 演算結果として格納する型
							///< 0x100:整数
							///< 0x101:float
							///< 0x102:double
							///< 0x103:文字列
	PMACRO_OBJ pObj;		///< MACRO_OBJ構造体のポインター
	union {					///< マクロデータ用共用体
		long lv;			///< long,float,double,UNICODE文字列ﾎﾟｲﾝﾀで構成されている
		float fv;
		double dv;
		WCHAR *wcp;
	} data;
} MACRO_STACK,*PMACRO_STACK;

/// マクロパラメータ用構造体定義
typedef struct _MACRO_PARAM {
	void *pHandle;			///< 部品ハンドル
	PMACRO_OBJ pMacro;		///< MACRO_OBJ構造体のポインター
	int nEventNo;			///< イベント処理番号
 							///<  0:Project load 1:Project unload 2:Project cyclic 3:Project time event
 							///< 10:Page load 11:Page unload 12:Page cyclic
 							///< 20:HMI parts ON 21:HMI parts OFF (2,3,12は現在使用していない)
	void *inpData;			///< 入力情報のポインタ
							///< (GETNUMVALマクロのみで使用する。数値書込み前データが入る）
} MACRO_PARAM,*PMACRO_PARAM;

typedef struct _FUNC_LIST {
	int (*func)(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
} FUNC_LIST,*PFUNC_LIST;

typedef struct _FOR_TABLE {
	int ipreg;
	int nLoop;
	int stkp;
} FOR_TABLE,*PFOR_TABLE;
#pragma pack()
/* prototype */
extern void cpy_ADDRESS_NUM( void *pTo, void *pFrom );
extern long get_val(PMACRO_OBJ pObj,void *pHandle);
extern float get_fval(PMACRO_OBJ pObj,void *pHandle);
extern double get_dval(PMACRO_OBJ pObj,void *pHandle);
extern int set_val(PMACRO_OBJ pObj,long val,void *pHandle);
extern int set_dval(PMACRO_OBJ pObj,double val,void *pHandle);
extern int get_stkval(PMACRO_STACK s,PMACRO_STACK d,void *pHandle);
extern int get_stkstr(PMACRO_STACK s,void *p,int len,int nType,void *pHandle);
extern int set_stkstr(PMACRO_STACK d,void *p,int nType,void *pHandle);
extern int set_stkval(PMACRO_STACK s,PMACRO_STACK d,void *pHandle);
extern int ExecMain(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_OBJ pMacro,void* pHandle,int nEventNo,void *inpData);
/* 各処理関数 */
/* ExecPrg0.cpp */
extern int ExecCompare(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecLOR(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecLAND(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecIfDummy(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecEqual(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecAdd(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecSubtract(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecMul(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecDiv(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecMod(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecShift(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecOr(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecAnd(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecLnot(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecBnot(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecXor(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecNeg(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
/* ExecPrgA.cpp */
extern int ExecABS(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecASC(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecASCW(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecATOI(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecATOL(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecAVERAGE(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecATOF(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
/* ExecPrgB.cpp */
extern int ExecBCD(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecBIN(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecBITCPY(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecBITSET(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecBYTESHIFT(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
/* ExecPrgC.cpp */
extern int ExecCLOSEPOPW(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecCLICKEVENT(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
/* ExecPrgD.cpp */
extern int ExecDSORT(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecDFC(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
/* ExecPrgE.cpp */
extern int ExecExec(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
/* ExecPrgF.cpp */
extern int ExecFTOA(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
/// 2002.08.20 Ver3.0 FINSﾏｸﾛ命令新規追加
extern int ExecFINS(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
// todo . 2008-01-10 Start y.na　演算ﾏｸﾛ対応
extern int ExecFAdd(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecFCompare(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecFDiv(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecFMul(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecFSubst(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecFSet(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);

extern int CloneMacroObj(PMACRO_STACK pStack);
extern void FreeMacroObj(PMACRO_STACK pStack);
// 2008-01-10 End

/* ExecPrgG.cpp */
extern int ExecGETMAX(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecGETMIN(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecGETPARTS(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecGETNUMVAL(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
/* ExecPrgH.cpp */
extern int ExecHTOI(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecHTOL(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecHARDCOPY(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecHEX(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
/* ExecPrgI.cpp */
extern int ExecITOA(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecITOH(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
/* ExecPrgJ.cpp */
/* ExecPrgK.cpp */
/* ExecPrgL.cpp */
extern int ExecLOADDB(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecLOCALTIME(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecLTOA(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecLTOH(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecLogFunc(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
/* ExecPrgM.cpp */
extern int ExecMAX(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecMIN(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecMEMCPY(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecMEMSET(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecMKTIME(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecMOVEPARTS(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecMovePopw(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecMSGBOX(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecMath(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecMEMCOPY(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
/* ExecPrgN.cpp */
extern int ExecNEXTPAGE(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
/* ExecPrgO.cpp */
/* ExecPrgP.cpp */
extern int ExecPOW(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecPREVPAGE(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecPOLYPOINTS(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
/* ExecPrgQ.cpp */
/* ExecPrgR.cpp */
extern int ExecREADCMEM(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecREADDB(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecRESET(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecREDRAW(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecRESIZEPARTS(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecRESTORESMEM(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);	// 2000.2.10
extern int ExecREADCF(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);		//Ver4 データリードライトマクロ 2002.12.16
extern int ExecRELEASEFOCUS(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);	//Ver5 RELEASEFOCUSマクロ追加
extern int ExecReadHostB(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecReadHostW(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
/* ExecPrgS.cpp */
extern int ExecSAVESCREEN(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecSAVEDB(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecSEC2HMS(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecSENDCAPTION(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecSENDDB(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecSENDKEY(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecSENDSTR(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecSETTIME(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecSHOWPAGE(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecSHOWSYSTEM(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecSTARTBUZZER(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecSTOPBUZZER(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecStrings(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecStringsW(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecSUM(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecSPRINTF(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecSETFOCUS(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecSETVIEWPOS(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecSENDCMD(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecSAVESMEM(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);	// 2000.2.10
extern int ExecSWAP(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecSWAPL(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecSHOWPAGEBCD(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);	// <NSDV6> 2004/02/20
/* ExecPrgT.cpp */
extern int ExecTIME(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
/* ExecPrgU.cpp */
extern int ExecUSORT(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
/* ExecPrgV.cpp */
/* ExecPrgW.cpp */
extern int ExecWRITECMEM(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecWRITEDB(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecWinFunc(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecWRITECF(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);		//Ver4 データリードライトマクロ 2002.12.16
extern int ExecWriteHostB(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
extern int ExecWriteHostW(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam);
/* ExecPrgX.cpp */
/* ExecPrgY.cpp */
/* ExecPrgZ.cpp */
