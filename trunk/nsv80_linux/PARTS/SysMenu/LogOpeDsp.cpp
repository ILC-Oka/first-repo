/////////////////////////////////////////////////////////////////////
// @(h) LogOpeDsp.cpp	 	ver 01.10 ( 2001.03.09 清水　剛 )
// @(h) LogOpeDsp.cpp	 	ver 01.01 ( 2001.02.20 S.Nakata )
// @(h) LogOpeDsp.cpp 		ver 01.00 ( 2000.02.21 清水　剛 )

/////////////////////////////////////////////////////////////////////
// @(s)
// システムメニュー
// 操作ログファイル作成
//
/////////////////////////////////////////////////////////////////////

// 2000.10.02	リングフラグを下位１ビットのみチェックするよう修正
// 2000.11.18	頻度順の操作、マクロエラーの「ｲﾍﾞﾝﾄ:」を削除
// 2001.02.20   S.Nakata  英語版対応(暫定)
// 2001.03.09   T.Shimizu 小型版対応用に出力フォーマット変更
/////////////////////////////////////////////////////////////////////
// Date: 2018.08.17 ver 2.1 [NSV3 Porting]: Agiliad
//#define	DEBUGMASK DEBUG1

#if 0
#include <string>
#include <map>

typedef std::map<int, int> Message_map;
#endif

#include "runv3commoninclude.h"
//#include "nsbs.h"
//#include <windows.h>
//#include <tchar.h>
//#include <stdio.h>
//#include <stdlib.h>
//#include <string.h>
#define _OPT_PROTOS
//#include <modes.h>
//#include "run.h"
//#include "ipssrun.h"
/*[NSV720]操作ログ強化 2008.3.4 >>*/
#include "StructOpeLog.h"
/*[NSV720]操作ログ強化 2008.3.4 <<*/
#include "pnlalarm.h"
#include "PnlDlog.h"
#include "pnltrend.h"
//#include "winemu.h"
#include "TagUtl.h"

/*[NSV720]操作ログ強化 2008.3.4 >>*/
//#include "StructOpelog.h"
#include "WinToOs9.h"
/*[NSV720]操作ログ強化 2008.3.4 <<*/

extern COMMON_DATA *wincmn;
extern PPANEL_RUN_GLOBAL pprgGlobal;	/* アプリケーション共通外部変数 */


#if (defined CPU_BIGEND) || (defined _LINUX)		//[NSV3 Porting]
extern int	PNLLDStringFromLDStruct(void *pHandle,	PLOCAL_DEVICE pLocDev, 	_TCHAR *pszString,	WORD nType );
#endif /*_LINUX*/


/////////////////////////////////////////////////////////////////////
/* LoadString文字列
    case IDS_MACRO_ERREVENT0	: swprintf(lpBuffer,(LPCSTR)"ﾌﾟﾛｼﾞｪｸﾄﾛｰﾄﾞ時"); break;
    case IDS_MACRO_ERREVENT1	: swprintf(lpBuffer,(LPCSTR)"ﾌﾟﾛｼﾞｪｸﾄｱﾝﾛｰﾄﾞ時"); break;
    case IDS_MACRO_ERREVENT2	: swprintf(lpBuffer,(LPCSTR)"ﾌﾟﾛｼﾞｪｸﾄ定周期"); break;
    case IDS_MACRO_ERREVENT3	: swprintf(lpBuffer,(LPCSTR)"ﾌﾟﾛｼﾞｪｸﾄ時間指定"); break;
    case IDS_MACRO_ERREVENT4	: swprintf(lpBuffer,(LPCSTR)"画面ﾛｰﾄﾞ時"); break;		// 00.10.26 K.Konomi 修正
    case IDS_MACRO_ERREVENT5	: swprintf(lpBuffer,(LPCSTR)"画面ｱﾝﾛｰﾄﾞ時"); break;		// 00.10.26 K.Konomi 修正
    case IDS_MACRO_ERREVENT6	: swprintf(lpBuffer,(LPCSTR)"画面定周期"); break;		// 00.10.26 K.Konomi 修正
    case IDS_MACRO_ERREVENT7	: swprintf(lpBuffer,(LPCSTR)"ﾀｯﾁON時"); break;
    case IDS_MACRO_ERREVENT8	: swprintf(lpBuffer,(LPCSTR)"ﾀｯﾁOFF時"); break;
    case IDS_MACRO_ERREVENT9	: swprintf(lpBuffer,(LPCSTR)"数値・文字入力開始前"); break;
    case IDS_MACRO_ERREVENT10	: swprintf(lpBuffer,(LPCSTR)"数値・文字書込み前"); break;
    case IDS_MACRO_ERREVENT11	: swprintf(lpBuffer,(LPCSTR)"数値・文字書込み後"); break;
    case IDS_MACRO_ERREVENT12	: swprintf(lpBuffer,(LPCSTR)"数値・文字変化時"); break;
    case IDS_MACRO_ERREVENT13	: swprintf(lpBuffer,(LPCSTR)"ﾘｽﾄ選択時"); break;
    case IDS_MACRO_ERREVENT14	: swprintf(lpBuffer,(LPCSTR)" "); break;
    case IDS_MACRO_ERREVENT15	: swprintf(lpBuffer,(LPCSTR)" "); break;
    case IDS_MACRO_ERREVENT16	: swprintf(lpBuffer,(LPCSTR)" "); break;
    case IDS_MACRO_ERREVENT17	: swprintf(lpBuffer,(LPCSTR)"表示ｴﾘｱ押下時"); break;
    case IDS_MACRO_ERREVENT18	: swprintf(lpBuffer,(LPCSTR)"ｱﾗｰﾑ/ｲﾍﾞﾝﾄ選択時"); break;	// 00.10.26 K.Konomi 修正
    case IDS_MACRO_ERREVENT19	: swprintf(lpBuffer,(LPCSTR)" "); break;				// 00.10.20 K.Konomi 追加
    case IDS_MACRO_ERREVENT20	: swprintf(lpBuffer,(LPCSTR)"ｱﾗｰﾑ/ｲﾍﾞﾝﾄON時"); break;	// 00.10.20 K.Konomi 追加
    case IDS_MACRO_ERREVENT21	: swprintf(lpBuffer,(LPCSTR)"ｱﾗｰﾑ/ｲﾍﾞﾝﾄOFF時"); break;	// 00.10.20 K.Konomi 追加
*/
/* マクロＩＤの番号と文字列テーブル対応                            */
#define	MAX_MCRINDEX	53
short	nEvtIdx[MAX_MCRINDEX+1] = {
/* MacroID  / TblNo  0   1   2   3   4   5   6   7   8   9  */
/*  0 -  9 */		 0,  1,  2,  3, 20, 21, 19, 19, 19, 19,
/* 10 - 19 */		 4,  5,  6, 19, 19, 19, 19, 19, 19, 19,
/* 20 - 29 */		 7,	 8,  9, 10, 11, 12, 13,	19, 19, 19,
/* 30 - 39 */		17, 18, 19, 19, 19, 19, 19, 19, 19, 19,
/* 40 - 41 */		23, 24, 19, 19, 19, 19, 19, 19, 19, 19,
/* 50 - 52 */		25, 26, 27, 19
};

/////////////////////////////////////////////////////////////////////
typedef struct _SORT_OPE {
	short	nIndex;			// ｲﾝﾃﾞｯｸｽ：元データ,-1:２回目以降のデータ
	short	nCnt;			// 元データの場合の発生回数
} SORT_OPE;

typedef struct{
	short	nPage;
	short	nID;
	short	nIndex;
}OPE_MES;


typedef struct{
	short	nID;
	int		nSeek;
}OPE_SEEK;

typedef struct{
	char	cMessage[70];
	char	cAddress[30];
}OPE_STRING;

/////////////////////////////////////////////////////////////////////
/**
 * 操作ログデータの各項目が同じか比較する関数です。\n
 *
 * @param PANEL_OPELOG_ITEM *s1 \n
 *         I: 比較元ログ情報のポインタ\n
 * @param PANEL_OPELOG_ITEM *s2 \n
 *         I: 比較先ログ情報のポインタ\n
 *
 * @return int 0：項目が同じデータ/1：項目が異なるデータ \n
 * 
 * @see MakOpeTxt()
 * @todo 1. [NSV820] 2008/12/25 デバイスデータ転送用比較追加
 * @todo 2. 2016.04.18 [APT15-021] 操作ログ機能改善対応（シート上部品を区別し比較する）
 */
static int CompOpeDat( PANEL_OPELOG_ITEM *s1, PANEL_OPELOG_ITEM *s2 )
{
	ASSERT(s1 != NULL);
	ASSERT(s2 != NULL);

	if ( s1->nType == s2->nType ){
		if ( s1->nType == OPERATION_LOG_TYPE ){	// 操作履歴
			// todo 2. シートが設定されている場合、シートページ考慮して比較する
			if ( s1->data.operation.nPage    == s2->data.operation.nPage    &&
		 		 s1->data.operation.nSheetNo == s2->data.operation.nSheetNo &&			// todo 2.Sheet比較条件追加
		 		 s1->data.operation.nID      == s2->data.operation.nID      &&
		 	 	 s1->data.operation.nEventNo == s2->data.operation.nEventNo ){
				return( 0 );
			}
			else{
				return( 1 );
			}
		}
		else if ( s1->nType == PAGECHANGE_LOG_TYPE ){	// 画面遷移
			if ( s1->data.page.nOldPage == s2->data.page.nOldPage &&
		 	 	 s1->data.page.nNewPage == s2->data.page.nNewPage ){
				return( 0 );
			}
			else{
				return( 1 );
			}
		}
		else if ( s1->nType == MACROEXEC_LOG_TYPE ){	// マクロ
			// todo 2. シートが設定されている場合、シートページ考慮して比較する
			if ( s1->data.macro.nPage    == s2->data.macro.nPage    &&
		 		 s1->data.macro.nSheetNo == s2->data.macro.nSheetNo &&				// todo 2.Sheet比較条件追加
		 		 s1->data.macro.nID      == s2->data.macro.nID      &&
		 	 	 s1->data.macro.nEventNo == s2->data.macro.nEventNo ){
				return( 0 );
			}
			else{
				return( 1 );
			}
		}
		/*[NSV720]操作ログ強化 2008.2.29 >>*/
		else if ( s1->nType == ADDRESS_LOG_TYPE ){	// アドレス
		 	if ( s1->data.address.nID      == s2->data.address.nID      &&
		 	 	 s1->data.address.nEventNo == s2->data.address.nEventNo ){
				return( 0 );
			}
			else{
				return( 1 );
			}
		}
		/*todo 1. [NSV820] デバイスデータ転送*/
		else if ( s1->nType == DEVTRANS_LOG_TYPE ){	// デバイスデータ転送
		 	if ( s1->data.transfer.nGroupNo		== s2->data.transfer.nGroupNo	&&
		 	 	 s1->data.transfer.nItemNo 		== s2->data.transfer.nItemNo 	&&
		 	 	 s1->data.transfer.nCommErrorNo == s2->data.transfer.nCommErrorNo ){
				return( 0 );
			}
			else{
				return( 1 );
			}
		}
	}
	return( 1 );
}

/////////////////////////////////////////////////////////////////////
// 機能   : 発生回数を比較
// 
// 返り値 :  0 - 発生回数が同じ
//           1 - データ１よりデータ２の方が回数が多い
//          -1 - データ１よりデータ２の方が回数が少ない
// 
extern "C" {
static int CompOpeCnt(const void *arg1,const void *arg2)
{
	ASSERT(arg1 != NULL);
	ASSERT(arg2 != NULL);

	SORT_OPE *s1;
	SORT_OPE *s2;
	s1 = (SORT_OPE *)arg1;
	s2 = (SORT_OPE *)arg2;
	if((ULONG)s2->nCnt > (ULONG)s1->nCnt) return 1;
	if((ULONG)s2->nCnt < (ULONG)s1->nCnt) return -1;
	return 0;
}
}

/////////////////////////////////////////////////////////////////////
// 機能   : ページ＋IDを比較
// 
// 返り値 :  0 - ページ＋IDが同じ
//           1 - データ１よりデータ２の方がページ＋IDが小さい
//          -1 - データ１よりデータ２の方がページ＋IDが大きい
// 
extern "C" {
static int CompOpeMes(const void *arg1,const void *arg2)
{
	ASSERT(arg1 != NULL);
	ASSERT(arg2 != NULL);

	OPE_MES *s1;
	OPE_MES *s2;
	s1 = (OPE_MES *)arg1;
	s2 = (OPE_MES *)arg2;
	if((ULONG)(s2->nPage * 10000 + s2->nID)  < (ULONG)(s1->nPage * 10000 + s1->nID)) return 1;
	if((ULONG)(s2->nPage * 10000 + s2->nID)  > (ULONG)(s1->nPage * 10000 + s1->nID)) return -1;
	return 0;
}
}

/////////////////////////////////////////////////////////////////////
// 機能   : IDを比較
// 
// 返り値 :  0 - IDが同じ
//           1 - データ１よりデータ２の方がIDが小さい
//          -1 - データ１よりデータ２の方がIDが大きい
// 
extern "C" {
static int CompOpeSeek(const void *arg1,const void *arg2)
{
	ASSERT(arg1 != NULL);
	ASSERT(arg2 != NULL);

	OPE_SEEK *s1;
	OPE_SEEK *s2;
	s1 = (OPE_SEEK *)arg1;
	s2 = (OPE_SEEK *)arg2;
	if((ULONG)(s2->nID)  < (ULONG)(s1->nID)) return 1;
	if((ULONG)(s2->nID)  > (ULONG)(s1->nID)) return -1;
	return 0;
}
}

/////////////////////////////////////////////////////////////////////
// 機能   : イベントメッセージ文字列取得
// 
// 返り値 : 0 - 終了
// 
// 備考   : 2000.11.30追加（INTACOREで使用している文字列と合わせた）
// 
static int GetEventMes( short nEvt, char *cMes )
{
	ASSERT(cMes != NULL);
	TCHAR	szMes[64];
	if ( nEvt < 0 || nEvt > 32 ){
		cMes[0] = 0x00;
	} else {
		LoadString( pprgGlobal->getresourceinstance(), IDS_MACRO_ERREVENT0+nEvt, szMes, sizeof(szMes)/sizeof(TCHAR) );
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szMes,
							-1, (LPSTR)cMes, 64, NULL, NULL);
	}
	return( 0 );
}


// MODULE   : ReadOpeLogFileAll
// ABSTRACT : ユーザ操作ログファイルの読込処理
// FUNCTION : I : pOpemes		ソート済みページNo、部品ID
//          : I : nOpemesMax	読み出し対象最大個数
//          : I : nLang			言語種別
//          : I : nMode         モード(0:発生順 1:頻度順)
//          : O : *pOpestring	メッセージ文字列/アドレス文字列
// NOTE     : 
// RETURN   : none
// CREATE   : 08-03-03
// UPDATE   : none
static int ReadOpeLogFileAll(OPE_MES * pOpemes, short nOpemesMax, u_int32 nLang, int nMode, OPE_STRING * pOpestring )
{
	char * pProject;
	FILE * fp = NULL;
	int nSize = 0;
	int nMaxSize = 0;

	pProject = NULL;
	
	char szFileName[MAX_PATH];
	TCHAR szDevice[128];
	int		i;
	int		j;
	WORD	nMax;
	WORD	nSwitch;
	int		nFindFlag = 0;

//	PANEL_OPELOG_HEAD *		pOpelogHead;
//	PANEL_OPELOG_MESSAGE *	pOpelogMessage;
//	char *	pOpelogMessageStr;

	PANEL_USER_DLL pudData;
	WORD	nType = 1;

	PANEL_OPELOG_HEAD	   OpelogHead;
	PANEL_OPELOG_MESSAGE   OpelogMessage;
	TCHAR				   szOpelogStringU[128];
	char				   szOpelogString[128];
	ADDRESS_NUM				anWork;

	short					nStringLength;
	short					nStringSum;

	short 					nPageOld;
	short 					nPage;
	short 					nIDOld;
	short					nID;
	short					nIndex;

	OPE_MES					*pOpemesWork;
	short					nOpeseekMax = 0;
	OPE_SEEK				Opeseek[1024];
	OPE_SEEK				OpeseekWork;
	char					szMessage[128];
	char					szAddress[128];

	short					nStringCut = 0;

	void *					pSearchPoint;

	short					nSeekPoint;

	if( nMode == 0 ){
		/*発生順*/
		if( wincmn->getcResolution() == 'Q' ){
			/*NS5*/
			nStringCut = 19;
		}
		else if( wincmn->getcResolution() == 'V' ){
			/*NS8/10*/
			nStringCut = 47;
		}else{
			/*NS12*/
//			nStringCut = 32;
			nStringCut = 30;/*CB76 2008.4.21*/
		}
	}else{
		/*頻度順*/
		if( wincmn->getcResolution() == 'Q' ){
			/*NS5*/
			nStringCut = 21;
		}
		else if( wincmn->getcResolution() == 'V' ){
			/*NS8/10*/
			nStringCut = 61;
		}else{
			/*NS12*/
			nStringCut = 32;
		}
	}

	pudData.setprwGlobal(pprgGlobal->getrunwindow());
	pudData.setprgGlobal(pprgGlobal);
	
	pOpemesWork = pOpemes;

	i = 0;
	fp = NULL;
	
	nPageOld = -2;
	nIDOld = -1;

	while( i < nOpemesMax ){

		nPage = pOpemesWork->nPage;
		nID = pOpemesWork->nID;
		nIndex = pOpemesWork->nIndex;

		if( nPage != nPageOld ){
			if( fp != NULL ){
				fclose(fp);
			}

			nOpeseekMax = 0;

			if( nPage == -1 ){
				strcpy(szFileName, OPELOGCFG_PROJECT_PATH );
			}else{
				if( nPage >= 0x1000 ){
					sprintf(szFileName, OPELOGCFG_SHEET_PATH, nPage );
				}else{
					sprintf(szFileName, OPELOGCFG_SCREEN_PATH, nPage );
				}
			}
			fp = fopen(szFileName, "rb");
			if( fp == NULL ){
//printf("fp = NULL\n");
				strcpy( szMessage, "" );
				strcpy( szAddress, "" );
				strcpy( pOpestring[nIndex].cMessage, szMessage );
				strcpy( pOpestring[nIndex].cAddress, szAddress );
				nPageOld = pOpemesWork->nPage;
				nIDOld = pOpemesWork->nID;
				i++;
				pOpemesWork++;
				continue;
			}
			fseek( fp, 0, SEEK_END);
			nMaxSize = (int)ftell( fp );

			/*サイズチェック2008.3.17*/
			if( nMaxSize < OPELOG_HEAD_STRUCT_LEN + OPELOG_MESSAGE_STRUCT_LEN + OPELOG_MESSAGE_LEN ){
//printf("SKIP nMaxSize = %d\n", nMaxSize);
				strcpy( szMessage, "" );
				strcpy( szAddress, "" );
				strcpy( pOpestring[nIndex].cMessage, szMessage );
				strcpy( pOpestring[nIndex].cAddress, szAddress );
				nPageOld = pOpemesWork->nPage;
				nIDOld = pOpemesWork->nID;
				i++;
				pOpemesWork++;
				continue;
			}
			/*シーク情報蓄積（１ファイル単位で使い捨て）*/
			fseek( fp, 0, SEEK_SET);
			fread( &OpelogHead, OPELOG_HEAD_STRUCT_LEN, 1, fp);

#ifdef CPU_BIGEND
			chg_PANEL_OPELOG_HEAD(&OpelogHead);
#endif /*CPU_BIGEND*/
//			nSize = (int)ftell( fp );
			nMax = OpelogHead.wRegistNum;
			nSwitch = OpelogHead.wSwitchCount;

			/*0件チェック 2008.3.17*/
			if( nMax != 0 ){
				for( j = 0; j < nMax; j++ ){
					Opeseek[nOpeseekMax].nSeek = ftell( fp );

					fread( &OpelogMessage, OPELOG_MESSAGE_STRUCT_LEN, 1, fp);
#ifdef CPU_BIGEND
					chg_PANEL_OPELOG_MESSAGE( &OpelogMessage );
#endif /*CPU_BIGEND*/
					Opeseek[nOpeseekMax].nID = OpelogMessage.wMessageId;

					fseek( fp, OPELOG_MESSAGE_LEN * OpelogHead.wSwitchCount, SEEK_CUR);
					nOpeseekMax++;
				}

				qsort(Opeseek,nOpeseekMax,sizeof(OPE_SEEK),CompOpeSeek);
			}

//printf("nOpeseekMax = %d\n", nOpeseekMax);
		}

		/*前回と同じ場合は検索しない、前回値も同じなのでセットしない*/
		if( nPageOld == pOpemesWork->nPage && nIDOld == pOpemesWork->nID ){
			strcpy( pOpestring[nIndex].cMessage, szMessage );
			strcpy( pOpestring[nIndex].cAddress, szAddress );
			i++;
			pOpemesWork++;
			continue;
		}

		/*シーク情報なし？*/
		if( nOpeseekMax == 0 ){
//printf("SKIP nOpeseekMax = 0\n");
			strcpy( szMessage, "" );
			strcpy( szAddress, "" );
			strcpy( pOpestring[nIndex].cMessage, szMessage );
			strcpy( pOpestring[nIndex].cAddress, szAddress );
			nPageOld = pOpemesWork->nPage;
			nIDOld = pOpemesWork->nID;
			i++;
			pOpemesWork++;
			continue;
		}

		/*シーク情報検索*/
		OpeseekWork.nID = pOpemesWork->nID;
		OpeseekWork.nSeek = 0;		 

		pSearchPoint = bsearch((const void *)&OpeseekWork, Opeseek, nOpeseekMax, sizeof(OPE_SEEK), CompOpeSeek);

		/*見つからない場合は次へ*/

		if( pSearchPoint == NULL ){
//printf("SKIP pSearchPoint = NULL\n");
			strcpy( szMessage, "" );
			strcpy( szAddress, "" );
			strcpy( pOpestring[nIndex].cMessage, szMessage );
			strcpy( pOpestring[nIndex].cAddress, szAddress );
			nPageOld = pOpemesWork->nPage;
			nIDOld = pOpemesWork->nID;
			i++;
			pOpemesWork++;
			continue;
		}

		nSeekPoint = ((BYTE*)pSearchPoint - (BYTE*)&Opeseek[0].nID)/sizeof(OPE_SEEK);

		/*シーク情報より直接シーク*/
		fseek( fp, Opeseek[nSeekPoint].nSeek, SEEK_SET);


		/*ファイル読み出し*/
		fread( &OpelogMessage, OPELOG_MESSAGE_STRUCT_LEN, 1, fp);
//		nSize = (int)ftell( fp );
#ifdef CPU_BIGEND
		chg_PANEL_OPELOG_MESSAGE( &OpelogMessage );
#endif /*CPU_BIGEND*/

		fseek( fp, OPELOG_MESSAGE_LEN * nLang, SEEK_CUR);
		fread( szOpelogStringU, OPELOG_MESSAGE_LEN, 1, fp);
		szOpelogStringU[OPELOG_MESSAGE_LEN/2] = NULL;

//		nSize = (int)ftell( fp );
#ifdef CPU_BIGEND
		chg_PANEL_OPELOG_STRING( &szOpelogStringU );
#endif /*CPU_BIGEND*/

		nStringSum = 0;
				
		for( j = 0; j < OPELOG_MESSAGE_LEN/2; j++ ){
			if( szOpelogStringU[j] != NULL ){
				nStringLength = GetTcharCntW(&szOpelogStringU[j]);
				if( nStringSum + nStringLength <= nStringCut ){
					nStringSum+=nStringLength;
				}else{
					szOpelogStringU[j] = NULL;
					break;
				}
			}
		}
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szOpelogStringU,
							-1, (LPSTR)szOpelogString, 128, NULL, NULL);
		//Message				
		strcpy( szMessage, szOpelogString );
		if( nPage == -1 ){
//			if( pOpelogMessage->wType == 1 ){
			if( OpelogMessage.wType == 1 ){

				memset( &anWork, 0x00, sizeof(anWork));
				cpy_ADDRESS_NUM(&anWork, (char*)&OpelogMessage + 6);
				IPSSChgEndianAdr( (ADDRESS_NUM*)&anWork );
				if( IPSSIsLocalDevice( NULL, &anWork ) ){
					PNLLDStringFromLDStruct((void*)&pudData, &anWork.data.localdevDev, szDevice, nType );
				}else{
//					IPSSChangeDeviceString((void*)&pudData,&anWork, szDevice);
					IPSSChangeDeviceString((void*)&pudData,&anWork, szDevice,sizeof(szDevice));
				}
//				WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, szDevice, -1, szAddress, 17, NULL, NULL );
				WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, szDevice, -1, szAddress, 128, NULL, NULL );/*CB70 2008.4.21*/
			}else{
				strcpy( szAddress, "" );
			}

		}else{
			//Host+Address
			strcpy( szAddress, "" );
		}
		strcpy( pOpestring[nIndex].cMessage, szMessage );
		strcpy( pOpestring[nIndex].cAddress, szAddress );
		nPageOld = pOpemesWork->nPage;
		nIDOld = pOpemesWork->nID;
		i++;
		pOpemesWork++;
//printf("Normal end\n");
	}
	if( fp != NULL ){
		fclose(fp);
	}
	return 0;
}

#if 0

// MODULE   : ReadOpeLogFile
// ABSTRACT : ユーザ操作ログファイルの読込処理
// FUNCTION : I : pprgGlobal	PANEL_RUN_GLOBALのポインタ
//          : I : nPage			ページNo（-1:プロジェクト、-1以外:画面）
//          : I : nID			部品ID
//          : I : nLang			言語種別
//          : O : *szMessage	メッセージ文字列
//          : O : *szAddress	アドレス文字列
// NOTE     : 
// RETURN   : none
// CREATE   : 08-03-03
// UPDATE   : none
static int ReadOpeLogFile(int nPage, int nID, u_int32 nLang, char * szMessage, short nMessageMax, char * szAddress )
{
	char * pProject;
	FILE * fp = NULL;
	int nSize = 0;
	int nMaxSize = 0;

	pProject = NULL;
	
	char szFileName[MAX_PATH];
	TCHAR szDevice[128];
	int		i;
	int		j;
	WORD	nMax;
	WORD	nSwitch;
	int		nFindFlag = 0;

	PANEL_OPELOG_HEAD *		pOpelogHead;
	PANEL_OPELOG_MESSAGE *	pOpelogMessage;
	char *	pOpelogMessageStr;

	PANEL_USER_DLL pudData;
	WORD	nType = 1;

	PANEL_OPELOG_HEAD	   OpelogHead;
	PANEL_OPELOG_MESSAGE   OpelogMessage;
	TCHAR				   szOpelogStringU[128];
	char				   szOpelogString[128];
	ADDRESS_NUM				anWork;

	short					nStringLength;
	short					nStringSum;

	pudData.setprwGlobal(pprgGlobal->getrunwindow());
	pudData.setprgGlobal(pprgGlobal);
	
	if( nPage == -1 ){
		strcpy(szFileName, OPELOGCFG_PROJECT_PATH );

		fp = fopen(szFileName, "rb");

		if( fp != NULL ){
			fseek( fp, 0, SEEK_END);
			nMaxSize = (int)ftell( fp );

			/*サイズチェック2008.3.17*/
			if( nMaxSize < OPELOG_HEAD_STRUCT_LEN + OPELOG_MESSAGE_STRUCT_LEN + OPELOG_MESSAGE_LEN ){
				strcpy( szMessage, "" );
				strcpy( szAddress, "" );
				return 0;
			}

			pProject = (char*)malloc(nMaxSize);
			
			if( pProject != NULL ){
				fseek( fp, 0, SEEK_SET);
				 
				fread( pProject, nMaxSize, 1, fp);

				fclose(fp);

				pOpelogHead = (PANEL_OPELOG_HEAD *)pProject;
			
#ifdef CPU_BIGEND
				chg_PANEL_OPELOG_HEAD(pOpelogHead);
#endif /*CPU_BIGEND*/

				nMax = pOpelogHead->wRegistNum;
				nSwitch = pOpelogHead->wSwitchCount;

				nFindFlag = 0;

				/*0件チェック 2008.3.17*/
				if( nMax != 0 ){
					/*サイズチェック2008.3.17*/
					if( nMaxSize != OPELOG_HEAD_STRUCT_LEN + (OPELOG_MESSAGE_STRUCT_LEN + OPELOG_MESSAGE_LEN * nSwitch) * nMax ){
						strcpy( szMessage, "" );
						strcpy( szAddress, "" );
						return 0;
					}

					for( i = 0; i < nMax; i++ ){
						pOpelogMessage = 	(PANEL_OPELOG_MESSAGE*)(pProject + 
											OPELOG_HEAD_STRUCT_LEN + 
											(OPELOG_MESSAGE_STRUCT_LEN + OPELOG_MESSAGE_LEN * nSwitch ) * i);
					
#ifdef CPU_BIGEND
						chg_PANEL_OPELOG_MESSAGE( pOpelogMessage );
#endif /*CPU_BIGEND*/

						pOpelogMessageStr = (char*)pOpelogMessage + OPELOG_MESSAGE_STRUCT_LEN +
											OPELOG_MESSAGE_LEN * nLang;
						if( nID == pOpelogMessage->wMessageId ){
#ifdef CPU_BIGEND
							chg_PANEL_OPELOG_STRING( pOpelogMessageStr );
#endif /*CPU_BIGEND*/
							memcpy(szOpelogStringU, pOpelogMessageStr, OPELOG_MESSAGE_LEN);
							szOpelogStringU[OPELOG_MESSAGE_LEN/2] = NULL;

							nStringSum = 0;
							
							for( j = 0; j < OPELOG_MESSAGE_LEN/2; j++ ){
								if( szOpelogStringU[j] != NULL ){
									nStringLength = GetTcharCntW(&szOpelogStringU[j]);
									if( nStringSum + nStringLength <= nMessageMax ){
										nStringSum+=nStringLength;
									}else{
										szOpelogStringU[j] = NULL;
										break;
									}
								}
							}
							//Message				
							WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szOpelogStringU,
												-1, (LPSTR)szOpelogString, 128, NULL, NULL);
							strcpy( szMessage, szOpelogString );
							//Host+Address
							//Address True/False?	
							if( pOpelogMessage->wType == 1 ){
								memset( &anWork, 0x00, sizeof(anWork));
								cpy_ADDRESS_NUM(&anWork, (char*)pOpelogMessage + 6);
								IPSSChgEndianAdr( (ADDRESS_NUM*)&anWork );
								if( IPSSIsLocalDevice( NULL, anWork.nType ) ){
									PNLLDStringFromLDStruct((void*)&pudData, &anWork.data.localdevDev, szDevice, nType );
								}else{
									IPSSChangeDeviceString((void*)&pudData,&anWork, szDevice,sizeof(szDevice));
								}
								WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, szDevice, -1, szAddress, 17, NULL, NULL );
							}else{
								strcpy( szAddress, "" );
							}
							nFindFlag = 1;
							break;
						}
					}
				}
			}
			free( pProject );
		}
		if( nFindFlag == 0 ){
			strcpy( szMessage, "" );
			strcpy( szAddress, "" );
		}
	}else{
		if( nPage >= 0x1000 ){
			sprintf(szFileName, OPELOGCFG_SHEET_PATH, nPage );
		}else{
			sprintf(szFileName, OPELOGCFG_SCREEN_PATH, nPage );
		}

		fp = fopen(szFileName, "rb");

		if( fp != NULL ){
			fseek( fp, 0, SEEK_END);
			nMaxSize = (int)ftell( fp );

			/*サイズチェック2008.3.17*/
			if( nMaxSize < OPELOG_HEAD_STRUCT_LEN + OPELOG_MESSAGE_STRUCT_LEN + OPELOG_MESSAGE_LEN ){
				strcpy( szMessage, "" );
				strcpy( szAddress, "" );
				return 0;
			}

			fseek( fp, 0, SEEK_SET);

			fread( &OpelogHead, OPELOG_HEAD_STRUCT_LEN, 1, fp);

			nSize = (int)ftell( fp );

#ifdef CPU_BIGEND
			chg_PANEL_OPELOG_HEAD(&OpelogHead);
#endif /*CPU_BIGEND*/

			nMax = OpelogHead.wRegistNum;
			nSwitch = OpelogHead.wSwitchCount;

			nFindFlag = 0;

			/*0件チェック 2008.3.17*/
			if( nMax != 0 ){
				/*サイズチェック2008.3.17*/
				if( nMaxSize != OPELOG_HEAD_STRUCT_LEN + (OPELOG_MESSAGE_STRUCT_LEN + OPELOG_MESSAGE_LEN * nSwitch) * nMax ){
					strcpy( szMessage, "" );
					strcpy( szAddress, "" );
					return 0;
				}

				for( i = 0; i < nMax; i++ ){
					fread( &OpelogMessage, OPELOG_MESSAGE_STRUCT_LEN, 1, fp);
					nSize = (int)ftell( fp );
#ifdef CPU_BIGEND
					chg_PANEL_OPELOG_MESSAGE( &OpelogMessage );
#endif /*CPU_BIGEND*/
					if( nID == OpelogMessage.wMessageId ){
						fseek( fp, OPELOG_MESSAGE_LEN * nLang, SEEK_CUR);
						fread( szOpelogStringU, OPELOG_MESSAGE_LEN, 1, fp);
						szOpelogStringU[OPELOG_MESSAGE_LEN/2] = NULL;

						nSize = (int)ftell( fp );
#ifdef CPU_BIGEND
						chg_PANEL_OPELOG_STRING( &szOpelogStringU );
#endif /*CPU_BIGEND*/
						nStringSum = 0;
						
						for( j = 0; j < OPELOG_MESSAGE_LEN/2; j++ ){
							if( szOpelogStringU[j] != NULL ){
								nStringLength = GetTcharCntW(&szOpelogStringU[j]);
								if( nStringSum + nStringLength <= nMessageMax ){
									nStringSum+=nStringLength;
								}else{
									szOpelogStringU[j] = NULL;
									break;
								}
							}
						}
						WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szOpelogStringU,
											-1, (LPSTR)szOpelogString, 128, NULL, NULL);
						//Message				
						strcpy( szMessage, szOpelogString );
						//Host+Address
						strcpy( szAddress, "" );
						nFindFlag = 1;
						break;
					}else{
						fseek( fp, OPELOG_MESSAGE_LEN * OpelogHead.wSwitchCount, SEEK_CUR);
						nSize = (int)ftell( fp );
					}
				}
			}
			fclose(fp);
		}
		if( nFindFlag == 0 ){
			strcpy( szMessage, "" );
			strcpy( szAddress, "" );
		}
	}
	return 0;
}

#endif

// ==========================================================================
/**
* MakOpeTxtの説明 \n
* 操作ログ用リストファイル作成処理 \n
* $Lから操作・画面遷移・マクロ実行の履歴情報を取り出して書き出す\n
* Ver5:QVGA画面用に専用のデータを書き出すようにする\n
* 
* @param	short	*nMode			I:履歴種別(0=発生順、1=頻度順)\n
* @param	char	*pFileName		I:履歴表示リスト部品用ファイル名 \n
*
* @return	long\n
*					-1:	メモリ不足\n
*					-2:	履歴ﾌｧｲﾙ作成失敗\n
*					 0:	履歴ﾘｽﾄﾌｧｲﾙ作成完了or履歴無し
* @todo 1. 2008/12/25 [NSV820] デバイスデータ転送用種別追加
* @todo 2. 2016.03.10 [APT15-021] 操作ログ機能改善対応（シート上部品を区別する）
*
*/
// ==========================================================================
long MakOpeTxt( short nMode, char *pFileName, void * pprgGlobalData )
{
	ULONG	lTopAdd;
	ULONG	lSize;
	ULONG	lNowAdd;
	ULONG	lReadSize;
	LONG	lDatCnt;
	ULONG	i,j;
	short	nNo;
	short	nEvt;
	short	nret;
	PANEL_OPELOG_LOGHEADER	OPE_head;
	PANEL_OPELOG_ITEM		*OPE_log;
	FILE	*fp;
	FILE	*fp2;
	struct tm *gmt;
	char					cOpeLog0[MAX_PATH];
	char					cOpeLog1[MAX_PATH];
	char					cOpeLogF0[MAX_PATH];/*[NSV720]2008.2.15*/
	char					cOpeLogF1[MAX_PATH];/*[NSV720]2008.2.15*/
	char					cEvent[32];

	SORT_OPE				*pSrtOpe;

	TCHAR					szTemp[128];
	TCHAR					szTemp2[128];
	/*[NSV720]2008.2.8 >>*/

	char					cMessage[128];
	char					cMessage2[128];
	char					cAddress[128];
	char					cAddress2[128];
	char					cAddress3[128];

	u_int32			nLang=0;			// システム言語

	PANEL_USER_DLL	pudData;
	WORD			wVersion;
	WORD			wCheckVersion;

	char * pTemp;
	char					cFormat01[128];
	char					cFormat02[128];
	char					cFormat001[128];		// todo 2. [APT15-021]シート表示対応

	char					cFormat11[128];
	char					cFormat12[128];

	char					cFormat21[128];
	char					cFormat22[128];
	char					cFormat021[128];		// todo 2. [APT15-021]シート表示対応

	char					cFormat31[128];
	char					cFormat32[128];

	char					cFormat41[128]="";		// todo 1.[NSV820]ﾃﾞﾊﾞｲｽﾃﾞｰﾀ用ﾌｫｰﾏｯﾄ用ﾜｰｸ変数定義
	char					cFormat42[128]="";		// todo 1.[NSV820]ﾃﾞﾊﾞｲｽﾃﾞｰﾀ用ﾌｫｰﾏｯﾄ用ﾜｰｸ変数定義

	int						nOpemesMax = 0;
	OPE_MES					Opemes[1024];

	OPE_STRING				cStringAll[1024];

	int 					nDispPage = 0;		// todo 2.  [APT15-021] 画面番号ワーク
#ifdef CHK_TIM2
#if 0
{
	time_t			tTime;
	u_int32			tTick;
	_os_getime( &tTime, &tTick );
	tTick &= 0x0000FFFF;
	printf( "Start MakOpeTxt2 (%ld.%03ld)\n", tTime%100000, tTick );
}
#endif
{
	time_t			tTime;
	u_int32			tTick;
	clock_t			tClock;
	
	tClock = clock();

	printf( "Start MakOpeTxt(%ld)\n", tClock / (CLOCKS_PER_SEC / 1000) );
}
#endif // CHK_TIM2
	/*[NSV720]2008.2.8 <<*/

	/*[NSV720] 2008.2.22*/
	if( pprgGlobal == NULL ){
		if( pprgGlobalData != NULL ){
			pprgGlobal = (PPANEL_RUN_GLOBAL)pprgGlobalData;
		}
	}
	/*[NSV720] 2008.2.15*/

	/*CB84 2008.4.21*/
	nLang = (u_int32)pprgGlobal->getlanguage();

	//[NSV720]プロジェクトバージョン取得 2008.2.8
	memset(&pudData,0,sizeof(pudData));
	pudData.setprgGlobal( pprgGlobal );

	/// IPPのプロジェクトバージョン取得
	wVersion = IPSSGetProjectVersion( &pudData );/*2008.5.19*/

	/* ファイル名設定 */
	if ( pFileName == NULL ){
		strcpy( cOpeLog0, OPELOG_WKFILE0 );
		strcpy( cOpeLog1, OPELOG_WKFILE1 );
		/*[NSV720] 2008.2.15*/
		if( wincmn->getcResolution() == 'Q' || wincmn->getcResolution() == 'V' ){
			strcpy( cOpeLogF0, OPELOG_WKFILE00 );
			strcpy( cOpeLogF1, OPELOG_WKFILE11 );
		}
	} else {
		if ( nMode == 0 )
			strcpy( cOpeLog0, pFileName );
		else
			strcpy( cOpeLog1, pFileName );
	}

	// 操作／画面表示履歴ヘッダー情報を取得する
	PNLInfoSRAM_L(NULL,LOPRE_LOG_NO, (ULONG *)&lTopAdd, &lSize, 0);
	VLA_EvntRead ( SMEM_OM_L,lTopAdd, (sizeof(PANEL_OPELOG_LOGHEADER)/2),(PSHORT)&OPE_head);
	TRACE1(("OPELOG : "
			"TopAdd=%ld, Ver = %ld, lSize[0]=%ld, lSize[1]=%ld, Flg=%d\n",
			lTopAdd, OPE_head.wVersion,
			OPE_head.lSize[0], OPE_head.lSize[1], OPE_head.wFlag));
	if ( OPE_head.lSize[0]<=0 ){
		unlink( cOpeLog0 );
		unlink( cOpeLog1 );
		/*[NSV720] 2008.2.15*/

		if( wincmn->getcResolution() == 'Q' || wincmn->getcResolution() == 'V' ){
			unlink( cOpeLogF0 );
			unlink( cOpeLogF1 );
		}	
		return( 0 );
	}
	OPE_log = (PANEL_OPELOG_ITEM *)malloc( sizeof(PANEL_OPELOG_ITEM) * OPE_head.lSize[0] );
	TRACE1(("alloc OPE_log=%08X\n", OPE_log));
	if ( OPE_log == NULL ) return( -1 );


	// ＄Ｌから操作／画面表示履歴を取出す
	//   wFlag : 0=データは折り返してない 1=折り返している
	/* データが不正 */
	if( wVersion >= OPELOG_VERSION_V72 ){/*[NSV720]*/
		wCheckVersion = OPELOG_VERSION_V72;
	}else{
		wCheckVersion = OPELOG_VERSION;
	}
	if ( OPE_head.wVersion != wCheckVersion ){
		lDatCnt = 0;
	}
	/* リングしていない (下位１ビットでチェック 2000.10.02)*/
	else if ( (OPE_head.wFlag & 0x00000001) == 0 ){
		lDatCnt   = (long)OPE_head.lSize[0];
		if ( lDatCnt < 0 ) lDatCnt = 0;
		lNowAdd   = lTopAdd + ( sizeof(PANEL_OPELOG_LOGHEADER) / 2 );
		lReadSize = (OPE_head.lSize[0] * sizeof(PANEL_OPELOG_ITEM) ) / 2;
		TRACE1(("VLA_EvntRead Addr=%ld, Size=%ld\n", lNowAdd, lReadSize));
		VLA_EvntRead ( SMEM_OM_L, lNowAdd, lReadSize, (PSHORT)OPE_log );
	}
	/* リングしているが最古のデータは０（先頭）にある */
	else if ( (OPE_head.lSize[1]+1) == OPE_head.lSize[0] ){
		lDatCnt   = OPE_head.lSize[0];
		lNowAdd   = lTopAdd + ( sizeof(PANEL_OPELOG_LOGHEADER) / 2 );
		lReadSize = (OPE_head.lSize[0] * sizeof(PANEL_OPELOG_ITEM) ) / 2;
		VLA_EvntRead ( SMEM_OM_L, lNowAdd, lReadSize, (PSHORT)OPE_log );
	}
	/* リングしていて最古のデータが途中にある */
	else{
		/* 最古から最後までのデータ（古い側）を読み込む */
		lDatCnt   = OPE_head.lSize[0] - (OPE_head.lSize[1]+1);
		lNowAdd   = lTopAdd + ( sizeof(PANEL_OPELOG_LOGHEADER)
					 + sizeof(PANEL_OPELOG_ITEM) * (OPE_head.lSize[1]+1) ) / 2;
		lReadSize = ( lDatCnt * sizeof(PANEL_OPELOG_ITEM) ) / 2;
		VLA_EvntRead ( SMEM_OM_L, lNowAdd, lReadSize, (PSHORT)OPE_log );
		/* 先頭から最新までのデータ（新しい側）を読み込む */
		lNowAdd   = lTopAdd + (sizeof(PANEL_OPELOG_LOGHEADER) / 2);
		lReadSize = ((OPE_head.lSize[1]+1) * sizeof(PANEL_OPELOG_ITEM) ) / 2;
		VLA_EvntRead ( SMEM_OM_L, lNowAdd, lReadSize, (PSHORT)&OPE_log[lDatCnt] );
		lDatCnt   = OPE_head.lSize[0];
	}
	// モードにより発生順または頻度順でファイル作成
	if ( nMode == 0 ){
		///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		// 発生順でファイル作成
		TRACE1(("open /r0/opelog0.lst\n"));
		fp = fopen ( cOpeLog0, "w" );
		if ( fp == NULL ) return( -2 );
		if( wincmn->getcResolution() == 'Q' || wincmn->getcResolution() == 'V' ){
			fp2 = fopen ( cOpeLogF0, "w" );
			if ( fp2 == NULL ) return( -2 );
		}
		/*種別0*/
		if( wincmn->getcResolution() == 'Q' ){
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_00, szTemp, 128 );
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_200, szTemp2, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat01, 128, NULL, NULL);
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp2,
								-1, (LPSTR)cFormat02, 128, NULL, NULL);
			// todo 2. [APT15-021]シート表示対応
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_000, szTemp, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat001, 128, NULL, NULL);
		}
		else if( wincmn->getcResolution() == 'V' ){
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_100, szTemp, 128 );
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_200, szTemp2, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat01, 128, NULL, NULL);
//====================================================
// [NSV3 Porting] <to replace carrige return with line feed>
//====================================================
#ifdef _LINUX
			replaceRwithN(cFormat01);
#endif
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp2,
								-1, (LPSTR)cFormat02, 128, NULL, NULL);
			//========================================================================================
			//  [NSV3 Porting] :9768 fix
			//========================================================================================
			//NSV3 Porting : to replace carriage return with line feed bug : 9678
#ifdef _LINUX
			replaceRwithN(cFormat02);
#endif
			// todo 2. [APT15-021]シート表示対応
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_0100, szTemp, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat001, 128, NULL, NULL);
//====================================================
// [NSV3 Porting] <to replace carrige return with line feed>
//====================================================
#ifdef _LINUX
			replaceRwithN(cFormat001);
#endif

		} else {
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_00, szTemp, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat01, 128, NULL, NULL);
//====================================================
// [NSV3 Porting] <to replace carrige return with line feed>
//====================================================
#ifdef _LINUX
			replaceRwithN(cFormat01);
#endif
			// todo 2. [APT15-021]シート表示対応
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_000, szTemp, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat001, 128, NULL, NULL);
//====================================================
// [NSV3 Porting] <to replace carrige return with line feed>
//====================================================
#ifdef _LINUX
			replaceRwithN(cFormat001);
#endif
		}

		/*種別1*/
		if( wincmn->getcResolution() == 'Q' ){
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_01, szTemp, 128 );
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_201, szTemp2, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat11, 128, NULL, NULL);
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp2,
								-1, (LPSTR)cFormat12, 128, NULL, NULL);
		}
		else if( wincmn->getcResolution() == 'V' ){
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_101, szTemp, 128 );
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_201, szTemp2, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat11, 128, NULL, NULL);
//====================================================
// [NSV3 Porting] <to replace carrige return with line feed>
//====================================================
#ifdef _LINUX
			replaceRwithN(cFormat11);
#endif
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp2,
								-1, (LPSTR)cFormat12, 128, NULL, NULL);
			//NSV3 Porting : to replace carrige return with line feed bug : 9678
			replaceRwithN(cFormat12);

		} else {
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_01, szTemp, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat11, 128, NULL, NULL);
//====================================================
// [NSV3 Porting] <to replace carrige return with line feed>
//====================================================
#ifdef _LINUX
			replaceRwithN(cFormat11);
#endif
		}
		/*種別2*/
		if( wincmn->getcResolution() == 'Q' ){
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_02, szTemp, 128 );
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_202, szTemp2, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat21, 128, NULL, NULL);
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp2,
								-1, (LPSTR)cFormat22, 128, NULL, NULL);
			// todo 2. [APT15-021]シート表示対応
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_002, szTemp, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat021, 128, NULL, NULL);
		}
		else if( wincmn->getcResolution() == 'V' ){
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_102, szTemp, 128 );
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_202, szTemp2, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat21, 128, NULL, NULL);
//====================================================
// [NSV3 Porting] <to replace carrige return with line feed>
//====================================================
#ifdef _LINUX
			replaceRwithN(cFormat21);
#endif
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp2,
								-1, (LPSTR)cFormat22, 128, NULL, NULL);
//====================================================
// [NSV3 Porting] <to replace carrige return with line feed>
//====================================================
#ifdef _LINUX
			replaceRwithN(cFormat22);
#endif
			// todo 2. [APT15-021]シート表示対応
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_0102, szTemp, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat021, 128, NULL, NULL);
//====================================================
// [NSV3 Porting] <to replace carrige return with line feed>
//====================================================
#ifdef _LINUX
			replaceRwithN(cFormat021);
#endif

		} else {
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_02, szTemp, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat21, 128, NULL, NULL);
//====================================================
// [NSV3 Porting] <to replace carrige return with line feed>
//====================================================
#ifdef _LINUX
			replaceRwithN(cFormat21);
#endif
			// todo 2. [APT15-021]シート表示対応
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_002, szTemp, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat021, 128, NULL, NULL);
//====================================================
// [NSV3 Porting] <to replace carrige return with line feed>
//====================================================
#ifdef _LINUX
			replaceRwithN(cFormat021);
#endif
		}
		/*種別3*/
		if( wincmn->getcResolution() == 'Q' ){
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_03, szTemp, 128 );
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_203, szTemp2, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat31, 128, NULL, NULL);
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp2,
								-1, (LPSTR)cFormat32, 128, NULL, NULL);
		}
		else if( wincmn->getcResolution() == 'V' ){
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_103, szTemp, 128 );
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_203, szTemp2, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat31, 128, NULL, NULL);
//====================================================
// [NSV3 Porting] <to replace carrige return with line feed>
//====================================================
#ifdef _LINUX
			replaceRwithN(cFormat31);
#endif
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp2,
								-1, (LPSTR)cFormat32, 128, NULL, NULL);
//====================================================
// [NSV3 Porting] <to replace carrige return with line feed>
//====================================================
#ifdef _LINUX
			replaceRwithN(cFormat32);
#endif
		} else {
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_03, szTemp, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat31, 128, NULL, NULL);
//====================================================
// [NSV3 Porting] <to replace carrige return with line feed>
//====================================================
#ifdef _LINUX
			replaceRwithN(cFormat31);
#endif
		}
		/*todo 1. [NSV820] デバイスデータ用フォーマット種別4追加 */
		if( wincmn->getcResolution() == 'Q' ){
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_04, szTemp, 128 );
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_204, szTemp2, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat41, 128, NULL, NULL);
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp2,
								-1, (LPSTR)cFormat42, 128, NULL, NULL);
		}
		else if( wincmn->getcResolution() == 'V' ){
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_104, szTemp, 128 );
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_204, szTemp2, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat41, 128, NULL, NULL);
//====================================================
// [NSV3 Porting] <to replace carrige return with line feed>
//====================================================
#ifdef _LINUX
			replaceRwithN(cFormat41);
#endif
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp2,
								-1, (LPSTR)cFormat42, 128, NULL, NULL);
//====================================================
// [NSV3 Porting] <to replace carrige return with line feed>
//====================================================
#ifdef _LINUX
			replaceRwithN(cFormat42);
#endif
		} else {
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_04, szTemp, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat41, 128, NULL, NULL);
//====================================================
// [NSV3 Porting] <to replace carrige return with line feed>
//====================================================
#ifdef _LINUX
			replaceRwithN(cFormat41);
#endif
		}
		/*ファイル読み込み対象を蓄積*/
		nOpemesMax = 0;
		for( i=0 ; i<lDatCnt ; i++ ){
			if ( OPE_log[i].nType == 0 ){
				// todo 2. [APT15-021]ページとシート併用出力するように仕様変更
				if( OPE_log[i].data.operation.nSheetNo > 0 ) {
					Opemes[nOpemesMax].nPage = PNLGetSheetPage(OPE_log[i].data.operation.nSheetNo);
				} else {
					Opemes[nOpemesMax].nPage = OPE_log[i].data.operation.nPage;
				}
				Opemes[nOpemesMax].nID = OPE_log[i].data.operation.nID;
				Opemes[nOpemesMax].nIndex = i;
				nOpemesMax++;
			}else
			if ( OPE_log[i].nType == 3 ){
				Opemes[nOpemesMax].nPage = -1;
				Opemes[nOpemesMax].nID = OPE_log[i].data.address.nID;
				Opemes[nOpemesMax].nIndex = i;
				nOpemesMax++;
			}
			/// todo 1. [NSV820] デバイスデータ転送は、メッセージ設定できないため何もしない
		}
		qsort(Opemes,nOpemesMax,sizeof(OPE_MES),CompOpeMes);

#if 0
		for( i=0 ; i<10 ; i++ ){
			printf("i=%d nPage=%d, nID=%d, nIndex = %d\n", i, 	Opemes[i].nPage, 
																Opemes[i].nID,
																Opemes[i].nIndex );
		}
#endif
		memset( cStringAll, 0x00, sizeof(cStringAll));
		ReadOpeLogFileAll(Opemes, nOpemesMax, nLang, nMode, cStringAll );

		for( i=0 ; i<lDatCnt ; i++ ){
			gmt = gmtime( &OPE_log[i].fTime );
			/* インデックス番号異常の対策 2000.10.03 */
			if ( OPE_log[i].nType == ADDRESS_LOG_TYPE ){	// 種別がアドレスログ
				if ( OPE_log[i].data.address.nEventNo > MAX_MCRINDEX ){
					OPE_log[i].data.address.nEventNo = MAX_MCRINDEX;
				}
				nEvt = nEvtIdx[OPE_log[i].data.address.nEventNo];

				GetEventMes( nEvt, cEvent );
			} else if ( OPE_log[i].nType == DEVTRANS_LOG_TYPE ){	// todo 1. 種別がデバイスデータ転送
				if ( OPE_log[i].data.transfer.nCommErrorNo > MAX_MCRINDEX ){
					OPE_log[i].data.transfer.nCommErrorNo = MAX_MCRINDEX;
				}
				nEvt = nEvtIdx[OPE_log[i].data.transfer.nCommErrorNo];

				GetEventMes( nEvt, cEvent );
			}else{
				if ( OPE_log[i].data.operation.nEventNo > MAX_MCRINDEX ){
					OPE_log[i].data.operation.nEventNo = MAX_MCRINDEX;
				}
				nEvt = nEvtIdx[OPE_log[i].data.operation.nEventNo];

				GetEventMes( nEvt, cEvent );
			}
			TRACE1(("OPE_log[%d].nType=%d, nEvt=%d\n",
					i, OPE_log[i].nType, nEvt));
			/// 操作ログ
			if ( OPE_log[i].nType == OPERATION_LOG_TYPE ){
				/* 1 + 10(日) + 1 + 8(時) + 2 + 8(種別)[30] + 2 + 14(項目１)[46] + 2 + 14(項目２)[62] + 2 + 21(項目３)[85] + 2 */
				TRACE1(("<%d> %04d/%02d/%02d %02d:%02d:%02d  "
						"操作　　  ページ：%04d    部品ＩＤ：%04d  %-14s\n", i,
						gmt->tm_year + 1900, gmt->tm_mon + 1,
						gmt->tm_mday, gmt->tm_hour, gmt->tm_min, gmt->tm_sec,
						OPE_log[i].data.operation.nPage,
						OPE_log[i].data.operation.nID, cEvent));

				/* 小型版対応時にフォーマット変更 2001.03.09 T.Shimizu */
				/* NSV5:QVGAの場合は短いフォーマットに対応する */
				if( wincmn->getcResolution() == 'Q' ){
//					memset( cMessage, 0x00, sizeof(cMessage));
//					memset( cAddress, 0x00, sizeof(cAddress));

					/*[NSV720]メッセージ取得関数呼出 2008.2.15*/
//					ReadOpeLogFile(	OPE_log[i].data.operation.nPage,
//									OPE_log[i].data.operation.nID,
//									nLang, cMessage2, 19, cAddress );

					strcpy( cMessage2, cStringAll[i].cMessage);
					strcpy( cAddress, cStringAll[i].cAddress);

					// todo 2. [APT15-021]シート上の部品操作ログ表示と区別する（上に=='Q'の条件があるため、!='Q'になることは無いが、ロジック上問題なく、テスト工数が出ないため、修正は実施しない。）
					if( wincmn->getcResolution() != 'Q' && OPE_log[i].data.operation.nSheetNo > 0 ) {
						fprintf( fp, cFormat001,
								 gmt->tm_year%100, gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min,
								 OPE_log[i].data.operation.nPage, OPE_log[i].data.operation.nSheetNo-1, OPE_log[i].data.operation.nID,
								 OPE_log[i].data.operation.nEventNo);
					} else {
						fprintf( fp, cFormat01,
								 gmt->tm_year%100, gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min,
								 OPE_log[i].data.operation.nPage, OPE_log[i].data.operation.nID,
								 OPE_log[i].data.operation.nEventNo);
					}
					fprintf( fp2, cFormat02,
							 gmt->tm_year%100, gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min,
							 cMessage2);
				}
				else if( wincmn->getcResolution() == 'V' ){
//					memset( cMessage, 0x00, sizeof(cMessage));
//					memset( cAddress, 0x00, sizeof(cAddress));

					/*[NSV720]メッセージ取得関数呼出 2008.2.15*/
//					ReadOpeLogFile(	OPE_log[i].data.operation.nPage,
//									OPE_log[i].data.operation.nID,
//									nLang, cMessage2, 47, cAddress );

					strcpy( cMessage2, cStringAll[i].cMessage);
					strcpy( cAddress, cStringAll[i].cAddress);

					// todo 2. [APT15-021]シート上の部品操作ログ表示と区別する（上に=='V'の条件があるため、必ず!='Q'になるが、ロジック上問題なく、テスト工数が出ないため、修正は実施しない。）
					if(  wincmn->getcResolution() != 'Q' && OPE_log[i].data.operation.nSheetNo > 0 ) {
						fprintf( fp, cFormat001,
								 gmt->tm_year+1900, gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min, gmt->tm_sec,
								 OPE_log[i].data.operation.nPage, OPE_log[i].data.operation.nSheetNo-1, OPE_log[i].data.operation.nID, cEvent );
					} else {
						fprintf( fp, cFormat01,
								 gmt->tm_year+1900, gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min, gmt->tm_sec,
								 OPE_log[i].data.operation.nPage, OPE_log[i].data.operation.nID, cEvent );
					}
					fprintf( fp2, cFormat02,
							 gmt->tm_year+1900, gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min, gmt->tm_sec,
							 cMessage2 );
				} else {

//					memset( cMessage, 0x00, sizeof(cMessage));
//					memset( cAddress, 0x00, sizeof(cAddress));

					/*[NSV720]メッセージ取得関数呼出 2008.2.15*/
//					ReadOpeLogFile(	OPE_log[i].data.operation.nPage,
//									OPE_log[i].data.operation.nID,
//									nLang, cMessage2, 32, cAddress );

					strcpy( cMessage2, cStringAll[i].cMessage);
					strcpy( cAddress, cStringAll[i].cAddress);

					// todo 2. [APT15-021]シート上の部品操作ログ表示と区別する（上にelseの条件があるため、必ず!='Q'になるが、ロジック上問題なく、テスト工数が出ないため、修正は実施しない。）
					if(  wincmn->getcResolution() != 'Q' && OPE_log[i].data.operation.nSheetNo > 0 ) {
						fprintf( fp, cFormat001,
								 gmt->tm_year+1900, gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min, gmt->tm_sec,
								 cMessage2, OPE_log[i].data.operation.nPage, OPE_log[i].data.operation.nSheetNo-1, OPE_log[i].data.operation.nID, cEvent );
					} else {
						fprintf( fp, cFormat01,
								 gmt->tm_year+1900, gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min, gmt->tm_sec,
								 cMessage2, OPE_log[i].data.operation.nPage, OPE_log[i].data.operation.nID, cEvent);
					}
				}
			}
			/// 画面切替ログ
			else if ( OPE_log[i].nType == PAGECHANGE_LOG_TYPE ){
				/* 小型版対応時にフォーマット変更 2001.03.09 T.Shimizu */
				/* NSV5:QVGAの場合は短いフォーマットに対応する */
				if( wincmn->getcResolution() == 'Q' ){
					memset( cMessage, 0x00, sizeof(cMessage));

					fprintf( fp, cFormat11,
								gmt->tm_year%100, gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min,
								OPE_log[i].data.page.nOldPage, OPE_log[i].data.page.nNewPage );
					fprintf( fp2, cFormat12,
								gmt->tm_year%100, gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min,
								cMessage );
				}
				else if( wincmn->getcResolution() == 'V' ){
					memset( cMessage, 0x00, sizeof(cMessage));

					fprintf( fp, cFormat11,
								gmt->tm_year+1900, gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min, gmt->tm_sec,
								OPE_log[i].data.page.nOldPage, OPE_log[i].data.page.nNewPage );
					fprintf( fp2, cFormat12,
								gmt->tm_year+1900, gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min, gmt->tm_sec,
								cMessage );
				} else {
					memset( cMessage, 0x00, sizeof(cMessage));

					fprintf( fp, cFormat11,
								gmt->tm_year+1900, gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min, gmt->tm_sec,
								cMessage, OPE_log[i].data.page.nOldPage, OPE_log[i].data.page.nNewPage );
				}
			}
			/// マクロ実行ログ
			else if ( OPE_log[i].nType == MACROEXEC_LOG_TYPE ){
				/* 小型版対応時にフォーマット変更 2001.03.09 T.Shimizu */
				/* NSV5:QVGAの場合は短いフォーマットに対応する */
				if( wincmn->getcResolution() == 'Q' ){
					memset( cMessage, 0x00, sizeof(cMessage));

					// todo 2. [APT15-021]シート上の部品操作ログ表示と区別する（上に=='Q'の条件があるため、!='Q'になることは無いが、ロジック上問題なく、テスト工数が出ないため、修正は実施しない。）
					if(  wincmn->getcResolution() != 'Q' && OPE_log[i].data.macro.nSheetNo > 0 ) {
						fprintf( fp, cFormat021,
									gmt->tm_year%100, gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min,
									OPE_log[i].data.macro.nPage, OPE_log[i].data.macro.nSheetNo-1, OPE_log[i].data.macro.nID,
									OPE_log[i].data.operation.nEventNo);
					} else {
						fprintf( fp, cFormat21,
									gmt->tm_year%100, gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min,
									OPE_log[i].data.macro.nPage, OPE_log[i].data.macro.nID,
									OPE_log[i].data.operation.nEventNo);
					}
					fprintf( fp2, cFormat22,
								gmt->tm_year%100, gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min,
								cMessage);
				}
				else if( wincmn->getcResolution() == 'V' ){
					memset( cMessage, 0x00, sizeof(cMessage));

					// todo 2. [APT15-021]シート上の部品操作ログ表示と区別する（上に=='V'の条件があるため、必ず!='Q'になるが、ロジック上問題なく、テスト工数が出ないため、修正は実施しない。）
					if(  wincmn->getcResolution() != 'Q' && OPE_log[i].data.macro.nSheetNo > 0 ) {
						fprintf( fp, cFormat021,
									gmt->tm_year+1900, gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min, gmt->tm_sec,
									OPE_log[i].data.macro.nPage, OPE_log[i].data.macro.nSheetNo-1, OPE_log[i].data.macro.nID, cEvent );
					} else {
						fprintf( fp, cFormat21,
									gmt->tm_year+1900, gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min, gmt->tm_sec,
									OPE_log[i].data.macro.nPage, OPE_log[i].data.macro.nID, cEvent );
					}
					fprintf( fp2, cFormat22,
								gmt->tm_year+1900, gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min, gmt->tm_sec,
								cMessage );
				} else {
					memset( cMessage, 0x00, sizeof(cMessage));

					// todo 2. [APT15-021]シート上の部品操作ログ表示と区別する（上にelseの条件があるため、必ず!='Q'になるが、ロジック上問題なく、テスト工数が出ないため、修正は実施しない。）
					if(  wincmn->getcResolution() != 'Q' && OPE_log[i].data.macro.nSheetNo > 0 ) {
						fprintf( fp, cFormat021,
									gmt->tm_year+1900, gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min, gmt->tm_sec,
									cMessage, OPE_log[i].data.macro.nPage, OPE_log[i].data.macro.nSheetNo-1, OPE_log[i].data.macro.nID, cEvent );
					} else {
						fprintf( fp, cFormat21,
									gmt->tm_year+1900, gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min, gmt->tm_sec,
									cMessage, OPE_log[i].data.macro.nPage, OPE_log[i].data.macro.nID, cEvent );
					}
				}
			}
			/// アドレスログ
			else if ( OPE_log[i].nType == ADDRESS_LOG_TYPE ){
				/* 小型版対応時にフォーマット変更 2001.03.09 T.Shimizu */
				/* NSV5:QVGAの場合は短いフォーマットに対応する */
				if( wincmn->getcResolution() == 'Q' ){
//					memset( cMessage, 0x00, sizeof(cMessage));
//					memset( cAddress, 0x00, sizeof(cAddress));

					/*[NSV720]メッセージ取得関数呼出 2008.2.15*/
//					ReadOpeLogFile(-1, OPE_log[i].data.address.nID, nLang, cMessage2, 19, cAddress );

					strcpy( cMessage2, cStringAll[i].cMessage);
					strcpy( cAddress, cStringAll[i].cAddress);

//					memcpy(cAddress2, cAddress, 16 );
//					cAddress2[16] = NULL;

					pTemp = strtok(cAddress, ":\n" );
					if( pTemp != NULL ){
						strcpy(cAddress2, pTemp);
						pTemp = strtok(NULL, ":\n" );
						if( pTemp != NULL ){
							strcpy(cAddress3, pTemp);
						}else{
							strcpy(cAddress3, "");
						}
					}else{
						strcpy(cAddress2, "");
						strcpy(cAddress3, "");
					}
					cAddress2[4] = NULL;
					cAddress3[10] = NULL;

					strcpy(cAddress, cAddress2 );
					strcat(cAddress, ":" );
					strcat(cAddress, cAddress3 );

					fprintf( fp, cFormat31,
								gmt->tm_year%100, gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min,
//								cAddress2,
								cAddress,
								OPE_log[i].data.address.nEventNo);
					fprintf( fp2, cFormat32,
								gmt->tm_year%100, gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min,
								cMessage2);
				}
				else if( wincmn->getcResolution() == 'V' ){
//					memset( cMessage, 0x00, sizeof(cMessage));
//					memset( cAddress, 0x00, sizeof(cAddress));

					/*[NSV720]メッセージ取得関数呼出 2008.2.15*/
//					ReadOpeLogFile(-1, OPE_log[i].data.address.nID, nLang, cMessage2, 47, cAddress );

					strcpy( cMessage2, cStringAll[i].cMessage);
					strcpy( cAddress, cStringAll[i].cAddress);

					pTemp = strtok(cAddress, ":\n" );
					if( pTemp != NULL ){
						strcpy(cAddress2, pTemp);
						pTemp = strtok(NULL, ":\n" );
						if( pTemp != NULL ){
							strcpy(cAddress3, pTemp);
						}else{
							strcpy(cAddress3, "");
						}
					}else{
						strcpy(cAddress2, "");
						strcpy(cAddress3, "");
					}

					cAddress2[10] = NULL;
					cAddress3[12] = NULL;

					fprintf( fp, cFormat31,
								gmt->tm_year+1900, gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min, gmt->tm_sec,
								cAddress2, cAddress3, cEvent );
					fprintf( fp2, cFormat32,
								gmt->tm_year+1900, gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min, gmt->tm_sec,
								cMessage2 );
				} else {
//					memset( cMessage, 0x00, sizeof(cMessage));
//					memset( cAddress, 0x00, sizeof(cAddress));

					/*[NSV720]メッセージ取得関数呼出 2008.2.15*/
//					ReadOpeLogFile(-1, OPE_log[i].data.address.nID, nLang, cMessage2, 32, cAddress );
					
					strcpy( cMessage2, cStringAll[i].cMessage);
					strcpy( cAddress, cStringAll[i].cAddress);

					pTemp = strtok(cAddress, ":\n" );
					if( pTemp != NULL ){
						strcpy(cAddress2, pTemp);
						pTemp = strtok(NULL, ":\n" );
						if( pTemp != NULL ){
							strcpy(cAddress3, pTemp);
						}else{
							strcpy(cAddress3, "");
						}
					}else{
						strcpy(cAddress2, "");
						strcpy(cAddress3, "");
					}

					cAddress2[10] = NULL;
					cAddress3[12] = NULL;

					fprintf( fp, cFormat31,
								gmt->tm_year+1900, gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min, gmt->tm_sec,
								cMessage2, cAddress2, cAddress3, cEvent );
				}
			}
			/// todo 1. デバイスデータ転送ログ
			else if ( OPE_log[i].nType == DEVTRANS_LOG_TYPE ){
				/* QVGAの場合は短いフォーマットに対応する */
				/* 1 + 10(日) + 1 + 8(時) + 2 + 8(種別)[30] + 2 + 14(項目１)[46] + 2 + 14(項目２)[62] + 2 + 21(項目３)[85] + 2 */
				TRACE1(("<%d> %04d/%02d/%02d %02d:%02d:%02d  "
						"DataTra.  Group：%04d    Item：%04d %-14s\n", i,
						gmt->tm_year + 1900, gmt->tm_mon + 1,
						gmt->tm_mday, gmt->tm_hour, gmt->tm_min, gmt->tm_sec,
						OPE_log[i].data.transfer.nGroupNo,
						OPE_log[i].data.transfer.nItemNo,cEvent));
				memset( cMessage, 0x00, sizeof(cMessage));
				if( wincmn->getcResolution() == 'Q' ){

					fprintf( fp, cFormat41,
								gmt->tm_year%100, gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min,
								OPE_log[i].data.transfer.nGroupNo,OPE_log[i].data.transfer.nItemNo,OPE_log[i].data.transfer.nCommErrorNo);
					fprintf( fp2, cFormat42,
								gmt->tm_year%100, gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min,
								cMessage );
				}

				else if( wincmn->getcResolution() == 'V' ){

					fprintf( fp, cFormat41,
								gmt->tm_year+1900, gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min, gmt->tm_sec,
								OPE_log[i].data.transfer.nGroupNo,OPE_log[i].data.transfer.nItemNo, cEvent);
					fprintf( fp2, cFormat42,
								gmt->tm_year+1900, gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min, gmt->tm_sec,
								cMessage );
				} else {

					fprintf( fp, cFormat41,
								gmt->tm_year+1900, gmt->tm_mon+1, gmt->tm_mday, gmt->tm_hour, gmt->tm_min, gmt->tm_sec,
								cMessage, OPE_log[i].data.transfer.nGroupNo,OPE_log[i].data.transfer.nItemNo,cEvent);
				}
			}
			else{
				;
			}
		}
		fclose( fp );
		if( wincmn->getcResolution() == 'Q' || wincmn->getcResolution() == 'V' ){
			fclose( fp2 );
		}
	}
	else{
		///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		// 頻度順でファイル作成
		TRACE1(("open /r0/opelog1.lst\n"));
		fp = fopen ( cOpeLog1, "w" );
		if ( fp == NULL ) return( -2 );
		/*[NSV720] 2008.2.15*/

		if( wincmn->getcResolution() == 'Q' || wincmn->getcResolution() == 'V' ){
			fp2 = fopen ( cOpeLogF1, "w" );
			if ( fp2 == NULL ) return( -2 );
		}
		pSrtOpe = (SORT_OPE *)malloc( lDatCnt * sizeof(SORT_OPE) );
		if ( pSrtOpe == NULL ) return( -1 );
		memset( pSrtOpe, 0x00, lDatCnt * sizeof(SORT_OPE) );
		// 回数情報作成
		for( i=0 ; i<lDatCnt ; i++ ){
			if ( pSrtOpe[i].nIndex == -1 ) continue;	// 同じデータ有り（カウント済み）
			else{										// 初めてのデータ
				pSrtOpe[i].nIndex = i;					//   カウンタ１＆インデックス保持
				pSrtOpe[i].nCnt = 1;
			}
			for( j=i+1 ; j<lDatCnt ; j++ ){
				nret = CompOpeDat( &OPE_log[i], &OPE_log[j] );
				if ( nret == 0 ){
					pSrtOpe[j].nIndex = -1;
					pSrtOpe[i].nCnt += 1;
				}
			}
		}
		// 回数順にソート
		qsort(pSrtOpe,lDatCnt,sizeof(SORT_OPE),CompOpeCnt);

		/*種別0*/
		if( wincmn->getcResolution() == 'Q' ){
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_10, szTemp, 128 );
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_210, szTemp2, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat01, 128, NULL, NULL);
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp2,
								-1, (LPSTR)cFormat02, 128, NULL, NULL);
			// todo 2. [APT15-021]シート表示対応
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_010, szTemp, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat001, 128, NULL, NULL);
		}
		else if( wincmn->getcResolution() == 'V' ){
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_110, szTemp, 128 );
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_210, szTemp2, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat01, 128, NULL, NULL);
			//========================================================================================
			//  [NSV3 Porting] :Carriage return fix
			//========================================================================================
#ifdef _LINUX										//NSV3 Porting : to replace carrige return with line feed bug : 9678
			replaceRwithN(cFormat01);
#endif
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp2,
								-1, (LPSTR)cFormat02, 128, NULL, NULL);
#ifdef _LINUX										//NSV3 Porting : to replace carrige return with line feed bug : 9678
			replaceRwithN(cFormat02);
#endif
			// todo 2. [APT15-021]シート表示対応
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_0110, szTemp, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat001, 128, NULL, NULL);
#ifdef _LINUX										//NSV3 Porting : to replace carrige return with line feed bug : 9678
			replaceRwithN(cFormat001);
#endif
		} else {
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_10, szTemp, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat01, 128, NULL, NULL);
//====================================================
// [NSV3 Porting] <to replace carrige return with line feed>
//====================================================
#ifdef _LINUX
			replaceRwithN(cFormat01);
#endif
			// todo 2. [APT15-021]シート表示対応
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_010, szTemp, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat001, 128, NULL, NULL);
//====================================================
// [NSV3 Porting] <to replace carrige return with line feed>
//====================================================
#ifdef _LINUX
			replaceRwithN(cFormat001);
#endif
		}

		/*種別1*/
		if( wincmn->getcResolution() == 'Q' ){
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_11, szTemp, 128 );
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_211, szTemp2, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat11, 128, NULL, NULL);
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp2,
								-1, (LPSTR)cFormat12, 128, NULL, NULL);
		}
		else if( wincmn->getcResolution() == 'V' ){
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_111, szTemp, 128 );
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_211, szTemp2, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat11, 128, NULL, NULL);
#ifdef _LINUX										//NSV3 Porting : to replace carrige return with line feed bug : 9678
			replaceRwithN(cFormat11);
#endif
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp2,
								-1, (LPSTR)cFormat12, 128, NULL, NULL);
#ifdef _LINUX										//NSV3 Porting : to replace carrige return with line feed bug : 9678
			replaceRwithN(cFormat12);
#endif
		} else {
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_11, szTemp, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat11, 128, NULL, NULL);
//====================================================
// [NSV3 Porting] <to replace carrige return with line feed>
//====================================================
#ifdef _LINUX
			replaceRwithN(cFormat11);
#endif
		}

		/*種別2*/
		if( wincmn->getcResolution() == 'Q' ){
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_12, szTemp, 128 );
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_212, szTemp2, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat21, 128, NULL, NULL);
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp2,
								-1, (LPSTR)cFormat22, 128, NULL, NULL);
			// todo 2. [APT15-021]シート表示対応
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_012, szTemp, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat021, 128, NULL, NULL);
		}
		else if( wincmn->getcResolution() == 'V' ){
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_112, szTemp, 128 );
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_212, szTemp2, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat21, 128, NULL, NULL);
#ifdef _LINUX										//NSV3 Porting : to replace carrige return with line feed bug : 9678
			replaceRwithN(cFormat21);
#endif
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp2,
								-1, (LPSTR)cFormat22, 128, NULL, NULL);
#ifdef _LINUX										//NSV3 Porting : to replace carrige return with line feed bug : 9678
			replaceRwithN(cFormat22);
#endif
			// todo 2. [APT15-021]シート表示対応
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_0112, szTemp, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat021, 128, NULL, NULL);
#ifdef _LINUX										//NSV3 Porting : to replace carrige return with line feed bug : 9678
			replaceRwithN(cFormat021);
#endif
		} else {
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_12, szTemp, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat21, 128, NULL, NULL);
//====================================================
// [NSV3 Porting] <to replace carrige return with line feed>
//====================================================
#ifdef _LINUX
			replaceRwithN(cFormat21);
#endif
			// todo 2. [APT15-021]シート表示対応
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_012, szTemp, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat021, 128, NULL, NULL);
//====================================================
// [NSV3 Porting] <to replace carrige return with line feed>
//====================================================
#ifdef _LINUX
			replaceRwithN(cFormat021);
#endif
		}

		/*種別3*/
		if( wincmn->getcResolution() == 'Q' ){
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_13, szTemp, 128 );
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_213, szTemp2, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat31, 128, NULL, NULL);
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp2,
								-1, (LPSTR)cFormat32, 128, NULL, NULL);
		}
		else if( wincmn->getcResolution() == 'V' ){
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_113, szTemp, 128 );
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_213, szTemp2, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat31, 128, NULL, NULL);
#ifdef _LINUX										//NSV3 Porting : to replace carrige return with line feed bug : 9678
			replaceRwithN(cFormat31);
#endif
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp2,
								-1, (LPSTR)cFormat32, 128, NULL, NULL);
#ifdef _LINUX										//NSV3 Porting : to replace carrige return with line feed bug : 9678
			replaceRwithN(cFormat32);
#endif
		} else {
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_13, szTemp, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat31, 128, NULL, NULL);
//====================================================
// [NSV3 Porting] <to replace carrige return with line feed>
//====================================================
#ifdef _LINUX
			replaceRwithN(cFormat31);
#endif
		}
		/*todo 1. [NSV820] デバイスデータ用フォーマット種別4追加 */
		if( wincmn->getcResolution() == 'Q' ){
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_14, szTemp, 128 );
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_214, szTemp2, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat41, 128, NULL, NULL);
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp2,
								-1, (LPSTR)cFormat42, 128, NULL, NULL);
		}
		else if( wincmn->getcResolution() == 'V' ){
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_114, szTemp, 128 );
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_214, szTemp2, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat41, 128, NULL, NULL);
#ifdef _LINUX										//NSV3 Porting : to replace carrige return with line feed bug : 9678
			replaceRwithN(cFormat41);
#endif
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp2,
								-1, (LPSTR)cFormat42, 128, NULL, NULL);
#ifdef _LINUX										//NSV3 Porting : to replace carrige return with line feed bug : 9678
			replaceRwithN(cFormat42);
#endif
		} else {
			LoadString( (HINSTANCE)pprgGlobal->getresourceinstance(), IDS_LOGOPE_14, szTemp, 128 );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
								-1, (LPSTR)cFormat41, 128, NULL, NULL);
//====================================================
// [NSV3 Porting] <to replace carrige return with line feed>
//====================================================
#ifdef _LINUX
			replaceRwithN(cFormat41);
#endif
		}

		/*ファイル読み込み対象を蓄積*/
		nOpemesMax = 0;
		for( i=0 ; i<lDatCnt ; i++ ){
			if ( pSrtOpe[i].nIndex == -1 ) continue;
			nNo  = pSrtOpe[i].nIndex;
			if ( OPE_log[nNo].nType == 0 ){
				// todo 2. [APT15-021]ページとシート併用出力するように仕様変更
				if( OPE_log[nNo].data.operation.nSheetNo > 0 ) {
					Opemes[nOpemesMax].nPage = PNLGetSheetPage(OPE_log[nNo].data.operation.nSheetNo);
				} else {
					Opemes[nOpemesMax].nPage = OPE_log[nNo].data.operation.nPage;
				}
				Opemes[nOpemesMax].nID = OPE_log[nNo].data.operation.nID;
				Opemes[nOpemesMax].nIndex = nNo;
				nOpemesMax++;
			}else
			if ( OPE_log[nNo].nType == 3 ){
				Opemes[nOpemesMax].nPage = -1;
				Opemes[nOpemesMax].nID = OPE_log[nNo].data.address.nID;
				Opemes[nOpemesMax].nIndex = nNo;
				nOpemesMax++;
			}
		}
		qsort(Opemes,nOpemesMax,sizeof(OPE_MES),CompOpeMes);

		memset( cStringAll, 0x00, sizeof(cStringAll));
		ReadOpeLogFileAll(Opemes, nOpemesMax, nLang, nMode, cStringAll );

		// データ表示
		for( i=0 ; i<lDatCnt ; i++ ){
			if ( pSrtOpe[i].nIndex == -1 ) continue;
			nNo  = pSrtOpe[i].nIndex;
			if ( OPE_log[nNo].nType == ADDRESS_LOG_TYPE ){
				nEvt = nEvtIdx[OPE_log[nNo].data.address.nEventNo];
				GetEventMes( nEvt, cEvent );
			} else if ( OPE_log[nNo].nType == DEVTRANS_LOG_TYPE ){	// todo 1. 種別がデバイスデータ転送
				nEvt = nEvtIdx[OPE_log[nNo].data.transfer.nCommErrorNo];

				GetEventMes( nEvt, cEvent );
			}else{
				nEvt = nEvtIdx[OPE_log[nNo].data.operation.nEventNo];
				GetEventMes( nEvt, cEvent );
			}
			TRACE1(("OPE_log[%d].nType=%d,  nEvtIdx=%d\n",
					nNo, OPE_log[nNo].nType, nEvt));
			/* 操作、マクロの「ｲﾍﾞﾝﾄ:」は不要なので削除 2000.11.18 */
			if ( OPE_log[nNo].nType == OPERATION_LOG_TYPE ){
				/* 1 + 4(回数) + 2 + 8(種別) + 2 + 14(項目１)[31] + 2 + 14(項目２)[47] + 2 + 21(項目３)[70] + 2 */
				/* 小型版対応時にフォーマット変更 2001.03.09 T.Shimizu */
				/* NSV5:QVGAの場合は短いフォーマットに対応する */
				if( wincmn->getcResolution() == 'Q' ){
//					memset( cMessage, 0x00, sizeof(cMessage));
//					memset( cAddress, 0x00, sizeof(cAddress));

					/*[NSV720]メッセージ取得関数呼出 2008.2.15*/
//					ReadOpeLogFile(	OPE_log[nNo].data.operation.nPage, 
//									OPE_log[nNo].data.operation.nID,
//									nLang, cMessage2, 32, cAddress );

					strcpy( cMessage2, cStringAll[nNo].cMessage);
					strcpy( cAddress, cStringAll[nNo].cAddress);

					// todo 2. [APT15-021]シート上の部品操作ログ表示と区別する（上に=='Q'の条件があるため、!='Q'になることは無いが、ロジック上問題なく、テスト工数が出ないため、修正は実施しない。）
					if(  wincmn->getcResolution() != 'Q' && OPE_log[nNo].data.operation.nSheetNo > 0 ) {
						fprintf( fp, cFormat001,
										pSrtOpe[i].nCnt,
										OPE_log[nNo].data.operation.nPage, OPE_log[nNo].data.operation.nSheetNo-1, OPE_log[nNo].data.operation.nID,
										OPE_log[nNo].data.operation.nEventNo);
					} else {
						fprintf( fp, cFormat01,
										pSrtOpe[i].nCnt,
										OPE_log[nNo].data.operation.nPage, OPE_log[nNo].data.operation.nID,
										OPE_log[nNo].data.operation.nEventNo);
					}
					fprintf( fp2, cFormat02,
									pSrtOpe[i].nCnt,
									cMessage2);
				}
				else if( wincmn->getcResolution() == 'V' ){
//					memset( cMessage, 0x00, sizeof(cMessage));
//					memset( cAddress, 0x00, sizeof(cAddress));

					/*[NSV720]メッセージ取得関数呼出 2008.2.15*/
//					ReadOpeLogFile(	OPE_log[nNo].data.operation.nPage,
//									OPE_log[nNo].data.operation.nID,
//									nLang, cMessage2, 61, cAddress );

					strcpy( cMessage2, cStringAll[nNo].cMessage);
					strcpy( cAddress, cStringAll[nNo].cAddress);

					// todo 2. [APT15-021]シート上の部品操作ログ表示と区別する（上に=='V'の条件があるため、必ず!='Q'になるが、ロジック上問題なく、テスト工数が出ないため、修正は実施しない。）
					if(  wincmn->getcResolution() != 'Q' && OPE_log[nNo].data.operation.nSheetNo > 0 ) {
						fprintf( fp, cFormat001,
										pSrtOpe[i].nCnt,
										OPE_log[nNo].data.operation.nPage, OPE_log[nNo].data.operation.nSheetNo-1, OPE_log[nNo].data.operation.nID, cEvent );
					} else {
						fprintf( fp, cFormat01,
										pSrtOpe[i].nCnt,
										OPE_log[nNo].data.operation.nPage, OPE_log[nNo].data.operation.nID, cEvent );
					}
					fprintf( fp2, cFormat02,
									pSrtOpe[i].nCnt,
									cMessage2 );
				} else {
//					memset( cMessage, 0x00, sizeof(cMessage));
//					memset( cAddress, 0x00, sizeof(cAddress));

					/*[NSV720]メッセージ取得関数呼出 2008.2.15*/
//					ReadOpeLogFile(	OPE_log[nNo].data.operation.nPage,
//									OPE_log[nNo].data.operation.nID,
//									nLang, cMessage2, 32, cAddress );

					strcpy( cMessage2, cStringAll[nNo].cMessage);
					strcpy( cAddress, cStringAll[nNo].cAddress);

					// todo 2. [APT15-021]シート上の部品操作ログ表示と区別する（上にelseの条件があるため、必ず!='Q'になるが、ロジック上問題なく、テスト工数が出ないため、修正は実施しない。）
					if(  wincmn->getcResolution() != 'Q' && OPE_log[nNo].data.operation.nSheetNo > 0 ) {
						fprintf( fp, cFormat001,
										pSrtOpe[i].nCnt,
										cMessage2, OPE_log[nNo].data.operation.nPage, OPE_log[nNo].data.operation.nSheetNo-1, OPE_log[nNo].data.operation.nID, cEvent );
					} else {
						fprintf( fp, cFormat01,
										pSrtOpe[i].nCnt,
										cMessage2, OPE_log[nNo].data.operation.nPage, OPE_log[nNo].data.operation.nID, cEvent );
					}
				}
			}
			else if ( OPE_log[nNo].nType == PAGECHANGE_LOG_TYPE ){
				/* 小型版対応時にフォーマット変更 2001.03.09 T.Shimizu */
				/* NSV5:QVGAの場合は短いフォーマットに対応する */
				if( wincmn->getcResolution() == 'Q' ){
					memset( cMessage, 0x00, sizeof(cMessage));

					fprintf( fp, cFormat11,
									pSrtOpe[i].nCnt,
									OPE_log[nNo].data.page.nOldPage, OPE_log[nNo].data.page.nNewPage );
					fprintf( fp2, cFormat12,
									pSrtOpe[i].nCnt,
									cMessage );
				}
				else if( wincmn->getcResolution() == 'V' ){
					memset( cMessage, 0x00, sizeof(cMessage));

					fprintf( fp, cFormat11,
									pSrtOpe[i].nCnt,
									OPE_log[nNo].data.page.nOldPage, OPE_log[nNo].data.page.nNewPage );
					fprintf( fp2, cFormat12,
									pSrtOpe[i].nCnt,
									cMessage );
				} else {
					memset( cMessage, 0x00, sizeof(cMessage));

					fprintf( fp, cFormat11,
									pSrtOpe[i].nCnt,
									cMessage, OPE_log[nNo].data.page.nOldPage, OPE_log[nNo].data.page.nNewPage );
				}
			}
			else if ( OPE_log[nNo].nType == MACROEXEC_LOG_TYPE ){
				/* 小型版対応時にフォーマット変更 2001.03.09 T.Shimizu */
				/* NSV5:QVGAの場合は短いフォーマットに対応する */
				if( wincmn->getcResolution() == 'Q' ){
					memset( cMessage, 0x00, sizeof(cMessage));

					// todo 2. [APT15-021]シート上の部品操作ログ表示と区別する（上に=='Q'の条件があるため、!='Q'になることは無いが、ロジック上問題なく、テスト工数が出ないため、修正は実施しない。）
					if(  wincmn->getcResolution() != 'Q' && OPE_log[nNo].data.macro.nSheetNo > 0 ) {
						fprintf( fp, cFormat021,
										pSrtOpe[i].nCnt,
										OPE_log[nNo].data.macro.nPage, OPE_log[nNo].data.macro.nSheetNo-1, OPE_log[nNo].data.macro.nID,
										OPE_log[nNo].data.operation.nEventNo);
					} else {
						fprintf( fp, cFormat21,
										pSrtOpe[i].nCnt,
										OPE_log[nNo].data.macro.nPage, OPE_log[nNo].data.macro.nID,
										OPE_log[nNo].data.operation.nEventNo);
					}
					fprintf( fp2, cFormat22,
									pSrtOpe[i].nCnt,
									cMessage);
				}
				else if( wincmn->getcResolution() == 'V' ){
					memset( cMessage, 0x00, sizeof(cMessage));

					// todo 2. [APT15-021]シート上の部品操作ログ表示と区別する（上に=='V'の条件があるため、必ず!='Q'になるが、ロジック上問題なく、テスト工数が出ないため、修正は実施しない。）
					if(  wincmn->getcResolution() != 'Q' && OPE_log[nNo].data.macro.nSheetNo > 0 ) {
						fprintf( fp, cFormat021,
										pSrtOpe[i].nCnt,
										OPE_log[nNo].data.macro.nPage, OPE_log[nNo].data.macro.nSheetNo-1, OPE_log[nNo].data.macro.nID, cEvent );
					} else {
						fprintf( fp, cFormat21,
										pSrtOpe[i].nCnt,
										OPE_log[nNo].data.macro.nPage, OPE_log[nNo].data.macro.nID, cEvent );
					}
					fprintf( fp2, cFormat22,
									pSrtOpe[i].nCnt,
									cMessage );
				} else {
					memset( cMessage, 0x00, sizeof(cMessage));

					// todo 2. [APT15-021]シート上の部品操作ログ表示と区別する（上にelseの条件があるため、必ず!='Q'になるが、ロジック上問題なく、テスト工数が出ないため、修正は実施しない。）
					if(  wincmn->getcResolution() != 'Q' && OPE_log[nNo].data.macro.nSheetNo > 0 ) {
						fprintf( fp, cFormat021,
										pSrtOpe[i].nCnt,
										cMessage, OPE_log[nNo].data.macro.nPage, OPE_log[nNo].data.macro.nSheetNo-1, OPE_log[nNo].data.macro.nID, cEvent );
					} else {
						fprintf( fp, cFormat21,
										pSrtOpe[i].nCnt,
										cMessage, OPE_log[nNo].data.macro.nPage, OPE_log[nNo].data.macro.nID, cEvent );
					}
				}
			}
			else if ( OPE_log[nNo].nType == ADDRESS_LOG_TYPE ){
				/* 小型版対応時にフォーマット変更 2001.03.09 T.Shimizu */
				/* NSV5:QVGAの場合は短いフォーマットに対応する */
				if( wincmn->getcResolution() == 'Q' ){
//					memset( cMessage, 0x00, sizeof(cMessage));
//					memset( cAddress, 0x00, sizeof(cAddress));

					/*[NSV720]メッセージ取得関数呼出 2008.2.15*/
//					ReadOpeLogFile(-1, OPE_log[nNo].data.address.nID, nLang, cMessage2, 21, cAddress );

					strcpy( cMessage2, cStringAll[nNo].cMessage);
					strcpy( cAddress, cStringAll[nNo].cAddress);

//					memcpy(cAddress2, cAddress, 16 );
//					cAddress2[16] = NULL;

					pTemp = strtok(cAddress, ":\n" );
					if( pTemp != NULL ){
						strcpy(cAddress2, pTemp);
						pTemp = strtok(NULL, ":\n" );
						if( pTemp != NULL ){
							strcpy(cAddress3, pTemp);
						}else{
							strcpy(cAddress3, "");
						}
					}else{
						strcpy(cAddress2, "");
						strcpy(cAddress3, "");
					}
					cAddress2[4] = NULL;
					cAddress3[10] = NULL;

					strcpy(cAddress, cAddress2 );
					strcat(cAddress, ":" );
					strcat(cAddress, cAddress3 );

					fprintf( fp, cFormat31,
									pSrtOpe[i].nCnt,
//									cAddress2,
									cAddress,
									OPE_log[nNo].data.address.nEventNo);
					fprintf( fp2, cFormat32,
									pSrtOpe[i].nCnt,
									cMessage2);
				}
				else if( wincmn->getcResolution() == 'V' ){
//					memset( cMessage, 0x00, sizeof(cMessage));
//					memset( cAddress, 0x00, sizeof(cAddress));

					/*[NSV720]メッセージ取得関数呼出 2008.2.15*/
//					ReadOpeLogFile(-1, OPE_log[nNo].data.address.nID, nLang, cMessage2, 61, cAddress );

					strcpy( cMessage2, cStringAll[nNo].cMessage);
					strcpy( cAddress, cStringAll[nNo].cAddress);

					pTemp = strtok(cAddress, ":\n" );
					if( pTemp != NULL ){
						strcpy(cAddress2, pTemp);
						pTemp = strtok(NULL, ":\n" );
						if( pTemp != NULL ){
							strcpy(cAddress3, pTemp);
						}else{
							strcpy(cAddress3, "");
						}
					}else{
						strcpy(cAddress2, "");
						strcpy(cAddress3, "");
					}

					cAddress2[10] = NULL;
					cAddress3[12] = NULL;

					fprintf( fp, cFormat31,
									pSrtOpe[i].nCnt,
									cAddress2, cAddress3, cEvent );
					fprintf( fp2, cFormat32,
									pSrtOpe[i].nCnt,
									cMessage2 );
				} else {
//					memset( cMessage, 0x00, sizeof(cMessage));
//					memset( cAddress, 0x00, sizeof(cAddress));

					/*[NSV720]メッセージ取得関数呼出 2008.2.15*/
//					ReadOpeLogFile(-1, OPE_log[nNo].data.address.nID, nLang, cMessage2, 32, cAddress );
					
					strcpy( cMessage2, cStringAll[nNo].cMessage);
					strcpy( cAddress, cStringAll[nNo].cAddress);

					pTemp = strtok(cAddress, ":\n" );
					if( pTemp != NULL ){
						strcpy(cAddress2, pTemp);
						pTemp = strtok(NULL, ":\n" );
						if( pTemp != NULL ){
							strcpy(cAddress3, pTemp);
						}else{
							strcpy(cAddress3, "");
						}
					}else{
						strcpy(cAddress2, "");
						strcpy(cAddress3, "");
					}

					cAddress2[10] = NULL;
					cAddress3[12] = NULL;

					fprintf( fp, cFormat31,
									pSrtOpe[i].nCnt,
									cMessage2, cAddress2, cAddress3, cEvent );
				}
			}
			/// todo 1. デバイスデータ転送ログ
			else if ( OPE_log[nNo].nType == DEVTRANS_LOG_TYPE ){
				/* QVGAの場合は短いフォーマットに対応する */
				memset( cMessage, 0x00, sizeof(cMessage));
				/* (回数) (種別) + (項目１) + (項目２) + (項目３) */
				TRACE1(("%04d DataTra. %-32s Group:%04d  ItemNo:%04d %-22s\n",
									pSrtOpe[i].nCnt,
									cMessage, OPE_log[nNo].data.transfer.nGroupNo, OPE_log[nNo].data.transfer.nItemNo, cEvent ));
				if( wincmn->getcResolution() == 'Q' ){
				/* QVGAの場合は短いフォーマットに対応する */

					fprintf( fp, cFormat41,
									pSrtOpe[i].nCnt,
									OPE_log[nNo].data.transfer.nGroupNo, OPE_log[nNo].data.transfer.nItemNo, OPE_log[nNo].data.transfer.nCommErrorNo );
					fprintf( fp2, cFormat42,
									pSrtOpe[i].nCnt,
									cMessage );
				}
				else if( wincmn->getcResolution() == 'V' ){
				/* VGAの場合 */

					fprintf( fp, cFormat41,
									pSrtOpe[i].nCnt,
									OPE_log[nNo].data.transfer.nGroupNo, OPE_log[nNo].data.transfer.nItemNo, cEvent );
					fprintf( fp2, cFormat42,
									pSrtOpe[i].nCnt,
									cMessage );
				} else {
				/* SVGA/XGAの場合 */

					fprintf( fp, cFormat41,
									pSrtOpe[i].nCnt,
									cMessage, OPE_log[nNo].data.transfer.nGroupNo, OPE_log[nNo].data.transfer.nItemNo, cEvent );
				}
			}
			else{
				;
			}
		}
		free( pSrtOpe );
		fclose( fp );
		if( wincmn->getcResolution() == 'Q' || wincmn->getcResolution() == 'V' ){
			fclose( fp2 );
		}
	}

	// 終了処理 - ファイルクローズ＆メモリ解放
	TRACE1(("close fp=%08X\n\n", fp));
	free( OPE_log );

#ifdef CHK_TIM2
{
	time_t			tTime;
	u_int32			tTick;
	clock_t			tClock;
	
	tClock = clock();

	printf( "End   MakOpeTxt(%ld)\n", tClock / ( CLOCKS_PER_SEC / 1000) );
}
#if 0
{
	time_t			tTime;
	u_int32			tTick;
	_os_getime( &tTime, &tTick );
	tTick &= 0x0000FFFF;
	printf( "End   MakOpeTxt2 (%ld.%03ld)\n", tTime%100000, tTick );
}
#endif
#endif
	return( 0 );

}
