/**@file
	@brief Runアドレスでコードクラス
	Run側から流用した各種処理群を含む
*/

#include "CprocCommonInclude.h"

#include "CNSCommon.h"
#include "CFinsDecoder.h"
#include "nsconst.h"
#include "Decode.h"

#include "host.h"
#include "TagUtl.h"

using namespace nsconst;
#define NO_RESPONSE_NODE	255
#define CM_FINS_RETRYOVER_ERROR	0x00004001L	/*	リトライ不可能な通信エラー発生	*/


#if 0
#define unexpected printf
#else
//(C200com.h) 暫定
void unexpected(char* str, long val)
{
	printf("%s, %04x\n", str, val);
}
#endif

/**
	@brief AreaList.def情報の取得
	@param none
*/
/*
static void* GetPLCAreaList( WORD& wTotal )
{
	// エリアリストを取得する。
	ConfigData Config;
	PPANEL_RUN_GLOBAL pprgGlobal = Config.getPPANEL_RUN_GLOBAL();
	
	PPLC_AREALIST_DATA pAreaData = ( PPLC_AREALIST_DATA )pprgGlobal->getpPlcAreaList();
	if( !pAreaData ) {	return NULL;}
	
	wTotal = pAreaData->wTotalHost;
	PAREA_LIST_FILE_DATA pAreaList = pAreaData->pAreaList;
	if( !pAreaList ){
		return NULL;
	}
	return ( ( void* )pAreaData->pAreaList );
}
*/

/**
	@brief 文字列のスペースカット
	@param buf [in] 文字列
*/
static void _space_cut( char *buf )
{
	ASSERT(buf!=NULL);

	short 	len,i,j;
	char wk[100];
	memset( wk, '\0', sizeof(wk) );
	len = (short)strlen(buf);
	for ( j = 0, i = 0; i <= len; i++ ) {
		if ( buf[i] == '\0' ) {
			wk[j] = '\0';
			break;
		}
		if ( buf[i] != ' ' ) {
			wk[j++] = buf[i];
		}
	}
	sprintf( buf, "%s", wk );
	return;
}

/** 
	@brief 10進/16進文字列から数値に変換する
	@param buf [in] 変換元文字列ﾊﾞｯﾌｧ
	@param sw [in]  10進/16進数指定
	@param no [out] 変換数値
	@param smin [in] 最小値
	@param smax [in] 最大値
	@retval ' ':OK
	@retval '*':NG
*/  
static char _digi_to_n(char *buf,			/* 変換元文字列ﾊﾞｯﾌｧ 	*/
					  int sw,				/* 10進／16進数			*/
					  unsigned long *no,	/* 変換数値				*/
					  long smin,			/* 最小値				*/
					  long smax)			/* 最大値				*/
{
	int f=0;
	int fu=0;

	unsigned char moji;
	char retchar=' ';					/// APT40P-051 2003.02.25 初期化忘れ
	long tmpnum;

	tmpnum = 0L;
	*no = 0;

	while(1){
		if(isspace(*buf)){
			if(f==1){
				retchar = ' ';
				break;
			}
		}else if(isdigit(*buf)){
			f = 1;
			if(sw == 0){
				tmpnum = tmpnum * 10L + (long)( (*buf) - '0' );
			}else{
				tmpnum = tmpnum * 16L + (long)( (*buf) - '0' );
			}
		}else if(isxdigit(*buf)){
			f = 1;
			if(sw==0){
				retchar = '*';
				break;
			}
			moji = (unsigned char)toupper( (int)(*buf) );
			tmpnum = tmpnum * 16L + (long)( (moji - 'A') + 10 );
		}else{
			if( *buf == '-' ) {
				fu = 1;
			} else  {
				retchar = ' ';
				break;
			}
		}
		buf++;

		/*** 範囲外なら-1をセットする ***/
		/// APT40P-051 2003.02.25 範囲チェックなし

	}
	if (fu) {
		tmpnum = (0xFFFF - tmpnum) + 1;
	}
	*no = (long)tmpnum;
	return( retchar );
}


/**
	@brief デバイスタイプよりチャネル種別に変換する
	@param cDev1 [in] ﾃﾞﾊﾞｲｽﾀｲﾌﾟ１
	@param cDev2 [in] ﾃﾞﾊﾞｲｽﾀｲﾌﾟ２
	@param cDevType [in] ﾋﾞｯﾄ/ﾜｰﾄﾞﾀｲﾌﾟ
	@param stn [in] 局番
	@param uBit [in] ﾋﾞｯﾄ位置
	@param uAddr [in] ｱﾄﾞﾚｽ
	@param len [in] デバイス長
	@return チャネル種別
	[2008/1/21][CJ2対応EIP対応][植田]
*/
static unsigned char _c200h_header(char cDev1,				/* ﾃﾞﾊﾞｲｽﾀｲﾌﾟ１		*/
								  char cDev2,				/* ﾃﾞﾊﾞｲｽﾀｲﾌﾟ２		*/
								  char cDevType,			/* ﾋﾞｯﾄ/ﾜｰﾄﾞﾀｲﾌﾟ	*/
								  short stn,				/* 局番				*/
								  char uBit, 				/* ﾋﾞｯﾄ位置			*/
								  unsigned long *uAddr,		/* ｱﾄﾞﾚｽ			*/
								  short len)				/* デバイス長 */
{
	if( stn==0 || stn == SB_HOST_ID || stn == SW_HOST_ID ) {
		switch (cDev1 ){
		case 'B':
			if ( cDevType == DATA_BIT) {
				return (0x00);
			} else {
				return (0x80);
			}
		case 'W':
			return (0x82);
		case 'S':
			///BIT/WORDの区別はIO種別で判断している。
			if( cDev2 == 'B'){ 
				if(cDevType == DATA_BIT){
					return (0x04);
				}else{
					return (0x12);
				}
			}else{ 
				///@todo SWのIO種別 > 0x80でないとダメなので暫定値(0x86)
				return (0x86);
			}
		case 'H':
			///BIT/WORDの区別はIO種別で判断している。
			if( cDev2 == 'B'){ 
				if(cDevType == DATA_BIT){
					return (0x0c);
				}else{
					return (0x8c);
				}
			}else{ 
				return (0x8e);
			}
		/* 05/08/29 $GB,$GW add */
		case 'G':
			///BIT/WORDの区別はIO種別で判断している。
			if( cDev2 == 'B'){ 
				if(cDevType == DATA_BIT){
					return (0x12);
				}else{
					return (0x92);
				}
			}else{ 
				return (0x94);
			}
		/* 00/09/21 $L,$TR add */
		case 'L':
			return (0x08);
		case 'T':
			return (0x8A);
		default:			
			/* システム異常*/
			unexpected("_c200h_header cDev error \n",cDev1);
		}
	}

	switch (cDev1 ){
	case 'N':   /* 0 入出力リレー  */
		if ( cDevType == DATA_BIT) {
			if(*uAddr + len <= 2556)		return ( 0x00 );
			else 					return ( 0x30 );
		} else {
			if(*uAddr + len <= 2556)		return ( 0x80 );
			else					return ( 0xB0 );
		}
	case 'H': 	/* 'R' 保持リレー *//*	$SW通信処理中				*/
		if ( cDevType == DATA_BIT)	return ( 0x32 );
		else 						return ( 0xB2 );
	case 'A': 	/* 'R' 補助記憶リレー */
		if(*uAddr + len <= 960)	{	//CVモード
			*uAddr += 2816;				/* 0B00.00分下駄をはかしてあげる */
			if ( cDevType == DATA_BIT)		return ( 0x00 );
			else 							return ( 0x80 );
		}else{						//CJ2拡張部分CSモード
			if ( cDevType == DATA_BIT)		return ( 0x33 );
			else 							return ( 0xB3 );
		}
	case 'L': 	/* 'R' リンクリレー */
		*uAddr += 1000;				/* 03E8.00分下駄をはかしてあげる */
		if ( cDevType == DATA_BIT)
				return ( 0x00 );
		else 	return ( 0x80 );
	case 'D': 	/* 'D' データメモリ(読み書きＯＫ) */
		if ( cDevType == DATA_BIT)
				return ( 0x02 );
		else 	return ( 0x82 );
	case 'E':	/* 'E' 拡張ﾃﾞｰﾀﾒﾓﾘ */
		switch (cDev2){
		case '0':	/* EM_0 */
			if ( cDevType == DATA_BIT)	return ( 0x20 );
			else 						return ( 0x90 );
		case '1': 	/* EM_1 */
			if ( cDevType == DATA_BIT)	return ( 0x21 );
			else 						return ( 0x91 );
		case '2': 	/* EM_2 */
			if ( cDevType == DATA_BIT)	return ( 0x22 );
			else 						return ( 0x92 );
		case '3': 	/* EM_3 */
			if ( cDevType == DATA_BIT)	return ( 0x23 );
			else 						return ( 0x93 );
		case '4': 	/* EM_4 */
			if ( cDevType == DATA_BIT)	return ( 0x24 );
			else 						return ( 0x94 );
		case '5': 	/* EM_5 */
			if ( cDevType == DATA_BIT)	return ( 0x25 );
			else 						return ( 0x95 );
		case '6': 	/* EM_6 */
			if ( cDevType == DATA_BIT)	return ( 0x26 );
			else 						return ( 0x96 );
		case '7': 	/* EM_7 */
			if ( cDevType == DATA_BIT)	return ( 0x27 );
			else 						return ( 0x97 );
		case '8': 	/* EM_8 */
			if ( cDevType == DATA_BIT)	return ( 0x28 );
			else 						return ( 0xA8 );
		case '9': 	/* EM_9 */
			if ( cDevType == DATA_BIT)	return ( 0x29 );
			else 						return ( 0xA9 );
		case 'A': 	/* EM_A */
			if ( cDevType == DATA_BIT)	return ( 0x2A );
			else 						return ( 0xAA );
		case 'B': 	/* EM_B */
			if ( cDevType == DATA_BIT)	return ( 0x2B );
			else 						return ( 0xAB );
		case 'C': 	/* EM_C */
			if ( cDevType == DATA_BIT)	return ( 0x2C );
			else 						return ( 0xAC );
		case 'D': 	/* EM_D */
			if ( cDevType == DATA_BIT)	return ( 0x2D );
			else 						return ( 0xAD );
		case 'E': 	/* EM_E */
			if ( cDevType == DATA_BIT)	return ( 0x2E );
			else 						return ( 0xAE );
		case 'F': 	/* EM_F */
			if ( cDevType == DATA_BIT)	return ( 0x2F );
			else 						return ( 0xAF );
		case 'G': 	/* EM_10 */
			if ( cDevType == DATA_BIT)	return ( 0xE0 );
			else 						return ( 0x60 );
		case 'H': 	/* EM_11 */
			if ( cDevType == DATA_BIT)	return ( 0xE1 );
			else 						return ( 0x61 );
		case 'I': 	/* EM_12 */
			if ( cDevType == DATA_BIT)	return ( 0xE2 );
			else 						return ( 0x62 );
		case 'J': 	/* EM_13 *//*	$SW通信処理中				*/
			if ( cDevType == DATA_BIT)	return ( 0xE3 );
			else 						return ( 0x63 );
		case 'K': 	/* EM_14 */
			if ( cDevType == DATA_BIT)	return ( 0xE4 );
			else 						return ( 0x64 );
		case 'L': 	/* EM_15 */
			if ( cDevType == DATA_BIT)	return ( 0xE5 );
			else 						return ( 0x65 );
		case 'N': 	/* EM_16 */
			if ( cDevType == DATA_BIT)	return ( 0xE6 );
			else 						return ( 0x66 );
		case 'O': 	/* EM_17 */
			if ( cDevType == DATA_BIT)	return ( 0xE7 );
			else 						return ( 0x67 );
		case 'P': 	/* EM_18 */
			if ( cDevType == DATA_BIT)	return ( 0xE8 );
			else 						return ( 0x68 );
		default :	/* EM   */
			if ( cDevType == DATA_BIT)	return ( 0x0A );
			else 						return ( 0x98 );
		}
	case 'C':  		/* 'CNT' カウンタ 	*/
		switch(cDev2){
// 00/06/09 add (S)
		case 'U':	/*	CU	*/
			if(*uAddr + len <= 2048)	{
// 00/06/09 ビットとして扱う場合ここで足し込むと変になる
				*uAddr += 2048;				/* 0x0800.00分下駄をはかしてあげる */
				return (cDevType == DATA_BIT) ? 0x01 : 0x81;
			}
			else{
// 00/06/09 ビットとして扱う場合ここで足し込むと変になる
				*uAddr += 32768;			/* 0x8000.00分下駄をはかしてあげる */
				return (cDevType == DATA_BIT) ? 0x09 : 0x89;
			}
		default:	/* CNT */
			if(*uAddr + len <= 2048)	{
				*uAddr += 2048;				/* 0x0800.00分下駄をはかしてあげる */
				return ( 0x81 );
			}
			else {
				*uAddr += 32768;			/* 0x8000.00分下駄をはかしてあげる */
				return ( 0x89 );
			}
		}
// 00/06/09 add (E)

	case 'T':  		/* 'TIM' タイマ 	*/
		switch (cDev2){
		case 'K':	/* 'K' タスクフラグ */
			return (cDevType == DATA_BIT) ? 0x06 : 0x86;
		case 'U':	/*	TU	*/
			if(*uAddr + len <= 2048)		return (cDevType == DATA_BIT) ? 0x01 : 0x81;
			else					return (cDevType == DATA_BIT) ? 0x09 : 0x89;
		default:	/* 'I' タイマ */
			if(*uAddr + len <= 2048)		return ( 0x81 );
			else					return ( 0x89 );
		}
	case 'W':	/*'R' 内部補助リレー */
		if (cDevType == DATA_BIT)
									return ( 0x31 );
		else 						return ( 0xB1 );
	default:
		return 0x80;
	}
}

////////////////////////////////////////////////////////////////////////////
/**
	@brief		ホスト情報のデコード(オムロン、温調、PTメモリ用)
	@param		host [in] アドレス情報
	@param		inf [out] デコード情報
	@return		ステーション番号（負ならエラー）
*/
short CFinsDecoder::decodeHostForOm(char *host, DecodeInf& inf)
{
	char c,dev,dev2;
	short devType;
	short i;
	const struct comms_data_type *x;
	unsigned long add = -1L;	/* 00/09/21 0xffff -> -1L */
	char bit;
	short error=0;
	char ctmp[50];
	char *buf = host;/*	$SW通信処理中				*/
	int stn;
#ifdef	NB_V1
	short keta = 0;
	short word = 0;
#endif
	if(*buf == '\0'){
baddev:
baddev2:
		return(-2);									/* not a real device */
	}
	char* decodeBuf;
	decodeBuf = buf;
	
	if ( *buf == '$' ) {
		buf++;
	}

	stn = inf.getHost();
	/*** デバイス部の先頭がアルファベットでない ***/
	c = *buf;
	if ( !isalpha(c) ) {	// アルファベットでなければ、CIO 入出力／内部補助／特殊補助リレーである
		dev = 'N';			// その時は、デバイス名をＮとする
		dev2 = '\0';
	} else {
		/*** デバイス名のセット ***/
		dev = (char)toupper(c);
		c = *++buf;							// 2 
		if ( stn == 0 ) {					/* $B,$W,$SB,$SW,$TR */
			if ( isalpha(c) ) {				// ２文字目アルファベットの場合は、システム用
				c = (char)toupper(c);
				*buf++;
				if (c=='B') {								/*  $SB */
					short nwk;
					devType = DATA_BIT;					/* デバイスタイプ			*/
					sprintf( ctmp, "%s", buf );
				    _digi_to_n(ctmp,0,&add,0,PT_B_MAX);		/* Deci */  //数値-文字列変換
				    if(add==-1L) {
						/* システム異常*/
						unexpected("decodeHostForOm add error ",c);
				    }
					nwk  = (char)(add%16);
					bit = (char)nwk;
					add  = add/16;						/* アドレス					*/
					dev2 = 'B';
					if (dev == 'S') stn = SB_HOST_ID;
					TRACE0(("$SB uAdd=%d(%s) cBit=%d \n",
							add, ctmp, bit));
				} else if (c=='W') {							/*  $SW */
					devType = DATA_SHORT;					/* デバイスタイプ			*/
					sprintf( ctmp, "%s", buf );
				    _digi_to_n(ctmp,0,&add,0,PT_W_MAX);			/* Deci */
				    if(add==-1L) {
						/* システム異常*/
						unexpected("decodeHostForOm add error ",c);			
				    }
					bit  = 0x00;
					dev2 = 'W';
					
					if (dev == 'S') stn = SW_HOST_ID;
					TRACE0(("$SW uAdd=%d(%s)\n", add, ctmp));
				} else {									/*  $TR */
					devType = DATA_SHORT;					/* デバイスタイプ			*/
					sprintf( ctmp, "%s", buf );
				    _digi_to_n(ctmp,0,&add,0,PT_TR_MAX);			/* Deci */
				    if(add==-1L) {
						/* システム異常*/
						unexpected("decodeHostForOm add error ",c);
				    }
					dev2 = '\0';
					TRACE0(("$TR uAdd=%d(%s)\n", add, ctmp));
				}
			} else {
				short nwk;
				dev2 = '\0';
				sprintf( ctmp, "%s", buf );
				if (dev=='B') {								/*  $B */
					devType = DATA_BIT;					/* デバイスタイプ			*/
			    	_digi_to_n(ctmp,0,&add,0,PT_B_MAX);			/* Deci */
				    if(add==-1L) {
						/* システム異常*/
						unexpected("decodeHostForOm add error ",c);
				    }
					dev2 = '\0';
					nwk    = (short)(add%16);
					add  = add/16;
					bit  = (char)nwk;
					TRACE0(("$B uAdd=%d.%d(Str=%s,add=%d) dev2=%d \n",
							add, bit, ctmp, add, dev2));
				} else {									/*  $W */
					devType = DATA_SHORT; 					/* デバイスタイプ			*/
					dev2 = '\0';
					/*	00/09/06 範囲チェックはＲｅａｄ・Ｗｒｉｔｅの時に行う */
			    	_digi_to_n(ctmp,0,&add,0,PT_W_MAX);		/* Deci */
				    if(add==-1L) {
						/* システム異常*/
						unexpected("decodeHostForOm add error ",c);
				    }
					dev2 = '\0';
					TRACE0(("$SW uAdd=%d(%s)\n", add, ctmp));
				}
			}
			goto NEXT;
		} else {
			/*** デバイス２文字目のチェック ***/
			if ( isalpha(c) ) {  // この（内部メモリではない）場合２文字目もアルファベットであること!!
				/* HR,AR,LR,DM,EM,EM0-EMC,TIM,CNT,WR,TK */
				dev2 = (char)toupper(c);
				c = *++buf;					// 3
				/*** デバイス３文字目のチェック ***/
				if ( (dev == 'E' && dev2 == 'M') ) {
					/* EM0000 or EM0_0000 - EMP_0000(通信表記) (参考：表示表記EM18_0000) */
					if(strlen(buf) == 6 || strlen(buf) == 9){
						dev2 = (char)toupper(c);
						buf+=1;
					}
				} else 
				if ( (dev == 'T' && dev2 == 'I') || (dev == 'C' && dev2 == 'N') ) {
					if ( isalpha(c) ) {		// この場合、３文字目もアルファベットであること!!
						c=(char)toupper(c);
						if ( (dev == 'T' && dev2 == 'I' && c == 'M') || 
							 (dev == 'C' && dev2 == 'N' && c == 'T') ) {
							buf++;			// ++ 
						}
						else
						{
						 goto baddev;
						}
					}
					else 
					{
					goto baddev;
					}
				}
			}
			else
			{
			 goto baddev;
			 }
		}
	}

	/* 00/05/27 これではちぇっくできない!! (S) */
	/*** 桁数チェック ***/
	/* 残された、数値４桁でチャネル指定、数値６桁でエラー(0000 00 )*/
#ifdef	NB_V1
	keta = (short)strlen( buf );
	word = 0;
#else
	short keta = (short)strlen( buf );
	short word = 0;
#endif
	if ( keta == 4 )
		word=1;				/* チャネル指定 	*/
	else if ( keta == 5 )
		word=1;				/* チャネル指定 	*/
	else if ( keta == 7 )
		word=0;				/* リレー指定 */
	else if ( keta == 8 )
		word=0;				/* リレー指定 */
	else
		error=1;			/* 数値５桁でエラー */

	if(keta == 5 && 
		( ( dev == 'T' && dev2 == 'U' )		//TU
		|| (dev == 'C' && dev2 == 'U' ) 	//CU
		|| (dev == 'T' && dev2 == 'K' ) )){	//TK
	   	word = 0;
	}
	
	if(keta == 8 && 
		( ( dev == 'T' && dev2 == 'I' )		//TIM
		|| (dev == 'C' && dev2 == 'N' ) )){ //CNT
		error=1;				/* TIM,CNTはビット表記はない。*/
	}
	
	if ( error == 1 ) {
		goto baddev2;
	}

	/*** ビット指定の場合、００～１５かどうかを判断する ***/
	if ( word == 0 ) {
		if ( keta == 5 ) {
			// 0000 ビットだけど、ビット指定なしのため００にしとく
			sprintf( ctmp, "%s", "00"/*&buf[2]*/ );
			keta = 7;
		}
		else if ( keta == 7  ) {
			// 000000
			sprintf( ctmp, "%s", &buf[5] );
		}
		else if ( keta == 8  ) {
			// 000000
			sprintf( ctmp, "%s", &buf[6] );
		}
		else {
			goto baddev2;  // チャネル／リレー番号指定の桁数に誤りがあります。
		}
	    c = _digi_to_n(ctmp,0,&add,0,15);		/* Deci */
		if ( c == ' ' && 0 <= add && add <= 15 ) {
			memset( ctmp, '\0', sizeof(ctmp) );
			memcpy( ctmp, buf, (size_t)(keta-2) );
			keta=(short)add;
		}
		else {
			/* システム異常*/
			unexpected("decodeHostForOm add error ",add);
			ASSERT(0);		// リレー番号が００～１５の範囲以外です。
			goto baddev2;
		}
	} else {
		sprintf( ctmp, "%s", buf );
	}
	/*** デバイス番号の変換 ***/
	c = ' ';
	add = -1L;
	/* 種別ごとの処理を行う */
    x = ( word == 0 ) ? C200H_series_BIT : C200H_series;
	
	for( ; ; x++){
		/*** デバイス名不一致 ***/
        if( dev != x->dev || dev2 != x->dev2 ) {
   	    	continue;	/* not this lot */
		}
		/* only do address conversion once */
	    if(add == -1L){			/* 00/09/21 0xffff->-1Lに変更 */
			/*** デバイス番号は、１０進数のみ ***/
		    c = _digi_to_n(ctmp,0,&add,x->low,x->high);		/* Deci */
	    }
	    
        if ( isspace(c) == 0 ) {	// 返り値がスペース以外は、エラー
			goto baddev;
		}
		break;
    }
	bit = ( word == 0 ) ? (char)keta : '\0';
	devType = x->device_type;					/* デバイスタイプ			*/

NEXT:
	//I/O種別の取得
	unsigned char ioKind = _c200h_header(dev, dev2, devType, stn, bit, &add, inf.getNum());
	
//Decoder情報にセットする
	short len = strlen(decodeBuf) -(short)strlen( buf );
	char ioType[10] = {0};
	if( len == 0 && dev == 'N' ){
		strncpy(ioType, "CIO", 3);
	}else{
		strncpy(ioType, decodeBuf, len);
	}
	//Bit:0 WORD:1
	int typeLen = (devType == DATA_SHORT) ? 1 : 0;
	inf.setTypeLen(typeLen);
	int kind = getChannelNo((BYTE*)ioType);
	inf.setChannelNo(kind);
	inf.setHost(stn);
	if (typeLen == 0 && ioKind == 0x98) ioKind -= 0x80;  /// EMビット読み出し用特殊処理
	inf.setIoKind(ioKind);
	inf.setAddr(add);

// 2006.02.22	Test
// 三菱FXの特Cエリアは特殊な処理を行う
	if(inf.getModel() == 12 && (ioKind == 0xA6 || ioKind == 0x96)){
		add *= 2;
		inf.setAddr(add);
	}
	
// 2011.02.10 NSV850 NEX-NJのARエリアのIO種別およびアドレスのオフセットはここで調整しておく
	if( (inf.getModel() == configdata::NEX_NJ) && (dev == 'A') ){
		if( (ioKind == 0x00 || ioKind == 0x80) ){
			if (typeLen == 0){
				ioKind = 0x33;
			}else{
				ioKind = 0xB3;
			}
			inf.setIoKind(ioKind);
			add -= 0x0B00;//下駄を履かせない
			inf.setAddr(add);
		}
	}

	inf.setBit(bit);
	BYTE temp_AddressTag[RESPCODE_ADDRESS_SIZE];
	temp_AddressTag[0] = ioKind;
	temp_AddressTag[1] = (BYTE)((add & 0xff00) >> 8);
	temp_AddressTag[2] = (BYTE)(add & 0xff);
	temp_AddressTag[3] = (BYTE)bit;
	temp_AddressTag[4] = 0x00;
	temp_AddressTag[5] = 0x00;
	inf.setAddressTag( (BYTE *)&temp_AddressTag,sizeof(temp_AddressTag) );
	
	return stn;									/* 正常終了 */
}

typedef struct {			// FINSメモリ種別情報
	char dev1;				// デバイス１
	char dev2;				// デバイス２
	BYTE bitKind;			// FINSメモリ種別（ビットデバイス）
	BYTE wordKind;			// FINSメモリ種別（ワードデバイス）
	unsigned long topAdr;	// 先頭アドレス
} FINSMEMKIND;

/**
@brief デバイスタイプよりチャネル種別に変換する(三菱用)
	@param cDev1 [in] ﾃﾞﾊﾞｲｽﾀｲﾌﾟ１
	@param cDev2 [in] ﾃﾞﾊﾞｲｽﾀｲﾌﾟ２
	@param cDevType [in] ﾋﾞｯﾄ/ﾜｰﾄﾞﾀｲﾌﾟ
	@param stn [in] 局番
	@param uBit [in] ﾋﾞｯﾄ位置
	@param uAddr [in] ｱﾄﾞﾚｽ
	@return チャネル種別
*/
static BYTE miGetMemKind(char cDev1, char cDev2, char cDevType, short stn,
						char uBit, unsigned long *uAddr)
{
	static FINSMEMKIND	finsMemKind[] = {	// FINSメモリ種別テーブル
		{'M', '\0', 0x30, 0xB0, 0x0000},
		{'L', '\0', 0x32, 0xB2, 0x0000},
		{'X', '\0', 0x33, 0xB3, 0x0000},
		{'Y', '\0', 0x33, 0xB3, 0x8000},
		{'B', '\0', 0x30, 0xB0, 0x8000},
		{'D', '\0', 0x02, 0x82, 0x0000},
		{'W', '\0', 0x31, 0xB1, 0x0000},
		{'T', '\0', 0x09, 0x89, 0x0000},
		{'C', '\0', 0x09, 0x89, 0x8000},
		0,
	};
	FINSMEMKIND	*pFinsMemKind = finsMemKind;

	BYTE	cRet = 0xB0;

	// デバイス１でテーブルを検索
	while (pFinsMemKind->dev1) {
		if (pFinsMemKind->dev1 == cDev1) {
			break;
		}
		pFinsMemKind++;
	}

	if (pFinsMemKind->dev1) {
		if (cDevType == DATA_BIT) {
			cRet = pFinsMemKind->bitKind;
		}
		else {
			cRet = pFinsMemKind->wordKind;
		}

		*uAddr += pFinsMemKind->topAdr;		// アドレスの補正
	}

	return (cRet);
}



/**
	@brief ホスト情報のデコード(三菱用)
	@param host [in] アドレス情報
	@param inf [out] デコード情報
	@return ステーション番号（負ならエラー）
*/
short CFinsDecoder::decodeHostForMitsu(char *decodeStr, DecodeInf& inf)
{
	const struct comms_data_type2 *x;		// デバイステーブルポインタ
	unsigned long add;						// アドレス
	unsigned long bit;						// ビット位置
	char *buf;								// ホストテキストポインタ
	short keta;								// アドレス部桁数
	char dev, dev2;							// デバイス名一時記憶用
	char cRet;
	char ctmp[10];
	short devType;
	char cBit;

	buf = decodeStr;
	
	if (isalpha(*buf)) {
		dev = (char)toupper(*buf);			// デバイス名のセット
	}
	else {
		dev = ' ';
	}
	dev2 = '\0';
	// デバイス種別の検索
	x = MELSEC;
	while (x->dev) {
		if (dev == x->dev) {
			break;
		}
		x++;
	}
	if (!x->dev) {							// 一致する種別が無い
		return (-2);
	}

	// 桁数をチェックしてデバイスタイプ毎の処理を実行する
	buf++;
	keta = (short)strlen(buf);
	if ((5 <= keta) && (keta <= 8)) {		// 有効な桁数
		memset(ctmp, '\0', sizeof(ctmp));
		memcpy(ctmp, buf, 5);

		// デバイス番号の変換
		if (x->add_type == HEX) {			// 16進タイプ
			cRet = _digi_to_n(ctmp, 1, &add, 0, 32767);
		}
		else {
			cRet = _digi_to_n(ctmp, 0, &add, 0, 32767);
		}
		if (cRet == ' ') {					// スペースなら正常終了
			switch (keta) {
			case 6:							// ビットデバイスのワード指定
				devType = DATA_SHORT;		// ワードタイプを設定
				cBit = '\0';
				add /= 16;
				break;

			case 7:							// 通常ありえないケース
				return (-2);

			case 8:							// ワードデバイスのビット指定
				// ビット位置が00～15かどうかを判断する
				memset(ctmp, '\0', sizeof(ctmp));
				memcpy(ctmp, buf + 6, 2);
				cRet = _digi_to_n(ctmp, 0, &bit, 0, 15);
				if ((cRet == ' ') && (0 <= bit) && (bit <= 15)) {
					devType = DATA_BIT;	// ビットタイプを設定
					cBit = (char)bit;		// ビット位置設定
				}
				else {
					return (-2);			// ビット位置が不正
				}
				break;

			default:
				devType = x->dev_type;		// ビット/ワードタイプ設定
				if (devType == DATA_BIT) {
					cBit = (char)(add % 16);	// ビット位置設定
					add /= 16;
				}
				else {
					cBit = '\0';
				}
			}
			short stn = inf.getHost();
			unsigned char ioKind = miGetMemKind(dev, dev2, devType, stn, cBit, &add);
			
			short len = strlen(decodeStr) -(short)strlen( buf );
			char ioType[10] = {0};
			if(len != 0){
				strncpy(ioType, decodeStr, len);
				int kind = getChannelNo((BYTE*)ioType);
				inf.setChannelNo(kind);
			}
			inf.setIoKind(ioKind);
			inf.setAddr(add);
			inf.setBit(cBit);
			//Bit:0 WORD:1
			int typeLen = (devType == DATA_SHORT) ? 1 : 0;
			inf.setTypeLen(typeLen);

			return stn;
		}
	}
	return (-2);							// アドレス範囲が不正
}

#include "PLCConfig.h"
using namespace configdata;

///////////////////////////////////////////////////////////
/**
* アドレス文字列をDecodeInfクラスに変換する関数である。 \n
* 本関数は接続先によりデコード処理の振り分け処理を行う。 \n
* @param	BYTE *host \n
* 			I:アドレス文字列 \n
* @param	DecodeInf& inf \n
* 			O:デコード結果格納先 \n
* @return	BYTE * \n
*			NULL:デコード失敗 \n
*			NULL以外:デコード成功 \n
* @see		\n
* @todo 1. 	2006.01.16 [NSV660]マルチベンダ(Siemens)対応 \n
* @todo 2. 	2006.03.24 [NSV660]新温調ユニット対応 \n
* @todo 3.	2006.06.19 [NSV660]三菱計算機リンク対応 \n
* @todo 4.	2006.10.11 [NSV670]安川MPシリーズ対応 \n
* @todo 5.	2007.08.03 [NSV700]三菱Qシリーズ対応 別メソッドを呼ぶように変更\n
* @todo 6.	2008.02.01 [NSV800]CJ2/EIP対応 \n
*/
BYTE *CFinsDecoder::decode(BYTE *host, DecodeInf& inf)
{
	char	*buf;
	short	nRet = 0;
	short	stn;
	
	buf = (char*)host;
	if (*buf == '\0') {				// ホストテキストが空
		nRet = -2;
	}
	else {
		_space_cut(buf);				// スペースをカット
		if (*buf == '$') {			// 先頭に$が入っている場合は、内部メモリー
			stn = PORT_EVT_NUM;
		}else {						// 局番の変換
			int i = 0;
			while (isdigit(*buf)) {
				i = i * 10 + (*buf - '0');
				buf++;
			}
			stn = i; ///@todo MAXHOSTのチェックは？
			// nn:xxxx の形式になっていない
			if ( *buf++ != ':' ) {
				nRet = -2;
			}
		}
	}
	
	if( nRet == -2 ){
		inf.setHost(nRet);	//ホスト情報(ホスト番号+デバイスの解析後またはそれ以降で)
		inf.setHostID(nRet);//ホスト情報(ホスト番号の解析時)
		return NULL;
	}
	
	//ホスト情報の登録
	inf.setHost(stn);		//ホスト情報(ホスト番号+デバイスの解析後またはそれ以降で)
	inf.setHostID(stn);		//ホスト情報(ホスト番号の解析時)
	PLCConfig hostInf(stn);
	inf.setModel(hostInf.getHostType());

	// todo 5. ホストに応じたデコード処理
	stn = decodeHost( buf, inf, hostInf.getHostType() );

	if(stn < 0 ){
		inf.setHost(stn);	//ホスト情報(ホスト番号+デバイスの解析後またはそれ以降で)
		return NULL;
	}

	return host;
}

///////////////////////////////////////////////////////////
/**
* アドレス文字列をDecodeInfクラスに変換する関数である。 \n
* 本関数は接続先nHostTypeによりデコード処理の振り分け処理を行う。 \n
*
* @param	char* buf \n
* 			I:デコードするアドレス文字列 \n
* @param	DecodeInf& inf \n
* 			O:デコード結果格納先 \n
* @param	int nHostType \n
* 			I:PLC機種番号 \n
*
* @return	short \n
*			負の値:デコード失敗 \n
*			0以上:ホスト番号 \n
* @see		CFinsDecoder::decode \n
* @note	 	2007.08.06 [NSV700] 新規作成 \n
* @todo 1.	2007.09.19 [NSV800] RockWell DF1対応 \n
*/
short CFinsDecoder::decodeHost( char* buf, DecodeInf& inf, int nHostType )
{
	if( !buf || !&inf ){
		return -2;
	}
	short stn = -1;

	switch( nHostType ){
	// 三菱MELSEC
	case configdata::MELSEC_A:
	case configdata::MELSEC_Q:
		stn = decodeHostForMitsu( buf, inf );
		break;
	// Siemens
	case configdata::SIEMENS_S7:
		stn = decodeHostForSiemens( buf, inf );
		break;
	// 新温調対応
	case configdata::EJ1:
		stn = decodeHostForThermoEJ1( buf, inf, 0 );
		break;
	case configdata::E5CN:
		stn = decodeHostForThermoEJ1( buf, inf, 1 );
		break;
	case configdata::E5ZN_New:
		stn = decodeHostForThermoEJ1( buf, inf, 2 );
		break;
	case configdata::E5A_ER_New:
		stn = decodeHostForThermoEJ1( buf, inf, 3 );
		break;
	// 三菱計算機リンク対応
	case configdata::MELSEC_A_C24:
		stn = decodeHostForMelsecAC24( buf, inf );
		break;
	// 安川MPシリーズ対応
	case configdata::YASUKAWA_MP:
		stn = decodeHostForYasukawaMP( buf, inf );
		break;
	// 三菱Qシリーズ対応
	case configdata::MELSEC_Q_MC:
		stn = decodeHostForMelsecQ_MC( buf, inf );
		break;
	// todo 1. DF1対応
	case configdata::DF1_SLC:
	case configdata::DF1_PLC5:
	case configdata::DF1_CTRL_COMPACT:
		stn = decodeHostForDF1( buf, inf );
		break;		
	/// [NSV800] CJ2対応
	/// [NSV840] NEX-NJ対応
	case configdata::NEX_NJ:
	case configdata::CJ2:
		stn = decodeHostForCJ2(buf, inf);
		break;		
	// 2008.04.17 [NSV700]横河FA-M3対応
	case configdata::YOKOGAWA_FA_M3:
		stn = decodeHostForFA_M3( buf, inf );
		break;
	// オムロン/温調/PTメモリ
	default:
		stn = decodeHostForOm( buf, inf );
		break;
	}
	
	return stn;
}


/**
* アドレス文字列をDecodeInfクラスに変換する関数である。 \n
* 本関数はシーメンスPLC専用の関数である。 \n
* @param	BYTE *host \n
* 			I:アドレス文字列 \n
* @param	DecodeInf& inf \n
* 			O:デコード結果格納先 \n
* @return	short \n
*			負の値:デコード失敗 \n
*			0以上:ホスト番号 \n
* @see		decode()\n
* @todo 1. 	2006.01.13 [NSV660]マルチベンダ(Siemens)対応 新規作成\n
*/
short CFinsDecoder::decodeHostForSiemens(char *decodeStr, DecodeInf& inf)
{
	const struct comms_data_type3 *x;		// デバイステーブルポインタ
	unsigned long add;						// アドレス
	unsigned long bit;						// ビット位置
	char *buf;								// ホストテキストポインタ
	short keta;								// アドレス部桁数
	char dev, dev2;							// デバイス名一時記憶用
	char cRet;
	char ctmp[10];
	short devType;
	unsigned short nBlockNo;

	buf = decodeStr;
	
	if (isalpha(*buf)) {
		dev = (char)toupper(*buf);			// デバイス名のセット
	}
	else {
		dev = ' ';
	}
	if (isalpha(*(buf + 1))) {
		dev2 = (char)toupper(*(buf + 1));			// デバイス名のセット
	}
	else {
		dev2 = '\0';
	}
	// デバイス種別の検索
	x = SIEMENS;
	while(x->dev){
		if (dev == x->dev) {
			if (dev2 == x->dev2) {
				break;
			}
		}
		x++;
	}
	if (!x->dev) {							// 一致する種別が無い
		return (-2);
	}

	buf += x->nDeviceSize;
	keta = (short)strlen(buf);
	if(x->dev == 'D'){
		if(!(keta == 11 || keta == 14)){
			return (-2);
		}
		memset(ctmp, '\0', sizeof(ctmp));
		memcpy(ctmp, buf, 4);
		nBlockNo = atoi(ctmp);
		buf += 6;
		keta = (short)strlen(buf);
	}else{
		nBlockNo = 0;
	}

	if ((3 <= keta) && (keta <= 8)) {		// 有効な桁数
		memset(ctmp, 0, sizeof(ctmp));
		if(keta >= 6){
			memcpy(ctmp, buf, keta - 2);
		}else{
			memcpy(ctmp, buf, keta);
		}
		cRet = _digi_to_n(ctmp, 0, &add, 0, 65535);
		if(add > x->nMaxAddr){
			return (-2);
		}
		memset(ctmp, 0, sizeof(ctmp));
		if (cRet == ' ') {					// スペースなら正常終了
			switch (keta) {
			case 5:				// DBW
				if(x->dev == 'D'){
					if(add > (x->nMaxAddr - 1)){
						return (-2);
					}
				}
				devType = DATA_SHORT;		// ワードタイプを設定
				bit = 0;
				break;
			case 8:				// DBX
				devType = DATA_BIT;			// ビットタイプを設定
				memcpy(ctmp, buf + (keta - 2), 2);
				cRet = _digi_to_n(ctmp, 0, &bit, 0, 7);
				if (cRet == ' ') {					// スペースなら正常終了
				}else{
					return (-2);
				}
				break;
			default:
				break;
			}
		}
		short stn = inf.getHost();
		unsigned char ioKind;
		switch (keta) {
		case 5:				// DBW
				ioKind = x->cWordCode;
			break;
		case 8:				// DBX
			ioKind = x->cBitCode;
			break;
		default:
			break;
		}
		short len = strlen(decodeStr) -(short)strlen( buf );
		char ioType[10] = {0};
		if(len != 0){
			strncpy(ioType, decodeStr, len);
			int kind = 0;
			const StrAndParm *_table = IOKIND_NAME_SIEMENS;
			while((NULL != _table) && (NULL != _table->str)){
				size_t len = strlen(_table->str);
				if (0 == strncmp(_table->str, ioType, len)){
					kind = _table->parm;
					break;
				}
				_table++;
			}

			inf.setChannelNo(kind);
		}
		inf.setIoKind(ioKind);
		inf.setBlockNo(nBlockNo);
		inf.setAddr(add);
		inf.setBit((char)bit);
		//Bit:0 WORD:1
		int typeLen = (devType == DATA_SHORT) ? 1 : 0;
		inf.setTypeLen(typeLen);
		return stn;
	}
	return (-2);
}


/**
* アドレス文字列をDecodeInfクラスに変換する関数である。 \n
* 本関数は新温調ユニット(EJ1/E5CN)専用の関数である。 \n
* @param	BYTE *host \n
* 			I:アドレス文字列 \n
* @param	DecodeInf& inf \n
* 			O:デコード結果格納先 \n
* @return	short \n
*			負の値:デコード失敗 \n
*			0以上:ホスト番号 \n
* @see		decode()\n
* @todo 1. 	2006.03.24 [NSV660]新温調ユニット(EJ1/E5CN)対応 新規作成\n
*/
short CFinsDecoder::decodeHostForThermoEJ1(char *decodeStr, DecodeInf& inf, int nType)
{
	const struct comms_data_type4 *x;		// デバイステーブルポインタ
	unsigned long add;						// アドレス
	unsigned long bit;						// ビット位置
	char *buf;								// ホストテキストポインタ
	short keta;								// アドレス部桁数
	char dev, dev2;							// デバイス名一時記憶用
	char cRet;
	char ctmp[10];
	short devType;
	short nSharp = 0;

	buf = decodeStr;

	// 号機番号取得
	short nUnitNo;
	if(buf[1] == '#'){
		memcpy(ctmp, buf, 1);
		ctmp[1] = '\0';
		buf+=2;
		nSharp = 2;
	}else if(buf[2] == '#'){
		memcpy(ctmp, buf, 2);
		ctmp[2] = '\0';
		buf+=3;
		nSharp = 3;
	}else{
		return (-2);
	}
	nUnitNo = atoi(ctmp);

	if (isalpha(*buf)) {
		dev = (char)toupper(*buf);			// デバイス名のセット
	}
	else {
		dev = ' ';
	}
	if (isalnum(*(buf + 1))) {
		dev2 = (char)toupper(*(buf + 1));			// デバイス名のセット
	}
	else {
		dev2 = '\0';
	}
	// デバイス種別の検索
	if(nType == 0){
		x = THERMO_EJ1;
	}else if (nType == 1){
		x = THERMO_E5CN;
	}else if (nType == 2){
		x = THERMO_E5ZN_New;
	}else if (nType == 3){
		x = THERMO_E5A_ER_New;
	}else{
		return (-2);
	}
	while(x->dev){
		if (dev == x->dev) {
			if (dev2 == x->dev2) {
				break;
			}
		}
		x++;
	}
	if (!x->dev) {							// 一致する種別が無い
		return (-2);
	}

	buf += 2;
	keta = (short)strlen(buf);
	if ((4 == keta) || (keta == 7)) {		// 有効な桁数
		memset(ctmp, 0, sizeof(ctmp));
		memcpy(ctmp, buf, keta);
		cRet = _digi_to_n(ctmp, 1, &add, 0, 65535);
		if(add > x->nMaxAddr){
			return (-2);
		}
		memset(ctmp, 0, sizeof(ctmp));
		if (cRet == ' ') {					// スペースなら正常終了
			switch (keta) {
			case 4:				// WORD
				devType = DATA_SHORT;		// ワードタイプを設定
				bit = 0;
				break;
			case 7:				// BIT
				devType = DATA_BIT;			// ビットタイプを設定
				memcpy(ctmp, buf + (keta - 2), 2);
// 2006.06.19	ミス発見
				cRet = _digi_to_n(ctmp, 0, &bit, 0, 15);
				if (cRet == ' ') {					// スペースなら正常終了
				}else{
					return (-2);
				}
				break;
			default:
				break;
			}
		}
		short stn = inf.getHost();
		unsigned char ioKind;
		switch (keta) {
		case 4:				// WORD
			ioKind = x->cWordCode;
			break;
		case 7:				// BIT
			ioKind = x->cBitCode;
			break;
		default:
			break;
		}
		short len = strlen(decodeStr) -(short)strlen( buf );
		char ioType[10] = {0};
		if(len != 0){
			strncpy(ioType, decodeStr + nSharp, len - nSharp);

//			int kind = getChannelNo((BYTE*)ioType);
			int kind = 0;
			const StrAndParm *_table = IOKIND_NAME_EJ1;
			while((NULL != _table) && (NULL != _table->str)){
				size_t len = strlen(_table->str);
				if (0 == strncmp(_table->str, ioType, len)){
					kind = _table->parm;
					break;
				}
				_table++;
			}

			inf.setChannelNo(kind);
		}
		inf.setIoKind(ioKind);
		inf.setBlockNo(nUnitNo);
		inf.setAddr(add);
		inf.setBit((char)bit);
		//Bit:0 WORD:1
		int typeLen = (devType == DATA_SHORT) ? 1 : 0;
		inf.setTypeLen(typeLen);
		return stn;
	}
	return (-2);
}


/**
* アドレス文字列をDecodeInfクラスに変換する関数である。 \n
* 本関数は三菱計算機リンク専用の関数である。 \n
* @param	BYTE *host \n
* 			I:アドレス文字列 \n
* @param	DecodeInf& inf \n
* 			O:デコード結果格納先 \n
* @return	short \n
*			負の値:デコード失敗 \n
*			0以上:ホスト番号 \n
* @see		decode()\n
* @todo 1. 	2006.06.19 [NSV660]三菱計算機リンク対応　新規作成\n
*/
short CFinsDecoder::decodeHostForMelsecAC24(char *decodeStr, DecodeInf& inf)
{
	const struct comms_data_type5 *x;		// デバイステーブルポインタ
	unsigned long add;						// アドレス
	unsigned long bit;						// ビット位置
	char *buf;								// ホストテキストポインタ
	short keta;								// アドレス部桁数
	char dev, dev2;							// デバイス名一時記憶用
	char cRet;
	char ctmp[10];
	short devType;
	short nSharp = 0;

	buf = decodeStr;

	if (isalpha(*buf)) {
		dev = (char)toupper(*buf);			// デバイス名のセット
	}
	else {
		dev = ' ';
	}
	if (isalpha(*(buf + 1))) {
		dev2 = (char)toupper(*(buf + 1));			// デバイス名のセット
	}
	else {
		dev2 = '\0';
	}
	// デバイス種別の検索
	x = MELSEC_A_C24_TABLE;
	while(x->dev){
		if (dev == x->dev) {
			if (dev2 == x->dev2) {
				break;
			}
		}
		x++;
	}
	if (!x->dev) {							// 一致する種別が無い
		return (-2);
	}
	if(dev2 == '\0'){
		buf++;
	}else{
		buf+=2;
	}

	// 拡張ファイルレジスタのバンク番号取得
	short nBankNo = 0;
	if(x->dev == 'Z'){
		nBankNo = atoi(buf);
		buf += 3;
	}

	keta = (short)strlen(buf);
	if (keta >= 4 && keta <= 8) {		// 有効な桁数
		memset(ctmp, 0, sizeof(ctmp));
		memcpy(ctmp, buf, keta);
		if(x->add_type == DEC4){
			cRet = _digi_to_n(ctmp, 0, &add, 0, 65535);
		}else{
			cRet = _digi_to_n(ctmp, 1, &add, 0, 65535);
		}
		memset(ctmp, 0, sizeof(ctmp));
		if (cRet == ' ') {					// スペースなら正常終了
			switch (keta) {
			case 4:				// 16進数ワード
			case 5:				// 10進数ワード
				devType = DATA_SHORT;			// ワードタイプを設定
				bit = 0;
				break;
			case 7:				// 16進数ビット
			case 8:				// 10進数ビット
				devType = DATA_BIT;			// ビットタイプを設定
				memcpy(ctmp, buf + (keta - 2), 2);
				cRet = _digi_to_n(ctmp, 0, &bit, 0, 15);
				if (cRet == ' ') {					// スペースなら正常終了
				}else{
					return (-2);
				}
				break;
			default:
				break;
			}
		}
		short stn = inf.getHost();
		unsigned char ioKind;
		if(devType == DATA_SHORT){
			ioKind = x->cWordCode;
		}else{
			ioKind = x->cBitCode;
		}
		short len = strlen(decodeStr) -(short)strlen( buf );
		char ioType[10] = {0};
		if(len != 0){
			strncpy(ioType, decodeStr + nSharp, len - nSharp);
			int kind = 0;
			const StrAndParm *_table = IOKIND_NAME_MELSEC_A_C24;
			while((NULL != _table) && (NULL != _table->str)){
				size_t len = strlen(_table->str);
				if (0 == strncmp(_table->str, ioType, len)){
					kind = _table->parm;
					break;
				}
				_table++;
			}

			inf.setChannelNo(kind);
		}
		inf.setIoKind(ioKind);
		inf.setBlockNo(nBankNo);
		inf.setAddr(add);
		inf.setBit((char)bit);
		//Bit:0 WORD:1
		int typeLen = (devType == DATA_SHORT) ? 1 : 0;
		inf.setTypeLen(typeLen);
		return stn;
	}
	return (-2);
}

/////////////////////////////////////////////////////////////////
/**
* アドレス文字列をDecodeInfクラスに変換する関数である。 \n
* 本関数は安川MPシリーズ専用の関数である。 \n
* @param	BYTE *host \n
* 			I:アドレス文字列 \n
* @param	DecodeInf& inf \n
* 			O:デコード結果格納先 \n
*
* @return	short \n
*			負の値:デコード失敗 \n
*			0以上:ホスト番号 \n
*
* @see		decode() \n
* @note 	2006.10.11 [NSV670]安川MPシリーズ対応　新規作成 \n
*/
short CFinsDecoder::decodeHostForYasukawaMP( char* host, DecodeInf& inf )
{
	if( host == NULL ){ return -2; }

	const struct comms_data_type6 *pDevTable = NULL;	/// デバイステーブルポインタ

	unsigned long add = 0;						/// アドレス
	unsigned long bit = 0;						/// ビット位置
	short IoKind = 0;							/// IO種別
	short Type = 0;								/// ビット・ワードタイプ
	short HostNo = 0;							/// ホスト番号
	char buf[64] = {0};							/// ホストテキストポインタ

	bool bStringFind = false;					/// 文字列がみつかったかのフラグ
	int nAddrStartPos = 0;						/// アドレスオフセット番号スタート位置
	
	strcpy( buf, host );
	pDevTable = YASKAWA_MP_TABLE;

	///デバイス文字列数の判別（アドレスオフセット番号スタート位置のチェック）
	for( int i = 0; pDevTable[i].dev[0] != '\0' ; i++ ){
		///テーブルの文字列とアドレス文字列先頭3文字が同じ場合
		if(  strncmp( pDevTable[i].dev, buf, 3 ) == 0 ){
			///3文字目が数値の場合continue
			if( !isalpha ( buf[2] ) ){
				continue;
			}
			bStringFind = true;	
			nAddrStartPos = 3;	///GIB,GIW,GMB,GMW
		}
		///テーブルの文字列とアドレス文字列先頭2文字が同じ場合
		else if( strncmp( pDevTable[i].dev, buf, 2 ) == 0 ){
			///3文字のデバイス名は最初の二文字は同じなので次の文字列を探す
			if( strncmp( pDevTable[i].dev, "GIB", 3 ) == 0 || strncmp( pDevTable[i].dev, "GIW", 3 ) == 0 ||
				strncmp( pDevTable[i].dev, "GMW", 3 ) == 0 || strncmp( pDevTable[i].dev, "GMB", 3 ) == 0 ){
				continue;
			}
			bStringFind = true;	
			nAddrStartPos = 2;	///IB,IW,MB,MW
		}
		else{
			continue;
		}
		
		///アドレスがビット
		if( pDevTable[i].dev_type == DATA_BIT ){
			if( pDevTable[i].cBitCode == -1 ){
				return -2;
			}
		///ワード
		}else{
			if( pDevTable[i].cBitCode == -1 ){
				return -2;
			}
		}
		
		int nbit = 0;	/// ビット位置
		///ビットの場合先に終端文字列をビット位置として取り出す。
		if( pDevTable[i].dev_type == DATA_BIT ){
			int nBufLen = strlen( buf );
			nbit = strtol( &buf[nBufLen - 1], NULL, 16 );
			buf[nBufLen - 1] = '\0';
		}

		
		///10進
		if( pDevTable[i].add_type == DEC4 ){
			///デバイス以降のアドレスオフセット値を数値に変換
			add = strtol( &buf[nAddrStartPos], NULL, 10 );
		///16進
		}else{
			///デバイス以降のアドレスオフセット値を数値に変換
			add = strtol( &buf[nAddrStartPos], NULL, 16 );
		}
		
		HostNo = inf.getHost();
		
		///デバイス種別の取得
		if( pDevTable[i].dev_type == DATA_SHORT ){
			IoKind = pDevTable[i].cWordCode;
		}else{
			IoKind = pDevTable[i].cBitCode;
		}
		
		///デコード結果格納
		inf.setIoKind( IoKind );
		inf.setBlockNo( 0 );	///< ブロック番号別格納 （0で固定）
		inf.setAddr( add );
		inf.setBit( nbit );
		inf.setTypeLen( pDevTable[i].dev_type );
		inf.setChannelNo( pDevTable[i].nChannel ); 
		
		///対象文字列が見付かったら終了
		break;
		
	}

	///アドレス文字列がテーブルから見つからなかった場合エラー
	if( !bStringFind ){
		return -2;
	}

	return HostNo;
}

/////////////////////////////////////////////////////////////////
/**
* アドレス文字列をDecodeInfクラスに変換する関数である。 \n
* 本関数は三菱Qシリーズ専用の関数である。 \n
*
* @param	BYTE *host \n
* 			I:アドレス文字列 \n
* @param	DecodeInf& inf \n
* 			O:デコード結果格納先 \n
*
* @return	short \n
*			負の値:デコード失敗 \n
*			0以上:ホスト番号 \n
*
* @see		decodeHost() \n
* @note 	2007.08.06 [NSV700] 三菱Qシリーズ対応 新規作成 \n
*/
short CFinsDecoder::decodeHostForMelsecQ_MC( char *decodeStr, DecodeInf& inf )
{
	if( !decodeStr || !&inf ){
		return -2;
	}
	
	const struct comms_data_type5 *DevTable = MELSEC_Q_MC_TABLE;	// デバイステーブルポインタ
	unsigned long add		= 0;									// アドレス
	unsigned long bit		= 0;									// ビット位置
	char *buf 				= decodeStr;							// ホストテキストポインタ
	short keta				= 0;									// アドレス部桁数
	char dev = 0, dev2 = 0;											// デバイス名一時記憶用
	char cRet				= 0;									// _digi_to_n返り値用
	char ctmp[10]			= {0};									// ワーク
	short devType			= 0;									// DATA_BIT:ビット、DATA_SHORT:ワード
		
	// デバイス名のセット
	if( isalpha( *buf ) ) {
		dev = ( char )toupper( *buf );
	}else{
		dev = ' ';
	}
	
	if( isalpha( *( buf + 1 ) ) ) {
		dev2 = ( char )toupper( *( buf + 1 ) ); // デバイス名のセット
		
	}else{
		dev2 = '\0';
	}
	
	// テーブル位置の検索
	while( DevTable->dev ){
		if( dev == DevTable->dev ){
			if( dev2 == DevTable->dev2 ){
				break;
			}
		}
		DevTable++;
	}
	
	// 一致する種別が無い
	if( !DevTable->dev ){
		return -2;
	}
	
	if( dev2 == '\0' ){
		buf++;
	}else{
		buf += 2;
	}
	
	short nBankNo = 0;		// 拡張ファイルレジスタ バンク番号
	
	if( DevTable->dev == 'Z' ){
		nBankNo = atoi( buf );
		buf += 3;
	}

	keta = ( short )strlen( buf );
	if( keta >= 4 && keta <= 8 ){		// 有効な桁数
		memset( ctmp, 0, sizeof( ctmp ) );
		memcpy( ctmp, buf, keta );
		
		if( DevTable->add_type == DEC4){
			cRet = _digi_to_n(ctmp, 0, &add, 0, 65535);
		}else{
			cRet = _digi_to_n(ctmp, 1, &add, 0, 65535);
		}
		
		memset( ctmp, 0, sizeof( ctmp ) );
		
		if( cRet == ' ' ){					// スペースなら正常終了
			switch( keta ){
			case 4:				// 16進数ワード
			case 5:				// 10進数ワード
				devType = DATA_SHORT;			// ワードタイプを設定
				bit = 0;
				break;
			case 7:				// 16進数ビット
			case 8:				// 10進数ビット
				devType = DATA_BIT;			// ビットタイプを設定
				memcpy( ctmp, buf + ( keta - 2 ), 2 );
				cRet = _digi_to_n( ctmp, 0, &bit, 0, 15 );
				if( cRet == ' ' ){					// スペースなら正常終了
				}else{
					return -2;
				}
				break;
				
			default:
				break;
			}
		}
		short stn = inf.getHost();									// ホストID
		short len = strlen( decodeStr ) - ( short )strlen( buf );	// 残りの文字列長さ
		unsigned char ioKind  = 0;									// IO種別
		char ioType[10] = {0};										// IO種別（文字列）
		int kind = 0;												// ADDRESS_NUMのnDevの値
		const StrAndParm *_table = IOKIND_NAME_MELSEC_Q_MC;			// デバイス検索テーブル
		
		if( devType == DATA_SHORT ){
			ioKind = DevTable->cWordCode;
		}else{
			ioKind = DevTable->cBitCode;
		}
		// デバイス種別の取得
		if( len != 0 ){
			strncpy( ioType, decodeStr, len );
			// 拡張ファイルレジスタの場合
			if( strstr( ioType, "ZR" ) != NULL ){
				ioType[2] = '\0';
			}
			while( ( NULL != _table ) && ( NULL != _table->str ) ){
				size_t len = strlen( _table->str );
				if ( 0 == strcmp( _table->str, ioType ) ){
					kind = _table->parm;
					break;
				}
				_table++;
			}
			inf.setChannelNo( kind );
		}
		
		// 各パラメータのセット
		inf.setIoKind( ioKind );
		inf.setBlockNo( nBankNo );
		inf.setAddr( add );
		inf.setBit( ( char )bit );
		//Bit:0 WORD:1
		int typeLen = ( devType == DATA_SHORT ) ? 1 : 0;
		inf.setTypeLen( typeLen );
		return stn;
	}
	return -2;
}

/////////////////////////////////////////////////////////////////
/**
* アドレス文字列をDecodeInfクラスに変換する関数である。 \n
* 本関数はDF1 PLC専用の関数である。 \n
*
* @param	BYTE *host \n
* 			I:アドレス文字列 \n
* @param	DecodeInf& inf \n
* 			O:デコード結果格納先 \n
*
* @return	short \n
*			負の値:デコード失敗 \n
*			0以上:ホスト番号 \n
*
* @see		decodeHost() \n
* @note 	2007.09.19 [NSV800] RockWell DF1対応 新規作成 \n
*/
short CFinsDecoder::decodeHostForDF1( char *decodeStr, DecodeInf& inf )
{
	const struct comms_data_type7* DF1Table = NULL;		// DF1のデコードテーブル
	char* buf	 			= decodeStr;				// ホストテキストポインタ
	char dev				= 0; 						// デバイス名一時記憶用
	char dev2				= 0;						// デバイス名一時記憶用
	char dev3				= 0;						// デバイス名一時記憶用
	int Target				= inf.getModel();			// PLC機種番号

	// DF1ホスト機種番号によるデコードテーブルの設定
	switch( Target ){
	case configdata::DF1_SLC:
		DF1Table = DF1_SLC_TABLE;
		break;
	case configdata::DF1_PLC5:
		DF1Table = DF1_PLC5_TABLE;
		break;
	case configdata::DF1_CTRL_COMPACT:
		DF1Table = DF1_CTRL_COMPACT_TABLE;
		break;
	default:
		return -2;
		break;
	}

	// デバイス名のセット
	if( isalpha( *buf ) ) {
		dev = ( char )toupper( *buf );
	}else{
		// CIO
		dev = 'N';
	}
	
	// 2文字目のデバイス名のセット
	if( isalpha( *( buf + 1 ) ) ) {
		dev2 = ( char )toupper( *( buf + 1 ) ); // デバイス名のセット
		
	}else{
		dev2 = '\0';
	}
	// DF1テーブルからデバイスの検索
	if( strstr( buf, "_" ) != NULL ){
		// EM0～EMC
		dev3 = *( buf + 2 ); 	// EMのバンク番号をセット
		
		while( DF1Table->dev ){
			if( dev3 == DF1Table->dev3 ){
				break;
			}
			DF1Table++;
		}
	}else{
		dev3 = '\0';
		while( DF1Table->dev ){
			if( dev == DF1Table->dev ){
				if( dev2 == DF1Table->dev2 ){
					// '\0'かどうか。EMのチェックのため
					if( dev3 == DF1Table->dev3 ){
						break;
					}
				}
			}
			DF1Table++;
		}
	}
	
	// 一致する種別が無い
	if( !DF1Table->dev ){
		return -2;
	}

	// アドレスオフセットまでポインタを進める
	if( dev == 'N' ){
		// CIO デバイスがないので何もしない。
	}else if( dev3 == '\0' ){
		// EMバンクつき以外(DM0000....)
		buf += 2;
	}else{
		// EMバンク付き(EM2_000000....)
		buf += 4;
	}
	
	char szAddrOffset[64]	= {0};			// アドレスオフセット格納用
	long Addr				= 0;			// アドレスオフセット
	int Bit					= 0;			// ビット位置
	int ioKind				= 0;			// FINS種別
	int typeLen				= 0;			// データタイプ
	
	// アドレスオフセットを取得
	strncpy( szAddrOffset, buf, DF1_ADDR_DIGIT );
	Addr = atoi( szAddrOffset );
	
	// 10桁を超える場合ビットアドレス
	char* BitPos = strstr( buf, "." );
	if( BitPos ){
		// ビット位置は'.'で区切られている
		BitPos++;
		Bit = atoi( BitPos );
		// ビットFINS種別のセット
		ioKind = DF1Table->cBitCode;
		typeLen = DATA_BIT;
	}else{
		Bit = 0;
		// ワードFINS種別のセット
		ioKind = DF1Table->cWordCode;
		typeLen = DATA_SHORT;
	}

	// DF1用のアドレス型にキャスト
	DF1_ADDRESS DF1Addr = {0};
	memcpy( ( void* )&DF1Addr, ( void* )&Addr, sizeof( DF1Addr ) );
	
	// 各パラメータのセット
	inf.setChannelNo( DF1Table->ChannelNo );
	inf.setIoKind( ioKind );
	inf.setBlockNo( DF1Addr.nFileNumber );
	inf.setAddr( DF1Addr.nElement );
	inf.setBit( static_cast< char >( Bit ) );
	
	//Bit:0 WORD:1
	inf.setTypeLen( typeLen );
	
	return inf.getHost();

}

//[2008.02.01][NSV800][CJ2/EIP対応][植田]
short CFinsDecoder::decodeHostForCJ2( char *host, DecodeInf& inf)
{
	if( !strncmp( host, "V", 1 ) ){
		return decodeHostForTAG( host, inf);
	}else{
		return decodeHostForOm( host, inf);
	}
	
}

////////////////////////////////////////////////////////////////////////////
/**
	@brief		ホスト情報のデコード(CIP)
	@param		host [in] アドレス情報
	@param		inf [out] デコード情報
	@return		ステーション番号（負ならエラー）
*/
//[2008.02.01][NSV800][CJ2/EIP対応][植田]
//[2010.02.16][NSV840][NEX-NJ対応][kajikawa] Bit情報をlistNoから計算して保存しておく
//[2014.10.30][APT14-014対応][kajikawa] L系配列変数のリスト番号情報も格納できるように桁数を拡張する（4桁→6桁）
short CFinsDecoder::decodeHostForTAG( const char *host, DecodeInf& inf)
{
	if( host == NULL ){ return -2; }

	char NumBuf[8] = {0};					/// ホストテキストポインタ

	//(例)[0123456789AB] Key:01234567 ListNo:89AB
	memcpy( NumBuf, &host[2], sizeof(char)*8 );
	unsigned long add = strtoul( NumBuf, NULL, 16 );				/// アドレス
	TAG_DEBUG_PRINT("decodeHostForTAG (%08x)\n", add );

	memset( NumBuf, 0x00, sizeof(NumBuf) );
	memcpy( NumBuf, &host[10], sizeof(char)*6 );				/// 順番号を6桁で定義している。
	unsigned long listNo = strtol( NumBuf, NULL, 16 );			/// リスト番号(順番号）
	TAG_DEBUG_PRINT("decodeHostForTAG list(%06x)\n", listNo );
		
	///デコード結果格納
	inf.setIoKind( TAG_AREANO );	/// IO種別
	inf.setAddr( add );				

	 //Bit:0 WORD:1 
	if( !strncmp( host, "VM", 2 ) ){	inf.setTypeLen( 1 );		//VM WORD
	}else{								inf.setTypeLen( 0 );		//VB Bit 
										inf.setBit( listNo % 16 );	//Bit情報を保存
	}
	 
	inf.setChannelNo( TAG_AREANO );	/// エリア種別番号
	inf.setListNo( listNo );
	inf.setTagFlg( true );			//タグ情報
		
	//書込みエラー時タグ名表示対応 VM情報を保存
	BYTE temp_AddressTag[RESPCODE_ADDRESS_SIZE];
	temp_AddressTag[0] = TAG_AREANO;//タグかアドレスかを判別するためのフラグ
	temp_AddressTag[1] = 0xFF;//リザーブ
	temp_AddressTag[2] = (BYTE)((add & 0xff000000) >> 24);
	temp_AddressTag[3] = (BYTE)((add & 0x00ff0000) >> 16);
	temp_AddressTag[4] = (BYTE)((add & 0x0000ff00) >> 8);
	temp_AddressTag[5] = (BYTE)(add & 0xff);
	inf.setAddressTag( (BYTE *)&temp_AddressTag,sizeof(temp_AddressTag) );

	if( listNo == DATATYPEERROR_FLG ){
		return DECODER_DATATYPE_ERROR;		//データ型の不一致
	}

	return inf.getHost();
}

/////////////////////////////////////////////////////////////////
/**
* アドレス文字列をDecodeInfクラスに変換する関数である。 \n
* 本関数は横河FA-M3専用の関数である。 \n
* @param	BYTE *host \n
* 			I:アドレス文字列 \n
* @param	DecodeInf& inf \n
* 			O:デコード結果格納先 \n
*
* @return	short \n
*			負の値:デコード失敗 \n
*			0以上:ホスト番号 \n
*
* @see		decode() \n
* @note 	2008.04.17 [NSV700]横河FA-M3対応　新規作成 \n
*/
short CFinsDecoder::decodeHostForFA_M3( char* host, DecodeInf& inf )
{
	if( host == NULL ){
		return -2;
	}

	const struct comms_data_type6 *pDevTable = NULL;	/// デバイステーブルポインタ

	unsigned long nblock = 0;					/// ブロック
	unsigned long add = 0;						/// アドレス
	unsigned long bit = 0;						/// ビット位置
	short IoKind = 0;							/// IO種別
	short Type = 0;								/// ビット・ワードタイプ
	short HostNo = 0;							/// ホスト番号
	char buf[64] = {0};							/// ホストテキストポインタ

	bool bStringFind = false;					/// 文字列がみつかったかのフラグ
	int nAddrStartPos = 0;						/// アドレスオフセット番号スタート位置
	
	strcpy( buf, host );
	pDevTable = FA_M3_TABLE;

	///デバイス文字列数の判別（アドレスオフセット番号スタート位置のチェック）
	for( int i = 0; pDevTable[i].dev[0] != '\0' ; i++ ){
		///テーブルの文字列とアドレス文字列先頭3文字が同じ場合
		if(  strncmp( pDevTable[i].dev, buf, 2 ) == 0 ){
			bStringFind = true;	
			nAddrStartPos = 2;	///TU,TP,TI,TS,CU,CP,CI,CS
		}
		///テーブルの文字列とアドレス文字列先頭1文字が同じ場合
		else if( strncmp( pDevTable[i].dev, buf, 1 ) == 0 ){
			if( isalpha ( buf[1] ) ){
				continue;
			}
			bStringFind = true;	
			nAddrStartPos = 1;	///X,Y,I,E,M,L,D,B,R,Z,W
		}
		else{
			continue;
		}
		
		///アドレスがビット
		if( pDevTable[i].dev_type == DATA_BIT ){
			if( pDevTable[i].cBitCode == -1 ){
				return -2;
			}
		///ワード
		}else{
			if( pDevTable[i].cBitCode == -1 ){
				return -2;
			}
		}
		
		Type = DATA_BIT;
		int nbit = 0;	/// ビット位置
		///ビットの場合先に終端文字列をビット位置として取り出す。
		if( pDevTable[i].dev_type == DATA_BIT ){
			char* WordPos = strstr( buf, "W" );
			if( WordPos ){
				nbit = 0;
				Type = DATA_SHORT;
			}else{
				char* BitPos = strstr( buf, "." );
				if( BitPos ){
					BitPos++;
					nbit = atoi( BitPos );
				}else{
					nbit = 0;
				}
			}
		}else{
			Type = DATA_SHORT;
			char* BitPos = strstr( buf, "." );
			if( BitPos ){
				// ビット位置は'.'で区切られている
				BitPos++;
				nbit = atoi( BitPos );
				Type = DATA_BIT;
			}else{
				nbit = 0;
			}

		}
		
		///10進
		if( pDevTable[i].add_type == DEC4 ){
			///デバイス以降のアドレスオフセット値を数値に変換
			add = strtol( &buf[nAddrStartPos], NULL, 10 );
		///16進
		}else{
			///デバイス以降のアドレスオフセット値を数値に変換
			add = strtol( &buf[nAddrStartPos], NULL, 16 );
		}
		
		HostNo = inf.getHost();
		
		///デバイス種別の取得
		if( pDevTable[i].dev_type == DATA_SHORT ){
			if( Type == DATA_BIT ){
				IoKind = pDevTable[i].cWordCode & 0x7F;
			}else{
				IoKind = pDevTable[i].cWordCode;
			}
		}else{
			if( Type == DATA_SHORT ){
				IoKind = pDevTable[i].cWordCode;
			}else{
				IoKind = pDevTable[i].cBitCode;
			}
		}
		
		//X,Y
		if( (IoKind & 0x7F ) == 0x14 ||	(IoKind & 0x7F ) == 0x15 ){
			nblock = add / 10000;
			add = add - nblock * 10000;
		}
		//L
		else if( (IoKind & 0x7F ) == 0x13 ){
			nblock = add / 10000;
			add = add - nblock * 10000;
		}
		//W
		else if( (IoKind & 0x7F) == 0x12 ){		// 2008.6.20 不具合修正
			nblock = add / 10000;
			add = add - nblock * 10000;
		}
		//B
		else if( (IoKind & 0x7F ) == 0x0C ){	// 2008.6.20 不具合修正
			nblock = (add & 0xFFFF0000) >> 16;
			add &= 0xFFFF;
		}

//Debug
#if 0
fprintf(fp, "[CFinsDecoder::decodeHostForFA_M3]dev=%d, block=%d, add=%d, bit=%d, kind=%02X\n", pDevTable[i].nChannel, nblock, add, nbit, IoKind);
#endif
//

		///デコード結果格納
		inf.setIoKind( IoKind );
		inf.setBlockNo( nblock );	///< ブロック番号別格納 （0で固定）
		inf.setAddr( add );
		inf.setBit( nbit );
		inf.setTypeLen( Type );
		inf.setChannelNo( pDevTable[i].nChannel ); 
		///対象文字列が見付かったら終了
		break;
		
	}

	///アドレス文字列がテーブルから見つからなかった場合エラー
	if( !bStringFind ){
		return -2;
	}

	return HostNo;
}
