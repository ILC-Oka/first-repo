/*
 * $(s)
 * ファイル名
 *				ArabicConverter.h
 *
 * 機能
 *				アラビア語表示の際は、前変の処理を行う。
 *
 * 主関数
 *				PreprocessString
 *
 * 著作権
 *
 * 履歴
 *				version (作成/修正日　作成/修正者)
 *				---------------------------------------------
 * @(h)			ver 1.00 ('09.01.14   fanzy)
 *					-新規開発
 *
 */

#ifndef _ARABICCONVERTER_
#define _ARABICCONVERTER_

#ifdef	__cplusplus
extern "C" {
#endif//__cplusplus

#define NIL 0x0000

typedef struct tagCombCharRep{
	long lCombSize;
	unsigned short usUnicode[4];
	unsigned short usIsolated;
	unsigned short usInitial;
	unsigned short usMedial;
	unsigned short usFinal;
} CombCharRep;

static CombCharRep charsMap[] = {
    {2, {0x0644, 0x0622, NIL, NIL}, 0xFEF5, NIL,    NIL,    0xFEF6 },  /* LAM_ALEF_MADDA */
    {2, {0x0644, 0x0623, NIL, NIL}, 0xFEF7, NIL,    NIL,    0xFEF8 },  /* LAM_ALEF_HAMZA_ABOVE */
    {2, {0x0644, 0x0625, NIL, NIL}, 0xFEF9, NIL,    NIL,    0xFEFA },  /* LAM_ALEF_HAMZA_BELOW */
    {2, {0x0644, 0x0627, NIL, NIL}, 0xFEFB, NIL,    NIL,    0xFEFC },  /* LAM_ALEF */
    {1, { 0x060C, NIL, NIL, NIL}, 0x060C, NIL,    NIL,    NIL    },    /* HAMZA */
    {1, { 0x061B, NIL, NIL, NIL}, 0x061B, NIL,    NIL,    NIL    },    /* HAMZA */
    {1, { 0x061F, NIL, NIL, NIL}, 0x061F, NIL,    NIL,    NIL    },    /* HAMZA */
    {1, { 0x0621, NIL, NIL, NIL}, 0xFE80, NIL,    NIL,    NIL    },    /* HAMZA */
    {1, { 0x0622, NIL, NIL, NIL}, 0xFE81, NIL,    NIL,    0xFE82 },    /* ALEF_MADDA */
    {1, { 0x0623, NIL, NIL, NIL}, 0xFE83, NIL,    NIL,    0xFE84 },    /* ALEF_HAMZA_ABOVE */
    {1, { 0x0624, NIL, NIL, NIL}, 0xFE85, NIL,    NIL,    0xFE86 },    /* WAW_HAMZA */
    {1, { 0x0625, NIL, NIL, NIL}, 0xFE87, NIL,    NIL,    0xFE88 },    /* ALEF_HAMZA_BELOW */
    {1, { 0x0626, NIL, NIL, NIL}, 0xFE89, 0xFE8B, 0xFE8C, 0xFE8A },    /* YEH_HAMZA */
    {1, { 0x0627, NIL, NIL, NIL}, 0xFE8D, NIL,    NIL,    0xFE8E },    /* ALEF */
    {1, { 0x0628, NIL, NIL, NIL}, 0xFE8F, 0xFE91, 0xFE92, 0xFE90 },    /* BEH */
    {1, { 0x0629, NIL, NIL, NIL}, 0xFE93, NIL   , NIL,    0xFE94 },    /* TEH_MARBUTA */
    {1, { 0x062A, NIL, NIL, NIL}, 0xFE95, 0xFE97, 0xFE98, 0xFE96 },    /* TEH */
    {1, { 0x062B, NIL, NIL, NIL}, 0xFE99, 0xFE9B, 0xFE9C, 0xFE9A },    /* THEH */
    {1, { 0x062C, NIL, NIL, NIL}, 0xFE9D, 0xFE9F, 0xFEA0, 0xFE9E },    /* JEEM */
    {1, { 0x062D, NIL, NIL, NIL}, 0xFEA1, 0xFEA3, 0xFEA4, 0xFEA2 },    /* HAH */
    {1, { 0x062E, NIL, NIL, NIL}, 0xFEA5, 0xFEA7, 0xFEA8, 0xFEA6 },    /* KHAH */
    {1, { 0x062F, NIL, NIL, NIL}, 0xFEA9, NIL,    NIL,    0xFEAA },    /* DAL */
    {1, { 0x0630, NIL, NIL, NIL}, 0xFEAB, NIL,    NIL,    0xFEAC },    /* THAL */
    {1, { 0x0631, NIL, NIL, NIL}, 0xFEAD, NIL,    NIL,    0xFEAE },    /* REH */
    {1, { 0x0632, NIL, NIL, NIL}, 0xFEAF, NIL,    NIL,    0xFEB0 },    /* ZAIN */
    {1, { 0x0633, NIL, NIL, NIL}, 0xFEB1, 0xFEB3, 0xFEB4, 0xFEB2 },    /* SEEN */
    {1, { 0x0634, NIL, NIL, NIL}, 0xFEB5, 0xFEB7, 0xFEB8, 0xFEB6 },    /* SHEEN */
    {1, { 0x0635, NIL, NIL, NIL}, 0xFEB9, 0xFEBB, 0xFEBC, 0xFEBA },    /* SAD */
    {1, { 0x0636, NIL, NIL, NIL}, 0xFEBD, 0xFEBF, 0xFEC0, 0xFEBE },    /* DAD */
    {1, { 0x0637, NIL, NIL, NIL}, 0xFEC1, 0xFEC3, 0xFEC4, 0xFEC2 },    /* TAH */
    {1, { 0x0638, NIL, NIL, NIL}, 0xFEC5, 0xFEC7, 0xFEC8, 0xFEC6 },    /* ZAH */
    {1, { 0x0639, NIL, NIL, NIL}, 0xFEC9, 0xFECB, 0xFECC, 0xFECA },    /* AIN */
    {1, { 0x063A, NIL, NIL, NIL}, 0xFECD, 0xFECF, 0xFED0, 0xFECE },    /* GHAIN */
    {1, { 0x0640, NIL, NIL, NIL}, 0x0640, 0x0640, 0x0640, 0x0640 },    /* TATWEEL */
    {1, { 0x0641, NIL, NIL, NIL}, 0xFED1, 0xFED3, 0xFED4, 0xFED2 },    /* FEH */
    {1, { 0x0642, NIL, NIL, NIL}, 0xFED5, 0xFED7, 0xFED8, 0xFED6 },    /* QAF */
    {1, { 0x0643, NIL, NIL, NIL}, 0xFED9, 0xFEDB, 0xFEDC, 0xFEDA },    /* KAF */
    {1, { 0x0644, NIL, NIL, NIL}, 0xFEDD, 0xFEDF, 0xFEE0, 0xFEDE },    /* LAM */
    {1, { 0x0645, NIL, NIL, NIL}, 0xFEE1, 0xFEE3, 0xFEE4, 0xFEE2 },    /* MEEM */
    {1, { 0x0646, NIL, NIL, NIL}, 0xFEE5, 0xFEE7, 0xFEE8, 0xFEE6 },    /* NOON */
    {1, { 0x0647, NIL, NIL, NIL}, 0xFEE9, 0xFEEB, 0xFEEC, 0xFEEA },    /* HEH */
    {1, { 0x0648, NIL, NIL, NIL}, 0xFEED, NIL,    NIL,    0xFEEE },    /* WAW */
    //{1, { 0x0649, NIL, NIL, NIL}, 0xFEEF, 0xFBE8, 0xFBE9, 0xFEF0 },  /* ALEF_MAKSURA */
    {1, { 0x0649, NIL, NIL, NIL}, 0xFEEF, NIL,    NIL, 0xFEF0 },	   /* ALEF_MAKSURA */
    {1, { 0x064A, NIL, NIL, NIL}, 0xFEF1, 0xFEF3, 0xFEF4, 0xFEF2 },    /* YEH */
    {0, { NIL, NIL, NIL, NIL}, NIL, NIL, NIL, NIL }					   /* 終端 */
  };

static unsigned short transChars[] =
  {
    0x0610,  /* ARABIC SIGN SALLALLAHOU ALAYHE WASSALLAM */
    0x0612,  /* ARABIC SIGN ALAYHE ASSALLAM */
    0x0613,  /* ARABIC SIGN RADI ALLAHOU ANHU */
    0x0614,  /* ARABIC SIGN TAKHALLUS */
    0x0615,  /* ARABIC SMALL HIGH TAH */
    0x064B,  /* ARABIC FATHATAN */
    0x064C,  /* ARABIC DAMMATAN */
    0x064D,  /* ARABIC KASRATAN */
    0x064E,  /* ARABIC FATHA */
    0x064F,  /* ARABIC DAMMA */
    0x0650,  /* ARABIC KASRA */
    0x0651,  /* ARABIC SHADDA */
    0x0652,  /* ARABIC SUKUN */
    0x0653,  /* ARABIC MADDAH ABOVE */
    0x0654,  /* ARABIC HAMZA ABOVE */
    0x0655,  /* ARABIC HAMZA BELOW */
    0x0656,  /* ARABIC SUBSCRIPT ALEF */
    0x0657,  /* ARABIC INVERTED DAMMA */
    0x0658,  /* ARABIC MARK NOON GHUNNA */
    0x0670,  /* ARABIC LETTER SUPERSCRIPT ALEF */
    0x06D6,  /* ARABIC SMALL HIGH LIGATURE SAD WITH LAM WITH ALEF MAKSURA */
    0x06D7,  /* ARABIC SMALL HIGH LIGATURE QAF WITH LAM WITH ALEF MAKSURA */
    0x06D8,  /* ARABIC SMALL HIGH MEEM INITIAL FORM */
    0x06D9,  /* ARABIC SMALL HIGH LAM ALEF */
    0x06DA,  /* ARABIC SMALL HIGH JEEM */
    0x06DB,  /* ARABIC SMALL HIGH THREE DOTS */
    0x06DC,  /* ARABIC SMALL HIGH SEEN */
    0x06DF,  /* ARABIC SMALL HIGH ROUNDED ZERO */
    0x06E0,  /* ARABIC SMALL HIGH UPRIGHT RECTANGULAR ZERO */
    0x06E1,  /* ARABIC SMALL HIGH DOTLESS HEAD OF KHAH */
    0x06E2,  /* ARABIC SMALL HIGH MEEM ISOLATED FORM */
    0x06E3,  /* ARABIC SMALL LOW SEEN */
    0x06E4,  /* ARABIC SMALL HIGH MADDA */
    0x06E7,  /* ARABIC SMALL HIGH YEH */
    0x06E8,  /* ARABIC SMALL HIGH NOON */
    0x06EA,  /* ARABIC EMPTY CENTRE LOW STOP */
    0x06EB,  /* ARABIC EMPTY CENTRE HIGH STOP */
    0x06EC,  /* ARABIC ROUNDED HIGH STOP WITH FILLED CENTRE */
    0x06ED,  /* ARABIC SMALL LOW MEEM */
	NIL      /* 終端 */
  };

#define GPI_TEXT_TYPE_NOTHING		0
#define GPI_TEXT_TYPE_LTOR			1
#define GPI_TEXT_TYPE_RTOL			2
#define GPI_TEXT_TYPE_SYMBOL		3
#define GPI_TEXT_TYPE_LTORTOSYMBOL	4
#define GPI_TEXT_TYPE_SPACE			5
#define GPI_TEXT_TYPE_LTORTOSPACE	6

#define WORK_BUFFER_SIZE		1024

#define COPY_PROCESS_STATE_INITIAL	0
#define COPY_PROCESS_STATE_MEDIAL	1

#define MAX_TRANSPARENT_SIZE		10

long PreprocessString( const unsigned short* pszSrc, long lSrcCount, unsigned short* pszDest, long lDestCount );
int IsTransparentChar( unsigned short usUnicodeChar );

#ifdef	__cplusplus
}
#endif//__cplusplus

#endif