// ============================================================================
// @(h) DatMod.CPP 	2004.01.26 S.Nakata

// @(s)
//    	データモジュールアクセス処理API関数群

// 修正履歴: 2004/01/26 新規

#include "TrendCommonInclude.h"
#include "DatMod.h"
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <semaphore.h>
#include <signal.h>
//#include <dirent.h>

#include <sys/mman.h>
#include <errno.h>
/*
#include "nsbs.h"
#define	_OPT_PROTOS
#include <modes.h>
#include <windows.h>
#include <tchar.h>
#include <stdlib.h>
#include <string.h>
#include <winemu.h>
#include <memory.h>
#include <types.h>

#include <run.h>
#include <ipssrun.h>
#include <PnlTrend.h>
#include <PnlAlarm.h>
#include <PnlShare.h>
#include <DatMod.h>
*/

#ifdef SH_4
#include "WinToOs9.h"
#endif /* SH_4 */

static void *seek_mem(void *pmem, long l){
	char *pc=(char*)pmem;
	return((pc+l));
}

#pragma pack(2)

typedef struct _PANEL_TREND_LOAD {
	u_int32					uDlogSize;		/* データログ情報サイズ */
	u_int32					uItemSize;		/* アイテム情報のサイズ */
	u_int32					uItemRSize;		/* アイテム情報(RUN)のサイズ */
	u_int32					uNumrSize;		/* 値データサイズ */
	u_int32					uTimeSize;		/* 時刻情報サイズ */
	u_int32					uTickSize;		/* tick情報サイズ */
	u_int32					uFileSize;		/* ファイル情報サイズ */
	PPANEL_DLOG_RUN			pDlog;			/* データログ情報 */
	PPANEL_DLOG_ITEM		pItem;			/* アイテム情報 */
} PANEL_TREND_LOAD, *PPANEL_TREND_LOAD;

#pragma pack()

/**
 * データログ情報を破棄する \n
 * @param void* pHandle \n
 *			I : 部品ハンドル \n
 * @param PPANEL_TREND_LOAD \n
 */
int FreeTrendData( void* pHandle, PPANEL_TREND_LOAD pTrendData )
{
	pTrendData->uDlogSize	= 0;	/* データログ情報サイズ */
	pTrendData->uItemSize	= 0;	/* アイテム情報のサイズ */
	pTrendData->uItemRSize	= 0;	/* アイテム情報(RUN)のサイズ */
	pTrendData->uNumrSize	= 0;	/* 値データサイズ */
	pTrendData->uTimeSize	= 0;	/* 時刻情報サイズ */
	pTrendData->uTickSize	= 0;	/* tick情報サイズ */
	pTrendData->uFileSize	= 0;	/* ファイル情報サイズ */
	int i = 0;

	/* アイテム情報 */
	if( pTrendData->pItem ){
#ifndef _LINUX			//[NSV3 Porting]:  changes for DataLog
		for( i = 0; pTrendData->pDlog && i < pTrendData->pDlog->head.lItemNum; i++ ){
			if( ( pTrendData->pItem[i].nFileNameSize ) > 0 && ( pTrendData->pItem[i].pFileName ) ){
				free( pTrendData->pItem[i].pFileName );
				pTrendData->pItem[i].pFileName = NULL;
			}
		}		
#endif
		free( pTrendData->pItem );
		pTrendData->pItem = NULL;
	}

	/* データログ情報 */
	if( pTrendData->pDlog ){
		free( pTrendData->pDlog );
		pTrendData->pDlog = NULL;
	}

	return 1;
}

/**
 * データログ設定ファイルをロードする \n
 * データログ情報、アイテム情報を読み出し、データログで使用するデータサイズを計算する \n
 * ※アイコン情報はロードしない \n
 * @param void* pHandle \n
 *			I : 部品ハンドル \n
 * @param FILE*	file \n
 *			I : ファイルポインタ \n
 * @param PPANEL_TREND_LOAD \n
 *			O : データログ情報 \n
 * @return int \n
 *			結果 \n
 *				1 : 読み込み正常終了 \n
 *				0 : 登録無し \n
 *				1 : データモジュールと正常にリンク \n
 *				-3: メモリアクセス関連エラー \n
 *				-4: ファイルリードエラー \n
 * @todo 1. 2006.09.12 [NSV670]画面切換高速化対応 ロード処理を関数化\n
 *
 */
int LoadTrendData( void* pHandle, FILE* file, PPANEL_TREND_LOAD pTrendData )
{
	PANEL_DLOG			head		= { 0 };	/* ヘッダ情報 */
	u_int32				uDlogSize	= 0;		/* データログ情報サイズ */
	u_int32				uItemSize	= 0;		/* アイテム情報のサイズ */
	u_int32				uItemRSize	= 0;		/* アイテム情報(RUN)のサイズ */
	u_int32				uNumrSize	= 0;		/* 値データサイズ */
	u_int32				uTimeSize	= 0;		/* 時刻情報サイズ */
	u_int32				uTickSize	= 0;		/* tick情報サイズ */
	u_int32				uFileSize	= 0;		/* ファイル情報サイズ */
	u_int32				uNumrCnt	= 0;		/* 値データ数 */
	u_int32				uTimeCnt	= 0;		/* 時刻情報数 */
	u_int32				uTickCnt	= 0;		/* tick情報数 */
	u_int32				uFileCnt	= 0;		/* ファイル数 */
	int					nRet		= 1;		/* 戻り値 */
	int					nRead		= 0;		/* 読み出し結果 */
	int					i,j,k;
	
	/* 引数チェック */
	if( !pHandle || !file || !pTrendData ){
		nRet = -4;
		goto EXIT;
	}

	/* ヘッダ部読み出し */
#ifdef SH_4
	if( get_PANEL_DLOG( ( void* )&head, file ) != 1 ){
#else	/* SH_4 */
	if( fread( &head, sizeof( PANEL_DLOG ), 1, file ) != 1 ){
#endif	/* SH_4 */
		nRet = -4;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	chg_PANEL_DLOG( ( void* )&head );
#endif /* CPU_BIGEND */

	/* 登録なしなので処理せず抜ける */
	if( head.lItemNum == 0 ){ return 0; }

	/* アイテム情報＆アイテム情報(RUN)のサイズ設定*/
	uDlogSize	= sizeof( PANEL_DLOG_RUN );
	uItemSize	= head.lItemNum * sizeof( PANEL_DLOG_ITEM );
	uItemRSize	= head.lItemNum * sizeof( PANEL_DLOG_ITEM_RUN );

	/* データログ情報＆アイテム情報領域確保 */
	pTrendData->pDlog		= ( PPANEL_DLOG_RUN )calloc( 1, uDlogSize );
	pTrendData->pItem		= ( PPANEL_DLOG_ITEM )calloc( 1, uItemSize );

	/* 領域確保失敗 */
	if( !pTrendData->pDlog || !pTrendData->pItem ){
		nRet = -3;
		goto EXIT;
	}

	/* ヘッダ情報コピー */
	memcpy( &pTrendData->pDlog->head, &head, sizeof( PANEL_DLOG ) );

	for( i = 0; i < head.lItemNum; i++ ){		
#ifdef SH_4
		if( head.wVersion < PANEL_DLOG_RUN_VERSION_6 ){
			nRead = get_PANEL_DLOG_ITEM_V5( ( void* )&pTrendData->pItem[i], file );
		}else{
			nRead = get_PANEL_DLOG_ITEM( ( void* )&pTrendData->pItem[i], file );
		}
#endif /* SH_4 */

		if( nRead != 1 ){
			nRet = -4;
			goto EXIT;
		}
		
#ifdef CPU_BIGEND
		if( head.wVersion < PANEL_DLOG_RUN_VERSION_6 ){
			chg_PANEL_DLOG_ITEM_V5( ( void* )&pTrendData->pItem[i] );
		}else{
			chg_PANEL_DLOG_ITEM( ( void* )&pTrendData->pItem[i] );
		}
#endif /* CPU_BIGEND */
	
		/* [NSV6260E] SPU設定の場合ﾌﾗｸﾞONし、収集期間ﾀｲﾌﾟを常時に戻しておく */
		if( ( pTrendData->pItem[i].nSave == 2 ) ){		// SPU収集ﾀｲﾌﾟのとき
			pTrendData->pDlog->nSpuInterval = ( pTrendData->pItem[i].lInterval / 100 );	// 100倍されて格納
			if( pTrendData->pDlog->nSpuInterval < 10 ) {	// 10ﾐﾘ秒は対象外
				pTrendData->pDlog->nSpuInterval = 10;		// 念のため10ﾐﾘで処理する
			}
			pTrendData->pDlog->bSpuFlag = TRUE;				// SPUﾌﾗｸﾞをONしておく
			pTrendData->pItem[i].nSave = 0;				// 常時ログに変更
			pTrendData->pItem[i].lInterval = 10;		// 1秒周期に変更
		}
			
		/* 実数の場合ﾛｰｶﾙﾃﾞﾊﾞｲｽが4ﾊﾞｲﾄになっていないため調整(本来はﾋﾞﾙﾀﾞを修正すべきところ) ariyoshi*/
		for( k = 0; k < DLOG_ADDRESS_MAX; k++ ){
			if( pTrendData->pItem[i].data[k].nDataFormat == 4 ){	// 実数
				if( pTrendData->pItem[i].data[k].nIndirectMax == 1 && pTrendData->pItem[i].data[k].addressMax.nType == TYPE_LOCAL ){
					pTrendData->pItem[i].data[k].addressMax.nType = TYPE_LOCALL;
				}
				if( pTrendData->pItem[i].data[k].nIndirectMin == 1 && pTrendData->pItem[i].data[k].addressMin.nType == TYPE_LOCAL){
					pTrendData->pItem[i].data[k].addressMin.nType = TYPE_LOCALL;
				}
			}
		}
		if( pTrendData->pItem[i].nNum > 0 && pTrendData->pItem[i].lDispCnt > 0 ){	// address 設定有り & ログ点数有り
			/// ﾛｷﾞﾝｸﾞﾃﾞｰﾀ保管数分
			uNumrSize += ( pTrendData->pItem[i].nNum * pTrendData->pItem[i].lDispCnt * sizeof( NUM_NUM ) );
			/// ﾛｷﾞﾝｸﾞ時刻保管数分(秒単位)
			uTimeSize += ( pTrendData->pItem[i].nNum * pTrendData->pItem[i].lDispCnt * sizeof( time_t ) );
			if( head.wVersion >= PANEL_DLOG_RUN_VERSION_6 ){
				if( ( ( pTrendData->pItem[i].lInterval % 10 ) || pTrendData->pDlog->bSpuFlag ) ) {// 500msec時は、Tick領域を確保する/SPU対応
					/// ﾛｷﾞﾝｸﾞ時刻保管数分(Tick部)
					uTickSize += ( pTrendData->pItem[i].nNum * pTrendData->pItem[i].lDispCnt * sizeof( WORD ) );
				}
			}
		}
		/* NSV6:CSV保存ファイル名取得 */
		if( ( head.wVersion >= PANEL_DLOG_RUN_VERSION_6 ) && ( pTrendData->pItem[i].nFileNameSize > 0 ) ){
#ifdef _LINUX				//[NSV3 Porting]: to store Trend filename
			nRead = fread( pTrendData->pItem[i].pFileName, pTrendData->pItem[i].nFileNameSize * sizeof( WCHAR ), 1, file );
			if( nRead != 1 ){
				nRet = -4;
				goto EXIT;
			}
#else
			uFileCnt = ( pTrendData->pItem[i].nFileNameSize + 1 ) * sizeof( WCHAR );
			pTrendData->pItem[i].pFileName = ( WCHAR* )calloc( 1, uFileCnt );
			if( pTrendData->pItem[i].pFileName ){
				nRead = fread( pTrendData->pItem[i].pFileName, pTrendData->pItem[i].nFileNameSize * sizeof( WCHAR ), 1, file );
				if( nRead != 1 ){
					nRet = -4;
					goto EXIT;
				}
#ifdef CPU_BIGEND
				for( k = 0 ; k < pTrendData->pItem[i].nFileNameSize; k++ ){
					IPSSChgEndian16( ( short* )&( pTrendData->pItem[i].pFileName[k] ) );
				}
				pTrendData->pItem[i].pFileName[k] = 0x00;
#endif /* CPU_BIGEND */
				uFileSize += uFileCnt;
			}else{
				nRet = -3;
				goto EXIT;
			}
#endif
		}
	}
		
	pTrendData->uDlogSize	= uDlogSize;
	pTrendData->uItemSize	= uItemSize;
	pTrendData->uItemRSize	= uItemRSize;
	pTrendData->uNumrSize	= uNumrSize;
	pTrendData->uTimeSize	= uTimeSize;
	pTrendData->uTickSize	= uTickSize;
	pTrendData->uFileSize	= uFileSize;

	return nRet;

EXIT:

	/* エラー発生時は本関数内で確保した領域を解放する */
	FreeTrendData( pHandle, pTrendData );
	
	return nRet;

}

/**
 * データログ設定ファイルをロードし、データログ情報をデータモジュールに格納する \n
 * @param void* pHandle \n
 *			I : 部品ハンドル \n
 * @param FILE*	file \n
 *			I : ファイルポインタ \n
 * @param int*	nRetCode \n
 *			O : レスポンスコード \n
 *				0 : データモジュール正常に作成 \n
 *				1 : データモジュールと正常にリンク \n
 *				-3: メモリアクセス関連エラー \n
 *				-4: ファイルリードエラー \n
 * @return PPANEL_DLOG_RUN \n
 *				NULL：作成失敗 \n
 *				!NULL：作成成功 \n
 * @todo 1. 2006.09.12 [NSV670]画面切換高速化対応 呼び出し元により処理を分岐させる\n
 *
 */
PPANEL_DLOG_RUN LoadData2DataLog( void* pHandle, FILE* file, int* nRetCode )
{
	error_code			ec				= 0;							// OS-9ｴﾗｰｺｰﾄﾞ
  	void*				pmod_exec		= NULL;							// 実行ｴﾝﾄﾘ･ｱﾄﾞﾚｽ用
	Mh_com				pmod_dloghead	= NULL;							// ﾓｼﾞｭｰﾙﾍｯﾀﾞ用
    u_int16				attr_rev		= mkattrevs(MA_REENT,1);		// ｱﾄﾘﾋﾞｭｰﾄ/ﾘﾋﾞｼﾞｮﾝ用
    u_int16				type_lang		= mktypelang(MT_DATA,ML_ANY);	// ﾀｲﾌﾟ/言語を指定及び格納用
	char*				pmname			= PANEL_DLOG_RUN_DATA_NAME;		// ﾃﾞｰﾀﾛｸﾞ用ﾃﾞｰﾀﾓｼﾞｭｰﾙ名
	Mh_com pmod_head = NULL;											//[NSV3 Porting]
	PPANEL_SHARE_DATA 	pShareData 		= NULL;
	PPANEL_RUN_GLOBAL	pprgGlobal		= NULL;
	PANEL_TREND_LOAD	trenddata		= { 0 };
	PPANEL_DLOG_RUN		pDlog			= NULL;
	PPANEL_DLOG_ITEM	pItem 			= NULL;
	PPANEL_DLOG_ITEM_RUN	pItemR		= NULL;
	int					nRet			= 0;
	u_int32				uTotalSize		= 0;
	process_id			id;
	u_int16				prior,age,group,user;
	int32				sched;	
	u_int32				uNumrCnt,uTimeCnt,uTickCnt,uFileCnt;
	int 				i,j,k;

	/* ファイルから情報読み出し */
	nRet = LoadTrendData( pHandle, file, &trenddata );
	if( nRet != 1 ){
		*nRetCode = nRet;
		goto EXIT;
	}

	pprgGlobal = ( ( PPANEL_USER_DLL )pHandle )->getprgGlobal();
	pShareData = ( PPANEL_SHARE_DATA )pprgGlobal->getShareData();

	/* データモジュールとリンク済み */
	if( pShareData ){
		;
	/* データモジュールとリンクしてない場合、リンクする */
	}else{
		ec = _os_link( &pmname, &pmod_dloghead, &pmod_exec, &type_lang, &attr_rev );
		if( ec != 0 ){
			*nRetCode = -3;
			goto EXIT;
		}
		pShareData = ( PPANEL_SHARE_DATA )pmod_exec;
		/* データモジュールのポインタをセット */
		pprgGlobal->setShareData( pShareData );
	}

	pShareData->pDlog = NULL;

	/// VRAM使用状況
	///											--- ＶＲＡＭ部（共有）
	/// PANEL_DLOG_RUN			Dlog			 ↑ ﾍｯﾀﾞ情報(実領域)
	/// PANEL_DLOG_ITEM			Item			 ↑	ITEM情報(実領域)
	/// PANEL_DLOG_ITEM_RUN 	ItemR			 	ITEM_RUN情報(実領域)
	/// NUM_NUM					numrLogData			値ﾃﾞｰﾀ部(実領域)
	/// time_t					fTime.time		 ↓ 時刻ﾃﾞｰﾀ部(実領域)
	/// WORD					fTime.tick		 ↓ Tickﾃﾞｰﾀ部(実領域)
	/// WCHAR					szFileName		 ↓ ﾌｧｲﾙ名称部(実領域)
	///											---

	/* 必要VRAMサイズ計算 */
	uTotalSize = trenddata.uDlogSize	+	/* データログ情報サイズ */
				 trenddata.uItemSize	+	/* アイテム情報のサイズ */
		 		 trenddata.uItemRSize	+	/* アイテム情報(RUN)のサイズ */
				 trenddata.uNumrSize	+	/* 値データサイズ */
				 trenddata.uTimeSize	+	/* 時刻情報サイズ */
				 trenddata.uTickSize	+	/* tick情報サイズ */
				 trenddata.uFileSize	+	/* ファイル情報サイズ */
				 sizeof(int)	+			//[NSV3 Porting]
				 sizeof(int)	;			//[NSV3 Porting]
	/* VRAM領域確保 */
	//ec = _os_srqmem( &uTotalSize, ( void* )pDlog, LOG_MEM_COLOR );
	if( ( ec = _os_datmod( "P_DLOG",								//[NSV3 Porting]: replacement of _os_srqmem
			uTotalSize,
			&attr_rev,
			&type_lang,
			( MP_OWNER_READ | MP_OWNER_WRITE ),
			( void** )&pDlog,
			( Mh_data* )&pmod_head ) ) != SUCCESS ){

		return -2;
	}

	if( ec != 0 ){
		*nRetCode = -3;
		goto EXIT;
	}

	/* VRAM部のアクセス権限を与える */
	ec = _os_id( &id, &prior, &age, &sched, &group, &user );
	if( ec != 0 ){
		*nRetCode = -3;
		goto EXIT;
	}

	ec = _os_permit( ( void* )pDlog, uTotalSize, ( u_int32 )( MP_OWNER_READ | MP_OWNER_WRITE ), id );
	if( ec != 0 ){
		*nRetCode = -3;
		goto EXIT;
	}

	/* 初期化 */
	memset( pDlog, 0, uTotalSize );

	/* VRAM領域サイズをセットしておく */
	pShareData->lVramSize[SHARE_TYPE_DLOG] = uTotalSize;

	/* 読み出したデータログ情報をコピー */
	memcpy( pDlog, trenddata.pDlog, trenddata.uDlogSize );

	/* アイテム情報＆アイテム情報(RUN)の格納位置をセット */
	pItem	= ( PPANEL_DLOG_ITEM )seek_mem( pDlog, trenddata.uDlogSize );
	pItemR	= ( PPANEL_DLOG_ITEM_RUN )seek_mem( pDlog, trenddata.uDlogSize + trenddata.uItemSize );

	
	/* アドレス位置更新 */
	pShareData->pDlog = pDlog;
	pDlog->pItem	= pItem;
	pDlog->pItemR	= pItemR;
	pDlog->offSetItem	= trenddata.uDlogSize;   //[NSV3 Porting]
	pDlog->offSetItemR	= trenddata.uDlogSize + trenddata.uItemSize;  //[NSV3 Porting]
	uNumrCnt = uTimeCnt = uTickCnt = uFileCnt = 0;
	for( i = 0; i < trenddata.pDlog->head.lItemNum; i++ ){
		/* 読み出しておいた情報をコピー */
		memcpy( &pItem[i], &trenddata.pItem[i], sizeof( PANEL_DLOG_ITEM ) );
		
		/* アイテム情報(RUN)初期化 */
		if( pItem[i].nNum > 0 && pItem[i].lDispCnt > 0){		// address 設定有り & ログ点数有り
			pItemR[i].nFirst	= 1;
			pItemR[i].lHead		= -1;
			pItemR[i].nRinged	= 0;
			pItemR[i].nEntry	= 0;
			pItemR[i].nStop		= 0;
			
			/* pItemR中のnumrLogDataのﾃﾞｰﾀ領域のｱﾄﾞﾚｽを計算する */
			pItemR[i].numrLogData = ( NUM_NUM* )seek_mem( pItemR, ( trenddata.uItemRSize + uNumrCnt ) );
			pItemR[i].offsetNumrLogData= uNumrCnt+trenddata.uItemRSize;//[NSV3 Porting]
			uNumrCnt += trenddata.pItem[i].nNum * trenddata.pItem[i].lDispCnt * sizeof( NUM_NUM );
			
			/* pItemR中のfTimeのﾃﾞｰﾀ領域のｱﾄﾞﾚｽを計算する */
			pItemR[i].fTime = ( time_t* )seek_mem( pItemR, ( trenddata.uItemRSize + trenddata.uNumrSize + uTimeCnt ) );
//=====================================================================================
// NSV3 Porting : change in pItem Address offset : multiple group datalog. defect id 9805.
//=====================================================================================
#ifdef _LINUX
			pItemR[i].offsetfTime=(char*)(pItemR+i)->fTime-(char*)(pItemR+i);
#else	
		pItemR[i].offsetfTime = trenddata.uItemRSize + trenddata.uNumrSize + uTimeCnt;//[NSV3 Porting]
#endif
			pItemR[i].wTick = NULL;
			uTimeCnt += trenddata.pItem[i].nNum * trenddata.pItem[i].lDispCnt * sizeof( time_t );
			
			if( trenddata.pDlog->head.wVersion >= PANEL_DLOG_RUN_VERSION_6 ){
				/// todo . 2005.06.25 周期を0.5秒周期に設定した後、ｲﾍﾞﾝﾄに変更した場合値が残るため条件追加
				if( ( pItem[i].nType == 0 ) && 		// 周期毎に限るの条件追加
				    ( ( pItem[i].lInterval % 10 ) || pDlog->bSpuFlag) ) {	// 500msec時は、Tick領域を確保する/SPU対応
					/// ﾛｷﾞﾝｸﾞ時刻保管数分(Tick部)
					pItemR[i].wTick = ( WORD* )seek_mem( pItemR, ( trenddata.uItemRSize + trenddata.uNumrSize + trenddata.uTimeSize + uTickCnt ) );
					pItemR[i].offsetwTick= trenddata.uItemRSize + trenddata.uNumrSize + trenddata.uTimeSize + uTickCnt;//[NSV3 Porting]
					uTickCnt += trenddata.pItem[i].nNum * trenddata.pItem[i].lDispCnt * sizeof( WORD );
				}
			}
		}
		//========================================================================================
		//  [NSV3 Porting] : All GETPTR_ADDR for accessing address from shared memory
		//========================================================================================
#ifndef _LINUX			//[NSV3 Porting]: changes for Datalog
		/// pItem中のpFileNameのﾃﾞｰﾀ領域のｱﾄﾞﾚｽを計算する
		if( pItem[i].nFileNameSize > 0 ){
			pItem[i].pFileName = ( WCHAR* )seek_mem( pItemR, ( trenddata.uItemRSize + trenddata.uNumrSize + trenddata.uTimeSize + trenddata.uTickSize + uFileCnt ) );
			k = ( trenddata.pItem[i].nFileNameSize + 1 ) * sizeof( WCHAR );
			memcpy( pItem[i].pFileName, trenddata.pItem[i].pFileName, k );
			uFileCnt += k;
		}
#endif
	}

	/* Ver6 形状指定改善編(データロググラフ部品のアイコンのユーザ編集) 2004.05.11 Start */
	if( IPSSGetVersionInfo( pHandle ) >= 0x600 ){
		WCHAR szFileName[FILE_NAME_MAX+1];
		char szBuf[(FILE_NAME_MAX+1)*2];
		PTREND_ICON_INFO pIconInfo;
	
		pIconInfo = ( PTREND_ICON_INFO )&pDlog->IconInfo;
		if( pIconInfo == NULL ){
			*nRetCode = -3;
			goto EXIT;
		}
		memset( pIconInfo, 0, sizeof( TREND_ICON_INFO ) );

		if( ( fread( &pIconInfo->wIconStatus, sizeof( WORD ), 1, file ) ) != 1 ){
			*nRetCode = -4;
			goto EXIT;
		}
#ifdef CPU_BIGEND
		IPSSChgEndian16( ( short* )&pIconInfo->wIconStatus );
#endif /* CPU_BIGEND */

		WORD wCheck = 0x0001;
		for( i = 0;i < DLOG_ICON_NUM; i++ ){
			if( pIconInfo->wIconStatus & wCheck ){
				memset( szFileName, 0, sizeof( WCHAR ) * ( FILE_NAME_MAX + 1 ) );
				if( fread( szFileName, sizeof( WCHAR ) * FILE_NAME_MAX, 1, file ) != 1 ){
					*nRetCode = -4;
					goto EXIT;
				}
#ifdef CPU_BIGEND
				for( j = 0; j < FILE_NAME_MAX; j++ ){
					IPSSChgEndian16( ( short* )&szFileName[j] );
				}
#endif /* CPU_BIGEND */
#ifdef _UNICODE
				_tcscpy( pIconInfo->szIconFileName[i], szFileName );
#else
				WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, szFileName, -1, szBuf, sizeof( szBuf ), NULL, NULL );
				_tcscpy( pIconInfo->szIconFileName[i],szBuf );
#endif
			}
			wCheck = wCheck << 1;
		}	
	}
	/* Ver6 形状指定改善編(データロググラフ部品のアイコンのユーザ編集) 2004.05.11 End */

	*nRetCode = 0;						// ﾃﾞｰﾀﾓｼﾞｭｰﾙを新規に作成した

	FreeTrendData( pHandle, &trenddata );

	return pDlog;

EXIT:
	
	FreeTrendData( pHandle, &trenddata );
	if( *nRetCode ){
		DMTermDatMod( pHandle );
	}

	return NULL;

}

/**
 * データモジュール内のデータログ情報を取得する \n
 * @param void* pHandle \n
 *			I : 部品ハンドル \n
 * @param FILE*	file \n
 *			I : ファイルポインタ \n
 * @param int*	nRetCode \n
 *			O : レスポンスコード \n
 *				0 : データモジュール正常に作成 \n
 *				1 : データモジュールと正常にリンク \n
 *				-3: メモリアクセス関連エラー \n
 *				-4: ファイルリードエラー \n
 * @return PPANEL_DLOG_RUN \n
 *				NULL：作成失敗 \n
 *				!NULL：作成成功 \n
 * @todo 1. 2006.09.12 [NSV670]画面切換高速化対応 呼び出し元により処理を分岐させる\n
 *
 */
PPANEL_DLOG_RUN LinkData2DataLog( void* pHandle, FILE* file, int* nRetCode )
{
	error_code			ec				= 0;							// OS-9ｴﾗｰｺｰﾄﾞ
  	void*				pmod_exec		= NULL;							// 実行ｴﾝﾄﾘ･ｱﾄﾞﾚｽ用
	Mh_com				pmod_dloghead	= NULL;							// ﾓｼﾞｭｰﾙﾍｯﾀﾞ用
	Mh_com				pmod_dloghead_1	= NULL;							// [NSV3 Porting]
    u_int16				attr_rev		= mkattrevs(MA_REENT,1);		// ｱﾄﾘﾋﾞｭｰﾄ/ﾘﾋﾞｼﾞｮﾝ用
    u_int16				type_lang		= mktypelang(MT_DATA,ML_ANY);	// ﾀｲﾌﾟ/言語を指定及び格納用
	char*				pmname			= PANEL_DLOG_RUN_DATA_NAME;		// ﾃﾞｰﾀﾛｸﾞ用ﾃﾞｰﾀﾓｼﾞｭｰﾙ名
	char*					name = "P_DLOG";							//[NSV3 Porting] : shared memory name
	PPANEL_SHARE_DATA 	pShareData 	= NULL;
	PPANEL_RUN_GLOBAL	pprgGlobal	= NULL;
	PPANEL_DLOG_RUN		pDlog 		= NULL;
	PANEL_DLOG 			head 		= { 0 };
	char 	memname[PATH_MAX+1];										//[NSV3 Porting]
	process_id			id;
	u_int16				prior,age,group,user;
	int32				sched;	
	struct stat stat;								//[NSV3 Porting]
	void* 	addr;									//[NSV3 Porting]
	/* ヘッダ部読み出し */
#ifdef SH_4
	if( get_PANEL_DLOG( ( void* )&head, file ) != 1 ){
#else	/* SH_4 */
	if( fread( &head, sizeof( PANEL_DLOG ), 1, file ) != 1 ){
#endif	/* SH_4 */
		*nRetCode = -4;
		goto EXIT;
	}
#ifdef CPU_BIGEND
	chg_PANEL_DLOG( ( void* )&head );
#endif /* CPU_BIGEND */

	/* 登録なしなので処理せず抜ける */
	if( head.lItemNum == 0 ){ return NULL; }

	pprgGlobal = ( ( PPANEL_USER_DLL )pHandle )->getprgGlobal();
	pShareData = ( PPANEL_SHARE_DATA )pprgGlobal->getShareData();
	/* データモジュールとリンク済み */
	if( pShareData ){
		;
	/* データモジュールとリンクしてない場合、リンクする */
	}else{
		ec = _os_link( &pmname, &pmod_dloghead, &pmod_exec, &type_lang, &attr_rev );
		if( ec != 0 ){
			*nRetCode = -3;
			goto EXIT;
		}
		pShareData = ( PPANEL_SHARE_DATA )pmod_exec;
		/* データモジュールのポインタをセット */
		pprgGlobal->setShareData( pShareData );
	}

	/* タスク側が未初期化の場合、ここで同期をとる */
	for( int count = 0;; count++ )
	{
		if(	pShareData->nInActive  )
		{	/* 少なくとも終了状態ではない */
			if(	pShareData->nInActive == (int)DLOG_ACTIVE_WAIT_RUN )
			{	/* RUNの同期処理を待っている場合 */
				/* 待ち状態を解除しTrendProcを初期化 */
				pShareData->nInActive=(int)DLOG_ACTIVE_INIT;
			}
			break;
		}
		if( count >= TRENDPROC_INITIAL_TIMEOUT_COUNT )
		{
			*nRetCode = -3;				/* タイムアウト時間経過しても読めてないので何らかの異常が発生 */
			goto EXIT;
		}

		Sleep( TRENDPROC_INITIAL_WAIT_INTERVAL );
	}

	//pDlog = pShareData->pDlog;					//[NSV3 Porting]

	if( pShareData->lVramSize[SHARE_TYPE_DLOG] > 0 ){
		/* VRAM部のアクセス権限を与える */
		ec = _os_id(&id, &prior, &age, &sched, &group, &user);
		if( ec != 0 ){
			*nRetCode = -3;
			goto EXIT;
		}
		//ec = _os_permit( ( void* )pDlog, pShareData->lVramSize[SHARE_TYPE_DLOG], ( u_int32 )( MP_OWNER_READ | MP_OWNER_WRITE ), id );
		//********************************************************************************************
		//ec = _os_link( &name, &pmod_dloghead_1, (void**)&pDlog, &type_lang, &attr_rev );
		int id,fd,length,error;
		id = getuid();
			snprintf(memname, sizeof(memname), "%s-%d", name,id );
			printf("a__ memname: %s\n", memname);
			fd = shm_open(memname, O_RDWR, 0666);
			    if (-1 == fd) {
			        perror("shm_open failed");
			        return NULL;
			        //exit(EXIT_FAILURE);
			    }
			    error = fstat(fd, &stat);
			    length = stat.st_size;
			    addr = mmap(NULL, length, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
			    	if (MAP_FAILED == addr) {
			            perror("mmap failed");
			            exit(EXIT_FAILURE);
			        }
			    	pShareData->pDlog=(PPANEL_DLOG_RUN)addr;
			    	pDlog=pShareData->pDlog;
			    	int uTotalSize = length;
			    	

		//**********************************************************************************************
		/*if( ec != 0 ){
			*nRetCode = -3;
			goto EXIT;
		}*/
	}else{
		pDlog->pItem = NULL;
		pDlog->pItemR= NULL;
	}

	*nRetCode = 1;						// 作成されたﾃﾞｰﾀﾓｼﾞｭｰﾙにﾘﾝｸした

	return pDlog;

EXIT:
	
	if( *nRetCode ){
		DMTermDatMod( pHandle );
	}

	return NULL;

}

/**
 * データモジュールを作成またはリンクする関数 \n
 * @param void* pHandle \n
 *			I : 部品ハンドル \n
 * @param FILE*	file \n
 *			I : ファイルポインタ \n
 * @param int*	nRetCode \n
 *			O : レスポンスコード \n
 *				0 : データモジュール正常に作成 \n
 *				1 : データモジュールと正常にリンク \n
 *				-3: メモリアクセス関連エラー \n
 *				-4: ファイルリードエラー \n
 * @param int	nMode \n
 *			I : 呼び出し元 \n
 *				0 : タスク \n
 *				1 : ラン \n
 * @return PPANEL_DLOG_RUN \n
 *				NULL：作成失敗 \n
 *				!NULL：作成成功 \n
 * @todo 1. 2006.09.12 [NSV670]画面切換高速化対応 呼び出し元により処理を分岐させる\n
 *
 */
PPANEL_DLOG_RUN DMLinkData2DataLog( void* pHandle, FILE* file, int* nRetCode, int nMode )
{
	/* データログタスク側からのアクセス  */
	if( !nMode ){
		/* データログ設定ファイルをロードし、データモジュールに格納 */
		return LoadData2DataLog( pHandle, file, nRetCode );

	/* ラン側からのアクセス */
	}else{
		/* データモジュールにリンクし、データログ情報を取得 */
		return LinkData2DataLog( pHandle, file, nRetCode );

	}
}

