#include <genifa.h>
#include <gprivate.h>

extern GRect grScreenRect;

/*
*
*   <histroy>:  1.00          関数作成	
*
*	<summary>:	描画先VRAM指定
*
*	<parameter>:	(i/o) HGDRAW hDraw		:描画ハンドル
*					(i) short nType			:指定する描画先
*					(i) HGVRAM hVVram		:仮想VRAMを指定する場合のVRAMハンドル
*
*	<return>:	FALSE :失敗
*				TRUE :成功
*
*	<description>:	描画先のVRAMをhVVramに指定する。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値:FALSE
*					hVVramがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*/
short	GDSetVram( HGDRAW hDraw, short nType, HGVRAM hVVram )
{
	short nRet = TRUE;
	GDraw *pgdDraw;
	HGVRAM hSystemVram;
	HGVRAM hDrawVram;											/*  GRT-102 */

	if (hDraw == NULL) {
#ifdef CHECK_DRAW_HANDLE
		GABORTERROR (1, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
#endif
		return(FALSE);
	}
/* #ifdef CHECK_PARAMETER */
/* 	if (hVVram == NULL) { */
/* 		GABORTERROR (1, GERROR_BAD_PARAMETER); */
/* 		GDSetError (hDraw, GERROR_BAD_PARAMETER); */
/* 		return(FALSE); */
/* 	} */
/* #endif */

	pgdDraw = (GDraw*)hDraw;
	hDrawVram = pgdDraw->hSystemVram;							/*  GRT-102 */

	switch( nType ){
		/* メモリスクリーン */
		case MEMORY_SCREEN:
			if( hVVram == NULL ){
#ifdef CHECK_PARAMETER
				GABORTERROR (1, GERROR_BAD_PARAMETER );
				GDSetError (hDraw, GERROR_BAD_PARAMETER );
#endif
				return FALSE;
			}
			if( hVVram->nType != MEMORY_SCREEN ){
#ifdef CHECK_PARAMETER
				GABORTERROR (1, GERROR_BAD_PARAMETER );
				GDSetError (hDraw, GERROR_BAD_PARAMETER );
#endif
				return FALSE;
			}
			if( hVVram->nBitsPerPixel != 8 &&
				hVVram->nBitsPerPixel != 16 &&
				hVVram->nBitsPerPixel != 24 ){
#ifdef CHECK_PARAMETER
				GABORTERROR (1, GERROR_BAD_PARAMETER );
				GDSetError (hDraw, GERROR_BAD_PARAMETER );
#endif
				return FALSE;
			}
			pgdDraw->hSystemVram = hVVram;											/*  GRT-102 */
			pgdDraw->hDrawVram = hVVram;
			if( hVVram->ucColorMode == GCOLOR_DIRECT_COLOR_MODE ){
				pgdDraw->cRedShift = GDGetShift( hVVram->gcRedMask );
				pgdDraw->cGreenShift = GDGetShift( hVVram->gcGreenMask );
				pgdDraw->cBlueShift = GDGetShift( hVVram->gcBlueMask );
			}
			break;
		default:
			hSystemVram = GPIGetVramHandle( hDraw, nType );
			if( hSystemVram == NULL ){
				nRet = FALSE;
				break;
			}
			if( pgdDraw->hSystemVram && pgdDraw->hSystemVram->nType != MEMORY_SCREEN ){
				GPIReleaseVramHandle( hDraw, pgdDraw->hSystemVram );
			}
			pgdDraw->hSystemVram = hSystemVram;										/*  GRT-102 */
			pgdDraw->hDrawVram = hSystemVram;

			pgdDraw->cRedShift = GDGetShift( pgdDraw->gcRedMask );
			pgdDraw->cGreenShift = GDGetShift( pgdDraw->gcGreenMask );
			pgdDraw->cBlueShift = GDGetShift( pgdDraw->gcBlueMask );
			break;			
	}

	if( hDrawVram ){
		switch( hDrawVram->nType ){
			case MEMORY_SCREEN:
				GDDeleteVram( hDrawVram );
				break;
			default:
				GPIReleaseVramHandle( hDraw, hDrawVram );
				break;
		}
	}

	/*  GRT-101  */
	GRSetRect( &pgdDraw->grLocalRect, 0, 0, (short)( pgdDraw->hDrawVram->nWidth - 1 ), (short)( pgdDraw->hDrawVram->nHeight - 1) );	/*  GRT-101 */
	GRDuplicateRect( &pgdDraw->grLocalRect, &pgdDraw->grVirtualRect );											/*  GRT-101 */
	GRDuplicateRect( &pgdDraw->grLocalRect, &grScreenRect );													/*  GRT-101 */

	GPTSetPoint( &pgdDraw->gptLocalOrigin, 0, 0 );																/*  GRT-101 */
	GPTSetPoint( &pgdDraw->gptPenPosition, 0, 0 );																/*  GRT-101 */
	/*  GRT-101  */

	return nRet;
}


/* char GDGetShift( GColor gcColorMask ) */
/* { */
/* 	unsigned char ucShift; */
/* 	GColor gcCheckBit; */
/* 	 */
/* 	for( ucShift = sizeof(GColor)*8, gcCheckBit = 0x80000000; ucShift > 0; ucShift--, gcCheckBit >>= 1 ) */
/* 	{ */
/* 		if( gcColorMask & gcCheckBit ) */
/* 		{ */
/* 			return ucShift - 8; */
/* 		} */
/* 	} */
/* 	return 0; */
/* } */
