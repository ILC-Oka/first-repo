//----------------------------------------------------
//  Copyright (C) 2007 by OMRON Corporation
//	All Rights Reserved.
//----------------------------------------------------

#ifndef __TAGLISTUSE_H
#define __TAGLISTUSE_H

#include "TagListDataMod.h"

class CTagListUse : public CTagListDataMod
{
public:
	///ƒRƒ“ƒXƒgƒ‰ƒNƒ^Aƒƒ“ƒo[•Ï”‚ð‰Šú‰»‚·‚éB
	CTagListUse();

	///ƒfƒXƒgƒ‰ƒNƒ^Aƒƒ‚ƒŠ‚È‚Ç‚ð‰ð•ú‚·‚éB
	~CTagListUse();

	///ƒL[‚ÅTag•¶Žš—ñ‚ðŒŸõ‚·‚éB
	const char* FindTag( int nHostNo, DWORD key, int &nDataType, DWORD &dwArrayElementNum, int &type );
	const char* GetFirstTag( int nHostNo,        int &nDataType, DWORD &dwArrayElementNum, int &type );
	const char* GetNextTag(                      int &nDataType, DWORD &dwArrayElementNum, int &type );

	//ƒf[ƒ^Œ^‚ð•Ô‚·B
	int FindTagDataType( int nHostNo, DWORD key );

	///ƒ^ƒO–¼‚ðƒAƒhƒŒƒX‚É‘‚«Š·‚¦‚é
	int WriteAddress( int nHostNo, DWORD key, const unsigned char* address );

	///ƒ^ƒO–¼‚ðƒAƒhƒŒƒX‚É‘‚«Š·‚¦‚é(NEX-NJ)
	int WriteAccessKey( int nHostNo, DWORD key, const unsigned char* address );

	//ƒ^ƒODB‚ÌRevisionŠÇ—
	bool SetTagListRevision( int nHostNo, DWORD  dwRevH, DWORD  dwRevL );
	bool GetTagListRevision( int nHostNo, DWORD &dwRevH, DWORD &dwRevL );

	//ƒ^ƒO‰ðŒˆ‚ÌŠm”F
	int GetTagChangeCompleteFlg( int nHostNo, bool &bChangeFlg );
	int SetTagChangeCompleteFlg( int nHostNo, bool  bChangeFlg );

	//ƒ^ƒO‰ðŒˆ‚ÌŠm”F(•¡”‰ñ‚É•ª‚¯‚ÄPLC‚Éƒ^ƒOÆ‡‚ðs‚¤‚Æ‚«‚ÉAÆ‡OK/NG‚©‚ð•Û‘¶‚·‚éƒtƒ‰ƒO)
	int GetTagCmpErrFlg( int nHostNo, bool &bCmpErr );
	int SetTagCmpErrFlg( int nHostNo, bool  bCmpErr );

	//ƒ^ƒO”‚ÌŽæ“¾(ƒzƒXƒg‚²‚Æ)
	int	GetTagNum( int nHostNo, int &wTagNum );

	//ƒ^ƒO‰ðŒˆŠ®—¹ƒ^ƒO”‚ÌSet/Get
	int	GetTagCmpNum( int nHostNo, int &wUpdateTagNum );
	int	ResetTagCmpNum( int nHostNo );
	int	AddTagCmpNum( int nHostNo, int wAddUpdateTagNum );

	//ƒ^ƒO‰ðŒˆƒGƒ‰[ƒ^ƒO”‚ÌSet/Get
	int	GetErrorTagNum( int nHostNo, int &wErrorTagNum );
	int	AddErrorTagNum( int nHostNo, int wAddErrorTagNum );
	int	ResetErrorTagNum( int nHostNo );

	//ƒzƒXƒgXV”Ô†‚ÌSet/Get
	int	GetUpdateHostNo();
	void SetUpdateHostNo( int nHostNo );

	//ƒ^ƒOƒf[ƒ^‚ÌŽg—p§ŒÀƒI[ƒo[Šm”F
	int GetOverTagListCountFlg();

	//‰Šú‹N“®Žž‚Éƒ^ƒO‰ðŒˆ‚ªŠ®—¹‚µ‚½‚©‚ðŠm”F
	bool GetInitCompleteFlg();
	void SetInitCompleteFlg( bool InitCompleteFlg );

	//’ÊMƒGƒ‰[î•ñ‚ðSet/Get‚·‚é
	int GetSignalErrFlg( int nHostNo, bool &bSingnalErrFlg );
	int SetSignalErrFlg( int nHostNo, bool bSingnalErrFlg );

	//RUN-TrendProcŠÔ‚Ì“¯Šúî•ñ‚ðSet/Get‚·‚é
	int GetSyncStatus();
	void SetSyncStatus( int nSyncStatus );

	//PLCƒ_ƒEƒ“ƒ[ƒhƒtƒ‰ƒO‚ðSet/Get‚·‚é
	int GetOnDownloadFlg( int nHostNo, bool &bOnDownloadFlg );
	int SetOnDownloadFlg( int nHostNo, bool bOnDownloadFlg );

	//ƒ^ƒO‰ðŒˆƒRƒ}ƒ“ƒh‚ÌƒŒƒXƒ|ƒ“ƒXƒtƒ‰ƒO‚ðSet/Get‚·‚é
	int GetTagCmpResponseFlag( int nHostNo, bool &bTagCmpResponseFlg );
	int SetTagCmpResponseFlag( int nHostNo, bool bTagCmpResponseFlg );

	//IOMƒGƒŠƒAƒ^ƒO‰ðŒˆ‚ÌƒGƒ‰[ƒtƒ‰ƒO‚ðSet/Get‚·‚é
	int GetIOMTagCmpErrFlag( int nHostNo, bool &bIOMTagCmpErrFlg );
	int SetIOMTagCmpErrFlag( int nHostNo, bool bIOMTagCmpErrFlg );

public:
	//UnitTest
	bool DebugTagList();
	bool UnitTest( int nHostListNo );

private:
	///ƒL[‚ÅTag•¶Žš—ñ/Address‚ðŒŸõ‚·‚éB
	const char* FindTagOrAddress( int nHostNo, DWORD key, int nSerchMode, int &nDataType, DWORD &dwArrayElementNum, int &type );

	//ƒf[ƒ^Œ^‚ðŽæ“¾‚·‚éB
	int FindDataType( int nHostNo, DWORD key, int nSerchMode );

	///Žw’è‚µ‚½‰æ–Ê”Ô†‚ÆƒL[‚ÌTag•¶Žš—ñ‚ðAddressiƒoƒCƒiƒŠj‚Å‘‚«Š·‚¦‚éB
	int ModifyTagToAddress( int nHostNo, DWORD key, int nSerchMode , const unsigned char* address );

private:
	int		m_nSerchPos;		///< ŒŸõ‚µ‚½ƒ^ƒO‚Ì”Ô†
};

#endif
