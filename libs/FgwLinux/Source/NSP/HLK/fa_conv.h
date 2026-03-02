/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999
 *		All Rights Reserved
 *-----------------------------------------------------*/
#ifndef _SYSWAYFA_CONV_H_
#define _SYSWAYFA_CONV_H_

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/*												*/
/*	SYSWAY FA command data frame (structure)	*/
/*												*/
typedef struct	SyswayFA_Command {
	BYTE	stx;			/* STX code						*/
	BYTE	unit[2];		/* GOKINo.						*/
	BYTE	header[2];		/* header						*/
	BYTE	res_wait;		/* response wait time(10ms)		*/
	BYTE	ICF[2];			/* Information Control Field	*/
	BYTE	RSV[2];			/* Reserve						*/
	BYTE	GCT[2];			/* Gateway count				*/
	BYTE	DNA[2];			/* Send Network address			*/
	BYTE	DA1[2];			/* Send Node address			*/
	BYTE	DA2[2];			/* Send Goki address			*/
	BYTE	SNA[2];			/* Source Network address		*/
	BYTE	SA1[2];			/* Source Node address			*/
	BYTE	SA2[2];			/* Source Goki address			*/
	BYTE	SID[2];			/* Service ID					*/
	BYTE	MRC[2];			/* Main request code			*/
	BYTE	SRC[2];			/* Sub request code				*/
} tSyswayFAcom, *pSyswayFAcom;


/*												*/
/*	SYSWAY FA response data frame (structure)	*/
/*												*/
typedef struct	SyswayFA_Response {
	BYTE	stx;			/* STX code						*/
	BYTE	unit[2];		/* GOKINo.						*/
	BYTE	header[2];		/* header						*/
	BYTE	dummy[2];		/* reserved code				*/
	BYTE	ICF[2];			/* Information Control Field	*/
	BYTE	RSV[2];			/* reserve						*/
	BYTE	GCT[2];			/* Gateway count				*/
	BYTE	DNA[2];			/* Send Network address			*/
	BYTE	DA1[2];			/* Send Node address			*/
	BYTE	DA2[2];			/* Send Goki address			*/
	BYTE	SNA[2];			/* Source Network address		*/
	BYTE	SA1[2];			/* Source Node address			*/
	BYTE	SA2[2];			/* Source Goki address			*/
	BYTE	SID[2];			/* ServiceID					*/
	BYTE	MRC[2];			/* Main request code			*/
	BYTE	SRC[2];			/* Sub request code				*/

} tSyswayFAres, *pSyswayFAres;

typedef struct	Cmd0110Cplx {
	int		len;
	BYTE	msg[cFINSMSG_SIZE];
} tCplx, pCplx;

#define	SYSWAY_FA_COMMAND_MAX_LEN	542		/* FINS command length max(SYSWAY_FA)	*/
#define	RECEIVELENMAX				1115	/* FINS command length max(SYSWAY_FA)	*/

/*-------------------------------------------------------------
 * プロトタイプ宣言
 *-------------------------------------------------------------*/
EXPORT DWORD FA_FINStoSerial ( void );
EXPORT DWORD FA_SerialtoFINS ( void );
EXPORT long  FA_CheckResponse ( void );

#ifdef __cplusplus
};
#endif /* __cplusplus */

#endif	/* _SYSWAYFA_CONV_H_ */

