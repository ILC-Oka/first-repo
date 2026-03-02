/** @file
	@brief FinsアドレスのID番号とビット位置のデータプール・宣言部
	読み出したいデータがビットデータの場合でもチャネル読み出しするため、
	このクラスのオブジェクトにビット位置を格納しておく。レスポンスオブジェクトは
	読み出したデータを返す前に、ここにプールした情報を元にチャネルデータを
	ビットデータに変換してRun側に返す。
*/
#ifndef ___ADDRESS_DATA_TYPE_H___
#define ___ADDRESS_DATA_TYPE_H___

#include "nsconst.h"
#include "string.h"
#define  MAX_DATA_NUM  MAX_MONITOR_CANNELS  ///< 1度に処理できるFinsアドレスの最大数

/**
	登録情報を格納する構造体
*/
typedef struct _setDataInfo{
	unsigned short value; ///< アドレスのID(書き込みの時は書き込み値／モニタのときは書き込み位置)
	unsigned short bitPlace; ///< アドレスの位置(0～Bit(15))
}setDataInfo;

/** @class
	@brief FinsアドレスのID番号とビット位置のデータプール
	このクラスの利用者は、Runから送られてきたアドレス情報をFinsアドレスに変換するときに
	このクラスオブジェクトに対し、アドレス情報のID番号とビット位置の情報を
	（Runから送られてきたアドレス情報の）先頭からシーケンシャルにセットしていく。
	また、コマンド送受信後、レスポンスデータをRun側に返す時に、
	このクラスオブジェクトに登録されたデータを先頭からシーケンシャルに読み出し、
	Runが要求するデータがビットの場合はそのビット位置にデータを変換する。
*/
class AddressDataType {
public:
	/// コンストラクタ
	AddressDataType() : pos(0), wpos(0),maxDataCount(0),dataTbl(NULL){}
	/// ID番号の取得
	unsigned short getId(unsigned int num) const;
	/// ビット位置の取得
	WORD getBitPlace(unsigned int num) const;
	/// ID番号とビット位置のセット
	int setData(unsigned short _id, WORD data);
	/// ID番号とビット位置のセット
	int setWriteData(unsigned short _id, WORD data);
	/// オブジェクトのコピー
	AddressDataType & operator=(const AddressDataType &ob);
	/// 登録データ数の取得
	int getDataNum() const { return pos; }
	/// 読み出し終了位置指定子の取得
	int getWriteCount() {return wpos;}
	/// 読み出し終了位置指定子のインクリメント
	void setWriteCount() {wpos++;}
	/// 読み出し終了位置指定子をリセットする
	void resetWritePoint(){wpos = 0;}
	/// データセット可/不可チェック
	bool isSet() const { return (MAX_DATA_NUM > pos) ? true : false; }
	/// 登録データのクリア
	void dataClear();
	/// デストラクタ
	~AddressDataType(){
		freeBuf();
	}
private:
	///データ領域を取得する
	bool allocateBuf();
	///データ領域を開放する
	void freeBuf();
private:
	int pos;  ///< 登録位置指定子
	int wpos; ///< 読み出し終了位置指定子
	setDataInfo*  dataTbl; ///< 登録情報格納用構造体へのポインタ
	int maxDataCount; ///< 現在の最大登録可能チャネル数
};

#endif //___ADDRESS_DATA_TYPE_H___
