//----------------------------------------------//
//	ＣＬＫボード装着確認ＡＰＩ関数				//
//----------------------------------------------//
//	02/03/01: 新規作成 : MMI播戸				//
//----------------------------------------------//

//	インクルードファイル
//#include "nsbs.h"
//#include	<stdio.h>
//#include	<stdlib.h>
//#include	<fgwGenlib.h>
//#include	<process.h>
//#include	<signal.h>
//#include	<srvcb.h>
//#include	<modes.h>
//#include	<types.h>
//#include	<sg_codes.h>
//#include	"ISAbus.h"
//#include	<cglob.h>

#include "runv3commoninclude.h"
#include "finsgateway_dummy.h"
#include <Fgw/finsgw.h>
#include <Fgw/FgwGenlib.h>
#include <Fgw/FgwProfile.h>
#include "os9000_dummy.h"

#define cCLKPROFILE_CLKSECTION	"CLK/CLK"
#define cPROFILE_IOADDRESS		"IOAddress"
#define cCLKPROFILE_FILENAME	_T("CLK.ini")

//	プロトタイプ宣言
int	clk_isAttached( void );

//-------------------------------------------------------
//	関数名		：	int	clk_isAttached()
//	機能		：	ＣＬＫボード装着確認処理
//	引数		：	なし
//	戻り値		：	0 : 装着されていない
//				：	1 : 装着されている
//				：負値: エラー ( OSが返すエラー×(－１)を返す )
//	解説		：	ＣＬＫが装着されているかどうかを確認する。
//				：	他のボードが装着されている場合は「0:装着されていない」を返す。
//-------------------------------------------------------
int	clk_isAttached( void ){
	int					d;
	error_code			ec;
	path_id				isa_path;
//	ss_luopt_pb			pb;				//TBD
//	ss_isaInt_block		isa_blk;
	char				str[16];

	/* ベースアドレス */
	FgwProfile_getString(cCLKPROFILE_CLKSECTION,cPROFILE_IOADDRESS,"0xC800", str,sizeof(str),cCLKPROFILE_FILENAME);
	FgwStringToNumeric(str, &d, 0);

//	ec = _os_open( "/isa0", S_IREAD | S_IWRITE, &isa_path);
	if ( ec ){
		return -ec;
	}
	/* CLKボードの形式名読出を行う */
//	isa_blk.blkBuf  = str;
//	isa_blk.blkAddr = (d*16 + ISA_CLK_BRD_NAME + 6);
//	isa_blk.blkArea = ISA_TYPE_MEM;		/* 絶対アドレス */
//	isa_blk.blkUnit = ISA_SIZE_BYTE;	/* BYTE単位アクセス */
//	isa_blk.blkLeng = 3;				/* ３文字分 */
//	pb.user_luopts = &isa_blk;
//	pb.luopt_size = sizeof(ss_isaInt_block);
//	ec = _os_getstat( isa_path, SS_ISAINT_BLR, &pb );		//TBD
	_os_close( isa_path );
	if ( ec ){
		/* システムコールでOSがエラーを返した場合 */
		return -ec;
	}
	if ( (str[0] == 'C')
	  && (str[1] == 'L')
	  && (str[2] == 'K') ){
		return 1;
	}
	return 0;
}
