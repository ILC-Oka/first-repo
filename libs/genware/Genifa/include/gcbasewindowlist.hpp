#ifndef _GCBASEWINDOWLIST_HPP_
#define _GCBASEWINDOWLIST_HPP_
#include "gbdlist.h"
#include "gcbasewindow.hpp"

#ifdef __cplusplus
extern "C" {
#endif

/* GBaseWindow*を要素とするコンテナ */
InterfaceList( GBWList,GCBaseWindow )

class GCBaseWindowList
{
public:
	GCBaseWindowList();
	virtual ~GCBaseWindowList();

	/* 初期化 */
	virtual void Init();
	/* 追加 */
	virtual short Add( GCBaseWindow *pgbwBaseWindow );
	/* 削除 */
	virtual short Remove( GCBaseWindow *pgbwBaseWindow );
	/* 全削除 */
	virtual void  Clear();
	/* 先頭へ移動 */
	virtual short MoveFirst( GCBaseWindow *pgbwBaseWindow );
	/* 最終へ移動 */
	virtual short MoveLast( GCBaseWindow *pgbwBaseWindow );
	/* リストの先頭を取得 */
	virtual GCBaseWindow* GetFirst();
	/* リストの最終を取得 */
	virtual GCBaseWindow* GetLast();
	/* リストアイテムを検索 */
	virtual short FindListItem( GCBaseWindow *pBaseWindow );
	/* リストの先頭を検索 */
	virtual short FindFirstItem();
	/* リストの次のアイテムを検索 */
	virtual short FindNextItem( GCBaseWindow **pgbwBaseWindow );
	/* リストの終端を検索 */
	virtual short FindLastItem();
	/* リストの前のアイテムを検索 */
	virtual short FindPrevItem( GCBaseWindow **pgbwBaseWindow );
	/* リストのアイテム数を取得 */
	virtual long Count();
	/* リストのアイテム数を取得 */
	virtual short Insert( long lIndex, GCBaseWindow *pBaseWindow );

	void SetItemPosition( void *pvItemPosition );
	void* GetItemPosition();

private:
	GBWList m_gbwlObjects;
	void *m_pvItemPosition;

};

#ifdef __cplusplus
};
#endif

#endif /* _GCBASEWINDOWLIST_HPP_ */
