// ============================================================================
// @(h) CMNDLINE.cpp

//	
//	コマンドラインの解析
//	

#ifdef _OS9000 //機能制限[植田]

/* XXX */
#include "IPSSCommonInclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif



// MODULE   : PNLCommandLine
// ABSTRACT : コマンドラインの解析
// FUNCTION : 
// NOTE     : 
// RETURN   : 
// CREATE   : 98-09-17    普家浩文
// UPDATE   : none
void WINAPI PNLCommandLine(PPANEL_RUN_GLOBAL pprgGlobal, LPTSTR pszCmd)
{
#ifndef _WIN32_WCE
#ifdef _DEBUG
	FILE *fp;
	char sz[256];
#ifdef _UNICODE
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, 
			pszCmd, -1, sz, sizeof(sz), NULL, NULL);
#else
	strcpy( sz, pszCmd );
#endif
/* XXX */
	fp = fopen("cmd.txt", "wt");
	fprintf(fp, "[%s]", sz);
	fclose(fp);
#endif
#endif
	_TCHAR szTemp[MAX_PATH+3];
	_TCHAR szFile[MAX_PATH+1];
	_TCHAR szFull[MAX_PATH+1];
	_TCHAR szBuf[MAX_PATH+3];
	short i = 0, j, k;	// SAKAUE_2000_07_29 iの初期化
	short mode = 0;
	short nPage;
	WORD wSheet;

#ifndef _WIN32_WCE
	//	まずは起動ディレクトリを取得する
	//	コマンドラインから、実行モジュールフルパスを切り出す

	k = 0;
	if ( pszCmd[0] == '"' )
	{
		i = 1;
//	Ver.1.00A	[インストールディレクトリにスペースがあるとき]
		k = 1;
	}
	else
	{
		i = 0;
	}
	for ( j = 0 ; j < MAX_PATH+2 ; j++, i++ )
	{
		szTemp[j] = pszCmd[i];
		if ( pszCmd[i] == '\0' )
		{
			szTemp[j] = '\0';
			break;
		}
//	Ver.1.00A	[インストールディレクトリにスペースがあるとき]
		if ( pszCmd[i] == '"' || ( k == 0 && pszCmd[i] == ' ' ) )
		{
			i++;
			szTemp[j] = '\0';
			break;
		}
	}
	if ( j == MAX_PATH+2 )
		return;									//	1024文字まで
#endif
	
	ASSERT(pprgGlobal != NULL);
	ASSERT(pszCmd != NULL);

	//	システムディレクトリを取得する
#ifdef	_LINUX
	pprgGlobal->setsystemdirectory(0, '\0');			// ｼｽﾃﾑはﾌｧｲﾙｼｽﾃﾑ上にない
#else //_OS9000

#ifdef _WIN32_WCE
	GetModuleFileName( pprgGlobal->getpanelinstance(), szFull, _MAX_PATH );
	pprgGlobal->setdebugmode(1);
#else
	//	NTでコマンドラインから起動すると、フルパスがセットされないので、ここで取得 
	GetFullPathName(szTemp, MAX_PATH, szFull, NULL);
#endif
	PNLSplitProjectPath(pprgGlobal->getsystemdirectory(), szFile, szFull);
#endif//_OS9000
	
	for ( ; ; )
	{
		if ( pszCmd[i] == '\0' )
			return;								//	引き数なし
		//	次の引き数の頭だし
		for ( k = 0 ; ; i++ )
		{
			if ( pszCmd[i] == '"' )
			{
				k = 1;
				i++;
				break;								//	次の引き数
			}
			if ( pszCmd[i] == ' ' )
			{
				if ( pszCmd[i+1] != '"' )
				{
					i++;
					break;							//	次の引き数
				}
			}
			else
			{
				break;
			}
		}
	
		//	引き数の実態
		for ( j = 0 ; j < MAX_PATH+2 ; i++, j++ )
		{
			szTemp[j] = pszCmd[i];
			if ( k == 1 && pszCmd[i] == '"' )
			{
				//	""による引き数囲み
				i++;
				szTemp[j] = '\0';
					break;
			}
			if ( k == 0 && pszCmd[i] == ' ' )
			{
				//	""による引き数囲みなし
				i++;
				szTemp[j] = '\0';
				break;
			}
			if ( pszCmd[i] == '\0' )
				break;
		}
		if ( j == MAX_PATH+2 )
			return;									//	1024文字まで
		
		//	引き数の解釈
		if ( szTemp[0] == '/' )
		{
			switch(szTemp[1])
			{
				case'p':
				case'P':	//	プロジェクト指定
					pprgGlobal->copydefaultproject(&szTemp[2]);
					break;
				case'd':
				case'D':	//	デバッグモード
					pprgGlobal->setdebugmode(1);
					break;
				case'v':
				case'V':	//	詳細バージョン表示
					pprgGlobal->setverbosedetail(1);
					break;
				case'w':
				case'W':	//	重複起動許可モード
					pprgGlobal->setmultistart(1);
					break;
				case'f':
				case'F':	//	F10キーをシステムキーとする
					pprgGlobal->setf10issys(0);
					break;
				case'a':
				case'A':	//	アプリケーション名指定
					lstrcpy(szBuf, &szTemp[2]);
					szBuf[APP_NAME_LEN] = '\0';
					lstrcpy(pprgGlobal->getapplicationname(), szBuf);
					break;
				case't':
				case'T':	//	テストモード
#ifndef _LINUX
					pprgGlobal->settestmode(1);
					if(szTemp[2]>=_T('0') && szTemp[2]<=_T('9')){
						_stscanf(&szTemp[2],_T("%d"),&nPage);
						pprgGlobal->setinitpage(nPage + 1);
					}
#endif /* _OS9000*/
					break;

//	Ver.1.00A	[ラジオボタンで通信デバイスはタイムラグがあり2つONしてしまう]
//				[これは旧モードに戻すスイッチ]
				case'r':
				case'R':	//	ラジオボタンのOFFはOFFしない()
					pprgGlobal->setradiooff(1);
					break;
#ifdef _WIN32_WCE
				case'e':
				case 'E':
					lstrcpy(pprgGlobal->getsystemdirectory(), &szTemp[2]);
					break;
#endif
				case 'c':
				case 'C':
					pprgGlobal->setchangesamepage(1);
					break;		
				case 'm':
				case 'M':
					pprgGlobal->setmessagevalid(1);
					if( pprgGlobal->getsheetorg() != 0 )
						pprgGlobal->setsheetorg(0);
					break;
#ifndef _LINUX
				case 's':
				case 'S':
					if( pprgGlobal->getmessagevalid() == 0 ){
						if(szTemp[2]>=_T('0') && szTemp[2]<=_T('9')){
							_stscanf(&szTemp[2],_T("%u"),&wSheet);
							if( wSheet >= 0 && wSheet < 32 )
								pprgGlobal->setsheetorg(
									pprgGlobal->getsheetorg() | ( 0x1 << wSheet ));
						}else{
							pprgGlobal->setsheetorg(0xFFFFFFFF);
						}
					}
					break;
				case '1':
					pprgGlobal->nDebug1 = 1;
					break;
				case '2':
					pprgGlobal->nDebug2 = 1;
					break;
				case '3':
					pprgGlobal->nDebug3 = 1;
					break;
				case '4':
					pprgGlobal->nDebug4 = 1;
					break;
				case '5':
					pprgGlobal->setdebug5(1);
					break;
				case '6':
					pprgGlobal->nDebug6 = 1;
					break;
#endif /* _OS9000*/
			}
		}
		
		if ( pszCmd[i] == '\0' )
			return;									//	引き数終わり
	}
}

#endif
