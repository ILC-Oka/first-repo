// ============================================================================
// @(h) HDCOPY.cpp

//	FUKE_VER2	[画面ハードコピー]	--->
//	新規ファイル
//	
//	ハードコピー
//	
#ifdef _OS9000 //機能制限[植田]

#include "IPSSCommonInclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

// MODULE   : PNLHardCopy
// ABSTRACT : 画面のハードコピー
// FUNCTION : none
// NOTE     : 取得したメモリポインタは受取側でfreeすること
// RETURN   : 非NULL:BMPメモリポインタ
//			    NULL:エラー
// CREATE   : 99-01-18    普家浩文
// UPDATE   : none
char *PNLGetClientBmp(PPANEL_RUN_WINDOW pprwGlobal)
{
	PPANEL_RUN_GLOBAL pprgGlobal;
	AGSWINDOW_SYS *agsGS;
	rect r1;
	size_t sz;
	char *BmpMem = NULL;

	ASSERT(pprwGlobal);

	//	描画ハンドル取得 
	pprgGlobal = pprwGlobal->getrunglobal();
	agsGS = begin_paint(pprwGlobal->getwnd(), pprgGlobal->getpanelinstance(), "");
	
	//	ビットマップ取得用メモリ取得 
	set_rect(&r1, 0, 0, (short)pprwGlobal->getchildclientwidth(), 
								(short)pprwGlobal->getchildclientheight());
	sz = BmpSize(agsGS, &r1);
	BmpMem = (char *)malloc(sz);
	
	//	ビットマップ取得 
	if ( BmpMem != NULL )
		ReadBmp(agsGS, &r1, BmpMem);
	
	//	描画ハンドル開放 
	end_paint(agsGS);
	
	return(BmpMem);
}


// MODULE   : PNLPrintOutHardCopy
// ABSTRACT : ビットマップデータをプリンタに出力
// FUNCTION : none
// NOTE     : この印刷では縦・横の大きさを確認し、最大に印刷できるよう
//            拡大印刷を行っている。
//            pBmp        :: ビットマップデータへのポインタ
//            pszTtl      :: 日付・日時行の次の行の中央にタイトル文字列を印字
//                           (NULLなら印字しない)
//            pszDateTime :: 最上行の右側に日付・時刻文字列を印字
//                           (NULLなら印字しない)
// RETURN   : 1:正常終了
//			  0:エラー
// CREATE   : 99-01-18    普家浩文
// UPDATE   : none
/* XXX */
int PNLPrintOutHardCopy(HDC hPrinterDC, char *pBmp,
					_TCHAR *pszTtl, _TCHAR *pszDateTime)
{
#ifndef _OS9000	
	int nPaperVert;
	int nPaperHorz;
	rect r1;
	rect *r;
	char *p;
	long l, m;
	RECT rectMem;			//	デバイス変換矩形
	WORD x, y;				//	デバイス変換後サイズ
	HBITMAP hBitmap;		//	ビットマップハンドル
	BITMAPINFOHEADER *pbmh;	//	ビットマップヘッダ
	BITMAPINFO *pbm;		//	ビットマップ情報
	char *pBuf;				//	ビットマップデータポインタ
	HDC hMemDC;				//	メモリデバイスコンテキストハンドル
	DWORD sz, nCharVert, nOffset = 0;
#ifdef _WIN32_WCE
	char *pbmd;				//	ビットマップデータポインタ
	SIZE size;
#endif

	//	プリンタ解像度取得 
	nPaperVert = GetDeviceCaps(hPrinterDC, VERTRES);	//	1枚のピクセル 
	nPaperHorz = GetDeviceCaps(hPrinterDC, HORZRES);	//	1枚の幅 
	
	//	文字の大きさを取得 
#ifndef _WIN32_WCE
	sz = GetTabbedTextExtent(hPrinterDC, _TEXT("A"), 1, 0, NULL);
	nCharVert = sz >> 16;								//	1文字高さ 
#else
	GetTextExtentPoint32(hPrinterDC, TEXT("A"), 1, &size);
	nCharVert = size.cy;
#endif
	
	//	日付・時刻行を印字を確認
	nOffset = nCharVert;
	if ( pszDateTime != NULL )
		nOffset = nOffset + nCharVert;
	
	//	タイトル行を印字を確認
	if ( pszTtl != NULL )
		nOffset = nOffset + nCharVert;

	//	用紙サイズにあわせ最大に印刷できるようにする 
	if ( nPaperHorz <= nPaperVert )
	{	
		//	所謂縦置き
		l = (nPaperHorz-100) / 160;
		l = l * 160;
		m = ( l / 4 ) * 3;
		set_rect(&r1, 60, 60 + (short)nOffset, 
					60 + (short)l, 60 + (short)m + (short)nOffset);
	}
	else
	{
		//	所謂横置き
		nPaperVert = nPaperVert - nOffset;
		l = (nPaperVert-100) / 160;
		l = l * 160;
		m = ( l / 3 ) * 4;
		set_rect(&r1, 60, 60 + (short)nOffset, 
					60 + (short)m, 60 + (short)l + (short)nOffset);
	}
	
	r = &r1;
	p = pBmp;
	if ( p != NULL )
	{
		pbmh = (BITMAPINFOHEADER *)p;
		pbm  = (BITMAPINFO *)p;
//KIMURA 2000/02/21 16bit色で落ちる start
		switch(pbmh->biBitCount){
			case 24:
				pBuf = p + 								//	データの先頭から
					sizeof(BITMAPINFOHEADER);
				break;
			case 16:
			case 32:
				pBuf = p + 								//	データの先頭から
					sizeof(BITMAPINFOHEADER)
					+ sizeof(DWORD)*3;							//	色情報
				break;
			default:
				pBuf = p + 								//	データの先頭から
					sizeof(BITMAPINFOHEADER) + 						//	ヘッダと
					sizeof(RGBQUAD) * (LONG)pow(2, pbmh->biBitCount);//	色情報
				break;
		}
//KIMURA 2000/02/21 16bit色で落ちる end
		
		SetRect(&rectMem, r->Xmin, r->Ymin, r->Xmax, r->Ymax);
		x = (short)(rectMem.right  - rectMem.left);
		y = (short)(rectMem.bottom - rectMem.top );
		
		//	メモリデバイスコンテキストを作成する
		hMemDC = CreateCompatibleDC(hPrinterDC);
		
		//	ビットマップを作成する
#ifndef _WIN32_WCE
		//	Windows NT
		hBitmap = CreateDIBitmap(
				hPrinterDC,					//	デバイスコンテキスト
				pbmh,						//	BITMAPINFO
				CBM_INIT,					//	初期化する
				pBuf,
				pbm,
				DIB_RGB_COLORS);
#else
		//	Windows CE
		sz = (long)( ( (long)pbmh->biBitCount * pbmh->biWidth + 31 ) / 32 ) 
					* pbmh->biPlanes * 4 * pbmh->biHeight;
		hBitmap = CreateDIBSection(
					hPrinterDC,		//	デバイスコンテキスト
					pbm,
					DIB_RGB_COLORS,
					(void **)&pbmd,
					NULL,
					0);
		memcpy(pbmd,pBuf,sz);					// ビットデータコピー
#endif
		
		//	ビットマップを選択する
		SelectObject(hMemDC, hBitmap);
		
		//	メモリデバイスコンテキストから表示デバイスへビットマップ転送
#ifndef _WIN32_WCE
		StretchDIBits(
				hPrinterDC,					//	転送先デバイスコンテキスト
				rectMem.left,				//	転送先左上X
				rectMem.top,				//	転送先左上Y
				x,							//	転送ピクセルX
				y,							//	転送ピクセルY
				0,							//	転送元左上X
				0,							//	転送元左上Y
				pbmh->biWidth,				//	転送ピクセルX
				pbmh->biHeight,				//	転送ピクセルY
				pBuf,
				pbm,
				DIB_RGB_COLORS,
				SRCCOPY);
#else
		StretchBlt(
				hPrinterDC,					//	転送先デバイスコンテキスト
				rectMem.left,				//	転送先左上X
				rectMem.top,				//	転送先左上Y
				x,							//	転送ピクセルX
				y,							//	転送ピクセルY
				hMemDC,						//	転送元バイスコンテキスト
				0,							//	転送元左上X
				0,							//	転送元左上Y
				pbmh->biWidth,				//	転送ピクセルX
				pbmh->biHeight,				//	転送ピクセルY
				SRCCOPY);
#endif
		
		//	ビットマップオブジェクトを削除
		DeleteDC(hMemDC);
		DeleteObject(hBitmap);
	}
	
	nOffset = 0;
	
	//	日付・時刻行を印字 
	if ( pszDateTime != NULL )
	{
		//	文字列長を取得し右寄せにする 
#ifndef _WIN32_WCE
		sz = GetTabbedTextExtent(hPrinterDC, pszDateTime, 
												lstrlen(pszDateTime), 0, NULL);
		sz = sz & 0xffff;
#else
		GetTextExtentPoint32(hPrinterDC, pszDateTime, 
										lstrlen(pszDateTime), &size);
		sz = size.cx;
#endif
		sz = (nPaperHorz-100) - sz;
		
		//	印字 
		ExtTextOut(hPrinterDC, sz, 60 + nOffset, 0, NULL,
					pszDateTime, lstrlen(pszDateTime), NULL);
		nOffset = nOffset + nCharVert;
	}
	
	//	タイトル行を印字 
	if ( pszTtl != NULL )
	{
		//	文字列長を取得し中寄せにする 
#ifndef _WIN32_WCE
		sz = GetTabbedTextExtent(hPrinterDC, pszTtl, 
												lstrlen(pszTtl), 0, NULL);
		sz = sz & 0xffff;
#else
		GetTextExtentPoint32(hPrinterDC, pszTtl, 
										lstrlen(pszTtl), &size);
		sz = size.cx;
#endif
		sz = ( (nPaperHorz-100-60) - sz ) / 2 ;
		
		//	印字 
		ExtTextOut(hPrinterDC, sz, 60 + nOffset, 0, NULL,
					pszTtl, lstrlen(pszTtl), NULL);
		nOffset = nOffset + nCharVert;
	}
	
#endif// _OS9000	
	return(1);
}


// MODULE   : PNLHardCopy
// ABSTRACT : 画面のハードコピー
// FUNCTION : none
// NOTE     : pszTtl      :: 最上行の中央にタイトル文字列を印字
//                           (NULLなら印字しない)
//            pszDateTime :: タイトル行の次の行の右側に日付・時刻文字列を印字
//                           (NULLなら印字しない)
// RETURN   :  1:正常終了
//			  -1:プリンタが無い
//			  -2:プリンタデバイスコンテキスト作成に失敗
//			  -3:ビットマップ取得に失敗 
//			  -4:プリンタページ開始に失敗 
//			  -5:プリンタ印字開始に失敗 
// CREATE   : 99-01-18    普家浩文
// UPDATE   : none
/* XXX */
int WINAPI PNLHardCopy(PPANEL_RUN_WINDOW pprwGlobal, 
							_TCHAR *pszTtl, _TCHAR *pszDateTime)
{
#ifdef _OS9000	
	int iRet = 1;
#else// _OS9000	
	int iRet = 0;
	DOCINFO di = {0};
#ifndef _WIN32_WCE
	_TCHAR tcBuf[1024];
#endif
	_TCHAR *ptcDrive = NULL;
	_TCHAR *ptcDevice = NULL;
	HDC hPrinterDC = (HDC)NULL;
#ifndef _WIN32_WCE
	size_t i, j, sz;
#endif
	char *p = NULL;

#ifndef _WIN32_WCE
	//	Windows NT
	//	デフォルトプリンタを取得 
	sz = GetProfileString(_TEXT("windows"), _TEXT("device"), _TEXT(",,,"), 
												tcBuf, sizeof(tcBuf));
	if ( sz == 0 )
	{
		//	プリンタが設定されていない 
		return(-1);
	}
	
	//	プリンタ文字列を解釈 
	for ( i = 0, j = 0 ; i <= sz ; i++ )
	{
		if ( tcBuf[i] == '\0' )
			break;
		if ( tcBuf[i] == ',' )
		{
			if ( j == 0 )
			{
				ptcDrive = tcBuf;
				tcBuf[i] = '\0';
				ptcDevice = &tcBuf[i+1];
				j++;
			}
			else if ( j == 1 )
			{
				tcBuf[i] = '\0';
				break;
			}
		}
	}
	
	//	プリンタデバイスコンテキスト作成 
	hPrinterDC = CreateDC (ptcDevice, ptcDrive, NULL, NULL);
#else
	//	Windows CE
	//	プリンタデバイスコンテキスト作成 
	hPrinterDC = CreateDC(TEXT("winspool"), NULL, NULL, NULL);
#endif
	if ( hPrinterDC == (HDC)NULL )
	{
		//	プリンタデバイスコンテキスト作成に失敗
		return(-2);
	}

	//	印刷準備 
	di.cbSize      = sizeof(DOCINFO);
	di.lpszDocName = TEXT("PANEL HDCOPY");
	di.lpszOutput  = NULL;
	
	//	クライアントのビットマップを取得 
	p = PNLGetClientBmp(pprwGlobal);
	if ( p == NULL )
	{
		//	ビットマップ取得に失敗 
		iRet = -3;
		goto exit_prn;
	}
	
	//	印刷開始 
	if ( StartDoc(hPrinterDC, &di) != SP_ERROR )
	{
		if ( StartPage(hPrinterDC) != SP_ERROR )
		{
			//	ここでプリンタに出力 
			PNLPrintOutHardCopy(hPrinterDC, p, pszTtl, pszDateTime);
		}
		else
		{
			//	StartPageに失敗 
			//	ここでエラーメッセージ表示 
			iRet = -4;
			EndDoc(hPrinterDC);
			goto exit_prn;
		}
	}
	else
	{
		//	StrtDocに失敗 
		//	ここでエラーメッセージ表示 
		iRet = -5;
		goto exit_prn;
	}
	
	//	ページ終了 
	EndPage(hPrinterDC);
	
	//	印字終了 
	EndDoc(hPrinterDC);


	iRet = 1;	//	成功
	
exit_prn:;
	
	//	プリンタデバイスコンテキスト削除 
	if ( hPrinterDC != (HDC)NULL )
	{
		DeleteDC(hPrinterDC);
	}
	
	//	ビットマップ用メモリ開放
	if ( p != NULL )
	{
		free(p);
	}
#endif//_OS9000	
	
	return(iRet);
}
//	FUKE_VER2	[画面ハードコピー]	<---
#endif