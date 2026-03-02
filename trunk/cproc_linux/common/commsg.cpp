/** @file
	@brief メッセージによるプロセス間通信クラス・実装部
*/
#include "CprocCommonInclude.h"

#include <commsg.h>
#include "CNSCommon.h"

/**
外部変数定義
*/
MSG_MBOX_ID    ComMsgFinsProc::mboxID[10];  ///< メールボックスID


/**
	@brief コンストラクタ
*/
ComMsgFinsProc::ComMsgFinsProc( void )
{
	//msg_init 
	error_code err = ComMboxInit( );
	CFINSCMD_DEBUG_PRINT("msg init error=%x\n", err);
}

/**
	@brief msg_init関数
	@return エラーコード
*/
error_code  ComMsgFinsProc::ComMboxInit( void )
{

	return msg_init();

}

/**
	@brief 通信開始準備関数
	メールボックスをオープンする。メールボックスが存在しなければ作成する
	@param nameno [in] メールボックスの名前
	@param bufsize [in] 通信に使用するメッセージ構造体のサイズ
	@return エラーコード
*/
error_code ComMsgFinsProc::ComStartMsg(
		int nameno,  //メールボックスの名前
		size_t      bufsize    //通信に使用するメッセージ構造体のサイズ
	)
{
	error_code   erno;
	//既に作成している場合は作成しない。
	if( mboxID[nameno] != 0 ){
		return SUCCESS;
	}
	//メールボックス作成(create)
	erno =  msg_create_mbox(&mboxID[nameno], MailBoxName[nameno], MAX_MSG_CNT, bufsize, (u_int32)0);
	printf("error=%x\n",erno);
	//エラーだった場合はオープン
	if( erno != SUCCESS && erno != 0x10000){
		erno = msg_open_mbox(&mboxID[nameno], MailBoxName[nameno], &bufsize );
	}
	return erno;
}

/**
	@brief メッセージ受信関数
	@param nameno [in] メールボックスID
	@param msg [out] 受信メッセージ
	@return エラーコード
*/
error_code  ComMsgFinsProc::ComRecvMsg(int nameno,  void* msg )
{
	return msg_read( mboxID[nameno], msg, MSG_TYPE_ANY, MSG_BLOCK );
}

/**
	@brief メッセージ受信関数
	@param nameno [in] メールボックスID
	@param msg [out] 受信メッセージ
	@param type [in] メッセージ受信時方法（待ち・ポーリング）
	@return エラーコード
*/
error_code  ComMsgFinsProc::ComRecvMsg(int nameno, void* msg, MSG_BLOCK_TYPE type )
{
	return msg_read( mboxID[nameno], msg, MSG_TYPE_ANY, type );
}

/**
	@brief メッセージ送信関数
	@param nameno [in] メールボックスID
	@param msg 送信メッセージ
	@return エラーコード
*/
error_code  ComMsgFinsProc::ComSendMsg(int nameno, void* msg )
{
	return msg_write( mboxID[nameno], msg, MSG_NOBLOCK, MSG_AT_TAIL );
}

/**
	@brief メッセージ送信関数
	@param nameno [in] メールボックスID
	@param msg 送信メッセージ
	@param メッセージのキューイング位置（キューの先頭に入れるか通常キューイングか）
	@return エラーコード
*/
error_code  ComMsgFinsProc::ComSendMsg(int nameno, void* msg, MSG_PLACEMENT placement )
{
	return msg_write( mboxID[nameno], msg, MSG_NOBLOCK, placement );
}


/**
	@brief メールボックスクローズ関数
	@return エラーコード
*/
error_code  ComMsgFinsProc::ComEndMsg( int nameno )
{
	error_code  code;
	if( mboxID[nameno] != 0 ){
		code = msg_close_mbox(mboxID[nameno]);
		mboxID[nameno] = 0;
	}
	return code;
}

/**
	@brief デストラクタ
*/
ComMsgFinsProc::~ComMsgFinsProc( )
{
#if 0
	for( int i = 0; i < 10; i++ )
	{
		ComEndMsg(i);
	}
#endif
	return;
}
