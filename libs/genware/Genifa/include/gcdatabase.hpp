#ifndef _GCDATABASE_HPP_
#define _GCDATABASE_HPP_
#include "genifa.h"
#include "gwin.h"
#include "gwdb.h"
#include "gcbasewindow.hpp"
#include "gcdbchgmgr.hpp"
#ifdef GMULTITASK
#include "gbdlistms.h"
#else	/* GMULTITASK */
#include "gbdlist.h"
#endif	/* GMULTITASK */

/* ChangeManagerへの参照を要素とするコンテナ */
#ifdef GMULTITASK
InterfaceList_MS( GCDBCMList,GCDBChgMgr* )
#else	/* GMULTITASK */
InterfaceList( GCDBCMList,GCDBChgMgr* )
#endif	/* GMULTITASK */

/*	GUI DataBase クラス	*/
class GCDataBase{
public:
	GCDataBase();			/* コンストラクタ	*/
	virtual ~GCDataBase();	/* デストラクタ		*/
	
	/* データ読出し/書込み（外部タスク/スレッドへの公開可	排他制御あり） */
	short ReadData( unsigned short usGDBID, void *pData, unsigned long ulSize );					/* データ読出し */
	short WriteData( unsigned short usGDBID, void *pData, unsigned long ulSize, short fNotify );	/* データ書込み */
	
	/* 更新要求 */
	void RequestUpdate( void );
	
	/* 初期化/終了処理	*/
	short Init( const GDBObject *pDBObject, unsigned short usGDBNum  );
												/* 初期化			*/
	void Quit();								/* 終了				*/
	
	unsigned short GetDBNum();					/* データベースの要素数取得	*/

	/* new/delete */
#ifdef ENABLE_EXCEPTION
	void* operator new( size_t stAllocateBlock  ) throw();
#else
	void* operator new( size_t stAllocateBlock  );
#endif
	void operator delete( void *pvMem );
	
	/* ChangeManagerの追加/削除 */
	void AddChgMgr( GCDBChgMgr* pChgMgr );		/* 追加 */
	void RemoveChgMgr( GCDBChgMgr* pChgMgr );	/* 削除 */
	
	
	
protected:
	unsigned short m_usType;				/* 種類										*/
	
	const GDBObject *m_pGDBObjs;			/*	GUI DataBase Object配列の先頭アドレス	*/
	unsigned short m_usGDBNum; 				/*	GUI DataBase Object配列の要素数(初期化前：0)	*/
	
	GCDBCMList m_gblChgMgr;					/*	ChangeManagerのリスト					*/


};

#endif

