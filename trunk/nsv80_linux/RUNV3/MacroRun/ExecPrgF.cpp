/*	@(h) ExecProgF.cpp

    @(s) 
		Operand 実行 ﾌﾟﾛｸﾞﾗﾑ(F??)
*/
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif
//===================================================================
// [NSV3 Porting]  swap macro
//===================================================================
#ifdef _LINUX
#define SWAPWORD(a) ((a>>8)&0xff)|((a<<8)&0xff00)
#endif/*_LINUX*/
#ifdef	_LINUX
extern COMMON_DATA		*wincmn;
extern int WINAPI PNLStopMonitorControl(void *pHandle, int nMonFlag );
#endif
/*
	FLOOR --> ExecMath
*/
/*
	FTOA,FTOAW
*/
int ExecFTOA(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK sv,dv;
	char str[MAX_STRING_CHAR+1];

	ASSERT(stk != NULL);
	ASSERT(stkp != NULL);
	ASSERT(pParam != NULL);

	get_stkval(&stk[--(*stkp)],&sv,pParam->pHandle);
	memmove(&dv,&stk[--(*stkp)],sizeof(MACRO_STACK));
	if(sv.nFlag != ANS_DOUBLE_F)
		return -1;
	sprintf(str,"%G",sv.data.dv);
	if(nCode == 113){	/* FTOA */
		if(set_stkstr(&dv,str,STRING_TYPE_M,pParam->pHandle) < 0)
			return -1;
	} else {			/* FTOAW */
		if(set_stkstr(&dv,str,STRING_TYPE_M2U,pParam->pHandle) < 0)
			return -1;
	}
	return 0;
}

/**
 * マクロ情報からアドレス構造体を取り出して返す関数です \n
 * 
 * @param PMACRO_STACK stk \n
 *         I: マクロ情報スタックの先頭ポインタ \n
 * @param ADDRESS_NUM stk \n
 *         O: アドレス構造体のポインタ \n
 *
 * @return 0:正常終了／-1:ｴﾗｰ発生(ｱﾄﾞﾚｽ構造体取得失敗）\n
 *
 * @see ExecFINS()
 *
 */
static int GetMacroStackToAddressNum( PMACRO_STACK stk,ADDRESS_NUM 	*aNum ) 
{
	BYTE 			*pData 	= NULL;
#ifdef SH_4
	ADDRESS_NUM 	aNumWk;
#endif /*SH_4*/

	/// パラメータ検査
	if( stk == NULL ) 		{ return -1; }
	if( aNum == NULL ) 		{ return -1; }

	/// 各種初期化処理
	memset( &aNumWk,  0x00, sizeof(ADDRESS_NUM));

	/// マクロ情報スタック情報にアドレス構造体が入っているか検査する
	switch(stk->nFlag){
	case BIT_F	:		/// 1 NS専用Bit定義（Local指定or値指定）
	case WORD_F	:		/// 2 NS専用Word定義（Local指定or値指定）
	case LONG_F	:		/// 3 NS専用Long定義（Local指定or値指定）
		break;
	default:
		/// 上記パターン以外は、エラーとする。文字列(Sのパラメータ)の場合
		/// 但し、文字列指定でLocalアドレス指定の場合は、WORD_Fとなるので
		/// 上記ケースとなる
		return -1;
	}

	/// マクロ情報スタック情報からアドレス構造体を取り出す
	/// データ構造は、以下のようになっている
	///	型	    		変数名		ｻｲｽﾞByte	説明
	///	short	 		nByteLen	2		マクロデータサイズ＝１８(MACRO_OBJ部)
	///	unsigned short	nCode		2		マクロ命令コード＝０	(MACRO_OBJ部)
	///	unsigned short	nFlag		2		マクロデータフラグ＝２	(MACRO_OBJ部)
	///	ADDRESS_NUM		aNum		8		アドレス構造体			(マクロデータ部)
	pData = (BYTE*)stk->pObj;			/// MACRO_OBJ部
	pData += sizeof(MACRO_OBJ);			/// data部先頭へ

#ifdef SH_4
	cpy_ADDRESS_NUM( &aNumWk, (void *)pData );
	memcpy( aNum,  &aNumWk, sizeof(ADDRESS_NUM));
#else /*SH_4*/
	aNum = (ADDRESS_NUM*)pData;
#endif /*SH_4*/

	/// アドレス構造体をエンディアン変換する
#ifdef CPU_BIGEND
	IPSSChgEndianAdr( aNum );
#endif /* CPU_BIGEND */

	return 0;
}

/**
 * FINSマクロのノードアドレス変換処理 \n
 * @param PFINS_INPUT pInput \n
 *         I: 通信設定情報 \n
 * @param char* cmd \n
 *         I/O: FINSコマンド \n
 *
 * @return 0:正常終了／-1:ｴﾗｰ発生\n
 *
 * @see ExecFINS()
 * @todo 1. 2004.05.17 [NSV6] ｲﾝﾊﾞｰﾀ(2804)、ｻｰﾎﾞﾄﾞﾗｲﾊﾞ(2806)ｺﾏﾝﾄﾞ対応
 * @todo 2. 2004.07.02 [NSV6] Compoway/F(2803)ｺﾏﾝﾄﾞ対応
 * @todo 3. 2006.03.17 [NSV660] ComponetIP(2802)ｺﾏﾝﾄﾞ対応
 */
static int ChangeFinsCommand( PFINS_INPUT pInput, char* cmd ) 
{
	if( !pInput ){ return -1; }

	if( pInput->bSlaveFlag ){
		if( ( cmd[0] == 0x28 && cmd[1] == 0x01) || 	// DeviceNet
			( cmd[0] == 0x28 && cmd[1] == 0x04) ){	// todo 1. ｲﾝﾊﾞｰﾀ
			cmd[2] = pInput->nSlaveNodeAddr;

		}else if( ( cmd[0] == 0x28 && cmd[1] == 0x03 ) ){	// todo 2. Compoway/F
			int nDigit1,nDigit2;	/// 1,2桁目ﾜｰｸ
			nDigit1 = (pInput->nSlaveNodeAddr / 10);	nDigit1 += '0';
			nDigit2 = (pInput->nSlaveNodeAddr % 10);	nDigit2 += '0';
			cmd[2] = nDigit1;	cmd[3] = nDigit2;

		}else if( ( cmd[0] == 0x28 && cmd[1] == 0x06 ) ){	// todo 1. ｻｰﾎﾞﾄﾞﾗｲﾊﾞ
			/// ｻｰﾎﾞﾄﾞﾗｲﾊﾞの場合、ASCIIｺｰﾄﾞでｾｯﾄしておく
			if( pInput->nSlaveNodeAddr >= 0 && pInput->nSlaveNodeAddr <= 9 ){
				cmd[2] = pInput->nSlaveNodeAddr+'0';
			}else if( pInput->nSlaveNodeAddr >= 10 && pInput->nSlaveNodeAddr <= 15 ){
				cmd[2] = (pInput->nSlaveNodeAddr-10)+'A';
			}
		}else if( ( cmd[0] == 0x28 && cmd[1] == 0x02 ) ){	// todo 3. ComponetIP
			cmd[3] = pInput->nSlaveNodeAddr;

		}
	}

	return 0;
}

/**
 * FINSマクロ実行処理関数です \n
 * FINSマクロ用マクロデータを解析し対応する処理を実行する。
 * 
 * @param int  nCode \n
 *         I: マクロ命令コード（0～1FF）\n
 * @param PMACRO_STACK stk \n
 *         I: マクロ情報スタックの先頭ポインタ \n
 * @param int  *stkp \n
 *         I: マクロ情報スタックの現在処理位置 \n
 * @param PMACRO_PARAM pParam \n
 *         I: マクロパラメータ構造体のポインタ \n
 *			（部品ハンドル,マクロデータ,イベント処理番号, 入力情報
 *
 * @return 0:正常終了／-1:ｴﾗｰ発生(各関数でｴﾗｰ発生した場合）\n
 *
 * @see ExecMain()
 * @todo 1. 2005.02.14 [NSV621] ﾓﾆﾀ性能改善対応
 * @todo 2. 2006.03.17 [NSV660] FINSコマンドノードアドレス書き換え処理関数化
 *
 */
int ExecFINS(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK 	s;
	BOOL			bIcf = FALSE;
	short			sNet= 0,sNode=0,sUnit=0,sLen=0,sS=0,sOrgLen=0;
	short			sResOff=0,sResLen=0;
	ADDRESS_NUM 	aNum 	= {NULL};
	BYTE 			*pData 	= NULL;
	char 			cstr[((MAX_STRING_CHAR*2)+1)]="";		// 2003.06.30 256→512
	char 			cmd[(MAX_COMM_BUF_SIZ+1)]="";			// 2003.06.30 256→1024
	BYTE			cwk=0;
	short			i,j;
	long			lDat = 0l;
#ifdef SH_4
	ADDRESS_NUM 	aNumWkS = {NULL};
#endif /*SH_4*/
	short			nRet;

	/// エラー条件
	/// 異常レスポンスとしては、以下のケースでエラーとする。（呼び出し元でマクロエラー表示）
	/// ICF値を取得するget_stkvalの戻りが0以下かICF値が、０，１以外→エラー
	/// Res_Adrのﾃﾞｰﾀﾌﾗｸﾞが WORD_F、LONG_F、BIT_F以外→エラー
	/// Res_leng値を取得するget_stkvalの戻りが0以下かRes_lengのﾃﾞｰﾀﾌﾗｸﾞが WORD_F、LONG_F以外→エラー
	/// Res_offset値を取得するget_stkvalの戻りが0以下→エラー
	/// Souce値を取得するget_stkstrの戻りが0以下→エラー
	/// S_Leng値を取得するget_stkvalの戻りが0以下と256以上→エラー
	/// S値を取得するget_stkvalの戻りが0以下→エラー
	/// u値を取得するget_stkvalの戻りが0以下→エラー
	/// n値を取得するget_stkvalの戻りが0以下→エラー
	/// N値を取得するget_stkvalの戻りが0以下→エラー

	/// STACK s10,s9,s8,s7,s6,    s5,   s4,        s3,      s2,     s1
	/// FINS（N,  n, u, S, S_Leng,Souce,Res_offset,Res_leng,Res_Adr,Icf）;
	/// マクロ情報スタックからMACRO_OBJを取り出し、パラメータを準備する。
	/// PTメモリから値を取り出す場合は、IPSSGetMemData()関数で取り出す。
	/// FINSコマンド送受信は、IPSSSendFinsCmd()関数をCallする。
	/// ※テストランでは、処理を行わないため正常リターンとしておく。
	/// フォーマット：ＦＩＮＳ（Ｎ, ｎ, ｕ, Ｓ, S_leng,, Source, Res_offset, Res_leng, Res_Adr, Icf）;
	/// ●マクロＦＩＮＳ命令のデータ構成項目
	///   構成項目		説明
	///	s1:MACRO_OBJ	Icf			（数値定数／ＮＳ内部メモリ指定）
	///	   マクロデータ
	///	s2:MACRO_OBJ	Res_adr		（数値定数／ＮＳ内部メモリ指定）
	///	   マクロデータ
	///	s3:MACRO_OBJ	Res_leng	（数値定数／ＮＳ内部メモリ指定）
	///	   マクロデータ
	///	s4:MACRO_OBJ	Res_offset	（数値定数／ＮＳ内部メモリ指定）
	///	   マクロデータ
	///	s5:MACRO_OBJ	Source		（数値定数／ＮＳ内部メモリ指定）
	///	   マクロデータ
	///	s6:MACRO_OBJ	S_leng		（数値定数／ＮＳ内部メモリ指定）
	///	   マクロデータ
	///	s7:MACRO_OBJ	S			（文字列定数／ＮＳ内部メモリ指定）
	///	   マクロデータ
	///	s8:MACRO_OBJ	u			（数値定数／ＮＳ内部メモリ指定）
	///	   マクロデータ
	///	s9:MACRO_OBJ	n			（数値定数／ＮＳ内部メモリ指定）
	///	   マクロデータ
	///	s10:MACRO_OBJ	N			（数値定数／ＮＳ内部メモリ指定）
	///	   マクロデータ


	/// パラメータ検査
	if( stk == NULL ) 		{ return -1; }
	if( pParam == NULL ) 	{ return -1; }

	/// 各種初期化処理
	memset( &s,    0x00, sizeof(MACRO_STACK));
	memset( cstr, 0x00, sizeof(cstr));
	memset( cmd,  0x00, sizeof(cmd));

	memset( &aNum   , 0x00, sizeof(ADDRESS_NUM));
	memset( &aNumWkS, 0x00, sizeof(ADDRESS_NUM));

	/// s1->Icfの値取得
	if ( get_stkval(&stk[--(*stkp)],&s,pParam->pHandle) < 0 ) {
		return -1;
	}
	bIcf = s.data.lv;

	/// s2->Res_Adrの値取得
	memmove(&s,&stk[--(*stkp)],sizeof(MACRO_STACK));
	if ( GetMacroStackToAddressNum( &s, &aNum ) < 0 ) {
		return -1;
	}

	/// s3->Res_lengの値取得
	if( get_stkval(&stk[--(*stkp)],&s,pParam->pHandle) < 0 ) {
		return -1;
	}
	sResLen = s.data.lv;

	/// s4->Res_offsetの値取得
	if ( get_stkval(&stk[--(*stkp)],&s,pParam->pHandle) < 0 ) {
		return -1;
	}
	sResOff = s.data.lv;

	/// s5->Souceの値取得
	if ( get_stkval(&stk[--(*stkp)],&s,pParam->pHandle) < 0 ) {
		return -1;
	}
	sS = s.data.lv;

	/// s6->S_Leng値を取得する
	if ( get_stkval(&stk[--(*stkp)],&s,pParam->pHandle) < 0 ) {
		return -1;
	}
	sLen = sOrgLen = s.data.lv;

	/// s7->Sの値取得
	memmove(&s,&stk[--(*stkp)],sizeof(MACRO_STACK));
	if( GetMacroStackToAddressNum( &s, &aNumWkS ) == 0 ){
		/// PTメモリ指定なので、PTメモリから値を取得する。
		/// PTメモリからデータを呼び出す(CH単位で読み出すので長さ／２で取り出す)
		if( (sLen%2) ) { sLen+=1; }
		if( sLen < 2 || sLen > MAX_STRING_CHAR ) {
			/// 取得ﾊﾞｲﾄ数が2以下か256以上は、エラーとする。2003.06.30 APT03-026不具合対応
			return -1;
		}
		if(IPSSGetMemData(pParam->pHandle,&aNumWkS,(void *)cmd,(sLen/2),0, INVALID_CHECK_PTMEM, false) < 0) {
			//通信自動復帰ありでシステムメニューに移行しない場合は
			//マクロエラーダイアログを表示しない
			if(wincmn->getfAutoRevert() && !wincmn->getnErrToSysMenu()){
				return -2;
			}
			return -1;
		}

		TRACE4(("ExecFINS(S) IPSSGetMemData cstr:[\n"));
		/// 2801コマンドでpParamに入力値が入っている場合は、ｽﾚｰﾌﾞﾉｰﾄﾞｱﾄﾞﾚｽを確認し、
		/// ﾃﾞｰﾀ部のｱﾄﾞﾚｽ値と書換えを行う (02.09.24 仕様変更追加)
		if ( pParam ) {
			// todo 2.
			// FINSコマンドのノードアドレス変換
//===================================================================================================
// [NSV3 Porting] Swap required at the time of writing into the internal memory for SAP object : SAP
//==================================================================================================
#ifdef _LINUX
				if(( cmd[0]==0x01 || cmd[0]==0x02 || cmd[0]==0x03 || cmd[0]==0x04 || cmd[0]==0x06 )&& cmd[1]==0x28){
					WCHAR *cmd_dmy = (WCHAR*)cmd;
					for(int i=0;i<(sizeof(cmd)/2);i++)
						cmd_dmy[i] = SWAPWORD(cmd_dmy[i]);
				}
#endif/*_LINUX*/
			ChangeFinsCommand( ( PFINS_INPUT )pParam->inpData, cmd );
		}

		/// Binaryﾃﾞｰﾀを文字列ﾃﾞｰﾀに変換する。
		/// (指定された長さ分変換する)
		for( i=0,j=0; i<sOrgLen ; i++,j+=2 ){
			cwk = cmd[i];
			sprintf( &cstr[j], "%02X", cwk);
			TRACE4(("0x%02X ", cwk));
		}
		sLen = sOrgLen ;
		
		TRACE4(("\n-->%s\n", cstr));

	} else {
		/// 設定されている文字列ﾃﾞｰﾀを取得する。
		/// 文字列ﾃﾞｰﾀは、UNICODEで格納されているでMULTIBYTEに変換する
		if(get_stkstr(&s,cstr,MAX_STRING_CHAR,STRING_TYPE_M,pParam->pHandle) < 0) {
			return -1;
		}
		TRACE4(("ExecFINS(S) get_stkstr cstr:%s\n", cstr));
	}
	
	/// s8->u値を取得する
	if ( get_stkval(&stk[--(*stkp)],&s,pParam->pHandle) < 0 ) {
		return -1;
	}
	sUnit = s.data.lv;
	
	/// Fo032 5164　5106の再仕様変更 : 2002.12.18 add by S.Nakata
	/// イーサネット／CLKへの送信時＋１６していた箇所を削除
	/// 次バージョンでは、何かしらフラグを追加し＋１６する仕様となる可能性あり
	/// Fo032 5106仕様変更   : 2002.12.09 add by S.Nakata
	/// s5->Souceの値が≧3の場合は、UNIT番号+16の値とする
///	if ( sS >= 3 ) {
///		sUnit += 16;
///	}

	/// s9->n値を取得する
	if ( get_stkval(&stk[--(*stkp)],&s,pParam->pHandle) < 0 ) {
		return -1;
	}
	sNode = s.data.lv;

	/// s10->N値を取得する
	if ( get_stkval(&stk[--(*stkp)],&s,pParam->pHandle) < 0 ) {
		return -1;
	}
	sNet = s.data.lv;

	///  マクロ情報を以下の文字列に変換する
	///  pString(=cmd)="1,1,2,28011E0E0095000164,0,1,10,2,$W32768,0" 最大:3+3+3+512+3+1+5+5+7+1+9(,分)=545
	if( IPSSFinsMacroStructToStr(pParam->pHandle, sNet,  sNode,  sUnit, cstr,  sLen,  
								sS, sResOff,  sResLen,  &aNum,  bIcf, cmd ) < 0 ) {
		return -1;
	}	
	TRACE4(("ExecFINS cmd[%s]\n", cmd));

	/// todo 1. NSV621: ﾓﾆﾀ性能改善制御対応(ﾓﾆﾀとSB/SW停止要求をﾏｸﾛ単位で行う)
    PNLStopMonitorControl(pParam->pHandle, (MONITOR_MASK|SBSW_MASK) );

	///  指定されたＦＩＮＳコマンドを送信する。
	/// [NSJ]ｼｽﾃﾑﾒﾆｭｰ以外の場合はｴﾗｰﾘﾀｰﾝあり、ｼｽﾃﾑﾒﾆｭｰの場合はﾏｸﾛ側でｴﾗｰ処理するので正常ﾘﾀｰﾝのみ */
	nRet = IPSSSendReciveCommand(pParam->pHandle, cmd);
	if( IPSSIsSystemMenu( pParam->pHandle, -1 ) == 0 &&
		nRet < 0 ){
		//通信自動復帰ありでシステムメニューに移行しない場合は
		//マクロエラーダイアログを表示しない
		if(wincmn->getfAutoRevert() && !wincmn->getnErrToSysMenu()){
			return -2;
		}
		return -1;
	}else{
		return 0;
	}
  }

///////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * マクロコードをコピーする \n
 * 
 * @param PMACRO_STACK pStack \n
 *        I/O: マクロ情報スタックの先頭ポインタ \n
 *
 * @return 0:正常終了／-1:ｴﾗｰ発生\n
 *
 *
 */
int CloneMacroObj(PMACRO_STACK pStack)
{
	if (pStack->pObj) {
		PMACRO_OBJ pObj = (PMACRO_OBJ)malloc(pStack->pObj->nByteLen);
		if (!pObj) {
			return -1;
		}

		memmove(pObj, pStack->pObj, pStack->pObj->nByteLen);
		pStack->pObj = pObj;
	}

	return 0;
}

///////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * マクロコードを格納するメモリをリリースする \n
 * 
 * @param PMACRO_STACK pStack \n
 *        I/O: マクロ情報スタックの先頭ポインタ \n
 *
 * @return void\n
 *
 *
 */
void FreeMacroObj(PMACRO_STACK pStack)
{
	if (pStack->pObj) {
		free(pStack->pObj);
		pStack->pObj=NULL;
	}
}

///////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Float演算用マクロ実行処理関数です \n
 * F3=FADD(F1,F2) ：スタックに詰まれたF1とF2を加算した結果を返す。
 * 
 * @param int  nCode \n
 *         I: マクロ命令コード（0x1C0）\n
 * @param PMACRO_STACK stk \n
 *         I/O: マクロ情報スタックの先頭ポインタ \n
 * @param int  *stkp \n
 *         I/O: マクロ情報スタックの現在処理位置 \n
 * @param PMACRO_PARAM pParam \n
 *         I: マクロパラメータ構造体のポインタ \n
 *			（部品ハンドル,マクロデータ,イベント処理番号, 入力情報
 *
 * @return 0:正常終了／-1:ｴﾗｰ発生(各関数でｴﾗｰ発生した場合）\n
 *
 * @see ExecMain()
 *
 */
int ExecFAdd(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK stk_f1={0}, stk_f2={0} , left={0}, right={0}, result={0};

	/// 強制的にセットし2ﾜｰﾄﾞﾃﾞｰﾀを取得する
	memmove(&stk_f1,&stk[--(*stkp)],sizeof(MACRO_STACK));
	memmove(&stk_f2,&stk[--(*stkp)],sizeof(MACRO_STACK));

	if (CloneMacroObj(&stk_f1) != -1 && CloneMacroObj(&stk_f2) != -1) {
		if( stk_f1.nFlag == WORD_F ) {		// 第1ﾊﾟﾗﾒｰﾀがPTﾒﾓﾘ指定か？
			stk_f1.nFlag = FLOAT_F;
			if( stk_f1.pObj ) {stk_f1.pObj->nFlag=FLOAT_F;}
		} else {							// 第1ﾊﾟﾗﾒｰﾀが直接指定
			stk_f1.nFlag = FLOAT_F;
			if( stk_f1.pObj ) {stk_f1.pObj->nFlag=CONSTD_F;}
		}
		if( stk_f2.nFlag == WORD_F ) {		// 第2ﾊﾟﾗﾒｰﾀがPTﾒﾓﾘ指定か？
			stk_f2.nFlag = FLOAT_F;
			if( stk_f2.pObj ) {stk_f2.pObj->nFlag=FLOAT_F;}
		} else {							// 第2ﾊﾟﾗﾒｰﾀが直接指定
			stk_f2.nFlag = FLOAT_F;
			if( stk_f2.pObj ) {stk_f2.pObj->nFlag=CONSTD_F;}
		}
		if (get_stkval(&stk_f2, &left,pParam->pHandle) < 0
					|| get_stkval(&stk_f1, &right, pParam->pHandle) < 0){
			FreeMacroObj(&stk_f1);
			FreeMacroObj(&stk_f2);
			return -1;
		}
		result.nFlag = ANS_DOUBLE_F;
		result.data.dv = left.data.dv + right.data.dv;
		memmove(&stk[(*stkp)++],&result,sizeof(MACRO_STACK));
	}

	FreeMacroObj(&stk_f1);
	FreeMacroObj(&stk_f2);

	return 0;
}

///////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Float演算用マクロ実行処理関数です \n
 * F3=FCOMP(F1,F2) ：スタックに詰まれたF1とF2を比較した結果を返す。\n
 * 比較条件：("=="  ">"  "<" )\n
 * 結果は、F3=0：一致、F1<F2：-1、F1>F2：+1
 * @param int  nCode \n
 *         I: マクロ命令コード（0x1C4）\n
 * @param PMACRO_STACK stk \n
 *         I/O: マクロ情報スタックの先頭ポインタ \n
 * @param int  *stkp \n
 *         I/O: マクロ情報スタックの現在処理位置 \n
 * @param PMACRO_PARAM pParam \n
 *         I: マクロパラメータ構造体のポインタ \n
 *			（部品ハンドル,マクロデータ,イベント処理番号, 入力情報
 *
 * @return 0:正常終了／-1:ｴﾗｰ発生(各関数でｴﾗｰ発生した場合）\n
 *
 * @see ExecMain()
 *
 */
int ExecFCompare(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK stk_f1={0}, stk_f2={0} , left={0}, right={0}, result={0};
	/// 強制的にセットし2ﾜｰﾄﾞﾃﾞｰﾀを取得する
	memmove(&stk_f1,&stk[--(*stkp)],sizeof(MACRO_STACK));
	memmove(&stk_f2,&stk[--(*stkp)],sizeof(MACRO_STACK));
	if (CloneMacroObj(&stk_f1) != -1 && CloneMacroObj(&stk_f2) != -1) {
		if( stk_f1.nFlag == WORD_F ) {		// 第1ﾊﾟﾗﾒｰﾀがPTﾒﾓﾘ指定か？
			stk_f1.nFlag = FLOAT_F;
			if( stk_f1.pObj ) {stk_f1.pObj->nFlag=FLOAT_F;}
		} else {							// 第1ﾊﾟﾗﾒｰﾀが直接指定
			stk_f1.nFlag = FLOAT_F;
			if( stk_f1.pObj ) {stk_f1.pObj->nFlag=CONSTD_F;}
		}
		if( stk_f2.nFlag == WORD_F ) {		// 第2ﾊﾟﾗﾒｰﾀがPTﾒﾓﾘ指定か？
			stk_f2.nFlag = FLOAT_F;
			if( stk_f2.pObj ) {stk_f2.pObj->nFlag=FLOAT_F;}
		} else {							// 第2ﾊﾟﾗﾒｰﾀが直接指定
			stk_f2.nFlag = FLOAT_F;
			if( stk_f2.pObj ) {stk_f2.pObj->nFlag=CONSTD_F;}
		}
		if (get_stkval(&stk_f1,&right,pParam->pHandle) < 0
					|| get_stkval(&stk_f2,&left,pParam->pHandle) < 0){
			FreeMacroObj(&stk_f1);
			FreeMacroObj(&stk_f2);
			return -1;
		}
	}

	if (left.data.dv < right.data.dv) { /* left < right */
		result.data.lv = -1;
	}
	else if (left.data.dv > right.data.dv) { /* left > right */
		result.data.lv = 1;
	}
	else {	/* left == right */
		result.data.lv = 0;
	}
	result.nFlag = ANS_INT_F;
	memmove(&stk[(*stkp)++],&result,sizeof(MACRO_STACK));

	FreeMacroObj(&stk_f1);
	FreeMacroObj(&stk_f2);

	return 0;
}

///////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Float演算用マクロ実行処理関数です \n
 * F3=FDIV(F1,F2) ：スタックに詰まれたF1からF2を除算した結果を返す。
 * 
 * @param int  nCode \n
 *         I: マクロ命令コード（0x1C3）\n
 * @param PMACRO_STACK stk \n
 *         I/O: マクロ情報スタックの先頭ポインタ \n
 * @param int  *stkp \n
 *         I/O: マクロ情報スタックの現在処理位置 \n
 * @param PMACRO_PARAM pParam \n
 *         I: マクロパラメータ構造体のポインタ \n
 *			（部品ハンドル,マクロデータ,イベント処理番号, 入力情報
 *
 * @return 0:正常終了／-1:ｴﾗｰ発生(各関数でｴﾗｰ発生した場合）/:-2エラー発生（0割りエラー発生した場合）\n
 *
 * @see ExecMain()
 *
 */
int ExecFDiv(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK stk_f1={0}, stk_f2={0} , left={0}, right={0}, result={0};
	/// 強制的にセットし2ﾜｰﾄﾞﾃﾞｰﾀを取得する
	memmove(&stk_f1,&stk[--(*stkp)],sizeof(MACRO_STACK));
	memmove(&stk_f2,&stk[--(*stkp)],sizeof(MACRO_STACK));
	if (CloneMacroObj(&stk_f1) != -1 && CloneMacroObj(&stk_f2) != -1) {
		if( stk_f1.nFlag == WORD_F ) {		// 第1ﾊﾟﾗﾒｰﾀがPTﾒﾓﾘ指定か？
			stk_f1.nFlag = FLOAT_F;
			if( stk_f1.pObj ) {stk_f1.pObj->nFlag=FLOAT_F;}
		} else {							// 第1ﾊﾟﾗﾒｰﾀが直接指定
			stk_f1.nFlag = FLOAT_F;
			if( stk_f1.pObj ) {stk_f1.pObj->nFlag=CONSTD_F;}
		}
		if( stk_f2.nFlag == WORD_F ) {		// 第2ﾊﾟﾗﾒｰﾀがPTﾒﾓﾘ指定か？
			stk_f2.nFlag = FLOAT_F;
			if( stk_f2.pObj ) {stk_f2.pObj->nFlag=FLOAT_F;}
		} else {							// 第2ﾊﾟﾗﾒｰﾀが直接指定
			stk_f2.nFlag = FLOAT_F;
			if( stk_f2.pObj ) {stk_f2.pObj->nFlag=CONSTD_F;}
		}
		if (get_stkval(&stk_f2,&left,pParam->pHandle) < 0
					|| get_stkval(&stk_f1,&right,pParam->pHandle) < 0){
			FreeMacroObj(&stk_f1);
			FreeMacroObj(&stk_f2);
			return -1;
		}
	}
	//2010.07.14 値0.0チェックを追加
	if(right.data.dv == 0.0){
		//2010.07.14 0割エラー処理
		IPSSMacroError(pParam->pHandle,MACRO_RUN_ERR_ZERODIV,pParam->nEventNo);
		return -2;
	}
	result.nFlag = ANS_DOUBLE_F;
	result.data.dv = left.data.dv / right.data.dv;
	memmove(&stk[(*stkp)++],&result,sizeof(MACRO_STACK));

	FreeMacroObj(&stk_f1);
	FreeMacroObj(&stk_f2);

	return 0;
}

///////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Float演算用マクロ実行処理関数です \n
 * F3=FMUL(F1,F2) ：スタックに詰まれたF1とF2を乗算した結果を返す。
 * 
 * @param int  nCode \n
 *         I: マクロ命令コード（0x1C2）\n
 * @param PMACRO_STACK stk \n
 *         I/O: マクロ情報スタックの先頭ポインタ \n
 * @param int  *stkp \n
 *         I/O: マクロ情報スタックの現在処理位置 \n
 * @param PMACRO_PARAM pParam \n
 *         I: マクロパラメータ構造体のポインタ \n
 *			（部品ハンドル,マクロデータ,イベント処理番号, 入力情報
 *
 * @return 0:正常終了／-1:ｴﾗｰ発生(各関数でｴﾗｰ発生した場合）\n
 *
 * @see ExecMain()
 *
 */
int ExecFMul(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK stk_f1={0}, stk_f2={0} , left={0}, right={0}, result={0};
	/// 強制的にセットし2ﾜｰﾄﾞﾃﾞｰﾀを取得する
	memmove(&stk_f1,&stk[--(*stkp)],sizeof(MACRO_STACK));
	memmove(&stk_f2,&stk[--(*stkp)],sizeof(MACRO_STACK));
	if (CloneMacroObj(&stk_f1) != -1 && CloneMacroObj(&stk_f2) != -1) {
		if( stk_f1.nFlag == WORD_F ) {		// 第1ﾊﾟﾗﾒｰﾀがPTﾒﾓﾘ指定か？
			stk_f1.nFlag = FLOAT_F;
			if( stk_f1.pObj ) {stk_f1.pObj->nFlag=FLOAT_F;}
		} else {							// 第1ﾊﾟﾗﾒｰﾀが直接指定
			stk_f1.nFlag = FLOAT_F;
			if( stk_f1.pObj ) {stk_f1.pObj->nFlag=CONSTD_F;}
		}
		if( stk_f2.nFlag == WORD_F ) {		// 第2ﾊﾟﾗﾒｰﾀがPTﾒﾓﾘ指定か？
			stk_f2.nFlag = FLOAT_F;
			if( stk_f2.pObj ) {stk_f2.pObj->nFlag=FLOAT_F;}
		} else {							// 第2ﾊﾟﾗﾒｰﾀが直接指定
			stk_f2.nFlag = FLOAT_F;
			if( stk_f2.pObj ) {stk_f2.pObj->nFlag=CONSTD_F;}
		}
		if (get_stkval(&stk_f2,&left,pParam->pHandle) < 0
					|| get_stkval(&stk_f1,&right,pParam->pHandle) < 0){
			FreeMacroObj(&stk_f1);
			FreeMacroObj(&stk_f2);
			return -1;
		}
	}
	result.nFlag = ANS_DOUBLE_F;
	result.data.dv = left.data.dv * right.data.dv;
	memmove(&stk[(*stkp)++],&result,sizeof(MACRO_STACK));

	FreeMacroObj(&stk_f1);
	FreeMacroObj(&stk_f2);
	
	return 0;
}

///////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Float演算用マクロ実行処理関数です \n
 * F3=FSUB(F1,F2) ：スタックに詰まれたF1からF2を減算した結果を返す。
 * 
 * @param int  nCode \n
 *         I: マクロ命令コード（0x1C1）\n
 * @param PMACRO_STACK stk \n
 *         I: マクロ情報スタックの先頭ポインタ \n
 * @param int  *stkp \n
 *         I: マクロ情報スタックの現在処理位置 \n
 * @param PMACRO_PARAM pParam \n
 *         I: マクロパラメータ構造体のポインタ \n
 *			（部品ハンドル,マクロデータ,イベント処理番号, 入力情報
 *
 * @return 0:正常終了／-1:ｴﾗｰ発生(各関数でｴﾗｰ発生した場合）\n
 *
 * @see ExecMain()
 *
 */
int ExecFSubst(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK stk_f1={0}, stk_f2={0} , left={0}, right={0}, result={0};
	/// 強制的にセットし2ﾜｰﾄﾞﾃﾞｰﾀを取得する
	memmove(&stk_f1,&stk[--(*stkp)],sizeof(MACRO_STACK));
	memmove(&stk_f2,&stk[--(*stkp)],sizeof(MACRO_STACK));
	if (CloneMacroObj(&stk_f1) != -1 && CloneMacroObj(&stk_f2) != -1) {
		if( stk_f1.nFlag == WORD_F ) {		// 第1ﾊﾟﾗﾒｰﾀがPTﾒﾓﾘ指定か？
			stk_f1.nFlag = FLOAT_F;
			if( stk_f1.pObj ) {stk_f1.pObj->nFlag=FLOAT_F;}
		} else {							// 第1ﾊﾟﾗﾒｰﾀが直接指定
			stk_f1.nFlag = FLOAT_F;
			if( stk_f1.pObj ) {stk_f1.pObj->nFlag=CONSTD_F;}
		}
		if( stk_f2.nFlag == WORD_F ) {		// 第2ﾊﾟﾗﾒｰﾀがPTﾒﾓﾘ指定か？
			stk_f2.nFlag = FLOAT_F;
			if( stk_f2.pObj ) {stk_f2.pObj->nFlag=FLOAT_F;}
		} else {							// 第2ﾊﾟﾗﾒｰﾀが直接指定
			stk_f2.nFlag = FLOAT_F;
			if( stk_f2.pObj ) {stk_f2.pObj->nFlag=CONSTD_F;}
		}
		if (get_stkval(&stk_f2,&left,pParam->pHandle) < 0
					|| get_stkval(&stk_f1,&right,pParam->pHandle) < 0){
			FreeMacroObj(&stk_f1);
			FreeMacroObj(&stk_f2);
			return -1;
		}
	}
	result.nFlag = ANS_DOUBLE_F;
	result.data.dv = left.data.dv - right.data.dv;
	memmove(&stk[(*stkp)++],&result,sizeof(MACRO_STACK));

	FreeMacroObj(&stk_f1);
	FreeMacroObj(&stk_f2);

	return 0;
}

///////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Float演算用マクロ実行処理関数です \n
 * F3=FSET(F1) ：スタックに詰まれたF1を返す。
 * 
 * @param int  nCode \n
 *         I: マクロ命令コード（0x1C5）\n
 * @param PMACRO_STACK stk \n
 *         I/O: マクロ情報スタックの先頭ポインタ\n
 * @param int  *stkp \n
 *         I/O: マクロ情報スタックの現在処理位置 \n
 * @param PMACRO_PARAM pParam \n
 *         I: マクロパラメータ構造体のポインタ \n
 *			（部品ハンドル,マクロデータ,イベント処理番号, 入力情報
 *
 * @return 0:正常終了／-1:ｴﾗｰ発生(各関数でｴﾗｰ発生した場合）\n
 *
 * @see ExecMain()
 *
 */
int ExecFSet(int nCode,PMACRO_STACK stk,int *stkp,PMACRO_PARAM pParam)
{
	MACRO_STACK stk_f1={0}, sv={0}, dv={0};
	/// 強制的にセットし2ﾜｰﾄﾞﾃﾞｰﾀを取得する
	memmove(&stk_f1,&stk[--(*stkp)],sizeof(MACRO_STACK));
	if (CloneMacroObj(&stk_f1) != -1) {
		if( stk_f1.nFlag == WORD_F ) {		// 第1ﾊﾟﾗﾒｰﾀがPTﾒﾓﾘ指定か？
			stk_f1.nFlag = FLOAT_F;
			if(stk_f1.pObj) {stk_f1.pObj->nFlag=FLOAT_F;}
		} else {							// 第1ﾊﾟﾗﾒｰﾀが直接指定
			stk_f1.nFlag = FLOAT_F;
			if(stk_f1.pObj) {stk_f1.pObj->nFlag=CONSTD_F;}
		}
		if (get_stkval(&stk_f1,&sv,pParam->pHandle) < 0){
			FreeMacroObj(&stk_f1);
			return -1;
		}
	}
	dv.nFlag = ANS_DOUBLE_F;
	dv.data.dv = sv.data.dv;
    memmove(&stk[(*stkp)++],&dv,sizeof(MACRO_STACK));
	FreeMacroObj(&stk_f1);

	return 0;
}
