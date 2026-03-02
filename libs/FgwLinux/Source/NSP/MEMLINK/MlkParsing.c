/****************************************************************************/
/*			(C) Copyright OMRON COPORATION 2002								*/
/*					All Rights Reserved 									*/
/*--------------------------------------------------------------------------*/
/*					ＮＳシリーズ												*/
/****************************************************************************/
/* ファイル 名: MlkParsing.c												*/
/* 処 理 概 要: メモリリンクのシリアル・メッセージのパーシング				*/
/****************************************************************************/


/****************************************/
/*	インクルードファイル				*/
/****************************************/
#include	<FgwGenericType.h>
#include	<MlkParsing.h>
#include	<MlkUnit.h>
#include	<MlkCommon.h>
#include	<NspCommon.h>
#include	<string.h>


//NS-V2ベースに置き換え
static	int		ParseSerialCommand_RM(BYTE *pMsg, DWORD dwMsgLen, tSerialMsg *Parsed);
static	int		ParseSerialCommand_RB(BYTE *pMsg, DWORD dwMsgLen, tSerialMsg *Parsed);
static	int		ParseSerialCommand_WM(BYTE *pMsg, DWORD dwMsgLen, tSerialMsg *Parsed);
static	int		ParseSerialCommand_WB(BYTE *pMsg, DWORD dwMsgLen, tSerialMsg *Parsed);
static	int		ParseSerialCommand_FM(BYTE *pMsg, DWORD dwMsgLen, tSerialMsg *Parsed);
static	int		ParseSerialCommand_FW(BYTE *pMsg, DWORD dwMsgLen, tSerialMsg *Parsed);
static	int		ParseSerialCommand_FB(BYTE *pMsg, DWORD dwMsgLen, tSerialMsg *Parsed); 
/****************************************/
/*	外	部	宣	言						*/
/****************************************/
static WORD	EventData[MLK_MAXDATA] ;
extern pUnitLocalInfo	gUnitLocalInfo;	


/****************************************************************************/
/*モジュール名称: ChrToHex		     										*/
/*モジュール番号: X.X.X 													*/
/*モジュール説明: ASCIIで表現された16進数１文字を整数に直す					*/
/*呼 出 し 形 式: #include      <MlkParsing.h>                              */
/*              : void ChrToHex(BYTE Chr); 		                        	*/
/*--------------------------------------------------------------------------*/
/*引		  数: BYTE  Chr        変換対象									*/
/*				: 　　　　　　　　　　　　　　　　　　　　　　　　　　　　	*/
/*リ タ ー ン 値: 変換結果(0～15)											*/
/*				  戻りが0xffffならエラー									*/
/*				: 				　　　　　　　　　　　　　　　　　　　　　　*/
/*機		  能: １文字で表現されたHEXを整数に変換する						*/
/*--------------:-----------------------------------------------------------*/
/*処  理  概  要: (1) 16進数を表記する適正な文字列か否かを見る		     	*/
/*				  (2) 適正な文字なら変換する								*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: 															*/
/***************:************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE  :	V1	: TCC　小野	  :02/05/22:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
static WORD	ChrToHex(BYTE Chr)
{
	if      ( '0' <= Chr && Chr <= '9' ){ return (WORD)(Chr - '0')      ; }
	else if ( 'a' <= Chr && Chr <= 'f' ){ return (WORD)(Chr - 'a') + 10 ; }
	else if ( 'A' <= Chr && Chr <= 'F' ){ return (WORD)(Chr - 'A') + 10 ; }
	else if ( Chr == CHR_CR            ){ return 0xfffe ;                 }
	else{                                 return 0xffff ;                 }
}


/****************************************************************************/
/*モジュール名称: StrToBin_Hex		     									*/
/*モジュール番号: X.X.X 													*/
/*モジュール説明: 文字列で表現されたHexを整数に変換する						*/
/*呼 出 し 形 式: #include      <MlkParsing.h>                              */
/*              : void StrToBin_Hex(BYTE *Str, int Len, WORD *Addr);     	*/
/*--------------------------------------------------------------------------*/
/*引		  数: BYTE  *Str        変換対象								*/
/*				: int    Len        対象の長さ								*/
/*				: WORD  *Addr       変換結果を返す領域						*/
/*リ タ ー ン 値: int   MLKPARSE_RTN_SUCCEED  正常終了						*/
/*				        MLKPARSE_RTN_IGNORE   異常終了						*/
/*				:															*/
/*機		  能: 文字列で表現されたHexを整数に変換する						*/
/*--------------:-----------------------------------------------------------*/
/*処  理  概  要: (1) 領域の先頭から指定された長さを精査する				*/
/*				  (2) 適正な文字ならそれを整数に変換する					*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: 															*/
/***************:************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE  :	V1	: TCC　小野	  :02/05/22:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
static int		StrToBin_Hex(
	BYTE *Str,					/* (i)変換前文字列		*/
	int Len,					/* (i)その長さ			*/
	WORD *Addr)					/* (o)変換された整数	*/
{
	WORD		address ;		/* ワーク領域			*/
	int			cnt ;			/* ループカウンタ		*/
	BYTE		w ;				/* 						*/

	for ( cnt = 0, address = 0; cnt < Len; cnt++ ){
		address <<= 4 ;
		w = ChrToHex(Str[cnt]) ;
		if ( w == (0xfffe & 0xff) ){ return MLKPARSE_RTN_COMLENERR ; }
		if ( w == (0xffff & 0xff) ){ return MLKPARSE_RTN_IGNORE ; }
		address |= w ;
	}

	*Addr = address ;
	return MLKPARSE_RTN_SUCCEED ;
}

/****************************************************************************/
/*モジュール名称: StrToBin_Dec		     									*/
/*モジュール番号: X.X.X 													*/
/*モジュール説明: 文字列で表現されたDECを整数に変換							*/
/*呼 出 し 形 式: #include      <MlkParsing.h>                              */
/*              : void StrToBin_Dec(BYTE *Str, int Len, WORD *Addr);     	*/
/*--------------------------------------------------------------------------*/
/*引		  数: BYTE  *Str        変換対象								*/
/*				: int    Len        対象の長さ								*/
/*				: WORD  *Addr       変換結果を返す領域						*/
/*リ タ ー ン 値: int   MLKPARSE_RTN_SUCCEED  正常終了						*/
/*				        MLKPARSE_RTN_IGNORE   異常終了						*/
/*				:															*/
/*機		  能: 文字列で表現されたDECを整数に変換							*/
/*--------------:-----------------------------------------------------------*/
/*処  理  概  要: (1) 領域の先頭から指定された長さを精査する				*/
/*				  (2) 適正な文字ならそれを整数に変換する					*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: 															*/
/***************:************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE  :	V1	: TCC　小野	  :02/05/22:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
static int		StrToBin_Dec(
	BYTE *Str,					/* (i)変換前文字列		*/
	int Len,					/* (i)その長さ			*/
	WORD *Addr)					/* (o)変換された整数	*/
{
	WORD		address ;		/* ワーク領域			*/
	int			cnt ;			/* ループカウンタ		*/
	BYTE		w ;				/* 						*/

	for ( cnt = 0, address = 0; cnt < Len; cnt++ ){
		address *= 10 ;
		if ( Str[cnt] == CHR_CR ){ return MLKPARSE_RTN_COMLENERR ; }
		w = Str[cnt] - '0' ;
		if ( w < 0 || 9 < w ){ return MLKPARSE_RTN_IGNORE ; }
		address += w ;
	}
	*Addr = address ;
	return MLKPARSE_RTN_SUCCEED ;
}

/****************************************************************************/
/*モジュール名称: CalcSum		     										*/
/*モジュール番号: X.X.X 													*/
/*モジュール説明: Sum値を求める												*/
/*呼 出 し 形 式: #include      <MlkParsing.h>                              */
/*              : BYTE	CalcSum(BYTE *pArea, int Len) ;						*/
/*--------------------------------------------------------------------------*/
/*引		  数: BYTE  *pArea      算出対象の先頭アドレス					*/
/*				: int    Len        対象の長さ								*/
/*リ タ ー ン 値: int  サム値												*/
/*				:															*/
/*機		  能: Sum値を求める												*/
/*--------------:-----------------------------------------------------------*/
/*処  理  概  要: (1) 領域の先頭から指定された長さを精査する				*/
/*				  (2) 1バイトの整数に加算してゆく							*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: 															*/
/***************:************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE  :	V1	: TCC　小野	  :02/05/22:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
static BYTE	CalcSum(BYTE *pArea, int Len)
{
	BYTE		Sum ;
	int			cnt ;

	for ( cnt = 0, Sum = 0; cnt < Len; cnt++ ){
		Sum += pArea[cnt] ;
	}

	return Sum ;
}

/****************************************************************************/
/*モジュール名称: ParseSerialCommand		     										*/
/*モジュール番号: X.X.X 													*/
/*モジュール説明: シリアルからの電文をパーシングする						*/
/*呼 出 し 形 式: #include      <MlkParsing.h>                              */
/*              : int ParseSerialCommand(BYTE *pMsg, tSerialMsg *pMsgCont);	*/
/*--------------------------------------------------------------------------*/
/*引		  数: BYTE       *pMsg,					(i) シリアルからの電文	*/
/*				  tSerialMsg *pMsgCont				(o) コマンドの内容		*/
/*リ タ ー ン 値: int  サム値												*/
/*				:															*/
/*機		  能: シリアルからの電文をパーシングする						*/
/*--------------:-----------------------------------------------------------*/
/*処  理  概  要: (1) 受け取った電文を先頭から精査してコマンドを割り出す	*/
/*				  (2) コマンドによって電文を解析するparser関数を呼び出す	*/
/*				  (3) 各関数の中でtSerialMsg型の構造体にパーシングする		*/
/*				  (*) 各関数の中では電文の先頭から1バイトずつ精査して解析	*/
/*				  (*) 以下のparserが存在する								*/
/*						ParseSerialCommand_RM								*/
/*						ParseSerialCommand_RB								*/
/*						ParseSerialCommand_WM								*/
/*						ParseSerialCommand_WB								*/
/*						ParseSerialCommand_FM								*/
/*						ParseSerialCommand_FB								*/
/*					どの関数も電文とパース結果の受け取り領域を引数とする	*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: 															*/
/***************:************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE  :	V1	: TCC　小野	  :02/05/22:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
int		ParseSerialCommand(
	BYTE *pMsg,					/* (i) シリアルからの電文	*/
	DWORD dwMsgLen,				/* (i) 電文長				*/
	tSerialMsg *pMsgCont		/* (o) コマンドの内容		*/
)
{
	tSerialMsg	Parsed ;		/* parsing住みコマンド		*/
	int			nRtn ;			/* 関数返却値				*/

	nRtn = MLKPARSE_RTN_SUCCEED ;

	/* 先頭はESC??? */
	if ( pMsg[0] != CHR_ESC ){
		/* 先頭がESCで始まらない */
		nRtn = MLKPARSE_RTN_FMTERR ;
		goto Exit ;
	}
	else{
		Parsed.STM = pMsg[0] ;
	}

	/* コマンドIDの判定 */
	Parsed.ComTyp = (((WORD)pMsg[1]) << 8) | (WORD)pMsg[2] ; /* コマンドの数値化 */
	switch(Parsed.ComTyp){
		case MLKPARSE_MSGTYP_RM :	/* RM				*/
			nRtn = ParseSerialCommand_RM(pMsg, dwMsgLen, &Parsed) ;
			if ( nRtn != MLKPARSE_RTN_SUCCEED ){ goto Exit ; }
			break ;

		case MLKPARSE_MSGTYP_RB :	/* RB				*/
			nRtn = ParseSerialCommand_RB(pMsg, dwMsgLen, &Parsed) ;
			if ( nRtn != MLKPARSE_RTN_SUCCEED ){ goto Exit ; }
			break ;

		case MLKPARSE_MSGTYP_WM :	/* WM				*/
			nRtn = ParseSerialCommand_WM(pMsg, dwMsgLen, &Parsed) ;
			if ( nRtn != MLKPARSE_RTN_SUCCEED ){ goto Exit ; }
			break ;

		case MLKPARSE_MSGTYP_WB :	/* WB				*/
			nRtn = ParseSerialCommand_WB(pMsg, dwMsgLen, &Parsed) ;
			if ( nRtn != MLKPARSE_RTN_SUCCEED ){ goto Exit ; }
			break ;

		case MLKPARSE_MSGTYP_FM :	/* FM				*/
			nRtn = ParseSerialCommand_FM(pMsg, dwMsgLen, &Parsed) ;
			if ( nRtn != MLKPARSE_RTN_SUCCEED ){ goto Exit ; }
			break ;

		case MLKPARSE_MSGTYP_FB :	/* FB				*/
			nRtn = ParseSerialCommand_FB(pMsg, dwMsgLen, &Parsed) ;
			if ( nRtn != MLKPARSE_RTN_SUCCEED ){ goto Exit ; }
			break ;

		default :
			nRtn = MLKPARSE_RTN_ILGCOM ;
			if ( nRtn != MLKPARSE_RTN_SUCCEED ){ goto Exit ; }
			break ;
	}

	*pMsgCont = Parsed ;

Exit:;
	if ( nRtn != MLKPARSE_RTN_SUCCEED ){	/* エラー */
		Mlk_SendErrorMessageToHost(nRtn) ;	/* レスポンス */
	}
	return nRtn ;
}

/********************************************************/
/* RMメッセージのサム情報以降をパーシングする	OK		*/
/* 詳細はParseSerialCommandの関数ヘッダ参照				*/
/********************************************************/
static	int		ParseSerialCommand_RM(BYTE *pMsg, DWORD dwMsgLen, tSerialMsg *Parsed) 
{
	int			Suffix ;		/* 配列内位置			*/
	int			nRtn ;			/* 関数返却値			*/
	int			Skip ;			/* スキップする幅		*/
	pUnitLocalInfo	ld = gUnitLocalInfo;	
	pUnitSharedInfo	sd = ld->pSharedUnitInfo;

	nRtn = MLKPARSE_RTN_SUCCEED ;
	Suffix = 3 ;

	/* サム種別を取り出す */
	Parsed->SumTyp = pMsg[Suffix] - '0' ;
	Suffix++ ;
	switch(Parsed->SumTyp){
		case 0 :
			if ( dwMsgLen != 11 ){
				nRtn = MLKPARSE_RTN_COMLENERR ;
				goto Exit ;
			}
			break ;
		case 1 :
			if ( dwMsgLen != 13 ){
				nRtn = MLKPARSE_RTN_COMLENERR ;
				goto Exit ;
			}
			break ;
		case 8 :
			if ( dwMsgLen !=  9 ){
				nRtn = MLKPARSE_RTN_COMLENERR ;
				goto Exit ;
			}
			break ;
		case 9 :
			if ( dwMsgLen != 11 ){
				nRtn = MLKPARSE_RTN_COMLENERR ;
				goto Exit ;
			}
			break ;
		default :
			nRtn = MLKPARSE_RTN_ILGOPR ;
			goto Exit ;
			break ;
	}

	/* パラメータ１を取り出す (開始アドレス) */
	nRtn = StrToBin_Hex(pMsg + Suffix, 4, &(Parsed->StartAddr)) ;
	if ( nRtn != MLKPARSE_RTN_SUCCEED ){
		goto Exit ;
	}
	Suffix += 4 ;

	/* パラメータ２を取り出す (ワード数) */
	if ( Parsed->SumTyp == 0 || Parsed->SumTyp == 1 ){
		nRtn = StrToBin_Dec(pMsg + Suffix, 2, &(Parsed->NumOrEnd)) ;
		if ( nRtn != MLKPARSE_RTN_SUCCEED ){
			if ( nRtn != MLKPARSE_RTN_COMLENERR ){ nRtn = MLKPARSE_RTN_BNDERR ; }
			goto Exit ;
		}
		if ( Parsed->NumOrEnd == 0 ){ Parsed->NumOrEnd = 100 ; }
		Suffix += 2 ;
	}
	else if ( Parsed->SumTyp == 8 || Parsed->SumTyp == 9 ){
		Parsed->NumOrEnd = 1 ;
	}
	else{
		Parsed->NumOrEnd = -1 ;
	}

	/* 対象アドレスのチェック */
	if ( ( Parsed->StartAddr < 0 || 0x7fff < Parsed->StartAddr ) ||
		 ( Parsed->StartAddr + Parsed->NumOrEnd < 0 || 0x7fff < Parsed->StartAddr + Parsed->NumOrEnd - 1) ){
		nRtn = MLKPARSE_RTN_BNDERR ;
		goto Exit ;
	}

	Parsed->Data = EventData ;		

	/* サム値を取り出す */
	if ( Parsed->SumTyp == 1 || Parsed->SumTyp == 9 ){
		nRtn = StrToBin_Hex(pMsg + Suffix, 2, &(Parsed->SumVal)) ;
		if ( nRtn != MLKPARSE_RTN_SUCCEED ){
			if ( nRtn != MLKPARSE_RTN_COMLENERR ){ nRtn = MLKPARSE_RTN_SUMERR ; }
			goto Exit ;
		}
		if ( CalcSum(pMsg, Suffix) != Parsed->SumVal ){
			/* サム値異常 */
			nRtn = MLKPARSE_RTN_SUMERR ;
			goto Exit ;
		}
		Suffix += 2 ;
	}
	else{
		Parsed->SumVal = 0 ;
	}

	if ( pMsg[Suffix] != CHR_CR ){
	}

	Parsed->ETM = pMsg[Suffix] ;

Exit:;
	return nRtn ;
}

/********************************************************/
/* RBメッセージのサム情報以降をパーシングする	OK		*/
/* 詳細はParseSerialCommandの関数ヘッダ参照				*/
/********************************************************/
static	int		ParseSerialCommand_RB(BYTE *pMsg, DWORD dwMsgLen, tSerialMsg *Parsed) 
{
	int			Suffix ;		/* 配列内位置			*/
	int			nRtn ;			/* 関数返却値			*/
	int			Skip ;			/* スキップする幅		*/
	pUnitLocalInfo	ld = gUnitLocalInfo;	
	pUnitSharedInfo	sd = ld->pSharedUnitInfo;

	nRtn = MLKPARSE_RTN_SUCCEED ;
	Suffix = 3 ;

	/* サム種別を取り出す */
	Parsed->SumTyp = pMsg[Suffix] - '0' ;
	Suffix++ ;
	switch(Parsed->SumTyp){
		case 0 :
			if ( dwMsgLen != 11 ){
				nRtn = MLKPARSE_RTN_COMLENERR ;
				goto Exit ;
			}
			break ;
		case 1 :
			if ( dwMsgLen != 13 ){
				nRtn = MLKPARSE_RTN_COMLENERR ;
				goto Exit ;
			}
			break ;
		case 8 :
			if ( dwMsgLen !=  9 ){
				nRtn = MLKPARSE_RTN_COMLENERR ;
				goto Exit ;
			}
			break ;
		case 9 :
			if ( dwMsgLen != 11 ){
				nRtn = MLKPARSE_RTN_COMLENERR ;
				goto Exit ;
			}
			break ;
		default :
			nRtn = MLKPARSE_RTN_ILGOPR ;
			goto Exit ;
			break ;
	}

	/* パラメータ１を取り出す (開始アドレス) */
	nRtn = StrToBin_Hex(pMsg + Suffix, 4, &(Parsed->StartAddr)) ;
	if ( nRtn != MLKPARSE_RTN_SUCCEED ){
		goto Exit ;
	}
	Suffix += 4 ;

	/* パラメータ２を取り出す (ビット数) */
	if ( Parsed->SumTyp == 0 || Parsed->SumTyp == 1 ){
		nRtn = StrToBin_Dec(pMsg + Suffix, 2, &(Parsed->NumOrEnd)) ;
		if ( nRtn != MLKPARSE_RTN_SUCCEED ){
			if ( nRtn != MLKPARSE_RTN_COMLENERR ){ nRtn = MLKPARSE_RTN_BNDERR ; }
			goto Exit ;
		}
		if ( Parsed->NumOrEnd == 0 ){ Parsed->NumOrEnd = 100 ; }
		Suffix += 2 ;
	}
	else if ( Parsed->SumTyp == 8 || Parsed->SumTyp == 9 ){
		Parsed->NumOrEnd = 1 ;
	}
	else{
		Parsed->NumOrEnd = -1 ;
	}

	/* 対象アドレスのチェック */
	if ( ( Parsed->StartAddr < 0 || 0x7fff < Parsed->StartAddr ) ||
		 ( Parsed->StartAddr + Parsed->NumOrEnd < 0 || 0x7fff < Parsed->StartAddr + Parsed->NumOrEnd - 1) ){
		nRtn = MLKPARSE_RTN_BNDERR ;
		goto Exit ;
	}

	Parsed->Data = EventData ;

	/* サム値を取り出す */
	if ( Parsed->SumTyp == 1 || Parsed->SumTyp == 9 ){
		nRtn = StrToBin_Hex(pMsg + Suffix, 2, &(Parsed->SumVal)) ;
		if ( nRtn != MLKPARSE_RTN_SUCCEED ){
			if ( nRtn != MLKPARSE_RTN_COMLENERR ){ nRtn = MLKPARSE_RTN_SUMERR ; }
			nRtn = MLKPARSE_RTN_SUMERR ;
			goto Exit ;
		}
		if ( CalcSum(pMsg, Suffix) != Parsed->SumVal ){
			/* サム値異常 */
			nRtn = MLKPARSE_RTN_SUMERR ;
			goto Exit ;
		}
		Suffix += 2 ;
	}
	else{
		Parsed->SumVal = 0 ;
	}

	Parsed->ETM = pMsg[Suffix] ;

Exit:;
	return nRtn ;
}

/********************************************************/
/* WMメッセージのサム情報以降をパーシングする			*/
/* 詳細はParseSerialCommandの関数ヘッダ参照				*/
/********************************************************/
static	int		ParseSerialCommand_WM(BYTE *pMsg, DWORD dwMsgLen, tSerialMsg *Parsed) 
{
	int			Suffix ;		/* 配列内位置			*/
	int			nRtn ;			/* 関数返却値			*/
	int			Skip ;			/* スキップする幅		*/
	int			ord ;			/*						*/
	int			i;				/*						*/
	pUnitLocalInfo	ld = gUnitLocalInfo;	
	pUnitSharedInfo	sd = ld->pSharedUnitInfo;
	WORD		dig ;
	WORD		DigNum ;		/* number of digits		*/

	nRtn = MLKPARSE_RTN_SUCCEED ;
	Suffix = 3 ;

	/* サム種別を取り出す */
	Parsed->SumTyp = pMsg[Suffix] - '0' ;
	Suffix++ ;
	switch(Parsed->SumTyp){
		case 0 : case 1 : case 2 : case 3 : case 4 :
		case 5 : case 6 : case 7 : case 8 : case 9 :
			break ;
		default :
			nRtn = MLKPARSE_RTN_ILGOPR ;
			goto Exit ;
			break ;
	}

	/* パラメータ１を取り出す (開始アドレス) */
	nRtn = StrToBin_Hex(pMsg + Suffix, 4, &(Parsed->StartAddr)) ;
	if ( nRtn != MLKPARSE_RTN_SUCCEED ){
		goto Exit ;
	}
	Suffix += 4 ;

	/* パラメータ２を取り出す (ワード数) */
	if ( Parsed->SumTyp == 0 || Parsed->SumTyp == 1 ||
		 Parsed->SumTyp == 2 || Parsed->SumTyp == 3 ||
		 Parsed->SumTyp == 4 || Parsed->SumTyp == 5 ||
		 Parsed->SumTyp == 6 || Parsed->SumTyp == 7 ){
	 	
		nRtn = StrToBin_Dec(pMsg + Suffix, 2, &(Parsed->NumOrEnd)) ;
		if ( nRtn != MLKPARSE_RTN_SUCCEED ){
			if ( nRtn != MLKPARSE_RTN_COMLENERR ){ nRtn = MLKPARSE_RTN_BNDERR ; }
			goto Exit ;
		}
		Suffix += 2 ;
	}
	else if ( Parsed->SumTyp == 8 || Parsed->SumTyp == 9 ){
		Parsed->NumOrEnd = 1 ;
	}
	else{
		Parsed->NumOrEnd = -1 ;
	}

	if ( Parsed->NumOrEnd <= 0 || 50 < Parsed->NumOrEnd ){
		nRtn = MLKPARSE_RTN_BNDERR ;
	}

	/* 対象アドレスのチェック */
	if ( ( Parsed->StartAddr < 0 || 0x7fff < Parsed->StartAddr ) ||
		 ( Parsed->StartAddr + Parsed->NumOrEnd < 0 || 0x7fff < Parsed->StartAddr + Parsed->NumOrEnd - 1) ){
		nRtn = MLKPARSE_RTN_BNDERR ;
		goto Exit ;
	}

	/* 個数分のワードデータを取り出す */	
	Parsed->Data = EventData ;
	for (ord = 0, i = 0; i < Parsed -> NumOrEnd; i++){
		Parsed -> Data[ord] = 0 ;
		DigNum = 0 ;
		while( pMsg[Suffix] != ',' &&
		       ((  HasSum(Parsed->SumTyp) && pMsg[Suffix + 2] != 0x0D ) ||
		        ( !HasSum(Parsed->SumTyp) && pMsg[Suffix    ] != 0x0D )) ){

			if ( ++DigNum > 4 ){
				nRtn = MLKPARSE_RTN_FMTERR ;
				goto Exit ;
			}

			Parsed -> Data[ord] *= 16 ;
			dig = ChrToHex(pMsg[Suffix]) ;
			if ( dig == 0xfffe ){
				nRtn = MLKPARSE_RTN_COMLENERR ;
				goto Exit ;
			}
			else if ( dig == 0xffff ){
				nRtn = MLKPARSE_RTN_FMTERR ;
				goto Exit ;
			}
			Suffix ++ ;
			Parsed -> Data[ord] += dig ;
		}
		if ( pMsg[Suffix] == ',' ){
				Suffix++ ;
		}
		else if ( (ord+1) != Parsed->NumOrEnd ){
			nRtn = MLKPARSE_RTN_COMLENERR ;
			goto Exit ;
		}
		ord++ ;
	}
	if ( pMsg[Suffix-1] == ',' ){
			nRtn = MLKPARSE_RTN_FMTERR ;
	}


	/* サム値を取り出す */
	if ( Parsed->SumTyp == 1 || Parsed->SumTyp == 3 ||
		 Parsed->SumTyp == 5 || Parsed->SumTyp == 7 ||
		 Parsed->SumTyp == 9 ){
		nRtn = StrToBin_Hex(pMsg + Suffix, 2, &(Parsed->SumVal)) ;
		if ( nRtn != MLKPARSE_RTN_SUCCEED ){
			if ( nRtn != MLKPARSE_RTN_COMLENERR ){ nRtn = MLKPARSE_RTN_SUMERR ; }
			goto Exit ;
		}
		if ( CalcSum(pMsg, Suffix) != Parsed->SumVal ){
			/* サム値異常 */
			nRtn = MLKPARSE_RTN_SUMERR ;
			goto Exit ;
		}
		Suffix += 2 ;
	}
	else{
		Parsed->SumVal = 0 ;
	}

	Parsed->ETM = pMsg[Suffix] ;

Exit:;
	return nRtn ;
}


/********************************************************/
/* WBメッセージのサム情報以降をパーシングする			*/
/* 詳細はParseSerialCommandの関数ヘッダ参照				*/
/********************************************************/
static	int		ParseSerialCommand_WB(BYTE *pMsg, DWORD dwMsgLen, tSerialMsg *Parsed) 
{
	int			Suffix ;		/* 配列内位置			*/
	int			nRtn ;			/* 関数返却値			*/
	int			Skip ;			/* スキップする幅		*/
	int			max ;			/* バイト数				*/
	int			cnt ;			/* ループカウンタ		*/
	int			ord ;			/* 配列内でのデータ位置	*/
	unsigned char work ;		/* ビット演算用ワーク	*/
	unsigned char mask ;		/* ビット演算用ワーク	*/
	pUnitLocalInfo	ld = gUnitLocalInfo;	
	pUnitSharedInfo	sd = ld->pSharedUnitInfo;

	nRtn = MLKPARSE_RTN_SUCCEED ;
	Suffix = 3 ;

	/* サム種別を取り出す */
	Parsed->SumTyp = pMsg[Suffix] - '0' ;
	Suffix++ ;
	switch(Parsed->SumTyp){
		case 0 : case 1 :
		case 8 : case 9 :
			break ;
		default :
			nRtn = MLKPARSE_RTN_ILGOPR ;
			goto Exit ;
			break ;
	}

	/* パラメータ１を取り出す (開始アドレス) */
	nRtn = StrToBin_Hex(pMsg + Suffix, 4, &(Parsed->StartAddr)) ;
	if ( nRtn != MLKPARSE_RTN_SUCCEED ){
		goto Exit ;
	}
	Suffix += 4 ;

	/* パラメータ２を取り出す (ビット数) */
	if ( Parsed->SumTyp == 0 || Parsed->SumTyp == 1 ){
		nRtn = StrToBin_Dec(pMsg + Suffix, 2, &(Parsed->NumOrEnd)) ;
		if ( nRtn != MLKPARSE_RTN_SUCCEED ){
			if ( nRtn != MLKPARSE_RTN_COMLENERR ){ nRtn = MLKPARSE_RTN_BNDERR ; }
			goto Exit ;
		}
		if ( Parsed->NumOrEnd == 0 ){ Parsed->NumOrEnd = 100 ; }
		Suffix += 2 ;
	}
	else if ( Parsed->SumTyp == 8 || Parsed->SumTyp == 9 ){
		Parsed->NumOrEnd = 1 ;
	}
	else{
		Parsed->NumOrEnd = -1 ;
	}

	/* 対象アドレスのチェック */
	if ( ( Parsed->StartAddr < 0 || 0x7fff < Parsed->StartAddr ) ||
		 ( Parsed->StartAddr + Parsed->NumOrEnd < 0 || 0x7fff < Parsed->StartAddr + Parsed->NumOrEnd - 1) ){
		nRtn = MLKPARSE_RTN_BNDERR ;
		goto Exit ;
	}

	/* ビットデータを取り出す */
	/* NumOrEndビット数は何バイトmaxあれば格納できるか */
	Parsed->Data = EventData ;
	ord = 0 ;
	max = (Parsed->NumOrEnd - 1) / 4 + 1 ; /* 4ビットでヘキサ一桁 */
	for ( cnt = 0; cnt < max; cnt++ ){

		work = ChrToHex(pMsg[Suffix++]) ;	/* ヘキサ一桁をbin化する */
		if ( work == 0xfe ){
			nRtn = MLKPARSE_RTN_COMLENERR ;
			goto Exit;
		}
		else if ( work == 0xff ){
			nRtn = MLKPARSE_RTN_FMTERR ;
			goto Exit;
		}

										/* 各ビットのon/offを見る */
 		for ( mask = 0x08; mask != 0x00; mask >>= 1 ){
			Parsed->Data[ord++] = ( mask & work ) ? 1 : 0 ;
			if ( ord >= Parsed->NumOrEnd ){ break ; }
		}
		if ( ord >= Parsed->NumOrEnd ){ break ; }
	}

	/* サム値を取り出す */
	if ( Parsed->SumTyp == 1 || Parsed->SumTyp == 9 ){
		nRtn = StrToBin_Hex(pMsg + Suffix, 2, &(Parsed->SumVal)) ;
		if ( nRtn != MLKPARSE_RTN_SUCCEED ){
			if ( nRtn != MLKPARSE_RTN_COMLENERR ){ nRtn = MLKPARSE_RTN_SUMERR ; }
			goto Exit ;
		}
		if ( CalcSum(pMsg, Suffix) != Parsed->SumVal ){
			/* サム値異常 */
			nRtn = MLKPARSE_RTN_SUMERR ;
			goto Exit ;
		}
		Suffix += 2 ;
	}
	else{
		Parsed->SumVal = 0 ;
	}

	if ( pMsg[Suffix] != CHR_CR ){
		nRtn = MLKPARSE_RTN_FMTERR ;
		goto Exit ;
	}

	Parsed->ETM = pMsg[Suffix] ;

Exit:;
	return nRtn ;
}


/********************************************************/
/* FMメッセージのサム情報以降をパーシングする			*/
/* 詳細はParseSerialCommandの関数ヘッダ参照				*/
/********************************************************/
static	int		ParseSerialCommand_FM(BYTE *pMsg, DWORD dwMsgLen, tSerialMsg *Parsed) 
{
	int			Suffix ;		/* 配列内位置			*/
	int			nRtn ;			/* 関数返却値			*/
	int			Skip ;			/* スキップする幅		*/
	int			SumWid ;		/* サム値の幅			*/
	WORD		dig ;
	int			cnt ;
	pUnitLocalInfo	ld = gUnitLocalInfo;	
	pUnitSharedInfo	sd = ld->pSharedUnitInfo;

	nRtn = MLKPARSE_RTN_SUCCEED ;
	Suffix = 3 ;

	/* サム種別を取り出す */
	Parsed->SumTyp = pMsg[Suffix] - '0' ;
	Suffix++ ;
	switch(Parsed->SumTyp){
		case 0 : case 1 :
			break ;
		default :
			nRtn = MLKPARSE_RTN_ILGOPR ;
			goto Exit ;
			break ;
	}

	/* パラメータ１を取り出す (開始アドレス) */
	nRtn = StrToBin_Hex(pMsg + Suffix, 4, &(Parsed->StartAddr)) ;
	if ( nRtn != MLKPARSE_RTN_SUCCEED ){
		if ( nRtn != MLKPARSE_RTN_COMLENERR ){ nRtn = MLKPARSE_RTN_BNDERR ; }
		goto Exit ;
	}
	Suffix += 4 ;

	/* パラメータ２を取り出す (開始アドレス) */
	nRtn = StrToBin_Hex(pMsg + Suffix, 4, &(Parsed->NumOrEnd)) ;	
	if ( nRtn != MLKPARSE_RTN_SUCCEED ){
		if ( nRtn != MLKPARSE_RTN_COMLENERR ){ nRtn = MLKPARSE_RTN_BNDERR ; }
		goto Exit ;
	}
	Suffix += 4 ;
	
	/* 対象アドレスのチェック */
	if ( ( Parsed->StartAddr < 0 || 0x7fff < Parsed->StartAddr ) ||
	     ( Parsed->NumOrEnd  < 0 || 0x7fff < Parsed->NumOrEnd  ) ){
		nRtn = MLKPARSE_RTN_BNDERR ;
		goto Exit ;
	}

	/* データ */
	Parsed->Data = EventData ;

	*(Parsed->Data) = 0 ;
	SumWid = ( Parsed->SumTyp == 1 ) ? 2 : 0 ;
	cnt = 0 ;
	while ( pMsg[Suffix+SumWid] != CHR_CR ){
		*(Parsed->Data) *= 16 ;
		dig = ChrToHex(pMsg[Suffix]) ;
		if ( dig == 0xfe ){
			nRtn = MLKPARSE_RTN_COMLENERR ;
			goto Exit;
		}
		else if ( dig == 0xffff ){
			nRtn = MLKPARSE_RTN_FMTERR ;
			goto Exit ;
		}
		*(Parsed->Data) += dig ;
		cnt++ ;
		if ( cnt > 4 ){		/* 5桁を超えるデータが指定された */
			nRtn = MLKPARSE_RTN_FMTERR ;
			goto Exit ;
		}
		Suffix++ ;
	}

	/* サム値を取り出す */
	if ( Parsed->SumTyp == 1 ){
		nRtn = StrToBin_Hex(pMsg + Suffix, 2, &(Parsed->SumVal)) ;
		if ( nRtn != MLKPARSE_RTN_SUCCEED ){
			if ( nRtn != MLKPARSE_RTN_COMLENERR ){ nRtn = MLKPARSE_RTN_SUMERR ; }
			nRtn = MLKPARSE_RTN_SUMERR ;
			goto Exit ;
		}
		if ( CalcSum(pMsg, Suffix) != Parsed->SumVal ){
			/* サム値異常 */
			nRtn = MLKPARSE_RTN_SUMERR ;
			goto Exit ;
		}
		Suffix += 2 ;
	}
	else{
		Parsed->SumVal = 0 ;
	}

	Parsed->ETM = pMsg[Suffix] ;

Exit:;
	return nRtn ;
}


/********************************************************/
/* FBメッセージのサム情報以降をパーシングする			*/
/* 詳細はParseSerialCommandの関数ヘッダ参照				*/
/********************************************************/
static	int		ParseSerialCommand_FB(BYTE *pMsg, DWORD dwMsgLen, tSerialMsg *Parsed) 
{
	int			Suffix ;		/* 配列内位置			*/
	int			nRtn ;			/* 関数返却値			*/
	int			Skip ;			/* スキップする幅		*/
	WORD		dig ;
	pUnitLocalInfo	ld = gUnitLocalInfo;	
	pUnitSharedInfo	sd = ld->pSharedUnitInfo;

	nRtn = MLKPARSE_RTN_SUCCEED ;
	Suffix = 3 ;

	/* サム種別を取り出す */
	Parsed->SumTyp = pMsg[Suffix] - '0' ;
	Suffix++ ;
	switch(Parsed->SumTyp){
		case 0 : case 1 :
			break ;
		default :
			nRtn = MLKPARSE_RTN_ILGOPR ;
			goto Exit ;
			break ;
	}

	/* パラメータ１を取り出す (開始アドレス) */
	nRtn = StrToBin_Hex(pMsg + Suffix, 4, &(Parsed->StartAddr)) ;
	if ( nRtn != MLKPARSE_RTN_SUCCEED ){
		if ( nRtn != MLKPARSE_RTN_COMLENERR ){ nRtn = MLKPARSE_RTN_BNDERR ; }
		goto Exit ;
	}
	Suffix += 4 ;

	/* パラメータ２を取り出す (終了アドレス) */
	nRtn = StrToBin_Hex(pMsg + Suffix, 4, &(Parsed->NumOrEnd)) ;	
	if ( nRtn != MLKPARSE_RTN_SUCCEED ){
		if ( nRtn != MLKPARSE_RTN_COMLENERR ){ nRtn = MLKPARSE_RTN_BNDERR ; }
		goto Exit ;
	}
	Suffix += 4 ;

	/* 対象アドレスのチェック */
	if ( ( Parsed->StartAddr < 0 || 0x7fff < Parsed->StartAddr ) ||
	     ( Parsed->NumOrEnd  < 0 || 0x7fff < Parsed->NumOrEnd  ) ){
		nRtn = MLKPARSE_RTN_BNDERR ;
		goto Exit ;
	}

	/* 一個のビットデータを取り出す まだ */
	Parsed->Data = EventData ;  
	dig = Parsed->Data[0] = ChrToHex(pMsg[Suffix]) ;
	if ( dig == 0xfe ){
		nRtn = MLKPARSE_RTN_COMLENERR ;
		goto Exit;
	}
	else if ( dig == 0xffff ){
		nRtn = MLKPARSE_RTN_FMTERR ;
		goto Exit ;
	}
	Suffix += 1 ;

	if ( Parsed->SumTyp == 1 ){
		if ( pMsg[Suffix + 2] != CHR_CR ){
			nRtn = MLKPARSE_RTN_FMTERR ;
			goto Exit ;
		}
	}
	else if ( Parsed->SumTyp == 0 ){
		if ( pMsg[Suffix    ] != CHR_CR ){
			nRtn = MLKPARSE_RTN_FMTERR ;
			goto Exit ;
		}
	}
		
	/* サム値を取り出す */
	if ( Parsed->SumTyp == 1 ){
		nRtn = StrToBin_Hex(pMsg + Suffix, 2, &(Parsed->SumVal)) ;
		if ( nRtn != MLKPARSE_RTN_SUCCEED ){
			if ( nRtn != MLKPARSE_RTN_COMLENERR ){ nRtn = MLKPARSE_RTN_SUMERR ; }
			goto Exit ;
		}
		if ( CalcSum(pMsg, Suffix) != Parsed->SumVal ){
			/* サム値異常 */
			nRtn = MLKPARSE_RTN_SUMERR ;
			goto Exit ;
		}
		Suffix += 2 ;
	}
	else{
		Parsed->SumVal = 0 ;
	}

	Parsed->ETM = pMsg[Suffix] ;

Exit:;
	return nRtn ;
}


/************************************************************/
/*	以下作成系												*/
/************************************************************/
/****************************************************************************/
/*モジュール名称: Mlk_BuildSerialMsg_Response_RM	  						*/
/*モジュール番号: X.X.X 													*/
/*モジュール説明: RMのレスポンス電文を作成する								*/
/*呼 出 し 形 式: #include      <MlkParsing.h>                              */
/*              : int ParseSerialCommand(BYTE *pMsg, tSerialMsg *pMsgCont);	*/
/*--------------------------------------------------------------------------*/
/*引		  数: BYTE       *pMsg,					(i) シリアルからの電文	*/
/*				  tSerialMsg *pMsgCont				(o) コマンドの内容		*/
/*リ タ ー ン 値: int  電文長												*/
/*				:															*/
/*機		  能: RMのレスポンス電文を作成する								*/
/*--------------:-----------------------------------------------------------*/
/*処  理  概  要: (1) 受け取った電文を先頭から精査してコマンドを割り出す	*/
/*				  (2) コマンドによって電文を解析するparser関数を呼び出す	*/
/*				  (3) 各関数の中でtSerialMsg型の構造体にパーシングする		*/
/*				  (*) 各関数の中では電文の先頭から1バイトずつ精査して解析	*/
/*				  (*) 以下のparserが存在する								*/
/*						ParseSerialCommand_RM								*/
/*						ParseSerialCommand_RB								*/
/*						ParseSerialCommand_WM								*/
/*						ParseSerialCommand_WB								*/
/*						ParseSerialCommand_FM								*/
/*						ParseSerialCommand_FB								*/
/*					どの関数も電文とパース結果の受け取り領域を引数とする	*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: 															*/
/***************:************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE  :	V1	: TCC　小野	  :02/05/22:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*	A	 :		: TCC　小野	  :02/06/06:分割送信時のアドレッシング異常対応	*/
/****************************************************************************/
int		Mlk_BuildSerialMsg_Response_RM(
	tSerialMsg *Req,	/* (i) リクエスト電文＋データ		*/
	int Num,			/* (i) 何番目の電文なのか(0オリジン)*/
	BYTE *pMsg)			/* (o) 作成された電文				*/
{
	int			Suffix ;	/* 配列内位置					*/
	int			Len ;		/* データ長さ					*/
	int			cnt ;		/* loop counter					*/
	int			DataFrom ;	/* データ位置のFrom				*/
	int			DataTo ;	/* データ位置のTo				*/
	int			DataNum ;	/* データの個数					*/

	Suffix = 0 ;

	/* 先頭のＥＳＣ */
	pMsg[Suffix++] = CHR_ESC ;

	/* コマンド */
	Len = sizeof(Req->ComTyp) ;
	memcpy(pMsg+Suffix, &(Req->ComTyp), Len) ;
	Suffix += Len ;

	/* パラメータ１：開始アドレス番号(16進数４桁をASCIIで) */
	sprintf(pMsg+Suffix, "%04X", Req->StartAddr + (50 * Num)) ; /*A*/
	Suffix += strlen(pMsg + Suffix) ;

	/* パラメータ２：ワード数(BCD２桁をアスキーコードで) */
	/* 分割送信される場合、引数Numで何番目の電文なのかが知らされる
	   Num番目(実際にはNum+1)の電文には何個のデータを乗っけるかを
	   求める。
	   全データを格納した配列のうち、当該の電文はその配列の
	   どこから(DataFrom)どこまで(DataTo)を載せるのかを求める */
	DataFrom = Num * 50 ;
	DataTo = ( (((Req->NumOrEnd-1)/50+1)) == (Num+1) )			/*A*/
				? DataFrom + ( ( Req->NumOrEnd - 1 ) % 50 ) 	/*A*/
				: DataFrom + 50 - 1 ;							/*A*/
	DataNum = DataTo - DataFrom + 1 ;

	sprintf(pMsg+Suffix, "%02d", DataNum) ;
	Suffix += strlen(pMsg + Suffix) ;

	/* データ:ワードデータ(16進数１～４桁をASCIIで) */
	for ( cnt = DataFrom; cnt <= DataTo; cnt++ ){
		sprintf(pMsg+Suffix, "%X", Req->Data[cnt]) ;
		Suffix += strlen(pMsg + Suffix) ;
		if ( cnt != DataTo ){
			sprintf(pMsg+Suffix, ",") ;
			Suffix += strlen(pMsg + Suffix) ;
		}
	}

	/* サム値 */
	sprintf(pMsg+Suffix, "%02X", CalcSum(pMsg, Suffix) & 0xff) ;
	Suffix += strlen(pMsg + Suffix) ;

	/* 最後 */
	pMsg[Suffix++] = CHR_CR ;

	return Suffix ;
}


/************************************************************/
/* RBのレスポンス電文を作成する								*/
/* 詳細はParseSerialCommandの関数ヘッダ参照				*/
/************************************************************/
int		Mlk_BuildSerialMsg_Response_RB(
	tSerialMsg *Req,	/* (i) リクエスト電文＋データ		*/
	BYTE *pMsg)			/* (o) 作成された電文				*/
{
	int			Suffix ;	/* 配列内位置					*/
	int			Len ;		/* データ長さ					*/
	int			cnt ;		/* loop counter					*/
	unsigned char mask ;
	unsigned char wrk ;

	Suffix = 0 ;

	/* 先頭のＥＳＣ */
	pMsg[Suffix++] = CHR_ESC ;

	/* コマンド */
	Len = sizeof(Req->ComTyp) ;
	memcpy(pMsg+Suffix, &(Req->ComTyp), Len) ;
	Suffix += Len ;

	/* パラメータ１：開始アドレス番号(16進数４桁をASCIIで) */
	sprintf(pMsg+Suffix, "%04X", Req->StartAddr) ;
	Suffix += strlen(pMsg + Suffix) ;

	/* パラメータ２：ビット数(BCD２桁をアスキーコードで) */
	sprintf(pMsg+Suffix, "%02d", Req->NumOrEnd%100) ;			/*	length0の不具合対応	2003.06.02	M.Yamamoto	*/
	Suffix += strlen(pMsg + Suffix) ;

	/* データ:ビットデータ(バイナリ８桁毎にASCIIで) */
	for ( cnt = 0, mask = 0x80, wrk = 0x00; cnt <= Req->NumOrEnd; cnt++ ){
		if ( Req->Data[cnt] ){
			wrk |= mask ;
		}

		mask >>= 1 ;

		if ( mask == 0x00 || (cnt+1) == Req->NumOrEnd ){
			mask = 0x80 ;
			sprintf(pMsg+Suffix, "%02X", wrk & 0xff) ;
			Suffix += strlen(pMsg+Suffix) ;
			wrk = 0x00 ;
		}
	}

	/* サム値 */
	sprintf(pMsg+Suffix, "%02X", CalcSum(pMsg, Suffix) & 0xff) ;
	Suffix += strlen(pMsg + Suffix) ;

	/* 最後 */
	pMsg[Suffix++] = CHR_CR ;

	return Suffix ;
}

/************************************************************/
/* WM WB FM FBのレスポンス電文を作成する					*/
/* 詳細はParseSerialCommandの関数ヘッダ参照				*/
/************************************************************/
#ifdef NB_V1
int		Mlk_BuildSerialMsg_Response_WM_WB_FM_FB(
	tSerialMsg *Req,	/* (i) リクエスト電文＋データ		*/
	BYTE *pMsg)			/* (o) 作成された電文				*/
#else
static int		Mlk_BuildSerialMsg_Response_WM_WB_FM_FB(
	tSerialMsg *Req,	/* (i) リクエスト電文＋データ		*/
	BYTE *pMsg)			/* (o) 作成された電文				*/
#endif
{
	int			Suffix ;	/* 配列内位置					*/
	int			Len ;		/* データ長さ					*/
	int			cnt ;		/* loop counter					*/

	Suffix = 0 ;

	/* 先頭のＥＳＣ */
	pMsg[Suffix++] = CHR_ESC ;

	/* コマンド */
	Len = sizeof(Req->ComTyp) ;
	memcpy(pMsg+Suffix, &(Req->ComTyp), Len) ;
	Suffix += Len ;

	/* データ:"00"固定。正常終了を意味する) */
	sprintf(pMsg+Suffix, "00") ;
	Suffix += strlen(pMsg+Suffix) ;

	/* サム値 */
	sprintf(pMsg+Suffix, "%02X", CalcSum(pMsg, Suffix) & 0xff) ;
	Suffix += strlen(pMsg + Suffix) ;

	/* 最後 */
	pMsg[Suffix++] = CHR_CR ;

	return Suffix ;
}

/************************************************************/
/* WMのレスポンス電文を作成する								*/
/* 詳細はParseSerialCommandの関数ヘッダ参照				*/
/************************************************************/
int		Mlk_BuildSerialMsg_Response_WM(
	tSerialMsg *Req,	/* (i) リクエスト電文＋データ		*/
	BYTE *pMsg)			/* (o) 作成された電文				*/
{
	return Mlk_BuildSerialMsg_Response_WM_WB_FM_FB(Req, pMsg) ;
}

/************************************************************/
/* WBのレスポンス電文を作成する								*/
/* 詳細はParseSerialCommandの関数ヘッダ参照				*/
/************************************************************/
int		Mlk_BuildSerialMsg_Response_WB(
	tSerialMsg *Req,	/* (i) リクエスト電文＋データ		*/
	BYTE *pMsg)			/* (o) 作成された電文				*/
{
	return Mlk_BuildSerialMsg_Response_WM_WB_FM_FB(Req, pMsg) ;
}

/************************************************************/
/* FMのレスポンス電文を作成する								*/
/* 詳細はParseSerialCommandの関数ヘッダ参照				*/
/************************************************************/
int		Mlk_BuildSerialMsg_Response_FM(
	tSerialMsg *Req,	/* (i) リクエスト電文＋データ		*/
	BYTE *pMsg)			/* (o) 作成された電文				*/
{
	return Mlk_BuildSerialMsg_Response_WM_WB_FM_FB(Req, pMsg) ;
}

/************************************************************/
/* FBのレスポンス電文を作成する								*/
/* 詳細はParseSerialCommandの関数ヘッダ参照				*/
/************************************************************/
int		Mlk_BuildSerialMsg_Response_FB(
	tSerialMsg *Req,	/* (i) リクエスト電文＋データ		*/
	BYTE *pMsg)			/* (o) 作成された電文				*/
{
	return Mlk_BuildSerialMsg_Response_WM_WB_FM_FB(Req, pMsg) ;
}


/************************************************************/
/* 以下通知系												*/
/************************************************************/

/************************************************************/
/* SM電文を作成する											*/
/* 詳細はMlk_BuildSerialMsg_Passingの関数ヘッダ参照			*/
/************************************************************/
/***************:************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE  :	V1	: TCC　小野	  :02/05/22:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/* A     :      : TCC　小野	  :02/06/05:SB・SM電文分割送信対応				*/
/*-------:------:-------------:--------:------------------------------------*/
/* *B*   :      : OSK　大貫	  :02/06/21:0～通知開始アドレス-1はRUNへの		*/
/*		 :		:			  :		   :エラー通知をしない					*/
/*-------:------:-------------:--------:------------------------------------*/
/* *DL*  :		: OSK　山本	  :03/08/28:アドレス範囲外をエラーレスとしない。*/
/****************************************************************************/
static int	Mlk_BuildSerialMsg_SM(BYTE *RecvFins_data, tFinsMsg *SendFins
	, int FrmNum, int *NumberOfFrms) /*A*/
{
	int			Suffix ;	/* 配列内位置					*/
	int			Len ;		/* データ長さ					*/
	int			cnt ;		/* loop counter					*/
	int			ctr ;		/* loop counter					*/
	WORD		num ;		/* 要素数						*/
	WORD		wrk ;		/* ワーク領域					*/
	WORD		adr ;
	WORD		wid ;
	WORD		ep ;		/* 当該電文のデータ件数			*/	/*A*/
	pUnitLocalInfo	ld = gUnitLocalInfo;	
	pUnitSharedInfo	sd = ld->pSharedUnitInfo;


	Suffix = 0 ;

	/* 先頭のＥＳＣ */
	SendFins->data[Suffix++] = CHR_ESC ;

	/* コマンド */
	SendFins->data[Suffix++] = 'S' ;
	SendFins->data[Suffix++] = 'M' ;
	SendFins->data[Suffix]   = '\0' ;

	/* アドレス */
	adr = ((WORD)RecvFins_data[3] << 8) | RecvFins_data[4] ;
	wid = ((WORD)RecvFins_data[6] << 8) | RecvFins_data[7] ;
	if (((0 <= adr) && (adr < sd->SWNotify)) &&						/*B*/
		((0 <= (adr+wid-1)) && ((adr+wid-1) < sd->SWNotify))) {		/*B*/
		return MLKPARSE_RTN_BNDERR ;								/*B*/
	}																/*B*/
	else if ((adr < 0) || (32767 < adr) ||							/*B*/
			 ((adr+wid-1) < 0) || (32767 < (adr+wid-1))) {			/*B*/
		/*DL*//* デバイスライブラリで扱うため、エラーとしない 2003.8.28 */
		/*DL*//*Mlk_send0801(ERRTYPE0801_INVADDR, 0x02, (BYTE *)RecvFins_data+3) ;*/ 
		return MLKPARSE_RTN_BNDERR ;
	}
	sprintf(SendFins->data+Suffix, "%04X", adr & 0xffff) ;
	Suffix += strlen(SendFins->data+Suffix) ;

	/* 要素数 */
	num = (WORD)RecvFins_data[6] << 4 | (WORD)RecvFins_data[7] ;
	*NumberOfFrms = ((num - 1) / 50) + 1 ;				/*A*/
	ep = ((FrmNum+1) == *NumberOfFrms ) ? num - 50 * FrmNum : 50 ;
	sprintf(SendFins->data+Suffix, "%02X", ep & 0xff) ;
	Suffix += strlen(SendFins->data+Suffix) ;

	/* データ:ワードデータ(16進数１～４桁をASCIIで) */
	for ( ctr = 0, cnt = 8; ctr < ep; ctr++, cnt += 2 ){
		wrk = (WORD)RecvFins_data[cnt+FrmNum*50] << 8 | (WORD)RecvFins_data[cnt+1+FrmNum*50] ;
		sprintf(SendFins->data+Suffix, "%X", wrk & 0xffff) ;
		Suffix += strlen(SendFins->data + Suffix) ;
		if ( (ctr+1) != ep ){
			sprintf(SendFins->data+Suffix, ",") ;
			Suffix += strlen(SendFins->data + Suffix) ;
		}
	}

	/* サム値 */
	sprintf(SendFins->data+Suffix, "%02X", CalcSum(SendFins->data, Suffix) & 0xff) ;
	Suffix += strlen(SendFins->data + Suffix) ;

	/* 最後 */
	SendFins->data[Suffix++] = CHR_CR ;

	SendFins->dataSize = Suffix ;

	return MLKPARSE_RTN_SUCCEED ;
}


/************************************************************/
/* SB電文を作成する											*/
/* 詳細はMlk_BuildSerialMsg_Passingの関数ヘッダ参照			*/
/************************************************************/
/***************:************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE  :	V1	: TCC　小野	  :02/05/22:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/* A     :      : TCC　小野	  :02/06/05:SB・SM電文分割送信対応				*/
/*-------:------:-------------:--------:------------------------------------*/
/* B     :		: TCC　小野	  :02/06/05:電文書式対応誤り					*/
/*-------:------:-------------:--------:------------------------------------*/
/* *C*   :      : OSK　大貫	  :02/06/21:0～通知開始アドレス-1はRUNへの		*/
/*		 :		:			  :		   :エラー通知をしない					*/
/*-------:------:-------------:--------:------------------------------------*/
/* *DL*  :		: OSK　山本	  :03/08/28:アドレス範囲外をエラーレスとしない。*/
/****************************************************************************/
static int	Mlk_BuildSerialMsg_SB(BYTE *RecvFins_data, tFinsMsg *SendFins,
 int FrmNum, int *NumberOfFrms) /*A*/
{
	int			Suffix ;	/* 配列内位置					*/
	int			Len ;		/* データ長さ					*/
	int			cnt ;		/* loop counter					*/
	int			ctr ;		/* loop counter					*/
	WORD		num ;		/* 要素数						*/
	WORD		wrk ;		/* ワーク領域					*/
	WORD		adr ;		/* address						*/
	pUnitLocalInfo	ld = gUnitLocalInfo;	
	pUnitSharedInfo	sd = ld->pSharedUnitInfo;

	Suffix = 0 ;

	/* 先頭のＥＳＣ */
	SendFins->data[Suffix++] = CHR_ESC ;

	/* コマンド */
	SendFins->data[Suffix++] = 'S' ;
	SendFins->data[Suffix++] = 'B' ;
	SendFins->data[Suffix]   = '\0' ;

	/* 要素数を求めるだけ先に求めておく */
	*NumberOfFrms = (WORD)RecvFins_data[2] << 8 | (WORD)RecvFins_data[3] ;	/*A*//*B*/

	/* アドレス */
	adr = (((WORD)RecvFins_data[7+FrmNum*6] << 8) | RecvFins_data[8+FrmNum*6]) * 16 + RecvFins_data[9+FrmNum*6] ;
	if ((0 <= adr) && (adr < sd->SBNotify)) {		/*C*/
		return MLKPARSE_RTN_BNDERR ;				/*C*/
	}												/*C*/
	else if ((adr < 0) || (32767 < adr)) {			/*C*/
		/* アドレス異常 */
		/*DL*//* デバイスライブラリで扱うため、エラーとしない 2003.8.28 */
		/*DL*//* Mlk_send0801(ERRTYPE0801_INVADDR, 0x00, (BYTE *)RecvFins_data+7) ;	*/
		return MLKPARSE_RTN_BNDERR ;
	}

	sprintf(SendFins->data+Suffix, "%04X", adr & 0xffff) ;
	Suffix += strlen(SendFins->data+Suffix) ;

	/* 要素数 */
	sprintf(SendFins->data+Suffix, "%02X", 0x01) ;							/*B*/
	Suffix += strlen(SendFins->data+Suffix) ;


	/* データ:ビットデータ */
	switch( ((WORD)RecvFins_data[4+6*FrmNum] << 8 | (WORD)RecvFins_data[5+6*FrmNum]) ){
	case 0x4000 :	/* 強制リセット */
		SendFins->data[Suffix++] = '0' ;
		break ;
	case 0x4001 :	/* 強制セット */
		SendFins->data[Suffix++] = '1' ;
		break ;
	default:
		return -1 ;
		break ;
	}

	/* サム値 */
	sprintf(SendFins->data+Suffix, "%02X", CalcSum(SendFins->data, Suffix) & 0xff) ;
	Suffix += strlen(SendFins->data + Suffix) ;

	/* 最後 */
	SendFins->data[Suffix++] = CHR_CR ;

	SendFins->dataSize = Suffix ;

	return MLKPARSE_RTN_SUCCEED ;
}

/****************************************************************************/
/*モジュール名称: Mlk_BuildSerialMsg_Passing	  							*/
/*モジュール番号: X.X.X 													*/
/*モジュール説明: 0102または2310の通過電文を作成する						*/
/*呼 出 し 形 式: #include      <MlkParsing.h>                              */
/*              : int Mlk_BuildSerialMsg_Passing(BYTE *RecvFins_data,		*/
/*										 tFinsMsg	*SendFins) ;			*/
/*--------------------------------------------------------------------------*/
/*引		  数: BYTE      *RecvFins_data   0102or2301電文					*/
/*                tFinsMsg	*SendFins		 通過電文を入れる領域			*/
/*												(電文とその長さ)			*/
/*リ タ ー ン 値: int  MLKPARSE_RTN_SUCCEED			正常終了				*/
/*					   MLKPARSE_RTN_SUCCEED以外		異常終了				*/
/*				:															*/
/*機		  能: 0102または2310の通過電文を作成する						*/
/*--------------:-----------------------------------------------------------*/
/*処  理  概  要: (1) 受け取った電文から種別を判読してparserを呼び出す		*/
/*				  (*) 以下のparserが存在する								*/
/*						Mlk_BuildSerialMsg_SM								*/
/*						Mlk_BuildSerialMsg_SB								*/
/*					どの関数も電文とパース結果の受け取り領域を引数とする	*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: 															*/
/***************:************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE  :	V1	: TCC　小野	  :02/05/22:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/* A     :      : TCC　小野	  :02/06/05:SB・SM電文分割送信対応				*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
int		Mlk_BuildSerialMsg_Passing(
	BYTE *RecvFins_data,		/* (i) 0102or2301電文		*/
	tFinsMsg	*SendFins,		/* (i) 送信バッファ			*/
	int			FrmNum,			/* (i) フレーム番号			*/			/*A*/
	int			*NumberOfFrms	/* (o) 全フレーム数			*/			/*A*/
)
{
	if      ( RecvFins_data[0] == 0x01 && RecvFins_data[1] == 0x02 ){
		return Mlk_BuildSerialMsg_SM(RecvFins_data, SendFins, FrmNum, NumberOfFrms) ;			/*A*/
	}
	else if ( RecvFins_data[0] == 0x23 && RecvFins_data[1] == 0x01 ){
		return Mlk_BuildSerialMsg_SB(RecvFins_data, SendFins, FrmNum, NumberOfFrms) ;			/*A*/
	}
	else {
		return MLKPARSE_RTN_IGNORE ;
	}
}

/************************************************************/
/* 以下対シリアルエラー通知									*/
/************************************************************/
/****************************************************************************/
/*モジュール名称: Mlk_SendErrorMessageToHost	  							*/
/*モジュール番号: X.X.X 													*/
/*モジュール説明: ホストに送るエラー電文を作成して送信する					*/
/*呼 出 し 形 式: #include      <MlkParsing.h>                              */
/*              : int Mlk_SendErrorMessageToHost(int ErrorCode) ;			*/
/*--------------------------------------------------------------------------*/
/*引		  数: int   ErrorCode            エラー理由						*/
/*リ タ ー ン 値: BOOL  TRUE          		正常終了						*/
/*						FALSE				異常終了						*/
/*				:															*/
/*機		  能: ホストに送るエラー電文を作成して送信する					*/
/*--------------:-----------------------------------------------------------*/
/*処  理  概  要: (1) 指示されたエラーコードに従って異常通知電文を作成		*/
/*				  (2) 3225電文にして送出する								*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: 															*/
/***************:************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE  :	V1	: TCC　小野	  :02/05/22:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
BOOL	Mlk_SendErrorMessageToHost(
	int	ErrorCode				/* 送信バッファ				*/
)
{
	char	Msg[16] ;				/* メッセージ電文		*/

	Msg[0] = CHR_ESC ;				/* 最初のESC			*/
	Msg[1] = 'E' ; Msg[2] = 'R' ;	/* コマンド("ER"固定)	*/

									/* データ部				*/
	switch(ErrorCode){
	case MLKPARSE_RTN_ILGCOM :		/* 不正コマンド		*/
		Msg[3] = '0' ;
		Msg[4] = '1' ;
		break ;
	case MLKPARSE_RTN_COMLENERR :	/* コマンドフレームが短い	*/
		Msg[3] = '0' ;
		Msg[4] = '2' ;
		break ;
	case MLKPARSE_RTN_BNDERR :		/* パラメータ部の設定異常	*/
		Msg[3] = '0' ;
		Msg[4] = '3' ;
		break ;
	case MLKPARSE_RTN_ILGOPR :		/* チェックサム情報の設定異常	*/
		Msg[3] = '0' ;
		Msg[4] = '4' ;
		break ;
	case MLKPARSE_RTN_SUMERR :		/* サム値の設定異常	*/
		Msg[3] = '1' ;
		Msg[4] = '0' ;
		break ;
	case MLKPARSE_RTN_TIMEOUT :		/* 受信タイムアウト	*/
		Msg[3] = '1' ;
		Msg[4] = '2' ;
		break ;
	case MLKPARSE_RTN_FMTERR :		/* データ部の設定異常	*/
		Msg[3] = '0' ;
		Msg[4] = '5' ;
		break ;
	}
	sprintf(Msg+5, "%02X", CalcSum(Msg, 5) & 0xff) ;

	Msg[7] = CHR_CR ;				/* CR					*/

	return Mlk_send3225(Msg, (DWORD)8) ;
}

#ifdef NB_V1
/************************************************************/
/*	以下作成系												*/
/************************************************************/
int		Mlk_BuildSerialMsg_Response_Word(
	tSerialMsg *Req,	/* (i) リクエスト電文＋データ		*/
	int Num,			/* (i) 何番目の電文なのか(0オリジン)*/
	BYTE *pMsg)			/* (o) 作成された電文				*/
{
	int			Suffix ;	/* 配列内位置					*/
	int			cnt ;		/* loop counter					*/
	int			DataFrom ;	/* データ位置のFrom				*/
	int			DataTo ;	/* データ位置のTo				*/
	int			DataNum ;	/* データの個数					*/

	/* 先頭のＥＳＣ */
	pMsg[0] = CHR_ESC ;

	/* コマンド */
	swab(&(Req->ComTyp), pMsg+1, 2) ;

	/* パラメータ１：開始アドレス番号(16進数４桁をASCIIで) */
	sprintf((char*)pMsg+3, "%04X", Req->StartAddr + (50 * Num)) ; /*A*/

	/* パラメータ２：ワード数(BCD２桁をアスキーコードで) */
	/* 分割送信される場合、引数Numで何番目の電文なのかが知らされる
	   Num番目(実際にはNum+1)の電文には何個のデータを乗っけるかを
	   求める。
	   全データを格納した配列のうち、当該の電文はその配列の
	   どこから(DataFrom)どこまで(DataTo)を載せるのかを求める */
	DataFrom = Num * 50 ;
	DataTo = ( (((Req->NumOrEnd-1)/50+1)) == (Num+1) )			/*A*/
				? DataFrom + ( ( Req->NumOrEnd - 1 ) % 50 ) 	/*A*/
				: DataFrom + 50 - 1 ;							/*A*/
	DataNum = DataTo - DataFrom + 1 ;

	sprintf((char*)pMsg+7, "%02d", DataNum) ;
	Suffix = 9 ;

	/* データ:ワードデータ(16進数１〜４桁をASCIIで) */
	for ( cnt = DataFrom; cnt <= DataTo; cnt++ ){
		sprintf((char*)pMsg+Suffix, "%X", Req->Data[cnt]) ;
		Suffix += strlen((char*)pMsg + Suffix) ;
		if ( cnt != DataTo ){
			sprintf((char*)pMsg+Suffix, ",") ;
			Suffix += strlen((char*)pMsg + Suffix) ;
		}
	}

	/* サム値 */
	sprintf((char*)pMsg+Suffix, "%02X", CalcSum(pMsg, Suffix) & 0xff) ;
	Suffix += strlen((char*)pMsg + Suffix) ;

	/* 最後 */
	pMsg[Suffix++] = CHR_CR ;

	return Suffix ;
}

int		Mlk_BuildSerialMsg_Response_Bit(
	tSerialMsg *Req,	/* (i) リクエスト電文＋データ		*/
	BYTE *pMsg)			/* (o) 作成された電文				*/
{
	int			Suffix;		/* 配列内位置					*/
	int			cnt ;		/* loop counter					*/
	unsigned char mask ;
	unsigned char wrk ;

	/* 先頭のＥＳＣ */
	pMsg[0] = CHR_ESC ;

	/* コマンド */
	swab(&(Req->ComTyp), pMsg+1, 2) ;

	/* パラメータ１：開始アドレス番号(16進数４桁をASCIIで) */
	sprintf((char*)pMsg+3, "%04X", Req->StartAddr) ;

	/* パラメータ２：ビット数(BCD２桁をアスキーコードで) */
	sprintf((char*)pMsg+7, "%02d", Req->NumOrEnd%100) ;			/*	length0の不具合対応	2003.06.02	M.Yamamoto	*/
	Suffix = 9 ;

	/* データ:ビットデータ(バイナリ８桁毎にASCIIで) */
	for ( cnt = 0, mask = 0x80, wrk = 0x00; cnt <= Req->NumOrEnd; cnt++ ){
		if ( Req->Data[cnt] ){
			wrk |= mask ;
		}

		mask >>= 1 ;

		if ( mask == 0x00 || (cnt+1) == Req->NumOrEnd ){
			mask = 0x80 ;
			sprintf((char*)pMsg+Suffix, "%02X", wrk & 0xff) ;
			Suffix += strlen((char*)pMsg+Suffix) ;
			wrk = 0x00 ;
		}
	}

	/* サム値 */
	sprintf((char*)pMsg+Suffix, "%02X", CalcSum(pMsg, Suffix) & 0xff) ;
	Suffix += strlen((char*)pMsg + Suffix) ;

	/* 最後 */
	pMsg[Suffix++] = CHR_CR ;

	return Suffix ;
}


#endif
