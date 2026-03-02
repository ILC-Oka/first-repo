/************************************************************************
;
;   (C) Copyright Arphic Technology Corp. 1993-2005
;
;    Title:     Arphic Mobile Font Rasterizer
;
;    Module:    bi-lib (include file)
;
;    Version:   1.10
;
;    Author:    Koffman Huang
;
;***********************************************************************/
/*EncryptOn*/

/*******************************************************************************
    BI rasterizer library
        by Hsieh-Chih Huang 2004.10.04

    History:
    2006.05.04 modify get data function 
    2006.03.07 add local proportional v1.3.2.0
    2006.01.03 add embedded bitmap support
    2005.12.30 add proportional v1.3.1.0
    2005.11.16 add grayscale render
    2005.05.19 all new version
    2005.09.30 speed up   
    2005.11.01 speed up ArSetFont()          
*******************************************************************************/

#ifndef _BI_LIB_INCLUDED_
#define _BI_LIB_INCLUDED_

#include "platform.h"
#include "bi_types.h"
#include "bi_mono_render.h"
#include "bi_gray_render.h"
#include "bi_io.h"

/* MFONT_UNUSED is a macro used to indicate that a given parameter is not  */
/* used -- this is only used to get rid of unpleasant compiler warnings    */
#ifndef MFONT_UNUSED
#define MFONT_UNUSED( arg )  ( (arg) = (arg) )
#endif

/*******************************************************************************
    Mobile font version
*******************************************************************************/
#define BI_MBF_VERSION_MAJOR        1
#define BI_MBF_VERSION_MINOR        6
#define BI_MBF_VERSION_RELEASE      1
#define BI_MBF_VERSION_BUILD        0

#define BI_ENGINE_VERSION_MAJOR     2
#define BI_ENGINE_VERSION_MINOR     11
#define BI_ENGINE_VERSION_RELEASE   17
#define BI_ENGINE_VERSION_BUILD     0

#define VERSION_VALUE( M,I,R,B )    (M*1000000+I*10000+R*100+B)
/*******************************************************************************
    Option define
*******************************************************************************/
#define BI_STROKE_NO_COMPRESS       0
#define BI_STROKE_UNCOMPRESS_MODULE 1
#define BI_RELOCATE_MODULE          1
#define BI_RESIZE_MODULE            1
#define BI_DOUBLE_BUFFER_MODE       0
#define BI_FOR_SUBPIXEL             0
#define BI_FOR_MONOCHROME           1
#define BI_PROPORTIONAL_SUPPORT     1
/* If enable bitmap , should also enable code system */
/*********************************
 * Please modify this macro in platform.h
 * #define BI_EMBEDED_BMP_SUPPORT      0
 *********************************/
#define BI_FONT_LINK_SUPPORT        1
#define BI_CODE_SYSTEM_SUPPORT      1
#define BI_MAPPING_TABLE_SUPPORT    1
#define BI_METRICS_SUPPORT          0

/*******************************************************************************
    Option define for developer
*******************************************************************************/
#define BI_CALLBACK_ROUTINE         1

/* other option define
BI_BEARING_POSITION_SUPPORT define in file "bi_render.h"
BI_TRANSFORM_SUPPORT        define in file "bi_render.h"
*/

/*******************************************************************************
    Error code
*******************************************************************************/
/* BI_ERROR_XXX */
#define BI_ERROR_INSUFFICIENT_WORKING_BUFFER	    -1
#define BI_ERROR_UNICODE_MAPPING_TABLE_NOT_FOUND    -2
#define BI_ERROR_GET_GLYPH_INDEX_ERROR              -3
#define BI_ERROR_ID_NOT_FOUND                       -4
#define BI_ERROR_INVALID_SIZE_HEIGHT                -5
#define BI_ERROR_INVALID_SIZE_WIDTH                 -6
#define BI_ERROR_GET_DATA_FUNCTION_NOT_FOUND        -7
#define BI_ERROR_GLYPH_TRUNCATION                   -8
#define BI_ERROR_GET_FONT_DATA_ERROR                -9
#define BI_ERROR_GET_CHAR_WIDTH_ERROR               -10
#define BI_ERROR_INSUFFICIENT_GLYPH_BUFFER_SIZE     -11
#define BI_ERROR_GET_FONT_METRICS_TABLE_FAULT       -12
#define BI_ERROR_CHARSET_NOT_SUPPORT                -13
#define BI_ERROR_INSUFFICIENT_HINTING_BUFFER        -14
#define BI_ERROR_MISSING_CHARACTER                  -15
#define BI_ERROR_GET_STROKE_WIDTH                   -16
#define BI_ERROR_GET_GRAY_ADJ_TABLE                 -17
#define BI_ERROR_GET_GLOBEL_TABLE                   -18
#define BI_ERROR_CODE_NOT_FOUND_IN_TABLE            -19
#define BI_ERROR_RBM_ENDIANMISMATCH                 -20
#define BI_ERROR_RBM_INSUFFICIENT_WORKING_BUFFER    -21
#define BI_ERROR_MBF_VERSION_INCOMPATABLE           -22
#define BI_ERROR_GRAY_ADJ_STROKE_BUFFER_OVERFLOW    -23

/* BI_SET_CHARSET_XXX */
#define BI_SET_CHARSET_LATIN_1                      0
#define BI_SET_CHARSET_BIG5                         1
#define BI_SET_CHARSET_SJIS	                    2
#define BI_SET_CHARSET_GB2312                       3
#define BI_SET_CHARSET_KSC                          4
#define BI_SET_CHARSET_SEQ                          0xfffe
#define BI_SET_CHARSET_UNICODE                      0xffff

/* BI_STYLE_XXX (same as FontMetrics style define) */
#define BI_STYLE_REGULAR                            0
#define BI_STYLE_ITALIC                             ( 1L << 0 )
#define BI_STYLE_BOLD                               ( 1L << 1 )
#define BI_STYLE_OUTLINE                            ( 1L << 2 ) 

/* BI_OUTPUT_FORMAT_XXX */
#define BI_OUTPUT_FORMAT_NORMAL_BITMAP              0

/* BI_SET_GRAY_XXX */
#define BI_SET_GRAY_MONOCHROME                      0
#define BI_SET_GRAY_GRAYSCALE_4                     1
#define BI_SET_GRAY_GRAYSCALE_256                   2
#define BI_SET_GRAY_SUBPIXEL_RGB                    3
#define BI_SET_GRAY_SUBPIXEL_BGR                    4
#define BI_SET_GRAY_SUBPIXEL_VRGB                   5
#define BI_SET_GRAY_SUBPIXEL_VBGR                   6

/* BI_SET_ROTATE_XXX */
#define BI_SET_ROTATE_NORMAL                        0
#define BI_SET_ROTATE_CLOCKWISE_90                  1
#define BI_SET_ROTATE_CLOCKWISE_180                 2
#define BI_SET_ROTATE_CLOCKWISE_270                 3


/*******************************************************************************
    Define stroke status value as below:
       0     --> position not adjuest
       1~8   --> position offset
                     1 2 3
                     4 0 5
                     6 7 8
       9     --> not available stroke
       10    --> exchange stroke
       11~14 --> reserve
       15    --> no any adjuestment
*******************************************************************************/
#define BI_STROKE_STATUS_NO_OFFSET              0
#define BI_STROKE_STATUS_OFFSET_TOP_LEFT        1
#define BI_STROKE_STATUS_OFFSET_TOP_MIDDLE      2
#define BI_STROKE_STATUS_OFFSET_TOP_RIGHT       3
#define BI_STROKE_STATUS_OFFSET_MIDDLE_LEFT     4
#define BI_STROKE_STATUS_OFFSET_MIDDLE_RIGHT    5
#define BI_STROKE_STATUS_OFFSET_BOTTOM_LEFT     6
#define BI_STROKE_STATUS_OFFSET_BOTTOM_MIDDLE   7
#define BI_STROKE_STATUS_OFFSET_BOTTOM_RIGHT    8
#define BI_STROKE_STATUS_NOT_AVAILABLE          9
#define BI_STROKE_STATUS_EXCHANGE_STROKE       10
#define BI_STROKE_STATUS_SUBSTROKE_ADJUESTMENT 11
#define BI_STROKE_STATUS_ADD_POINT             12
#define BI_STROKE_STATUS_MINUS_POINT           13
#define BI_STROKE_STATUS_CUSTOM_WIDTH          14
#define BI_STROKE_STATUS_NO_ADJUESTMENT        15
/* globel operation for develop tool */
#define BI_STROKE_GLOBEL_MOVE                  16       /* a , (b,c)->(d,e) */
#define BI_STROKE_GLOBEL_EXCHANGE_STROKE       17       /* a , b -> c */
#define BI_STROKE_GLOBEL_SUBSTROKE_MOVE        18       /* a , b , (c,d)->(e,f) */
/* control point operation */
#define BI_STROKE_CONTROL_STROKE_MOVE          19       /* n , dx, dy */
#define BI_STROKE_CONTROL_POINT_MOVE           20       /* n , cn , dx , dy */
/* proportional information */
#define BI_PROPORTIONAL_GLOBEL                 21       /* OrgX,OrgY,AdvX ,after v1.4.0.0 */
#define BI_PROPORTIONAL_LOCAL                  22       /* OrgX,AdvX */
#define BI_PROPORTIONAL_LOCAL_EX               23       /* OrgX,OrgY,AdvX ,after v1.4.0.0 */
#define BI_GLYPH_OFFSET_GLOBEL                 24       /* OffX,OffY ,after v1.4.0.0 */
#define BI_STROKE_STATUS_EXCHANGE_STROKE_EX    25       /* 4-bytes for stroke ID */

/* for BI file */
#define BI_SEGMENT_NUM                        1024      /* 4byte*1024 = 1kbyte */
#define BI_SEGMENT_FACTOR                        6      /* BI_MAX_SEQ_CODE/BI_SEGMENT_NUM , 2^6 = 64 */
#define BI_MAX_SEQ_CODE                      65536
#define BI_MAX_STROKE_NUM_OF_ONE_CHAR           64      /* 2005.11.21 */
#define BI_MAX_ADJUEST_COUNT                 256*2
#define BI_HEADER_SIZE                         610
#define BI_FONT_DATA_HEADER_SIZE      (2*4)+1024*4      /* (2*4) + (MAX_ADJUEST_SIZE*4) + (SEGMENT_NUM*4) */
#define BI_STROKE_FORMAT_SIZE                    4      /* 201~14280 */
#define BI_FREQ_STROKE_FORMAT_SIZE               3      /* 0~201 */
#define BI_STROKE_FORMAT_SIZE_EX                 3      /* 201~14280 for Exchange stroke */
#define BI_FREQ_STROKE_FORMAT_SIZE_EX            2      /* 0~201 for Exchange stroke */

#define BI_MAX_SIZE                            255      /* monochrome Max size */
#define BI_GRAYSCALE_MAX_SIZE                  128      /* for grayscale Max size */ 
#define BI_MAX_LEN                             256
#define BI_MAX_FONT                              9      /* 2005.11.21 */
#define BI_MAX_SUB_ICON                         16      /* 2005.11.21 */
#define MAX_CONTROL_POINT                      256      /* 2006.01.25 */
#define BI_MAX_STATUS                           28      /* last status(BI_MAX_STATUS-1) is reserved, 2005.11.21 */
#define BI_MAX_ADD_POINT                       128      /* value 128 = 64 point */
#define BI_MAX_DEL_POINT                       128      /* value 128 = 64 point */
#define BI_GLYPH_BUFFER_SIZE                  2048      /* for compress glyph data */

/* for MET table */
#define BI_MET_HORIZONTAL_LABEL_1               'M'
#define BI_MET_HORIZONTAL_LABEL_2               'E'
#define BI_MET_HORIZONTAL_LABEL_3               'T'
#define BI_MET_HORIZONTAL_LABEL_4               'H'
#define BI_MET_HORIZONTAL_VERSION_MAJOR         1
#define BI_MET_HORIZONTAL_VERSION_MINOR         0
#define BI_MET_HORIZONTAL_VERSION_RELEASE       0
#define BI_MET_HORIZONTAL_VERSION_BUILD         1
#define BI_MET_HORIZONTAL_BLOCK_NUM             256
#define BI_BI_MET_HORIZONTAL_MAX_SEQ_CODE       65536
#define BI_MET_HORIZONTAL_ENTRY_COUNT           256     /* BI_BI_MET_HORIZONTAL_MAX_SEQ_CODE/BI_MET_HORIZONTAL_BLOCK_NUM */
#define BI_MET_HORIZONTAL_FIELD_SIZE            2
#define BI_MET_HORIZONTAL_FIELD_COUNT           4
#define BI_MET_HORIZONTAL_ENTRY_SIZE            8       /* BI_MET_HORIZONTAL_FIELD_SIZE*BI_MET_HORIZONTAL_FIELD_COUNT */

/* for globel table */
#define BI_GLOBEL_ATTR_TYPE_MONO_STROKE_WIDTH   1
#define BI_GLOBEL_ATTR_TYPE_CHAR_ATTR           2
#define BI_GLOBEL_TABLE_LABEL_1                 'G'
#define BI_GLOBEL_TABLE_LABEL_2                 'B'
#define BI_GLOBEL_TABLE_LABEL_3                 'L'
#define BI_GLOBEL_TABLE_LABEL_4                 'T'
#define BI_GLOBEL_TABLE_ID                      'G'+('B'<<8)+('L'<<16)+('T'<<24)
#define BI_GLOBEL_TABLE_VERSION_MAJOR           1
#define BI_GLOBEL_TABLE_VERSION_MINOR           0
#define BI_GLOBEL_TABLE_VERSION_RELEASE         0
#define BI_GLOBEL_TABLE_VERSION_BUILD           0
#define BI_GLOBEL_TABLE_BLOCK_NUM               256
#define BI_BI_GLOBEL_TABLE_MAX_SEQ_CODE         65536
#define BI_GLOBEL_TABLE_ENTRY_COUNT             256     /* BI_BI_MET_HORIZONTAL_MAX_SEQ_CODE/BI_MET_HORIZONTAL_BLOCK_NUM */
#define BI_GLOBEL_TABLE_BLOCK_INDEX_SIZE        2
#define BI_GLOBEL_TABLE_MAX_ATTRIBUTE_COUNT     64
#define BI_GLOBEL_TABLE_ATTRIBUTE_UNIT_SIZE     2

/* for tables index table */
#define BI_TABLE_INDEX_LABEL_1                  'T'
#define BI_TABLE_INDEX_LABEL_2                  'I'
#define BI_TABLE_INDEX_LABEL_3                  'D'
#define BI_TABLE_INDEX_LABEL_4                  'X'
#define BI_TABLE_INDEX_ID                       'T'+('I'<<8)+('D'<<16)+('X'<<24)
#define BI_TABLE_INDEX_VERSION_MAJOR            1
#define BI_TABLE_INDEX_VERSION_MINOR            0
#define BI_TABLE_INDEX_VERSION_RELEASE          0
#define BI_TABLE_INDEX_VERSION_BUILD            0

/* for gray adj table */
#define BI_GRAY_ADJ_LABEL_1                     'G'
#define BI_GRAY_ADJ_LABEL_2                     'A'
#define BI_GRAY_ADJ_LABEL_3                     'D'
#define BI_GRAY_ADJ_LABEL_4                     'J'
#define BI_GRAY_ADJ_ID                          'G'+('A'<<8)+('D'<<16)+('J'<<24)
#define BI_GRAY_ADJ_VERSION_MAJOR               1
#define BI_GRAY_ADJ_VERSION_MINOR               0
#define BI_GRAY_ADJ_VERSION_RELEASE             0
#define BI_GRAY_ADJ_VERSION_BUILD               0
#define BI_GRAY_ADJ_DENSITY_DEFAULT             64
#define BI_GRAY_ADJ_BOLD_WIDTH_DEFAULT          64
#define BI_GRAY_ADJ_FONT_TYPE_DEFAULT           0       /* 0 --> Round , 1--> Round_Gothic */
#define BI_GRAY_ADJ_LETTER_SIZE_DEFAULT         256
#define BI_GRAY_ADJ_WIDTH_DEFAULT               15
#define BI_GRAY_ADJ_MAX_STROKE_BUFFER           64      /* bytes */

/* for width table */
#define BI_MONO_WIDTH_TABLE_LABEL_1             'M'
#define BI_MONO_WIDTH_TABLE_LABEL_2             'W'
#define BI_MONO_WIDTH_TABLE_LABEL_3             'D'
#define BI_MONO_WIDTH_TABLE_LABEL_4             'T'
#define BI_MONO_WIDTH_TABLE_ID                  'M'+('W'<<8)+('D'<<16)+('T'<<24)
#define BI_MONO_WIDTH_TABLE_VERSION_MAJOR       1
#define BI_MONO_WIDTH_TABLE_VERSION_MINOR       0
#define BI_MONO_WIDTH_TABLE_VERSION_RELEASE     0
#define BI_MONO_WIDTH_TABLE_VERSION_BUILD       0

#define BI_FLAG_GET_FONT_NO_EMBEDDED_BITMAP     ( 1L<<0 )     

/* FONT_FLAG */
#define BI_FONT_FLAG_BITMAP_1BIT_TO_8BIT        ( 1L<<0 )

/* BI_OPTION_FLAG_XXX */
#define BI_OPTION_FLAG_MONO_ODD_USE_EVEN_SIZE      ( 1L<<0 )
#define BI_OPTION_FLAG_HIGHT_SPEED_GRAYSCALE_MODE  ( 1L<<2 )
#define BI_OPTION_FLAG_USE_DEFAULT_CHAR            ( 1L<<3 )
#define BI_OPTION_FLAG_EXTEND_FIX_PITCH_ADVX_WHEN_BOLD   ( 1L<<4 )

/* BI_FLAG_XXX (for font metrics flags)*/
#define BI_FLAG_SCALABLE			   ( 1L << 0 )
#define BI_FLAG_FIXED_SIZES			   ( 1L << 1 )
#define BI_FLAG_PROPORTIONAL			   ( 1L << 2 )
#define BI_FLAG_HORIZONTAL			   ( 1L << 3 )
#define BI_FLAG_VERTICAL			   ( 1L << 4 )
#define BI_FLAG_KERNING				   ( 1L << 5 )
#define BI_FLAG_COMPLEX_SCRIPT			   ( 1L << 6 )
#define BI_FLAG_HAVE_DEFAULT_CHAR		   ( 1L << 7 )

/*******************************************************************************
    Define Header (as same as VCFT)
*******************************************************************************/
#define HEAD_55AA                                0
#define HEAD_VER                                 2
#define HEAD_TOTALSIZE                           4
#define HEAD_EGTMARK                             8
#define HEAD_MARK                               24
#define HEAD_CUSTOM_ID                          56
#define HEAD_CHARSET                            58
#define HEAD_TYPEFACE                           60
#define HEAD_USED                               64     /* set 0xff */
#define HEAD_RESERVED1                         140     /* set 0xff */
#define HEAD_BI_TABLE_IDX_PTR                  148     /* for BI */
#define HEAD_FONT_METRICS_PTR                  152     /* for BI */
#define HEAD_BI_FONT_LINK_ID                   156     /* for BI */
#define HEAD_BI_DATA_PTR                       160     /* for BI */
#define HEAD_BI_GLYPH_PTR                      164     /* for BI */
#define HEAD_BI_ADJ_PTR                        168     /* for BI */
#define HEAD_BI_MET_PTR                        172     /* for BI */
#define HEAD_BI_BMP_PTR                        176     /* for BI */
#define HEAD_BI_MAP_PTR                        180     /* for BI */
#define HEAD_GRID_STR                          184     /* set 0x00 */
#define HEAD_OTHERS                            188
/* total 610 */

/*******************************************************************************
                                  Type define
*******************************************************************************/
#if BI_CALLBACK_ROUTINE

#define BI_GET_DATA_ROM_MODE                    0x00000000
#define BI_GET_DATA_FILE_MODE                   0x00000001
#define BI_GET_DATA_USER_DEFINE                 0xffffffff

#if BI_BITMAP_FONT_CACHE
typedef struct {
    BI_BYTE        *cachebuff;      /* cache buff size=cachenodecount*(2^cachenodesize+2)+2^entrycount*48*/
    BI_INT32       entrycount;      /* 8=256,9=512,10=1024,11=2048,12=4096*/
    BI_INT32       cachenodecount;  /* can be 1024,1025,....,8192,...*/
    BI_INT32       cachenodesize;   /* must be 4=16,5=32,...,10=1024*/
}   ArsCacheBuff;

typedef struct {
    BI_UINT16      startcode;
    BI_UINT16      finalcode;
    BI_UINT16	   max_cachesize;
    BI_BYTE        enable;          /* 0=disable,1=enable and reset*/
    BI_BYTE        padding[2];
}   ArsCacheStatus;
#endif

typedef struct ArGetDataFunctions_
{
    BI_INT32            Mode;
    BI_VOID*            Instance;
    BIGetDataFunc       GetDataToBuffer;    /* get data to buffer */
#if FOR_ROM_POINTER_ACCESS
    BIGetDataFunc       GetDataDirect;      /* Access data direct on RAM(ROM) */
#endif    

} ArGetDataFunctions;
#endif

#if BI_EMBEDED_BMP_SUPPORT
typedef struct RbmInstanceForMfont_
{
    ArGetDataFunctions* MfontGetDataFuncs;
    BI_INT32            RbmDataOffset;
    BI_INT32            EmBmpFlag;          /* embedded bitmap size flag */
    BI_INT32            CodeType;           /* 1-->Unicode, 2-->Native */
    BI_BYTE*            RbmpInfo;           /* Rbm engine working buffer*/
} RbmInstanceForMfont;
#endif

typedef struct {
    BI_UINT32           ptr;
    union {
        BI_UINT32       IDset[2];
        struct {
            BI_UINT16   ID;
            BI_UINT16   charset;
            BI_UINT32   typeface;
        }   s;
    }   u;
}   Font_ID;

typedef  struct  TArFontMetrics_
{
    BI_UINT16           FontID;             /* Unique font ID             */
    BI_BYTE             padding1[2];        /* unused,just for four byte alignment padding */
    BI_BYTE             FontName[128];
    BI_BYTE             FamilyName[64];
    BI_BYTE             SubFamilyName[64];
    BI_UINT32           Flag;               /* BI_FLAG_XXX ,bit set       */
    BI_UINT16           UnitsPerEM;         /* EM square size             */
    BI_UINT16           FontHeight;         /* Ascender-Descender */
    BI_INT16            Ascender;           /* usually positive           */
    BI_INT16            Descender;          /* usually native             */
    BI_UINT16           InternalLeading;
    BI_UINT16           LineGap;            /* ExternalLeading            */
    BI_UINT16           Spacing;            /* Char spacing */
    BI_INT16            MaxAdvanceWidth;
    BI_INT16            MaxAdvanceHeight;
    BI_INT16            UnderlinePosition;                                              
    BI_UINT16           UnderlineThickness;
    BI_INT16            StruckOutPosition;
    BI_BYTE             padding2[2];        /* unused,just for four byte alignment padding */
    BI_INT16            MaxBoundingBox [4]; /* MinX,MinY,MaxX,MaxY        */
    BI_UINT32           Weight;             /* BI_WEIGHT_XXX              */
    BI_UINT32           Style;              /* BI_STYLE_XXX , bit set     */
    BI_UINT32           UnicodeRange[4];    /* 0:Bits 0-31,1: Bits 32-63,2:
                                               Bits 64-95,3: Bits 96-127 ,
                                               bit set, truetype compatible */
    BI_UINT32           CodePageRange[2];   /* 0:Bits 0-31,1:Bits 32-63 ,
                                               bit set, truetype compatible */
    BI_UINT16           NumGlyphs;          /*include spaces              */
    BI_UINT16           FirstChar;          /* coding by font charset     */
    BI_UINT16           LastChar;           /* coding by font charset     */
    BI_UINT16           DefaultChar;        /* missing char               */
    BI_UINT16           BreakChar;          /* next line char             */
    BI_UINT16           NumFixedSizes;      /* number of embedded bitmap sizes */
    BI_UINT16*          FixedSizes;         /* n*2=height,(n*2)+1=width   */
} TArFontMetrics,*PTArFontMetrics;

typedef struct {
    /* fixed internal data */
    BI_INT32            MinSeqCode;
    BI_INT32            MaxSeqCode;
    BI_INT32            SegmentOffset;
    BI_INT32            FontMetricsPtr;
    BI_INT32            FontDataPtr;
    BI_INT32            AdjDataPtr;
    BI_INT32            GAdjPtr;
#if BI_FOR_GRAYSCALE_WIDTH_CONTROL
    BI_INT32            GWidthPtr;
    BI_INT16            Gray_Stroke_Width00_Mapping_Value;
    BI_INT16            Gray_Stroke_Width01_Mapping_Value;
    BI_INT16            Gray_Stroke_Width10_Mapping_Value;
    BI_INT16            Gray_Stroke_Width11_Mapping_Value;
#endif   
    BI_INT32            MonoWidthPtr;
    BI_INT32            GlobelPtr;
#if BI_PROPORTIONAL_SUPPORT
    BI_INT32            MetDataPtr;
    BI_INT32            orgx;
    BI_INT32            orgy;
    BI_INT32            advx;
    BI_INT32            CoordMode;                     /* 0 --> Mode1, 1 --> Mode2 */
#endif
#if BI_EMBEDED_BMP_SUPPORT
    RbmInstanceForMfont RbmInstance;
#else    
    BI_INT32            RbmDataOffset;
#endif
#if BI_FONT_LINK_SUPPORT
    BI_INT32            FontLinkID;
#endif    
    BI_INT32            GlyphDataPtr;
    BI_INT32            AdjMinSeqCode;
    BI_INT32            AdjMaxSeqCode;
    BI_INT32            AdjSegmentOffset;
    BI_INT32            AdjustSizesCount;
    BI_INT32            AdjustSizes[BI_MAX_ADJUEST_COUNT];
    BI_INT32            Org_Height;
    BI_INT32            Org_Width;
    /* variable internal data */
    BI_INT32            Height;
    BI_INT32            Width;
    BI_INT32            AdjustFlag;
    /* tempary ---glyph buffer */
    BI_BYTE*            glyph;
    BI_Raster           raster;
    BI_Raster_Funcs     raster_func;
    BI_INT16            AddPointCount; 
    BI_INT16            DeletePointCount;
    BI_UBYTE            AddPoints[BI_MAX_ADD_POINT];    /*128*/
    BI_UBYTE            DeletePoints[BI_MAX_DEL_POINT]; /*128*/
    /* for header */
    BI_UBYTE            MBF_Version_Major;
    BI_UBYTE            MBF_Version_Minor;
    BI_UBYTE            MBF_Version_Release;
    BI_UBYTE            MBF_Version_Build;
    BI_UINT32           DisplayType;
    BI_UINT32           GlyphType;
    BI_UINT32           Most_Freq_Stroke;
#if BI_CODE_SYSTEM_SUPPORT
    BI_UINT32           Codepage;
#endif    
    BI_BYTE             FaceName[16];
    BI_UBYTE            BoldV;
    BI_UBYTE            BoldH;
    BI_UBYTE            BoldS;
    BI_UBYTE            PaddingByte;        /* unused,just for four byte alignment padding */
#if BI_BEARING_POSITION_SUPPORT
    BI_INT16            BearingX;
    BI_INT16            BearingY;
#endif
    BI_INT32            GrayLevel;     
#if BI_MAPPING_TABLE_SUPPORT
    BI_INT32            MapTableOffset;
    /* Cached info for BIgetGlyIdxU () */
    BI_UINT32           LastMapOffs;
    BI_UINT16           LastMapType;
    BI_UINT16           LastMapSegCount;
    #define BI_LASTMAPSEG_CACHESIZE 36
    BI_UINT16           LastMapSegInfo [BI_LASTMAPSEG_CACHESIZE *3];
#endif
    /* working buffer */
    BI_BYTE*            RasterWorkBuf;
    BI_INT32            RasterWorkBufferLength;
    /* Transform */
#if BI_TRANSFORM_SUPPORT
    BI_Matrix           matrix;
#endif
#if BI_CALLBACK_ROUTINE
    ArGetDataFunctions* GetDataFuncs;
#endif
    BI_INT16            GlyphOffestX;
    BI_INT16            GlyphOffestY;
    BI_INT16            OffsetX;
    BI_INT16            OffsetY;
    TArFontMetrics      FontMetrics;
    BI_UINT16           BaseSize;
    BI_UBYTE            Padding2[2];        /* unused,just for four byte alignment padding */
    BI_UINT32           option_flags;
    BI_INT32            flags;
#if BI_BITMAP_EMBOLDEN_SUPPORT
    BI_UBYTE            NoEmboldenFlag;
    BI_UBYTE            RegularBoldV;
    BI_UBYTE            RegularBoldH;
    BI_UBYTE            RegularBoldS;
    BI_INT32            fix_pitch_move_glyph_when_bold_flags;
    BI_INT32            BitmapEmboldenFlag;
#endif
} BI_InternalFormat,*PBI_InternalFormat;

typedef struct {
    BI_UINT32           StrokeNo;
    BI_UBYTE            px;
    BI_UBYTE            py;
    BI_UBYTE            StatusIndex;        /* 0xff-->no status */
    BI_BYTE             padding;            /* unused,just for four byte alignment padding */
} BI_StrokeFormat;

typedef struct {                            /* must four byte alignment */
    BI_INT32            SubstrokeAdjFlag;
    BI_UBYTE            StrokeAdj[BI_MAX_SUB_ICON]; /* 0 --> the stroke ,1~ --> substroke 1*/
    BI_UBYTE            BoldValueV[BI_MAX_SUB_ICON];
    BI_UBYTE            BoldValueH[BI_MAX_SUB_ICON];
    BI_UBYTE            BoldValueS[BI_MAX_SUB_ICON];
    BI_INT16            KeyPointAdjX;       /* offset +/- */
    BI_INT16            KeyPointAdjY;
    BI_BYTE             ControlPointAdjX[MAX_CONTROL_POINT];
    BI_BYTE             ControlPointAdjY[MAX_CONTROL_POINT];
#if BI_FOR_GRAYSCALE_WIDTH_CONTROL
    /* for grayscale width control */
    BI_BYTE             Gray_Stroke_Width_Buffer[BI_GRAY_ADJ_MAX_STROKE_BUFFER];
#endif
}
BI_StatusFormat;




typedef struct  TArCharMetrics_
{
    BI_INT16            OriginX;	        /* origin X postion of font in buffer */
    BI_INT16            OriginY;            /* origin Y postion of font in buffer */
    BI_INT16            Advance;            /* next character origin distance */
    BI_INT16            BBoxUpperLeftX;     /* bbox upper left X position */
    BI_INT16            BBoxUpperLeftY;     /* bbox upper left Y position */
    BI_UINT16           BBoxWidth;          /* bbox horizontal width */
    BI_UINT16           BBoxHeight;         /* bbox vertical height */
/* unused ,just for four byte alignment padding */
    BI_BYTE 	        padding[2];
} TArCharMetrics,*PTArCharMetrics;


typedef struct {
    /* stroke data */
    BI_INT16            StrokeCount;
    BI_INT16            pitch;
    BI_INT16            BuffWidth;          /* buffer width  */
    BI_INT16            BuffHeight;         /* buffer height */
    BI_BYTE*            bitmap;
    /* internal use */
    BI_BYTE*            WorkBuffer;
    BI_INT32            WorkBufferLength;
    BI_INT32            WorkBufPtr;         /* freeden memory, should point to RasterWorkBuf */
    BI_INT32            AvailabileFonts; 
    BI_StrokeFormat     *Strokes;
    BI_StatusFormat     *Status;
    BI_UINT32            StatusCount;
    Font_ID             *ID[BI_MAX_FONT];
    BI_InternalFormat   *BI_Internal;
    BI_InternalFormat   *BI_Internals[BI_MAX_FONT];
#if !BI_STROKE_NO_COMPRESS
    BI_BYTE             *GlyphDataBuffer;
#endif
#if BI_CALLBACK_ROUTINE
    ArGetDataFunctions  *GetDataFuncs;
#endif
#if BI_FILE_ACCESS_SUPPORT
    FileAccessInstance  FileAccessInst;
#endif
    BI_INT32            ClearRasterFlag;
    BI_INT32            style_flag;
    BI_INT32            style_outline_width;

#if BI_FOR_MULTI_TASKING_OPTION
    /* used for record ArSetFont multi tasking */
    BI_UINT16           multi_ID;	        /* switch font by ID          */
    BI_UINT16           multi_CharSet;          /* BI_SET_CHARSET_XXX         */
    BI_UINT32           multi_Style;            /* BI_STYLE_XXX , bit set     */
    BI_UINT32           multi_OutlineWidth;     /* For Outline style          */
    BI_UINT32           multi_OutputFormat;     /* BI_OUTPUT_FORMAT_XXX       */
    BI_UINT16           multi_GrayLevel;        /* BI_SET_GRAY_XXX            */
    BI_UINT16           multi_Rotate;           /* BI_SET_ROTATE_XXX          */
    BI_UINT16           multi_Width;            /* set char width             */
    BI_UINT16           multi_Height;           /* set char height            */
    BI_UINT32           multi_flag;             /* set option flag            */
#endif

#if BI_FOR_PROBLEM_FILE_ACCESS
    /* file access buffer */
    BI_UBYTE            FileAccessBuffer[512];
#endif

#if BI_BITMAP_FONT_CACHE
    BI_INT32 MAX_HASH_GROUP;
    BI_INT32 MAX_CACHE_NODESIZE;
    BI_INT32 CACHE_NODESHIFT;
    BI_INT32 MAX_CACHE_NODE;
    BI_UINT32 *ArvHTable_check;
    BI_INT16  *ArvHTable_ptr;
    BI_BYTE   *ArvHTable_lru_ptr;
    BI_BYTE   *ArvCacheBuff;
    BI_INT16  *ArvCacheNode;
    ArsCacheStatus ArvCacheStatus3;
    BI_UINT32 *ArvCacheNodeCnt;
    BI_INT16  *ArvFreeHead;
    /* for multi-tasking */
    BI_INT32  multi2_height;
    BI_INT32  multi2_width;
    BI_INT32  multi2_GrayLevel;
    BI_UINT32 multi2_option_flags;
    BI_UINT16 multi2_id;
    /* for multi-tasking */
    BI_UINT16  GLIDidx;
#endif

} BI_FontFormat,TArVarGlobalAll,*PTArVarGlobalAll;



/*Unicode encoding must need code table,
  the font size bigger than native encoding*/
typedef struct  ArFontInfo_
{
    /* used for ArInitFont*/
    BI_UINT16           RomCount;           /* rom count                  */
    BI_UINT16           FontCount;          /* available fonts count      */
    BI_BYTE*            RomAddr;            /* rom starting address array */
    BI_BYTE*            WorkBuff;           /* working buffer             */
    BI_UINT32           WorkBuffSize;       /* working buffer size        */
    /* get data callback functions */
    ArGetDataFunctions GetDataFunc;
    /* Output ,feedback from ArInitFont */
    BI_UINT16*          FontIDList;         /* all ID list array that
                                                   available fonts            */

    /* used for ArSetFont*/
    BI_UINT16           ID;	            /* switch font by ID          */
    BI_UINT16           CharSet;            /* BI_SET_CHARSET_XXX         */
    BI_UINT32           Style;              /* BI_STYLE_XXX , bit set     */
    BI_UINT32           OutlineWidth;       /* For Outline style */
    BI_UINT32           OutputFormat;       /* BI_OUTPUT_FORMAT_XXX       */
    BI_UINT16           GrayLevel;          /* BI_SET_GRAY_XXX            */
    BI_UINT16           Rotate;             /* BI_SET_ROTATE_XXX          */
    BI_UINT16           Width;              /* set char width             */
    BI_UINT16           Height;             /* set char height            */
    BI_UINT32           flag;               /* set option flag            */

    /* Only for internal use */
    TArVarGlobalAll Internal;               /*buffer for global variable,
                                              refer to struct TArVarGlobalAll*/
} TArFontInfo, *PTArFontInfo;

typedef struct  ArCharInfo_
{
    /* Input ,used for ArGetFont */
    BI_UINT16           Code;               /* char code                  */
    BI_UINT16           BuffWidthB;         /* width of output bitmap buffer
                                                   in bytes                   */
    BI_BYTE*            BmpBuff;            /* output bitmap buffer       */
    BI_UINT32           BuffHeight;         /* height of output bitmap buffer */
    BI_INT16            StartX;             /* set origin X */
    BI_INT16            StartY;             /* set origin Y */
    BI_UINT32           flag;               /* BI_ FLAG_GET_FONT_ XXX ,bit set */

    /* Output , freedback from ArGetFont */
    TArCharMetrics      CharMetrics;
} TArCharInfo, *PTArCharInfo;

/*********************
 *  I/O callback function
 **********************/
#ifdef	__cplusplus
extern "C" {
#endif

BI_INT32    AR_GetDataBufferFuncROM(BI_VOID* Instance,BI_INT32 offset,BI_INT32 fonlen, BI_VOID *Buff);
BI_INT32    AR_GetDataBufferFuncFILE(BI_VOID* Instance,BI_INT32 offset,BI_INT32 fonlen, BI_VOID *Buff);
#if  FOR_ROM_POINTER_ACCESS
BI_INT32    AR_GetDataDirectFuncROM(BI_VOID* Instance,BI_INT32 offset,BI_INT32 fonlen, BI_VOID **Buff);
#endif

#ifdef	__cplusplus
}
#endif


/*********************
 *  Embedded Bitmap API
 **********************/
#if BI_MAPPING_TABLE_SUPPORT
BI_INT32 BIgetGlyIdxU (BI_UINT16 ucode ,BI_UINT32 mapoffset,PBI_InternalFormat pint);
#endif

#if BI_EMBEDED_BMP_SUPPORT
BI_INT32 getGlyIdxU(BI_UINT16 ucode ,BI_UINT32 mapoffset, BI_BYTE *WorkBuf);
BI_VOID  RbmpGetDataProc(BI_VOID *RbmpInstance, BI_UINT32 RbmpOffs ,BI_VOID *dataBuf ,BI_UINT16 dataLen);
#endif

/*********************
 *  BI_LIB API
 **********************/
BI_UINT16 ICode_seq2(BI_UINT16 Bcode ,BI_INT16 tcodePage);


/* BI_VOID   RelocateStroke(BI_INT16 H,BI_INT16 W,BI_INT16 OKeyX,BI_INT16 OKeyY,BI_INT16 KeyX,BI_INT16 KeyY,BI_INT16 adj,BI_INT16 *ox,BI_INT16 *oy,BI_INT16 *dx,BI_INT16 *dy);*/
BI_INT16  DrawCharB(PTArVarGlobalAll pp);
BI_INT16  Ar_BI_Init(PBI_InternalFormat pint,BI_INT32 addr);
BI_VOID   Ar_BI_InitStatusAll(PTArVarGlobalAll pp);
BI_INT16  Ar_BI_SetSize(PTArVarGlobalAll pp,BI_INT16 h,BI_INT16 w);
BI_INT16  Ar_BI_GetFont(PTArVarGlobalAll pp,BI_INT32 code);
BI_INT16  Ar_BI_GetStatus(PTArVarGlobalAll pp,BI_INT32 code);
BI_INT32  Ar_BI_GetFontMetrics(PTArVarGlobalAll pp,TArFontMetrics** FontMetrics,BI_UINT16 FontID);
BI_INT32  Ar_BI_GetFontMetricsInternal(PBI_InternalFormat pint,TArFontMetrics* FontMetrics);
BI_INT16  Ar_BI_CheckGlyph(PTArVarGlobalAll pp,BI_INT32 code);
#if BI_PROPORTIONAL_SUPPORT
BI_INT16  Ar_BI_GetMet(PTArVarGlobalAll pp,BI_INT32 code,BI_INT32 size,BI_INT32 sizeH,BI_INT32 *OrgX,BI_INT32 *BaseLine,BI_INT32 *AdvX);
BI_INT16  Ar_BI_GetMet2(PTArVarGlobalAll pp,BI_INT32 code,BI_INT32 size,BI_INT32 sizeH,BI_INT32 *OrgX,BI_INT32 *OrgY,BI_INT32 *AdvX);
#endif
BI_INT16  DrawCharB(PTArVarGlobalAll pp);
BI_VOID   Ar_BI_Done(PTArVarGlobalAll pp);
#if BI_FOR_GRAYSCALE_WIDTH_CONTROL
BI_INT16  Ar_BI_GetGrayAdj(PTArVarGlobalAll pp,BI_INT32 size,BI_INT16 *Density,BI_INT16 *boldw,BI_INT16 *FontType,
                           BI_INT16 *LetterSize,BI_INT16 *GrayToMonoFlag,BI_INT16 *Width00,
                           BI_INT16 *Width01,BI_INT16 *Width10,BI_INT16 *Width11);
BI_INT16  Ar_BI_GetGrayWidth(PTArVarGlobalAll pp,BI_UINT16 code,BI_BYTE* StrokeBuffer);                           
#else
BI_INT16  Ar_BI_GetGrayAdj(PTArVarGlobalAll pp,BI_INT32 size,BI_INT16 *Density,BI_INT16 *boldw,BI_INT16 *FontType,
                           BI_INT16 *LetterSize,BI_INT16 *GrayToMonoFlag);
#endif
BI_INT16  Ar_BI_GetGlobel(PTArVarGlobalAll pp,BI_INT32 code);
BI_INT16  Ar_BI_GetGlobel_NoEmboldenFlag(PTArVarGlobalAll pp,BI_INT32 code);
BI_INT16  Ar_BI_GetStrokeWidth(PTArVarGlobalAll pp,BI_INT32 size,BI_UINT32 TableNo,BI_UINT32* V,BI_UINT32* H,BI_UINT32* S);
BI_INT32  Ar_BI_GetExtTableOffset(PBI_InternalFormat pint,BI_INT32 offset,BI_BYTE* Tag);

/* BI external routing */
#ifdef __cplusplus
extern "C"
 {
#endif
BI_INT32 ArInitFont(PTArFontInfo ArFontInfo);
BI_INT32 ArSetFont(PTArFontInfo ArFontInfo);
BI_INT32 ArGetFont(PTArFontInfo ArFontInfo,PTArCharInfo ArCharInfo,BI_INT32 GetMode);
BI_INT32 ArGetWrk(BI_INT32 height,BI_INT32 width,BI_INT32 grayscale,BI_INT32 font_num);
BI_INT32 ArGetFontMetrics(PTArFontInfo ArFontInfo,BI_UINT16 FontID,PTArFontMetrics* FontMetrics);
BI_INT32 ArGetCharWidth(PTArFontInfo ArFontInfo,BI_UINT16 Code);
BI_INT32 ArGetGlyphIndex(PTArFontInfo ArFontInfo,BI_UINT16 Code);
BI_INT32 ArCheckGlyph(PTArFontInfo ArFontInfo,BI_UINT16 code);
BI_INT32 ArGetMinBmpBufferSize(PTArFontInfo ArFontInfo,BI_UINT16* BuffWidth,BI_UINT16* BuffHeight);
BI_INT32 ArGetBaselinePos(PTArFontInfo ArFontInfo);
BI_INT32 ArGetCharIndex(PTArFontInfo ArFontInfo,BI_UINT16 Code);
BI_VOID  ArGetEngineVer(BI_BYTE* Major,BI_BYTE* Minor,BI_BYTE* Release,BI_BYTE* Build);
BI_VOID  ArGetSupportFontVer(BI_BYTE* Major,BI_BYTE* Minor,BI_BYTE* Release,BI_BYTE* Build);
BI_VOID  ArGetFontVer(PTArFontInfo ArFontInfo,BI_BYTE* Major,BI_BYTE* Minor,BI_BYTE* Release,BI_BYTE* Build);
BI_INT32 ArSetDefaultChar(PTArFontInfo ArFontInfo,BI_UINT16 code);
#if BI_BITMAP_FONT_CACHE
BI_INT32 ArSetFontCache(PTArFontInfo ArFontInfo,ArsCacheBuff *vCacheBuff,ArsCacheStatus *vCacheStatus);
#endif
BI_INT32 ArGetExtTableOffset(PTArFontInfo ArFontInfo,BI_BYTE* Tag);
#ifdef __cplusplus
}
#endif

#endif   /*#ifndef _BI_LIB_INCLUDED_*/
