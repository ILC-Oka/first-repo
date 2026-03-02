// ==========================================================================
// @(h) StructMBLOpelog.h 

// @(s)
// 操作ログクリア・保存用ヘッダーファイル
//				 
// 作成     2008.02.14

// 修正履歴
// [NSV720]2008.02.14 新規作成

#pragma pack(2)

/**
 *	prototype
 **/

long		MBLLoadOpelog( void* pHandle, void* pData, FILE* fp );
void		MBLSetAddressOpelog( void* pHandle, void* pData, short nSynchronized, short nType );
MBLRESULT	MBLFuncOpelog( void* pHandle, WORD wType, void* pData, short nSynchronized );
void*		MBLAllocOpelog( void* pHandle );
void		MBLFreeOpelog( void* pHandle, void* pData );


/**
 *	define
 **/

#define SB_OPELOG_CLEAR 37
#define SB_OPELOG_SAVE 38


/*** 動作 ***/

/**
 *	structure
 **/

typedef struct _PANEL_MULTIFUNC_SYSMEM
{
	WORD			wStructSize;
#ifndef CPU_BIGEND /* Intel系 (下位から)*/ 
	unsigned short	nAction:2;
	unsigned short	xxx:14;
#else
	unsigned short	xxx:14;
	unsigned short	nAction:2;
#endif
	WORD			wAction;
}PANEL_MULTIFUNC_SYSMEM, *PPANEL_MULTIFUNC_SYSMEM;

#pragma pack()
