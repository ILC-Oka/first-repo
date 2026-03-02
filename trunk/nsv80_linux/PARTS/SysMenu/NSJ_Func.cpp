// ============================================================================
// @(h) NSJ_Func.cpp		NS_Ver7.0	2005.03.24 新規作成

// ============================================================================
// @(s) NSJ専用関数群
//

// ============================================================================
//	インクルードファイル定義
// ============================================================================
#include "runv3commoninclude.h"
//#include "nsbs.h"
//#include <windows.h>
//#include <tchar.h>
//#include <stdlib.h>
//#include <string.h>

//#include "run.h"
//#include "ipssrun.h"
#include "resource.h"
#include "ProtUserFuncRun.h"
#include "ExtProg.h"

extern PPANEL_RUN_GLOBAL pprgGlobal;	/* アプリケーション共通外部変数 */


///////////////////////////////////////////////////////////////////////////////
/**
 * NSJ_ChkTrans()
 * ＮＳＪ専用のバックアップ／照合実行チェック処理($TR30参照)
 * @param なし
 *
 * @return short	1 : 実行許可（実行中では無い）
 * @return short	0 : 実行禁止（現在実行中）
 *
 * @see SYSTMENUOnEvent()
 */
short NSJ_ChkTrans()
{
	short	nRet;
	short	nFrame;

	/* $TR30を取得して転送用ﾌﾚｰﾑのﾍﾟｰｼﾞ番号を取得する */
	VLA_EvntRead( SMEM_OM_SYS, AD_NSJ_FRAME, 1, &nFrame );
	/* ﾌﾚｰﾑが0ﾍﾟｰｼﾞの場合のみ実行を許可する */
	if( nFrame == 0 ){
		return 1;
	}else{
		return 0;
	}
}

///////////////////////////////////////////////////////////////////////////////
/**
 * NSJ_execPrg()
 * 特殊画面のリストからの選択無しに外部プログラムを起動する
 * @param u_int32	ulFunc		機能番号\n
 *
 * @return int32		0  : 正常終了(再起動となるため基本的には返らない)
 * @return int32		0< : 異常終了
 *
 * @see SYSTMENUOffEvent
 */
int32 NSJ_execPrg( u_int32 ulFunc )
{
	int32	lExtProg;

	/* 外部ﾌﾟﾛｸﾞﾗﾑを機能番号指定で起動する */
//	lExtProg = execExtProg( ulFunc, 0, NULL );	//[NSV3 Porting]
	if( lExtProg >= 0 ){
		return 0;
	}else{
		return lExtProg;
	}
}

///////////////////////////////////////////////////////////////////////////////
/**
 * NSJ_VersionInfo()
 * ＮＳＪ専用のバージョン表示
 * @param char		*pVerNo		I: バージョン番号の文字列
 *
 * @return なし
 *
 * @see VersionDisp()
 */
void NSJ_VersionInfo( char *pVerNo )
{
	TCHAR	szVerFormat[128];	/* フォーマット(Uni) */
	char	cVerFormat[32];		/* フォーマット(Mul) */
	char	cBuff[256];			/* 表示文字列        */
	char	cDmy[2];			/* ダミー            */

	/* バージョン文字列作成、表示 */
	cDmy[0] = 0x00;
	LoadString( pprgGlobal->getresourceinstance(), IDS_VERSION_FORMAT, szVerFormat, sizeof(szVerFormat) );
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szVerFormat, -1, cVerFormat, 32, NULL, NULL);
	sprintf( cBuff, cVerFormat, cDmy, pVerNo );
	VLA_EvntWrite( SMEM_OM_SYS, AD_VERSIONINFO, 20, (short *)cBuff );

	return;
}
