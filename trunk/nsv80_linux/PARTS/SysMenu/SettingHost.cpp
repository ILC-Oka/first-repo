// ============================================================================
// @(h) SettingHost.cpp	 	ver 6.62 ( 2007.04.14 )

// @(s)
// ホスト設定変更関数群
//
// ============================================================================

/**
 * @file SettingHost.cpp
 * ホスト設定変更処理 \n
 *
 */


// ============================================================================

#include "nsbs.h"
#ifdef _OS9000
#define	_OPT_PROTOS
#include <modes.h>
#include "string.h"
#include <windows.h>
#include <tchar.h>
#include <winemu.h>

#include "stdio.h"
#include "stdlib.h"
#include "dir.h"
#undef DM_COPY					/* windef.hで定義されている */
#include <sg_codes.h>
#include <srvcb.h>
#include <ctype.h>
#include "unix\stat.h"
#include "CFfuncs.h"
#include "WinToOs9.h"

//#else /*OS9000*/
//#include <tchar.h>
//#include <windows.h>
//#include <windowsx.h>
//#include <winuser.h>
#endif /*OS9000*/
#include "runv3commoninclude.h"
//#include <run.h>
//#include <ipssrun.h>
#include "Apt_CommRun.h"
#include "StructUserFunc.h"
#include "ProtUserFuncRun.h"
//#include <winbase.h>
#include "host.h"
#include "nsconst.h"
#include "WinToOs9.h"
/* 2008.07.07 [NS15]ｼｽﾃﾑﾒﾆｭｰXGA化　ﾌﾚｰﾑ数変更により、遷移先画面番号を変更*/
#include "ComuConf.h"

using namespace configdata;

// ==========================================================================
//	定義宣言
// ==========================================================================
#define	HOST_DISP_MAX				8				/// ﾎｽﾄ最大表示数
#define	HOST_DISP_MAX_NS5			7				/// NS5の場合のﾎｽﾄ最大表示数
#define	HOST_ID_OFFSET				2				/// ホスト表示は、シリアル以外表示

// ==========================================================================
//	関数宣言
// ==========================================================================
BOOL	ExtGetHostData( WORD, HOST * ); /* from Fins "c200com.cpp" */


// ==========================================================================
//	変数宣言
// ==========================================================================
extern COMMON_DATA 	*wincmn;		/* OS-9専用共通データモジュール */

static short	HOST_DISP_NUM = HOST_DISP_MAX;		/// 表示ﾎｽﾄ数(機種によって異なる)
static short	HOST_DISP_NUM_NS5 = HOST_DISP_MAX_NS5;		/// 表示ﾎｽﾄ数(機種によって異なる)
static short	g_nDispNo = 0;						/// 表示開始ﾎｽﾄ番号
static HOST		g_hostInfo[HOST_DISP_MAX] = { 0 };	/// 表示中のﾎｽﾄ情報
static short	g_hostNums[HOST_DISP_MAX] = { 0 };	/// 表示中のﾎｽﾄ情報に対応するホストテーブル番号
static short	g_SeekPoint = 0;					/// 読み飛ばし数
static HOST		g_hostSelected = { 0 };				/// 詳細表示中のホストのホスﾄ情報
static short	g_hostNoSelect = 0;					/// 詳細表示中のホストのホスﾄテーブル番号

//ﾌﾟﾛｼﾞｪｸﾄのﾊﾞｰｼﾞｮﾝにより、ホストタイプの表示数を制限する
//リストファイル(Hosttype.txt)の列番号の上下限値を設定する
enum ETH_HOST_LISTNO {		//ホストタイプ選択のリストファイル登録順
	ETH_HOST_SYSMAC_PLC = 1,
							//←SYSMAC系でないものはここ（2行目以前）に追加していく
	CLK_HOST_NJ,
#ifndef _LINUX
	ETH_HOST_TRAJEXIA,	//NSV3 porting: PLC type Trajexia not required as per new SysMenu specs.
#endif
	ETH_HOST_CV,
	ETH_HOST_CS1CJ1,
	ETH_HOST_CJ2,
	ETH_HOST_NJ,
							//←SYSMAC系はここ（5行目以降）に追加していく
};

// **************************************************************************
//   private
// **************************************************************************


/**
 * getHostDispNum \n
 * ホスト表示最大行数を返す \n
 * @return	short \n
 *					NS5の場合、7を返す。それ以外は、8を返す
 * @see		 \n
 */
static short getHostDispNum( void )
{
	/// NS5のときは、行数7行
	if( wincmn->getcResolution() == 'Q' ){
		return HOST_DISP_NUM_NS5;
	} else {
		return HOST_DISP_NUM;
	}
}

/**
 * getPLCType \n
 * PLC種別コードに変換して返す \n
 * @param	WORD	wPLCType 	I : 種別番号(Hosttype.txtの番号)
 * @param	int 	nMode		I : 0:行番号⇒種別ｺｰﾄﾞ/1:種別ｺｰﾄﾞ⇒行番号
 * @return	WORD 				2:CVシリーズ/3:CS1シリーズ/21:Trajexia/5:CJ2シリーズ/6:NJシリーズ/1:不明な機種
 * @see		 \n
 * SYSMAC CJ2シリーズ追加  [2008.01.30, kajikawa]
 * SYSMAC NJシリーズ追加   [2009.10.20, kajikawa]
 */
static WORD getPLCType( WORD wPLCType, int nMode )
{
	WORD wLineNo	= 0;

	if( nMode==0 ) {
		switch ( wPLCType  ) {
		case ETH_HOST_CV:
			wLineNo 	= PLC_TYPE_CV;
			break;
		case ETH_HOST_CS1CJ1:
			wLineNo 	= PLC_TYPE_CS1;
			break;
			//========================================================================================
			//  [NSV3 Porting] :System menu changes
			//========================================================================================
#ifndef _LINUX		//NSv3 porting: changes as per new SysMenu specs.
		case ETH_HOST_TRAJEXIA:
			wLineNo 	= PLC_TYPE_TRAJEXIA;
			break;
#endif
		case ETH_HOST_CJ2:
			wLineNo 	= PLC_TYPE_CJ2;
			break;
		case ETH_HOST_NJ:
			wLineNo 	= PLC_TYPE_NJ;
			break;
		case CLK_HOST_NJ:
			wLineNo 	= PLC_TYPE_NJ_CLK;
			break;
		default:
			wLineNo 	= PLC_TYPE_NONE;
			break;
		}
	} else {
		switch ( wPLCType  ) {

		case PLC_TYPE_CV:
			wLineNo 	= ETH_HOST_CV;
			break;
		case PLC_TYPE_CS1:
			wLineNo 	= ETH_HOST_CS1CJ1;
			break;
#ifndef _LINUX		//NSv3 porting: changes as per new SysMenu specs.
		case PLC_TYPE_TRAJEXIA:
			wLineNo 	= ETH_HOST_TRAJEXIA;
			break;
#endif
		case PLC_TYPE_CJ2:
			wLineNo 	= ETH_HOST_CJ2;
			break;
		case PLC_TYPE_NJ:
			wLineNo 	= ETH_HOST_NJ;
			break;
		case PLC_TYPE_NJ_CLK:
			wLineNo 	= CLK_HOST_NJ;
			break;
		default:
			wLineNo 	= ETH_HOST_SYSMAC_PLC;
			break;
		}
	}
	return wLineNo;
}

/**
 * SettingHostInfo_Read \n
 * ホスト一覧を表示する \n
 * @param	short	nDisoNo \n
 *						I : 表示開始位置(0-8/7倍数) \n
 * @param	short	nMode \n
 *						I : 表示モード \n
 *							SELECTHOST_REFRESH_NORMAL : 表示更新する必要がなければ更新しない
 *							SELECTHOST_REFRESH_FORCE  : 強制的に表示更新する
 * @out		short	g_nDispNo(グローバル変数) \n
 *						表示開始ホスト番号 \n
 * @out		HOST	g_hostInfo(グローバル変数) \n
 *						表示中のホスト情報 \n
 * @return	short \n
 *					SELECTHOST_SUCCESS	: 正常終了 \n
 *					SELECTHOST_ERROR	: 異常発生 \n
 * @see		SettingHostInfo_Init, SettingHostInfo_Select \n
 *
 * @todo 1.	2007.10.03	OMRON PLC以外は表示しないようにする。
 * EIP対応  [2008.02.13 kajikawa]
 */
short SettingHostInfo_Read( short nDispNo, short nMode )
{
	short	nSelectNo			= 0;			/// 選択中ﾎｽﾄ番号
	short	nIndex				= 0;			/// 選択中ﾎｽﾄのｲﾝﾃﾞｯｸｽ
	short	i					= 0;
	short	j					= 0;
	short	nDispNum			= 0;			///最大行数

	/// NS5のときは、行数7行
	nDispNum=getHostDispNum();

	///表示開始位置として不正な値なのでｴﾗｰとする
	if( nDispNo % nDispNum != 0 ){
		return SELECTHOST_ERROR;
	}

	///表示更新する必要がないので更新しない
	if( ( nDispNo == g_nDispNo ) &&	( nMode == SELECTHOST_REFRESH_NORMAL ) ){
		return SELECTHOST_SUCCESS;
	}

	///$TR281から選択中ﾎｽﾄの番号を取得
	VLA_EvntRead( SMEM_OM_TR, AD_HSTDISP_SELNOWK, 1, ( short* )&nSelectNo );
	/// ﾜｰｸ用$TRには1～のﾎｽﾄ番号が格納されているため,ﾃﾞｸﾘﾒﾝﾄして扱う
	nSelectNo --;

	///表示可能な分だけﾎｽﾄ情報を取得する
	for( i = 0, j=0; j < nDispNum; i++ ){
		short	nNo					= 0;			/// 番号
		short	nNetwork			= 0;			/// ﾈｯﾄﾜｰｸｱﾄﾞﾚｽ
		short	nNode				= 0;			/// ﾉｰﾄﾞｱﾄﾞﾚｽ
		short	nFlag				= 0;			/// 入力許可ﾌﾗｸﾞ
		char	cHostName[20]		= { 0 };		/// ﾎｽﾄ名
		short	nResult				= 0;			/// 関数の戻り値

		///ﾎｽﾄ情報取得し$TRに情報をｾｯﾄする.取得に失敗した場合は｢0｣をｾｯﾄする
		g_hostNums[j] = i + nDispNo + g_SeekPoint;
		nResult = ( short )ExtGetHostData( ( WORD )(g_hostNums[j]), &g_hostInfo[j] );

		///ﾎｽﾄ有り
		if( nResult == TRUE ) {
			// todo 1. CS/CJ,CV,Trajexia以外は表示しない。
			// CJ2も表示する

			if( (g_hostInfo[j].wHostID < 3) || (g_hostInfo[j].wHostID==NSJ_HOST_ID) ||
				!ISOMRON( g_hostInfo[j].wTarget ) ) {
				/// ｼﾘｱﾙ/NSJは、読み飛ばす
				continue;
			}

			nNo				= j + (nDispNo + 1);
			nFlag			= 1;
			nNetwork		= g_hostInfo[j].wNetwork;
			nNode			= g_hostInfo[j].wNode;
			WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, g_hostInfo[j].szHostName, -1, cHostName, 17, NULL, NULL );

			if( ( nIndex == 0 )							/// 選択中ﾎｽﾄが見つかっていない
			 && ( j + nDispNo == nSelectNo )	){		/// 現在のﾎｽﾄと選択中ﾎｽﾄが一致
				nIndex = j + 1;
			}
		///ﾎｽﾄ無し
		}else{
			nNo				= 0;
			nFlag			= 0;
			nNetwork		= 0;
			nNode			= 0;
			cHostName[0]	= 0;
			memset( &g_hostInfo[j], 0, sizeof( HOST ) );
		}

		///$TRにﾎｽﾄ情報をｾｯﾄ
		VLA_EvntWrite( SMEM_OM_TR, AD_HSTDISP_NO_CTL+ ( j ),		1, ( short* )&nFlag );
		VLA_EvntWrite( SMEM_OM_TR, AD_HSTDISP_NO	+ ( j * 12 ),	1, ( short* )&nNo );
		VLA_EvntWrite( SMEM_OM_TR, AD_HSTDISP_NET	+ ( j * 12 ),	1, ( short* )&nNetwork );
		VLA_EvntWrite( SMEM_OM_TR, AD_HSTDISP_NODE	+ ( j * 12 ),	1, ( short* )&nNode );
		VLA_EvntWrite( SMEM_OM_TR, AD_HSTDISP_NAME	+ ( j * 12 ),	8, ( short* )cHostName );

		int protocolNo=0;

		GetProtocolInfo( g_hostInfo[j].wHostID, protocolNo );
		short EIPdisp=1;//ﾎｽﾄﾈｯﾄﾜｰｸ･ﾉｰﾄﾞｱﾄﾞﾚｽを表示する
		if( protocolNo == configdata::EIP ){
			EIPdisp=0;//ﾎｽﾄﾈｯﾄﾜｰｸ･ﾉｰﾄﾞｱﾄﾞﾚｽを表示しない
		}
		VLA_EvntWrite( SMEM_OM_TR, AD_HSTDISP_EIP_CTL+j, 1, ( short* )&EIPdisp );
		j++;
	}

	VLA_EvntWrite( SMEM_OM_TR, AD_HSTDISP_SELNO, 1, ( short* )&nIndex );

	TRACE5(("SettingHostInfo_Read g_nDispNo=%d\n",nDispNo));
	g_nDispNo = nDispNo;

	return SELECTHOST_SUCCESS;
}

/**
 * SettingHostInfo_Initの説明 \n
 * ホスト設定変更画面初期化処理 \n
 * @param	void*	pvPnlHndl \n
 *						I : ユーザ部品インタフェース構造体 \n
 * @out		short	HOST_DISP_NUM(グローバル変数) \n
 *						表示ホスト数 \n
 * @return	short \n
 *					SELECTHOST_SUCCESS	: 正常終了 \n
 *					SELECTHOST_ERROR	: 異常発生 \n
 * @see		SYSTMENUInit \n
 *
 */
short SettingHostInfo_Init( void* pvPnlHndl )
{
	HOST	host				= { 0 };		/// ﾎｽﾄ情報
	short	nResult				= 0;			/// 関数の戻り値
	short	nDispNo				= 0;			/// 表示開始位置
	short	nIndex				= 0;			/// 選択位置
	short	nSelectNo			= 0;			/// 選択中ﾎｽﾄの番号
	short	nScroll				= 0;			/// ｽｸﾛｰﾙ量
	short	nDispNum			= 0;			///最大行数
	short	nFlag				= 0;			/// 切替ﾎﾞﾀﾝ制御ﾌﾗｸﾞ
	int		i;

	/// NS5のときは、行数7行
	nDispNum=getHostDispNum();

	if( !pvPnlHndl ){ return SELECTHOST_ERROR; }

	///$TR280から選択中ﾎｽﾄの情報を取得
	VLA_EvntRead( SMEM_OM_TR, AD_HSTDISP_SELNOWK, 1, ( short* )&nIndex );
	///未設定の場合,先頭のﾎｽﾄを選択状態にする
	if( nIndex == 0 ){ nIndex = 1; g_nDispNo = 0;}
	nIndex--;
	TRACE5(("SettingHostInfo_Init nIndex=%d\n",nIndex));

	/// ｽｸﾛｰﾙ量とﾎｽﾄ位置から選択されたﾎｽﾄ番号を求める
	nScroll		= ( g_nDispNo ) / nDispNum;
	nSelectNo	= ( nScroll * nDispNum ) + nIndex;
	g_SeekPoint	= 0;

	///選択中のﾎｽﾄ番号に相当するﾎｽﾄが存在しない場合,未設定にする
	for (i=nSelectNo;i<nDispNum;i++) {
		nResult = ( short )ExtGetHostData( ( WORD )( i ), &host );
		if( nResult == TRUE ){
			TRACE5(("SettingHostInfo_Init host(%d,%d,%d)\n",host.wHostID,host.wNetwork,host.wNode));
			if( host.wHostID > 2 && (host.wHostID!=NSJ_HOST_ID) ) {
				nFlag = 1;
				VLA_EvntWrite( SMEM_OM_TR, AD_HSTDISP_CTL,	1, ( short* )&nFlag );
				break;
			}
			g_SeekPoint++;
		}else{
			/// ホストが存在しないため、切り替えボタンを無効にする
			nFlag = 0;
			VLA_EvntWrite( SMEM_OM_TR, AD_HSTDISP_CTL,	1, ( short* )&nFlag );
			return SELECTHOST_SUCCESS;
		}
	}
	///表示開始位置を求める
	nDispNo = ( nSelectNo > 0 ) ? ( nSelectNo - 1 ) / HOST_DISP_NUM * HOST_DISP_NUM : 0;

	nSelectNo++;
	VLA_EvntWrite( SMEM_OM_TR, AD_HSTDISP_SELNO, 1, ( short* )&nSelectNo );
	VLA_EvntWrite( SMEM_OM_TR, AD_HSTDISP_SELNOWK, 1, ( short* )&nSelectNo );

	///ﾎｽﾄ一覧を画面にｾｯﾄ
	SettingHostInfo_Read( nDispNo, SELECTHOST_REFRESH_FORCE );

	return SELECTHOST_SUCCESS;
}



/**
 * SettingHostInfo_Scrollの説明 \n
 * スクロール処理 \n
 * @param	short	nDirection \n
 *						I : スクロール方向 \n
 *							SELECTHOST_SCROLL_UP	: 上方向 \n
 *							SELECTHOST_SCROLL_DOWN  : 下方向 \n
 * @return	short \n
 *					SELECTHOST_SUCCESS	: 正常終了 \n
 *					SELECTHOST_ERROR	: 異常発生 \n
 * @see		SYSTMENUOnEvent \n
 */
short SettingHostInfo_Scroll( short nDirection )
{
	HOST	host				= { 0 };		///ﾎｽﾄ情報
	short	nResult				= 0;			///関数の戻り値
	short	nDispNo				= 0;			///表示開始位置
	short	nDispNum			= 0;			///最大行数
	short	nSelectNo			= 0;			/// 選択中ﾎｽﾄの番号
	short	nSelectNoWk			= 0;			/// 選択中ﾎｽﾄの番号

	/// NS5のときは、行数7行
	nDispNum=getHostDispNum();

	VLA_EvntRead( SMEM_OM_TR, AD_HSTDISP_SELNO, 1, ( short* )&nSelectNo );
	VLA_EvntRead( SMEM_OM_TR, AD_HSTDISP_SELNOWK, 1, ( short* )&nSelectNoWk );
	if( nSelectNo > 0 && (nSelectNo+g_nDispNo) != nSelectNoWk ) {
		nSelectNoWk = (g_nDispNo+nSelectNo);
		VLA_EvntWrite( SMEM_OM_TR, AD_HSTDISP_SELNOWK, 1, ( short* )&nSelectNoWk );
	}

	///上ｽｸﾛｰﾙ
	if( nDirection == SELECTHOST_SCROLL_UP ){
		nDispNo = g_nDispNo - nDispNum;
		if( nDispNo < 0 ){ nDispNo = 0; }
	///下ｽｸﾛｰﾙ
	}else{	///SELECTHOST_SCROLL_DOWN
		nDispNo = g_nDispNo + nDispNum;
		nResult = ( short )ExtGetHostData( ( WORD )(nDispNo + g_SeekPoint), &host );
		if( nResult == FALSE ){ nDispNo = g_nDispNo; }
	}

	/// ﾎｽﾄ情報読出
	SettingHostInfo_Read( nDispNo, SELECTHOST_REFRESH_NORMAL );

	return SELECTHOST_SUCCESS;
}

// **************************************************************************
// 			↑ホスﾄ一覧表示
// **************************************************************************



// **************************************************************************
// 			↓ホスﾄ詳細表示
// **************************************************************************

/**
 * SettingHostInfo_Selectの説明 \n
 * ホスト選択処理 \n
 * 選択されたホスト情報を$TRにセットする \n
 *  $TR797 : 番号 \n
 *  $TR798 : ネットワークアドレス \n
 *  $TR799 : ノードアドレス \n
 *
 * @param	void*	pvPnlHndl \n
 *						I : ユーザ部品インタフェース構造体 \n
 * @return	short \n
 *					SELECTHOST_SUCCESS	: 正常終了 \n
 *					SELECTHOST_ERROR	: 異常発生 \n
 * @see		SYSTMENUOffEvent \n
 * EIP対応  [2008.02.13 kajikawa]
 * todo 1. 2008.07.07 [NS15]ｼｽﾃﾑﾒﾆｭｰXGA化　ﾌﾚｰﾑ数変更により、遷移先画面番号を変更
 * todo 3. 2009.10.20 プロジェクトバージョンにより選択可能なホストを表示制限する
 */
short SettingHostInfo_Select( void* pvPnlHndl )
{
	{
		short	nIndex				= 0;			/// 選択位置
		short	nScroll				= 0;			/// ｽｸﾛｰﾙ量
		short	nSelectNo			= 0;			/// 選択中ﾎｽﾄの番号
		short	nDispNum			= 0;			/// 最大行数

		/// NS5のときは、行数7行
		nDispNum=getHostDispNum();

		if( !pvPnlHndl ){ return SELECTHOST_ERROR; }

		///$TR281から選択されたﾎｽﾄ位置を取得
		VLA_EvntRead( SMEM_OM_TR, AD_HSTDISP_SELNO, 1, ( short* )&nIndex );
		if( nIndex < 1 || nIndex > nDispNum ){
			return SELECTHOST_ERROR;
		}
		nIndex--;

		///行先頭のホスト連番・・・・使用目的不明
		nScroll		= ( g_nDispNo ) / nDispNum;
		nSelectNo	= ( nScroll * nDispNum ) + nIndex;
		nSelectNo++;
		VLA_EvntWrite( SMEM_OM_TR, AD_HSTDISP_SELNOWK, 1, ( short* )&nSelectNo );

		/// 選択されたホストのホストテーブル番号を取得
		g_hostNoSelect = g_hostNums[nIndex];

		/// 選択されたホスト情報のコピーを作成
		g_hostSelected = g_hostInfo[nIndex];
	}

	/*
	///選択されたホスﾄからデータを取得して表示用に$TRにセット
	*/

	{
		char	cHostName[20]		= { 0 };		/// ﾎｽﾄ名
		short	nPlcType			= 0;			/// ﾎｽﾄTYPE

		///ホスﾄ名
		WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, g_hostSelected.szHostName, -1, cHostName, 17, NULL, NULL );
		VLA_EvntWrite( SMEM_OM_TR, AD_HSTDISP_SELNAME, 8, ( short* )cHostName );

		///PLC種別番号を$TRにｾｯﾄ
		nPlcType 		= getPLCType( g_hostSelected.wTarget,1 );
		VLA_EvntWrite( SMEM_OM_TR, AD_HSTDISP_SELTYPE,	1, ( short* )&nPlcType );
	}

	short	nFramePage = 38;			/// ホスﾄ設定のフレーム画面ページ
	int		protocolNo = 0;				/// プロトコル種別
	short	HostTypeNoDown;
	short	HostTypeNoUp;
	short	EIP_HostType_Select;

	/*todo 1. [NS15]XGA版はﾌﾚｰﾑﾍﾟｰｼﾞ番号が違う*/
	if (true == IsXGAResolution()) {
		nFramePage = AD_HSTDISP_SETPAGE_XGA;
	}
	else {
		nFramePage = AD_HSTDISP_SETPAGE;
	}

	WORD wVersion = IPSSGetProjectVersion( pvPnlHndl );
	GetProtocolInfo( g_hostSelected.wHostID, protocolNo );
	if( configdata::EIP == protocolNo ){
		short	Ip_Route;
		short	ipAddress[4];
		char	routepath[256] = {0};
		
		GetCipIpRouteInfo( g_hostSelected.wHostID, ipAddress, routepath, Ip_Route);

		if( Ip_Route == 1){
			//ルートパスを表示
			short EIP_flag=1;
			VLA_EvntWrite( SMEM_OM_TR, AD_HSTDISP_EIP_ROUTE, SZ_ROUTEPATH, ( short* )routepath );
			VLA_EvntWrite( SMEM_OM_TR, AD_HSTDISP_EIP_ROUTE_CTL, 1, ( short* )&EIP_flag );
			EIP_flag=0;
			VLA_EvntWrite( SMEM_OM_TR, AD_HSTDISP_EIP_IP_CTL, 1, ( short* )&EIP_flag );//IPアドレス制御フラグ更新
		}else{
			//IPアドレスを表示
			short EIP_flag=1;
			VLA_EvntWrite( SMEM_OM_TR, AD_HSTDISP_EIP_IP, 4, ( short* )ipAddress );
			VLA_EvntWrite( SMEM_OM_TR, AD_HSTDISP_EIP_IP_CTL, 1, ( short* )&EIP_flag );
			EIP_flag = 0;
			VLA_EvntWrite( SMEM_OM_TR, AD_HSTDISP_EIP_ROUTE_CTL, 1, ( short* )&EIP_flag );//ルートパス制御フラグ更新
		}

		/*todo 1. [NS15]XGA版はﾌﾚｰﾑﾍﾟｰｼﾞ番号が違う*/
		if (true == IsXGAResolution()) {
			nFramePage = AD_HSTDISP_EIP_SETPAGE_XGA;
		}
		else {
			nFramePage=AD_HSTDISP_EIP_SETPAGE;
		}
	}else{
		
		if( wVersion < 0x700 ) {
			HostTypeNoDown	=ETH_HOST_CV;
			HostTypeNoUp	=ETH_HOST_CS1CJ1;
		}else if( wVersion < 0x800 ) {		//Trajexiaをリストに追加表示
			//========================================================================================
			//  [NSV3 Porting] :System menu changes
			//========================================================================================
#ifndef _LINUX
			HostTypeNoDown	=ETH_HOST_TRAJEXIA;	//NSV3 porting: aspernew SysMenu specs. removing Trajexia
#else
			HostTypeNoDown	=ETH_HOST_CV;	//NSV3 porting: temp change for above Trajexia
#endif
			HostTypeNoUp	=ETH_HOST_CS1CJ1;
		}else{								//CJ2をリストに追加表示
#ifndef _LINUX
			HostTypeNoDown	=ETH_HOST_TRAJEXIA;	//NSV3 porting: aspernew SysMenu specs. removing Trajexia
#else
			HostTypeNoDown	=ETH_HOST_CV;	//NSV3 porting: temp change for above Trajexia
#endif
			HostTypeNoUp	=ETH_HOST_CJ2;
		}
		
		///ﾈｯﾄﾜｰｸｱﾄﾞﾚｽ,ﾉｰﾄﾞｱﾄﾞﾚｽを$TRにｾｯﾄ
		short	nNetwork	= g_hostSelected.wNetwork;;			/// ﾈｯﾄﾜｰｸｱﾄﾞﾚｽ
		short	nNode		= g_hostSelected.wNode;;			/// ﾉｰﾄﾞｱﾄﾞﾚｽ

		VLA_EvntWrite( SMEM_OM_TR, AD_HSTDISP_SELNET,	1, ( short* )&nNetwork );
		VLA_EvntWrite( SMEM_OM_TR, AD_HSTDISP_SELNODE,	1, ( short* )&nNode );
	}

	///ホスト選択上下限値セット
	VLA_EvntWrite( SMEM_OM_TR, AD_HSTTYPE_NOD, 1, ( short* )&HostTypeNoDown );
	VLA_EvntWrite( SMEM_OM_TR, AD_HSTTYPE_NOU, 1, ( short* )&HostTypeNoUp );
	
	///フレーム頁番号
	VLA_EvntWrite( SMEM_OM_TR, AD_HSTDISP_SELPAGE,	1, ( short* )&nFramePage );

	return SELECTHOST_SUCCESS;
}

/**
 * SettingHostInfo_Write \n
 * ホスト設定を保存する \n
 * @out		short	g_nDispNo(グローバル変数) \n
 *						表示開始ホスト番号 \n
 * @out		HOST	g_hostInfo(グローバル変数) \n
 *						表示中のホスト情報 \n
 * @return	short \n
 *					SELECTHOST_SUCCESS	: 正常終了 \n
 *					SELECTHOST_ERROR	: 異常発生 \n
 * @see		 \n
 * EIP対応  [2008.02.13 kajikawa]
 * todo 1. 2008.07.07 [NS15]ｼｽﾃﾑﾒﾆｭｰXGA化　ﾌﾚｰﾑ数変更により、遷移先画面番号を変更
 */
short SettingHostInfo_Write( void )
{
	WORD	wPLCType			= 0;			/// PLC種別
	short	nIndex				= 0;			/// 選択位置
	int		i					= 0;
	bool	flag_net			= false;
	bool	flag_plcType		= false;

	/// ホスﾄ設定(ホスﾄ番号を選択)→詳細を選択した時のホスト設定画面での変更内容は
	/// その画面で「書き込み」ボタンを押さないと反映されない(前の画面に戻ると忘れる)
	{
		/// 一覧画面(37)での更新は、無視
		short	nFramePage			= 0;			/// 設定画面ページ
		VLA_EvntRead( SMEM_OM_TR, AD_HSTDISP_SELPAGE,	1, ( short* )&nFramePage );
		/*todo 1. [NS15]XGA版はﾌﾚｰﾑﾍﾟｰｼﾞ番号が違う*/
		if (true == IsXGAResolution()) {
			if( (nFramePage != AD_HSTDISP_SETPAGE_XGA) && (nFramePage != AD_HSTDISP_EIP_SETPAGE_XGA) ){
				return SELECTHOST_SUCCESS;
			}
		}
		else {
			if( (nFramePage != AD_HSTDISP_SETPAGE) && (nFramePage != AD_HSTDISP_EIP_SETPAGE) ){
				return SELECTHOST_SUCCESS;
			}
		}
	}

	/// $TRから該当ホストデータ取得しメモリ上更新
	VLA_EvntRead( SMEM_OM_TR, AD_HSTDISP_SELTYPE,	1, ( short* )&wPLCType );
	int		protocolNo=0;
	GetProtocolInfo( g_hostSelected.wHostID, protocolNo );
	if( protocolNo == configdata::EIP ){
		/// CIPホストの場合
		
		short	sIpAddress[4];
		VLA_EvntRead( SMEM_OM_TR, AD_HSTDISP_EIP_IP,	4, ( short* )sIpAddress );

		/// HostTable.ini書換え：CIPホスﾄのIPアドレス設定
		SetCipIpRouteInfo( (void *)&g_hostSelected, sIpAddress);
		
		// ConfigDataを更新
		SetCipIpAddressInfo( g_hostSelected.wHostID, sIpAddress );
	}else{
		/// FINSホスﾄの場合

		WORD	wNetwork			= 0;			/// ﾈｯﾄｰﾜｰｸｱﾄﾞﾚｽ
		WORD	wNode				= 0;			/// ﾉｰﾄﾞｱﾄﾞﾚｽ

		VLA_EvntRead( SMEM_OM_TR, AD_HSTDISP_SELNET,	1, ( short* )&wNetwork );
		VLA_EvntRead( SMEM_OM_TR, AD_HSTDISP_SELNODE,	1, ( short* )&wNode );

		/// 0は無効なので保存しない(一度も表示したことない場合)
		if( wNetwork==0 || wNode==0 ||  wPLCType==0 ) {
			return SELECTHOST_SUCCESS;
		}

		/// 重複検査
		for( i = g_SeekPoint; i < MAX_HOST; i++ ){
			HOST	stHost				= { 0 };		/// ﾎｽﾄ情報ワーク
			///ﾎｽﾄ情報取得し$TRに情報をｾｯﾄする.取得に失敗した場合は｢0｣をｾｯﾄする
			short	nResult = ( short )ExtGetHostData( ( WORD )i, &stHost );
			if( nResult != TRUE ) {
				///ﾎｽﾄ無し
				break;
			}

			/// NETとNODEとPLC種別すべて同じものが存在する場合重複エラーにする。
			if( (g_hostNoSelect != i) && (stHost.wNetwork == wNetwork && stHost.wNode == wNode) ){
				TRACE5(("nHostNo[%d:%d]", g_hostNoSelect, i ));
				TRACE5(("#(N:%d,n:%d)#PLCtype=%d:%d\n", wNetwork, wNode, stHost.wTarget, wPLCType));
				return SELECTHOST_ERROR;
			}
		}

		if( (g_hostSelected.wNetwork != wNetwork) || (g_hostSelected.wNode != wNode) ) {
			g_hostSelected.wNetwork = wNetwork;
			g_hostSelected.wNode 	= wNode;
			flag_net = true;
		}
		
		/// PLC種別変換
		wPLCType = getPLCType( wPLCType,0 );
		if ( wPLCType != PLC_TYPE_NONE && g_hostSelected.wTarget != wPLCType ){
			g_hostSelected.wTarget 	= wPLCType;
			flag_plcType = true;
		}

		/// 書き換え対象がない場合は、設定ファイル書き換えをしない
		if ( !flag_net && !flag_plcType ){
			return SELECTHOST_SUCCESS;
		}

		//一時保存メモリのホスト情報を更新する。
		ExtSetHostName( &g_hostSelected );
		
		/// OMRON.HST更新
		{
			FILE*	fp;
			CHAR	szSubProjectPath[64];

			/// 書込用パス作成
			sprintf( szSubProjectPath,"%s",FromPathCheck(HOST_PROJ_FNAME, 1) );
			fp = fopen( szSubProjectPath, "rb+" );
			if( fp == NULL ){
				return SELECTHOST_ERROR;
			}

			/// 書込データ位置までファイルシーク
			int		nOffset = sizeof(HOST_FILE_HEADER) + (SZ_HOST_INFO * g_hostNoSelect);
			fseek( fp, nOffset, SEEK_CUR );

			HOST	stHost = g_hostSelected;
			#ifdef CPU_BIGEND
			/// ホストファイル書込用エンディアン変換
			chg_HOST_TABLE( (void *)&stHost );
			#endif /* CPU_BIGEND */

			if ( fwrite(&stHost,SZ_HOST_INFO,1,fp) != 1 ){
				fclose(fp);
				return SELECTHOST_ERROR;
			}
			fclose(fp);
		}

		/// HostTable.ini更新:Net/Node/PLCType
		SetEtnClkHostInfo( &g_hostSelected );
	}
		/// ﾎｽﾄ情報読出
		SettingHostInfo_Read( g_nDispNo, SELECTHOST_REFRESH_FORCE );
	return SELECTHOST_SUCCESS;
}
