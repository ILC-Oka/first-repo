/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999
 *		All Rights Reserved
 *-----------------------------------------------------*/
#ifndef _MULTI_PROFILE_H_
#define _MULTI_PROFILE_H_

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/*----------------------------------------------------
 * セクション名称(.INI file)
 *----------------------------------------------------*/
#define cMULTIPROFILE_SECTIONNAME		"MVEN"

/* 2006.01.07 nomura 追加 start */
/*----------------------------------------------------
 * CPU TYPE(ユニット識別子)
 *----------------------------------------------------*/
#define	cPROFILE_UNIT_SIEMENS			"SI"					/* Siemens					 */
#define cPROFILE_UNIT_MIA				"MIA"					/* 三菱Aシリーズ		 	 */
#define cPROFILE_UNIT_MIFX				"MIFX"					/* 三菱Fxシリーズ		 	 */
#define cPROFILE_UNIT_MIFX3				"MIFX3"					/* 三菱Fx3シリーズ		 	 */
#define cPROFILE_UNIT_HITACHI			"HID"					/* 日立EH-150シリーズ		 */
#define cPROFILE_UNIT_MEMOBUS			"GEN_MEMOBUS"			/* memobus					 */
#define cPROFILE_UNIT_XTRA				"GEN_CWAYF_XD"			/* XtraDrive				 */
#define cPROFILE_UNIT_DF1				"GEN_DF1"				/* DF1protocol				 */
#define cPROFILE_UNIT_DF1_SLC			"GEN_DF1_SLC"			/* SLC-500,MicroLogix		 */
#define cPROFILE_UNIT_DF1_PLC5			"GEN_DF1_PLC5"			/* PLC-5					 */
#define cPROFILE_UNIT_DF1_CLOGIX		"GEN_DF1_CTRL_COMPACT"	/* ControlLogix,CompactLogix */
#define cPROFILE_UNIT_MIQ				"GEN_MIQ_QNA"			/* 三菱Qシリーズ			 */
#define cPROFILE_UNIT_YOKOGAWA			"GEN_YOKOGAWA_CLINK"	/* 横河パソコンリンク		 */
/* 拡張する場合はココに追加して下さい */
/* 2006.01.07 nomura 追加 end */

/*----------------------------------------------------
 * デフォルト値(.INI file)
 *----------------------------------------------------*/
#define	cPROFILE_ENTRY_NODEID_DEFAULT	  	"127"				/* NodeID					*/
#define cPROFILE_ENTRY_TIMEOUT_DEFAULT		"5000"				/* TimeOut  : 5000ms	 	*/
#define cPROFILE_ENTRY_RETRYCNT_DEFAULT		"0"					/* Retry count : 0 			*/
#define cPROFILE_ENTRY_COMMPARAM_DEFAULT	"19200,8,2,E"		/* COM setting parameter	*/
#define cPROFILE_ENTRY_RUTNAME_DEFAULT		"RUT0"				/* RemoteUART name			*/
#define	cPROFILE_ENTRY_NODATA				"NoData"			/* Not exist entry			*/
#define	cPROFILE_ENTRY_INITIALRETRY_DEFAULT	"100"				/* */
#define	cPROFILE_ENTRY_SLAVEADDR_DEFAULT	"0"					/* Slave Address			*/
/* 2006.01.07 nomura 追加 start */
#define	cPROFILE_ENTRY_CPUTYPE_DEFAULT		cPROFILE_UNIT_SIEMENS
/* 2006.01.07 nomura 追加 end */

/*----------------------------------------------------
 * エントリ名称(.INI file)
 *----------------------------------------------------*/
#define cPROFILE_MULTI_NODEID				"NodeID"
//#define	cPROFILE_RUT_FINSADDR				"RutFINSAddr"
//#define	cPROFILE_RUT_NAME					"RutName"
//#define	cPROFILE_RUT_UNITNAME				"RUT%d"
#define	cPROFILE_MULTI_NETTBLPATH			"NetTblPath"
#define	cPROFILE_MULTI_DATAPATH				"DataPath"
#define	cPROFILE_MULTI_COMPARAM				"ComSet"
#define cPROFILE_MULTI_TIMEOUT				"TimeOut"
#define cPROFILE_MULTI_RETRYCNT				"RetryCnt"
#define	cPROFILE_MULTI_INITIALRETRY			"InitialRetryCnt"
#define	cPROFILE_MULTI_SLAVEADDR			"SlaveAddr"
#define	cPROFILE_MULTI_CPUTYPE				"CpuType"

/*----------------------------------------------------
 * システムファイル
 *----------------------------------------------------*/
#define	cPROFILE_SYSTEMFILE_PATH			"/r0/etc/System.ini"
#define	cPROFILE_SYSTEMFILE_COM				"Com"
#define	cPROFILE_TIMEOUT_MCR(time)			(((time)*1000)-100)

/*----------------------------------------------------
 * RUT Address
 *----------------------------------------------------*/
//#define	cPROFILE_RUT_ADDR				"0.0.%d"

/*----------------------------------------------------
 * プロトタイプ宣言
 *----------------------------------------------------*/
EXPORT	BOOL	Multi_ReadProfile( void );
EXPORT	int		Multi_GetMyUnitNumber( void );
EXPORT	int		Multi_GetMyNodeNumber( void );
EXPORT	int		Multi_GetMyUnitKind( void );

#ifdef __cplusplus
};
#endif /* __cplusplus */

#endif /* _MULTI_PROFILE_H_ */

