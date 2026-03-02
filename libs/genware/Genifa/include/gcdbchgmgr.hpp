#ifndef _GCDBCHGMGR_HPP_
#define _GCDBCHGMGR_HPP_
#include "genifa.h"
#include "gwin.h"
#include "gcbasewindow.hpp"

/*	GUI DataBase Change Managerクラス	*/
class GCDBChgMgr{
public:
	GCDBChgMgr();			/* コンストラクタ	*/
	virtual ~GCDBChgMgr();	/* デストラクタ		*/
	
	virtual short IsChangeData( unsigned short usGDBID );	/* 更新有無の確認			*/
	
	
#ifdef GMULTITASK
	virtual void SetObserver( GCBaseWindow *pObserver, short nLogicalTaskID );
															/* Observerオブジェクト設定	*/
#else	/* GMULTITASK */
	virtual void SetObserver( GCBaseWindow *pObserver );	/* Observerオブジェクト設定	*/
#endif	/* GMULTITASK */
	
	virtual void UpdateProc();								/* 変更フラグ更新処理		*/
	
	/* GUIデータベースからのコールバック */
	virtual short OnNotifyInitDB( unsigned short usGDBNum );	/* DB初期化時のコールバック */
	virtual short OnNotifyWriteDB( unsigned short usGDBID );	/* DB書込み時のコールバック */
	virtual void OnNotifyReqUpdateDB();							/* DB更新要求時のコールバック */
	
	/* new/delete */
#ifdef ENABLE_EXCEPTION
	void* operator new( size_t stAllocateBlock  ) throw();
#else
	void* operator new( size_t stAllocateBlock  );
#endif
	void operator delete( void *pvMem ); 
	
protected:
	unsigned short m_usType;				/* 種類										*/
	
	GCBaseWindow *m_pObserver;				/* Observerオブジェクト						*/
	
	unsigned char *m_pIsChgFlags;			/*	更新確認フラグ配列の先頭アドレス			*/
	unsigned char *m_pWriteFlags;			/*	書込フラグ配列の先頭アドレス				*/
	unsigned long m_ulFlagSize;				/* 更新確認フラグ/書込フラグ配列のメモリサイズ	*/

#ifdef GMULTITASK
	short m_nLogicalTaskID;					/* Observerオブジェクトが属するタスクID		*/
#endif	/* GMULTITASK */

};

#endif /* _GCDBCHGMGR_HPP_ */
