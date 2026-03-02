#include <string.h>
///	ユーザDLLインタフェースclass
typedef class _PANEL_USER_DLL{
#ifdef _LINUX
public:
#else //_LINUX
private:
#endif //_LINUX
	HWND hWnd;						///<	ウィンドウハンドル
	HINSTANCE hInst;				///<	DLLのインスタンスハンドル
	PPANEL_DATA ppdData;			///<	部品データ
	rect *pFrame;					///<	部品の原点オフセット
	PPANEL_DATA ppdTable;			///<	親テーブルデータ
	WORD wCellX;					///<	表内X
	WORD wCellY;					///<	表内Y
	short nType;					///<	イベント種類
	WORD x;							///<	マウスX
	WORD y;							///<	マウスY
	short nRow;						///<	リストの選択番号
	TCHAR *pszBitMap;				///<	ビットマップ名
	HANDLE *phVlinks;				///<	VLINKSアクセスハンドル
	PPANEL_DATA *pppdPage;			///<	画面データ
	short nOldRow;					///<	リストの元の選択表示位置
	WORD wBackCol;					///<	背景色
	TCHAR *pszPrjPath;				///<	プロジェクトパス名
	TCHAR *pszBackBitMap;			///<	背景ビットマップ名
	PPANEL_BLINK ppnlBlink;			///<	フリッカ設定データ
	PNUM_NUM_RUN pnnrBlink;			///<	フリッカ現在値データ
	PPANEL_UNIT punitData;			///<	単位 設定データ
	void *pvGenifa;					///<	GENIFA描画ハンドル
	WORD wDrawType;					///<	0:値変化 1:再描画
	RECT rectClip;					///<	描画クリップ矩形
	int nScrollOrgX;				///<	スクロール時のXオフセット
	int nScrollOrgY;				///<	スクロール時のYオフセット
	WORD wLang;						///<	現在の言語番号(Ver.1.00A)
	short nDataValid;				///<	読み出しデータの有功・無効フラグ
	PPANEL_RUN_GLOBAL pprgGlobal;
	PPANEL_RUN_WINDOW pprwGlobal;
	CM_LD_INFO cliInfo;
	int nMessageType;
	void *lParam;

public:
	_PANEL_USER_DLL() {
		//仮想関数がないからこれでOK
		memset(this, 0, sizeof(*this));
	}

	void setwnd(HWND _hWnd){
		hWnd = _hWnd;
	}
	HWND getwnd() const{
		return hWnd;
	}

	void setinst(HINSTANCE _hInst){
		hInst = _hInst;
	}
	HINSTANCE getinst() const{
		return hInst;
	}

	void setpdData(PPANEL_DATA _ppdData){
		ppdData = _ppdData;
	}
	PPANEL_DATA getpdData() const{
		return ppdData;
	}

	void setpFrame(rect * _pFrame){
		pFrame = _pFrame;
	}
	rect * getpFrame() const{
		return pFrame;
	}

	void setpdTable(PPANEL_DATA _ppdTable){
		ppdTable = _ppdTable;
	}
	PPANEL_DATA getpdTable() const{
		return ppdTable;
	}

	void setcellX(WORD _wCellX){
		wCellX = _wCellX;
	}
	WORD getcellX() const{
		return wCellX;
	}

	void setcellY(WORD _wCellY){
		wCellY = _wCellY;
	}
	WORD getcellY() const{
		return wCellY;
	}

	void settype(short _nType){
		nType = _nType;
	}
	short gettype() const{
		return nType;
	}

	void setx(WORD _x){
		x = _x;
	}
	WORD getx() const{
		return x;
	}

	void sety(WORD _y){
		y = _y;
	}
	WORD gety() const{
		return y;
	}

	void setrow(short _nRow){
		nRow = _nRow;
	}
	short getrow() const{
		return nRow;
	}

	void setpszBitMap(TCHAR * _pszBitMap){
		pszBitMap = _pszBitMap;
	}
	TCHAR * getpszBitMap() const{
		return pszBitMap;
	}

	void setphVlinks(HANDLE * _phVlinks){
		phVlinks = _phVlinks;
	}
	HANDLE * getphVlinks() const{
		return phVlinks;
	}

	void setpppdPage(PPANEL_DATA * _pppdPage){
		pppdPage = _pppdPage;
	}
	PPANEL_DATA * getpppdPage() const{
		return pppdPage;
	}

	void setoldrow(short _nOldRow){
		nOldRow = _nOldRow;
	}
	short getoldrow() const{
		return nOldRow;
	}

	void setbackcol(WORD _wBackCol){
		wBackCol = _wBackCol;
	}
	WORD getbackcol() const{
		return wBackCol;
	}

	void setpszPrjPath(TCHAR * _pszPrjPath){
		pszPrjPath = _pszPrjPath;
	}
	TCHAR * getpszPrjPath() const{
		return pszPrjPath;
	}

	void setpszBackBitMap(TCHAR * _pszBackBitMap){
		pszBackBitMap = _pszBackBitMap;
	}
	TCHAR * getpszBackBitMap() const{
		return pszBackBitMap;
	}

	void setpnlBlink(PPANEL_BLINK _ppnlBlink){
		ppnlBlink = _ppnlBlink;
	}
	PPANEL_BLINK getpnlBlink() const{
		return ppnlBlink;
	}

	void setpnnrBlink(PNUM_NUM_RUN _pnnrBlink){
		pnnrBlink = _pnnrBlink;
	}
	PNUM_NUM_RUN getpnnrBlink() const{
		return pnnrBlink;
	}

	void setpnlUnitData(PPANEL_UNIT _punitData){
		punitData = _punitData;
	}
	PPANEL_UNIT getpnlUnitData() const{
		return punitData;
	}

	void setpvGenifa(void * _pvGenifa){
		pvGenifa = _pvGenifa;
	}
	void * getpvGenifa() const{
		return pvGenifa;
	}

	void setdrawType(WORD _wDrawType){
		wDrawType = _wDrawType;
	}
	WORD getdrawType() const{
		return wDrawType;
	}

	void setrectClip(RECT _rectClip){
		rectClip = _rectClip;
	}
	RECT getrectClip() const{
		return rectClip;
	}

	void setscrollOrgX(int _nScrollOrgX){
		nScrollOrgX = _nScrollOrgX;
	}
	int getscrollOrgX() const{
		return nScrollOrgX;
	}

	void setscrollOrgY(int _nScrollOrgY){
		nScrollOrgY = _nScrollOrgY;
	}
	int getscrollOrgY() const{
		return nScrollOrgY;
	}

	void setlang(WORD _wLang){
		wLang = _wLang;
	}
	WORD getlang() const{
		return wLang;
	}

	void setdataValid(short _nDataValid){
		nDataValid = _nDataValid;
	}
	short getdataValid() const{
		return nDataValid;
	}

	void setprgGlobal(PPANEL_RUN_GLOBAL _pprgGlobal){
		pprgGlobal = _pprgGlobal;
	}
	PPANEL_RUN_GLOBAL getprgGlobal() const{
		return pprgGlobal;
	}

	void setprwGlobal(PPANEL_RUN_WINDOW _pprwGlobal){
		pprwGlobal = _pprwGlobal;
	}
	PPANEL_RUN_WINDOW getprwGlobal() const{
		return pprwGlobal;
	}

//------------------------------------------------------------------------------
	void setcliInfo(CM_LD_INFO _cliInfo){
		cliInfo = _cliInfo;
	}
	CM_LD_INFO getcliInfo() const{
		return cliInfo;
	}

	void setcliInfo(
		int _nPC,
		int _nCM,
		PRECV_MON _prmVal,
		ULONG *_pulCount,
		ULONG *_pulSize,
		PENT_MON_HOST _pemhLocal)
	{
		cliInfo.nCM = _nPC;
		cliInfo.nCM = _nCM;
		cliInfo.prmVal = _prmVal;
		cliInfo.pulCount = _pulCount;
		cliInfo.pulSize = _pulSize;
		cliInfo.pemhLocal = _pemhLocal;
	}
	void setcliInfo_nPC(int _nPC){
		cliInfo.nPC = _nPC;
	}
	void setcliInfo_nCM(int _nCM){
		cliInfo.nCM = _nCM;
	}
	void setcliInfo_prmVal(PRECV_MON _prmVal){
		cliInfo.prmVal = _prmVal;
	}
	void setcliInfo_pulCount(ULONG *_pulCount){
		cliInfo.pulCount = _pulCount;
	}
	void setcliInfo_pulSize(ULONG *_pulSize){
		cliInfo.pulSize = _pulSize;
	}
	void setcliInfo_pemhLocal(PENT_MON_HOST _pemhLocal){
		cliInfo.pemhLocal = _pemhLocal;
	}

	int getcliInfo_nPC() const {
		return cliInfo.nPC;
	}
	int getcliInfo_nCM() const {
		return cliInfo.nCM;
	}
	PRECV_MON getcliInfo_prmVal() const {
		return cliInfo.prmVal;
	}
	ULONG * getcliInfo_pulCount() const {
		return cliInfo.pulCount;
	}
	ULONG * getcliInfo_pulSize() const {
		return cliInfo.pulSize;
	}
	PENT_MON_HOST getcliInfo_pemhLocal() const {
		return cliInfo.pemhLocal;
	}
//------------------------------------------------------------------------------
	void setmessageType(int _nMessageType){
		nMessageType = _nMessageType;
	}
	int getmessageType() const{
		return nMessageType;
	}

	void setlParam(void * _lParam){
		lParam = _lParam;
	}
	void * getlParam() const{
		return lParam;
	}

}PANEL_USER_DLL, *PPANEL_USER_DLL;
