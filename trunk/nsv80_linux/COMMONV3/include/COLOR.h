/********************************************************************
*														COLOR.H	    *
*		ＧＥＮＩＦＡ　１６色カラーコード定義						*
*																	*
*										1991.7.20					*
*										㈱アイ・エル・シー			*
********************************************************************/

/*--------------------- ＡＸ(IBM)互換のカラー --------------------------*/

#define HIGHLIGHT      8		/* ハイライト		*/

#define BLACK          0							/* 黒				*/
#define BLUE           1							/* 青				*/
#define GREEN          2							/* 緑				*/
#define CYAN           3							/* シアン			*/
#define RED            4							/* 赤				*/
#define MAGENTA        5							/* マゼンダ			*/
#define BROWN          6							/* 茶色				*/
#define WHITE          7							/* 白				*/
#define GRAY           (BLACK  + HIGHLIGHT)	        /* 灰色				*/
#define LBLUE          (BLUE   + HIGHLIGHT)			/* 明るい青			*/
#define LGREEN         (GREEN  + HIGHLIGHT)			/* 明るい緑			*/
#define LCYAN          (CYAN   + HIGHLIGHT)			/* 明るいシアン		*/
#define LRED           (RED    + HIGHLIGHT)			/* 明るい赤			*/
#define LMAGENTA       (MAGENTA+ HIGHLIGHT)			/* 明るいマゼンダ	*/
#define LYELLOW        (BROWN  + HIGHLIGHT)			/* 明るい黄色		*/
#define LWHITE         (WHITE  + HIGHLIGHT)			/* 明るい白			*/
