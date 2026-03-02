#ifdef NB_V1
#include <cstdint>
#endif
#include "IPSSCommonInclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#ifdef _LINUX		//[NSV3 Porting]: for planio #208 and #209 : TBD
int	WideCharToMultiByte2(UINT	CodePage,
						DWORD	dwFlags,
						LPCWSTR	lpWideCharStr,
						int		cchWideChar,
						LPSTR	lpMultiByteStr,
						int		cchMultiByte,
						LPCSTR	lpDefaultChar,
						LPBOOL	lpUsedDefaultChar)
{
	int		nBytes = 0;
	int		i;						// ���[�v�J�E���^
	LPSTR	lpMB = lpMultiByteStr;
	LPCWSTR	lpWC = lpWideCharStr;
	wchar_t	wctTemp;
	USHORT	usHigh;
	USHORT	usLow;
	WORD	wTemp;

	ASSERT(lpWC != NULL);

	if( cchWideChar < 0 ) {
		for( ; *lpWC != '\0'; lpWC++ ) {
			/// MultiByte�������̊m�F
			if( (nBytes+(sizeof(CHAR)*2)) > cchMultiByte ) {
				break;
			}
			///
			usHigh = ((*lpWC)>>8)&0xFF;
			usLow  = ((*lpWC)   )&0xFF;

			/// ���p�p���R�[�h�̂�
			if ( (usHigh==0) ){
				wTemp = usLow;
			} else {
				wTemp = 0x00;
			}
			if ( wTemp < 0xFF ){
				*lpMB++ = (BYTE)wTemp;
				nBytes += 1;
			}
			else{
				*lpMB++ = *((LPSTR)&wTemp+0);
				*lpMB++ = *((LPSTR)&wTemp+1);
				nBytes += 2;
			}

		}
		/// �I�[(�k��)�����̕t��
		if( (nBytes+1) <= cchMultiByte ) { /* [+1]��NULL�R�[�h�ݒ蕪 */
			*lpMB = '\0';
			// [SAKAUE_2000_10_02]
			// [�����񒷂������̏ꍇ�͂����1�o�C�g�k����t������]
			if( (nBytes%2) == 0 && (nBytes+2) <= cchMultiByte ) { /* [+2]��NULL�R�[�h�ݒ蕪 */
				*(lpMB+1) = '\0';
			}
		}
	}
	else/*if( cchWideChar >= 0 )*/{
		for( i = 0; i < cchWideChar && *lpWC != '\0' ; i++ ) {
			/// MultiByte�������̊m�F
			if( (nBytes+1) > cchMultiByte ) {
				break;
			}

			///
			usHigh = ((*lpWC)>>8)&0xFF;
			usLow  = ((*lpWC)   )&0xFF;
			/// ���p�p���R�[�h�̂�
			if ( (usHigh==0) ){
				wTemp = usLow;
			} else {
				wTemp = 0x00;
			}
			if ( wTemp < 0xFF ){
				*lpMB++ = (BYTE)wTemp;
				nBytes += 1;
			}
			else{
				*lpMB++ = *((LPSTR)&wTemp+0);
				*lpMB++ = *((LPSTR)&wTemp+1);
				nBytes += 2;
			}

			lpWC++;
		}
		/// �I�[(�k��)�����̕t��
		if( (nBytes+1) <= cchMultiByte ) {
			*lpMB = '\0';
		}
	}

	return( nBytes );
}


DWORD IPSSGetBmpTrans( TCHAR *pFileName )
{
	int		i,j;
	int		nret;
	TCHAR	szFileNameMem[_MAX_PATH];
	TCHAR	szExt[_MAX_PATH];
	TCHAR	szBMP[8];
	DWORD	dwTrans = 0;

	/* パラメータチェック */
	if( pFileName == NULL ){ return(dwTrans); }
	/* BMPファイルかチェック */
	szExt[0] = 0x00;
	MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)".bmp", 4, szBMP, _MAX_PATH );
	for( i = lstrlen(pFileName) ; i >= 0 ; i-- ){
		if ( pFileName[i] == '.' ){
			lstrcpy(szExt, &pFileName[i] );
			break;
		}
	}
	if( lstrcmpi( szExt,szBMP ) != 0 ){ return(dwTrans); }

	/* キャッシュから透過色を検索する */
	char szFileName[_MAX_PATH]="";
	WideCharToMultiByte2(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pFileName, -1, szFileName, sizeof(szFileName), NULL, NULL);

	/**
		@brief 画像ファイルに設定されている透過色を取得します
		@retval 0xFFFFFFFF 透過色設定なし
		@retval	それ以外   透過色の GFX_RGB 値
	*/
//=================================================================
//[NSV3 Porting]  made changes to get the transparent colors according to BMP file	
//=================================================================
#ifndef _LINUX	
	return img_cache_get_transparent_color ( szFileName );		//[NSV3 Porting] : TBD
	return 0xffffffff;
#else
	extern uint32_t get_transparent_color(const char *filepath);
	return get_transparent_color(szFileName);
#endif/*_LINUX*/
	

}
#endif

void IPSSFlashImageMemory( void )
{
	return ;
}


short IPSSVideoCaption(
	void		*pHandle,		// 部品ハンドル
	WORD		wCmdType,		// コマンドタイプ
	short		nCapMode,		// キャプチャモード
	short		nFileMode,		// ファイル更新（更新／停止）
	TCHAR		*pFileA,		// 領域A (左上 or 分割無し)
	TCHAR		*pFileB,		// 領域B (左下)
	TCHAR		*pFileC,		// 領域C (右上)
	TCHAR		*pFileD )		// 領域D (右下)
{
	return 0;
}

int WINAPI IPSSVideoInputType( 
	void		*pHandle )		// 部品ハンドル
{
	return 0;
}

short WINAPI IPSSGetVideoBoard( 
	void	*pHandle)			// 部品ハンドル
{
	return 0;
}

short WINAPI IPSSVideoError( 
	void		*pHandle,		// 部品ハンドル
	short		nErrCode,		// Videoエラーコード
	short		nCtrl )			// ビデオ制御有無
{
	return 0;
}

int WINAPI IPSSGetVideoColor( 
	void	*pHandle,			// 部品ハンドル
	short	nOption )
{
	return 0;
}

void WINAPI IPSSSetVideoDisp(void *pHandle, short nFlg)
{
	return ;
}

void IPSSVECTBL_free( void )
{
	return ;
}

short IPSSSensorConsoleOutput(void *pHandle, WORD wCmdType, short nType )
{
	return 0;
}

short IPSSVideoDispControl(void *pHandle, WORD wCmdType, short nVtrlType, short nData )
{
	return 0;
}
		
short PNLSetDefaultSetTime( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal, short nDataValid )
{
	return 0;
}

//IPSS 機能制限によるダミー関数
void PNLVideoInit(
	PPANEL_RUN_GLOBAL pprgGlobal )
{
	return ;
}

//IPSS 機能制限によるダミー関数
short PNLGetConfigSetTime( PPANEL_RUN_GLOBAL pprgGlobal )
{
	return 0;
}

//IPSS 機能制限によるダミー関数
int PNLSysVideoCap(
	PPANEL_RUN_GLOBAL pprgGlobal )
{
	return 0;
}
