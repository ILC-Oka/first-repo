// ============================================================================
// @(h) WRITE.cpp

//	
//	共有メモリ・ローカルデバイス書き込み(部品クリック)
//	

#include "IPSSCommonInclude.h"
#include "host.h"
#include "TagUtl.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/**
* PNLWriteAddress(非同期書き込み処理（通信結果を待たない書き込み処理）)
* 書き込み要求処理を発行します。実際の発行は通信タイマで発行する。<BR>
*
* @param PPANEL_RUN_WINDOW pprwGlobal <BR>
*      	I: 表示中のウインドウ情報 <BR>
* @param PADDRESS_NUM paddressV <BR>
* 			I: 登録する先頭のアドレス情報 <BR>
* @param ULONG ulData <BR>
* 			I: 書き込みデータ<BR>
* @param WORD wNum <BR>
* 			I:モニタ情報のインデックス位置 <BR>
*
* @return int	-1:エラー終了  <BR>
*				0:範囲外
*				1:正常終了
* @author		98-10-06    普家浩文
*
* @see		ON/OFFボタン、ワードボタン、マルチファンクションからの書き込み処理
*/
int WINAPI PNLWriteAddress(PPANEL_RUN_WINDOW pprwGlobal, PADDRESS_NUM paddressV, ULONG ulData, WORD wNum )
{
	ASSERT(pprwGlobal != NULL);
	ASSERT(paddressV != NULL);
	
	WORD wData;
	int nPC = 0;
	int iRet = 0;
	int nCmNo = 0;
	long lIndex,lOff;
	ULONG ulTemp;
	PPANEL_RUN_GLOBAL pprgGlobal;
	pprgGlobal = pprwGlobal->getrunglobal();
	
	/* XXX */
	switch(paddressV->nType)
	{
	case TYPE_NON :             //  型未決定 
	case TYPE_CHAR :            //  char型 
	case TYPE_BYTE :            //  byte(unsigned char)型 
	case TYPE_SHORT :           //  short型
	case TYPE_WORD :            //  WORD(unsigned short)型
	case TYPE_LONG :            //  long型
	case TYPE_ULONG :           //  unsigned long型
	case TYPE_FLOAT :           //  float型
	case TYPE_DOUBLE :          //  double型
		break;
	case TYPE_LOCAL :           //  ローカルデバイス
		//	ローカルデバイス書き込み
		wData = (WORD)ulData;
		PNLSetLocalWord(pprwGlobal, nPC, nCmNo, paddressV, wNum, &wData);
		break;
	case TYPE_LOCALL :          //  ローカルデバイス
		//	ローカルデバイス書き込み
	{						// [NSV3 Porting] added for proper execution of switch case
		long lTemp;
		memcpy(&lTemp,&ulData,4);
		
		// 2006.03.14	[NSV660]マルチベンダ対応(Siemens)
		// 三菱、Siemensはダブルワードの上位下位が逆
		if( !PNLIsCPUBigEnd( pprgGlobal, paddressV ) ){
			WORD	wl = LOWORD(lTemp);
			WORD	wh = HIWORD(lTemp);
			lTemp = (wl<<16 | wh);
		}
		
		PNLSetLocalLong(pprwGlobal, nPC, nCmNo, paddressV, wNum, (long *)&lTemp);
	}
		break;
	case TYPE_LOCALLL:
		break;
		
	case TYPE_TAGDEVICE:
	case TYPE_TAGDEVICE_BOOL:
	case TYPE_TAGDEVICE_BYTE:
	case TYPE_TAGDEVICE_WORD:
	case TYPE_TAGDEVICE_LONG:
	case TYPE_TAGDEVICE_LONGLONG:
		TAG_DEBUG_PRINT("PNLWriteAddress TYPE_TAGDEVICE\n");
		switch( GetAddressNumDataType( paddressV->nType ) ){
		case TYPE_LONG:
			//==============================================================
			//  [NSV3 Porting] : switch case changes
			//==============================================================
		{						// [NSV3 Porting] added for proper execution of switch case
			long lTemp;
			memcpy(&lTemp,&ulData,sizeof(DWORD));
			//エンディアン変換
			WORD	wl = LOWORD(lTemp);
			WORD	wh = HIWORD(lTemp);
			lTemp = (wl<<16 | wh);
			PNLSetLocalLong(pprwGlobal, nPC, nCmNo, paddressV, wNum, (long *)&lTemp);
		}
			break;
		case TYPE_LINT:
			break;
		default:
			wData = (WORD)ulData;
			PNLSetLocalWord(pprwGlobal, nPC, nCmNo, paddressV, wNum, &wData);
		}
		break;
	default:
		break;
		
	}
	return(iRet);
}

/**
* PNLWriteAddressNum(アドレスによる非同期書き込み処理（通信結果を待たない書き込み処理）)
* 書き込み要求処理を発行します。実際の発行は通信タイマで発行する。<BR>
* NUM_NUMの現在値を書き込みます。
*
* @param PPANEL_RUN_WINDOW pprwGlobal <BR>
*      	I: 表示中のウインドウ情報 <BR>
* @param PADDRESS_NUM paddressV <BR>
* 			I: 登録する先頭のアドレス情報 <BR>
* @param PNUM_NUM pnumV <BR>
* 			I: 書き込みデータ<BR>
* @param WORD wNum <BR>
* 			I:モニタ情報のインデックス位置 <BR>
*
* @return int	-1:エラー終了  <BR>
*				0:範囲外
*				1:正常終了
* @author		98-10-06    普家浩文
*
* @see		ON/OFFボタン、ワードボタン、マルチファンクションからの書き込み処理
*/
int WINAPI PNLWriteAddressNum(PPANEL_RUN_WINDOW pprwGlobal, PADDRESS_NUM paddressV, PNUM_NUM pnumV, WORD wNum )
{
	ASSERT(pprwGlobal != NULL);
	ASSERT(paddressV != NULL);
	ASSERT(pnumV != NULL);
	
	int nPC = 0;
	int iRet = 0;
	int nCmNo = 0;
	PPANEL_RUN_GLOBAL pprgGlobal;
	pprgGlobal = pprwGlobal->getrunglobal();
	char pcBuf[4];
	WORD w;
	long lIndex,lVal;
	long lOff;
	ULONG ulData;
#ifdef	NB_V1
	WORD wl = 0;
	WORD wh = 0;
	long lTemp = 0;
#endif
	memset(pcBuf,0,sizeof(pcBuf));
	//	書き込む値を取得
	PNLIsNumData(pnumV, pcBuf);
	/* XXX */
	switch(paddressV->nType)
	{
	case TYPE_NON :             //  型未決定 
	case TYPE_CHAR :            //  char型 
	case TYPE_BYTE :            //  byte(unsigned char)型 
	case TYPE_SHORT :           //  short型
	case TYPE_WORD :            //  WORD(unsigned short)型
	case TYPE_LONG :            //  long型
	case TYPE_ULONG :           //  unsigned long型
	case TYPE_FLOAT :           //  float型
	case TYPE_DOUBLE :          //  double型
	case TYPE_LINT :	        //  LINT型
	case TYPE_ULINT :		    //  ULINT型
		break;
	case TYPE_LOCAL :           //  ローカルデバイス
		iRet = PNLSetLocalWord(pprwGlobal, 0, nCmNo, paddressV, wNum, &pnumV->data.wData);
		break;
	case TYPE_LOCALL :          //  ローカルデバイス
#ifdef	NB_V1
			lTemp = 0;
#else
			long lTemp = 0;
#endif
			memcpy(&lTemp,&pnumV->data.lData,4);
			// Siemensはダブルワードの上位下位が逆
			if( !PNLIsCPUBigEnd( pprgGlobal, paddressV ) ){
				WORD	wl = LOWORD(lTemp);
				WORD	wh = HIWORD(lTemp);
//================================================================
// [NSV3 Porting] <Thumbwheel, swap for UDINT(unsigned two Word)>
//================================================================
#ifndef _LINUX
				lTemp = (wl<<16 | wh);
#else
				lTemp = (wh<<16 | wl);
#endif/*_LINUX*/
			}
			PNLSetLocalFloat(pprwGlobal, nPC, nCmNo, paddressV, wNum, (float *)&lTemp);
			break;
	case TYPE_LOCALLL:
		break;
	case TYPE_TAGDEVICE:
	case TYPE_TAGDEVICE_BOOL:
	case TYPE_TAGDEVICE_BYTE:
	case TYPE_TAGDEVICE_WORD:
	case TYPE_TAGDEVICE_LONG:
	case TYPE_TAGDEVICE_LONGLONG:
		TAG_DEBUG_PRINT("PNLWriteAddressNum TYPE_TAGDEVICE\n");
		switch( GetAddressNumDataType( paddressV->nType ) ){
		case TYPE_LONG:
			long lTemp;
			memcpy(&lTemp,&pnumV->data.lData,4);
#ifdef	NB_V1
			wl = LOWORD(lTemp);
			wh = HIWORD(lTemp);
#else
			WORD	wl = LOWORD(lTemp);
			WORD	wh = HIWORD(lTemp);
#endif
			lTemp = (wl<<16 | wh);
			PNLSetLocalFloat(pprwGlobal, nPC, nCmNo, paddressV, wNum, (float *)&lTemp);
			break;
		case TYPE_LINT:
			break;
		default:
			iRet = PNLSetLocalWord(pprwGlobal, nPC, nCmNo, paddressV, wNum, &pnumV->data.wData);
		}
		break;
	default:
		break;
	}
	return(iRet);
}

