// ============================================================================
// @(h) EndChg.cpp

/*	
//	INTAPANEL エンディアン変換
*/	

/* XXX */

#include "IPSSCommonInclude.h"
#include "Omron_OEM.h"
#include "EndChg.h"

#include "StructOpeLog.h"/*[NSV720]操作ログ強化 2008.3.4*/

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/*****************************************************************************/
/*
// MODULE   : IPSSChgEndian64
// ABSTRACT : 64ビット変数のエンディアン変換
// FUNCTION : 
// NOTE     : none
// RETURN   : 
// CREATE   : 00-03-13 Nakata
// UPDATE   : 2009-01-06 TAKAHASHI Daisuke SH-4の場合はエンディアン変換命令を使って高速に処理する
*/
void IPSSChgEndian64( double *Num )
{
	ASSERT(Num != NULL);

	u_int32* ptr = reinterpret_cast<u_int32*>(Num);

#if defined (_MPFSH4)
	_asm("
		mov.l	%0,%2
		mov.l	%1,%3
		swap.b	%2,%2
		swap.w	%2,%2
		swap.b	%2,%2
		mov.l	%2,%1
		swap.b	%3,%3
		swap.w	%3,%3
		swap.b	%3,%3
		mov.l	%3,%0
		",
		__obj_assign(*ptr),
		__obj_assign(*(ptr+1)),
		__reg_gen(),
		__reg_gen()
	);
#else
#ifdef CPU_BIGEND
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
#endif
#endif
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
#if defined (_MPFSH4)
	_asm("
		mov.l	%0,%1
		swap.b	%1,%1
		swap.w	%1,%1
		swap.b	%1,%1
		mov.l	%1,%0
		",
		__obj_assign(*Num),
		__reg_gen()
	);
#else
#ifdef CPU_BIGEND
	*Num = SWAPLONG( *Num );
#endif
#endif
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
#if defined (_MPFSH4)
	_asm("
		mov.w	%0,%1
		swap.b	%1,%1
		mov.w	%1,%0
		",
		__obj_assign(*Num),
		__reg_gen()
	);
#else
#ifdef CPU_BIGEND
	*Num = SWAPWORD( *Num );
#endif
#endif
}



void IPSSChgEndianUnicodeString ( unsigned short *wstr, unsigned short max_char_num )
{
	while ( max_char_num-- && *wstr ) {
		IPSSChgEndian16((short*)wstr);
		++wstr;
	}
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
	case TYPE_SB    :
	case TYPE_SW    :
		IPSSChgEndian32( &Adr->data.lData );
		break;
	case TYPE_LOCAL  :
	case TYPE_LOCALL :
	case TYPE_LOCALLL:
		memcpy( &loDev, &Adr->data.localdevDev, sizeof(LOCAL_DEVICE) );
		IPSSChgEndian16( &loDev.nBitFld1 );
		IPSSChgEndian16( (short *)&loDev.wNetwork );
		IPSSChgEndian16( (short *)&loDev.wStation );
		IPSSChgEndian32( &loDev.lAddress );
		memcpy( &Adr->data.localdevDev, &loDev, sizeof(LOCAL_DEVICE) );
		break;
	case TYPE_TAGDEVICE:
	case TYPE_TAGDEVICE_BOOL:
	case TYPE_TAGDEVICE_BYTE:
	case TYPE_TAGDEVICE_WORD:
	case TYPE_TAGDEVICE_LONG:
	case TYPE_TAGDEVICE_LONGLONG:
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
			IPSSChgEndianUnicodeString((unsigned short*)szFileName,FILE_NAME_MAX);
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
		IPSSChgEndianUnicodeString((unsigned short*)TblWk.szLibName,BUTTON_LIBNAME_LENGTH);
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
	IPSSChgEndianUnicodeString((unsigned short*)PnlWk.szPartsName,MAX_PARTSDLL_NAME);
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
* @todo 2. 2008.08.21 [NSV810] PPAGE_FILE_HEAD_OPTION_RUN追加に伴いsDummy2の配列数変更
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
	IPSSChgEndian16( &Pag->nDummy1 );

    IPSSChgEndian16( &Pag->nFrame );            //  フレーム動画の数 

	// todo 2. [NSV810] sDummyの数をsizeofに変更
	// ここではsDummyの型がshortなので問題ないが、通常エンディアン変換時はsizeofを使わないこと。
	for( i=0 ; i < sizeof( Pag->sDummy2 )/2 ; i++ ){
		IPSSChgEndian16( &Pag->sDummy2[i] );	//	拡張用(未使用 全0)
	}

#ifdef _UNICODE
	IPSSChgEndianUnicodeString((unsigned short*)Pag->szComment,PAGE_COMMENT_SIZE);
	IPSSChgEndianUnicodeString((unsigned short*)Pag->szDwgName,FILE_NAME_MAX);
#endif

/* 

    WORD wSpeed;                        //  フリッカ速度(０～９) 
	WORD	wType;	                    // フリッカタイプ 0:1ﾄﾞｯﾄ 1:3ﾄﾞｯﾄ 2:5ﾄﾞｯﾄ3:全体 4:全体（枠除く）
		=> 
	unsigned short	wFlickerType:4;		// フリッカタイプ
										// 0:表示色と反転色を交互に表示
										// 1:表示／非表示を交互に表示
										// 2:指定色を表示
	unsigned short	nDispType:2;		// 0:部品全体	1:銘板
	unsigned short	nLabelColor:1;   	// 文字色指定	0:指定無し 1:指定有り
	unsigned short	nBackColor:1;  	    // 背景色指定	0:指定無し 1:指定有り
	unsigned short	nLineColor:1;	    // 線色指定		0:無し     1:有り
	unsigned short	xxx:3;	            // 予約
	unsigned short	wSpeed:4;           // フリッカ速度(0=200ms～9=2000ms)
	WORD	wType;	                    // フリッカタイプ 0:1ﾄﾞｯﾄ 1:3ﾄﾞｯﾄ 2:5ﾄﾞｯﾄ3:全体 4:全体（枠除く）

*/
	for( i=0 ; i<BLINK_NUM ; i++ ){
		IPSSChgEndianAdr( &Pag->pnlBlink[i].addressCtrlDisp );
		char* pwk = (char*)&Pag->pnlBlink[i].wType;
		pwk -= 2;
		IPSSChgEndian16(  (short *)pwk );
		IPSSChgEndian16(  (short *)&Pag->pnlBlink[i].wType );
	}
	IPSSChgEndian16( &Pag->nModify );
	IPSSChgEndian16( (short *)&Pag->wBackCol );
	IPSSChgEndian32( &Pag->lGridX );
	IPSSChgEndian32( &Pag->lGridY );
	IPSSChgEndian16( (short *)&Pag->nMasterEnable );

	/// todo 1. [NSV660] ｼｰﾄｵﾌﾟｼｮﾝにより不要なﾌﾗｸﾞ初期化しておく
	if( Pag->nSheetOption<=0  ) {
		Pag->nSheetOption=0;
		Pag->ulSheetAplly=0;		// 念のため新ｼｰﾄ情報は初期化
	} else {
		Pag->nMasterEnable=0;		// 念のため旧ｼｰﾄ情報初期化
	}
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
	IPSSChgEndianUnicodeString((unsigned short*)Prj->szComment,PROJECT_COMMENT_SIZE);
	for( i=0 ; i<PASSWORD_MAX ; i++ ){
		IPSSChgEndianUnicodeString((unsigned short*)(Prj->szPassword[i]),PASSWORD_LEN);
	}
#endif 

	/* ===== PANEL_SYSTEM ===== */
	IPSSChgEndian16( (short *)&Prj->pnlSystem.wRunWindow );
	IPSSChgEndian16( (short *)&Prj->pnlSystem.wLangNum );
	IPSSChgEndian16( (short *)&Prj->pnlSystem.wLogNum );
	IPSSChgEndian16( (short *)&Prj->pnlSystem.wLogFileNum );
#ifdef _UNICODE
	for( i=0 ; i<MAX_LANGUAGE ; i++ ){
		IPSSChgEndianUnicodeString((unsigned short*)(Prj->pnlSystem.szLangName[i]),MAX_LANGUAGE_COMMENT);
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
		IPSSChgEndianUnicodeString((unsigned short*)(Prj->localDevice[i].szCMDLL),FILE_NAME_MAX);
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
	IPSSChgEndianUnicodeString((unsigned short*)Prj->szExeNameTextEditor,260);
	IPSSChgEndianUnicodeString((unsigned short*)Prj->szExeNameImageEditor,260);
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
	{long* p = (long*)&Prj->ulPopupAttr[0];
	for( i=0 ; i<128 ; ++i,++p ){
		IPSSChgEndian32(p);
	}}
	IPSSChgEndian32( (long *)&Prj->lPageMax );
	for( i=0 ; i<16 ; i++ ){
		IPSSChgEndian32( (long *)&Prj->ulMacroDevSize[i] );
	}
	
	{short* p = (short*)&Prj->sSheetSelect[0];
	for( i=0 ; i<3744 ; ++i,++p ){ /* 3744 = 4000 - PAGE_MAX_IN_PROJECT_V2 */
		IPSSChgEndian16(p);
	}}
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
		IPSSChgEndianUnicodeString((unsigned short*)Prj->unitData[i].szUniName,UNIT_LEN);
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

	// [NSV820] パスワードキーボード改善
	WORD wPrjVer = 0;
	memcpy( (void*)&wPrjVer, (void *)&Prj->cOemPara[2806], sizeof( WORD ) );	//バージョン情報を取り出します。OEM_NSD_VER2を使わないのは、他の処理と合わせているためです。
	IPSSChgEndian16((short*)&wPrjVer);	// リトルエンディアンなのでビッグに直します。
	TRACE2(("ENDCHG:wProjectVer=%X\n", wPrjVer ));
	if ( wPrjVer >= 0x820 ){
		IPSSChgEndian16( (short*)&Prj->PnlCommonProject.PopFlag.wd );

		for( i = 0; i < PASSWORD_MAX; i++ ){
			IPSSChgEndian16( (short*)&Prj->PnlCommonProject.nPasswordPopupPage[i] );
			TRACE5(("PnlCommonProject.nPasswordPopupPage[%d]:[OFS=%X]%04X\n"
				, i
				, (LONG)&Prj->PnlCommonProject.nPasswordPopupPage[i] - (LONG)Prj
				, Prj->PnlCommonProject.nPasswordPopupPage[i] ));
		}
	}else{
		// V8.20より古いプロジェクトではパスワードキーボードのUSERPOP代替設定を無効化しておく
		Prj->PnlCommonProject.PopFlag.wd = 0;
	}

	TRACE0(("Project EndChange Finish !\n"));
}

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
	IPSSChgEndianUnicodeString ( CapWk.font.szFontName, FONT_NAME_LENGTH );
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
	IPSSChgEndianUnicodeString ( CapWk.font.szFontName, FONT_NAME_LENGTH );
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
	IPSSChgEndianUnicodeString ( CapWk.font.szFontName, FONT_NAME_LENGTH );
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
	IPSSChgEndianUnicodeString ( CapWk.font.szFontName, FONT_NAME_LENGTH );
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
	IPSSChgEndianUnicodeString ( CapWk.font.szFontName, FONT_NAME_LENGTH );
#endif
	IPSSChgEndian16( (short *)&CapWk.font.nFontPoint );
	IPSSChgEndian16( (short *)&CapWk.font.wFontStyle );

	memcpy( Cap5, &CapWk, sizeof(PANEL_CAPTION5) );
}

/*****************************************************************************/
/*
// MODULE   : IPSSChgEndianPageOption
// ABSTRACT : ページヘッダーのPAGE_FILE_HEAD_OPTIONエンディアン変換
// FUNCTION : 
// NOTE     : none
// RETURN   : 
// CREATE   : 07-01-08 zzl
// UPDATE   : none
* @todo 1. 2008/07/15 [NSV810]NS15ﾌｧﾝｸｼｮﾝｷｰのｴﾝﾃﾞｨｱﾝ変換追加
*/
void IPSSChgEndianPageOption(  PAGE_FILE_HEAD_OPTION *Pag )
{
	short	i;
	PAGE_FILE_HEAD_OPTION_END	PagWk = {0};

	memcpy( &PagWk, Pag, sizeof(PAGE_FILE_HEAD_OPTION) );

	IPSSChgEndian16( (short *)&PagWk.wStructSize );

	for( i=0 ; i<BLINK_NUM ; i++ ){
		IPSSChgEndian16((short *)&PagWk.pnlBlinkColor[i].wBackColorParts);
		IPSSChgEndian16((short *)&PagWk.pnlBlinkColor[i].wLabelColorParts);
		IPSSChgEndian16((short *)&PagWk.pnlBlinkColor[i].wLineColorShape);
	}
	IPSSChgEndian16((short*)&PagWk.nBitFld1);
	IPSSChgEndian16( (short *)&PagWk.wContentsNum );
	IPSSChgEndian16( (short *)&PagWk.wAlarmContents );
	IPSSChgEndianAdr( &PagWk.addrContents );
	IPSSChgEndianAdr( &PagWk.addrControl );

	/// todo 1. [NSV810]NS15用ﾌｧﾝｸｼｮﾝｷｰのｴﾝﾃﾞｨｱﾝ変換
	IPSSChgEndianAdr( &PagWk.addrFunctionKeyF1 );
	IPSSChgEndianAdr( &PagWk.addrFunctionKeyF2 );
	IPSSChgEndianAdr( &PagWk.addrFunctionKeyF3 );

	IPSSChgEndian16( (short *)&PagWk.wOrderNum );
	
	memcpy( Pag, &PagWk, sizeof(PAGE_FILE_HEAD_OPTION) );

}

// MODULE   : chg_PANEL_OPELOG_HEAD
// ABSTRACT : 操作ログヘッダエンディアン変換
// FUNCTION : I/O : pBuf  PANEL_OPELOG_HEADのポインタ
// NOTE     : 
// RETURN   : none
// CREATE   : 08-03-03
// UPDATE   : none
void chg_PANEL_OPELOG_HEAD( void *pBuf )
{
	PANEL_OPELOG_HEAD BufWk;
	int i = 0;

	memcpy( &BufWk, pBuf, sizeof( PANEL_OPELOG_HEAD ) );
	IPSSChgEndian16( ( short* )&BufWk.wVersion );
	IPSSChgEndian16( ( short* )&BufWk.wRegistNum );
	IPSSChgEndian16( ( short* )&BufWk.wSwitchCount );
	memcpy( pBuf, &BufWk, sizeof( PANEL_OPELOG_HEAD ) );

	return;
}

// MODULE   : chg_PANEL_OPELOG_MESSAGE
// ABSTRACT : 操作ログメッセージエンディアン変換
// FUNCTION : I/O : pBuf  PANEL_OPELOG_MESSAGEのポインタ
// NOTE     : 
// RETURN   : none
// CREATE   : 08-03-03
// UPDATE   : none
void chg_PANEL_OPELOG_MESSAGE( void *pBuf )
{
	PANEL_OPELOG_MESSAGE BufWk;
	int i = 0;

	memcpy( &BufWk, pBuf, OPELOG_MESSAGE_STRUCT_LEN );
	IPSSChgEndian16( ( short* )&BufWk.wMessageId );
	IPSSChgEndian16( ( short* )((char*)&BufWk.wMessageId + sizeof(short)) );
	IPSSChgEndian16( ( short* )&BufWk.nOpelogMsgTxtIndex );
	/*2008.3.7 サイズが違うのでエンディアン変換はしない*/
	//IPSSChgEndianAdr( (ADDRESS_NUM*)&BufWk.address );
	memcpy( pBuf, &BufWk, OPELOG_MESSAGE_STRUCT_LEN );

	return;
}

// MODULE   : chg_PANEL_OPELOG_STRING
// ABSTRACT : 操作ログメッセージ文字列エンディアン変換
// FUNCTION : I/O : pBuf  操作ログメッセージ文字列のポインタ
// NOTE     : 
// RETURN   : none
// CREATE   : 08-03-03
// UPDATE   : none
void chg_PANEL_OPELOG_STRING( void *pBuf )
{
	TCHAR BufWk[OPELOG_MESSAGE_LEN];
	int i = 0;

	memcpy( &BufWk, pBuf, OPELOG_MESSAGE_LEN );
#ifdef _UNICODE
	IPSSChgEndianUnicodeString ( BufWk, OPELOG_MESSAGE_LEN/2 );
#endif
	memcpy( pBuf, &BufWk, OPELOG_MESSAGE_LEN );

	return;
}


/**
 * 重なり情報のエンディアン変換を行う関数です
 * @param void *pBuf \n
 *         I/O: PANEL_OVERLAP_PARTS構造体のポインタ
 * @return void none
 * @see		
 * @note	2008.07.15 [NSV810] NS15 性能改善 新規作成
 */
void IPSSChgEndianOverLapParts( void *pBuf )
{
	int i = 0;
	const WORD 			InfoStartPos = 3;			// 重なり描画情報インデックスのワード単位での先頭位置
	PANEL_OVERLAP_PARTS	stOverLapParts={0};
	WORD				*pOnOverlapArrayNo=NULL;
	WORD				*pUnderOverlapArrayNo=NULL;
	
	memcpy( &stOverLapParts, pBuf, ( sizeof( WORD ) * InfoStartPos ) );
	
	IPSSChgEndian16( (short *)&stOverLapParts.wOnOverlapNum );	// 自部品上に重なりがある部品の個数(0-3000)
	IPSSChgEndian16( (short *)&stOverLapParts.wUnderOverlapNum );// 自部品下に重なりがある部品の個数(0-3000)
		
	// 自部品上に重なりがある部品Ｚｵｰﾀﾞ情報ポインタ先頭に
	pOnOverlapArrayNo = ( WORD* )( ( BYTE* )( pBuf )+( sizeof( WORD ) * InfoStartPos ) ); 
	for( i = 0; i < stOverLapParts.wOnOverlapNum; i++ ){
		IPSSChgEndian16( ( short* )&pOnOverlapArrayNo[i] );
	}

	// 自部品下に重なりがある部品Ｚｵｰﾀﾞ情報ポインタ先頭に
	pUnderOverlapArrayNo = &pOnOverlapArrayNo[stOverLapParts.wOnOverlapNum];
	for( i = 0; i < stOverLapParts.wUnderOverlapNum; i++ ){
		IPSSChgEndian16( (short *)&pUnderOverlapArrayNo[i] );
	}
	
	memcpy( pBuf, &stOverLapParts, (sizeof(WORD)*InfoStartPos ) );
	
	if( stOverLapParts.wOnOverlapNum + stOverLapParts.wUnderOverlapNum > 0 ){
		// 重なり描画情報の先頭ポインタ
		pOnOverlapArrayNo = ( WORD* )( ( BYTE* )( pBuf )+( sizeof( WORD ) * InfoStartPos ) );
		memcpy( ( BYTE* )( pBuf ) + ( sizeof( WORD ) * InfoStartPos ), pOnOverlapArrayNo, 
		(sizeof(WORD)*stOverLapParts.wOnOverlapNum+sizeof(WORD)*stOverLapParts.wUnderOverlapNum) );
	}
	return;
}

/**
 * PAGE_FILE_PARTS構造体のエンディアン変換を行う関数です
 * @param void *pBuf \n
 *         I/O: PAGE_FILE_PARTS構造体のポインタ
 * @param WORD nNum \n
 *         I: 画面上に設定されている部品数
 * @return void none
 * @see		
 * @note	2008.07.24 [NSV810] NS15 性能改善 新規作成
 */
void IPSSChgEndianPageFileParts( void *pBuf, WORD nNum )
{
	//PAGE_FILE_PARTS_END, PAGE_FILE_PARTS_END の両構造体のサイズが同じであり、
	//下のforループ内のmemcpyで全てのメモリエリアが正しいデータで上書きされる。
	//従って、確保したエリアをゼロクリアするcallocは無駄。mallocで十分
	// PAGE_FILE_PARTS_END *const pPagePartsEndian = ( PPAGE_FILE_PARTS_END )calloc( nNum, sizeof( PAGE_FILE_PARTS_END ) );
	PAGE_FILE_PARTS_END *const pPagePartsEndian = ( PPAGE_FILE_PARTS_END )malloc( nNum * sizeof( PAGE_FILE_PARTS_END ) );
	assert(sizeof(PAGE_FILE_PARTS_END)==sizeof(PAGE_FILE_PARTS));

	if( !pPagePartsEndian ){ return; }
	
	PAGE_FILE_PARTS *src = (PAGE_FILE_PARTS*)pBuf;
	PAGE_FILE_PARTS_END *dst = pPagePartsEndian;
	// 画面上に配置されている部品数分変換を行う
	for( int i = 0; i < nNum; ++i,++src,++dst ){
		memcpy( dst, src, sizeof( PAGE_FILE_PARTS ) );
		IPSSChgEndian16( ( short * )&dst->nBitField );
		IPSSChgEndian16( ( short * )&dst->wPartsID );
	}
	
	memcpy( pBuf, pPagePartsEndian, sizeof( PAGE_FILE_PARTS ) * nNum );
	free(pPagePartsEndian);
}

