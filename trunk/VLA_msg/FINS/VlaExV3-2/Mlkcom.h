/********************************************************************
*																	*
*																	*
*	Communication Managerヘッダファイル(MEMLINK依存部)				*
*																	*
*																	*
*												S.Nakata '02.05.16～*
********************************************************************/

/********************************************************************
*																	*
*	グローバル定義													*
*																	*
********************************************************************/
#define SMEM_OM_BW		11				/* $B/$W関係なしで処理 		*/

/****************************************************************************/
/* ネットワーク定義															*/
/****************************************************************************/
#define FGW_SERVICE	11
#define MLK0			"MEMLINK0"
#define MLK1			"MEMLINK1"
#define UNITID_MLK0		"MLK0"
#define UNITID_MLK1		"MLK1"

/* MEMLINKユニットへの通知用アドレス定義 */
#define MLK0_NET_ADDR		111			/*  FGW ﾒﾓﾘﾘﾝｸ のNET番号			*/
#define MLK0_NODE_ADDR		1			/*  FGW ﾒﾓﾘﾘﾝｸ のNODE番号			*/
#define MLK0_UNIT_ADDR		0			/*  FGW ﾒﾓﾘﾘﾝｸ のUNIT番号			*/

#define MLK1_NET_ADDR		112			/*  FGW ﾒﾓﾘﾘﾝｸ のNET番号			*/
#define MLK1_NODE_ADDR		1			/*  FGW ﾒﾓﾘﾘﾝｸ のNODE番号			*/
#define MLK1_UNIT_ADDR		0			/*  FGW ﾒﾓﾘﾘﾝｸ のUNIT番号			*/

#define MLK0_UNIT_NO		43			/*  FGW ﾒﾓﾘﾘﾝｸ のUNIT番号(ﾚｽﾎﾟﾝｽ)	*/
#define MLK1_UNIT_NO		48			/*  FGW ﾒﾓﾘﾘﾝｸ のUNIT番号(ﾚｽﾎﾟﾝｽ)	*/

/****************************************************************************/
/* 各種最大定義																*/
/****************************************************************************/

/****************************************************************************/
/* 各種通信処理定義															*/
/****************************************************************************/
#define MAKEADDR(a, b)      ((WORD)(((WORD)(a)<< 8) | ((WORD)((WORD)(b))) ))


/********************************************************************************
*																				*
*	構造体																		*
*																				*
*********************************************************************************/

/********************************************************************
*																	*
*	関数定義														*
*																	*
********************************************************************/
extern short SendNotReceiveData( short sNetAdd, short sNodeAdd, short  sUnitAdd,PBYTE pbSendBuf, short sSize);
extern short GetMemLinkInfo( void );
extern ULONG WINAPI MemLinkWriteNotice(BYTE ucType,WORD wAddr,BYTE  ucBit,WORD wNum,PSHORT psSend);
extern ULONG WINAPI MemLinkResponse(LPFINSHEAD 	pFinsHead,LPBYTE pComRcvBuf,SHORT nComRcvCnt);
extern short GetMemLinkConnection( void );
