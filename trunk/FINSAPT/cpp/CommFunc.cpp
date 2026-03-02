// ============================================================================
// @(h) CommFunc.cpp 		ver 02.00 ( 2001.08.01 清水　剛 )
// @(h) CommFunc.cpp 		ver 01.10 ( 2001.03.07 清水　剛 )
// @(h) CommFunc.cpp 		ver 01.01 ( 2000.09.04 清水　剛 )
// @(h) CommFunc.cpp 		ver 01.00 ( 1999.11.17 上原　智良 )

// @(s)
// プロジェクト共通関数群
// 本ファイルはプロジェクト内で共通して使用する
// 関数を集めたものである。
//
// ============================================================================

// 2000.09.04	ｉｎｉからＩＰテーブル読み出し時サイズが足りなかったので修正
// 2000.09.07	プロジェクト読み込み時に起動画面番号もEndian変換行うように修正
// 2000.09.22	デバイスモニタ用のメモリクリア関数追加
// 2000.10.03	バージョン表示処理作成
// 2000.10.10	ブザー設定でON=2,ERRON=1に変更（他の処理との整合性をとった）
// 2000.10.11	INIの文字列取得→数値変換時にキーをチェックするよう変更
// 2000.10.16	プロジェクトデータにマクロがある場合の処理追加
// 2001.03.07	コントラスト調整用関数追加
// 2001.03.13	特殊機能起動処理に対応
// 2001.08.01	CLK用にINI_TEXTNUM構造体定義データ追加
// 2002.07.29	圧縮画面ﾌｧｲﾙ展開処理改良(Comp_Fread.hを追加)
// ============================================================================
#include "utl_win.h"
#include "os9000_dummy.h"
#include "maui_dummy.h"
#include "finsgw.h"
#include "FgwGenlib.h"
#include "tchar.h"
#include "pnlcomm.h"
#undef BOOLEAN
#undef BOOL
#undef MAX_PATH
#undef MAKELONG

#define FGW_H
#define _OPT_PROTOS
#undef DM_COPY					/* windef.hで定義されている */
#include "Apt_CommRun.h"

#include "TableIniFunc.h"

#include "apthwchk.h"		/* ハードウェアチェック用 2000.10.03 */
#include "apt2api.h"		/* コントラスト調整用     2001.03.07 */
#include "ExtProg.h"		/* 外部プログラム実行用   2001.03.08 */
#include "Video_API_l.h"	/* ビデオ表示用			  2003.12.09 */
// 2002.7.29 H.Ishihara
#include "comp_fread.h"		// 圧縮画面ﾌｧｲﾙ展開改良(Comp_Fread)用
#include "LancRst.h"		/* LANｺﾝﾄﾛｰﾗ有無・RESET用 */
#include "devview.h"		/* USBﾃﾞﾊﾞｲｽ一覧取得用    */
#include "ns_launch.h"		/* ランチャー機能用       */
#include "Omron_OEM.h"

#define SWAPWORD(a) \
		((a>>8)&0xff)|((a<<8)&0xff00)

#define	SWAPLONG(a) \
	    (((a&0xff000000)>>24)|((a & 0xff0000)>>8)|((a & 0xff00)<<8)|((a&0xff)<<24))
extern BYTE	ProjeDir[128];
BOOL	search_ipp(char *FileDirName,char *PrjName);


static BOOL GetProjectFileData( char *strProjectFile, 
								DWORD* dwProjectID, 
								WORD* wProjectVer, 
								ULONG* ulHeaderSize )   
{
	FILE *file = NULL;
	file = fopen( strProjectFile, "rb" );
	if ( file == NULL ) 
	{
		return FALSE;
	}
	// ﾌｧｲﾙ情報取得
	if ( fread( dwProjectID, sizeof(DWORD), 1, file ) != 1 ) 
	{
		fclose(file);
		return FALSE;
	}
	if ( fread( wProjectVer, sizeof(WORD), 1, file ) != 1 ) 
	{
		fclose(file);
		return FALSE;
	}
	if ( fread( ulHeaderSize, sizeof(ULONG), 1, file ) != 1 ) 
	{
		fclose(file);
		return FALSE;
	}
	fclose(file);

	return TRUE;
}

#define		PRJ_VER_OFFSET	0x5610
#define		HASH_OFFSET		0x59E0
// ==========================================================================
/**
* GetProjectFileDataの説明 \n
* 指定したファイル名をプロジェクトデータとして読み込む \n
* システムメニューで使用するデータのみエンディアン変換する\n
* 
* @param	TCHAR			*szFile		I:プロジェクトファイル名
* @param	PROJECT_FILE	PrjData		O:プロジェクトデータ構造体\n
*
* @return	BOOL	TRUE : プロジェクトデータ読み込み成功\n
*					FALSE: プロジェクトデータ読み込み失敗
*
* @see		GetPrjConfig, GetNowPassWord
*/
// ==========================================================================
int		GetProjectFileHashcode(
		u_int8	*Hashcode)		// Project File構造体
{

	FILE	*fp;
	long	lBufSize = sizeof(PROJECT_FILE);
	long	lRdSize;
	BOOL	bRsts = FALSE;
	short	i;
	short	j;
	int 	nRet;
	char strProjectFile[128];
	char stFile[128];
	char *pOrg;
	POMRON_OEM pOem; 
	unsigned long ulAllocSize;
	DWORD dwProjectID; 
	WORD wProjectVer; 
	ULONG ulHeaderSize;


	// ippファイル無し
	if( search_ipp( (char *)ProjeDir , stFile ) == FALSE ){
		return -1;
	}
	sprintf(strProjectFile,"%s/%s",ProjeDir,stFile);


	if( GetProjectFileData( strProjectFile, &dwProjectID, &wProjectVer, &ulHeaderSize ) != TRUE )
	{
		return -1;
	}

	dwProjectID = SWAPLONG(dwProjectID);
	wProjectVer = SWAPWORD(wProjectVer);
	ulHeaderSize = SWAPLONG(ulHeaderSize);
	ulHeaderSize >>= 16;

	if(ulHeaderSize < sizeof(PROJECT_FILE))
	{
		ulAllocSize = sizeof(PROJECT_FILE);
	}
	else
	{
		ulAllocSize = ulHeaderSize;
	}

	if (( fp = fopen( strProjectFile, "rb" )) == NULL ) {
		return -1;
	}

	PROJECT_FILE	*pProjHead = NULL;
	u_int8			*data = NULL;

	data = (u_int8*)malloc(ulAllocSize);
	pProjHead = (PROJECT_FILE*)data;
	if ( pProjHead == NULL ) 
	{
		fclose(fp);
		return -1;
	}
	memset( pProjHead, 0, ulAllocSize );

	if ( fread( pProjHead, ulHeaderSize, 1, fp ) != 1 ) 
	{
		fclose(fp);
		free(pProjHead);
		return -1;
	}
	fclose(fp);

	pOem = ( POMRON_OEM )pProjHead->cOemPara;
	if( ( ( data[PRJ_VER_OFFSET+1] << 8 ) | data[PRJ_VER_OFFSET] ) < 0x0660 )
	{
		free(pProjHead);
		return -1;
	}

	// ハッシュコード
	memset( Hashcode, 0, 16 );
	if( memcmp( Hashcode, &data[HASH_OFFSET], 16 ) == 0 )
	{
		free(pProjHead);
		return -1;
	}
	memcpy( Hashcode, &data[HASH_OFFSET], 16 );

	free(pProjHead);

	return 0;

}

