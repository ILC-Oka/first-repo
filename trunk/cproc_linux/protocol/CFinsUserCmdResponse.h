/** @file
	@brief ユーザ指定コマンド応答
*/

#ifndef ___CFINS_USERCMD_RESPONSE___
#define ___CFINS_USERCMD_RESPONSE___

#include "UserCmdMemory.h"
#include "CprocUserCmdService.h"

#if		!defined(TRACE4)
		#define		TRACE4(x)		printf	x
#endif

#define SWAPWORD(a) \
((a>>8)&0xff)|((a<<8)&0xff00)
void makeCipFinsError( int code );

/// [NSV800] 20080324 FINSもCPROC経由通信
/** @class
	@brief プロトコルレイヤ・受信要求実行のインターフェイス・宣言部
*/
class CFinsUserCmdResponse {
public:
	CFinsUserCmdResponse(){}
	virtual ~CFinsUserCmdResponse(){}
	virtual bool set(short _hostNo, BYTE *buf, int size)
	{

		TRACE4(("CFinsUserCmdResponse::set(buf=%X,size=%d,*)\n", buf, size ));
		// FINSレスポンスを取り出す

		// 正常受信時は、MCMD/SCMD/MRES/SRES の４バイトと、FINSPCIの１０バイト分が返ってくる
		if ( size < 14 ){
			TRACE4(("CFinsUserCmdResponse:set#makeCipFinsError: size=%d\n", size ));
			makeCipFinsError( 0 );
			return true;
		}
		size -= sizeof(FINSPCI_L);
		FINSPCI_L*	pFinsPci = (FINSPCI_L*)(buf + size);

		/// FINSヘッダのポインタと、FINSヘッダ以降のデータサイズを求める
		TRACE4(("CFinsUserCmdResponse:set#FinsResponse:size=%d,MRC/SRC[%02X%02X]MRES/SRES[%02X%02X]\n"
			, size, buf[0], buf[1], buf[2], buf[3] ));

		/// RUNに返すレスポンスを格納する
		UserCmdMemory	userCmdMem;
		CprocCipFinsCapsule	capsuleResp( userCmdMem.getMessagePtr() );
		capsuleResp.setHostNo( _hostNo )	;	// ホスト番号
		capsuleResp.setMsgLen( size );			// FINSメッセージ長
		capsuleResp.setFinsPci( pFinsPci );		// FINSヘッダ
		capsuleResp.setMsg( (char*)buf, size );	// FINSメッセージ

		// データ長をセットし、RUNに受信完了を通知する
		size = capsuleResp.getSize();
		TRACE4(("CFinsUserCmdResponse:set#userCmdMem.setUpdateLength(%d)\n", size ));
		userCmdMem.setUpdateLength( size );

		return true;
	}
};

#endif //___CFINS_USERCMD_RESPONSE___


