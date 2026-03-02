// ============================================================================
// @(h) SelectHost.cpp	 	ver 6.27 ( 2005.09.29 奥井　智 )

// @(s)
// ホスト選択関数群
//
// ============================================================================

/**
 * @file SelectHsot.cpp
 * ホスト選択処理 \n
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
#include "ConfigData.h"

extern COMMON_DATA 	*wincmn;		/* OS-9専用共通データモジュール */
using namespace configdata;
extern "C" int FgwProfile_getString(
	const char* sectionDir,	       /*max len :MAX_PATH*/
	const char* entry,
	const char* defaultString,
	char* userbuf,
	int userbuflen,
	const char* rootFileName
	);

// ==========================================================================
//	定義宣言
// ==========================================================================
#define	HOST_DISP_MAX				8				/// ﾎｽﾄ最大表示数

// ==========================================================================
//	関数宣言
// ==========================================================================
BOOL	ExtGetHostData( WORD, HOST * ); /* from Fins "c200com.cpp" */

short	SetHostInfo( short nDispNo, short nMode );


// ==========================================================================
//	変数宣言
// ==========================================================================
static short	HOST_DISP_NUM = HOST_DISP_MAX;		/// 表示ﾎｽﾄ数(機種によって異なる)
static short	g_nDispNo = 0;						/// 表示開始ﾎｽﾄ番号
static HOST		g_hostInfo[HOST_DISP_MAX] = { 0 };	/// 表示中のﾎｽﾄ情報



// **************************************************************************
//   private
// **************************************************************************

/**
 * SetHostInfo \n
 * ホスト一覧を表示する \n
 * データトレース用のホスト選択画面 \n
 * @param	short	nDisoNo \n
 *						I : 表示開始位置 \n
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
 * @see		SelectHost_Init, SelectHost_Select \n
 */
short SetHostInfo( short nDispNo, short nMode )
{
	short	nResult			= 0;			/// 関数の戻り値
	short	nSelectNo		= 0;			/// 選択中ﾎｽﾄ番号
	short	nNo				= 0;			/// 番号
	char	cHostName[20]	= { 0 };		/// ﾎｽﾄ名
	short	nNetwork		= 0;			/// ﾈｯﾄﾜｰｸｱﾄﾞﾚｽ
	short	nNode			= 0;			/// ﾉｰﾄﾞｱﾄﾞﾚｽ
	short	nFlag			= 0;			/// 入力許可ﾌﾗｸﾞ
	short	nIndex			= 0;			/// 選択中ﾎｽﾄのｲﾝﾃﾞｯｸｽ
	short	i				= 0;

	///表示開始位置として不正な値なのでｴﾗｰとする
	if( nDispNo % HOST_DISP_NUM != 0 ){
		return SELECTHOST_ERROR;
	}

	///表示更新する必要がないので更新しない
	if( ( nDispNo == g_nDispNo ) &&	( nMode == SELECTHOST_REFRESH_NORMAL ) ){
		return SELECTHOST_SUCCESS;
	}

	///$TR796から選択中ﾎｽﾄの番号を取得
	VLA_EvntRead( SMEM_OM_TR, AD_HSELECT_WORKNO, 1, ( short* )&nSelectNo );

	///$TRには1～のﾎｽﾄ番号が格納されているため,ﾃﾞｸﾘﾒﾝﾄして扱う
	nSelectNo--;

	///表示可能な分だけﾎｽﾄ情報を取得する
	for( i = 0; i < HOST_DISP_NUM; i++ ){
		///ﾎｽﾄ情報取得し$TRに情報をｾｯﾄする.取得に失敗した場合は｢0｣をｾｯﾄする
		nResult = ( short )ExtGetHostData( ( WORD )i + nDispNo, &g_hostInfo[i] );

			///ﾎｽﾄ有り
		if( nResult == TRUE ){
			nNo				= i + nDispNo + 1;
			nFlag			= 1;
			nNetwork		= g_hostInfo[i].wNetwork;
			nNode			= g_hostInfo[i].wNode;
			WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, g_hostInfo[i].szHostName, -1, cHostName, 17, NULL, NULL );

			if( ( nIndex == 0 )					&&		/// 選択中ﾎｽﾄが見つかっていない
				( i + nDispNo == nSelectNo )	){		/// 現在のﾎｽﾄと選択中ﾎｽﾄが一致
				nIndex = i + 1;
			}

			///ﾎｽﾄ無し
		}else{
			nNo				= 0;
			nFlag			= 0;
			nNetwork		= 0;
			nNode			= 0;
			cHostName[0]	= 0;
			memset( &g_hostInfo[i], 0, sizeof( HOST ) );
		}

		///$TRにﾎｽﾄ情報をｾｯﾄ
		VLA_EvntWrite( SMEM_OM_TR, AD_HSELECT_INPUT + i,			1, ( short* )&nFlag );
		VLA_EvntWrite( SMEM_OM_TR, AD_HSELECT_NO	+ ( i * OFS_HSELECT ),	1, ( short* )&nNo );
		VLA_EvntWrite( SMEM_OM_TR, AD_HSELECT_NET	+ ( i * OFS_HSELECT ),	1, ( short* )&nNetwork );
		VLA_EvntWrite( SMEM_OM_TR, AD_HSELECT_NODE	+ ( i * OFS_HSELECT ),	1, ( short* )&nNode );
		VLA_EvntWrite( SMEM_OM_TR, AD_HSELECT_NAME	+ ( i * OFS_HSELECT ),	8, ( short* )cHostName );
	}

	VLA_EvntWrite( SMEM_OM_TR, AD_HSELECT_SELECT, 1, ( short* )&nIndex );

	g_nDispNo = nDispNo;

	return SELECTHOST_SUCCESS;
}


// **************************************************************************
//   public
// **************************************************************************


/**
 * SelectHost_Initの説明 \n
 * ホスト選択画面初期化処理 \n
 * @param	void*	pvPnlHndl \n
 *						I : ユーザ部品インタフェース構造体 \n
 * @out		short	HOST_DISP_NUM(グローバル変数) \n
 *						表示ホスト数 \n
 * @return	short \n
 *					SELECTHOST_SUCCESS	: 正常終了 \n
 *					SELECTHOST_ERROR	: 異常発生 \n
 * @see		SYSTMENUInit \n
 */
short SelectHost_Init( void* pvPnlHndl )
{
	HOST	host				= { 0 };		/// ﾎｽﾄ情報
	short	nResult				= 0;			/// 関数の戻り値
	short	nDispNo				= 0;			/// 表示開始位置
	short	nSelectNo			= 0;			/// 選択中ﾎｽﾄの番号
	short	nNetwork			= 0;			/// ﾈｯﾄｰﾜｰｸｱﾄﾞﾚｽ
	short	nNode				= 0;			/// ﾉｰﾄﾞｱﾄﾞﾚｽ
	char	cHostName[20]		= { 0 };		/// ﾎｽﾄ名

	if( !pvPnlHndl ){ return SELECTHOST_ERROR; }

	///$TRｸﾘｱ
	Refresh_Sysmem();

	///$TR995から選択中ﾎｽﾄの情報を取得
	VLA_EvntRead( SMEM_OM_TR, AD_HSELECT_SELNO,	1, ( short* )&nSelectNo );

	///未設定の場合,先頭のﾎｽﾄを選択状態にする
	if( nSelectNo == 0 ){ nSelectNo = 1; }

	///選択中のﾎｽﾄ番号に相当するﾎｽﾄが存在しない場合,未設定にする
	nResult = ( short )ExtGetHostData( ( WORD )( nSelectNo - 1 ), &host );
	if( nResult == TRUE ){
		nNetwork	= host.wNetwork;
		nNode		= host.wNode;
		WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, host.szHostName, -1, cHostName, 17, NULL, NULL );
	}else{
		nSelectNo = 0;
	}

	///ﾎｽﾄ番号,ﾈｯﾄﾜｰｸｱﾄﾞﾚｽ,ﾉｰﾄﾞｱﾄﾞﾚｽをﾜｰｸの$TRにｾｯﾄ
	VLA_EvntWrite( SMEM_OM_TR, AD_HSELECT_WORKNO,	1, ( short* )&nSelectNo );
	VLA_EvntWrite( SMEM_OM_TR, AD_HSELECT_WORKNET,	1, ( short* )&nNetwork );
	VLA_EvntWrite( SMEM_OM_TR, AD_HSELECT_WORKNODE,	1, ( short* )&nNode );
	VLA_EvntWrite( SMEM_OM_TR, AD_HSELECT_WORKNAME,	8, ( short* )cHostName );

	///表示開始位置を求める
	nDispNo = ( nSelectNo > 0 ) ? ( nSelectNo - 1 ) / HOST_DISP_NUM * HOST_DISP_NUM : 0;

	///ﾎｽﾄ一覧を画面にｾｯﾄ
	SetHostInfo( nDispNo, SELECTHOST_REFRESH_FORCE );

	return SELECTHOST_SUCCESS;
}

/**
 * SelectHost_Selectの説明 \n
 * ホスト選択処理(データトレース機能用) \n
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
 */
short SelectHost_Select( void* pvPnlHndl )
{
	short	nIndex				= 0;			/// 選択位置
	short	nScroll				= 0;			/// ｽｸﾛｰﾙ量
	short	nSelectNo			= 0;			/// 選択中ﾎｽﾄの番号
	short	nNetwork			= 0;			/// ﾈｯﾄｰﾜｰｸｱﾄﾞﾚｽ
	short	nNode				= 0;			/// ﾉｰﾄﾞｱﾄﾞﾚｽ
	char	cHostName[20]		= { 0 };		/// ﾎｽﾄ名

	if( !pvPnlHndl ){ return SELECTHOST_ERROR; }

	///$TR796から選択されたﾎｽﾄ位置を取得
	VLA_EvntRead( SMEM_OM_TR, AD_HSELECT_SELECT, 1, ( short* )&nIndex );
	if( nIndex < 1 || nIndex > HOST_DISP_MAX ){
		return SELECTHOST_ERROR;
	}
	nIndex--;

	///ｽｸﾛｰﾙ量とﾎｽﾄ位置から選択されたﾎｽﾄ番号を求める
	nScroll		= ( g_nDispNo ) / HOST_DISP_NUM;
	nSelectNo	= ( nScroll * HOST_DISP_NUM ) + nIndex;

	///選択されたﾎｽﾄ情報をﾎｽﾄﾃｰﾌﾞﾙから取得する
	nNetwork	= g_hostInfo[nIndex].wNetwork;
	nNode		= g_hostInfo[nIndex].wNode;

	///$TRには1～のﾎｽﾄ番号を格納するため,ｲﾝｸﾘﾒﾝﾄする
	nSelectNo++;

	///ﾎｽﾄ番号,ﾈｯﾄﾜｰｸｱﾄﾞﾚｽ,ﾉｰﾄﾞｱﾄﾞﾚｽを$TRにｾｯﾄ
	VLA_EvntWrite( SMEM_OM_TR, AD_HSELECT_WORKNO,	1, ( short* )&nSelectNo );
	VLA_EvntWrite( SMEM_OM_TR, AD_HSELECT_WORKNET,	1, ( short* )&nNetwork );
	VLA_EvntWrite( SMEM_OM_TR, AD_HSELECT_WORKNODE,	1, ( short* )&nNode );

	///ﾎｽﾄ名を$TRにｾｯﾄ
	VLA_EvntRead( SMEM_OM_TR, AD_HSELECT_NAME + ( nIndex * OFS_HSELECT ), 8, ( short* )cHostName );
	VLA_EvntWrite( SMEM_OM_TR, AD_HSELECT_WORKNAME,	8, ( short* )cHostName );

	return SELECTHOST_SUCCESS;
}

/**
 * SelectHost_Scrollの説明 \n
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
short SelectHost_Scroll( short nDirection )
{
	HOST	host				= { 0 };		///ﾎｽﾄ情報
	short	nResult				= 0;			///関数の戻り値
	short	nDispNo				= 0;			///表示開始位置

	///上ｽｸﾛｰﾙ
	if( nDirection == SELECTHOST_SCROLL_UP ){
		nDispNo = g_nDispNo - HOST_DISP_NUM;
		if( nDispNo < 0 ){ nDispNo = 0; }
	///下ｽｸﾛｰﾙ
	}else{	///SELECTHOST_SCROLL_DOWN
		nDispNo = g_nDispNo + HOST_DISP_NUM;
		nResult = ( short )ExtGetHostData( ( WORD )nDispNo, &host );
		if( nResult == FALSE ){ nDispNo = g_nDispNo; }
	}

	SetHostInfo( nDispNo, SELECTHOST_REFRESH_NORMAL );

	return SELECTHOST_SUCCESS;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//		CIP通信テスト画面におけるCIPホスト選択用
//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
static short	g_nPageNo_TsCip = 0;				/// CIP通信テストのホスト一覧で表示中の頁番号

/*
 *	ホスト選択画面のページあたりの表示可能行数を求める
 *	画面サイズがQVGA機種の機種は7行、それ以外は8行
 *
 */
static inline short getLinesPerPage_SelectHost_TsCip( void )
{
	short	nScr;

	if( wincmn->getcResolution() == 'Q' ){
		// QVGAの場合
		nScr = 7;
	} else {
		// QVGA以外の場合
		nScr = 8;
	}

	return	nScr;
}

#if 0
	#undef		TRACE4
	#define		TRACE4(x)		printf	x
#endif

static bool isEipHostWithInf( short nHostNo, hostRegInfo& hostInfo )
{
	ConfigData	cfg;
	if ( cfg.getHostInfo( cfg.getHostNumberByIndex(nHostNo), hostInfo ) == 0){
		// このホスト番号のホスト情報が得られなかったので飛ばす
		TRACE4(("isEipHostWithInf#getHostInfo(%d) err\n", nHostNo ));
		return	false;
	}

	if ( hostInfo.protocol != configdata::EIP ){
		return	false;
	}

	return	true;
}


/**
 * SetHostInfo_TsCip \n
 * CIP通信テスト用のホスト一覧を表示する \n
* @param	short	nIniFlag	I : 0以外は画面表示最初、0は２回目以降(スクロールによる再描画) \n
 * @param	short	nMode		I : 表示モード(未使用) \n
 * @out		short	g_nPageNo_TsCip(グローバル変数) \n
 *						表示開始ホスト番号 \n
 * @return	short \n
 *					SELECTHOST_SUCCESS	: 正常終了 \n
 *					SELECTHOST_ERROR	: 異常発生 \n
 * @see		SelectHost_Init, SelectHost_Select \n
 */
short SetHostInfo_TsCip( short nIniFlag, short nMode )
{
	char	cleared20[20];	/// ホスト名空白表示/ホスト選択可否フラグ初期化用
	short	nFlag;			/// 入力許可ﾌﾗｸﾞ
	short	nLineCnt;		/// 今表示している行の番号
	short	nHostNo;		/// ホスト登録テーブルを先頭から検索するためのカウンタ
	short	nHostEip;		/// ホスト登録の先頭からのEIPホストの追い番
	short	nLineMax = getLinesPerPage_SelectHost_TsCip();	//頁あたりの表示行数
	short	nHostPageMin = g_nPageNo_TsCip * nLineMax;

	// ホスト設定ウィンドウをCIP通信テスト用にする
	nFlag = 0;
	VLA_EvntWrite(SMEM_OM_TR,AD_DMSEL_DMN,1,&nFlag);
	nFlag = 1;
	VLA_EvntWrite(SMEM_OM_TR,AD_DMSEL_CIP,1,&nFlag);
	TRACE4(("SetHostInfo_TsCip#set CIP CommTest mode\n" ));

	// ホスト選択行SWの押下状態を解除する
	nFlag = 0;
	VLA_EvntWrite( SMEM_OM_TR, AD_HSELECT_SELECT, 1, &nFlag );
	memset( cleared20, 0, sizeof(cleared20) );
	VLA_EvntWrite(SMEM_OM_TR,AD_DMSELCTRL, 8,(short*)cleared20 );

	ConfigData	cfg;
	if ( nIniFlag != 0 ){
		// ホスト一覧画面が開かれた時は、先頭ページに設定する
		g_nPageNo_TsCip = 0;
		TRACE4(("SetHostInfo_TsCip#set 1st display setting\n" ));
	}

	/// nHostPageMin <= nHostEip < (nHostPageMin + nLineMax) となるホストを表示する

	nHostEip = 0;
	nLineCnt = 0;
	// ページ先頭ホスト番号からページ行数分だけEIPホストを検索
	for ( nHostNo = 0; nHostNo < cfg.getHostNum(); nHostNo++ ){
		hostRegInfo		hostInfo;

		if ( isEipHostWithInf( nHostNo, hostInfo ) ){
			// EIPホストが見つかった
			TRACE4(("SetHostInfo_TsCip#find EIP host(%3d): hostName[%s]\n", nHostNo, hostInfo.name ));

			// 表示開始ホスト番号まで頭出し
			if ( nHostEip++ < nHostPageMin ){
				continue;
			}

			/// 現在表示中頁のホスト番号の範囲 [ nHostPageMin <= nHostEip < (nHostPageMin + nLineMax) ]
			/// を満たすので、このホストの情報を表示する

			// 今の表示行に、ホスト番号、ホスト名を登録
			VLA_EvntWrite(SMEM_OM_TR,AD_DMSELNO  +(nLineCnt*OFS_DMSEL),1,&nHostEip);				//ホストテーブル追い番
			VLA_EvntWrite(SMEM_OM_TR,AD_DMSELNET +(nLineCnt*OFS_DMSEL),1,&nHostNo);					//ホストテーブル番号
			VLA_EvntWrite(SMEM_OM_TR,AD_DMSELHOST+(nLineCnt*OFS_DMSEL),8,(short *)hostInfo.name);	//ホスト名文字列

			// 今の表示行を押下可能にする
			nFlag = 1;
			VLA_EvntWrite(SMEM_OM_TR,AD_DMSELCTRL+nLineCnt,1,&nFlag);

			// 表示行がいっぱいになれば検索を終了する
			if ( nLineMax <= ++nLineCnt ){
				break;
			}
		}
	}

	// ページの残りの行を空白にする
	nHostNo = 0;
	for ( ; nLineCnt < nLineMax; nLineCnt++ ){
		//ホストテーブル番号
		VLA_EvntWrite(SMEM_OM_TR,AD_DMSELNO  +(nLineCnt*OFS_DMSEL),1,&nHostNo);	// 表示用
		VLA_EvntWrite(SMEM_OM_TR,AD_DMSELNET +(nLineCnt*OFS_DMSEL),1,&nHostNo);	// 選択制御用
		//ホスト名文字列
		VLA_EvntWrite(SMEM_OM_TR,AD_DMSELHOST+(nLineCnt*OFS_DMSEL),8,(short *)cleared20);
	}

	return SELECTHOST_SUCCESS;
}


/**
 * SelectHost_Select_TsCipの説明 \n
 * ホスト選択処理(CIP通信テスト用) \n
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
 */
short SelectHost_Select_TsCip( void* pvPnlHndl )
{
	short	nIndex = 0;			/// 選択位置
	short	nHostNo = -1;

	if( !pvPnlHndl ){
		return SELECTHOST_ERROR;
	}

	///$TR796から選択されたﾎｽﾄ位置を取得
	VLA_EvntRead( SMEM_OM_TR, AD_HSELECT_SELECT, 1, ( short* )&nIndex );
	if( nIndex < 1 || HOST_DISP_MAX < nIndex ){
		return SELECTHOST_ERROR;
	}
	nIndex--;

	//ホストテーブル番号を取得
	VLA_EvntRead(SMEM_OM_TR,AD_DMSELNET +(nIndex*OFS_DMSEL),1,&nHostNo);

	ConfigData	cfg;
	hostRegInfo	hostInfo;

	if ( NULL == cfg.getHostTable() ){
		TRACE4(("SelectHost_Select_TsCip#makeHostTable\n" ));
		cfg.makeHostTable();
	}

	if ( cfg.getHostInfo( nHostNo, hostInfo ) == 0){
		// 指定ホスト番号のホスト情報が得られなかった
		TRACE4(("SelectHost_Select_TsCip#cannot get HostTable[%d]\n", nHostNo ));
		return SELECTHOST_SUCCESS;
	}

	TRACE4(("SelectHost_Select_TsCip#Wrt$TR Host[%d][%s] Path[%d]\n", nHostNo, hostInfo.name, hostInfo.cip_Path ));
	VLA_EvntWrite( SMEM_OM_TR, AD_CIP_PATH, 128, ( short* )hostInfo.cip_Path );

	return SELECTHOST_SUCCESS;
}



/**
 * SelectHost_Scroll_TsCipの説明 \n
 * スクロール処理 \n
 * @param	short	nDirection \n
 *						I : スクロール方向 \n
 *							SELECTHOST_SCROLL_UP	: 上方向 \n
 *							SELECTHOST_SCROLL_DOWN  : 下方向 \n
 * @out		short	g_nPageNo_TsCip(グローバル変数) \n
 * @return	short \n
 *					SELECTHOST_SUCCESS	: 正常終了 \n
 *					SELECTHOST_ERROR	: 異常発生 \n
 * @see		SYSTMENUOnEvent \n
 */
short SelectHost_Scroll_TsCip( short nDirection )
{
	if( nDirection == SELECTHOST_SCROLL_UP ){
		///上ｽｸﾛｰﾙ
		if ( g_nPageNo_TsCip == 0 ){
			// 今が先頭頁
			TRACE4(("SelectHost_Scroll_TsCip#down : no host exists\n" ));
			return SELECTHOST_ERROR;
		}

		g_nPageNo_TsCip--;
	}else{	///SELECTHOST_SCROLL_DOWN
		///下ｽｸﾛｰﾙ
		short	tmpHostNo;

		// 現在表示中の頁の最下行に表示されているホスト番号を取得
		short	nLineMax = getLinesPerPage_SelectHost_TsCip();
		VLA_EvntRead(SMEM_OM_TR,AD_DMSELNET+ ((nLineMax-1)*12),1,&tmpHostNo);

		TRACE4(("SelectHost_Scroll_TsCip#down : Last Line HostNo=%d\n", tmpHostNo ));
		if ( 0 == tmpHostNo ){
			// 頁途中で最終CIPホストが表示されているので次頁は存在しない
			TRACE4(("SelectHost_Scroll_TsCip#down : Last CIP Host exists until the last line.\n" ));
			return SELECTHOST_ERROR;
		}

		// 最下行のホスト番号以降のホスト番号にEIPホストが存在するか検索する
		ConfigData	cfg;
		while ( ++tmpHostNo < cfg.getHostNum() ){
			hostRegInfo		hostInfo;
			if ( isEipHostWithInf( tmpHostNo, hostInfo ) ){
				// EIPホストが見つかったので、検索を終了する
				// 頁番号を加算
				g_nPageNo_TsCip++;
				break;
			}
		}

	}
	TRACE4(("SelectHost_Scroll_TsCip#nextPage=%d\n", g_nPageNo_TsCip ));

	// ページ先頭ホスト番号が変化したら、ページ内容を更新
	SetHostInfo_TsCip( 0, SELECTHOST_REFRESH_NORMAL );

	return SELECTHOST_SUCCESS;
}
