/// 	Include file for INTAPANEL Rc data functions
/**
 * @file PnlRcData.h
 *	リソース設定関数用INCLUDEファイル
*/

#ifdef _UNICODE
#define CHAR_SIZE 1	//UNICODE
#else
#define CHAR_SIZE 2	//MBCS
#endif

//////////////////////////////////////////////////////////////////////////////////////////////
/// 定数定義
#define RC_FNAME     TEXT("Rc.cfg")					//	リソース管理ファイル名
#ifdef _OS9000
#define MAKE_RC_PATH_FNAME TEXT("Rc%03d.cfg")		// リソース設定ファイルフルパス生成用 
#else
#define MAKE_RC_PATH_FNAME TEXT("%s\\Rc%03d.cfg")	// リソース設定ファイルフルパス生成用  
#endif


//////////////////////////////////////////////////////////////////////////////////////////////
///< データログアドレス設定用構造体定義
///< NS-Dのデータログ設定で保存されるデータ構造
#pragma pack(2)
// リソース設定ファイルヘッダ情報構造体定義
typedef struct _PANEL_RC_HEAD {
	WORD	wStructSize ;		// _PANELRC_HEAD構造体のサイズ
	WORD	wVersion	;		// ファイルバージョン=0x0000
	WORD	wlangNum	;		// 銘板数(0-15)
	WORD	wNum		;		// 登録数(0-5000)
	WORD	wTypeNum	;		// 種別数(0-7)
	PANEL_CAPTION	pnlCaption;	// デフォルトの文字属性
}PANEL_RC_HEAD,*PPANEL_RC_HEAD;

// リソース情報オフセット構造体定義
typedef struct _PANEL_RC_OFFSET {
	WORD	wID		;			// リソースID(0-65535)
	WORD	wType	;			// 種別(0-7)
	WORD	wLang	;			// 銘板(0-15)
	WORD	wOffset	;			// リソース情報のオフセット
}PANEL_RC_OFFSET,*PPANEL_RC_OFFSET;

// リソース情報構造体定義
typedef struct _PANEL_RC_DATA {
	WORD	wStructSize	;		// _PARTS_RC_DATA構造体のサイズ
	WORD	wType		;		// リソース種別（0:文字列、1:ファイル名、2:間接指定ファイル名）
	WORD	wLength		;		// リソースの文字数(1～1024)
	WORD	wBackClor	;		// 背景色(0-255)
	unsigned short	nAttribute;	// デフォルトの文字属性と異なる属性
}PANEL_RC_DATA,*PPANEL_RC_DATA;

#pragma pack()

