/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999
 *		All Rights Reserved
 *-----------------------------------------------------*/
#ifndef _MLK_PROFILE_H_
#define _MLK_PROFILE_H_

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/*----------------------------------------------------
 * セクション名称(.INI file)
 *----------------------------------------------------*/
/* #define cHLKPROFILE_SECTIONNAME		"HLK"	*/
#define cMLKPROFILE_SECTIONNAME		"MEMLINK"

/*----------------------------------------------------
 * デフォルト値(.INI file)
 *----------------------------------------------------*/
#define FLOWCTR_NONE	0
#define FLOWCTR_HARD	1
#define FLOWCTR_SOFT	2

#define	cPROFILE_ENTRY_NODEID_DEFAULT	  	"125"				/* NodeID					*/
#define cPROFILE_ENTRY_TIMEOUT_DEFAULT		"3000"				/* TimeOut	: 5000ms	 	*/
#define cPROFILE_ENTRY_RETRYCNT_DEFAULT		"0"					/* Retry count : 0 			*/
#define cPROFILE_ENTRY_COMMPARAM_DEFAULT	"9600,7,2,E"		/* COM setting parameter	*/
#define cPROFILE_ENTRY_RUTNAME_DEFAULT		"RUT"				/* RemoteUART name			*/
#define cPROFILE_ENTRY_FLOWCTR_DEFAULT		"None"				/* Flow Control  :None		*/
#define cPROFILE_ENTRY_RESPONSE_DEFAULT		"No"				/*Response		 :No		*/
#define cPROFILE_ENTRY_SBNOTIFY_DEFAULT		"16384"				/*SBNotify		 :16384		*/
#define cPROFILE_ENTRY_SWNOTIFY_DEFAULT		"16384"				/*SWNotify		 :16384		*/
#define cPROFILE_ENTRY_SHBNOTIFY_DEFAULT	"4096"				/*SHBNotify		 :4096		*/
#define cPROFILE_ENTRY_SHWNOTIFY_DEFAULT	"4096"				/*SHWNotify		 :4096		*/
#define	cPROFILE_ENTRY_NODATA				"NoData"			/* Not exist entry			*/


/*----------------------------------------------------
 * エントリ名称(.INI file)
 *----------------------------------------------------*/
#define cPROFILE_MLK_NODEID				"NodeID"
#define	cPROFILE_RUT_FINSADDR			"RutFINSAddr"
#define	cPROFILE_RUT_NAME				"RutName"
/* #define	cPROFILE_MLK_NETTBLPATH			"NetTblPath"	*/
/* #define	cPROFILE_MLK_DATAPATH			"DataPath"	*/
#define	cPROFILE_MLK_COMPARAM			"ComSet"
#define cPROFILE_MLK_TIMEOUT			"TimeOut"
#define cPROFILE_MLK_RETRYCNT			"RetryCnt"
#define cPROFILE_MLK_FLOWCTR			"FlowControl"
#define cPROFILE_MLK_RESPONSE			"Response"
#define cPROFILE_MLK_SBNOTIFY			"SBNotify"
#define cPROFILE_MLK_SWNOTIFY			"SWNotify"
#define cPROFILE_MLK_SHBNOTIFY			"SHBNotify"
#define cPROFILE_MLK_SHWNOTIFY			"SHWNotify"

/*----------------------------------------------------
 * プロトタイプ宣言
 *----------------------------------------------------*/
#ifdef NB_V1
#define		cFGWPROFILE_MESSAGELOGENTRY	"FgwMsgLog"		//TODO:linux
EXPORT BOOL ReadProfile( pUnitLocalInfo pLocalInfo );
EXPORT int GetMyUnitNumber( pUnitLocalInfo pLocalInfo );
EXPORT int GetMyNodeNumber( pUnitLocalInfo pLocalInfo );
#else
EXPORT BOOL ReadProfile( void );
EXPORT int GetMyUnitNumber( void );
EXPORT int GetMyNodeNumber( void );
#endif

#ifdef __cplusplus
};
#endif /* __cplusplus */

#endif /* _MLK_PROFILE_H_ */
