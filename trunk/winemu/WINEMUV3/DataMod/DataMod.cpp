// @(h) DatMod.CPP
//	
//	データモジュール処理
//	

#include "runv3commoninclude.h"
#include "finsgateway_dummy.h"
#include "VLC_DOS.h"
#include "VLCM.h"
#include "C200com.h"
#include "brighter.h"
#define NSBS_STEP2 1
#if NSBS_STEP2
#include "ConfigData.h"
#endif


#ifdef DMALLOC
#include "dmalloc.h"
#endif


static mh_com *pmod_head1 = NULL;			// ﾓｼﾞｭｰﾙﾍｯﾀﾞ用
static mh_com *pmod_head2 = NULL;			// ﾓｼﾞｭｰﾙﾍｯﾀﾞ用
static mh_com *pmod_head3 = NULL;			// ﾓｼﾞｭｰﾙﾍｯﾀﾞ用
static mh_com *pmod_head_sb = NULL;			// ﾓｼﾞｭｰﾙﾍｯﾀﾞ用
static mh_com *pmod_head_sw = NULL;			// ﾓｼﾞｭｰﾙﾍｯﾀﾞ用
static mh_com *pmod_head_c200h = NULL;		// ﾓｼﾞｭｰﾙﾍｯﾀﾞ用
static mh_com *pmod_head_cmbuf = NULL;		// ﾓｼﾞｭｰﾙﾍｯﾀﾞ用
static mh_com *pmod_head_bkl_led = NULL;	// ﾓｼﾞｭｰﾙﾍｯﾀﾞ用

/********************************************************************************/
/*																				*/
/*	pprgGlobalのデータモジュールを作成する										*/
/*																				*/
/********************************************************************************/
/* XXX */
//static PANEL_RUN_GLOBAL datamod;
void *LinkData2PanelRunGlobal( int *lpmode )
{
#ifdef CPROC
	if (lpmode == NULL) return NULL;
	*lpmode = 1;
	ConfigData cfg;
	return static_cast<void *>(cfg.getPPANEL_RUN_GLOBAL());
	
#else	// CPROC

	error_code	ec;						// OS-9ｴﾗｰｺｰﾄﾞ
  	static void *pmod_exec = NULL;				// 実行ｴﾝﾄﾘ･ｱﾄﾞﾚｽ用
    u_int16 attr_rev = mkattrevs(MA_REENT,1);		// ｱﾄﾘﾋﾞｭｰﾄ/ﾘﾋﾞｼﾞｮﾝ用
    u_int16 type_lang = mktypelang(MT_DATA,ML_ANY);	// ﾀｲﾌﾟ/言語を指定及び格納用
	char *pmname;
    
	ASSERT( lpmode != NULL );
	
    /* データモジュールを作成する */
	pmname = PANEL_RUN_GLOBAL_DATA_NAME;
	
#ifndef _LINUX

    if ( (ec = _os_datmod(pmname, 
    				sizeof(PANEL_RUN_GLOBAL),
    				&attr_rev, 
    				&type_lang, 
         			(MP_OWNER_READ | MP_OWNER_WRITE), 
         			(void **)&pmod_exec, 
         			(Mh_data *)&pmod_head1)) != SUCCESS )
    {

		/// ｴﾗｰの時は、既にﾃﾞｰﾀ･ﾓｼﾞｭｰﾙがあるので、リンクを行なう
		ec = _os_link(&pmname, &pmod_head1, &pmod_exec, &type_lang, &attr_rev);
		if( ec != SUCCESS )
		{
			return( NULL );
		}
		*lpmode = 1;
		
	}else
	{
		/// ﾃﾞｰﾀ･ﾓｼﾞｭｰﾙ新規作成
		*lpmode = 0;
	}
#else // _LINUX

	_os_datmod(pmname, sizeof(PANEL_RUN_GLOBAL),&attr_rev, &type_lang, (MP_OWNER_READ | MP_OWNER_WRITE), (void **)&pmod_exec, (Mh_data *)&pmod_head1);
	*lpmode = 1;
	
#endif //_LINUX

	return ( pmod_exec );
	
#endif	// CPLOR
	
}

/********************************************************************************/
/*																				*/
/*	win commonのデータモジュールをリンクする									*/
/*																				*/
/********************************************************************************/
/* XXX */
static COMMON_DATA comdata;
void *LinkData2Common( int *lpmode )
{
	error_code	ec;						// OS-9ｴﾗｰｺｰﾄﾞ
  	static void *pmod_exec = NULL;				// 実行ｴﾝﾄﾘ･ｱﾄﾞﾚｽ用
    u_int16 attr_rev = mkattrevs(MA_REENT,1);		// ｱﾄﾘﾋﾞｭｰﾄ/ﾘﾋﾞｼﾞｮﾝ用
    u_int16 type_lang = mktypelang(MT_DATA,ML_ANY);	// ﾀｲﾌﾟ/言語を指定及び格納用
	char *pmname;
    
	ASSERT( lpmode != NULL );
	/* データモジュールを作成する */
	pmname = COMMON_DATA_NAME;

#ifndef _LINUX
    if ( (ec = _os_datmod(pmname, 
    				sizeof(COMMON_DATA),
    				&attr_rev, 
    				&type_lang, 
         			(MP_OWNER_READ | MP_OWNER_WRITE), 
         			(void **)&pmod_exec, 
         			(Mh_data *)&pmod_head2)) != SUCCESS )
    {
										 
		/// ｴﾗｰの時は、既にﾃﾞｰﾀ･ﾓｼﾞｭｰﾙがあるので、リンクを行なう
		ec = _os_link(&pmname, &pmod_head2, &pmod_exec, &type_lang, &attr_rev);
		if( ec != SUCCESS ) {
			return( NULL );
		}
		*lpmode = 1;
	   	return ( pmod_exec );
	} else {
		/// ﾃﾞｰﾀ･ﾓｼﾞｭｰﾙ新規作成
		*lpmode = 0;
   		return ( pmod_exec );
	}
#else //_LINUX
	_os_datmod(pmname, sizeof(COMMON_DATA),&attr_rev, &type_lang, (MP_OWNER_READ | MP_OWNER_WRITE), (void **)&pmod_exec, (Mh_data *)&pmod_head2);
	*lpmode = 1;
	return ( pmod_exec );
#endif //_LINUX

}

// 00/05/13 add naka (S)
/********************************************************************************/
/*																				*/
/*	CM Globalのデータモジュールをリンクする										*/
/*																				*/
/********************************************************************************/
/* XXX */
void *LinkData2CmGlobals( int *lpmode )
{
	error_code	ec;						// OS-9ｴﾗｰｺｰﾄﾞ
  	static void *pmod_exec = NULL;				// 実行ｴﾝﾄﾘ･ｱﾄﾞﾚｽ用
    u_int16 attr_rev = mkattrevs(MA_REENT,1);		// ｱﾄﾘﾋﾞｭｰﾄ/ﾘﾋﾞｼﾞｮﾝ用
    u_int16 type_lang = mktypelang(MT_DATA,ML_ANY);	// ﾀｲﾌﾟ/言語を指定及び格納用
	char *pmname;
    
	ASSERT( lpmode != NULL );
	/* データモジュールを作成する */
	pmname = CM_GLOBALS_DATA_NAME;
    if ( (ec = _os_datmod(pmname, 
    				sizeof(CM_GLOBALS),
    				&attr_rev, 
    				&type_lang, 
         			(MP_OWNER_READ | MP_OWNER_WRITE), 
         			(void **)&pmod_exec, 
         			(Mh_data *)&pmod_head3)) != SUCCESS ) {
										 
//@@@@@@@@@@@@@@@@@@@@
//printf("CM_Globals DataMod Link Start !!! ec=%d\n",ec);
		/// ｴﾗｰの時は、既にﾃﾞｰﾀ･ﾓｼﾞｭｰﾙがあるので、リンクを行なう
		ec = _os_link(&pmname, &pmod_head3, &pmod_exec, &type_lang, &attr_rev);
//@@@@@@@@@@@@@@@@@@@@
//printf("CM_Globals DataMod Link ec=%d\n",ec);
		if( ec != SUCCESS ) {
			return( NULL );
		}
		*lpmode = 1;
	} else {
		memset(pmod_exec, 0, sizeof(CM_GLOBALS));
		/// ﾃﾞｰﾀ･ﾓｼﾞｭｰﾙ新規作成
		*lpmode = 0;
//@@@@@@@@@@@@@@@@@@@@
//printf("CM_Globals DataMod Create ec=%d\n",ec);
	}
	if (pmod_exec){
		ConfigData cfg;
		((CM_GLOBALS*)pmod_exec)->SysMemArr.SBUpBit = (SHORT *)cfg.getSbUpdateFlag();
		((CM_GLOBALS*)pmod_exec)->SysMemArr.SWUpBit = (SHORT *)cfg.getSwUpdateFlag();
	}
	return ( pmod_exec );
}
// 00/05/13 add naka (E)

// 00/05/15 add naka (S)
/********************************************************************************/
/*																				*/
/*	SB_SW_CB($SB)のデータモジュールをリンクする									*/
/*																				*/
/********************************************************************************/
/* XXX */
void *LinkData2SBGlobals( int *lpmode )
{
	if (lpmode == NULL) return NULL;
	*lpmode = 1;
	ConfigData cfg;
	return static_cast<void *>(cfg.getSbArea());
}
/********************************************************************************/
/*																				*/
/*	CW($SW)のデータモジュールをリンクする										*/
/*																				*/
/********************************************************************************/
/* XXX */
void *LinkData2SWGlobals( int *lpmode )
{
	if (lpmode == NULL) return NULL;
	*lpmode = 1;
	ConfigData cfg;
	return static_cast<void *>(cfg.getSwArea());

}
// 00/05/15 add naka (E)
// 00/09/26 add naka (S)
/********************************************************************************/
/*																				*/
/*	C200H Globalのデータモジュールをリンクする									*/
/*																				*/
/********************************************************************************/
/* XXX */
void *LinkData2C200HGlobals( int *lpmode )
{
	error_code	ec;						// OS-9ｴﾗｰｺｰﾄﾞ
  	static void *pmod_exec = NULL;				// 実行ｴﾝﾄﾘ･ｱﾄﾞﾚｽ用
    u_int16 attr_rev = mkattrevs(MA_REENT,1);		// ｱﾄﾘﾋﾞｭｰﾄ/ﾘﾋﾞｼﾞｮﾝ用
    u_int16 type_lang = mktypelang(MT_DATA,ML_ANY);	// ﾀｲﾌﾟ/言語を指定及び格納用
	char *pmname;
    
	ASSERT( lpmode != NULL );
	/* データモジュールを作成する */
	pmname = C200H_GLOBALS_DATA_NAME;
    if ( (ec = _os_datmod(pmname, 
    				sizeof(C200HCM_GLOBALS),
    				&attr_rev, 
    				&type_lang, 
         			(MP_OWNER_READ | MP_OWNER_WRITE), 
         			(void **)&pmod_exec, 
         			(Mh_data *)&pmod_head_c200h)) != SUCCESS ) {
										 
		/// ｴﾗｰの時は、既にﾃﾞｰﾀ･ﾓｼﾞｭｰﾙがあるので、リンクを行なう
		ec = _os_link(&pmname, &pmod_head_c200h, &pmod_exec, &type_lang, &attr_rev);
		if( ec != SUCCESS ) {
			return( NULL );
		}
		*lpmode = 1;
	} else {
		/// ﾃﾞｰﾀ･ﾓｼﾞｭｰﾙ新規作成
		*lpmode = 0;
	}
	return ( pmod_exec );
}
/********************************************************************************/
/*																				*/
/*	C200H Globalのデータモジュールをリンクする									*/
/*																				*/
/********************************************************************************/
/* XXX */
void *LinkData2CMRetBufGlobals( int *lpmode, int nsize )
{
	error_code	ec;						// OS-9ｴﾗｰｺｰﾄﾞ
  	static void *pmod_exec = NULL;				// 実行ｴﾝﾄﾘ･ｱﾄﾞﾚｽ用
    u_int16 attr_rev = mkattrevs(MA_REENT,1);		// ｱﾄﾘﾋﾞｭｰﾄ/ﾘﾋﾞｼﾞｮﾝ用
    u_int16 type_lang = mktypelang(MT_DATA,ML_ANY);	// ﾀｲﾌﾟ/言語を指定及び格納用
	char *pmname;

	ASSERT( lpmode != NULL );

	/* データモジュールを作成する */
	pmname = C200H_RETBUF_DATA_NAME;
    if ( (ec = _os_datmod(pmname,
    				nsize,
    				&attr_rev,
    				&type_lang,
         			(MP_OWNER_READ | MP_OWNER_WRITE),
         			(void **)&pmod_exec,
         			(Mh_data *)&pmod_head_cmbuf)) != SUCCESS ) {
		/// ｴﾗｰの時は、既にﾃﾞｰﾀ･ﾓｼﾞｭｰﾙがあるので、リンクを行なう
		ec = _os_link(&pmname, &pmod_head_cmbuf, &pmod_exec, &type_lang, &attr_rev);
		if( ec != SUCCESS ) {
			return( NULL );
		}
		*lpmode = 1;
	   	return ( pmod_exec );
	} else {
		/// ﾃﾞｰﾀ･ﾓｼﾞｭｰﾙ新規作成
		*lpmode = 0;
   		return ( pmod_exec );
	}
}
// 00/09/26 add naka (E)
/********************************************************************************/
/*																				*/
/*	バックライト輝度調光ユニット用データモジュールをリンクする					*/
/*																				*/
/********************************************************************************/
void* LinkDataMod_BKL_LED(void)
{
	static void *	pmod_exec = NULL;						// 実行ｴﾝﾄﾘ･ｱﾄﾞﾚｽ用
	error_code		ec;										// OS-9ｴﾗｰｺｰﾄﾞ
	u_int16			attr_rev = mkattrevs(MA_REENT,1);		// ｱﾄﾘﾋﾞｭｰﾄ/ﾘﾋﾞｼﾞｮﾝ用
	u_int16			type_lang = mktypelang(MT_DATA,ML_ANY); // ﾀｲﾌﾟ/言語を指定及び格納用
	char *			pmname = DMOD_BKL_LED_NAME;

	// [NSV851] BRIGHTER共有データモジュールのリンク方法ミスによる是正
	// ** BRIGHTERが存在しないとRUNが生成し、プロセス#0にシグナル発行していた
	ec = _os_link(&pmname, &pmod_head_bkl_led, &pmod_exec, &type_lang, &attr_rev);
	if( ec != SUCCESS ) {
		// リンクできなかったので、エラーとする
		return	NULL;
	}

	return	pmod_exec;
}
// 00/09/26 add naka (E)
/********************************************************************************/
/*																				*/
/*	バックライト輝度調光ユニット用データモジュールをリンクする					*/
/*																				*/
/********************************************************************************/
void UnLinkData2PanelRunGlobal( void )
{
	if( pmod_head1 ) {
 	  _os_unlink(pmod_head1);
 	  pmod_head1 =  NULL;
 	}
}

/********************************************************************************/
/*																				*/
/*	win commonのデータモジュールをアンリンクする								*/
/*																				*/
/********************************************************************************/
void UnLinkData2Common(void)
{
	if( pmod_head2 ) {
		_os_unlink(pmod_head2);
		pmod_head2 = NULL;
	}
}

// 00/05/13 add naka (S)
/********************************************************************************/
/*																				*/
/*	CM Globalのデータモジュールをアンリンクする									*/
/*																				*/
/********************************************************************************/
void UnLinkData2CmGlobals(void)
{
	if( pmod_head3 ) {
		_os_unlink(pmod_head3);
		pmod_head3 = NULL;
	}
}
// 00/05/13 add naka (E)
// 00/05/15 add naka (S)
/********************************************************************************/
/*																				*/
/*	SBのデータモジュールをアンリンクする									*/
/*																				*/
/********************************************************************************/
void UnLinkData2SBGlobals(void)
{
	if( pmod_head_sb ) {
   		_os_unlink(pmod_head_sb);
   		pmod_head_sb=NULL;
   }
}
/********************************************************************************/
/*																				*/
/*	SBのデータモジュールをアンリンクする									*/
/*																				*/
/********************************************************************************/
void UnLinkData2SWGlobals(void)
{
	if( pmod_head_sw ) {
		_os_unlink(pmod_head_sw);
		pmod_head_sw = NULL;
	}
}
// 00/05/15 add naka (E)
/********************************************************************************/
/*																				*/
/*	C200H Globalのデータモジュールをアンリンクする								*/
/*																				*/
/********************************************************************************/
void UnLinkData2C200HGlobals(void)
{
	if( pmod_head_c200h ) {
		_os_unlink(pmod_head_c200h);
		pmod_head_c200h = NULL;
	}
}
/********************************************************************************/
/*																				*/
/*	C200H Globalのデータモジュールをアンリンクする								*/
/*																				*/
/********************************************************************************/
void UnLinkData2CMRetBufGlobals(void)
{
	if( pmod_head_cmbuf ) {
  		_os_unlink(pmod_head_cmbuf);
  		pmod_head_cmbuf = NULL;
  	}
}
/********************************************************************************/
/*																				*/
/*	バックライト輝度調光ユニット用データモジュールをアンリンクする				*/
/*																				*/
/********************************************************************************/
void UnLinkDataMod_BKL_LED(void)
{
	if( pmod_head_bkl_led ) {
		_os_unlink(pmod_head_bkl_led);
		pmod_head_bkl_led = NULL;
	}
}

