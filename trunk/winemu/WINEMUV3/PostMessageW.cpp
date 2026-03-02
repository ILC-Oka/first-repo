/*
// @(h) PostMessageW.C        ver 1.0 ( '99.08.16 S.Nakata )
// @(s)
//    	Intacore for OS-9対応 Window-NT エミュレート関数群
//		本関数は、Intacore for OS-9対応 Window-NT エミュレート関数に関する
//      関数群を集めたものである。
//
*/
#include "runv3commoninclude.h"
#include "MessageQueue.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#define WM_USER_PAGE	(WM_USER+0x02000000) 	//	画面切替

extern COMMON_DATA *wincmn;


#ifndef UNICODE
BOOL	PostMessageA(HWND hWnd,
				    UINT Msg,
				    WPARAM wParam,
				    LPARAM lParam)
{
	return( PostMessageW( hWnd, Msg, wParam, lParam ) );
}
#endif /* UNICODE */

/*
//
//  機能     : メッセージパラメータをパイプに書き込む
//  
//  機能説明 : 指定されたメッセージパラメータをパイプに書き込む
//
//  返り値   : 1 ： 成功 ／ 0：失敗
//  
//  備考     : 
//
*/  
BOOL	WinEmuWriteParam( HWND		hWnd,			// ｳｨﾝﾄﾞｳﾊﾝﾄﾞﾙ　00/08/13 add
						  UINT 		Msg,			// ﾒｯｾｰｼﾞ
						  WPARAM 	wParam,			// ﾊﾟﾗﾒｰﾀ1
				          LPARAM 	lParam,			// ﾊﾟﾗﾒｰﾀ2
						  int		nPos )			// ﾊﾟﾗﾒｰﾀ追加位置(0=先頭、他=最後)
{
	//return TRUE;
	FILE	*fpipe;
	size_t 	size1,size2;
	USER_DATA	user_data;
	short	nPara;
	int		i;

	user_data.hWnd 		= hWnd;
	user_data.message 	= Msg & 0xff000000;		// 00.9.7 K.Konomi
	user_data.wParam 	= wParam;
	user_data.lParam 	= lParam;
	if(wincmn->getnParaCount() >= MBOX_MAX_CNT) return FALSE;/* XXX */

	/* Sendの時は先頭にセット、Postの時は最後にセット */
	nPara = wincmn->incrementnParaCount();
	if( nPos == 0 ){
		for( i=(int)nPara ; i>0 ; i-- ){
			wincmn->copyUserBufpointer( i, i-1 );
		}
		wincmn->copyUserBufpointer( 0, &user_data);
	}else{
		wincmn->copyUserBufpointer( nPara, &user_data);
	}

	return TRUE;

}
/*
//
//  機能     : メッセージパラメータをパイプから読み出す
//  
//  機能説明 : パイプに書き込まれたメッセージパラメータから読み出す
//
//  返り値   : 1 ： 成功 ／ 0：失敗
//  
//  備考     : 
//
*/  
BOOL	WinEmuReadParam( HWND		hWnd,			// ｳｨﾝﾄﾞｳﾊﾝﾄﾞﾙ 00/08/13 add
					  	 UINT 		Msg,			// ﾒｯｾｰｼﾞ	   00/08/13 add
						 WPARAM 	*wpParam,		// ﾊﾟﾗﾒｰﾀ1
				         LPARAM 	*lpParam)		// ﾊﾟﾗﾒｰﾀ2
{
	//return TRUE;
	error_code ret;
	size_t 	size1,size2;
	USER_DATA	user_data;
	int			i,nmax,j,k,cnt,rc;
	WIN_MSG 	winmsg;

	ASSERT((wpParam != NULL) && (lpParam != NULL));

	*wpParam = 0;
	*lpParam = 0;
	if( wincmn->getnParaCount()==0 ) return FALSE;

	nmax = wincmn->getnParaCount();		// 無限ループさせないように最初に登録された分のみ探す
	for(i=0;nmax;i++) {
		memcpy( &user_data, wincmn->getpUserBuf(i),sizeof(USER_DATA));
		if ( user_data.hWnd == hWnd &&
			user_data.message == (Msg &0xff000000) ) {		// 00.9.7 K.Konomi
			*wpParam = user_data.wParam;
			*lpParam  = user_data.lParam;
			TRACE0(("@@WinEmuReadParam1 paracnt=%d,%d, "
					"hwnd=%x,msg=0x%08X, wParam=%x, lParam=%x\n",
					wincmn->getnParaCount(), i, hWnd, Msg, *wpParam, *lpParam));
			wincmn->decrementnParaCount();
			if(wincmn->getnParaCount() > 0){
				for(j=i;j<wincmn->getnParaCount();j++){
					wincmn->copyUserBufpointer( j, j+1);
				}
				if(Msg == WM_CLOSE){		// Close時にはこのWindowへの残りのメッセージは不要につき削除
					for(j=0;j<wincmn->getnParaCount();j++){
						if(wincmn->getpUserBuf(j)->hWnd == hWnd){
							TRACE0(("&&&&&&Delete "
									"message(%d) hwnd=%x msg=%x %x %x\n",
									j, hWnd, wincmn->getpUserBuf(j)->message,
									wincmn->getpUserBuf(j)->wParam,
									wincmn->getpUserBuf(j)->lParam));
							wincmn->decrementnParaCount();
							for(k=j;k<wincmn->getnParaCount();k++){
								wincmn->copyUserBufpointer( k, k+1);
							}
						}
					}
				}
			}
			return TRUE;
		} else {
			// 自分のと違うので読み飛ばす
			TRACE0(("@@@@@@@@@WinEmuReadParam2 paracnt=%d:%d, "
					"hwnd=(%x:%x) msg=0x%08X:%x, wParam=%x, lParam=%x\n",
					wincmn->getnParaCount(), i,
					user_data.hWnd, hWnd, user_data.message,
					Msg, user_data.wParam, user_data.lParam));
			nmax--;		// 00.9.25 K.Konomi 無限ループ回避
		}
	}
	TRACE0(("$$$$$$$$$$$$ not found (%d:%d)$$$$$$$$$$$$$$$\n",
			i, wincmn->getnParaCount()));

	return FALSE;

}

/*
//
//  �@�\     : ���b�Z�[�W�̃|�X�g���s�Ȃ�
//
//  �@�\���� : �w���ʃn���h���փ��b�Z�[�W���|�X�g����
//
//  �Ԃ�l   : 1 �F ���� �^ 0�F���s
//
//  ���l     :
//
*/
BOOL	PostMessageW(HWND hWnd,
				    UINT Msg,
				    WPARAM wParam,
				    LPARAM lParam)
{
	MessageQueue::MSG msg;
	msg.hWnd = hWnd;
	msg.msg  = Msg;
	msg.wParam = wParam;
	msg.lParam = lParam;
	MessageQueue::GetInstance().Post( msg );
	WinEmuWriteParam( hWnd, Msg, wParam, lParam, 1);
	return true;
}
