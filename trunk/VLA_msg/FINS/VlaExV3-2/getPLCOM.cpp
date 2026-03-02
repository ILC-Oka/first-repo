// ============================================================================
// @(h) getPLCOM.CPP        ver 1.0 ( '00.07.24 中田　信吾 )

// @(s) 
//    	オムロン提供ビット書き込み確認API用サブ関数

#include "VlaCommonInclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//
//  機能     : PLCシリーズ取得ＡＰＩ
//  
//  機能説明 : 指定IDに対応するPLCﾀｲﾌﾟをﾎｽﾄ登録情報から検索する
//  
//  返り値   : 0:UNKNOWN/1:PLC_OC_C/2:PLC_OC_CV/3:PLC_OC_CS1
//  
//  備考     : 
//  
u_int32 getPLCSeries( u_int32 netID,	// ﾈｯﾄﾜｰｸID
					  u_int32 nodeID )	// ﾉｰﾄﾞID
{
	int i;
	WORD wTotal;
	HOST HostData;
	wTotal=ExtGetTotalHost();
	for( i = 0; i < wTotal; i++ ){
		if( ExtGetHostData( i, &HostData ) ) {
			if( HostData.wNetwork==netID &&
				HostData.wNode==nodeID){
				return HostData.wTarget;
			}
		}
	}
	return 0;
}
