/* 実使用メモリサイズ表示 */
#ifdef _OUTPUTMEMORYSIZE_
#include <windows.h>
#include <stdio.h>
#include <tchar.h>
#endif /* _OUTPUTMEMORYSIZE_	*/
#include <genifa.h>
#include <string.h>

/* メモリ領域管理情報 */
static GMemorySpaceInformation gmsiGDraw[GMEM_SPACE_GDRAW_PLANE_NUM]={0};				/*	GPI内部でGDraw用メモリ領域を管理する変数。			*/
static GMemorySpaceInformation gmsiGEvent[GMEM_SPACE_GEVENT_PLANE_NUM]={0};			/*	GPI内部でGEvent用メモリ領域を管理する変数。			*/
static GMemorySpaceInformation gmsiGResource[GMEM_SPACE_GRESOURCE_PLANE_NUM]={0};		/*	GPI内部でGResource用メモリ領域を管理する変数。		*/
static GMemorySpaceInformation gmsiGPI[GMEM_SPACE_GPI_PLANE_NUM]={0};					/*	GPI内部でGPI用メモリ領域を管理する変数。			*/
static GMemorySpaceInformation gmsiGWin[GMEM_SPACE_GWIN_PLANE_NUM]={0};				/*	GPI内部でGWin用メモリ領域を管理する変数。			*/
static GMemorySpaceInformation gmsiGWinPanel[GMEM_SPACE_GWIN_PANEL_PLANE_NUM]={0};		/*	GPI内部でGDWinパネル用メモリ領域を管理する変数。	*/
static GMemorySpaceInformation gmsiGWinWindow[GMEM_SPACE_GWIN_WINDOW_PLANE_NUM]={0};	/*	GPI内部でGDWinウィンドウ用メモリ領域を管理する変数。*/
static GMemorySpaceInformation gmsiUser[GMEM_SPACE_USER_PLANE_NUM]={0};				/*	GPI内部でユーザ用メモリ領域を管理する変数。			*/

static short CheckSetMemorySpaceParameter( unsigned char ucMemorySpaceCount, GMemorySpaceInformation *paMemorySpace );
static short CheckMemorySpaceInformation( GMemorySpaceInformation *gmsiInfo );
static void InitMemorySpaceManagerParameter( GMemorySpaceInformation *paMemorySpace );
static GMemorySpaceInformation* GetMemorySpaceManager( unsigned char ucType, unsigned char ucPlane );
static GMemory* AddGMemoryBinaryTree( GMemory *pvNode, GMemory *pvMemory );
static GMemory* SearchGMemoryBinaryTree( GMemory *pvNode, unsigned long ulSize );
static short RemoveGMemoryBinaryTree( GMemory **pvNode, GMemory *pvMemory );
static GMemory *MargeMemory( GMemory *pvSrc1, GMemory *pvSrc2 );

/* 実使用メモリサイズ表示 */
#ifdef _OUTPUTMEMORYSIZE_
static unsigned long aulGDrawMaxMemoryUseSize[GMEM_SPACE_GDRAW_PLANE_NUM];
static unsigned long aulGEventMaxMemoryUseSize[GMEM_SPACE_GEVENT_PLANE_NUM];
static unsigned long aulGResourceMaxMemoryUseSize[GMEM_SPACE_GRESOURCE_PLANE_NUM];
static unsigned long aulGPIMaxMemoryUseSize[GMEM_SPACE_GPI_PLANE_NUM];
static unsigned long aulGWinMaxMemoryUseSize[GMEM_SPACE_GWIN_PLANE_NUM];
static unsigned long aulGWinPanelMaxMemoryUseSize[GMEM_SPACE_GWIN_PANEL_PLANE_NUM];
static unsigned long aulGWinWindowMaxMemoryUseSize[GMEM_SPACE_GWIN_WINDOW_PLANE_NUM];
static unsigned long aulGUserMaxMemoryUseSize[GMEM_SPACE_USER_PLANE_NUM];

static unsigned long aulGDrawMemoryUseSize[GMEM_SPACE_GDRAW_PLANE_NUM];
static unsigned long aulGEventMemoryUseSize[GMEM_SPACE_GEVENT_PLANE_NUM];
static unsigned long aulGResourceMemoryUseSize[GMEM_SPACE_GRESOURCE_PLANE_NUM];
static unsigned long aulGPIMemoryUseSize[GMEM_SPACE_GPI_PLANE_NUM];
static unsigned long aulGWinMemoryUseSize[GMEM_SPACE_GWIN_PLANE_NUM];
static unsigned long aulGWinPanelMemoryUseSize[GMEM_SPACE_GWIN_PANEL_PLANE_NUM];
static unsigned long aulGWinWindowMemoryUseSize[GMEM_SPACE_GWIN_WINDOW_PLANE_NUM];
static unsigned long aulGUserMemoryUseSize[GMEM_SPACE_USER_PLANE_NUM];
#endif /* _OUTPUTMEMORYSIZE_	*/

#ifdef _OUTPUTMEMORYSIZE_
/*
 *	summary:		メモリサイズ変数初期化処理
 *
 *	parametet:		(i)ucType;	:メモリ領域
 *					(i)ucPlane;	:メモリプレーン
 *
 *	return:			FALSE:失敗
 *					TRUE:成功
 *
 *	description:	ucTypeで指定されるメモリ領域のucPlaneで指定されるメモリプレーンの
 *					メモリサイズ変数を初期化する。該当するメモリ領域、メモリプレーンが
 *					ない場合は無視する。
 */
short InitMemoryUseSize( unsigned char ucType, unsigned char ucPlane )
{
	switch( ucType ){
		case GMEM_SPACE_GDRAW:
			if( GMEM_SPACE_GDRAW_PLANE_NUM <= ucPlane ){
				return FALSE;
			}
			aulGDrawMemoryUseSize[ucPlane] = 0;
			aulGDrawMaxMemoryUseSize[ucPlane] = 0;
			break;
		case GMEM_SPACE_GEVENT:
			if( GMEM_SPACE_GEVENT_PLANE_NUM <= ucPlane ){
				return FALSE;
			}
			aulGEventMemoryUseSize[ucPlane] = 0;
			aulGEventMaxMemoryUseSize[ucPlane] = 0;
			break;
		case GMEM_SPACE_GRESOURCE:
			if( GMEM_SPACE_GRESOURCE_PLANE_NUM <= ucPlane ){
				return FALSE;
			}
			aulGResourceMemoryUseSize[ucPlane] = 0;
			aulGResourceMaxMemoryUseSize[ucPlane] = 0;
			break;
		case GMEM_SPACE_GPI:
			if( GMEM_SPACE_GPI_PLANE_NUM <= ucPlane ){
				return FALSE;
			}
			aulGPIMemoryUseSize[ucPlane] = 0;
			aulGPIMaxMemoryUseSize[ucPlane] = 0;
			break;
		case GMEM_SPACE_GWIN:
			if( GMEM_SPACE_GWIN_PLANE_NUM <= ucPlane ){
				return FALSE;
			}
			aulGWinMemoryUseSize[ucPlane] = 0;
			aulGWinMaxMemoryUseSize[ucPlane] = 0;
			break;
		case GMEM_SPACE_GWIN_PANEL:
			if( GMEM_SPACE_GWIN_PANEL_PLANE_NUM <= ucPlane ){
				return FALSE;
			}
			aulGWinPanelMemoryUseSize[ucPlane] = 0;
			aulGWinPanelMaxMemoryUseSize[ucPlane] = 0;
			break;
		case GMEM_SPACE_GWIN_WINDOW:
			if( GMEM_SPACE_GWIN_WINDOW_PLANE_NUM <= ucPlane ){
				return FALSE;
			}
			aulGWinWindowMemoryUseSize[ucPlane] = 0;
			aulGWinWindowMaxMemoryUseSize[ucPlane] = 0;
			break;
		case GMEM_SPACE_USER:
			if( GMEM_SPACE_USER_PLANE_NUM <= ucPlane ){
				return FALSE;
			}
			aulGUserMemoryUseSize[ucPlane] = 0;
			aulGUserMaxMemoryUseSize[ucPlane] = 0;
			break;
		default:
			return FALSE;
	}
	return TRUE;
}

/*
 *	summary:		メモリ使用量加算処理
 *
 *	parametet:		(i)ucType;	:メモリ領域
 *					(i)ucPlane;	:メモリプレーン
 *					(i)ulMemorySize;	:メモリ使用量
 *
 *	return:			FALSE:失敗
 *					TRUE:成功
 *
 *	description:	ucTypeで指定されるメモリ領域のucPlaneで指定されるメモリプレーンのメモリ
 *					サイズ変数にulMemorySizeで指定されるメモリサイズを加える。該当するメモリ
 *					領域、メモリプレーンがない場合は無視する。
 */

short AddMemoryUseSize(unsigned char ucType, unsigned char ucPlane, unsigned long ulMemorySize )
{
	switch( ucType ){
		case GMEM_SPACE_GDRAW:
			if( GMEM_SPACE_GDRAW_PLANE_NUM <= ucPlane ){
				return FALSE;
			}
			aulGDrawMemoryUseSize[ucPlane] += ulMemorySize;
			if( aulGDrawMemoryUseSize[ucPlane] > aulGDrawMaxMemoryUseSize[ucPlane] ){
				aulGDrawMaxMemoryUseSize[ucPlane] = aulGDrawMemoryUseSize[ucPlane];
			}
			break;
		case GMEM_SPACE_GEVENT:
			if( GMEM_SPACE_GEVENT_PLANE_NUM <= ucPlane ){
				return FALSE;
			}
			aulGEventMemoryUseSize[ucPlane] += ulMemorySize;
			if( aulGEventMemoryUseSize[ucPlane] > aulGEventMaxMemoryUseSize[ucPlane] ){
				aulGEventMaxMemoryUseSize[ucPlane] = aulGEventMemoryUseSize[ucPlane];
			}
			break;
		case GMEM_SPACE_GRESOURCE:
			if( GMEM_SPACE_GRESOURCE_PLANE_NUM <= ucPlane ){
				return FALSE;
			}
			aulGResourceMemoryUseSize[ucPlane] += ulMemorySize;
			if( aulGResourceMemoryUseSize[ucPlane] > aulGResourceMaxMemoryUseSize[ucPlane] ){
				aulGResourceMaxMemoryUseSize[ucPlane] = aulGResourceMemoryUseSize[ucPlane];
			}
			break;
		case GMEM_SPACE_GPI:
			if( GMEM_SPACE_GPI_PLANE_NUM <= ucPlane ){
				return FALSE;
			}
			aulGPIMemoryUseSize[ucPlane] += ulMemorySize;
			if( aulGPIMemoryUseSize[ucPlane] > aulGPIMaxMemoryUseSize[ucPlane] ){
				aulGPIMaxMemoryUseSize[ucPlane] = aulGPIMemoryUseSize[ucPlane];
			}
			break;
		case GMEM_SPACE_GWIN:
			if( GMEM_SPACE_GWIN_PLANE_NUM <= ucPlane ){
				return FALSE;
			}
			aulGWinMemoryUseSize[ucPlane] += ulMemorySize;
			if( aulGWinMemoryUseSize[ucPlane] > aulGWinMaxMemoryUseSize[ucPlane] ){
				aulGWinMaxMemoryUseSize[ucPlane] = aulGWinMemoryUseSize[ucPlane];
			}
			break;
		case GMEM_SPACE_GWIN_PANEL:
			if( GMEM_SPACE_GWIN_PANEL_PLANE_NUM <= ucPlane ){
				return FALSE;
			}
			aulGWinPanelMemoryUseSize[ucPlane] += ulMemorySize;
			if( aulGWinPanelMemoryUseSize[ucPlane] > aulGWinPanelMaxMemoryUseSize[ucPlane] ){
				aulGWinPanelMaxMemoryUseSize[ucPlane] = aulGWinPanelMemoryUseSize[ucPlane];
			}
			break;
		case GMEM_SPACE_GWIN_WINDOW:
			if( GMEM_SPACE_GWIN_WINDOW_PLANE_NUM <= ucPlane ){
				return FALSE;
			}
			aulGWinWindowMemoryUseSize[ucPlane] += ulMemorySize;
			if( aulGWinWindowMemoryUseSize[ucPlane] > aulGWinWindowMaxMemoryUseSize[ucPlane] ){
				aulGWinWindowMaxMemoryUseSize[ucPlane] = aulGWinWindowMemoryUseSize[ucPlane];
			}
			break;
		case GMEM_SPACE_USER:
			if( GMEM_SPACE_USER_PLANE_NUM <= ucPlane ){
				return FALSE;
			}
			aulGUserMemoryUseSize[ucPlane] += ulMemorySize;
			if( aulGUserMemoryUseSize[ucPlane] > aulGUserMaxMemoryUseSize[ucPlane] ){
				aulGUserMaxMemoryUseSize[ucPlane] = aulGUserMemoryUseSize[ucPlane];
			}
			break;
		default:
			return FALSE;
	}
	return TRUE;
}

/*
 *	summary:		メモリ使用量減算処理
 *
 *	parametet:		(i)ucType;	:メモリ領域
 *					(i)ucPlane;	:メモリプレーン
 *					(i)ulMemorySize;	:メモリ使用量
 *
 *	return:			FALSE:失敗
 *					TRUE:成功
 *
 *	description:	ucTypeで指定されるメモリ領域のucPlaneで指定されるメモリプレーンのメモリ
 * 					サイズ変数からulMemorySizeで指定されるメモリサイズを減らす。該当するメモ
 *					リ領域、メモリプレーンがない場合は無視する。
 */
short RemoveMemoryUseSize(unsigned char ucType, unsigned char ucPlane, unsigned long ulMemorySize )
{
	switch( ucType ){
		case GMEM_SPACE_GDRAW:
			if( GMEM_SPACE_GDRAW_PLANE_NUM <= ucPlane ){
				return FALSE;
			}
			aulGDrawMemoryUseSize[ucPlane] -= ulMemorySize;
			break;
		case GMEM_SPACE_GEVENT:
			if( GMEM_SPACE_GEVENT_PLANE_NUM <= ucPlane ){
				return FALSE;
			}
			aulGEventMemoryUseSize[ucPlane] -= ulMemorySize;
			break;
		case GMEM_SPACE_GRESOURCE:
			if( GMEM_SPACE_GRESOURCE_PLANE_NUM <= ucPlane ){
				return FALSE;
			}
			aulGResourceMemoryUseSize[ucPlane] -= ulMemorySize;
			break;
		case GMEM_SPACE_GPI:
			if( GMEM_SPACE_GPI_PLANE_NUM <= ucPlane ){
				return FALSE;
			}
			aulGPIMemoryUseSize[ucPlane] -= ulMemorySize;
			break;
		case GMEM_SPACE_GWIN:
			if( GMEM_SPACE_GWIN_PLANE_NUM <= ucPlane ){
				return FALSE;
			}
			aulGWinMemoryUseSize[ucPlane] -= ulMemorySize;
			break;
		case GMEM_SPACE_GWIN_PANEL:
			if( GMEM_SPACE_GWIN_PANEL_PLANE_NUM <= ucPlane ){
				return FALSE;
			}
			aulGWinPanelMemoryUseSize[ucPlane] -= ulMemorySize;
			break;
		case GMEM_SPACE_GWIN_WINDOW:
			if( GMEM_SPACE_GWIN_WINDOW_PLANE_NUM <= ucPlane ){
				return FALSE;
			}
			aulGWinWindowMemoryUseSize[ucPlane] -= ulMemorySize;
			break;
		case GMEM_SPACE_USER:
			if( GMEM_SPACE_USER_PLANE_NUM <= ucPlane ){
				return FALSE;
			}
			aulGUserMemoryUseSize[ucPlane] -= ulMemorySize;
			break;
		default:
			return FALSE;
	}
	return TRUE;
}

/*
 *	summary:		メモリ使用量出力処理
 *
 *	parametet:		(i)LPCTSTR szFileName;	:出力ファイル名
 *
 *	return:			FALSE:出力失敗
 *					TRUE:出力成功
 *
 *	description:	szFileNameで指定されるファイルに実使用メモリサイズを出力する。
 */
short OutputMemoryUseSize( TCHAR* pFileName )
{
	int i;
	unsigned long ulMaxMemoryUseSize = 0;
	FILE *fp;
	fp = _tfopen( pFileName, TEXT("wt"));
	if( fp == NULL ){
		return FALSE;
	}

	_ftprintf( fp, TEXT("GMEM_SPACE_GDRAW       = %ldBytes\n"), aulGDrawMaxMemoryUseSize[0]);
	_ftprintf( fp, TEXT("GMEM_SPACE_GEVENT      = %ldBytes\n"), aulGEventMaxMemoryUseSize[0]);
	_ftprintf( fp, TEXT("GMEM_SPACE_GRESOURCE   = %ldBytes\n"), aulGResourceMaxMemoryUseSize[0]);
	_ftprintf( fp, TEXT("GMEM_SPACE_GPI         = %ldBytes\n"), aulGPIMaxMemoryUseSize[0]);
	_ftprintf( fp, TEXT("GMEM_SPACE_GWIN        = %ldBytes\n"), aulGWinMaxMemoryUseSize[0]);
	for( i = 0, ulMaxMemoryUseSize = 0; i < GMEM_SPACE_GWIN_PANEL_PLANE_NUM; i++ ){
		if( aulGWinPanelMaxMemoryUseSize[i] > ulMaxMemoryUseSize ){
			ulMaxMemoryUseSize = aulGWinPanelMaxMemoryUseSize[i];
		}
	}
	_ftprintf( fp, TEXT("GMEM_SPACE_GWIN_PANEL  = %ldBytes\n"), ulMaxMemoryUseSize);
	for( i = 0, ulMaxMemoryUseSize = 0; i < GMEM_SPACE_GWIN_WINDOW_PLANE_NUM; i++ ){
		if( aulGWinWindowMaxMemoryUseSize[i] > ulMaxMemoryUseSize ){
			ulMaxMemoryUseSize = aulGWinWindowMaxMemoryUseSize[i];
		}
	}
	_ftprintf( fp, TEXT("GMEM_SPACE_GWIN_WINDOW = %ldBytes\n"), ulMaxMemoryUseSize);
	_ftprintf( fp, TEXT("GMEM_SPACE_GUSER       = %ldBytes\n"), aulGUserMaxMemoryUseSize[0]);

	fclose(fp);
	return TRUE;
}

#endif /* _OUTPUTMEMORYSIZE_		*/

/*
 *	summary:		メモリ領域登録引数チェック処理
 *
 *	parameter:		(i)unsigned char ucMemorySpaceCount;		: 登録するメモリ領域情報の数
 *					(i)GMemorySpaceInformation *paMemorySpace;	:メモリ領域情報配列へのポインタ
 *
 *	return:			FALSE:	引数異常
 *					TRUE:	引数正常
 *
 *	description:	GPISetMemorySpaceの引数をチェックする。
 *
 *	exception:		ucMemorySpaceCountが0の場合:
 *						戻り値:FALSE
 *					paMemorySpaceがNULLの場合:
 *						戻り値:FALSE
 *					CheckMemorySpaceInformationの戻り値がFALSEの場合: 
 *						戻り値:FALSE
 */
static short CheckSetMemorySpaceParameter( unsigned char ucMemorySpaceCount, GMemorySpaceInformation *paMemorySpace )
{
	unsigned char i;

	if( ucMemorySpaceCount == 0 ){
		return FALSE;
	}

	if( paMemorySpace == NULL ){
		return FALSE;
	}

	for( i = 0; i < ucMemorySpaceCount; i++ ){
		if( CheckMemorySpaceInformation( &paMemorySpace[i] ) == FALSE ){
			return FALSE;
		}
	}

	return TRUE;
}

/*
 *	summary:		メモリ領域情報チェック処理
 *
 *	parameter:		(i)GMemorySpaceInformation *paMemorySpace;	:メモリ領域情報配列へのポインタ
 *
 *	return:			FALSE:	設定異常
 *					TRUE:	設定正常
 *
 *	description:	GMemorySpaceInformation構造体の設定をチェックする。
 *
 *	exception:		pgmsiInfoがNULLの場合:
 *						戻り値:FALSE
 *					GetMemorySpaceManagerの戻り値がNULLの場合:
 *						戻り値:FALSE
 *					pgmsiInfo->pvMemorySpaceがNULLの場合:
 *						戻り値:FALSE
 *					pgmsiInfo->ulMemorySpaceSizeがGMEMORY_BOUNDARYの倍数でない場合
 *						戻り値:FALSE
 *					gmsiManager->ulMemorySpaceSizeが0でない場合(既に設定済みの場合)
 *						戻り値:FALSE
 */
static short CheckMemorySpaceInformation( GMemorySpaceInformation *pgmsiInfo )
{
	GMemorySpaceInformation *gmsiManager;

	if( pgmsiInfo == NULL ){
		return FALSE;
	}

	gmsiManager = GetMemorySpaceManager( pgmsiInfo->ucType, pgmsiInfo->ucPlane );
	if( gmsiManager == NULL ){
		return FALSE;
	}

	/* メモリ領域確認 */
	if( pgmsiInfo->pvMemorySpace == NULL ){
		return FALSE;
	}

	/* メモリサイズ確認 */
	if( (pgmsiInfo->ulMemorySpaceSize > 0) && (pgmsiInfo->ulMemorySpaceSize % GMEMORY_BOUNDARY ) != 0 ){
		return FALSE;
	}

	/* メモリ領域設定状態確認 */
	if( gmsiManager->ulMemorySpaceSize != 0 ){
		return FALSE;
	}

	return TRUE;
}

/*
 *	summary:		メモリ領域情報初期化処理
 *
 *	parameter:		(i)GMemorySpaceInformation *paMemorySpace;	:メモリ領域情報配列へのポインタ
 *
 *	return:			なし
 *
 *	description:	pgmsiInfoで指定されるメモリ管理情報にpgmsiInfoの内容で。
 *					設定を実施し、初期化を行う。メモリ領域は0xcdで初期化する。
 *
 *	exception:		GetMemorySpaceManagerの戻り値がNULLの場合:
 *						戻り値:なし
 */
static void InitMemorySpaceManagerParameter( GMemorySpaceInformation *pgmsiInfo )
{
	unsigned long l;
	GMemorySpaceInformation *gmsiManager;
	GMemory *pMemory;

	/* メモリ管理情報取得 */
	gmsiManager = GetMemorySpaceManager( pgmsiInfo->ucType, pgmsiInfo->ucPlane );
	if( gmsiManager == NULL ){
		return;
	}

	/* メモリ管理情報設定 */
	gmsiManager->ucType = pgmsiInfo->ucType;
	gmsiManager->ucPlane = pgmsiInfo->ucPlane;
	gmsiManager->pvMemorySpace = pgmsiInfo->pvMemorySpace;
	gmsiManager->ulMemorySpaceSize = pgmsiInfo->ulMemorySpaceSize;

	/* メモリ領域を0xcdで初期化 */
	for( l = 0; l < gmsiManager->ulMemorySpaceSize; l++ ){
		gmsiManager->pvMemorySpace[l] = (char)0xcd;
	}

	/* メモリ領域を未使用メモリ領域として設定 */
	gmsiManager->pgmNoUseMemoryTree = (GMemory*)gmsiManager->pvMemorySpace;
	memset( gmsiManager->pgmNoUseMemoryTree, 0, sizeof(GMemory) );

	pMemory = gmsiManager->pgmNoUseMemoryTree;
	pMemory->fUseSpace = FALSE;
	pMemory->ulSize = gmsiManager->ulMemorySpaceSize - sizeof(GMemory);
	pMemory->pvPrevMemorySpace = NULL;
	pMemory->pvSmallMemorySpace = NULL;
	pMemory->pvLargeMemorySpace = NULL;

#ifdef _OUTPUTMEMORYSIZE_
	InitMemoryUseSize( pgmsiInfo->ucType, pgmsiInfo->ucPlane );
#endif /* _OUTPUTMEMORYSIZE_	*/

}

/*
 *	summary:		メモリ領域情報取得処理
 *
 *	parameter:		(i)unsigned char ucType;
 *					(i)unsigned char ucPlane;
 *
 *	return:			NULL:該当するメモリ管理情報がない
 *					NULL以外:指定されたメモリ管理情報
 *
 *	description:	ucType、ucPlaneで指定されるメモリ管理情報を取得する
 *
 *	exception:		ucTypeで指定されるメモリ管理情報に該当のものがない場合:
 *						戻り値:NULL
 *					ucPlaneで指定されるメモリ管理情報プレーンに該当のものがない場合:
 *						戻り値:NULL
 */
GMemorySpaceInformation* GetMemorySpaceManager( unsigned char ucType, unsigned char ucPlane )
{
	unsigned char ucPlaneNum;
	GMemorySpaceInformation *gmsiManager;

	/* メモリ領域種類確認 */
	switch( ucType ){
		case GMEM_SPACE_GDRAW:
			ucPlaneNum = GMEM_SPACE_GDRAW_PLANE_NUM;
			gmsiManager = gmsiGDraw;
			break;
		case GMEM_SPACE_GEVENT:
			ucPlaneNum = GMEM_SPACE_GEVENT_PLANE_NUM;
			gmsiManager = gmsiGEvent;
			break;
		case GMEM_SPACE_GRESOURCE:
			ucPlaneNum = GMEM_SPACE_GRESOURCE_PLANE_NUM;
			gmsiManager = gmsiGResource;
			break;
		case GMEM_SPACE_GPI:
			ucPlaneNum = GMEM_SPACE_GPI_PLANE_NUM;
			gmsiManager = gmsiGPI;
			break;
		case GMEM_SPACE_GWIN:
			ucPlaneNum = GMEM_SPACE_GWIN_PLANE_NUM;
			gmsiManager = gmsiGWin;
			break;
		case GMEM_SPACE_GWIN_PANEL:
			ucPlaneNum = GMEM_SPACE_GWIN_PANEL_PLANE_NUM;
			gmsiManager = gmsiGWinPanel;
			break;
		case GMEM_SPACE_GWIN_WINDOW:
			ucPlaneNum = GMEM_SPACE_GWIN_WINDOW_PLANE_NUM;
			gmsiManager = gmsiGWinWindow;
			break;
		case GMEM_SPACE_USER:
			ucPlaneNum = GMEM_SPACE_USER_PLANE_NUM;
			gmsiManager = gmsiUser;
			break;
		default:
			return NULL;
			break;
	}

	/* メモリ領域プレーン確認 */
	if( ucPlane >= ucPlaneNum ){
		return NULL;
	}

	return &gmsiManager[ucPlane];
}

/*
 *	summary:		メモリ領域登録処理
 *
 *	parameter:		(i)unsigned char ucMemorySpaceCount;		: 登録するメモリ領域情報の数
 *					(i)GMemorySpaceInformation *paMemorySpace;	:メモリ領域情報配列へのポインタ
 *
 *	return:			0:		登録失敗
 *					1以上:	登録したメモリ領域情報の数
 *
 *	description:	ucMemorySpaceCountで指定した個数のGMemorySpaceInformationを
 *					GENIFA2に設定する。PaMemorySpaceにはucMemorySpaceCountで指定
 *					した数分のGMemorySpaceInformationを配列にして渡す。
 *
 *	exception:		引数確認のCheckSetMemorySpaceParameterの戻り値がNULLの場合:
 *						戻り値:0
 */
short GPISetMemorySpace( unsigned char ucMemorySpaceCount, GMemorySpaceInformation *paMemorySpace )
{
	unsigned int i;

	/* 引数確認 */
	if( CheckSetMemorySpaceParameter( ucMemorySpaceCount, paMemorySpace ) == FALSE ){
		return 0;
	}

	for( i = 0; i < ucMemorySpaceCount; i++ ){
		InitMemorySpaceManagerParameter( &paMemorySpace[i] );
	}

	return ucMemorySpaceCount;
}

/*
 *	summary:		メモリ領域削除処理
 *
 *	parameter:		(i)unsigned char ucType;	: 削除するメモリ領域種類
 *					(i) unsigned char ucPlane;	: 削除するメモリプレーン番号
 *
 *	return:			0:削除失敗
 *					1:削除成功
 *
 *	description:	ucTypeとucPlaneで指定される登録されたメモリ領域を削除する。
 *
 *	exception:		メモリ管理情報取得のGetMemorySpaceManagerの戻り値がNULLの場合:
 *						戻り値:FALSE
 */
short GPIDeleteMemorySpace( 	unsigned char ucType, unsigned char ucPlane )
{
	GMemorySpaceInformation *gmsiManager;

	/* メモリ管理情報取得 */
	gmsiManager = GetMemorySpaceManager( ucType, ucPlane );
	if( gmsiManager == NULL ){
		return FALSE;
	}

	if( gmsiManager->ucType != ucType ){
		return FALSE;
	}
	
	if( gmsiManager->ucPlane != ucPlane ){
		return FALSE;
	}

	memset( gmsiManager, 0, sizeof(GMemorySpaceInformation) );

	return TRUE;
}

/*
 *	summary:		メモリ取得処理
 *
 *	parameter:	(i)unsigned char ucType;	:メモリを取得するメモリ領域種類
 *					　	GMEM_SPACE_GDRAW(1)			:Gdrawで使用するメモリ領域
 *　					GMEM_SPACE_GPI(4)			:GPIで使用するメモリ領域
 *　					GMEM_SPACE_GWIN(5)			:GWinで使用するメモリ領域
 *　					GMEM_SPACE_GWIN_PANEL(6)	:GWinのベースで使用するメモリ領域
 *　					GMEM_SPACE_GWIN_WINDOW(7)	:GWinのウィンドウで使用するメモリ領域
 *　					GMEM_SPACE_USER(8)			:ユーザが使用するメモリ領域
 *				(i)unsigned char ucPlane;	: メモリを取得するメモリ領域プレーン番号
 *				(i)unsigned long ulMemorySpaceSize;	:取得するメモリのサイズ
 *	return:	NULL:メモリ確保失敗
 *			NULL以外:取得したメモリの先頭アドレス
 *
 *	description:	指定したメモリ領域から指定サイズ分メモリを取得する。取得に失敗した場合
 *					にはNULLを戻り値として返す。
 *
 *	exception:		メモリ管理情報取得のGetMemorySpaceManagerの戻り値がNULLの場合:
 *						戻り値:NULL
 * 
 *					ulMemorySpaceSizeが0の場合:
 *						戻り値:NULL
 *
 *					未使用メモリ領域が見つからなかった場合
 *					(SearchGMemoryBinaryTreeの戻り値がNULL)
 *						戻り値:NULL;
 *
 *					見つかった未使用メモリ領域を2分木からの削除に失敗した場合
 *					(RemoveGMemoryBinaryTreeの戻り値がFALSE)
 *						戻り値:NULL;
 */
void* GPIMemoryAlloc( 	unsigned char ucType, unsigned char ucPlane, unsigned long ulMemorySpaceSize)
{
	char *pcMemory;
	GMemory *pvFindMemory,*pvDivMemory;
	GMemory *pvNextMemory;
	GMemorySpaceInformation *gmsiManager;
#ifdef _OUTPUTMEMORYSIZE_
	unsigned long ulMemoryUseSize;
#endif /* _OUTPUTMEMORYSIZE_ 	*/

	/* メモリ管理情報取得 */
	gmsiManager = GetMemorySpaceManager( ucType, ucPlane );
	if( gmsiManager == NULL ){
		return FALSE;
	}

	if( gmsiManager->ucType != ucType ){
		return FALSE;
	}
	
	if( gmsiManager->ucPlane != ucPlane ){
		return FALSE;
	}

	if( ulMemorySpaceSize == 0 ){
		return NULL;
	}

	/* GMEMORY_BOUNDARYに補正 */
	ulMemorySpaceSize = (ulMemorySpaceSize + sizeof(GMemory) + (GMEMORY_BOUNDARY - 1));
	ulMemorySpaceSize &= GMEMORY_BOUNDARY_MASK;
#ifdef _OUTPUTMEMORYSIZE_
	ulMemoryUseSize = ulMemorySpaceSize;
#endif /* _OUTPUTMEMORYSIZE_ 	*/

	/* メモリ情報分減算 */
	ulMemorySpaceSize -= sizeof(GMemory);

	pvFindMemory = SearchGMemoryBinaryTree( gmsiManager->pgmNoUseMemoryTree, ulMemorySpaceSize );

	if( pvFindMemory == NULL ){
		return NULL;
	}

	/* 未使用メモリ領域削除処理 */
	if( RemoveGMemoryBinaryTree( &gmsiManager->pgmNoUseMemoryTree, pvFindMemory ) == FALSE ){
		return NULL;
	}

	pvFindMemory->fUseSpace = TRUE;
	pcMemory = (char*)&pvFindMemory[1];

	/* 未使用メモリ領域分割処理 */
	if( pvFindMemory->ulSize > ulMemorySpaceSize ){
		pvDivMemory = (GMemory*)(&pcMemory[ulMemorySpaceSize]);
		memset( pvDivMemory, 0, sizeof(GMemory) );
		pvDivMemory->fUseSpace = FALSE;
		pvDivMemory->ulSize = pvFindMemory->ulSize - ulMemorySpaceSize - sizeof(GMemory);
		pvDivMemory->pvPrevMemorySpace = pvFindMemory;
		pvDivMemory->pvSmallMemorySpace = NULL;
		pvDivMemory->pvLargeMemorySpace = NULL;

		pvNextMemory = (GMemory*)&((char*)pvDivMemory)[sizeof(GMemory) + pvDivMemory->ulSize];
		if( (char*)pvNextMemory >= gmsiManager->pvMemorySpace && (char*)pvNextMemory < &gmsiManager->pvMemorySpace[gmsiManager->ulMemorySpaceSize] ){
			pvNextMemory->pvPrevMemorySpace = pvDivMemory;
		}

		gmsiManager->pgmNoUseMemoryTree = AddGMemoryBinaryTree( gmsiManager->pgmNoUseMemoryTree, pvDivMemory );

		pvFindMemory->ulSize = ulMemorySpaceSize;
	}

#ifdef _OUTPUTMEMORYSIZE_
	AddMemoryUseSize( ucType, ucPlane, ulMemoryUseSize );
#endif /* _OUTPUTMEMORYSIZE_ 	*/
	return (void*)pcMemory;
}

/*
 *	summary:		メモリ解放処理
 *
 *	parameter:		(i)unsigned char ucType;	:メモリを解放するメモリ領域種類
 *					　	GMEM_SPACE_GDRAW(1)			:Gdrawで使用するメモリ領域
 *　					GMEM_SPACE_GPI(4)			:GPIで使用するメモリ領域
 *　					GMEM_SPACE_GWIN(5)			:GWinで使用するメモリ領域
 *　					GMEM_SPACE_GWIN_PANEL(6)	:GWinのベースで使用するメモリ領域
 *　					GMEM_SPACE_GWIN_WINDOW(7)	:GWinのウィンドウで使用するメモリ領域
 *　					GMEM_SPACE_USER(8):ユーザが使用するメモリ領域
 *					(i)unsigned char ucPlane;	: メモリを解放するメモリ領域プレーン番号
 *					(i)void* pvMemory;			:解放するメモリ
 *
 *	return:			NULL:メモリ確保失敗
 *					NULL以外:取得したメモリの先頭アドレス
 *
 *	description:	指定したメモリ領域から指定サイズ分メモリを取得する。
 *					取得に失敗した場合にはNULLを戻り値として返す。内部処理としては
 *					GPIMemoryAllocを呼び出す。
 *
 *	exception:		メモリ管理情報取得のGetMemorySpaceManagerの戻り値がNULLの場合:
 *						戻り値:FALSE
 *
 *					pvFreeMemoryがNULLの場合:
 *						戻り値:FALSE
 *
 *					pvFreeMemoryがメモリ領域の範囲外の場合:
 *						戻り値:FALSE
 */
short GPIMemoryFree ( 	unsigned char ucType, unsigned char ucPlane, void* pvFreeMemory)
{
	unsigned long ulSize;
	GMemory *pvMemory;
	GMemory *pvPrevMemory,*pvNextMemory;
	GMemorySpaceInformation *gmsiManager;
#ifdef _OUTPUTMEMORYSIZE_
	unsigned long ulMemoryUseSize;
#endif /* _OUTPUTMEMORYSIZE_ 	*/

	/* メモリ管理情報取得 */
	gmsiManager = GetMemorySpaceManager( ucType, ucPlane );
	if( gmsiManager == NULL ){
		return FALSE;
	}

	if( gmsiManager->ucType != ucType ){
		return FALSE;
	}
	
	if( gmsiManager->ucPlane != ucPlane ){
		return FALSE;
	}

	if( pvFreeMemory == NULL ){
		return FALSE;
	}

	/* 解放メモリのアドレスチェック */
	pvMemory = (GMemory*)((char*)pvFreeMemory - sizeof(GMemory));
	ulSize = pvMemory->ulSize;
#ifdef _OUTPUTMEMORYSIZE_
	ulMemoryUseSize = ulSize + sizeof(GMemory);
#endif /* _OUTPUTMEMORYSIZE_ 	*/
	if( (char*)pvMemory < gmsiManager->pvMemorySpace || (char*)pvMemory >= &gmsiManager->pvMemorySpace[gmsiManager->ulMemorySpaceSize] ){
		return FALSE;
	}

	/* 解放メモリの前後のメモリ領域確認 */
	pvPrevMemory = pvMemory->pvPrevMemorySpace;
	if( (char*)pvPrevMemory >= gmsiManager->pvMemorySpace && (char*)pvPrevMemory < &gmsiManager->pvMemorySpace[gmsiManager->ulMemorySpaceSize] ){
		if( pvPrevMemory->fUseSpace == FALSE ){
			RemoveGMemoryBinaryTree( &gmsiManager->pgmNoUseMemoryTree, pvPrevMemory );
			pvMemory = MargeMemory( pvPrevMemory, pvMemory );
		}
	}

	pvNextMemory = (GMemory*)&((char*)pvFreeMemory)[ulSize];
	if( (char*)pvNextMemory >= gmsiManager->pvMemorySpace && (char*)pvNextMemory < &gmsiManager->pvMemorySpace[gmsiManager->ulMemorySpaceSize] ){
		if( pvNextMemory->fUseSpace == FALSE ){
			RemoveGMemoryBinaryTree( &gmsiManager->pgmNoUseMemoryTree, pvNextMemory );
			pvMemory = MargeMemory( pvMemory, pvNextMemory );
		}
	}
	pvMemory->fUseSpace = FALSE;

	pvNextMemory = (GMemory*)&((char*)pvMemory)[sizeof(GMemory) + pvMemory->ulSize];
	if( (char*)pvNextMemory >= gmsiManager->pvMemorySpace && (char*)pvNextMemory < &gmsiManager->pvMemorySpace[gmsiManager->ulMemorySpaceSize] ){
		pvNextMemory->pvPrevMemorySpace = pvMemory;
	}

	gmsiManager->pgmNoUseMemoryTree = AddGMemoryBinaryTree( gmsiManager->pgmNoUseMemoryTree, pvMemory );
#ifdef _OUTPUTMEMORYSIZE_
	RemoveMemoryUseSize( ucType, ucPlane, ulMemoryUseSize );
#endif /* _OUTPUTMEMORYSIZE_ 	*/

	return TRUE;
}

/*
 *	summary:		メモリ領域結合処理
 *
 *	parameter:		(i)GMemory *pvSrc1;	: 結合するメモリ領域1
 *					(i)GMemory *pvSrc2;	: 結合するメモリ領域2
 *
 *	return:			NULL:結合失敗
 *					NULL以外:結合したメモリアドレス
 *
 *	description:	pvSrc1とpvSrc2で指定されるメモリアドレスを結合する。
 *
 *	exception:		pvSrc1がNULLの場合:
 *						戻り値:FALSE
 *
 *					pvSrc2がNULLの場合:
 *						戻り値:FALSE
 */
static GMemory *MargeMemory( GMemory *pvSrc1, GMemory *pvSrc2 )
{
	GMemory *pvTmp;
	if( pvSrc1 == NULL || pvSrc2 == NULL ){
		return NULL;
	}
	if( pvSrc1 > pvSrc2 ){
		pvTmp = pvSrc1;
		pvSrc1 = pvSrc2;
		pvSrc2 = pvTmp;
	}

	pvSrc1->ulSize = pvSrc1->ulSize + sizeof(GMemory) + pvSrc2->ulSize;

	return pvSrc1;
}

/*
 *	summary:		メモリ管理2分木追加処理
 *
 *	parameter:		(i)GMemory*	pvNode;		:メモリ2分木のノード
 *					(i)GMemory* pvMemory;	:追加する未使用メモリ
 *
 *	return:			該当する位置に存在するべきノード
 *
 *	description:	pvNodeで示される2分木にpvMemoryを追加する。
 *					pvNodeがNULLの場合は、その位置にノードが存在しないため、
 *					pvMemoryをその位置のノードとして戻す。
 *					pvNodeがNULLでない場合は、以下の条件にしたがって再度
 *					AddGMemoryBinaryTreeを呼び出す。
 *						pvNode->ulSize >= pvMemory->ulSizeの場合
 *							pvNode->pvSmallMemorySpaceとpvMemoryでAddGMemoryBinaryTree実施
 *							戻り値をpvNode->pvSmallMemorySpaceに格納
 *						pvNode->ulSize < pvMemory->ulSizeの場合
 *							pvNode->pvLargeMemorySpaceとpvMemoryでAddGMemoryBinaryTree実施
 *							戻り値をpvLargeMemorySpaceに格納
 */
GMemory* AddGMemoryBinaryTree( GMemory *pvNode, GMemory *pvMemory )
{
	/* 追加するノードの確認 */
	if( pvMemory == NULL ){
		return pvNode;
	}

	/* 木ノードの確認 */
	if( pvNode == NULL ){
		return pvMemory;
	}

	/* 大小確認 */
	if( pvNode->ulSize >= pvMemory->ulSize ){
		pvNode->pvSmallMemorySpace = AddGMemoryBinaryTree( pvNode->pvSmallMemorySpace, pvMemory );
	}else{
		pvNode->pvLargeMemorySpace = AddGMemoryBinaryTree( pvNode->pvLargeMemorySpace, pvMemory );
	}

	return pvNode;
}

/*
 *	summary:		メモリ管理2分木検索処理
 *
 *	parameter:		(i)GMemory*	pvNode;		:メモリ2分木のノード
 *					(i)unsigned long ulSize;:検索する未使用メモリのサイズ
 *
 *	return:			NULL:指定サイズを持つメモリ領域は存在しない。
 *					NULL以外:指定サイズの未使用メモリ領域を発見
 *
 *	description:	ulSizeで指定される未使用メモリ領域をpvNodeで示される2分木から
 *					検索する。方針としては、指定サイズを獲得できる未使用メモリの
 *					中で最小のみ使用メモリ領域を取得すること。
 */
GMemory* SearchGMemoryBinaryTree( GMemory *pvNode, unsigned long ulSize )
{
	GMemory *pvMemory;

	if( pvNode == NULL ){
		return NULL;
	}

	if( pvNode->ulSize > ulSize ){
		pvMemory = SearchGMemoryBinaryTree( pvNode->pvSmallMemorySpace, ulSize );
		if( pvMemory != NULL ){
			return pvMemory;
		}
	}else if( pvNode->ulSize < ulSize ){
		return SearchGMemoryBinaryTree( pvNode->pvLargeMemorySpace, ulSize );
	}
	return pvNode;
}

/*
 *	summary:		メモリ管理2分木検索削除
 *
 *	parameter:		(i)GMemory*	pvNode;		:メモリ2分木のノード
 *					(i)GMemory*	pvMemory;		:削除する未使用メモリのサイズ
 *
 *	return:			FALSE:削除する未使用メモリが2分木から見つからなかった
 *					TRUE:削除する未使用メモリが2分木から見つかった
 *
 *	description:	pvMemoryで指定される未使用メモリ領域をpvNodeで示される
 *					2分木から削除します。
 *	
 *	exception:		pvMemoryがNULLの場合
 *						戻り値:FALSE
 *
 *					pvNodeがNULLの場合
 *						戻り値:FALSE
 * 
 *					*pvNodeがNULLの場合
 *						戻り値:FALSE
 */
static short RemoveGMemoryBinaryTree( GMemory **pvNode, GMemory *pvMemory )
{
	/* 引数チェック */
	if( pvMemory == NULL ){
		return FALSE;
	}

	if( pvNode == NULL ){
		return FALSE;
	}

	if( *pvNode == NULL ){
		return FALSE;
	}

	/* 該当するメモリ情報か確認 */
	if( *pvNode == pvMemory ){
		*pvNode = AddGMemoryBinaryTree( (*pvNode)->pvSmallMemorySpace, (*pvNode)->pvLargeMemorySpace );
		pvMemory->pvSmallMemorySpace = NULL;
		pvMemory->pvLargeMemorySpace = NULL;
		return TRUE;
	}

	/* 該当しないメモリ情報:サイズで木選択 */
	if( (*pvNode)->ulSize >= pvMemory->ulSize ){
		return RemoveGMemoryBinaryTree( &(*pvNode)->pvSmallMemorySpace, pvMemory );
	}else if( (*pvNode)->ulSize < pvMemory->ulSize ){
		return RemoveGMemoryBinaryTree( &(*pvNode)->pvLargeMemorySpace, pvMemory );
	}

	return FALSE;
}
