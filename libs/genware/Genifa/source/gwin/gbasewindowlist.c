#include "gbasewindowlist.h"

/* GBaseWindowを要素とするコンテナの実装 */
ImplementList( GBWList,GBaseWindow )

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	初期化
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCBaseWindowListの初期化を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void InitGBaseWindowList( GBaseWindowList* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	InitGBWList( &pSelf->gbwlObjects );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	追加
 *
 *	<parameter>		:	(i)GCBaseWindow *pBaseWindow;	:追加するオブジェクトへのポインタ
 *
 *	<return>		:	FALSE:	追加失敗
 *						TRUE:	追加成功
 *
 *	<description>	:	GCBaseWindowListに追加を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pBaseWindowがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short AddGBaseWindowList( GBaseWindowList* pSelf, GBaseWindow *pBaseWindow )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pBaseWindow == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return AddGBWList( &pSelf->gbwlObjects,pBaseWindow );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	全削除
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCBaseWindowListのリストを全削除する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void ClearGBaseWindowList( GBaseWindowList* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	ClearGBWList( &pSelf->gbwlObjects );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	削除
 *
 *	<parameter>		:	(i)GCBaseWindow *pBaseWindow;	:削除するオブジェクトへのポインタ
 *
 *	<return>		:	FALSE:	削除失敗
 *						TRUE:	削除成功
 *
 *	<description>	:	GCBaseWindowListのリストから指定のオブジェクト
 *						を削除する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pBaseWindowがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short RemoveGBaseWindowList( GBaseWindowList* pSelf, GBaseWindow *pBaseWindow )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pBaseWindow == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return RemoveGBWList( &pSelf->gbwlObjects,pBaseWindow );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	先頭へ移動
 *
 *	<parameter>		:	(i)GCBaseWindow *pBaseWindow;	:移動するオブジェクトへのポインタ
 *
 *	<return>		:	FALSE	:指定のオブジェクトがない
 *						TRUE	:移動成功
 *
 *	<description>	:	GCBaseWindowListのリストの指定のオブジェクト
 *						をリストの先頭に移動する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pBaseWindowがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short MoveFirstGBaseWindowList( GBaseWindowList* pSelf, GBaseWindow *pBaseWindow )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pBaseWindow == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return MoveListFirstGBWList( &pSelf->gbwlObjects,pBaseWindow );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	最終へ移動
 *
 *	<parameter>		:	(i)GCBaseWindow *pBaseWindow;	:移動するオブジェクトへのポインタ
 *
 *	<return>		:	FALSE	:指定のオブジェクトがない
 *						TRUE	:移動成功
 *
 *	<description>	:	GCBaseWindowListのリストの指定のオブジェクト
 *						をリストの最終に移動する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pBaseWindowがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short MoveLastGBaseWindowList( GBaseWindowList* pSelf, GBaseWindow *pBaseWindow )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pBaseWindow == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return MoveListLastGBWList( &pSelf->gbwlObjects,pBaseWindow );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	先頭オブジェクト取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	NULL	:オブジェクトがない
 *						NULL以外:先頭のオブジェクトへのポインタ
 *
 *	<description>	:	GCBaseWindowListのリストの先頭にあるオブジェクト
 *						を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GBaseWindow* GetFirstGBaseWindowList( GBaseWindowList* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return (GBaseWindow*)GetListFirstGBWList( &pSelf->gbwlObjects );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	最終オブジェクト取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	NULL	:オブジェクトがない
 *						NULL以外:最終のオブジェクトへのポインタ
 *
 *	<description>	:	GCBaseWindowListのリストの最終にあるオブジェクト
 *						を取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GBaseWindow* GetLastGBaseWindowList( GBaseWindowList* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return (GBaseWindow*)GetListLastGBWList( &pSelf->gbwlObjects );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	オブジェクトの検索
 *
 *	<parameter>		:	GCBaseWindow *pBaseWindow;	:検索するオブジェクトへのポインタ
 *
 *	<return>		:	FALSE	:なし
 *						TRUE	:あり
 *
 *	<description>	:	GCBaseWindowListのリストに指定のオブジェクトがあるか
 *						を検索する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pBaseWindowがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short FindListItemGBaseWindowList( GBaseWindowList* pSelf, GBaseWindow *pBaseWindow )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pBaseWindow == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return FindListItemGBWList( &pSelf->gbwlObjects, pBaseWindow );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	検索位置を先頭に移動
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE	:移動失敗
 *						TRUE	:移動成功
 *
 *	<description>	:	GCBaseWindowListのリストの先頭に検索位置を移動する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
void* FindFirstItemGBaseWindowList( GBaseWindowList* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return FindFirstGBWList( &pSelf->gbwlObjects );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	検索位置のオブジェクトを取得し検索位置を次に移動
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE	:移動失敗
 *						TRUE	:移動成功
 *
 *	<description>	:	GCBaseWindowListのリストの検索位置のオブジェクトを
 *						取得し検索位置を次に移動する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pvListItemがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pBaseWindowがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
void* FindNextItemGBaseWindowList( GBaseWindowList* pSelf, void* pvListItem, GBaseWindow **pBaseWindow )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pvListItem == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pBaseWindow == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return FindNextGBWList( &pSelf->gbwlObjects, pvListItem, pBaseWindow );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	検索位置を最終に移動
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE	:移動失敗
 *						TRUE	:移動成功
 *
 *	<description>	:	GCBaseWindowListのリストの最終に検索位置を移動する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
void* FindLastItemGBaseWindowList( GBaseWindowList* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return FindLastGBWList( &pSelf->gbwlObjects );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	検索位置のオブジェクトを取得し検索位置を前に移動
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE	:移動失敗
 *						TRUE	:移動成功
 *
 *	<description>	:	GCBaseWindowListのリストの検索位置のオブジェクトを
 *						取得し検索位置を前に移動する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pvListItemがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pBaseWindowがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
void* FindPrevItemGBaseWindowList(  GBaseWindowList* pSelf, void* pvListItem, GBaseWindow **pBaseWindow )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pvListItem == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pBaseWindow == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return FindPrevGBWList( &pSelf->gbwlObjects, pvListItem, pBaseWindow );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	削除
 *
 *	<parameter>		:	(i)GCBaseWindow *pBaseWindow;	:削除するオブジェクトへのポインタ
 *
 *	<return>		:	FALSE:	削除失敗
 *						TRUE:	削除成功
 *
 *	<description>	:	GCBaseWindowListのリストから指定のオブジェクト
 *						を削除する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long CountGBaseWindowList( GBaseWindowList *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return CountGBWList( &pSelf->gbwlObjects );
}
short InsertGBaseWindowList( GBaseWindowList* pSelf,long lIndex,GBaseWindow *pBaseWindow )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return InsertGBWList( &pSelf->gbwlObjects, lIndex, pBaseWindow );
}
