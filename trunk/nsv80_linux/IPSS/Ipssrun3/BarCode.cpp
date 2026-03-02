// ============================================================================
// @(h) BarCode.cpp

//	
//	バーコード入力関連の関数群
//	

#include "IPSSCommonInclude.h"
#include "ComuConf.h"
#include "Apt_CommRun.h"
#include "TableIniFunc.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#define BARCODE_OPTION_POS		208			///< OEM領域の208ﾊﾞｲﾄ目の位置にﾊﾞｰｺｰﾄﾞ設定格納

typedef struct _OMRON_OEM_BARCODE{
////////////////////////////////////////////////////////////////////////////////////////
//	バーコード設定
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nDataBit	:1;		///<	0: 7 bits, 1: 8bits
	unsigned short  nStopBit	:1;		///<	0: 1bit,	1:2bits
	unsigned short	nParity		:2;		///<	0: 無し	1:奇数 2:偶数
	unsigned short	nCommSpeed	:2;		///<	0:4800 1:9600 2:19200
	unsigned short	nInputType	:2;		///<	0:手動	1:自動
	unsigned short	nInputMode	:1;		///<	0:連続入力なし 1:連続入力あり
	unsigned short	yyy			:7;		///<	予備
#else /* SH系 (上位から)*/
	unsigned short	yyy			:7;		///<	予備
	unsigned short	nInputMode	:1;		///<	0:連続入力なし 1:連続入力あり
	unsigned short	nInputType	:2;		///<	0:手動	1:自動
	unsigned short	nCommSpeed	:2;		///<	0:4800 1:9600 2:19200
	unsigned short	nParity		:2;		///<	0: 無し	1:奇数 2:偶数
	unsigned short  nStopBit	:1;		///<	0: 1bit,	1:2bits
	unsigned short	nDataBit	:1;		///<	0: 7 bits, 1: 8bits
#endif /* CPU_BIGEND */
//////////////////////////////////////////////////////////////////////////////////////////
}OMRON_OEM_BARCODE,*POMRON_OEM_BARCODE;

extern int	 GetIniData(INI_INF	IniInf,char	*pData);
extern short GetSerialA( char *pBuff );
extern short GetSerialB( char *pBuff );
//=======================================================================
// [NSV3 Porting]for reading Enable/Disable state of Barcode order from ptsetting.ini
//=======================================================================
#ifdef _LINUX
extern PROFILE_INF	AptCfg_Barcode;
#endif /*LINUX*/
/**
 * バーコード連続入力指定を取得する関数です \n
 * PROJECTデータのOEM領域に設定されている値を取り出し返す。
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 * 			I: ウィンドウ毎Global構造体のポインタ \n
 *
 * @return int  0 : 連続入力なし \n
 *		        1 : 連続入力あり \n
 *
 * @see PNLKeyDown() \n
 * @note Ver5よりバーコード連続入力用に追加する。 \n
 *
 */
int WINAPI PNLGetBarcodeInputMode(PPANEL_RUN_WINDOW pprwGlobal)
{
	ASSERT(pprwGlobal != NULL);

	PPANEL_RUN_GLOBAL pprgGlobal;
	OMRON_OEM_BARCODE stBarOption;
	
	pprgGlobal = pprwGlobal->getrunglobal();
	memcpy( &stBarOption, &pprgGlobal->getprojectdata()->cOemPara[BARCODE_OPTION_POS], sizeof(stBarOption) );

#ifdef _LINUX
	IPSSChgEndian16( (short *)&stBarOption );
#endif

	return stBarOption.nInputMode;
}


/**
 * バーコード設定状況を取得する関数です \n
 * FgwApt.iniの"Service"からBCR0,BCR1が設定しているか確認する。
 * @param none
 * @return int  0 : 設定なし \n
 *		        1 : 設定あり \n
 * @see CreateRootWindow() \n
 * @note 2003.11.05 NSV6:バーコードドライバーをOPENするかどうか調べるために追加する。
 *
 */
int WINAPI PNLCheckBarcodeSetting( void )
{
	char 	szBuf[256];
	short	ret;

	// todo 1

	/* FGWAPT.INIの"Service"からBCR0/1が設定しているか確認 */
	GetIniData( CmuIni[16], szBuf );
	if ( GetSerialA( szBuf ) == PRT_BCR ) {
		return (1);				/* SerialAにﾊﾞｰｺｰﾄﾞ設定あり */
	}
	if ( GetSerialB( szBuf ) == PRT_BCR ) {
		return (1);				/* SerialBにﾊﾞｰｺｰﾄﾞ設定あり */
	}
	return(0);
}
#ifdef _LINUX
/********************************************************************/
/* PNLGetBarcodeInputOrder()  						  		    	*/
/* returns Enable/Disable state of Barcode order from ptsetting.ini	*/
/* @Parameters NULL									                */
/* @return value read from file									    */
/* @note Date(2019.08.07) [NSV3]									*/
/********************************************************************/
int WINAPI PNLGetBarcodeInputOrder()
{
	char inpOrder[5];
	PNLGetPrivateProfileString( AptCfg_Barcode.szSct,AptCfg_Barcode.szKey,AptCfg_Barcode.szDef,inpOrder,sizeof(inpOrder),"/fr0/etc/ptsetting.ini");
		return atol(inpOrder);
}
#endif
