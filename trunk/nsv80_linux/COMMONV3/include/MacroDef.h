// MacroDef.h
//
// Macro用定義ﾌｧｲﾙ
//
// size
#define MAX_PROG_CHARS		1024
#define MAX_PROG_LINES		(MAX_PROG_CHARS/2)
#define MAX_FOR_NEST		8
// Object type
#define OM_PART		0				/* OM (CW,W,B,...) */
#define CONST_PART	1				/* constants */
#define STR_PART	2				/* strings */
#define OPE_PART	3				/* operator +,-,=,*,.. */
#define INS_PART	4				/* function SIN,COS,.. */
#define PROG_END	0xff
// Internal code
#define ICODE_IF		9
#define ICODE_ELSEIF	10
#define ICODE_ELSE		11
#define ICODE_ENDIF		12
#define ICODE_THEN		13
#define ICODE_BREAK		14
#define ICODE_CONTINUE	15
#define ICODE_EQUAL		16
#define ICODE_MINUSF	29
#define ICODE_LPRN		30
#define ICODE_RPRN		31
#define ICODE_FOR		115
#define ICODE_NEXT		241
#define ICODE_RETURN	307
#define ICODE_SPRINTF	362
#define ICODE_SPRINTFW	363

// Object flag
#define OPECODE_F	0		/* 演算子 */
#define BIT_F		1		/* Bit OM */
#define WORD_F		2		/* Word OM */
#define LONG_F		3		/* Long OM */
#define FLOAT_F		4		/* float OM */
#define DOUBLE_F	5		/* double OM */
#define STRINGS_F	6		/* strings OM */
#define CONST16_F	7		/* 16bit constant integer */
#define CONST32_F	8		/* 32bit constant integer */
#define CONSTF_F	9		/* float constant */
#define CONSTD_F	10		/* doubled constant */
#define CONSTSTR_F	11		/* strings constant */
#define BIT1_F		0x11	/* Bit OM with :4 */
#define BIT2_F		0x12	/* Bit OM with :8 */
#define BIT3_F		0x13	/* Bit OM with :12 */
#define BIT4_F		0x14	/* Bit OM with :16 */
#define BIT5_F		0x15	/* Bit OM with :20 */
#define BIT6_F		0x16	/* Bit OM with :24 */
#define BIT7_F		0x17	/* Bit OM with :28 */
#define BIT8_F		0x18	/* Bit OM with :32 */
#define LOCAL_F		0x80	/* local device */

// priority level code
#define LEVEL_IF		22	/* IF,ELSEIF */
#define LEVEL_ELSE		21	/* ELSE,ENDIF,BREAK */
#define LEVEL_DATA		20	/* OM,const,strings */
#define LEVEL_FUNC		16	/* function */
#define LEVEL_NOT		15	/* ! ~ */
#define LEVEL_MUL		14	/* * / % */
#define LEVEL_ADD		13	/* + - */
#define LEVEL_SHIFT		12	/* >> << */
#define LEVEL_CMP		11	/* <>,!=,==,>,>=,<,<=, */
#define LEVEL_AND		10	/* & */
#define LEVEL_XOR		9	/* ^ */
#define LEVEL_OR		8	/* | */
#define LEVEL_LAND		7	/* && */
#define LEVEL_LOR		6	/* || */
//#define LEVEL_FUNC		5	/* function */
#define LEVEL_ASSIGN	4	/* = */
#define LEVEL_COMMA		3	/* , */
#define LEVEL_LPRN		2	/* ( */
#define LEVEL_RPRN		1	/* ) */
#define LEVEL_NONE		0
// Error code(Builder)
#define MACRO_ERR_FORMAT		1		// ﾌｫｰﾏｯﾄｴﾗｰ
#define MACRO_ERR_VAR			2		// 変数名が不正
#define MACRO_ERR_NOLPRN		3		// 関数の次に(がない
#define MACRO_ERR_PRN			4		// ()の数が合わない
#define MACRO_ERR_COMMA			5		// ,の位置が不正
#define MACRO_ERR_FUNC			6		// 関数の引数ｴﾗｰ
#define MACRO_ERR_EQUAL			7		// 不正な代入文
#define MACRO_ERR_EOF			8		// ﾌﾟﾛｸﾞﾗﾑが途中で終わっている
#define MACRO_ERR_IF			9		// IF文の整合性ｴﾗｰ
#define MACRO_ERR_DELIMITTER	10		// , ;で区切られていない
#define MACRO_ERR_FOR			11		// FOR文の整合性ｴﾗｰ
#define MACRO_ERR_FORNEST		12		// FOR文の入れ子ｵｰﾊﾞ

typedef struct _MACRO_PROG {
	int st;				/* start position */
	int en;				/* end position */
	unsigned char type;	/* object type */
	unsigned char flag;	/* object flag */
	short code;			/* object code */
	short level;		/* priority level code */
	short nExt;			/* extra data (for sprintf) */
} MACRO_PROG,*PMACRO_PROG;

#define MAX_FUNC_NAME	32
#define MAX_ARG_CNT		6
typedef struct _MACRO_FUNC {
	_TCHAR szName[MAX_FUNC_NAME+1];		// Function name
	short code;							// Machine code
	short nArg;							// 引数の数
	unsigned short nCheck[MAX_ARG_CNT];	// 引数のチェック用
} MACRO_FUNC,*PMACRO_FUNC;
#pragma pack(2)
//      +---------------+ <-+
//      | nByteLen      |	|
//		+---------------+	|
//		| nCode			|	|
//		+---------------+	| nByteLen
//		| nFlag			|	|
//		+---------------+	|
//		| specific data |	|
//		+---------------+ <-+
//
typedef struct _MACRO_OBJ {
	short nByteLen;			// byte length of data
	unsigned short nCode;	// command code
	unsigned short nFlag;	// flag
} MACRO_OBJ,*PMACRO_OBJ;
#pragma pack()

