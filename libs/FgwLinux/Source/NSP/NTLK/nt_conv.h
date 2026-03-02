/*--------------------------------------------------------------------*/
/* (c) Copyright OMRON Corporation 1999-2002                          */
/* All Rights Reserved.                                               */
/*--------------------------------------------------------------------*/

/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999
 *    All Rights Reserved
 *-----------------------------------------------------*/
#ifndef _NTC_CONV_H_
#define _NTC_CONV_H_

#ifdef __cplusplus
extern "C" {
#endif							/* __cplusplus */

/* Make error code macro  */
#define MAKEERRCODE(X,Y)    ((X) << 8 | (Y))

/*-------------------------------------------------------------
 * command code
 *-------------------------------------------------------------*/

/* command length */
#define CMDLEN0101      8		/* fixed    */
#define CMDLEN0102      8		/* MIN      */
#define CMDLEN0110      2		/* fixed    */
#define CMDLEN0111      2		/* MIN      */
#define CMDLEN0501      2		/* fixed    */
#define CMDLEN2301      4		/* MIN      */
#define CMDLEN3225      10		/* fixed    */

/* FINS VariableType    */
#define FINS_VARTYPE_BIT  0x00
#define FINS_VARTYPE_BYTE 0x40
#define FINS_VARTYPE_CH   0x80
#define	FINS_VARTYPE_CH_UPPER_EM	0x40
/*#define FINS_VARTYPE_LONG 0xC0	*/
#define	FINS_VARTYPE_BIT_UPPER_EM	0xC0

#pragma pack(1)
/************************************************************/
/* NTLink(C,CV Sereise) Command Type            */
/************************************************************/
/* ******** C0 ******** */
	typedef struct {
		BYTE Head;				/* Command Header */
		BYTE Lengs;				/* Command Lengs. */
		BYTE Data[256];			/* Write Data & Sum */
	} tNTLinkFrameC0, *pNTLinkFrameC0;

/* ******** C1 ******** */
	typedef struct {
		BYTE Head;				/* Command Header */
		BYTE Lengs;				/* Command Lengs. */
		BYTE Sum[2];			/* Sum        */
	} tNTLinkFrameC1, *pNTLinkFrameC1;

	typedef struct {
		BYTE Head;				/* Command Header */
		BYTE Lengs;				/* Command Lengs. */
		BYTE Data[254];			/* Read Data & Sum  */
	} tNTLinkResFrameC1, *pNTLinkResFrameC1;

/* ******** C2 ******** */
	typedef struct {
		BYTE Head;				/* Command Header */
		BYTE Lengs;				/* Command Lengs. */
		BYTE Sum[2];			/* Sum        */
	} tNTLinkFrameC2, *pNTLinkFrameC2;

	typedef struct {
		BYTE Head;				/* Command Header */
		BYTE Lengs;				/* Command Lengs. */
		BYTE Code;				/* Machine Code   */
		BYTE Info;				/* Infomation   */
		BYTE Sum[2];			/* Sum        */
	} tNTLinkResFrameC2, *pNTLinkResFrameC2;

/* ******** C3 ******** */
	typedef struct {
		BYTE Head;				/* Command Header */
		BYTE Lengs;				/* Command Lengs. */
		BYTE IomAddr[2];		/* IOM Address    */
		BYTE ReadNum;			/* Read Data Num  */
		BYTE Sum[2];			/* Sum Value    */
	} tNTLinkFrameC3, *pNTLinkFrameC3;

	typedef struct {
		BYTE Head;				/* Command Header */
		BYTE Lengs;				/* Command Lengs. */
		BYTE Data[254];			/* Read Data & Sum  */
	} tNTLinkResFrameC3, *pNTLinkResFrameC3;

/* ******** C4 ******** */
	typedef struct {
		BYTE IomAddr[2];		/* IOM Address    */
		BYTE SetReset;			/*          */
		BYTE Bit;				/* Bit Position   */
	} tNTLSetReset, *pNTLSetReset;

	typedef struct {
		BYTE Head;				/* Command Header */
		BYTE Lengs;				/* Command Lengs. */
		tNTLSetReset SRInfo[63];	/* SetResetInfomation */
	} tNTLinkFrameC4, *pNTLinkFrameC4;

/* ******** C5 ******** */
	typedef struct {
		BYTE Head;				/* Command Header */
		BYTE Lengs;				/* Command Lengs. */
		BYTE IomAddr[2];		/* IOM Address    */
		BYTE Data[254];			/* Write Data & Sum */
	} tNTLinkFrameC5, *pNTLinkFrameC5;

/* ******** CX ******** */
	typedef struct {
		BYTE Head;				/* Command Header */
		BYTE Lengs;				/* Command Lengs. */
		BYTE Data[256];			/* Data       */
	} tNTLinkFrameCX, *pNTLinkFrameCX;

	typedef struct {
		BYTE Head;				/* Command Header */
		BYTE Lengs;				/* Command Lengs. */
	} tNTLinkResFrameCX, *pNTLinkResFrameCX;

/************************************************************/
/* NTLink(CS1 Sereise) Command Type             */
/************************************************************/
/* ******** C0 ******** */
	typedef struct {
		BYTE Head;				/* Command Header */
		tChannelSize Lengs;		/* Command Lengs. */
		BYTE Data[1024];		/* Write Data & Sum */
	} tNTLinkCS1FrameC0, *pNTLinkCS1FrameC0;

/* ******** C1 ******** */
	typedef struct {
		BYTE Head;				/* Command Header */
		tChannelSize Lengs;		/* Command Lengs. */
		BYTE Sum[2];			/* Sum        */
	} tNTLinkCS1FrameC1, *pNTLinkCS1FrameC1;

	typedef struct {
		BYTE Head;				/* Command Header */
		tChannelSize Lengs;		/* Command Lengs. */
		BYTE Data[1024];		/* Read Data & Sum  */
	} tNTLinkCS1ResFrameC1, *pNTLinkCS1ResFrameC1;

#ifdef NB_V1
/* ******** C2 ******** */
	typedef struct {
		BYTE Head;				/* Command Header */
		BYTE Lengs;				/* Command Lengs. */
		BYTE Zero;				/* Command Lengs. */
		BYTE Sum[2];			/* Sum        */
	} tNTLinkCS1FrameC2, *pNTLinkCS1FrameC2;

	typedef struct {
		BYTE Head;				/* Command Header */
		tChannelSize Lengs;				/* Command Lengs. */
		BYTE Code;				/* Machine Code   */
		BYTE Info;				/* Infomation   */
		BYTE Sum[2];			/* Sum        */
	} tNTLinkCS1ResFrameC2, *pNTLinkCS1ResFrameC2;
#endif

/* ******** C3 ******** */
	typedef struct {
		BYTE Head;				/* Command Header */
		tChannelSize Lengs;		/* Command Lengs. */
		BYTE IomAddr[3];		/* IOM Address    */
		BYTE ReadNum;			/* Read Data Num  */
		BYTE Sum[2];			/* Sum Value    */
	} tNTLinkCS1FrameC3, *pNTLinkCS1FrameC3;

	typedef struct {
		BYTE Head;				/* Command Header */
		tChannelSize Lengs;		/* Command Lengs. */
		BYTE Data[1024];		/* Read Data & Sum  */
	} tNTLinkCS1ResFrameC3, *pNTLinkCS1ResFrameC3;

/* ******** C4 ******** */
	typedef struct {
		BYTE IomAddr[3];		/* IOM Address    */
		BYTE SetReset;			/*          */
		BYTE Bit;				/* Bit Position   */
	} tNTLCS1SetReset, *pNTLCS1SetReset;

	typedef struct {
		BYTE Head;				/* Command Header */
		tChannelSize Lengs;		/* Command Lengs. */
		tNTLCS1SetReset SRInfo[63];	/* SetResetInfomation */
	} tNTLinkCS1FrameC4, *pNTLinkCS1FrameC4;

/* ******** C5 ******** */
	typedef struct {
		BYTE Head;				/* Command Header */
		tChannelSize Lengs;		/* Command Lengs. */
		BYTE IomAddr[3];		/* IOM Address    */
		BYTE Data[1021];		/* Write Data & Sum */
	} tNTLinkCS1FrameC5, *pNTLinkCS1FrameC5;

/* ******** CE ******** */
	typedef struct {
		BYTE Head;				/* Command Header */
		tChannelSize Lengs;		/* Command Lengs. */
		FINSPCI FinsPci;		/* Fins header    */
		BYTE Data[1024];		/* Data       */
	} tNTLinkCS1FrameCE, *pNTLinkCS1FrameCE;

	typedef struct {
		BYTE Head;				/* Command Header */
		tChannelSize Lengs;		/* Command Lengs. */
		FINSPCI FinsPci;		/* Fins header    */
		BYTE Data[1024];		/* Data       */
	} tNTLinkCS1ResFrameCE, *pNTLinkCS1ResFrameCE;

/* ******** CX ******** */
	typedef struct {
		BYTE Head;				/* Command Header */
		tChannelSize Lengs;		/* Command Lengs. */
		BYTE Data[1024];		/* Data       */
	} tNTLinkCS1FrameCX, *pNTLinkCS1FrameCX;

	typedef struct {
		BYTE Head;				/* Command Header */
		tChannelSize Lengs;		/* Command Lengs. */
		BYTE Data[1024];		/* Data       */
	} tNTLinkCS1ResFrameCX, *pNTLinkCS1ResFrameCX;

/************************************************************/
/* Fins Command Type                    */
/************************************************************/
/* ******** 0110 ********/
	typedef struct {
		BYTE MRC;				/* MRC        */
		BYTE SRC;				/* SRC        */
	} tFinsComFrame0110, *pFinsComFrame0110;

	typedef struct {
		BYTE MRC;				/* MRC        */
		BYTE SRC;				/* SRC        */
		BYTE MRES;				/* MainResponseCode */
		BYTE SRES;				/* SubResponseCode  */
		BYTE Ch_Value[3 * 127];	/* Chnnel Data    */
	} tFinsResFrame0110, *pFinsResFrame0110;

/* ******** 0111 ********/
	typedef struct {
		BYTE MRC;				/* MRC        */
		BYTE SRC;				/* SRC        */
		tFinsVariable FinsVar[127];	/* FinsVariable   */
	} tFinsComFrame0111, *pFinsComFrame0111;

/* ******** 0501 ********/
	typedef struct {
		BYTE MRC;				/* MRC        */
		BYTE SRC;				/* SRC        */
	} tFinsComFrame0501, *pFinsComFrame0501;

	typedef struct {
		BYTE MRC;				/* MRC        */
		BYTE SRC;				/* SRC        */
		BYTE MRES;				/* MainResponseCode */
		BYTE SRES;				/* SubResponseCode  */
		BYTE M_Info[40];		/* Machine Infomation */
	} tFinsResFrame0501, *pFinsResFrame0501;

/* ******** 2301 ********/
	typedef struct {
		tChannelValue setResetValue;
		tFinsVariable finsVar;
	} tBitSetResetInfo, *pBitSetResetInfo;

	typedef struct {
		BYTE MRC;				/* MRC        */
		BYTE SRC;				/* SRC        */
		tChannelSize Size;		/* Size       */
		/* SetResetInfomation */
		tBitSetResetInfo SetResetInfo[63];
	} tFinsComFrame2301, *pFinsComFrame2301;

/* ******** XXXX ********/
	typedef struct {
		BYTE MRC;				/* MRC        */
		BYTE SRC;				/* SRC        */
	} tFinsComFrameXXXX, *pFinsComFrameXXXX;

	typedef struct {
		BYTE MRC;				/* MRC        */
		BYTE SRC;				/* SRC        */
		BYTE MRES;				/* MainResponseCode */
		BYTE SRES;				/* SubResponseCode  */
	} tFinsResFrameXXXX, *pFinsResFrameXXXX;
#pragma pack()


/*-------------------------------------------------------------
 * プロトタイプ宣言
 *-------------------------------------------------------------*/
/*- C Series(ntc_conv.c) -*/
	EXPORT DWORD NTC_FINStoSerial(pConvertBuffer pCommand);

/*
** NTxx_FINStoSerialxxxx()の引き数
**
**  pFinsMsg  pComFins    **  Fins  command Massege
**  pHlkMsg   pSendMsg    **  NTLink  Send  Massage
**  pNodeInfo nodep     **  current Node information structure pointer
*/

	EXPORT DWORD NTC_FINStoSerial0101(pFinsMsg pComFins, pHlkMsg pSendMsg,
									  pNodeInfo nodep);
	EXPORT DWORD NTC_FINStoSerial0102(pFinsMsg pComFins, pHlkMsg pSendMsg,
									  pNodeInfo nodep);
	EXPORT DWORD NTC_FINStoSerial0104(pFinsMsg pComFins, pHlkMsg pSendMsg,
									  pNodeInfo nodep);
	EXPORT DWORD NTC_FINStoSerial0110(pFinsMsg pComFins, pHlkMsg pSendMsg);
	EXPORT DWORD NTC_FINStoSerial0111(pFinsMsg pComFins, pHlkMsg pSendMsg,
									  pNodeInfo nodep);
	EXPORT DWORD NTC_FINStoSerial0501(pFinsMsg pComFins, pHlkMsg pSendMsg);
	EXPORT DWORD NTC_FINStoSerial2301(pFinsMsg pComFins, pHlkMsg pSendMsg,
									  pNodeInfo nodep);
	EXPORT DWORD NTC_FINStoSerial3225(pFinsMsg pComFins, pHlkMsg pSendMsg);
	EXPORT DWORD NTC_FINStoSerialOther(pFinsMsg pComFins,
									   pHlkMsg pSendMsg);

	EXPORT DWORD NTC_SerialtoFINS(pConvertBuffer pCommand);

/*
** NTxx_SerialtoFINSxxxx()の引き数
**
**  pFinsMsg  pComFins,   **  Fins  command Massege
**  pFinsMsg  pResFins,   **  Fins  Response Massage
**  pHlkMsg   pRecvMsg    **  NTLink  Receive Massage
*/

	EXPORT DWORD NTC_SerialtoFINS0101(pFinsMsg pResFins, pHlkMsg pRecvMsg);
	EXPORT DWORD NTC_SerialtoFINS0104(pFinsMsg pComFins, pFinsMsg pResFins,
									  pHlkMsg pRecvMsg);
	EXPORT DWORD NTC_SerialtoFINS0110(pFinsMsg pResFins, pHlkMsg pRecvMsg);
	EXPORT DWORD NTC_SerialtoFINS0111(pFinsMsg pResFins, pHlkMsg pRecvMsg);
	EXPORT DWORD NTC_SerialtoFINS0501(pFinsMsg pResFins, pHlkMsg pRecvMsg);
	EXPORT DWORD NTC_SerialtoFINSXXXX(pFinsMsg pComFins, pFinsMsg pResFins,
									  pHlkMsg pRecvMsg);
	EXPORT DWORD NTC_SerialtoFINS3225(pFinsMsg pResFins, pHlkMsg pRecvMsg);
	EXPORT DWORD NTC_SerialtoFINSOther(pFinsMsg pComFins,
									   pFinsMsg pResFins,
									   pHlkMsg pRecvMsg);

/*- CV Series(ntcv_conv.c) -*/
	EXPORT DWORD NTCV_FINStoSerial(pConvertBuffer pCommand);
	EXPORT DWORD NTCV_SerialtoFINS(pConvertBuffer pCommand);

/*- CS1 Series(ntc_conv.c) -*/
	EXPORT DWORD NTCS1_FINStoSerial(pConvertBuffer pCommand);
	EXPORT DWORD NTCS1_TFINStoSerial(pFinsMsg, pFinsMsg);	/* DTA */
	EXPORT DWORD NTCS1_FINStoSerial0101(pFinsMsg pComFins,
										pHlkMsg pSendMsg, pNodeInfo nodep);
	EXPORT DWORD NTCS1_FINStoSerial0102(pFinsMsg pComFins,
										pHlkMsg pSendMsg, pNodeInfo nodep);
	EXPORT DWORD NTCS1_FINStoSerial0104(pFinsMsg pComFins,
										pHlkMsg pSendMsg, pNodeInfo nodep);
	EXPORT DWORD NTCS1_FINStoSerial0110(pFinsMsg pComFins,
										pHlkMsg pSendMsg);
	EXPORT DWORD NTCS1_FINStoSerial0111(pFinsMsg pComFins,
										pHlkMsg pSendMsg, pNodeInfo nodep);
	EXPORT DWORD NTCS1_FINStoSerial2301(pFinsMsg pComFins,
										pHlkMsg pSendMsg, pNodeInfo nodep);
	EXPORT DWORD NTCS1_FINStoSerial3225(pFinsMsg pComFins,
										pHlkMsg pSendMsg);
#ifdef NB_V1
	EXPORT DWORD NTCS1_FINStoSerial0501(pFinsMsg pComFins, pHlkMsg pSendMsg);
#endif
	EXPORT DWORD NTCS1_FINStoSerialOther(pFinsMsg pComFins,
										 pHlkMsg pSendMsg);

	EXPORT DWORD NTCS1_SerialtoFINS(pConvertBuffer pCommand);
	EXPORT DWORD NTCS1_TSerialtoFINS(pHlkMsg, pFinsMsg);	/* DTA */
	/*<V6.70>画面切替高速化対応 2006.09.08  */
	EXPORT DWORD NTCS1_SerialtoFINS0101(pFinsMsg pComFins,
										pFinsMsg pResFins,
										pHlkMsg pRecvMsg);
	EXPORT DWORD NTCS1_SerialtoFINS0104(pFinsMsg pComFins,
										pFinsMsg pResFins,
										pHlkMsg pRecvMsg);
	EXPORT DWORD NTCS1_SerialtoFINS0110(pFinsMsg pResFins,
										pHlkMsg pRecvMsg);
	EXPORT DWORD NTCS1_SerialtoFINS0111(pFinsMsg pResFins,
										pHlkMsg pRecvMsg);
	EXPORT DWORD NTCS1_SerialtoFINSXXXX(pFinsMsg pComFins,
										pFinsMsg pResFins,
										pHlkMsg pRecvMsg);
	EXPORT DWORD NTCS1_SerialtoFINS3225(pFinsMsg pResFins,
										pHlkMsg pRecvMsg);
#ifdef NB_V1
	EXPORT DWORD NTCS1_SerialtoFINS0501(pFinsMsg pResFins, pHlkMsg pRecvMsg);
#endif
	EXPORT DWORD NTCS1_SerialtoFINSOther(pFinsMsg pComFins,
										 pFinsMsg pResFins,
										 pHlkMsg pRecvMsg);


#ifdef __cplusplus
};
#endif							/* __cplusplus */

#endif							/* _NTC_CONV_H_ */

/************************************************************/
