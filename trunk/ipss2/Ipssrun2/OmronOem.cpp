// ============================================================================
// @(h) OmronOem.cpp
/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート
*/

#include "IPSSCommonInclude.h"
#include "Omron_OEM.h"
#include "EndChg.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


void cpy_IPA_ADDR( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	IPA_ADDR *pOS9 = (IPA_ADDR *)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->nAddr1, (void *)&pOrg[0], 8 );
} /* IPA_ADDR ( Size = 8 ) */


void cpy_ADDR_STRUCT( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	ADDR_STRUCT *pOS9 = (ADDR_STRUCT *)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->nNodeNo, (void *)&pOrg[0], 2 );
	cpy_IPA_ADDR( &pOS9->ipaAddr, (void *)&pOrg[2] );
} /* ADDR_STRUCT ( Size = 10 ) */


void cpy_TABLE_STRUCT( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	TABLE_STRUCT *pOS9 = (TABLE_STRUCT *)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->nNum, (void *)&pOrg[0], 2 );
	for( short i=0 ; i<254 ; i++ ){
		cpy_ADDR_STRUCT( &pOS9->addrTable[i], (void *)&pOrg[2+(i*10)] );
	}
} /* TABLE_STRUCT ( Size = 2542 ) */

extern void cpy_PANEL_MACRO( void *pTo, void *pFrom );
void cpy_PROJECT_TRIGER_INFO( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);
	PROJECT_TRIGER_INFO *pOS9 = (PROJECT_TRIGER_INFO *)pTo;
	char *pOrg = (char *)pFrom;
	int i,j;
	memcpy( (void *)pOS9, (void *)&pOrg[0], 2 );
	for(i=0 ; i<10 ; i++ ){
		cpy_ADDRESS_NUM( &pOS9->addrTrigger[i], (void *)&pOrg[2+(i*12)] );
	}	// size=120(12*10)
	memcpy( (void *)pOS9->nDataType, (void *)&pOrg[122], (2*5) );
	for(i=0 ; i<5 ; i++ ){
		cpy_ADDRESS_NUM( &pOS9->addrCompValue[i], (void *)&pOrg[132+(i*12)] );
	}	// size=60(12*5)
	for(i=0;i<5;i++){
		for(j=0;j<2;j++ ){
			cpy_PANEL_MACRO( &pOS9->dataTrigger[i][j], (void *)&pOrg[192+(i*16)+(j*8)] );
		}
	}	// size=80(16*5)
	for(i=0;i<5;i++){
		for(short j=0;j<2;j++ ){
			cpy_PANEL_MACRO( &pOS9->dataValueChange[i][j], (void *)&pOrg[272+(i*16)+(j*8)] );
		}
	}	// size=80(16*5)
	for(i=0;i<5;i++){
		for(short j=0;j<2;j++ ){
			cpy_PANEL_MACRO( &pOS9->dataValueSame[i][j], (void *)&pOrg[352+(i*16)+(j*8)] );
		}
	}	// size=80(16*5)
	for(i=0;i<5;i++){
		for(short j=0;j<2;j++ ){
			cpy_PANEL_MACRO( &pOS9->dataValueUp[i][j], (void *)&pOrg[432+(i*16)+(j*8)] );
		}
	}	// size=80(16*5)
	for(i=0;i<5;i++){
		for(short j=0;j<2;j++ ){
			cpy_PANEL_MACRO( &pOS9->dataValueDown[i][j], (void *)&pOrg[512+(i*16)+(j*8)] );
		}
	}	// size=80(16*5)
} /* PROJECT_TRIGER_INFO ( Size = 592 ) */

/* PROJECT_FILE構造体の19226Byte目(0x4B1A)～ */
void cpy_OMRON_OEM( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	OMRON_OEM *pOS9 = (OMRON_OEM *)pTo;
	char *pOrg = (char *)pFrom;
	char *pwk;
	memcpy( (void *)&pOS9->nSysWaitTime, (void *)&pOrg[0], 136 );
	cpy_ADDRESS_NUM( &pOS9->addrCB, (void *)&pOrg[136] );
	cpy_ADDRESS_NUM( &pOS9->addrCW, (void *)&pOrg[148] );
	cpy_ADDRESS_NUM( &pOS9->addrSB, (void *)&pOrg[160] );
	cpy_ADDRESS_NUM( &pOS9->addrSW, (void *)&pOrg[172] );
	pwk = (char *)&pOS9->nMaxFileNum;
	pwk -= 2;
	memcpy( (void *)pwk, (void *)&pOrg[184], 40 );	/* BitField */
	cpy_IPA_ADDR( &pOS9->ipaIPAddr, (void *)&pOrg[224] );
	cpy_IPA_ADDR( &pOS9->ipaSubAddr, (void *)&pOrg[232] );
	cpy_IPA_ADDR( &pOS9->ipaGatewayAddr, (void *)&pOrg[240] );
	cpy_IPA_ADDR( &pOS9->ipaProxyAddr, (void *)&pOrg[248] );
	cpy_TABLE_STRUCT( &pOS9->tabChangeTable, (void *)&pOrg[256] );
#if 1
	memcpy( (void *)&pOS9->nTabSize, (void *)&pOrg[2798], 270 );
#else
	/***** 以下のコードは通らなくても絶対に削除禁止！ **********************/
	memcpy( (void *)&pOS9->nTabSize, (void *)&pOrg[2798], 2 );
	memcpy( (void *)&pOS9->nRetryCount, (void *)&pOrg[2800], 2 );
	memcpy( (void *)&pOS9->bAutoReset, (void *)&pOrg[2802], 2 );
	memcpy( (void *)&pOS9->nBitFld6, (void *)&pOrg[2804], 2 );	/* BitField */
	memcpy( (void *)&pOS9->nNSDVer, (void *)&pOrg[2806], 2 ); /* prj => 0x5610 */
	memcpy( (void *)&pOS9->nNSDLang, (void *)&pOrg[2808], 2 );
	memcpy( (void *)&pOS9->nNStype, (void *)&pOrg[2810], 2 );
	memcpy( (void *)&pOS9->szNStype[0], (void *)&pOrg[2812], 34 );
	memcpy( (void *)&pOS9->iOnOffInterval, (void *)&pOrg[2846], 2 );
	memcpy( (void *)&pOS9->nStartDataLink, (void *)&pOrg[2848], 2 );
	memcpy( (void *)&pOS9->nVideoInput, (void *)&pOrg[2850], 2 );
	memcpy( (void *)&pOS9->stRoute[0], (void *)&pOrg[2852], 120 );
	memcpy( (void *)&pOS9->nLang, (void *)&pOrg[2972], 2 );
	/* 間に4Byte */
	memcpy( (void *)&pOS9->nMLCommBit, (void *)&pOrg[2978], 2 );
	memcpy( (void *)&pOS9->nMLCommWord, (void *)&pOrg[2980], 2 );
	memcpy( (void *)&pOS9->nLangStart, (void *)&pOrg[2982], 2 );
	memcpy( (void *)&pOS9->nSystemVideCap, (void *)&pOrg[2984], 2 );
	memcpy( (void *)&pOS9->nClkStatus, (void *)&pOrg[2986], 2 );
	memcpy( (void *)&pOS9->nClkOffset, (void *)&pOrg[2988], 2 );
	memcpy( (void *)&pOS9->nLanSpeed, (void *)&pOrg[2990], 2 );
	memcpy( (void *)&pOS9->nPrintCtrl, (void *)&pOrg[2992], 2 );
	memcpy( (void *)&pOS9->nPrintType, (void *)&pOrg[2994], 2 );
	memcpy( (void *)&pOS9->nExSerialA, (void *)&pOrg[2996], 2 ); /* prj => 0x56CE */
	memcpy( (void *)&pOS9->nExSerialB, (void *)&pOrg[2998], 2 );
	memcpy( (void *)&pOS9->MPROA_PortA, (void *)&pOrg[3000], 2 );
	memcpy( (void *)&pOS9->MPROA_PortB, (void *)&pOrg[3002], 2 );
	memcpy( (void *)&pOS9->MPROQ_PortA, (void *)&pOrg[3004], 2 );
	memcpy( (void *)&pOS9->MPROQ_PortB, (void *)&pOrg[3006], 2 );
	memcpy( (void *)&pOS9->Thermo_PortA, (void *)&pOrg[3014], 8 );
	memcpy( (void *)&pOS9->Thermo_PortB, (void *)&pOrg[3022], 8 );
	memcpy( (void *)&pOS9->nPopMenuColor, (void *)&pOrg[3024], 2 ); /* prj => 0x56EA */
	memcpy( (void *)&pOS9->nPopMenuSize, (void *)&pOrg[3026], 2 );
	memcpy( (void *)&pOS9->nPopMenuBack, (void *)&pOrg[3028], 2 );
	memcpy( (void *)&pOS9->nPopMenuSeparate, (void *)&pOrg[3030], 2 );
	memcpy( (void *)&pOS9->nDevMonitorMode, (void *)&pOrg[3032], 2 );
	memcpy( (void *)&pOS9->nPLCboard, (void *)&pOrg[3034], 2 );
	memcpy( (void *)&pOS9->nVideoBoard, (void *)&pOrg[3036], 2 );
	memcpy( (void *)&pOS9->nVideoColor, (void *)&pOrg[3038], 2 );
	memcpy( (void *)&pOS9->nMBOption, (void *)&pOrg[3040], 2 );
	memcpy( (void *)&pOS9->nFontFitMagnification, (void *)&pOrg[3042], 2 );
	memcpy( (void *)&pOS9->m_Modem_PortA, (void *)&pOrg[3044], 2 );
	memcpy( (void *)&pOS9->m_Modem_PortB, (void *)&pOrg[3046], 2 );
	/* 間に2Byte : SWのBIN/BCD切り換えフラグ*/
	memcpy( (void *)&pOS9->nCFRemainingCapacity, (void *)&pOrg[3050], 2 );
	memcpy( (void *)&pOS9->nNumInputMode, (void *)&pOrg[3052], 2 );
	memcpy( (void *)&pOS9->nNumInputColor, (void *)&pOrg[3054], 2 );
	memcpy( (void *)&pOS9->nNumInputBack, (void *)&pOrg[3056], 2 );
	memcpy( (void *)&pOS9->nPageSelectBCD, (void *)&pOrg[3058], 2 );
	memcpy( (void *)&pOS9->nFileLineSelBCD, (void *)&pOrg[3060], 2 );
	memcpy( (void *)&pOS9->nAlarmIDWriteBCD, (void *)&pOrg[3062], 2 );
	memcpy( (void *)&pOS9->nAlarmInfoWriteBCD, (void *)&pOrg[3064], 2 );
	memcpy( (void *)&pOS9->nDataLogCursorBCD, (void *)&pOrg[3066], 2 );
	/***** 削除禁止 ********************************************************/
#endif
	cpy_PROJECT_TRIGER_INFO(&pOS9->ProjTrigerInfo, (void *)&pOrg[3068] );
#if 1
	memcpy( (void *)&pOS9->nMacroIndirectBCD, (void *)&pOrg[3660], 12 );
#else
	/***** 以下のコードは通らなくても絶対に削除禁止！ **********************/
	memcpy( (void *)&pOS9->nMacroIndirectBCD, (void *)&pOrg[3660], 2 );
	memcpy( (void *)&pOS9->nLandScape, (void *)&pOrg[3662], 2 );
	memcpy( (void *)&pOS9->nMLCommHBit, (void *)&pOrg[3663], 2 );
	memcpy( (void *)&pOS9->nMLCommHWord, (void *)&pOrg[3666], 2 );
	memcpy( (void *)&pOS9->nLineDrawBCD, (void *)&pOrg[3668], 2 );
	memcpy( (void *)&pOS9->nHexEdit, (void *)&pOrg[3670], 2 );
	/***** 削除禁止 ********************************************************/
#endif
} /* OMRON_OEM ( Size = 3672 [MAX=4096]) */

/*********************************************************************/
/* エンディアン変換 */
void chg_OMRON_OEM( void *pBuf )
{
	ASSERT(pBuf != NULL);

	short	i;
	OMRON_OEM_END	BufWk;

	memcpy( &BufWk, pBuf, sizeof(OMRON_OEM) );

	IPSSChgEndian16( (short *)&BufWk.nRefreshTime );
	IPSSChgEndian16( (short *)&BufWk.nBitFld6 );
	IPSSChgEndian16( (short *)&BufWk.nNSDVer );
	IPSSChgEndian16( (short *)&BufWk.nNSDLang );
	IPSSChgEndian16( (short *)&BufWk.nNStype );
	IPSSChgEndian16( (short *)&BufWk.nVideoInput );

	memcpy( pBuf, &BufWk, sizeof(OMRON_OEM) );
}

