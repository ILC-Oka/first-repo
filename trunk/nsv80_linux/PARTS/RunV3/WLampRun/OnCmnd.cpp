//	@(h) OnComnd.cpp
//	@(s) 
//		ビットランプ部品のﾒﾝﾊﾞ関数群
//		本ファイルはINTAPANEL RUNの
//		ビットランプ部品に関するOnCommand関数群を集めたものである。
//
#include "partscommoninclude.h"
#include "_WordLamp.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

void PLW_PartsLoadString( void *pHandle, WORD wMonitor );

/**
* ワードランプ部品の初期化処理
* @param void	*pHandle		I:部品ハンドル
* @param int	wParam			I:メッセージ番号
* @param void	*lParam			I:メッセージのパラメータ格納エリア
* @param void	*pResult		O:結果格納エリア
* @return	TRUEのみ
* @see PLW_IPPIOnCommand()
* @todo 1.	2009.01.22 [NSV820]画面切換高速化
*/
BOOL PLW_InitParts( 
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{

	PPANEL_LAMP_WORD_RUN partsData;
	void* pMem;
	int nLang,i;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_LAMP_WORD_RUN)pMem;
	nLang = IPSSGetLanguageNum(pHandle);
	for( i = 0; i < nLang; i++ ){
		partsData->nFontNum[i] = 0;
	}
	// Flicker 登録
	if( partsData->wFlickerIndex > 0 ){
		if(partsData->addressFlicker.nType==TYPE_WORD){
			IPSSPartsStartFlicker(pHandle,partsData->wFlickerIndex);
		}
	}

// Y.Tsuji 95対応 >>
//	IPSSCallUserDllFunc(pHandle,IPPI_DLL_INIT,partsData->szLibName,0);
	IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );
	IPSSCallUserDllFunc(pHandle,IPPI_DLL_INIT,(LPTSTR)partsData->szLibName,0);
// << Y.Tsuji 95対応

	partsData->nChanged	= 0;				//  1:モニタ値が変更された
	partsData->nOverlap	= 0;				//  1:自分が消えたので再描画しない
	partsData->nDisp = 0;					//  1:表示中
	partsData->nBlink = 0;					//  1:Flicker ON 0:Flicker OFF
	/* MN2-004 初期化時には表示されていない状態とする 2002.07.05 T.Shimizu */
	partsData->nNotDisped = 1;				//  1:表示されなかった 0:表示された
	partsData->nChangeFactor = 0;			//  1:モニタ値が変更された
	partsData->nAutoDispClear = 0;			// 自動復帰ありモード消去フラグ 1:消去中, 0:通常

	return TRUE;
}

BOOL PLW_QuitParts( 
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPANEL_LAMP_WORD_RUN partsData;
	void* pMem;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_LAMP_WORD_RUN)pMem;
// Y.Tsuji 95対応 >>
//	IPSSCallUserDllFunc(pHandle,IPPI_DLL_QUIT,partsData->szLibName,0);
	IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );
	IPSSCallUserDllFunc(pHandle,IPPI_DLL_QUIT,(LPTSTR)partsData->szLibName,0);
// << Y.Tsuji 95対応

	return TRUE;
}

BOOL PLW_SetDeviceDefault(
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPANEL_LAMP_WORD_RUN partsData;
	void* pMem;
	int i;
	pMem = IPSSGetMyData(pHandle);

	partsData = (PPANEL_LAMP_WORD_RUN)pMem;

	// すべてのADDRESS_NUMとそれに対応するNUM_NUM_RUNに対し
	// 初期データの設定を行う。
	//  表示用 
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrDisp,&partsData->addressDisp );
	//  制御：表示用 
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrCtrlDisp,&partsData->addressCtrlDisp );
	for( i=0;i<LAMP_COLORS;i++ ) {
		//  色1-9間接指定
		IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrColor[i],&partsData->addressColor[i] );
	}
	//  フリッカ開始ﾀｲﾐﾝｸﾞ 
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrFlicker,&partsData->addressFlicker );
	//  文字色間接指定
	IPSSDeviceAdrCopy2NumDefault(pHandle, &partsData->numrLabelCol,&partsData->addressLabelCol );

	return TRUE;
}

BOOL PLW_SetDeviceLocal(
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	int i;
	PPANEL_LAMP_WORD_RUN partsData;
	void* pMem;
	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_LAMP_WORD_RUN)pMem;

	//  表示用 
	IPSSDeviceAdr2Local(pHandle, &partsData->numrDisp,&partsData->addressDisp, CHECK_BYTE_CHANNEL );
	for( i=0;i<LAMP_COLORS;i++ ) {
		//  色1-9間接指定
		IPSSDeviceAdr2Local(pHandle, &partsData->numrColor[i],&partsData->addressColor[i], CHECK_CHANNEL );
	}
	// 表示制御用アドレス値取得 
	IPSSDeviceAdr2Local(pHandle, &partsData->numrCtrlDisp,&partsData->addressCtrlDisp, CHECK_BOOL );
	//  フリッカ開始ﾀｲﾐﾝｸﾞ 
	IPSSDeviceAdr2Local(pHandle, &partsData->numrFlicker,&partsData->addressFlicker, CHECK_BOOL );
	//  文字色間接指定
	IPSSDeviceAdr2Local(pHandle, &partsData->numrLabelCol,&partsData->addressLabelCol, CHECK_CHANNEL );

	/* NSV5:B接対応(間接指定ではない時はA接扱い) */
	if( partsData->addressCtrlDisp.nType < TYPE_LOCAL ){
		partsData->nIndirectDisp = 0;
	}

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
/**
* PLW_SetDeviceDataの説明\n
*   ワードランプのアドレス指定したモニタ値を取得する関数\n
*   値が変化している場合は変化フラグをONして次回描画処理時に再描画をさせる
*   NSV5：表示アドレスが変化した場合の文字列切替え処理を追加\n
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(IPPI_COMMAND_SET_DEVICE_DATA)
* @param void			*lParam		I:メッセージのパラメータ(未使用)
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	TUREのみ\n
*
* @see PLW_IPPIOnCommand()
*/
BOOL PLW_SetDeviceData(
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPANEL_LAMP_WORD_RUN partsData;
	void* pMem;
	WORD wData;
	short nRet=0,nRet2=0,nTemp1,nValid;
	int i,iRet;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_LAMP_WORD_RUN)pMem;
	partsData->nChangeFactor = 0;

	//  表示用 
	nValid = partsData->numrDisp.nValid;	// 画面切換後最初はnValid=0であるがその時は変化時のマクロは走らせない
	nRet = IPSSSetNumrData(pHandle, &partsData->addressDisp,&partsData->numrDisp, TYPE_NON );
#ifdef PANEL_VER3
	/* NSV5 モニタ値によって表示文字列を切替える */
	if( (partsData->nStringFile==1) && (nRet==1) ){
		IPSSIsNumrData( &partsData->numrDisp, (void*)&wData );
		PLW_PartsLoadString( pHandle, wData );
	}

	if( nRet == 1 && nValid){
//printf( "PLW : SetDeviceData nMacroChange=%d, ByteSize=%ld\n", partsData->nMacroChange, partsData->dMacro[0][1].ulByteSize );
		if(partsData->nMacroChange &&  partsData->dMacro[0][1].ulByteSize > 0){
			iRet = IPSSCallMacroProgram(pHandle,&partsData->dMacro[0][1],0,0,IPSS_MACRO_VALUE_CHANGE,NULL);
		}
	}
#endif
	//  制御：表示用 
	// NSV5:制御フラグＢ接対応
	nTemp1 = IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp);
	nRet2 |= IPSSSetNumrData(pHandle, &partsData->addressCtrlDisp,&partsData->numrCtrlDisp, TYPE_NON );
	nRet |= nRet2;
	nTemp1 += IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp);
	for( i=0;i<LAMP_COLORS;i++ ) {
		//  色1-9間接指定
		nRet |= IPSSSetNumrData(pHandle, &partsData->addressColor[i],&partsData->numrColor[i], TYPE_NON );
	}
	//  文字色間接指定
	nRet |= IPSSSetNumrData(pHandle, &partsData->addressLabelCol,&partsData->numrLabelCol, TYPE_NON );

	//  フリッカ間接指定
	if(partsData->wFlickerIndex > 0){		// 2000.2.11 Bugfix
		// フリッカアドレス値取得
		if(IPSSSetNumrData( pHandle, &partsData->addressFlicker,
			&partsData->numrFlicker, TYPE_NON )){
			IPSSIsNumrData( &partsData->numrFlicker, (void*)&wData );
			wData = wData & 1;
			// フリッカ登録・フリッカ解除
			if( wData == 1 ){
				IPSSPartsStartFlicker( pHandle,  partsData->wFlickerIndex );
			} else {
				IPSSPartsEndFlicker( pHandle );
				partsData->nBlink = 0;
				nRet |= 1;
			}
		}
	}

#if 0
	// TYPE_WORDのときは、アドレス間接指定ではない
	if( partsData->addressCtrlDisp.nType != TYPE_WORD ) {
		// 表示制御用アドレス値取得
		nRet2 |= IPSSSetNumrData( pHandle, &partsData->addressCtrlDisp, 
									&partsData->numrCtrlDisp, TYPE_NON );
	}
#endif

	// 表示関係の値変更を確認し 再描画の処理が必要な場合はフラグを立てる。
	if(partsData->szLibName[0]){
// Y.Tsuji 95対応 >>
//		nRet |= IPSSCallUserDllFunc(pHandle,IPPI_DLL_SETDATA,partsData->szLibName,wParam);
		IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );
		nRet |= IPSSCallUserDllFunc(pHandle,IPPI_DLL_SETDATA,(LPTSTR)partsData->szLibName,wParam);
// << Y.Tsuji 95対応
	}

//	if( nRet != 0 && nTemp1 == 1 )
	if( nRet != 0 && nTemp1 != 0 )
		partsData->nChanged = 1;
//	if( nRet2 != 0 && nTemp1 == 1)
	if( nTemp1 == 2 && partsData->wFlickerIndex == 0)
		partsData->nChangeFactor = 1;

	return TRUE;
}

template<class T> static inline T Escape( T* pszText)
{
#ifdef _LINUX
	if( pszText[0] == 'n' )
		return '\n';
	if( pszText[0] == 'a' )
		return '\a';
	if( pszText[0] == 'b' )
		return '\b';
	if( pszText[0] == 'f' )
		return '\f';
	if( pszText[0] == 'r' )
		return '\r';
	if( pszText[0] == 't' )
		return '\t';
	if( pszText[0] == 'v' )
		return '\v';  
#else /* _LINUX */
	if( pszText[0] == TEXT('n') )
		return TEXT('\n');
	if( pszText[0] == TEXT('a') )
		return TEXT('\a');
	if( pszText[0] == TEXT('b') )
		return TEXT('\b');
	if( pszText[0] == TEXT('f') )
		return TEXT('\f');
	if( pszText[0] == TEXT('r') )
		return TEXT('\r');
	if( pszText[0] == TEXT('t') )
		return TEXT('\t');
	if( pszText[0] == TEXT('v') )
		return TEXT('\v');
#endif /* _LINUX */

	return pszText[0];
}

//////////////////////////////////////////////////////////////////////////////
/**
* PLW_PartsLoadStringの説明\n
*   ワードランプの表示文字列を切替える場合に銘板数分取得する関数\n
*   値0～値9までを１行目～10行目に対応させてファイルから文字列を取り出す\n
*   値が0～9の範囲外の場合は値9の文字列を表示する（色と同様の仕様）
*
* @param void			*pHandle	I:部品ハンドル\n
* @param WORD			wMonitor	I:モニタ値 \n
*
* @return	なし\n
*
* @see PLW_SetDeviceData()
*/
void PLW_PartsLoadString( void *pHandle, WORD wMonitor )
{
	WORD	wLine = 0;
	TCHAR	wcString[(1025*sizeof(WCHAR))] = {NULL};
	char	cString[1025] = "";
	int		i,j,iPos, iRet = 0;
	short	lang,len;
	FILE	*fp = NULL;
	PPANEL_LAMP_WORD_RUN pMem = (PPANEL_LAMP_WORD_RUN)IPSSGetMyData( pHandle );

	char 	szTemp[(FONT_NAME_LENGTH+1)] = "";	/// 32+1ﾊﾞｲﾄのﾌｧｲﾙ名用ﾜｰｸ領域
	char 	szFullPath[(_MAX_PATH+1)]    = "";	/// 260+1ﾊﾞｲﾄのﾌｧｲﾙﾊﾟｽ用ﾜｰｸ領域

	WORD wHeader;
	BOOL bIdentical = TRUE;			//文字コードが一致するかチェック

	/* パラメータチェック */
	if( pHandle == NULL )	{ return; }
	if( pMem == NULL )		{ return; }

	/* モニタ値が０～９以外の場合は値９の文字列を表示する */
	if( wMonitor >= LAMP_COLORS ){
		wMonitor = LAMP_COLORS-1;
	}

	/* 銘板数を取得する */
	lang = IPSSGetLanguageNum(pHandle);

	/* 銘板数分の文字列を読み出す */
	for( i = 0; i < lang; i++ ){
		/* ファイルオープン処理 */
		fp = NULL;									/// ﾌｧｲﾙﾎﾟｲﾝﾀを初期化しておく
		if( (pMem->wFileLen[i]!=0) && (pMem->pCaption[i].pszCaption[0]) ){
			/* 間接指定用ファイル名が登録されている。ｻｲｽﾞが0以外でﾌｧｲﾙ名が入ってる場合のみ実施 */
			/* /fr1パスつきのファイル名を作成する。MULTIBYTEファイル名で作成 */
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pMem->pCaption[i].pszCaption,
								-1, szTemp, sizeof(szTemp), NULL, NULL);
								
			sprintf( szFullPath, "%s",MakeFromPath1(szTemp, 0) );
			iRet = 0;	/* OMRON NSではFileCheckは行わない 2001.09.08 T.Shimizu */
			wLine = wMonitor+1;

			/* まず /fr1に間接指定用ファイルがあるかを確認する */
			/* ユニコードの場合、  バイナリモードで開く */
			/* マルチバイトの場合、テキストモードで開く */
			if(pMem->nCCode){
				fp = fopen( szFullPath, "rb" );
			}else{
				fp = fopen( szFullPath, "r" );
			}
			
			/* /fr1にファイルがない場合 /fr2にファイルがあるかを確認する */
			if( fp == NULL ){
				sprintf( szFullPath, "%s",MakeFromPath2(szTemp, 0) );
				/* ユニコードの場合、  バイナリモードで開く */
				/* マルチバイトの場合、テキストモードで開く */
				if(pMem->nCCode){
					fp = fopen( szFullPath, "rb" );
				}else{
					fp = fopen( szFullPath, "r" );
				}
			}
		}

		/* ファイルがないか、間接指定ファイル名文字列長さが０の場合は、 */
		/* 間接指定表示文字格納領域を2ﾊﾞｲﾄ分確保し初期化しておく */
		/* 以降の処理は、実行せずに次の銘板を確認する */
		if( fp == NULL || pMem->wFileLen[i] == 0 ){
			/* 確保されている表示文字格納領域があれば、一旦領域を開放する */
			if( pMem->pszDisp[i] != NULL ){
				free(pMem->pszDisp[i]);
				pMem->pszDisp[i] = NULL;
			}
			/* 表示文字格納領域を２バイト分確保し初期化しておく */
			pMem->pszDisp[i] = (_TCHAR*)calloc(1,sizeof(_TCHAR));
			if( fp ) {
				fclose(fp);
			}
			/* 次の銘板へ */
			continue;
		}
		
		/* ユニコードとマルチバイトで別処理 */
		wHeader = 0;
		bIdentical = TRUE;	/* ユーザ指定コードと実際のファイルコードの比較用 */
		if(pMem->nCCode){	//ユニコード
			if((fread(&wHeader,sizeof(WORD),1,fp)) != 1){
				bIdentical = FALSE;
			}
			
#ifdef CPU_BIGEND
			IPSSChgEndian16((short*)&wHeader);
#endif /*CPU_BIGEND*/
			if(wHeader != 0xfeff){
				bIdentical = FALSE;
			}
			
			/* 指定コードとファイルタイプが不一致の場合 */
			if(!bIdentical){
				if( pMem->pszDisp[i] != NULL ){
					free(pMem->pszDisp[i]);
					pMem->pszDisp[i] = NULL;
				}
				pMem->pszDisp[i] = (_TCHAR*)calloc(1,sizeof(_TCHAR));
				if( fp ) {
					fclose(fp);
				}
				/// 次の銘板へ
				continue;
			}

			fgetws_init();	/* fgetws()に用いるバッファの初期化 */

			/* 指定行まで読み出す */

			for( j = 0; j < (short)wLine; j++ ){
				if( fgetws(wcString, 1024,  fp ) != NULL ){
					/* 0x0dの次の0x0aが先頭に入る場合があるのでその時はずらす */
					if( wcString[0] == 0x000a ){
						memmove( &wcString[0], &wcString[1], wcslen( wcString ) );
					}
					len =wcslen( wcString );
					if( wcString[len] == '\n' ){
						wcString[len] = NULL;
						len = wcslen( wcString );
					}
				}else{
					wcString[0]=0;
					len = 0;
					break;
				}
			}

			/* 読み込んだ文字列長分の領域を確保して文字列を保存する */
			wcString[1024] = '\0';
			len = wcslen( wcString );
			if( pMem->pszDisp[i] != NULL ){
				free(pMem->pszDisp[i]);
				pMem->pszDisp[i] = NULL;
			}
			pMem->pszDisp[i] = (_TCHAR*)calloc(len+1,sizeof(_TCHAR));
			if( len != 0 ){
				iPos = 0;
				_tcscpy( pMem->pszDisp[i], wcString );
				for(j = 0; j < len; j++ ){
					/* '\?'の文字列を特殊コードに置き換える */
					if( wcString[j] == 0x005C ){
						wcString[j+1] = Escape(&wcString[j+1]);
						wcscpy( &pMem->pszDisp[i][iPos], (WCHAR *)&wcString[j+1] );
						j++;				
					}
					iPos++;
				}
			}
		}else{		/* マルチバイトコード */
			if((fread(&wHeader,sizeof(WORD),1,fp)) != 1){
				/* 1バイトだけデータがあるかもしれないので、エラーかチェックする。*/
				/* エラーがあった場合、不一致とし（ホントは違う）次の銘板に処理を移す。*/
				/* エラーでない場合、マルチバイトの文字がある可能性があるので、読み込み処理を続行する。*/
				if(ferror(fp)!=0){
					bIdentical = FALSE;
				}
				else{
					bIdentical = TRUE;
				}				
			}

#ifdef CPU_BIGEND
			IPSSChgEndian16((short*)&wHeader);
#endif /*CPU_BIGEND*/
			if(wHeader == 0xfeff){
				bIdentical = FALSE;
			}

			/* 指定コードとファイルタイプが不一致の場合 */
			if(!bIdentical){
				if( pMem->pszDisp[i] != NULL ){
					free(pMem->pszDisp[i]);
					pMem->pszDisp[i] = NULL;
				}
				pMem->pszDisp[i] = (_TCHAR*)calloc(1,sizeof(_TCHAR));
				if( fp ) {
					fclose(fp);
				}
				/// 次の銘板へ
				continue;
			}

			/* ﾏﾙﾁﾊﾞｲﾄｺｰﾄﾞなのファイルの先頭に戻してから読み始める */
			fseek(fp,0,SEEK_SET);

			/* 指定行まで読み出す */
			for( j = 0; j < (short)wLine; j++ ){
				if( fgets(cString, 1024,  fp ) != NULL ){
					/* 0x0dの次の0x0aが先頭に入る場合があるのでその時はずらす */
					if( cString[0] == 0x0a ){
						memmove( &cString[0], &cString[1], strlen( cString ) );
					}
					len = (short)strlen( cString ); 
					if( cString[len] == '\n' ){
						cString[len] = (char)NULL;
						len = (short)strlen( cString ); 
					}
				}else{
					cString[0]=0;
					len = 0;
					break;
				}
			}

			/* 読み込んだ文字列長分の領域を確保して文字列を保存する */
#ifdef _UNICODE
			TCHAR	wcString[1025] = {0};
			MultiByteToWideChar( CP_ACP , MB_PRECOMPOSED , cString, -1, wcString, 1024 );
#else
			_tcscpy(wcString, cString);
#endif
			wcString[1024] = '\0';
			len = (short)_tcslen( wcString );
			if( pMem->pszDisp[i] != NULL ){
				free(pMem->pszDisp[i]);
				pMem->pszDisp[i] = NULL;
			}
			pMem->pszDisp[i] = (_TCHAR*)calloc(len+1,sizeof(_TCHAR));
			if( len != 0 ){
				iPos = 0;
				_tcscpy( pMem->pszDisp[i], wcString );
				for(j = 0; j < len; j++ ){
					/* '\?'の文字列を特殊コードに置き換える */
					if( wcString[j] == 0x005C ){
						wcString[j+1] = Escape(&wcString[j+1]);
						_tcscpy( &pMem->pszDisp[i][iPos], &wcString[j+1] );
						j++;				
					}
					iPos++;
				}
			}
		}

		/// 間接指定用ファイルをCLOSEする
		fclose(fp);
	}

}

