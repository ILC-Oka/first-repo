//----------------------------------------------------
//  Copyright (C) 2007 by OMRON Corporation
//	All Rights Reserved.
//----------------------------------------------------

/**
 * @file TagListRead.h
 */

#ifndef __TAGLISTREAD_H
#define __TAGLISTREAD_H

#include "TagListDataMod.h"

#ifdef _OS9000
#ifndef WCHAR
typedef unsigned short WCHAR;
#endif
#endif

class CTagListRead : public CTagListDataMod
{
public:
	CTagListRead();
	~CTagListRead();

	//プロジェクトのTagListをメモリにロードする。
	bool LoadTagList();
	
	//タグリストの初期化（ホストごと)
	int	 RewriteTagList( int nHostNo );

	int FindTag( int nHostNo, DWORD key, DWORD listNo, WCHAR *wctagName, int nTagNameSize, bool arrayFlag );
	int FindTag( int nHostNo, DWORD key, DWORD listNo, char *tagName, int nTagNameSize, bool arrayFlag );

public:
	//UnitTest
	bool UnitTestFindTagForFile( int nHostListNo );
	
protected:
	int ReadTagListFromFile( FILE* pFile, long offset);
	int FindTag( int nHostNo, DWORD key, char *tagName, int &nDataType, DWORD &dwArrayElementNum );

	///ファイルの指定した場所からTagListをメモリにロードする。
	int ReadTagListHead( FILE* pFile );
	int ReadTagListFromFile( FILE* pFil );
	int	ReadTagListBodyHeadAndItem( FILE* pFile, char *_pTagList, long size );
	int	ReadTagListBodyContents( FILE* pFile, char *_pTagList, long size );
};

#endif
