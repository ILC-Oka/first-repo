/** @file
	@brief メッセージによるプロセス間通信クラス・宣言部
*/

#ifndef ___COMMSG_H___
#define ___COMMSG_H___

#include "mes_common.h"

/**
定数定義
*/
const char MailBoxName[][20]={"ToRun","ToFins","ToComS"};	///< メールボックス名
const int  MAX_MSG_CNT = 300;			///< メールボックスにキューできるメッセージ数

/** @file
	@brief メッセージによるプロセス間通信クラス
*/

class  ComMsgFinsProc{
private:
	static MSG_MBOX_ID    mboxID[10];	///< メールボックスID
	size_t        msg_size;	 ///< 通信に使用するメッセージ構造体のサイズ
	error_code  ComMboxInit( void );  ///< メールボックス初期化関数
public:
	ComMsgFinsProc( void );
	~ComMsgFinsProc( );
	static error_code ComStartMsg( int mbox_no, size_t bufsize );
	error_code ComRecvMsg( int mbox_no, void* msg );
	error_code ComRecvMsg(int nameno, void* msg, MSG_BLOCK_TYPE type );
	error_code ComSendMsg( int mbox_no, void* msg );
	error_code ComSendMsg(int nameno, void* msg, MSG_PLACEMENT placement );
	static error_code ComEndMsg( int mbox_no );
};


#endif  /* ___COMMSG_H___ */
