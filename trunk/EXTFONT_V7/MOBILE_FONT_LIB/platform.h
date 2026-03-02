/************************************************************************
;
;   (C) Copyright Arphic Technology Corp. 1993-2005
;
;    Title:     Platform Setting
;
;    Version:   1.20
;***********************************************************************/


#ifndef _PLATFORM_INCLUDED_
#define _PLATFORM_INCLUDED_


/* CPU endian setting, remove this line if the CPU on your platform is big endian*/
/*#define  ALE_LITTLE_ENDIAN   */


/* the following are the preset features for specific behavior. */
/* Each modification needs careful testing to prevent things go wrong */

/*EncryptOn*/

/* for platform */
#define PLATFORM_DEF            1
#define PLATFORM_SYM            2
#define PLATFORM_QTO            3
#define PLATFORM_FAST           4

/* balance of quality and speed */
#define GRAYSCALE_HI_QUALITY_NORMAL_SPEED        0
#define GRAYSCALE_NORMAL_QUALITY_HI_SPEED        1 
#define GRAYSCALE_HI_QUALITY_HI_SPEED            2

/* modify this line only if you would like to do the balance evaluation of quality and speed under gray (antialiased) mode */
#define _GRAYSCALE_QUALITY_SPEED_  GRAYSCALE_HI_QUALITY_NORMAL_SPEED 

/* modify this line for your platform */
#define _PLATFORM_              PLATFORM_FAST

#if (_PLATFORM_ == PLATFORM_DEF)
    #include "bi_conv.h"
    #define FOR_ROM_POINTER_ACCESS         0
    #define BI_EMBEDED_BMP_SUPPORT         1
    #define BI_BEARING_POSITION_SUPPORT    0
    #define BI_FILE_ACCESS_SUPPORT         1
    #define BI_LINE_PATTERN_SUPPORT        0
    #define BI_BITMAP_EMBOLDEN_SUPPORT     1
    #define BI_USE_C_LIB_MEMCPY            1   /* 1--> Use C libray memcpy, 0--> Use our function(slow) */
    #define BI_USE_C_LIB_MEMSET            1   /* 1--> Use C libray memset, 0--> Use our function(slow) */
    #if BI_USE_C_LIB_MEMSET
        #include <string.h>
        #define BI_Memset(Trg, aChar, aLength) (BI_BYTE*)memset(Trg, aChar, aLength)
        #define FILLZ(aControlVar, aTrg, aLength)  BI_Memset(aTrg, 0, aLength)
    #else
        #define FILLZ(aControlVar, aTrg, aLength)  for (aControlVar=0; aControlVar<((BI_INT16)(aLength)); aControlVar++)  aTrg[aControlVar]=0;
    #endif
    #define FILL(aTrg, aChar, aLength)  BI_Memset(Trg, aChar, aLength)
    #define aUSHORT_LIB(x) (BI_UINT16)((((BI_UINT16)(x))<<8) | (((BI_UINT16)(x))>>8))
    #define ConvertWORD(a)   BI_ConvertWORD(a)
    #define ConvertDWORD(a)   BI_ConvertDWORD(a)
#elif (_PLATFORM_ == PLATFORM_FAST)
    #include "bi_conv.h"
    #define FOR_ROM_POINTER_ACCESS         1
    #define BI_EMBEDED_BMP_SUPPORT         1
    #define BI_BEARING_POSITION_SUPPORT    0
    #define BI_FILE_ACCESS_SUPPORT         0
    #define BI_LINE_PATTERN_SUPPORT        0
    #define BI_BITMAP_EMBOLDEN_SUPPORT     1
    #define BI_USE_C_LIB_MEMCPY            1   /* 1--> Use C libray memcpy, 0--> Use our function(slow) */
    #define BI_USE_C_LIB_MEMSET            1   /* 1--> Use C libray memset, 0--> Use our function(slow) */
    #if BI_USE_C_LIB_MEMSET
        #include <string.h>
        #define BI_Memset(Trg, aChar, aLength) (BI_BYTE*)memset(Trg, aChar, aLength)
        #define FILLZ(aControlVar, aTrg, aLength)  BI_Memset(aTrg, 0, aLength)
    #else
        #define FILLZ(aControlVar, aTrg, aLength)  for (aControlVar=0; aControlVar<((BI_INT16)(aLength)); aControlVar++)  aTrg[aControlVar]=0;
    #endif
    #define FILL(aTrg, aChar, aLength)  BI_Memset(Trg, aChar, aLength)
    #define aUSHORT_LIB(x) (BI_UINT16)((((BI_UINT16)(x))<<8) | (((BI_UINT16)(x))>>8))
    #define ConvertWORD(a)   BI_ConvertWORD(a)
    #define ConvertDWORD(a)   BI_ConvertDWORD(a)
#elif (_PLATFORM_ == PLATFORM_SYM)
    #include "MobileFontUtility.h"
    #define FOR_ROM_POINTER_ACCESS         0
    #define BI_EMBEDED_BMP_SUPPORT         1
    #define BI_BEARING_POSITION_SUPPORT    1
    #define BI_FILE_ACCESS_SUPPORT         1
    #define BI_LINE_PATTERN_SUPPORT        0
    #define BI_BITMAP_EMBOLDEN_SUPPORT     1
    #define REPLACE_SYSTEM_FONT
    #define BI_USE_C_LIB_MEMCPY            1   /* 1--> Use C libray memcpy, 0--> Use our function(slow) */
    #define BI_USE_C_LIB_MEMSET            1   /* 1--> Use C libray memset, 0--> Use our function(slow) */
    #if BI_USE_C_LIB_MEMSET
        #include <string.h>
        #define BI_Memset(Trg, aChar, aLength) (BI_BYTE*)PLATFORM_S_Fill((aTrg), (aLength), (aChar))
        #define FILLZ(aControlVar, aTrg, aLength)  BI_Memset(aTrg, 0, aLength)
    #else
        #define FILLZ(aControlVar, aTrg, aLength)  for (aControlVar=0; aControlVar<((BI_INT16)(aLength)); aControlVar++)  aTrg[aControlVar]=0;
    #endif
    #define FILL(aTrg, aChar, aLength)  BI_Memset(Trg, aChar, aLength)
    #define aUSHORT_LIB(x) (BI_UINT16)((((BI_UINT16)(x))<<8) | (((BI_UINT16)(x))>>8))
    #define ConvertWORD(a)   PLATFORM_S_ConvertWORD(a)
    #define ConvertDWORD(a)   PLATFORM_S_ConvertDWORD(a)
#elif (_PLATFORM_ == PLATFORM_QTO)
    #include "bi_conv.h"
    #define FOR_ROM_POINTER_ACCESS         0
    #define BI_EMBEDED_BMP_SUPPORT         1
    #define BI_BEARING_POSITION_SUPPORT    0
    #define BI_FILE_ACCESS_SUPPORT         0
    #define BI_LINE_PATTERN_SUPPORT        0
    #define BI_BITMAP_EMBOLDEN_SUPPORT     1
    #define BI_USE_C_LIB_MEMCPY            1   /* 1--> Use C libray memcpy, 0--> Use our function(slow) */
    #define BI_USE_C_LIB_MEMSET            1   /* 1--> Use C libray memset, 0--> Use our function(slow) */
    #if BI_USE_C_LIB_MEMSET
        #include <string.h>
        #define BI_Memset(Trg, aChar, aLength) (BI_BYTE*)memset(Trg, aChar, aLength)
        #define FILLZ(aControlVar, aTrg, aLength)  BI_Memset(aTrg, 0, aLength)
    #else
        #define FILLZ(aControlVar, aTrg, aLength)  for (aControlVar=0; aControlVar<((BI_INT16)(aLength)); aControlVar++)  aTrg[aControlVar]=0;
    #endif
    #define FILL(aTrg, aChar, aLength)  BI_Memset(Trg, aChar, aLength)
    #define aUSHORT_LIB(x) (BI_UINT16)((((BI_UINT16)(x))<<8) | (((BI_UINT16)(x))>>8))
    #define ConvertWORD(a)   BI_ConvertWORD(a)
    #define ConvertDWORD(a)   BI_ConvertDWORD(a)
#endif

#if   (_GRAYSCALE_QUALITY_SPEED_ == GRAYSCALE_HI_QUALITY_HI_SPEED)
    #define QUALITY_FLAG                  2
    #define FOR_SPEED_CONST_CACHE4         
#elif (_GRAYSCALE_QUALITY_SPEED_ == GRAYSCALE_HI_QUALITY_NORMAL_SPEED)
    #define QUALITY_FLAG                  0
#elif (_GRAYSCALE_QUALITY_SPEED_ == GRAYSCALE_NORMAL_QUALITY_HI_SPEED)
    #define QUALITY_FLAG                  1
#endif

#define BI_TRANSFORM_SUPPORT              1
#define BI_FOR_MULTI_TASKING_OPTION       1
#define BI_FOR_GRAYSCALE_WIDTH_CONTROL    1
#define BI_FOR_PROBLEM_FILE_ACCESS        1

/*-----------BI_BITMAP_FONT_CACHE-------------*/
/* This option will work on below condition:  */            
/* Monochrome:BuffWidthB = (width+7)/8*height */
/* Grayscale :BuffWidthB = width*height       */
#define BI_BITMAP_FONT_CACHE               0    

/*-----BI_PROCESS_GRAYSCALE_WITH_16_LEVEL-----*/  
/* Form 256 --> 16, effect:                   */
/*     1.reduce helf cache buffer             */
/*     2.down a bit of quality                */
#define BI_PROCESS_GRAYSCALE_WITH_16_LEVEL 0  

#endif   /* #ifndef _PLATFORM_INCLUDED_ */




