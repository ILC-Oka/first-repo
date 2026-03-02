#include "gcgrid.hpp"
#include "gcscreen.hpp"

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	コンストラクタ
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	コンストラクタ
 *						オブジェクトの種類の設定およびグリッドコントロールの
 *						各メンバ変数の初期化を行う。
 */
GCGrid::GCGrid()
{
	m_usType = GGRID;

	/* アクティブセル構造体を初期化 */
	m_gaciAvtiveCellInfo.nPrevRow    = -1;
	m_gaciAvtiveCellInfo.nPrevColumn = -1;
	m_gaciAvtiveCellInfo.nCurRow     = 0;
	m_gaciAvtiveCellInfo.nCurColumn  = 0;
	m_gaciAvtiveCellInfo.nNextRow    = -1;
	m_gaciAvtiveCellInfo.nNextColumn = -1;
	m_nViewX = 0;
	m_nViewY = 0;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	デストラクタ
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	デストラクタ
 */
GCGrid::~GCGrid()
{
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	イベントメッセージプロシージャ
 *
 *	<parameter>		:	(i)unsigned short usMessage;	イベントメッセージ
 *						(i)long lLParam;		付加情報下位
 *						(i)long lUParam;		付加情報上位
 *
 *	<return>		:	-1:		対応するイベントが存在しない。
 *						0以上:	イベントに依存
 *
 *	<description>	:	外部からのイベントメッセージの振り分けを行い、
 *						対応関数の呼び出しを行っている。
 *						GCGridでは、無処理となる。
 *						
 *						汎用イベントの振分処理は、
 *						GCDefMsg( message, method )
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassMP( GCGrid )
GCInheritMP( GCControl )

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	コールバックイベントメッセージプロシージャ
 *
 *	<parameter>		:	(i)unsigned short usMessage;	イベントメッセージ
 *						(i)unsigned short usID;	子オブジェクトのID
 *						(i)long lLParam;		付加情報下位
 *						(i)long lUParam;		付加情報上位
 *
 *	<return>		:	-1:		対応するイベントが存在しない。
 *						0以上:	イベントに依存
 *
 *	<description>	:	外部からのコールバックメッセージの振り分けを行
 *						い、対応関数の呼び出しを行っている。
 *						汎用コールバックイベントの振分処理は、
 *						GCDefCBMsg( message, id, method )
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassCBMP( GCGrid )
GCEndClassCBMP();

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	立体枠リソースID設定
 *
 *	<parameter>		:	(i)unsigned short usID;	:立体枠リソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	立体枠のリソースIDを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
#ifndef __GDELETE_PROP_BORDER__
void GCGrid::SetBorderID( unsigned short usID )
{

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if(m_usBorderID == usID)
	{
		return;
	}
#endif

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if(m_usBorderID == usID)
	{
		return;
	}
#endif

	m_usBorderID = usID;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect(NULL, TRUE);
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	立体枠リソースID取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	立体枠リソースID
 *
 *	<description>	:	立体枠のリソースID設定を取得する。
 */
unsigned short GCGrid::GetBorderID()
{
	return m_usBorderID;
}
#endif//__GDELETE_PROP_BORDER__

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォントリソースID設定
 *
 *	<parameter>		:	(i)unsigned short usID;	:フォントリソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	フォントのリソースIDを設定する
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCGrid::SetFontID( unsigned short usID )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if(m_usFontID == usID)
	{
		return;
	}
#endif

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if(m_usFontID == usID)
	{
		return;
	}
#endif

	m_usFontID = usID;
	
	/* 再描画領域登録 */
	AddRefreshRect(NULL, CheckBGEraseStatus());
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォントリソースID取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	フォントリソースID
 *
 *	<description>	:	フォントのリソースIDを取得する。
 */
unsigned short GCGrid::GetFontID()
{
	return m_usFontID;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプション情報設定
 *
 *	<parameter>		:	(i)GCaption *pCaption;	:キャプション情報へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	キャプション情報にpCaptionを設定する。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 *	<exception>		:	pCaptionがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCGrid::SetCaption( GCaption *gcCaption )
{
#ifdef CHECK_PARAMETER
	if(gcCaption == NULL)
	{
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
	m_gcCaption = *gcCaption;

	if(GetCaptionStatus() == TRUE) {
		/* 再描画領域登録 */
		AddRefreshRect(NULL, CheckBGEraseStatus());
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプション情報取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	キャプション情報へのポインタ
 *
 *	<description>	:	キャプション情報の設定を取得する。
 */
GCaption *GCGrid::GetCaption()
{
	return &m_gcCaption;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GridProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGCGridオブジェクトの設定とし
 *						て取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGGridProperty*にキャストしている。
 *						引数にはGGridProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCGrid::ImportProperty( const GBaseWindowProperty *pImport )
{
	GGridProperty *pProperty;
	int i,j;

#ifdef CHECK_PARAMETER
	if(pImport == NULL)
	{
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
	/* 親クラスのImportPropertyを呼び出し、親クラスのメンバを設定 */
	if(GCControl::ImportProperty(pImport) == FALSE)
	{
		return FALSE;
	}
	/* GGridPropertyにキャスト */
	pProperty = (GGridProperty*)pImport;

	m_usRow    = pProperty->nRow;
	m_usColumn = pProperty->nColumn;
		
	m_nRowHeight = (short*)GMMemoryAlloc(m_ucMemorySpaceType, m_ucMemorySpacePlane, (m_usRow * sizeof(short)));
#ifdef CHECK_MEM
	if(m_nRowHeight == NULL)
	{
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
		return FALSE;
	}
#endif

	m_nColumnWidth = (short*)GMMemoryAlloc(m_ucMemorySpaceType, m_ucMemorySpacePlane, (m_usColumn * sizeof(short)));
#ifdef CHECK_MEM
	if(m_nColumnWidth == NULL)
	{
		int nCondition = 1;
		GMMemoryFree(m_ucMemorySpaceType, m_ucMemorySpacePlane, m_nRowHeight);
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
		return FALSE;
	}
#endif

	for( i=0 ; i < m_usRow ; i++ )
	{
		m_nRowHeight[i] = pProperty->nRowHeight;
	}
	for( i=0 ; i < m_usColumn ; i++ )
	{
		m_nColumnWidth[i] = pProperty->nColumnWidth;
	}

	m_pszCellString = (GTCHAR***)GMMemoryAlloc(m_ucMemorySpaceType, m_ucMemorySpacePlane, (m_usColumn * sizeof(GTCHAR**)));
#ifdef CHECK_MEM
	if(m_pszCellString==NULL)
	{
		int nCondition = 1;
		GMMemoryFree(m_ucMemorySpaceType, m_ucMemorySpacePlane, m_nRowHeight);
		GMMemoryFree(m_ucMemorySpaceType, m_ucMemorySpacePlane, m_nColumnWidth);
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
		return FALSE;
	}
#endif
	for(i=0 ; i < m_usColumn ; i++)
	{
		m_pszCellString[i] = (GTCHAR**)GMMemoryAlloc(m_ucMemorySpaceType, m_ucMemorySpacePlane, (m_usRow * sizeof(GTCHAR*)));
#ifdef CHECK_MEM
		if(m_pszCellString[i]==NULL)
		{
			int nCondition = 1;
			int j;
			GMMemoryFree(m_ucMemorySpaceType, m_ucMemorySpacePlane, m_nRowHeight);
			GMMemoryFree(m_ucMemorySpaceType, m_ucMemorySpacePlane, m_nColumnWidth);
			for(j = 0 ; j < i ; j++)
			{
				GMMemoryFree(m_ucMemorySpaceType, m_ucMemorySpacePlane, m_pszCellString[i]);
			}
			GMMemoryFree(m_ucMemorySpaceType, m_ucMemorySpacePlane, m_pszCellString);
			GABORTERROR (nCondition, GERROR_NO_MEM);
			GDSetGlobalError (GERROR_NO_MEM);
			return FALSE;
		}
#endif
	}
	for( i=0 ; i < m_usColumn ; i++ )
	{
		for( j=0 ; j < m_usRow ; j++ )
		{
			m_pszCellString[i][j] = NULL;
		}
	}

	memcpy(&m_gbBrush, &pProperty->gbBrush, sizeof(GBrush));
	memcpy(&m_gcCaption, &pProperty->gcCaption, sizeof(GCaption));
	memcpy(&m_gbFocus, &pProperty->gbFocus, sizeof(GBrush));
	m_gcFocusTextColor = pProperty->gcFocusTextColor;
	m_ucFocusEffect = pProperty->ucFocusEffect;
	m_gcPenColor = pProperty->gcPenColor;
	m_usPenSize = pProperty->usPenSize;
	m_usPenDash = pProperty->usPenDash;
	m_usFontID = pProperty->usFontID;
	m_usBorderID = pProperty->usBorderID;

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス時効果設定
 *
 *	<parameter>		:	(i)unsigned char ucFocusEffect;	
 *													:フォーカス時効果
 *
 *	<return>		:	なし
 *
 *	<description>	:	フォーカス時効果を設定する。
 *						ucFocusEffectは以下の値のいずれかを設定する。
 *							GFOCUS_EFFECT_NON:			効果なし
 *							GFOCUS_EFFECT_CHG_COLOR:	デザイン変更
 *							GFOCUS_EFFECT_TEXT_COLOR:	文字色を変える
 *							GFOCUS_EFFECT_BOTH_CHG_COLOR:	文字色、背景の両方を変える
 *						設定後、コントロールの領域を再描画領域として登録する。
 */
void GCGrid::SetFocusEffect( unsigned char ucFocusEffect )
{

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if(m_ucFocusEffect == ucFocusEffect)
	{
		return;
	}
#endif

	switch(ucFocusEffect)
	{
	case GFOCUS_EFFECT_CHG_COLOR:
	case GFOCUS_EFFECT_NON:
	case GFOCUS_EFFECT_TEXT_COLOR:
	case GFOCUS_EFFECT_BOTH_CHG_COLOR:
		m_ucFocusEffect = ucFocusEffect;
		break;
	default:
		m_ucFocusEffect = GFOCUS_EFFECT_NON;

	}

	if(GetFocusStatus() == TRUE)
	{
		if(IsDrawCell(m_gaciAvtiveCellInfo.nCurRow, m_gaciAvtiveCellInfo.nCurColumn) == TRUE)
		{
			/* 再描画領域登録 */
			AddRefreshRectCell(m_gaciAvtiveCellInfo.nCurRow, m_gaciAvtiveCellInfo.nCurColumn);
		}
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス時効果取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	GFOCUS_EFFECT_NON:			効果なし
 *						GFOCUS_EFFECT_CHG_COLOR:	デザイン変更
 *						GFOCUS_EFFECT_TEXT_COLOR:	文字色を変える
 *						GFOCUS_EFFECT_BOTH_CHG_COLOR:	文字色、背景の両方を変える
 *						上記以外: 不正な表示設定
 *
 *	<description>	:	フォーカス時効果の設定を取得する
 */
unsigned char GCGrid::GetFocusEffect()
{
	return m_ucFocusEffect;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス時ブラシの設定
 *
 *	<parameter>		:	(i)GBrush* pFocusBrush;
 *										:フォーカス時ブラシ
 *
 *	<return>		:	なし
 *
 *	<description>	:	フォーカス時ブラシの設定を変更する
 */
void GCGrid::SetFocusBrush( GBrush* pFocusBrush )
{
#ifdef CHECK_PARAMETER
	if(pFocusBrush == NULL)
	{
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if(memcmp(&m_gbFocus, pFocusBrush, sizeof(GBrush)) == 0)
	{
		return;
	}
#endif

	memcpy(&m_gbFocus, pFocusBrush, sizeof(GBrush));

	if((m_ucFocusEffect == GFOCUS_EFFECT_CHG_COLOR     ) ||
	   (m_ucFocusEffect == GFOCUS_EFFECT_BOTH_CHG_COLOR))
	{
		if(GetFocusStatus() == TRUE)
		{
			if(IsDrawCell(m_gaciAvtiveCellInfo.nCurRow, m_gaciAvtiveCellInfo.nCurColumn) == TRUE)
			{
				/* 再描画領域登録 */
				AddRefreshRectCell(m_gaciAvtiveCellInfo.nCurRow, m_gaciAvtiveCellInfo.nCurColumn);
			}
		}
	}

	return;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス時ブラシの取得
 *
 *	<parameter>		:	(o)GBrush* pFocusBrush;
 *										:フォーカス時ブラシ
 *
 *	<return>		:	なし
 *
 *	<description>	:	フォーカス時ブラシの設定を取得する
 */
short GCGrid::GetFocusBrush( GBrush* pFocusBrush )
{
#ifdef CHECK_PARAMETER
	if(pFocusBrush == NULL)
	{
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
	memcpy(pFocusBrush, &m_gbFocus, sizeof(GBrush));
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス時文字色の設定
 *
 *	<parameter>		:	(i)GColor gcTextColor;
 *										:フォーカス時文字色
 *
 *	<return>		:	なし
 *
 *	<description>	:	フォーカス時文字色の設定を変更する
 */
void GCGrid::SetFocusTextColor( GColor gcTextColor )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if(m_gcFocusTextColor == gcTextColor)
	{
		return;
	}
#endif

	m_gcFocusTextColor = gcTextColor;

	if((m_ucFocusEffect == GFOCUS_EFFECT_TEXT_COLOR    ) ||
	   (m_ucFocusEffect == GFOCUS_EFFECT_BOTH_CHG_COLOR))
	{
		if((GetFocusStatus() == TRUE) && (GetCaptionStatus() == TRUE))
		{
			if(IsDrawCell(m_gaciAvtiveCellInfo.nCurRow, m_gaciAvtiveCellInfo.nCurColumn) == TRUE)
			{
				/* 再描画領域登録 */
				AddRefreshRectCell(m_gaciAvtiveCellInfo.nCurRow, m_gaciAvtiveCellInfo.nCurColumn);
			}
		}
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス時文字色の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	フォーカス時文字色(GColor)
 *
 *	<description>	:	フォーカス時文字色の設定を取得する
 */
GColor GCGrid::GetFocusTextColor()
{
	return m_gcFocusTextColor;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	非フォーカス時ブラシの設定
 *
 *	<parameter>		:	(i)GBrush* pBrush;
 *										:非フォーカス時ブラシ
 *
 *	<return>		:	TRUE	:	設定成功
 *						FALSE	:	設定失敗
 *
 *	<description>	:	非フォーカス時ブラシの設定を変更する
 */
void GCGrid::SetBrush( GBrush* pBrush )
{
#ifdef CHECK_PARAMETER
	if(pBrush == NULL)
	{
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if(memcmp(&m_gbBrush, pBrush, sizeof(GBrush)) == 0)
	{
		return;
	}
#endif

	memcpy(&m_gbBrush, pBrush, sizeof(GBrush));
	/* 再描画領域登録 */
	AddRefreshRect(NULL, CheckBGEraseStatus());

	return;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	非フォーカス時ブラシの取得
 *
 *	<parameter>		:	(o)GBrush* pBrush;
 *										:非フォーカス時ブラシ
 *
 *	<return>		:	TRUE	:	取得成功
 *						FALSE	:	取得失敗
 *
 *	<description>	:	非フォーカス時ブラシの設定を取得する
 */
short GCGrid::GetBrush( GBrush *pBrush )
{
#ifdef CHECK_PARAMETER
	if(pBrush == NULL)
	{
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
	memcpy(pBrush, &m_gbBrush, sizeof(GBrush));
	
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	非フォーカス時文字色の設定
 *
 *	<parameter>		:	(i)GColor gcTextColor;
 *										:非フォーカス時文字色
 *
 *	<return>		:	なし
 *
 *	<description>	:	非フォーカス時文字色の設定を変更する
 */
void GCGrid::SetTextColor( GColor gcTextColor )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if(m_gcCaption.gcColor == gcTextColor)
	{
		return;
	}
#endif

	m_gcCaption.gcColor = gcTextColor;

	if(GetCaptionStatus() == TRUE)
	{
		/* 再描画領域登録 */
		AddRefreshRect(NULL, CheckBGEraseStatus());
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	非フォーカス時文字色の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	非フォーカス時文字色(GColor)
 *
 *	<description>	:	非フォーカス時文字色の設定を取得する
 */
GColor GCGrid::GetTextColor()
{
	return m_gcCaption.gcColor;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッド枠線色の設定
 *
 *	<parameter>		:	(i)GColor gcPenColor;
 *										:グリッド枠線色
 *										 NO_DRAW_COLOR でグリッド枠線無し
 *
 *	<return>		:	なし
 *
 *	<description>	:	グリッド枠線色の設定を変更する
 */
void GCGrid::SetPenColor( GColor gcPenColor )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if(m_gcPenColor == gcPenColor)
	{
		return;
	}
#endif

	m_gcPenColor = gcPenColor;
	
	/* 再描画領域登録 */
	AddRefreshRect(NULL, CheckBGEraseStatus());
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッド枠線色の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	グリッド枠線色(GColor)
 *
 *	<description>	:	グリッド枠線色の設定を取得する
 */
GColor GCGrid::GetPenColor()
{
	return m_gcPenColor;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッド枠線幅の設定
 *
 *	<parameter>		:	(i)unsigned short usPenSize;
 *										:グリッド枠線幅
 *
 *	<return>		:	なし
 *
 *	<description>	:	グリッド枠線幅の設定を変更する
 */
void GCGrid::SetPenSize( unsigned short usPenSize )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if(m_usPenSize == usPenSize)
	{
		return;
	}
#endif

	m_usPenSize = usPenSize;

	/* 再描画領域登録 */
	AddRefreshRect(NULL, TRUE);
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッド枠線幅の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	グリッド枠線幅
 *
 *	<description>	:	グリッド枠線幅の設定を取得する
 */
unsigned short GCGrid::GetPenSize()
{
	return m_usPenSize;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッド枠線パターンの設定
 *
 *	<parameter>		:	(i)unsigned short usPenDash;
 *										:グリッド枠線パターン
 *
 *	<return>		:	TRUE	:	設定成功
 *						FALSE	:	設定失敗
 *
 *	<description>	:	グリッド枠線パターンの設定を変更する
 */
short GCGrid::SetPenDash( unsigned short usPenDash )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if(m_usPenDash == usPenDash)
	{
		return FALSE;
	}
#endif
#ifdef CHECK_PARAMETER
	if((usPenDash < 0) || (usPenDash > NUM_DASH_PATS))
	{
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if(m_usPenDash == usPenDash)
	{
		return FALSE;
	}
#endif

	m_usPenDash = usPenDash;
	
	/* 再描画領域登録 */
	AddRefreshRect(NULL, TRUE);

	return TRUE;
}
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッド枠線パターンの取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	グリッド枠線パターン
 *
 *	<description>	:	グリッド枠線パターンの設定を取得する
 */
unsigned short GCGrid::GetPenDash()
{
	return m_usPenDash;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッドの最終行に行を追加
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	TRUE	:	追加成功
 *						FALSE	:	追加失敗
 *
 *	<description>	:	グリッドの最終に行を追加する
 *
 */
short GCGrid::AddRow()
{
	int i;
	void* pWork;

	//最大行数を超えると追加できない
	if((m_usRow + 1) > GGRID_MAX_ROW_NUM) 
	{
		return FALSE;
	}

	//pszCellString拡張
	for(i = 0; i < m_usColumn ; i++)
	{
		pWork = GMMemoryAlloc(m_ucMemorySpaceType, m_ucMemorySpacePlane, ((m_usRow + 1) * sizeof(GTCHAR*)));
#ifdef CHECK_MEM
		if(pWork == NULL)
		{
			int nCondition = 1;
			GABORTERROR (nCondition, GERROR_NO_MEM);
			GDSetGlobalError (GERROR_NO_MEM);
			return FALSE;
		}
#endif
		memcpy(pWork, m_pszCellString[i], ((m_usRow + 1) * sizeof(GTCHAR*)));
		GMMemoryFree(m_ucMemorySpaceType, m_ucMemorySpacePlane, m_pszCellString[i]);
		m_pszCellString[i] = (GTCHAR**)pWork;
	}
	for(i = 0; i < m_usColumn ; i++)
	{
		m_pszCellString[i][m_usRow] = NULL;
	}

	//m_nRowHeight
	pWork = GMMemoryAlloc(m_ucMemorySpaceType, m_ucMemorySpacePlane, ((m_usRow + 1) * sizeof(short)));
#ifdef CHECK_MEM
	if(pWork == NULL)
	{
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
		return FALSE;
	}
#endif

	memcpy(pWork, m_nRowHeight, ((m_usRow + 1) * sizeof(short)));
	GMMemoryFree(m_ucMemorySpaceType, m_ucMemorySpacePlane, m_nRowHeight);
	m_nRowHeight = (short *)pWork;
	//新規作成した行の高さは一つ前のセル幅と同じになる
	m_nRowHeight[m_usRow] = m_nRowHeight[m_usRow - 1];

	m_usRow++;
	
	if(IsDrawCell((short)(m_usRow - 1), -1) == TRUE)
	{
		/* 再描画領域登録 */
		AddRefreshRect(NULL, CheckBGEraseStatus());
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッドの最終列に列を追加
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	TRUE	:	追加成功
 *						FALSE	:	追加失敗
 *
 *	<description>	:	グリッドの最終に列を追加する
 *
 */
short GCGrid::AddColumn()
{
	int i;
	void* pWork;

	//最大列数を超えると追加できない
	if((m_usColumn + 1) > GGRID_MAX_COLUMN_NUM)
	{
		return FALSE;
	}

	//pszCellString拡張
	pWork = GMMemoryAlloc(m_ucMemorySpaceType, m_ucMemorySpacePlane, ((m_usColumn + 1) * sizeof(GTCHAR**)));
#ifdef CHECK_MEM
	if(pWork == NULL)
	{
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
		return FALSE;
	}
#endif
	memcpy(pWork, m_pszCellString, ((m_usColumn + 1) * sizeof(GTCHAR**)));
	GMMemoryFree(m_ucMemorySpaceType, m_ucMemorySpacePlane, m_pszCellString);
	m_pszCellString = (GTCHAR ***)pWork;

	//拡張した列に行を追加
	pWork = NULL;
	pWork = GMMemoryAlloc(m_ucMemorySpaceType, m_ucMemorySpacePlane, ((m_usRow + 1) * sizeof(GTCHAR*)));
#ifdef CHECK_MEM
	if(pWork == NULL)
	{
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
		return FALSE;
	}
#endif
	m_pszCellString[m_usColumn] = (GTCHAR **)pWork;

	for(i = 0; i < (m_usRow + 1) ; i++)
	{
		m_pszCellString[m_usColumn][i] = NULL;
	}

	//m_nColumnWidth拡張
	pWork = GMMemoryAlloc(m_ucMemorySpaceType, m_ucMemorySpacePlane, ((m_usColumn + 1) * sizeof(short)));
#ifdef CHECK_MEM
	if(pWork == NULL)
	{
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
		return FALSE;
	}
#endif
	memcpy(pWork, m_nColumnWidth, (m_usColumn * sizeof(short)));
	GMMemoryFree(m_ucMemorySpaceType, m_ucMemorySpacePlane, m_nColumnWidth);
	m_nColumnWidth = (short *)pWork;

	//新規作成した列の幅は一つ前のセル幅と同じになる
	m_nColumnWidth[m_usColumn] = m_nColumnWidth[m_usColumn - 1];
	
	m_usColumn++;

	if(IsDrawCell(-1, (short)(m_usColumn - 1)) == TRUE)
	{
		/* 再描画領域登録 */
		AddRefreshRect(NULL, CheckBGEraseStatus());
	}
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッドの任意行に行を挿入
 *
 *	<parameter>		:	(i)unsigned short usRow		行番号
 *
 *	<return>		:	TRUE	:	挿入成功
 *						FALSE	:	挿入失敗
 *
 *	<description>	:	グリッドの任意行に行を挿入する
 *
 */
short GCGrid::InsertRow( unsigned short usRow )
{
	unsigned short usRange;
	short i;

	usRow = (unsigned short)((usRow < m_usRow) ? usRow : m_usRow);

	if(AddRow() == FALSE)
	{
		return FALSE;
	}
	
	usRange = (unsigned short)(m_usRow - usRow - 1);
	if(CopyRows(usRow, (unsigned short)(usRow + 1), usRange) == FALSE)
	{
		return FALSE;
	}
	
	for(i = 0 ; i < m_usColumn ; i++)
	{
		m_pszCellString[i][usRow] = NULL;
	} 
	
	if(IsDrawCell(usRow, -1) == TRUE)
	{
		/* 再描画領域登録 */
		AddRefreshRect(NULL, CheckBGEraseStatus());
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッドの任意列に列を挿入
 *
 *	<parameter>		:	(i)unsigned short usColumn		列番号
 *
 *	<return>		:	TRUE	:	挿入成功
 *						FALSE	:	挿入失敗
 *
 *	<description>	:	グリッドの任意列に列を挿入する
 *
 */
short GCGrid::InsertColumn( unsigned short usColumn )
{
	unsigned short usRange;
	short i;

	usColumn = (unsigned short)((usColumn < m_usColumn) ? usColumn : m_usColumn);

	if(AddColumn() == FALSE)
	{
		return FALSE;
	}
	usRange = (unsigned short)(m_usColumn - usColumn - 1);
	if(CopyColumns(usColumn, (unsigned short)(usColumn + 1), usRange) == FALSE)
	{
		return FALSE;
	}

	for(i = 0 ; i < m_usRow ; i++)
	{
		m_pszCellString[usColumn][i] = NULL;
	} 

	if(IsDrawCell(-1, usColumn) == TRUE)
	{
		/* 再描画領域登録 */
		AddRefreshRect(NULL, CheckBGEraseStatus());
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	行コピー
 *
 *	<parameter>		:	(i)unsigned short usRowCopyFrom	コピー元の行
 *						(i)unsigned short usRowCopyTo	コピー先の行
 *
 *	<return>		:	TRUE	:	コピー成功
 *						FALSE	:	コピー失敗
 *
 *	<description>	:	行のコピーを行う
 *
 */
short GCGrid::CopyRow(unsigned short usRowCopyFrom, unsigned short usRowCopyTo)
{
	int i;

	//コピー前後の行が範囲外ならFALSEを返す
	if((IsValidCell(usRowCopyFrom, 0) == FALSE) ||
	   (IsValidCell(usRowCopyTo,   0) == FALSE))
	{
		return FALSE;
	}
	if(usRowCopyFrom == usRowCopyTo)
	{
		return TRUE;
	}
	for(i = 0; i < m_usColumn ; i++)
	{
		//文字列コピー
		m_pszCellString[i][usRowCopyTo] = m_pszCellString[i][usRowCopyFrom];
	}
	//高さ情報コピー
	m_nRowHeight[usRowCopyTo] = m_nRowHeight[usRowCopyFrom];

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	列コピー
 *
 *	<parameter>		:	(i)unsigned short usColumnCopyFrom	コピー元の列
 *						(i)unsigned short usColumnCopyTo	コピー先の列
 *
 *	<return>		:	TRUE	:	コピー成功
 *						FALSE	:	コピー失敗
 *
 *	<description>	:	列のコピーを行う
 *
 */
short GCGrid::CopyColumn(unsigned short usColumnCopyFrom, unsigned short usColumnCopyTo)
{
	if((IsValidCell(0, usColumnCopyFrom) == FALSE) ||
	   (IsValidCell(0, usColumnCopyTo  ) == FALSE))
	{
		return FALSE;
	}
	if(usColumnCopyFrom == usColumnCopyTo) 
	{
		return TRUE;
	}
	memcpy(m_pszCellString[usColumnCopyTo], m_pszCellString[usColumnCopyFrom], (m_usRow * sizeof(GTCHAR**)));
	//幅情報コピー
	m_nColumnWidth[usColumnCopyTo] = m_nColumnWidth[usColumnCopyFrom];
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	複数行コピー
 *
 *	<parameter>		:	(i)unsigned short usRowCopyFrom	コピー元の行
 *						(i)unsigned short usRowCopyTo	コピー先の行
 *						(i)unsigned short usRange		コピーする行数
 *
 *	<return>		:	TRUE	:	コピー成功
 *						FALSE	:	コピー失敗
 *
 *	<description>	:	複数行のコピーを行う
 *
 */
short GCGrid::CopyRows(unsigned short usRowCopyFrom, unsigned short usRowCopyTo, unsigned short usRange)
{
	int i;
	short nRedrawFlag = FALSE;

	if((m_usRow < (usRowCopyFrom + usRange)) ||
	   (m_usRow < (usRowCopyTo   + usRange)))
	{
		return FALSE;
	}
	if(usRowCopyFrom == usRowCopyTo)
	{
		return TRUE;
	}
	if(usRowCopyFrom > usRowCopyTo)
	{
		for(i = 0 ; i < usRange ; i++)
		{
			CopyRow((short)(usRowCopyFrom + i), (short)(usRowCopyTo + i));
			if(IsDrawCell((short)(usRowCopyTo + i), -1) == TRUE)
			{
				nRedrawFlag = TRUE;
			}
		}
	}
	else
	{
		for(i = usRange - 1 ; i >= 0 ; i--)
		{
			CopyRow((short)(usRowCopyFrom + i), (short)(usRowCopyTo + i));
			if(IsDrawCell((short)(usRowCopyTo + i), -1) == TRUE)
			{
				nRedrawFlag = TRUE;
			}
		}
	}

	if(nRedrawFlag == TRUE)
	{
		/* 再描画領域登録 */
		AddRefreshRect(NULL, CheckBGEraseStatus());
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	複数列コピー
 *
 *	<parameter>		:	(i)unsigned short usColumnCopyFrom	コピー元の列
 *						(i)unsigned short usColumnCopyTo	コピー先の列
 *						(i)unsigned short usRange			コピーする列数
 *
 *	<return>		:	TRUE	:	コピー成功
 *						FALSE	:	コピー失敗
 *
 *	<description>	:	複数列のコピーを行う
 *
 */
short GCGrid::CopyColumns(unsigned short usColumnCopyFrom, unsigned short usColumnCopyTo, unsigned short usRange)
{
	int i;
	short nRedrawFlag = FALSE;

	if((m_usColumn < (usColumnCopyFrom + usRange)) ||
	   (m_usColumn < (usColumnCopyTo   + usRange)))
	{
		return FALSE;
	}
	if(usColumnCopyFrom == usColumnCopyTo)
	{
		return TRUE;
	}
	if(usColumnCopyFrom > usColumnCopyTo)
	{
		for(i = 0 ; i < usRange ; i++)
		{
			CopyColumn((short)(usColumnCopyFrom + i), (short)(usColumnCopyTo + i));
			if(IsDrawCell(-1, (short)(usColumnCopyTo + i)) == TRUE)
			{
				nRedrawFlag = TRUE;
			}
		}
	}
	else
	{
		for(i = usRange - 1 ; i >= 0 ; i--)
		{
			CopyColumn((short)(usColumnCopyFrom + i), (short)(usColumnCopyTo + i));
			if(IsDrawCell(-1, (short)(usColumnCopyTo + i)) == TRUE)
			{
				nRedrawFlag = TRUE;
			}
		}
	}

	if(nRedrawFlag == TRUE)	
	{
		/* 再描画領域登録 */
		AddRefreshRect(NULL, CheckBGEraseStatus());
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッド行数の縮小
 *
 *	<parameter>		:	(i)unsigned short usRange			削除する行数
 *
 *	<return>		:	TRUE	:	削除成功
 *						FALSE	:	削除失敗
 *
 *	<description>	:	グリッド行数を指定された分だけ減少させる
 *
 */
short GCGrid::FreeEndRow(unsigned short usRange)
{
	int i;
	void* pWork;
	
	if(usRange >= m_usRow)
	{
		return FALSE;
	}

	//pszCellStringリサイズ
	for(i = 0; i < m_usColumn ; i++)
	{
		pWork = GMMemoryAlloc(m_ucMemorySpaceType, m_ucMemorySpacePlane, ((m_usRow - usRange) * sizeof(GTCHAR*)));
#ifdef CHECK_MEM
		if(pWork == NULL)
		{
			int nCondition = 1;
			GABORTERROR (nCondition, GERROR_NO_MEM);
			GDSetGlobalError (GERROR_NO_MEM);
			return FALSE;
		}
#endif
		memcpy(pWork, m_pszCellString[i], ((m_usRow - usRange) * sizeof(GTCHAR*)));
		GMMemoryFree(m_ucMemorySpaceType, m_ucMemorySpacePlane, m_pszCellString[i]);
		m_pszCellString[i] = (GTCHAR **)pWork;
	}

	//m_nRowHeightリサイズ
	pWork = GMMemoryAlloc(m_ucMemorySpaceType, m_ucMemorySpacePlane, ((m_usRow - usRange) * sizeof(short)));
#ifdef CHECK_MEM
	if(pWork == NULL)
	{
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
		return FALSE;
	}
#endif
	memcpy(pWork, m_nRowHeight, ((m_usRow - usRange) * sizeof(short)));
	GMMemoryFree(m_ucMemorySpaceType, m_ucMemorySpacePlane, m_nRowHeight);
	m_nRowHeight = (short *)pWork;

	m_usRow = (unsigned short)(m_usRow - usRange);

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッド列数の縮小
 *
 *	<parameter>		:	(i)unsigned short usRange			削除する列数
 *
 *	<return>		:	TRUE	:	削除成功
 *						FALSE	:	削除失敗
 *
 *	<description>	:	グリッド列数を指定された分だけ減少させる
 *
 */
short GCGrid::FreeEndColumn(unsigned short usRange)
{
	void* pWork;

	if(usRange >= m_usColumn)
	{
		return FALSE;
	}
	
	//pszCellStringリサイズ
	pWork = GMMemoryAlloc(m_ucMemorySpaceType,m_ucMemorySpacePlane, ((m_usColumn - usRange) * sizeof(GTCHAR**)));
#ifdef CHECK_MEM
	if(pWork == NULL)
	{
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
		return FALSE;
	}
#endif
	memcpy(pWork, m_pszCellString, ((m_usColumn - usRange) * sizeof(GTCHAR**)));
	GMMemoryFree(m_ucMemorySpaceType, m_ucMemorySpacePlane, m_pszCellString);
	m_pszCellString = (GTCHAR ***)pWork;

	//m_nColumnWidthリサイズ
	pWork = GMMemoryAlloc(m_ucMemorySpaceType, m_ucMemorySpacePlane, ((m_usColumn - usRange) * sizeof(short)));
#ifdef CHECK_MEM
	if(pWork == NULL)
	{
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetGlobalError (GERROR_NO_MEM);
		return FALSE;
	}
#endif
	memcpy(pWork, m_nColumnWidth, ((m_usColumn - usRange) * sizeof(short)));
	GMMemoryFree(m_ucMemorySpaceType, m_ucMemorySpacePlane, m_nColumnWidth);
	m_nColumnWidth = (short *)pWork;

	m_usColumn = (unsigned short)(m_usColumn - usRange);
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッドの任意行の行を削除
 *
 *	<parameter>		:	(i)unsigned short usRow		行番号
 *
 *	<return>		:	TRUE	:	削除成功
 *						FALSE	:	削除失敗
 *
 *	<description>	:	グリッドの任意行の行を削除する
 *
 */
short GCGrid::RemoveRow( unsigned short usRow )
{
	unsigned short usRange;
	short nRefreshFlg;
	short nEndRow;

	if(IsValidCell(usRow, 0) == FALSE)
	{
		return FALSE;
	}

	nEndRow = (short)(GetRowNum() - 1);
	nRefreshFlg = IsDrawCell(nEndRow, -1);

	usRange = (unsigned short)(m_usRow - usRow - 1);
	if(CopyRows((unsigned short)(usRow + 1), usRow, usRange) == FALSE)
	{
		return FALSE;
	}
	if(FreeEndRow(1) == FALSE)
	{
		return FALSE;
	}
	if(nRefreshFlg == TRUE)
	{
		/* 再描画領域登録 */
		AddRefreshRect(NULL, TRUE);
	}
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッドの任意列の列を削除
 *
 *	<parameter>		:	(i)unsigned short usColumn	列番号
 *
 *	<return>		:	TRUE	:	削除成功
 *						FALSE	:	削除失敗
 *
 *	<description>	:	グリッドの任意列の列を削除する
 *
 */
short GCGrid::RemoveColumn( unsigned short usColumn )
{
	unsigned short usRange;
	short nRefreshFlg;
	short nEndColumn;

	if(IsValidCell(0, usColumn) == FALSE)
	{
		return FALSE;
	}
	
	nEndColumn = (short)(GetColumnNum() - 1);
	nRefreshFlg = IsDrawCell(-1, nEndColumn);

	usRange = (unsigned short)(m_usColumn - usColumn - 1);
	if(CopyColumns((unsigned short)(usColumn + 1), usColumn, usRange) == FALSE)
	{
		return FALSE;
	}
	
	if(FreeEndColumn(1) == FALSE)
	{
		return FALSE;
	}
	if(nRefreshFlg == TRUE)
	{
		/* 再描画領域登録 */
		AddRefreshRect(NULL, TRUE);
	}
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッドの行数を取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	行数
 *
 *	<description>	:	グリッドの行数を取得する
 *
 */
unsigned short GCGrid::GetRowNum()
{
	return m_usRow;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッドの列数を取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	列数
 *
 *	<description>	:	グリッドの列数を取得する
 *
 */
unsigned short GCGrid::GetColumnNum()
{
	return m_usColumn;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッド任意行の高さを設定
 *
 *	<parameter>		:	(i)unsigned short usRow		行番号
 *						(i)unsigned short nRowHeight	行の高さ
 *
 *	<return>		:	なし
 *
 *	<description>	:	グリッド任意行の高さを設定する
 *
 */
short GCGrid::SetRowHeight( unsigned short usRow, unsigned short nRowHeight )
{
	unsigned short	nRowHeightBack;

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if(m_nRowHeight[usRow] == nRowHeight)
	{
		return FALSE;
	}
#endif

	if(nRowHeight > GGRID_MAX_ROW_HEIGHT)
	{
		return FALSE;
	}

	if(IsValidCell(usRow, 0) == FALSE)
	{
		return FALSE;
	}

	nRowHeightBack = m_nRowHeight[usRow];
	m_nRowHeight[usRow] = nRowHeight;
	if(IsDrawCell(usRow, -1) == TRUE)
	{
		/* セルの高さを縮小(背面から強制描画) */
		if(nRowHeight < nRowHeightBack)
		{
			/* 再描画領域登録 */
			AddRefreshRect(NULL, TRUE);
		}
		/* セルの高さを拡大(背面から描画するか判定する) */
		else
		{
			/* 再描画領域登録 */
			AddRefreshRect(NULL, CheckBGEraseStatus());
		}
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッド任意行の高さを取得
 *
 *	<parameter>		:	(i)unsigned short usRow		行番号
 *
 *	<return>		:	行の高さ
 *
 *	<description>	:	グリッド任意行の高さを取得する
 *
 */
short GCGrid::GetRowHeight( unsigned short usRow )
{
	if(IsValidCell(usRow, 0) == FALSE)
	{
		return 0;
	}
	
	return m_nRowHeight[usRow];
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッド任意列の幅を設定
 *
 *	<parameter>		:	(i)unsigned short usColumn		列番号
 *						(i)unsigned short nColumnWidth	列の幅
 *
 *	<return>		:	なし
 *
 *	<description>	:	グリッド任意列の幅を設定する
 *
 */
short GCGrid::SetColumnWidth( unsigned short usColumn, unsigned short nColumnWidth )
{
	unsigned short	nColumnWidthBack;

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if(m_nColumnWidth[usColumn] == nColumnWidth)
	{
		return FALSE;
	}
#endif

	if(nColumnWidth > GGRID_MAX_COLUMN_WIDTH)
	{
		return FALSE;
	}

	if(IsValidCell(0, usColumn) == FALSE)
	{
		return FALSE;
	}

	nColumnWidthBack = m_nColumnWidth[usColumn];
	m_nColumnWidth[usColumn] = nColumnWidth;
	if(IsDrawCell(-1, usColumn) == TRUE)
	{
		/* セルの幅を縮小(背面から強制描画) */
		if(nColumnWidth < nColumnWidthBack)
		{
			/* 再描画領域登録 */
			AddRefreshRect(NULL, TRUE);
		}
		/* セルの幅を拡大(背面から描画するか判定する) */
		else
		{
			/* 再描画領域登録 */
			AddRefreshRect(NULL, CheckBGEraseStatus());
		}
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	グリッド任意列の幅を取得
 *
 *	<parameter>		:	列番号
 *
 *	<return>		:	列の幅
 *
 *	<description>	:	グリッド任意列の幅を取得する
 *
 */
short GCGrid::GetColumnWidth( unsigned short usColumn )
{
	if(IsValidCell(0, usColumn) == FALSE)
	{
		return 0;
	}
	return m_nColumnWidth[usColumn];
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	セルの文字列バッファ設定
 *
 *	<parameter>		:	(i)unsigned short usRow		行番号
 *						(i)unsigned short usColumn	列番号
 *						(i)GTCHAR* pszString		文字列バッファへのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	セルの文字列バッファを設定する
 *
 */
short GCGrid::SetCellString( unsigned short usRow, unsigned short usColumn, GTCHAR* pszString )
{
	if(IsValidCell(usRow, usColumn) == FALSE)
	{
		return FALSE;
	}

	m_pszCellString[usColumn][usRow] = pszString;

	if(GetCaptionStatus() == TRUE)
	{
		if(IsDrawCell(usRow, usColumn) == TRUE)
		{
			/* 再描画領域登録 */
			AddRefreshRectCell(usRow, usColumn);
		}
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	セルの文字列バッファ取得
 *
 *	<parameter>		:	(i)unsigned short usRow		行番号
 *						(i)unsigned short usColumn	列番号
 *
 *	<return>		:	文字列バッファへのポインタ(GTCHAR*)
 *
 *	<description>	:	セルの文字列バッファを取得する
 *
 */
GTCHAR* GCGrid::GetCellString( unsigned short usRow, unsigned short usColumn )
{
	if(IsValidCell(usRow, usColumn) == FALSE)
	{
		return NULL;
	}
	return m_pszCellString[usColumn][usRow];
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	アクティブセル設定
 *
 *	<parameter>		:	(i)unsigned short usColumn		行番号
 *						(i)unsigned short nColumnWidth	行の高さ
 *
 *	<return>		:	なし
 *
 *	<description>	:	アクティブセル設定を変更する
 *						OnChangeActiveCellコールバックが発生し、
 *						戻り値がTRUEでない時はセル移動をキャンセルする
 *
 */
short GCGrid::SetActiveCell( unsigned short usRow, unsigned short usColumn )
{
	long lRet;

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if((m_gaciAvtiveCellInfo.nNextRow    == usRow   ) &&
	   (m_gaciAvtiveCellInfo.nNextColumn == usColumn))
	{
		return FALSE;
	}
#endif

	if(IsValidCell(usRow, usColumn) == FALSE)
	{
		return FALSE;
	}

	m_gaciAvtiveCellInfo.nNextRow    = usRow;
	m_gaciAvtiveCellInfo.nNextColumn = usColumn;

	lRet = CallBackMessage(GM_CB_ONCHANGEACTIVECELL, (long)(&m_gaciAvtiveCellInfo), (long)GCWGetScreen()->GetWDC());
	if(lRet == FALSE)
	{
		return TRUE;
	}
	
	//アクティブセル構造体を更新
	m_gaciAvtiveCellInfo.nPrevRow    = m_gaciAvtiveCellInfo.nCurRow;
	m_gaciAvtiveCellInfo.nPrevColumn = m_gaciAvtiveCellInfo.nCurColumn;
	m_gaciAvtiveCellInfo.nCurRow     = m_gaciAvtiveCellInfo.nNextRow;
	m_gaciAvtiveCellInfo.nCurColumn  = m_gaciAvtiveCellInfo.nNextColumn;

	if(GetFocusStatus() == TRUE)
	{
		//移動前セルを再描画領域に登録
		if(IsDrawCell(m_gaciAvtiveCellInfo.nPrevRow, m_gaciAvtiveCellInfo.nPrevColumn) == TRUE)
		{
			AddRefreshRectCell(m_gaciAvtiveCellInfo.nPrevRow, m_gaciAvtiveCellInfo.nPrevColumn);
		}
		//移動後セルを再描画領域に登録
		if(IsDrawCell(m_gaciAvtiveCellInfo.nCurRow, m_gaciAvtiveCellInfo.nCurColumn) == TRUE)
		{
			AddRefreshRectCell(m_gaciAvtiveCellInfo.nCurRow, m_gaciAvtiveCellInfo.nCurColumn);
		}
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	アクティブセル取得
 *
 *	<parameter>		:	(o)unsigned short *usColumn		行番号
 *						(o)unsigned short *nColumnWidth	行の高さ
 *
 *	<return>		:	なし
 *
 *	<description>	:	アクティブセル設定を取得する
 *
 */
void GCGrid::GetActiveCell( unsigned short* usRow, unsigned short* usColumn )
{
#ifdef CHECK_PARAMETER
	if(usRow == NULL)
	{
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
	if(usColumn == NULL)
	{
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
	*usRow    = m_gaciAvtiveCellInfo.nCurRow;
	*usColumn = m_gaciAvtiveCellInfo.nCurColumn;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	表示原点位置設定
 *
 *	<parameter>		:	(i)GPoint *pPosition;	:表示原点位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	グリッドコントロールの表示原点位置を設定する。
 */
void GCGrid::SetViewPosition( GPoint* pPosition )
{
#ifdef CHECK_PARAMETER
	if(pPosition == NULL)
	{
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if((m_nViewX == pPosition->nX) && (m_nViewY == pPosition->nY))
	{
		return;
	}
#endif

	// X座標の設定
	m_nViewX = pPosition->nX;

	// Y座標の設定
	m_nViewY = pPosition->nY;

	/* 再描画領域登録 */
	AddRefreshRect(NULL, TRUE);
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	表示原点位置取得
 *
 *	<parameter>		:	(o)GPoint *pPosition;	:表示原点位置を格納する変数へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	グリッドコントロールの表示原点位置を取得する。
 */
void GCGrid::GetViewPosition( GPoint* pPosition )
{
#ifdef CHECK_PARAMETER
	if(pPosition == NULL)
	{
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
	pPosition->nX = m_nViewX;
	pPosition->nY = m_nViewY;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	コントロール左上を原点とするセル矩形領域を取得する
 *
 *	<parameter>		:	(o)GRect* pCellRect			セル矩形領域へのポインタ
 *						(i)unsigned short usRow		行番号
 *						(i)unsigned short usColumn	列番号
 *
 *	<return>		:	TRUE	:	取得成功
 *						FALSE	:	取得失敗
 *
 *	<description>	:	グリッドコントロールの表示原点位置を取得する。
 */
short GCGrid::GetCellRect( GRect* pCellRect, unsigned short usRow, unsigned short usColumn )
{
	short i;
	short nSum;
	short nPenSize;
	short nBorderSize;

#ifdef CHECK_PARAMETER
	if(pCellRect == NULL)
	{
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
	if(IsValidCell(usRow, usColumn) == FALSE)
	{
		return FALSE;
	}

	nSum = 0;
	for(i = 0; i < usColumn ; i++)
	{
		nSum = (short)(nSum + GetColumnWidth(i));
	}
	pCellRect->nXmin = (short)(nSum - m_nViewX);

	nSum = 0;
	for(i = 0; i < usRow ; i++)
	{
		nSum = (short)(nSum + GetRowHeight(i));
	}
	pCellRect->nYmin = (short)(nSum - m_nViewY);
	
	//ペンサイズ依存のY座標オフセット算出
	if(GetPenColor() == NO_DRAW_COLOR)
	{
		nPenSize = 0;
	}
	else
	{
		nPenSize = GetPenSize();
	}

#ifndef __GDELETE_PROP_BORDER__
	//矩形サイズ依存のX/Yオフセット算出
/* 色環境 >> */
#ifndef	_DISABLE_GLAYER_
	nBorderSize = GRCLoadBorder( GCWGetScreen()->GetID(), GCBaseWindow::m_usLayerID, GetBorderID())->nSize;
#else
	nBorderSize = GRCLoadBorder( 1, 1, GetBorderID())->nSize;
#endif /* _DISABLE_GLAYER_ */
/* 色環境 << */
#else//__GDELETE_PROP_BORDER__
	nBorderSize = 0;
#endif//__GDELETE_PROP_BORDER__

	//セル矩形領域確定
	pCellRect->nXmin = (short)(pCellRect->nXmin + nBorderSize);
	pCellRect->nYmin = (short)(pCellRect->nYmin + nBorderSize + nPenSize);
	pCellRect->nXmax = (short)(pCellRect->nXmin + GetColumnWidth(usColumn) - 1);
	pCellRect->nYmax = (short)(pCellRect->nYmin + GetRowHeight(usRow) - 1);

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	セルの描画
 *
 *	<parameter>		:	(i)GCWDC *pDC				描画コンテキスト
 *						(i)unsigned short usRow		行番号
 *						(i)unsigned short usColumn	列番号
 *
 *	<return>		:	TRUE	:	描画成功
 *						FALSE	:	描画失敗
 *
 *	<description>	:	セルを描画する。
 */
long GCGrid::DrawCell( GCWDC *pDC, unsigned short usRow, unsigned short usColumn )
{
	HGDRAW			hDraw;
	GRect			grClient;
	GRect			grClipBak;
	GPoint			gpLocalOriginOffset;
	GPoint			gpCtrlOrign;
	HGFONT			hFont;
	unsigned short	usActRow,usActColumn;
	GCaption		gcCaption;
	GTCHAR			*pszStr;
	short			nPenSizeOffsetX;
	short			nPenSizeOffsetY;
	short			nFocusStatus;
	long			lRet;
	short			nRet;

#ifdef CHECK_PARAMETER
	if(pDC == NULL)
	{
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
	if(IsValidCell(usRow, usColumn) == FALSE)
	{
		return FALSE;
	}

	/* 描画ハンドル取出 */
	hDraw = pDC->GetHGDRAW();

	/*フォーカスセルの取得*/
	GetActiveCell(&usActRow, &usActColumn);

	/* セル領域取得 */
	GetCellRect(&grClient, usRow, usColumn);

	//原点座標をセル原点に移動
	GetPosition(&gpCtrlOrign);
	gpLocalOriginOffset.nX = (short)(-grClient.nXmin);
	gpLocalOriginOffset.nY = (short)(-grClient.nYmin);
	GDOffsetLocalOrigin(hDraw, &gpLocalOriginOffset);

	//クライアント座標を描画原点までオフセット
	GROffsetRect(&grClient, (short)(-grClient.nXmin), (short)(-grClient.nYmin));

	/* セル単位でクリッピング */
	nRet=GDInceptClipRect(hDraw, &grClient, &grClipBak);
	// グリッドコントロール機能追加対応 2004.12.17 by Sugaya >>
	if(nRet==FALSE)
	{
		// 原点座標を元に戻す
		gpLocalOriginOffset.nX = (short)(-gpLocalOriginOffset.nX);
		gpLocalOriginOffset.nY = (short)(-gpLocalOriginOffset.nY);
		GDOffsetLocalOrigin(hDraw, &gpLocalOriginOffset);

		return TRUE;
	}
	// グリッドコントロール機能追加対応 2004.12.17 by Sugaya <<

	/*----------------------------------------------------------------------*/
	/* セル内描画処理													>>	*/
	/*----------------------------------------------------------------------*/

	lRet = CallBackMessage(GM_CB_ONDRAWCELL, (long)GCWGetScreen()->GetWDC(), GGrid_MakeParamFromIndex(usRow,usColumn));
	if(lRet != FALSE)
	{

		//フォーカス状態取得
		if((usRow == usActRow) && (usColumn == usActColumn) && (GetFocusStatus() == TRUE))
		{
			nFocusStatus = TRUE;
		}
		else
		{
			nFocusStatus = FALSE;
		}

		/*フォーカス時の処理分岐*/
		if((nFocusStatus == TRUE) &&
		   ((GetFocusEffect() == GFOCUS_EFFECT_CHG_COLOR) || (GetFocusEffect() == GFOCUS_EFFECT_BOTH_CHG_COLOR)))
		{
			GDSetBrush(hDraw, &m_gbFocus);
		}
		else
		{
			GDSetBrush(hDraw, &m_gbBrush);
		}
		GDSetPenColor(hDraw, NO_DRAW_COLOR);
		GDDrawRect(hDraw, &grClient);
		
		GDSetPenColor(hDraw, m_gcPenColor);
		GDSetPenDash(hDraw, m_usPenDash);
		GDSetPenSize(hDraw, m_usPenSize, m_usPenSize);

		if((GetCaptionStatus() == TRUE) && ((pszStr = GetCellString(usRow, usColumn)) != NULL))
		{
			memcpy(&gcCaption, &m_gcCaption, sizeof(GCaption));
			/*フォーカス時の処理分岐*/
			if((nFocusStatus == TRUE) &&
			   ((GetFocusEffect() == GFOCUS_EFFECT_TEXT_COLOR) || (GetFocusEffect() == GFOCUS_EFFECT_BOTH_CHG_COLOR)))
			{
				gcCaption.gcColor = m_gcFocusTextColor;
			}
			hFont = GDSetSimpleFontResource(hDraw, GetFontID());
			GDSetTextMode(hDraw, GTEXTMODE_TYPE_TRANS);
			GDDrawCaptionString(hDraw, &grClient, &gcCaption, pszStr);
			GFReleaseFont(hFont);
		}

		nPenSizeOffsetX = (short)((GetPenSize()) / 2);
		nPenSizeOffsetY = (short)((GetPenSize() + 1) / 2 - 0.5);

		//セル内に罫線描画(縦)
		GDMoveTo(hDraw, (short)(grClient.nXmin + nPenSizeOffsetX), grClient.nYmin);
		GDLineTo(hDraw, (short)(grClient.nXmin + nPenSizeOffsetX), grClient.nYmax);

		//セル内に罫線描画(横)
		GDMoveTo(hDraw, grClient.nXmin, (short)(grClient.nYmax - nPenSizeOffsetY));
		GDLineTo(hDraw, grClient.nXmax, (short)(grClient.nYmax - nPenSizeOffsetY));

	}

	/*----------------------------------------------------------------------*/
	/* セル内描画処理													<<	*/
	/*----------------------------------------------------------------------*/

	// クリッピングを元に戻す
	GDSetClipRect(hDraw, &grClipBak);

	// 原点座標を元に戻す
	gpLocalOriginOffset.nX = (short)(-gpLocalOriginOffset.nX);
	gpLocalOriginOffset.nY = (short)(-gpLocalOriginOffset.nY);
	GDOffsetLocalOrigin(hDraw, &gpLocalOriginOffset);

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域描画処理
 *
 *	<parameter>		:	(i)GCWDC *pDC:	;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCGridオブジェクトのクライアント領域の描画処理を行う。
 *
 *	<exception>		:	ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCGrid::DrawControl(GCWDC *pDC)
{
	GRect			grClient;		/* クライアント矩形 		*/
	GRect			grInside;		/* 立体枠を除いた矩形		*/
	GRect			grClipBack;	/* クリッピングエリア保存用 */
	HGDRAW			hDraw;
	GRect			grStartCell;
	GRect			grEndCell;
	GPoint			gptPoint;
	unsigned short	usStartRow,usStartCol,usEndRow,usEndCol;
	short			nPenSizeOffset;
	unsigned short	i,j;
	short			nRet;

#ifdef CHECK_PARAMETER
	if(pDC == NULL)
	{
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	/* 描画ハンドル取出 */
	hDraw = pDC->GetHGDRAW();

	/* クライアント領域取得 */
	GetClientRect(&grClient);

#ifndef __GDELETE_PROP_BORDER__
	/* 立体枠の描画 */
/* 色空間 */
#ifndef	_DISABLE_GLAYER_
	GDDrawRectBorderResource(hDraw, &grClient, &grInside, GCWGetScreen()->GetID(), GCBaseWindow::m_usLayerID, m_usBorderID, FALSE);
#else
	GDDrawRectBorderResource(hDraw, &grClient, &grInside, 1, 1, m_usBorderID, FALSE);
#endif
/* 色空間 */
#else//__GDELETE_PROP_BORDER__
	grInside = grClient;
#endif//__GDELETE_PROP_BORDER__

	GDSetPenColor(hDraw, m_gcPenColor);
	GDSetPenDash(hDraw, m_usPenDash);
	GDSetPenSize(hDraw, m_usPenSize, m_usPenSize);
	
	nRet = GDInceptClipRect(hDraw, &grInside, &grClipBack);
	if(nRet == FALSE)
	{
		return;
	}

	//始点セル情報の取得
	GetCellRect(&grStartCell, 0, 0);
	GROffsetRect(&grStartCell, 0, (short)(-m_usPenSize));

	//末尾セルの情報取得
	GetCellRect(&grEndCell, (unsigned short)(m_usRow - 1), (unsigned short)(m_usColumn - 1));
	nPenSizeOffset = (short)(m_usPenSize / 2);

	//上辺描画
	GDMoveTo(hDraw, grStartCell.nXmin, (short)(grStartCell.nYmin + nPenSizeOffset));
	GDLineTo(hDraw, (short)(grEndCell.nXmax), (short)(grStartCell.nYmin + nPenSizeOffset));

	//右辺描画
	GDMoveTo(hDraw, (short)(grEndCell.nXmax + nPenSizeOffset + 1), grStartCell.nYmin);
	GDLineTo(hDraw, (short)(grEndCell.nXmax + nPenSizeOffset + 1), (short)(grEndCell.nYmax));

	//描画範囲外のチェック
	if((GetWidth()  < (-1 * m_nViewX)) ||
	   (GetHeight() < (-1 * m_nViewY)) ||
	   (grEndCell.nXmax < 0) ||
	   (grEndCell.nYmax < 0))
	{
		return;
	}

	gptPoint.nX	= (short)(grInside.nXmin + m_usPenSize + 1);
	gptPoint.nY	= (short)(grInside.nYmin + m_usPenSize + 1);
	if(PointToCellIndex(gptPoint, &usStartRow, &usStartCol) == FALSE)
	{
		usStartRow = 0;
		usStartCol = 0;
	}
	
	gptPoint.nX	= grInside.nXmax;
	gptPoint.nY	= grInside.nYmax;
	if(PointToCellIndex(gptPoint, &usEndRow, &usEndCol) == FALSE)
	{
		usEndRow = m_usRow;
		usEndCol = m_usColumn;
	}

	/* 個別セル描画処理 */	
	for(i = usStartCol; i <= usEndCol ; i++)
	{
		for(j = usStartRow; j <= usEndRow ; j++)
		{
			DrawCell(pDC, j, i);
		}
	}

	/* クリッピングエリアを元に戻す */
	GDSetClipRect(hDraw, &grClipBack);

}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	削除処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの削除処理を行う。
 *						GCGridのオブジェクト削除処理では、動的確保した配列を解放後
 *						親クラスの処理としてGM_CB_ONDELETEのコールバックを実施。
 */
void GCGrid::Delete()
{
	RemoveAllCell();
	GCControl::Delete();
}

#ifndef _DISABLE_POINTING_DEVICE_
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCGridオブジェクトのクライアント領域に対する
 *						左マウスボタンプレス処理を行う。
 *						コントロールの領域をリスト文字列領域と外周線、セル無描画の領域に分ける。
 *						セル文字列領域ではアクティブセル変更処理を実施する。
 */
long GCGrid::OnLButtonPress( unsigned long ulStatus, GPoint gptPoint )
{
	unsigned short usRow,usColumn;
	short nRet;
	GRect grClient;	/* クライアント矩形領域 */
	GRect grInside;	/* 立体枠を除いた矩形領域 */

	/* 立体枠内側部分の取得 */
	GetClientRect( &grClient );
/* 色空間 */
#ifndef	_DISABLE_GLAYER_
	GDDrawRectBorderResource( NULL, &grClient, &grInside, GCWGetScreen()->GetID(), GCBaseWindow::m_usLayerID, m_usBorderID, 0 );
#else
	GDDrawRectBorderResource( NULL, &grClient, &grInside, 1, 1, m_usBorderID, 0 );
#endif
/* 色空間 */

	/* 立体枠の内側押下時処理 */
	if(GRPointInRect( &gptPoint, &grInside ) == TRUE) {
		nRet = PointToCellIndex(gptPoint, &usRow, &usColumn);

		if(nRet == TRUE)
		{
			SetActiveCell(usRow, usColumn);
		}
	}

	/* 標準の処理呼出 */
	GCControl::OnLButtonPress(ulStatus, gptPoint);
	return TRUE;
}
#endif /*_DISABLE_POINTING_DEVICE_*/

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キープレス処理
 *
 *	<parameter>		:	(i)unsigned short usKeyCode;	:仮想キーコード
 *						(i)unsigned long ulStatus;		:キー状態
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するキープレス処理を行う。
 *						GCGridのキープレス処理では、親クラスの処理
 *						としてGM_CB_ONKEYPRESSのコールバック処理を実施。
*/
long GCGrid::KeyPress( unsigned short usKeyCode, unsigned long ulStatus )
{
	unsigned short	usActRow,usActColumn;
	short			nRowOffset = 0;
	short			nColumnOffset = 0;
	long			lRet;

	switch(usKeyCode)
	{
	case GK_LEFT:
		nColumnOffset = -1;
		break;
	case GK_RIGHT:
		nColumnOffset = 1;
		break;
	case GK_UP:
		nRowOffset = -1;
		break;
	case GK_DOWN:
		nRowOffset = 1;
		break;
	default:
		break;
	}
	if((nColumnOffset != 0) || (nRowOffset != 0))
	{
		GetActiveCell(&usActRow, &usActColumn);
		if(((short)(usActRow + nRowOffset) >= 0) && ((short)(usActColumn + nColumnOffset) >= 0))
		{
			SetActiveCell((unsigned short)(usActRow + nRowOffset), (unsigned short)(usActColumn + nColumnOffset));
		}
	}
	if((lRet = CallBackMessage(GM_CB_ONKEYPRESS, usKeyCode, ulStatus)) == -1)
	{
		return TRUE;
	}
	return lRet;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス設定処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するフォーカス設定処理を行う。
 *						GCGridのフォーカス設定処理では、親クラスの
 *						処理としてGM_CB_ONSETFOCUSのコールバック処理
 *						を実施。
 */
void GCGrid::SetFocus()
{
	unsigned short usActRow,usActColumn;

	GetActiveCell(&usActRow, &usActColumn);
	if(IsDrawCell(usActRow, usActColumn) == TRUE)
	{
		AddRefreshRectCell(usActRow, usActColumn);
	}
	GCControl::SetFocus();
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス消滅処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するフォーカス消滅処理を行う。
 *						GCGridのフォーカス消滅処理では、親クラスの
 *						処理としてGM_CB_ONKILLFOCUSのコールバック処理
 *						を実施。
 */
void GCGrid::KillFocus()
{
	unsigned short usActRow,usActColumn;

	GetActiveCell(&usActRow, &usActColumn);
	if(IsDrawCell(usActRow, usActColumn) == TRUE)
	{
		AddRefreshRectCell(usActRow, usActColumn);
	}
	GCControl::KillFocus();
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	セルを再描画領域に登録
 *
 *	<parameter>		:	(i)lunsigned short usRow;	行番号
 *						(i)unsigned short usColumn;	列番号
 *						(i)unsigned short usBgEraseStatus;	;背景再描画ステータス
 *
 *	<return>		:	任意
 *
 *	<description>	:	セルの矩形領域を再描画領域に登録する。
 *
 */
short GCGrid::AddRefreshRectCell(unsigned short usRow, unsigned short usColumn)
{
	GRect grCellRect;

	if(IsValidCell(usRow, usColumn) == FALSE)
	{
		return FALSE;
	}
	GetCellRect(&grCellRect, usRow, usColumn);
	AddRefreshRect(&grCellRect, CheckBGEraseStatusCell(usRow, usColumn));

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	コントロール内座標からセル番地を算出
 *
 *	<parameter>		:	(i)GPoint gpPoint;				
 *						(o)lunsigned short *usRow;		行番号
 *						(o)unsigned short *usColumn;	列番号
 *
 *	<return>		:	TRUE	:	取得成功
 *						FALSE	:	該当個所にセルが存在しない
 *
 *	<description>	:	コントロール内座標からセル番地を算出する。
 *
 */
short GCGrid::PointToCellIndex(GPoint gpPoint, unsigned short *usRow, unsigned short *usColumn)
{
	short	i;
	GPoint	gpPointWork;
	GRect	grCellRect;
	short	nRow = -1;
	short	nColumn = -1;
	short	nSum;

#ifdef CHECK_PARAMETER
	if(usRow == NULL)
	{
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
	if(usColumn == NULL)
	{
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
	GetCellRect(&grCellRect, 0, 0);

	gpPointWork.nX = (short)(gpPoint.nX - grCellRect.nXmin);
	gpPointWork.nY = (short)(gpPoint.nY - grCellRect.nYmin);
	
	if((gpPointWork.nX < 0) || (gpPointWork.nY < 0))
	{
		return FALSE;
	}
	
	nSum = -1;
	for(i = 0 ; i < GetRowNum() ; i++)
	{
		nSum = (short)(nSum + GetRowHeight(i));
		if(nSum >= gpPointWork.nY)	//セルのY方向終端がクリックされた座標を越えた
		{
			nRow = i;
			break;
		}
	}

	nSum = -1;
	for(i = 0 ; i < GetColumnNum() ; i++)
	{
		nSum = (short)(nSum + GetColumnWidth(i));
		if(nSum >= gpPointWork.nX)	//セルのX方向終端がクリックされた座標を越えた
		{
			nColumn = i;
			break;
		}
	}

	if((nRow == -1) || (nColumn == -1))
	{
		return FALSE;
	}
	else
	{
		*usRow    = (unsigned short)nRow;
		*usColumn = (unsigned short)nColumn;
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	セル番地の有効確認
 *
 *	<parameter>		:	(i)lunsigned short usRow;	行番号
 *						(i)unsigned short usColumn;	列番号
 *
 *	<return>		:	TRUE	:	有効
 *						FALSE	:	有効範囲外
 *
 *	<description>	:	セル番地の有効確認
 *
 */
short GCGrid::IsValidCell(unsigned short usRow, unsigned short usColumn)
{
	if((m_usRow > usRow) && (m_usColumn > usColumn))
	{
		return TRUE;
	}
	else
	{
		return FALSE;
	}
	return FALSE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	セル番地の描画範囲内チェック
 *
 *	<parameter>		:	(i)short nRow;	行番号
 *						(i)short nColumn;	列番号
 *
 *	<return>		:	TRUE	:	描画範囲内
 *						FALSE	:	描画範囲外
 *
 *	<description>	:	セル番地の描画範囲内チェック
 *
 */
short GCGrid::IsDrawCell(short nRow, short nColumn)
{
	unsigned short	nsCheckRow;
	unsigned short	nsCheckColumn;
	GRect			gRect;
	short			nBorderSize;
	short			nRet;

#ifndef __GDELETE_PROP_BORDER__
	//矩形サイズ依存のX/Yオフセット算出
/* 色空間 */
#ifndef	_DISABLE_GLAYER_
	nBorderSize = GRCLoadBorder(GCWGetScreen()->GetID(), GCBaseWindow::m_usLayerID, GetBorderID())->nSize;
#else
	nBorderSize = GRCLoadBorder(1, 1, GetBorderID())->nSize;
#endif/*_DISABLE_GLAYER_*/
/* 色空間 */
#else//__GDELETE_PROP_BORDER__
	nBorderSize = 0;
#endif//__GDELETE_PROP_BORDER__

	nsCheckRow    = (unsigned short)((nRow    == -1) ? 0 : nRow);
	nsCheckColumn = (unsigned short)((nColumn == -1) ? 0 : nColumn);

	nRet = GetCellRect(&gRect, nsCheckRow, nsCheckColumn);

	if(nRet == TRUE)
	{
		if(nRow != -1)
		{
			if((gRect.nYmax < 0) || ((GetHeight() - nBorderSize - 1) < gRect.nYmin))
			{
				return FALSE;
			}
		}

		if(nColumn != -1)
		{
			if((gRect.nXmax < 0) || ((GetWidth() - nBorderSize - 1) < gRect.nXmin))
			{
				return FALSE;
			}
		}

		return TRUE;
	}
	else
	{
		return FALSE;
	}
	
	return FALSE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	セル情報を全て破棄
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	コントロールが動的に確保するセル情報を全て破棄する
 *
 */
void GCGrid::RemoveAllCell(void)
{
	int i;

	//文字列へのポインタ配列をクリア
	for(i = 0 ; i < m_usColumn ; i++)
	{
		if(m_pszCellString[i] != NULL)
		{
			GMMemoryFree(m_ucMemorySpaceType, m_ucMemorySpacePlane, m_pszCellString[i]);
			m_pszCellString[i] = NULL;
		}
	}
	//ポインタ配列へのポインタ配列を開放
	if(m_pszCellString != NULL)
	{
		GMMemoryFree(m_ucMemorySpaceType, m_ucMemorySpacePlane, m_pszCellString);
		m_pszCellString = NULL;
	}

	//行の高さ配列を開放
	if(m_nRowHeight != NULL)
	{
		GMMemoryFree(m_ucMemorySpaceType, m_ucMemorySpacePlane, m_nRowHeight);
		m_nRowHeight = NULL;
	}

	//列の幅配列を開放
	if(m_nColumnWidth != NULL)
	{
		GMMemoryFree(m_ucMemorySpaceType, m_ucMemorySpacePlane, m_nColumnWidth);
		m_nColumnWidth = NULL;
	}

	//行・列数をクリア
	m_usRow    = 0;
	m_usColumn = 0;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	背景描画判定処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	再描画の状態:
 *							GW_REFRESH_BGNOERASE:背景の描画の必要なし
 *							GW_REFRESH_BGERASE:背景の描画の必要あり
 *
 *	<description>	:	セルの背景ブラシから背景の再描画が必要かを判定する
 */
short GCGrid::CheckBGEraseStatus()
{
	if((m_gbFocus.nFillPattern == NO_DRAW) ||
	   (m_gcPenColor == NO_DRAW) ||
	   (m_gbBrush.nFillPattern == NO_DRAW))
	{
		return GW_REFRESH_BGERASE;
	}

	return GW_REFRESH_BGNOERASE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	背景描画判定処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	再描画の状態:
 *							GW_REFRESH_BGNOERASE:背景の描画の必要なし
 *							GW_REFRESH_BGERASE:背景の描画の必要あり
 *
 *	<description>	:	セルの背景ブラシから背景の再描画が必要かを判定する
 */
short GCGrid::CheckBGEraseStatusCell( unsigned short usRow, unsigned short usColumn )
{
#ifdef CHECK_PARAMETER
	if(IsValidCell(usRow, usColumn) == FALSE)
	{
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	if((m_gaciAvtiveCellInfo.nCurRow    == usRow   ) &&
	   (m_gaciAvtiveCellInfo.nCurColumn == usColumn))
	{
		// 通常セルが塗りつぶし無しの場合は背景から描画する
		if(m_gbBrush.nFillPattern == NO_DRAW)
		{
			return GW_REFRESH_BGERASE;
		}

		//アクティブセルなのでアクティブセルのブラシを確認
		if(m_gbFocus.nFillPattern == NO_DRAW)
		{
			return GW_REFRESH_BGERASE;
		}
	}
	else
	{
		//非アクティブセルなので通常セルのブラシを確認
		if(m_gbBrush.nFillPattern == NO_DRAW)
		{
			return GW_REFRESH_BGERASE;
		}
	}

	return GW_REFRESH_BGNOERASE;
}

/*
 *	<histroy>		:  1.00    M.Sugaya      関数作成		（2004/12/17)
 *
 *	<summary>		:	フォーカス状態設定
 *
 *	<parameter>		:	(i)void *pSelf;			:オブジェクト
 *						(i)short fStatus;		:フォーカスあり/なしの状態
 *													FALSE:	フォーカスなし
 *													TRUE:	フォーカスあり
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのフォーカス状態を設定する。
 *                      GBaseWindowのSetFocusStatusをオーバーライドする。
 *                      上記メソッド内ではコントロール全体の再描画処理が
 *                      行わてしまうため、グリッドコントロール全体の
 *                      再描画を行わないようにする
 *
 *	<exception>		:	戻り値なし
 */
void GCGrid::SetFocusStatus( short fStatus )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if(GetFocusStatus() == fStatus)
	{
		return;
	}
#endif

	SetStyleStatus(GW_STYLE_FOCUS, fStatus);
}
