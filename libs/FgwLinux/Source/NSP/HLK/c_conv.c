/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999
 *		All Rights Reserved
 *-----------------------------------------------------*/
#include <stdio.h>
#include <string.h>
#include <sys/types.h>

#include <finspdu.h>
#include <FinsResp.h>

#include "HlkUnit.h"
#include "NspCommon.h"
#include "HlkCommon.h"
#include "c_conv.h"
#include "errmsg.h"


//#define		DEBUG_HLK_FINSCMD
//#define		DEBUG_HLK_FINSRSP
//#define		DEBUG_HLK_RUT

#define			DBG_PRINTF	printf

#define	BINtoASC(x)		(((x) < 0x0a)?((x) | '0'):((x)-0x0a+'A'))
#define	ASCtoBIN(x,y)	( ( ( ((x) < 'A') ? ((x) & 0x0f) : ((x)-'A'+0x0a) ) << 4) | \
						  ( ((y) < 'A') ? ((y) & 0x0f) : ((y)-'A'+0x0a) ) )


static DWORD C_FINStoSerial0101(pFinsMsg pComFins);
static DWORD C_FINStoSerial0102(pFinsMsg pComFins);
static DWORD C_FINStoSerial0104(pFinsMsg pComFins);
static DWORD C_FINStoSerial0110(pFinsMsg pComFins);
static DWORD C_FINStoSerial0111(pFinsMsg pComFins);
static DWORD C_FINStoSerial0401(pFinsMsg pComFins);
static DWORD C_FINStoSerial0402(pFinsMsg pComFins);
static DWORD C_FINStoSerial0501(pFinsMsg pComFins);
static DWORD C_FINStoSerial0601(pFinsMsg pComFins);
static DWORD C_FINStoSerial0801(pFinsMsg pComFins);
static DWORD C_FINStoSerial0B01(pFinsMsg pComFins);
static DWORD C_FINStoSerial2301(pFinsMsg pComFins);
static DWORD C_FINStoSerial2302(pFinsMsg pComFins);

static DWORD C_SerialtoFINS0101(pFinsMsg pComFins, int FrameIndex);
static DWORD C_SerialtoFINS0104(pFinsMsg pComFins, int FrameIndex);
static DWORD C_SerialtoFINS0110(pFinsMsg pComFins, int FrameIndex);
static DWORD C_SerialtoFINS0111(pFinsMsg pComFins, int FrameIndex);
static DWORD C_SerialtoFINS0501(pFinsMsg pComFins, int FrameIndex);
static DWORD C_SerialtoFINS0601(pFinsMsg pComFins, int FrameIndex);
static DWORD C_SerialtoFINS0801(pFinsMsg pComFins, int FrameIndex);
EXPORT DWORD C_SerialtoFINS2301(void);
static DWORD C_SerialtoFINSXXXX(pFinsMsg pComFins, int FrameIndex);


/* 0501:機種名一覧 {機種コード, 機種名}					*/
/*          "1234567890123456789012345678901234567890"	*/
typedef struct {
	char* codedType;
	char* decodedTypeName;
} tTypeCodeInfo, *pTypeCodeInfo;

static tTypeCodeInfo gTypeCodeArray[] = {
	{ "01", "C250                                    " },
	{ "02", "C500                                    " },
	{ "03", "C120/C50                                " },
	{ "09", "C250F                                   " },
	{ "0A", "C500F                                   " },
	{ "0B", "C120F                                   " },
	{ "0E", "C2000                                   " },
	{ "10", "C1000H                                  " },
	{ "11", "C2000H/CQM1/CPM1/CPM1A/SRM1             " },
	{ "12", "C20H/C28H/C40H/C200H/C200HS/C200HX/HG/HE" },
	{ "13", "C1000HF                                 " },
	{ "22", "CV2000                                  " },
	{ "21", "CV1000                                  " },
	{ "20", "CV500                                   " },
	{ "42", "CVM1-CPU21                              " },
	{ "41", "CVM1-CPU11                              " },
	{ "40", "CVM1-CPU01                              " },
	{ "30", "CS1                                     " },
	{ NULL, "SYSMAC WAY PLC-                         " }
};

typedef struct _SaveQQTable {
	int				qqCount;
	tFinsPduVarInfo	qqTable[128];
} tSaveQQTable, *pSaveQQTable;

static tSaveQQTable gSaveQQTable[sGOKIID_MAX_NUM];
static int			idx2301;			/* 2301コマンドで多チャネル同時通知する場合の実行位置カウンタ */
static int			idx2301bk;			/* 2301コマンドで多チャネル同時通知する場合の実行位置カウンタ(リトライ時用) */

pSwayVarCnvRec		gInfo;
WORD				gInfoRecs;

/*************************************************************
 *	４桁１０進数文字列を指定アドレスに書き込む
 *------------------------------------------------------------
 *	戻り値 : なし
 **************************************************************/
void putDec2( BYTE *ptr, WORD vol){
	WORD	tmp;

	tmp = vol % 10; ptr[1] = 0x30 | tmp; vol /= 10;
	tmp = vol % 10; ptr[0] = 0x30 | tmp;
}


/*************************************************************
 *	４桁１０進数文字列を指定アドレスに書き込む
 *------------------------------------------------------------
 *	戻り値 : なし
 **************************************************************/
void putDec4( BYTE *ptr, WORD vol){
	WORD	tmp;

	tmp = vol % 10; ptr[3] = 0x30 | tmp; vol /= 10;
	tmp = vol % 10; ptr[2] = 0x30 | tmp; vol /= 10;
	tmp = vol % 10; ptr[1] = 0x30 | tmp; vol /= 10;
	tmp = vol % 10; ptr[0] = 0x30 | tmp;
}


/*************************************************************
 *	２桁１６進数文字列を指定アドレスに書き込む
 *------------------------------------------------------------
 *	戻り値 : なし
 **************************************************************/
void putHex2( BYTE *ptr, WORD vol){
	WORD	tmp;

	tmp = vol & 0xF; tmp += (tmp > 9) ? 0x37 : 0x30; ptr[1] = tmp;  vol >>= 4;
	tmp = vol & 0xF; tmp += (tmp > 9) ? 0x37 : 0x30; ptr[0] = tmp;
}


static int getDec2(const BYTE *src)
{
	return (src[0]-'0')*10 + src[1]-'0';
}


#define getHex1(a)	(('0'<=(a))&&((a)<='9'))?(a&0xF):(('A'<=(a))&&((a)<='F'))?(9+(a&0xF)):1234;

/*************************************************************
 *	２桁１６進数文字列を指定アドレスから読み出す
 *	１６進数文字のＡ〜Ｆは大文字である必要がある
 *------------------------------------------------------------
 *	戻り値 : 読み出した１６進数
 **************************************************************/
WORD getHex2( BYTE *ptr ){
	WORD	t0;
	WORD	t1;
	BYTE	c;

	c = ptr[0]; t0 = getHex1(c); if ( t0 > 255 ){ return t0; }
	c = ptr[1]; t1 = getHex1(c); if ( t1 > 255 ){ return t1; }
	t1 |= (t0 * 0x10);
	return t1;
}


/*************************************************************
 *	４桁１６進数文字列を指定アドレスから読み出す
 *	１６進数文字のＡ〜Ｆは大文字である必要がある
 *------------------------------------------------------------
 *	戻り値 : 読み出した１６進数
 **************************************************************/
WORD getHex4( BYTE *ptr ){
	WORD	t0;
	WORD	t1;
	WORD	t2;
	WORD	t3;
	BYTE	c;

	c = ptr[0];	t0 = getHex1(c); if ( t0 > 255 ){ return t0; }
	c = ptr[1]; t1 = getHex1(c); if ( t1 > 255 ){ return t1; }
	c = ptr[2];	t2 = getHex1(c); if ( t2 > 255 ){ return t2; }
	c = ptr[3]; t3 = getHex1(c); if ( t3 > 255 ){ return t3; }
	t3 |= (t0 * 0x1000);
	t3 |= (t1 * 0x100);
	t3 |= (t2 * 0x10);
	return t3;
}


/*************************************************************
 *	C/FA終了コードをFINS終了コードに変換する。
 *------------------------------------------------------------
 *	戻り値 : FINS終了コード
 **************************************************************/
EXPORT DWORD  HLK_SerialtoFinsEndCode(
	BYTE *pSerialEnd,	/* SYSWAY/SYSWAY-CVの終了コード	*/
	BYTE *pFinsEnd		/* FINSの終了コード				*/
	)
{
	WORD	nErrCode;	/* SYSWAY/SYSWAY-CVの終了コード */
	BYTE	byMRES;		/* FINSのMRES */
	BYTE	bySRES;		/* FINSのSRES */

	nErrCode = getHex2( pSerialEnd );

	/* 終了コード変換処理 */
	switch(nErrCode) {
	case 0x00:	byMRES = MRES_OK;			bySRES = SRES_OK;				break;
	case 0x01:	byMRES = MRES_NO_MATCH;		bySRES = SRES_DIFF_MODE4;		break;
	case 0x02:	byMRES = MRES_NO_MATCH;		bySRES = SRES_DIFF_MODE3;		break;
	case 0x04:	byMRES = MRES_PARA_ERR;		bySRES = SRES_ADDR_RANGE_ERR;	break;
	case 0x0B:	byMRES = MRES_NO_MATCH;		bySRES = SRES_DIFF_MODE1;		break;
	case 0x0C:	byMRES = MRES_NO_MATCH;		bySRES = SRES_DIFF_MODE2;		break;
	case 0x10:	byMRES = MRES_CTRL_ERR;		bySRES = SRES_COM_CTRL_ERR;		break;
	case 0x11:	byMRES = MRES_CTRL_ERR;		bySRES = SRES_COM_CTRL_ERR;		break;
	case 0x12:	byMRES = MRES_CTRL_ERR;		bySRES = SRES_COM_CTRL_ERR;		break;
	case 0x13:	byMRES = MRES_CTRL_ERR;		bySRES = SRES_COM_CTRL_ERR;		break;
	case 0x14:	byMRES = MRES_FORM_ERR;		bySRES = SRES_FORM_ERR;			break;
	case 0x15:	byMRES = MRES_PARA_ERR;		bySRES = SRES_START_ADDR_ERR;	break;
	case 0x18:	byMRES = MRES_FORM_ERR;		bySRES = SRES_COM_LEN_OVER;		break;
	case 0x19:	byMRES = MRES_UNIT_ERR;		bySRES = SRES_MEM_ERR;			break;
	case 0x20:	byMRES = MRES_UNIT_ERR;		bySRES = SRES_IO_SET_ERR;		break;
	case 0x23:	byMRES = MRES_DIS_WRITE;	bySRES = SRES_PROTECT;			break;
	case 0xA0:	byMRES = MRES_OTHER_ERR;	bySRES = SRES_ROUTE_ERR;		break;
	case 0xA1:	byMRES = MRES_OTHER_ERR;	bySRES = SRES_ROUTE_ERR;		break;
	case 0xA2:	byMRES = MRES_OTHER_ERR;	bySRES = SRES_ROUTE_ERR;		break;
	case 0xA3:	byMRES = MRES_OTHER_ERR;	bySRES = SRES_ROUTE_ERR;		break;
	case 0xA4:	byMRES = MRES_OTHER_ERR;	bySRES = SRES_ROUTE_ERR;		break;
	case 0xA5:	byMRES = MRES_OTHER_ERR;	bySRES = SRES_ROUTE_ERR;		break;
	case 0xA8:	byMRES = MRES_OTHER_ERR;	bySRES = SRES_ROUTE_ERR;		break;
	default:	byMRES = MRES_CTRL_ERR;		bySRES = SRES_COM_CTRL_ERR;		break;
	}
	*pFinsEnd++ = byMRES;
	*pFinsEnd++ = bySRES;
	return mMakeFinishCode(byMRES, bySRES);
}

/*************************************************************
 *	QQテーブル内容を初期化する。
 *------------------------------------------------------------
 *	戻り値 : なし
 **************************************************************/
static void ClearQQTable(
	int area,
	int goki
	)
{
	if ( area == cNODE_QQTABLE_CLEAR ) {
		memset( &gSaveQQTable[goki], 0, sizeof( tSaveQQTable ) );
	} else if ( area == cALL_QQTABLE_CLEAR ) {
		memset( &gSaveQQTable[0], 0, sizeof( tSaveQQTable ) * sGOKIID_MAX_NUM );
	}
}

/*************************************************************
 *	QQテーブル内容を保存する。
 *------------------------------------------------------------
 *	戻り値 : なし
 **************************************************************/
static void BackupQQTable(
	int goki,
	pFinsPduVarInfo pTableData,
	int TableCount
	)
{
	int		i;

	for(i = 0; i < TableCount; i++){
		gSaveQQTable[goki].qqTable[i] = *pTableData++;
	}
	gSaveQQTable[goki].qqCount = TableCount;
}

/*************************************************************
 *	変数種別に応じたコマンドをセットする。
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外(FINSのエラーレスポンス値)
 **************************************************************/
static DWORD C_MakeCmndFromFile(
	WORD			rwType,		/* Read:READ_VARIABLE or Write:WRITE_VARIABLE*/
	pFinsVariable	pParam		/* FINS変数読出/変数書込のパラメータ情報(変数種別,開始アドレス,要素数)	*/
	)
{
	pSwayVarCnvRec		pSyswayVar;			/*   Cモードパラメータ		*/
	BYTE*		pData;						/* Cモードコマンドバッファのポインタ	*/
	WORD		wFinsOffset;				/*     オフセット			*/
	WORD		wParamOffset;				/*     オフセット			*/
	WORD		wParamSize;					/*     サイズ				*/
	WORD		wSectionCnt;				/* セクション検索用カウンタ */
	BOOL		bStartAddress = FALSE;		/* 開始アドレス範囲外判定用フラグ */
	BOOL		bTypeMatch = FALSE;			/* 変数種別判定用フラグ		*/
	BYTE		bFinsTyp;

	bFinsTyp     = pParam->var.type;
	wParamOffset = GETCHANNEL(pParam->var.offset);
	wParamSize   = GETCHANNEL(pParam->factor);

	for ( wSectionCnt = 0; wSectionCnt < gInfoRecs; wSectionCnt++ ) {
		/* 変数種別の確認 */
		if ( bFinsTyp == gInfo[wSectionCnt].finsTyp ) {
			WORD	wFinsSize;

			bTypeMatch = TRUE;
			wFinsOffset = gInfo[wSectionCnt].finsOfs;
			wFinsSize   = gInfo[wSectionCnt].finsFct;

			/* 開始アドレスチェック */
			if ( (wFinsOffset <= wParamOffset) && (wParamOffset < ( wFinsOffset + wFinsSize ) ) ) {
				/* 終了アドレスチェック */
				WORD	wAddr = wParamOffset + wParamSize;
				if ( ( wAddr <  wFinsOffset ) || ( wAddr > ( wFinsOffset + wFinsSize ) ) ) {
					return	mMakeFinishCode( MRES_PARA_ERR, SRES_ADDR_RANGE_ERR );	/* 0x1104	*/
				}
				bStartAddress = TRUE;
				break;
			}
		}
	}

	if ( bTypeMatch == FALSE ){		/* 変数種別なし */
		DBG_PRINT("C_MakeCmndFromFile:not matched\n");
		return	mMakeFinishCode( MRES_PARA_ERR, SRES_NO_KIND );	/* 0x1101	*/
	}

	if ( bStartAddress == FALSE ){	/* 開始アドレス範囲外 */
		return	mMakeFinishCode( MRES_PARA_ERR, SRES_START_ADDR_ERR );	/* 0x1103	*/
	}

	/* 最大サイズチェック */
	if ( wParamSize > CMDLEN010X_MAX ) {	/* check parameter size		*/
		return	mMakeFinishCode( MRES_OTHER_ERR, SRES_ADDR_OVERLAP );		/* 0x0206	*/
	}

	pSyswayVar = &gInfo[wSectionCnt];
	pData = ComResBuf.serialCommand.msg + sizeof(tHlkHead);

	/* ヘッダコードの格納 */
	if ( rwType == READ_VARIABLE ) {
		pHlkHead	pHead = (pHlkHead)ComResBuf.serialCommand.msg; 	/* Cモードコマンドバッファ(ヘッダ部)	*/
		/* ヘッダコードの格納(RR,RL,RH,RJ...) */
		pHead->HEAD[0] = pSyswayVar->hlkRW[0];
		pHead->HEAD[1] = pSyswayVar->hlkRW[1];
		/* ヘッダコードの格納(REのみ) */
		if ( pSyswayVar->hlkRW[2] ) {		/* EM指定時のバンク位置 */
			*pData++ = pSyswayVar->hlkRW[2];
			if ( pSyswayVar->hlkRW[3] ) {
				*pData++ = pSyswayVar->hlkRW[3];
			}
		}
	} else {
		pHlkHead	pHead = (pHlkHead)ComResBuf.serialCommand.msg; 	/* Cモードコマンドバッファ(ヘッダ部)	*/
		/* ヘッダコードの格納(WR,WL,WH,WJ...) */
		pHead->HEAD[0] = pSyswayVar->hlkWW[0];
		pHead->HEAD[1] = pSyswayVar->hlkWW[1];
		/* ヘッダコードの格納(WEのみ) */
		if ( pSyswayVar->hlkWW[2] ) {		/* EM指定時のバンク位置 */
			*pData++ = pSyswayVar->hlkWW[2];
			if ( pSyswayVar->hlkWW[3] ) {
				*pData++ = pSyswayVar->hlkWW[3];
			}
		}
	}

	/* 読出開始チャネルの格納 */
	{
		WORD	wAddr = wParamOffset - wFinsOffset + pSyswayVar->hlkOfs;
		if ( wAddr > HLK_PARA_CHANNEL_MAX ){
			return mMakeFinishCode( MRES_PARA_ERR, SRES_START_ADDR_ERR );	/* 0x1103	*/
		}
		putDec4( pData, wAddr );
	}
	pData += 4;

	/* 読出チャネル数の格納 */
	if ( wParamSize > HLK_PARA_SIZE_MAX ){
		return mMakeFinishCode( MRES_PARA_ERR, SRES_ADDR_RANGE_ERR );	/* 0x1104	*/
	}
	if ( rwType == READ_VARIABLE ) {	/* READ	*/
		putDec4( pData, wParamSize );
		pData += 4;
	}

	/* メッセージ長の格納(FCS, ターミネータを除く */
	ComResBuf.serialCommand.msgLen = pData - ComResBuf.serialCommand.msg;

	return 0;
}


/*************************************************************
 *	変数種別・アドレスに応じたQQテーブル内容をセットする。
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外(FINSのエラーレスポンス値)
 **************************************************************/
static DWORD C_MakeQQTableFromFile(
	pFinsPduVarInfo	pParam,		/* 変数エリアの複合読出のパラメータ情報(変数種別,開始アドレス) */
	pQQTable		pQQSendMsg	/* Cモードコマンド		*/
	)
{
	WORD		wFinsOffset;				/*     オフセット			*/
	WORD		wParamOffset;				/*     オフセット			*/
	WORD		wSectionCnt;				/* セクション検索用カウンタ */
	BOOL		bStartAddress = FALSE;		/* 開始アドレス範囲外判定用フラグ */
	BOOL		bTypeMatch = FALSE;			/* 変数種別判定用フラグ		*/

	/* 変数種別の存在チェック */
	wParamOffset = GETCHANNEL(pParam->offset);

	for ( wSectionCnt = 0; wSectionCnt < gInfoRecs; wSectionCnt++ ) {
		BYTE			typ = gInfo[wSectionCnt].finsTyp;
		BYTE			t3f = typ & 0x3F;

		/* 変数種別の確認 */
		if ( (typ == pParam->type)
		||	  ( ( (typ == 0x80)
		       || (typ == 0xB0)
		       || (typ == 0xB2)
		       || (typ == 0xB3) )
		     && ( t3f == (pParam->type & 0x3F) ) )
		){
			WORD	wFinsSize;

			wFinsSize   = gInfo[wSectionCnt].finsFct;
			wFinsOffset = gInfo[wSectionCnt].finsOfs;
			bTypeMatch = TRUE;

			/* アドレスチェック */
			if ( (wFinsOffset <= wParamOffset) && (wParamOffset < (wFinsOffset + wFinsSize) ) ) {
				bStartAddress = TRUE;
				break;
			}
		}
	}

	if ( bTypeMatch == FALSE ){		/* 変数種別なし */
		return mMakeFinishCode( MRES_PARA_ERR, SRES_NO_KIND );	/* 0x1101	*/
	}

	if ( bStartAddress == FALSE ){	/* 開始アドレス範囲外 */
		return mMakeFinishCode( MRES_PARA_ERR, SRES_START_ADDR_ERR );	/* 0x1103	*/
	}

	/* 読出エリアの格納 */
	memcpy( pQQSendMsg->operation, gInfo[wSectionCnt].hlkArea, 4 );

	/* 読出チャネル番号の格納 */
	{
		WORD	wAddr = wParamOffset - wFinsOffset;
		if ( wAddr > HLK_PARA_CHANNEL_MAX ){
			return mMakeFinishCode( MRES_PARA_ERR, SRES_START_ADDR_ERR );	/* 0x1103	*/
		}
		putDec4( pQQSendMsg->channel, wAddr );
	}

	/* データ形式の格納 */
	switch( pParam->type & 0x80 ) {
	case 0x00:
		/* TIM/CNTアップフラグ指定の場合はBit位置をチェックしない */
		if ( ( pParam->type == 0x01 ) || ( pParam->type == 0x09 ) ) {
			putDec2( pQQSendMsg->operand, pParam->relay );
		} else {
			/* リレーエリアでBit位置が16以上で指定 */
			if ( pParam->relay < 16 ) {
				putDec2( pQQSendMsg->operand, pParam->relay );
			} else {
				return mMakeFinishCode( MRES_PARA_ERR, SRES_START_ADDR_ERR );	/* 0x1103	*/
			}
		}
		break;
	case 0x80:
		pQQSendMsg->operand[0] = 'C';
		pQQSendMsg->operand[1] = 'H';
		break;
	default:
		return mMakeFinishCode( MRES_PARA_ERR, SRES_NO_KIND );	/* 0x1101 */
	}

	/* データ区切りの格納 */
	pQQSendMsg->separate = ',';

	return 0;
}


/*************************************************************
 *	0101：変数エリアの読出
 *		：FINS command → SYSWAY command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外(FINSのエラーレスポンス値)
 **************************************************************/
static DWORD C_FINStoSerial0101(	pFinsMsg	pComFins	)		/* FINSコマンド			*/
{
	BYTE*		pData = ComResBuf.serialCommand.msg;			/* Cモードコマンドバッファのポインタ	*/
	pHlkHead	pHead = (pHlkHead)ComResBuf.serialCommand.msg; 	/* Cモードコマンドバッファ(ヘッダ部)	*/
	DWORD		dwDataSize = pComFins->dataSize;	/* FINSコマンドデータ	*/
	WORD		wFCSData;							/* FCSデータ */
	DWORD		dwRet;

	/* コマンド長の確認 */
	/* (※)この時点でコマンドコードは、必ず格納されている */
	if ( dwDataSize < sizeof ( tFinsPduReadCommand ) )	/* 8バイト未満 */
		return	mMakeFinishCode( MRES_FORM_ERR, SRES_COM_LEN_LESS );	/* 0x1002	*/

	if ( dwDataSize > sizeof ( tFinsPduReadCommand ) )	/* 8バイト越える */
		return	mMakeFinishCode( MRES_FORM_ERR, SRES_COM_LEN_OVER );	/* 0x1001	*/

	/* PLC型式別情報(オフセット、サイズ)の取得 */
	dwRet = C_MakeCmndFromFile( READ_VARIABLE, (pFinsVariable)&pComFins->data[2] );
	if ( dwRet )
		return	dwRet;

	/* ＠、号機No.の格納 */
	pHead->STCODE = '@';
	putDec2( pHead->UNIT, ComResBuf.nodep->goki);

	/* FCSデータ格納位置まで移動 */
	pData = ComResBuf.serialCommand.msg + ComResBuf.serialCommand.msgLen;

	/* FCSデータの格納 */
	wFCSData = FgwSysway_calcFcs( ComResBuf.serialCommand.msg, ComResBuf.serialCommand.msgLen );
	putHex2( pData, wFCSData );
	pData += 2;

	/* ターミネータの格納 */
	*pData++ = cTerminater;
	*pData++ = cDelimiter;

	/* メッセージ長の格納(+FCS(2)+ターミネータ(2) */
	ComResBuf.serialCommand.msgLen += 4;

	/* 送信バッファへのデータコピー */
	WriteSendSerialData();

	return mMakeFinishCode(MRES_OK, SRES_OK);
}

/*************************************************************
 *	0101：変数エリアの読出
 *		：SYSWAY response → FINS response
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外(FINSのエラーレスポンス値)
 **************************************************************/
static DWORD C_SerialtoFINS0101(
	pFinsMsg	pComFins,		/* FINSコマンド					*/
	int			FrameIndex		/* レスポンス格納フレーム		*/
)
{
	pFinsMsg	pResFins = &(ComResBuf.finsResponse);		/* Fins response massege	*/
	pHlkHead	pHead = (pHlkHead)ComResBuf.serialResponse.frame[0];	/* Cモードコマンド(R*)のレスポンスバッファのポインタ	*/
	BYTE*		pData = ComResBuf.serialResponse.frame[0];				/* Cモードコマンド(R*)のレスポンスバッファのポインタ	*/
	tSwayFinsPduReadVariableResponse	response; 		/* 変数エリアの読出レスポンスバッファ		*/
	BYTE*		pResData = &response.data[0];	 	/* 読出データ格納領域						*/
	int			nReadCnt;							/* 読出要素数								*/
	int			nCnvData;							/* チャネルデータコンバート用バッファ		*/
	int			nIndex;								/* Cモードコマンドのレスポンスフレーム番号	*/
	DWORD		dwRet;

	/* MRC, SRCの格納 */
	response.responseCode.command.MRC = 0x01;
	response.responseCode.command.SRC = 0x01;

	/* ヘッダコード直後のデータエリア */
	pData += sizeof( tHlkHead );

	/* 終了コード変換 */
	dwRet = HLK_SerialtoFinsEndCode( pData, &response.responseCode.MRES);
	pData += 2;
	if ( dwRet != 0 ) {
		pResFins->dataSize = sizeof ( tFinsPduResponseCode );
		return dwRet;
	}

	for ( nIndex = 0; nIndex < ComResBuf.serialResponse.frameCount; nIndex++ ){
		/* 読出データ長の取得 */
		if ( ( nIndex == 0 ) && ( nIndex == ( ComResBuf.serialResponse.frameCount -1 ) ) ) {
			/* 単一フレーム：ヘッダサイズ, 終了コード(2), FCS(2), ターミネータ(2)を除く */
			nReadCnt = (int)(ComResBuf.serialResponse.frameLen[nIndex] - sizeof(tHlkHead) - 6);
		} else if ( nIndex == 0 ) {
			/* 先頭フレーム：ヘッダサイズ, 終了コード(2), FCS(2), デリミタ(1)を除く */
			nReadCnt = (int)(ComResBuf.serialResponse.frameLen[nIndex] - sizeof(tHlkHead) - 5);
		} else if ( nIndex != ( ComResBuf.serialResponse.frameCount -1 ) ) {
			/* 中間フレーム：FCS(2), デリミタ(1)を除く */
			nReadCnt = (int)(ComResBuf.serialResponse.frameLen[nIndex] - 3);
			pData = ComResBuf.serialResponse.frame[nIndex];
		} else {
			/* 最終フレーム：FCS(2), ターミネータ(2)を除く */
			nReadCnt = (int)(ComResBuf.serialResponse.frameLen[nIndex] - 4);
			pData = ComResBuf.serialResponse.frame[nIndex];
		}

		/* 読出データの変換 */
		if ( pHead->HEAD[1] == 'G' ) {
			/* RG(タイマ/カウンタフラグ) Dec→ Hex */
			while ( --nReadCnt >= 0 ) {
				/* メッセージ長の格納 */
				pResFins->dataSize = pResData - &response.data[0];
				/* FinsGateway受信最大長確認(2000byte) */
				if(pResFins->dataSize == cFINS_RES_LENMAX ){
					dwRet = mMakeFinishCode( MRES_OTHER_ERR, SRES_ADDR_OVERLAP );
					return( dwRet );
				}
				/* 読出データの格納 */
				*pResData++ = (*pData++ & 0x0f);
			}
		} else {
			/* RG以外 Dec→ Hex */
			nReadCnt /= HLK_CHANNEL_SIZE;	/* 読出チャネル数の取得 */
			while ( --nReadCnt >= 0 ) {
				/* メッセージ長の格納 */
				pResFins->dataSize = pResData - &response.data[0];
				/* FinsGateway受信最大長確認(2000byte) */
				if(pResFins->dataSize == cFINS_RES_LENMAX ){
					dwRet = mMakeFinishCode( MRES_OTHER_ERR, SRES_ADDR_OVERLAP );
					return( dwRet );
				}
				/* 読出データの格納 */
				nCnvData = getHex4( pData );
				*pResData++ = (nCnvData >> 8) & 0x00ff;
				*pResData++ = nCnvData & 0x00ff;
				pData += 4;
			}
		}
	}

	/* メッセージ長の格納 */
	pResFins->dataSize = pResData - &response.data[0];		/* 読出データ長		*/
	pResFins->dataSize += sizeof ( tFinsPduResponseCode );	/* ヘッダ部データ長	*/

	/* FINSレスポンスの格納 */
	memcpy( pResFins->data, &response, pResFins->dataSize );
	return mMakeFinishCode( MRES_OK, SRES_OK );
}

/*************************************************************
 *	0102：変数エリアの書込
 *		：FINS command → SYSWAY command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外(FINSのエラーレスポンス値)
 **************************************************************/
static DWORD  C_FINStoSerial0102 (	pFinsMsg	pComFins	)	/* FINSコマンド			*/
{
	pHlkMsg		pSendMsg = &(ComResBuf.serialCommand);		/* SYSWAY	Send	Massage	*/
	BYTE*		pData = pSendMsg->msg;				/* Cモードコマンドバッファのポインタ	*/
	pHlkHead	pHead = (pHlkHead)pSendMsg->msg; 	/* Cモードコマンドバッファ(ヘッダ部)	*/
	DWORD		dwDataSize = pComFins->dataSize;	/* FINSコマンドデータ長	*/
	BYTE*		pFins = pComFins->data;				/* FINSコマンドデータ	*/
	WORD		wFCSData;							/* FCSデータ */
	DWORD		dwRet;
	int			nTotalCnt;
	int			nChanelCnt;
	WORD		wData;	   				/* 書込データ */
	BOOL		bBitAccess = FALSE;		/* エリアへのアクセス方法 */
	int			nHeaderSize;		/* FINS変数エリアの書込ヘッダ長(コマンドコード〜書込要素数まで) */

	/* ＠、号機No.の格納 */
	pHead->STCODE = '@';
	putDec2( pHead->UNIT, ComResBuf.nodep->goki);

	/* コマンド長不足確認                  */
	/* (※)要素数0もコマンド長不足とする。 */
	nHeaderSize = sizeof ( tFinsPduCommandCode ) + sizeof ( tFinsPduVarInfo ) + sizeof( tNumberOfFactor );
	if ( dwDataSize <= nHeaderSize ){
		return mMakeFinishCode( MRES_FORM_ERR, SRES_COM_LEN_LESS );	/* 0x1002	*/
	}

	/* 書込要素数の取得 */
	pFins += 2;
	nTotalCnt = (int)(pFins[4] * 256 + pFins[5]);
	/* 要素数とデータ長の確認 */
	if ( *pFins & 0x80 ){
		/* チャネルアクセス */
		if ( dwDataSize != (DWORD)(nTotalCnt * 2 + nHeaderSize)){
			return mMakeFinishCode( MRES_FORM_ERR, SRES_CNT_NO_MATCH );	/* 0x1003	*/
		}
	} else {
		/* ビットアクセス */
		if ( dwDataSize != (DWORD)(nTotalCnt + nHeaderSize)){
			return mMakeFinishCode( MRES_FORM_ERR, SRES_CNT_NO_MATCH );	/* 0x1003	*/
		}
	}

	/* PLC型式別情報(オフセット、サイズ)の取得 */
	dwRet = C_MakeCmndFromFile( WRITE_VARIABLE, (pFinsVariable)&pComFins->data[2] );
	if ( dwRet ){
		return dwRet;
	}

	/* データ格納位置まで移動 */
	pData = pSendMsg->msg + pSendMsg->msgLen;

	/* 書込データ位置 */
	pFins += sizeof( tFinsVariable );
	/* マルチフレームの確認(残CH数の算出) */
	if ( nTotalCnt > PARA_WRITE_FIRST ) {
		nChanelCnt = PARA_WRITE_FIRST;
		nTotalCnt -= PARA_WRITE_FIRST;
	} else {
		nChanelCnt = nTotalCnt;
		nTotalCnt = 0;
	}

	/* アクセス方法の確認(RG[TU/CU]のみBitAccess) */
	if ( pHead->HEAD[1] == 'G' ){
		bBitAccess = TRUE;
	}

	while( nChanelCnt ){
		if ( bBitAccess == TRUE ) {
			/* RG(タイマ/カウンタフラグ) Dec→ Hex */
			while ( --nChanelCnt >= 0 ) {
				wData = *pFins;
				switch( wData ){
				case 0:		/* OFF	*/
				case 1:		/* ON	*/
					pData[0] = 0x30 + wData;
					pFins++;
					pData++;
					break;
				default:
					return mMakeFinishCode( MRES_PARA_ERR, SRES_PARA_ERR );	/* 0x110C	*/
				}
			}
		} else {
			/* RG以外 Dec→ Hex */
			while ( --nChanelCnt >= 0 ) {
				putHex2( pData, pFins[0]); pData += 2;
				putHex2( pData, pFins[1]); pData += 2;
				pFins += 2;
			}
		}

		/* メッセージ長の格納 */
		pSendMsg->msgLen = (DWORD)pData - (DWORD)pSendMsg->msg;

		/* FCSデータ格納 */
		wFCSData = FgwSysway_calcFcs( pSendMsg->msg, pSendMsg->msgLen );
		putHex2( pData, wFCSData );
		pData += 2;

		/* 最終フレーム確認 */
		if ( nTotalCnt == 0 ) {
			/* ターミネータ格納 */
			*pData++ = cTerminater;
			*pData++ = cDelimiter;
			/* メッセージ長の格納(+FCS(2)+ターミネータ(2) */
			pSendMsg->msgLen += 4;
		} else {
			/* デリミタ格納 */
			*pData++ = cDelimiter;
			/* メッセージ長の格納(+FCS(2)+デリミタ(1) */
			pSendMsg->msgLen += 3;
		}

		/* 送信バッファへのデータコピー */
		WriteSendSerialData();

		/* データ格納位置まで移動(複数フレーム目は、ヘッダがない) */
		pData = pSendMsg->msg;

		/* マルチフレームの確認(残CH数の算出) */
		if ( nTotalCnt > PARA_WRITE_NONFIRST ) {
			nChanelCnt = PARA_WRITE_NONFIRST;
			nTotalCnt -= PARA_WRITE_NONFIRST;
		} else {
			nChanelCnt = nTotalCnt;
			nTotalCnt = 0;
		}
	}

	return mMakeFinishCode( MRES_OK, SRES_OK );
}

/*************************************************************
 *	0102：変数エリアの書込
 *		：SYSWAY response → FINS response
 * (※)共通処理の C_SerialtoFINSXXXX() 参照のこと。
 **************************************************************/

/*************************************************************
 *	0104：変数エリアの複合読出
 *		：FINS command → SYSWAY command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外(FINSのエラーレスポンス値)
 **************************************************************/
static DWORD C_FINStoSerial0104 (	pFinsMsg	pComFins	)	/* FINSコマンド			*/
{
	DWORD	dwRet;
	DWORD	dwDataSize;

	/* 変数エリアの複合読出データ待避 (0x0104) */
	dwDataSize = pComFins->dataSize;

	/* 複合エリア登録 (0x0111) */
	pComFins->data[0] = 0x01;
	pComFins->data[1] = 0x11;
	dwRet = C_FINStoSerial0111( pComFins );
	if ( dwRet ) {
		pComFins->data[0] = 0x01;
		pComFins->data[1] = 0x04;
		return dwRet;
	}

	/* 複合エリア読出 (0x0110) */
	pComFins->data[0] = 0x01;
	pComFins->data[1] = 0x10;
	pComFins->dataSize = 2;
	dwRet = C_FINStoSerial0110( pComFins );

	/* 変数エリアの複合読出データ復帰 (0x0104) */
	pComFins->data[0] = 0x01;
	pComFins->data[1] = 0x04;
	pComFins->dataSize = dwDataSize;

	return dwRet;
}

/*************************************************************
 *	0104：変数エリアの複合読出
 *		：SYSWAY response → FINS response
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外(FINSのエラーレスポンス値)
 **************************************************************/
static DWORD C_SerialtoFINS0104(
	pFinsMsg	pComFins,		/* FINSコマンド					*/
	int			FrameIndex		/* レスポンス格納フレーム		*/
	)
{
	DWORD	dwRet;

	/* 複合エリア登録 (0x0111) */
	dwRet = C_SerialtoFINS0111( pComFins, FrameIndex );
	if ( dwRet ){
		return dwRet;
	}

	/* 複合エリア読出 (0x0110) */
	dwRet = C_SerialtoFINS0110( pComFins, ( FrameIndex + 1 ) );
	if ( dwRet ){
		return dwRet;
	}

	return mMakeFinishCode( MRES_OK, SRES_OK );
}

/*************************************************************
 *	0110：変数エリアの複合登録読出
 *		：FINS command → SYSWAY command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外(FINSのエラーレスポンス値)
 **************************************************************/
static DWORD C_FINStoSerial0110 (	pFinsMsg	pComFins	)		/* FINSコマンド			*/
{
	pHlkMsg		pSendMsg = &(ComResBuf.serialCommand);		/* SYSWAY	Send	Massage	*/
	pHlkQQHead	pHead = (pHlkQQHead)pSendMsg->msg; 			/* Cモードコマンドバッファ(ヘッダ部)	*/
	BYTE*		pData = pSendMsg->msg + sizeof(tHlkQQHead);	/* Cモードコマンドバッファのポインタ	*/
	DWORD		dwDataSize = pComFins->dataSize;	/* FINSコマンドデータ長	*/
	WORD		wFCSData;							/* FCSデータ */

	/* ＠、号機No.の格納 */
	pHead->STCODE = '@';
	putDec2( pHead->UNIT, ComResBuf.nodep->goki);

	/* コマンド長の確認 */
	/* (※)この時点でコマンドコードは、必ず格納されている */
	if ( dwDataSize > sizeof( tFinsPduCommandCode ) ){ /* 2Byte越える*/
		return mMakeFinishCode( MRES_FORM_ERR, SRES_COM_LEN_OVER );	/* 0x1001	*/
	}

	/* QQIRコマンド(変数エリア複合登録読出)の格納 */
	pHead->HEAD[0] = 'Q';
	pHead->HEAD[1] = 'Q';
	pHead->SUBHEAD[0] = 'I';
	pHead->SUBHEAD[1] = 'R';

	/* データ長の格納 */
	pSendMsg->msgLen = sizeof(tHlkQQHead);

	/* FCSデータ格納 */
	wFCSData = FgwSysway_calcFcs( pSendMsg->msg, pSendMsg->msgLen );
	putHex2( pData, wFCSData );
	pData += 2;

	/* ターミネータ格納 */
	*pData++ = cTerminater;
	*pData++ = cDelimiter;

	/* メッセージ長の格納(+FCS(2)+ターミネータ(2) */
	pSendMsg->msgLen += 4;

	/* 送信バッファへのデータコピー */
	WriteSendSerialData();

	return mMakeFinishCode( MRES_OK, SRES_OK );
}

/*************************************************************
 *	0110：変数エリアの複合登録読出
 *		：SYSWAY response → FINS response
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外(FINSのエラーレスポンス値)
 **************************************************************/
static DWORD C_SerialtoFINS0110(
	pFinsMsg	pComFins,		/* FINSコマンド					*/
	int			FrameIndex		/* レスポンス格納フレーム		*/
	)
{
	pFinsMsg	pResFins = &(ComResBuf.finsResponse);		/* Fins response massege	*/
	pHlkHead	pHead = (pHlkHead)ComResBuf.serialResponse.frame[FrameIndex];	/* Cモードコマンド(QQIR)のレスポンスバッファのポインタ	*/
	BYTE*		pData = ComResBuf.serialResponse.frame[FrameIndex];				/* Cモードコマンド(QQIR)のレスポンスバッファのポインタ	*/
	int			nTotalCnt;								/* 変数エリア複合読出登録データ数(格納数)		*/
	int			nVarCnt = 0;							/* 変数エリア複合読出登録データ数(読出数)		*/
	int			nIndex;									/* レスポンス格納フレーム番号			*/
	int			nCnvData;								/* チャネルデータコンバート用バッファ	*/
	BYTE*		pResData = pResFins->data;				/* 読出データ格納領域					*/
	int			nGoki;									/* 号機番号 */
	DWORD		dwRet;
	pFinsPduVarInfo		varInfo;						/* 変数エリア複合読出登録データ				*/

	/* ヘッダコード直後のデータエリア */
	pData += sizeof( tHlkQQHead );
	pResData += sizeof( tFinsPduResponseCode );

	/* FINSレスポンスの格納(MRC〜SRES) */
	pResFins->data[0] = 0x01;
	pResFins->data[1] = 0x10;

	/* 終了コード変換 */
	dwRet = HLK_SerialtoFinsEndCode( pData, pResData + 2 );
	pData += 2;
	if ( dwRet ) {
		pResFins->dataSize = sizeof ( tFinsPduResponseCode );
		return dwRet;
	}

	/* 変数エリア複合読出登録情報の取得 */
	nGoki = getDec2( pHead->UNIT );
	nTotalCnt = gSaveQQTable[nGoki].qqCount;
	varInfo   = gSaveQQTable[nGoki].qqTable;

	for ( nIndex = 0 ; (FrameIndex + nIndex) < ComResBuf.serialResponse.frameCount; nIndex++ ){
		/* 読出データ長の取得 */
		if ( nIndex != 0 ) {
			/* 先頭フレーム以外 */
			pData = ComResBuf.serialResponse.frame[FrameIndex + nIndex];
		}

		for ( ; ; ) {
			/* 変数種別の格納 */
			*pResData++ = varInfo[nVarCnt].type;
			/* データの格納 */
			switch ( varInfo[nVarCnt].type & 0xC0 ){
			case 0x80:	/* Word */
				if ( ( varInfo[nVarCnt].type == 0x81 ) ||
					( varInfo[nVarCnt].type == 0x89 ) ){
					/* タイマ/カウンタ指定の場合、アップフラグを無視する */
					pData++;
				}
				nCnvData = getHex4( pData );
				*pResData++ = (nCnvData >> 8) & 0x00ff;
				*pResData++ = nCnvData & 0x00ff;
				pData += 4;
				break;
			case 0x00:	/* Bit */
				*pResData++ = (*pData++ & 0x0f);
				break;
			}

			/* フレーム確認 */
			if( (pData[0] == ',') && (pData[3] == cTerminater) && (pData[4] == cDelimiter) ) {
				nIndex = ComResBuf.serialResponse.frameCount;
				break;	/* ターミネータのため、終了 */
			} else if( (pData[0] != ',') && (pData[2] == cTerminater) && (pData[3] == cDelimiter) ) {
				nIndex = ComResBuf.serialResponse.frameCount;
				break;	/* ターミネータのため、終了 */
			} else if ( (pData[0] == ',') && (pData[3] == cDelimiter) ) {
				nVarCnt++;
				break;	/* デリミタのため、次フレームへ */
			} else if ( (pData[0] != ',') && (pData[2] == cDelimiter) ) {
				nVarCnt++;
				break;	/* デリミタのため、次フレームへ */
			} else if ( pData[0] != ',' ) {
				return mMakeFinishCode( MRES_CTRL_ERR, SRES_COM_CTRL_ERR );	/* 0x0301 */
			}
			pData++;
			nVarCnt++;
		}
	}

	/* 登録数と読出数の整合確認 */
	if ( ( nVarCnt + 1 ) != nTotalCnt ){
		return	mMakeFinishCode( MRES_COM_ERR, SRES_SRV_EXEC );	/* 0x2605 */
	}

	/* メッセージ長の格納 */
	pResFins->dataSize = (DWORD)pResData - (DWORD)pResFins->data;

	return mMakeFinishCode( MRES_OK, SRES_OK );
}

/*************************************************************
 *	0111：変数エリアの複合読出登録：コマンド作成
 *		：SYSWAY command → FINS coommand
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外(FINSのエラーレスポンス値)
 **************************************************************/
static DWORD C_FINStoSerial0111 (	pFinsMsg	pComFins	)		/* FINSコマンド			*/
{
	pHlkMsg		pSendMsg = &(ComResBuf.serialCommand);		/* SYSWAY	Send	Massage	*/
	BYTE*		pData = pSendMsg->msg;				/* Cモードコマンドバッファのポインタ	*/
	pHlkQQHead	pHead = (pHlkQQHead)pSendMsg->msg; 	/* Cモードコマンドバッファ(ヘッダ部)	*/
	DWORD		dwDataSize = pComFins->dataSize;	/* FINSコマンドデータ長	*/
	BYTE*		pFins = pComFins->data;				/* FINSコマンドデータ	*/
	WORD		wFCSData;							/* FCSデータ */
	DWORD		dwRet;
	int			nTotalCnt;
	int			nChanelCnt;

	/* ＠、号機No.の格納 */
	pHead->STCODE = '@';
	putDec2( pHead->UNIT, ComResBuf.nodep->goki);

	/* コマンド長不足確認                                   */
	/* (※)登録データなしは、ＱＱテーブル削除の意味をもつ。 */
	if ( dwDataSize <= sizeof ( tFinsPduCommandCode ) ) /* 2Byte未満 */
		return	mMakeFinishCode( MRES_FORM_ERR, SRES_COM_LEN_LESS );	/* 0x1002	*/

	if ( ( dwDataSize - sizeof( tFinsPduCommandCode ) ) % sizeof( tFinsPduVarInfo ) ) /* 4byte単位でない */
		return	mMakeFinishCode( MRES_FORM_ERR, SRES_FORM_ERR );		/* 0x1004 */

	/* QQMRコマンド(変数エリア複合読出登録)の格納 */
	pHead->HEAD[0] = 'Q';
	pHead->HEAD[1] = 'Q';
	pHead->SUBHEAD[0] = 'M';
	pHead->SUBHEAD[1] = 'R';
	pData += sizeof( tHlkQQHead );

	/* データ格納位置まで移動 */
	pFins += sizeof( tFinsPduCommandCode );

	/* 変数エリア複合読出登録数の算出 */
	dwDataSize -= sizeof( tFinsPduCommandCode );
	nTotalCnt = dwDataSize / sizeof( tFinsPduVarInfo );
	if ( nTotalCnt > FINS_QQ_VARINFO_MAX ){	/* 最大128個(QQMRの制限) */
		return mMakeFinishCode( MRES_FORM_ERR, SRES_COM_LEN_OVER );	/* 0x1001	*/
	}

	/* 変数エリア複合読出登録情報の格納 */
	ClearQQTable( cNODE_QQTABLE_CLEAR , (int)ComResBuf.nodep->goki );
	BackupQQTable( (int)ComResBuf.nodep->goki, (pFinsPduVarInfo)pFins , nTotalCnt);

	/* マルチフレームの確認(残CH数の算出) */
	if ( nTotalCnt > PARA_QQ_WRITE_FIRST ) {
		nChanelCnt = PARA_QQ_WRITE_FIRST;
		nTotalCnt -= PARA_QQ_WRITE_FIRST;
	} else {
		nChanelCnt = nTotalCnt;
		nTotalCnt = 0;
	}

	/* ＱＱテーブルへの登録 */
	while( nChanelCnt ){
		while ( --nChanelCnt >= 0 ) {
			/* PLC型式別情報(オフセット、サイズ)の取得 */
			dwRet = C_MakeQQTableFromFile( (pFinsPduVarInfo)pFins, (pQQTable)pData );
			if ( dwRet ){
				return dwRet;
			}
			pFins += sizeof(tFinsPduVarInfo);
			pData += sizeof(tQQTable);
		}

		/* 最終フレーム確認(最終データの場合、セパレータ分前に戻す) */
		if ( nTotalCnt == 0 ) {
			pData--;
		}

		/* メッセージ長の格納 */
		pSendMsg->msgLen = (DWORD)pData - (DWORD)pSendMsg->msg;

		/* FCSデータ格納 */
		wFCSData = FgwSysway_calcFcs( pSendMsg->msg, pSendMsg->msgLen );
 		putHex2( pData, wFCSData );
		pData += 2;

		/* 最終フレーム確認 */
		if ( nTotalCnt == 0 ) {
			/* ターミネータ格納 */
			*pData++ = cTerminater;
			*pData++ = cDelimiter;
			/* メッセージ長の格納(+FCS(2)+ターミネータ(2) */
			pSendMsg->msgLen += 4;
		} else {
			/* デリミタ格納 */
			*pData++ = cDelimiter;
			/* メッセージ長の格納(+FCS(2)+デリミタ(1) */
			pSendMsg->msgLen += 3;
		}

		/* 送信バッファへのデータコピー */
		WriteSendSerialData();

		/* データ格納位置まで移動(複数フレーム目は、ヘッダがない) */
		pData = pSendMsg->msg;

		/* マルチフレームの確認(残CH数の算出) */
		if ( nTotalCnt > PARA_QQ_WRITE_NONFIRST ) {
			nChanelCnt = PARA_QQ_WRITE_NONFIRST;
			nTotalCnt -= PARA_QQ_WRITE_NONFIRST;
		} else {
			nChanelCnt = nTotalCnt;
			nTotalCnt = 0;
		}
	}

	return mMakeFinishCode( MRES_OK, SRES_OK );
}

/*************************************************************
 *	0111：変数エリアの複合読出登録
 *		：SYSWAY response → FINS response
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外(FINSのエラーレスポンス値)
 **************************************************************/
static DWORD C_SerialtoFINS0111(
	pFinsMsg	pComFins,		/* FINSコマンド					*/
	int			FrameIndex		/* レスポンス格納フレーム		*/
	)
{
	/* QQIRのIR部分の長さがあるのでC_SerialtoFINSxxxx()が使えない */
	BYTE*	pData = ComResBuf.serialResponse.frame[FrameIndex] + sizeof( tHlkQQHead );

	/* FINSレスポンスの格納 */
	ComResBuf.finsResponse.dataSize = 4;
	ComResBuf.finsResponse.data[0] = 0x01;
	ComResBuf.finsResponse.data[1] = 0x11;

	return	HLK_SerialtoFinsEndCode(pData, ComResBuf.finsResponse.data+2 );	/* 終了コード変換 */
}

/*************************************************************
 *	XXXX：共通処理(0102, 0401, 0402, 2302)
 *		：SYSWAY response → FINS response
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外(FINSのエラーレスポンス値)
 **************************************************************/
static DWORD C_SerialtoFINSXXXX(
	pFinsMsg	pComFins,		/* FINSコマンド					*/
	int			FrameIndex		/* レスポンス格納フレーム		*/
	)
{
	BYTE*	pData = ComResBuf.serialResponse.frame[FrameIndex] + sizeof( tHlkHead );

	ComResBuf.finsResponse.dataSize = 4;
	ComResBuf.finsResponse.data[0] = pComFins->data[0];
	ComResBuf.finsResponse.data[1] = pComFins->data[1];

	return	HLK_SerialtoFinsEndCode( pData, ComResBuf.finsResponse.data + 2 );	/* 終了コード変換 */
}


/*************************************************************
 *	0401：実行開始(運転開始)
 *		：FINS command → SYSWAY command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外(FINSのエラーレスポンス値)
 **************************************************************/
static DWORD C_FINStoSerial0401 (	pFinsMsg	pComFins	)		/* FINSコマンド			*/
{
	pHlkMsg		pSendMsg = &(ComResBuf.serialCommand);		/* SYSWAY	Send	Massage	*/
	BYTE*		pData = pSendMsg->msg;				/* Cモードコマンドバッファのポインタ	*/
	pHlkHead	pHead = (pHlkHead)pSendMsg->msg; 	/* Cモードコマンドバッファ(ヘッダ部)	*/
	DWORD		dwDataSize = pComFins->dataSize;	/* FINSコマンドデータ					*/
	WORD		wFCSData;							/* FCSデータ 							*/
	tFinsPduModeChangeCommand	command;			/* 実行開始コマンドバッファ				*/
	char cControllerName[cCONTROLLERNAME_SIZE];		/* 接続コントローラ名					*/
	BOOL 		bCS1 = FALSE;						/* コントローラ確認フラグ (TRUE:CS1, FALSE:not CS1)	*/

	/* コントローラ情報の確認(CS1) */
	memcpy( cControllerName, ComResBuf.nodep->controller, sizeof( cControllerName ) );
	if ( strstr( cControllerName, "CS1-") != NULL ){
		bCS1 = TRUE;
	}

	/* ＠、号機No.の格納 */
	pHead->STCODE = '@';
	putDec2( pHead->UNIT, ComResBuf.nodep->goki );

	/* コマンド長の確認                                   */
	/* (※)この時点でコマンドコードは、必ず格納されている */
	if ( dwDataSize > sizeof( tFinsPduModeChangeCommand ) ) /* 5byte以上 */
		return mMakeFinishCode( MRES_FORM_ERR, SRES_COM_LEN_OVER );	/* 0x1001 */

	if ( dwDataSize == sizeof( tFinsPduCommandCode ) + 1 ) /* 3byte */
		return mMakeFinishCode( MRES_FORM_ERR, SRES_FORM_ERR );		/* 0x1004 */

	/* デフォルト値の設定 */
	if ( bCS1 == TRUE ) {
		SETCHANNEL( command.programNumber, 0xFFFF );
	} else {
		SETCHANNEL( command.programNumber, 0x0000 );
	}
	command.mode = FINS_MONITOR_MODE;

	/* FINSコマンドのデータ保持 */
	memcpy( &command, pComFins->data, dwDataSize );

	/* SCコマンド(ステータス書込)の格納 */
	pHead->HEAD[0] = 'S';
	pHead->HEAD[1] = 'C';
	pData += sizeof( tHlkHead );

	/* プログラム番号の確認 */
	if ( ( bCS1 == TRUE ) && ( GETCHANNEL( command.programNumber ) != 0xFFFF ) ) {
		return mMakeFinishCode( MRES_PARA_ERR, SRES_PROG_NO_ERR );	/* 0x1106	*/
	} else if ( ( bCS1 != TRUE ) && ( GETCHANNEL( command.programNumber ) != 0x0000 ) ) {
		return mMakeFinishCode( MRES_PARA_ERR, SRES_PROG_NO_ERR );	/* 0x1106	*/
	}

	/* モードデータの格納 */
	*pData++ = '0';
	switch ( command.mode ){
	case FINS_DEBUG_MODE :
		*pData++ = HLK_DEBUG_MODE;
		break;
	case FINS_MONITOR_MODE :
		*pData++ = HLK_MONITOR_MODE;
		break;
	case FINS_RUN_MODE :
		*pData++ = HLK_RUN_MODE;
		break;
	default :
		return mMakeFinishCode( MRES_PARA_ERR, SRES_PARA_ERR );	/* 0x110C */
	}

	/* データ長の格納 */
	pSendMsg->msgLen = (DWORD)pData - (DWORD)pSendMsg->msg;

	/* FCSデータの格納 */
	wFCSData = FgwSysway_calcFcs( pSendMsg->msg, pSendMsg->msgLen );
	putHex2( pData, wFCSData );
	pData += 2;

	/* ターミネータ格納 */
	*pData++ = cTerminater;
	*pData++ = cDelimiter;

	/* メッセージ長の格納(+FCS(2)+ターミネータ(2) */
	pSendMsg->msgLen += 4;

	/* 送信バッファへのデータコピー */
	WriteSendSerialData();

	return mMakeFinishCode( MRES_OK, SRES_OK );
}

/*************************************************************
 *	0402：実行停止(運転停止)
 *		：FINS command → SYSWAY command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外(FINSのエラーレスポンス値)
 **************************************************************/
static DWORD C_FINStoSerial0402 (	pFinsMsg	pComFins	)		/* FINSコマンド			*/
{
	pHlkMsg		pSendMsg = &(ComResBuf.serialCommand);		/* SYSWAY	Send	Massage	*/
	BYTE*		pData = pSendMsg->msg;			/* Cモードコマンドバッファのポインタ	*/
	pHlkHead	pHead = (pHlkHead)pSendMsg->msg; 	/* Cモードコマンドバッファ(ヘッダ部)	*/
	DWORD		dwDataSize = pComFins->dataSize;		/* FINSコマンドデータ	*/
	WORD		wFCSData;								/* FCSデータ */

	/* ＠、号機No.の格納 */
	pHead->STCODE = '@';
	putDec2( pHead->UNIT, ComResBuf.nodep->goki );

	/* コマンド長の確認                                   */
	/* (※)この時点でコマンドコードは、必ず格納されている */
	if ( dwDataSize > sizeof( tFinsPduCommandCode )  ){ /* 2byte越える */
		return	mMakeFinishCode( MRES_FORM_ERR, SRES_COM_LEN_OVER ); /* 0x1001 */
	}

	/* SCコマンド(ステータス書込)の格納 */
	pHead->HEAD[0] = 'S';
	pHead->HEAD[1] = 'C';
	pData += sizeof( tHlkHead );

	/* モードデータの格納 */
	*pData++ = '0';
	*pData++ = HLK_PROGRAM_MODE;

	/* データ長の格納 */
	pSendMsg->msgLen = (DWORD)pData - (DWORD)pSendMsg->msg;

	/* FCSデータの格納 */
	wFCSData = FgwSysway_calcFcs( pSendMsg->msg, pSendMsg->msgLen );
	putHex2( pData, wFCSData );
	pData += 2;

	/* ターミネータ格納 */
	*pData++ = cTerminater;
	*pData++ = cDelimiter;

	/* メッセージ長の格納(+FCS(2)+ターミネータ(2) */
	pSendMsg->msgLen += 4;

	/* 送信バッファへのデータコピー */
	WriteSendSerialData();

	return mMakeFinishCode( MRES_OK, SRES_OK );
}

/*************************************************************
 *	0501：コントローラ情報の読出
 *		：FINS command → SYSWAY command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外(FINSのエラーレスポンス値)
 **************************************************************/
static DWORD C_FINStoSerial0501(	pFinsMsg	pComFins	)		/* FINSコマンド			*/
{
	pHlkMsg		pSendMsg = &(ComResBuf.serialCommand);		/* SYSWAY	Send	Massage	*/
	BYTE*		pData = pSendMsg->msg;				/* Cモードコマンドバッファのポインタ	*/
	pHlkHead	pHead = (pHlkHead)pSendMsg->msg; 	/* Cモードコマンドバッファ(ヘッダ部)	*/
	DWORD		dwDataSize = pComFins->dataSize;	/* FINSコマンドデータ	*/
	WORD		wFCSData;							/* FCSデータ */

	/* ＠、号機No.の格納 */
	pHead->STCODE = '@';
	putDec2( pHead->UNIT, ComResBuf.nodep->goki );

	/* コマンド長の確認                                   */
	/* (※)この時点でコマンドコードは、必ず格納されている */
	if ( dwDataSize > sizeof( tFinsPduCommandCode )  ){ /* 2byte越える */
		return	mMakeFinishCode( MRES_FORM_ERR, SRES_COM_LEN_OVER ); /* 0x1001 */
	}

	/* MMコマンド(機種コード読出)の格納 */
	pHead->HEAD[0] = 'M';
	pHead->HEAD[1] = 'M';
	pData += sizeof( tHlkHead );

	/* メッセージ長の格納 */
	pSendMsg->msgLen = (DWORD)pData - (DWORD)pSendMsg->msg;

	/* FCSデータの格納 */
	wFCSData = FgwSysway_calcFcs( pSendMsg->msg, pSendMsg->msgLen );
	putHex2( pData, wFCSData );
	pData += 2;

	/* ターミネータの格納 */
	*pData++ = cTerminater;
	*pData++ = cDelimiter;

	/* メッセージ長の格納(+FCS(2)+ターミネータ(2) */
	pSendMsg->msgLen += 4;

	/* 送信バッファへのデータコピー */
	WriteSendSerialData();

	return mMakeFinishCode( MRES_OK, SRES_OK );
}

/*************************************************************
 *	0501：コントローラ情報の読出
 *		：SYSWAY response → FINS response
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外(FINSのエラーレスポンス値)
 **************************************************************/
static DWORD C_SerialtoFINS0501(
	pFinsMsg	pComFins,		/* FINSコマンド					*/
	int			FrameIndex		/* レスポンス格納フレーム		*/
	)
{
	pFinsMsg		pResFins = &(ComResBuf.finsResponse);		/* Fins response massege	*/
	BYTE*			pData = ComResBuf.serialResponse.frame[FrameIndex];	/* Cモードコマンドのレスポンスバッファのポインタ	*/
	pTypeCodeInfo	typeCode;									/* 機種コード一覧		*/
	DWORD			dwRet;
	tFinsPduControllerInfoResponse	response;		/* コントローラ情報レスポンスバッファ	*/

	/* MRC, SRCの格納 */
	response.responseCode.command.MRC = 0x05;
	response.responseCode.command.SRC = 0x01;

	/* ヘッダコード直後のデータエリア */
	pData += sizeof( tHlkHead );

	/* 終了コード変換 */
	dwRet = HLK_SerialtoFinsEndCode( pData, &response.responseCode.MRES );
	pData += 2;
	if ( dwRet != 0 ) {
		pResFins->dataSize = sizeof ( tFinsPduResponseCode );
		return dwRet;
	}

	/* 機種コードの検索 */
	for ( typeCode = gTypeCodeArray; typeCode->codedType != NULL; typeCode++){
		if ( !strncmp( typeCode->codedType, (char *)pData, 2 ) ){
			memcpy( response.machineInfo.szMachineType, &typeCode->decodedTypeName[0], sizeof( response.machineInfo.szMachineType ) );
			memcpy( response.machineInfo.szMachineVersion, &typeCode->decodedTypeName[20], sizeof( response.machineInfo.szMachineVersion ) );
			break;
		}
	}
	/* 機種コードが不一致の場合、機種コードを格納 */
	if ( typeCode->codedType == NULL ) {
		response.machineInfo.szMachineType[0] = pData[0];
		response.machineInfo.szMachineType[1] = pData[1];
		memset( &response.machineInfo.szMachineType[2], cSpace, sizeof( response.machineInfo.szMachineType ) - 2 );
		memset( response.machineInfo.szMachineVersion, cSpace, sizeof( response.machineInfo.szMachineVersion ) );
	}

	/* メッセージ長の格納 */
	pResFins->dataSize = sizeof( tFinsPduControllerInfoResponse );

	/* FINSレスポンスの格納 */
	memcpy( pResFins->data, &response, pResFins->dataSize );

	return mMakeFinishCode( MRES_OK, SRES_OK );
}

/*************************************************************
 *	0601：コントローラステータスの読出
 *		：FINS command → SYSWAY command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外(FINSのエラーレスポンス値)
 **************************************************************/
static DWORD C_FINStoSerial0601 (	pFinsMsg	pComFins	)		/* FINSコマンド			*/
{
	pHlkMsg		pSendMsg = &(ComResBuf.serialCommand);		/* SYSWAY	Send	Massage	*/
	BYTE*		pData = pSendMsg->msg;			/* Cモードコマンドバッファのポインタ	*/
	pHlkHead	pHead = (pHlkHead)pSendMsg->msg; 	/* Cモードコマンドバッファ(ヘッダ部)	*/
	WORD		wFCSData;								/* FCSデータ */

/**************************************************************
 *	故障情報読出
 **************************************************************/
	/* ＠、号機No.の格納 */
	pHead->STCODE = '@';
	putDec2( pHead->UNIT, ComResBuf.nodep->goki );

	/* コマンド長の確認                                   */
	/* (※)この時点でコマンドコードは、必ず格納されている */
	if ( pComFins->dataSize > sizeof( tFinsPduCommandCode )  ){ /* 2byte越える */
		return mMakeFinishCode( MRES_FORM_ERR, SRES_COM_LEN_OVER ); /* 0x1001 */
	}

	/* MFコマンド(故障情報読出)の格納 */
	pHead->HEAD[0] = 'M';
	pHead->HEAD[1] = 'F';
	pData += sizeof( tHlkHead );

	/* 『異常解除をしない』の格納 */
	*pData++ = '0';
	*pData++ = '0';

	/* メッセージ長の格納 */
	pSendMsg->msgLen = (DWORD)pData - (DWORD)pSendMsg->msg;

	/* FCSデータの格納 */
	wFCSData = FgwSysway_calcFcs( pSendMsg->msg, pSendMsg->msgLen );
	putHex2( pData, wFCSData );
	pData += 2;

	/* ターミネータの格納 */
	*pData++ = cTerminater;
	*pData++ = cDelimiter;

	/* メッセージ長の格納(+FCS(2)+ターミネータ(2) */
	pSendMsg->msgLen += 4;

	/* 送信バッファへのデータコピー */
	WriteSendSerialData();

/**************************************************************
 *	ステータス読出
 **************************************************************/
	/* MSコマンド(ステータス読出)の格納 */
	pData = pSendMsg->msg;
	pHead = (pHlkHead)pSendMsg->msg;

	/* ＠、号機No.の格納 */
	pHead->STCODE = '@';
	putDec2( pHead->UNIT, ComResBuf.nodep->goki );

	/* MSコマンド(ステータス読出)の格納 */
	pHead->HEAD[0] = 'M';
	pHead->HEAD[1] = 'S';
	pData += sizeof( tHlkHead );

	/* メッセージ長の格納 */
	pSendMsg->msgLen = (DWORD)pData - (DWORD)pHead;

	/* FCSデータの格納 */
	wFCSData = FgwSysway_calcFcs( (BYTE *)pHead, (DWORD)(pData - (BYTE *)pHead) );
	putHex2( pData, wFCSData );
	pData += 2;

	/* ターミネータの格納 */
	*pData++ = cTerminater;
	*pData++ = cDelimiter;

	/* メッセージ長の格納(+FCS(2)+ターミネータ(2) */
	pSendMsg->msgLen += 4;

	/* 送信バッファへのデータコピー */
	WriteSendSerialData();

	return mMakeFinishCode( MRES_OK, SRES_OK );
}

/*************************************************************
 *	0601：コントローラステータスの読出
 *		：SYSWAY response → FINS response
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外(FINSのエラーレスポンス値)
 **************************************************************/
static DWORD C_SerialtoFINS0601(
	pFinsMsg	pComFins,		/* FINSコマンド					*/
	int			FrameIndex		/* レスポンス格納フレーム		*/
	)
{
	pFinsMsg	pResFins = &(ComResBuf.finsResponse);		/* Fins response massege	*/
	BYTE*	pData = ComResBuf.serialResponse.frame[FrameIndex];	/* Cモードコマンド(MF)のレスポンスバッファのポインタ	*/
	int		nInfo;									/* 異常情報格納のワーク	*/
	DWORD	dwRet;
	tFinsPduControllerStatusResponse	response; 	/* コントローラステータスレスポンスバッファ	*/

	/* MRC, SRCの格納 */
	response.responseCode.command.MRC = 0x06;
	response.responseCode.command.SRC = 0x01;

	/* ヘッダコード直後のデータエリア */
	pData += sizeof( tHlkHead );

	/* 終了コード変換 */
	dwRet = HLK_SerialtoFinsEndCode( pData, &response.responseCode.MRES );
	pData += 2;
	if ( dwRet != 0 ) {
		pResFins->dataSize = sizeof ( tFinsPduResponseCode );
		return dwRet;
	}

/**************************************************************
 *	故障情報読出
 **************************************************************/
	/* 運転状態/モードの初期化 */
	response.runStatus = 0x00;
	response.mode = 0x00;

	/* 停止異常情報/継続異常情報の初期化 */
	SETCHANNEL( response.stopInfo, 0x0000 );
	SETCHANNEL( response.continueInfo, 0x0000 );

	/* 故障情報(1ワード目) */
	nInfo = getHex4( pData );
	if ( nInfo & 0x8000 )	response.stopInfo.low		|= 0x40;	/* system error(FALS)	*/
	if ( nInfo & 0x4000 )	response.stopInfo.high		|= 0x02;	/* programu error		*/
	if ( nInfo & 0x0400 )	response.stopInfo.high		|= 0x40;	/* I/O bus error		*/
	if ( nInfo & 0x0200 )	response.continueInfo.high	|= 0x20;	/* JMP error			*/
	if ( nInfo & 0x0100 )	response.stopInfo.high		|= 0x80;	/* memory error			*/
	if ( nInfo & 0x0080 )	response.continueInfo.high	|= 0x80;	/* system error(FAL)	*/
	if ( nInfo & 0x0020 )	response.continueInfo.low	|= 0x10;	/* buttery error		*/
	pData += 4;

	/* 故障情報(2ワード目) */
	nInfo = getHex4( pData );
	if ( nInfo & 0x4000 )	response.stopInfo.high		|= 0x04;	/* I/O configuration error	*/
	if ( nInfo & 0x2000 )	response.stopInfo.high		|= 0x08;	/* I/O nums over			*/
	if ( nInfo & 0x1000 )	response.stopInfo.high		|= 0x01;	/* cycle time over			*/
	if ( nInfo & 0x0800 )	response.continueInfo.high	|= 0x02;	/* I/O compare error		*/
	pData += 4;

	/* FAL/FALS番号 */
	if ( nInfo & 0x00FF ) {
		SETCHANNEL( response.falFalsNumber, ( 0x4100 | ( nInfo & 0x00FF ) ) );
	} else {
		SETCHANNEL( response.falFalsNumber, 0x0000 );
	}

/**************************************************************
 *	ステータス読出
**************************************************************/
	/* Cモードコマンド(MS)のレスポンスバッファのポインタ */
	pData = ComResBuf.serialResponse.frame[FrameIndex+1];

	/* ヘッダコード直後のデータエリア */
	pData += sizeof( tHlkHead );

	/* 終了コード変換 */
	dwRet = HLK_SerialtoFinsEndCode( pData, &response.responseCode.MRES );
	pData += 2;
	if ( dwRet != 0 ) {
		pResFins->dataSize = sizeof ( tFinsPduResponseCode );
		return dwRet;
	}

	/* ステータスデータ */
	nInfo = getHex2( pData );

	/* 運転状態 */
	nInfo &= 0x03;
	if ( nInfo ) {
		response.runStatus = 0x01;	/* 運転状態 */
	} else {
		response.runStatus = 0x00;	/* 停止状態 */
	}

	/* モード */
	switch ( nInfo ) {
		case 0x01:	response.mode = FINS_DEBUG_MODE;	break;
		case 0x02:	response.mode = FINS_RUN_MODE;		break;
		case 0x03:	response.mode = FINS_MONITOR_MODE;	break;
		default:	response.mode = FINS_PROGRAM_MODE;	break;
	}
	pData += 4;

	/* 異常メッセージ */
	if ( pData[3] == cDelimiter ) {	/* メッセージ無し */
		SETCHANNEL( response.existMessage, 0x0000 );
		memset( response.message, cSpace, sizeof( response.message ) );
	} else {
		SETCHANNEL( response.existMessage, 0x0001 );
		memcpy( response.message, pData, sizeof( response.message ) );
	}

	/* メッセージ長の格納 */
	if ( GETCHANNEL( response.existMessage ) == 0x0000 ) {	/* メッセージ無 */
		pResFins->dataSize = sizeof ( tFinsPduControllerStatusResponse ) - sizeof ( response.message );
	} else {									/* メッセージ有 */
		pResFins->dataSize = sizeof ( tFinsPduControllerStatusResponse );
	}

	/* FINSレスポンスの格納 */
	memcpy( pResFins->data, &response, pResFins->dataSize );

	return mMakeFinishCode( MRES_OK, SRES_OK );
}

/*************************************************************
 *	0801：エコーバックテスト
 *		：FINS command → SYSWAY command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外(FINSのエラーレスポンス値)
 **************************************************************/
static DWORD C_FINStoSerial0801 (	pFinsMsg	pComFins	)		/* FINSコマンド			*/
{
	pHlkMsg		pSendMsg = &(ComResBuf.serialCommand);		/* SYSWAY	Send	Massage	*/
	BYTE*		pData = pSendMsg->msg;				/* Cモードコマンドバッファのポインタ	*/
	pHlkHead	pHead = (pHlkHead)pSendMsg->msg; 	/* Cモードコマンドバッファ(ヘッダ部)	*/
	DWORD		dwDataSize = pComFins->dataSize;	/* FINSコマンドデータ	*/
	WORD		wFCSData;							/* FCSデータ */
	int			nTestDataSize;						/* テストデータ長		*/
	int			i;
	tSwayFinsPduEchoBackCommand		command;  		/* エコーバックテストコマンドバッファ	*/

	/* ＠、号機No.の格納 */
	pHead->STCODE = '@';
	putDec2( pHead->UNIT, ComResBuf.nodep->goki );

	/* コマンド長の確認                                   */
	/* (※)この時点でコマンドコードは、必ず格納されている */
	/* (注)0バイトのループバックテストは、以下の動作をする。	*/
	/* FGW-NT版 : CPU Unit    : 正常					*/
	/*          : ETN Unit    : 異常(コマンド長不足)	*/
	/*          : Serial Unit : 異常(コマンド長不足)	*/
	/*    CS1   : CPU Unit    : 異常(コマンド長不足)	*/
	/*          : *** Unit    : 異常(コマンド長不足)	*/
	/*    CVM1  : CPU Unit    : 正常					*/
	/*          : CLK Unit    : 異常(コマンド長不足)	*/
	if ( dwDataSize <= sizeof( tFinsPduCommandCode )  ){ /* 2byte以内 */
		return mMakeFinishCode( MRES_FORM_ERR, SRES_COM_LEN_LESS );	/* 0x1002 */
	}
	if ( dwDataSize > sizeof( tSwayFinsPduEchoBackCommand ) ){		/* 63byteを越える(キャラクタ送信122文字) */
		return mMakeFinishCode( MRES_FORM_ERR, SRES_COM_LEN_OVER );	/* 0x1001 */
	}

	/* FINSコマンドのデータ保持 */
	memcpy( &command, pComFins->data, dwDataSize );

	/* TSコマンド(テスト)の格納 */
	pHead->HEAD[0] = 'T';
	pHead->HEAD[1] = 'S';
	pData += sizeof( tHlkHead );

	/* テストデータのコピー */
	nTestDataSize = dwDataSize - sizeof( tFinsPduCommandCode );
	for ( i = 0; i < nTestDataSize; i++ ){
		*pData++ = BINtoASC( ( command.testData[i] & 0xF0 ) >> 4 );
		*pData++ = BINtoASC( command.testData[i] & 0x0F );
	}

	/* メッセージ長の格納 */
	pSendMsg->msgLen = (DWORD)pData - (DWORD)pSendMsg->msg;

	/* FCSデータの格納 */
	wFCSData = FgwSysway_calcFcs( pSendMsg->msg, pSendMsg->msgLen );
	putHex2( pData, wFCSData );
	pData += 2;

	/* ターミネータの格納 */
	*pData++ = cTerminater;
	*pData++ = cDelimiter;

	/* メッセージ長の格納(+FCS(2)+ターミネータ(2) */
	pSendMsg->msgLen += 4;

	/* 送信バッファへのデータコピー */
	WriteSendSerialData();

	return mMakeFinishCode( MRES_OK, SRES_OK );
}


/*************************************************************
 *	0801：エコーバックテスト
 *		：SYSWAY response → FINS response
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外(FINSのエラーレスポンス値)
 **************************************************************/
static DWORD C_SerialtoFINS0801(
	pFinsMsg	pComFins,		/* FINSコマンド					*/
	int			FrameIndex		/* レスポンス格納フレーム		*/
	)
{
	BYTE*	pData = ComResBuf.serialResponse.frame[FrameIndex];		  	/* Cモードコマンドのレスポンスバッファのポインタ	*/
	int		nTestDataSize = ComResBuf.serialResponse.frameLen[FrameIndex];	/* テストデータ長		*/
	int		i;
	tSwayFinsPduEchoBackResponse	response;		/* エコーバックテストレスポンスバッファ	*/

	/* MRC, SRCの格納 */
	response.responseCode.command.MRC = 0x08;
	response.responseCode.command.SRC = 0x01;

	/* 終了コードの格納 */
	response.responseCode.MRES = MRES_OK;
	response.responseCode.MRES = SRES_OK;
	pData += sizeof( tHlkHead );

	/* テストデータのコピー */
	nTestDataSize -= ( sizeof( tHlkHead ) + 4 );	/* FCS(2)+ターミネータ(2) */
	nTestDataSize /= 2;								/* ASCII → BIN (SIZE) */
	for ( i = 0; i < nTestDataSize; i++ ){
		response.testData[i] = ASCtoBIN( *pData, *(pData+1) );
		pData += 2;
	}

	/* メッセージ長の格納 */
	ComResBuf.finsResponse.dataSize = sizeof( tFinsPduResponseCode ) + nTestDataSize;

	/* FINSレスポンスの格納 */
	memcpy( ComResBuf.finsResponse.data, &response, ComResBuf.finsResponse.dataSize );

	return mMakeFinishCode( MRES_OK, SRES_OK );
}

/*************************************************************
 *	0B01：アボート
 *		：FINS command → SYSWAY command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外(FINSのエラーレスポンス値)
 **************************************************************/
static DWORD C_FINStoSerial0B01 (	pFinsMsg	pComFins	)		/* FINSコマンド			*/
{
	pHlkMsg		pSendMsg = &(ComResBuf.serialCommand);		/* SYSWAY	Send	Massage	*/
	BYTE*		pData = pSendMsg->msg;			/* Cモードコマンドバッファのポインタ	*/
	pHlkHead	pHead = (pHlkHead)pSendMsg->msg; 	/* Cモードコマンドバッファ(ヘッダ部)	*/
	DWORD		dwDataSize = pComFins->dataSize;		/* FINSコマンドデータ	*/
	WORD		wFCSData;								/* FCSデータ */

	/* ＠、号機No.の格納 */
	pHead->STCODE = '@';
	putDec2( pHead->UNIT, ComResBuf.nodep->goki);

	/* コマンド長の確認                                   */
	/* (※)この時点でコマンドコードは、必ず格納されている */
	if ( dwDataSize > sizeof( tFinsPduCommandCode )  ){ /* 2byte越える */
		return mMakeFinishCode( MRES_FORM_ERR, SRES_COM_LEN_OVER ); /* 0x1001 */
	}

	/* XZコマンド(アボート)の格納 */
	pHead->HEAD[0] = 'X';
	pHead->HEAD[1] = 'Z';
	pData += sizeof( tHlkHead );

	/* メッセージ長の格納 */
	pSendMsg->msgLen = (DWORD)pData - (DWORD)pSendMsg->msg;

	/* FCSデータの格納 */
	wFCSData = FgwSysway_calcFcs( pSendMsg->msg, pSendMsg->msgLen );
	putHex2( pData, wFCSData );
	pData += 2;

	/* ターミネータの格納 */
	*pData++ = cTerminater;
	*pData++ = cDelimiter;

	/* メッセージ長の格納(+FCS(2)+ターミネータ(2) */
	pSendMsg->msgLen += 4;

	/* 送信バッファへのデータコピー */
	WriteSendSerialData();

	return mMakeFinishCode( MRES_OK, SRES_OK );
}

/*************************************************************
 *	0B01：アボート
 *		：SYSWAY response → FINS response
 * (※)アボートのレスポンスは、存在しません。
 **************************************************************/


/*************************************************************
 *	変数種別に対するアドレスチェック(0x2301で使用する)
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外(FINSのエラーレスポンス値)
 **************************************************************/
static DWORD C_AreaCheck(
	pFinsVariable	pParam,				/* FINS変数読出/変数書込のパラメータ情報(変数種別,開始アドレス,要素数)	*/
	int *nIndex							/* 指定変数種別に対するエリア情報インデックス	*/
	)
{
	BOOL		bStartAddress = FALSE;		/* 開始アドレス範囲外判定用フラグ */
	BOOL		bTypeMatch = FALSE;			/* 変数種別判定用フラグ		*/
	WORD		wFinsOffset;				/*     オフセット			*/
	WORD		wFinsSize;					/*     サイズ				*/
	WORD		wSectionCnt;				/* セクション検索用カウンタ */
	WORD		wAddr;						/* アドレス格納領域(終了アドレス) */
	WORD		wParamOffset = GETCHANNEL(pParam->var.offset);		/*     オフセット			*/
	WORD		wParamSize = GETCHANNEL(pParam->factor);			/*     サイズ				*/

	for ( wSectionCnt = 0; wSectionCnt < gInfoRecs; wSectionCnt++ ) {
		BYTE			typ = gInfo[wSectionCnt].finsTyp;
		if ( (pParam->var.type == typ)
		||   ( ( (typ == 0x80) || (typ == 0xB0) ) && ( (pParam->var.type & 0x3F) == (typ & 0x3f) ) )
		){
			bTypeMatch = TRUE;
			wFinsOffset = gInfo[wSectionCnt].finsOfs;
			wFinsSize   = gInfo[wSectionCnt].finsFct;

			/* 開始アドレスチェック */
			if ( ( wParamOffset >= wFinsOffset ) &&
				 ( wParamOffset < ( wFinsOffset + wFinsSize ) ) ) {
				bStartAddress = TRUE;
				break;
			}
		}
	}
	if ( bTypeMatch == FALSE ){		/* 変数種別なし */
		return mMakeFinishCode( MRES_PARA_ERR, SRES_NO_KIND );	/* 0x1101	*/
	}

	if ( bStartAddress == FALSE ){	/* 開始アドレス範囲外 */
		return mMakeFinishCode( MRES_PARA_ERR, SRES_START_ADDR_ERR );	/* 0x1103	*/
	}

	if ( strncmp((char *)gInfo[wSectionCnt].hlkArea, "CIO ", 4)
	  && strncmp((char *)gInfo[wSectionCnt].hlkArea, "TIM ", 4)
	  && strncmp((char *)gInfo[wSectionCnt].hlkArea, "CNT ", 4) ){
		return mMakeFinishCode( MRES_PARA_ERR, SRES_START_ADDR_ERR );	/* 0x1103	*/
	}

	/* 終了アドレスチェック */
	wAddr = wParamOffset + wParamSize;
	if ( ( wAddr <  wFinsOffset ) || ( wAddr > ( wFinsOffset + wFinsSize ) ) ) {
		return mMakeFinishCode( MRES_PARA_ERR, SRES_ADDR_RANGE_ERR );	/* 0x1104	*/
	}
	/* 最大サイズチェック */
	if ( wParamSize > CMDLEN010X_MAX ) {	/* check parameter size		*/
		return mMakeFinishCode( MRES_OTHER_ERR, SRES_ADDR_OVERLAP );	/* 0x0206	*/
	}

	/* 変数種別に対するエリア情報インデックスの格納 */
	*nIndex = wSectionCnt;

	return 0 ;
}
/*************************************************************
 *	2301：強制セット・リセット(T/Cフラグ用)
 *		：FINS command → SYSWAY command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外(FINSのエラーレスポンス値)
 **************************************************************/
static DWORD C_FINStoSerial2301_KSR(	pFinsMsg	pComFins	)	/* FINSコマンド			*/
{
	pHlkMsg		pSendMsg = &(ComResBuf.serialCommand);		/* SYSWAY	Send	Massage	*/
	BYTE*		pData = pSendMsg->msg;				/* Cモードコマンドバッファのポインタ	*/
	pHlkHead	pHead = (pHlkHead)pSendMsg->msg; 	/* Cモードコマンドバッファ(ヘッダ部)	*/
	DWORD		dwDataSize = pComFins->dataSize;	/* FINSコマンドデータ					*/
	WORD		wFCSData;							/* FCSデータ							*/
	tFinsPduSetResetCommand	command;				/* 強制セット/ リセットコマンドバッファ */
	WORD		wOffset;							/* オフセットアドレス					*/
	BOOL		bCS1 = FALSE;						/* コントローラ確認フラグ (TRUE:CS1, FALSE:not CS1)	*/
	DWORD		dwRet;								/* エリアチェックの戻り値	*/
	int			nIndex;								/* エリア情報のインデックス(swaycnvt.dat)	*/

	/* コントローラ情報の確認(CS1) */
	if ( 'S' == ComResBuf.nodep->controller[1] ){
		bCS1 = TRUE;
	}

	/* コマンド長の確認                                   */
	/* (※)この時点でコマンドコードは、必ず格納されている */
	/* (注)一度に単一の接点しかアクセスできない(KR,KSの制限) */
	if ( dwDataSize > sizeof( tFinsPduSetResetCommand ) ){ /* 10byte越える */
		return mMakeFinishCode( MRES_FORM_ERR, SRES_COM_LEN_OVER );	/* 0x1001 */
	}
	if ( dwDataSize < sizeof( tFinsPduSetResetCommand ) ){ /* 10byte未満 */
		return mMakeFinishCode( MRES_FORM_ERR, SRES_COM_LEN_LESS );	/* 0x1002 */
	}

	/* FINSコマンドのデータ保持 */
	memcpy( &command, pComFins->data, dwDataSize );

	/* アクセスエリアチェック(アドレス、サイズ) */
	dwRet = C_AreaCheck( (pFinsVariable)&pComFins->data[6], &nIndex );
	if ( dwRet ){
		return dwRet;
	}

	/* 要素数の確認 */
	if ( GETCHANNEL( command.num ) != 1 ){
		return mMakeFinishCode( MRES_FORM_ERR, SRES_CNT_NO_MATCH );	/* 0x1003 */
	}

	/* ＠、号機No.の格納 */
	pHead->STCODE = '@';
	putDec2( pHead->UNIT, ComResBuf.nodep->goki );

	/* KSコマンド(強制セット)/KRコマンド(強制リセット)の格納 */
	switch ( GETCHANNEL( command.setReset ) ){
	case 0x0000:	/* 強制リセット */
	case 0x4000:	/* 通常リセット */
		pHead->HEAD[0] = 'K';
		pHead->HEAD[1] = 'R';
		break;
	case 0x0001:	/* 強制セット */
	case 0x4001:	/* 通常セット */
		pHead->HEAD[0] = 'K';
		pHead->HEAD[1] = 'S';
		break;
	default:
		return mMakeFinishCode( MRES_PARA_ERR, SRES_PARA_ERR );	/* 0x110C */
	}
	pData += sizeof( tHlkHead );

	wOffset = GETCHANNEL( command.varInfo.offset );
	/* セット対象の格納 */
	switch ( command.varInfo.type ) {	 /* 変数種別 */
	case 0x00:	/* ＣＩＯエリア            */
		break;

	case 0x30:	/* ＣＩＯエリア(CS1モード) */
	case 0x31:	/* ＷＲエリア(CS1モード) */
	case 0x32:	/* ＨＲエリア(CS1モード) */
	case 0x09:	/* タイマ / カウンタ(CS1モード) */
		if ( bCS1 == FALSE ){
			return mMakeFinishCode( MRES_PARA_ERR, SRES_NO_KIND );	/* 0x1101 */
		}
		break;

	case 0x01:	/* タイマ / カウンタ            */
		/* Bit位置は、00固定(KR,KSの制限) */
		if ( command.varInfo.relay != 0 ){
			return mMakeFinishCode( MRES_PARA_ERR, SRES_ADDR_RANGE_ERR );	/* 0x1104 */
		}
		break;

	default:
		return mMakeFinishCode( MRES_PARA_ERR, SRES_NO_KIND );	/* 0x1101 */
	}

	/* エリア名称の格納 */
	*pData++ = gInfo[nIndex].hlkArea[0];
	*pData++ = gInfo[nIndex].hlkArea[1];
	*pData++ = gInfo[nIndex].hlkArea[2];
	*pData++ = gInfo[nIndex].hlkArea[3];

	/* チャネル番号の格納 */
	wOffset -= gInfo[nIndex].finsOfs;
	putDec4( pData, wOffset );
	pData += 4;

	/* ビットの格納 */
	putDec2( pData, command.varInfo.relay );
	pData += 2;

	/* メッセージ長の格納 */
	pSendMsg->msgLen = (DWORD)pData - (DWORD)pSendMsg->msg;

	/* FCSデータの格納 */
	wFCSData = FgwSysway_calcFcs( pSendMsg->msg, pSendMsg->msgLen );
	putHex2( pData, wFCSData );
	pData += 2;

	/* ターミネータの格納 */
	*pData++ = cTerminater;
	*pData++ = cDelimiter;

	/* メッセージ長の格納(+FCS(2)+ターミネータ(2) */
	pSendMsg->msgLen += 4;

	/* 送信バッファへのデータコピー */
	WriteSendSerialData();

	return mMakeFinishCode( MRES_OK, SRES_OK );
}


/*************************************************************
 *	2301：強制セット・リセット
 *		：FINS command → SYSWAY command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外(FINSのエラーレスポンス値)
 **************************************************************/
static DWORD C_FINStoSerial2301 (	pFinsMsg	pComFins	)	/* FINSコマンド			*/
{
	pHlkMsg		pSendMsg = &(ComResBuf.serialCommand);		/* SYSWAY	Send	Massage	*/
	DWORD		dwRet;			/* 戻り値	*/

	pSendMsg->frameCount = 0;
	pSendMsg->frameIndex = 0;
	idx2301 = idx2301bk = 0;

	if ( (pComFins->data[6] == 0x01) || (pComFins->data[6] == 0x09) ){
		/* 強制セットで実施 */
		dwRet = C_FINStoSerial2301_KSR( pComFins );
		DBG_PRINT2( "C_FINStoSerial2301(): T/C flag: dwRet=%04X\n",dwRet );
	}else{
		tFinsMsg	cmdbuf;								/* 0101/0102変換用コマンドバッファ		*/
		int			cmdNum;								/* 書込要素数 */
		int			cmdLen;								/* 書込要素数から期待されるFINSコマンド長 */

		cmdNum = GETCHANNEL( ((pFinsPduSetResetCommand)(pComFins->data))->num );
		cmdLen = sizeof( tFinsPduSetResetCommand ) + 6 * (cmdNum - 1);

		/* コマンド長の確認                                   */
		/* (※)この時点でコマンドコードは、必ず格納されている */
		if ( pComFins->dataSize < cmdLen ){
			return mMakeFinishCode( MRES_FORM_ERR, SRES_COM_LEN_LESS );	/* 0x1002 */
		}
		if ( pComFins->dataSize > cmdLen ){
			/* 要素数分よりもコマンド長が長い */
			return mMakeFinishCode( MRES_FORM_ERR, SRES_COM_LEN_OVER );	/* 0x1001 */
		}
		/* 要素数の確認 */
		if ( cmdNum > 255 ){
			return mMakeFinishCode( MRES_FORM_ERR, SRES_CNT_NO_MATCH );	/* 0x1003 */
		}

		/* ビット位置指定の範囲 */
		if ( pComFins->data[9] >= 16 ){
			return mMakeFinishCode(MRES_PARA_ERR, SRES_FORM_ERR );	/* 0x1104 */
		}

		/* フレーム０にチャネル読出コマンドを作成 */
		cmdbuf.data[0] = 0x01;
		cmdbuf.data[1] = 0x01;
		cmdbuf.data[2] = pComFins->data[6] | 0x80;	/* デバイス種別 */
		cmdbuf.data[3] = pComFins->data[7];			/* CH番号H */
		cmdbuf.data[4] = pComFins->data[8];			/* CH番号L */
		cmdbuf.data[5] = 0x00;						/* 接点番号 */
		cmdbuf.data[6] = 0x00;						/* 読出ワード数H */
		cmdbuf.data[7] = 0x01;						/* 読出ワード数L */
		cmdbuf.dataSize = sizeof ( tFinsPduReadCommand );
		dwRet = C_FINStoSerial0101( &cmdbuf );
		DBG_PRINT2( "C_FINStoSerial2301(): through: dwRet=%04X\n",dwRet );
	}
	return dwRet;
}



/*************************************************************
 *	2301：変数エリアの接点通知
 *		：SYSWAY response → FINS response
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外(FINSのエラーレスポンス値)
 **************************************************************/
EXPORT DWORD C_SerialtoFINS2301(void)	/* FINSコマンド					*/
{
	tSwayFinsPduReadVariableResponse	response; 		/* 変数エリアの読出レスポンスバッファ		*/
	tFinsMsg							cmdbuf;			/* 0101/0102変換用コマンドバッファ			*/
	pHlkHead	pHead;									/* Cモードコマンド(R*)のレスポンスバッファのポインタ	*/
	BYTE*		pData;									/* Cモードコマンド(R*)のレスポンスバッファのポインタ	*/
	BYTE*		pResData;						 		/* 読出データ格納領域						*/
	BYTE*		pSETchs;								/* 変更チャネル位置情報：多チャネル通知用 */
	int			nReadCnt;								/* 読出要素数								*/
	int			nCnvData;								/* チャネルデータコンバート用バッファ		*/
	int			nIndex;
	DWORD		dwRet;
	int			FrameIndex = ComResBuf.serialCommand.frameIndex;

	DBG_PRINT2( "C_SerialtoFINS2301(): FrameIndex=%d\n", FrameIndex );
	pHead = (pHlkHead)ComResBuf.serialCommand.frame[0];
	nIndex = 1;

	ComResBuf.finsResponse.data[0] = 0x23;
	ComResBuf.finsResponse.data[1] = 0x01;
	ComResBuf.finsResponse.dataSize = sizeof( tFinsPduResponseCode );

	if ( pHead->HEAD[0] != 'S' ){
		/* リトライ前の場合 */
		DBG_PRINT2( "C_SerialtoFINS2301(): before Retry\n", FrameIndex );
		if ( pHead->HEAD[0] != 'K' ){
			/* T/Cフラグ以外へのワード単位R/W読替処理での通知時 */
			DBG_PRINT( "C_SerialtoFINS2301(): not KSR: FrameIndex++\n" );
			FrameIndex++;
			nIndex = 0;
		}else{
			/* T/CフラグへのKS/KRでの通知時 */
			DBG_PRINT( "C_SerialtoFINS2301(): KSR:\n" );
		}
	}else{
		/* リトライ後 */
		DBG_PRINT2( "C_SerialtoFINS2301(): after Retry\n", FrameIndex );
		if ( FrameIndex == 2 ){
			/* フレーム１のレスポンス確認時 */
			pHead = (pHlkHead)ComResBuf.serialCommand.frame[1];
			if ( pHead->HEAD[0] == 'K' ){
				/* KS/KRコマンド */
				DBG_PRINT( "C_SerialtoFINS2301(): KSR: FrameIndex++\n" );
				FrameIndex = 3;
				nIndex = 0;
			}
		}
	}

	DBG_PRINT3( "C_SerialtoFINS2301(): cnverted: FrameIndex=%d; nIndex=%d\n", FrameIndex, nIndex );

	switch ( FrameIndex ){
	case 1:		/* モード切換[RUN→MON] */
		dwRet = C_SerialtoFINSXXXX( &ComResBuf.finsCommand, 0  );
		DBG_PRINT2( "C_SerialtoFINS2301(): ChgMode[RUN-MON] dwRet=%04X\n",dwRet );
		break;

	case 2:		/* CH読出コマンド→正常時は続けてCH書込コマンドを作成 */
		DBG_PRINT( "C_SerialtoFINS2301(): Read 1Ch\n" );

		pData = ComResBuf.serialResponse.frame[nIndex];
		pHead = (pHlkHead)pData;
		pResData = &response.data[0];

		/* ヘッダコード直後のデータエリア */
		pData += sizeof( tHlkHead );

		/* 終了コード変換 */
		dwRet = HLK_SerialtoFinsEndCode( pData, &response.responseCode.MRES);
		DBG_PRINT2( "C_SerialtoFINS2301(): RSP of Read 1Ch=%04X\n", dwRet );
		if ( dwRet != 0 ) {
			return dwRet;
		}
		pData += 2;
		/* データ部分の長さを取得 */
		nReadCnt = (int)(ComResBuf.serialResponse.frameLen[nIndex] - sizeof(tHlkHead) - 6);
		DBG_PRINT2( "C_SerialtoFINS2301(): LEN of Read 1Ch=%d\n", nReadCnt );
		/* データ長のチェックとデータ変換 */
		if ( pHead->HEAD[1] == 'G' ) {
			/* RG(タイマ/カウンタ読出)コマンドでは、１文字／要素 */
			if ( nReadCnt != 1 ){
				/* 読出長は１要素固定なので、データ部分１文字以外はエラー */
				return 0x0303;
			}
			/* RG(タイマ/カウンタフラグ) */
			pResData[0] = pData[1] & 1;
		} else {
			/* RG以外のコマンドでは、４文字／要素 */
			if ( nReadCnt != 4 ){
				/* 読出長は１要素固定なので、データ部分４文字以外はエラー */
				return 0x0303;
			}
			/* RG以外 Dec→ Hex */
			nCnvData = getHex4( pData );
			pResData[0] = (nCnvData >> 8) & 0xFF;
			pResData[1] =  nCnvData       & 0xFF;
		}

		pSETchs = ComResBuf.finsCommand.data + 4 + (idx2301 * 6);
		/* フレーム２にチャネル書込コマンドを作成 */
		cmdbuf.data[0] = 0x01;
		cmdbuf.data[1] = 0x02;
		cmdbuf.data[2] = pSETchs[2];		/* デバイス種別 */
		cmdbuf.data[3] = pSETchs[3];		/* CH番号H */
		cmdbuf.data[4] = pSETchs[4];		/* CH番号L */
		cmdbuf.data[5] = 0x00;				/* 接点番号 */
		cmdbuf.data[6] = 0x00;				/* 読出ワード数H */
		cmdbuf.data[7] = 0x01;				/* 読出ワード数L */
		cmdbuf.data[8] = pResData[0];		/* 書込データ１H */
		cmdbuf.data[9] = pResData[1];		/* 書込データ１L */
		cmdbuf.dataSize = 10;
		DBG_PRINT3( "C_SerialtoFINS2301(): Read 1Ch: data=%02X%02X\n", cmdbuf.data[8], cmdbuf.data[9] );
		/* 接点書替(直前のＣＨ読出値にAND/ORで接点状態を変更) */
		DBG_PRINT4( "C_SerialtoFINS2301(): make write data: idx2301=%d/%d: bk=%d\n", idx2301, ComResBuf.finsCommand.data[3], idx2301bk );
		for ( idx2301bk = idx2301; idx2301 < ComResBuf.finsCommand.data[3]; idx2301++ ){
		  	/* 同じチャネルかを確認 */
			if ( (cmdbuf.data[2] != pSETchs[2])
			  || (cmdbuf.data[3] != pSETchs[3])
			  || (cmdbuf.data[4] != pSETchs[4]) ){
			  	/* 違うチャネルなので抜ける */
			  	break;
			}
			if ( pSETchs[5] >= 16 ){
				/* ビット位置指定の範囲 */
				return mMakeFinishCode(MRES_PARA_ERR, SRES_FORM_ERR );	/* 0x1104 */
			}
			if ( pSETchs[1] & 0x01 ){
				/* SET */
				if ( pSETchs[5] < 8){
					cmdbuf.data[9] |= (1<< pSETchs[5]);
				}else{
					cmdbuf.data[8] |= (1<<(pSETchs[5] & 7));
				}
			}else{
				/* RST */
				if ( pSETchs[5] < 8){
					cmdbuf.data[9] &= ~(1<< pSETchs[5]);
				}else{
					cmdbuf.data[8] &= ~(1<<(pSETchs[5] & 7));
				}
			}
			pSETchs += 6;
		}
		DBG_PRINT2( "C_SerialtoFINS2301(): make write data: ++idx2301=%d\n", idx2301 );
		cmdbuf.data[2] |= 0x80;	/* デバイス種別をワード単位に変更 */
		DBG_PRINT3( "C_SerialtoFINS2301(): Write1Ch: data=%02X%02X\n", cmdbuf.data[8], cmdbuf.data[9] );
		dwRet = C_FINStoSerial0102( &cmdbuf );
		DBG_PRINT4( "C_SerialtoFINS2301(): Write1Ch: data=%02X%02X-dwRet=%04X\n", cmdbuf.data[8], cmdbuf.data[9], dwRet );
		break;

	case 3:		/* CH単位書込 */
		dwRet = C_SerialtoFINSXXXX( &ComResBuf.finsCommand, nIndex + 1 );
		DBG_PRINT2( "C_SerialtoFINS2301(): Write 1Ch: dwRet=%04X\n",dwRet );
		if ( !dwRet ){
			/* 正常終了なら、次の書込要素についての1CH読出を行う */
			DBG_PRINT4( "C_SerialtoFINS2301(): Write OK!: idx2301=%d/%d: bk=%d\n", idx2301, ComResBuf.finsCommand.data[3], idx2301bk );
			if ( idx2301 < ComResBuf.finsCommand.data[3] ){
				ComResBuf.serialCommand.frameCount = 0;
				ComResBuf.serialCommand.frameIndex = 0;
				ComResBuf.serialResponse.frameCount = 0;
				ComResBuf.serialResponse.frameIndex = 0;
				pSETchs = ComResBuf.finsCommand.data + 4 + (idx2301 * 6);
				if ( pSETchs[5] >= 16 ){
					DBG_PRINT( "C_SerialtoFINS2301(): make next read 1CH: dwRet=1104\n" );
					return mMakeFinishCode(MRES_PARA_ERR, SRES_FORM_ERR );	/* 0x1104 */
				}

				/* フレーム０にチャネル読出コマンドを作成 */
				cmdbuf.data[0] = 0x01;
				cmdbuf.data[1] = 0x01;
				cmdbuf.data[2] = pSETchs[2] | 0x80;		/* デバイス種別 */
				cmdbuf.data[3] = pSETchs[3];			/* CH番号H */
				cmdbuf.data[4] = pSETchs[4];			/* CH番号L */
				cmdbuf.data[5] = 0x00;					/* 接点番号 */
				cmdbuf.data[6] = 0x00;					/* 読出ワード数H */
				cmdbuf.data[7] = 0x01;					/* 読出ワード数L */
				cmdbuf.dataSize = sizeof( tFinsPduReadCommand );
				dwRet = C_FINStoSerial0101( &cmdbuf );
				DBG_PRINT2( "C_SerialtoFINS2301(): make next read 1CH: dwRet=%04X\n", dwRet );
			}
		}else{
			DBG_PRINT4( "C_SerialtoFINS2301(): idx2301=%d/%d: reset to bk=%d\n", idx2301, ComResBuf.finsCommand.data[3], idx2301bk );
			idx2301 = idx2301bk;
		}
		break;
	}
	return dwRet;
}

/*************************************************************
 *	2302：強制セット・リセット解除(全て解除)
 *		：FINS command → SYSWAY command
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外(FINSのエラーレスポンス値)
 **************************************************************/
static DWORD  C_FINStoSerial2302 (	pFinsMsg	pComFins	)	/* FINSコマンド			*/
{
	pHlkMsg		pSendMsg = &(ComResBuf.serialCommand);		/* SYSWAY	Send	Massage	*/
	BYTE*		pData = pSendMsg->msg;				/* Cモードコマンドバッファのポインタ	*/
	pHlkHead	pHead = (pHlkHead)pSendMsg->msg; 	/* Cモードコマンドバッファ(ヘッダ部)	*/
	DWORD		dwDataSize = pComFins->dataSize;		/* FINSコマンドデータ	*/
	WORD		wFCSData;								/* FCSデータ */

	/* ＠、号機No.の格納 */
	pHead->STCODE = '@';
	putDec2( pHead->UNIT, ComResBuf.nodep->goki );

	/* コマンド長の確認                                   */
	/* (※)この時点でコマンドコードは、必ず格納されている */
	if ( dwDataSize > sizeof( tFinsPduCommandCode )  ){ /* 2byteを越える */
		return mMakeFinishCode( MRES_FORM_ERR, SRES_COM_LEN_OVER );	/* 0x1001 */
	}

	/* KCコマンド(強制セット/リセット解除)の格納 */
	pHead->HEAD[0] = 'K';
	pHead->HEAD[1] = 'C';
	pData += sizeof( tHlkHead );

	/* メッセージ長の格納 */
	pSendMsg->msgLen = pData - pSendMsg->msg;

	/* FCSデータの格納 */
	wFCSData = FgwSysway_calcFcs(pSendMsg->msg, pSendMsg->msgLen);
	putHex2( pData, wFCSData);
	pData += 2;

	/* ターミネータの格納 */
	*pData++ = cTerminater;
	*pData++ = cDelimiter;

	/* メッセージ長の格納(+FCS(2)+ターミネータ(2) */
	pSendMsg->msgLen += 4;

	/* 送信バッファへのデータコピー */
	WriteSendSerialData();

	return mMakeFinishCode( MRES_OK, SRES_OK );
}

/*************************************************************
 *	2302：強制セット・リセット解除(全て解除)
 *		：SYSWAY response → FINS response
 * (※)共通処理の C_SerialtoFINSXXXX() 参照のこと。
 **************************************************************/

/*	+	+	+	+	+	+	+	+	+	+	+	+	+	+	+	+	+	+	+	+	+	+	+	+*/
/*	+	+	+	+	+	+	+	+	+	+	+	+	+	+	+	+	+	+	+	+	+	+	+	+*/
/*	+	+	+	+	+	+	+	+	+	+	+	+	+	+	+	+	+	+	+	+	+	+	+	+*/

/*************************************************************
 *	FINSコマンドフレームからSYSWAYコマンドフレームを生成する。

 *------------------------------------------------------------
 *	戻り値 : 正常 : 0

 *			 異常 : 0以外(FINSのエラーレスポンス値)
 **************************************************************/
EXPORT DWORD C_FINStoSerial(void)
{
	pFinsMsg	pComFins = &(ComResBuf.finsCommand);		/* FINS		command	Massege	*/
	DWORD		dwRet;	

	/* 中継ネットワーク使用の確認(SYSWAYでの中継は不可能) */
	if ( mTestProperty(pComFins->head.gwPci, C_PROPERTY_TO_OTHER_NET) == TRUE ){
		return mMakeFinishCode( MRES_BIT_RELAYERROR | MRES_ROUTE_ERR, SRES_RT_TBL_ERR );	/* 8501 */
	}

#if defined(DEBUG_HLK_FINSCMD)
	/* 届いたFINSコマンドを表示 */
	{
		int i;
		int imax = pComFins->dataSize;

		DBG_PRINTF("Fcmd:");
		for(i=0; i<imax; ++i) {
			DBG_PRINTF("%2.2X ",(int) pComFins->data[i]);
		}
		DBG_PRINTF("\n");
	}
#endif

	switch ( mMakeCommandCode( pComFins->data[0], pComFins->data[1] ) ) {
	case 0x0101:	dwRet = C_FINStoSerial0101( pComFins );	break;	// 2301コマンドからも呼び出される
	case 0x0102:	dwRet = C_FINStoSerial0102( pComFins );	break;	// 2301コマンドからも呼び出される
	case 0x0110:	dwRet = C_FINStoSerial0110( pComFins );	break;	// 0104コマンドからも呼び出される
	case 0x0111:	dwRet = C_FINStoSerial0111( pComFins );	break;	// 0104コマンドからも呼び出される

	case 0x0401:	dwRet = C_FINStoSerial0401( pComFins );	break;	//以下はここからしか呼び出されない
	case 0x0402:	dwRet = C_FINStoSerial0402( pComFins );	break;
	case 0x0501:	dwRet = C_FINStoSerial0501( pComFins );	break;
	case 0x0601:	dwRet = C_FINStoSerial0601( pComFins );	break;
	case 0x0801:	dwRet = C_FINStoSerial0801( pComFins );	break;
	case 0x0B01:	dwRet = C_FINStoSerial0B01( pComFins );	break;
	case 0x2302:	dwRet = C_FINStoSerial2302( pComFins );	break;
	default:		dwRet = mMakeFinishCode( MRES_NO_DEF_ERR, SRES_NO_DEF_COM );break;

	/* 複数のFINSコマンド・レスポンスを用いて処理します */
	case 0x0104:	dwRet = C_FINStoSerial0104( pComFins );	break;
	case 0x2301:	dwRet = C_FINStoSerial2301( pComFins );	break;
	}

#if defined(DEBUG_HLK_RUT)
	{
		pHlkMsg		pSendMsg = &(ComResBuf.serialCommand);		/* SYSWAY	Send	Massage	*/
		int i;
		int f;
		int imax;
		int fmax = pSendMsg->frameCount;

		DBG_PRINTF("Sres:fc=%d\n", fmax);
		for(f=0; f<fmax; f++) {
			DBG_PRINTF("Scmd:f[%d]", f);
			imax = pSendMsg->frameLen[f];
			for(i=0; i<imax; i++) {
				DBG_PRINTF("%c",(int) pSendMsg->frame[f][i] );
			}
			DBG_PRINTF("\n");
		}
	}
#endif


	return dwRet;
}

/*************************************************************
 *	SYSWAYレスポンスフレームからFINSレスポンスフレームを生成する。
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : 0以外(FINSのエラーレスポンス値)

 **************************************************************/
EXPORT DWORD C_SerialtoFINS(void)
{
	pFinsMsg	pComFins = &(ComResBuf.finsCommand);		/* Fins	command	massege		*/
	DWORD		dwRet;

#if defined(DEBUG_HLK_RUT)
	{
		int i;
		int f;
		int imax;
		int fmax = ComResBuf.serialResponse.frameCount;

		DBG_PRINTF("Srsp:fc=%d\n", fmax);
		for(f=0; f<fmax; f++) {
			DBG_PRINTF("Srsp:f[%d]", f);
			imax = ComResBuf.serialResponse.frameLen[f];
			for(i=0; i<imax; i++) {
				DBG_PRINTF("%c",(int) ComResBuf.serialResponse.frame[f][i] );
			}
			DBG_PRINTF("\n");
		}
	}
#endif

	switch ( mMakeCommandCode( pComFins->data[0], pComFins->data[1] ) ) {
	case 0x0101:	dwRet = C_SerialtoFINS0101( pComFins, 0  );	break;
	case 0x0110:	dwRet = C_SerialtoFINS0110( pComFins, 0  );	break;
	case 0x0111:	dwRet = C_SerialtoFINS0111( pComFins, 0  );	break;

	case 0x0501:	dwRet = C_SerialtoFINS0501( pComFins, 0  );	break;
	case 0x0601:	dwRet = C_SerialtoFINS0601( pComFins, 0  );	break;
	case 0x0801:	dwRet = C_SerialtoFINS0801( pComFins, 0  );	break;

	case 0x2302:
	case 0x0102:
	case 0x0401:
	case 0x0402:
	case 0x2203:	dwRet = C_SerialtoFINSXXXX( pComFins, 0  );	break;
	default:
		dwRet = mMakeFinishCode(MRES_NO_DEF_ERR, SRES_NO_DEF_COM);	/* 0401 未定義コマンド */
		break;

	/* 複数のFINSコマンド・レスポンスを用いて処理します */
	case 0x0104:	dwRet = C_SerialtoFINS0104( pComFins, 0  );	break;
	case 0x2301:	dwRet = C_SerialtoFINS2301(); break;
	}

#if defined(DEBUG_HLK_FINSRSP)
	/* 届いたFINSレスポンスを表示 */
	{
		pFinsMsg	pResFins = &(ComResBuf.finsResponse);		/* Fins response massege	*/
		int i;
		int imax = pResFins->dataSize;

		DBG_PRINTF("Frsp:");
		for(i=0; i<imax; ++i) {
			DBG_PRINTF("%2.2X ",(int) pResFins->data[i]);
		}
		DBG_PRINTF("\n");
	}
#endif

	return dwRet;
}


/*************************************************************

 *	SYSWAYレスポンスフレームをチェックする。
 *------------------------------------------------------------

 *	戻り値 : 正常 : 0
 *			 異常 : -1(コマンド内容が不正)

 *			      : -2(アボートが必要)

 *			      : -3(コマンド未定義)
 **************************************************************/
EXPORT long C_CheckResponse(void)
{
	enum {
		FIRST_FRAME,			/* 先頭フレーム */
		INTERMEDIATE_FRAME,		/* 中間フレーム */
		FINAL_FRAME				/* 最終フレーム */
	};

	pHlkHead	pSendHead;			/* 送信ヘッダ		*/
	pHlkHead	pRecvHead;			/* 受信ヘッダ		*/
	DWORD		dwRecvFrameCnt;		/* 受信フレーム数	*/
	int 		nFrameCnt;			/* フレーム数(CNT)	*/
	DWORD		dwRecvLen;			/* 受信バイト数		*/
	BYTE		calc;				/* 格納データからFCS算出	*/
	int			fcs;				/* 格納されているFCSデータ	*/
	int			nOffset;			/* オフセット		*/
	int			nFrameKind = FIRST_FRAME;	/* フレーム種別 */

	/* 格納フレーム数の取得 */
	dwRecvFrameCnt = ComResBuf.serialResponse.frameCount;

	for ( nFrameCnt = 0; nFrameCnt < dwRecvFrameCnt; nFrameCnt++ ) {
		DBG_PRINT3( "C_CheckResponse : %d/%d\n", nFrameCnt, dwRecvFrameCnt );
		if ( nFrameKind == FIRST_FRAME ) {
			/* ヘッダ部 */
			pSendHead = (pHlkHead) ComResBuf.serialCommand.frame[nFrameCnt];
			pRecvHead = (pHlkHead) ComResBuf.serialResponse.frame[nFrameCnt];

			/* ＠確認 */
			if ( pRecvHead->STCODE != '@' ) {
				DBG_PRINT( "C_CheckResponse : not @\n" );
				return -1L;
			}
			/* 号機番号確認 */
			if ( ( pSendHead->UNIT[0] != pRecvHead->UNIT[0] ) ||
				 ( pSendHead->UNIT[1] != pRecvHead->UNIT[1]) ) {
				DBG_PRINT( "C_CheckResponse : not match node\n" );
				return -1L;
			}
			/* コマンド未定義エラー確認 */
			if ( ( pRecvHead->HEAD[0] == 'I' ) && ( pRecvHead->HEAD[1] == 'C' ) ) {
				DBG_PRINT( "C_CheckResponse : command == IC\n" );
				return -3L;
			}
			/* ヘッダコード確認 */
			if ( ( pSendHead->HEAD[0] != pRecvHead->HEAD[0]) ||
				 ( pSendHead->HEAD[1] != pRecvHead->HEAD[1]) ) {
				DBG_PRINT( "C_CheckResponse : not match cmd\n" );
				DBG_PRINT3( "%02X <> %02X\n", pSendHead->HEAD[0], pRecvHead->HEAD[0] );
				DBG_PRINT3( "%02X <> %02X\n", pSendHead->HEAD[1], pRecvHead->HEAD[1] );
				return -1L;
			}
		}

		/* 受信バイト数の取得 */
		dwRecvLen = ComResBuf.serialResponse.frameLen[nFrameCnt];

		/* フレーム確認 */
		if ( ComResBuf.serialResponse.frame[nFrameCnt][dwRecvLen-2] == cTerminater ) {
			/* 最終フレーム */
			nFrameKind = FINAL_FRAME;
			nOffset = 4;	/* FCS(2) + ターミネータ(2) */
			DBG_PRINT( "C_CheckResponse : FINAL_FRAME\n" );
		} else {
			/* 中間フレーム */
			nFrameKind = INTERMEDIATE_FRAME;
			nOffset = 3;	/* FCS(2) + デリミタ(1) */
			DBG_PRINT( "C_CheckResponse : FINAL_INTER_FRM\n" );
		}
		/* FCS確認 */
		calc = FgwSysway_calcFcs( &ComResBuf.serialResponse.frame[nFrameCnt][0], (dwRecvLen - nOffset) );
		fcs = getHex2( &ComResBuf.serialResponse.frame[nFrameCnt][dwRecvLen - nOffset] );
		if ( calc != fcs ) {
			DBG_PRINT3( "C_CheckResponse : FCS %02X <> %02X\n", calc, fcs );
			return -2L;
		}
	}
	DBG_PRINT( "C_CheckResponse : return 0\n" );
	return 0L;
}

