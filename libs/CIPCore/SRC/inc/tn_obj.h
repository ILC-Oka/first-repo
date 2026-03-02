/****************************************************************************
**
** File Name
** ---------
**
** TN_OBJ.H
**
*****************************************************************************
**
** Description
** -----------
**
** This module contains the private interfaces for the Tag name server Object.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)  Copyright OMRON Corporation 1999 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef TN_OBJ_H
#define TN_OBJ_H

/****************************************************************************
**
** Constants
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Bit message bit assignments.
**
**---------------------------------------------------------------------------
*/
#define TN_WATCHDOG_BIT		0x0001

/*---------------------------------------------------------------------------
**
** Watchdog timer and connection open retry timer durations.
**
**---------------------------------------------------------------------------
*/
#define TN_WATCHDOG_TIME	60000L

/*---------------------------------------------------------------------------
**
** tn_StateType
**
**---------------------------------------------------------------------------
*/
typedef enum tn_StateType
{
	TN_INIT,
	TN_CHANGE_EDIT,
	TN_ADD_EDIT,
	TN_RUN
}
tn_StateType;

/*---------------------------------------------------------------------------
**
** CF関連ｴﾗｰｺｰﾄﾞdefine
**
**---------------------------------------------------------------------------
*/
#define R_NORMAL_END  	0x0000   /* 正常                         					*/
#define R_NO_KIND     	0x1101   /* 種別なし                     					*/
#define R_AREA_OVER   	0x1104   /* 空き容量なし	               					*/
#define R_PARA_ERR    	0x110C   /* その他の項目のﾊﾟﾗﾒｰﾀｴﾗｰ      					*/
#define R_RD_NO_FILE  	0x2006   /* 指定されたﾌｧｲﾙ装置にﾌｧｲﾙが存在しない 			*/
#define R_RD_VF_ERR   	0x2007   /* 照合異常                     					*/
#define R_WR_PROTECT  	0x2102   /* 書込みﾌﾟﾛﾃｸﾄされている       					*/
#define R_WRITE_FAIL  	0x2103   /* 登録書込みができなかった     					*/
#define R_ALRDY_EXIST 	0x2107   /* 指定されたﾌｧｲﾙ装置に同一名のﾌｧｲﾙが既に存在する 	*/
#define R_RENEW_FAIL	0x2108   /* ファイルサイズエラー							*/
#define R_SUM_ERR     	0x2502   /* ﾊﾟﾘﾃｨ/ｻﾑﾁｪｯｸｴﾗｰ              					*/
#define R_MON_MODE    	0x2205   /* ﾓﾆﾀﾓｰﾄﾞである                					*/
#define R_RUN_MODE    	0x2206   /* 運転ﾓｰﾄﾞである               					*/
#define R_NO_FILE     	0x2301   /* 指定された局にﾌｧｲﾙ装置がない 					*/
#define R_MEMORY_ERR  	0x250F   /* ﾒﾓﾘ異常                      					*/
#define R_ACS_GETTING 	0x3001   /* ｱｸｾｽ権が獲得されている       					*/

/*---------------------------------------------------------------------------
**
** Internal state of the TN non-volatile support code.
**
**---------------------------------------------------------------------------
*/
typedef enum tn_NVStateType
{
	TN_NV_IDLE,
   	TN_NV_WRITE_OPEN,
   	TN_NV_WRITE_CHECK_ID,
   	TN_NV_WRITE_COUNT,
   	TN_NV_WRITE_COUNT_END,
	TN_NV_WRITE_DATA,
   	TN_NV_WRITE_CLOSE,
   	TN_NV_READ,
   	TN_NV_READ_FIND,
	TN_NV_READ_CHECK_ID,
   	TN_NV_READ_HEADER,
   	TN_NV_READ_DATA
}
tn_NVStateType;

/*---------------------------------------------------------------------------
**
** tn_NVLoadModeType
**
**---------------------------------------------------------------------------
*/
typedef enum tn_NVLoadModeType
{
	TN_NV_LOAD_INIT,
	TN_NV_LOAD_RESTORE,
	TN_NV_LOAD_EDIT_TIMEOUT,
	TN_NV_LOAD_HANDLE_RELEASE
}
tn_NVLoadModeType;

/****************************************************************************
**
** Typedefs
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** tn_NameRecType
**
**---------------------------------------------------------------------------
*/
typedef struct tn_NameRecType
{
   	LQ_DOUBLE_LINK_HEADER( tn_NameRecType );

	UINT8	aName[ TN_SYMBOL_SIZE_MAX_BYTE ];
}
tn_NameRecType;

/*---------------------------------------------------------------------------
**
** tn_upsTrrblType
**
**---------------------------------------------------------------------------
*/
typedef union tn_upsTrrblType
{
   	GS_TrrblType              	*Generic;
   	GS_BitMsgTrrblType      	*BitMsg;
   	CD_PacketTrrblType        	*Packet;
	MR_RegistrationTrrblType	*Register;
	NV_ReqTrrblType				*NvMsg;
	TN_HandleRelTrrblType		*HandleRel;
}
tn_upsTrrblType;

/*---------------------------------------------------------------------------
**
** tn_LeClassAttrType
**
**---------------------------------------------------------------------------
*/
typedef struct tn_LeClassAttrType
{
	UINT16	iLeRevision;
	UINT16	iLeMaxInstance;
	UINT16	iLeNumInstance;
	UINT16	iLeAvailableInstance;
	UINT16	iLeParamId;
}
tn_LeClassAttrType;

/*---------------------------------------------------------------------------
**
** tn_LeInstanceListReqType
**
**---------------------------------------------------------------------------
*/
typedef struct tn_LeInstanceListReqType
{
	UINT16	iLeNumInstance;
/*	UINT16	iLeInstance[]; */
}
tn_LeInstanceListReqType;

/*---------------------------------------------------------------------------
**
** tn_LeInstanceListResType
**
**---------------------------------------------------------------------------
*/
typedef struct tn_LeInstanceListResType
{
	UINT16	iLeInstance;
	UINT8	bGenStatus;
	UINT8	bPad1;
}
tn_LeInstanceListResType;

/*---------------------------------------------------------------------------
**
** tn_LeInsAttrType
**
**---------------------------------------------------------------------------
*/
typedef struct tn_LeInsAttrType
{
	UINT16	iLeClass;
	UINT16	iLeInstance;
	UINT8	bCharacterCode;
	UINT8	bPad1;
	UINT16	iLeNameSize;
}
tn_LeInsAttrType;

/*---------------------------------------------------------------------------
**
** tn_NvSaveParamType
**
**---------------------------------------------------------------------------
*/
typedef struct tn_NvSaveParamType
{
	UINT16	iInstanceNumber;
	UINT16	iTableIndex;
	UINT16	iClass;
	UINT16	iInstance;
	UINT8	bCharacterCode;
	UINT8	bPad1;
	UINT16	iNameSize;
}
tn_NvSaveParamType;

/*---------------------------------------------------------------------------
**
** tn_InstanceType
**
**---------------------------------------------------------------------------
*/
typedef struct tn_InstanceType
{
	tn_NvSaveParamType	sv;
	BOOL8				fActive;
	tn_NameRecType		*psNameRecs;
}
tn_InstanceType;

/*---------------------------------------------------------------------------
**
** tn_HashType
**
**---------------------------------------------------------------------------
*/
typedef struct tn_HashType
{
   	LQ_DOUBLE_LINK_HEADER( tn_HashType );

	tn_InstanceType	*pInstance;
}
tn_HashType;

/*---------------------------------------------------------------------------
**
** tn_ReqSaveType
**
**---------------------------------------------------------------------------
*/
typedef	struct	tn_ReqSaveType
{
	CD_PacketTrrblType	*psTrrbl;
	CB_ComBufType  		*pComBuf;
   	UINT8          		bService;
}
tn_ReqSaveType;

/*---------------------------------------------------------------------------
**
** tn_NvHeaderType
**
**---------------------------------------------------------------------------
*/
typedef struct tn_NvHeaderType
{
	UINT32	lParamId;
	UINT32	lCurrentCount;
	UINT32	lCurrentSizeWord;
}
tn_NvHeaderType;

/*---------------------------------------------------------------------------
**
** tn_AddStatusSaveType
**
**---------------------------------------------------------------------------
*/
typedef struct tn_AddStatusSaveType
{
	UINT16	iParamId;
	UINT16	iNumInstance;
	BOOL8	afAddIns[ TN_MAX_INSTANCES ];
}
tn_AddStatusSaveType;

/*---------------------------------------------------------------------------
**
** TN object internal data structure.
**
**---------------------------------------------------------------------------
*/
typedef struct tn_DataType
{
	tn_StateType		eState;
	tn_NVStateType		eNvState;
	UINT32				lNvCount;
	UINT32				lNvOffset;
	UINT16				iNvCurrentInstance;
	UINT32				lNvReadSizeByte;
	UINT32				lNvTotalReadSizeByte;
	BOOL8				fNvBaseReadComp;
	tn_NVLoadModeType	nNvLoadMode;
	tn_ReqSaveType		xNvReqSave;
	tn_ReqSaveType		xNvReqLoad;
	tn_ReqSaveType		xNvReqAbort;
	UINT16				iMaxInstance;
	UINT16				iNumInstance;
	UINT16				iParamId;
	tn_NameRecType		*psFreeNameRecs;
	tn_HashType			*pFreeHashRecs;
	tn_HashType			*pActiveHashRecs[ TN_HASH_SIZE ];
	GS_TimerType		xWdtTimer;
	GS_MSecType			xWdtValue;
}
tn_DataType;

#ifdef	TN_USE_CF
/*---------------------------------------------------------------------------
**
** 媒体基本情報構造体
**
**---------------------------------------------------------------------------
*/
typedef struct	FNSM0_SP_MEDIA_INFO
{
	UINT8	valid;				/* ﾃｰﾌﾞﾙ有効ﾌﾗｸﾞ    */
	UINT8	fat_num;			/* FATの数          */
	UINT16	root_dir_num;		/* ﾙｰﾄﾃﾞｨﾚｸﾄﾘｴﾝﾄﾘ数 */
	UINT32	boot_sect;			/* ﾌﾞｰﾄ開始ｾｸﾀ      */
	UINT16	sect_fat;			/* Sector/FAT       */
	UINT8	drv_no;				/* ﾄﾞﾗｲﾌﾞ番号       */
	UINT8	fat_type;			/* ﾌｧｲﾙｼｽﾃﾑのﾀｲﾌﾟ   */
	UINT32	all_capa;			/* 全容量           */
	UINT32	empty_capa;			/* 空き容量         */
	UINT16	all_files;			/* ﾙｰﾄﾃﾞｨﾚｸﾄﾘﾌｧｲﾙ数 */
	UINT16	make_date[2];		/* 作成日時         */
	UINT8	vol_label[12];		/* ﾎﾞﾘｭｰﾑﾗﾍﾞﾙ       */
	UINT8	Sector_clustor;		/* ｾｸﾀ/ｸﾗｽﾀ         */
	UINT8	reserved;
}
FNSM0_SP_MEDIA_INFO;
#endif

/****************************************************************************
**
** Private Services Prototype
**
*****************************************************************************
*/
tn_NameRecType	*tn_AllocateNameRecs			( void );
void			tn_DeallocateNameRecs			( tn_InstanceType *pInstance );
BOOL8			tn_CompareNameRecs				( tn_InstanceType *pInstance, UINT8 *pUpperName );
void			tn_GetNameRecs					( tn_InstanceType *pInstance, UINT8 *pName );
void			tn_AllocActiveHash				( UINT16 iTableIndex, tn_InstanceType *pInstance );
void			tn_DeallocActiveHash			( UINT16 iTableIndex, tn_InstanceType *pInstance );
tn_HashType		*tn_MatchInsPtrHash				( UINT16 iTableIndex, tn_InstanceType *pInstance );
UINT16			tn_HashCalc						( UINT16 iSize, UINT8 *pString, UINT8 *pUpperString );
tn_InstanceType	*tn_AllocateInstance			( UINT16 *pInsNum );
void			tn_DeallocateInstance			( tn_InstanceType *pInstance );
tn_InstanceType	*tn_FindActiveInstance			( UINT16 iStartInsNum );
void			tn_InitResource					( BOOL8 fClearParamId );
void			tn_ParamUpdateIndi				( BOOL8 fNvSuccess, UINT16 iParamId );
void			tn_InitComplete					( void );
BOOL8			tn_QueryIoi						( UINT16 iHashValue, UINT16 iSize, UINT8 *pUpperString, UINT16 *piClass, UINT16 *piInstance, UINT16 *piTnInstance );
void			tn_NvParamSet					( tn_NvSaveParamType *psHed );
void			tn_NvParamNameRecAdd			( tn_NvSaveParamType *psHed, tn_NameRecType *psNameRec );
void			tn_NvParamGet					( tn_NvSaveParamType *psHed, tn_InstanceType *pInstance );
tn_NameRecType	*tn_NvParamNameRecGet			( tn_InstanceType *pInstance, tn_NameRecType *psNameRecPrev );
void			tn_ReturnNVTrrbl				( UINT16 iStatus, UINT8 bRequestCode, tn_ReqSaveType *pReqSave );
void			tn_NvLoadComplete				( UINT16 iStatus );
UINT16			tn_LoadFromNV					( NV_ReqTrrblType *pTrrbl );
UINT16			tn_SaveToNV						( NV_ReqTrrblType *pTrrbl );
#ifdef	TN_USE_ACCESS_RIGHT
UINT16			tn_HandleCheck					( UINT16 iHandle );
#endif
UINT16			tn_CreateSet					( tn_InstanceType *pInstance, UINT16 iReqSize, UINT8 *pDat );
UINT16			tn_CreateClassInstance			( CD_PacketTrrblType *psTrrbl );
UINT16			tn_DeleteAllInstance			( CD_PacketTrrblType *psTrrbl );
UINT16			tn_GetAttributeAllClass			( CD_PacketTrrblType *psTrrbl );
UINT16			tn_GetAttributeSingleClass		( CD_PacketTrrblType *psTrrbl );
UINT16			tn_SetIdNumber					( CD_PacketTrrblType *psTrrbl );
UINT16			tn_ProcessSave					( CD_PacketTrrblType *psTrrbl );
UINT16			tn_ProcessNonBlockSave			( CD_PacketTrrblType *psTrrbl );
UINT16			tn_ProcessAbort					( CD_PacketTrrblType *psTrrbl );
UINT16			tn_AddStart						( CD_PacketTrrblType *psTrrbl );
UINT16			tn_AddComplete					( CD_PacketTrrblType *psTrrbl );
UINT16			tn_ProcessRestore				( CD_PacketTrrblType *psTrrbl );
UINT16			tn_ProcessQuery					( CD_PacketTrrblType *psTrrbl, UINT8 bService );
UINT16			tn_ProcessGetInstanceList		( CD_PacketTrrblType *psTrrbl );
UINT16			tn_ProcessCreateList			( CD_PacketTrrblType *psTrrbl );
UINT16			tn_ChangeStart					( CD_PacketTrrblType *psTrrbl );
UINT16			tn_ChangeComplete				( CD_PacketTrrblType *psTrrbl );
UINT16			tn_KickTimer					( CD_PacketTrrblType *psTrrbl );
UINT16			tn_CreateInstance				( CD_PacketTrrblType *psTrrbl, UINT16 iInstance );
UINT16			tn_DeleteInstance				( CD_PacketTrrblType *psTrrbl, UINT16 iInstance );
UINT16			tn_GetAttributeAllInstance		( CD_PacketTrrblType *psTrrbl, UINT16 iInstance );
UINT16			tn_GetAttributeSingleInstance	( CD_PacketTrrblType *psTrrbl, UINT16 iInstance );
void			tn_ProcessRequest				( CD_PacketTrrblType *psTrrbl );
void			tn_ProcessHandleRelease			( TN_HandleRelTrrblType *psTrrbl );
void			tn_EditTimeOut					( void );
#ifdef	TN_USE_CF
UINT32			tn_CfFileSize					( void );
#endif

/****************************************************************************
**
** Public Services Prototype
**
*****************************************************************************
*/
#ifdef	TN_USE_CF
EXTFUNC UINT16		NAT_TNS_DownloadParameter	( FNSM0_SP_MEDIA_INFO *MInfo, MTFILE *fp, UINT32 *DlByte );
EXTFUNC UINT16		NAT_TNS_UploadParameter		( FNSM0_SP_MEDIA_INFO *MInfo, MTFILE *fp, UINT32 *UlByte );
EXTFUNC UINT16		NAT_TNS_CompareParameter	( MTFILE *fp, UINT32 *CmpByte );

EXTFUNC UINT16		NAT_TNS_DownloadFile		( FNSM0_SP_MEDIA_INFO *MInfo, MTFILE *fp, UINT32 *DlByte );
EXTFUNC UINT16		NAT_TNS_UploadFile			( FNSM0_SP_MEDIA_INFO *MInfo, MTFILE *fp, UINT32 *UlByte );
EXTFUNC UINT16		NAT_TNS_CompareFile			( MTFILE *fp, UINT32 *CmpByte );
#endif

#endif

