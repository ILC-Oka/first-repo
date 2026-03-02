//----------------------------------------------------
//  Copyright (C) 2007 by OMRON Corporation
//	All Rights Reserved.
//----------------------------------------------------

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "runv3commoninclude.h"
#include "TagListRead.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

int Utf8ToWideChar(	const char *pUtf8Str,int nMultiByteSize,WCHAR *pUcsStr,int nUcsSize,bool bBigEndian );
int Utf8toUcs2( const char *pUtf8, int nMultiByteSize, WCHAR *pUcs2, int nUcsMaxNum, bool bBigEndian );
int GetUtf8toUtf16Size( const char *pUtf8, int nMultiByteSize );


CTagListRead::CTagListRead()
{
}

CTagListRead::~CTagListRead()
{
}

/** 
 * @brief taglist.cfgデータをデータモジュールにロードする。
 * @return true/false true:読込成功
*/
bool CTagListRead::LoadTagList()
{
	FILE	*file;
		int 	nRet;

		TagSema	sem(tagListsem);

		TAGLIST_DEBUG_PRINT("Load tagList\n");
		file = fopen( szTagListFile, "rb" );
		if (file == NULL) {
			TAGLIST_DEBUG_PRINT("no taglist\n");
			return false;	/*File does not exist. */
		}

		nRet = ReadTagListFromFile( file );
		fclose(file);

		if( nRet == SUCCESS ){
			TAGLIST_DEBUG_PRINT("OK ProjectTagListFile\n");
			return true;
		}else{
			TAGLIST_DEBUG_PRINT("NG ProjectTagListFile\n");
			return false;
		}
	//return true;
}

/** 
 * @brief taglist.cfgデータから特定のホストデータをデータモジュールにロードする。
 * @param int nHostNo \n
 *		I: 検索するホスト番号
 * @return int \n
 *		SUCCESS:				読込成功 \n
 *		ERR_FILE_SEEK:			ファイル読込（書出）位置の移動が失敗した \n
*/
int CTagListRead::RewriteTagList( int nHostNo )
{
	TagSema	sem(tagListsem);

		//�w�肳�ꂽ�z�X�g�̃z�X�g��������
		TAGLIST_DEBUG_PRINT("Rewrite tagList nHostNo(%d)\n", nHostNo );
		int nHostPos;
		TagListBodyHead* pHostHead;
		pHostHead = NULL;
		if( !SearchHost( nHostNo, pHostHead, nHostPos )){
			TAGLIST_DEBUG_PRINT("CTagListRead::RewriteTagList noHost\n");
			return HOST_NOTHING;
		}


		//�t�@�C���̓��e�ŏ㏑�����s���B
		FILE	*pFile;
		pFile = fopen( szTagListFile, "rb" );
		if( pFile == NULL ) {
			return ERR_FILE_NULL;	/*�t�@�C�������݂��Ȃ��B*/
		}

		int 	nRet = 0;
		char  	*pTagList = NULL;

		//-------------------------------------------------------------------------------
		//�w��z�X�g�̃z�X�g���
		int filePos = m_pTagListHead->dwTagListHeadSize + (m_pTagListHead->dwTagListBodyHeadSize * nHostPos);
		TAGLIST_DEBUG_PRINT("TagListBodyHead FIle (%x)\n", filePos );
		if (fseek( pFile, filePos, SEEK_SET) < 0){
			fclose(pFile);
			return	ERR_FILE_SEEK;
		}
		pTagList = m_pTagList;
		pTagList += ( m_pTagListHead->dwTagListBodyHeadSize*nHostPos );
		TAGLIST_DEBUG_PRINT("TagListBodyHead (%x)(%x)\n", m_pTagListHead->dwTagListBodyHeadSize * nHostPos, m_pTagListHead->dwTagListBodyHeadSize );
		nRet = ReadTagListBodyHeadAndItem( pFile, pTagList, m_pTagListHead->dwTagListBodyHeadSize );
		if( nRet != SUCCESS ){
			fclose(pFile);
			return	nRet;
		}

		//-------------------------------------------------------------------------------
		//�w��z�X�g�̑S�A�C�e�����
		int 	itemSize;
		itemSize = pHostHead->dwTagNum * m_pTagListHead->dwTagListBodyItemSize;
		filePos = m_pTagListHead->dwTagListHeadSize + pHostHead->dwTagListOffset;
		TAGLIST_DEBUG_PRINT("TagListBodyItem File (%x)\n", filePos );
		if (fseek( pFile, filePos, SEEK_SET) < 0){
			fclose(pFile);
			return	ERR_FILE_SEEK;
		}
		pTagList = m_pTagList;
		pTagList += pHostHead->dwTagListOffset ;
		TAGLIST_DEBUG_PRINT("TagListBodyItem (%x)(%x)\n", pHostHead->dwTagListOffset, itemSize );
		nRet = ReadTagListBodyHeadAndItem( pFile, pTagList, itemSize );
		if( nRet != SUCCESS ){
			fclose(pFile);
			return	nRet;
		}

		//-------------------------------------------------------------------------------
		//�w��z�X�g�̑S�^�O������
		filePos = m_pTagListHead->dwTagListHeadSize + pHostHead->dwTagListOffset + itemSize;
		TAGLIST_DEBUG_PRINT("Rewrite ReadTagListBodyContents (%x)\n", filePos );
		if (fseek( pFile, filePos, SEEK_SET) < 0){
			fclose(pFile);
			return	ERR_FILE_SEEK;
		}
		pTagList = m_pTagList;
		pTagList += ( pHostHead->dwTagListOffset + itemSize ) ;
		TAGLIST_DEBUG_PRINT("Rewrite ReadTagListBodyContents (%x)(%x)\n", pHostHead->dwTagListOffset + itemSize, pHostHead->dwTagListSize - itemSize );
		nRet = ReadTagListBodyContents( pFile, pTagList, pHostHead->dwTagListSize - itemSize );
		if( nRet != SUCCESS ){
			fclose(pFile);
			return	nRet;
		}

		fclose(pFile);
		return	SUCCESS;

}

/**
 * @brief taglist.cfgファイルの読出し処理
 * @param FILE* pFile \n
 *		I: 入力ファイル
 * @return int \n
 *		SUCCESS:				成功 \n
 *		ERR_FILE_NULL:			ファイルポインタはNULLなので、操作に失敗した \n
 */
int CTagListRead::ReadTagListFromFile( FILE* pFile )
{
	int nRet;
	int 	mode = 0;
		if (pFile == NULL){
			return ERR_FILE_NULL;
		}
//====================================================
//NSV3 porting: we were getting null pointer : CIPCore
//=====================================================
#ifdef _LINUX
		m_pTagListHead = (TagListHead*)LinkData2PanelRunTagListHeads( &mode );
#endif

		// ƒ^ƒOƒŠƒXƒg‚Ì‹¤’Êƒwƒbƒ_‚ð“Ç‚Ýo‚·
		ReadTagListHead( pFile );

		// ƒ^ƒOƒŠƒXƒg—pƒƒ‚ƒŠƒ‚ƒWƒ…[ƒ‹‚ðŠm•Û‚·‚é(•K—vƒƒ‚ƒŠ—Ê‚Í‹¤’Êƒwƒbƒ_‚©‚çŽZo)

		m_pTagList = (char*)LinkData2PanelRunTagList( m_pTagListHead->dwTagListBodySize, &mode );

		TagListBodyHead *pHostIndex;
		char 			*pTagList;
		int 			bodyHeadSize;
		int 			itemSize;
		int 			contentsSize;

		pTagList = (char*)m_pTagList;
		bodyHeadSize = m_pTagListHead->dwHostNum * m_pTagListHead->dwTagListBodyHeadSize;

		// ƒ^ƒOƒŠƒXƒg‚ÌƒzƒXƒgî•ñ‚ð“Ç‚Ýo‚·(‘SƒzƒXƒg•ª)(ƒGƒ“ƒfƒBƒAƒ“•ÏŠ·‚às‚¤)
		nRet = ReadTagListBodyHeadAndItem( pFile, pTagList, bodyHeadSize );
		if( nRet != SUCCESS )	return nRet;
		pTagList += bodyHeadSize;

		// ŠeƒzƒXƒg’PˆÊ‚ÉƒzƒXƒgŒÂ”•ª‚¾‚¯ŒJ‚è•Ô‚·
		for( int i = 0; i < m_pTagListHead->dwHostNum; i++ ){
			pHostIndex = (TagListBodyHead*)m_pTagList + i;

			// ŠeƒzƒXƒg‚Ì‘SƒAƒCƒeƒ€î•ñ‚ð“Ç‚Ýo‚·(ƒGƒ“ƒfƒBƒAƒ“•ÏŠ·‚às‚¤)
			itemSize = pHostIndex->dwTagNum * m_pTagListHead->dwTagListBodyItemSize;

			nRet = ReadTagListBodyHeadAndItem( pFile, pTagList, itemSize );
			if( nRet != SUCCESS )	return nRet;
			pTagList += itemSize;

			// ŠeƒzƒXƒg‚Ì‘Sƒ^ƒO–¼•¶Žš—ñƒe[ƒuƒ‹(‰Â•Ï’·/ƒGƒ“ƒfƒBƒAƒ“•ÏŠ·‚È‚µ)‚ð“Ç‚Ýo‚·
			contentsSize = pHostIndex->dwTagListSize - itemSize;
			nRet = ReadTagListBodyContents( pFile, pTagList, contentsSize );
			if( nRet != SUCCESS )	return nRet;
			pTagList += contentsSize;
		}

		return SUCCESS;

}

/**
 * @brief TagListHeadデータの読出し処理
 * @param FILE* pFile \n
 *		I: 入力ファイルポインタ
 * @return int \n
 *		SUCCESS:				成功 \n
 *		ERR_FILE_READ:			ファイルからの読み取りが失敗した \n
 *		ERR_FILE_NULL:			ファイルポインタはNULLなので、操作に失敗した \n
 */
int CTagListRead::ReadTagListHead( FILE* pFile )
{
	if (fread(m_pTagListHead, sizeof(TagListHead), 1, pFile) < 1){
			return ERR_FILE_READ;
		}

	#ifdef CPU_BIGEND
		TransfromEndian((DWORD*)m_pTagListHead, sizeof(TagListHead) / sizeof(DWORD) );
	#endif

		return SUCCESS;

}


/**
 * @brief ReadTagListBodyHead/ReadTagListBodyItemデータの読出し処理
 * @param FILE* pFile \n
 *		I: 入力ファイルポインタ
 * @param char* _pTagList \n
 *		I: 保存するバッファのポインタ
 * @param long size \n
 *		I: 読出しサイズ
 * @return int \n
 *		SUCCESS:				成功 \n
 *		ERR_FILE_READ:			ファイルからの読み取りが失敗した \n
 */
int CTagListRead::ReadTagListBodyHeadAndItem( FILE* pFile, char *_pTagList, long size )
{
	if (fread(_pTagList, 1, size, pFile) < size ){
			return ERR_FILE_READ;
		}

	#ifdef CPU_BIGEND
		TransfromEndian((DWORD*)_pTagList, size / sizeof(DWORD) );
	#endif

		return SUCCESS;
}

/**
 * @briefTagListBodyContentsデータの読出し処理
 * @param FILE* pFile \n
 *		I: 入力ファイルポインタ
 * @param char* _pTagList \n
 *		I: 保存するバッファのポインタ
 * @param long size \n
 *		I: 読出しサイズ
 * @return int \n
 *		SUCCESS:				成功 \n
 *		ERR_FILE_READ:			ファイルからの読み取りが失敗した \n
 */
int CTagListRead::ReadTagListBodyContents( FILE* pFile, char *_pTagList, long size )
{
	if (fread(_pTagList, 1, size, pFile) < size ){
			return ERR_FILE_READ;
		}

		return SUCCESS;

}


/**
 * @brief ファイルからタグ名を検索する配列の場合は、配列表示に変換する。
 *  タグ名の文字コードは、UTF-8
 * @param int nHostNo \n
 *		I: ホスト番号
 * @param DWORD key \n
 *		I: 検索するKey
 * @param char* tagName  \n
 *		O: タグ名
 * @return int \n
 *		SUCCESS:				成功 \n
 *		KEY_NOTHING:			キーが存在しない \n
 *		HOST_NOTHING:			ホストが存在しない \n
 */
int CTagListRead::FindTag( int nHostNo, DWORD key, DWORD listNo, char *tagName, int nTagNameSize, bool arrayFlag )
{
	char _tagName[MAX_CONTENTS_BYTE_SIZE];

		int 	nDataType = 0;
		DWORD 	dwArrayElementNum = 0;

		if ( tagName == NULL){
			return	KEY_NOTHING;
		}

		tagName[0] = _tagName[0] = 0;

		int nRef = FindTag( nHostNo, key, _tagName, nDataType, dwArrayElementNum );
		if( nRef != SUCCESS ){
			TAGLIST_DEBUG_PRINT("Err#FindTag(%d,%d)\n", nHostNo, key );
			return nRef;
		}

		if( (arrayFlag == true) && (dwArrayElementNum > 0) && ( nDataType != TAG_DATATYPECODE_STRING ) ){//STRING�^�͏���
			// �z��
			char _tag[MAX_CONTENTS_BYTE_SIZE+100];//�z��̓Y�������𑫂��Ă���B�i[]�Ɨv�f��5����7�o�C�g �� �ő原�������]���Ɋm�ۂ���j

			TAGLIST_DEBUG_PRINT("Array ListNo(%d)\n", listNo );
			if ( m_pTagListHead->dwVersion >= 0x0850 ){
				// V8.50�ȍ~�F�P��������ё������z��
				long	idx[CIP_ARRAY_MAX_DIM];
				DWORD	rSize;
				DWORD	arrayDim;
				TagListBodyItem*	pBodyItem;
				int		i;

				pBodyItem = SearchBodyItemByKey( nHostNo, key );
				if ( pBodyItem == NULL ){
					TAGLIST_DEBUG_PRINT("Err#SearchBodyItemByKey(%d,%d)<%s>\n", nHostNo, key, _tagName );
					return	KEY_NOTHING;
				}

				arrayDim = pBodyItem->dwArrayDim;
				TAGLIST_DEBUG_PRINT("Array Dim(%d)<%s>\n", arrayDim, _tagName );
				if ( (arrayDim == 0) || (CIP_ARRAY_MAX_DIM < arrayDim) ){
					// ���������͈͊O
					return	KEY_NOTHING;
				}

				// �e�����̓Y���������߂�
				for( i = arrayDim - 1; i >= 0; i-- ){
					rSize = pBodyItem->dwArrayElementSize[i];
					if ( 0 == rSize ){
						return	KEY_NOTHING;
					}

					idx[i] = pBodyItem->dwArrayStartElement[i] + (listNo % rSize);
					TAGLIST_DEBUG_PRINT("Array idx[%d](%d+{%d/%d})\n", i, pBodyItem->dwArrayStartElement[i], (listNo % rSize), rSize );
					listNo /= rSize;
				}

				// �e�����̓Y�������^�O������ɏ����N����
				strcpy( _tag, _tagName );
				i = 0;
				strcat( _tag, "[" );
				while( i < arrayDim ){
					if( 0 != i ){	strcat( _tag, "," );	}
					char	idxStr[10];
					sprintf( idxStr, "%d", idx[i] );
					strcat( _tag, idxStr );
					i++;
				}
				strcat( _tag, "]" );
			}else{
				// V8.4x�ȑO : �P�����z��̂�
				sprintf( _tag, "%s[%d]", _tagName, listNo );
			}

			strncpy( tagName, _tag, nTagNameSize );
		}else{
			// �z��ȊO
			strncpy( tagName, _tagName, nTagNameSize );
		}

		return SUCCESS;
	return 0;//here
}

/**
 * @brief ファイルからタグ名を検索する配列の場合は、配列表示に変換する。
 *  タグ名の文字コードは、UTF-16
 * @param int nHostNo \n
 *		I: ホスト番号
 * @param WCHAR key \n
 *		I: 検索するKey
 * @param char* tagName \n
 *		O: タグ名
 * @return int \n
 *		SUCCESS:				成功 \n
 *		KEY_NOTHING:			キーが存在しない \n
 *		HOST_NOTHING:			ホストが存在しない \n
 */
int CTagListRead::FindTag( int nHostNo, DWORD key, DWORD listNo, WCHAR *wctagName, int nTagNameSize, bool arrayFlag )
{
	// �������ʂ��܂�UTF-8�œ���
		char 	tagName[MAX_CONTENTS_BYTE_SIZE];
		int 	nRef = FindTag( nHostNo, key, listNo, tagName, sizeof(tagName), arrayFlag );
		if( nRef == SUCCESS ){
			// UTF-8��UTF-16�ɕϊ�
			Utf8ToWideChar( tagName, -1, wctagName, nTagNameSize, true );
		}
		return nRef;
}

/**
 * @brief ファイルからタグ名を検索する
 * @param int nHostNo \n
 *		I: ホスト番号
 * @param DWORD key \n
 *		I: 検索するKey
 * @param char* tagName \n
 *		O: タグ名
 * @return int \n
 *		SUCCESS:				成功 \n
 *		KEY_NOTHING:			キーが存在しない \n
 *		HOST_NOTHING:			ホストが存在しない \n
 */
int CTagListRead::FindTag( int nHostNo, DWORD key, char *tagName, int &nDataType, DWORD &dwArrayElementNum )
{
	if( tagName == NULL ){
	return -1;
}

int nPos = FindTagForFilePos( nHostNo, key, SERCHMODE_KEY, nDataType, dwArrayElementNum );
if( nPos < 0 ){
	return nPos;//KEY_NOTHING or HOST_NOTHING
}
TAGLIST_DEBUG_PRINT("FindTagForFilePos nPos(%x)\n", nPos );

FILE	*pFile;
pFile = NULL;
pFile = fopen( szTagListFile, "rb" );
if( pFile == NULL ) {
	return ERR_FILE_NULL;
}
if (fseek( pFile, nPos, SEEK_SET) < 0){
	fclose(pFile);
	return ERR_FILE_SEEK;
}

char buf[MAX_CONTENTS_BYTE_SIZE] = {0};
int nReadSize = 0;
for( int i = 0; i < MAX_CONTENTS_BYTE_SIZE; i++ ){
	int nSize = fread( &buf[i], 1, 1, pFile );
	if( nSize == 0 || buf[i] == '\0' ){
		break;
	}
}
fclose(pFile);

nReadSize = strlen( buf );
if( nReadSize <= 0 ){
	strcpy( tagName, "" );
	return ERR_FILE_READ;
}

strcpy(	tagName, buf );

return SUCCESS;;
}

/**
 * @brief ユニットテスト(UnitTestFindTagForFile)
 */
bool 	CTagListRead::UnitTestFindTagForFile( int nHostListNo )
{
	printf("-------- TagList FindTagForFile Start ----------------------------\n");
		int nHostNum;
		unsigned char hostList[256];
		nHostNum =  CTagListDataMod::EnumHost( hostList );
		printf("CTagListDataMod::EnumHost nHostNum(%d)\n", nHostNum );
		printf("CTagListDataMod::EnumHos List\n");
		for( int i = 0; i < nHostNum; i++ ){printf( " %d: %d\n", i, hostList[i] );}
		if( nHostNum <= 0 ){
			printf("no tagfile\n");
			return true;
		}

		printf("--�^�O����\n");
		int maxTag = 50;
		for( int j = 0; j < maxTag; j++ ){
			int nDataType = 0;
			int type = 0;
			char tagName[255];
			int nRef;
			nRef = FindTag( hostList[nHostListNo], (DWORD)j, 0, tagName, sizeof(tagName), false );
			if( nRef == SUCCESS ){
				printf("Key(%02d): %s\n", j, tagName );
			}else{
				printf("key(%02d): %d \n", j, nRef );
			}
		}
		printf("-------- TagList UnitTestFindTagForFile End ----------------------------\n");

}

/**
 * @brief UTF-8 -> UTF-16(BE/LE) へ文字列のコード変換
 * @param char* pUtf8Str \n
 *		I:  変換元UTF-8文字列へのポインタ
 * @param int nMultiByteSize \n
 *		I:  文字列の長さ   -1:文字サイズを自動で取得する。
 * @param WCHAR* pUcsStr \n
 *		O:  バッファアドレス
 * @param int nUcsSize \n
 *		I: バッファサイズ
 * @param bool bBigEndian \n
 *		I: ビッグエンディアンに変換するならtrue
 * @return int \n
 *		変換した文字数\n
 */
int Utf8ToWideChar(
	const char *pUtf8Str,
	int nMultiByteSize,
	WCHAR *pUcsStr,
	int nUcsSize,
	bool bBigEndian )
{
	if( pUtf8Str == NULL || pUcsStr == NULL || nUcsSize <= 0 ){
			return 0;
		}

		if( nMultiByteSize == -1 ){
		    nMultiByteSize = strlen(pUtf8Str);
		}
	    if( nMultiByteSize <= 0 ){
	    	return 0;
	    }

		int nUtf16Num = GetUtf8toUtf16Size( pUtf8Str, nMultiByteSize );
	    if( nUtf16Num <= 0 ){
	    	return 0;			// �ŏ�ʃr�b�g 11110�ȍ~ �܂��͕s���ȃR�[�h
	    }

	    return Utf8toUcs2( pUtf8Str, nMultiByteSize, pUcsStr, nUcsSize, bBigEndian );
}

/**
 * @brief UTF-8 -> UTF-16(BE/LE) へ文字列のコード変換
 * @param char* pUtf8Str \n
 *		I:  変換元UTF-8文字列へのポインタ
 * @param int unsigned \n
 *		I:  文字列の長さ   -1:文字サイズを自動で取得する。
 * @param WCHAR* pUcsStr \n
 *		O:  バッファアドレス
 * @param int nUcsMaxNum \n
 *		I: 変換可能なUTF-16文字数
 * @param bool bBigEndian \n
 *		I: ビッグエンディアンに変換するならtrue
 * @return int \n
 *		変換した文字数\n
 */
int Utf8toUcs2( const char *pUtf8, int nMultiByteSize, WCHAR *pUcs2, int nUcsMaxNum, bool bBigEndian )
{
	int nUcs2 = 0;
for ( int nUtf8=0; nUtf8 < nMultiByteSize;) {
	if ( ( pUtf8[nUtf8] & 0x80) == 0x00) {			// �ŏ�ʃr�b�g = 0
	    pUcs2[nUcs2] = ( pUtf8[nUtf8] & 0x7f);
	    nUtf8 += 1;
	} else if ( ( pUtf8[nUtf8] & 0xe0) == 0xc0) { 	// ���3�r�b�g = 110
	    pUcs2[nUcs2] = ( pUtf8[nUtf8] & 0x1f) << 6;
	    pUcs2[nUcs2] |= ( pUtf8[nUtf8+1] & 0x3f);
	    nUtf8 += 2;
	} else if ( ( pUtf8[nUtf8] & 0xf0) == 0xe0) {	// ���4�r�b�g = 1110
	    pUcs2[nUcs2] = ( pUtf8[nUtf8] & 0x0f) << 12;
	    pUcs2[nUcs2] |= ( pUtf8[nUtf8+1] & 0x3f) << 6;
	    pUcs2[nUcs2] |= ( pUtf8[nUtf8+2] & 0x3f);
	    nUtf8 += 3;
	} else {										// �ŏ�ʃr�b�g 11110�ȍ~ �܂��͕s���ȃR�[�h
		return 0;
	}

    if ( !bBigEndian ) {
		// ���g���G���f�B�A���ɂ��鏈��
		char cHigh = (pUcs2[nUcs2] & 0xff00) >> 8;
		char cLow = (pUcs2[nUcs2] & 0x00ff);
		pUcs2[nUcs2] = (cLow << 8) | cHigh;
	}
	nUcs2 += 1;

	if( ( nUcsMaxNum - 1 ) < nUcs2 ){
		break;
	}
}
pUcs2[nUcs2] = L'\0';

return nUcs2;
}

/**
 * @brief UTF-8 -> Unicode(UCS-2) へ変換したときのUnicodeの文字数を取得
 * @param char* pUtf8Str \n
 *		I:  変換元UTF-8文字列へのポインタ
 * @param int unsigned \n
 *		I:  文字列の長さ   -1:文字サイズを自動で取得する。
 * @return int \n
 *		変換後の文字数\n
 */
int GetUtf8toUtf16Size( const char *pUtf8, int nMultiByteSize )
{
	int nUcs2 = 0;
	    for ( int nUtf8 = 0; nUtf8 < nMultiByteSize;) {
	        if ( ( pUtf8[nUtf8] & 0x80) == 0x00) {			// �ŏ�ʃr�b�g= 0
	            nUtf8 += 1;
	        } else if ( ( pUtf8[nUtf8] & 0xe0) == 0xc0) { 	// ���3�r�b�g = 110
	            nUtf8 += 2;
	        } else if ( ( pUtf8[nUtf8] & 0xf0) == 0xe0) {	// ���4�r�b�g = 1110
	            nUtf8 += 3;
	        } else {
	        	return 0;
	        }
	        nUcs2 += 1;
	    }
	    return nUcs2;
	}




