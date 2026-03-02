#ifndef _GCSTRINGLIST_HPP_
#define _GCSTRINGLIST_HPP_
#include "gbdlist.h"
#include "genifa.h"

#ifdef __cplusplus
extern "C" {
#endif

/* GBaseWindow*を要素とするコンテナ */
//InterfaceList( GStrList,char )
InterfaceList( GStrList,GTCHAR )

class GCStringList
{
public:
	GCStringList();
	virtual ~GCStringList();

	/* 初期化 */
	virtual void Init();
	/* 追加 */
	//virtual short Add( char* pszString );
	virtual short Add( GTCHAR* pszString );
	/* 挿入 */
	//virtual short Insert( long lIndex, char* pszString );
	virtual short Insert( long lIndex, GTCHAR* pszString );
	/* 削除 */
	virtual short RemoveAt( long lIndex );
	/* 全削除 */
	virtual void  Clear();
	/* 参照 */
	//virtual short GetAt( long lIndex, char **pszString );
	virtual short GetAt( long lIndex, GTCHAR **pszString );
	/* カウント */
	virtual long Count();

private:
	GStrList m_slObjects;
	void *m_pvItemPosition;
};

#ifdef __cplusplus
};
#endif

#endif /* _GCSTRINGLIST_HPP_ */
