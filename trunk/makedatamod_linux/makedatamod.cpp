/** @file
	@brief 通信プロセスメインクラス
*/

#ifdef NB_V1
#include <pthread.h>
#endif
#include "runv3commoninclude.h"
#include "ConfigData.h"
#include "CommQueue.h"
#include "SharedMemory.h"
#include "CNSPortPermit.h"
#include "SbSwExclusion.h"
#include "ErrMemory.h"
#include "sema.h"
#include "brighter.h"
#include "TagListRead.h"
#include <fcntl.h>
#include <t_buzzer.h>
/// [NSV800] 20080324 PanelGlobalのinclude競合回避
extern const int	sizeof_PANEL_RUN_GLOBAL;

/** 
	@brief データモジュール作成(共通処理)
*/
static void *getDataModPtr(char *_name, size_t size)
{
	u_int32 *mod_exec = NULL;
	mh_com  *mod_head;
	u_int16 attrev = mkattrevs(MA_REENT,1);		// ｱﾄﾘﾋﾞｭｰﾄ/ﾘﾋﾞｼﾞｮﾝ用
	u_int16 tylang = mktypelang(MT_DATA,ML_ANY);	// ﾀｲﾌﾟ/言語を指定及び格納用
	char* name = _name;

	_os_datmod(name, size, &attrev, &tylang,
				MP_WORLD_ACCESS, (void**)&mod_exec, &mod_head);
	if ( NULL != mod_exec ) memset(mod_exec, 0, size);
	return mod_exec;
}

/**
	@todo 1. 2006.09.07 [NSV670] SerialA,Bポート起動改善
	@todo 2. 2011.03.08 [NSV850] NEXトラブルシュータからの再起動対応
	@todo 3. 2011.02.15 [APT10-043] EIP/Ethernet接続時、通信エラーが発生した状態では書き込みリクエストを破棄する
	@todo 4. 2012.07.03 [APT12-013] READHOSTWがエラーとなる件に際し処理の見直し、修正
*/
int makeRun_CprocDataMod(void)
{
	char run_cproc_name[] = "RUN_CPROC";  ///< Run-Cproc Message Queue
	void *tmpPtr;
//==================================================
//NSV3 porting : variable declaration to hold CJK Priority
//==================================================
#ifdef _LINUX
	char value =0;
#endif
	FILE *fp= NULL;
#ifdef NB_V1
	int size;
	FILE *fpCjk;

	char *pfontfile;
	char *pfontarray[35] = {"8859_0608.font", "8859_0612.font", "8859_0808.font", "8859_0816.font", "8859_1632.font", "GothicNumeral_008_016.font", "GothicNumeral_016_032.font", "GothicNumeral_024_048.font",
						"GothicNumeral_032_064.font", "GothicNumeral_048_096.font", "GothicNumeral_064_128.font", "kana_0808.font", "kana_0816.font", "kana_1632.font", "kanj_1616.font", "kanj_3232.font",
						"mark_1616.font", "mark_3232.font", "procon_btc_4832.font", "procon_bts_4832.font", "procon_lcd_1616.font", "HG7S_008x014.7seg", "HG7S_012x021.7seg", "HG7S_016x027.7seg", "HG7S_020x034.7seg",
						"HG7S_024x041.7seg", "HG7S_032x054.7seg", "HG7S_048x082.7seg", "HG7S_064x108.7seg", "HG7S_080x135.7seg", "HG7S_096x161.7seg", "HG7S_112x188.7seg", "HG7S_128x216.7seg", "HG7S_160x269.7seg", "HG7S_200x336.7seg"};

#endif


	tmpPtr = getDataModPtr(MACRO_ERROR_MEMORY, sizeof(errorCode));
	if (NULL == tmpPtr){

		goto RET;
	} else {
		_os_sema_init(&(((errorCode*)tmpPtr)->sem));
		((errorCode*)tmpPtr)->dataSetFlg = false;
	}
	tmpPtr = getDataModPtr(HOST_AREA, sizeof(HOST));
	if (NULL == tmpPtr){

		goto RET;
	}
	tmpPtr = getDataModPtr(SB_UPFLAG_NAME, SB_DATA_NUM * sizeof(WORD));
	if (NULL == tmpPtr){

		goto RET;
	}
	tmpPtr = getDataModPtr(SW_UPFLAG_NAME, SW_DATA_BUF_SIZE * sizeof(WORD));
	if (NULL == tmpPtr){
		goto RET;
	}
	//=============================================================
	//[NSV3 Porting]: creating shared memory for brightness control
	//=============================================================
#ifdef _LINUX
	tmpPtr = getDataModPtr(DMOD_BKL_LED_NAME, sizeof(DMOD_BKL_LED));
#endif
			if (NULL == tmpPtr){
				goto RET;
			}
//=============================================================
//[NSV3 Porting]: creating shared memory for Buzzer control
//=============================================================
#ifdef _LINUX
	tmpPtr = getDataModPtr("SHM_BUZZER", sizeof(buz_control));
#endif
			if (NULL == tmpPtr){
				goto RET;
			}

	tmpPtr = getDataModPtr(GLOBAL_DATA, sizeof(PANEL_RUN_GLOBAL));	//[NSV3 Porting]
	if (NULL == tmpPtr){

		goto RET;
	}
	tmpPtr = getDataModPtr(SB_DATA_NAME, (INTA_SB_DATA_NUM + SB_DATA_NUM) * sizeof(WORD));
	if (NULL == tmpPtr){

		goto RET;
	}
	tmpPtr = getDataModPtr(SW_DATA_NAME, SW_DATA_BUF_SIZE * sizeof(WORD));
	if (NULL == tmpPtr){

		goto RET;
	}
//=========================================
	//[NSV3 Porting]: semaphore for buzzer
//==========================================
#ifdef _LINUX
	sem_open("BUZ_SEMA",O_CREAT,0777,0);
#endif
	tmpPtr = getDataModPtr(run_cproc_name, sizeof(CommQueueMemory));
	if (NULL == tmpPtr){

		goto RET;
	} else {
#ifdef _LINUX				//[NSV3 Porting]
		// 相互排除変数の属性をプロセス間で共有するように設定し、初期化する
		pthread_mutexattr_t m_attr;
		pthread_mutexattr_init( &m_attr );
		pthread_mutexattr_setpshared( &m_attr, PTHREAD_PROCESS_SHARED );
		pthread_mutex_init( &(((CommQueueMemory*)tmpPtr)->var.mutex), &m_attr );
		
		// 条件変数の属性をプロセス間で共有するように設定し、初期化する
		pthread_condattr_t c_attr;
		pthread_condattr_init( &c_attr );
		pthread_condattr_setpshared( &c_attr, PTHREAD_PROCESS_SHARED );
		pthread_cond_init( &(((CommQueueMemory*)tmpPtr)->var.cond), &c_attr );
#else //_LINUX
		_os_sema_init(&(((CommQueueMemory*)tmpPtr)->sem));
#endif //_LINUX
	}
	tmpPtr = getDataModPtr(AREA_NAME, sizeof(memory_area));
	if (NULL == tmpPtr){

		goto RET;
	} else {
		_os_sema_init(&(((memory_area*)tmpPtr)->sem));
		_os_sema_init(&(((memory_area*)tmpPtr)->macroSem));
		_os_sema_init(&(((memory_area*)tmpPtr)->priReqSem));
		_os_sema_init(&(((memory_area*)tmpPtr)->stopCmdSem));
		/// 2008.02.25 [NSV800] 播戸 SB不具合:セマフォ初期化漏れ
		_os_sema_init(&(((memory_area*)tmpPtr)->userCmdSem));
		_os_sema_init(&(((memory_area*)tmpPtr)->tagCmpSem));
		// todo 2,
		_os_sema_init(&(((memory_area*)tmpPtr)->SBSWInitalFlgSem));
		// todo 3.
		_os_sema_init(&(((memory_area*)tmpPtr)->HostStatusSem));
		// todo 4. モニタ登録有無フラグ用セマフォ
		_os_sema_init(&(((memory_area*)tmpPtr)->MonitorRegisterdSem));
		_os_sema_init(&(((memory_area*)tmpPtr)->UsualMonitorRegisterdSem));
	}
	/// todo 1. [NSV670] ﾎｽﾄ登録分ﾎﾟｰﾄｾﾏﾌｫｱが必要
#ifdef _NSV600
	tmpPtr = getDataModPtr(CNS_PORT_PERMIT, sizeof(semaphore));
#else
	/// 排他あり用、シリアルA用、シリアルB用の3つのセマフォを作成
	tmpPtr = getDataModPtr(CNS_PORT_PERMIT, 3 * sizeof(semaphore));			//[NSV3 Porting]
#endif
	if (NULL == tmpPtr){
		goto RET;
	} else {
		semaphore *sem = (semaphore *)tmpPtr;
	/// todo 1. [NSV670] ﾎｽﾄ登録分ﾎﾟｰﾄｾﾏﾌｫｱが必要
#ifdef _NSV600
		_os_sema_init(sem);
#else
		/// 排他あり用、シリアルA用、シリアルB用の3つのセマフォを初期化
		for(int i = 0; i < 3; i++){					//[NSV3 Porting]
			_os_sema_init(sem+i);						//[NSV3 Porting] 
		}
#endif
	}
	tmpPtr = getDataModPtr(CNS_EV_PORT_PERMIT, sizeof(semaphore));
	if (NULL == tmpPtr){
		goto RET;
	} else {
		semaphore *ev_sem = (semaphore *)tmpPtr;
		_os_sema_init(ev_sem);
	}
	tmpPtr = getDataModPtr(SB_SEMAPHORE_NAME, sizeof(semaphore));
	if (NULL == tmpPtr){
		
		goto RET;
	} else {
		_os_sema_init((semaphore*)tmpPtr);
	}
	tmpPtr = getDataModPtr(SW_SEMAPHORE_NAME, sizeof(semaphore));
	if (NULL == tmpPtr){

		goto RET;
	} else {
		_os_sema_init((semaphore*)tmpPtr);
	}
	tmpPtr = getDataModPtr(SB_UPDATE_FLG_SEMAPHORE_NAME, sizeof(semaphore));
	if (NULL == tmpPtr){
		goto RET;
	} else {
		_os_sema_init((semaphore*)tmpPtr);
	}
	tmpPtr = getDataModPtr(SW_UPDATE_FLG_SEMAPHORE_NAME, sizeof(semaphore));
	if (NULL == tmpPtr){
		goto RET;
	} else {
		_os_sema_init((semaphore*)tmpPtr);
	}
//==================================================================================
//[NSV3 Porting] creating shared memory for RC files,conversion files and font files
//==================================================================================
#ifdef _LINUX
// shared memory creation for RC Files(Language files)
	fp = fopen("/fr0/font/RC_0.dat", "r");			//Japanese

	TRACE19(("fopen(RC_0.dat)fp:%x\n",fp));

		if(fp){
			fseek(fp, 0, SEEK_END);
#ifdef NB_V1
			size = ftell(fp);
#else
			int size = ftell(fp);
#endif
			fseek(fp, 0, SEEK_SET);

			TRACE19(("fseek size:%d\n",size));

			tmpPtr = getDataModPtr("RC_0.dat", size);
	if(NULL == tmpPtr){
		goto RET;
	}
		fread(tmpPtr, size, 1, fp);
		}
		fclose(fp);


	fp = fopen("/fr0/font/RC_1.dat", "r");		//English
	if(fp){
		fseek(fp, 0, SEEK_END);
#ifdef NB_V1
		size = ftell(fp);
#else
		int size = ftell(fp);
#endif
		fseek(fp, 0, SEEK_SET);
		tmpPtr = getDataModPtr("RC_1.dat", size);
	if(NULL == tmpPtr){
		goto RET;
	}
	fread(tmpPtr, size, 1, fp);
	}
	fclose(fp);


	fp = fopen("/fr0/font/RC_2.dat", "r");
		if(fp){
			fseek(fp, 0, SEEK_END);
#ifdef NB_V1
			size = ftell(fp);
#else
			int size = ftell(fp);
#endif
			fseek(fp, 0, SEEK_SET);
			tmpPtr = getDataModPtr("RC_2.dat", size);
	if(NULL == tmpPtr){
		goto RET;
	}
		fread(tmpPtr, size, 1, fp);
		}
		fclose(fp);


		fp = fopen("/fr0/font/RC_3.dat", "r");
		if(fp){
			fseek(fp, 0, SEEK_END);
#ifdef NB_V1
			size = ftell(fp);
#else
			int size = ftell(fp);
#endif
			fseek(fp, 0, SEEK_SET);
			tmpPtr = getDataModPtr("RC_3.dat", size);
	if(NULL == tmpPtr){
		goto RET;
	}
		fread(tmpPtr, size, 1, fp);
		}
		fclose(fp);


		fp = fopen("/fr0/font/RC_4.dat", "r");
		if(fp){
			fseek(fp, 0, SEEK_END);
#ifdef NB_V1
			size = ftell(fp);
#else
			int size = ftell(fp);
#endif
			fseek(fp, 0, SEEK_SET);
			tmpPtr = getDataModPtr("RC_4.dat", size);
	if(NULL == tmpPtr){
		goto RET;
	}
		fread(tmpPtr, size, 1, fp);
		}
		fclose(fp);


		fp = fopen("/fr0/font/RC_5.dat", "r");
		if(fp){
			fseek(fp, 0, SEEK_END);
#ifdef NB_V1
			size = ftell(fp);
#else
			int size = ftell(fp);
#endif
			fseek(fp, 0, SEEK_SET);
			tmpPtr = getDataModPtr("RC_5.dat", size);
	if(NULL == tmpPtr){
		goto RET;
	}
		fread(tmpPtr, size, 1, fp);
		}
		fclose(fp);


		fp = fopen("/fr0/font/RC_6.dat", "r");
		if(fp){
			fseek(fp, 0, SEEK_END);
#ifdef NB_V1
			size = ftell(fp);
#else
			int size = ftell(fp);
#endif
			fseek(fp, 0, SEEK_SET);
			tmpPtr = getDataModPtr("RC_6.dat", size);
	if(NULL == tmpPtr){
		goto RET;
	}
		fread(tmpPtr, size, 1, fp);
		}
		fclose(fp);


		fp = fopen("/fr0/font/RC_7.dat", "r");
		if(fp){
			fseek(fp, 0, SEEK_END);
#ifdef NB_V1
			size = ftell(fp);
#else
			int size = ftell(fp);
#endif
			fseek(fp, 0, SEEK_SET);
			tmpPtr = getDataModPtr("RC_7.dat", size);
		if(NULL == tmpPtr){
			goto RET;
		}
		fread(tmpPtr, size, 1, fp);
		}
		fclose(fp);

// [NSV3 Porting] shared memory creation for conversion Files(multibyte and widechar conversion files)
		fp = fopen("/fr0/font/ns_m_to_w.bin", "r");
		if(fp){
			fseek(fp, 0, SEEK_END);
#ifdef NB_V1
			size = ftell(fp);
#else
			int size = ftell(fp);
#endif
			fseek(fp, 0, SEEK_SET);
			tmpPtr = getDataModPtr("NS_M_TO_W.bin", size);
		if(NULL == tmpPtr){
			goto RET;
		}
		fread(tmpPtr, size, 1, fp);
		}
		fclose(fp);

		fp = fopen("/fr0/font/ns_m_to_w_ch.bin", "r");
		if(fp){
			fseek(fp, 0, SEEK_END);
#ifdef NB_V1
			size = ftell(fp);
#else
			int size = ftell(fp);
#endif
			fseek(fp, 0, SEEK_SET);
			tmpPtr = getDataModPtr("NS_M_TO_W_CH.bin", size);
		if(NULL == tmpPtr){
			goto RET;
		}
		fread(tmpPtr, size, 1, fp);
		}
		fclose(fp);

		fp = fopen("/fr0/font/ns_m_to_w_tw.bin", "r");
		if(fp){
			fseek(fp, 0, SEEK_END);
#ifdef NB_V1
			size = ftell(fp);
#else
			int size = ftell(fp);
#endif
			fseek(fp, 0, SEEK_SET);
			tmpPtr = getDataModPtr("NS_M_TO_W_TW.bin", size);
		if(NULL == tmpPtr){
			goto RET;
		}
		fread(tmpPtr, size, 1, fp);
		}
		fclose(fp);

		fp = fopen("/fr0/font/ns_w_to_m.bin", "r");
		if(fp){
			fseek(fp, 0, SEEK_END);
#ifdef NB_V1
			size = ftell(fp);
#else
			int size = ftell(fp);
#endif
			fseek(fp, 0, SEEK_SET);
			tmpPtr = getDataModPtr("NS_W_TO_M.bin", size);
		if(NULL == tmpPtr){
			goto RET;
		}
		fread(tmpPtr, size, 1, fp);
		}
		fclose(fp);

		fp = fopen("/fr0/font/ns_w_to_m_ch.bin", "r");
		if(fp){
			fseek(fp, 0, SEEK_END);
#ifdef NB_V1
			size = ftell(fp);
#else
			int size = ftell(fp);
#endif
			fseek(fp, 0, SEEK_SET);
			tmpPtr = getDataModPtr("NS_W_TO_M_CH.bin", size);
		if(NULL == tmpPtr){
			goto RET;
		}
		fread(tmpPtr, size, 1, fp);
		}
		fclose(fp);

		fp = fopen("/fr0/font/ns_w_to_m_tw.bin", "r");
		if(fp){
			fseek(fp, 0, SEEK_END);
#ifdef NB_V1
			size = ftell(fp);
#else
			int size = ftell(fp);
#endif
			fseek(fp, 0, SEEK_SET);
			tmpPtr = getDataModPtr("NS_W_TO_M_TW.bin", size);
		if(NULL == tmpPtr){
			goto RET;
		}
		fread(tmpPtr, size, 1, fp);
		}
		fclose(fp);
//==================================================
	// [NSV3 Porting]  shared memory for EXTFONT lib
//===================================================
	fp = fopen("/fr0/font/font_information", "r");
	if(fp){
		fseek(fp, 0, SEEK_END);
#ifdef NB_V1
		size = ftell(fp);
#else
		int size = ftell(fp);
#endif
		fseek(fp, 0, SEEK_SET);
		tmpPtr = getDataModPtr("font_information", size);
		if(NULL == tmpPtr){
			goto RET;
		}
		if(fread(tmpPtr, size, 1, fp));
	}
	fclose(fp);
//==========================================================================
// [NSV3 Porting]  shared memory creation of mobile font as per CJK Priority
//==========================================================================
	system("grep 'CJKPriority' /fr0/etc/System.ini | awk -F= '{print $2}' | sed 's/\r//g' > /fr0/.cjk");
#ifdef NB_V1
	fpCjk = fopen("/fr0/.cjk","r");
#else
	FILE *fpCjk = fopen("/fr0/.cjk","r");
#endif
	value=fgetc(fpCjk);
	fclose(fpCjk);
	remove("/fr0/.cjk"); //[NSV3 Porting] Removing as it is a temporary file to know the CJK Priority
	switch(atol(&value))
	{
	case 1:
		fp = fopen("/fr0/font/MbGothic_GBJ", "r");
		break;
	case 2:
		fp = fopen("/fr0/font/MbGothic_BGJ", "r");
		break;
	case 0:
	default:
		fp = fopen("/fr0/font/MbGothic_JGB", "r");
	}
	if(fp){
		fseek(fp, 0, SEEK_END);
#ifdef NB_V1
		size = ftell(fp);
#else
		int size = ftell(fp);
#endif
		fseek(fp, 0, SEEK_SET);
		tmpPtr = getDataModPtr("MbGothic", size);
		if(fread(tmpPtr, size, 1, fp) <= 0){
			printf("\nERROR: in loading MbGothic_JGB");
		}
	}
	fclose(fp);

#ifdef NB_V1
	pfontfile = (char*)malloc(20);
#else
	char *pfontfile = (char*)malloc(20);
	char *pfontarray[35] = {"8859_0608.font", "8859_0612.font", "8859_0808.font", "8859_0816.font", "8859_1632.font", "GothicNumeral_008_016.font", "GothicNumeral_016_032.font", "GothicNumeral_024_048.font",
						"GothicNumeral_032_064.font", "GothicNumeral_048_096.font", "GothicNumeral_064_128.font", "kana_0808.font", "kana_0816.font", "kana_1632.font", "kanj_1616.font", "kanj_3232.font",
						"mark_1616.font", "mark_3232.font", "procon_btc_4832.font", "procon_bts_4832.font", "procon_lcd_1616.font", "HG7S_008x014.7seg", "HG7S_012x021.7seg", "HG7S_016x027.7seg", "HG7S_020x034.7seg",
						"HG7S_024x041.7seg", "HG7S_032x054.7seg", "HG7S_048x082.7seg", "HG7S_064x108.7seg", "HG7S_080x135.7seg", "HG7S_096x161.7seg", "HG7S_112x188.7seg", "HG7S_128x216.7seg", "HG7S_160x269.7seg", "HG7S_200x336.7seg"};
#endif
	for (int i=0; i< 35; i++) {
		sprintf(pfontfile, "/fr0/font/%d", i);
#ifdef NB_V1
		fp = fopen(pfontfile, "r");
#else
		FILE *fp = fopen(pfontfile, "r");
#endif
			if(fp){
				fseek(fp, 0, SEEK_END);
#ifdef NB_V1
				size = ftell(fp);
#else
				int size = ftell(fp);
#endif
				fseek(fp, 0, SEEK_SET);
				tmpPtr = getDataModPtr(pfontarray[i], size);
				if(fread(tmpPtr, size, 1, fp) <= 0){
					printf("\nERROR: in loading %s\n", pfontarray[i]);
				}
			}
			fclose(fp);
	}
	if(pfontfile){
		free(pfontfile);
	}
#endif /* _LINUX */
	return 0;
RET:
	return -1;
}


/*
 *	[NSV3 Porting] ---
 */

/**
* This function checks whether the specified file is in / fr1, / fr2, and returns it with the existing path added. \ n
 *
* @ return char * (file name with FROM path appended)
 * @see
 * @note
*/
static char *FromPathCheck(const char *fname)
{
	char*	szFullPath;
	szFullPath = (char *)malloc(256*sizeof(char) );
	sprintf(szFullPath,"/fr1/%s",fname);

	if (access(szFullPath, 00) != 0) {
		sprintf(szFullPath,"/fr2/%s",fname);
	}
	return (szFullPath);
}

/**
* Function to create a data module. \ n
 * @param	NONE \n
* @return int (= 1: creation succeeded / = 0: no setting / = - 1: reading failed / = - 2: data module creation failure)
* @ note 2006.09.11 [NSV 670] Screen switching High-speed data storage module holds data log and alarm information
* @ note 2010.10.16 [NSV 850] NEX trouble shooter support
 */
int DMMakeDatMod( void )
{
FILE * file = NULL; // file pointer
char txtbuf [256] = {0}; // file path
error_code ec = 0; // OS-9 error code
void * pmod_exec = NULL; // for execution entry address
Mh_com pmod_head = NULL; // for module header
u_int16 attr_rev = mkattrevs (MA_REENT, 1); // for attribute / revision
u_int16 type_lang = mktypelang (MT_DATA, ML_ANY); // for specifying and storing type / language
char * pmname = PANEL_DLOG_RUN_DATA_NAME; // Data module name for data log
BOOL bUseDlog = FALSE; // use of data log
BOOL bUseAlarm = FALSE; // use of alarm
BOOL bUseOpelog = FALSE; // whether or not operation log is used
BOOL bUseNexTS = FALSE; // NEX Troubleshooter availability

	PANEL_DLOG			Dlog			= { 0 };
	PPANEL_SHARE_DATA	pData			= NULL;
	PPANEL_DLOG_RUN		pDlog			= NULL;
/* Check the existence of the data log setting file */
	sprintf( txtbuf, "%s", FromPathCheck( MAKE_TREND_PATH_FNAME ) );
	file = fopen( txtbuf, "rb" );
	//file = fopen( txtbuf, _T("rb") );
	if( file ){
		bUseDlog = TRUE;

		fclose( file );
		file = NULL;
	}

/* Check alarm setting file presence */
	sprintf( txtbuf, "%s", FromPathCheck( MAKE_ALARM_PATH_FNAME ) );
	file = fopen( txtbuf, "rb" );
	//file = fopen( txtbuf, _T("rb") );
	if( file ){
		bUseAlarm = TRUE;

		fclose( file );
		file = NULL;
	}
/* [NSV 720] Examine presence / absence of user operation log setting file */
	sprintf( txtbuf, "%s", FromPathCheck( MAKE_USEROPELOG_PATH_FNAME ) );
	file = fopen( txtbuf, "rb" );
	//file = fopen( txtbuf, _T("rb") );
	if( file ){
		bUseOpelog = TRUE;

		fclose( file );
		file = NULL;
	}

/* todo 2. Check for the presence of TbShoot.cfg */
	strcpy( txtbuf, TBSHOOT_CFG_FILE );
	file = fopen( txtbuf, "rb" );
//	file = fopen( txtbuf, _T("rb") );
	if( file ){
		bUseNexTS = TRUE;

		fclose( file );
		file = NULL;
	}

/* Create data module if there is data log / alarm setting */
	if( bUseDlog || bUseAlarm || bUseOpelog || bUseNexTS ){
		if( ( ec = _os_datmod( pmname,
								sizeof( PANEL_SHARE_DATA ),
								&attr_rev,
    							&type_lang,
         						( MP_OWNER_READ | MP_OWNER_WRITE ),
         						( void** )&pmod_exec,
         						( Mh_data* )&pmod_head ) ) != SUCCESS ){

			return -2;
		}

/* Initialize the created data module */
		pData = ( PPANEL_SHARE_DATA )pmod_exec;
		memset( pData, 0, sizeof( PANEL_SHARE_DATA ) );
		pData->pmod_head = pmod_head;
	}
	return 1;
}


/**
* This function deletes the data log data module. \ n
 * @param	NONE\n
 * @return	NONE \n
* @ notice 2006.05.26 [NSV 660] Implement the SPU compatibility implemented by NSV 6.260E as hidden.
 */
void DMTermDatMod( void* pHandle )
{
	PPANEL_SHARE_DATA		pShareData	= NULL;
	PPANEL_RUN_GLOBAL		pprgGlobal	= NULL;
	PPANEL_DLOG_SPU_DATA	pSpuData	= NULL;

	pprgGlobal = ( ( PPANEL_USER_DLL )pHandle )->getprgGlobal();
	pShareData = ( PPANEL_SHARE_DATA )pprgGlobal->getShareData();
	if( !pShareData ){
		return;
	}

#ifdef DATA_MOD_ALARM
/// [NSV6651] Change alarm shared memory to VRAMâ‡’ data module
	if( pShareData->pmod_head_alarm ){
		_os_unlink( pShareData->pmod_head_alarm );
		pShareData->pmod_head_alarm = NULL;
	}
#endif

	if( pShareData->pmod_head ){
		if( pShareData->pDlog ){
/// [NSV626B] SPU support: Release SPU collection information
			if( pShareData->pDlog->bSpuFlag ){
				pSpuData = ( PPANEL_DLOG_SPU_DATA )&pShareData->pDlog->stSpuData;
				if( pSpuData && pSpuData->pData ){
					free( pSpuData->pData );
					pSpuData->pData = NULL;
				}
			}

			if( pShareData->lVramSize[SHARE_TYPE_DLOG] > 0 ){
				_os_srtmem( pShareData->lVramSize[SHARE_TYPE_DLOG], pShareData->pDlog );
				pShareData->pDlog						= NULL;
				pShareData->lVramSize[SHARE_TYPE_DLOG]	= 0;
			}
		}

#ifndef DATA_MOD_ALARM
		if( pShareData->pAlarm ){
			if( pShareData->lVramSize[SHARE_TYPE_ALARM] > 0 ){
				_os_srtmem( pShareData->lVramSize[SHARE_TYPE_ALARM], pShareData->pAlarm );
				pShareData->pAlarm						= NULL;
				pShareData->lVramSize[SHARE_TYPE_ALARM]	= 0;
			}
		}
#endif

pShareData-> nInActive = 0; // end request

		_os_unlink( pShareData->pmod_head );
#ifndef DATA_MOD_ALARM
// As a result of alarm information being converted to a data module, it may still be in the link and should not be deleted.
pShareData -> pmod_head = NULL; /// NSJ will stop here! ! !
#endif
		pprgGlobal->setShareData( NULL );
	}
}


int TagListDatMod(void)
{
	// [NSV800] CB/160 クラスコンストラクタによりConfigData関連のデータモジュールを生成
	ConfigData		cfg;

	CTagListRead tagList;
	tagList.LoadTagList();

	return 0;
}
















