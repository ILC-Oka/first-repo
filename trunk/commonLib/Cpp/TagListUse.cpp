//----------------------------------------------------
//  Copyright (C) 2007 by OMRON Corporation
//	All Rights Reserved.
//----------------------------------------------------

/// TagListUse.cpp: このファイルにはCTagListUseを実装している。
/**
 * @file TagListUse.cpp
 * 作者： 劉 AIMNEXT \n
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>	
#include "TagListUse.h"
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

CTagListUse::CTagListUse()
{
	m_nSerchPos = 0;
	m_pContents = (char*)m_pTagList;
}

CTagListUse::~CTagListUse()
{
}

/**
	@brief TagList‚©‚çƒ^ƒO/ƒAƒhƒŒƒX‚ðŒŸõ‚·‚éB
	@param nHostNo [in]
	@param key [in]
	@param nDataType [out]
	@param dwArrayElementNum [out]
	@param type [out]
	@return pTag ƒ^ƒO–¼/ƒAƒhƒŒƒX
*/
const char* CTagListUse::FindTag( int nHostNo, DWORD key, int &nDataType, DWORD &dwArrayElementNum, int &type )
{
	TagSema	sem(tagListsem);

	if ( m_pTagList == NULL ){
		type = TAGTABLE_NOTHING;
		return NULL;
	}

	return FindTagOrAddress( nHostNo, key, SERCHMODE_KEY, nDataType, dwArrayElementNum, type );
}

/**
	@brief TagList‚©‚çƒ^ƒO/ƒAƒhƒŒƒX‚ð‡ŽŸŽæ“¾‚·‚éB
	@param key [in]
	@param nDataType [out]
	@param dwArrayElementNum [out]
	@param type [out]
	@return pTag
*/
const char* CTagListUse::GetFirstTag( int nHostNo, int &nDataType, DWORD &dwArrayElementNum, int &type )
{
	TagSema	sem(tagListsem);

	if ( m_pTagList == NULL ){
		type = TAGTABLE_NOTHING;
		return NULL;
	}

	m_nSerchPos = 0;//æ“ª”Ô†‚©‚çŒŸõ‚·‚é‚½‚ß‰Šú‰»
	return FindTagOrAddress( nHostNo, m_nSerchPos, SERCHMODE_POS, nDataType, dwArrayElementNum, type  );
}
/**
	@brief TagList‚©‚çƒ^ƒO/ƒAƒhƒŒƒX‚ð‡ŽŸŽæ“¾‚·‚éB
	@param nDataType [out]
	@param dwArrayElementNum [out]
	@param type [out]
	@return pTag
*/
const char* CTagListUse::GetNextTag( int &nDataType, DWORD &dwArrayElementNum, int &type )
{
	TagListBodyHead* pHostHead;
	pHostHead = NULL;

	if ( m_pTagList == NULL ){
		type = TAGTABLE_NOTHING;
		return NULL;
	}

	m_nSerchPos++;
	return FindTagOrAddress( m_nSerchHostNo, m_nSerchPos, SERCHMODE_POS, nDataType, dwArrayElementNum, type  );
}

/**
	@brief TagList‚©‚çƒf[ƒ^Œ^‚ðŽæ“¾‚·‚éB
	@param nHostNo [in]
	@param key [in]
	@return ƒf[ƒ^Œ^
*/
int CTagListUse::FindTagDataType( int nHostNo, DWORD key )
{
	TagSema	sem(tagListsem);

	if ( m_pTagList == NULL ){
		return TAGTABLE_NOTHING;
	}

	return FindDataType( nHostNo, key, SERCHMODE_KEY );
}

/**
	@brief ƒ^ƒO–¼‚ÉƒAƒhƒŒƒX‚ðã‘‚«‚·‚éB
	@param nHostNo [in]
	@param key [in]
	@param address [in]
	@return true/false
*/
int CTagListUse::WriteAddress( int nHostNo, DWORD key, const unsigned char* address )
{
	TagSema	sem(tagListsem);

	if ( m_pTagList == NULL ){
		return TAGTABLE_NOTHING;
	}

	return ModifyTagToAddress( nHostNo, key, SERCHMODE_KEY, address );
}

/**
	@brief ƒ^ƒO–¼‚ÉƒAƒhƒŒƒX‚ðã‘‚«‚·‚éB
	@param nHostNo [in]
	@param key [in]
	@param address [in]
	@return true/false
*/
int CTagListUse::WriteAccessKey( int nHostNo, DWORD key, const unsigned char* address )
{
	TagSema	sem(tagListsem);

	if ( m_pTagList == NULL ){
		return TAGTABLE_NOTHING;
	}

	int nHostPos = 0;
	TagListBodyHead* pHostHead;
	pHostHead = NULL;
	if( !SearchHost( nHostNo, pHostHead, nHostPos )){
		return HOST_NOTHING;
	}

	DWORD* 	pOffset;
	int		nDataType;
	DWORD 	dwArrayElementNum;

	if (SearchOffset( pHostHead, key, SERCHMODE_KEY, pOffset, nDataType, dwArrayElementNum )){
		if ((*pOffset & MASK_TAG ) == 0){
			memcpy(m_pContents + *pOffset, address, ACCESSKEY_LENGTH);
			*pOffset = *pOffset | MASK_TAG;
			TAGLIST_DEBUG_PRINT("CTagListUse::WriteAccessKey key(%08x) pOffset(%08x) \n",key,*pOffset);
			return SUCCESS;
		}else{
			TAGLIST_DEBUG_PRINT("CTagListUse::WriteAccessKey TYPE_ADDRESS key(%08x) pOffset(%08x) \n",key,*pOffset);
			return TYPE_ADDRESS;
		}
	}else{
		return KEY_NOTHING;
	}
	//return ModifyTagToAddress( nHostNo, key, SERCHMODE_KEY, address );
}


/**
	@brief TadDataRevision‚ð•Û‘¶‚·‚éB
	@param nHostNo [in]
	@param dwRevH [in]
	@param dwRevL [in]
	@return true/false
*/
bool CTagListUse::SetTagListRevision( int nHostNo, DWORD dwRevH, DWORD dwRevL )
{
	TagSema	sem(tagListsem);

	int nHostPos = 0;
	TagListBodyHead* pHostHead;
	pHostHead = NULL;

	if( !SearchHost( nHostNo, pHostHead, nHostPos )){
		TAGLIST_DEBUG_PRINT("CTagListUse::SetTagListRevision noHost\n");
		return false;
	}

	pHostHead->lwRevisionHi = dwRevH;
	pHostHead->lwRevisionLow = dwRevL;
	return true;
}

/**
	@brief TadDataRevision‚ðŽæ“¾‚·‚é
	@param nHostNo [in]
	@param dwRevH [out]
	@param dwRevL [out]
	@return true/false
*/
bool CTagListUse::GetTagListRevision( int nHostNo, DWORD &dwRevH, DWORD &dwRevL )
{
	TagSema	sem(tagListsem);

	int nHostPos = 0;
	TagListBodyHead* pHostHead;
	pHostHead = NULL;

	if( !SearchHost( nHostNo, pHostHead, nHostPos )){
		dwRevH = 0;
		dwRevL = 0;
		TAGLIST_DEBUG_PRINT("CTagListUse::GetTagListRevision noHost\n");
		return false;
	}

	dwRevH = pHostHead->lwRevisionHi;
	dwRevL = pHostHead->lwRevisionLow;
	return true;
}

/**
	@brief ƒ^ƒOƒf[ƒ^‚Ì§ŒÀƒI[ƒo[Šm”F
	@return true:§ŒÀƒI[ƒo[ false:Žg—p‰Â
*/
int CTagListUse::GetOverTagListCountFlg()
{
	if( m_pTagListHead == NULL ){
		return 1;	//Žg—p•s‰Â
	}

	return m_pTagListHead->dwOverTagListCount;
}

//----------------------------------------------------------------------------------------
/**
 * @param int nHostNo \n
 *		I: ƒzƒXƒg”Ô†
 * @param DWORD key \n
 *		I: ŒŸõƒL[
 * @param int nSerchMode \n
 *		I: ŒŸõ•û–@
 * @param int &nDataType \n
 *		O: ƒf[ƒ^ƒ^ƒCƒv
 * @param int &dwArrayElementNum \n
 *		O: ”z—ñƒTƒCƒY \n
 * @param int &type \n
 *		O: –ß‚è’lƒ^ƒCƒv \n
 *			TYPE_TAG:			Žw’è‚µ‚½ƒL[‚ÌTag‚ª‘¶Ý‚·‚é \n
 *			TYPE_ADDRESS:		Žw’è‚µ‚½ƒL[‚ÌAddress‚ª‘¶Ý‚·‚é \n
 *			KEY_NOTHING:		Žw’è‚µ‚½ƒL[‚ÌTag‚ ‚é‚¢‚ÍAddress‚Í‘¶Ý‚µ‚È‚¢
 * @return const char* \n
 *		Tag•¶Žš—ñ/AddressBkey‚ªŒŸõ‚³‚ê‚Ä‚¢‚È‚¢Û‚ÉANULL‚ð•Ô‚·B
 */
const char* CTagListUse::FindTagOrAddress( int nHostNo, DWORD key, int nSerchMode, int &nDataType, DWORD &dwArrayElementNum, int &type  )
{
	int nHostPos = 0;
	TagListBodyHead* pHostHead;
	pHostHead = NULL;

	if( !SearchHost( nHostNo, pHostHead, nHostPos )){
		TAGLIST_DEBUG_PRINT("CTagListUse::FindTagOrAddress noHost\n");
		type = HOST_NOTHING;
		return NULL;
	}

	DWORD* pOffset;
	if (SearchOffset( pHostHead, key, nSerchMode, pOffset, nDataType, dwArrayElementNum )){
		if (((*pOffset) & MASK_TAG ) == 0){
			type = TYPE_TAG;
			return m_pContents + *pOffset;
		}else{
			type = TYPE_ADDRESS;
			return m_pContents + ((*pOffset) & NMASK_TAG );
		}
	}else{
		type = KEY_NOTHING;
		return NULL;
	}
}


/**
 * @param int nHostNo \n
 *		I: ƒzƒXƒgî•ñ
 * @param DWORD key \n
 *		I: ŒŸõƒL[
 * @param int nSerchMode \n
 *		I: ŒŸõ•û–@
 * @param const unsigned char* address \n
 *		I: ƒoƒCƒiƒŠƒAƒhƒŒƒX\‘¢‘ÌAƒTƒCƒY‚ÍADDRESS_LENGTH
 * @return int \n
 *		SUCCESS:				¬Œ÷ \n
 *		TYPE_ADDRESS:			•ÏX‚µ‚½‚Ì‚ÅAÄ“x•ÏX•s‰Â \n
 *		KEY_NOTHING:			Žw’è‚µ‚½ƒL[‚ÌTag‚ ‚é‚¢‚ÍAddress‚Í‘¶Ý‚µ‚È‚¢
 */
int CTagListUse::ModifyTagToAddress( int nHostNo, DWORD key, int nSerchMode, const unsigned char* address )
{
	int nHostPos = 0;
	TagListBodyHead* pHostHead;
	pHostHead = NULL;
	if( !SearchHost( nHostNo, pHostHead, nHostPos )){
		return HOST_NOTHING;
	}

	DWORD* 	pOffset;
	int		nDataType;
	DWORD 	dwArrayElementNum;

	if (SearchOffset( pHostHead, key, nSerchMode, pOffset, nDataType, dwArrayElementNum )){
		if ((*pOffset & MASK_TAG ) == 0){
			memcpy(m_pContents + *pOffset, address, ADDRESS_LENGTH);
			*pOffset = *pOffset | MASK_TAG;
			return SUCCESS;
		}else{
			return TYPE_ADDRESS;
		}
	}else{
		return KEY_NOTHING;
	}
}

/**
 * @param int nHostNo \n
 *		I: ƒzƒXƒgî•ñ
 * @param DWORD key \n
 *		I: ŒŸõƒL[
 * @param int nSerchMode \n
 *		I: ŒŸõ•û–@
 * @return int \n
 *		SUCCESS:				ƒf[ƒ^Œ^ \n
 *		KEY_NOTHING:			Žw’è‚µ‚½ƒL[‚ÌTag‚ ‚é‚¢‚ÍAddress‚Í‘¶Ý‚µ‚È‚¢
 */
int CTagListUse::FindDataType( int nHostNo, DWORD key, int nSerchMode )
{
	int nHostPos = 0;
	TagListBodyHead* pHostHead;
	pHostHead = NULL;

	if( !SearchHost( nHostNo, pHostHead, nHostPos )){
		TAGLIST_DEBUG_PRINT("CTagListUse::FindDataType noHost\n");
		return HOST_NOTHING;
	}

	DWORD 	dwArrayElementNum = 0;
	int 	nDataType = 0;
	DWORD* pOffset;
	if (SearchOffset( pHostHead, key, nSerchMode, pOffset, nDataType, dwArrayElementNum )){
		return nDataType;
	}else{
		return KEY_NOTHING;
	}
}
/**
 * @brief ƒ^ƒO‰ðŒˆŠ®—¹Šm”F‚ÌÝ’è
 * @param int nHostNo \n
 *		I: ƒzƒXƒg”Ô†
 * @param bool &bChangeFlg \n
 *		O: Š®—¹Šm”Fƒtƒ‰ƒO
 * @return int \n
 *		SUCCESS:		¬Œ÷\n
 *		HOST_NOTHING:	ƒzƒXƒg‚ª‘¶Ý‚µ‚È‚¢B
 */
int CTagListUse::GetTagChangeCompleteFlg( int nHostNo, bool &bChangeFlg )
{
	TagSema	sem(tagListsem);

	int nHostPos = 0;
	TagListBodyHead* pHostHead;
	pHostHead = NULL;
	if( !SearchHost( nHostNo, pHostHead, nHostPos )){
		return HOST_NOTHING;
	}

	bChangeFlg = pHostHead->dwTagFlag;

	return SUCCESS;
}

/**
 * @brief ƒ^ƒO‰ðŒˆŠ®—¹Šm”F‚ÌŽæ“¾
 * @param int nHostNo \n
 *		I: ƒzƒXƒg”Ô†
 * @param bool bChangeFlg \n
 *		I: Š®—¹Šm”Fƒtƒ‰ƒO
 * @return int \n
 *		SUCCESS:		¬Œ÷\n
 *		HOST_NOTHING:	ƒzƒXƒg‚ª‘¶Ý‚µ‚È‚¢B
 */
int CTagListUse::SetTagChangeCompleteFlg( int nHostNo, bool bChangeFlg )
{
	TagSema	sem(tagListsem);

	int nHostPos = 0;
	TagListBodyHead* pHostHead;
	pHostHead = NULL;
	if( !SearchHost( nHostNo, pHostHead, nHostPos )){
		return HOST_NOTHING;
	}

	pHostHead->dwTagFlag = bChangeFlg;

	return SUCCESS;
}

/**
 * @brief ƒ^ƒO‰ðŒˆƒGƒ‰[Šm”Fiƒ[ƒJƒ‹)‚ÌÝ’è
 * @param int nHostNo \n
 *		I: ƒzƒXƒg”Ô†
 * @param bool &bChangeFlg \n
 *		O: Š®—¹Šm”Fƒtƒ‰ƒO
 * @return int \n
 *		SUCCESS:		¬Œ÷\n
 *		HOST_NOTHING:	ƒzƒXƒg‚ª‘¶Ý‚µ‚È‚¢B
 */
int CTagListUse::GetTagCmpErrFlg( int nHostNo, bool &bCmpErr )
{
	TagSema	sem(tagListsem);

	int nHostPos = 0;
	TagListBodyHead* pHostHead;
	pHostHead = NULL;
	if( !SearchHost( nHostNo, pHostHead, nHostPos )){
		return HOST_NOTHING;
	}

	bCmpErr = pHostHead->dwTagCmpErr;

	return SUCCESS;
}

/**
 * @brief ƒ^ƒO‰ðŒˆƒGƒ‰[Šm”Fiƒ[ƒJƒ‹)‚ÌŽæ“¾
 * @param int nHostNo \n
 *		I: ƒzƒXƒg”Ô†
 * @param bool bChangeFlg \n
 *		I: Š®—¹Šm”Fƒtƒ‰ƒO
 * @return int \n
 *		SUCCESS:		¬Œ÷\n
 *		HOST_NOTHING:	ƒzƒXƒg‚ª‘¶Ý‚µ‚È‚¢B
 */
int CTagListUse::SetTagCmpErrFlg( int nHostNo, bool bCmpErr )
{
	TagSema	sem(tagListsem);

	int nHostPos = 0;
	TagListBodyHead* pHostHead;
	pHostHead = NULL;
	if( !SearchHost( nHostNo, pHostHead, nHostPos )){
		return HOST_NOTHING;
	}

	pHostHead->dwTagCmpErr = bCmpErr;

	return SUCCESS;
}

/**
 * @brief ƒzƒXƒg‚É“o˜^‚³‚ê‚Ä‚¢‚éƒ^ƒO”‚ÌŽæ“¾
 * @param int nHostNo \n
 *		I: ƒzƒXƒg”Ô†
 * @param int &wTagNum \n
 *		O: ƒ^ƒO”
 * @return int \n
 *		SUCCESS:		¬Œ÷\n
 *		HOST_NOTHING:	ƒzƒXƒg‚ª‘¶Ý‚µ‚È‚¢B
 */
int	CTagListUse::GetTagNum( int nHostNo, int &wTagNum )
{
	TagSema	sem(tagListsem);

	int nHostPos = 0;
	TagListBodyHead* pHostHead;
	pHostHead = NULL;
	if( !SearchHost( nHostNo, pHostHead, nHostPos )){
		return HOST_NOTHING;
	}

	wTagNum = pHostHead->dwTagNum;

	return SUCCESS;
}

/**
 * @brief ƒ^ƒO‰ðŒˆ‚ªŠ®—¹‚µ‚½ƒ^ƒO”‚ÌŽæ“¾
 * @param int nHostNo \n
 *		I: ƒzƒXƒg”Ô†
 * @param int &wUpdateTagNum \n
 *		O: ƒ^ƒO”
 * @return int \n
 *		SUCCESS:		¬Œ÷\n
 *		HOST_NOTHING:	ƒzƒXƒg‚ª‘¶Ý‚µ‚È‚¢B
 */
int	CTagListUse::GetTagCmpNum( int nHostNo, int &wUpdateTagNum )
{
	TagSema	sem(tagListsem);

	int nHostPos = 0;
	TagListBodyHead* pHostHead;
	pHostHead = NULL;
	if( !SearchHost( nHostNo, pHostHead, nHostPos )){
		return HOST_NOTHING;
	}

	wUpdateTagNum = pHostHead->dwTagCmpNum;

	return SUCCESS;
}

/**
 * @brief ƒ^ƒO‰ðŒˆ‚ªŠ®—¹‚µ‚½ƒ^ƒO”‚ðƒŠƒZƒbƒg‚·‚éB
 * @param int nHostNo \n
 *		I: ƒzƒXƒg”Ô†
 * @return int \n
 *		SUCCESS:		¬Œ÷\n
 *		HOST_NOTHING:	ƒzƒXƒg‚ª‘¶Ý‚µ‚È‚¢B
 */
int	CTagListUse::ResetTagCmpNum( int nHostNo )
{
	TagSema	sem(tagListsem);

	int nHostPos = 0;
	TagListBodyHead* pHostHead;
	pHostHead = NULL;
	if( !SearchHost( nHostNo, pHostHead, nHostPos )){
		return HOST_NOTHING;
	}

	pHostHead->dwTagCmpNum = 0;

	return SUCCESS;
}


/**
 * @brief ƒ^ƒO‰ðŒˆ‚ªŠ®—¹‚µ‚½ƒ^ƒO”‚Ì’Ç‰Á‚·‚éB
 * @param int nHostNo \n
 *		I: ƒzƒXƒg”Ô†
 * @param int wAddUpdateTagNum \n
 *		I: V‚½‚ÉŠ®—¹‚µ‚½ƒ^ƒO”
 * @return int \n
 *		SUCCESS:		¬Œ÷\n
 *		HOST_NOTHING:	ƒzƒXƒg‚ª‘¶Ý‚µ‚È‚¢B
 */
int	CTagListUse::AddTagCmpNum( int nHostNo, int wAddUpdateTagNum )
{
	TagSema	sem(tagListsem);

	int nHostPos = 0;
	TagListBodyHead* pHostHead;
	pHostHead = NULL;
	if( !SearchHost( nHostNo, pHostHead, nHostPos )){
		return HOST_NOTHING;
	}

	pHostHead->dwTagCmpNum += wAddUpdateTagNum;

	return SUCCESS;
}

int	CTagListUse::GetErrorTagNum( int nHostNo, int &wErrorTagNum )
{
	TagSema	sem(tagListsem);

	int nHostPos = 0;
	TagListBodyHead* pHostHead;
	pHostHead = NULL;
	if( !SearchHost( nHostNo, pHostHead, nHostPos )){
		return HOST_NOTHING;
	}

	wErrorTagNum = pHostHead->dwTagCmpErrorNum;

	return SUCCESS;
}

int	CTagListUse::AddErrorTagNum( int nHostNo, int wAddErrorTagNum )
{
	TagSema	sem(tagListsem);

	int nHostPos = 0;
	TagListBodyHead* pHostHead;
	pHostHead = NULL;
	if( !SearchHost( nHostNo, pHostHead, nHostPos )){
		return HOST_NOTHING;
	}

	pHostHead->dwTagCmpErrorNum += wAddErrorTagNum;

	return SUCCESS;
}

int	CTagListUse::ResetErrorTagNum( int nHostNo )
{
	TagSema	sem(tagListsem);

	int nHostPos = 0;
	TagListBodyHead* pHostHead;
	pHostHead = NULL;
	if( !SearchHost( nHostNo, pHostHead, nHostPos )){
		return HOST_NOTHING;
	}

	pHostHead->dwTagCmpErrorNum = 0;

	return SUCCESS;
}

/**
 * @brief ƒ^ƒO‰ðŒˆ‚ðs‚¤ƒzƒXƒg”Ô†‚ðŽæ“¾‚·‚éB
 * @return int \n
 *		0:		‘S‚Ä‚ÌƒzƒXƒg\n
 *		1ˆÈã:	ƒ^ƒO‰ðŒˆ‚ðs‚¤ƒzƒXƒg”Ô†\n
 */
int	CTagListUse::GetUpdateHostNo()
{
	TagSema	sem(tagListsem);

	if( m_pTagListHead == NULL ){
		return 0;	//(–{—ˆ‚Í‘¶Ý‚µ‚È‚¢)
	}

	return (int)m_pTagListHead->dwUpdateHostNo;
}

/**
 * @brief ƒ^ƒO‰ðŒˆ‚ðs‚¤ƒzƒXƒg”Ô†‚ðÝ’è‚·‚éB
 * @param int nHostNo \n
 *		I: ƒzƒXƒg”Ô†
 */
void	CTagListUse::SetUpdateHostNo( int nHostNo )
{
	TagSema	sem(tagListsem);

	if( m_pTagListHead == NULL ){
		return;		//(–{—ˆ‚Í‘¶Ý‚µ‚È‚¢)
	}

	m_pTagListHead->dwUpdateHostNo = nHostNo;
}

/**
 * @brief ‰Šú‹N“®‚Ìƒ^ƒO‰ðŒˆ‚ÌŠ®—¹ƒtƒ‰ƒO‚ðŽæ“¾
 * @return int \n
 *		false:	–¢‰ðŒˆ\n
 *		true:	‰ðŒˆŠ®—¹\n
 */
bool CTagListUse::GetInitCompleteFlg()
{
	TagSema	sem(tagListsem);

	if( m_pTagListHead == NULL ){
		return 0;	//Žg—p•s‰Â
	}

	return m_pTagListHead->dwInitComplete;
}

/**
 * @brief ƒ^ƒO‰ðŒˆ‚ðs‚¤ƒzƒXƒg”Ô†‚ðŽæ“¾‚·‚éB
 * @return int \n
 *		0:		‘S‚Ä‚ÌƒzƒXƒg\n
 *		1ˆÈã:	ƒ^ƒO‰ðŒˆ‚ðs‚¤ƒzƒXƒg”Ô†\n
 */
void CTagListUse::SetInitCompleteFlg( bool InitCompleteFlg )
{
	TagSema	sem(tagListsem);

	if( m_pTagListHead == NULL ){
		return ;	//(–{—ˆ‚Í‘¶Ý‚µ‚È‚¢)
	}

	m_pTagListHead->dwInitComplete = InitCompleteFlg;
}

/**
 * @brief ƒ^ƒO‰ðŒˆŽž‚É’ÊMƒGƒ‰[‚©‚ðŠm”F‚·‚éƒtƒ‰ƒO‚ðŽæ“¾‚·‚éB
 * @param int nHostNo \n
 *		I: ƒzƒXƒg”Ô†
 * @param bool bSingnalErrFlg \n
 *		O: ’ÊMƒGƒ‰[ƒtƒ‰ƒO
 * @return int \n
 *		SUCCESS:		¬Œ÷\n
 *		HOST_NOTHING:	ƒzƒXƒg‚ª‘¶Ý‚µ‚È‚¢B
 */
int CTagListUse::GetSignalErrFlg( int nHostNo, bool &bSingnalErrFlg )
{
	TagSema	sem(tagListsem);

	int nHostPos = 0;
	TagListBodyHead* pHostHead;
	pHostHead = NULL;
	if( !SearchHost( nHostNo, pHostHead, nHostPos )){
		return HOST_NOTHING;
	}

	bSingnalErrFlg = pHostHead->dwTagSingnalErr;

	return SUCCESS;
}

/**
 * @brief ƒ^ƒO‰ðŒˆŽž‚É’ÊMƒGƒ‰[‚©‚ðŠm”F‚·‚éƒtƒ‰ƒO‚ðŽæ“¾‚·‚éB
 * @param int nHostNo \n
 *		I: ƒzƒXƒg”Ô†
 * @param bool bSingnalErrFlg \n
 *		I: ’ÊMƒGƒ‰[ƒtƒ‰ƒO
 * @return int \n
 *		SUCCESS:		¬Œ÷\n
 *		HOST_NOTHING:	ƒzƒXƒg‚ª‘¶Ý‚µ‚È‚¢B
 */
int CTagListUse::SetSignalErrFlg( int nHostNo, bool bSingnalErrFlg )
{
	TagSema	sem(tagListsem);

	int nHostPos = 0;
	TagListBodyHead* pHostHead;
	pHostHead = NULL;
	if( !SearchHost( nHostNo, pHostHead, nHostPos )){
		return HOST_NOTHING;
	}

	pHostHead->dwTagSingnalErr = bSingnalErrFlg;

	return SUCCESS;

}

/**
 * @brief RUN-CPROCŠÔ‚Ì“¯Šúî•ñ‚ðGet‚·‚éB
 * @return int \n
 *		“¯Šúî•ñ:\n
 */
int CTagListUse::GetSyncStatus()
{
	TagSema	sem(tagListsem);

	if( m_pTagListHead == NULL ){
		return 0;	//Žg—p•s‰Â
	}

	int	retValue=0;
	if(0 != (m_pTagListHead->dwSyncStatus & 0x0008))
	{	// ÅãˆÊƒrƒbƒg‚ª—§‚Á‚Ä‚¢‚½‚ç•„†Šg’£‚ðs‚¤B
		retValue= (int)( m_pTagListHead->dwSyncStatus | 0xFFFFFFF0);
	}
	else
	{
		retValue= (int)(m_pTagListHead->dwSyncStatus);
	}

	return (int)retValue;
}

/**
 * @brief RUN-CPROCŠÔ‚Ì“¯Šúî•ñ‚ðSet‚·‚éB
 * @return void \n
 */
void CTagListUse::SetSyncStatus( int nSyncStatus )
{
	TagSema	sem(tagListsem);

	if( m_pTagListHead == NULL ){
		return ;	//(–{—ˆ‚Í‘¶Ý‚µ‚È‚¢)
	}

	m_pTagListHead->dwSyncStatus = ( nSyncStatus & 0x000F );
}

/**
 * @brief bOnDownloadFlg‚ðŽæ“¾‚·‚éB
 * @param int nHostNo \n
 *		I: ƒzƒXƒg”Ô†
 * @param bool bSingnalErrFlg \n
 *		O: ’ÊMƒGƒ‰[ƒtƒ‰ƒO
 * @return int \n
 *		SUCCESS:		¬Œ÷\n
 *		HOST_NOTHING:	ƒzƒXƒg‚ª‘¶Ý‚µ‚È‚¢B
 */
int CTagListUse::GetOnDownloadFlg( int nHostNo, bool &bOnDownloadFlg )
{
	TagSema	sem(tagListsem);

	int nHostPos = 0;
	TagListBodyHead* pHostHead;
	pHostHead = NULL;
	if( !SearchHost( nHostNo, pHostHead, nHostPos )){
		return HOST_NOTHING;
	}

	bOnDownloadFlg = pHostHead->dwOnDownloadFlg;

	return SUCCESS;
}

/**
 * @brief bOnDownloadFlg‚ðŽæ“¾‚·‚éB
 * @param int nHostNo \n
 *		I: ƒzƒXƒg”Ô†
 * @param bool bSingnalErrFlg \n
 *		I: ’ÊMƒGƒ‰[ƒtƒ‰ƒO
 * @return int \n
 *		SUCCESS:		¬Œ÷\n
 *		HOST_NOTHING:	ƒzƒXƒg‚ª‘¶Ý‚µ‚È‚¢B
 */
int CTagListUse::SetOnDownloadFlg( int nHostNo, bool bOnDownloadFlg )
{
	TagSema	sem(tagListsem);

	int nHostPos = 0;
	TagListBodyHead* pHostHead;
	pHostHead = NULL;
	if( !SearchHost( nHostNo, pHostHead, nHostPos )){
		return HOST_NOTHING;
	}

	pHostHead->dwOnDownloadFlg = bOnDownloadFlg;

	return SUCCESS;

}

/**
 * @brief bTagCmpResponseFlg‚ðŽæ“¾‚·‚éB
 * @param int nHostNo \n
 *		I: ƒzƒXƒg”Ô†
 * @param bool bTagCmpResponseFlg \n
 *		O: ’ÊMƒGƒ‰[ƒtƒ‰ƒO
 * @return int \n
 *		SUCCESS:		¬Œ÷\n
 *		HOST_NOTHING:	ƒzƒXƒg‚ª‘¶Ý‚µ‚È‚¢B
 */
int CTagListUse::GetTagCmpResponseFlag( int nHostNo, bool &bTagCmpResponseFlg )
{
	TagSema	sem(tagListsem);

	int nHostPos = 0;
	TagListBodyHead* pHostHead;
	pHostHead = NULL;
	if( !SearchHost( nHostNo, pHostHead, nHostPos )){
		return HOST_NOTHING;
	}

	bTagCmpResponseFlg = pHostHead->dwTagCmpResponseFlag;

	return SUCCESS;
}

/**
 * @brief bTagCmpResponseFlg‚ðƒZƒbƒg‚·‚éB
 * @param int nHostNo \n
 *		I: ƒzƒXƒg”Ô†
 * @param bool bTagCmpResponseFlg \n
 *		I: ’ÊMƒGƒ‰[ƒtƒ‰ƒO
 * @return int \n
 *		SUCCESS:		¬Œ÷\n
 *		HOST_NOTHING:	ƒzƒXƒg‚ª‘¶Ý‚µ‚È‚¢B
 */
int CTagListUse::SetTagCmpResponseFlag( int nHostNo, bool bTagCmpResponseFlg )
{
	TagSema	sem(tagListsem);

	int nHostPos = 0;
	TagListBodyHead* pHostHead;
	pHostHead = NULL;
	if( !SearchHost( nHostNo, pHostHead, nHostPos )){
		return HOST_NOTHING;
	}

	pHostHead->dwTagCmpResponseFlag = bTagCmpResponseFlg;

	return SUCCESS;

}


/**
 * @brief bIOMTagCmpErrFlg‚ðŽæ“¾‚·‚éB
 * @param int nHostNo \n
 *		I: ƒzƒXƒg”Ô†
 * @param bool bTagCmpResponseFlg \n
 *		O: ’ÊMƒGƒ‰[ƒtƒ‰ƒO
 * @return int \n
 *		SUCCESS:		¬Œ÷\n
 *		HOST_NOTHING:	ƒzƒXƒg‚ª‘¶Ý‚µ‚È‚¢B
 */
int CTagListUse::GetIOMTagCmpErrFlag( int nHostNo, bool &bIOMTagCmpErrFlg )
{
	TagSema	sem(tagListsem);

	int nHostPos = 0;
	TagListBodyHead* pHostHead;
	pHostHead = NULL;
	if( !SearchHost( nHostNo, pHostHead, nHostPos )){
		return HOST_NOTHING;
	}

	bIOMTagCmpErrFlg = pHostHead->dwIOMTagCmpErrFlag;

	return SUCCESS;
}

/**
 * @brief bIOMTagCmpErrFlg‚ðƒZƒbƒg‚·‚éB
 * @param int nHostNo \n
 *		I: ƒzƒXƒg”Ô†
 * @param bool bTagCmpResponseFlg \n
 *		I: ’ÊMƒGƒ‰[ƒtƒ‰ƒO
 * @return int \n
 *		SUCCESS:		¬Œ÷\n
 *		HOST_NOTHING:	ƒzƒXƒg‚ª‘¶Ý‚µ‚È‚¢B
 */
int CTagListUse::SetIOMTagCmpErrFlag( int nHostNo, bool bIOMTagCmpErrFlg )
{
	TagSema	sem(tagListsem);

	int nHostPos = 0;
	TagListBodyHead* pHostHead;
	pHostHead = NULL;
	if( !SearchHost( nHostNo, pHostHead, nHostPos )){
		return HOST_NOTHING;
	}

	pHostHead->dwIOMTagCmpErrFlag = bIOMTagCmpErrFlg;

	return SUCCESS;

}

/**
 * @brief Taglistî•ñ‚ðo—Í‚·‚éB
 */
bool 	CTagListUse::DebugTagList()
{
	printf("-------- TagList Dump Start----------------------------\n");
	printf("TagListHead dwVersion %04x\n", m_pTagListHead->dwVersion);
	printf("TagListHead dwHostNum %d\n", m_pTagListHead->dwHostNum);
	printf("TagListHead dwOverTagListCount %d\n", m_pTagListHead->dwOverTagListCount);
	printf("TagListHead dwReserve1 %d\n", m_pTagListHead->dwReserve1);

	printf("TagListHead dwTagListHeadSize %02x\n", m_pTagListHead->dwTagListHeadSize);
	printf("TagListHead dwTagListBodyHeadSize %02x\n", m_pTagListHead->dwTagListBodyHeadSize);
	printf("TagListHead dwTagListBodyItemSize %02x\n", m_pTagListHead->dwTagListBodyItemSize);
	printf("TagListHead dwTagListBodySize %02x\n", m_pTagListHead->dwTagListBodySize);
	printf("TagListHead dwUpdateHostNo %02x\n", m_pTagListHead->dwUpdateHostNo);

	int nHostNum;
	unsigned char hostList[256];

	nHostNum = CTagListDataMod::GetHostNum();
	printf("CTagListDataMod::GetHostNum nHostNum(%d)\n", nHostNum );
	nHostNum =  CTagListDataMod::EnumHost( hostList );
	printf("CTagListDataMod::EnumHost nHostNum(%d)\n", nHostNum );
	printf("CTagListDataMod::EnumHos List\n");
	for( int i = 0; i < nHostNum; i++ ){printf( " %d: %d\n",  i, hostList[i] );}

	for( int i = 0; i < nHostNum; i++ ){
		int nHostPos;
		TagListBodyHead *phostHead;
		phostHead = NULL;
		SearchHost( hostList[i], phostHead, nHostPos );
		printf("------------------------------------------------------\n");
		printf("nHostPos		                (%d)\n", nHostPos );
		printf("TagListBodyHead.dwHsotNo		(%d)\n", phostHead->dwHsotNo );
		printf("TagListBodyHead.dwTagListOffset	(%x)\n", phostHead->dwTagListOffset );
		printf("TagListBodyHead.dwTagListSize	(%x)\n", phostHead->dwTagListSize );
		printf("TagListBodyHead.dwTagNum		(%d)\n", phostHead->dwTagNum );
		printf("TagListBodyHead.lwRevisionHi	(%04x)\n", phostHead->lwRevisionHi );
		printf("TagListBodyHead.lwRevisionLow	(%04x)\n", phostHead->lwRevisionLow );
		printf("TagListBodyHead.dwTagFlag		(%d)\n", phostHead->dwTagFlag );
		printf("TagListBodyHead.dwReserve		(%d)\n", phostHead->dwReserve );
	}
	printf("------------------------------------------------------\n");

	for( int i = 0; i < nHostNum; i++ ){
		printf("------------------------------------------------------\n");
		printf("hostNo = %d\n", hostList[i] );
		int tagCount = 0;
		while(1){
			int nDataType = 0;
			int type = 0;
			DWORD	dwArrayElementNum;
			const char* pTagName = NULL;
			if( tagCount == 0 ){
				pTagName = GetFirstTag( hostList[i], nDataType, dwArrayElementNum, type );
			}else{
				pTagName = GetNextTag( nDataType, dwArrayElementNum, type );
			}

			if( pTagName == NULL ){
				break;
			}

			switch( type ){
			case KEY_NOTHING:
				printf("key(%02d): key Nothing \n", tagCount );
				break;
			case TYPE_TAG:
				printf("key(%02d): Tag (%02x)(%d) %s \n", tagCount, nDataType, type, pTagName );
				break;
			case TYPE_ADDRESS:
				printf("key(%02d): Address (%02x)(%d) %02x %02x %02x %02x\n", tagCount, nDataType, type, pTagName[0], pTagName[1], pTagName[2], pTagName[3] );
				break;
			}
			tagCount++;
		}
		printf("------------------------------------------------------\n");
	}

	printf("-------- TagList Dump End ------------------------------\n");

}

/**
 * @brief ƒ†ƒjƒbƒgƒeƒXƒg
 */
bool 	CTagListUse::UnitTest( int nHostListNo )
{
	printf("-------- TagList UnitTest Start----------------------------\n");

	int nHostNum;
	unsigned char hostList[256];
	nHostNum =  CTagListDataMod::EnumHost( hostList );
	printf("CTagListDataMod::EnumHost nHostNum(%d)\n", nHostNum );
	printf("CTagListDataMod::EnumHos List\n");
	for( int i = 0; i < nHostNum; i++ ){printf( " %d: %d\n",  i, hostList[i] );}
	if( nHostNum <= 0 ){
		printf("no tagfile\n");
		return true;
	}

	DWORD dwRevH,dwRevL;
	bool bRef;
	printf("--³íŒn\n");
	bRef = GetTagListRevision( hostList[nHostListNo], dwRevH, dwRevL );
	printf("GetTagListRevision H(%04x)L(%04x) Ref(%d)\n", dwRevH, dwRevL, bRef );
   	bRef = SetTagListRevision( hostList[nHostListNo], 0x4567, 0x0123 );
	printf("SetTagListRevision Ref(%d)\n", bRef );
	bRef = GetTagListRevision( hostList[nHostListNo], dwRevH, dwRevL );
	printf("GetTagListRevision H(%04x)L(%04x) Ref(%d)\n", dwRevH, dwRevL, bRef );
   	bRef = SetTagListRevision( hostList[nHostListNo], 0x0123, 0x4567 );
	printf("SetTagListRevision Ref(%d)\n", bRef );
	bRef = GetTagListRevision( hostList[nHostListNo], dwRevH, dwRevL );
	printf("GetTagListRevision H(%04x)L(%04x) Ref(%d)\n", dwRevH, dwRevL, bRef );
	printf("--ˆÙíŒn\n");
	bRef = GetTagListRevision( 0, dwRevH, dwRevL );
	printf("GetTagListRevision H(%04x)L(%04x) Ref(%d)\n", dwRevH, dwRevL, bRef );
   	bRef = SetTagListRevision( 0, 0x4567, 0x0123 );
	printf("SetTagListRevision Ref(%d)\n", bRef );
	bRef = GetTagListRevision( 0, dwRevH, dwRevL );
	printf("GetTagListRevision H(%04x)L(%04x) Ref(%d)\n", dwRevH, dwRevL, bRef );
	bRef = GetTagListRevision( 0, dwRevH, dwRevL );
	printf("GetTagListRevision H(%04x)L(%04x) Ref(%d)\n", dwRevH, dwRevL, bRef );

	bool bChangeFlg;
	int nRef;
	nRef = GetTagChangeCompleteFlg( 3, bChangeFlg );
	printf("GetTagChangeCompleteFlg bChangeFlg(%d) Ref(%d)\n", bChangeFlg, bRef );
	nRef = SetTagChangeCompleteFlg( 3, true );
	printf("SetTagChangeCompleteFlg Ref(%d)\n",  bRef );
	nRef = GetTagChangeCompleteFlg( 3, bChangeFlg );
	printf("GetTagChangeCompleteFlg bChangeFlg(%d) Ref(%d)\n", bChangeFlg, bRef );

	int wUpdateTagNum;
	wUpdateTagNum = GetUpdateHostNo();
	printf("GetUpdateHostNo wUpdateTagNum(%d)\n", wUpdateTagNum );
	SetUpdateHostNo( 3 );
	printf("SetUpdateHostNo\n" );
	wUpdateTagNum = GetUpdateHostNo();
	printf("GetUpdateHostNo wUpdateTagNum(%d)\n", wUpdateTagNum );

	int wUpdateTagList;
	wUpdateTagList = GetUpdateHostNo();
	printf("GetUpdateHostNo wUpdateTagNum(%d)\n", wUpdateTagList );
	SetUpdateHostNo( 3 );
	printf("SetUpdateHostNo\n" );
	wUpdateTagList = GetUpdateHostNo();
	printf("GetUpdateHostNo wUpdateTagNum(%d)\n", wUpdateTagList );

	bRef = GetTagCmpNum( 3, wUpdateTagNum );
	printf("GetTagCmpNum wUpdateTagNum(%d) Ref(%d)\n", wUpdateTagNum, bRef );
	bRef = AddTagCmpNum( 3, 1 );
	printf("SetUpdateHostNo Ref(%d)\n", bRef );
	bRef = GetTagCmpNum( 3, wUpdateTagNum );
	printf("GetUpdateHostNo wUpdateTagNum(%d) Ref(%d)\n", wUpdateTagNum, bRef );
	bRef = ResetTagCmpNum( 3 );
	printf("ResetTagCmpNum Ref(%d)\n", bRef );
	bRef = GetTagCmpNum( 3, wUpdateTagNum );
	printf("GetUpdateHostNo wUpdateTagNum(%d) Ref(%d)\n", wUpdateTagNum, bRef );

	printf("--ƒ^ƒOŒŸõ\n");
	int maxTag = 50;
	for( int j = 0; j < maxTag; j++ ){
		int nDataType = 0;
		int type = 0;
		DWORD dwArrayElementNum = 0;
		const char* pTagName = NULL;
		pTagName = FindTag( hostList[nHostListNo], (DWORD)j, nDataType, dwArrayElementNum, type );
		switch( type ){
		case KEY_NOTHING:
			printf("key(%02d): key Nothing \n", j );
			break;
		case TYPE_TAG:
			printf("key(%02d): Tag (%02x)(%d) %s \n", j, nDataType, type, pTagName );
			break;
		case TYPE_ADDRESS:
			printf("key(%02d): Address (%02x)(%d) %02x %02x %02x %02x\n", j, nDataType, type, pTagName[0], pTagName[1], pTagName[2], pTagName[3] );
			break;
		default:
			printf("key(%02d): Not Type\n", j );
		}
	}

	printf("--‘‚«Š·‚¦\n");
	for( int j = 0; j < maxTag; j++ ){
		unsigned char address[ADDRESS_LENGTH];
		memcpy( address, &j, sizeof(address) );
		int nRef;
		nRef = WriteAddress( hostList[nHostListNo], (DWORD)j, address );
		switch( nRef ){
		case KEY_NOTHING:
			printf("key(%02d): key Nothing \n", j );
			break;
		case HOST_NOTHING:
			printf("key(%02d): Host Nothing \n", j );
			break;
		default:
			printf("key(%02d): %02x %02x %02x %02x\n", j, address[0], address[1], address[2], address[3] );
			break;
		}
	}

	printf("--ƒ^ƒOÄŒŸõ\n");
	for( int j = 0; j < maxTag; j++ ){
		int nDataType = 0;
		int type = 0;
		DWORD dwArrayElementNum = 0;
		const char* pTagName = NULL;
		pTagName = FindTag( hostList[nHostListNo], (DWORD)j, nDataType, dwArrayElementNum, type );
		switch( type ){
		case KEY_NOTHING:
			printf("key(%02d): key Nothing \n", j );
			break;
		case TYPE_TAG:
			printf("key(%02d): Tag (%02x)(%d) %s \n", j, nDataType, type, pTagName );
			break;
		case TYPE_ADDRESS:
			printf("key(%02d): Address (%02x)(%d) %02x %02x %02x %02x\n", j, nDataType, type, pTagName[0], pTagName[1], pTagName[2], pTagName[3] );
			break;
		default:
			printf("key(%02d): Not Type\n", j );
		}
	}

	printf("-------- TagList UnitTest End ----------------------------\n");

}
