// ============================================================================
// @(h) AlmMesBox.cpp

//	
//	アラームメッセージ全体表示用のメッセージボックス表示関数
//	

#include "partscommoninclude.h"
#include "StructAlmHist.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


// ==========================================================================
//	変数宣言
// ==========================================================================
#ifdef _LINUX
extern COMMON_DATA 		*wincmn;			// OS-9専用共通データモジュール
#endif /*LINUX*/

/**
* アラームメッセージを取得してメッセージボックスに表示する\n
* 機種を取得して必要に応じて文字列を改行する
*
* @param	void	*pHandle \n
*			I : 部品ハンドル
* @param	short	nIndex \n
*			I : メッセージのインデックス番号
*
* @return	なし \n
*
* @note		NSV62:新規作成
*/
void DrawAlmMesBox( 
		void			*pHandle,
		short			nIndex
){
	int		i,j,count,lines;
	short	CR_CNT;
	WORD	wLangNum;
	TCHAR	szTit[256];
	TCHAR	szTemp[256];
	WCHAR	szSrc[256];
	WCHAR	szDst[512];
	short	nSysLang;

	if( pHandle==NULL ){ return; }

/////////////////////////////////////////////////////////////////////
// システム言語の設定
#ifdef _LINUX
	nSysLang = wincmn->getnSysLangType();
#else
	IPSSLoadString( pHandle, IDS_SYS_LANG, szTemp );
	if( szTemp[0] == 'J' ){	/* J=日本語、E=英語、他=英語 */
		nSysLang = 0;
  	}else{
		nSysLang = 1;
	}
#endif
/////////////////////////////////////////////////////////////////////
// １行の最大文字数を解像度別に設定 (QVAGかそれ以外か) 
#ifdef _LINUX
	if( wincmn->getcResolution() == 'Q' ){
		CR_CNT = CNT_MESBOX_CR_QVGA;
	}else{
		CR_CNT = CNT_MESBOX_CR_VGA;
	}
#else
	CR_CNT = CNT_MESBOX_CR_VGA;
#endif
/////////////////////////////////////////////////////////////////////

	/* 銘板番号からメッセージを取得する */
	wLangNum = IPSSGetCurrentLanguage( pHandle );
#ifdef UNICODE
	IPSSGetAlarmString( pHandle, nIndex, wLangNum, szSrc );
#else
	IPSSGetAlarmString( pHandle, nIndex, wLangNum, szTemp );
	MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,szTemp,-1,szSrc,sizeof(szSrc)/sizeof(WCHAR));
#endif

	/* 長い文字列の場合は改行コードを埋め込む */
	count = lines = j = 0;
	for( i=0 ; szSrc[i] != 0x00 ; i++ ){
		/* 改行コードがあったら文字カウンタをクリア */
		if( szSrc[i] == 0x0D ){
			lines ++;								/* 行数をカウントアップ             */
			count = 0;								/* 半角の場合のバイト数クリア       */
			if ( szSrc[i+1] == 0x0A ){				/* 0x0A飛ばし                       */
				i++;
			}
			continue;
		}

		/* Latin1コードを考慮する */
		if ( (szSrc[i] == 0xF8F0) ||
			 ((szSrc[i] >= 0xFF61) && (szSrc[i] <= 0xFF9F)) ){	/* 半角ｶﾀｶﾅ */
			count++;	/* 半角 */
		}
		/* システム言語により範囲が異なる */
		else{
			if ( nSysLang == 0 ){	/*** 日本語 ***/
				/* FontDataに半角しか無いものは半角とする */
				if ((szSrc[i] <  0x00A0) ){							/* 半角データ*/
#ifdef __FONT_CHECK__ /* NSV4では修正しないが将来対応するかもしれない */
					(szSrc[i] == 0x00B4) || (szSrc[i] == 0x00A8)  ||	/* [´],[¨] */
					(szSrc[i] == 0x00B1) || (szSrc[i] == 0x00D7)  ||	/* [±],[×] */
					(szSrc[i] == 0x00F7) || (szSrc[i] == 0x00B0)  ||	/* [÷],[°] */
		 			(szSrc[i] == 0x00A7) ){								/* [§] */
#endif
					count++;	/* 半角 */
				} else {
					count+=2;	/* 全角 */
				}
			} else {				/*** 英語 ***/
				/* APT20-289 システム言語が英語でSJISコードがあるとずれる 2002.02.05 T.Shimizu */
				if ( szSrc[i] <= 0x00FF ){	/* Latin1は半角 */
					count++;
				} else {
					count+=2;				/* 全角文字 */
				}
			}
		}

		/* 変換結果格納先にコピー */
		szDst[j] = szSrc[i];
		j++;
		/* 改行文字数を超えていたら改行コードを追加する */
		if( count >= CR_CNT ){
			szDst[j] = 0x0D;
			j++;
			lines ++;						/* 行数をカウントアップ             */
			count = 0;						/* 半角の場合のバイト数クリア       */
		}
	}

	/* メッセージボックスにアラームメッセージを表示 */
	szDst[j] = 0x00;
	IPSSLoadString( pHandle, IDS_APPNAME, szTit );
#ifdef UNICODE
	IPSSMessageBox( pHandle, szDst, szTit, MB_OK );
#else
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szDst, -1, szTemp, 256, NULL, NULL);
	IPSSMessageBox( pHandle, szTemp, szTit, MB_OK );
#endif

	return;
}
