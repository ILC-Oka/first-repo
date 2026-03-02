// ColorDlg256.h : ヘッダー ファイル
//

// クラスエクスポートに必要な設定 ( MFC Sample ･･･ "DLLHUSK" )
//#undef AFX_DATA
//#define AFX_DATA AFX_EXT_DATA
#ifdef _MAC
#undef AFX_EXT_API
#undef AFX_EXT_CLASS
#define AFX_EXT_API
#define AFX_EXT_CLASS
#endif

// Initialize the DLL, register the classes etc
//extern "C" AFX_EXT_API void WINAPI InitColor256();

#define IDD_COLOR 129
/////////////////////////////////////////////////////////////////////////////
// CColorDlg256 ダイアログ

class AFX_EXT_CLASS CColorDlg256 : public CDialog
{
// オリジナルデータ
public:
    // メンバ関数
    BOOL SetColor( short color );
    void GetColor( short *pcolor );
    COLORREF GetRGBColor( short color );
    void SetSampleType( short type );
    void GetSampleType( short *ptype );
    
private:
    short   m_color;        // 選択色
    short   m_cororg;       // 選択前の色（キャンセル用）
    CPalette CPal;          // カラーパレット
    short   m_type;         // サンプルパレットタイプ

// コンストラクション
public:
	CColorDlg256(CWnd* pParent = NULL);   // 標準のコンストラクタ

// ダイアログ データ
	//{{AFX_DATA(CColorDlg256)
	enum { IDD = IDD_COLOR };
		// メモ: ClassWizard はこの位置にデータ メンバを追加します。
	//}}AFX_DATA


// オーバーライド
	// ClassWizard は仮想関数を生成しオーバーライドします。
	//{{AFX_VIRTUAL(CColorDlg256)
	public:
	virtual int DoModal();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV サポート
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// インプリメンテーション
protected:

	// 生成されたメッセージ マップ関数
	//{{AFX_MSG(CColorDlg256)
	virtual void OnCancel();
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
//KIMURA 98/11/19 B261 パレット start
	afx_msg void OnPaletteChanged(CWnd* pFocusWnd);
//KIMURA 98/11/19 B261 パレット end
	DECLARE_MESSAGE_MAP()
};

#undef AFX_DATA
#define AFX_DATA
