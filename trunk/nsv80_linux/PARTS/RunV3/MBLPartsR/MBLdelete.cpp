// @(h) MBLdelete.cpp

// @(s) 
//		マルチボタンランプ部品のメンバ関数群
//		ランメイン部とマルチボタンランプ部品とのＩ／Ｆ関数群を集めたものである。
//

// 作成     2006.07.20 (s.okui)

// 修正履歴
// 2006.07.20 s.okui	新規作成

#include "partscommoninclude.h"
#include "StructMBLParts.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#ifndef _LINUX
inline void noFunc(...){}
#define ASSERT noFunc
#endif /* LINUX */

extern PANEL_MULTI_FUNC_PROC mblproc[PANEL_FUNCTION_NUM];

/**
 * MBLDeleteの説明 \n
 * マルチファンクション情報を破棄する \n
 *
 * @param void*					pHandle	\n
 *									I : 部品ハンドル \n
 *
 * @return NONE \n
 *
 * @see	IPPIDeleteParts \n
 */
void MBLDelete( void* pHandle )
{
	PPANEL_MULTIFUNC_PARTS_RUN pData = NULL;
	int i;
	
	/* 引数チェック */
	if( pHandle == NULL ){
		return;
	}
	
	pData = ( PPANEL_MULTIFUNC_PARTS_RUN )IPSSGetMyData( pHandle );

	if( pData ){
		/* ユーザ情報 */
		MBLDeleteUser( pHandle, pData->szLibName, pData->dwUserDataSize, &pData->pvUserData );
		/* タッチ基本情報 */
		MBLDeleteTouch( pHandle, &pData->ppnlTouch );
		/* タッチON情報 */
		MBLDeleteTouchOn( pHandle, &pData->ppnlTouchOn );
		/* タッチOFF情報 */
		MBLDeleteTouchOff( pHandle, &pData->ppnlTouchOff );
		/* 値変化情報 */
		MBLDeleteValueChange( pHandle, &pData->ppnlValueChange );
		/* 色情報 */
		MBLDeleteColor( pHandle, &pData->ppnlColor );
		/* 形状ファイル */
		MBLDeleteFile( pHandle, pData->wShapeFileNum, &pData->ppnlShapeFile );
		/* 多角形／扇形情報 */
		MBLDeleteShape( pHandle, pData->wShapeNum, &pData->ppnlShape );
		/* 銘板情報(文字列テーブル) */
		MBLDeleteCaptionTxtTable( pHandle, pData->nLang, pData->wStateNum, &pData->ppnlCaption, &pData->ppnlTxtIndex );
		/* 銘板情報(直接指定) */
		MBLDeleteCaptionDirect( pHandle, pData->nLang, pData->wStateNum, &pData->ppnlCaption, pData->nBmpData, &pData->pTTBitmap );
		/* 銘板情報(テキストファイル) */
		MBLDeleteCaptionTxtFile( pHandle, pData->nLang, 1, &pData->ppnlCaption, &pData->ppnlCaptionFile );
		/* ファイル内のテキストデータ */
		if( pData->pszDisp ){
			for( i = 0; i < IPSSGetLanguageNum( pHandle ); i++ ){
				MBL_MEM_FREE( pData->pszDisp[i] );
			}
			MBL_MEM_FREE( pData->pszDisp );
		}
		/* フォントインデックス */
		MBL_MEM_FREE( pData->pnFontNum );
		/* 部品情報 */
		MBL_MEM_FREE( pData );
	}
}

/**
 * MBLDeleteUserの説明 \n
 * ユーザ情報を破棄する \n
 *
 * @param void*					pHandle	\n
 *									I : 部品ハンドル \n
 * @param TCHAR*				szLibName \n
 *									I : ライブラリ名 \n
 * @param DWORD					dwUserDataSize \n
 *									I : 拡張情報サイズ \n
 * @param void**				ppvUserData \n
 *									I/O:拡張情報格納変数のポインタ \n
 *
 * @return NONE \n
 *
 * @see	MBLDelete \n
 */
void MBLDeleteUser( void* pHandle, TCHAR* szLibName, DWORD dwUserDataSize, void** ppvUserData )
{
	if( ppvUserData ){
		MBL_MEM_FREE( *ppvUserData );
	}
}

/**
 * MBLDeleteMultiFunctionの説明 \n
 * マルチファンクション情報を破棄する \n
 *
 * @param void*					pHandle	\n
 *									I : 部品ハンドル \n
 * @param WORD					wNum \n
 *									I : 数 \n
 * @param WORD**				ppwFuncID \n
 *									I/O: ID数のポインタ \n
 * @param void**				pppnlFunc \n
 *									I/O: ファンクション情報格納変数のポインタ \n
 * @return NONE \n
 *
 * @see	MBLDelete \n
 */
void MBLDeleteMultiFunction( void* pHandle, WORD wNum, WORD** ppwFuncID, void*** ppppnlFunc )
{
	int i = 0;

	if( ppwFuncID == NULL || ppppnlFunc == NULL ){
		return;
	}

	for( i = 0; i < wNum; i++ ){		
		if( mblproc[( *ppwFuncID )[i]].procFree ){
			mblproc[( *ppwFuncID )[i]].procFree( pHandle, ( *ppppnlFunc )[i] );
			MBL_MEM_FREE( ( *ppppnlFunc )[i] );	
		}
	}
	MBL_MEM_FREE( *ppppnlFunc );	
	MBL_MEM_FREE( *ppwFuncID );		
}

/**
 * MBLDeleteTouchの説明 \n
 * タッチ基本情報を破棄する \n
 *
 * @param void*							pHandle	\n
 *											I : 部品ハンドル \n
 * @param PPANEL_MULTIFUNC_TOUCH_RUN*	pppnlTouch \n
 *											I/O: タッチ基本情報格納変数のポインタ \n
 * @return NONE \n
 *
 * @see	MBLDelete \n
 */
void MBLDeleteTouch( void* pHandle, PPANEL_MULTIFUNC_TOUCH_RUN* pppnlTouch )
{
	if( pppnlTouch ){		
		MBL_MEM_FREE( *pppnlTouch );
	}	
}

/**
 * MBLDeleteTouchOnの説明 \n
 * タッチON基本情報を破棄する \n
 *
 * @param void*							pHandle	\n
 *											I : 部品ハンドル \n
 * @param PPANEL_MULTIFUNC_TOUCHON_RUN*	pppnlTouchOn \n
 *											I/O: タッチON情報格納変数のポインタ \n
 * @return NONE \n
 *
 * @see	MBLDelete \n
 */
void MBLDeleteTouchOn( void* pHandle, PPANEL_MULTIFUNC_TOUCHON_RUN* pppnlTouchOn )
{
	PPANEL_MULTIFUNC_TOUCHON_RUN ppnlTouchOn = NULL;

	if( pppnlTouchOn ){
		ppnlTouchOn = *pppnlTouchOn;
		if( ppnlTouchOn ){
			MBLDeleteMultiFunction( pHandle, ppnlTouchOn->wNum, &ppnlTouchOn->pwFuncID, &ppnlTouchOn->pppnlFunc );				
		}
		MBL_MEM_FREE( *pppnlTouchOn );
	}	
}

/**
 * MBLDeleteTouchOffの説明 \n
 * タッチOFF基本情報を破棄する \n
 *
 * @param void*								pHandle	\n
 *												I : 部品ハンドル \n
 * @param PPANEL_MULTIFUNC_TOUCHOFF_RUN*	pppnlTouchOff \n
 *												I/O: タッチOFF情報格納変数のポインタ \n
 * @return NONE \n
 *
 * @see	MBLDelete \n
 */
void MBLDeleteTouchOff( void* pHandle, PPANEL_MULTIFUNC_TOUCHOFF_RUN* pppnlTouchOff )
{
	PPANEL_MULTIFUNC_TOUCHOFF_RUN ppnlTouchOff = NULL;

	if( pppnlTouchOff ){		
		ppnlTouchOff = *pppnlTouchOff;
		if( ppnlTouchOff ){
			MBLDeleteMultiFunction( pHandle, ppnlTouchOff->wNum, &ppnlTouchOff->pwFuncID, &ppnlTouchOff->pppnlFunc );			
		}
		MBL_MEM_FREE( *pppnlTouchOff );
	}	
}

/**
 * MBLDeleteValueChangeの説明 \n
 * 値変化時情報を破棄する \n
 *
 * @param void*								pHandle	\n
 *												I : 部品ハンドル \n
 * @param PPANEL_MULTIFUNC_VALUECHANGE_RUN*	pppnlTouchOff \n
 *												I/O: 値変化時情報格納変数のポインタ \n
 * @return NONE \n
 *
 * @see	MBLDelete \n
 */
void MBLDeleteValueChange( void* pHandle, PPANEL_MULTIFUNC_VALUECHANGE_RUN* pppnlValueChange )
{
	PPANEL_MULTIFUNC_VALUECHANGE_RUN ppnlValueChange = NULL;

	if( pppnlValueChange ){
		ppnlValueChange = *pppnlValueChange;
		if( ppnlValueChange ){
			MBLDeleteMultiFunction( pHandle, ppnlValueChange->wNum, &ppnlValueChange->pwFuncID, &ppnlValueChange->pppnlFunc );					
		}
		MBL_MEM_FREE( *pppnlValueChange );
	}	
}

/**
 * MBLDeleteColorの説明 \n
 * 色情報を破棄する \n
 *
 * @param void*							pHandle	\n
 *											I : 部品ハンドル \n
 * @param PPANEL_MULTIFUNC_COLOR_RUN*	pppnlColor \n
 *											I/O: 色報格納変数のポインタ \n
 * @return NONE \n
 *
 * @see	MBLDelete \n
 */
void MBLDeleteColor( void* pHandle, PPANEL_MULTIFUNC_COLOR_RUN* pppnlColor )
{
	if( pppnlColor ){
		MBL_MEM_FREE( *pppnlColor );
	}
}


/**
 * MBLDeleteShapeの説明 \n
 * 図形情報を破棄する \n
 *
 * @param void*						pHandle	\n
 *										I : 部品ハンドル \n
 * @param WORD						wNum \n
 *										I : 数 \ 
 * @param PPANEL_MULTIFUNC_SHAPE*	pppnlShape \n
 *										I/O: 図形情報格納変数のポインタ \n
 * @return NONE \n
 *
 * @see	MBLDelete \n
 */
void MBLDeleteShape( void* pHandle, WORD wNum, PPANEL_MULTIFUNC_SHAPE* pppnlShape )
{
	PPANEL_MULTIFUNC_SHAPE	ppnlShape	= NULL;
	int						i			= 0;

	if( pppnlShape && *pppnlShape ){
		ppnlShape = *pppnlShape;
		for( i = 0; i < wNum; i++ ){
			if( ppnlShape[i].pnlShape.para.wType == ACT_POLY ){
				MBL_MEM_FREE( ppnlShape[i].pnlShape.shape_data.data.is_poly.pts );
			}
		}
		MBL_MEM_FREE( *pppnlShape );
	}
}

/**
 * MBLDeleteFileの説明 \n
 * ファイル情報を破棄する \n
 *
 * @param void*						pHandle	\n
 *										I : 部品ハンドル \n
 * @param WORD						wNum \n
 *										I : 数 \ 
 * @param PPANEL_MULTIFUNC_FILE*	pppnlFile \n
 *										I/O: ファイル形情報格納変数のポインタ \n
 * @return NONE \n
 *
 * @see	MBLDelete \n
 */
void MBLDeleteFile( void* pHandle, WORD wNum, PPANEL_MULTIFUNC_FILE* pppnlFile )
{
	int i = 0;

	if( wNum == 0 ){
		return;
	}

	if( pppnlFile && *pppnlFile ){
		for( i = 0; i < wNum; i++ ){
			MBL_MEM_FREE( ( *pppnlFile )[i].pnlFile.pszFileName );
			( *pppnlFile )[i].pnlFile.nStrlen = 0;
		}
		MBL_MEM_FREE( *pppnlFile );
	}
}

/**
 * MBLDeleteFileの説明 \n
 * ファイル情報を破棄する \n
 *
 * @param void*						pHandle	\n
 *										I : 部品ハンドル \n
 * @param WORD						wNum \n
 *										I : 数 \ 
 * @param PPANEL_MULTIFUNC_FILE*	pppnlFile \n
 *										I/O: ファイル形情報格納変数のポインタ \n
 * @return NONE \n
 *
 * @see	MBLDelete \n
 */
void MBLDeleteCaption( void* pHandle, WORD wLangNum, WORD wStateNum, PPANEL_CAPTION1* pppnlCaption )
{
	int				nIndex		= 0;
	int				i			= 0;
	int				j			= 0;

	if( wLangNum * wStateNum == 0 ){
		return;
	}

	if( pppnlCaption && *pppnlCaption ){
		for( i = 0; i < wLangNum; i++ ){
			for( j = 0; j < wStateNum; j++ ){
				nIndex = i * wStateNum + j;
				MBL_MEM_FREE( ( *pppnlCaption )[nIndex].pszCaption );
				( *pppnlCaption )[nIndex].nStrlen = 0;
			}
		}
		MBL_MEM_FREE( *pppnlCaption );
	}
}

/**
 * MBLDeleteBitmapFontの説明 \n
 * フォントのビットマップデータを破棄する \n
 *
 * @param void*						pHandle	\n
 *										I : 部品ハンドル \n
 * @param WORD						wLangNum \n
 *										I : 言語数 \
 * @param WORD						wStateNum \n
 *										I : 状態数 \ 
 * @param void**					ppTTBitmap \n
 *										I/O: フォントのビットマップデータ情報格納変数のポインタ \n
 * @return NONE \n
 *
 * @see	MBLDelete \n
 */
void MBLDeleteBitmapFont( void* pHandle, WORD wLangNum, WORD wStateNum, void*** ppTTBitmap )
{
	int i = 0;
	int j = 0;
	int nIndex = 0;

	if( wLangNum * wStateNum == 0 ){
		return;
	}

	if( ppTTBitmap && *ppTTBitmap ){
		for( i = 0; i < wStateNum; i++ ){
			for( j = 0; j < wLangNum; j++ ){
				nIndex = i * wLangNum + j;
				IPSSFreeStrBmp( ( *ppTTBitmap )[nIndex] );
			}
		}
		MBL_MEM_FREE( *ppTTBitmap );
	}
}

/**
 * MBLDeleteBitmapFontの説明 \n
 * 銘板情報（直接指定）を破棄する \n
 *
 * @param void*						pHandle	\n
 *										I : 部品ハンドル \n
 * @param WORD						wLangNum \n
 *										I : 言語数 \n
 * @param WORD						wStateNum \n
 *										I : 状態数 \n
 * @param PPANEL_CAPTION1*			pppnlCaption \n
 *										I/O:銘板情報 \n
 * short nBmpData					mBmpData \n
 *										I : フォントのビットマップデータ
 * @param void**					ppTTBitmap \n
 *										I/O: フォントのビットマップデータ情報格納変数のポインタ \n
 * @return NONE \n
 *
 * @see	MBLDelete \n
 */
void MBLDeleteCaptionDirect( void* pHandle, WORD wLangNum, WORD wStateNum, PPANEL_CAPTION1* pppnlCaption, short nBmpData, void*** ppTTBitmap )
{
	MBLDeleteCaption( pHandle, wLangNum, wStateNum, pppnlCaption );
	MBLDeleteBitmapFont( pHandle, wLangNum, wStateNum, ppTTBitmap );
}

/**
 * MBLDeleteCaptionTxtTableの説明 \n
 * 銘板情報(文字列テーブル)を破棄する \n
 *
 * @param void*						pHandle	\n
 *										I : 部品ハンドル \n
 * @param WORD						wLangNum \n
 *										I : 言語数 \n
 * @param WORD						wStateNum \n
 *										I : 状態数 \n
 * @param PPANEL_CAPTION1*			pppnlCaption \n
 *										I/O:銘板情報 \n
 * @param WORD**					ppwTxtIndex \n
 *										I/O: 文字列テーブルのインデックス情報格納変数のポインタ \n
 * @return NONE \n
 *
 * @see	MBLDelete \n
 */
void MBLDeleteCaptionTxtTable( void* pHandle, WORD wLangNum, WORD wStateNum, PPANEL_CAPTION1* pppnlCaption, PPANEL_MULTIFUNC_WORDDATA* ppnlTxtIndex )
{
	MBLDeleteCaption( pHandle, wLangNum, wStateNum, pppnlCaption );
	if( ppnlTxtIndex && *ppnlTxtIndex ){
		MBL_MEM_FREE( *ppnlTxtIndex );
	}
}

/**
 * MBLDeleteCaptionTxtFileの説明 \n
 * 銘板情報(テキストファイル)を破棄する \n
 *
 * @param void*						pHandle	\n
 *										I : 部品ハンドル \n
 * @param WORD						wLangNum \n
 *										I : 言語数 \n
 * @param WORD						wStateNum \n
 *										I : 状態数 \n
 * @param PPANEL_CAPTION1*			pppnlCaption \n
 *										I/O:銘板情報 \n
 * @param PPANEL_MULTIFUNC_FILE*	pppnlFile \n
 *										I/O: テキストファイル格納変数のポインタ \n
 * @return NONE \n
 *
 * @see	MBLDelete \n
 */
void MBLDeleteCaptionTxtFile( void* pHandle, WORD wLangNum, WORD wStateNum, PPANEL_CAPTION1* pppnlCaption, PPANEL_MULTIFUNC_FILE* pppnlFile )
{
	MBLDeleteCaption( pHandle, wLangNum, wStateNum, pppnlCaption );
	MBLDeleteFile( pHandle, wLangNum * wStateNum, pppnlFile );
}

