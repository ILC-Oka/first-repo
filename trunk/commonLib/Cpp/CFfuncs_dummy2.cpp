/************************************************************************/
/* @ file: CFfuncs_dummy.cpp											*/
/* @ brief: Ported file for memory card and USB storage functionality	*/
/* @ created on: 2018.08.08												*/
/* @ created by: Agiliad Technologies									*/
/************************************************************************/

#include "runv3commoninclude.h"
#include "CFfuncs.h"
#include <sys/stat.h>

#ifdef DMALLOC
#include "dmalloc.h"
#endif
#include <sys/mount.h>
#include <sys/stat.h>
#include <unistd.h>

//[NSV3 Porting] : code to detect USB storage
#ifdef _LINUX
int IsUSBDestination(char* str){
	char value[10] = {0};

#ifdef NB_V1//暫定対応
	return 0;
#else
//============================================
// [NSV3 Porting] : 581,624 read ptsettings from r0 instead of fr0
//============================================
#ifndef _LINUX
	PNLGetPrivateProfileString(str, "SaveDataDestination", "0", value, 10, "/fr0/etc/ptsetting.ini");	
#else
	PNLGetPrivateProfileString(str, "SaveDataDestination", "0", value, 10, "/r0/etc/ptsetting.ini");
#endif/*_LINUX*/
	return atol(value);
#endif//NB_V1:暫定対応

}
#endif
