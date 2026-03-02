/** @file
@brief OS-9共有メモリ処理クラス(SBSW用)・実装部
*/
#include "CprocCommonInclude.h"
#include "SBSWDataMemory.h"
#include "SwConfig.h"
#include "SbSwExclusion.h" ///共有メモリ排他制御用
#include "SbSwConfig.h"
#include "MutexLock.h"

#define DEBUG_PRINT 0

#define PANEL_SYSMEM_OM_CHGSCR_NOTIFICATION		22			///OMRON 専用画面切換通知(RUN→PLC)部分へのOFFSET

WORD SWDataMemory::swUpFlgStock[SW_DATA_NUM] = {0};			/// 内部処理実行中、保持用更新フラグ
															/// swUpFlgがON状態検知後、swUpFlgをOFFした後、このフラグにON状態を保持する

///                                 0 1 2 3 4 5 6 7  8 9 A B C D E F  SW通知・制御フラグ（0:通知/1:制御
const int SW_Notice[SW_DATA_NUM] = {1,1,1,1,1,1,1,1, 1,1,1,1,1,1,0,0,
									0,0,0,0,0,0,0,0, 0,0,0,1,1,1,1,1,
									1,1,1,1,1,1,0,0, 1};

///2006.09.16	[NSV670]NT互換標準対応
static WORD nSetReadDataSave	 = 0xFFFF;	///<前回値
static WORD nScreenNo			 = 0xFFFF;	///<現在の画面番号
static bool bScreenChange		 = false;	///<画面番号が変化したかどうかのフラグ


/*
   01234567 89ABCDEF
   11111111 11100100 (=0x27FF)
00.$SW0	表示中画面番号	通知･制御
01.$SW1	表示中ポップアップ画面1番号			通知･制御
02.$SW2	ポップアップ画面1表示位置(X座標)	通知･制御
03.$SW3	ポップアップ画面1表示位置(Y座標)	通知･制御
04.$SW4	表示中ポップアップ画面2番号			通知･制御
05.$SW5	ポップアップ画面2表示位置(X座標)	通知･制御
06.$SW6	ポップアップ画面2表示位置(Y座標)	通知･制御
07.$SW7	表示中ポップアップ画面3番号			通知･制御
08.$SW8	ポップアップ画面3表示位置(X座標)	通知･制御
09.$SW9	ポップアップ画面3表示位置(Y座標)	通知･制御
0A.$SW10	表示銘板番号					通知･制御
0B.$SW11	画面印刷・画面キャプチャー切替	制御
0C.$SW12	予約							－
0D.$SW13	入力禁止解除のパスワード番号	制御
0E.$SW14	現在日時(分、秒)				通知
0F.$SW15	現在日時(日、時)				通知

   01234567 89ABCDEF
   00000000 00011111 (=0xF800)
00.$SW16	現在日時(年、月)				通知
01.$SW17	現在日時(曜日)					通知
02.$SW18	発生アラーム／イベント数		通知
03.$SW19	発生アラーム／イベントID番号	通知
04.$SW20	解除アラーム／イベントID番号	通知
05.$SW21	ｱﾗｰﾑ／ｲﾍﾞﾝﾄ部品ﾏｸﾛ実行時ｱﾗｰﾑ／ｲﾍﾞﾝﾄID	通知
06.$SW22	予約							－
07.$SW23	マクロ実行エラー番号			通知
08.$SW24	マクロエラー発生画面番号		通知
09.$SW25	マクロエラー発生部品ID番号		通知
0A.$SW26	エラー発生マクロ実行タイミング	通知
0B.$SW27	インデックス I0用オフセット値	制御
0C.$SW28	インデックス I1用オフセット値	制御
0D.$SW29	インデックス I2用オフセット値	制御
0E.$SW30	インデックス I3用オフセット値	制御
0F.$SW31	インデックス I4用オフセット値	制御

   01234567 89ABCDEF
   11111000 00000000 (=0x001F)
00.$SW32	インデックス I5用オフセット値	制御
01.$SW33	インデックス I6用オフセット値	制御
02.$SW34	インデックス I7用オフセット値	制御
03.$SW35	インデックス I8用オフセット値	制御
04.$SW36	インデックス I9用オフセット値	制御
05.$SW37	データロググループ番号			制御
06.$SW38	データブロック					通知
07.$SW39	ログイン						通知	[NSV660]
08.$SW40	アラームクリアオプション		通知	[NSV700]
*/

/*
/// 従来定義のものは＋37ﾁｬﾈﾙ移行へセットしておく必要がある
*/
/*  $SW対応表  */
/*  配列内に指定された値+37チャネルのデータエリアに読み出したものと同じデータをセットする */
/*  配列番号の中身が99のところは、従来は未定義なのでデータをセットする必要はない		  */
/*	OMRON版から本来						0     1     2     3     4     5     6     7     8    9  */
const int SW_arrayFromOM[SW_DATA_NUM]= {2,   18,    99,   99,   19,   99,   99,   20,   99,  99, /* 0 */
										3,    0,    5,    16,   99,   99,   99,   99,   7,   22, /* 10 */
										23,  24,    21,   31,   28,   29,   30,   99,   99,  99, /* 20 */
										99,  99,    99,   99,   99,   99,   99,   99,   99,  99, /* 30 */
										99};

/** 
	@brief コンストラクタ
*/
SWDataMemory::SWDataMemory()
{
	SwConfig   swRunData;
	///データエリア取得
	swData = swRunData.getDataArea();
	///更新フラグ領域
	swUpFlg = swRunData.getUpdateFlag();
	///拡張フラグ
	swExtFlg = swRunData.getExtFlag();
}

/** 
	@brief データセット(通常書き込み用)
	@param id  [in] データID(チャネル単位)
	@param data [in] セットするデータ
	@param proc  [in] プロセスID
	@return true/false
*/
bool SWDataMemory::set(unsigned short id, const BYTE* data, int proc)
{
	///@todo idの引数チェック
	if( id < 0 || id > SW_DATA_NUM ) return false;
	if (data == NULL) return false;

	Thread_Unsuspendable lock;
	{
		SwExclusion  sema; ///SW領域排他制御用
		memcpy((void*)&swData[id], data, 2);
		SwUpFlgExclusion  upsema;
		swUpFlg[id] = 1;
	}
	return true;
}

/** 
	@brief データ取得(通常モニタ用)
	@param  id [in] モニタするアドレス
	@param  data [out] 取得するデータ
	@param proc  [in] プロセスID
	@return true/false
*/
bool SWDataMemory::get(unsigned short id, BYTE* data, int proc)
{
	///@todo idの引数チェック
	if( id < 0 || id > SW_DATA_NUM ) return false;
	if(data == NULL) return false;

	Thread_Unsuspendable lock;
	{
		SwExclusion  sema; ///SW領域排他制御用
		memcpy(data, static_cast<void*>(&swData[id]), 2);
	}
	return true;
}

/** 
	@brief データセット
	@param data [in] セットするデータ
	@note 未使用？？？
	@todo 1. [NSV820] 2009/01/19 : APT08-073 保持していた更新フラグをリセットする(念のため入れておく)
*/
void SWDataMemory::setReadData(WORD* _data)
{
	///リファクタリング対象(offset loopEndは外部から指定のほうがよさげ)
	SwConfig cfg;
	int offset = cfg.getOffset();
	int loopEnd = offset + cfg.getAreaLen();
	Thread_Unsuspendable lock;
	for(int i = offset, cnt = 0; i < loopEnd; i++, cnt++)
	{
		if(0 != swExtFlg[i]){///拡張フラグが0の時は未監視
			///通知フラグを作成
			SwExclusion  sema; ///SW領域排他制御用
			SwUpFlgExclusion  semaFlg;
			if((0 == swUpFlg[i]) && (1==SW_Notice[i]) && (swUpFlgStock[i] == 0)){
				///データを更新
				swData[i] = _data[cnt];
			}
			/// todo 1. APT08-073 保持していた更新フラグをリセットする
			swUpFlgStock[i]=0;
		}
	}
}

/** 
@brief データセット 割付 → SBSW
	@param startID[in] 書き込み開始位置
	@param data [in] セットするデータ(群)
	@param dataCnt [in] データ数

@todo1.	2006.09.16 [NSV670] NT互換標準化対応
@todo2. 2006.09.27 [NSV700]NT30にてPLCからの連続画面変更通知を取りこぼす件対応 \n
@todo3. [NSV820] 2009/01/19 : APT08-073 保持していた更新フラグをリセットする
*/
void SWDataMemory::setReadData( unsigned short startID, WORD* _data, int dataCnt, int nNTCompatible)
{
	if( _data == NULL ) return;
	if( dataCnt <= 0 ) return;
	if((dataCnt+startID) > SW_DATA_NUM) return;

	Thread_Unsuspendable lock;

	///todo1. 2006.09.16 NT互換標準化
	///通常処理( NT互換無しおよびNT互換 (NT31/631)のみ )
	if( nNTCompatible == 0 || nNTCompatible == 2 ){
		for(int i = startID, cnt = 0; cnt < dataCnt; i++, cnt++){
			///拡張フラグが0の時は未監視
			if( 0 != swExtFlg[i] ){
				///通知フラグを作成
				SwExclusion			sema; ///SW領域排他制御用
				SwUpFlgExclusion	semaFlg;
				if( ( 0 == swUpFlg[i]) && ( 1 == SW_Notice[i] ) && ( swUpFlgStock[i] == 0 ) ){
					swData[i] = _data[cnt];///<データを更新
				}
				/// todo 3. APT08-073 保持していた更新フラグをリセットする
				swUpFlgStock[i]=0;
			}
		}
	///todo1. 2006.09.16 NT30/620の処理（画面番号$SW0の通知・制御が別々）
	}else{
		///画面番号$SW0の場合
		if(startID == 0 && dataCnt == 1){
			SwExclusion  sema; ///SW領域排他制御用
			SwUpFlgExclusion  semaFlg;
//todo 2. 2007.09.27 >>
			if ((0 == swUpFlg[PANEL_SYSMEM_OM_CHGSCR_NOTIFICATION]) || (0 == swUpFlg[0])) {
				swData[0] = _data[0];			///< $SW0の値をモニタ値で更新
//todo 2. 2007.09.27 <<
			}
		}
		///$SW1以降
		else{
			for(int i = startID, cnt = 0; cnt < dataCnt; i++, cnt++){
				///拡張フラグが0の時は未監視
				if(0 != swExtFlg[i]){
					///通知フラグを作成
					SwExclusion  sema; ///SW領域排他制御用
					SwUpFlgExclusion  semaFlg;
					if((0 == swUpFlg[i]) && (1==SW_Notice[i]) && (swUpFlgStock[i] == 0)){
						swData[i] = _data[cnt];///<データを更新
					}
				}
			}
	    }
	}
}

/** 
@brief 書き込みデータ取得 SBSW → 割付
	@param id [in] 取得するデータID(チャネル単位)(0～)
	@param data [out] 取得されたデータ(チャネル単位)
@param NTCompatible[in] NT互換設定\n
	@return true/false

  @todo 1. 2006.09.16	[NSV670]NT互換開発
  @todo 2. 2006.09.27	[NSV700]NT30にてPLCからの連続画面変更通知を取りこぼす件対応 \n
  
*/

bool SWDataMemory::getWriteData( unsigned short _id, WORD* data, int nNTCompatible )
{
	if( _id < 0 || _id > SW_DATA_NUM ) return false;
	if(data == NULL) return false;

	SwConfig swRunData;
	bool ret = false;

	Thread_Unsuspendable lock;
	{
		//更新フラグをチェックする。チェックがあった時のみデータを取得する
		SwExclusion  sema; ///SW領域排他制御用
		SwUpFlgExclusion  upsema;

		///todo 1. 2006.09.16 NT互換標準化対応
		if( nNTCompatible == 1 ){
			/// $SW0を読む
//todo 2. 2007.09.27 >>
			if (0 == _id) {
				//$SW0通知（値は$SW22から）
				if ((swUpFlg[_id] > 0 && swExtFlg[_id] > 0) || (swUpFlg[PANEL_SYSMEM_OM_CHGSCR_NOTIFICATION] > 0)){
					///SW0がシステム画面(4000番以上)の場合は通知しない
					if (!((0 == _id) && (swRunData.getSysMenuNo() <= swData[PANEL_SYSMEM_OM_CHGSCR_NOTIFICATION]))){
						/// RUNからの通知は、$SW22に画面番号がセットされる
						*data = swData[PANEL_SYSMEM_OM_CHGSCR_NOTIFICATION];
						swUpFlg[PANEL_SYSMEM_OM_CHGSCR_NOTIFICATION] = 0;
						swUpFlg[_id] = 0;
						ret = true;
					}
					/// 2006.09.16	[NSV670]NT互換標準化 $SW0に変化がない場合制御エリアの値を読む
					if( ret == false ){
						//if( bScreenChange == true ){
						//	bScreenChange = false;
						//	*data = nScreenNo;
						//	ret = true;
						//}
						*data = swData[PANEL_SYSMEM_OM_CHGSCR_NOTIFICATION];
						swUpFlg[PANEL_SYSMEM_OM_CHGSCR_NOTIFICATION] = 0;
					}
				}
			}
			else {
				//$SW1以降（ポップアップ制御）
				if(swUpFlg[_id] > 0 && swExtFlg[_id] > 0){
					*data = swData[_id];
					swUpFlgStock[_id] = 1;
					swUpFlg[_id] = 0;
					ret = true;
				}
			}
//todo 2. 2007.09.27 <<
		}else{
			if(swUpFlg[_id] > 0 && swExtFlg[_id] > 0){
				///SW0がシステム画面(4000番以上)の場合は通知しない
				if (!((0 == _id) && (swRunData.getSysMenuNo() <= swData[0]))){
					*data = swData[_id];
					swUpFlgStock[_id] = 1;
					swUpFlg[_id] = 0;
					ret = true;
				}
			}
		}
	}
	return ret;
}

/** 
	@brief 更新フラグをチェックする
	@return 更新あり/なし
*/
bool SWDataMemory::upDateCheck(void)
{
	bool ret = false;
	Thread_Unsuspendable lock;
	{
		SwUpFlgExclusion  sema;
		for(int i = 0; i < SW_DATA_NUM; i++)
		{
			if( swUpFlg[i] > 0 ) ret = true;
		}
	}
	return ret;
}

/** 
	@brief データクリア
*/
void SWDataMemory::clear()
{
	Thread_Unsuspendable lock;
	{
		SwExclusion  sema; ///SW領域排他制御用
		memset(static_cast<void*>(swData), 0, sizeof(WORD)*SW_DATA_NUM);
	}
}

/**
	@brief INTAPANELの制御エリアを編集する
*/
void SWDataMemory::setControlData()
{
	Thread_Unsuspendable lock;
	{
		SwExclusion  sema; ///SW領域排他制御用
		for (int i = 0; i < SW_DATA_NUM; i++){
			if(99!= SW_arrayFromOM[i]){
				swData[SW_arrayFromOM[i] + SW_DATA_NUM] = swData[i];
			}
		}
	}
}

/**
	@brief 更新情報をクリアする
	@todo 1. [NSV820] 2009/01/19 : APT08-073 保持していた更新フラグをここで初期化しないように変更
*/
void SWDataMemory::clearUpdateFlag()
{
	/// todo 1. APT08-073 不具合修正：ココで保持用更新フラグ落とさずに、モニタ値反映のところで行う
	return;
}



/**
@brief 制御エリア更新情報(画面番号)をクリアする \n
@note 2006.09.20 [NSV670]NT互換対応 新規作成 \n
*/
void SWDataMemory::clearUpdateScreenNoFlag()
{
	Thread_Unsuspendable lock;
	{
		SwUpFlgExclusion  sema; ///SW領域排他制御用
		swUpFlgStock[0] = 0;
	}
}
/**
@brief 画面番号以外の更新情報をクリアする \n
@note 2006.09.20 [NSV670]NT互換対応 新規作成 \n
*/
void SWDataMemory::clearUpdateFlagForNT()
{
	Thread_Unsuspendable lock;
	{
		SwUpFlgExclusion  sema; ///SW領域排他制御用
		for( int i = 1; i < 40; i++ ){
			swUpFlgStock[i] = 0;
		}
	}
}

/**
@brief ウインドウ制御エリア更新情報をクリアする \n
@note 2006.09.20 [NSV670]NT互換対応 新規作成 \n
*/
void SWDataMemory::clearUpdateWindowControlFlag()
{
	Thread_Unsuspendable lock;
	{
		SwUpFlgExclusion  sema; ///SW領域排他制御用
		for( int i = 1; i < 10; i++ ){
			swUpFlgStock[i] = 0;
		}
	}
}


/**
	@brief 更新フラグをロールバックする
*/
void SWDataMemory::rollbackUpdateFlag()
{
	Thread_Unsuspendable lock;
	{
		SwUpFlgExclusion  sema; ///SW領域排他制御用
		for (int i = 0; i < SW_DATA_NUM; i++){
			if (swUpFlgStock[i] != 0){
				swUpFlg[i] = swUpFlgStock[i];
				swUpFlgStock[i] = 0;
			}
		}
	}
}


/**
@brief ウインドウ制御エリア更新フラグをロールバックする\n
@note 2006.09.20 [NSV670]NT互換対応 新規作成\n
*/
void SWDataMemory::rollbackUpdateWindowControlFlag()
{
	Thread_Unsuspendable lock;
	{
		SwUpFlgExclusion  sema; ///SW領域排他制御用
		for (int i = 1; i < 10; i++){
			if (swUpFlgStock[i] != 0){
				swUpFlg[i] = swUpFlgStock[i];
				swUpFlgStock[i] = 0;
			}
		}
	}
}

/**
@brief 画面番号以外の$SW更新フラグをロールバックする\n
@note 2006.09.20 [NSV670]NT互換対応 新規作成\n
*/
void SWDataMemory::rollbackUpdateFlagForNT()
{
	Thread_Unsuspendable lock;
	{
		SwUpFlgExclusion  sema; ///SW領域排他制御用
		for (int i = 1; i < 40; i++){
			if (swUpFlgStock[i] != 0){
				swUpFlg[i] = swUpFlgStock[i];
				swUpFlgStock[i] = 0;
			}
		}
	}
}


/**
@brief 制御エリア(画面番号)更新フラグをロールバックする\n
@note 2006.09.20 [NSV670]NT互換対応 新規作成\n
*/
void SWDataMemory::rollbackUpdateScreenNoFlag()
{
	Thread_Unsuspendable lock;
	{
		SwUpFlgExclusion  sema; ///SW領域排他制御用
		if (swUpFlgStock[0] != 0){
			swUpFlg[0] = swUpFlgStock[0];
			swUpFlgStock[0] = 0;
		}
	}
}


/**
	@brief デストラクタ
*/
SWDataMemory::~SWDataMemory()
{
}
