// @(h) OnCmnd.cpp

// @(s) リスト部品コマンド処理部
//  
// 修正履歴: 00/11/17 S.Nakata テストラン修正分反映：マルチバイトコード設定時不具合対応
// 修正履歴: 02/07/29 Ishihara 圧縮画面ﾌｧｲﾙ展開処理改良(Comp_Fread.hを追加)
// 修正履歴: 08/01/30 Kajikawa リストの読み込みフォルダ指定処理改良
//								(CheckUseListForSysPage)->(GetUseListForSysPage)

#include "partscommoninclude.h"
#include "ListStruct.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif
//================================
// [NSV3 Porting] <swap macro>
//================================
#ifdef _LINUX
#define SWAPWORD(a) ((a>>8)&0xff)|((a<<8)&0xff00)
#endif/*_LINUX*/
// 2007.04.13 リストの読み込みフォルダ変更対応 \n
namespace LIST_R{
const short PAGE_SYSMENU_PTCONFIG = 4003;	 	// システムメニューPT動作設定の番号
const short PAGE_SYSMENU_INITAL = 4002;	 		// システムメニュー初期化画面の番号
const short PAGE_SYSMENU_TAGERR = 4506;	 		// システムメニュータグ照合結果画面の番号
}

/**
* リストの読み込みフォルダを設定するinline関数です。\n
* @param	int		nPage \n
*			I:現在の画面番号 \n
			int		nPathFlag \n
*			I:参照先切替フラグ \n
* @return	
*
* @see		PNLLoadList \n
* @note		2007.04.13 CJK統合漢字優先順位リスト対応 \n
* @note		2008.01.30 タグ照合結果一覧表示対応 \n
*						リストファイルの参照PATHを指定する処理を共通化 \n
*/
inline void GetUseListForSysPage(  void* pHandle , int nSysMenu, TCHAR *szWk ){
	int nPage = IPSSGetMyPageNo( pHandle );
	int nPathFlag;
	
	switch( nPage ){
	case LIST_R::PAGE_SYSMENU_INITAL:
		nPathFlag = 1;
		break;
	case LIST_R::PAGE_SYSMENU_PTCONFIG:
		nPathFlag = 1;
		break;
	case LIST_R::PAGE_SYSMENU_TAGERR:
		nPathFlag = 0;
		break;
	default:
		if( nSysMenu == 1 ){
			nPathFlag = 0;
		} else if( nSysMenu == 2 ) { 
			nPathFlag = 1;
		}
	}
	
	if(       nSysMenu == 1 && nPathFlag == 1 ){//PT動作設定画面,初期化画面
		_stprintf( szWk, ("/fr0/data") );
	}else if( nSysMenu == 1 && nPathFlag == 0 ){//デフォルト
		_stprintf( szWk, ("/r0") );
	}else if( nSysMenu == 2 && nPathFlag == 1 ){//拡張ｼｽﾃﾑﾒﾆｭｰ画面(4400～4699)
		_stprintf( szWk, ("/fr0/data") );
	}else if( nSysMenu == 2 && nPathFlag == 0 ){//タグ照合結果画面
		_stprintf( szWk, ("/r0") );
	}else {
		ASSERT(0);
		_stprintf( szWk, ("%s"), IPSSGetProjectPath(pHandle) );
	}
}


/*KIMURA 2000/11/08 リストの位置が変わったら文字列も変更する start */
#ifdef _LINUX /* 00/11/17 mod by nakata */
int List_SetListSelString(void *pHandle, ULONG ulSelNum);
#else /* _OS9000 */
int SetListSelString(void *pHandle, ULONG ulSelNum);
#endif /* _OS9000 */
/*KIMURA 2000/11/08 リストの位置が変わったら文字列も変更する end */
static BOOL ReadParts(void*,int,void*,void*); 
static BOOL SetDeviceDefault(void*,int,void*,void*); 
static BOOL SetDeviceLocal(void*,int,void*,void*); 
static BOOL SetDeviceData(void*,int,void*,void*); 
static BOOL InitParts(void*,int,void*,void*);
static BOOL QuitParts(void*,int,void*,void*);
static BOOL PartsLoadList( void *pHandle );		// 00.10.19 K.Konomi return値をつけた
static int PartsGetFileText(void *pvBuf, _TCHAR *ptcPath, _TCHAR *ptcTextFile, 
								WORD wPage, WORD wLines, WORD wLength, WORD wType, short nSysMenu);
static int	GetSourceFileCharCode( 	FILE *fp, WORD wHeader );
static	void SetMultiByteFileToBuffer( FILE* fp, void* pvBuf, WORD wPage, WORD wLines, WORD wLength, WORD wType );
static	void SetUTF16FileToBuffer( FILE* fp, void* pvBuf, WORD wPage, WORD wLines, WORD wLength, WORD wType );
static	void SetUTF8FileToBuffer( FILE* fp, void* pvBuf, WORD wPage, WORD wLines, WORD wLength, WORD wType );


#ifdef CPU_BIGEND
void IPSSChgEndianCap4( PANEL_CAPTION4 *Cap4 );
#endif

#ifdef _LINUX
void* LST_IPPINewParts(
#else
void* IPPINewParts(
#endif
	void* pHandle)	//(o)部品ハンドル
{
	short lang;
	lang = IPSSGetLanguageNum(pHandle);
	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)malloc(sizeof(RUNPARTSSTRUCT));
/*KIMURA 2000/10/26 メモリ不足対応 start*/
	if( pMem == NULL ) goto MEMORY_ERR;
	memset(pMem,0,sizeof(RUNPARTSSTRUCT));
	pMem->pCaption = (PPANEL_CAPTION4)malloc(lang*sizeof( PANEL_CAPTION4 ) );
	if( pMem->pCaption == NULL ) goto MEMORY_ERR;
	memset(pMem->pCaption, 0, lang*sizeof( PANEL_CAPTION4) );
	pMem->nFontNum = (short*)calloc(lang,sizeof(short));
	if( pMem->nFontNum == NULL ) goto MEMORY_ERR;
	return (void*)pMem;
MEMORY_ERR:
	if( pMem ){
		if ( pMem->pCaption ) free( (LPVOID)pMem->pCaption );
		if ( pMem->nFontNum ) free( pMem->nFontNum );
		free( pMem );
	}
	return(NULL);
/*KIMURA 2000/10/26 メモリ不足対応 end*/
}

#ifdef _LINUX
void LST_IPPIDeleteParts(
#else
void IPPIDeleteParts(
#endif
	void* pHandle)	//(i)部品ハンドル
{
	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData( pHandle );
	if ( pMem != NULL ){
		if( pMem->pCaption != NULL ) free(pMem->pCaption );
		if( pMem->pvUserData != NULL ) free(pMem->pvUserData );
		if( pMem->nFontNum != NULL ) free( pMem->nFontNum );
		if( pMem->pbListBuf) free(pMem->pbListBuf);

		int i,j;
		for(i=0;i<1;i++){
			for(j=0;j<2;j++){
				if(pMem->dMacro[i][j].pBuf)
					free(pMem->dMacro[i][j].pBuf);
			}
		}
		free((LPVOID)pMem);
	}
}

#ifdef _LINUX
BOOL LST_IPPIOnCommand( void *pHandle, int wParam, void *lParam, void *pResult )
#else
BOOL IPPIOnCommand( void *pHandle, int wParam, void *lParam, void *pResult )
#endif
{
	BOOL bFlag = 0;

	switch( wParam ){
		case IPPI_COMMAND_GET_PARTS_INFO :			//部品情報取得要求
#ifdef _LINUX
			_stprintf(((PIPPI_PARTSINFO)pResult)->pszBitMap,(""));	//(o)DLLリソースに含まれるビットマップ名を返します。
			((PIPPI_PARTSINFO)pResult)->szVersion = 4;				//(o)部品バージョン
			_stprintf(((PIPPI_PARTSINFO)pResult)->szName,(""));			//(o)部品の説明
#else /* _OS9000*/
			_tcscpy(((PIPPI_PARTSINFO)pResult)->pszBitMap,_T(""));	//(o)DLLリソースに含まれるビットマップ名を返します。
																			//   (ビットマップは、32*32ドットのものとしてください)
			((PIPPI_PARTSINFO)pResult)->szVersion = 4;					//(o)部品バージョン
			_tcscpy(((PIPPI_PARTSINFO)pResult)->szName,_T(""));	//(o)部品の説明
#endif /* _OS9000*/
			break;
		case IPPI_COMMAND_GET_PARTS_NAME :			//部品識別名称取得要求
#ifdef _LINUX
			_stprintf((TCHAR*)pResult,("LST"));
#else /* _OS9000*/
			_tcscpy((TCHAR*)pResult,_T("LST"));
#endif /* _OS9000*/
			break;
		case IPPI_COMMAND_SET_DEVICE_DEFAULT:
			bFlag = SetDeviceDefault( pHandle, wParam, lParam, pResult);
			break;
		case IPPI_COMMAND_SET_DEVICE_LOCAL:
			bFlag = SetDeviceLocal( pHandle, wParam, lParam, pResult);
			break;
		case IPPI_COMMAND_SET_DEVICE_DATA:
			bFlag = SetDeviceData( pHandle, wParam, lParam, pResult);
			break;
		case IPPI_COMMAND_READ_PARTS:
			*((long*)pResult) = ReadParts( pHandle, wParam, lParam, pResult); 
			break;
		case IPPI_COMMAND_INIT_PARTS:
			bFlag = InitParts(  pHandle, wParam, lParam, pResult); 
			break;
		case IPPI_COMMAND_QUIT_PARTS:
			bFlag = QuitParts(  pHandle, wParam, lParam, pResult); 
			break;
	}

	return bFlag;
}

static BOOL ReadParts( 
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	int i;
	short lang;
	void *pCapSrc1,*pUsrSrc;
	PPANEL_CAPTION4 pCapSrc;
	BYTE					*pbListBuf = NULL;
	PBLDPARTSSTRUCT pBuf;
	char *s,*d;

#ifndef _UNICODE
	TCHAR szTemp[(MAX_COMMENT+1)*2];// Y.Tsuji 95対応
#endif

	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData( pHandle );
	lang = IPSSGetLanguageNum(pHandle);

	pCapSrc1 = (void*)pMem->pCaption;
	pUsrSrc = (void*)pMem->pvUserData;

	//ワークへロードする
	pBuf = (PBLDPARTSSTRUCT)malloc(sizeof(BLDPARTSSTRUCT));
	if(pBuf == NULL) return(-1);	// error
#ifdef SH_4
	if(get_PANEL_LIST3(pBuf,(FILE*)lParam) != 1){
#else
	if(IPSSfread(pBuf,sizeof(BLDPARTSSTRUCT),1,(FILE*)lParam) != 1){
#endif /*SH_4*/
		free(pBuf);
		return -2;
	}
#ifdef CPU_BIGEND
	chg_PANEL_LIST3( (void *)pBuf );
#endif /* CPU_BIGEND */

	// BLD data -> RUN data
	s = (char *)pBuf;
	d = (char *)pMem;
	for(;d < (char *)(&pMem->numrPage);)
		*d++ = *s++;
	s = (char *)(&pBuf->szComment);
	d = (char *)(&pMem->szComment);
#ifdef SH_4 /* ずれの補正 */
	for(;d < (char *)(&pMem->addressCtrlParts);)
		*d++ = *s++;
	s = (char *)(&pBuf->addressCtrlParts);
	d = (char *)(&pMem->addressCtrlParts);
#endif /*SH_4*/
	for(;d < (char *)(&pMem->numrCtrlParts);)
		*d++ = *s++;
	s = (char *)(&pBuf->dMacro[0][0]);
	d = (char *)(&pMem->dMacro[0][0]);
	for(;d < (char *)(&pMem->nSpare2);)
		*d++ = *s++;

	free( pBuf );


// Y.Tsuji 95対応 >>
#ifndef _UNICODE
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pMem->szComment,
								-1, szTemp, MAX_COMMENT+1, NULL, NULL);
	_tcscpy((LPTSTR)pMem->szComment, szTemp);

	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pMem->szLibName,
								-1, szTemp, BUTTON_LIBNAME_LENGTH+1, NULL, NULL);
	_tcscpy((LPTSTR)pMem->szLibName, szTemp);
#endif
// << Y.Tsuji 95対応

	pCapSrc = (PPANEL_CAPTION4)pCapSrc1;
	for(i = 0;i < lang;i++)
	{
		if( i < pMem->nLang ){
#ifdef SH_4
			get_PANEL_CAPTION4(&pCapSrc[i],(FILE*)lParam);
#else
			IPSSfread(&pCapSrc[i],sizeof(PANEL_CAPTION4),1,(FILE*)lParam);
#endif
#ifdef CPU_BIGEND
			IPSSChgEndianCap4( &pCapSrc[i] );
#endif /* CPU_BIGEND */
// Y.Tsuji 95対応 >>
#ifndef _UNICODE
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pCapSrc[i].font.szFontName,
										-1, szTemp, FONT_NAME_LENGTH+1, NULL, NULL);
			_tcscpy(pCapSrc[i].font.szFontName, szTemp);
#endif
// << Y.Tsuji 95対応
		}
	}
	if( i < pMem->nLang ){
		for(;i < pMem->nLang ;i++)
		{
#ifdef SH_4
			IPSSfseek((FILE*)lParam,SZ_PANEL_CAPTION4,SEEK_CUR );
#else
			IPSSfseek((FILE*)lParam,sizeof(PANEL_CAPTION4),SEEK_CUR );
#endif /*SH_4*/
		}
	}	

	if (pMem->dwUserDataSize > 0) {
		pUsrSrc = (void*)malloc( pMem->dwUserDataSize );
		IPSSfread(pUsrSrc, pMem->dwUserDataSize, 1, (FILE*)lParam);
	}else
		pUsrSrc = NULL;

	// Macro read
	int j;
	void *pDat;
	for(i=0;i<1;i++){
		for(j=0;j<2;j++){
			pDat = NULL;
			if(pMem->dMacro[i][j].ulByteSize > 0){
				pDat = (void *)malloc(pMem->dMacro[i][j].ulByteSize);
				if(pDat){
					if(IPSSfread(pDat,pMem->dMacro[i][j].ulByteSize,1,(FILE*)lParam) != 1) return -1;
					if(j==0){		// Text dataは不要
						free(pDat);
						pDat = NULL;
					}
#ifdef CPU_BIGEND
				else{
					chg_MACRO_OBJ( (long)pMem->dMacro[i][j].ulByteSize, pDat );
				}
#endif
				} else {
					return -2;
				}
			}
			pMem->dMacro[i][j].pBuf = pDat;
		}
	}

	// リスト表示文字バッファを獲得   
	if ((pMem->wMaxLines * pMem->wMaxLen) > 0) {
		int	nUnicode=PARTS_GET_CHARCODE_TYPE(pMem);
		int	maxLen=pMem->wMaxLen;
		switch(nUnicode)
		{
			case PARTS_CHARCODE_MULTIBYTE:	// マルチバイト
				// マルチバイトの場合、奇数文字だとNULLを付加するので、その分のバッファは確保しておく必要がある。
				if((maxLen&1)!=0)
				{	// maxLenが奇数の場合、NULL付加分を+1する。（UTF16のファイルからデータを読み込んだときにメモリを壊さないように）
					maxLen++;
				}
				else
				{	// maxLenが偶数の場合、そのままのサイズでメモリ確保する。
				}
				pbListBuf = (BYTE *)malloc(pMem->wMaxLines * maxLen);	// MBの場合、1文字1byte。
				break;
			default:
			case PARTS_CHARCODE_UTF16:		// UTF16
				maxLen*=sizeof(WCHAR);
				pbListBuf = (BYTE *)malloc(pMem->wMaxLines * maxLen );	//UTF16の場合、一文字2byteまで。（UCS2）
				break;
			case PARTS_CHARCODE_UTF8:		// UTF8
				maxLen++;						// +1はWideChar->MultiByte変換時に必要となるNULL文字の分。
				maxLen *= UNIT_SIZE_OF_UTF8;	// 1文字あたりの最大バイト数をかけて、最大サイズのメモリを確保する。
				if((maxLen&1)!=0)
				{	// maxLenが奇数の場合、NULL付加分を+1する。（UTF16のファイルからデータを読み込んだときにメモリを壊さないように）
					maxLen++;
				}
				else
				{	// maxLenが偶数の場合、そのままのサイズでメモリ確保する。
				}
				pbListBuf = (BYTE *)malloc(pMem->wMaxLines * maxLen);	// UTF8の場合、一文字最大3byteとなる。
				break;
		}

		// メモリ取得できたかどうかをチェック。
		if ( pbListBuf == NULL ){
			free(pBuf);
			return( -2 );
		}
		
		//	FUKE 98.10.08	メモリクリア
		switch(nUnicode)
		{
			case PARTS_CHARCODE_MULTIBYTE:	// マルチバイト
				memset(pbListBuf, 0, pMem->wMaxLines * maxLen);
				break;
			default:
			case PARTS_CHARCODE_UTF16:		// UTF16
				memset(pbListBuf, 0, pMem->wMaxLines * maxLen);	//UTF16の場合、一文字2byteまで。（UCS2）
				break;
			case PARTS_CHARCODE_UTF8:		// UTF8
				memset(pbListBuf, 0, pMem->wMaxLines * maxLen);	// UTF8の場合、一文字最大3byteとなる。
				break;
		}
		pMem->pbListBuf = pbListBuf;
	} else {
		pMem->pbListBuf = NULL;
	}

	pMem->pCaption = pCapSrc;
	pMem->pvUserData = pUsrSrc;

	return 0;
}

static BOOL SetDeviceDefault( 
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData( pHandle );

	IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrCtrlInput,&pMem->addressCtrlInput );
	IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrCtrlDisp,&pMem->addressCtrlDisp );
	IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrCtrlParts,&pMem->addressCtrlParts );

	if( pMem->nBlinkAddress )
		IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrFlicker, &pMem->addressFlicker );
	if( pMem->nIndirectFrame )
		IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrFrame, &pMem->addressFrame );
	if( pMem->nDraw && pMem->nIndirectColor )
		IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrBkColor, &pMem->addressBkColor );
	if( pMem->nRedraw )
		IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrReDisp, &pMem->addressReDisp );
	if( pMem->nPageChange )
		IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrPage, &pMem->addressPage );
	if( pMem->nListTop )
		IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrTop, &pMem->addressTop );
	if( pMem->nWriteLine )
		IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrSel, &pMem->addressSel );
	if( pMem->nIndirectFile )
		IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrIndirectFile, &pMem->addressIndirectFile );

	pMem->nInit = 1;

	return 0;
}

static BOOL SetDeviceLocal( 
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData( pHandle );

	 //  制御：入力用
	IPSSDeviceAdr2Local(pHandle, &pMem->numrCtrlInput,&pMem->addressCtrlInput, CHECK_BOOL );
	//  制御：表示用
	IPSSDeviceAdr2Local(pHandle, &pMem->numrCtrlDisp,&pMem->addressCtrlDisp, CHECK_BOOL );
	//	制御:全体
	IPSSDeviceAdr2Local(pHandle, &pMem->numrCtrlParts,&pMem->addressCtrlParts, CHECK_BOOL );

	//	フリッカタイミング
	if( pMem->nBlinkAddress )
		IPSSDeviceAdr2Local(pHandle, &pMem->numrFlicker,&pMem->addressFlicker, CHECK_BOOL  );
	//	枠の凹凸(間接指定アドレス)
	if( pMem->nIndirectFrame )
		IPSSDeviceAdr2Local(pHandle, &pMem->numrFrame,&pMem->addressFrame, CHECK_BOOL  );
	//	背景色(間接指定)
	if( pMem->nDraw && pMem->nIndirectColor )
		IPSSDeviceAdr2Local(pHandle, &pMem->numrBkColor,&pMem->addressBkColor, CHECK_CHANNEL  );
	 //  リスト再表示
	if( pMem->nRedraw )
		IPSSDeviceAdr2Local(pHandle, &pMem->numrReDisp,&pMem->addressReDisp, CHECK_BOOL  );
	//  表示ページ
	if( pMem->nPageChange )
		IPSSDeviceAdr2Local(pHandle, &pMem->numrPage,&pMem->addressPage, CHECK_CHANNEL );
	//  先頭行格納先
	if( pMem->nListTop )
		IPSSDeviceAdr2Local(pHandle, &pMem->numrTop,&pMem->addressTop, CHECK_CHANNEL  );
	//  選択行番号格納先
	if( pMem->nWriteLine )
		IPSSDeviceAdr2Local(pHandle, &pMem->numrSel, &pMem->addressSel, CHECK_CHANNEL  );
	if( pMem->nIndirectFile )
		IPSSDeviceAdr2Local(pHandle, &pMem->numrIndirectFile, &pMem->addressIndirectFile, CHECK_CHANNEL  );

	/* NSV5:B接対応(間接指定ではない時はA接扱い) */
	if( pMem->addressCtrlInput.nType < TYPE_LOCAL ){
		pMem->nIndirectInput = 0;
	}
	if( pMem->addressCtrlDisp.nType < TYPE_LOCAL ){
		pMem->nIndirectDisp = 0;
	}

	return 0;
}

/**
* 設定されているアドレスの値を取得する関数である。 \n
* @param	void *pHandle \n
*			I: 部品ハンドル\n
* @param	int		wParam \n
*			I:メッセージ番号 \n
* @param	void*	lParam \n
*			I:メッセージのパラメータ格納エリア \n
* @param	void*	pResult \n
*			O:結果格納エリア \n
* @return	BOOL 常に0 \n
* @see		NONE \n
* @note		2004-04-26 NSV6 BCD／BIN対応 \n
*/
static BOOL SetDeviceData( 
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	WORD wData1, wData2;
	short nRet = 0, nRet1 = 0,nTemp1,nTemp2,nTemp3,nTemp4;
	
	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData( pHandle );
	pMem->nDrawInside = 0;

	//	入力制御
	IPSSSetNumrData( pHandle, &pMem->addressCtrlInput, &pMem->numrCtrlInput, TYPE_NON );

	//	表示制御
	// NSV5:制御フラグＢ接対応
	nTemp1 = IPSSIsCtrlFlag(&pMem->numrCtrlDisp,pMem->nIndirectDisp);
	nRet |= IPSSSetNumrData( pHandle, &pMem->addressCtrlDisp, &pMem->numrCtrlDisp, TYPE_NON );
	nTemp1 += IPSSIsCtrlFlag(&pMem->numrCtrlDisp,pMem->nIndirectDisp);


	//	部品制御
	nTemp2 = (pMem->numrCtrlParts.data.wData & 0x1 );
	nRet |= IPSSSetNumrData( pHandle, &pMem->addressCtrlParts, &pMem->numrCtrlParts, TYPE_NON );
	nTemp2 += (pMem->numrCtrlParts.data.wData & 0x1 );

	//	フリッカ制御
	nTemp3 = 0;
	if( pMem->wFlickerIndex > 0 && pMem->nBlinkAddress ){
		wData1 = wData2 = 0;		// 00.10.12 K.Konomi 初期化する
		IPSSIsNumrData( &pMem->numrFlicker, (void*)&wData1 );	// 前回の値
		wData1 = wData1 & 1;
		// フリッカアドレス値取得
		IPSSSetNumrData( pHandle, &pMem->addressFlicker, &pMem->numrFlicker, TYPE_NON );

		IPSSIsNumrData( &pMem->numrFlicker, (void*)&wData2 );	// 今回の値
		wData2 = wData2 & 1;
		// フリッカ登録・フリッカ解除
		if( wData1 == 0 && wData2 == 1 )		// OFF->ON
			IPSSPartsStartFlicker( pHandle,  pMem->wFlickerIndex );
		else if( wData1 == 1 && wData2 == 0 ){	// ON-> OFF
			IPSSPartsEndFlicker( pHandle );
			pMem->nBlink = 0;
			pMem->nChanged = 1;
		}
		nTemp3 = 1;
	}

	//	枠凹凸制御
	if( pMem->nIndirectFrame ){
		wData1 = wData2 = 0;		// 00.10.12 K.Konomi 初期化する
		IPSSIsNumrData( &pMem->numrFrame, (void*)&wData1 );	// 前回の値
		wData1 = wData1 & 1;
		nRet |= IPSSSetNumrData( pHandle, &pMem->addressFrame, &pMem->numrFrame, TYPE_NON );
		IPSSIsNumrData( &pMem->numrFrame, (void*)&wData2 );	// 今回の値
		wData2 = wData2 & 1;
		if( wData1 != wData2 ){
			pMem->nChanged = 1;
			pMem->nState = wData2;
		}
	}

	if( pMem->nPageChange ){
		nRet1 = IPSSSetNumrData( pHandle, &pMem->addressPage, &pMem->numrPage, TYPE_NON );
		nRet |= nRet1;
		if( nRet1 != 0 ) pMem->nInit = 1;
	}
	if( pMem->nListTop )
		nRet |= IPSSSetNumrData( pHandle, &pMem->addressTop, &pMem->numrTop, TYPE_NON );


	/// todo . 2009/05/29 リストに表示したのち書き込むように場所移動
#if 0
	if( pMem->nWriteLine )
/*KIMURA 2000/11/08 リストの位置が変わったら文字列も変更する start */
/*		nRet |= IPSSSetNumrData( pHandle, &pMem->addressSel, &pMem->numrSel, TYPE_NON );*/
	{
		short nSel;
		short sTemp;
		nSel = IPSSSetNumrData( pHandle, &pMem->addressSel, &pMem->numrSel, TYPE_NON );
		if( nSel ){
			/* 選択した。文字列書込みありなら書き込む */
			if( pMem->nWriteString ){
				IPSSIsNumrData(&pMem->numrSel, &sTemp);

// 2004-04-27	$SWのBCD／バイナリ対応
				short sRet = IPSSCnvIndirectBcdBin(pHandle, TYPE_FILELINE, CNVTYPE_BCD2BIN, &sTemp);
				if(sRet != 0){

#ifdef _LINUX /* 00/11/17 mod by nakata */
					List_SetListSelString(pHandle, (ULONG)sTemp);
#else /* _OS9000 */
					SetListSelString(pHandle, (ULONG)sTemp);
#endif /* _OS9000 */
				}
			}
		}
		nRet |= nSel;
	}
/*KIMURA 2000/11/08 リストの位置が変わったら文字列も変更する end */
#endif

	//	再表示制御
	if( pMem->nIndirectFile ){
		nRet1 = IPSSSetNumrData( pHandle, &pMem->addressIndirectFile, &pMem->numrIndirectFile, TYPE_NON );
		nRet |= nRet1;
		if( nRet1 != 0 ) pMem->nInit = 1;
	}

	if( pMem->nRedraw ){
		wData1 = wData2 = 0;		// 00.10.12 K.Konomi 初期化する
		IPSSIsNumrData( &pMem->numrReDisp, (void*)&wData1 );	// 前回の値
		wData1 = wData1 & 1;
		nRet |= IPSSSetNumrData( pHandle, &pMem->addressReDisp, &pMem->numrReDisp, TYPE_NON );
		IPSSIsNumrData( &pMem->numrReDisp, (void*)&wData2 );	// 今回の値
		wData2 = wData2 & 1;
		if( wData1 != wData2 || pMem->nInit == 1){
			if(PartsLoadList( pHandle )){	// 00.10.19 K.Konomi ちゃんと呼んだ後 nInit flag clear
				pMem->nInit = 0;
				pMem->nChanged = 1;
			}
		}
	}

	if( pMem->nInit ){
		if(PartsLoadList( pHandle )){	// 00.10.19 K.Konomi ちゃんと呼んだ後 nInit flag clear
			pMem->nInit = 0;
			nRet |= 1;
		}
	}

	/// todo . 2009/05/29 リストに表示したのち書き込むように修正
	if( pMem->nWriteLine )
	{
		short nSel;
		short sTemp;
		nSel = IPSSSetNumrData( pHandle, &pMem->addressSel, &pMem->numrSel, TYPE_NON );
		if( nSel ){
			/* 選択した。文字列書込みありなら書き込む */
			if( pMem->nWriteString ){
				IPSSIsNumrData(&pMem->numrSel, &sTemp);

				//	$SWのBCD／バイナリ対応
				short sRet = IPSSCnvIndirectBcdBin(pHandle, TYPE_FILELINE, CNVTYPE_BCD2BIN, &sTemp);
				if(sRet != 0){

#ifdef _LINUX /* 00/11/17 mod by nakata */
					List_SetListSelString(pHandle, (ULONG)sTemp);
#else /* _OS9000 */
					SetListSelString(pHandle, (ULONG)sTemp);
#endif /* _OS9000 */
				}
			}
		}
		nRet |= nSel;
	}

	//	背景色制御
	nTemp4 = 0;
	if( pMem->nDraw && pMem->nIndirectColor ){
		nTemp4 |= IPSSSetNumrData( pHandle, &pMem->addressBkColor, &pMem->numrBkColor, TYPE_NON );
		nRet |= nTemp4;
	}	
	if(pMem->szLibName[0]){
		IPSSSetMyExUsrData( pHandle, pMem->dwUserDataSize, pMem->pvUserData );
		nRet |= IPSSCallUserDllFunc(pHandle,IPPI_DLL_SETDATA,(LPTSTR)pMem->szLibName,wParam);// Y.Tsuji 95対応
	}

	if( nRet != 0 && nTemp1 != 0 && nTemp2 != 0)
		pMem->nChanged = 1;
	if(nTemp1 == 2 && nTemp2==2 && nTemp3 != 1 && nTemp4 != 1 && !pMem->nIndirectFrame)
		pMem->nDrawInside = 1;		// 内側のみフラグ

	return 0;
}

static BOOL InitParts(
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	int i,nLang;
	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData( pHandle );
	
	nLang = IPSSGetLanguageNum(pHandle);
	for( i = 0; i < nLang; i++ ){
		pMem->nFontNum[i] = 0;
	}

	if( pMem->wFlickerIndex > 0 && !pMem->nBlinkAddress )
		IPSSPartsStartFlicker(pHandle, pMem->wFlickerIndex ); 
		IPSSSetMyExUsrData( pHandle, pMem->dwUserDataSize, pMem->pvUserData );
	IPSSCallUserDllFunc( pHandle, IPPI_DLL_INIT, (LPTSTR)pMem->szLibName, 0 );// Y.Tsuji 95対応

	pMem->numrPage.nType = TYPE_WORD;
	pMem->numrPage.nValid = 1;
	pMem->numrPage.data.wData = 0;
	pMem->numrTop.nType = TYPE_SHORT;
	pMem->numrTop.nValid = 1;
	pMem->numrTop.data.wData = 0;
	pMem->numrSel.nType = TYPE_SHORT;
	pMem->numrSel.nValid = 1;
	pMem->numrSel.data.wData = 0;

	pMem->nBlink = 0;					//	フリッカ状態 0:OFF 1:ON
	pMem->nChanged = 0;					//	表示関係変化 0:なし 1:あり
	pMem->nOverlap = 0;					//	重なり描画	 0:他部品 1:自部品
	pMem->nDisp = 0;						//	表示中
	pMem->nState = 0;					//	状態 0:OFF 1:ON
	pMem->nInit = 1;
	pMem->nDispAll = 1;					// 最初は全体描画 2000.12.02

	return 0;
}

static BOOL QuitParts(
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData( pHandle );
	IPSSSetMyExUsrData( pHandle, pMem->dwUserDataSize, pMem->pvUserData );
	IPSSCallUserDllFunc( pHandle, IPPI_DLL_QUIT, (LPTSTR)pMem->szLibName, 0 );// Y.Tsuji 95対応
	return 0;
}


static WORD GetFileName( void *pHandle, TCHAR *pszFileName );

//////////////////////////////////////////////
/**
* ListGetMemData関数
* IPSSGetMemDataの256ワード分割読出し \n
* @param	void *pHandle \n
*			I: 部品ハンドル\n
* @param	PADDRESS_NUM paddressV \n
*			I: 先頭アドレス\n
* @param	void *pVal \n
*			O: 格納バッファ\n
* @param	long lPoints \n
*			I: 読出しサイズ(ワード固定) \n
* @param	long lOffset \n
	*			I: オフセット(ワード固定) \n
* @param	int nDataType \n
*			I: データタイプ \n
* @param	bool noRetry \n
*			I: リトライ有無 \n
*
* @return	short -1:Error / 1:char 単位でデータをセット / 2:word 単位でデータをセット
*                  4:long 単位でデータをセット / 8:double 単位でデータをセット
*
* @see		NONE \n
*
* @todo 1.	2016.08.07 APT16-005 8192ワードごとの分割読出し関数新規作成\n
*/	
#define ONE_READ_SIZE 8192	// 1回に読み出すワードサイズ
static short WINAPI ListGetMemData(void *pHandle,PADDRESS_NUM paddressV, void *pVal,long lPoints,long lOffset, int nDataType, bool noRetry )
{
	short nRetSize = 0;
	long lReadSize;
	long lTotalSize;
	WORD *p = (WORD*)pVal;
	
	// 8192ワードより大きい場合は8192ワードに分割して読み出す。
	for( lTotalSize = 0; lTotalSize < lPoints; lTotalSize += lReadSize)
	{
		if( lPoints - lTotalSize >= ONE_READ_SIZE )
		{
			lReadSize = ONE_READ_SIZE;
		}
		else
		{
			lReadSize = lPoints - lTotalSize;
		}
		// メモリ読出し
		nRetSize = IPSSGetMemData(pHandle,paddressV,(void*)&p[lTotalSize],lReadSize,lOffset+lTotalSize, nDataType, noRetry );
		// 戻り値の確認
		if( nRetSize < 0 )
		{
			return nRetSize;
		}
	}
	
	// 読出し単位を返す。
	return nRetSize;
}
	
//////////////////////////////////////////////
/**
* PNLLoadList関数
* リスト用の文字列のロード \n
* @param	void *pHandle \n
*			I: 部品ハンドル\n
*
* @return	BOOL 常に0 \n
*
* @see		NONE \n
*
* @author	98-10-08    普家浩文 \n
*
* @todo 1.	2006.06.29 中国語ｷｰﾎﾞｰﾄﾞ\n
* @todo 2. 	2007.04.13 [NSV700] CJK統合漢字優先順位\n
*								PT動作設定のリストデータは/fr0/dataを見るように変更 \n
* @todo 3.	2016.08.07 APT16-005 8192ワードごとの分割読出し関数新規作成\n
*/	
static BOOL PartsLoadList( void *pHandle )
{
	size_t size;
	WORD wType;
#ifdef _LINUX		// 00.9.27 K.Konomi Long に shortを読み込むとLow/Highが逆転するため修正
	WORD dwPage = 0;
	WORD dwTop = 0;
#else
	DWORD dwPage = 0;
	DWORD dwTop = 0;
#endif
	WORD wLines = 0;
	WORD wLength = 0;
	WORD wMaxPage = 0;
	void *p;
	NUM_NUM_RUN numrTemp1;
	NUM_NUM_RUN numrTemp2;
	PPANEL_CAPTION4 pCaption;
	
	//	Ver.1.00A	[リストのブロック切り替えがずれる]
	char *pc;
	char c2[2];
	
#ifndef _LINUX
	WORD wMode;	// [SAKAUE_2000_10_26]
#endif /* _OS9000 */
	
	short nSysMenu=0;	/* NSV65 */

	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData( pHandle );
	
	wType = (WORD)PARTS_GET_CHARCODE_TYPE(pMem);
	switch(wType)
	{
		case PARTS_CHARCODE_MULTIBYTE:	// マルチバイト
			size = sizeof(char);
			break;
		default:
		case PARTS_CHARCODE_UTF16:		// UTF16
			size = sizeof(WCHAR);
			break;
		case PARTS_CHARCODE_UTF8:		// UTF8
			size = UNIT_SIZE_OF_UTF8;	// UTF8の場合、一文字の最大バイト数は3バイトとなる。
			break;
	}
	
	p = (void *)pMem->pbListBuf;
	numrTemp1 = pMem->numrPage;
	numrTemp2 = pMem->numrTop;
	
	if ( p == NULL )
		return TRUE;
	
	//	Ver.1.00A	[リストのブロック切り替えがずれる]
	wLines = pMem->wMaxLines;				//	最大行数
	wMaxPage = pMem->wMaxPage;				//	最大ページ
	wLength = pMem->wMaxLen;                 //  １行文字列長 
	size = wLines * wLength * size;
	
	//	表示ページ
	dwPage = 0;
	if( pMem->nPageChange ){
		// 2004-05-28	$SWのBCD／バイナリ対応の漏れ修正
#if 1
		short sRet;
		IPSSIsNumrData(&numrTemp1, &dwPage);
		sRet = IPSSCnvIndirectBcdBin(pHandle, TYPE_FILELINE, CNVTYPE_BCD2BIN, &dwPage);
		if(sRet == 0)
#else
			if ( IPSSIsNumrData(&numrTemp1, &dwPage) < 0 )
#endif
			{
				memset(p, 0, size);
				return FALSE;									//	データが無効
			}
	}
	//	先頭行
	dwTop = 0;
	if( pMem->nListTop ){
		// 2004-05-28	$SWのBCD／バイナリ対応の漏れ修正
#if 1
		short sRet;
		IPSSIsNumrData(&numrTemp2, &dwTop);
		sRet = IPSSCnvIndirectBcdBin(pHandle, TYPE_FILELINE, CNVTYPE_BCD2BIN, &dwTop);
		if(sRet == 0)
#else
			if ( IPSSIsNumrData(&numrTemp2, &dwTop) < 0 )
#endif
			{
				memset(p, 0, size);
				return FALSE;									//	データが無効
			}
	}
	
	
	//	範囲チェック
	if ( dwPage >= wMaxPage )
	{
		memset(p, 0, size);
		return FALSE;									//	ページが範囲外 00.12.6 K.Konomi エラーリターンにする
	}
	if ( dwTop >= wLines )
	{
		memset(p, 0, size);
		return FALSE;									//	表示開始行が範囲外 00.12.6 K.Konomi エラーリターンにする
	}
	short lang = IPSSGetCurrentLanguage( pHandle );
	if ( pMem->nLang <= lang ){
		memset(p, 0, size);
		return FALSE;									//	言語番号が範囲外 00.12.6 K.Konomi エラーリターンにする
	}
	pCaption = &pMem->pCaption[lang];
	
	//	共有メモリかファイルか
	switch(pCaption->addressList.nType)
	{
	case TYPE_LOCAL:						//  Local指定
	case TYPE_TAGDEVICE_BYTE:				//  TAGDEVICE_BYTE指定
	case TYPE_TAGDEVICE_WORD:				//  TAGDEVICE_WORD指定
		
		if ( ( size % 2 ) == 0 )
		{
			//	偶数のときはそのまま読む
			// todo 3.	2016.08.07 APT16-005 8192ワードごとの分割読出し関数新規作成
			ListGetMemData(pHandle,(ADDRESS_NUM*)&pCaption->addressList,p,size/2,( size * dwPage ) / 2, CHECK_CHANNEL, false );
#ifndef _LINUX /* テストラン用 */
			// [SAKAUE_2000_10_26]
			// [マルチバイトコード/ユニコードの上位下位8ビットを入れ換える]
			// [Start]
			wMode = IPSSRcDllGetMode(pHandle);
			if(wMode == 7){	// NS-Designer
				WCHAR *wc;
				wc = (WCHAR *)p;
				for(WORD i=0; i<size/2; i++){
					wc[i] = ((WORD)(wc[i] >> 8) & 0xffL) | ((WORD)(wc[i] & 0xffL) << 8);
				}
			}
			// [End]
#endif /* !_OS9000 */
			
			// 2006.05.15	[NSV660]FX対応
			if(PARTS_CHARCODE_MULTIBYTE == wType){	//MultiByteだった場合
				if(IPSSIsCpuLittleEnd(pHandle, (ADDRESS_NUM*)&pCaption->addressList)){
					WCHAR *wc;
					wc = (WCHAR *)p;
					for(WORD i=0; i<size/2; i++){
						wc[i] = ((WORD)(wc[i] >> 8) & 0xffL) | ((WORD)(wc[i] & 0xffL) << 8);
					}
				}
			}
			// Unicode（UTF16/UTF8）の場合は何もしない。
		}
		else
		{
			//	１ページ文字サイズが奇数のときは特別処理
			pc = (char *)p;
			if ( ( ( size * dwPage ) % 2 ) != 0 )
			{
				//	先頭がバイト別れ
				// todo 3.	2016.08.07 APT16-005 8192ワードごとの分割読出し関数新規作成
				ListGetMemData(pHandle,(ADDRESS_NUM*)&pCaption->addressList,pc+1,size/2,( size * dwPage+1 ) / 2, CHECK_CHANNEL, false );
				ListGetMemData(pHandle,(ADDRESS_NUM*)&pCaption->addressList,&c2,1,( size * dwPage-1 ) / 2, CHECK_CHANNEL, false );
#ifdef _LINUX
				*pc = c2[1];
#else /* !_OS9000 テストラン用*/
				*pc = c2[0];
				// [SAKAUE_2000_10_26]
				// [マルチバイトコード/ユニコードの上位下位8ビットを入れ換える]
				// [Start]
				wMode = IPSSRcDllGetMode(pHandle);
				if(wMode == 7){	// NS-Designer
					WCHAR *wc;
					wc = (WCHAR *)(pc+1);
					for(WORD i=0; i<size/2; i++){
						wc[i] = ((WORD)(wc[i] >> 8) & 0xffL) | ((WORD)(wc[i] & 0xffL) << 8);
					}
				}
				// [End]
#endif /* _OS9000 */
			}
			else
			{
#ifdef _LINUX
				//	後がバイト別れ
				//					IPSSVsmGetCW(pHandle, pCaption->addressList.data.lCW + 
				//								( size * dwPage ) / 2, size, p, 0);
				// 2002.02.20 mod by S.Nakata : V200S-002不具合修正
				// サイズ０で読み出しているため、計算式で０となる場合は1要素読み出すようにする
				if( ( size/2 )==0 ) {
					// todo 3.	2016.08.07 APT16-005 8192ワードごとの分割読出し関数新規作成
					ListGetMemData(pHandle,(ADDRESS_NUM*)&pCaption->addressList,p,1,( size * dwPage ) / 2, CHECK_CHANNEL, false );
				} else {
					// todo 3.	2016.08.07 APT16-005 8192ワードごとの分割読出し関数新規作成
					ListGetMemData(pHandle,(ADDRESS_NUM*)&pCaption->addressList,p,size/2,( size * dwPage ) / 2, CHECK_CHANNEL, false );
					//	後がバイト別れ
					ListGetMemData(pHandle,(ADDRESS_NUM*)&pCaption->addressList,p,size/2+1,( size * dwPage ) / 2, CHECK_CHANNEL, false );
				}
#else  /* _OS9000 */
				// [SAKAUE_2000_10_26]
				// [マルチバイトコード/ユニコードの上位下位8ビットを入れ換える]
				// [Start]
				wMode = IPSSRcDllGetMode(pHandle);
				if(wMode == 7){	// NS-Designer
					WCHAR *wc;
					wc = (WCHAR *)p;
					for(WORD i=0; i<size/2+1; i++){
						wc[i] = ((WORD)(wc[i] >> 8) & 0xffL) | ((WORD)(wc[i] & 0xffL) << 8);
					}
				}
				// [End]
#endif  /* _OS9000 */
			}
		}
//=======================================================================================
// [NSV3 Porting] <SWAP required for list handling (reading in case of string display)>
//=======================================================================================
#ifdef _LINUX
		if(PARTS_CHARCODE_MULTIBYTE == wType||PARTS_CHARCODE_UTF8== wType)
		{
			for (int j=0; j<size ; j+=2) {
			char temp = pMem->pbListBuf[j];
			pMem->pbListBuf[j] = pMem->pbListBuf[j+1];
			pMem->pbListBuf[j+1] = temp;
			}
		}
#endif
		
		break;
	case TYPE_FILE :			       	 	//  ファイル名指定 
		//	ファイルが指定してあるか？
		if ( pCaption->addressList.nType != TYPE_FILE )
			return TRUE;							//	設定なし
		
		// Y.Tsuji 95対応 >>
		{	
			TCHAR szFileName[(_MAX_PATH+1)*2];
#ifndef _UNICODE
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR *)pCaption->addressList.data.szFile,
				-1, szFileName, FILE_NAME_MAX+1, NULL, NULL);
#else
			_tcscpy(szFileName, pCaption->addressList.data.szFile);
#endif
			memset( p,0,size );		// まずエリアを全部ｸﾘｱしておく 2000.3.3
			if( pMem->nIndirectFile ){
				if( GetFileName( pHandle, szFileName ) == 0 ){
					memset( p,0,size );
					return TRUE;	
				}
				int i;
				for(i=0;i<(int)_tcslen(szFileName);i++){
					if(szFileName[i] == '\\') break;		// パス指定あり
				}
				if(i < (int)_tcslen(szFileName)){		// パス指定あり
					PartsGetFileText(p, NULL,
						szFileName, 
						(WORD)dwPage, wLines, wLength, wType,0);
				} else {								// パス指定なし
#ifdef _LINUX /* システム画面時のシステム用パス参照用 2000.06.03 */
					nSysMenu = IPSSIsSystemMenu( pHandle,-1 );
					if( nSysMenu == 1 || nSysMenu == 2) {
						TCHAR	szWk[16] = {0};
						GetUseListForSysPage( pHandle, nSysMenu, szWk );
						PartsGetFileText(p, szWk, szFileName, 
								(WORD)dwPage, wLines, wLength, wType,nSysMenu);
					}
					else
#endif /*OS9000*/
						PartsGetFileText(p, IPSSGetProjectPath(pHandle),
						szFileName, 
						(WORD)dwPage, wLines, wLength, wType,0);
				}
			}else{
#ifdef _LINUX /* システム画面時のシステム用パス参照用 2000.06.03 */
				nSysMenu = IPSSIsSystemMenu( pHandle,-1 );
				/// todo 1. 2006.06.29 中国語ｷｰﾎﾞｰﾄﾞでﾘｽﾄを使用しているため、ｼｽﾃﾑ用POPUPかどうか確認する
				if( nSysMenu == 0 ) {
					if(IPSSIsPopupPage( pHandle, IPSSGetMyPageNo(pHandle) )==2) {
						nSysMenu=2;			// /fr0/dataﾌｫﾙﾀﾞに格納する
					}
				}
				
				TCHAR	szWk[16] = {0};
				if( nSysMenu == 1 || nSysMenu == 2) {
					GetUseListForSysPage( pHandle, nSysMenu, szWk );
					PartsGetFileText(p, szWk, szFileName, 
							(WORD)dwPage, wLines, wLength, wType,nSysMenu);
				}
				else
#endif /*OS9000*/
					PartsGetFileText(p, IPSSGetProjectPath(pHandle),
					szFileName, 
						(WORD)dwPage, wLines, wLength, wType,nSysMenu);
			}
		}
		// << Y.Tsuji 95対応
		break;
	}
	return TRUE;
}

/**
* リストファイル名の取得を行う関数である。 \n
* @param	void *pHandle \n
*			I: 部品ハンドル\n
* @param	TCHAR *pszFileName (関数呼び元で定義されいている)\n
*			O:リストファイル名 \n
* @return	int 1:正常終了／0:エラー \n
* @see		NONE \n
* @note		2004-04-26 NSV6 BCD／BIN対応 \n
* @todo 1. 2006.12.26 : APT06-066 不具合修正
*/
static WORD GetFileName( void *pHandle, TCHAR *pszFileName )
{
	TCHAR szLine[1025];
	TCHAR szFilePath[_MAX_PATH+1];
	FILE *fp = NULL;
	PRUNPARTSSTRUCT		pData;
	pData = (PRUNPARTSSTRUCT)IPSSGetMyData( pHandle );
	WORD wHeader = 0;
	WORD wData = 0;
#ifndef _LINUX
//2000/09/05 R-574 最後の行に改行がないと画像が表示されない Modified by Y.Tsuji.
	int len = 0;
//2000/09/05 R-574 最後の行に改行がないと画像が表示されない End;
#else /* _OS9000 */
	char	cLine[1025];
	char	cFileWk[_MAX_PATH];
	short	nSysMenu=0;	/* NSV65 */
#endif /*OS9000*/

	/// todo 1. モニタ値がセットされたかどうか確認する処理追加
	if (IPSSIsNumrSet(&pData->numrIndirectFile)){
	IPSSIsNumrData(&pData->numrIndirectFile, &wData);
 	}else{
		return 0;					// 値がまだ未設定のため抜ける
	}

// 2004-04-27	$SWのBCD／バイナリ対応
	short sRet = IPSSCnvIndirectBcdBin(pHandle, TYPE_FILELINE, CNVTYPE_BCD2BIN, &wData);
	if(sRet == 0){
		return 0;
	}

	if( wData == 0 ) return 0;
	
#ifdef _LINUX
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pszFileName,
								-1, cFileWk, _MAX_PATH, NULL, NULL);
/*	_stprintf( szFilePath,TEXT("%s/%s"),MAKE_PROJ_PATH_APTR1,cFileWk ); */
	nSysMenu = IPSSIsSystemMenu( pHandle,-1 );
	if ( nSysMenu == 1 ){
		_stprintf( szFilePath, ("/r0/%s"), cFileWk );
	}
	else if ( nSysMenu == 2 ){
		_stprintf( szFilePath, ("/fr0/data/%s"), cFileWk );
	}else{
		_stprintf( szFilePath, ("%s"),FromPathCheck(cFileWk, 0) );
	}
#else /*OS9000*/
	_stprintf( szFilePath,TEXT("%s\\%s"),IPSSGetProjectPath( pHandle ),pszFileName );
#endif /*OS9000*/
	
#ifdef _WIN32_WCE
	fp = wfopen( szFilePath, TEXT("rb") );
#else
#ifdef _LINUX
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)szFilePath,
								-1, cFileWk, _MAX_PATH, NULL, NULL);
	fp = fopen( cFileWk, "rb" );
#else /*OS9000*/
	fp = _tfopen( szFilePath, TEXT("rb") );
#endif /*OS9000*/
#endif

	if( fp == NULL ) return 0;
	if( fread( &wHeader,sizeof(WORD),1,fp ) != 1 ){
		fclose(fp);
		return 0;
	}
#ifdef CPU_BIGEND
	IPSSChgEndian16( (short *)&wHeader );
#endif /*CPU_BIGEND*/
	fclose(fp);
#ifdef _WIN32_WCE
	fp = wfopen( szFilePath, TEXT("rt") );
#else
#ifdef _LINUX
	fp = fopen( cFileWk, "r" );
#else /*OS9000*/
	fp = _tfopen( szFilePath, TEXT("rt") );
#endif /*OS9000*/
#endif
	if( fp == NULL ){
		return 0;
	}
	if( wHeader == 0xFEFF ){		// unicode file
#ifndef _UNICODE		// multibyteではサポートしない
		fclose(fp);
		return 0;
#else
#ifdef _LINUX
		while( fgets( cLine, 1024, fp ) != NULL ){
#else /*OS9000*/
		while( fgetws( szLine, 1024, fp ) != NULL ){
#endif /*OS9000*/
			wData--;
#ifdef _LINUX
			cLine[strlen(cLine)-1] = 0;
#else /*OS9000*/
			szLine[_tcslen(szLine)-1] = 0;
#endif /*OS9000*/
			szLine[_tcslen(szLine)-2] = 0;
			if( wData == 0 ) break;
		}
		fclose(fp);
		if( wData != 0 ) return 0;
#ifdef _LINUX
		MultiByteToWideChar( CP_ACP, 0, cLine, -1, pszFileName, _MAX_PATH );
#else /*OS9000*/
		_tcscpy( pszFileName, szLine );
#endif /*OS9000*/
#endif
	} else {
		char szLinec[1025];
		while( fgets( szLinec, 1024, fp ) != NULL ){
			wData--;
//			printf("sLen = %d\n",strlen(szLinec));
#ifndef _LINUX
//2000/09/05 R-574 Unicodeのファイルを読み込むと表示されない Modified by Y.Tsuji.
//			szLine[_tcslen(szLine)-2] = 0;
			szLine[1024] = _T('\0');

			len = _tcslen(szLine) - 1;
			if (szLine[len] == _T('\n')) {
				szLine[len] = _T('\0');
			}
//2000/09/05 R-574 Unicodeのファイルを読み込むと表示されない End;
#else /* !_OS9000 */
//	2000.5.29
/* 0x0Dの次の0x0Aが先頭に入る場合があるのでその時は補正 2002.04.08 T.Shimizu */
			szLinec[1024] = 0;
			if ( szLinec[0]==0x0A ){
				memmove( &szLinec[0], &szLinec[1], strlen(szLinec) );
			}
			szLinec[strlen(szLinec)] = 0;
			if ( szLinec[(strlen(szLinec)-1)] < 0x20 ){
				szLinec[strlen(szLinec)-1] = 0;
			}
//			szLinec[strlen(szLinec)-1] = 0;
//			fseek(fp,1,SEEK_CUR);
#endif /* !_OS9000 */
//	2000.5.29
//		printf("szLinec = %s,wData= %d\n",szLinec,wData);
			if( wData == 0 ) break;
		}
		fclose(fp);
		if( wData != 0 ) return 0;
		if(strlen(szLinec)==0) return 0;
#ifdef _UNICODE
		MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (char*)szLinec,-1,(WCHAR*) szLine, 1024);
#else
		_tcscpy(szLine,szLinec);
#endif
		_tcscpy( pszFileName, szLine );
	}
	return 1;
}

// MODULE   : PLNGetFileText
// ABSTRACT : ファイルのリストデータをバッファに取得
// FUNCTION : 
// NOTE     : ユニコード未対応
// RETURN   : TRUE(1)	成功
//			: FALSE(0)	失敗
// CREATE   : 98-10-13    T.Sota
// UPDATE   : none
/*
 * @todo 1. 2005.10.08 [NSV627] nSysMenu=1->/r0,nSysMenu=2->/fr0/dataに格納
**/
static int PartsGetFileText(void *pvBuf, _TCHAR *ptcPath, _TCHAR *ptcTextFile, 
					WORD wPage, WORD wLines, WORD wLength, WORD wType, short nSysMenu)
{
	_TCHAR szFullPath[_MAX_PATH];
	FILE *fp;
	WORD wHeader;

#ifdef _LINUX
	/* システムメニュー内では/r0を参照することを考慮 2001.05.20 T.Shimizu */
	/* NSV65:拡張システム画面内では/fr0/dataを参照する */
	if( ((ptcPath!=NULL) && (ptcPath[1]=='r') && (ptcPath[2]=='0')) ||
		((ptcPath!=NULL) && (ptcPath[1]=='f') && (ptcPath[2]=='r') && (ptcPath[3]=='0')) ||
		(nSysMenu ==2) ){
		TCHAR	szWk[2];
		_stprintf( szWk, ("/") );
		_tcscpy( szFullPath, ptcPath );
		_tcscat( szFullPath, szWk );
		_tcscat( szFullPath, ptcTextFile );
	}else{
		char szTemp[64];
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)ptcTextFile,
							-1, szTemp, FONT_NAME_LENGTH+1, NULL, NULL);
		_stprintf(szFullPath, ("%s"), FromPathCheck(szTemp, 0) );
	}
#else /*OS9000*/
	if( ptcPath != NULL )
		_stprintf(szFullPath, TEXT("%s\\%s"), ptcPath, ptcTextFile);
	else
		_stprintf(szFullPath, TEXT("%s"), ptcTextFile);
#endif /*OS9000*/
#ifdef _WIN32_WCE
	if((fp = wfopen(szFullPath,TEXT("rb"))) == NULL)
		return(FALSE);
#else
#ifdef _LINUX
	char  cFullPath[_MAX_PATH];
	WideCharToMultiByte(CP_ACP, 0, szFullPath,
						-1, (LPSTR)cFullPath, _MAX_PATH, NULL, NULL);
	if((fp = fopen(cFullPath,"rb")) == NULL)
		return(FALSE);
#else /* OS9000 */
	if((fp = _tfopen(szFullPath,TEXT("rb"))) == NULL)
		return(FALSE);
#endif /* OS9000 */
#endif
	if( fread( &wHeader,sizeof(WORD),1,fp ) != 1 ){
		fclose(fp);
		return(FALSE);
	}
	fseek(fp,0,SEEK_SET);
#ifdef CPU_BIGEND
	IPSSChgEndian16( (short *)&wHeader );
#endif /*CPU_BIGEND*/

	// 読み出し元ファイルの文字コード判別を行います。
	int	nUnicodeIdForSourceFile=GetSourceFileCharCode( fp, wHeader );
	switch(nUnicodeIdForSourceFile)
	{
		case PARTS_CHARCODE_MULTIBYTE:	// ファイルの文字コードがマルチバイト
			// ファイルポインタを先頭にセットする。
			fseek(fp,0,SEEK_SET);
			SetMultiByteFileToBuffer( fp, pvBuf, wPage, wLines, wLength, wType );
			break;
		default:
		case PARTS_CHARCODE_UTF16:		// ファイルの文字コードがUTF16
			// ファイルポインタをヘッダを飛ばしたところにセットする。
			fseek(fp,sizeof(WCHAR),SEEK_SET);
			SetUTF16FileToBuffer( fp, pvBuf, wPage, wLines, wLength, wType );
			break;
		case PARTS_CHARCODE_UTF8:		// ファイルの文字コードがUTF8
			// ファイルポインタをヘッダを飛ばしたところにセットする。
			fseek(fp,3,SEEK_SET);	// ちなみに、ここは3byte固定のため、UNIT_SIZE_OF_UTF8では、あえて置き換えない。
			SetUTF8FileToBuffer( fp, pvBuf, wPage, wLines, wLength, wType );
			break;
	}
	fclose(fp);
	return(TRUE);
}




/**
* リストファイルの文字コードを判別する関数 \n
* @param	FILE*	fp \n
*			I: 判別対象となるファイルのハンドル\n
* @param	WORD	wHeader\n
*			I: ファイルの先頭2byte（ヘッダ） \n
* @return	PARTS_CHARCODE_MULTIBYTE/PARTS_CHARCODE_UTF16/PARTS_CHARCODE_UTF8 \n
* @see		NONE \n
* @note		2009.11.27 N.II 関数化 \n
* @todo
*/
static int	GetSourceFileCharCode( 	FILE *fp, WORD wHeader )
{
	int		i=0;
	int		nUnicodeIdForSourceFile=PARTS_CHARCODE_MULTIBYTE;
	char	c=0;

	if(wHeader == 0xfeff)
	{	// UTF16
		nUnicodeIdForSourceFile=PARTS_CHARCODE_UTF16;
	}
	else
	{
		// ファイルがUTF8かどうかを確認。先頭から0xEF, 0xBB, 0xBFのデータならUTF8として扱う。
		for(i=0;i<3;i++)
		{
			if( fread( &c,sizeof(char),1,fp ) != 1 )
			{
				// ファイル読み出しに失敗した場合は、マルチバイトファイルとして扱う。
				break;
			}
			if((0==i) && ((unsigned char)0xEF == (unsigned char)c))
			{
				continue;
			}
			else if((1==i) && ((unsigned char)0xBB == (unsigned char)c))
			{
				continue;
			}
			else if((2==i) && ((unsigned char)0xBF == (unsigned char)c))
			{
				continue;
			}
			else
			{
				break;
			}
		}
		// データが3byte読めたか、確認する。読めていたらUTF8のファイルということ。
		if(3==i)
		{	// UTF8ファイルの場合
			nUnicodeIdForSourceFile=PARTS_CHARCODE_UTF8;
		}
		else
		{	// マルチバイトファイルの場合
			// 何もしない。default値を返す。
		}
	}
	return nUnicodeIdForSourceFile;
}


/**
* マルチバイトのファイルからデータを読み出し、設定にあったデータに変換する関数 \n
* @param	FILE*	fp \n
*			I: 判別対象となるファイルのハンドル\n
*			void*	pvBuf \n
*			O: 変換後のデータを返すためのポインタ
*			WORD wPage \n
*			I: リストのページ番号 \n
*			WORD wLines \n
*			I: リストの行番号 \n
*			WORD wLength \n
*			I: リストの1行あたりの文字数 \n
*			WORD wType \n
*			I: リストの文字コード設定（PARTS_CHARCODE_MULTIBYTE/PARTS_CHARCODE_UTF16/PARTS_CHARCODE_UTF8） \n
* @return	void \n
* @see		NONE \n
* @note		2009.11.27 N.II 関数化 \n
* @todo
*/
static	void SetMultiByteFileToBuffer( FILE* fp, void* pvBuf, WORD wPage, WORD wLines, WORD wLength, WORD wType )
{
// 2002-01-30	Start	H.Ishii
// APT20-231対応
// ラテン文字コードは0xffも使用しているので、fgetcの返値をcharで受け取ると
// EOF(intで-1)との区別がつかない
// fgetcの返値をintで受けて、EOFの判断はintでするように変更
	/// 2002.08.21 mod by S.Nakata
	/// APT02-032不具合対応：iCharを初期化していないため、iCharに-1(EOF)が入っている場合がある
	int 	iChar = 0;				// データ読み出し用バッファ
	short	i=0;					// 行カウンタ
	short	j=0;					// 文字カウンタ
	WORD	numOfChars=wLength;		// 文字数保存用
	char*	cBuf = (char *)pvBuf;	// データ保存先
	WCHAR	wConv[1024];			// データ変換用バッファ
	short	nEof=0;					// ファイル終了フラグ
	short	nNewline=0;				// 改行フラグ
	char	c=0;					// データ読み出し用バッファ

	// 部品のUnicode設定を確認します。
	switch(wType)
	{
		case PARTS_CHARCODE_MULTIBYTE:	// 設定がマルチバイト
			// MultiByteならwLengthは変更しません。
			break;
		default:
		case PARTS_CHARCODE_UTF16:		// 設定がUTF16
			wLength *= sizeof(WCHAR);		// 1文字2バイトとして扱います。
			break;
		case PARTS_CHARCODE_UTF8:		// 設定がUTF8
			wLength *= UNIT_SIZE_OF_UTF8;	// 1文字3バイトとして扱います。
			break;
	}

	for( i = 0; i < wPage*wLines; i++ ){
		do{
			iChar = fgetc(fp);
			c = (char)(iChar & 0xff);
		}while( c != '\n' && iChar != EOF);			// 改行かファイルの終了でLoopから抜ける。
	}
	// 改行で抜けてきた場合（ファイルが終わっていない場合）
	if( iChar != EOF ){
		for(i = 0; i < wLines && nEof != 1; i++){
			nNewline = 0;
			for( j = 0; j < wLength; j++){
				iChar = fgetc(fp);
				c = (char)(iChar & 0xff);
//========================================================================================
//  [NSV3 Porting] : line feed changes
//========================================================================================
#ifdef _LINUX /* 復帰改行コードの取り除き処理 */
				if ( c == 0x0A ){	//[NSV3 Porting]:: Line feed on Linux is \n
					c = '\0';
					nNewline = 1;
				}
				if ( c == 0x0A && j == 0 ){
					j = -1;
					continue;
				}
#else /*OS9000*/
				if( c == 0x0d)
					c = '\0';
				if( c == '\n'){
					c = '\0';
					nNewline = 1;
				}
#endif /*OS9000*/
				if( iChar == EOF ){
					c = '\0';
					nNewline = 1;
					nEof = 1;
				}
				cBuf[i*wLength+j] = c;
				if( nNewline == 1 || nEof == 1 )
					break;
			}
			if( nNewline == 0 ){	// 1行読み込む前にバッファが一杯になった場合
				do{
					iChar = fgetc(fp);
					c = (char)(iChar & 0xff);
				}while( c != '\n' && iChar != EOF );
				if( iChar == EOF )
					nEof = 1;
			}
			switch(wType)
			{
				case PARTS_CHARCODE_MULTIBYTE:	// 設定がマルチバイト
					// 元ファイルがマルチバイトで、かつ、設定もマルチバイトの場合は何もしません。そのままデータを渡します。
					break;
				default:
				case PARTS_CHARCODE_UTF16:		// 設定がunicode(UTF16)
					// マルチバイトをUTF16に変換します。
					memset(wConv,0,sizeof(wConv));
					MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (char*)&cBuf[i*wLength],wLength,(WCHAR*)wConv, 1024);
					// バッファを再利用するため、クリアします。
					memset((char*)&cBuf[i*wLength],0,wLength);
					memcpy(&cBuf[i*wLength],wConv,wLength);
					break;
				case PARTS_CHARCODE_UTF8:		// 設定がunicode(UTF8)
					// マルチバイトをUTF8に変換します。
					memset(wConv,0,sizeof(wConv));
					MultiByteToWideChar( CP_ACP, 0, (char*)&cBuf[i*wLength],wLength,(WCHAR*)wConv, 1024);
					// バッファを再利用するため、クリアします。
					memset((char*)&cBuf[i*wLength],0,wLength);
					// 設定がUTF8の場合、最大ケース（3byte）でファイルからデータを読んでいるが、1文字が1or2byteの場合もあるので、読み出し時には文字数制限をかけることが出来ない。
					// そのため、変換時に文字数で制限をかける。
					WideCharToMultiByte( CP_UTF8, 0, (WCHAR*)wConv, numOfChars, &cBuf[i*wLength], wLength+1, NULL, NULL);	// +1はNULL文字分
					break;
			}
		}
	}
// 2002-01-30	End
}

/**
* UTF16のファイルからデータを読み出し、設定にあったデータに変換する関数 \n
* @param	FILE*	fp \n
*			I: 判別対象となるファイルのハンドル\n
*			void*	pvBuf \n
*			O: 変換後のデータを返すためのポインタ
*			WORD wPage \n
*			I: リストのページ番号 \n
*			WORD wLines \n
*			I: リストの行番号 \n
*			WORD wLength \n
*			I: リストの1行あたりの文字数 \n
*			WORD wType \n
*			I: リストの文字コード設定（PARTS_CHARCODE_MULTIBYTE/PARTS_CHARCODE_UTF16/PARTS_CHARCODE_UTF8） \n
* @return	void \n
* @see		NONE \n
* @note		2009.11.27 N.II 関数化 \n
* @todo
*/
static	void SetUTF16FileToBuffer( FILE* fp, void* pvBuf, WORD wPage, WORD wLines, WORD wLength, WORD wType )
{
	WCHAR*	wcBuf = (WCHAR *)pvBuf;
	char*	cBuf=(char*)wcBuf;
	char	cConv[1024];
	WCHAR	wc=0;
	WORD	numOfChars=wLength;		// 文字数保存用
	short	i=0;					// 行カウンタ
	short	j=0;					// 文字カウンタ
	short	nNewline=0;				// 改行フラグ
	short	nEof=0;					// ファイル終了フラグ
	short	nRead=0;				// データ読み込み用バッファ

	switch(wType)
	{
		case PARTS_CHARCODE_MULTIBYTE:	// 設定がマルチバイト
			wLength = (wLength+1)/sizeof(WCHAR);		// マルチバイトの場合1文字1byteとして考える。ただし、この関数では文字基本サイズが2byteのため、2で割ってやる必要がある。あまりは+1して偶数バイトに丸める方向で考える。
			break;
		default:
		case PARTS_CHARCODE_UTF16:		// 設定がUTF16
			//UTF16の場合はそのままのサイズ
			break;
		case PARTS_CHARCODE_UTF8:		// 設定がUTF8
			wLength *= UNIT_SIZE_OF_UTF8;	// UTF8の場合は1文字3byteで計算する。
			wLength = (wLength+1)/sizeof(WCHAR);		// ただし、この関数では文字基本サイズが2byteのため、2で割ってやる必要がある。あまりは+1して偶数バイトに丸める方向で考える。
			break;
	}
	// 開始ページが指定されている場合、データを読み飛ばします。
	for( i = 0; i < wPage*wLines; i++ ){
		do{
#ifdef _WIN32_WCE
			nRead = fread(&wc,sizeof(WCHAR),1, fp);
			if( nRead == 0 ) wc = WEOF;
#else
#ifdef _LINUX
			nRead = fread(&wc,sizeof(WCHAR),1, fp);
#ifdef CPU_BIGEND
			IPSSChgEndian16( (short *)&wc );
#endif /*CPU_BIGEND*/
			if( nRead == 0 ) wc = WEOF;
#else /*OS9000*/
			wc = fgetwc(fp);
#endif /*OS9000*/
#endif
		}while( wc != TEXT('\n') && wc != WEOF);
	}

	// データを読み飛ばしても、まだファイルが終わってない場合、データがあるものとして処理を行います。
	if( wc != WEOF ){
		nEof = 0;
		// リストに必要な行数か、もしくはファイルの最後までを読み出します。
		for(i = 0; i < wLines && nEof != 1; i++){
			nNewline = 0;	// ここから新しい行の処理なので、フラグをリセットします。
			// 文字数分だけloopをまわします。
			//========================================================================================
			//  [NSV3 Porting] :planio 251 hang issue
			//========================================================================================
#ifndef _LINUX
			for( j = 0; j < (wLength+1); j++){	//NSV3 porting: to resolve planio 251 : hung issue
#else
			for( j = 0; j < wLength; j++){
#endif
#ifdef _WIN32_WCE
				nRead = fread(&wc,sizeof(WCHAR),1, fp);
				if( nRead == 0 ) wc = WEOF;
#else
#ifdef _LINUX
				nRead = fread(&wc,sizeof(WCHAR),1, fp);
#ifdef CPU_BIGEND
				IPSSChgEndian16( (short *)&wc );
#endif /*CPU_BIGEND*/
				if( nRead == 0 ) wc = WEOF;
//printf( "%04X ", wc );
#else /*OS9000*/
				wc = fgetwc(fp);
#endif /*OS9000*/
#endif
#ifdef _LINUX
				/* 復帰改行コードの取り除き処理 */
				if ( wc == 0x000A && j == 0 ){
					j = -1;
					continue;
				}
#ifndef _LINUX
				if( wc == 0x000A ){		//NSV3 porting: to resolve planio 251 hung issue
#else
				if( wc == 0x000D ){
#endif
					wc = NULL;
					nNewline=1;
				}
#else /*OS9000*/
				if( wc == 0x0d)
					wc = NULL;
				if( wc == TEXT('\n') ){
					wc = NULL;
					nNewline++;
				}
#endif /*OS9000*/

				if( wc == 0xFFFF)//(short)WEOF ) //NSV3 Porting:: to resolve planio 251.
				{
					wc = NULL;
					nNewline=1;
					nEof = 1;
				}
				// ファイルから読んだデータをbufferに保存します。
				wcBuf[(i*wLength)+j]=wc;
				if( nNewline == 1 || nEof == 1 )
					break;
			}

			if( nNewline == 0 ){
				do{
#ifdef _WIN32_WCE
					nRead = fread(&wc,sizeof(WCHAR),1, fp);
					if( nRead == 0 ) wc = WEOF;
#else
#ifdef _LINUX
					nRead = fread(&wc,sizeof(WCHAR),1, fp);
#ifdef CPU_BIGEND
					IPSSChgEndian16( (short *)&wc );
#endif /*CPU_BIGEND*/
					if( nRead == 0 ) wc = WEOF;
#else /*OS9000*/
					wc = fgetwc(fp);
#endif /*OS9000*/
#endif
#ifdef _LINUX
				}while( wc != TEXT('\n') && wc != (WCHAR)WEOF );	//NSV3 porting: to resolve planio 251 hung issue
#else
				}while( wc != TEXT('\n') && wc != WEOF );
#endif
				if( wc == WEOF )
					nEof = 1;
			}
			switch(wType)
			{
				case PARTS_CHARCODE_MULTIBYTE:	// 設定がマルチバイト
					memset(cConv,0,sizeof(cConv));
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)&wcBuf[i*wLength],wLength, cConv, 1024, NULL, NULL);
					memset(&wcBuf[i*wLength],0,wLength*sizeof(WCHAR));	// clear buffer
					memcpy(&cBuf[i*numOfChars],cConv,numOfChars);	// copy data
					break;
				default:
				case PARTS_CHARCODE_UTF16:		// 設定がUTF16
					// 設定がUTF16でファイルもUTF16なら何もしません。
					break;
				case PARTS_CHARCODE_UTF8:		// 設定がUTF8
					memset(cConv,0,sizeof(cConv));
					// 設定がUTF8の場合、最大ケース（3byte）でファイルからデータを読んでいるが、1文字が1or2byteの場合もあるので、読み出し時には文字数制限をかけることが出来ない。
					// そのため、変換時に文字数で制限をかける。
					WideCharToMultiByte(CP_UTF8, 0, (WCHAR*)&wcBuf[i*wLength],numOfChars, cConv, 1024, NULL, NULL);
					memset(&wcBuf[i*wLength],0,wLength*sizeof(WCHAR));	// clear buffer
					memcpy(&cBuf[i*numOfChars*UNIT_SIZE_OF_UTF8],cConv,numOfChars*UNIT_SIZE_OF_UTF8);
					break;
			}
		}
	}
}

/**
* UTF8のファイルからデータを読み出し、設定にあったデータに変換する関数 \n
* @param	FILE*	fp \n
*			I: 判別対象となるファイルのハンドル\n
*			void*	pvBuf \n
*			O: 変換後のデータを返すためのポインタ
*			WORD wPage \n
*			I: リストのページ番号 \n
*			WORD wLines \n
*			I: リストの行番号 \n
*			WORD wLength \n
*			I: リストの1行あたりの文字数 \n
*			WORD wType \n
*			I: リストの文字コード設定（PARTS_CHARCODE_MULTIBYTE/PARTS_CHARCODE_UTF16/PARTS_CHARCODE_UTF8） \n
* @return	void \n
* @see		NONE \n
* @note		2009.11.27 N.II 関数化 \n
* @todo
*/
static	void SetUTF8FileToBuffer( FILE* fp, void* pvBuf, WORD wPage, WORD wLines, WORD wLength, WORD wType )
{
// 2002-01-30	Start	H.Ishii
// APT20-231対応
// ラテン文字コードは0xffも使用しているので、fgetcの返値をcharで受け取ると
// EOF(intで-1)との区別がつかない
// fgetcの返値をintで受けて、EOFの判断はintでするように変更
	/// 2002.08.21 mod by S.Nakata
	/// APT02-032不具合対応：iCharを初期化していないため、iCharに-1(EOF)が入っている場合がある
	int 	iChar = 0;				// データ読み出し用バッファ
	short	i=0;					// 行カウンタ
	short	j=0;					// 文字カウンタ
	WORD	numOfChars=wLength;		// 文字数保存用
	char*	cBuf = (char *)pvBuf;	// データ保存先
	WCHAR	wConv[1024];			// データ変換用バッファ
	short	nEof=0;					// ファイル終了フラグ
	short	nNewline=0;				// 改行フラグ
	char	c=0;					// データ読み出し用バッファ

	// 部品のUnicode設定を確認します。
	switch(wType)
	{
		case PARTS_CHARCODE_MULTIBYTE:	// 設定がマルチバイト
			// MultiByteならwLengthは変更しません。
			break;
		default:
		case PARTS_CHARCODE_UTF16:		// 設定がUTF16
			wLength *= sizeof(WCHAR);		// 1文字2バイトとして扱います。
			break;
		case PARTS_CHARCODE_UTF8:		// 設定がUTF8
			wLength *= UNIT_SIZE_OF_UTF8;	// 1文字3バイトとして扱います。
			break;
	}

	for( i = 0; i < wPage*wLines; i++ ){
		do{
			iChar = fgetc(fp);
			c = (char)(iChar & 0xff);
		}while( c != '\n' && iChar != EOF);			// 改行かファイルの終了でLoopから抜ける。
	}
	// 改行で抜けてきた場合（ファイルが終わっていない場合）
	if( iChar != EOF ){
		for(i = 0; i < wLines && nEof != 1; i++){
			nNewline = 0;
			for( j = 0; j < wLength; j++){
				iChar = fgetc(fp);
				c = (char)(iChar & 0xff);
//========================================================================================
//  [NSV3 Porting] : Line carriage change
//========================================================================================
#ifdef _LINUX /* 復帰改行コードの取り除き処理 */
#ifndef _LINUX				// NSV3 Porting: for linux, line feed and carriage return are different
				if ( c == 0x0D ||  c == 0x0A){
#else
				if ( c == 0x0D){
#endif
					c = '\0';
					nNewline = 1;
				}
				if ( c == 0x0A && j == 0 ){
					j = -1;
					continue;
				}
#else /*OS9000*/
				if( c == 0x0d)
					c = '\0';
				if( c == '\n'){
					c = '\0';
					nNewline = 1;
				}
#endif /*OS9000*/
				if( iChar == EOF ){
					c = '\0';
					nNewline = 1;
					nEof = 1;
				}
				// バイト数をカウントしながら、バッファに入るのであれば、入れていく。
		        if ( (c & 0x80) == 0x00)
				{	// 最上位ビット= 0なら1byteデータ
					cBuf[i*wLength+j] = c;
				} else if ( ( c & 0xe0) == 0xc0)
				{ 	// 上位3ビット = 110なら2byteデータ
					// データをバッファに入れる前に入るかどうかをチェックする。
					if((j+2)>wLength)
					{	// 入らないなら、次のデータも含めて読み捨てて、読み捨てた分、カウンタを増やす。
						iChar = fgetc(fp);
						j++;
					}
					else
					{	// 入るならデータを入れる。
						cBuf[i*wLength+j] = c;
						iChar = fgetc(fp);
						c = (char)(iChar & 0xff);
						j++;
						cBuf[i*wLength+j] = c;
					}
				} else if ( ( c & 0xf0) == 0xe0)
				{	// 上位4ビット = 1110なら3byteデータ
					// データをバッファに入れる前に入るかどうかをチェックする。
					if((j+3)>wLength)
					{	// 入らないなら、次のデータも含めて読み捨てて、読み捨てた分、カウンタを増やす。
						iChar = fgetc(fp);
						iChar = fgetc(fp);
						j+=2;
					}
					else
					{
						cBuf[i*wLength+j] = c;
						iChar = fgetc(fp);
						c = (char)(iChar & 0xff);
						j++;
						cBuf[i*wLength+j] = c;
						iChar = fgetc(fp);
						c = (char)(iChar & 0xff);
						j++;
						cBuf[i*wLength+j] = c;
					}
				} else
				{	// 不正データ（未対応データ）
					// 未対応データはバッファに入れずに読み捨てる。
				}
				if( nNewline == 1 || nEof == 1 )
					break;
			}
			if( nNewline == 0 ){	// 1行読み込む前にバッファが一杯になった場合
				do{
					iChar = fgetc(fp);
					c = (char)(iChar & 0xff);
				}while( c != '\n' && iChar != EOF );
				if( iChar == EOF )
					nEof = 1;
			}
			switch(wType)
			{
				case PARTS_CHARCODE_MULTIBYTE:	// 設定がマルチバイト
					// UTF8をマルチバイトに変換します。
					memset(wConv,0,sizeof(wConv));
					MultiByteToWideChar( CP_UTF8, 0, (char*)&cBuf[i*wLength],-1,(WCHAR*)wConv, 1024);
					// バッファを再利用するため、クリアします。
					memset((char*)&cBuf[i*wLength],0,wLength);
					WideCharToMultiByte( CP_ACP, 0, (WCHAR*)wConv, -1, &cBuf[i*wLength], wLength, NULL, NULL);
					break;
				default:
				case PARTS_CHARCODE_UTF16:		// 設定がunicode(UTF16)
					// UTF8をUTF16 に変換します。
					memset(wConv,0,sizeof(wConv));
					MultiByteToWideChar( CP_UTF8, 0, (char*)&cBuf[i*wLength],-1,(WCHAR*)wConv, 1024);
					// バッファを再利用するため、クリアします。
					memset((char*)&cBuf[i*wLength],0,wLength);
					memcpy(&cBuf[i*wLength],wConv,wLength);
					break;
				case PARTS_CHARCODE_UTF8:		// 設定がunicode(UTF8)
					// 元ファイルがUTF8の場合で、かつ、設定もUTF8の場合文字数制限のみチェックします。UTF8の場合、文字単位が3byteだが、1文字1byteの場合もあるので、文字数で制限をかけないと、設定文字数以上の文字データが入ってしまう可能性がある。
					memset(wConv,0,sizeof(wConv));
					MultiByteToWideChar( CP_UTF8, 0, (char*)&cBuf[i*wLength],-1,(WCHAR*)wConv, 1024);
					// バッファを再利用するため、クリアします。
					memset((char*)&cBuf[i*wLength],0,numOfChars*UNIT_SIZE_OF_UTF8);
					// 文字数を制限しつつ、UTF8に戻します。ここでやりたいことは制限文字数で文字列を切ることなので、他によい方法があれば、そちらをとってもかまいません。
					WideCharToMultiByte( CP_UTF8, 0, (WCHAR*)wConv, numOfChars, &cBuf[i*wLength], wLength+1, NULL, NULL);	// +1はNULL文字分
					break;
			}
		}
	}
// 2002-01-30	End
}
