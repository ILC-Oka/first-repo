// ============================================================================
// @(h) TagCompResult.cpp 		ver 01.00 ( 2008.02.25 kajikawa )

// @(s)
// 本ファイルはシステムメニューの
// ﾀｸﾞ照合結果一覧表示画面の
// ラン用関数を集めたものである。
//
// ============================================================================
// 2008.02.25	新規作成
// ============================================================================

#include "runv3commoninclude.h"
//#include "nsbs.h"
//
//#include <windows.h>
//#include <stdlib.h>
//#include <tchar.h>
//#include "winemu.h"

#include "TagListRead.h"
#include "TagListUse.h"
#include "host.h"
#include "resource.h"
#include "TagCheckCommon.h"

extern COMMON_DATA 	*wincmn;		/* OS-9専用共通データモジュール */

#define		TAGNAME_MAXSIZE_QVGA		18		//QVGAでのタグ名の最大表示数
#define		TAGNAME_MAXSIZE_VGA			40		//VGA/SVGAでのタグ名の最大表示数
#define		HOSTNAME_MAXSIZE			12		//ホスト名は最大表示数


/// [NSV800] 2008/05/21: CB/237 : 全角混じりで桁あふれのズレを回避
static inline int getWidthMultibyteChar( char ucChkChar ){
	return	( wincmn->getnSysLangType() == LANG_JPN || wincmn->getnSysLangType() == LANG_CHN)
		?		/// システム言語が日本語：SJISコードで確認
			( ((0x81 <= ucChkChar) && (ucChkChar < 0xA0)) || (0xE0 <= ucChkChar) )
				? 2		/* 全角 */
				: 1		/* 半角 */
		:	1;	/// システム言語が英語：Multybyte時のLatin1は全て半角扱い
}

// マルチバイト文字を指定文字数に丸める
// 最後の1文字が全角文字の場合はその全角文字は削除する
/// [NSV800] 2008/05/21: CB/237 : 全角混じりで桁あふれのズレを回避
static void shortenMultibyteString( char* txt, int len ){
	int		width;
	int		last_pos = len -1;
	for ( int pos = 0; pos < len; ){
		if ( 0 == txt[pos] ){
			break;
		}

		width = getWidthMultibyteChar( txt[pos] );
		if ( (2 == width) && (pos == last_pos) ){
			txt[pos] = 0x20;
		}

		pos += width;
	}
	txt[len] = 0;
}

void MakTagCompList()
{
	FILE		*fpList, *fpLog;
	char		cHostName[HOSTNAME_MAXSIZE+1]={0};
	char		cTagName[TAGNAME_MAXSIZE_VGA+1]={0};	//TAGNAME_MAXSIZE_QVGA / TAGNAME_MAXSIZE_VGAで大きい方のサイズを設定する。
	char		cErrorMessage[100]={0};
	WCHAR		TErrorMessage[100]={0};
	char		cErrorTotal[100]={0};
	WCHAR		TErrorTotal[100]={0};

	HOST		hostInfo;

	int		nHostID = 0;
	int		nTagID = 0;
	int		nMessageID = 0;
	int		nGeneral = 0;
	int		nAdditional = 0;
	short	nResult = 0;
	int TagErrorCount=0;
	CTagListRead tagList;
	
	fpLog = fopen ( MAKE_TAGCOMP_PATH_TFNAME, "r" );
	if ( fpLog == NULL ) return;

	fpList = fopen ( MAKE_TAGCOMP_PATH_FNAME, "w" );
	if ( fpList == NULL ) return;
	
	while(1){
		if( fscanf( fpLog, "%d,%d,%d,%d,%d", &nHostID, &nTagID, &nMessageID, &nGeneral, &nAdditional ) == EOF ){
			break;
		}

		if( nMessageID == TOO_MANY_TAGS ){
			LoadString( 0, IDS_EIPCOM_COMP_ERR_TOOMANYTAGS, TErrorMessage, sizeof( TErrorMessage ) );
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, TErrorMessage,
							-1, (LPSTR)cErrorMessage, sizeof( cErrorMessage ), NULL, NULL);
			fprintf( fpList, "%s\n", cErrorMessage );
			break;
		}

		if( nMessageID == TAG_NOT_SUPPORT ){
			LoadString( 0, IDS_EIPCOM_COMP_ERR_NOT_SUPPORT, TErrorMessage, sizeof( TErrorMessage ) );
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, TErrorMessage,
							-1, (LPSTR)cErrorMessage, sizeof( cErrorMessage ), NULL, NULL);
			fprintf( fpList, "%s\n", cErrorMessage );
			break;
		}
		
		if( nMessageID == NO_TAG_PROJECT ){
			LoadString( 0, IDS_EIPCOM_PROJECT_ERR, TErrorMessage, sizeof( TErrorMessage ) );
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, TErrorMessage,
							-1, (LPSTR)cErrorMessage, sizeof( cErrorMessage ), NULL, NULL);
			fprintf( fpList, "%s\n", cErrorMessage );
			break;
		}

		if(TagErrorCount >= ERRROTAGCOMP_LOGSIZE){
			break;
		}

		if( nHostID == IGNORE_TAG ){
			continue;
		}
		
		///ﾎｽﾄ情報を取得する.取得に失敗した場合は｢FALSE｣をｾｯﾄする
		nResult = ( short )ExtGetHostName( ( WORD )nHostID, &hostInfo );
		if( nResult ){
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, hostInfo.szHostName, -1, cHostName, HOSTNAME_MAXSIZE, NULL, NULL);
		}else{
			strcpy( cHostName, "[???]" );
		}
		
		/// [NSV800] 2008/05/21: CB/237 : 全角混じりで桁あふれのズレを回避
		int	nTagNameLen = ( wincmn->getcResolution() == 'Q' ) ? TAGNAME_MAXSIZE_QVGA : TAGNAME_MAXSIZE_VGA;
	
		if( nTagID != IGNORE_TAG ){	//ﾀｸﾞ名を取得する。通信エラーのIDの場合はﾀｸﾞ名を空白にする
			WCHAR	wcTagName[TAGNAME_MAXSIZE_VGA+1]={0};	//TAGNAME_MAXSIZE_QVGA / TAGNAME_MAXSIZE_VGAで大きい方のサイズを設定する。
			tagList.FindTag( nHostID, nTagID, 0, wcTagName, nTagNameLen, false );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, wcTagName,-1, (LPSTR)cTagName, nTagNameLen, NULL, NULL);
		}else{
			strcpy( cTagName, "" );
		}

		/// [NSV800] 2008/05/21: CB/237 : 全角混じりで桁あふれのズレを回避
		shortenMultibyteString( cTagName, nTagNameLen );

		switch( nMessageID ){
		case NO_TAG:
			LoadString( 0, IDS_EIPCOM_COMP_ERR1, TErrorMessage, sizeof( TErrorMessage ) );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, TErrorMessage,
							-1, (LPSTR)cErrorMessage, sizeof( cErrorMessage ), NULL, NULL);
			break;
		case DIFF_DATA_TYPE:
			LoadString( 0, IDS_EIPCOM_COMP_ERR2, TErrorMessage, sizeof( TErrorMessage ) );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, TErrorMessage,
							-1, (LPSTR)cErrorMessage, sizeof( cErrorMessage ), NULL, NULL);
			break;
		case DIFF_ARRAY_SIZE:
			LoadString( 0, IDS_EIPCOM_COMP_ERR3, TErrorMessage, sizeof( TErrorMessage ) );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, TErrorMessage,
							-1, (LPSTR)cErrorMessage, sizeof( cErrorMessage ), NULL, NULL);
			break;
		case TAG_COMM_ERROR:
			LoadString( 0, IDS_EIPCOM_COMP_ERR4, TErrorMessage, sizeof( TErrorMessage ) );
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, TErrorMessage,
							-1, (LPSTR)cErrorMessage, sizeof( cErrorMessage ), NULL, NULL);
			break;
		case DIFF_STRING_SIZE:
			LoadString( 0, IDS_EIPCOM_COMP_ERR5, TErrorMessage, sizeof( TErrorMessage ) );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, TErrorMessage,
							-1, (LPSTR)cErrorMessage, sizeof( cErrorMessage ), NULL, NULL);
			break;
		}

		/* QVGAの場合は短いフォーマットにする */
		if( wincmn->getcResolution() == 'Q' ){
			fprintf( fpList, "%-12s %-18s %-3s\n", cHostName, cTagName, cErrorMessage );
		} else {
			fprintf( fpList, "%-12s %-40s %-22s\n", cHostName, cTagName, cErrorMessage );
		}
		
		if( nMessageID == TAG_COMM_ERROR && nGeneral != 0x00 ){
			if( wincmn->getcResolution() == 'Q' ){
				fprintf( fpList, "Gen = 0x%02X, Add = 0x%02X %04X\n", nGeneral, (nAdditional&0x00FF0000)>>16, (nAdditional&0x0000FFFF) );
			}else{
				fprintf( fpList, "General = 0x%02X, Additional = 0x%02X %04X\n", nGeneral, (nAdditional&0x00FF0000)>>16, (nAdditional&0x0000FFFF) );
			}
		}
		 
		TagErrorCount++;//不一致総件数のカウント ＊要修正＊
	}

	if(  nMessageID == NO_TAG
	  || nMessageID == DIFF_DATA_TYPE
	  || nMessageID == DIFF_ARRAY_SIZE
	  || nMessageID == DIFF_STRING_SIZE ){
		CTagListUse tagListUse;
		int nErrorTagNum;
		tagListUse.GetErrorTagNum( nHostID, nErrorTagNum );
		LoadString( 0, IDS_EIPCOM_COMP_ERRT, TErrorTotal, sizeof( TErrorTotal ) );
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, TErrorTotal,
					-1, (LPSTR)cErrorTotal, sizeof( cErrorTotal ), NULL, NULL);
		fprintf( fpList, "%s%d\n",cErrorTotal, nErrorTagNum );
	}
	
	fclose( fpList );
	fclose( fpLog );
}
