// ============================================================================
// @(h) TagCheck.cpp 		ver 00.00 ( 2008.01.30 Nobuhiro Ii )

// @(s)
// Ethernet IP通信のタグ通信機能で、PLC側のTag ListとNS側のTag Listが異なったとき
// System Menuから解決に行きます。
// 本ファイルはそのシステムメニュー関連画面で使用する関数を集めたものです。
//
// 2008.01.30 作成
//
// ============================================================================
// Date: 2018-08-22 ver 2.01 [NSV3 Porting]: Agiliad
// ==========================================================================
//	Header include(基本的にはPNLLD.cppに準じたincludeとなっているが、不要なものは削除済み。)
// ==========================================================================
#define	 _OPT_PROTOS
#include "VlaCommonInclude.h"
#include "AptComDef.h"
#include "mes_common.h"
#include "TagUtl.h"				// g_TagListUseのため必要
#include "TagListUse.h"			// タグリスト参照用
#include "ProtUserFuncRun.h"	// $TR用
#include "TagListRead.h"		// タグリストセットリセット用
#include "TagCheck.h"			// タグ照合関連関数公開のためのヘッダ
#include "TagCheckCommon.h"		// タグ照合共通ヘッダ（エラー表示等）
#include "pnltrend.h"			// TrendProcとの同期のため、必要。
#include "pnlalarm.h"			// TrendProcとの同期のため、必要。
#include "PnlOpelog.h"			// [NSV720]TrendProcとの同期のため、必要。

#ifdef DMALLOC
#include "dmalloc.h"
#endif

// ==========================================================================
//	関数宣言（externのみ） 通常extern関数宣言はTagCheck.hにて行っていますが、
//  illegalな関数のみ、ここで宣言します。
//  本来はどこかのヘッダにて宣言されていてしかるべき関数です。
// ==========================================================================
extern void ChkResetTagCheckFlags();

// ==========================================================================
//	関数宣言（staticのみ）
// ==========================================================================
static	int		tgChkGetInitializeHostNo();
static	int		tgChkCheckNextHostFlag(int, int&);
static	int		tgChkAllHostIsRefreshed(void*, int);
static	int		tgChkSingleHostIsRefreshed(void*, int);
static	int		tgChkGetTagCheckProgress(int);
static	int		tgChkSendTagCheckCommand(void*, int, int*);
static	int		tgChkSendTagCheckCommandToOneHost(void*, int);
static	void	tgChkGetCurrentNumOfTag(int, int*, int*);
static	int		tgChkGetErrorStatus(int);
static	int		tgChkTrendProcIsNecessary();
static	int		tgChkCreateErrorLog(int);
static	void	tgChkChangeResultPanel(void*, int);
static	short	tgChkWriteTrendProcSynchronousFlag(short);
static	int		tgChkSendSbSwConfig(void*);
static	void	tgChkUpdateSbSwMemory(void*);
static	void	tgChkSetFinishStatus();
static	int		tgChkCheckTagList();
static	int		tgChkGetTrendSyncStatus();
static	void	tgChkSetTrendSyncStatus(int);
static	void	tgChkSetRefreshTimeout(int);


// ==========================================================================
//	変数宣言
// ==========================================================================
static	BOOL	gNoNeedToSendFlag=FALSE;						// タグ解決必要なしフラグ(FALSE:送信必要/TRUE:送信終了)
static	BOOL	gNextHostSendFlag=FALSE;							// 解決中のホストが最後のホストフラグ(FALSE:まだ解決の必要なホスト有/TRUE:解決の必要なホスト無し)（通常、起動時のみ利用されます。）
static	int		gTagCheckCommunicationStatus=TGCHK_STATUS_OK;	// タグ解決時の通信エラー発生状況（CProcエラー発生時の処理用）
static	int		gMacroCommunicationStatus=TGCHK_MACRO_OK;		// マクロ通信時の通信エラー状態（マクロ特殊処理用）
static	int		gRefreshDone=0;									// 必ず少なくとも1回以上refreshを実行させるためのフラグ（カウンタ）。
static	int		gTrendProcFlag=TGCHK_TREND_IS_NOT_YET_CHECKED;	// TrendProcが動作しているかどうかを示すフラグ。
static	int		gRefreshCounter=0;								// Refreshの回数を数えて一定回数以上になったら結果表示画面を表示するためのカウンタ。
static	int		gRefreshCounterMax=TGCHK_REFRESH_MAX_COUNT;		// Refreshの回数の一定回数を覚えておくための変数。

extern	CprocMessage::CONFIG_INFO		configInfo;				// SBSW関連の設定が入っているグローバル変数。


///////////////////////////////////////////////////////////////////////////////////////////
/**
 * PNLCheckTagList関数
 * タグ照合の必要があるかどうかを判断する関数です。\n
 * 起動時以外は呼ばないでください。\n
 * 
 * @param	void \n
 * @return	int		TGCHK_NECESSARY:タグ解決が必要 \n
 *					TGCHK_NOT_NECESSARY:タグ解決が不要 \n
 *					TGCHK_TOO_MANY_TAGS:タグ個数が多すぎます \n
 *
 * @see \n
 *
 * @note TrendprocのDummy.cppにも同じ関数があるので変更をかける場合は、両方、変更してください。
 */
int PNLCheckTagList()
{
	int	retValue=TGCHK_NOT_NECESSARY;

	/// 設定的に問題があるケースをチェックします。
	retValue=tgChkCheckTagList();
	if((int)TGCHK_NECESSARY == retValue)
	{	// 設定的に問題が無い場合、タグ解決の必要があるかどうかを確認します。
		if( 0 > g_TagListUse.SearchTagCheckNextHost((int)TGCHK_INIT_ALL_HOST,FALSE,PNLGetAutoRecoveryMode()) )
		{	// TGCHK_INIT_ALL_HOSTを引数で指定したにもかかわらず負の値が返って来るという事は、全て解決できているということ。
			// TrendProcが動作できるように状態フラグをリセット（タグ照合終了状態に戻）します。
			tgChkSetFinishStatus();
			retValue=(int)TGCHK_NOT_NECESSARY;
		}
	}

	return retValue;
}

/**
 * PNLTgChkGetMacroResult \n
 * マクロ実行時のタグ照合エラー状態を返します。
 * @in			void \n
 * @return		int		TGCHK_MACRO_OK \n
 *						TGCHK_MACRO_REVISION_ERROR \n
 * @see		 \n
 * @todo
 */
int		PNLTgChkGetMacroResult()
{
	return	gMacroCommunicationStatus;
}

/**
 * PNLTgChkSetMacroResult \n
 * マクロ実行時のタグ照合エラー状態を保存します。
 * @in		int		macroStatus		マクロ通信時に発生したエラー内容 \n
 * @return	void \n
 * @see		 \n
 * @todo
 */
void	PNLTgChkSetMacroResult(int macroStatus)
{
	gMacroCommunicationStatus=macroStatus;
}

/**
 * PNLTgChkSetCommunicationError \n
 * タグ照合終了時のエラー状態を保存します。
 * @in		int		tagStatus		タグ照合時に発生したエラー内容 \n
 * @return	void \n
 * @see		 \n
 * @todo
 */
void	PNLTgChkSetCommunicationError(int tagStatus)
{
	gTagCheckCommunicationStatus=tagStatus;
}


/**
 * PNLTgChkGetCommunicationError \n
 * タグ照合終了時のエラー状態を返します。
 * @in		void \n
 * @return	int		TGCHK_STATUS_OK \n
 * 					TGCHK_STATUS_ERROR \n
 * @see		 \n
 * @todo
 */
int		PNLTgChkGetCommunicationError()
{
	return gTagCheckCommunicationStatus;
}


/**
 * PNLTgChkDeleteTagCheckResult \n
 * RAMディスク上にある照合結果ファイルを削除します。
 * @in		XXX		XXXXX 	未定（void） \n
 * @out		XXX		XXXXX 	未定（void） \n
 * @return	int 	TGCHK_FINISHED	: 照合不要 \n
 *					TGCHK_NOTYET_FINISHED	: 照合必要 \n
 * @see		 \n
 * @todo
 */
void	PNLTgChkDeleteTagCheckResult()
{
	/// 処理を行う必要があるかどうかチェックします。
	if(TGCHK_NECESSARY != tgChkCheckTagList())
	{
		// タグ解決の必要が無い場合、タグの登録個数が多すぎた場合や、対応してないハードウエアの場合はファイル削除せずに戻ります。
		return;
	}
	// removeはOKなら0をNGなら-1を返しますが、たとえ失敗したとしても、どうにもできないので、そのまま処理を続けます。
	// なお、失敗した時は、前のファイルがそのまま残ります。もしくは壊れたファイルが残ります。
	// その場合、ファイルの読み出しができないので、再度、createされるまで、エラーは表示されなくなります。
	remove((const char*)MAKE_TAGCOMP_PATH_TFNAME);
}


/**
 * PNLTgChkGetTagNameById \n
 * CTagListRead::FindTagForFileのwrapper関数です。ForOmron.cppでTagListRead.hを
 * 読み込めないため、この関数を作成しました。
 * @in		int		nHostNo 	ホストID（HostTable.ini参照） \n
 * @in		DWORD		key 	タグID（TagList.cfg参照） \n
 * @out		char*		tagName タグ名を返すためのバッファ（MIN_CONTENTS_BYTE_SIZE文字数分の領域が必要） \n
 * @return int \n
 *		SUCCESS:				成功 \n
 *		KEY_NOTHING:			キーが存在しない \n
 *		HOST_NOTHING:			ホストが存在しない \n
 * @see		 \n
 * @todo
 */
int PNLTgChkGetTagNameById( int nHostNo, unsigned long key, char *tagName, int nTagNameSize )
{
	CTagListRead	tagListRead;
	WCHAR			wcTagName[MAX_CONTENTS_BYTE_SIZE+1]={0};


	int nRef = tagListRead.FindTag( nHostNo, (DWORD)key, 0, wcTagName, sizeof(wcTagName)/sizeof(WCHAR), false );
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, wcTagName, -1, (LPSTR)tagName, nTagNameSize, NULL, NULL);

	return	nRef;
}


/**
 * PNLTgChkGetHostAndSendTagCheckCommand \n
 * これからTag解決するHost情報を取得し、画面に表示します（$TRに書き込みます）。
 * その後、照合開始コマンドを送信します。
 * 照合が不要な場合は何もせず、返り値を返します。
 * @in		void*	dllHandle 			: DLL handle \n
 * @return	int 	TGCHK_FINISHED	: 照合不要 \n
 *					TGCHK_NOTYET_FINISHED	: 照合必要 \n
 * @see		 \n
 * @todo
 */
int	PNLTgChkGetHostAndSendTagCheckCommand(void* dllHandle)
{
	short			nextButtonFlag=TGCHK_NEXT_BUTTON_DISAPPEAR;

	// 照合を開始しようとするたびにRefreshの回数を数えるカウンタを0に戻します。
	gRefreshCounter=0;
	/// 処理を行う必要があるかどうかチェックします。
	if(TGCHK_NECESSARY != tgChkCheckTagList())
	{
		// 次へボタンを消すためにTRエリアの値をセットします。
		VLA_EvntWrite( SMEM_OM_TR, AD_EIPTAG_NEXT_BUTTON_FLAG, 1, ( short* )&nextButtonFlag );
		return TGCHK_FINISHED;		//[NSV3 Porting]
	}
	int				retValue=0;
	int				counter=0;
	int				hostId=0;
	int				againFlag=0;
	CTagListRead	tagListRead;
	short			trendStopFlag=1;
	short			percentage=0;

	static	BOOL	gStartUpFlag=TRUE;								// 起動時である事を示すフラグ

	/// 起動してから初めて呼ばれたかどうかを確認します。
	if(FALSE != gStartUpFlag)
	{
		/// ただし、ラダーモニタ等から起動された場合はTrendProcを通常時と同じように動作させる必要があるため、初めてであっても変更しません。
		if( FALSE == g_TagListUse.GetInitCompleteFlg() )
		{	//起動時の場合のみ、TrendProcに起動時フラグを知らせて、タグ照合終了後に再登録を実行させないようにします。
			trendStopFlag=-1;
		}
		gStartUpFlag=FALSE;
	}

	/// TrendProcを停止するためのフラグをセットします。書き込みサイズの単位はWORD（16bit）です。
	tgChkWriteTrendProcSynchronousFlag(trendStopFlag);

	/// プログレスバーの進度をリセットします。書き込みサイズの単位はWORD（16bit）です。
	VLA_EvntWrite( SMEM_OM_TR, AD_EIPTAG_PROGRESS_BAR, 1, ( short* )&percentage );

	/// 通信エラー状態をリセットします。
	gTagCheckCommunicationStatus=TGCHK_STATUS_OK;

	/// 次ホスト送信要求フラグをリセットします。
	gNextHostSendFlag=FALSE;
	gNoNeedToSendFlag=FALSE;

	/// タグ照合を行うホストのIDを取得します。
	hostId=tgChkGetInitializeHostNo();
	/// 次ホストフラグが立っているか確認します。
	hostId=tgChkCheckNextHostFlag(hostId,againFlag);
	/// 取得したホストIDが妥当かどうかを確認します。
	if( 0 >= hostId )
	{	// 妥当でない場合は終了フラグを立てて抜けます。
		gNoNeedToSendFlag=TRUE;
		gNextHostSendFlag=TRUE;
		return (int)TGCHK_FINISHED;
	}

	/// 初期化するべきホストIDをセットします。
	g_TagListUse.SetUpdateHostNo( hostId );

	/// タイムアウトをセットします。
	tgChkSetRefreshTimeout(hostId);

	//IOMエリアのタグ照合エラーフラグを確認
	bool bIOMTagCmpErrFlg;
	g_TagListUse.GetIOMTagCmpErrFlag(hostId ,bIOMTagCmpErrFlg);
	
	/// 起動時かどうかを確認します。
	if( FALSE == g_TagListUse.GetInitCompleteFlg() )
	{	// 起動時の場合、全てのホストを初期化します。
		/// 結果表示画面にて次ホストボタンを表示させるためのフラグを立てます。
		nextButtonFlag=TGCHK_NEXT_BUTTON_APPEAR;
		
		//IOMエリアのタグ照合エラーフラグが立っているときはタグリストファイルを読み直さない
		if( ((int)TGCHK_FIRST_HOST_CHECK != againFlag) && (false == bIOMTagCmpErrFlg) )
		{
			//  起動時であっても、初めて照合を行う場合以外は、対象ホストに対してタグリストファイルを読み直して、持っている情報をリセットします。
			tagListRead.RewriteTagList( hostId );
		}
	}
	else
	{	// 特定のホストのみを初期化する場合
		/// 結果表示画面にて次ホストボタンを表示させるためのフラグを落とします。（初期値が0なので、何もしません。）
		//  起動時以外は、対象ホストに対してタグリストファイルを読み直します。
		//IOMエリアのタグ照合エラーフラグが立っているときはタグリストファイルを読み直さない
		if( false == bIOMTagCmpErrFlg )
		{
			tagListRead.RewriteTagList( hostId );
		}
	}
	VLA_EvntWrite( SMEM_OM_TR, AD_EIPTAG_NEXT_BUTTON_FLAG, 1, ( short* )&nextButtonFlag );

	//IOMエリアのタグ照合エラーフラグをおろす
	g_TagListUse.SetIOMTagCmpErrFlag(hostId ,false);
	
	/// タグ解決コマンドのレスポンスが正常かどうかのフラグをリセット
	g_TagListUse.SetTagCmpResponseFlag(hostId, false);
	
	/// ホスト毎にタグ解決のためのコマンドを送信します。
	retValue=tgChkSendTagCheckCommandToOneHost(dllHandle,hostId);

	/// タグ解決コマンド送信できたかどうか確認します。
	if( retValue == TGCHK_FINISHED )
	{	// 失敗した場合
		/// タグ解決不要フラグを立てます。
		gNoNeedToSendFlag=TRUE;
	}

	return retValue;
}


/**
 * PNLTgChkCheckProgressAndUpdatePanel \n
 * タグ解決の進捗情報を確認し、$TR領域を更新します。
 * @in		void*	dllHandle 			: DLL handle \n
 * @return	int 	TGCHK_NOTYET_FINISHED	: タグ解決未終了 \n
 *			int		TGCHK_FINISHED			: タグ解決終了（1ホスト） \n
 *			int		TGCHK_STATUS_OK			: タグ解決終了（正常終了）
 *			int		TGCHK_STATUS_ERROR		: タグ解決終了（エラー）
 *			int		TGCHK_STATUS_PARAM_ERROR: タグ解決終了（ホストIDエラー）
 * @see		 \n
 * @todo
 */
int		PNLTgChkCheckProgressAndUpdatePanel(void* dllHandle)
{
	int				retValue=TGCHK_NOTYET_FINISHED;
	int				hostId=0;
	bool			onTransFlag=false;
	bool			tagCompResponseFlag=false;
	WCHAR			messageBuffer[TGCHK_COMM_STATUS_STR_SIZE];				/* 通信状態を表示するためのテンポラリバッファ。 */


	/// この関数は時計の表示リフレッシュで呼ばれます。つまり1秒間隔で呼ばれます。

		/// 現在のホストIDを取得します。
	hostId=tgChkGetInitializeHostNo();
	
	/// 処理を行う必要があるかどうかチェックします。
	if(TGCHK_NECESSARY != tgChkCheckTagList())
	{
		gTagCheckCommunicationStatus=(int)TGCHK_STATUS_ERROR;
	}
	else
	{	// リフレッシュ処理が必要な場合、呼ばれる度にカウンタを増やします。
		// 一定回数以上になったらタイムアウトとして結果表示画面を表示します。
		// タグ解決コマンドのレスポンスが正常に得られたかどうかのフラグを調べます。
		g_TagListUse.GetTagCmpResponseFlag(hostId ,tagCompResponseFlag);
		if( false == tagCompResponseFlag ){
			gRefreshCounter++;
		}else{
			gRefreshCounter = 0;
			g_TagListUse.SetTagCmpResponseFlag(hostId ,false);// フラグを落とす
		}
		
		if(gRefreshCounterMax < gRefreshCounter)
		{
			gTagCheckCommunicationStatus=(int)TGCHK_STATUS_REFRESH_TIMEOUT;
		}
	}

	/// DLLハンドルからpprgGlobalDataを取り出します。
	PPANEL_RUN_GLOBAL	pprgGlobal=(PPANEL_RUN_GLOBAL)(((PPANEL_USER_DLL)dllHandle)->getprgGlobal());

	/// Refresh毎に表示している通信状態を更新します。
	switch( gTagCheckCommunicationStatus )
	{
		case	TGCHK_STATUS_HOST_IS_DOWNLOADED:		// PLC側が転送中の場合
			/// ここにはもうこないはずですが、念のため通信エラー状態をリセットします。
			gTagCheckCommunicationStatus=TGCHK_STATUS_OK;
			break;
		case	TGCHK_STATUS_AUTO_RECOVERY:	// 通信エラー発生時かつ自動復帰モード時
			// 自動復帰モードの場合、無条件で次のホストを照合にいくようにします。
			gNoNeedToSendFlag=TRUE;
			gNextHostSendFlag=TRUE;
			// 「照合中」を表示させるため、breakはあえて入れません。
		case	TGCHK_STATUS_OK:	// 通信中
			// ホスト設定変更中かどうかを確認します。
			g_TagListUse.GetOnDownloadFlg(hostId,onTransFlag);
			if(onTransFlag)
			{	// ホスト設定変更中の場合
				// 指定IDの文字列を取得します。
				PNLLoadStringGlobal(pprgGlobal, IDS_EIPCOM_TAG_PLCMODIFY_MSG, messageBuffer);
				// ダウンロードエラーが発生していたらカウンタをリセットします。
				gRefreshCounter=0;
			}
			else
			{	// ホスト設定変更中で無い場合
				// 指定IDの文字列を取得します。
				PNLLoadStringGlobal(pprgGlobal, IDS_EIPCOM_TAG_CHECKING_MSG, messageBuffer);
			}
			/// タグ照合を開始するメッセージを画面に表示します。
			VLA_EvntWrite( SMEM_OM_TR, AD_EIPTAG_DISP_COMM_STATE, TGCHK_COMM_STATUS_STR_SIZE, (short*)messageBuffer );
			break;
		case	TGCHK_STATUS_REFRESH_TIMEOUT:
			/// タイムアウトの場合は照合結果表示画面に切り替えます。
			tgChkCreateErrorLog((int)TGCHK_REFRESH_TIMEOUT);
			tgChkChangeResultPanel(dllHandle,(int)SYS_MENU_EIP_TAG_RESULT);
			return TGCHK_STATUS_ERROR;		//[NSV3 Porting]
		default:	// 通信エラー発生時
			/// エラーの場合は照合結果表示画面に切り替えます。
			tgChkChangeResultPanel(dllHandle,(int)SYS_MENU_EIP_TAG_RESULT);
			return TGCHK_STATUS_ERROR;		//[NSV3 Porting]
	}

	/// タイムアウトをセットします。
	tgChkSetRefreshTimeout(hostId);

	/// 起動時かどうかを確認します。
	if( FALSE == g_TagListUse.GetInitCompleteFlg() )
	{	// 起動時なら全ホストに対してタグ解決進捗を確認します。
		retValue = tgChkAllHostIsRefreshed(dllHandle, hostId);
	}
	else
	{	// 1ホストに対してタグ解決進捗を確認する場合
		retValue = tgChkSingleHostIsRefreshed(dllHandle, hostId);
	}

	return retValue;
}


/**
 * tgChkAllHostIsRefreshed \n
 * タグ解決の進捗情報を確認し、$TR領域を更新します。
 * 1ホストに対しての解決が終了したら、他に解決が必要なホストがあるかどうかを確認し、
 * ある場合にはタグ解決コマンドを送信します。
 * なお、この関数はTagChkGetInitializeHostNo()の返り値がTGCHK_INIT_ALL_HOSTの時のみ使用可能です。
 * @in		void*	dllHandle 			: DLL handle \n
 *			int		hostId		: 初期化されるホストのID	\n
 * @return	int 	TGCHK_NOTYET_FINISHED	: タグ解決未終了 \n
 *			int		TGCHK_FINISHED			: タグ解決終了（1ホスト） \n
 *			int		TGCHK_STATUS_OK			: タグ解決終了（正常終了）
 *			int		TGCHK_STATUS_ERROR		: タグ解決終了（エラー）
 *			int		TGCHK_STATUS_PARAM_ERROR: タグ解決終了（ホストIDエラー）
 * @see		 \n
 * @todo 1.	2011.02.14 [NSV850] EIP接続時にPLC初期化しない機能が動作しない件を修正
 */
static	int	tgChkAllHostIsRefreshed(void* dllHandle, int hostId)
{
	int retValue=0;		// 返り値判定用テンポラリ
	short			trendFlag=0;				// TrendProcに対するフラグとして使いまわします。
	PPANEL_RUN_GLOBAL	pprgGlobal = ( PPANEL_RUN_GLOBAL )( ( ( PPANEL_USER_DLL )dllHandle )->getprgGlobal() );


	/// 照合中フラグを確認します。照合中の時のみ、進捗確認を行います。
	/// 照合中フラグはシステムメニューに入る前にセット（1）され、この関数内でタグ照合終了時にリセット（0）されます。
	trendFlag = (short)tgChkGetTrendSyncStatus();
	if(TGCHK_STATE_NOCHECK == trendFlag)								// TrendProcのモニタ再登録が終了した
	{
		/// 最初の1回目は絶対に画面切替しません。画面切替時に少なくとも1回はRefreshを実行させるためです。
		if( 1 <= (gRefreshDone++) )
		{
			/// CProcのタグ照合中フラグを落とします。
			ChkResetTagCheckFlags();
			/// 通常運転に戻ります。
			// todo 1. 
			if( pprgGlobal->getsbswinit() == 1 || pprgGlobal->getNexTSPLCCheck()  ){
				// 通信チェックが必要な場合はConnecting画面に戻る。
				tgChkChangeResultPanel( dllHandle, ( int )IDOL_PANEL_NO );
			}else{
				// 通信チェックが不要な場合は前の画面に戻る。
				tgChkChangeResultPanel( dllHandle, ( int )0 );
			}
			gRefreshDone=0;
			/// タグ解決終了フラグをタグリストに対して立てます。
			g_TagListUse.SetInitCompleteFlg(TRUE);
		}
		return TGCHK_FINISHED;
	}

	/// TagList（共有メモリ）から解決進捗情報を取得します。
	retValue=tgChkGetTagCheckProgress(hostId);
	/// TrendProcの常時モニタ再登録終了待ち確認
	if(TGCHK_STATE_WAITING_TREND == trendFlag)
	{	// 再登録終了待ちならプログレスバーだけ更新して戻ります。
		return TGCHK_FINISHED;
	}

	/// タグ解決（1Host）が終了しているか、確認します。
	if( TGCHK_FINISHED == retValue )	/*終了してる？*/
	{	//  タグ解決が終了している場合
		/// 転送不要フラグを落とします。
		gNoNeedToSendFlag=FALSE;
		/// 全タグ照合中にエラーがあったかどうか確認します。
		retValue=tgChkGetErrorStatus(hostId);
		if( (TGCHK_STATUS_OK != retValue)									// エラーがあった場合（コマンド送受信終了して終了フラグが立ってない場合）
		&&  ( FALSE == gNextHostSendFlag )									// コマンド送信して、かつ、結果表示画面で次ホストを指定されて無い場合。
		&&  (TGCHK_STATUS_AUTO_RECOVERY != gTagCheckCommunicationStatus) )	// 自動復帰モードでも、通信エラーでも無い場合
		{	// 照合結果の表示が必要な場合
			/// エラー内容をチェックします。
			if(TGCHK_STATUS_ERROR == gTagCheckCommunicationStatus)
			{	// 通信エラーだった場合、通信エラーフラグをセットします。
				g_TagListUse.SetSignalErrFlg(hostId,TRUE);
			}
			/// 照合結果表示画面に切り替えます。
			tgChkChangeResultPanel(dllHandle,(int)SYS_MENU_EIP_TAG_RESULT);
		}
		else
		{	// 照合結果の表示が不要な場合
			BOOL	errorFlag=FALSE;	// エラー状態はdefaultがfalseとします。
			if(TGCHK_STATUS_AUTO_RECOVERY == gTagCheckCommunicationStatus)
			{	// 自動復帰モードでelseにきた場合
				errorFlag=TRUE;
			}
			else
			{	// 通信エラーでelseに来た場合
				
			}
			// 通信エラーフラグをセットします。
			g_TagListUse.SetSignalErrFlg(hostId,errorFlag);
			/// タグ解決の必要なホストがあるかどうか確認します。(通信エラーのホストは無視します。)
			hostId = g_TagListUse.SearchTagCheckNextHost(hostId,TRUE,PNLGetAutoRecoveryMode());
			if( 0 >= hostId)
			{	// 全て解決した場合
				// SBSWCONFIGを送信します。
				tgChkSendSbSwConfig(dllHandle);

				// タグ照合終了フラグを立てます。
				tgChkSetFinishStatus();
			}
			else
			{	// 未解決のホストがある場合
				/// 初期化するべきホストIDをセットします。
				g_TagListUse.SetUpdateHostNo( hostId );
				/// 次のホストに対してコマンドを送信します。
				retValue=PNLTgChkGetHostAndSendTagCheckCommand(dllHandle);
				/// タグ解決コマンド送信できたかどうか確認します。
				if( TGCHK_FINISHED == retValue )
				{	// 失敗した場合
					/// タグ解決不要フラグを立てます。
					gNoNeedToSendFlag=TRUE;
				}
			}
		}
	}
	else if( TGCHK_TRY_AGAIN == retValue )
	{
		//タグ照合結果をリセット
		remove((const char*)MAKE_TAGCOMP_PATH_TFNAME);
		/// タグ解決コマンドを再度送信します。
		retValue=PNLTgChkGetHostAndSendTagCheckCommand(dllHandle);
	}

	/// タグ解決終了していないなら、そのまま抜けます。
	return retValue;
}


/**
 * tgChkSingleHostIsRefreshed \n
 * タグ解決の進捗情報を確認し、$TR領域を更新します。
 * 引数で指定された、1ホストに対してのみ処理を行います。
 * なお、この関数はTagChkGetInitializeHostNo()の返り値がTGCHK_INIT_ALL_HOST以外の時のみ使用可能です。
 * @in		void*	dllHandle 			: DLL handle \n
 *			int		hostId		: 初期化されるホストのID	\n
 * @return	int 	TGCHK_NOTYET_FINISHED	: タグ解決未終了 \n
 *			int		TGCHK_FINISHED			: タグ解決終了（1ホスト） \n
 *			int		TGCHK_STATUS_OK			: タグ解決終了（正常終了）
 *			int		TGCHK_STATUS_ERROR		: タグ解決終了（エラー）
 *			int		TGCHK_STATUS_PARAM_ERROR: タグ解決終了（ホストIDエラー）
 * @see		 \n
 * @todo 1.	2011.02.14 [NSV850] EIP接続時にPLC初期化しない機能が動作しない件を修正
 */
int	tgChkSingleHostIsRefreshed(void* dllHandle, int hostId)
{
	int		retValue=0;		// 返り値判定用テンポラリ
	short	trendFlag=0;	// TrendProcに対するフラグとして使いまわします。
	PPANEL_RUN_GLOBAL	pprgGlobal = ( PPANEL_RUN_GLOBAL )( ( ( PPANEL_USER_DLL )dllHandle )->getprgGlobal() );


	/// 照合中フラグを確認します。照合中の時のみ、進捗確認を行います。
	/// 照合中フラグはシステムメニューに入る前にセット（1）され、この関数内でタグ照合終了時にリセット（0）されます。
	trendFlag = (short)tgChkGetTrendSyncStatus();
	if(TGCHK_STATE_NOCHECK == trendFlag)								// TrendProcのモニタ再登録が終了した
	{
		/// 最初の1回目は絶対に画面切替しません。画面切替時に少なくとも1回はRefreshを実行させるためです。
		if( 1 <= (gRefreshDone++) )
		{
			/// CProcのタグ照合中フラグを落とします。
			ChkResetTagCheckFlags();
			/// 通常運転に戻ります。
			if( pprgGlobal->getsbswinit() == 1 || pprgGlobal->getNexTSPLCCheck()  ){
				// 通信チェックが必要な場合はConnecting画面に戻る。
				tgChkChangeResultPanel( dllHandle, ( int )IDOL_PANEL_NO );
			}else{
				// 通信チェックが不要な場合は前の画面に戻る。
				tgChkChangeResultPanel( dllHandle, ( int )0 );
			}
			gRefreshDone=0;
			/// Singleの場合、タグ解決終了フラグは既に立っているはずなので、ここで立てる必要はありません。
		}
		return TGCHK_FINISHED;
	}

	/// TagList（共有メモリ）から解決進捗情報を取得します。
	retValue=tgChkGetTagCheckProgress(hostId);

	/// TrendProcの常時モニタ再登録終了待ち確認
	if(TGCHK_STATE_WAITING_TREND == trendFlag)
	{	// 再登録終了待ちならプログレスバーだけ更新して戻ります。
		return TGCHK_FINISHED;
	}

	/// タグ解決（1Host）が終了しているか、確認します。
	if( TGCHK_FINISHED == retValue )	/*終了してる？*/
	{	//  タグ解決が終了している場合
		/// 転送不要フラグを落とします。
		gNoNeedToSendFlag=FALSE;
		/// 全タグ照合中にエラーがあったかどうか確認します。
		retValue=tgChkGetErrorStatus(hostId);
		if( (TGCHK_STATUS_OK != retValue)									// エラーがあった場合
		&&  (TGCHK_STATUS_AUTO_RECOVERY != gTagCheckCommunicationStatus) )	// 自動復帰モードで無い場合
		{	// 照合結果の表示が必要な場合
			if(TGCHK_STATUS_ERROR == gTagCheckCommunicationStatus)
			{	// 通信エラーだった場合、通信エラーフラグをセットします。
				g_TagListUse.SetSignalErrFlg(hostId,TRUE);
			}
			/// 照合結果表示画面に切り替えます。
			tgChkChangeResultPanel(dllHandle,(int)SYS_MENU_EIP_TAG_RESULT);
		}
		else
		{	// 照合結果の表示が不要な場合
			BOOL	errorFlag=FALSE;	// エラー状態はdefaultがfalseとします。
			if(TGCHK_STATUS_AUTO_RECOVERY == gTagCheckCommunicationStatus)
			{	// 自動復帰モードでelseにきた場合
				errorFlag=TRUE;
			}
			else
			{	// 通信エラーでelseに来た場合
				
			}
			// 通信エラーフラグをセットします。
			g_TagListUse.SetSignalErrFlg(hostId,errorFlag);

			// SBSWCONFIGを送信します。
			tgChkSendSbSwConfig(dllHandle);

			// タグ照合終了フラグを立てます。
			tgChkSetFinishStatus();
		}
	}
	else if( TGCHK_TRY_AGAIN == retValue )
	{
		//タグ照合結果をリセット
		remove((const char*)MAKE_TAGCOMP_PATH_TFNAME);
		/// タグ解決コマンドを再度送信します。
		retValue=PNLTgChkGetHostAndSendTagCheckCommand(dllHandle);
	}
	/// タグ解決終了していないなら、そのまま抜けます。
	return retValue;
}


/**
 * tgChkGetInitializeHostNo \n
 * 初期化するべきホストのIDを取得します。
 * 0が返ってきた場合、タグ照合時のエラー状態を取得します。
 * @in		void \n
 * @return	int				その番号のホストを初期化	\n
 * @see		 \n
 * @todo
 */
static	int	tgChkGetInitializeHostNo()
{
	int	hostId=(int)TGCHK_INIT_ALL_HOST;


	/// TagListから初期化すべきホストのIDを取得します。
	hostId=g_TagListUse.GetUpdateHostNo();
	if((int)TGCHK_INIT_ALL_HOST == hostId)
	{	/// 起動時初めて呼ばれた場合
		/// タグ解決するホストIDを取得します。
		hostId = g_TagListUse.SearchTagCheckNextHost(hostId,TRUE,PNLGetAutoRecoveryMode());
		/// 初期化するべきホストIDをセットします。
		g_TagListUse.SetUpdateHostNo( hostId );
	}
	return hostId;
}


/**
 * tgChkCheckNextHostFlag \n
 * 次ホストフラグが立っているかどうかを確認し、たっている場合は次のホストIDを取得します。
 * $TR（AD_EIPTAG_CHECK_AGAIN_STATE）の値にしたがって、そのまま同じホストIDを返すか、次のホストIDを返すかを変更します。
 * @in		int				検索を開始するホストID \n
 * @out		&int			再照合フラグ \n
 * @return	int				これからタグ解決を行うホストのID	\n
 * @see		 \n
 * @todo
 */
static	int	tgChkCheckNextHostFlag(int hostId, int& againFlag)
{
	short			nextHostFlag=0;				// タグ照合結果画面から再照合をかけられた時に、同じ画面から再開するか次の画面から再開するかを決めるフラグです。


	/// もし次ホストからの照合を指定されているのであれば、indexをインクリメントします。
	VLA_EvntRead( SMEM_OM_TR, AD_EIPTAG_CHECK_AGAIN_STATE, 1, ( short* )&nextHostFlag );

	/// 結果表示画面で指定された内容を上に返すため、保存します。
	againFlag=(int)nextHostFlag;

	/// 指定された内容を実行します。
	switch(nextHostFlag)
	{
	case TGCHK_NEXT_HOST_CHECK:
		// 次のホストを指定されているので、次のホストを取得します。
		hostId = g_TagListUse.SearchTagCheckNextHost(hostId,TRUE,PNLGetAutoRecoveryMode());
		// 次へフラグが立ちっぱなしだと、複数のホストの場合に全てのホストに対して次ホスト検索してしまうため、
		// TRエリアのフラグを「再照合」に書き換えます。
		// そのため、ここにbreakは置きません。
		// なお、次へフラグが立つのは結果表示画面で次へ指定された時のみです。
	default:
		// 1回でもタグ照合を行った場合、Rewriteを実行するよう、AD_EIPTAG_CHECK_AGAIN_STATEにTGCHK_SAME_HOST_CHECKを書き込みます。
		nextHostFlag=TGCHK_SAME_HOST_CHECK;
		VLA_EvntWrite( SMEM_OM_TR, AD_EIPTAG_CHECK_AGAIN_STATE, 1, ( short* )&nextHostFlag );
	case TGCHK_SAME_HOST_CHECK:
		// この場合、既に結果表示画面でTGCHK_SAME_HOST_CHECKが書き込まれているので、何もしません。
	case TGCHK_FIRST_HOST_CHECK:
		// この場合、初めて呼ばれた場合なので、何もしません。なので、この後、Rewriteも実行されません。
		break;
	}

	return hostId;
}


/**
 * tgChkGetTagCheckProgress \n
 * TagList（共有メモリ）から解決進捗情報を取得します。
 * と同時にプログレスバーも進めます。
 * @in		int		hostId 	タグリストのホストID \n
 * @out		XXX		XXXXX 	未定（void） \n
 * @return	int 	XXXXX	: 未定（void） \n
 *					XXXXX	: 未定（void） \n
 * @see		 \n
 * @todo
 */
static	int	tgChkGetTagCheckProgress(int hostId)
{
	int	retValue=TGCHK_NOTYET_FINISHED;
	int	allTag=0;
	int	currentTag=0;
	short	percentage=0;
	bool	bIOMTagCmpErrFlg=false;

	/// 共有メモリからCurrentの値とAllの値を取得します。
	tgChkGetCurrentNumOfTag(hostId,&currentTag,&allTag);
	/// CurrentとAllが同じかどうかを確認します。もしくは解決不要フラグが立っているか確認します。
	if((currentTag >= allTag) || (TRUE == gNoNeedToSendFlag))
	{	// 現在値とチェックするべきタグの個数が同じか、現在値の方が大きい（通常ありえない）場合
		int	errStatus=tgChkGetErrorStatus(hostId);//IOMエリア以外のエラー確認;
		g_TagListUse.GetIOMTagCmpErrFlag(hostId ,bIOMTagCmpErrFlg);//IOMエリアのタグ再照合の要否確認
		if((true == bIOMTagCmpErrFlg) && (TGCHK_STATUS_OK == errStatus)){
			/// %は更新しない。
			retValue = TGCHK_TRY_AGAIN;
			g_TagListUse.ResetTagCmpNum( hostId );
		}
		else
		{
			/// %は100になります。
			percentage=TGCHK_PROGRESS_FINISHED;
			retValue=TGCHK_FINISHED;
		}
	}
	else
	{	// 現在値とチェックするべきタグの個数が異なる場合
		/// %を計算で求めます。
		percentage=(short)((currentTag*100)/allTag);
		retValue=TGCHK_NOTYET_FINISHED;
	}

	/// $TRに設定します。書き込みサイズの単位はWORD（16bit）です。
	VLA_EvntWrite( SMEM_OM_TR, AD_EIPTAG_PROGRESS_BAR, 1, ( short* )&percentage );

	return retValue;
}


/**
 * tgChkSendTagCheckCommand \n
 * タグ解決開始のコマンドを送付します。
 * コマンドを送付するだけなので、通常はNOT_YET_FINISHEDを返します。
 * この関数の仕様上、複数ホストに対してタグ解決コマンドを送信することも可能です。
 * @in		void*	dllHandle 			: DLL handle \n
 * 			int		numOfHost 	タグ解決を行うホストの個数 \n
 *			char*	hostIdBuffer	ホスト個数分のIDが入ったバッファの先頭アドレス \n
 * @return	int		TGCHK_FINISHED：タグ解決が終了（エラー時）	\n
 * 					TGCHK_NOTYET_FINISHED：タグ解決が未終了（正常時）	\n
 * @see		 \n
 * @todo
 */
static	int	tgChkSendTagCheckCommand(void* dllHandle, int numOfHost, int* hostIdBuffer)
{
	//	タグ照合開始メッセージの送信
	int iRet;
	char	hostId=(char)(*hostIdBuffer);
	iRet = VLA_ExSendMsg(0, 0, CMD_TAGCHECK, CMD_TAGCHECK, 0, sizeof(BYTE)*numOfHost, (char*)&hostId, 0, 0 );
	if ( iRet != 0 )
	{	// 送信失敗した場合、終了フラグを返す。
		return TGCHK_FINISHED;
	}

	PPANEL_USER_DLL ppudData=(PPANEL_USER_DLL)dllHandle;		/* 関数の途中で変数を取らないようにする 2000.12.07 */
	ULONG	responseResult=0;
	ULONG	resposeSequence=0;
	ULONG	responseBuffSize=0;
	char	acRet[16];

	//	タグ照合開始メッセージの終了通知の受信
	iRet = VLA_ExRecvMsg(
					ppudData,			// ﾊﾝﾄﾞﾙのﾎﾟｲﾝﾀｰ
					CMD_TAGCHECK,			// CM ID
					&responseResult,			// 結果
					&resposeSequence,			// ｼｰｹﾝｽ番号
					&responseBuffSize,			// ﾚｽﾎﾟﾝｽﾊﾞｯﾌｧｻｲｽﾞ 
					&(acRet[0]),			// ﾚｽﾎﾟﾝｽﾊﾞｯﾌｧ 
					0 );		// ﾀｲﾑｱｳﾄ(使用せず) ==>プロセス番号に使用 Ver6対策

	if ( iRet != 0 )
	{	// 送信失敗した場合、終了フラグを返す。
		return TGCHK_FINISHED;
	}

	return TGCHK_NOTYET_FINISHED;
}


/**
 * tgChkSendTagCheckCommandToOneHost \n
 * タグ解決開始のコマンドを１ホストに対して送付します。
 * @in		void*	dllHandle 			: DLL handle \n
 * 			int		hostId 	タグ解決を行うホストID \n
 * @return	int		TGCHK_FINISHED：タグ解決が終了（エラー時）	\n
 * 					TGCHK_NOTYET_FINISHED：タグ解決が未終了（正常時）	\n
 * @see		 \n
 * @todo
 */
static	int	tgChkSendTagCheckCommandToOneHost(void* dllHandle, int hostId)
{
	int			retValue=0;
	HOST		hData;

	/// ホスト情報を取得します。引数のhostIdはWORD(unsigned)拡張なのでマスクは必要ありません。
	ExtGetHostName((WORD)hostId,&hData);

	/// 取得したホスト名を$TRに設定することで、画面上にホスト名を表示します。
	VLA_EvntWrite( SMEM_OM_TR, AD_EIPTAG_HOST_NAME, TGCHK_LENGTH_OF_HOST_NAME, ( short* )hData.szHostName );

	/// タグ解決のためのコマンドを1ホストに対して送信します。
	retValue=tgChkSendTagCheckCommand(dllHandle,1,&hostId);

	return	retValue;
}


/**
 * tgChkGetCurrentNumOfTag \n
 * 照合終了したタグの個数と照合しなければならないタグの個数をタグリスト
 * （共有メモリ）より取得します。
 * @in		int		hostId		取得対象となるホストのID \n
 * @in		int*	pcurrentTag 現在の解決数を入れるためのポインタ \n
 * @in		int*	pallTag 	全タグ数を入れるためのポインタ \n
 * @out		int*	現在終了したタグ個数 \n
 * @out		int*	照合される全てのタグ個数 \n
 * @return	void	\n
 * @see		 \n
 * @todo
 */
static	void	tgChkGetCurrentNumOfTag(int hostId, int* pcurrentTag, int* pallTag)
{
	int	retValue=0;


	/// 解決するべき全タグ数をTagListより取得します。
	retValue=g_TagListUse.GetTagNum((int)( hostId ), *pallTag);
	if(HOST_NOTHING==retValue)
	{	// もし、指定のホストが存在していなかった場合、全ホスト数と現在の解決数を同じにすることで、タグ解決を終了します。
		*pcurrentTag=*pallTag;
		return;
	}

	/// 現在、解決の終わっているタグの個数を取得します。
	retValue=g_TagListUse.GetTagCmpNum(hostId, *pcurrentTag);
	if(HOST_NOTHING==retValue)
	{	// もし、指定のホストが存在していなかった場合、全ホスト数と現在の解決数を同じにすることで、タグ解決を終了します。
		*pcurrentTag=*pallTag;
	}
}


/**
 * tgChkGetErrorStatus \n
 * タグ照合時のエラー状態を取得します。
 * 必ずタグ照合が終了していることを確認した後に呼び出してください。
 * @in		int		hostId			 	チェック対象となるホストID \n
 * @return	int 	TGCHK_STATUS_ERROR	: エラーあり \n
 *					TGCHK_STATUS_OK		: エラーなし \n
 * @see		 \n
 * @todo
 */
static	int	tgChkGetErrorStatus(int hostId)
{
	int retError=TGCHK_STATUS_ERROR;
	bool	changeFlag=FALSE;


	/// 完了フラグを確認します。
	retError=g_TagListUse.GetTagChangeCompleteFlg( hostId, changeFlag );
	if(HOST_NOTHING==retError)
	{	// 対象となるホストが無かった場合
		/// エラーとして扱います。
		retError=TGCHK_STATUS_PARAM_ERROR;
	}
	else
	{	// 対象となるホストがあった場合
		/// 取得した完了フラグをチェックします。
		if(FALSE==changeFlag)
		{	// 完了フラグがたっていなかった場合
			/// エラーが発生していたものとして扱う。
			retError=TGCHK_STATUS_ERROR;
		}
		else
		{	// 完了フラグが立っていた場合
			/// エラーは無かったものとして扱います。
			retError=TGCHK_STATUS_OK;
		}
	}
	return retError;
}


/**
 * tgChkTrendProcIsNecessary \n
 * TrendProcが動作しているかどうか（要不要）を確認します。
 * 常時モニタの必要が無い場合はTrendProcは動作していません。
 * 最初に呼ばれた時のみ、Trend動作が必要かどうか、設定ファイルをチェックする
 * ことで、判別します。
 * 一度、必要と判断されたら、電源断やリセットされるまで必要なままとなります。
 * @in		void	\n
 * @return	int 	TGCHK_STATUS_ERROR	: TrendProcが不要(動作していない) \n
 *					TGCHK_STATUS_OK		: TrendProcが必要(動作中) \n
 * @see		 \n
 * @todo 1.	2010.10.17 [NSV850] NEXトラブルシュータ対応
 */
static	int	tgChkTrendProcIsNecessary()
{
	int retValue=TGCHK_STATUS_ERROR;
	CHAR 	szFullpath[_MAX_PATH+1];
	BOOL	bUseTrend = FALSE;

	/// 確認状況をチェックします。
	switch(gTrendProcFlag)
	{
		case	TGCHK_TREND_IS_NOT_YET_CHECKED:		// 初めて確認する場合、設定ファイルを確認して、存在すれば「必要」をセットします。
			/// Datalog、Alarm、操作logの設定ファイルがあるかどうかを確認します。
			memset(szFullpath,0,_MAX_PATH+1);
			// トレンドファイル確認
			sprintf(szFullpath, "%s", FromPathCheck(MAKE_TREND_PATH_FNAME,0));
			if(0 == access(szFullpath, 00))
			{	// 設定ファイルが存在している場合、フラグをセットします。
				bUseTrend = TRUE;
			}
			// アラームファイル確認
			memset(szFullpath,0,_MAX_PATH+1);
			sprintf(szFullpath, "%s", FromPathCheck(MAKE_ALARM_PATH_FNAME,0));
			if(0 == access(szFullpath, 00))
			{	// 設定ファイルが存在している場合、フラグをセットします。
				bUseTrend = TRUE;
			}
			// [NSV720]ユーザ操作ログ設定ファイル確認  2008.3.11
			memset(szFullpath,0,_MAX_PATH+1);
			sprintf(szFullpath, "%s", FromPathCheck(MAKE_USEROPELOG_PATH_FNAME,0));
			if(0 == access(szFullpath, 00))
			{	// 設定ファイルが存在している場合、フラグをセットします。
				bUseTrend = TRUE;
			}
			// todo 1.
			memset(szFullpath,0,_MAX_PATH+1);
			strcpy( szFullpath, TBSHOOT_CFG_FILE );
			if(0 == access(szFullpath, 00))
			{	// 設定ファイルが存在している場合、フラグをセットします。
				bUseTrend = TRUE;
			}
			
			/// チェックした結果を確認します。
			if(FALSE == bUseTrend)
			{	// ないならTGCHK_TREND_IS_NOT_WORKINGをセットします。
				gTrendProcFlag=TGCHK_TREND_IS_NOT_WORKING;
				retValue=TGCHK_STATUS_ERROR;
			}
			else
			{	// どれかひとつでもあるならTGCHK_TREND_IS_WORKINGをセットします。
				gTrendProcFlag=TGCHK_TREND_IS_WORKING;
				retValue=TGCHK_STATUS_OK;
			}
			break;
		case	TGCHK_TREND_IS_WORKING:				// 必要である場合。
			/// 動作中を返します。
			retValue=TGCHK_STATUS_OK;
			break;
		case	TGCHK_TREND_IS_NOT_WORKING:			// 不要の場合。
		default:
			/// 未動作（初期値）を返します。（何もしません。）
			break;
	}
	return retValue;
}

/**
 * tgChkCreateErrorLog \n
 * タグ設定に問題があるときにその内容をファイルに出力します。
 * 最大登録可能個数より多い個数のタグが登録されていた場合、
 * タグに対応していないハードの場合、呼ばれます。
 * @in		int			タグチェックのエラーコード：TGCHK_TOO_MANY_TAGS（タグ個数が多すぎる） \n
 * 						タグチェックのエラーコード：TGCHK_TAG_IS_NOT_SUPPORTED（タグ変数をサポートしていない） \n
 * @return	int		 TGCHK_STATUS_OK	：ファイルに書込みOK \n
 * 					 TGCHK_STATUS_ERROR	：ファイルに書込みNG \n
 * @see		 \n
 * @todo
 */
static	int	tgChkCreateErrorLog(int erorCode)
{
	static	BOOL	gFileIsCreated=FALSE;	// ファイルが作成されたらこのフラグを立てます。
	int	hostId=(int)IGNORE_TAG;
	int	tagId=(int)IGNORE_TAG;
	int	generalCode=(int)IGNORE_TAG;
	int	additionalCode=(int)IGNORE_TAG;


	// この関数が呼ばれる場合は致命的な場合なので、一度エラーファイルを作成したら、電源を切るまで2度とエラーファイルは作成しません。
	if(FALSE != gFileIsCreated)
	{
		return TGCHK_STATUS_OK;
	}

	switch(erorCode)
	{
	case TGCHK_TOO_MANY_TAGS:			// タグの数が多すぎます。画面データを変更して再度転送してください。
		erorCode=(int)TOO_MANY_TAGS;
		break;
	case TGCHK_PROJECT_DATA_IS_NOT_FOUND:	// プロジェクトデータが見つかりません。プロジェクトデータを再度転送してください。
		erorCode=(int)NO_TAG_PROJECT;
		break;
	case TGCHK_REFRESH_TIMEOUT:			// タグ照合に時間がかかりすぎています。
		erorCode=(int)TAG_COMM_ERROR;
		hostId=g_TagListUse.GetUpdateHostNo();		// TagListから初期化すべきホストのIDを取得します。
		generalCode=0;							// General Codeは表示させないように0にしておきます。
		additionalCode=0;						// Additional Codeは表示させないように0にしておきます。
		break;
	case TGCHK_TAG_IS_NOT_SUPPORTED:	// 対応してないハードウエアです。そもそも画面データを転送しないでください。
	default:							// それ以外の予期しないエラーです。通常、ありえませんが、もし上記以外の引数がきた場合は、未対応ハードのエラーメッセージを表示します。
		erorCode=(int)TAG_NOT_SUPPORT;
		break;
	}

	FILE *fp;

	/// ファイルを新規作成します。古いファイルがあった場合、上書きします。
	fp = fopen( MAKE_TAGCOMP_PATH_TFNAME, "w");
	if( fp ==NULL )
	{
		return TGCHK_STATUS_ERROR;
	}

	/// タグが多すぎるエラーを書き込みます。
	if(0 > fprintf( fp, "%d,%d,%d,%d,%d\n", hostId, tagId, erorCode, generalCode, additionalCode ))
	{	//書込みエラーが発生した場合
		/// ファイルをCloseします。
		fclose(fp);
		// ファイルが作成されてないので、作成済みフラグは立てません。
		return TGCHK_STATUS_ERROR;
	}

	/// ファイルをCloseします。
	fclose(fp);
	// 失敗した場合、EOFを返しますが、それで何か処理ができるわけでもないので、ここでエラーは見ません。

	/// ファイル作成したフラグを立てます。
	gFileIsCreated=TRUE;

	return TGCHK_STATUS_OK;
}

/**
 * tgChkChangeResultPanel \n
 * タグ照合結果や通常運転画面に切り替えるためのメッセージを送信します。
 * @in		void*	dllHandle 			: DLL handle \n
 *			int		panelNo				: 切替先の画面番号 \n
 * @return	int		 TGCHK_STATUS_OK	：ファイルに書込みOK \n
 * 					 TGCHK_STATUS_ERROR	：ファイルに書込みNG \n
 * @see		 \n
 * @todo
 */
static	void	tgChkChangeResultPanel(void* dllHandle, int panelNo)
{
	PPANEL_RUN_GLOBAL	pprgGlobal=(PPANEL_RUN_GLOBAL)(((PPANEL_USER_DLL)dllHandle)->getprgGlobal());
	void*	frameHandle= (void*)(pprgGlobal->getframewindow());
	PostMessage((HWND)frameHandle, WM_USER_PAGE, 0, (LPARAM)panelNo);
}

/**
 * tgChkWriteTrendProcSynchronousFlag \n
 * TrendProcと同期を取るためのフラグエリアに上位から指定されたStatusを書き込みます。
 * この同期フラグに書き込む場合は必ずこの関数を使用してください。
 * なぜならTrendProcはRunに断り無く死ぬ可能性があるからです。
 * TrendProcは死ぬ時に必ず自分が死んだことをフラグに書き込みます。
 * Runが間違ってそのStatusを上書きしないように、必ず現在の値を確認してから書き込むようにします。
 * なお、本来は、Statusを読み出してから書き込むまでは、他のProcessからアクセスできないようにする必要があります。
 * 例えば、ここでWAIT_TRENDを書き込んだ後、TrendProcが死んだら、RUNはずっとTrendの処理を待つことになります。
 * 現在は、そのような状況になることは、可能性が低いので、処理を実装していません。
 * @in		short	trendSyncFlag 		: TrendProc同期Status \n
 * @return	short	-1 : 読出し/書込み異常（エラーメッセージ表示有り）\n
 * @return			 0 : 読出し/書込み異常（エラーメッセージ表示無し）\n
 * @return			他 : 正常終了（本来は書込みバイト数だが、現在は1に固定。）\n
 * @see		 \n
 * @todo
 */
static	short	tgChkWriteTrendProcSynchronousFlag(short trendSyncFlag)
{
//	int	err=0;
//	lk_desc	lockHandle;
//	signal_code signalCode;
	short	trendFlag=0;


//	err = _os_acqlk( &lockHandle, &signalCode);
	/// TrendProc同期フラグを確認します。TrendProcが死んでいないか確認するためです。
	trendFlag = (short)tgChkGetTrendSyncStatus();
	if((short)TGCHK_STATE_TREND_IS_DEAD == trendFlag)
	{	// もしTrendProcが死んでいた場合
		// Trendが動作していないフラグを立てます。
		gTrendProcFlag=TGCHK_TREND_IS_NOT_WORKING;

		// もし書き込み要求StatusがTrend待ちStateなら、チェック終了に変更します。
		if((short)TGCHK_STATE_WAITING_TREND == trendSyncFlag)
		{
			trendSyncFlag=TGCHK_STATE_NOCHECK;
		}
	}
	/// TrendProcと同期するためのフラグをセットします。書き込みサイズの単位はWORD（16bit）です。
	tgChkSetTrendSyncStatus((int)trendSyncFlag);
//	err = _os_rellk(&lockHandle);
	/// 本来はVLA_EvntWriteの返り値を返すべきかも知れませんが、上位で判断しても意味が低いので1を固定で返しています。
	return 1;
}

/**
 * tgChkSendSbSwConfig \n
 * 必要に応じてSBSWCONFIGコマンドをCPROCに送信します。
 * configInfoのフラグのうち、SBもしくはSWにタグ変数が割り当てられていれば、この関数からSBSWCONFIGを送信します。
 * SBSWの割り当てを変えた場合は、もう一度、全てのSBSW領域をPLCに書き込む必要があるため、SBSW更新フラグを立てます。
 * この関数は必ずPNLLDRegisterSBSWConfigurationCM関数より後に呼んでください。
 * @in		void	 \n
 * @return	int	   0 : 正常終了\n
 *				  -1 : 不明なメッセージ\n
 *				       ReadSendInSystemMemory関数でエラー\n
 *				   1 : ReadSendInSystemMemory関数で処理未完了
 * @see		 \n
 * @todo
 */
static	int		tgChkSendSbSwConfig(void* dllHandle)
{
	int	retValue=0;
	if( (0 != configInfo.sbswData[CprocMessage::TYPE_SYS_SB].nTagFlag) || (0 != configInfo.sbswData[CprocMessage::TYPE_SYS_SW].nTagFlag) )
	{
		tgChkUpdateSbSwMemory(dllHandle);
		///タグ解決がOKだった場合、とりあえずSBSWCONFIGを送信しておきます。
		retValue = VLA_ExSendMsg(0, 0, CprocMessage::SBSWCONFIG, CprocMessage::SBSWCONFIG, 0, sizeof(configInfo), (CHAR *)&configInfo, 0, 2);
	}
	return retValue;
}

/**
 * tgChkUpdateSbSwMemory \n
 * SBSW更新フラグを立てます。
 * 引数の有効性は、ここではチェックしません。
 * @in		void*	dllHandle 			: DLL handle \n
 * @return	void	\n
 * @see		 \n
 * @todo
 * @todo 1.	2011.04.22 [NSV850] SBSWにタグを設定するとPLCの値を反映して起動しない。
 */
static	void	tgChkUpdateSbSwMemory(void* dllHandle)
{
	PPANEL_RUN_GLOBAL	pprgGlobal=(PPANEL_RUN_GLOBAL)(((PPANEL_USER_DLL)dllHandle)->getprgGlobal());
	long	lAdrCB=pprgGlobal->getprojectdata()->pnlSystem.lCB;
	long	lAdrCW=pprgGlobal->getprojectdata()->pnlSystem.lCW;
	int		nPC=0;
	int		adrsCounter=0;
	WORD	sbData=0;
	WORD	swData=0;

	// todo 1. PLCの値を反映するときは更新フラグを立てない
	if( pprgGlobal->getsbswinit() == 1 ){
		return;
	}
	/* SB全領域を読み出して、そのまま同じ値を書き込むことで更新フラグを立てます。 */
	for(adrsCounter=0;adrsCounter<(PANEL_SYSCB_OM_AREA*16);adrsCounter++)
	{
		sbData=PNLGetCB(pprgGlobal,(lAdrCB+PANEL_SYSMEM_OM_OFFSET+adrsCounter),nPC);
		PNLSetCB(pprgGlobal,(lAdrCB+PANEL_SYSMEM_OM_OFFSET+adrsCounter),sbData,nPC);
	}
	/* SW全領域を読み出して、そのまま同じ値を書き込むことで更新フラグを立てます。 */
	for(adrsCounter=0;adrsCounter<PANEL_SYSCW_OM_AREA;adrsCounter++)
	{
		swData=PNLGetCWWord(pprgGlobal, (lAdrCW+PANEL_SYSMEM_OM_OFFSET+adrsCounter),nPC);
		PNLSetCWWord(pprgGlobal, (lAdrCW+PANEL_SYSMEM_OM_OFFSET+adrsCounter),swData,nPC);
	}
}

/**
 * tgChkSetFinishStatus \n
 * タグ照合を終了させる状態にします。
 * @in		void	\n
 * @return	void	\n
 * @see		 \n
 * @todo
 */
static	void	tgChkSetFinishStatus()
{


	/// TrendProcでの常時モニタ再登録が必要かどうかをチェックします。
	if(TGCHK_STATUS_OK == tgChkTrendProcIsNecessary())
	{
		/// 照合中フラグを常時モニタ再登録待ちにします。
		tgChkWriteTrendProcSynchronousFlag((short)TGCHK_STATE_WAITING_TREND);
	}
	else
	{
		/// 照合中フラグを通常運転にします。
		tgChkWriteTrendProcSynchronousFlag((short)TGCHK_STATE_NOCHECK);
	}
}

/**
 * tgChkCheckTagList \n
 * タグ照合を行う必要があるかどうかをチェックします。
 * @in		void	\n
 * @return	int		\n
 * @see		 \n
 * @todo
 */
static	int		tgChkCheckTagList()
{


	/// タグ解決が必要かどうかを確認します。
	int nHostNum = g_TagListUse.GetHostNum();
	if( nHostNum <= 0 ){
		return (int)TGCHK_NOT_NECESSARY;	//タグ解決を行わない。
	}

	/// タグの登録個数が最大個数を越えていないか確認します。
	int	tagIsOver = g_TagListUse.GetOverTagListCountFlg();
	if(0 != tagIsOver)
	{	// 最大個数を越えていた場合
		/// エラーファイルを作成します。作成できなかった場合は何も表示しないという仕様なので、返り値は特にチェックしません。
		tgChkCreateErrorLog((int)TGCHK_TOO_MANY_TAGS);
		return (int)TGCHK_TOO_MANY_TAGS;	//タグ個数が多すぎる。
	}
	BOOL	hardwareTagIsSupported = isNSHWtypeCipAvailable();
	if( FALSE == hardwareTagIsSupported )
	{	// タグ変数をサポートしていないハードウエアの場合
		/// エラーファイルを作成します。作成できなかった場合は何も表示しないという仕様なので、返り値は特にチェックしません。
		tgChkCreateErrorLog((int)TGCHK_TAG_IS_NOT_SUPPORTED);
		return (int)TGCHK_TAG_IS_NOT_SUPPORTED;	//ハードウエアがタグ変数をサポートしていない。
	}
//	/* IPPファイル検索 */
	/* 新旧ファイル検索(IPP/ prj(XML)) */
	CHAR *lpWorkFile = NULL;
	CHAR szWorkPath[MAX_PATH+1];
	lpWorkFile = SearchPrjFile( szWorkPath );
	/* IPPが無ければ異常処理を行う */
	if( lpWorkFile == NULL )
	{
		/// エラーファイルを作成します。作成できなかった場合は何も表示しないという仕様なので、返り値は特にチェックしません。
		tgChkCreateErrorLog((int)TGCHK_PROJECT_DATA_IS_NOT_FOUND);
		return (int)TGCHK_PROJECT_DATA_IS_NOT_FOUND;	//プロジェクトデータが削除されました。
	}

	return (int)TGCHK_NECESSARY;		//タグ解決を行う。
}

/**
 * TagList内のタグ解決状態Statusの値を取得します。
 * RUNがタグ照合を行う場合、このStatusでRUNとTrendProc間の同期をとります。
 * @param void \n
 * @return int status		TGCHK_STATE_STARTUP			// 起動時のタグ照合時
 							TGCHK_STATE_NOCHECK			// 通常運転時（タグ照合無し）
 							TGCHK_STATE_CHECKING		// 通常タグ照合時
 							TGCHK_STATE_WAITING_TREND	// タグ照合終了してTrendProcのモニタ再登録終了を待つ時
 							TGCHK_STATE_TREND_IS_DEAD	// 何らかの原因でTrendProcが終了してしまった時
 * @see
 * @note
*/
static	int		tgChkGetTrendSyncStatus()
{


	return (int)(g_TagListUse.GetSyncStatus());
}

/**
 * TagList内のタグ解決状態Statusに値を書き込みます。
 * RUNがタグ照合を行う場合、このStatusでRUNとTrendProc間の同期をとります。
 * @param int status		TGCHK_STATE_STARTUP			// 起動時のタグ照合時
 							TGCHK_STATE_NOCHECK			// 通常運転時（タグ照合無し）
 							TGCHK_STATE_CHECKING		// 通常タグ照合時
 							TGCHK_STATE_WAITING_TREND	// タグ照合終了してTrendProcのモニタ再登録終了を待つ時
 							TGCHK_STATE_TREND_IS_DEAD	// 何らかの原因でTrendProcが終了してしまった時
 * @return void
 * @see
 * @note
*/
static	void	tgChkSetTrendSyncStatus(int status)
{


	g_TagListUse.SetSyncStatus(status);
}

/**
 * タグ照合がタイムアウトするまでの回数をホストの種類に合わせて決めます。
 * @param int hostId		タグ照合を行うホストのID
 * @return void
 * @see
 * @note
*/
static	void	tgChkSetRefreshTimeout(int hostId)
{
	HOST	hData;
	static	int	prevHostId=0;

	/// 今回タイムアウトをセットするホストが前回と同じかどうかを確認します。
	// 同じ場合は何もしません。
	if(prevHostId != hostId)
	{
		prevHostId=hostId;
		/// ホスト情報を取得します。引数のhostIdはWORD(unsigned)拡張なのでマスクは必要ありません。
		ExtGetHostName((WORD)hostId,&hData);
		/// ホストがNEXかどうかを確認します。
		if(PLC_TYPE_NJ==hData.wTarget)
		{	// NEXの場合
			gRefreshCounterMax=TGCHK_REFRESH_MAX_COUNT_FOR_NEX;
		}
		else
		{	// NEX以外の場合
			gRefreshCounterMax=TGCHK_REFRESH_MAX_COUNT;
		}
	}
	// else // 何もしない。

}
