// ============================================================================
// @(h) DataInit.cpp 		ver 02.00 ( 2001.07.18 馬場 敏貴 )
// @(h) DataInit.cpp 		ver 01.10 ( 2001.04.05 清水　剛 )
// @(h) DataInit.cpp	 	ver 01.01 ( 2001.02.20 S.Nakata )
// @(h) DataInit.cpp 		ver 01.01 ( 2000.10.02 清水　剛 )
// @(h) DataInit.cpp 		ver 01.00 ( 1999.11.18 上原　智良 )

// @(s)
// データ初期化画面用関数群
// 本ファイルはデータ初期化画面用の
// ラン用関数を集めたものである。
//
// ============================================================================

// 2000.10.02	アラームログ、データログは各機能毎のクリア機能を呼び出すよう変更
// 2001.02.20	S.Nakata  英語版対応(暫定)
// 2001.04.05	T.Shimizu get_HWInfo関数にて機種情報を取得し、メモリサイズ表示と
//						　画面初期化処理を機種毎に行うよう変更（FROM有無関連）
// 2001.07.18	T.Baba フォーマット中のメッセージおよび背景色変更
// 2002.01.06	T.Shimizu Ver4:全ての機種でFROMが無いものとして処理するよう変更
// ============================================================================

#include "runv3commoninclude.h"
//#include "nsbs.h"
//#include <windows.h>
//#include <tchar.h>
//#include <string.h>
//#include <stdlib.h>
//#include "Run.h"
//#include "IPSSRun.h"
//#include "winemu.h"
#include "ProtUserFuncRun.h"
#include "resource.h"
#include "apthwchk.h"
#include "apt2api.h"	/* 解像度取得     		2001.03.12 */
#include "nshwinfo.h"	/* ハードウェア情報取得	2001.04.05 */
#include "sys/stat.h"
#include "CFfuncs.h"

// ==========================================================================
//	関数宣言
// ==========================================================================

// ==========================================================================
//	変数宣言
// ==========================================================================
BYTE	bSysMenu[80] = { 2, 3, 4, 5, 6, 7, 8, 9,			/* 基本画面     */
						 11, 12, 13, 14, 15, 16, 17, 18,	/* 特殊画面     */
						 21, 22,							/* ﾊｰﾄﾞｳｪｱﾁｪｯｸ  */
						 26, 27,							/* 転送         */
						 31, 32, 33, 34,					/* ﾃﾞﾊﾞｲｽﾓﾆﾀ    */
						 37,								/* ﾌﾟﾛｺﾝ        */
						 50,								/* ｽｸﾘｰﾝｾ-ﾊﾞ    */
						 51, 52, 53, 54,					/* IPｱﾄﾞﾚｽﾃｰﾌﾞﾙ */
						 66, 67, 68, 69,					/* ﾃﾞﾊﾞｲｽﾓﾆﾀP   */
						 99									/* <終了フラグ> */
						};

u_int16		unMem = 0;
extern HINSTANCE   hInstDll;
//====================================================
// [NSV3 Porting] <added for write protection of SD card>
//====================================================
#ifdef _LINUX
extern "C" int isSdProtected( void );
#endif
// ==========================================================================
/**
* GetTypeFromHWInfo (NS本体機種チェック) \n
*   Ver4:NS8追加\n
* 
* @param	なし
*
* @return	不明 = 0\n
* 			NS7  = HW_TYPE_NS7
* 			NS8  = HW_TYPE_NS8
* 			NS10 = HW_TYPE_NS10
* 			NS12 = HW_TYPE_NS12
*
* @see		InitPrjData
* @todo 1. 2008/08/08 [NSV810] NS15対応
*/
// ==========================================================================
#define HW_INFO_NS5		"NS5 "
#define HW_INFO_NS7		"NS7 "
#define HW_INFO_NS8		"NS8 "
#define HW_INFO_NS10	"NS10"
#define HW_INFO_NS12	"NS12"
#define HW_INFO_NS15	"NS15"
#define HW_TYPE_NS5		5
#define HW_TYPE_NS7		7
#define HW_TYPE_NS8		8
#define HW_TYPE_NS10	10
#define HW_TYPE_NS12	12
#define HW_TYPE_NS15	15
#define SZ_HW_INFO_NS	4
#define FORMAT_BACK_COLOR	14		/* 2001.07.18 add */

int		GetTypeFromHWInfo()
{
	char		cHwInfo[HWINFOLENGTH+1];
	char		cChkBuff[8];
	int			nret;
	error_code	ec;

	memset( cChkBuff, 0x00, 8 );
//	ec = getHWInfo( cHwInfo );	//[NSV3 Porting]
	memcpy( cChkBuff, cHwInfo, SZ_HW_INFO_NS );

	if ( strcmp( cChkBuff, HW_INFO_NS5 ) == 0 ){
		nret = HW_TYPE_NS5;
	} else if ( strcmp( cChkBuff, HW_INFO_NS7 ) == 0 ){
		nret = HW_TYPE_NS7;
	} else if ( strcmp( cChkBuff, HW_INFO_NS8 ) == 0 ){
		nret = HW_TYPE_NS8;
	} else if ( strcmp( cChkBuff, HW_INFO_NS10 ) == 0 ){
		nret = HW_TYPE_NS10;
	} else if ( strcmp( cChkBuff, HW_INFO_NS12 ) == 0 ){
		nret = HW_TYPE_NS12;
	} else if ( strcmp( cChkBuff, HW_INFO_NS15 ) == 0 ){
		/// todo 1. [NSV810] NS15機種追加
		nret = HW_TYPE_NS15;
	} else {
		nret = 0;
	}

    TRACE1(("GetTypeFromHWInfo  Info=[%s], Type=[%d]\n", cChkBuff, nret));
	return( nret );	
}


// ==========================================================================
/**
* SetAddMemSize (増設メモリサイズの取得と初期化ボタンの有効化) \n
*   Ver4:NS-V1は増設メモリを持たないため増設メモリサイズ取得を削除\n
* 
* @param	なし
*
* @return	short	0のみ\n
*
* @see		SYSTMENUInit, ChgSystemLanguage
*/
// ==========================================================================
int		SetAddMemSize()
{
	short		nFlg;

	// 各ボタンを押下可能状態にする */
	nFlg = 1;
	VLA_EvntWrite (SMEM_OM_SYS,AD_DSPFLG, 1,&nFlg);
	//========================================================================================
	//  [NSV3 Porting] :memory card format feature
	//========================================================================================
#ifdef _LINUX
	VLA_EvntWrite (SMEM_OM_SYS,AD_ADDMEM, 1,&nFlg);	//NSv3 porting : for memory card format
#endif
	VLA_EvntWrite (SMEM_OM_SYS,AD_ALMFLG, 1,&nFlg);
	VLA_EvntWrite (SMEM_OM_SYS,AD_TRDFLG, 1,&nFlg);
	VLA_EvntWrite (SMEM_OM_SYS,AD_OPEFLG, 1,&nFlg);
	VLA_EvntWrite (SMEM_OM_SYS,AD_MCRFLG, 1,&nFlg);
	return( 0 );
}

// ==========================================================================
/**
* InitPrjData (画面データの初期化処理) \n
*   画面データ領域のフォーマットを実行する
*   Ver4:NS-V1はCFのみのためフォーマット時間の算出は行なわない\n
*   Ver5:QVGA画面のフォーマット中メッセージ表示追加
* 
* @param	void		*pvPnlHndl		I:部品ハンドル
* @param	short		nDrv			I:ドライブ番号（未使用）
*
* @return	short	0のみ\n
*
* @see		SYSTMENUOffEvent
* @todo 1.	2007.05.08 [NSV700] きれいなフォント対応 背景色を渡す。\n
* @todo 2.	2008.09.30 [NSV810] XGA対応：文字位置座標指定箇所にXGA用追加
*/
// ==========================================================================
int		InitPrjData(
		void			*pvPnlHndl,		// ユーザ部品インターフェース構造体
		short			nDrv )
{
	ASSERT(pvPnlHndl != NULL);

	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	char		cbuff[256];
	TCHAR		szMes[256];
	TCHAR		szTit[64];
	int			nLen;
	int			nRet=0;
	int			nHwType;		// 機種情報 2001.04.05

	AGSWINDOW_SYS	*agsGS;
	RECT			rCap;
	IPSS_CAPTION	Cap;
	rect			r,rClip;
	short			nFont=0;
	unsigned short	nTime;
	char			cResolution;	/* 2001.03.12 */
	short			nFlg;

    TRACE2(("InitPrjData Start!!\n"));

	// 機種不明ならリターン 2001.04.05 T.Shimizu
	nHwType = GetTypeFromHWInfo();
	if ( nHwType == 0 ){
//		return( 0 );			//[NSV3 Porting]: TI EVM is not NS device
	}

	// まずは実行確認する
	nLen = LoadString( 0, IDS_INIPROJ_CONF, szMes, sizeof(szMes) );
	nLen = LoadString( 0, IDS_MSB_WARNING, szTit, sizeof(szTit) );
	if (IDYES == MessageBox( pPnlData->getwnd(), szMes, szTit, MB_YESNO | MB_ICONQUESTION) ) {
		/* メッセージボックス終了待ち */
		Sleep( 100 );

		/* 他のボタンの押下禁止処理 */
		nFlg = 0;
		VLA_EvntWrite (SMEM_OM_SYS,AD_DSPFLG, 1,&nFlg);
		VLA_EvntWrite (SMEM_OM_SYS,AD_ADDMEM, 1,&nFlg);
		VLA_EvntWrite (SMEM_OM_SYS,AD_ALMFLG, 1,&nFlg);
		VLA_EvntWrite (SMEM_OM_SYS,AD_TRDFLG, 1,&nFlg);
		VLA_EvntWrite (SMEM_OM_SYS,AD_OPEFLG, 1,&nFlg);
		VLA_EvntWrite (SMEM_OM_SYS,AD_MCRFLG, 1,&nFlg);

		/* 初期化中メッセージ表示 */
		memset( szMes, 0, sizeof(szMes) );
		nLen = LoadString( 0, IDS_INIPROJ_RUN, szMes, sizeof(szMes));
		VLA_EvntWrite (SMEM_OM_SYS,AD_INIMES2, 32, (short *)szMes);
		nFlg = 1;
		VLA_EvntWrite (SMEM_OM_SYS,AD_INIMESFLG, 1,&nFlg);

		/* フォーマット中文字列表示処理 *************************************/
		/* フォーマット文字列表示用にGenifaハンドルを取得しておく */
		IPSSGenifaGetAgs((void *)pvPnlHndl, &agsGS);

		/*　文字列表示設定 */
		Cap.nCaptionAttrH=CAPTION_ATTR_LEFT;
		Cap.nCaptionOfstH=0;
		Cap.nCaptionAttrV=CAPTION_ATTR_CENTER;
		Cap.nCaptionOfstV=0;
		Cap.font.wFontStyle=FONT_STYLE_BOLD;
		Cap.font.nFontPoint=(short)16;
		_stprintf((TCHAR*)Cap.font.szFontName,"Standard");

		/* メッセージを画面内に直接表示 */
		Cap.font.bFontColor=(BYTE)0;
		cResolution = getResolution();

/* XXX */
		/* NSV5:QVGAサイズのメッセージ表示領域設定 */
		if ( cResolution == 'Q' ){			/* QVGA */
			rCap.left=-1;
			rCap.right=321;
			rCap.top=27;
			rCap.bottom=53;
			///NSV6 ﾒｯｾｰｼﾞ表示位置を変更
			set_rect( &r, rCap.left, rCap.top, rCap.right, rCap.bottom );
			offset_rect( &r, 0, 180 );
		} else if ( cResolution == 'V' ){	/* VGA */
			rCap.left=360;
			rCap.right=620;
			rCap.top=158;
			rCap.bottom=210;
			///NSV6 ﾒｯｾｰｼﾞ表示位置を変更
			set_rect( &r, rCap.left, rCap.top, rCap.right, rCap.bottom );
			offset_rect( &r, 0, 202 );
		} else if ( cResolution == 'S' ){	/* SVGA */
			rCap.left=464;
			rCap.right=724;
			rCap.top=174;
			rCap.bottom=246;
			///NSV6 ﾒｯｾｰｼﾞ表示位置を変更
			set_rect( &r, rCap.left, rCap.top, rCap.right, rCap.bottom );
			offset_rect( &r, 0, 282 );
		} else {
			// todo 2. [NSV810] メッセージ表示位置XGA用に変更
			rCap.left=263;
			rCap.right=523;
			rCap.top=600;
			rCap.bottom=672;
			///NSV810 ﾒｯｾｰｼﾞ表示位置を変更
			set_rect( &r, rCap.left, rCap.top, rCap.right, rCap.bottom );
			offset_rect( &r, 0, 0 );
		}
		TRACE2(("InitPrjData r(%d,%d,%d,%d)\n",
				r.Xmin, r.Ymin, r.Xmax, r.Ymax));
		get_clip_rect( agsGS, &rClip );
		clip_rect( agsGS, &r );
		draw_rect( agsGS, &r , FORMAT_BACK_COLOR, FORMAT_BACK_COLOR, FORMAT_BACK_COLOR, 1, agsREP );	//2001.07.18 T.Baba 追加
		// todo 1. Stndardを渡すので、背景色には-1を指定
		IPSSDrawCaptionEx( pvPnlHndl, pPnlData->getwnd(), agsGS,
						   &rCap, &Cap, szMes, &nFont, -1 );

		/* 初期化処理実行 */
		// FROMの無い機種は"-np"オプション付き 2001.04.05 T.Shimizu
		// Ver4以降は全てCF
		//========================================================================================
		//  [NSV3 Porting] :CXData operations
		//========================================================================================
#ifndef _LINUX
		nRet =system( "format /fr1fmt -r -v=\"\" -nv -np" );
#else
		nRet = system( "/bin/rm -rf /fr1/*" );			//[NSV3 Porting]: removing all CXDdata
#endif
			if ( nRet == 0 ){
				if ( unMem != 0 ){
				nRet = system( "format /fr2fmt -r -v=\"\" -nv -np" );
					if ( nRet != 0 ){
						nRet = -2;		/* NS_V11-123 仕様変更 2001.06.12 T.Shimizu */
					}
				}
			}else{
				nRet = -1;				/* NS_V11-123 仕様変更 2001.06.12 T.Shimizu */
			}

		/* 初期化中メッセージ非表示 */
		nFlg = 0;
		VLA_EvntWrite (SMEM_OM_SYS,AD_INIMESFLG, 1,&nFlg);

		/* フォーマット中文字列非表示処理 ***********************************/
		draw_rect( agsGS, &r, 7, 7, 7, 1, agsREP );
		clip_rect( agsGS, &rClip );

		/* 他のボタンの入力許可をする */
		nFlg = 1;
		VLA_EvntWrite (SMEM_OM_SYS,AD_DSPFLG, 1,&nFlg);
#ifdef _LINUX
		VLA_EvntWrite (SMEM_OM_SYS,AD_ADDMEM, 1,&nFlg);	//NSv3 Porting: to enable memory card format button
#endif
		VLA_EvntWrite (SMEM_OM_SYS,AD_ALMFLG, 1,&nFlg);
		VLA_EvntWrite (SMEM_OM_SYS,AD_TRDFLG, 1,&nFlg);
		VLA_EvntWrite (SMEM_OM_SYS,AD_OPEFLG, 1,&nFlg);
		VLA_EvntWrite (SMEM_OM_SYS,AD_MCRFLG, 1,&nFlg);
		if ( unMem != 0 ) VLA_EvntWrite (SMEM_OM_SYS, AD_ADDMEM, 1, &nFlg);

		// 終了メッセージを表示する
		if ( nRet == 0 ){
			nLen = LoadString( 0, IDS_MSB_CONFIRM, szTit, sizeof(szTit) );
			nLen = LoadString( 0, IDS_INIPROJ_END, szMes, sizeof(szMes) );
			MessageBox( pPnlData->getwnd(), szMes, szTit, MB_OK );
		} else {
			nLen = LoadString( 0, IDS_MSB_WARNING, szTit, sizeof(szTit) );
/* NS_V11-123 仕様変更(/fr1と/fr2のメッセージ変更) 2001.06.12 T.Shimizu↓ */
			if ( nRet == -1 ){
				nLen = LoadString( 0, IDS_INIPROJ_ERROR, szMes, sizeof(szMes) );
			} else {
				nLen = LoadString( 0, IDS_INIPROJ_ERRFR2, szMes, sizeof(szMes) );
			}
/* NS_V11-123 仕様変更(/fr1と/fr2のメッセージ変更) 2001.06.12 T.Shimizu↑ */
			MessageBox( pPnlData->getwnd(), szMes, szTit, MB_OK | MB_ICONERROR );
		}
	}

	return (0);
}

// ==========================================================================
//
// 機能		:	画面表示履歴初期化→増設メモリ消去に利用
//
// 返り値	:	常に０
//
// 機能説明	:	増設メモリのファイルをすべて削除する
//
// 備考		:	
//
// ==========================================================================
int		InitDisplayLog(
		void			*pvPnlHndl)		// ユーザ部品インターフェース構造体
{
	ASSERT(pvPnlHndl != NULL);

	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	TCHAR		szMes[128];
	TCHAR		szTit[64];
	int			nLen;
	short		nFlg;

	// まずは実行確認する
	nLen = LoadString( 0, IDS_INIDLOG_CONF, szMes, sizeof(szMes));
	nLen = LoadString( 0, IDS_MSB_WARNING, szTit, sizeof(szTit) );
	if (IDYES == MessageBox( pPnlData->getwnd(), szMes, szTit, MB_YESNO | MB_ICONQUESTION ) ) {
		// 初期化を実行する
		/* 他のボタンの押下禁止処理 */
		nFlg = 0;
		VLA_EvntWrite (SMEM_OM_SYS,AD_DSPFLG, 1,&nFlg);
		VLA_EvntWrite (SMEM_OM_SYS,AD_ADDMEM, 1,&nFlg);
		VLA_EvntWrite (SMEM_OM_SYS,AD_ALMFLG, 1,&nFlg);
		VLA_EvntWrite (SMEM_OM_SYS,AD_TRDFLG, 1,&nFlg);
		VLA_EvntWrite (SMEM_OM_SYS,AD_OPEFLG, 1,&nFlg);
		VLA_EvntWrite (SMEM_OM_SYS,AD_MCRFLG, 1,&nFlg);

		/* 初期化中メッセージ表示 */
		memset( szMes, 0, sizeof(szMes) );
		nLen = LoadString( 0, IDS_INIDLOG_RUN, szMes, sizeof(szMes) );
		VLA_EvntWrite (SMEM_OM_SYS,AD_INIMES2, 32, (short *)szMes);
		nFlg = 1;
		VLA_EvntWrite (SMEM_OM_SYS,AD_INIMESFLG, 1,&nFlg);

/*************************************************/
//	unlink( FR1_ALLFILE );
//　拡張メモリの内容を全消去
/*************************************************/
		system( "del -e -q /fr2/*" );

		/* 初期化中メッセージ非表示 */
		nFlg = 0;
		VLA_EvntWrite (SMEM_OM_SYS,AD_INIMESFLG, 1,&nFlg);

		/* 他のボタンの入力許可をする */
		nFlg = 1;
		VLA_EvntWrite (SMEM_OM_SYS,AD_DSPFLG, 1,&nFlg);
		VLA_EvntWrite (SMEM_OM_SYS,AD_ALMFLG, 1,&nFlg);
		VLA_EvntWrite (SMEM_OM_SYS,AD_TRDFLG, 1,&nFlg);
		VLA_EvntWrite (SMEM_OM_SYS,AD_OPEFLG, 1,&nFlg);
		VLA_EvntWrite (SMEM_OM_SYS,AD_MCRFLG, 1,&nFlg);
		if ( unMem != 0 ) VLA_EvntWrite (SMEM_OM_SYS, AD_ADDMEM, 1, &nFlg);

		// 終了メッセージを表示する
		nLen = LoadString( 0, IDS_INIDLOG_END, szMes, sizeof(szMes) );
		nLen = LoadString( 0, IDS_MSB_CONFIRM, szTit, sizeof(szTit) );
		MessageBox( pPnlData->getwnd(), szMes, szTit, MB_OK );
	}

	return (0);
}

// ==========================================================================
//
// 機能		:	アラーム履歴初期化
//
// 返り値	:	常に０
//
// 機能説明	:	PTに記録されているアラームに関する履歴を
//				初期化（メモリから削除）する。
//
// 備考		:	
//
// ==========================================================================
int		InitAlarmLog(
		void			*pvPnlHndl)		// ユーザ部品インターフェース構造体
{
	ASSERT(pvPnlHndl != NULL);

	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	PPANEL_RUN_GLOBAL pprgGlobal = pPnlData->getprgGlobal();
	TCHAR		szMes[128];
	TCHAR		szTit[64];
	int			nLen;

	// まずは実行確認する
	nLen = LoadString( 0, IDS_INIALOG_CONF, szMes, sizeof(szMes));
	nLen = LoadString( 0, IDS_MSB_WARNING, szTit, sizeof(szTit) );
	if (IDYES == MessageBox( pPnlData->getwnd(), szMes, szTit, MB_YESNO | MB_ICONQUESTION ) ) {
		// 初期化を実行する
		memset( szMes, 0, sizeof(szMes) );
		nLen = LoadString( 0, IDS_INIALOG_RUN, szMes, sizeof(szMes) );

		/* ===== ＄Ｌのアラーム履歴部分のクリア ===== */
		IPSSClearLog( pvPnlHndl, 0 );	/* アラームログ		*/
		IPSSClearLog( pvPnlHndl, 1 );	/* アラーム発生数	*/
		IPSSClearLog( pvPnlHndl, 2 );	/* イベントログ		*/
		IPSSClearLog( pvPnlHndl, 3 );	/* イベント発生数	*/

		// 終了メッセージを表示する
		nLen = LoadString( 0, IDS_INIALOG_END, szMes, sizeof(szMes) );
		nLen = LoadString( 0, IDS_MSB_CONFIRM, szTit, sizeof(szTit) );
		MessageBox( pPnlData->getwnd(), szMes, szTit, MB_OK );
	}

	return (0);
}

// ==========================================================================
//
// 機能		:	トレンドデータ初期化
//
// 返り値	:	常に０
//
// 機能説明	:	PTに保存されているトレンドのデータを
//				初期化（メモリから削除）する。
//
// 備考		:	
//
// ==========================================================================
int		InitTrendData(
		void			*pvPnlHndl)		// ユーザ部品インターフェース構造体
{
	ASSERT(pvPnlHndl != NULL);

	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	TCHAR		szMes[128];
	TCHAR		szTit[64];
	int			nLen;
	short		nGroup;
	int			nret;

	// まずは実行確認する
	nLen = LoadString( 0, IDS_INITRND_CONF, szMes, sizeof(szMes) );
	nLen = LoadString( 0, IDS_MSB_WARNING, szTit, sizeof(szTit) );
	if (IDYES == MessageBox( pPnlData->getwnd(), szMes, szTit, MB_YESNO | MB_ICONQUESTION ) ) {
		// 初期化を実行する
		memset( szMes, 0, sizeof(szMes) );
		nLen = LoadString( 0, IDS_INITRND_RUN, szMes, sizeof(szMes) );

		/* ===== ＄Ｌのトレンドデータ部分のクリア ===== */
		nret = 0;
		for( nGroup=0 ; nret==0 && nGroup<100 ; nGroup++ ){
			nret = IPSSAccessTrendData( pvPnlHndl, 1, nGroup );
		}

		// 終了メッセージを表示する
		nLen = LoadString( 0, IDS_INITRND_END, szMes, sizeof(szMes));
		nLen = LoadString( 0, IDS_MSB_CONFIRM, szTit, sizeof(szTit) );
		MessageBox( pPnlData->getwnd(), szMes, szTit, MB_OK );
	}

	return (0);
}

// ==========================================================================
//
// 機能		:	操作履歴初期化
//
// 返り値	:	常に０
//
// 機能説明	:	PTに記録されている入力に関する履歴を
//				初期化（メモリから削除）する。
//
// 備考		:	
//
// ==========================================================================
int		InitInputLog(
		void			*pvPnlHndl)		// ユーザ部品インターフェース構造体
{
	ASSERT(pvPnlHndl != NULL);

	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	TCHAR		szMes[128];
	TCHAR		szTit[64];
	int			nLen;

	// まずは実行確認する
	nLen = LoadString( 0, IDS_INIINPL_CONF, szMes, sizeof(szMes) );
	nLen = LoadString( 0, IDS_MSB_WARNING, szTit, sizeof(szTit) );
	if (IDYES == MessageBox( pPnlData->getwnd(), szMes, szTit, MB_YESNO | MB_ICONQUESTION ) ) {
		// 初期化を実行する
		memset( szMes, 0, sizeof(szMes) );
		nLen = LoadString( 0, IDS_INIINPL_RUN, szMes, sizeof(szMes) );

		/* ===== ＄Ｌの操作履歴部分のクリア ===== */
		IPSSClearLog( pvPnlHndl, 4 );

		// 終了メッセージを表示する
		nLen = LoadString( 0, IDS_INIINPL_END, szMes, sizeof(szMes) );
		nLen = LoadString( 0, IDS_MSB_CONFIRM, szTit, sizeof(szTit) );
		MessageBox( pPnlData->getwnd(), szMes, szTit, MB_OK );
	}

	return (0);
}

// ==========================================================================
//
// 機能		:	エラー履歴初期化
//
// 返り値	:	常に０
//
// 機能説明	:	PTに記録されているエラーに関する履歴を
//				初期化（メモリから削除）する。
//
// 備考		:	
//
// ==========================================================================
int		InitErrorLog(
		void			*pvPnlHndl)		// ユーザ部品インターフェース構造体
{
	ASSERT(pvPnlHndl != NULL);

	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	TCHAR		szMes[128];
	TCHAR		szTit[64];
	int			nLen;

	// まずは実行確認する
	nLen = LoadString( 0, IDS_INIELOG_CONF, szMes, sizeof(szMes));
	nLen = LoadString( 0, IDS_MSB_WARNING, szTit, sizeof(szTit) );
	if (IDYES == MessageBox( pPnlData->getwnd(), szMes, szTit, MB_YESNO | MB_ICONQUESTION ) ) {
		// 初期化を実行する
		memset( szMes, 0, sizeof(szMes) );
		nLen = LoadString( 0, IDS_INIELOG_RUN, szMes, sizeof(szMes) );

		/* ===== ＄Ｌのマクロエラー履歴部分のクリア ===== */
		IPSSClearLog( pvPnlHndl, 5 );

		// 終了メッセージを表示する
		nLen = LoadString( 0, IDS_INIELOG_END, szMes, sizeof(szMes) );
		nLen = LoadString( 0, IDS_MSB_CONFIRM, szTit, sizeof(szTit) );
		MessageBox( pPnlData->getwnd(), szMes, szTit, MB_OK );
	}

	return (0);
}

/**
 * InitHBHWの説明 \n
 * $SB34をONし、HB/HW領域をクリアする \n
 * @param void*		pvPnlHndl \n
 *						I : ユーザ部品インターフェース構造体 \n
 * @return			0 \n
 */
int		InitHBHW(
		void			*pvPnlHndl)		// ユーザ部品インターフェース構造体
{
	PPANEL_USER_DLL	pPnlData;
	PPANEL_RUN_GLOBAL pprgGlobal;
	PROJECT_FILE *pprjfileData;

	TCHAR		szMes[128];
	TCHAR		szTit[64];
	int			nLen;
	short		nRet;

	if( pvPnlHndl == NULL ){ return (0); }
	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	pprgGlobal = pPnlData->getprgGlobal();
	pprjfileData = pprgGlobal->getprojectdata();

	// まずは実行確認する
	nLen = LoadString( 0, IDS_INIHBHW_CONF, szMes, sizeof(szMes) );
	nLen = LoadString( 0, IDS_MSB_WARNING, szTit, sizeof(szTit) );
	if (IDYES == MessageBox( pPnlData->getwnd(), szMes, szTit, MB_YESNO | MB_ICONQUESTION ) ) {
		// 初期化を実行する
		memset( szMes, 0, sizeof(szMes) );
		nLen = LoadString( 0, IDS_INIELOG_RUN, szMes, sizeof(szMes) );

		/* ===== $HB/$HWのクリア ===== */
		nRet  = PNLPTMemClear( pprgGlobal, SMEM_OM_HB );	// $HB初期化
		nRet |= PNLPTMemClear( pprgGlobal, SMEM_OM_HW );	// $HW初期化

		// 終了メッセージを表示する
		if( nRet == 0 ){
			nLen = LoadString( 0, IDS_INIHBHW_END, szMes, sizeof(szMes) );
			nLen = LoadString( 0, IDS_MSB_CONFIRM, szTit, sizeof(szTit) );
			MessageBox( pPnlData->getwnd(), szMes, szTit, MB_OK );
		}
	}

	return (0);
}

/**
 * SaveAlarmLogの説明 \n
 * $SB33をONし,PTに記録されているアラームに関する履歴を保存する \n
 * @param void*		pvPnlHndl \n
 *						I : ユーザ部品インターフェース構造体 \n
 * @return			0 \n
 */
int		SaveAlarmLog(
		void			*pvPnlHndl)		// ユーザ部品インターフェース構造体
{
	PPANEL_USER_DLL	pPnlData;
	PPANEL_RUN_GLOBAL pprgGlobal;
	PROJECT_FILE *pprjfileData;
	long lAdrCB;
	int nPC = 0;

	if( pvPnlHndl == NULL ){ return (0); }
	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	pprgGlobal = pPnlData->getprgGlobal();
	pprjfileData = pprgGlobal->getprojectdata();
	lAdrCB = pprjfileData->pnlSystem.lCB;
	PNLSetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_SAVE_ALARMLOG_OM + 100, 1, nPC );

	return (0);
}

/**
 * SaveTrendDataの説明 \n
 * $SB36をONし,PTに記録されているトレンドのデータを保存する \n
 * @param void*		pvPnlHndl \n
 *						I : ユーザ部品インターフェース構造体 \n
 * @return			0 \n
 */
int		SaveTrendData(
		void			*pvPnlHndl)		// ユーザ部品インターフェース構造体
{
	PPANEL_USER_DLL	pPnlData;
	PPANEL_RUN_GLOBAL pprgGlobal;
	PROJECT_FILE *pprjfileData;
	long lAdrCB;
	int nPC = 0;

	if( pvPnlHndl == NULL ){ return (0); }
	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	pprgGlobal = pPnlData->getprgGlobal();
	pprjfileData = pprgGlobal->getprojectdata();
	lAdrCB = pprjfileData->pnlSystem.lCB;
	PNLSetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_SAVE_DATALOG_OM + 100, 1, nPC );

	return (0);
}

/**
 * SaveInputLogの説明 \n
 * $SB38をONし,PTに記録されている入力の履歴を保存する \n
 * @param void*		pvPnlHndl \n
 *						I : ユーザ部品インターフェース構造体 \n
 * @return			0 \n
 */
int		SaveInputLog(
		void			*pvPnlHndl)		// ユーザ部品インタフェース構造体
{
	PPANEL_USER_DLL	pPnlData;
	PPANEL_RUN_GLOBAL pprgGlobal;
	PROJECT_FILE *pprjfileData;
	long lAdrCB;
	int nPC = 0;

	if( pvPnlHndl == NULL ){ return (0); }
	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	pprgGlobal = pPnlData->getprgGlobal();
	pprjfileData = pprgGlobal->getprojectdata();
	lAdrCB = pprjfileData->pnlSystem.lCB;
	PNLSetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_SAVE_OPELOG_OM + 100, 1, nPC );

	return (0);
}

/**
 * SaveErrorLogの説明 \n
 * $SB43をONし,PTに記録されているエラーに関する履歴を保存する \n
 * @param void*		pvPnlHndl \n
 *						I : ユーザ部品インターフェース構造体 \n
 * @return			0 \n
 */
int		SaveErrorLog(
		void			*pvPnlHndl)		// ユーザ部品インタフェース構造体
{
	PPANEL_USER_DLL	pPnlData;
	PPANEL_RUN_GLOBAL pprgGlobal;
	PROJECT_FILE *pprjfileData;
	long lAdrCB;
	int nPC = 0;

	if( pvPnlHndl == NULL ){ return (0); }
	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	pprgGlobal = pPnlData->getprgGlobal();
	pprjfileData = pprgGlobal->getprojectdata();
	lAdrCB = pprjfileData->pnlSystem.lCB;
	PNLSetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_SAVE_ERRLOG_OM + 100, 1, nPC );

	return (0);
}

#ifdef _LINUX
int InitMemoryCard(
		void			*pvPnlHndl,		// ユーザ部品インターフェース構造体
		short			nDrv )
{
	ASSERT(pvPnlHndl != NULL);

	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	char		cbuff[256];
	TCHAR		szMes[256]={0};
	TCHAR		szTit[64]={0};
	int			nLen;
	int			nRet=0;
	int			nHwType;		// 機種情報 2001.04.05

	AGSWINDOW_SYS	*agsGS;
	RECT			rCap;
	IPSS_CAPTION	Cap;
	rect			r,rClip;
	short			nFont=0;
	unsigned short	nTime;
	char			cResolution;	/* 2001.03.12 */
	short			nFlg;
	long			mbIcon = 0;

	int				nPC = 0;
	PPANEL_RUN_GLOBAL pprgGlobal = pPnlData->getprgGlobal();
	TRACE2(("InitPrjData Start!!\n"));

	// 機種不明ならリターン 2001.04.05 T.Shimizu
	nHwType = GetTypeFromHWInfo();
	if ( nHwType == 0 ){
		//		return( 0 );			//[NSV3 Porting]: TI EVM porting
	}
	nLen = LoadString( pprgGlobal->getresourceinstance(), IDS_MSB_WARNING, szTit, sizeof(szTit) );
	nLen = LoadString( pprgGlobal->getresourceinstance(), IDS_CF_FORMAT_CNF, szMes, sizeof(szMes) );//[NS Porting]: Do you want to format memory card?
	if (IDYES == MessageBox( pPnlData->getwnd(), szMes, szTit, MB_YESNO | MB_ICONQUESTION) ) {
		/* メッセージボックス終了待ち */
		Sleep( 100 );

		/* 他のボタンの押下禁止処理 */
		nFlg = 0;
		VLA_EvntWrite (SMEM_OM_SYS,AD_DSPFLG, 1,&nFlg);
		VLA_EvntWrite (SMEM_OM_SYS,AD_ADDMEM, 1,&nFlg);
		VLA_EvntWrite (SMEM_OM_SYS,AD_ALMFLG, 1,&nFlg);
		VLA_EvntWrite (SMEM_OM_SYS,AD_TRDFLG, 1,&nFlg);
		VLA_EvntWrite (SMEM_OM_SYS,AD_OPEFLG, 1,&nFlg);
		VLA_EvntWrite (SMEM_OM_SYS,AD_MCRFLG, 1,&nFlg);

		/* 初期化中メッセージ表示 */
		memset( szMes, 0, sizeof(szMes) );
		memset( szTit, 0, sizeof(szTit) );

		//========================================================================================
		//  [NSV3 Porting] :SD card format operations
		//========================================================================================
		if(isSdProtected() == 1){// [NSV3 Porting] DO NOT format if card is protected.
			nLen = LoadString( pprgGlobal->getresourceinstance(), IDS_MSB_WARNING, szTit, sizeof(szTit) );
			// [NSV3 Porting] Failed to Format memory card.
			nLen = LoadString( pprgGlobal->getresourceinstance(), IDS_CF_FORMATERROR, szMes, sizeof(szMes) );
			mbIcon = MB_OK | MB_ICONERROR;
		}else if(access("/dev/mmcblk0",F_OK) != 0){// [NSV3 Porting] DO NOT format if card is not present.
			nLen = LoadString( pprgGlobal->getresourceinstance(), IDS_MSB_WARNING, szTit, sizeof(szTit) );
			// [NSV3 Porting] Please Insert your Memory Card.
			nLen = LoadString( pprgGlobal->getresourceinstance(), IDS_NO_CF, szMes, sizeof(szMes) );
			mbIcon = MB_OK | MB_ICONERROR;
		}
		else{
			if(access("/run/media/mmcblk0p1",F_OK) == 0){
				if(CF_PowerOff() < 0){// [NSV3 Porting] DO NOT format if card cannot be mounted.
					nLen = LoadString( pprgGlobal->getresourceinstance(), IDS_MSB_WARNING, szTit, sizeof(szTit) );
					// [NSV3 Porting] Failed to Format memory card.
					nLen = LoadString( pprgGlobal->getresourceinstance(), IDS_CF_FORMATERROR, szMes, sizeof(szMes) );
					mbIcon = MB_OK | MB_ICONERROR;
				}
			}
			if(!mbIcon){// [NSV3 Porting] format if SD card is in unlock state and is unmounted
			system( "mkfs.vfat -F 32 /dev/mmcblk0p1" );
			nLen = LoadString( pprgGlobal->getresourceinstance(), IDS_MSB_CONFIRM, szTit, sizeof(szTit) );
			// [NSV3 Porting] Format of memory card is completed.
			nLen = LoadString( pprgGlobal->getresourceinstance(), IDS_CF_FORMATSUCCESS, szMes, sizeof(szMes) );
			mbIcon = MB_OK;
			}
		}
//		nLen = LoadString( 0, IDS_INIPROJ_RUN, szMes, sizeof(szMes));
		VLA_EvntWrite (SMEM_OM_SYS,AD_INIMES2, 32, (short *)szMes);
		nFlg = 1;
		VLA_EvntWrite (SMEM_OM_SYS,AD_INIMESFLG, 1,&nFlg);

		/* フォーマット中文字列表示処理 *************************************/
		/* フォーマット文字列表示用にGenifaハンドルを取得しておく */
		IPSSGenifaGetAgs((void *)pvPnlHndl, &agsGS);

		/*　文字列表示設定 */
		Cap.nCaptionAttrH=CAPTION_ATTR_LEFT;
		Cap.nCaptionOfstH=0;
		Cap.nCaptionAttrV=CAPTION_ATTR_CENTER;
		Cap.nCaptionOfstV=0;
		Cap.font.wFontStyle=FONT_STYLE_BOLD;
		Cap.font.nFontPoint=(short)16;
		_stprintf((TCHAR*)Cap.font.szFontName,"Standard");

		/* メッセージを画面内に直接表示 */
		Cap.font.bFontColor=(BYTE)0;
		cResolution = getResolution();

		/* XXX */
		/* NSV5:QVGAサイズのメッセージ表示領域設定 */
		if ( cResolution == 'Q' ){			/* QVGA */
			rCap.left=-1;
			rCap.right=321;
			rCap.top=27;
			rCap.bottom=53;
			///NSV6 ﾒｯｾｰｼﾞ表示位置を変更
			set_rect( &r, rCap.left, rCap.top, rCap.right, rCap.bottom );
			offset_rect( &r, 0, 180 );
		} else if ( cResolution == 'V' ){	/* VGA */
			rCap.left=360;
			rCap.right=620;
			rCap.top=158;
			rCap.bottom=210;
			///NSV6 ﾒｯｾｰｼﾞ表示位置を変更
			set_rect( &r, rCap.left, rCap.top, rCap.right, rCap.bottom );
			offset_rect( &r, 0, 202 );
		} else if ( cResolution == 'S' ){	/* SVGA */
			rCap.left=464;
			rCap.right=724;
			rCap.top=174;
			rCap.bottom=246;
			///NSV6 ﾒｯｾｰｼﾞ表示位置を変更
			set_rect( &r, rCap.left, rCap.top, rCap.right, rCap.bottom );
			offset_rect( &r, 0, 282 );
		} else {
			// todo 2. [NSV810] メッセージ表示位置XGA用に変更
			rCap.left=263;
			rCap.right=523;
			rCap.top=600;
			rCap.bottom=672;
			///NSV810 ﾒｯｾｰｼﾞ表示位置を変更
			set_rect( &r, rCap.left, rCap.top, rCap.right, rCap.bottom );
			offset_rect( &r, 0, 0 );
		}
		TRACE2(("InitPrjData r(%d,%d,%d,%d)\n",
				r.Xmin, r.Ymin, r.Xmax, r.Ymax));
		get_clip_rect( agsGS, &rClip );
		clip_rect( agsGS, &r );
		draw_rect( agsGS, &r , FORMAT_BACK_COLOR, FORMAT_BACK_COLOR, FORMAT_BACK_COLOR, 1, agsREP );	//2001.07.18 T.Baba 追加
		// todo 1. Stndardを渡すので、背景色には-1を指定
		IPSSDrawCaptionEx( pvPnlHndl, pPnlData->getwnd(), agsGS,
				&rCap, &Cap, szMes, &nFont, -1 );

		/* 初期化中メッセージ非表示 */
		nFlg = 0;
		VLA_EvntWrite (SMEM_OM_SYS,AD_INIMESFLG, 1,&nFlg);

		/* フォーマット中文字列非表示処理 ***********************************/
		draw_rect( agsGS, &r, 7, 7, 7, 1, agsREP );
		clip_rect( agsGS, &rClip );

		/* 他のボタンの入力許可をする */
		nFlg = 1;
		VLA_EvntWrite (SMEM_OM_SYS,AD_DSPFLG, 1,&nFlg);
		//========================================================================================
		//  [NSV3 Porting] : SD card format operations
		//========================================================================================
#ifdef _LINUX
		VLA_EvntWrite (SMEM_OM_SYS,AD_ADDMEM, 1,&nFlg);	//NSv3 Porting: to enable memory card format button
#endif
		VLA_EvntWrite (SMEM_OM_SYS,AD_ALMFLG, 1,&nFlg);
		VLA_EvntWrite (SMEM_OM_SYS,AD_TRDFLG, 1,&nFlg);
		VLA_EvntWrite (SMEM_OM_SYS,AD_OPEFLG, 1,&nFlg);
		VLA_EvntWrite (SMEM_OM_SYS,AD_MCRFLG, 1,&nFlg);

		MessageBox( pPnlData->getwnd(), szMes, szTit, mbIcon );
	}
#ifdef NB_V1 //暫定 ：6.6のツールチェイン対応 戻り値があるのにreturnしていない
	return 0;
#endif
}
#endif
