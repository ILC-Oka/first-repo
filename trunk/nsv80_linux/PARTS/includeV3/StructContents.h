#define _TCHAR TCHAR

/*** define ***/

#ifdef _UNICODE
#define CHAR_SIZE	1
#else /* _UNICODE */
#define CHAR_SIZE	2
#endif /*  */

#define MAX_COMMENT 32								//  コメント文字数
#define SC_VLINEUP			1						//  縦方向上１単位スクロール
#define SC_VLINEMULTIUP		2						//  縦方向上複数単位スクロール
#define SC_VLINEDOWN		3						//  縦方向下１単位スクロール
#define SC_VLINEMULTIDOWN	4						//  縦方向下複数単位スクロール
#define SC_HLINEUP			5						//  横方向上１単位スクロール
#define SC_HLINEMULTIUP		6						//  横方向上複数単位スクロール
#define SC_HLINEDOWN		7						//  横方向下１単位スクロール
#define SC_HLINEMULTIDOWN	8						//  横方向下複数単位スクロール
#define	UPARROW				0
#define	DOWNARROW			1
#define	DOUBLEUPARROW		2
#define	DOUBLEDOWNARROW		3

#pragma pack(2)

/*** 文字列コンテンツ１行情報構造体 ***/
typedef struct _PANEL_CONTENTS_SPLIT{	
	_PANEL_CONTENTS_SPLIT*		pPrev;				//  前の情報のポインタ
	TCHAR*						pPos;				//  文字位置
	_PANEL_CONTENTS_SPLIT*		pNext;				//  次の情報のポインタ
	TCHAR*	                    	pStart;
	TCHAR*						pEnd;
}PANEL_CONTENTS_SPLIT, *PPANEL_CONTENTS_SPLIT;

/*** コンテンツ関連付け情報構造体 ***/
typedef struct _PANEL_CONTETNS_RELATION{
	WORD						wContents;			//  コンテンツ番号
	WORD						wIndex;				//  文字列／画像テーブルのインデックス
} PANEL_CONTENTS_RELATION, *PPANEL_CONTENTS_RELATION;

/*** コンテンツ関連付け情報エンディアン変換用構造体 ***/
typedef struct _PANEL_CONTETNS_RELATION_END{
	WORD						wContents;			//  コンテンツ番号
	WORD						wIndex;				//  文字列／画像テーブルのインデックス
} PANEL_CONTENTS_RELATION_END, *PPANEL_CONTENTS_RELATION_END;


/*** 背景色情報構造体 ***/
typedef struct _PANEL_CONTETNS_COLOR{
	WORD						wContents;			//  コンテンツ番号
	WORD						wBackColor;			//  背景色
#ifndef CPU_BIGEND
	unsigned short				nFill:1;			//  背景色有無0:無し1:有り
	unsigned short				xxx:15;				//	予約
#else
	unsigned short				xxx:15;				//	予約
	unsigned short				nFill:1;			//  背景色有無0:無し1:有り
#endif
} PANEL_CONTENTS_COLOR, *PPANEL_CONTENTS_COLOR;

/*** 背景色情報エンディアン変換用構造体 ***/
typedef struct _PANEL_CONTETNS_COLOR_END{
	WORD						wContents;			//  コンテンツ番号
	WORD						wBackColor;			//  背景色
	WORD						nFld1;
} PANEL_CONTENTS_COLOR_END, *PPANEL_CONTENTS_COLOR_END;


/*** インデックス指定型文字属性情報構造体 ***/
typedef struct _PANEL_FONT_INDEX{
	WORD						wIndex;				//  フォントインデックス
													//   0:Rough
													//   1:Standard
													//   2:Fine
													//   3:スケーラブルフォント
													//   4:7セグフォント
	short						nFontPoint;			//  フォントサイズ
	WORD						wFontStyle;			//  フォントスタイル
	BYTE						bFontColor;			//  フォント色
	BYTE						xxx;				//  予約
}PANEL_FONT_INDEX, *PPANEL_FONT_INDEX;

/*** インデックス指定型文字属性情報エンディアン変換用構造体 ***/
typedef struct _PANEL_FONT_INDEX_END{
	WORD						wIndex;				//  フォントインデックス
													//   0:Rough
													//   1:Standard
													//   2:Fine
													//   3:スケーラブルフォント
	short						nFontPoint;			//  フォントサイズ
	WORD						wFontStyle;			//  フォントスタイル
	BYTE						bFontColor;			//  フォント色
	BYTE						xxx;				//  予約
}PANEL_FONT_INDEX_END, *PPANEL_FONT_INDEX_END;


/*** インデックス指定型文字列情報構造体 ***/
typedef struct _PANEL_CONTENTS_CAPTION{
	WORD						wContents;			//  コンテンツ番号
	WORD						wLang;				//  銘板番号

#ifndef CPU_BIGEND
	unsigned short				nCaptionAttrH:4;	//  横位置
	unsigned short				nCaptionOfstH:8;	//  横オフセット
	unsigned short				xxx:4;				//  予約
#else /* CPU_BIGEND */
	unsigned short				xxx:4;				//  予約
	unsigned short				nCaptionOfstH:8;	//  横オフセット
	unsigned short				nCaptionAttrH:4;	//  横位置
#endif /* CPU_BIGEND */

#ifndef CPU_BIGEND
	unsigned short				nCaptionAttrV:4;	//  縦位置
	unsigned short				nCaptionOfstV:8;	//  縦オフセット
	unsigned short				yyy:4;				//  予約
#else /* CPU_BIGEND */
	unsigned short				yyy:4;				//  予約
	unsigned short				nCaptionOfstV:8;	//  縦オフセット
	unsigned short				nCaptionAttrV:4;	//  縦位置
#endif /* CPU_BIGEND */

	PANEL_FONT_INDEX			font;				//  フォント情報
} PANEL_CONTENTS_CAPTION, *PPANEL_CONTENTS_CAPTION;

typedef struct _PANEL_CONTETNS_CAPTION_END{
	WORD						wContents;			//  コンテンツ番号
	WORD						wLang;				//  銘板番号
	short						nBitFld1;
	short						nBitFld2;	
	PANEL_FONT_INDEX			font;				//  フォント情報
} PANEL_CONTENTS_CAPTION_END, *PPANEL_CONTENTS_CAPTION_END;


/*** マルチコンテンツ部品情報構造体 ***/
typedef struct _PANEL_MULTICONTENTS_PARTS{
	WORD						wStructSize;		//  PANEL_MULTICONTENTS_PARTSの構造体のサイズ
	TCHAR						szComment[(MAX_COMMENT + 1) * CHAR_SIZE];
													//  コメント
	TCHAR						szLibName[(BUTTON_LIBNAME_LENGTH + 1) * CHAR_SIZE];
													//  ライブラリ名
	DWORD						dwUserDataSize;		//  ユーザデータサイズ
	void*						pvUserData;			//  ユーザデータポインタ
	WORD						wRelationNum;		//  関連情報数
	WORD						wBackColorNum;		//  背景色情報数
	WORD						wFontNum;			//  フォント情報数
	WORD						wContentsNum;		//  コンテンツ数
	WORD						wDispType;			//  表示タイプ
													//   0:文字列
													//   1:画像
	WORD						wPage;				//  画面番号
													//	本部品が配置されている画面の番号
	WORD						wVScrollValue;		//  縦スクロール量
	WORD						wHScrollValue;		//  横スクロール量
	WORD						wVScrollHeight;		//  縦スクロールボタンの高さ
	WORD						wVScrollWidth;		//  縦スクロールボタンの幅
	WORD						wHScrollHeight;		//  横スクロールボタンの高さ
	WORD						wHScrollWidth;		//  横スクロールボタンの幅
	WORD						wOutlineCol[3];		//  周辺枠の色設定
													//   [0]:左上
													//   [1]:右下
													//   [2]:縁取り色
	WORD						wFlickerIndex;		//  フリッカ番号
	ADDRESS_NUM					addrFrame;			//  周辺枠連動アドレス
	ADDRESS_NUM					addrFlicker;		//  フリッカ開始タイミング
	ADDRESS_NUM					addrCtrlDisp;		//  表示／非表示

#ifndef CPU_BIGEND
	unsigned short				nLang:8;			//  言語数
	unsigned short				nFitImg:1;			//  部品サイズに合わせて表示有無
	unsigned short				nFrameOnOff:1;		//  枠凹凸切り換え間接指定有無
	unsigned short				nTurn:1;			//  折り返し表示有無
	unsigned short				xxx:5;				//  予約
#else /* CPU_BIGEND */
	unsigned short				xxx:5;				//  予約
	unsigned short				nTurn:1;			//  折り返し表示有無
	unsigned short				nFrameOnOff:1;		//  枠凹凸切り換え間接指定有無
	unsigned short				nFitImg:1;			//  部品サイズに合わせて表示有無
	unsigned short				nLang:8;			//  言語数
#endif /* CPU_BIGEND */

#ifndef CPU_BIGEND
	unsigned short				nOutlineSize:6;		//  枠の太さ
	unsigned short				nOutline:1;			//  枠の縁取り有無
	unsigned short				nIndirectDisp:1;	//  表示／非表示の間接指定時のモード
													//   0:ON時に表示
													//   1:OFF時に表示
	unsigned short				nVScroll:1;			//  縦スクロール有無
	unsigned short				nVScrollSingle:1;	//  縦1行／ドットスクロール有無
	unsigned short				nVScrollMulti:2;	//  縦複数行／ドットスクロール有無
	unsigned short				nHScroll:1;			//  横スクロール有無
	unsigned short				nHScrollSingle:1;	//  横1行／ドットスクロール有無
	unsigned short				nHScrollMulti:2;	//  横複数行／ドットスクロール有無
#else /* CPU_BIGEND */
	unsigned short				nHScrollMulti:2;	//  横複数行／ドットスクロール有無
	unsigned short				nHScrollSingle:1;	//  横1行／ドットスクロール有無
	unsigned short				nHScroll:1;			//  横スクロール有無
	unsigned short				nVScrollMulti:2;	//  縦複数行／ドットスクロール有無
	unsigned short				nVScrollSingle:1;	//  縦1行／ドットスクロール有無
	unsigned short				nVScroll:1;			//  縦スクロール有無
	unsigned short				nIndirectDisp:1;	//  表示／非表示の間接指定時のモード
													//   0:ON時に表示
													//   1:OFF時に表示
	unsigned short				nOutline:1;			//  枠の縁取り有無
	unsigned short				nOutlineSize:6;		//  枠の太さ
#endif /* CPU_BIGEND */

	PPANEL_CONTENTS_RELATION	ppnlRelation;		//  関連情報のポインタ
	PPANEL_CONTENTS_COLOR		ppnlBackColor;		//  背景色情報のポインタ
	PPANEL_CONTENTS_CAPTION		ppnlCaption;		//  フォント情報のポインタ

} PANEL_MULTICONTENTS_PARTS, *PPANEL_MULTICONTENTS_PARTS;


/*** マルチコンテンツ部品情報エンディアン変換用構造体 [NSV700] ***/
typedef struct _PANEL_MULTICONTENTS_PARTS_END{
	WORD						wStructSize;		//  PANEL_MULTICONTENTS_PARTSの構造体のサイズ
	TCHAR						szComment[(MAX_COMMENT + 1) * CHAR_SIZE];
													//  コメント
	TCHAR						szLibName[(BUTTON_LIBNAME_LENGTH + 1) * CHAR_SIZE];
													//  ライブラリ名
	DWORD						dwUserDataSize;		//  ユーザデータサイズ
	void*						pvUserData;			//  ユーザデータポインタ
	WORD						wRelationNum;		//  関連情報数
	WORD						wBackColorNum;		//  背景色情報数
	WORD						wFontNum;			//  フォント情報数
	WORD						wContentsNum;		//  コンテンツ数
	WORD						wDispType;			//  表示タイプ
													//   0:文字列
													//   1:画像
	WORD						wPage;				//  画面番号
													//	本部品が配置されている画面の番号
	WORD						wVScrollValue;		//  縦スクロール量
	WORD						wHScrollValue;		//  横スクロール量
	WORD						wVScrollHeight;		//  縦スクロールボタンの高さ
	WORD						wVScrollWidth;		//  縦スクロールボタンの幅
	WORD						wHScrollHeight;		//  横スクロールボタンの高さ
	WORD						wHScrollWidth;		//  横スクロールボタンの幅
	WORD						wOutlineCol[3];		//  周辺枠の色設定
													//   [0]:左上
													//   [1]:右下
													//   [2]:縁取り色
	WORD						wFlickerIndex;		//  フリッカ番号
	ADDRESS_NUM					addrFrame;			//  周辺枠連動アドレス
	ADDRESS_NUM					addrFlicker;		//  フリッカ開始タイミング
	ADDRESS_NUM					addrCtrlDisp;		//  表示／非表示
	short						nBitFld1;
	short						nBitFld2;
	PPANEL_CONTENTS_RELATION	ppnlRelation;		//  関連情報のポインタ
	PPANEL_CONTENTS_COLOR		ppnlBackColor;		//  背景色情報のポインタ
	PPANEL_CONTENTS_CAPTION		ppnlCaption;		//  フォント情報のポインタ
	
} PANEL_MULTICONTENTS_PARTS_END, *PPANEL_MULTICONTENTS_PARTS_END;

/*** マルチコンテンツ部品情報構造体 ***/
typedef struct _PANEL_MULTICONTENTS_PARTS_RUN{
	WORD						wStructSize;		//  PANEL_MULTICONTENTS_PARTSの構造体のサイズ
	TCHAR						szComment[(MAX_COMMENT + 1) * CHAR_SIZE];
													//  コメント
	TCHAR						szLibName[(BUTTON_LIBNAME_LENGTH + 1) * CHAR_SIZE];
													//  ライブラリ名
	DWORD						dwUserDataSize;		//  ユーザデータサイズ
	void*						pvUserData;			//  ユーザデータポインタ
	WORD						wRelationNum;		//  関連情報数
	WORD						wBackColorNum;		//  背景色情報数
	WORD						wFontNum;			//  フォント情報数
	WORD						wContentsNum;		//  コンテンツ数
	WORD						wDispType;			//  表示タイプ
													//   0:文字列
													//   1:画像
	WORD						wPage;				//  画面番号
													//	本部品が配置されている画面の番号
	WORD						wVScrollValue;		//  縦スクロール量
	WORD						wHScrollValue;		//  横スクロール量
	WORD						wVScrollHeight;		//  縦スクロールボタンの高さ
	WORD						wVScrollWidth;		//  縦スクロールボタンの幅
	WORD						wHScrollHeight;		//  横スクロールボタンの高さ
	WORD						wHScrollWidth;		//  横スクロールボタンの幅
	WORD						wOutlineCol[3];		//  周辺枠の色設定
													//   [0]:左上
													//   [1]:右下
													//   [2]:縁取り色
	WORD						wFlickerIndex;		//  フリッカ番号
	ADDRESS_NUM					addrFrame;			//  周辺枠連動アドレス
	ADDRESS_NUM					addrFlicker;		//  フリッカ開始タイミング
	ADDRESS_NUM					addrCtrlDisp;		//  表示／非表示

#ifndef CPU_BIGEND
	unsigned short				nLang:8;			//  言語数
	unsigned short				nFitImg:1;			//  部品サイズに合わせて表示有無
	unsigned short				nFrameOnOff:1;		//  枠凹凸切り換え間接指定有無
	unsigned short				nTurn:1;			//  折り返し表示有無
	unsigned short              bFlickerIn:3;		//  フリッカタイプ
	unsigned short				xxx:2;				//  予約
#else /* CPU_BIGEND */
	unsigned short				xxx:2;				//  予約
	unsigned short              bFlickerIn:3;		//  フリッカタイプ
	unsigned short				nTurn:1;			//  折り返し表示有無
	unsigned short				nFrameOnOff:1;		//  枠凹凸切り換え間接指定有無
	unsigned short				nFitImg:1;			//  部品サイズに合わせて表示有無
	unsigned short				nLang:8;			//  言語数
#endif /* CPU_BIGEND */

#ifndef CPU_BIGEND
	unsigned short				nOutlineSize:6;		//  枠の太さ
	unsigned short				nOutline:1;			//  枠の縁取り有無
	unsigned short				nIndirectDisp:1;	//  表示／非表示の間接指定時のモード
													//   0:ON時に表示
													//   1:OFF時に表示
	unsigned short				nVScroll:1;			//  縦スクロール有無
	unsigned short				nVScrollSingle:1;	//  縦1行／ドットスクロール有無
	unsigned short				nVScrollMulti:2;	//  縦複数行／ドットスクロール有無
	unsigned short				nHScroll:1;			//  横スクロール有無
	unsigned short				nHScrollSingle:1;	//  横1行／ドットスクロール有無
	unsigned short				nHScrollMulti:2;	//  横複数行／ドットスクロール有無
#else /* CPU_BIGEND */
	unsigned short				nHScrollMulti:2;	//  横複数行／ドットスクロール有無
	unsigned short				nHScrollSingle:1;	//  横1行／ドットスクロール有無
	unsigned short				nHScroll:1;			//  横スクロール有無
	unsigned short				nVScrollMulti:2;	//  縦複数行／ドットスクロール有無
	unsigned short				nVScrollSingle:1;	//  縦1行／ドットスクロール有無
	unsigned short				nVScroll:1;			//  縦スクロール有無
	unsigned short				nIndirectDisp:1;	//  表示／非表示の間接指定時のモード
													//   0:ON時に表示
													//   1:OFF時に表示
	unsigned short				nOutline:1;			//  枠の縁取り有無
	unsigned short				nOutlineSize:6;		//  枠の太さ
#endif /* CPU_BIGEND */

	PPANEL_CONTENTS_RELATION	ppnlRelation;		//  関連情報のポインタ
	PPANEL_CONTENTS_COLOR		ppnlBackColor;		//  背景色情報のポインタ
	PPANEL_CONTENTS_CAPTION		ppnlCaption;		//  フォント情報のポインタ

	TCHAR*						pContents;			//  コンテンツ
	PPANEL_CONTENTS_SPLIT		pStrSplitHead;		//  文字列コンテンツの分解リスト先頭
	PPANEL_CONTENTS_SPLIT		pStrSplitTail;		//  文字列コンテンツの分解リスト末尾
	PPANEL_CONTENTS_SPLIT		pStrPos;			//  文字列コンテンツの表示位置
	short						nFontIndex;			//  フォントインデックス
	short						nInit;				//  初期フラグ
	short						nChanged;			//  更新フラグ
	short						nOverlap;			//  重なり描画状態
	short						nBlink;				//  フリッカ中フラグ		
	WORD						wContents;			//  表示中のコンテンツ番号
	WORD						wContentsType;		//  表示中のコンテンツ種別(NS固定)
	WORD						wContentsLang;		//  表示中の銘板番号
	WORD						wVPos;				//  縦方向表示開始位置
	WORD						wHPos;				//  横方向表示開始位置
	WORD						wStrLine;			//  文字列コンテンツの表示可能行数
	WORD						wStrLineMax;		//  文字列コンテンツの総行数
	RECT						rContentsArea;		//  コンテンツ表示領域のサイズ
	RECT						rContentsSize;		//  コンテンツのサイズ
	short						nInitCap;
	NUM_NUM_RUN					numrContents;		//  コンテンツ切換アドレス
	NUM_NUM_RUN					numrControl;		//  外部制御アドレス
	NUM_NUM_RUN					numrFrame;			//  周辺枠連動アドレス
	NUM_NUM_RUN					numrFlicker;		//  フリッカ開始アドレス
	NUM_NUM_RUN					numrCtrlDisp;		//  表示／非表示間接指定アドレス


} PANEL_MULTICONTENTS_PARTS_RUN, *PPANEL_MULTICONTENTS_PARTS_RUN;


#pragma pack()

/*** CNTbase.cpp ***/
long CNTPartsInit( void* pHandle );
long CNTPartsQuit( void* pHandle );
long CNTLoad( void* pHandle, FILE* fp );

/*** CNTcmd.cpp ***/
BOOL CNTDeviceInit( void* pHandle );
BOOL CNTLocalInit( void* pHandle );
BOOL CNTDataGet( void* pHandle );

/*** CNTdraw.cpp ***/
BOOL CNTDrawNormal( void* pHandle, int wParam, void* lParam, void* pResult );
BOOL CNTDrawChange( void* pHandle, int wParam, void* lParam, void* pResult );
BOOL CNTDrawOverlap( void* pHandle, int wParam, void* lParam, void* pResult );
BOOL CNTDrawParts( void* pHandle, int wParam, void* lParam, void* pResult );
BOOL CNTDrawFlicker( void* pHandle, int wParam, void* lParam, void* pResult );

/*** CNTevent.cpp ***/
BOOL CNTEventOn( void* pHandle, int wParam, void* lParam, void* pResult );
BOOL CNTEventPrecheck( void* pHandle, int wParam, void* lParam, void* pResult );
//short CNTCheckTouchPos( void* pHandle, int x, int y );
void GetButtonRect(void *pHandle, rect& r, rect& rBar, int nKind, int nBar );

/*** CNTlist.cpp ***/
BOOL CNTAddListData( PPANEL_CONTENTS_SPLIT* ppHead, PPANEL_CONTENTS_SPLIT* ppTail, PPANEL_CONTENTS_SPLIT pData );
BOOL CNTDeleteListData( PPANEL_CONTENTS_SPLIT* ppHead, PPANEL_CONTENTS_SPLIT* ppTail, PPANEL_CONTENTS_SPLIT pData );
BOOL CNTDeleteAllListData( PPANEL_CONTENTS_SPLIT** pHead, PPANEL_CONTENTS_SPLIT** pTail );
