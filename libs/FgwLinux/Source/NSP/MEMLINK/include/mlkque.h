#ifndef I_MLKQUE_H
#define I_MLKQUE_H

/************************/
/* constant definitions */
/************************/
#define	MAXQUES		(100)		/* 最大Queueの本数		*/

/* return value */
#define	MLKQUE_RTN_SUCCEED		(0)	/* 正常終了			*/
#define	MLKQUE_RTN_FALALC		(1)	/* 確保失敗			*/
#define	MLKQUE_RTN_NOMOREQUES	(2)	/* 確保可能本数超過	*/
#define	MLKQUE_RTN_INVQUE		(3)	/* 無効なキュー		*/
#define	MLKQUE_RTN_TOOLONG		(4)	/* 長すぎる電文		*/
#define	MLKQUE_RTN_EMPTYQUE		(5)	/* キューには無い	*/

/********************/
/* type definitions */
/********************/
typedef int	tQueHnd ;
typedef struct T_MSG {
	struct T_MSG*	pNext ;	/* 次のメッセージ		*/
	int				nLen ;		/* 電文長さ				*/
	char*			pData ;	/* 電文					*/
} tMsg ;

typedef struct {
	tMsg*			Que ;		/* キュー				*/
	int				NumMsg ;	/* 格納された電文個数	*/
	tMsg*			pWritP ;	/* 書き込み位置			*/
	tMsg*			pReadP ;	/* 読み込み位置			*/
	int				MaxMsg ;	/* capasity				*/
	int				MsgLen ;	/* 最大メッセージ長さ	*/
} tQues ;

/**************************/
/* prototype declarations */
/**************************/
tQueHnd	Mlk_Que_RUN_createBuffer(int /*MsgLen*/, int /*NumMsg*/) ;
int		Mlk_Que_RUN_getNumberOfFrames(tQueHnd /*Que*/) ;
int		Mlk_Que_RUN_storeFrame(tQueHnd /*Que*/, unsigned char * /*pData*/, int /*nLen*/) ;
int		Mlk_Que_RUN_getLengthOfNextFrame(tQueHnd /*Que*/) ;
int		Mlk_Que_RUN_getFrame(tQueHnd /*Que*/, unsigned char * /*pData*/, int /*nLen*/) ;
int		Mlk_Que_RUN_deleteBuffer(tQueHnd /*Que*/) ;

#endif
