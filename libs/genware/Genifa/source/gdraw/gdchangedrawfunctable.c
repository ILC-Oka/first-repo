#include <genifa.h>
#include <gprivate.h>
#include <drawfunc.h>

/* @@@@@ Debug @@@@@ */
#if	0
/* @@@@@ Debug @@@@@ */
extern GPIFunctionTable gftFunctionTable;

static GDrawFuncTable gdftDraw[25][4]=
{
	/* for GPI */
	{
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for REPLACE 	*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for AND 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for OR 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL}	/* for XOR		*/
	},
	/* for 1bpp */
	{
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for REPLACE 	*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for AND 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for OR 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL}	/* for XOR		*/
	},
	
	/* for 2bpp */
	{
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for REPLACE 	*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for AND 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for OR 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL}	/* for XOR		*/
	},
	
	/* for 3bpp */
	{
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for REPLACE 	*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for AND 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for OR 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL}	/* for XOR		*/
	},
	
	/* for 4bpp */
	{
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for REPLACE 	*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for AND 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for OR 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL}	/* for XOR		*/
	},
	
	/* for 5bpp */
	{
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for REPLACE 	*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for AND 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for OR 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL}	/* for XOR		*/
	},
	
	/* for 6bpp */
	{
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for REPLACE 	*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for AND 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for OR 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL}	/* for XOR		*/
	},

	/* for 7bpp */
	{
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for REPLACE 	*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for AND 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for OR 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL}	/* for XOR		*/
	},

	/* for 8bpp */
	{
		{	
			GDPlotPixelVVram(8,REPLACE),
			GDPlotPixelsVVram(8,REPLACE),
			GDPlotNextPixelVVram(8,REPLACE),
			NULL,
			NULL,
			NULL,
			GDDrawPixelmapVVram(8,REPLACE)
		},	/* for REPLACE 	*/
		{
			GDPlotPixelVVram(8,AND),
			GDPlotPixelsVVram(8,AND),
			GDPlotNextPixelVVram(8,AND),
			NULL,
			NULL,
			NULL,
			GDDrawPixelmapVVram(8,AND)
		},	/* for AND 		*/
		{
			GDPlotPixelVVram(8,OR),
			GDPlotPixelsVVram(8,OR),
			GDPlotNextPixelVVram(8,OR),
			NULL,
			NULL,
			NULL,
			GDDrawPixelmapVVram(8,OR)
		},	/* for OR 		*/
		{
			GDPlotPixelVVram(8,XOR),
			GDPlotPixelsVVram(8,XOR),
			GDPlotNextPixelVVram(8,XOR),
			NULL,
			NULL,
			NULL,
			GDDrawPixelmapVVram(8,XOR)
		},	/* for XOR		*/
	},

	/* for 9bpp */
	{
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for REPLACE 	*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for AND 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for OR 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL}	/* for XOR		*/
	},

	/* for 10bpp */
	{
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for REPLACE 	*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for AND 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for OR 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL}		/* for XOR		*/
	},

	/* for 11bpp */
	{
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for REPLACE 	*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for AND 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for OR 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL}		/* for XOR		*/
	},

	/* for 12bpp */
	{
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for REPLACE 	*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for AND 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for OR 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL}		/* for XOR		*/
	},

	/* for 13bpp */
	{
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for REPLACE 	*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for AND 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for OR 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL}		/* for XOR		*/
	},

	/* for 14bpp */
	{
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for REPLACE 	*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for AND 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for OR 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL}		/* for XOR		*/
	},

	/* for 15bpp */
	{
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for REPLACE 	*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for AND 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for OR 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL}		/* for XOR		*/
	},

	/* for 16bpp */
	{
		{
			GDPlotPixelVVram(16,REPLACE),
			GDPlotPixelsVVram(16,REPLACE),
			GDPlotNextPixelVVram(16,REPLACE),
			NULL,
			NULL,
			GDPlotPixelAlphaVVram(16,REPLACE),
			GDDrawPixelmapVVram(16,REPLACE)
		},	/* for REPLACE 	*/
		{
			GDPlotPixelVVram(16,AND),
			GDPlotPixelsVVram(16,AND),
			GDPlotNextPixelVVram(16,AND),
			NULL,
			NULL,
			NULL,
			GDDrawPixelmapVVram(16,AND)
		},	/* for AND 		*/
		{
			GDPlotPixelVVram(16,OR),
			GDPlotPixelsVVram(16,OR),
			GDPlotNextPixelVVram(16,OR),
			NULL,
			NULL,
			NULL,
			GDDrawPixelmapVVram(16,OR)
		},	/* for OR 		*/
		{
			GDPlotPixelVVram(16,XOR),
			GDPlotPixelsVVram(16,XOR),
			GDPlotNextPixelVVram(16,XOR),
			NULL,
			NULL,
			NULL,
			GDDrawPixelmapVVram(16,XOR)
		}	/* for XOR		*/
	},

	/* for 17bpp */
	{
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for REPLACE 	*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for AND 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for OR 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL}		/* for XOR		*/
	},

	/* for 18bpp */
	{
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for REPLACE 	*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for AND 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for OR 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL}		/* for XOR		*/
	},

	/* for 19bpp */
	{
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for REPLACE 	*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for AND 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for OR 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL}		/* for XOR		*/
	},

	/* for 20bpp */
	{
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for REPLACE 	*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for AND 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for OR 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL}		/* for XOR		*/
	},

	/* for 21bpp */
	{
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for REPLACE 	*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for AND 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for OR 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL}		/* for XOR		*/
	},

	/* for 22bpp */
	{
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for REPLACE 	*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for AND 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for OR 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL}		/* for XOR		*/
	},

	/* for 23bpp */
	{
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for REPLACE 	*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for AND 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL},	/* for OR 		*/
		{NULL,NULL,NULL,NULL,NULL,NULL,NULL}		/* for XOR		*/
	},

	/* for 24bpp */
	{
		{
			GDPlotPixelVVram(24,REPLACE),
			GDPlotPixelsVVram(24,REPLACE),
			GDPlotNextPixelVVram(24,REPLACE), 
			NULL,
			NULL,
			NULL,
			GDDrawPixelmapVVram(24,REPLACE)
		},	/* for REPLACE 	*/
		{
			GDPlotPixelVVram(24,AND),
			GDPlotPixelsVVram(24,AND),
			GDPlotNextPixelVVram(24,AND),
			NULL,
			NULL,
			NULL,
			GDDrawPixelmapVVram(24,AND)
		},	/* for AND 		*/
		{
			GDPlotPixelVVram(24,OR),
			GDPlotPixelsVVram(24,OR),
			GDPlotNextPixelVVram(24,OR),
			NULL,
			NULL,
			NULL,
			GDDrawPixelmapVVram(24,OR)
		},	/* for OR 		*/
		{
			GDPlotPixelVVram(24,XOR),
			GDPlotPixelsVVram(24,XOR),
			GDPlotNextPixelVVram(24,XOR),
			NULL,
			NULL,
			NULL,
			GDDrawPixelmapVVram(24,XOR)
		}	/* for XOR		*/
	},
};

/*
*
*   <histroy>:  1.00          関数作成	
*
*	<summary>:	描画用関数テーブルのポインタの切り替え
*
*	<parameter>:	(i/o) HGDRAW hDraw			:描画ハンドル
*
*	<return>:	なし
*
*	<description>:	現在の描画条件(色数、ラスタオペレーション)にあわせて、
*					描画関数のテーブルのポインタを切り替える。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*/
void	GDChangeDrawFuncTable( HGDRAW hDraw )
{
	GDraw *pgdDraw;
	GVram *pgvDraw;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;
	pgvDraw = (GVram*)pgdDraw->hDrawVram;

	switch( pgvDraw->nType ){
/* 2005.02.23 GPIをコールするように修正>> */
#if	0
		case MEMORY_SCREEN:
			pgdDraw->vgdftDraw = 
				(GDrawFuncTable*)&gdftDraw[pgvDraw->nBitsPerPixel][pgdDraw->nDrawingMode];
			break;
#endif
/* 2005.02.23 GPIをコールするように修正<< */
		default:
			gdftDraw[DRAW_FUNCTION_TABLE_GPI][0].GDPlotPixel = gftFunctionTable.fpGPIPlotPixel;
			gdftDraw[DRAW_FUNCTION_TABLE_GPI][0].GDPlotNextPixel = gftFunctionTable.fpGPIPlotNextPixel;
			gdftDraw[DRAW_FUNCTION_TABLE_GPI][0].GDPlotPixels = gftFunctionTable.fpGPIPlotPixels;
			gdftDraw[DRAW_FUNCTION_TABLE_GPI][0].GDPlotPixelAlpha = gftFunctionTable.fpGPIPlotPixelAlpha;
			gdftDraw[DRAW_FUNCTION_TABLE_GPI][0].GDDrawPixelmap = gftFunctionTable.fpGPIDrawPixelmap;
			pgdDraw->vgdftDraw = 
				(GDrawFuncTable*)&gdftDraw[DRAW_FUNCTION_TABLE_GPI][0];
			/*  2004.08.26 mod by ILC GEN2ALL-44 >> */
			/*  GPIFillRectおよびPlotLine追加 */
			gdftDraw[DRAW_FUNCTION_TABLE_GPI][0].GDFillRect = gftFunctionTable.fpGPIFillRect;
			gdftDraw[DRAW_FUNCTION_TABLE_GPI][0].GDPlotLine = gftFunctionTable.fpGPIPlotLine; 
			/*  2004.08.26 mod by ILC GEN2ALL-44 << */
			break;
	}
}
/* @@@@@ Debug @@@@@ */
#endif
/* @@@@@ Debug @@@@@ */
