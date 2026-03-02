// ============================================================================
// @(h) DmonMonitor.cpp	 	ver 03.00 ( 2002.08.15 清水　剛 )
/// [NSV800] 20080324 デバイスモニタのCJ2対応

// @(s)
// デバイスモニタ画面別モニタ関数群
//
// ============================================================================

/**
* @file DmonMonitor.cpp
* デバイスモニタの画面別モニタ処理 \n
*
*/


// ============================================================================

#include "nsbs.h"
#if 0
#include <windows.h>
#include <winuser.h>
#include <tchar.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
#ifdef NB_V1
#include "utl_win.h"
#include "WINNLS.h"
#else
#include "winemu.h"		/*NSV5*/
#endif
#include "Dmonmain.h"
#endif

#include <ctype.h>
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
#include "Dmonmain.h"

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
extern	bool Dm_selectDmonInfo(int i);

// ==========================================================================
//	変数宣言
// ==========================================================================
extern UF_DMON_CONF*	pDmonConf;					/* デバイスモニタ管理情報	*/
extern short			nDoChgCol[2];				/* 背景色変更[連続モニタ]	*/

typedef struct _tagErrID2StrIDTable{
	WORD				wErrCode;
	WORD				wStrID;
} ErrID2StrIDTable;
static	ErrID2StrIDTable	gstErrID2StrIDTable[] = 
													{
														{PLC_ERR_CODE0006,	IDS_PLC_ERR0006	},
														{PLC_ERR_CODE0008,	IDS_PLC_ERR0008	},
														{PLC_ERR_CODE0009,	IDS_PLC_ERR0009	},
														{PLC_ERR_CODE0010,	IDS_PLC_ERR0010	},
														{PLC_ERR_CODE0011,	IDS_PLC_ERR0011	},
														{PLC_ERR_CODE0012,	IDS_PLC_ERR0012	},
														{PLC_ERR_CODE0013,	IDS_PLC_ERR0013	},
														{PLC_ERR_CODE0014,	IDS_PLC_ERR0014	},
														{PLC_ERR_CODE0015,	IDS_PLC_ERR0015	},
														{PLC_ERR_CODE0052,	IDS_PLC_ERR0052	},
														{PLC_ERR_CODE0053,	IDS_PLC_ERR0053	},
														{PLC_ERR_CODE0054,	IDS_PLC_ERR0054	},
														{PLC_ERR_CODE0055,	IDS_PLC_ERR0055	},
														{PLC_ERR_CODE0056,	IDS_PLC_ERR0056	},
														{PLC_ERR_CODE0057,	IDS_PLC_ERR0057	},
														{PLC_ERR_CODE0058,	IDS_PLC_ERR0058	},
														{PLC_ERR_CODE0059,	IDS_PLC_ERR0059	},
														{PLC_ERR_CODE0060,	IDS_PLC_ERR0060	},
														{PLC_ERR_CODE0062,	IDS_PLC_ERR0062	},
														{PLC_ERR_CODE0064,	IDS_PLC_ERR0064	},
														{PLC_ERR_CODE0065,	IDS_PLC_ERR0065	},
														{PLC_ERR_CODE0101,	IDS_PLC_ERR0101	},
														{PLC_ERR_CODE0102,	IDS_PLC_ERR0102	},
														{PLC_ERR_CODE0103,	IDS_PLC_ERR0103	},
														{PLC_ERR_CODE0104,	IDS_PLC_ERR0104	},
														{PLC_ERR_CODE0105,	IDS_PLC_ERR0105	},
														{PLC_ERR_CODE0106,	IDS_PLC_ERR0106	},
														{PLC_ERR_CODE0107,	IDS_PLC_ERR0107	},
														{PLC_ERR_CODE0150,	IDS_PLC_ERR0150	},
														{PLC_ERR_CODE0151,	IDS_PLC_ERR0151	},
														{PLC_ERR_CODE0152,	IDS_PLC_ERR0152	},
														{PLC_ERR_CODE0153,	IDS_PLC_ERR0153	},
														{PLC_ERR_CODE0154,	IDS_PLC_ERR0154	},
														{PLC_ERR_CODE0155,	IDS_PLC_ERR0155	},
														{PLC_ERR_CODE0156,	IDS_PLC_ERR0156	},
														{PLC_ERR_CODE0157,	IDS_PLC_ERR0157	},
													};

static	WORD	GetPLCErrStrID(WORD	wErrID)
{
	WORD	i = 0;
	for (i =0; i < (sizeof(gstErrID2StrIDTable) / sizeof(ErrID2StrIDTable)); i++) {
		if (gstErrID2StrIDTable[i].wErrCode == wErrID) {
			return(gstErrID2StrIDTable[i].wStrID);
		}
	}
	return(IDS_PLC_ERR0006);
}

// ==========================================================================
//
// 機能		:	[登録モニタ]/[連続モニタ] モニタ成功時のデバイス情報の保存と取出
//
// 返り値	:	1 - 取出
//				0 - 保存
//
// 機能説明	:	通信エラー発生時に設定を元に戻す場合に使用
//				通信成功時に設定を保存しておけば、正常動作に戻れるはず
//
// ==========================================================================
static short Dm_KeepDevInfo(
		short		nSet,			// 保存(0) or 取出し(1)
		short		nMonNo )		// モニタデータ番号
{
	ASSERT(nMonNo >= 0);

	short	nDevNamePos;
	short	nDevAddrPos;
	short	nDevType = LDEV_NON;
	WORD	wMonAdr  = 0;
	char	cDev[16];
	PUF_DMON_INFO	uf_dmon;                     // 選択中モニタ情報

	if ( NULL == pDmonConf ){
		return	0;
	}

	if ( pDmonConf->nDmonDisp == MONDSP_ENTRY ){
		uf_dmon = &pDmonConf->uf_DmEntry[nMonNo];
	}else{
		uf_dmon = &pDmonConf->uf_DmMon100[nMonNo];
	}

	/* ホスト選択済みかチェック */
	if ( uf_dmon->nFlg == 0 ){
		return	0;
	}

	/* ＰＬＣタイプを確認 */
	if ( uf_dmon->nPlcType <= 0 ){
		return	0;
	}

	// 保存(0)または取出し(1)を判断する
	if ( nSet == 0 ){
		// 今の設定を保存する
		uf_dmon->nDevKeep = uf_dmon->nDevType;
		uf_dmon->wMonKeep = uf_dmon->wMonAdr;
	} else {
		// 前の設定を取出す
		if ( uf_dmon->nDevType == uf_dmon->nDevKeep &&
			 uf_dmon->wMonAdr  == uf_dmon->wMonKeep ){
			uf_dmon->nDevType = LDEV_NON;
			uf_dmon->wMonAdr  = 0;
		} else {
			uf_dmon->nDevType = uf_dmon->nDevKeep;
			uf_dmon->wMonAdr  = uf_dmon->wMonKeep;
		}
		nDevType = uf_dmon->nDevType;
		wMonAdr  = uf_dmon->wMonAdr;
		// TRの位置算出
		if ( pDmonConf->nDmonDisp == MONDSP_ENTRY ){
			nDevNamePos = AD_DMENTTYPE + OFF_DMENT*nMonNo;
			nDevAddrPos = AD_DMENTADR  + OFF_DMENT*nMonNo;
		} else {
			nDevNamePos = AD_DMMONTYPE   + OFF_DMMON*nMonNo;
			nDevAddrPos = AD_DMMONADRNO  + OFF_DMADRNO*nMonNo;
			/* アドレス表示も元に戻す 2000.12.11 */
			pDmonConf->nEntryNo = nMonNo;
			nDoChgCol[nMonNo] = 1;
			Dm_ChgAdrCol( uf_dmon, nMonNo );
		}

		if ( nDevType == LDEV_NON ){
			memset( cDev, 0x00, 8 );
		} else {
			memcpy( cDev, cDmonDevNam[nDevType], 8 );
		}
		VLA_EvntWrite(SMEM_OM_SYS,nDevNamePos,4,(short *)cDev);
		VLA_EvntWrite(SMEM_OM_SYS,nDevAddrPos,1,(short *)&wMonAdr);
	}

	return	1;
}

// ==========================================================================
/// CJ2のAR、CP1L-LのDMのアドレス番号不連続箇所を丸める処理
/// bool sw_forward :
/// 	true  :: 開始アドレスが不連続領域なら大きい方の有効先頭アドレスに丸める
///		false :: 開始アドレスが不連続領域なら小さい方の有効先頭アドレスに丸める
// ==========================================================================
void Dm_round_unlinearAddr( short nPlc, short nDevType, WORD& nStart, WORD& nRangeMax, bool sw_forward ){
 	// 特定PLC機種の不連続アドレスに対する処理
	if ( (OMPLC_CP1LL == nPlc) && (LDEV_DM == nDevType) ){
		// CP1L-LのDMエリアは、DM10000-31999が抜けていて、DM0-9999とDM32000-32767が存在する

		if ( sw_forward ){
			if ( nStart <= RANGE_PLC_CP1LL_DM_H0 ){
				nRangeMax = RANGE_PLC_CP1LL_DM_H0;
			}else{
				nRangeMax = RANGE_PLC_CP1LL_DM_H1;

				// 開始アドレスが途中の存在しないエリアにある場合は、後方の存在する領域先頭に変更
				if ( nStart < RANGE_PLC_CP1LL_DM_L1 ){
					nStart = RANGE_PLC_CP1LL_DM_L1;
				}
			}
		}else{
			if ( nStart < RANGE_PLC_CP1LL_DM_L1 ){
				nRangeMax = RANGE_PLC_CP1LL_DM_H0;

				// 開始アドレスが途中の存在しないエリアにある場合は、後方の存在する領域先頭に変更
				if ( RANGE_PLC_CP1LL_DM_H0 < nStart ){
					nStart = RANGE_PLC_CP1LL_DM_H0;
				}
			}else{
				nRangeMax = RANGE_PLC_CP1LL_DM_H1;
			}
		}
	}else if ( ((OMPLC_CJ2 == nPlc)||(OMPLC_NJ1 == nPlc)) && (LDEV_AR == nDevType) ){
		// CJ2のARエリアは、DM1472-9999が抜けていて、AR0-1471とD10000-11535が存在する
		// [V850] NEX対応(CJ2と同様)

		if ( sw_forward ){
			if ( nStart <= RANGE_PLC_CJ2_AR_H0 ){
				nRangeMax = RANGE_PLC_CJ2_AR_H0;
			}else{
				nRangeMax = RANGE_PLC_CJ2_AR_H1;

				// 開始アドレスが途中の存在しないエリアにある場合は、後方の存在する領域先頭に変更
				if ( nStart < RANGE_PLC_CJ2_AR_L1 ){
					nStart = RANGE_PLC_CJ2_AR_L1;
				}
			}
		}else{
			if ( nStart < RANGE_PLC_CJ2_AR_L1 ){
				nRangeMax = RANGE_PLC_CJ2_AR_H0;

				// 開始アドレスが途中の存在しないエリアにある場合は、後方の存在する領域先頭に変更
				if ( RANGE_PLC_CJ2_AR_H0 < nStart ){
					nStart = RANGE_PLC_CJ2_AR_H0;
				}
			}else{
				nRangeMax = RANGE_PLC_CJ2_AR_H1;
			}
		}
	}
}

//***************************************************************************
//*                                                                         *
//* 以降、デバイスモニタの各画面での処理                                    *
//*                                                                         *
//***************************************************************************


// **************************************************************************
// 機能		:	登録モニタ処理（定周期モニタ）
// **************************************************************************

// ==========================================================================
// 機能		:	[登録モニタ]ＰＬＣ運転モード取得結果を他行の同一ホストにも反映
// ==========================================================================
static void Dm_SetAndDispMode(
		char				nMode,			// 読み込んだモード
		char*				cModeStr,		// モード文字列
		short				nHostID     )	// ホストＩＤ
{
	short			i;

	if ( NULL == pDmonConf ){
		return;
	}

	// 同じホスト番号が登録されていれば、その行にも、モード読出結果を反映する
	// 読出対象ホスト(i == nHostID) の場合の反映もこのループ内で行う
	for( i=0 ; i<pDmonConf->nEntMonCnt ; i++ ){
		PUF_DMON_INFO	pDmInf = &pDmonConf->uf_DmEntry[i];
		if ( nHostID == pDmInf->nHostID ){
			pDmInf->nStatRead = 1;
			pDmInf->nPlcMode  = nMode;
			VLA_EvntWrite( SMEM_OM_SYS, AD_DMENTMODE+(OFF_DMENT*i), 4, (short *)cModeStr );
		}
	}
}

// ==========================================================================
// 機能		:	[登録モニタ]１ＣＨ読出のFINSコマンドを作成
// ==========================================================================
static inline short Fs_read1ch( BYTE* cmd, short nPROT, WORD devType, WORD addr ){
	const BYTE	c0101Cmd[8] = { 0x01, 0x01,    0,0,0,0,    0x00, 0x01 };
	unsigned long	ulAddr;			/* デバイスアドレス    */

	memcpy( cmd, c0101Cmd, 8 );
	ulAddr = Fs_FinsAddr( nPROT, devType, addr, 0 );
	memcpy( &cmd[2], &ulAddr, 4 );
	return	8;
}

// ==========================================================================
//
// 機能		:	登録モニタ処理
//
// 返り値	:	０固定
//
// 機能説明	:	選択済みの値をモニタする
//
// ==========================================================================
static int		Dm_MonEntry()
{
	PUF_DMON_INFO 	pDmInf;
	BYTE			cFinsCmd[512];
	BYTE			cRcvData[1024];
	short			i;				/* カウンタ            */
	short			nSize;			/* コマンドサイズ      */
	short			nret;			/* 戻り値              */
	short			nDataPos;		/* モニタデータ位置    */
	WORD			wData;			/* モニタ値            */

	if ( NULL == pDmonConf ){
		return	0;
	}

	// ウェイト処理
	if ( pDmonConf->nCntWait > 0 ){
		pDmonConf->nCntWait--;
		return 0;
	}

	/* ステータス読み込み情報クリア 2000.10.05 */
	for( i=0 ; i<pDmonConf->nEntMonCnt ; i++ ){
		pDmonConf->uf_DmEntry[i].nStatRead = 0;
	}

	/* Finsコマンド発行によるモニタ処理 */
	for( i = pDmonConf->nStartMon; i < pDmonConf->nEntMonCnt; i++ ){
		pDmInf = &(pDmonConf->uf_DmEntry[i]);

		// このホスト行がホスト未設定の場合は処理しない
		if ( 0 == pDmInf->nFlg ){
			continue;
		}

		// エラー時リトライ開始ホスト行をセット
		pDmonConf->nStartMon = i;

		/// ＰＬＣ種別未取得なら取得する
		if ( pDmInf->nPlcType <= 0 ){
			nret = Dm_SetPlcType( pDmInf, 0 );
			if ( nret <= 0 ){
				/* ０なら機種読出異常、マイナスなら対象外のPLC */
				TRACE1(("DEVMON : 0501 Error !:%d\n", nret));
				if ( nret < 0 ){
					/// [接続できないＰＬＣです]
				}
				return	0;
			}
		}

		///-------------------------------
		/// ホストのＰＬＣステータス読出
		///-------------------------------

		// 全行のうち、同一ホスト割付が複数行にある場合、その内の最初の行だけ状態読出を行い、
		// 他の同一ホストについてはステータス読出を省略することで、モニタ周回時間を短縮する
		if ( pDmInf->nStatRead != 1 ){
			// ＰＬＣステータス読出
			char	cModeStr[8];
			nret = Dm_modeMon_Disp( pDmInf, cFinsCmd, cRcvData, i, cModeStr );
			if ( nret != 0 ){
				if ( nret != DMERR_RETRY ){
					/* 連続してメッセージボックスが表示されないようにウェイト 2000.09.28 */
					pDmonConf->nCntWait  = 5;
					/* ホスト情報クリア 2000.10.05 */
					if ( nret >= DMERR_HOSTCLR_CHECK ){
						TRACE1(("DMON: CLEAR HOST(%d)\n",i));
						Dm_ClearHost( i );
					}
				}
				return	0;
			}

			// ＰＬＣステータスを反映（他の行に同一ホストがあれば併せて反映）
			Dm_SetAndDispMode( pDmInf->nPlcMode, cModeStr, pDmInf->nHostID );
		}

		// このホスト行がデバイス未設定の場合は処理しない
		if ( pDmInf->nDevType == LDEV_NON ){
			continue;
		}

		///-------------------------------
		/// ホストの登録デバイス読出
		///-------------------------------

		if ( pDmInf->nDevType == LDEV_TIM || pDmInf->nDevType == LDEV_CNT ){
			// TU/CUの場合
			nSize = Fs_TUCUMonitor( cFinsCmd, pDmInf->nPrtType, pDmInf->nDevType, pDmInf->wMonAdr );
		}else if ( pDmInf->nDevType >= LDEV_EM0 && isPLC_C_series( pDmInf->nPrtType ) ){
			// SYSMAC-CのEMバンク指定の場合
			nSize = Fs_EmMonitor( cFinsCmd, pDmInf->nPrtType, pDmInf->nDevType, pDmInf->wMonAdr, 1 );
		}else{
			// 通常領域のモニタ
			nSize = Fs_read1ch( cFinsCmd, pDmInf->nPrtType, pDmInf->nDevType, pDmInf->wMonAdr );
		}

		nret = FinsSndRcv( pDmInf, cFinsCmd, nSize, cRcvData );
		if ( nret != 0 ){
			// [登録ﾓﾆﾀ]モニタ受信エラー
			if ( nret != DMERR_RETRY ){
				nDataPos = AD_DMENTDATA  + OFF_DMENTDAT*i;
				wData = 0;
				VLA_EvntWrite(SMEM_OM_SYS, nDataPos, 1, (short *)&wData );
				/* 連続してメッセージボックスが表示されないようにウェイト 2000.09.28 */
				pDmonConf->nCntWait  = 5;
				if ( nret == DMERR_DEVCLR ){
					/* エラーなら保持していた設定に戻す 2000.09.20 */
					Dm_KeepDevInfo( 1, i );
				}
				/* ホスト情報クリア 2000.10.05 */
				if ( nret >= DMERR_HOSTCLR_CHECK ){
					TRACE1(("DMON: CLEAR HOST(%d)\n",i));
					Dm_ClearHost( i );
				}
			}
			return	0;
		}

		/* [登録ﾓﾆﾀ]モニタ受信成功 */
		memcpy( &wData, &cRcvData[4], 2 );
		/* ﾀｲﾏとｶｳﾝﾀは特別な処理を行う */
		if ( pDmInf->nDevType == LDEV_TIM || pDmInf->nDevType == LDEV_CNT ){
			Fr_TUCUMonitor( cRcvData, pDmInf->nPrtType, &wData, pDmInf->bFlgData );

			/* TU/CUの場合のフラグ追加 2000.09.26 */
			nDataPos = AD_DMENTFLG + OFF_DMENTDAT*i;
			VLA_EvntWrite(SMEM_OM_SYS, nDataPos, 1, (short*)(pDmInf->bFlgData) );
		} else if ( pDmInf->nDevType >= LDEV_EM0 && isPLC_C_series( pDmInf->nPrtType )){
			Fr_EmMonitor( cRcvData, pDmInf->nPrtType, &wData, 1 );
		}
		nDataPos = AD_DMENTDATA  + OFF_DMENTDAT*i;
		VLA_EvntWrite(SMEM_OM_SYS, nDataPos, 1, (short *)&wData );

		/* BINの桁には[S],[R]も表示するため文字列に変換する 2000.09.22 */
		for( int j=0 ; j<16 ; j++ ){
			WORD	wBit;			/* ビットON/OFFフラグ 2000.09.22 */

			wBit = ( 0x0001 << j ) & wData;
			BYTE bBwork = pDmInf->bBitData[15-j];

			if ( bBwork == 'S' || bBwork == 'R' ){
				if ( bBwork == 'S' && wBit == 0 ){
					bBwork = 'R';
				} else if ( bBwork == 'R' && wBit != 0 ){
					bBwork = 'S';
				}
			} else {
				bBwork = ( wBit != 0 ) ? '1' : '0';
			}
			pDmInf->bBitData[15-j] = bBwork;

		}

		nDataPos = AD_DMENTBIN + OFF_DMENTDAT*i;
		VLA_EvntWrite(SMEM_OM_SYS, nDataPos, 8, (short *)(pDmInf->bBitData) );

		/* モニタに成功した設定を保存 2000.09.20 */
		Dm_KeepDevInfo( 0, i );
	}
	pDmonConf->nStartMon = 0;
	return	0;
}

// **************************************************************************
// 機能		:	連続モニタ処理（定周期モニタ）
// **************************************************************************

// ==========================================================================
// 機能		:	[連続モニタ] モニタサイズ取得
//
// 返り値	:	モニタサイズ
//
// 機能説明	:	開始アドレスから100CH読み込むと範囲外になる場合に最適サイズを返す
// ==========================================================================
static WORD Dm_CalDevReadSize(
	PUF_DMON_INFO	pDmInf		// モニタ情報ポインタ
,	short			nWordLen		// 読出チャネル数
){
	WORD			wNowAddr;
	WORD			wMaxAddr;
	short			nDevType;
	WORD			wSize;

	if ( pDmInf == NULL ) return( 0 );

	// デバイスアドレス上限を求める
	nDevType = pDmInf->nDevType;
	if ( nDevType > LDEV_EM ){
		nDevType = LDEV_EM;
	}
	wMaxAddr = pDmInf->wDevMax[nDevType];

	// 特定PLC機種の不連続アドレスに対する処理: 開始アドレス、上限アドレスが変化しうる
	Dm_round_unlinearAddr( pDmInf->nPlcType, nDevType, pDmInf->wMonAdr, wMaxAddr, true );

	// モニタ開始アドレス
	wNowAddr = pDmInf->wMonAdr;

	// デバイスアドレス上限超過しない範囲に、モニタチャネル数を減らす
	wSize = ( (wNowAddr + nWordLen) > wMaxAddr )
				? (wMaxAddr - wNowAddr + 1)		//開始アドレス～デバイスアドレス上限までのチャネル数
				: (nWordLen);					//読出チャネル数そのまま

	/* 最大100以下の時でもJUMPで指定された場合は最大数読むとは限らない 2000.10.05 */
	if ( wSize > nWordLen ){
		wSize = nWordLen;
	}

	return	wSize;
}

// ==========================================================================
// 機能		:	[連続モニタ] 100CH読出処理
//
// 返り値	:	FinsSndRcv()の実行結果
//
// 機能説明	:	SYSMAC-Cシリーズで、CIO不連続分割読出、EMバンク指定時
// ==========================================================================
static short Fs_read100ch( PUF_DMON_INFO pDmInf, WORD wSize, BYTE* cFinsCmd, BYTE* cRcvData ){
	const BYTE		cFins0101[2] = { 0x01, 0x01 };
	unsigned long	ulAddr;			/* デバイスアドレス    */
	short			nret;

	ulAddr = Fs_FinsAddr( pDmInf->nPrtType, pDmInf->nDevType, pDmInf->wMonAdr, 0 );
	memcpy( &cFinsCmd[0], &cFins0101, 2 );
	memcpy( &cFinsCmd[2], &ulAddr, 4 );
	memcpy( &cFinsCmd[6], &wSize,  2 );

	/*一度のｺﾏﾝﾄﾞで取得できるのが最大128WORDのため、XGA用の150CHﾓﾆﾀの場合は、処理を分ける*/
	if (DMON_100CNT_X == wSize) {
		BYTE		cRcvDataWk[1024] = {0};
		WORD		i = 0;
		if ( isPLC_C_series( pDmInf->nPrtType ) ){
			/* SYSMAC-Cｼﾘｰｽﾞの場合 */
			if ( (pDmInf->nDevType == LDEV_CH) && (pDmInf->wMonAdr <= 255) && (256 <= (pDmInf->wMonAdr + wSize)) ){
				/* CIOが256をまたぐ場合はｺﾏﾝﾄﾞを２回に分ける 2000.09.28 */
				WORD			wSizeCIO1 = 0;
				WORD			wSizeCIO2 = 0;
				/* 255より前のデータを取得 */
				wSizeCIO1 = 256 - pDmInf->wMonAdr;
				wSizeCIO2 = wSize - wSizeCIO1;
				/*前後それぞれで、FINSの最大取得可能ｻｲｽﾞ128WORDをﾁｪｯｸしながら行う*/
				if (FINS_CMDMON_MAX_CNT < wSizeCIO1) {
					wSizeCIO1 = FINS_CMDMON_MAX_CNT;
				}
				memcpy(&cFinsCmd[6], &wSizeCIO1, 2);
				nret = FinsSndRcv( pDmInf, cFinsCmd, 8, cRcvDataWk );
				if (0 == nret) {
					/* 読み込んだサイズをバイト単位に変換して受信バッファへコピー */
					memcpy(cRcvData, cRcvDataWk, 4 + (wSizeCIO1 * sizeof(WORD)));
					/**/
					if (FINS_CMDMON_MAX_CNT < (256 - pDmInf->wMonAdr)) {
						wSizeCIO1 = (256 - pDmInf->wMonAdr) - FINS_CMDMON_MAX_CNT;
						ulAddr = Fs_FinsAddr( pDmInf->nPrtType, pDmInf->nDevType, pDmInf->wMonAdr + FINS_CMDMON_MAX_CNT, 0 );
						memcpy( &cFinsCmd[2], &ulAddr, 4 );
						memcpy( &cFinsCmd[6], &wSizeCIO1, 2 );
						/*ﾜｰｸﾊﾞｯﾌｧｸﾘｱ*/
						memset(cRcvDataWk, '\0', sizeof(cRcvDataWk));
						/*ｺﾏﾝﾄﾞ送受信*/
						nret = FinsSndRcv( pDmInf, cFinsCmd, 8, cRcvDataWk );
						if (0 == nret) {
							/* 読み込んだサイズをバイト単位に変換して受信バッファへコピー */
							memcpy(&cRcvData[4 + (FINS_CMDMON_MAX_CNT * sizeof(WORD))], &cRcvDataWk[4], 4 + (wSizeCIO1 * sizeof(WORD)));
						}
						else {
							return(nret);
						}
					}
					/* 256より後のデータを取得する */
					ulAddr = Fs_FinsAddr( pDmInf->nPrtType, pDmInf->nDevType, pDmInf->wMonAdr + (256 - pDmInf->wMonAdr), 0 );
					memcpy( &cFinsCmd[2], &ulAddr, 4 );
					if (FINS_CMDMON_MAX_CNT < wSizeCIO2) {
						wSizeCIO2 = FINS_CMDMON_MAX_CNT;
					}
					memcpy(&cFinsCmd[6], &wSizeCIO2, 2);
					/*ﾜｰｸﾊﾞｯﾌｧｸﾘｱ*/
					memset(cRcvDataWk, '\0', sizeof(cRcvDataWk));
					/*ｺﾏﾝﾄﾞ送受信*/
					nret = FinsSndRcv(pDmInf, cFinsCmd, 8, cRcvDataWk);
					if (0 == nret) {
						memcpy( 
								&cRcvData[4 + ((256 - pDmInf->wMonAdr) * sizeof(WORD))],
								&cRcvDataWk[4],
								wSizeCIO2
								);
						if (FINS_CMDMON_MAX_CNT < (wSize - (256 - pDmInf->wMonAdr))) {
							ulAddr = Fs_FinsAddr( pDmInf->nPrtType, pDmInf->nDevType, pDmInf->wMonAdr + (256 - pDmInf->wMonAdr) + FINS_CMDMON_MAX_CNT, 0 );
							memcpy( &cFinsCmd[2], &ulAddr, 4 );
							wSizeCIO2 = (wSize - (256 - pDmInf->wMonAdr)) - FINS_CMDMON_MAX_CNT;
							memcpy(&cFinsCmd[6], &wSizeCIO2, 2);
							/*ﾜｰｸﾊﾞｯﾌｧｸﾘｱ*/
							memset(cRcvDataWk, '\0', sizeof(cRcvDataWk));
							/*ｺﾏﾝﾄﾞ送受信*/
							nret = FinsSndRcv(pDmInf, cFinsCmd, 8, cRcvDataWk);
							if (0 == nret) {
								memcpy( 
										&cRcvData[4 + ((256 - pDmInf->wMonAdr + FINS_CMDMON_MAX_CNT) * sizeof(WORD))],
										&cRcvDataWk[4],
										wSizeCIO2
										);
							}
						}
					}
				}
			}
			else if (pDmInf->nDevType >= LDEV_EM0) {
				/*EMバンク指定の場合、一度に50ﾁｬﾈﾙしか取得できないため、繰り返し処理する*/
				WORD			wSizeEM = FINS_EMMON_MAX_CNT;
				short			nSize = 0;
				for (i = 0; i < (DMON_100CNT_X / FINS_EMMON_MAX_CNT); i++) {
					/*50データを取得*/
					nSize = Fs_EmMonitor(cFinsCmd, pDmInf->nPrtType, pDmInf->nDevType, pDmInf->wMonAdr + (FINS_EMMON_MAX_CNT * i), wSizeEM);
					/*ﾜｰｸﾊﾞｯﾌｧｸﾘｱ*/
					memset(cRcvDataWk, '\0', sizeof(cRcvDataWk));
					/*ｺﾏﾝﾄﾞ送受信*/
					nret = FinsSndRcv( pDmInf, cFinsCmd, nSize, cRcvDataWk );
					/* 50ﾁｬﾈﾙ分のデータを受信バッファへコピー */
					if ( nret == 0 ){
						memcpy(
								&cRcvData[4 + ((FINS_EMMON_MAX_CNT * sizeof(WORD)) * i)],
								&cRcvDataWk[34],
								(FINS_EMMON_MAX_CNT * sizeof(WORD))
								);
					}
					else {
						break;
					}
				}
			}
			else {
				/*100WORDと50WORDでｺﾏﾝﾄﾞを分けて処理する*/
				WORD	wTempSize = DMON_100CNT_S;
				memcpy(&cFinsCmd[6], &wTempSize, 2 );
				/*ﾜｰｸﾊﾞｯﾌｧｸﾘｱ*/
				memset(cRcvDataWk, '\0', sizeof(cRcvDataWk));
				/*ｺﾏﾝﾄﾞ送受信*/
				nret = FinsSndRcv( pDmInf, cFinsCmd, 8, cRcvDataWk );
				if ( nret == 0 ){
					/*取得した100WORD分をｺﾋﾟｰ*/
					memcpy( cRcvData, cRcvDataWk, 4 + DMON_100CNT_S * sizeof(WORD));
					/*次の50WORD*/
					ulAddr = Fs_FinsAddr( pDmInf->nPrtType, pDmInf->nDevType, pDmInf->wMonAdr + wTempSize, 0 );
					memcpy( &cFinsCmd[2], &ulAddr, 4 );
					wTempSize = DMON_100CNT_X - DMON_100CNT_S;
					memcpy( &cFinsCmd[6], &wTempSize,  2 );
					memset(cRcvDataWk, '\0', sizeof(cRcvDataWk));
					nret = FinsSndRcv( pDmInf, cFinsCmd, 8, cRcvDataWk );
					if ( nret == 0 ){
						/*取得した100WORD分をｺﾋﾟｰ*/
						memcpy( &cRcvData[4 + (DMON_100CNT_S * sizeof(WORD))], &cRcvDataWk[4], wTempSize * sizeof(WORD));
					}
				}
			}
		}
		else {
			/*100WORDと50WORDでｺﾏﾝﾄﾞを分けて処理する*/
			WORD	wTempSize = DMON_100CNT_S;
			memcpy(&cFinsCmd[6], &wTempSize, 2 );
			nret = FinsSndRcv( pDmInf, cFinsCmd, 8, cRcvDataWk );
			if ( nret == 0 ){
				/*取得した100WORD分をｺﾋﾟｰ*/
				memcpy(cRcvData, cRcvDataWk, 4 + DMON_100CNT_S * sizeof(WORD));
				/*次の50WORD*/
				ulAddr = Fs_FinsAddr( pDmInf->nPrtType, pDmInf->nDevType, pDmInf->wMonAdr + wTempSize, 0 );
				memcpy( &cFinsCmd[2], &ulAddr, 4 );
				wTempSize = DMON_100CNT_X - DMON_100CNT_S;
				memcpy( &cFinsCmd[6], &wTempSize,  2 );
				/*ﾜｰｸﾊﾞｯﾌｧｸﾘｱ*/
				memset(cRcvDataWk, '\0', sizeof(cRcvDataWk));
				/*ｺﾏﾝﾄﾞ送受信*/
				nret = FinsSndRcv( pDmInf, cFinsCmd, 8, cRcvDataWk );
				if ( nret == 0 ){
					/*取得した100WORD分をｺﾋﾟｰ*/
					memcpy( &cRcvData[4 + (DMON_100CNT_S * sizeof(WORD))], &cRcvDataWk[4], wTempSize * sizeof(WORD));
				}
			}
		}
	}
	else {
		if ( isPLC_C_series( pDmInf->nPrtType ) ){
			/* SYSMAC-Cｼﾘｰｽﾞの場合 */
			BYTE			cRcvDataWk[1024];

			if ( (pDmInf->nDevType == LDEV_CH) && (pDmInf->wMonAdr <= 255) && (256 <= (pDmInf->wMonAdr + wSize)) ){
				/* CIOが256をまたぐ場合はｺﾏﾝﾄﾞを２回に分ける 2000.09.28 */
				WORD			wSizeCIO1;
				WORD			wSizeCIO2;

				/* 255より前のデータを取得 */
				wSizeCIO1 = 256 - pDmInf->wMonAdr;
				wSizeCIO2 = wSize - wSizeCIO1;
				memcpy( &cFinsCmd[6], &wSizeCIO1, 2 );
				nret = FinsSndRcv( pDmInf, cFinsCmd, 8, cRcvDataWk );
				if ( nret == 0 ){
					/* 読み込んだサイズをバイト単位に変換して受信バッファへコピー */
					memcpy( cRcvData, cRcvDataWk, 4+wSizeCIO1*2 );

					/* 256より後のデータを取得する */
					ulAddr = Fs_FinsAddr( pDmInf->nPrtType, pDmInf->nDevType, pDmInf->wMonAdr + wSizeCIO1, 0 );
					memcpy( &cFinsCmd[2], &ulAddr, 4 );
					memcpy( &cFinsCmd[6], &wSizeCIO2, 2 );
					wSizeCIO1 *= 2;
					wSizeCIO2 *= 2;
					nret = FinsSndRcv( pDmInf, cFinsCmd, 8, cRcvDataWk );
					memcpy( &cRcvData[4+wSizeCIO1], &cRcvDataWk[4], wSizeCIO2 );
				}
			}
			else if ( pDmInf->nDevType >= LDEV_EM0 ){
				/* EMバンク指定の場合、一度に50ﾁｬﾈﾙしか取得できない 2000.10.24 */
				WORD			wSizeEM;
				short			nSize;

				/* 前の50データを取得 */
				wSizeEM = ( wSize > 50 ) ? 50 : wSize;
				nSize = Fs_EmMonitor( cFinsCmd, pDmInf->nPrtType, pDmInf->nDevType, pDmInf->wMonAdr, wSizeEM );
				nret = FinsSndRcv( pDmInf, cFinsCmd, nSize, cRcvDataWk );
				/* 50ﾁｬﾈﾙ分のデータを受信バッファへコピー */
				if ( nret == 0 ){
					memcpy( &cRcvData[4], &cRcvDataWk[34], 100 );

					if ( wSize > 50 ){
						/* 後ろの50データを取得 */
						wSizeEM = wSize - 50;
						nSize = Fs_EmMonitor( cFinsCmd, pDmInf->nPrtType, pDmInf->nDevType, pDmInf->wMonAdr+50, wSizeEM );
						nret = FinsSndRcv( pDmInf, cFinsCmd, nSize, cRcvDataWk );
						if ( nret == 0 ){
							memcpy( &cRcvData[104], &cRcvDataWk[34], 100 );
						}
					}
				}
			}
			else {
				nret = FinsSndRcv( pDmInf, cFinsCmd, 8, cRcvData );
			}
		}
		else {
			nret = FinsSndRcv( pDmInf, cFinsCmd, 8, cRcvData );
		}
	}

	return	nret;
}
// ==========================================================================
///**
//* Dm_Mon100の説明 \n
//* 連続モニタのモニタ処理 \n
//* NSV5:モニタ可能アドレス数を変数に保持して可変にする\n
//*
//* @return	int		常に０\n
//*
//*/
// ==========================================================================
int		Dm_Mon100()
{
	PUF_DMON_INFO 	pDmInf;
	BYTE			cFinsCmd[1024];
	BYTE			cRcvData[1024];
	BYTE			cStrData[1024];
	short			nSize;
	short			i;				/* カウンタ            */
	short			nret;			/* 戻り値              */
	short			nDataPos;		/* データ書き込み位置  */
	WORD			wSize;

	if ( NULL == pDmonConf ){
		return	0;
	}

	// ウェイト処理
	if ( pDmonConf->nCntWait > 0 ){
		pDmonConf->nCntWait--;
		return	0;
	}

	/* Finsコマンド発行によるモニタ処理 */
	/* NSV5:デバイスモニタのQVGA画面対応 - 連続モニタのアドレス数を可変にした */
	for( i=pDmonConf->nStartMon ; i<pDmonConf->n100MonAdr ; i++ ){
		pDmInf = &pDmonConf->uf_DmMon100[i];

		// このホスト行がホスト未設定の場合は処理しない
		if ( 0 == pDmInf->nFlg ){
			continue;
		}

		// 処理中ホスト行番号をセット
		pDmonConf->nEntryNo = i;

		// エラー時リトライ開始ホスト行をセット
		pDmonConf->nStartMon = i;

		/// ＰＬＣ種別未取得なら取得する
		if ( pDmInf->nPlcType <= 0 ){
			nret = Dm_SetPlcType( pDmInf, 0 );
			if ( nret <= 0 ){
				/* ０なら機種読出異常、マイナスなら対象外のPLC */
				TRACE1(("DEVMON : 0501 Error !:%d\n", nret));
				if ( nret < 0 ){
					/// [接続できないＰＬＣです]
				}
				return	0;
			}
		}

		/// ＰＬＣステータス読出
		nret = Dm_modeMon_Disp( pDmInf, cFinsCmd, cRcvData, i, NULL );
		if ( nret != 0 ){
			if ( nret != DMERR_RETRY ){
				// 連続してメッセージボックスが表示されないようにウェイト 2000.09.28
				pDmonConf->nCntWait  = 5;
				if ( nret >= DMERR_HOSTCLR_CHECK ){
					// ホスト情報クリア 2000.10.05
					TRACE1(("DMON: CLEAR HOST(%d)\n",i));
					Dm_ClearHost( i );
				}
			}
			return	0;
		}

		// このホスト行がデバイス未設定の場合は処理しない
		if ( pDmInf->nDevType == LDEV_NON ){
			continue;
		}

		///-------------------------------
		/// ホストの登録デバイス読出
		///-------------------------------

		// 開始アドレスが不連続領域の存在しない部分を指している場合は後方の存在する領域の先頭アドレスにずらす
		/* 最大サイズを超えないようにサイズを取得する 2000.09.21 */
		wSize = Dm_CalDevReadSize( pDmInf, pDmonConf->n100MonCnt );
		nret = Fs_read100ch( pDmInf, wSize, cFinsCmd, cRcvData );
		if ( nret != 0 ){
			/* [連続ﾓﾆﾀ]モニタ受信エラー */
			if ( nret != DMERR_RETRY ){
				nDataPos = AD_DMMONADRDAT + OFF_DMADRMON*i;
				memset( &cRcvData[4], 0x00, (pDmonConf->n100MonCnt * pDmonConf->n100MonAdr) );
				VLA_EvntWrite(SMEM_OM_SYS, nDataPos, pDmonConf->n100MonCnt, (short *)&cRcvData[4] );
				nDataPos = AD_DMMONADRSTR + OFF_DMADRMON*i;
				memset( &cStrData[0], 0x00, (pDmonConf->n100MonCnt * pDmonConf->n100MonAdr) );
				VLA_EvntWrite(SMEM_OM_SYS, nDataPos, pDmonConf->n100MonCnt, (short *)cStrData );
				/* 連続してメッセージボックスが表示されないようにウェイト 2000.09.28 */
				pDmonConf->nCntWait  = 2;
				if ( nret == DMERR_DEVCLR ){
					/* エラーなら保持していた設定に戻す 2000.09.20 */
					Dm_KeepDevInfo( 1, i );
				}
				/* ホスト情報クリア 2000.10.05 */
				if ( nret >= DMERR_HOSTCLR_CHECK ){
					TRACE1(("DMON: CLEAR HOST(%d)\n", i));
					Dm_ClearHost( i );
				}
			}
			return( 0 );
		}

		// モニタデータの数値表示
		nDataPos = AD_DMMONADRDAT + OFF_DMADRMON*i;
		VLA_EvntWrite(SMEM_OM_SYS, nDataPos, wSize, (short *)&cRcvData[4] );

		// モニタデータの文字列への変換(表示可能文字以外は「.」にする)
		BYTE*	lpMB = &cRcvData[4];	// 受信データ格納先頭
		int		j;
		for( j=0 ; j<(pDmonConf->n100MonCnt * sizeof(WORD)) ; j++ ){
			if( wSize*2 <= j ){
				memset( &cStrData[j], 0x20, (pDmonConf->n100MonCnt * sizeof(WORD))-j );
				break;
			}
			if( _issjis1( *(lpMB+0) ) && _issjis2( *(lpMB+1) ) ) {
				cStrData[j++] = *lpMB++;
				cStrData[j]   = *lpMB++;
			}
			else if ( iscntrl( *lpMB ) || *lpMB > 0x7F ){
				cStrData[j] = '.';
				lpMB++;
			}
			else{
				cStrData[j] = *lpMB++;
			}
		}

		// モニタデータの文字列表示
		nDataPos = AD_DMMONADRSTR + OFF_DMADRMON*i;
		VLA_EvntWrite(SMEM_OM_SYS, nDataPos, pDmonConf->n100MonCnt, (short *)cStrData );

		/* 背景色変更 2000.10.20 */
		if ( nDoChgCol[i] ){
			TRACE1(("\n <<< DMON100 nDoChgCol=%d, i=%d >>>\n", nDoChgCol[i], i));
			if ( nDoChgCol[i] == 1 ){
				Dm_ChgAdrCol( pDmInf, i );
				nDoChgCol[i] = 0;
			} else {
				nDoChgCol[i] -= 1;
			}
		}

		/* モニタ成功時のモニタ設定を保持 2000.09.20 */
		Dm_KeepDevInfo( 0, i );
	}

	pDmonConf->nStartMon = 0;
	return	0;
}

// **************************************************************************
// 機能		:	故障情報モニタ処理（定周期モニタ）
// **************************************************************************

// ==========================================================================
// 機能		: 運転停止/継続異常情報より故障情報メッセージ番号一覧を生成
// 備考		：故障情報モニタ画面において、ＰＬＣが選択済みなら、定周期呼出
// ==========================================================================
static short Dm_GetErrMsgList( WORD wHaltErr, WORD wContErr, short pErrList[40], short nPROT ){
	ASSERT(pcBuff != NULL);
	ASSERT(pErrList != NULL);

	short	nCnt = 0;
	short	i,j;

	if ( isPLC_C_series( nPROT ) ){
		// MailBox
		BYTE	bErrArray[2];
		bErrArray[0] = (BYTE)wHaltErr;	// 運転停止異常
		bErrArray[1] = (BYTE)wContErr;	// 運転継続異常
		for( i = 0; i < 2; i++ ){
			BYTE	bErr = bErrArray[i];
			BYTE	bChk = 1;
			for( j = 0 ; j < 8 ; j++ ){
				if ( bErr & bChk ){
					pErrList[nCnt++] = 100 + (i*50) + j;
				}
				bChk <<= 1;
			}
		}
	}else{
		// FINS
		WORD	wErrArray[2];
		wErrArray[0] = wHaltErr & 0xFF40;	// 運転停止異常
		wErrArray[1] = wContErr & 0xFFFC;	// 運転継続異常

		for( i = 0 ; i < 2 ; i++ ){
			WORD	wErr = wErrArray[i];
			WORD	wChk = 1;
			for( j = 0; j < 16; j++ ){
				if ( wErr & wChk ){
					pErrList[nCnt++] = (i*50) + j;
				}
				wChk <<= 1;
			}
		}
	}

	return	nCnt;
}




// ==========================================================================
//
// 機能		:	故障情報モニタ処理
//
// 返り値	:	０固定
//
// 機能説明	:	選択したホストからステータス読み出しにより故障情報を取得する
//
// ==========================================================================
static int		Dm_ErrInfo()
{
	PUF_DMON_INFO 	pDmInf;
	BYTE			cFinsCmd[32];
	BYTE			cRcvData[1024];
	short			nErrList[40];
	short			i;
	short			nListCnt;
	short			nDataPos;		/* データ書き込み位置  */
	short			nret;			/* 戻り値              */

	/* ホスト選択確認 2000.08.24 */
	if ( NULL == pDmonConf ){
		return	0;
	}

	// 故障情報のホスト設定情報
	pDmInf = &pDmonConf->uf_DmErrInf;
	if ( NULL == pDmInf ){
		return	0;
	}

	// ホスト未設定の場合は処理しない
	if ( pDmInf->nFlg == 0 ){
		return	0;
	}

	// ウェイト処理
	if ( pDmonConf->nCntWait != 0 ){
		// 次のタイマイベントに続きを実行
		pDmonConf->nCntWait = 0;
		return	0;
	}

	/// ＰＬＣ種別未取得なら取得する
	if ( pDmInf->nPlcType <= 0 ){
		nret = Dm_SetPlcType( pDmInf, 0 );
		if ( nret <= 0 ){
			/* ０なら機種読出異常、マイナスなら対象外のPLC */
			TRACE1(("DEVMON : 0501 Error !:%d\n", nret));
			if ( nret < 0 ){
				/// [接続できないＰＬＣです]

				/// ホスト情報クリア
//				Dm_ClearHost( 0 );
			}
			return	0;
		}
	}

	/// 故障情報読み出し
	nret = Dm_modeMon_Disp( pDmInf, cFinsCmd, cRcvData, 0, NULL );
	if ( nret != 0 ){
		// 連続してメッセージボックスが表示されないようにウェイト 2000.09.28
		pDmonConf->nCntWait = 1;
		if ( nret != DMERR_RETRY ){
			if ( nret >= DMERR_HOSTCLR_CHECK ){
				// ホスト情報クリア 2000.10.05
				Dm_ClearHost( 0 );
			}
		}
		return	0;
	}

	WORD	wHaltErr = 0;
	WORD	wContErr = 0;

	/// PLC動作モード読出のレスポンス内の情報運転停止異常情報/運転継続異常情報を取り出す
	Fr_ErrData( (char*)cRcvData, &wHaltErr, &wContErr, pDmInf->nPrtType );

	/// 運転停止異常情報/運転継続異常情報から発生中エラーリストを作成
	memset( nErrList, 0, sizeof(nErrList ) );
	pDmInf->nErrCnt = Dm_GetErrMsgList( wHaltErr, wContErr, nErrList, pDmInf->nPrtType );

	/// エラー番号からエラーメッセージ文字列に変換して表形式で表示
	for( i = nListCnt = 0 ; i < CNT_ERRTYPEMAX ; i++ ){
		if ( nErrList[nListCnt] == cDmonErrMes[i].nErrNo ){
			TCHAR			szBuff[STRING_MAX] = {0};
			char			cErrMes[32];

			nDataPos = AD_DMERRINFO + (OFF_DMERR * nListCnt);
			LoadString( 0, GetPLCErrStrID(cDmonErrMes[i].nErrNo), szBuff, sizeof(szBuff) );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuff, -1, (LPSTR)cErrMes, 32, NULL, NULL);
			VLA_EvntWrite(SMEM_OM_SYS, nDataPos, 15, (short *)cErrMes );

			if ( ++nListCnt >= pDmInf->nErrCnt ){
				break;
			}
		}
	}

	/// 表示した故障情報以降の余計な行はクリア
	memset( cRcvData, 0x00, 32 );
	for ( i = nListCnt ; i < CNT_ERRTYPEMAX ; i++ ){
		nDataPos = AD_DMERRINFO + (OFF_DMERR * i);
		VLA_EvntWrite(SMEM_OM_SYS, nDataPos, 15, (short *)cRcvData );
	}

	return	0;
}



// **************************************************************************
// 機能		:	スイッチボックスモニタ処理（定周期モニタ）
// **************************************************************************
// ==========================================================================
/**
* Dm_SBX_Bitの説明 \n
* SwitchBoxのビットモニタ処理 \n
* Dm_SwitchBoxから呼び出される \n
* TIM/CNTの場合は専用のコマンドを作成してTU/CUもモニタを行なう\n
*
* @param	PUF_DMON_INFO	pDmInf	I/O:モニタ対象の情報(UF_DMON_INFO)\n
* @param	PSWBOX_BIT		pBitMon	I/O:ビットモニタ情報
*
* @return	int		1:モニタ成功 or モニタ不要\n
*					0:モニタ失敗（通信異常）
*
* @see		Dm_SwitchBox
*/
// ==========================================================================
static int		Dm_SBX_Bit(
	PUF_DMON_INFO		pDmInf		// モニタ対象の情報
){
	BYTE			cFinsCmd[512];
	BYTE			cRcvData[1024];
	short			i;
	short			nPos;			/* データ位置          */
	short			nSize;			/* コマンドサイズ      */
	short			nret;			/* 戻り値              */
	short			nDNo;			/* モニタデータ番号    */
	ULONG			ulAddr;			/* Finsアドレス        */
	PSWBOX_BIT		pBitMon;		// スイッチボックス：ビットモニタ情報

	/* パラメータチェック */
	if( pDmonConf == NULL ){ return	0; }
	if( pDmInf    == NULL ){ return	0; }
	pBitMon   = pDmonConf->SboxInfo.pBit_Monitor;
	if( pBitMon   == NULL ){ return	0;; }

	/********************************************/
	/* 通信実行確認                             */
	/********************************************/
	if( pDmonConf->SboxInfo.nPageBitMax == 0 ){
		return	1;
	}
	
	/********************************************/
	/* ビットモニタの処理                       */
	/********************************************/
	/* 表示中のデータ番号をページから求める */
	nPos = pDmonConf->SboxInfo.nPageBit * pDmonConf->nSboxCnt;
	/* コマンドを作成して通信を行う */
	for( i = 0 ; i < pDmonConf->nSboxCnt; i++ ){
		nDNo = nPos + i;
		if( nDNo >= pDmonConf->SboxInfo.nBitCnt ){
			break;
		}
		TRACE1(("Dm_SBX_Bit:%d:<%02X:%04X>\n", nDNo, pBitMon->wDev[nDNo], pBitMon->wAddrIOM[nDNo] ));

		/* TU/CUは専用コマンドに変更 */
		if ( (pBitMon->wDev[nDNo]==LDEV_TIM) || (pBitMon->wDev[nDNo]==LDEV_CNT) ){
			nSize = Fs_TUCUMonitor( cFinsCmd, PLC_FINS_ETN, pBitMon->wDev[nDNo], pBitMon->wAddrIOM[nDNo] );
		} else {
			/* 0101コマンド作成 */
			nSize = Fs_read1ch( cFinsCmd, PLC_FINS_ETN, pBitMon->wDev[nDNo], pBitMon->wAddrIOM[nDNo] );
		}

		/* Finsコマンド送受信実行 */
		TRACE1(("[Snd BitMonitor] ================================"));
		TRACE_LOOPWCR1(j, 0, nSize, 25, ("%02X ", (BYTE)cFinsCmd[j]));
		TRACE1(("\n\n"));

		nret = FinsSndRcv( pDmInf, cFinsCmd, nSize, cRcvData );

		TRACE1(("[Rcv]"));
		TRACE_LOOPWCR1(j, 0, nSize, 25, ("%02X ", (BYTE)cRcvData[j]));
		TRACE1(("\n\n"));

		if( nret != 0 ){
			/* [SwitchBox]モニタ受信エラー */
			if( nret != DMERR_RETRY ){
				/* 連続してメッセージボックスが表示されないようにウェイト */
				pDmonConf->nCntWait  = 5;
				/* SBTで設定が正しく無い時も通信エラーになる */
				if( (nret==DMERR_DEVCLR) ||
					(nret>=DMERR_HOSTCLR_CHECK) ){
					/* ホスト情報クリア */
					TRACE1(("DMON: CLEAR HOST(0)\n"));
					Dm_ClearHost( 0 );
				}
			}
			return	0;
		}

		/* [SwitchBox]モニタ受信成功 */
		/* モニタ結果を保存 */
		pBitMon->bComuFlg[nPos+i] = 1;
		if ( (pBitMon->wDev[nPos+i]==LDEV_TIM) || (pBitMon->wDev[nPos+i]==LDEV_CNT) ){
			Fr_TUCUMonitor( cRcvData, pDmInf->nPrtType, &pBitMon->wData[nDNo], &pBitMon->bTUCU[nDNo] );
		} else {
			memcpy( &pBitMon->wData[nDNo], &cRcvData[4], 2 );
		}
	}

	return	1;
}

// ==========================================================================
/**
* Dm_SBX_Watchの説明 \n
* SwitchBoxのウォッチモニタ処理 \n
* Dm_SwitchBoxから呼び出される
*
* @param	PUF_DMON_INFO	pDmInf		I/O:モニタ対象の情報(UF_DMON_INFO)\n
* @param	PSWBOX_WATCH	pWatchMon	I/O:ウォッチモニタ情報
*
* @return	int		1:モニタ成功 or モニタ不要\n
*					0:モニタ失敗（通信異常、ポインタ異常）
*
* @see		Dm_SwitchBox
*/
// ==========================================================================
static int		Dm_SBX_Watch(
		PUF_DMON_INFO		pDmInf		// モニタ対象の情報
){
	BYTE			cFinsCmd[512];
	BYTE			cRcvData[1024];
	short			nCnt;			/* 読込みデータ数      */
	short			nPos;			/* データ位置          */
	short			nSize;			/* コマンドサイズ      */
	short			nret;			/* 戻り値              */
	PSWBOX_WATCH	pWatchMon;
	
	/* パラメータチェック */
	if( pDmonConf == NULL ){ return	0; }
	if( pDmInf     == NULL ){ return	0; }
	pWatchMon = pDmonConf->SboxInfo.pWatch_Monitor;
	if( pWatchMon == NULL ){ return	0; }

	/********************************************/
	/* 通信実行確認                             */
	/********************************************/
	if( pDmonConf->SboxInfo.nPageWatchMax == 0 ){
		return	1;
	}
	
	/********************************************/
	/* ビット情報のモニタ処理                   */
	/********************************************/
	nSize = 0;
	if( pDmonConf->nSboxCnt == DMON_SBOX_S ){
		/* SVGAの時・・・全データをモニタする */
		nPos=0;
		nCnt = pDmonConf->SboxInfo.nWatchBCnt;
		if( nCnt > 0 ){
			nSize = Fs_0104Monitor( cFinsCmd, pDmInf->nPrtType, pWatchMon->wDevBit, pWatchMon->wAddrIOMBit, nCnt );
		}
	} else {
		/* VGAの時・・・8データに分けてモニタする */
		nPos = pDmonConf->SboxInfo.nPageWatch;
		if( pDmonConf->SboxInfo.nWatchBCnt > nPos*8 ){
			if( pDmonConf->SboxInfo.nWatchBCnt >= (nPos+1)*8 ){
				nCnt = 8;
			} else {
				nCnt = pDmonConf->SboxInfo.nWatchBCnt - (nPos*8);
			}
			#if DEBUGMASK & 1
			TRACE1(("Dm_SBX_Watch:b:nCnt=%d\n", nCnt ));
			for ( int qi=0; qi < nCnt; qi++ ){
				int qp = nPos*8 + qi;
				TRACE1(("Dm_SBX_Watch:b:%2d:<%02X:%04X>\n", qp, pWatchMon->wDevBit[qp], pWatchMon->wAddrIOMBit[qp] ));
			}
			#endif
			nSize = Fs_0104Monitor( cFinsCmd, pDmInf->nPrtType, &pWatchMon->wDevBit[(nPos*8)], &pWatchMon->wAddrIOMBit[(nPos*8)], nCnt );
		}
	}

	/* Finsコマンド送受信実行 */
	if( nSize > 0 ){
		TRACE1(("[Snd WatchMonitor] =============================="));
		TRACE_LOOPWCR1(j, 0, nSize, 25, ("%02X ", (BYTE)cFinsCmd[j]));
		TRACE1(("\n\n"));

		nret = FinsSndRcv( pDmInf, cFinsCmd, nSize, cRcvData );

		TRACE1(("[Rcv] nSize=%d, nret=%d", nSize, nret));
		TRACE_LOOPWCR1(j, 0, nSize + 6, 25, ("%02X ", (BYTE)cRcvData[j]));
		TRACE1(("\n\n"));
	} else {
		nret = 0;
	}

	/* 受信結果の確認 */
	/* 通信してOKの時は以下のnretが0でnSizeが1以上 */
	if( nSize>0 ){
		if( nret!=0 ){
			// 通信エラーが発生している
			goto SBXWEND;
		}else{
			pWatchMon->bComuFlg[0] = 1;
			Fr_0104Monitor( cRcvData, pDmInf->nPrtType, &pWatchMon->wDevBit[(nPos*8)], &pWatchMon->wDataBit[(nPos*8)], nCnt );
		}
	}

	/********************************************/
	/* チャネル情報のモニタ処理                 */
	/********************************************/
	nSize = 0;
	if( pDmonConf->nSboxCnt == DMON_SBOX_S ){
		/* SVGAの時・・・全データをモニタする */
		nPos=0;
		nCnt = pDmonConf->SboxInfo.nWatchCCnt;	/* APT02-119 チャネル情報の要素数を設定 2003.02.12 */
		nSize = Fs_0104Monitor( cFinsCmd, pDmInf->nPrtType, &pWatchMon->wDevCH[(nPos*8)], &pWatchMon->wAddrIOMCH[(nPos*8)], pDmonConf->SboxInfo.nWatchCCnt );
	} else {
		/* VGAの時・・・8データのモニタする */
		nPos = pDmonConf->SboxInfo.nPageWatch;
		if( (nPos*8) < pDmonConf->SboxInfo.nWatchCCnt ){
			if( pDmonConf->SboxInfo.nWatchCCnt >= (nPos+1)*8 ){
				nCnt = 8;
			} else {
				nCnt = pDmonConf->SboxInfo.nWatchCCnt - (nPos*8);
			}
			#if DEBUGMASK & 1
			TRACE1(("Dm_SBX_Watch:w:nCnt=%d\n", nCnt ));
			for ( int qi = 0; qi < nCnt; qi++ ){
				int qp = nPos*8 + qi;
				TRACE1(("Dm_SBX_Watch:w:%2d:<%02X:%04X>\n", qp, pWatchMon->wDevCH[qp], pWatchMon->wAddrIOMCH[qp] ));
			}
			#endif
			nSize = Fs_0104Monitor( cFinsCmd, pDmInf->nPrtType, &pWatchMon->wDevCH[nPos*8], &pWatchMon->wAddrIOMCH[(nPos*8)], nCnt );
		}
	}
	/* Finsコマンド送受信実行 */
	if( nSize <= 0 ){
		return	1;
	}
	nret = FinsSndRcv( pDmInf, cFinsCmd, nSize, cRcvData );

	/* 受信結果の確認 */
	if( nret == 0 ){
		pWatchMon->bComuFlg[1] = 1;
		Fr_0104Monitor( cRcvData, pDmInf->nPrtType, &pWatchMon->wDevCH[(nPos*8)], &pWatchMon->wDataCH[(nPos*8)], nCnt );
	}

	/********************************************/
	/* モニタ結果処理                           */
	/********************************************/
SBXWEND:
	if( nret != 0 ){
		/* [SwitchBox]モニタ受信エラー */
		TRACE1(("DEVMON : Dm_SBX_Watch Error !:%d\n", nret));
		if( nret != DMERR_RETRY ){
			/* 連続してメッセージボックスが表示されないようにウェイト */
			pDmonConf->nCntWait  = 5;
			/* SBTが正しく無い時もエラー */
			if ( (nret==DMERR_DEVCLR) || (nret>=DMERR_HOSTCLR_CHECK) ){
				/* ホスト情報クリア */
				TRACE1(("DMON: CLEAR HOST(0)\n"));
				Dm_ClearHost( 0 );
			}
		}
		return	0;
	}

	/* [SwitchBox]モニタ受信成功 */

	return	1;
}

// ==========================================================================
/**
* Dm_SwitchBoxの説明 \n
* SwitchBoxのモニタ周期毎に呼び出される関数（200ms毎） \n
* ホスト選択済みの場合にステータス読出を行なう
* ホスト選択済みでグループも選択済みの場合には設定されているアドレスを\n
* モニタし、モニタ結果を$TRに反映する\n
*
* @return	int		0のみ(固定)\n
*
* @see		Dm_Monitor
*/
// ==========================================================================
static int		Dm_SwitchBox()
{
	PUF_DMON_INFO 	pDmInf;
	BYTE			cRcvData[1024];
	BYTE			cFinsCmd[64];
	short			nSize;			/* コマンドサイズ      */
	short			nret;			/* 戻り値              */

	/* パラメータチェック */
	if( pDmonConf == NULL ){
		return	0;
	}

	pDmInf = &pDmonConf->uf_DmSwitchBox;
	if( pDmInf == NULL ){
		return	0;
	}

	// ホスト未設定の場合は処理しない
	if( pDmInf->nFlg == 0 ){
		return	0;
	}

	if( pDmonConf->nCntWait > 0 ){
		pDmonConf->nCntWait--;
		return	0;
	}

	/// ＰＬＣ種別未取得なら取得する
	if ( pDmInf->nPlcType <= 0 ){
		nret = Dm_SetPlcType( pDmInf, 0 );
		if ( nret <= 0 ){
			/* ０なら機種読出異常、マイナスなら対象外のPLC */
			TRACE1(("DEVMON : 0501 Error !:%d\n", nret));
			if ( nret < 0 ){
				/// [接続できないＰＬＣです]
			}
			return	0;
		}
	}

	// ホストのＰＬＣステータス読出
	nret = Dm_modeMon_Disp( pDmInf, cFinsCmd, cRcvData, 0, NULL );
	if( nret != 0 ){
		TRACE1(("DEVMON : 0601 Error !:%d\n", nret));
		if( nret != DMERR_RETRY ){
			/* 連続してメッセージボックスが表示されないようにウェイト */
			pDmonConf->nCntWait  = 5;
			/* ホスト情報クリア */
			if( nret >= DMERR_HOSTCLR_CHECK ){
				TRACE1(("DMON: CLEAR HOST(0)\n"));
				Dm_ClearHost( 0 );
			}
		}
		return	0;
	}

	/********************************************/
	/* SwitchBox情報読み出し                    */
	/********************************************/
	nret = ( pDmonConf->SboxInfo.nMonitorType == 0 )
				? Dm_SBX_Bit( pDmInf )			// ビットモニタの場合
				: Dm_SBX_Watch( pDmInf );		// ウォッチモニタの場合

	if( nret != 1 ){
		TRACE1(("DMON: Dm_SwitchBox: monitor error!\n"));
		return	0;
	}

	/* 受信結果を表示内容に反映する */
	SBX_DispMonitorInfo( pDmonConf );

	return	0;
}


// **************************************************************************
// 機能		:	定周期モニタ ： 表示中画面番号に応じて各モニタ処理を呼び出す
// **************************************************************************
// **************************************************************************
/**
* Dm_Monitorの説明 \n
* ユーザ定義部品用の定周期タイマーから呼び出される関数 \n
* 周期は画面毎に設定されている \n
* 登録モニタ： 200ms \n
* 連続モニタ： 600ms \n
* 故障情報  ：1000ms \n
* SwitchBox ： 200ms \n
* 現在表示中の画面を判断して、対応するモニタ用の関数を呼び出す\n
*
* @param	void
*
* @return	int		0のみ\n
*/
// ==========================================================================
int Dm_Monitor()
{
	if ( NULL == pDmonConf ){
		return	0;
	}

	
	/* 受信待ち中フラグ追加、受信待ちなら処理を行わない 2000.09.21 */
	if ( pDmonConf->nRcvWait ){
		TRACE1(("Dm_Monitor#pDmonConf->nRcvWait == TRUE\n"));
		return	0;
	}

	pDmonConf->nRcvWait = TRUE;

	// 表示中画面番号により、該当するモニタ処理に分岐
	switch ( pDmonConf->nDmonDisp ){
	case MONDSP_ENTRY:	Dm_MonEntry();	break;	//登録モニタ
	case MONDSP_MON100:	Dm_Mon100();	break;	//連続モニタ
	case MONDSP_ERROR:	Dm_ErrInfo();	break;	//故障情報モニタ
	case MONDSP_SWBOX:	Dm_SwitchBox();	break;	//スイッチボックスモニタ
	}

	pDmonConf->nRcvWait = FALSE;

	return	0;
}




//+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
// 以降は、定周期モニタ実行ではなく、都度実行される。
// 各モニタ別で独立した動作になっている
//+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+


// **************************************************************************
// 機能		:	登録モニタ：変更画面
// **************************************************************************

// ==========================================================================
//
// 機能		:	変更画面：変更値反映
//
// 返り値	:	0 - 反映完了
//
// 機能説明	:	ワード／ビット変更時に表示を反映する
//
// ==========================================================================
static short Dm_MonChangeDisp(
		WORD	*pwData,		// ワードデータ
		BYTE    *pbBitData,		// ビットデータ
		short	nFlg )			// 設定先フラグ 0:表示, 1:WtoB, 2:BtoW, 3:un_Force
{
	ASSERT(pwData != NULL);
	ASSERT(pbBitData != NULL);

	short	i;
	short	nBit;
	WORD	wData;
	BYTE	bBitDisp[32];

	if ( nFlg == 0 ){
		/* 元のデータを画面表示 */
		wData = *pwData;
		for( i=0 ; i<16 ; i++ ){
			 bBitDisp[i*2] = pbBitData[15-i];
		}
		VLA_EvntWrite(SMEM_OM_SYS, AD_DMCHGDAT, 1, (short *)&wData );
		VLA_EvntWrite(SMEM_OM_SYS, AD_DMCHGBITDAT, 16, (short *)bBitDisp );
	} else if ( nFlg == 1 ){
		/* WORDデータをBIN表示情報へ変換 */
		wData = *pwData;
		for( i=0 ; i<16 ; i++ ){
			if ( pbBitData[i*2] == 'S' || pbBitData[i*2] == 'R' ){ continue; }
			nBit = ( 0x0001 << i ) & wData;
			if ( nBit == 0 ){ pbBitData[i*2] = '0'; }
			else			{ pbBitData[i*2] = '1'; }
		}
		VLA_EvntWrite(SMEM_OM_SYS, AD_DMCHGBITDAT, 16, (short *)pbBitData );
	} else if ( nFlg == 2 ){
		/* BINデータをWORD表示情報へ変換 */
		wData = 0;
		for( i=0 ; i<16 ; i++ ){
			if ( pbBitData[i*2] == 'S' || pbBitData[i*2] == '1' ){
				wData |= ( 0x0001 << i );
			}
		}
		VLA_EvntWrite(SMEM_OM_SYS, AD_DMCHGDAT, 1, (short *)&wData );
	} else {
		/* BINデータを[S],[R]無しの表示情報へ変換 */
		for( i=0 ; i<16 ; i++ ){
			if ( pbBitData[i*2] == 'S' ) pbBitData[i*2] = '1';
			if ( pbBitData[i*2] == 'R' ) pbBitData[i*2] = '0';
		}
		VLA_EvntWrite(SMEM_OM_SYS, AD_DMCHGBITDAT, 16, (short *)pbBitData );
	}
	return( 0 );
}

// ==========================================================================
/**
* Dm_MonChgCheck(登録モニタの変更ボタンチェック処理) \n
*   登録モニタで［変更］ボタン押下時に値変更可能かチェックする\n
*   NSV5:ﾓﾆﾀｵﾝﾘｰﾓｰﾄﾞの場合は値変更禁止とする\n
*
* @param	void		*pvPnlHndl		I:部品ハンドル
* @param	short		nEntryNo		I:データ番号
*
* @return	short	0 - 変更画面へ遷移可能\n
*					1 - 変更画面へ遷移禁止\n
*
* @see		DMONFUNCOnEvent
*/
// ==========================================================================
short Dm_MonChgCheck(
		void *pvPnlHndl,		// ユーザー部品インターフェース構造体
		short nEntryNo )		// モニタデータ番号
{
	if ( NULL == pDmonConf ){
		return	1;
	}

	PUF_DMON_INFO 	pDmInf = &pDmonConf->uf_DmEntry[nEntryNo];
	TCHAR			szMes[128];
	TCHAR			szTit[64];

	// このホスト行がホスト未設定の場合は処理しない
	if ( pDmInf->nFlg == 0 ){
		return	0;
	}

	// このホスト行がデバイス種別未設定なら処理しない
	if ( pDmInf->nDevType == LDEV_NON ){
		return	0;
	}

	/* NSV5:モニタモードが「ﾓﾆﾀｵﾝﾘｰ」の場合はリターン */
	if( pDmonConf->nMonitorOnly ){
		LoadString( 0, IDS_DMON_MONONLY, szMes, sizeof(szMes) );
		LoadString( 0, IDS_APPNAME, szTit, sizeof(szTit) );
		MessageBox( NULL, szMes, szTit, MB_OK|MB_ICONINFORMATION );
		return( 0 );
	}
	/* モードが「RUN」の場合はリターン */
	/* [V850] NEX対応(NEXの場合はRUNモードでも変更画面切り換え可 */
	else if( (pDmInf->nPlcMode == PLCMODE_RUN)&&(pDmInf->nPlcType != OMPLC_NJ1) ){
		LoadString( 0, IDS_DMON_WRT_RUN, szMes, sizeof(szMes) );
		LoadString( 0, IDS_APPNAME, szTit, sizeof(szTit));
		MessageBox( NULL, szMes, szTit, MB_OK|MB_ICONINFORMATION );
		return( 0 );
	}
	/* 書き込み禁止のデバイスならリターン */
	else if( (pDmInf->nDevType==LDEV_AR ) ){
		// [NSV8] CJ2はARも書込可能とする。実際に書けるかはPLC任せ
		// [NSV850] NEX対応(CJ2と同様)
		if ( (OMPLC_CJ2 == pDmInf->nPlcType)||(OMPLC_NJ1 == pDmInf->nPlcType) ){
			return	1;
		}
		LoadString( 0, IDS_DMON_NO_WRT, szMes, sizeof(szMes) );
		LoadString( 0, IDS_APPNAME, szTit, sizeof(szTit) );
		MessageBox( NULL, szMes, szTit, MB_OK|MB_ICONINFORMATION );
		return( 0 );
	}

	return( 1 );
}

// ==========================================================================
//
// 機能		:	変更画面（初期処理）
//
// 返り値	:	0 - 変更不可
//              1 - 変更可能
//
// 機能説明	:	ワード／ビット変更、強制セット／リセットの実行
//
// ==========================================================================
short Dm_MonChangeInit(
		void *pvPnlHndl,		// ユーザー部品インターフェース構造体
		short nEntryNo )		// モニタデータ番号
{
	ASSERT(nEntryNo >= 0);

	short			i;
	short			cWork[10];
	WORD			wData;
	PUF_DMON_INFO 	pDmInf;

	if ( NULL == pDmonConf ){
		return	0;
	}
// **************************************************************************
// NJｼﾘｰｽﾞ対応 START[2011.04.22 adachi]
//	
//	NEX接続時は強制ｾｯﾄ/ﾘｾｯﾄ/解除ﾎﾞﾀﾝを制御不可とする対応にて、
//	変更画面(Window00010)を表示する前にﾎｽﾄ情報を取得する必要がある。
//	これをﾓｰﾄﾞ画面(Window00012)表示前処理である Dm_ModeChangeInit() 内の
//	Dm_selectDmonInfo()を流用して対応する。
// **************************************************************************
	
	// 操作中ホスト情報ポインタを設定(uf_wk)
	if ( false == Dm_selectDmonInfo( nEntryNo ) ){
		return	0;
	}
// NJｼﾘｰｽﾞ対応 END[2011.04.22 adachi]

	pDmInf = &pDmonConf->uf_DmEntry[nEntryNo];

	// このホスト行がホスト未設定の場合は処理しない
	if ( pDmInf->nFlg == 0 ){
		return	0;
	}

	// デバイス種別未設定
	if ( pDmInf->nDevType == LDEV_NON ){
		return	0;
	}

	/* 書き込み禁止のデバイスならリターン */
	if ( pDmInf->nDevType == LDEV_AR  ){
		 if ( (OMPLC_CJ2 != pDmInf->nPlcType)&&(OMPLC_NJ1 != pDmInf->nPlcType) ){
			/* メッセージはONイベントのチェック時に表示する */
			/* [V850] NEX対応(CJ2と同様) */
			return	0;
		}
	}

	/* モードが「RUN」の場合はリターン */
	/* [V850] NEX対応(NEXの場合はRUNモードでも動作 */
	if ( (pDmInf->nPlcMode == PLCMODE_RUN)&&(OMPLC_NJ1 != pDmInf->nPlcType) ){
		/* メッセージはONイベントのチェック時に表示する */
		return	0;
	}

	/* 画面の選択データ番号保持	*/
	pDmonConf->nEntryNo = nEntryNo;

	/* ホスト名称 */
	VLA_EvntRead (SMEM_OM_SYS, AD_DMENTHOST+(OFF_DMENT*nEntryNo), 8, (short *)cWork );
	VLA_EvntWrite(SMEM_OM_SYS, AD_DMCHGHOST, 8, (short *)cWork );
	/* モード */
	VLA_EvntRead (SMEM_OM_SYS, AD_DMENTMODE+(OFF_DMENT*nEntryNo), 4, (short *)cWork );
	VLA_EvntWrite(SMEM_OM_SYS, AD_DMCHGMODE, 4, (short *)cWork );
	/* 種別 */
	VLA_EvntRead (SMEM_OM_SYS, AD_DMENTTYPE+(OFF_DMENT*nEntryNo), 2, (short *)cWork );
	VLA_EvntWrite(SMEM_OM_SYS, AD_DMCHGTYPE, 2, (short *)cWork );
	/* アドレス */
	VLA_EvntRead (SMEM_OM_SYS, AD_DMENTADR+(OFF_DMENT*nEntryNo), 1, (short *)&wData );
	VLA_EvntWrite(SMEM_OM_SYS, AD_DMCHGADR, 1, (short *)&wData );
	/* 変更フラグ許可（ワード／ビット）*/
	cWork[0] = 1;
	cWork[1] = 0;
	VLA_EvntWrite(SMEM_OM_SYS, AD_DMCHGWFLG,  2, (short *)cWork );
	/* 変更モード（ワード／ビット／強制セット／リセット／解除）*/
	cWork[0] = 0;
	VLA_EvntWrite(SMEM_OM_SYS, AD_DMCHGMFLG, 1, (short *)cWork );
	/* 変更対象データ（ワード表示用）*/
	VLA_EvntRead (SMEM_OM_SYS, AD_DMENTDATA+(OFF_DMENTDAT*nEntryNo), 1, (short *)&wData );
	VLA_EvntWrite(SMEM_OM_SYS, AD_DMCHGDAT,   1, (short *)&wData );
	pDmonConf->wChgData = wData;

	/* 変更対象データ（ビット表示用）*/
	for( i=0 ; i<16 ; i++ ){
		pDmonConf->bBitData[i*2] = pDmInf->bBitData[15-i];
	}
	VLA_EvntWrite(SMEM_OM_SYS, AD_DMCHGBITDAT, 16, (short *)pDmonConf->bBitData );

	// 戻り先画面番号をセットする･･･登録モニタ
	wData = IPW_DEVICEMON;
	VLA_EvntWrite(SMEM_OM_SYS, AD_DMNCHGRET, 1, (short *)&wData );

	/* 変更画面の初期状態はワード変更 2000.09.29 */
	pDmonConf->nChgMode = DMCHG_WORD;

	return( 1 );
}

// ==========================================================================
//
// 機能		:	CJ2において強制ｾｯﾄ/ﾘｾｯﾄ/解除可能なﾃﾞﾊﾞｲｽか判別する
//
// 返り値	:	true	- 操作可
//              false	- 操作不可
//
//	todo 1. 2008.10.22	[NSV810]CJ2機種判別対応
//
// ==========================================================================
static	bool	IsForceAvailable(PUF_DMON_INFO	pDmInf)
{

	static	short	narrayCJ2Available[CJ2_PLC_MODEL_MAX][SEARCH_PLCMODEL_MAX] =
	{
		{LDEV_EM11,	LDEV_EM12,	LDEV_EM13,	LDEV_EM14,	LDEV_EM15,	LDEV_EM16,	LDEV_EM17,	LDEV_EM18},	/*CPU68*/
		{LDEV_EM7,	LDEV_EM8,	LDEV_EM9,	LDEV_EMA,	LDEV_EMB,	LDEV_EMC,	LDEV_EMD,	LDEV_EME},	/*CPU67*/
		{LDEV_EM6,	LDEV_EM7,	LDEV_EM8,	LDEV_EM9,	LDEV_NON,	LDEV_NON,	LDEV_NON,	LDEV_NON},	/*CPU66*/
		{LDEV_EM3,	LDEV_NON,	LDEV_NON,	LDEV_NON,	LDEV_NON,	LDEV_NON,	LDEV_NON,	LDEV_NON},	/*CPU65*/
		{LDEV_EM3,	LDEV_NON,	LDEV_NON,	LDEV_NON,	LDEV_NON,	LDEV_NON,	LDEV_NON,	LDEV_NON},	/*CPU64*/
	};

	if (
		(LDEV_NON == pDmInf->nDevType) ||	/*未定(ありえないがﾁｪｯｸしておく)*/
		(LDEV_AR == pDmInf->nDevType) ||	/*AR*/
		(LDEV_DM == pDmInf->nDevType) ||	/*DM*/
		(LDEV_EM == pDmInf->nDevType)		/*DM*/
	) {
		return(false);
	}
	else {
		if (
			(LDEV_EM0 <= pDmInf->nDevType) &&	/*EM0～EM18*/
			(LDEV_EM18 >= pDmInf->nDevType)
		) {
			short	n = 0;
			for (n = 0; n < SEARCH_PLCMODEL_MAX; n++) {
				if (pDmInf->nDevType == narrayCJ2Available[pDmInf->nPlcModel][n])	{
					return(true);
				}
				if (LDEV_NON == narrayCJ2Available[pDmInf->nPlcModel][n])	{
					break;
				}
			}
			return(false);
		}
	}
	return(true);
}

// ==========================================================================
//
// 機能		:	変更画面（各モードボタン　：ﾜｰﾄﾞ、ﾋﾞｯﾄ、強制ｾｯﾄ/ﾘｾｯﾄ/解除）
//
// 返り値	:	0 - 変更不可
//              1 - 変更可能
//
//	todo 1. 2008.10.22	[NSV810]CJ2機種判別対応
//
// ==========================================================================
short Dm_MonChangeMode(
		void	*pvPnlHndl,		// ユーザー部品インターフェース構造体
		short	nMode )			// 変更モード
{
	PUF_DMON_INFO 	pDmInf;
	short			i;
	short			nChgMode[2];
	short			nPlc;

	if ( NULL == pDmonConf ){
		return	0;
	}

	/* モニタ対象情報設定 */
	if( pDmonConf->nDmonDisp == MONDSP_ENTRY ){
		pDmInf = &pDmonConf->uf_DmEntry[pDmonConf->nEntryNo];
	}else if( pDmonConf->nDmonDisp == MONDSP_SWBOX ){
		pDmInf = &pDmonConf->uf_DmSwitchBox;
	}else{
		return	0;
	}

	/* ＰＬＣタイプを取得 */
	nPlc = pDmInf->nPlcType;

	/* データを元の情報に戻す */
	if ( pDmonConf->nChgMode != nMode ){
		Dm_MonChangeDisp( &pDmonConf->wChgData, pDmInf->bBitData, 0 );
		for( i=0 ; i<16 ; i++ ){
			 pDmonConf->bBitData[i*2] = pDmInf->bBitData[15-i];
		}
	}

	if ( nMode == 0 ){			/* ワード単位の変更可能 */
		nChgMode[0]=1;
		nChgMode[1]=0;
		VLA_EvntWrite(SMEM_OM_SYS, AD_DMCHGWFLG, 2, (short *)nChgMode );
	}
	else if ( nMode == 1 ){		/* ビット単位の変更可能 */
		nChgMode[0]=0;
		nChgMode[1]=1;
		VLA_EvntWrite(SMEM_OM_SYS, AD_DMCHGWFLG, 2, (short *)nChgMode );
	}
	else{						/* 限定されたデバイスのみ設定可能 */
		bool		forceAvailable = true;
		if ( nPlc == OMPLC_CS1 ){
			/* CS1ｼﾘｰｽﾞの場合はCIO,TIM/CNT,WR,HRのみ強制コマンド発行可能 */
			if ( pDmInf->nDevType != LDEV_CH
			 &&  pDmInf->nDevType != LDEV_TIM
			 &&  pDmInf->nDevType != LDEV_CNT
			 &&  pDmInf->nDevType != LDEV_WR
			 &&  pDmInf->nDevType != LDEV_HR  ){
				forceAvailable = false;
			}
		}else{
			// CJ2では全デバイスについて無条件に強制コマンドを発行する
			if ( nPlc == OMPLC_CJ2 ){
				/*todo 1. [NSV810]CJ2機種判別対応*/
				forceAvailable = IsForceAvailable(pDmInf);
			// [V850] NEX対応(CJ2と同様)
			}else if ( nPlc == OMPLC_NJ1 ){
				// ARデバイスの強制操作は不可
				if ( pDmInf->nDevType == LDEV_AR ){
					forceAvailable = false;
				}
			}else{
				// SYSMAC-Cでは、DM/EM/EM#は強制コマンド発行不可
				if ( pDmInf->nDevType == LDEV_DM || pDmInf->nDevType >= LDEV_EM ){
					forceAvailable = false;
				}
			}
		}

		if ( false == forceAvailable ){
			TCHAR		szMes[128];
			TCHAR		szTit[64];
			LoadString( 0, IDS_DMON_NO_2301, szMes, sizeof(szMes) );
			LoadString( 0, IDS_APPNAME, szTit, sizeof(szTit) );
			MessageBox( NULL, szMes, szTit, MB_OK|MB_ICONINFORMATION );
			return( 0 );
		}

		nChgMode[0]=0;
		nChgMode[1]=1;
		if ( pDmInf->nDevType == LDEV_TIM || pDmInf->nDevType == LDEV_CNT ){
			nChgMode[1]=0;
		}
		VLA_EvntWrite(SMEM_OM_SYS, AD_DMCHGWFLG, 2, (short *)nChgMode );
	}
	/* モード保存はモード決定後 2000.10.14 */
	pDmonConf->nChgMode = nMode;
	return( 1 );
}

// ==========================================================================
//
// 機能		:	変更画面（ビット変更ボタン）
//
// 返り値	:	0 - 変更不可
//              1 - 変更可能
//
// ==========================================================================
short Dm_MonChangeBit(
		short		nBitNo )		// ビット位置
{
	if ( NULL == pDmonConf ){
		return	0;
	}

	/* ビットが範囲外なら戻る */
	if ( nBitNo < 0 || nBitNo > 15 ) return( 0 );

	/* ワード変更モードなら戻る */
	if ( pDmonConf->nChgMode == DMCHG_WORD )  return( 0 );

	/* 通常のビット変更モード */
	if ( pDmonConf->nChgMode == DMCHG_BIT ){
		if( pDmonConf->bBitData[nBitNo*2] == '0' ){
			pDmonConf->bBitData[nBitNo*2] = '1';
		}else{
			pDmonConf->bBitData[nBitNo*2] = '0';
		}
	}
	/* 強制セットモード */
	else if ( pDmonConf->nChgMode == DMCHG_SET ){
		pDmonConf->bBitData[nBitNo*2] = 'S';
	}
	/* 強制リセットモード */
	else if ( pDmonConf->nChgMode == DMCHG_RESET ){
		pDmonConf->bBitData[nBitNo*2] = 'R';
	}
	/* ビット用ボタンの銘板書き出し */
	VLA_EvntWrite(SMEM_OM_SYS, AD_DMCHGBITDAT, 16, (short *)pDmonConf->bBitData );
	return( 1 );
}

// ==========================================================================
//
// 機能		:	変更画面（書き込みボタン）
//
// 返り値	:	0 - 変更失敗
//              1 - 変更完了
//
// ==========================================================================
short Dm_MonChangeWrite(
		void		*pData )		// モニタデータ情報
{
	PUF_DMON_INFO 	pDmInf;
	BYTE			cFinsCmd[512];
	BYTE			cRcvData[1024];
	WORD			wData;					/* 書込データ */
	BYTE			bTUCU     = 0x00;		/* TU/CU用強制フラグ   */
	BYTE			bTUCU_pre = 0x00;		/* TU/CU用強制フラグ   */
	short			nSize;					/* コマンドサイズ      */
	short			i;
	short			nret;
	short			refresh_mode;

	if ( NULL == pDmonConf ){
		return	0;
	}

	/* モニタ対象情報設定 */
	if( pDmonConf->nDmonDisp == MONDSP_ENTRY ){
		pDmInf = &pDmonConf->uf_DmEntry[pDmonConf->nEntryNo];
	}else if( pDmonConf->nDmonDisp == MONDSP_SWBOX ){
		pDmInf = &pDmonConf->uf_DmSwitchBox;
	}else{
		return	0;
	}

	// コマンド生成

	/* ================================================================================ */
	if ( (pDmonConf->nChgMode == DMCHG_WORD ) || ( pDmonConf->nChgMode == DMCHG_BIT) ){
		/// 強制ではない通常の書込(ワード変更 or ビット変更)

		if ( pDmonConf->nChgMode == DMCHG_WORD ){
			/// ワード変更モード
			VLA_EvntRead(SMEM_OM_SYS, AD_DMCHGDAT, 1, (short *)&wData );
		}else{
			/// ビット変更モード
			wData = 0;
			for( i=0 ; i<16 ; i++ ){
				BYTE bitSW = pDmonConf->bBitData[i*2];
				if ( (bitSW == '1') || (bitSW == 'S') ){
					wData |= ( 0x0001 << i );
				}
			}
		}

		if ( (pDmInf->nDevType >= LDEV_EM0) && isPLC_C_series( pDmInf->nPrtType ) ){
			/// SYSMAC-Cシリーズで、EMバンク指定の場合
			nSize = Fs_EmWrite( cFinsCmd, pDmInf->nPrtType, pDmInf->nDevType, pDmInf->wMonAdr, wData );
			TRACE1(("Dm_MonChangeWrite#EM#%d:%d:=%04X\n", pDmInf->nDevType, pDmInf->wMonAdr, wData ));
		}else{
			// SYSMAC-C相手でもNTLKユニットにてFINS→NTリンクの変換を行うので、FINSコマンドでOK
			BYTE	c0102Cmd[2] = { 0x01, 0x02 };
			WORD	wSize = 1;			/* 書込要素数 */
			unsigned long	ulAddr;		/* デバイスアドレス    */
			ulAddr = Fs_FinsAddr( pDmInf->nPrtType, pDmInf->nDevType, pDmInf->wMonAdr, 0 );
			memcpy( &cFinsCmd[0], c0102Cmd, 2 );
			memcpy( &cFinsCmd[2], &ulAddr, 4 );
			memcpy( &cFinsCmd[6], &wSize,  2 );
			memcpy( &cFinsCmd[8], &wData,  2 );
			nSize = 10;
			TRACE1(("Dm_MonChangeWrite#!E#%d:%d:=%04X\n", pDmInf->nDevType, pDmInf->wMonAdr, wData ));
		}
		refresh_mode = 1;

	/* ================================================================================ */
	}else{

		/// 強制SET/強制RESET/強制解除
		refresh_mode = ( pDmonConf->nChgMode == DMCHG_CANCEL ) ? 3 : 2;
		BYTE	bForce;

		if ( pDmonConf->nChgMode == DMCHG_SET ){
			bForce = bBitForceSet;
			bTUCU_pre = 'S';
		}else if ( pDmonConf->nChgMode == DMCHG_RESET ){
			bForce = bBitForceReset;
			bTUCU_pre = 'R';
		}else{
			bForce = bBitForceCancel;
			bTUCU_pre = 0x20;
		}
		if ( (pDmInf->nDevType == LDEV_TIM) || (pDmInf->nDevType == LDEV_CNT) ){
			/// TU/CUの場合
			nSize = Fs_TUCUSetReset( cFinsCmd, pDmInf->nPrtType, pDmInf->nDevType, pDmInf->wMonAdr, bForce );
			TRACE1(("Dm_MonChangeWrite#TUCU!#%d:%d:=force%c\n", pDmInf->nDevType, pDmInf->wMonAdr, wData ));
		}else{
			/// TU/CU以外の場合
			nSize = Fs_SetReset( (char *)cFinsCmd, pDmInf, pDmonConf->bBitData, bForce );
			TRACE1(("Dm_MonChangeWrite#!TUCU#%d:%d:=force%c\n", pDmInf->nDevType, pDmInf->wMonAdr, bForce ));
		}
	}

	if ( nSize <= 0 ){
		// 送信コマンドがなければ、何もせずに正常終了
		return	1;
	}

	nret = FinsSndRcv( pDmInf, cFinsCmd, nSize, cRcvData );

	/* リトライ処理 */
	while( nret == DMERR_RETRY ){
		Sleep( 200 );
		nret = FinsSndRcv( pDmInf, cFinsCmd, nSize, cRcvData );
	}

	if ( nret != 0 ){
		if ( nret >= DMERR_HOSTCLR_CHECK ){
			pDmInf->nFlg        = 0;
			pDmInf->nDevType    = LDEV_NON;
			pDmInf->nHostID     = 0;
			pDmInf->bFlgData[0] = 0x00;
			memset( pDmInf->bBitData, 0x00, 16 );
		}
		return	1;
	}

	/// 書込成功したので、WORDデータに反映
	if (refresh_mode == 1 ){
		// 通常書込
		Dm_MonChangeDisp( &wData, pDmonConf->bBitData, refresh_mode );
	}else{
		// 強制書込
		Dm_MonChangeDisp( &pDmonConf->wChgData, pDmonConf->bBitData, refresh_mode );
	}
	bTUCU = bTUCU_pre;

	/* [S],[R]の情報をモニタ情報毎に持つ 2000.09.22 */
	for ( i=0 ; i<16 ; i++ ){
		pDmInf->bBitData[15-i] = pDmonConf->bBitData[i*2];
	}

	/* TU/CUのフラグ情報をモニタ情報毎に持つ 2000.09.26 */
	if ( pDmInf->nDevType == LDEV_TIM || pDmInf->nDevType == LDEV_CNT ){
		/* 強制コマンドの場合のみフラグを更新する 2000.10.13 */
		if ( bTUCU == 'S' || bTUCU == 'R' ) pDmInf->bFlgData[0] = bTUCU;
		else if ( bTUCU == 0x20 ) 			pDmInf->bFlgData[0] = 0x00;
	} else {
		pDmInf->bFlgData[0] = 0x00;
	}

	return	1;
}




// **************************************************************************
// 機能		:	連続モニタ：アドレス変更（スクロール/JUMP画面)
// **************************************************************************
// ==========================================================================
//
// 機能		:	連続モニタスクロール（スクロール用[▲][▼]ボタン）
//
// 返り値	:	+1 - 下方向
//              -1 - 上方向
//
// ==========================================================================
short Dm_Mon100Scr(
		short		nMon,		// モニタデータ番号
		short		nDir )		// スクロール方向
{
	ASSERT(nMon >= 0);
	PUF_DMON_INFO 	pDmInf;
	WORD			wAddrwk;
	long			lDevAddrPos;
	short			i;
	WORD			wSize;
	WORD			wMaxAddr;
	WORD			wScrl;

	if ( NULL == pDmonConf ){
		return	0;
	}

	pDmInf = (PUF_DMON_INFO)&pDmonConf->uf_DmMon100[nMon];
	pDmonConf->nEntryNo = nMon;
	lDevAddrPos = AD_DMMONADRNO + OFF_DMADRNO * nMon;
	wMaxAddr = Dm_GetDevMax( pDmInf, pDmInf->nDevType );

	if( getResolution() == 'Q' ){
		wScrl = DMON_100_STEP_Q;
	} else if( getResolution() == 'X' ){
		wScrl = DMON_100_STEP_X;
	} else {
		wScrl = DMON_100_STEP_S;
	}

	if ( nDir == 1 ){	/* ↓(＋)方向ボタン */
		if ( (pDmInf->wMonAdr + pDmonConf->n100MonCnt) > wMaxAddr ){
			return	1;
		}
		pDmInf->wMonAdr +=  pDmonConf->n100MonCnt;
	}else{				/* ↑(－)方向ボタン */
		if ( pDmInf->wMonAdr == 0 ) return( -1 );
		// V110-20 スクロールチェックを100固定から機種毎に変更するよう修正 2001.04.26
		if ( pDmInf->wMonAdr >= pDmonConf->n100MonCnt ){
			pDmInf->wMonAdr -=  pDmonConf->n100MonCnt;
		} else {
			pDmInf->wMonAdr = 0;
		}
	}

	// 特定PLC機種の不連続アドレスに対する処理: 開始アドレス、上限アドレスが変化しうる
	Dm_round_unlinearAddr( pDmInf->nPlcType, pDmInf->nDevType, pDmInf->wMonAdr, wMaxAddr, (nDir == 1) );

	/* 文字色を変更、アドレス番号更新 */
	wAddrwk = pDmInf->wMonAdr;
	nDoChgCol[nMon] = 1;
	Dm_ChgAdrCol( pDmInf, nMon );
	for( i=0 ; i<(pDmonConf->n100MonCnt / wScrl) ; i++ ){
		VLA_EvntWrite(SMEM_OM_SYS,lDevAddrPos+i, 1,(short *)&wAddrwk );
		wAddrwk += wScrl;
	}

	return	(nDir == 1) ? 1 : -1;
}

// ==========================================================================
//
// 機能		:	JUMP画面（起動時処理）
//				ＪＵＭＰポップアップウィンドウを開く時に、部品表示用に$TRに値をセット
//
// 返り値	:	モニタ中 ： 1
//				その他   ： 0
//
// ==========================================================================
short Dm_Mon100JumpS(
	short		nMon )		// モニタデータ番号
{
	ASSERT(nMon >= 0);

	PUF_DMON_INFO 	pDmInf;
	WORD			wDevAddr;
	WORD			wMaxAddr;

	if ( NULL == pDmonConf ){
		return	0;
	}

	pDmInf = (PUF_DMON_INFO)&pDmonConf->uf_DmMon100[nMon];
	if ( LDEV_NON == pDmInf->nDevType ){
		return	0;
	}

	/* 設定情報取得 */
	pDmonConf->nEntryNo = nMon;
	pDmonConf->uf_wk    = pDmInf;
	wDevAddr = pDmInf->wMonAdr;
	wMaxAddr = Dm_GetDevMax( pDmInf, pDmInf->nDevType );

	/* 最初のデバイス名とアドレスを送付 */
	VLA_EvntWrite(SMEM_OM_SYS,AD_DMDEVADDR, 1,(short *)&wDevAddr );
	VLA_EvntWrite(SMEM_OM_SYS,AD_DMMONJPMAX,1,(short *)&wMaxAddr );
	return	1;
}

// ==========================================================================
//
// 機能		:	JUMP画面（設定ボタン）
//
// 返り値	:	０固定
//
// ==========================================================================
short Dm_Mon100JumpE(
	short		nMon )		// モニタデータ番号
{
	if ( NULL == pDmonConf ){
		return	0;
	}
	/* アドレス表示位置取得 */
	pDmonConf->nDevType = pDmonConf->uf_wk->nDevType;
	Dm_SelectDev(nMon);
	return	0;
}




// **************************************************************************
// 機能		:	故障情報モニタ：故障解除
// **************************************************************************
// ==========================================================================
//
// 機能		:	故障解除コマンド発行
//
// 返り値	:	FinsSndRcv()の戻り値
//
// 機能説明	:	PLCに故障解除コマンドを発行する
//				（どの故障を解除するかは指定なしで自動的に優先度の高いものが解除）
//
// ==========================================================================
int		Dm_ErrCancel(
		void	*pvPnlHndl )		// ユーザー部品インターフェース構造体
{
	PUF_DMON_INFO 	pDmInf;
	BYTE			cFinsCmd[32];
	BYTE			cRcvData[1024];
	short			nSize;
	short			nret;			/* 戻り値              */

	if ( NULL == pDmonConf ){
		return	0;
	}
	pDmInf = (PUF_DMON_INFO)&pDmonConf->uf_DmErrInf;

	// ホスト未設定の場合は処理しない
	if( pDmInf->nFlg == 0 ){
		return	0;
	}

	/* 故障情報読み出し */
	nSize = Fs_ErrCancel( (char*)cFinsCmd, pDmInf->nPrtType );
	nret = FinsSndRcv( pDmInf, cFinsCmd, nSize, cRcvData );
	if( nret < 0 ){
		return	0;
	}

	return	nret;
}
