// @(h) DBlkCsvData.cpp 
/*
//
//	データブロック用のＣＳＶファイル処理のユーティリティ
//	ＣＳＶファイルの読み飛ばし、コピー、ファイルの文字コードチェックを行う
//
*/

// 修正履歴
// 2004.06.29 新規作成

#include "runv3commoninclude.h"
#include <DBlock.h>
#include <DBlkRun.h>
#include "TagUtl.h"
#include "CFfuncs.h"
#ifdef _LINUX						// NSV3 Porting: USB support
extern int IsUSBDestination(char* str);
#endif
#define STR_TITLE	"#COMMENT"


///////////////////////////////////////////////////////////////////////////////
/**
 * １行分のCSV文字列から１単語を取り出します。 \n
 * @param char *cBuf \n
 *      	I:CSV文字列１行分（マルチバイト）\n
 * @param long *lHead \n
 * 			I/O:取り出す位置, return時には次に取り出す位置を返す \n
 * @param WCHAR *wWord \n
 * 			O:１単語（マルチバイト） \n
 *
 * @return TRUE  : 正常完了 \n
 * @return FALSE : パラメータ異常 \n
 *              
 * @see LoadDBlockFile() \n
 *
 */
BOOL GetOneWord(char *cBuf,long *lHead,char *cWord)
{
	long	i;
	int		j;
	BOOL	bWithMark = FALSE;

	/* 文字列取得開始位置設定 */
	if( (cBuf==NULL) || (lHead==NULL) || (cWord==NULL) ){
		return FALSE;
	}

	/* 文字列取得開始位置設定 */
	if(*lHead >= (int)strlen(cBuf)){ return FALSE; }
	i = *lHead;

	/* 先頭が["](0x0022)の時は文字列マークをON */
	if(cBuf[i] == '"'){
		i++;
		bWithMark = TRUE;
	}

	/* [,](0x002c)を区切りとする。但し["]で囲われた[,]は区切りとしない */
	for(j=0;i<(int)strlen(cBuf) && j<STRING_MAX_CHAR;i++,j++){
		if(cBuf[i] == '"'){
			if(cBuf[i+1] != '"'){
				if(!bWithMark) return FALSE;
				i++;
				break;
			} else {
				i++;
			}
		}
		if(cBuf[i] == ','){
			if(!bWithMark)	break;
		}
		if(cBuf[i]==0x0d || cBuf[i]==0x0a){	// 2000.2.19
			if(!bWithMark){ break; }
			cBuf[i] = 0x0020;
		}
		cWord[j] = cBuf[i];
	}

	/* V200-139 最大文字オーバーの時は「,」まで読み飛ばす 2002.02.07 T.Shimizu */
	if ( j == STRING_MAX_CHAR && cBuf[i] != ',' ){
		for( ; i<(int)strlen(cBuf) ; i++ ){
			if(cBuf[i] == ','){
				break;
			}
		}
	}

	/* 文字列の最後にNULLをセットして先頭を[,]分ずらしてから終了 */
	cWord[j]=0;
	*lHead = i+1;
	return TRUE;
}

///////////////////////////////////////////////////////////////////////////////
/**
 * １行分のCSV文字列から１単語を取り出します。 \n
 * @param WCHAR *wBuf \n
 *      	I:CSV文字列１行分（ユニコード）\n
 * @param long *lHead \n
 * 			I/O:取り出す位置, return時には次に取り出す位置を返す \n
 * @param WCHAR *wWord \n
 * 			O:１単語（ユニコード） \n
 *
 * @return TRUE  : 正常完了 \n
 * @return FALSE : パラメータ異常 \n
 *              
 * @see LoadDBlockFile() \n
 *
 */
BOOL GetOneWordW(WCHAR *wBuf,long *lHead,WCHAR *wWord)
{
	long	i;
	int		j;
	BOOL	bWithMark = FALSE;

	/* パラメータチェック */
	if( (wBuf==NULL) || (lHead==NULL) || (wWord==NULL) ){
		return FALSE;
	}

	/* 文字列取得開始位置設定 */
	if(*lHead >= (int)wcslen(wBuf)){ return FALSE; }
	i = *lHead;

	/* 先頭が["](0x0022)の時は文字列マークをON */
	if(wBuf[i] == 0x0022){
		i++;
		bWithMark = TRUE;
	}

	/* [,](0x002c)を区切りとする。但し["]で囲われた[,]は区切りとしない */
	for(j=0;i<(int)wcslen(wBuf) && j<STRING_MAX_CHAR;i++,j++){
		/* ["]を見つけたら連続しているか確認。連続で無いなら終了マークとして扱う */
		if(wBuf[i] == 0x0022){
			if(wBuf[i+1] != 0x0022){
				i++;
				break;	/* ["]があって連続で無いので文字列の最後とする */
			} else{
				i++;
			}
		}
		/* [,]を見つけたら文字列の区切りとする */
		if(wBuf[i] == 0x002c){
			if(!bWithMark)	break;
		}
		/* 改行コードを見つけて文字列マークがONなら空白で置き換える */
		/* 文字列マークがOFFなら区切りとして扱う                    */
		if(wBuf[i]==0x000d || wBuf[i]==0x000a){	// 2000.2.19
			if(!bWithMark){ break; }
			wBuf[i] = 0x0020;
		}
		wWord[j] = wBuf[i];
	}

	/* V200-139 最大文字オーバーの時は「,」(0x002c)まで読み飛ばす 2002.02.07 T.Shimizu */
	if ( j == STRING_MAX_CHAR && wBuf[i] != 0x002c ){
		for( ; i<(int)wcslen(wBuf) ; i++ ){
			if(wBuf[i] == 0x002c){
				break;
			}
		}
	}

	/* 文字列の最後にNULLをセットして先頭を[,]分ずらしてから終了 */
	wWord[j]=0;
	*lHead = i+1;
	return TRUE;
}

///////////////////////////////////////////////////////////////////////////////
/**
 * 指定文字列をマルチバイトの「”」付き文字列に変換する
 * ・文字列は["]で囲う
 * ・["]は[""]に変換する
 * @param WCHAR *wBuf \n
 * 			I:元の文字列 \n
 * @param char *cBuf \n
 *      	O:変換後の文字列（マルチバイトコード）\n
 *
 * @return  なし\n
 *
 * @see　SaveDBlockFile() \n
*/
void ConvCSV(WCHAR *wBuf,char *cWord)
{
	char cBuf[STRING_MAX_CHAR*2+1];
	char cBufw[STRING_MAX_CHAR*2+1];
	int i,j;

	/* パラメータチェック */
	if( (wBuf==NULL) || (cWord==NULL) ){
		return;
	}

	wBuf[STRING_MAX_CHAR]=0;
	WideCharToMultiByte( 0, 0, wBuf, -1, cBuf, STRING_MAX_CHAR+1, NULL, NULL);
	for(i=0,j=0;i<(int)strlen(cBuf);i++){
		if(cBuf[i] == '"'){
			cBufw[j++]='"';
			cBufw[j++]='"';
		} else {
			cBufw[j++] = cBuf[i];
		}
	}
	cBufw[j]=0;
	strcpy(cWord,"\"");
	strcat(cWord,cBufw);
	strcat(cWord,"\"");
}

///////////////////////////////////////////////////////////////////////////////
/**
 * 指定文字列を「”」付き文字列に変換する
 * ・文字列は["]で囲う
 * ・["]は[""]に変換する
 * @param WCHAR *wBuf \n
 * 			I:元の文字列 \n
 * @param WCHAR *wBuf \n
 *      	O:変換後の文字列（ユニコード）\n
 *
 * @return  なし\n
 *
 * @see　SaveDBlockFile() \n
 */
void ConvCSVW(WCHAR *wBuf,WCHAR *wWord)
{
	WCHAR wBufw[STRING_MAX_CHAR+1];
	WCHAR wWk[STRING_MAX_CHAR+1];
	int i,j;
		
	/* パラメータチェック */
	if( (wBuf==NULL) || (wWord==NULL) ){
		return;
	}

	for(i=0,j=0;i<(int)wcslen(wBuf);i++){
		/* ["](0x0022)は[""]に変換 */
		if(wBuf[i] == 0x0022){
			wBufw[j++]=0x0022;
			wBufw[j++]=0x0022;
		} else {
			wBufw[j++] = wBuf[i];
		}
	}
	wBufw[j]=0;

	MultiByteToWideChar( 0, 1, (LPSTR)"\"", -1, wWk, sizeof(wWk)/sizeof(WCHAR) + 1 ); //[NSV3 Porting]: Avoid assertion
	wcscpy(wWord,wWk);
	wcscat(wWord,wBufw);
	wcscat(wWord,wWk);
}

///////////////////////////////////////////////////////////////////////////////
/**
 * 改行コードを0x0D 0x0Aとしてファイルに書き出す処理 \n
 * 先頭に0x0Aが残っている場合,0x0Aを除いてファイルに書き出す \n
 * @param short nCode \n
 *      	I:文字コード \n
 *				1 - ユニコード \n
 *				0 - マルチバイト \n
 * @param void* pData \n
 *			I:データ \n
 * @param FILE* fp \n
 *			I/O:ファイルポインタ \n
 *
 * @return 1  : 正常完了 \n
 * @return -1 : 異常発生 \n
 *              
 * @see CsvCopyRec(), DblkSaveOneRec(),  \n
 * @todo 1.[APT05-087] 新規作成 2006.02.24 \n
 *
 */
short DblkFWriteReturn( short nCode, void* pData, FILE* fp )
{
	WCHAR*	wData	= NULL;
	char*	cData	= NULL;	
	WCHAR	w0A[2]	= { 0x000A, 0x0000 };
	char	c0A[2]	= { 0x0A, 0x00 };
	short	nHead	= 0;
	short	nRet	= 0;
	
	if( nCode ){	/* Unicode */
		/* WCHARにキャスト */
		wData = ( WCHAR* )pData;

		/* 先頭の0x000Aは書かない */
		nHead = ( wData[0] == 0x000A ) ? 1 : 0;
		//nRet = fputws( (const wchar_t*)&wData[nHead], fp );
		nRet = fputws( (const WCHAR*)&wData[nHead], fp );
		if( nRet < 0 ){
			return -1;
		}
		
		/* 末端が0x000Dなら0x000Aを付加する */
		if( wData[wcslen( wData ) - 1] == 0x000D ){
			//nRet = fputws( (const wchar_t*)w0A, fp );
			nRet = fputws( (const WCHAR*)w0A, fp );
			if( nRet < 0 ){
				return -1;
			}
		}

	}else{			/* Multibyte */
		/* charにキャスト */
		cData = ( char* )pData;

		/* 先頭の0x0Aは書かない */
		nHead = ( cData[0] == 0x0A ) ? 1 : 0;
		nRet = fputs( &cData[nHead], fp );
		if( nRet < 0 ){
			return -1;
		}
		
		/* 末端が0x0Dなら0x0Aを付加する */
		if( cData[strlen( cData ) - 1] == 0x0D ){
			nRet = fputs( c0A, fp );
			if( nRet < 0 ){
				return -1;
			}
		}
	}

	return 1;

}


///////////////////////////////////////////////////////////////////////////////
/**
 * CSVファイルを指定レコード数分読み飛ばす処理 (NSV62で新規作成)\n
 * ファイルポインタが読み出し開始位置にあることを前提とする\n
 * （Unicode形式のﾌｧｲﾙの場合は先頭の0xFEFFは読み飛ばしてあるものとする）
 *
 * @param FILE					*fp \n
 *			I:ファイルポインタ \n
 * @param short					nRecCnt (0=コメント行のみ読み飛ばす)\n
 *			I:読み飛ばすレコード数 \n
 *
 * @return  0 : CSVデータ読み飛ばし終了 \n
 * @return -1 : パラメータ異常 \n
 *
 * @see DblkLoadOneRec() \n
*/
short DblkSkipOtherRec( FILE *fp, short nRecCnt, BYTE bCode )
{
	WCHAR	wBuf[MAX_CSVREAD];
	char	cBuf[MAX_CSVREAD];
	WCHAR	wTitle[16];
	WCHAR	wWord[STRING_MAX_CHAR+1];
	short	nStart;
	short	i;
	long	lHead=0;
	short	nTitleFlg = FALSE;

	/* パラメータチェック */
	if( (fp==NULL) || (nRecCnt<0) ){ return -1; }

	/* コメント行の識別子をUnicode化 */
	MultiByteToWideChar(0,1,STR_TITLE,-1,wTitle,16);

	/* １行目を取得する */
	if(bCode){	/* Unicode */
		//if(fgetws((wchar_t*)wBuf,MAX_CSVREAD,fp) == NULL){
		if(fgetws((WCHAR*)wBuf,MAX_CSVREAD,fp) == NULL){
			return 0;
		}
	}else{		/* Multibyte */
		if(fgets(cBuf,MAX_CSVREAD,fp) == NULL){
			return 0;
		}

		MultiByteToWideChar(0,1,cBuf,-1,wBuf,MAX_CSVREAD);
	}

	/* 先頭の文字列を取り出す */
	if(!GetOneWordW(wBuf,&lHead,wWord)){
		memset( wWord, 0x00, sizeof(wWord) );
	}
	if( (wcscmp( wWord, wTitle ) == 0) ){	/* コメント行ならnTitleFlgをON */
		nTitleFlg = TRUE;
		nStart = 0;
	}else{
		nStart = 1;
	}
	if( (nRecCnt==0) && (nTitleFlg==FALSE) ){			/* 先頭行要求でコメント無し */
		/* シークして先頭に戻す */
		if(bCode){	/* Unicode */
#ifdef _LINUX
			fgetws_seek(fp, 2L, SEEK_SET, 1);
#else
			fseek(fp, 2L, SEEK_SET);
#endif
		}else{		/* Multibyte */
			fseek(fp, 0L, SEEK_SET);
		}
		return 0;
	} else if ( (nRecCnt == 0) && (nTitleFlg==TRUE) ){	/* 先頭行要求でコメント有り */
		return 0;
	}

	/* 指定レコードまで読み飛ばす */
	for( i=nStart ; i<nRecCnt ; i++ ){
		if(bCode){	/* Unicode */
			//if(fgetws((wchar_t*)wBuf,MAX_CSVREAD,fp) == NULL){
			if(fgetws((WCHAR*)wBuf,MAX_CSVREAD,fp) == NULL){
				break;
			}
		}else{		/* Multibyte */
			if(fgets(cBuf,MAX_CSVREAD,fp) == NULL){
				break;
			}
		}
	}

	return 0;
}

///////////////////////////////////////////////////////////////////////////////
/**
 * CSVファイルを指定レコードまでテンポラリにコピー (NSV62で新規作成)\n
 *
 * @param FILE					*fpSrc \n
 *			I:コピー元ファイルポインタ \n
 * @param FILE					*fpDst \n
 *			I:コピー先ファイルポインタ \n
 * @param short					nRecCnt \n
 *			I:コピーするレコード数 \n
 *				(-1の場合は最終レコードまでコピー) \n
 *				( 0の場合はコメント行のみコピー) \n
 * @param BYTE					bCode \n
 *			I:文字コード(0=Multibyte, 1=Unicode) \n
 * @param short					*pnCopyCnt \n
 *			I:コピー数(NULLの場合は無視) \n
 *
 * @return  0 : CSVデータコピー成功 \n
 * @return 11 : 指定数分のレコードが存在しない \n
 * @return -1 : パラメータ異常 \n
 *
 * @see DblkPlcToCsv(), DblkPtToCsv() \n
 * @todo 1.[APT05-087] ファイル1行書込み処理をDblkFWriteReturn()に変更 2006.02.24 \n
*/
short CsvCopyRec( FILE *fpSrc, FILE *fpDst, short nRecCnt, BYTE bCode, short *pnCopyCnt )
{
	WCHAR	wBuf[MAX_CSVREAD+1];
	char	cBuf[MAX_CSVREAD];
	WCHAR	wTitle[16];
	WCHAR	wWord[STRING_MAX_CHAR+1];
	short	nRecCopy;
	short	nStart;
	long	lHead=0;
	short	i=0;
	short	nTitleFlg = FALSE;
	short	nRet = 0;
	WCHAR	wRetCode[2]  = { 0x000D, 0x0000 };

	/* パラメータチェック */
	if( (fpSrc==NULL) || (fpDst==NULL) ){ return -1; }
	if( pnCopyCnt ){
		*pnCopyCnt = 0;
	}

	/* コピーする数を設定する */
	if( nRecCnt < 0 ){
		nRecCopy = DBLOCK_RECORD_MAX+1;	/* 全レコード数+1＝最後までコピーする */
	}else{
		nRecCopy = nRecCnt;				/* 指定レコード数のみコピーする */
	}

	/* コメント行の識別子をUnicode化 */
	MultiByteToWideChar(0,1,STR_TITLE,-1,wTitle,16);
	/* １行目を取得する */
	if(bCode){	/* Unicode */
		//if(fgetws((wchar_t*)wBuf,MAX_CSVREAD,fpSrc) == NULL){
		if(fgetws((WCHAR*)wBuf,MAX_CSVREAD,fpSrc) == NULL){ // [NSV3 Porting]
				nRet = 1;
				goto FUNC_EXIT;
		}
	}else{		/* Multibyte */
		if(fgets(cBuf,MAX_CSVREAD,fpSrc) == NULL){
				nRet = 1;
				goto FUNC_EXIT;
		}
		MultiByteToWideChar(0,1,cBuf,-1,wBuf,MAX_CSVREAD);
	}
	/* 先頭の文字列を取り出してコメント行かチェック */
	if(!GetOneWordW(wBuf,&lHead,wWord)){
		memset( wWord, 0x00, sizeof(wWord) );
	}
	if( (wcscmp( wWord, wTitle ) == 0) ){	/* コメント行ならnTitleFlgをON */
		nTitleFlg = TRUE;
		nStart = 0;
	}else{
		nStart = 1;
	}
	if( (nRecCnt==0) && (nTitleFlg==FALSE) ){	/* コメント行のみコピー要求でコメント行無し */
		/* シークして先頭に戻す */
		if(bCode){	/* Unicode */
#ifdef _LINUX
			fgetws_seek(fpSrc, 2L, SEEK_SET, 1);
#else
			fseek(fpSrc, 2L, SEEK_SET);
#endif
		}else{		/* Multibyte */
			fseek(fpSrc, 0L, SEEK_SET);
		}
		return 0;
	}
	// todo 1.
	/* 1行目(ﾀｲﾄﾙ行 or 先頭ﾚｺｰﾄﾞ)を書込む */
	if( DblkFWriteReturn( bCode, bCode ? ( void* )wBuf : ( void* )cBuf, fpDst ) < 0 ){
		nRet = RET_DBLK_ERR_CSVSAVE;
		goto FUNC_EXIT;
	}

	/* 指定レコードまでコピーする */
	for( i=nStart ; i<nRecCopy ; i++ ){
		if(bCode){	/* Unicode */
			//if(fgetws((wchar_t*)wBuf,MAX_CSVREAD,fpSrc) == NULL){
			if(fgetws((WCHAR*)wBuf,MAX_CSVREAD,fpSrc) == NULL){
				if( wBuf[0]==0x000A && wBuf[1]==0x0000 ){
					i-=1;	/* 最後の改行コードはカウントしない */
				}
				nRet = 1;
				goto FUNC_EXIT;
			}
			// todo 1.
			if( DblkFWriteReturn( bCode, wBuf, fpDst ) < 0 ){
				nRet = RET_DBLK_ERR_CSVSAVE;
				goto FUNC_EXIT;
			}
		}else{		/* Multibyte */
			if(fgets(cBuf,MAX_CSVREAD,fpSrc) == NULL){
				if( cBuf[0]==0x0A && cBuf[1]==0x00 ){
					i-=1;	/* 最後の改行コードはカウントしない */
				}
				nRet = 1;
				goto FUNC_EXIT;
			}
			// todo 1.
			if( DblkFWriteReturn( bCode, cBuf, fpDst ) < 0 ){
				nRet = RET_DBLK_ERR_CSVSAVE;
				goto FUNC_EXIT;
			}			
		}
	}

FUNC_EXIT:
	if( nRet==1 ){
		if( nRecCnt < 0 ){				/* 最後までコピーの場合は読出しエラーでもOK */
			nRet = 0;
		}else{
			nRet = RET_DBLK_ERR_REC;	/* 指定レコード数無い場合はエラー */
		}
	}

	if( pnCopyCnt ){
		*pnCopyCnt = i;		/* コピーしたレコード数を保存する */
	}
	return nRet;
}

///////////////////////////////////////////////////////////////////////////////
/**
 * CSVファイルをオープンする (NSV62で新規作成)\n
 * -文字コードが設定されているものと同じかチェックする
 *
 * @param void 		*pHandle\n
 *			I:部品ハンドル（IPSS関数使用のために必要）
 * @param TCHAR					*pFileName \n
 *			I:ファイル名 \n
 * @param short					nDrvNo \n
 *			I:ファイル保存場所(0=本体[/fr1], 0以外=CF[/at0/dblk]) \n
 *			  (※V1ﾊｰﾄﾞでは/fr2は無し)
 * @param BYTE					bCode \n
 *			I:文字コード(0=Multibyte, 1=Unicode) \n
 * @param char					*pMakePath \n
 *			I:作成したフルパスを保存するポインタ(NS本体のクローズ処理で使用) \n
 *
 * @return NULL   : CSVファイルオープン異常 or 文字コード不一致 or パラメータ異常\n
 * @return !=NULL : ファイルポインタ \n
 *
 * @see DblkLoadOneRec(), DblkSaveOneRec() \n
*/
FILE *DblkCsvOpen( void *pHandle, TCHAR *pFileName, short nDrvNo, BYTE bCode, char *pMakePath )
{
	FILE	*fp=NULL;
	char	cFileName[MAX_PATH];
	short	nRet = 0;
	WORD	wHeader = 0;
	BOOL	bIdentical = FALSE;

	/* パラメータチェック */
	if( (pFileName==NULL) || (pMakePath==NULL) ){ return NULL; }

#ifdef UNICODE
	WideCharToMultiByte(0, 0, pFileName, -1, cFileName, MAX_PATH, NULL, NULL);
#else
	strcpy( cFileName, pFileName );
#endif

	/* ファイルパスを作成してオープンする */
#ifdef _LINUX
	if( nDrvNo == 0 ){	/* /fr1 */
		sprintf( pMakePath, "%s/%s", MAKE_DBLK_PATH_FR1, cFileName );
	}else{				/* /at0/dblk */
#ifdef _LINUX						// NSV3 Porting: USB support
		if(IsUSBDestination("DataBlock"))
			//TODO(NB_V1):SDカード対応する
			sprintf(pMakePath, "%s/%s", MAKE_DBLK_PATH_USB, cFileName);
		else
#endif
			sprintf( pMakePath, "%s/%s", MAKE_DBLK_PATH_CF, cFileName );
	}
	if( nDrvNo == 0 ){
		if(bCode){	/* Unicode */
			fp = fopen(pMakePath, "rb");
		}else{		/* Multibyte */
			fp = fopen(pMakePath, "r");
		}
	}else{
		if(bCode){	/* Unicode */
			fp = CF_open(pMakePath, "rb");
		}else{		/* Multibyte */
			fp = CF_open(pMakePath, "r");
		}
	}
#else  /*LINUX*/
	TCHAR	szFileName[MAX_PATH];	/* 選択ファイル名 */
	_stprintf(szFileName, _T("%s\\%s"), IPSSGetProjectPath(pHandle),pFileName);
	if(bCode){	/* Unicode */
		fp = _tfopen(szFileName, _T("rb"));
	}else{		/* Multibyte */
		fp = _tfopen(szFileName, _T("r"));
	}
  #ifdef UNICODE
	WideCharToMultiByte(0, 0, szFileName, -1, pMakePath, MAX_PATH, NULL, NULL);
  #else
	strcpy( pMakePath, szFileName );
  #endif
#endif /*LINUX*/

	if( fp == NULL ){		/* ファイルオープンできたか確認する */
		goto FUNC_EXIT;
	}

	/* 設定された文字コードとファイルの文字コードが一致するかチェック */
	if(fread(&wHeader,sizeof(WORD),1,fp) != 1){
		if(ferror(fp) != 0 ){
			nRet = -1;
			goto FUNC_EXIT;
		}
		if(!bCode){
			bIdentical = TRUE;
		}
	}
	if(!bIdentical){
#ifdef CPU_BIGEND
		IPSSChgEndian16((short*)&wHeader);
#endif /*CPU_BIGEND*/
		if((bCode && (wHeader == 0xfeff)) || (!bCode && (wHeader != 0xfeff))){
			bIdentical = TRUE;
		}
	}
	/* 設定された文字コードとファイルの文字コードが一致しない */
	if(!bIdentical){
		nRet = -2;
		goto FUNC_EXIT;
	}

	/* ファイル読出し準備 */
	if(bCode){	/* Unicode */
#ifdef _LINUX
		fgetws_init();			/* fgetws()で使用するバッファを初期化する */
#endif
	}else{		/* Multibyte */
		fseek(fp,0,SEEK_SET);	/* Multibyteなので先頭にseekする */
	}

FUNC_EXIT:
	/* エラーの場合はクローズしてNULLを返す */
	if( (nRet < 0) && (fp != NULL) ){
#ifdef _LINUX
		if( nDrvNo == 0 ){
			fclose( fp );
		}else{
			if(bCode){	/* Unicode */
				CF_close(fp, pMakePath, "rb");
			}else{		/* Multibyte */
				CF_close(fp, pMakePath, "r");
			}
		}
#else
		fclose( fp );
#endif
		fp = NULL;
	}

	return fp;
}
