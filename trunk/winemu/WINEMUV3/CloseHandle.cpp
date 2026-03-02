// @(h) CloseHandle.c
//===========================================================================
// INTACORE for OS-9
// Windows-NT emurate function module.
// Auther: K. Hara (Aug.02.'99)
//===========================================================================
//CloseHandle
//	Handle management.
//===========================================================================

#include "runv3commoninclude.h"
#ifdef _LINUX
#include <sys/stat.h>
#endif

#ifdef DMALLOC
#include "dmalloc.h"
#endif



///////////////////////////////////////////////////////////////////////////////
/**
* CloseHandle(ハンドルのクローズ処理)\n
*   オープンされたハンドルをクローズする
*   Ver4:フォントハンドルのクローズ処理は無処理でOKとする
*
* @param	 HANDLE		hObject		I:ハンドル
*
* @return	TRUE  : ハンドルクローズ成功
*			FALSE : ハンドルが無効、クローズ失敗
*
*
* @note		[NSV670]データモジュールをアンリンク
*/
BOOL	CloseHandle(HANDLE hObject)
{
	PEMU_HANDLE	pLom;
	BOOL		bUnlink;			// unlink shared memory object flag.
	char		szName[NAME_MAX];
	int			result;
	error_code	ec;

	if ( hObject == NULL ) return( FALSE );

	pLom = (PEMU_HANDLE)hObject;

	result = 0;
	switch( pLom->type ) {
#if 0
		case WEM_HT_EVENT:		// event object
			if( (ec = _os_ev_unlink( pLom->loc.event )) != 0 ) {
				result = -1;
				break;
			}
			ec = _os_ev_delete( &pLom->szName[0] );
			if( ec != 0 && ec != 169 ) {	// 169 is can't be deleted
				result = -1;
			}
			break;
		case WEM_HT_MUTEX:		// mutex semaphore object
			break;		
		case WEM_HT_FILE:		// file object
			if(&pLom->loc.datamod.mh) { 
  				ec=_os_unlink(pLom->loc.datamod.mh);
  			}
			break;
		case WEM_HT_FONT:		// ﾌｫﾝﾄｵﾌﾞｼﾞｪｸﾄ
			/* Ver4 フォントハンドルのリリースは不要 */
			break;
		case WEM_HT_RC:			// [NSV7]ﾘｿｰｽ（GZLOAD版）をロードする
			char cmdprog[NAME_MAX]="";
			if(&pLom->loc.datamod.mh) { 
  				ec=_os_unlink(pLom->loc.datamod.mh);
  			}
			strcpy(cmdprog,"unlink -f ");
			strcat(cmdprog,pLom->szName);
			system (cmdprog);
			break;
#endif
		default:
			break;
	}
	if( result == -1 ) {
		return( FALSE );
	}

	// free descriptor area
	free( pLom );

	return( TRUE );
}

/* ======================================================================== */
/**
 * CreateNamedHandle関数の説明\n
 * エミュレータ用ハンドルの作成
 *
 * @param	char*				pszName	I:ファイル名
 * @param	int					nType	I:タイプ
 *
 * @return	PEMU_HANDLE			エミュレータ用ハンドル	 
 *
 * @see		 
 *
 * @note	[NSV670] データモジュールのリンク処理追加
*/
static EMU_HANDLE pLom;
PEMU_HANDLE CreateNamedHandle(char *pszName, int nType)
{	
	PEMU_HANDLE pLom;								// local memory base address.
	error_code	ec=0;								// OS-9ｴﾗｰｺｰﾄﾞ
    u_int16 attr_rev = mkattrevs(MA_REENT,1);		// ｱﾄﾘﾋﾞｭｰﾄ/ﾘﾋﾞｼﾞｮﾝ用
    u_int16 type_lang = mktypelang(MT_DATA,ML_ANY);	// ﾀｲﾌﾟ/言語を指定及び格納用
	u_int32 color=0;						

	// ﾊﾝﾄﾞﾙﾃﾞｨｽｸﾘﾌﾟﾀ領域の取得
	pLom = (PEMU_HANDLE)calloc(1, sizeof(EMU_HANDLE) );
	if( pLom == NULL ) {						// Not enough space
		TRACE16(("CreateNamedHandle_(pLom == NULL)\n"));
		return( NULL );
	}

	pLom->type = nType;
	if (pszName) 
		strncpy( &pLom->szName[0], pszName, NAME_MAX );

	/// [NSV670] 指定したﾃﾞｰﾀﾓｼﾞｭｰﾙとﾘﾝｸする
	switch( pLom->type ) {
//#ifndef _LINUX
	case WEM_HT_FILE:		// file object
#ifndef _LINUX
		ec = _os_load(pszName, &pLom->loc.datamod.mh, &pLom->loc.datamod.pmod, 
									(S_IREAD), &type_lang, &attr_rev, color);
#else
		ec = _os_link(&pszName, &pLom->loc.datamod.mh, &pLom->loc.datamod.pmod, &type_lang, &attr_rev);
#endif
		if( ec != SUCCESS ) {
			// free descriptor area
			free( pLom );
			return( NULL );
		}
		break;
	case WEM_HT_RC:			// [NSV7]ﾘｿｰｽ（GZLOAD版）をロードする
		ec = _os_link(&pszName, &pLom->loc.datamod.mh, &pLom->loc.datamod.pmod, &type_lang, &attr_rev);
		if( ec != SUCCESS ) {
			// free descriptor area
			free( (void *)pLom );
			return( NULL );
		}
		break;
//#endif
	default:
		break;
	}

	return( pLom );
}

