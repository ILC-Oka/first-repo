/** @file
	@brief Runアドレスデコードクラス・宣言部

*/
#ifndef ___CFINS_DECODER_H___
#define ___CFINS_DECODER_H___

#include "CNSDecoder.h"

#define DECODER_DATATYPE_ERROR -3 ///< 部品のデータタイプとタグリストのデータタイプの不一致エラー


/** @class
	@brief 		Finsアドレスデコードクラス
	@note		RUNから渡された文字列(3:DM00100など)を分解し、
				FINSコマンドのパラメータとしてDecodeInfクラスにセットするクラス。\n
	
	@todo 1.	2007.01.19 getChannelNoのkindを-1で初期化（エラー値として機能させるため）
*/
class CFinsDecoder : public CNSDecoder{
public:
	/// コンストラクタ
	CFinsDecoder() : CNSDecoder( IOKIND_NAME ){}
	
	/// デコード処理メイン関数
	virtual BYTE *decode( BYTE *host, DecodeInf& inf );
	
	/// デバイス番号取得処理
	int getChannelNo( BYTE* ioType ){
		/// todo 1.	2007.01.19 oneByOneSearchで失敗した場合-1を返すようにする。
		//int kind;
		int kind = -1;
		oneByOneSearch( ioType, &kind );
		return kind;
	}

	/// デストラクタ
	~CFinsDecoder(){}
private:
	/// 2007.08.06 ホストに応じたデコード処理	
	short decodeHost( char *decodeStr, DecodeInf& inf, int nHostType );
	
	/// オムロン・温調用デコード処理
	short decodeHostForOm(char *decodeStr, DecodeInf& inf);
	
	/// 三菱アドレス用デコード処理
	short decodeHostForMitsu(char *host, DecodeInf& inf);
	
	/// 2006.01.13	[NSV660]マルチベンダ(Siemens)対応
	short decodeHostForSiemens(char *host, DecodeInf& inf);
	
	/// 2006.03.24	[NSV660]新温調ユニット(EJ1/E5CN)対応
	short decodeHostForThermoEJ1(char *host, DecodeInf& inf, int nType);
	
	/// 2006.06.19	[NSV660]三菱計算機リンク対応
	short decodeHostForMelsecAC24(char *host, DecodeInf& inf);
		
	/// 2006.10.11	[NSV670]安川MPシリーズ対応
	short decodeHostForYasukawaMP( char *host, DecodeInf& inf )	;
	
	/// 2007.08.06	[NSV700] 三菱Qシリーズ対応
	short decodeHostForMelsecQ_MC( char* host, DecodeInf& inf );
	
	/// 2007.09.19 [NSV800] RockWell DF1対応
	short decodeHostForDF1( char* host, DecodeInf& inf );

	/// 2008.01.30	[NSV800]CJ2/EIP対応
	short decodeHostForCJ2( char *host, DecodeInf& inf );
	short decodeHostForTAG( const char *host, DecodeInf& inf );
	short decodeHostForFA_M3( char *host, DecodeInf& inf );

};

#endif //___CFINS_DECODER_H___
