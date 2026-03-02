/*--------------------------------------------------------------------*/
/* (c) Copyright OMRON Corporation 1999-2002                          */
/* All Rights Reserved.                                               */
/*--------------------------------------------------------------------*/

/*--------------------------------------------------------------------*/
/* ソースコード概要                                                   */
/**
* @file NtlkTrans.c
* 本ファイルは、NTLKユニットのトランザクションを記述している。
* NTLKは以下の18のトランザクションからなる。手上げ機能は16～17\n
* <table border="0">
*   <tr><td>状態番号</td><td>状態</td><td></td></tr>
*   <tr><td> 1 </td><td> NTLK初期化処理                                 </td><td>Ntlk_Initial()    </td></tr>
*   <tr><td> 2 </td><td> RemoteUART接続処理                             </td><td>Ntlk_Connect()    </td></tr>
*   <tr><td> 3 </td><td> RemoteUART通信条件設定                         </td><td>Ntlk_CommParam()  </td></tr>
*   <tr><td> 4 </td><td> NTリンク→Finsフォーマット変換                 </td><td>Ntlk_ConvFins()   </td></tr>
*   <tr><td> 5 </td><td> Fins送信(to App)                               </td><td>Ntlk_SendFins()   </td></tr>
*   <tr><td> 6 </td><td> Fins受信(from App)                             </td><td>Ntlk_RecvFins()   </td></tr>
*   <tr><td> 7 </td><td> Fins→NTリンクフォーマット変換                 </td><td>Ntlk_ConvSerial() </td></tr>
*   <tr><td> 8 </td><td> NTリンクコマンド送信(to RemoteUART)            </td><td>Ntlk_SendSerial() </td></tr>
*   <tr><td> 9 </td><td> NTリンクコマンド受信(from RemoteUART)          </td><td>Ntlk_RecvSerial() </td></tr>
*   <tr><td>10 </td><td> NTリンクトークン受信待ち                       </td><td>Ntlk_RecvToken()  </td></tr>
*   <tr><td>11 </td><td> NTリンクレスポンス要求                         </td><td>Ntlk_ResponseReq()</td></tr>
*   <tr><td>12 </td><td> エラー時処理                                   </td><td>Ntlk_Error()      </td></tr>
*   <tr><td>13 </td><td> エラー時処理(0206)                             </td><td>Ntlk_Error2()     </td></tr>
*   <tr><td>14 </td><td> RemoteUART切断処理                             </td><td>Ntlk_DisConnect() </td></tr>
*   <tr><td>15 </td><td> NTLK終了処理                                   </td><td>Ntlk_Terminate()  </td></tr>
*   <tr><td>16 </td><td> 手上げコマンド受信(from RemoteUART)    (手上げ機能)</td><td>Ntlk_TRecvSerial()  </td></tr>
*   <tr><td>17 </td><td> 手上げFinsレスポンス受信(from App)     (手上げ機能)</td><td>Ntlk_TRecvFins()    </td></tr>
*   <tr><td>18 </td><td> 終了                                           </td><td></td></tr>
*   </table>
*/
/*--------------------------------------------------------------------*/
#include <errno.h>
#include <stddef.h>
#ifndef NB_V1
#include <sysglob.h>
#include <types.h>
#endif
#include <time.h>

#include <finspdu.h>
#include <FinsResp.h>
#ifndef NB_V1
#include <FgwSerialUtil.h>
#endif
#include <FgwLog.h>

#include "NtlkUnit.h"
#include "NspCommon.h"
#include "NtlkCommon.h"
#include "NtlkTrans.h"
#include "nt_conv.h"
#include "errmsg.h"
#ifdef NB_V1
#include "rut.h"
#include "debug.c"
#endif

/*--------------------------------------------------------------------*/
enum {
	M_INITIAL,					/*  1 : NTLK初期化処理                              */
	M_CONNECT,					/*  2 : RemoteUART接続処理                          */		// TODO: NB_V1 RUTは存在しないので、この状態は不要
	M_COMMPARAM,				/*  3 : RemoteUART通信条件設定                      */		// TODO: NB_V1 RUTは存在しないので、この状態は不要
	M_CONV_FINS,				/*  4 : NTリンク→Finsフォーマット変換              */
	M_SEND_FINS,				/*  5 : Fins送信(to App)                            */
	M_RECV_FINS,				/*  6 : Fins受信(from App)                          */
	M_CONV_SERIAL,				/*  7 : Fins→NTリンクフォーマット変換              */
	M_SEND_SERIAL,				/*  8 : NTリンクコマンド送信(to RemoteUART)         */
	M_RECV_SERIAL,				/*  9 : NTリンクコマンド受信(from RemoteUART)       */
	M_RECV_TOKEN,				/* 10 : NTリンクトークン受信待ち                    */		// TODO: rut_thread1Nで送受信を実施するので、この状態は不要
	M_RESP_REQ,					/* 11 : NTリンクレスポンス要求                      */		// TODO: rut_thread1Nで送受信を実施するので、この状態は不要
	M_ERROR,					/* 12 : エラー時処理                                */
	M_ERROR2,					/* 13 : エラー時処理(0206)                          */
	M_DISCONNECT,				/* 14 : RemoteUART切断処理                          */		// TODO: NB_V1 RUTは存在しないので、この状態は不要
	M_TERMINATE,				/* 15 : NTLK終了処理                                */
	M_T_RECV_SERIAL,			/* 16 : 手上げコマンド受信(from RemoteUART)    (手上げ機能) */
	M_T_RECV_FINS,				/* 17 : 手上げFinsレスポンス受信(from App)     (手上げ機能) */
	M_END						/* 18 : 終了                                        */
};
/*--------------------------------------------------------------------*/
typedef struct {
	DWORD dwMode;
	 DWORD(*func) (pUnitLocalInfo pLocalInfo);
} tFuncTable, *pFuncTable;
/*--------------------------------------------------------------------*/
static DWORD Ntlk_Initial(pUnitLocalInfo pLocalInfo);
static DWORD Ntlk_Connect(pUnitLocalInfo pLocalInfo);
static DWORD Ntlk_CommParam(pUnitLocalInfo pLocalInfo);
static DWORD Ntlk_ConvFins(pUnitLocalInfo pLocalInfo);
static DWORD Ntlk_SendFins(pUnitLocalInfo pLocalInfo);
static DWORD Ntlk_RecvFins(pUnitLocalInfo pLocalInfo);
static DWORD Ntlk_ConvSerial(pUnitLocalInfo pLocalInfo);
static DWORD Ntlk_SendSerial(pUnitLocalInfo pLocalInfo);
static DWORD Ntlk_RecvSerial(pUnitLocalInfo pLocalInfo);
static DWORD Ntlk_RecvToken(pUnitLocalInfo pLocalInfo);
static DWORD Ntlk_ResponseReq(pUnitLocalInfo pLocalInfo);
static DWORD Ntlk_Error(pUnitLocalInfo pLocalInfo);
static DWORD Ntlk_Error2(pUnitLocalInfo pLocalInfo);
static DWORD Ntlk_DisConnect(pUnitLocalInfo pLocalInfo);
static DWORD Ntlk_Terminate(pUnitLocalInfo pLocalInfo);
static DWORD Ntlk_TRecvSerial(pUnitLocalInfo pLocalInfo);
static DWORD Ntlk_TRecvFins(pUnitLocalInfo pLocalInfo);
/*--------------------------------------------------------------------*/
static tFuncTable gFuncTable[] = {
	{M_INITIAL, Ntlk_Initial},	/*  1 : NTLK初期化処理                       M_INITIAL       */
/*-*/	{M_CONNECT, Ntlk_Connect},	/*  2 : RUT接続処理                          M_CONNECT       */
/*-*/	{M_COMMPARAM, Ntlk_CommParam},	/*  3 : RUT通信条件設定                      M_COMMPARAM     */
	{M_CONV_FINS, Ntlk_ConvFins},	/*  4 : NTリンク→Finsフォーマット変換       M_CONV_FINS     */
	{M_SEND_FINS, Ntlk_SendFins},	/*  5 : Fins送信(to App)                     M_SEND_FINS     */
	{M_RECV_FINS, Ntlk_RecvFins},	/*  6 : Fins受信(from App)                   M_RECV_FINS     */
	{M_CONV_SERIAL, Ntlk_ConvSerial},	/*  7 : Fins→NTリンクフォーマット変換       M_CONV_SERIAL   */
	{M_SEND_SERIAL, Ntlk_SendSerial},	/*  8 : NTリンクコマンド送信(to RemoteUART)  M_SEND_SERIAL   */
	{M_RECV_SERIAL, Ntlk_RecvSerial},	/*  9 : NTリンクコマンド受信(from RemoteUART)M_RECV_SERIAL   */
/*-*/	{M_RECV_TOKEN, Ntlk_RecvToken},	/* 10 : NTリンクトークン受信待ち             M_RECV_TOKEN    */
/*-*/	{M_RESP_REQ, Ntlk_ResponseReq},	/* 11 : NTリンクレスポンス要求               M_RESP_REQ      */
	{M_ERROR, Ntlk_Error},		/* 12 : エラー時処理                         M_ERROR         */
	{M_ERROR2, Ntlk_Error2},	/* 13 : エラー時処理(0206)                   M_ERROR2        */
/*-*/	{M_DISCONNECT, Ntlk_DisConnect},	/* 14 : RUT切断処理                          M_DISCONNECT    */
	{M_TERMINATE, Ntlk_Terminate},	/* 15 : NTLK終了処理                         M_TERMINATE     */
	{M_T_RECV_SERIAL, Ntlk_TRecvSerial},	/* 16 : 手上げコマンド受信(from RemoteUART)  M_T_RECV_SERIAL */
	{M_T_RECV_FINS, Ntlk_TRecvFins},	/* 17 : 手上げFinsレスポンス受信(from App)   M_T_RECV_FINS   */
	{M_END, NULL}				/* 18 : 終了                                                 */
};
/*--------------------------------------------------------------------*/
extern DWORD gdwEvent;			/* DTA DUAL     */
extern pUnitLocalInfo gUnitLocalInfo;	/* ユニット情報 */
/*--------------------------------------------------------------------*/
/* NTLK transaction                                                   */
/*--------------------------------------------------------------------*/
/**
* <table border="0">
*   <tr><td>機能概要</td><td>NtlkUnit.cのmainからコールされ、dwModeに入る値によって18の状態(処理)が切り替わる。初期状態は"1:Ntlk初期化処理"Ntlk_Initial()。</td></tr>
* </table>
*
* @param NONE
* @return NONE
* @see Ntlk_Initial(), Ntlk_Connect(), Ntlk_CommParam(), Ntlk_ConvFins(), Ntlk_SendFins(), Ntlk_RecvFins()
* @see Ntlk_ConvSerial(), Ntlk_SendSerial(), Ntlk_RecvSerial(), Ntlk_RecvToken(), Ntlk_ResponseReq()
* @see Ntlk_Error(), Ntlk_Error2(), Ntlk_DisConnect(), Ntlk_Terminate()
*
*/
/*--------------------------------------------------------------------*/
void NtlkTransaction()
{
	DWORD i;
	DWORD dwMode = M_INITIAL;
/*  pConvertBuffer  pConvBuf; */
	pFuncTable pTable;
	pUnitLocalInfo ld = gUnitLocalInfo;

	/* 状態遷移関数の初期化 */
	pTable = gFuncTable;

	do {
		for (i = M_INITIAL; i < M_END; i++) {
			if (pTable[i].dwMode == dwMode) {
#ifdef DEBUG_PRINT_NTLK_STATE
				printf("(%d) \n", dwMode + 1);
#endif
				// DBG_LOGP(("Ntlk: NtlkTransaction pTable[%d].dwMode=%d dwMode=%d gUnitLocalInfo->pSharedUnitInfo=%p\n", i, pTable[i].dwMode, dwMode, gUnitLocalInfo->pSharedUnitInfo ));
				dwMode = pTable[i].func(ld);
				gUnitLocalInfo->pSharedUnitInfo->nspMode = dwMode;

				break;
			}
		}
	} while (dwMode != M_END);
}

/*--------------------------------------------------------------------*/
/* 1 : Ntlk初期化処理                                                 */
/*--------------------------------------------------------------------*/
/**
* <table border="0">
*   <tr><td>状態</td><td>1:Ntlk初期化処理</td></tr>
*   <tr><td>機能概要</td><td>NTLKユニットを初期化する。初期化処理自体は、関数StartUnit()に委譲する。無条件で次の状態に遷移する。</td></tr>
*   <tr><td>次の状態</td><td>2:RUT接続処理 Ntlk_Connect()</td></tr>
*   <tr><td>コール関数</td><td>StartUnit()</td></tr>
* </table>
*
* @param pUnitLocalInfo ld  I:ユニット情報
* @return DWORD dwNextMode  次の状態
* @see StartUnit()
* @see Ntlk_Connect()
*/
/*--------------------------------------------------------------------*/
static DWORD Ntlk_Initial(pUnitLocalInfo ld)
{
	DWORD dwNextMode;
#ifdef NB_V1
	pUnitSharedInfo	sd = NULL;
#endif
	/* NTLKユニットの初期化 */
	StartUnit();
#ifdef __FGW_LOG_REPORT__
	FgwLog_report(ld->hLog, LOG_INFO, InfoStartReceiver, gLogForms, NULL,
				  0, ld->cUnitProcName);
#endif

#ifndef NB_V1
	dwNextMode = M_CONNECT;		/* 次の状態へ遷移 ＞ 2:RUT接続処理Ntlk_Connect() */
#else
	/* 次状態(RUTは存在しないのでFins受信)に遷移 */
	dwNextMode = M_RECV_FINS;	/* 次の状態へ遷移 ＞ 6:Fins受信(from App) Ntlk_RecvFins() */

	// sdはStartUnitで初期化されているので、ここで設定する
	sd = ld->pSharedUnitInfo;

	DBG_LOGP(("Ntlk: Ntlk_Initial 1 sd=%p\n", sd ));
	DB_thread_start();

	DBG_LOGP(("Ntlk: Ntlk_Initial 2 \n"));
	// create RUT thread
	rut_start( ld->nPortNo, sd->NodeInfo->goki, sd->ComStat.baudRate );
	DBG_LOGP(("Ntlk: Ntlk_Initial 3 \n"));
	rut_passPass( sd->passPass );

	// sd->bPLCtype = 0;	//set PLC type as unknown

	DBG_LOGP(("Ntlk: Ntlk_Initial 4 \n"));
	// rut_set_c_cscj(0);
	// GetTablePoint でCS1を使うかどうかを設定する

	DBG_LOGP(("Ntlk: Ntlk_Initial done\n"));
#endif

	return dwNextMode;
}

/*--------------------------------------------------------------------*/
/* 2 : RUT接続処理                                                    */
/*--------------------------------------------------------------------*/
/* イベント：RUTへConnectコマンドを送信し正常であった場合、RUTからのConnectレスポンス待ちとなる */
/*           RUTからConnectレスポンスを受信し、正常レスポンスが返された場合、次の状態となる。      */
/* 次の状態 > 3:RUT通信条件設定                M_COMMPARAM              */
/* イベント：Connectコマンドの返値が負の場合、次の状態となる。        */
/* イベント：Connectレスポンスが正常レスポンスでない場合、次の状態となる。*/
/* 次の状態 > 15:NTLK終了処理                  M_TERMINATE              */
/*--------------------------------------------------------------------*/
/**
* <table border="1">
*   <tr><td>状態</td><td>2:RUT接続処理</td></tr>
*   <tr><td>機能概要</td><td>RUTへConnectコマンドを送信し正常であった場合、RUTからのConnectレスポンス待ちとなる。<br>
*                            RUTからConnectレスポンスを受信する。<br>
*                            正常の場合、3:RUT通信条件設定<br>
*                            異常の場合、15:NTLK終了処理へ遷移する。</td></tr>
*   <tr><td>次の状態</td><td>3:RUT通信条件設定Ntlk_CommParam()</td></tr>
*   <tr><td>次の状態</td><td>15:NTLK終了処理Ntlk_Terminate()</td></tr>
*   <tr><td>コール関数</td><td>SendCommandToRut(),RecvResponseFromRut(),_os_sleep()</td></tr>
* </table>
*
* @param pUnitLocalInfo ld  I:ユニット情報
* @return DWORD dwNextMode  次の状態
* @see SendCommandToRut()
* @see RecvResponseFromRut()
* @see _os_sleep()
*/
/*--------------------------------------------------------------------*/
static DWORD Ntlk_Connect(pUnitLocalInfo ld)
{
	BOOL dwEvent;
	DWORD dwNextMode;
#ifndef NB_V1
	int nRet;
	pUnitSharedInfo sd = ld->pSharedUnitInfo;
	int count;

	/* 状態遷移の初期化 */
	dwNextMode = sd->nspMode;

	/* RUTとの接続(コマンド送信) */
	for (count = 0; count < sd->initialRetryCnt; count++) {
		/* Connectコマンド設定 */
		nRet =
			SendCommandToRut(TRUE, cRUT_DISPID_CONNECT, NULL, 0);
		if (nRet >= 0) {
			dwNextMode = M_COMMPARAM;	/* 次の状態へ遷移 ＞ 3:RUT通信条件設定 Ntlk_CommParam() */
			break;
		}
#ifdef __FGW_LOG_REPORT__
		FgwLog_report(ld->hLog, LOG_ERR, ErrConnectSend, gLogForms, NULL,
					  0, ld->cUnitProcName);
#endif
		dwNextMode = M_TERMINATE;	/* 次の状態へ遷移 ＞ 15:NTLK終了処理Ntlk_Terminate() */
		{
			u_int32 ticks = sd->timeOut * CLOCKS_PER_SEC / 1000;
			u_int32 sigCode;
			_os_sleep(&ticks, &sigCode);
		}
	}
	if (dwNextMode == M_TERMINATE) {
		return dwNextMode;
	}

	/* RUTとの接続(レスポンス受信) */
	for (count = 0; count < sd->initialRetryCnt; count++) {

		/* Connectレスポンス確認 */
		dwEvent = RecvResponseFromRut(cRUT_DISPID_CONNECT, NULL, 0);
		if (dwEvent == cEVENT_OWN_RESPONSE_SUCCESS) {
			dwNextMode = M_COMMPARAM;	/* 次の状態へ遷移 ＞ 3:RUT通信条件設定 Ntlk_CommParam() */
			break;
		}
#ifdef __FGW_LOG_REPORT__
		FgwLog_report(ld->hLog, LOG_ERR, ErrConnectRut, gLogForms, NULL, 0,
					  ld->cUnitProcName);
#endif
		dwNextMode = M_TERMINATE;	/* 次の状態へ遷移 ＞ 15:NTLK終了処理Ntlk_Terminate() */
	}
#else	
	dwNextMode = M_TERMINATE;	/* 次の状態へ遷移 ＞ 15:NTLK終了処理Ntlk_Terminate() */
#endif
	return dwNextMode;
}

/*--------------------------------------------------------------------*/
/* 3 : RUT通信条件設定                                                */
/*--------------------------------------------------------------------*/
/* イベント：なし                                                     */
/* 次の状態 > 6:Fins受信(from App)             M_RECV_FINS            */
/*--------------------------------------------------------------------*/
/**
* <table border="1">
*   <tr><td>状態</td>      <td>3:RUT通信条件設定</td></tr>
*   <tr><td>機能概要</td>  <td>通信条件の設定をする。</td></tr>
*   <tr><td>次の状態</td>  <td>6:Fins受信(from App)()</td></tr>
*   <tr><td>コール関数</td><td>SETDCHANNEL(),SetComStatParity()</td></tr>
* </table>
*
* @param pUnitLocalInfo ld  I:ユニット情報
* @return DWORD dwNextMode  次の状態
* @see SETDCHANNEL()
* @see SetComStatParity()
*/
/*--------------------------------------------------------------------*/
static DWORD Ntlk_CommParam(pUnitLocalInfo ld)
{
	DWORD dwNextMode;
#ifndef NB_V1
	tRutSetCOMStatCommandParameter CmdBuf;	/* COM条件設定用 */

	pUnitSharedInfo sd = ld->pSharedUnitInfo;

	dwNextMode = sd->nspMode;	/* 状態遷移の初期化 */

	/* SetCommParamコマンド設定 */
	SETDCHANNEL(CmdBuf.baudRate2, CmdBuf.baudRate1, sd->ComStat.baudRate)
		CmdBuf.byteSize = sd->ComStat.dataBits;
	CmdBuf.stopBits = sd->ComStat.stopBits;

	if (sd->NodeInfo[0].connectionType == CONNECTION_TYPE_N_NUM) {
		CmdBuf.parity = cRUT_PARITY_EVEN;
	} else {
		CmdBuf.parity = sd->ComStat.parity;
	}
	SetComStatParity(sd, CmdBuf.parity, cRUTNTLKMODESET_ERRORHANDLINGOFF);
#endif
	/* この関数ではレスポンス要求なしでコマンドを送信するので、レスポンス確認もしない */
	dwNextMode = M_RECV_FINS;	/* 次の状態へ遷移 ＞ 6:Fins受信(from App) Ntlk_RecvFins() */

	return dwNextMode;
}

/*--------------------------------------------------------------------*/
/* 4 : NTリンク→Finsフォーマット変換                                 */
/*--------------------------------------------------------------------*/
/* 次の状態 > 5:Fins送信(to App)               M_SEND_FINS            */
/*--------------------------------------------------------------------*/
/**
* <table border="1">
*   <tr><td>状態</td>      <td>4:NTリンク→Finsフォーマット変換</td></tr>
*   <tr><td>機能概要</td>  <td>NTリンクフォーマットからFinsフォーマットへ変換する。</td></tr>
*   <tr><td>次の状態</td>  <td>5:Fins送信(to App)Ntlk_SendFins()</td></tr>
*   <tr><td>コール関数</td><td>NTCS1_SerialtoFINS(),NTCV_SerialtoFINS(),NTC_SerialtoFINS(),MakeResponseHeader()</td></tr>
* </table>
*
* @param pUnitLocalInfo ld  I:ユニット情報
* @return DWORD dwNextMode  次の状態
* @see NTCS1_SerialtoFINS()
* @see NTCV_SerialtoFINS()
* @see NTC_SerialtoFINS()
* @see MakeResponseHeader()
*/
/*--------------------------------------------------------------------*/
static DWORD Ntlk_ConvFins(pUnitLocalInfo ld)
{
	DWORD dwNextMode;
	DWORD dwRet;
	pUnitSharedInfo sd = ld->pSharedUnitInfo;
	pConvertBuffer pConvBuf = &(ld->pSharedUnitInfo->ComResBuf);	/* 送受信用データ領域 */

	/* 状態遷移の初期化 */
	dwNextMode = sd->nspMode;

	/* シリアルからFINSへの変換 */
	if (pConvBuf->nodep->protocol == PROTOTYPE_NTLK_CS1_NUM) {
		DBG_LOGP(("Ntlk: Ntlk_ConvFins 1 \n"));
		dwRet = NTCS1_SerialtoFINS(pConvBuf);
	} else if (pConvBuf->nodep->protocol == PROTOTYPE_NTLK_CV_NUM) {
		DBG_LOGP(("Ntlk: Ntlk_ConvFins 2 \n"));
		dwRet = NTCV_SerialtoFINS(pConvBuf);
	} else {
		DBG_LOGP(("Ntlk: Ntlk_ConvFins 3 \n"));
		dwRet = NTC_SerialtoFINS(pConvBuf);
	}
	/* FINSヘッダ生成 */
	MakeResponseHeader(&pConvBuf->finsCommand, &pConvBuf->finsResponse,
					   dwRet);

	dwNextMode = M_SEND_FINS;	/* 次の状態へ遷移 ＞ 5:Fins送信(to App) Ntlk_SendFins() */
	return dwNextMode;
}

/*--------------------------------------------------------------------*/
/* 5 : FINS送信(To App)                                               */
/*--------------------------------------------------------------------*/
/* イベント：アプリケーションへのレスポンス送信                       */
/* 次の状態 > 6:Fins受信(from App)             M_RECV_FINS            */
/*--------------------------------------------------------------------*/
/**
* <table border="1">
*   <tr><td>状態</td>      <td>5:FINS送信(To App)</td></tr>
*   <tr><td>機能概要</td>  <td>上位アプリケーションへFinsを送信する。</td></tr>
*   <tr><td>次の状態</td>  <td>6:Fins受信(from App)Ntlk_RecvFins()</td></tr>
*   <tr><td>コール関数</td><td>SendResponseToApp()</td></tr>
* </table>
*
* @param pUnitLocalInfo ld  I:ユニット情報
* @return DWORD dwNextMode  次の状態
* @see SendResponseToApp()
*/
/*--------------------------------------------------------------------*/
static DWORD Ntlk_SendFins(pUnitLocalInfo ld)
{
	DWORD dwNextMode;
	int nRet;
	pUnitSharedInfo sd = ld->pSharedUnitInfo;
	pConvertBuffer pConvBuf = &(ld->pSharedUnitInfo->ComResBuf);	/* 送受信用データ領域 */

	/* 状態遷移の初期化 */
	dwNextMode = sd->nspMode;

	/* アプリケーションへのレスポンス送信 */
	nRet = SendResponseToApp(pConvBuf);
	if (nRet < 0) {
#ifdef __FGW_LOG_REPORT__
		FgwLog_report(ld->hLog, LOG_WARNING, WarnResponseFinsSend,
					  gLogForms, NULL, 0, ld->cUnitProcName);
#endif
		dwNextMode = M_RECV_FINS;	/* 次の状態へ遷移 ＞ 6:Fins受信(from App) Ntlk_RecvFins() */
		return dwNextMode;
	}
#ifdef __FGW_LOG_REPORT__
	FgwLog_report(ld->hLog, LOG_INFO, InfoSendFins, gLogForms, NULL, 0,
				  ld->cUnitProcName);
#endif
	dwNextMode = M_RECV_FINS;	/* 次の状態へ遷移 ＞ 6:Fins受信(from App) Ntlk_RecvFins() */
#ifdef __FGW_LOG_REPORT__
	printf("R");
	fflush(stdout);
#endif

	return dwNextMode;
}

/*--------------------------------------------------------------------*/
/* 6 : Fins受信(from App)                                             */
/*--------------------------------------------------------------------*/
/* イベント：アプリケーションからのコマンド受信                       */
/* 次の状態 > 3:RUT通信条件設定                M_COMMPARAM            */
/* 次の状態 > Fins→NTリンクフォーマット変換   M_CONV_SERIAL          */
/* 次の状態 > 14:RUT切断処理                   M_DISCONNECT           */
/*--------------------------------------------------------------------*/
/**
* <table border="1">
*   <tr><td>状態</td>      <td>6:Fins受信(from App)</td></tr>
*   <tr><td>機能概要</td>  <td>上位アプリケーションからFinsを受信する。上位アプリケーションとは、RUN、Finsaptを指す。</td></tr>
*   <tr><td>次の状態</td>  <td>3:RUT通信条件設定 Ntlk_CommParam()（正常系）</td></tr>
*   <tr><td>次の状態</td>  <td>7:Fins→NTリンクフォーマット変換 Ntlk_ConvSerial()</td></tr>
*   <tr><td>次の状態</td>  <td>14:RUT切断処理 Ntlk_DisConnect()</td></tr>
*   <tr><td>コール関数</td><td>RecvCommandFromApp(),Fins_cancelReceivedDataFromQueue()</td></tr>
* </table>
*
* @param pUnitLocalInfo ld  I:ユニット情報
* @return DWORD dwNextMode  次の状態
* @see RecvCommandFromApp()
* @see Fins_cancelReceivedDataFromQueue()
*/
/*--------------------------------------------------------------------*/
static DWORD Ntlk_RecvFins(pUnitLocalInfo ld)
{
	DWORD dwNextMode;
	DWORD dwEvent;
	pUnitSharedInfo sd = ld->pSharedUnitInfo;
	pConvertBuffer pConvBuf = &(ld->pSharedUnitInfo->ComResBuf);	/* 送受信用データ領域 */
	BYTE AckData = 0x06;

	/* 状態遷移の初期化 */
	dwNextMode = sd->nspMode;

	/* アプリケーションからのコマンド受信 */
	dwEvent = RecvCommandFromApp(pConvBuf);
	DBG_LOGP(("Ntlk: Ntlk_RecvFins 1 dwEvent=%d\n", dwEvent));
	switch (dwEvent) {
	case cEVENT_OWN_COMMAND_3225_TEAGE:	/* 手上げトークン受信 *//* DTA */
#ifndef NB_V1	//暫定 手あげトークン関連は保留
		ClearConvertBuffer(pConvBuf, cTALL_BACKUP);	/* シリアルからの受信バッファをクリア */
		SendCommandToRut(FALSE, cRUT_DISPID_NTLKWRITE, &AckData, 1);	/* ackを送信 */
		SetDuringSend(TRUE);	/* 送信中フラグをセット */
#endif
		dwNextMode = M_T_RECV_SERIAL;	/* 次の状態へ遷移 ＞ 16:手上げコマンド受信(from RemoteUART))へ遷移 */
		break;

	case cEVENT_OTHER_COMMAND:	/* 他宛てコマンド */

		DBG_LOGP(("Ntlk: Ntlk_RecvFins cEVENT_OTHER_COMMAND 2 \n"));
#ifdef __FGW_LOG_REPORT__
		FgwLog_report(ld->hLog, LOG_INFO, InfoRecvFins, gLogForms, NULL, 0,
					  ld->cUnitProcName);
#endif
		dwNextMode = M_CONV_SERIAL;	/* 次の状態へ遷移 ＞ 7:Fins→NTリンクフォーマット変換 Ntlk_ConvSerial() */
#ifdef __FGW_LOG_REPORT__
		printf("C");
		fflush(stdout);
#endif
		break;

	case cEVENT_OWN_COMMAND_3225_CONNECTED:	/* 3225(Connected)通知 */
		Fins_cancelReceivedDataFromQueue(sd->hFinsReceiver, sd->MyAddr.byUnitAddr);	/* 自ユニットのキューをクリア */
#ifndef NB_V1	//暫定
		dwNextMode = M_COMMPARAM;	/* 次の状態へ遷移 ＞ 3:RUT通信条件設定 Ntlk_CommParam() */
#else
		/* 次状態(RUTは存在しないのでFins受信)に遷移 */
		dwNextMode = M_RECV_FINS;	/* 次の状態へ遷移 ＞ 6:Fins受信(from App) Ntlk_RecvFins() */
#endif
		break;

	default:
		dwNextMode = M_DISCONNECT;	/* 次の状態へ遷移 ＞ 14:RUT切断処理 Ntlk_DisConnect() */
		break;
	}
	return dwNextMode;
}

/*--------------------------------------------------------------------*/
/* 7 : Fins→NTリンクフォーマット変換                                 */
/* FINSコマンドからNTリンクコマンドに変換                             */
/*--------------------------------------------------------------------*/
/* 次の状態 > 5:Fins送信(to App)                      M_SEND_FINS     */
/* 次の状態 > 8:NTリンクコマンド送信(to RemoteUART)   M_SEND_SERIAL   */
/*--------------------------------------------------------------------*/
/**
* <table border="1">
*   <tr><td>状態</td>      <td>4:FinsNTリンク→フォーマット変換</td></tr>
*   <tr><td>機能概要</td>  <td>コマンドをFinsフォーマットからNTリンクフォーマットへ変換する。</td></tr>
*   <tr><td>次の状態</td>  <td>5:Fins送信(to App) Ntlk_SendFins()</td></tr>
*   <tr><td>次の状態</td>  <td>8:NTリンクコマンド送信(to RemoteUART) Ntlk_SendSerial()</td></tr>
*   <tr><td>コール関数</td><td>NTCS1_FINStoSerial(),NTCV_FINStoSerial(),NTC_FINStoSerial(),MakeResponseHeader()</td></tr>
* </table>
*
* @param pUnitLocalInfo ld  I:ユニット情報
* @return DWORD dwNextMode  次の状態
* @see NTCS1_FINStoSerial()
* @see NTCV_FINStoSerial()
* @see NTC_FINStoSerial()
* @see MakeResponseHeader()
*/
/*--------------------------------------------------------------------*/
static DWORD Ntlk_ConvSerial(pUnitLocalInfo ld)
{
	DWORD dwNextMode;
	DWORD dwRet;
	pUnitSharedInfo sd = ld->pSharedUnitInfo;
	pConvertBuffer pConvBuf = &(ld->pSharedUnitInfo->ComResBuf);	/* 送受信用データ領域 */

	/* 状態遷移の初期化 */
	dwNextMode = sd->nspMode;

	DBG_LOGP(("Ntlk: Ntlk_ConvSerial 1 pConvBuf->nodep->protocol=%d\n", pConvBuf->nodep->protocol));
	/* FINSコマンドからNTリンクコマンドに変換 */
	if (pConvBuf->nodep->protocol == PROTOTYPE_NTLK_CS1_NUM) {
		DBG_LOGP(("Ntlk: Ntlk_ConvSerial 2\n"));
		dwRet = NTCS1_FINStoSerial(pConvBuf);
	} else if (pConvBuf->nodep->protocol == PROTOTYPE_NTLK_CV_NUM) {
		DBG_LOGP(("Ntlk: Ntlk_ConvSerial 3\n"));
		dwRet = NTCV_FINStoSerial(pConvBuf);
	} else {
		DBG_LOGP(("Ntlk: Ntlk_ConvSerial 4\n"));
		dwRet = NTC_FINStoSerial(pConvBuf);
	}
	DBG_LOGP(("Ntlk: Ntlk_ConvSerial 5 dwRet=%d\n", dwRet));

	if (dwRet == 0) {
#ifdef __FGW_LOG_REPORT__
		FgwLog_report(ld->hLog, LOG_INFO, InfoConvFinsToSerial, gLogForms,
					  NULL, 0, ld->cUnitProcName);
#endif

		dwNextMode = M_SEND_SERIAL;	/* 次の状態へ遷移 ＞ 8:NTリンクコマンド送信(to RemoteUART) Ntlk_SendSerial() */
	} else {
		/* dwRetにエラーレスポンス用の終了コードが格納されている */
		MakeResponseHeader(&pConvBuf->finsCommand, &pConvBuf->finsResponse,
						   dwRet);
		dwNextMode = M_SEND_FINS;	/* 次の状態へ遷移 ＞ 5:Fins送信(to App) Ntlk_SendFins() */
	}
	return dwNextMode;
}

/*--------------------------------------------------------------------*/
/* 8 : NTリンクコマンド送信(to RemoteUART)                            */
/*--------------------------------------------------------------------*/
/* イベント：次の送信データを取得する。                               */
/*           SENDデータが存在する場合   ->10 or 9                     */
/*           SENDデータが存在しない場合 -> 4                          */
/* 次の状態 > 9:NTリンクコマンド受信(from RemoteUART) M_RECV_SERIAL   */
/* 次の状態 > 4:NTリンク→Finsフォーマット変換 M_CONV_FINS            */
/* 次の状態 > 10:NTリンクトークン受信待ち      M_RECV_TOKEN           */
/* 次の状態 > 12:エラー時処理                  M_ERROR                */
/*--------------------------------------------------------------------*/
/**
* <table border="1">
*   <tr><td>状態</td>      <td>8:NTリンクコマンド送信(to RemoteUART)</td></tr>
*   <tr><td>機能概要</td>  <td>次の送信データを取得する。<br>SENDデータが存在する場合   ->10 or 9<br>SENDデータが存在しない場合 -> 4 </td></tr>
*   <tr><td>次の状態</td>  <td>9:NTリンクコマンド受信(from RemoteUART) Ntlk_RecvSerial()</td></tr>
*   <tr><td>次の状態</td>  <td>4:NTリンク→Finsフォーマット変換 Ntlk_ConvFins()</td></tr>
*   <tr><td>次の状態</td>  <td>10:NTリンクトークン受信待ち Ntlk_RecvToken()</td></tr>
*   <tr><td>次の状態</td>  <td>12:エラー時処理 Ntlk_Error()</td></tr>
*   <tr><td>コール関数</td><td>GetSendSerialData(),SendCommandToRut()</td></tr>
* </table>
*
* @param pUnitLocalInfo ld  I:ユニット情報
* @return DWORD dwNextMode  次の状態
* @see GetSendSerialData()
* @see SendCommandToRut()
*/
/*--------------------------------------------------------------------*/
static DWORD Ntlk_SendSerial(pUnitLocalInfo ld)
{
	DWORD dwNextMode;
/*  DWORD dwEvent;  */
	DWORD dwRet;
	int nRet;
	BYTE *sendData;
	size_t size;
	pUnitSharedInfo sd = ld->pSharedUnitInfo;
	pConvertBuffer pConvBuf = &(ld->pSharedUnitInfo->ComResBuf);	/* 送受信用データ領域 */

	/* 状態遷移の初期化 */
	dwNextMode = sd->nspMode;

	DBG_LOGP(("Ntlk: Ntlk_SendSerial 0\n"));
	/* 次の送信データを取得する。 */
	dwRet = GetSendSerialData(pConvBuf, &sendData, &size);
	DBG_LOGP(("Ntlk: Ntlk_SendSerial 0a dwRet=%d\n", dwRet));

	/* 送信するデータに応じた次の状態を決定する。 */
	if (dwRet != cSEND_NONE) {
#ifdef NB_V1
		DBG_LOGP(("Ntlk: Ntlk_SendSerial 1\n"));
		rut_clr_rspLenN();
		DBG_LOGP(("Ntlk: Ntlk_SendSerial 2 sendData[%02X:%02X:%02X] size=%d\n", sendData[0], sendData[1], sendData[2], size));
		rut_sendN(size, sendData);
		DBG_LOGP(("Ntlk: Ntlk_SendSerial 3\n"));
		dwNextMode = M_RECV_SERIAL;	/* 次の状態へ遷移 ＞ 9:NTリンクコマンド受信(from RemoteUART) Ntlk_RecvSerial() */
#else
		if (sd->NodeInfo[0].connectionType == CONNECTION_TYPE_N_NUM) {
			dwNextMode = M_RECV_TOKEN;	/* 次の状態へ遷移 ＞ 10:NTリンクトークン受信待ち Ntlk_RecvToken() */
		} else {
			nRet =
				SendCommandToRut(FALSE, cRUT_DISPID_WRITE, sendData, size);
			if (nRet < 0) {
#ifdef __FGW_LOG_REPORT__
				FgwLog_report(ld->hLog, LOG_WARNING, WarnCommandSend,
							  gLogForms, NULL, 0, ld->cUnitProcName);
#endif
				dwNextMode = M_ERROR;	/* 次の状態へ遷移 ＞ 12:エラー時処理 Ntlk_Error() */
				return dwNextMode;
			}
#ifdef __FGW_LOG_REPORT__
			FgwLog_report(ld->hLog, LOG_INFO, InfoSendSerial, gLogForms,
						  NULL, 0, ld->cUnitProcName);
#endif
			dwNextMode = M_RECV_SERIAL;	/* 次の状態へ遷移 ＞ 9:NTリンクコマンド受信(from RemoteUART) Ntlk_RecvSerial() */
		}
#endif
	} else {
		/* 送信/受信を繰返し、送信データが存在しないため、  */
		/* 既にレスポンスがある状態に遷移している     */
		/* 次状態(Finsに変換)へ遷移 */
		dwNextMode = M_CONV_FINS;	/* 次の状態へ遷移 ＞ 4 : NTリンク→Finsフォーマット変換 Ntlk_ConvFins() */
	}
	return dwNextMode;
}

/*--------------------------------------------------------------------*/
/* 9 : NTリンクコマンド受信(from RemoteUART)                          */
/*--------------------------------------------------------------------*/
/* 次の状態 > 3:RUT通信条件設定                M_COMMPARAM            */
/* イベント：RUTからFinsデータ受信正常場合                            */
/* 次の状態 > 8:NTリンクコマンド送信(to RemoteUART)   M_SEND_SERIAL   */
/* イベント：F1パス受信の場合                                         */
/* 次の状態 > 11:NTリンクレスポンス要求        M_RESP_REQ             */
/* 次の状態 > 12:エラー時処理                  M_ERROR                */
/* 次の状態 > 13:エラー時処理(0206)            M_ERROR2               */
/* 次の状態 > 14:RUT切断処理                   M_DISCONNECT           */
/*--------------------------------------------------------------------*/
/**
* <table border="1">
*   <tr><td>状態</td>      <td>9:NTリンクコマンド受信(from RemoteUART)</td></tr>
*   <tr><td>機能概要</td>  <td>RemoteUARTからNTリンクコマンドを受信する。</td></tr>
*   <tr><td>次の状態</td>  <td>3:RUT通信条件設定 Ntlk_CommParam()</td></tr>
*   <tr><td>次の状態</td>  <td>8:NTリンクコマンド送信(to RemoteUART) Ntlk_SendSerial()</td></tr>
*   <tr><td>次の状態</td>  <td>11:NTリンクレスポンス要求 Ntlk_ResponseReq()</td></tr>
*   <tr><td>次の状態</td>  <td>12:エラー時処理 Ntlk_Error()</td></tr>
*   <tr><td>次の状態</td>  <td>13:エラー時処理(0206) Ntlk_Error2()</td></tr>
*   <tr><td>次の状態</td>  <td>14:RUT切断処理 Ntlk_DisConnect()</td></tr>
*   <tr><td>コール関数</td><td>GetSendSerialData(),SendCommandToRut(),NTLK_RecvSerialData(),SetComStatParity(),NTLK_CheckResponse(),NextSendSerialData(),Fins_cancelReceivedDataFromQueue()</td></tr>
* </table>
*
* @param pUnitLocalInfo ld  I:ユニット情報
* @return DWORD dwNextMode  次の状態
* @see GetSendSerialData()
* @see SendCommandToRut()
* @see NTLK_RecvSerialData()
* @see SetComStatParity()
* @see NTLK_CheckResponse()
* @see NextSendSerialData()
* @see Fins_cancelReceivedDataFromQueue()
*/
/*--------------------------------------------------------------------*/
static DWORD Ntlk_RecvSerial(pUnitLocalInfo ld)
{
	DWORD dwNextMode;
	DWORD dwEvent;
	DWORD dwRet;
	DWORD TimeOut;
/*  BOOL  bRet; */
	long lRet;
	pUnitSharedInfo sd = ld->pSharedUnitInfo;
	pConvertBuffer pConvBuf = &(ld->pSharedUnitInfo->ComResBuf);	/* 送受信用データ領域 */

	/* 状態遷移の初期化 */
	dwNextMode = sd->nspMode;

#ifdef NB_V1	//RUTがいない、内蔵rut.cで対応
	/* レスポンス監視の残り時間を得る（非NB_V1パスと同じ判定） */
	if ((int)SPMA_TRANSFER_IS_DISABLED == getSpmaTransferFlag())
	{	/* SPMA通信でない場合 */
		TimeOut = GetExTimeOut(sd->bSendUnitNo);
	}
	else
	{	/* SPMA通信の場合 */
		TimeOut = SPMA_TRANSFER_TIMEOUT;
	}
	// printf("Ntlk_RecvSerial: TimeOut=%lu ms  retryMax2=%lu retryCnt2=%lu\n",
	// 	(unsigned long)TimeOut, (unsigned long)sd->retryMax2, (unsigned long)sd->retryCnt2);
	dwRet = NTLK_RecvSerialData(pConvBuf, TimeOut);

	switch (dwRet) {
	/* 1フレーム受信完了                */
	case cRECV_TERMINATOR:
		/* 受信したフレームをチェック         */
		lRet = NTLK_CheckResponse(&pConvBuf->serialCommand, &pConvBuf->serialResponse);
		DBG_LOGP(("Ntlk: Ntlk_RecvSerial lRet = %ld\n", lRet));
		if (lRet == 0) {
// #ifdef NB_V1 //TODO: NS-V3コード同様なので要チェック
// 順番があとだったので無理だった
// 			// bPLCtypeを機種読み出しのレスポンスから取得して設定する
// 			// ただ NS-V2ではファイルから読み出した結果を正としているようなので
// 			// NB_V1でも同様にするか要検討
// 			{
// 				pHlkMsg pSendMsg = &pConvBuf->serialCommand;
// 				pHlkMsg pRecvMsg = &pConvBuf->serialResponse;
// 				DWORD		idx;		/* 受信フレーム数 */
// 				BYTE		ComHead;
// 				BYTE		ResHead;
// 				/* コマンドとレスポンスが一致しているかどうかのチェック */
// 				idx = pSendMsg->frameIndex;
// 				ComHead = pSendMsg->frame[idx][0];
// 				if (ComHead == 0xC2) {
// 					sd->bPLCtype = pRecvMsg->frame[idx][2];
// 				}
// 			}
// #endif
			/* 受信フレーム正常であれば、次のフレームを送信 */
			NextSendSerialData(pConvBuf);
			dwNextMode = M_SEND_SERIAL;	/* 次の状態へ遷移 ＞ 8:NTリンクコマンド送信(to RemoteUART) Ntlk_SendSerial() */
		} else {
			/* 不正コマンドを受信した場合、エラー処理を行う（コマンド再送） */
			DBGPRN_RUTC_S(("Ntlk_RecvSerial: NTLK_CheckResponse Failed lRet=%ld. Going M_ERROR2\n", lRet));
			dwNextMode = M_ERROR2;	/* 次の状態へ遷移 ＞ 12:エラー時処理 Ntlk_Error() */
		}
		break;

	/* F1パス受信の場合         */
	case cRECV_PASS:
		dwNextMode = M_RESP_REQ;	/* 次の状態へ遷移 ＞ 11:NTリンクレスポンス要求 Ntlk_ResponseReq() */
		break;

	/* ACK受信の場合          */
	case cRECV_ACK:
		/* 次のフレームを送信       */
		NextSendSerialData(pConvBuf);
		dwNextMode = M_SEND_SERIAL;	/* 次の状態へ遷移 ＞ 8:NTリンクコマンド送信(to RemoteUART) Ntlk_SendSerial() */
		break;
	case cRECV_NONE:
		/* NTLK_RecvSerialData内で受信リトライしたが不正データしか来なかった */
		DBGPRN_RUTC_S(("Ntlk_RecvSerial: cRECV_NONE (Invalid Data). Going M_ERROR2\n"));
		/* retryMax2はINIファイル値(RetryCnt2)をそのまま使用 */
		dwNextMode = M_ERROR2;
		break;

	case cRECV_TIMEOUT:
		/* タイムアウト: 指定時間内に応答なし */
		DBGPRN_RUTC_S(("Ntlk_RecvSerial: cRECV_TIMEOUT (%lu ms). Going M_ERROR2\n", (unsigned long)TimeOut));
		/* retryMax2はINIファイル値(RetryCnt2)をそのまま使用 */
		dwNextMode = M_ERROR2;
		break;

	/* その他の場合は受信継続     */
	default:
		break;
	}

	return dwNextMode;

#else
	/* レスポンス監視の残り時間を得る */
	if((int)SPMA_TRANSFER_IS_DISABLED == getSpmaTransferFlag())
	{	/* SPMA通信でない場合 */
		TimeOut = GetExTimeOut(sd->bSendUnitNo);
	}
	else
	{	/* SPMA通信の場合 */
		TimeOut = SPMA_TRANSFER_TIMEOUT;
	}
	/* 残り時間をタイムアウト値としてシリアルからの受信待ちを行う */
	dwEvent = RecvCommandFromRut(TimeOut);
	switch (dwEvent) {
	case cEVENT_OWN_COMMAND_3225_WRITE:	/* 3225(Write)コマンド */
#ifdef __FGW_LOG_REPORT__
		FgwLog_report(ld->hLog, LOG_INFO, InfoRecvSerial, gLogForms, NULL,
					  0, ld->cUnitProcName);
#endif
		dwRet = NTLK_RecvSerialData(pConvBuf, TimeOut);
		switch (dwRet) {
		/* 1フレーム受信完了                */
		case cRECV_TERMINATOR:
			if (sd->NodeInfo[0].connectionType == CONNECTION_TYPE_N_NUM) {
				/* NTリンク1:Nの場合はパリティ偶数セット    */
				SetComStatParity(sd, cRUT_PARITY_EVEN,
								 cRUTNTLKMODESET_ERRORHANDLINGOFF);
			}
			/* 受信したフレームをチェック         */
			lRet = NTLK_CheckResponse(&pConvBuf->serialCommand, &pConvBuf->serialResponse);
			if (lRet == 0) {
				/* 受信フレーム正常であれば、次のフレームを送信 */
				NextSendSerialData(pConvBuf);
				dwNextMode = M_SEND_SERIAL;	/* 次の状態へ遷移 ＞ 8:NTリンクコマンド送信(to RemoteUART) Ntlk_SendSerial() */
			} else {
				/* 不正コマンドを受信した場合、エラー処理を行う（コマンド再送） */
				DBGPRN_RUTC_S(("Ntlk_RecvSerial(EXT): NTLK_CheckResponse Failed lRet=%ld. Going M_ERROR2\n", lRet));
				dwNextMode = M_ERROR2;	/* 次の状態へ遷移 ＞ 12:エラー時処理 Ntlk_Error() */
			}
			break;

		/* F1パス受信の場合         */
		case cRECV_PASS:
			if (sd->NodeInfo[0].connectionType == CONNECTION_TYPE_N_NUM) {
				/* NTリンク1:Nの場合はパリティ偶数セット    */
				SetComStatParity(sd, cRUT_PARITY_EVEN, cRUTNTLKMODESET_ERRORHANDLINGOFF);
				dwNextMode = M_RESP_REQ;	/* 次の状態へ遷移 ＞ 11:NTリンクレスポンス要求 Ntlk_ResponseReq() */
			} else {
				/* NTリンク1:Nの以外の場合はPASSを無視し受信動作継続 */
			}
			break;

		/* ACK受信の場合          */
		case cRECV_ACK:
			/* 次のフレームを送信       */
			NextSendSerialData(pConvBuf);
			dwNextMode = M_SEND_SERIAL;	/* 次の状態へ遷移 ＞ 8:NTリンクコマンド送信(to RemoteUART) Ntlk_SendSerial() */
			break;

		/* その他の場合は受信継続     */
		default:
			break;
		}
		break;

	case cEVENT_OWN_COMMAND_3225_CONNECTED:	/* 3225(Connected)通知 */
		/* 自ユニットのキューをクリア */
		Fins_cancelReceivedDataFromQueue(sd->hFinsReceiver,
				sd->MyAddr.byUnitAddr);
#ifndef NB_V1	//暫定
		dwNextMode = M_COMMPARAM;	/* 次の状態へ遷移 ＞ 3:RUT通信条件設定 Ntlk_CommParam() */
#else
		/* 次状態(RUTは存在しないのでFins受信)に遷移 */
		dwNextMode = M_RECV_FINS;	/* 次の状態へ遷移 ＞ 6:Fins受信(from App) Ntlk_RecvFins() */
#endif
		break;

	case cEVENT_RECV_TIMEOUT:	/* タイムアウト */
		DBG_LOG(("Ntlk_RecvSerial cEVENT_RECV_TIMEOUT\n"));
		dwNextMode = M_ERROR;	/* 次の状態へ遷移 ＞ 12:エラー時処理 Ntlk_Error() */
		if (sd->NodeInfo[0].connectionType == CONNECTION_TYPE_N_NUM) {	/* NTリンク1:Nの場合 */
			sd->retryMax2 = 2;
			dwNextMode = M_ERROR2;	/* 次の状態へ遷移 ＞ 13:エラー時処理(0206) Ntlk_Error2() */
		}
		break;

	case cEVENT_OWN_COMMAND_3225_ERRORINFO:	/* エラー発生 */
		DBG_LOG(("Ntlk_RecvSerial cEVENT_OWN_COMMAND_3225_ERRORINFO\n"));
		dwNextMode = M_ERROR;	/* 次の状態へ遷移 ＞ 12:エラー時処理 Ntlk_Error() */
		if (sd->NodeInfo[0].connectionType == CONNECTION_TYPE_N_NUM) {	/* NTリンク1:Nの場合 */
			sd->retryMax2 = 5;
			dwNextMode = M_ERROR2;	/* 次の状態へ遷移 ＞ 13:エラー時処理(0206) Ntlk_Error2() */
		}
		break;

	case cEVENT_RECV_SIGNAL:	/* シグナル受信 */
		dwNextMode = M_DISCONNECT;	/* 次の状態へ遷移 ＞ 14:RUT切断処理 Ntlk_DisConnect() */
		break;

	default:
		break;
	}
	return dwNextMode;
#endif
}

/*--------------------------------------------------------------------*/
/* 10 : NTリンクトークン受信(from RemoteUART)                         */
/*--------------------------------------------------------------------*/
/* 次の状態 > 3:RUT通信条件設定                       M_COMMPARAM     */
/* 次の状態 > 9:NTリンクコマンド受信(from RemoteUART) M_RECV_SERIAL   */
/* 次の状態 > 12:エラー時処理                         M_ERROR         */
/*--------------------------------------------------------------------*/
/**
* <table border="1">
*   <tr><td>状態</td>      <td>10:NTリンクトークン受信(from RemoteUART)</td></tr>
*   <tr><td>機能概要</td>  <td></td></tr>
*   <tr><td>次の状態</td>  <td>3:RUT通信条件設定 Ntlk_CommParam()</td></tr>
*   <tr><td>次の状態</td>  <td>9:NTリンクコマンド受信(from RemoteUART) Ntlk_RecvSerial()</td></tr>
*   <tr><td>次の状態</td>  <td>12:エラー時処理 Ntlk_Error()</td></tr>
*   <tr><td>コール関数</td><td>GetSendSerialData(),GetRemainingTime(),RecvCommandFromRut(),NTLK_RecvOwnTokenData(),SendCommandToRut()</td></tr>
* </table>
*
* @param pUnitLocalInfo ld  I:ユニット情報
* @return DWORD dwNextMode  次の状態
* @see GetSendSerialData()
* @see GetRemainingTime()
* @see RecvCommandFromRut()
* @see NTLK_RecvOwnTokenData()
* @see SendCommandToRut()
*/
/*--------------------------------------------------------------------*/
static DWORD Ntlk_RecvToken(pUnitLocalInfo ld)
{
	/*  BOOL  bRet; *//* DTA NTLK_RecvOwnTokenData()のReturnをBOOLからDWORDへ変更のため削除 */
	DWORD dwRet;				/* DTA NTLK_RecvOwnTokenData()のReturnをBOOLからDWORDへ変更のため追加 */
	DWORD dwNextMode;
#ifdef NB_V1	//内蔵RUT(rut_thread1N())で処理するため実装不要
	dwNextMode = M_RECV_FINS;
#else
	DWORD dwEvent;
	DWORD TimeOut;
	BOOL bLoop = FALSE;			/* ループ条件     */
	int nRet;
	BYTE *sendData;
	size_t size;
	BYTE AckData = 0x06;		/* DTA Ack データ */
	/*  BYTE  NakData = 0xB0;*//* DTA Nak データ */
	/*  glob_buff ticksBuf;  *//* 現在のTicksを格納 */
	tFinsMsg tmpFinsMsg;
	BOOL bNeedResponse;

	pUnitSharedInfo sd = ld->pSharedUnitInfo;
	pConvertBuffer pConvBuf = &(ld->pSharedUnitInfo->ComResBuf);	/* 送受信用データ領域 */

	/* 状態遷移の初期化 */
	dwNextMode = sd->nspMode;

	GetSendSerialData(pConvBuf, &sendData, &size);	/* 送信データを取得する(存在有無はチェック済み) */

	while (bLoop == FALSE) {
		/* トークン受信待ち */
		if((int)SPMA_TRANSFER_IS_DISABLED == getSpmaTransferFlag())
		{	/* SPMA通信でない場合 */
			TimeOut = GetExTimeOut(sd->bSendUnitNo);	/* レスポンス監視のタイムアウト時間を得る */
		}
		else
		{	/* SPMA通信の場合 */
			TimeOut = SPMA_TRANSFER_TIMEOUT;
		}
		dwEvent = RecvCommandFromRut(TimeOut);	/* 残り時間をタイムアウト値としてシリアルからのトークン待ちを行う */

		switch (dwEvent) {
		case cEVENT_OWN_COMMAND_3225_WRITE:	/* トークン受信はここ */
			dwRet = NTLK_RecvOwnTokenData(sd, &pConvBuf->serialResponse);	/* DTA 追加ここから *//* 通常トークン */
			if (dwRet == TEAGE_TOKEN) {
				/* RUTからのレスポンスで無い場合、レシーブメッセージをバッファに格納する *//* DTA DUAL */
				if (PushFinsCommand(&pConvBuf->finsCommand, gdwEvent)) {
					/* TRUE リターンのとき、格納失敗、ビジーを返信する */
					bNeedResponse =
						mIsNeedResponse(&(pConvBuf->finsCommand.head));
					if (bNeedResponse == TRUE) {
						/* ビジーレスポンス生成 */
						MakeResponseHeader(&pConvBuf->finsCommand,
										   &tmpFinsMsg,
										   mMakeFinishCode(MRES_OTHER_ERR,
														   /*SRES_BUF_BUSY*/
														   SRES_RES_TOUT));
						Fins_sendData(sd->hFinsReceiver,
									  &(tmpFinsMsg.head), tmpFinsMsg.data,
									  tmpFinsMsg.dataSize);
					}
				}

				SendCommandToRut(FALSE, cRUT_DISPID_NTLKWRITE, &AckData, 1);	/* DTA ackを送信 */
				SetDuringSend(TRUE);	/* DTA 送信中フラグをセット */
				dwNextMode = M_T_RECV_SERIAL;	/* 次の状態へ遷移 ＞ 16:手上げコマンド受信(from RemoteUART))へ遷移 */

				bLoop = TRUE;
			} else if (dwRet == NORMAL_TOKEN) {	/* DTA 追加ここまで */
#if 0 /* APT03-002 20030421 if側がv3、else側がv1 */
				/*  SetComStatParity( sd, cRUT_PARITY_ODD, cRUTNTLKMODESET_ERRORHANDLINGON ); *//* 書込時はRUT側で自動切換 */
				/* コマンドを送信する     */
				nRet = SendCommandToRut(FALSE, cRUT_DISPID_NTLKWRITE, sendData, size);
#else
				SetComStatParity(sd, cRUT_PARITY_ODD, cRUTNTLKMODESET_ERRORHANDLINGON);
				/* コマンドを送信する           */
				nRet = SendCommandToRut(C_FINS_PCI_ICF_USE_BRIDGE | C_FINS_PCI_ICF_NO_ACK_RESPONSE,
									 cRUT_DISPID_WRITE, sendData, size);
#endif
				if (nRet < 0) {	/* 異常系 */
					dwNextMode = M_ERROR;	/* 次の状態へ遷移 ＞ 12:エラー時処理 Ntlk_Error() */
					return dwNextMode;
				}
				/*SetDuringSend( TRUE ); *//*♪ */
				dwNextMode = M_RECV_SERIAL;	/* 次の状態へ遷移 ＞ 9:NTリンクコマンド受信(from RemoteUART) Ntlk_RecvSerial() */
				bLoop = TRUE;
			}					/* if end */
			break;

		case cEVENT_OWN_COMMAND_3225_CONNECTED:	/* RUTからの再接続通知 */
#ifndef NB_V1	//暫定
			dwNextMode = M_COMMPARAM;	/* 次の状態へ遷移 ＞ 3:RUT通信条件設定 Ntlk_CommParam() */
#else
			/* 次状態(RUTは存在しないのでFins受信)に遷移 */
			dwNextMode = M_RECV_FINS;	/* 次の状態へ遷移 ＞ 6:Fins受信(from App) Ntlk_RecvFins() */
#endif
			bLoop = TRUE;
			break;

		case cEVENT_RECV_TIMEOUT:	/* 異常系 */
			dwNextMode = M_ERROR;	/* 次の状態へ遷移 ＞ 12:エラー時処理 Ntlk_Error() */
			bLoop = TRUE;
			break;

		default:
			break;
		}
	}

#endif
	return dwNextMode;
}

/*--------------------------------------------------------------------*/
/* 11 : NTリンクレスポンス要求                                        */
/*--------------------------------------------------------------------*/
/* 次の状態 > 3:RUT通信条件設定                M_COMMPARAM            */
/* 次の状態 > 9:NTリンクコマンド受信(from RemoteUART) M_RECV_SERIAL   */
/* 次の状態 > 12:エラー時処理                  M_ERROR                */
/*--------------------------------------------------------------------*/
/**
* <table border="1">
*   <tr><td>状態</td>      <td>11:NTリンクレスポンス要求</td></tr>
*   <tr><td>機能概要</td>  <td>RemoteUARTからトークンを待つ。トークンを受信した場合、パスを返す。</td></tr>
*   <tr><td>次の状態</td>  <td>3:RUT通信条件設定 Ntlk_CommParam()</td></tr>
*   <tr><td>次の状態</td>  <td>9:NTリンクコマンド受信(from RemoteUART) Ntlk_RecvSerial()</td></tr>
*   <tr><td>次の状態</td>  <td>12:エラー時処理 Ntlk_Error()</td></tr>
*   <tr><td>コール関数</td><td>GetRemainingTime(),RecvCommandFromRut(),NTLK_RecvOwnTokenData(),SendCommandToRut()</td></tr>
* </table>
*
* @param pUnitLocalInfo ld  I:ユニット情報
* @return DWORD dwNextMode  次の状態
* @see GetRemainingTime()
* @see RecvCommandFromRut()
* @see NTLK_RecvOwnTokenData()
* @see SendCommandToRut()
*/
/*--------------------------------------------------------------------*/
static DWORD Ntlk_ResponseReq(pUnitLocalInfo ld)
{
	/*BOOL  bRet; *//* DTA NTLK_RecvOwnTokenData()のReturnをBOOLからDWORDへ変更のため削除 */
	DWORD dwRet;				/* DTA NTLK_RecvOwnTokenData()のReturnをBOOLからDWORDへ変更のため追加 */
	DWORD dwNextMode;
#ifdef NB_V1	//内蔵RUT(rut_thread1N())で処理するため実装不要
	dwNextMode = M_RECV_FINS;
#else
	DWORD dwEvent;
	DWORD TimeOut;
	BOOL bLoop = FALSE;			/* ループ条件     */
	BYTE PassData;
	size_t size;

	pUnitSharedInfo sd = ld->pSharedUnitInfo;
	pConvertBuffer pConvBuf = &(ld->pSharedUnitInfo->ComResBuf);	/* 送受信用データ領域 */

	dwNextMode = sd->nspMode;/* 状態遷移の初期化 */
	
	PassData = 0xE0;/* PASS(E0)を送信データとしてセット       */
	size = 1;

	while (bLoop == FALSE) {
		/* トークン受信待ち */
		if((int)SPMA_TRANSFER_IS_DISABLED == getSpmaTransferFlag())
		{	/* SPMA通信でない場合 */
			TimeOut = GetExTimeOut(sd->bSendUnitNo); /* レスポンス監視のタイムアウト時間を得る */
		}
		else
		{	/* SPMA通信の場合 */
			TimeOut = SPMA_TRANSFER_TIMEOUT;
		}
		dwEvent = RecvCommandFromRut(TimeOut);/* 残り時間をタイムアウト値としてシリアルからのトークン待ちを行う */
		switch (dwEvent) {
		case cEVENT_OWN_COMMAND_3225_WRITE:
			/*      bRet = NTLK_RecvOwnTokenData( sd, &pConvBuf->serialResponse );  *//* DTA Return型変更 */
			/*      if( bRet == TRUE ){                                             *//* DTA Return型変更 */
			dwRet = NTLK_RecvOwnTokenData(sd, &pConvBuf->serialResponse);
			if (dwRet == NORMAL_TOKEN) {
#if 0 /* データログ部品がある画面でNS中継のSPMA中にパスが遅れる現象 改善 20030421 if側がv3、else側がv1 */
				/*  SetComStatParity( sd, cRUT_PARITY_ODD, cRUTNTLKMODESET_ERRORHANDLINGON ); *//* 書込時はRUT側で自動切換 */
				SendCommandToRut(FALSE, cRUT_DISPID_NTLKWRITE, &PassData, size);/* PASS(E0)を送信する     */
#else
				SetComStatParity(sd, cRUT_PARITY_ODD, cRUTNTLKMODESET_ERRORHANDLINGON);
				SendCommandToRut(C_FINS_PCI_ICF_USE_BRIDGE | C_FINS_PCI_ICF_NO_ACK_RESPONSE, cRUT_DISPID_WRITE, &PassData, size); /* PASS(E0)を送信する */
#endif
				/*pConvBuf->serialResponse.msgLen = 0; *//*♪ */
				dwNextMode = M_RECV_SERIAL;	/* 次の状態へ遷移 ＞ 9:NTリンクコマンド受信(from RemoteUART) Ntlk_RecvSerial() */
				bLoop = TRUE;
			}
			break;
		case cEVENT_OWN_COMMAND_3225_CONNECTED:	/* RUTからの再接続通知 */
#ifndef NB_V1	//暫定
			dwNextMode = M_COMMPARAM;	/* 次の状態へ遷移 ＞ 3:RUT通信条件設定 Ntlk_CommParam() */
			bLoop = TRUE;
#else
			dwNextMode = M_RECV_FINS;	/* 次の状態へ遷移 ＞ 3:RUT通信条件設定 Ntlk_CommParam() */
			bLoop = TRUE;
			break;//breakが無いのはバグとしか思えないので追加した
#endif
		case cEVENT_RECV_TIMEOUT:
			dwNextMode = M_ERROR;	/* 次の状態へ遷移 ＞ 12:エラー時処理 Ntlk_Error() */
			bLoop = TRUE;
			break;

		default:
			break;
		}
	}
#endif
	return dwNextMode;
}

/*--------------------------------------------------------------------*/
/* 12 : エラー処理                                                    */
/*--------------------------------------------------------------------*/
/* 次の状態 > 5:Fins送信(to App)               M_SEND_FINS            */
/* 次の状態 > 8:NTリンクコマンド送信(to RemoteUART)   M_SEND_SERIAL   */
/*--------------------------------------------------------------------*/
/**
* <table border="1">
*   <tr><td>状態</td>      <td>12:エラー処理</td></tr>
*   <tr><td>機能概要</td>  <td>エラー処理を実行</td></tr>
*   <tr><td>次の状態</td>  <td>5:Fins送信(to App) Ntlk_SendFins()</td></tr>
*   <tr><td>次の状態</td>  <td>8:NTリンクコマンド送信(to RemoteUART) Ntlk_SendSerial()</td></tr>
*   <tr><td>コール関数</td><td>MakeResponseHeader(),SetComStatParity(),ClearConvertBuffer(),_os_getsys()</td></tr>
* </table>
*
* @param pUnitLocalInfo ld  I:ユニット情報
* @return DWORD dwNextMode  次の状態
* @see MakeResponseHeader()
* @see SetComStatParity()
* @see ClearConvertBuffer()
* @see _os_getsys()
*/
/*--------------------------------------------------------------------*/
static DWORD Ntlk_Error(pUnitLocalInfo ld)
{
	DWORD dwNextMode;
#ifndef NB_V1
	glob_buff ticksBuf;			/* 現在のTicksを格納      */
#endif
	pUnitSharedInfo sd = ld->pSharedUnitInfo;
	pConvertBuffer pConvBuf = &(ld->pSharedUnitInfo->ComResBuf);	/* 送受信用データ領域 */

	/* 状態遷移の初期化 */
	dwNextMode = sd->nspMode;

	if (sd->retryCnt >= sd->retryMax) {
#ifdef __FGW_LOG_REPORT__
		FgwLog_report(ld->hLog, LOG_WARNING, WarnRetryOver, gLogForms,
					  NULL, 0, ld->cUnitProcName, sd->retryCnt);
#endif
		MakeResponseHeader(&pConvBuf->finsCommand, &pConvBuf->finsResponse, mMakeFinishCode(MRES_OTHER_ERR, SRES_RES_TOUT));	/* 0205 */
#ifndef NB_V1	//RUTがいない、内蔵rut.cで対応
		/* 2000/04/29 M.Fujii */
		/* set Parity=EVEN to receive Token */
		if (sd->NodeInfo[0].connectionType == CONNECTION_TYPE_N_NUM) {
			/* NTリンク1:Nの場合はパリティ偶数セット    */
			SetComStatParity(sd, cRUT_PARITY_EVEN,
							 cRUTNTLKMODESET_ERRORHANDLINGOFF);
		}
#endif
		dwNextMode = M_SEND_FINS;	/* 次の状態へ遷移 ＞ 5:Fins送信(to App) Ntlk_SendFins() */
	} else {

#ifndef NB_V1	//RUTがいない、内蔵rut.cで対応
		/* set Parity=EVEN to receive Token */
		if (sd->NodeInfo[0].connectionType == CONNECTION_TYPE_N_NUM) {
			/* NTリンク1:Nの場合はパリティ偶数セット    */
			SetComStatParity(sd, cRUT_PARITY_EVEN,
							 cRUTNTLKMODESET_ERRORHANDLINGOFF);
		}
#endif

		/* リトライ回数のインクリメント */
		sd->retryCnt++;

		/* 途中までの受信データが残る可能性があるため、シリアルからの受信バッファをクリア */
		ClearConvertBuffer(pConvBuf, cSERIALRESPONSE_BACKUP);
		pConvBuf->serialResponse.frameCount = pConvBuf->serialCommand.frameIndex;

#ifndef NB_V1
		/* 外部へのコマンド発行時のTicksを更新 */
		if (_os_getsys(offsetof(sysglobs, d_ticks), 4, &ticksBuf) == 0) {
			sd->startTicks = ticksBuf.lng;
		} else {
			sd->startTicks = 0;
		}
#endif
		dwNextMode = M_SEND_SERIAL;	/* 次の状態へ遷移 ＞ 8:NTリンクコマンド送信(to RemoteUART) Ntlk_SendSerial() */
	}

	return dwNextMode;
}

/*--------------------------------------------------------------------*/
/* 13 : エラー処理(0206)                                              */
/*--------------------------------------------------------------------*/
/* 次の状態 > 5:Fins送信(to App)               M_SEND_FINS            */
/* 次の状態 > 8:NTリンクコマンド送信(to RemoteUART)   M_SEND_SERIAL   */
/*--------------------------------------------------------------------*/
/**
* <table border="1">
*   <tr><td>状態</td>      <td>13:エラー処理(0206)</td></tr>
*   <tr><td>機能概要</td>  <td>エラー処理を実行</td></tr>
*   <tr><td>次の状態</td>  <td>5:Fins送信(to App) Ntlk_SendFins()</td></tr>
*   <tr><td>次の状態</td>  <td>8:NTリンクコマンド送信(to RemoteUART) Ntlk_SendSerial()</td></tr>
*   <tr><td>コール関数</td><td>MakeResponseHeader(),SetComStatParity(),ClearConvertBuffer(),_os_getsys()</td></tr>
* </table>
*
* @param pUnitLocalInfo ld  I:ユニット情報
* @return DWORD dwNextMode  次の状態
* @see MakeResponseHeader()
* @see SetComStatParity()
* @see ClearConvertBuffer()
* @see _os_getsys()
*/
/*--------------------------------------------------------------------*/
static DWORD Ntlk_Error2(pUnitLocalInfo ld)
{
	DWORD dwNextMode;
#ifndef NB_V1
	glob_buff ticksBuf;			/* 現在のTicksを格納      */
#endif
	pUnitSharedInfo sd = ld->pSharedUnitInfo;
	pConvertBuffer pConvBuf = &(ld->pSharedUnitInfo->ComResBuf);	/* 送受信用データ領域 */

	/* 状態遷移の初期化 */
	dwNextMode = sd->nspMode;

	/* 2004.07.12 T.Ohtani */
	/* 0206受信時は、最大5回のリトライを行う */
/*	sd->retryMax2 = 5;	*/

	DBG_LOGP(("Ntlk_Error2 sd->retryMax2=%ld\n",sd->retryMax2));

	if (sd->retryCnt2 >= sd->retryMax2) {
#ifdef __FGW_LOG_REPORT__
		FgwLog_report(ld->hLog, LOG_WARNING, WarnRetryOver, gLogForms,
					  NULL, 0, ld->cUnitProcName, sd->retryCnt2);
#endif
		/* レスポンスタイムアウトをAppに通知 */
		MakeResponseHeader(&pConvBuf->finsCommand, &pConvBuf->finsResponse, mMakeFinishCode(MRES_OTHER_ERR, SRES_RES_TOUT + 1));	/* 0206 */

#ifndef NB_V1	//RUTがいない、内蔵rut.cで対応
		/* 2000/04/29 M.Fujii */
		/* set Parity=EVEN to receive Token */
		if (sd->NodeInfo[0].connectionType == CONNECTION_TYPE_N_NUM) {
			/* NTリンク1:Nの場合はパリティ偶数セット    */
			SetComStatParity(sd, cRUT_PARITY_EVEN,
							 cRUTNTLKMODESET_ERRORHANDLINGOFF);
		}
#endif
		dwNextMode = M_SEND_FINS;	/* 次の状態へ遷移 ＞ 5:Fins送信(to App) Ntlk_SendFins() */
	} else {

#ifndef NB_V1	//RUTがいない、内蔵rut.cで対応
		/* set Parity=EVEN to receive Token */
		if (sd->NodeInfo[0].connectionType == CONNECTION_TYPE_N_NUM) {
			/* NTリンク1:Nの場合はパリティ偶数セット    */
			SetComStatParity(sd, cRUT_PARITY_EVEN,
							 cRUTNTLKMODESET_ERRORHANDLINGOFF);
		}
#endif

		/* リトライ回数のインクリメント */
		sd->retryCnt2++;

		/* 途中までの受信データが残る可能性があるため、シリアルからの受信バッファをクリア */
		ClearConvertBuffer(pConvBuf, cSERIALRESPONSE_BACKUP);
		pConvBuf->serialResponse.frameCount = pConvBuf->serialCommand.frameIndex;
		
		/* 外部へのコマンド発行時のTicksを更新 */
#ifndef NB_V1
		if (_os_getsys(offsetof(sysglobs, d_ticks), 4, &ticksBuf) == 0) {
			sd->startTicks = ticksBuf.lng;
		} else {
			sd->startTicks = 0;
		}
#endif
		dwNextMode = M_SEND_SERIAL;	/* 次の状態へ遷移 ＞ 8:NTリンクコマンド送信(to RemoteUART) Ntlk_SendSerial() */
	}

	return dwNextMode;
}

/*--------------------------------------------------------------------*/
/* 14 : RemoteUART切断処理                                            */
/*--------------------------------------------------------------------*/
/* イベント：Disconnectレスポンス受信                                 */
/*           Disconnectコマンド送信エラー                             */
/* 次の状態 > 15:NTLK終了処理                   M_TERMINATE           */
/*--------------------------------------------------------------------*/
/**
* <table border="1">
*   <tr><td>状態</td>      <td>14:RemoteUART切断処理</td></tr>
*   <tr><td>機能概要</td>  <td>RemoteUARTの切断処理をする。</td></tr>
*   <tr><td>次の状態</td>  <td>15:NTLK終了処理Ntlk_Terminate()</td></tr>
*   <tr><td>コール関数</td><td>SendCommandToRut(),RecvResponseFromRut()</td></tr>
* </table>
*
* @param pUnitLocalInfo ld  I:ユニット情報
* @return DWORD dwNextMode  次の状態
* @see SendCommandToRut()
* @see RecvResponseFromRut()
*/
/*--------------------------------------------------------------------*/
static DWORD Ntlk_DisConnect(pUnitLocalInfo ld)
{
	DWORD dwEvent;
	DWORD dwNextMode;
#ifndef NB_V1	//RUTがいないので実装不要
	int nRet;
	pUnitSharedInfo sd = ld->pSharedUnitInfo;

	/* 状態遷移の初期化 */
	dwNextMode = sd->nspMode;

	/* Disconnectコマンド設定 */
	nRet = SendCommandToRut(TRUE, cRUT_DISPID_DISCONNECT, NULL, 0);
	if (nRet < 0) {
#ifdef __FGW_LOG_REPORT__
		FgwLog_report(ld->hLog, LOG_ERR, ErrDisConnectSend, gLogForms,
					  NULL, 0, ld->cUnitProcName);
#endif
		dwNextMode = M_TERMINATE;	/* 次の状態へ遷移 ＞ 15:NTLK終了処理Ntlk_Terminate() */
		return dwNextMode;
	}

	/* Disconnectレスポンス確認 */
	dwEvent = RecvResponseFromRut(cRUT_DISPID_DISCONNECT, NULL, 0);
	switch (dwEvent) {
	case cEVENT_OWN_RESPONSE_SUCCESS:	/* 正常レスポンス */
#ifdef __FGW_LOG_REPORT__
		FgwLog_report(ld->hLog, LOG_INFO, InfoDisconnectRut, gLogForms,
					  NULL, 0, ld->cUnitProcName);
#endif
		break;
	default:
#ifdef __FGW_LOG_REPORT__
		FgwLog_report(ld->hLog, LOG_ERR, ErrDisConnectRut, gLogForms, NULL,
					  0, ld->cUnitProcName);
#endif
		break;
	}
#endif

	/*(正常/異常に関らずNTLK終了処理) */
	dwNextMode = M_TERMINATE;	/* 次の状態へ遷移 ＞ 15:NTLK終了処理Ntlk_Terminate() */

	return dwNextMode;
}

/*--------------------------------------------------------------------*/
/* 15 : NTLK終了処理                                                  */
/*--------------------------------------------------------------------*/
/* イベント：なし                                                     */
/* 次の状態 > 16:終了状態                       M_END                 */
/*--------------------------------------------------------------------*/
/**
* <table border="1">
*   <tr><td>状態</td>      <td>15:NTLK終了処理</td></tr>
*   <tr><td>機能概要</td>  <td>NTLKの終了処理をする。無条件で次の状態に遷移する。</td></tr>
*   <tr><td>次の状態</td>  <td>16:終了状態</td></tr>
*   <tr><td>コール関数</td><td>なし</td></tr>
* </table>
*
* @param pUnitLocalInfo ld  I:ユニット情報
* @return DWORD dwNextMode  次の状態
*/
/*--------------------------------------------------------------------*/
static DWORD Ntlk_Terminate(pUnitLocalInfo ld)
{
	DWORD dwNextMode;

	dwNextMode = M_END;			/* 次の状態へ遷移 ＞ 16:終了状態 */

	return dwNextMode;
}

/*--------------------------------------------------------------------*/
/*  RUTへの送信データ取得関数                                         */
/*--------------------------------------------------------------------*/
DWORD GetSendSerialData(pConvertBuffer pConvBuf,
						BYTE ** sendData, size_t * size)
{
	DWORD index;
	DWORD dwRet = 1;

	index = pConvBuf->serialCommand.frameIndex;
	if (index < pConvBuf->serialCommand.frameCount) {
		*size = pConvBuf->serialCommand.frameLen[index];
		*sendData = pConvBuf->serialCommand.frame[index];
	} else {
		*sendData = pConvBuf->serialCommand.frame[0];
		*size = 0;
		dwRet = cSEND_NONE;
	}
	return dwRet;
}

/*--------------------------------------------------------------------*/
/*  RUTへの送信データ取得関数                                         */
/*--------------------------------------------------------------------*/
DWORD NextSendSerialData(pConvertBuffer pConvBuf)
{
	return (pConvBuf->serialCommand.frameIndex)++;
}

#ifndef NB_V1	//RUTがいないので実装不要
/*--------------------------------------------------------------------*/
/*  パリティ切り替え関数                                              */
/*--------------------------------------------------------------------*/
void SetComStatParity(pUnitSharedInfo sd, BYTE bParity, BYTE bErrorSignal)
{
	tSetNtlkStatParameter CmdBuf;	/* COM条件設定用 */

	/* パリティセット(SetCommParamコマンド設定) */
	SETDCHANNEL(CmdBuf.RutSetCOMStatCommandParameter.baudRate2,
				CmdBuf.RutSetCOMStatCommandParameter.baudRate1,
				sd->ComStat.baudRate);
	CmdBuf.RutSetCOMStatCommandParameter.byteSize = sd->ComStat.dataBits;
	CmdBuf.RutSetCOMStatCommandParameter.stopBits = sd->ComStat.stopBits;
	CmdBuf.RutSetCOMStatCommandParameter.parity = bParity;
	CmdBuf.byIsSendErrorHandling = bErrorSignal;
	CmdBuf.byRSControlMode = cRUTNTLKMODESET_RSAUTOCTRL;
	CmdBuf.byUnitNo = sd->NodeInfo[0].goki;

	/* パリティ変更をRUTへ送信（レスポンス不要） */
	SendCommandToRut(FALSE, cRUT_DISPID_SETNTLKSTAT, (BYTE *) & CmdBuf,
					 sizeof(CmdBuf));
}
#endif

/*--------------------------------------------------------------------*/
/*  レスポンス監視の残り時間を得る                                    */
/*--------------------------------------------------------------------*/
DWORD GetRemainingTime(DWORD dwTimeOut)
{
#ifndef NB_V1	//暫定
	glob_buff ticksBuf;			/* 現在のTicksを格納      */
	DWORD dwTime;				/* タイムアウト値(ms)     */
	pUnitSharedInfo sd = gUnitLocalInfo->pSharedUnitInfo;

	/* 外部へのコマンド発行時からの経過Ticksでタイムアウトを判断 */
	if ((_os_getsys(offsetof(sysglobs, d_ticks), 4, &ticksBuf) != 0)
		|| (sd->startTicks == 0)) {
		dwTime = dwTimeOut;
	} else {
		dwTime = (ticksBuf.lng - sd->startTicks) / CLOCKS_PER_SEC * 1000;
		if (dwTime >= dwTimeOut) {
			return 0;
		}
		dwTime = dwTimeOut - dwTime;
	}
#else
	DWORD dwTime;				/* タイムアウト値(ms)     */
	dwTime = dwTimeOut;
#endif
	return dwTime;
}

/*--------------------------------------------------------------------*/
/*	個別設定のタイムアウト監視時間を設定する                          */
/*--------------------------------------------------------------------*/
BOOL SetExTimeOut(BYTE bUnitNo, DWORD dwTimeOut)
{
	int nIndex;
	BYTE bStockUnitNo;
	pUnitSharedInfo sd = gUnitLocalInfo->pSharedUnitInfo;
	
	/* 指定ユニットNo.の情報を検索する */
	for (nIndex = 0; nIndex < cTIMEOUT_STOCK_MAX; nIndex++) {
		bStockUnitNo = sd->exTimeOut[nIndex].bUnitNo;
		if (bStockUnitNo == bUnitNo) {		/* 既に指定ユニットのレコードが存在する */
			break;
		}
		else if (bStockUnitNo == 255) {		/* 空きがある */
			break;
		}
	}

	if (nIndex >= cTIMEOUT_STOCK_MAX) {
		return FALSE;	/* 登録不可 */
	}

	/* ユニットNo.とタイムアウト監視時間を格納 */
	sd->exTimeOut[nIndex].bUnitNo = bUnitNo;
	sd->exTimeOut[nIndex].dwTimeOut = dwTimeOut;

	/* V7.00M */
	sd->timeOut = dwTimeOut;

	return TRUE;
}

/*--------------------------------------------------------------------*/
/*	個別設定のタイムアウト監視時間を取得する                          */
/*--------------------------------------------------------------------*/
DWORD GetExTimeOut(BYTE bUnitNo)
{
	int nIndex;
	BYTE bStockUnitNo;
	pUnitSharedInfo sd = gUnitLocalInfo->pSharedUnitInfo;
	
	/* 指定ユニットNo.の情報を検索する */
	for (nIndex = 0; nIndex < cTIMEOUT_STOCK_MAX; nIndex++) {
		bStockUnitNo = sd->exTimeOut[nIndex].bUnitNo;
		if (bStockUnitNo == bUnitNo) {		/* 指定ユニットのレコードが存在する */
			return sd->exTimeOut[nIndex].dwTimeOut;
		}
		else if (bStockUnitNo == 255) {
			break;
		}
	}

	return sd->timeOut;		/* デフォルトのタイムアウト監視時間を返す */
}

/*--------------------------------------------------------------------*/
/* 16 : 手上げコマンド受信(from RemoteUART)                           */
/*--------------------------------------------------------------------*/
/**
* <table border="1">
*   <tr><td>状態</td>      <td>16:手上げコマンド受信(from RemoteUART)</td></tr>
*   <tr><td>機能概要</td>  <td>手上げ機能実現のために追加。手上げコマンドを受信する。</td></tr>
*   <tr><td>次の状態</td>  <td>17:手上げFinsレスポンス受信(from App) Ntlk_TRecvFins()</td></tr>
*   <tr><td>次の状態</td>  <td>3:RUT通信条件設定 Ntlk_CommParam()</td></tr>
*   <tr><td>次の状態</td>  <td>14:RUT切断処理 Ntlk_DisConnect()</td></tr>
*   <tr><td>コール関数</td><td>RecvCommandFromRut(),NTLK_RecvSerialData(),NTLK_CheckCommand(),NTCS1_TSerialtoFINS(),ClearConvertBuffer(),SendCommandToApp(),Fins_cancelReceivedDataFromQueue()</td></tr>
* </table>
*
* @param pUnitLocalInfo ld  I:ユニット情報
* @return DWORD dwNextMode  次の状態
* @see RecvCommandFromRut()
* @see NTLK_RecvSerialData()
* @see NTLK_CheckCommand()
* @see NTCS1_TSerialtoFINS()
* @see ClearConvertBuffer()
* @see SendCommandToApp()
* @see Fins_cancelReceivedDataFromQueue()
*/
/*--------------------------------------------------------------------*/
static DWORD Ntlk_TRecvSerial(pUnitLocalInfo ld)
{
	DWORD dwNextMode;
	DWORD dwEvent;
	DWORD dwRet;
	DWORD TimeOut;
	long lRet;
	pUnitSharedInfo sd = ld->pSharedUnitInfo;
	pConvertBuffer pConvBuf = &(sd->ComResBuf);	/* 送受信用データ領域 */
	BOOL bNeedResponse;			/* レスポンス必要 / 不必要判定フラグ  */
	tFinsMsg CmdFins;

	dwNextMode = sd->nspMode;	/* 状態遷移の初期化 */

	if((int)SPMA_TRANSFER_IS_DISABLED == getSpmaTransferFlag())
	{	/* SPMA通信でない場合 */
		TimeOut = sd->TtimeOut;	/* レスポンス監視のタイムアウト時間を得る */
	}
	else
	{	/* SPMA通信の場合 */
		TimeOut = SPMA_TRANSFER_TIMEOUT;
	}
	dwEvent = RecvCommandFromRut(TimeOut);	/* 残り時間をタイムアウト値としてシリアルからの受信待ちを行う */
	switch (dwEvent) {
	case cEVENT_OWN_COMMAND_3225_WRITE:	/* 3225(Write)コマンド */
#ifdef __FGW_LOG_REPORT__
		FgwLog_report(ld->hLog, LOG_INFO, InfoRecvSerial, gLogForms, NULL,
					  0, ld->cUnitProcName);
#endif
		dwRet = NTLK_RecvSerialData(pConvBuf, TimeOut);	/* 触るのはSerialResponse */
		switch (dwRet) {
		case cRECV_TERMINATOR:	/* 1フレーム受信完了                */
			SetDuringSend(FALSE);
			lRet = NTLK_CheckCommand(&pConvBuf->serialResponse);	/* 受信したフレームをチェック */

			if (lRet == 0) {

				dwRet = NTCS1_TSerialtoFINS(&pConvBuf->serialResponse, &CmdFins);	/* 正常フレームなのでAPP宛FINSコマンドに変換 */

				ClearConvertBuffer(pConvBuf,
								   cSERIALRESPONSE_BACKUP |
								   cFINSRESPONSE_BACKUP);
				if (TRUE == dwRet) {
					int iRet;

					bNeedResponse = mIsNeedResponse(&(CmdFins.head));	/* レスポンス必要 / 不必要確認 */
					iRet = SendCommandToApp(&CmdFins);	/* アプリケーションへのコマンド送信 */
					if (bNeedResponse == TRUE) {
						if (iRet < 0) {
							dwNextMode = M_T_RECV_FINS;	/* 次の状態へ遷移 ＞ 17:手上げFinsレスポンス受信(from App) Ntlk_TRecvFins() */
							return dwNextMode;
						}
						dwNextMode = M_T_RECV_FINS;	/* 次の状態へ遷移 ＞ 17:手上げFinsレスポンス受信(from App) Ntlk_TRecvFins() */
					} else {
						SetDuringSend(FALSE);
						dwNextMode = M_RECV_FINS;	/* 次の状態へ遷移 ＞ 6:Fins受信(from App) Ntlk_RecvFins() */
						return dwNextMode;
					}
				} else {
					SetDuringSend(FALSE);
					dwNextMode = M_RECV_FINS;	/* 次の状態へ遷移 ＞ 6:Fins受信(from App) Ntlk_RecvFins() */
				}
			} else {
				SetDuringSend(FALSE);
				dwNextMode = M_RECV_FINS;	/* 次の状態へ遷移 ＞ 6:Fins受信(from App) Ntlk_RecvFins() */
			}
			break;

		default:				/* その他の場合は受信継続     */
			break;
		}
		break;

	case cEVENT_OWN_COMMAND_3225_CONNECTED:	/* 3225(Connected)通知 */
		Fins_cancelReceivedDataFromQueue(sd->hFinsReceiver, sd->MyAddr.byUnitAddr);	/* 自ユニットのキューをクリア */
		SetDuringSend(FALSE);
#ifndef NB_V1	//暫定
		dwNextMode = M_COMMPARAM;	/* 再接続通知 *//* 次の状態へ遷移 ＞ 3:RUT通信条件設定 Ntlk_CommParam() */
#else
		/* 次状態(RUTは存在しないのでFins受信)に遷移 */
		dwNextMode = M_RECV_FINS;	/* 次の状態へ遷移 ＞ 6:Fins受信(from App) Ntlk_RecvFins() */
#endif
		break;

	case cEVENT_RECV_TIMEOUT:
	case cEVENT_OWN_COMMAND_3225_ERRORINFO:	/* エラー発生 */
		ClearConvertBuffer(pConvBuf,
						   cSERIALRESPONSE_BACKUP | cFINSRESPONSE_BACKUP);
		SetDuringSend(FALSE);

		dwNextMode = M_RECV_FINS;	/* 次の状態へ遷移 ＞ 6:Fins受信(from App) Ntlk_RecvFins() */
		break;

	case cEVENT_RECV_SIGNAL:	/* シグナル受信(異常によりRUT切断処理) */
		dwNextMode = M_DISCONNECT;	/* 次の状態へ遷移 ＞ 14:RUT切断処理 Ntlk_DisConnect() */
		break;

	default:
		break;
	}

	return dwNextMode;
}

/*--------------------------------------------------------------------*/
/* 17 : 手上げFinsレスポンス受信(from App))                           */
/*--------------------------------------------------------------------*/
/* 次の状態 > 6 : Fins受信(from App)                 M_RECV_FINS      */
/*--------------------------------------------------------------------*/
/**
* <table border="1">
*   <tr><td>状態</td>      <td>17 : 手上げFinsレスポンス受信(from App)</td></tr>
*   <tr><td>機能概要</td>  <td>手上げ機能実現のために追加。上位アプリケーションからの手上げレスポンス受信する。
*                              手上げレスポンス送信までの処理をRecvResponseFromApp()へ委譲。</td></tr>
*   <tr><td>次の状態</td>  <td>6 : Fins受信(from App) Ntlk_RecvFins()</td></tr>
*   <tr><td>コール関数</td><td>RecvResponseFromApp(),ClearConvertBuffer()</td></tr>
* </table>
*
* @param pUnitLocalInfo ld  I:ユニット情報
* @return DWORD dwNextMode  次の状態
* @see RecvResponseFromApp()
* @see ClearConvertBuffer()
*/
/*--------------------------------------------------------------------*/
static DWORD Ntlk_TRecvFins(pUnitLocalInfo ld)
{
	DWORD dwNextMode;
	pUnitSharedInfo sd = ld->pSharedUnitInfo;
	pConvertBuffer pConvBuf = &(ld->pSharedUnitInfo->ComResBuf);	/* 送受信用データ領域 */

	dwNextMode = sd->nspMode;	/* 状態遷移の初期化 */

	RecvResponseFromApp();		/* アプリケーションからのレスポンス受信 （手上げトークンに対するパス送信もおこなう） */

	ClearConvertBuffer(pConvBuf, cTALL_BACKUP);	/* 途中までの受信データが残る可能性があるため、シリアルからの受信バッファをクリア */
	dwNextMode = M_RECV_FINS;	/* 次の状態へ遷移 ＞ 6:Fins受信(from App) Ntlk_RecvFins() */

	return dwNextMode;
}
