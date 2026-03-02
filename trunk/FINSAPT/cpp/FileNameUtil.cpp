//--------------------------------------------------------------------
//  (C)Copyright OMRON Corporation 2006
//  All Rights Reserved.
//--------------------------------------------------------------------
/// CFileNameUtilクラスメンバー関数定義ファイル \n
/**
 * @file FileNameUtil.cpp
 * CFileNameUtilクラスメンバー関数定義を行う \n
 */

//#include "stdafx.h"
#include <stdio.h>
#include <sys/types.h>
#include <string.h>
#include "FileNameUtil.h"

const unsigned char base32Table[] = {
	0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68,
	0x69, 0x6A, 0x6B, 0x6C, 0x6D, 0x6E, 0x6F, 0x70,
	0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78,
	0x79, 0x7A, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,
	0x00
};

#define	BASELENGTH	128
#define	MAX_PATH	256
unsigned char base32Inverse[BASELENGTH];

const char IDENTIFIER[] = "bq$$";

//////////////////////////////////////////////////////////////////////
// 構築/消滅
//////////////////////////////////////////////////////////////////////

void CFileNameUtil()
{
    // base32Inverseを0xFFで初期化
    int i;
    for (i = 0; i < BASELENGTH; i++) {
        base32Inverse[i] = 0xFF;
	}

    // base32Inverseを作成
    for (i = 0; i < 32; i++) {
        base32Inverse[base32Table[i]] = (unsigned char)i;
	}
}

/**
 * @brief ファイル名をオリジナルに変換\n
 * @param CString& strFileName
 *		I/O: ファイル名\n
 * @return bool 
 *		false：変換失敗\n
 * @note 先頭に識別子（bq$$）がある場合のみ変換\n
 */
int ToOrgFileName(char *strFileName , unsigned char *outFileName )
{
	// 拡張子を保存してファイル名から削除
	char	str[MAX_PATH];
	char	strFile[MAX_PATH];
	char	strExt[MAX_PATH];
	int		nPos,i;
	unsigned char	bRet;
	unsigned char ucFileName[MAX_PATH];
	int nLength = MAX_PATH;

	CFileNameUtil();
	strcpy( strFile , strFileName );
	nPos = strlen( strFile );
	if( ( nPos < 4 ) || ( strFile[nPos-4] != '.' ) ){
		nPos = strlen( strFile );
		for( i=0 ; i<nPos ; i++ ){
//===================================================================
// [NSV3 Porting] Correcting file name while screen transfer
//===================================================================
#ifdef _LINUX
			outFileName[i*2] = strFileName[i];
#else
			outFileName[i*2 + 1] = strFileName[i];
#endif/*_LINUX*/
		}
		return 0;
	}
	strcpy( strExt , &strFile[nPos-4] );	/* strExt <- ".ipp" */
	strFile[nPos-4] = '\0';					/* strFile <- 拡張子以外 */

	// 先頭に識別子があれば変換
	bRet = 1;
	if ( ! strncmp( strFile , IDENTIFIER , 4 ) ) {
		// 識別子削除
		strcpy( str , &strFile[4] );
		// MBCSへ変換
		memset(ucFileName, 0, MAX_PATH);
		if (!ToMBCS(str, ucFileName, &nLength)) {
			return 0;
		}
		strcpy( (char *)ucFileName , str );

		// Base32デコード
		bRet = Base32Decode(ucFileName, nLength, outFileName);	// 最後のNULLは不要（nLength - 1）
		if (bRet) {
			outFileName[bRet+1] = strExt[0];
			outFileName[bRet+3] = strExt[1];
			outFileName[bRet+5] = strExt[2];
			outFileName[bRet+7] = strExt[3];
		}
	}else{
		nPos = strlen( strFile );
//============================================================
// [NSV3 Porting] Correcting file name while screen transfer
//============================================================
#ifdef _LINUX
		for( i=0 ; i<nPos ; i++ ){
			outFileName[i*2] = strFileName[i];
		}
		outFileName[i*2] = strExt[0];
		outFileName[i*2+2] = strExt[1];
		outFileName[i*2+4] = strExt[2];
		outFileName[i*2+6] = strExt[3];
#else
		for( i=0 ; i<nPos ; i++ ){
			outFileName[i*2+1] = strFileName[i];
		}
		outFileName[i*2+1] = strExt[0];
		outFileName[i*2+3] = strExt[1];
		outFileName[i*2+5] = strExt[2];
		outFileName[i*2+7] = strExt[3];
#endif
	}
	return bRet;
}

/**
 * @brief Base32デコード\n
 * @param unsigned char* ucFileName
 *		I: ファイル名（Base32 binary）\n
 * @param int nInputLength
 *		I: ファイル名の長さ\n
 * @param CString& strFileName
 *		O: 変換後のファイル名\n
 * @return bool 
 *		false：変換失敗\n
 */
int Base32Decode(unsigned char* ucFileName, int nInputLength, unsigned char* strFileName)
{
	// 変換元のバッファを設定
	unsigned char cInputName[MAX_PATH];
	unsigned char		cOutputName[MAX_PATH];
	unsigned char b1, b2, b3, b4, b5, b6, b7, b8;	// Base32 binary code (5Bits Data)
	int nInputIndex;
	int nOutputIndex;
	int nCount;
	int i;

	memset(cInputName, 0, MAX_PATH);
	memcpy(cInputName, ucFileName, nInputLength);
	// 変換後のバッファを準備
	memset(cOutputName, 0, MAX_PATH);

	// 8Byte単位で処理する（8Byte⇒5Byte）
	nInputIndex = 0;
	nOutputIndex = 0;
	nCount = nInputLength / 8;
	for ( i = 0; i < nCount; i++) {
		// Base32 binary codeの取得
		b1 = base32Inverse[cInputName[nInputIndex++]];
		b2 = base32Inverse[cInputName[nInputIndex++]];
		b3 = base32Inverse[cInputName[nInputIndex++]];
		b4 = base32Inverse[cInputName[nInputIndex++]];
		b5 = base32Inverse[cInputName[nInputIndex++]];
		b6 = base32Inverse[cInputName[nInputIndex++]];
		b7 = base32Inverse[cInputName[nInputIndex++]];
		b8 = base32Inverse[cInputName[nInputIndex++]];

		if ((b1 == 0xFF) || (b2 == 0xFF) || (b3 == 0xFF) || (b4 == 0xFF) ||
			(b5 == 0xFF) || (b6 == 0xFF) || (b7 == 0xFF) || (b8 == 0xFF)) {
			return 0;
		}

		// 8Bitのコードに合成
		cOutputName[nOutputIndex++] = set1stOctet(b1, b2);
		cOutputName[nOutputIndex++] = set2ndOctet(b2, b3, b4);
		cOutputName[nOutputIndex++] = set3rdOctet(b4, b5);
		cOutputName[nOutputIndex++] = set4thOctet(b5, b6, b7);
		cOutputName[nOutputIndex++] = set5thOctet(b7, b8);
	}

	// 最後の8Byte未満を処理する
	nCount = nInputLength % 8;
	if (nCount > 0) {
		b1 = base32Inverse[cInputName[nInputIndex++]];
		b2 = base32Inverse[cInputName[nInputIndex++]];
		if ((b1 == 0xFF) || (b2 == 0xFF)) {
			return 0;
		}
		cOutputName[nOutputIndex++] = set1stOctet(b1, b2);
		nCount -= 2;
	}

	if (nCount > 0) {
		b3 = base32Inverse[cInputName[nInputIndex++]];
		b4 = base32Inverse[cInputName[nInputIndex++]];
		if ((b3 == 0xFF) || (b4 == 0xFF)) {
			return 0;
		}
		cOutputName[nOutputIndex++] = set2ndOctet(b2, b3, b4);
		nCount -= 2;
	}

	if (nCount > 0) {
		b5 = base32Inverse[cInputName[nInputIndex++]];
		if (b5 == 0xFF) {
			return 0;
		}
		cOutputName[nOutputIndex++] = set3rdOctet(b4, b5);
		nCount--;
	}

	if (nCount > 0) {
		b6 = base32Inverse[cInputName[nInputIndex++]];
		b7 = base32Inverse[cInputName[nInputIndex++]];
		if ((b6 == 0xFF) || (b7 == 0xFF)) {
			return 0;
		}
		cOutputName[nOutputIndex++] = set4thOctet(b5, b6, b7);
		nCount -= 2;
	}
	// 変換後のファイル名を設定
	for(i=0;i<(nOutputIndex/2);i++){
		strFileName[i*2+0] = cOutputName[i*2+1];
		strFileName[i*2+1] = cOutputName[i*2+0];
	}
	return(nOutputIndex);
}

/**
 * @brief Unicode⇒MBCS変換\n
 * @param CString str
 *		I: 変換元文字列\n
 * @param unsigned char* pMBCS
 *		O: MBCS文字列バッファ\n
 * @param int& nLength
 *		I/O: I:MBCS文字列バッファ長/O:変換後のMBCS文字数\n
 * @return bool 
 *		\n
 */
int ToMBCS(char *str, unsigned char* pMBCS, int *nLength)
{
	int nMBCSLength = 0;

	// MBCS版では変換不要（CStringにMBCSで格納されている）
	nMBCSLength = strlen( str );
	if (*nLength < nMBCSLength) {
		*nLength = 0;
		return 0;
	}
	strcpy( (char *)pMBCS , str );
	*nLength = nMBCSLength;
	return 1;
}
