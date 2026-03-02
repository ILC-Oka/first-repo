//
//	INTAPANEL Ver2
//
//	標準組み込み部品用共通ヘッダ
//	
//  あらかじめ下記インクルードが必要です。
//    #include "IPSSBLD.H"
//    #include "IPSSRUN.H"
//
//
#ifndef _PARTSCOMM_INC
#define _PARTSCOMM_INC

#ifdef _WIN32_WCE
#define _TCHAR TCHAR
#endif

//  動画種類 
//
#define ACT_BUTTON1 1                                    //  標準ボタン動画 
#define ACT_BUTTON2 2                                    //  高機能ボタン動画 
#define ACT_BUTTON3 3                                    //  特殊ボタン動画 
#define ACT_LAMP    4                                    //  ランプ動画 
#define ACT_STRING  5                                    //  文字列動画 
#define ACT_NUM     6                                    //  数値動画 
#define ACT_TABLE   7                                    //  表動画 
#define ACT_DATE    8                                    //  日付動画 
#define ACT_TIME    9                                    //  時間動画 
#define ACT_LABEL  10                                    //  ラベル動画 
#define ACT_FRAME  11                                    //  フレーム動画 
#define ACT_LIST   12                                    //  リスト動画 
#define ACT_USER   13                                    //  ユーザ定義動画 
#define ACT_BITMAP 14                                    //  ビットマップ動画 

//	VER2	--->
#define ACT_BAR    15					//	棒グラフ動画
#define ACT_CIRCLE 16					//	円グラフ動画
#define ACT_TREND  17					//	トレンドグラフ動画
#define ACT_METER  18					//	メータ動画
#define ACT_KEY    19					//	キー入力動画
#define ACT_MOVE   20					//	BMP移動動画
#define ACT_MARK   21					//	BMP切替え動画
#define ACT_SWITCH 22					//	ワードスイッチ動画
#define ACT_ALM    23					//	アラーム表示動画
#define ACT_ALMSMR 24					//	アラームサマリ動画
#define ACT_LEVEL  25					//	レベル表示動画
//	VER2	<---

#define ACT_USER_BASE 1000                               //  USER動画のベース値 
#define ACT_BUTTON1_USER (ACT_BUTTON1+ACT_USER_BASE)     //  標準ボタンUSER動画 
#define ACT_BUTTON2_USER (ACT_BUTTON2+ACT_USER_BASE)     //  高機能ボタンUSER動画 
#define ACT_BUTTON3_USER (ACT_BUTTON3+ACT_USER_BASE)     //  特殊ボタンUSER動画 
#define ACT_LAMP_USER    (ACT_LAMP+ACT_USER_BASE)        //  ランプUSER動画 
#define ACT_STRING_USER  (ACT_STRING+ACT_USER_BASE)      //  文字列USER動画 
#define ACT_NUM_USER     (ACT_NUM+ACT_USER_BASE)         //  数値USER動画 
#define ACT_TABLE_USER   (ACT_TABLE+ACT_USER_BASE)       //  表USER動画 
#define ACT_DATE_USER    (ACT_DATE+ACT_USER_BASE)        //  日付USER動画 
#define ACT_TIME_USER    (ACT_TIME+ACT_USER_BASE)        //  時間USER動画 
#define ACT_LABEL_USER   (ACT_LABEL+ACT_USER_BASE)       //  ラベルUSER動画 
#define ACT_FRAME_USER   (ACT_FRAME+ACT_USER_BASE)       //  フレームUSER動画 
#define ACT_LIST_USER    (ACT_LIST+ACT_USER_BASE)        //  リストUSER動画 
#define ACT_BITMAP_USER  (ACT_BITMAP+ACT_USER_BASE)      //  ビットマップ動画 
//	VER2	--->
#define ACT_BAR_USER	 (ACT_BAR+ACT_USER_BASE)	//	棒グラフ動画
#define ACT_CIRCLE_USER	 (ACT_CIRCLE+ACT_USER_BASE)	//	円グラフ動画
#define ACT_TREND_USER	 (ACT_TREND+ACT_USER_BASE)	//	トレンドグラフ動画
#define ACT_METER_USER   (ACT_METER+ACT_USER_BASE)	//	メータ動画
#define ACT_KEY_USER     (ACT_KEY+ACT_USER_BASE)	//	キー入力動画
#define ACT_MOVE_USER    (ACT_MOVE+ACT_USER_BASE)	//	BMP移動動画
#define ACT_MARK_USER	 (ACT_MARK+ACT_USER_BASE)	//	BMP切替え動画
#define ACT_SWITCH_USER  (ACT_SWITCH+ACT_USER_BASE)	//	ワードスイッチ動画
#define ACT_ALM_USER     (ACT_ALM+ACT_USER_BASE)	//	アラーム表示動画
#define ACT_ALMSMR_USER  (ACT_ALMSMR+ACT_USER_BASE)	//	アラームサマリ動画
#define ACT_LEVEL_USER   (ACT_LEVEL+ACT_USER_BASE)	//	レベル表示動画
//	VER2	<---


//  プロジェクト定数定義 
#define PAGE_COMMENT_SIZE 64                    //  画面コメントサイズ
#define FILE_NAME_MAX 12                        //  ファイル名(拡張子込)
#define PASSWORD_MAX 5                          //  パスワード登録数 
#define PASSWORD_LEN 16                         //  パスワード文字列長 
#define BLINK_NUM 10                            //  フリッカ種類 
#define UNIT_NUM 1000                           //  単位種類 
#define UNIT_NUM_FIXED 1018                     //  単位種類 (固定倍率最大No)
												//  NSV6 1012→1018に拡張
#define UNIT_LEN 8                              //  単位文字列長 
#define MAX_LANGUAGE 16                         //  最大言語数 
#define PANEL_VK 0x100                          //  仮想キーコードオフセット
#define PANEL_CTRL 0x8000                       //  Ctrl+キーコードオフセット
#define PANEL_SHIFT 0x4000                      //  Shift+キーコードオフセット
#define CM_MAX 16                               //  CMの最大数 
#define PANEL_COL_MAX 256                       //  色の最大数 
#define STRING_MAX_CHAR           256           //  最大文字数 
//	VER2	--->
#define MAX_COMMENT 32                          //  コメント文字数
#define MAX_PARTSDLL_NAME 16			//  部品識別名の長さ
#define MAX_MESSAGE_NUM 200				//	メッセージ最大数
#define MAX_WINDOW_SIZE_X 2560			//	最大ウィンドウサイズ（X方向）
#define MAX_WINDOW_SIZE_Y 1920			//	最大ウィンドウサイズ（Y方向）
//	VER2	<---

//  動画共通定数 
//  ==== デバイスアドレス ====
#define DEVICE_NAME_LENGTH          20          //  名前の長さ 

//  ==== 銘板 ====
#define CAPTION_MAX_LENGTH         64           //  銘板の長さ 

//  ==== アドレスタイプ ====
#define TYPE_NON 0                              //  型未決定 
#define TYPE_CHAR 1                             //  char型 
#define TYPE_BYTE 2                             //  byte(unsigned char)型 
#define TYPE_SHORT 3                            //  short型
#define TYPE_WORD 4                             //  WORD(unsigned short)型
#define TYPE_LONG 5                             //  long型
#define TYPE_ULONG 6                            //  unsigned long型
#define TYPE_FLOAT 7                            //  float型
#define TYPE_DOUBLE 8                           //  double型
#define TYPE_CB 9                               //  long long型
#define TYPE_CW 10                              //  unsigned long long
#define TYPE_CWL 11                             //  共有メモリCW(2WORD)
#define TYPE_LOCAL 12                           //  ローカルデバイス
#define TYPE_LOCALL 13                          //  ローカルデバイス
#define TYPE_FILE 14                            //  ファイル
#define TYPE_NET_CB 15                          //  ローカルデバイス
#define TYPE_NET_CW 16                          //  �l�b�g���[�NVLINKS-CW(予約)
#define TYPE_NET_CWL 17                         //  �l�b�g���[�NVLINKS-CW(予約)
#define TYPE_SB 18                              //  共有メモリSB
#define TYPE_SW 19                              //  共有メモリSW
#define TYPE_NET_SB 20                          //  �l�b�g���[�NVLINKS-SB(�\��)
#define TYPE_NET_SW 21                          //  �l�b�g���[�NVLINKS-SW(�\��)
#define TYPE_BIT_CW 22                          //  ���L������CW(BIT�w��)

#define TYPE_TAGDEVICE 		128                 // タグ変数			0x80
#define TYPE_TAGDEVICE_BOOL 129                 // タグ変数(BYTE)	0x81
#define TYPE_TAGDEVICE_BYTE 130                 // タグ変数(BYTE)	0x82
#define TYPE_TAGDEVICE_WORD 131                 // タグ変数(WORD)	0x83
#define TYPE_TAGDEVICE_LONG 132                 // タグ変数(LONG)	0x84
#define TYPE_TAGDEVICE_LONGLONG 133             // タグ変数(LONG)	0x85

//	VER2	--->
//  ==== 仮想キー表示位置 ====
#define KEYPOS_AUTO 0                           //  自動計算 
#define KEYPOS_WIN_LEFT_TOP 1                   //  ウィンドウの左上
#define KEYPOS_WIN_RIGHT_TOP 2                  //  ウィンドウの右上
#define KEYPOS_WIN_LEFT_BOTTOM 3                //  ウィンドウの左下
#define KEYPOS_WIN_RIGHT_BOTTOM 4               //  ウィンドウの右下
#define KEYPOS_WIN_CENTER 5                     //  ウィンドウの中央
#define KEYPOS_INPUT 6				//  直接指定
#define KEYPOS_MAX KEYPOS_INPUT			//  仮想キー位置最大値
//	VER2	<---

//  ==== キーボードタイプ ====
#define STRING_KEY_FULL             0           //  フルキーボード 
#define STRING_KEY_TENKEY1_DEC      1           //  0-9,.
#define STRING_KEY_TENKEY1_HEX      2           //  0-9,A-F,.
#define STRING_KEY_TENKEY2_DEC      3           //  0-9,.,-,+
#define STRING_KEY_TENKEY2_HEX      4           //  0-9,A-F,.,-,+
#define STRING_KEY_TENKEY3_DEC      5           //  0-9,.,-,+,*,/
#define STRING_KEY_TENKEY3_HEX      6           //  0-9,A-F,.,-,+,*,/
#define STRING_KEY_MAX STRING_KEY_TENKEY3_HEX   //  最大

#define STRING_KEY_FULL_LARGE             100           //  フルキーボード大型 
#define STRING_KEY_TENKEY1_DEC_LARGE      101           //  0-9,.大型
#define STRING_KEY_TENKEY1_HEX_LARGE      102           //  0-9,A-F,.大型
#define STRING_KEY_TENKEY2_DEC_LARGE      103           //  0-9,.,-,+大型
#define STRING_KEY_TENKEY2_HEX_LARGE      104           //  0-9,A-F,.,-,+大型
#define STRING_KEY_TENKEY3_DEC_LARGE      105           //  0-9,.,-,+,*,/大型
#define STRING_KEY_TENKEY3_HEX_LARGE      106           //  0-9,A-F,.,-,+,*,/大型
#define STRING_LARGE_KEY_MAX STRING_KEY_TENKEY3_HEX_LARGE   //  最大


//  =================================================================
//  フリッカ
//  =================================================================
//  ==== フリッカタイプ ====
#define BLINK_TYPE_1                0           //  枠１ドット 
#define BLINK_TYPE_3                1           //  枠３ドット 
#define BLINK_TYPE_5                2           //  枠５ドット 
#define BLINK_TYPE_ALL              3           //  全体 
#define BLINK_TYPE_STR              4           //  文字列 

//  ==== フリッカタイミング ====
#define BLINK_TIMING 10
#define BLINK_TIMING0 200
#define BLINK_TIMING1 400
#define BLINK_TIMING2 600
#define BLINK_TIMING3 800
#define BLINK_TIMING4 1000
#define BLINK_TIMING5 1200
#define BLINK_TIMING6 1400
#define BLINK_TIMING7 1600
#define BLINK_TIMING8 1800
#define BLINK_TIMING9 2000

//  ==== ユーザ部品のライブラリ名 ====
#define BUTTON_LIBNAME_LENGTH       25          //  ライブラリ名の長さ 
                                                //  xxxxxxxx.xxx::xxxxxxxx
                                                //  ファイル.拡張子::部品名

//  ==== ユニコードID ====
#ifndef	PARTS_CHARCODE_MULTIBYTE		// PnlComm.hでもdefineしているので、2重defineしないようにifndefをつける。
#define	PARTS_CHARCODE_MULTIBYTE		(0)		// 文字コードマルチバイト
#define	PARTS_CHARCODE_UTF16			(1)		// 文字コードUTF16(UCS2)
#define	PARTS_CHARCODE_UTF8				(2)		// 文字コードUTF8

#define	PARTS_GET_CHARCODE_TYPE(pMem)	((0!=pMem->nUnicode)?((0!=pMem->nUnicodeType)?(PARTS_CHARCODE_UTF8):(PARTS_CHARCODE_UTF16)):PARTS_CHARCODE_MULTIBYTE)

#define	UNIT_SIZE_OF_UTF8				(3)		// UTF8の1文字あたりのデータサイズは3byteとする。
#endif

//  ==== デフォルトパス ====
//#define MAKE_PROJ_PATH_APTR1 	"/fr1"		/* FROM Path 1 */

#define FONT_NAME_LENGTH            32          //  フォント名の長さ 
//  フォント指定構造体 

#endif						//	_PNLCOMM_INC
