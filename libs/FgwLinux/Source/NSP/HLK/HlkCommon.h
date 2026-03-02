/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999
 *		All Rights Reserved
 *-----------------------------------------------------*/
#ifndef _HLK_COMMON_H_
#define _HLK_COMMON_H_

#include <FgwConfig.h>
#include <finsgw.h>
#include <finspdu.h>

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


/*-------------------------------------------------------------
 * swaycnvt.dat [1record]
 *-------------------------------------------------------------*/
/* FINS Parameter format */
typedef	struct	{
	tFinsPduVarInfo	var;		/*var info*/
	tNumberOfFactor	factor;		/*num elements*/
} tFinsVariable, *pFinsVariable;

/*	Sysway Parameter format		*/
typedef	struct	{
	BYTE			readCmnd[4];	/* SYSWAY READ command		*/
	BYTE			writeCmnd[4];	/* SYSWAY WRITE command		*/
	tChannelOffset	offset;	/* area offset 				*/
	tChannelSize	size;	/* area size				*/
	BYTE			areaName[4];	/* area name */
} tSyswayVariable, *pSyswayVariable;

/*	Convert Data 	*/
typedef	struct	{
	tFinsVariable	FinsVar;
	tSyswayVariable	SyswayVar;
} tFinsSyswayVarConvertRec;

typedef	struct	{
	BYTE			finsTyp;
	short			finsOfs;
	BYTE			finsBit;
	short			finsFct;

	char			hlkRW[4];	/* SYSWAY READ command		*/
	char			hlkWW[4];	/* SYSWAY WRITE command		*/
	short			hlkOfs;		/* area offset 				*/
	short			hlkSiz;		/* area size				*/
	char			hlkArea[4];	/* area name */
} tSwayVarCnvRec, *pSwayVarCnvRec;

extern	tSwayVarCnvRec		tCQ[33];
extern	tSwayVarCnvRec		tCV[22];
extern	tSwayVarCnvRec		tCS[37];
extern	pSwayVarCnvRec		gInfo;
extern	WORD				gInfoRecs;

/*-------------------------------------------------------------
 * swaycnvt.dat [1section(PLC)]
 *-------------------------------------------------------------*/
#define	PLCTYPEMAXLEN		20
#define	CONVERTVARMAX		64
typedef	struct	{
	tBigEndian					numRecs;		/* レコード数 */
	BYTE						plcType[PLCTYPEMAXLEN];	/* PLC型式 */
	tFinsSyswayVarConvertRec	ConverInfo[CONVERTVARMAX];
} tFinsSyswayVarConvertInfo, *pFinsSyswayVarConvertInfo;

/*-------------------------------------------------------------
 * swaycnvt.dat
 *-------------------------------------------------------------*/
typedef	struct	{
	WORD						numTables;		/* section数 */
	tFinsSyswayVarConvertInfo	ConvertTable;
} tFinsSyswayVarConvertTable, *pFinsSyswayVarConvertTable;


#ifdef __cplusplus
};
#endif /* __cplusplus */

#endif	/* _HLK_COMMON_H_ */
