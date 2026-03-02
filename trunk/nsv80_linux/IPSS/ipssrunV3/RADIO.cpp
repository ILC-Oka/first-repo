// ============================================================================
// @(h) RADIO.cpp

//	
//	ラジオボタン処理
//	

#ifdef _OS9000 //機能制限[植田]

#include "IPSSCommonInclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

// MODULE   : PNLRadioCheck
// ABSTRACT : ラジオボタンの確認
// FUNCTION : none
// NOTE     : 
// RETURN   : -1:終了
// CREATE   : 98-10-15    普家浩文
// UPDATE   : none
int WINAPI PNLResetAddress(PPANEL_RUN_WINDOW pprwGlobal, PNUM_NUM_RUN pnumrWrite,
									PADDRESS_NUM padnumData, WORD *pwState)
{
	unsigned long ulTemp;
	
	ulTemp = 0;
	PNLIsNumrData(pnumrWrite, &ulTemp);

	ASSERT(pprwGlobal != NULL);
	
	if ( pprwGlobal->getrunglobal()->getradiooff() == 0 )
	{
		//	現状のON/OFFにかかわらずOFFする
		ASSERT(pwState != NULL);
		*pwState = 0;
		return( PNLWriteAddress(pprwGlobal, padnumData, 0, 
								pnumrWrite->wLocalNum));
	}
	else
	{
		//	これは旧モード 
		if ( ( ulTemp & 1 ) == 1 )
		{
			ASSERT(pwState != NULL);
			*pwState = 0;
			return( PNLWriteAddress(pprwGlobal, padnumData, 0, 
									pnumrWrite->wLocalNum));
		}
	}

	return(0);
}


// MODULE   : PNLRadioCheck
// ABSTRACT : ラジオボタンの確認
// FUNCTION : none
// NOTE     : 
// RETURN   : -1:終了
// CREATE   : 98-10-15    普家浩文
// UPDATE   : none
int WINAPI PNLRadioCheck(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal, 
										PPANEL_DATA ppdOrg, WORD nRadio)
{
    PANEL_CONTENTS pnlContents;                 //  動画毎の実データポインタ 
    PPANEL_TABLE_RUN ppnlTableRun;              //  表動画データ 
    PPANEL_FRAME_RUN ppnlFrameRun;              //  フレーム動画データ 
    PPANEL_TABLE_USER_RUN ppnlTableUserRun;     //  表USER動画データ 
    PPANEL_FRAME_USER_RUN ppnlFrameUserRun;     //  フレームUSER動画データ 
	PPANEL_DATA *pppdTemp;
	int i;
	int iPage;
	int iMax;
	WORD wState;

	ASSERT(pprwGlobal != NULL);

	if ( pprwGlobal->getradioorg() == ppdOrg )	//	ラジオクリックされた部品
		return(0);								//	同じものは除外
	
	return(1);
}

// MODULE   : PNLRadioAllCheck
// ABSTRACT : ラジオボタンの確認
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-10-15    普家浩文
// UPDATE   : none
void WINAPI PNLRadioAllCheck(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal, 
									PPANEL_DATA ppdOrg, WORD nRadio)
{
	PPANEL_DATA *pppdTemp;
	PPANEL_RUN_GLOBAL pprgGlobal;
	int i;
	
	ASSERT(pprwGlobal != NULL);

	pprgGlobal = pprwGlobal->getrunglobal();
	
	pppdTemp = pprwGlobal->getpdpage();
	if ( pppdTemp == NULL )
		return;
	
	//	ラジオボタン用
	pprwGlobal->setradioorg(ppdOrg);		//	ラジオクリックされた部品
	for ( i = 0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ )
	{
		if ( pppdTemp[i] == NULL )
			break;
		if ( pppdTemp[i] == ppdOrg )
			continue;
		if ( PNLRadioCheck(hWnd, pprwGlobal, pppdTemp[i], nRadio) == -1 )
			return;
	}
}

#endif
