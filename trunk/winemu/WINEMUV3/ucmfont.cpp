/*
///////////////////////////////////////////////////////////////////////////////
// @(h) ucmfont.c		Ver 1.0 ( '99.08.13 from MAUI Sample )
//
///////////////////////////////////////////////////////////////////////////////
// @(s)
//		INTACORE for OS-9
//      Windows-NT emurate function module.
//		文字列情報取得、解放
//
*/
/*******************************************************************************
 *
 * DESCRIPTION:	Functions that allow you to use UCM fonts in MAUI.
 *
 * COPYRIGHT:	Copyright 1995 Microware Systems Corporation. All Rights
 *				Reserved. Use and/or distribution subject to terms and
 *				conditions of applicable Microware license agreement(s).
 *
 */
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


/*******************************************************************************
 * DEFINITIONS FOR UCM FONT MODULES
 *******************************************************************************/

#define FNT_1BIT 	0		/* 1-bit/pixel font */
#ifdef FUTURE_ENHANCEMENT
  #define FNT_2BIT 	1		/* 2-bits/pixel font */
  #define FNT_4BIT 	2		/* 4-bits/pixel font */
  #define FNT_CLUT4	3		/* CLUT4 font */
  #define FNT_CLUT7	4		/* CLUT7 font */
  #define FNT_CLUT8	5		/* CLUT8 font */
  #define FNT_RGB 	9		/* RGB font */
#endif

#define FNT_PROP 	0x8000	/* Proportionally-spaced font */
#ifdef FUTURE_ENHANCEMENT
  #define FNT_MONO	0		/* Mono-spaced font */
#endif

/* Font data header definition. */
/* note: the offset variables are offsets from the beginning of the font */
/* header and NOT from the module header. */
typedef struct EM_FontData  {
  u_int16 fnt_type;					/* Font type and flags */
  u_int16 fnt_width;					/* Maximum Glyph cell width */
  u_int16 fnt_height;					/* Glyph cell height (ascent+descnt) */
  u_int16 fnt_ascent;					/* Ascent of character cell above baseline */
  u_int16 fnt_descent;				/* Descent of character cell below baseline */
  u_int16 fnt_pxlsz;					/* Pixel size in bits */
  u_int16 fnt_frstch;					/* First character value of font */
  u_int16 fnt_lastch;					/* Last character value of font */
  u_int32 fnt_lnlen;					/* Line length of font bitmap in bytes */
  u_int32 fnt_offstbl;				/* Offset to glyph offset table */
  u_int32 fnt_datatbl;				/* Offset to glyph data table */
  u_int32 fnt_map1off;				/* Offset to first bitmap */
  u_int32 fnt_map2off;				/* Offset to second bitmap (RGB only) */
} EM_FONTDATA;								

/*******************************************************************************
 * NAME:	em_get_ucm_font()
 *
 * USAGE:	Create a new font object and load a UCM font into it. The UCM font
 *			module must be in memory before calling this function. Destroy the
 *			font object with release_ucm_font() when you no longer need it.
 */
error_code em_get_ucm_font(TXT_FONT **ret_font, u_int32 shade, char *fontname)
{
    return SUCCESS;
}


