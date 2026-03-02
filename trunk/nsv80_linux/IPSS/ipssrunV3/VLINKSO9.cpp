// ============================================================================
// @(h) VLINKSO9.cpp

//	
//	VLINKS OS9000ダミー関数
//	

#include "IPSSCommonInclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

static ULONG ulSeq;
static USHORT 	_ulOpenN_Number=0;
//-------------------------------------------------------------------
// PURPOSE  : SMEM との接続
// RETURN   : NO_ERROR : OK 	SMEM_ERR_HANDLE(-1) : NG
// ARGUMENT : u	: open parameter
//
//-- DESCRIPTION ----------------------------------------------------
//-------------------------------------------------------------------
ULONG WINAPI VLA_OpenN(struct VLA_Open_ParaN *u, HANDLE *hHandle)
{
	ASSERT(hHandle != NULL);

	int			i;
	/*****	EventMemoryをオープンする	*****/
	_ulOpenN_Number++;
	// VLINKSハンドルを返す  
	*hHandle = (HANDLE)&_ulOpenN_Number;
	
    return(NO_ERROR);
}
//-------------------------------------------------------------------
// PURPOSE  : SMEM との接続解除
// RETURN   : なし
// ARGUMENT : なし
//
//-- DESCRIPTION ----------------------------------------------------
//-------------------------------------------------------------------
VOID WINAPI VLA_CloseN( HANDLE hHandle )
{
	int			i;
#ifdef	NB_V1
	if(hHandle==NULL) return;
#else
	if(hHandle<=0) return;
#endif
}
//-------------------------------------------------------------------
// PURPOSE  : ワード共有メモリを一括でリード
// RETURN   : APIRET (OS/2 マニュアル参照)
// ARGUMENT : ulMtype=memory type
// ARGUMENT : ulTop=先頭No.
// ARGUMENT : ulNum=個数
// ARGUMENT : psValue=値格納
// ARGUMENT : ulFlags=フラグ
//
//-- DESCRIPTION ----------------------------------------------------
//-------------------------------------------------------------------
ULONG WINAPI VLA_ReadN(ULONG ulMtype,ULONG ulTop, ULONG ulNum,
				 PSHORT psValue,ULONG ulFlags, HANDLE hHandle)
{

#ifdef	NB_V1
	if(hHandle == NULL) return(SMEM_ERR_NOT_OPEN);
#else
	if(hHandle<=0) return(SMEM_ERR_NOT_OPEN);
#endif
	
	switch(ulMtype){
	case SMEM_CB	:		/* CB */
	case SMEM_SB	:		/* SB */
		if(ulMtype==SMEM_CB) 	ulMtype = SMEM_OM_SB;
		else					ulMtype = SMEM_OM_B;
		TRACE0(("VLA_ReadN type=%ld ulTop=%ld ulNum=%ld\n",
				ulMtype, ulTop, ulNum));
		if( ulTop >= 4000 ) ulTop -= 4000;
		if( ulNum >= 4000 ) ulNum -= 4000;
		ASSERT(0);
		if ( VLA_EvntRead( ulMtype,  ulTop,  ulNum, psValue) == 0)
			return(SMEM_ERR_EVQUEUE_FAIL_RD);
		break;
	case SMEM_CW	:		/* CW */
	case SMEM_SW	:		/* SW */
		if(ulMtype==SMEM_CW) 	ulMtype = SMEM_OM_SW;
		else					ulMtype = SMEM_OM_W;
		TRACE0(("VLA_ReadN type=%ld ulTop=%ld ulNum=%ld\n",
				ulMtype, ulTop, ulNum));
		if( ulTop >= 4000 ) ulTop -= 4000;
		if( ulNum >= 4000 ) ulNum -= 4000;
		ASSERT(0);
		if ( VLA_EvntRead(ulMtype, ulTop,  ulNum, psValue) == 0)
			return(SMEM_ERR_EVQUEUE_FAIL_RD);
		break;
	case SMEM_LGP	:		/* LOGIPRO */
	case SMEM_VTM	:		/* VTM */
	case SMEM_TRB	:		/* transient buffer */
	case CM_INFO	:		/* CM information */
	case APP_INFO	:		/* App information */
		TRACE0(("VLA_ReadN not saport type=%ld\n", ulMtype));
		return(SMEM_ERR_EVQUEUE_FAIL_RD);
		break;
	default	:				/* $L */
		TRACE0(("VLA_ReadN not saport type=%ld\n",ulMtype));
		return(SMEM_ERR_EVQUEUE_FAIL_RD);
		break;
	}

    return(NO_ERROR);
}
//-------------------------------------------------------------------
// PURPOSE  : ワード共有メモリを一括でリ－ド(bit format)
// RETURN   : APIRET (OS/2 マニュアル参照)
// ARGUMENT : ulMtype=memory type
// ARGUMENT : ulTop=先頭No.
// ARGUMENT : ulNum=個数
// ARGUMENT : pcValue=値格納
// ARGUMENT : ulFlags=フラグ
//
//-- DESCRIPTION ----------------------------------------------------
//-------------------------------------------------------------------
ULONG WINAPI VLA_ReadBitN(ULONG ulMtype,ULONG ulTop, ULONG ulNum,
					PCHAR pcValue,ULONG ulFlags,HANDLE hHandle)
{
#ifdef	NB_V1
	if(hHandle == NULL) return(SMEM_ERR_NOT_OPEN);
#else
	if(hHandle<=0) return(SMEM_ERR_NOT_OPEN);
#endif

	switch(ulMtype){
	case SMEM_CB	:		/* CB */
	case SMEM_SB	:		/* SB */
		if(ulMtype==SMEM_CB) 	ulMtype = SMEM_OM_SB;
		else					ulMtype = SMEM_OM_B;
		TRACE0(("VLA_ReadBitN type=%ld ulTop=%ld ulNum=%ld\n",
				ulMtype, ulTop, ulNum));
		if( ulTop >= 4000 ) ulTop -= 4000;
		if( ulNum >= 4000 ) ulNum -= 4000;
		ASSERT(0);
		if ( VLA_EvntReadBit( ulMtype,  ulTop,  ulNum, pcValue) == 0 )
			return(SMEM_ERR_EVQUEUE_FAIL_RD);
		break;
	default :
		TRACE0(("VLA_ReadBitN not saport type=%ld\n", ulMtype));
		return(SMEM_ERR_EVQUEUE_FAIL_RD);
	
	}
    return(NO_ERROR);
}
//-------------------------------------------------------------------
// PURPOSE  : ワード共有メモリを一括でリード(randam access)
// RETURN   : APIRET (OS/2 マニュアル参照)
// ARGUMENT : ulReqn=要求ブロック数
// ARGUMENT : ulMtype=memory type
// ARGUMENT : ulTop=先頭No.
// ARGUMENT : ulNum=個数
// ARGUMENT : psRet=値格納
//
//-- DESCRIPTION ----------------------------------------------------
//-------------------------------------------------------------------
ULONG WINAPI VLA_ReadMuxN(ULONG ulReqn,ULONG *ulType,ULONG *ulTop, ULONG *ulNum,
				 PSHORT psRet, HANDLE hHandle)
{
	ASSERT(ulType != NULL);
	ASSERT(ulTop != NULL);
	ASSERT(ulNum != NULL);
	ASSERT(psRet != NULL);

	ULONG i,ulOff,rc;

#ifdef	NB_V1
	if(hHandle == NULL) return(SMEM_ERR_NOT_OPEN);
#else
	if(hHandle<=0) return(SMEM_ERR_NOT_OPEN);
#endif

	ulOff = 0;
	rc = 0;
	for(i=0;i<ulReqn;i++){
		rc = VLA_ReadN(ulType[i],ulTop[i],ulNum[i],&psRet[ulOff],
						SMEM_NORMAL_MODE,hHandle);
		if(rc) return(rc);
		ulOff += ulNum[i];
	}
	return(rc);
}
//-------------------------------------------------------------------
// PURPOSE  : SMEM ワード一括ライト
// RETURN   : 終了コードまたはエラーコード
// ARGUMENT : ulType=memory type
// ARGUMENT : ulTop=先頭番号
// ARGUMENT : ulNum=範囲
// ARGUMENT : psSend=送信データ格納エリア
// ARGUMENT : ulFlags=フラグ(レスポンスあり/なし)
//
//-- DESCRIPTION ----------------------------------------------------
//-------------------------------------------------------------------
ULONG WINAPI VLA_WriteN(ULONG ulType,ULONG ulTop, ULONG ulNum,
                PSHORT psSend, ULONG ulFlags, HANDLE hHandle )
{

#ifdef	NB_V1
	if(hHandle == NULL) return(SMEM_ERR_NOT_OPEN);
#else
	if(hHandle<=0) return(SMEM_ERR_NOT_OPEN);
#endif
	
	switch(ulType){
	case SMEM_CB	:		/* CB */
	case SMEM_SB	:		/* SB */
		if(ulType==SMEM_CB) 	ulType = SMEM_OM_SB;
		else					return(NO_ERROR)/*ulType = SMEM_OM_B*/;
		TRACE0(("VLA_WriteN type=%ld ulTop=%ld ulNum=%ld\n",
				ulType, ulTop, ulNum));
		if( ulTop >= 4000 ) ulTop -= 4000;
		if( ulNum >= 4000 ) ulNum -= 4000;
		ASSERT(0);
		if ( VLA_EvntWriteBit( ulType, ulTop, ulNum, (PCHAR)psSend) == 0 )
			return(SMEM_ERR_EVQUEUE_FAIL_WR);
		break;
	case SMEM_CW	:		/* CW */
	case SMEM_SW	:		/* SW */
		if(ulType==SMEM_CW) 	ulType = SMEM_OM_SW;
		else					return(NO_ERROR)/*ulType = SMEM_OM_W*/;
		TRACE0(("VLA_WriteN type=%ld ulTop=%ld ulNum=%ld\n",
				ulType, ulTop, ulNum));
		if( ulTop >= 4000 ) ulTop -= 4000;
		if( ulNum >= 4000 ) ulNum -= 4000;
		ASSERT(0);
		if ( VLA_EvntWrite( ulType, ulTop, ulNum, psSend)==0 )
			return(SMEM_ERR_EVQUEUE_FAIL_WR);
		break;
	case SMEM_LGP	:		/* LOGIPRO */
	case SMEM_VTM	:		/* VTM */
	case SMEM_TRB	:		/* transient buffer */
	case CM_INFO	:		/* CM information */
	case APP_INFO	:		/* App information */
		TRACE0(("VLA_WriteN not saport type=%ld\n", ulType));
		return(SMEM_ERR_EVQUEUE_FAIL_WR);
		break;
	default	:				/* $L */
		TRACE0(("VLA_WriteN not saport type=%ld\n", ulType));
		return(SMEM_ERR_EVQUEUE_FAIL_WR);
		break;
	}
    return(NO_ERROR);
}
//-------------------------------------------------------------------
// PURPOSE  : SMEM ビット一括ライト
// RETURN   : 終了コードまたはエラーコード
// ARGUMENT : ulType=memory type
// ARGUMENT : ulTop=先頭番号
// ARGUMENT : ulNum=範囲
// ARGUMENT : pcSend=送信データ格納エリア
// ARGUMENT : ulFlags=フラグ(レスポンスあり/なし)
//
//-- DESCRIPTION ----------------------------------------------------
//-------------------------------------------------------------------
ULONG WINAPI VLA_WriteBitN(ULONG ulType,ULONG ulTop, ULONG ulNum,
                     PCHAR pcSend, ULONG ulFlags, HANDLE hHandle)
{

	switch(ulType){
	case SMEM_CB	:		/* CB */
	case SMEM_SB	:		/* SB */
		if(ulType==SMEM_CB) 	ulType = SMEM_OM_SB;
		else					ulType = SMEM_OM_B;
		TRACE0(("VLA_WriteBitN type=%ld ulTop=%ld ulNum=%ld\n",
				ulType, ulTop, ulNum));
		if( ulTop >= 4000 ) ulTop -= 4000;
		if( ulNum >= 4000 ) ulNum -= 4000;
	
		ASSERT(0);
		
		if ( VLA_EvntWriteBit( ulType, ulTop, ulNum, pcSend) == 0 )
			return(SMEM_ERR_EVQUEUE_FAIL_WR);
		break;
		
	default :
		TRACE0(("VLA_WriteBitN not saport type=%ld\n", ulType));
		return(SMEM_ERR_EVQUEUE_FAIL_WR);
	
	}
    return(NO_ERROR);
}

ULONG WINAPI VLA_SendMsgN(ULONG ul1,ULONG ul2,ULONG ul3,ULONG ul4,ULONG ul5,PCHAR ul6,ULONG ul7,HANDLE ul8)
{
#ifdef NO_VLINKS
	ulSeq = ul4;
	return(0);
#else
	return(VLA_SendMsg(ul1, ul2, ul3, ul4, ul5, ul6, ul7));
#endif
}
ULONG WINAPI VLA_RecvMsgN(ULONG ul1,ULONG * ul2,ULONG * ul3,ULONG * ul4,PCHAR a,ULONG ul5,HANDLE  ul6)
{
#ifdef NO_VLINKS
	ASSERT(ul3 != NULL);

	*ul3 = ulSeq;
	return(0);
#else
	return(VLA_RecvMsg(ul1, ul2, ul3, ul4, a, ul5));
#endif
}
