/********************************************************/
/* メモリリンクのシリアル・メッセージのパーシング		*/
/********************************************************/
#ifndef I_MLKPARSING_H
#define I_MLKPARSING_H

#include	<MlkUnit.h>

/* 関数返却値 */
#define	MLKPARSE_RTN_SUCCEED	(0)	/* 正常終了			*/
#define	MLKPARSE_RTN_ILGCOM		(1)	/* 不正コマンド		*/
#define	MLKPARSE_RTN_COMLENERR	(2)	/* コマンドフレームが短い	*/
#define	MLKPARSE_RTN_BNDERR		(3)	/* パラメータ部の設定異常	*/
#define	MLKPARSE_RTN_ILGOPR		(4)	/* チェックサム情報の設定異常	*/
#define	MLKPARSE_RTN_FMTERR		(5)	/* データ部の設定異常	*/
#define	MLKPARSE_RTN_SUMERR		(10)/* サム値の設定異常	*/
#define	MLKPARSE_RTN_TIMEOUT	(12)/* 受信タイムアウト	*/
#define	MLKPARSE_RTN_IGNORE		(-1)/* 無視すべき電文	*/


/* コマンド種別 */
#define	MLKPARSE_MSGTYP_RM		(0x524D)	/* RM		*/
#define	MLKPARSE_MSGTYP_RB		(0x5242)	/* RB		*/
#define	MLKPARSE_MSGTYP_WM		(0x574D)	/* WM		*/
#define	MLKPARSE_MSGTYP_WB		(0x5742)	/* WB		*/
#define	MLKPARSE_MSGTYP_FM		(0x464D)	/* FM		*/
#define	MLKPARSE_MSGTYP_FB		(0x4642)	/* FB		*/
#ifdef NB_V1
#define	MLKPARSE_MSGTYP_RD		(0x5244)	/* RD		*/
#define	MLKPARSE_MSGTYP_WD		(0x5744)	/* WD		*/
#define	MLKPARSE_MSGTYP_FD		(0x4644)	/* FD		*/

#define	MLKPARSE_MSGTYP_RH		(0x5248)	/* RH		*/
#define	MLKPARSE_MSGTYP_WH		(0x5748)	/* WH		*/
#define	MLKPARSE_MSGTYP_FH		(0x4648)	/* FH		*/
#endif
#define	MLK_MAXDATA				(100)

/* サム種別ありなし判定 */
#define HasSum(SumTyp) (((SumTyp)==1)||((SumTyp)==3)||((SumTyp)==5)||((SumTyp)==7)||((SumTyp)==9))



/********************************************************/
/* パーシングされたデータを保持するデータ型				*/
/********************************************************/
typedef struct {
	BYTE		STM ;			/* 先頭のエスケープ		*/
	WORD		ComTyp ;		/* コマンド種別			*/
	BYTE		SumTyp ;		/* サム種別				*/
	WORD		StartAddr ;		/* 開始アドレス			*/
	WORD		NumOrEnd ;		/* 個数もしくは終了addr	*/
	WORD		*Data ;			/* データ領域へのポインタ */
	WORD		SumVal ;		/* サム値				*/
	BYTE		ETM ;			/* 最後のCR				*/
} tSerialMsg ;


/********************************************************/
/* プロトタイプ宣言										*/
/********************************************************/
int		ParseSerialCommand(BYTE *, DWORD, tSerialMsg *) ;
int		Mlk_BuildSerialMsg_Response_RM(tSerialMsg *, int, BYTE *) ;
int		Mlk_BuildSerialMsg_Response_RB(tSerialMsg *, BYTE *) ;
int		Mlk_BuildSerialMsg_Response_WM(tSerialMsg *, BYTE *) ;
int		Mlk_BuildSerialMsg_Response_WB(tSerialMsg *, BYTE *) ;
int		Mlk_BuildSerialMsg_Response_FM(tSerialMsg *, BYTE *) ;
int		Mlk_BuildSerialMsg_Response_FB(tSerialMsg *, BYTE *) ;
int		Mlk_BuildSerialMsg_Passing(BYTE *, tFinsMsg *, int, int *) ;
BOOL	Mlk_SendErrorMessageToHost(int) ;
#ifdef NB_V1
int		Mlk_BuildSerialMsg_Response_WM_WB_FM_FB(tSerialMsg *Req, BYTE *pMsg);
#endif

#endif /* I_MLKPARSING_H */
