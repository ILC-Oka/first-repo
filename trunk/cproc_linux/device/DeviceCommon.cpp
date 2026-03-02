
#include "CprocCommonInclude.h"

#include "DeviceCommon.h"

/**
	@brief アドレス情報変換（bitをchannelに変換)
	@param FromIoKind [in]  IO種別番号
	@param ToIoKind [in]  IO種別番号
	@return true:変換/ false:変換しない
*/
bool ChgIoKindOmAddressBitToChannel( BYTE FromIoKind, BYTE &ToIoKind )
{
	ToIoKind = FromIoKind;
	bool	nRet = false;

	//読み出し時は全てチャネル指定
	if( 0xE0 <= FromIoKind && FromIoKind <= 0xE8 ){
		//EM10-EM18 のときは0x80を引く
		ToIoKind -= (BYTE)0x80;
		nRet = true;
	}else if ( FromIoKind < 0x80 && FromIoKind != IOKIND_TU_CU_MODECV && FromIoKind != IOKIND_TU_CU_MODECS ){
		if( FromIoKind >= 0x20  && 0x27 >= FromIoKind ){
			//EM0-EM7 の時は0x70を足す
			ToIoKind += (BYTE)0x70;
			nRet = true;
		}else if( 0x60 <= FromIoKind && FromIoKind <= 0x68 ){ 
			//EM10-EM18のチャネルアクセスのIO種別番号のため何もしない。
		}else if( FromIoKind == 0x0A ){
			//EM(カレントバンク)
			ToIoKind = (BYTE)0x98;
			nRet = true;
		}else{
			ToIoKind += (BYTE)0x80;
			nRet = true;
		}
	}
	
	return nRet;
}


