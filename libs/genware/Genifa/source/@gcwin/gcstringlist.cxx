#include "gcstringlist.hpp"

/* GBaseWindowを要素とするコンテナの実装 */
//ImplementList( GStrList,char )
ImplementList( GStrList,GTCHAR )

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	コンストラクタ。
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<Explanation>	:	GCStringListコンストラクタ。
 *						リストの初期化を行う。
 */
GCStringList::GCStringList()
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
 *	<Explanation>	:	GCStringListデストラクタ
 *						リストのクリアを行う。
 */
GCStringList::~GCStringList()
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
 *	<Explanation>	:	GGCStringListの初期化を行う。
 */
void GCStringList::Init()
{
	InitGStrList( &m_slObjects );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	追加
 *
 *	<parameter>		:	(i)char *pszString;	:追加するオブジェクトへのポインタ
 *
 *	<return>		:	FALSE:	追加失敗
 *						TRUE:	追加成功
 *
 *	<Explanation>	:	GCStringListに追加を行う。
 *
 *	<exception>		:	pszStringがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
//short GCStringList::Add( char *pszString )
short GCStringList::Add( GTCHAR *pszString )
{
#ifdef CHECK_PARAMETER
	if (pszString == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	return AddGStrList( &m_slObjects,pszString );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	挿入
 *
 *	<parameter>		:	(i)long	lIndex;		:挿入位置
 *						(i)char *pszString;	:追加するオブジェクトへのポインタ
 *
 *	<return>		:	FALSE:	追加失敗
 *						TRUE:	追加成功
 *
 *	<Explanation>	:	GCStringListに追加を行う。
 *
 *	<exception>		:	pszStringがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
//short GCStringList::Insert( long lIndex, char *pszString )
short GCStringList::Insert( long lIndex, GTCHAR *pszString )
{
#ifdef CHECK_PARAMETER
	if (pszString == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	return InsertGStrList( &m_slObjects,lIndex,pszString );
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
 *	<Explanation>	:	GCStringListのリストを全削除する。
 */
void GCStringList::Clear()
{
	ClearGStrList( &m_slObjects );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	削除
 *
 *	<parameter>		:	(i)long lIndex;	:削除するオブジェクトのインデックス
 *
 *	<return>		:	なし
 *
 *	<Explanation>	:	GCStringListのリストから指定のオブジェクト
 *						を削除する。
 */
short GCStringList::RemoveAt( long lIndex )
{
	return RemoveAtGStrList( &m_slObjects,lIndex );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	取得
 *
 *	<parameter>		:	(i)long lIndex;			:取得オブジェクトの位置
 *						(o)char **ppszString;	:取得オブジェクトへのポインタ
 *
 *	<return>		:	FALSE:	削除失敗
 *						TRUE:	削除成功
 *
 *	<Explanation>	:	GCStringListのリストから指定の位置にある
 *						オブジェクトを取得する。
 *
 *	<exception>		:	ppszStringがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
//short GCStringList::GetAt( long lIndex, char** ppszString )
short GCStringList::GetAt( long lIndex, GTCHAR** ppszString )
{
#ifdef CHECK_PARAMETER
	if (ppszString == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	return GetAtGStrList( &m_slObjects,lIndex,ppszString );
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
 *	<Explanation>	:	GCStringListのリストに登録されているアイテムの
 *						数を取得する。
 */
long GCStringList::Count()
{
	return CountGStrList( &m_slObjects );
}
