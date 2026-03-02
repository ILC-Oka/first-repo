// @(h) MBLif.cpp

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

#ifdef CPU_BIGEND
void IPSSChgEndianCap1( PANEL_CAPTION1 *Cap1 );
void IPSSChgEndianShape( PANEL_SHAPE *Shpae );
#endif

long MBLLoadStruct( void* pMem, WORD wMemSize, FILE* fp )
{
	WORD wStructSize = 0;
	BYTE* pBuffer = NULL;

	/* ファイルに保持されている構造体のサイズ読出 */
	if( IPSSfread( &wStructSize, sizeof( WORD ), 1, fp ) != 1 ){
		return 1;
	}

	/* 構造体格納用バッファ確保 */
	pBuffer = ( BYTE* )calloc( wStructSize, sizeof( BYTE ) );
	if( pBuffer == NULL ){
		return 1;
	}
	
	/* 構造体読出 */
	memcpy( pBuffer, &wStructSize, sizeof( WORD ) );
	if( IPSSfread( &pBuffer[sizeof( WORD )], wStructSize - sizeof( WORD ), 1, fp ) != 1 ){
		MBL_MEM_FREE( pBuffer );
		return 1;
	}

	/* メモリの構造体の方が大きい場合は、ファイル内の構造体のサイズ分コピー */
	if( wMemSize >= wStructSize ){
		memcpy( pMem, pBuffer, wStructSize );
	/* メモリの構造体の方が小さい場合は、メモリの構造体のサイズ分コピー */
	}else{
		memcpy( pMem, pBuffer, wMemSize );
	}

	MBL_MEM_FREE( pBuffer );

	return 0;
}


/**
 * MBLLoadの説明 \n
 * 画面読出し時にマルチボタンランプ部品の情報読出しを行なうために呼ばれる関数 \n
 * マルチ実行機能情報や付加情報はここで確保し読出しを行う \n
 *
 * @param void*			pHandle	I:部品ハンドル \n
 * @param file*			fp			I:ファイルポインタ \n
 *
 * @return	0 : ファイル読み出し成功 \n
 * @return	1 : ファイル読み出し失敗 \n
 *
 * @see	MBL_IPPIOnCommand \n
 * @todo 1. 2007.05.25 [仕様追加] タッチON/OFF/アドレスに連動機能追加
 */
long MBLLoad( void* pHandle, FILE* fp )
{
	PANEL_MULTIFUNC_PARTS			pnlMultiFunc = { 0 };
	PPANEL_MULTIFUNC_PARTS_RUN		pData = ( PPANEL_MULTIFUNC_PARTS_RUN )IPSSGetMyData( pHandle );
	WORD							wStateNum = 0;

	/* マルチファンクション部品情報読出 */
#ifdef SH_4
	if( get_PANEL_MULTIFUNC_PARTS( &pnlMultiFunc, fp ) != 1 ){
#else /* SH_4 */
	if( MBLLoadStruct( &pnlMultiFunc, sizeof( PANEL_MULTIFUNC_PARTS_RUN ), fp ) ){
#endif /* SH_$ */
		return 1;
	}

#ifdef CPU_BIGEND
	// マルチファンクション部品情報エンディアン変換
	chg_PANEL_MULTIFUNC_PARTS( &pnlMultiFunc );
#endif /* CPU_BIGEND */

	memcpy( pData, &pnlMultiFunc, sizeof( PANEL_MULTIFUNC_PARTS ) );

	/* ポインタ初期化  */
	pData->ppnlTouch		= NULL;
	pData->ppnlTouchOn		= NULL;
	pData->ppnlTouchOff		= NULL;
	pData->ppnlValueChange	= NULL;
	pData->ppnlColor		= NULL;
	pData->ppnlShapeFile	= NULL;
	pData->ppnlShape		= NULL;
	pData->ppnlCaption		= NULL;
	pData->ppnlCaptionFile	= NULL;
	pData->ppnlTxtIndex		= NULL;

	/* todo 1. 2007.05.25 仕様追加 : タッチ/ビットアドレスのON/OFFに連動 */
	if( pData->nChangeCaptionWay == CHANGE_CAPTION_WAY_NONE ){
		pData->wStateNum = 1;
	}else if( pData->nChangeCaptionWay == CHANGE_CAPTION_WAY_TOUCH || pData->nChangeCaptionWay == CHANGE_CAPTION_WAY_BIT ||
		pData->nChangeCaptionWay == CHANGE_CAPTION_WAY_TOUCH_AND_BIT){
		pData->wStateNum = 2;
	}else if( pData->nChangeCaptionWay == CHANGE_CAPTION_WAY_WORD ){
		pData->wStateNum = 16;
	}else{
		pData->wStateNum = 1;
	}

	/* ユーザ情報 */
	if( MBLLoadUser( pHandle, pData->szLibName, pData->dwUserDataSize, &pData->pvUserData, fp ) ){
		return 1;
	}
	/* タッチ基本情報 */
	if( MBLLoadTouch( pHandle, &pData->ppnlTouch, fp ) ){
		return 1;
	}
	/* タッチON情報 */
	if( MBLLoadTouchOn( pHandle, &pData->ppnlTouchOn, fp ) ){
		return 1;
	}
	/* タッチOFF情報 */
	if( MBLLoadTouchOff( pHandle, &pData->ppnlTouchOff, fp ) ){
		return 1;
	}
	/* タッチ操作を受け付けなければ、タッチ情報を破棄する */
	if( !pData->nTouch ){
		MBLDeleteTouch( pHandle, &pData->ppnlTouch );
		MBLDeleteTouchOn( pHandle, &pData->ppnlTouchOn );
		MBLDeleteTouchOff( pHandle, &pData->ppnlTouchOff );
	}
	/* 値変化情報 */
	if( MBLLoadValueChange( pHandle, &pData->ppnlValueChange, fp ) ){
		return 1;
	}
	/* 値変化時を行わなければ、値変化時情報を破棄する */
	if( !pData->nValueChange ){
		MBLDeleteValueChange( pHandle, &pData->ppnlValueChange );
	}
	/* 色情報 */
	if( MBLLoadColor( pHandle, pData->wColorNum, &pData->ppnlColor, fp ) ){
		return 1;
	}
	/* 形状ファイル */
	if( MBLLoadFile( pHandle, pData->wShapeFileNum, &pData->ppnlShapeFile, fp ) ){
		return 1;
	}
	/* 多角形／扇形情報 */
	if( MBLLoadShape( pHandle, pData->wShapeNum, &pData->ppnlShape, fp ) ){
		return 1;
	}
	/* 銘板情報(直接指定) */
	if( MBLLoadCaptionDirect( pHandle, pData->nLang, pData->wStateNum, &pData->ppnlCaption, pData->nBmpData, &pData->pTTBitmap, fp ) ){
		return 1;
	}
	/* 銘板直接指定でなければ、銘板情報を破棄する */
//	if( pData->nChangeCaptionWay != CHANGE_CAPTION_WAY_NONE ){
//		MBLDeleteCaptionDirect( pHandle, pData->nLang, pData->wStateNum, &pData->ppnlCaption, pData->nBmpData, &pData->pTTBitmap );		
// 	}
	/* 銘板情報(文字列テーブル) */
	if( pData->nTxtTable ){
		if( MBLLoadCaptionTxtTable( pHandle, pData->nLang, pData->wStateNum, pData->wTxtIndexNum, &pData->ppnlCaption, &pData->ppnlTxtIndex, fp ) ){
			return 1;
		}
	}
	/* 銘板情報(テキストファイル) */
	if( pData->nChangeCaptionWay == CHANGE_CAPTION_WAY_CAPTIONFILE ){
		if( MBLLoadCaptionTxtFile( pHandle, pData->nLang, 1, &pData->ppnlCaption, &pData->ppnlCaptionFile, fp ) ){
			return 1;
		}

		// マルチファンクション不具合068修正 2007-05-10 zhangling →
		if ( pData->pszDisp == NULL ) {
			pData->pszDisp = (_TCHAR**)calloc( pData->nLang, sizeof( _TCHAR*) );
			if ( pData->pszDisp == NULL ) {
				return 0;
			}
		}

		MBLLoadIndirectString(pHandle, 0);
		// マルチファンクション不具合068修正 2007-05-10 zhangling ←
	}

	return 0;
}

long MBLLoadUser( void* pHandle, TCHAR* szLibName, DWORD dwUserDataSize, void** ppvUserData, FILE* fp )
{
	if( szLibName[0] ){	
		if( dwUserDataSize > 0 ){
			*ppvUserData = malloc( dwUserDataSize );
			if( *ppvUserData == NULL ){
				return 1;
			}
			if( IPSSfread( *ppvUserData, dwUserDataSize, 1, fp ) != 1 ){
				MBL_MEM_FREE( *ppvUserData );
				return 1;
			}
		}
	}

	return 0;
}

/**
 * MBLLoadTouchの説明 \n
 * タッチ基本情報読出処理 \n
 * 
 * @param void*							pHandle \n
 *											I : ハンドル \n
 * @param PPANEL_MULTIFUNC_TOUCH_RUN*	pppnlTouch \n
 *											O : タッチ基本情報格納先 \n
 * @param FILE*							fp \n
 *											I : ファイルポインタ \n
 * @return	0 : ファイル読み出し成功 \n
 * @return	1 : ファイル読み出し失敗 \n
 *
 * @see	MBLLoad \n
 */
long MBLLoadTouch( void* pHandle, PPANEL_MULTIFUNC_TOUCH_RUN* pppnlTouch, FILE* fp )
{
	PPANEL_MULTIFUNC_TOUCH_RUN ppnlTouch = NULL;

	/* タッチ基本情報格納領域確保 */
	ppnlTouch = ( PPANEL_MULTIFUNC_TOUCH_RUN )calloc( 1, sizeof( PANEL_MULTIFUNC_TOUCH_RUN ) );
	if( ppnlTouch == NULL ){
		return 1;
	}
		
	/* タッチ基本情報読出 */	
#ifdef SH_4
	if( get_PANEL_MULTIFUNC_TOUCH( ppnlTouch, fp ) != 1 ){
#else /* SH_4 */
	if( MBLLoadStruct( ppnlTouch, sizeof( PANEL_MULTIFUNC_TOUCH_RUN ), fp ) ){
#endif /* SH_4 */
		MBL_MEM_FREE( ppnlTouch );
		return 1;
	}

#ifdef CPU_BIGEND
	/* エンディアン変換 */
	chg_PANEL_MULTIFUNC_TOUCH( ppnlTouch );
#endif /* CPU_BIGEND */	

	*pppnlTouch = ppnlTouch;

	return 0;
}

/**
 * MBLLoadTouchOnの説明 \n
 * タッチON情報読出処理 \n
 * 
 * @param void*							pHandle \n
 *											I : ハンドル \n
 * @param PPANEL_MULTIFUNC_TOUCHON_RUN	pppnlTouchOn \n
 *											O : タッチON情報格納先 \n
 * @param FILE*							fp \n
 *											I : ファイルポインタ \n
 * @return	0 : ファイル読み出し成功 \n
 * @return	1 : ファイル読み出し失敗 \n
 *
 * @see	MBLLoad \n
 */
long MBLLoadTouchOn( void* pHandle, PPANEL_MULTIFUNC_TOUCHON_RUN* pppnlTouchOn, FILE* fp  )
{
	PPANEL_MULTIFUNC_TOUCHON_RUN ppnlTouchOn = NULL;

	/* タッチON情報格納領域確保 */
	ppnlTouchOn = ( PPANEL_MULTIFUNC_TOUCHON_RUN )calloc( 1, sizeof( PANEL_MULTIFUNC_TOUCHON_RUN ) );
	if( ppnlTouchOn == NULL ){
		return 1;
	}
		
	/* タッチON情報読出 */
#ifdef SH_4
	if( get_PANEL_MULTIFUNC_TOUCHON( ppnlTouchOn, fp ) != 1 ){
#else /* SH_4 */
	if( MBLLoadStruct( ppnlTouchOn, sizeof( PANEL_MULTIFUNC_TOUCHON_RUN ), fp ) ){
#endif /* SH_4 */
		MBL_MEM_FREE( ppnlTouchOn );
		return 1;
	}

#ifdef CPU_BIGEND
	/* エンディアン変換 */
	chg_PANEL_MULTIFUNC_TOUCHON( ppnlTouchOn );
#endif /* CPU_BIGEND */	

	/* マルチファンクション情報読出 */
	if( MBLLoadMultiFunction( pHandle, ppnlTouchOn->wNum, &ppnlTouchOn->pwFuncID, &ppnlTouchOn->pppnlFunc, fp ) ){
		MBL_MEM_FREE( ppnlTouchOn );
		return 1;
	}

	*pppnlTouchOn = ppnlTouchOn;

	return 0;
}

/**
 * MBLLoadTouchOffの説明 \n
 * タッチOFF情報読出処理 \n
 * 
 * @param void*							pHandle \n
 *											I : ハンドル \n
 * @param PPANEL_MULTIFUNC_TOUCHOFF_RUN*	pppnlTouchOff \n
 *											O : タッチOFF情報格納先 \n
 * @param FILE*							fp \n
 *											I : ファイルポインタ \n
 * @return	0 : ファイル読み出し成功 \n
 * @return	1 : ファイル読み出し失敗 \n
 *
 * @see	MBLLoad \n
 */
long MBLLoadTouchOff( void* pHandle, PPANEL_MULTIFUNC_TOUCHOFF_RUN* pppnlTouchOff, FILE* fp )
{
	PPANEL_MULTIFUNC_TOUCHOFF_RUN ppnlTouchOff = NULL;

	/* タッチOFF情報格納領域確保 */
	ppnlTouchOff = ( PPANEL_MULTIFUNC_TOUCHOFF_RUN )calloc( 1, sizeof( PANEL_MULTIFUNC_TOUCHOFF_RUN ) );
	if( ppnlTouchOff == NULL ){
		return 1;
	}
		
	/* タッチON情報読出 */
#ifdef SH_4
	if( get_PANEL_MULTIFUNC_TOUCHOFF( ppnlTouchOff, fp ) != 1 ){
#else /* SH_4 */
	if( MBLLoadStruct( ppnlTouchOff, sizeof( PANEL_MULTIFUNC_TOUCHOFF_RUN ), fp ) ){
#endif /* SH_4 */
		MBL_MEM_FREE( ppnlTouchOff );
		return 1;
	}

#ifdef CPU_BIGEND
	/* エンディアン変換 */
	chg_PANEL_MULTIFUNC_TOUCHOFF( ppnlTouchOff );
#endif /* CPU_BIGEND */	

	/* マルチファンクション情報読出 */
	if( MBLLoadMultiFunction( pHandle, ppnlTouchOff->wNum, &ppnlTouchOff->pwFuncID, &ppnlTouchOff->pppnlFunc, fp ) ){
		MBL_MEM_FREE( ppnlTouchOff );
		return 1;
	}

	*pppnlTouchOff = ppnlTouchOff;

	return 0;
}

/**
 * MBLLoadValueChangeの説明 \n
 * 値変化時情報読出処理 \n
 * 
 * @param void*							pHandle \n
 *											I : ハンドル \n
 * @param PPANEL_MULTIFUNC_TOUCHOFF_RUN*	ppnlValueChange \n
 *											O : 値変化時情報格納先 \n
 * @param FILE*							fp \n
 *											I : ファイルポインタ \n
 * @return	0 : ファイル読み出し成功 \n
 * @return	1 : ファイル読み出し失敗 \n
 *
 * @see	MBLLoad \n
 */
long MBLLoadValueChange( void* pHandle, PPANEL_MULTIFUNC_VALUECHANGE_RUN* pppnlValueChange, FILE* fp )
{
	PPANEL_MULTIFUNC_VALUECHANGE_RUN ppnlValueChange = NULL;

	/* タッチOFF情報格納領域確保 */
	ppnlValueChange = ( PPANEL_MULTIFUNC_VALUECHANGE_RUN )calloc( 1, sizeof( PANEL_MULTIFUNC_VALUECHANGE_RUN ) );
	if( ppnlValueChange == NULL ){
		return 1;
	}
		
	/* タッチON情報読出 */
#ifdef SH_4
	if( get_PANEL_MULTIFUNC_VALUECHANGE( ppnlValueChange, fp ) != 1 ){
#else /* SH_4 */
	if( MBLLoadStruct( ppnlValueChange, sizeof( PANEL_MULTIFUNC_VALUECHANGE_RUN ), fp ) ){
#endif /* SH_4 */
		MBL_MEM_FREE( ppnlValueChange );
		return 1;
	}

#ifdef CPU_BIGEND
	/* エンディアン変換 */
	chg_PANEL_MULTIFUNC_VALUECHANGE( ppnlValueChange );
#endif /* CPU_BIGEND */	

	/* マルチファンクション情報読出 */
	if( MBLLoadMultiFunction( pHandle, ppnlValueChange->wNum, &ppnlValueChange->pwFuncID, &ppnlValueChange->pppnlFunc, fp ) ){
		MBL_MEM_FREE( ppnlValueChange );
		return 1;
	}

	*pppnlValueChange = ppnlValueChange;

	return 0;
}

/**
 * MBLLoadColorの説明 \n
 * 色情報読出処理 \n
 *
 * @param void*							pHandle \n
 *											I : ハンドル \n
 * @param WORD							wNum \n
 *											I : 数 \n
 * @param PPANEL_MULTIFUNC_COLOR*		pppnlColor \n
 *											O : 色情報格納先 \n
 * @param FILE*							fp \n
 *											I : ファイルポインタ \n
 *
 * @see	MBLLoad \n
 */
long MBLLoadColor( void* pHandle, WORD wNum, PPANEL_MULTIFUNC_COLOR_RUN* pppnlColor, FILE* fp )
{
	PPANEL_MULTIFUNC_COLOR_RUN ppnlColor = NULL;
	int i = 0;

	/* 数確認 */
	if( wNum == 0 ){
		return 0;
	}

	/* 色情報格納領域確保 */
	ppnlColor = ( PPANEL_MULTIFUNC_COLOR_RUN )calloc( wNum, sizeof( PANEL_MULTIFUNC_COLOR_RUN ) );
	if( ppnlColor == NULL ){
		return 1;
	}	

	for( i = 0; i < wNum; i++ ){
#ifdef SH_4
		if( get_PANEL_MULTIFUNC_COLOR( &ppnlColor[i], fp ) != 1 ){
#else /* SH_4 */
		if( IPSSfread( &( ppnlColor[i] ), sizeof( PANEL_MULTIFUNC_COLOR ), 1, fp ) != 1 ){
#endif /* SH_4 */
			MBL_MEM_FREE( ppnlColor );
			return 1;
		}

#ifdef CPU_BIGEND
		/* エンディアン変換 */
		chg_PANEL_MULTIFUNC_COLOR( &ppnlColor[i] );
#endif /* CPU_BIGEND */	
	}
	
	*pppnlColor = ppnlColor;

	return 0;
}

/**
 * MBLLoadFileの説明 \n
 * ファイル情報読出処理 \n
 *
 * @param void*							pHandle \n
 *											I : ハンドル \n
 * @param WORD							wNum \n
 *											I : 数 \n
 * @param PPANEL_MULTIFUNC_FILE*		pppnlFile \n
 *											O : ファイル情報格納先 \n
 * @param FILE*							fp \n
 *											I : ファイルポインタ \n
 *
 * @see	MBLLoad \n
 */
long MBLLoadFile( void* pHandle, WORD wNum, PPANEL_MULTIFUNC_FILE* pppnlFile, FILE* fp )
{
	PPANEL_MULTIFUNC_FILE	ppnlFile	= NULL;
	WCHAR*					pszFileName = NULL;
	int i = 0;
	int j = 0;

	/* 数確認 */
	if( wNum == 0 ){
		return 0;
	}

	/* ファイル情報領域確保 */
	ppnlFile = ( PPANEL_MULTIFUNC_FILE )calloc( wNum, sizeof( PANEL_MULTIFUNC_FILE ) );
	if( ppnlFile == NULL ){
		return 1;
	}

	/* 形状指定ファイル情報読出 */
	for( i = 0; i < wNum; i++ ){
#ifdef SH_4
		char tmpData[SZ_PANEL_FILE] = { 0 };
		if( IPSSfread( &ppnlFile[i].wIndex, sizeof( WORD ), 1, fp ) != 1 ){
		 	MBL_MEM_FREE( ppnlFile );
			return 1;
		}
		if( IPSSfread( tmpData, SZ_PANEL_FILE, 1, fp ) != 1 ){
		 	MBL_MEM_FREE( ppnlFile );
			return 1;
		}
		cpy_PANEL_FILE( &ppnlFile[i].pnlFile, tmpData );
#else /* SH_4 */
		if( IPSSfread( &ppnlFile[i], sizeof( PANEL_MULTIFUNC_FILE ), 1, fp ) != 1 ){
		 	MBL_MEM_FREE( ppnlFile );
			return 1;
		}
#endif

#ifdef CPU_BIGEND		
		IPSSChgEndian16( ( short* )&ppnlFile[i].wIndex );
		IPSSChgEndian16( ( short* )&ppnlFile[i].pnlFile.nStrlen );
#endif
		if( ppnlFile[i].pnlFile.nStrlen != 0 ){
			pszFileName = ( WCHAR* )calloc( ppnlFile[i].pnlFile.nStrlen + 1, sizeof( WCHAR ) );
			if( IPSSfread( pszFileName, sizeof( WCHAR ) * ( ppnlFile[i].pnlFile.nStrlen + 1 ), 1, fp ) != 1 ){
				MBL_MEM_FREE( ppnlFile );
				MBL_MEM_FREE( pszFileName );
				return 1;
			}
#ifdef CPU_BIGEND
			for( j = 0; j < ppnlFile[i].pnlFile.nStrlen; j++ ){
				IPSSChgEndian16( ( short* )&( pszFileName[j] ) );
			}
#endif /* CPU_BIGEND */

			MBLW2T( pszFileName, &ppnlFile[i].pnlFile.pszFileName );
			MBL_MEM_FREE( pszFileName );
		}else{
			ppnlFile[i].pnlFile.pszFileName = NULL;
		}
	}

	*pppnlFile = ppnlFile;

	return 0;
}

/**
 * MBLLoadShapeの説明 \n
 * 多角形／扇形情報読出 \n
 *
 * @param void*							pHandle \n
 *											I : ハンドル \n
 * @param PPANEL_MULTIFUNC_PARTS_RUN	pData \n
 *											I/O : 部品データ \n
 * @param FILE*							fp \n
 *											I : ファイルポインタ \n
 *
 * @return	0 : ファイル読み出し成功 \n
 * @return	1 : ファイル読み出し失敗 \n
 *
 * @see	MBLLoad \n
 */
long MBLLoadShape( void* pHandle, WORD wNum, PPANEL_MULTIFUNC_SHAPE* pppnlShape, FILE* fp )
{
	PPANEL_MULTIFUNC_SHAPE ppnlShape = NULL;
	short pts = 0;
	int i = 0;
	int j = 0;

	/* 数確認 */
	if( wNum == 0 ){
		return 0;
	}

	/* 多角形／扇形情報領域確保 */
	ppnlShape = ( PPANEL_MULTIFUNC_SHAPE )calloc( wNum, sizeof( PANEL_MULTIFUNC_SHAPE ) );
	if( ppnlShape == NULL ){
		return 1;
	}

	for( i = 0; i < wNum; i++ ){	
		/* 多角形／扇形情報読出 */
#if SH_4
		char tmpData[SZ_PANEL_SHAPE] = { 0 };
		if( IPSSfread( &ppnlShape[i].wIndex, sizeof( WORD ), 1, fp ) != 1 ){
			MBL_MEM_FREE( ppnlShape );
			return 1;
		}		
		if( IPSSfread( tmpData, SZ_PANEL_SHAPE, 1, fp ) != 1 ){
			MBL_MEM_FREE( ppnlShape );
			return 1;
		}
		memcpy( &ppnlShape[i].pnlShape.para.wType, &tmpData[20], 2 );
#ifdef CPU_BIGEND
		IPSSChgEndian16( ( short* )&ppnlShape[i].pnlShape.para.wType );
#endif
		cpy_PANEL_SHAPE( ( void* )&ppnlShape[i].pnlShape, ( void* )tmpData );		

#else /* SH_4 */
		if( IPSSfread( &ppnlShape[i], sizeof( PANEL_MULTIFUNC_SHAPE ), 1, fp )  != 1 ){
			return 1;
		}
#ifdef CPU_BIGEND
		IPSSChgEndian16( ( short* )&ppnlShape[i].pnlShape.para.wType );
#endif
#endif /* SH_4 */

#ifdef CPU_BIGEND
		IPSSChgEndian16( ( short* )&ppnlShape[i].wIndex );		
		IPSSChgEndianShape( &ppnlShape[i].pnlShape );
#endif /* CPU_BIGEND */
		if( ppnlShape[i].pnlShape.para.wType == ACT_POLY ){
			pts = ppnlShape[i].pnlShape.shape_data.data.is_poly.num_pts;
			if( pts > 0 ){
				void *p;
				p = malloc( pts * sizeof( point ) );
				if( p == NULL){
					MBL_MEM_FREE( ppnlShape );
					return 1;
				}
				ppnlShape[i].pnlShape.shape_data.data.is_poly.pts = ( point* )p;
				if( IPSSfread( p, pts * sizeof( point ), 1, fp ) != 1 ){
					MBL_MEM_FREE( ppnlShape );
					MBL_MEM_FREE( p );
					return 1;
				}
#ifdef CPU_BIGEND
				for( short j = 0; j < pts ; j++ ){
					IPSSChgEndian16( &ppnlShape[i].pnlShape.shape_data.data.is_poly.pts[j].X );
					IPSSChgEndian16( &ppnlShape[i].pnlShape.shape_data.data.is_poly.pts[j].Y );
				}
#endif
			}
		}else if( ppnlShape[i].pnlShape.para.wType == ACT_PIE ){
			;
		}else{
			;
		}
	}

	*pppnlShape = ppnlShape;

	return 0;
}

long MBLLoadWordData( void* pHandle, WORD wNum, PPANEL_MULTIFUNC_WORDDATA* pppnlWordData, FILE* fp )
{
	PPANEL_MULTIFUNC_WORDDATA ppnlWordData = NULL;
	long lRet = 0;
	int i;

	/* 数確認 */
	if( wNum == 0 ){
		return 0;
	}

	ppnlWordData = ( PPANEL_MULTIFUNC_WORDDATA )calloc( wNum, sizeof( PANEL_MULTIFUNC_WORDDATA ) );
	if( ppnlWordData == NULL ){
		return 1;
	}

	for( i = 0; i < wNum; i++ ){
#ifdef SH_4
		if( get_PANEL_MULTIFUNC_WORDDATA( &ppnlWordData[i], fp ) != 1 ){
#else
		if( IPSSfread( &ppnlWordData[i], sizeof( PANEL_MULTIFUNC_WORDDATA ), 1, fp ) != 1 ){
#endif
			MBL_MEM_FREE( ppnlWordData );
			return 1;
		}

#ifdef CPU_BIGEND
		chg_PANEL_MULTIFUNC_WORDDATA( &ppnlWordData[i] );		
#endif /* CPU_BIGEND */
	}

	*pppnlWordData = ppnlWordData;

	return 0;
}

/**
 * MBLLoadCaptionの説明 \n
 * 銘板情報読出 \n
 *
 * @param void*							pHandle \n
 *											I : ハンドル \n
 * @param PPANEL_MULTIFUNC_PARTS_RUN	pData \n
 *											I/O : 部品データ \n
 * @param FILE*							fp \n
 *											I : ファイルポインタ \n
 *
 * @return	0 : ファイル読み出し成功 \n
 * @return	1 : ファイル読み出し失敗 \n
 *
 * @see	MBLLoad \n
 */
long MBLLoadCaption( void* pHandle, WORD wLangNum, WORD wStateNum, PPANEL_CAPTION1* pppnlCaption, FILE* fp )
{
	PPANEL_CAPTION1 ppnlCaption = NULL;
	WCHAR*			pwBuffer	= NULL;	
	short nIndex = 0;
	int i = 0;
	int j = 0;
	int k = 0;

	/* 数確認*/
	if( wLangNum * wStateNum == 0 ){
		return 0;
	}

	ppnlCaption = ( PPANEL_CAPTION1 )calloc( wLangNum * wStateNum, sizeof( PANEL_CAPTION1 ) );
	if( ppnlCaption == NULL ){
		return 1;
	}

	for( i = 0; i < wStateNum; i++ ){
		for( j = 0; j < wLangNum; j++ ){
			nIndex = i * wLangNum + j;
#ifdef SH_4
			if( get_PANEL_CAPTION1( &ppnlCaption[nIndex], fp ) != 1 ){
#else /* SH_4 */
			if( IPSSfread( &ppnlCaption[nIndex], sizeof( PANEL_CAPTION1 ), 1, fp ) != 1 ){
#endif /* SH_4 */
				MBL_MEM_FREE( ppnlCaption );
				return 1;
			}

#ifdef CPU_BIGEND
			IPSSChgEndianCap1( &ppnlCaption[nIndex] );
#endif /* CPU_BIGEND */
			if( ppnlCaption[nIndex].nStrlen > 0 ){
				pwBuffer = ( WCHAR* )calloc( ppnlCaption[nIndex].nStrlen + 1, sizeof( WCHAR ) );
				if( pwBuffer == NULL ){
					MBL_MEM_FREE( ppnlCaption );
					return 1;
				}
				if( IPSSfread( pwBuffer, ( ppnlCaption[nIndex].nStrlen + 1 ) * sizeof( WCHAR ), 1, fp ) != 1 ){
					MBL_MEM_FREE( ppnlCaption );
					MBL_MEM_FREE( pwBuffer );
					return 1;
				}
#ifdef CPU_BIGEND
				for( k = 0; k < ppnlCaption[nIndex].nStrlen; k++ ){
					IPSSChgEndian16( ( short* )&pwBuffer[k] );
				}
#endif /* CPU_BIGEND */

				MBLW2T( pwBuffer, &ppnlCaption[nIndex].pszCaption );
				MBL_MEM_FREE( pwBuffer );
			}else{
				ppnlCaption[nIndex].pszCaption = NULL;
			}
		}
	}

	*pppnlCaption = ppnlCaption;

	return 0;
}

/**
 * MBLLoadBitmapFontの説明 \n
 * Windowsフォント用ビットマップ情報の情報しを行なうために呼ばれる関数 \n
 *
 * @param void*					pHandle	I:部品ハンドル \n
 * @param file*					fp		I:ファイルポインタ \n
 *
 * @return	0 : ファイル読み出し成功 \n
 * @return	1 : ファイル読み出し失敗 \n
 *
 * @see	MBLLoad \n
 */
long MBLLoadBitmapFont( void* pHandle, WORD wLangNum, WORD wStateNum, PPANEL_CAPTION1 ppnlCaption, short nBmpData, void*** ppTTBitmap, FILE* fp )
{
	void** pTTBitmap = NULL;
	long lSize = 0;
	int nIndex = 0;
	int i = 0;
	int j = 0;
	
	if( nBmpData == 0 ){
		return 0;
	}

	if( IPSSfread( &lSize, sizeof( long ), 1, fp ) != 1 ){
		return 1;
	}
#ifdef CPU_BIGEND
	IPSSChgEndian32( ( long* )&lSize );
#endif /* CPU_BIGEND */

	pTTBitmap = ( void** )calloc( wStateNum * wLangNum, sizeof( void* ) );
	if( pTTBitmap == NULL ){
		return 1;
	}

	for( i = 0; i < wStateNum; i++ ){
		for( j = 0; j < wLangNum; j++ ){
			nIndex = i * wLangNum + j;
			if( !( ( ppnlCaption[nIndex].font.nFontPoint ) & 0x8000 ) && ppnlCaption[nIndex].nStrlen ){
				if( IPSSReadStrBmp( &pTTBitmap[nIndex], lSize, fp, 1 ) <= 0 ){
					MBL_MEM_FREE( pTTBitmap );
					return 1;
				}	
			}
		}
	}
	
	*ppTTBitmap = pTTBitmap;

	return 0;
}


/**
 * MBLLoadCaptionDirectの説明 \n
 * 銘板情報(直接指定)読出 \n
 *
 * @param void*							pHandle \n
 *											I : ハンドル \n
 * @param PPANEL_MULTIFUNC_PARTS_RUN	pData \n
 *											I/O : 部品データ \n
 * @param FILE*							fp \n
 *											I : ファイルポインタ \n
 *
 * @return	0 : ファイル読み出し成功 \n
 * @return	1 : ファイル読み出し失敗 \n
 *
 * @see	MBLLoad \n
 */
long MBLLoadCaptionDirect( void* pHandle, WORD wLangNum, WORD wStateNum, PPANEL_CAPTION1* pppnlCaption, short nBmpData, void*** ppTTBitmap, FILE* fp )
{
	long lRet = 0;
	
	/* 銘板情報読出 */
	lRet = MBLLoadCaption( pHandle, wLangNum, wStateNum, pppnlCaption, fp );
	if( lRet ){
		return 1;
	}

	/* フォントビットマップデータ読出 */
	lRet = MBLLoadBitmapFont( pHandle, wLangNum, wStateNum, *pppnlCaption, nBmpData, ppTTBitmap, fp );
	if( lRet ){
		return 1;
	}

	return 0;
}

/**
 * MBLLoadCaptionTxtTabletの説明 \n
 * 銘板情報(文字列テーブル)読出 \n
 *
 * @param void*							pHandle \n
 *											I : ハンドル \n
 * @param PPANEL_MULTIFUNC_PARTS_RUN	pData \n
 *											I/O : 部品データ \n
 * @param FILE*							fp \n
 *											I : ファイルポインタ \n
 *
 * @return	0 : ファイル読み出し成功 \n
 * @return	1 : ファイル読み出し失敗 \n
 *
 * @see	MBLLoad \n
 */
long MBLLoadCaptionTxtTable( void* pHandle, WORD wLangNum, WORD wStateNum, WORD wTxtIndexNum, PPANEL_CAPTION1* pppnlCaption, PPANEL_MULTIFUNC_WORDDATA* pppnlTxtIndex, FILE* fp )
{
	PPANEL_MULTIFUNC_WORDDATA ppnlTxtIndex = NULL;
	long lRet = 0;
	int i = 0;
	int j = 0;

	/* 銘板情報読出 */
//	lRet = MBLLoadCaption( pHandle, wLangNum, wStateNum, pppnlCaption, fp );
//	if( lRet ){
//		return 1;
// 	}

	return MBLLoadWordData( pHandle, wTxtIndexNum, pppnlTxtIndex, fp );
}

long MBLLoadCaptionTxtFile( void* pHandle, WORD wLangNum, WORD wStateNum, PPANEL_CAPTION1* pppnlCaption, PPANEL_MULTIFUNC_FILE* pppnlFile, FILE* fp )
{
	long lRet = 0;
	int i = 0;
	int j = 0;

	/* 銘板情報読出 */
//	lRet = MBLLoadCaption( pHandle, wLangNum, wStateNum, pppnlCaption, fp );
//	if( lRet ){
//		return 1;
// 	}

	/* ファイル情報読出 */
	lRet = MBLLoadFile( pHandle, wLangNum * wStateNum, pppnlFile, fp );
	if( lRet ){		
		return 1;
	}
	
	return 0;
}


/**
 * MBLLoadMultiFunctionの説明 \n
 * マルチファンクション読出処理 \n
 *
 * @param void*					pHandle	I:部品ハンドル \n
 * @param WORD					wType	I:マルチ実行機能タイプ\n
 * @param PPANEL_MULTI_FUNC_RUN pFuncInfo I:マルチ実行機能ポインタ\n
 * @param file*					fp		I:ファイルポインタ \n
 *
 * @return	0 : ファイル読み出し成功 \n
 * @return	1 : ファイル読み出し失敗 \n
 *
 * @see	MBLLoad \n
 */
long MBLLoadMultiFunction( void* pHandle, WORD wNum, WORD** ppwFuncID, void*** ppppnlFunc, FILE* fp )
{
	WORD*	pwFuncID	= NULL;
	void**	pppnlFunc	= NULL;
	int		i			= 0;
	
	if( wNum == 0 ){
		return 0;
	}

	pwFuncID = ( WORD* )calloc( wNum, sizeof( WORD ) );
	if( pwFuncID == NULL ){
		return 1;
	}
	pppnlFunc = ( void** )calloc( wNum, sizeof( void* ) );
	if( pppnlFunc == NULL ){
		MBL_MEM_FREE( pwFuncID );
		return 1;
	}

	for( i = 0; i < wNum; i++ ){
		if( IPSSfread( &pwFuncID[i], sizeof( WORD ), 1, fp ) != 1 ){
			MBL_MEM_FREE( pwFuncID );
			MBL_MEM_FREE( pppnlFunc );
			return 1;
		}
		
#ifdef CPU_BIGEND
		IPSSChgEndian16( ( short* )&pwFuncID[i] );
#endif /* CPU_BIGEND */		
	}

	for( i = 0; i < wNum; i++ ){
		if( mblproc[pwFuncID[i]].procAlloc ){
			pppnlFunc[i] = mblproc[pwFuncID[i]].procAlloc( pHandle );
			if( pppnlFunc[i] == NULL ){
				MBL_MEM_FREE( pwFuncID );
				MBL_MEM_FREE( pppnlFunc );
				return 1;
			}

			if( mblproc[pwFuncID[i]].procLoad( pHandle, pppnlFunc[i], fp ) ){
				mblproc[pwFuncID[i]].procFree( pHandle, pppnlFunc[i] );
				MBL_MEM_FREE( pwFuncID );
				MBL_MEM_FREE( pppnlFunc );
				return 1;
			}
		}
	}

	*ppwFuncID	= pwFuncID;
	*ppppnlFunc = pppnlFunc;

	return 0;
}

