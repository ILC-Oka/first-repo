// ============================================================================
// @(h) DmonUtil.cpp	 	ver 01.00 ( 2008.07.23 向山 )

// @(s)
// デバイスモニタ用関数群
// 本ファイルはデバイスモニタ画面用の
// ラン用関数を集めたものである。
//
// ============================================================================

/**
* @file DmonUtil.cpp
* デバイスモニタで使用する関数群
*/

#include "nsbs.h"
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

#if 0
	#undef		TRACE1
	#define		TRACE1(x)			printf	x

	#define		DEBUG_DUMP_HOSTTABLE
#endif
inline void sysdbg_noFunc(...){}
#define SYS_DBG_PRINT   0  ///< エラー情報出力用
#if SYS_DBG_PRINT
#define SYS_DBG_TRACE printf
#else
#define SYS_DBG_TRACE sysdbg_noFunc
#endif

// ==========================================================================
//	関数宣言
// ==========================================================================

#ifdef __cplusplus
extern "C" {
#endif

error_code getLineOfTable(char * fname, char * strbuf, char * section, int32 goki);
	/* fname: ini file name e.g. "/fr1/HlkNetTbl.ini" */
	/* strbuf: pointer to buffer to store string read from fname */
	/* section: Section Name */
	/* goki: goki number */

error_code setLineOfTable(char * fname, char * strbuf, char * section, int32 goki);
	/* fname: ini file name e.g. "/fr1/HlkNetTbl.ini" */
	/* strbuf: pointer to string which will be written to fname */
	/* section: Section Name */
	/* goki: goki number */

/*FgwGenlib.h*/
int GetPrivateProfileString(
	const char*,			/*in :section,*/
	const char*,			/*in :entry,*/
	const char*,			/*in :defaultString,*/
	char *,				/*out:userbuf,*/
	int,				/*in :userbuflen,*/
	const char*			/*in :filename*/
);

#ifdef __cplusplus
};
#endif

// ==========================================================================
//	変数宣言
// ==========================================================================
extern	UF_DMON_CONF	*pDmonConf;						/* デバイスモニタ管理情報	*/
extern	char			cDmonDevNam[37][8];				/* DmonMain.h定義           */

// ==========================================================================
/**
* GetIniDataの説明 \n
* INIﾌｧｲﾙからﾃﾞｰﾀ読み出し \n
* ComFunc.cpp より流用
* 
* @param	INI_INF	 \n
* @param	char*	 \n
*
* @return	int\n
*					0以上:	正常終了\n
*					0未満:	異常終了\n
*/
int	GetIniData(
		INI_INF			IniInf,			// IniFile取得用情報
		char			*pData)			// 読み込み値
{
	short			nCnt;
	DWORD			dwLen;
	error_code		ec = 0;

	// 読み込みなので"ro"付きとする 2001.08.01
	char cIniFile[64];
	if ( (IniInf.szIni[1]=='f') && (IniInf.szIni[2]=='r') ){
		strcpy( cIniFile, "/ro_" );
		strcat( cIniFile, &IniInf.szIni[1] );
	} else {
		strcpy( cIniFile, IniInf.szIni );
	}

	// iniファイルの読み込み
	if  ( IniInf.szKey[0] == NULL ){
		ec = getLineOfTable( cIniFile, pData, IniInf.szSct, 1 );	/* 号機は１固定 */
	}
	else{
		/* IPTableの情報は大きい場合があるためバッファ拡大 2000.09.04 */
		if ( !strcmp( IniInf.szKey, "IpTable" ) )					{ nCnt = SZ_INI_IPTABLE; }
		else if( !strcmp( IniInf.szKey, "CommunicationPass" ) )		{ nCnt = SZ_INI_ROUTEPATH; }//V800 CJ2対応 kajikawa
		else														{ nCnt = SZ_INI_NORMAL; }
		TRACE1(("GET2 INI Start [%s]\n", cIniFile));
		dwLen = GetPrivateProfileString( IniInf.szSct,
										 IniInf.szKey,
										 IniInf.szDef,
										 pData,
										 nCnt,
										 cIniFile);
		TRACE1(("GET2 : Sct=%s, Key=%s, Def=%s, Data=%s\n",
				IniInf.szSct, IniInf.szKey, IniInf.szDef, pData));
	}
	return( ec );
}

// ==========================================================================
/**
* GetCsvDataの説明 \n
* ＣＳＶ文字列から指定順の項目を取り出す \n
* CStrCom.cpp より流用
* 
* @param	char*	cSrc:元のＣＳＶ文字列 \n
* @param	char*	cRcv:取り出した項目の受け取りバッファ \n
* @param	short	nNo:取り出す項目の番号 \n
* @param	short	nflg: スペース処理フラグ ( 0:半角ｽﾍﾟｰｽ抜く  他:そのまま ) \n
*
* @return	BOOL\n
*					0以上:	正常終了\n
*					0未満:	異常終了\n
*/
long	GetCsvDat(char *cSrc, char *cRcv, short nNo, short nflg)
{
    short	nCnt = 0;
    short	i, j;

    if ( cSrc == NULL ) return( -1 );
    if ( cRcv == NULL ) return( -1 );
    if ( nNo  <  1    ) return( -1 );

    for( i=j=0 ; ; i++ ){
        if ( cSrc[i] == 0x0D ) break;   // 改行コード→終了
        if ( cSrc[i] == 0x0A ) break;   // 改行コード→終了
        if ( cSrc[i] == 0x00 ) break;   // NULLを発見→終了

        if ( cSrc[i] == ',' ){          // [,]で次の項目
            nCnt += 1;
            if ( nCnt == nNo ) break;
        }
        else if ( nCnt == nNo-1 ){      // 指定順の項目を取得
            if ( nflg == 0 && cSrc[i] == 0x20 ) continue;
            cRcv[j] = cSrc[i];
            j++;
        }

    }
    cRcv[j] = 0x00;                     // 受け側の最後にNULL設定

    return( j );
}


/****************************************************************************/
/*モジュール名称: GetSerialA												*/
/*モジュール番号: X.X.X 													*/
/*モジュール説明: シリアルポートＡ	通信種別番号取得						*/
/*呼 出 し 形 式: short GetSerialA(pBuff)									*/
/*--------------------------------------------------------------------------*/
/*引		  数: char	*pBuff			: 検索対象文字列					*/
/*リ タ ー ン 値: short	0				: サービスなし						*/
/*				: 		2(PRT_NTLK1)	: NTリンク							*/
/*				: 		4(PRT_MPPRO)	: 三菱プロコンポート				*/
/*				: 		5(PRT_BCR)		: バーコードリーダ					*/
/*				: 		6(PRT_THERMO)	: 温調								*/
/*				: 		7(PRT_MEMLINK)	: メモリリンク						*/
/*				: 		8(PRT_HLK)		: 上位リンク						*/
/*				: 		9(PRT_HSVM)		: モデム(NSV6で追加)				*/
/*				: 	   11(PRT_MVEN_SI)	: マルチベンダ(NSV660で追加)		*/
/*				: 	   12(PRT_MVEN_FX)	: マルチベンダ(NSV660で追加)		*/
/*				: 	   13(PRT_MI_C24)	: マルチベンダ(NSV660で追加)		*/
/*				: 	   14(PRT_CWAYF)	: 新温調(NSV660で追加)				*/
/*				: 	   15(PRT_MVEN_RTU)	: Memobus RTU(NSV670で追加)			*/
/*機		  能: 															*/
/*--------------------------------------------------------------------------*/
/*処  理  概  要: FgwApt.iniのServiceに定義されている、シリアルポートA用の	*/
/*				: 通信サービス(????0)を検索する								*/
/*				: 															*/
/*--------------------------------------------------------------------------*/
/*外  部  変  数: なし						: 								*/
/*				: 							:								*/
/****************************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* *A*	 :	MV	: OSK 大貫	  :02/12/13: 三菱プロコンポートを追加			*/
/*-------:------:-------------:--------:------------------------------------*/
/* *B*	 :		: OSK 山本	  :03/04/16: 温調、メモリリンクの処理を追加		*/
/*-------:------:-------------:--------:------------------------------------*/
/* NSV6	 :		: 清水		  :04/03/17: モデム処理を追加					*/
/*-------:------:-------------:--------:------------------------------------*/
/* NSV66 :		: 中田		  :06/02/15: マルチベンダ対応					*/
/*-------:------:-------------:--------:------------------------------------*/
/* NSV66 :		: 石井		  :06/05/11: 新温調ユニット対応					*/
/*-------:------:-------------:--------:------------------------------------*/
/* NSV66 :		: 石井		  :06/06/19: 三菱計算機リンク対応				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NSV67 :		: 中田		  :06/08/24: YASKAWA MemobusRTU対応				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NSV70 :		: 佐藤		  :07/06/20: XtraDrive対応						*/
/*-------:------:-------------:--------:------------------------------------*/
/* NSV70D:		: 佐藤		  :07/08/07:三菱Qシリーズ（MCプロトコル）追加	*/
/*-------:------:-------------:--------:------------------------------------*/
/* NSV80 :		: 佐藤		  :07/09/27: Rockwell DF1対応					*/
/****************************************************************************/
short GetSerialA(char *pBuff)
{
	short	i			= 0;
	int		nret		= 0;
	long	lret		= 0;
	char	cRcv[32]	= {0};
	char	pBuf[256]	= {0};
	char	cData[128]	= {0};

	for( i=1 ; i<=FGW_SERVICE ; i++ ){
		lret = GetCsvDat( pBuff, cRcv, i, 0 );
		if (lret) {
			nret = strcmp( cRcv, HLK0 );
			if (!nret) {
				return (PRT_HLK);
			}

			nret = strcmp( cRcv, NTLK0 );
			if (!nret) {
				return (PRT_NTLK1);
			}

			nret = strcmp(cRcv, BCR0);
			if (!nret) {
				return (PRT_BCR);
			}

			nret = strcmp(cRcv, MPRO0);		/*A*/
			if (!nret) {					/*A*/
				return (PRT_MPRO);			/*A*/
			}								/*A*/

			nret = strcmp(cRcv, THERMO0);	/*B*/
			if (!nret) {					/*B*/
				return (PRT_THERMO);		/*B*/
			}								/*B*/

			nret = strcmp(cRcv, MEMLINK0);	/*B*/
			if (!nret) {					/*B*/
				return (PRT_MEMLINK);		/*B*/
			}								/*B*/

			nret = strcmp(cRcv, HSVM0);		/*NSV6*/
			if (!nret) {					/*NSV6*/
				return (PRT_HSVM);			/*NSV6*/
			}								/*NSV6*/

			nret = strcmp(cRcv, MVEN0);		/*NSV660 ﾏﾙﾁﾍﾞﾝﾀﾞ*/
			if (!nret) {					/*NSV660 ﾏﾙﾁﾍﾞﾝﾀﾞ*/
				/// FgwHlk.ini 	CpuType=SI			(ｼｰﾒﾝｽ)
				/// 			CpuType=MIFX		(MELSEC-A)
				/// 			CpuType=MIA			(MELSEC-A)
				/// 			CpuType=GEN_MEMOBUS	(MemobusRTU)
				GetIniData( CmuIni[41], pBuf );
				GetCsvDat( pBuf, cData, 1, 0 );
				SYS_DBG_TRACE("GetSerialA Service[%s] Protcol[%s]\n",cRcv,cData );

				if( cData[0] == 'S' ) {
					return PRT_MVEN_SI;
				// 2006.06.19	[NSV660]三菱計算機リンク対応(MIFX)
				}else if( cData[2] == 'F' ){
					return PRT_MVEN_FX;
				// 2006.08.24	[NSV670]YASKAWA Memobus RTU対応(GEN_MEMOBUS)
				// 2007.01.07	[NSV800]Modbus RTU対応
				}else if( strcmp( cData, CPU_TYPE_GEN_MEMOBUS ) == 0  ){
					return PRT_MVEN_RTU;
				// 2007.06.20	[NSV700]XtraDrive( GEN_CWAYF_XD )
				}else if( strcmp( cData, CPU_TYPE_GEN_CWAYF_XD ) == 0  ){
					return PRT_MVEN_CWAY_XD;
				// 2007.08.07	[NSV700]三菱Qシリーズ（MCプロトコル）( GEN_MIQ_QNA )
				}else if( strcmp( cData, CPU_TYPE_GEN_MIQ_QNA ) == 0 ){
					return PRT_MVEN_MIQ_QNA;
				// 2007.09.27	[NSV800]Rockwell DF1対応( GEN_DF1_・・・ )
				}else if( strncmp( cData, CPU_TYPE_GEN_DF1, strlen( CPU_TYPE_GEN_DF1 ) ) == 0 ){
					// DF1は3機種あるがシステムメニューはひとつのためSLCのものを返しておく
					return PRT_MVEN_DF1_SLC;
				}else{
					return PRT_MI_C24;
				}
			}/*NSV660 ﾏﾙﾁﾍﾞﾝﾀﾞ*/

			// 2006.05.11	[NSV660]新温調ユニット対応
			nret = strcmp( cRcv, CWAYF0 );	/*NSV6*/
			if (!nret) {					/*NSV6*/
				return (PRT_CWAYF);			/*NSV6*/
			}								/*NSV6*/

		}
	}

	return (PRT_NONE);						/*A*/
}


/****************************************************************************/
/*モジュール名称: GetSerialB												*/
/*モジュール番号: X.X.X 													*/
/*モジュール説明: シリアルポートＢ	通信種別番号取得						*/
/*呼 出 し 形 式: short GetSerialB(pBuff)									*/
/*--------------------------------------------------------------------------*/
/*引		  数: char	*pBuff			: 検索対象文字列					*/
/*リ タ ー ン 値: short	0				: サービスなし						*/
/*				: 		2(PRT_NTLK1)	: NTリンク							*/
/*				: 		4(PRT_MPPRO)	: 三菱プロコンポート				*/
/*				: 		5(PRT_BCR)		: バーコードリーダ					*/
/*				: 		6(PRT_THERMO)	: 温調								*/
/*				: 		7(PRT_MEMLINK)	: メモリリンク						*/
/*				: 		8(PRT_HLK)		: 上位リンク						*/
/*				: 		9(PRT_HSVM)		: モデム(NSV6で追加)				*/
/*				: 	   11(PRT_MVEN_SI)	: マルチベンダ(NSV660で追加)		*/
/*				: 	   12(PRT_MVEN_FX)	: マルチベンダ(NSV660で追加)		*/
/*				: 	   13(PRT_MI_C24)	: マルチベンダ(NSV660で追加)		*/
/*				: 	   14(PRT_CWAYF)	: 新温調(NSV660で追加)				*/
/*				: 	   15(PRT_MVEN_RTU)	: Memobus RTU(NSV670で追加)			*/
/*機		  能: 															*/
/*--------------------------------------------------------------------------*/
/*処  理  概  要: FgwApt.iniのServiceに定義されている、シリアルポートA用の	*/
/*				: 通信サービス(????1)を検索する								*/
/*				: 															*/
/*--------------------------------------------------------------------------*/
/*外  部  変  数: なし						: 								*/
/*				: 							:								*/
/****************************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* *A*	 :	MV	: OSK 大貫	  :02/12/13: 三菱プロコンポートを追加			*/
/*-------:------:-------------:--------:------------------------------------*/
/* *B*	 :		: OSK 山本	  :03/04/16:温調、メモリリンクの処理を追加		*/
/*-------:------:-------------:--------:------------------------------------*/
/* NSV6	 :		: 清水		  :04/03/17: モデム処理を追加					*/
/*-------:------:-------------:--------:------------------------------------*/
/* NSV66 :		: 中田		  :06/02/15: マルチベンダ対応					*/
/*-------:------:-------------:--------:------------------------------------*/
/* NSV66 :		: 石井		  :06/05/11: 新温調ユニット対応					*/
/*-------:------:-------------:--------:------------------------------------*/
/* NSV66 :		: 石井		  :06/06/19: 計算機リンク対応					*/
/*-------:------:-------------:--------:------------------------------------*/
/* NSV67 :		: 中田		  :06/08/24: YASKAWA MemobusRTU対応				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NSV70 :		: 佐藤		  :07/06/20: XtraDrive対応						*/
/*-------:------:-------------:--------:------------------------------------*/
/* NSV70D:		: 佐藤		  :07/08/07:三菱Qシリーズ（MCプロトコル）追加	*/
/*-------:------:-------------:--------:------------------------------------*/
/* NSV80 :		: 佐藤		  :07/09/27: Rockwell DF1対応					*/
/****************************************************************************/
short GetSerialB(char *pBuff)
{
	short	i;
	int		nret;
	long	lret;
	char	cRcv[32];
	char	pBuf[256];
	char	cData[128];

	for( i=1 ; i<=FGW_SERVICE ; i++ ){
		lret = GetCsvDat( pBuff, cRcv, i, 0 );
		if ( lret != 0 ){
			nret = strcmp( cRcv, HLK1 );
			if (!nret) {
				return (PRT_HLK);
			}

			nret = strcmp( cRcv, NTLK1 );
			if (!nret) {
				return (PRT_NTLK1);
			}

			nret = strcmp(cRcv, BCR1);
			if (!nret) {
				return (PRT_BCR);
			}

			nret = strcmp(cRcv, MPRO1);		/*A*/
			if (!nret) {					/*A*/
				return (PRT_MPRO);			/*A*/
			}								/*A*/

			nret = strcmp(cRcv, THERMO1);	/*B*/
			if (!nret) {					/*B*/
				return (PRT_THERMO);		/*B*/
			}								/*B*/

			nret = strcmp(cRcv, MEMLINK1);	/*B*/
			if (!nret) {					/*B*/
				return (PRT_MEMLINK);		/*B*/
			}								/*B*/

			nret = strcmp(cRcv, HSVM1);		/*NSV6*/
			if (!nret) {					/*NSV6*/
				return (PRT_HSVM);			/*NSV6*/
			}								/*NSV6*/

			nret = strcmp(cRcv, MVEN1);		/*NSV660 ﾏﾙﾁﾍﾞﾝﾀﾞ*/
			if (!nret) {					/*NSV660 ﾏﾙﾁﾍﾞﾝﾀﾞ*/
				/// FgwHlk.ini 	CpuType=SI			(ｼｰﾒﾝｽ)
				/// 			CpuType=MIFX		(MELSEC-A)
				/// 			CpuType=MIA			(MELSEC-A)
				/// 			CpuType=GEN_MEMOBUS	(MemobusRTU)
				GetIniData( CmuIni[43], pBuf );
				GetCsvDat( pBuf, cData, 1, 0 );
				SYS_DBG_TRACE("GetSerialA Service[%s] Protcol[%s]\n",cRcv,cData );
				
				if( cData[0] == 'S' ) {
					return PRT_MVEN_SI;
				// 2006.06.19	[NSV660]三菱計算機リンク対応(MIFX)
				}else if( cData[2] == 'F' ){
					return PRT_MVEN_FX;
				// 2006.08.24	[NSV670]YASKAWA Memobus RTU対応( GEN_MEMOBUS )
				// 2007.01.07	[NSV800]Modbus RTU対応
				}else if( strcmp( cData, CPU_TYPE_GEN_MEMOBUS ) == 0  ){
					return PRT_MVEN_RTU;
				// 2007.06.20	[NSV700]EXtraDrive( GEN_CWAYF_XD )
				}else if( strcmp( cData, CPU_TYPE_GEN_CWAYF_XD ) == 0  ){
					return PRT_MVEN_CWAY_XD;
				// 2007.08.07	[NSV700]三菱Qシリーズ（MCプロトコル）( GEN_MIQ_QNA )
				}else if( strcmp( cData, CPU_TYPE_GEN_MIQ_QNA ) == 0 ){
					return PRT_MVEN_MIQ_QNA;
				// 2007.09.27	[NSV800]Rockwell DF1対応( GEN_DF1_・・・ )
				}else if( strncmp( cData, CPU_TYPE_GEN_DF1, strlen( CPU_TYPE_GEN_DF1 ) ) == 0 ){
					// DF1は3機種あるがシステムメニューはひとつのためSLCのものを返しておく
					return PRT_MVEN_DF1_SLC;
					
				}else{
					return PRT_MI_C24;
				}
			}								/*NSV660 ﾏﾙﾁﾍﾞﾝﾀﾞ*/

			// 2006.05.11	{NSV660]新温調ユニット対応
			nret = strcmp(cRcv, CWAYF1);	/*NSV6*/
			if (!nret) {					/*NSV6*/
				return (PRT_CWAYF);			/*NSV6*/
			}								/*NSV6*/

		}
	}

	return (PRT_NONE);						/*A*/
}

/*
 *	Ethernetポートの使用する/しないの設定状態を取得する
 */
bool getEthAvailable(){
	char	pBuf[256];

	// FgwApt.iniの[Services]Servicesキーを取得し、「ETN」が含まれればEthernet有効
	GetIniData( CmuIni[0], pBuf );
	return	NULL != strstr( pBuf, FGWETN );
}

/*
 *	EtherNet/IPのする/しないの設定状態を取得する
 */
bool getEtherNetIPAvailable()
{
	char	pBuf[256];

	// FgwApt.iniの[Services]Servicesキーを取得し、「ETN_CIP」が含まれればEtherNet/IP有効
	GetIniData( CmuIni[0], pBuf );
	return	NULL != strstr( pBuf, ETN_CIP );
}
/*
 *	EthernetポートのIPアドレス設定を取得する
 *	EIPルーﾄパスを空白にした場合、自NS内のCIPCOREを指すため、自IPアドレスを得るためのI/Fを追加
 */
void getIPaddress( char* pBuf ){
	if ( pBuf != NULL ){
		// System.iniの[Ethernet]IPAddressキーを取得
		GetIniData( CmuIni[12], pBuf );
	}
}
	
/*****************************************************************************/
/* イーサネット使用有無取得 */
short	GetEthernet( char *pBuff ){
	short	i;
	int		nret;
	long	lret;
	char	cRcv[32];

	for( i=1 ; i<=FGW_SERVICE ; i++ ){
		lret = GetCsvDat( pBuff, cRcv, i, 0 );
		if ( lret != 0 ){
			nret = strcmp( cRcv, FGWETN );
			if ( nret == 0 ) return( 1 );
		}
	}

	return( 0 );

}

/*****************************************************************************/
/* EtherNet/IP使用有無取得 */
short	GetEtherNetIP( char *pBuff ){
	short	i;
	int		nret;
	long	lret;
	char	cRcv[32];

	for( i=1 ; i<=FGW_SERVICE ; i++ ){
		lret = GetCsvDat( pBuff, cRcv, i, 0 );
		if ( lret != 0 ){
			nret = strcmp( cRcv, ETN_CIP );
			if ( nret == 0 ) return( 1 );
		}
	}

	return( 0 );

}

/*****************************************************************************/
/* CLK使用有無取得 2001.08.01 */
short	GetClk( char *pBuff ){
	short	i;
	int		nret;
	long	lret;
	char	cRcv[32];

	for( i=1 ; i<=FGW_SERVICE ; i++ ){
		lret = GetCsvDat( pBuff, cRcv, i, 0 );
		if ( lret != 0 ){
			nret = strcmp( cRcv, CLK );
			if ( nret == 0 ) return( 1 );
		}
	}

	return( 0 );

}


/*****************************************************************************/
/* ＩＰアドレス数値変換 */
// 2008.04.03 修正 kajikawa

void	ChgIP_Str2Num( const char *pcBuff ,short *pnIP ){
	ASSERT(pcBuff != NULL);
	ASSERT(pnIP != NULL);

	short	i, nNo, nPos;
	char 	cBuff[255];
	strcpy( cBuff, pcBuff );

	nNo = nPos = 0;

	for (i=0 ; nNo<4 ; i++) {
		if ( cBuff[i] == '.' ) {
			cBuff[i] = NULL;
			*(pnIP+nNo) = atoi( &cBuff[nPos] );
			if ( *(pnIP+nNo) < 0 ) *(pnIP+nNo) = 0;
			if ( *(pnIP+nNo) > 255 ) *(pnIP+nNo) = 255;
			nPos = i + 1;
			nNo ++;
		}
		else if ( cBuff[i] == NULL ) {
			*(pnIP+nNo) = atoi( &cBuff[nPos] );
			if ( *(pnIP+nNo) < 0 ) *(pnIP+nNo) = 0;
			if ( *(pnIP+nNo) > 255 ) *(pnIP+nNo) = 255;
			break;
		}
	}
}

short ChgIP_Num2Str( char *pBuff ,short *pnIP ){
	ASSERT(pBuff != NULL);
	ASSERT(pnIP != NULL);

	short nRet;
	nRet=1;

	/* IPアドレスが「0.0.0.0」の場合はNULLを設定する 2000.09.05 */
	if ( pnIP[0] == 0 && pnIP[1] == 0 && pnIP[2] == 0 && pnIP[3] == 0 ){
		nRet = 0;
	}
	sprintf( pBuff, "%d.%d.%d.%d", pnIP[0], pnIP[1], pnIP[2], pnIP[3] );
	return nRet;
}
