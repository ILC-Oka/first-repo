#include <time.h>

#include	<stdio.h>
#include	<string.h>
#include 	<sys/types.h>
#include 	<finspdu.h>
#include 	<FinsResp.h>

#include "Multi_Unit.h"
#include "Multi_Trans.h"

#include "mcl_trans.h"
#include "mcl_conv.h"
#include "mcl_common.h"

extern	tMCAL_Profile	gMCAL_Profile;	/* INIファイル読込情報 */

/* 計算機リンクコマンド 	*/
typedef struct{
	char	command[3];		/* コマンド名 	*/
	char	adrsiz;			/* アドレス幅	*/
}comset;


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


WORD getBitStr( BYTE *ptr,BYTE Len )
{
	int i;
	WORD rv=0;
	WORD mask= 0x8000;
	for(i = 0 ; i < Len; i++){
		if(*ptr++ == '1'){
			rv += mask;
		}
		mask >>= 1;		
	}
	return(rv);
}


/*************************************************************
 *	16進数値を文字列2byteへ変換する
 *------------------------------------------------------------
 *	戻り値 : なし
 *------------------------------------------------------------
 *	補足説明：FINS変数種別より、三菱の領域に変換する
 **************************************************************/
void putHex2( BYTE *ptr, WORD vol){
	WORD	tmp;

	tmp = vol & 0xF; tmp += (tmp > 9) ? 0x37 : 0x30; ptr[1] = tmp;  vol >>= 4;
	tmp = vol & 0xF; tmp += (tmp > 9) ? 0x37 : 0x30; ptr[0] = tmp;
}

void putBitString(BYTE *ptr,WORD val,WORD len)
{
	int i;
	WORD mask = 0x0001;
	for(i = 0; i < len ; i++){
		if(val & mask){
			*ptr++ = '1';
		}else{
			*ptr++ = '0';
		}
		mask <<= 1;
	}
}

/*************************************************************
 *	計算機プロトコル用BCCを算出する
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : -1(コマンド内容が不正)
 *------------------------------------------------------------
 *	補足説明：指定した操作からコマンド種別・アドレス幅を取得する
 **************************************************************/
WORD MCAL_calc_bcc(
	BYTE *msg, 			/* messageの開始位置 */
	int len 			/* BCCバイト数 */
	)
{
	int	i	= 0;		/* ループ変数		*/
	BYTE	sum = 0;		/* サム値計算用		*/
	union{
		WORD	wSum;
		BYTE	bSum[2];
	}uSum;

	if((len = 0)||(msg == NULL)){
		return(0);
	}

	for( i=0; i<len; i++ )sum += msg[i];

	/* ascii変換 */
	if((sum/16)< 0x0a){
		/* HEX ->ASCII CODE (Base 30) */
		uSum.bSum[0] = 0x30|(sum/16);
	}else{
		/* HEX ->ASCII CODE (Base 37) */
		uSum.bSum[0] = 0x37+(sum/16);
	}

	if((sum%16)< 0x0a){
		/* HEX ->ASCII CODE (Base 30) */
		uSum.bSum[1] = 0x30|(sum%16);
	}else{
		/* HEX ->ASCII CODE (Base 37) */
		uSum.bSum[1] = 0x37+(sum%16);
	}

	return( uSum.wSum );
}


/*************************************************************
 *	計算機プロトコル用コマンドを取得する
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : -1(コマンド内容が不正)
 *------------------------------------------------------------
 *	補足説明：指定した操作からコマンド種別・アドレス幅を取得する
 **************************************************************/
DWORD GetMCommand(
		BYTE *p,			/* コマンド列へのポインタ	*/
		WORD *comsize,		/* アドレス幅				*/
		BYTE kind,			/* 機種種別					*/
		BYTE size,			/* アクセスサイズ			*/
		BYTE ope			/*  操作種別				*/
){
	char *pCmd;
	DWORD	dwRet = -1;

	/* 計算機リンクコマンドセット	*/
	static const comset cmdset[][2][5]={ /* 2006/02/09 ->static const HS*/
		/* Ａシリーズのコマンドセット	*/
		/*    F0101   0102   2301   0110   0111 */
		{	{{"NG",0},{"NG",0},{"BT",5},{"NG",0},{"NG",0}},		/* BITアクセス	*/
			{{"QR",7},{"QW",7},{"NG",0},{"QM",7},{"MQ",7}} },	/* WORDアクセス	*/
		/*ＦＸシリーズのコマンドセット */
		{	{{"NG",0},{"NG",0},{"BT",5},{"NG",0},{"NG",0}},		/* BITアクセス */
			{{"WR",5},{"WW",5},{"NG",0},{"NG",0},{"NG",0}} },	/* WORDアクセス */
		/*ＦＸ３シリーズのコマンドセット */
		{	{{"NG",0},{"NG",0},{"BT",5},{"NG",0},{"NG",0}},		/* BITアクセス */
			{{"QR",7},{"QW",7},{"NG",0},{"NG",0},{"NG",0}} },	/* WORDアクセス */
		/*ＦＸシリーズのコマンドセット(特殊Ｓ) *//* ADD:MOGAMI */
		{	{{"NG",0},{"NG",0},{"BT",5},{"NG",0},{"NG",0}},		/* BITアクセス */
			{{"WR",5},{"WW",5},{"NG",0},{"NG",0},{"NG",0}} },	/* WORDアクセス */
	};

	if((p==NULL)||(comsize==NULL)){
		return(dwRet);
	}
/*	if((kind > MCAL_FX3_SERIES)||(size > MCL_acWORD)||(ope > MCL_COMMAND_MONREAD)){
*/
	if((kind > MCAL_SS_SERIES)||(size > MCL_acWORD)||(ope > MCL_COMMAND_MONREAD)){
		memcpy(p,"ERROR",6);
		*comsize = 0;
		return(dwRet);
	}

	pCmd = (char *)&cmdset[kind][size][ope].command;

	memcpy(p,pCmd,2);
	*(comsize) = (WORD)cmdset[kind][size][ope].adrsiz;

	dwRet = 0;
	return(dwRet);
}

/*************************************************************
 *	FINS変数種別→三菱変数に変換
 *------------------------------------------------------------
 *	戻り値 : 正常 : 0
 *			 異常 : -1(コマンド内容が不正)
 *------------------------------------------------------------
 *	補足説明：FINS変数種別より、三菱の領域に変換する
 **************************************************************/
DWORD GetMDvice(
		BYTE	*buf_,
		BYTE	bFin,			/* FINS変数種別	*/
		DWORD	adr,			/* アドレス情報 */
		BYTE	Mtype			/* 機種情報		*/
){
	char* buf = (char*)buf_;

	switch(Mtype){
	case MCAL_FX_SERIES:
	case MCAL_SS_SERIES:
		/* FX1,FX2シリーズ */
		switch( bFin ){
			/* CIO	*/
			case 0xb0:	sprintf(buf,"D%04lu",adr);	break;	/* CS Mode*/
			case 0x80:	sprintf(buf,"D%04lu",adr);	break;	/* CV Mode*/
			/* HR	*/
			case 0x32:	sprintf(buf,"M%04lu",adr);	break;	/* CS Mode*/
			case 0xb2:	sprintf(buf,"M%04lu",adr << 4);break;/* CS Mode*/
			/* AR	*/
			case 0xA3:	sprintf(buf,"TN%03lu",adr);	break;	/* CS Mode*/
			case 0x93:	sprintf(buf,"TN%03lu",adr);	break;	/* CV Mode*/
			/* WR	*/
			case 0xb1:	sprintf(buf,"CN%03lu",adr);	break;	/* CS Mode*/
			/* DM	*/
			case 0x02:	sprintf(buf,"X%04lo",adr);	break;	/* CS Mode*/
			case 0x82:	sprintf(buf,"X%04lo",adr << 4);break;/* CS Mode*/
			/* EM(bnk0)	*/
			case 0x20:	sprintf(buf,"Y%04lo",adr);	break;	/* CS Mode*/
			case 0xa0:	sprintf(buf,"Y%04lo",adr << 4);break;/* CS Mode*/
			case 0x90:	sprintf(buf,"Y%04lo",adr << 4);break;/* CV Mode*/
			/* EM(bnk1)	*/
			case 0x21:	sprintf(buf,"S%04lu",adr);	break;	/* CS Mode*/
			case 0xa1:	sprintf(buf,"S%04lu",adr << 4);break;/* CS Mode*/
			case 0x91:	sprintf(buf,"S%04lu",adr << 4);break;/* CV Mode*/
			/* EM(bnk2)	*/
			case 0xa2:	sprintf(buf,"R%04lu",adr);	break;	/* CS Mode*/
			case 0x92:	sprintf(buf,"R%04lu",adr);	break;	/* CV Mode*/
			case 0xa4:	/*CS Mode */
			case 0x94:	/*CV Mode */
				sprintf(buf,"D%04lu",adr);
				break;
			/* EM5*/
			case 0x25:
				sprintf(buf,"M%04lu",adr);
				break;	/* CS Mode*/
			case 0xa5:	/*CS Mode */
			case 0x95:	/*CV Mode */
				sprintf(buf,"M%04lu",(adr << 4));
				break;
			/* EM6*/
			case 0xa6:	/*CS Mode */
			case 0x96:	/*CV Mode */
				sprintf(buf,"CN%03lu",adr);
				break;
			/* EM7*/
			case 0xa7:	/*CS Mode */
			case 0x97:	/*CV Mode */
				sprintf(buf,"TS%03lu",(adr << 4));
				break;
			/* EM8*/
			case 0xa8:	/*CS Mode */
			case 0x98:	/*CV Mode */
				sprintf(buf,"CS%03lu",(adr << 4));
				break;
			default:	return(-1);
		}
		break;
	case MCAL_FX3_SERIES:
		/* FX3 シリーズ */
		switch( bFin ){
			/* CIO	*/
			case 0xb0:	sprintf(buf,"D%06lu",adr);	break;	/* CS Mode*/
			case 0x80:	sprintf(buf,"D%06lu",adr);	break;	/* CV Mode*/
			/* HR	*/
			case 0x32:	sprintf(buf,"M%04lu",adr);	break;	/* CS Mode*/
			case 0xb2:	sprintf(buf,"M%06lu",(adr << 4));	break;	/* CS Mode*/
			/* EM3	*/
			case 0xA3:	sprintf(buf,"TN%05lu",adr);	break;	/* CS Mode*/
			case 0x93:	sprintf(buf,"TN%05lu",adr);	break;	/* CV Mode*/
			/* WR	*/
			case 0xb1:	sprintf(buf,"CN%05lu",adr);	break;	/* CS Mode*/
			/* DM	*/
			case 0x02:	sprintf(buf,"X%04lo",adr);	break;	/* CS Mode*/
			case 0x82:	sprintf(buf,"X%06lo",(adr << 4));	break;	/* CS Mode*/
			/* EM(bnk0)	*/
			case 0x20:	sprintf(buf,"Y%04lo",adr);	break;	/* CS Mode*/
			case 0xa0:	sprintf(buf,"Y%06lo",(adr << 4));	break;	/* CS Mode*/
			case 0x90:	sprintf(buf,"Y%06lo",(adr << 4));	break;	/* CV Mode*/
			/* EM(bnk1)	*/
			case 0x21:	sprintf(buf,"S%04lu",adr);	break;	/* CS Mode*/
			case 0xa1:	sprintf(buf,"S%06lu",(adr << 4));	break;	/* CS Mode*/
			case 0x91:	sprintf(buf,"S%06lu",(adr << 4));	break;	/* CV Mode*/
			/* EM(bnk2)	*/
			case 0xa2:	sprintf(buf,"R%06lu",adr);	break;	/* CS Mode*/
			case 0x92:	sprintf(buf,"R%06lu",adr);	break;	/* CV Mode*/
			/* EM4*/
			case 0xa4:	/*CS Mode */
			case 0x94:	/*CV Mode */
				sprintf(buf,"D%06lu",adr);
				break;
			/* EM5*/
			case 0x25:
				sprintf(buf,"M%04lu",adr);
				break;	/* CS Mode*/
			case 0xa5:	/*CS Mode */
			case 0x95:	/*CV Mode */
				sprintf(buf,"M%06lu",(adr << 4));
				break;
			/* EM6*/
			case 0xa6:	/*CS Mode */
			case 0x96:	/*CV Mode */
				sprintf(buf,"CN%05lu",adr);
				break;
			/* EM7*/
			case 0xa7:	/*CS Mode */
			case 0x97:	/*CV Mode */
				sprintf(buf,"TS%03lu",(adr << 4));
				break;
			/* EM8*/
			case 0xa8:	/*CS Mode */
			case 0x98:	/*CV Mode */
				sprintf(buf,"CS%03lu",(adr << 4));
				break;
			default:	return(-1);
		}
		break;
	default:return(-1);
	}
	return(0);
}

/*************************************************************
 *	RUTへAckを送信
 *------------------------------------------------------------
 *	戻り値 : 送信結果 TRUE=送信成功, FALSE=送信失敗
 *------------------------------------------------------------
 *	補足説明：Ack=$06
 **************************************************************/
BOOL MCL_SendAcktoRut(void)
{
	int				nRet	= 0;			/* 送信バイト数		*/
	int				dataLen;			/* Ackコマンド長	*/
	BYTE			bComBuf[10];

	DBGP(("Line:%d Send ACK\n",__LINE__));

	/* ワーク領域初期化 */
	memset(&bComBuf[0],0x00,sizeof(bComBuf));

	/* ACK 格納				*/
	bComBuf[0] = MCODE_ACK;

	/* 局番号格納			*/
	memcpy(&bComBuf[1],&gMCAL_Profile.MCAL_PLC,sizeof(gMCAL_Profile.MCAL_PLC));

	/* PC番号格納			*/
	memcpy(&bComBuf[3],&gMCAL_Profile.PC_No,sizeof(gMCAL_Profile.PC_No));

	dataLen = 5;

	/* 終端がターミネータのデータ(アボートを除く)を送信 */
	nRet = rut_send(	bComBuf, dataLen );
	/* 送信失敗 */
	if( nRet < 0 ){
		return( FALSE );
	}
	return( TRUE );
}

/*************************************************************
 *	RUTへNAKを送信
 *------------------------------------------------------------
 *	戻り値 : 送信結果 TRUE=送信成功, FALSE=送信失敗
 *------------------------------------------------------------
 *	補足説明：Nak=$15
 **************************************************************/
BOOL MCL_SendNaktoRut( WORD ErrCode )
{
	int				nRet	= 0;			/* 送信バイト数		*/
	int				dataLen;			/* Ackコマンド長	*/
	BYTE			bComBuf[10];

	DBGP(("Line:%d Send ACK\n",__LINE__));
	/* ワーク領域初期化 */
	memset(&bComBuf[0],0x00,sizeof(bComBuf));

	/* ACK 格納				*/
	bComBuf[0] = MCODE_NAK;

	/* 局番号格納			*/
	memcpy(&bComBuf[1],&gMCAL_Profile.MCAL_PLC,sizeof(gMCAL_Profile.MCAL_PLC));

	/* PC番号格納			*/
	memcpy(&bComBuf[3],&gMCAL_Profile.PC_No,sizeof(gMCAL_Profile.PC_No));

	/* エラーコード格納 */
	putHex2( &bComBuf[5], ErrCode ); 
	dataLen = 7;

	/* 終端がターミネータのデータ(アボートを除く)を送信 */
	nRet = rut_send( bComBuf, dataLen );
	/* 送信失敗 */
	if( nRet < 0 ){
		return( FALSE );
	}
	return( TRUE );
}

