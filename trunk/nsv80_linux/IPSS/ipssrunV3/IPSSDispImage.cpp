/**
* 	@file	IPSSDispImage.cpp
	@brief	IPSS画像表示関連処理
	
	@note	2008.04.03 M.Sato IPSSAPI.cppから移動
*/	

#define _OPT_PROTOS
#include "IPSSCommonInclude.h"
#include "CodeUtility.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


extern COMMON_DATA *wincmn;

// 機能		:	文字列を大文字にする
//
// 返り値	:	なし
//
// 機能説明	:	
//
void VECTBL_strupr( char *s )
{
	int i;

	ASSERT(s != NULL);

	for( i=0; s[i] != 0; i++ ){
		if( ( ( s[i] >= 'a' )&&( s[i] <= 'z' ) ) ){
			s[i] = s[i] + ('A'-'a');
		}
	}
}

// 機能		:	メモリ上のベクトルデータを取り出す
//
// 返り値	:	ベクトルデータのポインタ
//				NULL:見つからなかったかコピーできなかった場合
//
// 機能説明	:	ベクトルテーブル内のファイル名を検索して同じ名前があればデータを取り出す
//
int VECTBL_Search( AGSWINDOW_SYS *agsSys, char *f, short offx, short offy, disp_item *list, rect *rBounds )
{
	int i;
	extern PPANEL_RUN_GLOBAL pprgGlobalData;
	VECTTABLE *table;
	disp_item *data;
	char fname[_MAX_PATH+1];
	
	ASSERT(f != NULL);

	strcpy( fname, f );
	//検索用に大文字にする
	VECTBL_strupr( fname );

	table = pprgGlobalData->getvecttableaddr();
	//同じ名前があるかどうか探す
	for( i=0; i<VECTMAX; i++ ){
		if( strcmp( table->vecdata[i].filenames, fname ) == 0 ){
			//同じ名前を見つけた

			//見つけたので現在の表示位置に調整しつつヘッダに追加する
			data = dup_item( agsSys, table->vecdata[i].pdata, list, offx, offy );
			if( data ){
				ASSERT(rBounds != NULL);
				*rBounds = table->vecdata[i].rBounds;
				return 1;
			}else{
				return 0;//コピーできなかった
			}
		}
	}
	return 0;
}
// 機能		:	ベクトルデータをテーブルに登録する
//
// 返り値	:	0:成功
//				-1:失敗
//
// 機能説明	:	追加するベクトルファイルのサイズと全サイズを比較して、
//				古いデータを削除しつつデータを登録する
//
static int VECTBL_entry( AGSWINDOW_SYS *agsSys, char *fname, short offx, short offy, int filesize, rect rBounds, disp_item *data, int mode )
{
	extern PPANEL_RUN_GLOBAL pprgGlobalData;
	VECTTABLE *table;
	table = pprgGlobalData->getvecttableaddr();

	//modeが0以外の場合は旧データを削除しない
	if( mode ){
		if( (table->allsize + filesize > VECTMAXALLSIZE)||(table->numentry >= VECTMAX) ){
			return -1;
		}
	}
	//////////////////////////////////////
	//全サイズが100KBに収まるまでもしくは登録数が最大の間ループ
	for( ;(table->allsize + filesize > VECTMAXALLSIZE)||(table->numentry >= VECTMAX); ){
		//全サイズを調整して
		table->allsize -= table->vecdata[table->delidx].filesize;
		//削除する
		if( table->vecdata[table->delidx].pdata ){
			ged_free_disp_item( agsSys, table->vecdata[table->delidx].pdata );
		}
		//クリアしておく
		memset( &table->vecdata[table->delidx], 0, sizeof( VECTTABLE_FACTOR ) );
		//インデックス調整
		table->delidx++;
		if( table->delidx >= VECTMAX ){
			table->delidx = 0;
		}
		table->numentry--;
	}
	//////////////////////////////////////
	//登録する
	table->vecdata[table->addidx].pdata = dup_item( agsSys, data, (disp_item *)NULL, offx, offy );
	
	if( table->vecdata[table->addidx].pdata ){
		//登録成功
		strcpy( table->vecdata[table->addidx].filenames, fname );
		//検索用に大文字にする
		VECTBL_strupr( table->vecdata[table->addidx].filenames );
		table->vecdata[table->addidx].filesize = filesize;
		table->allsize += filesize;
		table->vecdata[table->addidx].rBounds = rBounds;
		//インデックス調整
		table->addidx++;
		if( table->addidx >= VECTMAX ){
			table->addidx = 0;
		}
		table->numentry++;
		return 0;
	}
	return -1;
}
// 機能		:	フォルダ内のベクトルデータをできるだけテーブルに登録する
//
// 返り値	:	0:成功
//				-1:失敗
//
// 機能説明	:	/fr1と /fr2を検索してデータを登録する
//
int VECTBL_fill( AGSWINDOW_SYS *agsGS )
{
#define MAX_SEARCH_FOLDER 2
	char *searchfolders[MAX_SEARCH_FOLDER] = {
		"/fr1",
		"/fr2"
	};
	char *readfolders[MAX_SEARCH_FOLDER] = {
		"/fr1/",
		"/fr2/"
	};
	DIR *dirp;
#ifdef _LINUX
	dirent *d;
#else //_LINUX
	direct *d;
#endif //_LINUX
	int i,j;
	int retsw = 0;
	char *extchk;
	CHAR szVectFileName[_MAX_PATH+1];
	char szEntry[_MAX_PATH+1];
	int iret;
	int iret2 = 0;
	rect rBounds;
	rect rectView;
	disp_item *pItemList;
	int vectsize;
	rBounds.Xmin = 0;
	rBounds.Ymin = 0;
	rBounds.Xmax = 0;
	rBounds.Ymax = 0;

	for( i=0; i<MAX_SEARCH_FOLDER; i++ ){
		dirp = opendir( searchfolders[i] );
		if( !dirp ){
			continue;
		}
		while( (d = readdir(dirp)) && (iret2 == 0) ){
			//'.'の場所を探す
			strcpy( szEntry, d->d_name );
			extchk = &szEntry[strlen(szEntry)];
			for( j=(int)strlen(szEntry); j>=0; j-- ){
				if( *extchk == '.' ){
					break;
				}
				extchk--;
			}
			//VECファイルなら
			if( (strcmp( extchk, ".vec" ) == 0 )||
				(strcmp( extchk, ".VEC" ) == 0 ) ){
				//ファイル名を作って
				strcpy( szVectFileName, readfolders[i] );
				strcat( szVectFileName, d->d_name );

				//オープンする
				vect_fd	*pfd = ged_open_vect( szVectFileName, READ_ONLY );
				if( pfd ){
					// ルートの領域確保
					iret = 0;
					if( (pItemList = (disp_item *)calloc( 1, sizeof(disp_item) )) != NULL ){
						// ターミネータの設定.
						pItemList->nxt_item  = pItemList;
						pItemList->last_item = pItemList;
						///////////////////////////////////
						//データを読み込む
						iret = ged_get_disp_item2( agsGS, pItemList, pfd, 1, &rectView, &rBounds );
						///////////////////////////////////
						//データを読み終えたのでその位置をファイルのサイズとする
						vectsize = ftell( pfd->fd );
					}
					(void)ged_close_vect( pfd );
					if( iret ){
						//20Kbyte未満なら登録する
						if( vectsize < VECTMAXONESIZE ){
							//左上座標が0,0になるように登録する
							short offx = 0;
							short offy = 0;
							if( pItemList->nxt_item ){
								offx = -(pItemList->nxt_item->bounds.Xmin);
								offy = -(pItemList->nxt_item->bounds.Ymin);
							}
							iret2 =VECTBL_entry( agsGS, szEntry, offx, offy, vectsize, rectView, pItemList->nxt_item, 1 );
						}
						//.の部分および最終ITEMﾎﾟｲﾝﾀをNULLにする
						*extchk = 0;
						pItemList->last_item->nxt_item = NULL;			// 2003.09.30 月桂冠不具合(起動時黒画面になる)
						ged_free_disp_item( agsGS, pItemList->nxt_item  );

					}
					if( pItemList ){
						free( pItemList );
						pItemList = NULL;
					}
				}
			}
		}
		closedir(dirp);
	}
	return retsw;
}

/**
*   画像データ（BMP/JPEG/VECﾌｧｲﾙ）を描画する関数です。\n
*
* @param	 void 				*pHandle 		I:部品ハンドル
* @param	 AGSWINDOW_SYS*		agsGS	 		I:Genifaハンドル
* @param	 TCHAR				*pszFileName	I:画像ファイル名
* @param	 RECT*				*rBox	 		I:表示矩形位置・サイズ
* @param	 WORD				wOption			I:BMP表示オプション\n
*													0x0001がONならオリジナルサイズで表示\n
*													0x0002がONなら透過色指定有り\n
* @param	 short				nVPos	 		I:未使用
* @param	 short				nHPos	 		I:未使用
*
* @return void なし
*
* @see		DrawFuncIcon(ｱﾗｰﾑ履歴),GenifaDrawBmp(BMP),DrawParts(ﾋﾞｯﾄﾗﾝﾌﾟ),DrawFuncIcon(ﾃﾞｰﾀﾌﾞﾛｯｸ),DrawParts(ON/OFF)\n
*     		DrawParts(ﾜｰﾄﾞﾎﾞﾀﾝ),DrawParts(ﾜｰﾄﾞﾗﾝﾌﾟ)
* @note		[NSV5]bRealSize指定により、ストレッチ対応する。
*			[NSV5]bRealSizeをwOptionに変更し透過色表示有無を指定できるように変更
*
* @todo 1.	[NSV800] 性能改善 不要なMB→UNI変換を減らし、ソースを改善
*/
#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
extern void _tsplitpath( WCHAR wcString[_MAX_PATH], WCHAR wcDrive[_MAX_DRIVE], WCHAR wcDir[_MAX_DIR], WCHAR wcFname[_MAX_FNAME], WCHAR wcExt[_MAX_EXT] );
#endif

void WINAPI IPSSDispImageFile( void *pHandle, AGSWINDOW_SYS *agsGS, TCHAR* pszFileName, RECT *rBox, WORD wOption, short nVPos, short nHPos )
{
	static HANDLE htagJpeg			= NULL;
	
	rect rBounds					= {0};
	char szFileName[_MAX_PATH+1]	= {0};
	
	char szFilePath[_MAX_PATH+1]	= {0};
	char szDrive[_MAX_DRIVE+1]		= {0};
	char szDir[_MAX_DIR+1]			= {0};
	char szFName[_MAX_FNAME+1]		= {0};
	char szExt[_MAX_EXT+1]			= {0};
	CHAR szVectFileName[_MAX_PATH+1]= {0};
	HANDLE htagDib					= (HANDLE)0;
	RECT rClipBox					= {0};
	rect rClip						= {0};
	rect rTemp						= {0};
	rect rClipNew					= {0};
	PPANEL_USER_DLL pudData			= (PPANEL_USER_DLL)pHandle;
	/* XXX */
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	PPANEL_RUN_WINDOW pprwGlobal = ((PANEL_USER_DLL*)pHandle)->getprwGlobal();
	
#ifdef _LINUX
	char cszBMP[_MAX_EXT+1] = ".bmp";
	char cszJPG[_MAX_EXT+1] = ".jpg";
	char cszVEC[_MAX_EXT+1] = ".vec";

	int i		= 0;
	int iret	= 0;
	
	// 最初に変換しておく
	//===============================================================
	//[NSV3 Porting]::Remove extra r
	//===============================================================
	CONV_W2T( szFileName, pszFileName, sizeof( szFileName ) );
	RemoveExtraR(szFileName);		//[NSV3 Porting] to remove \r escape character
	PNLSplitProjectPath( szFilePath, szFName, szFileName );
	
	//	拡張子を切り離す
	for ( i = (int)strlen(szFileName) ; i >= 0 ; i-- )
	{
		if ( szFileName[i] == '.' ){
			strcpy(szExt, &szFileName[i] );
			break;
		}
	}
	
	/* 拡張子が無い場合は処理を行わない 2000.12.11 */
	if ( i < 0 ) {
		return;
	}
	
	strcpy( szFilePath, szFileName );
	if( agsGS != NULL ){		// 2000.2.16
		ASSERT(rBox != NULL);
		PNLRect2GenRect( rBox, &rBounds );
		
		get_clip_rect( agsGS, &rClip );
		PNLGenRect2Rect( &rClip, &rClipBox );
		
		TRACE1(("rClip   = %d, %d, %d, %d\nrBounds = %d, %d, %d, %d\n",
			rClip.Xmin, rClip.Ymin, rClip.Xmax, rClip.Ymax,
			rBounds.Xmin, rBounds.Ymin, rBounds.Xmax, rBounds.Ymax));
		
		if( incept_rect( &rClip, &rBounds, &rTemp ) == 0 ){
			return;
		}
		
		if(pprwGlobal->getclipframe()){
		
			TRACE1(("clipFrame = %d, %d, %d, %d\n",
				pprwGlobal->getclipframe()->Xmin, pprwGlobal->getclipframe()->Ymin,
				pprwGlobal->getclipframe()->Xmax, pprwGlobal->getclipframe()->Ymax));
			
			if( incept_rect( &rTemp, pprwGlobal->getclipframe(), &rClipNew ) == 0 ){
				return;
			}
			clip_rect(agsGS, &rClipNew);
		} else {
			clip_rect(agsGS, &rTemp);
		}

#ifdef NB_V1 //デバック用
		//TRACE_W2M1(cname, 256, szFileName, -1,
			//("IPSS -> FileName : %s\n", cname));
#else
		TRACE_W2M1(cname, 256, szFileName, -1,
			("IPSS -> FileName : %s\n", cname));
#endif			
			
		if( stricmp( szExt,cszBMP ) == 0 ){
			// Ver4 画像データをDMAPで保持する
			DrawBmp_SaveMem( agsGS, szFilePath, &rBounds, wOption );
			
		}else if( stricmp( szExt,cszJPG ) == 0 ){
			// Ver4 画像データをDMAPで保持する
			DrawJpg_SaveMem( agsGS, szFilePath, &rBounds, wOption );
			
		}else if( stricmp( szExt,cszVEC ) == 0 ){
			push_graphics(agsGS);
			rect rectView;
			disp_item *pItemList;
			int vectsize;
			
			// ルートの領域確保
			if( (pItemList = (disp_item *)calloc( 1, sizeof(disp_item) )) != NULL ) {
				// ターミネータの設定.
				pItemList->nxt_item  = pItemList;
				pItemList->last_item = pItemList;
				
				// 描画位置調整 必要？99/12/26
				rBounds.Xmax -= 1;
				rBounds.Ymax -= 1;
				
				///////////////////////////////////
				//メモリ上にあるかどうか探してみる
				//左上座標を表示位置にあわせて読み込む
					
				if( VECTBL_Search( agsGS, szFName, rBounds.Xmin, rBounds.Ymin, 
					pItemList, &rectView ) ){
					//メモリ上にあった
					iret = TRUE;				
					
				}else{
					//メモリ上に無い
					vect_fd	*pfd = ged_open_vect( szFilePath, READ_ONLY );
					
					if( pfd ){
						///////////////////////////////////
						//データを読み込む
						iret = ged_get_disp_item2( agsGS, pItemList, pfd, 1, &rectView, &rBounds );
						///////////////////////////////////
						//データを読み終えたのでその位置をファイルのサイズとする
						vectsize = ftell( pfd->fd );
						(void)ged_close_vect( pfd );
						
						if( iret ){
							///////////////////////////////////
							//データがあるので
							
							//20Kbyte未満なら登録する
							if( vectsize < VECTMAXONESIZE ){
								//左上座標が0,0になるように登録する
								short offx = 0;
								short offy = 0;
								if( pItemList->nxt_item ){
									offx = -(pItemList->nxt_item->bounds.Xmin);
									offy = -(pItemList->nxt_item->bounds.Ymin);
								}
								VECTBL_entry( agsGS, szFName, offx, offy, vectsize, rectView, pItemList->nxt_item, 0 );
							}
						}
					}
				}
				if( iret ){
					///////////////////////////////////
					//表示する
					rect rView;
					rView.Xmax = agsGS->rectView.Xmax - agsGS->rectView.Xmin;
					rView.Ymax = agsGS->rectView.Ymax - agsGS->rectView.Ymin;
					rView.Xmin = 0;
					rView.Ymin = 0;
					
					virtual_rect( agsGS, &rView );
					set_virtual(agsGS );
					
					ged_map_disp_item( agsGS, pItemList, rectView, rBounds );
					(void)ged_draw_disp_item( agsGS, pItemList, &rBounds );
					set_local( agsGS );
					pItemList->last_item->nxt_item = NULL;
					ged_free_disp_item( agsGS, pItemList->nxt_item  );
				}			
				IPSS_MEM_FREE( pItemList );
			}
			pop_graphics(agsGS);
		}
		
		if( !(rClipBox.left == 0 && rClipBox.top == 0 && rClipBox.bottom == 0 && rClipBox.right == 0) ) 
			clip_rect(agsGS, &rClip);
		else
			clip_rect(agsGS, NULL);
	}
	
#else /* LINUX */
	/* 注意：テストラン処理を記述すると長くなりすぎるので本体ラン側ソースから削除 */
#endif /* LINUX */

}
/**
* 画像データ（BMP/JPEG/VECﾌｧｲﾙ）を描画する関数です。\n
* マルチバイトにてファイル名を渡します。
*
* @param	 void 				*pHandle 		I:部品ハンドル
* @param	 AGSWINDOW_SYS*		agsGS	 		I:Genifaハンドル
* @param	 char				*pszFileName	I:画像ファイル名
* @param	 RECT*				*rBox	 		I:表示矩形位置・サイズ
* @param	 WORD				wOption			I:BMP表示オプション\n
*													0x0001がONならオリジナルサイズで表示\n
*													0x0002がONなら透過色指定有り\n
* @param	 short				nVPos	 		I:未使用
* @param	 short				nHPos	 		I:未使用
*
* @return void なし
*
* @see		DrawFuncIcon(ｱﾗｰﾑ履歴),GenifaDrawBmp(BMP),DrawParts(ﾋﾞｯﾄﾗﾝﾌﾟ),DrawFuncIcon(ﾃﾞｰﾀﾌﾞﾛｯｸ),DrawParts(ON/OFF)\n
*     		DrawParts(ﾜｰﾄﾞﾎﾞﾀﾝ),DrawParts(ﾜｰﾄﾞﾗﾝﾌﾟ)
* @note		[NSV5]bRealSize指定により、ストレッチ対応する。
*			[NSV5]bRealSizeをwOptionに変更し透過色表示有無を指定できるように変更
*
* @todo 1.	[NSV800] 性能改善 不要なMB→UNI変換を減らし、ソースを改善
*/

void WINAPI IPSSDispImageFile( void *pHandle, AGSWINDOW_SYS *agsGS, char* pszFileName, RECT *rBox, WORD wOption, short nVPos, short nHPos )
{
	char szFileName[_MAX_PATH+1];
	char szFilePath[_MAX_PATH+1];
	char szFName[_MAX_FNAME+1];
	char szExt[_MAX_EXT+1];

	szFileName[0]	  = NULL;
	szFilePath[0]	  = NULL;
	szFName[0]		  = NULL;
	szExt[0]		  = NULL;	

	PPANEL_USER_DLL pudData			= (PPANEL_USER_DLL)pHandle;
	/* XXX */
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	PPANEL_RUN_WINDOW pprwGlobal = ((PANEL_USER_DLL*)pHandle)->getprwGlobal();

#ifdef _LINUX
	char cszBMP[_MAX_EXT+1] = ".BMP";
	char cszJPG[_MAX_EXT+1] = ".jpg";
	char cszVEC[_MAX_EXT+1] = ".vec";

	int i		= 0;
	int iret	= 0;
	
	// 最初に変換しておく
	PNLSplitProjectPath( szFileName, szFName, pszFileName );
	
	//	拡張子を切り離す
	for ( i = (int)strlen(pszFileName) ; i >= 0 ; i-- )
	{
		if ( pszFileName[i] == '.' ){
			strcpy(szExt, &pszFileName[i] );
			break;
		}
	}
	/* 拡張子が無い場合は処理を行わない 2000.12.11 */
	if ( i < 0 ) {
		return;
	}
	
	strcpy( szFilePath, pszFileName );
	if( agsGS != NULL ){		// 2000.2.16
		ASSERT(rBox != NULL);
		
		rect rBounds;
		PNLRect2GenRect( rBox, &rBounds );
		
		RECT rClipBox;
		rect rClip;
		get_clip_rect( agsGS, &rClip );
		PNLGenRect2Rect( &rClip, &rClipBox );

		rect rTemp;
		TRACE1(("rClip   = %d, %d, %d, %d\nrBounds = %d, %d, %d, %d\n",
			rClip.Xmin, rClip.Ymin, rClip.Xmax, rClip.Ymax,
			rBounds.Xmin, rBounds.Ymin, rBounds.Xmax, rBounds.Ymax));
		if( incept_rect( &rClip, &rBounds, &rTemp ) == 0 ){
			return;
		}
		
		if(pprwGlobal->getclipframe()){
		
			TRACE1(("clipFrame = %d, %d, %d, %d\n",
				pprwGlobal->getclipframe()->Xmin, pprwGlobal->getclipframe()->Ymin,
				pprwGlobal->getclipframe()->Xmax, pprwGlobal->getclipframe()->Ymax));
			
			rect rClipNew;
			if( incept_rect( &rTemp, pprwGlobal->getclipframe(), &rClipNew ) == 0 ){
				return;
			}
			clip_rect(agsGS, &rClipNew);
		} else {
			clip_rect(agsGS, &rTemp);
		}
#ifdef NB_V1 //デバック用		
		//TRACE_W2M1(cname, 256, pszFileName, -1, ("IPSS -> FileName : %s\n", cname));
#else
		TRACE_W2M1(cname, 256, pszFileName, -1, ("IPSS -> FileName : %s\n", cname));
#endif
		if( stricmp( szExt,cszBMP ) == 0 ){
			// Ver4 画像データをDMAPで保持する
			DrawBmp_SaveMem( agsGS, szFilePath, &rBounds, wOption );
			
		}else if( stricmp( szExt,cszJPG ) == 0 ){
			// Ver4 画像データをDMAPで保持する
			DrawJpg_SaveMem( agsGS, szFilePath, &rBounds, wOption );
			
		}else if( stricmp( szExt,cszVEC ) == 0 ){
			push_graphics(agsGS);
			rect rectView;
			disp_item *pItemList;
			int vectsize;
			
			// ルートの領域確保
			if( (pItemList = (disp_item *)calloc( 1, sizeof(disp_item) )) != NULL ) {
				// ターミネータの設定.
				pItemList->nxt_item  = pItemList;
				pItemList->last_item = pItemList;
				
				// 描画位置調整 必要？99/12/26
				rBounds.Xmax -= 1;
				rBounds.Ymax -= 1;
				
				///////////////////////////////////
				//メモリ上にあるかどうか探してみる
				//左上座標を表示位置にあわせて読み込む
				if( VECTBL_Search( agsGS, szFName, rBounds.Xmin, rBounds.Ymin, 
					pItemList, &rectView ) ){
					//メモリ上にあった
					iret = TRUE;				
					
				}else{
					//メモリ上に無い
					vect_fd	*pfd = ged_open_vect( szFilePath, READ_ONLY );
					
					if( pfd ){
						///////////////////////////////////
						//データを読み込む
						iret = ged_get_disp_item2( agsGS, pItemList, pfd, 1, &rectView, &rBounds );
						///////////////////////////////////
						//データを読み終えたのでその位置をファイルのサイズとする
						vectsize = ftell( pfd->fd );
						(void)ged_close_vect( pfd );
						
						if( iret ){
							///////////////////////////////////
							//データがあるので
							
							//20Kbyte未満なら登録する
							if( vectsize < VECTMAXONESIZE ){
								//左上座標が0,0になるように登録する
								short offx = 0;
								short offy = 0;
								if( pItemList->nxt_item ){
									offx = -(pItemList->nxt_item->bounds.Xmin);
									offy = -(pItemList->nxt_item->bounds.Ymin);
								}
								VECTBL_entry( agsGS, szFName, offx, offy, vectsize, rectView, pItemList->nxt_item, 0 );
							}
						}
					}
				}
				if( iret ){
					///////////////////////////////////
					//表示する
					rect rView;
					rView.Xmax = agsGS->rectView.Xmax - agsGS->rectView.Xmin;
					rView.Ymax = agsGS->rectView.Ymax - agsGS->rectView.Ymin;
					rView.Xmin = 0;
					rView.Ymin = 0;
					
					virtual_rect( agsGS, &rView );
					set_virtual(agsGS );
					
					ged_map_disp_item( agsGS, pItemList, rectView, rBounds );
					(void)ged_draw_disp_item( agsGS, pItemList, &rBounds );
					set_local( agsGS );
					pItemList->last_item->nxt_item = NULL;
					ged_free_disp_item( agsGS, pItemList->nxt_item  );
				}			
				IPSS_MEM_FREE( pItemList );
			}
			pop_graphics(agsGS);
		}
		
		if( !(rClipBox.left == 0 && rClipBox.top == 0 && rClipBox.bottom == 0 && rClipBox.right == 0) ) 
			clip_rect(agsGS, &rClip);
		else
			clip_rect(agsGS, NULL);
	}
	
#else /* LINUX */
	/* 注意：テストラン処理を記述すると長くなりすぎるので本体ラン側ソースから削除 */
#endif /* LINUX */

}
