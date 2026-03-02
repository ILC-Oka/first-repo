#ifndef _EXT_TXT_H
#define _EXT_TXT_H

/*#include <extcom.h> */
#include <unicode.h>

/******************************************************************************
* DEFINE ATTRIBTE
*******************************************************************************/
#define	EXT_TXT_M8_WIDTH	0x00080000
#define	EXT_TXT_M4_WIDTH	0x00040000
#define	EXT_TXT_M3_WIDTH	0x00020000
#define	EXT_TXT_M2_WIDTH	0x00010000
#define	EXT_TXT_M1_WIDTH	0x00000000
#define	EXT_TXT_M8_HEIGHT	0x00000008
#define	EXT_TXT_M4_HEIGHT	0x00000004
#define	EXT_TXT_M3_HEIGHT	0x00000002
#define	EXT_TXT_M2_HEIGHT	0x00000001
#define	EXT_TXT_M1_HEIGHT	0x00000000

/* for old i/f compatible */
#define EXT_TXT_DBL_WIDTH	EXT_TXT_M2_WIDTH
#define EXT_TXT_DBL_HEIGHT	EXT_TXT_M2_HEIGHT

/******************************************************************************
* PROTORYPES
******************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/* A.Matsushita 000331 dmap対応 (S)*/
//error_code ext_txt_draw_wcs_init(void);
//error_code ext_txt_draw_wcs_term(void);
//error_code ext_txt_draw_wcs(GFX_DIMEN *, DRW_CONTEXT_ID, u_int16 *,
//	size_t *, GFX_POS, GFX_POS, const int16 *, u_int32 , UNIFONT, WIN_ID);

/* A.Matsushita 000331 dmap対応 (E)*/

#ifdef __cplusplus
}
#endif

#endif /* _EXE_TXT_H */

