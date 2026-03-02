// ============================================================================
// @(h) IPSSMevnUtilites.cpp		NS_Ver7.00E	( 2007.11.06 S.Nakata )

// ============================================================================
// @(s) マルチベンダ用IPSSXXXの汎用的な関数を記述する
//  

// ============================================================================
/**
* @file  IPSSMevnUtilites.cpp
* マルチベンダ用IPSSXXXの汎用的な関数を記述する
*
*/

// ============================================================================
#include "IPSSCommonInclude.h"
#include "Apt_CommRun.h"
#include "ProtUserFuncRun.h"
#ifdef DMALLOC
#include "dmalloc.h"
#endif

#define IPSSMVENUTIL_DEBUG	0

#if IPSSMVENUTIL_DEBUG
#define IPSSMVEN_DEBUG_PRINT printf
#else
#define IPSSMVEN_DEBUG_PRINT noFunc
#endif

// 2007.09.26 DF1対応
extern void* IPSSGetPlcAreaList(void *pHandle, WORD *pTotal);

//////////////////////////////////////////////////////////////////////////////
/**
* IPSSCheckExistenceSTAdreessの説明<BR>
*   指定されたアドレスのホスト種別を調べて、ＤＦ１接続且つ、アドレス種別がＳＴの場合<BR>
*   TRUEで返す。それ以外はすべてFALSEで返す。
* @param	void* pHandle <BR>
*				I : ハンドル <BR>
* @param	PADDRESS_NUM pAddrNum <BR>
*				I : 検査対象となるアドレス
* @return	 BOOL <BR>
*				TRUE  : DF1且つｱﾄﾞﾚｽ種別がSTの場合
*				FALSE : 上記以外
* @note. 2007.11.06 [NSV700E] 新規作成
*/
BOOL WINAPI IPSSCheckExistenceSTAdreess( void* pHandle, PADDRESS_NUM pAddrNum )
{
	
	/// パラメータチェック
	if( pHandle==NULL || pAddrNum==NULL ){ return FALSE; }
	//	ローカルデバイス？
	if ( pAddrNum->nType != TYPE_LOCAL ) { return FALSE; }
	
	
	/// アドレスからオムロンデバイスを取り出しホストの種別がＤＦ１か確認する
	HOST HostData = {0};													// ホストデータ取得用
	POMRON_DEVICE pOmDev = ( POMRON_DEVICE )&pAddrNum->data.localdevDev;	// ホストデータ取得用 オムロンデバイス
	IPSSMVEN_DEBUG_PRINT("IPSSCheckExistenceSTAdreess wHostID=%d\n",pOmDev->wHostID);
	if( pOmDev->wHostID == 0 )  { return FALSE; }							// PTﾒﾓﾘは、処理不要
	if( ExtGetHostName( pOmDev->wHostID, &HostData ) == FALSE ) {			// ホストデータ取得
		IPSSMVEN_DEBUG_PRINT("IPSSCheckExistenceSTAdreess ExtGetHostName wHostID=%d error \n",pOmDev->wHostID);
		return FALSE;														// 該当なし
	}
	
	IPSSMVEN_DEBUG_PRINT("IPSSCheckExistenceSTAdreess wTarget=%d\n",HostData.wTarget);
	if( ISDF1( HostData.wTarget ) ){
		/// ホストがＤＦ１なのでＳＴアドレスかどうか判定する
		IPSSMVEN_DEBUG_PRINT("IPSSCheckExistenceSTAdreess nDev=%d\n", pOmDev->nDev);
		switch( pOmDev->nDev ){
		case 14:						// ST
			return TRUE;
		default:
			break;
		}
	}
	return FALSE;
}

//////////////////////////////////////////////////////////////////////////////
/**
* IPSSGetDF1DwordBitの説明<BR>
* アドレスを調べて2ワードアドレスでDF1かつ、指定のアドレス位置が奇数の場合<BR>
* エレメント位置の値を1引いて返す。また、戻り値にてアドレスの種別を返す。
* ※※※奇数のアドレスであった場合、無条件でエレメントを-1するので注意！！！
*
* @param	void* pHandle <BR>
*				I : ハンドル <BR>
* @param	PADDRESS_NUM pAddrNum <BR>
*				I : 検査対象となるアドレス
* @return	 short <BR>
*				TYPE_EVEN_NUMBER：DF12ワードアドレスのアドレス位置が奇数
*				TYPE_ODD_NUMBER：DF12ワードアドレスのアドレス位置が偶数
*				TYPE_NORMAL_ADDRESS：上記以外のアドレス
*
* @note. 2007.11.06 [NSV700E] 新規作成
*/
short WINAPI IPSSGetDF1DwordBit( void* pHandle, PADDRESS_NUM pAddrNum )
{
	/// パラメータチェック
	if( pHandle==NULL || pAddrNum==NULL ){ return TYPE_ADDRESS_ERROR; }
	//	ローカルデバイス？
	if ( pAddrNum->nType != TYPE_LOCAL && pAddrNum->nType != TYPE_LOCALL ) { return FALSE; }
	
	// アドレスからオムロンデバイスを取り出しホストの種別がＤＦ１か確認する
	HOST HostData 		= {0};												// ホストデータ取得用
	POMRON_DEVICE pOmDev = ( POMRON_DEVICE )&pAddrNum->data.localdevDev;	// ホストデータ取得用 オムロンデバイス
	PDF1_DEVICE pDF1Dev = ( PDF1_DEVICE )pOmDev;							// ホストデータ取得用 DF1用デバイス構造体
	
	if( pOmDev->wHostID == 0 )  { return TYPE_NORMAL_ADDRESS; }				// PTﾒﾓﾘは、処理不要
	if( ExtGetHostName( pOmDev->wHostID, &HostData ) == FALSE ) {			// ホストデータ取得
		return TYPE_ADDRESS_ERROR;											// 該当なし
	}
	if( ISDF1( HostData.wTarget ) ){
		// 2ワードアドレスで奇数指定か判定する。
		if( IS_DF1_DWORD_BIT( pOmDev->nDev, HostData.wTarget ) ){
			if( pDF1Dev->nElement % 2 || pDF1Dev->nElement == 1 ){
				// エレメント番号を偶数位置にしておく（奇数位置からのアクセスをPLC側が許可していないため。）
				pDF1Dev->nElement -= 1;
				return TYPE_EVEN_NUMBER;
			}else{
				// NOP
				return TYPE_ODD_NUMBER;
			}
		}
	}
	
	return TYPE_NORMAL_ADDRESS;
}

//////////////////////////////////////////////////////////////////////////////
/**
* IPSSisDF1DwordBitの説明<BR>
* アドレスを調べて2ワードアドレスでDF1かつ、
* ビット指定のできる2ワードアドレスであった場合TRUEで返す。それ以外はすべてFALSEで返す。<BR>
*   
* @param	void* pHandle <BR>
*				I : ハンドル <BR>
* @param	PADDRESS_NUM pAddrNum <BR>
*				I : 検査対象となるアドレス
* @return	 short <BR>
*				TRUE：DF1かつビット指定可能な2ワードデバイスの場合
*				FALSE：上記以外
*				2：
* @note. 2007.11.06 [NSV700E] 新規作成
*/
short WINAPI IPSSIsDF1DwordBit( void* pHandle, PADDRESS_NUM pAddrNum )
{
	/// パラメータチェック
	if( pHandle==NULL || pAddrNum==NULL ){ return FALSE; }
	//	ローカルデバイス？
	if ( pAddrNum->nType != TYPE_LOCAL && pAddrNum->nType != TYPE_LOCALL ) { return FALSE; }
	
	/// アドレスからオムロンデバイスを取り出しホストの種別がＤＦ１か確認する
	HOST HostData 		= {0};												// ホストデータ取得用
	POMRON_DEVICE pOmDev = ( POMRON_DEVICE )&pAddrNum->data.localdevDev;	// ホストデータ取得用 オムロンデバイス
	PDF1_DEVICE pDF1Dev = ( PDF1_DEVICE )pOmDev;							// ホストデータ取得用 DF1用デバイス構造体
	
	if( pOmDev->wHostID == 0 )  { return FALSE; }							// PTﾒﾓﾘは、処理不要
	if( ExtGetHostName( pOmDev->wHostID, &HostData ) == FALSE ) {			// ホストデータ取得
		return FALSE;														// 該当なし
	}
	if( ISDF1( HostData.wTarget ) ){
		// 2ワードアドレスか判定する。
		if( IS_DF1_DWORD_BIT( pOmDev->nDev, HostData.wTarget ) ){
			return TRUE;
		}
	}
	
	return FALSE;
}

//////////////////////////////////////////////////////////////////////////////
/**
* 指定されたADRESS_NUMのデバイスから、
* そのデバイスのエリアリスト位置を返す関数です。 <BR>
*
* @param	void *pHandle <BR>
* 			I:部品ハンドル <BR>
* @param	PADDRESS_NUM paddrNum <BR>
* 			I:取得するデバイスのアドレス情報構造体 <BR>
* @return	PAREA_LIST_FILE_DATA：指定されたデバイスのエリアリスト位置 
*			NULL：見つからない、エラー<BR>
*
* @see		 <BR>
* @note	2007.09.19 [NSV800] マルチベンダ対応 <BR>
*			同様の関数がTrendProcにもあるので注意すること！！！！！
*/
PAREA_LIST_FILE_DATA IPSSGetAreaListPosition( void* pHandle, POMRON_DEVICE pOmDev )
{
	int		i						= 0;	// ループカウンタ
	WORD	wTotal					= 0;	// エリアリスト数
	WORD	wDev					= 0;	// デバイス種別
	PAREA_LIST_FILE_DATA pAreaList = NULL;	// エリアリスト構造体へのポインタ
	HOST	HostData				= {0};
	
	ExtGetHostName( pOmDev->wHostID, &HostData );
	
	pAreaList = ( PAREA_LIST_FILE_DATA )IPSSGetPlcAreaList( pHandle, &wTotal );
	if( !pAreaList ) {
		return NULL;
	}
	
	// 指定されたデバイスのエリアリスト位置を検索する。
	for( i = 0; i < wTotal; i++, pAreaList++ ){
		if( HostData.wTarget != pAreaList->wPlcType ){
			continue;
		}
		// デバイス種別の取得
		// 三菱の拡張ファイルレジスタ
		if( IS_MEL_EX_REGISTER( HostData.wTarget ) && ( EX_REGISTER_START <= wDev && EX_REGISTER_END >= wDev ) ){
			wDev = EX_REGISTER_START;
			// Compoway
		}else if( ISCWAY( HostData.wTarget ) ){
			wDev = pOmDev->nDev >> 2;
			// Siemens
		}else if( ISSIEMENS( HostData.wTarget ) ){
			SIEMENS_DEVICE SiemensDev = {0};
			memcpy( ( void* )&SiemensDev, ( void* )pOmDev, sizeof( SIEMENS_DEVICE ) );
			wDev = SiemensDev.nDev;
		}else{
			wDev = pOmDev->nDev;
		}
		
		// デバイス種別が一致した場合、エリアリストから対象のアドレスが検索されたことになる。
		if( wDev == pAreaList->wAreaTypeID ){
			return pAreaList;
		}
	}
	
	return NULL;
}

//////////////////////////////////////////////////////////////////////////////
/**
* 指定されたADRESS_NUMのデバイスから、
* そのデバイスのエリアリスト位置を返す関数です。 <BR>
* 検索キーを指定し、そのキーに応じた検索処理を行ないます。<BR>
* OMRON_DEVICE構造体が渡せない場合に使用する。<BR>
*
* @param	void *pHandle <BR>
* 				I:部品ハンドル <BR>
* @param	WORD nKeyType <BR>
* 				I:検索するキーのタイプ
* 					KEY_TYPE_DEVICE_KIND(0):デバイス種別(OMRON_DEVICEのnDev) 
* 					KEY_TYPE_FINS_KIND(1):FINS種別
* @param	WORD wTarget <BR>
* 				I:ホスト機種番号 <BR>
* @param	WORD nKey <BR>
* 				I:エリアリスト内を検索するキー <BR>
*
* @return	PAREA_LIST_FILE_DATA：指定されたデバイスのエリアリスト位置 
*			NULL：見つからない、エラー<BR>
*
* @see		 <BR>
* @note	2007.09.19 [NSV800] マルチベンダ対応 <BR>
*			同様の関数がTrendProcにもあるので注意すること！！！！！ 
*/
PAREA_LIST_FILE_DATA IPSSGetAreaListPosition( void* pHandle, WORD nKeyType, WORD wTarget, WORD nKey )
{
	int		i						= 0;	// ループカウンタ
	WORD	wTotal					= 0;	// エリアリスト数
	WORD	wDev					= 0;	// デバイス種別
	PAREA_LIST_FILE_DATA pAreaList = NULL;	// エリアリスト構造体へのポインタ
	
	pAreaList = ( PAREA_LIST_FILE_DATA )IPSSGetPlcAreaList( pHandle, &wTotal );
	if( !pAreaList ) {
		return NULL;
	}
	
	// 指定されたデバイスのエリアリスト位置を検索する。
	for( i = 0; i < wTotal; i++, pAreaList++ ){
		if( wTarget != pAreaList->wPlcType ){
			continue;
		}
		
		// キーに応じて検索する対象を変更する。
		switch( nKeyType ){
		case KEY_TYPE_DEVICE_KIND:	// デバイス種別
			if( nKey == pAreaList->wAreaTypeID ){
				return pAreaList;
			}
			break;
		case KEY_TYPE_FINS_KIND:	// FINS種別
			if( nKey < FINS_KIND_WORD_TYPE ){	// 0x80以下ならビット種別
				if( nKey == pAreaList->FinsBitKind ){
					return pAreaList;
				}
			}else{
				if( nKey == pAreaList->FinsWordKind ){
					return pAreaList;
				}
			}
			break;
		default:
			break;
		}
	}
	
	return NULL;
}

#include "ConfigData.h"

///////////////////////////////////////////////////////////////////////////////
/**
* IPSSGetHostSectionID() <BR>
* ホスト名からHostTable.iniのセクション番号（[HOSTxx]のxx部分）を返す関数です。 <BR>
*
* @param	HOST		Host <BR>
*		I：これから書き込むホストの情報。<BR>
*
* @return	int セクション番号 <BR>
*
* @note 2007.07.20	[NSV700] 対象のホストIDに書き込めない。NS-Runtimeから流用しNSJの処理を追加 <BR>
*		2008.01.18	[NSV800] 共通関数とするため、IPSSに移動。<BR>
*/
int IPSSGetHostSectionID( HOST* Host )
{
	#if  0

	///[NSV8] FB/16 : 修正案
	char		szHostNameMulti[128] = {0};
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, Host->szHostName, -1, szHostNameMulti, sizeof( szHostNameMulti ), NULL, NULL);

	ConfigData	cfg;
	hostRegInfo	hostReg;
	hostReg.hostId = 0;
	cfg.getHostInfo( szHostNameMulti, hostReg );
	TRACE0(("IPSSGetHostSectionID#hostNo=%d\n", hostReg.hostId));
	return	hostReg.hostId;

	#else

	char szHost[512]		= {0};
	//===============================================================
	//[NSV3 Porting]::CipCore data changes
	//===============================================================
#ifndef _LINUX
	INI_INF IniInfHostName = HostIni_Def[12];
#else
	INI_INF IniInfHostName;			//NSV3 porting: to copy data : CIPCore
#endif
	HOST hHostData = {0};
	
	// ホスト総数の取得
	int nHostNum = 0;
	char szHostNum[10] = {0};
	char szHostTablePass[_MAX_PATH] = {0};
	
	GetIniData( HostIni_Def[10], szHostNum );
	memcpy(&IniInfHostName, &HostIni_Def[12], sizeof(INI_INF)); //NSV3 porting: copying data : CIPCore
	nHostNum = atoi( szHostNum );
	
	// ホスト数を取得し、その数分ループを行いセクションを見つける
	for( int i = HOSTTABLE_SECTION_TOP_NUMBER; i <= nHostNum + HOSTTABLE_SECTION_TOP_NUMBER; i++ ){
		char szHostID[10] = {0};
		char szHostNameFromIni[128] = {0};
		sprintf( szHostID, "%d", i );
		
		sprintf( szHost, IniInfHostName.szSct, szHostID );
		strcpy( IniInfHostName.szSct, szHost );
		
		// ホストID：iのホスト名の取得
		GetIniData( IniInfHostName, szHostNameFromIni );
		
		// 設定を書き込む先のホスト名
		char szHostNameMulti[128] = {0};
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, Host->szHostName, -1, szHostNameMulti, sizeof( szHostNameMulti ), NULL, NULL);
		
		// ホストIDとホスト情報のIDが一致？
		if( strcmp( szHostNameFromIni, szHostNameMulti ) == 0 ){
			// 指定のIDを返す
			return i;
			break;
		}else{
			// 再度フォーマット文字を初期化
			strcpy( IniInfHostName.szSct, _T("HOST%s") );
		}
		// NSJがあった場合、再度検索をかける。
		if( ExtGetHostName( NSJ_HOST_ID, &hHostData ) == 1 ){
			char szHostID[10] = {0};
			char szHostNameFromIni[128] = {0};
			sprintf( szHostID, "%d", i );
			
			sprintf( szHost, IniInfHostName.szSct, szHostID );
			strcpy( IniInfHostName.szSct, szHost );
			
			// ホストID：iのホスト名の取得
			GetIniData( IniInfHostName, szHostNameFromIni );
			
			// 設定を書き込む先のホスト名
			char szHostNameMulti[128] = {0};
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, Host->szHostName, -1, szHostNameMulti, sizeof( szHostNameMulti ), NULL, NULL);
			
			// ホストIDとホスト情報のIDが一致？
			if( strcmp( szHostNameFromIni, szHostNameMulti ) == 0 ){
				// 指定のIDを返す
				return i;
				break;
			}else{
				// 再度フォーマット文字を初期化
				strcpy( IniInfHostName.szSct, ("HOST%s") );
			}
		}else{
			// NOP
		}
	}
	return 0;

	#endif
}

//////////////////////////////////////////////////////////////////////
/**
* 指定されたパラメータからDF1のエレメント番号、ワード番号、
* ビット位置を計算する関数です。<BR>
* ※アドレスフォーマットについてはシステム仕様書の表10を参照のこと。
*
* @param OMRON_DEVICE*		pOmDev <BR>
*      	I: OMRONアドレス情報の構造体 <BR>
* @param WORD				wTarget <BR>
*      	I: PLC機種番号 <BR>
* @param int&				nWord <BR>
*      	O:ワード番号 <BR>
* @param int&				nElement <BR>
*      	O:エレメント番号 <BR>
* @param int&				nBitPos <BR>
*      	O:ビット位置番号 <BR>
*
* @return	short 
* 
* @see		PNLLDGetAreaList()
* @note	2007.09.26 [NSV800] Rockwell DF1対応 新規作成 <BR>
*
*/
short IPSSGetElementNumber( OMRON_DEVICE* pOmDev, WORD wTarget, int& nWord, int& nElement, int& nBitPos )
{
#ifdef	NB_V1
	int nBitMod = 0;		// ビット位置を16で割った値
#endif
	if( !pOmDev ){ return -1; }
	
	// DF1では無い場合は無処理。
	if( !ISDF1( wTarget) ){
		return 0;
	}
	
	PDF1_DEVICE pDF1Dev = ( PDF1_DEVICE )pOmDev;	// DF1用のデバイス構造体に変換
	int i = 0;	// ループカウンタ
	
	// 特殊フォーマットのものを処理する
	if( IS_DF1_SPECIAL_ADDRESS( pOmDev->nDev  ) ){
		switch( pOmDev->nDev ){
			// エレメント番号×3 ＋ ワード番号の場合
		case 12:	// T
		case 13:	// C
		case 24:	// R
			// 割り切れる番号を探す
			for( i = 0; i < DF1_MAX_WORD_NUM; i++ ){
				if( !( ( pDF1Dev->nElement - i ) % 3 )  ){
					nElement = ( pDF1Dev->nElement - i )/3;		// エレメント番号
					nWord = i;									// ワード番号
					nBitPos = pDF1Dev->nBitPos;
					break;
				}
			}
			if( i >= DF1_MAX_WORD_NUM ){
				return -1;
			}
			break;
			
			// エレメント番号×２の場合
		case 11:
			// F
			nElement = pDF1Dev->nElement/2;
			nWord = 0;
			nBitPos = pDF1Dev->nBitPos;
			break;
			
			// エレメント番号×42 ＋ ワード番号の場合
		case 14:	// ST
			// 割り切れる番号を探す
			for( i = 0; i < DF1_MAX_WORD_NUM; i++ ){
				if( !( ( pDF1Dev->nElement - i ) % 42 )  ){
					nElement = ( pDF1Dev->nElement - i )/42;	// エレメント番号
					nWord = i;									// ワード番号
					nBitPos = 0;
					break;
				}
			}
			if( i >= DF1_MAX_WORD_NUM ){
				return -1;
			}
			
			break;
			// エレメント番号/２の場合
		case 18:	// SIN
			nElement = pDF1Dev->nElement * 2;
			nWord = 0;
			// ビット位置が8以上ならエレメントを1インデックス
			nElement += pDF1Dev->nBitPos / 8;
			nBitPos = pDF1Dev->nBitPos % 8;
			break;
			
			// エレメント番号×２＋ビット位置/16の場合
		case 7:		// BL
			if( wTarget == PLC_TYPE_DF1_CTRL_COMPACT ){
				int nBitMod = 0;		// ビット位置を16で割った値
				for( i = 0; i < DF1_MAX_BIT_POS; i++ ){
					if( !( ( pDF1Dev->nElement - i ) % 2 )  ){
						nElement = ( pDF1Dev->nElement - i ) / 2;	// エレメント番号
						nBitMod = i;
						break;
					}
				}
				if( i >= DF1_MAX_BIT_POS ){
					return -1;
				}
				
				nWord = 0;
				nBitPos = pDF1Dev->nBitPos + nBitMod * 16;
				
				// SLC,PLC-5のBについては通常のフォーマット
			}else{
				nWord = 0;
				nElement = pDF1Dev->nElement;
				nBitPos = pDF1Dev->nBitPos;
			}
			break;
			// エレメント番号×２＋ビット位置/16の場合
		case 17:	// L,DIN
#ifdef	NB_V1
			nBitMod = 0;		// ビット位置を16で割った値
#else
			int nBitMod = 0;		// ビット位置を16で割った値
#endif
			for( i = 0; i < DF1_MAX_BIT_POS; i++ ){
				if( !( ( pDF1Dev->nElement - i ) % 2 )  ){
					nElement = ( pDF1Dev->nElement - i ) / 2;	// エレメント番号
					nBitMod = i;
					break;
				}
			}
			if( i >= DF1_MAX_BIT_POS ){
				return -1;
			}
			
			nWord = 0;
			nBitPos = pDF1Dev->nBitPos + nBitMod * 16;
			break;
		default:
			nElement = 0;
			nWord = 0;
			nBitPos = 0;
			return -1;
			break;
		}
	}else{
		// SLC500のO,Iは特殊
		if( wTarget == PLC_TYPE_DF1_SLC && ( pOmDev->nDev == 6 || pOmDev->nDev == 25 ) ){
			nElement = pDF1Dev->nFileNumber;
			nBitPos = pDF1Dev->nBitPos;
			nWord = pDF1Dev->nElement;
		}else{
			nWord = 0;
			nElement = pDF1Dev->nElement;
			nBitPos = pDF1Dev->nBitPos;
		}
	}
	
	return 0;
	
}

//////////////////////////////////////////////////////////////////////////
/**
* 指定されたエレメント番号、ワード番号を指定位置にセットする関数です。<BR>
* ※アドレスフォーマットについてはシステム仕様書の表10を参照のこと。
*
* @param OMRON_DEVICE*		pOmDev <BR>
*      	I/O: OMRONアドレス情報の構造体 <BR>
* @param WORD				wTarget <BR>
*      	I: PLC機種番号 <BR>
* @param int				nWord <BR>
*      	I:変更したいワード番号 <BR>
* @param int				nElement <BR>
*      	I:変更したいエレメント番号 <BR>
* @param int				nBitPos <BR>
*      	I:変更したいビット位置番号 <BR>
*
* @return	short 
* 
* @see		PNLLDGetAreaList()
* @note	2007.09.26 [NSV800] Rockwell DF1対応 新規作成 <BR>
*
*/
short IPSSSetElementNumber( OMRON_DEVICE* pOmDev, WORD wTarget, int nWord, int nElement, int nBitPos )
{
	if( !pOmDev ){ return -1; }
	
	// DF1では無い場合は無処理。
	if( !ISDF1( wTarget) ){
		return 0;
	}
	
	PDF1_DEVICE pDF1Dev = ( PDF1_DEVICE )pOmDev;	// DF1用のデバイス構造体に変換
	int i = 0;	// ループカウンタ
	int nOrgElement = 0;
	int nOrgWord = 0;
	int nOrgBitPos = 0;
	
	// 特殊フォーマットのものを処理する
	if( IS_DF1_SPECIAL_ADDRESS( pOmDev->nDev  ) ){
		switch( pOmDev->nDev ){
			// エレメント番号×3 ＋ ワード番号の場合
		case 12:	// T
		case 13:	// C
		case 24:	// R
			// 割り切れる番号を探す
			for( i = 0; i < DF1_MAX_WORD_NUM; i++ ){
				if( !( ( pDF1Dev->nElement - i ) % 3 )  ){
					nOrgElement = ( pDF1Dev->nElement - i )/3;		// エレメント番号
					nOrgWord = i;									// ワード番号
					nOrgBitPos = pDF1Dev->nBitPos;
					break;
				}
			}
			if( i >= DF1_MAX_WORD_NUM ){
				return -1;
			}
			pDF1Dev->nElement = nElement * 3 + nOrgWord;
			pDF1Dev->nBitPos = nBitPos;
			break;
			
			// エレメント番号×２の場合
		case 11:	// F
			pDF1Dev->nElement = nElement * 2;
			pDF1Dev->nBitPos = nBitPos;
			break;
			
			// エレメント番号×42 ＋ ワード番号の場合
		case 14:	// ST
			// 割り切れる番号を探す
			for( i = 0; i < DF1_MAX_WORD_NUM; i++ ){
				if( !( ( pDF1Dev->nElement - i ) % 42 )  ){
					nOrgElement = ( pDF1Dev->nElement - i )/42;	// エレメント番号
					nOrgWord = i;									// ワード番号
					nOrgBitPos = 0;
					break;
				}
			}
			if( i >= DF1_MAX_WORD_NUM ){
				return -1;
			}
			
			pDF1Dev->nElement = nElement * 42 + nOrgWord;
			pDF1Dev->nBitPos = 0;
			break;
			
			// エレメント番号/２の場合
		case 18:	// SIN
			pDF1Dev->nElement = nElement * 2;
			nOrgBitPos = pDF1Dev->nBitPos - ( nElement % 2 ) * 8;
			pDF1Dev->nBitPos = nBitPos + ( nElement % 2 ) * 8;
			break;
			// エレメント番号×２＋ビット位置/16の場合
		case 7:		// BL
			if( wTarget == PLC_TYPE_DF1_CTRL_COMPACT ){
				pDF1Dev->nElement = nElement * 2 + nBitPos / 16;
				pDF1Dev->nBitPos = nBitPos % 16;
				// SLC,PLC-5のBについては通常のフォーマット
			}else{
				pDF1Dev->nElement = nElement;
				pDF1Dev->nBitPos = nBitPos;
			}
			break;
			// エレメント番号×２＋ビット位置/16の場合
		case 17:
			pDF1Dev->nElement = nElement * 2 + nBitPos / 16;
			pDF1Dev->nBitPos = nBitPos % 16;
			break;
		default:
			return -1;
			break;
		}
		// 通常フォーマットのものはそのままセット
	}else{
		// SLC500のO,Iは特殊
		if( wTarget == PLC_TYPE_DF1_SLC && ( pOmDev->nDev == 6 || pOmDev->nDev == 25 ) ){
			pDF1Dev->nFileNumber = nElement;
			pDF1Dev->nBitPos = nBitPos;
			pDF1Dev->nElement = nWord;
		}else{
			pDF1Dev->nElement = nElement;
			pDF1Dev->nBitPos = nBitPos;
		}
	}
#ifdef NB_V1 //暫定 ：6.6のツールチェイン対応 戻り値があるのにreturnしていない
	return 0;
#endif	
}

/**
* 指定のアドレスのRUN用ホスト情報を取得する関数である。 <BR>
* @param	void *pHandle <BR>
* 			I:部品ハンドル <BR>
* @param	PADDESS_NUM pAddrNum <BR>
* 			I:ホスト情報を取得したいアドレス <BR>
* @param	void *pHost <BR>
* 			O:ホスト構造体 <BR>
* @return	int <BR>
*			 0:取得成功 <BR>
*			-1:取得失敗 <BR>
* @see		
* @note	2008.01.24 [NSV800]RUN用のHOST情報取得のため 新規作成
*/
int IPSSGetRunHostInfo( void *pHandle, PADDRESS_NUM pAddrNum, HOST_RUN* pHost )
{
	int nRet = -1;
	
	// RUN用のホスト情報を取得する
	if( IPSSIsLocalAddress( pAddrNum->nType ) ){
		POMRON_DEVICE pOmDev = ( POMRON_DEVICE )&pAddrNum->data.localdevDev;
		if( PNLLDGetHostRunData( pOmDev->wHostID, pHost ) ){
			nRet = 0;
		}
	}
	
	return nRet;
}

//////////////////////////////////////////////////////////////////////////
/**
* 指定のアドレスのホストのマルチバイト文字列の扱いが、\
* OMRON PLCと逆であるかどうかを返す関数です。 \
*
* @param	void *pHandle <BR>
* 			I:部品ハンドル <BR>
* @param	PADDESS_NUM pAddrNum <BR>
* 			I:ホスト情報を取得したいアドレス <BR>
* @return	int <BR>
*			TRUE :マルチバイト時に上位／下位がオムロンPLCと逆 <BR>
*			FALSE:オムロンPLCと同じ <BR>
*
* @see		NONE <BR>
* @note	2006.05.15	[NSV660]FX対応用に追加 <BR>
* @todo 1.	2006.06.28	[NSV660]計算機リンク対応 <BR>
* @todo 2.	2007.08.03	[NSV700]三菱Qシリーズ対応 <BR>
* @todo 3.	2008.01.21	[NSV800]Modbus RTU対応 エンディアン情報をHOST構造体から取得する<BR>
* @todo 4.	2009.02.12	[NSV820]市場不具合対応 nRetがstaticになっているため前回値が保持されてしまう件修正
*/
int IPSSIsCpuLittleEnd( void *pHandle, PADDRESS_NUM pAddrNum )
{
	int nRet = 0;
	HOST_RUN stHost = {0};
	
	if( IPSSGetRunHostInfo( pHandle, pAddrNum, &stHost ) == 0 ){
		if( stHost.wEndian == MBCHAR_END_INDEX_ORDER_FH ){
			nRet = 0;
		}else if( stHost.wEndian == MBCHAR_END_INDEX_ORDER_LH ) {
			nRet = 1;
			// todo 1. 2.
		}else if( IS_CPU_LITTLE_END( stHost.wTarget ) ){
			nRet = 1;
		}
	}
	
	return nRet;
}

//////////////////////////////////////////////////////////////////////////
/**
* PLCのエンディアンがビッグエンディアンであるかどうかを返す。<BR>
*
* @param	void *pHandle <BR>
* 			I:部品ハンドル <BR>
* @param	POMRON_DEVICE pOmDev <BR>
* 			I:ホスト情報を取得したいアドレス <BR>
* @return	int <BR>
*			TRUE :ビッグエンディアンCPU <BR>
*			FALSE:リトルエンディアンCPU <BR>
*
* @see		NONE <BR>
* @note		2008.05.14 [NSV700L] SiemensでデータブロックのREALがおかしい不具合 新規作成
*/
BOOL IPSSIsCPUBigEnd( void* pHandle, PADDRESS_NUM pAddrNum )
{
	if( !pHandle || !pAddrNum ){
		return FALSE;
	}

	PPANEL_RUN_GLOBAL pprgGlobal = ( ( PPANEL_USER_DLL )pHandle )->getprgGlobal();
	return PNLIsCPUBigEnd( pprgGlobal, pAddrNum );
}

//////////////////////////////////////////////////////////////////////////
/**
* PLCのエンディアンがビッグエンディアンであるかどうかを返す。<BR>
*
* @param	void *pHandle <BR>
* 			I:部品ハンドル <BR>
* @param	POMRON_DEVICE pOmDev <BR>
* 			I:ホスト情報を取得したいアドレス <BR>
* @return	int <BR>
*			TRUE :ビッグエンディアンCPU <BR>
*			FALSE:リトルエンディアンCPU <BR>
*
* @see		NONE <BR>
* @note		2008.05.14 [NSV700L] SiemensでデータブロックのREALがおかしい不具合 新規作成
*			同様の関数がTrendProcにもあるので注意すること！！！！！
*/
BOOL PNLIsCPUBigEnd( PPANEL_RUN_GLOBAL pprgGlobal, PADDRESS_NUM pAddrNum )
{
	if( !pprgGlobal || !pAddrNum ){
		return FALSE;
	}
	
	HOST_RUN hostData = {0};
	POMRON_DEVICE pOmDev = ( POMRON_DEVICE )&pAddrNum->data.localdevDev;
	PNLLDGetHostRunData( pOmDev->wHostID, &hostData );
	
	// CPUのエンディアンがビッグエンディアンである場合TRUE
	switch( hostData.wTarget ){
		case PLC_TYPE_SS7:
			return TRUE;
			break;
		default:
			if( hostData.wDwordEndian == DWORD_END_INDEX_HL ){
				return TRUE;
			}
			break;
	}
	
	return FALSE;
}
