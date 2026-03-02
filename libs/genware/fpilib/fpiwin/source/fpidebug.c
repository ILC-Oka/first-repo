/*==============================================================================*/
/* Copyright(C) INTERNATIONAL LABORATORY CORPORATION 2007, All Rights Reserved. */
/*==============================================================================*/
#include <stdio.h>
#include "rduser.h"
#include "rdstate.h"
#include "fpidebug.h"
#include "stdio.h"
#include "rdevent.h"

#include <windows.h>
#include <process.h>

#define RD_USE_SMEM 1

#ifdef RD_USE_SMEM
#include "vla_win.h"
static HANDLE hHandle = NULL;
static unsigned long ulRDevRcvEvQueueNo = 0;
int g_nPhase = 0;
extern void sendEventToStateMachine(char *szRcvString);
HANDLE pSem = NULL;
// [G3V200][CB(3)-012] T.Sota 2008/07/12 >>
#define WAITLOOP_INTACORE	150
// [G3V200][CB(3)-012] T.Sota 2008/07/12 <<
#endif

#define RDEV_COMM_START     0xdb01
#define RDEV_COMM_END       0xdb02

void commmain( void *param );
void rdevrecv( void *param );
void rdevConnect( void *param );

/*
 * 機能:
 *          デバッグ入出力の初期化
 *
 * 形式:
 *          #include "fpidebug.h"
 *          RDST_RESULT FPIInitDebug( void );
 *
 * 引数:
 *          (i) void *pInitParam;       - 初期化用パラメータ
 *
 * 戻り値:  RDST_NO_ERROR           :正常終了
 *          RDST_ERROR_DEBUG_INIT   :初期化失敗
 *
 * 機能説明:
 *          状態遷移デバッグを行うための遷移情報を出力する。
 *
 */
RDST_RESULT FPIInitDebug( void *pInitParam )
{
    _beginthread(commmain, 0, (void *)NULL);

    /* デバッグ出力用セマフォ生成 */
    pSem = CreateSemaphore(NULL, 1, 1, NULL);;

    return RDST_NO_ERROR;
}

/*
 * 機能:
 *          デバッグ入出力の終了処理
 *
 * 形式:
 *          #include "fpidebug.h"
 *          RDST_RESULT FPIQuitDebug( void );
 *
 * 引数:
 *          (i) void *pQuitParam;       - 終了処理用パラメータ
 *
 * 戻り値:  RDST_NO_ERROR           :正常終了
 *          RDST_ERROR_DEBUG_INIT   :初期化失敗
 *
 * 機能説明:
 *          状態遷移デバッグを行うための遷移情報を出力する。
 *
 */
RDST_RESULT FPIQuitDebug( void *pQuitParam )
{
    CloseHandle(pSem);

    return RDST_NO_ERROR;
}

/*
 * 機能:
 *          デバッグ用状態遷移情報の出力処理
 *
 * 形式:
 *          #include "fpidebug.h"
 *          RDST_RESULT FPIOutputDebug( UINT8* lpszModeName, 
 *                                      UINT32 ulCnt, 
 *                                      RDST_HDLR_RET oldState,
 *                                      RDST_HDLR_RET nowState,
 *                                      RDST_EVENT_ID event,
 *                                      RDST_LPARAM lpLParam,
 *                                      RDST_UPARAM upUParam,
 *                                      INT32 divInfo,
 *                                      INT32 divInfoEntry,
 *                                      INT32 divInfoExit );
 *
 * 引数:
 *          (i) UINT8* lpszModeName;    - モード名称文字列
 *          (i) UINT32 ulCnt;           - デバッグ出力番号
 *          (i) RDST_HDLR_RET oldState; - 遷移前状態
 *          (i) RDST_HDLR_RET nowState; - 遷移後状態
 *          (i) RDST_EVENT_ID event;    - イベントID
 *          (i) RDST_LPARAM lpLParam;   - イベントパラメータ1
 *          (i) RDST_UPARAM upUParam;   - イベントパラメータ2
 *          (i) INT32 divInfo;          - 条件分岐情報
 *          (i) INT32 divInfoEntry;     - Entry関数条件分岐情報
 *          (i) INT32 divInfoExit;      - Exit関数条件分岐情報
 *
 * 戻り値:  RDST_NO_ERROR           :正常終了
 *          RDST_ERROR_DEBUG_PRINT  :文字列出力失敗
 *
 * 機能説明:
 *          状態遷移デバッグを行うための遷移情報を出力する。
 *
 */
RDST_RESULT FPIOutputDebug( UINT8* lpszModeName, UINT32 ulCnt, RDST_HDLR_RET oldState, RDST_HDLR_RET nowState, RDST_EVENT_ID event,  RDST_LPARAM lpLParam, RDST_UPARAM upUParam, INT32 divInfo, INT32 divInfoEntry, INT32 divInfoExit )
{
    UINT8 szBuff[128];

#if _MSC_VER >= 1400
    /* Visual Studio 2005用処理 */
    sprintf_s(szBuff, 128, "[%s: state-log %04d][%04x -> %04x][%08x][%d][%d][%d][%08x][%08x]\n", lpszModeName, ulCnt, oldState, nowState, event, divInfo, divInfoEntry, divInfoExit, (UINT32)lpLParam, (UINT32)upUParam );
#else
    /* Visual Studio .NET 2003以前用処理 */
    sprintf(szBuff, "[%s: state-log %04d][%04x -> %04x][%08x][%d][%d][%d][%08x][%08x]\n", lpszModeName, ulCnt, oldState, nowState, event, divInfo, divInfoEntry, divInfoExit, (UINT32)lpLParam, (UINT32)upUParam );
#endif
    return FPIPrintDebug( szBuff );
}

#define SEND_BUFF_SIZE_W  48
#define SEND_BUFF_SIZE_C  (SEND_BUFF_SIZE_W * 2)
/*
 * 機能:
 *          デバッグ用文字列の出力処理
 *
 * 形式:
 *          #include "fpidebug.h"
 *          RDST_RESULT FPIPrintDebug( UINT8* lpszString );
 *
 * 引数:
 *          (i) UINT8* lpszString;  - 出力文字列
 *
 * 戻り値:  RDST_NO_ERROR           :正常終了
 *          RDST_ERROR_DEBUG_PRINT  :文字列出力失敗
 *
 * 機能説明:
 *          デバッグのための文字列出力を行う。
 *
 */
RDST_RESULT FPIPrintDebug( UINT8* lpszString )
{
#ifdef RD_USE_SMEM
    static unsigned long rc;
    EVQUEUE_PACK evqPack;
    static int nWriteLen = 0;
    unsigned char sendStrBuff[SEND_BUFF_SIZE_C];
    int nStrLen;
    short sWriteFlag;

    // Real-Developerと接続していない場合は無処理
    if(hHandle == NULL) {
        return RDST_NO_ERROR;
    }

    WaitForSingleObject( pSem, INFINITE );

    evqPack.ulID = 0x0001;
    evqPack.ulSize = 0;
    evqPack.pData = NULL;
    
    nStrLen = (int)strlen(lpszString)-1;
    if(nStrLen > (SEND_BUFF_SIZE_C - 3))
    {
        memcpy(sendStrBuff, lpszString, SEND_BUFF_SIZE_C - 2);
        nWriteLen = (SEND_BUFF_SIZE_C - 3);
    }
    else
    {
        memcpy(sendStrBuff, lpszString, nStrLen);
        nWriteLen = nStrLen;
    }
    sendStrBuff[nWriteLen] = '\r';
    sendStrBuff[nWriteLen+1] = '\n';
    sendStrBuff[nWriteLen+2] = '\0';

    /* 書き込み可能フラグ参照 */
    do {
        rc = VLA_ReadN(SMEM_CW, 2, 1, &sWriteFlag, SMEM_NORMAL_MODE, hHandle);
	// [G3V200][CB(3)-012] T.Sota 2008/07/12 >>
        if(sWriteFlag != 0x0202) {
	// [G3V200][CB(3)-012] T.Sota 2008/07/12 <<
            Sleep(100);
        }
	// [G3V200][CB(3)-012] T.Sota 2008/07/12 >>
		if( hHandle == NULL ){
		    ReleaseSemaphore(pSem, 1, NULL);
			return RDST_ERROR_DEBUG_PRINT;
		}
    } while(sWriteFlag != 0x0202);
	// [G3V200][CB(3)-012] T.Sota 2008/07/12 <<

    /* 送信文字列の共有メモリへの書き込み */
    rc = VLA_WriteN(SMEM_CW, 40, SEND_BUFF_SIZE_W, (short*)sendStrBuff, SMEM_NORMAL_MODE, hHandle);
	// [G3V200][CB(3)-012] T.Sota 2008/07/12 >>
    if( rc != 0 ) {
        ReleaseSemaphore(pSem, 1, NULL);
        return RDST_ERROR_DEBUG_PRINT;
	}
	// [G3V200][CB(3)-012] T.Sota 2008/07/12 <<

    sWriteFlag = 0x0101;
    rc = VLA_WriteN(SMEM_CW, 2, 1, &sWriteFlag, SMEM_NORMAL_MODE, hHandle);
	// [G3V200][CB(3)-012] T.Sota 2008/07/12 >>
    if( rc != 0 ) {
	    ReleaseSemaphore(pSem, 1, NULL);
        return RDST_ERROR_DEBUG_PRINT;
    }
	// [G3V200][CB(3)-012] T.Sota 2008/07/12 <<

    rc = VLA_WriteEvQueue(hHandle, ulRDevRcvEvQueueNo, &evqPack);
    ReleaseSemaphore(pSem, 1, NULL);

    if( rc != 0 ) {
        return RDST_ERROR_DEBUG_PRINT;
    }
#else   
    printf( "%s", lpszString );
#endif

    return RDST_NO_ERROR;
}

/*
 * 機能:
 *          FACTICS-Suiteとの通信処理(内部関数)
 *
 * 形式:
 *          void rdevrecv( void *param );
 *
 * 引数:
 *          (i) void *param;    - パラメータポインタ
 *
 * 戻り値:  なし
 *
 * 機能説明:
 *          FACTICS-Suiteからの通信を監視し、データを受信した場合は
 *          ユーザ作成アプリケーションに通知を行う。
 *          本関数はcommmain()からthreadとして起動される。
 *
 */
#define EQ_NAME_STRLEN  16
void rdevrecv( void *param )
{
    HANDLE heqEvRcvQueue;
    unsigned long rc;
    int nGetEvQFlag = 0;
    unsigned long ulEvQueueNum;
    unsigned long ulRetEvSndQueueNum;
    unsigned short usGetStatus = 0;

    /* Real-Developerからのイベントキュー受信初期化 */
    char szEvSndName[EQ_NAME_STRLEN];

#if _MSC_VER >= 1400
    /* Visual Studio 2005用処理 */
    strcpy_s(szEvSndName, EQ_NAME_STRLEN, "RDEVSEND");
#else
    /* Visual Studio .NET 2003以前用処理 */
    strcpy(szEvSndName, "RDEVSEND");
#endif

    ulEvQueueNum = EVQUEUE_AUTONUM;

    rc = VLA_OpenEvQueue( hHandle, ulEvQueueNum, &ulRetEvSndQueueNum, szEvSndName, &heqEvRcvQueue, 0L );

    /* Real-Developerからの受信待ちループ */
    while(1) {
        short evqType;
        char appName[16];
        unsigned long ret;
        EVQUEUE_PACK evqPack;
        char szRcvString[256];

        /* イベントキュー待ち状態に入る */
        ret = VLA_ReadEvQueue(heqEvRcvQueue, &evqType, appName, &evqPack, EVQUEUE_BLOCK_READ);

        /* 終了監視 */
        rc = VLA_ReadN(SMEM_CW, 1, 1, (short*)&usGetStatus, SMEM_NORMAL_MODE, hHandle);
        if(usGetStatus == RDEV_COMM_END) {
            break;
        }
        /* 共有メモリ経由で文字列を受信する */
        rc = VLA_ReadN(SMEM_CW, 4, 32, (short*)szRcvString, SMEM_NORMAL_MODE, hHandle);
        printf("RCV:[%s]\n", szRcvString);

        sendEventToStateMachine( szRcvString );
    }

    VLA_CloseEvQueue( heqEvRcvQueue, 0L );
    /* 実行フラグを落とす */
    g_nPhase = 3;

    _endthread();
}

/*
 * 機能:
 *          FACTICS-Suiteとの通信接続処理(内部関数)
 *
 * 形式:
 *          void rdevConnect( void *param );
 *
 * 引数:
 *          (i) void *param;    - パラメータポインタ
 *
 * 戻り値:  なし
 *
 * 機能説明:
 *          FACTICS-Suiteとの通信を確立する。
 *          本関数はcommmain()からthreadとして起動される。
 *
 */
void rdevConnect( void *param )
{
    unsigned long rc;
    unsigned long ulRcvEvQueueNo = 0xffff;
    /* Real-Developerからのイベントキュー受信初期化 */
    char szEvRcvName[EQ_NAME_STRLEN];
    unsigned long ulEvQueueNum;
	// [G3V200][CB(3)-012] T.Sota 2008/07/12 >>
	unsigned short sWriteFlag;
	// [G3V200][CB(3)-012] T.Sota 2008/07/12 <<

    int nGetEvQFlag = 0;
    unsigned short usGetEvQStatus = 0;

    rc = VLA_WriteN(SMEM_CW, 0, 1, (short*)&usGetEvQStatus, SMEM_NORMAL_MODE, hHandle);

#if _MSC_VER >= 1400
    /* Visual Studio 2005用処理 */
    strcpy_s(szEvRcvName, EQ_NAME_STRLEN, "RDEVRECV");
#else
    /* Visual Studio .NET 2003以前用処理 */
    strcpy(szEvRcvName, "RDEVRECV");
#endif

    ulEvQueueNum = EVQUEUE_AUTONUM;

    printf("Wait For Comm.\n");

    // Real-Developer側でのイベントキュー作成待ち
    while(nGetEvQFlag == 0) {
        unsigned long ulRetEvQueueNumBuf[32];
        unsigned long ulRetEvQueueNum;
		// [G3V200][CB(3)-012] T.Sota 2008/07/12 >>
		int i = 0;
		// [G3V200][CB(3)-012] T.Sota 2008/07/12 <<

        rc = VLA_ReadN(SMEM_CW, 0, 1, (short*)&usGetEvQStatus, SMEM_NORMAL_MODE, hHandle);
        if(usGetEvQStatus == RDEV_COMM_START) {
            /* イベントキュー番号取得 */
			// [G3V200][CB(3)-012] T.Sota 2008/07/12 >>
			for( i = 0; i < WAITLOOP_INTACORE; i++ ){
				Sleep(100);
	            rc = VLA_GetNamedEvQueueNum(hHandle, szEvRcvName, &ulRetEvQueueNum, (PULONG)&ulRetEvQueueNumBuf, GET_QUEUE_NUM_NUMBER);
				if( ulRetEvQueueNum != 0 ){
					break;
				}
			}
			// [G3V200][CB(3)-012] T.Sota 2008/07/12 <<
            ulRcvEvQueueNo = ulRetEvQueueNumBuf[0];
            nGetEvQFlag = 1;
        }
        printf(".");
        Sleep(500);
    }
    printf("\n");
    printf("Comm Ready.\n");

    ulRDevRcvEvQueueNo = ulRcvEvQueueNo;
	// [G3V200][CB(3)-012] T.Sota 2008/07/12 >>
    sWriteFlag = 0x0202;
    rc = VLA_WriteN(SMEM_CW, 2, 1, &sWriteFlag, SMEM_NORMAL_MODE, hHandle);
	// [G3V200][CB(3)-012] T.Sota 2008/07/12 <<

    _endthread();
}

/*
 * 機能:
 *          FACTICS-Suiteとの通信メイン処理(内部関数)
 *
 * 形式:
 *          void commmain( void *param );
 *
 * 引数:
 *          (i) void *param;    - パラメータポインタ
 *
 * 戻り値:  なし
 *
 * 機能説明:
 *          FACTICS-Suiteとの通信処理を行う。
 *          本関数は、threadとして動作する。
 *
 */
void commmain( void *param )
{
    unsigned long ulOpen;
    struct VLA_Open_ParaN u;
    short usSetStatus = 0;
    u.lAppBufWsize = 0;
    u.lRxMsgBsize = 0;

#if _MSC_VER >= 1400
    /* Visual Studio 2005用処理 */
    strcpy_s(u.szServerName, 16, "");
    strcpy_s(u.szName, 9, "RD-Tgt");
#else
    /* Visual Studio .NET 2003以前用処理 */
    strcpy(u.szServerName, "");
    strcpy(u.szName,"RD-Tgt");
#endif

    while(1) {
        switch(g_nPhase) {
        case 0: /* FACTICS-Suiteとの通信待ち状態 */
            ulOpen = VLA_OpenN(&u, &hHandle);
            if(ulOpen != 0) {
                printf(".");
                Sleep(100);
            } else {
                g_nPhase = 1;
            }
            break;
        case 1: /* FACTICS-Suiteとの通信thread起動 */
            /* 終了監視をOFFして */
            usSetStatus = 0;
            VLA_WriteN(SMEM_CW, 1, 1, (short*)&usSetStatus, SMEM_NORMAL_MODE, hHandle);

            _beginthread(rdevConnect,0,(void *)NULL);
            _beginthread(rdevrecv,0,(void *)NULL);

            g_nPhase = 2;
            break;
        case 2: /* FACTICS-Suiteとの通信中状態 */
            Sleep(10);
            break;
        case 3: /* FACTICS-Suiteとの通信断処理 */
            {
                int i;
                unsigned short usGetStatus;
                usSetStatus = 1;
                for(i=0; i<10; i++) {
                    VLA_WriteN(SMEM_CW, 2, 1, (short*)&usSetStatus, SMEM_NORMAL_MODE, hHandle);
                    Sleep(100);
                    VLA_ReadN(SMEM_CW, 2, 1, (short*)&usGetStatus, SMEM_NORMAL_MODE, hHandle);
                    if( usGetStatus == usSetStatus ) {
                        break;
                    }
                }
                VLA_CloseN(hHandle);
                Sleep(2000);

                g_nPhase = 0;
                hHandle = NULL;
            }
            break;
        }
    }
    ExitProcess(0);
}
