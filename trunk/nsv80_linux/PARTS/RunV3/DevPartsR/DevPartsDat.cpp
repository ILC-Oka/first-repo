// @(h) DevLibDat.cpp

// @(s) 
//		NSシリーズのデバイスライブラリ部品のメンバ関数群
//		ランからのデータ関連要求の内部処理
//

// 作成     2002.09.09 (RUNﾊﾞｰｼﾞｮﾝ V3.0 S.Nakata)

// 修正履歴
// 2002.09.09 S.Nakata	新規作成

#include "partscommoninclude.h"
#include "StructDevParts.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/**
 * ビルダデータを読み込みラン用データに変換を行う関数です。 \n
 * ビルダ設定情報をファイルから読み込みラン用の情報領域に設定する。\n
 *
 * @param void* pHandle \n
 *         I: 部品ハンドル \n
 * @param void* lParam \n
 *         I: ファイルハンドル \n
 *
 * @return long   0:正常 \n
 * 				 -1:読出し異常 \n
 * 				 -2:メモリ不足 \n
 * 				 -3:システム異常（通常発生しない） \n
 *
 * @see DEV_IPPIOnCommand()
 *
 */
long DEV_PartsInfoSet( 
	LPVOID pHandle,			// 部品ハンドル
	FILE *fp )				// ファイルハンドル
{
	PPANEL_DEVPARTS_OM_RUN	pRunData= NULL;
	long					lret 	= 0L;
	void 					*pMem	= NULL;
	int 					i,j;

	/// ラン用領域を取得
	pRunData = (PPANEL_DEVPARTS_OM_RUN)IPSSGetMyData( pHandle );
	if( pRunData == NULL ) {
		/// システム異常？
		return (-3);
	}
	memset( pRunData, 0x00, sizeof(PANEL_DEVPARTS_OM_RUN) );

	/// ファイルからビルダ設定情報を取得
#ifdef SH_4
	lret = get_PANEL_DEVPARTS_OM( pRunData, fp );
#else
	lret = IPSSfread( pRunData, sizeof(PANEL_DEVPARTS_OM), 1, fp );
#endif
	if ( lret != 1 ){
		/// 読出し異常が発生したため、エラーリターン
		return( -1 );
	}

#ifdef CPU_BIGEND
	chg_PANEL_DEVPARTS_OM( (void *)pRunData );
#endif /*CPU_BIGEND*/

	/// ﾃﾞｰﾀ部初期化しておく
	for(i=0;i<MACRO_NUM;i++){
		for(j=0;j<2;j++){
			pRunData->dMacro[i][j].pBuf = NULL;
		}
	}
	
	/// マクロ設定情報読出し(定義されているところのみメモリを確保し読み込む)
	for(i=0;i<MACRO_NUM;i++){
		/// Text dataは不要のため読み飛ばす
		if (pRunData->dMacro[i][0].ulByteSize > 0) {
			IPSSfseek((FILE *)fp, pRunData->dMacro[i][0].ulByteSize, SEEK_CUR);
			pRunData->dMacro[i][0].pBuf = NULL;
		}
		/// マクロプログラムを読み出す
		if (pRunData->dMacro[i][1].ulByteSize > 0) {
			/// マクロデータサイズ分メモリを確保
			pMem = (void *)malloc(pRunData->dMacro[i][1].ulByteSize);
			if (pMem == NULL) {
				return( -2 );	/// メモリアロケートエラー
			}
			if (IPSSfread(pMem, pRunData->dMacro[i][1].ulByteSize,1,fp) != 1) {
				return( -1 );	/// 読出し異常が発生
			}
#ifdef CPU_BIGEND
			chg_MACRO_OBJ( (long)pRunData->dMacro[i][1].ulByteSize, pMem );
#endif
			/// マクロOBJのポインタをセットする
			pRunData->dMacro[i][1].pBuf = pMem;
		}
	}

	/// コメント部は、ランでは使用しないので変換しない(空読みを行う)
	for(i=0;i<MACRO_NUM;i++){
		/// コメントデータが登録されているか？
		if(pRunData->Comment[i].ulByteSize > 0){
			/// コメントデータサイズ分読出し飛ばしを行う
			IPSSfseek((FILE*)fp,pRunData->Comment[i].ulByteSize,SEEK_CUR );
		}
	}
	/// 正常処理
	return( 0 );

}



/**
 * デバイスライブラリ部品の初期化処理を行う関数です。 \n
 * ラン専用デバイスライブラリ部品構造体情報を初期化する。
 *
 * @param void* pHandle \n
 *         I: 部品ハンドル \n
 *
 * @return long  0:正常（処理なしのため）
 *
 * @see DEV_IPPIOnCommand()
 *
 */
long DEV_PartsDataInit( 
	LPVOID pHandle )				// 部品ハンドル
{
	/// フラグ監視なし
	return( 0 );
}

/**
 * デバイスライブラリ部品の終了処理を行う関数です。 \n
 *
 * @param void* pHandle \n
 *         I: 部品ハンドル \n
 *
 * @return long  0:正常（処理なしのため）
 *
 * @see DEV_IPPIOnCommand()
 *
 */
long DEV_PartsDataQuit( 
	LPVOID pHandle )			// 部品ハンドル
{
	/// フラグ監視なし
	return( 0 );
}

/**
 * デバイスライブラリ部品内の全デバイスの初期化処理を行う関数です。 \n
 * 通信アドレス構造体(ADDRESS_NUMM)とモニタ値格納構造体(NUM_NUM_RUN) の初期化を行う \n
 *
 * @param void* pHandle \n
 *         I: 部品ハンドル \n
 *
 * @return long   0:正常 \n
 * 				 -1:パラメータ異常 \n
 *
 * @see DEV_IPPIOnCommand()
 * @todo 1. 2007.03.17 [NSV7] SAP情報表示用再描画ﾌﾗｸﾞ追加
 *
 */
long DEV_PartsDeviceInit( 
	LPVOID pHandle )			// 部品ハンドル
{
	PPANEL_DEVPARTS_OM_RUN	partsData = {NULL};
	int						i;

	/// パラメータチェック
	partsData = (PPANEL_DEVPARTS_OM_RUN)IPSSGetMyData( pHandle );
	if( partsData==NULL ) {
		/// 部品ポインターが存在しないためエラー
		return (-1);
	}

	/// すべてのADDRESS_NUMとそれに対応するNUM_NUM_RUNに対し
	/// 初期データの設定を行う。
	/// トリガが指定されていれば、その通信アドレスを初期化するため
	/// IPSSDeviceAdrCopy2NumDefault()関数をCallする
	for (i = 0; i < MACRO_NUM; i++) {
		if (partsData->nTriggerOn & (1 << i)) {
			IPSSDeviceAdrCopy2NumDefault(pHandle,
					&partsData->numrTrigger[i], &partsData->addressTrigger[i]);
		}
	}

	/// todo 1. 再描画ﾌﾗｸﾞをｾｯﾄしておく
	partsData->bReDraw = 1;            //  再描画フラグセット

	/// 正常終了
	return (0);
}

/**
 * デバイスライブラリ部品内のローカルデバイス登録処理を行う関数です。 \n
 * 通信アドレス構造体(ADDRESS_NUMM)をローカルアドレスに変換する \n
 *
 * @param void* pHandle \n
 *         I: 部品ハンドル \n
 *
 * @return long   0:正常 \n
 * 				 -1:パラメータ異常(ｼｽﾃﾑ的に異常が発生している) \n
 *
 * @see DEV_IPPIOnCommand()
 *
 */
long DEV_PartsLocalInit( 
	LPVOID pHandle )			// 部品ハンドル
{
	PPANEL_DEVPARTS_OM_RUN	partsData = {NULL};
	int						i;

	/// パラメータチェック
	partsData = (PPANEL_DEVPARTS_OM_RUN)IPSSGetMyData( pHandle );
	if( partsData==NULL ) {
		/// 部品ポインターが存在しないためエラー（通常ありえない）
		return (-1);
	}

	/// トリガが指定されていれば、その通信アドレスをモニタ登録するために
	/// IPSSDeviceAdr2Local()関数をCallし、デバイスアドレスからローカルアドレスに変換する
	for (i = 0; i < MACRO_NUM; i++) {
		if (partsData->nTriggerOn & (1 << i)) {
			IPSSDeviceAdr2Local(pHandle,
					&partsData->numrTrigger[i], &partsData->addressTrigger[i], CHECK_BOOL );
		}
	}

	/// 正常終了
	return (0);
}

/**
 * デバイスライブラリ部品内のデバイスモニタ値取得する関数です。 \n
 * 通信アドレス構造体が指定するアドレスのモニタ値を取得し、変化があった場合は \n
 * 指定されたマクロを実行する \n
 *
 * @param void* pHandle \n
 *         I: 部品ハンドル \n
 *
 * @return long   0:正常 \n
 * 				 -1:パラメータ異常(ｼｽﾃﾑ的に異常が発生している) \n
 *
 * @see DEV_IPPIOnCommand()
 *
 */
long DEV_PartsDataGet( 
	LPVOID pHandle )			// 部品ハンドル
{
	PPANEL_DEVPARTS_OM_RUN 	partsData = {NULL};
	FINS_INPUT				Input = { 0 };
	short 	nRet=0,nValid=0;
	WORD 	wData=0;
	int		i;

	/// パラメータチェック
	partsData = (PPANEL_DEVPARTS_OM_RUN)IPSSGetMyData( pHandle );
	if( partsData==NULL ) {
		/// 部品ポインターが存在しないためエラー（通常ありえない）
		return (-1);
	}

	/// トリガのデバイスモニタ値が変化したか確認するため、
	/// IPSSIsNumrData()関数をCallし、OFF→ONになった場合にマクロを実行する。
	/// マクロ実行は、IPSSCallMacroProgram()関数をCallする
	/// ※但し、マクロ実行エラーは、IPSSCallMacroProgram関数内でエラー処理をするため
	/// 本関数内で異常処理は実施せずに、次のトリガマクロ実行を行う。
	for (i = 0; i < MACRO_NUM; i++) {		/// トリガセットあり、かつマクロが指定されているとき
		if ((partsData->nTriggerOn & (1 << i)) && (partsData->dMacro[i][1].ulByteSize > 0)) {
			nValid = IPSSIsNumrValid(&partsData->numrTrigger[i]);	/// ﾃﾞｰﾀが有効／無効ﾌﾗｸﾞ取得
			nRet = IPSSSetNumrData(pHandle,							/// 今回値の値を取得
						&partsData->addressTrigger[i], &partsData->numrTrigger[i], TYPE_NON );
			if ( nRet == 1 && nValid){					/// ﾃﾞｰﾀが有効で且つ変化ありか？
														/// 前回値と今回値で変化があるか調べる
				IPSSIsNumrData( &partsData->numrTrigger[i], (void*)&wData );
														/// 今回値の値を取得
				if (wData == 1)  {
					/// OFF→ONで指定されているマクロを実行する
					Input.bSlaveFlag 	= partsData->bSlaveFlag;
					Input.nSlaveNodeAddr= partsData->nSlaveNodeAddr;
					IPSSCallMacroProgram(pHandle,&partsData->dMacro[i][1],0,0,IPSS_MACRO_VALUE_CHANGE,&Input);
				}
			}
		}
		/// エラーが発生した場合も、次のトリガを実行する
	}
	
	/// 正常終了
	return (0);
}
/**
 * 定期マクロ発行が登録されているどうかを返す関数です。 \n
 * HEADに定期実行フラグがたっており、１から１０にマクロが登録されているかどうか調べる。
 *
 * @param void* pHandle \n
 *         I: 部品ハンドル \n
 * @param int* OneShotReset \n
 *         I: １ｼｮｯﾄ実行ﾘｾｯﾄﾌﾗｸﾞ(0:ﾘｾｯﾄしない/8Bit=1:ﾘｾｯﾄする) \n
 *
 * @return long   0:実行なし \n
 * 				 >0:実行数 \n
 * 				 -1:パラメータ異常(ｼｽﾃﾑ的に異常が発生している) \n
 *
 * @see DEV_IPPIOnCommand()
 * @note 2004.04.23[NSV6]定期マクロ発行用に追加する
 * @todo 1. 2004.08.20 [NSV6.02]定期マクロ発行用実行種別を返す処理追加
 * @todo 2. 2004.12.10 [NSV6.20]APT04-122不具合対応
 *
 */
long DEV_PartsMacroCheck( 
	LPVOID pHandle,				// 部品ハンドル
	int		*OneShotReset )		// １ｼｮｯﾄ実行ﾘｾｯﾄﾌﾗｸﾞ
{
	PPANEL_DEVPARTS_OM_RUN 	partsData = {NULL};
	int		i;
	long 	lRet=0;

	/// パラメータチェック
	partsData = (PPANEL_DEVPARTS_OM_RUN)IPSSGetMyData( pHandle );
	if( partsData==NULL ) {
		/// 部品ポインターが存在しないためエラー（通常ありえない）
		return (-1);
	}

	if( !partsData->nCycleExecute ) {
		return (0);							// 定期実行なし
	}
	/// マクロが定義されているかどうかサイズを調べる
	for (i = 0; i < MACRO_NUM; i++) {
		/// todo 2. APT04-122 トリガ設定していないものは実行しない
		if ((partsData->nTriggerOn & (1 << i)) && (partsData->dMacro[i][1].ulByteSize > 0)) {
			lRet++;
		}
	}
//printf("DEV_PartsMacroCheck *OneShotReset=%d\n",*OneShotReset);
	if( (*OneShotReset&0x80) ) {		// todo 1. １ｼｮｯﾄ実行ﾘｾｯﾄ要求ありの場合
		partsData->nOneShotExecute=0;	// todo 1. 1ｼｮｯﾄ実行未にする
	}
	
	// todo 1. NSV6.02 定期発行ﾏｸﾛ改善
	if( partsData->nCycleExecute==2 ) {
		return (2);			// 1ｼｮｯﾄは、２を返す
	} else {
		return (1);			// 周期は、１を返す
	}
	
	return (lRet);
}

/**
 * デバイスライブラリ部品内に登録されているマクロを実行する関数です。 \n
 * １から１０まで順番に実行する
 *
 * @param void* pHandle \n
 *         I: 部品ハンドル \n
 *
 * @return long   0:処理なし \n
 * 				  1:実行した \n
 * 				 -1:パラメータ異常(ｼｽﾃﾑ的に異常が発生している) \n
 *
 * @see DEV_IPPIOnCommand()
 * @note 2004.04.23[NSV6]定期マクロ発行用に追加する
 * @todo 1. 2004.06.17[NSV6]1ショット実行方法追加
 * @todo 2. 2004.12.10 [NSV6.20]APT04-122不具合対応
 *
 */
long DEV_PartsMacroExec( 
	LPVOID pHandle )			// 部品ハンドル
{
	PPANEL_DEVPARTS_OM_RUN 	partsData = {NULL};
	FINS_INPUT				Input ;
	int		i;
	long 	lRet=0;

	/// パラメータチェック
	partsData = (PPANEL_DEVPARTS_OM_RUN)IPSSGetMyData( pHandle );
	if( partsData==NULL ) {
		/// 部品ポインターが存在しないためエラー（通常ありえない）
		return (-1);
	}

	if( !partsData->nCycleExecute ) {
		return (0);							// 定期実行なし
	}
	if( (partsData->nCycleExecute==2) && partsData->nOneShotExecute ) {
		return (0);							// todo 1. 1ｼｮｯﾄ実行済み
	}

	/// マクロが定義されているものを順次実行する
	for (i = 0; i < MACRO_NUM; i++) {
		/// todo 2. APT04-122 トリガ設定していないものは実行しない
		if ((partsData->nTriggerOn & (1 << i)) && (partsData->dMacro[i][1].ulByteSize > 0)) {
			memset(&Input,0,sizeof(FINS_INPUT));
			Input.bSlaveFlag 	= partsData->bSlaveFlag;
			Input.nSlaveNodeAddr= partsData->nSlaveNodeAddr;
			IPSSCallMacroProgram(pHandle,&partsData->dMacro[i][1],0,0,IPSS_MACRO_VALUE_CHANGE,&Input);
			lRet++;
		}
		/// エラーが発生した場合も、次のトリガを実行する
	}
	if( partsData->nCycleExecute==2 ) {	// todo 1. 1ｼｮｯﾄ実行方式の場合
		partsData->nOneShotExecute=1;	// todo 1. 1ｼｮｯﾄ実行済みにする
	}
	
	return (lRet);
}
