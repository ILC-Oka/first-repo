#ifndef __DATAMODULE_DUMMY_H___
#define __DATAMODULE_DUMMY_H___

void* LinkData2PanelRunGlobal( int* lpmode );
void UnLinkData2PanelRunGlobal( void );
void* LinkData2Common( int* lpmode );
void UnLinkData2Common( void );
void *LinkData2CmGlobals( int *lpmode );
void UnLinkData2CmGlobals(void);
void *LinkData2SBGlobals( int *lpmode );
void UnLinkData2SBGlobals(void);
void *LinkData2SWGlobals( int *lpmode );
void UnLinkData2SWGlobals(void);
void *LinkData2C200HGlobals( int *lpmode );
void UnLinkData2C200HGlobals(void);
void *LinkData2CMRetBufGlobals( int *lpmode, int nsize );
void UnLinkData2CMRetBufGlobals(void);
void* LinkDataMod_BKL_LED(void);
#endif //__DATAMODULE_DUMMY_H___
