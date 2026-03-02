
#include "runv3commoninclude.h"
#include "apt2api.h"
#include "Fgw/FgwProfile.h"
//#define SUCCESS 0

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#define	VERLIB_SYS_INI	"/fr0/etc/System.ini"

extern "C" LcdSize getLcdSize( void );
/****************************************************/
/* getResolution					  		    	*/
/* returns the respective characters for NS8,10,12 and 15					   			*/
/* @Parameters None									*/
/* @return 	respective characters for each VGA							*/
/* @note Date(2019.07.18) [NSV3]					*/
/****************************************************/
char getResolution(void)
{
	char res = '\0';  // Set initial value to NULL
	LcdSize size = getLcdSize();
	switch(size)
	{
	case LCD_SIZE_15_INCH:
		res = 'X';
		break;
	case LCD_SIZE_12_INCH:
		res = 'S';
		break;
	case LCD_SIZE_10_INCH:
	case LCD_SIZE_8_INCH:
	case LCD_SIZE_7_INCH:
		res = 'V';
		break;
	case LCD_SIZE_5_INCH:
		res = 'Q';
		break;
	}
	return res;
}

error_code setContrast(u_int16 step, u_int16 direction)
{
	return SUCCESS;
}

char getLCDtype(void)
{
	char lcdType = 'T';
	return lcdType;
}

char getNSJ(void)
{
	return 0;
}

char getRamAreaInfo(void)
{
	return 0;
}

char getDataAreaInfo(u_int16 type)
{
	return('1');
}

char * getVersion(char * VerInfo)
{
	FILE	*fp;
	char	cVersion[32];

	/* Open version file */
	if((fp = fopen("/fr0/sys/version","r")) == NULL){
		/* If version file can not be opened NULL return */
		return(NULL);
	}
	/* Acquire version information */
	if(fgets(cVersion,sizeof(cVersion),fp) == NULL){
		/* If it can not be acquired, close the file and return NULL */
		fclose(fp);
		return(NULL);
	}
#ifdef DEBUG
printf("getVersion cVersion = %s\n",cVersion);
#endif
	/* Copy model information to return value */
	strncpy(VerInfo,cVersion+14,strlen(cVersion)-15);
	VerInfo[strlen(cVersion)-15] = 0;
	/* File close */
	fclose(fp);
	/* Return */
	return(VerInfo);
}

char getHWver(void)
{
	return '3';
}

u_int16 getNStypeID(void)
{
	return 0;
}

/****************************************************************************/
/* Module name: getNSType */
/* Module description: It takes model information from version file and returns its pointer */
/*--------------------------------------------------------------------------*/
/* Arguments: none */
/* Return value: Pointer to model information. Returns NULL on error */
/*--------------:-----------------------------------------------------------*/
/* External variable: _APTNSTypeInformation: model information storage area */
/***************:************************************************************/
/* Code: REV: Creator: Created date: Reason */
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :		: OSK	Best: 01/02/23: Newly created */
/*-------:------:-------------:--------:------------------------------------*/
/* A	 :		: OSK	Best: 01/06/11: Version file is changed from / fr0 to / ro_fr0 */
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
char	*getNSType(char * NSTypeInfo)
{
	FILE	*fp;
	char	cType[64];
	int		i;

	/* Open version file */
	if((fp = fopen("/fr0/sys/version","r")) == NULL){	/*A*/
		/* If version file can not be opened NULL return */
		return(NULL);
	}
	/* Move to line of model information */
	for(i=0;i<6;i++){
		fgets(cType,sizeof(cType),fp);
#ifdef DEBUG
printf("getNSType cType = %s\n",cType);
#endif
		if(feof(fp)){
			break;
		}
	}
	/* Acquire model information */
	fgets(cType,sizeof(cType),fp);
	// [NSV3 Porting] adding 'C' as in NSInformation of NSV2
		cType[12] = 'C';
#ifdef DEBUG
printf("getNSType cType = %s\n",cType);
#endif
	if(feof(fp)){
		fclose(fp);
		return(NULL);
	}
	/* Copy model information to return value */
	strncpy(NSTypeInfo,cType+7,strlen(cType)-8);
	NSTypeInfo[strlen(cType)-8] = 0;
	/* File close */
	fclose(fp);
	/* Return */
	return(NSTypeInfo);
}

/****************************************************************************/
/* Module name: getLanguageType */
/* Module description: Return language pointer from version file */
/*--------------------------------------------------------------------------*/
/* Arguments: none */
/* Return value: Pointer to language information. Returns NULL on error */
/*--------------:-----------------------------------------------------------*/
/* External variable: _APTLanguageInformation: language storage area */
/***************:************************************************************/
/* Code: REV: Creator: Created date: Reason */
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :		: OSK	Best: 01/02/23: Newly created */
/*-------:------:-------------:--------:------------------------------------*/
/* A	 :		: OSK	Best: 01/06/11: Version file is changed from / fr0 to / ro_fr0 */
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
char	*getLanguageType(char * LangType)
{
	FILE	*fp;
	char	cLang[32];
	int		i;

	/* Open version file */
	if((fp = fopen("/fr0/sys/version","r")) == NULL){
		/* If version file can not be opened NULL return */
		return(NULL);
	}
	/* Move to line of language information */
	for(i=0;i<11;i++){
		fgets(cLang,sizeof(cLang),fp);
#ifdef DEBUG
printf("getLanguageType cLang = %s\n",cLang);
#endif
		if(feof(fp)){
			break;
		}
	}
	/* Acquire language information */
	fgets(cLang,sizeof(cLang),fp);
#ifdef DEBUG
printf("getLanguageType cLang = %s\n",cLang);
#endif
	if(feof(fp)){
		fclose(fp);
		return(NULL);
	}
	/* Copy language information to return value */
	strncpy(LangType,cLang+9,strlen(cLang)-10);
	LangType[strlen(cLang)-10] = 0;
	/* File close */
	fclose(fp);
	/* Return */
	return(LangType);
}
/****************************************************************************/
/*モジュール名称: getDate													*/
/*モジュール説明: ﾊﾞｰｼﾞｮﾝﾌｧｲﾙから日付情報をとってそのﾎﾟｲﾝﾀを返す			*/
/*--------------------------------------------------------------------------*/
/*引		  数: なし														*/
/*リ タ ー ン 値: 日付情報へのﾎﾟｲﾝﾀ。ｴﾗｰの時はNULLを返す					*/
/*--------------:-----------------------------------------------------------*/
/*外  部  変  数: _APTNSTypeInformation:機種情報格納ｴﾘｱ						*/
/***************:************************************************************/
/* 符号　: REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* NONE	 :		: HMI 喜多川  :03/11/10:新規作成							*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
char	*getDate(char * DateInfo)
{
	FILE	*fp;
	char	cType[64];
	int		i;

	/* ﾊﾞｰｼﾞｮﾝﾌｧｲﾙをｵｰﾌﾟﾝ */
	if((fp = fopen("/fr0/sys/version","r")) == NULL){	/*A*/
		/* ﾊﾞｰｼﾞｮﾝﾌｧｲﾙがｵｰﾌﾟﾝできなかったらNULLﾘﾀｰﾝ */
		return(NULL);
	}
	/* 日付情報の行に移動 */
	for(i=0;i<13;i++){
		fgets(cType,sizeof(cType),fp);
		if(feof(fp)){
			break;
		}
	}
	/* 日付情報を獲得 */
	fgets(cType,sizeof(cType),fp);
	if(feof(fp)){
		fclose(fp);
		return(NULL);
	}
	/* ﾘﾀｰﾝ値に日付情報をｺﾋﾟｰ */
	strncpy(DateInfo,cType+5,strlen(cType)-6);
	DateInfo[strlen(cType)-6] = '\0';
	/* ﾌｧｲﾙｸﾛｰｽﾞ */
	fclose(fp);
	/* ﾘﾀｰﾝ */
	return(DateInfo);
}
#ifdef __cplusplus
extern "C" {
#endif
int16 getLanguageNumber_ini(int32 *nLang){
 int  num;
 char str[50];

 if ( access(VERLIB_SYS_INI,0) ){
//  / File does not exist /
  return -1;
 }
 FgwProfile_getString( "Language","LangNum","0",str,sizeof(str),VERLIB_SYS_INI );
 *nLang = atoi( str );
 return 0;
}

char getLCDCOLtype(void)
{
 char lcdType = 'C';
 return lcdType;
}
#ifdef __cplusplus
}
#endif