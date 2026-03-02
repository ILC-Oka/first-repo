#include "gcbasewindowlist.hpp"

/* GBaseWindowを要素とするコンテナの実装 */
ImplementList( GBWList,GCBaseWindow )

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	コンストラクタ。
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<Explanation>	:	GCBaseWindowListコンストラクタ。
 *						リストの初期化を行う。
 */
GCBaseWindowList::GCBaseWindowList()
{
	Init();
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	デストラクタ。
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<Explanation>	:	GCBaseWindowListデストラクタ
 *						リストのクリアを行う。
 */
GCBaseWindowList::~GCBaseWindowList()
{
	Clear();
}


/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	初期化
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<Explanation>	:	GCBaseWindowListの初期化を行う。
 */
void GCBaseWindowList::Init()
{
	InitGBWList( &m_gbwlObjects );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	追加
 *
 *	<parameter>		:	(i)GCBaseWindow *pBaseWindow;	:追加するオブジェクトへのポインタ
 *
 *	<return>		:	FALSE:	追加失敗
 *						TRUE:	追加成功
 *
 *	<Explanation>	:	GCBaseWindowListに追加を行う。
 *
 *	<exception>		:	pBaseWindowがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCBaseWindowList::Add( GCBaseWindow *pBaseWindow )
{
#ifdef CHECK_PARAMETER
	if (pBaseWindow == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	return AddGBWList( &m_gbwlObjects,pBaseWindow );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	全削除
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<Explanation>	:	GCBaseWindowListのリストを全削除する。
 */
void GCBaseWindowList::Clear()
{
	ClearGBWList( &m_gbwlObjects );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	削除
 *
 *	<parameter>		:	(i)GCBaseWindow *pBaseWindow;	:削除するオブジェクトへのポインタ
 *
 *	<return>		:	FALSE:	削除失敗
 *						TRUE:	削除成功
 *
 *	<Explanation>	:	GCBaseWindowListのリストから指定のオブジェクト
 *						を削除する。
 *
 *	<exception>		:	pBaseWindowがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCBaseWindowList::Remove( GCBaseWindow *pBaseWindow )
{
#ifdef CHECK_PARAMETER
	if (pBaseWindow == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	return RemoveGBWList( &m_gbwlObjects,pBaseWindow );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	先頭へ移動
 *
 *	<parameter>		:	(i)GCBaseWindow *pBaseWindow;	:移動するオブジェクトへのポインタ
 *
 *	<return>		:	FALSE	:指定のオブジェクトがない
 *						TRUE	:移動成功
 *
 *	<Explanation>	:	GCBaseWindowListのリストの指定のオブジェクト
 *						をリストの先頭に移動する。
 *
 *	<exception>		:	pBaseWindowがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCBaseWindowList::MoveFirst( GCBaseWindow *pBaseWindow )
{
#ifdef CHECK_PARAMETER
	if (pBaseWindow == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	return MoveListFirstGBWList( &m_gbwlObjects,pBaseWindow );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	最終へ移動
 *
 *	<parameter>		:	(i)GCBaseWindow *pBaseWindow;	:移動するオブジェクトへのポインタ
 *
 *	<return>		:	FALSE	:指定のオブジェクトがない
 *						TRUE	:移動成功
 *
 *	<Explanation>	:	GCBaseWindowListのリストの指定のオブジェクト
 *						をリストの最終に移動する。
 *
 *	<exception>		:	pBaseWindowがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCBaseWindowList::MoveLast( GCBaseWindow *pBaseWindow )
{
#ifdef CHECK_PARAMETER
	if (pBaseWindow == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	return MoveListLastGBWList( &m_gbwlObjects,pBaseWindow );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	先頭オブジェクト取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	NULL	:オブジェクトがない
 *						NULL以外:先頭のオブジェクトへのポインタ
 *
 *	<Explanation>	:	GCBaseWindowListのリストの先頭にあるオブジェクト
 *						を取得する。
 */
GCBaseWindow* GCBaseWindowList::GetFirst()
{
	return (GCBaseWindow*)GetListFirstGBWList( &m_gbwlObjects );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	最終オブジェクト取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	NULL	:オブジェクトがない
 *						NULL以外:最終のオブジェクトへのポインタ
 *
 *	<Explanation>	:	GCBaseWindowListのリストの最終にあるオブジェクト
 *						を取得する。
 */
GCBaseWindow* GCBaseWindowList::GetLast()
{
	return (GCBaseWindow*)GetListLastGBWList( &m_gbwlObjects );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	オブジェクトの検索
 *
 *	<parameter>		:	GCBaseWindow *pBaseWindow;	:検索するオブジェクトへのポインタ
 *
 *	<return>		:	FALSE	:なし
 *						TRUE	:あり
 *
 *	<Explanation>	:	GCBaseWindowListのリストに指定のオブジェクトがあるか
 *						を検索する。
 *
 *	<exception>		:	pBaseWindowがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCBaseWindowList::FindListItem( GCBaseWindow *pBaseWindow )
{
#ifdef CHECK_PARAMETER
	if (pBaseWindow == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	return FindListItemGBWList( &m_gbwlObjects, pBaseWindow );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	検索位置を先頭に移動
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE	:移動失敗
 *						TRUE	:移動成功
 *
 *	<Explanation>	:	GCBaseWindowListのリストの先頭に検索位置を移動する。
 */
short GCBaseWindowList::FindFirstItem()
{
	if( (m_pvItemPosition = FindFirstGBWList( &m_gbwlObjects )) == NULL )
		return FALSE;
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	検索位置のオブジェクトを取得し検索位置を次に移動
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE	:移動失敗
 *						TRUE	:移動成功
 *
 *	<Explanation>	:	GCBaseWindowListのリストの検索位置のオブジェクトを
 *						取得し検索位置を次に移動する。
 *
 *	<exception>		:	pBaseWindowがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCBaseWindowList::FindNextItem( GCBaseWindow **pBaseWindow )
{
#ifdef CHECK_PARAMETER
	if (pBaseWindow == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	if( (m_pvItemPosition = FindNextGBWList( &m_gbwlObjects, m_pvItemPosition, pBaseWindow ) ) == NULL )
		return FALSE;
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	検索位置を最終に移動
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE	:移動失敗
 *						TRUE	:移動成功
 *
 *	<Explanation>	:	GCBaseWindowListのリストの最終に検索位置を移動する。
 */
short GCBaseWindowList::FindLastItem( )
{
	if( (m_pvItemPosition = FindLastGBWList( &m_gbwlObjects )) == NULL )
		return FALSE;
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	検索位置のオブジェクトを取得し検索位置を前に移動
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE	:移動失敗
 *						TRUE	:移動成功
 *
 *	<Explanation>	:	GCBaseWindowListのリストの検索位置のオブジェクトを
 *						取得し検索位置を前に移動する。
 *
 *	<exception>		:	pBaseWindowがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCBaseWindowList::FindPrevItem( GCBaseWindow **pBaseWindow )
{
#ifdef CHECK_PARAMETER
	if (pBaseWindow == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	if( (m_pvItemPosition = FindPrevGBWList( &m_gbwlObjects, m_pvItemPosition, pBaseWindow ) ) == NULL)
		return FALSE;
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	リストアイテム数取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	リストのアイテム数
 *
 *	<Explanation>	:	GCBaseWindowListのリストに登録されているアイテムの
 *						数を取得する。
 */
long GCBaseWindowList::Count()
{
	return CountGBWList( &m_gbwlObjects );
}

void GCBaseWindowList::SetItemPosition( void *pvItemPosition )
{
	m_pvItemPosition = pvItemPosition;
}

void* GCBaseWindowList::GetItemPosition()
{
	return m_pvItemPosition;
}
/* リストのアイテム数を取得 */
short GCBaseWindowList::Insert( long lIndex, GCBaseWindow *pBaseWindow )
{
	return InsertGBWList( &m_gbwlObjects, lIndex, pBaseWindow );
}
