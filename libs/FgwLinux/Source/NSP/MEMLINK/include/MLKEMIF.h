/********************************************************/
/* メモリリンクのシリアル・メッセージのパーシング		*/
/********************************************************/
#ifndef I_MLKEMIF_H
#define I_MLKEMIF_H

#include	<FgwGenericType.h>

/********************************************************/
/* 定数定義												*/
/********************************************************/
#define	MLK_PTMEM_NAME_BIT	("$B")
#define	MLK_PTMEM_NAME_WRD	("$W")
#define MLK_PTMEM_NAME_HBIT	("$HB")	/* 04.03.05 $HB対応 */
#define MLK_PTMEM_NAME_HWRD ("$HW")	/* 04.03.15 $HW対応 */


#define	MLK_PTMEM_CALC_AND	(1)
#define	MLK_PTMEM_CALC_OR	(2)
#define	MLK_PTMEM_CALC_XOR	(3)
#define	MLK_PTMEM_CALC_SET	(0)


/********************************************************/
/* プロトタイプ宣言										*/
/********************************************************/
#ifdef NB_V1
BOOL	Mlk_EmIf_Init(void) ;
BOOL	Mlk_EmWriteWord(WORD, WORD *, WORD, int) ;
BOOL	Mlk_EmWriteBit(WORD, WORD *, WORD) ;
BOOL	Mlk_EmReadWord(WORD, WORD *, WORD) ;
BOOL	Mlk_EmReadBit(WORD, WORD *, WORD) ;
BOOL	Mlk_EmFillWord(WORD, WORD, WORD) ;
BOOL	Mlk_EmFillBit(WORD, WORD, WORD) ;
BOOL	Mlk_EmIf_Quit(void) ;
#else
BOOL	Mlk_EmIf_Init(void) ;
BOOL	Mlk_EmWriteWord(int, WORD, WORD *, WORD, int) ;
BOOL	Mlk_EmWriteBit(int, WORD, WORD *, WORD) ;
BOOL	Mlk_EmReadWord(int, WORD, WORD *, WORD) ;
BOOL	Mlk_EmReadBit(int, WORD, WORD *, WORD) ;
BOOL	Mlk_EmFillWord(int, WORD, WORD, WORD) ;
BOOL	Mlk_EmFillBit(int, WORD, WORD, WORD) ;
BOOL	Mlk_EmIf_Quit(void) ;
#endif

#endif /* I_MLKEMIF_H */

