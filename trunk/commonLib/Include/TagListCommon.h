//----------------------------------------------------
//  Copyright (C) 2007 by OMRON Corporation
//	All Rights Reserved.
//----------------------------------------------------

#ifndef __TAGLIST_COMMON_H
#define __TAGLIST_COMMON_H

#ifndef	TAGLIST_DEBUG
	#define	TAGLIST_DEBUG 0
#endif

inline void noTagPrintf(...){}
#if TAGLIST_DEBUG
	#define TAGLIST_DEBUG_PRINT		printf
#else
	#define TAGLIST_DEBUG_PRINT		noTagPrintf
#endif

#define MAX_CONTENTS_BYTE_SIZE	256		///< Tag•¶Žš—ñ‚ÌÅ‘å’·‚³iUTF-8AÅŒã‚ÌNULL•¶Žš‚ðŠÜ‚Ü‚È‚¢j
#define MIN_CONTENTS_BYTE_SIZE	8		//< Tag•¶Žš—ñ‚ÌÅ¬Byte”
#define ADDRESS_LENGTH			4		///< AddressƒoƒCƒiƒŠ‚ÌÅ‘åƒTƒCƒYiByte”j  FINS_ADDRESS_OFFSET ‚Æ“¯‚¶’l
#define ACCESSKEY_LENGTH		10		///<CIP_ACCESSKEY_SIZE‚Æ“¯‚¶’l

#define SUCCESS				0		///< –ß‚è’l: ŽÀs‚É¬Œ÷‚µ‚½
#define ERR_MEM_ALLOC		-200	///< –ß‚è’l: ƒƒ‚ƒŠ‚ÌƒAƒƒP[ƒVƒ‡ƒ“‚ÉŽ¸”s‚µ‚½
#define ERR_FILE_SEEK		-210	///< –ß‚è’l: ƒtƒ@ƒCƒ‹“Çži‘ojˆÊ’u‚ÌˆÚ“®‚ÉŽ¸”s‚µ‚½
#define ERR_FILE_READ		-212	///< –ß‚è’l: ƒtƒ@ƒCƒ‹‚©‚ç‚Ì“Ç‚ÝŽæ‚è‚ÉŽ¸”s‚µ‚½
#define ERR_FILE_NULL		-213	///< –ß‚è’l: ƒtƒ@ƒCƒ‹ƒ|ƒCƒ“ƒ^‚ÍNULL‚È‚Ì‚ÅA‘€ì‚ÉŽ¸”s‚µ‚½

//ƒ^ƒOƒŠƒXƒg”Ô†
#define SERCHMODE_KEY		0	//Key‚É‚æ‚éŒŸõ
#define SERCHMODE_POS		1	//‡Žæ“¾

#define HOST_NOTHING		-3	// –ß‚è’l:Žw’è‚³‚ê‚ÄƒzƒXƒg‚ª‘¶Ý‚µ‚È‚¢B
#define TAGTABLE_NOTHING	-2	// –ß‚è’l:”Ô†‚ÅŽw’è‚³‚ê‚½TagList‚ªƒƒ‚ƒŠ‚É‚Ü‚¾ƒ[ƒh‚³‚ê‚Ä‚¢‚È‚¢
#define KEY_NOTHING			-1	// –ß‚è’l:Žw’è‚µ‚½ƒL[‚ÌTag‚ ‚é‚¢‚ÍAddress‚Í‘¶Ý‚µ‚È‚¢
#define TYPE_TAG			0	// –ß‚è’l:Žw’è‚µ‚½ƒL[‚ÌTag‚ª‘¶Ý‚·‚é
#define TYPE_ADDRESS		1	// –ß‚è’l:Žw’è‚µ‚½ƒL[‚ÌAddress‚ª‘¶Ý‚·‚é

#define MASK_TAG			0x80000000	//ƒ^ƒOƒŠƒXƒg‚É•Û‘¶‚³‚ê‚Ä‚¢‚éî•ñ‚ðŽ¦‚·B32bit–Ú‚ª0:ƒ^ƒO–¼A1:ƒAƒhƒŒƒX
#define NMASK_TAG			0x7FFFFFFF	//MASK_TAG‚Ì”½“]

#define ERRROTAGCOMP_LOGSIZE						50	//ƒGƒ‰[‚ÌÆ‡Œ‹‰Ê‚Æ‚µ‚Ä•\Ž¦‚·‚éƒ^ƒO”

#define CIP_ARRAY_MAX_DIM	5
#define TAG_DATATYPECODE_STRING		0xD0	///<CIP_DATATYPECODE_STRING‚Æ“¯‚¶’l

//ƒ^ƒOƒŠƒXƒg‚ÌŽQÆæ
const char szTagListFile[] = "/fr1/taglist.cfg";

/**
 * ƒƒ‚ƒŠ‚ÉŠi”[‚·‚éƒf[ƒ^‚ð‚·‚×‚ÄDWORD‚ðŽg—p‚·‚é
 */
#ifndef DWORD
typedef unsigned long	DWORD;
#endif

/// TagListƒtƒ@ƒCƒ‹‚Ìƒwƒbƒ_\‘¢‘Ì‚Å‚ ‚é
struct TagListHead
{
#ifdef CPU_BIGEND
	DWORD	dwReserve1:6;			///< —\–ñ
	DWORD	dwInitComplete:1;		///< ‰Šú‹N“®‚Ìƒ^ƒO‰ðŒˆ‚ªŠ®—¹‚µ‚½‚©‚ðŠm”F‚·‚é(0:‰Šúƒ^ƒO‰ðŒˆ–¢ŽÀŽ{A1:‰Šúƒ^ƒO‰ðŒˆŠ®—¹)
	DWORD	dwOverTagListCount:1;	///< TagListÅ‘å”ƒI[ƒo[ƒtƒ‰ƒO(0FÅ‘å””ÍˆÍ“àA1: Å‘å”‚ð’´‚¦‚½)
	DWORD	dwHostNum:8;			///< ƒzƒXƒg”
	DWORD	dwVersion:16;			///< ƒtƒ@ƒCƒ‹ƒo[ƒWƒ‡ƒ“(ƒVƒXƒeƒ€ƒo[ƒWƒ‡ƒ“)
#else
	DWORD	dwVersion:16;			///< ƒtƒ@ƒCƒ‹ƒo[ƒWƒ‡ƒ“(ƒVƒXƒeƒ€ƒo[ƒWƒ‡ƒ“)
	DWORD	dwHostNum:8;			///< ƒzƒXƒg”
	DWORD	dwOverTagListCount:1;	///< TagListÅ‘å”ƒI[ƒo[ƒtƒ‰ƒO(0FÅ‘å””ÍˆÍ“àA1: Å‘å”‚ð’´‚¦‚½)
	DWORD	dwInitComplete:1;		///< ‰Šú‹N“®‚Ìƒ^ƒO‰ðŒˆ‚ªŠ®—¹‚µ‚½‚©‚ðŠm”F‚·‚é(0:‰Šúƒ^ƒO‰ðŒˆ–¢ŽÀŽ{A1:‰Šúƒ^ƒO‰ðŒˆŠ®—¹)
	DWORD	dwReserve1:6;			///< —\–ñ
#endif

	DWORD	dwTagListHeadSize;		///< TagListHead\‘¢‘Ì‚ÌƒTƒCƒY
	DWORD	dwTagListBodyHeadSize;	///< TagListBodyHead\‘¢‘Ì‚ÌƒTƒCƒY
	DWORD	dwTagListBodyItemSize;	///< TagListBodyItem\‘¢‘Ì‚ÌƒTƒCƒY
	DWORD	dwTagListBodySize;		///< Body•”‚Ì‘ž‚ÝƒTƒCƒY
	DWORD	dwUpdateHostNo;			///< ƒ^ƒODB‚ªXV‚³‚ê‚½ƒzƒXƒg”Ô† (CX-D‚Í0‚ðÝ’è)

#ifdef CPU_BIGEND
	DWORD	dwReserve2:24;			///< —\–ñ
	DWORD	dwSyncStatus:8;			///< RUN - TRendProc‚Ì“¯ŠúƒXƒe[ƒ^ƒX
#else
	DWORD	dwSyncStatus:8;			///< RUN - TRendProc‚Ì“¯ŠúƒXƒe[ƒ^ƒX
	DWORD	dwReserve2:24;			///< —\–ñ
#endif
};

/// TagListBodyHead ‚Í Body•”‚Ìƒwƒbƒ_\‘¢‘Ì‚Å‚ ‚é
struct TagListBodyHead
{
	DWORD	dwHsotNo;				///< ƒzƒXƒg”Ô†
	DWORD	dwTagListOffset;		///< TagList( TagListBodyItem + TagContent )‚Ìƒ{ƒfƒB•”‚Ìæ“ª‚©‚ç‚ÌByte”
	DWORD	dwTagListSize;			///< TagList‚ÌƒTƒCƒYiByte”jATagIndexƒe[ƒuƒ‹‚ÆTagContent‚ÌƒTƒCƒY‚Ì‡Œv
	DWORD	dwTagNum;				///< Tag‚Ì”
	DWORD	dwTagCmpNum;			///< Æ‡Š®—¹Tag” (CX-D‚Í0‚ðÝ’è)
	DWORD	dwTagCmpErrorNum;		///< Æ‡ƒGƒ‰[Tag” (CX-D‚Í0‚ðÝ’è)
	DWORD	lwRevisionHi;			///< NS–{‘Ì‚ÅŽg—p(CX-D‚Í0‚ðÝ’è)
	DWORD	lwRevisionLow;			///< NS–{‘Ì‚ÅŽg—p(CX-D‚Í0‚ðÝ’è)
#ifdef CPU_BIGEND
	DWORD	dwReserve:26;			///< —\–ñ
	DWORD	dwOnDownloadFlg:1;		///< NS–{‘Ì‚ÅŽg—p(CX-D‚Í0‚ðÝ’è)	CJ2ƒ_ƒEƒ“ƒ[ƒhƒtƒ‰ƒO
	DWORD	dwTagSingnalErr:1;		///< NS–{‘Ì‚ÅŽg—p(CX-D‚Í0‚ðÝ’è)	’ÊMƒGƒ‰[ƒtƒ‰ƒO(RUN‘¤‚Å‘‚«ž‚Þ)
	DWORD	dwTagCmpErr:1;			///< NS–{‘Ì‚ÅŽg—p(CX-D‚Í0‚ðÝ’è)	Æ‡ƒGƒ‰[ƒtƒ‰ƒO(CProc‘¤‚Å‘‚«ž‚Þ)
	DWORD	dwTagFlag:1;			///< NS–{‘Ì‚ÅŽg—p(CX-D‚Í0‚ðÝ’è)
	DWORD	dwTagCmpResponseFlag:1;	///< NS–{‘Ì‚ÅŽg—p(CX-D‚Í0‚ðÝ’è)	ƒ^ƒOÆ‡ƒRƒ}ƒ“ƒh‚Ì¬Œ÷ƒŒƒXƒ|ƒ“ƒXƒtƒ‰ƒO
	DWORD	dwIOMTagCmpErrFlag:1;	///< NS–{‘Ì‚ÅŽg—p(CX-D‚Í0‚ðÝ’è)	IOMƒGƒŠƒAƒ^ƒOÆ‡ƒRƒ}ƒ“ƒh‚ÌƒGƒ‰[ƒtƒ‰ƒO
#else
	DWORD	dwIOMTagCmpErrFlag:1;	///< NS–{‘Ì‚ÅŽg—p(CX-D‚Í0‚ðÝ’è)	IOMƒGƒŠƒAƒ^ƒOÆ‡ƒRƒ}ƒ“ƒh‚ÌƒGƒ‰[ƒtƒ‰ƒO
	DWORD	dwTagCmpResponseFlag:1;	///< NS–{‘Ì‚ÅŽg—p(CX-D‚Í0‚ðÝ’è)
	DWORD	dwTagFlag:1;			///< NS–{‘Ì‚ÅŽg—p(CX-D‚Í0‚ðÝ’è)
	DWORD	dwTagCmpErr:1;			///< NS–{‘Ì‚ÅŽg—p(CX-D‚Í0‚ðÝ’è)
	DWORD	dwTagSingnalErr:1;		///< NS–{‘Ì‚ÅŽg—p(CX-D‚Í0‚ðÝ’è)
	DWORD	dwOnDownloadFlg:1;		///< NS–{‘Ì‚ÅŽg—p(CX-D‚Í0‚ðÝ’è)
	DWORD	dwReserve:26;			///< —\–ñ
#endif
};

/// TagListBodyItem ‚Í1Œ•ª‚ÌTagî•ñ\‘¢‘Ì‚Å‚ ‚é
struct TagListBodyItem
{
	DWORD	dwKey;					///< Tag‚ðŽ¯•Ê‚·‚éƒL[
	DWORD	dwContentsOffest;		///< Contents‚Ìæ“ª
	DWORD	dwDataType;				///< ƒf[ƒ^Œ^
	DWORD	dwArrayElementNum;		///< ”z—ñ—v‘f”
	DWORD	dwArrayDim;								///< ”z—ñ‚ÌŽŸŒ³”(0,1,2,3,4,5) [NSV840]
	long	dwArrayStartElement[CIP_ARRAY_MAX_DIM];	///< ”z—ñ‚ÌŠeŽŸŒ³—v‘f”        [NSV840]
	DWORD	dwArrayElementSize[CIP_ARRAY_MAX_DIM];	///< ”z—ñ‚ÌŠeŽŸŒ³—v‘f”        [NSV840]
};

#ifdef CPU_BIGEND
///Endian•ÏŠ·—p\‘¢‘Ì
typedef union _CI
{
	unsigned char c[4];
	DWORD	 i;
} CI;

///Endian•ÏŠ·ŠÖ”
inline void TransfromEndian(DWORD* value, DWORD size)
{
	CI *v = (CI*)value;
	unsigned char c;
	for(DWORD i=0; i<size; ++i)
	{
		c=v->c[0]; v->c[0]=v->c[3]; v->c[3]=c;
		c=v->c[1]; v->c[1]=v->c[2]; v->c[2]=c;
		++v;
	}
}

#endif

#endif
