/************************************************************************
;
;   (C) Copyright Arphic Technology Corp. 1993-2005
;
;    Title:     Arphic Mobile Font Rasterizer
;
;    Module:    type define
;
;    Version:   1.00
;
;    Author:    Henry Huang
;
;***********************************************************************/
/*EncryptOn*/

/*#include    "alldef.h"*/

#ifndef typedefH
#define typedefH

#define HITACHI
#define codeMARK        0x80000000L
#define codeMARK1       0x80000001L
#define maxFONT         20
#define EGT_LOAD_NO_BITMAP 0x0001
#define EGT_BITMAP_GRAY    0x0002
#define NEWCRVGENSIZE   201
#define MAXINTERSECT    14

typedef char                    CHAR;
typedef unsigned char           BYTE;
typedef short int               INT16;
typedef short int               SHORT;
typedef short int               AR_WORD;
typedef short int               F2Dot14;
typedef unsigned short int      UINT16;
typedef unsigned short int      UWORD;
typedef long                    AR_INT32;
typedef long                    AR_DWORD;
typedef long                    LONG;
typedef unsigned long               AR_UINT32;
typedef unsigned long           UDWORD;
typedef double                  AR_INT64;
typedef double                  DOUBLE;
typedef double long             DDLONG;
typedef void                    AR_VOID;
typedef UINT16 *                LPWORD;
typedef AR_UINT32 *             AR_LPDWORD;
typedef void *                  LPVOID;
typedef void (* PROCPTR)();

typedef struct {
    UINT16  MinHeight;
    F2Dot14 HorizonStroke;
    F2Dot14 VerticalStroke;
    F2Dot14 SlopeStroke;
}   ADJENTRY;

typedef struct {
    UINT16   EntryCount;
    ADJENTRY Entrys[7];
}   ADJTABLE;

typedef struct {
    INT16   MinX;
    INT16   MinY;
    INT16   MaxX;
    INT16   MaxY;
    INT16   EscX;
    INT16   EscY;
}   BBOXMET;

#undef M1
typedef struct {
    F2Dot14 M11;
    F2Dot14 M12;
    F2Dot14 M21;
    F2Dot14 M22;
    INT16   TX;
    INT16   TY;
}   TRANSMAT;

typedef struct {
    UINT16  LineMode;
    INT16   y;
    INT16   xl;
    INT16   xr;
}   RASTERLINE;

typedef struct {
    INT16   y;
    INT16   xl;
    INT16   xr;
}   RASTERLINEout;

typedef struct {
    INT16   x1;
    INT16   y1;
    INT16   x2;
    INT16   y2;
}   BEZIERpoint;

typedef struct {
    AR_UINT32  ptr;
    union {
        AR_UINT32  IDset[2];
        struct {
            UINT16  ID;
            UINT16  set;
            AR_UINT32  typeface;
        }   s;
    }   u;
#ifdef  HITACHI
    LONG    off2ptr;
    AR_WORD    glyphid;
    AR_WORD    Reserved1;
#endif
}   FONT_ID;



/*---For GetEgtFont()---*/
typedef struct {
    BI_INT16   GlyphOriginX;
    BI_INT16   GlyphOriginY;
    BI_INT16   BlackBoxX;
    BI_INT16   BlackBoxY;
    BI_INT16   ReferOriginX;
    BI_INT16   ReferOriginY;
    BI_INT16   CellIncX;
    BI_INT16   CellIncY;
} CHARMET;

/*---For GetEgtFont()---*/
typedef struct  {
    BI_INT16   Height;
    BI_INT16   Ascent;
    BI_INT16   Descent;
    BI_INT16   InternalLeading;
    BI_INT16   ExternalLeading;
    BI_INT16   AveCharWidth;
    BI_INT16   MaxCharWidth;
    BI_INT16   Weight;
    BI_INT16   FirstChar;
    BI_INT16   LastChar;
    BI_INT16   DefaultChar;
    BI_INT16   BreakChar;
    BI_INT16   Italic;
    BI_INT16   Underlined;
    BI_INT16   StruckOut;
    BI_INT16   PitchAndFamily;
    BI_INT16   CharSet;
    BI_INT16   Reserved1;
    BI_INT16   MaxBoundingBox[4];
} FONTMET;

/*---For GetEgtFont()---*/
typedef struct  EGT_BITMAP_
{
    BI_INT16           Rows;
    BI_INT16           Width;
    BI_INT16           Pitch;
    BI_INT16           NumGrays;
    unsigned char*  Buffer;
    unsigned long   BufferLength;
} EGT_BITMAP;

/*---For GetEgtFont()---*/
typedef struct  EGT_FONT_
{
    BI_INT16           Code;
    BI_INT16           Height;
    BI_INT16           Width;
    BI_INT16           Reserved1;
    EGT_BITMAP      Bitmap;
    FONTMET         FontMetrics;
    CHARMET         CharMetrics;
    long            Flag;
} EGT_FONT;


/*
#define ArFunEgtSetAll       0
#define ArFunEgtRst          1
#define ArFunEgtSetWrk       2
#define ArFunEgtSetIdt       3
#define ArFunEgtSetFmt       4
#define ArFunEgtSetGray      5
#define ArFunEgtSetRotate    6
#define ArFunEgtSetSiz       7
*/
#define ArGetFntBmp 0

typedef struct  SORTER_S_ {
    AR_INT32   lastHIDX;
    AR_INT32   *orderPTR;
    AR_INT32   *topHidxPTR;
    AR_INT32   *topVPTR;
    AR_INT32   *H;
}   SORTER_S;


typedef AR_VOID (*ENTRY_FUNC)();
typedef AR_VOID (*CVGEN_FUNC)();

typedef struct  ArVarGlobalAll_
  {
    AR_INT32   numRASTERs ;

INT16           GLRemainFntDatBit ;
BYTE            GLOldIconFlag ;
BYTE            GLCurrSign ;
INT16           GLGr2Count ;
INT16           GLGr3Count ;
INT16           GLPrevPx ;
INT16           GLPrevPy ;
AR_UINT32          STstrokePtr ;
AR_UINT32          STfontDataPtr ;
AR_UINT32          tmpfontDataPtr ;
AR_UINT32          tmpstrokePtr ;
UINT16          GLCustomID ;
UINT16          GLPreCustomID ;
INT16           STfontNo ;
UINT16          STstartcode ;
UINT16          STfinalcode ;
INT16           SToutformat ;
AR_UINT32          STout_cnt ;
AR_UINT32          STout_cnt2 ;
BYTE            STerrflag ;
BYTE            STsetclp ;
INT16           GLadjustflag ;
INT16           STclp_vmin ;
INT16           STclp_hmin ;
INT16           STclp_vmax ;
INT16           STclp_hmax ;

AR_INT32*          GradeVal;
BYTE*           GradePtr;
BYTE*           GradeFlg;
AR_INT32*          SplitStk;
UINT16          GLGr2Value[16];
CHAR            GLGr3Value[16][2];
BYTE            GLVvalary[16];
FONT_ID         STfontPtr[maxFONT];
BYTE            *STworkend;
/************************* global variable *********************/
AR_INT32           GLfontsmallsize ;
INT16           sRemainBit ;
INT16           sRemainVal ;
INT16           fWidth ;
INT16           fHeight ;
AR_INT32           GLPtrCache ;
AR_INT32           GLCurrGlyphPtr ;
AR_INT32           GLCurrGlyphLen ;
INT16           GLCacheFlag ;
INT16           GLInBuffPtr ;
INT16           GLpCount ;
INT16           GLvCount ;
AR_INT32           GLBackDI ;
AR_INT32           GLGdlDataPtr ;
UINT16          GLFont_Version ;
UINT16          GLstkIDData ;
AR_INT32           GLLargeSizeFlag ;
AR_INT32           GLBackSI ;
AR_INT32           GLProcCallFlag ;
AR_INT32           GLFontDataPtr ;
AR_INT32           GLPathOrientation ;
AR_INT32           GLDoubleGrid ;
AR_INT32           GLGdlSPtr ;
AR_INT32           GLQuardScale ;
AR_INT32           GLQuardMask ;
AR_INT32           GLHalfScale ;
AR_INT32           GLScaleMask ;
AR_INT32           GLUnitScale ;
AR_INT32           GLV_Stem ;
AR_INT32           GLH_Stem ;
AR_INT32           GLS_Stem ;
AR_INT32           GLChn_Width ;
AR_INT32           GLChn_Height ;
AR_INT32           GLChn_Square ;
AR_INT32           GLFont_Max_Height ;
AR_INT32           GLFont_Max_Width ;
AR_INT32           l_path_incr ;
AR_INT32           l_path_ptr ;
AR_INT32           r_path_incr ;
AR_INT32           r_path_ptr ;
AR_INT32           GLResizeFactor ;
AR_INT32           GLResizeDirect;
AR_INT32           GLClosureType ;
UINT16          GLstkID ;
BYTE            GLFontData ;
BYTE            Reserved1 ;
BYTE            *STout_buf;
RASTERLINEout   *STout_r;
RASTERLINEout   *STout_r2;
BEZIERpoint     *STout_p;
UINT16          GLCurrWeightTable[128];
TRANSMAT        GLCurrTransMatrix;
BBOXMET         GLCurrBoundingBox;
PROCPTR         GLPseudo_Fill_Line;
/************************* global variable *********************/
BYTE            *GLGdlDataBuff;
UINT16          GLPVBuff[30];
UINT16          GLPBuff[30];
UINT16          GLVBuff[30];
UINT16          GLWeightTable[128];
UINT16          GLChn_Scal[2];
UINT16          GLChn_Trans[6];
AR_INT32           *pathbuff;
BYTE            *GLInFileBuff;
/*--------------------------------------------- Dcrva7.c global */
AR_INT32   *Spec_r1;
AR_INT32   grid ;
AR_INT32   grid_scal ;
AR_INT32   CurrentY ;
AR_INT32   ExtendY ;
AR_INT32   FirstY ;
AR_INT32   *str_ptr;
AR_INT32   *x_grid;        /*AR_INT32  x_grid[25];*/
AR_INT32   *BoundaryY;
AR_INT32   *BoundAddress;
INT16   IsQ4 ;
INT16   state ;
AR_INT32   GridOffset ;
AR_INT32   p ;
AR_INT32   *x_wrk_buf;     /*AR_INT32   x_wrk_buf[61*2];*/
AR_INT32   *y_wrk_buf;     /*AR_INT32   y_wrk_buf[60*2];*/
/*--------------------------------------------- dsplat.c */
AR_INT32   *top_d_pt[2];
AR_INT32   *splt_sav[2];
AR_INT32   *spl;           /*AR_INT32   spl[146*2]; */
AR_INT32   *seg_ptr;
INT16   pnt_flag , pathflag ;
AR_INT32   prevopty , linediff , startlin ;
AR_INT32   GridSave;
INT16   l_p_link ;
INT16   Directflag;
AR_INT32   Aa0, AAa1;
INT16   numXPT ;
INT16   cntOUT ;


SORTER_S frame;
AR_INT32   LrasterSEGs[16], RrasterSEGs[16];
AR_INT32   LHsegs[16], RHsegs[16];
AR_INT32   y , xl , xr ;
BYTE    *ip;
BYTE    xr1[2], xl1[2];
char *GLbmapbuf;
INT16 GLwidthB;
INT16 GLstartx;
INT16 GLstarty;
INT16 GLCode1;
INT16		GLBoundingMinX;
INT16		GLBoundingMinY;
INT16		GLBoundingMaxX;
INT16		GLBoundingMaxY;

BYTE    patternL[8];
BYTE    patternR[8];
BYTE    patternL1[8][2];
BYTE    patternR1[8][2];
BYTE    patternL2[8][2];
BYTE    patternR2[8][2];
BYTE    patternL3[8][2];
BYTE    patternR3[8][2];
BYTE    patternL4[8][2];
BYTE    patternR4[8][2];

AR_INT32   STerronVal, STerronVali2, GLPrevIconCnt, CurrHigh;
BEZIERpoint *STout_new;
INT16   InNewCrvgenFlag, GLAntiAlias;
INT16           GLSetRotate;
BYTE    GradeCnt, ActiveCnt;
BYTE    ActivePtr0[MAXINTERSECT + 5], ActivePtr1[MAXINTERSECT + 5];
INT16   reserved14;
BYTE    SplitStkPtr[MAXINTERSECT], SplitStkTyp[MAXINTERSECT];

AR_INT32   GLReg_r0 ;
AR_INT32   GLReg_a1 ;
AR_INT32   GLReg_a0 ;
AR_INT32   GLTrn_Inc ;
AR_INT32   GLPlineFlag ;
AR_INT32   GLLoopFlag1 ;
AR_INT32   GLPathBuffPtr ;
AR_INT32   GLPVBuffPtr ;

AR_INT32   ny , nxl , nxr ;

AR_UINT32  metricsPTR[6];
UINT16  WeightTable[128];

AR_INT32   *splt_wrk[2];
AR_INT32   *lPtr;
AR_INT32   GLRegBuff[16][2];
AR_INT32   GLGdlStack[40][2];

UINT16          STcode;
BYTE B2Rflag1;
BYTE Reserved11;
BI_INT16 BMPgrayflag, bmpflag, bmpflag1,GrayNum;

AR_VOID (*OutputEntry)();
AR_VOID (*CvGenOut)();
AR_VOID (*Xfill)();

char curve_gen_buffer[12*1024];  /*16384*/

AR_INT32 BuffHeight;
AR_INT32 BuffWidth;
AR_INT32 ClearRasterFlag;

} TArVarGlobalAll_forCurvGen, *PTArVarGlobalAll_forCurvGen;


typedef struct  ArVarCRV_
  {
AR_INT32   *Spec_r1;
AR_INT32   grid ;
AR_INT32   grid_scal ;
AR_INT32   CurrentY ;
AR_INT32   ExtendY ;
AR_INT32   FirstY ;
AR_INT32   *str_ptr;
AR_INT32   *x_grid;
AR_INT32   *BoundaryY;
AR_INT32   *BoundAddress;
AR_VOID    (*CvGenOut)();
INT16   IsQ4 ;
INT16   state ;
AR_INT32   GridOffset ;
AR_INT32   p ;
AR_INT32   *x_wrk_buf;
AR_INT32   *y_wrk_buf;
INT16   l_p_link ;
INT16   Reserved1 ;
AR_INT32   *top_d_pt[2];
AR_INT32   *splt_sav[2];
AR_INT32   *spl;
  } TArVarCRV, *PTArVarCRV;

  typedef struct {
    AR_INT32   x1, y1;
    AR_INT32   x2, y2;
    AR_INT32   x3, y3;
    AR_INT32   x4, y4;
} POSptr;


#endif
