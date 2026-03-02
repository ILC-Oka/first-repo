//----------------------------------------------------
//  Copyright (C) 2007 by OMRON Corporation
//	All Rights Reserved.
//----------------------------------------------------

#ifndef __TAGLISTDATAMODE_H
#define __TAGLISTDATAMODE_H

#ifdef _OS9000
#include <semaphore.h>
#endif
#include <semaphore.h>
#include <errno.h>
#include "TagListCommon.h"
#include "runv3commoninclude.h"

class CTagListDataMod
{
public:
	CTagListDataMod();
	~CTagListDataMod();

	
	int	EnumHost( unsigned char *hostList );
	int GetHostNum();

	//ブロック位置からキー番号を取得
	int GetPosToKey( int nHostNo, DWORD nPos, DWORD &dwKey );

	//タグ解決を行う次のホストを検索する。
	int SearchTagCheckNextHost( int nHostNo, bool bLoopFlg, bool bSignalErrFlag );

protected:	
	//TagListのデータモジュールに接続処理
	void LinkTagList();

	//TagListの終了処理();
	void FinalizeTagList();	
	
	//ホストの検索
	bool SearchHost( int nHostNo, TagListBodyHead* &hostHead, int &nHostPos );

	
	//Keyによる検索
	bool SearchOffset( TagListBodyHead* pHostHead, DWORD key, int nSerchMode, DWORD* &offset, int &nDataType, DWORD &dwArrayElementNum );
	bool SearchOffsetByKey(DWORD key, int nTagNum, DWORD* &offset, int &nDataType, DWORD &dwArrayElementNum );
	bool SearchOffsetByPos(DWORD nPos, int nTagNum, DWORD* &offset, int &nDataType, DWORD &dwArrayElementNum );
	TagListBodyItem* SearchBodyItemByKey(int nHostNo, DWORD key );
	//指定したホスト、キーからファイルの位置を取得する。
	int FindTagForFilePos( int nHostNo, DWORD key, int nSerchMode, int &nDataType, DWORD &dwArrayElementNum );
	TagListBodyItem* getPtrItem( int nPos );
protected:
	TagListHead		*m_pTagListHead;	///< データモジュールの位置
	char			*m_pTagList;		///< データモジュールの位置

	TagListBodyHead*	m_pHostIndex;		///< TagListBodyHeadを格納するブロック
	int					m_nSerchHostNo;		///< 検索しているホスト番号
	int					m_nSerchHostPos;	///< 検索したホストのブロック番号

	TagListBodyItem* 	m_pIndexes;			///< TagListの検索Indexテーブル
	char*				m_pContents;
};


static semaphore tagListsem;

class TagSema{
public:
	///コンストラクタ
	///@param _sem [in] 制御するセマフォ変数
	TagSema(semaphore& _sem) : sem(_sem){
		error_code err;
		_os_sema_init(&sem);
		///シグナルを受信した場合はセマフォの取得をやりなおす
		do {
			err =_os_sema_p(&sem);
		} while(EOS_BSIG == err);
	}
	///デストラクタ
	~TagSema(){
		if (0 != _os_sema_v(&sem)){
		}
	}
private:
	semaphore& sem;
};


//アドレスタグ変換テーブルデータモジュール名（仮）
#define PANEL_RUN_TAGLIST_DATA_NAME 		"RUN_TAGLIST"
#define PANEL_RUN_TAGLISTHEADS_DATA_NAME 	"RUN_TAGLISTHEADS"

void* LinkData2PanelRunTagList( int maxsize, int* lpmode );
void UnLinkData2PanelRunTagList();
void* LinkData2PanelRunTagListHeads( int* lpmode );
void UnLinkData2PanelRunTagListHeads();

#endif
