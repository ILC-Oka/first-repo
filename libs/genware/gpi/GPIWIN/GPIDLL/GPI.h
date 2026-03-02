// GPI.h : GPI アプリケーションのメイン ヘッダー ファイルです。
//

#if !defined(AFX_GPI_H__C7A3CE84_CA0E_4A04_ADB1_05FCB13D3A93__INCLUDED_)
#define AFX_GPI_H__C7A3CE84_CA0E_4A04_ADB1_05FCB13D3A93__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// メイン シンボル

/////////////////////////////////////////////////////////////////////////////
// CGPIApp
// このクラスの動作の定義に関しては GPI.cpp ファイルを参照してください。
//

class CGPIApp : public CWinApp
{
public:
	CGPIApp();

// オーバーライド
	// ClassWizard は仮想関数のオーバーライドを生成します。
	//{{AFX_VIRTUAL(CGPIApp)
	//}}AFX_VIRTUAL

	//{{AFX_MSG(CGPIApp)
		// メモ -  ClassWizard はこの位置にメンバ関数を追加または削除します。
		//         この位置に生成されるコードを編集しないでください。
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ は前行の直前に追加の宣言を挿入します。

#endif // !defined(AFX_GPI_H__C7A3CE84_CA0E_4A04_ADB1_05FCB13D3A93__INCLUDED_)
