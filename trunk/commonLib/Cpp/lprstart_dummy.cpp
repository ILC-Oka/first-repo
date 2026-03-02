/************************************************************/
/* @ file: lprstart_dummy.cpp								*/
/* @ brief: Ported file for screen capture functionality	*/
/* @ created on: 2018.08.08									*/
/* @ created by: Agiliad Technologies						*/
/************************************************************/
// ============================================================================
// [NSV3 Porting]	Date: 2019.07.18	Ver 02.01	Agiliad Technologies
// ============================================================================
#include "runv3commoninclude.h"
#include "lprstart.h"
#include <sys/stat.h>
#include <sys/types.h>
#include <errno.h>
#include "CFfuncs.h"
//===========================================
// [NSV3 Porting] <For 0 size capture image>
//===========================================
#ifdef _LINUX
#include <sys/statvfs.h>
#endif/*_LINUX*/
#include <Imlib2.h>
#ifdef DMALLOC
#include "dmalloc.h"
#endif

extern int IsUSBDestination(char* str);

int screen_cap_mng_filesize(char*);
int screen_cap_fname_mng(char*);
void screen_cap_update_mng(int,char*);
//====================================================
// [NSV3 Porting] PATHS for saving captured images
//====================================================
#define ROOT_PATHNAME			"/at0/log/"
#define CAPTURE_PATHNAME		"/at0/log/capture/"
#define ROOT_PATHNAME_USB 		"/uat0/log/"
#define CAPTURE_PATHNAME_USB 	"/uat0/log/capture/"

//[NSV3 Porting] For accessing LPRSTATUS structure
LPRSTATUS g_lpr;


int checkLPR_BSY (LPRSTATUS *status)
{
	status->busy_PrintOut = g_lpr.busy_PrintOut;
	status->error_Printer = g_lpr.error_Printer;
	return 0;
}

int startLPR_TSK (LPRSTFLGS PRTflags, GFX_DEV_ID gfxdev)		//[NSV3 Porting]: Screen Capture (creating bmp file)
{
	if (PRTflags.start_HardCopy == LPR_START_UP && PRTflags.sw_Copy2File == LPR_SW_FILE)
	{
		using xw::xscreenshot;
		using xw::Display;

		Display &display = Display::GetDefault();
		xscreenshot* screenshot = display.GetScreenCapture();

//=======================================================
// [NSV3 Porting]	Must remove if not applicable : TBD
//=======================================================
#if 0
#ifdef _LINUX
		#pragma pack (1)
		typedef struct BITMAPFILEHEADER
		{
			unsigned short    bfType;
			unsigned int    bfSize;
			unsigned short    bfReserved1;
			unsigned short    bfReserved2;
			unsigned int   bfOffBits;
		};

		typedef struct BITMAPINFOHEADER
		{
			unsigned int  biSize;
			unsigned int   biWidth;
			unsigned int   biHeight;
			unsigned short   biPlanes;
			unsigned short   biBitCount;
			unsigned int  biCompression;
			unsigned int  biSizeImage;
			unsigned int   biXPelsPerMeter;
			unsigned int   biYPelsPerMeter;
			unsigned int  biClrUsed;
			unsigned int  biClrImportant;
		};

		BITMAPFILEHEADER bmpFileHeader;
		BITMAPINFOHEADER bmpInfoHeader;

		memset(&bmpFileHeader, 0, sizeof(BITMAPFILEHEADER));
		memset(&bmpInfoHeader, 0, sizeof(BITMAPINFOHEADER));

		bmpFileHeader.bfType = 0x4D42;
		bmpFileHeader.bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER);
		bmpFileHeader.bfReserved1 = 0;
		bmpFileHeader.bfReserved2 = 0;

		int biBitCount = 32;
		int dwBmpSize = ((screenshot->width * biBitCount + 31) / 32) * 4 * screenshot->height;

		bmpFileHeader.bfSize = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) +  dwBmpSize;

		bmpInfoHeader.biSize = sizeof(BITMAPINFOHEADER);
		bmpInfoHeader.biWidth = screenshot->width;
		bmpInfoHeader.biHeight = screenshot->height;
		bmpInfoHeader.biPlanes = 1;
		bmpInfoHeader.biBitCount = biBitCount;
		bmpInfoHeader.biSizeImage = 0;
		bmpInfoHeader.biCompression = 0;
		bmpInfoHeader.biXPelsPerMeter = 0;
		bmpInfoHeader.biYPelsPerMeter = 0;
		bmpInfoHeader.biClrUsed = 0;
		bmpInfoHeader.biClrImportant = 0;

		// NSV3 Porting: For card memory full in capture image
		const char file_pathname[]="/at0/log/capture";
		unsigned long int size;
		struct statvfs ptr;
		int ret=statvfs(file_pathname,&ptr);
		size=(ptr.f_bavail * ptr.f_frsize)/(1024*1024);
		if(size<=1)//screen capture requires atleast 2 MB memory
			{return 1;}

		char scFilePATH[60];
		int cnt = -1;
		struct stat stat;
		system("mkdir -p /at0/log/capture");
		cnt = screen_cap_fname_mng();
		sprintf(scFilePATH, "/at0/log/capture/screen_cap_%0.3d.bmp",cnt);
		FILE *fp = fopen(scFilePATH,"wb");

		if(fp == NULL){
			printf("\nERROR: Unable to capture screen\n");
			free(screenshot);
			return 0;
		}


		fwrite(&bmpFileHeader, sizeof(bmpFileHeader), 1, fp);
		fwrite(&bmpInfoHeader, sizeof(bmpInfoHeader), 1, fp);
		fwrite(screenshot->data, dwBmpSize, 1, fp);
		fflush(fp);
		fclose(fp);
		free(screenshot);
		screen_cap_update_mng(cnt);
#endif /* _LINUX */
#endif
		char 				file_pathname[40];
		char 				path[60];
		char 				scFilePATH[60];
		int 				ret=0;
		int 				cnt = -1;
		struct stat 		stat;
		unsigned long int 	size;
		struct statvfs 		ptr;
		
		//[NSV3 Porting] make busy
		g_lpr.busy_PrintOut = 1;
		if(IsUSBDestination("ScreenCapture")){
			if(!access("/uat0/",F_OK)){
				strcpy(file_pathname,CAPTURE_PATHNAME_USB);
				strcpy(scFilePATH,CAPTURE_PATHNAME_USB);
				if(access(CAPTURE_PATHNAME_USB,F_OK)){
					if(access(ROOT_PATHNAME_USB,F_OK)){
						if(mkdir(ROOT_PATHNAME_USB, 0700) == -1){
							//[NSV3 Porting] no error
							g_lpr.error_Printer = 1;
							return 0;
						}
					}
					if(mkdir(CAPTURE_PATHNAME_USB, 0700) == -1){
						//[NSV3 Porting] no error
						g_lpr.error_Printer = 1;	
						return 0;
					}
				}
			}
			else{
				//[NSV3 Porting] no error
				g_lpr.error_Printer = 1;
				return 0;
			}
		}else{
			strcpy(file_pathname,CAPTURE_PATHNAME);
			strcpy(scFilePATH,CAPTURE_PATHNAME);
//==================================================			
// [NSv3 Porting] Write Protected
//==================================================			
#ifdef _LINUX
			if(CF_PullState() == 1)
			{
				g_lpr.busy_PrintOut = 0;
				g_lpr.error_Printer = 1;
				return 0;
			}			
#endif/*_LINUX*/			
			if(access(CAPTURE_PATHNAME,F_OK)){
				if(access(ROOT_PATHNAME,F_OK)){
					if(CF_makdir(ROOT_PATHNAME, 0, 0) == -1){
						//[NSV3 Porting] no error
						g_lpr.error_Printer = 1;
						return 0;
					}
				}
				if(CF_makdir(CAPTURE_PATHNAME, 0, 0) == -1){
					//[NSV3 Porting] no error
					g_lpr.error_Printer = 1;
					return 0;
				}
			}
		}
//===========================================
// [NSV3 Porting] <For 0 size capture image>
//===========================================
#ifdef _LINUX
		ret=statvfs(file_pathname,&ptr);
		size=(ptr.f_bavail * ptr.f_frsize)/(1024*1024);
		if(size<=1)//screen capture requires atleast 2 MB memory
		{
			g_lpr.error_Printer = 1;
			return 0;
		}
#endif/*_LINUX*/
		cnt = screen_cap_fname_mng(file_pathname);

		sprintf(path, "screen_cap_%0.3d.bmp",cnt);
		strcat(scFilePATH,path);
		Imlib_Image xImage = imlib_create_image_using_data(screenshot->width,screenshot->height,(unsigned int*)screenshot->data);
		imlib_context_set_image(xImage);
		imlib_image_set_format("bmp");
		imlib_save_image(scFilePATH);
		imlib_free_image();
		free(screenshot->data);
		free(screenshot);
		screen_cap_update_mng(cnt,file_pathname);
		//[NSV3 Porting] no error
		g_lpr.error_Printer = 0;
	} else{
		//[NSV3 Porting] not busy
		g_lpr.busy_PrintOut = 0;
	}
	return 0;
}

int screen_cap_fname_mng(char path[])
{
	char buff[19],file_path[40];
	int fileSize = -1;
	strcpy(file_path,path);
	strcat(file_path,"screen_cap_.mng");
	FILE *fp = fopen(file_path, "r");
	if(fp == NULL){
		return 1;
	}
	fileSize = screen_cap_mng_filesize(file_path);
	if(fileSize == 0){
//====================================================
// [NSV3 Porting] Closing file while capturing
//====================================================	
		fflush(fp);
		fclose(fp);
		return 1;
	}
	else{
		fseek(fp, -20, SEEK_END);
		fread(buff, sizeof(char), 18, fp );
		buff[18] = '\0';
		char cnt[3];
		cnt[0] = buff[11];
		cnt[1] = buff[12];
		cnt[2] = buff[13];
		int number = atoi(cnt);
		if(number == 999){
			fflush(fp);
			fclose(fp);
			fp = fopen(file_path, "w");
			number = 0;
		}
		fflush(fp);
		fclose(fp);
		return (number + 1) ;
	}
}

int screen_cap_mng_filesize(char path[])
{
	struct stat sbuf;
	int iRet = stat(path, &sbuf);
	return sbuf.st_size;
}

void screen_cap_update_mng(int cnt,char path[])
{
	char scFilePATH[20],file_path[40];
	strcpy(file_path,path);
	sprintf(scFilePATH, "screen_cap_%0.3d.bmp",cnt);
	strcat(file_path,"screen_cap_.mng");
	FILE *fp = fopen(file_path, "a+");
	if(fp == NULL){
		printf("\nUnable to write in screen_cap_.mng\n");
		return;
	}
	fwrite(scFilePATH, 1, sizeof(scFilePATH), fp);
	fflush(fp);
	fclose(fp);
}
