#ifndef __MAUI_DUMMY_H___
#define __MAUI_DUMMY_H___
//#include "os9000_dummy.h"
//#include <stddef.h>
//#include ""
//maui_dummy.cpp�R���p�C���Ή�

typedef unsigned int   u_int32;
typedef unsigned short u_int16;
typedef unsigned char   u_int8;
typedef int 	int32;
typedef short	int16;
typedef u_int32 signal_code;
typedef u_int32 process_id;
typedef u_int32 error_code;
//#define _SIZE_T		unsigned long
//typedef	_SIZE_T		size_t;
#define SUCCESS 	0
#define NULL 0
#define FALSE 0
#define SUCCESS						(0)
#define EOS_MEMFUL 0xcf//http://lms.ee.hm.edu/~seck/AlleDateien/ECHTZEIT/Praktikum/E5_Uos9errno_h_17102005.pdf
	///	���Ή��̃T�[�r�X�G���[���Ӗ����܂�
#define EOS_UNKSVC					(-1)
	///	�R�[�f�B���O���\�b�h�i���m�N���r�b�g�}�b�v�j
#define GFX_CM_1BIT					(1)
#define GFX_CM_4BIT					(4)
	///	�R�[�f�B���O���\�b�h�iRGB555�j
#define GFX_CM_RGB555				(15)
	///	�R�[�f�B���O���\�b�h�iRGB565�j
#define GFX_CM_RGB565				(16)
	///	�R�[�f�B���O���\�b�h�iRGB655�j
#define GFX_CM_RGB655				(17)
	///	�R�[�f�B���O���\�b�h�iRGB888�j
#define GFX_CM_RGB888				(24)
	///	�R�[�f�B���O���\�b�h�i64�o�C�g���E�ɃA���C�����g����Ă���j
	///	@note GFX_CM_1BIT, GFX_CM_RGBxxx �Ƃ� OR �Ŏw�肵�܂�
#define GFX_CM_4BIT_64BYTE_ALIGN		(0x9C000004)
	///	�R�[�f�B���O���\�b�h�i4�o�C�g���E�ɃA���C�����g����Ă���j
	///	@note GFX_CM_1BIT, GFX_CM_RGBxxx �Ƃ� OR �Ŏw�肵�܂�
#define GFX_CM_4BIT_4BYTE_ALIGN		(0x98000004)

//maui_dummy.cpp�R���p�C���Ή�
//#include "_typedef_for_win.hpp"
typedef u_int32 GFX_CM;
typedef int32 GFX_POS;			/* X or Y coordinate in pixels */
typedef u_int32 GFX_DIMEN;		/* Width or Height in pixels */
typedef int32 GFX_OFFSET;		/* X or Y coordinate in pixels */
typedef u_int32 GFX_PIXEL;		/* Pixel value */
typedef int32 GFX_ANGLE;		/* Angle in 64ths of a degree */

typedef u_int32 GFX_RGB;		/* RGB color */
typedef u_int32 GFX_YUV;		/* YUV color */
typedef u_int32 GFX_A1_RGB;		/* RGB color with alpha flag */
typedef u_int32 GFX_YCBCR;		/* YCbCr color */
typedef u_int32 GFX_1A7_RGB;	/* RGB color with alpha flag & value */
typedef u_int32 GFX_1A7_YCBCR;	/* YCbCr color with alpha flag & value */
typedef int BOOLEAN;

typedef int WIN_MSG_MASK;

typedef void * INP_DEV_ID;
typedef void * WIN_DEV_ID;
typedef void * GFX_DEV_ID;
typedef void * GFX_VPORT_ID;
typedef void * GFX_CURSOR_ID;

//maui_cdb.h
#define CDB_MAX_DNAME   80	/* maximum length of a device name */
#define CDB_MAX_PARAM   128 /* maximum length of a parameter string */
//

//maui_dummy.cpp�R���p�C���Ή�
error_code filter (BOOLEAN *ret_use_msg, const void *msg, void *filter_data);
//

typedef enum {
	GFX_COLOR_NONE,				/* No color encoding */
	GFX_COLOR_RGB,				/* RGB color(s) */
	GFX_COLOR_YUV,				/* YUV color(s) */
	GFX_COLOR_A1_RGB,			/* RGB color(s) with alpha flag */
	GFX_COLOR_YCBCR,			/* YCbCr color(s) */
	GFX_COLOR_1A7_RGB,			/* RGB color(s) with alpha flag & value */
	GFX_COLOR_1A7_YCBCR			/* YCbCr color(s) with alpha flag & value */
} GFX_COLOR_TYPE;

typedef struct _GFX_PALETTE {
	u_int16 start_entry;		/* Starting entry */
	u_int16 num_colors;			/* Number of colors */
	GFX_COLOR_TYPE color_type;	/* Type of color table */
	union {
		GFX_RGB *rgb;			/* Array of "num_colors" RGB colors */
		GFX_YUV *yuv;			/* Array of "num_colors" YUV colors */
		GFX_A1_RGB *a1_rgb;		/* Array of "num_colors" RGB colors with */
								/* alpha flag */
		GFX_YCBCR *ycbcr;		/* Array of "num_colors" YCbCr colors */
		GFX_1A7_RGB *a1_7_rgb;	/* Array of "num_colors" RGB colors with */
								/* alpha flag & value */
		GFX_1A7_YCBCR *a1_7_ycbcr;
								/* Array of "num_colors" YCbCr colors with */
								/* alpha flag & value */
	} colors;
} GFX_PALETTE;

typedef struct _GFX_DMAP {
	GFX_CM coding_method;		/* Coding method */
	GFX_DIMEN width;			/* Width in pixels */
	GFX_DIMEN height;			/* Height in pixels */
	size_t line_size;			/* Line size in bytes (mul of GFX_LINE_PAD) */
	GFX_PIXEL *pixmem;			/* Pointer to pixel memory */
	u_int32 pixmem_shade;		/* Shade used to allocate pixmem */
	size_t pixmem_size;			/* Size of pixmem in bytes */
	GFX_PALETTE *palette;		/* Pointer to color palette if any */
} GFX_DMAP;

//maui_inp.h
typedef int INP_KEYMOD;

//maui_gfx.h
typedef struct _GFX_POINT {
	GFX_POS x,y;				/* X/Y position */
} GFX_POINT;

typedef struct _GFX_RECT {
	GFX_POS x,y;				/* Top-left corner of the rectangle */
	GFX_DIMEN width, height;	/* Width and height of the rectangle */
} GFX_RECT;

//maui_msg.h
#define MSG_TYPE_NONE 0			/* No message */
#define MSG_TYPE_PTR 1			/* Pointer messages */
#define MSG_TYPE_KEY 2			/* Keysym messages */
#define MSG_TYPE_WIN 4			/* Windowing messages */
#define MSG_TYPE_ANY 0xffffffff	/* Any message */


typedef struct _MSG_COMMON {
	u_int32 type;				/* Message type */
	u_int32 time_queued;		/* Time that the message was queued */
	process_id	pid;			/* Process ID of writer */
	void (*callback)(const void *msg);
								/* Message callback */
} MSG_COMMON;

#define MSG_MAX_MBOX_NAME (11+1)/* Maximum length of mailbox name is max */

typedef struct _MSG_MBOX_STATUS {
	char name[MSG_MAX_MBOX_NAME]; /* Mailbox name */
	u_int32 num_entries;		/* Max number of entries allowed in mailbox */
	u_int32 free_entries;		/* Number of free entries in the mailbox */
	size_t entry_size;			/* Size of each entry in bytes */
	u_int16 link_count;			/* Number of links to the mailbox */
	u_int32 write_mask;			/* Mask for writing to the queue */
	error_code (*filter)(BOOLEAN *ret_use_msg, const void *msg, void
		*filter_data);			/* Filter function */
	void *filter_data;			/* Application data for filter() */
} MSG_MBOX_STATUS;


//maui_win.h/maui_drw.h
typedef void * WIN_ID;
typedef void * WIN_DEV_ID;
typedef void * WIN_CMAP_ID;
typedef void * MSG_MBOX_ID;
typedef void * TXT_CONTEXT_ID;
typedef void * DRW_CONTEXT_ID;

typedef enum {
	MSG_BLOCK,						/* Block until a message is ready */
	MSG_NOBLOCK,					/* Do not block, return an error instead */
	MSG_SIGBLOCK					/* Block even if we get a signal */
} MSG_BLOCK_TYPE;

typedef enum {
	MSG_AT_HEAD,				/* Place at head of the queue */
	MSG_AT_TAIL					/* Place at tail of the queue */
} MSG_PLACEMENT;

typedef enum {
	WIN_FRONT,					/* In front of all siblings */
	WIN_BACK,					/* In back of all siblings */
	WIN_FRONT_OF,				/* In front of another sibling */
	WIN_BACK_OF					/* In back of another sibling */
} WIN_PLACEMENT;


typedef enum {
	WIN_MSG_BUTTON_DOWN,		/* Pointer button pressed */
	WIN_MSG_BUTTON_UP,			/* Pointer button released */
	WIN_MSG_BORDER_ENTER,		/* Pointer entered window */
	WIN_MSG_BORDER_LEAVE,		/* Pointer left window */
	WIN_MSG_CREATE,				/* Child window was created */
	WIN_MSG_DESTROY,			/* Window was destroyed */
	WIN_MSG_EXPOSE,				/* Part of window exposed */
	WIN_MSG_FOCUS_IN,			/* Received keyboard focus */
	WIN_MSG_FOCUS_OUT,			/* Lost keyboard focus */
	WIN_MSG_KEY_DOWN,			/* Key pressed */
	WIN_MSG_KEY_UP,				/* Key released */
	WIN_MSG_MOVE,				/* Window moved */
	WIN_MSG_MOVE_REQ,			/* Window move request */
	WIN_MSG_PTR,				/* Pointer moved */
	WIN_MSG_REPARENT,			/* Window was re-parented */
	WIN_MSG_RESIZE,				/* Window was re-sized */
	WIN_MSG_RESIZE_REQ,			/* Window re-size request */
	WIN_MSG_RESTACK,			/* Window was re-stack */
	WIN_MSG_RESTACK_REQ,		/* Window re-stack request */
	WIN_MSG_STATE,				/* Window state changed */
	WIN_MSG_STATE_REQ,			/* Window state change request */
	WIN_MSG_INK_OFF,			/* Inking turned off */
	WIN_MSG_KEYMOD_DOWN,    	/* Key modifier pressed */
	WIN_MSG_KEYMOD_UP,			/* Key modifier released */
	WIN_MSG_CURPOS,             /* Cursor moved */
	WIN_MSG_CURPOS_REQ          /* Request to move cursor */
} WIN_MSG_TYPE;

typedef enum {
	WIN_INK_OFF,				/* No inking method */
	WIN_INK_REPLACE				/* Replace method */
} WIN_INK_METHOD;

typedef struct _MSG_WIN_BORDER {
	MSG_COMMON com;				/* Common section */
	WIN_MSG_TYPE wtype;			/* Window message type */
	WIN_DEV_ID windev;			/* Windowing device ID */
	WIN_ID win;					/* Window message is for */
	GFX_POINT root_pos;			/* Border position in root */
	GFX_POINT position;			/* Border position in parent */
} MSG_WIN_BORDER;

typedef struct _MSG_WIN_BUTTON {
	MSG_COMMON com;				/* Common section */
	WIN_MSG_TYPE wtype;			/* Window message type */
	WIN_DEV_ID windev;			/* Windowing device ID */
	WIN_ID win;					/* Window message is for */
	u_int8 button;				/* Button that changed (0-7) */
	u_int8 button_state;		/* State of all ptr buttons */
	GFX_POINT root_pos;			/* Button position in root */
	GFX_POINT position;			/* Button position in parent */
	wchar_t  keysym;				/* Original key symbol */
} MSG_WIN_BUTTON;

typedef struct _MSG_WIN_COMMON {
	MSG_COMMON com;				/* Common section */
	WIN_MSG_TYPE wtype;			/* Window message type */
	WIN_DEV_ID windev;			/* Windowing device ID */
	WIN_ID win;					/* Window message is for */
} MSG_WIN_COMMON;

typedef struct _MSG_WIN_CREATE {
	MSG_COMMON com;				/* Common section */
	WIN_MSG_TYPE wtype;			/* Window message type */
	WIN_DEV_ID windev;			/* Windowing device ID */
	WIN_ID win;					/* Window message is for */
	WIN_ID create_win;			/* Window created */
	GFX_POINT position;			/* Position in parent */
	GFX_DIMEN width;			/* Width of window */
	GFX_DIMEN height;			/* Height of window */
} MSG_WIN_CREATE;

typedef struct _MSG_WIN_DESTROY {
	MSG_COMMON com;				/* Common section */
	WIN_MSG_TYPE wtype;			/* Window message type */
	WIN_DEV_ID windev;			/* Windowing device ID */
	WIN_ID win;					/* Window message is for */
	WIN_ID destroy_win;			/* Window destroyed */
} MSG_WIN_DESTROY;

typedef struct _MSG_WIN_EXPOSE {
	MSG_COMMON com;				/* Common section */
	WIN_MSG_TYPE wtype;			/* Window message type */
	WIN_DEV_ID windev;			/* Windowing device ID */
	WIN_ID win;					/* Window message is for */
	GFX_RECT exposed;			/* Exposed rectangle in parent */
} MSG_WIN_EXPOSE;

typedef struct _MSG_WIN_FOCUS {
	MSG_COMMON com;				/* Common section */
	WIN_MSG_TYPE wtype;			/* Window message type */
	WIN_DEV_ID windev;			/* Windowing device ID */
	WIN_ID win;					/* Window message is for */
} MSG_WIN_FOCUS;

typedef struct _MSG_WIN_INK_OFF {
	MSG_COMMON com;				/* Common section */
	WIN_MSG_TYPE wtype;			/* Window message type */
	WIN_DEV_ID windev;			/* Windowing device ID */
	WIN_ID win;					/* Window message is for */
	WIN_ID obscure_win;			/* Obscuring window that caused disable */
} MSG_WIN_INK_OFF;

typedef struct _MSG_WIN_KEY {
	MSG_COMMON com;				/* Common section */
	WIN_MSG_TYPE wtype;			/* Window message type */
	WIN_DEV_ID windev;			/* Windowing device ID */
	WIN_ID win;					/* Window message is for */
	wchar_t keysym;				/* Key symbol */
	INP_KEYMOD key_modifiers;	/* key modifiers */
} MSG_WIN_KEY;

typedef struct _MSG_WIN_MOVE {
	MSG_COMMON com;				/* Common section */
	WIN_MSG_TYPE wtype;			/* Window message type */
	WIN_DEV_ID windev;			/* Windowing device ID */
	WIN_ID win;					/* Window message is for */
	WIN_ID move_win;			/* Window moved or requested to be moved */
	GFX_POINT position;			/* New position in parent */
} MSG_WIN_MOVE;

typedef struct _MSG_WIN_PTR {
	MSG_COMMON com;				/* Common section */
	WIN_MSG_TYPE wtype;			/* Window message type */
	WIN_DEV_ID windev;			/* Windowing device ID */
	WIN_ID win;					/* Window message is for */
	GFX_POINT root_pos;			/* New position in root */
	GFX_POINT position;			/* New position in parent */
	wchar_t keysym;				/* Original key symbol */
} MSG_WIN_PTR;

typedef struct _MSG_WIN_REPARENT {
	MSG_COMMON com;				/* Common section */
	WIN_MSG_TYPE wtype;			/* Window message type */
	WIN_DEV_ID windev;			/* Windowing device ID */
	WIN_ID win;					/* Window message is for */
	WIN_ID new_parent;			/* New parent window */
	WIN_PLACEMENT placement;	/* New placement */
	WIN_ID ref_win;				/* Reference window for new placement */
	GFX_POINT position;			/* New position in parent */
} MSG_WIN_REPARENT;

typedef struct _MSG_WIN_RESIZE {
	MSG_COMMON com;				/* Common section */
	WIN_MSG_TYPE wtype;			/* Window message type */
	WIN_DEV_ID windev;			/* Windowing device ID */
	WIN_ID win;					/* Window message is for */
	WIN_ID resize_win;			/* Window resized or requested to be resized */
	GFX_DIMEN width;			/* New width */
	GFX_DIMEN height;			/* New height */
} MSG_WIN_RESIZE;

typedef struct _MSG_WIN_RESTACK {
	MSG_COMMON com;				/* Common section */
	WIN_MSG_TYPE wtype;			/* Window message type */
	WIN_DEV_ID windev;			/* Windowing device ID */
	WIN_ID win;					/* Window message is for */
	WIN_ID restack_win;			/* Window restacked or requested to be */
								/* restacked */
	WIN_PLACEMENT placement;	/* New placement */
	WIN_ID ref_win;				/* Reference window for new placement */
} MSG_WIN_RESTACK;

typedef struct _MSG_WIN_STATE {
	MSG_COMMON com;				/* Common section */
	WIN_MSG_TYPE wtype;			/* Window message type */
	WIN_DEV_ID windev;			/* Windowing device ID */
	WIN_ID win;					/* Window message is for */
	WIN_ID state_win;			/* Window whose state was changed or */
								/* requested to be changed. */
	BOOLEAN new_state;			/* New state */
} MSG_WIN_STATE;

typedef struct _MSG_WIN_CURPOS {
	MSG_COMMON com;				/* Common section */
	WIN_MSG_TYPE wtype;			/* Window message type */
	WIN_DEV_ID windev;			/* Windowing device ID */
	WIN_ID win;					/* Window message is for */
	WIN_ID base_win;			/* Window which coordinate system is used*/
	GFX_POINT position;			/* New cursor position in window */
} MSG_WIN_CURPOS;
typedef union _WIN_MSG {
	MSG_WIN_BORDER border;		/* Border enter/leave message */
	MSG_WIN_BUTTON button;		/* Button down/up message */
	MSG_WIN_CREATE create;		/* Create child window message */
	MSG_WIN_DESTROY destroy;	/* Destroy window message */
	MSG_WIN_EXPOSE expose;		/* Expose message */
	MSG_WIN_FOCUS focus;		/* Focus in/out message */
	MSG_WIN_KEY winkey;			/* Key down/up message */
	MSG_WIN_MOVE move;			/* Window move message */
	MSG_WIN_PTR winptr;			/* Pointer move message */
	MSG_WIN_REPARENT reparent;	/* Re-parent window message */
	MSG_WIN_RESIZE resize;		/* Window re-sized message */
	MSG_WIN_RESTACK restack;	/* Window Re-stacked message */
	MSG_WIN_STATE state;		/* Window state change message */
	MSG_WIN_INK_OFF inkoff;		/* Inking turned off message */
    MSG_WIN_CURPOS setcurpos; /* Set cursor position */
	MSG_WIN_COMMON any_win;		/* Any window message */
	MSG_COMMON any;				/* Common for all messages */
} WIN_MSG;

typedef void (*WIN_CALLBACK)(const WIN_MSG *msg, void *user_data);

typedef struct _WIN_STATUS {
	WIN_DEV_ID windev;			/* Windowing device ID */
	WIN_ID parent;				/* Parent window */
	WIN_ID child_front;			/* Child window in front of all others */
	WIN_ID child_back;			/* Child window in back of all others */
	WIN_ID sib_front_of;		/* Sibling in front of window */
	WIN_ID sib_back_of;			/* Sibling in back of window */
	BOOLEAN state;				/* Window state */
	GFX_POINT root_pos;			/* Window position in root */
	GFX_POINT position;			/* Window position in parent */
	GFX_DIMEN width;			/* Window width */
	GFX_DIMEN height;			/* Window height */
	u_int32 cursor_id;			/* Cursor ID (0 if none) */
	WIN_INK_METHOD ink_method;	/* Inking method */
	GFX_PIXEL ink_pixel;		/* Inking pixel value */
	u_int32 msg_mask;			/* Message mask */
	WIN_CALLBACK callback;		/* Callback for messages */
	void *user_data;			/* User data for callback */
	DRW_CONTEXT_ID drwctx;		/* Drawing context */
	TXT_CONTEXT_ID txtctx;		/* Text context */
	WIN_CMAP_ID cmap;			/* Colormap ID (NULL if none) */
	process_id owner_pid;		/* Process ID that owns this window */
} WIN_STATUS;

typedef struct _WIN_DEV_STATUS {
	GFX_DEV_ID gfxdev;			/* Graphics device ID */
	WIN_ID root_win;			/* Root window */
	GFX_DIMEN width;			/* Width of root window */
	GFX_DIMEN height;			/* Height of root window */
	GFX_CM coding_method;		/* Coding method of device */
	WIN_ID focus_win;			/* Window with keyboard focus */
	process_id owner_pid;		/* Process ID that owns this device */
} WIN_DEV_STATUS;

typedef enum {
    WIN_CMATCH_NONE,    /* Always allocate a new cell*/
    WIN_CMATCH_CLOSEST, /* Never allocate a new cell*/
    WIN_CMATCH_CLOSE,   /* Allocate cell only if no close-enough match*/
    WIN_CMATCH_EXACT    /* Allocate cell only if no exact match */
} WIN_CMATCH;


//maui_gfx.h
typedef union _GFX_COLOR_VALUE {
	GFX_RGB rgb;				/* RGB color */
	GFX_YUV yuv;				/* YUV color */
	GFX_A1_RGB a1_rgb;			/* RGB color with alpha flag */
	GFX_YCBCR ycbcr;			/* YCbCr color */
	GFX_1A7_RGB a1_7_rgb;		/* RGB color with alpha flag & value */
	GFX_1A7_YCBCR a1_7_ycbcr;	/* YCbCr color with alpha flag & value */
	u_int8 reserved[8];			/* Force maximum size to be 8 bytes */
} GFX_COLOR_VALUE;

//maui_blt.h

typedef void * BLT_CONTEXT_ID;

typedef enum {
	BLT_MIX_REPLACE,			/* Source */
	BLT_MIX_SXD,				/* Source XOR destination */
	BLT_MIX_N_SXD,				/* NOT (source XOR destination) */
	BLT_MIX_SOD,				/* Source OR destination */
	BLT_MIX_N_SOD,				/* NOT (source OR destination) */
	BLT_MIX_NS_AD,				/* (NOT source) AND destination */
	BLT_MIX_SO_ND,				/* Source OF (NOT destination) */
	BLT_MIX_SPD,				/* Source plus (arithmetic) destination */
	BLT_MIX_DMS,				/* Destination minus (arithmetic) source */
	BLT_MIX_SPO,				/* Source plus offset */
	BLT_MIX_RWT,				/* Replace with transparency checking */
	BLT_MIX_RWM					/* Replace with transparency mask checking */
} BLT_MIX;

//maui_txt.h
typedef enum {
	TXT_FONTYPE_MONO,			/* Mono-spaced font */
	TXT_FONTYPE_PROP			/* Proportional spaced font */
} TXT_FONTYPE;

typedef struct _TXT_RANGTBL {
	wchar_t first_char;			/* First character in font */
	wchar_t last_char;			/* Last character in font */
	GFX_OFFSET *offset_tbl;		/* Pointer to offset table */
	GFX_DIMEN *width_tbl;		/* Pointer to width table */
	GFX_DMAP *bitmap;			/* Pointer to bitmap */
} TXT_RANGTBL;

typedef struct _TXT_FONT {
	TXT_FONTYPE font_type;		/* Font type (mono or proportional) */
	GFX_DIMEN width;			/* Maximum cell width */
	GFX_DIMEN height;			/* Cell height */
	GFX_DIMEN ascent;			/* Ascent above baseline */
	GFX_DIMEN descent;			/* Descent below baseline */
	wchar_t default_char;		/* Default character */
	u_int8 num_ranges;			/* Number of ranges */
	TXT_RANGTBL *range_tbl;		/* Pointer to range table */
} TXT_FONT;

typedef struct _TXT_CONTEXT_PARAMS {
	GFX_DEV_ID gfxdev;			/* Graphics device ID */
	const TXT_FONT *font;		/* Current font */
	int16 cpad;					/* Additional padding between characters */
	BLT_MIX mixmode;			/* Mixing mode for Bit-BLT operations */
	u_int8 exptbl_entries;		/* Number of entries in exptbl */
	const GFX_PIXEL *exptbl;	/* Pixel expansion table */
	GFX_PIXEL transpixel;		/* Transparent pixel (1 pixel only) */
	GFX_PIXEL ofspixel;			/* Offset pixel value (1 pixel only) */
	const GFX_DMAP *dstdmap;	/* Destination drawmap (NULL if none) */
	GFX_POINT origin;			/* Drawing origin */
	GFX_RECT draw_area;			/* Drawing area */
	u_int32 num_clip_areas;		/* Number of clipping areas */
	const GFX_RECT *clip_areas;	/* Array of clipping areas */
} TXT_CONTEXT_PARAMS;

//msg_cdb.h
/* CDB Device Type Codes */
typedef enum {
  CDB_TYPE_SYSTEM     = 0,   /* System */
  CDB_TYPE_CDC        = 1,   /* CD-Control Unit */
  CDB_TYPE_SOUND      = 2,   /* Sound Processor */
  CDB_TYPE_GRAPHIC    = 3,   /* Video Output Processor */
  CDB_TYPE_NVRAM      = 4,   /* Non-volatile Random Access memory */
  CDB_TYPE_REMOTE     = 5,   /* Remote Pointing and Key Devices */
  CDB_TYPE_IROUT      = 6,   /* IR Output Blaster */
  CDB_TYPE_PIPEDEV    = 9,   /* Pipe Device */
  CDB_TYPE_SER        = 20,  /* SCF Serial Device */
  CDB_TYPE_PRNT       = 21,  /* SCF Parallel Printer Device */
  CDB_TYPE_MIDI       = 25,  /* SCF MIDI device */
  CDB_TYPE_LED        = 26,  /* LED device */
  CDB_TYPE_RAM        = 30,  /* RAM extensions */
  CDB_TYPE_FLASH      = 31,  /* FLASH RAM */
  CDB_TYPE_FD         = 40,  /* RBF (Universal Format) Floppy Disk */
  CDB_TYPE_HD         = 50,  /* RBF Hard Disk */
  CDB_TYPE_PCFD       = 60,  /* PCF (MS-DOS Format) Floppy Disk */
  CDB_TYPE_PCHD       = 70,  /* PCF (MS-DOS Format) Hard Disk */
  CDB_TYPE_TAPE       = 80,  /* SBF Format Magnetic Tape */
  CDB_TYPE_MPV        = 90,  /* MPEG Video */
  CDB_TYPE_MPA        = 91,  /* MPEG Audio */
  CDB_TYPE_ANET       = 100, /* NFM (Arcnet) Local Area Network */   
  CDB_TYPE_ENET       = 101, /* IFMAN (Ethernet) Local Area Network */
  CDB_TYPE_ISDN       = 110, /* ISM (ISDN) Wide Area Network */
  CDB_TYPE_RTNFM      = 111, /* RTNFM Real-Time Wide Area Network */
  CDB_TYPE_SPF        = 112, /* SPF Device */
  CDB_TYPE_CTRLCHAN   = 113, /* Control Channel device */
  CDB_TYPE_DATACHAN   = 114, /* Data Channel device */
  CDB_TYPE_MACFD      = 120, /* MACFM floppy disk */
  CDB_TYPE_MACHD      = 130, /* MACFM hard disk */
  CDB_TYPE_WIN        = 1000 /* MAUI Win logical device */
} CDB_TYPE;

//maui_inp.h
typedef int INP_PTR_SUBTYPE;
#define INP_PTR_DOWN    1        /* Pointer button down */
#define INP_PTR_UP      2        /* Pointer button up */
#define INP_PTR_MOVE    4        /* Pointer move */

//-------
error_code win_alloc_cmap_color(GFX_PIXEL *ret_pixel, WIN_CMAP_ID cmap,	GFX_COLOR_VALUE color);
error_code win_close_inpdev(WIN_DEV_ID windev, INP_DEV_ID inpdev);
error_code win_create_cmap(WIN_CMAP_ID *ret_cmap, WIN_DEV_ID windev,GFX_COLOR_TYPE color_type);
error_code win_create_dev(WIN_DEV_ID *ret_windev, GFX_DEV_ID *ret_gfxdev,WIN_ID *ret_root, const char *win_devname, const char *gfx_devname,u_int8 res_index, u_int8 cm_index, MSG_MBOX_ID mbox);
error_code win_create_win(WIN_ID *ret_win, WIN_ID parent_win, GFX_POS x, GFX_POS y, GFX_DIMEN width, GFX_DIMEN height, WIN_MSG_MASK mask, WIN_PLACEMENT placement, ...);
error_code win_destroy_cmap(WIN_CMAP_ID cmap);
error_code win_destroy_dev(WIN_DEV_ID windev);
error_code win_destroy_win(WIN_ID win);
error_code win_get_dev_status(WIN_DEV_STATUS *ret_dev_status, WIN_DEV_ID windev);
error_code win_get_win_status(WIN_STATUS *ret_win_status, WIN_ID win);
error_code win_lock_region(WIN_ID win, GFX_POS x, GFX_POS y, GFX_DIMEN width, GFX_DIMEN height);
error_code win_move_win(WIN_ID win, GFX_POS x, GFX_POS y);
error_code win_open_dev(WIN_DEV_ID *ret_windev, GFX_DEV_ID *ret_gfxdev,	WIN_ID *ret_root, const char *device_name, MSG_MBOX_ID mbox);
error_code win_open_inpdev(INP_DEV_ID *ret_inpdev, WIN_DEV_ID windev, const	char *device_name);
error_code win_reparent_win(WIN_ID win, WIN_ID new_parent_win, GFX_POS new_x, GFX_POS new_y, WIN_PLACEMENT placement, ...);
error_code win_resize_win(WIN_ID win, GFX_DIMEN width, GFX_DIMEN height);
error_code win_restack_win(WIN_ID win, WIN_PLACEMENT placement, ...);
error_code win_set_callback(WIN_ID win, WIN_CALLBACK callback, void	*user_data);
error_code win_set_cmap(WIN_ID win, WIN_CMAP_ID cmap);
error_code win_set_color_match(WIN_CMAP_ID cmap, WIN_CMATCH method);
error_code win_set_drw_area(WIN_ID win, GFX_POS x, GFX_POS y, GFX_DIMEN width, GFX_DIMEN height);
error_code win_set_drw_context(WIN_ID win, DRW_CONTEXT_ID context);
error_code win_set_focus(WIN_ID win);
error_code win_set_msg_mask(WIN_ID win, WIN_MSG_MASK mask);
error_code win_set_state(WIN_ID win, BOOLEAN active);
error_code win_set_txt_context(WIN_ID win, TXT_CONTEXT_ID context);
error_code win_unlock_region(WIN_ID win);

//maui_gfx.h
error_code gfx_open_dev(GFX_DEV_ID *ret_gfxdev, const char *device_name);
#define GFX_CM_RGB565       16  /* 16 bpp RGB 5:6:5 */

typedef enum {
	GFX_INTL_OFF,				/* Interlace mode is off */
	GFX_INTL_ON,				/* Interlace mode is on */
	GFX_INTL_REPEAT				/* Interlace mode is on in field repeat mode */
} GFX_INTL_MODE;

typedef struct _GFX_DEV_RES {
	GFX_DIMEN disp_width;		/* Display width */
	GFX_DIMEN disp_height;		/* Display height */
	u_int16 refresh_rate;		/* Refresh rate in hertz */
	GFX_INTL_MODE intl_mode;	/* Interlace mode */
	u_int16 aspect_x;			/* X dimension of aspect ratio */
	u_int16 aspect_y;			/* Y dimension of aspect ratio */
} GFX_DEV_RES;

typedef enum {
	GFX_VPORT_FRONT,			/* In front */
	GFX_VPORT_BACK,				/* In back */
	GFX_VPORT_FRONT_OF,			/* In front of the specified viewport */
	GFX_VPORT_BACK_OF			/* In back of the specified viewport */
} GFX_VPORT_PLACEMENT;

typedef struct _GFX_DEV_CM {
	GFX_CM coding_method;		/* Coding method */
	BOOLEAN clut_based;			/* TRUE if CLUT-based, otherwise FALSE */
	u_int16 dm2dp_xmul;			/* Multiplier to convert X coordinates */
	u_int16 dm2dp_ymul;			/* Multiplier to convert Y coordinates */
	u_int8 num_color_types;		/* Number of color types */
	GFX_COLOR_TYPE *color_types;/* Array of color types */
} GFX_DEV_CM;

typedef struct _GFX_DEV_CAP {
	char *hw_type;				/* Hardware type */
	char *hw_subtype;			/* Hardware subtype */
	BOOLEAN sup_vpmix;			/* Supports viewport mixing */
	BOOLEAN sup_extvid;			/* Supports external video */
	BOOLEAN sup_bkcol;			/* Supports backdrop color */
	BOOLEAN sup_vptrans;		/* Supports viewport transparency */
	BOOLEAN sup_vpinten;		/* Supports vport intensity */
	BOOLEAN sup_sync;			/* Supports retrace synchronization */
	u_int8 num_res;				/* Number of display resolutions supported */
	GFX_DEV_RES *res_info;		/* Array of display resolutions supported */
	u_int8 dac_depth;			/* Depth of the DAC in bits */
	u_int8 num_cm;				/* Number of coding methods supported */
	GFX_DEV_CM *cm_info;		/* Array of coding methods supported */
	BOOLEAN sup_decode;			/* Supports video decoding */
} GFX_DEV_CAP;


//maui_msg.h
error_code msg_get_mbox_status(MSG_MBOX_STATUS *ret_mbox_status, MSG_MBOX_ID mbox);

//maui_drw.h
//error_code drw_gdc_sync (DRW_CONTEXT_ID);
#define drw_gdc_sync(a)		//empty function

typedef enum {
	DRW_FM_OUTLINE,				/* Draw the outline of the shape */
	DRW_FM_SOLID				/* Draw a solid shape */
} DRW_FM;


//maui_cdb.h
error_code cdb_get_ddr(CDB_TYPE type, u_int32 num, char *name, char *param);

//Linux�v���g�^�C�v�쐬�̂��߂�maui�֐��錾
error_code txt_create_font(TXT_FONT **ret_font, u_int32 shade, u_int8 num_ranges);
error_code txt_destroy_font(TXT_FONT *font);
error_code txt_get_context(TXT_CONTEXT_PARAMS *ret_context_params, TXT_CONTEXT_ID context);

error_code msg_close_mbox(MSG_MBOX_ID mbox);
error_code msg_create_mbox(MSG_MBOX_ID *ret_mbox, const char *mbox_name, u_int32 num_entries, size_t entry_size, u_int32 color);
error_code msg_flush(MSG_MBOX_ID mbox, u_int32 mask);
error_code msg_get_mbox_status(MSG_MBOX_STATUS *ret_mbox_status, MSG_MBOX_ID mbox);
error_code msg_open_mbox(MSG_MBOX_ID *ret_mbox, const char *mbox_name, size_t *entry_size);
error_code msg_peek(MSG_MBOX_ID mbox, void *msg, u_int32 mask, MSG_BLOCK_TYPE block_type);
error_code msg_read(MSG_MBOX_ID mbox, void *msg, u_int32 mask, MSG_BLOCK_TYPE block_type);
error_code msg_send_sig(MSG_MBOX_ID mbox, u_int32 mask, signal_code signal);
error_code msg_write(MSG_MBOX_ID mbox, const void *msg, MSG_BLOCK_TYPE block_type, MSG_PLACEMENT placement);
error_code r13_msg_dispatch(const void *msg);
error_code win_set_msg_mask(WIN_ID win, u_int32 mask);

error_code maui_init(void);
error_code maui_term(void);

error_code gfx_alloc_mem(GFX_DEV_ID gfxdev, size_t *size, void **mem_ptr, u_int32 color);
error_code gfx_close_dev(GFX_DEV_ID gfxdev);
error_code gfx_create_dmap(GFX_DMAP **ret_dmap, u_int32 dmap_shade);
error_code gfx_create_vport(GFX_VPORT_ID *ret_vport, GFX_DEV_ID gfxdev, GFX_POS x,
							GFX_POS y, GFX_DIMEN width, GFX_DIMEN height, GFX_VPORT_PLACEMENT placement, ...);
error_code gfx_dealloc_mem(GFX_DEV_ID gfxdev, size_t size, void *mem_ptr, u_int32 color);
error_code gfx_destroy_dmap(GFX_DMAP *dmap);
error_code gfx_destroy_vport(GFX_VPORT_ID vport);
error_code gfx_get_dev_cap(const GFX_DEV_CAP **ret_dev_cap, GFX_DEV_ID gfxdev);
error_code gfx_init(void);
error_code gfx_set_dmap_pixmem(GFX_DMAP *dmap, GFX_PIXEL *pixmem, u_int32 shade, size_t size);
error_code gfx_set_dmap_size(GFX_DMAP *dmap, GFX_CM coding_method, GFX_DIMEN width, GFX_DIMEN height);
error_code gfx_set_vport_dmap(GFX_VPORT_ID vport, const GFX_DMAP *dmap, GFX_POS x, GFX_POS y);
error_code gfx_set_vport_state(GFX_VPORT_ID vport, BOOLEAN active);
error_code gfx_update_display(GFX_DEV_ID gfxdev, BOOLEAN sync);
error_code open_gfx_dev(GFX_DEV_ID *ret_gfxdev);

error_code drw_create_context(DRW_CONTEXT_ID *ret_context, GFX_DEV_ID gfxdev);
error_code drw_ellipse(DRW_CONTEXT_ID context, GFX_POS x, GFX_POS y, GFX_DIMEN xradius, GFX_DIMEN yradius);
short drw_rectangle2(DRW_CONTEXT_ID context, GFX_POS x, GFX_POS y, GFX_DIMEN width, GFX_DIMEN height);
error_code drw_set_context_cpymix(DRW_CONTEXT_ID context, BLT_MIX mixmode);
error_code drw_set_context_dst(BLT_CONTEXT_ID context, const GFX_DMAP *dstdmap);
error_code drw_set_context_expmix(DRW_CONTEXT_ID context, BLT_MIX mixmode);
error_code drw_set_context_trans(DRW_CONTEXT_ID context,GFX_PIXEL transpixel);

error_code cdb_get_ddr(CDB_TYPE type, u_int32 num, char *name, char *param);
error_code cdb_init(void);
error_code cdb_term(void);

error_code blt_copy_block(BLT_CONTEXT_ID context, GFX_POS dstx, GFX_POS dsty,
							GFX_POS srcx, GFX_POS srcy, GFX_DIMEN width, GFX_DIMEN height);
error_code blt_create_context(BLT_CONTEXT_ID *ret_context, GFX_DEV_ID gfxdev);
error_code blt_destroy_context(BLT_CONTEXT_ID context);
error_code blt_draw_vline(BLT_CONTEXT_ID context, GFX_POS dstx, GFX_POS dsty, GFX_DIMEN height);
error_code blt_set_context_dst(BLT_CONTEXT_ID context, const GFX_DMAP *dstdmap);
error_code blt_set_context_src(BLT_CONTEXT_ID context, const GFX_DMAP *srcdmap);

typedef union {
	u_int32 group_user; 		/* group/user numbers */
	struct {
		u_int16 grp; 			/* group number	*/
		u_int16 usr; 			/* user number	*/
	} grp_usr;
} owner_id;
typedef struct mh_com {
	u_int16
		m_sync,			/* sync bytes       								*/
		m_sysrev;		/* system revision check value						*/
	u_int32
		m_size;			/* module size										*/
	owner_id
		m_owner;		/* group/user id									*/
	u_int32
		m_name;			/* offset to module name							*/
	u_int16
		m_access,		/* access permissions								*/
		m_tylan,		/* type/lang										*/
		m_attrev,		/* attributes/revision   							*/
		m_edit;			/* edition											*/
	u_int32
		m_needs,		/* module hardware requirements flags  (reserved)	*/
		m_share,		/* shared data offset								*/
		m_symbol,		/* symbol table offset								*/
		m_exec,			/* offset to execution entry point					*/
		m_excpt,		/* offset to exception entry point					*/
		m_data,			/* data storage requirement							*/
		m_stack,		/* stack size										*/
		m_idata,		/* offset to initialized data						*/
		m_idref,		/* offset to data reference lists					*/
		m_init,			/* initialization routine offset					*/
		m_term;			/* termination routine offset						*/
	u_int32
		m_dbias,		/* data area bias									*/
		m_cbias;		/* code area bias									*/
	u_int16
		m_ident;		/* ident code for ident program						*/
	char
		m_spare[8];		/* reserved bytes									*/
	u_int16
		m_parity; 		/* header parity									*/
} mh_com, *Mh_com;
typedef struct _DRW_CONTEXT_PARAMS
{
	GFX_DEV_ID gfxdev; /* Graphics device */
	DRW_FM fill_mode; /* Fill mode */
	//DRW_LS line_style; /* Line style */
	u_int32 dash_pattern; /* Dash pattern */
	u_int16 dash_magnify; /* Magnification for dash ptn */
	BLT_MIX mixmode; /* Mixing mode */
	GFX_PIXEL drwpixel; /* Pixel value for drawing */
	GFX_PIXEL transpixel; /* Transparent pixel value */
	GFX_PIXEL ofspixel; /* Offset pixel value */
	const GFX_DMAP *dstdmap; /* Destination drawmap */
	GFX_POINT origin; /* Drawing origin */
	GFX_RECT draw_area; /* Drawing area */
	u_int32 num_clip_areas; /* Number of clipping areas */
	const GFX_RECT *clip_areas;/* Array of clipping areas */
	BLT_MIX cpymix; /* Mixing mode for copying */
	BLT_MIX expmix; /* Mixing mode for expanding */
	const GFX_DMAP *srcdmap; /* Source dmap (NULL if none) */
	u_int8 exptbl_entries; /* Number of entries in extbl */
	const GFX_PIXEL *exptbl; /* Pixel expansion table */
	const GFX_DMAP *mask_dmap; /* Mask drawmap (NULL if none */
} DRW_CONTEXT_PARAMS;
typedef mh_com *Mh_data, mh_data;


#endif //__MAUI_DUMMY_H___
