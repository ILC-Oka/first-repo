/** @file
@brief OS-9共有メモリ処理クラス(SBSW用)・実装部
*/
#include "CprocCommonInclude.h"

#include "SBSWDataMemory.h"
#include "SbConfig.h"
#include "SbSwExclusion.h" ///<共有メモリ排他制御用
#include "SbSwConfig.h"
#include "MutexLock.h"

#define DEBUG_PRINT 0

WORD SBDataMemory::sbUpFlgStock[SB_DATA_NUM] = {0};

/*
   FEDCBA98 76543210  
   11110111 11001000  (=0xF7C8 V5.1)
   01110111 11001000  (=0x77C8 V5.0)
   01110101 11001000  (=0x75C8 V4.0)
00.$SB0		運転中信号(パルス)			通知
01.$SB1		運転中信号(常時ON)			通知
02.$SB2		画面切換ストローブ			通知
03.$SB3		システムメニュー移行禁止	制御
04.$SB4		バッテリーLO通知			通知
05.$SB5		数値・文字入力中検出		通知
06.$SB6		バックライト輝度調整(高輝度)	制御
07.$SB7		バックライト輝度調整(中輝度)	制御
08.$SB8		バックライト輝度調整(低輝度)	制御
09.$SB9		バックライト消灯制御		制御(V5.0)
0A.$SB10	バックライト点滅制御		制御
0B.$SB11	バックライト状況			通知
0C.$SB12	連続ブザー					制御
0D.$SB13	断続ブザー短音				制御
0E.$SB14	断続ブザー長音				制御
0F.$SB15	ビデオ表示制御				通知・制御(V5.1)

FEDCBA98 76543210  
00111111 11111111 (=0x3FFF V4.0)
00000001 11111111 (=0x01FF V3.0)
00.$SB16	ポートA NTリンク優先登録(1:N時)	制御
01.$SB17	ポートB NTリンク優先登録(1:N時)	制御
02.$SB18	ﾃﾝﾎﾟﾗﾘｰ入力ｷｰﾊﾟｯﾄﾞ表示			制御
03.$SB19	入力禁止						制御
04.$SB20	コントラスト調整(+10段階) (STNでのみ有効)	制御
05.$SB21	コントラスト調整(+1段階)  (STNでのみ有効)	制御
06.$SB22	コントラスト調整(-1段階)  (STNでのみ有効)	制御
07.$SB23	コントラスト調整(-10段階) (STNでのみ有効)	制御
08.$SB24	ﾋﾞﾃﾞｵｷｬﾌﾟﾁｬｰ実行				通知・制御
09.$SB25	画面印刷開始					制御(V4)
0A.$SB26	画面印刷終了					制御(V4)
0B.$SB27	ﾌﾟﾘﾝﾀﾃｽﾄﾊﾟﾀｰﾝ印字				制御(V4)
0C.$SB28	ﾌﾟﾘﾝﾀﾍｯﾄﾞｸﾘｰﾆﾝｸﾞ				制御(V4)
0D.$SB29	ﾌﾟﾘﾝﾀ稼動状況					制御(V4)
0E.$SB30	ﾌﾟﾘﾝﾀ異常						通知(V4)
0F.$SB31	ﾌﾟﾘﾝﾀｽﾃｰﾀｽ						通知(V4)

FEDCBA98 76543210  
11101111 11111111 (=0xEFFF)
00.$SB32	アラーム/イベント履歴初期化		通知・制御
01.$SB33	アラーム/イベント履歴保存		通知・制御
02.$SB34	$HB/$HW初期化					通知・制御
03.$SB35	データログ初期化				通知・制御
04.$SB36	データログ保存					通知・制御
05.$SB37	操作ログ初期化					通知・制御
06.$SB38	操作ログ保存					通知・制御
07.$SB39	機能部品操作ログ実行			制御
08.$SB40	画面切換操作ログ実行			制御
09.$SB41	マクロ実行操作ログ実行			制御
0A.$SB42	エラーログ初期化				通知・制御
0B.$SB43	エラーログ保存					通知・制御
0C.$SB44	予約							－
0D.$SB45	マクロエラーダイアログ表示制御	制御
0E.$SB46	マクロ実行エラー通知			通知・制御(V3.02で変更)
0F.$SB47	履歴処理エラーフラグ			通知・制御(V3.02で変更)

FEDCBA98 76543210  
00000000 00100011 (=0x0023)
00.$SB48	メモリカード残量警告フラグ		通知・制御
01.$SB49	メモリカード電源OFF				通知・制御
02.$SB50	メモリカード取り外し			通知
03.$SB51	データログ定期保存中			通知
04.$SB52	データブロック制御通知			通知
05.$SB53	スクリーンセーバ禁止			通知・制御
06.$SB54	ログイン状態１					通知
07.$SB55	ログイン状態２					通知
08.$SB56	ログイン状態３					通知
09.$SB57	ログイン状態４					通知
10.$SB58	ログイン状態５					通知
*/
/*   SB/SWデータ取得制御用  **/
const int SB_Notice[SB_DATA_NUM] = {0xF7C8,0x3FFF,0xEFFF,0x23};	///< SB通知・制御フラグ（0:通知/1:制御）V6-

/*
/// 従来定義のものは48ビット以降へセットしておく必要がある
*/
/*  $SB対応表  */
/*  (配列内に指定された値+48ビット)のデータエリアに読み出したものと同じデータをセットする */
/*  配列番号の中身が99のところは、従来は未定義なのでデータをセットする必要はない		  */
/*	OMRON版から本来        0     1     2     3     4     5     6     7     8    9  */
int SB_arrayFromOM[64] = { 0,    99,   99,   99,   99,   11,   99,   99,   99,  99,	/* 0 */
 						   99,   99,   99,   99,   99,   99,   99,   99,   5,   16,	/* 10 */
						   99,   21,   22,   23,   99,   99,   99,   99,   99,  99,	/* 20 */
						   99,   99,   99,   24,   12,   99,   25,   99,   26,  18,	/* 30 */
						   19,   20,   99,   27,   29,   30,   31,   99,   99,	99, /* 40 */
						   99,   99,   99,   99,   99,   99,   99,   99,   99,  99, 
					       99,   99,   99,   99,
			           };

const unsigned short UPDATE_STROBE = 0x0004;
const int PULSE_SIGNAL = 0x0003;
const unsigned short PULSE_INTERVAL_BIT = 0x0001;
const unsigned short USUAL_ON_BIT = 0x0002;

/** 
	@brief コンストラクタ
*/
SBDataMemory::SBDataMemory()
{
	SbConfig   sbRunData;
	///データエリア取得
	sbData = sbRunData.getDataArea();
	///更新フラグ領域
	sbUpFlg = sbRunData.getUpdateFlag();
	///拡張フラグ
	sbExtFlg = sbRunData.getExtFlag();
}

/** 
	@brief データセット(通常書き込み用) 
	@param id  [in] データID(bitデータ)
	@param data [in] セットするデータ(0/1)
	@param proc  [in] プロセスID
	@return true/false
*/
bool SBDataMemory::set(unsigned short id, const BYTE* data, int proc)
{
	div_t  d = div(id, 16);
	if( id < 0 || d.quot > SB_DATA_NUM ) return false;
	if (data == NULL) return false;

	WORD dt = *((WORD*) data);
	Thread_Unsuspendable lock;
	{
		SbExclusion  sema; //SB領域排他制御用
		///データをセット
		if( 1 == dt ){
			sbData[d.quot] |= BIT((unsigned short)(d.rem));
		}else{
			sbData[d.quot] &= ~BIT((unsigned short)(d.rem));
		}
		///更新フラグをON
		SbUpFlgExclusion  upSema;
		sbUpFlg[d.quot] |= BIT((unsigned short)(d.rem));
	}
	return true;
}
/** 
	@brief データ取得
	@param id [in] 取得するデータID
	@param data [out] 取得するデータのバッファ
	@param proc [in] プロセスID
*/
bool SBDataMemory::get(unsigned short id, BYTE* data, int proc)
{
	///@todo idの引数チェック
	if( id < 0 || id > SB_DATA_NUM ) return false;
	if (data == NULL) return false;
	Thread_Unsuspendable lock;
	{
		SbExclusion  sema; //SB領域排他制御用
		memcpy(data, static_cast<void*>(&sbData[id]), 2);
	}
	return true;
}
/** 
	@brief 読み出したデータを共有メモリに書き出す
	@param areaNo [in] データをセットする配列番号
	@param _data [in] セットするデータ (16ビット分)
*/
void SBDataMemory::setReadData(int areaNo, WORD _data)
{
	if(areaNo < 0) return;
	WORD tmp;
	///通知フラグを作成
	Thread_Unsuspendable lock;
	{
		SbExclusion  sema; //SB領域排他制御用
		SbUpFlgExclusion  semaflg;
		tmp = ~sbUpFlg[areaNo] & SB_Notice[areaNo] & sbExtFlg[areaNo] & ~sbUpFlgStock[areaNo];
		for(unsigned short i=0; i < 16; i++ ){
			if (tmp & BIT(i)){
				if(_data & BIT(i)){
					sbData[areaNo] |= BIT(i);
				}else{
					sbData[areaNo] &= ~BIT(i);
				}
			}
		}
	}
}

/** 
	@brief 読み出したデータを共有メモリに書き出す為の処理
	@param data [in] 読み出したデータ(48ビット分)
*/
void SBDataMemory::setReadData(WORD* _data)
{
	if( _data == NULL ) return;
	/// リファクタリング対象(offset loopEndは外部から指定のほうがよさげ)
	SbConfig cfg;
	int offset = cfg.getOffset();
	int loopEnd = offset + cfg.getAreaLen();
	for(int i = offset, cnt = 0; i < loopEnd; i++, cnt++)
	{
		setReadData( i, _data[cnt] );
	}
	return;
}

/** 
 * $SB/$SWの変化を割付アドレスに書き込む関数である。 \n
 * @param	unsigned short _id \n
 *			I:$SB番号 \n
 * @param	WORD nData \n
 *			I:書き込みデータ \n
 * @return	NONE \n
 * @see		CFins0104Response::setSBSWData() \n
 * @note	2006.02.16	[NSV623A]NT互換開発　新規作成 \n
*/
void SBDataMemory::setReadDataBit(unsigned short _id, WORD nData)
{
	if(_id < 0) return;
	WORD tmp;
	div_t ref = div(_id, 16);
	///通知フラグを作成
	Thread_Unsuspendable lock;
	{
		SbExclusion  sema; //SB領域排他制御用
		SbUpFlgExclusion  semaflg;
		tmp = ~sbUpFlg[ref.quot] & SB_Notice[ref.quot] & sbExtFlg[ref.quot] & ~sbUpFlgStock[ref.quot];
		if (tmp & BIT((unsigned short)ref.rem)){
			if(nData == 1){
				sbData[ref.quot] |= BIT((unsigned short)ref.rem);
			}else{
				sbData[ref.quot] &= ~BIT((unsigned short)ref.rem);
			}
		}
	}

}

/** 
	@brief データセット
	@param startID[in] 書き込み開始位置
	@param data [in] セットするデータ(群)
	@param dataCnt [in] データ数
*/
void SBDataMemory::setReadData(unsigned short startID,WORD* _data, int dataCnt)
{
	if( _data == NULL ) return;
	if( dataCnt <= 0 ) return;
	if((dataCnt+startID) > SB_DATA_NUM) return;
	int cnt = 0;
	for(int i = startID, cnt = 0; cnt < dataCnt; i++, cnt++)
	{
		setReadData( i, _data[cnt] );
	}
}

/** 
	@brief 更新フラグをチェックする
	@retval true : 更新あり
	@retval false : 更新なし
*/
bool SBDataMemory::upDateCheck(void)
{
	bool ret = false;
	Thread_Unsuspendable lock;
	{
		SbUpFlgExclusion  sema;
		for(int i = 0; i < SB_DATA_NUM; i++)
		{
			if(sbUpFlg[i]) ret = true;
		}
	}
	return ret;
}

/** 
	@brief 生存信号、常時ONをセットする
	@return 更新あり/なし
	@todo1. 2006.09.16	[NSV670]NT互換開発
*/
void SBDataMemory::pulseDateSet(void)
{
	Thread_Unsuspendable lock;
	{

		///todo1. 2006.09.16	[NSV670]NT互換開発
		SbConfig   sbRunData;
		if(sbRunData.getNTCompatible() > 0){	// NT互換
			if(sbRunData.getRunSignalUpdate() == 0){
				return;
			}
		}

		if (sbExtFlg[0] & PULSE_SIGNAL){  ///@todo V6までは問題ないが、SB0,SB1を1セットで扱ってよいか？
			///更新フラグをON
			SbUpFlgExclusion  upsema;
			sbUpFlg[0] |= PULSE_SIGNAL;
		}
		SbExclusion  sema; //SB領域排他制御用
		sbData[0] ^= PULSE_INTERVAL_BIT;  ///ビットを反転
		sbData[0] |= USUAL_ON_BIT;
	}
}

/** 
	@brief 書き込みデータ取得
	@param id [in] 取得するデータID(SB[？？])ビット単位(0～)
	@param data [out] 取得されたデータ(チャネル単位)
	@return	取得されたデータ数(チャネル単位)
			チェックはビット単位で行うように変更
	@todo 1.	2006.02.20 [NSV670]NT互換標準化対応 \n
*/
bool SBDataMemory::getWriteData(unsigned short _id, WORD* data, int nNTCompatible )
{
	if(data == NULL) return false;
	div_t ref = div(_id, 16);
	if( _id < 0 || ref.quot > SB_DATA_NUM ) return false;

	// 更新フラグをチェックする
	bool ret = false;
	Thread_Unsuspendable lock;
	{
		SbExclusion  sema; //SB領域排他制御用
		SbUpFlgExclusion  upsema;

		/// 2006.02.20	todo 1.
		/// 変化はなくても値は戻すようにする
		if( nNTCompatible > 0 ){
			*data = (0 == (sbData[ref.quot] & BIT((unsigned short)ref.rem))) ? 0 : 1;
		}

		if(
			((sbUpFlg[ref.quot] & BIT((unsigned short)ref.rem)) > 0) &&
			((sbExtFlg[ref.quot] & BIT((unsigned short)ref.rem)) > 0)
		){
			*data = (0 == (sbData[ref.quot] & BIT((unsigned short)ref.rem))) ? 0 : 1;
			sbUpFlg[ref.quot] &= ~BIT((unsigned short)ref.rem);
			sbUpFlgStock[ref.quot] |= BIT((unsigned short)ref.rem);
			ret = true;
		}
	}
	return ret;
}

/** 
	@brief データエリアクリア
*/
void SBDataMemory::clear()
{
	Thread_Unsuspendable lock;
	{
		//おそらく使用することは無いと思われる
		SbExclusion  sema; //SB領域排他制御用
		memset(static_cast<void*>(sbData), 0, sizeof(WORD)*SB_DATA_NUM);
	}
}

/**
	@brief INTAPANELの制御ビットを編集する
*/
void SBDataMemory::setControlData()
{
	Thread_Unsuspendable lock;
	{
		SbExclusion  sema;
		for (int areaNo = 0; areaNo < SB_DATA_NUM; areaNo++){
			int bitNo = areaNo * 16;
			for(unsigned short i=0; i < 16; i++ ){
				if (99 == SB_arrayFromOM[bitNo+i]) continue;
				///該当するビットエリアを取得
				int bitPos = SB_arrayFromOM[bitNo+i];
				div_t info = div( bitPos, 16 );
				if(0 == (sbData[areaNo] & BIT(i))){
					sbData[info.quot+SB_DATA_NUM] &= ~BIT((unsigned short)info.rem);
				}else{
					sbData[info.quot+SB_DATA_NUM] |= BIT((unsigned short)info.rem);
				}
			}
		}
		///画面更新ストローブの更新(非通知設定の場合)
		if (!(sbExtFlg[0] & UPDATE_STROBE)){
			if (sbData[0] & UPDATE_STROBE){
				sbData[0] &= ~UPDATE_STROBE;
			}
		}
	}
}

/**
	@brief 更新情報をクリアする
*/
void SBDataMemory::clearUpdateFlag()
{
	Thread_Unsuspendable lock;
	{
		SbUpFlgExclusion  sema; ///SB領域排他制御用
		memset(static_cast<void*>(sbUpFlgStock), 0, sizeof(WORD) * SB_DATA_NUM);
	}
}

/**
	@brief更新フラグをロールバックする
*/
void SBDataMemory::rollbackUpdateFlag()
{
	Thread_Unsuspendable lock;
	{
		SbUpFlgExclusion  sema; ///SB領域排他制御用
		for (int i = 0; i < SB_DATA_NUM; i++){
			sbUpFlg[i] |= sbUpFlgStock[i];
			sbUpFlgStock[i] = 0;
		}
	}
}

/**
	@brief デストラクタ
*/
SBDataMemory::~SBDataMemory()
{
}

/**
 * 生存信号をOFFにする関数である。 \n
 * 本関数はNT互換のために作成した関数である。 \n
 * @param	NONE \n
 * @return	NONE \n
 * @see		StopMonitor::exec() \n
 * @note	2006.03.08	[NSV623A]NT互換開発　新規作成 \n
*/
void SBDataMemory::runSignalOFF(void)
{
	Thread_Unsuspendable lock;
	{
		if (sbExtFlg[0] & PULSE_SIGNAL){  ///@todo V6までは問題ないが、SB0,SB1を1セットで扱ってよいか？
			///更新フラグをON
			SbUpFlgExclusion  upsema;
			sbUpFlg[0] |= PULSE_SIGNAL;
		}
		SbExclusion  sema; //SB領域排他制御用
		sbData[0] &= ~(PULSE_INTERVAL_BIT);
		sbData[0] &= ~(USUAL_ON_BIT);
	}
}

