// ============================================================================
// @(h) Memlink.cpp		   ver 1.10 ( '01.05.15 S.Nakata )

//	
//	メモリリンクアクセス関数
//	
// 修正履歴: 02/05/10 新規作成
// Date: 2018-08-22 ver 2.01 [NSV3 Porting]: Agiliad
/****************************************************************************/
/* 	FinsGatewayインクルード													*/
/****************************************************************************/
#include "VlaCommonInclude.h"
/****************************************************************************/
/* 	UltraC及びMAUIインクルード												*/
/****************************************************************************/
/****************************************************************************/
/* 	RUN及び通信専用インクルード												*/
/****************************************************************************/
#include "VLC_WIN.h"
#include "VLCM.h"
#include "C200com.h"
#include "VLA_WIN.h"

#include "ComuConf.h"
#include "Mlkcom.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/****************************************************************************/
/*	外部参照定義変数														*/
/****************************************************************************/
extern C200HCM_GLOBALS 	*pC200Hg;	/* C200H用ｸﾞﾛｰﾊﾞﾙ構造体定義				*/

extern int	 GetIniData(INI_INF	IniInf,char	*pData);

/****************************************************************************/
/*	ローカル変数定義														*/
/****************************************************************************/

/****************************************************************************/
/* INI参照リスト定義														*/
/****************************************************************************/
// 00/07/12 add by Naka (S)
static struct FGWAPT_KEY_LIST {
	CHAR szFileName[30];
	CHAR szKey1[16];
	CHAR szKey2[16];
	CHAR szDefault[8];
} FgwApt_key[] = {
/* 0 */	{ "/fr0/etc/FgwAPT.ini",	"UnitID",	"MLK0",		"43" },
/* 1 */	{ "/fr0/etc/FgwAPT.ini",	"UnitID",	"MLK1",		"48" },

/* 2 */	{ "/fr0/etc/FgwAPT.ini",	"MemoryAliases",	"$B",		"00" },
/* 3 */	{ "/fr0/etc/FgwAPT.ini",	"MemoryAliases",	"$W",		"02" },
};

/*--------------------------------------------------------------------------
//
//  機能     : メモリリンク設定情報取り込み
//  
//  機能説明 : メモリリンクユニットに対して書込み通知を行う
//
//  返り値   :  0：MEMLINK0 ／ 1：MEMLINK1／-1:なし
//
---------------------------------------------------------------------------*/
short GetMemLinkInfo( void )
{
	char 	szBuf[256],cRcv[32],szIniData[256];
	int		nret=-1;
	long	lret;
	int 	i,nsize;

	/* ﾒﾓﾘﾘﾝｸ情報初期化 */
	memset( &pC200Hg->MemLinkTbl, 0x00, sizeof(MEMLINK_TBL));
	pC200Hg->MemLinkTbl.sComNum = -1;
	
	
	/* FGWAPT.INIの"Service"からMEMLINK0,1が設定しているか確認 */
	GetIniData( CmuIni[16], szBuf );

	for( i=1; i<=FGW_SERVICE; i++ ) {
		lret = GetCsvDat( szBuf, cRcv, i, 0);
		if( lret != 0 ) {
			if ( strcmp(cRcv, MLK0) == 0 ) {
				/* 	MEMLINK0のUnitID取得 */
				nsize = GetPrivateProfileString(
								FgwApt_key[0].szKey1,	FgwApt_key[0].szKey2,	FgwApt_key[0].szDefault,
								szIniData,256,FgwApt_key[0].szFileName);
				RemoveExtraR(szIniData);		//[NSV3 Porting]: to remove extra '\r' from buffer
				if(nsize==0) 	pC200Hg->MemLinkTbl.sMLK_UnitAddr = MLK0_UNIT_ADDR;
				else 			pC200Hg->MemLinkTbl.sMLK_UnitAddr = atoi(szIniData);
				
				pC200Hg->MemLinkTbl.sComNum = 0;
				nret = 0;
			}
			if ( strcmp(cRcv, MLK1) == 0 ) {
				/* 	MEMLINK1のUnitID取得 */
				nsize = GetPrivateProfileString(
								FgwApt_key[1].szKey1,	FgwApt_key[1].szKey2,	FgwApt_key[1].szDefault,
								szIniData,256,FgwApt_key[1].szFileName);
				RemoveExtraR(szIniData);		//[NSV3 Porting]: to remove extra '\r' from buffer
				if(nsize==0) 	pC200Hg->MemLinkTbl.sMLK_UnitAddr = MLK1_UNIT_ADDR;
				else 			pC200Hg->MemLinkTbl.sMLK_UnitAddr = atoi(szIniData);

				pC200Hg->MemLinkTbl.sComNum = 1;
				nret = 1;
			}
		}
	}
	if ( nret != -1 ) {
		/* $B,$Wﾃﾞﾊﾞｲｽ種別取得 */
		nsize = GetPrivateProfileString(
						FgwApt_key[2].szKey1,	FgwApt_key[2].szKey2,	FgwApt_key[2].szDefault,
						szIniData,256,FgwApt_key[2].szFileName);
		RemoveExtraR(szIniData);		//[NSV3 Porting]: to remove extra '\r' from buffer
		if(nsize==0) 	pC200Hg->MemLinkTbl.ucBType = 0x00;
		else 			pC200Hg->MemLinkTbl.ucBType = atoi(szIniData);
		nsize = GetPrivateProfileString(
						FgwApt_key[3].szKey1,	FgwApt_key[3].szKey2,	FgwApt_key[3].szDefault,
						szIniData,256,FgwApt_key[3].szFileName);
		RemoveExtraR(szIniData);		//[NSV3 Porting]: to remove extra '\r' from buffer
		if(nsize==0) 	pC200Hg->MemLinkTbl.ucWType = 0x02;
		else 			pC200Hg->MemLinkTbl.ucWType = atoi(szIniData);
	}
	return(nret);
}


/*--------------------------------------------------------------------------
//
//  機能     : メモリリンク接続先情報取得
//  
//  機能説明 : メモリリンクユニットの接続先を返す
//
//  返り値   :  0：MEMLINK0 ／ 1：MEMLINK1／-1:なし
//
---------------------------------------------------------------------------*/
short GetMemLinkConnection( void )
{

	if( pC200Hg->MemLinkTbl.sMLK_UnitAddr == MLK0_UNIT_NO ) {
		return 0;
	} else 
	if( pC200Hg->MemLinkTbl.sMLK_UnitAddr == MLK1_UNIT_NO ) {
		return 1;
	} else {
		return -1;
	}

}
