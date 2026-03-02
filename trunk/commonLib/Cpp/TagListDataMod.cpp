//----------------------------------------------------
//  Copyright (C) 2007 by OMRON Corporation
//	All Rights Reserved.
//----------------------------------------------------

#include <stdio.h>
//#include <module.h>
//#include <types.h>
#include <stdlib.h>
#include <string.h>

#include "TagListDataMod.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif
// for module header
static mh_com *pmod_head_taglist = NULL;
static mh_com *pmod_head_taglisthead = NULL;


CTagListDataMod::CTagListDataMod()
{
	m_pTagListHead = NULL;
	m_pTagList = NULL;
	m_pHostIndex = NULL;
	m_pIndexes = NULL;

	m_nSerchHostNo = -1;
	m_nSerchHostPos = 0;

	LinkTagList();
}

CTagListDataMod::~CTagListDataMod()
{
}

/**
* Link with @ brief data module.
 */
void CTagListDataMod::LinkTagList()
{
	int 	mode = 0;
//====================================
//NSV3 porting: for link : CIPCore
//====================================
#ifndef _LINUX
	m_pTagListHead = (TagListHead*)LinkData2PanelRunTagListHeads( &mode );
#else
	error_code ec; // OS-9 error code
	static void * pmod_exec = NULL; // for execution entry address
	u_int16 attr_rev = mkattrevs (MA_REENT, 1); // for attribute / revision
	u_int16 type_lang = mktypelang (MT_DATA, ML_ANY); // for specifying and storing type / language
	char *pmname;
	pmname = PANEL_RUN_TAGLISTHEADS_DATA_NAME;
	ec = _os_link(&pmname, &pmod_head_taglisthead, &pmod_exec, &type_lang, &attr_rev);
	if( ec != SUCCESS ) {
		return( NULL );
	}
	m_pTagListHead = (TagListHead*)pmod_exec;
#endif

// Module reserved
	if( m_pTagListHead->dwHostNum != 0 ){
//====================================
//NSV3 porting: for link : CIPCore
//====================================
#ifndef _LINUX
		m_pTagList = (char*)LinkData2PanelRunTagList( m_pTagListHead->dwTagListBodySize, &mode );
#else																				//NSV3 porting: for link : CIPCore
		error_code ec; // OS-9 error code
		static void * pmod_exec = NULL; // for execution entry address
		u_int16 attr_rev = mkattrevs (MA_REENT, 1); // for attribute / revision
		u_int16 type_lang = mktypelang (MT_DATA, ML_ANY); // for specifying and storing type / language
		char *pmname;
		pmname = PANEL_RUN_TAGLIST_DATA_NAME;
		ec = _os_link(&pmname, &pmod_head_taglist, &pmod_exec, &type_lang, &attr_rev);
		if( ec != SUCCESS ) {
			return( NULL );
		}
		m_pTagList = (char*)pmod_exec;
#endif
		m_pHostIndex = (TagListBodyHead*)m_pTagList;
	}
}

/**
* @ brief Get TagListBodyHead with host number specification.
 * @param int nHostNo \n
* I: Host number to be searched
 * @param TagListBodyHead* &hostHead \n
* O: Pointer of the TagListBodyHead that was searched
 * @param int &nHostPos \n
* O: Block number of the retrieved TagListBodyHead (0 start)
 * @return bool \n
* true: found \ n
* false: not found
 */
bool CTagListDataMod::SearchHost( int nHostNo, TagListBodyHead* &hostHead, int &nHostPos )
{
	if( m_pTagList == NULL ){
// Tag list does not exist.
		return false;
	}

	if( m_nSerchHostNo == nHostNo ){
// If it matches the host number searched last time, do not search again
// (In the initial search, m_pHostIndex == - 1, be sure to search)
		hostHead = (m_pHostIndex + m_nSerchHostPos);
		nHostPos = m_nSerchHostPos;
		return true;
	}

// Binary search using host number as search key
	int nTop = 0;
	int nBottom = m_pTagListHead->dwHostNum;
	int nPos = nTop;
	while (nTop < nBottom){
		nPos = (nTop + nBottom)/2;
		if ((m_pHostIndex + nPos)->dwHsotNo > nHostNo){
			nBottom = nPos;
		}
		else if ((m_pHostIndex + nPos)->dwHsotNo < nHostNo){
			nTop = nPos + 1;
		}
		else{
			m_nSerchHostNo = nHostNo;
			m_nSerchHostPos = nPos;
			hostHead = (m_pHostIndex + nPos);
			nHostPos = m_nSerchHostPos;

// Save the head pointer of the item information head and tag name character string information of the found host
// Make it available for reference without re-search until another host is searched
			m_pIndexes = (TagListBodyItem*)(((char*)m_pTagList) + hostHead->dwTagListOffset);
			m_pContents = ((char*)m_pIndexes) + (hostHead->dwTagNum * m_pTagListHead->dwTagListBodyItemSize);
			return true;
		}
	}

	return false;
}

/**
* @ brief Get host information and offset information / data type by Key.
 * @param TagListBodyHead* pHostHead \n
* I: Pointer of TagListBodyHead
 * @param DWORD key \n
* I: Number to be searched (Key or block number)
 * @param int nSerchMode \n
* I: Tag search mode
 * @param DWORD* &offset \n
* O: Offset position of tag name
 * @param int &nDataType \n
* O: Data type
 * @param DWORD& dwArrayElementNum \n
* O: Subscript of array
 * @return bool \n
* true: found \ n
* false: not found
 */
bool CTagListDataMod::SearchOffset( TagListBodyHead* pHostHead, DWORD key, int nSerchMode, DWORD* &offset, int &nDataType, DWORD &dwArrayElementNum )
{
	if( m_pTagList == NULL ){
// Tag list does not exist.
		return false;
	}

	if( nSerchMode == SERCHMODE_POS ){
		return SearchOffsetByPos( key, pHostHead->dwTagNum, offset, nDataType, dwArrayElementNum );
	}else{
		return SearchOffsetByKey( key, pHostHead->dwTagNum, offset, nDataType, dwArrayElementNum );
	}
}

/**
* @ brief Returns the start pointer of the host information with the specified array number
 * @param int nHostNo \n
* I: Subscript of array of host information
 * @return TagListBodyItem* \n
* Start pointer of host information with the specified array number
* Unless it exceeds the range of nPos (0 <= nPos <pHostHead-> dwTagNum)
* Since an illegal pointer will not be returned, check with the caller.
 */
TagListBodyItem* CTagListDataMod::getPtrItem( int nPos ){
	return	(TagListBodyItem*)((char*)m_pIndexes + m_pTagListHead->dwTagListBodyItemSize * nPos);
}

/**
* @ brief Get the storage pointer of TagListBodyItem by host number and key
 * @param int nHostNo \n
* I: Host number
 * @param DWORD key \n
* I: Search key
 * @return TagListBodyItem* \n
*! NULL: found \ n
* NULL: I can not find it
 */
TagListBodyItem* CTagListDataMod::SearchBodyItemByKey(int nHostNo, DWORD key )
{
	int nHostPos = 0;
	TagListBodyHead* pHostHead = NULL;

	if( !SearchHost( nHostNo, pHostHead, nHostPos )){
		return NULL;
	}

	if ( pHostHead == NULL ){
		return NULL;
	}

// Binary search of item information
	int nTop = 0;
	int nBottom = pHostHead->dwTagNum;
	int nPos = nTop;
	TagListBodyItem* pItem;
	while (nTop < nBottom)
	{
		nPos = (nTop + nBottom)/2;
		pItem = getPtrItem( nPos );
		if (pItem->dwKey > key)
		{
			nBottom = nPos;
		}
		else if (pItem->dwKey < key)
		{
			nTop = nPos + 1;
		}
		else
		{
			return	pItem;
		}
	}
	return NULL;
}

 /**
* Obtain offset information / data type by @ brief Key.
 * @param DWORD key \n
* I: Search key
 * @param DWORD nTagNum \n
* I: Total number of tags (per host)
 * @param DWORD* &offset \n
* O: Offset position of tag name
 * @param DWORD &nDataType \n
* O: Data type format
 * @param DWORD& dwArrayElementNum \n
* O: Subscript of array
 * @return bool \n
* true: found \ n
* false: not found
 */
bool CTagListDataMod::SearchOffsetByKey(DWORD key, int nTagNum, DWORD* &offset, int &nDataType, DWORD &dwArrayElementNum )
{
	int nTop = 0;
	int nBottom = nTagNum;
	int nPos = nTop;
	TagListBodyItem* pItem;

// Binary search of item information
	while (nTop < nBottom)
	{
		nPos = (nTop + nBottom)/2;
		pItem = getPtrItem( nPos );
		if (pItem->dwKey > key)
		{
			nBottom = nPos;
		}
		else if (pItem->dwKey < key)
		{
			nTop = nPos + 1;
		}
		else
		{
			offset = &pItem->dwContentsOffest;
			nDataType = pItem->dwDataType;
			dwArrayElementNum = pItem->dwArrayElementNum;
			return true;
		}
	}
	return false;
}

/**
* @ brief Get offset information / data type by block number.
 * @param DWORD nPos \n
* I: Block number (0 to nTagNum - 1) registered in the tag list
 * @param DWORD nTagNum \n
* I: Total number of tags (per host)
 * @param DWORD* &offset \n
* O: Offset position of tag name
 * @param int &nDataType \n
* O: Data format
 * @param DWORD& dwArrayElementNum \n
* O: Subscript of array
 * @return bool \n
* true: found \ n
* false: not found
 */
bool CTagListDataMod::SearchOffsetByPos( DWORD nPos, int nTagNum, DWORD* &offset, int &nDataType, DWORD &dwArrayElementNum  )
{
	if( 0 <= nPos && nPos < nTagNum ){
		TagListBodyItem* pItem;

		pItem = getPtrItem( nPos );
		offset = &pItem->dwContentsOffest;
   		nDataType = pItem->dwDataType;
		dwArrayElementNum = pItem->dwArrayElementNum;
		return true;
	}
	return false;
}

/**
* @ brief Get the key number of the tag from the block number.
 * @param int nHostNo \n
* I: Host number
 * @param DWORD nPos \n
* I: Block number (0 to nTagNum - 1) registered in the tag list
 * @param DWORD& dwKey \n
* O: Key that identifies the tag
 * @return DOWRD \n
* -1: It does not exist. \ n
* Other: Key number
 */
int CTagListDataMod::GetPosToKey( int nHostNo, DWORD dwPos, DWORD &dwKey )
{
	int nHostPos = 0;
	TagListBodyHead* pHostHead;
	pHostHead = NULL;
	if( !SearchHost( nHostNo, pHostHead, nHostPos )){
		return HOST_NOTHING;
	}

	if( 0 <= dwPos && dwPos < pHostHead->dwTagNum ){
		TagListBodyItem* pItem;

		pItem = getPtrItem( dwPos );
		dwKey = pItem->dwKey;
		return SUCCESS;
	}
	return KEY_NOTHING;
}


/**
* Get the beginning position where the tag name is saved from the @ brief file.
 * @param int nHostNo \n
* I: Host number
 * @param DWORD key \n
* I: Search key number
 * @param int nSerchMode \n
* I: Search mode: SERCHMODE_KEY or SERCHMODE_POS
 * @param int& nDataType \n
* O: Data type
 * @param DWORD& dwArrayElementNum \n
* O: Subscript of array
 * @return int \n
*> 0: Offset position saved in file \ n
* HOST_NOTHING: Host not found
* KEY_NOTHING: Key not found
 */
int CTagListDataMod::FindTagForFilePos( int nHostNo, DWORD key, int nSerchMode,  int &nDataType, DWORD &dwArrayElementNum )
{
	int nHostPos = 0;
	TagListBodyHead* pHostHead = NULL;

	if( !SearchHost( nHostNo, pHostHead, nHostPos )){
		TAGLIST_DEBUG_PRINT("CTagListDataMod::FindTagForFilePos noHost\n");
		return HOST_NOTHING;
	}

	DWORD* pOffset;
	if (SearchOffset( pHostHead, key, nSerchMode, pOffset, nDataType, dwArrayElementNum )){
		if (((*pOffset) & MASK_TAG ) == 0){
			return m_pTagListHead->dwTagListHeadSize
				 + pHostHead->dwTagListOffset
				 + pHostHead->dwTagNum * m_pTagListHead->dwTagListBodyItemSize
				 + *pOffset;
		}else{
			return m_pTagListHead->dwTagListHeadSize
				 + pHostHead->dwTagListOffset
				 + pHostHead->dwTagNum * m_pTagListHead->dwTagListBodyItemSize
				 + ((*pOffset) & NMASK_TAG );
		}
	}else{
		return KEY_NOTHING;
	}
}

/**
* @ brief Get number of hosts saved in tag list.
 * @return int \n
* Number of hosts \ n
 */
int CTagListDataMod::GetHostNum()
{
	if( m_pTagListHead == NULL ){
		return 0;
	}
	return  m_pTagListHead->dwHostNum;
}

/**
* @ brief Get a list of host numbers saved in the tag list.
 * @param unsigned char hostList \n
* I: Host number list
 * @return int \n
* Number of hosts \ n
 */
int CTagListDataMod::EnumHost( unsigned char *hostList )
{
	if( m_pTagListHead == NULL ){
		return 0;
	}

	for( int i = 0; i < m_pTagListHead->dwHostNum; i++ ){
		hostList[i] = (unsigned char)((m_pHostIndex + i)->dwHsotNo );
	}

	return m_pTagListHead->dwHostNum;
}

/**
@ brief TagList termination processing
	@return None
*/
void CTagListDataMod::FinalizeTagList()
{
	UnLinkData2PanelRunTagList();
	UnLinkData2PanelRunTagListHeads();
}

/**
* @ brief Incremental index.
* If circularity flag exists, it reaches Max and it returns to 0.
 * @param int _nIndex \n
* I: current index number
 * @param int nTotalIndex \n
* I: Total Index Number
 * @param bool bLoopFlg \n
* I: Confirm whether to search the host number circulation
 * @return int \n
* Incremental value of Index \ n
 */
int GetNextIndex( int _nIndex, int nTotalIndex, bool bLoopFlg )
{
	int nIndex = _nIndex + 1;
	if( nIndex < nTotalIndex ){
		return nIndex;
	}

	if( bLoopFlg == true ){
//Since it reached // Max, return to 0.
		return 0;
	}else{
		return nIndex;
	}
}

/**
* @ brief Determining whether tag resolution needs to be done.
 * @param bool bTagFlag \n
* I: Tag completion information
 * @param bool bTagSingnalErr \n
* I: Communication error information
 * @param bool bInvalidSignalErrFlag \n
* I: Disable communication error or flag
 * @return bool \n
* true: Tag resolution needs to be done. \ n
* false: No need to resolve tags. \ n
 */
bool NeedTagCompHost( bool bTagFlag, bool bTagSingnalErr, bool bInvalidSignalErrFlag )
{
// Check if tag resolution is complete
	if( bTagFlag == true ){
return false; // completed
	}

// Whether to ignore communication errors
	if( bInvalidSignalErrFlag == true && bTagSingnalErr == true ){
return false; // do not resolve the tag
	}else{
		return true;
	}
}

/**
* @ brief Search the next host for tag resolution.
 * @param int nHostNo \n
* I: Start number (host ID) of the host to be searched
 * @param bool bLoopFlg \n
* I: Confirm whether to search the host number circulation
 * @return int \n
* Next host number for tag resolution \ n
 */
int CTagListDataMod::SearchTagCheckNextHost( int nHostNo, bool bLoopFlg, bool bInvalidSignalErrFlag )
{
	if( m_pTagListHead == NULL ){
		return HOST_NOTHING;
	}

	if( m_pTagListHead->dwHostNum <= 0 ){
		return HOST_NOTHING;
	}

	int nIndex = 0;
	if( nHostNo == 0 ){
		nIndex = 0;
	}else{
		TagListBodyHead* pHostHead;
		pHostHead = NULL;
		if( !SearchHost( nHostNo, pHostHead, nIndex )){
			TAGLIST_DEBUG_PRINT("CTagListDataMod::SearchTagCheckNextHost noHost\n");
			return HOST_NOTHING;
		}
		nIndex = GetNextIndex( nIndex, m_pTagListHead->dwHostNum, bLoopFlg );
	}

	for( int i = 0; i < m_pTagListHead->dwHostNum; i++, nIndex = GetNextIndex( nIndex, m_pTagListHead->dwHostNum, bLoopFlg ) ){
		if( nIndex >= m_pTagListHead->dwHostNum ){
// When the Index exceeds the maximum
			return HOST_NOTHING;
		}
		if( NeedTagCompHost( (m_pHostIndex + nIndex)->dwTagFlag,
			                 (m_pHostIndex + nIndex)->dwTagSingnalErr,
			                 bInvalidSignalErrFlag ) == true ){
			return ((m_pHostIndex + nIndex)->dwHsotNo );
		}
	}

	return HOST_NOTHING;
}


/**
* @ brief Create a data module for TagList
 * @param int maxsize \n
* I: Size of data module
 * @param int *lpmode \n
* O: New creation (0), link (1): Return value Do not set if NULL
 * @return void* \n
* Data module pointer \ n
 */
void *LinkData2PanelRunTagList( int maxsize, int *lpmode )
{
error_code ec; // OS-9 error code
static void * pmod_exec = NULL; // for execution entry address
u_int16 attr_rev = mkattrevs (MA_REENT, 1); // for attribute / revision
u_int16 type_lang = mktypelang (MT_DATA, ML_ANY); // for specifying and storing type / language
	char *pmname;

	pmname = PANEL_RUN_TAGLIST_DATA_NAME;

/* Create a data module */
	ec = _os_datmod(pmname,
    				sizeof(char)*maxsize,
    				&attr_rev,
    				&type_lang,
         			(MP_OWNER_READ | MP_OWNER_WRITE),
         			(void **)&pmod_exec,
					(Mh_data *)&pmod_head_taglist);
    if ( ec != SUCCESS ) {
/// In case of error, there are already data modules, so link
		ec = _os_link(&pmname, &pmod_head_taglist, &pmod_exec, &type_lang, &attr_rev);
		if( ec != SUCCESS ) {
			return( NULL );
		}
		*lpmode = 1;

	} else {
/// Create a new data module
		*lpmode = 0;
	}

	return ( pmod_exec );
}

/**
* @ brief Unlink the data module of TagList
 * @return NONE \n
 */
void UnLinkData2PanelRunTagList()
{
	if( pmod_head_taglist ) {
		_os_unlink(pmod_head_taglist);
		pmod_head_taglist =  NULL;
 	}
}

/**
* @ brief Create a data module for TagListHeads
 * @param int *lpmode \n
* O: New creation (0), link (1): Return value Do not set if NULL
 * @return void* \n
* Data module pointer \ n
 */
void *LinkData2PanelRunTagListHeads( int *lpmode )
{
error_code ec; // OS-9 error code
static void * pmod_exec = NULL; // for execution entry address
u_int16 attr_rev = mkattrevs (MA_REENT, 1); // for attribute / revision
u_int16 type_lang = mktypelang (MT_DATA, ML_ANY); // for specifying and storing type / language
	char *pmname;
	char szBuff[256];

/* Create a data module */

pmname = PANEL_RUN_TAGLISTHEADS_DATA_NAME; // provisional

	ec = _os_datmod(pmname,
					sizeof(TagListHead),
					&attr_rev,
					&type_lang,
					(MP_OWNER_READ | MP_OWNER_WRITE),
					(void **)&pmod_exec,
					(Mh_data *)&pmod_head_taglisthead);
	if ( ec != SUCCESS ) {

/// In case of error, there are already data modules, so link
		ec = _os_link(&pmname, &pmod_head_taglisthead, &pmod_exec, &type_lang, &attr_rev);
		if( ec != SUCCESS ) {
			return( NULL );
		}
		*lpmode = 1;

	}else{
/// Create a new data module
		memset( pmod_exec, 0, sizeof( TagListHead ) );
		*lpmode = 0;
	}

	return ( pmod_exec );
}

/**
* @ brief Unlink the TagListHeads data module
 * @return NONE \n
 */
void UnLinkData2PanelRunTagListHeads( void )
{
	if( pmod_head_taglisthead ) {
		_os_unlink(pmod_head_taglisthead);
		pmod_head_taglisthead =  NULL;
 	}
}
