/*
 * (c) Copyright OMRON Corporation 1998
 *	All Rights Reserved
 */
#if defined(__QNX__)
#include <sys/kernel.h>		//for Reply
#endif //defined(__QNX__)
#include <Fgw/FgwShmem.h>
#include "EvtMem.h"
#include "EmEvent.h"
#include "EvtMemPrivate.h"
#include <Fgw/FgwLibClient.h>
#include <Fgw/FgwError.h>

extern BOOL EmEvent_getInternalAddress(
	LPCTSTR portName,
	struct sockaddr_un* sockAddr
	);

#if defined(cFgwPlatform_QNX)
//----------------------------------------------------------
//----------------------------------------------------------
static void EmEventSoftWire_checkAndTrigger(
	pFgwEmMemoryHandle hmem,
	pEmConditionPrivate cond,
	WORD newValue
	)
{
	pEmSoftWireCondition sw = &(cond->u.softWireCondition);
	tEmSoftWireNotify* pNotify = sw->notify;
	tEmSoftWireNotify* pEnd    = pNotify + cWORDBITWIDTH;
	WORD bitMask = 0x01;
	WORD intelNewValue = mNetWordToIntelWord(newValue);
	WORD intelEval = mNetWordToIntelWord(sw->previousValue) ^ intelNewValue;

	intelEval &= sw->evaluationMask;

	while( pNotify != pEnd )
	{
		if ( intelEval & bitMask )
		{
			pid_t	pid = ( intelNewValue & bitMask ) ? pNotify->on : pNotify->off;
			if (pid != 0 )
				Trigger(pid);
		}

		bitMask <<= 1;
		pNotify++
	}

	sw->previousValue = newValue;
}
#endif //defined(cFgwPlatform_QNX)


//----------------------------------------------------------
//----------------------------------------------------------
static BOOL EmEvent_checkNormalEventOnWrite(
	pFgwEmMemoryHandle hmem_nouse,
	pEM_CONDITION cond,
	WORD newValue
	)
{
	BOOL calcResult;
	int action;
	pEM_ESTIMATION est = &cond->sEst;

	(void)hmem_nouse;

	{
		pEM_LOGIC logic = &est->sLogic;
		WORD arg1 = logic->dwConst1;
		WORD arg2 = logic->dwConst2;
		WORD intelValue = newValue;

		intelValue = mNetWordToIntelWord(newValue);

		switch(logic->sLogicType)
		{
		case AND:
			calcResult = (intelValue & arg1) ? TRUE : FALSE;
			break;
		case ANDEQ:
			calcResult =  ((intelValue & arg1) == arg1);
			break;
		case EQ:
			calcResult =  (intelValue == arg1);
			break;
		case LT:
			calcResult = (intelValue < arg1);
			break;
		case LE:
			calcResult = (intelValue <= arg1);
			break;
		case GT:
			calcResult = (intelValue > arg1);
			break;
		case GE:
			calcResult = (intelValue >= arg1);
			break;
		case GTLT:
			calcResult = ( (arg1 < intelValue) && ( intelValue < arg2));
			break;
		case GELE: 
			calcResult = ( (arg1 <= intelValue) && ( intelValue <= arg2));
			break;
		case GTLE:
			calcResult = ( (arg1 < intelValue) && ( intelValue <= arg2));
			break;
		case GELT:
			calcResult = ( (arg1 <= intelValue) && ( intelValue < arg2));
			break;
		case PrevAND:
			logic->dwConst1 = intelValue;
			calcResult = (intelValue & arg1)?TRUE:FALSE;
			break;
		case PrevANDEQ: 
			logic->dwConst1 = intelValue;
			calcResult = ((intelValue&arg1)==arg1);
			break;
		case PrevEQ:
			logic->dwConst1 = intelValue;
			calcResult = (intelValue == arg1);
			break;
		case PrevLT:
			logic->dwConst1 = intelValue;
			calcResult = (intelValue < arg1);
			break;
		case PrevLE:
			logic->dwConst1 = intelValue;
			calcResult = (intelValue <= arg1);
			break;
		case PrevGT:
			logic->dwConst1 = intelValue;
			calcResult = (intelValue > arg1);
			break;
		case PrevGE:
			logic->dwConst1 = intelValue;
			calcResult = (intelValue >= arg1);
			break;
		case AlwaysTRUE:
			calcResult = TRUE;
			break;
		case NOP:
			calcResult = (intelValue != 0);
			break;
		default:
			calcResult = FALSE;
			break;
		}
	}

	if ( calcResult == TRUE )
	{
		action = est->sAction[( est->sPreviousResult == TRUE )? TtoT: FtoT];
	}
	else
	{
		action = est->sAction[( est->sPreviousResult == TRUE )? TtoF: FtoF];
	}

	est->sPreviousResult = calcResult;

	return action;
}
//==========================================================
//==========================================================
static BOOL _sendNormalEventSimple(
	pEmConditionPrivate cond,
	WORD newValue
	)
{
	struct sockaddr_un peerAddress;
	tEmEventXfrData sendData;
	int iValue;

#if defined(cFgwPlatfrom_QNX)
	LibMgrEmEvent_sendSimple(
		cond->u.normalCondition.sSendObj.u.sendObject_Event.lpszEventName,
		cond->u.normalCondition.sSendObj.u.sendObject_Event.lEventId,
		&cond->u.normalCondition.sSendObj.u.sendObject_Event.sSendArea,
		newValue
		);
#endif //defined(cFgwPlatfrom_QNX)

	//-----get internal peer address-----
	EmEvent_getInternalAddress(
		cond->u.normalCondition.sSendObj.u.sendObject_Event.lpszEventName,
		&peerAddress
		);

	//-----construct send data-----
	sendData.eventType = eEmEventType_Memory;
	sendData.eventId = cond->u.normalCondition.sSendObj.u.sendObject_Event.lEventId;
	sendData.u.memory.area = cond->u.normalCondition.sSendObj.u.sendObject_Event.sSendArea;
	sendData.u.memory.memoryValue = newValue;

	//-----send event-----
	iValue = sendto( 
					gSendEventSocket,
					&sendData,
					sizeof(sendData),
					0,
					(struct sockaddr*)&peerAddress,
					sizeof(peerAddress)
					);
	if ( iValue == -1)
	{
		mFgwError_pushOsError();
		return FALSE;
	}

	return TRUE;
}
//----------------------------------------------------------
//----------------------------------------------------------
BOOL EmEvent_OnWriteMemory(
	pFgwEmMemoryHandle hmem,
	int offset,
	WORD newValue
	)
{
	int condIndex;
	//pEM_CONDITION cond;
	pEmConditionPrivate cond;

	if ( hmem->conditionMapBase == NULL )
	{
		return FALSE;
	}
	condIndex = hmem->conditionMapBase[offset];

	for (;condIndex != -1;condIndex = cond->next)
	{
		cond = &hmem->conditionBase[condIndex];
		//------------------------------
		// IF condition-type == NORMAL
		//------------------------------
		if ( cond->type == eEmConditionType_Normal )
		{
			if ( EmEvent_checkNormalEventOnWrite(hmem, &(cond->u.normalCondition), newValue) )
			{
				switch ( cond->u.normalCondition.sSendObj.eventRequireType)
				{
				case eEventRequireType_Event:
					_sendNormalEventSimple(cond, newValue);
					break;
#if defined(cFgwPlatform_QNX)
				case eEventRequireType_Proxy:
					Trigger(cond->u.normalCondition.sSendObj.u.proxyPid);
					break;
#endif //defined(cFgwPlatform_QNX)
				default:
					break;
				}
			}
		}
#if defined(cFgwPlatform_QNX)
		else if ( cond->type == eEmConditionType_SoftWire )
		{
			EmEventSoftWire_checkAndTrigger(hmem, cond, newValue);
		}
#endif //defined(cFgwPlatform_QNX)
	}
	return TRUE;
}
