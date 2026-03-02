/************************************************************************/
/* @ file: CFfuncs_dummy.cpp											*/
/* @ brief: Ported file for memory card and USB storage functionality	*/
/* @ created on: 2018.08.08												*/
/* @ created by: Agiliad Technologies									*/
/************************************************************************/
#include "runv3commoninclude.h"
#include "CFfuncs.h"
#include <sys/stat.h>

extern "C" bool isSdDetected( void );
extern "C" int isSdProtected( void );
#ifdef DMALLOC
#include "dmalloc.h"
#endif
#include <sys/mount.h>
#include <sys/stat.h>
#include <unistd.h>
#include <errno.h>
error_code	CF_PullState(void)
{

#ifdef NB_V1//暫定対応:USB用にフォルダ名変更、物理的書き込み不可ロックはないので最後は0を返す
	struct stat st;
	if(access("/dev/sda1",F_OK)){
		 return CF_PULLSTATE_NOCF;
	}
	else if(access("/run/media/sda1",F_OK)){
		return CF_PULLSTATE_NOUSE;
	}
	return 0;
#else
	struct stat st;
	if(access("/dev/mmcblk0",F_OK)){
		 return CF_PULLSTATE_NOCF;
	}
	else if(access("/run/media/mmcblk0p1",F_OK)){
		return CF_PULLSTATE_NOUSE;
	}
	return isSdProtected();
#endif//NB_V1:暫定対応

}

error_code	CF_PowerOff(void)
{
//	return umount("/run/media/mmcblk0p1");
	int ret1,ret2,ret3;
	ret1 = umount("/at0");
	ret2 = umount("/h0");
	if(ret1 == 0)
		remove("/at0");
	if(ret2 == 0)
		remove("/h0");

	if(access("/at0",F_OK) == 0)
		return -1;
	if(access("/h0",F_OK) == 0)
		return -1;

#ifdef NB_V1//暫定対応:USB用
	if(umount("/run/media/sda1"))
		return -1;
	remove("/run/media/sda1");
	return 0;
#else
	if(umount("/run/media/mmcblk0p1"))
		return -1;
	remove("/run/media/mmcblk0p1");
	return 0;
#endif//NB_V1:暫定対応		

//	error_code err_no = umount("/run/media/mmcblk0p1");
//	printf("mmcblk0p1\tnCFRet: %d\n",err_no);
//	 if(err_no==0){
//	 //[NSV3 Porting] unmounting /at0(as it is binded to /mmcblk0p1) and then removing it
//		 err_no = umount("/at0");
////		 printf("at0\tnCFRet: %d\n",err_no);
//		 if(err_no)
//			 return err_no;
//		 remove("/at0");
//		 err_no = umount("/h0");
////		 printf("h0\tnCFRet: %d\n",err_no);
//		 if(err_no)
//			 return err_no;
//		 remove("/h0");
//		 remove("/run/media/mmcblk0p1");
//	 }
//	 return err_no;
}

FILE	*CF_open(char *filePath, char *mode)
{
//========================================================================================
//[NSV3 Porting]  when memory card is in write protected mode : Do not open at0
//==========================================================================================
#ifndef NB_V1//暫定対応：USBに物理的ロックはないため不要
#ifdef _LINUX
	if (strstr(filePath,"/at0") >= 0){
		if(CF_PullState() == 1 && (strstr(mode,"w") || strstr(mode,"a")))
			return NULL;
	}
#endif
#endif /* NB_V1(暫定対応) */
	
	FILE *fp = NULL;
	fp = fopen(filePath, mode);
	return fp;
}

error_code	CF_delete(char *, u_int32)
{
	return SUCCESS;
}

int	 CF_close(FILE *fp, char *filePath, char *)
{
	fclose(fp);
	struct stat	fileStat;
	stat(filePath,&fileStat);

	if(fileStat.st_size == 0)		//[NSV3 Porting] Error if file created is of 0 size
		return -1;
	else
	return 0;
}

error_code	CF_makdir(char * path, u_int32, u_int32)
{

#ifdef NB_V1//暫定対応:USB用に不要なものを削除
	error_code nCFState = CF_PullState();
	if(nCFState == CF_PULLSTATE_NOCF)
	{
		return -1;
	}
#else
	CHAR		sbuf_dmy[1024];
	error_code nCFState = CF_PullState();
	struct stat st = {0};
//==========================================================================================
//[NSV3 Porting]  when memory card is in write protected mode and not mounted : Do not write
//==========================================================================================
	if(nCFState == CF_PULLSTATE_NOCF || nCFState == 1)
	{
		return -1;
	}
#endif//NB_V1:暫定対応

	int ret = mkdir(path,0700);
	if(ret == -1){
		printf("---------error_no: %x",errno);
		return -1;
	}

	return SUCCESS;
}

