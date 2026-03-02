#ifdef WIN32
#include <windows.h>
#endif

#include "gevent.h"
#include "gprivate.h"

#ifndef GMULTITASK

/* #define __EVENT_DEBUG__ */

/* typedef struct GSystemEvent{ */
/* 	char cEvent; */
/* 	GEventMessage gemEvent; */
/* }GSystemEvent; */

static GSystemEvent gemSystem[MAX_EVENT_MESSAGE];
static short nRead;
static short nWrite;
static GSystemTime gstLastTime;

/*
*
*   <histroy>:  1.00          関数作成	
*
*	<summary>:	イベントシステム初期化
*
*	<parameter>:	なし
*
*	<return>:	FALSE:	初期化失敗
*				TRUE:	初期化成功
*
*	<description>:	イベントシステムの初期化を行う。
*
*	<in/out>:		in:
*						GPIInitEvent()の戻り値
*
*						GPIInitTimer()の戻り値
*
*					out:
*						戻り値
*						 FALSE:
*						 TRUE:
*						  FALSEの条件以外
*
*						外部変数:
*						 nRead:イベントリスト読出位置
*						  0を格納
*
*						 nWrite:イベントリスト書込位置
*						  0を格納
*						
*						 gemSystem:イベントリスト
*						  MAX_EVENT_MESSAGE個分0で初期化
*						
*						 gstLastTime:
*						  GPIGetSystemTimeで取得したシステム時刻を格納
*/
short GEInitEvent( void )	/*  ILC 引数がない場合の宣言修正 */
{
	nRead = nWrite = 0;
	GDMZeroClear( gemSystem, sizeof(GSystemEvent) * MAX_EVENT_MESSAGE );

	if( GPIInitEvent() < 0 ){
			return FALSE;
	}

	if( GPIInitTimer() < 0 ){
		return FALSE;
	}

	if( GPIGetSystemTime( &gstLastTime ) < 0 ){
		return FALSE;
	}

	return TRUE;
}

/*
*
*   <histroy>:  1.00         関数作成	
*
*	<summary>:	イベントシステム終了処理
*
*	<parameter>:	なし
*
*	<return>:	なし
*
*	<description>:	イベントシステムの終了する。
*
*	<in/out>:		in:
*						GPIQuitEvent()の戻り値
*
*					out:
*						外部変数:
*						 nRead:イベントリスト読出位置
*						  0を格納
*
*						 nWrite:イベントリスト書込位置
*						  0を格納
*						
*						 gemSystem:イベントリスト
*						  MAX_EVENT_MESSAGE個分0で初期化
*/
void GEQuitEvent( void )	/*  ILC 引数がない場合の宣言修正 */
{
	GPIQuitTimer();

	GPIQuitEvent();

	nRead = nWrite = 0;
	GDMZeroClear( gemSystem, sizeof(GSystemEvent) * MAX_EVENT_MESSAGE );
}

/*
*
*   <histroy>:  1.00          関数作成	
*
*	<summary>:	イベント構造体定義
*
*	<parameter>:	(i)unsigned short usMessage;	: イベントメッセージ
*					(i)void *pvTarget;				: イベント配送先
*					(i)long lLParam;				: 付加情報下位
*					(i)long lUParam;				: 付加情報上位
*
*	<return>:	イベント構造体
*
*	<description>:	イベント構造体を定義する。
*
*	<in/out>		in:
*						usMessage:イベントメッセージ
*						
*						pvTarget:イベント配送先
*
*						lLParam:付加情報下位
*						
*						lUParam:付加情報上位
*
*					out:
*						戻り値:GEventMessage
* 						 GEventMessage::usMessage:引数usMessageを格納;
*						 GEventMessage::pvTarget:引数pvTargetを格納;
*						 GEventMessage::lLParam:引数lLParamを格納;
*						 GEventMessage:lUParam:引数lUParamを格納;
*/
GEventMessage GECreateEventMessage( unsigned long ulMessage, void *pvTarget, long lLParam, long lUParam )
{
	GEventMessage gemMsg={0};

	gemMsg.ulMessage      = ulMessage;
	gemMsg.nLogicalTaskID = GE_TASK_THIS;
	gemMsg.pvTarget       = pvTarget;
	gemMsg.lLParam        = lLParam;
	gemMsg.lUParam        = lUParam;

	return gemMsg;
}

/*
*
*   <histroy>:  1.00          関数作成	
*
*	<summary>:	イベント登録
*
*	<parameter>:	(i)GEventMessage gemMsg;	: イベント情報
*					(i)short fMarge;			: マージフラグ
*
*	<return>:	FALSE:	登録失敗
*				TRUE:	登録成功
*
*	<description>:	イベントを登録する。
*					マージフラグは同じイベントがあった場合に、
*					マージするかしないかを設定する。
*					fMarge
*						FALSE	･･･マージしない
*						TRUE	･･･マージする
*
*	<in/out>:		in:
*						gemMsg:イベント情報
*
*						fMarge:マージフラグ
*						 FALSE:無条件にイベントリストにgemMsgを登録する。
*						 TRUE:イベントリストからgemMsg.usMessageが指し示すイベントと同じイベントを
*						 検索し、マージする
*
*						外部変数
*						 nWrite:イベントリスト書込位置
*						 gemSystem:イベントリスト
*						  イベントを登録する必要がある場合gemSystem[nWrite]の位置にイベントを登録する。
*
*					out:
*						戻り値:
*						 FALSE:(登録失敗)
*						　fMarge==TRUEの場合でイベントリストにgemMsg.usMessageで指し示すイベントが
*						　存在した場合を除きemSystem[nWrite].cEventがTRUEの場合
*
*						 TRUE:(登録成功)
*						  fMarge==TRUEの場合、イベントリストにgemMsg.usMessageで指し示すイベントが
*						　存在した場合
*						　上記以外でemSystem[nWrite].cEventがFALSEの場合
*						　
*						nWrite:イベントリスト書込位置
*						 登録失敗時:変化無し 
*						 登録成功時:
*						  fMarge==TRUEの場合:変化無し
*						  fMarge==FALSEの場合:
*						   nWrite<MAX_EVENT_MESSAGEの場合:nWrite+=1;
*						   nWrite>=MAX_EVENT_MESSAGEの場合:nWrite=0;
*
*						gemSystem:イベントリスト
*						 登録失敗時:変化無し 
*						 登録成功時:
*						  fMarge==TRUEの場合:変化無し
*						  fMarge==FALSEの場合:
*						   gemSystem[nWrite].gemEventにgemMsgを格納
*						   gemSystem[nWrite].gemMsg.ulHTime:システム時刻下位を格納
*						   gemSystem[nWrite].gemMsg.ulHTime:システム時刻上位を格納
*/
short GESetEvent( GEventMessage gemMsg, short fMarge )
{
	int n;

	if( !GPIGetEventSemaphore( -1 ) ){
		return FALSE;
	}
	
	if( gemSystem[nWrite].cEvent == TRUE ){
		GPIReleaseEventSemaphore();	
		return FALSE;
	}

	if( fMarge == TRUE ){
		for( n = 0; n < MAX_EVENT_MESSAGE; n++ ){
			if( gemSystem[n].cEvent == TRUE && 
				gemSystem[n].gemEvent.ulMessage == gemMsg.ulMessage ){
				GPIReleaseEventSemaphore();	
				return TRUE;
			}
		}
	}

	gemSystem[nWrite].gemEvent = gemMsg;
	gemSystem[nWrite].cEvent = TRUE;

	if( ++nWrite >= MAX_EVENT_MESSAGE ) nWrite = 0;
	
	GPIOnSetEvent();

	GPIReleaseEventSemaphore();

	return TRUE;
}



/*
*
*   <histroy>:  1.00          関数作成	
*
*	<summary>:	イベント登録
*
*	<parameter>:	(i)unsigned short usMessage;	: イベントメッセージ
*					(i)void *pvTarget;				: イベント配送先
*					(i)long lLParam;				: 付加情報下位
*					(i)long lUParam;				: 付加情報上位
*					(i)short fMarge;			: マージフラグ
*
*	<return>:	FALSE:	登録失敗
*				TRUE:	登録成功
*
*	<description>:	イベントを登録する。
*					マージフラグは同じイベントがあった場合に、
*					マージするかしないかを設定する。
*					fMarge
*						FALSE	･･･マージしない
*						TRUE	･･･マージする
*
*	<in/out>:		in:
*						usMessage:イベントメッセージ
*						
*						pvTarget:イベント配送先
*
*						lLParam:付加情報下位
*						
*						lUParam:付加情報上位
*
*						fMarge:マージフラグ
*						 FALSE:無条件にイベントリストにgemMsgを登録する。
*						 TRUE:イベントリストからgemMsg.usMessageが指し示すイベントと同じイベントを
*						 検索し、マージする
*
*						外部変数
*						 nWrite:イベントリスト書込位置
*						 gemSystem:イベントリスト
*						  イベントを登録する必要がある場合gemSystem[nWrite]の位置にイベントを登録する。
*
*					out:
*						戻り値:
*						 FALSE:(登録失敗)
*						　fMarge==TRUEの場合でイベントリストにgemMsg.usMessageで指し示すイベントが
*						　存在した場合を除きemSystem[nWrite].cEventがTRUEの場合
*
*						 TRUE:(登録成功)
*						  fMarge==TRUEの場合、イベントリストにgemMsg.usMessageで指し示すイベントが
*						　存在した場合
*						　上記以外でemSystem[nWrite].cEventがFALSEの場合
*						　
*						nWrite:イベントリスト書込位置
*						 登録失敗時:変化無し 
*						 登録成功時:
*						  fMarge==TRUEの場合:変化無し
*						  fMarge==FALSEの場合:
*						   nWrite<MAX_EVENT_MESSAGEの場合:nWrite+=1;
*						   nWrite>=MAX_EVENT_MESSAGEの場合:nWrite=0;
*
*						gemSystem:イベントリスト
*						 登録失敗時:変化無し 
*						 登録成功時:
*						  fMarge==TRUEの場合:変化無し
*						  fMarge==FALSEの場合:
*						   gemSystem[nWrite].gemEventにgemMsgを格納
*						   gemSystem[nWrite].gemMsg.ulHTime:システム時刻下位を格納
*						   gemSystem[nWrite].gemMsg.ulHTime:システム時刻上位を格納
*/
short GESetEventMessage( unsigned long ulMessage, void *pvTarget, long lLParam, long lUParam, short fMarge )
{
	int n;

	GEventMessage gemMsg={0};

	gemMsg.ulMessage      = ulMessage;
	gemMsg.nLogicalTaskID = GE_TASK_THIS;
	gemMsg.pvTarget       = pvTarget;
	gemMsg.lLParam        = lLParam;
	gemMsg.lUParam        = lUParam;


	if( !GPIGetEventSemaphore( -1 ) ){
		return FALSE;
	}
	
	if( gemSystem[nWrite].cEvent == TRUE ){
		GPIReleaseEventSemaphore();	
		return FALSE;
	}

	if( fMarge == TRUE ){
		for( n = 0; n < MAX_EVENT_MESSAGE; n++ ){
			if( gemSystem[n].cEvent == TRUE && 
				gemSystem[n].gemEvent.ulMessage == gemMsg.ulMessage ){
				GPIReleaseEventSemaphore();	
				return TRUE;
			}
		}
	}

	gemSystem[nWrite].gemEvent = gemMsg;
	gemSystem[nWrite].cEvent = TRUE;

	if( ++nWrite >= MAX_EVENT_MESSAGE ) nWrite = 0;
	
	GPIOnSetEvent();

	GPIReleaseEventSemaphore();

	return TRUE;
}

/*
*
*   <histroy>:  1.00        関数作成	
*
*	<summary>:	イベント取得
*
*	<parameter>:	(i)GEventMessage *gemMsg;	: イベント情報へのポインタ
*					(i)long lTimeOut;			: タイムアウト
*
*	<return>:	FALSE:	イベントなし
*				TRUE:	イベントあり
*
*	<description>:	イベントを取得する。
*					タイムアウト時間経過するまでイベントが発生しない
*					場合は、待ち状態になる。
*	<in/out>		in:
*						gemMsg:イベント情報構造体へのポインタ
*						
*						lTimeOut:タイムアウト
*					
*					out:
*						戻り値:
*							FALSE:
*								1)イベント処理タイムアウト時
*							
*							TRUE:
* 						
*/
short GEGetEvent( GEventMessage *gemMsg, long lTimeOut )
{
	if( GPIWaitEvent( lTimeOut ) == FALSE ){
		return FALSE;
	}

	if( !GPIGetEventSemaphore( -1 ) ){
		return FALSE;
	}

	while( nRead != nWrite ){
		if( gemSystem[nRead].cEvent == TRUE ){
			break;
		}
		if( ++nRead >=  MAX_EVENT_MESSAGE ) nRead = 0;
	}

	if( nRead == nWrite && gemSystem[nRead].cEvent == FALSE ){ 
		GPIReleaseEventSemaphore();	
		return FALSE;
	}
	
	*gemMsg = gemSystem[nRead].gemEvent;
	gemSystem[nRead].cEvent = FALSE;

	if( ++nRead >=  MAX_EVENT_MESSAGE ) nRead = 0;

	GPIOnGetEvent();	

	GPIReleaseEventSemaphore();	

	return TRUE;
}

/*
*
*   <histroy>:  1.00        関数作成	
*
*	<summary>:	タイマイベントの登録を解除
*
*	<parameter>:	(i) void * pvTarget  :配送先オブジェクト
*					(i) unsigned short usTimerID　：タイマID
*
*	<return>:	なし
*
*	<description>:	指定したIDのタイマイベントの登録を解除する。
*					pvTargetにはタイマイベントをセットした
*					オブジェクトを指定する。
*	<note>:			イベントリスト内からタイマイベント(GM_TIMER)を探し出し
*					　GEventMessage::pvTarget == 引数pvTarget
*					　GEventMessage::lLParam == 引数usTimerID
*					となるものを検索し、イベントリストをクリアする。
*					イベントが見つかった場合は、GPIOnGetEvent()を呼び出す。
*/
void GEClearTimerEvent( void *pvTarget, unsigned short usTimerID )
{
	int i;

	if( !GPIGetEventSemaphore( -1 ) ){
		return;
	}

	for( i = 0; i < MAX_EVENT_MESSAGE; i++ ){
		if( gemSystem[i].cEvent == TRUE && gemSystem[i].gemEvent.ulMessage == GM_TIMER ){
			if( gemSystem[i].gemEvent.pvTarget == pvTarget && (unsigned short)(gemSystem[i].gemEvent.lLParam) == usTimerID ){
				gemSystem[i].cEvent = FALSE;
				GPIOnGetEvent();
			}
		}
	}

	GPIReleaseEventSemaphore();	
}

/*
*
*   <histroy>:  1.00        関数作成	
*
*	<summary>:	指定の配送先イベントの登録を解除
*
*	<parameter>:	(i) void * pvTarget  :配送先オブジェクト
*
*	<return>:	なし
*
*	<description>:	pvTargetで指定した配送先のイベントの登録を解除する。
*/
void GEClearTargetEvent( void *pvTarget )
{
	short nPos,nCPos;

	if( !GPIGetEventSemaphore( -1 ) ){
		return;
	}

	/*  読出し位置を初期位置として設定 */
	nCPos = nRead;
	nPos = nRead;

	while( nCPos != nWrite ){
		if( gemSystem[nCPos].cEvent == TRUE ){
			if( pvTarget == gemSystem[nCPos].gemEvent.pvTarget ){
				gemSystem[nCPos].cEvent = FALSE;
				GPIOnGetEvent();	
			}else{
				if( nCPos != nPos ){
					if( gemSystem[nPos].cEvent != FALSE ){
						/* コピー先に既にイベントがあればクリアする */
						GPIOnGetEvent();
					}
					memcpy( &gemSystem[nPos], &gemSystem[nCPos], sizeof(GSystemEvent) );
					/*  2004.09.07 mod by ILC >> */
					gemSystem[nCPos].cEvent = FALSE;
					/*  2004.09.07 mod by ILC << */
					nPos++;
					if( nPos >= MAX_EVENT_MESSAGE ){
						nPos = 0;
					}
				}else{
					nPos++;
					if( nPos >= MAX_EVENT_MESSAGE ){
						nPos = 0;
					}
				}
			}
		}
		nCPos++;
		if( nCPos >= MAX_EVENT_MESSAGE ){
			nCPos = 0;
		}
	}

	nWrite = nPos;

	GPIReleaseEventSemaphore();
}

/*
 *
 *   <histroy>:  1.00          関数作成	
 *
 *	<summary>:	イベントキュー内に指定イベントが存在するか否かを確認する。
 *
 *	<parameter>:	(i)unsigned short usMessage;	: メッセージ種別
 *
 *	<return>:	FALSE:	イベントキューに該当するイベントメッセージが存在しなかった
 *				TRUE:	イベントキューに該当するイベントメッセージが存在した
 *
 *	<description>:	引数usMessageで指定するメッセージがイベントキュー内に
 *					存在するか否かを確認する。
 *
 *	<in/out>:		in:
 *						usMessage:イベントメッセージ
 *					out:
 *						戻り値:
 *						 FALSE：イベントキューに該当するイベントメッセージが存在しなかった
 *						 TRUE：イベントキューに該当するイベントメッセージが存在した
 */
short GECheckEventEntry( unsigned long ulMessage )
{
	int iLoop;

#ifdef	CHECK_GPI_FUNCTION
	if(gftFunctionTable.fpGPIGetEventSemaphore     == NULL ||
	   gftFunctionTable.fpGPIReleaseEventSemaphore == NULL)
	{
		GABORTERROR(1, GERROR_BAD_GPI_FUNCTION);
		GDSetError(NULL, GERROR_BAD_GPI_FUNCTION);
		return FALSE;
	}
#endif/*CHECK_GPI_FUNCTION*/

	/* セマフォ取得 */
	if( !GPIGetEventSemaphore( -1 ) ){
		return FALSE;
	}

	/* イベントのチェック */
	iLoop = nRead;
	while( iLoop != nWrite ){
		if( gemSystem[iLoop].cEvent == TRUE 
		 && gemSystem[iLoop].gemEvent.ulMessage == ulMessage ){
			/* セマフォ解放 */
			GPIReleaseEventSemaphore();	
			return TRUE;
		}
		if( ++iLoop >=  MAX_EVENT_MESSAGE ) iLoop = 0;
	}

	/* セマフォ解放 */
	GPIReleaseEventSemaphore();

	return FALSE;
}

/*
 *
 *   <histroy>:  1.00          関数作成	
 *
 *	<summary>:	イベントキュー内に指定イベントが存在する場合その情報を取得する。
 *
 *	<parameter>:	(i)unsigned short usMessage;	: メッセージ種別
 *
 *	<return>:	NULL以外:	イベントキューに該当するイベントメッセージが存在した
 *				 			該当イベント情報へのポインタが返る。
 *				NULL:	イベントキューに該当するイベントメッセージが存在しなかった
 *
 *	<description>:	引数usMessageで指定するメッセージがイベントキュー内に
 *					存在した場合、そのイベントへのポインタを返す。
 *					取得したイベント情報はイベントキューより削除されない。
 *
 *	<in/out>:		in:
 *						usMessage:イベントメッセージ
 *					out:
 *						戻り値:
 *							NULL以外：イベントキューに該当するイベントメッセージが存在した
 *							          該当イベント情報へのポインタが返る。
 *							NULL:	イベントキューに該当するイベントメッセージが存在しなかった
 */
GEventMessage *GECheckTargetEvent( unsigned long ulMessage )
{
	int iLoop;

	/* セマフォ取得 */
	if( !GPIGetEventSemaphore( -1 ) ){
		return NULL;
	}

	/* イベントのチェック */
	iLoop = nRead;
	while( iLoop != nWrite ){
		if( gemSystem[iLoop].cEvent == TRUE 
		 && gemSystem[iLoop].gemEvent.ulMessage == ulMessage ){

			/* セマフォ解放 */
			GPIReleaseEventSemaphore();

			/* メッセージを返す */
			return &gemSystem[iLoop].gemEvent;
		}
		if( ++iLoop >=  MAX_EVENT_MESSAGE ) iLoop = 0;
	}

	/* セマフォ解放 */
	GPIReleaseEventSemaphore();

	return NULL;
}

/*
 *
 *   <histroy>:  1.00          関数作成	
 *
 *	<summary>:	イベントキュー内に指定イベントが存在する場合その情報を取得する。
 *
 *	<parameter>:	(i)unsigned short usMessage;	: メッセージ種別
 *
 *	<return>:	NULL以外:	イベントキューに該当するイベントメッセージが存在した
 *				 			該当イベント情報へのポインタが返る。
 *				NULL:	イベントキューに該当するイベントメッセージが存在しなかった
 *
 *	<description>:	引数usMessageで指定するメッセージがイベントキュー内に
 *					存在した場合、そのイベントへのポインタを返す。
 *					取得したイベント情報はイベントキューより削除される。
 *
 *	<in/out>:		in:
 *						usMessage:イベントメッセージ
 *					out:
 *						戻り値:
 *							NULL以外：イベントキューに該当するイベントメッセージが存在した
 *							          該当イベント情報へのポインタが返る。
 *							NULL:	イベントキューに該当するイベントメッセージが存在しなかった
 */
GEventMessage *GEGetTargetEvent( unsigned long ulMessage )
{
	int iLoop;

	/* セマフォ取得 */
	if( !GPIGetEventSemaphore( -1 ) ){
		return NULL;
	}

	/* イベントのチェック */
	iLoop = nRead;
	while( iLoop != nWrite ){
		if( gemSystem[iLoop].cEvent == TRUE 
		 && gemSystem[iLoop].gemEvent.ulMessage == ulMessage ){

			/* 該当イベントをキューから削除する */
			gemSystem[iLoop].cEvent = FALSE;

			/* GPI側イベント処理 */
			GPIOnGetEvent();

			/* セマフォ解放 */
			GPIReleaseEventSemaphore();	

			return &gemSystem[iLoop].gemEvent;
		}
		if( ++iLoop >=  MAX_EVENT_MESSAGE ) iLoop = 0;
	}

	/* セマフォ解放 */
	GPIReleaseEventSemaphore();	

	return NULL;
}


/*
 *
 *   <histroy>:  1.00          関数作成	
 *
 *	<summary>:	指定イベントのイベントキューからの削除
 *
 *	<parameter>:	(i)unsigned short usMessage;	: メッセージ種別
 *
 *	<return>:	0:		イベントキューに該当するイベントメッセージが存在しなかった。
 *				1以上:	イベントキューより削除したイベント情報数が返る。
 *
 *	<description>:	引数usMessageで指定するメッセージがイベントキュー内に
 *					存在した場合、そのイベント情報をイベントキューから削除し、
 *					削除したイベント情報の数を戻り値として返す。
 *
 *	<in/out>:		in:
 *						usMessage:イベントメッセージ
 *					out:
 *						戻り値:
 *							削除したイベント情報数
 *
 */
short GEDeleteTargetEvent( unsigned long ulMessage )
{
	int iLoop;
	short nCount = 0;

	/* セマフォ取得 */
	if( !GPIGetEventSemaphore( -1 ) ){
		return 0;
	}

	/* イベントのチェック */
	iLoop = nRead;
	while( iLoop != nWrite ){
		if( gemSystem[iLoop].cEvent == TRUE 
		 && gemSystem[iLoop].gemEvent.ulMessage == ulMessage ){

			/* 該当イベントをキューから削除する */
			gemSystem[iLoop].cEvent = FALSE;

			/* 削除したイベント数をカウント */
			nCount++;

			/* GPI側イベント処理 */
			GPIOnGetEvent();
		}
		if( ++iLoop >=  MAX_EVENT_MESSAGE ) iLoop = 0;
	}

	/* セマフォ解放 */
	GPIReleaseEventSemaphore();	

	return nCount;
}

#endif /* GMULTITASK */

