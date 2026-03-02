/*
 * unicode service defines
 *	Grape Systems Inc.
 *
 * 11/21/2002 Remake new library axe-inc.co.jp
 */

#ifndef _UNICODE_H_
#define _UNICODE_H_

#ifndef _LINUX

#include <module.h>

/*
 * defines
 */
#define	_NUM_CREATES	3
#define _CREATE_SML		0
#define _CREATE_LOW		1
#define _CREATE_HIGH	2

#define _LEN_FONTNAME	15
#define _ENDKEY			"end"
#define _ENDPTR			0

#define _NUM_FONTOBJS	5
#define	_NUM_LINKS		64
#define	_FOREVER		1

typedef struct _uni_font {
	struct _fontdata *ascii;
	struct _fontdata *kana;
	struct _fontdata *kanji;
	struct _fontdata *mark;
} unifont, *UNIFONT;

/*
 * font object table structures
 */
#if 0
typedef struct {
	TXT_FONT	*obj[ _NUM_FONTOBJS ];
	u_char		num;					/* number of objects		*/
	u_char		cso;					/* current select object	*/
	u_char		csq;					/* current select quality	*/
	u_char		rsv02;
	GFX_POS		dstx;					/* x location				*/
	GFX_POS		dsty;					/* y location				*/
} S_UNICODE_FONT;

/*
 * font information structures
 */
typedef struct {
	u_short		range;					/* font object coderange	*/
	u_short		width[ _NUM_CREATES] ;	/* font width				*/
	u_short		height[ _NUM_CREATES ];	/* font height				*/
	u_short		rev11[ _NUM_CREATES ];
} S_UNICODE_INF;

/*
 * font link/unlink structures
 */
typedef struct {
	mh_com	*mod_head[ _NUM_LINKS ];	/* module header			*/
	int		num;						/* link num					*/
} S_UNICODE_LINK;

typedef struct {
	char	mod_name[ _NUM_LINKS ][ _LEN_FONTNAME ];	/* module name				*/
	int		num;										/* link num					*/
} S_UNICODE_LINK;
#endif

/*
 * prototypes
 */

#ifdef __cplusplus
extern "C" {
#endif

UNIFONT create_unicode_font(int mode);
error_code release_unicode_font(UNIFONT);

#ifdef __cplusplus
}
#endif

#endif //_LINUX

#endif //_UNICODE_H_

