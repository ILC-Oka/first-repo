//==========================================================================
// INTAPANEL 
// Copyright(C) 1998 INTERNATIONAL LABORATORY CORPORATION 
// All Rights Reserved. 
// Created by ILC/S.Nakamura (Sep,1998) 
//--------------------------------------------------------------------------
// INTAPANEL プロジェクトファイルアクセスライブラリヘッダ  
//==========================================================================
#define __VER2_1__
//  control error informations 
extern short	_DispDbgInfo;
extern short	_FileOutDispDbgInfo;

// funcion prototypes 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __VER2_1__

long WINAPI LoadPanelProjectDataRun(_TCHAR *pszPath, _TCHAR *pszName, PROJECT_FILE **ppProjHead, int nMode);


#else	//__VER2_1__
long WINAPI LoadPanelProjectData(_TCHAR *pszPath, _TCHAR *pszName, PROJECT_FILE **ppProjHead, int nMode);
long WINAPI LoadPanelProjectDataRun(_TCHAR *pszPath, _TCHAR *pszName, PROJECT_FILE **ppProjHead, int nMode);


#endif	//__VER2_1__


#ifndef __VER2_1__




PPANEL_DATA WINAPI AllocPanelDataContents(WORD wType, unsigned short nLang, DWORD dwUserDataSize);
PPANEL_BUTTON1 WINAPI AllocPanelButton1Data(unsigned short nLang);
PPANEL_BUTTON1_USER WINAPI AllocPanelButton1UserData(unsigned short nLang, DWORD dwUserDataSize);
PPANEL_BUTTON2 WINAPI AllocPanelButton2Data(unsigned short nLang);
PPANEL_BUTTON2_USER WINAPI AllocPanelButton2UserData(unsigned short nLang, DWORD dwUserDataSize);
PPANEL_BUTTON3 WINAPI AllocPanelButton3Data(unsigned short nLang);
PPANEL_BUTTON3_USER WINAPI AllocPanelButton3UserData(unsigned short nLang, DWORD dwUserDataSize);
PPANEL_LAMP WINAPI AllocPanelLampData(unsigned short nLang);
PPANEL_LAMP_USER WINAPI AllocPanelLampUserData(unsigned short nLang, DWORD dwUserDataSize);
PPANEL_LIST WINAPI AllocPanelListData(unsigned short nLang);
PPANEL_LIST_USER WINAPI AllocPanelListUserData(unsigned short nLang, DWORD dwUserDataSize);
PPANEL_LABEL WINAPI AllocPanelLabelData(unsigned short nLang);
PPANEL_LABEL_USER WINAPI AllocPanelLabelUserData(unsigned short nLang, DWORD dwUserDataSize);
PPANEL_USER WINAPI AllocPanelUserData(DWORD dwUserDataSize);
PPANEL_BMP WINAPI AllocPanelBmpData(void);
PPANEL_BMP_USER WINAPI AllocPanelBmpUserData(DWORD dwUserDataSize);
PPANEL_NUM WINAPI AllocPanelNumData(unsigned short nLang);
PPANEL_NUM_USER WINAPI AllocPanelNumUserData(unsigned short nLang, DWORD dwUserDataSize);
PPANEL_STRING WINAPI AllocPanelStringData(unsigned short nLang);
PPANEL_STRING_USER WINAPI AllocPanelStringUserData(unsigned short nLang, DWORD dwUserDataSize);
PPANEL_DATE WINAPI AllocPanelDateData(unsigned short nLang);
PPANEL_DATE_USER WINAPI AllocPanelDateUserData(unsigned short nLang, DWORD dwUserDataSize);
PPANEL_TIME WINAPI AllocPanelTimeData(unsigned short nLang);
PPANEL_TIME_USER WINAPI AllocPanelTimeUserData(unsigned short nLang, DWORD dwUserDataSize);
PPANEL_TABLE WINAPI AllocPanelTableData(void);
PPANEL_TABLE_USER WINAPI AllocPanelTableUserData(DWORD dwUserDataSize);
PPANEL_FRAME WINAPI AllocPanelFrameData(void);
PPANEL_FRAME_USER WINAPI AllocPanelFrameUserData(DWORD dwUserDataSize);
//	T.Sota	'99.01.12	Ver.2 --->
PPANEL_LEVEL WINAPI AllocPanelLevelData(void);
PPANEL_LEVEL_USER WINAPI AllocPanelLevelUserData(DWORD dwUserDataSize);
PPANEL_METER WINAPI AllocPanelMeterData(void);
PPANEL_METER_USER WINAPI AllocPanelMeterUserData(DWORD dwUserDataSize);
PPANEL_MARK WINAPI AllocPanelMarkData(void);
PPANEL_MARK_USER WINAPI AllocPanelMarkUserData(DWORD dwUserDataSize);
PPANEL_MOVE WINAPI AllocPanelMoveData(void);
PPANEL_MOVE_USER WINAPI AllocPanelMoveUserData(DWORD dwUserDataSize);
PPANEL_SWITCH WINAPI AllocPanelSwitchData(unsigned short nLang);
PPANEL_SWITCH_USER WINAPI AllocPanelSwitchUserData(unsigned short nLang, DWORD dwUserDataSize);
PPANEL_KEY WINAPI AllocPanelKeyData(unsigned short nLang);
PPANEL_KEY_USER WINAPI AllocPanelKeyUserData(unsigned short nLang, DWORD dwUserDataSize);










PPANEL_DATA WINAPI AllocPanelDataContentsRun(WORD wType, unsigned short nLang, DWORD dwUserDataSize);
PPANEL_BUTTON1_RUN WINAPI AllocPanelButton1DataRun(unsigned short nLang);
PPANEL_BUTTON1_USER_RUN WINAPI AllocPanelButton1UserDataRun(unsigned short nLang, DWORD dwUserDataSize);
PPANEL_BUTTON2_RUN WINAPI AllocPanelButton2DataRun(unsigned short nLang);
PPANEL_BUTTON2_USER_RUN WINAPI AllocPanelButton2UserDataRun(unsigned short nLang, DWORD dwUserDataSize);
PPANEL_BUTTON3_RUN WINAPI AllocPanelButton3DataRun(unsigned short nLang);
PPANEL_BUTTON3_USER_RUN WINAPI AllocPanelButton3UserDataRun(unsigned short nLang, DWORD dwUserDataSize);
PPANEL_LAMP_RUN WINAPI AllocPanelLampDataRun(unsigned short nLang);
PPANEL_LAMP_USER_RUN WINAPI AllocPanelLampUserDataRun(unsigned short nLang, DWORD dwUserDataSize);
PPANEL_LIST_RUN WINAPI AllocPanelListDataRun(unsigned short nLang);
PPANEL_LIST_USER_RUN WINAPI AllocPanelListUserDataRun(unsigned short nLang, DWORD dwUserDataSize);
PPANEL_LABEL_RUN WINAPI AllocPanelLabelDataRun(unsigned short nLang);
PPANEL_LABEL_USER_RUN WINAPI AllocPanelLabelUserDataRun(unsigned short nLang, DWORD dwUserDataSize);
PPANEL_USER_RUN WINAPI AllocPanelUserDataRun(DWORD dwUserDataSize);
PPANEL_BMP_RUN WINAPI AllocPanelBmpDataRun(void);
PPANEL_BMP_USER_RUN WINAPI AllocPanelBmpUserDataRun(DWORD dwUserDataSize);
PPANEL_NUM_RUN WINAPI AllocPanelNumDataRun(unsigned short nLang);
PPANEL_NUM_USER_RUN WINAPI AllocPanelNumUserDataRun(unsigned short nLang, DWORD dwUserDataSize);
PPANEL_STRING_RUN WINAPI AllocPanelStringDataRun(unsigned short nLang);
PPANEL_STRING_USER_RUN WINAPI AllocPanelStringUserDataRun(unsigned short nLang, DWORD dwUserDataSize);
PPANEL_DATE_RUN WINAPI AllocPanelDateDataRun(unsigned short nLang);
PPANEL_DATE_USER_RUN WINAPI AllocPanelDateUserDataRun(unsigned short nLang, DWORD dwUserDataSize);
PPANEL_TIME_RUN WINAPI AllocPanelTimeDataRun(unsigned short nLang);
PPANEL_TIME_USER_RUN WINAPI AllocPanelTimeUserDataRun(unsigned short nLang, DWORD dwUserDataSize);
PPANEL_TABLE_RUN WINAPI AllocPanelTableDataRun(void);
PPANEL_TABLE_USER_RUN WINAPI AllocPanelTableUserDataRun(DWORD dwUserDataSize);
PPANEL_FRAME_RUN WINAPI AllocPanelFrameDataRun(void);
PPANEL_FRAME_USER_RUN WINAPI AllocPanelFrameUserDataRun(DWORD dwUserDataSize);

PPANEL_LEVEL_RUN WINAPI AllocPanelLevelDataRun(void);
PPANEL_LEVEL_USER_RUN WINAPI AllocPanelLevelUserDataRun(DWORD dwUserDataSize);
PPANEL_METER_RUN WINAPI AllocPanelMeterDataRun(void);
PPANEL_METER_USER_RUN WINAPI AllocPanelMeterUserDataRun(DWORD dwUserDataSize);
PPANEL_MARK_RUN WINAPI AllocPanelMarkDataRun(void);
PPANEL_MARK_USER_RUN WINAPI AllocPanelMarkUserDataRun(DWORD dwUserDataSize);
PPANEL_MOVE_RUN WINAPI AllocPanelMoveDataRun(void);
PPANEL_MOVE_USER_RUN WINAPI AllocPanelMoveUserDataRun(DWORD dwUserDataSize);
PPANEL_SWITCH_RUN WINAPI AllocPanelSwitchDataRun(unsigned short nLang);
PPANEL_SWITCH_USER_RUN WINAPI AllocPanelSwitchUserDataRun(unsigned short nLang, DWORD dwUserDataSize);
PPANEL_KEY_RUN WINAPI AllocPanelKeyDataRun(unsigned short nLang);
PPANEL_KEY_USER_RUN WINAPI AllocPanelKeyUserDataRun(unsigned short nLang, DWORD dwUserDataSize);


void WINAPI FreePanelProjectHeader(PROJECT_FILE *pProjHead);
void WINAPI FreePanelScreenHeader(PAGE_FILE_HEAD *pPageHead);
void WINAPI FreePanelDataArray(PPANEL_DATA *ppData);
void WINAPI FreePanelDataContents(PPANEL_DATA pData);
void WINAPI FreePanelButton1Data(PPANEL_BUTTON1 pData);
void WINAPI FreePanelButton1UserData(PPANEL_BUTTON1_USER pData);
void WINAPI FreePanelButton2Data(PPANEL_BUTTON2 pData);
void WINAPI FreePanelButton2UserData(PPANEL_BUTTON2_USER pData);
void WINAPI FreePanelButton3Data(PPANEL_BUTTON3 pData);
void WINAPI FreePanelButton3UserData(PPANEL_BUTTON3_USER pData);
void WINAPI FreePanelLampData(PPANEL_LAMP pData);
void WINAPI FreePanelLampUserData(PPANEL_LAMP_USER pData);
void WINAPI FreePanelListData(PPANEL_LIST pData);
void WINAPI FreePanelListUserData(PPANEL_LIST_USER pData);
void WINAPI FreePanelLabelData(PPANEL_LABEL pData);
void WINAPI FreePanelLabelUserData(PPANEL_LABEL_USER pData);
void WINAPI FreePanelUserData(PPANEL_USER pData);
void WINAPI FreePanelBmpData(PPANEL_BMP pData);
void WINAPI FreePanelBmpUserData(PPANEL_BMP_USER pData);
void WINAPI FreePanelNumData(PPANEL_NUM pData);
void WINAPI FreePanelNumUserData(PPANEL_NUM_USER pData);
void WINAPI FreePanelStringData(PPANEL_STRING pData);
void WINAPI FreePanelStringUserData(PPANEL_STRING_USER pData);
void WINAPI FreePanelDateData(PPANEL_DATE pData);
void WINAPI FreePanelDateUserData(PPANEL_DATE_USER pData);
void WINAPI FreePanelTimeData(PPANEL_TIME pData);
void WINAPI FreePanelTimeUserData(PPANEL_TIME_USER pData);
void WINAPI FreePanelTableData(PPANEL_TABLE pData);
void WINAPI FreePanelTableUserData(PPANEL_TABLE_USER pData);
void WINAPI FreePanelFrameData(PPANEL_FRAME pData);
void WINAPI FreePanelFrameUserData(PPANEL_FRAME_USER pData);

void WINAPI FreePanelLevelData(PPANEL_LEVEL pData);
void WINAPI FreePanelMeterData(PPANEL_METER pData);
void WINAPI FreePanelSwitchData(PPANEL_SWITCH pData);
void WINAPI FreePanelKeyData(PPANEL_KEY pData);
void WINAPI FreePanelMoveData(PPANEL_MOVE pData);
void WINAPI FreePanelMarkData(PPANEL_MARK pData);
void WINAPI FreePanelLevelUserData(PPANEL_LEVEL_USER pData);
void WINAPI FreePanelMeterUserData(PPANEL_METER_USER pData);
void WINAPI FreePanelSwitchUserData(PPANEL_SWITCH_USER pData);
void WINAPI FreePanelKeyUserData(PPANEL_KEY_USER pData);
void WINAPI FreePanelMoveUserData(PPANEL_MOVE_USER pData);
void WINAPI FreePanelMarkUserData(PPANEL_MARK_USER pData);


void WINAPI FreePanelDataArrayRun(PPANEL_DATA *ppData);
void WINAPI FreePanelDataContentsRun(PPANEL_DATA pData);
void WINAPI FreePanelButton1DataRun(PPANEL_BUTTON1_RUN pData);
void WINAPI FreePanelButton1UserDataRun(PPANEL_BUTTON1_USER_RUN pData);
void WINAPI FreePanelButton2DataRun(PPANEL_BUTTON2_RUN pData);
void WINAPI FreePanelButton2UserDataRun(PPANEL_BUTTON2_USER_RUN pData);
void WINAPI FreePanelButton3DataRun(PPANEL_BUTTON3_RUN pData);
void WINAPI FreePanelButton3UserDataRun(PPANEL_BUTTON3_USER_RUN pData);
void WINAPI FreePanelLampDataRun(PPANEL_LAMP_RUN pData);
void WINAPI FreePanelLampUserDataRun(PPANEL_LAMP_USER_RUN pData);
void WINAPI FreePanelListDataRun(PPANEL_LIST_RUN pData);
void WINAPI FreePanelListUserDataRun(PPANEL_LIST_USER_RUN pData);
void WINAPI FreePanelLabelDataRun(PPANEL_LABEL_RUN pData);
void WINAPI FreePanelLabelUserDataRun(PPANEL_LABEL_USER_RUN pData);
void WINAPI FreePanelUserDataRun(PPANEL_USER_RUN pData);
void WINAPI FreePanelBmpDataRun(PPANEL_BMP_RUN pData);
void WINAPI FreePanelBmpUserDataRun(PPANEL_BMP_USER_RUN pData);
void WINAPI FreePanelNumDataRun(PPANEL_NUM_RUN pData);
void WINAPI FreePanelNumUserDataRun(PPANEL_NUM_USER_RUN pData);
void WINAPI FreePanelStringDataRun(PPANEL_STRING_RUN pData);
void WINAPI FreePanelStringUserDataRun(PPANEL_STRING_USER_RUN pData);
void WINAPI FreePanelDateDataRun(PPANEL_DATE_RUN pData);
void WINAPI FreePanelDateUserDataRun(PPANEL_DATE_USER_RUN pData);
void WINAPI FreePanelTimeDataRun(PPANEL_TIME_RUN pData);
void WINAPI FreePanelTimeUserDataRun(PPANEL_TIME_USER_RUN pData);
void WINAPI FreePanelTableDataRun(PPANEL_TABLE_RUN pData);
void WINAPI FreePanelTableUserDataRun(PPANEL_TABLE_USER_RUN pData);
void WINAPI FreePanelFrameDataRun(PPANEL_FRAME_RUN pData);
void WINAPI FreePanelFrameUserDataRun(PPANEL_FRAME_USER_RUN pData);

void WINAPI FreePanelLevelDataRun(PPANEL_LEVEL_RUN pData);
void WINAPI FreePanelMeterDataRun(PPANEL_METER_RUN pData);
void WINAPI FreePanelSwitchDataRun(PPANEL_SWITCH_RUN pData);
void WINAPI FreePanelKeyDataRun(PPANEL_KEY_RUN pData);
void WINAPI FreePanelMoveDataRun(PPANEL_MOVE_RUN pData);
void WINAPI FreePanelMarkDataRun(PPANEL_MARK_RUN pData);
void WINAPI FreePanelLevelUserDataRun(PPANEL_LEVEL_USER_RUN pData);
void WINAPI FreePanelMeterUserDataRun(PPANEL_METER_USER_RUN pData);
void WINAPI FreePanelSwitchUserDataRun(PPANEL_SWITCH_USER_RUN pData);
void WINAPI FreePanelKeyUserDataRun(PPANEL_KEY_USER_RUN pData);
void WINAPI FreePanelMoveUserDataRun(PPANEL_MOVE_USER_RUN pData);
void WINAPI FreePanelMarkUserDataRun(PPANEL_MARK_USER_RUN pData);

PPANEL_DATA *WINAPI CopyPanelDataArrayMAX(PPANEL_DATA *ppData);
PPANEL_DATA *WINAPI CopyPanelDataArray(PPANEL_DATA *ppData);
PPANEL_DATA WINAPI CopyPanelDataContents(PPANEL_DATA pDataFrom);
PPANEL_BUTTON1 WINAPI CopyPanelButton1Data(PPANEL_BUTTON1 pData);
PPANEL_BUTTON1_USER WINAPI CopyPanelButton1UserData(PPANEL_BUTTON1_USER pData);
PPANEL_BUTTON2 WINAPI CopyPanelButton2Data(PPANEL_BUTTON2 pData);
PPANEL_BUTTON2_USER WINAPI CopyPanelButton2UserData(PPANEL_BUTTON2_USER pData);
PPANEL_BUTTON3 WINAPI CopyPanelButton3Data(PPANEL_BUTTON3 pData);
PPANEL_BUTTON3_USER WINAPI CopyPanelButton3UserData(PPANEL_BUTTON3_USER pData);
PPANEL_LAMP WINAPI CopyPanelLampData(PPANEL_LAMP pData);
PPANEL_LAMP_USER WINAPI CopyPanelLampUserData(PPANEL_LAMP_USER pData);
PPANEL_LIST WINAPI CopyPanelListData(PPANEL_LIST pData);
PPANEL_LIST_USER WINAPI CopyPanelListUserData(PPANEL_LIST_USER pData);
PPANEL_LABEL WINAPI CopyPanelLabelData(PPANEL_LABEL pData);
PPANEL_LABEL_USER WINAPI CopyPanelLabelUserData(PPANEL_LABEL_USER pData);
PPANEL_USER WINAPI CopyPanelUserData(PPANEL_USER pData);
PPANEL_BMP WINAPI CopyPanelBmpData(PPANEL_BMP pData);
PPANEL_BMP_USER WINAPI CopyPanelBmpUserData(PPANEL_BMP_USER pData);
PPANEL_NUM WINAPI CopyPanelNumData(PPANEL_NUM pData);
PPANEL_NUM_USER WINAPI CopyPanelNumUserData(PPANEL_NUM_USER pData);
PPANEL_STRING WINAPI CopyPanelStringData(PPANEL_STRING pData);
PPANEL_STRING_USER WINAPI CopyPanelStringUserData(PPANEL_STRING_USER pData);
PPANEL_DATE WINAPI CopyPanelDateData(PPANEL_DATE pData);
PPANEL_DATE_USER WINAPI CopyPanelDateUserData(PPANEL_DATE_USER pData);
PPANEL_TIME WINAPI CopyPanelTimeData(PPANEL_TIME pData);
PPANEL_TIME_USER WINAPI CopyPanelTimeUserData(PPANEL_TIME_USER pData);
PPANEL_TABLE WINAPI CopyPanelTableData(PPANEL_TABLE pData);
PPANEL_TABLE_USER WINAPI CopyPanelTableUserData(PPANEL_TABLE_USER pData);
PPANEL_FRAME WINAPI CopyPanelFrameData(PPANEL_FRAME pData);
PPANEL_FRAME_USER WINAPI CopyPanelFrameUserData(PPANEL_FRAME_USER pData);
PPANEL_LEVEL WINAPI CopyPanelLevelData(PPANEL_LEVEL pData);
PPANEL_METER WINAPI CopyPanelMeterData(PPANEL_METER pData);
PPANEL_SWITCH WINAPI CopyPanelSwitchData(PPANEL_SWITCH pData);
PPANEL_KEY WINAPI CopyPanelKeyData(PPANEL_KEY pData);
PPANEL_MOVE WINAPI CopyPanelMoveData(PPANEL_MOVE pData);
PPANEL_MARK WINAPI CopyPanelMarkData(PPANEL_MARK pData);
PPANEL_LEVEL_USER WINAPI CopyPanelLevelUserData(PPANEL_LEVEL_USER pData);
PPANEL_METER_USER WINAPI CopyPanelMeterUserData(PPANEL_METER_USER pData);
PPANEL_SWITCH_USER WINAPI CopyPanelSwitchUserData(PPANEL_SWITCH_USER pData);
PPANEL_KEY_USER WINAPI CopyPanelKeyUserData(PPANEL_KEY_USER pData);
PPANEL_MOVE_USER WINAPI CopyPanelMoveUserData(PPANEL_MOVE_USER pData);
PPANEL_MARK_USER WINAPI CopyPanelMarkUserData(PPANEL_MARK_USER pData );

#else
void WINAPI FreePanelProjectHeader(PROJECT_FILE *pProjHead);
void WINAPI FreePanelScreenHeader(PAGE_FILE_HEAD *pPageHead);
#endif	//__VER2_1__

#ifdef __cplusplus
}
#endif
