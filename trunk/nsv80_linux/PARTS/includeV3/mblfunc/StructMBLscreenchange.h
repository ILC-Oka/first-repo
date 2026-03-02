// ==========================================================================
// @(h) StructMBLscreenchange.h 

// @(s)
// ‰æ–ÊØŠ·‹@”\—pƒwƒbƒ_[ƒtƒ@ƒCƒ‹
//				 
// ì¬     2006.07.21 (s.okui)

// C³—š—ð
// 2006.07.21 s.okui	V‹Kì¬

#pragma pack(2)

#include "StructMBLpopupmenu.h"

/**
 *	prototype
 **/

long		MBLLoadScreenchange( void* pHandle, void* pData, FILE* fp );
void		MBLSetAddressScreenChange( void* pHandle, void* pData, short nSynchronized, short nType );
MBLRESULT	MBLFuncScreenChange( void* pHandle, WORD wType, void* pData, short nSynchronized );
void*		MBLAllocScreenChange( void* pHandle );
void		MBLFreeScreenChange( void* pHandle, void* pData );
MBLRESULT 	MBLCommandScreenChange( void* pHandle, void* pData, WORD wCommand, void* pParam, void* pResult, short nSynchronized);


/**
 *	define
 **/

/** ƒVƒXƒeƒ€ƒƒjƒ…[ **/
#define	MBL_SYS_MENU_PAGE				4002	
#define	MBL_SYS_OPE_LOG1				4013	//[NSV720]
#define	MBL_SYS_OPE_LOG2				4014	//[NSV720]
#define	MBL_SYS_SWITCHBOX				4035	
#define MBL_SYS_CAPTUREDISP				4029
#define MBL_SYS_TROUBLE					4402
#define MBL_SYS_LADDERMONITOR			4036	// ƒ‰ƒ_[ƒ‚ƒjƒ^‹@”
#define MBL_SYS_PROCON_CS				4037	// ƒvƒƒRƒ“‹@”\(CS)
#define MBL_SYS_PROCON_C				4038	// ƒvƒƒRƒ“‹@”\(C)
#define MBL_SYS_DATATRACE				4501	// ƒf[ƒ^ƒgƒŒ[ƒX‹@”
#define MBL_SYS_NEX_TS_USER_ERROR			4508	// ƒgƒ‰ƒuƒ‹ƒVƒ…[ƒ^‹@”\(ƒ†[ƒUˆÙí)
#define MBL_SYS_NEX_TS_USER_LOG				4509	// ƒgƒ‰ƒuƒ‹ƒVƒ…[ƒ^‹@”\(ƒ†[ƒUƒCƒxƒ“ƒgƒƒO)
#define MBL_SYS_NEX_TS_CTRL_ERROR_MODULE	4510	// ƒgƒ‰ƒuƒ‹ƒVƒ…[ƒ^‹@”\(ƒRƒ“ƒgƒ[ƒ‰ˆÙí‹@”\ƒ‚ƒWƒ…[ƒ‹)
#define MBL_SYS_NEX_TS_CTRL_LOG				4511	// ƒgƒ‰ƒuƒ‹ƒVƒ…[ƒ^‹@”\(ƒRƒ“ƒgƒ[ƒ‰ƒCƒxƒ“ƒgƒƒO)
#define MBL_SYS_NEX_TS_USER_ERROR_NODE		4512	// ƒgƒ‰ƒuƒ‹ƒVƒ…[ƒ^‹@”\(ƒ†[ƒUˆÙíƒm[ƒhˆê——)

/*** “®ì ***/
#define MBL_ACTION_PAGING				5		// ƒy[ƒWØŠ·
enum MBL_SCREENCHANGE_ACTION{
	MBL_ACTION_PAGE = 0,						// Žw’è‰æ–Ê
	MBL_ACTION_INDIRECT,						// ŠÔÚŽw’è
	MBL_ACTION_PAGE_LIST,						// ƒ|ƒbƒvƒAƒbƒvƒy[ƒW‘I‘ðŒ`Ž®
	MBL_ACTION_PREV,							// ‘€ì‰æ–Ê–ß‚· 
	MBL_ACTION_NEXT,							// ‘€ì‰æ–Êi‚ß‚é 
	MBL_ACTION_NEXT_PAGE,						// ŽŸƒy[ƒW
	MBL_ACTION_PREV_PAGE,						// ‘Oƒy[ƒW
};


/**
 *	structure
 **/

/*** ‰æ–ÊØ‚èŠ·‚¦‹@”\î•ñ\‘¢‘Ì (32byte) ***/
typedef struct _PANEL_MULTIFUNC_SCREENCHANGE{
	WORD			wStructSize;				// –{\‘¢‘ÌƒTƒCƒY
	WORD			wAction;					// “®ì
	ADDRESS_NUM		addrValue;					// Ý’è’l
	ADDRESS_NUM		addrNotifyNo;				// ‰æ–ÊØŠ·Žž‚ÉŽw’èƒAƒhƒŒƒX‚É‰æ–Ê”Ô†‚ð‘‚«ž‚Þ
#ifndef CPU_BIGEND /* IntelŒn (‰ºˆÊ‚©‚ç)*/
	unsigned short	nDirection:1;				// ƒƒjƒ…[•\Ž¦ˆÊ’u
	unsigned short	xxx:15;						// —\–ñ
#else
	unsigned short	xxx:15;						// —\–ñ
	unsigned short	nDirection:1;				// ƒƒjƒ…[•\Ž¦ˆÊ’u
#endif
	PPANEL_MULTIFUNC_POPUP_MENU pPopup;			// ƒ|ƒbƒvƒAƒbƒvƒƒjƒ…[€–Ú–¼‚Ìƒ|ƒCƒ“ƒ^
}PANEL_MULTIFUNC_SCREENCHANGE, *PPANEL_MULTIFUNC_SCREENCHANGE;


/*** ‰æ–ÊØ‚èŠ·‚¦‹@”\î•ñ\‘¢‘Ì(RUN) ***/
typedef struct _PANEL_MULTIFUNC_SCREENCHANGE_RUN{
	WORD			wStructSize;				// –{\‘¢‘ÌƒTƒCƒY
	WORD			wAction;					// “®ì
	ADDRESS_NUM		addrValue;					// Ý’è’l
	ADDRESS_NUM		addrNotifyNo;				// ‰æ–ÊØŠ·Žž‚ÉŽw’èƒAƒhƒŒƒX‚É‰æ–Ê”Ô†‚ð‘‚«ž‚Þ
#ifndef CPU_BIGEND /* IntelŒn (‰ºˆÊ‚©‚ç)*/
	unsigned short	nDirection:1;				// ƒƒjƒ…[•\Ž¦ˆÊ’u
	unsigned short	xxx:15;						// —\–ñ
#else
	unsigned short	xxx:15;						// —\–ñ
	unsigned short	nDirection:1;				// ƒƒjƒ…[•\Ž¦ˆÊ’u
#endif
	PPANEL_MULTIFUNC_POPUP_MENU pPopup;			// ƒ|ƒbƒvƒAƒbƒvƒƒjƒ…[€–Ú–¼‚Ìƒ|ƒCƒ“ƒ^

	// === ˆÈ‰ºRUN—pî•ñ ======================================================

	NUM_NUM_RUN		numrValue;					// Ý’è’l(ƒ‚ƒjƒ^—p)
    NUM_NUM_RUN		numrNotifyNo;				// ‰æ–Ê”Ô†’Ê’mƒAƒhƒŒƒX(ƒ‚ƒjƒ^—p)	
}PANEL_MULTIFUNC_SCREENCHANGE_RUN, *PPANEL_MULTIFUNC_SCREENCHANGE_RUN;


/*** ‰æ–ÊØ‚èŠ·‚¦‹@”\î•ñ\‘¢‘Ì(ENDIAN) ***/
typedef struct _PANEL_MULTIFUNC_SCREENCHANGE_END{
	WORD			wStructSize;				// –{\‘¢‘ÌƒTƒCƒY
	WORD			wAction;					// “®ì
	ADDRESS_NUM		addrValue;					// Ý’è’l
	ADDRESS_NUM		addrNotifyNo;				// ‰æ–ÊØŠ·Žž‚ÉŽw’èƒAƒhƒŒƒX‚É‰æ–Ê”Ô†‚ð‘‚«ž‚Þ
	short			nBitFld1;
	PPANEL_MULTIFUNC_POPUP_MENU pPopup;			// ƒ|ƒbƒvƒAƒbƒvƒƒjƒ…[€–Ú–¼‚Ìƒ|ƒCƒ“ƒ^
}PANEL_MULTIFUNC_SCREENCHANGE_END, *PPANEL_MULTIFUNC_SCREENCHANGE_END;

#pragma pack()
