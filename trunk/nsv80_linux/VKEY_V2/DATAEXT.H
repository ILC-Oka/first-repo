#pragma pack(2)

typedef struct _OMKEY{
	LONG lID;		//処理ID
} OMKEY,*POMKEY;

//処理ID
#define OMK_NKEY_START 0	//仮想キーボード
// 0 1 2 3 4 5 6 7 8 9
//----------------------
// 1 2 3 4 5 6 7 8 9 0
// - ^ \ Q W E R T Y U
// I O P @ [ A S D F G
// H J K L ; : ] Z X C
// V B N M , . / _ 
#define OMK_NKEY_END 47	//仮想キーボード
#define OMK_CAPS 100	//CAPS
#define OMK_SHIFT 101	//SHIFT
#define OMK_ZEN 102		//全角
#define OMK_ENG 103		//英数
#define OMK_KATA 104	//カタカナ
#define OMK_HIRA 105	//ひらがな
#define OMK_KAN 110		//漢字
#define OMK_KAN_NEW 111	//漢字
						//(OMK_KANは使われていないようだが,念のため別のものを定義する) s.okui 2004.04.27

#define OMK_KANJI_START 200	//漢字キーボード
// 0 1 2 3 4 5 6 7 8 9
//----------------------
// ｱ ｲ ｳ ｴ ｵ ｶ ｷ ｸ ｹ ｺ
// ｻ ｼ ｽ ｾ ｿ ﾀ ﾁ ﾂ ﾃ ﾄ
// ﾅ         ﾊ
// ﾏ         ﾔ x ﾕ x ﾖ
// ﾗ         ﾜ x x 記全
#define OMK_KANJI_END 249	//漢字キーボード
#define OMK_KANA 300	//漢字キーボード カナ
#define OMK_PREV 301	//漢字キーボード 前頁
#define OMK_NEXT 302	//漢字キーボード 次頁

#define OMK_TEST 9999	//テスト用

//処理情報
typedef struct _OMKEY_INFO{
	short caps;		//CAPS 1:ON
 	short shift;	//SHIFT 1:ON
 	short zen;		//全角 1:全角
 	short eng;		//英数
 	short kata;		//カタカナ
 	short hira;		//ひらがな

} OMKEY_INFO;


#define OMK_START_CW 100	//テスト用 処理情報格納先
#define OMK_DEBUG_NT 1		//テスト用 NTでのデバック

#define OMK_PINYIN_START	400	// ピンインキーボードStart	
#define OMK_PINYIN_END	    449	// ピンインキーボードEnd
#define OMK_PINYIN_KEY		500	// ピンインキー
#define OMK_BUSHOU_KEY		501	// 「部」キー	
#define OMK_PREV_C			502	// 前頁キー	
#define OMK_NEXT_C			503	// 次頁キー	
#define OMK_BUSHOU_START	600	// 部首キーボード　Start	
#define OMK_BUSHOU_END		629	// 部首キーボード　End	
#define OMK_TR_986			986	// フレームのアドレス	
#define OMK_TR_985			985	// リストのアドレス	
#define OMK_KIGOU			846	// 記号数
#define OMK_KIGOU_KEY		39	// 「記」キー
#define OMK_ZEN_KEY			49	// 「全」キー
#define OMK_SCREEN_PY		0	//	ピンインキーボード
#define OMK_SCREEN_BS		1	//　部首キーボード
#define OMK_SCREEN_PK		2	//	ピンインの漢字表示
#define OMK_SCREEN_BK		3	//　部首の漢字表示　

// Added by zzl 2005/12/08 begin
typedef struct _OMLISTEX {
	BOOL bUpdate;	//更新フラグ
} OMLISTEX,*POMLISTEX; //リスト拡張機能
// Added by zzl 2005/12/08 end

#pragma pack()
