/** @file
	@brief ƒvƒƒgƒRƒ‹ƒŒƒCƒ„EŽóMˆ—ŽÀsƒNƒ‰ƒX
*/

#ifndef ___CCIP_RESPONSE_IF_H___
#define ___CCIP_RESPONSE_IF_H___

#include "CNSResponseSetter.h"
#include "CCIPResponseBuf.h"
#include "ccipcommon.h"
#include "TagListUse.h"

#include "MonitorControl.h"
#include "CIPObject.h"

#define CIP_ERROR_CODE 						0x7E
#define CPROCERROR_CIP_ERRORCODE_OFFSET		4			//CPROC‚©‚ç‚ÌCIPƒGƒ‰[‚ÌƒR[ƒhˆÊ’u
#define CPROCERROR_CIP_ERRORCODE_SIZE		4			//CIP‚ÌƒGƒ‰[ƒR[ƒh‚ÌƒoƒCƒg”

/**
	@brief ƒRƒ}ƒ“ƒh‰ž“š‰ðÍ
	@param buf [in] ƒŒƒXƒ|ƒ“ƒXƒR[ƒh‚Ìƒoƒbƒtƒ@
	@return ³í‰ž“š(true)/ƒGƒ‰[‰ž“š(false)
*/
inline  bool checkTagRevisionError(BYTE* respBuf)
{
	if(respBuf==NULL) return	false;

	if( !memcmp(&respBuf[ERROROFFSET_CIPRESPONSE],CIP_TAGREVISION_ERROR_RESPCODE, sizeof(CIP_TAGREVISION_ERROR_RESPCODE)) ){
		CIP_DEBUG_PRINT("CCIPRequest::tagRevision error\n" );
		return	true;
	}else if( !memcmp(&respBuf[0],IDENTITY_RSP_HEAD, sizeof(IDENTITY_RSP_HEAD) )){
		//Ž©“®•œ‹A‚ ‚èƒ‚[ƒh‚Ì‚Æ‚«‚ÍAÚ‘±‰Â”\‚©”»’è‚·‚é‚½‚ß‚ÉIdentityObject‚ð‘—M‚µ‚Ä‚¢‚éB
		//ŽóM‚Å‚«‚½‚Æ‚«‚ÍAƒ^ƒO‰ðŒˆˆ—ˆÈ~‚·‚é‚½‚ßDevisionError‚ðRUN‘¤‚Ö•Ô‚·B
		CIP_DEBUG_PRINT("CCIPRequest::tagRevision error(Identity)\n" );
		return	true;
	}

	return	false;
}

/** @class
	@brief ƒvƒƒgƒRƒ‹ƒŒƒCƒ„EŽóMˆ—ŽÀsƒNƒ‰ƒX
*/
class CCIPResponseIF : public CNSResponseSetter {
public:
	/// ƒRƒ“ƒXƒgƒ‰ƒNƒ^
	CCIPResponseIF(CNSResponseBuf* _buf): resBuf(_buf){}
	/// FinsƒRƒ}ƒ“ƒh‚ÌƒŒƒXƒ|ƒ“ƒX‚ð‹¤—Lƒƒ‚ƒŠ‚ÉƒZƒbƒg‚·‚é
	virtual bool set(short _host, BYTE *buf, int size, int _cmdType, int hostType, BYTE* finsAddr = NULL) = 0;
	/// ƒfƒXƒgƒ‰ƒNƒ^
	virtual ~CCIPResponseIF(){}
protected:
/**
	@brief ƒRƒ}ƒ“ƒh‰ž“š‰ðÍ
	@param buf [in] ƒŒƒXƒ|ƒ“ƒXƒR[ƒh‚Ìƒoƒbƒtƒ@
	@return ³í‰ž“š(true)/ƒGƒ‰[‰ž“š(false)
*/
	bool respAnalyze(BYTE *buf)
	{
 		if( buf == NULL ) return false;
		CIP_DEBUG_PRINT("CCIPResponseIF::respAnalyze[%02x%02x]\n", buf[ERROROFFSET_CIPRESPONSE], buf[ERROROFFSET_CIPRESPONSE+1]);
		if( !memcmp(&buf[ERROROFFSET_CIPRESPONSE],CIP_NOMAL_RESPCODE, sizeof(CIP_NOMAL_RESPCODE)) ) return true;
		return false;
	}

/**
	@brief ƒRƒ}ƒ“ƒh‰ž“š‰ðÍƒGƒ‰[î•ñ‚ðƒZƒbƒg‚·‚é
	@param _host [in] ƒzƒXƒg”Ô†
	@param buf [in] ƒŒƒXƒ|ƒ“ƒXƒR[ƒh‚Ìƒoƒbƒtƒ@
	@param size [in] ƒŒƒXƒ|ƒ“ƒXƒR[ƒh‚ÌƒTƒCƒY
	@param _cmdType [in] ƒRƒ}ƒ“ƒhŽí•Ê
	@param finsAddr [in] ƒRƒ}ƒ“ƒh‘—MŽž‚ÌFinsƒAƒhƒŒƒX
	@param proc [in] ƒvƒƒZƒX”Ô†
	@return ³í‰ž“š(true)/ƒGƒ‰[‰ž“š(false)
*/
	bool respAnalyze(short _host, BYTE *buf, int size, int _cmdType, BYTE* finsAddr, int proc)
	{
		CIP_DEBUG_PRINT("CCIPResponseIF::respAnalyze_1\n");
		if(buf==NULL) return false;
		int _cmd = 0;
		if(size <= 0){
			_cmd = size;
		}else{
			_cmd = _cmdType;
		}
		if(true == respAnalyze(buf)) return true;

		//NetworkConfigurator‚©‚ç‚Ìƒ_ƒEƒ“ƒ[ƒh^ƒŠƒZƒbƒg’†‚¨‚æ‚ÑNEX“dŒ¹OFFˆ—’†‚ÌƒŒƒXƒ|ƒ“ƒX‚Í–³Ž‹‚·‚é
		if( !memcmp(&buf[ERROROFFSET_CIPRESPONSE],CIP_NETCONFIG_RESET_RESPCODE, sizeof(CIP_NETCONFIG_RESET_RESPCODE)) ) return false;
		if( !memcmp(&buf[ERROROFFSET_CIPRESPONSE],CIP_POWERDOWN_PROCESS_RESPCODE, sizeof(CIP_POWERDOWN_PROCESS_RESPCODE)) ) return false;

		if( (true == checkTagRevisionError( buf )) )
		{
			//TagRevisionError‚Ì‚Æ‚«‚ÍA‘Sƒ‚ƒjƒ^‚ð’âŽ~‚·‚éB
			StopMonitor stop;
			int Mask = MONITOR_MASK | USUAL_MONITOR_MASK | SBSW_MASK | SCHEDULER_MASK;
			stop.exec( (char *)&Mask, 0, 0 );
		}

		//CIP‚ÌƒGƒ‰[ƒR[ƒh‚ðFINS‚ÌƒGƒ‰[ƒR[ƒh‚É•ÏŠ·
		BYTE bBuf[RESPCODE_ENDCODE_SIZE];
		memset( bBuf, 0x00, sizeof(bBuf) );
		translateErrorCodeCIPtoFINS( _host, buf, bBuf, size );

		// ƒGƒ‰[‚ð‘—M
		if(finsAddr == NULL){
			resBuf->setError(_cmd, _host, bBuf, proc);
		}else{
			resBuf->setError(_cmd, _host, bBuf, finsAddr, proc);
		}
		return false;
	}
private:
	//CIP‚ÌƒGƒ‰[ƒR[ƒh‚ðFINS‚ÌƒGƒ‰[ƒR[ƒh‚É•ÏŠ·
	// bBuf[0] bBuf[1] bBuf[2] bBuf[3] : æ“ª4Byte‚ªFINS‚ÌƒGƒ‰[ƒR[ƒh
	// bBuf[4] bBuf[5] bBuf[6] bBuf[7] : Žc‚è4Byte‚ªCIP‚ÌƒGƒ‰[ƒR[ƒh
	// 
	void translateErrorCodeCIPtoFINS( int nHostNo, const BYTE *buf, BYTE *bBuf, int size )
	{
		if( size < 4 ){
			bBuf[0] = 0xFF;
			bBuf[1] = 0xFF;
			bBuf[2] = CIP_ERROR_CODE;
			bBuf[3] = 0x00;
			return;
		}
		
		//CIP‚ÌƒGƒ‰[ƒR[ƒh‚ðŒã”¼4Byte‚ÉƒRƒs[‚·‚éB
		if( RESPCODE_ENDCODE_SIZE < CPROCERROR_CIP_ERRORCODE_OFFSET + CPROCERROR_CIP_ERRORCODE_SIZE ){
			//‚ ‚è‚¦‚È‚¢ƒP[ƒX‚Å‚ ‚é‚ª”O‚Ì‚½‚ß–„‚ßž‚ÞB
			int size = RESPCODE_ENDCODE_SIZE - CPROCERROR_CIP_ERRORCODE_OFFSET;
			memcpy( &bBuf[CPROCERROR_CIP_ERRORCODE_OFFSET], &buf[ERROROFFSET_CIPRESPONSE], size );
		}else{
			memcpy( &bBuf[CPROCERROR_CIP_ERRORCODE_OFFSET], &buf[ERROROFFSET_CIPRESPONSE], CPROCERROR_CIP_ERRORCODE_SIZE );
		}
		//TBD a__
		if( !memcmp(&buf[ERROROFFSET_CIPRESPONSE],CIP_DATABYTESIZE_ERROR_RESPCODE, sizeof(CIP_DATABYTESIZE_ERROR_RESPCODE) ) ){
			//[NSV840] NEX-NJ‘Î‰ž ‘—MEŽóMƒoƒbƒtƒ@ŠÔ‚Ì“Ço‚µƒoƒCƒgƒTƒCƒYƒGƒ‰[(CCIPGetVariableMultipleByAccessKey)
			bBuf[2] = 0x10;
			bBuf[3] = 0x04;
			CIP_DEBUG_PRINT("CCIPResponseIF::respAnalyze_CIP_DATABYTESIZE_ERROR_RESPCODE\n");
		}else if( !memcmp(&buf[ERROROFFSET_CIPRESPONSE],CIP_COREDIRECT_ERROR_RESPCODE, sizeof(CIP_COREDIRECT_ERROR_RESPCODE) ) ){
			//’ÊMƒGƒ‰[
			bBuf[2] = 0x02;
			bBuf[3] = 0x05;
		}else if( !memcmp(&buf[ERROROFFSET_CIPRESPONSE],CIP_TIMEOUT_ERROR_RESPCODE, sizeof(CIP_TIMEOUT_ERROR_RESPCODE) ) ){
			//’ÊMƒGƒ‰[
			bBuf[2] = 0x02;
			bBuf[3] = 0x05;
		}else if( !memcmp(&buf[ERROROFFSET_CIPRESPONSE],CIP_INVALID_ERROR_RESPCODE1, sizeof(CIP_INVALID_ERROR_RESPCODE1) ) ){
			//ƒAƒhƒŒƒX”ÍˆÍŠOƒGƒ‰[(GetMemory)
			bBuf[2] = 0x11;
			bBuf[3] = 0x03;
		}else if( !memcmp(&buf[ERROROFFSET_CIPRESPONSE],CIP_INVALID_ERROR_RESPCODE2, sizeof(CIP_INVALID_ERROR_RESPCODE2) ) ){
			//ƒAƒhƒŒƒX”ÍˆÍŠOƒGƒ‰[(SetMemory)
			bBuf[2] = 0x11;
			bBuf[3] = 0x03;
		}else if( !memcmp(&buf[ERROROFFSET_CIPRESPONSE],CIP_INVALID_ERROR_RESPCODE4, sizeof(CIP_INVALID_ERROR_RESPCODE4) ) ){
			//ƒAƒhƒŒƒX”ÍˆÍŠOƒGƒ‰[(GetMemoryMultiple)
			bBuf[2] = 0x11;
			bBuf[3] = 0x03;
		}else if( !memcmp(&buf[ERROROFFSET_CIPRESPONSE],CIP_TAGREVISION_ERROR_RESPCODE, sizeof(CIP_TAGREVISION_ERROR_RESPCODE) ) ){
			//ƒ^ƒOXVƒzƒXƒg‚ðRun‚Ö‚Ì’Ê’m
			bBuf[0] = 0xFF;
			bBuf[1] = 0xFF;
			bBuf[2] = CIP_ERROR_CODE;
			bBuf[3] = 0x00;
			tagList.SetUpdateHostNo(nHostNo);
		}else if( !memcmp(&buf[ERROROFFSET_CIPRESPONSE],CIP_SUBRANGE_ERROR_RESPCODE, sizeof(CIP_SUBRANGE_ERROR_RESPCODE) ) ){
			//’ÊMƒGƒ‰[iƒTƒuƒŒƒ“ƒW”ÍˆÍŠOƒGƒ‰[j
			bBuf[2] = 0x7E;
			bBuf[3] = 0x00;
			CIP_DEBUG_PRINT("CCIPResponseIF::respAnalyze_CIP_SUBRANGE_ERROR_RESPCODE\n");
		}else if( !memcmp(&buf[ERROROFFSET_CIPRESPONSE],CIP_PARAMETER_ERROR_RESPCODE, sizeof(CIP_PARAMETER_ERROR_RESPCODE) ) ){
			//’ÊMƒGƒ‰[iƒpƒ‰ƒ[ƒ^ƒGƒ‰[j
			bBuf[2] = 0x11;
			bBuf[3] = 0x03;
			CIP_DEBUG_PRINT("CCIPResponseIF::respAnalyze_CIP_PARAMETER_ERROR_RESPCODE\n");
		}else{
			bBuf[0] = 0xFF;
			bBuf[1] = 0xFF;
			bBuf[2] = CIP_ERROR_CODE;
			bBuf[3] = 0x00;
		}
	}

private:
	CNSResponseBuf* resBuf;  ///< ƒŒƒXƒ|ƒ“ƒXƒoƒbƒtƒ@

protected:	
	CTagListUse		tagList;	///< ƒ^ƒOƒŠƒXƒg

};

#endif //___CCIP_RESPONSE_H___
