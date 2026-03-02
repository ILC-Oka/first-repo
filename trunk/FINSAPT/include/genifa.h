///////////////////////////////////////////////////////////////////////////////
// GENIFA for OS-9
//
// GENIFA.Hiƒwƒbƒ_ƒtƒ@ƒCƒ‹j
//
/*KIMURA 2000/09/10 ƒxƒNƒ^ƒtƒHƒ“ƒg“§‰ßˆ—’Ç‰Á */

#ifndef __GENIFA__
#define __GENIFA__
#ifndef _INC_STDIO
#ifndef _WIN32_WCE
#include <stdio.h>
#endif
#endif
#ifndef _INC_SETJMP
#include <setjmp.h>
#endif
#ifdef _LINUX
#include "XWrap.h"
#endif
#pragma pack(2)

#ifdef _WIN32_WCE
#define	_IFE_WIN_VER
#endif

#define __PANEL__	//KIMURA 98/09/15 PANEL‘Î‰žGENIFA

/**********			***********/
#define MAX_GENIFA_SERVICE_COUNT 12	/*	GENIFAƒT[ƒrƒXƒEƒBƒ“ƒhƒE‚ÌÅ‘å	*/
#define MAX_EVENT 50				/*	GENIFAƒCƒxƒ“ƒgÅ‘å”			*/

/**********	ˆê”Ê	***********/
#define TRUE 1						/*	^									*/
#define FALSE 0						/*	‹U									*/
#define PHYSICAL_X 640				/*	‰¼‘zÀ•W‰E‰º						*/
#define PHYSICAL_Y 480				/*	‰¼‘zÀ•W‰E‰º						*/
#define PATTERN_MAX 38				/*	“h‚è’×‚µƒpƒ^[ƒ“‚ÌÅ‘å				*/
#define PENDASH_MAX 8				/*	üŽí‚ÌÅ‘å							*/
#define MAX_FONT_NUM 30				/*	ƒtƒHƒ“ƒg”							*/
#define agsREP  0x0					/* Data Rotate/Func Select reg..replace */
#define agsAND  0x01				/* Data Rotate/Func Select reg..NAND 	*/
#define agsOR   0x02				/* Data Rotate/Func Select reg..OR 		*/
#define agsXOR  0x03				/* Data Rotate/Func Select reg..XOR 	*/

// ‚Q‚T‚UF‘Î‰ž '98.01.08
#define COLOR_MAX 255               /*  ƒJƒ‰[ƒpƒŒƒbƒg”Ô†‚ÌÅ‘å

/**********	’¼ü‚Ì‚Â‚È‚¬	***********/
#define NONE 0			/*	DOS GENIFA	ŒÝŠ·—p			*/
#define BEVEL 1			/*	DOS GENIFA	ŒÝŠ·—p			*/
#define ROUND 2			/*	DOS GENIFA	ŒÝŠ·—p			*/
#define MITRE 3			/*	OS/2GENIFA	ê—p			*/

/**********	’¼ü‚ÌI‚í‚è	***********/
#define FLAT_END 0
#define SQUARE_END 1
#define ROUND_END 2

#ifdef	_OS9000
#define GEN_REQ (WM_USER+0x10000000)
#else //
#define GEN_REQ (WM_USER+1)
#endif//

/* key event defines */
#define NO_TIMEOUT  -1
#define NO_WAIT     0

/* pattern constants */
#define NUM_DASH_PATS   8
#define DASH_PAT_SIZE   8

/* txmode types */
#define NORMAL  0
#define FEINT   0x01
#define TRANS   0x02

/* japanese font size */
#define J_NORMAL 0
#define J_SMALL  1
#define J_SMALL2  2

/* text alignment defines */
#define ALIGN_BOTTOM    0
#define ALIGN_TOP       1
#define ALIGN_BASE      2

#define NOFILL -1
#define NOLINE -1

//	ƒtƒHƒ“ƒgì¬ŽžƒfƒtƒHƒ‹ƒg’l
#define DEF_J_MODE J_NORMAL		//	ƒtƒHƒ“ƒgì¬ŽžSMALLƒpƒ‰ƒ[ƒ^
#define DEF_ZM_X 1				//	ƒtƒHƒ“ƒgì¬ŽžXŽ²”{—¦
#define DEF_ZM_Y 1				//	ƒtƒHƒ“ƒgì¬ŽžYŽ²”{—¦
#define DEF_PR_X 24				//	XŽ²Šg‘å—¦
#define DEF_PR_Y 48				//	YŽ²Šg‘å—¦

#define _MAX_FSOPEN 50

#define _A_NORMAL	0x00	/* Normal file - No read/write restrictions */
#define _A_RDONLY	0x01	/* Read only file */
#define _A_HIDDEN	0x02	/* Hidden file */
#define _A_SYSTEM	0x04	/* System file */
#define _A_VOLID	0x08	/* Volume ID file */
#define _A_SUBDIR	0x10	/* Subdirectory */
#define _A_ARCH 	0x20	/* Archive file */

#ifndef max
#define max(x,y) (((x) > (y)) ? (x) : (y))
#endif

#ifndef min
#define min(x,y) (((x) > (y)) ? (y) : (x))
#endif

typedef unsigned short ushort;
typedef struct _point {
    short   X;
    short   Y;
    } point;

typedef struct _rect {
    short   Xmin;
    short   Ymin;
    short   Xmax;
    short   Ymax;
    } rect;

typedef struct _line{
    short X1;
    short Y1;
    short X2;
    short Y2;
    }line;


/* some extended ASCII values */
#define LEFT_ARROW          0x101
#define RIGHT_ARROW         0x102
#define UP_ARROW            0x103
#define DOWN_ARROW          0x104
#define CTRL_LEFT_ARROW     0x105
#define CTRL_RIGHT_ARROW    0x106
#define CTRL_UP_ARROW       0x107
#define CTRL_DOWN_ARROW     0x108
#define FUNCTION_01         0x111
#define FUNCTION_02         0x112
#define FUNCTION_03         0x113
#define FUNCTION_04         0x114
#define FUNCTION_05         0x115
#define FUNCTION_06         0x116
#define FUNCTION_07         0x117
#define FUNCTION_08         0x118
#define FUNCTION_09         0x119
#define FUNCTION_10         0x11a
#define FUNCTION_11         0x11b
#define FUNCTION_12         0x11c
#define FUNCTION_13         0x11d
#define FUNCTION_14         0x11e
#define FUNCTION_15         0x11f
#define FUNCTION_16         0x120
#define FUNCTION_17         0x121
#define FUNCTION_18         0x122
#define FUNCTION_19         0x123
#define FUNCTION_20         0x124
#define FUNCTION_21         0x125
#define FUNCTION_22         0x126
#define FUNCTION_23         0x127
#define FUNCTION_24         0x128
#define PAGEUP_KEY          0x130
#define PAGEDOWN_KEY        0x131
#define HOME_KEY            0x132
#define END_KEY             0x133
#define INSERT_KEY          0x134
#define DELETE_KEY          0x135
#define CLEAR_KEY           0x136
#define PAUSE_KEY           0x137
#define SELECT_KEY          0x138
#define EXECUTE_KEY         0x139
#define PRINT_KEY           0x140
#define GENHELP_KEY         0x141

struct _event {     		/* Event record structure       */
    short   cursorX;        /* Cursor X position            */
    short   cursorY;        /* Cursor Y position            */
    unsigned long time;     /* System time of event         */
    short   state;          /* Keyboard & mouse switches    */
    char    ASCII;          /* ASCII character code         */
    char    scancode;       /* scancode of key              */ 
    short   ext_ASCII;      /* extended ascii code          */
	UINT    nChar;
	UINT    nFlags;
	POINT	ptClient;
	SYSTEMTIME systimeEvent;
    } ;

typedef struct _event event;


/* button defines.... (high byte of state) */
#define lBUTTON     0x400
#define mBUTTON     0x200
#define rBUTTON     0x100

#define lBUTTONDBL  0x2000
#define mBUTTONDBL  0x1000
#define rBUTTONDBL  0x0800

/* keyboard flags (low bye of state) */
#ifdef __NEC__
#define rSHIFT      0x1     /* ---- ---1    = right/left shift  */
#define lSHIFT      0x1     /* ---- ---1    = left/right shift  */
#define CTRL_KEY    0x10    /* ---1 ----    = ctrl key          */
#define ALT_KEY     0x8     /* ---- 1---    = alt key           */
#define SCRL_LOCK   0x4     /* ---- -1--    = kana Lock         */
#define NUM_LOCK    0x20    /* --1- ----    = Num Lock          */
#define CAPS_LOCK   0x2     /* ---- --1-    = Caps shift        */
#define INSERT      0x80    /* 1--- ----    = Insert            */
#else
#define rSHIFT      0x1     /* ---- ---1    = right shift       */
#define lSHIFT      0x2     /* ---- --1-    = left shift        */
#define CTRL_KEY    0x4     /* ---- -1--    = ctrl key          */
#define ALT_KEY     0x8     /* ---- 1---    = alt key           */
#define SCRL_LOCK   0x10    /* ---1 ----    = scroll Lock       */
#define NUM_LOCK    0x20    /* --1- ----    = Num Lock          */
#define CAPS_LOCK   0x40    /* -1-- ----    = Caps shift        */
#define INSERT      0x80    /* 1--- ----    = Insert            */
#endif
#define IMAGE_FILE_ID 1000  /* short in to identify image file */

struct image_head{          /* img_file_header                  */
    short   id;             /* file identity                    */
    ushort  max_index;      /* maximum number of images         */
    long    next_free;      /* offset of first free byte        */
    long    offset_table;   /* offset of image offset table     */
    };

typedef struct _image_fd{
    FILE    *fd;            /* dos file descriptor              */
    struct image_head ih;   /* mem copy of file header          */
    long    *offsets;       /* mem copy of image offset tables  */
    }image_fd;

typedef struct _image {
    short   rows;           /* number of rows                   */
    short   columns;        /* number of pixels per row         */
    short   offset;         /* offset of first pixel            */
    char    bits[1];        /* image.in reality....             */
                            /* ...probably more than 1 byte     */
    } image;

typedef struct _videosys{   /* physical video specification     */
    short   mode;           /* video mode                       */
    short   xpix;           /* x pixels                         */
    short   ypix;           /* y pixels                         */
    short   colors;         /* available colors                 */
    }videosys;

typedef struct _font{
    WORD	lo_char;        /* first character in the bitmap    */
    WORD	hi_char;        /* last character in the bitmap     */
    WORD	*offset_table;  /* pointer to character offsets     */
    char    *bitmaps;       /* pointer to the character bitmap  */
    WORD	width;          /* # of bytes in each row of the bitmap */
    WORD	height;         /* # of rows in the bitmap          */
    WORD	widest_cell;    /* widest character, in bits        */
    short   ascent_distance;/* distance, baseline to top of char    */
    short   underline_loc;  /* distance,baseline to the underline   */
    short   fixed_width;    /* 0 = proportional, non 0 = byte width */
    }FONT;

typedef struct _poly {      /* Polygon "header" structure       */
    short   num_pts;        /* number of points                 */
    point	*pts;           /* array of points                  */
    rect    bounds;         /* boundry limits                   */
    }poly;

/* line joine types */
#define NONE    0
#define BEVEL   1
#define ROUND   2

/* pattern constants */
#define NUM_DASH_PATS   8
#define DASH_PAT_SIZE   8

/* txmode types */
#define NORMAL  0
#define FEINT   0x01
#define TRANS   0x02

/* japanese font size */
#define J_NORMAL 0
#define J_SMALL  1

/* text alignment defines */
#define ALIGN_BOTTOM    0
#define ALIGN_TOP       1
#define ALIGN_BASE      2


/* AGS error codes */
#define FILE_OPEN_ERROR     1
#define NO_MEM              2
#define FILE_NOT_FOUND      3
#define FILE_NOT_OPEN       4
#define IMAGE_TOO_BIG       5
#define BAD_IMAGE_FILE      6
#define BAD_IMAGE_INDEX     7
#define NO_IMAGE            8
#define FONT_NOT_LOADED     9
#define TOO_MANY_FONTS      10
#define PIXEL_OFF_SCREEN    11
#define SEED_OFF_WINDOW     12
#define SEED_EQ_FILL        13
#define FILL_STACK_OVERFLOW 14
#define NO_INT_9            15
#define NO_TIMER_INT        16
#define NO_MOUSE            17
#define TOO_MANY_MENUS      18
#define NO_PUSHED_GFX       19
#define TOO_MANY_DIALOGS    20
#define BAD_CURSOR_NUM      21
#define FILE_WRITE_ERROR    22
#define FILE_READ_ERROR     23
#define NO_EMPTY_SLOTS      24
#define BAD_PATTERN_NUM     25
#define BAD_CLIP_RECT       26
#define BAD_ARC_ANGLE       27
#define NO_BEGINPAINT       50
#define BAD_THREAD          51
#define	VERSION_FAIL		52		//----- Add  by K. Hara (Feb.05.'98) -----


///////////// GENEDIT error codes ////////////////////////
#define NO_MEMORY      		1
#define TEMP_FILE_OPEN_ERR	2
#define TEMP_FILE_DEL_ERR 	3
#define NO_FILE				4
#define HEADER_ERR			5
#define SUB_ITEM_READ_ERR	6
#define ITEM_NO_MEM			7
#define TEXT_NO_MEM			8
#define POLY_NO_MEM			9
#define POLY_PTS_NO_MEM     10
#define TMP_IMG_ERR			11
#define TMP_IMG_SEEK_ERR	12
#define TMP_IMG_WRITE_ERR	13
#define TMP_IMG_BUFF_ERR	14
#define NO_DATA_IN_LIST     15



/* menu items */

struct menu{
    char    *b_text;            /* title for menu               */
    struct menu_item *options;  /* pointer to Menu Items        */
    char    *flag;              /* flag bits, 0 = disabled      */
    char    hot_key;
};

#ifdef ALTERNATE_MENUS
static void menu_func(long );

struct menu_item{
    char    *m_text;        /* text for item                    */
    long    value;          /* parameter (MUST BE NONZERO)      */
                            /* to be passed to menu_func()      */
    char    *flag;          /* flag bits,   0 = disabled        */
                            /*              1 = selected        */
    char    hot_key;        /* 'hot key'                        */
    char    hot_key_2;      /* for check_key() or sub menu flag(-1) */
};
#else
struct menu_item{
    char    *m_text;        /* text for item                    */
    void    (*m_action)(void);  /* action routine or sub menu   */
    char    *flag;          /* flag bits,   0 = disabled        */
                            /*              1 = selected        */
    char    hot_key;        /* 'hot key' or sub menu flag(-1)   */
    char    hot_key_2;      /* for check_key() or sub menu flag(-1) */
};
#endif

/* menu flags */
#define DISABLED 0x01
#define SELECTED 0x02

/* dialog types */
#define PBOX        1
#define PTEXT       2
#define I_TEXT      3       /* Text input in dialog                 */
#ifndef O_TEXT
#define O_TEXT      5       /* variable Text output in dialog       */
#endif
#define OUT_TEXT    5       /* variable Text output in dialog       */
#define TITLE       7       /* a title locater for a dialog         */
#define COLOR       8       /* same as Pattern, with color instead of fill */
#define BUTTON      9       /* on/off button                        */
#define EDIT_B      10      /* edit box                             */
#define ICOLOR      11      /* same as COLOR, but with pointer to color */
#define LIST        12
#define ICON        13
#define DELF        14
#define IPBOX       15

#define DB_EXIT     1
#define DB_CONTINUE 2
#define DB_REPEAT   3
#define DB_UP       4
#define DB_DOWN     5
#define DB_LEFT     6
#define DB_RIGHT    7
#define DB_SKIP     8

/* dialog contents:- */
struct contents {
    short   width;          /* number of chars                      */
    short   indexed;        /* 0 == no, non zero = number - 1       */
    rect    sp_rect;        /* size/place of this content           */
    short   type;           /* text, box, fill..... etc             */
    short   font;           /* for fancy text                       */
    union   {               /* data                                 */
        char    *is_text;
        short   fill;
        short   pen;
        short   color;
        short   *is_num;
        struct  ags_list *list;
        struct  ags_delf *delf;
        image   *icon;
    } data;
    short   (*hs_action)(); /* hot spot action routines             */
    short   (*hs_action_2)();   /* hot spot action routines         */
    char    *keys;          /* string of keys for this action       */
    short   *flag;          /* for buttons                          */
};

struct dialog_box {
    point   place;          /* location of top left corner          */
    rect    bounds;         /* overall size of box                  */
    struct  contents *dialog_items; /* items (text and graphics)....*/
                            /* for painting backdrop                */
    short   (*ob_action)(); /* outside box action routines          */
    unsigned short crnt_field : 8;/* last used field                      */
    unsigned short crnt_index : 8;/* last used index                      */
};

struct ags_list {
    char    *(*get_str)(short num); /* func to get entry n          */
    short   (*hs_action)(short num);/* action when user selects num */
    short   max_num;        /* number in selection                  */
    short   base;           /* first shown                          */
    };

struct cursor{
    short hot_x;
    short hot_y;
    short map[32];
};


//	GENEDIT—p\‘¢‘Ì 
//KIMURA 98/01/28 VDWG‘Î‰ž start
//‹ŒƒtƒHƒ“ƒgƒf[ƒ^
#define PF_MAX_FONTS 7 /* the most fonts allowed in Gensketch */
struct pf_font_s
{
        short fnum;
        char pf_path[64];
        rect pf_frect;
};
//VƒtƒHƒ“ƒgƒf[ƒ^
struct g_font
{
	short number;
	char name[33];	/* font–¼ + '\0' */
	struct g_font *next;
};
//KIMURA 98/01/28 VDWG‘Î‰ž end

/* first the raw items */
struct is_arc {
	rect	box;
	short	bgn;
	short	end;
	short   no_pie;
    };

struct 	is_str {
	char	*text;
	short	font_num;
	short	num_chars;
	unsigned short tmode : 4;
	unsigned short jfont : 4;
	unsigned short jzoom : 4;
	unsigned short align : 4;
//KIMURA 98/01/28 VDWG‘Î‰ž start
	short point;
//KIMURA 98/01/28 VDWG‘Î‰ž end
};

struct 	is_bmp {
	char	*fname;
	short	num_chars;
};

typedef struct _rpoly_pt{
    point	pt;
    point	cpt1;
    point	cpt2;
#ifndef CPU_BIGEND /* IntelŒn (‰ºˆÊ‚©‚ç)*/
    unsigned	short locked : 1;	/* locks the two control points aligned */
    unsigned	short line_st : 1;	/* this point is start of straight line */
    unsigned	short line_end : 1;	/* this point is start of straight line */
    unsigned	short spare : 3;
    unsigned	short link : 10;	/* point link number for looped element */
#else /* SHŒn (ãˆÊ‚©‚ç)*/
    unsigned	short link : 10;	/* point link number for looped element */
    unsigned	short spare : 3;
    unsigned	short line_end : 1;	/* this point is start of straight line */
    unsigned	short line_st : 1;	/* this point is start of straight line */
    unsigned	short locked : 1;	/* locks the two control points aligned */
#endif /* CPU_BIGEND */
}rpoly_pt;

typedef struct _rpoly{
#ifndef CPU_BIGEND /* IntelŒn (‰ºˆÊ‚©‚ç)*/
	unsigned	short num_pts : 10;	/* number of points 		*/
    unsigned	short closed : 1;	/* true if closed */
	unsigned	short spare : 5;
#else /* SHŒn (ãˆÊ‚©‚ç)*/
	unsigned	short spare : 5;
    unsigned	short closed : 1;	/* true if closed */
	unsigned	short num_pts : 10;	/* number of points 		*/
#endif /* CPU_BIGEND */
	rpoly_pt	*pts;		/* array of rpoly points 	*/
	rect		bounds;		/* boundry limits		*/
    }rpoly;
    
typedef struct _rrect{
    rect	r;
    short	x;		/* axis */
    short	y;
    short	nType;	/* NSV5:ƒJƒbƒg•û–@ 0=ŠpŠÛ, 1=ƒJƒbƒg */
}rrect;

union item_data {
	struct is_arc	is_arc;
	line		is_line;
	rect		is_rect;
    rrect		is_rrect;
	poly		*is_poly;
	rpoly		*is_rpoly;
	short		is_img;
	struct is_str	is_str;
	struct 	is_bmp	is_bmp;
	point  is_fill;	/* Uemura */
};

struct dsp_item{
	rect	bounds;		/* overall size of this item ....
				    ...note....this must include wide line
								allowances!! */
#ifndef CPU_BIGEND /* IntelŒn (‰ºˆÊ‚©‚ç)*/
	unsigned short type			: 8;
	unsigned short pen_width	: 8;
	unsigned short pen_pattern	: 8;
	unsigned short pen_join		: 4;
	unsigned short selected 	: 1;
	unsigned short work:1;		/*	ƒAƒŒƒ“ƒW‚Ì‹Ï“™‰»—pƒrƒbƒg	*/
	unsigned short spare:2;	/*	ƒrƒbƒgƒtƒB[ƒ‹ƒh‚Ì—]‚è		*/
//KIMURA 98/01/28 VDWG‘Î‰ž start
	unsigned short fg_color 	: 8;
	unsigned short bg_color 	: 8;
//KIMURA 98/01/28 VDWG‘Î‰ž end
#else /* SHŒn (ãˆÊ‚©‚ç)*/
	unsigned short pen_width	: 8;
	unsigned short type			: 8;
	unsigned short spare:2;	/*	ƒrƒbƒgƒtƒB[ƒ‹ƒh‚Ì—]‚è		*/
	unsigned short work:1;		/*	ƒAƒŒƒ“ƒW‚Ì‹Ï“™‰»—pƒrƒbƒg	*/
	unsigned short selected 	: 1;
	unsigned short pen_join		: 4;
	unsigned short pen_pattern	: 8;
	unsigned short bg_color 	: 8;
	unsigned short fg_color 	: 8;
#endif /* CPU_BIGEND */
	short color;
	short fill;		/* -ve = no fill */
    union item_data data;
	struct dsp_item	*sub_item;
	struct dsp_item	*nxt_item;
	struct dsp_item	*last_item;
	};

typedef struct dsp_item disp_item;

//KIMURA 98/01/28 VDWG‘Î‰ž start
struct dsp_item_old{
	rect	bounds;		/* overall size of this item ....
				    ...note....this must include wide line
								allowances!! */
#ifndef CPU_BIGEND /* IntelŒn (‰ºˆÊ‚©‚ç)*/
	unsigned short type			: 8;
	unsigned short pen_width	: 8;
	unsigned short pen_pattern	: 8;
	unsigned short pen_join		: 4;
	unsigned short fg_color 	: 4;
	unsigned short bg_color 	: 4;
	unsigned short selected 	: 1;
	unsigned short work:1;		/*	ƒAƒŒƒ“ƒW‚Ì‹Ï“™‰»—pƒrƒbƒg	*/
	unsigned short spare:10;	/*	ƒrƒbƒgƒtƒB[ƒ‹ƒh‚Ì—]‚è		*/
#else /* SHŒn (ãˆÊ‚©‚ç)*/
	unsigned short pen_width	: 8;
	unsigned short type			: 8;
	unsigned short fg_color 	: 4;
	unsigned short pen_join		: 4;
	unsigned short pen_pattern	: 8;
	unsigned short spare:10;	/*	ƒrƒbƒgƒtƒB[ƒ‹ƒh‚Ì—]‚è		*/
	unsigned short work:1;		/*	ƒAƒŒƒ“ƒW‚Ì‹Ï“™‰»—pƒrƒbƒg	*/
	unsigned short selected 	: 1;
	unsigned short bg_color 	: 4;
#endif /* CPU_BIGEND */
	short color;
	short fill;		/* -ve = no fill */
    union item_data data;
	struct dsp_item	*sub_item;
	struct dsp_item	*nxt_item;
	struct dsp_item	*last_item;
	};

typedef struct dsp_item_old disp_item_old;
//KIMURA 98/01/28 VDWG‘Î‰ž end

/* disp_item types */
#define LINE		1
#define RECT_		2
#define RRECT		3
#define OVAL		4
#define POLY		5
#define RPOLY		6
#define ARC		7
#define DTEXT		8
#define	GRP_HEAD	9
#define IMAGE       10
#define FLOOD       11

#define BMP_IMG     12
#define LINES		13		/* NSV5:˜A‘±’¼ü‘Î‰ž */


/* for source code generating */										
union obj {
	struct is_arc	is_arc;
	line			is_line;
	rect			is_rect;
    rrect			is_rrect;
	poly			is_poly;
	rpoly			is_rpoly;
	struct is_str	is_str;
	struct 	is_bmp	is_bmp;
};


struct _draw_item {
    rect      bounds;
    short	  type;
    short     pen_width;
    short     pen_pattern;
    short     pen_join;
    short     color;
    short     fg_color;
    short     bg_color;
    short     fill;
	union obj *obj;
};

struct object {
    rect enc_rect;
    struct _draw_item  *item;
};

// pattern file load
#define PTN_FILE_OPEN_ERR	1
#define PTN_FILE_ID_ERR		2
extern short pattern_file_err_code;


/////////////////////// structures for ife ////////////////////////

#define k_VECTOR				0
#define k_IMAGE					1
#define k_TEXT					2
//KIMURA 98/07/01 BMP•”•i“o˜^ start
#define k_BMP					3
//KIMURA 98/07/01 BMP•”•i“o˜^ end
#define k_IFE_FILE_ID        9989
//----- Add  by K. Hara (Feb.05.'98) -----
#define	k_IFE_FILE_ID2		(k_IFE_FILE_ID+10)				// IFEƒtƒ@ƒCƒ‹ID (for Win—p)
#define	k_IFE_CORPORATION	"INTERNATIONAL LABORATORY CORP."// ‰ïŽÐ–¼
#define	k_IFE_PROJUCTNAME	"IndexFrontEnd"					// ƒvƒƒWƒFƒNƒg–¼
#define	k_IFE_VERSION		0x0200							// ƒo[ƒWƒ‡ƒ“No.(Ver 2.00[BCD•\‹L])

#define	k_IFE_MAX_DISC		32								// Ž¯•ÊŽq’·
#define	k_MAX_ITEM_NAME		20								// •”•i–¼’·‚Ì§ŒÀ’l
#define	k_MAX_PATH_NAME		260						// ƒpƒX–¼’·‚Ì§ŒÀ’l[256bytes] ¥¥¥ see <stdlib.h>
//----- Add  by K. Hara (Feb.05.'98) -----


#define READ_ONLY			  101
#define READ_UPDATE			  102


typedef struct _IFE_HEAD_INFO{
		short		ID;
		short		num;
	}IFE_HEAD_INFO;

//----- Add  by K. Hara (Feb.05.'98) -----
typedef struct _IFE_HEAD_INFO_2 {
	char			corporation[k_IFE_MAX_DISC];	// ‰ïŽÐ–¼
	char			projuctname[k_IFE_MAX_DISC];	// ƒvƒƒWƒFƒNƒg–¼
	unsigned short	version_no;						// ƒo[ƒWƒ‡ƒ“No.
	char			filler[60];						//
} IFE_HEAD_INFO_2;
//----- Add  by K. Hara (Feb.05.'98) -----


typedef struct _ife_data{
		char			item_name[20];
		short			item_type;
		char			path[64];
		short			pic_index;
	}ife_data;

//----- Add  by K. Hara (Feb.05.'98) -----
typedef struct _ife_data_2 {
	char				item_name[k_MAX_ITEM_NAME];
	short				item_type;
	char				path     [k_MAX_PATH_NAME];
	short				pic_index;
} ife_data_2;
//----- Add  by K. Hara (Feb.05.'98) -----



typedef struct _ife_list{
//----- Edit by K. Hara (Feb.05.'98) -----
		ife_data_2			*node;
//----- Edit by K. Hara (Feb.05.'98) -----
		struct _ife_list			*next;
	}ife_list;



typedef struct _ife_head{
		ife_list		*top;
		ife_list		*end;
	}ife_head;



typedef struct _ife_fd{
		FILE			*fd;
		ife_head		*ll_ptr;
		unsigned short	version_no;			// ƒo[ƒWƒ‡ƒ“No.
	}ife_fd;
	
//////////////////////////// structures for frame ///////////////////////////

#define k_TAG_FILE_ID        0xCDEF

typedef struct _TAG_HEAD_INFO{
		short		ID;
		short		num;
		short		color;
	}TAG_HEAD_INFO;



typedef struct _frame_data{
		char			frame_name[21];
		rect			r;
		unsigned		short selected  :  1;
		unsigned		short dummy	  : 15;
	}frame_data;



typedef struct _frame_list{
		frame_data			*node;
		struct _frame_list	*next;
	}frame_list;



typedef struct _frame_head{
		frame_list		*top;
		frame_list		*end;
	}frame_head;




typedef struct _frame_fd{
		FILE			*fd;
		frame_head		*ll_ptr;
	}frame_fd;



struct vect_head{			/* vect_file_header */
	short	id;			    /* file identity */
	ushort	max_index;		/* maximum number of index */
	long	next_free;		/* offset of first free byte */
	long	offset_table;	/* offset of index table */
	};



typedef struct _vect_fd{
	FILE	*fd;			/* dos file descriptor */
	struct vect_head vh;	/* mem copy of file header */
	long	*offsets;		/* mem copy of index tables */
	}vect_fd;



struct drawing_list
{
	char		filename[MAX_PATH+1];

	struct		drawing_list *nxt;
	unsigned	short changed : 1;	/* true if unsaved change exists */
	unsigned	short spare_flags : 15;
	disp_item	*draw_list;
    short	*mtags;			/* pointer to in memory tag table */
    					/*..mtags[0] is size of table */
};
typedef struct drawing_list draw_pool;

#define VECTOR_FILE_ID 1016	/* short in to identify vector file */
#define VECTOR_FILE_ID2	(VECTOR_FILE_ID+1)			// ƒxƒNƒgƒ‹ƒtƒ@ƒCƒ‹ID (for Win—p)


//	•`‰æŠÂ‹«•Ï”—p\‘¢‘Ì 
typedef struct _AGSwindow { /* Window data structure            */
    videosys *video;        /* link to hardware                 */
    rect    localrect;      /* 'Local' coordinate port bounds   */
    point   localorigin;    /* 'Global' origin of portRect      */
    rect    virtrect;       /* 'Virtual' window bounds          */
    unsigned short virtmode : 1;  /* in virtual mode                  */
    unsigned short xxx : 15;
    rect    cliprect;       /* clipping rectangle.local coordinates */
    short   far *portRgn;   /*	(reserved)                      */
    short   bkPat;          /* Background pattern index         */
    short   bcol;           /* Background color                 */
    short   fcol;           /* Forground color                  */
    point   penloc;         /* Pen location                     */
    point   pensize;        /* Pen size                         */
    short   penmode;        /* Pen mode                         */
    short   penPat;         /* Pen pattern index                */
    short   penCap;         /* Pen end-cap style                */
    short   penjoin;        /* Line join style                  */
    short   pendash;        /* Line dash style                  */
    short   penoffset;      /* Dash sequence offset             */
    short   def_cursor;     /* Default cursor                   */
	short 	font_num;		/* Current font number				*/
    FONT    *font;          /* Pointer to current font          */
    short   txmode;         /* Text mode (FEINT,TRANS etc...)   */
    short   txunder;        /* Text underline position          */
    short   txalign;        /* Text alignment                   */
    short   txextra;        /* Text justify bits                */
    short   txspace;        /* Space justify bits               */
    short   jfont_siz;      /* japanese system font size        */
    rect    dialog_clip_rect;/*moving range of dialog  '92.2.19 */
	unsigned short pattern_mode:1;	/*	0:‹[Ž—DOSƒ‚[ƒh 1:WINƒ‚[ƒh		*/
	unsigned short dash_mode:1;		/*	0:‹[Ž—DOSƒ‚[ƒh 1:WINƒ‚[ƒh		*/
	unsigned short path_mode:1;		/*	0:’Êíƒ‚[ƒh	1:ƒpƒXƒ‚[ƒh	*/
	unsigned short color_mode:1;	/*	0:RGB			1:ƒpƒŒƒbƒg		*/
	unsigned short spare:12;
	DWORD	wPenColor;		/*	penF(‘OŒiF)					*/
	DWORD	wBPenColor;		/*	penF(”wŒiF)					*/
	RECT	rectClip;
	point ags_pie_start;			/*	‰~ŒÊ‚ÌŠJŽnˆÊ’u					*/
	point ags_pie_end;				/*	‰~ŒÊ‚ÌI—¹ˆÊ’u					*/
} agswindow;

typedef struct _agswindowLIST{
	agswindow agsX;
	struct _agswindowLIST *agsLast;
} agswindowLIST;

typedef struct _agsFont{
	LOGFONT lf;				//	ƒtƒHƒ“ƒgƒf[ƒ^
    short   jfont_size;     //	ƒtƒHƒ“ƒgì¬ŽžSMALLƒ‚[ƒh
	WORD	nZmX;			//	ƒtƒHƒ“ƒgì¬ŽžXŽ²”{—¦
	WORD	nZmY;			//	ƒtƒHƒ“ƒgì¬ŽžYŽ²”{—¦
	WORD	nPropX;			//	XŽ²Šg‘å—¦
	WORD	nPropY;			//	YŽ²Šg‘å—¦
}agsFONT;

struct _AGSWINDOW_SYS { /* Window data structure            */
#ifdef _LINUX
	agswindowLIST*	pagsList;		/*	agswindow�̃��X�g	*/
	agswindow		agsUser;		/*	agswindow�̎��� */
	short			sFirstFg;		/*	����t���O	*/
	unsigned		ulGetDCCount;	/*	GetDC���s��	*/
	void*			pvUserData;	/*	���[�U�f�[�^�ւ̃|�C���^*/
	rect			rectClient; 	/*	�N���C�A���g��`	*/
	rect			rectView;		/*	�\����`			*/
	rect			clip_r;			/*	�N���b�v��`	*/
	rect			phy_clip_r;	/*	�N���b�v��`(�������W)*/
	HDC		hGenifaDC;
	char*			icon_slot;
	short			in_sub;
	point*			poly_pts;
	short			num_pts;
	short			poly_space;

	xw::Display&	windev;
	xw::Window		win;
	xw::Window		root;
	xw::GC			_drwctx;
	xw::GC&			drwctx();		//���ݕ`��ΏۂƂȂ��Ă���`��R���e�L�X�g��Ԃ�
	
	xw::Pixels		pix;				/* Pixel values for colors */

	xw::GC			drwctxoff;			/* OFF��ذݗp��۰��÷�� */
	xw::Pixmap		dmapoff;			/* OFF��ذݗp��۰ϯ��	*/
	short			x;					/* OFF��ذݗ̈捶		*/
	short			y;					/* OFF��ذݗ̈��		*/
	short			w;					/* OFF��ذݗ̈敝		*/
	short			h;					/* OFF��ذݗ̈捂�� 	*/
	short			nOffScr;			/* OFF��ذݐݒ��׸� 00.07.05 */
	short			nRgn;				/* ذ�ޮ�ۯ�����	00.07.05 */

	short			nPassWord;			/* �߽ܰ�ޕ\�����t���O	*/

	short			do_trans;			/*BMP�]���� 0:���߂��Ȃ� 1:���߂���*/
	short			trans_color_idx;	/*���ߐF�̃C���f�b�N�X*/
	short			font_color_idx; 	/*�����F�̃C���f�b�N�X*/
	short			do_offscreen;		/*0:�I�t�X�N���[���������Ȃ� 1:�I�t�X�N���[������*/
//========================================
//[NSV3 Porting] added for Screen Capture
//=========================================
#ifdef _LINUX
	GFX_DEV_ID		gfxdev;
#endif/*_LINUX*/
	
	_AGSWINDOW_SYS();				//������
	short GetWidth();				//winstat.width�̑�p
	short GetHeight();				//winstat.height�̑�p
#else //_LINUX
	agswindowLIST *pagsList;/*	agswindow‚ÌƒŠƒXƒg					*/
	agswindow agsUser;		/*	agswindow‚ÌŽÀ‘Ô						*/
	event eventGen[MAX_EVENT];	/*	ƒCƒxƒ“ƒg						*/
	char szSystemFont[LF_FACESIZE];	/*	GENIFAƒVƒXƒeƒ€ƒtƒHƒ“ƒg–¼	*/
	HANDLE	hMutexDsp;		/*	AGSWINDOWƒf[ƒ^ƒAƒNƒZƒXƒZƒ}ƒtƒH		*/
	HANDLE	hMutexKey;		/*	ƒCƒxƒ“ƒg”r‘¼ƒZƒ}ƒtƒH				*/
	HWND	hGenifaWnd; 	/*	GENIFAƒnƒ“ƒhƒ‹						*/
	HINSTANCE	hGenifaInst;/*	GENIFAƒCƒ“ƒXƒ^ƒ“ƒX					*/
	HDC		hGenifaDC;		/*	GENIFAƒfƒoƒCƒXƒRƒ“ƒeƒLƒXƒg			*/
	DWORD	wThreadId;		/*	ƒXƒŒƒbƒhID							*/
	short	sGenifaAlive;	/*	init_agsŠ®—¹ƒtƒ‰ƒO					*/
	short	sGenifaExit;	/*	GENIFAI—¹—v‹						*/
	ULONG	ulRepaint;		/*	Ä•`‰æ—v‹ƒtƒ‰ƒO					*/
	ULONG	ulRepaint2;		/*	ƒ`ƒFƒbƒNŽž‚ÌÄ•`‰æ—v‹ƒtƒ‰ƒO		*/
	short	sFirstFg;		/*	‰‰ñƒtƒ‰ƒO							*/
	ULONG	ulGetDCCount;	/*	GetDCŽÀs‰ñ”						*/
	VOID	*pvUserData;	/*	ƒ†[ƒUƒf[ƒ^‚Ö‚Ìƒ|ƒCƒ“ƒ^			*/
	WORD	nEvent;			/*	ƒCƒxƒ“ƒgŒÂ”						*/
	short	nXpos;			/*	ƒ}ƒEƒXXÀ•W							*/
	short	nYpos;			/*	ƒ}ƒEƒXYÀ•W							*/
	POINT	ptMouse;		/*	ƒ}ƒEƒX(ƒNƒ‰ƒCƒAƒ“ƒgÀ•WŒn)			*/
	rect	rectClient;		/*	ƒNƒ‰ƒCƒAƒ“ƒg‹éŒ`					*/
	rect	rectView;		/*	•\Ž¦‹éŒ`							*/
	agsFONT *pagsFont[MAX_FONT_NUM];	/*	ƒtƒHƒ“ƒgƒf[ƒ^			*/
	SYSTEMTIME sysTime;		/*	‹N“®Žž							*/
	
	HPEN	hGenifaPen;		/*	ƒyƒ“‚Ìƒnƒ“ƒhƒ‹						*/
	HBRUSH	hGenifaBrush;	/*	ƒuƒ‰ƒV‚Ìƒnƒ“ƒhƒ‹					*/
	HPALETTE hPalette;
	HFONT	hGenifaFont[MAX_FONT_NUM];	/*	ƒtƒHƒ“ƒg‚Ìƒnƒ“ƒhƒ‹		*/
	HRGN	hGenifaRgn;		/*	ƒNƒŠƒbƒvƒŠ[ƒWƒ‡ƒ“ƒnƒ“ƒhƒ‹			*/
	HANDLE	hOrginalPen;	/*	ƒIƒŠƒWƒiƒ‹‚Ìƒyƒ“ƒnƒ“ƒhƒ‹			*/
	HANDLE	hOrginalBrush;	/*	ƒIƒŠƒWƒiƒ‹‚Ìƒuƒ‰ƒVƒnƒ“ƒhƒ‹			*/
	HANDLE	hOrginalFont;	/*	ƒIƒŠƒWƒiƒ‹‚ÌƒtƒHƒ“ƒgƒnƒ“ƒhƒ‹		*/
	HPALETTE hOrgPalette;	/*	ƒIƒŠƒWƒiƒ‹‚ÌƒpƒŒƒbƒgƒnƒ“ƒhƒ‹		*/
	HBITMAP hBitmap;		/*	“h‚è’×‚µƒrƒbƒgƒ}ƒbƒvƒnƒ“ƒhƒ‹		*/
	ULONG	ulRetry;		/*	HDCŽæ“¾‚ÌƒŠƒgƒ‰ƒC					*/
	CHAR strFunctionName[256];	/*	GENIFAƒEƒBƒ“ƒhƒE‹@”\–¼			*/
								/*	== ƒ†[ƒU‚ªƒEƒBƒ“ƒhƒEì¬ŽžŽw’è	*/
	RECT  rectRepaint;
	BOOL  bRepaint;
	DWORD wLastErr;
	short nScrrenLeft;
	short nScreenTop;
	short bMouseState;
	
	//	F”
	int	nBitCount;			/*	ƒsƒNƒZƒ‹‚ ‚½‚è‚Ìƒrƒbƒg”			*/
	
	//	ˆÈ‰ºGENEDIT
	short genedit_err_code;	/*	GENEDITƒGƒ‰[ƒR[ƒh					*/
	char  tmp_img_base[32];	/*	ƒeƒ“ƒ|ƒ‰ƒŠƒtƒ@ƒCƒ‹					*/
							//	 = "_TEMPIMG.$%X$";
	char  tmp_img_name[256];/*	ƒeƒ“ƒ|ƒ‰ƒŠƒtƒ@ƒCƒ‹ƒtƒ‹ƒpƒX			*/
	rect clip_r;			/*	ƒNƒŠƒbƒv‹éŒ`						*/
	rect phy_clip_r;		/*	ƒNƒŠƒbƒv‹éŒ`(•¨—À•W)				*/
	disp_item  *draw_list;
	draw_pool  *crnt_drawing;
//KIMURA 98/01/28 VDWG‘Î‰ž start
    short   app_xSize;                      // Žw’è‰æ–ÊƒTƒCƒY
    short   app_ySize;                      //
	struct pf_font_s load_fonts[PF_MAX_FONTS];

	struct g_font *g_font_list;
//KIMURA 98/01/28 VDWG‘Î‰ž end
//KIMURA 98/07/08 group_offset“ñd’è‹` start
	rect group_offset;
//KIMURA 98/07/08 group_offset“ñd’è‹` end
//KIMURA 98/07/23 ƒtƒŒ[ƒ€ŠÖŒW’Ç‰Á start
#if 0
//KDEBUG
//CE”Å‚Í‚Æ‚è‚ ‚¦‚¸ƒJƒbƒg
	frame_fd *gfm;
	frame_head tag_ctl;
	frame_list *last_sel;
	short	tag_color;
	frame_head tag_undo;
#endif
//KIMURA 98/07/23 ƒtƒŒ[ƒ€ŠÖŒW’Ç‰Á end
	image_fd   *tmp_img;
	char       *icon_slot;
	short pf_now;
	short in_sub;
	point *poly_pts;
	short num_pts;
	short poly_space;
	short img_id_num;
	short max_id_num;
	short paper_color;
	short edit_init;
#ifdef _WIN32_WCE
	POINT current_p;		
#endif
	jmp_buf read_top;

    /////////////////////////////////////////////
    /// OS-9                                 ////
    /////////////////////////////////////////////
	MSG_MBOX_ID		mbox;
	char			*mbox_name;

	GFX_DEV_ID		gfxdev;
	WIN_DEV_ID		windev;
	WIN_ID			win;
	WIN_STATUS		winstat;
	WIN_ID			root;
	WIN_STATUS		rootstat;
	WIN_CMAP_ID		cmap;
	DRW_CONTEXT_ID	drwctx;
	TXT_CONTEXT_ID	txtctx;				/* Text context ID */
	
	char win_devnam[CDB_MAX_DNAME];    	/* Name of window device */

	GFX_DMAP 		*dmap;				/* Visible drawmap */

	GFX_PIXEL 		pix[COLOR_MAX+1];	/* Pixel values for colors */

	/* OFF½¸Ø°Ý‹@”\’Ç‰Á 2000.05.16 */
	DRW_CONTEXT_ID	drwctxoff;          /* OFF½¸Ø°Ý—pÄÞÛ°ºÝÃ·½Ä */
	GFX_DMAP 		*dmapoff;			/* OFF½¸Ø°Ý—pÄÞÛ°Ï¯Ìß   */
	DRW_CONTEXT_ID	drwctxtmp;          /* ÄÞÛ°ºÝÃ·½Ä•ÛŽ—p     */
	GFX_DMAP 		*dmaptmp;			/* ÄÞÛ°Ï¯Ìß•ÛŽ—p       */
	DRW_CONTEXT_ID	drwctxBmp16;        /* ÄÞÛ°ºÝÃ·½ÄBMP16—p    */
	DRW_CONTEXT_ID	drwctxBmp1;         /* ÄÞÛ°ºÝÃ·½ÄBMP1—p     */
	short			x;					/* OFF½¸Ø°Ý—Ìˆæ¶       */
	short			y;					/* OFF½¸Ø°Ý—Ìˆæã       */
	short			w;					/* OFF½¸Ø°Ý—Ìˆæ•       */
	short			h;					/* OFF½¸Ø°Ý—Ìˆæ‚‚³     */
	short			nOffScr;			/* OFF½¸Ø°ÝÝ’èÌ×¸Þ 00.07.05 */
	short			nRgn;				/* Ø°¼Þ®ÝÛ¯¸¶³ÝÀ    00.07.05 */

	short			nPassWord;			/* Êß½Ü°ÄÞ•\Ž¦’†ƒtƒ‰ƒO  */

	short			do_trans;			/*BMP“]‘—Žž 0:“§‰ß‚µ‚È‚¢ 1:“§‰ß‚·‚é*/
	short			trans_color_idx;	/*“§‰ßF‚ÌƒCƒ“ƒfƒbƒNƒX*/
	short			font_color_idx;		/*•¶ŽšF‚ÌƒCƒ“ƒfƒbƒNƒX*/
	short			do_offscreen;		/*0:ƒIƒtƒXƒNƒŠ[ƒ“ˆ—‚µ‚È‚¢ 1:ƒIƒtƒXƒNƒŠ[ƒ“‚·‚é*/
	GFX_CM			now_cm;				/*NSV5:coding method=¸Þ×Ì¨¯¸Á¯Ìß”»’è—p */
	short			do_trans_rgb;		/*NSV5:RGB“§‰ß—L–³ 0:“§‰ß‚µ‚È‚¢ 1:“§‰ß‚·‚é */
	GFX_RGB			trans_color_rgb;	/*NSV5:“§‰ßF‚ÌRGB */
	short			str_blt_mix;		/*NSV51:•¶Žš—ñ•`‰æ‚ÌÐ·¼Ý¸ÞÓ°ÄÞ */
#endif //_LINUX
};
typedef _AGSWINDOW_SYS AGSWINDOW_SYS;
/********** ‰æ‘œ•\Ž¦ƒIƒvƒVƒ‡ƒ“ ***********/
#define IMG_DRAW_REALSIZE		0x0001		/* ƒIƒŠƒWƒiƒ‹ƒTƒCƒY‚Å•\Ž¦ */
#define IMG_DRAW_TRANS			0x0002		/* “§‰ßFŽw’è•\Ž¦         */
#define IMG_DRAW_CENTER			0x0004		/* ’†‰›•\Ž¦‚ÉµØ¼ÞÅÙ»²½Þ‚Å•\Ž¦ */
											/* ->REALSIZE–³‚µ‚ÌŽž‚Í‚Í‚Ýo‚µ‚½‚çƒXƒgƒŒƒbƒ` */


// 98.10.01 T.Sota

#define GS_FONT_STYLE_NORMAL		0x0000	
#define GS_FONT_STYLE_ITALIC		0x0001
#define GS_FONT_STYLE_BOLD			0x0002
#define GS_FONT_STYLE_BOLDITALIC	0x0003

#define GS_TEXT_POSITION_CENTER		0
#define GS_TEXT_POSITION_LEFT		1
#define GS_TEXT_POSITION_RIGHT		2
#define GS_TEXT_POSITION_TOP		1
#define GS_TEXT_POSITION_BOTTOM		2

typedef struct _TextAttribute{
//KIMURA 99/07/06 MBCS‘Î‰ž start
//	WORD szFontName[33];	// ƒtƒHƒ“ƒg–¼
#ifdef _UNICODE
	WCHAR szFontName[33];	// ƒtƒHƒ“ƒg–¼
#else	//_UNICODE
	TCHAR szFontName[33*2];	// ƒtƒHƒ“ƒg–¼
#endif	//_UNICODE
//KIMURA 99/07/06 MBCS‘Î‰ž end
	LONG nFontPoint;
	WORD wFontStyle;
	short bFontColor;
	short bBackColor;
	WORD wUnderline;
	WORD wStrikeOut;
	unsigned short nHPosition;
	unsigned short nHOffset;
	unsigned short nVPosition;
	unsigned short nVOffset;
}TEXTATTRIBUTE;	

//	!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
//	«««««    ˆÈ‰º‚ÍMS-C Ver.8.0ˆÈ‘O‚ÌŒÝŠ·ŠÖ”—p    «««««
//	!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
#define CT_ANK  0
#define CT_KJ1  1
#define CT_KJ2  2
#define CT_ILGL -1
struct find_t {
	char reserved[21];
	char attrib;
	unsigned short wr_time;
	unsigned short wr_date;
	long size;
	char name[13];
};
struct dosdate_t{
	unsigned char day;
	unsigned char month;
	unsigned char year;
	unsigned char dayofweek;
};
struct dostime_t{
	unsigned char hour;
	unsigned char minute;
	unsigned char second;
	unsigned char hsecond;
};
struct DOSDATEST{
	unsigned short day	:5;
	unsigned short mon	:4;
	unsigned short yar	:7;
};
struct DOSTIMEST{
	unsigned short sec	:5;
	unsigned short min	:6;
	unsigned short hor	:5;
};
//	!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
//	ªªªªª    ˆÈã‚ÍMS-C Ver.8.0ˆÈ‘O‚ÌŒÝŠ·ŠÖ”—p    ªªªªª 
//	!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

#pragma pack()

// T.Sota for clib
#ifdef _WIN32_WCE
#define EOF     (-1)
#endif


// T.Sota for clib


#endif

