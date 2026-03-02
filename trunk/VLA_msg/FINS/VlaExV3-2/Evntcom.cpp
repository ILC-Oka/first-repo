// ============================================================================
// @(h) Evntcom.cpp		   ver 1.10 ( '01.05.15 S.Nakata )
// @(h) Evntcom.cpp		   ver 1.03 ( '00.11.25 S.Nakata )
// @(h) Evntcom.cpp		   ver 1.02 ( '00.10.10 S.Nakata )
// @(h) Evntcom.cpp		   ver 1.01 ( '00.09.10 S.Nakata )
// @(h) Evntcom.cpp

//	
//	イベントメモリーアクセス関数
//	
// 修正履歴: 00/09/10 $SB/$SW再設計し修正
// 修正履歴: 00/10/10 $SB/$SW仕様変更対応および、＄SB/$SW書き込み処理整理
// 修正履歴: 00/11/25 要素数が0のときｴﾗｰとする
// 修正履歴: 01/05/15 SB/SWマップ登録１本化
// Date: 2018-08-22 ver 2.01 [NSV3 Porting]: Agiliad

/****************************************************************************/
/* 	FinsGatewayインクルード													*/
/****************************************************************************/

/****************************************************************************/
/* 	MAUI関連インクルード													*/
/****************************************************************************/


/****************************************************************************/
/* 	RUN及び通信専用インクルード												*/
/****************************************************************************/
#include "VlaCommonInclude.h"
#include <Fgw/EvtMem.h>
#include "VLC_WIN.h"
#include "VLCM.h"
#include "Omron_OEM.h"
#include "ComuConf.h"

#define	nPC				0

#include "SbSwExclusion.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//====================================================
// [NSV3 Porting] <swap required for reset utility>
//====================================================
#ifdef _LINUX
#define SWAPWORD(a)		((a>>8)&0xff)|((a<<8)&0xff00)
#endif/*_LINUX*/

/****************************************************************************/
/*	外部参照定義変数														*/
/****************************************************************************/
void unexpected( char *str, long l );
extern int	 GetIniData(INI_INF	IniInf,char	*pData);
short GetSerialA(char *pBuff);
short GetSerialB(char *pBuff);

extern PPANEL_RUN_GLOBAL pprgGlobalData;		//	アプリケーション共通外部変数
extern COMMON_DATA 		*wincmn;			// OS-9専用共通データモジュール
extern CM_GLOBALS 		*pcmg;

#include "host.h"
#include "C200com.h"
extern C200HCM_GLOBALS 	*pC200Hg;	/* C200H用ｸﾞﾛｰﾊﾞﾙ構造体定義				*/

bool GetPageUpdateFlg()
{
	SwUpFlgExclusion  sema;
	POEM_SYSMEM pOmronSysMem = (POEM_SYSMEM)&pcmg->SysMemArr;
	return pOmronSysMem->SWUpBit[0] ? true : false;

}
void SetPageUpdateFlg( bool val )
{
	SwUpFlgExclusion  sema;
	POEM_SYSMEM pOmronSysMem = (POEM_SYSMEM)&pcmg->SysMemArr;
	pOmronSysMem->SWUpBit[0] = val;

}
/****************************************************************************/
/*	ローカル変数定義														*/
/****************************************************************************/
typedef struct _MEMORYNAME{
	HANDLE		hMem;
	CHAR		szMemName[4];
	BOOL		fok;
}MEMORYNAME;

static MEMORYNAME MemName[MAX_PTMEM_NUM] = {
	{ NULL,"$B" ,FALSE }, /* 0 */
	{ NULL,"$W" ,FALSE }, /* 1 */
	{ NULL,"$SB",FALSE }, /* 2 */
	{ NULL,"$SW",FALSE }, /* 3 */
	{ NULL,"$L" ,FALSE }, /* 4 */
	{ NULL,"$TR",FALSE }, /* 5 */
	{ NULL,"$HB",FALSE }, /* 6 */		// NSV6:$HB追加
	{ NULL,"$HW",FALSE }, /* 7 */		// NSV6:$HW追加
	{ NULL,"$GB",FALSE }, /* 8 */		// NSV627:$GB追加
	{ NULL,"$GW",FALSE }, /* 9 */		// NSV627:$GW追加
};

/********************************************************************************/
/*  本体内部とイベントメモリーの関係（ＯＭＲＯＮ版）							*/
/*                                                                              */
/*        $SB  本体内部　　　　　　　ｲﾍﾞﾝﾄﾒﾓﾘｰ                                  */
/*      0   生存信号            |   0                                           */
/*      ... ...                 |   ...											*/
/*      5   仮想ｷｰ表示状態      |   11                                          */
/*      ... ...                 |   ...											*/
/*      18  ﾀｯﾁ操作無し検知     |   5                                           */
/*      ... ...                 |   ...											*/
/*                                                                              */
/********************************************************************************/
/*  $SB対応表 */
/*  配列番号の中身が99のところは、なし												*/
/*	本来からOMRON版         */
int SB_arrayToOM[32] = {
 	  /*  0     1     2     3     4     5     6     7     8    9  */
		 0,   99,   99,   99,   99,   18,   99,   99,   99,  99,	/* 0 */
		99,    5,   34,   99,   99,   99,   19,   99,   39,  40,	/* 10 */
		41,   21,   22,   23,   33,   36,   38,   43,   99,  44,	/* 20 */
		45,   46, 											    	/* 30 */
		};
/*  配列番号の中身が99のところは、なし												*/
/*	OMRON版から本来       */
int SB_arrayFromOM[MAX_SB_OM_NUM] = {
 	  /*  0     1     2     3     4     5     6     7     8    9  */
		  0,   99,   99,   99,   99,   11,   99,   99,   99,  99,	/* 0 */
 		 99,   99,   99,   99,   99,   99,   99,   99,   5,   16,	/* 10 */
		 99,   21,   22,   23,   99,   99,   99,   99,   99,  99,	/* 20 */
		 99,   99,   99,   24,   12,   99,   25,   99,   26,  18,	/* 30 */
		 19,   20,   99,   27,   29,   30,   31,   99,   99,  99,	/* 40 */
		 99,   99,   99,   99,   99,   99,   99,   99,   99,  99,	/* 50 */ 
		 99,   99,   99,   99,   									/* 60 */
		};
/********************************************************************************/
/*  本体内部とイベントメモリーの関係（ＯＭＲＯＮ版）							*/
/*                                                                              */
/*        $SW  本体内部　　　　　　　ｲﾍﾞﾝﾄﾒﾓﾘｰ                                  */
/*      0   生存信号検知間隔    |   11                                          */
/*      1   -                   |   -                                           */
/*      2   画面ﾍﾟｰｼﾞ           |   0                                           */
/*      3   -                   |   -                                           */
/*      ... ...                 |   ...											*/
/*      31  ﾏｸﾛｴﾗｰ番号          |   23                                          */
/*      34  ｳｨﾝﾄﾞｳ1X座標        |   2(OMRON専用部分は+32してある)               */
/*      ... ...                 |   ...											*/
/*      68  ｱﾄﾞﾚｽｲﾝﾃﾞｯｸｽ（I9)   |   36                                          */
/*                                                                              */
/********************************************************************************/
/*  $SW対応表 */
/*  配列番号の中身が99のところは、なし												*/
/*	本来からOMRON版  */
int SW_arrayToOM[32]=   {
	 /*  0     1     2     3     4     5     6     7     8    9  */
		11,   99,   0,    10,   99,   12,   99,   18,   99,  99,	/* 0 */
		99,   99,   99,   99,   99,   99,   13,   99,    1,   4,	/* 10 */
		 7,   22,   19,   20,   21,   99,   99,   99,   24,  25,	/* 20 */
		26,   23,    												/* 30 */
		 };
/*  配列番号の中身が99のところは、なし								*/
/*	OMRON版から本来 */
int SW_arrayFromOM[MAX_SW_OM_NUM]= {  
	 /*  0    1     2     3     4     5     6     7     8    9  */
		 2,  18,    99,   99,   19,   99,   99,   20,   99,  99,	/* 0 */
		 3,   0,    5,    16,   99,   99,   99,   99,    7,  22,	/* 10 */
		23,  24,    21,   31,   28,   29,   30,   99,   99,  99,	/* 20 */
		99,  99,    99,   99,   99,   99,   99,   99,   99,	 99,	/* 30 */
		99,		        };
long GetSystemInitValue( int nkey );

#ifdef _DBGDMPSB
/* XXX */
void SBDMP(short type) {
	{
		SbExclusion sema;  ///SB/SW領域排他制御(SB)
		WORD *ww=pprgGlobalData->getsbswcb(0);
		POEM_SYSMEM pOmronSysMem;
		if(ww==NULL) return;
		if(type==0){
			printf("\n$SB Value:0x%04X,0x%04X,0x%04X\n   0123456789ABCDEF\n",ww[0],ww[1],ww[2]);
			for(int i=0;i<4;i++) {
				printf("[%d]",i);
				for(int j=0;j<16;j++) {
					if( ww[i]&(0x01<<j) ) printf("1");
					else                  printf("0");
				}
				printf("\n");
			}
		}
	}
	{
		SbUpFlgExclusion upsema;
		pOmronSysMem = (POEM_SYSMEM)&pcmg->SysMemArr;
		ww = (WORD *)pOmronSysMem->SBUpBit;
    	if(ww==NULL) {
			printf("POEM_SYSMEM がまだ存在しない！！\n");
    		return;
    	}
		printf("$SB Upbit:0x%04X,0x%04X,0x%04X\n   0123456789ABCDEF\n",ww[0],ww[1],ww[2]);
		for(int i=0;i<4;i++) {
			printf("[%d]",i);
			for(int j=0;j<16;j++) {
				if( ww[i]&(0x01<<j) ) printf("1");
				else                  printf("0");
			}
			printf("\n");
		}
	}
}
#endif /* _DBGDMPSB */
#ifdef _DBGDMPSW
void SWDMP(short type) {
	{
		SwExclusion sema;  ///SB/SW領域排他制御(SW)
		WORD *ww=pprgGlobalData->getcw(0);
		POEM_SYSMEM pOmronSysMem;
		if(ww==NULL) return;
		if(type==0) {
			for(int i=0;i<16;i++) {
				if(i==0||i==10||i==14) {
					printf("\n$SW Value: [%d]",i);
					printf("%04X ",ww[i]);
				}
			}
			printf("\n");
		} else {
			ww = (WORD *)pcmg->wSWTemp;
			for(int i=0;i<16;i++) {
				if(i==0||i==10||i==14) {
					printf("\n$SW Temp Value: [%d]",i);
					printf("%04X ",ww[i]);
				}
			}
		}
	}
	pOmronSysMem = (POEM_SYSMEM)&pcmg->SysMemArr;
	SwUpFlgExclusion upsema;
	ww = (WORD *)pOmronSysMem->SWUpBit;
	if(ww==NULL) {
		printf("POEM_SYSMEM がまだ存在しない！！\n");
		return;
	}
	printf("$SW Upbit\n0123456789ABCDEF\n");
	for(int i=0;i<16;i++) {
		printf("%01d",ww[i]);
	}
	printf("\n");
}
#endif /* _DBGDMPSW */

//-------------------------------------------------------------------
// PURPOSE  : イベントメモリーとの接続
// RETURN   : NO_ERROR : OK 	SMEM_ERR_HANDLE(-1) : NG
// ARGUMENT : u	: open parameter
//
//-- DESCRIPTION ----------------------------------------------------
//-------------------------------------------------------------------
SHORT WINAPI VLA_EvntOpen(SHORT no)
{
int					i;

	/* $SB/$SWは、別プロセスで処理する */
	if( no==2 || no==3) {
	 	MemName[no].fok = TRUE;
		if(no==2) {
			wincmn->setpSBSW(NULL);
		}
		return(1);
	}
	
	/*****	EventMemoryのバージョンを指定する	*****/
	Em_requestVersion( EM_CURRENT_MAJOR_VERSION, EM_CURRENT_MINOR_VERSION );

	/*****	EventMemoryをオープンする	*****/
	if( MemName[no].fok ) return(0);
	MemName[no].hMem = Em_openMemory( MemName[no].szMemName, NULL );
	if ( MemName[no].hMem == NULL ) {
		wincmn->setnNowError1(EM_MEM_ERROR);
		wincmn->setnNowError2( (FgwError_getLastError()&0xFFFF) );
		TRACE0(("VLA_EvntOpen NG(%s)\n", MemName[no].szMemName));	
		MemName[no].fok = FALSE;
		return( 0 );
	}
	MemName[no].fok = TRUE;

    return(1);
}
//-------------------------------------------------------------------
// PURPOSE  : SMEM との接続解除
// RETURN   : なし
// ARGUMENT : なし
//
//-- DESCRIPTION ----------------------------------------------------
//-------------------------------------------------------------------
/**
 * 共有メモリとの接続解除を行う関数です。\n
 * PTメモリ($B/$W/$L/$TR)のクローズを行う。($SB/$SWに関しては、使用ﾌﾗｸﾞをOFFするのみ)
 * @param short  no \n
 *         I: PTﾒﾓﾘ番号($B=0/$W=1/$SB=2/$SW=3/$L=4/$TR=5)
 * @return none
 * @see TermCom()
 * @note 2003.10.23 NSV6:ラン終了処理対応により、再デバッグ実施
*/
VOID WINAPI VLA_EvntClose( SHORT no )
{
	/* $SB/$SWは、別プロセスで処理する */
	if( no==2 || no==3 ) {
		MemName[no].fok=FALSE;
		return;
	}

	/* EventMemoryクローズ */
	if(MemName[no].fok){
		Em_closeMemory( MemName[no].hMem );
		MemName[no].fok=FALSE;
	}
}

/////////////////////////////////////////////////////////////////////////////
/**
* VLA_EvntReadの説明\n
* イベントメモに設定されている値を指定されたアドレスから読み出す処理\n
* $B/$Wの32768～65535をシステム専用領域としているため範囲チェックを追加\n
* 先頭アドレスが32767以下の場合で読み出す最終アドレスが32768以上になる場合は\n
* 読み出し範囲異常とする
*
* @param	ULONG	ulMtype		I:イベントメモリ種別（$B=0,$W=1,$SB=2,$SW=3,$L=4,$TR=5,MON_$B=6,MON_$W=7）
* @param	ULONG	ulTop		I:先頭アドレス位置
* @param	ULONG	ulNum		I:読み出しＣＨ数
* @param	PSHORT	psValue		O:読み出し結果を保存する領域のポインタ
*
* @return	SHORT	-1 : 読出し異常（エラーメッセージ表示有り）\n
* @return			 0 : 読出し異常（エラーメッセージ表示無し）\n
* @return			他 : 正常終了（読出しバイト数）\n
* @todo 1. 2004.03.23 NSV6:HB/HW追加
* @todo 2. 2005.10.07 NSV627:GB/GW追加
*
*/

extern int sbswlocknum = 0;

SHORT WINAPI VLA_EvntRead(ULONG ulMtype,ULONG ulTop, ULONG ulNum,PSHORT psValue)
{
	BOOL		bret = 0;
	HANDLE		hMem;
	EM_ADDRESS	addr;
	int			i;
	DWORD 		byteSize;
	ULONG 		ulOff,ulOffe;
	PWORD 		pwSBMem;
	PWORD 		pwSWMem;

	/* 00/11/25 要素数＝０のときFGWの関数でｴﾗｰとならないのでここでｴﾗｰにする */
	if(ulNum==0L) {
		wincmn->setnNowError1(EM_MEM_ERROR);
		wincmn->setnNowError2(IDS_NotOneNumberOfFactor);
		return(-1);
	}

	/*
	/// イベントメモリーの種別を判断し、それぞれ処理する
	*/
	switch(ulMtype){
	/// 2003.02.20 APT40P-040 不具合対応
	/// モニタ時、32768またぎチェックを行わう必要がないためモニタ用種別追加
	case SMEM_OM_MON_B	:	/* モニタ用$B読出し要求 */
	case SMEM_OM_B	:		/* $B */
		if( !MemName[SMEM_OM_B].fok ) return(0);
		hMem = MemName[SMEM_OM_B].hMem;
		break;
	case SMEM_OM_HB	:		/* todo 1. NSV6:$HB追加 */
	case SMEM_OM_GB	:		/* todo 2. NSV627:$GB追加 */
		if( !MemName[ulMtype].fok ) return(0);
		hMem = MemName[ulMtype].hMem;
		break;
	case SMEM_OM_SB	:		/* $SB */
		/*
		/// ＄ＳＢの場合、共有メモリーの内容を返す
		*/
		if ( ulTop > 128 ) {
			return( (short)ulNum );	//[NSV3 Porting]
		}

		/* メモリーをそのままコピーして返す（データ更新は、マップサイクル毎に更新される） */

		{
			SbExclusion sema;  ///SB/SW領域排他制御(SB)
			pwSBMem = (PWORD)pprgGlobalData->getsbswcb(nPC);
			if(pwSBMem){
				memcpy( psValue , &pwSBMem[ulTop], ulNum*2 );
			} else {
				return((SHORT)(ulNum*sizeof(WORD)));	//[NSV3 Porting]
			}
		}
		return((SHORT)(ulNum*sizeof(WORD)));	//[NSV3 Porting]
		break;
	/// 2003.02.20 APT40P-040 不具合対応
	/// モニタ時、32768またぎチェックを行わう必要がないためモニタ用種別追加
	case SMEM_OM_MON_W	:	/* モニタ用$W読出し要求 */
	case SMEM_OM_W	:		/* 直接$W読出し要求（マクロ） */
			if(!MemName[SMEM_OM_W].fok) return(0);
			hMem = MemName[SMEM_OM_W].hMem;
			break;
	case SMEM_OM_HW	:		/* todo 1. NSV6:$HW追加 */
	case SMEM_OM_GW	:		/* todo 2. NSV627:$GW追加 */
			if(!MemName[ulMtype].fok) return(0);
			hMem = MemName[ulMtype].hMem;
			break;
	case SMEM_OM_SW	:		/* 直接$SW読出し要求 */
		/*
		/// ＄ＳＷの場合、共有メモリーの内容を返す
		*/
		if ( ulTop > 128 ) {
			return( (SHORT)ulNum );	//[NSV3 Porting]
		}
		/* メモリーをそのままコピーして返す（データ更新は、マップサイクル毎に更新される） */
		if( pprgGlobalData->getcw(nPC) ) {
			pprgGlobalData->movefromcw(psValue, nPC, ulTop, sizeof(WORD)*ulNum);
		}
		else {
			return((SHORT)(ulNum*sizeof(WORD)));	//[NSV3 Porting]
		}
		return((SHORT)(ulNum*sizeof(WORD)));	//[NSV3 Porting]
	case SMEM_OM_L	:		/* $L */
		if(!MemName[4].fok) return(0);
		hMem = MemName[4].hMem;
		break;
	case SMEM_OM_TR	:		/* $TR */
		if(!MemName[5].fok) return(0);
		hMem = MemName[5].hMem;
		break;
	default	:		/* 無効 */
		/* システム異常*/
		unexpected("VLA_EvntRead Type 指定異常",ulMtype);
		return(-1);
	}

	/* アクセスデータのバイト数を求める */
	addr.byTypeOfFactor 	= EM_WORD_TYPE;
	addr.byLocateOnWord 	= 0;
	addr.dwNumberOfFactors 	= ulNum;			/* 既に÷２(sizeof(WORD)分)されている */;
	addr.dwWordOffset		= ulTop;

	/* V30 $B/$W読出し範囲チェック 2002.12.05                                   */
	/* $Bの場合は先頭ｱﾄﾞﾚｽが2047 以下で最終ｱﾄﾞﾚｽが2048 以上の場合はエラーとする */
	/* $Wの場合は先頭ｱﾄﾞﾚｽが32767以下で最終ｱﾄﾞﾚｽが32768以上の場合はエラーとする */
	if( (ulMtype==SMEM_OM_B) && (ulTop<=EM_USERMAX_ADDR_B) && ((ulTop+ulNum-1)>EM_USERMAX_ADDR_B) ||
		(ulMtype==SMEM_OM_W) && (ulTop<=EM_USERMAX_ADDR)   && ((ulTop+ulNum-1)>EM_USERMAX_ADDR)   ){
		wincmn->setnNowError1(EM_MEM_ERROR);
		wincmn->setnNowError2(EM_MEM_OVER);
		return(-1);							// Readの時はエラーメッセージ表示する
	}

	/* todo 1. NSV6 */
	/* $HBの場合は先頭ｱﾄﾞﾚｽが511 以下で最終ｱﾄﾞﾚｽが511 以上の場合はエラーとする */
	/* $HWの場合は先頭ｱﾄﾞﾚｽが8191以下で最終ｱﾄﾞﾚｽが8191以上の場合はエラーとする */
	if( (ulMtype==SMEM_OM_HB) && (ulTop<=EM_USERMAX_ADDR_HB) && ((ulTop+ulNum-1)>EM_USERMAX_ADDR_HB) ||
		(ulMtype==SMEM_OM_HW) && (ulTop<=EM_USERMAX_ADDR_HW) && ((ulTop+ulNum-1)>EM_USERMAX_ADDR_HW)   ){
		wincmn->setnNowError1(EM_MEM_ERROR);
		wincmn->setnNowError2(EM_MEM_OVER);
		return(-1);							// Readの時はエラーメッセージ表示する
	}

	bret = Em_getBytesBuffer(&addr, &byteSize);
	if ( !bret ) {
		wincmn->setnNowError1(EM_MEM_ERROR);
		wincmn->setnNowError2( (SHORT)(FgwError_getLastError()&0xFFFF) );	//[NSV3 Porting]
		return(-1);
	}

	if (1 == sbswlocknum){
		SbExclusion sema;  ///SB/SW領域排他制御(SB)
		bret = Em_readMemory( hMem, &addr, psValue, byteSize );
	} else if (2 == sbswlocknum){
		SwExclusion sema;  ///SB/SW領域排他制御(SW)
		bret = Em_readMemory( hMem, &addr, psValue, byteSize );
	} else {
		bret = Em_readMemory( hMem, &addr, psValue, byteSize );
	}
	if(!bret){
		wincmn->setnNowError1(EM_MEM_ERROR);
		wincmn->setnNowError2( (SHORT)(FgwError_getLastError()&0xFFFF) );	//[NSV3 Porting]
		return(-1);
	}
    return((SHORT)byteSize);	//[NSV3 Porting]
}

/////////////////////////////////////////////////////////////////////////////
/**
* VLA_EvntReadBitの説明\n
* イベントメモに設定されている値を指定されたアドレスから読み出す処理\n
* （先頭アドレスがビット単位版）\n
* <<未使用関数>>
*
* @param	ULONG	ulMtype		I:イベントメモリ種別（$B=0,$W=1,$SB=2,$SW=3,$L=4,$TR=5）
* @param	ULONG	ulTop		I:先頭アドレス位置
* @param	ULONG	ulNum		I:読み出しＣＨ数
* @param	PSHORT	psValue		O:読み出し結果を保存する領域のポインタ
*
* @return	SHORT	-1 : 読出し異常（エラーメッセージ表示有り）\n
* @return			 0 : 読出し異常（エラーメッセージ表示無し）\n
* @return			他 : 正常終了（読出しバイト数）\n
* @todo 1. 2004.03.23 NSV6:HB/HW追加
* @todo 2. 2005.10.07 NSV627:GB/GW追加
*
*/
SHORT WINAPI VLA_EvntReadBit(ULONG ulMtype,ULONG ulTop, ULONG ulNum,
							  PCHAR pcValue)
{
	BOOL		bret = 0;
	HANDLE		hMem;
	EM_ADDRESS	addr;
	int			i, cnt, rest;
	DWORD 		byteSize;
	WORD		sRBuf;
	ULONG 		ulOff,ulOffe;
	PWORD 		pwSBMem;

	/* 00/11/25 要素数＝０のときFGWの関数でｴﾗｰとならないのでここでｴﾗｰにする */
	if(ulNum==0L) {
		wincmn->setnNowError1(EM_MEM_ERROR);
		wincmn->setnNowError2(IDS_NotOneNumberOfFactor);
		return(-1);
	}
	/*
	/// イベントメモリーの種別を判断し、それぞれ処理する
	/// ＄Ｂ／＄ＳＢは、ビット指定として考慮する→$B10->ﾋﾞｯﾄ10
	*/
	switch(ulMtype){
	case SMEM_OM_B	:		/* $B */
	case SMEM_OM_SB	:		/* $SB */
	case SMEM_OM_HB	:		/* $HB todo 1. NSV6:$HB追加*/
	case SMEM_OM_GB	:		/* $GB todo 2. NSV6:$HB追加*/
		if(ulMtype!=SMEM_OM_SB) 	{
			if(!MemName[ulMtype].fok) return(0);
			hMem = MemName[ulMtype].hMem;
		} else {
			/*
			/// ＄ＳＢの場合、共有メモリーの内容を返す(要素数1個のみ)
			*/
			if(!MemName[2].fok) return(1);
			/* メモリーをそのままコピーして返す（データ更新は、別プロセス） */
			{
				SbExclusion sema;  ///SB/SW領域排他制御(SB)
				pwSBMem = (PWORD)pprgGlobalData->getsbswcb(nPC);
				if( pwSBMem ) {
					cnt = (ulTop/16);
					rest = (ulTop%16);
					if ( (pwSBMem[cnt] & (0x01 << rest)) ) {
						*pcValue = 0x01;
					} else {
						*pcValue = 0x00;
					}
				} else {
					return((SHORT)ulNum);	//[NSV3 Porting]
				}
			}
			return((SHORT)ulNum);	//[NSV3 Porting]
		}
		break;
	default :
		/* システム異常*/
		unexpected("VLA_EvntRead Type 指定異常",ulMtype);
		return(-1);
	
	}

	/* アクセスデータのバイト数を求める */
	cnt = ulTop/BIT_READ_SIZE;
	rest = ulTop%BIT_READ_SIZE;
	addr.byTypeOfFactor 	= EM_WORD_TYPE;
	addr.byLocateOnWord 	= 0;
	addr.dwNumberOfFactors 	= 1;				/* 個数 						*/
	addr.dwWordOffset		= cnt;				/* 指定アドレス（ﾋﾞｯﾄ考慮）     */

	/* V30 $B/$W読出し範囲チェック 2002.12.05                                   */
	/* $Bの場合は先頭ｱﾄﾞﾚｽが2047 以下で最終ｱﾄﾞﾚｽが2048 以上の場合はエラーとする */
	/* todo 1. NSV6 */
	/* $HBの場合は先頭ｱﾄﾞﾚｽが511 以下で最終ｱﾄﾞﾚｽが511 以上の場合はエラーとする */
	if( (ulMtype==SMEM_OM_B) && (cnt<=EM_USERMAX_ADDR_B) && ((cnt+ulNum-1)>EM_USERMAX_ADDR_B) ||
	    (ulMtype==SMEM_OM_HB) && (cnt<=EM_USERMAX_ADDR_HB) && ((cnt+ulNum-1)>EM_USERMAX_ADDR_HB) ){
		wincmn->setnNowError1(EM_MEM_ERROR);
		wincmn->setnNowError2(EM_MEM_OVER);
		return(-1);							// Readの時はエラーメッセージ表示する
	}

	bret = Em_getBytesBuffer(&addr, &byteSize);
	if ( !bret ) {
		wincmn->setnNowError1(EM_MEM_ERROR);
		wincmn->setnNowError2( (SHORT)(FgwError_getLastError()&0xFFFF) );	//[NSV3 Porting]
		return(-1);
	}

	bret = Em_readMemory( hMem, &addr, &sRBuf, byteSize );
	if(!bret){
		wincmn->setnNowError1(EM_MEM_ERROR);
		wincmn->setnNowError2( (SHORT)(FgwError_getLastError()&0xFFFF) );	//[NSV3 Porting]
		return(-1);
	}
	
	if ( (sRBuf & (0x01 << rest)) ) {
		*pcValue = 0x01;
	} else {
		*pcValue = 0x00;
	}
	
    return(1);
}
//-------------------------------------------------------------------
// PURPOSE  : ワード共有メモリを一括でリード(randam access)
// RETURN   : APIRET (OS/2 マニュアル参照)
// ARGUMENT : ulReqn=要求ブロック数
// ARGUMENT : ulMtype=memory type
// ARGUMENT : ulTop=先頭No.
// ARGUMENT : ulNum=個数
// ARGUMENT : psRet=値格納
//
//-- DESCRIPTION ----------------------------------------------------
//-------------------------------------------------------------------
SHORT WINAPI VLA_EvntReadMux(ULONG ulReqn,ULONG *ulType,ULONG *ulTop, ULONG *ulNum,
				 PSHORT psRet)
{
	SHORT rc;
	ULONG i,ulOff;

	ulOff = 0;
	rc = 0;
	for(i=0;i<ulReqn;i++){
		rc = VLA_EvntRead(ulType[i],ulTop[i],ulNum[i],&psRet[ulOff]);
		if(!rc) return(rc);
		ulOff += ulNum[i];
	}
	return(rc);
}

/////////////////////////////////////////////////////////////////////////////
/**
 * ＰＴメモリへのワード単位一括書込みを行う関数です。
 * $B/$Wの32768～65535をシステム専用領域としているため範囲チェックを追加\n
 * 先頭アドレスが32767以下の場合で書込み最終アドレスが32768以上になる場合は\n
 * 書込み範囲異常とする\n
 * 　$Wの範囲チェックは本関数内で行なう\n
 * 　$Bの範囲チェックはWriteDevice関数内で行なう\n
 *   ($Bで複数点指定されるのはWriteDevice関数経由で処理される場合のみ)\n
 *
 * @param ULONG ulType \n
 *      	I: ＰＴメモリ種別（$B=0,$W=1,$SB=2,$SW=3,$L=4,$TR=5） \n
 * @param ULONG ulTop \n
 * 			I: 先頭アドレス（０～65535） \n
 * @param ULONG ulNum \n
 * 			I: 要素数（０～65535） \n
 * @param PSHORT psSend \n
 * 			I: 書込みデータバッファのポインタ \n
 *
 * @return	SHORT	-1 : 書込み異常（エラーメッセージ表示有り）\n
 * @return			 0 : 書込み異常（エラーメッセージ表示無し）\n
 * @return			他 : 正常終了（書込みバイト数）\n
 *              
 * @see VLA_ExSendMsg()
 * @todo 1. 2004.03.23 NSV6:$HB/HW追加
 * @todo 2. 2005.10.07 NSV627:GB/GW追加
 *
 */
SHORT WINAPI VLA_EvntWrite(ULONG ulType,ULONG ulTop, ULONG ulNum,
		PSHORT psSend)
{
	ASSERT(psSend!=NULL);
	
	BOOL		bret = 0;
	HANDLE		hMem;
	EM_ADDRESS	addr;
	int			i,j;
	int			cnt,rest;
	DWORD 		size;
	PWORD 		pwSBMem;
	PWORD 		pwSWMem;
	POEM_SYSMEM pOmronSysMem;
	BOOL		bflag=TRUE;
	ULONG		ulTop_i;
	SHORT		spos;

	/*
	/// イベントメモリーの種別を判断し、それぞれ処理する
	*/
	switch(ulType){
	case SMEM_OM_B	:		/* $B */
	case SMEM_OM_HB	:		/* $HB todo 1. NSV6:$HB */
	case SMEM_OM_GB	:		/* $GB todo 2. NSV627:$GB */
		/*
		/// ＄B,HBの処理
		*/
		if(!MemName[ulType].fok) return(0);
		hMem = MemName[ulType].hMem;
		break;
	case SMEM_OM_SB	:		/* $SB */
		/*
		/// ＄ＳＢの場合、共有メモリーに書き込む（現在使用せず）
		*/
		return( VLA_EvntWriteBit(ulType,ulTop, ulNum, (PCHAR)psSend) );
	case SMEM_OM_W	:		/* $W */
	case SMEM_OM_HW	:		/* $HW todo 1. NSV6:$HW */
	case SMEM_OM_GW	:		/* $GW todo 2. NSV627:$GW */
		/*
		/// ＄W,$HWの処理
		*/
		if(!MemName[ulType].fok) return(0);
		hMem = MemName[ulType].hMem;
		break;
	case SMEM_OM_SW	:		/* $SW */
		/*
		/// ＄SWの処理
		*/
		pOmronSysMem = (POEM_SYSMEM)&pcmg->SysMemArr;
		if(!pOmronSysMem) return((SHORT)(ulNum*sizeof(WORD)));	//[NSV3 Porting]
		/*
		/// PNLSetCWWord等のIPSS関数を使用する場合は、+100されているので
		/// その分引いておく(IPSS/VLA_Writeとの区別するため)
		*/
		if(ulTop>=PANEL_SYSMEM_OM_OFFSET) {
			ulTop -= PANEL_SYSMEM_OM_OFFSET;
		}
		/*
		/// 指定アドレスの値をメモリーへセット
		*/
		if(pprgGlobalData->getcw(nPC)) {
			/*
			/// 直接アドレス指定される場合と、＋３７に直接書き込み指定される場合がある
			*/
			pprgGlobalData->movetocw(nPC, ulTop, psSend, ulNum*2);
		} else {
			return ((SHORT)(ulNum*sizeof(WORD)));	//[NSV3 Porting]
		}
		
		/*
		/// SetCWで書き込むアドレスは、INTA専用なので、OMRONで使用するところ
		/// のみを内部アドレスに書き込み、それ以外はワーク領域においておく
		/// （アドレスが37以上を指定されている）
		*/
		if (ulTop<PANEL_SYSCW_OM_AREA/*37*/) {
		
			/* アドレスが37以下の場合で、INTAで使用されているところは、	*/
			/*	37移行にもセットする 									*/
			for( i=ulTop,j=0; i<(ulTop+ulNum) ;i++,j++ ) {
				if(i>MAX_SW_OM_NUM/*37*/){
					/* 37以上は、おかしい */
					unexpected( "VLA_SBSWDataSet $SW(For OMRON) ulTop異常", i );
					return((SHORT)(ulNum*sizeof(WORD)));	//[NSV3 Porting]
				}
				spos = SW_arrayFromOM[i];
				if(spos!=99) {
					/*
					/// 従来定義のものなので＋37ﾁｬﾈﾙ移行へセットしておく
					*/
					spos+=PANEL_SYSCW_OM_AREA/*37*/;
					pprgGlobalData->movetocw(nPC, spos, &psSend[j], 2);
				}
				/*
				/// 更新した箇所に対して更新フラグをONにする
				*/
				{
					SwUpFlgExclusion  sema;
					if( !pOmronSysMem->SWUpBit[i] ) {
						pOmronSysMem->SWUpBit[i] = 1;
					}
				}
			}
		} else {
			/* アドレスが37以上の場合で、OMRONで使用されているところは、*/
			/*	37以下にもセットする 									*/
			ulTop-=PANEL_SYSCW_OM_AREA/*37*/;
			for( i=ulTop,j=0; i<(ulTop+ulNum) ;i++,j++ ) {
				if(i>PANEL_SYSCW_MACRO_ERR_NO){
					/* 31以上は、おかしい */
					unexpected( "VLA_SBSWDataSet $SW(For INTA) ulTop異常", i );
					return((SHORT)(ulNum*sizeof(WORD)));	//[NSV3 Porting]
				}
				spos = SW_arrayToOM[i];
				if(spos!=99) {
					/*
					/// OMRON定義のものなので、指定位置へセットしておく
					*/
					pprgGlobalData->movetocw(nPC, spos, &psSend[j], 2);
					/*
					/// 更新した箇所に対して更新フラグをONにする
					*/
					{
						SwUpFlgExclusion  sema;
						if( !pOmronSysMem->SWUpBit[spos] ) {
							pOmronSysMem->SWUpBit[spos] = 1;
						}
					}
				} else {
					/*
					/// OMRON版では、使用しないところ
					*/
					;
				}
			}
		}
		return((SHORT)(ulNum*sizeof(WORD)));	//[NSV3 Porting]
	case SMEM_OM_L	:		/* $L */
		if(!MemName[4].fok) return(0);
		hMem = MemName[4].hMem;
		break;
	case SMEM_OM_TR	:		/* $TR */
		if(!MemName[5].fok) return(0);
		hMem = MemName[5].hMem;
		break;
	default	:		/* 不明 */
		/* システム異常*/
		unexpected("VLA_EvntWrite Type 指定異常",ulType);
		return(-1);
	}
	
	/* アクセスデータのバイト数を求める */
	addr.byTypeOfFactor 	= EM_WORD_TYPE;
	addr.byLocateOnWord 	= 0;
	addr.dwNumberOfFactors 	= ulNum;			/* 既に÷２(sizeof(WORD)分)されている */;
	addr.dwWordOffset		= ulTop;

	/* V30 $Wの書込み範囲チェック 2002.12.05                          */
	/* 先頭ｱﾄﾞﾚｽが32767以下で最終ｱﾄﾞﾚｽが32768以上の場合はエラーとする */
	if( (ulType==SMEM_OM_W) && (ulTop<=EM_USERMAX_ADDR) && ((ulTop+ulNum-1)>EM_USERMAX_ADDR) ){
		wincmn->setnNowError1(EM_MEM_ERROR);
		wincmn->setnNowError2(EM_MEM_OVER);
		return(-1);
	}

	/* todo 1. NSV6 */
	/* $HBの場合は先頭ｱﾄﾞﾚｽが511 以下で最終ｱﾄﾞﾚｽが511 以上の場合はエラーとする */
	/* $HWの場合は先頭ｱﾄﾞﾚｽが8191以下で最終ｱﾄﾞﾚｽが8191以上の場合はエラーとする */
	if( (ulType==SMEM_OM_HB) && (ulTop<=EM_USERMAX_ADDR_HB) && ((ulTop+ulNum-1)>EM_USERMAX_ADDR_HB) ||
		(ulType==SMEM_OM_HW) && (ulTop<=EM_USERMAX_ADDR_HW) && ((ulTop+ulNum-1)>EM_USERMAX_ADDR_HW)   ){
		wincmn->setnNowError1(EM_MEM_ERROR);
		wincmn->setnNowError2(EM_MEM_OVER);
		return(-1);							// Readの時はエラーメッセージ表示する
	}

	bret = Em_getBytesBuffer(&addr, &size);
	if ( !bret ) {
		wincmn->setnNowError1(EM_MEM_ERROR);
		wincmn->setnNowError2( (SHORT)(FgwError_getLastError()&0xFFFF) );	//[NSV3 Porting]
		return(-1);
	}
	bret = Em_writeMemory( hMem, &addr, psSend, size );
	if(!bret){
		/*
		/// 下4桁を返す(20001FF5)
		*/
		wincmn->setnNowError1(EM_MEM_ERROR);
		wincmn->setnNowError2( (SHORT)(FgwError_getLastError()&0xFFFF) );	//[NSV3 Porting]
		return(-1);
	}

    return((SHORT)size);	//[NSV3 Porting]
}

/////////////////////////////////////////////////////////////////////////////
/**
* VLA_EvntWriteBitの説明\n
* イベントメモに設定されている値を指定されたアドレスから書込む処理\n
* （先頭アドレスがビット単位版）\n
* <<未使用関数>>
*
* @param	ULONG	ulMtype		I:イベントメモリ種別（$B=0,$W=1,$SB=2,$SW=3,$L=4,$TR=5）
* @param	ULONG	ulTop		I:先頭アドレス位置
* @param	ULONG	ulNum		I:読み出しＣＨ数
* @param	PSHORT	psValue		O:書込みデータ領域のポインタ
*
* @return	SHORT	-1 : 書込み異常（エラーメッセージ表示有り）\n
* @return			 0 : 書込み異常（エラーメッセージ表示無し）\n
* @return			他 : 正常終了（書込みバイト数）\n
* @todo 1.  2004.03.23 NSV6:$HB追加
* @todo 2. 2005.10.07 NSV627:GB/GW追加
*
*/
SHORT WINAPI VLA_EvntWriteBit(ULONG ulType,ULONG ulTop, ULONG ulNum,
                     PCHAR pcSend)
{
	BOOL		bret = 0;
	HANDLE		hMem;
	EM_ADDRESS	addr;
	int			i;
	int			cnt,rest,cnt_i,rest_i;
	DWORD 		size;
	WORD		sRBuf;
	WORD		sWBuf;
	PWORD 		pwSBMem;
	POEM_SYSMEM pOmronSysMem;
	BOOL		bflag=TRUE;
	SHORT		spos;

	TRACE0(("VLA_EvntWriteBit ulType=%d,ulTop=%ld,ulNum=%ld,pcSend=0x%02X \n",
			ulType, ulTop, ulNum, *pcSend));
	switch(ulType){
	case SMEM_OM_B	:		/* $B */
	case SMEM_OM_HB	:		/* todo 1. NSV6:$HB */
	case SMEM_OM_GB	:		/* todo 2. NSV627:$GB */
		/*
		/// ＄Bの処理
		*/
		if(!MemName[ulType].fok) return(0);
		hMem = MemName[ulType].hMem;
		break;
	case SMEM_OM_SB	:		/* $SB */
		/*
		/// ＄SBの処理
		*/
		if(!MemName[2].fok) {
			return(0);
		}
		
		pOmronSysMem = (POEM_SYSMEM)&pcmg->SysMemArr;
		if(!pOmronSysMem) {
			return(0);
		}
		
		/*
		/// PNLSetCWWord等のIPSS関数を使用する場合は、+100されているので
		/// その分引いておく(IPSS/VLA_Writeとの区別するため)
		*/
		if(ulTop>=PANEL_SYSMEM_OM_OFFSET) {
			ulTop -= PANEL_SYSMEM_OM_OFFSET;
		}

		cnt  = ulTop/BIT_READ_SIZE;
		rest = ulTop%BIT_READ_SIZE;

		/*
		/// 共有ﾒﾓﾘへ直接ｾｯﾄする
		*/
		{
			SbExclusion sema;  ///SB領域排他制御(SB)
			pwSBMem = (PWORD)pprgGlobalData->getsbswcb(nPC);
			if(pwSBMem){
				/*
				/// 直接アドレス指定される場合と、＋３７に直接書き込み指定される場合がある
				*/
				if ( *pcSend ) {
					if( !(pwSBMem[cnt]&(0x01<<rest)) ) {
						pwSBMem[cnt] |= 0x01<<rest;
					}
				} else {
					if(  (pwSBMem[cnt]&(0x01<<rest)) ) {
						pwSBMem[cnt] &= ~(0x01<<rest);
					}
				}
			/*
			/// ここで48以下のアドレスは、以下で更新フラグを更新する
			*/
			} else {
				return((SHORT)(ulNum*sizeof(WORD)));	//[NSV3 Porting]
			}
		}
		/*
		/// SetCBで書き込むアドレスは、INTA専用なので、OMRONで使用するところ
		/// のみを内部アドレスに書き込み、それ以外はワーク領域においておく
		/// （アドレスが４７以上を指定されている）
		*/
		if (ulTop<PANEL_SYSCB_OM_OFFSET_BIT/*48*/) {

			/* アドレスが48以下の場合で、INTAで使用されているところは、	*/
			/*	48移行にもセットする 									*/
			spos = SB_arrayFromOM[ulTop];
			if(spos!=99) {
				/*
				/// 従来定義のものなので＋48ﾁｬﾈﾙ移行へセットしておく
				*/
				spos+=PANEL_SYSCB_OM_OFFSET_BIT/*48*/;
				cnt  = spos/BIT_READ_SIZE;
				rest = spos%BIT_READ_SIZE;
				{
					SbExclusion sema;  ///SB領域排他制御(SB)
					if ( *pcSend ) {
						if( !(pwSBMem[cnt]&(0x01<<rest)) ) {
							pwSBMem[cnt] |= 0x01<<rest;
						}
					} else {
						if(  (pwSBMem[cnt]&(0x01<<rest)) ) {
							pwSBMem[cnt] &= ~(0x01<<rest);
						}
					}
				}
			}
			/*
			/// 更新した箇所に対して更新フラグをONにする
			*/
			cnt  = ulTop/BIT_READ_SIZE;
			rest = ulTop%BIT_READ_SIZE;
			{
				SbUpFlgExclusion  sema;
				if ( !( pOmronSysMem->SBUpBit[cnt]&(0x01<<rest) ) ) {
					pOmronSysMem->SBUpBit[cnt] |= (0x01<<rest);
				}
			}
		} else {
			/* アドレスが48以上の場合で、OMRONで使用されているところは、*/
			/*	48以下にもセットする 									*/
			if ( (ulTop-PANEL_SYSCB_OM_OFFSET_BIT)<=PANEL_SYSCB_MACRO_ERR_FLAG/*31*/ ) {
				ulTop-=PANEL_SYSCB_OM_OFFSET_BIT/*48*/;
				spos = SB_arrayToOM[ulTop];
				if(spos!=99) {
					/*
					/// OMRON定義のものなので、指定位置へセットしておく
					*/
					cnt  = spos/BIT_READ_SIZE;
					rest = spos%BIT_READ_SIZE;
					{
						SbExclusion sema;  ///SB領域排他制御(SB)
						if ( *pcSend ) {
							if( !(pwSBMem[cnt]&(0x01<<rest)) ) {
								pwSBMem[cnt] |= 0x01<<rest;
							}
						} else {
							if(  (pwSBMem[cnt]&(0x01<<rest)) ) {
								pwSBMem[cnt] &= ~(0x01<<rest);
							}
						}
					}
					/*
					/// 更新した箇所に対して更新フラグをONにする
					*/
					{
						SbUpFlgExclusion  sema;
						if ( !( pOmronSysMem->SBUpBit[cnt]&(0x01<<rest) ) ) {
							pOmronSysMem->SBUpBit[cnt] |= (0x01<<rest);
						}
					}
				} else {
					/*
					/// オムロン版では、使用しないもの
					*/
					;
				}
			} else {
				/* 31以上は、おかしい */
				unexpected( "VLA_EvntWriteBit $SB(For INTA) ulTop異常", ulTop );
				return((SHORT)(ulNum*sizeof(WORD)));	//[NSV3 Porting]
			}
		}
		return((SHORT)ulNum);	//[NSV3 Porting]
	default :
		/* システム異常*/
		unexpected("VLA_EvntWriteBit Type 指定異常",ulType);
		return(0);
	
	}
	
	/* アクセスデータのバイト数を求める(WORD書込みのみサポート) */
	cnt 					= ulTop/BIT_READ_SIZE;
	rest 					= ulTop%BIT_READ_SIZE;

	/* V30 $B/$W読出し範囲チェック 2002.12.05                                   */
	/* $Bの場合は先頭ｱﾄﾞﾚｽが2047 以下で最終ｱﾄﾞﾚｽが2048 以上の場合はエラーとする */
	/* todo 1. NSV6 */
	/* $HBの場合は先頭ｱﾄﾞﾚｽが511 以下で最終ｱﾄﾞﾚｽが511 以上の場合はエラーとする */
	if( (ulType==SMEM_OM_B) && (cnt<=EM_USERMAX_ADDR_B) && ((cnt+ulNum-1)>EM_USERMAX_ADDR_B) ||
	    (ulType==SMEM_OM_HB) && (cnt<=EM_USERMAX_ADDR_HB) && ((cnt+ulNum-1)>EM_USERMAX_ADDR_HB) ){
		wincmn->setnNowError1(EM_MEM_ERROR);
		wincmn->setnNowError2(EM_MEM_OVER);
		return(-1);							// Readの時はエラーメッセージ表示する
	}

	addr.byTypeOfFactor 	= EM_WORD_TYPE;
	addr.byLocateOnWord 	= 0;
	addr.dwNumberOfFactors 	= 1;
	addr.dwWordOffset      	= cnt;
	bret = Em_getBytesBuffer(&addr, &size);
	if ( !bret ) {
		wincmn->setnNowError1(EM_MEM_ERROR);
		wincmn->setnNowError2( (SHORT)(FgwError_getLastError()&0xFFFF) );	//[NSV3 Porting]
		return(-1);
	}
	/* ワードで一旦読み出す */
	bret = Em_readMemory( hMem, &addr, &sRBuf, size );
	if(!bret){
		wincmn->setnNowError1(EM_MEM_ERROR);
		wincmn->setnNowError2( (SHORT)(FgwError_getLastError()&0xFFFF) );	//[NSV3 Porting]
		return(-1);
	}
	
	sWBuf=sRBuf;
	if ( *pcSend ) {
		if ( !(sRBuf & (0x01 << rest)) ) {
			sWBuf = (sRBuf | (0x01 << rest));
		}
	} else {
		if ( (sRBuf & (0x01 << rest)) ) {
			sRBuf &= ~(0x01 << rest);
			sWBuf =  sRBuf;
		}
	}

	bret = Em_writeMemory( hMem, &addr, &sWBuf, size );
	if(!bret){
		TRACE0(("VLA_EvntWriteBit Em_writeMemoryBit NG size=%d \n", size));
		return(0);
	}

	TRACE0(("VLA_EvntWriteBit Em_writeMemory "
			"OK fact=%d,offset=%d,On?:%d,Recv=0x%04X,Send=0x%04X\n",
			addr.dwNumberOfFactors, addr.dwWordOffset, *pcSend, sRBuf, sWBuf));

    return((SHORT)ulNum);	//[NSV3 Porting]
}

// ==========================================================================
/**
* VLA_EvntLInfo($L内の各情報の先頭とｻｲｽﾞを保存・取得) \n
*   ｱﾗｰﾑ/ｲﾍﾞﾝﾄ・操作・ﾏｸﾛｴﾗｰ・ﾃﾞｰﾀﾛｸﾞの各情報の$L保存時の先頭ｱﾄﾞﾚｽと\n
*   保存ｻｲｽﾞを保持、取得する
*   NSV5:ﾃﾞﾊﾞｲｽﾓﾆﾀの設定情報を保存・取得情報として追加する\n
* 
* @param	ULONG		ulType		I  :データ種別\n
*									(0:ｱﾗｰﾑ、1:操作、2:ﾏｸﾛｴﾗｰ、3:ﾃﾞｰﾀﾛｸﾞ、4:ﾃﾞﾊﾞｲｽﾓﾆﾀ)
* @param	ULONG		*ulTop		I/O:先頭アドレス（保存時はﾊﾞｲﾄ単位）
* @param	ULONG		*ulMax		I/O:データサイズ（保存時はﾊﾞｲﾄ単位）
* @param	ULONG		ulMode		I  :処理モード（0:情報取得、1:情報保存）
*
* @return	short	0 - データ種別が無効\n
*					1 - 保存・取得成功\n
* @todo 1. 2004.02.04 NSV6:ﾋﾞﾃﾞｵ情報追加/固定領域は常に確保しておくように修正
*		2. 2005.03.15 NSV64:折れ線ｸﾞﾗﾌ情報を確保するように変更
*/
// ==========================================================================
#define ERR_LOG_START		0								// ﾏｸﾛｴﾗｰ履歴$L先頭ｱﾄﾞﾚｽ
#define ERR_LOG_MAX			(1232/2)						// ﾏｸﾛｴﾗｰ履歴最大CH数
#define DEVICE_LOG_START	(ERR_LOG_START+ERR_LOG_MAX)		// ﾃﾞﾊﾞｲｽﾓﾆﾀ$L先頭ｱﾄﾞﾚｽ
#define DEVICE_LOG_MAX		(2500/2)						// ﾃﾞﾊﾞｲｽﾓﾆﾀ最大CH数
#define VIDEO_LOG_START		(DEVICE_LOG_START+DEVICE_LOG_MAX)	// ﾋﾞﾃﾞｵ$L先頭ｱﾄﾞﾚｽ
#define VIDEO_LOG_MAX		(48/2)							// ﾋﾞﾃﾞｵ最大CH数
#define DISP_LOG_START		(VIDEO_LOG_START+VIDEO_LOG_MAX)	// 操作履歴$L先頭ｱﾄﾞﾚｽ
#define DISP_LOG_MAX		(12320/2)						// 操作履歴最大CH数
#define ALARM_LOG_START		(DISP_LOG_START+DISP_LOG_MAX)		// ｱﾗｰﾑ/ｲﾍﾞﾝﾄ履歴$L先頭ｱﾄﾞﾚｽ
#define ALARM_LOG_MAX		(147520/2)						// ｱﾗｰﾑ/ｲﾍﾞﾝﾄ履歴最大CH数
#define DATA_LOG_HEAD		(6464/2)						// ﾃﾞｰﾀﾛｸﾞ未保存時(折れ線ｸﾞﾗﾌ保存時)に
															// $Lに保持するﾃﾞｰﾀﾛｸﾞ使用ﾊﾞｲﾄ数
WORD WINAPI VLA_EvntLInfo(ULONG ulType, ULONG *ulTop, ULONG *ulMax, ULONG ulMode)
{
	/* NSV5:ﾃﾞﾊﾞｲｽﾓﾆﾀ設定情報保持領域を追加 */
	/// 各履歴情報保持用領域
	///                        0:ｴﾗｰﾛｸﾞ,1:ﾃﾞﾊﾞｲｽﾓﾆﾀ,2:ﾋﾞﾃﾞｵ,3:操作履歴,4:ｱﾗｰﾑ,5:ﾃﾞｰﾀﾛｸﾞ,6:折れ線ｸﾞﾗﾌ
	static DWORD ulSaveTop[7]={ERR_LOG_START,DEVICE_LOG_START,VIDEO_LOG_START,DISP_LOG_START,ALARM_LOG_START,0,0};
	static DWORD ulSaveMax[7]={ERR_LOG_MAX  ,DEVICE_LOG_MAX  ,VIDEO_LOG_MAX  ,DISP_LOG_MAX,  ALARM_LOG_MAX,  0,0};
	DWORD dws,dwm;

	if((ulTop==NULL) || (ulMax==NULL) ){ return(0); }
	if(ulType>6){ return(0); }
	/*
		0.エラーログ				:      0 -   1,232byte  (A8000000)
		1.デバイスモニタ設定情報	:  1,232 -   2,500byte  (A80004D0)
		2.ビデオ情報				:  3,732 -      48byte  (A8000E94)
		3.画面／操作ログ			:  3,780 -  12,320byte  (A8000EC4)
		4.アラーム／イベント履歴	: 16,100 - 147,520byte  (A8003EE4)
		5.データログ				:163,620 - 305,026byte  (A8027F24)
		6.折れ線グラフ				:170,084 - 305,026byte  (A8029860)
	*/
	/// ulType = 0:ｱﾗｰﾑ、1:操作、2:ﾏｸﾛｴﾗｰ、3:ﾃﾞｰﾀﾛｸﾞ、4:ﾃﾞﾊﾞｲｽﾓﾆﾀ、5:ﾋﾞﾃﾞｵ情報、6:折れ線ｸﾞﾗﾌ
	if (ulMode == 0) {
		/* 情報取得 */
		switch( ulType ) {
		case LALARM_LOG_NO:					// アラーム情報
			*ulTop = ulSaveTop[4];
			*ulMax = ulSaveMax[4];
			break;
		case LOPRE_LOG_NO:					// 操作履歴情報
			*ulTop = ulSaveTop[3];
			*ulMax = ulSaveMax[3];
			break;
		case LERROR_LOG_NO:					// マクロエラーログ情報
			*ulTop = ulSaveTop[0];
			*ulMax = ulSaveMax[0];
			break;
		case LDATA_LOG_NO:					// データログ情報
			if( ulSaveTop[5]==0) {			// ﾃﾞｰﾀﾛｸﾞ登録なし
				VLA_EvntLInfo(0, &dws, &dwm, 0);// ｱﾗｰﾑ情報取得
				ulSaveTop[5] = (dws+dwm);		// ｱﾗｰﾑの後ろに付く
			}
			*ulTop = ulSaveTop[5];
			*ulMax = ulSaveMax[5];
			break;
		case LDEVMON_NO:					// デバイスライブラリ情報
			*ulTop = ulSaveTop[1];
			*ulMax = ulSaveMax[1];
			break;
		case LVIDEO_INFO_NO:				// ビデオ情報
			*ulTop = ulSaveTop[2];
			*ulMax = ulSaveMax[2];
			break;		
		case LLGRAPH_LOG_NO:				// 折れ線グラフ
			if( ulSaveTop[6]==0 ){			// 折れ線ｸﾞﾗﾌ登録なし
				VLA_EvntLInfo(3, &dws, &dwm, 0);
				if( dwm == 0 ){				// ﾃﾞｰﾀﾛｸﾞ登録なし					
					dwm += DATA_LOG_HEAD;
				}
				ulSaveTop[6] = (dws+dwm);				
			}
			*ulTop = ulSaveTop[6];
			*ulMax = ulSaveMax[6];
			break;
		}
	} else {
		/* ﾃﾞｰﾀﾛｸﾞと折れ線のみ情報保管する */
		switch( ulType ) {
		case LDATA_LOG_NO:
			if( ulSaveTop[5]==0) {			// ﾃﾞｰﾀﾛｸﾞ登録なし
				VLA_EvntLInfo(0, &dws, &dwm, 0);// ｱﾗｰﾑ情報取得
				ulSaveTop[5] = (dws+dwm);		// ｱﾗｰﾑの後ろに付く
				ulSaveMax[5] = *ulMax/2;
			}
			break;
		case LLGRAPH_LOG_NO:
			///折れ線ｸﾞﾗﾌが登録されていない場合は,ﾃﾞｰﾀﾛｸﾞの後に登録する			
			if( ulSaveTop[6]==0) {			// 折れ線ｸﾞﾗﾌ登録なし
				VLA_EvntLInfo(3, &dws, &dwm, 0);
				if( dwm == 0 ){				// ﾃﾞｰﾀﾛｸﾞ登録なし					
					dwm += DATA_LOG_HEAD;
				}
				ulSaveTop[6] = (dws+dwm);
				ulSaveMax[6] = *ulMax/2;
			}
			break;
		default:
			break;
		}
	}

	return(1);
}

/*
//
//  機能     : FGWとの同期用イベントメモリー値取得
//  
//  機能説明 : FGWとの同期を取るためのイベントメモリ＄TR1001の値取得し返す
//
//  返り値   : ０～１１
//  
//  備考     : 
//
*/
SHORT WINAPI VLA_TR0000( VOID )
{
	SHORT 	rc;
	SHORT	sRet;
	/// $TR0のイベントメモリ値を取得する
	rc = VLA_EvntRead(SMEM_OM_TR,TR0000,1,&sRet);
	/// 取り出せなかった場合、とりあえず正常で返す
	if(rc==0) sRet=0;
//==============================================================================================================================
//[NSV3 Porting] if Fins is writing 05 to $TR0000, we receive swap of 05 i.e. 1280, so applying swap to have correct value
//==============================================================================================================================
#ifdef _LINUX
	else if(sRet==0x0500) sRet = SWAPWORD(sRet);
#endif
	return(sRet);
}

/**
* ETNとの同期用SRAMアドレス((0x0807E700))に対して、$TR1001にｾｯﾄした値を書き込む \n
* @param	NONE \n
* @return   NONE
* @note 2007.08.09 [NSV700] ETNﾕﾆｯﾄと同期しているSRAM:0x0807C000に値ｾｯﾄする関数追加
*/
#define		SRAM_TR1001_ADDR		(0x0807E700)	/* Etn.c(ETN),AClogMsg.c(AreaCheck)とあわせる必要あり */
static void sram_set(SHORT sTR1001){
	error_code		ec		= 0;
	process_id		id		= 0;
	u_int16			prior	= 0;
	u_int16			age		= 0;
	u_int16			group	= 0;
	u_int16			user	= 0;
	u_int16			*addr	= NULL;
	int32			sched	= 0;
	int				len		= 0;
	addr = (u_int16 *)SRAM_TR1001_ADDR;
	ec = _os_id(&id, &prior, &age, &sched, &group, &user);
	if( !ec ) {
		len = sizeof(SHORT);
		ec = _os_permit((void *)addr, len, (u_int32) (MP_OWNER_READ|MP_OWNER_WRITE), id);
		if( !ec ) {
			memcpy((void *)SRAM_TR1001_ADDR,&sTR1001,len);
		}
	}
}

/**
* FGWとの同期用イベントメモリー値取得 \n
* FGWとの同期を取るためのイベントメモリ＄TR1001の値取得し返す
* 
* @param	NONE \n
* @return	short \n
*				0	: 正常 \n
*				1	: 初期化に失敗しました \n
*				2	: シグナルが発生しました \n
*				3	: 継続可能異常：ﾘﾄﾗｲ回数ｵｰﾊﾞｰ(初期監視時このｴﾗｰｺｰﾄﾞが入っている) \n
*				4	: 継続可能異常：FINSｴﾗｰﾚｽﾎﾟﾝｽ受信 \n
*				5	: 継続可能異常：NTLinkｴﾗｰﾚｽﾎﾟﾝｽ受信 \n
*				6	: バッファオーバーフローです \n
*				7	: 継続可能異常：不明な機種ｺｰﾄﾞ \n
*				8	: ＩＮＩファイルのオープンに失敗しました \n
*				9	: ＩＮＩファイルにエントリーがありません \n
*				10	: テンポラリーファイルの作成に失敗しました \n
*				11	: プロファイルにセクションがありません \n
* @todo 1. 2006.11.29 シリアル起動改善 シリアルポートA/Bどちらで通信できるものがあれば正常とする \n
* @todo 2. 2007.03.22 [NSV6606C]シリアル起動改善 上位リンク接続とした場合、繋がっていてもConnection画面になる件対策 \n
* 												 上位リンクの場合も$TR1950,$TR1951をランが監視し、$TR1001を更新する \n
* @todo 3. 2007.03.23 [NSV6606C]シリアル起動改善 上位リンクの場合もConnecting状態にならないようにする \n
* @todo 4. 2007.08.09 [NSV700] $TR1001ﾘｾｯﾄするﾀｲﾐﾝｸﾞでSRAM:0x0807C000(ETNとの同期用)の値も初期化する。\n
*					  これを実施しないと、SPMA通信で接続できない[CX-P->ETN->NS->SERIAL->PLC]
*
*/
SHORT WINAPI VLA_TR1001( VOID )
{
	SHORT 	rc		= 0;
	SHORT	sRet	= 0;
	SHORT 	rc1		= 0;
	SHORT 	rc2		= 0;
	SHORT	sRet1	= 0;
	SHORT	sRet2	= 0;
	int		nLen	= 0;

	static	SHORT	nSerialA= 0;
	static	SHORT	nSerialB= 0;	
	static	char	cBuf[1024] = { 0 };

	// todo 1.
	// todo 3. 上位リンクの場合もNTリンク同様Connecting状態にならないようにする
//printf("VLA_TR1001 getSerialInclusive=%d\n",pprgGlobalData->getSerialInclusive());
	if(pprgGlobalData->getSerialInclusive() == 1 /* && pprgGlobalData->getIsHLK() == FALSE */ ){
		/// $TR1950のイベントメモリ値を取得する
		rc1 = VLA_EvntRead(SMEM_OM_TR,1950,1,&sRet1);
		/// $TR1951のイベントメモリ値を取得する
		rc2 = VLA_EvntRead(SMEM_OM_TR,1951,1,&sRet2);

		/* 取得に失敗 */
		if( rc1 == 0 || rc2 == 0 ){
			return 1;
		}

		/* シリアルポートA/Bの使用有無を確認 */
		// cBufの値がセットされているかどうかでiniファイルの値を取得済みかどうか、判断する。
		// もしcBufの値が常に0（設定がない）なら、毎回、ファイルから設定を読み出すことになる。
		// FgwAPT.iniファイルのServicesはシステムメニューで書き換えられることもあるが、その場合、必ずresetがかかる。
		// そのため、動的にiniファイルをチェックしなおす必要はない。
		// また、GetSerialAではCmuIni[41]を、GetSerialBではCmuIni[43]をアクセスする可能性があるが、
		// これらの設定はNS本体から書き換えることはできない。
		// そのため、これらの値についても、動的にiniファイルをチェックしなおす必要はない。
		if(0 == cBuf[0])
		{
			GetIniData( CmuIni[0], cBuf );
			nSerialA = GetSerialA( cBuf );
			nSerialB = GetSerialB( cBuf );	
		}
//		else{}	// elseの場合は、既に値が取れているため、何もしない。

//printf("TR1950[%d],VLA_TR1951[%d],nSerialA[%d],nSerialB[%d]\n",sRet1,sRet2,nSerialA,nSerialB);
		sRet = 0;
		/* todo 3.上位リンクポートが通信不可の場合、Connecting画面を表示する */
		if( ( nSerialA == PRT_HLK ) && ( sRet1 != 0 ) ){
			sRet = 3;
		}
		if( ( nSerialB == PRT_HLK ) && ( sRet2 != 0 ) ){
			sRet = 3;
		}

		if( sRet == 0 ){			
			rc = VLA_EvntWrite(SMEM_OM_TR,TR1001,1,&sRet);
			/// todo 4. SRAMにも値をｾｯﾄする
//====================================================
// [NSV3 Porting] SRAM not supported in NSV3
//====================================================
#ifndef _LINUX
			sram_set(sRet);
#endif
		}

	}else{

		/// $TR1950のイベントメモリ値を取得する
		rc1 = VLA_EvntRead(SMEM_OM_TR,1950,1,&sRet1);
		/// $TR1951のイベントメモリ値を取得する
		rc2 = VLA_EvntRead(SMEM_OM_TR,1951,1,&sRet2);

		/* 取得に失敗 */
		if( rc1 == 0 || rc2 == 0 ){
			return 1;
		}

		/* シリアルポートA/Bの使用有無を確認 */
		// cBufの値がセットされているかどうかでiniファイルの値を取得済みかどうか、判断する。
		// もしcBufの値が常に0（設定がない）なら、毎回、ファイルから設定を読み出すことになる。
		// FgwAPT.iniファイルのServicesはシステムメニューで書き換えられることもあるが、その場合、必ずresetがかかる。
		// そのため、動的にiniファイルをチェックしなおす必要はない。
		// また、GetSerialAではCmuIni[41]を、GetSerialBではCmuIni[43]をアクセスする可能性があるが、
		// これらの設定はNS本体から書き換えることはできない。
		// そのため、これらの値についても、動的にiniファイルをチェックしなおす必要はない。
		if(0 == cBuf[0])
		{
			GetIniData( CmuIni[0], cBuf );
			nSerialA = GetSerialA( cBuf );
			nSerialB = GetSerialB( cBuf );	
		}
//		else{}	// elseの場合は、既に値が取れているため、何もしない。

//printf("TR1950[%d],VLA_TR1951[%d],nSerialA[%d],nSerialB[%d]\n",sRet1,sRet2,nSerialA,nSerialB);
		/* 異常をセットする */		
		sRet = 3;

		/* シリアルポートA/B両方使用する */
		if( ( nSerialA != PRT_NONE ) && ( nSerialB != PRT_NONE ) ){
			/* シリアルポートA/Bの両方が通信可能であれば正常とする */
			if( sRet1 == 0 && sRet2 == 0 ){
				sRet = 0;
			}
		/* シリアルポートAのみ使用する */
		}else if( nSerialA != PRT_NONE ){
			/* シリアルポートAが通信可能であれば正常とする */
			if( sRet1 == 0 ){
				sRet = 0;
			}
		/* シリアルポートBのみ使用する */
		}else if( nSerialB != PRT_NONE ){
			/* シリアルポートBが通信可能であれば正常とする */
			if( sRet2 == 0 ){
			sRet = 0;
			}
		/* シリアルポートA/B使用しない */
		}else{
			/* 通信可能とする */
			sRet = 0;
		}

		if( sRet == 0 ){			
			rc = VLA_EvntWrite(SMEM_OM_TR,TR1001,1,&sRet);
			/// todo 4. SRAMにも値をｾｯﾄする
//====================================================
// [NSV3 Porting] SRAM not supported in NSV3
//====================================================
#ifndef _LINUX
			sram_set(sRet);
#endif
		}

	}

	return(sRet);


}

/////////////////////////////////////////////////////////////////////////////
/**
* VLA_GetSBUpdateFlagの説明\n
* $SBの更新フラグの状態を返す処理\n
*
* @param	int		nNo	I:$SB機能番号
* @return	BOOL	TRUE : 更新あり / FALSE : 更新なし
* @note 2004.09.09 NSV6.02:$SB2(画面ｽﾄﾛｰﾌﾞ)が制御できない場合の対策用に追加
*
*/

BOOL VLA_GetSBUpdateFlag( int nNo )
{
	POEM_SYSMEM pOmronSysMem;
	int	cnt,rest;
		
	pOmronSysMem = (POEM_SYSMEM)&pcmg->SysMemArr;
	if(!pOmronSysMem) {
		return FALSE;
	}	
	cnt = nNo/BIT_READ_SIZE;
	rest = nNo%BIT_READ_SIZE;
	/// 更新した箇所に対して更新フラグをONにする
	{
		SbUpFlgExclusion  sema;
		if ( !( pOmronSysMem->SBUpBit[cnt]&(0x01<<rest) ) ) {
			return FALSE;
		} else {
			return TRUE;
		}
	}
}
void VLA_DisconnectSysMem()
{
	Exclusion sem;
	sem.destroy();
}
