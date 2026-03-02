#include <genifa.h>
#include <gprivate.h>

#ifdef __cplusplus
extern "C" {
#endif

GPIFunctionTable gftFunctionTable={0};

/*
	プラットフォームがビッグエンディアンかリトルエンディアンかを指定する
		TRUE :ビッグエンディアン
		FALSE:リトルエンディアン
 */
#ifdef	WIN32
int		gdfEndianBig = FALSE;
#endif/*WIN32*/

/*
 *<histroy>		:  1.00			関数作成			
 *
 *<summary>		:	GENIFAで使用するGPI関数のアドレスを取得する。
 *
 *<parameter>	:	なし
 *
 *<return>		:	なし
 *
 *<description>	:
 *
 *<exception>	:
 *
 */
void GetGPIFunction( void )
{
	/* プラットフォーム関連	*/
/* 	gftFunctionTable.fpGPIInitPlatform = (short(*)( void* ))GPIGetFunctionAddress( GPI_FUNC_INITPLATFORM ); */
/*	gftFunctionTable.fpGPIQuitPlatform = (short(*)( void ))GPIGetFunctionAddress( GPI_FUNC_QUITPLATFORM ); */																/*  ILC 引数がない場合の宣言修正 */
/* 	gftFunctionTable.fpGPIGetVramHandle = (HGVRAM(*)(HGDRAW hDraw, short nType ))GPIGetFunctionAddress( GPI_FUNC_GETVRAMHANDLE ); */
/* 	gftFunctionTable.fpGPIReleaseVramHandle = (void(*)(HGDRAW, HGVRAM))GPIGetFunctionAddress( GPI_FUNC_RELEASEVRAMHANDLE ); */

	/* 基本描画				*/
/* 	gftFunctionTable.fpGPIPlotPixel = (void(*)(HGDRAW, HGVRAM, short, short, GColor, short))GPIGetFunctionAddress( GPI_FUNC_PLOTPIXEL ); */
/* 	gftFunctionTable.fpGPIPlotPixels = (void(*)(HGDRAW, HGVRAM, short, short, GColor, short, short))GPIGetFunctionAddress( GPI_FUNC_PLOTPIXELS ); */
/* 	gftFunctionTable.fpGPIPlotNextPixel = (void(*)( HGDRAW, HGVRAM ))GPIGetFunctionAddress( GPI_FUNC_PLOTNEXTPIXEL ); */
/* 	gftFunctionTable.fpGPIMoveBlock = (void(*)(HGDRAW, HGVRAM, short, short, short, short, HGVRAM, short, short, short))GPIGetFunctionAddress( GPI_FUNC_MOVEBLOCK ); */
/* 	gftFunctionTable.fpGPIFlushScreen = (void(*)( HGDRAW , short , short , short , short ))GPIGetFunctionAddress( GPI_FUNC_FLUSHSCREEN ); */

	/* インデックスカラー	*/
/* 	gftFunctionTable.fpGPISetPalette = (void(*)( HGDRAW , short , short , GColor * ))GPIGetFunctionAddress( GPI_FUNC_SETPALETTE ); */
/* 	gftFunctionTable.fpGPIGetPalette = (void(*)( HGDRAW , short , short , GColor * ))GPIGetFunctionAddress( GPI_FUNC_GETPALETTE ); */

	/* タイマー				*/
/* 	gftFunctionTable.fpGPIInitTimer = (short(*)( void ))GPIGetFunctionAddress( GPI_FUNC_INITTIMER ); */
/* 	gftFunctionTable.fpGPISetSystemTime = (short(*)( GSystemTime * ))GPIGetFunctionAddress( GPI_FUNC_SETSYSTEMTIME ); */
/* 	gftFunctionTable.fpGPIGetSystemTime = (short(*)( GSystemTime * ))GPIGetFunctionAddress( GPI_FUNC_GETSYSTEMTIME ); */

	/* イベント				*/
/* 	gftFunctionTable.fpGPIInitEvent    = (short(*)(void ))GPIGetFunctionAddress(GPI_FUNC_INITEVENT   ); */
	gftFunctionTable.fpGPIMTInitEvent = (short(*)(short))GPIGetFunctionAddress(GPI_FUNC_MT_INITEVENT);
/* 	gftFunctionTable.fpGPIQuitEvent    = (short(*)(void ))GPIGetFunctionAddress(GPI_FUNC_QUITEVENT   ); */
	gftFunctionTable.fpGPIMTQuitEvent = (short(*)(short))GPIGetFunctionAddress(GPI_FUNC_MT_QUITEVENT);
/* 	gftFunctionTable.fpGPIOnSetEvent    = (short(*)(void ))GPIGetFunctionAddress(GPI_FUNC_ONSETEVENT   ); */
	gftFunctionTable.fpGPIMTOnSetEvent = (short(*)(short))GPIGetFunctionAddress(GPI_FUNC_MT_ONSETEVENT);
/* 	gftFunctionTable.fpGPIOnGetEvent    = (short(*)(void ))GPIGetFunctionAddress(GPI_FUNC_ONGETEVENT   ); */
	gftFunctionTable.fpGPIMTOnGetEvent = (short(*)(short))GPIGetFunctionAddress(GPI_FUNC_MT_ONGETEVENT);
/* 	gftFunctionTable.fpGPIWaitEvent    = (short(*)(       long))GPIGetFunctionAddress(GPI_FUNC_WAITEVENT   ); */
	gftFunctionTable.fpGPIMTWaitEvent = (short(*)(short, long))GPIGetFunctionAddress(GPI_FUNC_MT_WAITEVENT);
/* 	gftFunctionTable.fpGPIGetEventSemaphore    = (short(*)(       long))GPIGetFunctionAddress(GPI_FUNC_GETEVENTSEMAPHORE   ); */
	gftFunctionTable.fpGPIMTGetEventSemaphore = (short(*)(short, long))GPIGetFunctionAddress(GPI_FUNC_MT_GETEVENTSEMAPHORE);
/* 	gftFunctionTable.fpGPIReleaseEventSemaphore    = (short(*)(void ))GPIGetFunctionAddress(GPI_FUNC_RELEASEEVENTSEMAPHORE   ); */
	gftFunctionTable.fpGPIMTReleaseEventSemaphore = (short(*)(short))GPIGetFunctionAddress(GPI_FUNC_MT_RELEASEEVENTSEMAPHORE);
	gftFunctionTable.fpGPIMTGetEventQueue = (void*(*)(short))GPIGetFunctionAddress(GPI_FUNC_MT_GETEVENT_QUEUE);

	/* メモリ管理関連		*/
/* 	gftFunctionTable.fpGPISetMemorySpace    = (short(*)(       unsigned char, GMemorySpaceInformation *))GPIGetFunctionAddress(GPI_FUNC_SETMEMORYSPACE   ); */
	gftFunctionTable.fpGPIMTSetMemorySpace = (short(*)(short, unsigned char, GMemorySpaceInformation *))GPIGetFunctionAddress(GPI_FUNC_MT_SETMEMORYSPACE);
/* 	gftFunctionTable.fpGPIDeleteMemorySpace    = (short(*)(       unsigned char, unsigned char))GPIGetFunctionAddress(GPI_FUNC_DELETEMEMORYSPACE   ); */
	gftFunctionTable.fpGPIMTDeleteMemorySpace = (short(*)(short, unsigned char, unsigned char))GPIGetFunctionAddress(GPI_FUNC_MT_DELETEMEMORYSPACE);
/* 	gftFunctionTable.fpGPIMemoryAlloc    = (void*(*)(                      unsigned char, unsigned char, unsigned long))GPIGetFunctionAddress(GPI_FUNC_MEMORYALLOC   ); */
	gftFunctionTable.fpGPIMTMemoryAlloc = (void*(*)(short nLogicalTaskID, unsigned char, unsigned char, unsigned long))GPIGetFunctionAddress(GPI_FUNC_MT_MEMORYALLOC);
/* 	gftFunctionTable.fpGPIMemoryFree    = (short(*)(                      unsigned char, unsigned char, void*))GPIGetFunctionAddress(GPI_FUNC_MEMORYFREE   ); */
	gftFunctionTable.fpGPIMTMemoryFree = (short(*)(short nLogicalTaskID, unsigned char, unsigned char, void*))GPIGetFunctionAddress(GPI_FUNC_MT_MEMORYFREE);

	/* フォント関連			*/
	gftFunctionTable.fpGPIInitFont = (short(*)( void ))GPIGetFunctionAddress( GPI_FUNC_INITFONT );
	gftFunctionTable.fpGPILoadFont = (HGFONT(*)(GTCHAR *))GPIGetFunctionAddress( GPI_FUNC_LOADFONT );
	gftFunctionTable.fpGPISetSize = (short(*)( HGFONT , short , short  ))GPIGetFunctionAddress( GPI_FUNC_SETSIZE );
	gftFunctionTable.fpGPIGetSize = (short(*)( HGFONT , short *, short *))GPIGetFunctionAddress( GPI_FUNC_GETSIZE );
	gftFunctionTable.fpGPISetFontAttribute = (short(*)( HGFONT , GFontAttribute *))GPIGetFunctionAddress( GPI_FUNC_SETFONTATTRIBUTE );
	gftFunctionTable.fpGPIGetFontAttribute = (short(*)( HGFONT , GFontAttribute * ))GPIGetFunctionAddress( GPI_FUNC_GETFONTATTRIBUTE );
	gftFunctionTable.fpGPISetFontUserAttribute = (short(*)( HGFONT , short * ))GPIGetFunctionAddress( GPI_FUNC_SETFONTUSERATTRIBUTE );
	gftFunctionTable.fpGPIGetFontUserAttribute = (short(*)( HGFONT , short *))GPIGetFunctionAddress( GPI_FUNC_GETFONTUSERATTRIBUTE );
	gftFunctionTable.fpGPIGetFontPattern = (short(*)(HGFONT, GFontPattern *))GPIGetFunctionAddress( GPI_FUNC_GETFONTPATTERN );
	gftFunctionTable.fpGPIGetFontSizeInfo = (short(*)(HGFONT, GFontPattern *))GPIGetFunctionAddress( GPI_FUNC_GETFONTSIZEINFO );
	gftFunctionTable.fpGPIReleaseFont = (void(*)( HGFONT ))GPIGetFunctionAddress( GPI_FUNC_RELEASEFONT );
	gftFunctionTable.fpGPIQuitFont = (void(*)( void ))GPIGetFunctionAddress( GPI_FUNC_QUITFONT );
	gftFunctionTable.fpGPISetWorkArea = (void(*)( char *, long ))GPIGetFunctionAddress( GPI_FUNC_SETWORKAREA );
	gftFunctionTable.fpGPIGetFontCount = (short(*)( void ))GPIGetFunctionAddress( GPI_FUNC_GETFONTCOUNT );
	gftFunctionTable.fpGPIGetFontInformation = (short(*)( short, GFont **))GPIGetFunctionAddress( GPI_FUNC_GETFONTINFORMATION );
	gftFunctionTable.fpGPIGetStringLength = (unsigned long(*)( HGDRAW, GTCHAR *))GPIGetFunctionAddress( GPI_FUNC_GETSTRINGLENGTH );
	gftFunctionTable.fpGPIGetPrevChar = (GTCHAR*(*)( HGDRAW, GTCHAR*, GTCHAR* ))GPIGetFunctionAddress( GPI_FUNC_GETPREVCHAR );
	gftFunctionTable.fpGPIGetNextChar = (GTCHAR*(*)( HGDRAW, GTCHAR*, GTCHAR* ))GPIGetFunctionAddress( GPI_FUNC_GETNEXTCHAR );
	gftFunctionTable.fpGPIPlotPixelAlpha = (void(*)( HGDRAW, HGVRAM, short, short, GColor, short, unsigned char))GPIGetFunctionAddress( GPI_FUNC_PLOTPIXELALPHA );

	/* カスタマイズ描画関連	*/
 	gftFunctionTable.fpGPIFillRect = (short(*)(HGDRAW, HGVRAM, short, short, short, short, GColor, short))GPIGetFunctionAddress( GPI_FUNC_FILLRECT );
 	gftFunctionTable.fpGPIPlotLine = (short(*)(HGDRAW, HGVRAM, short, short, short, short, GColor, short))GPIGetFunctionAddress( GPI_FUNC_PLOTLINE );
 	gftFunctionTable.fpGPIFillPolygon = (short(*)(HGDRAW, HGVRAM, GPoly *, GColor, short, GRect))GPIGetFunctionAddress( GPI_FUNC_FILLPOLYGON );
/* 	gftFunctionTable.fpGPIDrawChar = (void(*)(HGDRAW, GFontPattern*, short, short, short, short, short, short))GPIGetFunctionAddress( GPI_FUNC_DRAWCHAR ); */
 	gftFunctionTable.fpGPIDrawString = (void(*)( HGDRAW, GTCHAR *, short, short, GRect *))GPIGetFunctionAddress( GPI_FUNC_DRAWSTRING );
/* 	gftFunctionTable.fpGPIDrawPixelmap = (short(*)( HGDRAW, GRFHeader *,unsigned char *, short, short, short, short, short, short))GPIGetFunctionAddress( GPI_FUNC_DRAWPIXELMAP ); */

	gftFunctionTable.fpGPILoadImage = (short(*)(GRFHeader *pGHeaderSrc, GRFHeader **pGHeaderDst, unsigned short usResourceID))GPIGetFunctionAddress( GPI_FUNC_LOADIMAGE );
	gftFunctionTable.fpGPIReleaseImage = (short(*)(GRFHeader *pGHeader, unsigned short usResourceID))GPIGetFunctionAddress( GPI_FUNC_RELEASEIMAGE );

	/* レイヤ関連			*/
/* 	gftFunctionTable.fpGPISetLayerParam = (short(*)( HGDRAW, HGVRAM,GLayer*))GPIGetFunctionAddress( GPI_FUNC_SETLAYERPARAM ); */
/* 	gftFunctionTable.fpGPIGetLayerParam = (short(*)( HGDRAW, HGVRAM,GLayer*))GPIGetFunctionAddress( GPI_FUNC_GETLAYERPARAM ); */

	/* アニメーション関連	*/
	gftFunctionTable.fpGPIBitBltTransform = (void(*)(HGDRAW, GBitBltSrc, HGDRAW, GBitBltDest))GPIGetFunctionAddress( GPI_FUNC_BITBLTTRANSFORM );
	gftFunctionTable.fpGPIGetTransformRect = (void(*)(GBitBltSrc, GBitBltDest, GRect *))GPIGetFunctionAddress( GPI_FUNC_GETTRANSFORMRECT );

 	/* 複数出力関連			*/
/* 	gftFunctionTable.fpGPISelectFrameBuffer = (short(*)(HGDRAW hDraw, HGVRAM hVram, short nBufferNo))GPIGetFunctionAddress( GPI_FUNC_SELECTFRAMEBUFFER ); */
/* 	gftFunctionTable.fpGPIGetCurrentFrameBuffer = (short(*)(HGDRAW hDraw, HGVRAM hVram))GPIGetFunctionAddress( GPI_FUNC_GETCURRENTFRAMEBUFFER ); */
/* 	gftFunctionTable.fpGPISetOutputSelect = (short(*)(HGDRAW hDraw, HGVRAM hVram, short nBaseOutput, unsigned short usUniqueOutput))GPIGetFunctionAddress( GPI_FUNC_SETOUTPUTSELECT ); */

	/* タスク管理			*/
	gftFunctionTable.fpGPIInitControlTask = (short(*)(void))GPIGetFunctionAddress(GPI_FUNC_INITCONTROLTASK);
	gftFunctionTable.fpGPIQuitControlTask = (short(*)(void))GPIGetFunctionAddress(GPI_FUNC_QUITCONTROLTASK);
	gftFunctionTable.fpGPICreateTask = (short(*)(short, void *, void *))GPIGetFunctionAddress(GPI_FUNC_CREATETASK);
	gftFunctionTable.fpGPIDeleteTask = (short(*)(short))GPIGetFunctionAddress(GPI_FUNC_DELETETASK);
	gftFunctionTable.fpGPITaskPreempt = (short(*)(void))GPIGetFunctionAddress(GPI_FUNC_TASKPREEMPT);
	gftFunctionTable.fpGPIGetAllTaskID = (int(*)(short **))GPIGetFunctionAddress(GPI_FUNC_GETALLTASKID);
	gftFunctionTable.fpGPIGetCurrentTaskID = (short(*)(void))GPIGetFunctionAddress(GPI_FUNC_GETCURRENTTASKID);

	/* 拡張テキストボックス関連	*/
	gftFunctionTable.fpGPIShowCaret = (short(*)(HGDRAW, short , GColor, short , short , short , short))GPIGetFunctionAddress(GPI_FUNC_SHOWCARET);
	gftFunctionTable.fpGPIConvRomaToKana = (short(*)(GTCHAR *, GTCHAR **))GPIGetFunctionAddress(GPI_FUNC_CONVROMATOKANA);

	/* GUIデータベース対応 >> */
	/* GUIデータベース関連 */
	gftFunctionTable.fpGPIInitDBSemaphore = (short(*)( void ))GPIGetFunctionAddress( GPI_FUNC_INITDBSEMAPHORE );
	gftFunctionTable.fpGPIQuitDBSemaphore = (short(*)( void ))GPIGetFunctionAddress( GPI_FUNC_QUITDBSEMAPHORE );
	gftFunctionTable.fpGPIGetDBSemaphore = (short(*)( long ))GPIGetFunctionAddress( GPI_FUNC_GETDBSEMAPHORE );
	gftFunctionTable.fpGPIReleaseDBSemaphore = (short(*)( void ))GPIGetFunctionAddress( GPI_FUNC_RELEASEDBSEMAPHORE );
	/* GUIデータベース対応 << */
	return;
}

/*
*
*   <histroy>:  0.00         インタフェース作成　
*				1.00			関数作成			
*
*	<summary>:	GENIFA環境を初期化処理を行う
*
*	<parameter>:	(i) void* pParameter		: プラットフォーム付加情報
*
*	<return>:	FALSE:	初期化失敗
*				TRUE:	初期化成功
*
*	<description>:	GENIFAを使用するプラットフォームの初期化を行う。
*
*	<exception>:	pParameterがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*					GPIInitPlatform関数の戻り値がFALSEの場合:
*						GPIInitPlatform異常(エラーコードGERROR_BAD_INITPLATFORM)
*						戻り値:FALSE
*/
short	GDInitPlatform( void* pParameter )
{
	short nRet = TRUE;

/* #ifdef CHECK_PARAMETER */
/* 	if (pParameter == NULL) { */
/* 		int nCondition = 1; */
/* 		GABORTERROR (nCondition, GERROR_BAD_PARAMETER); */
/* 		GDSetGlobalError (GERROR_BAD_PARAMETER); */
/* 		return(FALSE); */
/* 	} */
/* #endif */

	/*   2006.03.16 初期化に失敗した場合FALSEで返す >> */
	/*  プラットフォーム初期化 */
	if(GPIInitPlatform( pParameter ) == FALSE)
	{
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_INITPLATFORM);
		GDSetGlobalError (GERROR_BAD_INITPLATFORM);
		return FALSE;
	}

	GetGPIFunction();

	if( gftFunctionTable.fpGPIInitFont != NULL ){
		nRet = gftFunctionTable.fpGPIInitFont();
		if(nRet == FALSE)
		{
			int nCondition = 1;
			GABORTERROR (nCondition, GERROR_BAD_INITFONT);
			GDSetGlobalError (GERROR_BAD_INITFONT);
		}
	}
	/*   2006.03.16 初期化に失敗した場合FALSEで返す << */

#if	GRC_USE_IMAGE_CACHE		/* イメージキャッシュを使用する */
	GRCInitCacheTable();
#endif

	return nRet;
}

#ifdef __cplusplus
};
#endif
