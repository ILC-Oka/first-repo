/** @file
	@brief OS-9共有メモリ処理クラス(SBSW用)・宣言部
*/
#ifndef  __SBSW_DATA_MEMORY_H__
#define  __SBSW_DATA_MEMORY_H__

#include "ConfigData.h"
#include "SharedMemory.h"
/**
	定数定義
*/

/** @class
	@brief OS-9共有メモリ処理クラス(SBSW用)
*/
class SBSWDataMemory : public SharedMemory{
public:
	SBSWDataMemory(){}
	virtual ~SBSWDataMemory(){}
	virtual bool upDateCheck(void) = 0;
	virtual void pulseDateSet(void) = 0;
	virtual bool getWriteData(unsigned short _id, WORD* data) = 0;
	virtual void setReadData(WORD* _data) = 0;
	virtual int  getDataNum() = 0;
	virtual void setControlData() = 0;
	virtual void clearUpdateFlag() = 0;
	virtual void clearUpdateWindowControlFlag() = 0;	///< 2006.09.16	[NSV670]NT互換開発
	virtual void clearUpdateScreenNoFlag() = 0;			///< 2006.09.16	[NSV670]NT互換開発
	virtual void clearUpdateFlagForNT() = 0;			///< 2006.09.16	[NSV670]NT互換開発
	virtual void rollbackUpdateFlag() = 0;
	virtual void rollbackUpdateWindowControlFlag() = 0;	///< 2006.09.16	[NSV670]NT互換開発
	virtual void rollbackUpdateScreenNoFlag() = 0;		///< 2006.09.16	[NSV670]NT互換開発
	virtual void rollbackUpdateFlagForNT() = 0;			///< 2006.09.16	[NSV670]NT互換開発

	virtual  WORD GetswUpFlgStock( int i) = 0;
	virtual void setReadData(unsigned short startID,WORD* _data, int dataCnt) = 0;

/// 2006.09.16	[NSV670]NT互換開発
/// nNTCompatibleの値による状態は以下のとおり
///	0:NT互換なし 1:NT30/620ｼﾘｰｽﾞ 2:NT31/631ｼﾘｰｽﾞ（NT30/620モード） 
	virtual void setReadData(unsigned short startID,WORD* _data, int dataCnt, int nNTCompatible ) = 0;
	virtual bool getWriteData(unsigned short _id, WORD* data, int nNTCompatible) = 0;

private:
};


/** @class
	@brief OS-9共有メモリ処理クラス
*/
class SBDataMemory : public SBSWDataMemory{
public:
	SBDataMemory();
	virtual ~SBDataMemory();
	///データをセットする
	virtual bool set(unsigned short id, const BYTE* data, int proc);
	///データを取得する
	virtual bool get(unsigned short id, BYTE* data, int proc);
	///読み出したデータを共有メモリに書き出す為の処理
	virtual void setReadData(WORD* _data);
	///書き込み用データを取得する 2006.12.05 getWriteDataは3引数のものを呼びだす。
	virtual bool getWriteData(unsigned short _id, WORD* data){ return getWriteData( _id, data, 0 ); }
	virtual bool getWriteData(unsigned short _id, WORD* data, int nNTCompatible );

	///データ数を取得する
	virtual int  getDataNum(){return SB_DATA_NUM;}
	///更新フラグをチェックする
	virtual bool upDateCheck(void);
	///更新データをセットする
	virtual void pulseDateSet(void);
	///共有メモリをクリアする
	virtual void  clear();
	///INTAPANELの制御ビットを編集する
	virtual void setControlData();
	///更新情報をクリアする
	virtual void clearUpdateFlag();
	///通信エラー時に更新フラグをロールバックする
	virtual void rollbackUpdateFlag();
	///todo1.2006.09.16 [NSV670]NT互換対応 
	virtual void rollbackUpdateWindowControlFlag(){ return; }
	virtual void clearUpdateWindowControlFlag(){ return; }
	virtual void rollbackUpdateScreenNoFlag(){ return; }
	virtual void clearUpdateScreenNoFlag(){ return; }
	virtual void rollbackUpdateFlagForNT(){ return; }
	virtual void clearUpdateFlagForNT(){ return; }
	
	virtual  WORD GetswUpFlgStock( int i){ return 0; }
	///読み出したデータを共有メモリに書き出す
	virtual void setReadData(unsigned short startID,WORD* _data, int dataCnt);

	/// 2006.09.16	[NSV670]NT互換開発
	void setReadDataBit(unsigned short _id, WORD nData);
	virtual void setReadData(unsigned short startID,WORD* _data, int dataCnt, int nNTCompatible ){ setReadData( startID, _data, dataCnt); }

	/// 2006.09.16	[NSV670]NT互換開発
	void runSignalOFF(void);

private:
	///読み出したデータを共有メモリに書き出す(従来データエリアにも反映)
	void  setReadData(int areaNo, WORD _data);
private:
	WORD*  sbData;		///< データ領域
	WORD*  sbUpFlg;		///< 更新フラグ
	const short*  sbExtFlg;		///< 拡張フラグ
	static WORD  sbUpFlgStock[SB_DATA_NUM];  ///< 通知時の更新フラグの状態
};

/** @class
	@brief OS-9共有メモリ処理クラス \n
	@todo1.2006.09.16 [NSV670]NT互換対応 ウインドウ制御エリア対応\n
*/
class SWDataMemory : public SBSWDataMemory{
public:
	SWDataMemory();
	virtual ~SWDataMemory();
	///データをセットする
	virtual bool set(unsigned short id, const BYTE* data, int proc = -1);
	///データを取得する
	virtual bool get(unsigned short id, BYTE* data, int proc = -1);
	///読み出したデータを共有メモリに書き出す(従来データエリアにも反映)
	virtual void setReadData(WORD* _data);

	///2006.09.16	[NSV670]NT互換開発
	///読み出したデータを共有メモリに書き出す
	virtual void setReadData(unsigned short startID,WORD* _data, int dataCnt){ setReadData(startID, _data, dataCnt, 0 ); }
	virtual void setReadData(unsigned short startID,WORD* _data, int dataCnt, int nNTCompatible );

	///2006.09.16	[NSV670]NT互換開発
	///書き込み用データを取得する
	virtual bool getWriteData(unsigned short _id, WORD* data){ return getWriteData( _id, data, 0 ); }
	virtual bool getWriteData(unsigned short _id, WORD* data, int nNTCompatible );

	///データ数を取得する
	virtual int  getDataNum(){return SW_DATA_NUM;}
	
	///更新フラグをチェックする
	virtual bool upDateCheck(void);
	
	///更新データをセットする(秒の更新に使用)
	virtual void pulseDateSet(void){}
	
	///共有メモリをクリアする
	virtual void  clear();
	
	///INTAPANELの制御エリアを編集する
	virtual void setControlData();
	
	///更新情報をクリアする
	virtual void clearUpdateFlag();
	
	///todo1.2006.09.16 [NSV670]NT互換対応 ウインドウ制御エリア($SW1～$SW9)の更新情報をクリアする
	virtual void clearUpdateWindowControlFlag();

	///todo1.2006.09.16 [NSV670]NT互換対応 制御エリア($SW0)の更新情報をクリアする
	virtual void clearUpdateScreenNoFlag();

	///通信エラー時に更新フラグをロールバックする
	virtual void rollbackUpdateFlag();

	///todo1.2006.09.16 [NSV670]NT互換対応 通信エラー時にウインドウ制御エリア更新フラグをロールバックする
	virtual void rollbackUpdateWindowControlFlag();

	///todo1.2006.09.16 [NSV670]NT互換対応 通信エラー時に制御エリア($W0)更新フラグをロールバックする
	virtual void rollbackUpdateScreenNoFlag();
	
	///todo1.2006.09.16 [NSV670]NT互換対応 $SW0以外の更新情報をクリアする
	virtual void rollbackUpdateFlagForNT();

	///todo1.2006.09.16 [NSV670]NT互換対応 $SW0以外の更新情報をロールバックする
	virtual void clearUpdateFlagForNT();

	virtual  WORD GetswUpFlgStock( int i){ return swUpFlgStock[i]; }

	
private:
	WORD*  swData;		///< データ領域
	WORD*  swUpFlg;		///< 更新フラグ
	const short*  swExtFlg;	///< 拡張フラグ
	static WORD  swUpFlgStock[SW_DATA_NUM];  ///< 通知時の更新フラグの状態
};

#endif //__SBSW_DATA_MEMORY_H__
