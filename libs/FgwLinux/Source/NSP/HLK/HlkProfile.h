/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999
 *		All Rights Reserved
 *-----------------------------------------------------*/
#ifndef _HLK_PROFILE_H_
#define _HLK_PROFILE_H_

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/*----------------------------------------------------
 * セクション名称(.INI file)
 *----------------------------------------------------*/
#define cHLKPROFILE_SECTIONNAME		"HLK"

/*----------------------------------------------------
 * デフォルト値(.INI file)
 *----------------------------------------------------*/
#define	cPROFILE_ENTRY_NODEID_DEFAULT	  	"127"				/* NodeID					*/
#define cPROFILE_ENTRY_TIMEOUT_DEFAULT		"5000"				/* TimeOut  : 5000ms	 	*/
#define cPROFILE_ENTRY_RETRYCNT_DEFAULT		"0"					/* Retry count : 0 			*/
#define cPROFILE_ENTRY_COMMPARAM_DEFAULT	"9600,7,2,E"		/* COM setting parameter	*/
#define cPROFILE_ENTRY_RUTNAME_DEFAULT		"RUT0"				/* RemoteUART name			*/
#define	cPROFILE_ENTRY_NODATA				"NoData"			/* Not exist entry			*/
#define	cPROFILE_ENTRY_INITIALRETRY_DEFAULT	"100"				/* */

/*----------------------------------------------------
 * エントリ名称(.INI file)
 *----------------------------------------------------*/
#define cPROFILE_HLK_NODEID				"NodeID"
#define	cPROFILE_RUT_FINSADDR			"RutFINSAddr"
#define	cPROFILE_RUT_NAME				"RutName"
#define	cPROFILE_HLK_NETTBLPATH			"NetTblPath"
#define	cPROFILE_HLK_DATAPATH			"DataPath"
#define	cPROFILE_HLK_COMPARAM			"ComSet"
#define cPROFILE_HLK_TIMEOUT			"TimeOut"
#define cPROFILE_HLK_RETRYCNT			"RetryCnt"
#define	cPROFILE_HLK_INITIALRETRY		"InitialRetryCnt"

/*----------------------------------------------------
 * プロトタイプ宣言
 *----------------------------------------------------*/
EXPORT BOOL ReadProfile( void );
EXPORT int GetMyUnitNumber( void );
EXPORT int GetMyNodeNumber( void );

#ifdef __cplusplus
};
#endif /* __cplusplus */

#endif /* _HLK_PROFILE_H_ */
