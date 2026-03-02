// ============================================================================
// @(h) EndChg.cpp

/*	
//	INTAPANEL エンディアン変換
*/	

/* XXX */
#include <string.h>
#include "utl_win.h"
#include "os9000_dummy.h"
#include "maui_dummy.h"
#include "tchar.h"
#include "pnlcomm.h"
#include "partscomm.h"
#include "Omron_OEM.h"
#include "EndChg.h"
#include <nsbs.h>

/*****************************************************************************/
/*
// MODULE   : IPSSChgEndian64
// ABSTRACT : 64ビット変数のエンディアン変換
// FUNCTION : 
// NOTE     : none
// RETURN   : 
// CREATE   : 00-03-13 Nakata
// UPDATE   : none
*/
#define SWAPWORD(a) \
		((a>>8)&0xff)|((a<<8)&0xff00)

#define	SWAPLONG(a) \
	    (((a&0xff000000)>>24)|((a & 0xff0000)>>8)|((a & 0xff00)<<8)|((a&0xff)<<24))

void IPSSChgEndian64( double *Num )
{
	ASSERT(Num != NULL);

	long lWkh,lWkl,lWkh2,lWkl2;
	char dmp_org[8];
	memcpy(dmp_org,Num,8);
	memcpy(&lWkl,&dmp_org[0],4);
	memcpy(&lWkh,&dmp_org[4],4);

	lWkh2 = SWAPLONG( (long)lWkl );
	lWkl2 = SWAPLONG( (long)lWkh );

	memcpy(&dmp_org[0],&lWkl2,4);
	memcpy(&dmp_org[4],&lWkh2,4);

	memcpy(Num,dmp_org,8);
}

/*****************************************************************************/
/*
// MODULE   : IPSSChgEndian32
// ABSTRACT : 32ビット変数のエンディアン変換
// FUNCTION : 
// NOTE     : none
// RETURN   : 
// CREATE   : 99-09-20 T.Shimizu
// UPDATE   : none
*/
void IPSSChgEndian32( long *Num )
{
	long	lWk = SWAPLONG( *Num );;
	*Num = lWk;
}

/*****************************************************************************/
/*
// MODULE   : IPSSChgEndian16
// ABSTRACT : 16ビット変数のエンディアン変換
// FUNCTION : 
// NOTE     : none
// RETURN   : 
// CREATE   : 99-09-20 T.Shimizu
// UPDATE   : none
*/
void IPSSChgEndian16( short *Num )
{

	short	nWk = SWAPWORD( *Num );
	*Num = nWk;
}

/*****************************************************************************/
/*
// MODULE   : IPSSChgEndianAdr
// ABSTRACT : ADDRESS_NUM構造体のエンディアン変換
// FUNCTION : 
// NOTE     : none
// RETURN   : 
// CREATE   : 99-09-20 T.Shimizu
// UPDATE   : none
*/
void IPSSChgEndianAdr( ADDRESS_NUM *Adr )
{
	short				nType;
	short				nValid;
	LOCAL_DEVICE_END	loDev;

	/* nTypeは8Bitなので変換不要 */
	nType = Adr->nType;
	Adr->nValid = Adr->xxx & 0x01;
/* XXX */
	switch( nType ){
	case TYPE_SHORT :
	case TYPE_WORD  :
		IPSSChgEndian16( &Adr->data.sData );
		break;
	case TYPE_FLOAT :
	case TYPE_LONG  :
	case TYPE_ULONG :
	case TYPE_CB    :
	case TYPE_CW    :
	case TYPE_CWL   :
	case TYPE_SB    :
	case TYPE_SW    :
		IPSSChgEndian32( &Adr->data.lData );
		break;
	case TYPE_NET_CB :
	case TYPE_NET_CW :
	case TYPE_NET_CWL:
	case TYPE_NET_SB :
	case TYPE_NET_SW :
		IPSSChgEndian16( &Adr->data.addrnetAddr.nHostID );
		IPSSChgEndian32( &Adr->data.addrnetAddr.lNum );
		break;
	case TYPE_LOCAL  :
	case TYPE_LOCALL :
		memcpy( &loDev, &Adr->data.localdevDev, sizeof(LOCAL_DEVICE) );
		IPSSChgEndian16( &loDev.nBitFld1 );
		IPSSChgEndian16( (short *)&loDev.wNetwork );
		IPSSChgEndian16( (short *)&loDev.wStation );
		IPSSChgEndian32( &loDev.lAddress );
		memcpy( &Adr->data.localdevDev, &loDev, sizeof(LOCAL_DEVICE) );
		break;
	case TYPE_FILE   :
		{
			short	i;
			short	*szFileName;
			szFileName = &Adr->data.sData;
#ifdef _UNICODE
			for( i=0 ; i<FILE_NAME_MAX ; i++ ){
				IPSSChgEndian16( &szFileName[i] );
			}
#endif
		}
		break;
/* 00/03/13 add (S) */
	case TYPE_DOUBLE :
		IPSSChgEndian64( &Adr->data.dData );
		break;
/* 00/03/13 add (E) */
	default	:
		break;
	}
}

/*****************************************************************************/
/*
// MODULE   : IPSSChgEndianTbl
// ABSTRACT : テーブル構造体のエンディアン変換
// FUNCTION : 
// NOTE     : none
// RETURN   : 
// CREATE   : 99-09-20 T.Shimizu
// UPDATE   : none
*/
void IPSSChgEndianTbl( PANEL_TABLE_USER *Tbl, short nFlg )
{
	ASSERT(Tbl != NULL);

	PANEL_TABLE_END		TblWk;

	if ( nFlg )
		memcpy( &TblWk, Tbl, sizeof(PANEL_TABLE_USER) );
	else
		memcpy( &TblWk, Tbl, sizeof(PANEL_TABLE) );

	IPSSChgEndian16( (short *)&TblWk.wType );
	IPSSChgEndian16( &TblWk.nBitFld1 );
	IPSSChgEndian16( &TblWk.nBitFld2 );
	IPSSChgEndian32( &TblWk.lAddressAdd );
	if ( nFlg ){
#ifdef _UNICODE
		for( short i=0 ; i<BUTTON_LIBNAME_LENGTH ; i++ ){
			IPSSChgEndian16( (short *)&TblWk.szLibName[i] );
		}
#endif
		IPSSChgEndian32( (long *)&TblWk.dwUserDataSize );
	}

	if ( nFlg )
		memcpy( Tbl, &TblWk, sizeof(PANEL_TABLE_USER) );
	else
		memcpy( Tbl, &TblWk, sizeof(PANEL_TABLE) );

}

/*****************************************************************************/
/*
// MODULE   : IPSSChgEndianPjMacro
// ABSTRACT : プロジェクトマクロのエンディアン変換
// FUNCTION : 
// NOTE     : none
// RETURN   : 
// CREATE   : 99-11-18 T.Shimizu
// UPDATE   : none
*/
/**
	todo 1. 2004.08.25 [NSV6.1]YKK対応用ﾌﾟﾛｼﾞｪｸﾄﾄﾘｶﾞ情報用ﾌﾗｸﾞの変換追加
*/
void IPSSChgEndianPjMacro( PROJECT_MACRO *pDat )
{
	ASSERT(pDat != NULL);

	short	i;
	short	j;
	PROJECT_MACRO_END	DatWk;
	memcpy( &DatWk, pDat, sizeof(PROJECT_MACRO) );
	IPSSChgEndian16( (short *)&DatWk.nBitFld1 );
	IPSSChgEndian32( (long *)&DatWk.ulCyclicTime );
	IPSSChgEndian16( (short *)&DatWk.nHour );
	IPSSChgEndian16( (short *)&DatWk.nMinute );
	IPSSChgEndian32( (long *)&DatWk.ulInterval );
	/// todo 1. [NSV6.1] ﾌﾟﾛｼﾞｪｸﾄﾄﾘｶﾞ用設定ﾌﾗｸﾞ
	IPSSChgEndian16( (short *)&DatWk.nTriggerMacro );
	IPSSChgEndian16( (short *)&DatWk.nValueMacro );
	IPSSChgEndian16( (short *)&DatWk.nValueChange );
	IPSSChgEndian16( (short *)&DatWk.nValueSame );
	IPSSChgEndian16( (short *)&DatWk.nValueUp );
	IPSSChgEndian16( (short *)&DatWk.nValueDown );
	for( i=0 ; i<8 ; i++ ){
		for( j=0 ; j<2 ; j++ ){
			IPSSChgEndian32( (long *)&DatWk.data[i][j].ulByteSize );
		}
	}
	memcpy( pDat, &DatWk, sizeof(PROJECT_MACRO) );
}

/*****************************************************************************/
/*
// MODULE   : IPSSChgEndianPgMacro
// ABSTRACT : ページマクロのエンディアン変換
// FUNCTION : 
// NOTE     : none
// RETURN   : 
// CREATE   : 99-11-18 T.Shimizu
// UPDATE   : none
*/
void IPSSChgEndianPgMacro( PAGE_MACRO *pDat )
{
	ASSERT(pDat != NULL);

	short	i;
	short	j;
	PAGE_MACRO_END	DatWk;
	memcpy( &DatWk, pDat, sizeof(PAGE_MACRO) );
	IPSSChgEndian16( (short *)&DatWk.nBitFld1 );
	IPSSChgEndian32( (long *)&DatWk.ulCyclicTime );
	for( i=0 ; i<4 ; i++ ){
		for( j=0 ; j<2 ; j++ ){
			IPSSChgEndian32( (long *)&DatWk.data[i][j].ulByteSize );
		}
	}
	memcpy( pDat, &DatWk, sizeof(PAGE_MACRO) );
}

/*****************************************************************************/
/**
* 図形情報（PANEL_SHAPE）のエンディアン変換処理
* @param PANEL_SHAPE		*Pnl		I/O:図形構造体
* @return なし
* @note		NSV50:面取りサイズ追加
* @note		NSV62:矢印図形を追加
*/
void IPSSChgEndianShape( PANEL_SHAPE *Pnl )
{
	short i;
	short *pnPara = &Pnl->para.nFill;
	pnPara += 1;
	IPSSChgEndian16( (short *)&Pnl->wVersion );
	IPSSChgEndian16( (short *)&Pnl->para.wFgColor );
	IPSSChgEndian16( (short *)&Pnl->para.wBkColor );
	IPSSChgEndian16( (short *)&Pnl->para.nPenColor );
	IPSSChgEndian16( (short *)&Pnl->para.nFill );
	IPSSChgEndian16( (short *)pnPara );	/* PANEL_SHAPE_PARA - BitField */
	IPSSChgEndian16( (short *)&Pnl->para.nRCutSize );
	if( Pnl->para.wType == ACT_ALLOW ){	/* NSV62:矢印図形 */
		IPSSChgEndian16( (short *)&Pnl->shape_data.allow );
		for( i=0 ; i<6 ; i++ ){
			IPSSChgEndian16( (short *)&Pnl->shape_data.allow.pts[i].X );
			IPSSChgEndian16( (short *)&Pnl->shape_data.allow.pts[i].Y );
		}
	}else{	/* 直線、扇型、円弧、多角形、連続直線 */
		IPSSChgEndian16( (short *)&Pnl->shape_data.data.is_line );
		IPSSChgEndian16( (short *)&Pnl->shape_data.data.is_arc.box.Xmin );
		IPSSChgEndian16( (short *)&Pnl->shape_data.data.is_arc.box.Xmax );
		IPSSChgEndian16( (short *)&Pnl->shape_data.data.is_arc.box.Ymin );
		IPSSChgEndian16( (short *)&Pnl->shape_data.data.is_arc.box.Ymax );
		IPSSChgEndian16( (short *)&Pnl->shape_data.data.is_arc.bgn );
		IPSSChgEndian16( (short *)&Pnl->shape_data.data.is_arc.end );
		IPSSChgEndian16( (short *)&Pnl->shape_data.data.is_arc.no_pie );
		IPSSChgEndian16( (short *)&Pnl->shape_data.data.is_poly.num_pts );
		IPSSChgEndian16( (short *)&Pnl->shape_data.data.is_poly.bounds.Xmin );
		IPSSChgEndian16( (short *)&Pnl->shape_data.data.is_poly.bounds.Xmax );
		IPSSChgEndian16( (short *)&Pnl->shape_data.data.is_poly.bounds.Ymin );
		IPSSChgEndian16( (short *)&Pnl->shape_data.data.is_poly.bounds.Ymax );
	}
}

/*****************************************************************************/
/*
// MODULE   : IPSSChgEndianPnl
// ABSTRACT : 部品ヘッダーのエンディアン変換
// FUNCTION : 
// NOTE     : none
// RETURN   : 
// CREATE   : 99-09-20 T.Shimizu
// UPDATE   : none
*/
void IPSSChgEndianPnl( PANEL_DATA *Pnl )
{
	ASSERT(Pnl != NULL);

	PANEL_DATA_END		PnlWk;

	memcpy( &PnlWk, Pnl, sizeof(PANEL_DATA) );

	IPSSChgEndian16( (short *)&PnlWk.wType );
	IPSSChgEndian16( (short *)&PnlWk.wID );
	IPSSChgEndian16( &PnlWk.rBounds.Xmin );
	IPSSChgEndian16( &PnlWk.rBounds.Xmax );
	IPSSChgEndian16( &PnlWk.rBounds.Ymin );
	IPSSChgEndian16( &PnlWk.rBounds.Ymax );
	IPSSChgEndian16( (short *)&PnlWk.wKey );
	IPSSChgEndian16( &PnlWk.nBitFld1 );
	IPSSChgEndian16( (short *)&PnlWk.wFlickerIndex );
	IPSSChgEndian16( &PnlWk.nBitFld2 );
	IPSSChgEndian16( (short *)&PnlWk.wTableID );
	IPSSChgEndian16( &PnlWk.nBitFld3 );
#ifdef _UNICODE
	for( short i=0 ; i<MAX_PARTSDLL_NAME ; i++ ){
		IPSSChgEndian16( (short *)&PnlWk.szPartsName[i] );
	}
#endif
	IPSSChgEndian32( (long *)&PnlWk.ulSizeOfData );
	IPSSChgEndian16( &PnlWk.nVersion );

	memcpy( Pnl, &PnlWk, sizeof(PANEL_DATA) );
}

/*****************************************************************************/
/*
// MODULE   : IPSSChgEndianPag
// ABSTRACT : ページヘッダーのエンディアン変換
// FUNCTION : 
// NOTE     : none
// RETURN   : 
// CREATE   : 99-09-21 T.Shimizu
// UPDATE   : none
* @todo 1. 2006.01.16 [NSV660] ｼｰﾄ枚数32枚に拡張
*/
void IPSSChgEndianPag( PAGE_FILE_HEAD *Pag )
{
	short	i;
	short	nDispType;
	char	*pcwk;

	IPSSChgEndian32( (long *)&Pag->dwPageID );
	IPSSChgEndian16( (short *)&Pag->wPageVer );
	IPSSChgEndian32( (long *)&Pag->ulHeaderSize );
	IPSSChgEndian16( &Pag->nXScreen );
	IPSSChgEndian16( &Pag->nYScreen );
	IPSSChgEndian16( &Pag->nTotalAct );
	IPSSChgEndian16( &Pag->nTotalActInFrame );

	pcwk = (char *)&Pag->nPopupPos;
	pcwk -= 2;
	IPSSChgEndian16( (short *)pcwk );
	IPSSChgEndian16( &Pag->nPopupPos ); 		//  0:中央 1:左上 2:左下 3:右上 4:右下 5:任意
	IPSSChgEndian16( &Pag->nPopupX );			//  任意指定時のX座標
	IPSSChgEndian16( &Pag->nPopupY );			//  任意指定時のY座標

	IPSSChgEndian16( &Pag->nSheetOption );			//  todo 1. ｼｰﾄ適用状態（0:Ver6.5まで/1:Ver6.6以降) [NSV660]
	IPSSChgEndian32( (long *)&Pag->ulSheetAplly );	//  todo 1. ｼｰﾄ適用情報（32枚対応) [NSV660]
	for( i=0 ; i<3 ; i++ ){
		//IPSSChgEndian16( &Pag->nDummy1[i] );	//	(未使用 全0)  [NSV3 Porting]
	}
    IPSSChgEndian16( &Pag->nFrame );            //  フレーム動画の数 
	for( i=0 ; i<27 ; i++ ){
		IPSSChgEndian16( &Pag->sDummy2[i] );	//	拡張用(未使用 全0)
	}

#ifdef _UNICODE
	for( i=0 ; i<PAGE_COMMENT_SIZE ; i++ ){
		IPSSChgEndian16( (short *)&Pag->szComment[i] );
	}
	for( i=0 ; i<FILE_NAME_MAX ; i++ ){
		IPSSChgEndian16( (short *)&Pag->szDwgName[i] );
	}
#endif

	for( i=0 ; i<BLINK_NUM ; i++ ){
		IPSSChgEndianAdr( &Pag->pnlBlink[i].addressCtrlDisp );
		//IPSSChgEndian16(  (short *)&Pag->pnlBlink[i].wSpeed );  //[NSV3 Porting]
		IPSSChgEndian16(  (short *)&Pag->pnlBlink[i].wType );
	}
	IPSSChgEndian16( &Pag->nModify );
	IPSSChgEndian16( (short *)&Pag->wBackCol );
	IPSSChgEndian32( &Pag->lGridX );
	IPSSChgEndian32( &Pag->lGridY );
	IPSSChgEndian16( (short *)&Pag->nMasterEnable );

	/// todo 1. [NSV660] ｼｰﾄｵﾌﾟｼｮﾝにより不要なﾌﾗｸﾞ初期化しておく
#if 0	// β版ﾘﾘｰｽにつき以下の処理殺しておく
	if( !Pag->nSheetOption ) {
		Pag->ulSheetAplly=0;		// 念のため新ｼｰﾄ情報は初期化
	} else {
		Pag->nMasterEnable=0;		// 念のため旧ｼｰﾄ情報初期化
	}
#endif
	IPSSChgEndian16( (short *)&Pag->nWinSizeXmin );
	IPSSChgEndian16( (short *)&Pag->nWinSizeYmin );
	IPSSChgEndian16( (short *)&Pag->nWinSizeXmax );
	IPSSChgEndian16( (short *)&Pag->nWinSizeYmax );
	IPSSChgEndian16( (short *)&Pag->nWinType );

	nDispType = Pag->nAutoZoom<<7	  	|
				Pag->nFilePack<<6	  	|
				Pag->nDispTouchArea<<5	|
				Pag->nDispMode<<4	|
				Pag->nDispMaster<<3	|
				Pag->nGridType<<2	|
				Pag->nGridDisp<<1	|
				Pag->nGridEnable	;
	if ( Pag->nDispType & 0x0001 ) Pag->nGridEnable = 1;
	if ( Pag->nDispType & 0x0002 ) Pag->nGridDisp   = 1;
	if ( Pag->nDispType & 0x0004 ) Pag->nGridType   = 1;
	if ( Pag->nDispType & 0x0008 ) Pag->nDispMaster = 1;
	if ( Pag->nDispType & 0x0010 ) Pag->nDispMode   = 1;
	if ( Pag->nDispType & 0x0020 ) Pag->nDispTouchArea  = 1;
	if ( Pag->nDispType & 0x0040 ) Pag->nFilePack  = 1;
	if ( Pag->nDispType & 0x0080 ) Pag->nAutoZoom  = 1;
	Pag->nDispType = nDispType;
	// todo 1. [NSV6]ﾃﾞﾊﾞｲｽﾗｲﾌﾞﾗﾘﾌﾗｸﾞ変換処理追加
	Pag->nMonitorCycle=((Pag->xyz>>4)&0x0f);
	if( Pag->xyz & 0x0008 ) Pag->nDeviceLib=1;
	IPSSChgEndianPgMacro( &Pag->dMacro );
}
#if 0
/*****************************************************************************/
/*
// MODULE   : IPSSChgEndianPrj
// ABSTRACT : プロジェクト情報のエンディアン変換
// FUNCTION : 
// NOTE     : none
// RETURN   : 
// CREATE   : 99-09-21 T.Shimizu
// UPDATE   : none
*/
/**
 * @todo 1. 2004.08.25 [NSV6.1]YKK対応用ﾌﾟﾛｼﾞｪｸﾄﾄﾘｶﾞ情報用ﾌﾗｸﾞの変換追加
 * @todo 2. [NSV611]2004.10.27:ﾄﾘｶﾞ/値変化5→10個に変更
*/
void IPSSChgEndianPrj( PROJECT_FILE *Prj )
{
	short				i,j;
	PROJECT_MACRO_END	prj_macro;
	char				*pwk;

	TRACE0((" EndChange top lDefaultPopupSizeX = 0x%x\n",
			Prj->lDefaultPopupSizeX));

	IPSSChgEndian32( (long *)&Prj->dwProjectID );
	IPSSChgEndian16( (short *)&Prj->wProjectVer );
	IPSSChgEndian32( (long *)&Prj->ulHeaderSize );

#ifdef _UNICODE
	for( i=0 ; i<PROJECT_COMMENT_SIZE ; i++ ){
		IPSSChgEndian16( (short *)&Prj->szComment[i] );
	}
	for( i=0 ; i<PASSWORD_MAX ; i++ ){
		for( j=0 ; j<PASSWORD_LEN ;	j++ ){
			IPSSChgEndian16( (short *)&Prj->szPassword[i][j] );
		}
	}
#endif 

	/* ===== PANEL_SYSTEM ===== */
	IPSSChgEndian16( (short *)&Prj->pnlSystem.wRunWindow );
	IPSSChgEndian16( (short *)&Prj->pnlSystem.wLangNum );
	IPSSChgEndian16( (short *)&Prj->pnlSystem.wLogNum );
	IPSSChgEndian16( (short *)&Prj->pnlSystem.wLogFileNum );
#ifdef _UNICODE
	for( i=0 ; i<MAX_LANGUAGE ; i++ ){
		for( j=0 ; j<MAX_LANGUAGE_COMMENT ; j++ ){
			IPSSChgEndian16( (short *)&Prj->pnlSystem.szLangName[i][j] );
		}
	}
#endif
	IPSSChgEndian32( (long *)&Prj->pnlSystem.lCB );
	IPSSChgEndian32( (long *)&Prj->pnlSystem.lCW );
	IPSSChgEndian32( (long *)&Prj->pnlSystem.lCBMin );
	IPSSChgEndian32( (long *)&Prj->pnlSystem.lCBMax );
	IPSSChgEndian32( (long *)&Prj->pnlSystem.lCWMin );
	IPSSChgEndian32( (long *)&Prj->pnlSystem.lCWMax );
	IPSSChgEndian16( (short *)&Prj->pnlSystem.wVsmemInterval );
	IPSSChgEndian16( (short *)&Prj->pnlSystem.wCommInterval );
	IPSSChgEndian32( (long *)&Prj->pnlSystem.ulMsgCommTime );
	IPSSChgEndian32( (long *)&Prj->pnlSystem.ulMsgTrnsTime );
	IPSSChgEndian32( (long *)&Prj->pnlSystem.ulVsmemRetry );
	IPSSChgEndian32( (long *)&Prj->pnlSystem.rectWindow.left );
	IPSSChgEndian32( (long *)&Prj->pnlSystem.rectWindow.top );
	IPSSChgEndian32( (long *)&Prj->pnlSystem.rectWindow.right );
	IPSSChgEndian32( (long *)&Prj->pnlSystem.rectWindow.bottom );
	IPSSChgEndian16( (short *)&Prj->pnlSystem.wStartScreen );
	IPSSChgEndian16( (short *)&Prj->pnlSystem.wAlarmRecord );
	IPSSChgEndian16( (short *)&Prj->pnlSystem.wEventRecord );
	IPSSChgEndian16( (short *)&Prj->pnlSystem.wAlarmFiles );
	IPSSChgEndian16( (short *)&Prj->pnlSystem.wOpeLogRecord );
	IPSSChgEndian16( (short *)&Prj->pnlSystem.wOpeLogFiles );
	IPSSChgEndian16( (short *)&Prj->pnlSystem.wErrLogRecord );
	IPSSChgEndian16( (short *)&Prj->pnlSystem.wErrLogFiles );
	/* ===== LOCAL_DEVICE_LIST ===== */
	for( i=0 ; i<CM_MAX ; i++ ){
		IPSSChgEndian16( &Prj->localDevice[i].sCmID );
#ifdef _UNICODE
		for( j=0 ; j<FILE_NAME_MAX ; j++ ){
			IPSSChgEndian16( (short *)&Prj->localDevice[i].szCMDLL[j] );
		}
#endif
	}

	/* ===== Version2 ===== */
	IPSSChgEndian16( &Prj->nSystemValueValid );
	for( i=0 ; i<MAX_SYSTEM_CB*2 ; i++ ){
		IPSSChgEndian16( &Prj->nSystemCW[i] );

	}

	/* --- PANEL_USER_PROJECT（OS-9版ではDLL使用不可の為無し） --- */

	IPSSChgEndian16( &Prj->nMouseHide );

	/* --- ビットフィールド情報はビルダ用なので変換無し --- */
	/* --- 部品重なりチェックのために必要 2000.11.27    --- */
	pwk = (char *)&Prj->cDefaultColors[0];
	pwk += 32;
	IPSSChgEndian16( (short *)pwk );

	IPSSChgEndian32( &Prj->lDefaultSizeX );
	IPSSChgEndian32( &Prj->lDefaultSizeY );
#ifdef _UNICODE
	for( i=0 ; i<260 ; i++ ){
		IPSSChgEndian16( (short *)&Prj->szExeNameTextEditor[i] );
		IPSSChgEndian16( (short *)&Prj->szExeNameImageEditor[i] );
	}
#endif
	IPSSChgEndian32( (long *)&Prj->nNowLang );
	IPSSChgEndian16( &Prj->nDefaultBGColor );
	IPSSChgEndian16( &Prj->sSetSelect );
	for( i=0 ; i<PAGE_MAX_IN_PROJECT_V2/*PAGE_MAX_IN_PROJECT*/ ; i++ ){
		IPSSChgEndian16( &Prj->sSelect[i] );
	}

	IPSSChgEndianAdr( &Prj->addressDef[0] );
	IPSSChgEndianAdr( &Prj->addressDef[1] );

	IPSSChgEndian32( (long *)&Prj->lDefaultPopupSizeX );
	IPSSChgEndian32( (long *)&Prj->lDefaultPopupSizeY );
	for( i=0 ; i<128 ; i++ ){
		IPSSChgEndian32( (long *)&Prj->ulPopupAttr[i] );
	}
	IPSSChgEndian32( (long *)&Prj->lPageMax );
	for( i=0 ; i<16 ; i++ ){
		IPSSChgEndian32( (long *)&Prj->ulMacroDevSize[i] );
	}
	for( i=0 ; i<3744 ; i++ ){ /* 3744 = 4000 - PAGE_MAX_IN_PROJECT_V2 */
		IPSSChgEndian16( &Prj->sSheetSelect[i] );
	}
	IPSSChgEndian16( (short *)&Prj->wPartsMax );
	IPSSChgEndian16( (short *)&Prj->wAllPartsMax );
	IPSSChgEndian16( (short *)&Prj->nLogMax );
	IPSSChgEndian16( (short *)&Prj->nScreenSaveType );
	IPSSChgEndian16( (short *)&Prj->nSumCheckType );
	IPSSChgEndian32( (long *)&Prj->dwBldMajorVersion );
	IPSSChgEndian32( (long *)&Prj->dwBldMinorVersion );


	for( i=0 ; i<CM_MAX ; i++ ){
		IPSSChgEndian16( &Prj->sCmID[i] );
	}

	/* ===== PANEL_UNIT ===== */
	for( i=0 ; i<UNIT_NUM ; i++ ){
		IPSSChgEndian16( (short *)&Prj->unitData[i].wId );
#ifdef _UNICODE
		for( j=0 ; j<UNIT_LEN ; j++ ){
			IPSSChgEndian16( (short *)&Prj->unitData[i].szUniName[j] );
		}
#endif
		IPSSChgEndianAdr( (ADDRESS_NUM *)&Prj->unitData[i].numProp );
		IPSSChgEndianAdr( (ADDRESS_NUM *)&Prj->unitData[i].numOfst );
	}

	/* --- NetPC名は現在未使用 --- */

	IPSSChgEndian16( &Prj->nDataNormal );
	IPSSChgEndian16( &Prj->nDataUser );
	IPSSChgEndian16( &Prj->nModify );
	IPSSChgEndian16( (short *)&Prj->wMaxPage );
	IPSSChgEndian16( (short *)&Prj->wStrType );
	IPSSChgEndian32( (long *)&Prj->ulMaxDll );
	IPSSChgEndian32( (long *)&Prj->ulMaxActInDll );
	IPSSChgEndian16( (short *)&Prj->wMaxAct );
	IPSSChgEndianPjMacro( &Prj->dMacro );

	/// todo 1. [NSV6.1] OEM情報にあるﾌﾟﾛｼﾞｪｸﾄﾄﾘｶﾞ関連のﾃﾞｰﾀをｴﾝﾃﾞｨｱﾝ変換する
	PPROJECT_TRIGER_INFO pProjTrigerInfo;
	PROJECT_TRIGER_INFO	 stProjInfo;
	pProjTrigerInfo = &stProjInfo;
	cpy_PROJECT_TRIGER_INFO(pProjTrigerInfo, (void *)&Prj->cOemPara[3068] );

	IPSSChgEndian16( (short *)&pProjTrigerInfo->nTiming );
 	for(i=0;i<5;i++){
 		IPSSChgEndianAdr( &pProjTrigerInfo->addrTrigger[i] );
		IPSSChgEndianAdr( &pProjTrigerInfo->addrValueChage[i] );
		IPSSChgEndian16( (short *)&pProjTrigerInfo->nDataType[i] );
		IPSSChgEndianAdr( &pProjTrigerInfo->addrCompValue[i] );
		for( j=0 ; j<2 ; j++ ){
			IPSSChgEndian32( (long *)&pProjTrigerInfo->dataTrigger[i][j].ulByteSize );
			IPSSChgEndian32( (long *)&pProjTrigerInfo->dataValueChange[i][j].ulByteSize );
			IPSSChgEndian32( (long *)&pProjTrigerInfo->dataValueSame[i][j].ulByteSize );
			IPSSChgEndian32( (long *)&pProjTrigerInfo->dataValueUp[i][j].ulByteSize );
			IPSSChgEndian32( (long *)&pProjTrigerInfo->dataValueDown[i][j].ulByteSize );
		}
	}
	memcpy( (void*)Prj->pProjTriggerInfo, (void *)pProjTrigerInfo, sizeof( PROJECT_TRIGER_INFO ) );

	/// todo 2. [NSV611]追加分(5個)のﾌﾟﾛｼﾞｪｸﾄﾏｸﾛ情報変換
	cpy_PROJECT_TRIGER_INFO(pProjTrigerInfo, (void *)&Prj->ProjTrigerInfo2 );

	IPSSChgEndian16( (short *)&pProjTrigerInfo->nTiming );
 	for(i=0;i<5;i++){
 		IPSSChgEndianAdr( &pProjTrigerInfo->addrTrigger[i] );
		IPSSChgEndianAdr( &pProjTrigerInfo->addrValueChage[i] );
		IPSSChgEndian16( (short *)&pProjTrigerInfo->nDataType[i] );
		IPSSChgEndianAdr( &pProjTrigerInfo->addrCompValue[i] );
		for( j=0 ; j<2 ; j++ ){
			IPSSChgEndian32( (long *)&pProjTrigerInfo->dataTrigger[i][j].ulByteSize );
			IPSSChgEndian32( (long *)&pProjTrigerInfo->dataValueChange[i][j].ulByteSize );
			IPSSChgEndian32( (long *)&pProjTrigerInfo->dataValueSame[i][j].ulByteSize );
			IPSSChgEndian32( (long *)&pProjTrigerInfo->dataValueUp[i][j].ulByteSize );
			IPSSChgEndian32( (long *)&pProjTrigerInfo->dataValueDown[i][j].ulByteSize );
		}
	}
	PPROJECT_TRIGER_INFO pProjTrigerInfo2;
	pProjTrigerInfo2 = ( PPROJECT_TRIGER_INFO )Prj->pProjTriggerInfo;
	pProjTrigerInfo2 = pProjTrigerInfo2+1;
	memcpy( (void*)pProjTrigerInfo2, (void *)pProjTrigerInfo, sizeof( PROJECT_TRIGER_INFO ) );

	TRACE0(("Project EndChange Finish !\n"));
}
#endif
/*****************************************************************************/
/*
// MODULE   : IPSSChgEndianCap1
// ABSTRACT : PANEL_CAPTION1構造体のエンディアン変換
// FUNCTION : 
// NOTE     : none
// RETURN   : 
// CREATE   : 99-09-21 T.Shimizu
// UPDATE   : none
*/
void IPSSChgEndianCap1( PANEL_CAPTION1 *Cap1 )
{
	ASSERT(Cap1 != NULL);

	short					i;
	PANEL_CAPTION1_END		CapWk;
	
	memcpy( &CapWk, Cap1, sizeof(PANEL_CAPTION1) );
	
	IPSSChgEndian16( (short *)&CapWk.nStrlen );
	IPSSChgEndian16( (short *)&CapWk.nBitFld1 );
	IPSSChgEndian16( (short *)&CapWk.nBitFld2 );
#ifdef _UNICODE
	for( i=0 ; i<FONT_NAME_LENGTH ; i++ ){
		IPSSChgEndian16( (short *)&CapWk.font.szFontName[i] );
	}
#endif
	IPSSChgEndian16( (short *)&CapWk.font.nFontPoint );
	IPSSChgEndian16( (short *)&CapWk.font.wFontStyle );

	memcpy( Cap1, &CapWk, sizeof(PANEL_CAPTION1) );
}

/*****************************************************************************/
/*
// MODULE   : IPSSChgEndianCap2
// ABSTRACT : PANEL_CAPTION2構造体のエンディアン変換
// FUNCTION : 
// NOTE     : none
// RETURN   : 
// CREATE   : 99-09-27 T.Shimizu
// UPDATE   : none
*/
void IPSSChgEndianCap2( PANEL_CAPTION2 *Cap2 )
{
	ASSERT(Cap2 != NULL);

	short					i;
	PANEL_CAPTION2_END		CapWk;
	
	memcpy( &CapWk, Cap2, sizeof(PANEL_CAPTION2) );
	
	IPSSChgEndian16( (short *)&CapWk.nBitFld1 );
	IPSSChgEndian16( (short *)&CapWk.nBitFld2 );
#ifdef _UNICODE
	for( i=0 ; i<FONT_NAME_LENGTH ; i++ ){
		IPSSChgEndian16( (short *)&CapWk.font.szFontName[i] );
	}
#endif
	IPSSChgEndian16( (short *)&CapWk.font.nFontPoint );
	IPSSChgEndian16( (short *)&CapWk.font.wFontStyle );

	memcpy( Cap2, &CapWk, sizeof(PANEL_CAPTION2) );
}

/*****************************************************************************/
/*
// MODULE   : IPSSChgEndianCap3
// ABSTRACT : PANEL_CAPTION3構造体のエンディアン変換
// FUNCTION : 
// NOTE     : none
// RETURN   : 
// CREATE   : 99-09-27 T.Shimizu
// UPDATE   : none
*/
void IPSSChgEndianCap3( PANEL_CAPTION3 *Cap3 )
{
	ASSERT(Cap3 != NULL);

	short					i;
	PANEL_CAPTION3_END		CapWk;
	
	memcpy( &CapWk, Cap3, sizeof(PANEL_CAPTION3) );
	
	IPSSChgEndian16( (short *)&CapWk.nFormatType );
	IPSSChgEndian16( (short *)&CapWk.nBitFld1 );
	IPSSChgEndian16( (short *)&CapWk.nBitFld2 );
#ifdef _UNICODE
	for( i=0 ; i<FONT_NAME_LENGTH ; i++ ){
		IPSSChgEndian16( (short *)&CapWk.font.szFontName[i] );
	}
#endif
	IPSSChgEndian16( (short *)&CapWk.font.nFontPoint );
	IPSSChgEndian16( (short *)&CapWk.font.wFontStyle );

	memcpy( Cap3, &CapWk, sizeof(PANEL_CAPTION3) );
}

/*****************************************************************************/
/*
// MODULE   : IPSSChgEndianCap4
// ABSTRACT : PANEL_CAPTION4構造体のエンディアン変換
// FUNCTION : 
// NOTE     : none
// RETURN   : 
// CREATE   : 99-09-27 T.Shimizu
// UPDATE   : none
*/
void IPSSChgEndianCap4( PANEL_CAPTION4 *Cap4 )
{
	ASSERT(Cap4 != NULL);

	short					i;
	PANEL_CAPTION4_END		CapWk;
	
	memcpy( &CapWk, Cap4, sizeof(PANEL_CAPTION4) );
	
	IPSSChgEndianAdr( (ADDRESS_NUM *)&CapWk.addressList );
	IPSSChgEndian16( (short *)&CapWk.nBitFld1 );
	IPSSChgEndian16( (short *)&CapWk.nBitFld2 );
#ifdef _UNICODE
	for( i=0 ; i<FONT_NAME_LENGTH ; i++ ){
		IPSSChgEndian16( (short *)&CapWk.font.szFontName[i] );
	}
#endif
	IPSSChgEndian16( (short *)&CapWk.font.nFontPoint );
	IPSSChgEndian16( (short *)&CapWk.font.wFontStyle );

	memcpy( Cap4, &CapWk, sizeof(PANEL_CAPTION4) );
}

/*****************************************************************************/
/*
// MODULE   : IPSSChgEndianCap5
// ABSTRACT : PANEL_CAPTION5構造体のエンディアン変換
// FUNCTION : 
// NOTE     : none
// RETURN   : 
// CREATE   : 99-09-27 T.Shimizu
// UPDATE   : none
*/
void IPSSChgEndianCap5( PANEL_CAPTION5 *Cap5 )
{
	ASSERT(Cap5 != NULL);

	short					i;
	PANEL_CAPTION5_END		CapWk;
	
	memcpy( &CapWk, Cap5, sizeof(PANEL_CAPTION5) );
	
	IPSSChgEndianAdr( &CapWk.addressData );
	IPSSChgEndian16( (short *)&CapWk.nBitFld1 );
	IPSSChgEndian16( (short *)&CapWk.nBitFld2 );
#ifdef _UNICODE
	for( i=0 ; i<FONT_NAME_LENGTH ; i++ ){
		IPSSChgEndian16( (short *)&CapWk.font.szFontName[i] );
	}
#endif
	IPSSChgEndian16( (short *)&CapWk.font.nFontPoint );
	IPSSChgEndian16( (short *)&CapWk.font.wFontStyle );

	memcpy( Cap5, &CapWk, sizeof(PANEL_CAPTION5) );
}
