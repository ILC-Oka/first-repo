/// データモジュール操作関数郡
///  include必要なファイル
///   PnlAlarm.h
///   PnlTrend.h
///   PnlShare.h

int					DMMakeDatMod( void );
PPANEL_SHARE_DATA	DMAccessDatMod();
void				DMTermDatMod( void* pHandle );
PPANEL_DLOG_RUN		DMLinkData2Datalog( void* pHandle, FILE* file, int* nRetCode );
PPANEL_ALARM_RUN	DMLinkData2Alarm( void* pHandle, FILE* file, int* nRetCode, WORD wRingFiles, int* nRecordSize, int nMode );

