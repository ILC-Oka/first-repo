///////////////////////////////////////////////////////////////////////////////
/// ラン外部変数構造体(Window毎) \n
/// メッセージボックスとポップアップメニュー以外の全てのウィンドウはこの構造体で \n
/// ウィンドウの状態を保持する
#include <string.h>

#ifdef _OS9000
typedef class _PANEL_RUN_WINDOW{
#else
typedef struct _PANEL_RUN_WINDOW{	
#endif
public:
	PPANEL_RUN_GLOBAL pprgGlobal;			///<	全体外部構造体へのポインタ
/* XXX */ /* no use */
#ifdef _UNICODE
	_TCHAR szWindowTitle[WINDOW_TITLE_LEN+1];///<	Windowタイトル
#else
	_TCHAR szWindowTitle[(WINDOW_TITLE_LEN+1)*2];///<	Windowタイトル
#endif
/* XXX */ /* no use */
	int iClientWidth;						///<	Windowクライアント幅
/* XXX */ /* no use */
	int iClientHeight;						///<	Windowクライアント高さ
	int iChildClientWidth;					///<	子Windowクライアント幅
	int iChildClientHeight;					///<	子Windowクライアント高さ
	unsigned short nOnErrorMes :1;			///<	通信エラーダイアログ表示中
	unsigned short nPageLoad :1;			///<	画面ロード済みフラグ
	unsigned short nCommMode :2;			///<	0:送信 1:受信 2: 3:
/* XXX */ /* no use */
	unsigned short nOnCursor :1;			///<	カーソル表示中
	unsigned short nOnInput :1;				///<	入力中
/* XXX */ /* set but not get */
	unsigned short nNoInput :1;				///<	入力モードにはいっても未入力
	unsigned short nStringInput :1;			///<	0:数値      1:文字列
	unsigned short nNum16 :4;				///<	0:10進数    1:16進数  2:8進数 3:2進数
	unsigned short nSigned :1;				///<	1:符号あり  0:符号なし
	unsigned short nFloat :1;				///<	0:整数      1:浮動小数
	unsigned short nOnCommOK :1;			///<	メッセージ通信OK中
	unsigned short nOnTimer :1;				///<	タイマ処理中
	unsigned short nOnDispOK :1;			///<	描画OK中
	unsigned short nOnDisp :1;				///<	描画処理中
	unsigned short nOnEvent :1;				///<	イベント処理中
	unsigned short nDecSize:4;				///<	小数点以下桁数
	unsigned short nInpUnicodeType:1;
/* XXX */ /* no use */
	unsigned short nDummyDisp:1;			///<	0:UTF16 1:UTF8(nInpUnicodeが1の場合のみ有効)
	unsigned short nMouseEvent:4;			///<	ループ処理途中のマウスイベント受け取り確認用
	unsigned short nStopPeekMessage:1;		///<	1:ループ処理途中にマウスイベントを受けない
	unsigned short nInActive:1;				///<	(_INACTIVE_を定義した場合のみ有効)	
	unsigned short nInpUnicode:1;			///<	0:Multibyte 1:Unicode  2000.2.15
	unsigned short nCommWaitFlag:1;			///<	1:受信終了まで待ち
	WORD wLocalDevNum[MAX_CMID];			///<	ローカルデバイス数
	HWND hWnd;								///<	Windowメッセージハンドル
	PPANEL_PASGESEL_DATA pppageselData;		///<	画面選択ダイアログ用
	WORD wCrntPage;							///<	現在のページ
	PPANEL_VLK_MSG ppvmMsg;					///<	メッセージ通信用(nWindowID=0の時のみalloc)
#ifdef _UNICODE
	_TCHAR szInput[STRING_MAX_CHAR+2];		///<	入力文字列
#else
	_TCHAR szInput[(STRING_MAX_CHAR+2)*2];	///<	入力文字列
#endif
											///<	現在カーソル移動は不可
	WORD	wCursorPos;						///<	文字入力位置
	WORD wMaxInput;							///<	入力文字列最大長
	WORD wInputLen;							///<	現在の文字列入力長
	PAGE_FILE_HEAD *ppfhPage;				///<	画面ファイルヘッダ
	PPANEL_DATA *pppdPage;					///<	画面データ
	PPANEL_DATA ppdCursor;					///<	カーソルフォーカス動画
	rect *prectFrame;						///<	カーソルフォーカスオフセット
	rect rectFrame;							///<	カーソルフォーカスオフセット
	PPANEL_DATA ppdTable;					///<	カーソルフォーカス親表
	WORD wCellX;							///<	カーソルフォーカス表位置
	WORD wCellY;							///<	カーソルフォーカス表位置
	rect *prectCursorSearch;				///<	カーソル移動検索時使用
	rect rectCursorSearch;					///<	カーソル移動検索時使用
	int nCursorDistance;					///<	カーソル移動検索時使用
	PPANEL_DATA ppdCursorSearch;			///<	カーソル移動検索時使用
	PPANEL_DATA ppdCursorSearchTable;		///<	カーソル移動検索時使用
	WORD wCursorSearchCellX;				///<	カーソル移動検索時使用
	WORD wCursorSearchCellY;				///<	カーソル移動検索時使用
	WORD wPageHist[MAX_PAGE_HIST];			///<	ページヒストリ
/* XXX */ /* no use */
	WORD wPageHistPos;						///<	ページヒストリ現在値
	WORD wPageHistMaxPos;					///<	ページヒストリ設定済最大値
	NUM_NUM_RUN nnrBlink[BLINK_NUM+3];		///<	ブリンク情報	(+3 = 図形ﾌﾘｯｶ用)
	TIMESTAMP tsBlink[BLINK_NUM+3];			///<	前回のフリッカ時間
	short nBlinkState[BLINK_NUM+3];			///<	フリッカ実行フラグ
	int nWaitPage;							///<	画面切替待ち
	//	表示画面スクロール用
	int iViewHscrollMax;					
	int iViewVscrollMax;					
	int iViewHscrollPos;					
	int iViewVscrollPos;					
	int cxViewClient;						
	int cyViewClient;						
	//	オルタネートボタン状態設定用
	PPANEL_DATA ppdRadioOrg;				///<	ラジオクリックされた部品
	PPANEL_DATA ppdFrameOrg;				///<	ページ替待ちフレーム処理部品
	unsigned short nOnWaitFrame :1;			///<	ページ替待ちフレーム処理実行
/* XXX *//* set only */
	unsigned short nOnFrame :1;				///<	フレームページ替フレーム内部品
	unsigned short nNewMsgComm :1;			///<	新しいメッセージ通信方式
	unsigned short nLocalFrame :1;			///<	フレームチェンジ
/* XXX */ /* no use */
	unsigned short nFlickerCount :8;		///<  フリッカカウンタ
	unsigned short nFrameChange:1;
/* XXX */ /* no use */
	unsigned short nDispBack:1;
	unsigned short nLoadDwg :1;				///<	通信エラーダイアログ表示中
/* XXX */ /* no use */
	unsigned short yyy :1;					///<	通信エラーダイアログ表示中
//	Ver.1.00B	[256色モード高速化]	--->
	AGSWINDOW_SYS *agsGSGlobal;				///<	描画ハンドル
	int nInitEdit;							///<	GENEDIT初期化フラグ
/* XXX */ /* set only */
	RECT *prectClip;						///<	描画領域
//	Ver.1.00B	[256色モード高速化]	<---
/* XXX */ /* no use */
	PPANEL_PARTS_INFO *pppiData;			///<	部品情報

//	描画高速化
	short nFontNum;							///<	総フォント数
	HFONT *hFont;							///<	フォントハンドル
	PPANEL_FONT pFont;						///<	フォント情報
	rect *clipFrame;						///<	フレームクリップ
	rect *cursorFrame;						///<	フレームクリップ
/* XXX */ /* no use */
	RECT rInside;							///<	内部矩形
	TCHAR szBackFile[13];					///<	背景画
	short nSize;							///<	引数数
	ULONG *lData;							///<	引数ﾃﾞｰﾀ
	DWORD dwUserDataSize;					///<	ﾊﾞｯﾌｧｻｲｽﾞ
	VOID *pvUserData;						///<	ﾊﾞｯﾌｧﾃﾞｰﾀ
	short nEventParts;						///<	フレーム内のイベント受け取り部品(配列番号)

	//	CMｴﾗｰ用
	unsigned short nCmStatus:1;				///< CMエラー状態
/* XXX *//* no use */
	unsigned short nSpare1:15;				///< 未使用
	HWND hErrorWnd;							///< エラーダイアログハンドル

	short nWindowID;						///< Window ID
	short bCyclicThreadQuit;				///< Cyclic thread 終了フラグ
	unsigned short nSendMacro:1;			///< SEND** 命令にて文字が送信された
	unsigned short nPageChangeMacro:1;		///< ShowPage命令にて画面切換が発行された
/* XXX *//* set only */
	unsigned short nDuringPageMacro:1;		///< Pageマクロ実行中
	unsigned short nDuringPageInit:1;		///< Page初期化処理実行中
/* XXX *//* no use */
	rect rectFram;
	unsigned short nSpare:12;
	int			nDrawStatus;
	PPANEL_DATA ppdOnData;
	short		nLimitOtherInput;
	PPANEL_DATA ppdOnFrameData;

public:
	
	_PANEL_RUN_WINDOW() {}

	_PANEL_RUN_WINDOW(int parm) {
		memset(this, parm, sizeof(*this));
	}

	PPANEL_RUN_GLOBAL getrunglobal() {
		return pprgGlobal;
	}
	
	void setrunglobal(PPANEL_RUN_GLOBAL runglobal) {
		pprgGlobal = runglobal;
	}
	
	int getchildclientwidth() const {
		return iChildClientWidth;
	}

	void setchildclientwidth(int width) {
		iChildClientWidth = width;
	}
	
	int getchildclientheight() const {
		return iChildClientHeight;
	}
	
	void setchildclientheight(int height) {
		iChildClientHeight = height;
	}
	
	unsigned short getonerrormes() const {
		return nOnErrorMes;
	}

	void setonerrormes(unsigned short flag) {
		nOnErrorMes = flag;
	}
	void getrectFram( rect* prectFram ) {
			memcpy( prectFram, &rectFram, sizeof( rect ) );
		}

	void setrectFram( rect* prectFram ) {
		if ( NULL == prectFram ) {
			memset( &rectFram, 0, sizeof( rect ) );
		}
		else {
			memcpy( &rectFram, prectFram, sizeof( rect ) );
		}
	}

	unsigned short getpageload() const {
		return nPageLoad;
	}

	void setpageload(unsigned short flag) {
		nPageLoad = flag;
	}

	unsigned short getcommmode() const {
		return nCommMode;
	}

	void setcommmode(unsigned short mode) {
		nCommMode = mode;
	}

	unsigned short getoninput() const {
		return nOnInput;
	}
	
	void setoninput(unsigned short parm) {
		nOnInput = parm;
	}

	void setnoinput(unsigned short parm) {
		nNoInput = parm;
	}
	unsigned short get_nNoInput() const{
		return nNoInput;
	}

	unsigned short getstringinput() const {
		return nStringInput;
	}

	void setstringinput(unsigned short mode) {
		nStringInput = mode;
	}

	unsigned short getnum16() const {
		return nNum16;
	}

	void setnum16(unsigned short num) {
		nNum16 = num;
	}

	unsigned short getsigned() const {
		return nSigned;
	}

	void setsigned(unsigned short flag) {
		nSigned = flag;
	}

	unsigned short getfloat() const {
		return nFloat;
	}

	void setfloat(unsigned short flag) {
		nFloat = flag;
	}

	unsigned short getoncommok() const {
		return nOnCommOK;
	}

	void setoncommok(unsigned short flag) {
		nOnCommOK = flag;
	}

	unsigned short getontimer() const {
		return nOnTimer;
	}
	
	void setontimer(unsigned short flag) {
		nOnTimer = flag;
	}

	unsigned short getondispok() const {
		return nOnDispOK;
	}

	void setondispok(unsigned short flag) 
	{
		nOnDispOK = flag;
	}
	
	unsigned short getondisp() const {
		return nOnDisp;
	}
	
	void setondisp(unsigned short flag) {
		nOnDisp = flag;
	}

	unsigned short getonevent() const {
		return nOnEvent;
	}

	void setonevent(unsigned short flag) {
		nOnEvent = flag;
	}

	unsigned short getdecsize() const {
		return nDecSize;
	}

	void setdecsize(unsigned short size) {
		nDecSize = size;
	}

	unsigned short getmouseevent() const {
		return nMouseEvent;
	}

	void setmouseevent(unsigned short status) {
		nMouseEvent = status;
	}

	void incrementmouseevent() {
		nMouseEvent++;
	}

	unsigned short getstoppeekmessage() const {
		return nStopPeekMessage;
	}

	void setstoppeekmessage(unsigned short flag) {
		nStopPeekMessage = flag;
	}

	unsigned short getinactive() const {
		return nInActive;
	}

	void setinactive(unsigned short flag) {
		nInActive = flag;
	}

	unsigned short getinpunicode() const {
		return nInpUnicode;
	}

	void setinpunicode(unsigned short flag) {
		nInpUnicode = flag;
	}

	unsigned short getcommwaitflag() const {
		return nCommWaitFlag;
	}

	void setcommwaitflag(unsigned short flag) {
		nCommWaitFlag = flag;
	}

	WORD *getlocaldevnum() {
		return wLocalDevNum;
	}
	
	WORD getlocaldevnum(int index) const {
		return wLocalDevNum[index];
	}

	void addlocaldevnum(int index, WORD num) {
		wLocalDevNum[index] += num;
	}

	void *setlocaldevnumall(WORD num) {
		return memset(wLocalDevNum, num, sizeof(wLocalDevNum));
	}

	void setlocaldevnum(int index, WORD num) {
		wLocalDevNum[index] = num;
	}

	HWND getwnd() {
		return hWnd;
	}

	void setwnd(HWND parm) {
		hWnd = parm;
	}

	PPANEL_PASGESEL_DATA getpageseldata() {
		return pppageselData;
	}

	void setpageseldata(PPANEL_PASGESEL_DATA data) {
		pppageselData = data;
	}
	
	WORD getcrntpage() const {
		return wCrntPage;
	}

	void setcrntpage(WORD page) {
		wCrntPage = page;
	}

	PPANEL_VLK_MSG getpvmmsg() {
		return ppvmMsg;
	}

	void setpvmmsg(PPANEL_VLK_MSG msg) {
		ppvmMsg = msg;
	}

	void *setpvmmsgdata(char data) {
		return memset(ppvmMsg, data, sizeof(PANEL_VLK_MSG));
	}

	/* ===== 入力中文字列 ===== */
	_TCHAR *getinput() {
		return szInput;
	}
	
	_TCHAR getinput(int index) const {
		return szInput[index];
	}

	void getinput(_TCHAR str[]){
		_tcscpy(str, szInput);
	}
	
	void setinput(int index, _TCHAR parm) {
		szInput[index] = parm;
	}

	void setinput(_TCHAR *str) {
		_tcscpy(szInput, str);
	}

	void setszInput(int index, _TCHAR *str ) {	/* 位置を指定してｺﾋﾟｰ */
		_tcscpy(&szInput[index], str);
	}

	void *setinputall(_TCHAR parm) {
		return memset(szInput, parm, sizeof(szInput));
	}

	void *moveinput(int dstindex, int srcindex, size_t size) {
		return memmove(&szInput[dstindex], &szInput[srcindex], size);
	}

	/* ===== 入力中カーソル位置 ===== */
	WORD getcursorpos() const {
		return wCursorPos;
	}

	void setcursorpos(WORD pos) {
		wCursorPos = pos;
	}

	void incrementcursorpos() {
		wCursorPos++;
	}
	
	void decrementcursorpos() {
		wCursorPos--;
	}
	
	void addcursorpos(int parm) {
		wCursorPos += parm;
	}

	/* ===== 入力可能最大文字数 ===== */
	WORD getmaxinput() const {
		return wMaxInput;
	}

	void setmaxinput(WORD parm) {
		wMaxInput = parm;
	}

	/* ===== 現在入力済みの大文字数 ===== */
	WORD getinputlen() const {
		return wInputLen;
	}

	void setinputlen(WORD len) {
		wInputLen = len;
	}

	void incrementinputlen() {
		wInputLen++;
	}
	
	void addinputlen(WORD parm) {
		wInputLen += parm;
	}

	/* ===== ページヘッダ ===== */
	PAGE_FILE_HEAD *getpfgpage() {
		return ppfhPage;
	}

	PAGE_FILE_HEAD **getpfgpagepointer() {
		return &ppfhPage;
	}

	void setpfgpage(PAGE_FILE_HEAD *page) {
		ppfhPage = page;
	}

	PPANEL_DATA *getpdpage() {
		return pppdPage;
	}

	PPANEL_DATA **getpdpagepointer() {
		return &pppdPage;
	}

	void setpdpage(PPANEL_DATA *page) {
		pppdPage = page;
	}

	PPANEL_DATA getcursor() {
		return ppdCursor;
	}

	void setcursor(PPANEL_DATA parm) {
		ppdCursor = parm;
	}

	rect *getframepointer() {
		return prectFrame;
	}

	void setframepointer(rect *frame) {
		prectFrame = frame;
	}

	void *copyframepointer(rect *src) {
		return memcpy(prectFrame, src, sizeof(rect));
	}

	void setframe(rect *frame) {
		rectFrame = *frame;
		prectFrame = &rectFrame;
	}

	PPANEL_DATA gettable() {
		return ppdTable;
	}
	
	void settable(PPANEL_DATA table) {
		ppdTable = table;
	}
	
	WORD getcellx() const {
		return wCellX;
	}
	
	WORD getcelly() const {
		return wCellY;
	}

	void setcell(WORD x, WORD y){
		wCellX = x;
		wCellY = y;
	}

	rect *getrectcursorsearchpointer() {
		return prectCursorSearch;
	}

	void setrectcursorsearchpointer(rect *ptr) {
		prectCursorSearch = ptr;
	}

	void setrectcursorsearch(rect *ptr) {
		rectCursorSearch = *ptr;
		prectCursorSearch = &rectCursorSearch;
	}

	int getcursordistance() const {
		return nCursorDistance;
	}
	
	void setcursordistance(int distance) {
		nCursorDistance = distance;
	}
	
	PPANEL_DATA getcursorsearch() {
		return ppdCursorSearch;
	}

	void setcursorsearch(PPANEL_DATA parm) {
		ppdCursorSearch = parm;
	}

	PPANEL_DATA getcursorsearchtable() {
		return ppdCursorSearchTable;
	}

	void setcursorsearchtable(PPANEL_DATA table) {
		ppdCursorSearchTable = table;
	}

	WORD getcursorsearchcellx() const {
		return wCursorSearchCellX;
	}

	WORD getcursorsearchcelly() const {
		return wCursorSearchCellY;
	}
	
	void setcursorsearchcell(WORD x, WORD y) {
		wCursorSearchCellX = x;
		wCursorSearchCellY = y;
	}

	WORD getpagehistmaxpos() const {
		return wPageHistMaxPos;
	}
	
	void setpagehistmaxpos( WORD pos ) {
		wPageHistMaxPos = pos;
	}
	
	WORD getpagehistpos() const {
		return wPageHistPos;
	}

	void setpagehistpos(WORD pos) {
		wPageHistPos = pos;
	}

	void incrementpagehistpos() {
		wPageHistPos++;
	}
	
	void decrementpagehistpos() {
		wPageHistPos--;
	}
	
	WORD getpagehist(int index) const {
		return wPageHist[index];
	}
	
	void setpagehist(int index, WORD page) {
		wPageHist[index] = page;
	}

	void pushpagehist(WORD newpage) {
		memmove(&wPageHist[0], &wPageHist[1], sizeof(WORD)*(MAX_PAGE_HIST-1));
		wPageHist[MAX_PAGE_HIST-1] = newpage;
	}

	NUM_NUM_RUN *getblink() {
		return nnrBlink;
	}
	
	void *clearblink(char parm) {
		return memset(nnrBlink, parm, sizeof(NUM_NUM_RUN)*(BLINK_NUM+3));
	}

	TIMESTAMP *getblinktime() {
		return tsBlink;
	}

	void *clearblinktime() {
		return memset(tsBlink, 0, sizeof(TIMESTAMP)*(BLINK_NUM+3));
	}

	short *getblinkstate() {
		return nBlinkState;
	}

	int getwaitpage() const {
		return nWaitPage;
	}

	void setwaitpage(int page) {
		nWaitPage = page;
	}

	int getviewHscrollmax() const {
		return iViewHscrollMax;
	}

	void setviewHscrollmax(int max) {
		iViewHscrollMax = max;
	}

	int getviewVscrollmax() const {
		return iViewVscrollMax;
	}
	
	void setviewVscrollmax(int max) {
		iViewVscrollMax = max;
	}

	int getviewHscrollpos() const {
		return iViewHscrollPos;
	}

	void setviewHscrollpos(int pos) {
		iViewHscrollPos = pos;
	}

	void addviewHscrollpos(int pos) {
		iViewHscrollPos += pos;
	}

	int getviewVscrollpos() const {
		return iViewVscrollPos;
	}

	void setviewVscrollpos(int pos) {
		iViewVscrollPos = pos;
	}

	void addviewVscrollpos(int pos) {
		iViewVscrollPos += pos;
	}

	void setviewscrollpos(int x, int y) {
		iViewHscrollPos = x;
		iViewVscrollPos = y;
	}

	int getXviewclient() const {
		return cxViewClient;
	}

	int getYviewclient() const {
		return cyViewClient;
	}

	void setviewclient(int x, int y) {
		cxViewClient = x;
		cyViewClient = y;
	}

	PPANEL_DATA getradioorg() {
		return ppdRadioOrg;
	}

	void setradioorg(PPANEL_DATA radio) {
		ppdRadioOrg = radio;
	}

	PPANEL_DATA getframeorg() {
		return ppdFrameOrg;
	}

	void setframeorg(PPANEL_DATA frame) {
		ppdFrameOrg = frame;
	}

	unsigned short getonwaitframe() const {
		return nOnWaitFrame;
	}

	void setonwaitframe(unsigned short flag) {
		nOnWaitFrame = flag;
	}

	void setonframe(unsigned short flag) {
		nOnFrame = flag;
	}

	unsigned short getnewmsgcomm() const {
		return nNewMsgComm;
	}

	void setnewmsgcomm(unsigned short method) {
		nNewMsgComm = method;
	}

	unsigned short getlocalframe() const {
		return nLocalFrame;
	}

	void setlocalframe(unsigned short flag) {
		nLocalFrame = flag;
	}

	unsigned short getframechange() const {
		return nFrameChange;
	}

	void setframechange(unsigned short flag) {
		nFrameChange = flag;
	}

	unsigned short getloaddwg() const {
		return nLoadDwg;
	}

	void setloaddwg(unsigned short flag) {
		 nLoadDwg = flag;
	}

	AGSWINDOW_SYS *getgsGlobal() {
		return agsGSGlobal;
	}

	void setgsGlobal(AGSWINDOW_SYS *parm) {
		agsGSGlobal = parm;
	}
	
	int getinitedit() const {
		return nInitEdit;
	}

	void setinitedit(int flag) {
		nInitEdit = flag;
	}

	void setclip(RECT *area) {
		prectClip = area;
	}

	short getfontnum() const {
		return nFontNum;
	}

	void incrementfontnum() {
		nFontNum++;
	}

	HFONT getfonthandle(int index) const {
		return hFont[index];
	}

	HFONT *getfonthandlebuffer() {
		return hFont;
	}
	
	void setfonthandle(int index, HFONT font) {
		hFont[index] = font;
	}

	void setfonthandlebuffer(HFONT *buffer) {
		hFont = buffer;
	}

	PANEL_FONT getfontinfo(int index) const {
		return pFont[index];
	}

	PPANEL_FONT getfontinfobuffer() {
		return pFont;
	}

	void setfontinfobuffer(PPANEL_FONT buffer) {
		pFont = buffer;
	}
	
	void *copyfontinfo(int index, void *buf) {
		return memcpy(&pFont[index], buf, sizeof(PANEL_FONT));
	}
	
	rect *getclipframe() {
		return clipFrame;
	}

	void setclipframe(rect *clip) {
		clipFrame = clip;
	}

	rect *getcursorframe() {
		return cursorFrame;
	}

	void setcursorframe(rect * frame) {
		cursorFrame = frame;
	}
	
	TCHAR *getbackfile() {
		return szBackFile;
	}

	void copybackfile(TCHAR *file){
		_tcscpy(szBackFile, (WCHAR *)file);
	}

	short getsize() const {
		return nSize;
	}

	void setsize(short size) {
		nSize = size;
	}
	
	ULONG *getdata() const {
		return lData;
	}

	void setdata(ULONG *data) {
		lData = data;
	}

	DWORD getuserdatasize() const {
		return dwUserDataSize;
	}

	VOID *getuserdata() {
		return pvUserData;
	}
	
	void setuserdata(void * data, DWORD size) {
		dwUserDataSize = size;
		pvUserData = data;
	}

	short geteventparts() const {
		return nEventParts;
	}

	void seteventparts(short num) {
		nEventParts = num;
	}

	unsigned short getcmstatus() const {
		return nCmStatus;
	}

	void setcmstatus (unsigned short flag){
		nCmStatus = flag;
	}
	short getDrawStatus() {
			return nDrawStatus;
		}

	HWND geterrorwnd() {
		return hErrorWnd;
	}

	void seterrorwnd(HWND parm) {
		hErrorWnd = parm;
	}

	short getwindowid() const {
		return nWindowID;
	}

	void setwindeoid(short id) {
		nWindowID = id;
	}

	short getcyclicthreadquit() const {
		return bCyclicThreadQuit;
	}

	void setcyclicthreadquit(short flag) {
		bCyclicThreadQuit = flag;
	}
	
	unsigned short getsendmacro() const {
		return nSendMacro;
	}
	
	void setsendmacro(unsigned short flag) {
		nSendMacro = flag;
	}

	unsigned short getpagechangemacro() const {
		return nPageChangeMacro;
	}
	
	void setpagechangemacro(unsigned short flag) {
		nPageChangeMacro = flag;
	}

	void setduringpagemacro(unsigned short flag) {
		nDuringPageMacro = flag;
	}
	
	unsigned short getduringpageinit() const {
		return nDuringPageInit;
	}
	
	void setduringpageinit(unsigned short flag) {
		nDuringPageInit = flag;
	}

	// 2007.01.08 [NSV700] 画面ヘッダ拡張情報 Added by zzl 
	PAGE_FILE_HEAD_OPTION* getpfhOptpage() {
		if( ppfhPage ) {
			return ppfhPage->pOption;
		} else {
			return NULL;
		}
	}
	void setpfhOptpage(PAGE_FILE_HEAD_OPTION* pOptpage){
		if( ppfhPage && ppfhPage->pOption != NULL ) {
			ppfhPage->pOption = pOptpage;
		}
	}
	PPANEL_DATA getppdOnData() {
			return ppdOnData;
		}

		void setppdOnData( PPANEL_DATA ppdOrg ) {
			ppdOnData = ppdOrg;
		}
	PPANEL_DATA getppdOnFrameData() {
			return ppdOnFrameData;
		}

		void setppdOnFrameData( PPANEL_DATA ppdOrg ) {
			ppdOnFrameData = ppdOrg;
		}
		void setnLimitOtherInput(short val){
				nLimitOtherInput = val;
			}
		short getnLimitOtherInput(){
			return nLimitOtherInput;
		}
		void setinpunicodetype(unsigned short status) {
				nInpUnicodeType = status;
			}
		unsigned short getinpunicodetype() {
			return nInpUnicodeType;
		}
		unsigned short getinpunicodeid() const{
		// ここで返すIDはPnlComm.h/PartsComm.hで定義されているものと同じ値にすること。
		//#define	PARTS_CHARCODE_MULTIBYTE		(0)		// 文字コードマルチバイト
		//#define	PARTS_CHARCODE_UTF16			(1)		// 文字コードUTF16(UCS2)
		//#define	PARTS_CHARCODE_UTF8				(2)		// 文字コードUTF8
			return (0 != nInpUnicode)?((0!=nInpUnicodeType)?(2):(1)):(0);
		}
		void setDrawStatus(short val) {
				nDrawStatus = val;
			}
}PANEL_RUN_WINDOW, *PPANEL_RUN_WINDOW;


