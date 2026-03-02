/**************************************************************************
* apt2api.h                                                               *
*-------------------------------------------------------------------------*
* Create                                         01/02/20 A.Matsushita    *
* Add and Change APIs							 01/02/26 A.Matsushita	  *
* 	getLanguageNumber()	add												  *
* 	getVersion()		add						 						  *
*   setContrast()		change type of ret val							  *
* Change										 01/03/02 A.Matsushita    *
*   Add extern C 														  *
*   Change error code for setContrast()									  *
* Change										 01/03/12 A.Matsushita 	  *
*	Change return value and parameters									  *
*		getLanguageType()												  *
*		getVersion()													  *
*		getNSType()														  *
* Add											 01/03/14 A.Matsushita	  *
*	#if !defined(_APT2API_H) & #define _APT2API_H						  *
*
* Add
*	getDataAreaInfo()	03/09/25 Kitagawa
* Add
*	getLCDCOLtype() getHWver()	04/10/21 Ishihara
**************************************************************************/

/*********************************************************************
* This Header files includes
*	Contrast API
*		コントラストドライバ制御用API
*	LCD type API
*	Resolution info API
*		ハードウェア情報取得API
*	Touch Panel info API
*	Language info API
*	NS Type Prefix API
*		versionテキストファイル情報取得API
*	Data Area info API
**********************************************************************/
//#include"os9000_dummy.h"
/* return value */
#define ERROR_CANNOT_GET_INFO       10002	/* 値は仮決め */

#if !defined(_APT2API_H)
#define _APT2API_H

/*
**	getNStypeID()の戻り値
*/
enum e_NStype {
		eNStype_NS12			=	0	/* F-ROM:富士通		*/
	,	eNStype_NS10			=	1	/* F-ROM:富士通		*/
	,	eNStype_NS7				=	2	/* F-ROM:富士通		*/
	,	eNStype_NS8				=	3	/* F-ROM:富士通		*/
	,	eNStype_NS5				=	4	/* F-ROM:富士通		*/
	,	eNStype_NS5_Spansion_64	=	5	/* F-ROM:Spansion && SDRAM32MiB→64MiB	*/
	,	eNStype_NS12_Spansion	=	6	/* F-ROM:Spansion	*/
	,	eNStype_NS10_Spansion	=	7	/* F-ROM:Spansion	*/
	,	eNStype_NS8_Spansion	=	8	/* F-ROM:Spansion	*/
	,	eNStype_NS5_Spansion	=	9	/* F-ROM:Spansion	*/
};
//====================================================
// [NSV3 Porting] <enum for different screen sizes>
//====================================================
#ifdef _LINUX
typedef enum {
	LCD_SIZE_15_INCH,
	LCD_SIZE_12_INCH,
	LCD_SIZE_10_INCH,
	LCD_SIZE_8_INCH,
	LCD_SIZE_7_INCH,
	LCD_SIZE_5_INCH
} LcdSize;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* Date Info API */
char * getDate(char * DateInfo);
	/* 日付文字列を引数で渡されたポインタに入れて返す
	   引数は、呼び出し側で９バイト以上確保して、
	   そのポインタを渡すこと。
		・戻り値
			NULL以外:正常に獲得できた "031111_2"など
			NULL:正常に獲得できなかった
	*/


/* Data Area Info API */
char getDataAreaInfo(u_int16 type);
	/* 画面データエリア情報の取得
		引数	NS12:0 NS10:1 NS7:2 NS8:3 NS5:4
				Ver.5では３固定とする。
		戻り値 	'0': ノーマルモデル
				'1': 大容量モデル
				NULL: 引数異常など、 取得できなかったとき
					Ver.5では「引数が３以外のとき」となる
	*/

/* Contrast API */
error_code setContrast(u_int16 step, u_int16 direction);
	/* コントラストの調整 
		引数
			step: 		増減値 0-100
		   	direction:	増減方向 0: 増やす, 1: 減らす
		   		stepが0の時には何もしない
	   			stepが上限、下限を超えた場合は、上限、下限で止まる
	   			100段階で調整可能
	   			LCD種別がTFTの場合は、何もしない
	   	戻り値
	   		SUCCESS		正常終了
	   		EOS_PARAMS	パラメータ異常
	   						引数が範囲外の時にこのエラーを返す。
	   						ユーザは引数を指定できるようには
	   						なってないので、このときにはエラーダイアログは
	   						出さない。これが帰ってきたら、呼び出し元の
	   						不具合。
	   		EOS_HARDWARE ハードウェア異常
	   						下記の時に起こる。
	   						1)コントラストドライバをSTNデバイス以外に
	   						  組み込んだ場合、
	   						2)STNデバイスとして検出できなかった場合
	   						このときにはエラーダイアログを出す。
	   						（ハードウェアが壊れていることが想定される）
	   						
		この関数は、getLCDtype()を使用して、STNであることを確認してから
		使用すること。STN以外で使用した場合には、違うエラーを返す可能性があり、
		これは、ユーザに伝えるべきものではなく、アプリの不具合。
		
		STN以外の場合は、ドライバが組み込まれていないので、
		_os_open()でパスがオープンできないエラーを返す。
	*/

void centerContrast(void);
	/* 	コントラストを50段階目にする
		LCD種別がTFTの場合は何もしない
	 */

char getLCDtype(void);
	/* LCD種別の取得
		戻り値 	'T': TFT
				'S': STN
				'M': MONO
				NULL: (異常) 取得できなかったとき
	*/

char getResolution(void);
	/* 解像度の取得
		戻り値	'S': SVGA	 800x 600
				'V': VGA	 640x 480
				'Q': QVGA	 320x 240
				'X': XGA	1024x 768
				NULL: (異常) 取得できなかったとき
	*/
char getLCDCOLtype(void);
	/* LCDモノクロ/カラータイプの取得
		戻り値	'C': カラー
				'M': モノクロ
				NULL: (異常) 取得できなかったとき
	*/

char getHWver(void);
	/* ハードウエアバージョンの取得
		戻り値	'1': -V1ハード
				'2': -V2ハード
				NULL: (異常) 取得できなかったとき
	*/

u_int32 getTouchPanelSizeX(void);
	/* タッチパネルの１つのメッシュの横サイズ(dot) を取得 */
u_int32 getTouchPanelSizeY(void);
	/* タッチパネルの１つのメッシュの縦サイズ(dot) を取得 */
u_int32 getTouchPanelOfsX(void);
	/* タッチパネルの左端からのずれ(dot)を取得 */
u_int32 getTouchPanelOfsY(void);
	/* タッチパネルの右端からのずれ(dot)を取得 */
		/* 戻り値
		   	ERROR_CANNOT_GET_INFO以外      ドットサイズ 
			ERROR_CANNOT_GET_INFO			(異常)取得できない場合
		*/

char * getLanguageType(char * LangType);
	/* 言語名へのポインタを引数で渡されたポインタに入れる。
	   正常時は、ポインタを返す。異常時はNULLを返す。
	   引数のエリアは、呼び出し側で１６バイト確保して、
	   そのポインタを渡すこと。
		"Japanese"
		"English"
		"Korean"
		"Chinese"
		"Taiwanise"
		NULL: (異常) 取得できなかったとき
					ファイルなし、ファイル操作異常
	*/

int16 getLanguageNumber(int32 *nLang);
	/* 言語番号を引数で渡されるint32のポインタに入れて返す
		引数nLangの取りうる値
			0:日本語
			1:英語
			2:韓国語
			3:中国語
			4:台湾語
		戻り値の取りうる値
		    SUCCESS: 正常に獲得
		    ERROR_CANNOT_GET_INFO	: 取得できないとき
		    							（ファイルなし、ファイル操作異常、
		    							  言語がＡＰＩのサポート外）
	*/

char * getVersion(char * VerInfo);
	/* バージョン文字列を引数で渡されたポインタに入れて返す
	   引数は、呼び出し側で１６バイト確保して、
	   そのポインタを渡すこと。
		・戻り値
			NULL以外:正常に獲得できた "1.00", "1.01", "1.02", "1.10", "2.0"
			NULL:正常に獲得できなかった
	*/

char * getNSType(char * NSTypeInfo);
	/* 形式のベースとなる文字列を引数で渡されたポインタに入れて返す
		引数は呼び出し側で３２バイト確保して、そのポインタを渡すこと
		"NS12-**0*"
		"NS10-**0*"
		"NS7 -**0*"	  <- 7の後ろにスペースを入れて、文字数を合わせるようにする
		アプリケーションでは、
		getLCDType(),getResolution()と組み合わせて、
		形式を生成する。
		将来的には、
		"NS12-**0*-EV1" (この例は、NS12のバージョン２の英語版）
		のような形で返すようにするので、長さは、16文字程度必要となる。
		NULL：（異常）取得できなかったとき
	*/
			

char getHandy(void);
	/* ハンディPT識別読出し
		戻り値	0: ハンディPT以外
				1: ハンディPT
				-1: (異常) 取得できなかったとき
	*/

char getNSHtype(char *);
	/* 形式の文字列を引数で渡し、ハンディの形式に変換して返す
		3文字目を4文字目にずらせて3文字目に'H'を入れる処理となる。
		従って4文字目が空欄の"NS5 -"のような場合にだけ有効である。
		ハンディでなかった場合には文字列は保存される。
	*/

char getNSJ(void);
	/* NSJ識別読出し
		戻り値	0: NSJ以外
				1: NSJ
				-1: (異常) 取得できなかったとき
	*/

char getRamAreaInfo(void);
	/* NS5用メモリ容量読み出し
		戻り値	"1": 64MBメモリタイプ
				"0": 32MBメモリタイプ
				NULL: 取得出来なかったとき
	*/

u_int16 getNStypeID(void);
	/* NS機種コード読み出し
		戻り値	0～: FROMの機種ID領域からの読み出し値
			期待している値か否かは上位アプリで判定する必要あり
	*/

#ifdef __cplusplus
};
#endif

#endif

