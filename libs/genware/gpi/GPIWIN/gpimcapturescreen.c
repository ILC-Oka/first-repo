#include <windows.h>
#include <commctrl.h>
#include <genifa.h>
#include "stdio.h"
#include "tchar.h"
#include "resource.h"
#include <direct.h>
#include "gpidefine.h"
#include "gpimenu.h"

/* 外部変数 */
static unsigned long ulCaptureFileNumber = 0;	/* ファイル番号	*/
static TCHAR szCaptureIniPath[_MAX_PATH+1];		/* キャプチャINIファイルフルパス	*/
static TCHAR szCaptureFilePrefix[_MAX_PATH+1];	/* キャプチャファイル接頭文字列		*/
static TCHAR szSaveFolder[_MAX_PATH+1];			/* 保存先のフォルダ名			*/
static TCHAR szSaveFolderFullPath[_MAX_PATH+1];	/* 保存先のフォルダ名(絶対パス) */

static void SetCaptureScreenFilePrefix( LPCTSTR lpszCaptureFilePrefix );
static LPCTSTR GetCaptureScreenPrefix( void );
static void SetCaptureScreenFileNumber( unsigned long ulNumber );
static unsigned long GetCaptureScreenFileNumber( void );
static unsigned long NextCaptureScreenFileNumber( void );
static BOOL GetCaptureScreenFileName( LPTSTR lpszFileName, unsigned int nCount );
static BOOL SetCaptureScreenSaveFolder( LPCTSTR lpszSaveFolder ) ;
static LPCTSTR GetCaptureScreenSaveFolder( void );
static BOOL SetCaptureScreenSaveFolderFullPath( LPCTSTR lpszSaveFolderFullPath );
static LPCTSTR GetCaptureScreenSaveFolderFullPath( void );
static BOOL CaptureCurrentScreen( void );
static BOOL CreatePath(LPCTSTR pathname);
static BOOL InitDialog( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam );
static BOOL OnOK( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam );

LRESULT CALLBACK GPIMCapturScreenSettingDlg( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam )
{
	WORD wmId = 0;
	WORD wmEvent = 0;

	switch( message )
	{
	case WM_INITDIALOG:
		return InitDialog( hDlg,message,wParam,lParam );
		
	case WM_COMMAND:
		wmId    = LOWORD(wParam); 
		wmEvent = HIWORD(wParam); 
		// メニュー選択の解析:
		switch( wmId ) 
		{
//			case IDC_FILEPREFIX_EDIT:
//				if( HIWORD(wParam) == XXXXXX){
//				}
//				return TRUE;
			case IDOK:
				if( OnOK( hDlg, message, wParam, lParam ) == FALSE ){
					return FALSE;
				}	
				EndDialog(hDlg, LOWORD(wParam));
				return TRUE;
			case IDCANCEL:
				EndDialog(hDlg, LOWORD(wParam));
				return TRUE;
		}
		break;
	}
    return FALSE;
}

static BOOL InitDialog( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam )
{
	TCHAR szFileNumber[MAX_FILENUMBER_LENGTH+1];
	HWND hSpin = NULL;

	/* 変数の初期化 */
	memset(szFileNumber,0,sizeof(szFileNumber) );

	/* エディットボックスに設定内容を表示 */

	SetDlgItemText( hDlg, IDC_SAVEFOLDER_EDIT, GetCaptureScreenSaveFolder() );
	SetDlgItemText( hDlg, IDC_FILEPREFIX_EDIT, GetCaptureScreenPrefix() );
	SetDlgItemInt( hDlg, IDC_FILENUMBER_EDIT, GetCaptureScreenFileNumber(), FALSE );

	/* 入力部分の最大文字数を設定 */
	SendMessage( GetDlgItem(hDlg,IDC_SAVEFOLDER_EDIT), EM_LIMITTEXT, (WPARAM)MAX_SAVEFOLDER_LENGTH, 0 );
	SendMessage( GetDlgItem(hDlg,IDC_FILEPREFIX_EDIT), EM_LIMITTEXT, (WPARAM)MAX_FILEPREFIX_LENGTH, 0 );
	_itot(MAX_FILENUMBER,szFileNumber,10);
	SendMessage( GetDlgItem(hDlg,IDC_FILENUMBER_EDIT), EM_LIMITTEXT, (WPARAM)_tcslen( szFileNumber ), 0 );
	
	/* スピンボタンの範囲設定 */
	hSpin = GetDlgItem( hDlg, IDC_FILENUMBER_SPIN );
	SendMessage( hSpin, UDM_SETRANGE32, 0, MAKELONG( MAX_FILENUMBER, MIN_FILENUMBER ));

	return TRUE;
}



int IsFullPath(const TCHAR *str , int IsDriveCheck)
{
	TCHAR drive[_MAX_PATH],dir[_MAX_PATH];
	TCHAR fname[_MAX_PATH],fext[_MAX_PATH];
	TCHAR drivetype[_MAX_PATH];
	TCHAR drvseps[]   = TEXT("/,;*?\"<>|");
	TCHAR seps[]   = TEXT("/:,;*?\"<>|");
	TCHAR *token;
	UINT nRet = 0;
	UINT uiType;

	//	/////////////////////////////////////////////////////////
//	//-1 splitpathしてドライブ名があるかどうか確認する

	if( _tcslen(str) == 0 ){
		nRet =  -1;
	}

	_tsplitpath( str, drive, dir, fname, fext );

	if( _tcslen( drive ) > 0 ){
		_tcscpy( drivetype, drive );
		_tcscat( drivetype, TEXT("\\") );

		uiType = GetDriveType( drivetype );
		switch( uiType ){
			case DRIVE_UNKNOWN:
			case DRIVE_NO_ROOT_DIR:
				nRet =  -1;
				break;
			default:
				break;
		}
	}else{
		nRet =  -1;
	}

	/* ドライブチェック時は、ドライブエラー検出で終了する */
	if( IsDriveCheck && ( nRet == -1 ) ){
		return nRet;
	}

	//////////////////////////////////////////////////////////
	//使用不可能文字を使っていないかどうか確認する


	//-2 使ってはならない文字を使っている
	if( IsDriveCheck ){
		//ドライブチェック時は”：”は除外する
		token = _tcspbrk( drive, drvseps );
	}else{
		token = _tcspbrk( drive, seps );
	}
	if( token != NULL ){
		nRet =  -2;
	}

	token = _tcspbrk( dir, seps );
	if( token != NULL ){
		nRet = -2;
	}

	token = _tcspbrk( fname, seps );
	if( token != NULL ){
		nRet =  -2;
	}

	token = _tcspbrk( fext, seps );
	if( token != NULL ){
		nRet = -2;
	}

	return nRet;
}

static BOOL OnOK( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam )
{
	/* 変数の宣言 */
	unsigned long ulFileNumber = 0;
	_TCHAR szTemp[_MAX_PATH+1];
	TCHAR szResourceString[MAX_MESSAGE_LENGTH+1];
	TCHAR szMessage[MAX_MESSAGE_LENGTH+1];

	int iret;

	/* 変数の初期化 */
	memset( szTemp, 0, sizeof(szTemp) );
	memset( szResourceString, 0, sizeof(szResourceString) );
	memset( szMessage, 0, sizeof(szMessage) );
	

	/* ファイル番号の範囲チェック */
	GetDlgItemText( hDlg, IDC_FILENUMBER_EDIT, szTemp, _MAX_PATH );
	if( GPIMCheckValue( szTemp, MIN_FILENUMBER, MAX_FILENUMBER ) != GPIM_NO_ERROR ){
		/* リソース文字列のロード */
		if( !LoadString( GPIMGetResourceHandle(), IDS_ERR_INVALID_FILENUMBER, szResourceString, MAX_MESSAGE_LENGTH ) ){
			return FALSE;
		}
		_stprintf( szMessage, szResourceString, MIN_FILENUMBER, MAX_FILENUMBER );

		MessageBox( hDlg, szMessage, TITLE, MB_OK | MB_ICONEXCLAMATION );
		SetFocus( GetDlgItem(hDlg,IDC_FILENUMBER_EDIT) );
		return FALSE;
	}
	ulFileNumber = GetDlgItemInt( hDlg, IDC_FILENUMBER_EDIT, NULL, FALSE );

	/* キャプチャファイル保存先の設定内容を取得 */
	GetDlgItemText( hDlg, IDC_SAVEFOLDER_EDIT, szTemp, _MAX_PATH );
	/* フォルダかどうかチェック */
	iret = IsFullPath((LPCTSTR)szTemp , TRUE );
	switch( iret ){
	case -1:
		/* リソース文字列のロード */
		if( !LoadString( GPIMGetResourceHandle(), IDS_FOLDER_ERR2, szResourceString, MAX_MESSAGE_LENGTH ) ){
			return FALSE;
		}
		_stprintf( szMessage, szResourceString );
		MessageBox( hDlg, szMessage, TITLE, MB_OK | MB_ICONEXCLAMATION );
		SetFocus( GetDlgItem(hDlg,IDC_SAVEFOLDER_EDIT) );
		return FALSE;
	case -2:
		/* リソース文字列のロード */
		if( !LoadString( GPIMGetResourceHandle(), IDS_FOLDER_ERR, szResourceString, MAX_MESSAGE_LENGTH ) ){
			return FALSE;
		}
		_stprintf( szMessage, szResourceString );
		MessageBox( hDlg, szMessage, TITLE, MB_OK | MB_ICONEXCLAMATION );
		SetFocus( GetDlgItem(hDlg,IDC_SAVEFOLDER_EDIT) );
		return FALSE;
	default:
		break;
	}

	SetCaptureScreenSaveFolder( szTemp );

	/* キャプチャファイル接頭文字列の設定内容を取得 */
	GetDlgItemText( hDlg, IDC_FILEPREFIX_EDIT, szTemp, _MAX_PATH );
	/* 入力規則チェック */
	iret = IsFullPath((LPCTSTR)szTemp,FALSE);
	switch( iret ){
	case -2:
		/* リソース文字列のロード */
		if( !LoadString( GPIMGetResourceHandle(), IDS_FOLDER_ERR, szResourceString, MAX_MESSAGE_LENGTH ) ){
			return FALSE;
		}
		_stprintf( szMessage, szResourceString );
		MessageBox( hDlg, szMessage, TITLE, MB_OK | MB_ICONEXCLAMATION );
		SetFocus( GetDlgItem(hDlg,IDC_FILEPREFIX_EDIT) );
		return FALSE;
	case -1:
	default:
		break;
	}

	SetCaptureScreenFilePrefix( szTemp );

	/* ファイル番号の設定内容を取得 */
	SetCaptureScreenFileNumber( ulFileNumber );

	return TRUE;
}



BOOL GPIMInitCaptureScreen( void )
{
	TCHAR szTemp[_MAX_PATH+1];
	unsigned long ulFineNumber = 0;
	WIN32_FIND_DATA FindFileData;
	HANDLE  hFind;
	DWORD dLeng;
	
	/* 変数の初期化 */
	memset( szTemp, 0, sizeof(szTemp) );
	memset( szCaptureIniPath, 0, sizeof(szCaptureIniPath) );
	memset( szCaptureFilePrefix, 0, sizeof(szCaptureFilePrefix) );
	memset( szSaveFolder, 0, sizeof(szSaveFolder) );
	memset( szSaveFolderFullPath, 0, sizeof(szSaveFolderFullPath) );
	
	_stprintf( szCaptureIniPath, TEXT("%sGPIMenu.ini"), GPIMGetWorkFolder() );
	hFind = FindFirstFile( szCaptureIniPath, &FindFileData );
	if( (hFind == INVALID_HANDLE_VALUE) || _tcscmp(FindFileData.cFileName,TEXT("GPIMenu.ini")) ){
		_stprintf( szCaptureIniPath, TEXT("%sCapture.ini"), GPIMGetWorkFolder() );
	}

	/* プリフィックスの設定 */
	dLeng = GetPrivateProfileString( SECTION_CAPTURE, KEY_FILEPREFIX, 
							 DEFAULT_FILEPREFIX, szTemp, 
							 MAX_FILEPREFIX_LENGTH, szCaptureIniPath);
	if( dLeng == 0 ){
		_tcscpy( szTemp, TEXT("Capture"));
	}
	SetCaptureScreenFilePrefix(szTemp);

	/* ファイル番号の設定 */
	ulFineNumber = GetPrivateProfileInt( SECTION_CAPTURE, KEY_FILENUMBER, 
												 DEFAULT_FILENUMBER, szCaptureIniPath);
	SetCaptureScreenFileNumber(ulFineNumber);

	/* 保存先の設定 */
	dLeng = GetPrivateProfileString( SECTION_CAPTURE, KEY_SAVEFOLDER, 
							 TEXT(""), szTemp, 
							 MAX_SAVEFOLDER_LENGTH, szCaptureIniPath);
	if( dLeng == 0 ){
		_stprintf( szTemp, TEXT("%sCapture\\"), GPIMGetWorkFolder() );
	}
	
	SetCaptureScreenSaveFolder( szTemp );

	return TRUE;
}

void GPIMExitCaptureScreen( void )
{
	TCHAR szFileNumber[MAX_FILENUMBER_LENGTH+1];
	
	/* 変数の初期化 */
	memset( szFileNumber, 0, sizeof(szFileNumber) );

	memset( szCaptureIniPath, 0, sizeof(szCaptureIniPath) );
	_stprintf( szCaptureIniPath, TEXT("%sGPIMenu.ini"), GPIMGetWorkFolder() );

	WritePrivateProfileString( SECTION_CAPTURE, KEY_FILEPREFIX, GetCaptureScreenPrefix(), szCaptureIniPath );

	_stprintf(szFileNumber,TEXT("%ld"),GetCaptureScreenFileNumber());
	WritePrivateProfileString( SECTION_CAPTURE, KEY_FILENUMBER, szFileNumber,  szCaptureIniPath);
	
	WritePrivateProfileString( SECTION_CAPTURE, KEY_SAVEFOLDER, GetCaptureScreenSaveFolder(),  szCaptureIniPath);
}

static void SetCaptureScreenFilePrefix( LPCTSTR lpszCaptureFilePrefix )
{
	_tcscpy( szCaptureFilePrefix, lpszCaptureFilePrefix);
}

static LPCTSTR GetCaptureScreenPrefix( void )
{
	return szCaptureFilePrefix;
}

static void SetCaptureScreenFileNumber( unsigned long ulNumber )
{
	ulCaptureFileNumber = ulNumber;
}

static unsigned long GetCaptureScreenFileNumber( void )
{
	return ulCaptureFileNumber;
}

static unsigned long NextCaptureScreenFileNumber( void )
{
	++ulCaptureFileNumber;
	if( ulCaptureFileNumber > MAX_FILENUMBER ){
		ulCaptureFileNumber = MIN_FILENUMBER;
	}
	return ulCaptureFileNumber;
}

static BOOL GetCaptureScreenFileName( LPTSTR lpszFileName, unsigned int nCount )
{
	if( _tcslen(szCaptureFilePrefix) + 5 > nCount ){
		return FALSE;
	}

	_stprintf( lpszFileName, TEXT("%s%05d.bmp"), szCaptureFilePrefix, ulCaptureFileNumber );

	return TRUE;
}

static BOOL SetCaptureScreenSaveFolder( LPCTSTR lpszSaveFolder ) 
{
	if( _tcslen(lpszSaveFolder) == 0 ){
		_stprintf( szSaveFolder, TEXT("%s%s"), GPIMGetWorkFolder(), DEFAULT_SAVEFOLDER );
	}else{
		_tcscpy( szSaveFolder, lpszSaveFolder);
	}
	SetCaptureScreenSaveFolderFullPath( szSaveFolder );

	return TRUE;
}

static LPCTSTR GetCaptureScreenSaveFolder( void )
{
	return szSaveFolder;
}

static BOOL SetCaptureScreenSaveFolderFullPath( LPCTSTR lpszSaveFolderFullPath ) 
{
	_tcscpy( szSaveFolderFullPath, lpszSaveFolderFullPath);

	/* 末尾に'\\'がない場合、フォルダとして区別できるよう'\\'追加 */
	if( _tcslen( szSaveFolderFullPath) > 0 
		&& szSaveFolderFullPath[_tcslen( szSaveFolderFullPath)-1] != '\\' ){
		_tcscat( szSaveFolderFullPath, TEXT("\\") ); 
	}

	return TRUE;
}

static LPCTSTR GetCaptureScreenSaveFolderFullPath( void )
{
	return szSaveFolderFullPath;
}

void GPIMCaptureScreen( void )
{
	CaptureCurrentScreen();
	NextCaptureScreenFileNumber();
}

static BOOL CaptureCurrentScreen( void )
{
	int nIndex = 0;
	TCHAR szFilePath[_MAX_PATH+1];
	TCHAR szFileName[_MAX_PATH+1];
	HBITMAP hScreenBitmap = NULL;
	LPBYTE pFrameBuffer = NULL;
    DIBSECTION dibSection;
	LPBITMAPFILEHEADER lpbmFileHeader = NULL;
	LPBITMAPINFO lpbmInfo = NULL;
	LPBYTE lpPixel = NULL;
	LPBYTE lpBuf = NULL;
	HANDLE hFile = NULL;
	DWORD dwSize = 0;
	int nLine = 0;

	/* 変数の初期化 */
	memset( szFilePath, 0, sizeof(szFilePath) );

	/* スクリーンの取得 */
	nIndex = GPIMGetActiveScreenIndex();

	/* フォルダの生成 */
	if( CreatePath( GetCaptureScreenSaveFolderFullPath() ) == FALSE ){
		return FALSE;
	}

	/* ファイル名の生成 */
	GetCaptureScreenFileName( szFileName, _MAX_PATH );
	_stprintf( szFilePath, _TEXT("%s%s"), GetCaptureScreenSaveFolderFullPath(), szFileName );

	/* ビットマップの登録状況確認 */
	hScreenBitmap = (HBITMAP)GPIMGetScreenBitmap( nIndex );
	if( hScreenBitmap == NULL ){
		return FALSE;
	}

	/* ビットマップ情報取得 */
	GetObject(hScreenBitmap, sizeof(DIBSECTION), (LPSTR)&dibSection);
	pFrameBuffer = dibSection.dsBm.bmBits;

	/* メモリ確保 */
	lpBuf=(BYTE*)GlobalAlloc(GPTR,
        sizeof(BITMAPFILEHEADER)+sizeof(BITMAPINFOHEADER)+sizeof(RGBQUAD)*3+dibSection.dsBm.bmWidthBytes*dibSection.dsBm.bmHeight);
	
	/* メモリイメージ用ポインタ設定 */
	lpbmFileHeader=(LPBITMAPFILEHEADER)lpBuf;
	lpbmInfo=(LPBITMAPINFO)((LPBYTE)lpBuf+sizeof(BITMAPFILEHEADER));
	lpPixel=(LPBYTE)lpBuf+sizeof(BITMAPFILEHEADER)+sizeof(BITMAPINFOHEADER)+sizeof(RGBQUAD)*3;
	
	/* ビットマップのヘッダ作成 */
	lpbmFileHeader->bfType='M'*256+'B';
	lpbmFileHeader->bfSize=sizeof(BITMAPFILEHEADER)+sizeof(BITMAPINFOHEADER)+sizeof(RGBQUAD)*3+dibSection.dsBm.bmWidthBytes*dibSection.dsBm.bmHeight;
	lpbmFileHeader->bfOffBits=sizeof(BITMAPFILEHEADER)+sizeof(BITMAPINFOHEADER)+sizeof(RGBQUAD)*3;
	lpbmInfo->bmiHeader.biSize=sizeof(BITMAPINFOHEADER);
	lpbmInfo->bmiHeader.biWidth=dibSection.dsBm.bmWidth;
	lpbmInfo->bmiHeader.biHeight=dibSection.dsBm.bmHeight;
	lpbmInfo->bmiHeader.biPlanes=dibSection.dsBm.bmPlanes;
	lpbmInfo->bmiHeader.biBitCount=dibSection.dsBm.bmBitsPixel;
	if( dibSection.dsBm.bmBitsPixel == 24 ){
		lpbmInfo->bmiHeader.biCompression = BI_RGB;
	}else{
		lpbmInfo->bmiHeader.biCompression = BI_BITFIELDS;
		memcpy( &lpbmInfo->bmiColors[0], &dibSection.dsBitfields[0], sizeof(RGBQUAD));
		memcpy( &lpbmInfo->bmiColors[1], &dibSection.dsBitfields[1], sizeof(RGBQUAD));
		memcpy( &lpbmInfo->bmiColors[2], &dibSection.dsBitfields[2], sizeof(RGBQUAD));
	}
	
	/* ピクセル情報をコピー */
	for( nLine = 0; nLine < dibSection.dsBm.bmHeight; nLine++ ){
		CopyMemory(&lpPixel[(dibSection.dsBm.bmHeight - 1 - nLine)*dibSection.dsBm.bmWidthBytes],
											&pFrameBuffer[nLine*dibSection.dsBm.bmWidthBytes],
											dibSection.dsBm.bmWidthBytes);
	}
	
	hFile=CreateFile(szFilePath,GENERIC_WRITE,0,NULL,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL);
	if( hFile ){
		WriteFile(hFile,lpBuf,sizeof(BITMAPFILEHEADER)+sizeof(BITMAPINFO)+dibSection.dsBm.bmWidthBytes*dibSection.dsBm.bmHeight,&dwSize,NULL);
		CloseHandle(hFile);
	}

	/* メモリ開放 */
	GlobalFree(lpBuf);

	return TRUE;
}

static BOOL CreatePath(LPCTSTR pathname)
{
	TCHAR* ptr = NULL;
	TCHAR tmpChar = 0;
    DWORD dwAttr = 0;
    if(pathname == NULL)
    {
        return FALSE;
    }       
    ptr = (TCHAR*)pathname;
	//skip driver
	while( *ptr != 0 )
	{
		if(*ptr == '\\' || *ptr == ':')
		{
			ptr++;
			if(*ptr == '\\')
			{
				ptr++;
				break;
			}
			else
			{
				return FALSE;
			}
		}
		else if(*ptr == '/')
		{
			ptr++;
			if(*ptr == '/')
			{
				ptr++;
				break;
			}
		}
		else
		{
			ptr++;
		}
	}
	if(*ptr == 0)
    {
        return FALSE;
    }
	while(*ptr != 0)
	{
		if(*ptr == '\\' || *ptr == '/')
		{
            DWORD dwAttr;
			tmpChar = *ptr;
			*ptr = 0;
			dwAttr = GetFileAttributes(pathname);
			if(dwAttr == 0xFFFFFFFF || !(dwAttr & FILE_ATTRIBUTE_DIRECTORY))
			{
				if(0 != _tmkdir(pathname))
				{
					*ptr = tmpChar;
					return FALSE;
				}
			}
			*ptr = tmpChar;
		}
		ptr++;
	}
	
	dwAttr = GetFileAttributes(pathname);
	if(dwAttr == 0xFFFFFFFF || !(dwAttr & FILE_ATTRIBUTE_DIRECTORY))
	{
		if(0 != _tmkdir(pathname))
		{
			return FALSE;
		}
	}
	return TRUE;
}
