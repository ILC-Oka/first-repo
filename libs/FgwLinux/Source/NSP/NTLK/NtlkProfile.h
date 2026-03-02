/*--------------------------------------------------------------------*/
/* (c) Copyright OMRON Corporation 1999-2002                          */
/* All Rights Reserved.                                               */
/*--------------------------------------------------------------------*/
#ifndef _NTLK_PROFILE_H_
#define _NTLK_PROFILE_H_

#ifdef __cplusplus
extern "C" {
#endif							/* __cplusplus */

/*----------------------------------------------------
 * セクション名称(.INI file)
 *----------------------------------------------------*/
#define cHLKPROFILE_SECTIONNAME   "NTLK"

/*----------------------------------------------------
 * デフォルト値(.INI file)
 *----------------------------------------------------*/
#define cPROFILE_ENTRY_NODEID_DEFAULT   "127"	/* NodeID         */
#define cPROFILE_ENTRY_TIMEOUT_DEFAULT    "5000"	/* TimeOut      : 5000ms  */
#define cPROFILE_ENTRY_TTIMEOUT_DEFAULT   "5000"	/* DTATimeOut      : 5000ms   */
#define cPROFILE_ENTRY_RETRYCNT_DEFAULT   "0"	/* Retry count  : 0 ($0205) */
#define cPROFILE_ENTRY_RETRYCNT2_DEFAULT  "3"	/* Retry count2 : 3 ($0206) */
#define cPROFILE_ENTRY_PASSPASS_DEFAULT   "32"	/* Pass Passing : 32    */
#define cPROFILE_ENTRY_COMMPARAM_DEFAULT  "19200,8,1,O"	/* COM setting parameter  */
#define cPROFILE_ENTRY_RUTNAME_DEFAULT    "Rut0"	/* RemoteUART name      */
#define cPROFILE_ENTRY_NODATA       "NoData"	/* Not exist entry      */
#define cPROFILE_ENTRY_INITIALRETRY_DEFAULT "100"	/* */

/*----------------------------------------------------
 * エントリ名称(.INI file)
 *----------------------------------------------------*/
#define cPROFILE_SECTION_ROUTETABLE   "RouteTable"
#define cPROFILE_NTLK_NODEID      "NodeID"
#define cPROFILE_NTLK_PROTCOLTBLPATH  "ProtcolTblPath"
#define cPROFILE_NTLK_TIMEOUT     "TimeOut"
#define cPROFILE_NTLK_TTIMEOUT      "DTATimeOut"	/* DTA */
#define cPROFILE_NTLK_RETRYCNT      "RetryCnt"
#define cPROFILE_NTLK_RETRYCNT2     "RetryCnt2"
#define cPROFILE_NTLK_PASSPASS      "PassPass"
#define cPROFILE_NTLK_DATAPATH      "DataPath"
#define cPROFILE_NTLK_COMPARAM      "ComSet"
#define cPROFILE_RUT_FINSADDR     "RutFINSAddr"
#define cPROFILE_RUT_NAME       "RutName"
#define cPROFILE_NTLK_INITIALRETRY    "InitialRetryCnt"

/*----------------------------------------------------
 * プロトタイプ宣言
 *----------------------------------------------------*/
	EXPORT int GetMyUnitNumber(pUnitLocalInfo pLocalInfo);
	EXPORT int GetMyNodeNumber(pUnitLocalInfo pLocalInfo);
	EXPORT BOOL ReadProfile(pUnitLocalInfo pLocalInfo);	/* BOOLはNSではFgwGenericType.hでFGWBOOLに置き換えられています。 */
	EXPORT BOOL GetConvInfo(pUnitLocalInfo pLocalInfo);
#ifdef NB_V1
//ここは NS-V2コードにする
	EXPORT BOOL GetTablePoint(pNodeInfo tNodep);
#else
	EXPORT BOOL GetTablePoint(pUnitLocalInfo pLocalInfo);
#endif

#ifdef __cplusplus
};
#endif							/* __cplusplus */

#endif							/* _NTLK_PROFILE_H_ */
