/** @file
	@brief ƒvƒƒgƒRƒ‹ƒŒƒCƒ„E0101‘—M—v‹ƒRƒ}ƒ“ƒhƒNƒ‰ƒXEŽÀ‘••”
*/

#include "CprocCommonInclude.h"

#include "CFins0101Request.h"
#include "CFins0101Response.h"

static const BYTE HEAD[] = {0x01, 0x01};
const int BUF_POS_0101 = 6;
#define SWAPWORD(a) ((a>>8)&0xff)|((a<<8)&0xff00) // [NSV3 Porting]
/** 
	@brief ƒRƒ“ƒXƒgƒ‰ƒNƒ^
*/
CFins0101Request::CFins0101Request()
	: CFinsRequest(ADDRESS_OFFSET)
{
}

/** 
	@brief ƒRƒ“ƒXƒgƒ‰ƒNƒ^
	@param _port [in] ƒ|[ƒgƒIƒuƒWƒFƒNƒg‚Ö‚Ìƒ|ƒCƒ“ƒ^
*/
CFins0101Request::CFins0101Request(CNSPort *_port)
	: CFinsRequest(ADDRESS_OFFSET, _port)
{
}

/** 
	@brief ƒRƒ}ƒ“ƒhƒNƒŠƒA
*/
void CFins0101Request::clear()
{
	//ƒRƒ}ƒ“ƒhƒf[ƒ^‚ðƒNƒŠƒA‚·‚é
	nowCmdData.clear();
	CFinsRequest::clear();
}
/** 
	@brief ƒRƒ}ƒ“ƒh‘—ŽóM‚ÆƒŒƒXƒ|ƒ“ƒXƒf[ƒ^‚ð“n‚·ˆ—
	@param ‚È‚µ
	@return true/false
*/
bool CFins0101Request::call()
{
	BYTE buf[RECEIVE_BUF_SIZE];  ///< ƒŒƒXƒ|ƒ“ƒXƒoƒbƒtƒ@
	memset(static_cast<void*>(buf), 0, sizeof(buf));
	int recSize;
	BYTE address[ADDRESS_OFFSET];
	if (false != call(buf, sizeof(buf), &recSize, address)){
		CFins0101Response resObj(type, getProcessID(), getCommandID(), &channelData, &nowCmdData);
		return CFinsRequest::setRespData(&resObj, buf, recSize, address);
	}
	return false;
}
/** 
	@brief ƒf[ƒ^ƒZƒbƒg
	@param _data [in] “Ç‚Ýo‚µƒAƒhƒŒƒX
	@param offset [in] —v‘f”
	@return ¬Œ÷/Ž¸”s
	//OptimizeŒãƒRƒ}ƒ“ƒhì¬—p
*/
// 2006.03.28	‚‹´‚³‚ñŽw“E•s‹ï‡
//bool CFins0101Request::setNextData(const BYTE *_data, int offset)
bool CFins0101Request::setNextData(const BYTE *_data, int offset, int *pFlg)
{
	setNum += offset;

// 2006.03.28	‚‹´‚³‚ñŽw“E•s‹ï‡
//	if(setNum > getFrameSize()) return setNewData(_data);
	if(setNum > getFrameSize()){
		*pFlg = 1;
		return setNewData(_data);
	}
//==================================================
//NSV3 porting : Swap required because of endianess
//==================================================
#ifdef _LINUX
	WORD tempData = SWAPWORD(setNum);	//[NSV3 Porting]
#endif
	//“Ç‚Ýo‚µ—v‘f”‚ðƒZƒbƒg
	return replaceBuf(BUF_POS_0101,(const BYTE*)&tempData, sizeof(WORD));
}

/** 
	@brief ƒf[ƒ^ƒZƒbƒg
	@param _data [in] “Ç‚Ýo‚µŠJŽnƒAƒhƒŒƒX
	@return ¬Œ÷/Ž¸”s
*/
bool CFins0101Request::setNewData(const BYTE *_data)
{
	if( getCmdCount() > 0 ){
		if( add(HEAD, sizeof(HEAD)) == false ) return false;
	}
	if( CFinsRequest::setRepeatData(_data,HEAD, sizeof(HEAD)) == false ){
		return false;
	}
	setNum = 1;
	//“Ç‚Ýo‚µ—v‘f”‚ðƒZƒbƒg
	return set((const BYTE*)&setNum, sizeof(WORD));
}


/**	
	@brief ƒRƒ}ƒ“ƒh‚ðì¬
	@param _buP [in] ƒAƒhƒŒƒXƒf[ƒ^
	@param len [in] ƒoƒbƒtƒ@’·
	@param cntSize [in] ŒvŽZƒTƒCƒY
	@return ¬Œ÷^Ž¸”s
*/
bool CFins0101Request::makeCmd(const BYTE* bufP, int len, int cntSize)
{
	const int range = getFrameSize();
	if( bufP == NULL ) return false;
	//ŠJŽnƒAƒhƒŒƒX‚ðƒZƒbƒg
	int l_len = 0;
	setNewData(&bufP[l_len]);
	l_len += ADDRESS_OFFSET;
	unsigned short gap;

// 2006.03.22	OSKÅã‚Ç‚ÌŽw“E•s‹ï‡
//	int setSize = 0;
	int setSize = cntSize;

	while(l_len < len)
	{
		//IOŽí•Ê‚ªˆá‚¤‚Æ‚«‚ÍƒRƒ}ƒ“ƒh‚ð•ªŠ„
		if( bufP[l_len-ADDRESS_OFFSET] == bufP[l_len] && (setSize + cntSize) <= getFrameSize()){
			//ƒAƒhƒŒƒX•”•ª‚Ì·•ª‚ðŽæ“¾
			gap = getGap(&bufP[l_len-ADDRESS_OFFSET], &bufP[l_len]);
			//‹–—e”ÍˆÍ“à‚¾‚Á‚½‚çA˜A‘±“Ço‚µB
			if( gap <= range){
				setSize += cntSize;

				int nFlg = 0;
				CFins0101Request::setNextData(&bufP[l_len], gap, &nFlg);
				if(nFlg == 1){
					setSize = cntSize;
				}

			}else{
				setSize = 0;
				//”ÍˆÍŠO‚¾‚Á‚½‚çA•ÊƒRƒ}ƒ“ƒh”­s
				CFins0101Request::setNewData(&bufP[l_len]);
			}
		}else{
			setSize = cntSize;
			setNewData(&bufP[l_len]);
		}
		l_len += ADDRESS_OFFSET;
	}
	return true;
}

/**	
	@brief —Dæˆ—‘ÎÛƒAƒhƒŒƒX‚Æ‚»‚êˆÈŠO‚ÌƒAƒhƒŒƒX‚ÌƒZƒbƒg
	@param priorInf [in] —Dæˆ—‘ÎÛ“o˜^ƒAƒhƒŒƒXŒQ
	@param nomalInf [in] —Dæˆ—‘ÎÛˆÈŠO‚ÌƒAƒhƒŒƒXŒQ
	@param dwordInf [in] 
	@return ¬Œ÷^Ž¸”s
*/
bool CFins0101Request::setOptimizedData(CBinBuff* priorInf, CBinBuff* nomalInf,CBinBuff* dwordInf)
{
	//—Dæˆ—–¢‘Î‰ž
	if( priorInf != NULL ) return false;
	if( nomalInf == NULL ) return false;
	if( getFrameSize() <= 0 ) return false;
	
	setNum = 0;
	CFinsRequest::set(HEAD, sizeof(HEAD));
	makeCmd(nomalInf->getBuffer(), nomalInf->getLen(),1);
	if( dwordInf != NULL ){
		makeCmd(dwordInf->getBuffer(), dwordInf->getLen(),2);
	}
	return true;
	
}

/**
	@brief 0101ƒRƒ}ƒ“ƒh‘—ŽóMŽÀs
	@param recBuf [out] ƒRƒ}ƒ“ƒh‰ž“šŽóM—pƒoƒbƒtƒ@
	@param recBufSize [in] Å‘åŽóMƒTƒCƒY
	@param recSize   [out] ŽÀƒf[ƒ^ƒTƒCƒY
	@param addrInf   [out] ƒAƒhƒŒƒXî•ñ
	@return ¬Œ÷^Ž¸”s
*/
bool CFins0101Request::call(BYTE *recBuf, size_t recBufSize, int *recSize,  BYTE* addrInf)
{
	if (canRun() == false){
		recSize = 0;
		return false;
	}
	int size;
	const BYTE *buf;
	buf = getNext(&size);
	if(( size <= 0 ) && ( getCmdCount() > 0 )){
		buf = getBegin(&size);
	}
	if( addrInf != NULL ){
		///ƒRƒ}ƒ“ƒh•¶Žš—ñ‚Ì3`6ƒoƒCƒg‚ÌƒAƒhƒŒƒXî•ñ‚ðŽæ“¾‚·‚é
		memcpy(addrInf, &buf[2], 4);
	}
	//‘—MƒRƒ}ƒ“ƒh‚Ìƒf[ƒ^•”•ª‚ðŽæ“¾(ƒwƒbƒ_‚Íœ‚­)for optimize
	nowCmdData.clear();
	int cnt = BIN2SHORT((char *)&buf[6]);
	BYTE readAddress[4] = {0};
	memcpy( readAddress, &buf[sizeof(HEAD)], ADDRESS_OFFSET );
	nowCmdData.append(readAddress, ADDRESS_OFFSET);
	for( int i = 1; i < cnt; i++ )
	{
		getNextAddress(readAddress, 1);
		nowCmdData.append(readAddress, ADDRESS_OFFSET);
	}

	if (size > 0){
		*recSize = sendCommandBuf(buf, size, recBuf, recBufSize);
		return (*recSize > 0) && (getComMode() != protocolstate::TRASH) && (getComMode() != protocolstate::STOP);
	}
	return false;
}


