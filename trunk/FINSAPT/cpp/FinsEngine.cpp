/*	FINS-APT for OS-9
//
//	FileName	:	FinsEngine.cpp
//	Purpose		:	ファイル種別検索エンジン
//	Note		:	与えられたファイル名から、ファイル種別を割り出す。
//	History		:
//	No.		Ver.	Date			Author			Comment
//	001		1.0		01/06/21		平久井 靖(F-BSC)
*/


//	include files
#include	<stdio.h>
#include	<stdlib.h>
#include	<string.h>


//	defien
#define	MAX_FILENAME_LEN		42				//	ファイル名最大長

#define	APT_OS9					0x10			//	OS-9
#define	APT_OS9ADD				0x20			//	OS-9差分
#define	APT_RUN					0x30			//	run
#define	APT_ETC					0x40			//	etc
#define	APT_FGW					0x50			//	FINSGATEWAY用
#define	APT_FONT				0x60			//	フォント
#define	APT_OTHER				0x99			//	その他のプログラム用
#define	APT_CRTPRG				0xA0			//	表示プログラム
#define	APT_CRTPRG2				0xA1			//	表示プログラム(/fr2）
#define	APT_PROFILE				0xA2			//	表示プログラム(INIファイル）
#define	APT_CF					0xB0			//	CF内ファイル
#define	APT_CF_LOG				0xB1			//	CF内ファイル(ロギングデータ)
#define	APT_CF_CAP				0xB2			//	CF内ファイル(キャプチャデータ)
#define	APT_NON					0xFF			//	ファイル種別なし(テーブル終了コード)


//	プロトタイプ宣言
char	AptSysFileKindSearch(char *);


//	構造体宣言
#pragma pack(push,1)
typedef struct _APtFileKndTbl{
	char	bFileKind;							//	ファイル種別
	char	bFileName[MAX_FILENAME_LEN + 1];	//	ファイル名
	char	bRsv[4];							//	予備
} APtFileKndTbl;
#pragma pack(pop)


//	ファイル種別テーブル
static	APtFileKndTbl	AptFileNameKindTbl[]={
						{ APT_OS9, "APTVMOD", 0x00 },
						{ APT_OS9, "COPY2", 0x00 },
						{ APT_OS9, "DATE", 0x00 },
						{ APT_OS9, "Dip00000001.bat", 0x00 },
						{ APT_OS9, "Dip00000010.bat", 0x00 },
						{ APT_OS9, "Dip00000100.bat", 0x00 },
						{ APT_OS9, "Dip00001000.bat", 0x00 },
						{ APT_OS9, "Dip00010001.bat", 0x00 },
						{ APT_OS9, "Dip00010010.bat", 0x00 },
						{ APT_OS9, "Dip00010100.bat", 0x00 },
						{ APT_OS9, "Dip00011000.bat", 0x00 },
						{ APT_OS9, "Dip00100000.bat", 0x00 },
						{ APT_OS9, "HELLOBMP", 0x00 },
						{ APT_OS9, "LED_CHK3", 0x00 },
						{ APT_OS9, "LED_Ctrl", 0x00 },
						{ APT_OS9, "LINK", 0x00 },
						{ APT_OS9, "MACCHK", 0x00 },
						{ APT_OS9, "PANEL_01", 0x00 },
						{ APT_OS9, "panel_01", 0x00 },
						{ APT_OS9, "SRAM_CHK", 0x00 },
						{ APT_OS9, "aptextintproglist", 0x00 },
						{ APT_OS9, "exttest", 0x00 },
						{ APT_OS9, "hellojview", 0x00 },
						{ APT_OS9, "ns7mod1", 0x00 },
						{ APT_OS9, "reset", 0x00 },
						{ APT_OS9, "smalls", 0x00 },
						{ APT_OS9, "startup.bat", 0x00 },
						{ APT_OS9, "syschk", 0x00 },
						{ APT_OS9, "version", 0x00 },

						{ APT_OS9ADD, "", 0x00 },

						{ APT_RUN, "ACAN.VEC", 0x00 },
						{ APT_RUN, "ASEL.VEC", 0x00 },
						{ APT_RUN, "CONF.VEC", 0x00 },
						{ APT_RUN, "DATALOG.CFG", 0x00 },
						{ APT_RUN, "DEL.VEC", 0x00 },
						{ APT_RUN, "HIGHP.VEC", 0x00 },
						{ APT_RUN, "HIGHT.VEC", 0x00 },
						{ APT_RUN, "LOWP.VEC", 0x00 },
						{ APT_RUN, "LOWT.VEC", 0x00 },
						{ APT_RUN, "MesIco_E.vec", 0x00 },
						{ APT_RUN, "MesIco_I.vec", 0x00 },
						{ APT_RUN, "MesIco_Q.vec", 0x00 },
						{ APT_RUN, "MesIco_S.vec", 0x00 },
						{ APT_RUN, "NEW.VEC", 0x00 },
						{ APT_RUN, "OLD.VEC", 0x00 },
						{ APT_RUN, "PnlpgFA1.IPW", 0x00 },
						{ APT_RUN, "PnlpgFA2.IPW", 0x00 },
						{ APT_RUN, "PnlpgFA3.IPW", 0x00 },
						{ APT_RUN, "PnlpgFA4.IPW", 0x00 },
						{ APT_RUN, "PnlpgFA5.IPW", 0x00 },
						{ APT_RUN, "PnlpgFA6.IPW", 0x00 },
						{ APT_RUN, "PnlpgFA7.IPW", 0x00 },
						{ APT_RUN, "PnlpgFA8.IPW", 0x00 },
						{ APT_RUN, "PnlpgFA9.IPW", 0x00 },
						{ APT_RUN, "PnlpgFAB.IPW", 0x00 },
						{ APT_RUN, "PnlpgFAC.IPW", 0x00 },
						{ APT_RUN, "PnlpgFAD.IPW", 0x00 },
						{ APT_RUN, "PnlpgFAE.IPW", 0x00 },
						{ APT_RUN, "PnlpgFAF.IPW", 0x00 },
						{ APT_RUN, "PnlpgFB0.IPW", 0x00 },
						{ APT_RUN, "PnlpgFB1.IPW", 0x00 },
						{ APT_RUN, "PnlpgFB2.IPW", 0x00 },
						{ APT_RUN, "PnlpgFB5.IPW", 0x00 },
						{ APT_RUN, "PnlpgFB6.IPW", 0x00 },
						{ APT_RUN, "PnlpgFB9.IPW", 0x00 },
						{ APT_RUN, "PnlpgFBA.IPW", 0x00 },
						{ APT_RUN, "PnlpgFBB.IPW", 0x00 },
						{ APT_RUN, "PnlpgFBC.IPW", 0x00 },
						{ APT_RUN, "PnlpgFBF.IPW", 0x00 },
						{ APT_RUN, "PnlpgFC0.IPW", 0x00 },
						{ APT_RUN, "PnlpgFC1.IPW", 0x00 },
						{ APT_RUN, "PnlpgFC2.IPW", 0x00 },
						{ APT_RUN, "PnlpgFC5.IPW", 0x00 },
						{ APT_RUN, "PnlpgFD2.IPW", 0x00 },
						{ APT_RUN, "PnlpgFD3.IPW", 0x00 },
						{ APT_RUN, "PnlpgFD4.IPW", 0x00 },
						{ APT_RUN, "PnlpgFD5.IPW", 0x00 },
						{ APT_RUN, "PnlpgFD6.IPW", 0x00 },
						{ APT_RUN, "PnlpgFD7.IPW", 0x00 },
						{ APT_RUN, "PnlpgFD8.IPW", 0x00 },
						{ APT_RUN, "PnlpgFD9.IPW", 0x00 },
						{ APT_RUN, "PnlpgFDA.IPW", 0x00 },
						{ APT_RUN, "PnlpgFDB.IPW", 0x00 },
						{ APT_RUN, "PnlpgFDC.IPW", 0x00 },
						{ APT_RUN, "PnlpgFDD.IPW", 0x00 },
						{ APT_RUN, "PnlpgFDE.IPW", 0x00 },
						{ APT_RUN, "PnlpgFDF.IPW", 0x00 },
						{ APT_RUN, "PnlpgFE0.IPW", 0x00 },
						{ APT_RUN, "PnlpgFE1.IPW", 0x00 },
						{ APT_RUN, "PnlpgFE2.IPW", 0x00 },
						{ APT_RUN, "PnlpgFE3.IPW", 0x00 },
						{ APT_RUN, "PnlpgFE4.IPW", 0x00 },
						{ APT_RUN, "PnlpgFE5.IPW", 0x00 },
						{ APT_RUN, "PnlpgFE6.IPW", 0x00 },
						{ APT_RUN, "PnlpgFE7.IPW", 0x00 },
						{ APT_RUN, "PnlpgFE8.IPW", 0x00 },
						{ APT_RUN, "PnlpgFE9.IPW", 0x00 },
						{ APT_RUN, "PnlpgFEA.IPW", 0x00 },
						{ APT_RUN, "PnlpgFEB.IPW", 0x00 },
						{ APT_RUN, "PnlpgFEC.IPW", 0x00 },
						{ APT_RUN, "PnlpgFED.IPW", 0x00 },
						{ APT_RUN, "PnlpgFEE.IPW", 0x00 },
						{ APT_RUN, "PnlpgFEF.IPW", 0x00 },
						{ APT_RUN, "PnlpgFF0.IPW", 0x00 },
						{ APT_RUN, "PnlpgFF1.IPW", 0x00 },
						{ APT_RUN, "Project.IPP", 0x00 },
						{ APT_RUN, "runs", 0x00 },
						{ APT_RUN, "selecttype.VEC", 0x00 },

						{ APT_ETC, "Barcode.ini", 0x00 },
						{ APT_ETC, "ETN.INI", 0x00 },
						{ APT_ETC, "FgwAPT.ini", 0x00 },
						{ APT_ETC, "FgwAPTRut.ini", 0x00 },
						{ APT_ETC, "FgwNtlk.ini", 0x00 },
						{ APT_ETC, "NTLKCNVT.DAT", 0x00 },
						{ APT_ETC, "NtlPrtTbl.ini", 0x00 },
						{ APT_ETC, "System.ini", 0x00 },

						{ APT_FGW, "fgws", 0x00 },

						{ APT_FONT, "fonts", 0x00 },

						{ APT_OTHER, "NSTrans.ini", 0x00 },

						{ APT_NON, "", 0x00 }
						};


//-------------------------------------------------------
//	@@@
//	関数名		：	char	AptSysFileKindSearch()
//	機能		：	ファイル種別検索エンジン
//	引数		：	ファイル名
//	戻り値		：	正常：0x10～0xC0
//				：	異常：0xFF(該当ファイル種別なし)
//	解説		：	ファイル名文字列をキーとしてファイル種別
//				：	テーブルを検索し、該当するファイル種別を
//				：	返す。
//-------------------------------------------------------
char	AptSysFileKindSearch(
		char	*pFileName)
{
	int		iCmpRet;							//	比較結果
	int		iCnt = 0;							//	ループカウンタ


	//	テーブルの最後まで検索
	while( AptFileNameKindTbl[iCnt].bFileKind != APT_NON ) {
		//	ファイル名比較
		iCmpRet = strcmp( AptFileNameKindTbl[iCnt].bFileName, pFileName );
		if ( !(iCmpRet) ) {
			break;								//	ファイル名一致
		}
		iCnt++;
	}

	//	ファイル種別を返す
	printf("1.11.1 : File Name = %s\n", pFileName);
	printf("1.11.1 : File Kind = 0x%02X\n", AptFileNameKindTbl[iCnt].bFileKind);
	return( AptFileNameKindTbl[iCnt].bFileKind );
}
