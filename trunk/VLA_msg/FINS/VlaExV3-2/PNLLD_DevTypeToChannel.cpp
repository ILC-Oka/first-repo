/////////////////////////////////////////////////////////////////////////////////////
/** @file	PNLLD_DevTypeToChannel.cpp
	@brief	SBSWデバイスタイプ変換処理 \n
	@note	2007.08.03 今後のマルチベンダ対応を踏まえPNLLD.cppから移動 新規作成 \n
*/

/// FinsGatewayインクルード
#define	 _OPT_PROTOS
#include "VlaCommonInclude.h"
#include "PNLLD.h"
#include "PNLLD_.h"

#undef IPSSChgEndianAdr

#include "ConfigData.h"
#include "Encode.h"
#include "C200com.h"

/****************************************************************************/
/*	外部参照関数															*/
/****************************************************************************/
extern void IPSSChgEndianAdr( ADDRESS_NUM *Adr );
extern WORD IPSSGetVersionInfo(void *pHandle);
extern PPANEL_RUN_GLOBAL pprgData;
extern WORD  g_wTotalHostNum;
extern HOST *pHostDataGlobal;

/////////////////////////////////////////////////////////////////////////
/**
* $SB/SW専用チャネル用デバイスタイプ変換処理を行う関数 \n
* 指定されたデバイスタイプをチャネル用のデバイスタイプに変換する \n
* @param USHORT   *uDevType \n
*         I/O:変換するデバイス種別
* @param SHORT  nType \n
*         I:書込み先指定 0:$SB/1:$SW/2:$SE
* @param int  nHostType \n
*         I:ホスト種別 \n
*
* @return short	ＦＩＮＳコマンド長さ\n
*				   =１ : 正常に変換できた\n
*				   =0  : 内部異常が発生した\n
* @see getSbSwConfig() \n
*
* @note 2005.12.02 [NSV660] ﾛｸﾞｲﾝ/ﾛｸﾞｱｳﾄ設定割付情報追加
* @todo 1.	2006.01.20	[NSV660]マルチベンダ(Siemens)対応
* @todo 2.	2006.03.28	[NSV660]新温調ユニット(EJ1/E5CN)対応 \n
* @todo 3.	2006.06.21	[NSV660]三菱計算機リンク対応 \n
* @todo 4.	2006.10.11	[NSV670]安川MPシリーズ対応 \n
* @todo 5.	2007.08.03	[NSV700]三菱Qシリーズ対応 \n
* @todo 6.	2008.02.28	[NSV800]CJ2EIP対応 \n
* @todo 7.  2008.04.17  [NSV700]横河FA-M3 対応 \n
*
* @note	※せめてswitch文にするか、テーブルにしてホストごとに関数化し、それぞれの関数を呼び出すように変更したい。\
*			  今後のマルチベンダ対応にて検討要。\
*/
short DevTypeToChannel( unsigned short *uDevType, short nType, int nHostType )
{
	// todo 7. [NSV700]横河FA-M3対応
	if( nHostType == PLC_TYPE_FA_M3 ){
		return DevTypeToChannel_FA_M3( uDevType, nType, nHostType );
	}
	// todo 5. 
	if( nHostType == PLC_TYPE_MIQ_MC ){
		return DevTypeToChannel_MelsecQ_MC( uDevType, nType, nHostType );
	}
	
	// todo 1.	[NSV660]マルチベンダ(Siemens)対応
	if(nHostType == 11){	// シーメンスの場合
		if(nType == SB_TYPE){	// ビット
			switch(*uDevType){
			case 41:	// I
				*uDevType = 0x30;
				break;
			case 42:	// Q
				*uDevType = 0x32;
				break;
			case 43:	// M
				*uDevType = 0x20;
				break;
			default:
				break;
			}
		}else{					// ワード(バイト)
			switch(*uDevType){
			case 41:	// IW
				*uDevType = 0xB0;
				break;
			case 42:	// QW
				*uDevType = 0xB2;
				break;
			case 43:	// MW
				*uDevType = 0xA0;
				break;
			case 44:	// T
				*uDevType = 0xB1;
				break;
			case 45:	// C
				*uDevType = 0x82;
				break;
			default:
				/* 指定できない */
				return 0;		/* 異常 */
				break;
			}
		}
		
		// 2006.03.28	todo 2.新温調ユニット(EJ1/E5CN)対応
	}else if(nHostType == 14 || nHostType == 15 || nHostType == 16 || nHostType == 17){	// 新温調
		if(nType == SB_TYPE){	// ビット
			switch(*uDevType){
			case 0:		// C0
				*uDevType = 0x60;
				break;
			case 3:		// C4
				*uDevType = 0x63;
				break;
			case 4:		// C4
				*uDevType = 0x64;
				break;
			default:
				/* 指定できない */
				return 0;		/* 異常 */
				break;
			}
		}else if(nType == SW_TYPE){					// ワード(バイト)
			*uDevType += 0xC0;
		}else{
			/* 指定できない */
			return 0;		/* 異常 */
		}
		
		// 2006.06.21	todo 3.
	}else if(nHostType == 13){	// 三菱計算機リンク
		switch(*uDevType){
		case 32:		// X
			*uDevType = 0x10;
			break;
		case 33:		// Y
			*uDevType = 0x11;
			break;
		case 30:		// M
			*uDevType = 0x12;
			break;
		case 41:		// SM
			*uDevType = 0x13;
			break;
		case 31:		// L
			*uDevType = 0x14;
			break;
		case 42:		// S
			*uDevType = 0x15;
			break;
		case 34:		// B
			*uDevType = 0x16;
			break;
		case 43:		// F
			*uDevType = 0x17;
			break;
		case 44:		// TU
			*uDevType = 0x18;
			break;
		case 45:		// TC
			*uDevType = 0x19;
			break;
		case 46:		// CU
			*uDevType = 0x1A;
			break;
		case 47:		// CC
			*uDevType = 0x1B;
			break;
		case 35:		// D
			*uDevType = 0x1C;
			break;
		case 48:		// SD
			*uDevType = 0x1D;
			break;
		case 36:		// W
			*uDevType = 0x1E;
			break;
		case 49:		// R
			*uDevType = 0x1F;
			break;
		case 37:		// T
			if(nType == SB_TYPE){	// ビット
				/* 指定できない */
				return 0;		/* 異常 */
				break;
			}
			*uDevType = 0x20;
			break;
		case 38:		// C
			if(nType == SB_TYPE){	// ビット
				/* 指定できない */
				return 0;		/* 異常 */
				break;
			}
			*uDevType = 0x21;
			break;
		default:
			/* 指定できない */
			return 0;		/* 異常 */
			break;
		}
		if(nType == SW_TYPE){	// ワード
			*uDevType |= 0x80;
		}
		
	}
	///todo 4. [NSV670]安川MPシリーズ対応
	else if( nHostType == 20 ){
		/// MPはビットでのIO種別をサポートしていないので、ここでは全てワードタイプとして設定する。
		/// cprocでのコマンド取得時(getCommand)に、SBの場合IO種別から0x80を引くことで0102ビット書込に対応する。
		switch( *uDevType ){
		case 0x02:		/// GMW
		case 0x32:		/// GIW
		case 0x1C:		/// IW
		case 0x1D:		/// MW			
			*uDevType |= 0x80;
			break;
		default:
			return 0;
			break;
		}
	}else{
	/*
	/// 変換タイプごとにチャネル種別をチャネル用に変換する
		*/
		switch ( nType ) {
		case SB_TYPE:					/* $SBのとき */
			/// 2003.01.10 mod by S.Nakata
			/// V4.0対応($SB/SW改善)接点書込みを行うため種別はそのまま
			break;
		case SE_TYPE:
		case SW_TYPE:					/* $SWのとき */
										/*
										/// チャネル種別がビット指定されていたらチャネル種別に直す 
			*/
			switch(*uDevType){
			case 0x00:  						/* CIO 0000.00-2555.15/AR/LR 	*/
			case 0x02:							/* DM							*/
			case 0x30:							/* CIO 2556.00-6143.15		 	*/
			case 0x31:							/* WR							*/
			case 0x32:							/* HR							*/
			case 0x33:							/* AR  960.00-					*/
				*uDevType += 0x80;				/*	ﾁｬﾈﾙ種別に変換				*/
				break;
			case 0x20:							/* EM_0							*/
			case 0x21:							/* EM_1							*/
			case 0x22:							/* EM_2							*/
			case 0x23:							/* EM_3							*/
			case 0x24:							/* EM_4							*/
			case 0x25:							/* EM_5							*/
			case 0x26:							/* EM_6							*/
			case 0x27:							/* EM_7							*/
				*uDevType +=0x70;				/*	ﾁｬﾈﾙ種別に変換				*/
				break;
			case 0x28:							/* EM_8							*/
			case 0x29:							/* EM_9							*/
			case 0x2A:							/* EM_A							*/
			case 0x2B:							/* EM_B							*/
			case 0x2C:							/* EM_C							*/
			case 0x2D:							/* EM_D							*/
			case 0x2E:							/* EM_E							*/
			case 0x2F:							/* EM_F							*/
				*uDevType+=0x80;				/*	ﾁｬﾈﾙ種別に変換				*/
				break;
			case 0xE0:							/* EM_10						*/
			case 0xE1:							/* EM_11						*/
			case 0xE2:							/* EM_12						*/
			case 0xE3:							/* EM_13						*/
			case 0xE4:							/* EM_14						*/
			case 0xE5:							/* EM_15						*/
			case 0xE6:							/* EM_16						*/
			case 0xE7:							/* EM_17						*/
			case 0xE8:							/* EM_18						*/
				*uDevType-=0x80;				/*	ﾁｬﾈﾙ種別に変換				*/
				break;
			case 0x0A:							/* EM							*/
				*uDevType=0x98;					/*	ﾁｬﾈﾙ種別に変換				*/
				break;
			case 0x98:							/* EM(EMｶﾚﾝﾄﾊﾞﾝｸ)				*/
				/// EMｶﾚﾝﾄﾊﾞﾝｸは、ﾋﾞｯﾄ指定できない。ここではNS-Dでﾁｬﾈﾙ種別に指定
				break;
			case 0x81:							/* TIM/CNT 0-2047				*/
			case 0x89:							/* TIM/CNT 2048-4095			*/
				/// TIM/CNTは、種別がﾁｬﾈﾙのみ指定可能で、CNTは種別が同じだがNS-Dで
				/// すでに指定ｱﾄﾞﾚｽにIOMｱﾄﾞﾚｽ用に指定される
				if(nType==SB_TYPE) {
					/* $SBは指定できない */
					return 0;		/* 異常 */
				}
				break;
			case 0xFF:	//タグ変数(そのまま)
				break;
			default:
				/* 指定できない */
				return 0;		/* 異常 */
			}
			break;
			default:
				/* 指定できない */
				return 0;		/* 異常 */
		}
	}
	
	return 1;			/* 正常 */
}

/////////////////////////////////////////////////////////////////////////
/**
* $SB/SW専用チャネル用デバイスタイプ変換処理を行う関数(三菱Qシリーズ専用)\n
* 指定されたデバイスタイプをチャネル用のデバイスタイプに変換する \n
*
* @param USHORT   *uDevType \n
*         I/O:変換するデバイス種別
* @param SHORT  nType \n
*         I:書込み先指定 0:$SB/1:$SW
* @param int  nHostType \n
*         I:ホスト種別 \n
*
* @return short	成功／失敗\n
*				   =１ : 正常に変換できた\n
*				   =0  : 内部異常が発生した\n
* @see DevTypeToChannel() \n
*
* @note 2007.08.03 [NSV700] 三菱Qシリーズ対応 新規作成 \n
*
*/
short DevTypeToChannel_MelsecQ_MC( unsigned short *uDevType, short nType, int nHostType )
{
	const ENCODE_TABLE* pEncodeTable = MelsecQ_MCEncodeTable;				   	// 三菱Qシリーズ用デバイステーブル
	int nDeviceNum = sizeof( MelsecQ_MCEncodeTable )/sizeof( ENCODE_TABLE );	// デバイスの個数
	int i = 0;
	
	// デバイスのテーブルから対象のデバイス種別を探す
	for( i = 0; i < nDeviceNum; i++ ){
		if( *uDevType == pEncodeTable[i].ioKind ){
			*uDevType = pEncodeTable[i].bitKind;
			break;
		}
	}
	
	// システムメモリ指定できない、見つからない。
	if( *uDevType ==0x00  || i == nDeviceNum ){
		return 0;
	}
	
	// ワード指定の場合0x80を足してワードデバイスとする。
	if( nType == SW_TYPE ){	
		*uDevType |= 0x80;
	}
	
	return 1;
}

/////////////////////////////////////////////////////////////////////////
/**
* $SB/SW専用チャネル用デバイスタイプ変換処理を行う関数(横河FA-M3専用)\n
* 指定されたデバイスタイプをチャネル用のデバイスタイプに変換する \n
*
* @param USHORT   *uDevType \n
*         I/O:変換するデバイス種別
* @param SHORT  nType \n
*         I:書込み先指定 0:$SB/1:$SW
* @param int  nHostType \n
*         I:ホスト種別 \n
*
* @return short	成功／失敗\n
*				   =１ : 正常に変換できた\n
*				   =0  : 内部異常が発生した\n
* @see DevTypeToChannel() \n
*
* @note 2008.04.17 [NSV700] 横河FA-M3対応 新規作成 \n
*
*/
short DevTypeToChannel_FA_M3( unsigned short *uDevType, short nType, int nHostType )
{
	const ENCODE_TABLE* pEncodeTable = YokogawaFA_M3EncodeTable;				// 横河FA-M3用デバイステーブル
	int nDeviceNum = sizeof( YokogawaFA_M3EncodeTable )/sizeof( ENCODE_TABLE );	// デバイスの個数
	int i = 0;
	
	// デバイスのテーブルから対象のデバイス種別を探す
	for( i = 0; i < nDeviceNum; i++ ){
		if( *uDevType == pEncodeTable[i].ioKind ){
			if (nType == SB_TYPE) {
				*uDevType = pEncodeTable[i].bitKind;
			}
			else {
				*uDevType = pEncodeTable[i].wordKind;
			}
			break;
		}
	}
	
	// システムメモリ指定できない、見つからない。
	if( i == nDeviceNum ){
		return 0;
	}

	// ビット書き込み不可のエリア種別
	if (*uDevType == 0xFF) {
		*uDevType = pEncodeTable[i].wordKind;
	}
	return 1;
}
