/**
* @file SbxMain.cpp
* デバイスモニタのスイッチボックス機能の関数群 \n
* 主にイベントから直接呼び出される関数
* ・SBTファイル選択 \n
* ・グループ選択 \n
* ・アドレス変更（スクロール） \n
* ・ステータス変更 \n
* ・モニタタイプ変更 \n
*/

// ============================================================================
/// [NSV800] 20080324 デバイスモニタのCJ2対応：定数リネーム

#include "nsbs.h"
#if 0
#include <windows.h>
#include <winuser.h>
#include <tchar.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define	_OPT_PROTOS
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
// #include <modes.h>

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

// ==========================================================================
//	関数宣言
// ==========================================================================

// ==========================================================================
//	変数宣言
// ==========================================================================
extern UF_DMON_CONF	*pDmonConf;					/* デバイスモニタ管理情報	*/
extern HWND			hWndSys;					/* ベース画面のハンドル		*/

// **************************************************************************
/**
* SBX_Initの説明 \n
* SwitchBox画面表示用の領域を確保する\n
*   [前の情報を復活する]\n
*   ・SBTファイル保持無し ：全てクリア\n
*   ・グループ選択無し　　：ファイル名、グループ数以外をクリア\n
*
* 
* @param	UF_DMON_CONF	pDmonConf		外部変数\n
*							（O:pDmonConf->SboxInfo.pBit_Monitor）\n
*							（O:pDmonConf->SboxInfo.pWatch_Monitor）\n
*
* @return	short\n
*			 0:	SwitchBox領域確保失敗\n
*			 1:	SwitchBox領域確保成功\n
*
* @see		DMONFUNCInit
* @note		NSV5:QVGA用にﾌﾚｰﾑ位置を算出して$TR書き込む処理を追加
*/
// **************************************************************************
short SBX_Init(
){
	char	*pChk;
	short	i,j;
	short	nret;
	short	nwk;
	short	nGrp = 0;
	short	nPageBit = 0;
	short	nPageWatch = 0;
	short	nDataSet = SBX_KEEP_NOT;
	short	nFrameIdx[8] = { 0, 1, 0, 1, 2, 3, 2, 3 };

	/* 外部変数チェック */
	if ( pDmonConf == NULL ){ return(0); }

	/* ビットモニタ領域を確保 */
	pDmonConf->SboxInfo.pBit_Monitor = (PSWBOX_BIT)calloc( sizeof(SWBOX_BIT), 1 );
	if( pDmonConf->SboxInfo.pBit_Monitor == NULL ){
		pDmonConf->SboxInfo.pWatch_Monitor = NULL;
		return( 0 );
	}

	/* ウォッチモニタ領域を確保 */
	pDmonConf->SboxInfo.pWatch_Monitor = (PSWBOX_WATCH)calloc( sizeof(SWBOX_WATCH), 1 );
	if( pDmonConf->SboxInfo.pWatch_Monitor == NULL ){
		free( pDmonConf->SboxInfo.pBit_Monitor );
		pDmonConf->SboxInfo.pBit_Monitor = NULL;
		return( 0 );
	}

	/* ===== 前回設定されていた情報を復活させる ========== */
	if( pDmonConf->SboxInfo.cSbtFilePath[0] == '/' ){
		/* ファイル名とグループ名を$TRに書き出す */
		pChk = strchr( &pDmonConf->SboxInfo.cSbtFilePath[1], '/' );
		if( pChk == NULL ){
			goto SBXINIT;
		}
		VLA_EvntWrite(SMEM_OM_SYS, AD_SELSBTNO,   1,  (short *)&pDmonConf->SboxInfo.nSbtNo);
		VLA_EvntWrite(SMEM_OM_SYS, AD_SELSBTNAME, 22, (short *)&pChk[1] );
		/* 初期化処理でクリアされる情報を保持しておく */
		nGrp       = pDmonConf->SboxInfo.nGroupNo;
		nPageBit   = pDmonConf->SboxInfo.nPageBit;
		nPageWatch = pDmonConf->SboxInfo.nPageWatch;
		/* 保持しているSBTファイルを選択 */
		nret = SBX_SelectSBT();
		if( nret==1 ){
			nDataSet = SBX_KEEP_SBT;
			VLA_EvntWrite(SMEM_OM_SYS, AD_SBXSBTFILE, 22, (short *)&pChk[1] );
			/* グループ選択済みか確認 */
			if( nGrp>0 ){
				nGrp -= 1;
				pDmonConf->SboxInfo.nGroupNo = 0;
				VLA_EvntWrite(SMEM_OM_SYS, AD_SELGRPNO,  1,  (short *)&nGrp );
				VLA_EvntWrite(SMEM_OM_SYS, AD_SELSBTNAME,20, (short *)pDmonConf->SboxInfo.szGroup );
				/* 保持しているグループ番号を選択 */
				nret = SBX_SelectGroup();
				if( nret == 1 ){
					nDataSet = SBX_KEEP_GROUP;
					/* V30_DB_5048 ビットモニタのページを復活させる */
					if( pDmonConf->SboxInfo.nPageBitMax <= 0 ){
						pDmonConf->SboxInfo.nPageBit = 0;
					} else {
						pDmonConf->SboxInfo.nPageBit = min(nPageBit, (pDmonConf->SboxInfo.nPageBitMax-1));
					}
					/* V30_DB_5048 ウォッチモニタのページを復活させる */
					/* NSV5:QVGAの場合はﾌﾚｰﾑ位置を算出する */
					if( pDmonConf->nEntMonCnt == DMON_ENTRYCNT_Q &&
						pDmonConf->SboxInfo.nMonitorType == 1    ){
						if( pDmonConf->nQVGAindex < 0 && pDmonConf->nQVGAindex >= 8 ){
							pDmonConf->nQVGAindex = 0;
						}
						nwk = nFrameIdx[pDmonConf->nQVGAindex];
						VLA_EvntWrite(SMEM_OM_SYS, AD_SBXFRAME, 1, &nwk);
					}
					if( pDmonConf->SboxInfo.nPageWatchMax <= 0 ){
						pDmonConf->SboxInfo.nPageWatch = 0;
					} else {
						pDmonConf->SboxInfo.nPageWatch = min(nPageWatch,(pDmonConf->SboxInfo.nPageWatchMax-1));
					}
				}
			}
		}
	}

SBXINIT:
	if( nDataSet < SBX_KEEP_GROUP ){
		/* 前情報が無い時はクリアする */
		nwk = 0;
		if( nDataSet == SBX_KEEP_NOT  ){
			/* SBTファイル名保持が無い時にクリアする情報 */
			VLA_EvntWrite(SMEM_OM_SYS, AD_SBXSBTFILE, 1, (short *)&nwk );
			pDmonConf->SboxInfo.cSbtFilePath[0] = 0x00;
			pDmonConf->SboxInfo.nGroupCnt = 0;
		}
		/* グループ選択が無い時にクリアする情報 */
		VLA_EvntWrite(SMEM_OM_SYS, AD_SBXGROUP,   1, (short *)&nwk );
		pDmonConf->SboxInfo.szGroup[0]      = 0x0000;
		pDmonConf->SboxInfo.nGroupNo        = 0;
		pDmonConf->SboxInfo.nMonitorType    = 0;
		pDmonConf->SboxInfo.nBitCnt         = 0;
		pDmonConf->SboxInfo.nWatchBCnt      = 0;
		pDmonConf->SboxInfo.nWatchCCnt      = 0;
		pDmonConf->SboxInfo.nPageBit        = 0;
		pDmonConf->SboxInfo.nPageWatch      = 0;
		pDmonConf->SboxInfo.nPageBitMax     = 0;
		pDmonConf->SboxInfo.nPageWatchMax   = 0;
		SBX_ClrMonitorInfo( pDmonConf );
	}
	VLA_EvntWrite(SMEM_OM_SYS, AD_SBXMONMODE, 1, (short *)&pDmonConf->SboxInfo.nMonitorType );
	SBX_DispMonitorInfo( pDmonConf );

	return( 1 );
}

// **************************************************************************
/**
* SBX_Quitの説明 \n
* SwitchBox画面表示用の領域を解放する\n
* 
* @param	UF_DMON_CONF	pDmonConf		外部変数\n
*							（I/O:pDmonConf->SboxInfo.pBit_Monitor）\n
*							（I/O:pDmonConf->SboxInfo.pWatch_Monitor）\n
*
* @return	None\n
*
* @see		DMONFUNCQuit
*/
// **************************************************************************
void SBX_Quit(
){
	/* 外部変数チェック */
	if ( pDmonConf == NULL ){ return; }

	/* ファイル削除 */
	unlink( PATH_SBTLIST );
	unlink( PATH_GRPLIST );
	unlink( PATH_CMNTLIST );

	/* SwitchBox領域を解放 */
	if ( pDmonConf->SboxInfo.pBit_Monitor != NULL ){
		free( pDmonConf->SboxInfo.pBit_Monitor );
		pDmonConf->SboxInfo.pBit_Monitor = NULL;
	}
	if ( pDmonConf->SboxInfo.pWatch_Monitor != NULL ){
		free( pDmonConf->SboxInfo.pWatch_Monitor );
		pDmonConf->SboxInfo.pWatch_Monitor = NULL;
	}

	return;
}

// **************************************************************************
/**
* SBX_Checkの説明 \n
* SwitchBox画面表示用の領域有無を確認する\n
* 
* @param	UF_DMON_CONF	pDmonConf		外部変数\n
*							（I:pDmonConf->SboxInfo.pBit_Monitor）\n
*							（I:pDmonConf->SboxInfo.pWatch_Monitor）\n
*
* @return	short\n
*			 0:	SwitchBox領域なし\n
*			 1:	SwitchBox領域あり\n
*
* @see		DMONFUNCOnEvent
*/
// **************************************************************************
short SBX_Check(
){
	/* 外部変数チェック */
	if ( pDmonConf == NULL ){ return(0); }

	/* SwitchBox領域を確認 */
	if ( (pDmonConf->SboxInfo.pBit_Monitor   == NULL) ||
		 (pDmonConf->SboxInfo.pWatch_Monitor == NULL) ){
		return( 0 );
	}
	return( 1 );
}

// **************************************************************************
/**
* SBX_MakeSBTListの説明 \n
* SwitchBox画面の「ファイル名」選択時に呼び出される\n
* SBTファイル選択画面表示前にSBTファイルを検索し、SBT.lstファイルを作成する \n
* 
* @param	UF_DMON_CONF	pDmonConf		外部変数\n
*							（O:pDmonConf->SboxInfo.nFrom1Cnt）\n
*							（O:pDmonConf->SboxInfo.nFrom2Cnt）\n
*							（O:pDmonConf->SboxInfo.nMemCardCnt）\n
*
* @return	short\n
*			-2:	外部変数異常
*			-1:	ファイル関連異常
*			 0:	SBT.lst未作成（既にSBT.lst有り）\n
*			 1:	SBT.lst作成\n
*
* @see		DMONFUNCOnEvent
*/
// **************************************************************************
short SBX_MakeSBTList(
){
	int		nWriteRet;
	short	nRet;
	short	nFileNo;
	short	i;
	char	cFileName[MAX_PATH];
	FILE	*fp;

	/* 外部変数チェック */
	if ( pDmonConf == NULL ){ return(-2); }

	/* SBT.lstが既に存在する場合は作成しない */
	if (access(PATH_SBTLIST, 0) == 0) {
		return(0);
	}

	/* SBT.lstを作成する */
	fp = fopen( PATH_SBTLIST, "w" );
	if ( fp == NULL ){
		return( -1 );
	}

	/* SBTファイル数を初期化する */
	pDmonConf->SboxInfo.nFrom1Cnt   = 0;
	pDmonConf->SboxInfo.nFrom2Cnt   = 0;
	pDmonConf->SboxInfo.nMemCardCnt = 0;

	/* fr1を検索しSBT.lstへ書き出す */
	nFileNo = 0;
	nRet = SerchFile( nFileNo, 1, "SBT", cFileName );
	while( nRet==1 ){
		strcat( cFileName, "\n" );
		nWriteRet = fputs( cFileName, fp );
		/* 書込み異常確認 */
		if ( nWriteRet < 0 ){
			fclose( fp );
			unlink( PATH_SBTLIST );
			return( -1 );
		}
		nFileNo += 1;
		nRet = SerchFile( nFileNo, 1, "SBT", cFileName );
	}
	pDmonConf->SboxInfo.nFrom1Cnt = nFileNo;

	/* fr2を検索するしSBT.lstへ書き出す */
	nFileNo = 0;
	nRet = SerchFile( nFileNo, 2, "SBT", cFileName );
	while( nRet==1 ){
		strcat( cFileName, "\n" );
		nWriteRet = fputs( cFileName, fp );
		/* 書込み異常確認 */
		if ( nWriteRet < 0 ){
			pDmonConf->SboxInfo.nFrom1Cnt = 0;
			fclose( fp );
			unlink( PATH_SBTLIST );
			return( -1 );
		}
		nFileNo += 1;
		nRet = SerchFile( nFileNo, 2, "SBT", cFileName );
	}
	pDmonConf->SboxInfo.nFrom2Cnt = nFileNo;

	/* at0を検索するしSBT.lstへ書き出す */
	nFileNo = 0;
	nRet = SerchFile( nFileNo, 3, "SBT", cFileName );
	while( nRet==1 ){
		strcat( cFileName, "\n" );
		nWriteRet = fputs( cFileName, fp );
		/* 書込み異常確認 */
		if ( nWriteRet < 0 ){
			pDmonConf->SboxInfo.nFrom1Cnt = 0;
			pDmonConf->SboxInfo.nFrom2Cnt = 0;
			fclose( fp );
			unlink( PATH_SBTLIST );
			return( -1 );
		}
		nFileNo += 1;
		nRet = SerchFile( nFileNo, 1, "SBT", cFileName );
	}
	pDmonConf->SboxInfo.nMemCardCnt = nFileNo;

	/* SBTファイル検索完了、SBT.lst作成完了 */
	fclose( fp );
	return( 1 );
}

// **************************************************************************
/**
* SBX_SelectSBTの説明 \n
* SwitchBoxのファイル選択画面の「選択」押下時に呼び出される\n
* 選択したSBTファイルのグループ有無を確認してグループが有ればグループ数を\n
* スイッチボックス用データ領域に保存して、グループリストを作成する \n
* SBT読み込み失敗時はファイル関連情報をクリアする \n
* 
* 
* @param	UF_DMON_CONF	pDmonConf		外部変数\n
*							（O:pDmonConf->SboxInfo->cSbtFilePath）\n
*							（O:pDmonConf->SboxInfo->nGroupCnt）\n
*
* @return	short\n
*			-2:	外部変数異常\n
*			 0:	グループ無し－SBTファイル読み出し異常\n
*			 1:	グループ有り\n
*
* @see		DMONFUNCOnEvent
*/
// **************************************************************************
short	SBX_SelectSBT(
){
	int		nWriteRet;
	short	nSection;
	short	nRet;					// 戻り値
	short	nSbtNo;
	short	nDriveNo;
	short	nGroupCnt;
	short	i;
	FILE	*fpSBT;
	char	*pRet;
	char	cwk[1024];

	/* 外部変数チェック */
	if ( pDmonConf == NULL ){ return(-2); }

	/* グループ数を初期化 */
	nGroupCnt = 0;

	/********************************************/
	/* ファイル名、ドライブ種別を判断する       */
	/********************************************/
	/* $TRから選択したSBTファイル名称を取得する */
	VLA_EvntRead(SMEM_OM_SYS,AD_SELSBTNAME,22,(short *)&cwk);
	TRACE1(("%s\n", cwk));

	/* 選択されたファイル番号からドライブを判断する */
	nSbtNo = -1;
	VLA_EvntRead(SMEM_OM_SYS,AD_SELSBTNO,2,&nSbtNo);
	if( nSbtNo < 0 ){
		return( 0 );
	} else if( nSbtNo < pDmonConf->SboxInfo.nFrom1Cnt ){
		strcpy( pDmonConf->SboxInfo.cSbtFilePath, "/ro_fr1/" );	// fr1にファイルがある
	} else if ( nSbtNo < 
				(pDmonConf->SboxInfo.nFrom1Cnt+pDmonConf->SboxInfo.nFrom2Cnt) ){
		strcpy( pDmonConf->SboxInfo.cSbtFilePath, "/ro_fr2/" );	// fr2にファイルがある
	} else {
		strcpy( pDmonConf->SboxInfo.cSbtFilePath, "/at0/" );		// at0にファイルがある
	}

	/********************************************/
	/* SBTファイルのパスを作成してオープンする  */
	/********************************************/
	strcat( pDmonConf->SboxInfo.cSbtFilePath, cwk );
	fpSBT = fopen( pDmonConf->SboxInfo.cSbtFilePath, "r" );
	if ( fpSBT == NULL ){
		return( 0 );
	}
	VLA_EvntWrite(SMEM_OM_SYS, AD_SBXSBTFILE, 16, (short *)&cwk );
	pDmonConf->SboxInfo.nSbtNo = nSbtNo;

	/********************************************/
	/* グループ数を取得する                     */
	/********************************************/
	/* グループ数セクションまで読み飛ばす */
	nSection = SBT_NOUSE;
	while( nSection != SBT_GROUPCNT ){
		nSection = SBX_GetInfoType( fpSBT, cwk );
		if ( nSection == SBT_END ){
			goto SBTERR;
		}
	}

	/* グループ数取得 */
	while( 1 ){
		nSection = SBX_GetInfoType( fpSBT, cwk );
		if ( nSection == SBT_END ){		// 見つける前に終了したら[無し]と判断する
			goto SBTERR;
		}
		if ( nSection != SBT_NOUSE ){
			break;
		}
	}
	if( nSection == SBT_STRING ){
		nGroupCnt = atoi( cwk );
	}

	/* グループ数が[0以下]または[101以上]ならグループ無し・・・異常扱い */
	if( (nGroupCnt < 1) || (nGroupCnt > MAX_GROUP_CNT) ){
		goto SBTERR;
	}

	/********************************************/
	/* グループ名称リストを作成する             */
	/********************************************/
	TRACE1(("Make Group List (%d)\n", nGroupCnt));
	nRet = SBX_MakeGroupList( fpSBT, nGroupCnt );

	/* 終了 */
	if( nRet == 1 ){
		fclose( fpSBT );
		/* 今のグループ情報をクリアする */
		pDmonConf->SboxInfo.nGroupNo = 0;
		memset( cwk, 0x00, 10*sizeof(short) );
		VLA_EvntWrite(SMEM_OM_SYS, AD_SBXGROUP, 10, (short *)&cwk );
		SBX_ClrMonitorInfo( pDmonConf );
		SBX_DispMonitorInfo( pDmonConf );
	
		/* グループリスト情報更新 */
		pDmonConf->SboxInfo.nGroupCnt = nGroupCnt;
		return( 1 );
	}

/* ===== エラー時終了処理 ===== */
SBTERR:
	/* ファイルクローズ */
	fclose( fpSBT );
	/* ファイル情報をクリアする */
	pDmonConf->SboxInfo.nGroupNo = 0;
	pDmonConf->SboxInfo.nGroupCnt = 0;
	pDmonConf->SboxInfo.cSbtFilePath[0] = 0x00;
	memset( cwk, 0x00, 10*sizeof(short) );
	VLA_EvntWrite(SMEM_OM_SYS, AD_SBXSBTFILE, 10, (short *)&cwk );
	VLA_EvntWrite(SMEM_OM_SYS, AD_SBXGROUP,   20, (short *)&cwk );
	SBX_ClrMonitorInfo( pDmonConf );
	SBX_DispMonitorInfo( pDmonConf );
	unlink( PATH_GRPLIST );
	unlink( PATH_CMNTLIST );
	return( 0 );

}

// **************************************************************************
/**
* SBX_SelectGroupの説明 \n
* SwitchBoxのグループ選択画面の「選択」押下時に呼び出される\n
* ・SBTファイルからグループに関連する情報を取得する \n
* ・グループ一覧のリスト表示部品でグループが存在しない行を選択して［選択］\n
*	ボタンを押下した場合はグループ無効とする \n
* ・グループ名称が存在するのみでグループ情報が無い場合はグループ情報無効とする\n
* 
* @param	UF_DMON_CONF	pDmonConf		外部変数\n
*							（O:pDmonConf->SboxInfo->nGroup）\n
*							（O:pDmonConf->SboxInfo->szGroup）\n
*
* @return	short\n
*			-2 :	外部変数異常
*			-1 :	SBTファイルオープンエラー\n
*			 0 :	グループ無効（指定されたグループは無い）\n
*			 1 :	グループ情報取得成功（モニタ情報取得成功）\n
*
* @see		DMONFUNCOnEvent
*/
// **************************************************************************
short SBX_SelectGroup(
){
	short	nGroupNo;
	BOOL	bRet;
	FILE	*fpSBT;
	TCHAR	szGroup[32];
	char	cwk[1024];

	/* 外部変数チェック */
	if ( pDmonConf == NULL ){ return(-2); }

	/********************************************/
	/* グループ番号、名称を取得する             */
	/********************************************/
	nGroupNo = -1;
	VLA_EvntRead(SMEM_OM_SYS,AD_SELGRPNO,2,&nGroupNo);
	if( (nGroupNo<0) || (nGroupNo>99) ){	// グループ数異常
		return( 0 );
	}
	nGroupNo += 1;

	/* SBTファイルのグループ数より大きい */
	TRACE1(("\nGroupNo=%d, GroupCnt=%d\n",
			nGroupNo, pDmonConf->SboxInfo.nGroupCnt));
	if( nGroupNo > pDmonConf->SboxInfo.nGroupCnt ){
		return( 0 );
	}
	if( nGroupNo == pDmonConf->SboxInfo.nGroupNo ){
		return( 1 );
	}
	pDmonConf->SboxInfo.nGroupNo = nGroupNo;

	VLA_EvntRead(SMEM_OM_SYS,AD_SELSBTNAME,20,(short *)&szGroup);
	szGroup[20]=0x0000;

	/********************************************/
	/* SBTファイルをオープンする                */
	/********************************************/
	fpSBT = fopen( pDmonConf->SboxInfo.cSbtFilePath, "r" );
	if ( fpSBT == NULL ){					// ファイルオープン異常
		return( -1 );
	}

	/********************************************/
	/* グループコメントからComment.lstを作成    */
	/* 選択したグループのモニタ情報を取得		*/
	/* いずれか失敗したらモニタ情報をクリアする */
	/********************************************/
	/* Comment.lstを作成 */
	bRet = SBX_MakeGroupComment( fpSBT, nGroupNo );
	if( bRet == TRUE ){
		/* 今の情報をクリア */
		SBX_ClrMonitorInfo( pDmonConf );
		/* モニタ情報を取得 */
		bRet = SBX_GetMonitorInfo( pDmonConf, fpSBT, nGroupNo );
	}
	/* ファイルクローズ */
	fclose( fpSBT );

	/* 失敗時はモニタ情報をクリア */
	TRACE1(("Get Info bRet=%d\n", bRet));
	if ( bRet == FALSE ){
		pDmonConf->SboxInfo.nGroupNo = 0;
		memset( szGroup, 0x00, 20*sizeof(TCHAR) );
		SBX_ClrMonitorInfo( pDmonConf );
	}

	/********************************************/
	/* $TRにデータ反映                          */
	/********************************************/
	VLA_EvntWrite(SMEM_OM_SYS,AD_SBXGROUP,20,(short *)szGroup);
	//_tcscpy( pDmonConf->SboxInfo.szGroup, szGroup );
	wcscpy( pDmonConf->SboxInfo.szGroup, szGroup );
	SBX_DispMonitorInfo( pDmonConf );

	/* 指定グループの取得完了！ */
	return( (short)bRet );
}

// **************************************************************************
/**
* SBX_Scroll_QVGAの説明 (NSV5で追加)\n
* ・SwitchBoxのウォッチモニタ画面で［＜］［＞］ボタンを押下し表示するモニタ\n
*	アドレスを変更する場合のQVGA画面専用処理\n
* ・QVGA画面はフレームもあるのでページとフレームを同時に切り替える\n
*	画面上のアドレスはVGA画面と同様でありページ・フレームの組み合わせが8種類 \n
*	であることを前提とする\n
* 
* @param	short			nScroll			I:スクロール方向\n
*											0=戻る方向［＜］\n
*											1=進む方向［＞］\n
* @param	UF_DMON_CONF	pDmonConf		外部変数\n
*							（I/O:pDmonConf->SboxInfo->nPageWatch）\n
*
* @return	BOOL\n
*			FALSE:	ページ変更無し\n
*			TRUE:	ページ変更有り\n
*
* @see		SBX_Scroll
*/
// **************************************************************************
#define QVGA_WATCH_COUNT	8
BOOL SBX_Scroll_QVGA(
	short		nScroll				// スクロール方向
){
	short nFrame;					// フレーム
	short nPage;					// ページ
	short i;						// カウンタ
	short nCheck;					// 現在のページ・フレーム
	BOOL  bChange = FALSE;

	/* ページ・フレーム順情報 */
	/* 10の位＝ページ番号     */
	/*  1の位＝フレーム番号   */
	short nList[QVGA_WATCH_COUNT] = { 0, 1, 10, 11, 2, 3, 12, 13 };

	/* 現在のページ・フレーム番号取得 */
	VLA_EvntRead (SMEM_OM_SYS,AD_SBXFRAME,1,&nFrame);
	nPage = pDmonConf->SboxInfo.nPageWatch;

	/* 現在のページ・フレーム順のインデックスを求める */
	nCheck = nPage*10 + nFrame;
	for( i=0 ; i<QVGA_WATCH_COUNT ; i++ ){
		if( nList[i] == nCheck ){ break; }
	}

	/* インデックスが無ければ更新無し */
	if( i == QVGA_WATCH_COUNT ){
		return( bChange );
	}

	/* 次のインデックスを求めてページ・フレーム番号を取り出す */
	if( nScroll == 0 ){					/* 戻る方向 */
		if( i == 0 ){
			i=(QVGA_WATCH_COUNT-1);
		}else{
			i-=1;
		}
	}else{								/* 進む方向 */
		if( i == (QVGA_WATCH_COUNT-1) ){
			i=0;
		}else{
			i+=1;
		}
	}
	nPage  = nList[i]/10;
	nFrame = nList[i]%10;

	/* ページ・フレーム番号を更新する */
	if( pDmonConf->SboxInfo.nPageWatch != nPage ){
		pDmonConf->SboxInfo.nPageWatch = nPage;
		bChange = TRUE;
	}
	pDmonConf->nQVGAindex = i;
	nPage = i+1;
	VLA_EvntWrite(SMEM_OM_SYS, AD_SBXPAGENOW, 1, &nPage );
	VLA_EvntWrite(SMEM_OM_SYS, AD_SBXFRAME,   1, &nFrame);

	return( bChange );
}

// **************************************************************************
/**
* SBX_Scrollの説明 \n
* ・SwitchBox画面で［＜］［＞］ボタンを押下しモニタするアドレスを変更する\n
*   場合に呼び出される \n
* ・メモリ内に情報を保持していれば、SBTファイルは読み込まない\n
*	メモリ内に情報を保持していない場合はSBTファイルから情報を取得する \n
* ・スクロール結果を$TRに書き出すことで反映する\n
* 
* @param	short			nScroll			I:スクロール方向\n
*											0=前側［＜］\n
*											1=後側［＞］\n
* @param	UF_DMON_CONF	pDmonConf		外部変数\n
*							（I:pDmonConf->SboxInfo->nMonitorType）\n
*							（O:pDmonConf->SboxInfo->nPageCH）\n
*							（O:pDmonConf->SboxInfo->nPageWatch）\n
*							（I/O:pDmonConf->SboxInfo->pCH_Monitor）\n
*							（I/O:pDmonConf->SboxInfo->pWatch_Monitor）\n
*
* @return	BOOL\n
*			FALSE:	スクロール不可（指定された方向にはこれ以上データは無い）\n
*			TRUE:	スクロール成功（指定された方向にスクロールしデータ更新）\n
*
* @see		DMONFUNCOnEvent
* @note		NSV5:QVGA用にﾌﾚｰﾑとﾍﾟｰｼﾞを組み合わせたスクロール処理を追加
*/
// **************************************************************************
BOOL SBX_Scroll(
	short		nScroll						// スクロール方向
){
	short nCheck;
	BOOL  bChange = FALSE;

	/*パラメータチェック */
	if ( pDmonConf == NULL ){ return(FALSE); }
	if ( (nScroll != 0) && (nScroll != 1) ){
		return( FALSE );
	}

	if( pDmonConf->SboxInfo.nMonitorType == 0 ){
		/* ビットモニタの場合 */
		if ( pDmonConf->SboxInfo.nPageBitMax == 0 ){
			return( FALSE );
		}
		if( nScroll == 0 ){
			/* スクロールアップならページ番号をマイナス */
			/* ０ページ表示中は処理しない               */
			if ( pDmonConf->SboxInfo.nPageBit > 0 ){
				pDmonConf->SboxInfo.nPageBit -= 1;
				bChange = TRUE;
			}
		} else {
			/* ページ変更をするか確認       */
			/* 最大ページ表示中は処理しない */
			if ( (pDmonConf->SboxInfo.nPageBit+1) < pDmonConf->SboxInfo.nPageBitMax ){
				pDmonConf->SboxInfo.nPageBit += 1;
				bChange = TRUE;
			}
		}
	} else if ( pDmonConf->SboxInfo.nMonitorType == 1 ){
		/* ウオッチモニタの場合 */
		if ( pDmonConf->SboxInfo.nPageWatchMax==0 ){
			return( FALSE );
		}
		/* NSV5:QVGAの場合は専用のスクロール処理を行う */
		if( pDmonConf->nEntMonCnt == DMON_ENTRYCNT_Q ){
			bChange = SBX_Scroll_QVGA( nScroll );
		}
		else{
			if( nScroll == 0 ){
				/* スクロールアップならページ番号をマイナス */
				/* ０ページ表示中は処理しない               */
				if ( pDmonConf->SboxInfo.nPageWatch > 0 ){
					pDmonConf->SboxInfo.nPageWatch -= 1;
					bChange = TRUE;
				}
			} else {
				/* ページ変更をするか確認       */
				/* 最大ページ表示中は処理しない */
				if ( (pDmonConf->SboxInfo.nPageWatch+1) < pDmonConf->SboxInfo.nPageWatchMax ){
					pDmonConf->SboxInfo.nPageWatch += 1;
					bChange = TRUE;
				}
			}
		}
	}
	/********************************************/
	/* $TRにデータ反映                          */
	/********************************************/
	if ( bChange == TRUE ){
		SBX_DispMonitorInfo( pDmonConf );
	}

	/* スクロール完了 */
	return( TRUE );
}

// **************************************************************************
/**
* SBX_ChgMonitorTypeの説明 \n
* ・現在表示中のモニタタイプを変更する \n
*   CH連続モニタ<=>ウォッチモニタ \n
* ・表示するページ（アドレス）は前回表示していた位置となる\n
* 
* @param	UF_DMON_CONF	pDmonConf		外部変数\n
*							（I:pDmonConf->SboxInfo->nMonitorType）\n
*							（I:pDmonConf->SboxInfo->pCH_Monitor）\n
*							（I:pDmonConf->SboxInfo->pWatch_Monitor）\n
*
* @return	None\n
*
* @see		DMONFUNCOnEvent
*/
// **************************************************************************
void SBX_ChgMonitorType(
){
	short	nFrameIdx[8] = { 0, 1, 0, 1, 2, 3, 2, 3 };
	short	nwk = 0;

	/*パラメータチェック */
	if ( pDmonConf == NULL ){ return; }

	/********************************************/
	/* モニタタイプ変更                         */
	/********************************************/
	if( pDmonConf->SboxInfo.nMonitorType == 0 ){
		/* ウォッチモニタへ切り替え */
		pDmonConf->SboxInfo.nMonitorType = 1;
		/* 切り替え時はフレームを設定しなおす */
		nwk = pDmonConf->nQVGAindex;
		VLA_EvntWrite(SMEM_OM_SYS, AD_SBXFRAME, 1, &nFrameIdx[nwk]);
	} else {
		/* ビットモニタへ切り替え */
		pDmonConf->SboxInfo.nMonitorType = 0;
		/* 切り替え時は必ずフレーム０にする */
		VLA_EvntWrite(SMEM_OM_SYS, AD_SBXFRAME, 1, &nwk);
	}

	/********************************************/
	/* $TRにデータ反映                          */
	/********************************************/
	VLA_EvntWrite(SMEM_OM_SYS, AD_SBXMONMODE, 1, (short *)&pDmonConf->SboxInfo.nMonitorType );
	SBX_DispMonitorInfo( pDmonConf );

	/* モニタタイプ変更完了 */
	return;
}

// **************************************************************************
/**
* SBX_ChgStatの説明 \n
* ・ビットのモニタを行なっている部分を押下してステータス（ON/OFF）を変更する\n
*   場合に呼び出される \n
* ・最新のモニタ結果より指定ビットのON/OFFを変更して書込みを行なう\n
* NSV5:ﾓﾆﾀｵﾝﾘｰﾓｰﾄﾞの場合は値変更禁止とする\n
* 
* @param	short			nDataNo			I:変更データ位置\n
*											0～15\n
* @param	UF_DMON_CONF	pDmonConf		外部変数\n
*							（I:pDmonConf->SboxInfo->nMonitorType）\n
*							（I:pDmonConf->SboxInfo->pBit_Monitor）\n
*							（I:pDmonConf->SboxInfo->pWatch_Monitor）\n
*
* @return	BOOL\n
*			FALSE:	書込み失敗・書込み禁止\n
*			TRUE:	書込み成功\n
*
* @see		DMONFUNCOnEvent
*/
// **************************************************************************
BOOL SBX_ChgStat(
	short		nDataNo						// 変更データ位置
){
	PUF_DMON_INFO 	pDmInf;
	BYTE			cFinsCmd[10] = { 0x01, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00 };
	BYTE			cRcvData[1024];
	char			cwk[256];
	char			cMsg[256] = {0};
	TCHAR			szTit[32];
	TCHAR			szMes[256];
	short			nPos;			/* データ位置 */
	short			nSize;			/* コマンドサイズ */
	short			nret;			/* 戻り値 */
	WORD			wDev;			/* デバイス種別 */
	short			nBitNo;			/* 変更ビット位置 */
	WORD			wChgBit;		/* 変更ビット位置をONしたWORDデータ */
	WORD			wData;			/* 変更元データ */
	ULONG			ulAddr;			/* 変更するアドレス */

	PSWBOX_BIT		pBitMon;
	PSWBOX_WATCH	pWatchMon;

	/********************************************/
	/* モニタ情報のポインタ取得                 */
	/********************************************/
	if( pDmonConf == NULL ){
		return( FALSE );
	}

	pDmInf = &pDmonConf->uf_DmSwitchBox;
	if( pDmInf == NULL ){
		return( FALSE );
	}
	if( pDmInf->nFlg == 0 ){
		return( FALSE );
	}

	pBitMon   = pDmonConf->SboxInfo.pBit_Monitor;
	pWatchMon = pDmonConf->SboxInfo.pWatch_Monitor;
	if ( (pBitMon==NULL) || (pWatchMon==NULL) ){
		return( FALSE );
	}

	/********************************************/
	/* ビットモニタの場合                       */
	/********************************************/
	if( pDmonConf->SboxInfo.nMonitorType == 0 ){
		nPos = pDmonConf->SboxInfo.nPageBit * pDmonConf->nSboxCnt;
		/* データ位置とビット位置を求める */
		if( (nDataNo<0) || (nDataNo>=32) ){		// パラメータ異常
			return( FALSE );
		}else if( nDataNo >= 16 ){
			nPos += 1;
			nBitNo = nDataNo - 16;
		} else {
			nBitNo = nDataNo;
		}
		/* タッチ位置がデータ数以上であれば処理しない */
		if ( pDmonConf->SboxInfo.nBitCnt < (nPos+1) ){ return(FALSE); }

		/* データを取得する */
		wDev    = pBitMon->wDev[nPos];
		wData   = pBitMon->wData[nPos];
		/* Finsアドレスを取得する */
		ulAddr = Fs_FinsAddr( PLC_FINS_ETN, wDev, pBitMon->wAddrIOM[nPos], 0 );
	}
	/********************************************/
	/* ウォッチモニタの場合                     */
	/********************************************/
	else {
		nPos = pDmonConf->SboxInfo.nPageWatch * 8;
		/* データ位置を求める */
		if( pDmonConf->nSboxCnt == DMON_SBOX_S ){
			/* SVGAの時 */
			if( (nDataNo<0) || (nDataNo>=16) ){
				return( FALSE );	/* ビットではない */
			}
			nPos = nDataNo;
		} else {
			/* VGAの時 */
			if( (nDataNo<0) || (nDataNo>=8) ){
				return( FALSE );	/* ビットではない */
			}
			nPos += nDataNo;
		}
		/* タッチ位置がデータ数以上であれば処理しない */
		if ( pDmonConf->SboxInfo.nWatchBCnt < (nPos+1) ){ return(FALSE); }

		/* データを取得する */
		wDev    = pWatchMon->wDevBit[nPos];
		wData   = pWatchMon->wDataBit[nPos];
		nBitNo  = pWatchMon->nDispBitNo[nPos];
		/* Finsアドレスを取得する */
		ulAddr = Fs_FinsAddr( PLC_FINS_ETN, wDev, pWatchMon->wAddrIOMBit[nPos], 0 );
	}

	/********************************************/
	/* 書き込み可能かチェック                   */
	/********************************************/
	pDmonConf->nCntWait = 1;
	pDmonConf->nRcvWait = TRUE;
	/* デバイス無しの場合はリターン */
	if( wDev==LDEV_NON ){
		pDmonConf->nRcvWait = FALSE;
		return( 0 );
	}

	/* NSV5:モニタモードが「ﾓﾆﾀｵﾝﾘｰ」の場合はリターン */
	if( pDmonConf->nMonitorOnly ){
		LoadString( 0, IDS_DMON_MONONLY, szMes, sizeof(szMes) );
		LoadString( 0, IDS_APPNAME, szTit, sizeof(szTit) );
		MessageBox( hWndSys, szMes, szTit, MB_OK|MB_ICONINFORMATION );
		pDmonConf->nRcvWait = FALSE;
		return( 0 );
	}

	/// [NSV800] CJ2ではARデバイスも書込可能とする(書込可否はPLC側で判断)
	/* デバイスがTIM/CNT又はARの場合はリターン */
	if( ((wDev==LDEV_AR) && (OMPLC_CJ2 != pDmInf->nPlcType)) ||
		 (wDev==LDEV_TIM) || (wDev==LDEV_CNT) ||
		 (wDev==LDEV_TU)  || (wDev==LDEV_CU) ){
		LoadString( 0, IDS_DMON_NO_WRT, szMes, sizeof(szMes) );
		LoadString( 0, IDS_APPNAME, szTit, sizeof(szTit) );
		MessageBox( hWndSys, szMes, szTit, MB_OK|MB_ICONINFORMATION );
		pDmonConf->nRcvWait = FALSE;
		return( 0 );
	}

	/* モードが「RUN」の場合はリターン */
	if ( pDmInf->nPlcMode == PLCMODE_RUN ){
		LoadString( 0, IDS_DMON_WRT_RUN, szMes, sizeof(szMes) );
		LoadString( 0, IDS_APPNAME, szTit, sizeof(szTit) );
		MessageBox( hWndSys, szMes, szTit, MB_OK|MB_ICONINFORMATION );
		pDmonConf->nRcvWait = FALSE;
		return( 0 );
	}

	/********************************************/
	/* 書き込み処理                             */
	/********************************************/
	/* 書き込み確認を行なう */
	LoadString( 0, IDS_DMON_SWITCHBOX,  szTit, sizeof(szTit) );
	LoadString( 0, IDS_DMON_DMONBITCHG, szMes, sizeof(szMes) );
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szMes, -1, cwk, sizeof(cwk), NULL, NULL);
	//_stprintf( szMes, cwk, nBitNo );
	sprintf( cMsg, cwk, nBitNo );
	MultiByteToWideChar(0, 0, cMsg, -1, szMes, sizeof(szMes)/sizeof(szMes[0]));
	nret = MessageBox( hWndSys, szMes, szTit, MB_YESNO|MB_ICONQUESTION );
	if( nret != IDYES ){
		pDmonConf->nRcvWait = FALSE;
		return( FALSE );
	}

	/* ビットを反転する */
	wChgBit = (0x0001 << nBitNo);
	if( wData & wChgBit ){
		wData &= ~wChgBit;	/* ONの時はOFFにする */
	} else {
		wData |= wChgBit;	/* OFFの時はONにする */
	}

	/* Finsコマンドを作成する */
	memcpy( &cFinsCmd[2], &ulAddr, 4 );
	memcpy( &cFinsCmd[8], &wData,  2 );
	nSize = 10;

	/* 書き込みコマンド送受信 */
	nret = FinsSndRcv( pDmInf, cFinsCmd, nSize, cRcvData );

	/* エラー時のリトライ処理 */
	while( nret == DMERR_RETRY ){
		Sleep( 200 );
		nret = FinsSndRcv( pDmInf, cFinsCmd, nSize, cRcvData );
	}

	if ( nret != 0 ){
		/* SBTが正しく無い時もエラー */
		if( nret >= DMERR_HOSTCLR_CHECK ){
			/* ホスト情報クリア */
			Dm_ClearHost( 0 );
		}
	} else {
		/* V30_DB_5046 正常時は書いた内容を反映する */
		/* ビットモニタ */
		if( pDmonConf->SboxInfo.nMonitorType == 0 ){
			pBitMon->wData[nPos] = wData;
		}
		/* ウォッチモニタ */
		else {
			pWatchMon->wDataBit[nPos] = wData;
		}
	}

	pDmonConf->nRcvWait = FALSE;
	return( TRUE );
}

// **************************************************************************
/**
* SBX_ChangeInitの説明 \n
* ・ビットモニタから値変更画面への移行確認と初期設定\n
* ・CH連続モニタ画面表示時の値変更処理実行前に、ホスト名、デバイス種別 \n
*   アドレスを取得し、変更画面用アドレスに書込む\n
* ・変更するデバイス種別とアドレスとビット状態の文字列をモニタ対象情報構造体\n
*   (UF_DMON_INFO)にセットする\n
* NSV5:ﾓﾆﾀｵﾝﾘｰﾓｰﾄﾞの場合は値変更禁止とする\n
* 
* @param	short			nNo				I:SwitchBoxモニタ番号（0or1）\n
* @param	short			nChk 			I:動作オプション(0:チェックのみ)\n
*											I/O:$TRの内容（$TRﾒﾓﾘ割付参照）
*
* @return	0:値変更画面への切換え不可\n
*			  ・書込みできないデバイス\n
*			  ・PLCがRUNモード\n
*			1:nFlg=0･･･････切り替え可能
*			  nFlg=0以外･･･初期設定完了
*
* @see		DMONFUNCOnEvent
*/
// **************************************************************************
short SBX_ChangeInit(
		short nNo,					// SwitchBoxモニタ番号
		short nChk					// チェック or 実行
){
	short		nPos;
	short		nBit;
	short		i;
	short		nFlg[2] = { 0,0 };
	char		cwk[64];
	WORD		wData;
	TCHAR		szMes[128];
	TCHAR		szTit[64];
	PUF_DMON_INFO	pDmInf;
	PSWBOX_BIT		pBitMon;

	/* パラメータチェック */
	if( (nNo!=0) && (nNo!=1) ){ return( 0 ); }
	if( pDmonConf == NULL ) { return( 0 ); }
	pDmInf = &pDmonConf->uf_DmSwitchBox;
	if( pDmInf == NULL ) { return( 0 ); }
	if( pDmInf->nFlg   == 0 ){ return( 0 ); }
	if( pDmonConf->SboxInfo.nMonitorType != 0 ){ return( 0 ); }
	
	if( nChk==0 && pDmonConf->nCntWait > 0 ){
		pDmonConf->nCntWait -= 1;
		return( 0 );
	}

	/********************************************/
	/* モニタ情報のポインタ取得                 */
	/********************************************/
	pBitMon = pDmonConf->SboxInfo.pBit_Monitor;
	if ( pBitMon==NULL ){
		return( 0 );
	}

	nPos =  pDmonConf->SboxInfo.nPageBit * pDmonConf->nSboxCnt;
	nPos += nNo;

	/* NSV5:モニタモードが「ﾓﾆﾀｵﾝﾘｰ」の場合はリターン */
	if( pDmonConf->nMonitorOnly ){
		LoadString( 0, IDS_DMON_MONONLY, szMes, sizeof(szMes) );
		LoadString( 0, IDS_APPNAME, szTit, sizeof(szTit) );
		MessageBox( hWndSys, szMes, szTit, MB_OK|MB_ICONINFORMATION );
		pDmonConf->nRcvWait = FALSE;
		return( 0 );
	}

	/// [NSV800] CJ2ではARデバイスも書込可能とする(書込可否はPLC側で判断)
	/* 書き込み禁止のデバイスならリターン */
	if( (pBitMon->wDev[nPos]==LDEV_NON)
	 || ((pBitMon->wDev[nPos]==LDEV_AR) && (pDmInf->nPlcType!=OMPLC_CJ2)) ){
		if( (nChk == 0) && (pBitMon->wDev[nPos]==LDEV_AR) ){
			LoadString( 0, IDS_DMON_NO_WRT, szMes, sizeof(szMes) );
			LoadString( 0, IDS_APPNAME, szTit, sizeof(szTit) );
			MessageBox( hWndSys, szMes, szTit, MB_OK|MB_ICONINFORMATION );
		}
		return( 0 );
	}

	/* モードが「RUN」の場合はリターン */
	if( pDmInf->nPlcMode == PLCMODE_RUN ){
		if( nChk == 0 ){
			LoadString( 0, IDS_DMON_WRT_RUN, szMes, sizeof(szMes) );
			LoadString( 0, IDS_APPNAME, szTit, sizeof(szTit) );
			MessageBox( hWndSys, szMes, szTit, MB_OK|MB_ICONINFORMATION );
		}
		return( 0 );
	}

	if( nChk == 0 ){
		return( 1 );
	}

	/********************************************/
	/* 変更画面への切り替え準備                 */
	/********************************************/
	/* ホスト名称 */
	VLA_EvntRead (SMEM_OM_SYS, AD_SBXHOST,   8, (short *)cwk );
	VLA_EvntWrite(SMEM_OM_SYS, AD_DMCHGHOST, 8, (short *)cwk );
	/* モード */
	VLA_EvntRead (SMEM_OM_SYS, AD_SBXMODE,   4, (short *)cwk );
	VLA_EvntWrite(SMEM_OM_SYS, AD_DMCHGMODE, 4, (short *)cwk );

	/* 種別 */
	strcpy( cwk, pBitMon->cDispAddr[nPos] );
	cwk[4] = 0x00;
	VLA_EvntWrite(SMEM_OM_SYS, AD_DMCHGTYPE, 2, (short *)cwk );
	pDmonConf->uf_DmSwitchBox.nDevType = pBitMon->wDev[nPos];
	/* アドレス */
	VLA_EvntWrite(SMEM_OM_SYS, AD_DMCHGADR,  1, (short *)&pBitMon->wAddrIOM[nPos] );
	pDmonConf->uf_DmSwitchBox.wMonAdr = pBitMon->wAddrIOM[nPos];
	/* 変更フラグ許可（ワード／ビット）*/
	nFlg[0] = 1;
	VLA_EvntWrite(SMEM_OM_SYS, AD_DMCHGWFLG, 2, (short *)nFlg );
	/* 変更モード（ワード／ビット／強制セット／リセット／解除）*/
	nFlg[0] = 0;
	VLA_EvntWrite(SMEM_OM_SYS, AD_DMCHGMFLG, 1, (short *)&nFlg[0] );

	/* 変更対象データ（ワード表示用）*/
	wData = pBitMon->wData[nPos];
	VLA_EvntWrite(SMEM_OM_SYS, AD_DMCHGDAT,  1, (short *)&wData );
	pDmonConf->wChgData = wData;

	/* 変更対象データ（ビット表示用）*/
	for( i=0 ; i<16 ; i++ ){
		nBit = (0x0001 << i) & wData;
		if( nBit ){ pDmonConf->bBitData[i*2] = '1'; }
		else      { pDmonConf->bBitData[i*2] = '0'; }
		pDmonConf->uf_DmSwitchBox.bBitData[15-i] = (BYTE)pDmonConf->bBitData[i*2];
	}
	VLA_EvntWrite(SMEM_OM_SYS, AD_DMCHGBITDAT, 16, (short *)pDmonConf->bBitData );

	/* 戻り先画面番号をセットする･･･スイッチボックス */
	wData = IPW_SWITCHBOX;
	VLA_EvntWrite(SMEM_OM_SYS, AD_DMNCHGRET, 1, (short *)&wData );

	/* 変更画面の初期状態はワード変更 */
	pDmonConf->nChgMode = DMCHG_WORD;

	return(1);
}
