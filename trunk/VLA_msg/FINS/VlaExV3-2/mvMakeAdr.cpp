/****************************************************************************/
/*			(C) Copyright OMRON COPORATION 2002								*/
/*					All Rights Reserved 									*/
/*--------------------------------------------------------------------------*/
/*					ＮＳシリーズ											*/
/****************************************************************************/
/* ファイル 名: mvMakeAdr.cpp												*/
/* 処 理 概 要: 通信アドレス文字列作成										*/
/****************************************************************************/

/****************************************/
/*	インクルードファイル				*/
/****************************************/
// Date: 2018-08-22 ver 2.01 [NSV3 Porting]: Agiliad
#include "VlaCommonInclude.h"
#define BOOL C_BOOL
#define BOOLEAN C_BOOLEAN
#include "Fgw/finsgw.h"
#undef BOOLEAN
#undef BOOL

//#include <stdio.h>
#include "OS2.h"
#include "VLC_WIN.h"
#include "VLCM.h"
#include "C200com.h"
#include "host.h"
#include "multivendor.h"

/****************************************/
/*	デファイン定義						*/
/****************************************/

/****************************************/
/*	関数プロトタイプ宣言				*/
/****************************************/
extern	short DeviceCode2String(short sType, char *String);
extern	void unexpected(char *str, long l);
void omSetAdrStr(char *szAdr, short nDevType, char cDev1, char cDev2,						//[NSV3 Porting]: to resolve declaration error
					unsigned long ulAddr, unsigned long  ulOffset, unsigned short nBit);
void noSetAdrStr(char *szAdr, short nDevType, char cDev1, char cDev2,						//[NSV3 Porting]: to resolve declaration error
					unsigned long ulAddr, unsigned long ulOffset, unsigned short nBit);
void miSetAdrStr(char *szAdr, short nDevType, char cDev1, char cDev2,						//[NSV3 Porting]: to resolve declaration error
					unsigned long ulAddr, unsigned long  ulOffset, unsigned short nBit);


/****************************************/
/*	外	部	宣	言						*/
/****************************************/

// 通信アドレス文字列作成関数テーブル
static void(*ft_SetAdrStr[])(char *, short, char, char, unsigned long, unsigned long, unsigned short) = {
	omSetAdrStr,			// PLCタイプ：シリアル（旧データで設定）
	noSetAdrStr,			// PLCタイプ：予約
	omSetAdrStr,			// PLCタイプ：CVシリーズ
	omSetAdrStr,			// PLCタイプ：CS1シリーズ
	miSetAdrStr,			// PLCタイプ：三菱Aシリーズ
	miSetAdrStr,			// PLCタイプ：三菱Qシリーズ
};

/****************************************************************************/
/*モジュール名称: SetAdrStr													*/
/*モジュール番号: X.X.X 													*/
/*モジュール説明: 通信アドレス文字列作成									*/
/*呼 出 し 形 式: void SetAdrStr(szAdr, nDevType, cDev1, cDev2, ulAddr,		*/
/*				: 									ulOffset, nBit, port)	*/
/*--------------------------------------------------------------------------*/
/*引		  数: char *szAdr				: 通信アドレス用文字列バッファ	*/
/*				: short nDevType			: デバイスタイプ				*/
/*				: char cDev1				: デバイス１					*/
/*				: char cDev2				: デバイス２					*/
/*				: unsigned long ulAddr		: アドレス						*/
/*				: unsigned long ulOffset	: オフセット					*/
/*				: unsigned short nBit		: ビット位置					*/
/*				: short port				: ポート番号					*/
/*リ タ ー ン 値: なし														*/
/*機		  能: 各PLC毎の通信アドレス文字列作成処理をコールする.			*/
/*--------------------------------------------------------------------------*/
/*処  理  概  要: ホスト情報のPLCタイプをインデックスとする関数テーブルを	*/
/*				: 使用する.													*/
/*				: 															*/
/*				: 新規プロトコル追加時は、PLCタイプを追加し、テーブルに		*/
/*				: 処理関数を登録する.										*/
/*				: 															*/
/*--------------------------------------------------------------------------*/
/*外  部  変  数: なし						: 								*/
/*				: 							:								*/
/****************************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :	MV	: OSK 大貫	  :02/12/17:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
void SetAdrStr(char *szAdr, short nDevType, char cDev1, char cDev2,
				unsigned long ulAddr, unsigned long ulOffset,
				unsigned short nBit, short port)
{
	HOST	hostData;					// ホスト情報
	BOOL	bRet;

	//port = port & 0x03;				// 書き込みポートのマスク	/*B*/

	if ((port == PORT_A_NUM) || (port == PORT_B_NUM)) {
		// ホスト情報取得
		bRet = ExtGetHostName(port, &hostData);
		if (bRet == FALSE) {				// ホスト情報取得失敗
			hostData.wTarget = PLC_TYPE_SERIAL;
		}
		if(hostData.wTarget>=PLC_TYPE_E5ZN){	/*B*//*温調omron表記とする*/
			omSetAdrStr(szAdr, nDevType, cDev1, cDev2, ulAddr, ulOffset, nBit);
		}else{
			ft_SetAdrStr[hostData.wTarget](szAdr, nDevType, cDev1, cDev2,
												ulAddr, ulOffset, nBit);
		}
	}
	else {	// シリアルポート以外なら、オムロン用関数で処理する
		omSetAdrStr(szAdr, nDevType, cDev1, cDev2, ulAddr, ulOffset, nBit);
	}
}


/****************************************************************************/
/*モジュール名称: noSetAdrStr												*/
/*モジュール番号: X.X.X 													*/
/*モジュール説明: 通信アドレス文字列作成ダミー関数							*/
/*呼 出 し 形 式: void noSetAdrStr(szAdr, nDevType, cDev1, cDev2, ulAddr,	*/
/*				: 											ulOffset, nBit)	*/
/*--------------------------------------------------------------------------*/
/*引		  数: char *szAdr				: 通信アドレス用文字列バッファ	*/
/*				: short nDevType			: デバイスタイプ				*/
/*				: char cDev1				: デバイス１					*/
/*				: char cDev2				: デバイス２					*/
/*				: unsigned long ulAddr		: アドレス						*/
/*				: unsigned long ulOffset	: オフセット					*/
/*				: unsigned short nBit		: ビット位置					*/
/*リ タ ー ン 値: なし														*/
/*機		  能: 未対応プロトコル用のダミー関数.							*/
/*--------------------------------------------------------------------------*/
/*処  理  概  要: 無処理で終了する.											*/
/*				: 															*/
/*--------------------------------------------------------------------------*/
/*外  部  変  数: なし						: 								*/
/*				: 							:								*/
/****************************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :	MV	: OSK 大貫	  :02/12/17:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
void noSetAdrStr(char *szAdr, short nDevType, char cDev1, char cDev2,
					unsigned long ulAddr, unsigned long ulOffset, unsigned short nBit)
{
	return;
}


/****************************************************************************/
/*モジュール名称: omSetAdrStr												*/
/*モジュール番号: X.X.X 													*/
/*モジュール説明: オムロン用通信アドレス文字列作成							*/
/*呼 出 し 形 式: void omSetAdrStr(szAdr, nDevType, cDev1, cDev2, ulAddr,	*/
/*				: 											ulOffset, nBit)	*/
/*--------------------------------------------------------------------------*/
/*引		  数: char *szAdr				: 通信アドレス用文字列バッファ	*/
/*				: short nDevType			: デバイスタイプ				*/
/*				: char cDev1				: デバイス１					*/
/*				: char cDev2				: デバイス２					*/
/*				: unsigned long ulAddr		: アドレス						*/
/*				: unsigned long ulOffset	: オフセット					*/
/*				: unsigned short nBit		: ビット位置					*/
/*リ タ ー ン 値: なし														*/
/*機		  能: 指定パラメータから通信アドレス文字列を作成する.			*/
/*--------------------------------------------------------------------------*/
/*処  理  概  要: 															*/
/*				: 															*/
/*				: エラー表示用のアドレス文字列作成に使用する.				*/
/*				: ※CStrCom.cppより移動（旧関数名：SetAdrStr）				*/
/*				: 															*/
/*--------------------------------------------------------------------------*/
/*外  部  変  数: なし						: 								*/
/*				: 							:								*/
/****************************************************************************/
void omSetAdrStr(char *szAdr, short nDevType, char cDev1, char cDev2,
					unsigned long ulAddr, unsigned long  ulOffset, unsigned short nBit)
{
	switch(nDevType){
	case 0:
		if(cDev1 == 'N')
			sprintf(szAdr,"CIO%05d.%02d",(int)((ulAddr+ulOffset)/16),nBit);	//[NSV3 Porting]
		else if(cDev1 == 'E' && cDev2 != 'M')
			/* APT20-421: 仕様変更	2002.03.05 S.Nakata */
			sprintf(szAdr,"EM%c_%05d.%02d",cDev2,(int)((ulAddr+ulOffset)/16),nBit);	//[NSV3 Porting]
		/* APT20-117: オフセット分引いておく  2002.01.17 木村　(S) */
		else if(cDev1 == 'A' && cDev2 == 'R')
			sprintf(szAdr,"%c%c%05d.%02d",cDev1,cDev2,(int)((ulAddr+ulOffset)/16-2816),nBit);	//[NSV3 Porting]
		else if(cDev1 == 'L' && cDev2 == 'R')
			sprintf(szAdr,"%c%c%05d.%02d",cDev1,cDev2,(int)((ulAddr+ulOffset)/16-1000),nBit);	//[NSV3 Porting]
		/* APT20-117: オフセット分引いておく  2002.01.17 木村　(E) */
		else {
			/* APT20-261不具合修正 : PTﾒﾓﾘのBITは、16倍したｱﾄﾞﾚｽで表示する 2002.03.06 mod by S.Nakata(S) */
			if( cDev1 == 'B' || (cDev1 == 'S' && cDev2 == 'B') )
				sprintf(szAdr,"%c%c%05d.%02d",cDev1,cDev2,(int)(ulAddr+ulOffset),nBit);	//[NSV3 Porting]
			else
				sprintf(szAdr,"%c%c%05d.%02d",cDev1,cDev2,(int)((ulAddr+ulOffset)/16),nBit);	//[NSV3 Porting]
			/* APT20-261不具合修正 : PTﾒﾓﾘのBITは、16倍したｱﾄﾞﾚｽで表示する 2002.03.06 mod by S.Nakata(E) */
		}
		break;
	case 1:
		if(cDev1 == 'N')
			sprintf(szAdr,"CIO%05d",(int)(ulAddr+ulOffset));	//[NSV3 Porting]
		else if(cDev1 == 'E' && cDev2 != 'M')
			/* APT20-421: 仕様変更	2002.03.05 S.Nakata */
			sprintf(szAdr,"EM%c_%05d",cDev2,(int)((ulAddr+ulOffset)));	//[NSV3 Porting]
		/* APT20-117: オフセット分引いておく  2002.01.17 木村　(S) */
		else if(cDev1 == 'A' && cDev2 == 'R')
			sprintf(szAdr,"%c%c%05d",cDev1,cDev2,(int)((ulAddr+ulOffset)-2816));	//[NSV3 Porting]
		else if(cDev1 == 'L' && cDev2 == 'R')
			sprintf(szAdr,"%c%c%05d",cDev1,cDev2,(int)((ulAddr+ulOffset)-1000));	//[NSV3 Porting]
		/* APT20-117: オフセット分引いておく  2002.01.17 木村　(E) */
		/* APT20-117: オフセット分引いておく  2002.01.22 清水　(S) */
		else if(cDev1 == 'C' ){
			/* 比較値修正 0x8000オフセット時を考慮するため 2048→32768 2002.03.29 T.Shimizu */
			if ( ulAddr < 32768 ) {
			/* APT20-424: 仕様変更	2002.03.05 S.Nakata(S) */
				if(cDev1 == 'C' && cDev2 == 'N')
					sprintf(szAdr,"%c%cT%05d",cDev1,cDev2,(int)((ulAddr+ulOffset)-2048));	//[NSV3 Porting]
				else
					sprintf(szAdr,"%c%c%05d",cDev1,cDev2,(int)((ulAddr+ulOffset)-2048));	//[NSV3 Porting]
			} else {
				if(cDev1 == 'C' && cDev2 == 'N')
					sprintf(szAdr,"%c%cT%05d",cDev1,cDev2,(int)((ulAddr+ulOffset)-32768));	//[NSV3 Porting]
				else
					sprintf(szAdr,"%c%c%05d",cDev1,cDev2,(int)((ulAddr+ulOffset)-32768));	//[NSV3 Porting]
			}
			/* APT20-424: 仕様変更	2002.03.05 S.Nakata(E) */
		}
		/* APT20-117: オフセット分引いておく  2002.01.22 清水　(E) */
		/* APT20-424: 仕様変更	2002.03.05 S.Nakata(S) */
		else if(cDev1 == 'T' && cDev2 == 'I')
			sprintf(szAdr,"%c%cM%05d",cDev1,cDev2,(int)(ulAddr+ulOffset));	//[NSV3 Porting]
		/* APT20-424: 仕様変更	2002.03.05 S.Nakata(E) */
		else
			sprintf(szAdr,"%c%c%05d",cDev1,cDev2,(int)(ulAddr+ulOffset));	//[NSV3 Porting]
		break;
	case 10:
	case 11:
		/* ﾁｬﾈﾙ種別を文字列に変換する 00/10/09 */
		DeviceCode2String(nDevType, szAdr);
		break;
	default :
		unexpected( "SetAdrStr 無効なType", nDevType );
		break;
	}
}


/****************************************************************************/
/*モジュール名称: miSetAdrStr												*/
/*モジュール番号: X.X.X 													*/
/*モジュール説明: 三菱用通信アドレス文字列作成								*/
/*呼 出 し 形 式: void miSetAdrStr(szAdr, nDevType, cDev1, cDev2, ulAddr,	*/
/*				: 											ulOffset, nBit)	*/
/*--------------------------------------------------------------------------*/
/*引		  数: char *szAdr				: 通信アドレス用文字列バッファ	*/
/*				: short nDevType			: デバイスタイプ				*/
/*				: char cDev1				: デバイス１					*/
/*				: char cDev2				: デバイス２					*/
/*				: unsigned long ulAddr		: アドレス						*/
/*				: unsigned long ulOffset	: オフセット					*/
/*				: unsigned short nBit		: ビット位置					*/
/*リ タ ー ン 値: なし														*/
/*機		  能: 指定パラメータから通信アドレス文字列を作成する.			*/
/*--------------------------------------------------------------------------*/
/*処  理  概  要: アドレスには、FINSコマンドに設定するアドレスが指定される.	*/
/*				: このため、以下のデバイスでは、表示アドレスと値が異なる.	*/
/*				: 	(表示アドレス)		(ulAddr + ulOffset)					*/
/*				: 		Y00000		→		0x8000							*/
/*				: 		B00000		→		0x8000							*/
/*				: 		C00000		→		0x8000							*/
/*				: 															*/
/*				: エラー表示用のアドレス文字列作成に使用する.				*/
/*				: 															*/
/*--------------------------------------------------------------------------*/
/*外  部  変  数: なし						: 								*/
/*				: 							:								*/
/****************************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :	MV	: OSK 大貫	  :02/12/17:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
void miSetAdrStr(char *szAdr, short nDevType, char cDev1, char cDev2,
					unsigned long ulAddr, unsigned long  ulOffset, unsigned short nBit)
{
	unsigned long	ulDevNo;				// 表示用アドレス


	// 表示用のアドレスへ変換
	ulDevNo = ulAddr + ulOffset;
	if (cDev1 == 'C') {
		ulDevNo -= 0x8000;
	}

	// 文字列へ変換
	if (nDevType == DATA_BIT) {				// ビットデバイス

		switch (cDev1) {
		case 'M':							// 10進タイプ
		case 'L':
			sprintf(szAdr, "%c%05d", cDev1, (int)(ulDevNo*16 + nBit));	//[NSV3 Porting]
			break;

		case 'X':							// 16進タイプ
			sprintf(szAdr, "%c%05x", cDev1, (unsigned int)(ulDevNo*16 + nBit));	//[NSV3 Porting]
			break;
		case 'Y':
		case 'B':
			sprintf(szAdr, "%c%05x", cDev1, (unsigned int)(ulDevNo*16 + nBit - 0x80000));	//[NSV3 Porting]
			break;

		case 'W':
			sprintf(szAdr, "%c%05x.%02d", cDev1, (unsigned int)ulDevNo, nBit);	//[NSV3 Porting]
			break;

		default:							// ワードデバイスのビット参照
			sprintf(szAdr, "%c%05d.%02d", cDev1, (int)ulDevNo, nBit);	//[NSV3 Porting]
		}
	}
	else if (nDevType == DATA_SHORT) {		// ワードデバイス
		switch (cDev1) {
		case 'M':							// 10進タイプ
		case 'L':
			sprintf(szAdr, "%c%05d", cDev1, (int)(ulDevNo*16));	//[NSV3 Porting]
			break;

		case 'X':							// 16進タイプ
			sprintf(szAdr, "%c%05x", cDev1, (unsigned int)ulDevNo*16);	//[NSV3 Porting]
			break;
		case 'Y':
		case 'B':
			sprintf(szAdr, "%c%05x", cDev1, (unsigned int)(ulDevNo*16 - 0x80000));	//[NSV3 Porting]
			break;

		case 'W':
			sprintf(szAdr, "%c%05x", cDev1, (unsigned int)ulDevNo);	//[NSV3 Porting]
			break;

		default:
			sprintf(szAdr, "%c%05d", cDev1, (int)ulDevNo);	//[NSV3 Porting]
		}
	}
	else {									// 不正なデバイスタイプ
		unexpected("SetAdrStr 無効なType", nDevType);
	}
}

