/** @file
	@brief メッセージ通信用定義：CIP通信テスト用、CIP-FINSカプセル化用
	@brief (Run⇔Cprocプロセス間通信I/F)
*/
#include "CprocCommonInclude.h"

typedef unsigned char	BYTE;
typedef unsigned long	DWORD;

#include "CprocCommTestMsg.h"
///////////////////////////////////////////////////////////////////////////
///	送信メッセージ用クラス：	CprocCommTestCmd
///	応答メッセージ用クラス：	CprocCommTestRsp

/**
	@brief CIP通信テスト送信パラメータ用クラス・定義部
*/
//コンストラクタ
CprocCommTestCmd::CprocCommTestCmd(char* bufp) : CprocInfoSegments(bufp, 3 ){
	setSegSize( 0, sizeof( CPROC_COMMTEST ) );
	setSegSize( 1, cRoutePathMaxLen );
	// 第３セグメントはレスポンスメッセージ (バイト長はinf->msgLen)
	infp = (CPROC_COMMTEST*)(ptrSegment( 0 ));
}

// パラメータ入出力
void  CprocCommTestCmd::setCmndLen( int cmndLen ){
	infp->msgLen = cmndLen;
	setSegSize( 2, cmndLen );
}
int   CprocCommTestCmd::getCmndLen(void){
	return infp->msgLen;
}
void  CprocCommTestCmd::setTimeOut( int nTimeOut ){ infp->nTimeOut = nTimeOut; }
int   CprocCommTestCmd::getTimeOut(void){ return infp->nTimeOut; }
void  CprocCommTestCmd::setSID( int nSid ){ infp->nSid = nSid; }
int   CprocCommTestCmd::getSID(void){ return infp->nSid; }

// セグメント情報の読出/書込
void  CprocCommTestCmd::setRoutePath( char* path ){ setSegment( 1, path, strlen( path )+1 ); }
char* CprocCommTestCmd::getRoutePath(void){ return ptrSegment( 1 ); }
void  CprocCommTestCmd::setCommand( char* cmd, int len ){ setSegment( 2, cmd, len ); }
char* CprocCommTestCmd::getCommand(void){ return ptrSegment( 2 ); }

// メッセージバイト長(全セグメントサイズの和)
int  CprocCommTestCmd::getSize(){ return getAllSegSize(); };




/**
	@brief CIP通信テスト受信パラメータ用クラス・定義部
*/

//コンストラクタ
CprocCommTestRsp::CprocCommTestRsp(char* bufp) : CprocInfoSegments(bufp, 2 ){
	setSegSize( 0, sizeof( CPROC_COMMTEST ) );
	setSegSize( 1, 0 );	// 第2セグメントはレスポンスメッセージを格納
	infp = (CPROC_COMMTEST*)(ptrSegment( 0 ));
}

// パラメータ入出力
void  CprocCommTestRsp::setRespLen( int respLen ){
	infp->msgLen = respLen;
	setSegSize( 1, respLen );
}
int   CprocCommTestRsp::getRespLen(void){ return infp->msgLen; }
void  CprocCommTestRsp::setSID( int nSid ){ infp->nSid = nSid; }
int   CprocCommTestRsp::getSID(void){ return infp->nSid; }

// セグメント情報の読出/書込
void  CprocCommTestRsp::setResponse( char* rsp, int len ){ setSegment( 1, rsp, len ); }
char* CprocCommTestRsp::getResponse(void){ return ptrSegment( 1 ); }

// メッセージバイト長(全セグメントサイズの和)
int  CprocCommTestRsp::getSize(){ return getAllSegSize(); };
