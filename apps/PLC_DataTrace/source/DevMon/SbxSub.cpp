/**
* @file SbxSub.cpp
* デバイスモニタのスイッチボックス機能の関数群 \n
* ファイル処理、コメント取得関連のサブルーチン \n
*
*/

// ============================================================================

#include "nsbs.h"
#if 0
#include <windows.h>
#include <winuser.h>
#define _OPT_PROTOS
#include <tchar.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <modes.h>
#include "Genifa.h"
#include "GService.h"
#include "Run.h"
#include "IPSSRun.h"
// Host情報関連
#include "host.h"

#include "Apt_CommRun.h"
#include "StructUserFunc.h"
#include "ProtUserFuncRun.h"
#include "StructDevMon.h"
#include "ComuConf.h"
#include "resource.h"
#endif	/*#if 0*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define _OPT_PROTOS
#include <modes.h>

#include "genifa.h"
#include "gtchar.h"
#include "gprivate.h"
#include "gwin.h"
#include "gevent.h"
#include "StructDevMonForGen.h"
#include "apt2api.h"

#ifdef NB_V1
#include "utl_win.h"
#include "WINNLS.h"
#else
#include "winemu.h"
#endif
#ifndef NB_V1
#include "vlaevnt.h"
#else
#include "VLA_WIN.h"
#endif

#include "GResource.h"
#include "GPLC_DATATRACE_XGA_GUIStateScreen.h"

#define PATH_GRPTEMP	"/r0/Group.tmp"
#define STR_ON			"ON"
#define STR_OFF			"OFF"

// ==========================================================================
//	関数宣言
// ==========================================================================

// ==========================================================================
//	変数宣言
// ==========================================================================

extern HWND				hWndSys;			/* ベース画面のハンドル		*/
extern UF_DMON_CONF*	pDmonConf;			/* デバイスモニタ管理情報	*/

// **************************************************************************
/**
* SBX_ChkSectionの説明 \n
* SBTファイルの次に読み込む文字列が指定セクションか確認する\n
* 但し空白は読み飛ばす
* 
* @param	FILE			*fp				I:SBTファイルのポインタ\n
* @param	short			nChkSection		I:確認するセクション\n
*
* @return	BOOL\n
*			 FALSE:	指定セクション無し\n
*			 TRUE :	指定セクション有り\n
*
* @see		SBX_GetMonitorInfo
*/
// **************************************************************************
static BOOL SBX_ChkSection(
	FILE			*fpSBT,					// SBTファイルのポインタ
	short			nChkSection				// 読み込むセクション
){
	short	nSection;
	char	cwk[1024];

	/* パラメータチェック */
	if ( fpSBT==NULL ){
		return( FALSE );
	}

	/* 空白を読み飛ばす */
	nSection = SBT_NOUSE;
	while( 1 ){
		nSection = SBX_GetInfoType( fpSBT, cwk );
		if ( nSection == SBT_END ){
			return( FALSE );
		}
		/* 未使用以外の場合はループ終了 */
		if ( nSection != SBT_NOUSE ){
			break;
		}
	}

	/* 指定セクションの場合のみTRUEを返す */
	if( nChkSection == nSection ){
		return( TRUE );
	} else {
		return( FALSE );
	}
}

// **************************************************************************
/**
* SBX_GetCountの説明 \n
* 数値を示すセクションを指定して数値を取得する\n
* 文字→数値変換は「atoi」関数を使用する \n
* 
* @param	FILE			*fp				I:SBTファイルのポインタ\n
* @param	short			nSection		I:読み込むセクション\n
* @param	short			*pnCnt			O:取得した数
*
* @return	short\n
*			 0:	取得失敗（データ無し、パラメータ異常）\n
*			 1:	取得成功\n
*
* @see		SBX_GetMonitorInfo
*/
// **************************************************************************
static short SBX_GetCount(
	FILE			*fpSBT,					// SBTファイルのポインタ
	short			nChkSection,			// 読み込むセクション
	short			*pnCnt					// 取得した数
){
	short	nSection;
	char	cwk[1024];

	/* パラメータチェック */
	if ( (fpSBT==NULL) || (pnCnt==NULL) ){
		return( 0 );
	}

	/* 指定セクションまで読み飛ばす */
	nSection = SBX_GetInfoType( fpSBT, cwk );
	while( nChkSection != nSection ){
		nSection = SBX_GetInfoType( fpSBT, cwk );
		if ( nSection == SBT_END ){
			return( 0 );
		}
	}

	/* セクションの次の数字を取得 */
	while( 1 ){
		nSection = SBX_GetInfoType( fpSBT, cwk );
		if ( nSection == SBT_NOUSE ){
			continue;
		}
		if ( nSection == SBT_STRING ){
			break;
		}
		return( 0 );
	}
	/* 取得した数字を数値に変換する */
	*pnCnt = (short)atoi( cwk );

	return( 1 );
}

// **************************************************************************
/**
* SBX_GetPageの説明 \n
* 読込んだ情報からページ数を算出して保存する\n
* 
* @param	void			*pData		デバイスモニタ用管理情報\n
*							[UF_DMON_CONF *pDmonConf]
*
* @return	None\n
*
* @see		
*/
// **************************************************************************
static void SBX_GetPage(
	void	*pData					// デバイスモニタ用管理情報
){
	short nPageMax;
	short nCheck;
	short nWatchMax;

	/* パラメータチェック */
	if ( pData==NULL ){
		return;
	}
	if ( NULL == pDmonConf ){
		return;
	}

	/* ビットモニタの場合 */
	if ( pDmonConf->SboxInfo.nBitCnt == 0 ){
		nPageMax = 0;
	} else {
		if( pDmonConf->nSboxCnt == 1 ){
			nPageMax = pDmonConf->SboxInfo.nBitCnt;
		} else {
			nCheck   = pDmonConf->SboxInfo.nBitCnt % pDmonConf->nSboxCnt;
			nPageMax = pDmonConf->SboxInfo.nBitCnt / pDmonConf->nSboxCnt;
			if ( nCheck != 0 ){
				nPageMax += 1;
			}
		}
	}
	pDmonConf->SboxInfo.nPageBitMax = nPageMax;

	/* ウオッチモニタの場合 */
	if ( (pDmonConf->SboxInfo.nWatchBCnt==0) && (pDmonConf->SboxInfo.nWatchCCnt==0)){
		nPageMax = 0;
	} else {
		if ( pDmonConf->SboxInfo.nWatchBCnt > pDmonConf->SboxInfo.nWatchCCnt ){
			nWatchMax = pDmonConf->SboxInfo.nWatchBCnt;
		} else {
			nWatchMax = pDmonConf->SboxInfo.nWatchCCnt;
		}
		if( pDmonConf->nSboxCnt == 1 ){
			nCheck   = nWatchMax % 8;
			nPageMax = nWatchMax / 8;
		} else {
			nCheck   = nWatchMax % 16;
			nPageMax = nWatchMax / 16;
		}
		if ( nCheck != 0 ){
			nPageMax += 1;
		}
		/* NSV5:QVGA画面の場合は2ﾍﾟｰｼﾞ固定 */
		if( pDmonConf->nEntMonCnt == DMON_ENTRYCNT_Q ){
			nPageMax = 2;
		}
	}
	pDmonConf->SboxInfo.nPageWatchMax = nPageMax;

	TRACE1(("BitPage=%d, WatchPage=%d\n",
			pDmonConf->SboxInfo.nPageBitMax,
			pDmonConf->SboxInfo.nPageWatchMax));
}


// **************************************************************************
/**
* SBX_SetBit_Addr	の説明 \n
* SBTファイルから読み込んだ文字列を元にビットモニタのＣＨ情報のアドレスと \n
* コメントをビットモニタ情報領域に設定する\n
* 
* @param	void			*pData		デバイスモニタ用管理情報\n
*							[UF_DMON_CONF *pDmonConf]
*							（O:pDmonConf->SwBoxInfo->pCH_Monitor）\n
* @param	short			nDataNo			I:データ番号
* @param	char			*pReadBuf		I:読み込んだデータ
*
* @return	short\n
*			 0:	設定失敗\n
*				（データ異常=不明なデバイス、データ番号異常、パラメータ異常）\n
*			 1:	設定成功\n
*
* @see		SBX_GetMonitorInfo
*/
// **************************************************************************
static short SBX_SetBit_Addr(
	void			*pData,					// デバイスモニタ用管理情報
	short			nDataNo,				// データ番号
	char			*pReadBuf				// 読み込んだデータ
){
	ASSERT(nDataNo >= 0);

	char	cAddr[16];
	char	cComment[128];
	TCHAR	szComment[23];

	WORD	wDev;
	WORD	wAddr;
	short	nBit;
	BOOL	bRet;

	PSWBOX_BIT		pBitMon;

	/* パラメータチェック */
	if ( (pData==NULL) || (pReadBuf==NULL) ){
		return(0);
	}
	if ( NULL == pDmonConf ){
		return	0;
	}

	/********************************************/
	/* ビットモニタ情報のポインタ取得           */
	/********************************************/
	pBitMon   = pDmonConf->SboxInfo.pBit_Monitor;

	/********************************************/
	/* ＣＨのアドレス取得                       */
	/********************************************/
	bRet = SBX_StrToAddr( pReadBuf, &wDev, &wAddr, &nBit );
	if( bRet == FALSE ){
		pBitMon->wDev[nDataNo]             = LDEV_NON;
		pBitMon->cDispAddr[nDataNo][0]     = 0x00;
		pBitMon->szCommentAddr[nDataNo][0] = 0x00;
		return( 0 );
	}
	pBitMon->wDev[nDataNo]     = wDev;
	pBitMon->wAddrIOM[nDataNo] = wAddr;
	SBX_AddrToStr( pBitMon->cDispAddr[nDataNo], wDev, wAddr, -1 );
	pBitMon->wData[nDataNo] = 0;
	
	/********************************************/
	/* ＣＨのコメント取得                       */
	/********************************************/
	bRet = GetCsvStr( 3, pReadBuf, cComment );
	MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, cComment, -1, szComment, 22 );
	_tcscpy( pBitMon->szCommentAddr[nDataNo], szComment );

	return( 1 );
}

// **************************************************************************
/**
* SBX_SetBit_Info	の説明 \n
* SBTファイルから読み込んだ文字列を元にCH連続モニタのビット情報のコメントを\n
* CH連続情報領域に設定する\n
* 
* @param	void			*pData		デバイスモニタ用管理情報\n
*							[UF_DMON_CONF *pDmonConf]
*							（O:pDmonConf->SwBoxInfo->pCH_Monitor）\n
* @param	short			nDataNo			I:データ番号
* @param	short			nBitNo			I:ビット番号
* @param	char			*pReadBuf		I:読み込んだデータ
*
* @return	short\n
*			 0:	設定失敗（パラメータ異常）\n
*			 1:	設定成功\n
*
* @see		SBX_GetMonitorInfo
*/
// **************************************************************************
static short SBX_SetBit_Info(
	void			*pData,					// デバイスモニタ用管理情報
	short			nDataNo,				// データ番号
	short			nBitNo,					// ビット番号
	char			*pReadBuf				// 読み込んだデータ
){
	ASSERT(nDataNo >=0);
	ASSERT(nBitNo >= 0);

	char	cComment[128];
	TCHAR	szComment[23];
	BOOL	bRet;

	PSWBOX_BIT		pBitMon;

	/* パラメータチェック */
	if ( (pData==NULL) || (pReadBuf==NULL) ){
		return(0);
	}
	if ( NULL == pDmonConf ){
		return	0;
	}

	/********************************************/
	/* ビットモニタ情報のポインタ取得           */
	/********************************************/
	pBitMon   = pDmonConf->SboxInfo.pBit_Monitor;

	/********************************************/
	/* ビットの文字列作成                       */
	/********************************************/
	sprintf( pBitMon->cDispBit[(nDataNo*16+nBitNo)], "     %02d ", nBitNo );
	
	/********************************************/
	/* ビットのコメント取得                     */
	/********************************************/
	GetCsvStr( 3, pReadBuf, cComment );
	MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, cComment, -1, szComment, 22 );
	_tcscpy( pBitMon->szCommentBit[(nDataNo*16+nBitNo)], szComment );

	return( 1 );
}

// **************************************************************************
/**
* SBX_SetWatch_Bitの説明 \n
* SBTファイルから読み込んだ文字列を元にウォッチモニタのビット情報の\n
* アドレスとコメントをウォッチモニタ情報領域に設定する\n
* 
* @param	void			*pData		デバイスモニタ用管理情報\n
*							[UF_DMON_CONF *pDmonConf]
*							（O:pDmonConf->SwBoxInfo->pWatch_Monitor）\n
* @param	short			nDataNo			I:データ番号
* @param	char			*pReadBuf		I:読み込んだデータ
*
* @return	short\n
*			 0:	設定失敗（番号不正）\n
*			 1:	設定成功\n
*
* @see		SBX_GetMonitorInfo
*/
// **************************************************************************
static short SBX_SetWatch_Bit(
	void			*pData,					// デバイスモニタ用管理情報
	short			nDataNo,				// データ番号
	char			*pReadBuf				// 読み込んだデータ
){
	ASSERT(nDataNo >= 0);

	char	cComment[128];
	TCHAR	szComment[23];

	WORD	wDev;
	WORD	wAddr;
	short	nBit;
	BOOL	bRet;

	PSWBOX_WATCH		pWatchMon;

	/* パラメータチェック */
	if ( (pData==NULL) || (pReadBuf==NULL) ){
		return(0);
	}
	if ( NULL == pDmonConf ){
		return	0;
	}

	/********************************************/
	/* ウォッチモニタ情報のポインタ取得         */
	/********************************************/
	pWatchMon = pDmonConf->SboxInfo.pWatch_Monitor;

	/********************************************/
	/* アドレス取得                             */
	/********************************************/
	bRet = SBX_StrToAddr( pReadBuf, &wDev, &wAddr, &nBit );
	if( bRet == FALSE ){
		pWatchMon->wDevBit[nDataNo] = LDEV_NON;
		pWatchMon->cDispAddrBit[nDataNo][0] = 0x00;
		pWatchMon->szCommentBit[nDataNo][0] = 0x00;
		return( 0 );
	}
	/* ビットでTIM/CNTの時はTU/CUとして扱う */
	if ( wDev == LDEV_TIM ){
		wDev = LDEV_TU;
		nBit = -1;
	} else if ( wDev == LDEV_CNT ){
		wDev = LDEV_CU;
		nBit = -1;
	}
	pWatchMon->wDevBit[nDataNo]     = wDev;
	pWatchMon->wAddrIOMBit[nDataNo] = wAddr;
	pWatchMon->nDispBitNo[nDataNo]  = nBit;
	SBX_AddrToStr( pWatchMon->cDispAddrBit[nDataNo], wDev, wAddr, nBit );
	
	/********************************************/
	/* ＣＨのコメント取得                       */
	/********************************************/
	GetCsvStr( 3, pReadBuf, cComment );
	MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, cComment, -1, szComment, 22 );
	_tcscpy( pWatchMon->szCommentBit[nDataNo], szComment );

	return( 1 );
}

// **************************************************************************
/**
* SBX_SetWatch_CHの説明 \n
* SBTファイルから読み込んだ文字列を元にウォッチモニタのビット情報の\n
* アドレスとコメントをウォッチモニタ情報領域に設定する\n
* 
* @param	void			*pData		デバイスモニタ用管理情報\n
*							[UF_DMON_CONF *pDmonConf]
*							（O:pDmonConf->SwBoxInfo->pWatch_Monitor）\n
* @param	short			nDataNo			I:データ番号
* @param	char			*pReadBuf		I:読み込んだデータ
*
* @return	short\n
*			 0:	設定失敗（番号不正）\n
*			 1:	設定成功\n
*
* @see		SBX_GetMonitorInfo
*/
// **************************************************************************
static short SBX_SetWatch_CH(
	void			*pData,					// デバイスモニタ用管理情報
	short			nDataNo,				// データ番号
	char			*pReadBuf				// 読み込んだデータ
){
	ASSERT(nDataNo >= 0);

	char	cComment[128];
	TCHAR	szComment[23];

	WORD	wDev;
	WORD	wAddr;
	short	nBit;
	BOOL	bRet;

	PSWBOX_WATCH		pWatchMon;

	/* パラメータチェック */
	if ( (pData==NULL) || (pReadBuf==NULL) ){
		return(0);
	}
	if ( NULL == pDmonConf ){
		return	0;
	}

	/********************************************/
	/* ウォッチモニタ情報のポインタ取得         */
	/********************************************/
	pWatchMon = pDmonConf->SboxInfo.pWatch_Monitor;

	/********************************************/
	/* アドレス取得                             */
	/********************************************/
	bRet = SBX_StrToAddr( pReadBuf, &wDev, &wAddr, &nBit );
	if( bRet == FALSE ){
		pWatchMon->wDevCH[nDataNo] = LDEV_NON;
		pWatchMon->cDispAddrCH[nDataNo][0] = 0x00;
		pWatchMon->szCommentCH[nDataNo][0] = 0x00;
		return( 0 );
	}
	pWatchMon->wDevCH[nDataNo]     = wDev;
	pWatchMon->wAddrIOMCH[nDataNo] = wAddr;
	SBX_AddrToStr( pWatchMon->cDispAddrCH[nDataNo], wDev, wAddr, -1 );
	
	/********************************************/
	/* ＣＨのコメント取得                       */
	/********************************************/
	GetCsvStr( 3, pReadBuf, cComment );
	MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, cComment, -1, szComment, 22 );
	_tcscpy( pWatchMon->szCommentCH[nDataNo], szComment );

	return( 1 );
}



// **************************************************************************
/**
* SBX_GetInfoTypeの説明 \n
* SBTファイルを読込み情報種別を返す \n
* 
* @param	FILE			*fpSBT			I:SBTファイルポインタ \n
* @param	char			*pReadBuff		O:読込みデータ \n
*
* @return	short\n
*			 SBT_END(-1)          :	SBT読込み終了、中止\n
*			 SBT_NOUSE(0)         :	無効情報（コメント行、空行）\n
*			 SBT_STRING(1)        :	文字列情報（SBTファイルのデータ文字列）\n
*			 SBT_GROUPCNT(2)      :	グループ数セクション\n
*			 SBT_GROUPNAME(3)     :	グループ名称セクション\n
*			 SBT_GROUPCMNT(4)     :	グループコメント\n
*			 SBT_GROUPSTART(5)    :	グループ情報開始セクション\n
*			 SBT_BITMON_CNT(6)    :	ビットモニタ数セクション\n
*			 SBT_BITMON_DATA(7)   :	ビットモニタセクション\n
*			 SBT_WATCHBIT_CNT(8)  :	ウォッチモニタBit数セクション\n
*			 SBT_WATCHCH_CNT(9)   :	ウォッチモニタCH数セクション\n
*			 SBT_WATCHBIT_DATA(10):	ウォッチモニタBit情報セクション\n
*			 SBT_WATCHCH_DATA(11) :	ウォッチモニタCH情報セクション\n
*			 SBT_BITMON(12)       :	ビットモニタセクション\n
*			 SBT_WATCHMON(13)     :	ウォッチモニタセクション\n
*			 SBT_CBEGIN(14)       :	コメント開始\n
*			 SBT_CEND(15)         :	コメント終了\n
*			 SBT_NONS (99)        :	NSには無関係のセクション
*
* @see		SBX_GetSbtInfo
*/
// **************************************************************************
short SBX_GetInfoType(
	FILE	*fpSBT,
	char	*pReadBuf
){
	const struct SBT_SECTION {
		short	nID;
		char	cSection[32];
	} SectionList[] = {
		{ SBT_GROUPCNT,		"[Group_Count]"		}, 
		{ SBT_GROUPNAME,	"[Group_Name]"		}, 
		{ SBT_GROUPCMNT,	"[Group_Comment]"	}, 
		{ SBT_GROUPSTART,	"[Group_Data]"		}, 
		{ SBT_BITMON_CNT,	"[BIT_AREA_COUNT]"	}, 
		{ SBT_BITMON_DATA,	"[BIT_AREA_DATA]"	}, 
		{ SBT_WATCHBIT_CNT,	"[RANDOM_BIT_COUNT]"}, 
		{ SBT_WATCHCH_CNT,	"[RANDOM_CH_COUNT]"	}, 
		{ SBT_WATCHBIT_DATA,"[RANDOM_BIT_DATA]"	}, 
		{ SBT_WATCHCH_DATA,	"[RANDOM_CH_DATA]"	}, 
		{ SBT_BITMON,		"[BIT_AREA]"		}, 
		{ SBT_WATCHMON,		"[RANDOM_AREA]"		}, 
		{ SBT_CBEGIN,		"__BEGIN__"			}, 
		{ SBT_CEND,			"__END__"			}, 
	};
	int		nLen;
	int		i;
	char*	pRet;

	/* パラメータチェック */
	if( (fpSBT==NULL) || (pReadBuf==NULL) ){
		return( SBT_END );
	}

	/* SBTファイルを１行読出し有効行かチェックする */
	pRet = fgets( pReadBuf, 1024, fpSBT );
	if( pRet == NULL ){		// 戻り値NULLならファイル終了
		return( SBT_END );
	}
	nLen = strlen( pReadBuf );
	if( pReadBuf[nLen-1] == '\n' ){
		nLen-=1;
		pReadBuf[nLen] = 0x00;
	}
	if( *pReadBuf == 0x0A ){	// 先頭が[0x0A]なら次からデータ
		memmove( &pReadBuf[0], &pReadBuf[1], (nLen+1) );
	}
	if( *pReadBuf == 0x00 ){	// 先頭がNULLなら未使用行
		return( SBT_NOUSE );
	}

	/* NS関連のセクションがあるかチェック */
	for( i = 0; i < (sizeof(SectionList)/sizeof(SectionList[0])); i++ ){
		nLen = strlen( SectionList[i].cSection );
		if( strncmp( SectionList[i].cSection, pReadBuf, nLen ) == 0 ){
			return	SectionList[i].nID;
		}
	}

	/* NSとは無関係のセクションかチェック */
	if( *pReadBuf == '[' ){
		return( SBT_NO_NS );
	}

	/* 文字列情報 */
	return( SBT_STRING );
}



// **************************************************************************
/**
* SBX_MakeGroupListの説明 \n
* SBTファイルからグループ名称を取得し、Group.lstファイルを作成する \n
* 
* @param	FILE			*fp			I:SBTファイルポインタ \n
* @param	short			nGroupCnt	I:SBTから読み込んだグループ数
*
* @return	short\n
*			 0:	Group.lst作成失敗\n
*				(SBTファイル読込み異常、ファイル作成失敗、パラメータ異常)\n
*			 1:	Group.lstファイル作成完了\n
*
* @see		DMONFUNCOnEvent
* @todo 1.	2008.08.13 [NSV810]NS15対応　/r0のﾌｧｲﾙ削除に失敗するため、直接書き込む
*/
// **************************************************************************
short SBX_MakeGroupList(
	FILE	*fpSBT,					// ファイルポインタ
	short	nGroupCnt				// グループ数
){
	ASSERT(nGroupCnt >= 0);

	short	nSection;
	short	i;
	char	cwk[1024];
	int		nWriteRet;
	FILE	*fpGRP;

	/* パラメータチェック */
	if( fpSBT==NULL ){
		return(0);
	}

	/********************************************/
	/* グループリストを作成する                 */
	/********************************************/
	/* グループ名称セクションまで読み飛ばす */
	nSection = SBT_NOUSE;
	while( nSection != SBT_GROUPNAME ){
		nSection = SBX_GetInfoType( fpSBT, cwk );
		/* グループ名称が無くてファイルの終わりならリターン */
		if ( nSection == SBT_END ){
			return( 0 );
			break;
		}
	}

	/* Group.lstファイル作成 */
	/*todo 1. 2008.08.13 [NSV810]/r0のﾌｧｲﾙ削除に失敗するため、直接書き込む*/
	//fpGRP = fopen( PATH_GRPTEMP, "w" );
	fpGRP = fopen( PATH_GRPLIST, "w" );
	if ( fpGRP == NULL ){
		return( 0 );
	}

	/* グループ名称を取得してグループリストに書込む */
	nSection = SBT_STRING;
	for( i=0 ; i<nGroupCnt ; i++ ){
		nSection = SBX_GetInfoType( fpSBT, cwk );
		/* 文字又は空行ならグループ名称として扱う */
		if ( (nSection == SBT_STRING) ||
			 (nSection == SBT_NOUSE ) ){
			strcat( cwk, "\n" );
			nWriteRet = fputs( cwk, fpGRP );
			if ( nWriteRet < 0 ){
				/*todo 1. 2008.08.13 [NSV810]/r0のﾌｧｲﾙ削除に失敗するため、直接書き込む*/
				//unlink( PATH_GRPLIST );
				fclose( fpGRP );
				/*todo 1. 2008.08.13 [NSV810]/r0のﾌｧｲﾙ削除に失敗するため、直接書き込む*/
				unlink( PATH_GRPLIST );
				return( 0 );
			}
		} else {
			/* グループ数分のグループ名称が無い */
			/*todo 1. 2008.08.13 [NSV810]/r0のﾌｧｲﾙ削除に失敗するため、直接書き込む*/
			//unlink( PATH_GRPLIST );
			fclose( fpGRP );
			/*todo 1. 2008.08.13 [NSV810]/r0のﾌｧｲﾙ削除に失敗するため、直接書き込む*/
			unlink( PATH_GRPLIST );
			return( 0 );
		}
	}

	/* グループリスト作成完了 */
	fclose( fpGRP );
	/*todo 1. 2008.08.13 [NSV810]/r0のﾌｧｲﾙ削除に失敗するため、直接書き込む*/
	//unlink( PATH_GRPLIST );
	//rename( PATH_GRPTEMP, PATH_GRPLIST );
	return( 1 );
}

// **************************************************************************
/**
* SBX_MakeGroupCommentの説明 \n
* 指定グループのグループコメント情報を取得しComment.lstを作成する\n
* 
* @param	FILE*			fpSBT			SBTファイルポインタ
* @param	short			nGroup			I:グループ番号
*
* @return	short\n
*			-1:	ファイルI/Oエラー
*			 0:	グループコメントなし、パラメータ異常\n
*			 1:	グループコメントファイル作成成功\n
*
* @see		SBX_GetMonitorInfo
*/
// **************************************************************************
short SBX_MakeGroupComment(
	FILE			*fpSBT,					// SBTファイルポインタ
	short			nGroup					// グループ番号
){
	ASSERT(nGroup >= 0);

	short	nSection;
	short	i;
	int		nWriteRet;
	char	cwk[1024];
	FILE	*fpCmnt;

	/* パラメータチェック */
	if ( fpSBT==NULL ){
		return(0);
	}

	/********************************************/
	/* グループコメントを作成する               */
	/********************************************/
	/* グループコメントセクションまで読み飛ばす */
	nSection = SBT_NOUSE;
	while( nSection != SBT_GROUPCMNT ){
		nSection = SBX_GetInfoType( fpSBT, cwk );
		/* セクションが無くてファイルの終わりならリターン */
		if ( nSection == SBT_END ){
			return( 0 );
		}
	}

	/* グループコメントを取得してグループリストに書込む */
	nSection = SBT_NOUSE;
	for( i=0 ; i<nGroup ; ){
		nSection = SBX_GetInfoType( fpSBT, cwk );
		if( nSection == SBT_CBEGIN ){
			i++;
			continue;
		}
		if( nSection == SBT_END ){
			fclose( fpCmnt );
			return( 0 );
		}
	}

	/* Comment.lstファイル作成 */
	fpCmnt = fopen( PATH_CMNTLIST, "w" );
	if ( fpCmnt == NULL ){
		return( -1 );
	}

	/* コメント文字列をComment.lstに書き込む */
	/* グループ名称を取得してグループリストに書込む */
	nSection = SBT_NOUSE;
	while( nSection != SBT_CEND ){
		/* 文字又は空行ならグループコメントとして扱う */
		nSection = SBX_GetInfoType( fpSBT, cwk );
		if ( (nSection == SBT_STRING) ||
			 (nSection == SBT_NOUSE ) ){
			strcat( cwk, "\n" );
			nWriteRet = fputs( cwk, fpCmnt );
			if ( nWriteRet < 0 ){
				fclose( fpCmnt );
				unlink( PATH_CMNTLIST );
				return( 0 );
			}
		} else if ( nSection == SBT_END ){
			/* コメント終了前にファイル終了したら異常 */
			fclose( fpCmnt );
			unlink( PATH_CMNTLIST );
			return( 0 );
		}
	}

	/* グループリスト作成完了 */
	fclose( fpCmnt );
	return( 1 );

}

/* ========================================================================= */
/*                                                                           */
/* ＳＢＴ情報の＄ＴＲへの反映・・・結果として表示処理                        */
/*                                                                           */
/* ========================================================================= */
// **************************************************************************
/**
* SBX_DispMonitorInfoの説明 \n
* 現在保持しているSwitchBoxの情報で\n
* 指定グループの表示データが読込み済みの場合は表示中データ番号の更新を行なう\n
* 読み込んでいないデータを表示する場合はSBTファイルから読込みを行なう
* 
* @param	void			*pData		デバイスモニタ用管理情報\n
*							[UF_DMON_CONF *pDmonConf]
*							（I:pDmonConf->SwBoxInfo->nMonitorType）\n
*							（O:pDmonConf->SwBoxInfo->pCH_Monitor）\n
*							（O:pDmonConf->SwBoxInfo->pWatch_Monitor）\n
*
* @return	None\n
*
* @see		SBX_SelectGroup, SBX_Scroll, SBX_ChgMonitorType
*/
// **************************************************************************
void SBX_DispMonitorInfo(
	void			*pData					// デバイスモニタ用管理情報
){
	short	nPos;		// 表示中の先頭データ番号
	short	i,j;		// ループカウンタ
	short	nCnt;		// ループ数
	short	nAddr;		// アドレスを書き出す$TRの位置
	short	nCmnt;		// コメントを書き出す$TRの位置
	short	nBit;		// ビットのON/OFF状態
	short	nBack;		// 背景色を書き出す$TRの位置
	short	nCol;		// 背景色番号
	short	nPage;		// 表示ページ番号
	short	nwk;		// ワーク
	short	nDNo;		// モニタデータ番号
	TCHAR	szType[STRING_MAX] = {0};	// モニタタイプ

	PSWBOX_BIT		pBitMon;
	PSWBOX_WATCH	pWatchMon;

	/* パラメータチェック */
	if ( pData==NULL ){
		return;
	}
	if ( NULL == pDmonConf ){
		return;
	}

	/********************************************/
	/* $TRにデータ反映                          */
	/********************************************/
	pBitMon   = pDmonConf->SboxInfo.pBit_Monitor;
	pWatchMon = pDmonConf->SboxInfo.pWatch_Monitor;
	TRACE1(("SBX_DispMonitorInfo Start!!\n"));
	if ( (pBitMon==NULL) || (pWatchMon==NULL) ){
		return;
	}

	if( pDmonConf->SboxInfo.nMonitorType == 0 ){
		/********************************************/
		/* ビットモニタの時                         */
		/********************************************/
		/* ページセット */
		LoadString( 0, IDS_DMON_SBXBITMON,  szType, sizeof(szType) );
		VLA_EvntWrite(SMEM_OM_SYS, AD_SBXDISPTYPE, 14, (short *)szType );
		if ( pDmonConf->SboxInfo.nPageBitMax > 0 ){
			nPage = pDmonConf->SboxInfo.nPageBit + 1;
		} else {
			nPage = 0;
		}
		VLA_EvntWrite(SMEM_OM_SYS, AD_SBXPAGENOW, 1, (short *)&nPage );
		VLA_EvntWrite(SMEM_OM_SYS, AD_SBXPAGEALL, 1, (short *)&pDmonConf->SboxInfo.nPageBitMax );

		/* 表示ページ番号からデータ位置を取得する */
		nPos = pDmonConf->SboxInfo.nPageBit * pDmonConf->nSboxCnt;
		/* ＣＨ情報をセット */
		for( i=0 ; i<pDmonConf->nSboxCnt ; i++ ){
			VLA_EvntWrite(SMEM_OM_SYS, AD_SBXCHADR1 +OFF_SBXCH*i, 8,  (short *)pBitMon->cDispAddr[(nPos+i)] );
			VLA_EvntWrite(SMEM_OM_SYS, AD_SBXCHCMNT1+OFF_SBXCH*i, 22, (short *)pBitMon->szCommentAddr[(nPos+i)] );
			VLA_EvntWrite(SMEM_OM_SYS, AD_SBXCHMON1 +OFF_SBXCH*i, 1,  (short *)&pBitMon->wData[(nPos+i)] );
		}
		/* 各ビットの情報をセット */
		for( i=0 ; i<pDmonConf->nSboxCnt ; i++ ){
			nDNo = nPos + i;
			/* 各ビット情報表示 */
			for( j=0 ; j<16 ; j++ ){
				nAddr = AD_SBXLSTADR1  + OFF_SBXBIT*i + OFF_SBXADR*j;	// アドレス用の$TR位置
				nCmnt = AD_SBXLSTCMNT1 + OFF_SBXBIT*i + OFF_SBXCMNT*j;	// コメント用の$TR位置
				nBack = AD_SBXLSTCOL1  + OFF_SBXBIT*i + OFF_SBXCOL*j;	// 背景色用の$TR位置
				/* TU/CUは特別 */
				if( (pBitMon->wDev[nDNo]==LDEV_TIM) || (pBitMon->wDev[nDNo]==LDEV_CNT)){
					if( (j==0) && (pBitMon->bTUCU[nDNo]=='o') ){
						nBit = 1;
					} else {
						nBit = 0;
					}
					/* 通信していいたら１ビット目だけON/OFF表示 */
					if( (j==0) && pBitMon->bComuFlg[nDNo] ){
						if( nBit ){
							strcpy( &pBitMon->cDispBit[(nDNo*16+j)][8], STR_ON );
						} else {
							strcpy( &pBitMon->cDispBit[(nDNo*16+j)][8], STR_OFF );
						}
					} else {
						pBitMon->cDispBit[(nDNo*16+j)][8] = 0x00;
					}
				} else {
					nBit = (0x0001 << j) & pBitMon->wData[nDNo];
					/* 通信していいたらON/OFF表示 */
					if( pBitMon->bComuFlg[nDNo] ){
						if( nBit ){
							strcpy( &pBitMon->cDispBit[(nDNo*16+j)][8], STR_ON );
						} else {
							strcpy( &pBitMon->cDispBit[(nDNo*16+j)][8], STR_OFF );
						}
					} else {
						pBitMon->cDispBit[(nDNo*16+j)][8] = 0x00;
					}
				}
				VLA_EvntWrite(SMEM_OM_SYS, nAddr, 8,  (short *)pBitMon->cDispBit[(nDNo*16+j)] );
				VLA_EvntWrite(SMEM_OM_SYS, nCmnt, 22, (short *)pBitMon->szCommentBit[(nDNo*16+j)] );
				if( nBit ){ nCol = 14; } // 黄色
				else      { nCol = 15; } // 白
				VLA_EvntWrite(SMEM_OM_SYS, nBack, 1,  (short *)&nCol );
			}
		}
	} else {
		/********************************************/
		/* ウォッチモニタの時                       */
		/********************************************/
		/* ページセット */
		LoadString( 0, IDS_DMON_SBXWATCHMON,  szType, sizeof(szType) );
		VLA_EvntWrite(SMEM_OM_SYS, AD_SBXDISPTYPE, 14, (short *)szType );
		if ( pDmonConf->SboxInfo.nPageWatchMax > 0 ){
			nPage = pDmonConf->SboxInfo.nPageWatch + 1;
		} else {
			nPage = 0;
		}
		/* NSV5:QVGAの場合はページ番号はスクロール時にセットしページ数は8固定 */
		if( pDmonConf->nEntMonCnt == DMON_ENTRYCNT_Q ){
			nwk = pDmonConf->nQVGAindex + 1;
			VLA_EvntWrite(SMEM_OM_SYS, AD_SBXPAGENOW, 1, (short *)&nwk );
			nwk = 8;
			VLA_EvntWrite(SMEM_OM_SYS, AD_SBXPAGEALL, 1, (short *)&nwk );
		}else{
			VLA_EvntWrite(SMEM_OM_SYS, AD_SBXPAGENOW, 1, (short *)&nPage );
			VLA_EvntWrite(SMEM_OM_SYS, AD_SBXPAGEALL, 1, (short *)&pDmonConf->SboxInfo.nPageWatchMax );
		}

		/* ビットモニタ用ＣＨ説明クリア */
		nwk = 0;
		for( i=0 ; i<pDmonConf->nSboxCnt ; i++ ){
			VLA_EvntWrite(SMEM_OM_SYS, AD_SBXCHADR1 +OFF_SBXCH*i, 1, (short *)&nwk );
			VLA_EvntWrite(SMEM_OM_SYS, AD_SBXCHCMNT1+OFF_SBXCH*i, 1, (short *)&nwk );
			VLA_EvntWrite(SMEM_OM_SYS, AD_SBXCHMON1 +OFF_SBXCH*i, 1, (short *)&nwk );
		}

		/* アドレス、コメント、モニタ結果表示 */
		if ( pDmonConf->nSboxCnt == DMON_SBOX_S ){
			/* SVGAの時・・・全データを表示する */
			/* ビットアドレス表示               */
			for( j=0 ; j<16 ; j++ ){
				nAddr = AD_SBXLSTADR1  + OFF_SBXADR*j;		// アドレス用の$TR位置
				nCmnt = AD_SBXLSTCMNT1 + OFF_SBXCMNT*j;		// コメント用の$TR位置
				nBack = AD_SBXLSTCOL1  + OFF_SBXCOL*j;		// 背景色用の$TR位置
				if( pWatchMon->nDispBitNo[j] == -1 ){
					nBit = pWatchMon->wDataBit[j];
				} else {
					nBit =  0x0001 << pWatchMon->nDispBitNo[j];
					nBit &= pWatchMon->wDataBit[j];
				}
				if( pWatchMon->bComuFlg[0] ){
					if( nBit ){
						strcpy( &pWatchMon->cDispAddrBit[j][13], STR_ON );
					} else {
						strcpy( &pWatchMon->cDispAddrBit[j][13], STR_OFF );
					}
				} else {
					pWatchMon->cDispAddrBit[j][13] = 0x00;
				}
				VLA_EvntWrite(SMEM_OM_SYS, nAddr, 8,  (short *)pWatchMon->cDispAddrBit[j] );
				VLA_EvntWrite(SMEM_OM_SYS, nCmnt, 22, (short *)pWatchMon->szCommentBit[j] );
				if( nBit ){ nCol = 14; } // 黄色
				else      { nCol = 15; } // 白
				VLA_EvntWrite(SMEM_OM_SYS, nBack, 1,  (short *)&nCol );
			}
			/* チャネルアドレス表示             */
			for( j=0 ; j<16 ; j++ ){
				nAddr = AD_SBXLSTADR2  + OFF_SBXADR*j;		// アドレス用の$TR位置
				nCmnt = AD_SBXLSTCMNT2 + OFF_SBXCMNT*j;		// コメント用の$TR位置
				nBack = AD_SBXLSTCOL2  + OFF_SBXCOL*j;		// 背景色用の$TR位置
				if( pWatchMon->bComuFlg[1] ){
					sprintf( &pWatchMon->cDispAddrCH[j][12], "%04X", pWatchMon->wDataCH[j] );
				} else {
					pWatchMon->cDispAddrCH[j][12] = 0x00;
				}
				VLA_EvntWrite(SMEM_OM_SYS, nAddr, 8,  (short *)pWatchMon->cDispAddrCH[j] );
				VLA_EvntWrite(SMEM_OM_SYS, nCmnt, 22, (short *)pWatchMon->szCommentCH[j] );
				nCol = 15;	// 白
				VLA_EvntWrite(SMEM_OM_SYS, nBack, 1,  (short *)&nCol );
			}
		} else {
			/* VGAの時・・・８アドレスずつを表示する */
			nPos = pDmonConf->SboxInfo.nPageWatch;

			/* ビットアドレス表示               */
			for( j=0 ; j<8 ; j++ ){
				nAddr = AD_SBXLSTADR1  + OFF_SBXADR*j;		// アドレス用の$TR位置
				nCmnt = AD_SBXLSTCMNT1 + OFF_SBXCMNT*j;		// コメント用の$TR位置
				nBack = AD_SBXLSTCOL1  + OFF_SBXCOL*j;		// 背景色用の$TR位置
				if( pWatchMon->nDispBitNo[j] == -1 ){
					nBit = pWatchMon->wDataBit[(nPos*8+j)];
				} else {
					nBit = (0x0001 << pWatchMon->nDispBitNo[(nPos*8+j)]) & pWatchMon->wDataBit[nPos*8+j];
				}
				if( pWatchMon->bComuFlg[0] ){
					if( nBit ){
						strcpy( &pWatchMon->cDispAddrBit[(nPos*8+j)][13], STR_ON );
					} else {
						strcpy( &pWatchMon->cDispAddrBit[(nPos*8+j)][13], STR_OFF );
					}
				} else {
					pWatchMon->cDispAddrBit[nPos*8+j][13] = 0x00;
				}
				VLA_EvntWrite(SMEM_OM_SYS, nAddr, 8,  (short *)pWatchMon->cDispAddrBit[(nPos*8+j)] );
				VLA_EvntWrite(SMEM_OM_SYS, nCmnt, 22, (short *)pWatchMon->szCommentBit[(nPos*8+j)] );
				if( nBit ){ nCol = 14; } // 黄色
				else      { nCol = 15; } // 白
				VLA_EvntWrite(SMEM_OM_SYS, nBack, 1,  (short *)&nCol );
			}
			/* チャネルアドレス表示             */
			for( j=0 ; j<8 ; j++ ){
				nAddr = AD_SBXLSTADR1  + OFF_SBXADR*8 + OFF_SBXADR*j;	// アドレス用の$TR位置
				nCmnt = AD_SBXLSTCMNT1 + OFF_SBXCMNT*8+ OFF_SBXCMNT*j;	// コメント用の$TR位置
				nBack = AD_SBXLSTCOL1  + OFF_SBXCOL*8 + OFF_SBXCOL*j;	// 背景色用の$TR位置
				if( pWatchMon->bComuFlg[1] ){
					sprintf( &pWatchMon->cDispAddrCH[(nPos*8+j)][12], "%04X", pWatchMon->wDataCH[(nPos*8+j)] );
				} else {
					pWatchMon->cDispAddrCH[(nPos*8+j)][12] = 0x00;
				}
				VLA_EvntWrite(SMEM_OM_SYS, nAddr, 8,  (short *)pWatchMon->cDispAddrCH[(nPos*8+j)] );
				VLA_EvntWrite(SMEM_OM_SYS, nCmnt, 22, (short *)pWatchMon->szCommentCH[(nPos*8+j)] );
				nCol = 15;	// 白
				VLA_EvntWrite(SMEM_OM_SYS, nBack, 1,  (short *)&nCol );
			}
		}
	}
}


/* ========================================================================= */
/*                                                                           */
/* ＳＢＴ情報のアドレス・コメント情報取得                                    */
/*                                                                           */
/* ========================================================================= */
// **************************************************************************
/**
* SBX_ClrMonitorInfoの説明 \n
* 読み込んだ情報に間違いがあった時用にバッファをクリアする\n
* 
* @param	void			*pData		デバイスモニタ用管理情報\n
*							[UF_DMON_CONF *pDmonConf]
*							（O:pDmonConf->SwBoxInfo->pCH_Monitor）\n
*							（O:pDmonConf->SwBoxInfo->pWatch_Monitor）\n
*
* @return	short\n
*			-1:	ファイルI/Oエラー
*			 0:	グループ情報更新なし（更新するデータが無い）、パラメータ異常\n
*			 1:	グループ情報更新あり\n
*
* @see		SBX_SelectGroup
*/
// **************************************************************************
void SBX_ClrMonitorInfo(
	void			*pData					// デバイスモニタ用管理情報
){
	short	i,j;
	PSWBOX_BIT		pBitMon;
	PSWBOX_WATCH	pWatchMon;
	short			nCol;

	/* パラメータチェック */
	if ( pData==NULL ){
		return;
	}
	if ( NULL == pDmonConf ){
		return;
	}

	/********************************************/
	/* モニタ情報のポインタ取得                 */
	/********************************************/
	pBitMon   = pDmonConf->SboxInfo.pBit_Monitor;
	pWatchMon = pDmonConf->SboxInfo.pWatch_Monitor;
	if ( (pBitMon==NULL) || (pWatchMon==NULL) ){
		return;
	}

	/* ビットモニタ情報クリア */
	pDmonConf->SboxInfo.nPageBit    = 0;
	pDmonConf->SboxInfo.nPageBitMax = 0;
	pDmonConf->SboxInfo.nBitCnt     = 0;
	for( i=0 ; i<MAX_BITMON ; i++ ){
		pBitMon->wDev[i]             = LDEV_NON;
		pBitMon->wData[i]            = 0;
		pBitMon->cDispAddr[i][0]     = 0x00;
		pBitMon->szCommentAddr[i][0] = 0x00;
		for( j=0 ; j<16 ; j++ ){
			pBitMon->cDispBit[(i*16+j)][0]     = 0x00;
			pBitMon->szCommentBit[(i*16+j)][0] = 0x00;
		}
	}

	/* ウォッチモニタ情報クリア */
	pDmonConf->SboxInfo.nPageWatch    = 0;
	pDmonConf->SboxInfo.nPageWatchMax = 0;
	pDmonConf->SboxInfo.nWatchBCnt    = 0;
	pDmonConf->SboxInfo.nWatchCCnt    = 0;
	for( i=0 ; i<MAX_WATCHMON ; i++ ){
		pWatchMon->wDevBit[i]         = LDEV_NON;
		pWatchMon->wDataBit[i]        = 0;
		pWatchMon->cDispAddrBit[i][0] = 0x00;
		pWatchMon->szCommentBit[i][0] = 0x00;
		pWatchMon->wDevCH[i]          = LDEV_NON;
		pWatchMon->wDataCH[i]         = 0;
		pWatchMon->cDispAddrCH[i][0]  = 0x00;
		pWatchMon->szCommentCH[i][0]  = 0x00;
	}

	return;
}

// **************************************************************************
/**
* SBX_ClrRcvDataの説明 \n
* ホストクリア用に受信結果をクリアする\n
* スイッチボックスのモニタ済みフラグはここで全てクリアする\n
* 
* @param	void			*pData		デバイスモニタ用管理情報\n
*							[UF_DMON_CONF *pDmonConf]
*							（O:pDmonConf->SwBoxInfo->pCH_Monitor）\n
*							（O:pDmonConf->SwBoxInfo->pWatch_Monitor）\n
*
* @return	なし\n
*
* @see		Dm_SelectDev
*/
// **************************************************************************
void SBX_ClrRcvData(
	void			*pData					// デバイスモニタ用管理情報
){
	short	i,j;
	PSWBOX_BIT		pBitMon;
	PSWBOX_WATCH	pWatchMon;

	/* パラメータチェック */
	if ( pData==NULL ){
		return;
	}
	if ( NULL == pDmonConf ){
		return;
	}

	/********************************************/
	/* モニタ情報のポインタ取得                 */
	/********************************************/
	pBitMon   = pDmonConf->SboxInfo.pBit_Monitor;
	pWatchMon = pDmonConf->SboxInfo.pWatch_Monitor;
	if ( (pBitMon==NULL) || (pWatchMon==NULL) ){
		return;
	}

	/* ビットモニタ情報クリア */
	memset( pBitMon->bComuFlg, 0x00, sizeof(pBitMon->bComuFlg) );
	for( i=0 ; i<MAX_BITMON ; i++ ){
		pBitMon->wData[i] = 0;
		for( j=0 ; j<16 ; j++ ){
			pBitMon->cDispBit[(i*16+j)][8] = 0x00;
		}
	}

	/* ウォッチモニタ情報クリア */
	memset( pWatchMon->bComuFlg, 0x00, sizeof(pWatchMon->bComuFlg) );
	for( i=0 ; i<MAX_WATCHMON ; i++ ){
		pWatchMon->wDataBit[i] = 0;
		pWatchMon->wDataCH[i]  = 0;
		pWatchMon->cDispAddrBit[i][13] = 0x00;
		pWatchMon->cDispAddrCH[i][13]  = 0x00;
	}

	return;
}

// **************************************************************************
/**
* SBX_GetMonitorInfoの説明 \n
* 指定グループの情報をモニタできるようにスイッチボックス用情報を更新する\n
* 指定グループの表示データが読込み済みの場合は表示中データ番号の更新を行なう\n
* 読み込んでいないデータを表示する場合はSBTファイルから読込みを行なう
* 
* @param	void			*pData		デバイスモニタ用管理情報\n
*							[UF_DMON_CONF *pDmonConf]
*							（I:pDmonConf->SwBoxInfo->nMonitorType）\n
*							（O:pDmonConf->SwBoxInfo->pCH_Monitor）\n
*							（O:pDmonConf->SwBoxInfo->pWatch_Monitor）\n
* @param	short			nGroup			I:グループ番号
* @param	short			nDataNo			I:データ番号
*
* @return	short\n
*			-1:	ファイルI/Oエラー
*			 0:	グループ情報更新なし（更新するデータが無い）、パラメータ異常\n
*			 1:	グループ情報更新あり\n
*
* @see		SBX_SelectGroup, SBX_Scroll, SBX_ChgMonitorType
*/
// **************************************************************************
short SBX_GetMonitorInfo(
	void			*pData,					// デバイスモニタ用管理情報
	FILE			*fpSBT,					// SBTファイルポインタ
	short			nGroupNo				// グループ番号
){
	ASSERT(nGroupNo >= 0);

	short	i,j;
	short	nCnt;
	short	nSection;
	short	nRet;
	char	cwk[1024];

	PSWBOX_BIT		pBitMon;

	/* パラメータチェック */
	if ( (pData==NULL) || (fpSBT==NULL) ){
		return(0);
	}
	if ( NULL == pDmonConf ){
		return	0;
	}

	/********************************************/
	/* ビットモニタ情報のポインタ取得           */
	/********************************************/
	pBitMon = pDmonConf->SboxInfo.pBit_Monitor;
	if( pBitMon == NULL ){
		return(0);
	}

	/********************************************/
	/* 欲しいグループのセクションまで読み飛ばす */
	/********************************************/
	TRACE1(("SBX_GetMonitorInfo Group=%d\n", nGroupNo));
	nSection = SBT_NOUSE;
	for( i=0 ; i<nGroupNo ; ){
		nSection = SBX_GetInfoType( fpSBT, cwk );
		if( nSection == SBT_GROUPSTART ){
			i++;
			continue;
		}
		if( nSection == SBT_END ){
			return( 0 );
		}
	}

	/* データ数初期化 */
	pDmonConf->SboxInfo.nBitCnt    = 0;
	pDmonConf->SboxInfo.nWatchBCnt = 0;
	pDmonConf->SboxInfo.nWatchCCnt = 0;

	/********************************************/
	/* ビットモニタを取得する                   */
	/********************************************/
	/* ビットモニタ情報有無チェック */
	nSection = SBT_NOUSE;
	while( 1 ){
		nSection = SBX_GetInfoType( fpSBT, cwk );
		if ( nSection == SBT_END ){
			return( 0 );
		} else if ( nSection == SBT_BITMON ){
			break;
		}
	}

	if ( nSection == SBT_BITMON ){
	
		/* ビットモニタのアドレス数を取得する */
		/* 取得失敗又は0～6の数値でなければSBT読み込み異常とする */
		nRet = SBX_GetCount( fpSBT, SBT_BITMON_CNT, &(pDmonConf->SboxInfo.nBitCnt) );
		TRACE1(("nRet=%d, Cnt=%d\n", nRet, pDmonConf->SboxInfo.nBitCnt));
		if ( (nRet == 0) ||
			 (pDmonConf->SboxInfo.nBitCnt < 0) ||
			 (pDmonConf->SboxInfo.nBitCnt > MAX_BITMON) ){
			return( 0 );
		}

		/* ビットアドレス数分の情報を取り出す */
		for( i=0 ; i<pDmonConf->SboxInfo.nBitCnt ; i++ ){

			/* ビットモニタ情報有無チェック */
			nRet = SBX_ChkSection( fpSBT, SBT_BITMON_DATA );
			if ( nRet == 0 ){
				return( 0 );
			}
			/* ビットモニタのアドレス取得 */
			nSection = SBX_GetInfoType( fpSBT, cwk );
			if( nSection != SBT_STRING ){
				return( 0 );
			}
			nRet = SBX_SetBit_Addr( pDmonConf, i, cwk );
			if ( nRet == 0 ){
				return( 0 );
			}

			if( (pBitMon->wDev[i]==LDEV_TIM) || (pBitMon->wDev[i]==LDEV_CNT)){
				nCnt = 1;
			} else {
				nCnt = 16;
			}
			/* ビットモニタの各ビットのコメントを取得 */
			for( j=0 ; j<nCnt ; j++ ){
				nSection = SBX_GetInfoType( fpSBT, cwk );
				if( nSection != SBT_STRING ){
					return( 0 );
				}
				nRet = SBX_SetBit_Info( pDmonConf, i, j, cwk );
				if( nSection == 0 ){
					return( 0 );
				}
			}
		}
	}

	/********************************************/
	/* ウォッチモニタを取得する                 */
	/********************************************/
	/* ウォッチモニタ情報[RANDOM_AREA]有無チェック */
	if ( nSection != SBT_WATCHMON ){
		while( 1 ){
			nSection = SBX_GetInfoType( fpSBT, cwk );
			/* 終了か別のグループならエラー */
			if ( (nSection==SBT_END) || (nSection==SBT_GROUPSTART) ){
				return( 0 );
			} else if ( nSection == SBT_WATCHMON ){
				break;
			}
		}
	}
	if ( nSection == SBT_WATCHMON ){
	
		/* ウォッチモニタのビットアドレス数を取得する */
		/* 取得失敗又は0～16の数値でなければSBT読み込み異常とする */
		nRet = SBX_GetCount( fpSBT, SBT_WATCHBIT_CNT, &(pDmonConf->SboxInfo.nWatchBCnt) );
		if ( (nRet == 0) ||
			 (pDmonConf->SboxInfo.nWatchBCnt < 0) ||
			 (pDmonConf->SboxInfo.nWatchBCnt > MAX_WATCHMON) ){
			return( 0 );
		}

		/* ウォッチモニタのＣＨアドレス数を取得する */
		/* 取得失敗又は0～16の数値でなければSBT読み込み異常とする */
		nRet = SBX_GetCount( fpSBT, SBT_WATCHCH_CNT, &(pDmonConf->SboxInfo.nWatchCCnt) );
		if ( (nRet == 0) ||
			 (pDmonConf->SboxInfo.nWatchCCnt < 0) ||
			 (pDmonConf->SboxInfo.nWatchCCnt > MAX_WATCHMON) ){
			return( 0 );
		}

		/* ビットアドレス数分の情報を取り出す */
		if( pDmonConf->SboxInfo.nWatchBCnt > 0 ){
			/* ビット情報有無チェック */
			nRet = SBX_ChkSection( fpSBT, SBT_WATCHBIT_DATA );
			if ( nRet == 0 ){
				return( 0 );
			}

			for( i=0 ; i<pDmonConf->SboxInfo.nWatchBCnt ; i++ ){
				/* ビットモニタのアドレス取得 */
				nSection = SBX_GetInfoType( fpSBT, cwk );
				if( nSection != SBT_STRING ){
					return( 0 );
				}
				nRet = SBX_SetWatch_Bit( pDmonConf, i, cwk );
				if( nRet == 0 ){
					return( 0 );
				}
			}
		}

		/* チャネルアドレス数分の情報を取り出す */
		if( pDmonConf->SboxInfo.nWatchCCnt > 0 ){
			/* ビット情報有無チェック */
			nRet = SBX_ChkSection( fpSBT, SBT_WATCHCH_DATA );
			if ( nRet == 0 ){
				return( 0 );
			}

			for( i=0 ; i<pDmonConf->SboxInfo.nWatchCCnt ; i++ ){
				/* ビットモニタのアドレス取得 */
				nSection = SBX_GetInfoType( fpSBT, cwk );
				if( nSection != SBT_STRING ){
					return( 0 );
				}
				nRet = SBX_SetWatch_CH( pDmonConf, i, cwk );
				if( nRet == 0 ){
					return( 0 );
				}
			}
		}
	}

	/********************************************/
	/* ページ数を取得する                       */
	/********************************************/
	SBX_GetPage( pDmonConf );

	return( 1 );
}
